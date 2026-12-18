/*
 * System overview (header): Ti::MGJumpPlayer as seen by unit_002dd650.cpp: a YS::PLAYER followed by
 *   Ti::MG* player fields.
 * Used by: src/anon/unit_002dd650.cpp.
 * Types: MgJumpPlayer.
 */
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
    f32 stick_scale;         // 0xc00 1.0 at start; moved by stick Y times stick_scale_step, eased back to 1.0 when idle, clamped
};
MJ_CHECK(MgJumpPlayer, field_bf0, 0xbf0);
MJ_CHECK(MgJumpPlayer, stick_scale, 0xc00);

#endif
