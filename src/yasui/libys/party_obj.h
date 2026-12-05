#pragma once

#include "../../common/types.h"

// Memory layout of a YS::PARTY object (player and friends), as seen from party.cpp.
// Only the fields party.cpp touches are named; the rest is padding.

#define YS_OFFSETOF(T, f) ((u32)&((T*)0)->f)
#define YS_PARTY(p) ((YsPartyObj*)(p))
#define YS_CHECK_OFFSET(T, f, off) typedef char check_##T##_##f[(YS_OFFSETOF(T, f) == (off)) ? 1 : -1]

// Voice handle embedded in the party object at 0xb08 (party.voice points at it once a bank exists).
struct YsPartyVoice {
    u32 vt;          // 0x00 (ys_voice_iop_vtable)
    s32 active;      // 0x04 set to 1 when the bank is bound
    s32 field_8;     // 0x08
    s32 field_c;     // 0x0c
    s32 field_10;    // 0x10
    s32 field_14;    // 0x14
    u8 pad_0x18[4];  // 0x18
    s32 bank;        // 0x1c result of YS__VOICE__GetBank
};
YS_CHECK_OFFSET(YsPartyVoice, bank, 0x1c);

// Object at party+0x00c (has a vtable; slot 8 is called by exec_reaction_command).
struct YsPlayerC {
    u8* vt;          // 0x00
    u32 field_4;     // 0x04 compared with 0x2, 0x16, 0x18, 0x1a, 0x35
    u32 flags_8;     // 0x08 bit 0x40, 0x800 checked by check_blow_recov; bit 2 = busy
};
YS_CHECK_OFFSET(YsPlayerC, flags_8, 0x8);

// Party parameter row (YS::PARTY::get_partram, sheet->partram).
struct YsPartyParam {
    u32 flags_0;                // 0x00 bit 0x100000 checked by check_blow_recov
    u8 pad_0x4[8];
    s32 field_c;                // 0x0c bit 0x800 gates is_mpdrive; < 0 checked by is_withstand
    u32 flags_10;               // 0x10 bit 0 read by is_withstand
    u8 pad_0x14[0x18];
    s8 field_2c;                // 0x2c combo limit on the ground
    s8 field_2d;                // 0x2d combo limit in the air
    u8 pad_0x2e[0xa];
    f32 field_38;               // 0x38 scales the mp drive time step
    u8 pad_0x3c[0x1c];
    f32 field_58;               // 0x58 scales the damage in add_hp
};
YS_CHECK_OFFSET(YsPartyParam, field_c, 0xc);
YS_CHECK_OFFSET(YsPartyParam, field_2c, 0x2c);
YS_CHECK_OFFSET(YsPartyParam, field_38, 0x38);
YS_CHECK_OFFSET(YsPartyParam, field_58, 0x58);

// Ability block inside the sheet (YS::PARTY::get_ability returns sheet + 0x1cc).
struct YsPartyAbility {
    u8 pad_0x0[0x14];
    u32 flags_14;               // 0x14 bit 0x2000 checked before check_combo_continue
};
YS_CHECK_OFFSET(YsPartyAbility, flags_14, 0x14);

// YS::SHEET as seen by party.cpp (party.sheet).
struct YsPartySheet {
    s32 field_0;                // 0x000
    s32 field_4;                // 0x004 divisor in add_hp
    s32 field_8;                // 0x008
    u8 pad_0xc[0x180 - 0xc];
    s32 mp;                     // 0x180
    s32 max_mp;                 // 0x184
    u8 pad_0x188[0x1c4 - 0x188];
    f32 field_1c4;              // 0x1c4 added to the prize pick-up radius
    u8 pad_0x1c8[4];
    YsPartyAbility ability;     // 0x1cc
    u8 pad_0x1e4[0x244 - 0x1e4];
    YsPartyParam* partram;      // 0x244
};
YS_CHECK_OFFSET(YsPartySheet, mp, 0x180);
YS_CHECK_OFFSET(YsPartySheet, max_mp, 0x184);
YS_CHECK_OFFSET(YsPartySheet, field_1c4, 0x1c4);
YS_CHECK_OFFSET(YsPartySheet, ability, 0x1cc);
YS_CHECK_OFFSET(YsPartySheet, partram, 0x244);

