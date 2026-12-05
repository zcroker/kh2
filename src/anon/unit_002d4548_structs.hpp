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
    u8 pad_0x24[0x9c - 0x24];
    f32 field_9c;           // 0x09c
    f32 field_a0;           // 0x0a0
    f32 field_a4;           // 0x0a4
    f32 field_a8;           // 0x0a8
    u8 pad_0xac[0xcc - 0xac];
    f32 field_cc;           // 0x0cc
    u8 pad_0xd0[0x100 - 0xd0];
    f32 field_100;          // 0x100
    f32 field_104;          // 0x104
};
U2D4548_CHECK(MGOConfig, field_4, 0x4);
U2D4548_CHECK(MGOConfig, field_1c, 0x1c);
U2D4548_CHECK(MGOConfig, field_20, 0x20);
U2D4548_CHECK(MGOConfig, field_9c, 0x9c);
U2D4548_CHECK(MGOConfig, field_a8, 0xa8);
U2D4548_CHECK(MGOConfig, field_cc, 0xcc);
U2D4548_CHECK(MGOConfig, field_100, 0x100);
U2D4548_CHECK(MGOConfig, field_104, 0x104);

// Any object walked by YS::OBJ::Each in func_002d5958. Only the fields used in this unit.
struct MGOAnyObj {
    u8 pad_0x0[0x588];
    u32 field_588;          // 0x588 (bit 0x8000000 tested)
    u8 pad_0x58c[0xaf0 - 0x58c];
    u8 field_af0[4];        // 0xaf0 (passed to func_002cf270)
};
U2D4548_CHECK(MGOAnyObj, field_588, 0x588);
U2D4548_CHECK(MGOAnyObj, field_af0, 0xaf0);
