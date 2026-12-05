#pragma once
// Field layouts for src/anon/unit_0027f2b0.cpp (gumi pause / game over menus, advice window,
// Tz::PartyInfo accessors, item picture draw). Only offsets seen in that file are named;
// names say how the code uses a field.
#include "../common/types.h"
#include "unit_00239988_seq.hpp"
#include <stddef.h>

// Common base of the menu objects (0x18 bytes, vtable dk_obj2d_vtable).
struct GpBase {
    u32 vt;                 // 0x00
    u8 pad_0x4[8];
    u32 field_c;            // 0x0c first word of the member built by func_0031a838
    u8 pad_0x10[8];
};

// dk::Sprite work (0x198 bytes, vtable dk_sprite_vtable).
struct GpSprite {
    GpBase base;            // 0x000
    SeqObj seq;             // 0x018 built by func_00239700
    u8 pad_0x168[0x180 - 0x168];
    f32 field_180;          // 0x180
    s32 field_184;          // 0x184 compared with the number given to func_0028dac8
    s32 field_188;          // 0x188
    s32 parent;             // 0x18c another sprite this one follows (0 = none)
    s32 field_190;          // 0x190 sequence from YI__LAYOUT__SearchSequence
    u8 field_194;           // 0x194
    u8 field_195;           // 0x195
    u8 pad_0x196[2];
};

// A sprite with a text pointer (0x1b4 bytes, vtable dk_sprite_message_vtable).
struct GpTextSprite {
    GpSprite spr;           // 0x000
    u32 text;               // 0x198 message address
    u8 pad_0x19c[0x1b0 - 0x19c];
    s32 field_1b0;          // 0x1b0
};

// The advice window work at D_0035f264.
struct GpAdvice {
    u8 pad_0x0[0x18];
    GpTextSprite text[2];   // 0x018, 0x1cc
    GpSprite gra;           // 0x380
    u8 buf[8];              // 0x518 text buffer
};

// One Tz::PartyInfo entry (20 bytes).
struct PartyEntry {
    s16 party;              // 0x00 party index
    s16 obj_entry;          // 0x02
    s16 field_4;            // 0x04
    s16 pad_6;
    u32 name;               // 0x08
    u32 obj;                // 0x0c object; its u16 at 0x4c is 1 for Sora
    u32 sheet;              // 0x10 YS::SHEET part
};

// Tz::PartyInfo body (0x58 bytes).
struct PartyInfoData {
    s32 count;              // 0x00
    PartyEntry e[4];        // 0x04
    u32 key;                // 0x54 packed entry ids (5 bits each)
};

typedef char check_GpBase_size[(sizeof(GpBase) == 0x18) ? 1 : -1];
typedef char check_GpBase_c[(offsetof(GpBase, field_c) == 0xc) ? 1 : -1];
typedef char check_GpSprite_seq[(offsetof(GpSprite, seq) == 0x18) ? 1 : -1];
typedef char check_GpSprite_180[(offsetof(GpSprite, field_180) == 0x180) ? 1 : -1];
typedef char check_GpSprite_parent[(offsetof(GpSprite, parent) == 0x18c) ? 1 : -1];
typedef char check_GpSprite_195[(offsetof(GpSprite, field_195) == 0x195) ? 1 : -1];
typedef char check_GpSprite_size[(sizeof(GpSprite) == 0x198) ? 1 : -1];
typedef char check_GpTextSprite_1b0[(offsetof(GpTextSprite, field_1b0) == 0x1b0) ? 1 : -1];
typedef char check_GpTextSprite_size[(sizeof(GpTextSprite) == 0x1b4) ? 1 : -1];
typedef char check_GpAdvice_text[(offsetof(GpAdvice, text) == 0x18) ? 1 : -1];
typedef char check_GpAdvice_gra[(offsetof(GpAdvice, gra) == 0x380) ? 1 : -1];
typedef char check_GpAdvice_buf[(offsetof(GpAdvice, buf) == 0x518) ? 1 : -1];
typedef char check_PartyEntry_size[(sizeof(PartyEntry) == 20) ? 1 : -1];
typedef char check_PartyInfoData_key[(offsetof(PartyInfoData, key) == 0x54) ? 1 : -1];
