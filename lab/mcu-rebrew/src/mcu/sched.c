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

extern uint32_t shutdown_jmp_buf[16];
extern struct timer deleted_timer;
extern struct timer periodic_timer;
extern struct timer sentinel_timer;

static struct sched_state SchedStatus = {
    .timer_list = &periodic_timer,
    .last_insert = &periodic_timer,
};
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
extern void ff_swtimer_poll(void);
extern uint8_t ff_boot_buf[4];
extern uint32_t last_stats_time;

// ADDRESS: MCU 0x08002aa4
// ADDRESS: EBOARD 0x08012408
uint_fast8_t deleted_event(struct timer *t) {
    (void)t;
    return 0;
}

#define barrier()   __atomic_signal_fence(__ATOMIC_SEQ_CST)
#define likely(x)   __builtin_expect(!!(x), 1)
#define unlikely(x) __builtin_expect(!!(x), 0)
#define WRITE_ONCE(x, v) (*(volatile typeof(x) *)&(x) = (v))

// ADDRESS: MCU 0x08002aa8
// ADDRESS: EBOARD 0x0801240c
uint_fast8_t periodic_event(struct timer *t) {
    (void)t;
    SchedStatus.tasks_status = 0;
    uint32_t next = timer_from_us(100000);
    periodic_timer.waketime += next;
    sentinel_timer.waketime = periodic_timer.waketime + 0x80000000;
    return SF_RESCHEDULE;
}

// ADDRESS: MCU 0x08002adc
// ADDRESS: EBOARD 0x08012440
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

// ADDRESS: MCU 0x08002b2c
// ADDRESS: EBOARD 0x08012490
uint32_t sched_timer_dispatch(void) {
    struct timer *t = SchedStatus.timer_list;
    uint_fast8_t res;
    uint32_t updated_waketime;
    if (likely(!t->func)) {
        res = stepper_event(t);
        updated_waketime = t->waketime;
    } else {
        res = t->func(t);
        updated_waketime = t->waketime;
    }

    uint32_t next_waketime = updated_waketime;
    if (unlikely(res == SF_DONE)) {
        next_waketime = t->next->waketime;
        SchedStatus.timer_list = t->next;
        if (SchedStatus.last_insert == t)
            SchedStatus.last_insert = t->next;
        return next_waketime;
    }

    if (timer_is_before(updated_waketime, t->next->waketime))
        return next_waketime;

    struct timer *pos = SchedStatus.last_insert;
    next_waketime = t->next->waketime;
    SchedStatus.timer_list = t->next;
    if (timer_is_before(updated_waketime, pos->waketime))
        pos = SchedStatus.timer_list;
    for (;;) {
        struct timer *pn = pos->next;
        if (timer_is_before(updated_waketime, pn->waketime)) {
            t->next = pn;
            SchedStatus.last_insert = t;
            WRITE_ONCE(pos->next, t);
            return next_waketime;
        }
        pos = pn;
    }
}

// ADDRESS: MCU 0x08002ba8
// ADDRESS: EBOARD 0x0801250c
void sched_timer_reset(void) {
    SchedStatus.timer_list = &deleted_timer;
    deleted_timer.waketime = periodic_timer.waketime;
    SchedStatus.last_insert = &periodic_timer;
    deleted_timer.next = &periodic_timer;
    periodic_timer.next = &sentinel_timer;
    timer_kick();
}

// ADDRESS: MCU 0x08002bd8
// ADDRESS: EBOARD 0x0801253c
void sched_wake_tasks(void) {
    SchedStatus.tasks_status = 0;
}

// ADDRESS: MCU 0x08002be4
// ADDRESS: EBOARD 0x08012548
uint8_t sched_tasks_busy(void) {
    return SchedStatus.tasks_status >= 0;
}

// ADDRESS: MCU 0x08002bf4
// ADDRESS: EBOARD 0x08012558
void sched_wake_task(struct task_wake *w) {
    SchedStatus.tasks_status = 0;
    barrier();
    w->wake = 1;
}

