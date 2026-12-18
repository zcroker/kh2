/*
 * System overview (header): Object layouts seen through raw offsets in unit_0018f140.cpp (YS battle
 *   traps). Only the fields this unit touches are named; the rest is padding. Reuses YsBtlObj
 *   (unit_00185d10_obj.h) and YsLimit (unit_001b2780_obj.h).
 * Used by: src/anon/unit_0018f140.cpp.
 * Types: YsTrapRef, YsObj18f4a0Sub, YsObj18f4a0, YsAttackPos18f, YsAttackSub18f, YsAttack18f,
 *   YsObj190038.
 */
#pragma once
// Object layouts seen through raw offsets in unit_0018f140.cpp (YS battle traps).
// Only the fields this unit touches are named; the rest is padding.
// Reuses YsBtlObj (unit_00185d10_obj.h) and YsLimit (unit_001b2780_obj.h).
#include <stddef.h>
#include "../yasui/libys/obj_obj.h"
#include "../yasui/libys/target_obj.h"
#include "../common/types.h"
#include "unit_00185d10_obj.h"
#include "unit_001b2780_obj.h"

#define U18F_CHECK(T, f, off) typedef char check_u18f_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// Trap handle: the word at +4 is the battle object (see YsAct.owner).
struct YsTrapRef {
    u32 field_0;             // 0x0
    YsBtlObj* obj;           // 0x4
};
U18F_CHECK(YsTrapRef, obj, 0x4);

#define U18F_AF4(o) (((YsBtlObj*)(o))->field_af4)

// Record at YsObj18f4a0.field_20.
struct YsObj18f4a0Sub {
    u8 pad_0x0[2];
    u16 field_2;             // 0x2
    u8 field_4;              // 0x4
    u8 pad_0x5[4];
    u8 field_9;              // 0x9
    u8 pad_0xa[2];
    s16 field_c;             // 0xc
    s16 field_e;             // 0xe
};
U18F_CHECK(YsObj18f4a0Sub, field_2, 0x2);
U18F_CHECK(YsObj18f4a0Sub, field_4, 0x4);
U18F_CHECK(YsObj18f4a0Sub, field_9, 0x9);
U18F_CHECK(YsObj18f4a0Sub, field_c, 0xc);
U18F_CHECK(YsObj18f4a0Sub, field_e, 0xe);

// Object read by traps 0x18f4a0-0x18f5e8 (between the enemy and damage traps).
struct YsObj18f4a0 {
    u8 pad_0x0[0x18];
    u32 flags_18;            // 0x18 bit 0 set by trap 0x18f560
    u8 pad_0x1c[4];
    YsObj18f4a0Sub* field_20; // 0x20
    u8 pad_0x24[1];
    u8 field_25;             // 0x25
    u8 field_26;             // 0x26
    u8 field_27;             // 0x27
    s32 field_28;            // 0x28
};
U18F_CHECK(YsObj18f4a0, flags_18, 0x18);
U18F_CHECK(YsObj18f4a0, field_20, 0x20);
U18F_CHECK(YsObj18f4a0, field_25, 0x25);
U18F_CHECK(YsObj18f4a0, field_26, 0x26);
U18F_CHECK(YsObj18f4a0, field_27, 0x27);
U18F_CHECK(YsObj18f4a0, field_28, 0x28);

// Three words written by traps 0x18f8c0 / 0x18fc40 (first word is D_0034d8a0).
struct YsAttackPos18f {
    u32 a;                   // 0x0
    u32 b;                   // 0x4
    u32 c;                   // 0x8
};

// Record at YsAttack18f.field_28.
struct YsAttackSub18f {
    u8 pad_0x0[4];
    u8 field_4;              // 0x4
};
U18F_CHECK(YsAttackSub18f, field_4, 0x4);

// YS::ATTACK as read by the attack traps 0x18f7f0-0x18fc68.
struct YsAttack18f {
    u8 pad_0x0[4];
    u32 flags;               // 0x04 bits 0x8, 0x10, 0x40, 0x200, 0x1000
    u8 pad_0x8[4];
    s32 field_c;             // 0x0c
    u8 pad_0x10[4];
    s32 field_14;            // 0x14
    u8 pad_0x18[0xc];
    s32 pax;                 // 0x24 set from YS::EFFECT::GetSystemPax
    YsAttackSub18f* field_28; // 0x28
    u8 pad_0x2c[0x58];
    s32 field_84;            // 0x84
    u8 pad_0x88[4];
    YsAttackPos18f pos_8c;   // 0x8c
    YsAttackPos18f pos_98;   // 0x98
    u8 field_a4;             // 0xa4
    u8 pad_0xa5[0xb];
    u8 field_b0[0x60];       // 0xb0 sub-object (address returned by trap 0x18f930)
    s32 field_110;           // 0x110
};
U18F_CHECK(YsAttack18f, flags, 0x4);
U18F_CHECK(YsAttack18f, field_c, 0xc);
U18F_CHECK(YsAttack18f, field_14, 0x14);
U18F_CHECK(YsAttack18f, pax, 0x24);
U18F_CHECK(YsAttack18f, field_28, 0x28);
U18F_CHECK(YsAttack18f, field_84, 0x84);
U18F_CHECK(YsAttack18f, pos_8c, 0x8c);
U18F_CHECK(YsAttack18f, pos_98, 0x98);
U18F_CHECK(YsAttack18f, field_a4, 0xa4);
U18F_CHECK(YsAttack18f, field_b0, 0xb0);
U18F_CHECK(YsAttack18f, field_110, 0x110);

// Object of traps 0x190038-0x1900b8.
struct YsObj190038 {
    u8 pad_0x0[0x10];
    u32 flags_10;            // 0x10 bit n set by trap 0x190038
    u8 pad_0x14[4];
    f32 pos[3];              // 0x18 x, y, z
    f32 field_24;            // 0x24
    f32 field_28;            // 0x28
    f32 field_2c;            // 0x2c
};
U18F_CHECK(YsObj190038, flags_10, 0x10);
U18F_CHECK(YsObj190038, pos, 0x18);
U18F_CHECK(YsObj190038, field_24, 0x24);
U18F_CHECK(YsObj190038, field_2c, 0x2c);
