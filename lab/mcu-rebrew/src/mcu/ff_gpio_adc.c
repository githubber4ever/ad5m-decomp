#include <stdint.h>
#include "n32g45x_regs.h"
#include "klipper_mcu.h"

#ifdef BOARD_EBOARD
#define ADC1  ((ADC_Module *)0x40020800UL)
#define GPIO_ADC_PORT ((GPIO_Module *)0x40010800UL)
#else
#define ADC1  ((ADC_Module *)0x40020C00UL)
#define GPIO_ADC_PORT ((GPIO_Module *)0x40011000UL)
#endif

struct gpio_adc {
    ADC_Module *adc;
    uint32_t chan;
};

struct gpio_out {
    GPIO_Module *regs;
    uint32_t bit;
};

struct rcc_info {
    volatile uint32_t *en_reg;
    volatile uint32_t *rst_reg;
    uint32_t bit;
};

static const uint8_t adc_pins[15] = {
#ifdef BOARD_EBOARD
    4, 0, 1, 6, 3, 84, 32, 33, 34, 35, 82, 2, 37, 18, 254
#else
    0, 4, 5, 17, 7, 36, 32, 33, 34, 35, 82, 2, 37, 18, 254
#endif
};
GPIO_Module *const digital_regs[7] = {
    (GPIO_Module *)0x40010800UL,
    (GPIO_Module *)0x40010C00UL,
    (GPIO_Module *)0x40011000UL,
    (GPIO_Module *)0x40011400UL,
    (GPIO_Module *)0x40011800UL,
    (GPIO_Module *)0x40011C00UL,
    (GPIO_Module *)0x40012000UL,
};

extern struct rcc_info get_rcc_info(uint32_t periph_base);
extern uint32_t is_enabled_pclock(uint32_t periph_base);
extern void enable_pclock(uint32_t periph_base);
extern void gpio_peripheral(uint32_t gpio, uint32_t mode, int pullup);
extern uint32_t timer_from_us(uint32_t us);
extern void RCC_EnableAHBPeriphClk(uint32_t periph, FunctionalState cmd);
extern void RCC_EnableAPB2PeriphClk(uint32_t periph, FunctionalState cmd);
extern void ADC_ConfigClk(uint32_t mode, uint32_t prescaler);
extern void ADC_Enable(ADC_Module *adc, FunctionalState cmd);
extern FlagStatus ADC_GetFlagStatusNew(ADC_Module *adc, uint8_t flag);
extern void ADC_StartCalibration(ADC_Module *adc);
extern FlagStatus ADC_GetCalibrationStatus(ADC_Module *adc);
extern void ADC_ConfigRegularChannel(ADC_Module *adc, uint8_t ch, uint8_t rank, uint8_t sample_time);
extern void ADC_EnableSoftwareStartConv(ADC_Module *adc, FunctionalState cmd);
extern void GPIO_InitPeripheral(GPIO_Module *gpio, GPIO_InitType *init);
extern void FLASH_Unlock(void);
extern void FLASH_Lock(void);
extern FLASH_STS FLASH_EraseOnePage(uint32_t page_addr);
extern FLASH_STS FLASH_ProgramWord(uint32_t addr, uint32_t data);

// ADDRESS: MCU 0x08005a10
// ADDRESS: EBOARD 0x08014c60
struct gpio_adc gpio_adc_setup(uint32_t pin) {
    int chan;
    for (chan = 0; ; chan++) {
        if (chan >= 15) {
            ff_shutdown_code = 13;
            sched_shutdown(lookup_static_string_id("Not a valid ADC pin"));
        }
        if (adc_pins[chan] == pin)
            break;
    }
    if (!is_enabled_pclock((uint32_t)(uintptr_t)ADC1)) {
#ifdef BOARD_EBOARD
        RCC_EnableAHBPeriphClk(0x1000U, ENABLE);
#else
        RCC_EnableAHBPeriphClk(0x2000U, ENABLE);
#endif
        ADC_ConfigClk(0, 7);
        ADC_Enable(ADC1, ENABLE);
        while (ADC_GetFlagStatusNew(ADC1, 0x20) == RESET) {
        }
        ADC_StartCalibration(ADC1);
        while (ADC_GetCalibrationStatus(ADC1) != RESET) {
        }
    }
#ifdef BOARD_EBOARD
    RCC_EnableAPB2PeriphClk(0x04U, ENABLE);
    GPIO_InitType gpio;
    gpio.Pin = 0x0003U;
#else
    RCC_EnableAPB2PeriphClk(0x10U, ENABLE);
    GPIO_InitType gpio;
    gpio.Pin = 0x000CU;
#endif
    gpio.GPIO_Mode = 0;
    GPIO_InitPeripheral(GPIO_ADC_PORT, &gpio);
    return (struct gpio_adc){ .adc = ADC1, .chan = (uint32_t)chan };
}

// ADDRESS: MCU 0x08005ac0
// ADDRESS: EBOARD 0x08014d14
uint32_t gpio_adc_sample(struct gpio_adc g) {
    ADC_ConfigRegularChannel(g.adc, (uint8_t)g.chan, 1, 5);
    ADC_EnableSoftwareStartConv(g.adc, ENABLE);
    uint32_t sr = g.adc->STS;
    if (sr & 0x10UL) {
        if ((sr & 0x02UL) && g.adc->RSEQ3 == g.chan)
            return 0;
        return timer_from_us(20);
    }
    g.adc->RSEQ3 = g.chan;
    g.adc->CTRL2 = 0x00de0001UL;
    return timer_from_us(20);
}

