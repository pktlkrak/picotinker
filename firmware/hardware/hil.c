#include "hil.h"

#include "display/st7789.h"
#include <pico/stdlib.h>
#include <pico/time.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>

#define PIN_BUTTON_UP 5
#define PIN_BUTTON_DOWN 7
#define PIN_BUTTON_LEFT 4
#define PIN_BUTTON_RIGHT 6

#define PIN_BUTTON_DPAD_UP 19
#define PIN_BUTTON_DPAD_DOWN 20
#define PIN_BUTTON_DPAD_LEFT 18
#define PIN_BUTTON_DPAD_RIGHT 21


typedef struct {
    uint pin;                  
    hil_button_state_t mask;   
} button_pin_t;

static const button_pin_t button_pins[] = {
    // ABXY 
    { PIN_BUTTON_UP,     HIL_BUTTON_UP         },
    { PIN_BUTTON_DOWN,     HIL_BUTTON_DOWN       },
    { PIN_BUTTON_LEFT,     HIL_BUTTON_LEFT       },
    { PIN_BUTTON_RIGHT,     HIL_BUTTON_RIGHT      },
    // D-Pad
    { PIN_BUTTON_DPAD_UP,    HIL_BUTTON_DPAD_UP    },
    { PIN_BUTTON_DPAD_DOWN,  HIL_BUTTON_DPAD_DOWN  },
    { PIN_BUTTON_DPAD_LEFT,  HIL_BUTTON_DPAD_LEFT  },
    { PIN_BUTTON_DPAD_RIGHT, HIL_BUTTON_DPAD_RIGHT },
};

#define BUTTON_COUNT (sizeof(button_pins) / sizeof(button_pins[0]))


static uint8_t render_buffer[2][SCREEN_SIZE_X * SCREEN_SIZE_Y * 3];
static size_t render_buffer_index = 0;

void hil_init() { 
    display_init(); 
    for (int i = 0; i<BUTTON_COUNT; i++){
        uint pin = button_pins[i].pin;
        gpio_init(pin);
        gpio_set_dir(pin, GPIO_IN);
        gpio_pull_up(pin);
    }
}

uint8_t *hil_get_display_buffer() { return render_buffer[render_buffer_index]; }

void hil_display() {
    display_send_framebuffer_dma(render_buffer[render_buffer_index],
                                 sizeof(render_buffer[render_buffer_index]));
    render_buffer_index = !render_buffer_index;
}

hil_button_state_t hil_get_button_state() { 
    hil_button_state_t state = 0;
    for (int i = 0; i<BUTTON_COUNT; i++){
        if (!gpio_get(button_pins[i].pin)) {
            state = state | button_pins[i].mask;
        }
    }

    return state;
}

void hil_wait() {}

void hil_sleep(int millis) { sleep_ms(millis); }
uint64_t hil_get_time_us() { return time_us_64(); }
uint64_t hil_get_time_ms() { return hil_get_time_us() / 1000; }
void hil_tight_loop() { }

void hil_debug_init() { stdio_init_all(); }

void hil_debug_printf(const char *format, ...) {
    va_list vl;
    va_start(vl, format);
    vprintf(format, vl);
    va_end(vl);
}
