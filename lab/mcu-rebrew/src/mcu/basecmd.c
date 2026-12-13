#include <string.h>
#include "klipper_mcu.h"

struct move_node {
    struct move_node *next;
};

struct move_queue_head {
    struct move_node *first;
    struct move_node *last;
};

struct oid_s {
    void *type;
    void *data;
};

extern void *dynalloc_start(void);
extern uint32_t timer_from_us(uint32_t us);
extern void *dynalloc_pos;
extern struct move_node *move_free_list;
extern void *move_list;
extern uint16_t move_count;
extern uint8_t move_item_size;
extern uint8_t oid_count;
extern struct oid_s *oids;
extern uint32_t config_crc;
extern uint32_t stats_count;
extern uint32_t stats_sum;
extern uint32_t stats_sumsq;
extern uint32_t uptime_high;
extern uint32_t uptime_clock;
extern const uint32_t command_identify_size;
extern const uint8_t command_identify_data[];

// ADDRESS: MCU 0x08000b90
// ADDRESS: EBOARD 0x08010510
void __attribute__((noreturn)) move_queue_setup_shutdown(void) {
    ff_shutdown_code = 43;
    sched_shutdown(lookup_static_string_id("Invalid move request size"));
}

// ADDRESS: MCU 0x08000bac
// ADDRESS: EBOARD 0x0801052c
void alloc_init(void) {
    dynalloc_pos = (void *)(((uintptr_t)dynalloc_start() + 3) & ~3);
}

// ADDRESS: MCU 0x08000bc4
// ADDRESS: EBOARD 0x08010544
void *alloc_chunk(uint32_t size) {
    if (dynalloc_pos + size > dynalloc_end()) {
        ff_shutdown_code = 40;
        sched_shutdown(lookup_static_string_id("alloc_chunk failed"));
    }
    void *data = dynalloc_pos;
    dynalloc_pos += (size + 3) & ~3;
    memset(data, 0, size);
    return data;
}

// ADDRESS: MCU 0x08000c0c
// ADDRESS: EBOARD 0x0801058c
void move_free(void *m) {
    struct move_node *mf = m;
    mf->next = move_free_list;
    move_free_list = mf;
}

// ADDRESS: MCU 0x08000c1c
// ADDRESS: EBOARD 0x0801059c
void *move_alloc(void) {
    irq_disable();
    struct move_node *mf = move_free_list;
    if (!mf) {
        ff_shutdown_code = 42;
        sched_shutdown(lookup_static_string_id("Move queue overflow"));
    }
    move_free_list = mf->next;
    irq_enable();
    return mf;
}

// ADDRESS: MCU 0x08000c50
// ADDRESS: EBOARD 0x080105d0
int move_queue_empty(struct move_queue_head *mh) {
    return mh->first == (struct move_node *)0;
}

// ADDRESS: MCU 0x08000c5c
// ADDRESS: EBOARD 0x080105dc
struct move_node *move_queue_first(struct move_queue_head *mh) {
    return mh->first;
}

// ADDRESS: MCU 0x08000c60
// ADDRESS: EBOARD 0x080105e0
int move_queue_push(struct move_node *m, struct move_queue_head *mh) {
    m->next = (struct move_node *)0;
    if (mh->first) {
        mh->last->next = m;
        mh->last = m;
        return 0;
    }
    mh->first = mh->last = m;
    return 1;
}

// ADDRESS: MCU 0x08000c7c
// ADDRESS: EBOARD 0x080105fc
struct move_node *move_queue_pop(struct move_queue_head *mh) {
    struct move_node *m = mh->first;
    mh->first = m->next;
    return m;
}

// ADDRESS: MCU 0x08000c88
// ADDRESS: EBOARD 0x08010608
void move_queue_clear(struct move_queue_head *mh) {
    mh->first = (struct move_node *)0;
}

// ADDRESS: MCU 0x08000c90
// ADDRESS: EBOARD 0x08010610
void move_queue_setup(struct move_queue_head *mh, int size) {
    mh->first = (struct move_node *)0;
    mh->last = (struct move_node *)0;
    if (size > 255 || move_count)
        move_queue_setup_shutdown();
    if (size > move_item_size)
        move_item_size = size;
}

void __attribute__((noinline)) move_free_init(void) {
    uint32_t count = move_count;
    if (!count)
        return;
    count--;
    void *m0;
    void *m;
    if (count) {
        m0 = move_list;
        uint8_t item_size = move_item_size;
        m = m0;
        uint32_t i;
        for (i = 0; i < count; i++) {
            struct move_node *mf = m;
            m += item_size;
            mf->next = m;
        }
    } else {
        m0 = move_list;
        m = m0;
    }
    struct move_node *mf = m;
    mf->next = (struct move_node *)0;
    move_free_list = m0;
}

// ADDRESS: MCU 0x08000d0c
// ADDRESS: EBOARD 0x0801068c
void *oid_lookup(uint8_t oid, void *type) {
    if (oid >= oid_count || type != oids[oid].type) {
        ff_shutdown_code = 45;
        sched_shutdown(lookup_static_string_id("Invalid oid type"));
    }
    return oids[oid].data;
}

// ADDRESS: MCU 0x08000d4c
// ADDRESS: EBOARD 0x080106cc
void *oid_alloc(uint8_t oid, void *type, uint16_t size) {
    if (oid >= oid_count || oids[oid].type || move_count) {
        ff_shutdown_code = 46;
        sched_shutdown(lookup_static_string_id("Can't assign oid"));
    }
    oids[oid].type = type;
    void *data = alloc_chunk(size);
    oids[oid].data = data;
    return data;
}

