#include <stdint.h>
#include "n32g45x_regs.h"
#include "klipper_mcu.h"

struct gpio_out {
    GPIO_Module *regs;
    uint32_t bit;
};

extern void ff_flash_write_boot_flag(uint32_t flag);
#ifdef BOARD_EBOARD
extern uint8_t ff_button0_state;
extern uint8_t ff_eboard_swtimer_flag;
#else
extern void uart5_dma_send_10(void);
/* Definition (compile_time_request.c, .data): uint8_t uart5_tx_buf[12];
 * extern [16] here disagreed in size with ff_uart_dma.c's [12]. Index
 * accesses below stay within [0,8), so no codegen change. */
extern uint8_t uart5_tx_buf[12];
extern uint8_t ff_button0_state;
extern uint8_t ff_loadcell_h1_ack;
extern uint8_t ff_button1_state;
#endif

static inline void ff_nvic_system_reset(void) {
    __asm__ volatile("dsb sy" ::: "memory");
    SCB->AIRCR = 0x05FA0004UL | (SCB->AIRCR & 0x00000700UL);
    __asm__ volatile("dsb sy" ::: "memory");
    for (;;) {
        __asm__ volatile("nop");
    }
}

// ADDRESS: MCU 0x08005ce8
// ADDRESS: EBOARD 0x08014f3c
void gpio_out_write(struct gpio_out g, uint32_t val) {
    GPIO_Module *regs = g.regs;
    if (val) {
#ifdef BOARD_EBOARD
        if (regs == (GPIO_Module *)0x40011400UL) {
            if (g.bit == 0x4000U)
                return;
            regs->PBSC = g.bit;
        } else if (regs == (GPIO_Module *)0x40010C00UL) {
            if (g.bit == 0x0400U)
                return;
            regs->PBSC = g.bit;
        } else if (regs == (GPIO_Module *)0x40012000UL) {
            if (g.bit == 1U) {
                __asm__ volatile("cpsid i" ::: "memory");
                ff_flash_write_boot_flag(1U);
                ff_nvic_system_reset();
            } else if (g.bit == 2U) {
                ff_button0_state = 0;
            }
        } else {
            regs->PBSC = g.bit;
        }
#else
        if (regs == (GPIO_Module *)0x40011800UL) {
            if (g.bit == 0x4000U)
                return;
            regs->PBSC = g.bit;
        } else if (regs == (GPIO_Module *)0x40011400UL) {
            if (g.bit == 0x0400U)
                ff_loadcell_h1_ack = 0;
        } else if (regs == (GPIO_Module *)0x40012000UL) {
            switch (g.bit) {
            case 1U:
                __asm__ volatile("cpsid i" ::: "memory");
                ff_flash_write_boot_flag(1U);
                ff_nvic_system_reset();
                break;
            case 2U:
                ff_button0_state = 0;
                break;
            case 4U:
                uart5_tx_buf[0] = 'H';
                uart5_tx_buf[1] = '1';
                uart5_tx_buf[2] = ' ';
                uart5_dma_send_10();
                break;
            case 8U:
                uart5_tx_buf[0] = 'H';
                uart5_tx_buf[1] = '2';
                uart5_tx_buf[2] = ' ';
                uart5_tx_buf[3] = 'S';
                uart5_tx_buf[4] = '5';
                uart5_tx_buf[5] = '0';
                uart5_tx_buf[6] = '0';
                uart5_tx_buf[7] = ' ';
                uart5_dma_send_10();
                break;
            case 16U:
                uart5_tx_buf[0] = 'H';
                uart5_tx_buf[1] = '3';
                uart5_tx_buf[2] = ' ';
                uart5_tx_buf[3] = 'S';
                uart5_tx_buf[4] = '2';
                uart5_tx_buf[5] = '0';
                uart5_tx_buf[6] = '0';
                uart5_tx_buf[7] = ' ';
                uart5_dma_send_10();
                break;
            }
        } else {
            regs->PBSC = g.bit;
        }
#endif
    } else {
        if (regs == (GPIO_Module *)0x40011400UL && g.bit == 0x4000U) {
#ifdef BOARD_EBOARD
            ff_eboard_swtimer_flag = 0;
#else
            ff_button1_state = 0;
#endif
            return;
        }
        regs->PBSC = g.bit << 16;
    }
}
