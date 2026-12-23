#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define I2C_SPEED 100000
#define I2C_MAX_WRITE_SIZE 7

void i2c_bus_init();
bool i2c_bus_write(uint8_t addr, const uint8_t *src, size_t len, bool nostop);
bool i2c_bus_read(uint8_t addr, uint8_t *dst, size_t len);
bool i2c_bus_write_reg(uint8_t addr, uint8_t reg, const uint8_t *src,
                       size_t len);
bool i2c_bus_read_reg(uint8_t addr, uint8_t reg, uint8_t *dst, size_t len);
