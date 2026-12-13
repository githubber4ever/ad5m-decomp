#include "klipper_mcu.h"

struct spidev_s;

struct thermocouple_spi {
    struct timer timer;         /* 0x00..0x0B */
    uint32_t rest_time;         /* 0x0C */
    uint32_t min_value;         /* 0x10 */
    uint32_t max_value;         /* 0x14 */
    struct spidev_s *spi;       /* 0x18 */
    uint8_t chip_type;          /* 0x1C */
    uint8_t flags;              /* 0x1D */
};

#define SF_RESCHEDULE 1
#define THERM_PENDING 1

extern void *oid_alloc(uint8_t oid, void *type, uint16_t size);
extern void *oid_lookup(uint8_t oid, void *type);
extern void *oid_next(uint8_t *i, void *type);
extern struct spidev_s *spidev_oid_lookup(uint8_t oid);
extern void spidev_transfer(struct spidev_s *spi, uint8_t receive_data,
                            uint8_t data_len, uint8_t *data);
extern void sched_del_timer(struct timer *t);
extern void sched_add_timer(struct timer *t);
extern void sched_wake_task(struct task_wake *w);
extern uint8_t sched_check_wake(struct task_wake *w);
extern struct task_wake thermocouple_wake;
extern uint8_t thermocouple_fault_state;
extern int16_t ff_pt100_temp_x10;
extern uint16_t ff_sensor_raw;

// ADDRESS: MCU 0x08003f24
// ADDRESS: EBOARD 0x0801386c
uint_fast8_t thermocouple_event(struct timer *t) {
    struct thermocouple_spi *spi = (struct thermocouple_spi *)t;
    sched_wake_task(&thermocouple_wake);
    spi->flags |= THERM_PENDING;
    spi->timer.waketime += spi->rest_time;
    return SF_RESCHEDULE;
}

#ifdef BOARD_EBOARD
extern uint32_t ff_therm_err_code;
#endif

// ADDRESS: MCU 0x08003f48
// ADDRESS: EBOARD 0x08013890
void command_config_thermocouple(uint32_t *args) {
    uint8_t chip_type = args[2];
    if (chip_type > 3) {
#ifdef BOARD_EBOARD
        ff_therm_err_code = 3;
#endif
        sched_shutdown(lookup_static_string_id("Invalid thermocouple chip type"));
    }
    struct thermocouple_spi *spi = oid_alloc(args[0], command_config_thermocouple,
                                             sizeof(*spi));
    spi->timer.func = thermocouple_event;
#ifndef BOARD_EBOARD
    spi->spi = spidev_oid_lookup(args[1]);
#endif
    spi->chip_type = chip_type;
}

// ADDRESS: MCU 0x08003f84
// ADDRESS: EBOARD 0x080138cc
void command_query_thermocouple(uint32_t *args) {
    struct thermocouple_spi *spi = oid_lookup(args[0], command_config_thermocouple);
    thermocouple_fault_state = 0;
    sched_del_timer(&spi->timer);
    spi->timer.waketime = args[1];
    spi->rest_time = args[2];
    if (!spi->rest_time)
        return;
    spi->min_value = args[3];
    spi->max_value = args[4];
    sched_add_timer(&spi->timer);
}

static void thermocouple_respond(struct thermocouple_spi *spi,
                                 uint32_t next_begin_time, uint32_t value,
                                 uint8_t fault, uint8_t oid) {
    (void)spi;
    command_sendf(lookup_encoder("thermocouple_result oid=%c next_clock=%u value=%u fault=%c"),
                  oid, next_begin_time, value, fault);
}

static void thermocouple_handle_max31855(struct thermocouple_spi *spi,
                                         uint32_t next_begin_time, uint8_t oid) {
#ifdef BOARD_EBOARD
    thermocouple_respond(spi, next_begin_time, 0x01400000U, 0, oid);
#else
    thermocouple_respond(spi, next_begin_time, 0, 0, oid);
#endif
}

static void thermocouple_handle_max31856(struct thermocouple_spi *spi,
                                         uint32_t next_begin_time, uint8_t oid) {
#ifdef BOARD_EBOARD
    thermocouple_respond(spi, next_begin_time, 0, 0, oid);
#else
    int32_t v = (int32_t)((double)(int)ff_sensor_raw * 128.0 + 0.5);
    if (v < 0)
        v = 0;
    if (v > 0x3ffff)
        v = 0x3ffff;
    uint32_t value = (((uint32_t)v << 5) | ((uint32_t)v & 1U)) & ~1U;
    thermocouple_respond(spi, next_begin_time, value, 0, oid);
#endif
}

static void thermocouple_handle_max31865(struct thermocouple_spi *spi,
                                         uint32_t next_begin_time, uint8_t oid) {
#ifdef BOARD_EBOARD
    thermocouple_respond(spi, next_begin_time, 0x402cU, 0, oid);
#else
    int16_t temp = ff_pt100_temp_x10 / 10;
    double dt = (double)temp;
    float r = (float)(1.0 + 0.0039083 * dt + (-5.775e-7) * dt * dt);
    int32_t adc = (int32_t)((double)(r / (4.3f / 32768.0f)) + 0.5);
    uint16_t value = (uint16_t)(((adc << 1) | (adc & 1)) & ~1U);
    thermocouple_respond(spi, next_begin_time, value, 0, oid);
#endif
}

static void thermocouple_handle_max6675(struct thermocouple_spi *spi,
                                        uint32_t next_begin_time, uint8_t oid) {
    uint8_t msg[2] = { 0, 0 };
    spidev_transfer(spi->spi, 1, sizeof(msg), msg);
    uint16_t value = ((uint16_t)msg[0] << 8) | msg[1];
    thermocouple_respond(spi, next_begin_time, value, 0, oid);
    if (value & 0x04)
        sched_try_shutdown(lookup_static_string_id("Thermocouple reader fault"));
}

// ADDRESS: MCU 0x08003fc8
// ADDRESS: EBOARD 0x0801390c
void thermocouple_task(void) {
    if (!sched_check_wake(&thermocouple_wake))
        return;
    uint8_t oid = 0xff;
    struct thermocouple_spi *spi;
    while ((spi = oid_next(&oid, command_config_thermocouple)) != 0) {
        if (!(spi->flags & THERM_PENDING))
            continue;
        irq_disable();
        uint32_t next_begin_time = spi->timer.waketime;
        spi->flags &= ~THERM_PENDING;
        irq_enable();

        switch (spi->chip_type) {
        case 0:
            thermocouple_handle_max31855(spi, next_begin_time, oid);
            break;
        case 1:
            thermocouple_handle_max31856(spi, next_begin_time, oid);
            break;
        case 2:
            thermocouple_handle_max31865(spi, next_begin_time, oid);
            break;
        case 3:
            thermocouple_handle_max6675(spi, next_begin_time, oid);
            break;
        }
    }
}
