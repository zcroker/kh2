/*
 * System overview: the command menu object (YS::PLAYER_COMMAND / YS::FIELD_COMMAND), layout only.
 * What it models: the battle command menu that the player points at from +0xb44: its menus
 * (YsCmdMenu: up to 8 command slots and a cursor), the pad state (YsCmdPad button bits), command
 * overrides (YsCmdOverride) and the world map slots (WmCmdSlot).
 * Main struct: YsPlayerCommand. Connections: slots hold COMMAND_ELEM ids (commandelem_obj.h); drawn
 * by dk::COMMAND_DRAW (harata/libdk/command_draw_obj.h).
 */
#pragma once

#include "../../common/types.h"
#include "commandelem_obj.h"

// YS::PLAYER_COMMAND / YS::FIELD_COMMAND: the command object a player points at from +0xb44
// (YS::PLAYER's constructor points it at ys_player_res). One definition for every unit; the old
// unit views (YsObjCommand, YsCmdPlayer, Ys1cfCommand, YsTrapCommand, WmFieldCommand,
// CmdDrawPlayerCmd) are typedefs of YsPlayerCommand. Where two units read one offset with
// different types, the offset is a union with suffixed names (see obj_obj.h).

#define YPC_OFFSETOF(T, f) ((u32)&((T*)0)->f)
#define YPC_CHECK(T, f, off) typedef char check_ypc_##T##_##f[(YPC_OFFSETOF(T, f) == (off)) ? 1 : -1]

struct YsPlayerCommand;
struct YsCmdObj;    // YS::OBJ the command belongs to (unit_001bc568_obj.h)

// YS::COMMAND_SLOT, 12 bytes (an entry of a command menu).
typedef YsCommandSlot YsCmdSlot;  // YS::COMMAND_SLOT (commandelem_obj.h)

// YS::COMMAND_MENU, 116 bytes.
struct YsCmdMenu {
    s32 index;              // 0x0 menu number inside the PLAYER_COMMAND
    YsPlayerCommand* owner; // 0x4 PLAYER_COMMAND that owns this menu
    s32 count;              // 0x8 number of slots in use, 0..8
    YsCmdSlot slot[8];      // 0xc menu entries
    s32 cursor;             // 0x6c selected slot index
    u32 cursor_id;          // 0x70 id of the slot under the cursor
};
YPC_CHECK(YsCmdMenu, slot, 0xc);
YPC_CHECK(YsCmdMenu, cursor, 0x6c);
YPC_CHECK(YsCmdMenu, cursor_id, 0x70);

// Pad state read by the menus.
struct YsCmdPad {
    u64 field_0;    // 0x0
    u64 trig;       // 0x8 button bits
};

// Override entry of a PLAYER_COMMAND, 36 bytes.
struct YsCmdOverride {
    YsCmdSlot slot;     // 0x0 replacement command slot
    u32 data[5];        // 0xc override parameters
    u8 level;           // 0x20 override level / priority, probably
    u8 pad_21[3];
};
YPC_CHECK(YsCmdOverride, data, 0xc);
YPC_CHECK(YsCmdOverride, level, 0x20);

// YS::RECOM part at PLAYER_COMMAND +0x9f8 as worldmap::Player reads it.
struct WmCmdSlot {
    u8 pad_0x0[0x26];
    u16 elem_id;                   // 0x26: command elem id for YS__COMMAND_ELEM__Get
    u8 pad_0x28[0x4];
    s32* field_2c;                  // 0x2c
};
YPC_CHECK(WmCmdSlot, elem_id, 0x26);
YPC_CHECK(WmCmdSlot, field_2c, 0x2c);

