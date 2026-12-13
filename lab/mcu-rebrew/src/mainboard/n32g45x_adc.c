#include "n32g45x_regs.h"

extern void RCC_ConfigAdcPllClk(uint32_t RCC_ADCPLLCLKPrescaler, FunctionalState Cmd);
extern void RCC_ConfigAdcHclk(uint32_t RCC_ADCHCLKPrescaler);

void ADC_Enable(ADC_Module *ADCx, FunctionalState Cmd) {
    if (Cmd != DISABLE) {
        ADCx->CTRL2 |= 0x00000001UL;
    } else {
        ADCx->CTRL2 &= ~0x00000001UL;
    }
}

void ADC_StartCalibration(ADC_Module *ADCx) {
    ADCx->CTRL2 |= 0x00000004UL;
}

FlagStatus ADC_GetCalibrationStatus(ADC_Module *ADCx) {
    if ((ADCx->CTRL2 & 0x00000004UL) != 0) {
        return SET;
    }
    return RESET;
}

void ADC_EnableSoftwareStartConv(ADC_Module *ADCx, FunctionalState Cmd) {
    if (Cmd != DISABLE) {
        ADCx->CTRL2 |= 0x00500000UL;
    } else {
        ADCx->CTRL2 &= ~0x00500000UL;
    }
}

FlagStatus ADC_GetFlagStatusNew(ADC_Module *ADCx, uint8_t ADC_FLAG_NEW) {
    if ((ADCx->CTRL3 & ADC_FLAG_NEW) != 0) {
        return SET;
    }
    return RESET;
}

void ADC_ConfigClk(uint32_t ADC_ClkMode, uint32_t RCC_ADCHCLKPrescaler) {
    if (ADC_ClkMode == 0) {
        RCC_ConfigAdcPllClk(0x00000100UL, DISABLE);
        RCC_ConfigAdcHclk(RCC_ADCHCLKPrescaler);
    } else {
        RCC_ConfigAdcPllClk(RCC_ADCHCLKPrescaler, ENABLE);
        RCC_ConfigAdcHclk(0);
    }
}
