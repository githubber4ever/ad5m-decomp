#include "klipper_mcu.h"

struct sched_state {
    struct timer *timer_list;
    struct timer *last_insert;
    int8_t tasks_status;
    uint8_t shutdown_status;
    uint8_t shutdown_reason;
};

#define SF_DONE 0
#define SF_RESCHEDULE 1

extern struct sched_state SchedStatus;
extern uint32_t shutdown_jmp_buf[16];
extern struct timer deleted_timer;
extern struct timer periodic_timer;
extern struct timer sentinel_timer;
extern uint32_t timer_from_us(uint32_t us);
extern uint_fast8_t stepper_event(struct timer *t);
extern int setjmp(void *env) __attribute__((returns_twice));
extern void irq_poll(void);
extern void irq_wait(void);
extern void run_init_funcs(void);
extern void run_shutdown_funcs(void);
extern void run_task_funcs(void);
extern void stats_update(uint32_t start, uint32_t cur);
extern void usart_init_extra(void);
extern void init_fn_1(void);
extern void init_fn_2(void);
extern void init_fn_3(void);
extern void init_fn_4(void);
extern void init_fn_5(void);
extern void watchdog_reset(void);
extern uint8_t ff_boot_buf[4];
extern uint32_t last_stats_time;

uint_fast8_t deleted_event(struct timer *t) {
    (void)t;
    return 0;
}

#define barrier()   __atomic_signal_fence(__ATOMIC_SEQ_CST)
#define likely(x)   __builtin_expect(!!(x), 1)
#define unlikely(x) __builtin_expect(!!(x), 0)
#define WRITE_ONCE(x, v) (*(volatile typeof(x) *)&(x) = (v))

// ADDRESS: MCU 0x08002adc
void sched_del_timer(struct timer *del) {
    uint32_t flag = irq_save();
    if (SchedStatus.timer_list == del) {
        deleted_timer.waketime = del->waketime;
        barrier();
        deleted_timer.next = del->next;
        SchedStatus.timer_list = &deleted_timer;
    } else {
        struct timer *pos;
        for (pos = SchedStatus.timer_list; pos->next; pos = pos->next) {
            if (pos->next == del) {
                pos->next = del->next;
                break;
            }
        }
    }
    if (SchedStatus.last_insert == del)
        SchedStatus.last_insert = &periodic_timer;
    irq_restore(flag);
}

void sched_wake_tasks(void) {
    SchedStatus.tasks_status = 0;
}

uint8_t sched_tasks_busy(void) {
    return SchedStatus.tasks_status >= 0;
}

// ADDRESS: MCU 0x08002bf4
void sched_wake_task(struct task_wake *w) {
    SchedStatus.tasks_status = 0;
    barrier();
    w->wake = 1;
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

// ADDRESS: MCU 0x08002cac
void sched_add_timer(struct timer *add) {
    uint32_t waketime = add->waketime;
    uint32_t flag = irq_save();
    struct timer *tl = SchedStatus.timer_list;
    if (unlikely(timer_is_before(waketime, tl->waketime))) {
        if (unlikely(timer_is_before(waketime, timer_read_time())))
            sched_try_shutdown(lookup_static_string_id("Timer too close"));
        WRITE_ONCE(SchedStatus.timer_list, &deleted_timer);
        if (tl == &deleted_timer)
            tl = tl->next;
        add->next = tl;
        deleted_timer.waketime = waketime;
        deleted_timer.next = add;
        timer_kick();
    } else {
        struct timer *pos = tl;
        for (;;) {
            struct timer *pn = pos->next;
            if (timer_is_before(waketime, pn->waketime)) {
                add->next = pn;
                pos->next = add;
                break;
            }
            pos = pn;
        }
    }
    irq_restore(flag);
}
