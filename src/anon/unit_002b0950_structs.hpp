/*
 * Item table entry as read by the Journal puzzle page (Tz::JmPuzzle): the message id of the item
 * name and the help message id. See also U1b87a0ItemEntry in unit_001b87a0_obj.h. Used by
 * unit_002b0950.cpp.
 */
#ifndef UNIT_002B0950_STRUCTS_HPP
#define UNIT_002B0950_STRUCTS_HPP
// Struct views used by unit_002b0950.cpp (Tz::JmPuzzle).
#include "../common/types.h"
#include <stddef.h>

// Item table entry (YS::ITEM_TABLE::Get); see also U1b87a0ItemEntry (unit_001b87a0_obj.h).
struct JmItemEntry {
    u8 pad_0[0xa];
    u16 msg_id;    // 0x0a message id passed to YS__MESSAGE__Get
    u8 pad_c[0x14 - 0xc];
    u16 help_msg_id;   // 0x14 passed to helpmess_set
};
typedef char check_JmItemEntry_msg_id[(offsetof(JmItemEntry, msg_id) == 0xa) ? 1 : -1];
typedef char check_JmItemEntry_field_14[(offsetof(JmItemEntry, help_msg_id) == 0x14) ? 1 : -1];

#endif
