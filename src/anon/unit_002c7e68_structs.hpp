/*
 * The landing info window of the world map (dk::WM_LANDING_INFO, 0x1738 bytes): the window that
 * describes a world before landing. The main struct has the vtable, a load-finished flag, an
 * embedded layout object, the loaded file buffer, the world id passed to start, and three
 * 0x198-byte sprites. Used by unit_002c7e68.cpp.
 */
#pragma once
#include "../common/types.h"
#include <stddef.h>

// dk::WM_LANDING_INFO (vtable dk_wm_landing_info_vtable, 0x1738 bytes: func_001050d8(5944) in start).
// Sprites (0x198 bytes each) sit at 0xc4, 0x740 and 0x8d8; see dk__WM_LANDING_INFO__dtor_base.
struct WmLandingInfo {
    u32 vt;                  // 0x0000 vtable
    u8 pad_0x4[0x14];
    u32 flags;               // 0x0018 bit 0 set once update has finished loading
    void** sub_vt;           // 0x001c vtable of the embedded layout object at 0x1c
    u8 pad_0x20[0x9c];
    u32 file_buf;            // 0x00bc handle passed to func_00170950 by the dtor
    u32 id;                  // 0x00c0 the id passed to dk__WM_LANDING_INFO__start
    u8 pad_0xc4[0x1730 - 0xc4];
    u32 image;          // 0x1730 passed to to_236830 and dk__Sprite__create
    s32 unit;          // 0x1734 passed to dk__Sprite__create
};
typedef char check_WmLandingInfo_flags[(offsetof(WmLandingInfo, flags) == 0x18) ? 1 : -1];
typedef char check_WmLandingInfo_sub_vt[(offsetof(WmLandingInfo, sub_vt) == 0x1c) ? 1 : -1];
typedef char check_WmLandingInfo_bc[(offsetof(WmLandingInfo, file_buf) == 0xbc) ? 1 : -1];
typedef char check_WmLandingInfo_id[(offsetof(WmLandingInfo, id) == 0xc0) ? 1 : -1];
typedef char check_WmLandingInfo_1730[(offsetof(WmLandingInfo, image) == 0x1730) ? 1 : -1];
typedef char check_WmLandingInfo_1734[(offsetof(WmLandingInfo, unit) == 0x1734) ? 1 : -1];
typedef char check_WmLandingInfo_size[(sizeof(WmLandingInfo) == 0x1738) ? 1 : -1];
