/*
 * System overview (header): Tz::JmPuzzle work area (jm_puzzle_work, 0x98 bytes, cleared by
 *   JmPuzzle::InitInfo). Also viewed as S638 (unit_002af748.cpp), GG (unit_002b2a18.cpp, bit-fields
 *   of flags) and G1615 (unit_002b0950.cpp).
 * Used by: src/anon/unit_002aeb28.cpp, src/anon/unit_002af748.cpp, src/anon/unit_002b1db8.cpp.
 * Types: JmPuzzleWork.
 */
#ifndef JM_PUZZLE_WORK_HPP
#define JM_PUZZLE_WORK_HPP
// Tz::JmPuzzle work area (jm_puzzle_work, 0x98 bytes, cleared by JmPuzzle::InitInfo).
// Also viewed as S638 (unit_002af748.cpp), GG (unit_002b2a18.cpp, bit-fields of flags) and G1615
// (unit_002b0950.cpp); the copies in unit_002b3ac8_structs.hpp and unit_002b1db8.cpp were merged here.
#include "../common/types.h"
#include <stddef.h>

struct JmPuzzleWork {
    u8 pad_0x0[0x1c];
    s16 x[2];                  // 0x1c cursor column, [flags bit 11] picks the entry (jmpuzzle_grid_index(x, y))
    s16 y[2];                  // 0x20 cursor row
    s16 field_24;              // 0x24
    s16 field_26;              // 0x26
    u8 pad_0x28[4];
    s32 field_2c;              // 0x2c
    s32 field_30;              // 0x30
    union {
        u32 flags;             // 0x34 bits 0x100, 0x200, 0x400, 0x800, 0x3000
        s8 flags_b;            // 0x34 low byte (set to -1 by InitInfo)
    };
    u8 pad_0x38[0x98 - 0x38];
};
typedef char check_JmPuzzleWork_x[(offsetof(JmPuzzleWork, x) == 0x1c) ? 1 : -1];
typedef char check_JmPuzzleWork_field_2c[(offsetof(JmPuzzleWork, field_2c) == 0x2c) ? 1 : -1];
typedef char check_JmPuzzleWork_flags[(offsetof(JmPuzzleWork, flags) == 0x34) ? 1 : -1];
typedef char check_JmPuzzleWork_size[(sizeof(JmPuzzleWork) == 0x98) ? 1 : -1];

#endif
