/*
 * The ally object (kn::Friend, a YS object) as seen by the party member helpers: target choice and
 * the "is this enemy still active" checks, which read the shared YS::OBJ flag words. Same object
 * as FrObj in unit_0010f338_structs.hpp; unclear fields are named by offset. Used by
 * unit_001117d8.cpp and unit_0010fea0.cpp.
 */
// Layout of the kn::Friend object (a YS object) used by the functions in unit_001117d8.cpp.
// Same object as FrObj in unit_0010f338_structs.hpp and FriendLayout in naka/libkn/friend.hpp;
// this view holds the fields this unit touches. Unclear fields are named by offset.
// The enemy checks (is_active_enemy_obj, target2hitCollision) read the shared YS object head
// (field_108, flags_588, flags_7f8) through the same struct.
#ifndef UNIT_001117D8_STRUCTS_HPP
#define UNIT_001117D8_STRUCTS_HPP
#include "../common/types.h"
#include <stddef.h>

#define U1117D8_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

struct FdObj {
    u8* vtbl;                     // +0x000
    u8 pad_4[0x108 - 0x4];
    u32 field_108;                // +0x108  (0x8000 tested by is_active_enemy_obj)
    u8 pad_10c[0x154 - 0x10c];
    s32 field_154;                // +0x154
    u8 pad_158[0x588 - 0x158];
    u32 flags_588;                // +0x588  (2 has collisions, 4 / 0x10 tested by enemy checks)
    u8 pad_58c[0x5b8 - 0x58c];
    f32 field_5b8;                // +0x5b8
    u8 pad_5bc[0x7f8 - 0x5bc];
    u32 flags_7f8;                // +0x7f8
    u8 pad_7fc[0xb50 - 0x7fc];
    u32 field_b50;                // +0xb50
    u32 field_b54;                // +0xb54
    u8 pad_b58[0xb60 - 0xb58];
    u8* personality;              // +0xb60  (kn::FriendPersonality*)
    u8 pad_b64[0xb6c - 0xb64];
    s32 field_b6c;                // +0xb6c
    s32 party_slot;               // +0xb70  (index in the party table kn_friend_party_chara)
    u8 pad_b74[0xb7c - 0xb74];
    u32 flags;                    // +0xb7c  (0x400 system wish dir, 0x1000 no follow enemy, 0x10000 has target)
    u8 pad_b80[0xbe0 - 0xb80];
    union {
        u8 field_be0[0xcd0 - 0xbe0];  // +0xbe0  (address returned by kn__Friend__getFieldBe0)
        struct {
            u8 pad_be0[0xc00 - 0xbe0];
            f32 movement[4];      // +0xc00  (w at +0xc0c: speed, compared with kn__Friend__getMoveSpeed)
        } be0;
    };
    s32 field_cd0;                // +0xcd0
    u8 pad_cd4[0xcd8 - 0xcd4];
    u32 field_cd8;                // +0xcd8
    u8 pad_cdc[0xcec - 0xcdc];
    u32 last_attacker;                // +0xcec  (set from the damage record's +0x10 object)
    u8 pad_cf0[0xcf4 - 0xcf0];
    u32 field_cf4;                // +0xcf4
    u32 to_script;                // +0xcf8
    u32 call_from_script;         // +0xcfc  (function pointer)
};
U1117D8_CHECK(FdObj, field_108, 0x108);
U1117D8_CHECK(FdObj, field_154, 0x154);
U1117D8_CHECK(FdObj, flags_588, 0x588);
U1117D8_CHECK(FdObj, field_5b8, 0x5b8);
U1117D8_CHECK(FdObj, flags_7f8, 0x7f8);
U1117D8_CHECK(FdObj, field_b50, 0xb50);
U1117D8_CHECK(FdObj, field_b54, 0xb54);
U1117D8_CHECK(FdObj, personality, 0xb60);
U1117D8_CHECK(FdObj, field_b6c, 0xb6c);
U1117D8_CHECK(FdObj, party_slot, 0xb70);
U1117D8_CHECK(FdObj, flags, 0xb7c);
U1117D8_CHECK(FdObj, field_be0, 0xbe0);
U1117D8_CHECK(FdObj, field_cd0, 0xcd0);
U1117D8_CHECK(FdObj, field_cd8, 0xcd8);
U1117D8_CHECK(FdObj, last_attacker, 0xcec);
typedef char check_FdObj_movement[(offsetof(FdObj, be0.movement) == 0xc00) ? 1 : -1];
typedef char check_FdObj_size[(sizeof(FdObj) == 0xd00) ? 1 : -1];
U1117D8_CHECK(FdObj, field_cf4, 0xcf4);
U1117D8_CHECK(FdObj, to_script, 0xcf8);
U1117D8_CHECK(FdObj, call_from_script, 0xcfc);

#endif
