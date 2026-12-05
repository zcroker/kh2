#pragma once

#include "../common/types.h"
#include "../yasui/libys/obj_obj.h"
#include "../yasui/libys/playercommand_obj.h"

// Memory layouts used by unit_001bc568.cpp (YS::COMMAND_MENU, YS::PLAYER_COMMAND and the objects
// they point at). Only the fields that file touches are named; the rest is padding.

#define YSC_OFFSETOF(T, f) ((u32)&((T*)0)->f)
#define YSC_CHECK(T, f, off) typedef char check_##T##_##f[(YSC_OFFSETOF(T, f) == (off)) ? 1 : -1]

// Object at YS::OBJ +0xc.
struct YsCmdObjSub {
    u8 pad_0[8];
    u32 flags;                  // 0x8
};

// YS::OBJ (the player object a PLAYER_COMMAND belongs to, prize targets).
struct YsCmdObj : YsObj {
    u8 pad_0x9b4[0x118];
    s32 field_acc;              // 0xacc prize counter
    u8 pad_0xad0[0x70];
    u8* field_b40;              // 0xb40
    u8 pad_0xb44[0xc];
    s32 field_b50;              // 0xb50 mode
};
YSC_CHECK(YsCmdObj, field_acc, 0xacc);
YSC_CHECK(YsCmdObj, field_b40, 0xb40);
YSC_CHECK(YsCmdObj, field_b50, 0xb50);

// YS::COMMAND_ELEM (command table record, from YS__COMMAND_ELEM__Get).
struct YsCmdElem {
    u16 field_0;    // 0x0
    u16 kind;       // 0x2
    s16 field_4;    // 0x4
    s8 submenu;     // 0x6 menu opened by this command (< 0: none)
    u8 field_7;     // 0x7
    u8 pad_8[0x1c - 0x8];
    u8 field_1c;    // 0x1c
};
YSC_CHECK(YsCmdElem, submenu, 0x6);
YSC_CHECK(YsCmdElem, field_1c, 0x1c);

// YsCmdSlot, YsCmdMenu, YsCmdPad and YsCmdOverride are defined in playercommand_obj.h.

// YS::PLAYER_COMMAND (playercommand_obj.h).
typedef YsPlayerCommand YsCmdPlayer;

// YS::PRIZEBOX (a YS::OBJ, 0x9f0 bytes, allocated by YS__PRIZEBOX__Appear).
struct YsPrizeBox : YsObj {
    u32 item;                   // 0x9b4 item id
    f32 scale_base;             // 0x9b8
    f32 time;                   // 0x9bc fly-to-getter time left
    f32 time_max;               // 0x9c0
    u8 pad_0x9c4[0xc];
    f32 dir[4];                 // 0x9d0 offset from the getter at pickup
    u32 state;                  // 0x9e0 bits (1: landed, 4: taken)
    s32 bounce;                 // 0x9e4 bounce count
    YsCmdObj* getter;           // 0x9e8
    u8 pad_0x9ec[0x4];
};
YSC_CHECK(YsPrizeBox, item, 0x9b4);
YSC_CHECK(YsPrizeBox, time_max, 0x9c0);
YSC_CHECK(YsPrizeBox, dir, 0x9d0);
YSC_CHECK(YsPrizeBox, getter, 0x9e8);
typedef char check_YsPrizeBox_size[(sizeof(YsPrizeBox) == 0x9f0) ? 1 : -1];

#define YS_PRIZE(p) ((YsPrizeBox*)(p))
#define YS_CMDOBJ(p) ((YsCmdObj*)(p))
#define YS_CMDMENU(p) ((YsCmdMenu*)(p))
#define YS_CMDPLAYER(p) ((YsCmdPlayer*)(p))
