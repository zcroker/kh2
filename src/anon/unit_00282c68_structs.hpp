/*
 * The menu item info window and the camp menu tutorial page. The Tz::ItemInfo work holds the party
 * info and a flag that picks stock or equip messages; the Tz::CmTutorial work block holds its
 * sprites. Used by unit_00282c68.cpp and unit_00282620.cpp.
 */
// Struct views used by src/anon/unit_00282c68.cpp (Tz::ItemInfo, Tz::CmTutorial).
#pragma once
#include "../common/types.h"
#include <stddef.h>
#include "../harata/libdk/sprite.hpp"

// Tz::ItemInfo work (first argument of Tz::ItemInfo::MakeEmptyMsg).
struct TzItemInfo283 {
    u8 pad_0x0[0x1004];
    u32 party_info;             // 0x1004 passed to func_002811b0
    s32 use_equip_msg;             // 0x1008 flag tested by MakeMsgTbl (0: stock messages, else equip)
    u32 party_index;             // 0x100c passed to func_002811b0
};
typedef char check_TzItemInfo283_field_1008[(offsetof(TzItemInfo283, use_equip_msg) == 0x1008) ? 1 : -1];
typedef char check_TzItemInfo283_field_1004[(offsetof(TzItemInfo283, party_info) == 0x1004) ? 1 : -1];
typedef char check_TzItemInfo283_field_100c[(offsetof(TzItemInfo283, party_index) == 0x100c) ? 1 : -1];

// Tz::CmTutorial work block (pointer at cm_tutorial_work): four dk sprites after a 0x1a0 head.
struct CmTutorialWork {
    u8 pad_0x0[0x1a0];
    DkSpriteMessage page;   // 0x1a0 page text (layout 15/16)
    DkSpriteMessage list;   // 0x354 list (layout 18/19)
    DkSprite spr_508;       // 0x508
    DkSprite spr_6a0;       // 0x6a0
};
typedef char check_CmTutorialWork_page[(offsetof(CmTutorialWork, page) == 416) ? 1 : -1];
typedef char check_CmTutorialWork_list[(offsetof(CmTutorialWork, list) == 852) ? 1 : -1];
typedef char check_CmTutorialWork_spr_508[(offsetof(CmTutorialWork, spr_508) == 1288) ? 1 : -1];
typedef char check_CmTutorialWork_spr_6a0[(offsetof(CmTutorialWork, spr_6a0) == 1696) ? 1 : -1];
