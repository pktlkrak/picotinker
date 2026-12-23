#pragma once

#include <stdbool.h>
#include <stdint.h>

bool bmp180_sensor_init();
bool bmp180_sensor_read_data(int32_t *pressure, float *temperature);
