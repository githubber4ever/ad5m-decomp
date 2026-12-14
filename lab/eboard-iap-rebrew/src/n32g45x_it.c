#include "bsp_iap.h"

// ADDRESS: IAP 0x08000814
void BusFault_Handler(void) {
    while (1) {
    }
}

// ADDRESS: IAP 0x08000830
void DMA1_Channel4_IRQHandler(void) {
    DMA_ClrIntPendingBit(DMA1_INT_TXC4, DMA1);
    DMA_EnableChannel(DMA1_CH4, DISABLE);
    g_dma_tx_busy = 0;
}

// ADDRESS: IAP 0x08000858
void DMA1_Channel5_IRQHandler(void) {
    if (DMA_GetIntStatus(DMA1_INT_TXC5, DMA1) != RESET) {
        DMA_ClrIntPendingBit(DMA1_INT_TXC5, DMA1);
    }
}

// ADDRESS: IAP 0x08000abc
void DebugMon_Handler(void) {
}

// ADDRESS: IAP 0x08000d38
void HardFault_Handler(void) {
    while (1) {
    }
}

// ADDRESS: IAP 0x08000d3c
void MemManage_Handler(void) {
    while (1) {
    }
}

// ADDRESS: IAP 0x08000d40
void NMI_Handler(void) {
}

// ADDRESS: IAP 0x08000f34
void SVC_Handler(void) {
}

// ADDRESS: IAP 0x08001010
void SysTick_Handler(void) {
    SysTick_ISR();
}

// ADDRESS: IAP 0x08001144
void TIM4_IRQHandler(void) {
    if (TIM_GetIntStatus(TIM4, TIM_INT_UPDATE) != RESET) {
        TIM_ClrIntPendingBit(TIM4, TIM_INT_UPDATE);
    }
}

// ADDRESS: IAP 0x08001160
void TIM5_IRQHandler(void) {
    if (TIM_GetIntStatus(TIM5, TIM_INT_UPDATE) != RESET) {
        TIM_ClrIntPendingBit(TIM5, TIM_INT_UPDATE);
    }
}

// ADDRESS: IAP 0x080011a8
void USART1_IRQHandler(void) {
    uint16_t rx_len = 0;
    uint16_t i = 0;
    uint8_t ch = 0;

    if (USART_GetIntStatus(USART1, USART_INT_IDLEF) != RESET) {
        DMA_EnableChannel(DMA1_CH5, DISABLE);
        rx_len = UART_DMA_BUF_SIZE - DMA_GetCurrDataCounter(DMA1_CH5);
        g_dma_rx_len = rx_len;
        if (rx_len > 0) {
            for (i = 0; i < UART_FRAME_BUF_SIZE; i++) {
                g_frame_buf[i] = 0;
            }
            for (i = 0; i < rx_len; i++) {
                ch = g_dma_rx_buf[i];
                g_frame_buf[i] = g_dma_rx_buf[i];
                _fifo_write(&g_rx_ring, ch);
            }
            if (g_frame_buf[0] == IAP_CMD_BOOT_APP && rx_len == 1 && g_cmd_locked == 0) {
                g_cmd_locked = 1;
                g_cmd_boot_flag = 1;
                g_iap_state = IAP_STATE_BOOT;
            }
            if (g_frame_buf[0] == IAP_CMD_START_FLASH && rx_len == 1 && g_cmd_locked == 0) {
                g_cmd_locked = 1;
                g_cmd_sync_flag = 1;
                g_iap_state = IAP_STATE_ERASE;
            }
            if (g_frame_buf[0] == XMODEM_EOT && rx_len == 1) {
                g_cmd_eot_flag = 1;
                g_iap_state = IAP_STATE_EOT;
            }
            if (g_frame_buf[0] == XMODEM_SOH && rx_len == UART_FRAME_LEN) {
                g_frame_ready = 1;
            }
            memset(g_dma_rx_buf, 0, UART_DMA_BUF_SIZE);
        }
        DMA_SetCurrDataCounter(DMA1_CH5, UART_DMA_BUF_SIZE);
        (void)USART1->STS;
        (void)USART1->DAT;
        DMA_EnableChannel(DMA1_CH5, ENABLE);
    }

    if (USART_GetIntStatus(USART1, USART_INT_TXC) == SET) {
        USART_ClrFlag(USART1, USART_FLAG_TXC);
        USART_ConfigInt(USART1, USART_INT_TXC, DISABLE);
    }
}

// ADDRESS: IAP 0x08001494
void UsageFault_Handler(void) {
    while (1) {
    }
}
