#ifndef UNIT_002EAF38_STRUCTS_HPP
#define UNIT_002EAF38_STRUCTS_HPP
// YS::OBJ (the player riding the skateboard) as seen through raw offsets in unit_002eaf38.cpp.
// Only fields this unit touches are named; everything else is padding.
#include "../common/types.h"

#define U2EAF38_OFFSETOF(T, f) ((u32)&((T*)0)->f)
#define U2EAF38_CHECK(T, f, off) typedef char check_##T##_##f[(U2EAF38_OFFSETOF(T, f) == (off)) ? 1 : -1]

// Current action object at TsSkateObj.action (0x0c); called through its vtable.
struct TsSkateAction {
    void** vt;                 // 0x00
    s32 id;                    // 0x04 action id (compared with the ids passed to change_action)
};

// YS::MOTION embedded at TsSkateObj.motion (0x140); passed to the YS__MOTION__* calls.
struct TsSkateMotion {
    u8 pad_0x0[0x14];
    s32 id;                    // 0x14 current motion id
    u8 pad_0x18[0x20 - 0x18];
    u32 flags;                 // 0x20
};

struct TsSkateObj {
    u8 pad_0x0[0xc];
    TsSkateAction* action;     // 0x00c
    u8 pad_0x10[0x20 - 0x10];
    f32 field_20[4];           // 0x020 quadword, zeroed when the ride starts/stops
    u8 pad_0x30[0xd0 - 0x30];
    f32 field_d0;              // 0x0d0
    f32 field_d4;              // 0x0d4
    u8 pad_0xd8[0x100 - 0xd8];
    s32 field_100;             // 0x100 motion id passed to Ts__skateboard_motion_change
    s32 field_104;             // 0x104 motion id passed to Ts__skateboard_motion_change
    u32 flags_108;             // 0x108
    u32 flags_10c;             // 0x10c
    f32 field_110;             // 0x110
    f32 field_114;             // 0x114
    f32 field_118;             // 0x118
    f32 field_11c;             // 0x11c
    u8 pad_0x120[0x12c - 0x120];
    f32* field_12c;            // 0x12c table of 4 floats copied to 0x110/0x114/0x118/0x11c
    u8 pad_0x130[0x140 - 0x130];
    TsSkateMotion motion;      // 0x140
    u8 pad_0x164[0x23c - 0x164];
    u8* field_23c;             // 0x23c returned by skateboard_get_field_23c; has its own motion at +0x140
    u8 pad_0x240[0x508 - 0x240];
    void* path;                // 0x508 Ti::Path
    u8 pad_0x50c[0x514 - 0x50c];
    u8 field_514;              // 0x514
    u8 pad_0x515[0x588 - 0x515];
    u32 flags_588;             // 0x588
    u8 pad_0x58c[0x860 - 0x58c];
    f32 field_860[4];          // 0x860 quadword
    u8 pad_0x870[0x8a0 - 0x870];
    f32 field_8a0[4];          // 0x8a0 quadword
    u8 pad_0x8b0[0x9b0 - 0x8b0];
    f32 field_9b0;             // 0x9b0
    u8 pad_0x9b4[0xb44 - 0x9b4];
    s32 field_b44;             // 0xb44
    u8 pad_0xb48[0xb4c - 0xb48];
    s32 field_b4c;             // 0xb4c unit group id passed to YS__UNIT_GROUP__Search
};

U2EAF38_CHECK(TsSkateAction, id, 0x4);
U2EAF38_CHECK(TsSkateMotion, id, 0x14);
U2EAF38_CHECK(TsSkateMotion, flags, 0x20);
U2EAF38_CHECK(TsSkateObj, action, 0xc);
U2EAF38_CHECK(TsSkateObj, field_20, 0x20);
U2EAF38_CHECK(TsSkateObj, field_d0, 0xd0);
U2EAF38_CHECK(TsSkateObj, field_100, 0x100);
U2EAF38_CHECK(TsSkateObj, flags_108, 0x108);
U2EAF38_CHECK(TsSkateObj, flags_10c, 0x10c);
U2EAF38_CHECK(TsSkateObj, field_110, 0x110);
U2EAF38_CHECK(TsSkateObj, field_11c, 0x11c);
U2EAF38_CHECK(TsSkateObj, field_12c, 0x12c);
U2EAF38_CHECK(TsSkateObj, motion, 0x140);
U2EAF38_CHECK(TsSkateObj, field_23c, 0x23c);
U2EAF38_CHECK(TsSkateObj, path, 0x508);
U2EAF38_CHECK(TsSkateObj, field_514, 0x514);
U2EAF38_CHECK(TsSkateObj, flags_588, 0x588);
U2EAF38_CHECK(TsSkateObj, field_860, 0x860);
U2EAF38_CHECK(TsSkateObj, field_8a0, 0x8a0);
U2EAF38_CHECK(TsSkateObj, field_9b0, 0x9b0);
U2EAF38_CHECK(TsSkateObj, field_b44, 0xb44);
U2EAF38_CHECK(TsSkateObj, field_b4c, 0xb4c);

#endif
