/**
 * @file bsp_uart.c
 * @brief Board support initialization, USART1 + DMA1 CH4/CH5 drivers,
 *        software timer tick, and formatted serial output helpers.
 */
#include "bsp_iap.h"

/* Declared uint32_t here (matching stock 32-bit str/ldr at 0x200002c1) while
 * defined as 1-byte uint8_t in globals.c. */
extern volatile uint32_t g_printf_len;

/**
 * @brief Top-level board support initialization (ring buffers, tick, USART1).
 */
// ADDRESS: IAP 0x080007fc
void BSP_Init(void) {
    uart_ringbuf_init();
    g_systick_100us = 0;
    Com_Init();
}

/**
 * @brief Initialize USART1 peripheral and its DMA1 TX/RX channels.
 */
// ADDRESS: IAP 0x08000818
void Com_Init(void) {
    Usart1_Init();
    Usart1_DMA_Init();
    g_uart_inited = 0;
}

/**
 * @brief SysTick service routine: advances 100 us counter, decrements the 4
 *        software timers, and updates monotonic runtime / divider counters.
 */
// ADDRESS: IAP 0x08001018
void SysTick_ISR(void) {
    uint8_t i;

    g_systick_100us += 100;
    for (i = 0; i < 4; i++) {
        bsp_SoftTimerDec(&s_tTmr[i]);
    }
    g_iRunTime++;
    if (g_iRunTime == 0x7FFFFFFF) {
        g_iRunTime = 0;
    }
    if (++g_tick_10 >= 10) {
        g_tick_10 = 0;
        if (++g_tick_50 >= 50) {
            g_tick_50 = 0;
        }
    }
}

/**
 * @brief Configure DMA1 Channel 4 (USART1 TX, normal mode, TXC IRQ) and
 *        DMA1 Channel 5 (USART1 RX, circular 1,035-byte buffer).
 */
// ADDRESS: IAP 0x08001498
void Usart1_DMA_Init(void) {
    DMA_InitType DMA_InitStructure;

    RCC_EnableAHBPeriphClk(RCC_AHB_PERIPH_DMA1, ENABLE);

    /* DMA1 CH4: memory -> USART1->DAT (enabled on demand by dma_uart_send) */
    DMA_DeInit(DMA1_CH4);
    DMA_InitStructure.PeriphAddr     = (uint32_t)&USART1->DAT;
    DMA_InitStructure.MemAddr        = (uint32_t)g_dma_tx_buf;
    DMA_InitStructure.Direction      = DMA_DIR_PERIPH_DST;
    DMA_InitStructure.BufSize        = UART_DMA_BUF_SIZE;
    DMA_InitStructure.PeriphInc      = DMA_PERIPH_INC_DISABLE;
    DMA_InitStructure.DMA_MemoryInc  = DMA_MEM_INC_ENABLE;
    DMA_InitStructure.PeriphDataSize = DMA_PERIPH_DATA_SIZE_BYTE;
    DMA_InitStructure.MemDataSize    = DMA_MemoryDataSize_Byte;
    DMA_InitStructure.CircularMode   = DMA_MODE_NORMAL;
    DMA_InitStructure.Priority       = DMA_PRIORITY_VERY_HIGH;
    DMA_InitStructure.Mem2Mem        = DMA_M2M_DISABLE;
    DMA_Init(DMA1_CH4, &DMA_InitStructure);
    DMA_ConfigInt(DMA1_CH4, DMA_INT_TXC, ENABLE);
    USART_EnableDMA(USART1, USART_DMAREQ_TX, ENABLE);
    DMA_EnableChannel(DMA1_CH4, DISABLE);

    /* DMA1 CH5: USART1->DAT -> g_dma_rx_buf (continuous circular RX) */
    DMA_DeInit(DMA1_CH5);
    DMA_InitStructure.PeriphAddr     = (uint32_t)&USART1->DAT;
    DMA_InitStructure.MemAddr        = (uint32_t)g_dma_rx_buf;
    DMA_InitStructure.Direction      = DMA_DIR_PERIPH_SRC;
    DMA_InitStructure.BufSize        = UART_DMA_BUF_SIZE;
    DMA_InitStructure.PeriphInc      = DMA_PERIPH_INC_DISABLE;
    DMA_InitStructure.DMA_MemoryInc  = DMA_MEM_INC_ENABLE;
    DMA_InitStructure.PeriphDataSize = DMA_PERIPH_DATA_SIZE_BYTE;
    DMA_InitStructure.MemDataSize    = DMA_MemoryDataSize_Byte;
    DMA_InitStructure.CircularMode   = DMA_MODE_CIRCULAR;
    DMA_InitStructure.Priority       = DMA_PRIORITY_HIGH;
    DMA_InitStructure.Mem2Mem        = DMA_M2M_DISABLE;
    DMA_Init(DMA1_CH5, &DMA_InitStructure);
    USART_EnableDMA(USART1, USART_DMAREQ_RX, ENABLE);
    DMA_EnableChannel(DMA1_CH5, ENABLE);
}

