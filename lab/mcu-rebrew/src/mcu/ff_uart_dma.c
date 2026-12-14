#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "n32g45x_regs.h"
#include "klipper_mcu.h"

typedef struct DMA_ChannelType DMA_ChannelType;
typedef struct DMA_Module DMA_Module;

typedef struct {
    uint32_t PeriphAddr;
    uint32_t MemAddr;
    uint32_t Direction;
    uint32_t BufSize;
    uint32_t PeriphInc;
    uint32_t DMA_MemoryInc;
    uint32_t PeriphDataSize;
    uint32_t MemDataSize;
    uint32_t CircularMode;
    uint32_t Priority;
    uint32_t Mem2Mem;
} DMA_InitType;

typedef struct {
    uint32_t BaudRate;
    uint16_t WordLength;
    uint16_t StopBits;
    uint16_t Parity;
    uint16_t Mode;
    uint16_t HardwareFlowControl;
} USART_InitType;

#define GPIOC    ((GPIO_Module *)0x40011000UL)
#define GPIOD    ((GPIO_Module *)0x40011400UL)
#define UART4    ((USART_Module *)0x40004C00UL)
#define UART5    ((USART_Module *)0x40005000UL)
#define DMA1     ((DMA_Module *)0x40020000UL)
#define DMA1_CH1 ((DMA_ChannelType *)0x40020008UL)
#define DMA1_CH8 ((DMA_ChannelType *)0x40020094UL)
#define DMA2     ((DMA_Module *)0x40020400UL)
#define DMA2_CH3 ((DMA_ChannelType *)0x40020430UL)
#define DMA2_CH5 ((DMA_ChannelType *)0x40020458UL)

extern void RCC_EnableAHBPeriphClk(uint32_t periph, FunctionalState cmd);
extern void RCC_EnableAPB1PeriphClk(uint32_t periph, FunctionalState cmd);
extern void RCC_EnableAPB2PeriphClk(uint32_t periph, FunctionalState cmd);
extern void GPIO_InitPeripheral(GPIO_Module *gpio, GPIO_InitType *init);
extern void USART_Init(USART_Module *usart, USART_InitType *init);
extern void USART_Enable(USART_Module *usart, FunctionalState cmd);
extern void USART_ConfigInt(USART_Module *usart, uint16_t it, FunctionalState cmd);
extern void USART_EnableDMA(USART_Module *usart, uint16_t req, FunctionalState cmd);
extern void USART_ClrFlag(USART_Module *usart, uint16_t flag);
extern INTStatus USART_GetIntStatus(USART_Module *usart, uint16_t it);
extern void NVIC_Init(NVIC_InitType *init);
extern void DMA_DeInit(DMA_ChannelType *ch);
extern void DMA_Init(DMA_ChannelType *ch, DMA_InitType *init);
extern void DMA_EnableChannel(DMA_ChannelType *ch, FunctionalState cmd);
extern void DMA_ConfigInt(DMA_ChannelType *ch, uint32_t it, FunctionalState cmd);
extern void DMA_SetCurrDataCounter(DMA_ChannelType *ch, uint16_t cnt);
extern uint16_t DMA_GetCurrDataCounter(DMA_ChannelType *ch);
extern INTStatus DMA_GetIntStatus(uint32_t int_flag, DMA_Module *dma);
extern void DMA_ClrIntPendingBit(uint32_t int_flag, DMA_Module *dma);

extern uint8_t uart5_tx_buf[12];
extern uint8_t uart5_rx_buf[50];
extern uint8_t uart4_tx_buf[12];
extern uint8_t uart4_rx_buf[10] __attribute__((aligned(4)));
extern uint16_t ff_tvoc_value;
extern uint8_t ff_loadcell_h1_ack;
extern uint32_t ff_loadcell_val1;
extern uint8_t ff_uart5_pending_h7;
extern uint32_t ff_loadcell_vals[4];

extern uint8_t receive_buf[192];
extern uint8_t receive_pos;
extern uint8_t transmit_buf[96];
extern uint8_t transmit_pos;
extern uint8_t transmit_max;
extern void sched_wake_tasks(void);
extern void serial_enable_tx_irq(void);
extern int_fast8_t command_find_block(uint8_t *buf, uint_fast8_t buf_len, uint_fast8_t *pop_count);
extern void command_dispatch(uint8_t *buf, uint_fast8_t msglen);
extern void command_send_ack(void);
extern uint8_t command_encode_and_frame(uint8_t *buf, const struct command_encoder *ce, va_list args);

