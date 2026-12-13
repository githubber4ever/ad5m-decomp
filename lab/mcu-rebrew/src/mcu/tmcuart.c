#include "klipper_mcu.h"
#include <stddef.h>
#include <string.h>

#define container_of(ptr, type, member) \
    ((type *)((char *)(ptr) - offsetof(type, member)))

struct gpio_out {
    void *regs;
    uint32_t bit;
};

struct gpio_in {
    void *regs;
    uint32_t bit;
};

struct tmcuart_s {
    struct timer timer;         /* 0x00..0x0B */
    struct gpio_out tx_pin;     /* 0x0C..0x13 */
    struct gpio_in rx_pin;      /* 0x14..0x1B */
    uint8_t flags;              /* 0x1C */
    uint8_t pos;                /* 0x1D */
    uint8_t read_count;         /* 0x1E */
    uint8_t write_count;        /* 0x1F */
    uint32_t cfg_bit_time;      /* 0x20 */
    uint32_t bit_time;          /* 0x24 */
    uint8_t data[10];           /* 0x28..0x31 */
};

enum {
    TUF_LAST_BIT = 1 << 0,
    TUF_ACTIVE = 1 << 1,
    TUF_READ_SYNC = 1 << 2,
    TUF_REPORT = 1 << 3,
    TUF_PULL_UP = 1 << 4,
    TUF_SINGLE_WIRE = 1 << 5,
};

#define SF_DONE 0
#define SF_RESCHEDULE 1

extern void *oid_alloc(uint8_t oid, void *type, uint16_t size);
extern void *oid_lookup(uint8_t oid, void *type);
extern void *oid_next(uint8_t *i, void *type);
extern void sched_add_timer(struct timer *t);
extern void sched_wake_task(struct task_wake *w);
extern uint8_t sched_check_wake(struct task_wake *w);
extern uint32_t timer_from_us(uint32_t us);

extern struct gpio_in gpio_in_setup(uint32_t pin, int32_t pull_up);
extern void gpio_in_reset(struct gpio_in g, int32_t pull_up);
extern uint8_t gpio_in_read(struct gpio_in g);
extern struct gpio_out gpio_out_setup(uint32_t pin, uint32_t val);
extern void gpio_out_reset(struct gpio_out g, uint32_t val);
extern void gpio_out_toggle_noirq(struct gpio_out g);
extern void gpio_out_write(struct gpio_out g, uint32_t val);

static struct task_wake tmcuart_wake;

uint_fast8_t tmcuart_send_event(struct timer *timer);
uint_fast8_t tmcuart_send_sync_event(struct timer *timer);
uint_fast8_t tmcuart_send_end_event(struct timer *timer);
uint_fast8_t tmcuart_read_event(struct timer *timer);
uint_fast8_t tmcuart_read_sync_event(struct timer *timer);

static inline void tmcuart_reset_tx(struct tmcuart_s *t) {
    if (t->flags & TUF_SINGLE_WIRE)
        gpio_out_reset(t->tx_pin, 1);
    else
        gpio_out_write(t->tx_pin, 1);
}

static inline uint_fast8_t tmcuart_finish(struct tmcuart_s *t) {
    tmcuart_reset_tx(t);
    t->flags = (t->flags & (TUF_PULL_UP | TUF_SINGLE_WIRE))
               | TUF_LAST_BIT | TUF_REPORT;
    sched_wake_task(&tmcuart_wake);
    return SF_DONE;
}

// ADDRESS: MCU 0x0800418c
// ADDRESS: EBOARD 0x08013a18
void command_config_tmcuart(uint32_t *args) {
    struct tmcuart_s *t = oid_alloc(args[0], command_config_tmcuart, sizeof(*t));
    uint32_t rx_pin = args[1];
    uint8_t pull_up = args[2];
    uint32_t tx_pin = args[3];
    t->rx_pin = gpio_in_setup(rx_pin, !!pull_up);
    t->tx_pin = gpio_out_setup(tx_pin, 1);
    uint8_t flags = TUF_LAST_BIT | (pull_up ? TUF_PULL_UP : 0);
    t->cfg_bit_time = args[4];
    if (rx_pin == tx_pin)
        flags |= TUF_SINGLE_WIRE;
    t->flags = flags;
}

/* 0x08004204 (near-match: 138/140 B, cmp r3,lr vs cmp lr,r3) */
uint_fast8_t tmcuart_send_event(struct timer *timer) {
    struct tmcuart_s *t = container_of(timer, struct tmcuart_s, timer);
    gpio_out_toggle_noirq(t->tx_pin);
    uint8_t next_bit = (t->flags ^= TUF_LAST_BIT) & TUF_LAST_BIT;
    uint8_t pos = t->pos + 1;
    uint8_t write_count = t->write_count;
    uint32_t bit_time = t->bit_time;
    uint32_t next_time = bit_time;
    while (pos < write_count) {
        uint8_t bit = (t->data[pos / 8] >> (pos % 8)) & 1;
        if (next_bit != bit) {
            t->pos = pos;
            t->timer.waketime += next_time;
            return SF_RESCHEDULE;
        }
        pos++;
        next_time += bit_time;
    }
    t->timer.waketime += next_time;
    t->timer.func = tmcuart_send_end_event;
    return SF_RESCHEDULE;
}

