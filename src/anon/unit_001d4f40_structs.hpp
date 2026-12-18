/*
 * System overview (header): Layouts used by unit_001d4f40.cpp. Only the fields this unit touches
 *   are named.
 * Used by: src/anon/unit_001d4f40.cpp.
 * Types: U1d4f40CountObj, U1d4f40Score, U1d4f40FormEntry, U1d4f40Table, U1d4f40SingletonSe,
 *   U1d4f40Params, U1d4f40Link, U1d4f40BraveArg, U1d4f40LinkSet, U1d4f40Status, U1d4f40Kind.
 */
#ifndef UNIT_001D4F40_STRUCTS_HPP
#define UNIT_001D4F40_STRUCTS_HPP
// Layouts used by unit_001d4f40.cpp. Only the fields this unit touches are named.
// Also used from here: U1b87a0Obj (unit_001b87a0_obj.h) for the object whose 0xb50 word
// is tested by the YS::FORM_LEVEL checks, and BarEntry (yasui/libys/areadata.h).
#include "../common/types.h"
#include <stddef.h>

#define U1D4F40_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// First argument of YS__MISSION_COUNT__set_steps / func_001d4fd0 / func_001d4ff0 (passed on to
// YS__MISSION_COUNT__set / YS__LEVELUP__AddExp).
struct U1d4f40CountObj {
    u8 pad_0x0[0x2c];
    s32 count;                // 0x02c current count (as YS::MISSION2D 0x2c)
    u8 pad_0x30[0x238 - 0x30];
    s32 step;            // 0x238 step: count is advanced by n * step
    s32 max_steps;            // 0x23c upper limit of (count + step - 1) / step
    s32 count_bias;            // 0x240 added to count
};
U1D4F40_CHECK(U1d4f40CountObj, count, 0x2c);
U1D4F40_CHECK(U1d4f40CountObj, step, 0x238);
U1D4F40_CHECK(U1d4f40CountObj, max_steps, 0x23c);
U1D4F40_CHECK(U1d4f40CountObj, count_bias, 0x240);

// Record updated by YS__SCORE__update: a rank byte and a value word.
struct U1d4f40Score {
    u8 rank;                  // 0x0 compared with / set to the new rank
    u8 pad_0x1[3];
    u32 value;                // 0x4 kept when the rank is the same and the value is better
};
U1D4F40_CHECK(U1d4f40Score, rank, 0x0);
U1D4F40_CHECK(U1d4f40Score, value, 0x4);

// 8-byte form RAM / form level table entry (YS__SAVERAM_BATTLE__get_formram, YS__FORM_LEVEL__find_entry).
struct U1d4f40FormEntry {
    u8 field_0;               // 0x0
    u8 field_1;               // 0x1
    u8 field_2;               // 0x2
    u8 pad_0x3;
    s32 exp;                  // 0x4 experience (YS__FORM_LEVEL__AddExp adds to it)
};
U1D4F40_CHECK(U1d4f40FormEntry, field_2, 0x2);
U1D4F40_CHECK(U1d4f40FormEntry, exp, 0x4);
typedef char check_U1d4f40FormEntry_size[(sizeof(U1d4f40FormEntry) == 8) ? 1 : -1];

// Table header with an entry count at 0x4 and entries from 0x8 (sys_vbrt_table, sys_fmlv).
struct U1d4f40Table {
    u32 field_0;              // 0x0
    u32 count;                // 0x4 number of entries (bsearch)
    u8 entries[1];            // 0x8
};
U1D4F40_CHECK(U1d4f40Table, count, 0x4);
U1D4F40_CHECK(U1d4f40Table, entries, 0x8);

// YS::SINGLETON_SE: one sound effect that is restarted only when the requested id changes.
struct U1d4f40SingletonSe {
    u32 handle;               // 0x0 from sound_create_se_at_pos, moved by SOUND__setPosSe
    u32 cur_se;               // 0x4 id of the playing sound
    u32 req_se;               // 0x8 id requested this frame (cleared by exec)
};
U1D4F40_CHECK(U1d4f40SingletonSe, req_se, 0x8);

// Global parameter block at ys_pref_player (anti form).
struct U1d4f40Params {
    u8 pad_0x0[0x90];
    s32 anti_drop_anti;             // 0x90 subtracted from the anti form entry (normal form change)
    u8 pad_0x94[0xa4 - 0x94];
    s32 anti_drop_final;             // 0xa4 subtracted from the anti form entry (final form / form 5)
};
U1D4F40_CHECK(U1d4f40Params, anti_drop_anti, 0x90);
U1D4F40_CHECK(U1d4f40Params, anti_drop_final, 0xa4);

// Second argument of YS__FORM_LEVEL__CheckBrave: holds a link whose 0x8 word is an object.
struct U1d4f40Link {
    u8 pad_0x0[0x8];
    u32 obj;                  // 0x8 object (YS__OBJ__is_exist), a U1b87a0Obj
};
struct U1d4f40BraveArg {
    u8 pad_0x0[0x1c];
    U1d4f40Link* link;        // 0x1c
};
U1D4F40_CHECK(U1d4f40Link, obj, 0x8);
U1D4F40_CHECK(U1d4f40BraveArg, link, 0x1c);

// Argument of link_flag_set_is_reached: 12 link flags from 0x4, a needed count at 0x38.
struct U1d4f40LinkSet {
    u32 field_0;              // 0x00
    u32 flags[13];            // 0x04 link flags (YS__LINK_FLAG__is_ok)
    s32 need;                 // 0x38 compared with the number of set flags
};
U1D4F40_CHECK(U1d4f40LinkSet, need, 0x38);

// Object returned by func_00177860 (IsAnti tests bit 0x8000 of its 0x14 word).
struct U1d4f40Status {
    u8 pad_0x0[0x14];
    u32 flags_14;             // 0x14
};
U1D4F40_CHECK(U1d4f40Status, flags_14, 0x14);

// Record read by is_byte8_eq30: byte at 0x8 compared with 0x1e.
struct U1d4f40Kind {
    u8 pad_0x0[0x8];
    u8 kind;                  // 0x8
};
U1D4F40_CHECK(U1d4f40Kind, kind, 0x8);

#endif
