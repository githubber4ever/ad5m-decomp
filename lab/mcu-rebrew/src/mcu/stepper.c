#include "klipper_mcu.h"
#include <stddef.h>

#define container_of(ptr, type, member) \
    ((type *)((char *)(ptr) - offsetof(type, member)))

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

struct trsync;
struct trsync_signal {
    struct trsync_signal *next;
    void (*func)(struct trsync_signal *tss, uint8_t reason);
};

struct stepper_move {
    struct move_node node;      /* 0x00..0x03 */
    uint32_t interval;          /* 0x04 */
    int16_t add;                /* 0x08 */
    uint16_t count;             /* 0x0A */
    uint8_t flags;              /* 0x0C */
};

struct stepper {
    struct timer time;          /* 0x00..0x0B */
    uint32_t interval;          /* 0x0C */
    int16_t add;                /* 0x10 */
    uint16_t reserved12;        /* 0x12 alignment gap before count (Klipper stepper.h) */
    uint32_t count;             /* 0x14 */
    uint32_t next_step_time;    /* 0x18 */
    uint32_t step_pulse_ticks;  /* 0x1C */
    struct gpio_out step_pin;   /* 0x20..0x27 */
    struct gpio_out dir_pin;    /* 0x28..0x2F */
    uint32_t position;          /* 0x30 */
    struct move_queue_head mq;  /* 0x34..0x3B */
    struct trsync_signal stop_signal; /* 0x3C..0x43 */
    uint8_t flags;              /* 0x44 */
};

/* Layout pins vs upstream Klipper stepper.c (oid_alloc sizeof(*s),
 * move_queue_setup sizeof(stepper_move)): stepper is 72B with flags
 * at +0x44, stepper_move is 16B with flags at +0x0c. */
_Static_assert(sizeof(struct stepper_move) == 16, "stepper_move size");
_Static_assert(offsetof(struct stepper_move, flags) == 0x0c,
               "stepper_move flags offset");
_Static_assert(sizeof(struct stepper) == 72, "stepper size");
_Static_assert(offsetof(struct stepper, flags) == 0x44, "stepper flags offset");
_Static_assert(offsetof(struct stepper, step_pin) == 0x20, "stepper step_pin");
_Static_assert(offsetof(struct stepper, stop_signal) == 0x3c,
               "stepper stop_signal offset");

enum {
    SF_LAST_DIR = 1 << 0,
    SF_NEXT_DIR = 1 << 1,
    SF_INVERT_STEP = 1 << 2,
    SF_NEED_RESET = 1 << 3,
    SF_SINGLE_SCHED = 1 << 4,
};

enum {
    MF_DIR = 1 << 0,
};

#define POSITION_BIAS 0x40000000
#define SF_DONE 0
#define SF_RESCHEDULE 1

extern void *oid_lookup(uint8_t oid, void *type);
extern void *oid_alloc(uint8_t oid, void *type, uint16_t size);
extern struct trsync *trsync_oid_lookup(uint8_t oid);
extern void trsync_add_signal(struct trsync *ts, struct trsync_signal *tss,
                              void (*func)(struct trsync_signal *, uint8_t));
extern void sched_del_timer(struct timer *t);
extern void sched_add_timer(struct timer *t);
extern uint32_t timer_from_us(uint32_t us);

extern int move_queue_empty(struct move_queue_head *mh);
extern struct move_node *move_queue_pop(struct move_queue_head *mh);
extern int move_queue_push(struct move_node *m, struct move_queue_head *mh);
extern void move_queue_setup(struct move_queue_head *mh, int size);
extern void *move_alloc(void);
extern void move_free(void *m);

extern struct gpio_out gpio_out_setup(uint32_t pin, uint32_t val);
extern void gpio_out_toggle_noirq(struct gpio_out g);
extern void gpio_out_write(struct gpio_out g, uint32_t val);

void command_config_stepper(uint32_t *args);
void stepper_stop(struct trsync_signal *tss, uint8_t reason);

