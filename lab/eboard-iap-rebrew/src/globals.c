/**
 * @file globals.c
 * @brief Initialized (.data) and zero-initialized (.bss) global storage matching
 *        the exact factory SRAM layout (0x20000000..0x20002908).
 *
 * Initialized .data spans 0x20000000..0x200002e0 (736 B; compressed by armlink
 * __decompress1 into 164 B at 0x080023e8..0x0800248c):
 *   - SystemCoreClock = 72000000U (0x20000000) is defined in n32g45x_sdk_v1.c.
 *   - 0x2000001c..0x200002b3 holds 8 unused FlashForge Finder/Creator bed-leveling
 *     G-code macro strings retained in the factory bootloader's .data section.
 *
 * Data-only support TU: no functions, hence no function bindings; registered
 * as a support file in rebrew-functions.toml (rebrew source register --support).
 * Explicit = 0 initializers are load-bearing: they pin these words in .data
 * (factory layout above), not .bss; do not drop them as "zero-init cleanup".
 */
#include "bsp_iap.h"

uint32_t          g_systick_100us   = 0; /* 0x20000004 */
uint32_t          g_reserved_0008   = 0; /* 0x20000008 */
volatile uint8_t  g_uart_state_flag = 0; /* 0x2000000c */
volatile uint32_t g_uart_cnt1       = 0; /* 0x20000010 */
volatile uint32_t g_uart_cnt2       = 0; /* 0x20000014 */
uint32_t          g_reserved_0018   = 0; /* 0x20000018 */

char g_legacy_gcode_home[24] = "G90\nG28\nM132 X Y Z A B\n";
char g_legacy_gcode_z15[54] =
    "G90\nG28\nM132 X Y Z A B\n"
    "\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\tG1 Z15 F400\n";
char g_legacy_gcode_pt1[97] =
    "M117\n"
    "\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\tG1 X-41 Y-40 F3000\n"
    "\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\tM116\n"
    "\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\tG1 Z2.0 F300\n";
char g_legacy_gcode_pt2[128] =
    "G1 Z15 F400\n"
    "\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\tM117\n"
    "\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\tG1 X58.5 Y-40 F3000\n"
    "\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\tM116\n"
    "\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\tG1 Z2.0 F300\n";
char g_legacy_gcode_pt3[124] =
    "G1 Z15 F400\n"
    "\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\tM117\n"
    "\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\tG1 X5 Y70 F3000\n"
    "\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\tM116\n"
    "\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\tG1 Z2.0 F300\n";
char g_legacy_gcode_origin[72] =
    "G1 Z15 F400\n"
    "\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\tM117\n"
    "\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\tG1 X0 Y0 Z0 F3000\n";
char g_legacy_gcode_z70[13] = "G1 Z70 F400\n";
/* 150B content + NUL + 1B pad: 151B would shift g_cmd_boot_flag to 0x200002b3. */
char g_legacy_gcode_end[152] =
    "G90\nG28\nM132 X Y Z A B\n"
    "\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\tG1 X0 Y25.5 Z20 F3000\n"
    "\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\tM116\n"
    "\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\tG1 Z0 F800\n"
    "\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\tM117\n";

volatile uint8_t  g_cmd_boot_flag   = 0;           /* 0x200002b4 */
volatile uint8_t  g_cmd_sync_flag   = 0;           /* 0x200002b5 */
volatile uint8_t  g_frame_ready     = 0;           /* 0x200002b6 */
volatile uint8_t  g_cmd_eot_flag    = 0;           /* 0x200002b7 */
volatile int16_t  g_rx_crc          = 0;           /* 0x200002b8 */
volatile int16_t  g_calc_crc        = 0;           /* 0x200002ba */
volatile uint32_t g_flash_word      = 0;           /* 0x200002bc */
volatile uint8_t  g_flash_status    = FLASH_COMPL; /* 0x200002c0 (= 6) */
volatile uint8_t  g_printf_len      = 0;           /* 0x200002c1 (accessed as uint32_t in bsp_uart.c) */
int32_t           g_iRunTime        = 0;           /* 0x200002c4 */
uint32_t          g_reserved_02c8   = 0;           /* 0x200002c8 */
uint8_t           g_tick_10         = 0;           /* 0x200002cc */
uint16_t          g_tick_50         = 0;           /* 0x200002ce */
volatile uint8_t  g_iap_state       = 0;           /* 0x200002d0 */
uint8_t           g_reserved_02d1[5] = {0};        /* 0x200002d1..0x200002d5 */
volatile uint16_t g_dma_rx_len      = 0;           /* 0x200002d6 */
uint8_t           g_reserved_02d8   = 0;           /* 0x200002d8 */
volatile uint8_t  g_dma_tx_busy     = 0;           /* 0x200002d9 */
volatile uint8_t  g_uart_inited     = 0;           /* 0x200002da */
volatile uint8_t  g_cmd_locked      = 0;           /* 0x200002db */
iapfun            g_jump2app        = 0;           /* 0x200002dc */

/* Zero-initialized .bss section (0x200002e0..0x20001408) + 0x1500 stack -> SP = 0x20002908 */
char     g_printf_buf[128];                        /* 0x200002e0 */
SOFT_TMR s_tTmr[4];                                /* 0x20000360 */
uint8_t  g_bss_pad_0380[16];                       /* 0x20000380 */
uint8_t  g_dma_tx_buf[UART_DMA_BUF_SIZE];          /* 0x20000390 */
uint8_t  g_dma_rx_buf[UART_DMA_BUF_SIZE];          /* 0x2000079b */
RINGBUF  g_tx_ring;                                /* 0x20000ba8 */
RINGBUF  g_rx_ring;                                /* 0x20000bb8 */
uint8_t  g_rx_ring_mem[512];                       /* 0x20000bc8 */
uint8_t  g_tx_ring_mem[512];                       /* 0x20000dc8 */
uint8_t  g_bss_pad_0fc8[56];                       /* 0x20000fc8 */
uint8_t  g_frame_buf[1031];                        /* 0x20001000 */
