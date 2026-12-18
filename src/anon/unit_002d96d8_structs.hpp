/*
 * The Pooh honey hunt minigame in the 100 Acre Wood ("hachimitsu" is honey). The minigame object
 * (global ti_mini_game_current) has an "over" flag that stops everything; Ti::MGHachimitsuPlayer
 * is the special player with its move vector and motion. Used by unit_002d96d8.cpp.
 */
#ifndef UNIT_002D96D8_STRUCTS_HPP
#define UNIT_002D96D8_STRUCTS_HPP
// Data layouts used by unit_002d96d8.cpp (Ti::MGHachimitsuPlayer, Pooh honey minigame).
// Offsets come from the matched code; field_<hex> names are fields whose use is not yet clear.
#include "../common/types.h"

#define U2D96D8_CHECK(T, f, off) typedef char check_##T##_##f[((unsigned)&((T*)0)->f == (off)) ? 1 : -1]

// Ti::MGHachimitsu game object (global ti_mini_game_current).
struct HachiGame {
    u8 pad_0x000[0xc9];
    u8 over;             // 0xc9, nothing runs while set
    u8 pad_0x0ca[0x1e0 - 0xca];
    u8 field_1e0;        // 0x1e0
};
U2D96D8_CHECK(HachiGame, over, 0xc9);
U2D96D8_CHECK(HachiGame, field_1e0, 0x1e0);

// Ti::MGHachimitsuPlayer
struct HachiPlayer {
    void* vtbl;          // 0x000
    u8 pad_0x004[0xc];
    f32 move_x;          // 0x010, x of the move vector
    u8 pad_0x014[0x140 - 0x14];
    u8 motion[0x20];     // 0x140, YS::MOTION (size unknown)
    u32 flags;           // 0x160
    u8 pad_0x164[0xb44 - 0x164];
    s32 field_b44;       // 0xb44
    u8 pad_0xb48[0xbf0 - 0xb48];
    u8* pot;             // 0xbf0, Ti::MGHachimitsuPo (entry 1630)
    u8* pooh;            // 0xbf4, entry 1633
    f32 field_bf8;       // 0xbf8
    u8 skip_hit_check;        // 0xbfc
    u8 pad_0xbfd[0x3];
    u32 field_c00;       // 0xc00
    u8 field_c04;        // 0xc04
    u8 pad_0xc05[0xc10 - 0xc05];
    u8 field_c10[0x40];  // 0xc10, matrix
    u8 field_c50[0x40];  // 0xc50
    u8* effect_target;   // 0xc90, object the effect at 0xc98 follows
    u32 effect_self;     // 0xc94, effect handle that follows this object
    u32 effect;          // 0xc98, effect handle that follows effect_target
};
U2D96D8_CHECK(HachiPlayer, move_x, 0x10);
U2D96D8_CHECK(HachiPlayer, motion, 0x140);
U2D96D8_CHECK(HachiPlayer, flags, 0x160);
U2D96D8_CHECK(HachiPlayer, field_b44, 0xb44);
U2D96D8_CHECK(HachiPlayer, pot, 0xbf0);
U2D96D8_CHECK(HachiPlayer, pooh, 0xbf4);
U2D96D8_CHECK(HachiPlayer, field_bf8, 0xbf8);
U2D96D8_CHECK(HachiPlayer, skip_hit_check, 0xbfc);
U2D96D8_CHECK(HachiPlayer, field_c00, 0xc00);
U2D96D8_CHECK(HachiPlayer, field_c04, 0xc04);
U2D96D8_CHECK(HachiPlayer, field_c10, 0xc10);
U2D96D8_CHECK(HachiPlayer, field_c50, 0xc50);
U2D96D8_CHECK(HachiPlayer, effect_target, 0xc90);
U2D96D8_CHECK(HachiPlayer, effect_self, 0xc94);
U2D96D8_CHECK(HachiPlayer, effect, 0xc98);
typedef char check_HachiPlayer_size[(sizeof(HachiPlayer) == 0xc9c) ? 1 : -1];

#endif