static inline uint8_t readb(const void *addr) {
    uint8_t v = *(const volatile uint8_t *)addr;
    barrier();
    return v;
}

// ADDRESS: MCU 0x08002c04
// ADDRESS: EBOARD 0x08012568
uint8_t sched_check_wake(struct task_wake *w) {
    if (!readb(&w->wake))
        return 0;
    w->wake = 0;
    return 1;
}

// ADDRESS: MCU 0x08002c14
// ADDRESS: EBOARD 0x08012578
uint8_t sched_is_shutdown(void) {
    return !!SchedStatus.shutdown_status;
}

// ADDRESS: MCU 0x08002c24
// ADDRESS: EBOARD 0x08012588
void sched_report_shutdown(void) {
    command_sendf(lookup_encoder("is_shutdown static_string_id=%hu"),
                  SchedStatus.shutdown_reason);
}

// ADDRESS: MCU 0x08002c40
// ADDRESS: EBOARD 0x080125a4
void sched_shutdown(uint8_t reason) {
    irq_disable();
    longjmp(shutdown_jmp_buf, reason);
}

// ADDRESS: MCU 0x08002c58
// ADDRESS: EBOARD 0x080125bc
uint_fast8_t sentinel_event(struct timer *t) {
    (void)t;
    sched_shutdown(lookup_static_string_id("sentinel timer called"));
    return SF_DONE;
}

// ADDRESS: MCU 0x08002c68
// ADDRESS: EBOARD 0x080125cc
void sched_clear_shutdown(void) {
    if (!SchedStatus.shutdown_status) {
        ff_shutdown_code = 22;
        sched_shutdown(lookup_static_string_id("Shutdown cleared when not shutdown"));
    }
    if (SchedStatus.shutdown_status == 2)
        return;
    SchedStatus.shutdown_status = 0;
}

// ADDRESS: MCU 0x08002c98
// ADDRESS: EBOARD 0x080125fc
void sched_try_shutdown(uint8_t reason) {
    if (!SchedStatus.shutdown_status)
        sched_shutdown(reason);
}

// ADDRESS: MCU 0x08002cac
// ADDRESS: EBOARD 0x08012610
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

static void run_shutdown(int reason) {
    irq_disable();
    uint32_t cur = timer_read_time();
    if (!SchedStatus.shutdown_status)
        SchedStatus.shutdown_reason = reason;
    SchedStatus.shutdown_status = 2;
    sched_timer_reset();
    run_shutdown_funcs();
    SchedStatus.shutdown_status = 1;
    irq_enable();
    command_sendf(lookup_encoder("shutdown clock=%u static_string_id=%hu"),
                  cur, SchedStatus.shutdown_reason);
}

static void run_tasks(void) {
    last_stats_time = timer_read_time();
    for (;;) {
        irq_wait();
        if (SchedStatus.tasks_status != 0) {
            last_stats_time -= timer_read_time();
            irq_disable();
            if (SchedStatus.tasks_status != 0) {
                SchedStatus.tasks_status = -1;
                do {
                    irq_poll();
                } while (SchedStatus.tasks_status != 0);
            }
            irq_enable();
            last_stats_time += timer_read_time();
        }
        SchedStatus.tasks_status = 1;
        run_task_funcs();
        uint32_t cur = timer_read_time();
        stats_update(last_stats_time, cur);
        last_stats_time = cur;
        ff_swtimer_poll();
    }
}

// ADDRESS: MCU 0x08002d28
// ADDRESS: EBOARD 0x0801268c
void sched_main(void) {
    run_init_funcs();
    init_fn_1();
    init_fn_2();
    init_fn_3();
#ifndef BOARD_EBOARD
    init_fn_4();
    init_fn_5();
    ff_boot_buf[0] = 'H';
    ff_boot_buf[1] = '7';
    ff_boot_buf[2] = ' ';
    usart_init_extra();
#endif

    command_sendf(lookup_encoder("starting"));

    irq_disable();
    int ret = setjmp(shutdown_jmp_buf);
    if (ret)
        run_shutdown(ret);
    irq_enable();
    run_tasks();
}

