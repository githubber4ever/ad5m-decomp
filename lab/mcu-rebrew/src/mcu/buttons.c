#include "klipper_mcu.h"

struct gpio_in {
    void *regs;
    uint32_t bit;
};

struct buttons {
    struct timer timer;         /* 0x00..0x0B */
    uint32_t rest_ticks;        /* 0x0C */
    uint8_t pressed;            /* 0x10 */
    uint8_t last_pressed;       /* 0x11 */
    uint8_t reports_count;      /* 0x12 */
    uint8_t reports[8];         /* 0x13..0x1A */
    uint8_t ack_count;          /* 0x1B */
    uint8_t retransmit_state;   /* 0x1C */
    uint8_t retransmit_count;   /* 0x1D */
    uint8_t button_count;       /* 0x1E */
    uint8_t pad0;               /* 0x1F */
    struct gpio_in pins[0];     /* 0x20.. */
};

#define RETRANSMIT_IDLE 0xfe
#define RETRANSMIT_PENDING 0xff

extern void *oid_alloc(uint8_t oid, void *type, uint16_t size);
extern void *oid_lookup(uint8_t oid, void *type);
extern void *oid_next(uint8_t *i, void *type);
extern void sched_del_timer(struct timer *t);
extern void sched_add_timer(struct timer *t);
extern void sched_wake_task(struct task_wake *w);
extern uint8_t sched_check_wake(struct task_wake *w);
extern struct gpio_in gpio_in_setup(uint32_t pin, int32_t pull_up);
extern uint8_t gpio_in_read(struct gpio_in g);

extern struct task_wake buttons_wake;
extern uint8_t ff_button0_state;
extern uint8_t ff_button2_state;

// ADDRESS: MCU 0x08001088
// ADDRESS: EBOARD 0x08010a08
static uint_fast8_t buttons_event(struct timer *t) {
    struct buttons *b = (struct buttons *)t;
    uint8_t m = 1, status = 0;
    for (uint8_t i = 0; i < b->button_count; i++, m <<= 1) {
        if (i == 0) {
            if (!ff_button0_state)
                status = m | status;
#ifndef BOARD_EBOARD
        } else if (i == 2) {
            if (!ff_button2_state)
                status = m | status;
#endif
        } else {
            if (gpio_in_read(b->pins[i]))
                status = m | status;
        }
    }
    uint8_t diff = status ^ b->pressed;
    if (diff) {
        uint8_t unchanged = ~(status ^ b->last_pressed);
        if (diff & unchanged) {
            uint8_t pressed = (b->pressed & ~unchanged) | (status & unchanged);
            b->pressed = pressed;
            if (b->reports_count < sizeof(b->reports)) {
                b->reports[b->reports_count++] = pressed;
                sched_wake_task(&buttons_wake);
                b->retransmit_state = RETRANSMIT_PENDING;
                b->last_pressed = status;
                goto done;
            }
        }
    }
    b->last_pressed = status;
    if ((int8_t)b->retransmit_state >= 0) {
        uint8_t rs = b->retransmit_state - 1;
        if (rs == RETRANSMIT_PENDING)
            sched_wake_task(&buttons_wake);
        b->retransmit_state = rs;
    }
done:
    b->timer.waketime += b->rest_ticks;
    return 1;
}

// ADDRESS: MCU 0x08001158
// ADDRESS: EBOARD 0x08010abc
void command_config_buttons(uint32_t *args) {
    uint8_t button_count = args[1];
    if (button_count > 8) {
        ff_shutdown_code = 37;
        sched_shutdown(lookup_static_string_id("Max of 8 buttons"));
    }
    struct buttons *b = oid_alloc(args[0], command_config_buttons,
                                  sizeof(*b) + sizeof(b->pins[0]) * button_count);
    b->button_count = button_count;
    b->timer.func = buttons_event;
}

// ADDRESS: MCU 0x08001194
// ADDRESS: EBOARD 0x08010af8
void command_buttons_add(uint32_t *args) {
    struct buttons *b = oid_lookup(args[0], command_config_buttons);
    uint8_t pos = args[1];
    if (pos >= b->button_count) {
        ff_shutdown_code = 38;
        sched_shutdown(lookup_static_string_id("Set button past maximum button count"));
    }
    b->pins[pos] = gpio_in_setup(args[2], args[3]);
}

// ADDRESS: MCU 0x080011e8
// ADDRESS: EBOARD 0x08010b4c
void command_buttons_query(uint32_t *args) {
    struct buttons *b = oid_lookup(args[0], command_config_buttons);
    sched_del_timer(&b->timer);
    b->timer.waketime = args[1];
    b->rest_ticks = args[2];
    b->pressed = b->last_pressed = args[4];
    b->reports_count = 0;
    b->ack_count = 0;
    b->retransmit_state = RETRANSMIT_IDLE;
    b->retransmit_count = args[3];
    if ((int8_t)b->retransmit_count < 0) {
        ff_shutdown_code = 39;
        sched_shutdown(lookup_static_string_id("Invalid buttons retransmit count"));
    }
    if (!b->rest_ticks)
        return;
    sched_add_timer(&b->timer);
}

// ADDRESS: MCU 0x08001244
// ADDRESS: EBOARD 0x08010ba8
void command_buttons_ack(uint32_t *args) {
    struct buttons *b = oid_lookup(args[0], command_config_buttons);
    uint8_t count = args[1];
    b->ack_count += count;
    irq_disable();
    if (count >= b->reports_count) {
        b->reports_count = 0;
        b->retransmit_state = RETRANSMIT_IDLE;
    } else {
        uint8_t pending = b->reports_count - count;
        int i = 0;
        do {
            b->reports[i] = b->reports[i + count];
        } while (++i < pending);
        b->reports_count = pending;
    }
    irq_enable();
}

// ADDRESS: MCU 0x080012a0
// ADDRESS: EBOARD 0x08010c04
void buttons_task(void) {
    if (!sched_check_wake(&buttons_wake))
        return;
    uint8_t oid = -1;
    struct buttons *b;
    while ((b = oid_next(&oid, command_config_buttons)) != (struct buttons *)0) {
        if (b->retransmit_state != RETRANSMIT_PENDING)
            continue;
        irq_disable();
        uint8_t reports_count = b->reports_count;
        if (!reports_count) {
            irq_enable();
            continue;
        }
        b->retransmit_state = b->retransmit_count;
        irq_enable();
        command_sendf(lookup_encoder("buttons_state oid=%c ack_count=%c state=%*s"),
                      oid, b->ack_count, reports_count, b->reports);
    }
}
