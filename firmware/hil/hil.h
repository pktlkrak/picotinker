#pragma once
#include <stdbool.h>
#include <stdint.h>

#define SCREEN_SIZE_X 240
#define SCREEN_SIZE_Y 240

#define HIL_BUTTON_UP (1u << 24)
#define HIL_BUTTON_DOWN (1u << 22)
#define HIL_BUTTON_LEFT (1u << 25)
#define HIL_BUTTON_RIGHT (1u << 23)
#define HIL_BUTTON_DPAD_UP (1u << 18)
#define HIL_BUTTON_DPAD_DOWN (1u << 21)
#define HIL_BUTTON_DPAD_LEFT (1u << 20)
#define HIL_BUTTON_DPAD_RIGHT (1u << 19)
#define HIL_BUTTON_START (1u << 15)
#define HIL_BUTTON_SELECT (1u << 16)

#define HIL_ROTATION_BUTTONS_DOWN 0
#define HIL_ROTATION_POTS_DOWN 1
#define HIL_ROTATION_STARTSET_DOWN 2
#define HIL_ROTATION_STARTSET_UP 3

typedef uint32_t hil_button_state_t;
typedef uint8_t potentiometer_state_t;
typedef uint8_t disp_rotation_t;

void hil_init();

// *********************** DISPLAY ************************

uint8_t *hil_get_display_buffer();
void hil_display();
void hil_display_set_rotation(disp_rotation_t rot);

// ************************ INPUTS ************************

hil_button_state_t hil_get_button_state();
potentiometer_state_t hil_get_pot1_state();
potentiometer_state_t hil_get_pot2_state();
potentiometer_state_t hil_get_pot3_state();

// ********************** SENSORS ***********************

bool hil_measure_air_pressure_temperature(int32_t *pressure,
                                          float *temperature);

// ******************** DELAY FUNCTIONS *******************

void hil_wait();
void hil_sleep(int millis);
void hil_tight_loop();
uint64_t hil_get_time_us();
uint64_t hil_get_time_ms();

// ********************** DEBUGGING ***********************

void hil_debug_init();
void hil_debug_printf(const char *format, ...);
