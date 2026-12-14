#include "n32g45x_regs.h"

extern void RCC_ConfigAdcPllClk(uint32_t RCC_ADCPLLCLKPrescaler, FunctionalState Cmd);
extern void RCC_ConfigAdcHclk(uint32_t RCC_ADCHCLKPrescaler);

// ADDRESS: MCU 0x0800723c
// ADDRESS: EBOARD 0x0801608c
void ADC_Enable(ADC_Module *ADCx, FunctionalState Cmd) {
    if (Cmd != DISABLE) {
        ADCx->CTRL2 |= 0x00000001UL;
    } else {
        ADCx->CTRL2 &= ~0x00000001UL;
    }
}

// ADDRESS: MCU 0x08007250
// ADDRESS: EBOARD 0x080160a0
void ADC_StartCalibration(ADC_Module *ADCx) {
    ADCx->CTRL2 |= 0x00000004UL;
}

// ADDRESS: MCU 0x0800725c
// ADDRESS: EBOARD 0x080160ac
FlagStatus ADC_GetCalibrationStatus(ADC_Module *ADCx) {
    if ((ADCx->CTRL2 & 0x00000004UL) != 0) {
        return SET;
    }
    return RESET;
}

// ADDRESS: MCU 0x08007264
// ADDRESS: EBOARD 0x080160b4
void ADC_EnableSoftwareStartConv(ADC_Module *ADCx, FunctionalState Cmd) {
    if (Cmd != DISABLE) {
        ADCx->CTRL2 |= 0x00500000UL;
    } else {
        ADCx->CTRL2 &= ~0x00500000UL;
    }
}

// ADDRESS: MCU 0x08007278
// ADDRESS: EBOARD 0x080160c8
void ADC_ConfigRegularChannel(ADC_Module *ADCx, uint8_t ADC_Channel, uint8_t Rank, uint8_t ADC_SampleTime) {
    uint32_t tmpreg1 = 0, tmpreg2 = 0;

    if (ADC_Channel == 18) {
        tmpreg1 = ADCx->SAMPT3;
        tmpreg1 &= ~0x00000007U;
        tmpreg1 |= (uint32_t)ADC_SampleTime;
        ADCx->SAMPT3 = tmpreg1;
    } else if (ADC_Channel > 9) {
        tmpreg1 = ADCx->SAMPT1;
        tmpreg2 = 0x00000007U << (3 * (ADC_Channel - 10));
        tmpreg1 &= ~tmpreg2;
        tmpreg2 = (uint32_t)ADC_SampleTime << (3 * (ADC_Channel - 10));
        tmpreg1 |= tmpreg2;
        ADCx->SAMPT1 = tmpreg1;
    } else {
        tmpreg1 = ADCx->SAMPT2;
        tmpreg2 = 0x00000007U << (3 * ADC_Channel);
        tmpreg1 &= ~tmpreg2;
        tmpreg2 = (uint32_t)ADC_SampleTime << (3 * ADC_Channel);
        tmpreg1 |= tmpreg2;
        ADCx->SAMPT2 = tmpreg1;
    }

    if (Rank < 7) {
        tmpreg1 = ADCx->RSEQ3;
        tmpreg2 = 0x0000001FU << (5 * (Rank - 1));
        tmpreg1 &= ~tmpreg2;
        tmpreg2 = (uint32_t)ADC_Channel << (5 * (Rank - 1));
        tmpreg1 |= tmpreg2;
        ADCx->RSEQ3 = tmpreg1;
    } else if (Rank < 13) {
        tmpreg1 = ADCx->RSEQ2;
        tmpreg2 = 0x0000001FU << (5 * (Rank - 7));
        tmpreg1 &= ~tmpreg2;
        tmpreg2 = (uint32_t)ADC_Channel << (5 * (Rank - 7));
        tmpreg1 |= tmpreg2;
        ADCx->RSEQ2 = tmpreg1;
    } else {
        tmpreg1 = ADCx->RSEQ1;
        tmpreg2 = 0x0000001FU << (5 * (Rank - 13));
        tmpreg1 &= ~tmpreg2;
        tmpreg2 = (uint32_t)ADC_Channel << (5 * (Rank - 13));
        tmpreg1 |= tmpreg2;
        ADCx->RSEQ1 = tmpreg1;
    }
}

// ADDRESS: MCU 0x0800732c
// ADDRESS: EBOARD 0x0801617c
FlagStatus ADC_GetFlagStatusNew(ADC_Module *ADCx, uint8_t ADC_FLAG_NEW) {
    if ((ADCx->CTRL3 & ADC_FLAG_NEW) != 0) {
        return SET;
    }
    return RESET;
}

// ADDRESS: MCU 0x08007338
// ADDRESS: EBOARD 0x08016188
void ADC_ConfigClk(uint32_t ADC_ClkMode, uint32_t RCC_ADCHCLKPrescaler) {
    if (ADC_ClkMode == 0) {
        RCC_ConfigAdcPllClk(0x00000100UL, DISABLE);
        RCC_ConfigAdcHclk(RCC_ADCHCLKPrescaler);
    } else {
        RCC_ConfigAdcPllClk(RCC_ADCHCLKPrescaler, ENABLE);
        RCC_ConfigAdcHclk(0);
    }
}
