#include <stddef.h>
#include "klipper_mcu.h"

#define container_of(ptr, type, member) \
    ((type *)((char *)(ptr) - offsetof(type, member)))

enum {
    SF_DONE = 0,
    SF_RESCHEDULE = 1,
};

enum {
    SA_PENDING = 1 << 2,
};

enum {
    SA_CHIP_A1333 = 0,
    SA_CHIP_AS5047D = 1,
    SA_CHIP_TLE5012B = 2,
    SA_CHIP_MAX = 3,
};

struct gpio_out {
    void *regs;
    uint32_t bit;
};

struct spidev_s;

struct spi_angle {
    struct timer timer;
    uint32_t rest_ticks;
    struct spidev_s *spi;
    uint16_t sequence;
    uint8_t flags, type, data_count, time_shift, overflow;
    uint8_t data[49];
};

static struct task_wake spi_angle_wake;

extern void *oid_lookup(uint8_t oid, void *type);
extern void *oid_alloc(uint8_t oid, void *type, uint16_t size);
extern struct spidev_s *spidev_oid_lookup(uint8_t oid);
extern uint_fast8_t spidev_have_cs_pin(struct spidev_s *spi);
extern struct gpio_out spidev_get_cs_pin(struct spidev_s *spi);
extern void spidev_transfer(struct spidev_s *spi, uint8_t receive_data,
                            uint8_t data_len, uint8_t *data);
extern void gpio_out_write(struct gpio_out g, uint32_t val);
extern void sched_del_timer(struct timer *t);
extern void sched_add_timer(struct timer *t);
extern void sched_wake_task(struct task_wake *w);
extern uint32_t timer_from_us(uint32_t us);
extern void irq_wait(void);

static uint_fast8_t spi_angle_event(struct timer *timer);

// ADDRESS: MCU 0x08003188
// ADDRESS: EBOARD 0x08012ad0
void command_config_spi_angle(uint32_t *args) {
    uint8_t type = args[2];
    if (type >= SA_CHIP_MAX) {
        ff_shutdown_code = 20;
        sched_shutdown(lookup_static_string_id("Invalid spi_angle chip type"));
    }
    struct spi_angle *sa = oid_alloc(args[0], command_config_spi_angle,
                                     sizeof(*sa));
    sa->timer.func = spi_angle_event;
    sa->spi = spidev_oid_lookup(args[1]);
    if (!spidev_have_cs_pin(sa->spi)) {
        ff_shutdown_code = 21;
        sched_shutdown(lookup_static_string_id("angle sensor requires cs pin"));
    }
    sa->type = type;
}

// ADDRESS: MCU 0x080031e8
// ADDRESS: EBOARD 0x08012b30
static uint_fast8_t spi_angle_event(struct timer *timer) {
    struct spi_angle *sa = container_of(timer, struct spi_angle, timer);
    if (sa->flags & SA_PENDING)
        sa->overflow++;
    else
        sa->flags |= SA_PENDING;
    sched_wake_task(&spi_angle_wake);
    timer->waketime += sa->rest_ticks;
    return SF_RESCHEDULE;
}

static void spi_angle_report(struct spi_angle *sa, uint8_t oid) {
    command_sendf(lookup_encoder("spi_angle_data oid=%c sequence=%hu data=%*s"),
                  oid, sa->sequence, sa->data_count, sa->data);
    sa->data_count = 0;
    sa->sequence++;
}

// ADDRESS: MCU 0x08003218
// ADDRESS: EBOARD 0x08012b60
void command_query_spi_angle(uint32_t *args) {
    uint8_t oid = args[0];
    struct spi_angle *sa = oid_lookup(oid, command_config_spi_angle);
    sched_del_timer(&sa->timer);
    sa->flags = 0;
    if (!args[2]) {
        if (sa->data_count)
            spi_angle_report(sa, oid);
        command_sendf(lookup_encoder("spi_angle_end oid=%c sequence=%hu"),
                      oid, sa->sequence);
        return;
    }
    sa->timer.waketime = args[1];
    sa->rest_ticks = args[2];
    sa->data_count = 0;
    sa->time_shift = args[3];
    sa->sequence = 0;
    sched_add_timer(&sa->timer);
}

// ADDRESS: MCU 0x08003298
// ADDRESS: EBOARD 0x08012be0
void command_spi_angle_transfer(uint32_t *args) {
    uint8_t oid = args[0];
    struct spi_angle *sa = oid_lookup(oid, command_config_spi_angle);
    uint8_t data_len = args[1];
    uint8_t *data = command_decode_ptr(args[2]);
    uint_fast8_t type = sa->type;

    uint32_t clock;
    if (type == SA_CHIP_TLE5012B) {
        struct gpio_out cs = spidev_get_cs_pin(sa->spi);
        gpio_out_write(cs, 0);
        uint32_t end = timer_read_time() + timer_from_us(1);
        while (!timer_is_before(end, timer_read_time()))
            irq_wait();
        irq_disable();
        gpio_out_write(cs, 1);
        clock = timer_read_time();
        irq_enable();
        spidev_transfer(sa->spi, 1, data_len, data);
    } else {
        uint32_t time1 = timer_read_time();
        spidev_transfer(sa->spi, 1, data_len, data);
        uint32_t time2 = timer_read_time();
        if (time2 - time1 > timer_from_us(50))
            data_len = 0;
        clock = (type == SA_CHIP_AS5047D) ? time2 : time1;
    }
    command_sendf(
        lookup_encoder("spi_angle_transfer_response oid=%c clock=%u response=%*s"),
        oid, clock, data_len, data);
}
