#pragma once

#include "../../common/types.h"
#include "party_obj.h"

// Memory layout of a YS::PLAYER object (Sora), as seen from player.cpp. The first 0xb38 bytes are
// the YS::PARTY part (see party_obj.h, same names where both files touch a field); the player's own
// fields start at 0xb38. Only the fields player.cpp touches are named; the rest is padding.

#define YS_PLAYER(p) ((YsPlayerObj*)(p))

// YsPlayerC (object at player+0x00c) is defined in party_obj.h.

// YS::SHEET at player+0x48c (add_drive_time, add_drive, is_mpdrive).
struct YsPlayerSheet {
    u8 pad_0x0[4];
    s32 field_4;     // 0x004 divisor in add_hp
    u8 pad_0x8[0x1a7];
    u8 field_1af;    // 0x1af state switched on (1, 2, 3)
    u8 pad_0x1b0[4];
    f32 field_1b4;   // 0x1b4
    u8 pad_0x1b8[0x98];
    u32 flags_250;   // 0x250
    u8 pad_0x254[8];
    u8* owner;       // 0x25c set to the player by the constructor
};
YS_CHECK_OFFSET(YsPlayerSheet, field_1af, 0x1af);
YS_CHECK_OFFSET(YsPlayerSheet, flags_250, 0x250);
YS_CHECK_OFFSET(YsPlayerSheet, owner, 0x25c);

// YS::PLAYER_COMMAND at player+0xb44 (close_submenu); the constructor points it at D_01c5f530.
struct YsPlayerCommand {
    u8 pad_0x0[4];
    u16 field_4;     // 0x004
    u16 field_6;     // 0x006
    u32 flags_8;     // 0x008
    u32 field_c;     // 0x00c start of a target record (func_00190140)
    u8 pad_0x10[0x9d0];
    u8* owner;       // 0x9e0 set to the player by func_00179f10
    u8 pad_0x9e4[0x4c];
    f32 field_a30[4];  // 0xa30 vector
};
YS_CHECK_OFFSET(YsPlayerCommand, field_c, 0xc);
YS_CHECK_OFFSET(YsPlayerCommand, owner, 0x9e0);
YS_CHECK_OFFSET(YsPlayerCommand, field_a30, 0xa30);

