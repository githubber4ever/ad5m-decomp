#include "n32g45x_regs.h"

// ADDRESS: MCU 0x08007060
/* Nationstech N32G45x StdPeriph SDK (28 B, LIBRARY) */
void RCC_ConfigAdcPllClk(uint32_t RCC_ADCPLLCLKPrescaler, FunctionalState Cmd) {
    uint32_t tmpregister = RCC->CFG2;
    tmpregister &= ~0x000001F0UL;
    if (Cmd != DISABLE) {
        tmpregister |= RCC_ADCPLLCLKPrescaler;
    } else {
        tmpregister |= RCC_ADCPLLCLKPrescaler;
        tmpregister &= ~0x00000100UL;
    }
    RCC->CFG2 = tmpregister;
}

// ADDRESS: MCU 0x0800707c
/* Nationstech N32G45x StdPeriph SDK (20 B, LIBRARY) */
__attribute__((optimize("no-schedule-insns")))
void RCC_ConfigAdcHclk(uint32_t RCC_ADCHCLKPrescaler) {
    uint32_t tmpregister = RCC->CFG2;
    tmpregister &= ~0x0000000FUL;
    tmpregister |= RCC_ADCHCLKPrescaler;
    RCC->CFG2 = tmpregister;
}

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
