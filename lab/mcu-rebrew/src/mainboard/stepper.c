#include "klipper_mcu.h"

struct trsync;
struct trsync_signal {
    void *next;
    void (*func)(struct trsync_signal *tss, uint8_t reason);
};

struct stepper {
    struct timer time;          /* 0x00..0x0B */
    uint32_t interval;          /* 0x0C */
    int16_t add;                /* 0x10 */
    uint16_t pad0;              /* 0x12 */
    uint32_t count;             /* 0x14 */
    uint32_t next_step_time;    /* 0x18 */
    uint32_t step_pulse_ticks;  /* 0x1C */
    uint8_t step_pin[8];        /* 0x20..0x27 */
    uint8_t dir_pin[8];         /* 0x28..0x2F */
    uint32_t position;          /* 0x30 */
    uint8_t mq[8];              /* 0x34..0x3B */
    struct trsync_signal stop_signal; /* 0x3C..0x43 */
    uint8_t flags;              /* 0x44 */
};

#define SF_NEXT_DIR  (1 << 1)

extern void *oid_lookup(uint8_t oid, void *type);
extern void command_config_stepper(uint32_t *args);
extern struct trsync *trsync_oid_lookup(uint8_t oid);
extern void trsync_add_signal(struct trsync *ts, struct trsync_signal *tss,
                              void (*func)(struct trsync_signal *, uint8_t));
extern void stepper_stop(struct trsync_signal *tss, uint8_t reason);

void command_set_next_step_dir(uint32_t *args) {
    struct stepper *s = oid_lookup(args[0], command_config_stepper);
    uint8_t nextdir = args[1] ? SF_NEXT_DIR : 0;
    irq_disable();
    s->flags = (s->flags & ~SF_NEXT_DIR) | nextdir;
    irq_enable();
}

void command_stepper_stop_on_trigger(uint32_t *args) {
    struct stepper *s = oid_lookup(args[0], command_config_stepper);
    struct trsync *ts = trsync_oid_lookup(args[1]);
    trsync_add_signal(ts, &s->stop_signal, stepper_stop);
}
