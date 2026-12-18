/*
 * System overview (header): Layouts seen through raw offsets in unit_00113628.cpp.
 *   kn::FriendPersonality and its parameter block are in naka/libkn/friend_personality_obj.h.
 * Used by: src/anon/unit_00113628.cpp.
 * Types: FpFriend.
 */
// Layouts seen through raw offsets in unit_00113628.cpp. kn::FriendPersonality and its parameter block
// are in naka/libkn/friend_personality_obj.h.
#pragma once
#include "../common/types.h"
#include "../yasui/libys/obj_obj.h"
#include "../naka/libkn/friend_personality_obj.h"
#include <stddef.h>

// The Friend object (only the fields used here).
struct FpFriend : YsObj {
    u8 pad_0x9b4[0x40];
    u32 target[5];          // 0x9f4 YS::TARGET (same offset as YsBtlObj::target), copied out whole by idle
};
typedef char check_FpFriend_9f4[(offsetof(FpFriend, target) == 0x9f4) ? 1 : -1];

