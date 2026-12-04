// Layout of the kn::Friend object (and helpers) used by the functions in unit_0010f338.cpp.
// Names come from the kn__Friend__* getter/setter that uses each field; unclear fields are named by offset.
#ifndef UNIT_0010F338_STRUCTS_HPP
#define UNIT_0010F338_STRUCTS_HPP
#include "../common/types.h"
#include <stddef.h>

#define U10F338_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// Object at Friend+0x0c; kind is compared with 0, 31 and 32.
struct FrKind {
    s32 field_0;
    s32 kind;  // +0x04
};

// Status sheet at Friend+0x48c (checkHpRatio / checkMpRatio).
struct FrSheet {
    s32 hp;              // +0x000
    s32 max_hp;          // +0x004
    u8 pad_8[0x180 - 0x8];
    s32 mp;              // +0x180
    s32 max_mp;          // +0x184
};
U10F338_CHECK(FrSheet, max_hp, 0x4);
U10F338_CHECK(FrSheet, mp, 0x180);
U10F338_CHECK(FrSheet, max_mp, 0x184);

// Range entry tested by kn__Friend__isInActionRange (flags bits pick which tests run).
struct FrActRange {
    u8 pad_0[0xc];
    u32 flags;     // +0x0c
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
    f32 x;         // +0x00
    u8 pad_4[0x2c - 0x4];
    f32 field_2c;  // +0x2c
};
U10F338_CHECK(FrRelPos, field_2c, 0x2c);

struct FrObj {
    u8 pad_0[0xc];
    FrKind* kind;                 // +0x00c
    u8 pad_10[0x160 - 0x10];
    u32 flags_160;                // +0x160
    u8 pad_164[0x390 - 0x164];
    u32 field_390;                // +0x390
    u8 pad_394[0x48c - 0x394];
    FrSheet* sheet;               // +0x48c
    u8 pad_490[0x7f8 - 0x490];
    u32 flags_7f8;                // +0x7f8
    u8 pad_7fc[0xb7c - 0x7fc];
    u32 flags;                    // +0xb7c  (0x80 movement, 0x400 system wish dir, 0x4000 inertia)
    u8 pad_b80[0xbf0 - 0xb80];
    f32 field_bf0;                // +0xbf0
    u8 pad_bf4[0xc00 - 0xbf4];
    u32 movement[4];              // +0xc00
    u8 pad_c10[0xc20 - 0xc10];
    u32 inertia[4];               // +0xc20
    u8 pad_c30[0xc60 - 0xc30];
    u32* action;                  // +0xc60
    u8 pad_c64[0xcd4 - 0xc64];
    f32 action_timer;             // +0xcd4
    u8 pad_cd8[0xce4 - 0xcd8];
    u32 emergency_target;         // +0xce4
    u8 pad_ce8[0xcf0 - 0xce8];
    u32 field_cf0;                // +0xcf0
};
U10F338_CHECK(FrObj, kind, 0xc);
U10F338_CHECK(FrObj, flags_160, 0x160);
U10F338_CHECK(FrObj, field_390, 0x390);
U10F338_CHECK(FrObj, sheet, 0x48c);
U10F338_CHECK(FrObj, flags_7f8, 0x7f8);
U10F338_CHECK(FrObj, flags, 0xb7c);
U10F338_CHECK(FrObj, field_bf0, 0xbf0);
U10F338_CHECK(FrObj, movement, 0xc00);
U10F338_CHECK(FrObj, inertia, 0xc20);
U10F338_CHECK(FrObj, action, 0xc60);
U10F338_CHECK(FrObj, action_timer, 0xcd4);
U10F338_CHECK(FrObj, emergency_target, 0xce4);
U10F338_CHECK(FrObj, field_cf0, 0xcf0);

#endif
