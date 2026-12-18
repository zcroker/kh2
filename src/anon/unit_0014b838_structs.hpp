/*
 * System overview (header): Struct views used by unit_0014b838 (dk::RectScis GS packets). Only the
 *   fields this unit touches are named; the rest is padding.
 * Used by: src/anon/unit_0014b838.cpp.
 * Types: DkGsRegPkt, DkRectScisHead, DkRectPrim.
 */
#pragma once
// Struct views used by unit_0014b838 (dk::RectScis GS packets).
// Only the fields this unit touches are named; the rest is padding.

#include "../common/types.h"
#include <stddef.h>

#define U14B_CHECK(T, f, off) typedef char check_u14b_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// One GS register write: a GIF tag (two dwords) then data and register address (A+D).
struct DkGsRegPkt {
    u64 tag_lo;              // 0x00
    u64 tag_hi;              // 0x08
    u64 data;                // 0x10 register value (scis_set_rect writes the SCISSOR value here)
    u64 addr;                // 0x18 register address (64 = SCISSOR_1)
};
typedef char check_u14b_DkGsRegPkt_size[(sizeof(DkGsRegPkt) == 32) ? 1 : -1];

// dk::RectScis as its constructors see it: two scissor packets at 0x100.
struct DkRectScisHead {
    void* vt;                // 0x000
    u8 pad_0x004[0xfc];
    DkGsRegPkt scis_100;     // 0x100
    DkGsRegPkt scis_120;     // 0x120
};
U14B_CHECK(DkRectScisHead, scis_100, 0x100);
U14B_CHECK(DkRectScisHead, scis_120, 0x120);

// Data dwords of the rectangle primitive packet (13 qwords at 0x20 of the rect object).
struct DkRectPrim {
    u8 pad_0x00[0xa8];
    u64 rgbaq;               // 0xa8 RGBAQ value (object 0xc8)
    u64 pad_0xb0;
    u64 xyz_0;               // 0xb8 XYZ2 value, top left (object 0xd8)
    u64 pad_0xc0;
    u64 xyz_1;               // 0xc8 XYZ2 value, bottom right (object 0xe8)
};
U14B_CHECK(DkRectPrim, rgbaq, 0xa8);
U14B_CHECK(DkRectPrim, xyz_0, 0xb8);
U14B_CHECK(DkRectPrim, xyz_1, 0xc8);
