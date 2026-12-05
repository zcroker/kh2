#ifndef UNIT_002B0950_STRUCTS_HPP
#define UNIT_002B0950_STRUCTS_HPP
// Struct views used by unit_002b0950.cpp (Tz::JmPuzzle).
#include "../common/types.h"
#include <stddef.h>

// Item table entry (YS::ITEM_TABLE::Get); see also U1b87a0ItemEntry (unit_001b87a0_obj.h).
struct JmItemEntry {
    u8 pad_0[0xa];
    u16 field_a;    // 0x0a message id passed to func_00192048
    u8 pad_c[0x14 - 0xc];
    u16 field_14;   // 0x14 passed to helpmess_set
};
typedef char check_JmItemEntry_field_a[(offsetof(JmItemEntry, field_a) == 0xa) ? 1 : -1];
typedef char check_JmItemEntry_field_14[(offsetof(JmItemEntry, field_14) == 0x14) ? 1 : -1];

#endif
