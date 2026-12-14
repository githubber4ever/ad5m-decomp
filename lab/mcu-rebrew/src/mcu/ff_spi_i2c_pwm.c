#include <stdint.h>
#include "n32g45x_regs.h"
#include "klipper_mcu.h"

typedef struct {
    volatile uint32_t CTRL1;      /* 0x00 */
    volatile uint32_t CTRL2;      /* 0x04 */
    volatile uint32_t SMCTRL;     /* 0x08 */
    volatile uint16_t DINTEN;     /* 0x0C */
    uint16_t RESERVED0;
    volatile uint32_t STS;        /* 0x10 */
    volatile uint16_t EVTGEN;     /* 0x14 */
    uint16_t RESERVED1;
    volatile uint16_t CCMOD1;     /* 0x18 */
    uint16_t RESERVED2;
    volatile uint16_t CCMOD2;     /* 0x1C */
    uint16_t RESERVED3;
    volatile uint32_t CCEN;       /* 0x20 */
    volatile uint32_t CNT;        /* 0x24 */
    volatile uint16_t PSC;        /* 0x28 */
    uint16_t RESERVED4;
    volatile uint16_t AR;         /* 0x2C */
    uint16_t RESERVED5;
    volatile uint32_t REPCNT;     /* 0x30 */
    volatile uint32_t CCDAT1;     /* 0x34 */
    volatile uint32_t CCDAT2;     /* 0x38 */
    volatile uint32_t CCDAT3;     /* 0x3C */
    volatile uint32_t CCDAT4;     /* 0x40 */
} TIM_PwmModule;

typedef struct {
    volatile uint16_t CTRL1;      /* 0x00 */
    uint16_t RESERVED0;
    volatile uint16_t CTRL2;      /* 0x04 */
    uint16_t RESERVED1;
    volatile uint16_t OADDR1;     /* 0x08 */
    uint16_t RESERVED2;
    volatile uint16_t OADDR2;     /* 0x0C */
    uint16_t RESERVED3;
    volatile uint16_t DAT;        /* 0x10 */
    uint16_t RESERVED4;
    volatile uint16_t STS1;       /* 0x14 */
    uint16_t RESERVED5;
    volatile uint16_t STS2;       /* 0x18 */
    uint16_t RESERVED6;
    volatile uint16_t CLKCTRL;    /* 0x1C */
    uint16_t RESERVED7;
    volatile uint16_t TMRISE;     /* 0x20 */
    uint16_t RESERVED8;
} I2C_Module;

typedef struct {
    volatile uint16_t CTRL1;      /* 0x00 */
    uint16_t RESERVED0;
    volatile uint16_t CTRL2;      /* 0x04 */
    uint16_t RESERVED1;
    volatile uint16_t STS;        /* 0x08 */
    uint16_t RESERVED2;
    volatile uint16_t DAT;        /* 0x0C */
    uint16_t RESERVED3;
} SPI_Module;

struct gpio_pwm {
    volatile uint32_t *reg;
};

struct gpio_pwm_info {
    TIM_PwmModule *timer;
    uint8_t pin;
    uint8_t channel;
    uint8_t function;
};

struct i2c_config {
    I2C_Module *i2c;
    uint8_t addr;
};

struct i2c_info {
    I2C_Module *i2c;
    uint8_t scl_pin;
    uint8_t sda_pin;
};

struct spi_config {
    SPI_Module *spi;
    uint32_t spi_cr1;
};

struct spi_info {
    SPI_Module *spi;
    uint8_t miso_pin;
    uint8_t mosi_pin;
    uint8_t sck_pin;
    uint8_t function;
};

