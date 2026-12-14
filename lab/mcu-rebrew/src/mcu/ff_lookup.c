#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "klipper_mcu.h"

/* Generated compile_time_request.c equivalents (upstream
 * buildcommand.py output, not hand-written Klipper): ctr_run_*
 * dispatchers + lookup_static_string_id/lookup_encoder strcmp
 * chains over DECL_STATIC_STR/_DECL_ENCODER tables. Rows bound
 * here are kind="FUNCTION" in rebrew-functions.toml (MCU and
 * EBOARD); do not retag LIBRARY -- no upstream .c defines these
 * symbols (upstream declares ctr_lookup_* externs). */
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

extern void *oid_next(uint8_t *i, void *type);
extern void command_config_trsync(uint32_t *args);
extern void sched_del_timer(struct timer *t);

extern void move_alloc_init(void);
extern void gpiocmds_init(void);
extern void timer_init(void);
extern void serial_init(void);

extern void sendf_shutdown(void);
extern void move_free_init(void);
extern void digital_out_shutdown(void);
extern void stepper_shutdown(void);
extern void analog_in_shutdown(void);
extern void spidev_shutdown(void);
extern void pwm_shutdown(void);
extern void lcd_st7920_shutdown(void);
extern void hd44780_shutdown(void);
extern void tmcuart_shutdown(void);
extern void clear_active_irq(void);
extern void timer_init_noop(void);

extern void irq_wait(void);
extern void trsync_task(void);
extern void analog_in_task(void);
extern void tmcuart_task(void);
extern void adxl345_task(void);
extern void buttons_task(void);
extern void thermocouple_task(void);
extern void counter_task(void);
extern void timer_reset(void);
extern void console_task(void);

extern const struct command_encoder encoder_starting;
extern const struct command_encoder encoder_is_shutdown;
extern const struct command_encoder encoder_shutdown;
extern const struct command_encoder encoder_identify_response;
extern const struct command_encoder encoder_stats;
extern const struct command_encoder encoder_uptime;
extern const struct command_encoder encoder_clock;
extern const struct command_encoder encoder_config;
extern const struct command_encoder encoder_pong;
extern const struct command_encoder encoder_debug_result;
extern const struct command_encoder encoder_stepper_position;
extern const struct command_encoder encoder_endstop_state;
extern const struct command_encoder encoder_trsync_state;
extern const struct command_encoder encoder_analog_in_state;
extern const struct command_encoder encoder_spi_transfer_response;
extern const struct command_encoder encoder_thermocouple_result;
extern const struct command_encoder encoder_i2c_read_response;
extern const struct command_encoder encoder_adxl345_status;
extern const struct command_encoder encoder_adxl345_data;
extern const struct command_encoder encoder_spi_angle_transfer_response;
extern const struct command_encoder encoder_spi_angle_end;
extern const struct command_encoder encoder_spi_angle_data;
extern const struct command_encoder encoder_mpu9250_status;
extern const struct command_encoder encoder_mpu9250_data;
extern const struct command_encoder encoder_buttons_state;
extern const struct command_encoder encoder_tmcuart_response;
extern const struct command_encoder encoder_neopixel_result;
extern const struct command_encoder encoder_counter_state;

// ADDRESS: MCU 0x08004870
// ADDRESS: EBOARD 0x080140fc
void trsync_shutdown(void) {
    uint8_t i = 0xff;
    struct trsync *ts;
    while ((ts = oid_next(&i, command_config_trsync)) != NULL) {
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
        ts->flags = 0;
        ts->trigger_reason = 0;
        ts->expire_reason = 0;
    }
}

#ifdef BOARD_EBOARD
extern void watchdog_init(void);
extern void watchdog_reset(void);
#endif

// ADDRESS: MCU 0x080048c8
// ADDRESS: EBOARD 0x08014154
void ctr_run_initfuncs(void) {
    move_alloc_init();
    gpiocmds_init();
#ifdef BOARD_EBOARD
    watchdog_init();
#endif
    timer_init();
    serial_init();
}

// ADDRESS: MCU 0x080048e0
// ADDRESS: EBOARD 0x08014170
void ctr_run_shutdownfuncs(void) {
    sendf_shutdown();
    move_free_init();
    digital_out_shutdown();
    stepper_shutdown();
    trsync_shutdown();
    analog_in_shutdown();
    spidev_shutdown();
    pwm_shutdown();
    lcd_st7920_shutdown();
    hd44780_shutdown();
    tmcuart_shutdown();
    clear_active_irq();
    timer_init_noop();
}

