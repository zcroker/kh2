#pragma once
// Layouts seen through raw offsets in unit_002d4548.cpp (Ti::MGOarashi minigame objects).
#include "../common/types.h"
#include <stddef.h>

#define U2D4548_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// Object reached through MGOarashiPlayer+0xc; kind 0x37/0x38 are checked by the player.
struct MGOPlayerInfo {
    u32 field_0;            // 0x00
    s32 kind;               // 0x04
};

// Ti::MGOarashiPlayer (derived from YS::PLAYER). Only the fields used in this unit.
struct MGOPlayer {
    u8 pad_0x0[0xc];
    MGOPlayerInfo* info;    // 0x00c
    u8 pad_0x10[0x1c - 0x10];
    f32 field_1c;           // 0x01c
    u8 pad_0x20[0x140 - 0x20];
    u8 motion[0x160 - 0x140];   // 0x140 (passed to YS::MOTION functions)
    u32 field_160;          // 0x160 (bit 0x10 tested)
    u8 pad_0x164[0x238 - 0x164];
    u8 field_238;           // 0x238 (bit 1 tested)
    u8 pad_0x239[0x540 - 0x239];
    f32 pos[4];             // 0x540
    f32 field_550;          // 0x550
    u8 pad_0x554[0x9f4 - 0x554];
    u8 field_9f4[0xbf0 - 0x9f4];    // 0x9f4 (passed to func_00190128)
    f32 field_bf0;          // 0xbf0
    u8 pad_0xbf4[0xc14 - 0xbf4];
    u8* field_c14;          // 0xc14 (object: target pos, collision)
    u8* field_c18;          // 0xc18 (object: its +0x140 gets a motion)
    u32 field_c1c;          // 0xc1c (object handle; set by Ti__MGOarashiPiglet__set_field3100)
    f32 field_c20[4];       // 0xc20 (direction; [0] set to +-1, [3] flag)
    u32 field_c30;          // 0xc30 (effect handle)
    u32 field_c34;          // 0xc34 (effect handle)
    u32 field_c38;          // 0xc38 (MGOarashiGimObj for the tornado attack)
    s32 field_c3c;          // 0xc3c
};
U2D4548_CHECK(MGOPlayer, info, 0xc);
U2D4548_CHECK(MGOPlayer, field_1c, 0x1c);
U2D4548_CHECK(MGOPlayer, motion, 0x140);
U2D4548_CHECK(MGOPlayer, field_160, 0x160);
U2D4548_CHECK(MGOPlayer, field_238, 0x238);
U2D4548_CHECK(MGOPlayer, pos, 0x540);
U2D4548_CHECK(MGOPlayer, field_550, 0x550);
U2D4548_CHECK(MGOPlayer, field_9f4, 0x9f4);
U2D4548_CHECK(MGOPlayer, field_bf0, 0xbf0);
U2D4548_CHECK(MGOPlayer, field_c14, 0xc14);
U2D4548_CHECK(MGOPlayer, field_c1c, 0xc1c);
U2D4548_CHECK(MGOPlayer, field_c20, 0xc20);
U2D4548_CHECK(MGOPlayer, field_c30, 0xc30);
U2D4548_CHECK(MGOPlayer, field_c38, 0xc38);
U2D4548_CHECK(MGOPlayer, field_c3c, 0xc3c);

// Ti::MGOarashiPiglet. Only the fields used in this unit.
struct MGOPiglet {
    u8 pad_0x0[0xb30];
    f32 dir[4];             // 0xb30 (xy picked at random, normalized; w kept)
    u8 pad_0xb40[0xc88 - 0xb40];
    u8 voice[4];            // 0xc88 Ti::IntervalVoice (size unknown)
};
U2D4548_CHECK(MGOPiglet, dir, 0xb30);
U2D4548_CHECK(MGOPiglet, voice, 0xc88);

// Ti::MGOarashiPo. Only the fields used in this unit.
struct MGOPo {
    u8 pad_0x0[0x10];
    f32 field_10[4];        // 0x010 (movement vector; [3] = speed)
    u8 pad_0x20[0x108 - 0x20];
    u32 field_108;          // 0x108 (bit 2 set)
    u8 pad_0x10c[0xb20 - 0x10c];
    f32 field_b20[4];       // 0xb20 (direction)
    u32 field_b30;          // 0xb30
    f32 field_b34;          // 0xb34 (time, see get_separate_speed)
    u8 voice[4];            // 0xb38 Ti::IntervalVoice (size unknown)
};
U2D4548_CHECK(MGOPo, field_10, 0x10);
U2D4548_CHECK(MGOPo, field_108, 0x108);
U2D4548_CHECK(MGOPo, field_b20, 0xb20);
U2D4548_CHECK(MGOPo, field_b30, 0xb30);
U2D4548_CHECK(MGOPo, field_b34, 0xb34);
U2D4548_CHECK(MGOPo, voice, 0xb38);