struct YsPlayerObj {
    u8* vt;                     // 0x000 vtable (D_0034e958)
    u8 pad_0x4[8];
    YsPlayerC* field_c;         // 0x00c
    f32 field_10[4];            // 0x010 vector
    f32 field_20[4];            // 0x020 vector
    u8 pad_0x30[0xc0];
    union {
        f32 field_f0;           // 0x0f0
        u8* field_f0_ptr;       // 0x0f0 (ability_glide stores a table entry here)
    };
    f32 field_f4;               // 0x0f4
    f32 field_f8;               // 0x0f8
    u8 pad_0xfc[0xc];
    u32 flags_108;              // 0x108
    u32 flags_10c;              // 0x10c
    u8 pad_0x110[0xc];
    f32 field_11c;              // 0x11c (glide start/end set it from a table entry or param record)
    u8 pad_0x120[0xc];
    u8* field_12c;              // 0x12c parameter record
    u8 pad_0x130[0x10];
    u8 motion_140[0x14];        // 0x140 start of the motion sub-object (YsMotion)
    s32 field_154;              // 0x154 current motion number (motion_140 + 0x14)
    u8 pad_0x158[8];
    u32 flags_160;              // 0x160
    u8 pad_0x164[0x170];
    void* field_2d4;            // 0x2d4 callback (motion_140 + 0x194)
    u8 pad_0x2d8[0x1b4];
    YsPlayerSheet* sheet;       // 0x48c YS::SHEET
    u8 pad_0x490[0xb0];
    f32 field_540[4];           // 0x540 vector
    u8 pad_0x550[0x38];
    u32 flags_588;              // 0x588
    u8 pad_0x58c[0x44];
    f32 field_5d0[4];           // 0x5d0 vector (barrier effect position)
    u8 pad_0x5e0[0x12];
    u16 field_5f2;              // 0x5f2 0xffff = none (exec_barrier_effect)
    u16 field_5f4;              // 0x5f4 0xffff = none (check_message_wall)
    u8 pad_0x5f6[0x172];
    u32 flags_768;              // 0x768
    u8 pad_0x76c[0x8c];
    u32 flags_7f8;              // 0x7f8
    u8 pad_0x7fc[0x1f8];
    u8 field_9f4[0xdc];         // 0x9f4 target record (lockon_magic)
    f32 field_ad0[4];           // 0xad0 vector
    u8 pad_0xae0[0x48];
    s32 field_b28;              // 0xb28 result of YS__MAGIC__Cast
    u8 pad_0xb2c[0xc];
    u64* field_b38;             // 0xb38 constructor argument a3
    u32 indication;             // 0xb3c YS::INDICATION (start/exec/hide/end)
    u8* field_b40;              // 0xb40 points at D_01c5f530 + 0xac0
    YsPlayerCommand* command;   // 0xb44 YS::PLAYER_COMMAND (D_01c5f530)
    u32 field_b48;              // 0xb48
    s32 field_b4c;              // 0xb4c
    s32 kind;                   // 0xb50 constructor argument
    void* barrier_effect;       // 0xb54 effect made by exec_barrier_effect
    s32 field_b58;              // 0xb58
    f32 field_b5c;              // 0xb5c timer
    u32 lkdash_effect;          // 0xb60 effect made by exec_lkdash_effect
    u8 command_phase;           // 0xb64 set_command_phase
};
YS_CHECK_OFFSET(YsPlayerObj, field_c, 0xc);
YS_CHECK_OFFSET(YsPlayerObj, field_20, 0x20);
YS_CHECK_OFFSET(YsPlayerObj, field_f0, 0xf0);
YS_CHECK_OFFSET(YsPlayerObj, field_f8, 0xf8);
YS_CHECK_OFFSET(YsPlayerObj, flags_108, 0x108);
YS_CHECK_OFFSET(YsPlayerObj, field_11c, 0x11c);
YS_CHECK_OFFSET(YsPlayerObj, field_12c, 0x12c);
YS_CHECK_OFFSET(YsPlayerObj, flags_10c, 0x10c);
YS_CHECK_OFFSET(YsPlayerObj, field_540, 0x540);
YS_CHECK_OFFSET(YsPlayerObj, motion_140, 0x140);
YS_CHECK_OFFSET(YsPlayerObj, field_154, 0x154);
YS_CHECK_OFFSET(YsPlayerObj, flags_160, 0x160);
YS_CHECK_OFFSET(YsPlayerObj, field_2d4, 0x2d4);
YS_CHECK_OFFSET(YsPlayerObj, sheet, 0x48c);
YS_CHECK_OFFSET(YsPlayerObj, flags_588, 0x588);
YS_CHECK_OFFSET(YsPlayerObj, field_5d0, 0x5d0);
YS_CHECK_OFFSET(YsPlayerObj, field_5f2, 0x5f2);
YS_CHECK_OFFSET(YsPlayerObj, field_5f4, 0x5f4);
YS_CHECK_OFFSET(YsPlayerObj, flags_768, 0x768);
YS_CHECK_OFFSET(YsPlayerObj, flags_7f8, 0x7f8);
YS_CHECK_OFFSET(YsPlayerObj, field_9f4, 0x9f4);
YS_CHECK_OFFSET(YsPlayerObj, field_ad0, 0xad0);
YS_CHECK_OFFSET(YsPlayerObj, field_b28, 0xb28);
YS_CHECK_OFFSET(YsPlayerObj, field_b38, 0xb38);
YS_CHECK_OFFSET(YsPlayerObj, command, 0xb44);
YS_CHECK_OFFSET(YsPlayerObj, kind, 0xb50);
YS_CHECK_OFFSET(YsPlayerObj, field_b5c, 0xb5c);
YS_CHECK_OFFSET(YsPlayerObj, lkdash_effect, 0xb60);
YS_CHECK_OFFSET(YsPlayerObj, command_phase, 0xb64);

// YS::ABILITY record returned by YS::PARTY::get_ability (func_00177860); only the floats player.cpp reads.
struct YsAbility {
    u8 pad_0x0[0x40];
    f32 field_40;    // 0x040 speed scale (state 2 of the sheet)
    u8 pad_0x44[0x10];
    f32 field_54;    // 0x054
    u8 pad_0x58[0x14];
    f32 field_6c;    // 0x06c speed scale (state 3 of the sheet)
};
YS_CHECK_OFFSET(YsAbility, field_40, 0x40);
YS_CHECK_OFFSET(YsAbility, field_54, 0x54);
YS_CHECK_OFFSET(YsAbility, field_6c, 0x6c);

// ys_pref_player tuning record; only the field read through a byte pointer here.
struct YsPrefPlayer {
    u8 pad_0x0[0x6c];
    f32 field_6c;    // 0x06c frame time scale
};
YS_CHECK_OFFSET(YsPrefPlayer, field_6c, 0x6c);

// Row returned by to_1ce2a0_index_minus1 (one per ability level).
struct YsAbilityLevel {
    u8 pad_0x0[0x34];
    f32 field_34;    // 0x034 glide: minimum height above the ground
    u8 pad_0x38[8];
    f32 field_40;    // 0x040 passed to func_00176a60
};
YS_CHECK_OFFSET(YsAbilityLevel, field_34, 0x34);
YS_CHECK_OFFSET(YsAbilityLevel, field_40, 0x40);

// Reaction command record (second argument of YS__PLAYER__exec_reaction_command).
struct YsReactionCmd {
    u8 pad_0x0[0x25];
    u8 kind;         // 0x025 switched on
    u16 rc_id;       // 0x026 counted with YS__SAVERAM_BATTLE__inc_rccount when non-zero
};
YS_CHECK_OFFSET(YsReactionCmd, kind, 0x25);
YS_CHECK_OFFSET(YsReactionCmd, rc_id, 0x26);

// Attack entry from YS__CHOOSE_ATTACK__get_attack.
struct YsAttackEntry {
    u8 pad_0x0[8];
    u16 id;          // 0x008
};
YS_CHECK_OFFSET(YsAttackEntry, id, 0x8);
