#ifndef UNIT_002DD650_STRUCTS_HPP
#define UNIT_002DD650_STRUCTS_HPP
// Ti::MGJumpPlayer as seen by unit_002dd650.cpp: a YS::PLAYER followed by Ti::MG* player fields.
#include "../common/types.h"
#include "../yasui/libys/player_obj.h"
#include "unit_002de3c8_structs.hpp"

struct MgJumpPlayer {
    YsPlayerObj player;      // 0x000 YS::PLAYER
    u8 pad_0xb68[0x88];
    f32 field_bf0[4];        // 0xbf0 copy of player.field_540 (initialize / pre_exec)
    f32 field_c00;           // 0xc00 eased toward 1.0 by exec, clamped to TiMgJumpConfig field_98..field_9c
};
MJ_CHECK(MgJumpPlayer, field_bf0, 0xbf0);
MJ_CHECK(MgJumpPlayer, field_c00, 0xc00);

#endif
