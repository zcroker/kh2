/*
 * System overview: the prize object (YS::PRIZEBOX, probably orbs, munny and item drops).
 * What it models: a 0x9f0-byte YS::OBJ made by YS__PRIZEBOX__Appear: item id, scale, the
 * fly-to-getter time, the offset at pickup, state bits (landed, taken), bounce count and the
 * object that picks it up.
 * Main struct: YsPrizeBox.
 */
#pragma once
// YS::PRIZEBOX field layout: the one shared definition (moved from unit_001bc568_obj.h).
#include "../../common/types.h"
#include "obj_obj.h"

#define YS_PRIZEBOX_CHECK(T, f, off) typedef char check_##T##_##f[(((u32)&((T*)0)->f) == (off)) ? 1 : -1]

struct YsCmdObj;         // the object that picks the box up (unit_001bc568_obj.h)

// YS::PRIZEBOX (a YS::OBJ, 0x9f0 bytes, allocated by YS__PRIZEBOX__Appear).
struct YsPrizeBox : YsObj {
    u32 item;                   // 0x9b4 item id
    f32 scale_base;             // 0x9b8
    f32 time;                   // 0x9bc fly-to-getter time left
    f32 time_max;               // 0x9c0
    u8 pad_0x9c4[0xc];
    f32 dir[4];                 // 0x9d0 offset from the getter at pickup
    u32 state;                  // 0x9e0 bits (1: landed, 4: taken)
    s32 bounce;                 // 0x9e4 bounce count
    YsCmdObj* getter;           // 0x9e8
    u8 pad_0x9ec[0x4];
};
YS_PRIZEBOX_CHECK(YsPrizeBox, item, 0x9b4);
YS_PRIZEBOX_CHECK(YsPrizeBox, time_max, 0x9c0);
YS_PRIZEBOX_CHECK(YsPrizeBox, dir, 0x9d0);
YS_PRIZEBOX_CHECK(YsPrizeBox, getter, 0x9e8);
typedef char check_YsPrizeBox_size[(sizeof(YsPrizeBox) == 0x9f0) ? 1 : -1];

