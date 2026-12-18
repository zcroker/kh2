/*
 * System overview (header): Structs for src/anon/unit_0019fb70.cpp (YS::SHEET helpers). Field names
 *   follow the YS__SHEET__* functions that use them; unclear fields keep field_<hex offset>.
 * Used by: src/anon/unit_0019fb70.cpp.
 * Types: YsSheetOwner, YsParam, YsObjAction, YsObj19fb70, YsAttackParam, YsAttackTable,
 *   YsSheetPool, YsSysTables, YsWorldWork, YsItemParam, YsCountLimit, YsComboArg and 1 more.
 */
// Structs for src/anon/unit_0019fb70.cpp (YS::SHEET helpers). Field names follow the
// YS__SHEET__* functions that use them; unclear fields keep field_<hex offset>.
#pragma once

#include "../common/types.h"
#include "../yasui/libys/obj_obj.h"
#include <stddef.h>
#include "../yasui/libys/sheet_obj.h"
#include "../yasui/libys/btlobj_obj.h"

// Owner object of a sheet: a YS::BTLOBJ subclass (party level); field_b50 is past the BTLOBJ part.
struct YsSheetOwner : YsBtlObj {
    u8 pad_0xb44[0xc];
    s32 field_b50;          // 0xb50
};
typedef char check_YsSheetOwner_field_b50[(offsetof(YsSheetOwner, field_b50) == 0xb50) ? 1 : -1];
typedef char check_YsSheetOwner_size[(sizeof(YsSheetOwner) == 0xb54) ? 1 : -1];

// Global parameter block behind the ys_pref_player pointer (fields seen in this unit).
struct YsParam {
    u8 pad_0x0[0x68];
    f32 drive_time_per_bar;           // 0x68 (drive time per drive level, see start_drive)
    u8 pad_0x6c[0x7c - 0x6c];
    f32 field_7c;           // 0x7c
    u8 pad_0x80[0x8c - 0x80];
    s32 field_8c;           // 0x8c
};
typedef char check_YsParam_field_68[(offsetof(YsParam, drive_time_per_bar) == 0x68) ? 1 : -1];
typedef char check_YsParam_field_7c[(offsetof(YsParam, field_7c) == 0x7c) ? 1 : -1];
typedef char check_YsParam_field_8c[(offsetof(YsParam, field_8c) == 0x8c) ? 1 : -1];

// Current action of a YS::OBJ (YS::OBJ::is_hover tests kind == 6).
struct YsObjAction {
    u32 field_0;
    u32 kind;               // 0x4 action kind (6 = hover, tested by YS::OBJ::is_hover)
};


// YS::OBJ (fields seen in this unit).
struct YsObj19fb70 {
    u8 pad_0x0[0xc];
    YsObjAction* action;    // 0xc current action record, 0 = none
    u8 pad_0x10[0x20 - 0x10];
    f32 velocity[4];        // 0x20 (set by YS__OBJ__fly / YS__OBJ__hover)
    u8 pad_0x30[0xd0 - 0x30];
    f32 jump_time;           // 0xd0 elapsed jump time in frames, advanced by dk_vsync_func_frame_time
    f32 jump_duration;           // 0xd4 total jump time in frames (landing starts within 5 frames of it)
    u8 pad_0xd8[0xf0 - 0xd8];
    f32 fly_speed;           // 0xf0 (speed arg of YS__OBJ__fly / hover)
    u8 pad_0xf4[0x108 - 0xf4];
    u32 flags;              // 0x108 object state flags (YS::OBJ flags_108)
    u8 pad_0x10c[0x140 - 0x10c];
    u8 motion[0x18];        // 0x140 start of YS::MOTION (YsMotion, motion_obj.h)
};
typedef char check_YsObj_action[(offsetof(YsObj19fb70, action) == 0xc) ? 1 : -1];
typedef char check_YsObj_velocity[(offsetof(YsObj19fb70, velocity) == 0x20) ? 1 : -1];
typedef char check_YsObj_field_d0[(offsetof(YsObj19fb70, jump_time) == 0xd0) ? 1 : -1];
typedef char check_YsObj_field_f0[(offsetof(YsObj19fb70, fly_speed) == 0xf0) ? 1 : -1];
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
    u32 count;              // 0x4 number of 48-byte entries
    YsAttackParam entries[1]; // 0x8 attack parameter rows, indexed by attack param id
};
typedef char check_YsAttackParam_size[(sizeof(YsAttackParam) == 0x30) ? 1 : -1];
typedef char check_YsAttackTable_entries[(offsetof(YsAttackTable, entries) == 0x8) ? 1 : -1];

