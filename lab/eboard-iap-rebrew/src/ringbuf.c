#include "bsp_iap.h"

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

// ADDRESS: IAP 0x08002064
void fifo_init(RINGBUF *rb, uint8_t *mem, uint16_t size) {
    rb->head = 0;
    rb->tail = 0;
    rb->buf  = mem;
    rb->size = size;
}

// ADDRESS: IAP 0x080022f0
void uart_iap_init(uint8_t mode) {
    (void)mode;
    Usart1_ResetState();
}
