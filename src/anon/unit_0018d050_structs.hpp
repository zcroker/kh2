/*
 * System overview (header): Battle object as seen by YS::ATTACK (attack owner / attack target).
 * Used by: src/anon/unit_0018d050.cpp.
 * Types: YsAtkBtlObj, YsAtkInfo, YsAtkDamage, YsAtkHitData, YsAtkHit, YsAttack, YsAttackCheckTimer,
 *   YsAttackCheck, YsComboParam.
 */
#ifndef UNIT_0018D050_STRUCTS_HPP
#define UNIT_0018D050_STRUCTS_HPP
#include "../common/types.h"
#include <stddef.h>

// Battle object as seen by YS::ATTACK (attack owner / attack target).
struct YsAtkBtlObj {
    u8 pad_0x0[0x80];
    u32 effect_list;            // 0x080 passed to YS__EFFECT__CategoryStart
    u8 pad_0x84[0x108 - 0x84];
    u32 flags_108;              // 0x108 state flags: bit 0x200 skips hit effects, bit 0x2000000 set when it attacks
    u32 flags_10c;              // 0x10c bit 0x100000: skipped by YS__ATTACK_OBJ__Exec
    u8 pad_0x110[0x23c - 0x110];
    s32 field_23c;              // 0x23c
    u8 pad_0x240[0x3b0 - 0x240];
    u32 team;                   // 0x3b0 passed to YS__ATTACK__set_team
    u8 pad_0x3b4[0x47c - 0x3b4];
    u8 bitset_47c[0xc];         // 0x47c passed to bitset_test_after_count with an attack id
    s32 ref_count;              // 0x488 ++ when an attack holds it, -- on release
    u8* sheet;                  // 0x48c YS::SHEET (0 = none)
    u8 pad_0x490[0x510 - 0x490];
    u32 clsn;                   // 0x510 passed to YS__OBJCLSN__check_collision
    u8 pad_0x514[0x588 - 0x514];
    u32 flags_588;              // 0x588 state flags: bit 0x80 picks the 0x400 effect variant (else 0x800)
    u8 pad_0x58c[0x730 - 0x58c];
    u32 pos[4];                 // 0x730 position (quadword)
    u8 pad_0x740[0x7f8 - 0x740];
    u32 flags_7f8;              // 0x7f8 probably more state flags (not read in this unit)
    u8 pad_0x7fc[0xa50 - 0x7fc];
    u8 attack_check[0x5c];      // 0xa50 YS::ATTACK_CHECK
    s32 attack_id;              // 0xaac compared with attack ids
    u8 pad_0xab0[0xabc - 0xab0];
    u32 act_flags[3];           // 0xabc (f[0] | f[1]) & ~f[2]
};

// Attack data row (YS::ATTACK +0x28).
struct YsAtkInfo {
    u8 pad_0x0[4];
    u8 kind;                    // 0x04 attack kind (2 = guard; 5 and 6 are a special pair)
    u8 pad_0x5[3];
    u8 team;                    // 0x08 attacking team: 0 = take the attacker's team, 1 = player side (attacker becomes ys_player)
    u8 pad_0x9;
    u8 field_a;                 // 0x0a
    u8 hitmark;                 // 0x0b hitmark bit index (1-based)
    u8 pad_0xc[6];
    u8 flags_12;                // 0x12 attack flags: bit 2 and bit 8 pick how the attacker is set up
    u8 field_13;                // 0x13
    u8 pad_0x14[8];
    s32 se;                     // 0x1c passed to YS__STDOBJ__call_se
    u8 pad_0x20[0xc];
    u8 combo_group;                // 0x2c combo group id, 0 = take it from the caller or func_001c0090
    u8 pad_0x2d[2];
    u8 field_2f;                // 0x2f
};

// YS::DAMAGE (returned by YS__DAMAGE__Alloc).
struct YsAtkDamage {
    u8 pad_0x0[0x18];
    u32 flags;                  // 0x18 damage flags: bit 4 = no hit effect, |= 3 when the hit is new
    u8 pad_0x1c[4];
    void* field_20;             // 0x20
    u8 field_24;                // 0x24
};

// Hit record passed to YS__ATTACK_WORK__hit as a2.
struct YsAtkHitData {
    u8 field_0;
    u8 field_1;                 // 0x01
    u16 field_2;                // 0x02
};
struct YsAtkHit {
    u8 pad_0x0[0xc];
    YsAtkHitData* field_c;      // 0x0c
};

// YS::ATTACK (size 0xc4, list ys_attack_list linked through next).
struct YsAttack {
    void* vt;                   // 0x00
    u32 flags;                  // 0x04 attack flags: 2 = attacker marked, 0x40 skip, 0x80, 0x100/0x200 guard state, 0x400, 0x800, 0x1000 held
    YsAtkBtlObj* owner;       // 0x08 ref counted
    YsAtkBtlObj* attacker;       // 0x0c battle object credited with the attack (ys_player for team 1)
    YsAtkBtlObj* field_10;      // 0x10 ref counted
    s32 field_14;
    s32 field_18;
    s32 attack_id;              // 0x1c NewAttackId / FreeAttackId
    s32 combo_group;  // combo group id (from info, the caller or func_001c0090)
    u32* effect_list;           // 0x24 points at a btlobj effect_list
    YsAtkInfo* info;            // 0x28 attack data row
    u8 team;                    // 0x2c set_team
    u8 team_mask;               // 0x2d bit mask of the teams this attack hits
    u8 pad_0x2e[2];
    u8 check[0x54];             // 0x30 YS::ATTACK_CHECK
    s32 field_84;
    void* hit_obj;             // 0x88 object passed at creation, probably the hit shape owner
    void* hit_trap_ref;             // 0x8c address passed to ys_trap_ref_syscallback
    u8 pad_0x90[4];
    void* field_94;             // 0x94
    s32 field_98;
    u8 pad_0x9c[8];
    u8 field_a4;
    u8 pad_0xa5[0x1b];
    YsAttack* next;             // 0xc0 next attack in ys_attack_list
};

