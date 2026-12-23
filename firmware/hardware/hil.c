#include "hil.h"

#include "bmp180/bmp180.h"
#include "display/st7789.h"
#include "hardware/adc.h"
#include "hardware/gpio.h"
#include "i2c.h"

#include <pico/stdlib.h>
#include <pico/time.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>

static uint8_t render_buffer[2][SCREEN_SIZE_X * SCREEN_SIZE_Y * 3];
static size_t render_buffer_index = 0;

#define ALL_BUTTONS_MASK                                                       \
    (HIL_BUTTON_UP | HIL_BUTTON_DOWN | HIL_BUTTON_LEFT | HIL_BUTTON_RIGHT |    \
     HIL_BUTTON_DPAD_UP | HIL_BUTTON_DPAD_DOWN | HIL_BUTTON_DPAD_LEFT |        \
     HIL_BUTTON_DPAD_RIGHT | HIL_BUTTON_START | HIL_BUTTON_SELECT)
#define BATT_ADC 0
#define POT1_ADC 1
#define POT2_ADC 2
#define POT3_ADC 3
#define GPIO_OF_POT(x) (x + 26) /* GPIO26 is ADC0 */

void hil_init() {
    i2c_bus_init();
    display_init();
    bmp180_sensor_init();

    // Init GPIO:
    gpio_init_mask(ALL_BUTTONS_MASK);

    // Init ADC:
    adc_init();
    adc_gpio_init(GPIO_OF_POT(POT1_ADC));
    adc_gpio_init(GPIO_OF_POT(POT2_ADC));
    adc_gpio_init(GPIO_OF_POT(POT3_ADC));
}

uint8_t *hil_get_display_buffer() { return render_buffer[render_buffer_index]; }

void hil_display() {
    display_send_framebuffer_dma(render_buffer[render_buffer_index],
                                 sizeof(render_buffer[render_buffer_index]));
    render_buffer_index = !render_buffer_index;
}

void hil_display_set_rotation(disp_rotation_t rot) {
    display_set_rotation((uint8_t)rot);
}

hil_button_state_t hil_get_button_state() {
    return gpio_get_all() & ALL_BUTTONS_MASK;
}

void hil_wait() {}

void hil_sleep(int millis) { sleep_ms(millis); }
uint64_t hil_get_time_us() { return time_us_64(); }
uint64_t hil_get_time_ms() { return hil_get_time_us() / 1000; }
void hil_tight_loop() { /* No scheduler to yield to on embedded hardware */ }

void hil_debug_init() { stdio_init_all(); }

void hil_debug_printf(const char *format, ...) {
    va_list vl;
    va_start(vl, format);
    vprintf(format, vl);
    va_end(vl);
}

static potentiometer_state_t get_pot_state(int adc) {
    adc_select_input(adc);
    uint16_t raw_adc = adc_read();
    return (raw_adc >> 4) & 0xFF;
}

potentiometer_state_t hil_get_pot1_state() { return get_pot_state(POT1_ADC); }

potentiometer_state_t hil_get_pot2_state() { return get_pot_state(POT3_ADC); }

potentiometer_state_t hil_get_pot3_state() { return get_pot_state(POT2_ADC); }

bool hil_measure_air_pressure_temperature(int32_t *pressure,
                                          float *temperature) {
    if (!bmp180_sensor_read_data(pressure, temperature)) {
        *pressure = -1;
        *temperature = -1.0f;
        return false;
    }
    return true;
}
