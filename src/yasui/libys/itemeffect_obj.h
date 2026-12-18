/*
 * System overview: the item table entry as YS::ITEM_EFFECT reads it.
 * What it models: YsItemEffectEntry (from YS__ITEM_TABLE__Get), mainly the effect started on the
 * target when an item is used. Code in itemeffect.cpp.
 */
#pragma once
// Data layouts used by itemeffect.cpp (YS::ITEM_EFFECT).
#include "../../common/types.h"
#include "party_obj.h"

// Item table entry (YS__ITEM_TABLE__Get), as read by ITEM_EFFECT::exec.
// Other views: U1b87a0ItemEntry (unit_001b87a0_obj.h), JmItemEntry (unit_002b0950_structs.hpp).
struct YsItemEffectEntry {
    u8 pad_0x0[6];
    u16 effect;      // 0x6 ryj::PAX effect started on the target (ITEM_EFFECT::hit)
};
YS_CHECK_OFFSET(YsItemEffectEntry, effect, 0x6);
