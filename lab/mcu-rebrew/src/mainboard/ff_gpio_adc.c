#include <stdint.h>
#include "n32g45x_regs.h"
#include "klipper_mcu.h"

struct gpio_out {
    GPIO_Module *regs;
    uint32_t bit;
};

struct rcc_info {
    volatile uint32_t *en_reg;
    volatile uint32_t *rst_reg;
    uint32_t bit;
};

extern struct rcc_info get_rcc_info(uint32_t periph_base);
extern void FLASH_Unlock(void);
extern void FLASH_Lock(void);
extern FLASH_STS FLASH_EraseOnePage(uint32_t page_addr);
extern FLASH_STS FLASH_ProgramWord(uint32_t addr, uint32_t data);

// ADDRESS: MCU 0x08005b9c
uint32_t is_enabled_pclock(uint32_t periph_base) {
    struct rcc_info info = get_rcc_info(periph_base);
    return *info.en_reg & info.bit;
}

static inline void gpio_out_toggle_inner(struct gpio_out g) {
    GPIO_Module *regs = g.regs;
    regs->POD ^= g.bit;
}

// ADDRESS: MCU 0x08005c9c
void gpio_out_toggle(struct gpio_out g) {
    uint32_t flag = irq_save();
    gpio_out_toggle_inner(g);
    irq_restore(flag);
}

// ADDRESS: MCU 0x08005cc0
void ff_flash_write_boot_flag(uint32_t flag) {
    FLASH_Unlock();
    FLASH_EraseOnePage(0x0807F800UL);
    FLASH_ProgramWord(0x0807F800UL, flag);
    FLASH_Lock();
}
