#ifndef GPIO_H
#define GPIO_H

int gpio_export(unsigned int gpio);
int gpio_unexport(unsigned int gpio);
int gpio_set_direction(unsigned int gpio, const char* direction);
int gpio_set_value(unsigned int gpio, unsigned int value);
int gpio_out(unsigned int gpio, unsigned int value);

#endif
