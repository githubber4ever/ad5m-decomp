#include "n32g45x_regs.h"

void USART_Enable(USART_Module *USARTx, FunctionalState Cmd) {
    if (Cmd != DISABLE) {
        USARTx->CTRL1 |= 0x2000U;
    } else {
        USARTx->CTRL1 &= (uint16_t)~0x2000U;
    }
}

void USART_EnableDMA(USART_Module *USARTx, uint16_t USART_DMAReq, FunctionalState Cmd) {
    if (Cmd != DISABLE) {
        USARTx->CTRL3 |= USART_DMAReq;
    } else {
        USARTx->CTRL3 &= (uint16_t)~USART_DMAReq;
    }
}

void USART_ClrFlag(USART_Module *USARTx, uint16_t USART_FLAG) {
    USARTx->STS = (uint16_t)~USART_FLAG;
}
