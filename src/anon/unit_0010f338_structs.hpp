/*
 * System overview (header): Layout of the kn::Friend object (and helpers) used by the functions in
 *   unit_0010f338.cpp. Names come from the kn__Friend__* getter/setter that uses each field;
 *   unclear fields are named by offset.
 * Used by: src/anon/unit_0010f338.cpp.
 * Types: FrKind, FrActRange, FrRelPos, FrObj.
 */
// Layout of the kn::Friend object (and helpers) used by the functions in unit_0010f338.cpp.
// Names come from the kn__Friend__* getter/setter that uses each field; unclear fields are named by offset.
#ifndef UNIT_0010F338_STRUCTS_HPP
#define UNIT_0010F338_STRUCTS_HPP
#include "../common/types.h"
#include "../yasui/libys/obj_obj.h"
#include <stddef.h>
#include "../yasui/libys/sheet_obj.h"

#define U10F338_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// Object at Friend+0x0c; kind is compared with 0, 31 and 32.
struct FrKind {
    s32 field_0;
    s32 kind;  // +0x04 friend kind id (0, 31 and 32 are special cases)
};

// Range entry tested by kn__Friend__isInActionRange (flags bits pick which tests run).
struct FrActRange {
    u8 pad_0[0xc];
    u32 flags;     // +0x0c bits pick which range tests run
    f32 field_10;  // +0x10
    f32 field_14;  // +0x14
    f32 field_18;  // +0x18
    f32 field_1c;  // +0x1c
    u8 pad_20[0x2c - 0x20];
    f32 field_2c;  // +0x2c
    f32 field_30;  // +0x30
    f32 field_34;  // +0x34
    f32 field_38;  // +0x38
};
U10F338_CHECK(FrActRange, flags, 0xc);
U10F338_CHECK(FrActRange, field_1c, 0x1c);
U10F338_CHECK(FrActRange, field_2c, 0x2c);
U10F338_CHECK(FrActRange, field_38, 0x38);

// Relative position block passed to kn__Friend__isInActionRange (Friend+0xbb0).
struct FrRelPos {
    f32 x;         // +0x00 relative x position
    u8 pad_4[0x2c - 0x4];
    f32 field_2c;  // +0x2c
};
U10F338_CHECK(FrRelPos, field_2c, 0x2c);

struct FrObj : YsObj {
    u8 pad_0x9b4[0x1c8];
    u32 flags;                    // +0xb7c  (0x80 movement, 0x400 system wish dir, 0x4000 inertia)
    u8 pad_0xb80[0x70];
    f32 field_bf0;                // +0xbf0
    u8 pad_0xbf4[0xc];
    u32 movement[4];              // +0xc00 movement vector (quadword)
    u8 pad_0xc10[0x10];
    u32 inertia[4];               // +0xc20 inertia vector (quadword)
    u8 pad_0xc30[0x30];
    u32* action;                  // +0xc60 current action record
    u8 pad_0xc64[0x70];
    f32 action_timer;             // +0xcd4 time spent in the current action, in frames
    u8 pad_0xcd8[0xc];
    u32 emergency_target;         // +0xce4 object the friend rushes to in an emergency, 0 = none
    u8 pad_0xce8[0x8];
    u32 field_cf0;                // +0xcf0
};
U10F338_CHECK(FrObj, flags, 0xb7c);
U10F338_CHECK(FrObj, field_bf0, 0xbf0);
U10F338_CHECK(FrObj, movement, 0xc00);
U10F338_CHECK(FrObj, inertia, 0xc20);
U10F338_CHECK(FrObj, action, 0xc60);
U10F338_CHECK(FrObj, action_timer, 0xcd4);
U10F338_CHECK(FrObj, emergency_target, 0xce4);
U10F338_CHECK(FrObj, field_cf0, 0xcf0);

#endif
