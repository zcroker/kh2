/*
 * The battle report and synthesis pages of Jiminy's Journal (Tz::JmBattle, Tz::JmSynthe): the
 * table of 8-byte battle record entries and the vtable of the objects freed when the synthesis
 * page exits. Used by unit_002a5a90.cpp.
 */
#ifndef UNIT_002A5A90_STRUCTS_HPP
#define UNIT_002A5A90_STRUCTS_HPP
// Struct views used by unit_002a5a90.cpp (Tz::JmBattle / Tz::JmSynthe).
#include "../common/types.h"
#include <stddef.h>

// Table returned by func_00294000: a count, then 8-byte entries from 0x10.
struct JmEntryTable {
    u8 pad_0[8];
    s32 count;        // 0x08 number of entries
    u8 pad_c[4];
    u8 entries[1][8]; // 0x10 one 8-byte entry each (passed to func_002944d0)
};
typedef char check_JmEntryTable_count[(offsetof(JmEntryTable, count) == 0x8) ? 1 : -1];
typedef char check_JmEntryTable_entries[(offsetof(JmEntryTable, entries) == 0x10) ? 1 : -1];

// Vtable of the objects destroyed by Tz::JmSynthe::Exit.
typedef void (*JmVFn)(u8*);
struct JmVtbl {
    JmVFn fn_0;   // 0x00
    JmVFn fn_4;   // 0x04 called on D_0035f5f8
    JmVFn fn_8;   // 0x08
    JmVFn fn_c;   // 0x0c called on each 436-byte element of D_0035f5f4
};
struct JmVObj {
    JmVtbl* vt;   // 0x00
};
typedef char check_JmVtbl_fn_c[(offsetof(JmVtbl, fn_c) == 0xc) ? 1 : -1];

#endif
