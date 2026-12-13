#include <stdint.h>

struct gpio_pwm {
    volatile uint32_t *reg;
};

// ADDRESS: MCU 0x08006094
void gpio_pwm_write(struct gpio_pwm g, uint32_t val) {
    *g.reg = val;
}
