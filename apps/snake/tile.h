#pragma once
#include "hil.h"

#define TILE_SIZE 12
#define TILE_COUNT_X (SCREEN_SIZE_X / TILE_SIZE)
#define TILE_COUNT_Y (SCREEN_SIZE_Y / TILE_SIZE)

#if (TILE_COUNT_X * TILE_COUNT_Y) % 8 != 0
#error Wrong dimensions
#endif
