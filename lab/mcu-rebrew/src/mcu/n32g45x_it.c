#include <stdint.h>

// ADDRESS: MCU 0x08005944
// ADDRESS: EBOARD 0x08014bac
void NMI_Handler(void) {
}

// ADDRESS: MCU 0x08005948
// ADDRESS: EBOARD 0x08014b9c
void HardFault_Handler(void) {
    while (1) {
    }
}

// ADDRESS: MCU 0x0800594c
// ADDRESS: EBOARD 0x08014ba0
void MemManage_Handler(void) {
    while (1) {
    }
}

// ADDRESS: MCU 0x08005950
// ADDRESS: EBOARD 0x08014ba4
void BusFault_Handler(void) {
    while (1) {
    }
}

// ADDRESS: MCU 0x08005954
// ADDRESS: EBOARD 0x08014ba8
void UsageFault_Handler(void) {
    while (1) {
    }
}

// ADDRESS: MCU 0x08005958
// ADDRESS: EBOARD 0x08014bb0
void SVC_Handler(void) {
}

// ADDRESS: MCU 0x0800595c
// ADDRESS: EBOARD 0x0801599c
void DebugMon_Handler(void) {
}
