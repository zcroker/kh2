#pragma once
// Field layout of Tz::Layout (0xa0 bytes, vtable tz_layout_vtable): a dk::Obj2D base (0x00 to 0x17,
// same words as the start of DkSprite) with a YI::IMAGE_FREEZE and a YI::LAYOUT, and the number the
// layout shows. Users: unit_0023e5d0 (Tz::Layout methods), unit_002588e8, unit_002ca0e0
// (dk::WM_GLANDING+0x1c). The class with methods is in layout.hpp.

#include "../common/types.h"
#include <stddef.h>

struct TzLayout {
    // 0x000 to 0x017: dk::Obj2D base.
    u32* vt;                // 0x00 vtable
    u32 next;               // 0x04 next node in the Obj2D manager's object list
    u32 next_queue;         // 0x08 next node in the manager's second list
    u32 flags;              // 0x0c Obj2D flags (built by func_0031a838; cleared after allocation)
    s32 group;              // 0x10
    u32 task;               // 0x14
    u8 image_freeze[0x18];  // 0x18 YI::IMAGE_FREEZE (func_00236a58)
    u8 layout[0x5c];        // 0x30 YI::LAYOUT
    s32 num;                // 0x8c (getNum)
    s32 nextNum;            // 0x90 (getNextNum)
    u8 changed;             // 0x94 isChgNext
    u8 pad_0x95[3];
    s32 shown_num;          // 0x98 -10 after update
    s32 field_9c;           // 0x9c
};
typedef char check_TzLayout_flags[(offsetof(TzLayout, flags) == 0x0c) ? 1 : -1];
typedef char check_TzLayout_image_freeze[(offsetof(TzLayout, image_freeze) == 0x18) ? 1 : -1];
typedef char check_TzLayout_layout[(offsetof(TzLayout, layout) == 0x30) ? 1 : -1];
typedef char check_TzLayout_num[(offsetof(TzLayout, num) == 0x8c) ? 1 : -1];
typedef char check_TzLayout_changed[(offsetof(TzLayout, changed) == 0x94) ? 1 : -1];
typedef char check_TzLayout_field_9c[(offsetof(TzLayout, field_9c) == 0x9c) ? 1 : -1];
typedef char check_TzLayout_size[(sizeof(TzLayout) == 0xa0) ? 1 : -1];
