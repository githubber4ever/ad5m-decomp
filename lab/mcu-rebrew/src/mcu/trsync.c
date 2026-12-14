#include "klipper_mcu.h"
#include <stddef.h>

#define container_of(ptr, type, member) \
    ((type *)((char *)(ptr) - offsetof(type, member)))

struct trsync_signal {
    struct trsync_signal *next;
    void (*func)(struct trsync_signal *tss, uint8_t reason);
};

struct trsync {
    struct timer report_time;
    struct timer expire_time;
    uint32_t report_ticks;
    struct trsync_signal *signals;
    uint8_t flags;
    uint8_t trigger_reason;
    uint8_t expire_reason;
};

enum {
    TSF_CAN_TRIGGER = 1 << 0,
    TSF_REPORT = 1 << 2,
};

#define SF_DONE 0
#define SF_RESCHEDULE 1

extern void *oid_lookup(uint8_t oid, void *type);
extern void *oid_alloc(uint8_t oid, void *type, uint16_t size);
extern void *oid_next(uint8_t *i, void *type);
extern void sched_del_timer(struct timer *t);
extern void sched_add_timer(struct timer *t);
extern void sched_wake_task(struct task_wake *w);
extern uint8_t sched_check_wake(struct task_wake *w);

static struct task_wake trsync_wake;

void command_config_trsync(uint32_t *args);
uint_fast8_t trsync_expire_event(struct timer *t);

// ADDRESS: MCU 0x080045e4
// ADDRESS: EBOARD 0x08013e70
uint_fast8_t trsync_report_event(struct timer *t) {
    struct trsync *ts = container_of(t, struct trsync, report_time);
    ts->flags |= TSF_REPORT;
    sched_wake_task(&trsync_wake);
    ts->report_time.waketime += ts->report_ticks;
    return SF_RESCHEDULE;
}

// ADDRESS: MCU 0x0800460c
// ADDRESS: EBOARD 0x08013e98
void command_config_trsync(uint32_t *args) {
    struct trsync *ts = oid_alloc(args[0], command_config_trsync, sizeof(*ts));
    ts->report_time.func = trsync_report_event;
    ts->expire_time.func = trsync_expire_event;
}

// ADDRESS: MCU 0x08004630
// ADDRESS: EBOARD 0x08013ebc
void __attribute__((noinline)) trsync_do_trigger(struct trsync *ts, uint8_t reason) {
    uint8_t flags = ts->flags;
    if (!(flags & TSF_CAN_TRIGGER))
        return;
    ts->trigger_reason = reason;
    ts->flags = (flags & ~(TSF_CAN_TRIGGER | TSF_REPORT)) | TSF_REPORT;
    while (ts->signals) {
        struct trsync_signal *tss = ts->signals;
        struct trsync_signal *next = tss->next;
        void (*func)(struct trsync_signal *, uint8_t) = tss->func;
        ts->signals = next;
        tss->next = NULL;
        tss->func = NULL;
        func(tss, reason);
    }
    sched_wake_task(&trsync_wake);
}

// ADDRESS: MCU 0x08004678
// ADDRESS: EBOARD 0x08013f04
uint_fast8_t trsync_expire_event(struct timer *t) {
    struct trsync *ts = container_of(t, struct trsync, expire_time);
    trsync_do_trigger(ts, ts->expire_reason);
    return SF_DONE;
}

// ADDRESS: MCU 0x08004688
// ADDRESS: EBOARD 0x08013f14
struct trsync *trsync_oid_lookup(uint8_t oid) {
    return oid_lookup(oid, command_config_trsync);
}

// ADDRESS: MCU 0x08004694
// ADDRESS: EBOARD 0x08013f20
void trsync_add_signal(struct trsync *ts, struct trsync_signal *tss,
                       void (*func)(struct trsync_signal *, uint8_t)) {
    uint32_t flag = irq_save();
    if (tss->func || !func) {
        ff_shutdown_code = 1;
        sched_shutdown(lookup_static_string_id("Can't add signal that is already active"));
    }
    tss->func = func;
    tss->next = ts->signals;
    ts->signals = tss;
    irq_restore(flag);
}

// ADDRESS: MCU 0x080046d0
// ADDRESS: EBOARD 0x08013f5c
void command_trsync_start(uint32_t *args) {
    struct trsync *ts = oid_lookup(args[0], command_config_trsync);
    irq_disable();
    sched_del_timer(&ts->report_time);
    sched_del_timer(&ts->expire_time);
    struct trsync_signal *tss = ts->signals;
    while (tss) {
        struct trsync_signal *next = tss->next;
        tss->next = NULL;
        tss->func = NULL;
        tss = next;
    }
    ts->signals = NULL;
    ts->flags = TSF_CAN_TRIGGER;
    ts->trigger_reason = 0;
    ts->expire_reason = 0;
    ts->report_time.waketime = args[1];
    ts->report_ticks = args[2];
    if (ts->report_ticks)
        sched_add_timer(&ts->report_time);
    ts->expire_reason = args[3];
    irq_enable();
}

// ADDRESS: MCU 0x08004740
// ADDRESS: EBOARD 0x08013fcc
void command_trsync_set_timeout(uint32_t *args) {
    struct trsync *ts = oid_lookup(args[0], command_config_trsync);
    irq_disable();
    if (ts->flags & TSF_CAN_TRIGGER) {
        sched_del_timer(&ts->expire_time);
        ts->expire_time.waketime = args[1];
        sched_add_timer(&ts->expire_time);
    }
    irq_enable();
}

static inline void trsync_report(uint8_t oid, uint8_t can_trigger,
                                 uint8_t trigger_reason, uint32_t clock) {
    command_sendf(lookup_encoder(
        "trsync_state oid=%c can_trigger=%c trigger_reason=%c clock=%u"),
        oid, can_trigger, trigger_reason, clock);
}

// ADDRESS: MCU 0x08004788
// ADDRESS: EBOARD 0x08014014
void command_trsync_trigger(uint32_t *args) {
    uint8_t oid = args[0];
    struct trsync *ts = oid_lookup(oid, command_config_trsync);
    irq_disable();
    trsync_do_trigger(ts, args[1]);
    sched_del_timer(&ts->report_time);
    sched_del_timer(&ts->expire_time);
    uint8_t trigger_reason = ts->trigger_reason;
    ts->flags = 0;
    irq_enable();
    trsync_report(oid, 0, trigger_reason, 0);
}

// ADDRESS: MCU 0x080047e4
// ADDRESS: EBOARD 0x08014070
void trsync_task(void) {
    if (!sched_check_wake(&trsync_wake))
        return;
    uint8_t i;
    struct trsync *ts;
    for (i = 0xff; (ts = oid_next(&i, command_config_trsync)); ) {
        if (!(ts->flags & TSF_REPORT))
            continue;
        uint32_t time = timer_read_time();
        irq_disable();
        uint8_t flags = ts->flags;
        uint8_t trigger_reason = ts->trigger_reason;
        ts->flags = flags & ~TSF_REPORT;
        irq_enable();
        trsync_report(i, flags & TSF_CAN_TRIGGER, trigger_reason, time);
    }
}