/**
 * @brief Configure GPIOA PA9 (TX) / PA10 (RX), USART1 at 115200 8N1 with
 *        RXDNE + IDLEF interrupts, and NVIC priorities for USART1 / DMA1.
 */
// ADDRESS: IAP 0x08001564
void Usart1_Init(void) {
    GPIO_InitType GPIO_InitStructure;
    USART_InitType USART_InitStructure;
    NVIC_InitType NVIC_InitStructure;

    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_USART1, ENABLE);
    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOA, ENABLE);
    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOA, ENABLE);

    /* PA10: USART1 RX (floating input) */
    GPIO_InitStructure.Pin       = GPIO_PIN_10;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_InitPeripheral(GPIOA, &GPIO_InitStructure);

    /* PA9: USART1 TX (50 MHz alternate-function push-pull) */
    GPIO_InitStructure.Pin        = GPIO_PIN_9;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_PP;
    GPIO_InitPeripheral(GPIOA, &GPIO_InitStructure);

    /* USART1: 115200 8N1, RX + TX enabled, IDLE-line framing interrupt */
    USART_InitStructure.BaudRate            = 115200;
    USART_InitStructure.WordLength          = USART_WL_8B;
    USART_InitStructure.StopBits            = USART_STPB_1;
    USART_InitStructure.Parity              = USART_PE_NO;
    USART_InitStructure.HardwareFlowControl = USART_HFCTRL_NONE;
    USART_InitStructure.Mode                = USART_MODE_RX | USART_MODE_TX;
    USART_Init(USART1, &USART_InitStructure);

    USART_ConfigInt(USART1, USART_INT_TXC, DISABLE);
    USART_ConfigInt(USART1, USART_INT_RXDNE, ENABLE);
    USART_ConfigInt(USART1, USART_INT_TXDE, DISABLE);
    USART_ConfigInt(USART1, USART_INT_IDLEF, ENABLE);

    USART_Enable(USART1, ENABLE);
    USART_ClrFlag(USART1, USART_FLAG_TXC);

    /* NVIC setup for USART1 and DMA1 CH4/CH5 */
    NVIC_InitStructure.NVIC_IRQChannel                   = USART1_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 3;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    NVIC_InitStructure.NVIC_IRQChannel                   = DMA1_Channel4_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    NVIC_InitStructure.NVIC_IRQChannel                   = DMA1_Channel5_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}

/**
 * @brief Clear legacy UART state counters and protocol state flag.
 */
// ADDRESS: IAP 0x0800167c
void Usart1_ResetState(void) {
    g_uart_cnt1 = 0;
    g_uart_cnt2 = 0;
    g_uart_state_flag = 0;
}

/**
 * @brief Copy @p len bytes from @p buf into g_dma_tx_buf and start a
 *        one-shot DMA1 CH4 transfer to USART1.
 */
// ADDRESS: IAP 0x0800201c
void dma_uart_send(uint8_t *buf, uint8_t len) {
    g_dma_tx_busy = 1;
    memset(g_dma_tx_buf, 0, UART_DMA_BUF_SIZE);
    memcpy(g_dma_tx_buf, buf, len);
    DMA_EnableChannel(DMA1_CH4, DISABLE);
    DMA_SetCurrDataCounter(DMA1_CH4, len);
    DMA_EnableChannel(DMA1_CH4, ENABLE);
}

/**
 * @brief Transmit a single control byte (ACK/NAK) over USART1 and enable TXC IRQ.
 */
// ADDRESS: IAP 0x080022d0
void send_uart_byte(uint8_t ch) {
    USART_SendData(USART1, ch);
    USART_ConfigInt(USART1, USART_INT_TXC, ENABLE);
}

/**
 * @brief Initialize the 512-byte software TX and RX ring buffers.
 */
// ADDRESS: IAP 0x080022fc
void uart_ringbuf_init(void) {
    fifo_init(&g_tx_ring, g_tx_ring_mem, UART_RINGBUF_SIZE);
    fifo_init(&g_rx_ring, g_rx_ring_mem, UART_RINGBUF_SIZE);
}

/**
 * @brief Format @p str via sprintf into g_printf_buf and transmit over DMA1 CH4
 *        if no DMA transfer is currently in progress.
 */
// ADDRESS: IAP 0x08002328
void usart1_printf_str(const char *str) {
    if (g_dma_tx_busy != 0) {
        return;
    }
    memset(g_printf_buf, 0, 128);
    sprintf(g_printf_buf, "%s", str);
    g_printf_len = strlen(g_printf_buf);
    dma_uart_send((uint8_t *)g_printf_buf, (uint8_t)g_printf_len);
    g_printf_len = 0;
    USART_ConfigInt(USART1, USART_INT_TXC, ENABLE);
}
