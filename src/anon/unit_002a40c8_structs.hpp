/*
 * The treasure page of Jiminy's Journal (Tz::JmTreasure). Each world row (8 bytes, 15 of them) has
 * a "has entries" flag and its number of list rows; the work block (pointer at jm_treasure_work)
 * has the header counts and the total row count. Used by unit_002a40c8.cpp.
 */
#ifndef UNIT_002A40C8_STRUCTS_HPP
#define UNIT_002A40C8_STRUCTS_HPP
#include "../common/types.h"
#include <stddef.h>

// One world row of the Jiminy treasure list (8 bytes, 15 of them at 0x1000).
struct TzJmTreasureWorld {
    u8 flags;                   // 0x0 non-zero = world has entries (no "new" mark); low 3 bits = items in the last row
    u8 rows;                    // 0x1 number of list rows this world takes
    u8 field_2;                 // 0x2
    u8 field_3;                 // 0x3
    void* items;                // 0x4
};

// Tz::JmTreasure work block (pointer at jm_treasure_work).
struct TzJmTreasureWork {
    u8 pad_0x0[0x1000];
    TzJmTreasureWorld world[15]; // 0x1000
    s32 field_1078;             // 0x1078 printed by the header line
    s32 field_107c;             // 0x107c printed by the header line
    s32 total_rows;             // 0x1080 number of list rows
    s32 top_row;                // 0x1084 first visible row
    s32 cursor;                 // 0x1088 row * 8 + column inside the visible rows
};

#define TZJM_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]
TZJM_CHECK(TzJmTreasureWorld, items, 0x4);
TZJM_CHECK(TzJmTreasureWork, world, 0x1000);
TZJM_CHECK(TzJmTreasureWork, field_1078, 0x1078);
TZJM_CHECK(TzJmTreasureWork, total_rows, 0x1080);
TZJM_CHECK(TzJmTreasureWork, top_row, 0x1084);
TZJM_CHECK(TzJmTreasureWork, cursor, 0x1088);
#undef TZJM_CHECK
typedef char check_TzJmTreasureWorld_size[(sizeof(TzJmTreasureWorld) == 8) ? 1 : -1];

#endif
