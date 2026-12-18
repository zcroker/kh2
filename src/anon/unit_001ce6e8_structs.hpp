/*
 * The Light Cycle minigame in Space Paranoids. YsObj1ce6e8 is the light cycle player
 * (YS::TRPLAYER), with the bike object it is attached to, the turn state and a sound sub-object;
 * YsObjParam is its parameter block. LightCycle is the 60-byte YS::LIGHTCYCLE state at
 * ys_lightcycle_instance. Used by unit_001ce6e8.cpp.
 */
#ifndef UNIT_001CE6E8_STRUCTS_HPP
#define UNIT_001CE6E8_STRUCTS_HPP
#include "../common/types.h"
#include "../yasui/libys/obj_obj.h"
#include <stddef.h>

// YS OBJ (game object; player, TRPLAYER). Only the fields used in unit_001ce6e8.cpp.
struct YsObjParam {            // pointed to by YsObj1ce6e8::param (+0x12c)
    u8 pad_0x0[0x24];
    f32 jump_speed;              // copied into YsObj1ce6e8::movement[3] while jumping
    f32 field_28;
    f32 field_2c;
};

struct YsObj1ce6e8 : YsObj {
    u8 pad_0x9b4[0x7c];
    f32 field_a30;             // 0xa30
    u8 pad_0xa34[0x8];
    f32 field_a3c;             // 0xa3c
    u8 pad_0xa40[0x104];
    YsObj1ce6e8* field_b44;          // 0xb44
    u8 pad_0xb48[0x20];
    u32 field_b68;             // 0xb68
    YsObj1ce6e8* attached;           // 0xb6c object found by YS__OBJ__SearchByEntry and attached
    s32 turn_state;            // 0xb70 set by YS__LIGHTCYCLE__check_turn (1 / 2)
    u8 singleton_se[4];        // 0xb74 YS SINGLETON_SE sub-object (size unknown)
    u8 pad_0xb78[0x8];
} __attribute__((aligned(16)));

typedef char check_YsObj_a30[(offsetof(YsObj1ce6e8, field_a30) == 0xa30) ? 1 : -1];
typedef char check_YsObj_a3c[(offsetof(YsObj1ce6e8, field_a3c) == 0xa3c) ? 1 : -1];
typedef char check_YsObj_b44[(offsetof(YsObj1ce6e8, field_b44) == 0xb44) ? 1 : -1];
typedef char check_YsObj_b68[(offsetof(YsObj1ce6e8, field_b68) == 0xb68) ? 1 : -1];
typedef char check_YsObj_b6c[(offsetof(YsObj1ce6e8, attached) == 0xb6c) ? 1 : -1];
typedef char check_YsObj_b70[(offsetof(YsObj1ce6e8, turn_state) == 0xb70) ? 1 : -1];
typedef char check_YsObj_b74[(offsetof(YsObj1ce6e8, singleton_se) == 0xb74) ? 1 : -1];
typedef char check_YsObjParam_24[(offsetof(YsObjParam, jump_speed) == 0x24) ? 1 : -1];
typedef char check_YsObjParam_2c[(offsetof(YsObjParam, field_2c) == 0x2c) ? 1 : -1];

// YS LIGHTCYCLE state (ys_lightcycle_instance), 60 bytes (YS__LIGHTCYCLE__Init allocates 60).
struct LightCycle {
    s32 state;                 // 0x00 0..3
    u32 sides;                 // 0x04 bit 0 / bit 1: per-side enable, passed to Tz__Mg2DTron__CreateSeq
    u32 req;                   // 0x08 bit 0 / bit 1 requests
    u8 tron[40];               // 0x0c Tz::Mg2DTron
    u32 req1_arg;              // 0x34 value for req bit 0 (returned for state 1..2)
    u32 req2_arg;              // 0x38 value for req bit 1 (returned for state 3)
};
typedef char check_LightCycle_4[(offsetof(LightCycle, sides) == 0x4) ? 1 : -1];
typedef char check_LightCycle_8[(offsetof(LightCycle, req) == 0x8) ? 1 : -1];
typedef char check_LightCycle_c[(offsetof(LightCycle, tron) == 0xc) ? 1 : -1];
typedef char check_LightCycle_34[(offsetof(LightCycle, req1_arg) == 0x34) ? 1 : -1];
typedef char check_LightCycle_38[(offsetof(LightCycle, req2_arg) == 0x38) ? 1 : -1];
typedef char check_LightCycle_size[(sizeof(LightCycle) == 60) ? 1 : -1];
#endif
