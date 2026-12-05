#pragma once

#include "../../common/types.h"
#include "obj_obj.h"
#include "sheet_obj.h"

// Memory layout of a YS::FRIEND object (a YS::PARTY with friend fields after it), as seen from
// friend.cpp. Only the fields friend.cpp touches are named; the rest is padding.

#define YS_FRIEND_OFFSETOF(T, f) ((u32)&((T*)0)->f)
#define YS_FRIEND(p) ((YsFriendObj*)(p))
#define YS_FRIEND_CHECK(T, f, off) typedef char check_##T##_##f[(YS_FRIEND_OFFSETOF(T, f) == (off)) ? 1 : -1]

// The object at YsFriendObj.field_c (only its flag word is read).
struct YsFriendSub {
    u32 field_0;  // 0x00
    s32 field_4;  // 0x04 (returned by the script trap func_002e8f38)
    u32 flags_8;  // 0x08 bit 2 tested by the stun idle check
};
YS_FRIEND_CHECK(YsFriendSub, field_4, 0x4);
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

// The motion sub-object embedded at YsFriendObj.motion (0x140).
struct YsFriendMotion {
    u8 pad_0x0[0x14];
    s32 field_14;  // 0x14 motion number (54/55 = stun motions)
};
YS_FRIEND_CHECK(YsFriendMotion, field_14, 0x14);

struct YsFriendObj : YsObj {
    u8 pad_0x9b4[0x130];
    s32 field_ae4;           // 0xae4
    u8 pad_0xae8[0xc];
    u8 field_af4;            // 0xaf4
    u8 pad_0xaf5[0x3];
    u32 weapon[2];           // 0xaf8 weapons (YS__PARTY__set_weapon, YS__WEAPON__force_destroy)
    u8 pad_0xb00[0x38];
    u32 field_b38;           // 0xb38
    f32 follow_angle;        // 0xb3c this friend's follow angle offset (+/- s_followAngle)
    f32 stun_timer;          // 0xb40 counts down while stunned
    s32 pax;                 // 0xb44 effect handle from ryj__PAX__start
    s32 slot;                // 0xb48 index in the 2-slot friend table
    u8 field_b4c;            // 0xb4c
    u8 pad_0xb4d[0x3];
};
YS_FRIEND_CHECK(YsFriendObj, field_ae4, 0xae4);
YS_FRIEND_CHECK(YsFriendObj, field_af4, 0xaf4);
YS_FRIEND_CHECK(YsFriendObj, weapon, 0xaf8);
YS_FRIEND_CHECK(YsFriendObj, field_b38, 0xb38);
YS_FRIEND_CHECK(YsFriendObj, follow_angle, 0xb3c);
YS_FRIEND_CHECK(YsFriendObj, stun_timer, 0xb40);
YS_FRIEND_CHECK(YsFriendObj, pax, 0xb44);
YS_FRIEND_CHECK(YsFriendObj, slot, 0xb48);
YS_FRIEND_CHECK(YsFriendObj, field_b4c, 0xb4c);
typedef char check_size_YsFriendObj[(sizeof(YsFriendObj) == 0xb50) ? 1 : -1];
