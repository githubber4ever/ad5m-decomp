#include "n32g45x_regs.h"

void RCC_EnableAHBPeriphClk(uint32_t RCC_AHBPeriph, FunctionalState Cmd) {
    if (Cmd != DISABLE) {
        RCC->AHBPCLKEN |= RCC_AHBPeriph;
    } else {
        RCC->AHBPCLKEN &= ~RCC_AHBPeriph;
    }
}

void RCC_EnableAPB2PeriphClk(uint32_t RCC_APB2Periph, FunctionalState Cmd) {
    if (Cmd != DISABLE) {
        RCC->APB2PCLKEN |= RCC_APB2Periph;
    } else {
        RCC->APB2PCLKEN &= ~RCC_APB2Periph;
    }
}

void RCC_EnableAPB1PeriphClk(uint32_t RCC_APB1Periph, FunctionalState Cmd) {
    if (Cmd != DISABLE) {
        RCC->APB1PCLKEN |= RCC_APB1Periph;
    } else {
        RCC->APB1PCLKEN &= ~RCC_APB1Periph;
    }
}
