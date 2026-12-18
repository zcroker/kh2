/*
 * System overview (header): Data layouts used by unit_001c91c8.cpp (YS::ACTION_LKDASH). The acting
 *   object is a YS::OBJ seen through YsPartyObj (yasui/libys/party_obj.h).
 * Used by: src/anon/unit_001c91c8.cpp.
 * Types: U1c91c8Param, U1c91c8Cfg.
 */
#ifndef UNIT_001C91C8_STRUCTS_HPP
#define UNIT_001C91C8_STRUCTS_HPP
// Data layouts used by unit_001c91c8.cpp (YS::ACTION_LKDASH). The acting object is a YS::OBJ seen
// through YsPartyObj (yasui/libys/party_obj.h).
#include "../common/types.h"
#include "../yasui/libys/party_obj.h"

#define U1C91C8_CHECK(T, f, off) typedef char check_##T##_##f[((unsigned)&((T*)0)->f == (off)) ? 1 : -1]

// Record at YsPartyObj.field_12c.
struct U1c91c8Param {
    u8 pad_0x00[0x24];
    f32 dash_speed;        // 0x24, dash speed (scales the move vector, copied to field_10[3])
    f32 field_28;        // 0x28, limit value while dashing
};
U1C91C8_CHECK(U1c91c8Param, dash_speed, 0x24);
U1C91C8_CHECK(U1c91c8Param, field_28, 0x28);

// Global settings block ys_pref_player (other view: Cfg in unit_001c91c8.cpp).
struct U1c91c8Cfg {
    u8 pad_0x00[0xc0];
    f32 field_c0;        // 0xc0, start value of YsPartyObj.field_f0
    f32 field_c4;        // 0xc4, limit value after the timer ran out
    f32 field_c8;        // 0xc8, limit value while bit 0x20 is set
    f32 field_cc;        // 0xcc
};
U1C91C8_CHECK(U1c91c8Cfg, field_c0, 0xc0);
U1C91C8_CHECK(U1c91c8Cfg, field_cc, 0xcc);

#endif
