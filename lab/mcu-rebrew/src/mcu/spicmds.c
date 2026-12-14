// Attribution: Klipper v0.11.0 SPI command handlers (upstream
// src/spicmds.c); every row bound to this file in
// rebrew-functions.toml (MCU + EBOARD) is a library row.
#include <string.h>
#include "klipper_mcu.h"

struct gpio_out {
    void *regs;
    uint32_t bit;
};

struct spi_config {
    void *spi;
    uint32_t spi_cr1;
};

struct spi_software;

enum {
    SF_HAVE_PIN = 1, SF_SOFTWARE = 2, SF_HARDWARE = 4, SF_CS_ACTIVE_HIGH = 8
};

struct spidev_s {
    union {
        struct spi_config spi_config;
        struct spi_software *spi_software;
    };
    struct gpio_out pin;
    uint8_t flags;
};

struct spidev_shutdown_s {
    struct spidev_s *spi;
    uint8_t shutdown_msg_len;
    uint8_t shutdown_msg[];
};

extern void *oid_lookup(uint8_t oid, void *type);
extern void *oid_alloc(uint8_t oid, void *type, uint16_t size);
extern struct gpio_out gpio_out_setup(uint32_t pin, uint32_t val);
extern void gpio_out_write(struct gpio_out g, uint32_t val);
extern struct spi_config spi_setup(uint32_t bus, uint8_t mode, uint32_t rate);
extern void spi_prepare(struct spi_config config);
extern void spi_transfer(struct spi_config config, uint8_t receive_data,
                         uint8_t len, uint8_t *data);
extern void spi_software_prepare(struct spi_software *ss);
extern void spi_software_transfer(struct spi_software *ss, uint8_t receive_data,
                                  uint8_t len, uint8_t *data);
struct spidev_s *spidev_oid_lookup(uint8_t oid);

// ADDRESS: MCU 0x080037c8
// ADDRESS: EBOARD 0x08013110
void command_config_spi(uint32_t *args) {
    struct spidev_s *spi = oid_alloc(args[0], command_config_spi, sizeof(*spi));
    uint32_t cs_active_high = args[2];
    spi->pin = gpio_out_setup(args[1], !cs_active_high);
    spi->flags |= SF_HAVE_PIN | (cs_active_high ? SF_CS_ACTIVE_HIGH : 0);
}

// ADDRESS: MCU 0x08003810
// ADDRESS: EBOARD 0x08013158
void command_config_spi_shutdown(uint32_t *args) {
    struct spidev_s *spi = spidev_oid_lookup(args[1]);
    uint8_t msg_len = args[2];
    struct spidev_shutdown_s *sd = oid_alloc(
        args[0], command_config_spi_shutdown, sizeof(*sd) + msg_len);
    sd->spi = spi;
    sd->shutdown_msg_len = msg_len;
    uint8_t *shutdown_msg = command_decode_ptr(args[3]);
    memcpy(sd->shutdown_msg, shutdown_msg, msg_len);
}

// ADDRESS: MCU 0x08003850
// ADDRESS: EBOARD 0x08013198
void command_config_spi_without_cs(uint32_t *args) {
    oid_alloc(args[0], command_config_spi, sizeof(struct spidev_s));
}

// ADDRESS: MCU 0x08003860
// ADDRESS: EBOARD 0x080131a8
struct spidev_s *spidev_oid_lookup(uint8_t oid) {
    return oid_lookup(oid, command_config_spi);
}

// ADDRESS: MCU 0x0800386c
// ADDRESS: EBOARD 0x080131b4
void command_spi_set_bus(uint32_t *args) {
    struct spidev_s *spi = spidev_oid_lookup(args[0]);
    uint8_t mode = args[2];
    if (mode > 3 || (spi->flags & (SF_SOFTWARE | SF_HARDWARE))) {
        ff_shutdown_code = 17;
        sched_shutdown(lookup_static_string_id("Invalid spi config"));
    }
    spi->spi_config = spi_setup(args[1], mode, args[3]);
    spi->flags |= SF_HARDWARE;
}

// ADDRESS: MCU 0x080038c8
// ADDRESS: EBOARD 0x08013210
void spidev_set_software_bus(struct spidev_s *spi, struct spi_software *ss) {
    if (spi->flags & (SF_SOFTWARE | SF_HARDWARE)) {
        ff_shutdown_code = 18;
        sched_shutdown(lookup_static_string_id("Invalid spi config"));
    }
    spi->flags |= SF_SOFTWARE;
    spi->spi_software = ss;
}

// ADDRESS: MCU 0x080038f4
// ADDRESS: EBOARD 0x0801323c
uint_fast8_t spidev_have_cs_pin(struct spidev_s *spi) {
    return !!(spi->flags & SF_HAVE_PIN);
}

// ADDRESS: MCU 0x080038fc
// ADDRESS: EBOARD 0x08013244
struct gpio_out spidev_get_cs_pin(struct spidev_s *spi) {
    return spi->pin;
}

// ADDRESS: MCU 0x0800390c
// ADDRESS: EBOARD 0x08013254
void spidev_transfer(struct spidev_s *spi, uint8_t receive_data,
                     uint8_t data_len, uint8_t *data) {
    uint_fast8_t flags = spi->flags;
    if (!(flags & (SF_SOFTWARE | SF_HARDWARE)))
        return;

    if (flags & SF_SOFTWARE)
        spi_software_prepare(spi->spi_software);
    else
        spi_prepare(spi->spi_config);

    if (flags & SF_HAVE_PIN)
        gpio_out_write(spi->pin, !!(flags & SF_CS_ACTIVE_HIGH));

    if (flags & SF_SOFTWARE)
        spi_software_transfer(spi->spi_software, receive_data, data_len, data);
    else
        spi_transfer(spi->spi_config, receive_data, data_len, data);

    if (flags & SF_HAVE_PIN)
        gpio_out_write(spi->pin, !(flags & SF_CS_ACTIVE_HIGH));
}

// ADDRESS: MCU 0x080039bc
// ADDRESS: EBOARD 0x08013304
void command_spi_transfer(uint32_t *args) {
    uint8_t oid = args[0];
    struct spidev_s *spi = spidev_oid_lookup(oid);
    uint8_t data_len = args[1];
    uint8_t *data = command_decode_ptr(args[2]);
    spidev_transfer(spi, 1, data_len, data);
    command_sendf(lookup_encoder("spi_transfer_response oid=%c response=%*s"),
                  oid, data_len, data);
}

// ADDRESS: MCU 0x08003a08
// ADDRESS: EBOARD 0x08013350
void command_spi_send(uint32_t *args) {
    struct spidev_s *spi = spidev_oid_lookup(args[0]);
    uint8_t data_len = args[1];
    uint8_t *data = command_decode_ptr(args[2]);
    spidev_transfer(spi, 0, data_len, data);
}

extern void *oid_next(uint8_t *i, void *type);

// ADDRESS: MCU 0x08003a38
// ADDRESS: EBOARD 0x08013380
void spidev_shutdown(void) {
    uint8_t i = 0xff;
    struct spidev_s *spi;
    while ((spi = oid_next(&i, command_config_spi)) != 0) {
        if (spi->flags & SF_HAVE_PIN)
            gpio_out_write(spi->pin, !(spi->flags & SF_CS_ACTIVE_HIGH));
    }
    i = 0xff;
    struct spidev_shutdown_s *sd;
    while ((sd = oid_next(&i, command_config_spi_shutdown)) != 0) {
        spidev_transfer(sd->spi, 0, sd->shutdown_msg_len, sd->shutdown_msg);
    }
}

