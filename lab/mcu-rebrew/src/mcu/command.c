#include <stdarg.h>
#include <string.h>
#include "klipper_mcu.h"

enum {
    PT_uint32, PT_int32, PT_uint16, PT_int16, PT_byte,
    PT_string, PT_progmem_buffer, PT_buffer,
};

struct command_parser {
    uint8_t msg_id;
    uint8_t num_args;
    uint8_t flags;
    uint8_t num_params;
    const uint8_t *param_types;
    void (*func)(uint32_t *args);
};

struct command_encoder {
    uint8_t msg_id;
    uint8_t max_size;
    uint8_t num_params;
    const uint8_t *param_types;
};

#define MESSAGE_MIN 5
#define MESSAGE_MAX 64
#define MESSAGE_HEADER_SIZE 2
#define MESSAGE_TRAILER_SIZE 3
#define MESSAGE_POS_LEN 0
#define MESSAGE_POS_SEQ 1
#define MESSAGE_TRAILER_CRC 3
#define MESSAGE_TRAILER_SYNC 1
#define MESSAGE_DEST 0x10
#define MESSAGE_SEQ_MASK 0x0f
#define MESSAGE_SYNC 0x7e

#define HF_IN_SHUTDOWN 0x01
#define CF_NEED_SYNC (1 << 0)
#define CF_NEED_VALID (1 << 1)

static uint8_t next_sequence = MESSAGE_DEST;
static uint8_t in_sendf;
static uint8_t sync_state;
extern const uint8_t command_index_size;
extern const struct command_parser command_index[];
extern const struct command_encoder encode_ack;
extern uint16_t crc16_ccitt(uint8_t *buf, uint_fast8_t len);
extern void console_sendf(const struct command_encoder *ce, va_list args);
extern void irq_wait(void);
extern void sched_report_shutdown(void);

// ADDRESS: MCU 0x08001318
// ADDRESS: EBOARD 0x080110e4
void *command_decode_ptr(uint32_t v) {
    return (void *)v;
}

static uint32_t parse_int(uint8_t **pp) {
    uint8_t *p = *pp, c = *p++;
    uint32_t v = c & 0x7f;
    if ((c & 0x60) == 0x60)
        v |= -0x20;
    while (c & 0x80) {
        c = *p++;
        v = (v << 7) | (c & 0x7f);
    }
    *pp = p;
    return v;
}

static uint8_t *encode_int(uint8_t *p, uint32_t v) {
    int32_t sv = v;
    if (sv < (3L << 5) && sv >= -(1L << 5)) goto f4;
    if (sv < (3L << 12) && sv >= -(1L << 12)) goto f3;
    if (sv < (3L << 19) && sv >= -(1L << 19)) goto f2;
    if (sv < (3L << 26) && sv >= -(1L << 26)) goto f1;
    *p++ = (v >> 28) | 0x80;
f1: *p++ = ((v >> 21) & 0x7f) | 0x80;
f2: *p++ = ((v >> 14) & 0x7f) | 0x80;
f3: *p++ = ((v >> 7) & 0x7f) | 0x80;
f4: *p++ = v & 0x7f;
    return p;
}

// ADDRESS: MCU 0x0800131c
// ADDRESS: EBOARD 0x08010c80
uint8_t *command_parsef(uint8_t *p, uint8_t *maxend,
                        const struct command_parser *cp, uint32_t *args) {
    uint_fast8_t num_params = cp->num_params;
    const uint8_t *param_types = cp->param_types;
    while (num_params--) {
        if (p > maxend)
            goto error;
        uint_fast8_t t = *param_types++;
        switch (t) {
        case PT_uint32:
        case PT_int32:
        case PT_uint16:
        case PT_int16:
        case PT_byte:
            *args++ = parse_int(&p);
            break;
        case PT_buffer: {
            uint_fast8_t len = *p++;
            if (p + len > maxend)
                goto error;
            *args++ = len;
            *args++ = (uint32_t)p;
            p += len;
            break;
        }
        default:
            goto error;
        }
    }
    return p;
error:
    ff_shutdown_code = 34;
    sched_shutdown(lookup_static_string_id("Command parser error"));
}

// ADDRESS: MCU 0x080013ac
// ADDRESS: EBOARD 0x08010d10
uint_fast8_t command_encode_and_frame(uint8_t *buf, const struct command_encoder *ce,
                                      va_list args) {
    uint_fast8_t msglen = ce->max_size;
    if (msglen <= MESSAGE_MIN)
        goto add_frame;
    uint_fast8_t num_params = ce->num_params;
    const uint8_t *param_types = ce->param_types;
    uint8_t *maxend = &buf[msglen - MESSAGE_TRAILER_SIZE];
    uint8_t *p = &buf[MESSAGE_HEADER_SIZE];
    *p++ = ce->msg_id;
    while (num_params--) {
        if (p > maxend)
            goto error;
        uint_fast8_t t = *param_types++;
        uint32_t v;
        switch (t) {
        case PT_uint32:
        case PT_int32:
        case PT_uint16:
        case PT_int16:
        case PT_byte:
            v = va_arg(args, uint32_t);
            p = encode_int(p, v);
            break;
        case PT_string: {
            uint8_t *s = va_arg(args, uint8_t *);
            uint8_t *lenp = p++;
            while (*s && p < maxend)
                *p++ = *s++;
            *lenp = p - lenp - 1;
            break;
        }
        case PT_progmem_buffer:
        case PT_buffer: {
            v = va_arg(args, uint32_t);
            if (v > (uint32_t)(maxend - p))
                v = maxend - p;
            *p++ = v;
            uint8_t *s = va_arg(args, uint8_t *);
            memcpy(p, s, v);
            p += v;
            break;
        }
        default:
            goto error;
        }
    }
    msglen = p - buf + MESSAGE_TRAILER_SIZE;
add_frame:
    buf[MESSAGE_POS_LEN] = msglen;
    buf[MESSAGE_POS_SEQ] = next_sequence;
    uint16_t crc = crc16_ccitt(buf, msglen - MESSAGE_TRAILER_SIZE);
    buf[msglen - MESSAGE_TRAILER_CRC + 0] = crc >> 8;
    buf[msglen - MESSAGE_TRAILER_CRC + 1] = crc;
    buf[msglen - MESSAGE_TRAILER_SYNC] = MESSAGE_SYNC;
    return msglen;
error:
    ff_shutdown_code = 35;
    sched_shutdown(lookup_static_string_id("Message encode error"));
}