// One hit-interval timer slot of YS::ATTACK_CHECK.
struct YsAttackCheckTimer {
    s32 attack_id;              // 0x00 0 = free slot
    f32 time;                   // 0x04 counts down by D_00349e10
};

// YS::ATTACK_CHECK (size 0x54, list ys_attack_check_list linked through next).
struct YsAttackCheck {
    YsAtkBtlObj* owner;         // 0x00 battle object this hit check belongs to
    u32 hit_bits[8];            // 0x04 one bit per attack id
    s32 combo_group;            // 0x24 last combo group hit
    s32 combo_count;            // 0x28 hits in the same combo group
    union { f32 combo_timer; u32 combo_timer_bits; }; // 0x2c set to 30.0f, counts down
    YsAttackCheckTimer timers[4]; // 0x30 recent attack ids with re-hit cooldown timers
    YsAttackCheck* next;        // 0x50 next hit check in the list
};

// Row returned by YS__ATTACKPARAM__get_combo_param.
struct YsComboParam {
    u8 pad_0x0[0x26];
    u16 interval;               // 0x26 0 = no hit interval
};

#define YSATK_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]
YSATK_CHECK(YsAtkBtlObj, effect_list, 0x80);
YSATK_CHECK(YsAtkBtlObj, flags_108, 0x108);
YSATK_CHECK(YsAtkBtlObj, field_23c, 0x23c);
YSATK_CHECK(YsAtkBtlObj, team, 0x3b0);
YSATK_CHECK(YsAtkBtlObj, flags_10c, 0x10c);
YSATK_CHECK(YsAtkBtlObj, bitset_47c, 0x47c);
YSATK_CHECK(YsAtkBtlObj, ref_count, 0x488);
YSATK_CHECK(YsAtkBtlObj, sheet, 0x48c);
YSATK_CHECK(YsAtkBtlObj, flags_7f8, 0x7f8);
YSATK_CHECK(YsAtkBtlObj, clsn, 0x510);
YSATK_CHECK(YsAtkBtlObj, flags_588, 0x588);
YSATK_CHECK(YsAtkBtlObj, pos, 0x730);
YSATK_CHECK(YsAtkBtlObj, attack_check, 0xa50);
YSATK_CHECK(YsAtkBtlObj, attack_id, 0xaac);
YSATK_CHECK(YsAtkBtlObj, act_flags, 0xabc);
YSATK_CHECK(YsAtkInfo, kind, 0x4);
YSATK_CHECK(YsAtkInfo, team, 0x8);
YSATK_CHECK(YsAtkInfo, hitmark, 0xb);
YSATK_CHECK(YsAtkInfo, flags_12, 0x12);
YSATK_CHECK(YsAtkInfo, field_13, 0x13);
YSATK_CHECK(YsAtkInfo, se, 0x1c);
YSATK_CHECK(YsAtkInfo, combo_group, 0x2c);
YSATK_CHECK(YsAtkInfo, field_2f, 0x2f);
YSATK_CHECK(YsAtkDamage, flags, 0x18);
YSATK_CHECK(YsAtkDamage, field_20, 0x20);
YSATK_CHECK(YsAtkDamage, field_24, 0x24);
YSATK_CHECK(YsAttack, attack_id, 0x1c);
YSATK_CHECK(YsAttack, info, 0x28);
YSATK_CHECK(YsAttack, team, 0x2c);
YSATK_CHECK(YsAttack, check, 0x30);
YSATK_CHECK(YsAttack, field_84, 0x84);
YSATK_CHECK(YsAttack, hit_trap_ref, 0x8c);
YSATK_CHECK(YsAttack, field_94, 0x94);
YSATK_CHECK(YsAttack, field_a4, 0xa4);
YSATK_CHECK(YsAttack, next, 0xc0);
YSATK_CHECK(YsAtkHit, field_c, 0xc);
YSATK_CHECK(YsAtkHitData, field_2, 0x2);
YSATK_CHECK(YsAttackCheck, hit_bits, 0x4);
YSATK_CHECK(YsAttackCheck, combo_group, 0x24);
YSATK_CHECK(YsAttackCheck, combo_timer, 0x2c);
YSATK_CHECK(YsAttackCheck, timers, 0x30);
YSATK_CHECK(YsAttackCheck, next, 0x50);
YSATK_CHECK(YsComboParam, interval, 0x26);
typedef char check_YsAttackCheck_size[(sizeof(YsAttackCheck) == 0x54) ? 1 : -1];
typedef char check_YsAttack_size[(sizeof(YsAttack) == 0xc4) ? 1 : -1];
#undef YSATK_CHECK

#endif