// Pool of 64 sheets at ys_sheet_pool (YS__SHEET__alloc allocates, YS__SHEET__Free releases).
struct YsSheetPool {
    YsSheet items[64];      // 0x0 the 64 sheet slots
    s32 free_list[64];      // 0x9a00 stack of free slot indices
    s32 nfree;              // 0x9b00 number of entries in free_list
};
typedef char check_YsSheetPool_free_list[(offsetof(YsSheetPool, free_list) == 0x9a00) ? 1 : -1];
typedef char check_YsSheetPool_nfree[(offsetof(YsSheetPool, nfree) == 0x9b00) ? 1 : -1];

// System tables at D_01c62fb0: the bar read by func_0019f790, then the attack table pointer
// (sys_table_set_atkp sets it; the YS__SHEET__ attack helpers read it as D_01c60000 + 0x2fb4).
struct YsSysTables {
    u32 bar;                // 0x0 system bar table read by func_0019f790
    YsAttackTable* atkp;    // 0x4 attack parameter table, set by sys_table_set_atkp
};
typedef char check_YsSysTables_atkp[(offsetof(YsSysTables, atkp) == 0x4) ? 1 : -1];

// Record returned by YS::WORLDWORK::Get (word 0 is the current world id, see unit_001d4f40.cpp).
struct YsWorldWork {
    u32 world;              // 0x0 current world id
    u32 field_4;            // 0x4
    s32 field_8;            // 0x8 adjust_lose_count uses field_8 + 1
};
typedef char check_YsWorldWork_field_8[(offsetof(YsWorldWork, field_8) == 0x8) ? 1 : -1];

// Item parameter record from YS__ITEM_TABLE__get_param (read by YS__SHEET__apply_item).
struct YsItemParam {
    u16 field_0;            // 0x0
    u16 ability;            // 0x2 passed to YS__ABILITY__set_item
    u8 stat[4];             // 0x4 added to the sheet's s[0..3]
    u8 rate[7];             // 0x8 percent scales of the sheet's r[0..6]
};
typedef char check_YsItemParam_stat[(offsetof(YsItemParam, stat) == 0x4) ? 1 : -1];
typedef char check_YsItemParam_rate[(offsetof(YsItemParam, rate) == 0x8) ? 1 : -1];

// Counter pair read by count_div4_compare.
struct YsCountLimit {
    s32 limit;              // 0x0 threshold compared with value / 4
    s32 value;              // 0x4 compared as value / 4 >= limit
};
typedef char check_YsCountLimit_value[(offsetof(YsCountLimit, value) == 0x4) ? 1 : -1];

// Argument record of func_001a05b8 (YS__MISSION__AddComboCounter wrapper).
struct YsComboArg {
    u32 field_0;            // 0x0 first argument of YS__MISSION__AddComboCounter
    f32 field_4;            // 0x4 its float argument
};
typedef char check_YsComboArg_field_4[(offsetof(YsComboArg, field_4) == 0x4) ? 1 : -1];

// Record at YsSheet::enemy_param (YS__SHEET__set_element_rate reads its u16 table at 0x48).
struct YsSheetRec264 {
    u8 pad_0x0[0x48];
    u16 element_rate[7];    // 0x48 per-element rate table copied into the sheet (percent, 7 elements)
    u8 pad_0x56[2];
    u16 field_58;           // 0x58 checked after AddExp
};
typedef char check_YsSheetRec264_element_rate[(offsetof(YsSheetRec264, element_rate) == 0x48) ? 1 : -1];
typedef char check_YsSheetRec264_field_58[(offsetof(YsSheetRec264, field_58) == 0x58) ? 1 : -1];
