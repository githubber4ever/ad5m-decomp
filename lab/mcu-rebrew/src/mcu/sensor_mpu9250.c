#include <stddef.h>
#include "klipper_mcu.h"

#define container_of(ptr, type, member) \
    ((type *)((char *)(ptr) - offsetof(type, member)))

#define AR_FIFO_EN      0x23
#define AR_FIFO_COUNT_H 0x72
#define AR_FIFO         0x74

#define BYTES_PER_SAMPLE 6
#define BYTES_PER_BLOCK  48

enum {
    SF_DONE = 0,
    SF_RESCHEDULE = 1,
};

enum {
    MP_HAVE_START = 1 << 0,
    MP_RUNNING    = 1 << 1,
    MP_PENDING    = 1 << 2,
};

struct i2c_config {
    void *i2c;
    uint8_t addr;
};

struct i2cdev_s {
    struct i2c_config i2c_config;
};

struct mpu9250 {
    struct timer timer;
    uint32_t rest_ticks;
    struct i2cdev_s *i2c;
    uint16_t sequence, limit_count;
    uint8_t flags, data_count;
    uint8_t data[50];
};

static struct task_wake mpu9250_wake;

extern void *oid_lookup(uint8_t oid, void *type);
extern void *oid_alloc(uint8_t oid, void *type, uint16_t size);
extern struct i2cdev_s *i2cdev_oid_lookup(uint8_t oid);
extern void i2c_write(struct i2c_config config, uint8_t write_len,
                      uint8_t *write);
extern void i2c_read(struct i2c_config config, uint8_t reg_len, uint8_t *reg,
                     uint8_t read_len, uint8_t *read);
extern void sched_del_timer(struct timer *t);
extern void sched_add_timer(struct timer *t);
extern void sched_wake_task(struct task_wake *w);

static uint_fast8_t mpu9250_event(struct timer *timer);

// ADDRESS: MCU 0x08003374
// ADDRESS: EBOARD 0x08012cbc
void command_config_mpu9250(uint32_t *args) {
    struct mpu9250 *mp = oid_alloc(args[0], command_config_mpu9250, sizeof(*mp));
    mp->timer.func = mpu9250_event;
    mp->i2c = i2cdev_oid_lookup(args[1]);
}

// ADDRESS: MCU 0x0800339c
// ADDRESS: EBOARD 0x08012ce4
static uint_fast8_t mpu9250_event(struct timer *timer) {
    struct mpu9250 *mp = container_of(timer, struct mpu9250, timer);
    mp->flags |= MP_PENDING;
    sched_wake_task(&mpu9250_wake);
    return SF_DONE;
}

static inline void mpu9250_report(struct mpu9250 *mp, uint8_t oid) {
    command_sendf(lookup_encoder("mpu9250_data oid=%c sequence=%hu data=%*s"),
                  oid, mp->sequence, mp->data_count, mp->data);
    mp->data_count = 0;
    mp->sequence++;
}

static inline void mpu9250_status(struct mpu9250 *mp, uint_fast8_t oid,
                                  uint32_t time1, uint32_t time2,
                                  uint32_t fifo) {
    command_sendf(
        lookup_encoder("mpu9250_status oid=%c clock=%u query_ticks=%u"
                       " next_sequence=%hu buffered=%c fifo=%u limit_count=%hu"),
        oid, time1, time2 - time1, mp->sequence, mp->data_count, fifo,
        mp->limit_count);
}

static inline void mpu9250_reschedule_timer(struct mpu9250 *mp) {
    irq_disable();
    mp->timer.waketime = timer_read_time() + mp->rest_ticks;
    sched_add_timer(&mp->timer);
    irq_enable();
}

static inline uint16_t mpu9250_read_fifo_bytes(struct mpu9250 *mp) {
    uint8_t reg[1] = { AR_FIFO_COUNT_H };
    uint8_t fifo[2];
    i2c_read(mp->i2c->i2c_config, sizeof(reg), reg, sizeof(fifo), fifo);
    uint8_t hi = fifo[0] & 0x1f;
    return (hi << 8) | fifo[1];
}

