#include "klipper_mcu.h"

struct gpio_in {
    void *regs;
    uint32_t bit;
};

struct counter_s {
    struct timer time;          /* 0x00..0x0B */
    uint32_t poll_ticks;        /* 0x0C */
    uint32_t report_ticks;      /* 0x10 */
    uint32_t next_report_time;  /* 0x14 */
    uint32_t count;             /* 0x18 */
    uint32_t count_clock;       /* 0x1C */
    uint8_t flags;              /* 0x20 */
    struct gpio_in pin;         /* 0x24..0x2B */
};

#define SF_RESCHEDULE 1
#define CF_PENDING 1

extern void *oid_alloc(uint8_t oid, void *type, uint16_t size);
extern void *oid_lookup(uint8_t oid, void *type);
extern void *oid_next(uint8_t *i, void *type);
extern struct gpio_in gpio_in_setup(uint32_t pin, int32_t pull_up);
extern uint8_t gpio_in_read(struct gpio_in g);
extern void sched_del_timer(struct timer *t);
extern void sched_add_timer(struct timer *t);
extern void sched_wake_task(struct task_wake *w);
extern uint8_t sched_check_wake(struct task_wake *w);
extern struct task_wake counter_wake;

uint_fast8_t counter_event(struct timer *t);

/* 0x080027a4 (near-match: 6B ldrd vs ldr/ldr) */
void command_config_counter(uint32_t *args) {
    struct counter_s *c = oid_alloc(args[0], command_config_counter, sizeof(*c));
    c->pin = gpio_in_setup(args[1], args[2]);
    c->time.func = counter_event;
}

/* 0x080027e0 (near-match: ldrd vs add+ldmia for 8B gpio_in) */
uint_fast8_t counter_event(struct timer *t) {
    struct counter_s *c = (struct counter_s *)t;
    uint32_t last_state = c->count & 1;
    uint32_t waketime = c->time.waketime;
    uint8_t val = gpio_in_read(c->pin);
    if (val != last_state) {
        c->count_clock = waketime;
        c->count++;
    }
    if (timer_is_before(c->next_report_time, waketime)) {
        c->flags |= CF_PENDING;
        c->next_report_time = waketime + c->report_ticks;
        sched_wake_task(&counter_wake);
    }
    c->time.waketime += c->poll_ticks;
    return SF_RESCHEDULE;
}

// ADDRESS: MCU 0x08002844
void command_query_counter(uint32_t *args) {
    struct counter_s *c = oid_lookup(args[0], command_config_counter);
    sched_del_timer(&c->time);
    uint32_t clock = args[1];
    c->time.waketime = clock;
    c->poll_ticks = args[2];
    c->report_ticks = args[3];
    c->next_report_time = clock;
    sched_add_timer(&c->time);
}

/* 0x08002874 (near-match: 6B str/strb schedule swap) */
void counter_task(void) {
    if (!sched_check_wake(&counter_wake))
        return;
    uint8_t oid = 0xff;
    struct counter_s *c;
    while ((c = oid_next(&oid, command_config_counter)) != 0) {
        if (!(c->flags & CF_PENDING))
            continue;
        irq_disable();
        uint32_t next_clock = c->time.waketime;
        uint32_t count = c->count;
        c->flags &= ~CF_PENDING;
        __atomic_signal_fence(__ATOMIC_SEQ_CST);
        uint32_t count_clock = c->count_clock;
        irq_enable();
        command_sendf(lookup_encoder("counter_state oid=%c next_clock=%u count=%u count_clock=%u"),
                      oid, next_clock, count, count_clock);
    }
}
