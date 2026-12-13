#include "klipper_mcu.h"

// ADDRESS: MCU 0x080016d0
// ADDRESS: EBOARD 0x08011034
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

// ADDRESS: MCU 0x08001718
// ADDRESS: EBOARD 0x0801107c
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

// ADDRESS: MCU 0x08001758
// ADDRESS: EBOARD 0x080110bc
void command_debug_ping(uint32_t *args) {
    uint8_t len = args[0];
    char *data = command_decode_ptr(args[1]);
    command_sendf(lookup_encoder("pong data=%*s"), len, data);
}

// ADDRESS: MCU 0x08001780
// ADDRESS: EBOARD 0x08010c7c
void command_debug_nop(uint32_t *args) {
    (void)args;
}