// ADDRESS: MCU 0x0800491c
// ADDRESS: EBOARD 0x080141ac
void ctr_run_taskfuncs(void) {
    irq_wait();
    trsync_task();
    irq_wait();
    analog_in_task();
    irq_wait();
#ifdef BOARD_EBOARD
    thermocouple_task();
    irq_wait();
    adxl345_task();
    irq_wait();
    buttons_task();
    irq_wait();
    tmcuart_task();
    irq_wait();
    counter_task();
    irq_wait();
    watchdog_reset();
    irq_wait();
    timer_reset();
    irq_wait();
    console_task();
    irq_wait();
#else
    thermocouple_task();
    irq_wait();
    adxl345_task();
    irq_wait();
    buttons_task();
    tmcuart_task();
    irq_wait();
    counter_task();
    irq_wait();
    irq_wait();
    timer_reset();
    irq_wait();
    console_task();
    irq_wait();
#endif
}

// ADDRESS: MCU 0x08004970
// ADDRESS: EBOARD 0x08014208
uint8_t lookup_static_string_id(const char *str) {
    if (strcmp(str, "Shutdown cleared when not shutdown") == 0) return 2;
    if (strcmp(str, "Timer too close") == 0) return 3;
    if (strcmp(str, "sentinel timer called") == 0) return 4;
    if (strcmp(str, "Invalid command") == 0) return 5;
    if (strcmp(str, "Message encode error") == 0) return 6;
    if (strcmp(str, "Command parser error") == 0) return 7;
    if (strcmp(str, "Command request") == 0) return 8;
    if (strcmp(str, "config_reset only available when shutdown") == 0) return 9;
    if (strcmp(str, "oids already allocated") == 0) return 10;
    if (strcmp(str, "Can't assign oid") == 0) return 11;
    if (strcmp(str, "Invalid oid type") == 0) return 12;
    if (strcmp(str, "Already finalized") == 0) return 13;
    if (strcmp(str, "Invalid move request size") == 0) return 14;
    if (strcmp(str, "Move queue overflow") == 0) return 15;
    if (strcmp(str, "alloc_chunks failed") == 0) return 16;
    if (strcmp(str, "alloc_chunk failed") == 0) return 17;
    if (strcmp(str, "update_digital_out not valid with active queue") == 0) return 18;
    if (strcmp(str, "Scheduled digital out event will exceed max_duration") == 0) return 19;
    if (strcmp(str, "Can not set soft pwm cycle ticks while updates pending") == 0) return 20;
    if (strcmp(str, "Missed scheduling of next digital out event") == 0) return 21;
    if (strcmp(str, "Can't reset time when stepper active") == 0) return 22;
    if (strcmp(str, "Invalid count parameter") == 0) return 23;
    if (strcmp(str, "Stepper too far in past") == 0) return 24;
    if (strcmp(str, "Can't add signal that is already active") == 0) return 25;
    if (strcmp(str, "ADC out of range") == 0) return 26;
    if (strcmp(str, "Invalid spi config") == 0) return 27;
    if (strcmp(str, "Thermocouple reader fault") == 0) return 28;
    if (strcmp(str, "Invalid thermocouple chip type") == 0) return 29;
    if (strcmp(str, "i2c_modify_bits: Odd number of bits!") == 0) return 30;
    if (strcmp(str, "Scheduled pwm event will exceed max_duration") == 0) return 31;
    if (strcmp(str, "Missed scheduling of next hard pwm event") == 0) return 32;
    if (strcmp(str, "angle sensor requires cs pin") == 0) return 33;
    if (strcmp(str, "Invalid spi_angle chip type") == 0) return 34;
    if (strcmp(str, "Invalid buttons retransmit count") == 0) return 35;
    if (strcmp(str, "Set button past maximum button count") == 0) return 36;
    if (strcmp(str, "Max of 8 buttons") == 0) return 37;
    if (strcmp(str, "tmcuart data too large") == 0) return 38;
    if (strcmp(str, "Invalid neopixel update command") == 0) return 39;
    if (strcmp(str, "Invalid neopixel data_size") == 0) return 40;
    if (strcmp(str, "Not a valid input pin") == 0) return 41;
    if (strcmp(str, "Not an output pin") == 0) return 42;
    if (strcmp(str, "Rescheduled timer in the past") == 0) return 43;
    if (strcmp(str, "Not a valid ADC pin") == 0) return 44;
    if (strcmp(str, "Failed to send i2c addr") == 0) return 45;
    if (strcmp(str, "i2c timeout") == 0) return 46;
    if (strcmp(str, "Unsupported i2c bus") == 0) return 47;
    if (strcmp(str, "Invalid spi bus") == 0) return 48;
    if (strcmp(str, "Invalid PWM channel") == 0) return 49;
    if (strcmp(str, "PWM already programmed at different speed") == 0) return 50;
    if (strcmp(str, "Not a valid PWM pin") == 0) return 51;
    return 0xff;
}

