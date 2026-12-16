#pragma once
#include <stdbool.h>

typedef enum {
    MEDIA_KEY_NONE, 
    MEDIA_KEY_PLAY_PAUSE,
    MEDIA_KEY_NEXT,
    MEDIA_KEY_PREVIOUS,
    MEDIA_KEY_VOLUME_UP,
    MEDIA_KEY_VOLUME_DOWN,
    MEDIA_KEY_MUTE,
    MEDIA_KEY_COUNT         
} media_key_t;

void hid_usb_init(void);       
bool hid_usb_ready(void);       
void hid_usb_task(void);             
void hid_usb_set_key(media_key_t key);