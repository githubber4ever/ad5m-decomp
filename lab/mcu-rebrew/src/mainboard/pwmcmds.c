#include "klipper_mcu.h"

extern void gpio_pwm_setup(uint8_t pin, uint32_t cycle_time, uint8_t val);

void command_set_pwm_out(uint32_t *args) {
    gpio_pwm_setup(args[0], args[1], args[2]);
}
