#include "klipper_mcu.h"

void command_debug_read(uint32_t *args) {
    uint8_t order = args[0];
    void *ptr = command_decode_ptr(args[1]);
    uint32_t v;
    uint32_t flag = irq_save();
    switch (order) {
    default:
    case 0: v = *(volatile uint8_t *)ptr; break;
    case 1: v = *(volatile uint16_t *)ptr; break;
    case 2: v = *(volatile uint32_t *)ptr; break;
    }
    irq_restore(flag);
    command_sendf(lookup_encoder("debug_result val=%u"), v);
}

void command_debug_write(uint32_t *args) {
    uint8_t order = args[0];
    void *ptr = command_decode_ptr(args[1]);
    uint32_t v = args[2];
    uint32_t flag = irq_save();
    switch (order) {
    default:
    case 0: *(volatile uint8_t *)ptr = v; break;
    case 1: *(volatile uint16_t *)ptr = v; break;
    case 2: *(volatile uint32_t *)ptr = v; break;
    }
    irq_restore(flag);
}

void command_debug_ping(uint32_t *args) {
    uint8_t len = args[0];
    char *data = command_decode_ptr(args[1]);
    command_sendf(lookup_encoder("pong data=%*s"), len, data);
}

void command_debug_nop(uint32_t *args) {
    (void)args;
}
