#include "Gpio.h"

#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <unistd.h>

#define SYSFS_GPIO_DIR "/sys/class/gpio"

int gpio_export(unsigned int gpio)
{
    char path[256];
    char cmd[128];

    sprintf(path, "%s/gpio%u", SYSFS_GPIO_DIR, gpio);
    if (access(path, F_OK) != 0) {
        sprintf(cmd, "echo %d > %s/export", gpio, SYSFS_GPIO_DIR);
        system(cmd);
    }

    return 0;
}

int gpio_unexport(unsigned int gpio)
{
    char path[128];
    char cmd[128];

    snprintf(path, sizeof(path), "%s/gpio%u", SYSFS_GPIO_DIR, gpio);
    if (access(path, F_OK) == 0) {
        sprintf(cmd, "echo %u > %s/unexport", gpio, SYSFS_GPIO_DIR);
        system(cmd);
    }

    return 0;
}

int gpio_set_direction(unsigned int gpio, const char* direction)
{
    char cmd[128];

    if (!strcmp(direction, "in") && !strcmp(direction, "out")) {
        return -EINVAL;
    }

    sprintf(cmd, "echo %s > %s/gpio%u/direction", direction, SYSFS_GPIO_DIR, gpio);
    system(cmd);

    return 0;
}

int gpio_set_value(unsigned int gpio, unsigned int value)
{
    char cmd[128];
    char ch = (value == 0) ? '0' : '1';
    if (value != 0 && value != 1) {
        return -EINVAL;
    }

    sprintf(cmd, "echo %c > %s/gpio%u/value", ch, SYSFS_GPIO_DIR, gpio);
    system(cmd);

    return 0;
}

int gpio_out(unsigned int gpio, unsigned int value)
{
    int ret;

    gpio_export(gpio);
    usleep(2000);
    gpio_set_direction(gpio, "out");
    usleep(2000);
    ret = gpio_set_value(gpio, value);
    usleep(2000);

    return ret;
}
