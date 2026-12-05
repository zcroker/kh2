#pragma once

#include "../../common/types.h"
#include "obj_obj.h"
#include "party_obj.h"
#include "sheet_obj.h"

// Memory layout of a YS::PLAYER object (Sora), as seen from player.cpp. The first 0xb38 bytes are
// the YS::PARTY part (see party_obj.h, same names where both files touch a field); the player's own
// fields start at 0xb38. Only the fields player.cpp touches are named; the rest is padding.

#define YS_PLAYER(p) ((YsPlayerObj*)(p))

// YsPlayerC (object at player+0x00c) is defined in party_obj.h.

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

struct YsPlayerObj : YsObj {
    u8 pad_0x9b4[0x40];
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
    u8 pad_0xb65[0x3];
};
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
