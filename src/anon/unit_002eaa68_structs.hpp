/*
 * The dice actions (Ts::ACTION_DICE, DICEJUMP, DICEBLOW): the parameter record of the acting
 * object, which gives the turn speed. Used by unit_002eaa68.cpp.
 */
#pragma once
// Data layouts used by src/anon/unit_002eaa68.cpp (Ts::ACTION_DICE).
#include "../common/types.h"
#include "../yasui/libys/party_obj.h"

// Parameter record at YS::OBJ + 0x12c (YsPartyObj::field_12c), as read here.
struct TsDiceParam {
    u8 pad_0x0[8];
    f32 field_8;    // 0x8 copied to obj field_118
    f32 turn_speed;    // 0xc copied to obj turn_speed
};
YS_CHECK_OFFSET(TsDiceParam, turn_speed, 0xc);