struct command_encoder {
    uint8_t msg_id;
    uint8_t max_size;
};

// ADDRESS: MCU 0x08005070
__attribute__((noipa))
void uart5_dma_init(void) {
    DMA_InitType dma;
    RCC_EnableAHBPeriphClk(1U, ENABLE);

    DMA_DeInit(DMA1_CH1);
    dma.PeriphAddr = (uint32_t)&UART5->DAT;
    dma.MemAddr = (uint32_t)uart5_tx_buf;
    dma.Direction = 0x10U;
    dma.BufSize = 10U;
    dma.PeriphInc = 0U;
    dma.DMA_MemoryInc = 0x80U;
    dma.PeriphDataSize = 0U;
    dma.MemDataSize = 0U;
    dma.CircularMode = 0U;
    dma.Priority = 0x2000U;
    dma.Mem2Mem = 0U;
    DMA_Init(DMA1_CH1, &dma);
    DMA_ConfigInt(DMA1_CH1, 2U, ENABLE);
    USART_EnableDMA(UART5, 0x80U, ENABLE);
    DMA_EnableChannel(DMA1_CH1, DISABLE);

    DMA_DeInit(DMA1_CH8);
    dma.PeriphAddr = (uint32_t)&UART5->DAT;
    dma.MemAddr = (uint32_t)uart5_rx_buf;
    dma.Direction = 0U;
    dma.BufSize = 50U;
    dma.PeriphInc = 0U;
    dma.DMA_MemoryInc = 0x80U;
    dma.PeriphDataSize = 0U;
    dma.MemDataSize = 0U;
    dma.CircularMode = 0x20U;
    dma.Priority = 0x2000U;
    dma.Mem2Mem = 0U;
    DMA_Init(DMA1_CH8, &dma);
    USART_EnableDMA(UART5, 0x40U, ENABLE);
    DMA_EnableChannel(DMA1_CH8, ENABLE);
}

// ADDRESS: MCU 0x0800513c
void uart5_init(void) {
    GPIO_InitType gpio;
    NVIC_InitType nvic;
    USART_InitType usart;

    RCC_EnableAPB1PeriphClk(0x100000UL, ENABLE);
    RCC_EnableAPB2PeriphClk(0x31UL, ENABLE);

    gpio.Pin = 4U;
    gpio.GPIO_Mode = 4U;
    GPIO_InitPeripheral(GPIOD, &gpio);

    gpio.Pin = 0x1000U;
    gpio.GPIO_Speed = 3U;
    gpio.GPIO_Mode = 0x18U;
    GPIO_InitPeripheral(GPIOC, &gpio);

    usart.BaudRate = 9600U;
    usart.WordLength = 0U;
    usart.StopBits = 0U;
    usart.Parity = 0U;
    usart.Mode = 0x0CU;
    usart.HardwareFlowControl = 0U;
    USART_Init(UART5, &usart);

    USART_ConfigInt(UART5, 0x0626U, DISABLE);
    USART_ConfigInt(UART5, 0x0525U, DISABLE);
    USART_ConfigInt(UART5, 0x0727U, DISABLE);
    USART_ConfigInt(UART5, 0x0424U, ENABLE);
    USART_Enable(UART5, ENABLE);
    USART_ClrFlag(UART5, 0x40U);

    nvic.NVIC_IRQChannel = 53;
    nvic.NVIC_IRQChannelPreemptionPriority = 2;
    nvic.NVIC_IRQChannelSubPriority = 3;
    nvic.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&nvic);

    nvic.NVIC_IRQChannel = 11;
    nvic.NVIC_IRQChannelPreemptionPriority = 2;
    nvic.NVIC_IRQChannelSubPriority = 0;
    nvic.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&nvic);

    uart5_dma_init();
}

