#include "hid_usb.h"
#include "tusb.h"

static const uint16_t key_usage[MEDIA_KEY_COUNT] = {
    [MEDIA_KEY_NONE]        = 0,
    [MEDIA_KEY_PLAY_PAUSE]  = HID_USAGE_CONSUMER_PLAY_PAUSE,
    [MEDIA_KEY_NEXT]        = HID_USAGE_CONSUMER_SCAN_NEXT,
    [MEDIA_KEY_PREVIOUS]    = HID_USAGE_CONSUMER_SCAN_PREVIOUS,
    [MEDIA_KEY_VOLUME_UP]   = HID_USAGE_CONSUMER_VOLUME_INCREMENT,
    [MEDIA_KEY_VOLUME_DOWN] = HID_USAGE_CONSUMER_VOLUME_DECREMENT,
    [MEDIA_KEY_MUTE]        = HID_USAGE_CONSUMER_MUTE,
};

static media_key_t held_key = MEDIA_KEY_NONE;
static media_key_t sent_key = MEDIA_KEY_NONE;

static bool send_key(media_key_t key) {
    const uint16_t usage = key_usage[key];
    return tud_hid_report(0, &usage, sizeof(usage));
}

void hid_usb_init(void) {
    tusb_init();
}

bool hid_usb_ready(void){
    return tud_mounted();
}

void hid_usb_task(void) {
    tud_task();

    if (!tud_mounted()) {
        sent_key = MEDIA_KEY_NONE;
        return;
    }

    if (held_key != sent_key && tud_hid_ready()) {
        if (send_key(held_key))
            sent_key = held_key;   
    }
}

void hid_usb_set_key(media_key_t key) {
    if (key >= MEDIA_KEY_COUNT) return;
    held_key = key;
}

//--------------------------------------------------------------------+
// Required TinyUSB HID callbacks
//--------------------------------------------------------------------+

// Invoked when received GET_REPORT control request
// Application must fill buffer report's content and return its length.
// Return zero will cause the stack to STALL request
uint16_t tud_hid_get_report_cb(uint8_t instance, uint8_t report_id, hid_report_type_t report_type,
                               uint8_t *buffer, uint16_t reqlen) {
    (void)instance;
    (void)report_id;
    (void)report_type;
    (void)buffer;
    (void)reqlen;
    return 0;
}

// Invoked when received SET_REPORT control request or
// received data on OUT endpoint (Report ID = 0, Type = 0)
void tud_hid_set_report_cb(uint8_t instance, uint8_t report_id, hid_report_type_t report_type,
                           uint8_t const *buffer, uint16_t bufsize) {
    (void)instance;
    (void)report_id;
    (void)report_type;
    (void)buffer;
    (void)bufsize;
}
