/*
 * System overview (header): YS::OBJ as seen by the Ts__trap_* script functions in unit_002e7b10
 *   (any object kind). Only the fields this unit touches are named; the rest is padding.
 * Used by: src/anon/unit_002e7b10.cpp.
 * Types: TsTrapObj, TsTrapRef.
 */
#ifndef UNIT_002E7B10_STRUCTS_HPP
#define UNIT_002E7B10_STRUCTS_HPP
#include "../common/types.h"
#include <stddef.h>

// YS::OBJ as seen by the Ts__trap_* script functions in unit_002e7b10 (any object kind).
// Only the fields this unit touches are named; the rest is padding.
struct TsTrapObj {
    u8 pad_0x0[0x20];
    union { f32 field_20[4]; u32 field_20_u[4]; }; // 0x020 quadword (tt_ball_blow writes a direction here)
    u8 pad_0x30[0x10c - 0x30];
    u32 flags_10c;              // 0x10c
    u8 pad_0x110[0x300 - 0x110];
    u8 act_300[0x588 - 0x300];  // 0x300 YS::ACT member (YS__ACT__child_push)
    u32 flags_588;              // 0x588
    u8 pad_0x58c[0x678 - 0x58c];
    u8 field_678[0x2c];         // 0x678 sub-record, bytes 0x29..0x2b set by script
    u8 pad_0x6a4[0x768 - 0x6a4];
    u32 flags_768;              // 0x768
    u8 pad_0x76c[0x8a0 - 0x76c];
    f32 field_8a0[4];           // 0x8a0 quadword position
    u8 pad_0x8b0[0x9f4 - 0x8b0];
    u32 field_9f4;              // 0x9f4 passed to YS__OBJ__is_stop
    u8 pad_0x9f8[0xad0 - 0x9f8];
    f32 field_ad0[4];           // 0xad0 quadword (cleared to zero by script)
    u8 pad_0xae0[0xaec - 0xae0];
    u32 field_aec;              // 0xaec
    u8 pad_0xaf0[0xb50 - 0xaf0];
    u32 field_b50;              // 0xb50
};

// Script trap object reference (args[0] of most Ts__trap_obj_* functions).
struct TsTrapRef {
    u32 field_0;                // 0x00
    TsTrapObj* obj;             // 0x04
};

#define TSTRAP_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]
TSTRAP_CHECK(TsTrapObj, field_20, 0x20);
TSTRAP_CHECK(TsTrapObj, flags_10c, 0x10c);
TSTRAP_CHECK(TsTrapObj, act_300, 0x300);
TSTRAP_CHECK(TsTrapObj, flags_588, 0x588);
TSTRAP_CHECK(TsTrapObj, field_678, 0x678);
TSTRAP_CHECK(TsTrapObj, flags_768, 0x768);
TSTRAP_CHECK(TsTrapObj, field_8a0, 0x8a0);
TSTRAP_CHECK(TsTrapObj, field_9f4, 0x9f4);
TSTRAP_CHECK(TsTrapObj, field_ad0, 0xad0);
TSTRAP_CHECK(TsTrapObj, field_aec, 0xaec);
TSTRAP_CHECK(TsTrapObj, field_b50, 0xb50);
TSTRAP_CHECK(TsTrapRef, obj, 0x4);
#undef TSTRAP_CHECK

#endif