// ADDRESS: MCU 0x08003a9c
// ADDRESS: EBOARD 0x080133e4
uint_fast8_t __attribute__((noinline)) stepper_load_next(struct stepper *s) {
    if (move_queue_empty(&s->mq)) {
        s->count = 0;
        return SF_DONE;
    }
    struct move_node *mn = move_queue_pop(&s->mq);
    struct stepper_move *m = container_of(mn, struct stepper_move, node);
    s->add = m->add;
    s->interval = m->interval + m->add;
    if (s->flags & SF_SINGLE_SCHED) {
        s->time.waketime += m->interval;
        s->count = m->count;
    } else {
        s->next_step_time += m->interval;
        s->time.waketime = s->next_step_time;
        s->count = (uint32_t)m->count << 1;
    }
    if (m->flags & MF_DIR) {
        s->position = -s->position + m->count;
        gpio_out_toggle_noirq(s->dir_pin);
    } else {
        s->position += m->count;
    }
    move_free(m);
    return SF_RESCHEDULE;
}

// ADDRESS: MCU 0x08003b18
// ADDRESS: EBOARD 0x08013460
uint_fast8_t stepper_event_full(struct timer *t) {
    struct stepper *s = container_of(t, struct stepper, time);
    gpio_out_toggle_noirq(s->step_pin);
    uint32_t curtime = timer_read_time();
    uint32_t min_next_time = curtime + s->step_pulse_ticks;
    s->count--;
    if (__builtin_expect(s->count & 1, 1)) {
        s->time.waketime = min_next_time;
        return SF_RESCHEDULE;
    }
    if (__builtin_expect(!!s->count, 1)) {
        s->next_step_time += s->interval;
        s->interval += s->add;
        if (timer_is_before(s->next_step_time, min_next_time)) {
            s->time.waketime = min_next_time;
        } else {
            s->time.waketime = s->next_step_time;
        }
        return SF_RESCHEDULE;
    }
    uint_fast8_t ret = stepper_load_next(s);
    if (ret == SF_DONE || !timer_is_before(s->time.waketime, min_next_time))
        return ret;
    int32_t diff = s->time.waketime - min_next_time;
    if (diff < (int32_t)-timer_from_us(1000)) {
        ff_shutdown_code = 14;
        sched_shutdown(lookup_static_string_id("Stepper too far in past"));
    }
    s->time.waketime = min_next_time;
    return SF_RESCHEDULE;
}

// ADDRESS: MCU 0x08003bac
// ADDRESS: EBOARD 0x080134f4
void command_config_stepper(uint32_t *args) {
    struct stepper *s = oid_alloc(args[0], command_config_stepper, sizeof(*s));
    int_fast8_t invert_step = args[3];
    s->flags = invert_step > 0 ? SF_INVERT_STEP : 0;
    s->step_pin = gpio_out_setup(args[1], s->flags);
    s->dir_pin = gpio_out_setup(args[2], 0);
    s->position = -POSITION_BIAS;
    s->step_pulse_ticks = args[4];
    move_queue_setup(&s->mq, sizeof(struct stepper_move));
    if (!s->step_pulse_ticks && invert_step < 0)
        s->flags |= SF_SINGLE_SCHED;
    else
        s->time.func = stepper_event_full;
}

// ADDRESS: MCU 0x08003c84
// ADDRESS: EBOARD 0x080135cc
void stepper_stop(struct trsync_signal *tss, uint8_t reason) {
    (void)reason;
    struct stepper *s = container_of(tss, struct stepper, stop_signal);
    sched_del_timer(&s->time);
    s->time.waketime = 0;
    s->next_step_time = 0;
    int32_t pos = s->position;
    if (s->flags & SF_SINGLE_SCHED)
        pos -= s->count;
    else
        pos -= s->count / 2;
    if (pos > 0)
        pos = -pos;
    s->position = pos;
    s->count = 0;
    s->flags = (s->flags & (SF_INVERT_STEP | SF_SINGLE_SCHED)) | SF_NEED_RESET;
    gpio_out_write(s->dir_pin, 0);
    if (!(s->flags & SF_SINGLE_SCHED))
        gpio_out_write(s->step_pin, s->flags & SF_INVERT_STEP);
    while (!move_queue_empty(&s->mq)) {
        struct move_node *mn = move_queue_pop(&s->mq);
        move_free(mn);
    }
}

