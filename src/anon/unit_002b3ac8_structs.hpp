/*
 * The selector/list menu base of the camp menu (Tz::CmSLBase). Each window has three animation ids
 * (open, close and loop); the work block (pointer at cm_sl_seq_num_tbl) points to the sets for the
 * warning and list windows. Used by unit_002b3ac8.cpp.
 */
#ifndef UNIT_002B3AC8_STRUCTS_HPP
#define UNIT_002B3AC8_STRUCTS_HPP
#include "../common/types.h"
#include "jm_puzzle_work.hpp"
#include <stddef.h>

// Three sprite animation ids of one Tz::CmSLBase window.
struct TzSLAnimSet {
    s16 open_anim;                // 0x0 set when the window opens
    s16 close_anim;                // 0x2 passed to the fade-out call
    s16 loop_anim;                // 0x4 compared with the sprite's current id to detect the loop state
};

// Tz::CmSLBase work block (pointer at cm_sl_seq_num_tbl).
struct TzSLWork {
    u8 pad_0x0[0x14];
    TzSLAnimSet* warn_anim;     // 0x14 warning window (sprite cm_sl_warning_win)
    TzSLAnimSet* list_anim;     // 0x18 list window (sprite D_0035f658)
};

#define TZSL_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]
TZSL_CHECK(TzSLAnimSet, loop_anim, 0x4);
TZSL_CHECK(TzSLWork, warn_anim, 0x14);
TZSL_CHECK(TzSLWork, list_anim, 0x18);
#undef TZSL_CHECK

// JmPuzzleWork (jm_puzzle_work): src/anon/jm_puzzle_work.hpp

#define TZSL_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]
#undef TZSL_CHECK

#endif
