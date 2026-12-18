/*
 * System overview: the command menu drawing objects, field layout only.
 * What it models: dk::COMMAND_DRAW (0x2b8 bytes, one instance) that draws the battle command
 * menu: Obj2D links, the current menu type, the last game mode, a sprite and the
 * YS::PLAYER_COMMAND it shows; and dk::COMMAND_ONE (0x310 bytes, pool of 36), one menu line.
 * Connections: methods in command_draw.hpp/command_one.hpp; data from playercommand_obj.h.
 */
#pragma once
// Field layouts of dk::COMMAND_DRAW (0x2b8 bytes, allocated in func_0013b348, global
// dk_command_draw_instance) and dk::COMMAND_ONE (0x310 bytes, pool of 36 made by
// dk::COMMAND_ONE::init). Users: unit_0013a8b8 (the classes' methods), unit_003197d0 (destructors).
// The classes with methods are in command_draw.hpp and command_one.hpp.

#include "../../common/types.h"
#include "sprite_obj.h"
#include <stddef.h>

struct YsPlayerCommand;  // yasui/libys/playercommand_obj.h

// dk::COMMAND_DRAW: a dk::Obj2D (vtable dk_command_draw_vtable) holding one dk::Sprite at 0x104.
struct DkCommandDraw {
    // 0x000 to 0x017: dk::Obj2D base (same words as the start of DkSprite).
    void* vt;                  // 0x000 dk_command_draw_vtable
    u32 next;                  // 0x004 Obj2D list link
    u32 next_queue;            // 0x008 Obj2D draw-queue link
    u32 flags;                 // 0x00c Obj2D flags, cleared by the constructor
    s32 group;                 // 0x010 Obj2D draw group
    u32 task;                  // 0x014 Obj2D task handle
    void* row_sprites[4][9];      // 0x018 per menu page and row, released through vtable slot 5
    u8 field_a8[4][9];         // 0x0a8 per menu page and row
    s32 page_sel[4];           // 0x0cc per menu page
    u32 page_count[4];           // 0x0dc per menu page
    s32 menu_type;             // 0x0ec first word of the top menu, set by update
    u32 field_f0;              // 0x0f0
    s32 field_f4;              // 0x0f4
    u32 last_mode;             // 0x0f8 YS::STATUS::GetMode() of the last update
    u8 field_fc;               // 0x0fc
    u8 bg_shown;               // 0x0fd nonzero: menu background shown
    u8 field_fe;               // 0x0fe
    u8 mode_changed;               // 0x0ff 1 when the status mode changed since the last update
    u32 field_100;             // 0x100
    DkSprite sprite;           // 0x104 (its sequence at 0x11c)
    YsPlayerCommand* player_cmd; // 0x29c set by dk_command_draw_set_player_cmd
    u32 special_image;         // 0x2a0 set by setSpecialCommandImage
    u32 command_image;         // 0x2a4 set by setCommandImage
    u8 on;                     // 0x2a8 1 after on(), 0 after off()
    u8 field_2a9;              // 0x2a9
    u8 pad_2aa[2];
    f32 bg_alpha;             // 0x2ac background alpha (96 default), multiplied by scale
    f32 elem_alpha;             // 0x2b0 command element alpha, multiplied by scale
    f32 scale;             // 0x2b4 overall alpha scale
};
typedef char check_DkCommandDraw_flags[(offsetof(DkCommandDraw, flags) == 0xc) ? 1 : -1];
typedef char check_DkCommandDraw_18[(offsetof(DkCommandDraw, row_sprites) == 0x18) ? 1 : -1];
typedef char check_DkCommandDraw_a8[(offsetof(DkCommandDraw, field_a8) == 0xa8) ? 1 : -1];
typedef char check_DkCommandDraw_cc[(offsetof(DkCommandDraw, page_sel) == 0xcc) ? 1 : -1];
typedef char check_DkCommandDraw_dc[(offsetof(DkCommandDraw, page_count) == 0xdc) ? 1 : -1];
typedef char check_DkCommandDraw_ec[(offsetof(DkCommandDraw, menu_type) == 0xec) ? 1 : -1];
typedef char check_DkCommandDraw_f8[(offsetof(DkCommandDraw, last_mode) == 0xf8) ? 1 : -1];
typedef char check_DkCommandDraw_fc[(offsetof(DkCommandDraw, field_fc) == 0xfc) ? 1 : -1];
typedef char check_DkCommandDraw_sprite[(offsetof(DkCommandDraw, sprite) == 0x104) ? 1 : -1];
typedef char check_DkCommandDraw_29c[(offsetof(DkCommandDraw, player_cmd) == 0x29c) ? 1 : -1];
typedef char check_DkCommandDraw_2a8[(offsetof(DkCommandDraw, on) == 0x2a8) ? 1 : -1];
typedef char check_DkCommandDraw_2ac[(offsetof(DkCommandDraw, bg_alpha) == 0x2ac) ? 1 : -1];
typedef char check_DkCommandDraw_2b4[(offsetof(DkCommandDraw, scale) == 0x2b4) ? 1 : -1];
typedef char check_DkCommandDraw_size[(sizeof(DkCommandDraw) == 0x2b8) ? 1 : -1];

// dk::COMMAND_ONE (vtable dk_command_one_vtable): a dk::Sprite followed by its own fields and a
// second YI::SEQUENCE.
struct DkCommandOne {
    DkSprite sprite;           // 0x000 dk::Sprite body
    u32 field_198;             // 0x198
    s32 field_19c;             // 0x19c
    s32 field_1a0;             // 0x1a0
    u8 pad_1a4[4];
    s32 field_1a8;             // 0x1a8
    s32 field_1ac;             // 0x1ac
    u32 field_1b0;             // 0x1b0
    u8 seq[0x30c - 0x1b4];     // 0x1b4 YI::SEQUENCE (0x158 bytes)
    s32 number;                // 0x30c passed on to YI__SEQUENCE__SetNumber
};
typedef char check_DkCommandOne_19c[(offsetof(DkCommandOne, field_19c) == 0x19c) ? 1 : -1];
typedef char check_DkCommandOne_1a8[(offsetof(DkCommandOne, field_1a8) == 0x1a8) ? 1 : -1];
typedef char check_DkCommandOne_1b0[(offsetof(DkCommandOne, field_1b0) == 0x1b0) ? 1 : -1];
typedef char check_DkCommandOne_seq[(offsetof(DkCommandOne, seq) == 0x1b4) ? 1 : -1];
typedef char check_DkCommandOne_size[(sizeof(DkCommandOne) == 0x310) ? 1 : -1];
