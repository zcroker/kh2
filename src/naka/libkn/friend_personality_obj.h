#pragma once
// kn::FriendPersonality field layout: the one shared definition of the personality object and of the
// parameter block it points at (+0x08).
// Replaces the views FpData, FpParam (unit_00113628_structs.hpp), FpTuning (unit_00113fb0_structs.hpp),
// FriendPersonalityHead (unit_00114a90_structs.hpp), KnFriendPersonality (kn/friend_personality.hpp) and
// kn::FriendPersonalityLayout (naka/libkn/friend_personality.hpp).
#include "../../common/types.h"
#include <stddef.h>

// Low/high pair of the move range table (getMoveRangeLow / getMoveRangeHi).
struct FpMoveRange {
    f32 low;  // +0x0 lower bound of the move range (distance)
    f32 hi;   // +0x4 upper bound of the move range (distance)
};

// Parameter block (KnFriendPersonality::param); names come from the kn::FriendPersonality getters.
// 0xb0 bytes are known (the hop parameter table follows at hop_param_off).
struct KnFriendPersonalityParam {
    FpMoveRange move_range[12];   // 0x00 three rows of 4, picked by the two flags
    f32 magic_ratio;              // 0x60 chance of choosing magic, ratio 0..1
    f32 hop_ratio;                // 0x64 chance of a hop move, ratio 0..1
    f32 search_enemy_range;       // 0x68 distance within which enemies are targeted
    f32 lost_target_distance;     // 0x6c distance at which the target is dropped
    f32 field_70;                 // 0x70
    f32 field_74;                 // 0x74
    f32 field_78;                 // 0x78
    f32 field_7c;                 // 0x7c
    f32 battle_cancel_distance;   // 0x80 distance from the player at which the member leaves battle
    f32 stay_distance;            // 0x84 distance from the player kept while idle
    f32 away_distance;            // 0x88 distance from the player counted as too far away
    u8 pad_0x8c[0x1c];
    s32 hop_param_num;            // 0xa8 count of 32-byte hop params
    s32 hop_param_off;            // 0xac byte offset of the hop param table from the block start
};
#define KN_FPO_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]
KN_FPO_CHECK(KnFriendPersonalityParam, magic_ratio, 0x60);
KN_FPO_CHECK(KnFriendPersonalityParam, lost_target_distance, 0x6c);
KN_FPO_CHECK(KnFriendPersonalityParam, field_70, 0x70);
KN_FPO_CHECK(KnFriendPersonalityParam, field_78, 0x78);
KN_FPO_CHECK(KnFriendPersonalityParam, battle_cancel_distance, 0x80);
KN_FPO_CHECK(KnFriendPersonalityParam, away_distance, 0x88);
KN_FPO_CHECK(KnFriendPersonalityParam, hop_param_num, 0xa8);
KN_FPO_CHECK(KnFriendPersonalityParam, hop_param_off, 0xac);
typedef char check_KnFriendPersonalityParam_size[(sizeof(KnFriendPersonalityParam) == 0xb0) ? 1 : -1];

// kn::FriendPersonality instance data (base class of kn::Auron, kn::Mulan, kn::ChickenLittle, ...).
// Pointers kept as u32 to keep the code as it was.
struct KnFriendPersonality {
    u32 vtbl;             // 0x00 kn_friend_personality_vtable or a subclass vtable (old KnFriendPersonality::vt)
    u32 obj;              // 0x04 kn::Friend* (a YS::PARTY object, see setObj)
    u32 param;            // 0x08 KnFriendPersonalityParam*
    s32 action_tbl_size;  // 0x0c set to a small constant by each constructor (old field_c)
    s32 action_tbl;       // 0x10 per-class action table (old field_10 / vt2)
};
KN_FPO_CHECK(KnFriendPersonality, obj, 0x4);
KN_FPO_CHECK(KnFriendPersonality, param, 0x8);
KN_FPO_CHECK(KnFriendPersonality, action_tbl_size, 0xc);
KN_FPO_CHECK(KnFriendPersonality, action_tbl, 0x10);
typedef char check_KnFriendPersonality_size[(sizeof(KnFriendPersonality) == 0x14) ? 1 : -1];

// kn::ChickenLittle fields past the base, as seen from unit_0011a660.
struct KnChickenLittle : KnFriendPersonality {
    u8 pad_0x14[0xc];
    u32 flags;            // 0x20 bit 0 cleared by ChickenLittle::end_limit
    u8 pad_0x24[0xc];
    void* lockon;         // 0x30 dk::LockOn, ended by end_limit
};
KN_FPO_CHECK(KnChickenLittle, flags, 0x20);
KN_FPO_CHECK(KnChickenLittle, lockon, 0x30);
