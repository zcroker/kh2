/*
 * System overview (header): Small struct views used by unit_001c38c0 (YS::ACTION_AIRSLIDE / GLIDE /
 *   GLIDEHOVER).
 * Used by: src/anon/unit_001c38c0.cpp.
 * Types: YsGlideEntry, YsPlayerParamRec.
 */
// Small struct views used by unit_001c38c0 (YS::ACTION_AIRSLIDE / GLIDE / GLIDEHOVER).
#pragma once
#include "../common/types.h"
#include <stddef.h>
#include "../yasui/libys/player_obj.h"   // YsPlayerObj

// Table entry stored in YsPlayerObj::field_f0_ptr while gliding (partial view).
struct YsGlideEntry {
    u8 pad_0x0[0x3c];
    f32 turn_speed;           // 0x3c copied to YsPlayerObj::turn_speed by YS::ACTION_GLIDE::start
};
typedef char check_YsGlideEntry_3c[(offsetof(YsGlideEntry, turn_speed) == 0x3c) ? 1 : -1];

// Parameter record at YsPlayerObj::field_12c (partial view).
struct YsPlayerParamRec {
    u8 pad_0x0[0xc];
    f32 turn_speed;            // 0x0c copied to YsPlayerObj::turn_speed by YS::ACTION_GLIDE::end
};
typedef char check_YsPlayerParamRec_c[(offsetof(YsPlayerParamRec, turn_speed) == 0xc) ? 1 : -1];
