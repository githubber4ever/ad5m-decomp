/**
 * @file n32g45x_it.c
 * @brief Cortex-M4 exception handlers and peripheral interrupt service routines
 *        for the AD5M Pro Eboard 64-KiB IAP Bootloader.
 */
#include "bsp_iap.h"

/** @brief BusFault exception handler (halts in infinite loop). */
// ADDRESS: IAP 0x08000814
void BusFault_Handler(void) {
    while (1) {
    }
}

/** @brief DMA1 Channel 4 (USART1 TX) transfer-complete ISR. */
// ADDRESS: IAP 0x08000830
void DMA1_Channel4_IRQHandler(void) {
    DMA_ClrIntPendingBit(DMA1_INT_TXC4, DMA1);
    DMA_EnableChannel(DMA1_CH4, DISABLE);
    g_dma_tx_busy = 0;
}

/** @brief DMA1 Channel 5 (USART1 RX) transfer-complete ISR. */
// ADDRESS: IAP 0x08000858
void DMA1_Channel5_IRQHandler(void) {
    if (DMA_GetIntStatus(DMA1_INT_TXC5, DMA1) != RESET) {
        DMA_ClrIntPendingBit(DMA1_INT_TXC5, DMA1);
    }
}

/** @brief DebugMonitor exception handler (no-op). */
// ADDRESS: IAP 0x08000abc
void DebugMon_Handler(void) {
}

/** @brief HardFault exception handler (halts in infinite loop). */
// ADDRESS: IAP 0x08000d38
void HardFault_Handler(void) {
    while (1) {
    }
}

/** @brief MemManage exception handler (halts in infinite loop). */
// ADDRESS: IAP 0x08000d3c
void MemManage_Handler(void) {
    while (1) {
    }
}

/** @brief Non-Maskable Interrupt handler (no-op). */
// ADDRESS: IAP 0x08000d40
void NMI_Handler(void) {
}

/** @brief SVCall exception handler (no-op). */
// ADDRESS: IAP 0x08000f34
void SVC_Handler(void) {
}

/** @brief SysTick exception handler; delegates to SysTick_ISR(). */
// ADDRESS: IAP 0x08001010
void SysTick_Handler(void) {
    SysTick_ISR();
}

/** @brief TIM4 update interrupt handler (clears update pending flag). */
// ADDRESS: IAP 0x08001144
void TIM4_IRQHandler(void) {
    if (TIM_GetIntStatus(TIM4, TIM_INT_UPDATE) != RESET) {
        TIM_ClrIntPendingBit(TIM4, TIM_INT_UPDATE);
    }
}

/** @brief TIM5 update interrupt handler (IRQ 50; clears update pending flag). */
// ADDRESS: IAP 0x08001160
void TIM5_IRQHandler(void) {
    if (TIM_GetIntStatus(TIM5, TIM_INT_UPDATE) != RESET) {
        TIM_ClrIntPendingBit(TIM5, TIM_INT_UPDATE);
    }
}

/**
 * @brief USART1 global interrupt handler (IDLE-line frame framing + TXC).
 *
 * On IDLEF (end of a UART burst):
 *   1. Stops DMA1 CH5 and computes received byte count from remaining TXNUM.
 *   2. Copies the burst into g_frame_buf[] and mirrors each byte to g_rx_ring.
 *   3. Dispatches 1-byte commands ('A' boot, 'C' erase/flash, 0x04 EOT) and
 *      1,030-byte SOH firmware data frames to main() via g_iap_state/g_frame_ready.
 *   4. Clears g_dma_rx_buf[], reloads DMA1 CH5 counter, clears IDLEF by reading
 *      USART1->STS then USART1->DAT, and re-enables DMA1 CH5.
 */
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
            /* Single-byte 'A': jump to application (latched once via g_cmd_locked) */
            if (g_frame_buf[0] == IAP_CMD_BOOT_APP && rx_len == 1 && g_cmd_locked == 0) {
                g_cmd_locked = 1;
                g_cmd_boot_flag = 1;
                g_iap_state = IAP_STATE_BOOT;
            }
            /* Single-byte 'C': enter flash erase + receive mode */
            if (g_frame_buf[0] == IAP_CMD_START_FLASH && rx_len == 1 && g_cmd_locked == 0) {
                g_cmd_locked = 1;
                g_cmd_sync_flag = 1;
                g_iap_state = IAP_STATE_ERASE;
            }
            /* Single-byte EOT (0x04): finish firmware upload */
            if (g_frame_buf[0] == XMODEM_EOT && rx_len == 1) {
                g_cmd_eot_flag = 1;
                g_iap_state = IAP_STATE_EOT;
            }
            /* 1,030-byte SOH (0x01) data frame ready for CRC check + flash write */
            if (g_frame_buf[0] == XMODEM_SOH && rx_len == UART_FRAME_LEN) {
                g_frame_ready = 1;
            }
            memset(g_dma_rx_buf, 0, UART_DMA_BUF_SIZE);
        }
        DMA_SetCurrDataCounter(DMA1_CH5, UART_DMA_BUF_SIZE);
        /* Clear IDLEF by reading STS followed by DAT */
        (void)USART1->STS;
        (void)USART1->DAT;
        DMA_EnableChannel(DMA1_CH5, ENABLE);
    }

    /* Clear and disarm TX-complete interrupt after single-byte ACK/NAK */
    if (USART_GetIntStatus(USART1, USART_INT_TXC) == SET) {
        USART_ClrFlag(USART1, USART_FLAG_TXC);
        USART_ConfigInt(USART1, USART_INT_TXC, DISABLE);
    }
}

/** @brief UsageFault exception handler (halts in infinite loop). */
// ADDRESS: IAP 0x08001494
void UsageFault_Handler(void) {
    while (1) {
    }
}
