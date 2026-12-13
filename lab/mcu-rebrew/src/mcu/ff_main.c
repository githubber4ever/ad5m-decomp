#include <stdint.h>
#include "n32g45x_regs.h"
#include "klipper_mcu.h"

#define USART1 ((USART_Module *)0x40013800UL)

extern void serial_rx_byte(uint_fast8_t data);
extern int_fast8_t serial_get_tx_byte(uint8_t *pdata);
extern void enable_pclock_rcc(uint32_t periph_base);
extern uint32_t get_pclock_frequency(uint32_t periph_base);
extern void gpio_peripheral(uint32_t gpio, uint32_t mode, int pullup);

// ADDRESS: MCU 0x080067e4
// ADDRESS: EBOARD 0x080159e4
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
// ADDRESS: EBOARD 0x08015a2c
void serial_enable_tx_irq(void) {
    USART1->CTRL1 = 0x20acU;
}

// ADDRESS: MCU 0x0800683c
// ADDRESS: EBOARD 0x08015a3c
void serial_init(void) {
    enable_pclock_rcc((uint32_t)USART1);
    uint32_t pclk = get_pclock_frequency((uint32_t)USART1);
    uint32_t div = (pclk + 115200U) / 230400U;
    USART1->BRCF = (uint16_t)div;
    USART1->CTRL1 = 0x202cU;
#ifdef BOARD_EBOARD
    NVIC->IP[37] = 0x00;
#else
    NVIC->IP[37] = 0x30;
#endif
    NVIC->ISER[1] = 1UL << 5;
    gpio_peripheral(10, 0x72, 1);
    gpio_peripheral(9, 0x72, 0);
}
