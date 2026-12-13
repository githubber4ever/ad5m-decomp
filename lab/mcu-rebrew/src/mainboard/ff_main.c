#include <stdint.h>
#include "n32g45x_regs.h"
#include "klipper_mcu.h"

#define USART1 ((USART_Module *)0x40013800UL)

extern void serial_rx_byte(uint_fast8_t data);
extern int_fast8_t serial_get_tx_byte(uint8_t *pdata);

// ADDRESS: MCU 0x080067e4
void USART1_IRQHandler(void) {
    uint32_t sr = USART1->STS;
    if (sr & (0x20U | 0x08U)) {
        serial_rx_byte(USART1->DAT);
    }
    if ((sr & 0x80U) && (USART1->CTRL1 & 0x80U)) {
        uint8_t data;
        int ret = serial_get_tx_byte(&data);
        if (ret) {
            USART1->CTRL1 = 0x202cU;
        } else {
            USART1->DAT = data;
        }
    }
}

// ADDRESS: MCU 0x0800682c
void serial_enable_tx_irq(void) {
    USART1->CTRL1 = 0x20acU;
}
