#include "klipper_mcu.h"

struct i2c_config {
    void *i2c;
    uint8_t addr;
};

struct i2cdev_s {
    struct i2c_config i2c_config;
};

extern void *oid_lookup(uint8_t oid, void *type);
extern void command_config_i2c(uint32_t *args);
extern void i2c_write(struct i2c_config config, uint8_t write_len, uint8_t *write);
extern void i2c_read(struct i2c_config config, uint8_t reg_len, uint8_t *reg,
                     uint8_t read_len, uint8_t *read);

struct i2cdev_s *i2cdev_oid_lookup(uint8_t oid) {
    return oid_lookup(oid, command_config_i2c);
}

void command_i2c_write(uint32_t *args) {
    struct i2cdev_s *i2c = i2cdev_oid_lookup(args[0]);
    uint8_t data_len = args[1];
    uint8_t *data = command_decode_ptr(args[2]);
    i2c_write(i2c->i2c_config, data_len, data);
}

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
