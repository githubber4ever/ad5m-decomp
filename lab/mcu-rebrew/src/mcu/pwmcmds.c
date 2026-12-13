#include "klipper_mcu.h"

struct gpio_pwm {
    void *reg;
};

struct move_node {
    struct move_node *next;
};

struct move_queue_head {
    struct move_node *first, *last;
};

struct pwm_move {
    struct move_node node;      /* 0x00 */
    uint32_t waketime;          /* 0x04 */
    uint16_t value;             /* 0x08 */
};

struct pwm_out_s {
    struct timer timer;         /* 0x00..0x0B */
    struct gpio_pwm pin;        /* 0x0C */
    uint32_t max_duration;      /* 0x10 */
    uint16_t default_value;     /* 0x14 */
    struct move_queue_head mq;  /* 0x18..0x1F */
};

#define SF_DONE 0
#define SF_RESCHEDULE 1

extern struct gpio_pwm gpio_pwm_setup(uint8_t pin, uint32_t cycle_time, uint8_t val);
extern void gpio_pwm_write(struct gpio_pwm g, uint32_t val);
extern void *oid_alloc(uint8_t oid, void *type, uint16_t size);
extern void *oid_lookup(uint8_t oid, void *type);
extern void *oid_next(uint8_t *i, void *type);
extern void move_queue_setup(struct move_queue_head *mh, uint32_t size);
extern void *move_alloc(void);
extern void move_free(void *m);
extern int move_queue_empty(struct move_queue_head *mh);
extern struct move_node *move_queue_first(struct move_queue_head *mh);
extern int move_queue_push(struct move_node *m, struct move_queue_head *mh);
extern struct move_node *move_queue_pop(struct move_queue_head *mh);
extern void move_queue_clear(struct move_queue_head *mh);
extern void sched_del_timer(struct timer *t);
extern void sched_add_timer(struct timer *t);

uint_fast8_t pwm_event(struct timer *t);
uint_fast8_t pwm_end_event(struct timer *t);

// ADDRESS: MCU 0x080028f4
// ADDRESS: EBOARD 0x08012258
void command_config_pwm_out(uint32_t *args) {
    struct gpio_pwm pin = gpio_pwm_setup(args[1], args[2], args[3]);
    struct pwm_out_s *p = oid_alloc(args[0], command_config_pwm_out, sizeof(*p));
    p->pin = pin;
    p->default_value = args[4];
    p->max_duration = args[5];
    p->timer.func = pwm_event;
    move_queue_setup(&p->mq, sizeof(struct pwm_move));
}

// ADDRESS: MCU 0x08002930
// ADDRESS: EBOARD 0x08012294
uint_fast8_t pwm_event(struct timer *t) {
    struct pwm_out_s *p = (struct pwm_out_s *)t;
    struct move_node *mn = move_queue_pop(&p->mq);
    struct pwm_move *m = (struct pwm_move *)mn;
    uint16_t value = m->value;
    gpio_pwm_write(p->pin, value);
    move_free(m);

    if (move_queue_empty(&p->mq)) {
        if (value == p->default_value || !p->max_duration)
            return SF_DONE;
        p->timer.func = pwm_end_event;
        p->timer.waketime += p->max_duration;
        return SF_RESCHEDULE;
    }

    struct move_node *nn = move_queue_first(&p->mq);
    uint32_t waketime = ((struct pwm_move *)nn)->waketime;
    if (value != p->default_value && p->max_duration
        && timer_is_before(p->timer.waketime + p->max_duration, waketime)) {
        ff_shutdown_code = 24;
        sched_shutdown(lookup_static_string_id("Scheduled pwm event will exceed max_duration"));
    }
    p->timer.waketime = waketime;
    return SF_RESCHEDULE;
}

// ADDRESS: MCU 0x080029b8
// ADDRESS: EBOARD 0x0801231c
uint_fast8_t pwm_end_event(struct timer *t) {
    (void)t;
    ff_shutdown_code = 23;
    sched_shutdown(lookup_static_string_id("Missed scheduling of next hard pwm event"));
}

// ADDRESS: MCU 0x080029d4
// ADDRESS: EBOARD 0x08012338
void command_queue_pwm_out(uint32_t *args) {
    struct pwm_out_s *p = oid_lookup(args[0], command_config_pwm_out);
    struct pwm_move *m = move_alloc();
    m->waketime = args[1];
    m->value = args[2];

    irq_disable();
    int need_add_timer = move_queue_push(&m->node, &p->mq);
    irq_enable();
    if (need_add_timer) {
        sched_del_timer(&p->timer);
        if (p->timer.func == pwm_end_event
            && timer_is_before(p->timer.waketime, m->waketime)) {
            ff_shutdown_code = 25;
            sched_shutdown(lookup_static_string_id("Scheduled pwm event will exceed max_duration"));
        }
        p->timer.func = pwm_event;
        p->timer.waketime = m->waketime;
        sched_add_timer(&p->timer);
    }
}

// ADDRESS: MCU 0x08002a58
// ADDRESS: EBOARD 0x080123bc
void pwm_shutdown(void) {
    uint8_t i = 0xff;
    struct pwm_out_s *p;
    while ((p = oid_next(&i, command_config_pwm_out)) != 0) {
        gpio_pwm_write(p->pin, p->default_value);
        p->timer.func = pwm_event;
        move_queue_clear(&p->mq);
    }
}

// ADDRESS: MCU 0x08002a98
// ADDRESS: EBOARD 0x080123fc
void command_set_pwm_out(uint32_t *args) {
    gpio_pwm_setup(args[0], args[1], args[2]);
}
