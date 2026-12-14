#include <stdint.h>
#include "n32g45x_regs.h"
#include "klipper_mcu.h"

// Canonical layout per defining TU ff_gpio_adc.c (gpio_in_setup/
// gpio_out_setup): regs is GPIO_Module* (4B pointer, same size as
// the void* spelling used in buttons.c/endstop.c/gpiocmds.c stubs).
struct gpio_in {
    GPIO_Module *regs;
    uint32_t bit;
};

struct gpio_out {
    GPIO_Module *regs;
    uint32_t bit;
};

struct spi_software {
    struct gpio_in miso;
    struct gpio_out mosi, sclk;
    uint8_t mode;
};

struct spidev_s;

extern struct spidev_s *spidev_oid_lookup(uint8_t oid);
extern void spidev_set_software_bus(struct spidev_s *spi,
                                    struct spi_software *ss);
extern struct gpio_in gpio_in_setup(uint32_t pin, int32_t pull_up);
extern uint8_t gpio_in_read(struct gpio_in g);
extern struct gpio_out gpio_out_setup(uint32_t pin, uint32_t val);
extern void gpio_out_write(struct gpio_out g, uint32_t val);
extern void gpio_out_toggle(struct gpio_out g);

// ADDRESS: MCU 0x08003670
// ADDRESS: EBOARD 0x08012fb8
void command_spi_set_sw_bus(uint32_t *args) {
    uint8_t mode = args[4];
    if (mode > 3) {
        ff_shutdown_code = 19;
        sched_shutdown(lookup_static_string_id("Invalid spi config"));
    }

    struct spidev_s *spi = spidev_oid_lookup(args[0]);
    struct spi_software *ss = alloc_chunk(sizeof(*ss));
    ss->miso = gpio_in_setup(args[1], 1);
    ss->mosi = gpio_out_setup(args[2], 0);
    ss->sclk = gpio_out_setup(args[3], 0);
    ss->mode = mode;
    spidev_set_software_bus(spi, ss);
}

// ADDRESS: MCU 0x08003700
// ADDRESS: EBOARD 0x08013048
void spi_software_prepare(struct spi_software *ss) {
    gpio_out_write(ss->sclk, ss->mode & 0x02);
}

// ADDRESS: MCU 0x08003714
// ADDRESS: EBOARD 0x0801305c
void spi_software_transfer(struct spi_software *ss, uint8_t receive_data,
                           uint8_t len, uint8_t *data) {
    while (len--) {
        uint8_t outbuf = *data;
        uint8_t inbuf = 0;
        for (uint_fast8_t i = 0; i < 8; i++) {
            if (ss->mode & 0x01) {
                gpio_out_toggle(ss->sclk);
                gpio_out_write(ss->mosi, outbuf & 0x80);
                outbuf <<= 1;
                gpio_out_toggle(ss->sclk);
                inbuf <<= 1;
                inbuf |= gpio_in_read(ss->miso);
            } else {
                gpio_out_write(ss->mosi, outbuf & 0x80);
                outbuf <<= 1;
                gpio_out_toggle(ss->sclk);
                inbuf <<= 1;
                inbuf |= gpio_in_read(ss->miso);
                gpio_out_toggle(ss->sclk);
            }
        }

        if (receive_data)
            *data = inbuf;
        data++;
    }
}