static inline uint8_t readb(const void *addr) {
    uint8_t v = *(const volatile uint8_t *)addr;
    __atomic_signal_fence(__ATOMIC_SEQ_CST);
    return v;
}

static inline void writeb(void *addr, uint8_t val) {
    __atomic_signal_fence(__ATOMIC_SEQ_CST);
    *(volatile uint8_t *)addr = val;
}

// ADDRESS: MCU 0x080014f8
// ADDRESS: EBOARD 0x08010e5c
void command_sendf(const struct command_encoder *ce, ...) {
    if (readb(&in_sendf))
        return;
    writeb(&in_sendf, 1);
    va_list args;
    va_start(args, ce);
    console_sendf(ce, args);
    va_end(args);
    writeb(&in_sendf, 0);
}

// ADDRESS: MCU 0x08001524
// ADDRESS: EBOARD 0x08010e88
void sendf_shutdown(void) {
    in_sendf = 0;
}

// ADDRESS: MCU 0x08001530
// ADDRESS: EBOARD 0x08010e94
int_fast8_t command_find_block(uint8_t *buf, uint_fast8_t buf_len, uint_fast8_t *pop_count) {
    if (buf_len && sync_state & CF_NEED_SYNC)
        goto need_sync;
    if (buf_len < MESSAGE_MIN)
        goto need_more_data;
    uint_fast8_t msglen = buf[MESSAGE_POS_LEN];
    if (msglen < MESSAGE_MIN || msglen > MESSAGE_MAX)
        goto error;
    uint_fast8_t msgseq = buf[MESSAGE_POS_SEQ];
    if ((msgseq & ~MESSAGE_SEQ_MASK) != MESSAGE_DEST)
        goto error;
    if (buf_len < msglen)
        goto need_more_data;
    if (buf[msglen - MESSAGE_TRAILER_SYNC] != MESSAGE_SYNC)
        goto error;
    uint16_t msgcrc = ((buf[msglen - MESSAGE_TRAILER_CRC] << 8)
                       | buf[msglen - MESSAGE_TRAILER_CRC + 1]);
    uint16_t crc = crc16_ccitt(buf, msglen - MESSAGE_TRAILER_SIZE);
    if (crc != msgcrc)
        goto error;
    sync_state &= ~CF_NEED_VALID;
    *pop_count = msglen;
    if (msgseq != next_sequence)
        goto nak;
    next_sequence = ((msgseq + 1) & MESSAGE_SEQ_MASK) | MESSAGE_DEST;
    return 1;

need_more_data:
    *pop_count = 0;
    return 0;
error:
    if (buf[0] == MESSAGE_SYNC) {
        *pop_count = 1;
        return -1;
    }
    sync_state |= CF_NEED_SYNC;
need_sync: ;
    uint8_t *next_sync = memchr(buf, MESSAGE_SYNC, buf_len);
    if (next_sync) {
        sync_state &= ~CF_NEED_SYNC;
        *pop_count = next_sync - buf + 1;
    } else {
        *pop_count = buf_len;
    }
    if (sync_state & CF_NEED_VALID)
        return -1;
    sync_state |= CF_NEED_VALID;
nak:
    command_sendf(&encode_ack);
    return -1;
}

static const struct command_parser *command_lookup_parser(uint_fast8_t cmdid) {
    if (!cmdid || cmdid >= command_index_size) {
        ff_shutdown_code = 36;
        sched_shutdown(lookup_static_string_id("Invalid command"));
    }
    return &command_index[cmdid];
}

// ADDRESS: MCU 0x08001610
// ADDRESS: EBOARD 0x08010f74
void command_dispatch(uint8_t *buf, uint_fast8_t msglen) {
    uint8_t *p = &buf[MESSAGE_HEADER_SIZE];
    uint8_t *msgend = &buf[msglen - MESSAGE_TRAILER_SIZE];
    while (p < msgend) {
        uint_fast8_t cmdid = *p++;
        const struct command_parser *cp = command_lookup_parser(cmdid);
        uint32_t args[cp->num_args];
        p = command_parsef(p, msgend, cp, args);
        if (sched_is_shutdown() && !(cp->flags & HF_IN_SHUTDOWN)) {
            sched_report_shutdown();
            continue;
        }
        irq_wait();
        cp->func(args);
    }
}

// ADDRESS: MCU 0x080016c4
// ADDRESS: EBOARD 0x08011028
void command_send_ack(void) {
    command_sendf(&encode_ack);
}
