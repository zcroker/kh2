/*
 * System overview: the status sheet (YS::SHEET), field layout only.
 * What it models: the 0x268-byte stats record of a party member or enemy (YS::OBJ+0x48c): HP and
 * max HP, MP and max MP, attack/wisdom/defence/AP (two copies), element rates, the Drive form,
 * gauge and counts, plus the party parameters (YsPartyParam: combo limits, MP drive rate, damage
 * to MP rate) and ability bits (YsPartyAbility).
 * Main struct: YsSheet. Connections: read by party.cpp, friend.cpp, player.cpp and the HUD gauges.
 */
#pragma once
// YS::SHEET (status sheet, 0x268 bytes = the pool element size; YS::OBJ+0x48c points at one):
// the one shared field layout.
// Replaces the views YsSheet (unit_0019fb70), YsPartySheet (party_obj.h), YsPlayerSheet (player_obj.h),
// YsFriendSheet / YsFriendSheetObj (friend_obj.h), YsSumSheet (summon_obj.h), DkGaugeSheet (unit_00153ea0),
// YsU1bSheet (unit_001b2780), Ys1cfSheet (unit_001cf0b0), FrSheet (unit_0010f338) and the hp/mp part of
// the YsSheet view in unit_00185d10_obj.h.
#include "../../common/types.h"
#include <stddef.h>

// Party parameter row (YS::PARTY::get_partram, sheet->partram).
struct YsPartyParam {
    u32 flags_0;                // 0x00 bit 0x100000 checked by check_blow_recov
    u8 pad_0x4[8];
    s32 flags_c;                  // 0x0c bit 0x800 gates is_mpdrive; < 0 checked by is_withstand
    u32 flags_10;               // 0x10 bit 0 read by is_withstand
    u8 pad_0x14[0x18];
    s8 combo_max_ground;      // 0x2c combo limit on the ground
    s8 combo_max_air;         // 0x2d combo limit in the air
    u8 pad_0x2e[0xa];
    f32 mpdrive_time_rate;        // 0x38 scales the mp drive time step
    u8 pad_0x3c[0x1c];
    f32 damage_mp_rate;           // 0x58 PARTY::add_hp: mp gained = damage / max_hp * this
};
typedef char check_YsPartyParam_flags_c[(offsetof(YsPartyParam, flags_c) == 0xc) ? 1 : -1];
typedef char check_YsPartyParam_combo_max_ground[(offsetof(YsPartyParam, combo_max_ground) == 0x2c) ? 1 : -1];
typedef char check_YsPartyParam_mpdrive_time_rate[(offsetof(YsPartyParam, mpdrive_time_rate) == 0x38) ? 1 : -1];
typedef char check_YsPartyParam_damage_mp_rate[(offsetof(YsPartyParam, damage_mp_rate) == 0x58) ? 1 : -1];

// Ability block inside the sheet (YS::PARTY::get_ability returns sheet + 0x1cc).
struct YsPartyAbility {
    u8 pad_0x0[0x10];
    u32 flags_10;               // 0x10 (sheet 0x1dc) bit 0x10 enables the friend auto-heal
    u32 flags_14;               // 0x14 bit 0x2000 checked before check_combo_continue
};
typedef char check_YsPartyAbility_flags_10[(offsetof(YsPartyAbility, flags_10) == 0x10) ? 1 : -1];
typedef char check_YsPartyAbility_flags_14[(offsetof(YsPartyAbility, flags_14) == 0x14) ? 1 : -1];

struct YsSheetOwner;  // owner object view, unit_0019fb70_structs.hpp
struct YsPartyParamRaw;  // the partram row as read byte by byte by YS__SHEET__load (unit_0019fb70.cpp)
// HP gauge triple at 0x0; YS__SHEET__calc_damage indexes it as an array (stride 0xc).
struct YsSheetGauge {
    s32 cur;
    s32 max;
    s32 field_8;
};

// Object at YsSheet.field_12c.
struct YsSheetSub12c {
    u8 pad_0x0[0x1c];
    f32 mpdrive_time;               // 0x1c scaled by SHEET::mpdrive
};
typedef char check_YsSheetSub12c_field_1c[(offsetof(YsSheetSub12c, mpdrive_time) == 0x1c) ? 1 : -1];
  // owner object view, unit_0019fb70_structs.hpp

