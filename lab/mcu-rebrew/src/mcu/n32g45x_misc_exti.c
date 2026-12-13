#include "n32g45x_regs.h"

typedef struct {
    uint32_t EXTI_Line;
    uint8_t EXTI_Mode;
    uint8_t EXTI_Trigger;
    FunctionalState EXTI_LineCmd;
} EXTI_InitType;

// ADDRESS: MCU 0x080071b8
// ADDRESS: EBOARD 0x08016008
void NVIC_Init(NVIC_InitType *NVIC_InitStruct) {
    uint32_t tmppriority = 0x00, tmppre = 0x00, tmpsub = 0x0F;

    if (NVIC_InitStruct->NVIC_IRQChannelCmd != DISABLE) {
        tmppriority = (0x700 - ((SCB->AIRCR) & (uint32_t)0x700)) >> 0x08;
        tmppre = (0x4 - tmppriority);
        tmpsub = tmpsub >> tmppriority;

        tmppriority = (uint32_t)NVIC_InitStruct->NVIC_IRQChannelPreemptionPriority << tmppre;
        tmppriority |= NVIC_InitStruct->NVIC_IRQChannelSubPriority & tmpsub;
        tmppriority = tmppriority << 0x04;

        NVIC->IP[NVIC_InitStruct->NVIC_IRQChannel] = tmppriority;
        NVIC->ISER[NVIC_InitStruct->NVIC_IRQChannel >> 0x05] =
            (uint32_t)0x01 << (NVIC_InitStruct->NVIC_IRQChannel & (uint8_t)0x1F);
    } else {
        NVIC->ICER[NVIC_InitStruct->NVIC_IRQChannel >> 0x05] =
            (uint32_t)0x01 << (NVIC_InitStruct->NVIC_IRQChannel & (uint8_t)0x1F);
    }
}

// ADDRESS: MCU 0x08007228
// ADDRESS: EBOARD 0x08016078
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

// ADDRESS: MCU 0x080073ec
// ADDRESS: EBOARD 0x080161b4
INTStatus EXTI_GetITStatus(uint32_t EXTI_Line) {
    uint32_t enablestatus = EXTI->IMASK & EXTI_Line;
    if (((EXTI->PEND & EXTI_Line) != 0) && (enablestatus != 0)) {
        return SET;
    }
    return RESET;
}

// ADDRESS: MCU 0x08007408
// ADDRESS: EBOARD 0x080161d0
void EXTI_ClrITPendBit(uint32_t EXTI_Line) {
    EXTI->PEND = EXTI_Line;
}
