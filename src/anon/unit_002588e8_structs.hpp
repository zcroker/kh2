/*
 * Shared views for the pause and save/load menus: the head of the dk::Obj2D-based menu objects,
 * the layout object from func_0023f1b0 and the 32-byte memory card file entry. Used by
 * unit_002588e8.cpp, unit_00254020.cpp, unit_002c4ca8.cpp and about six more.
 */
// Small struct views used by unit_002588e8 (Tz pause / save-load menus).
#pragma once
#include "../common/types.h"
#include <stddef.h>

// Head shared by the dk::Obj2D-derived menu objects: vtable, and a word at +0xc cleared after allocation.
struct TzObj2DHead {
    void* vtbl;          // 0x00
    u8 pad_04[8];
    u32 field_c;         // 0x0c
};
typedef char check_TzObj2DHead_c[(offsetof(TzObj2DHead, field_c) == 0x0c) ? 1 : -1];

// Object returned by func_0023f1b0 (layout of a Tz::Layout); word +0x28 goes to func_00236ca8.
struct YiLayout259 {
    u8 pad_00[0x28];
    u32 image_freeze;        // 0x28
};
typedef char check_YiLayout259_28[(offsetof(YiLayout259, image_freeze) == 0x28) ? 1 : -1];

// 32-byte memory-card file entry (array returned by func_00241f10).
struct McFileEntry {
    u32 field_0;
    u32 field_4;
    u32 flags;           // 0x08: bit 0x40 checked by the save menu
    u8 pad_0c[0x14];
};
typedef char check_McFileEntry_size[(sizeof(McFileEntry) == 0x20) ? 1 : -1];
