/*
 * System overview (header): Data layouts used by unit_001d3c08.cpp (YS::LIMIT_TABLE,
 *   YS::SPECIAL_COMMAND, YS::MISSION_SCORE). Reuses YsLimitData (unit_001b2780_obj.h), Mission2D
 *   (unit_001d14e0_structs.hpp) and YsPartyObj (yasui/libys/party_obj.h).
 * Used by: src/anon/unit_001d3c08.cpp.
 * Types: U1d3c08SkateUser, U1d3c08CmdMenu, U1d3c08SpecialEntry, U1d3c08Attack.
 */
#ifndef UNIT_001D3C08_STRUCTS_HPP
#define UNIT_001D3C08_STRUCTS_HPP
// Data layouts used by unit_001d3c08.cpp (YS::LIMIT_TABLE, YS::SPECIAL_COMMAND, YS::MISSION_SCORE).
// Reuses YsLimitData (unit_001b2780_obj.h), Mission2D (unit_001d14e0_structs.hpp) and
// YsPartyObj (yasui/libys/party_obj.h).
#include "../common/types.h"
#include "unit_001b2780_obj.h"
#include "unit_001d14e0_structs.hpp"
#include "../yasui/libys/party_obj.h"

#define U1D3C08_CHECK(T, f, off) typedef char check_##T##_##f[((unsigned)&((T*)0)->f == (off)) ? 1 : -1]

// Object checked by YS__SPECIAL_COMMAND__make_skateboard_menu (a party object with a word at 0xb70).
struct U1d3c08SkateUser {
    YsPartyObj party;    // 0x000
    u8 pad_0xb44[0x2c];
    s32 skate_cmd_table;       // 0xb70, 1..3 picks the skateboard command table, 0 = none
};
U1D3C08_CHECK(U1d3c08SkateUser, skate_cmd_table, 0xb70);

// Command menu filled by YS__SPECIAL_COMMAND__make_skateboard_menu.
struct U1d3c08CmdMenu {
    u8 pad_0x0[0x4];
    u32 field_4;         // 0x4
    u8 pad_0x8[0x4];
    u8 field_c[0x4];     // 0xc, list made by YS__COMMAND_MENU__make_by_table (size unknown)
};
U1D3C08_CHECK(U1d3c08CmdMenu, field_4, 0x4);
U1D3C08_CHECK(U1d3c08CmdMenu, field_c, 0xc);

// 4-byte entry of the table ys_special_command_table (YS__SPECIAL_COMMAND__set_entry_488).
struct U1d3c08SpecialEntry {
    u16 field_0;         // 0x0
    u16 field_2;         // 0x2
};

// Attack record passed to YS__MISSION_SCORE__on_attack.
struct U1d3c08Attack {
    u8 field_0;          // 0x00, key of the score table
    u8 pad_0x1[0x41];
    u16 mission_score;        // 0x42, passed to YS__MISSION_COUNT__add_decayed
};
U1D3C08_CHECK(U1d3c08Attack, mission_score, 0x42);

#endif
