/*
 * System overview (header): Layouts used through raw offsets in unit_00114a90.cpp
 *   (kn::FriendPersonality subclasses, kn::Stitch). Names are by use where clear, otherwise by
 *   offset.
 * Used by: src/anon/unit_00114a90.cpp.
 * Types: Arg115128Sub, Arg115128, KnStitchView.
 */
// Layouts used through raw offsets in unit_00114a90.cpp (kn::FriendPersonality subclasses, kn::Stitch).
// Names are by use where clear, otherwise by offset.
#ifndef UNIT_00114A90_STRUCTS_HPP
#define UNIT_00114A90_STRUCTS_HPP
#include "../common/types.h"
#include "../naka/libkn/friend_personality_obj.h"
#include <stddef.h>

#define U114A90_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// Second argument of func_00115128.
struct Arg115128Sub {
    u16 field_0;
    u16 field_2;        // 0x02, checked for 0x2dc/0x2dd
};
struct Arg115128 {
    u8 pad_0[0x20];
    Arg115128Sub* sub;  // 0x20
};
U114A90_CHECK(Arg115128Sub, field_2, 0x2);
U114A90_CHECK(Arg115128, sub, 0x20);

// kn::Stitch fields read by updateYawFromDir / isNearTarget.
struct KnStitchView {
    u8 pad_0[0x628];
    f32 move_speed;      // 0x628, distance limit (scaled by the frame time)
    f32 turn_speed;      // 0x62c, angle limit (scaled by the frame time)
    u8 pad_630[0x10];
    f32 field_640[4];   // 0x640, quadword
    f32 move_target[3]; // 0x650, written by kn__Stitch__calc_move_target
    f32 field_65c;      // 0x65c, set from field_660/field_664 by updateYawFromDir
    f32 field_660;      // 0x660
    f32 field_664;      // 0x664
};
U114A90_CHECK(KnStitchView, move_speed, 0x628);
U114A90_CHECK(KnStitchView, field_640, 0x640);
U114A90_CHECK(KnStitchView, move_target, 0x650);
U114A90_CHECK(KnStitchView, field_65c, 0x65c);
U114A90_CHECK(KnStitchView, field_664, 0x664);

#endif
