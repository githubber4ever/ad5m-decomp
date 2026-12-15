#include <stdint.h>
#include "n32g45x_regs.h"

#define GPIOC ((GPIO_Module *)0x40011000UL)
#define TIM4  ((TIM_Module *)0x40000800UL)

typedef struct {
    uint32_t EXTI_Line;
    uint8_t EXTI_Mode;
    uint8_t EXTI_Trigger;
    FunctionalState EXTI_LineCmd;
} EXTI_InitType;

typedef struct {
    uint16_t Prescaler;
    uint16_t CntMode;
    uint16_t Period;
    uint16_t ClkDiv;
    uint8_t RepetCnt;
    uint8_t CapCh1FromCompEn;
    uint8_t CapCh2FromCompEn;
    uint8_t CapCh3FromCompEn;
    uint8_t CapCh4FromCompEn;
    uint8_t CapEtrClrFromCompEn;
    uint8_t CapEtrSelFromTscEn;
} TIM_TimeBaseInitType;

struct ff_swtimer {
    _Bool active;
    _Bool expired;
    _Bool paused;
    uint8_t pad;
    uint32_t start;
    uint32_t period;
    uint32_t reserved;
};

extern void RCC_EnableAPB2PeriphClk(uint32_t periph, FunctionalState cmd);
extern void RCC_EnableAPB1PeriphClk(uint32_t periph, FunctionalState cmd);
extern void GPIO_InitPeripheral(GPIO_Module *gpio, GPIO_InitType *init);
extern void GPIO_ConfigEXTILine(uint8_t port_src, uint8_t pin_src);
extern void EXTI_InitPeripheral(EXTI_InitType *init);
extern void NVIC_Init(NVIC_InitType *init);
extern INTStatus EXTI_GetITStatus(uint32_t line);
extern void EXTI_ClrITPendBit(uint32_t line);
extern void TIM_InitTimeBase(TIM_Module *tim, TIM_TimeBaseInitType *init);
extern void TIM_ConfigInt(TIM_Module *tim, uint16_t int_src, FunctionalState cmd);
extern void TIM_Enable(TIM_Module *tim, FunctionalState cmd);
extern INTStatus TIM_GetIntStatus(TIM_Module *tim, uint16_t int_src);
extern void TIM_ClrIntPendingBit(TIM_Module *tim, uint16_t int_src);
extern void ff_uart_noop(void);

extern uint8_t ff_exti15_flag;
extern uint32_t ff_exti15_counter;
extern volatile uint32_t ff_swtimer_tick;
extern uint32_t ff_tim4_subsec_ticks;
extern uint8_t ff_tim4_sec_counter;
extern struct ff_swtimer ff_uart4_timer;

// ADDRESS: MCU 0x080057ac
void ff_exti15_init(void) {
    GPIO_InitType gpio;
    EXTI_InitType exti;
    NVIC_InitType nvic;

    RCC_EnableAPB2PeriphClk(0x10U, ENABLE);
    RCC_EnableAPB2PeriphClk(0x01U, ENABLE);
    gpio.Pin = 0x8000U;
    gpio.GPIO_Speed = 3;
    gpio.GPIO_Mode = 4;
    GPIO_InitPeripheral(GPIOC, &gpio);
    GPIO_ConfigEXTILine(2, 15);
    exti.EXTI_Line = 0x8000U;
    exti.EXTI_Mode = 0;
    exti.EXTI_Trigger = 0x0c;
    exti.EXTI_LineCmd = ENABLE;
    EXTI_InitPeripheral(&exti);
    nvic.NVIC_IRQChannel = 40;
    nvic.NVIC_IRQChannelPreemptionPriority = 2;
    nvic.NVIC_IRQChannelSubPriority = 1;
    nvic.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&nvic);
}

extern uint8_t ff_button0_state;

// ADDRESS: MCU 0x08005818
// ADDRESS: EBOARD 0x08014a6c
void EXTI15_10_IRQHandler(void) {
#ifdef BOARD_EBOARD
    if (EXTI_GetITStatus(0x0800UL) != RESET) {
        EXTI_ClrITPendBit(0x0800UL);
        ff_button0_state = 1;
    }
#else
    if (EXTI_GetITStatus(0x8000UL) != RESET) {
        EXTI_ClrITPendBit(0x8000UL);
        ff_button0_state = 1;
    }
#endif
}

// ADDRESS: MCU 0x0800583c
// ADDRESS: EBOARD 0x08014a90
void ff_tim4_init(void) {
    {
        NVIC_InitType nvic;
        nvic.NVIC_IRQChannel = 30;
        nvic.NVIC_IRQChannelPreemptionPriority = 2;
        nvic.NVIC_IRQChannelSubPriority = 2;
        nvic.NVIC_IRQChannelCmd = ENABLE;
        NVIC_Init(&nvic);
    }
    RCC_EnableAPB1PeriphClk(4U, ENABLE);
    {
        TIM_TimeBaseInitType tim;
        tim.Period = 9;
        tim.Prescaler = 71;
        tim.ClkDiv = 0;
        tim.CntMode = 0;
        TIM_InitTimeBase(TIM4, &tim);
    }
    TIM_ConfigInt(TIM4, 1, ENABLE);
    TIM_Enable(TIM4, ENABLE);
    TIM4->CTRL1 |= 1U;
}

