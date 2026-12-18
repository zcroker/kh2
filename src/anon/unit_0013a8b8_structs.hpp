/*
 * System overview (header): Field layouts used by src/anon/unit_0013a8b8.cpp (dk::COMMAND_DRAW and
 *   the objects it reaches). Names are by observed use only; unknowns are field_<hex>.
 * Used by: src/anon/unit_0013a8b8.cpp.
 * Types: CmdOnePool, CmdSpritePool, GaugeSlots, CmdMenuEntry, CmdMenu.
 */
#pragma once

#include <stddef.h>
#include "../common/types.h"
#include "../harata/libdk/sprite_obj.h"
#include "../harata/libdk/command_draw_obj.h"
#include "../yasui/libys/playercommand_obj.h"
#include "../yasui/libys/commandelem_obj.h"

// Field layouts used by src/anon/unit_0013a8b8.cpp (dk::COMMAND_DRAW and the
// objects it reaches). Names are by observed use only; unknowns are field_<hex>.

// The PLAYER_COMMAND object that COMMAND_DRAW keeps at +0x29c.
typedef YsPlayerCommand CmdDrawPlayerCmd;  // YS::PLAYER_COMMAND (playercommand_obj.h)

// dk::COMMAND_DRAW and dk::COMMAND_ONE: DkCommandDraw, DkCommandOne in ../harata/libdk/command_draw_obj.h.

// Pools made by dk::COMMAND_ONE::init: 36 COMMAND_ONE and 32 sprites, each
// followed by a free-index list and a count.
struct CmdOnePool {
    DkCommandOne e[36];
    s32 free[36];  // stack of free slot indices
    s32 n;  // number of entries in free
};
typedef char check_CmdOnePool_n[(offsetof(CmdOnePool, n) == 0x6ed0) ? 1 : -1];
struct CmdSpritePool {
    DkSprite e[32];
    s32 free[32];  // stack of free slot indices
    s32 n;  // number of entries in free
};
typedef char check_CmdSpritePool_n[(offsetof(CmdSpritePool, n) == 0x3380) ? 1 : -1];

// Three object slots plus a flag word per slot (dk__GAUGE__clearObjs clears it,
// dk::GAUGE::findObjIndex searches obj[]).
struct GaugeSlots {
    u32 obj[3];  // the 3 gauge object handles searched by findObjIndex
    u32 flags[3];              // bit 0 set when obj[] is written
};
typedef char check_GaugeSlots_flags[(offsetof(GaugeSlots, flags) == 0xc) ? 1 : -1];

// Menu as read by COMMAND_DRAW (first word = menu type).
struct CmdMenuEntry {
    u8 pad_0[2];
    u16 id;                    // passed to YS::COMMAND_ELEM::Get
    u8 pad_4;
    u8 kind;  // entry kind byte
    u8 pad_6[6];
};
struct CmdMenu {
    s32 type;  // menu type
    u8 pad_4[4];
    s32 count;  // number of used entries in ent (rows drawn 22 pixels apart)
    CmdMenuEntry ent[8];  // menu entries
    s32 sel;  // selected entry index
};
typedef char check_CmdMenuEntry_size[(sizeof(CmdMenuEntry) == 12) ? 1 : -1];
typedef char check_CmdMenu_sel[(offsetof(CmdMenu, sel) == 108) ? 1 : -1];

