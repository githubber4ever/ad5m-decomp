#include <string.h>
#include "klipper_mcu.h"

struct i2c_config {
    void *i2c;
    uint8_t addr;
};

struct i2cdev_s {
    struct i2c_config i2c_config;
};

extern void *oid_lookup(uint8_t oid, void *type);
extern void *oid_alloc(uint8_t oid, void *type, uint16_t size);
extern struct i2c_config i2c_setup(uint32_t bus, uint32_t rate, uint8_t addr);
extern void i2c_write(struct i2c_config config, uint8_t write_len, uint8_t *write);
extern void i2c_read(struct i2c_config config, uint8_t reg_len, uint8_t *reg,
                     uint8_t read_len, uint8_t *read);

// ADDRESS: MCU 0x08001d30
// ADDRESS: EBOARD 0x08011694
void command_config_i2c(uint32_t *args) {
    uint8_t addr = args[3] & 0x7f;
    struct i2cdev_s *i2c = oid_alloc(args[0], command_config_i2c, sizeof(*i2c));
    i2c->i2c_config = i2c_setup(args[1], args[2], addr);
}

// ADDRESS: MCU 0x08001d68
// ADDRESS: EBOARD 0x080116cc
struct i2cdev_s *i2cdev_oid_lookup(uint8_t oid) {
    return oid_lookup(oid, command_config_i2c);
}

// ADDRESS: MCU 0x08001d74
// ADDRESS: EBOARD 0x080116d8
void command_i2c_write(uint32_t *args) {
    struct i2cdev_s *i2c = i2cdev_oid_lookup(args[0]);
    uint8_t data_len = args[1];
    uint8_t *data = command_decode_ptr(args[2]);
    i2c_write(i2c->i2c_config, data_len, data);
}

// ADDRESS: MCU 0x08001da4
// ADDRESS: EBOARD 0x08011708
void command_i2c_read(uint32_t *args) {
    uint8_t oid = args[0];
    struct i2cdev_s *i2c = i2cdev_oid_lookup(oid);
    uint8_t reg_len = args[1];
    uint8_t *reg = command_decode_ptr(args[2]);
    uint8_t data_len = args[3];
    uint8_t data[data_len];
    i2c_read(i2c->i2c_config, reg_len, reg, data_len, data);
    command_sendf(lookup_encoder("i2c_read_response oid=%c response=%*s"),
                  oid, data_len, data);
}

// ADDRESS: MCU 0x08001e04
// ADDRESS: EBOARD 0x08011768
void command_i2c_modify_bits(uint32_t *args) {
    uint8_t oid = args[0];
    struct i2cdev_s *i2c = i2cdev_oid_lookup(oid);
    uint8_t reg_len = args[1];
    uint8_t *reg = command_decode_ptr(args[2]);
    uint32_t clear_set_len = args[3];
    if (clear_set_len % 2 != 0 || clear_set_len / 2 > 255 || reg_len + clear_set_len / 2 > 255) {
        ff_shutdown_code = 28;
        sched_shutdown(lookup_static_string_id("i2c_modify_bits: Odd number of bits!"));
    }
    uint8_t data_len = clear_set_len / 2;
    uint8_t *clear_set = command_decode_ptr(args[4]);
    uint8_t receive_data[reg_len + data_len];
    memcpy(receive_data, reg, reg_len);
    i2c_read(i2c->i2c_config, reg_len, reg, data_len, receive_data + reg_len);
    for (int i = 0; i < data_len; i++) {
        receive_data[reg_len + i] &= ~clear_set[i];
        receive_data[reg_len + i] |= clear_set[data_len + i];
    }
    i2c_write(i2c->i2c_config, reg_len + data_len, receive_data);
}
