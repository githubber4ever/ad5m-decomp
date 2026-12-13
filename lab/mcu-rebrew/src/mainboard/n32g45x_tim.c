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

void TIM_ClrIntPendingBit(TIM_Module *TIMx, uint16_t TIM_IT) {
    TIMx->STS &= ~TIM_IT;
}
