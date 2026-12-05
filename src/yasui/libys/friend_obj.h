#pragma once

#include "../../common/types.h"

// Memory layout of a YS::FRIEND object (a YS::PARTY with friend fields after it), as seen from
// friend.cpp. Only the fields friend.cpp touches are named; the rest is padding.

#define YS_FRIEND_OFFSETOF(T, f) ((u32)&((T*)0)->f)
#define YS_FRIEND(p) ((YsFriendObj*)(p))
#define YS_FRIEND_CHECK(T, f, off) typedef char check_##T##_##f[(YS_FRIEND_OFFSETOF(T, f) == (off)) ? 1 : -1]

// The object at YsFriendObj.field_c (only its flag word is read).
struct YsFriendSub {
    u8 pad_0x0[8];
    u32 flags_8;  // 0x08 bit 2 tested by the stun idle check
};
YS_FRIEND_CHECK(YsFriendSub, flags_8, 0x8);

// The record at YsFriendObj.field_12c.
struct YsFriendRec {
    u8 pad_0x0[0x18];
    f32 field_18;  // 0x18 stun time, scaled into YsFriendObj.stun_timer on death
};
YS_FRIEND_CHECK(YsFriendRec, field_18, 0x18);

// The record returned by func_00177860.
struct YsFriendInfo {
    u8 pad_0x0[0x10];
    u32 flags_10;  // 0x10
    u8 pad_0x14[0x48];
    f32 field_5c;  // 0x5c
};
YS_FRIEND_CHECK(YsFriendInfo, flags_10, 0x10);
YS_FRIEND_CHECK(YsFriendInfo, field_5c, 0x5c);

// The global table at ys_pref_player (fields read by friend.cpp).
struct YsFriendCfg {
    u8 pad_0x0[0x54];
    f32 field_54;   // 0x54
    f32 field_58;   // 0x58
    f32 field_5c;   // 0x5c
    u8 pad_0x60[0x108];
    f32 field_168;  // 0x168 auto-heal interval
};
YS_FRIEND_CHECK(YsFriendCfg, field_54, 0x54);
YS_FRIEND_CHECK(YsFriendCfg, field_58, 0x58);
YS_FRIEND_CHECK(YsFriendCfg, field_5c, 0x5c);
YS_FRIEND_CHECK(YsFriendCfg, field_168, 0x168);

// An object whose u16 at 0x4c is read as a form/kind id (func_0016e920 result, YS__FRIEND__Appear arg).
struct YsFriendEntry {
    u8 pad_0x0[0x4c];
    u16 field_4c;  // 0x4c
};
YS_FRIEND_CHECK(YsFriendEntry, field_4c, 0x4c);

// A YS::SHEET part (from YS__SHEET__AllocPart).
struct YsFriendSheet {
    u8 pad_0x0[0x1dc];
    u32 flags_1dc;  // 0x1dc bit 0x10 enables auto-heal
};
YS_FRIEND_CHECK(YsFriendSheet, flags_1dc, 0x1dc);

// The motion sub-object embedded at YsFriendObj.motion (0x140).
struct YsFriendMotion {
    u8 pad_0x0[0x14];
    s32 field_14;  // 0x14 motion number (54/55 = stun motions)
};
YS_FRIEND_CHECK(YsFriendMotion, field_14, 0x14);

// The object func_001a1540 returns (stored in YsFriendObj.sheet).
struct YsFriendSheetObj {
    u8 pad_0x0[0x25c];
    u8* field_25c;  // 0x25c set to the friend that owns it
};
YS_FRIEND_CHECK(YsFriendSheetObj, field_25c, 0x25c);

struct YsFriendObj {
    u32 vt;                  // 0x000 vtable (D_0034ebc8)
    u8 pad_0x4[8];
    YsFriendSub* field_c;    // 0x00c
    u8 pad_0x10[0xfc];
    u32 flags_10c;           // 0x10c
    u8 pad_0x110[0x1c];
    YsFriendRec* field_12c;  // 0x12c
    u8 pad_0x130[0x10];
    YsFriendMotion motion;   // 0x140 motion sub-object (YS__MOTION__start_2, func_0017f540)
    u8 pad_0x158[8];
    u32 flags_160;           // 0x160
    u8 pad_0x164[0x1c];
    s32 field_180;           // 0x180
    u8 pad_0x184[0x30];
    f32 field_1b4;           // 0x1b4
    u8 pad_0x1b8[0x2d4];
    u8* sheet;               // 0x48c YS::SHEET
    u8 pad_0x490[0xe0];
    u8* field_570;           // 0x570 another object
    u8 pad_0x574[0x14];
    u32 flags_588;           // 0x588
    u8 pad_0x58c[0x1dc];
    u32 flags_768;           // 0x768
    u8 pad_0x76c[0x8c];
    u32 flags_7f8;           // 0x7f8 bit 4 = stunned
    u8 pad_0x7fc[0x2e8];
    s32 field_ae4;           // 0xae4
    u8 pad_0xae8[0xc];
    u8 field_af4;            // 0xaf4
    u8 pad_0xaf5[3];
    u32 weapon[2];           // 0xaf8 weapons (YS__PARTY__set_weapon, YS__WEAPON__force_destroy)
    u8 pad_0xb00[0x38];
    u32 field_b38;           // 0xb38
    f32 follow_angle;        // 0xb3c this friend's follow angle offset (+/- s_followAngle)
    f32 stun_timer;          // 0xb40 counts down while stunned
    s32 pax;                 // 0xb44 effect handle from ryj__PAX__start
    s32 slot;                // 0xb48 index in the 2-slot friend table
    u8 field_b4c;            // 0xb4c
    u8 pad_0xb4d[3];
};
YS_FRIEND_CHECK(YsFriendObj, field_c, 0xc);
YS_FRIEND_CHECK(YsFriendObj, flags_10c, 0x10c);
YS_FRIEND_CHECK(YsFriendObj, field_12c, 0x12c);
YS_FRIEND_CHECK(YsFriendObj, field_180, 0x180);
YS_FRIEND_CHECK(YsFriendObj, field_1b4, 0x1b4);
YS_FRIEND_CHECK(YsFriendObj, field_ae4, 0xae4);
YS_FRIEND_CHECK(YsFriendObj, field_af4, 0xaf4);
YS_FRIEND_CHECK(YsFriendObj, motion, 0x140);
YS_FRIEND_CHECK(YsFriendObj, flags_160, 0x160);
YS_FRIEND_CHECK(YsFriendObj, sheet, 0x48c);
YS_FRIEND_CHECK(YsFriendObj, field_570, 0x570);
YS_FRIEND_CHECK(YsFriendObj, flags_588, 0x588);
YS_FRIEND_CHECK(YsFriendObj, flags_768, 0x768);
YS_FRIEND_CHECK(YsFriendObj, flags_7f8, 0x7f8);
YS_FRIEND_CHECK(YsFriendObj, weapon, 0xaf8);
YS_FRIEND_CHECK(YsFriendObj, field_b38, 0xb38);
YS_FRIEND_CHECK(YsFriendObj, follow_angle, 0xb3c);
YS_FRIEND_CHECK(YsFriendObj, stun_timer, 0xb40);
YS_FRIEND_CHECK(YsFriendObj, pax, 0xb44);
YS_FRIEND_CHECK(YsFriendObj, slot, 0xb48);
YS_FRIEND_CHECK(YsFriendObj, field_b4c, 0xb4c);
typedef char check_size_YsFriendObj[(sizeof(YsFriendObj) == 0xb50) ? 1 : -1];