static const struct gpio_pwm_info pwm_regs[24] = {
    /* TIM2 (0x40000000): PA0..PA3 (no remap), PA15/PB3/PB10/PB11 (full remap) */
    { (TIM_PwmModule *)0x40000000UL, 0x00, 1, 0x22 },
    { (TIM_PwmModule *)0x40000000UL, 0x01, 2, 0x22 },
    { (TIM_PwmModule *)0x40000000UL, 0x02, 3, 0x22 },
    { (TIM_PwmModule *)0x40000000UL, 0x03, 4, 0x22 },
    { (TIM_PwmModule *)0x40000000UL, 0x0f, 1, 0x12 },
    { (TIM_PwmModule *)0x40000000UL, 0x13, 2, 0x12 },
    { (TIM_PwmModule *)0x40000000UL, 0x1a, 3, 0x12 },
    { (TIM_PwmModule *)0x40000000UL, 0x1b, 4, 0x12 },
    /* TIM3 (0x40000400): PA6/PA7/PB0/PB1 (no remap), PC6..PC9 (full remap) */
    { (TIM_PwmModule *)0x40000400UL, 0x06, 1, 0x12 },
    { (TIM_PwmModule *)0x40000400UL, 0x07, 2, 0x12 },
    { (TIM_PwmModule *)0x40000400UL, 0x10, 3, 0x12 },
    { (TIM_PwmModule *)0x40000400UL, 0x11, 4, 0x12 },
    { (TIM_PwmModule *)0x40000400UL, 0x26, 1, 0x22 },
    { (TIM_PwmModule *)0x40000400UL, 0x27, 2, 0x22 },
    { (TIM_PwmModule *)0x40000400UL, 0x28, 3, 0x22 },
    { (TIM_PwmModule *)0x40000400UL, 0x29, 4, 0x22 },
    /* TIM4 (0x40000800): PD12..PD15 (remap), PB6..PB9 (no remap) */
    { (TIM_PwmModule *)0x40000800UL, 0x3c, 1, 0x22 },
    { (TIM_PwmModule *)0x40000800UL, 0x3d, 2, 0x22 },
    { (TIM_PwmModule *)0x40000800UL, 0x3e, 3, 0x22 },
    { (TIM_PwmModule *)0x40000800UL, 0x3f, 4, 0x22 },
    { (TIM_PwmModule *)0x40000800UL, 0x16, 1, 0x22 },
    { (TIM_PwmModule *)0x40000800UL, 0x17, 2, 0x22 },
    { (TIM_PwmModule *)0x40000800UL, 0x18, 3, 0x22 },
    { (TIM_PwmModule *)0x40000800UL, 0x19, 4, 0x22 },
};

extern const struct i2c_info i2c_bus[3];
extern const struct spi_info spi_bus[5];

extern uint32_t get_pclock_frequency(uint32_t periph_base);
extern uint32_t is_enabled_pclock(uint32_t periph_base);
extern void enable_pclock_rcc(uint32_t periph_base);
extern void gpio_peripheral(uint32_t gpio, uint32_t mode, int pullup);
extern uint32_t timer_from_us(uint32_t us);

// ADDRESS: MCU 0x08005ed0
// ADDRESS: EBOARD 0x080150a8
struct gpio_pwm gpio_pwm_setup(uint8_t pin, uint32_t cycle_time, uint8_t val) {
    const struct gpio_pwm_info *p = pwm_regs;
    for (;; p++) {
        if (p >= &pwm_regs[24]) {
            ff_shutdown_code = 8;
            sched_shutdown(lookup_static_string_id("Not a valid PWM pin"));
        }
        if (p->pin == pin)
            break;
    }

    uint32_t pclk = get_pclock_frequency((uint32_t)p->timer);
    uint32_t cdiv = 144000000UL / pclk;
    if (cdiv > 1)
        cdiv >>= 1;
    uint32_t psc = cycle_time / (cdiv * 254U);
    if (psc > 0)
        psc -= 1U;
    else if (psc > 65535U)
        psc = 65535U;

    gpio_peripheral(p->pin, p->function, 0);

    if (!is_enabled_pclock((uint32_t)p->timer))
        enable_pclock_rcc((uint32_t)p->timer);

    TIM_PwmModule *regs = p->timer;
    if (regs->CTRL1 & 1UL) {
        if (regs->PSC != (uint16_t)psc) {
            ff_shutdown_code = 9;
            sched_shutdown(lookup_static_string_id("PWM already programmed at different speed"));
        }
    } else {
        regs->PSC = (uint16_t)psc;
        regs->AR = 254U;
        regs->EVTGEN |= 1U;
    }