// ADDRESS: MCU 0x080033b8
// ADDRESS: EBOARD 0x08012d00
void mpu9250_query(struct mpu9250 *mp, uint8_t oid) {
    uint16_t fifo_bytes = mpu9250_read_fifo_bytes(mp);
    if (fifo_bytes >= 512 - BYTES_PER_SAMPLE)
        mp->limit_count++;

    uint8_t reg[1] = { AR_FIFO };
    uint32_t max_bytes = BYTES_PER_BLOCK - mp->data_count;
    uint8_t to_read = fifo_bytes < max_bytes ? (uint8_t)fifo_bytes : (uint8_t)max_bytes;
    to_read = (to_read / BYTES_PER_SAMPLE) * BYTES_PER_SAMPLE;
    if (to_read) {
        i2c_read(mp->i2c->i2c_config, sizeof(reg), reg, to_read,
                 &mp->data[mp->data_count]);
        mp->data_count += to_read;
        if (mp->data_count + BYTES_PER_SAMPLE > BYTES_PER_BLOCK)
            mpu9250_report(mp, oid);
        if (__builtin_expect_with_probability(
                fifo_bytes / BYTES_PER_SAMPLE > to_read / BYTES_PER_SAMPLE,
                1, 0.6)) {
            sched_wake_task(&mpu9250_wake);
            return;
        }
    }
    if (mp->flags & MP_RUNNING) {
        sched_del_timer(&mp->timer);
        mp->flags &= ~MP_PENDING;
        mpu9250_reschedule_timer(mp);
    }
}

static inline void mpu9250_start(struct mpu9250 *mp, uint32_t *args) {
    sched_del_timer(&mp->timer);
    mp->timer.waketime = args[1];
    mp->rest_ticks = args[2];
    mp->sequence = mp->limit_count = 0;
    mp->flags = MP_HAVE_START;
    mp->data_count = 0;
    sched_add_timer(&mp->timer);
}

static inline void mpu9250_stop(struct mpu9250 *mp, uint8_t oid) {
    sched_del_timer(&mp->timer);
    mp->flags = 0;
    uint8_t msg[2] = { AR_FIFO_EN, 0 };
    uint32_t time1 = timer_read_time();
    i2c_write(mp->i2c->i2c_config, sizeof(msg), msg);
    uint32_t time2 = timer_read_time();
    uint16_t fifo_bytes = mpu9250_read_fifo_bytes(mp);
    while (fifo_bytes >= BYTES_PER_SAMPLE) {
        mpu9250_query(mp, oid);
        fifo_bytes = mpu9250_read_fifo_bytes(mp);
    }
    if (mp->data_count)
        mpu9250_report(mp, oid);
    mpu9250_status(mp, oid, time1, time2, 0);
}

/* 0x080034cc / 0x08012e14 (near-match: 284/284 B, reg hoisting diff) */
void command_query_mpu9250(uint32_t *args) {
    struct mpu9250 *mp = oid_lookup(args[0], command_config_mpu9250);
    if (!args[2]) {
        mpu9250_stop(mp, args[0]);
        return;
    }
    mpu9250_start(mp, args);
}

// ADDRESS: MCU 0x080035e8
// ADDRESS: EBOARD 0x08012f30
void command_query_mpu9250_status(uint32_t *args) {
    struct mpu9250 *mp = oid_lookup(args[0], command_config_mpu9250);
    uint32_t time1 = timer_read_time();
    uint8_t reg[1] = { AR_FIFO_COUNT_H };
    uint8_t fifo[2];
    i2c_read(mp->i2c->i2c_config, sizeof(reg), reg, sizeof(fifo), fifo);
    uint32_t time2 = timer_read_time();
    fifo[0] &= 0x1f;
    uint16_t fifo_bytes = (fifo[0] << 8) | fifo[1];
    mpu9250_status(mp, args[0], time1, time2, fifo_bytes / BYTES_PER_SAMPLE);
}
