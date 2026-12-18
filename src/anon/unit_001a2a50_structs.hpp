/*
 * The 24-byte item table entry (YS::ITEM_TABLE::Get) as read by item use: item type (command item
 * and others), flags and a command id source. Same record as U1b87a0ItemEntry and JmItemEntry.
 * Used by unit_001a2a50.cpp and unit_0025f6b8.cpp (the camp menu Items page).
 */
// Struct views used by src/anon/unit_001a2a50.cpp (YS::ITEM, YS::SHEET helpers).
#pragma once
#include "../common/types.h"
#include <stddef.h>
#include "unit_00185d10_obj.h"   // YsSheet

// 24-byte item table entry (YS::ITEM_TABLE::Get). Same record as U1b87a0ItemEntry
// (unit_001b87a0_obj.h) and JmItemEntry (unit_002b0950_structs.hpp).
struct YsItemEntry24 {
    u8 pad_0x0[2];
    u8 type;                // 0x02 (0: command item, 18: field_4 is a command id source, 19: no save slot)
    u8 flags;               // 0x03 bit 0: flag bit in D_0032f1f0
    u16 field_4;            // 0x04 passed to func_001a67b0
    u8 pad_0x6[2];
    u16 message_id;         // 0x08 passed to YS__MESSAGE__Get
    u8 pad_0xa[6];
    u16 command_id;         // 0x10 passed to YS::COMMAND_ELEM::Get
    u16 slot;           // 0x12 index into the flag bits / save_data bytes
    u8 pad_0x14[3];
    u8 field_17;            // 0x17 default count
};
typedef char check_YsItemEntry24_field_4[(offsetof(YsItemEntry24, field_4) == 0x4) ? 1 : -1];
typedef char check_YsItemEntry24_message_id[(offsetof(YsItemEntry24, message_id) == 0x8) ? 1 : -1];
typedef char check_YsItemEntry24_command_id[(offsetof(YsItemEntry24, command_id) == 0x10) ? 1 : -1];
typedef char check_YsItemEntry24_field_12[(offsetof(YsItemEntry24, slot) == 0x12) ? 1 : -1];
typedef char check_YsItemEntry24_size[(sizeof(YsItemEntry24) == 24) ? 1 : -1];
