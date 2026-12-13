#include "n32g45x_regs.h"

void SysTick_CLKSourceConfig(uint32_t SysTick_CLKSource) {
    if (SysTick_CLKSource == 0x00000004UL) {
        SCS->SYST_CTRL |= 0x00000004UL;
    }
}

INTStatus EXTI_GetITStatus(uint32_t EXTI_Line) {
    uint32_t enablestatus = EXTI->IMASK & EXTI_Line;
    if (((EXTI->PEND & EXTI_Line) != 0) && (enablestatus != 0)) {
        return SET;
    }
    return RESET;
}

void EXTI_ClrITPendBit(uint32_t EXTI_Line) {
    EXTI->PEND = EXTI_Line;
}