// ADDRESS: MCU 0x08003d08
// ADDRESS: EBOARD 0x08013650
uint_fast8_t stepper_event_edge(struct timer *t) {
    struct stepper *s = container_of(t, struct stepper, time);
    gpio_out_toggle_noirq(s->step_pin);
    uint32_t count = s->count - 1;
    if (count) {
        s->count = count;
        s->time.waketime += s->interval;
        s->interval += s->add;
        return SF_RESCHEDULE;
    }
    return stepper_load_next(s);
}

// ADDRESS: MCU 0x08003d40
// ADDRESS: EBOARD 0x08013688
void command_queue_step(uint32_t *args) {
    struct stepper *s = oid_lookup(args[0], command_config_stepper);
    struct stepper_move *m = move_alloc();
    m->interval = args[1];
    m->count = args[2];
    if (!m->count) {
        ff_shutdown_code = 15;
        sched_shutdown(lookup_static_string_id("Invalid count parameter"));
    }
    m->add = args[3];
    m->flags = 0;
    irq_disable();
    uint8_t flags = s->flags;
    if (!!(flags & SF_LAST_DIR) != !!(flags & SF_NEXT_DIR)) {
        flags ^= SF_LAST_DIR;
        m->flags |= MF_DIR;
    }
    if (s->count) {
        s->flags = flags;
        move_queue_push(&m->node, &s->mq);
    } else if (flags & SF_NEED_RESET) {
        move_free(m);
    } else {
        s->flags = flags;
        move_queue_push(&m->node, &s->mq);
        stepper_load_next(s);
        sched_add_timer(&s->time);
    }
    irq_enable();
}

// ADDRESS: MCU 0x08003df0
// ADDRESS: EBOARD 0x08013738
void command_set_next_step_dir(uint32_t *args) {
    struct stepper *s = oid_lookup(args[0], command_config_stepper);
    uint8_t nextdir = args[1] ? SF_NEXT_DIR : 0;
    irq_disable();
    s->flags = (s->flags & ~SF_NEXT_DIR) | nextdir;
    irq_enable();
}

// ADDRESS: MCU 0x08003e28
// ADDRESS: EBOARD 0x08013770
void command_reset_step_clock(uint32_t *args) {
    struct stepper *s = oid_lookup(args[0], command_config_stepper);
    uint32_t waketime = args[1];
    irq_disable();
    if (s->count) {
        ff_shutdown_code = 16;
        sched_shutdown(lookup_static_string_id("Can't reset time when stepper active"));
    }
    uint32_t flags = s->flags & ~SF_NEED_RESET;
    s->time.waketime = waketime;
    s->next_step_time = waketime;
    __atomic_signal_fence(__ATOMIC_SEQ_CST);
    s->flags = flags;
    irq_enable();
}

// ADDRESS: MCU 0x08003e74
// ADDRESS: EBOARD 0x080137bc
void command_stepper_get_position(uint32_t *args) {
    uint8_t oid = args[0];
    struct stepper *s = oid_lookup(oid, command_config_stepper);
    irq_disable();
    uint32_t position = s->position;
    if (s->flags & SF_SINGLE_SCHED)
        position -= s->count;
    else
        position -= s->count / 2;
    irq_enable();
    if (position & 0x80000000)
        position = -position;
    command_sendf(lookup_encoder("stepper_position oid=%c pos=%i"),
                  oid, (int32_t)(position - POSITION_BIAS));
}

// ADDRESS: MCU 0x08003ec0
// ADDRESS: EBOARD 0x08013808
void command_stepper_stop_on_trigger(uint32_t *args) {
    struct stepper *s = oid_lookup(args[0], command_config_stepper);
    struct trsync *ts = trsync_oid_lookup(args[1]);
    trsync_add_signal(ts, &s->stop_signal, stepper_stop);
}

extern void *oid_next(uint8_t *i, void *type);
extern void move_queue_clear(struct move_queue_head *mh);

// ADDRESS: MCU 0x08003eec
// ADDRESS: EBOARD 0x08013834
void stepper_shutdown(void) {
    uint8_t i = 0xff;
    struct stepper *s;
    while ((s = oid_next(&i, command_config_stepper)) != 0) {
        move_queue_clear(&s->mq);
        stepper_stop(&s->stop_signal, 0);
    }
}
