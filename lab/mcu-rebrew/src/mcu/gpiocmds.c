#include "klipper_mcu.h"

struct gpio_out {
    void *regs;
    uint32_t bit;
};

struct move_node {
    struct move_node *next;
};

struct move_queue_head {
    struct move_node *first;
    struct move_node *last;
};

struct digital_move {
    struct move_node node;
    uint32_t waketime;
    uint32_t on_duration;
};

struct digital_out_s {
    struct timer timer;         /* 0x00..0x0B */
    uint32_t on_duration;       /* 0x0C */
    uint32_t off_duration;      /* 0x10 */
    uint32_t end_time;          /* 0x14 */
    volatile struct gpio_out pin; /* 0x18..0x1F */
    uint32_t max_duration;      /* 0x20 */
    uint32_t cycle_time;        /* 0x24 */
    struct move_queue_head mq;  /* 0x28..0x2F */
    uint8_t flags;              /* 0x30 */
};

enum {
    DF_ON = 1 << 0,
    DF_TOGGLING = 1 << 1,
    DF_CHECK_END = 1 << 2,
    DF_DEFAULT_ON = 1 << 4,
};

extern void *oid_alloc(uint8_t oid, void *type, uint16_t size);
extern void *oid_lookup(uint8_t oid, void *type);
extern void *oid_next(uint8_t *i, void *type);
extern void move_queue_setup(struct move_queue_head *mh, int size);
extern int move_queue_empty(struct move_queue_head *mh);
extern struct move_node *move_queue_first(struct move_queue_head *mh);
extern int move_queue_push(struct move_node *m, struct move_queue_head *mh);
extern struct move_node *move_queue_pop(struct move_queue_head *mh);
extern void move_queue_clear(struct move_queue_head *mh);
extern void *move_alloc(void);
extern void move_free(void *m);
extern void sched_del_timer(struct timer *t);
extern void sched_add_timer(struct timer *t);
extern struct gpio_out gpio_out_setup(uint32_t pin, uint32_t val);
extern void gpio_out_write(struct gpio_out g, uint32_t val);
extern void gpio_out_toggle_noirq(struct gpio_out g);

static uint_fast8_t digital_toggle_event(struct timer *t);

// ADDRESS: MCU 0x0800191c
// ADDRESS: EBOARD 0x08011280
void command_config_digital_out(uint32_t *args) {
    struct gpio_out pin = gpio_out_setup(args[1], !!args[2]);
    struct digital_out_s *d = oid_alloc(args[0], command_config_digital_out, sizeof(*d));
    d->pin = pin;
    uint8_t flags = args[2] ? DF_ON : 0;
    if (args[3])
        flags |= DF_DEFAULT_ON;
    d->flags = flags;
    d->max_duration = args[4];
    move_queue_setup(&d->mq, sizeof(struct digital_move));
}

/* 0x08001978 / 0x080112dc (draft: 348/380 B) */
static uint_fast8_t digital_load_event(struct timer *t) {
    struct digital_out_s *d = (struct digital_out_s *)t;
    if (move_queue_empty(&d->mq)) {
        ff_shutdown_code = 29;
        sched_shutdown(lookup_static_string_id("Missed scheduling of next digital out event"));
    }
    struct move_node *mn = move_queue_pop(&d->mq);
    struct digital_move *m = (struct digital_move *)mn;
    uint32_t on_duration = m->on_duration;
    uint8_t flags = on_duration ? DF_ON : 0;
    gpio_out_write(d->pin, flags);
    move_free(m);

    uint32_t end_time = 0;
    if (on_duration && on_duration < d->cycle_time) {
        flags |= DF_TOGGLING;
        if (d->max_duration) {
            flags |= DF_CHECK_END;
            end_time = d->timer.waketime + d->max_duration;
        }
    } else if (!on_duration != !(d->flags & DF_DEFAULT_ON)) {
        if (d->max_duration) {
            flags |= DF_CHECK_END;
            end_time = d->timer.waketime + d->max_duration;
        }
    }

    if (!move_queue_empty(&d->mq)) {
        struct move_node *nn = move_queue_first(&d->mq);
        struct digital_move *nm = (struct digital_move *)nn;
        uint32_t wake = nm->waketime;
        if (flags & DF_CHECK_END && timer_is_before(end_time, wake)) {
            ff_shutdown_code = 30;
            sched_shutdown(lookup_static_string_id("Scheduled digital out event will exceed max_duration"));
        }
        flags |= DF_CHECK_END;
        end_time = wake;
    }

    d->flags = (d->flags & DF_DEFAULT_ON) | flags;
    d->end_time = end_time;

    if (flags & DF_TOGGLING) {
        uint32_t wake = d->timer.waketime + on_duration;
        if (!(flags & DF_CHECK_END) || timer_is_before(wake, end_time)) {
            d->timer.func = digital_toggle_event;
            d->timer.waketime = wake;
            d->on_duration = on_duration;
            d->off_duration = d->cycle_time - on_duration;
            return 1;
        }
    }
    if (flags & DF_CHECK_END) {
        d->timer.waketime = end_time;
        return 1;
    }
    return 0;
}

