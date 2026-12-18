/*
 * System overview (header): Structs for src/anon/unit_00265580.cpp (Tz::CmStat / Tz::CmEquip status
 *   menu). Only the fields this unit touches are named; unclear fields keep field_<hex offset>.
 * Used by: src/anon/unit_00265580.cpp.
 * Types: TzCmStatWork, TzCmStatMenu, YsSaveBattle, YsFormRam, YsFormLevelEntry, TzLayoutHead.
 */
// Structs for src/anon/unit_00265580.cpp (Tz::CmStat / Tz::CmEquip status menu).
// Only the fields this unit touches are named; unclear fields keep field_<hex offset>.
#pragma once

#include "../common/types.h"
#include <stddef.h>
#include "unit_0028f1e0.hpp"        // DkSprite (408 bytes), DkSpriteMessage (436 bytes)
#include "unit_0019fb70_structs.hpp" // YsSheet

#define U265580_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// Tz::CmStat work block behind the cm_stat_work pointer.
struct TzCmStatWork {
    YsSheet* sheet[6];      // 0x000 ([0] = Sora, [1..5] = drive forms)
    u32 mask;               // 0x018 (one bit per list entry, 10 per page)
    u16 flags;              // 0x01c state bits (bit 0, bit 0x40, bits 1 << n and 1 << (i + 6) set by the menu)
    s8 field_1e;            // 0x01e
    u8 field_1f;            // 0x01f
    s8 page;                // 0x020 (mask bits page * 10 .. page * 10 + 9)
    u8 pad_0x21[0x524 - 0x21];
    char text[20][0x20];    // 0x524 (number strings, cleared together)
    u8 buf[160];            // 0x7a4 160-byte text buffer filled by func_00281140 from cm_top_party_info
};
U265580_CHECK(TzCmStatWork, mask, 0x18);
U265580_CHECK(TzCmStatWork, flags, 0x1c);
U265580_CHECK(TzCmStatWork, page, 0x20);
U265580_CHECK(TzCmStatWork, text, 0x524);
U265580_CHECK(TzCmStatWork, buf, 0x7a4);

// Menu object returned by func_00257770 (starts with an Obj2D). Also the list buffer of
// Tz::CmCustom (unit_00271e08), which uses all 24 rows of each array.
struct TzCmStatMenu {
    DkSprite obj;              // 0x0000 base sprite of the menu
    u8 pad_0x198[0xd30 - 0x198];
    DkSpriteMessage icon[24];     // 0x0d30 24 icon sprites, one per row
    DkSpriteMessage list_a[24];   // 0x3610 24 first-column text sprites, one per row
    DkSpriteMessage list_b[24];   // 0x5ef0 24 second-column text sprites, one per row
    DkSprite fade[24];         // 0x87d0
    u8 text_ae10[24][32];       // 0xae10 (32-byte strings, one per row)
    u8 text_b110[24][4];        // 0xb110 (4-byte entries, one per row)
};
U265580_CHECK(TzCmStatMenu, icon, 0xd30);
U265580_CHECK(TzCmStatMenu, list_a, 0x3610);
U265580_CHECK(TzCmStatMenu, list_b, 0x5ef0);
U265580_CHECK(TzCmStatMenu, fade, 0x87d0);
U265580_CHECK(TzCmStatMenu, text_ae10, 0xae10);
U265580_CHECK(TzCmStatMenu, text_b110, 0xb110);

// Save RAM battle block (func_001058e8() + 0x24f0). Only the fields used here.
struct YsSaveBattle {
    u8 pad_0x0[0x1036];
    u8 summon_level;          // 0x1036 (summon level)
    u8 pad_0x1037[0x11f0 - 0x1037];
    s32 exp;         // 0x11f0 Sora's total experience points
    s32 summon_exp;         // 0x11f4 (summon exp)
    u8 pad_0x11f8[0x1210 - 0x11f8];
    u8 field_1210;          // 0x1210
};
U265580_CHECK(YsSaveBattle, summon_level, 0x1036);
U265580_CHECK(YsSaveBattle, exp, 0x11f0);
U265580_CHECK(YsSaveBattle, field_1210, 0x1210);

// Drive form record (YS::SAVERAM_BATTLE::get_formram) and form level table entry.
struct YsFormRam {
    u8 field_0;             // 0x0
    u8 field_1;             // 0x1
    u8 level;               // 0x2 drive form level
    u8 field_3;             // 0x3
    s32 exp;                // 0x4 drive form experience points
};
struct YsFormLevelEntry {
    u32 field_0;            // 0x0
    s32 exp;                // 0x4 (exp needed for the next level)
};
U265580_CHECK(YsFormRam, exp, 0x4);
U265580_CHECK(YsFormLevelEntry, exp, 0x4);

// Layout object returned by func_0023f1b0. Only the field used here.
struct TzLayoutHead {
    u8 pad_0x0[0x28];
    s32 image_freeze;           // 0x28 image freeze sequence handle, started with camp_menu_lay_unit_seq
};
U265580_CHECK(TzLayoutHead, image_freeze, 0x28);
