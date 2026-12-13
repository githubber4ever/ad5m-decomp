#include <stdint.h>
#include "n32g45x_regs.h"
#include "klipper_mcu.h"

extern void SystemInit(void);
extern void sched_main(void);
extern void enable_pclock_rcc(uint32_t periph_base);
extern void RCC_EnableAPB1PeriphClk(uint32_t periph, FunctionalState cmd);
extern void RCC_EnableAPB2PeriphClk(uint32_t periph, FunctionalState cmd);
extern void GPIO_ConfigPinRemap(uint32_t remap, FunctionalState cmd);
extern void PWR_BackupAccessEnable(FunctionalState cmd);
extern void BKP_WriteBkpData(uint16_t bkp_dat, uint16_t data);
extern uint32_t afio_mapr;

// ADDRESS: MCU 0x08006790
// ADDRESS: EBOARD 0x080159a0
void main(void) {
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
}

// ADDRESS: MCU 0x08006a28
// ADDRESS: EBOARD 0x08015c50
void irq_disable(void) {
    __asm__ volatile("cpsid i" ::: "memory");
}

// ADDRESS: MCU 0x08006a2c
// ADDRESS: EBOARD 0x08015c54
void irq_enable(void) {
    __asm__ volatile("cpsie i" ::: "memory");
}

// ADDRESS: MCU 0x08006a30
// ADDRESS: EBOARD 0x08015c58
uint32_t irq_save(void) {
    uint32_t primask;
    __asm__ volatile("mrs %0, primask\n\tcpsid i" : "=r"(primask) :: "memory");
    return primask;
}

// ADDRESS: MCU 0x08006a38
// ADDRESS: EBOARD 0x08015c60
void irq_restore(uint32_t flag) {
    __asm__ volatile("msr primask, %0" :: "r"(flag) : "memory");
}

// ADDRESS: MCU 0x08006a40
// ADDRESS: EBOARD 0x08015c68
void irq_poll(void) {
    __asm__ volatile("cpsie i\n\tnop\n\tcpsid i" ::: "memory");
}

// ADDRESS: MCU 0x08006a4c
// ADDRESS: EBOARD 0x08015c74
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

// ADDRESS: MCU 0x08006a6c
// ADDRESS: EBOARD 0x08015c94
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

// ADDRESS: MCU 0x08006c5c
// ADDRESS: EBOARD 0x08015e7c
__attribute__((naked))
void Reset_Handler(void) {
    __asm__ volatile(
        "movs   r1, #0\n\t"
        "b      2f\n"
        "1:\n\t"
        "ldr    r3, =_sidata\n\t"
        "ldr    r3, [r3, r1]\n\t"
        "str    r3, [r0, r1]\n\t"
        "adds   r1, r1, #4\n"
        "2:\n\t"
        "ldr    r0, =_sdata\n\t"
        "ldr    r3, =_edata\n\t"
        "adds   r2, r0, r1\n\t"
        "cmp    r2, r3\n\t"
        "bcc    1b\n\t"
        "ldr    r2, =_sbss\n\t"
        "b      4f\n"
        "3:\n\t"
        "movs   r3, #0\n\t"
        "str    r3, [r2], #4\n"
        "4:\n\t"
        "ldr    r3, =_ebss\n\t"
        "cmp    r2, r3\n\t"
        "bcc    3b\n\t"
        "bl     SystemInit\n\t"
        "bl     __libc_init_array\n\t"
        "bl     main\n\t"
        "bx     lr\n\t"
        ".ltorg\n"
    );
}

// ADDRESS: MCU 0x08006ca4
// ADDRESS: EBOARD 0x08015ec4
__attribute__((naked, weak))
void Default_Handler(void) {
    __asm__ volatile(
        "1:\n\t"
        "b      1b\n"
    );
}

// ADDRESS: MCU 0x08007b20
// ADDRESS: EBOARD 0x08016700
__attribute__((naked))
void _init(void) {
    __asm__ volatile(
        "push   {r3, r4, r5, r6, r7, lr}\n\t"
        "nop\n\t"
        "pop    {r3, r4, r5, r6, r7}\n\t"
        "pop    {r3}\n\t"
        "mov    lr, r3\n\t"
        "bx     lr\n"
    );
}

// ADDRESS: MCU 0x08007b2c
// ADDRESS: EBOARD 0x0801670c
__attribute__((naked))
void _fini(void) {
    __asm__ volatile(
        "push   {r3, r4, r5, r6, r7, lr}\n\t"
        "nop\n\t"
        "pop    {r3, r4, r5, r6, r7}\n\t"
        "pop    {r3}\n\t"
        "mov    lr, r3\n\t"
        "bx     lr\n"
    );
}
