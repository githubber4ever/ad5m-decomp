#include "klipper_mcu.h"

struct gpio_out {
    void *regs;
    uint32_t bit;
};

struct initial_pin_s {
    uint32_t pin;
    uint8_t flags;
};

struct hd44780 {
    uint32_t last_cmd_time;     /* 0x00 */
    uint32_t cmd_wait_ticks;    /* 0x04 */
    uint8_t last_data;          /* 0x08 */
    volatile struct gpio_out rs; /* 0x0C */
    volatile struct gpio_out e;  /* 0x14 */
    volatile struct gpio_out d4; /* 0x1C */
    volatile struct gpio_out d5; /* 0x24 */
    volatile struct gpio_out d6; /* 0x2C */
    volatile struct gpio_out d7; /* 0x34 */
};

/* Defined as const uint32_t in .rodata.initial_pins_size
 * (mcu_boot/compile_time_request.c, value 0): signed decl below is
 * deliberate — stock initial_pins_setup (52B) uses signed cmp/ble
 * loop guard; uint32_t would emit unsigned cbz guard (48B). */
extern const int initial_pins_size;
extern const struct initial_pin_s initial_pins[];
extern void *oid_alloc(uint8_t oid, void *type, uint16_t size);
extern void *oid_lookup(uint8_t oid, void *type);
extern void *oid_next(uint8_t *i, void *type);
extern struct gpio_out gpio_out_setup(uint32_t pin, uint32_t val);
extern void gpio_out_write(struct gpio_out g, uint32_t val);
extern void gpio_out_toggle(struct gpio_out g);
extern uint32_t timer_from_us(uint32_t us);
extern void irq_wait(void);

static inline void ndelay(uint32_t nsecs) {
    uint32_t end = timer_read_time() + timer_from_us(nsecs * 1000) / 1000000;
    while (timer_is_before(timer_read_time(), end))
        irq_wait();
}

// ADDRESS: MCU 0x08001ecc
// ADDRESS: EBOARD 0x08011830
void initial_pins_setup(void) {
    int i;
    for (i = 0; i < initial_pins_size; i++) {
        const struct initial_pin_s *ip = &initial_pins[i];
        gpio_out_setup(ip->pin, ip->flags & 1);
    }
}

// ADDRESS: MCU 0x08001f00
// ADDRESS: EBOARD 0x08011864
static void __attribute__((noinline))
hd44780_xmit_nibble(uint8_t toggle, struct gpio_out e, struct gpio_out d4,
                    struct gpio_out d5, struct gpio_out d6, struct gpio_out d7) {
    gpio_out_toggle(e);
    if (toggle & 0x10)
        gpio_out_toggle(d4);
    if (toggle & 0x20)
        gpio_out_toggle(d5);
    if (toggle & 0x40)
        gpio_out_toggle(d6);
    if (toggle & 0x80)
        gpio_out_toggle(d7);
    ndelay(230);
    gpio_out_toggle(e);
}

// ADDRESS: MCU 0x08001fa0
// ADDRESS: EBOARD 0x08011904
static void __attribute__((noinline))
hd44780_xmit_byte(struct hd44780 *h, uint8_t data) {
    struct gpio_out e = h->e, d4 = h->d4, d5 = h->d5, d6 = h->d6, d7 = h->d7;
    hd44780_xmit_nibble(h->last_data ^ data, e, d4, d5, d6, d7);
    h->last_data = data << 4;
    ndelay(270);
    hd44780_xmit_nibble(h->last_data ^ data, e, d4, d5, d6, d7);
}

// ADDRESS: MCU 0x080020a0
// ADDRESS: EBOARD 0x08011a04
void command_config_hd44780(uint32_t *args) {
    struct hd44780 *h = oid_alloc(args[0], command_config_hd44780, sizeof(*h));
    h->rs = gpio_out_setup(args[1], 0);
    h->e = gpio_out_setup(args[2], 0);
    h->d4 = gpio_out_setup(args[3], 0);
    h->d5 = gpio_out_setup(args[4], 0);
    h->d6 = gpio_out_setup(args[5], 0);
    h->d7 = gpio_out_setup(args[6], 0);

    irq_disable();
    uint32_t start = timer_read_time();
    hd44780_xmit_byte(h, 0x00);
    uint32_t end = timer_read_time();
    irq_enable();

    uint32_t diff = end - start;
    uint32_t delay_ticks = args[7];
    if (delay_ticks > diff)
        h->cmd_wait_ticks = delay_ticks - diff;
}

static inline void hd44780_xmit(struct hd44780 *h, uint8_t len, uint8_t *data) {
    uint32_t last_cmd_time = h->last_cmd_time;
    uint32_t cmd_wait_ticks = h->cmd_wait_ticks;
    while (len--) {
        uint8_t b = *data++;
        while (timer_read_time() - last_cmd_time < cmd_wait_ticks)
            irq_wait();
        hd44780_xmit_byte(h, b);
        last_cmd_time = timer_read_time();
    }
    h->last_cmd_time = last_cmd_time;
}

// ADDRESS: MCU 0x0800216c
// ADDRESS: EBOARD 0x08011ad0
void command_hd44780_send_cmds(uint32_t *args) {
    struct hd44780 *h = oid_lookup(args[0], command_config_hd44780);
    gpio_out_write(h->rs, 0);
    hd44780_xmit(h, args[1], command_decode_ptr(args[2]));
}

// ADDRESS: MCU 0x080021d4
// ADDRESS: EBOARD 0x08011b38
void command_hd44780_send_data(uint32_t *args) {
    struct hd44780 *h = oid_lookup(args[0], command_config_hd44780);
    gpio_out_write(h->rs, 1);
    hd44780_xmit(h, args[1], command_decode_ptr(args[2]));
}

// ADDRESS: MCU 0x0800223c
// ADDRESS: EBOARD 0x08011ba0
void hd44780_shutdown(void) {
    uint8_t i = -1;
    struct hd44780 *h;
    while ((h = oid_next(&i, command_config_hd44780)) != (struct hd44780 *)0) {
        gpio_out_write(h->rs, 0);
        gpio_out_write(h->e, 0);
        gpio_out_write(h->d4, 0);
        gpio_out_write(h->d5, 0);
        gpio_out_write(h->d6, 0);
        gpio_out_write(h->d7, 0);
        h->last_data = 0;
    }
}
