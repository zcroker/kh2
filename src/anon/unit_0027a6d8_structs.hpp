// Small struct views used by unit_0027a6d8 (Tz::CmAbility camp menu page).
#pragma once
#include "../common/types.h"
#include <stddef.h>
#include "unit_002588e8_structs.hpp"   // YiLayout259 (func_0023f1b0)
#include "unit_00265580_structs.hpp"   // TzCmStatMenu (func_00257770)

#define U27A6D8_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// Item table record returned by cmability_get_item_entry.
struct CmItemEntry27 {
    u8 pad_0x0[8];
    u16 field_8;            // 0x08 message id (func_00192048)
    u16 field_a;            // 0x0a
};
U27A6D8_CHECK(CmItemEntry27, field_8, 0x8);
U27A6D8_CHECK(CmItemEntry27, field_a, 0xa);

// Party member info returned by func_00281180(cm_top_party_info, i).
struct CmPartyInfo27 {
    u8 pad_0x0[0x18e];
    u16 field_18e;          // 0x18e capacity read by Tz::CmEquip::isApFull
    u8 pad_0x190[0x244 - 0x190];
    s32 field_244;          // 0x244 friend data (read as a pointer and as a byte offset)
};
U27A6D8_CHECK(CmPartyInfo27, field_18e, 0x18e);
U27A6D8_CHECK(CmPartyInfo27, field_244, 0x244);
