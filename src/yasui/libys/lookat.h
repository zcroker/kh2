#pragma once
// Memory layout of a YS::LOOKAT object (head/eye look-at control). It sits at +0x4a0 of a
// YS::OBJ (YsPartyObj::field_4a0). Only the fields lookat.cpp touches are named.

#include "../../common/types.h"
#include <stddef.h>

#define YS_LOOKAT_CHECK(f, off) typedef char check_YsLookAt_##f[(offsetof(YsLookAt, f) == (off)) ? 1 : -1]

struct YsLookAt {
    u32 owner;               // 0x00 owning YS::OBJ
    s32 mode;                // 0x04 0 off, 1 position (start), 2 object (start_2), 3 direction (start_dir)
    u32 field_8;             // 0x08 last argument of the start functions
    s32 field_c;             // 0x0c negative: look-at disabled
    f32 fade_10[2];          // 0x10 YS::FADE (word 0 is the weight)
    u8 pad_0x18[0x8];
    f32 pos_20[4];           // 0x20 target position (start)
    u32 target_30;           // 0x30 target YS::OBJ (start_2)
    u8 pad_0x34[0xc];
    f32 dir_40[4];           // 0x40 direction (start_2)
    f32 field_50;            // 0x50
};
YS_LOOKAT_CHECK(mode, 0x4);
YS_LOOKAT_CHECK(field_c, 0xc);
YS_LOOKAT_CHECK(fade_10, 0x10);
YS_LOOKAT_CHECK(pos_20, 0x20);
YS_LOOKAT_CHECK(target_30, 0x30);
YS_LOOKAT_CHECK(dir_40, 0x40);
YS_LOOKAT_CHECK(field_50, 0x50);
