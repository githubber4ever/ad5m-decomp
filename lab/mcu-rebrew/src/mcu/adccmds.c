#include "klipper_mcu.h"

struct gpio_adc {
    void *adc;
    uint8_t chan;
};

struct analog_in {
    struct timer timer;
    uint32_t rest_time, sample_time, next_begin_time;
    uint16_t value, min_value, max_value;
    volatile struct gpio_adc pin;
    uint8_t invalid_count, range_check_count;
    uint8_t state, sample_count;
};

extern void *oid_alloc(uint8_t oid, void *type, uint16_t size);
extern void *oid_lookup(uint8_t oid, void *type);
extern void *oid_next(uint8_t *i, void *type);
extern void sched_del_timer(struct timer *t);
extern void sched_add_timer(struct timer *t);
extern void sched_wake_task(struct task_wake *w);
extern uint8_t sched_check_wake(struct task_wake *w);
extern struct gpio_adc gpio_adc_setup(uint32_t pin);
extern uint32_t gpio_adc_sample(struct gpio_adc g);
extern uint16_t gpio_adc_read(struct gpio_adc g);
extern void gpio_adc_cancel_sample(struct gpio_adc g);

extern struct task_wake analog_wake;
extern uint16_t ff_adc_last_value;

static uint_fast8_t analog_in_event(struct timer *timer);

// ADDRESS: MCU 0x08000960
// ADDRESS: EBOARD 0x080102a0
void command_config_analog_in(uint32_t *args) {
    struct gpio_adc pin = gpio_adc_setup(args[1]);
    struct analog_in *a = oid_alloc(args[0], command_config_analog_in, sizeof(*a));
    a->timer.func = analog_in_event;
    a->pin = pin;
    a->state = 1;
}

#ifdef BOARD_EBOARD
extern uint16_t ff_adc_oob_cnt;
extern uint8_t ff_eboard_led_flag;
#endif

// ADDRESS: MCU 0x080009a0
// ADDRESS: EBOARD 0x080102e0
static uint_fast8_t analog_in_event(struct timer *timer) {
    struct analog_in *a = (struct analog_in *)timer;
    uint32_t sample_delay = gpio_adc_sample(a->pin);
    if (sample_delay) {
        a->timer.waketime += sample_delay;
        return 1;
    }
    uint16_t value = gpio_adc_read(a->pin);
    uint8_t state = a->state;
    if (state >= a->sample_count) {
        state = 0;
    } else {
        value += a->value;
    }
    a->value = value;
    a->state = ++state;
    if (state < a->sample_count) {
        a->timer.waketime += a->sample_time;
        return 1;
    }
#ifdef BOARD_EBOARD
    if (__builtin_expect(a->value < 0x330U || a->value > 0x7ff8U, 0)) {
        if (++ff_adc_oob_cnt > 4U) {
            sched_try_shutdown(lookup_static_string_id("ADC out of range"));
            ff_eboard_led_flag = 1;
            ff_adc_oob_cnt = 0;
        }
    } else {
        ff_adc_oob_cnt = 0;
    }
#endif
    if (__builtin_expect(a->value < a->min_value || a->value > a->max_value, 0)) {
        if (++a->invalid_count < a->range_check_count)
            goto done;
        sched_try_shutdown(lookup_static_string_id("ADC out of range"));
    }
    a->invalid_count = 0;
done:
    sched_wake_task(&analog_wake);
    a->next_begin_time += a->rest_time;
    a->timer.waketime = a->next_begin_time;
    return 1;
}

// ADDRESS: MCU 0x08000a4c
// ADDRESS: EBOARD 0x080103cc
void command_query_analog_in(uint32_t *args) {
    struct analog_in *a = oid_lookup(args[0], command_config_analog_in);
    sched_del_timer(&a->timer);
    gpio_adc_cancel_sample(a->pin);
    a->next_begin_time = args[1];
    a->timer.waketime = a->next_begin_time;
    a->sample_time = args[2];
    a->sample_count = args[3];
    a->state = a->sample_count + 1;
    a->rest_time = args[4];
    a->min_value = args[5];
    a->max_value = args[6];
    a->range_check_count = args[7];
    if (!a->sample_count)
        return;
    sched_add_timer(&a->timer);
}

// ADDRESS: MCU 0x08000aa4
// ADDRESS: EBOARD 0x08010424
void analog_in_task(void) {
    if (!sched_check_wake(&analog_wake))
        return;
    uint8_t oid = -1;
    struct analog_in *a;
    while ((a = oid_next(&oid, command_config_analog_in)) != (struct analog_in *)0) {
        if (a->state != a->sample_count)
            continue;
        irq_disable();
        if (a->state != a->sample_count) {
            irq_enable();
            continue;
        }
        uint16_t value = a->value;
        uint32_t next_begin_time = a->next_begin_time;
        a->state++;
        irq_enable();
        ff_adc_last_value = value;
        command_sendf(lookup_encoder("analog_in_state oid=%c next_clock=%u value=%hu"),
                      oid, next_begin_time, value);
    }
}

// ADDRESS: MCU 0x08000b40
// ADDRESS: EBOARD 0x080104c0
void analog_in_shutdown(void) {
    uint8_t i = -1;
    struct analog_in *a;
    while ((a = oid_next(&i, command_config_analog_in)) != (struct analog_in *)0) {
        gpio_adc_cancel_sample(a->pin);
        if (a->sample_count) {
            a->state = a->sample_count + 1;
            a->next_begin_time += a->rest_time;
            a->timer.waketime = a->next_begin_time;
            sched_add_timer(&a->timer);
        }
    }
}
