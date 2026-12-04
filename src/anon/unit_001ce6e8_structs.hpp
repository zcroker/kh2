#ifndef UNIT_001CE6E8_STRUCTS_HPP
#define UNIT_001CE6E8_STRUCTS_HPP
#include "../common/types.h"
#include <stddef.h>

// YS OBJ (game object; player, TRPLAYER). Only the fields used in unit_001ce6e8.cpp.
struct YsObjParam {            // pointed to by YsObj::param (+0x12c)
    u8 pad_0x0[0x24];
    f32 field_24;              // copied into YsObj::field_10[3] while jumping
    f32 field_28;
    f32 field_2c;
};

struct YsObj {
    void* vtable;              // 0x000
    u8 pad_0x4[0xc];
    f32 field_10[4];           // 0x010 direction vector (set from YS__OBJ__get_wish_dir); [3] = speed
    u8 pad_0x20[0x10c - 0x20];
    u32 flags_10c;             // 0x10c bit flags (0x10, 0x40000, 0x80000)
    f32 field_110;             // 0x110
    u8 pad_0x114[0x12c - 0x114];
    YsObjParam* param;         // 0x12c
    u8 pad_0x130[0x140 - 0x130];
    u8 motion[0x20];           // 0x140 motion block (passed to YS__MOTION__*)
    u32 flags_160;             // 0x160
    u8 pad_0x164[0x550 - 0x164];
    f32 field_550[4];          // 0x550 vector
    u8 pad_0x560[0x58c - 0x560];
    u32 flags_58c;             // 0x58c
    u8 pad_0x590[0xa30 - 0x590];
    f32 field_a30;             // 0xa30
    u8 pad_0xa34[0xa3c - 0xa34];
    f32 field_a3c;             // 0xa3c
    u8 pad_0xa40[0xb44 - 0xa40];
    YsObj* field_b44;          // 0xb44
    u8 pad_0xb48[0xb68 - 0xb48];
    u32 field_b68;             // 0xb68
    YsObj* attached;           // 0xb6c object found by YS__OBJ__SearchByEntry and attached
    s32 turn_state;            // 0xb70 set by YS__LIGHTCYCLE__check_turn (1 / 2)
    u8 singleton_se[4];        // 0xb74 YS SINGLETON_SE sub-object (size unknown)
} __attribute__((aligned(16)));

typedef char check_YsObj_10[(offsetof(YsObj, field_10) == 0x10) ? 1 : -1];
typedef char check_YsObj_10c[(offsetof(YsObj, flags_10c) == 0x10c) ? 1 : -1];
typedef char check_YsObj_110[(offsetof(YsObj, field_110) == 0x110) ? 1 : -1];
typedef char check_YsObj_12c[(offsetof(YsObj, param) == 0x12c) ? 1 : -1];
typedef char check_YsObj_140[(offsetof(YsObj, motion) == 0x140) ? 1 : -1];
typedef char check_YsObj_160[(offsetof(YsObj, flags_160) == 0x160) ? 1 : -1];
typedef char check_YsObj_550[(offsetof(YsObj, field_550) == 0x550) ? 1 : -1];
typedef char check_YsObj_58c[(offsetof(YsObj, flags_58c) == 0x58c) ? 1 : -1];
typedef char check_YsObj_a30[(offsetof(YsObj, field_a30) == 0xa30) ? 1 : -1];
typedef char check_YsObj_a3c[(offsetof(YsObj, field_a3c) == 0xa3c) ? 1 : -1];
typedef char check_YsObj_b44[(offsetof(YsObj, field_b44) == 0xb44) ? 1 : -1];
typedef char check_YsObj_b68[(offsetof(YsObj, field_b68) == 0xb68) ? 1 : -1];
typedef char check_YsObj_b6c[(offsetof(YsObj, attached) == 0xb6c) ? 1 : -1];
typedef char check_YsObj_b70[(offsetof(YsObj, turn_state) == 0xb70) ? 1 : -1];
typedef char check_YsObj_b74[(offsetof(YsObj, singleton_se) == 0xb74) ? 1 : -1];
typedef char check_YsObjParam_24[(offsetof(YsObjParam, field_24) == 0x24) ? 1 : -1];
typedef char check_YsObjParam_2c[(offsetof(YsObjParam, field_2c) == 0x2c) ? 1 : -1];

// YS LIGHTCYCLE state (D_003521d0), 60 bytes (YS__LIGHTCYCLE__Init allocates 60).
struct LightCycle {
    s32 state;                 // 0x00 0..3
    u32 sides;                 // 0x04 bit 0 / bit 1: per-side enable, passed to Tz__Mg2DTron__CreateSeq
    u32 req;                   // 0x08 bit 0 / bit 1 requests
    u8 tron[40];               // 0x0c Tz::Mg2DTron
    u32 field_34;              // 0x34 value for req bit 0 (returned for state 1..2)
    u32 field_38;              // 0x38 value for req bit 1 (returned for state 3)
};
typedef char check_LightCycle_4[(offsetof(LightCycle, sides) == 0x4) ? 1 : -1];
typedef char check_LightCycle_8[(offsetof(LightCycle, req) == 0x8) ? 1 : -1];
typedef char check_LightCycle_c[(offsetof(LightCycle, tron) == 0xc) ? 1 : -1];
typedef char check_LightCycle_34[(offsetof(LightCycle, field_34) == 0x34) ? 1 : -1];
typedef char check_LightCycle_38[(offsetof(LightCycle, field_38) == 0x38) ? 1 : -1];
typedef char check_LightCycle_size[(sizeof(LightCycle) == 60) ? 1 : -1];
#endif
