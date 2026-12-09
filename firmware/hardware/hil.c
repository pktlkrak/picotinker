#include "hil.h"

#include "display/st7789.h"
#include "pin_config.h"
#include "protocol.pio.h"
#include <pico/stdlib.h>
#include <pico/time.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>

#include "hardware/clocks.h" // for clock_get_hz()
#include "hardware/pio.h"

// import the assembled PIO state machine programs
#include "carrier.pio.h"
#include "protocol.pio.h"

// Claim an unused state machine on the specified PIO and configure it
// to transmit NEC IR frames on the specified GPIO pin.
//
// Returns: on success, the number of the carrier_control state machine
// otherwise -1
int nec_tx_init(PIO pio, uint pin_num) {

    // install the carrier_burst program in the PIO shared instruction space
    uint carrier_burst_offset;
    if (pio_can_add_program(pio, &nec_carrier_burst_program)) {
        carrier_burst_offset = pio_add_program(pio, &nec_carrier_burst_program);
    } else {
        return -1;
    }

    // claim an unused state machine on this PIO
    int carrier_burst_sm = pio_claim_unused_sm(pio, true);
    if (carrier_burst_sm == -1) {
        return -1;
    }

    uint32_t clk_sys_freq = clock_get_hz(clk_sys);

    // configure and enable the state machine
    nec_carrier_burst_program_init(pio, carrier_burst_sm, carrier_burst_offset,
                                   pin_num, clk_sys_freq,
                                   38.222e3); // 38.222 kHz carrier

    // install the carrier_control program in the PIO shared instruction space
    uint carrier_control_offset;
    if (pio_can_add_program(pio, &nec_carrier_control_program)) {
        carrier_control_offset =
            pio_add_program(pio, &nec_carrier_control_program);
    } else {
        return -1;
    }

    // claim an unused state machine on this PIO
    int carrier_control_sm = pio_claim_unused_sm(pio, true);
    if (carrier_control_sm == -1) {
        return -1;
    }

    // configure and enable the state machine
    nec_carrier_control_program_init(
        pio, carrier_control_sm, carrier_control_offset, clk_sys_freq,
        2 * (1 / 562.5e-6f), // 2 ticks per 562.5us carrier burst
        32);                 // 32 bits per frame

    return carrier_control_sm;
}

// Create a frame in `NEC` format from the provided 8-bit address and data
//
// Returns: a 32-bit encoded frame
uint32_t nec_encode_frame(uint8_t address, uint8_t data) {
    // a normal 32-bit frame is encoded as address, inverted address, data,
    // inverse data,
    return address | (address ^ 0xff) << 8 | data << 16 | (data ^ 0xff) << 24;
}

static uint8_t render_buffer[2][SCREEN_SIZE_X * SCREEN_SIZE_Y * 3];
static size_t render_buffer_index = 0;
static int tx_sm;

void hil_init() {
    display_init();
    tx_sm = nec_tx_init(pio0, PIN_IR);
}

uint8_t *hil_get_display_buffer() { return render_buffer[render_buffer_index]; }

void hil_display() {
    display_send_framebuffer_dma(render_buffer[render_buffer_index],
                                 sizeof(render_buffer[render_buffer_index]));
    render_buffer_index = !render_buffer_index;

    uint32_t tx_frame = nec_encode_frame(0x00, 0x00);
    pio_sm_put(pio0, tx_sm, tx_frame);
}

hil_button_state_t hil_get_button_state() { return 0; }

void hil_wait() {}

void hil_sleep(int millis) {}
uint64_t hil_get_time() { return 0; }

void hil_debug_init() { stdio_init_all(); }

void hil_debug_printf(const char *format, ...) {
    va_list vl;
    va_start(vl, format);
    vprintf(format, vl);
    va_end(vl);
}
