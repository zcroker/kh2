/*
 * The TTPT world-specific pause screen (Tz::TTPT, probably a Twilight Town minigame select menu):
 * the item info record with the animation id of the preview layout. Used by unit_0024cda8.cpp.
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
