/*
 * System overview (header): Layouts seen through raw offsets in unit_002ca0e0.cpp (dk::WM_GLANDING,
 *   world map gummi landing menu).
 * Used by: src/anon/unit_002ca0e0.cpp.
 * Types: WMGlanding.
 */
#pragma once
// Layouts seen through raw offsets in unit_002ca0e0.cpp (dk::WM_GLANDING, world map gummi landing menu).
#include "../common/sysroot.h"
#include "../common/types.h"
#include <stddef.h>
#include "../harata/libdk/sprite_obj.h"
#include "../tozawa/light_cur_obj.h"
#include "../tozawa/layout_obj.h"

#define U2CA0E0_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// Layout member at WM_GLANDING+0x1c: TzLayout (vtable 0x35eb98; Tz::Layout calls take its address).

// dk::WM_GLANDING, 0x28c bytes (allocated with size 652; global instance at dk_wm_glanding_instance).
struct WMGlanding {
    void* vtbl;                 // 0x000
    u8 pad_0x4[0xc - 0x4];
    u32 field_c;                // 0x00c
    u8 pad_0x10[0x18 - 0x10];
    u32 flags;                  // 0x018 bit 0 = jump flag (get_jump_flag)
    TzLayout layout;            // 0x01c Tz::Layout
    u32 select;                 // 0x0bc Tz::Select* (Tz__Select__Alloc result)
    TzLightCur light_cur;           // 0x0c0 Tz::LightCur (vtable 0x347e60 while alive)
    u32 file_buf;              // 0x27c (from func_001708f8, passed to func_00170950)
    s32 menu_no;              // 0x280 (create arg; 1-based table index, jumpGumiMenu(v - 1))
    s32 jump_on_exit;              // 0x284 (0 or 1; 1 calls jumpGumiMenu on exit)
    s32 field_288;              // 0x288 (row of the D_00375818 table)
};

U2CA0E0_CHECK(WMGlanding, field_c, 0xc);
U2CA0E0_CHECK(WMGlanding, flags, 0x18);
U2CA0E0_CHECK(WMGlanding, layout, 0x1c);
U2CA0E0_CHECK(WMGlanding, select, 0xbc);
U2CA0E0_CHECK(WMGlanding, light_cur, 0xc0);
U2CA0E0_CHECK(WMGlanding, file_buf, 0x27c);
U2CA0E0_CHECK(WMGlanding, menu_no, 0x280);
U2CA0E0_CHECK(WMGlanding, jump_on_exit, 0x284);
U2CA0E0_CHECK(WMGlanding, field_288, 0x288);
typedef char check_WMGlanding_size[(sizeof(WMGlanding) == 0x28c) ? 1 : -1];