struct YsPartyObj {
    u32 vt;                     // 0x000 vtable (D_0034e8b8)
    u8 pad_0x4[4];
    u8* field_8;                // 0x008
    u8* field_c;                // 0x00c
    f32 field_10[4];            // 0x010 vector (w: speed, set by YS::ACTION_LKDASH)
    f32 field_20[4];            // 0x020
    u8 pad_0x30[0x10];
    union {
        f32 field_40[4];        // 0x040 (passed by address to kn__ModelObj__calcWithMatrix)
        f32 mtx_40[16];         // 0x040 4x4 matrix (YS__OBJ__make_draw_matrix; row 3 copied too)
    };
    u8 pad_0x80[0x70];
    f32 field_f0;               // 0x0f0 timer (YS::ACTION_LKDASH counts it down)
    u8 pad_0xf4[4];
    f32 field_f8;               // 0x0f8
    u8 pad_0xfc[4];
    s32 field_100;              // 0x100
    s32 field_104;              // 0x104
    u32 flags_108;              // 0x108
    u32 flags_10c;              // 0x10c
    u8 pad_0x110[8];
    f32 field_118;              // 0x118
    f32 field_11c;              // 0x11c
    u8 pad_0x120[0xc];
    u8* field_12c;              // 0x12c parameter record (f32 at 0x24 and 0x28)
    u8* field_130;              // 0x130
    u8 pad_0x134[0xc];
    u8 motion_140[0x14];        // 0x140 start of the motion sub-object (YS__MOTION / func_00180800 calls)
    s32 field_154;              // 0x154
    s32 field_158;              // 0x158
    u8 pad_0x15c[4];
    u32 flags_160;              // 0x160
    u8 pad_0x164[4];
    u32 flags_168;              // 0x168
    u8 pad_0x16c[0xd0];
    u8* field_23c;              // 0x23c another object (checked with YS__OBJ__is_exist)
    u32 field_240;              // 0x240
    u8 pad_0x244[0x16c];
    s32 field_3b0;              // 0x3b0
    u8 pad_0x3b4[0xd0];
    u32 field_484;              // 0x484
    u8 pad_0x488[4];
    u8* sheet;                  // 0x48c YS::SHEET (save, is_mpdrive)
    u32 field_490;              // 0x490
    u8 pad_0x494[0xc];
    u8 field_4a0[0x78];         // 0x4a0 passed to YS__LOOKAT__make_to_face
    u8 field_518[0x70];         // 0x518 passed to YS__STOP__end_all
    u32 flags_588;              // 0x588
    u8 pad_0x58c[4];
    u8 field_590[0x70];         // 0x590 passed to func_00319e90 (size unknown)
    u32 flags_600;              // 0x600
    u8 pad_0x604[0x60];
    u32 field_664[2];           // 0x664 two collision words (YS__COLLISION__set)
    u8 pad_0x66c[4];
    u32 field_670;              // 0x670
    u8 pad_0x674[4];
    u32 flags_678;              // 0x678
    u8 pad_0x67c[0x6b0 - 0x67c];
    f32 mtx_6b0[16];            // 0x6b0 draw matrix (YS__OBJ__make_draw_matrix)
    u8 pad_0x6f0[0x40];
    f32 field_730[4];           // 0x730 copy of row 3 of mtx_40
    u8 pad_0x740[0x28];
    u32 flags_768;              // 0x768 bit 0x1000 set while a camera is attached
    u8 pad_0x76c[0x24];
    u32 camera_790;             // 0x790 kn::FMatrix* (YS::OBJ::attach_camera)
    u8 pad_0x794[0x24];
    u32 effect_7b8[16];         // 0x7b8 effect handles (ryj__EFFECT__set_color)
    u32 flags_7f8;              // 0x7f8
    u8 pad_0x7fc[0x82c - 0x7fc];
    f32 fade_82c[2];            // 0x82c YS::FADE (word 0 is the value)
    u8 fade_834[4];             // 0x834 YS::FADE sub-object (YS__FADE__start; size unknown)
    u8 pad_0x838[0x860 - 0x838];
    f32 field_860[4];           // 0x860 vector (jump direction source in YS::ACTION_LKDASH)
    u8 pad_0x870[0x8c0 - 0x870];
    f32 fade_8c0[2];            // 0x8c0 YS::FADE fog (word 0 is the value)
    f32 fade_8c8[2];            // 0x8c8 YS::FADE (word 0 passed to YS__OBJ__exec_fade)
    u8 pad_0x8d0[0x9b8 - 0x8d0];
    u8* voice;                  // 0x9b8 points at voice_b08 or another voice handle
    u8 pad_0x9bc[0x38];
    union {
        u32 field_9f4;          // 0x9f4 first word of a 20-byte record
        u32 rec_9f4[5];         // 0x9f4 the 20-byte record (script attack values; passed to func_00190128)
    };
    u8 pad_0xa08[0xae4 - 0xa08];
    s32 field_ae4;              // 0xae4
    f32 field_ae8;              // 0xae8
    u32 field_aec;              // 0xaec
    u32 field_af0;              // 0xaf0
    u8 field_af4;               // 0xaf4
    u8 pad_0xaf5[3];
    u8* field_af8[2];           // 0xaf8 two optional child objects with vtables
    f32 field_b00;              // 0xb00
    u8 field_b04;               // 0xb04
    u8 field_b05;               // 0xb05
    u8 pad_0xb06[2];
    YsPartyVoice voice_b08;     // 0xb08
    s32 field_b28;              // 0xb28
    u16 item_b2c;               // 0xb2c item id given to YS::ITEM_EFFECT::Cast
    u16 field_b2e;              // 0xb2e
    u32 field_b30;              // 0xb30 third ITEM_EFFECT constructor argument
    u8 pad_0xb34[0xc];
    u32 field_b40;              // 0xb40
};
YS_CHECK_OFFSET(YsPartyObj, field_8, 0x8);
YS_CHECK_OFFSET(YsPartyObj, mtx_40, 0x40);
YS_CHECK_OFFSET(YsPartyObj, field_664, 0x664);
YS_CHECK_OFFSET(YsPartyObj, flags_678, 0x678);
YS_CHECK_OFFSET(YsPartyObj, mtx_6b0, 0x6b0);
YS_CHECK_OFFSET(YsPartyObj, field_730, 0x730);
YS_CHECK_OFFSET(YsPartyObj, flags_768, 0x768);
YS_CHECK_OFFSET(YsPartyObj, camera_790, 0x790);
YS_CHECK_OFFSET(YsPartyObj, effect_7b8, 0x7b8);
YS_CHECK_OFFSET(YsPartyObj, fade_82c, 0x82c);
YS_CHECK_OFFSET(YsPartyObj, fade_8c0, 0x8c0);
YS_CHECK_OFFSET(YsPartyObj, fade_8c8, 0x8c8);
YS_CHECK_OFFSET(YsPartyObj, field_20, 0x20);
YS_CHECK_OFFSET(YsPartyObj, field_f8, 0xf8);
YS_CHECK_OFFSET(YsPartyObj, field_104, 0x104);
YS_CHECK_OFFSET(YsPartyObj, field_130, 0x130);
YS_CHECK_OFFSET(YsPartyObj, motion_140, 0x140);
YS_CHECK_OFFSET(YsPartyObj, field_154, 0x154);
YS_CHECK_OFFSET(YsPartyObj, field_158, 0x158);
YS_CHECK_OFFSET(YsPartyObj, field_240, 0x240);
YS_CHECK_OFFSET(YsPartyObj, field_4a0, 0x4a0);
YS_CHECK_OFFSET(YsPartyObj, field_10, 0x10);
YS_CHECK_OFFSET(YsPartyObj, field_f0, 0xf0);
YS_CHECK_OFFSET(YsPartyObj, field_100, 0x100);
YS_CHECK_OFFSET(YsPartyObj, field_118, 0x118);
YS_CHECK_OFFSET(YsPartyObj, field_11c, 0x11c);
YS_CHECK_OFFSET(YsPartyObj, field_12c, 0x12c);
YS_CHECK_OFFSET(YsPartyObj, field_860, 0x860);
YS_CHECK_OFFSET(YsPartyObj, field_518, 0x518);
YS_CHECK_OFFSET(YsPartyObj, field_670, 0x670);
YS_CHECK_OFFSET(YsPartyObj, field_40, 0x40);
YS_CHECK_OFFSET(YsPartyObj, fade_834, 0x834);
YS_CHECK_OFFSET(YsPartyObj, flags_160, 0x160);
YS_CHECK_OFFSET(YsPartyObj, flags_168, 0x168);
YS_CHECK_OFFSET(YsPartyObj, field_23c, 0x23c);
YS_CHECK_OFFSET(YsPartyObj, field_3b0, 0x3b0);
YS_CHECK_OFFSET(YsPartyObj, field_484, 0x484);
YS_CHECK_OFFSET(YsPartyObj, sheet, 0x48c);
YS_CHECK_OFFSET(YsPartyObj, field_590, 0x590);
YS_CHECK_OFFSET(YsPartyObj, flags_588, 0x588);
YS_CHECK_OFFSET(YsPartyObj, flags_600, 0x600);
YS_CHECK_OFFSET(YsPartyObj, flags_7f8, 0x7f8);
YS_CHECK_OFFSET(YsPartyObj, voice, 0x9b8);
YS_CHECK_OFFSET(YsPartyObj, field_9f4, 0x9f4);
YS_CHECK_OFFSET(YsPartyObj, field_ae4, 0xae4);
YS_CHECK_OFFSET(YsPartyObj, field_af8, 0xaf8);
YS_CHECK_OFFSET(YsPartyObj, field_b00, 0xb00);
YS_CHECK_OFFSET(YsPartyObj, voice_b08, 0xb08);
YS_CHECK_OFFSET(YsPartyObj, item_b2c, 0xb2c);
YS_CHECK_OFFSET(YsPartyObj, field_b30, 0xb30);
YS_CHECK_OFFSET(YsPartyObj, field_b28, 0xb28);
YS_CHECK_OFFSET(YsPartyObj, field_b40, 0xb40);
