#pragma once
// YS::NPC object layout as seen through raw offsets in npc.cpp.
// Only fields that npc.cpp touches are named; everything else is padding.
#include <stddef.h>
#include "../../common/types.h"

struct YsNpcVObj { void** vt; };

// YS::NPC::RTN_ACTION (0x60 bytes). Two of them live in YS::NPC at 0xa40 and 0xaa0
// (both set up by npc_trap_rtn_action_clear in the constructor).
struct YsNpcRtnAction {
    s32 field_0;           // 0x00 kind (3, 4, 5, 7 seen)
    u32 field_4;           // 0x04
    u32 field_8;           // 0x08
    u8* field_c;           // 0x0c target object
    f32 field_10[4];       // 0x10
    void* field_20;        // 0x20
    u8 field_24;           // 0x24 rtn_change_dir (see npc.hpp)
    u8 pad_0x25[3];
    f32 field_28;          // 0x28
    f32 field_2c;          // 0x2c
    u8 field_30;           // 0x30
    u8 field_31;           // 0x31
    u8 pad_0x32[0x50 - 0x32];
    f32 field_50;          // 0x50
    u8 pad_0x54[0x60 - 0x54];
};

struct YsNpcFade {
    f32 field_0;           // 0x00
    f32 field_4;           // 0x04 current value
};

struct YsNpc {
    void* vtable;          // 0x000
    u8 pad_0x4[4];
    u8* field_8;           // 0x008 data; byte [4] == 15 checked before talk scripts
    YsNpcVObj* field_c;    // 0x00c
    u8 pad_0x10[0x1c - 0x10];
    f32 field_1c;          // 0x01c
    u8 pad_0x20[0x100 - 0x20];
    s32 field_100;         // 0x100
    s32 field_104;         // 0x104
    u32 field_108;         // 0x108 flags
    u8 pad_0x10c[0x300 - 0x10c];
    u8 field_300[0x4a0 - 0x300];   // 0x300 script object (before_check / after_talk)
    u8 field_4a0[0x588 - 0x4a0];   // 0x4a0 YS::LOOKAT
    u32 field_588;         // 0x588 flags
    u8 pad_0x58c[0x600 - 0x58c];
    u32 field_600;         // 0x600 flags
    u8 pad_0x604[0x7f8 - 0x604];
    u32 field_7f8;         // 0x7f8 flags
    u8 pad_0x7fc[0x818 - 0x7fc];
    u8* field_818;         // 0x818
    u8* field_81c;         // 0x81c
    u8 pad_0x820[0x82c - 0x820];
    YsNpcFade field_82c;   // 0x82c YS::FADE
    u8 pad_0x834[0xa00 - 0x834];
    u8 field_a00;          // 0xa00
    u8 pad_0xa01[3];
    f32 field_a04;         // 0xa04
    f32 field_a08;         // 0xa08
    u8 pad_0xa0c[4];
    f32 field_a10[4];      // 0xa10
    YsNpcFade field_a20;   // 0xa20 YS::FADE
    u8 pad_0xa28[8];
    s32 field_a30;         // 0xa30
    u8 pad_0xa34[0xa40 - 0xa34];
    YsNpcRtnAction rtn_action;   // 0xa40 (YS::NPC::get_rtn_action)
    YsNpcRtnAction field_aa0;    // 0xaa0 saved copy of rtn_action
    f32 field_b00;         // 0xb00
    u32 option_flags[1];   // 0xb04 bit array (YS::NPC::set_option_flag)
    u8* field_b08;         // 0xb08 other object
    s32 field_b0c;         // 0xb0c counter
    f32 time_param[9];     // 0xb10 (YS::NPC::set_time_param)
};

#define YSNPC_CHECK(T, f, o) typedef char check_##T##_##f[(offsetof(T, f) == (o)) ? 1 : -1]
YSNPC_CHECK(YsNpcRtnAction, field_c, 0xc);
YSNPC_CHECK(YsNpcRtnAction, field_20, 0x20);
YSNPC_CHECK(YsNpcRtnAction, field_24, 0x24);
YSNPC_CHECK(YsNpcRtnAction, field_28, 0x28);
YSNPC_CHECK(YsNpcRtnAction, field_30, 0x30);
YSNPC_CHECK(YsNpcRtnAction, field_31, 0x31);
YSNPC_CHECK(YsNpcRtnAction, field_50, 0x50);
typedef char check_YsNpcRtnAction_size[(sizeof(YsNpcRtnAction) == 0x60) ? 1 : -1];
YSNPC_CHECK(YsNpc, field_c, 0xc);
YSNPC_CHECK(YsNpc, field_1c, 0x1c);
YSNPC_CHECK(YsNpc, field_108, 0x108);
YSNPC_CHECK(YsNpc, field_300, 0x300);
YSNPC_CHECK(YsNpc, field_4a0, 0x4a0);
YSNPC_CHECK(YsNpc, field_588, 0x588);
YSNPC_CHECK(YsNpc, field_600, 0x600);
YSNPC_CHECK(YsNpc, field_7f8, 0x7f8);
YSNPC_CHECK(YsNpc, field_818, 0x818);
YSNPC_CHECK(YsNpc, field_82c, 0x82c);
YSNPC_CHECK(YsNpc, field_a00, 0xa00);
YSNPC_CHECK(YsNpc, field_a10, 0xa10);
YSNPC_CHECK(YsNpc, field_a20, 0xa20);
YSNPC_CHECK(YsNpc, field_a30, 0xa30);
YSNPC_CHECK(YsNpc, rtn_action, 0xa40);
YSNPC_CHECK(YsNpc, field_aa0, 0xaa0);
YSNPC_CHECK(YsNpc, field_b00, 0xb00);
YSNPC_CHECK(YsNpc, option_flags, 0xb04);
YSNPC_CHECK(YsNpc, field_b08, 0xb08);
YSNPC_CHECK(YsNpc, field_b0c, 0xb0c);
YSNPC_CHECK(YsNpc, time_param, 0xb10);
