/*
 * System overview (header): Work areas of the pppRyj* matrix programs in unit_00200578.cpp. A
 *   program's i-th work area is at (u8*)obj + PppCmd::offs[i] + 0xa0 (PppPObj::work). The current
 *   particle object ppp_cur_pobj is a PppPObj (unit_001e8ac8_ppp.h).
 * Used by: src/anon/unit_00200578.cpp.
 * Types: PppWorkMtx200, PppWorkXf200.
 */
#pragma once
// Work areas of the pppRyj* matrix programs in unit_00200578.cpp.
// A program's i-th work area is at (u8*)obj + PppCmd::offs[i] + 0xa0 (PppPObj::work).
// The current particle object ppp_cur_pobj is a PppPObj (unit_001e8ac8_ppp.h).
#include <stddef.h>
#include "../common/types.h"
#include "unit_001e8ac8_ppp.h"

#define U200578_CHECK(T, f, o) typedef char check200578_##T##_##f[(offsetof(T, f) == (o)) ? 1 : -1]

// Work area holding a 4x4 matrix (rotation in rows 0-2, translation in row 3).
// Filled by the pppRyjMatrixWorld*Con programs (offs[3]).
struct PppWorkMtx200 {
    f32 m[4][4];           // 0x00
};
U200578_CHECK(PppWorkMtx200, m, 0x0);

// Work area of pppRyjDrawMatrixWorld*/NoRot/Wood (offs[1]): translation, then scale.
struct PppWorkXf200 {
    f32 pos[4];            // 0x00 copied into row 3 of the local matrix
    f32 scale[3];          // 0x10 scales the rows of the object matrix
};
U200578_CHECK(PppWorkXf200, scale, 0x10);
