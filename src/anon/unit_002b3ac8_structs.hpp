#ifndef UNIT_002B3AC8_STRUCTS_HPP
#define UNIT_002B3AC8_STRUCTS_HPP
#include "../common/types.h"
#include <stddef.h>

// Three sprite animation ids of one Tz::CmSLBase window.
struct TzSLAnimSet {
    s16 field_0;                // 0x0 set when the window opens
    s16 field_2;                // 0x2 passed to the fade-out call
    s16 field_4;                // 0x4 compared with the sprite's current id to detect the loop state
};

// Tz::CmSLBase work block (pointer at cm_sl_seq_num_tbl).
struct TzSLWork {
    u8 pad_0x0[0x14];
    TzSLAnimSet* warn_anim;     // 0x14 warning window (sprite cm_sl_warning_win)
    TzSLAnimSet* list_anim;     // 0x18 list window (sprite D_0035f658)
};

#define TZSL_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]
TZSL_CHECK(TzSLAnimSet, field_4, 0x4);
TZSL_CHECK(TzSLWork, warn_anim, 0x14);
TZSL_CHECK(TzSLWork, list_anim, 0x18);
#undef TZSL_CHECK

// Tz::JmPuzzle work block (pointer at jm_puzzle_work); same block as G1615 in unit_002b0950.cpp.
struct JmPuzzleWork {
    u8 pad_0x0[0x1c];
    s16 y[2];                   // 0x1c cursor row, indexed by the sel bit of flags
    s16 x[2];                   // 0x20 cursor column
    s16 ny;                     // 0x24
    s16 nx;                     // 0x26
    u8 pad_0x28[0x34 - 0x28];
    u32 flags;                  // 0x34 bit 11: sel, bit 0x800 checked by GameSelCheck
};

#define TZSL_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]
TZSL_CHECK(JmPuzzleWork, y, 0x1c);
TZSL_CHECK(JmPuzzleWork, x, 0x20);
TZSL_CHECK(JmPuzzleWork, flags, 0x34);
#undef TZSL_CHECK

#endif
