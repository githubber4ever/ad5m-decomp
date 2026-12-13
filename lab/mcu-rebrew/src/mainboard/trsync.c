#include "klipper_mcu.h"

struct trsync {
    struct timer report_time;
    struct timer expire_time;
    void *trigger_list;
    uint32_t report_ticks;
    uint8_t flags;
    uint8_t trigger_reason;
    uint8_t expire_reason;
};

extern void *oid_lookup(uint8_t oid, void *type);
extern void command_config_trsync(uint32_t *args);
extern void sched_del_timer(struct timer *t);
extern void sched_add_timer(struct timer *t);

void command_trsync_set_timeout(uint32_t *args) {
    struct trsync *ts = oid_lookup(args[0], command_config_trsync);
    irq_disable();
    if (ts->flags & 1) {
        sched_del_timer(&ts->expire_time);
        ts->expire_time.waketime = args[1];
        sched_add_timer(&ts->expire_time);
    }
    irq_enable();
}
