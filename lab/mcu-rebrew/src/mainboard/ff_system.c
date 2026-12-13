#include <stdint.h>
#include "n32g45x_regs.h"
#include "klipper_mcu.h"

#define barrier() __atomic_signal_fence(__ATOMIC_SEQ_CST)

extern void NVIC_PriorityGroupConfig(uint32_t priority_group);

// ADDRESS: MCU 0x0800651c
uint32_t get_pclock_frequency(uint32_t periph_base) {
    (void)periph_base;
    return 72000000UL;
}

// ADDRESS: MCU 0x08006524
void enable_pclock(uint32_t periph_base) {
    RCC->APB2PCLKEN |= 1UL << ((periph_base - 0x40010000UL) >> 10);
    (void)RCC->APB2PCLKEN;
}

// ADDRESS: MCU 0x08006a18
void *dynalloc_start(void) {
    return (void *)0x200002dcUL;
}

// ADDRESS: MCU 0x08006ae4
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
