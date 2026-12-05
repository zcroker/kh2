#pragma once

#include <stddef.h>
#include "../common/types.h"

// Field layouts used by src/anon/unit_0013a8b8.cpp (dk::COMMAND_DRAW and the
// objects it reaches). Names are by observed use only; unknowns are field_<hex>.

// The PLAYER_COMMAND object that COMMAND_DRAW keeps at +0x29c.
struct CmdDrawPlayerCmd {
    u8 pad_0[0x20];
    u32 flags;                 // 0x20: bit 3 tested by COMMAND_DRAW::update
    u8 pad_24[0x8c0 - 0x24];
    u32** cur;                 // 0x8c0: points into menus[]
    u8 pad_8c4[0x9e8 - 0x8c4];
    u32* menus[4];             // 0x9e8: menu stack (first word = menu type)
    u8 pad_9f8[0xa1e - 0x9f8];
    u16 field_a1e;
    u8 pad_a20[4];
    u32* field_a24;
};
typedef char check_CmdDrawPlayerCmd_flags[(offsetof(CmdDrawPlayerCmd, flags) == 0x20) ? 1 : -1];
typedef char check_CmdDrawPlayerCmd_cur[(offsetof(CmdDrawPlayerCmd, cur) == 0x8c0) ? 1 : -1];
typedef char check_CmdDrawPlayerCmd_menus[(offsetof(CmdDrawPlayerCmd, menus) == 0x9e8) ? 1 : -1];
typedef char check_CmdDrawPlayerCmd_a1e[(offsetof(CmdDrawPlayerCmd, field_a1e) == 0xa1e) ? 1 : -1];
typedef char check_CmdDrawPlayerCmd_a24[(offsetof(CmdDrawPlayerCmd, field_a24) == 0xa24) ? 1 : -1];

// Sprite object embedded in COMMAND_DRAW at +0x104 and returned by
// dk::COMMAND_DRAW::open (0x198 bytes, vtable dk_sprite_vtable).
struct CmdDrawSprite {
    void* vtable;
    u8 pad_4[8];
    u32 field_c;
    u8 pad_10[8];
    u8 field_18[0x188 - 0x18]; // sub-object, constructed by func_00239700
    s32 field_188;
    s32 field_18c;
    s32 field_190;
    u8 field_194;
    u8 pad_195[3];
};
typedef char check_CmdDrawSprite_c[(offsetof(CmdDrawSprite, field_c) == 0xc) ? 1 : -1];
typedef char check_CmdDrawSprite_18[(offsetof(CmdDrawSprite, field_18) == 0x18) ? 1 : -1];
typedef char check_CmdDrawSprite_188[(offsetof(CmdDrawSprite, field_188) == 0x188) ? 1 : -1];
typedef char check_CmdDrawSprite_194[(offsetof(CmdDrawSprite, field_194) == 0x194) ? 1 : -1];
typedef char check_CmdDrawSprite_size[(sizeof(CmdDrawSprite) == 0x198) ? 1 : -1];

// dk::COMMAND_DRAW data (0x2b8 bytes, allocated in func_0013b348, global dk_command_draw_instance).
struct CmdDrawData {
    void* vtable;              // 0x000: dk_command_draw_vtable
    u8 pad_4[8];
    u32 field_c;
    u8 pad_10[8];
    void* field_18[4][9];      // 0x018: per menu page and row, released through vtable slot 5
    u8 field_a8[4][9];         // 0x0a8: per menu page and row
    s32 field_cc[4];           // 0x0cc: per menu page
    u32 field_dc[4];           // 0x0dc: per menu page
    s32 menu_type;             // 0x0ec: first word of the top menu, set by update
    u32 field_f0;
    s32 field_f4;
    u32 last_mode;             // 0x0f8: YS::STATUS::GetMode() of the last update
    u8 field_fc;
    u8 field_fd;
    u8 field_fe;
    u8 field_ff;
    u32 field_100;
    CmdDrawSprite sprite;      // 0x104
    CmdDrawPlayerCmd* player_cmd; // 0x29c: set by dk_command_draw_set_player_cmd
    u32 special_image;         // 0x2a0: set by setSpecialCommandImage
    u32 command_image;         // 0x2a4: set by setCommandImage
    u8 on;                     // 0x2a8: 1 after on(), 0 after off()
    u8 field_2a9;
    u8 pad_2aa[2];
    f32 field_2ac;
    f32 field_2b0;
    f32 field_2b4;
};
typedef char check_CmdDrawData_18[(offsetof(CmdDrawData, field_18) == 0x18) ? 1 : -1];
typedef char check_CmdDrawData_a8[(offsetof(CmdDrawData, field_a8) == 0xa8) ? 1 : -1];
typedef char check_CmdDrawData_cc[(offsetof(CmdDrawData, field_cc) == 0xcc) ? 1 : -1];
typedef char check_CmdDrawData_dc[(offsetof(CmdDrawData, field_dc) == 0xdc) ? 1 : -1];
typedef char check_CmdDrawData_ec[(offsetof(CmdDrawData, menu_type) == 0xec) ? 1 : -1];
typedef char check_CmdDrawData_f8[(offsetof(CmdDrawData, last_mode) == 0xf8) ? 1 : -1];
typedef char check_CmdDrawData_fc[(offsetof(CmdDrawData, field_fc) == 0xfc) ? 1 : -1];
typedef char check_CmdDrawData_sprite[(offsetof(CmdDrawData, sprite) == 0x104) ? 1 : -1];
typedef char check_CmdDrawData_29c[(offsetof(CmdDrawData, player_cmd) == 0x29c) ? 1 : -1];
typedef char check_CmdDrawData_2a8[(offsetof(CmdDrawData, on) == 0x2a8) ? 1 : -1];
typedef char check_CmdDrawData_2ac[(offsetof(CmdDrawData, field_2ac) == 0x2ac) ? 1 : -1];
typedef char check_CmdDrawData_2b4[(offsetof(CmdDrawData, field_2b4) == 0x2b4) ? 1 : -1];
typedef char check_CmdDrawData_size[(sizeof(CmdDrawData) == 0x2b8) ? 1 : -1];

