#include "n32g45x_regs.h"
#include "klipper_mcu.h"

extern uint32_t timer_repeat_until;

void *dynalloc_end(void) {
    return (void *)0x2001f800UL;
}

void irq_wait(void) {
}

uint32_t timer_from_us(uint32_t us) {
    return us * 144U;
}

uint8_t timer_is_before(uint32_t time1, uint32_t time2) {
    return (int32_t)(time1 - time2) < 0;
}

uint32_t timer_read_time(void) {
    return DWT->CYCCNT;
}

void timer_kick(void) {
    SCS->SYST_LOAD = 0;
    SCS->SYST_VAL = 0;
    SCB->ICSR = (1UL << 26);
}

void timer_init_noop(void) {
}

void timer_reset(void) {
    uint32_t cur = DWT->CYCCNT;
    irq_disable();
    if ((int32_t)(timer_repeat_until - cur) < 0)
        timer_repeat_until = cur;
    irq_enable();
}
