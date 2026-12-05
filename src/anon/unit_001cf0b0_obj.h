#pragma once
// Object layouts seen through raw offsets in unit_001cf0b0.cpp (YS::NMPLAYER, YS::MICKEY, YS::SORA
// and the player base they share). Only the fields this unit touches are named; the rest is padding.
#include <stddef.h>
#include "../common/types.h"

#define U1CF_CHECK(T, f, off) typedef char check_u1cf_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// YS::SHEET (status sheet at player +0x48c).
struct Ys1cfSheet {
    u32 field_0;             // 0x000 (1 checked in func_001d05b8)
    u32 field_4;             // 0x004 passed to YS__PLAYER___OVR_add_hp
    u8 pad_0x8[0x1af - 0x8];
    u8 field_1af;            // 0x1af
    u8 field_1b0;            // 0x1b0
    u8 field_1b1;            // 0x1b1
    u8 field_1b2;            // 0x1b2
};
U1CF_CHECK(Ys1cfSheet, field_4, 0x4);
U1CF_CHECK(Ys1cfSheet, field_1af, 0x1af);
U1CF_CHECK(Ys1cfSheet, field_1b2, 0x1b2);

// Object at player +0xb44 (player command object).
struct Ys1cfCommand {
    u8 pad_0x0[0x67c];
    u8 menu_67c[0xa30 - 0x67c]; // 0x67c YS::COMMAND_MENU
    f32 field_a30[4] __attribute__((aligned(16))); // 0xa30 vector; [0] compared against 0
};
U1CF_CHECK(Ys1cfCommand, menu_67c, 0x67c);
U1CF_CHECK(Ys1cfCommand, field_a30, 0xa30);

// YS::MOTION sub-object at player +0x140.
struct Ys1cfMotion {
    u8 pad_0x0[0x14];
    s32 field_14;            // 0x014 (44 checked in lightcycle_player_is_running)
    u8 pad_0x18[0x194 - 0x18];
    void* callback_194;      // 0x194 called when the motion ends
};
U1CF_CHECK(Ys1cfMotion, field_14, 0x14);
U1CF_CHECK(Ys1cfMotion, callback_194, 0x194);

// Player object base (YS::PLAYER), 0xb68 bytes.
struct Ys1cfPlayer {
    u32 vt;                  // 0x000
    u8 pad_0x4[0xc];
    f32 pos[4] __attribute__((aligned(16))); // 0x010
    u8 pad_0x20[0x108 - 0x20];
    u32 flags_108;           // 0x108
    u32 flags_10c;           // 0x10c
    u8 pad_0x110[0x140 - 0x110];
    Ys1cfMotion motion;      // 0x140
    u8 pad_0x2d8[0x48c - 0x2d8];
    Ys1cfSheet* sheet;       // 0x48c
    u8 pad_0x490[0x588 - 0x490];
    u32 flags_588;           // 0x588
    u8 pad_0x58c[0xa08 - 0x58c];
    u8 attack_a08[0x48];     // 0xa08 YS::OBJ_ATTACK
    u8 field_a50[0x6c];      // 0xa50 sub-object (YS__ATTACK_CHECK__dtor in the destructor)
    u32 flags_abc;           // 0xabc
    u8 pad_0xac0[0xaf4 - 0xac0];
    u8 field_af4;            // 0xaf4
    u8 pad_0xaf5[0xb08 - 0xaf5];
    u8 voice_b08[0x30];      // 0xb08 YS::VOICE_IOP
    u32 field_b38;           // 0xb38
    u32 field_b3c;           // 0xb3c
    void* lockon;            // 0xb40 YS::LOCKON
    Ys1cfCommand* command;   // 0xb44
    u8 pad_0xb48[0xb50 - 0xb48];
    s32 field_b50;           // 0xb50
    u8 pad_0xb54[0xb68 - 0xb54];
};
U1CF_CHECK(Ys1cfPlayer, pos, 0x10);
U1CF_CHECK(Ys1cfPlayer, flags_108, 0x108);
U1CF_CHECK(Ys1cfPlayer, flags_10c, 0x10c);
U1CF_CHECK(Ys1cfPlayer, motion, 0x140);
U1CF_CHECK(Ys1cfPlayer, sheet, 0x48c);
U1CF_CHECK(Ys1cfPlayer, flags_588, 0x588);
U1CF_CHECK(Ys1cfPlayer, attack_a08, 0xa08);
U1CF_CHECK(Ys1cfPlayer, field_a50, 0xa50);
U1CF_CHECK(Ys1cfPlayer, flags_abc, 0xabc);
U1CF_CHECK(Ys1cfPlayer, voice_b08, 0xb08);
U1CF_CHECK(Ys1cfPlayer, field_af4, 0xaf4);
U1CF_CHECK(Ys1cfPlayer, field_b38, 0xb38);
U1CF_CHECK(Ys1cfPlayer, lockon, 0xb40);
U1CF_CHECK(Ys1cfPlayer, command, 0xb44);
U1CF_CHECK(Ys1cfPlayer, field_b50, 0xb50);
typedef char check_u1cf_player_size[(sizeof(Ys1cfPlayer) == 0xb70) ? 1 : -1]; // 0xb68 padded to 16

