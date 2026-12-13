#include "n32g45x_regs.h"

void TIM_Enable(TIM_Module *TIMx, FunctionalState Cmd) {
    if (Cmd != DISABLE) {
        TIMx->CTRL1 |= 0x0001U;
    } else {
        TIMx->CTRL1 &= ~0x0001U;
    }
}

void TIM_ConfigInt(TIM_Module *TIMx, uint16_t TIM_IT, FunctionalState Cmd) {
    if (Cmd != DISABLE) {
        TIMx->DINTEN |= TIM_IT;
    } else {
        TIMx->DINTEN &= (uint16_t)~TIM_IT;
    }
}

// ADDRESS: MCU 0x080075f0
/* Nationstech N32G45x StdPeriph SDK (22 B, LIBRARY) */
INTStatus TIM_GetIntStatus(TIM_Module *TIMx, uint32_t TIM_IT) {
    uint32_t itstatus = TIMx->STS & TIM_IT;
    uint16_t itenable = TIMx->DINTEN & TIM_IT;
    if ((itstatus != 0) && (itenable != 0)) {
        return SET;
    }
    return RESET;
}

void TIM_ClrIntPendingBit(TIM_Module *TIMx, uint16_t TIM_IT) {
    TIMx->STS &= ~TIM_IT;
}