// ADDRESS: MCU 0x08000da4
// ADDRESS: EBOARD 0x08010724
void *oid_next(uint8_t *i, void *type) {
    uint8_t oid = *i;
    for (;;) {
        oid++;
        if (oid >= oid_count)
            return (void *)0;
        struct oid_s *o = &oids[oid];
        if (o->type == type) {
            *i = oid;
            return o->data;
        }
    }
}

// ADDRESS: MCU 0x08000de8
// ADDRESS: EBOARD 0x08010768
void command_allocate_oids(uint32_t *args) {
    if (oids) {
        ff_shutdown_code = 47;
        sched_shutdown(lookup_static_string_id("oids already allocated"));
    }
    uint8_t count = args[0];
    oids = alloc_chunk(sizeof(oids[0]) * count);
    oid_count = count;
}

// ADDRESS: MCU 0x08000e24
// ADDRESS: EBOARD 0x080107a4
void command_get_config(uint32_t *args) {
    (void)args;
    command_sendf(lookup_encoder("config is_config=%c crc=%u is_shutdown=%c move_count=%hu"),
                  move_count != 0, config_crc, sched_is_shutdown(), move_count);
}

static inline void *alloc_chunks_loop(void *pos, void *end, uint8_t item_size, uint32_t *pcount) {
    uint32_t count = 0;
    do {
        if (__builtin_expect_with_probability(end < pos + item_size, 0, 0.99)) {
            if (!count) {
                ff_shutdown_code = 41;
                sched_shutdown(lookup_static_string_id("alloc_chunks failed"));
            }
            break;
        }
        pos += item_size;
#ifdef BOARD_EBOARD
    } while (__builtin_expect_with_probability(++count < 2048, 1, 0.9));
#else
    } while (__builtin_expect_with_probability(++count < 1024, 1, 0.9));
#endif
    *pcount = count;
    return pos;
}

// ADDRESS: MCU 0x08000e68
// ADDRESS: EBOARD 0x080107e8
void command_finalize_config(uint32_t *args) {
    if (move_count) {
        ff_shutdown_code = 44;
        sched_shutdown(lookup_static_string_id("Already finalized"));
    }
    uint8_t item_size = move_item_size;
    if (item_size < sizeof(struct move_node)) {
        item_size = sizeof(struct move_node);
        move_item_size = item_size;
    }
    void *pos = dynalloc_pos;
    void *end = dynalloc_end();
    uint32_t count;
    pos = alloc_chunks_loop(pos, end, item_size, &count);
    move_list = alloc_chunk(pos - dynalloc_pos);
    move_count = count;
    move_free_init();
    config_crc = args[0];
}

// ADDRESS: MCU 0x08000f08
// ADDRESS: EBOARD 0x08010888
void command_get_clock(uint32_t *args) {
    (void)args;
    command_sendf(lookup_encoder("clock clock=%u"), timer_read_time());
}

// ADDRESS: MCU 0x08000f28
// ADDRESS: EBOARD 0x080108a8
void command_get_uptime(uint32_t *args) {
    (void)args;
    uint32_t cur = timer_read_time();
    uint32_t high = uptime_high + (cur < uptime_clock);
    command_sendf(lookup_encoder("uptime high=%u clock=%u"), high, cur);
}

// ADDRESS: MCU 0x08000f64
// ADDRESS: EBOARD 0x080108e4
void stats_update(uint32_t start, uint32_t cur) {
    static uint32_t last_clock;
    (void)last_clock;
    uint32_t diff = cur - start;
    stats_count++;
    stats_sum += diff;
    uint32_t nextsumsq;
    if (diff <= 0xffff)
        nextsumsq = stats_sumsq + ((diff * diff + 0xff) >> 8);
    else if (diff < 0x100000)
        nextsumsq = stats_sumsq + diff * ((diff + 0xff) >> 8);
    else
        nextsumsq = 0xffffffff;
    if (nextsumsq < stats_sumsq)
        nextsumsq = 0xffffffff;
    stats_sumsq = nextsumsq;

    if (timer_is_before(cur, uptime_clock + timer_from_us(5000000)))
        return;
    command_sendf(lookup_encoder("stats count=%u sum=%u sumsq=%u"),
                  stats_count, stats_sum, stats_sumsq);
    if (cur < uptime_clock)
        uptime_high++;
    uptime_clock = cur;
    stats_count = stats_sum = stats_sumsq = 0;
}

// ADDRESS: MCU 0x08001020
// ADDRESS: EBOARD 0x080109a0
void command_emergency_stop(uint32_t *args) {
    (void)args;
    ff_shutdown_code = 49;
    sched_shutdown(lookup_static_string_id("Command request"));
}

// ADDRESS: MCU 0x0800103c
// ADDRESS: EBOARD 0x080109bc
void command_clear_shutdown(uint32_t *args) {
    (void)args;
    sched_clear_shutdown();
}

// ADDRESS: MCU 0x08001040
// ADDRESS: EBOARD 0x080109c0
void command_identify(uint32_t *args) {
    uint32_t offset = args[0];
    uint8_t count = args[1];
    uint32_t size = command_identify_size;
    if (offset >= size)
        count = 0;
    else if (offset + count > size)
        count = size - offset;
    command_sendf(lookup_encoder("identify_response offset=%u data=%.*s"),
                  offset, count, &command_identify_data[offset]);
}
