// Structs for src/anon/unit_0019fb70.cpp (YS::SHEET helpers). Field names follow the
// YS__SHEET__* functions that use them; unclear fields keep field_<hex offset>.
#pragma once

#include "../common/types.h"
#include <stddef.h>
#include "../yasui/libys/sheet_obj.h"

// Owner object of a sheet (YS::BTLOBJ-like). Only the fields seen in this unit.
struct YsSheetOwner {
    u8 pad_0x0[0x588];
    u32 flags;              // 0x588
    u8 pad_0x58c[0xb50 - 0x58c];
    s32 field_b50;          // 0xb50
};
typedef char check_YsSheetOwner_flags[(offsetof(YsSheetOwner, flags) == 0x588) ? 1 : -1];
typedef char check_YsSheetOwner_field_b50[(offsetof(YsSheetOwner, field_b50) == 0xb50) ? 1 : -1];

// Global parameter block behind the ys_pref_player pointer (fields seen in this unit).
struct YsParam {
    u8 pad_0x0[0x68];
    f32 field_68;           // 0x68 (drive time per drive level, see start_drive)
    u8 pad_0x6c[0x7c - 0x6c];
    f32 field_7c;           // 0x7c
    u8 pad_0x80[0x8c - 0x80];
    s32 field_8c;           // 0x8c
};
typedef char check_YsParam_field_68[(offsetof(YsParam, field_68) == 0x68) ? 1 : -1];
typedef char check_YsParam_field_7c[(offsetof(YsParam, field_7c) == 0x7c) ? 1 : -1];
typedef char check_YsParam_field_8c[(offsetof(YsParam, field_8c) == 0x8c) ? 1 : -1];

// Current action of a YS::OBJ (YS::OBJ::is_hover tests kind == 6).
struct YsObjAction {
    u32 field_0;
    u32 kind;               // 0x4
};

// Motion object embedded in YS::OBJ at 0x140.
struct YsMotion {
    u8 pad_0x0[0x14];
    s32 motion_id;          // 0x14 (YS__MOTION__start_2 arg)
};

// YS::OBJ (fields seen in this unit).
struct YsObj19fb70 {
    u8 pad_0x0[0xc];
    YsObjAction* action;    // 0xc
    u8 pad_0x10[0x20 - 0x10];
    f32 velocity[4];        // 0x20 (set by YS__OBJ__fly / YS__OBJ__hover)
    u8 pad_0x30[0xd0 - 0x30];
    f32 field_d0;           // 0xd0
    f32 field_d4;           // 0xd4
    u8 pad_0xd8[0xf0 - 0xd8];
    f32 field_f0;           // 0xf0 (speed arg of YS__OBJ__fly / hover)
    u8 pad_0xf4[0x108 - 0xf4];
    u32 flags;              // 0x108
    u8 pad_0x10c[0x140 - 0x10c];
    YsMotion motion;        // 0x140
};
typedef char check_YsObj_action[(offsetof(YsObj19fb70, action) == 0xc) ? 1 : -1];
typedef char check_YsObj_velocity[(offsetof(YsObj19fb70, velocity) == 0x20) ? 1 : -1];
typedef char check_YsObj_field_d0[(offsetof(YsObj19fb70, field_d0) == 0xd0) ? 1 : -1];
typedef char check_YsObj_field_f0[(offsetof(YsObj19fb70, field_f0) == 0xf0) ? 1 : -1];
typedef char check_YsObj_flags[(offsetof(YsObj19fb70, flags) == 0x108) ? 1 : -1];
typedef char check_YsObj_motion[(offsetof(YsObj19fb70, motion) == 0x140) ? 1 : -1];

// Attack parameter table (base at D_01c60000 + 0x2fb4): header then 48-byte entries.
struct YsAttackParam {
    u8 pad_0x0[0x25];
    u8 field_25;            // 0x25
    u8 pad_0x26[0x30 - 0x26];
};
struct YsAttackTable {
    u32 field_0;
    u32 count;              // 0x4
    YsAttackParam entries[1]; // 0x8
};
typedef char check_YsAttackParam_size[(sizeof(YsAttackParam) == 0x30) ? 1 : -1];
typedef char check_YsAttackTable_entries[(offsetof(YsAttackTable, entries) == 0x8) ? 1 : -1];

// Pool of 64 sheets at D_01c62fb8 (YS__SHEET__alloc allocates, YS__SHEET__Free releases).
struct YsSheetPool {
    YsSheet items[64];      // 0x0
    s32 free_list[64];      // 0x9a00
    s32 nfree;              // 0x9b00
};
typedef char check_YsSheetPool_free_list[(offsetof(YsSheetPool, free_list) == 0x9a00) ? 1 : -1];
typedef char check_YsSheetPool_nfree[(offsetof(YsSheetPool, nfree) == 0x9b00) ? 1 : -1];
