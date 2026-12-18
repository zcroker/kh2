/*
 * The screen description read by dk__set_screen_offset (x and y offsets subtracted from the GS
 * screen centre). Used by unit_00147140.cpp, the map drawing code.
 */
#pragma once

#include "../common/types.h"
#include "../harata/libdk/octfile_obj.h"
#include <stddef.h>

// Screen description read by dk__set_screen_offset.
struct DkScreenOffset {
    u8 pad_0x0[0x14];
    s16 x;                  // 0x14 subtracted from 0x7000
    s16 y;                  // 0x16 subtracted from 0x7300
};
typedef char check_dso_x[(offsetof(DkScreenOffset, x) == 0x14) ? 1 : -1];
