/*
 * System overview (header): dk::Exp (0xb40 bytes): a dk::Sprite3D with up to 7 YI::SEQUENCE digits,
 *   as used by unit_0015b100.cpp.
 * Used by: src/anon/unit_0015b100.cpp.
 * Types: DkExpLayout.
 */
#pragma once
// dk::Exp (0xb40 bytes): a dk::Sprite3D with up to 7 YI::SEQUENCE digits, as used by unit_0015b100.cpp.
#include "../common/types.h"
#include "./unit_0014ecb8_structs.hpp"
#include <stddef.h>

struct DkExpLayout {
    DkSprite sprite;          /* 0x000 */
    u8 pad_198[0x18];
    s32 field_1b0;                  /* 0x1b0 draw is skipped unless 0 < value <= 4000000 */
    s32 digit_count;                /* 0x1b4 */
    YiSequence digits[7];     /* 0x1b8 */
    s32 digit_x[7];                 /* 0xb20 x offset of each digit */
    u8 pad_b3c[4];
};
typedef char check_DkExpLayout_field_1b0[(offsetof(DkExpLayout, field_1b0) == 0x1b0) ? 1 : -1];
typedef char check_DkExpLayout_digits[(offsetof(DkExpLayout, digits) == 0x1b8) ? 1 : -1];
typedef char check_DkExpLayout_digit_x[(offsetof(DkExpLayout, digit_x) == 0xb20) ? 1 : -1];
typedef char check_DkExpLayout_size[(sizeof(DkExpLayout) == 0xb40) ? 1 : -1];