// dk::COMMAND_ONE (0x310 bytes): a CmdDrawSprite followed by its own fields.
struct CmdOneData {
    CmdDrawSprite sprite;
    u32 field_198;
    s32 field_19c;
    s32 field_1a0;
    u8 pad_1a4[4];
    s32 field_1a8;
    s32 field_1ac;
    u32 field_1b0;
    u8 seq[0x30c - 0x1b4];     // 0x1b4: YI::SEQUENCE
    s32 number;                // 0x30c: passed on to YI__SEQUENCE__SetNumber
};
typedef char check_CmdOneData_19c[(offsetof(CmdOneData, field_19c) == 0x19c) ? 1 : -1];
typedef char check_CmdOneData_1a8[(offsetof(CmdOneData, field_1a8) == 0x1a8) ? 1 : -1];
typedef char check_CmdOneData_1b0[(offsetof(CmdOneData, field_1b0) == 0x1b0) ? 1 : -1];
typedef char check_CmdOneData_seq[(offsetof(CmdOneData, seq) == 0x1b4) ? 1 : -1];
typedef char check_CmdOneData_size[(sizeof(CmdOneData) == 0x310) ? 1 : -1];

// Pools made by dk::COMMAND_ONE::init: 36 COMMAND_ONE and 32 sprites, each
// followed by a free-index list and a count.
struct CmdOnePool {
    CmdOneData e[36];
    s32 free[36];
    s32 n;
};
typedef char check_CmdOnePool_n[(offsetof(CmdOnePool, n) == 0x6ed0) ? 1 : -1];
struct CmdSpritePool {
    CmdDrawSprite e[32];
    s32 free[32];
    s32 n;
};
typedef char check_CmdSpritePool_n[(offsetof(CmdSpritePool, n) == 0x3380) ? 1 : -1];

// Three object slots plus a flag word per slot (dk__GAUGE__clearObjs clears it,
// dk::GAUGE::findObjIndex searches obj[]).
struct GaugeSlots {
    u32 obj[3];
    u32 flags[3];              // bit 0 set when obj[] is written
};
typedef char check_GaugeSlots_flags[(offsetof(GaugeSlots, flags) == 0xc) ? 1 : -1];

// Menu as read by COMMAND_DRAW (first word = menu type).
struct CmdMenuEntry {
    u8 pad_0[2];
    u16 id;                    // passed to YS::COMMAND_ELEM::Get
    u8 pad_4;
    u8 kind;
    u8 pad_6[6];
};
struct CmdMenu {
    s32 type;
    u8 pad_4[4];
    s32 count;
    CmdMenuEntry ent[8];
    s32 sel;
};
typedef char check_CmdMenuEntry_size[(sizeof(CmdMenuEntry) == 12) ? 1 : -1];
typedef char check_CmdMenu_sel[(offsetof(CmdMenu, sel) == 108) ? 1 : -1];

// Element returned by YS::COMMAND_ELEM::Get.
struct CmdElem {
    u8 pad_0[8];
    u32 field_8;               // passed to func_00192048
    s32 flags;                 // bit 3 tested by the command row draw
};
typedef char check_CmdElem_flags[(offsetof(CmdElem, flags) == 12) ? 1 : -1];