    volatile uint32_t *ccr;
    switch (p->channel) {
    case 1:
        regs->CCEN &= ~1UL;
        regs->CCMOD1 &= ~0x0073U;
        regs->CCMOD1 |= 0x006CU;
        regs->CCDAT1 = val;
        regs->CCEN |= 1UL;
        ccr = &regs->CCDAT1;
        break;
    case 2:
        regs->CCEN &= ~0x0010UL;
        regs->CCMOD1 &= ~0x7300U;
        regs->CCMOD1 |= 0x6C00U;
        regs->CCDAT2 = val;
        regs->CCEN |= 0x0010UL;
        ccr = &regs->CCDAT2;
        break;
    case 3:
        regs->CCEN &= ~0x0100UL;
        regs->CCMOD2 &= ~0x0073U;
        regs->CCMOD2 |= 0x006CU;
        regs->CCDAT3 = val;
        regs->CCEN |= 0x0100UL;
        ccr = &regs->CCDAT3;
        break;
    case 4:
        regs->CCEN &= ~0x1000UL;
        regs->CCMOD2 &= ~0x7300U;
        regs->CCMOD2 |= 0x6C00U;
        regs->CCDAT4 = val;
        regs->CCEN |= 0x1000UL;
        ccr = &regs->CCDAT4;
        break;
    default:
        ff_shutdown_code = 10;
        sched_shutdown(lookup_static_string_id("Invalid PWM channel"));
    }
    regs->CTRL1 |= 1UL;
    return (struct gpio_pwm){ .reg = ccr };
}

// ADDRESS: MCU 0x08006094
// ADDRESS: EBOARD 0x0801526c
void gpio_pwm_write(struct gpio_pwm g, uint32_t val) {
    *g.reg = val;
}

// ADDRESS: MCU 0x08006098
// ADDRESS: EBOARD 0x08015270
__attribute__((noipa))
void i2c_wait(I2C_Module *i2c, uint32_t set, uint32_t clear, uint32_t timeout) {
    for (;;) {
        uint32_t sr1 = i2c->STS1;
        if ((sr1 & set) == set && (sr1 & clear) == 0)
            return;
        if (!timer_is_before(timer_read_time(), timeout)) {
            ff_shutdown_code = 6;
            sched_shutdown(lookup_static_string_id("i2c timeout"));
        }
    }
}

// ADDRESS: MCU 0x080060e0
// ADDRESS: EBOARD 0x080152b8
__attribute__((noipa))
void i2c_start(I2C_Module *i2c, uint8_t addr, uint8_t xfer_len, uint32_t timeout) {
    i2c->CTRL1 = 0x0101U;
    i2c_wait(i2c, 1, 0, timeout);
    i2c->DAT = addr;
    if (addr & 1)
        i2c->CTRL1 |= 0x0400U;
    i2c_wait(i2c, 2, 0, timeout);
    uint32_t flag = irq_save();
    uint32_t sr2 = i2c->STS2;
    if ((addr & 1) && xfer_len == 1)
        i2c->CTRL1 = 0x0201U;
    irq_restore(flag);
    if (!(sr2 & 1)) {
        ff_shutdown_code = 7;
        sched_shutdown(lookup_static_string_id("Failed to send i2c addr"));
    }
}

// ADDRESS: MCU 0x08006164
// ADDRESS: EBOARD 0x0801533c
struct i2c_config i2c_setup(uint32_t bus, uint32_t rate, uint8_t addr) {
    if (bus >= 3) {
        ff_shutdown_code = 5;
        sched_shutdown(lookup_static_string_id("Unsupported i2c bus"));
    }
    I2C_Module *i2c = i2c_bus[bus].i2c;
    if (!is_enabled_pclock((uint32_t)i2c)) {
        enable_pclock_rcc((uint32_t)i2c);
        uint8_t scl = i2c_bus[bus].scl_pin;
        uint8_t sda = i2c_bus[bus].sda_pin;
        gpio_peripheral(scl, 0x0101, 1);
        gpio_peripheral(sda, 0x0101, 1);
        gpio_peripheral(sda, 0x0101, -1);
        gpio_peripheral(scl, 0x0101, -1);
        gpio_peripheral(scl, 0x0101, 1);
        gpio_peripheral(sda, 0x0101, 1);
        gpio_peripheral(scl, 0x0142, 1);
        gpio_peripheral(sda, 0x0142, 1);
        i2c->CTRL1 = 0x8000U;
        i2c->CTRL1 = 0;
        uint32_t pclk = get_pclock_frequency((uint32_t)i2c);
        uint32_t freq = pclk / 1000000U;
        i2c->CTRL2 = (uint16_t)freq;
        i2c->CLKCTRL = (uint16_t)(pclk / 200000U);
        i2c->TMRISE = (uint16_t)(freq + 1U);
        i2c->CTRL1 = 1U;
    }
    return (struct i2c_config){ .i2c = i2c, .addr = (uint8_t)(addr << 1) };
}

