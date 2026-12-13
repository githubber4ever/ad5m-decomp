#include <stdint.h>
#include "n32g45x_regs.h"
#include "klipper_mcu.h"

#define barrier() __atomic_signal_fence(__ATOMIC_SEQ_CST)

extern void NVIC_PriorityGroupConfig(uint32_t priority_group);
extern uint32_t SystemCoreClock;

typedef struct {
    volatile uint32_t PAD[34];
    volatile uint32_t CPACR;
} SCB_CPACR_Type;

// ADDRESS: MCU 0x08005680
// ADDRESS: EBOARD 0x0801493c
void SystemInit(void) {
    ((SCB_CPACR_Type *)0xE000ED00UL)->CPACR |= (3UL << 20) | (3UL << 22);
    RCC->CTRL |= 0x00000001UL;
    RCC->CFG &= 0xF8FFC000UL;
    RCC->CTRL &= 0xFEF6FFFFUL;
    RCC->CTRL &= 0xFFFBFFFFUL;
    RCC->CFG &= 0xF700FFFFUL;
    RCC->CFG2 = 0x00000000UL;
    RCC->CFG3 = 0x00000000UL;
    RCC->CLKINT = 0x009F0000UL;
    RCC->APB1PCLKEN |= 0x10000000UL;
    *(volatile uint32_t *)0x4000700CUL |= 0x00000001UL;
    RCC->APB1PCLKEN &= ~0x10000000UL;
    FLASH->AC |= 0x00000090UL;

    RCC->CTRL |= 0x00010000UL;
    uint32_t cnt = 0;
    uint32_t hse_status;
    do {
        hse_status = RCC->CTRL & 0x00020000UL;
        cnt++;
    } while ((hse_status == 0) && (cnt != 0xFFFFU));

    if ((RCC->CTRL & 0x00020000UL) != 0) {
        FLASH->AC &= ~0x00000003UL;
        FLASH->AC |= 0x00000004UL;
        RCC->CFG |= 0x00000000UL;
        RCC->CFG |= 0x00002000UL;
        RCC->CFG |= 0x00000500UL;
        RCC->CFG &= ~0x083F0000UL;
        RCC->CFG |= 0x081F0000UL;
        RCC->CTRL |= 0x01000000UL;
        while ((RCC->CTRL & 0x02000000UL) == 0) {
        }
        RCC->CFG &= ~0x00000003UL;
        RCC->CFG |= 0x00000002UL;
        while ((RCC->CFG & 0x0000000CUL) != 0x08UL) {
        }
    } else {
        SystemCoreClock = 8000000UL;
    }

#ifdef BOARD_EBOARD
    SCB->VTOR = 0x08010000UL;
#else
    SCB->VTOR = 0x08000000UL;
#endif
}

struct rcc_info {
    volatile uint32_t *en_reg;
    volatile uint32_t *rst_reg;
    uint32_t bit;
};

// ADDRESS: MCU 0x08006494
// ADDRESS: EBOARD 0x080156a0
struct rcc_info get_rcc_info(uint32_t periph_base) {
    if (periph_base >= 0x40018000UL) {
        return (struct rcc_info){
            .en_reg = &RCC->AHBPCLKEN,
            .rst_reg = (volatile uint32_t *)0,
            .bit = 1UL << ((periph_base - 0x40018000UL) / 0x400UL),
        };
    }
    if (periph_base >= 0x40010000UL) {
        return (struct rcc_info){
            .en_reg = &RCC->APB2PCLKEN,
            .rst_reg = &RCC->APB2PRST,
            .bit = 1UL << ((periph_base - 0x40010000UL) / 0x400UL),
        };
    }
    return (struct rcc_info){
        .en_reg = &RCC->APB1PCLKEN,
        .rst_reg = &RCC->APB1PRST,
        .bit = 1UL << ((periph_base - 0x40000000UL) / 0x400UL),
    };
}

// ADDRESS: MCU 0x0800651c
// ADDRESS: EBOARD 0x08015728
uint32_t get_pclock_frequency(uint32_t periph_base) {
    (void)periph_base;
    return 72000000UL;
}

// ADDRESS: MCU 0x08006524
// ADDRESS: EBOARD 0x08015730
void enable_pclock(uint32_t periph_base) {
    RCC->APB2PCLKEN |= 1UL << ((periph_base - 0x40010000UL) >> 10);
    (void)RCC->APB2PCLKEN;
}

extern GPIO_Module *const digital_regs[];
extern uint32_t afio_mapr;

static void afio_remap(uint32_t mask, uint32_t val) {
    afio_mapr = (afio_mapr & ~mask) | val;
    AFIO->RMP_CFG = afio_mapr;
}

