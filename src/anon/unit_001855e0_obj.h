/*
 * Weapons (YS::WEAPON) and the enemy base class (YS::ENEMY). A weapon has a motion, a flag that
 * turns on its trail (locus) effect and the party member that holds it; the object info record and
 * an attached object are also viewed. Used by unit_001855e0.cpp and unit_001c2b58.cpp.
 */
// YS::WEAPON and YS::ENEMY fields used by unit_001855e0.cpp (offsets from the code; unknown parts are padding).
#ifndef UNIT_001855E0_OBJ_H
#define UNIT_001855E0_OBJ_H
#include "../common/types.h"
#include "../yasui/libys/party_obj.h"  // YsPartyObj (weapon owner)

#define U1855E0_OFS(T, f) ((unsigned int)&((T*)0)->f)
#define U1855E0_CHECK(T, f, off) typedef char check1855e0_##T##_##f[(U1855E0_OFS(T, f) == (off)) ? 1 : -1]

// Object info record at YS::OBJ+0x08; bit 7 of the halfword at 0x48 is tested.
struct YsWeaponInfo {
    s32 id;                 // 0x00
    u8 pad_4[0x44];
    u16 bits;               // 0x48
};
U1855E0_CHECK(YsWeaponInfo, bits, 0x48);

// Object at YS::WEAPON+0x570; the word at 0x15c is tested against 0 and 3.
struct YsWeapon570 {
    u8 pad_0[0x15c];
    s32 field_15c;          // 0x15c
};
U1855E0_CHECK(YsWeapon570, field_15c, 0x15c);

struct YsWeapon {
    void* vt;               // 0x00
    u32 field_4;            // 0x04
    YsWeaponInfo* info;     // 0x08
    u8 pad_c[0x134];
    u8 motion[0x20];        // 0x140 YS::MOTION (first word 0 = no motion set)
    u32 flags_160;          // 0x160 (bit 0x800: draw the locus effect)
    u8 pad_164[0x40c];
    YsWeapon570* field_570; // 0x570
    u8 pad_574[0x480];
    YsPartyObj* owner;      // 0x9f4 the object holding this weapon
    u32 locus;              // 0x9f8 ryj::EFFECT handle from YS__OBJ__start_pax
    s32 slot;               // 0x9fc index into owner->field_af8
};
U1855E0_CHECK(YsWeapon, info, 0x8);
U1855E0_CHECK(YsWeapon, motion, 0x140);
U1855E0_CHECK(YsWeapon, flags_160, 0x160);
U1855E0_CHECK(YsWeapon, field_570, 0x570);
U1855E0_CHECK(YsWeapon, owner, 0x9f4);
U1855E0_CHECK(YsWeapon, locus, 0x9f8);
U1855E0_CHECK(YsWeapon, slot, 0x9fc);

struct YsEnemy {
    void* vt;               // 0x00
    u8 pad_4[0x2fc];
    u8 act[0x9c];           // 0x300 YS::ACT
    u32 act_flags;          // 0x39c (bit 4 tested in _OVR_pre_exec)
    u8 pad_3a0[0x1e8];
    u32 flags_588;          // 0x588
    u8 pad_58c[0x530];
    u32 flags_abc;          // 0xabc
    u8 pad_ac0[0x30];
    union {
        u32 timer_u;        // 0xaf0 cleared by the constructor
        f32 timer;          // 0xaf0 counts down by the frame time
    };
    f32 field_af4;          // 0xaf4 100.0 after construction
};
U1855E0_CHECK(YsEnemy, act, 0x300);
U1855E0_CHECK(YsEnemy, act_flags, 0x39c);
U1855E0_CHECK(YsEnemy, flags_588, 0x588);
U1855E0_CHECK(YsEnemy, flags_abc, 0xabc);
U1855E0_CHECK(YsEnemy, timer, 0xaf0);
U1855E0_CHECK(YsEnemy, field_af4, 0xaf4);

#endif
