#pragma once
// Layouts seen through raw offsets in unit_002ca0e0.cpp (dk::WM_GLANDING, world map gummi landing menu).
#include "../common/types.h"
#include <stddef.h>

#define U2CA0E0_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// Layout member at WM_GLANDING+0x1c (vtable 0x35eb98; Tz::Layout calls take its address).
struct WMGlandingLayout {
    void* vtbl;                 // 0x00
    u8 pad_0x4[0xc - 0x4];
    u8 field_c[0x18 - 0xc];     // 0x0c (built by func_0031a838)
    u8 image_freeze[0x30 - 0x18];   // 0x18 YI::IMAGE_FREEZE
    u8 yi_layout[0xa0 - 0x30];  // 0x30 YI::LAYOUT
};

// Tz::LightCur member at WM_GLANDING+0xc0 (vtable 0x347e60 while alive).
struct WMGlandingLightCur {
    void* vtbl;                 // 0x00
    u8 pad_0x4[0x18 - 0x4];
    u8 field_18[0x1bc - 0x18];  // 0x18 (destroyed by func_00239870)
};

// dk::WM_GLANDING, 0x28c bytes (allocated with size 652; global instance at D_00361e28).
struct WMGlanding {
    void* vtbl;                 // 0x000
    u8 pad_0x4[0xc - 0x4];
    u32 field_c;                // 0x00c
    u8 pad_0x10[0x18 - 0x10];
    u32 flags;                  // 0x018 bit 0 = jump flag (get_jump_flag)
    WMGlandingLayout layout;    // 0x01c
    u32 select;                 // 0x0bc Tz::Select* (Tz__Select__Alloc result)
    WMGlandingLightCur light_cur;   // 0x0c0
    u32 field_27c;              // 0x27c (from func_001708f8, passed to func_00170950)
    s32 field_280;              // 0x280 (create arg; 1-based table index, jumpGumiMenu(v - 1))
    s32 field_284;              // 0x284 (0 or 1; 1 calls jumpGumiMenu on exit)
    s32 field_288;              // 0x288 (row of the D_00375818 table)
};

U2CA0E0_CHECK(WMGlandingLayout, field_c, 0xc);
U2CA0E0_CHECK(WMGlandingLayout, image_freeze, 0x18);
U2CA0E0_CHECK(WMGlandingLayout, yi_layout, 0x30);
typedef char check_WMGlandingLayout_size[(sizeof(WMGlandingLayout) == 0xa0) ? 1 : -1];
U2CA0E0_CHECK(WMGlandingLightCur, field_18, 0x18);
typedef char check_WMGlandingLightCur_size[(sizeof(WMGlandingLightCur) == 0x1bc) ? 1 : -1];
U2CA0E0_CHECK(WMGlanding, field_c, 0xc);
U2CA0E0_CHECK(WMGlanding, flags, 0x18);
U2CA0E0_CHECK(WMGlanding, layout, 0x1c);
U2CA0E0_CHECK(WMGlanding, select, 0xbc);
U2CA0E0_CHECK(WMGlanding, light_cur, 0xc0);
U2CA0E0_CHECK(WMGlanding, field_27c, 0x27c);
U2CA0E0_CHECK(WMGlanding, field_280, 0x280);
U2CA0E0_CHECK(WMGlanding, field_284, 0x284);
U2CA0E0_CHECK(WMGlanding, field_288, 0x288);
typedef char check_WMGlanding_size[(sizeof(WMGlanding) == 0x28c) ? 1 : -1];

// Menu item returned by menuitem_alloc_from_pool in createSelectDeparture (only the fields used here).
struct GLandingItem {
    u8 pad_0x0[0x18];
    u8 field_18[0x188 - 0x18];  // 0x018 (passed to func_0023aa98 / obj_ctor_copy)
    s32 field_188;              // 0x188
    u8 pad_0x18c[0x19c - 0x18c];
    s32 field_19c;              // 0x19c
    s32 field_1a0;              // 0x1a0
    u8 pad_0x1a4[0x1b0 - 0x1a4];
    s32 field_1b0;              // 0x1b0
};
U2CA0E0_CHECK(GLandingItem, field_18, 0x18);
U2CA0E0_CHECK(GLandingItem, field_188, 0x188);
U2CA0E0_CHECK(GLandingItem, field_19c, 0x19c);
U2CA0E0_CHECK(GLandingItem, field_1a0, 0x1a0);
U2CA0E0_CHECK(GLandingItem, field_1b0, 0x1b0);

// Allocator reached through dk_obj2d_heap+0x14: vtbl[0] allocates, vtbl[1] frees.
struct U2ca0e0Heap {
    void** vtbl;                // 0x00
};
// Object dk_obj2d_heap points to (only the heap pointer is used here).
struct U2ca0e0Root {
    u8 pad_0x0[0x14];
    U2ca0e0Heap* heap;          // 0x14
};
U2CA0E0_CHECK(U2ca0e0Root, heap, 0x14);
