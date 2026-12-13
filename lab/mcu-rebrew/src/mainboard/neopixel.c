#include "klipper_mcu.h"

struct gpio_out {
    void *regs;
    uint32_t bit;
};

struct neopixel_s {
    struct gpio_out pin;        /* 0x00..0x07 */
    uint32_t bit_max_ticks;     /* 0x08 */
    uint32_t last_req_time;     /* 0x0C */
    uint32_t reset_min_ticks;   /* 0x10 */
    uint16_t data_size;         /* 0x14 */
    uint8_t data[0];            /* 0x16 */
};

extern void *oid_alloc(uint8_t oid, void *type, uint16_t size);
extern void *oid_lookup(uint8_t oid, void *type);
extern struct gpio_out gpio_out_setup(uint32_t pin, uint32_t val);
extern void gpio_out_toggle_noirq(struct gpio_out g);
extern void gpio_out_write(struct gpio_out g, uint32_t val);
extern uint32_t timer_from_us(uint32_t us);
extern void irq_wait(void);
extern void *memcpy(void *dst, const void *src, uint32_t n);

static inline uint32_t ns_to_ticks(uint32_t ns) {
    return timer_from_us(ns * 1000) / 1000000;
}

static inline void delay_ticks(uint32_t start, uint32_t ticks) {
    while (timer_read_time() - start < ticks)
        ;
}

/* MCU 0x08002548 */
void command_config_neopixel(uint32_t *args) {
    struct gpio_out pin = gpio_out_setup(args[1], 0);
    uint16_t data_size = args[2];
    if (data_size & 0x8000) {
        ff_shutdown_code = 26;
        sched_shutdown(lookup_static_string_id("Invalid neopixel data_size"));
    }
    struct neopixel_s *n = oid_alloc(args[0], command_config_neopixel,
                                     sizeof(*n) + data_size);
    n->pin = pin;
    uint32_t bit_max = args[3];
    uint32_t reset_min = args[4];
    n->data_size = data_size;
    n->bit_max_ticks = bit_max;
    n->reset_min_ticks = reset_min;
}

/* MCU 0x080025a4 */
void command_neopixel_update(uint32_t *args) {
    struct neopixel_s *n = oid_lookup(args[0], command_config_neopixel);
    uint_fast8_t data_len = args[2];
    uint8_t *data = command_decode_ptr(args[3]);
    uint_fast16_t pos = args[1];
    if (pos & 0x8000 || pos + data_len > n->data_size) {
        ff_shutdown_code = 27;
        sched_shutdown(lookup_static_string_id("Invalid neopixel update command"));
    }
    memcpy(&n->data[pos], data, data_len);
}

/* MCU 0x080025f8 */
void command_neopixel_send(uint32_t *args) {
    uint8_t oid = args[0];
    struct neopixel_s *n = oid_lookup(oid, command_config_neopixel);

    uint32_t last_req_time = n->last_req_time;
    uint32_t reset_min_ticks = n->reset_min_ticks;
    while (timer_read_time() - last_req_time < reset_min_ticks)
        irq_wait();

    struct gpio_out pin = n->pin;
    uint_fast16_t data_len = n->data_size;
    uint8_t *data = n->data;
    uint32_t bit_max_ticks = n->bit_max_ticks;

    uint32_t last_start = timer_read_time();
    uint8_t *end = data + data_len;
    while (data < end) {
        uint_fast8_t byte = *data++;
        uint_fast8_t bits = 8;
        while (bits--) {
            if (byte & 0x80) {
                delay_ticks(last_start, ns_to_ticks(1250));
                irq_disable();
                uint32_t start = timer_read_time();
                gpio_out_toggle_noirq(pin);
                irq_enable();

                if (start - last_start >= bit_max_ticks)
                    goto fail;
                delay_ticks(start, ns_to_ticks(650));

                irq_disable();
                gpio_out_toggle_noirq(pin);
                irq_enable();

                delay_ticks(timer_read_time(), ns_to_ticks(200));
                last_start = start;
            } else {
                delay_ticks(last_start, ns_to_ticks(1250));
                irq_disable();
                uint32_t start = timer_read_time();
                gpio_out_toggle_noirq(pin);
                delay_ticks(start, ns_to_ticks(200));
                gpio_out_toggle_noirq(pin);
                irq_enable();

                if (start - last_start >= bit_max_ticks)
                    goto fail;
                last_start = start;
            }
            byte <<= 1;
        }
    }
    n->last_req_time = timer_read_time();
    command_sendf(lookup_encoder("neopixel_result oid=%c success=%c"), oid, 1);
    return;
fail:
    gpio_out_write(pin, 0);
    n->last_req_time = timer_read_time();
    command_sendf(lookup_encoder("neopixel_result oid=%c success=%c"), oid, 0);
}
