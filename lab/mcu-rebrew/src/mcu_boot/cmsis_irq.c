/**
 * cmsis_irq.c - ARM Cortex-M4F CMSIS IRQ primitives, reset, GPIO write, and main()
 *
 * Clean-room standard ARM CMSIS + Klipper ARM Cortex-M4 primitives matching
 * Mainboard-20230831.bin and Eboard-20231012.bin.
 */

#include <stdint.h>
#include "n32g45x_regs.h"
#include "klipper_mcu.h"

struct gpio_out {
    GPIO_Module *regs;
    uint32_t bit;
};

/* External symbols from src/mcu/ C files */
extern void SystemInit(void);
extern void sched_main(void);
extern void enable_pclock_rcc(uint32_t periph_base);
extern void RCC_EnableAPB1PeriphClk(uint32_t periph, FunctionalState cmd);
extern void RCC_EnableAPB2PeriphClk(uint32_t periph, FunctionalState cmd);
extern void GPIO_ConfigPinRemap(uint32_t remap, FunctionalState cmd);
extern void PWR_BackupAccessEnable(FunctionalState cmd);
extern void BKP_WriteBkpData(uint16_t bkp_dat, uint16_t data);
extern uint32_t afio_mapr;

/* -------------------------------------------------------------------------
 * ARM Cortex-M4 CMSIS IRQ Primitives
 * ------------------------------------------------------------------------- */

__attribute__((weak))
void irq_disable(void) {
    __asm__ volatile("cpsid i" ::: "memory");
}

__attribute__((weak))
void irq_enable(void) {
    __asm__ volatile("cpsie i" ::: "memory");
}

__attribute__((weak))
uint32_t irq_save(void) {
    uint32_t primask;
    __asm__ volatile("mrs %0, primask\n\tcpsid i" : "=r"(primask) :: "memory");
    return primask;
}

__attribute__((weak))
void irq_restore(uint32_t flag) {
    __asm__ volatile("msr primask, %0" :: "r"(flag) : "memory");
}

__attribute__((weak))
void irq_poll(void) {
    __asm__ volatile("cpsie i\n\tnop\n\tcpsid i" ::: "memory");
}

/* Klipper src/generic/armcm_irq.c: exit active exception handler via EXC_RETURN */
__attribute__((weak))
void clear_active_irq(void) {
    uint32_t psr;
    __asm__ volatile("mrs %0, psr" : "=r"(psr));
    if (!(psr & 0x1ffU))
        return;
    __asm__ volatile(
        "mov    r3, #0x01000000\n\t"
        "mvn    r2, #6\n\t"
        "push   {r3}\n\t"
        "adr    r1, 1f\n\t"
        "push   {r1}\n\t"
        "push   {r0-r4, lr}\n\t"
        "bx     r2\n\t"
        "1:\n\t"
        ::: "r0", "r1", "r2", "r3", "cc", "memory");
}

/* Klipper reset command / FlashForge bootloader BKP magic + NVIC_SystemReset */
__attribute__((weak))
void armcm_reset(void) {
    RCC_EnableAPB1PeriphClk(0x18000000UL, ENABLE);
    PWR_BackupAccessEnable(ENABLE);
    BKP_WriteBkpData(4, 0x1234U);
    __asm__ volatile("dsb sy" ::: "memory");
    SCB->AIRCR = 0x05FA0004UL | (SCB->AIRCR & 0x00000700UL);
    __asm__ volatile("dsb sy" ::: "memory");
    for (;;) {
        __asm__ volatile("nop");
    }
}

/* N32G45x fast GPIO output write (PBSC = BSRR set, PBC = BRR reset) */
__attribute__((weak))
void gpio_out_write(struct gpio_out g, uint32_t val) {
    if (val)
        g.regs->PBSC = g.bit;
    else
        g.regs->PBC = g.bit;
}

/* -------------------------------------------------------------------------
 * Entry Point: main()
 * ------------------------------------------------------------------------- */

__attribute__((weak))
int main(void) {
#ifdef BOARD_EBOARD
    SystemInit();
#endif
    uint32_t zero = 0;
    __asm__ volatile("msr primask, %0\n\tcpsie i" :: "r"(zero) : "memory");

#ifdef BOARD_EBOARD
    SCB->VTOR = 0x08010000UL;
#else
    SCB->VTOR = 0x08000000UL;
#endif
    enable_pclock_rcc(0x40010000UL);
    uint32_t remap = (afio_mapr & ~0x07000000UL) | 0x02000000UL;
    afio_mapr = remap;
    AFIO->RMP_CFG = remap;

#ifndef BOARD_EBOARD
    RCC_EnableAPB2PeriphClk(1U, ENABLE);
    GPIO_ConfigPinRemap(0x00300200UL, ENABLE);
#endif

    sched_main();
    return 0;
}

/* -------------------------------------------------------------------------
 * Weak Fallbacks for Optional / In-Flight SDK & Klipper Symbols
 * (Strong definitions in src/mcu/ C files automatically override these at link time)
 * ------------------------------------------------------------------------- */

__attribute__((weak))
void NVIC_PriorityGroupConfig(uint32_t group) {
    SCB->AIRCR = 0x05FA0000UL | group;
}

__attribute__((weak))
uint32_t DMA_GetIntStatus(uint32_t flag, void *dma) {
    volatile uint32_t *regs = (volatile uint32_t *)dma;
    return (regs[0] & flag) ? 1U : 0U;
}

__attribute__((weak))
void DMA_ClrIntPendingBit(uint32_t flag, void *dma) {
    volatile uint32_t *regs = (volatile uint32_t *)dma;
    regs[1] = flag;
}

#ifdef BOARD_EBOARD
__attribute__((weak))
void ff_eboard_magic_cb(void) {
    armcm_reset();
}
#endif

/* Weak fallbacks for Klipper init/shutdown/task hooks if not yet in src/mcu/ C files */
__attribute__((weak)) void move_alloc_init(void) { move_free_init(); }
__attribute__((weak)) void gpiocmds_init(void) {}
__attribute__((weak)) void command_shutdown(void) {}
__attribute__((weak)) void basecmd_shutdown(void) {}
__attribute__((weak)) void adc_shutdown(void) {}
__attribute__((weak)) void spi_shutdown(void) {}
__attribute__((weak)) void neopixel_shutdown(void) {}
__attribute__((weak)) void endstop_shutdown(void) {}
__attribute__((weak)) void thermocouple_shutdown(void) {}
__attribute__((weak)) void stepper_task(void) {}
__attribute__((weak)) void mpu9250_task(void) {}
__attribute__((weak)) uint_fast8_t stepper_event(struct timer *t) { (void)t; return 0; }
__attribute__((weak)) void usart_init_extra(void) {}
__attribute__((weak)) void watchdog_reset(void) {}

__attribute__((weak)) void init_fn_1(void) {}
__attribute__((weak)) void init_fn_2(void) {}
__attribute__((weak)) void init_fn_3(void) {}
__attribute__((weak)) void init_fn_4(void) {}
__attribute__((weak)) void init_fn_5(void) {}

extern void ctr_run_initfuncs(void);
extern void ctr_run_shutdownfuncs(void);
extern void ctr_run_taskfuncs(void);

__attribute__((weak)) void run_init_funcs(void) { ctr_run_initfuncs(); }
__attribute__((weak)) void run_shutdown_funcs(void) { ctr_run_shutdownfuncs(); }
__attribute__((weak)) void run_task_funcs(void) { ctr_run_taskfuncs(); }
__attribute__((weak)) void _init(void) {}