// ADDRESS: MCU 0x08005224
void UART5_IRQHandler(void) {
    if (USART_GetIntStatus(UART5, 0x0424U) != RESET) {
        DMA_EnableChannel(DMA1_CH8, DISABLE);
        uint8_t len = (uint8_t)(50U - (uint8_t)DMA_GetCurrDataCounter(DMA1_CH8));
        if (len != 0) {
            uint32_t val = 0;
            uint8_t idx = 0;
            uint8_t in_num = 0;
            for (uint8_t i = 0; i < len; i++) {
                if (uart5_rx_buf[8] == 'H' && uart5_rx_buf[9] == '7') {
                    if (i > 10) {
                        uint8_t c = uart5_rx_buf[i];
                        if ((uint8_t)(c - '0') <= 9U) {
                            if (in_num) {
                                val = val * 10U + (uint32_t)(c - '0');
                            } else {
                                val = (uint32_t)(c - '0');
                                in_num = 1;
                            }
                        } else if (in_num) {
                            ff_loadcell_vals[idx] = val;
                            idx++;
                            if (idx >= 3)
                                idx = 3;
                            in_num = 0;
                        }
                    }
                    ff_loadcell_val1 = ff_loadcell_vals[1];
                }
                if (uart5_rx_buf[8] == 'H' && uart5_rx_buf[9] == '1') {
                    ff_loadcell_h1_ack = 1;
                }
            }
            memset(uart5_rx_buf, 0, 50);
            ff_uart5_pending_h7 = 1;
        }
        DMA_SetCurrDataCounter(DMA1_CH8, 50);
        (void)UART5->STS;
        (void)UART5->DAT;
        DMA_EnableChannel(DMA1_CH8, ENABLE);
    }
}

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

// ADDRESS: MCU 0x080053d8
__attribute__((noipa))
void uart4_dma_init(void) {
    DMA_InitType dma;
    RCC_EnableAHBPeriphClk(2U, ENABLE);

    DMA_DeInit(DMA2_CH5);
    dma.PeriphAddr = (uint32_t)&UART4->DAT;
    dma.MemAddr = (uint32_t)uart4_tx_buf;
    dma.Direction = 0x10U;
    dma.BufSize = 9U;
    dma.PeriphInc = 0U;
    dma.DMA_MemoryInc = 0x80U;
    dma.PeriphDataSize = 0U;
    dma.MemDataSize = 0U;
    dma.CircularMode = 0U;
    dma.Priority = 0x2000U;
    dma.Mem2Mem = 0U;
    DMA_Init(DMA2_CH5, &dma);
    DMA_ConfigInt(DMA2_CH5, 2U, ENABLE);
    USART_EnableDMA(UART4, 0x80U, ENABLE);
    DMA_EnableChannel(DMA2_CH5, DISABLE);

    DMA_DeInit(DMA2_CH3);
    dma.PeriphAddr = (uint32_t)&UART4->DAT;
    dma.MemAddr = (uint32_t)uart4_rx_buf;
    dma.Direction = 0U;
    dma.BufSize = 9U;
    dma.PeriphInc = 0U;
    dma.DMA_MemoryInc = 0x80U;
    dma.PeriphDataSize = 0U;
    dma.MemDataSize = 0U;
    dma.CircularMode = 0x20U;
    dma.Priority = 0x2000U;
    dma.Mem2Mem = 0U;
    DMA_Init(DMA2_CH3, &dma);
    USART_EnableDMA(UART4, 0x40U, ENABLE);
    DMA_EnableChannel(DMA2_CH3, ENABLE);
}

// ADDRESS: MCU 0x080054a4
void uart4_init(void) {
    GPIO_InitType gpio;
    NVIC_InitType nvic;
    USART_InitType usart;

    RCC_EnableAPB1PeriphClk(0x80000UL, ENABLE);
    RCC_EnableAPB2PeriphClk(0x11UL, ENABLE);

    gpio.Pin = 0x0800U;
    gpio.GPIO_Mode = 4U;
    GPIO_InitPeripheral(GPIOC, &gpio);

    gpio.Pin = 0x0400U;
    gpio.GPIO_Speed = 3U;
    gpio.GPIO_Mode = 0x18U;
    GPIO_InitPeripheral(GPIOC, &gpio);

    usart.BaudRate = 9600U;
    usart.WordLength = 0U;
    usart.StopBits = 0U;
    usart.Parity = 0U;
    usart.Mode = 0x0CU;
    usart.HardwareFlowControl = 0U;
    USART_Init(UART4, &usart);

    USART_ConfigInt(UART4, 0x0626U, DISABLE);
    USART_ConfigInt(UART4, 0x0525U, DISABLE);
    USART_ConfigInt(UART4, 0x0727U, DISABLE);
    USART_ConfigInt(UART4, 0x0424U, ENABLE);
    USART_Enable(UART4, ENABLE);
    USART_ClrFlag(UART4, 0x40U);

    nvic.NVIC_IRQChannel = 52;
    nvic.NVIC_IRQChannelPreemptionPriority = 2;
    nvic.NVIC_IRQChannelSubPriority = 5;
    nvic.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&nvic);

    nvic.NVIC_IRQChannel = 60;
    nvic.NVIC_IRQChannelPreemptionPriority = 2;
    nvic.NVIC_IRQChannelSubPriority = 4;
    nvic.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&nvic);

    uart4_dma_init();
}

