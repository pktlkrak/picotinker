#include "bmp180.h"

#include "bmp180/interface/driver_bmp180_interface.h"
#include "driver_bmp180.h"
#include <stdint.h>

static bmp180_handle_t bmp180_handle;

bool bmp180_sensor_init() {
    DRIVER_BMP180_LINK_IIC_INIT(&bmp180_handle, bmp180_interface_iic_init);
    DRIVER_BMP180_LINK_IIC_DEINIT(&bmp180_handle, bmp180_interface_iic_deinit);
    DRIVER_BMP180_LINK_IIC_READ(&bmp180_handle, bmp180_interface_iic_read);
    DRIVER_BMP180_LINK_IIC_WRITE(&bmp180_handle, bmp180_interface_iic_write);
    DRIVER_BMP180_LINK_DELAY_MS(&bmp180_handle, bmp180_interface_delay_ms);
    DRIVER_BMP180_LINK_DEBUG_PRINT(&bmp180_handle,
                                   bmp180_interface_debug_print);

    uint8_t res = bmp180_init(&bmp180_handle);
    if (res != 0) {
        return false;
    }

    res = bmp180_set_mode(&bmp180_handle, BMP180_MODE_ULTRA_HIGH);
    if (res != 0) {
        (void)bmp180_deinit(&bmp180_handle);

        return false;
    }

    return true;
}

// Blocks until the measurement is complete (~17ms)
bool bmp180_sensor_read_data(int32_t *pressure, float *temperature) {
    uint16_t temperature_raw;
    uint32_t pressure_raw;

    return bmp180_read_temperature_pressure(
               &bmp180_handle, (uint16_t *)&temperature_raw, temperature,
               (uint32_t *)&pressure_raw, (uint32_t *)pressure) == 0;
}
