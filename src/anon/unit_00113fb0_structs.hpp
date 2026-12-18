/*
 * System overview (header): Layouts seen through raw offsets in unit_00113fb0.cpp.
 *   kn::FriendPersonality and its parameter block come from naka/libkn/friend_personality_obj.h.
 * Used by: src/anon/unit_00113fb0.cpp.
 * Types: AbilityItemEntry, FrSaveRam.
 */
// Layouts seen through raw offsets in unit_00113fb0.cpp.
// kn::FriendPersonality and its parameter block come from naka/libkn/friend_personality_obj.h.
#pragma once
#include "../common/types.h"
#include <stddef.h>
#include "unit_00113628_structs.hpp"

#define U113FB0_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// One 16-byte row of the ability table ability_item_table (29 rows).
struct AbilityItemEntry {
    u32 ability;   // +0x0 (key of ability2item)
    u32 item;      // +0x4 (key of item2index)
    s32 field_8;   // +0x8
    s32 index;     // +0xc (item2index result)
};
U113FB0_CHECK(AbilityItemEntry, item, 0x4);
U113FB0_CHECK(AbilityItemEntry, field_8, 0x8);
U113FB0_CHECK(AbilityItemEntry, index, 0xc);
typedef char check_AbilityItemEntry_size[(sizeof(AbilityItemEntry) == 16) ? 1 : -1];

// kn::FriendSaveRam: 32 bytes cleared by the constructor (byte 0, then bytes 1..31).
struct FrSaveRam {
    u8 field_0;
    u8 field_1[31];
};
typedef char check_FrSaveRam_size[(sizeof(FrSaveRam) == 32) ? 1 : -1];