// ADDRESS: MCU 0x08001af4
// ADDRESS: EBOARD 0x08011458
static uint_fast8_t digital_toggle_event(struct timer *t) {
    struct digital_out_s *d = (struct digital_out_s *)t;
    gpio_out_toggle_noirq(d->pin);
    uint8_t flags = d->flags ^ DF_ON;
    d->flags = flags;
    uint32_t wake = d->timer.waketime;
    if (flags & DF_ON)
        wake += d->on_duration;
    else
        wake += d->off_duration;
    if (flags & DF_CHECK_END && !timer_is_before(wake, d->end_time)) {
        d->timer.func = digital_load_event;
        wake = d->end_time;
    }
    d->timer.waketime = wake;
    return 1;
}

// ADDRESS: MCU 0x08001b44
// ADDRESS: EBOARD 0x080114a8
void command_set_digital_out_pwm_cycle(uint32_t *args) {
    struct digital_out_s *d = oid_lookup(args[0], command_config_digital_out);
    irq_disable();
    if (!move_queue_empty(&d->mq)) {
        ff_shutdown_code = 31;
        sched_shutdown(lookup_static_string_id("Can not set soft pwm cycle ticks while updates pending"));
    }
    d->cycle_time = args[1];
    irq_enable();
}

// ADDRESS: MCU 0x08001b88
// ADDRESS: EBOARD 0x080114ec
void command_queue_digital_out(uint32_t *args) {
    struct digital_out_s *d = oid_lookup(args[0], command_config_digital_out);
    struct digital_move *m = move_alloc();
    uint32_t time = args[1];
    m->waketime = time;
    m->on_duration = args[2];

    irq_disable();
    int need_add_timer = move_queue_push(&m->node, &d->mq);
    if (need_add_timer) {
        uint8_t flags = d->flags;
        if (flags & DF_CHECK_END && timer_is_before(d->end_time, time)) {
            ff_shutdown_code = 32;
            sched_shutdown(lookup_static_string_id("Scheduled digital out event will exceed max_duration"));
        }
        d->flags = flags | DF_CHECK_END;
        d->end_time = time;
        if (!(flags & DF_TOGGLING) || !timer_is_before(d->timer.waketime, time)) {
            sched_del_timer(&d->timer);
            d->timer.func = digital_load_event;
            d->timer.waketime = time;
            sched_add_timer(&d->timer);
        }
    }
    irq_enable();
}

// ADDRESS: MCU 0x08001c24
// ADDRESS: EBOARD 0x08011588
void command_update_digital_out(uint32_t *args) {
    struct digital_out_s *d = oid_lookup(args[0], command_config_digital_out);
    sched_del_timer(&d->timer);
    if (!move_queue_empty(&d->mq)) {
        ff_shutdown_code = 33;
        sched_shutdown(lookup_static_string_id("update_digital_out not valid with active queue"));
    }
    uint8_t value = args[1];
    uint8_t flags = d->flags;
    uint8_t on = value ? DF_ON : 0;
    gpio_out_write(d->pin, on);
    if (!value != !(flags & DF_DEFAULT_ON) && d->max_duration) {
        uint32_t end_time = timer_read_time() + d->max_duration;
        d->flags = (flags & DF_DEFAULT_ON) | on | DF_CHECK_END;
        d->timer.func = digital_load_event;
        d->timer.waketime = end_time;
        d->end_time = end_time;
        sched_add_timer(&d->timer);
    } else {
        d->flags = (flags & DF_DEFAULT_ON) | on;
    }
}

// ADDRESS: MCU 0x08001cc4
// ADDRESS: EBOARD 0x08011628
void digital_out_shutdown(void) {
    uint8_t i = -1;
    struct digital_out_s *d;
    while ((d = oid_next(&i, command_config_digital_out)) != (struct digital_out_s *)0) {
        gpio_out_write(d->pin, d->flags & DF_DEFAULT_ON);
        d->flags = (d->flags & DF_DEFAULT_ON) ? (DF_ON | DF_DEFAULT_ON) : 0;
        move_queue_clear(&d->mq);
    }
}

// ADDRESS: MCU 0x08001d18
// ADDRESS: EBOARD 0x0801167c
void command_set_digital_out(uint32_t *args) {
    gpio_out_setup(args[0], args[1]);
}
