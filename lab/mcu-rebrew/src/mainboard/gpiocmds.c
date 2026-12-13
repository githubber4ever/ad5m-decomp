#include "klipper_mcu.h"

struct gpio_out {
    void *regs;
    uint32_t bit;
};

extern struct gpio_out gpio_out_setup(uint32_t pin, uint32_t val);

void command_set_digital_out(uint32_t *args) {
    gpio_out_setup(args[0], args[1]);
}