// ADDRESS: MCU 0x08006264
// ADDRESS: EBOARD 0x0801543c
void i2c_write(struct i2c_config config, uint8_t write_len, uint8_t *write) {
    I2C_Module *i2c = config.i2c;
    uint32_t timeout = timer_read_time() + timer_from_us(5000);
    i2c_start(i2c, config.addr, write_len, timeout);
    while (write_len--) {
        i2c->DAT = *write++;
        i2c_wait(i2c, 0x80, 0, timeout);
    }
    i2c->CTRL1 = 0x0201U;
    i2c_wait(i2c, 0, 0x80, timeout);
}

// ADDRESS: MCU 0x080062c4
// ADDRESS: EBOARD 0x0801549c
void i2c_read(struct i2c_config config, uint8_t reg_len, uint8_t *reg,
              uint8_t read_len, uint8_t *read) {
    I2C_Module *i2c = config.i2c;
    uint32_t timeout = timer_read_time() + timer_from_us(5000);
    uint8_t addr = config.addr | 1U;
    if (reg_len) {
        i2c_start(i2c, config.addr, reg_len, timeout);
        while (reg_len--) {
            i2c->DAT = *reg++;
            i2c_wait(i2c, 0x80, 0, timeout);
        }
    }
    i2c_start(i2c, addr, read_len, timeout);
    while (read_len--) {
        i2c_wait(i2c, 0x40, 0, timeout);
        uint32_t flag = irq_save();
        uint8_t b = (uint8_t)i2c->DAT;
        if (read_len == 1)
            i2c->CTRL1 = 0x0201U;
        irq_restore(flag);
        *read++ = b;
    }
    i2c_wait(i2c, 0, 0x40, timeout);
}

// ADDRESS: MCU 0x08006388
// ADDRESS: EBOARD 0x08015560
struct spi_config spi_setup(uint32_t bus, uint8_t mode, uint32_t rate) {
    if (bus >= 5) {
        ff_shutdown_code = 4;
        sched_shutdown(lookup_static_string_id("Invalid spi bus"));
    }
    SPI_Module *spi = spi_bus[bus].spi;
    if (!is_enabled_pclock((uint32_t)spi)) {
        enable_pclock_rcc((uint32_t)spi);
        gpio_peripheral(spi_bus[bus].miso_pin, spi_bus[bus].function, 1);
        gpio_peripheral(spi_bus[bus].mosi_pin, spi_bus[bus].function, 0);
        gpio_peripheral(spi_bus[bus].sck_pin, spi_bus[bus].function, 0);
    }
    uint32_t pclk = get_pclock_frequency((uint32_t)spi);
    uint32_t div = 0;
    while ((pclk >> (div + 1)) > rate && div < 7)
        div++;
    uint32_t cr1 = (div << 3) | mode | 0x0344U;
    return (struct spi_config){ .spi = spi, .spi_cr1 = cr1 };
}

// ADDRESS: MCU 0x0800642c
// ADDRESS: EBOARD 0x08015604
void spi_prepare(struct spi_config config) {
    SPI_Module *spi = config.spi;
    uint32_t cr1 = spi->CTRL1;
    if (cr1 == config.spi_cr1)
        return;
    spi->CTRL1 = (uint16_t)(cr1 & ~0x40U);
    (void)spi->CTRL1;
    spi->CTRL1 = (uint16_t)config.spi_cr1;
}

// ADDRESS: MCU 0x08006450
// ADDRESS: EBOARD 0x08015628
void spi_transfer(struct spi_config config, uint8_t receive_data,
                  uint8_t len, uint8_t *data) {
    SPI_Module *spi = config.spi;
    while (len--) {
        uint8_t outbuf = *data;
        *(volatile uint8_t *)&spi->DAT = outbuf;
        while (!(spi->STS & 1U)) {
        }
        uint8_t inbuf = *(volatile uint8_t *)&spi->DAT;
        if (receive_data)
            *data = inbuf;
        data++;
    }
    while ((spi->STS & 0x82U) != 2U) {
    }
}