// ADDRESS: MCU 0x08005b18
// ADDRESS: EBOARD 0x08014d6c
uint16_t gpio_adc_read(struct gpio_adc g) {
    g.adc->STS = ~0x10U;
    return (uint16_t)g.adc->DAT;
}

// ADDRESS: MCU 0x08005b30
// ADDRESS: EBOARD 0x08014d84
void gpio_adc_cancel_sample(struct gpio_adc g) {
    ADC_Module *adc = g.adc;
    uint32_t chan = g.chan;
    uint32_t flag = irq_save();
    if ((adc->STS & 0x10UL) && adc->RSEQ3 == chan) {
        adc->STS = ~0x10U;
        (void)adc->DAT;
    }
    irq_restore(flag);
}

// ADDRESS: MCU 0x08005b6c
// ADDRESS: EBOARD 0x08014dc0
void enable_pclock_rcc(uint32_t periph_base) {
    struct rcc_info info = get_rcc_info(periph_base);
    uint32_t flag = irq_save();
    *info.en_reg |= info.bit;
    (void)*info.en_reg;
    if (info.rst_reg) {
        *info.rst_reg = info.bit;
        *info.rst_reg = 0;
    }
    irq_restore(flag);
}

// ADDRESS: MCU 0x08005b9c
// ADDRESS: EBOARD 0x08014df0
__attribute__((noinline))
uint32_t is_enabled_pclock(uint32_t periph_base) {
    struct rcc_info info = get_rcc_info(periph_base);
    return *info.en_reg & info.bit;
}

static uint32_t regs_to_pin(GPIO_Module *regs, uint32_t bit) {
    uint32_t i;
    for (i = 0; i < 7; i++) {
        if (digital_regs[i] == regs) {
            uint32_t pin = i * 16U;
            int j;
            for (j = 0; j < 16; j++) {
                if (bit & (1U << j))
                    return pin + (uint32_t)j;
            }
            return pin;
        }
    }
    return 0;
}

// ADDRESS: MCU 0x08005bb8
// ADDRESS: EBOARD 0x08014e0c
__attribute__((noipa))
void gpio_out_reset(struct gpio_out g, uint32_t val) {
    uint32_t pin = regs_to_pin(g.regs, g.bit);
    uint32_t flag = irq_save();
    if (val) {
        g.regs->PBSC = g.bit;
        gpio_peripheral(pin, 1, 0);
        irq_restore(flag);
    } else {
        g.regs->PBSC = g.bit << 16;
        gpio_peripheral(pin, 1, 0);
        irq_restore(flag);
    }
}

static int gpio_valid(uint32_t pin) {
    return pin < 7U * 16U && digital_regs[pin >> 4];
}

// ADDRESS: MCU 0x08005c28
// ADDRESS: EBOARD 0x08014e7c
struct gpio_out gpio_out_setup(uint32_t pin, uint32_t val) {
    if (!gpio_valid(pin)) {
        ff_shutdown_code = 11;
        sched_shutdown(lookup_static_string_id("Not an output pin"));
    }
    GPIO_Module *regs = digital_regs[pin >> 4];
    enable_pclock((uint32_t)(uintptr_t)regs);
    struct gpio_out g = { .regs = regs, .bit = 1UL << (pin & 15U) };
    gpio_out_reset(g, val);
    return g;
}

// ADDRESS: MCU 0x08005c88
// ADDRESS: EBOARD 0x08014edc
void gpio_out_toggle_noirq(struct gpio_out g) {
    g.regs->POD ^= g.bit;
}

static inline void gpio_out_toggle_inner(struct gpio_out g) {
    GPIO_Module *regs = g.regs;
    regs->POD ^= g.bit;
}

// ADDRESS: MCU 0x08005c9c
// ADDRESS: EBOARD 0x08014ef0
void gpio_out_toggle(struct gpio_out g) {
    uint32_t flag = irq_save();
    gpio_out_toggle_inner(g);
    irq_restore(flag);
}

// ADDRESS: MCU 0x08005cc0
// ADDRESS: EBOARD 0x08014f14
void ff_flash_write_boot_flag(uint32_t flag) {
    FLASH_Unlock();
    FLASH_EraseOnePage(0x0807F800UL);
    FLASH_ProgramWord(0x0807F800UL, flag);
    FLASH_Lock();
}

struct gpio_in {
    GPIO_Module *regs;
    uint32_t bit;
};

// ADDRESS: MCU 0x08005e00
// ADDRESS: EBOARD 0x08014fd8
__attribute__((noipa))
void gpio_in_reset(struct gpio_in g, int32_t pull_up) {
    uint32_t pin = regs_to_pin(g.regs, g.bit);
    uint32_t flag = irq_save();
    gpio_peripheral(pin, 0, pull_up);
    irq_restore(flag);
}

// ADDRESS: MCU 0x08005e68
// ADDRESS: EBOARD 0x08015040
struct gpio_in gpio_in_setup(uint32_t pin, int32_t pull_up) {
    if (pin >= 7U * 16U) {
        ff_shutdown_code = 12;
        sched_shutdown(lookup_static_string_id("Not a valid input pin"));
    }
    GPIO_Module *regs = digital_regs[pin >> 4];
    if (!regs) {
        ff_shutdown_code = 12;
        sched_shutdown(lookup_static_string_id("Not a valid input pin"));
    }
    struct gpio_in g = { .regs = regs, .bit = 1UL << (pin & 15U) };
    gpio_in_reset(g, pull_up);
    return g;
}

// ADDRESS: MCU 0x08005eb8
// ADDRESS: EBOARD 0x08015090
uint8_t gpio_in_read(struct gpio_in g) {
    return !!(g.regs->PID & g.bit);
}
