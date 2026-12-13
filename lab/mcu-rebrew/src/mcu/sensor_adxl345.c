#include <stddef.h>
#include "klipper_mcu.h"

#define container_of(ptr, type, member) \
    ((type *)((char *)(ptr) - offsetof(type, member)))

#define ARRAY_SIZE(a) (sizeof(a) / sizeof((a)[0]))

#define AR_POWER_CTL   0x2D
#define AR_DATAX0      0x32
#define AR_FIFO_STATUS 0x39
#define AM_READ        0x80
#define AM_MULTI       0x40

#define BYTES_PER_SAMPLE 5

enum {
    SF_DONE = 0,
    SF_RESCHEDULE = 1,
};

enum {
    AX_HAVE_START = 1 << 0,
    AX_RUNNING    = 1 << 1,
    AX_PENDING    = 1 << 2,
};

struct spidev_s;

struct adxl345 {
    struct timer timer;
    uint32_t rest_ticks;
    struct spidev_s *spi;
    uint16_t sequence, limit_count;
    uint8_t flags, data_count;
    uint8_t data[50];
};

static struct task_wake adxl345_wake;

extern void *oid_lookup(uint8_t oid, void *type);
extern void *oid_alloc(uint8_t oid, void *type, uint16_t size);
extern void *oid_next(uint8_t *i, void *type);
extern struct spidev_s *spidev_oid_lookup(uint8_t oid);
extern void spidev_transfer(struct spidev_s *spi, uint8_t receive_data,
                            uint8_t data_len, uint8_t *data);
extern void sched_del_timer(struct timer *t);
extern void sched_add_timer(struct timer *t);
extern void sched_wake_task(struct task_wake *w);
extern uint8_t sched_check_wake(struct task_wake *w);

static uint_fast8_t adxl345_event(struct timer *timer);

// ADDRESS: MCU 0x08002e30
// ADDRESS: EBOARD 0x08012778
void command_config_adxl345(uint32_t *args) {
    struct adxl345 *ax = oid_alloc(args[0], command_config_adxl345, sizeof(*ax));
    ax->timer.func = adxl345_event;
    ax->spi = spidev_oid_lookup(args[1]);
}

// ADDRESS: MCU 0x08002e58
// ADDRESS: EBOARD 0x080127a0
static uint_fast8_t adxl345_event(struct timer *timer) {
    struct adxl345 *ax = container_of(timer, struct adxl345, timer);
    ax->flags |= AX_PENDING;
    sched_wake_task(&adxl345_wake);
    return SF_DONE;
}

static inline void adxl345_report(struct adxl345 *ax, uint8_t oid) {
    command_sendf(lookup_encoder("adxl345_data oid=%c sequence=%hu data=%*s"),
                  oid, ax->sequence, ax->data_count, ax->data);
    ax->data_count = 0;
    ax->sequence++;
}

static inline void adxl345_status(struct adxl345 *ax, uint_fast8_t oid,
                                  uint32_t time1, uint32_t time2,
                                  uint_fast8_t fifo) {
    command_sendf(
        lookup_encoder("adxl345_status oid=%c clock=%u query_ticks=%u"
                       " next_sequence=%hu buffered=%c fifo=%c limit_count=%hu"),
        oid, time1, time2 - time1, ax->sequence, ax->data_count, fifo,
        ax->limit_count);
}

static inline void adxl345_reschedule_timer(struct adxl345 *ax) {
    irq_disable();
    ax->timer.waketime = timer_read_time() + ax->rest_ticks;
    sched_add_timer(&ax->timer);
    irq_enable();
}

