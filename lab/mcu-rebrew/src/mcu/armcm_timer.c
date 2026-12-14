#include "n32g45x_regs.h"
#include "klipper_mcu.h"

/* Attribution: timer_* helpers are first-party FUNCTION rows.
 * SysTick_Handler and crc16_ccitt below are LIBRARY rows
 * (Klipper v0.11.0 per lab/mcu-rebrew/rebrew-functions.toml),
 * not first-party code. Comment only; bodies unchanged. */
extern uint32_t timer_repeat_until;

// ADDRESS: MCU 0x08006a20
// ADDRESS: EBOARD 0x08015c48
void *dynalloc_end(void) {
    return (void *)0x2001f800UL;
}

// ADDRESS: MCU 0x08006a48
// ADDRESS: EBOARD 0x08015c70
void irq_wait(void) {
}

// ADDRESS: MCU 0x08006aac
// ADDRESS: EBOARD 0x08015cd4
uint32_t timer_from_us(uint32_t us) {
    return us * 144U;
}

// ADDRESS: MCU 0x08006ab4
// ADDRESS: EBOARD 0x08015cdc
uint8_t timer_is_before(uint32_t time1, uint32_t time2) {
    return (int32_t)(time1 - time2) < 0;
}

// ADDRESS: MCU 0x08006abc
// ADDRESS: EBOARD 0x08015ce4
uint32_t timer_read_time(void) {
    return DWT->CYCCNT;
}

// ADDRESS: MCU 0x08006ac8
// ADDRESS: EBOARD 0x08015cf0
void timer_kick(void) {
    SCS->SYST_LOAD = 0;
    SCS->SYST_VAL = 0;
    SCB->ICSR = (1UL << 26);
}

// ADDRESS: MCU 0x08006ae0
// ADDRESS: EBOARD 0x08015d08
void timer_init_noop(void) {
}

extern uint32_t sched_timer_dispatch(void);
extern uint8_t sched_tasks_busy(void);
extern void sched_try_shutdown(uint8_t reason);

// ADDRESS: MCU 0x08006b40
// ADDRESS: EBOARD 0x08015d60
void SysTick_Handler(void) {
    irq_disable();
    uint32_t tru = timer_repeat_until;
    uint32_t diff;
    for (;;) {
        uint32_t next = sched_timer_dispatch();
        uint32_t now = DWT->CYCCNT;
        diff = next - now;
        if ((int32_t)diff > 288)
            break;
        if (__builtin_expect((int32_t)(tru - now) < 0, 0)) {
            if (__builtin_expect((int32_t)diff < -144000, 0))
                sched_try_shutdown(lookup_static_string_id("Rescheduled timer in the past"));
            if (sched_tasks_busy()) {
                timer_repeat_until = now + 14400;
                diff = 720;
                break;
            }
            tru = now + 72000;
            timer_repeat_until = tru;
        }
        irq_enable();
        while (__builtin_expect((int32_t)diff > 0, 0))
            diff = next - DWT->CYCCNT;
        irq_disable();
    }
    SCS->SYST_LOAD = diff;
    SCS->SYST_VAL = 0;
    SCS->SYST_LOAD = 0;
    irq_enable();
}

// ADDRESS: MCU 0x08006bf8
// ADDRESS: EBOARD 0x08015e18
void timer_reset(void) {
    uint32_t cur = DWT->CYCCNT;
    irq_disable();
    if ((int32_t)(timer_repeat_until - cur) < 0)
        timer_repeat_until = cur;
    irq_enable();
}

// ADDRESS: MCU 0x08006c20
// ADDRESS: EBOARD 0x08015e40
uint16_t crc16_ccitt(uint8_t *buf, uint_fast8_t len) {
    uint16_t crc = 0xffff;
    while (len--) {
        uint8_t data = *buf++;
        data ^= crc & 0xff;
        data ^= data << 4;
        crc = ((((uint16_t)data << 8) | (crc >> 8)) ^ (uint8_t)(data >> 4) ^ ((uint16_t)data << 3));
    }
    return crc;
}
