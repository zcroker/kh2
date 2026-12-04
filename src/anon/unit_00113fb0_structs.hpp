// Layouts seen through raw offsets in unit_00113fb0.cpp.
// FpData (kn::FriendPersonality instance data) comes from unit_00113628_structs.hpp.
#pragma once
#include "../common/types.h"
#include <stddef.h>
#include "unit_00113628_structs.hpp"

#define U113FB0_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// Low/high pair of the move range table (getMoveRangeLow / getMoveRangeHi).
struct FpMoveRange {
    f32 low;  // +0x0
    f32 hi;   // +0x4
};

// Parameter block FpData::param points at; names come from the kn::FriendPersonality getters.
struct FpTuning {
    FpMoveRange move_range[12];   // +0x00 (three rows of 4, picked by the two flags)
    f32 magic_ratio;              // +0x60
    f32 hop_ratio;                // +0x64
    f32 search_enemy_range;       // +0x68
    f32 lost_target_distance;     // +0x6c
    f32 field_70;
    f32 field_74;
    f32 field_78;
    f32 field_7c;
    f32 battle_cancel_distance;   // +0x80
    f32 stay_distance;            // +0x84
    f32 away_distance;            // +0x88
};
U113FB0_CHECK(FpTuning, magic_ratio, 0x60);
U113FB0_CHECK(FpTuning, lost_target_distance, 0x6c);
U113FB0_CHECK(FpTuning, battle_cancel_distance, 0x80);
U113FB0_CHECK(FpTuning, away_distance, 0x88);

// One 16-byte row of the ability table D_00345d40 (29 rows).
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
