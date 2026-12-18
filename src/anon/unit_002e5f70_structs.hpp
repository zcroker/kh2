/*
 * System overview (header): Ti::Tim2 as seen from its constructors in unit_002e5f70 (two quad
 *   blocks, then four words and a u64).
 * Used by: src/anon/unit_002e5f70.cpp.
 * Types: TiTim2, TiIntervalVoice.
 */
#pragma once

#include "../common/types.h"
#include <stddef.h>

// Ti::Tim2 as seen from its constructors in unit_002e5f70 (two quad blocks, then four words and a u64).
struct TiTim2 {
    u8 pad_0x0[0x10];
    u8 quads0[0x120 - 0x10];   // 0x010 cleared by clear_quads_set_flags
    u8 quads1[0x220 - 0x120];  // 0x120 cleared by clear_quads_set_flags
    u32 field_220;
    u32 field_224;
    u32 field_228;
    u32 field_22c;
    u64 field_230;
};

// Ti::IntervalVoice: queued node that plays a random voice from a table when its timer runs out.
// Same layout as Node1762 in Ti__IntervalVoice__start.
struct TiIntervalVoice {
    TiIntervalVoice* next;     // 0x00
    u32 obj;                   // 0x04 object whose vtable slot 21 (+0x54) plays the voice
    u32 count;                 // 0x08 number of table entries (minus one)
    u32 table;                 // 0x0c u8 voice ids
    f32 min;                   // 0x10 random interval range
    f32 max;                   // 0x14
    u32 arg;                   // 0x18 passed to the play call
    f32 timer;                 // 0x1c
};

#define TI_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]
TI_CHECK(TiTim2, quads0, 0x10);
TI_CHECK(TiTim2, quads1, 0x120);
TI_CHECK(TiTim2, field_220, 0x220);
TI_CHECK(TiTim2, field_230, 0x230);
TI_CHECK(TiIntervalVoice, arg, 0x18);
TI_CHECK(TiIntervalVoice, timer, 0x1c);
