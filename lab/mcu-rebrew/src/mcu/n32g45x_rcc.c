#include "n32g45x_regs.h"

// ADDRESS: MCU 0x08007060
// ADDRESS: EBOARD 0x08015f90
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
// ADDRESS: EBOARD 0x08015fac
/* Nationstech N32G45x StdPeriph SDK (20 B, LIBRARY) */
__attribute__((optimize("no-schedule-insns")))
void RCC_ConfigAdcHclk(uint32_t RCC_ADCHCLKPrescaler) {
    uint32_t tmpregister = RCC->CFG2;
    tmpregister &= ~0x0000000FUL;
    tmpregister |= RCC_ADCHCLKPrescaler;
    RCC->CFG2 = tmpregister;
}

typedef struct {
    uint32_t SysclkFreq;
    uint32_t HclkFreq;
    uint32_t Pclk1Freq;
    uint32_t Pclk2Freq;
    uint32_t AdcPllClkFreq;
    uint32_t AdcHclkFreq;
} RCC_ClocksType;

static const uint8_t s_ApbAhbPresTable[16] = {0, 0, 0, 0, 1, 2, 3, 4, 1, 2, 3, 4, 6, 7, 8, 9};
static const uint8_t s_AdcHclkPresTable[16] = {1, 2, 4, 6, 8, 10, 12, 16, 32, 32, 32, 32, 32, 32, 32, 32};
static const uint16_t s_AdcPllClkPresTable[16] = {1, 2, 4, 6, 8, 10, 12, 16, 32, 64, 128, 256, 256, 256, 256, 256};

// ADDRESS: MCU 0x08007090
void RCC_GetClocksFreqValue(RCC_ClocksType *RCC_Clocks) {
    uint32_t tmp = 0, pllclk = 0, pllmull = 0, pllsource = 0, presc = 0;

    pllmull = RCC->CFG & 0x083C0000U;
    pllsource = RCC->CFG & 0x00010000U;

    if ((pllmull & 0x08000000U) == 0) {
        pllmull = (pllmull >> 18) + 2;
    } else {
        pllmull = ((pllmull >> 18) - 495);
    }

    if (pllsource == 0x00) {
        pllclk = (8000000U >> 1) * pllmull;
    } else {
        if ((RCC->CFG & 0x00020000U) != (uint32_t)RESET) {
            pllclk = (12000000U >> 1) * pllmull;
        } else {
            pllclk = 12000000U * pllmull;
        }
    }

    tmp = RCC->CFG & 0x0000000CU;
    switch (tmp) {
    case 0x00:
        RCC_Clocks->SysclkFreq = 8000000U;
        break;
    case 0x04:
        RCC_Clocks->SysclkFreq = 12000000U;
        break;
    case 0x08:
        RCC_Clocks->SysclkFreq = pllclk;
        break;
    default:
        RCC_Clocks->SysclkFreq = 8000000U;
        break;
    }

    tmp = RCC->CFG & 0x000000F0U;
    tmp = tmp >> 4;
    presc = s_ApbAhbPresTable[tmp];
    RCC_Clocks->HclkFreq = RCC_Clocks->SysclkFreq >> presc;

    tmp = RCC->CFG & 0x00000700U;
    tmp = tmp >> 8;
    presc = s_ApbAhbPresTable[tmp];
    RCC_Clocks->Pclk1Freq = RCC_Clocks->HclkFreq >> presc;

    tmp = RCC->CFG & 0x00003800U;
    tmp = tmp >> 11;
    presc = s_ApbAhbPresTable[tmp];
    RCC_Clocks->Pclk2Freq = RCC_Clocks->HclkFreq >> presc;

    tmp = RCC->CFG2 & 0x0000000FU;
    presc = s_AdcHclkPresTable[tmp];
    RCC_Clocks->AdcHclkFreq = RCC_Clocks->HclkFreq / presc;

    tmp = RCC->CFG2 & 0x000000F0U;
    tmp = tmp >> 4;
    presc = s_AdcPllClkPresTable[tmp];
    RCC_Clocks->AdcPllClkFreq = pllclk / presc;
}

// ADDRESS: MCU 0x08007170
// ADDRESS: EBOARD 0x08015fc0
void RCC_EnableAHBPeriphClk(uint32_t RCC_AHBPeriph, FunctionalState Cmd) {
    if (Cmd != DISABLE) {
        RCC->AHBPCLKEN |= RCC_AHBPeriph;
    } else {
        RCC->AHBPCLKEN &= ~RCC_AHBPeriph;
    }
}

// ADDRESS: MCU 0x08007188
// ADDRESS: EBOARD 0x08015fd8
void RCC_EnableAPB2PeriphClk(uint32_t RCC_APB2Periph, FunctionalState Cmd) {
    if (Cmd != DISABLE) {
        RCC->APB2PCLKEN |= RCC_APB2Periph;
    } else {
        RCC->APB2PCLKEN &= ~RCC_APB2Periph;
    }
}

// ADDRESS: MCU 0x080071a0
// ADDRESS: EBOARD 0x08015ff0
void RCC_EnableAPB1PeriphClk(uint32_t RCC_APB1Periph, FunctionalState Cmd) {
    if (Cmd != DISABLE) {
        RCC->APB1PCLKEN |= RCC_APB1Periph;
    } else {
        RCC->APB1PCLKEN &= ~RCC_APB1Periph;
    }
}
