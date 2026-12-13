#include "n32g45x_regs.h"

typedef struct {
    uint32_t BaudRate;
    uint16_t WordLength;
    uint16_t StopBits;
    uint16_t Parity;
    uint16_t Mode;
    uint16_t HardwareFlowControl;
} USART_InitType;

typedef struct {
    uint32_t SysclkFreq;
    uint32_t HclkFreq;
    uint32_t Pclk1Freq;
    uint32_t Pclk2Freq;
    uint32_t AdcPllClkFreq;
    uint32_t AdcHclkFreq;
} RCC_ClocksType;

extern void RCC_GetClocksFreqValue(RCC_ClocksType *RCC_Clocks);

// ADDRESS: MCU 0x08006f0c
__attribute__((optimize("no-tree-reassoc")))
void USART_Init(USART_Module *USARTx, USART_InitType *USART_InitStruct) {
    uint32_t tmpregister = 0x00, apbclock = 0x00;
    uint32_t integerdivider = 0x00;
    uint32_t fractionaldivider = 0x00;
    uint32_t usartxbase = 0;
    RCC_ClocksType RCC_ClocksStatus;
    uint16_t hfc = USART_InitStruct->HardwareFlowControl;

    usartxbase = (uint32_t)(uintptr_t)USARTx;

    tmpregister = USARTx->CTRL2;
    tmpregister &= (uint32_t)~0x3000U;
    tmpregister |= (uint32_t)USART_InitStruct->StopBits;
    USARTx->CTRL2 = (uint16_t)tmpregister;

    tmpregister = USARTx->CTRL1;
    tmpregister &= (uint32_t)0xE9F3U;
    tmpregister |= (uint32_t)USART_InitStruct->WordLength;
    tmpregister |= (uint32_t)USART_InitStruct->Parity;
    tmpregister |= (uint32_t)USART_InitStruct->Mode;
    USARTx->CTRL1 = (uint16_t)tmpregister;

    tmpregister = USARTx->CTRL3;
    tmpregister &= (uint32_t)~0x0300U;
    tmpregister |= hfc;
    USARTx->CTRL3 = (uint16_t)tmpregister;

    RCC_GetClocksFreqValue(&RCC_ClocksStatus);
    if ((usartxbase == 0x40013800UL) || (usartxbase == 0x40015000UL) || (usartxbase == 0x40015400UL)) {
        apbclock = RCC_ClocksStatus.Pclk2Freq;
    } else {
        apbclock = RCC_ClocksStatus.Pclk1Freq;
    }

    integerdivider = ((25 * apbclock) / (4 * (USART_InitStruct->BaudRate)));
    tmpregister = (integerdivider / 100) << 4;
    fractionaldivider = integerdivider - (100 * (tmpregister >> 4));
    tmpregister |= ((((fractionaldivider * 16) + 50) / 100)) & ((uint8_t)0x0F);

    USARTx->BRCF = (uint16_t)tmpregister;
}

// ADDRESS: MCU 0x08006fb0
void USART_Enable(USART_Module *USARTx, FunctionalState Cmd) {
    if (Cmd != DISABLE) {
        USARTx->CTRL1 |= 0x2000U;
    } else {
        USARTx->CTRL1 &= (uint16_t)~0x2000U;
    }
}

// ADDRESS: MCU 0x08006fcc
void USART_ConfigInt(USART_Module *USARTx, uint16_t USART_INT, FunctionalState Cmd) {
    uint32_t usartreg = 0x00, itpos = 0x00, itmask = 0x00;
    uint32_t usartxbase = 0x00;

    usartxbase = (uint32_t)(uintptr_t)USARTx;
    usartreg = (((uint8_t)USART_INT) >> 0x05);
    itpos = USART_INT & 0x001FU;
    itmask = (((uint32_t)0x01) << itpos);

    if (usartreg == 0x01) {
        usartxbase += 0x0C;
    } else if (usartreg == 0x02) {
        usartxbase += 0x10;
    } else {
        usartxbase += 0x14;
    }

    if (Cmd != DISABLE) {
        *(volatile uint32_t *)(uintptr_t)usartxbase |= itmask;
    } else {
        *(volatile uint32_t *)(uintptr_t)usartxbase &= ~itmask;
    }
}

// ADDRESS: MCU 0x08007000
void USART_EnableDMA(USART_Module *USARTx, uint16_t USART_DMAReq, FunctionalState Cmd) {
    if (Cmd != DISABLE) {
        USARTx->CTRL3 |= USART_DMAReq;
    } else {
        USARTx->CTRL3 &= (uint16_t)~USART_DMAReq;
    }
}

// ADDRESS: MCU 0x08007014
void USART_ClrFlag(USART_Module *USARTx, uint16_t USART_FLAG) {
    USARTx->STS = (uint16_t)~USART_FLAG;
}

// ADDRESS: MCU 0x0800701c
INTStatus USART_GetIntStatus(USART_Module *USARTx, uint16_t USART_INT) {
    uint32_t bitpos = 0x00, itmask = 0x00, usartreg = 0x00;
    INTStatus bitstatus = RESET;

    usartreg = (((uint8_t)USART_INT) >> 0x05);
    itmask = USART_INT & 0x001FU;
    itmask = (uint32_t)0x01 << itmask;

    if (usartreg == 0x01) {
        itmask &= USARTx->CTRL1;
    } else if (usartreg == 0x02) {
        itmask &= USARTx->CTRL2;
    } else {
        itmask &= USARTx->CTRL3;
    }

    bitpos = USART_INT >> 0x08;
    bitpos = (uint32_t)0x01 << bitpos;
    bitpos &= USARTx->STS;
    if ((itmask != (uint16_t)RESET) && (bitpos != (uint16_t)RESET)) {
        bitstatus = SET;
    } else {
        bitstatus = RESET;
    }
    return bitstatus;
}
