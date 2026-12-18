/*
 * System overview: the party member object (YS::PARTY), field layout only.
 * What it models: the shared part of Sora and the allies, as party.cpp uses it: voice handle,
 * star (invincible) time, combo count, an embedded YS::VOICE, and the item used by ITEM_EFFECT.
 * Main structs: YsPartyObj (a YsObj), YsPlayerC (the controller object at +0x00c), YsPartyRec130,
 * YsPartyPref.
 * Connections: player_obj.h and friend_obj.h extend it; stats live in the YS::SHEET (sheet_obj.h).
 */
#pragma once

#include "../../common/types.h"
#include "obj_obj.h"
#include "sheet_obj.h"
#include "voice_obj.h"

// Memory layout of a YS::PARTY object (player and friends), as seen from party.cpp.
// Only the fields party.cpp touches are named; the rest is padding.

#define YS_OFFSETOF(T, f) ((u32)&((T*)0)->f)
#define YS_PARTY(p) ((YsPartyObj*)(p))
#define YS_CHECK_OFFSET(T, f, off) typedef char check_##T##_##f[(YS_OFFSETOF(T, f) == (off)) ? 1 : -1]

// Object at party+0x00c (has a vtable; slot 8 is called by exec_reaction_command).
struct YsPlayerC {
    u8* vt;          // 0x00 vtable pointer
    u32 field_4;     // 0x04 compared with 0x2, 0x16, 0x18, 0x1a, 0x35
    u32 flags_8;     // 0x08 bit 0x40, 0x800 checked by check_blow_recov; bit 2 = busy
};
YS_CHECK_OFFSET(YsPlayerC, flags_8, 0x8);

YS_CHECK_OFFSET(YsPartyParam, flags_c, 0xc);
YS_CHECK_OFFSET(YsPartyParam, combo_max_ground, 0x2c);
YS_CHECK_OFFSET(YsPartyParam, mpdrive_time_rate, 0x38);
YS_CHECK_OFFSET(YsPartyParam, damage_mp_rate, 0x58);

YS_CHECK_OFFSET(YsPartyAbility, flags_14, 0x14);

// Record at party+0x130 (check_blow_recov compares field_f8 with its float at 0x58).
struct YsPartyRec130 {
    u8 pad_0x0[0x58];
    f32 field_58;               // 0x58
};
YS_CHECK_OFFSET(YsPartyRec130, field_58, 0x58);

// Parameter block behind ys_pref_player (fields party.cpp reads).
struct YsPartyPref {
    u8 pad_0x0[0xa8];
    f32 move_dist_scale;               // 0xa8 scales the distance in the move-to-target step
};
YS_CHECK_OFFSET(YsPartyPref, move_dist_scale, 0xa8);

struct YsPartyObj : YsObj {
    u8 pad_0x9b4[0x4];
    u8* voice;                  // 0x9b8 points at voice_b08 or another voice handle
    u8 pad_0x9bc[0x38];
    union {
        u32 field_9f4;          // 0x9f4 first word of a 20-byte record
        u32 rec_9f4[5];         // 0x9f4 the 20-byte record (script attack values; passed to func_00190128)
    };
    u8 pad_0xa08[0xdc];
    s32 prize_recov_effect;              // 0xae4 effect handle of the prize recovery effect, 0 = none
    f32 prize_recov_time;              // 0xae8 remaining prize recovery effect time in frames, counts down
    u32 hook_vm;              // 0xaec probably the script VM hook bound to this member, 0 = none
    u32 field_af0;              // 0xaf0
    u8 pending_mp_cost;               // 0xaf4 MP cost of the queued command (byte 5 of the command entry)
    u8 pad_0xaf5[0x3];
    u8* field_af8[2];           // 0xaf8 two optional child objects with vtables
    f32 star_time;              // 0xb00 remaining invincibility (star) time in frames, counts down
    u8 combo_count;               // 0xb04 hits in the current combo, reset to 0 when the combo ends
    u8 field_b05;               // 0xb05
    u8 pad_0xb06[0x2];
    YsVoice voice_b08;     // 0xb08 own voice player (voice points here by default)
    s32 field_b28;              // 0xb28
    u16 item_b2c;               // 0xb2c item id given to YS::ITEM_EFFECT::Cast
    u16 field_b2e;              // 0xb2e
    u32 field_b30;              // 0xb30 third ITEM_EFFECT constructor argument
    u8 pad_0xb34[0xc];
    u32 lockon;              // 0xb40 YS::LOCKON object, 0 = none (its target is at +4)
};
YS_CHECK_OFFSET(YsPartyObj, voice, 0x9b8);
YS_CHECK_OFFSET(YsPartyObj, field_9f4, 0x9f4);
YS_CHECK_OFFSET(YsPartyObj, prize_recov_effect, 0xae4);
YS_CHECK_OFFSET(YsPartyObj, field_af8, 0xaf8);
YS_CHECK_OFFSET(YsPartyObj, star_time, 0xb00);
YS_CHECK_OFFSET(YsPartyObj, voice_b08, 0xb08);
YS_CHECK_OFFSET(YsPartyObj, item_b2c, 0xb2c);
YS_CHECK_OFFSET(YsPartyObj, field_b30, 0xb30);
YS_CHECK_OFFSET(YsPartyObj, field_b28, 0xb28);
YS_CHECK_OFFSET(YsPartyObj, lockon, 0xb40);
