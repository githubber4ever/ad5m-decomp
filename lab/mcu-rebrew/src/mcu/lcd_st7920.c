#include "klipper_mcu.h"

struct gpio_out {
    void *regs;
    uint32_t bit;
};

struct st7920 {
    uint32_t last_cmd_time;     /* 0x00 */
    uint32_t sync_wait_ticks;   /* 0x04 */
    uint32_t cmd_wait_ticks;    /* 0x08 */
    volatile struct gpio_out sclk; /* 0x0C */
    volatile struct gpio_out sid;  /* 0x14 */
};

extern void *oid_alloc(uint8_t oid, void *type, uint16_t size);
extern void *oid_lookup(uint8_t oid, void *type);
extern struct gpio_out gpio_out_setup(uint32_t pin, uint32_t val);
extern void gpio_out_write(struct gpio_out g, uint32_t val);
extern void gpio_out_toggle(struct gpio_out g);
extern void *oid_next(uint8_t *i, void *type);
extern uint32_t timer_from_us(uint32_t us);
extern void irq_wait(void);

static inline void ndelay(uint32_t nsecs) {
    uint32_t end = timer_read_time() + timer_from_us(nsecs * 1000) / 1000000;
    while (timer_is_before(timer_read_time(), end))
        irq_wait();
}

// ADDRESS: MCU 0x080022bc
// ADDRESS: EBOARD 0x08011c20
static void __attribute__((noinline))
st7920_xmit_byte(struct st7920 *s, uint8_t data) {
    struct gpio_out sclk = s->sclk, sid = s->sid;
    uint8_t i;
    for (i = 0; i < 8; i++) {
        if (data & 0x80) {
            gpio_out_toggle(sid);
            data = ~data;
        }
        ndelay(200);
        gpio_out_toggle(sclk);
        ndelay(200);
        gpio_out_toggle(sclk);
        data <<= 1;
    }
}

// ADDRESS: MCU 0x08002378
// ADDRESS: EBOARD 0x08011cdc
void command_config_st7920(uint32_t *args) {
    struct st7920 *s = oid_alloc(args[0], command_config_st7920, sizeof(*s));
    s->sclk = gpio_out_setup(args[2], 0);
    s->sid = gpio_out_setup(args[3], 0);
    gpio_out_setup(args[1], 1);

    st7920_xmit_byte(s, 0xf8);
    st7920_xmit_byte(s, 0x20);
    irq_disable();
    uint32_t start = timer_read_time();
    st7920_xmit_byte(s, 0x00);
    uint32_t end = timer_read_time();
    irq_enable();

    s->last_cmd_time = end;
    uint32_t diff = end - start;
    uint32_t sync_delay_ticks = args[4];
    if (sync_delay_ticks > diff)
        s->sync_wait_ticks = sync_delay_ticks - diff;
    uint32_t cmd_delay_ticks = args[5];
    if (cmd_delay_ticks > diff)
        s->cmd_wait_ticks = cmd_delay_ticks - diff;
}

static inline uint32_t
st7920_xmit_one(struct st7920 *s, uint8_t b, uint32_t last_cmd_time, uint32_t wait_ticks) {
    st7920_xmit_byte(s, b & 0xf0);
    while (wait_ticks > timer_read_time() - last_cmd_time)
        irq_wait();
    st7920_xmit_byte(s, (b << 4) & 0xf0);
    return timer_read_time();
}

static inline uint32_t
st7920_xmit_rest(struct st7920 *s, uint8_t len, uint8_t *data, uint32_t last_cmd_time, uint32_t wait_ticks) {
    while (--len)
        last_cmd_time = st7920_xmit_one(s, *data++, last_cmd_time, wait_ticks);
    return last_cmd_time;
}

// ADDRESS: MCU 0x08002414
// ADDRESS: EBOARD 0x08011d78
static void __attribute__((noinline))
st7920_xmit(struct st7920 *s, uint8_t len, uint8_t *data) {
    uint32_t last_cmd_time = st7920_xmit_one(s, *data++, s->last_cmd_time, s->sync_wait_ticks);
    uint32_t wait_ticks = s->cmd_wait_ticks;
    last_cmd_time = st7920_xmit_rest(s, len, data, last_cmd_time, wait_ticks);
    s->last_cmd_time = last_cmd_time;
}

// ADDRESS: MCU 0x080024a0
// ADDRESS: EBOARD 0x08011e04
void command_st7920_send_cmds(uint32_t *args) {
    struct st7920 *s = oid_lookup(args[0], command_config_st7920);
    st7920_xmit_byte(s, 0xf8);
    uint8_t len = args[1], *cmds = command_decode_ptr(args[2]);
    if (len)
        st7920_xmit(s, len, cmds);
}

// ADDRESS: MCU 0x080024d4
// ADDRESS: EBOARD 0x08011e38
void command_st7920_send_data(uint32_t *args) {
    struct st7920 *s = oid_lookup(args[0], command_config_st7920);
    st7920_xmit_byte(s, 0xfa);
    uint8_t len = args[1], *data = command_decode_ptr(args[2]);
    if (len)
        st7920_xmit(s, len, data);
}

// ADDRESS: MCU 0x08002508
// ADDRESS: EBOARD 0x08011e6c
void lcd_st7920_shutdown(void) {
    uint8_t oid = 0xff;
    struct st7920 *s;
    while ((s = oid_next(&oid, command_config_st7920)) != 0) {
        gpio_out_write(s->sclk, 0);
        gpio_out_write(s->sid, 0);
    }
}
