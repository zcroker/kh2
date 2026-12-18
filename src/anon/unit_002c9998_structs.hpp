/*
 * System overview (header): Struct views used by unit_002c9998 (dk::WM_GLANDING_INFO, 0x2590
 *   bytes). Only the fields this unit touches are named; the rest is padding.
 * Used by: src/anon/unit_002c9998.cpp.
 * Types: DkWmGlandingInfo, DkObj2dHeap.
 */
#pragma once
// Struct views used by unit_002c9998 (dk::WM_GLANDING_INFO, 0x2590 bytes).
// Only the fields this unit touches are named; the rest is padding.

#include "../common/types.h"
#include <stddef.h>

#define U2C9_CHECK(T, f, off) typedef char check_u2c9_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// dk::WM_GLANDING_INFO (allocated with 9616 bytes in dk__WM_GLANDING_INFO__start).
struct DkWmGlandingInfo {
    u32 vt;                  // 0x0000 vtable
    u8 pad_0x0004[0x14];
    u32 flags_18;            // 0x0018 bit 0: set up done (update)
    u32 layout_vt_1c;        // 0x001c vtable of the Tz layout sub-object at 0x1c
    u8 pad_0x0020[0xbc - 0x20];
    u32 sprite_vt_bc;        // 0x00bc vtable of the dk sprite sub-object at 0xbc
    u8 pad_0x00c0[0x244 - 0xc0];
    s32 field_244;           // 0x0244 (sprite at 0xbc, its 0x188) set to -1 on fade out
    u8 pad_0x0248[0x270 - 0x248];
    u32 sprite_vt_270;       // 0x0270 vtable of the dk sprite sub-object at 0x270
    u8 pad_0x0274[0x408 - 0x274];
    u8 items_408[0x2580 - 0x408]; // 0x0408 arrays of 0x198-byte objects (destroyed in the dtors)
    u32 handle_2580;         // 0x2580 passed to to_236830
    u32 file_buf;          // 0x2584 passed to func_00170950 in the dtors
    u32 id_2588;             // 0x2588 start argument (compared in dk__WM_GLANDING_INFO__start)
    u32 index_258c;          // 0x258c index into the s16 table D_003757e0
};
typedef char check_u2c9_DkWmGlandingInfo_size[(sizeof(DkWmGlandingInfo) == 0x2590) ? 1 : -1];
U2C9_CHECK(DkWmGlandingInfo, flags_18, 0x18);
U2C9_CHECK(DkWmGlandingInfo, layout_vt_1c, 0x1c);
U2C9_CHECK(DkWmGlandingInfo, sprite_vt_bc, 0xbc);
U2C9_CHECK(DkWmGlandingInfo, field_244, 0x244);
U2C9_CHECK(DkWmGlandingInfo, sprite_vt_270, 0x270);
U2C9_CHECK(DkWmGlandingInfo, items_408, 0x408);
U2C9_CHECK(DkWmGlandingInfo, handle_2580, 0x2580);
U2C9_CHECK(DkWmGlandingInfo, index_258c, 0x258c);

// dk_obj2d_heap: the allocator pointer sits at 0x14.
struct DkObj2dHeap {
    u8 pad_0x00[0x14];
    u8* al;                  // 0x14 allocator (vtable slot 0 allocates, slot 1 frees)
};
U2C9_CHECK(DkObj2dHeap, al, 0x14);
