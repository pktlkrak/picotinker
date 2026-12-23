#include "../../firmware/hil/environment.h"
#include "hil.h"
#include "lib/Adafruit-GFX/Adafruit_GFX.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

PICOTINKER_APP("Sensors");

int main() {
    hil_init();
    hil_debug_init();
    hil_display_set_rotation(HIL_ROTATION_BUTTONS_DOWN);

    while (1) {
        memset(hil_get_display_buffer(), 0, SCREEN_SIZE_X * SCREEN_SIZE_Y * 3);

        adafruit_gfx_setTextColor((color_t){0, 255, 255});
        adafruit_gfx_setCursor(0, 10);
        adafruit_gfx_setTextSize(2, 2);
        adafruit_gfx_print("Sensors\n");
        adafruit_gfx_setTextSize(1, 1);
        adafruit_gfx_setTextColor((color_t){255, 255, 255});

        int32_t pressure;
        float temperature;
        hil_measure_air_pressure_temperature(&pressure, &temperature);

        char sensor_str[256];
        snprintf(sensor_str, 255,
                 "\nAir pressure (Pa): %d\n\nTemperature (C): %.2f", pressure,
                 temperature);

        adafruit_gfx_print(sensor_str);

        hil_display();
    }
}
