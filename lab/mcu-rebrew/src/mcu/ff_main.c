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

extern void *memmove(void *dst, const void *src, uint32_t n);
extern int memcmp(const void *s1, const void *s2, uint32_t n);
extern uint8_t receive_pos;
extern uint8_t receive_buf[192]; /* def mcu_boot/compile_time_request.c: uint8_t receive_buf[192] (sized, cf. ff_uart_dma.c) */
extern int_fast8_t command_find_block(uint8_t *buf, uint_fast8_t buf_len, uint_fast8_t *pop_count);
extern void command_dispatch(uint8_t *buf, uint_fast8_t msglen);
extern void command_send_ack(void);
extern void sched_wake_tasks(void);
#ifdef BOARD_EBOARD
extern const uint8_t ff_eboard_magic[33]; /* def mcu_boot/compile_time_request.c: 32 payload bytes + NUL */
extern void ff_eboard_magic_cb(void);
#endif

static inline uint8_t readb(const void *addr) {
    uint8_t v = *(const volatile uint8_t *)addr;
    __atomic_signal_fence(__ATOMIC_SEQ_CST);
    return v;
}

static void console_pop_input(uint_fast8_t len) {
    uint_fast8_t copied = 0;
    for (;;) {
        uint_fast8_t rpos = readb(&receive_pos);
        uint_fast8_t needcopy = rpos - len;
        if (needcopy) {
            memmove(&receive_buf[copied], &receive_buf[copied + len], needcopy - copied);
            copied = needcopy;
            sched_wake_tasks();
        }
        uint32_t flag = irq_save();
        if (rpos != readb(&receive_pos)) {
            irq_restore(flag);
            continue;
        }
        receive_pos = needcopy;
        irq_restore(flag);
        break;
    }
}

// ADDRESS: MCU 0x080068f0
// ADDRESS: EBOARD 0x08015af0
void console_task(void) {
    uint_fast8_t rpos = readb(&receive_pos);
    uint_fast8_t pop_count;
    int_fast8_t ret = command_find_block(receive_buf, rpos, &pop_count);
    if (ret > 0)
        command_dispatch(receive_buf, pop_count);
    if (ret) {
#ifdef BOARD_EBOARD
        if (ret < 0 && pop_count == 32 && memcmp(receive_buf, ff_eboard_magic, 32) == 0) {
            ff_eboard_magic_cb();
        }
#endif
        console_pop_input(pop_count);
        if (ret > 0)
            command_send_ack();
    }
}