// ADDRESS: MCU 0x08005594
void UART4_IRQHandler(void) {
    if (USART_GetIntStatus(UART4, 0x0424U) != RESET) {
        DMA_EnableChannel(DMA2_CH3, DISABLE);
        (void)DMA_GetCurrDataCounter(DMA2_CH3);
        uint8_t expected = uart4_rx_buf[8];
        uint8_t sum = 0;
        for (int i = 1; i < 8; i++)
            sum += uart4_rx_buf[i];
        sum = (uint8_t)(-sum);
        if (expected == sum) {
            ff_tvoc_value = (uint16_t)(((uint16_t)uart4_rx_buf[4] << 8) + uart4_rx_buf[5]);
        }
        memset(uart4_rx_buf, 0, 9);
        /* Stock reloads 50 (UART5 RX size) into the 9-byte UART4 RX
         * channel; circular DMA wraps in the 9B buffer, matching
         * firmware 0x080055e6. Do not "fix" to 9 without re-matching. */
        DMA_SetCurrDataCounter(DMA2_CH3, 50);
        (void)UART4->STS;
        (void)UART4->DAT;
        DMA_EnableChannel(DMA2_CH3, ENABLE);
    }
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
// ADDRESS: EBOARD 0x08014b98
void ff_uart_noop(void) {
}

// ADDRESS: MCU 0x08006890
// ADDRESS: EBOARD 0x08015a90
void serial_rx_byte(uint_fast8_t data) {
    if (data == 0x7e) {
        sched_wake_tasks();
    }
    if (receive_pos >= sizeof(receive_buf)) {
        return;
    }
    receive_buf[receive_pos++] = (uint8_t)data;
}

// ADDRESS: MCU 0x080068b8
// ADDRESS: EBOARD 0x08015ab8
int_fast8_t serial_get_tx_byte(uint8_t *pdata) {
    if (transmit_pos >= transmit_max)
        return -1;
    *pdata = transmit_buf[transmit_pos++];
    return 0;
}

#define barrier() __atomic_signal_fence(__ATOMIC_SEQ_CST)
#define readb(var) ({ uint8_t __v = *(volatile uint8_t *)&(var); barrier(); __v; })
#define writeb(var, val) do { barrier(); *(volatile uint8_t *)&(var) = (val); } while (0)

// ADDRESS: MCU 0x08006980
// ADDRESS: EBOARD 0x08015ba8
void console_sendf(const struct command_encoder *ce, va_list args) {
    uint_fast8_t tpos = readb(transmit_pos), tmax = readb(transmit_max);
    if (__builtin_expect(tpos >= tmax, 1)) {
        tpos = tmax = 0;
        writeb(transmit_max, 0);
        writeb(transmit_pos, 0);
    }
    uint_fast8_t max_size = ce->max_size;
    if (tmax + max_size > sizeof(transmit_buf)) {
        if (tmax + max_size - tpos > sizeof(transmit_buf))
            return;
        writeb(transmit_max, 0);
        tpos = readb(transmit_pos);
        tmax -= tpos;
        memmove(&transmit_buf[0], &transmit_buf[tpos], tmax);
        writeb(transmit_pos, 0);
        writeb(transmit_max, (uint8_t)tmax);
        serial_enable_tx_irq();
    }
    uint8_t msglen = command_encode_and_frame(&transmit_buf[tmax], ce, args);
    writeb(transmit_max, (uint8_t)(msglen + (uint8_t)tmax));
    serial_enable_tx_irq();
}
