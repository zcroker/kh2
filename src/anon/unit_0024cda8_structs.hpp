/*
 * System overview (header): Small struct views used by unit_0024cda8 (Tz::TTPT minigame select
 *   menu).
 * Used by: src/anon/unit_0024cda8.cpp.
 * Types: TtptItemInfo.
 */
// Small struct views used by unit_0024cda8 (Tz::TTPT minigame select menu).
#pragma once
#include "../common/types.h"
#include <stddef.h>

// Record returned by ttpt_get_item_info (three halfwords).
struct TtptItemInfo {
    s16 field_0;            // 0x0
    s16 field_2;            // 0x2
    s16 anim;               // 0x4 animation id for the preview layout
};
typedef char check_TtptItemInfo_anim[(offsetof(TtptItemInfo, anim) == 0x4) ? 1 : -1];
