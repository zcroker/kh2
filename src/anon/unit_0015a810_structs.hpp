/*
 * On-screen billboards (dk::BILLBOARD_*), short messages shown in the field. The base is a
 * dk::Obj2D with a message and a countdown timer; the place billboard is a dk::Sprite with an
 * image; the "disable reason" billboard is a dk::SpriteMessage with a timer. Used by
 * unit_0015a810.cpp.
 */
#pragma once
// dk::BILLBOARD objects used by unit_0015a810.cpp.
#include "../common/types.h"
#include "../harata/libdk/sprite.hpp"

#define U15A810_OFF(T, f) ((u32)&((T*)0)->f)
#define U15A810_CHECK(T, f, off) typedef char check_##T##_##f[(U15A810_OFF(T, f) == (off)) ? 1 : -1]

// dk::BILLBOARD_BASE: a dk::Obj2D (created by func_001391c8) with a message and a timer.
struct DkBillboardBase {
    u8 obj2d[0x18];     // 0x00 dk::Obj2D
    u32 msg;            // 0x18 message drawn by YS__MESSAGEDRAW__Draw
    f32 timer;          // 0x1c counts down by dk_vsync_frame_time
    u32 field_20;       // 0x20
};
U15A810_CHECK(DkBillboardBase, msg, 0x18);
U15A810_CHECK(DkBillboardBase, timer, 0x1c);
U15A810_CHECK(DkBillboardBase, field_20, 0x20);

// dk::BILLBOARD (place): a dk::Sprite with a YI::IMAGE at 0x1a0.
struct DkBillboardPlace {
    DkSprite sprite;  // 0x000
    u8 pad198[8];
    u8 image[0x20];           // 0x1a0 YI::IMAGE (size not known)
};
U15A810_CHECK(DkBillboardPlace, image, 0x1a0);

// dk::BILLBOARD_DISABLE_REASON: a dk::SpriteMessage with a timer.
struct DkBillboardDisableReason {
    DkSpriteMessage msg;  // 0x000 (field_1ac set to 1 on create)
    f32 timer;                    // 0x1b4 20000.0f means stopped
};
typedef char check_DkBillboardDisableReason_1ac[(U15A810_OFF(DkBillboardDisableReason, msg.font_type) == 0x1ac) ? 1 : -1];
U15A810_CHECK(DkBillboardDisableReason, timer, 0x1b4);
