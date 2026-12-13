#include <stdint.h>
#include "n32g45x_regs.h"
#include "klipper_mcu.h"

typedef struct DMA_ChannelType DMA_ChannelType;
typedef struct DMA_Module DMA_Module;

#define DMA1     ((DMA_Module *)0x40020000UL)
#define DMA1_CH1 ((DMA_ChannelType *)0x40020008UL)
#define DMA2     ((DMA_Module *)0x40020400UL)
#define DMA2_CH5 ((DMA_ChannelType *)0x40020458UL)

extern void DMA_EnableChannel(DMA_ChannelType *ch, FunctionalState cmd);
extern void DMA_SetCurrDataCounter(DMA_ChannelType *ch, uint16_t cnt);
extern INTStatus DMA_GetIntStatus(uint32_t int_flag, DMA_Module *dma);
extern void DMA_ClrIntPendingBit(uint32_t int_flag, DMA_Module *dma);

extern uint8_t receive_buf[192];
extern uint8_t receive_pos;
extern void sched_wake_tasks(void);

// ADDRESS: MCU 0x08005370
void DMA1_Channel1_IRQHandler(void) {
    DMA_ClrIntPendingBit(0x00000002UL, DMA1);
    DMA_EnableChannel(DMA1_CH1, DISABLE);
}

// ADDRESS: MCU 0x08005390
void DMA1_Channel8_IRQHandler(void) {
    if (DMA_GetIntStatus(0x20000000UL, DMA1) != RESET) {
        DMA_ClrIntPendingBit(0x20000000UL, DMA1);
    }
}

// ADDRESS: MCU 0x080053b4
void uart5_dma_send_10(void) {
    DMA_EnableChannel(DMA1_CH1, DISABLE);
    DMA_SetCurrDataCounter(DMA1_CH1, 10);
    DMA_EnableChannel(DMA1_CH1, ENABLE);
}

// ADDRESS: MCU 0x08005614
void DMA2_Channel5_IRQHandler(void) {
    DMA_ClrIntPendingBit(0x00020000UL, DMA2);
    DMA_EnableChannel(DMA2_CH5, DISABLE);
}

// ADDRESS: MCU 0x08005634
void DMA2_Channel3_IRQHandler(void) {
    if (DMA_GetIntStatus(0x00000200UL, DMA2) != RESET) {
        DMA_ClrIntPendingBit(0x00000200UL, DMA2);
    }
}

// ADDRESS: MCU 0x08005658
void uart4_dma_send_10(void) {
    DMA_EnableChannel(DMA2_CH5, DISABLE);
    DMA_SetCurrDataCounter(DMA2_CH5, 10);
    DMA_EnableChannel(DMA2_CH5, ENABLE);
}

// ADDRESS: MCU 0x0800567c
void ff_uart_noop(void) {
}

// ADDRESS: MCU 0x08006890
void serial_rx_byte(uint_fast8_t data) {
    if (data == 0x7e) {
        sched_wake_tasks();
    }
    if (receive_pos >= sizeof(receive_buf)) {
        return;
    }
    receive_buf[receive_pos++] = (uint8_t)data;
}
