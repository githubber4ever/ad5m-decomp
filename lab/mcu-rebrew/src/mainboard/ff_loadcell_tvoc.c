#include <stdint.h>
#include "n32g45x_regs.h"

#define TIM4 ((TIM_Module *)0x40000800UL)

struct ff_swtimer {
    uint8_t active;
    uint8_t expired;
    uint8_t paused;
    uint8_t pad;
    uint32_t start;
    uint32_t period;
    uint32_t reserved;
};

extern INTStatus EXTI_GetITStatus(uint32_t line);
extern void EXTI_ClrITPendBit(uint32_t line);
extern INTStatus TIM_GetIntStatus(TIM_Module *tim, uint16_t int_src);
extern void TIM_ClrIntPendingBit(TIM_Module *tim, uint16_t int_src);
extern void ff_tim4_tick_counters(void);
extern void ff_uart_noop(void);
extern void ff_swtimer_start(struct ff_swtimer *t, uint32_t period);

extern uint8_t ff_exti15_flag;
extern uint32_t ff_tim4_subsec_ticks;
extern uint8_t ff_tim4_sec_counter;
extern struct ff_swtimer ff_uart4_timer;

// ADDRESS: MCU 0x08005818
void EXTI15_10_IRQHandler(void) {
    if (EXTI_GetITStatus(0x8000UL) != RESET) {
        EXTI_ClrITPendBit(0x8000UL);
        ff_exti15_flag = 1;
    }
}

// ADDRESS: MCU 0x080058e8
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

// ADDRESS: MCU 0x080059ac
void ff_swtimer_init(void) {
    ff_uart_noop();
    ff_swtimer_start(&ff_uart4_timer, 20000U);
}