// ADDRESS: MCU 0x08002e74
// ADDRESS: EBOARD 0x080127bc
static void adxl345_query(struct adxl345 *ax, uint8_t oid) {
    uint8_t msg[9] = { AR_DATAX0 | AM_READ | AM_MULTI, 0, 0, 0, 0, 0, 0, 0, 0 };
    spidev_transfer(ax->spi, 1, sizeof(msg), msg);

    uint_fast8_t x_high = msg[2], y_high = msg[4], z_high = msg[6];
    uint_fast8_t fifo_ctl = msg[7];
    uint_fast8_t fifo_status = msg[8] & ~0x80;

    uint8_t *d = &ax->data[ax->data_count];
    if (((x_high & 0xf0) == 0 || (x_high & 0xf0) == 0xf0) &&
        ((y_high & 0xf0) == 0 || (y_high & 0xf0) == 0xf0) &&
        ((z_high & 0xf0) == 0 || (z_high & 0xf0) == 0xf0) &&
        fifo_ctl == 0x90 && fifo_status <= 32) {
        d[0] = msg[1];
        d[1] = msg[3];
        d[2] = msg[5];
        d[3] = (x_high & 0x1f) | (z_high << 5);
        d[4] = (y_high & 0x1f) | ((z_high << 2) & 0x60);
    } else {
        d[0] = d[1] = d[2] = d[3] = d[4] = 0xff;
        fifo_status = 0;
    }
    ax->data_count += BYTES_PER_SAMPLE;
    if (ax->data_count + BYTES_PER_SAMPLE > ARRAY_SIZE(ax->data))
        adxl345_report(ax, oid);

    if (fifo_status >= 31)
        ax->limit_count++;
    if (fifo_status > 1 && fifo_status <= 32) {
        sched_wake_task(&adxl345_wake);
    } else if (ax->flags & AX_RUNNING) {
        sched_del_timer(&ax->timer);
        ax->flags &= ~AX_PENDING;
        adxl345_reschedule_timer(ax);
    }
}

static inline void adxl345_start(struct adxl345 *ax, uint32_t *args) {
    sched_del_timer(&ax->timer);
    ax->timer.waketime = args[1];
    ax->rest_ticks = args[2];
    ax->sequence = ax->limit_count = 0;
    ax->flags = AX_HAVE_START;
    ax->data_count = 0;
    sched_add_timer(&ax->timer);
}

static inline void adxl345_stop(struct adxl345 *ax, uint8_t oid) {
    sched_del_timer(&ax->timer);
    ax->flags = 0;
    uint8_t msg[2] = { AR_POWER_CTL, 0 };
    uint32_t time1 = timer_read_time();
    spidev_transfer(ax->spi, 0, sizeof(msg), msg);
    uint32_t time2 = timer_read_time();
    for (int i = 0; i < 33; i++) {
        msg[0] = AR_FIFO_STATUS | AM_READ;
        msg[1] = 0;
        spidev_transfer(ax->spi, 1, sizeof(msg), msg);
        uint_fast8_t fifo_status = msg[1] & ~0x80;
        if (!fifo_status)
            break;
        if (fifo_status <= 32)
            adxl345_query(ax, oid);
    }
    if (ax->data_count)
        adxl345_report(ax, oid);
    adxl345_status(ax, oid, time1, time2, msg[1]);
}

// ADDRESS: MCU 0x08002fac
// ADDRESS: EBOARD 0x080128f4
void command_query_adxl345(uint32_t *args) {
    struct adxl345 *ax = oid_lookup(args[0], command_config_adxl345);
    if (!args[2]) {
        adxl345_stop(ax, args[0]);
        return;
    }
    adxl345_start(ax, args);
}

// ADDRESS: MCU 0x080030a0
// ADDRESS: EBOARD 0x080129e8
void command_query_adxl345_status(uint32_t *args) {
    struct adxl345 *ax = oid_lookup(args[0], command_config_adxl345);
    uint8_t msg[2] = { AR_FIFO_STATUS | AM_READ, 0 };
    uint32_t time1 = timer_read_time();
    spidev_transfer(ax->spi, 1, sizeof(msg), msg);
    uint32_t time2 = timer_read_time();
    adxl345_status(ax, args[0], time1, time2, msg[1]);
}

// ADDRESS: MCU 0x08003100
// ADDRESS: EBOARD 0x08012a48
void adxl345_task(void) {
    if (!sched_check_wake(&adxl345_wake))
        return;
    uint8_t oid = 0xff;
    struct adxl345 *ax;
    while ((ax = oid_next(&oid, command_config_adxl345)) != NULL) {
        uint_fast8_t flags = ax->flags;
        if (!(flags & AX_PENDING))
            continue;
        if (flags & AX_HAVE_START) {
            sched_del_timer(&ax->timer);
            ax->flags = AX_RUNNING;
            uint8_t msg[2] = { AR_POWER_CTL, 0x08 };
            spidev_transfer(ax->spi, 0, sizeof(msg), msg);
            adxl345_reschedule_timer(ax);
        } else {
            adxl345_query(ax, oid);
        }
    }
}
