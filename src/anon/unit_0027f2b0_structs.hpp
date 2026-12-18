/*
 * System overview (header): Field layouts for src/anon/unit_0027f2b0.cpp (gumi pause / game over
 *   menus, advice window, Tz::PartyInfo accessors, item picture draw). Only offsets seen in that
 *   file are named; names say how the code uses a field.
 * Used by: src/anon/unit_0027f2b0.cpp.
 * Types: GpBase, GpAdvice, PartyEntry, PartyInfoData, GpWork.
 */
#pragma once
// Field layouts for src/anon/unit_0027f2b0.cpp (gumi pause / game over menus, advice window,
// Tz::PartyInfo accessors, item picture draw). Only offsets seen in that file are named;
// names say how the code uses a field.
#include "../common/types.h"
#include "../ishi/sequence_obj.h"
#include <stddef.h>
#include "../harata/libdk/sprite_obj.h"

// dk::Obj2D base, also cast onto Tz::Layout here. Common base of the menu objects (0x18 bytes, vtable dk_obj2d_vtable).
struct GpBase {
    u32 vt;                 // 0x00 vtable word (dk_obj2d family)
    u8 pad_0x4[8];
    u32 field_c;            // 0x0c first word of the member built by func_0031a838
    u8 pad_0x10[8];
};
typedef char check_GpBase_size[(sizeof(GpBase) == 0x18) ? 1 : -1];

// The advice window work at gumi_pause_advice_work.
struct GpAdvice {
    u8 pad_0x0[0x18];
    DkSpriteMessage text[2];   // 0x018, 0x1cc
    DkSprite gra;           // 0x380 advice graphic sprite
    u8 buf[8];              // 0x518 text buffer
};

// One Tz::PartyInfo entry (20 bytes).
struct PartyEntry {
    s16 party;              // 0x00 party index
    s16 obj_entry;          // 0x02 object entry id of the party member
    s16 field_4;            // 0x04
    s16 pad_6;
    u32 name;               // 0x08 name message id
    u32 obj;                // 0x0c object; its u16 at 0x4c is 1 for Sora
    u32 sheet;              // 0x10 YS::SHEET part
};

// Tz::PartyInfo body (0x58 bytes).
struct PartyInfoData {
    s32 count;              // 0x00 number of party entries
    PartyEntry e[4];        // 0x04
    u32 key;                // 0x54 packed entry ids (5 bits each)
};

typedef char check_GpAdvice_text[(offsetof(GpAdvice, text) == 0x18) ? 1 : -1];
typedef char check_GpAdvice_gra[(offsetof(GpAdvice, gra) == 0x380) ? 1 : -1];
typedef char check_GpAdvice_buf[(offsetof(GpAdvice, buf) == 0x518) ? 1 : -1];
typedef char check_PartyEntry_size[(sizeof(PartyEntry) == 20) ? 1 : -1];
typedef char check_PartyInfoData_key[(offsetof(PartyInfoData, key) == 0x54) ? 1 : -1];

// The gumi pause menu work at gumi_pause_work (88 bytes, LoadDataAlloc(88)).
struct GpWork {
    u8 pad_0x0[4];
    u8 count;               // 0x04 number of entries
    s8 sel;                 // 0x05 selected entry
    s8 field_6;             // 0x06
    s8 field_7;             // 0x07
    s8 ids[40];             // 0x08 listed ids (low 15 bits = id, bit 15 = flag)
    s8 keys[40];            // 0x30 key bytes per listed id
};
typedef char check_GpWork_sel[(offsetof(GpWork, sel) == 0x5) ? 1 : -1];
typedef char check_GpWork_keys[(offsetof(GpWork, keys) == 0x30) ? 1 : -1];
typedef char check_GpWork_size[(sizeof(GpWork) == 88) ? 1 : -1];
