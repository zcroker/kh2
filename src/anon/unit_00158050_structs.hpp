/*
 * System overview (header): Field layouts for the dk gauge parts in unit_00158050.cpp
 *   (dk::GAUGE_ONE, dk::GAUGE_PARTY). Only offsets seen in that file are named; names say how the
 *   code uses a field.
 * Used by: src/anon/unit_00158050.cpp.
 * Types: DkGaugeOneLayout, DkGaugePartyLayout.
 */
#pragma once
// Field layouts for the dk gauge parts in unit_00158050.cpp (dk::GAUGE_ONE, dk::GAUGE_PARTY).
// Only offsets seen in that file are named; names say how the code uses a field.

#include "../common/types.h"
#include "unit_0014ecb8_structs.hpp"
#include "unit_00185d10_obj.h"
#include <stddef.h>

// dk::GAUGE_ONE: a dk::Sprite with a draw Z after the sprite body.
struct DkGaugeOneLayout {
    DkSprite sprite;  // 0x0
    u32 draw_z;             // 0x198, 0 = draw with the sprite's own Z (passed to YI__SPRITE__SetDrawZ)
};
typedef char check_DkGaugeOneLayout_draw_z[(offsetof(DkGaugeOneLayout, draw_z) == 0x198) ? 1 : -1];

// dk::GAUGE_PARTY head.
struct DkGaugePartyLayout {
    void* vtbl;             // 0x0
    u8 pad_4[0x14];
    u32 hp_status;          // 0x18, 0 = normal, 1 = alert (func_00166cc8), 2 = dead
    u32 prev_hp_status;     // 0x1c, hp_status before the last calcHPStatus
    u8 field_20;            // 0x20
    u8 mp_drive;            // 0x21, last YS__SHEET__is_mpdrive result
    u8 pad_22[2];
    u32 field_24;           // 0x24, first word of the object's sheet at create
    u32 field_28;           // 0x28, same value as field_24 at create
    u32 group_base;         // 0x2c, create arg 3; getGroup = group_base + slot + 3
    u32 slot;               // 0x30, create arg 2
    YsBtlObj* obj;          // 0x34, the party member (0 = none)
};
typedef char check_DkGaugePartyLayout_hp_status[(offsetof(DkGaugePartyLayout, hp_status) == 0x18) ? 1 : -1];
typedef char check_DkGaugePartyLayout_mp_drive[(offsetof(DkGaugePartyLayout, mp_drive) == 0x21) ? 1 : -1];
typedef char check_DkGaugePartyLayout_obj[(offsetof(DkGaugePartyLayout, obj) == 0x34) ? 1 : -1];
