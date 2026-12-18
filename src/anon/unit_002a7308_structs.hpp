/*
 * The synthesis page of Jiminy's Journal (Tz::JmSynthe): the table of 32-byte synthesis entries
 * (count first), where a flag makes an entry count twice. Used by unit_002a7308.cpp.
 */
// Struct views used by src/anon/unit_002a7308.cpp (Tz::JmSynthe).
#pragma once
#include "../common/types.h"
#include <stddef.h>

// One 32-byte entry of the table returned by func_00290948(D_0035f5f8, 0).
struct JmMixEntry {
    u8 pad_0x0[6];
    s16 field_6;            // 0x06 nonzero: the entry counts twice
    u8 pad_0x8[0x18];
};
// Table returned by func_00290948 (count, then 32-byte entries).
struct JmMixTable {
    u8 pad_0x0[8];
    s32 count;              // 0x08
    u8 pad_0xc[4];
    JmMixEntry entries[1];  // 0x10
};
typedef char check_JmMixEntry_size[(sizeof(JmMixEntry) == 32) ? 1 : -1];
typedef char check_JmMixTable_count[(offsetof(JmMixTable, count) == 8) ? 1 : -1];
typedef char check_JmMixTable_entries[(offsetof(JmMixTable, entries) == 16) ? 1 : -1];
