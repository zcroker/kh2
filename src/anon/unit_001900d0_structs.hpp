/*
 * Targets (YS::TARGET). Views of a fixed target point object, of YS::COLLISION as the target code
 * fills it, and of the object record whose value scales the auto lock-on range. Used by
 * unit_001900d0.cpp.
 */
// Struct views used by unit_001900d0 (YS::TARGET helpers).
#pragma once
#include "../common/types.h"
#include <stddef.h>

// Object a YS::TARGET keeps in m_8 (a fixed target point): position at 0xe0 and two floats
// passed to func_0018a958 when a collision is made from it.
struct YsTargetPoint {
    u8 pad_00[0xe0];
    f32 pos[4];          // 0xe0 (copied with lq/sq)
    u8 pad_f0[0x10];
    f32 field_100;       // 0x100
    f32 field_104;       // 0x104
};
typedef char check_YsTargetPoint_pos[(offsetof(YsTargetPoint, pos) == 0xe0) ? 1 : -1];
typedef char check_YsTargetPoint_100[(offsetof(YsTargetPoint, field_100) == 0x100) ? 1 : -1];

// YS::COLLISION as the TARGET::make_*collision functions fill it.
struct YsCollisionPos {
    u8 pad_00[0x10];
    f32 pos[4];          // 0x10 position; pos[3] is set to 1.0
};
typedef char check_YsCollisionPos_pos[(offsetof(YsCollisionPos, pos) == 0x10) ? 1 : -1];

// Record at YS::OBJ+0x130; the float at 0x5c scales the auto lock-on range.
struct YsObjParam130 {
    u8 pad_00[0x5c];
    f32 auto_lockon_range;        // 0x5c
};
typedef char check_YsObjParam130_5c[(offsetof(YsObjParam130, auto_lockon_range) == 0x5c) ? 1 : -1];
