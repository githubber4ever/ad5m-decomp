#ifndef BSP_IAP_H
#define BSP_IAP_H

#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include "n32g45x.h"

#define APP_FLASH_ADDR       0x08010000U
#define BKP_MAGIC_BOOT_APP   0x1234U
#define IAP_ERASE_PAGES      80
#define IAP_PAGE_SIZE        2048U
#define IAP_PAYLOAD_LEN      1024
#define IAP_BANNER_INTERVAL  0x002BB14CU
#define IAP_RESET_DELAY_LOOP 2000000
#define UART_DMA_BUF_SIZE    1035
#define UART_FRAME_LEN       1030
#define UART_FRAME_BUF_SIZE  1031
#define UART_RINGBUF_SIZE    512

/* XMODEM-1K derivative wire protocol bytes */
#define XMODEM_SOH           0x01U
#define XMODEM_EOT           0x04U
#define XMODEM_ACK           0x06U
#define XMODEM_NAK           0x15U
#define IAP_CMD_BOOT_APP     'A'
#define IAP_CMD_START_FLASH  'C'

/* Bootloader state machine values (g_iap_state) */
enum {
    IAP_STATE_IDLE  = 0,
    IAP_STATE_ERASE = 1,
    IAP_STATE_RECV  = 2,
    IAP_STATE_EOT   = 3,
    IAP_STATE_RESET = 4,
    IAP_STATE_BOOT  = 5,
    IAP_STATE_DONE  = 6,
};

typedef struct {
    volatile uint32_t count;
    volatile uint8_t  flag;
} SOFT_TMR;

typedef struct {
    uint32_t head;
    uint32_t tail;
    uint8_t *buf;
    uint16_t size;
} RINGBUF;

typedef void (*iapfun)(void);

/* Globals matching factory SRAM layout (0x20000000..0x20002908) */
extern uint32_t          g_systick_100us;      /* 0x20000004 */
extern volatile uint8_t  g_uart_state_flag;    /* 0x2000000c */
extern volatile uint32_t g_uart_cnt1;          /* 0x20000010 */
extern volatile uint32_t g_uart_cnt2;          /* 0x20000014 */

extern volatile uint8_t  g_cmd_boot_flag;      /* 0x200002b4 */
extern volatile uint8_t  g_cmd_sync_flag;      /* 0x200002b5 */
extern volatile uint8_t  g_frame_ready;        /* 0x200002b6 */
extern volatile uint8_t  g_cmd_eot_flag;       /* 0x200002b7 */
extern volatile int16_t  g_rx_crc;             /* 0x200002b8 */
extern volatile int16_t  g_calc_crc;           /* 0x200002ba */
extern volatile uint32_t g_flash_word;         /* 0x200002bc */
extern volatile uint8_t  g_flash_status;       /* 0x200002c0 */
/* Note: factory binary defines g_printf_len as 1-byte uint8_t at 0x200002c1 in
 * .data, while bsp_uart.c accesses it as uint32_t (matching stock 32-bit str/ldr). */
extern int32_t           g_iRunTime;           /* 0x200002c4 */
extern uint8_t           g_tick_10;            /* 0x200002cc */
extern uint16_t          g_tick_50;            /* 0x200002ce */
extern volatile uint8_t  g_iap_state;          /* 0x200002d0 */
extern volatile uint16_t g_dma_rx_len;         /* 0x200002d6 */
extern volatile uint8_t  g_dma_tx_busy;        /* 0x200002d9 */
extern volatile uint8_t  g_uart_inited;        /* 0x200002da */
extern volatile uint8_t  g_cmd_locked;         /* 0x200002db */
extern iapfun            g_jump2app;           /* 0x200002dc */

extern char     g_printf_buf[128];               /* 0x200002e0 */
extern SOFT_TMR s_tTmr[4];                       /* 0x20000360 */
extern uint8_t  g_dma_tx_buf[UART_DMA_BUF_SIZE]; /* 0x20000390 */
extern uint8_t  g_dma_rx_buf[UART_DMA_BUF_SIZE]; /* 0x2000079b */
extern RINGBUF  g_tx_ring;                       /* 0x20000ba8 */
extern RINGBUF  g_rx_ring;                       /* 0x20000bb8 */
extern uint8_t  g_rx_ring_mem[512];              /* 0x20000bc8 */
extern uint8_t  g_tx_ring_mem[512];              /* 0x20000dc8 */
extern uint8_t  g_frame_buf[1031];               /* 0x20001000 */

void BSP_Init(void);
void Com_Init(void);
void SysTick_ISR(void);
void Usart1_DMA_Init(void);
void Usart1_Init(void);
void Usart1_ResetState(void);
uint16_t Xmodem_Crc16(uint8_t *data, int len);
uint8_t _fifo_write(RINGBUF *rb, uint8_t byte);
void bsp_SoftTimerDec(SOFT_TMR *tmr);
void dma_uart_send(uint8_t *buf, uint8_t len);
void fifo_init(RINGBUF *rb, uint8_t *mem, uint16_t size);
void iap_load_app(uint32_t appxaddr);
void send_uart_byte(uint8_t ch);
void uart_iap_init(uint8_t mode);
void uart_ringbuf_init(void);
void usart1_printf_str(const char *str);

#endif /* BSP_IAP_H */
