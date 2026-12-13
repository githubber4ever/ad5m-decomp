#include "klipper_mcu.h"

struct sched_state {
    struct timer *timer_list;
    struct timer *last_insert;
    int8_t tasks_status;
    uint8_t shutdown_status;
    uint8_t shutdown_reason;
};

extern struct sched_state SchedStatus;
extern uint32_t shutdown_jmp_buf[16];

uint_fast8_t deleted_event(struct timer *t) {
    (void)t;
    return 0;
}

void sched_wake_tasks(void) {
    SchedStatus.tasks_status = 0;
}

uint8_t sched_tasks_busy(void) {
    return SchedStatus.tasks_status >= 0;
}

uint8_t sched_is_shutdown(void) {
    return !!SchedStatus.shutdown_status;
}

void sched_report_shutdown(void) {
    command_sendf(lookup_encoder("is_shutdown static_string_id=%hu"),
                  SchedStatus.shutdown_reason);
}

void sched_shutdown(uint8_t reason) {
    irq_disable();
    longjmp(shutdown_jmp_buf, reason);
}

uint_fast8_t sentinel_event(struct timer *t) {
    (void)t;
    sched_shutdown(lookup_static_string_id("sentinel timer called"));
}

void sched_clear_shutdown(void) {
    if (!SchedStatus.shutdown_status) {
        ff_shutdown_code = 22;
        sched_shutdown(lookup_static_string_id("Shutdown cleared when not shutdown"));
    }
    if (SchedStatus.shutdown_status == 2)
        return;
    SchedStatus.shutdown_status = 0;
}

void sched_try_shutdown(uint8_t reason) {
    if (!SchedStatus.shutdown_status)
        sched_shutdown(reason);
}