// Ti::MGOarashi settings block returned by func_002d1878. Only the fields used in this unit.
struct MGOConfig {
    u8 pad_0x0[0x4];
    f32 field_4;            // 0x004
    u8 pad_0x8[0x1c - 0x8];
    f32 field_1c;           // 0x01c
    f32 field_20;           // 0x020
    u8 pad_0x24[0x50 - 0x24];
    f32 field_50;           // 0x050 (prize fall interval, see reserve_fall_prize)
    u8 pad_0x54[0x9c - 0x54];
    f32 field_9c;           // 0x09c
    f32 field_a0;           // 0x0a0
    f32 field_a4;           // 0x0a4
    f32 field_a8;           // 0x0a8
    f32 field_ac;           // 0x0ac tornado start timer (ACTION_PO_OARASHI_TORNADO_S::start)
    f32 field_b0;           // 0x0b0 timer set by ti_oarashi_timed_action_start
    u8 pad_0xb4[0xcc - 0xb4];
    f32 field_cc;           // 0x0cc
    f32 field_d0;           // 0x0d0
    f32 field_d4;           // 0x0d4
    u8 pad_0xd8[0x100 - 0xd8];
    f32 field_100;          // 0x100
    f32 field_104;          // 0x104
};
U2D4548_CHECK(MGOConfig, field_4, 0x4);
U2D4548_CHECK(MGOConfig, field_1c, 0x1c);
U2D4548_CHECK(MGOConfig, field_20, 0x20);
U2D4548_CHECK(MGOConfig, field_50, 0x50);
U2D4548_CHECK(MGOConfig, field_9c, 0x9c);
U2D4548_CHECK(MGOConfig, field_a8, 0xa8);
U2D4548_CHECK(MGOConfig, field_ac, 0xac);
U2D4548_CHECK(MGOConfig, field_b0, 0xb0);
U2D4548_CHECK(MGOConfig, field_cc, 0xcc);
U2D4548_CHECK(MGOConfig, field_d0, 0xd0);
U2D4548_CHECK(MGOConfig, field_d4, 0xd4);
U2D4548_CHECK(MGOConfig, field_100, 0x100);
U2D4548_CHECK(MGOConfig, field_104, 0x104);
typedef char check_size_MGOConfig[(sizeof(MGOConfig) == 0x108) ? 1 : -1];

// Any object walked by YS::OBJ::Each in func_002d5958. Only the fields used in this unit.
struct MGOAnyObj {
    u8 pad_0x0[0x8];
    s32* entry;             // 0x008 (first word = object id, e.g. 1565)
    u8 pad_0xc[0x588 - 0xc];
    u32 field_588;          // 0x588 (bit 0x8000000 tested)
    u8 pad_0x58c[0xaf0 - 0x58c];
    u8 field_af0[4];        // 0xaf0 (passed to func_002cf270)
};
U2D4548_CHECK(MGOAnyObj, entry, 0x8);
U2D4548_CHECK(MGOAnyObj, field_588, 0x588);
U2D4548_CHECK(MGOAnyObj, field_af0, 0xaf0);

// Ti::MGOarashi (the minigame manager, ti_mini_game_current). Only the fields used in unit_002d2498.cpp.
struct MGOArashi {
    u8 pad_0x0[0x58];
    u8 field_58;            // 0x058 (clamp to view when set)
    u8 pad_0x59[0x140 - 0x59];
    u32 slot_140[3];        // 0x140 ([1] and [2]: current tornado for ids 2031 and 2032)
};
U2D4548_CHECK(MGOArashi, field_58, 0x58);
U2D4548_CHECK(MGOArashi, slot_140, 0x140);

// Collision record returned by YS::OBJ::search_collision. Only the field used here.
struct MGOCollision {
    u8 pad_0x0[0x10];
    s16 radius;             // 0x10 (compared with a distance)
};
U2D4548_CHECK(MGOCollision, radius, 0x10);

// Prize object returned by YS::PRIZE_PO::AppearForPO06. Only the fields set in unit_002d2498.cpp.
struct MGOPrize {
    u8 pad_0x0[0x40];
    f32 field_40;           // 0x040
    u8 pad_0x44[0x60 - 0x44];
    f32 field_60;           // 0x060
    f32 field_64;           // 0x064
    f32 field_68;           // 0x068
    u8 pad_0x6c[0x70 - 0x6c];
    u8 pos[16];             // 0x070 (quadword)
    u8 pad_0x80[0xa0 - 0x80];
    f32 field_a0;           // 0x0a0
    u8 pad_0xa4[0xa8 - 0xa4];
    f32 field_a8;           // 0x0a8
    f32 field_ac;           // 0x0ac
    u8 pad_0xb0[0xb4 - 0xb0];
    f32 field_b4;           // 0x0b4
};
U2D4548_CHECK(MGOPrize, field_40, 0x40);
U2D4548_CHECK(MGOPrize, field_60, 0x60);
U2D4548_CHECK(MGOPrize, pos, 0x70);
U2D4548_CHECK(MGOPrize, field_a0, 0xa0);
U2D4548_CHECK(MGOPrize, field_a8, 0xa8);
U2D4548_CHECK(MGOPrize, field_b4, 0xb4);

