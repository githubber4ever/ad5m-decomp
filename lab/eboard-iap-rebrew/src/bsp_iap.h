/**
 * @file bsp_iap.h
 * @brief Shared definitions, SRAM layout, and prototypes for the FlashForge
 *        AD5M Pro Extruder Board (Eboard) 64-KiB IAP Bootloader (N32G455).
 *
 * Flash layout:
 *   0x08000000 .. 0x0800FFFF  64 KiB resident IAP bootloader (active 9,356 B)
 *   0x08010000 .. 0x0807FFFF  Application slot (Klipper Eboard MCU firmware)
 *
 * Host link (Allwinner T113-S3 /dev/ttyS1 <-> N32G455 USART1 PA9/PA10):
 *   115200 baud, DMA1 CH4 TX / CH5 circular RX (1,035-byte buffer),
 *   custom XMODEM-1K derivative with 1,030-byte frames (1,024-byte payload +
 *   little-endian XMODEM CRC-16).
 */
#ifndef BSP_IAP_H
#define BSP_IAP_H

#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include "n32g45x.h"

/* Flash and timing configuration */
#define APP_FLASH_ADDR       0x08010000U /* Start of Eboard Klipper application */
#define BKP_MAGIC_BOOT_APP   0x1234U     /* BKP_DAT1 warm-reset direct-boot magic */
#define IAP_ERASE_PAGES      80          /* 80 x 2 KiB = 160 KiB erased on 'C' */
#define IAP_PAGE_SIZE        2048U       /* N32G455 flash page size (bytes) */
#define IAP_PAYLOAD_LEN      1024        /* Firmware payload bytes per SOH frame */
#define IAP_BANNER_INTERVAL  0x002BB14CU /* Main-loop iterations between "Ready.\r\n" */
#define IAP_RESET_DELAY_LOOP 2000000     /* Busy-wait loops before jump/reset */

/* UART DMA and frame buffer geometry */
#define UART_DMA_BUF_SIZE    1035        /* DMA1 CH4/CH5 transfer buffer size */
#define UART_FRAME_LEN       1030        /* 1B SOH + 1B seq + 2B len + 1024B data + 2B CRC */
#define UART_FRAME_BUF_SIZE  1031        /* Staged frame buffer (UART_FRAME_LEN + 1) */
#define UART_RINGBUF_SIZE    512         /* Software TX/RX ring buffer capacity */

/* XMODEM-1K derivative wire protocol control bytes */
#define XMODEM_SOH           0x01U       /* Start of 1,030-byte firmware data frame */
#define XMODEM_EOT           0x04U       /* End of transmission */
#define XMODEM_ACK           0x06U       /* Frame or command accepted */
#define XMODEM_NAK           0x15U       /* CRC mismatch; request retransmission */
#define IAP_CMD_BOOT_APP     'A'         /* Exit IAP and boot application @ 0x08010000 */
#define IAP_CMD_START_FLASH  'C'         /* Unlock flash, erase 160 KiB, enter receive */

/** Bootloader main-loop state machine values (stored in g_iap_state). */
enum {
    IAP_STATE_IDLE  = 0, /* Periodically emit "Ready.\r\n" and await 'A' or 'C' */
    IAP_STATE_ERASE = 1, /* ACK 'C', unlock flash, erase 80 pages (160 KiB) */
    IAP_STATE_RECV  = 2, /* Verify CRC-16 and program 1,024-byte SOH frames */
    IAP_STATE_EOT   = 3, /* ACK EOT and transition to final lock/reset */
    IAP_STATE_RESET = 4, /* ACK, lock flash, delay, and NVIC_SystemReset() */
    IAP_STATE_BOOT  = 5, /* ACK 'A', delay, and jump to application */
    IAP_STATE_DONE  = 6, /* Unused terminal idle state */
};

/** Software countdown timer entry decremented by SysTick_ISR(). */
typedef struct {
    volatile uint32_t count; /* Remaining ticks until expiry */
    volatile uint8_t  flag;  /* Set to 1 when count reaches 0 */
} SOFT_TMR;