// ADDRESS: MCU 0x08004290
// ADDRESS: EBOARD 0x08013b1c
uint_fast8_t tmcuart_send_sync_event(struct timer *timer) {
    struct tmcuart_s *t = container_of(timer, struct tmcuart_s, timer);
    gpio_out_toggle_noirq(t->tx_pin);
    uint32_t curtime = timer_read_time();
    uint8_t pos = t->pos + 1;
    t->flags ^= TUF_LAST_BIT;
    t->pos = pos;
    if (pos == 1) {
        t->bit_time = curtime - t->timer.waketime;
    } else if (pos > 4) {
        int32_t diff = curtime - (t->timer.waketime + t->bit_time);
        uint32_t bit_time = t->cfg_bit_time + (diff + 2) / 4;
        t->bit_time = bit_time;
        t->timer.waketime += diff + bit_time;
        t->timer.func = tmcuart_send_event;
        return SF_RESCHEDULE;
    }
    t->timer.waketime += t->cfg_bit_time;
    return SF_RESCHEDULE;
}

// ADDRESS: MCU 0x080042f8
// ADDRESS: EBOARD 0x08013b84
uint_fast8_t tmcuart_send_end_event(struct timer *timer) {
    struct tmcuart_s *t = container_of(timer, struct tmcuart_s, timer);
    if (!t->read_count)
        return tmcuart_finish(t);
    if (t->flags & TUF_SINGLE_WIRE)
        gpio_in_reset(t->rx_pin, t->flags & TUF_PULL_UP);
    t->pos = 0;
    t->timer.waketime += t->bit_time * 4;
    t->timer.func = tmcuart_read_sync_event;
    return SF_RESCHEDULE;
}

// ADDRESS: MCU 0x0800436c
// ADDRESS: EBOARD 0x08013bf8
uint_fast8_t tmcuart_read_event(struct timer *timer) {
    struct tmcuart_s *t = container_of(timer, struct tmcuart_s, timer);
    uint8_t v = gpio_in_read(t->rx_pin);
    uint8_t pos = t->pos;
    uint8_t *d = &t->data[pos / 8];
    uint8_t mask = 1 << (pos % 8);
    uint8_t data = *d;
    if (v)
        data |= mask;
    else
        data &= ~mask;
    *d = data;
    pos++;
    if (pos >= t->read_count)
        return tmcuart_finish(t);
    t->pos = pos;
    t->timer.waketime += t->bit_time;
    return SF_RESCHEDULE;
}

// ADDRESS: MCU 0x080043f0
// ADDRESS: EBOARD 0x08013c7c
uint_fast8_t tmcuart_read_sync_event(struct timer *timer) {
    struct tmcuart_s *t = container_of(timer, struct tmcuart_s, timer);
    uint8_t v = gpio_in_read(t->rx_pin);
    if (v) {
        t->flags |= TUF_READ_SYNC;
    } else if (t->flags & TUF_READ_SYNC) {
        t->pos = 0;
        t->timer.func = tmcuart_read_event;
        return tmcuart_read_event(timer);
    }
    uint8_t pos = t->pos;
    t->pos = pos + 1;
    if (pos >= 64) {
        t->read_count = 0;
        return tmcuart_finish(t);
    }
    t->timer.waketime += t->bit_time;
    return SF_RESCHEDULE;
}

// ADDRESS: MCU 0x08004474
// ADDRESS: EBOARD 0x08013d00
void command_tmcuart_send(uint32_t *args) {
    struct tmcuart_s *t = oid_lookup(args[0], command_config_tmcuart);
    if (t->flags & TUF_ACTIVE)
        return;
    uint8_t write_len = args[1];
    uint8_t *write = command_decode_ptr(args[2]);
    uint8_t read_len = args[3];
    if (write_len > sizeof(t->data) || read_len > sizeof(t->data)) {
        ff_shutdown_code = 2;
        sched_shutdown(lookup_static_string_id("tmcuart data too large"));
    }
    memcpy(t->data, write, write_len);
    t->flags = (t->flags & (TUF_LAST_BIT | TUF_PULL_UP | TUF_SINGLE_WIRE))
               | TUF_ACTIVE;
    t->pos = 0;
    t->write_count = write_len * 8;
    t->read_count = read_len * 8;
    if (write_len && (t->data[0] & 0x3f) == 0x2a) {
        t->timer.func = tmcuart_send_sync_event;
    } else {
        t->bit_time = t->cfg_bit_time;
        t->timer.func = tmcuart_send_event;
    }
    irq_disable();
    t->timer.waketime = timer_read_time() + timer_from_us(200);
    sched_add_timer(&t->timer);
    irq_enable();
}

// ADDRESS: MCU 0x08004524
// ADDRESS: EBOARD 0x08013db0
void tmcuart_task(void) {
    if (!sched_check_wake(&tmcuart_wake))
        return;
    uint8_t i;
    struct tmcuart_s *t;
    for (i = 0xff; (t = oid_next(&i, command_config_tmcuart)); ) {
        if (!(t->flags & TUF_REPORT))
            continue;
        irq_disable();
        t->flags &= ~TUF_REPORT;
        irq_enable();
        command_sendf(lookup_encoder("tmcuart_response oid=%c read=%*s"),
                      i, t->read_count / 8, t->data);
    }
}

// ADDRESS: MCU 0x08004594
// ADDRESS: EBOARD 0x08013e20
void tmcuart_shutdown(void) {
    uint8_t i;
    struct tmcuart_s *t;
    for (i = 0xff; (t = oid_next(&i, command_config_tmcuart)); ) {
        tmcuart_reset_tx(t);
        t->flags = (t->flags & (TUF_PULL_UP | TUF_SINGLE_WIRE)) | TUF_LAST_BIT;
    }
}