// Ti::MGOarashiGimObj and its subclass Ti::MGOarashiPiglet, as seen in unit_002d2498.cpp.
// field_c84 and voice are only set up by the Piglet constructors (same offsets as MGOPiglet).
struct MGOGimObj {
    u8* vtable;             // 0x000
    u8 pad_0x4[0x8 - 0x4];
    s32* entry;             // 0x008 (first word = object id)
    u8 pad_0xc[0x108 - 0xc];
    u32 flags_108;          // 0x108 (ctor sets bit 0x1)
    u32 flags_10c;          // 0x10c (ctor sets bit 0x8000)
    u8 pad_0x110[0x3b0 - 0x110];
    u32 field_3b0;          // 0x3b0
    u8 pad_0x3b4[0x510 - 0x3b4];
    void* clsn;             // 0x510 (passed to YS::OBJCLSN::calc_bounding_box)
    u8 pad_0x514[0x540 - 0x514];
    f32 pos[4];             // 0x540
    u8 pad_0x550[0x588 - 0x550];
    u32 flags_588;          // 0x588
    u8 pad_0x58c[0xaf0 - 0x58c];
    u8 lflag[8];            // 0xaf0 Ti::LFlag
    u32 field_af8;          // 0xaf8 (exec returns early when zero)
    u8 pad_0xafc[0xb24 - 0xafc];
    f32 field_b24;          // 0xb24 (ctor clears it)
    u8 pad_0xb28[0xb30 - 0xb28];
    f32 dir[3];             // 0xb30 (Piglet reads 0xb30-0xb3f as one vector, w = speed)
    u32 field_b3c;          // 0xb3c (cleared by start_tornado_attack)
    f32 field_b40[4];       // 0xb40
    f32 angle;              // 0xb50 (wrapped to -pi..pi, fed to cos/sin)
    f32 field_b54;          // 0xb54 (scales the cos/sin offset)
    f32 field_b58;          // 0xb58 (added to angle each frame)
    u8 pad_0xb5c[0xb6c - 0xb5c];
    s32 field_b6c;          // 0xb6c
    u8 pad_0xb70[0xb7c - 0xb70];
    f32 timer;              // 0xb7c (counted down in post_exec; vtable slot 8 called at zero)
    f32 field_b80[65];      // 0xb80 (prize fall times, see reserve_fall_prize)
    u8 field_c84;           // 0xc84 (Piglet)
    u8 pad_0xc85[0xc88 - 0xc85];
    u8 voice[4];            // 0xc88 Ti::IntervalVoice (Piglet, size unknown)
};
U2D4548_CHECK(MGOGimObj, entry, 0x8);
U2D4548_CHECK(MGOGimObj, flags_108, 0x108);
U2D4548_CHECK(MGOGimObj, flags_10c, 0x10c);
U2D4548_CHECK(MGOGimObj, field_3b0, 0x3b0);
U2D4548_CHECK(MGOGimObj, clsn, 0x510);
U2D4548_CHECK(MGOGimObj, pos, 0x540);
U2D4548_CHECK(MGOGimObj, flags_588, 0x588);
U2D4548_CHECK(MGOGimObj, lflag, 0xaf0);
U2D4548_CHECK(MGOGimObj, field_af8, 0xaf8);
U2D4548_CHECK(MGOGimObj, field_b24, 0xb24);
U2D4548_CHECK(MGOGimObj, dir, 0xb30);
U2D4548_CHECK(MGOGimObj, field_b3c, 0xb3c);
U2D4548_CHECK(MGOGimObj, field_b40, 0xb40);
U2D4548_CHECK(MGOGimObj, angle, 0xb50);
U2D4548_CHECK(MGOGimObj, field_b58, 0xb58);
U2D4548_CHECK(MGOGimObj, field_b6c, 0xb6c);
U2D4548_CHECK(MGOGimObj, timer, 0xb7c);
U2D4548_CHECK(MGOGimObj, field_b80, 0xb80);
U2D4548_CHECK(MGOGimObj, field_c84, 0xc84);
U2D4548_CHECK(MGOGimObj, voice, 0xc88);