/** Simple single-producer byte ring buffer. */
typedef struct {
    uint32_t head; /* Next write index */
    uint32_t tail; /* Next read index */
    uint8_t *buf;  /* Backing byte storage */
    uint16_t size; /* Capacity in bytes */
} RINGBUF;

/** Application entry point function pointer (loaded from APP_FLASH_ADDR + 4). */
typedef void (*iapfun)(void);

/* --------------------------------------------------------------------------
 * Globals matching the factory SRAM layout (0x20000000..0x20002908)
 * -------------------------------------------------------------------------- */
extern uint32_t          g_systick_100us;      /* 0x20000004: 100 us SysTick accumulator */
extern volatile uint8_t  g_uart_state_flag;    /* 0x2000000c: UART protocol state flag */
extern volatile uint32_t g_uart_cnt1;          /* 0x20000010: UART counter 1 (reset on init) */
extern volatile uint32_t g_uart_cnt2;          /* 0x20000014: UART counter 2 (reset on init) */

extern volatile uint8_t  g_cmd_boot_flag;      /* 0x200002b4: Set on 'A' command */
extern volatile uint8_t  g_cmd_sync_flag;      /* 0x200002b5: Set on 'C' command */
extern volatile uint8_t  g_frame_ready;        /* 0x200002b6: Set when 1,030-byte SOH received */
extern volatile uint8_t  g_cmd_eot_flag;       /* 0x200002b7: Set on EOT (0x04) */
extern volatile int16_t  g_rx_crc;             /* 0x200002b8: Received little-endian CRC-16 */
extern volatile int16_t  g_calc_crc;           /* 0x200002ba: Computed XMODEM CRC-16 */
extern volatile uint32_t g_flash_word;         /* 0x200002bc: 32-bit word staged for flash write */
extern volatile uint8_t  g_flash_status;       /* 0x200002c0: Last FLASH_STS result (init FLASH_COMPL) */
/* Note: factory binary defines g_printf_len as 1-byte uint8_t at 0x200002c1 in
 * .data, while bsp_uart.c accesses it as uint32_t (matching stock 32-bit str/ldr). */
extern int32_t           g_iRunTime;           /* 0x200002c4: Monotonic SysTick counter */
extern uint8_t           g_tick_10;            /* 0x200002cc: 10-tick sub-divider */
extern uint16_t          g_tick_50;            /* 0x200002ce: 50-tick sub-divider */
extern volatile uint8_t  g_iap_state;          /* 0x200002d0: Active IAP_STATE_* value */
extern volatile uint16_t g_dma_rx_len;         /* 0x200002d6: Bytes received in last IDLE burst */
extern volatile uint8_t  g_dma_tx_busy;        /* 0x200002d9: Non-zero while DMA1 CH4 TX active */
extern volatile uint8_t  g_uart_inited;        /* 0x200002da: Cleared by Com_Init() */
extern volatile uint8_t  g_cmd_locked;         /* 0x200002db: Latches first 'A'/'C' command */
extern iapfun            g_jump2app;           /* 0x200002dc: Application Reset_Handler pointer */

extern char     g_printf_buf[128];               /* 0x200002e0: Formatted TX staging buffer */
extern SOFT_TMR s_tTmr[4];                       /* 0x20000360: Software timer table */
extern uint8_t  g_dma_tx_buf[UART_DMA_BUF_SIZE]; /* 0x20000390: DMA1 CH4 TX buffer */
extern uint8_t  g_dma_rx_buf[UART_DMA_BUF_SIZE]; /* 0x2000079b: DMA1 CH5 circular RX buffer */
extern RINGBUF  g_tx_ring;                       /* 0x20000ba8: TX ring buffer descriptor */
extern RINGBUF  g_rx_ring;                       /* 0x20000bb8: RX ring buffer descriptor */
extern uint8_t  g_rx_ring_mem[512];              /* 0x20000bc8: RX ring buffer storage */
extern uint8_t  g_tx_ring_mem[512];              /* 0x20000dc8: TX ring buffer storage */
extern uint8_t  g_frame_buf[1031];               /* 0x20001000: Copied RX frame for main loop */

/* Board support, UART/DMA, ring buffer, CRC-16, and IAP entry prototypes */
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