// YS::NMPLAYER tail.
struct Ys1cfNmPlayer {
    u8 base[0xb68];
    u8 pad_0xb68[0xb90 - 0xb68];
    f32 param[4];            // 0xb90 set_param values (degrees -> radians)
    u32 lamp_pax[2];         // 0xba0 pax for lamp 0 and lamp 1
};
U1CF_CHECK(Ys1cfNmPlayer, param, 0xb90);
U1CF_CHECK(Ys1cfNmPlayer, lamp_pax, 0xba0);

// YS::MICKEY tail.
union Ys1cfWord { u32 u; f32 f; };
struct Ys1cfMickey {
    u8 base[0xb68];
    Ys1cfWord timer;         // 0xb68 (f32 timer, cleared as a word)
    Ys1cfWord field_b6c;     // 0xb6c
    u8 field_b70;            // 0xb70
    u8 pad_0xb71[3];
    u8 interval_b74[0x24];   // 0xb74 YS::INTERVAL_INFO
};
U1CF_CHECK(Ys1cfMickey, timer, 0xb68);
U1CF_CHECK(Ys1cfMickey, field_b6c, 0xb6c);
U1CF_CHECK(Ys1cfMickey, field_b70, 0xb70);
U1CF_CHECK(Ys1cfMickey, interval_b74, 0xb74);

// YS::SORA tail.
struct Ys1cfSora {
    u8 base[0xb68];
    s32 field_b68;           // 0xb68
    s32 field_b6c;           // 0xb6c
    s32 skateboard_mode;     // 0xb70 (YS::SORALayout)
};
U1CF_CHECK(Ys1cfSora, field_b68, 0xb68);
U1CF_CHECK(Ys1cfSora, skateboard_mode, 0xb70);

// Command message passed to the _OVR_exec_command_player handlers.
struct Ys1cfMsg {
    u16 field_0;             // 0x00
    u16 id;                  // 0x02 command id (switch key)
    u8 pad_0x4[0x1c - 0x4];
    u8 field_1c;             // 0x1c
};
U1CF_CHECK(Ys1cfMsg, id, 0x2);
U1CF_CHECK(Ys1cfMsg, field_1c, 0x1c);

// Object returned by YS__SELECTOR__SetPauseMode.
struct Ys1cfPause {
    u8 pad_0x0[0x18];
    u32 field_18;            // 0x18 set from func_00192048(0xc44f)
};
U1CF_CHECK(Ys1cfPause, field_18, 0x18);

#define U1CF_PL(p) ((Ys1cfPlayer*)(p))
#define U1CF_NM(p) ((Ys1cfNmPlayer*)(p))
#define U1CF_MK(p) ((Ys1cfMickey*)(p))
#define U1CF_SO(p) ((Ys1cfSora*)(p))
