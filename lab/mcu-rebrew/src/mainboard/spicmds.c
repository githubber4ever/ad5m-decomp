#include "klipper_mcu.h"

struct spidev_s {
    uint8_t pad[20];
};

extern void *oid_lookup(uint8_t oid, void *type);
extern void command_config_spi(uint32_t *args);
extern void spidev_transfer(struct spidev_s *spi, uint8_t receive_data,
                            uint8_t data_len, uint8_t *data);

struct spidev_s *spidev_oid_lookup(uint8_t oid) {
    return oid_lookup(oid, command_config_spi);
}

void command_spi_send(uint32_t *args) {
    struct spidev_s *spi = spidev_oid_lookup(args[0]);
    uint8_t data_len = args[1];
    uint8_t *data = command_decode_ptr(args[2]);
    spidev_transfer(spi, 0, data_len, data);
}