// ADDRESS: MCU 0x080058a4
// ADDRESS: EBOARD 0x08014af8
void ff_tim4_tick_counters(void) {
    if (ff_exti15_flag) {
        ff_exti15_counter++;
        if (ff_exti15_counter > 5999999U)
            ff_exti15_counter = 6000000U;
    }
    ff_swtimer_tick++;
    if (ff_swtimer_tick > 999999U)
        ff_swtimer_tick = 0;
}

// ADDRESS: MCU 0x080058e8
// ADDRESS: EBOARD 0x08014b3c
void TIM4_IRQHandler(void) {
    if (TIM_GetIntStatus(TIM4, 1) != RESET) {
        TIM_ClrIntPendingBit(TIM4, 1);
        uint32_t v = ff_tim4_subsec_ticks + 1U;
        if (v > 99999U) {
            ff_tim4_subsec_ticks = 0;
            uint8_t s = (uint8_t)(ff_tim4_sec_counter + 1U);
            if (s <= 59U) {
                ff_tim4_sec_counter = s;
            } else {
                ff_tim4_sec_counter = 0;
            }
        } else {
            ff_tim4_subsec_ticks = v;
        }
        ff_tim4_tick_counters();
    }
}

// ADDRESS: MCU 0x08005960
// ADDRESS: EBOARD 0x08014bb4
__attribute__((noinline))
void ff_swtimer_start(struct ff_swtimer *t, uint32_t period) {
    t->active = 1;
    t->expired = 0;
    t->paused = 0;
    t->period = period;
    t->reserved = 0;
    t->start = 0;
    ff_swtimer_tick = 0;
}

// ADDRESS: MCU 0x0800597c
// ADDRESS: EBOARD 0x08014bd0
__attribute__((noinline))
_Bool ff_swtimer_check(struct ff_swtimer *t) {
    if (t->active && !t->expired && !t->paused) {
        if (t->period <= ff_swtimer_tick - t->start) {
            t->active = 0;
            t->expired = 1;
        }
    }
    return t->expired;
}

extern void uart5_dma_send_10(void);
extern void uart4_dma_send_10(void);
extern uint8_t ff_uart5_pending_h7;
/* Stock TX buffer is uart5_tx_buf[12] (defined mcu_boot/
 * compile_time_request.c:692, initialized {'H','1'}; ff_uart_dma.c
 * and ff_gpio_write.c agree). The former `ff_uart5_tx_buf[16]`
 * invented a distinct 16B global with no definition anywhere;
 * build-stock-mcu.py already aliased ff_uart5_tx_buf=uart5_tx_buf
 * for the full link, proving they are one object. */
extern uint8_t uart5_tx_buf[12];

#ifdef BOARD_EBOARD
#define GPIOB ((GPIO_Module *)0x40010c00UL)
extern void GPIO_SetBits(GPIO_Module *gpio, uint16_t pin);
extern void GPIO_ResetBits(GPIO_Module *gpio, uint16_t pin);
extern uint8_t thermocouple_fault_state;
extern uint8_t ff_eboard_led_flag;

// ADDRESS: EBOARD 0x08014908
void ff_eboard_led_init(void) {
    GPIO_InitType gpio;
    RCC_EnableAPB2PeriphClk(0x08U, ENABLE);
    gpio.Pin = 0x80U;
    gpio.GPIO_Speed = 3;
    gpio.GPIO_Mode = 0x10;
    GPIO_InitPeripheral(GPIOB, &gpio);
    GPIO_SetBits(GPIOB, 0x80U);
}
#endif

// ADDRESS: MCU 0x080059ac
// ADDRESS: EBOARD 0x08014c00
void ff_swtimer_init(void) {
#ifdef BOARD_EBOARD
    thermocouple_fault_state = 0;
    ff_swtimer_start(&ff_uart4_timer, 10000U);
#else
    ff_uart_noop();
    ff_swtimer_start(&ff_uart4_timer, 20000U);
#endif
}

// ADDRESS: MCU 0x080059c4
// ADDRESS: EBOARD 0x08014c18
void ff_swtimer_poll(void) {
    if (ff_swtimer_check(&ff_uart4_timer)) {
#ifdef BOARD_EBOARD
        if (ff_eboard_led_flag) {
            ff_eboard_led_flag = 0;
            GPIO_ResetBits(GPIOB, 0x80U);
        }
        ff_swtimer_start(&ff_uart4_timer, 10000U);
#else
        if (ff_uart5_pending_h7) {
            ff_uart5_pending_h7 = 0;
            uart5_tx_buf[0] = 'H';
            uart5_tx_buf[1] = '7';
            uart5_tx_buf[2] = ' ';
            uart5_dma_send_10();
        }
        uart4_dma_send_10();
        ff_swtimer_start(&ff_uart4_timer, 20000U);
#endif
    }
}