// YS::PLAYER_COMMAND, 0xab4 bytes.
struct YsPlayerCommand {
    void** vtbl;                // 0x0 vtable pointer
    u16 field_4;                // 0x4 YS::COMMAND
    u16 field_6;                // 0x6
    union {
        u32 req_flags;          // 0x8 request bits (bit 2 tested by unit_001c8e80; was flags_8)
        struct {
            u8 field_8b;        // 0x8
            u8 field_9;         // 0x9 set from YsCmdElem::field_1c by decide_command
            u8 pad_a[2];
        };
    };
    u32 field_c;                // 0xc start of a target record (func_00190140, landingGumi)
    u8 pad_10[0x20 - 0x10];
    u32 flags;                  // 0x20 bit 3 tested by COMMAND_DRAW::update (was flags_20)
    YsCmdMenu menu[19];         // 0x24 (menu[10] at 0x4ac, menu[14] at 0x67c)
    union {
        YsCmdMenu** sp;         // 0x8c0 top of the open-menu stack (0 when empty)
        u32** sp_u32;           // 0x8c0 COMMAND_DRAW view: points into stack_u32[]
    };
    YsCmdOverride over[7];      // 0x8c4 command override entries
    u8 special[0x20];           // 0x9c0 YS::SPECIAL_COMMAND
    union {
        YsCmdObj* obj;          // 0x9e0 player object (set by func_00179f10)
        u8* owner;              // 0x9e0 same, untyped
    };
    YsCmdPad* pad;              // 0x9e4
    union {
        YsCmdMenu* stack[4];    // 0x9e8 open-menu stack
        u32* stack_u32[4];      // 0x9e8 COMMAND_DRAW view (first word = menu type)
        u8* stack_u8;           // 0x9e8 passed to YS::SHEET::is_pinch (was field_9e8)
    };
    union {
        WmCmdSlot slot;         // 0x9f8 YS::RECOM (worldmap view)
        struct {
            u8 field_9f8[0xa18 - 0x9f8];
            s32 field_a18;      // 0xa18
            u8 pad_a1c[2];
            u16 cmd_elem_id;    // 0xa1e command elem id (WmCmdSlot::elem_id)
            u8 pad_a20[4];
            u32* field_a24;     // 0xa24 (WmCmdSlot::field_2c)
        };
    };
    u8 pad_a28[0xa30 - 0xa28];
    f32 move_vec[4];         // 0xa30 vector copied into the obj movement (unit_001cf0b0); [0] compared against 0
    f32 alpha;              // 0xa40 menu draw alpha
    u16 magic_list[7];         // 0xa44 magic list (FIELD_COMMAND::has_magic, COMMAND_MENU::make for menu[1])
    u8 summon_list[0xa5c - 0xa52]; // 0xa52 summon list (SUMMON_TABLE::MakeList)
    u32 target[3];              // 0xa5c target object per slot of menu[4]
    u8 changein_tgt[3][20];     // 0xa68 YS::TARGET per slot of menu[8]
    s32 menu_no;            // 0xaa4 menu number (PLAYER_COMMAND::open)
    u32 field_aa8;              // 0xaa8
    u32 field_aac;              // 0xaac
    u32 cmd_mask;           // 0xab0 bit n = command n (mask_ab0_set; Ta80YsObj::cmd_mask)
};
YPC_CHECK(YsPlayerCommand, req_flags, 0x8);
YPC_CHECK(YsPlayerCommand, field_c, 0xc);
YPC_CHECK(YsPlayerCommand, flags, 0x20);
YPC_CHECK(YsPlayerCommand, menu, 0x24);
YPC_CHECK(YsPlayerCommand, sp, 0x8c0);
YPC_CHECK(YsPlayerCommand, over, 0x8c4);
YPC_CHECK(YsPlayerCommand, special, 0x9c0);
YPC_CHECK(YsPlayerCommand, obj, 0x9e0);
YPC_CHECK(YsPlayerCommand, pad, 0x9e4);
YPC_CHECK(YsPlayerCommand, stack, 0x9e8);
YPC_CHECK(YsPlayerCommand, slot, 0x9f8);
YPC_CHECK(YsPlayerCommand, field_a18, 0xa18);
YPC_CHECK(YsPlayerCommand, cmd_elem_id, 0xa1e);
YPC_CHECK(YsPlayerCommand, field_a24, 0xa24);
YPC_CHECK(YsPlayerCommand, move_vec, 0xa30);
YPC_CHECK(YsPlayerCommand, alpha, 0xa40);
YPC_CHECK(YsPlayerCommand, target, 0xa5c);
YPC_CHECK(YsPlayerCommand, cmd_mask, 0xab0);
typedef char check_ypc_YsPlayerCommand_size[(sizeof(YsPlayerCommand) == 0xab4) ? 1 : -1];