struct YsSheet {
    union {
        struct {
        s32 hp;                     // 0x000 copied into the gauge on cure/reload
        s32 max_hp;                 // 0x004 divisor in add_hp
        s32 field_8;                // 0x008
        };
        YsSheetGauge gauge[1];  // 0x000 the same three words (calc_damage: gauge[idx])
    };
    u8 pad_0xc[0x12c - 0xc];
    YsSheetSub12c* field_12c;   // 0x12c read by SHEET::mpdrive
    u8 pad_0x130[0x180 - 0x130];
    s32 mp;                     // 0x180 (BTLOBJ::add_mp checks mp + n < 0)
    s32 max_mp;                 // 0x184
    u16 attack;                 // 0x188 YS__SHEET__add_attack
    u16 wisdom;                 // 0x18a YS__SHEET__add_wisdom
    u16 defence;                // 0x18c YS__SHEET__add_defence
    u16 ap;                     // 0x18e YS__SHEET__add_ap
    u16 attack2;                // 0x190 second copy, also raised by add_attack
    u16 wisdom2;                // 0x192 second copy of wisdom (set together with wisdom)
    u16 defence2;               // 0x194 second copy of defence
    u16 ap2;                    // 0x196 second copy of ap (set together with ap)
    s32 damage_max;             // 0x198 attacker side: upper clamp of the damage (YS__SHEET__calc_damage)
    s32 damage_min;             // 0x19c attacker side: lower clamp
    s32 taken_max;              // 0x1a0 target side: upper clamp of the damage taken
    s32 taken_min;              // 0x1a4 target side: lower clamp
    u8 element_rate[7];         // 0x1a8 YS__SHEET__set_element_rate (percent, scaled by the 0x264 record)
    u8 drive_form;              // 0x1af start_drive arg 1; state code switched on (0..4)
    u8 drive_gauge;             // 0x1b0 add_drive, 0..100 (passed to dk__GAUGE_PLAYER__createDriveCircle)
    u8 drive_count;             // 0x1b1 drive bars filled, compared with drive_count_max
    u8 drive_count_max;         // 0x1b2 drive is full when drive_count >= drive_count_max
    u8 drive_bars;               // 0x1b3 start_drive arg 2 + 3; gauge bar count (gauge_player_calc_drive_bar_fill: drive_time_max / n per bar)
    f32 drive_time;             // 0x1b4 drive form time left, probably in frames (loaded from the drive table)
    f32 drive_time_max;         // 0x1b8 drive form time at start, probably in frames
    f32 mpdrive_time;           // 0x1bc MP charge time, in frames (seconds * 60)
    f32 mpdrive_time_max;       // 0x1c0 is_mpdrive: > 0
    f32 prize_radius_add;        // 0x1c4 added to the prize pick-up radius
    f32 hitback_add;             // 0x1c8 added to the hitback strength (BTLOBJ::set_hitback)
    YsPartyAbility ability;     // 0x1cc equipped ability state
    u8 pad_0x1e4[0x1fc - 0x1e4];
    u8 damage_reduce;               // 0x1fc subtracted from the damage when count_div4_compare(sheet) is set
    u8 pad_0x1fd[0x240 - 0x1fd];
    f32 low_hp_rate;            // 0x240 calc_damage: max_hp * this >= hp applies the low-HP damage scale
    union {
        YsPartyParam* partram;  // 0x244 YS__SAVERAM_BATTLE__get_partram
        u8* partram_bytes;      // 0x244 the same row read byte by byte (unit_0019fb70)
        YsPartyParamRaw* partram_raw; // 0x244 the same row as YS__SHEET__load reads it
    };
    u16* extra_item;            // 0x248 optional extra item applied by YS__SHEET__load
    u8 pad_0x24c[0x250 - 0x24c];
    u32 flags;                  // 0x250 sheet state bits
    s32 part_id;                // 0x254 key for get_partram / AllocParty
    s32 ref_count;              // 0x258 AllocParty ++, Free --
    union {
        u8* owner;              // 0x25c object the sheet belongs to (set by the player / friend constructor)
        YsSheetOwner* owner_obj; // 0x25c the same, typed (unit_0019fb70_structs.hpp)
    };
    u8* saveram;                // 0x260 &saveram_battle
    u8* enemy_param;              // 0x264 (u16 at +0x58 is checked after AddExp)
};
typedef char check_YsSheet_max_hp[(offsetof(YsSheet, max_hp) == 0x4) ? 1 : -1];
typedef char check_YsSheet_field_12c[(offsetof(YsSheet, field_12c) == 0x12c) ? 1 : -1];
typedef char check_YsSheet_gauge[(offsetof(YsSheet, gauge) == 0x0) ? 1 : -1];
typedef char check_YsSheet_damage_max[(offsetof(YsSheet, damage_max) == 0x198) ? 1 : -1];
typedef char check_YsSheet_field_1fc[(offsetof(YsSheet, damage_reduce) == 0x1fc) ? 1 : -1];
typedef char check_YsSheet_low_hp_rate[(offsetof(YsSheet, low_hp_rate) == 0x240) ? 1 : -1];
typedef char check_YsSheet_extra_item[(offsetof(YsSheet, extra_item) == 0x248) ? 1 : -1];
typedef char check_YsSheet_mp[(offsetof(YsSheet, mp) == 0x180) ? 1 : -1];
typedef char check_YsSheet_attack[(offsetof(YsSheet, attack) == 0x188) ? 1 : -1];
typedef char check_YsSheet_drive_form[(offsetof(YsSheet, drive_form) == 0x1af) ? 1 : -1];
typedef char check_YsSheet_drive_time[(offsetof(YsSheet, drive_time) == 0x1b4) ? 1 : -1];
typedef char check_YsSheet_prize_radius_add[(offsetof(YsSheet, prize_radius_add) == 0x1c4) ? 1 : -1];
typedef char check_YsSheet_ability[(offsetof(YsSheet, ability) == 0x1cc) ? 1 : -1];
typedef char check_YsSheet_partram[(offsetof(YsSheet, partram) == 0x244) ? 1 : -1];
typedef char check_YsSheet_flags[(offsetof(YsSheet, flags) == 0x250) ? 1 : -1];
typedef char check_YsSheet_owner[(offsetof(YsSheet, owner) == 0x25c) ? 1 : -1];
typedef char check_YsSheet_element_rate[(offsetof(YsSheet, element_rate) == 0x1a8) ? 1 : -1];
typedef char check_YsSheet_field_264[(offsetof(YsSheet, enemy_param) == 0x264) ? 1 : -1];
typedef char check_YsSheet_size[(sizeof(YsSheet) == 0x268) ? 1 : -1];