// ADDRESS: MCU 0x08004db4
// ADDRESS: EBOARD 0x0801464c
const struct command_encoder *lookup_encoder(const char *fmt) {
    if (strcmp(fmt, "starting") == 0) return &encoder_starting;
    if (strcmp(fmt, "is_shutdown static_string_id=%hu") == 0) return &encoder_is_shutdown;
    if (strcmp(fmt, "shutdown clock=%u static_string_id=%hu") == 0) return &encoder_shutdown;
    if (strcmp(fmt, "identify_response offset=%u data=%.*s") == 0) return &encoder_identify_response;
    if (strcmp(fmt, "stats count=%u sum=%u sumsq=%u") == 0) return &encoder_stats;
    if (strcmp(fmt, "uptime high=%u clock=%u") == 0) return &encoder_uptime;
    if (strcmp(fmt, "clock clock=%u") == 0) return &encoder_clock;
    if (strcmp(fmt, "config is_config=%c crc=%u is_shutdown=%c move_count=%hu") == 0) return &encoder_config;
    if (strcmp(fmt, "pong data=%*s") == 0) return &encoder_pong;
    if (strcmp(fmt, "debug_result val=%u") == 0) return &encoder_debug_result;
    if (strcmp(fmt, "stepper_position oid=%c pos=%i") == 0) return &encoder_stepper_position;
    if (strcmp(fmt, "endstop_state oid=%c homing=%c next_clock=%u pin_value=%c") == 0) return &encoder_endstop_state;
    if (strcmp(fmt, "trsync_state oid=%c can_trigger=%c trigger_reason=%c clock=%u") == 0) return &encoder_trsync_state;
    if (strcmp(fmt, "analog_in_state oid=%c next_clock=%u value=%hu") == 0) return &encoder_analog_in_state;
    if (strcmp(fmt, "spi_transfer_response oid=%c response=%*s") == 0) return &encoder_spi_transfer_response;
    if (strcmp(fmt, "thermocouple_result oid=%c next_clock=%u value=%u fault=%c") == 0) return &encoder_thermocouple_result;
    if (strcmp(fmt, "i2c_read_response oid=%c response=%*s") == 0) return &encoder_i2c_read_response;
    if (strcmp(fmt, "adxl345_status oid=%c clock=%u query_ticks=%u next_sequence=%hu buffered=%c fifo=%c limit_count=%hu") == 0) return &encoder_adxl345_status;
    if (strcmp(fmt, "adxl345_data oid=%c sequence=%hu data=%*s") == 0) return &encoder_adxl345_data;
    if (strcmp(fmt, "spi_angle_transfer_response oid=%c clock=%u response=%*s") == 0) return &encoder_spi_angle_transfer_response;
    if (strcmp(fmt, "spi_angle_end oid=%c sequence=%hu") == 0) return &encoder_spi_angle_end;
    if (strcmp(fmt, "spi_angle_data oid=%c sequence=%hu data=%*s") == 0) return &encoder_spi_angle_data;
    if (strcmp(fmt, "mpu9250_status oid=%c clock=%u query_ticks=%u next_sequence=%hu buffered=%c fifo=%u limit_count=%hu") == 0) return &encoder_mpu9250_status;
    if (strcmp(fmt, "mpu9250_data oid=%c sequence=%hu data=%*s") == 0) return &encoder_mpu9250_data;
    if (strcmp(fmt, "buttons_state oid=%c ack_count=%c state=%*s") == 0) return &encoder_buttons_state;
    if (strcmp(fmt, "tmcuart_response oid=%c read=%*s") == 0) return &encoder_tmcuart_response;
    if (strcmp(fmt, "neopixel_result oid=%c success=%c") == 0) return &encoder_neopixel_result;
    if (strcmp(fmt, "counter_state oid=%c next_clock=%u count=%u count_clock=%u") == 0) return &encoder_counter_state;
    return NULL;
}
