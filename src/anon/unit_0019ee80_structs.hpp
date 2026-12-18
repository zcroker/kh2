/*
 * Per-object attack slots (YS::OBJ_ATTACK). ObjAttack holds a list of 8-byte ObjAttackSlot
 * entries; each slot points to an ObjAttackTarget (0 = free slot), the attack object whose two key
 * fields are compared when a slot is looked up. Used by unit_0019ee80.cpp.
 */
// Struct views used by unit_0019ee80 (YS::OBJ_ATTACK helpers).
#pragma once
#include "../common/types.h"
#include <stddef.h>

// Object an OBJ_ATTACK slot points to (made by YS__ATTACK_OBJ__ATTACK_OBJ; freed with func_0018f028).
struct ObjAttackTarget {
    u8 pad_00[0x10];
    u32 field_10;        // 0x10: compared with the a2 key in func_0019fa08
    u8 pad_14[0xb0];
    u32 field_c4;        // 0xc4: compared with the a1 key in func_0019fa08
};
typedef char check_oat_10[(offsetof(ObjAttackTarget, field_10) == 0x10) ? 1 : -1];
typedef char check_oat_c4[(offsetof(ObjAttackTarget, field_c4) == 0xc4) ? 1 : -1];

// 8-byte slot of YS::OBJ_ATTACK.
struct ObjAttackSlot {
    u32 tag;             // 0x0
    ObjAttackTarget* obj;  // 0x4: 0 = free slot
};

// YS::OBJ_ATTACK (same layout as W1753S1 in YS__OBJ_ATTACK__OBJ_ATTACK).
struct ObjAttack {
    u32 field_00;        // 0x00: value given to the constructor; cleared by clear()
    u32 field_04;        // 0x04
    ObjAttackSlot slot[8];  // 0x08
    u32 check[16];       // 0x48: YS::ATTACK_CHECK
};
typedef char check_oa_slot[(offsetof(ObjAttack, slot) == 0x08) ? 1 : -1];
typedef char check_oa_size[(sizeof(ObjAttack) == 0x88) ? 1 : -1];
