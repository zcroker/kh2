/*
 * System overview (header): Memory layouts used by unit_001bc568.cpp (YS::COMMAND_MENU,
 *   YS::PLAYER_COMMAND and the objects they point at). Only the fields that file touches are named;
 *   the rest is padding.
 * Used by: src/anon/unit_001bc568.cpp.
 * Types: YsCmdObjSub, YsCmdObj.
 */
#pragma once

#include "../common/types.h"
#include "../yasui/libys/commandelem_obj.h"
#include "../yasui/libys/obj_obj.h"
#include "../yasui/libys/playercommand_obj.h"
#include "../yasui/libys/prizebox_obj.h"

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
    s32 present_count;              // 0xacc prize counter
    u8 pad_0xad0[0x70];
    u8* field_b40;              // 0xb40
    u8 pad_0xb44[0xc];
    s32 field_b50;              // 0xb50 mode
};
YSC_CHECK(YsCmdObj, present_count, 0xacc);
YSC_CHECK(YsCmdObj, field_b40, 0xb40);
YSC_CHECK(YsCmdObj, field_b50, 0xb50);

// YsCmdElem is YsCommandElem (commandelem_obj.h).
// YsCmdSlot, YsCmdMenu, YsCmdPad and YsCmdOverride are defined in playercommand_obj.h.

// YS::PLAYER_COMMAND (playercommand_obj.h).
typedef YsPlayerCommand YsCmdPlayer;

// YS::PRIZEBOX is in yasui/libys/prizebox_obj.h.

#define YS_PRIZE(p) ((YsPrizeBox*)(p))
#define YS_CMDOBJ(p) ((YsCmdObj*)(p))
#define YS_CMDMENU(p) ((YsCmdMenu*)(p))
#define YS_CMDPLAYER(p) ((YsCmdPlayer*)(p))
