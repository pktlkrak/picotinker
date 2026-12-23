#pragma once
#include "hardware/i2c.h"
#include "hardware/spi.h"

#define SPI_DISPLAY spi1
#define PIN_DISPLAY_CS 9
#define PIN_DISPLAY_SCK 10
#define PIN_DISPLAY_MOSI 11
#define PIN_DISPLAY_RST 12
#define PIN_DISPLAY_DC 13

#define I2C i2c0
#define PIN_I2C_SDA 4
#define PIN_I2C_SCL 5
