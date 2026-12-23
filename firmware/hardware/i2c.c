#include "i2c.h"

#include "hardware/i2c.h"
#include "pin_config.h"
#include <hardware/gpio.h>
#include <hardware/structs/io_bank0.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

void i2c_bus_init() {
    i2c_init(I2C, I2C_SPEED);
    gpio_set_function(PIN_I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(PIN_I2C_SCL, GPIO_FUNC_I2C);
    gpio_pull_up(PIN_I2C_SDA);
    gpio_pull_up(PIN_I2C_SCL);
}

bool i2c_bus_write(uint8_t addr, const uint8_t *src, size_t len, bool nostop) {
    return i2c_write_blocking(I2C, addr, src, len, nostop) !=
           PICO_ERROR_GENERIC;
}

bool i2c_bus_read(uint8_t addr, uint8_t *dst, size_t len) {
    return i2c_read_blocking(I2C, addr, dst, len, false) != PICO_ERROR_GENERIC;
}

bool i2c_bus_write_reg(uint8_t addr, uint8_t reg, const uint8_t *src,
                       size_t len) {
    if (len > I2C_MAX_WRITE_SIZE)
        return false;

    uint8_t buffer[I2C_MAX_WRITE_SIZE + 1];
    buffer[0] = reg;
    memcpy(buffer + 1, src, len);
    return i2c_bus_write(addr, buffer, len + 1, false);
}

bool i2c_bus_read_reg(uint8_t addr, uint8_t reg, uint8_t *dst, size_t len) {
    if (!i2c_bus_write(addr, &reg, 1, true) || !i2c_bus_read(addr, dst, len)) {
        return false;
    }
    return true;
}
