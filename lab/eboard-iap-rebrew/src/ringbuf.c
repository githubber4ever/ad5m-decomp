/**
 * @file ringbuf.c
 * @brief Byte ring buffer, software timer decrement, and IAP UART state reset.
 *
 * Kept in a separate translation unit from bsp_uart.c to match ARMCC 5.06u6's
 * cross-TU register allocation in USART1_IRQHandler() and SysTick_ISR().
 */
#include "bsp_iap.h"

/**
 * @brief Push a single byte into ring buffer @p rb.
 * @return 1 on success, 0 if the ring buffer is full.
 */
// ADDRESS: IAP 0x0800171e
uint8_t _fifo_write(RINGBUF *rb, uint8_t byte) {
    int next = (int)(rb->head + 1) % rb->size;
    if (rb->tail == (uint32_t)next) {
        return 0;
    }
    rb->buf[rb->head] = byte;
    rb->head = (uint32_t)next;
    return 1;
}

/**
 * @brief Decrement an active software timer and latch its expiry flag at 0.
 */
// ADDRESS: IAP 0x08002004
void bsp_SoftTimerDec(SOFT_TMR *tmr) {
    if (tmr->flag == 0) {
        if (tmr->count > 0) {
            if (--tmr->count == 0) {
                tmr->flag = 1;
            }
        }
    }
}

/**
 * @brief Initialize ring buffer descriptor @p rb over backing storage @p mem.
 */
// ADDRESS: IAP 0x08002064
void fifo_init(RINGBUF *rb, uint8_t *mem, uint16_t size) {
    rb->head = 0;
    rb->tail = 0;
    rb->buf  = mem;
    rb->size = size;
}

/**
 * @brief Initialize IAP UART state (mode parameter is unused in stock binary).
 */
// ADDRESS: IAP 0x080022f0
void uart_iap_init(uint8_t mode) {
    (void)mode;
    Usart1_ResetState();
}
