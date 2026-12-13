#include "n32g45x_regs.h"

typedef struct {
    uint32_t EXTI_Line;
    uint8_t EXTI_Mode;
    uint8_t EXTI_Trigger;
    FunctionalState EXTI_LineCmd;
} EXTI_InitType;

void SysTick_CLKSourceConfig(uint32_t SysTick_CLKSource) {
    if (SysTick_CLKSource == 0x00000004UL) {
        SCS->SYST_CTRL |= 0x00000004UL;
    }
}

// ADDRESS: MCU 0x08007364
/* Nationstech N32G45x StdPeriph SDK (136 B, LIBRARY) */
__attribute__((optimize("no-shrink-wrap")))
void EXTI_InitPeripheral(EXTI_InitType *EXTI_InitStruct) {
    uint32_t tmp = 0;
    tmp = (uint32_t)0x40010400UL;
    if (EXTI_InitStruct->EXTI_LineCmd != DISABLE) {
        EXTI->IMASK &= ~EXTI_InitStruct->EXTI_Line;
        EXTI->EMASK &= ~EXTI_InitStruct->EXTI_Line;
        tmp += EXTI_InitStruct->EXTI_Mode;
        *(volatile uint32_t *)tmp |= EXTI_InitStruct->EXTI_Line;
        EXTI->RT_CFG &= ~EXTI_InitStruct->EXTI_Line;
        EXTI->FT_CFG &= ~EXTI_InitStruct->EXTI_Line;
        if (EXTI_InitStruct->EXTI_Trigger == 0x10) {
            EXTI->RT_CFG |= EXTI_InitStruct->EXTI_Line;
            EXTI->FT_CFG |= EXTI_InitStruct->EXTI_Line;
        } else {
            tmp = (uint32_t)0x40010400UL;
            tmp += EXTI_InitStruct->EXTI_Trigger;
            *(volatile uint32_t *)tmp |= EXTI_InitStruct->EXTI_Line;
        }
    } else {
        tmp += EXTI_InitStruct->EXTI_Mode;
        *(volatile uint32_t *)tmp &= ~EXTI_InitStruct->EXTI_Line;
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
