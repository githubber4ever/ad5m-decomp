#include "klipper_mcu.h"

struct gpio_in {
    void *regs;
    uint32_t bit;
};

struct trsync;

struct endstop {
    struct timer time;
    volatile struct gpio_in pin;
    uint32_t rest_time, sample_time, nextwake;
    struct trsync *ts;
    uint8_t flags, sample_count, trigger_count, trigger_reason;
};

enum { ESF_PIN_HIGH = 1 << 0, ESF_HOMING = 1 << 1 };

extern void *oid_alloc(uint8_t oid, void *type, uint16_t size);
extern void *oid_lookup(uint8_t oid, void *type);
extern void sched_del_timer(struct timer *t);
extern void sched_add_timer(struct timer *t);
extern struct gpio_in gpio_in_setup(uint32_t pin, int32_t pull_up);
extern uint8_t gpio_in_read(struct gpio_in g);
extern struct trsync *trsync_oid_lookup(uint8_t oid);
extern void trsync_do_trigger(struct trsync *ts, uint8_t reason);

static uint_fast8_t endstop_event(struct timer *t);

// ADDRESS: MCU 0x08001784
// ADDRESS: EBOARD 0x080110e8
void command_config_endstop(uint32_t *args) {
    struct endstop *e = oid_alloc(args[0], command_config_endstop, sizeof(*e));
    e->pin = gpio_in_setup(args[1], args[2]);
}

// ADDRESS: MCU 0x080017b8
// ADDRESS: EBOARD 0x0801111c
static uint_fast8_t endstop_oversample_event(struct timer *t) {
    struct endstop *e = (struct endstop *)t;
    uint8_t val = gpio_in_read(e->pin);
    if ((val ? ~e->flags : e->flags) & ESF_PIN_HIGH) {
        e->time.func = endstop_event;
        e->time.waketime = e->nextwake;
        e->trigger_count = e->sample_count;
        return 1;
    }
    uint8_t count = e->trigger_count - 1;
    if (!count) {
        trsync_do_trigger(e->ts, e->trigger_reason);
        return 0;
    }
    e->trigger_count = count;
    e->time.waketime += e->sample_time;
    return 1;
}

// ADDRESS: MCU 0x08001820
// ADDRESS: EBOARD 0x08011184
static uint_fast8_t endstop_event(struct timer *t) {
    struct endstop *e = (struct endstop *)t;
    uint8_t val = gpio_in_read(e->pin);
    uint32_t nextwake = e->time.waketime + e->rest_time;
    if ((val ? ~e->flags : e->flags) & ESF_PIN_HIGH) {
        e->time.waketime = nextwake;
        return 1;
    }
    e->nextwake = nextwake;
    e->time.func = endstop_oversample_event;
    return endstop_oversample_event(t);
}

// ADDRESS: MCU 0x08001868
// ADDRESS: EBOARD 0x080111cc
void command_endstop_home(uint32_t *args) {
    struct endstop *e = oid_lookup(args[0], command_config_endstop);
    sched_del_timer(&e->time);
    e->time.waketime = args[1];
    e->sample_time = args[2];
    e->sample_count = args[3];
    if (!e->sample_count) {
        e->ts = (struct trsync *)0;
        e->flags = 0;
        return;
    }
    e->rest_time = args[4];
    e->trigger_count = e->sample_count;
    e->flags = ESF_HOMING | (args[5] ? ESF_PIN_HIGH : 0);
    e->time.func = endstop_event;
    e->ts = trsync_oid_lookup(args[6]);
    e->trigger_reason = args[7];
    sched_add_timer(&e->time);
}

// ADDRESS: MCU 0x080018cc
// ADDRESS: EBOARD 0x08011230
void command_endstop_query_state(uint32_t *args) {
    uint8_t oid = args[0];
    struct endstop *e = oid_lookup(oid, command_config_endstop);
    irq_disable();
    uint8_t eflags = e->flags;
    uint32_t nextwake = e->nextwake;
    irq_enable();
    command_sendf(lookup_encoder("endstop_state oid=%c homing=%c next_clock=%u pin_value=%c"),
                  oid, !!(eflags & ESF_HOMING), nextwake, gpio_in_read(e->pin));
}