// ADDRESS: MCU 0x08006544
// ADDRESS: EBOARD 0x08015750
void gpio_peripheral(uint32_t gpio, uint32_t mode, int pullup) {
    GPIO_Module *regs = digital_regs[gpio >> 4];
    enable_pclock((uint32_t)regs);

    uint32_t pos = gpio & 15U;
    uint32_t shift = (gpio & 7U) * 4U;
    uint32_t msk = 0xfUL << shift;
    uint32_t m;
    if (mode == 0) {
        m = pullup ? 0x8U : 0x4U;
    } else if (mode == 1) {
        m = 0x1U;
    } else if (mode == 0x101) {
        m = 0x5U;
    } else if (mode == 3) {
        m = 0x0U;
    } else if (mode & 0x100) {
        m = 0xdU;
    } else if (pullup > 0) {
        m = 0x8U;
    } else {
        m = 0x9U;
    }
    m <<= shift;

    if (gpio & 8U)
        regs->PH_CFG = (regs->PH_CFG & ~msk) | m;
    else
        regs->PL_CFG = (regs->PL_CFG & ~msk) | m;

    if (pullup > 0)
        regs->PBSC = 1UL << pos;
    else if (pullup < 0)
        regs->PBSC = 1UL << (pos + 16U);

    if (gpio == 13 || gpio == 14)
        afio_remap(0x07000000UL, 0x04000000UL);

    uint32_t af = (mode >> 4) & 0xfU;
    if (af == 1) {
        if (gpio == 15 || gpio == 19)
            afio_remap(0x0300UL, 0x0100UL);
        else if (gpio == 26 || gpio == 27)
            afio_remap(0x0300UL, 0x0200UL);
    } else if (af == 2) {
        if (gpio == 20 || gpio == 21)
            afio_remap(0x0c00UL, 0x0800UL);
        else if (gpio >= 38 && gpio <= 41)
            afio_remap(0x0c00UL, 0x0c00UL);
        else if (gpio >= 60 && gpio <= 63)
            afio_remap(0x1000UL, 0x1000UL);
    } else if (af == 4) {
        if (gpio == 24 || gpio == 25)
            afio_remap(0x0002UL, 0x0002UL);
    } else if (af == 5) {
        if (gpio >= 19 && gpio <= 21)
            afio_remap(0x0001UL, 0x0001UL);
    } else if (af == 7) {
        if (gpio == 22 || gpio == 23)
            afio_remap(0x0004UL, 0x0004UL);
        else if (gpio == 53 || gpio == 54)
            afio_remap(0x0008UL, 0x0008UL);
        else if (gpio == 56 || gpio == 57)
            afio_remap(0x0030UL, 0x0030UL);
    } else if (af == 9) {
        if (gpio == 24 || gpio == 25)
            afio_remap(0x6000UL, 0x4000UL);
        else if (gpio == 48 || gpio == 49)
            afio_remap(0x6000UL, 0x6000UL);
    }
}

// ADDRESS: MCU 0x08006a18
// ADDRESS: EBOARD 0x08015c40
void *dynalloc_start(void) {
#ifdef BOARD_EBOARD
    return (void *)0x2000026cUL;
#else
    return (void *)0x200002dcUL;
#endif
}

// ADDRESS: MCU 0x08006ae4
// ADDRESS: EBOARD 0x08015d0c
void timer_init(void) {
    SCB->DEMCR |= (1UL << 24);
    DWT->CTRL |= 1UL;
    DWT->CYCCNT = 0;

    uint32_t flag = irq_save();
    SCB->SHP[11] = 0x20;
    NVIC_PriorityGroupConfig(4);
    barrier();
    SCS->SYST_CTRL = 7;
    barrier();
    SCS->SYST_LOAD = 0;
    SCS->SYST_VAL = 0;
    SCB->ICSR = (1UL << 26);
    irq_restore(flag);
}

#ifdef BOARD_EBOARD
typedef struct {
    volatile uint32_t KEY;
    volatile uint32_t PREDIV;
    volatile uint32_t RELV;
    volatile uint32_t STS;
} IWDG_Module;
#define IWDG ((IWDG_Module *)0x40003000UL)

// ADDRESS: EBOARD 0x0801566c
void watchdog_reset(void) {
    IWDG->KEY = 0xAAAAU;
}

// ADDRESS: EBOARD 0x0801567c
void watchdog_init(void) {
    IWDG->KEY = 0x5555U;
    IWDG->PREDIV = 0U;
    IWDG->RELV = 0x0FFFU;
    IWDG->KEY = 0xCCCCU;
}
#endif
