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
    u32 field_bc;            // 0x00bc handle passed to func_00170950 by the dtor
    u32 id;                  // 0x00c0 the id passed to dk__WM_LANDING_INFO__start
    u8 pad_0xc4[0x1730 - 0xc4];
    u32 field_1730;          // 0x1730 passed to to_236830 and dk__Sprite__create
    s32 field_1734;          // 0x1734 passed to dk__Sprite__create
};
typedef char check_WmLandingInfo_flags[(offsetof(WmLandingInfo, flags) == 0x18) ? 1 : -1];
typedef char check_WmLandingInfo_sub_vt[(offsetof(WmLandingInfo, sub_vt) == 0x1c) ? 1 : -1];
typedef char check_WmLandingInfo_bc[(offsetof(WmLandingInfo, field_bc) == 0xbc) ? 1 : -1];
typedef char check_WmLandingInfo_id[(offsetof(WmLandingInfo, id) == 0xc0) ? 1 : -1];
typedef char check_WmLandingInfo_1730[(offsetof(WmLandingInfo, field_1730) == 0x1730) ? 1 : -1];
typedef char check_WmLandingInfo_1734[(offsetof(WmLandingInfo, field_1734) == 0x1734) ? 1 : -1];
typedef char check_WmLandingInfo_size[(sizeof(WmLandingInfo) == 0x1738) ? 1 : -1];
