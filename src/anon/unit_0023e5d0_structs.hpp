#pragma once
// Field layouts for Tz::MenuObj and Tz::Layout as used in src/anon/unit_0023e5d0.cpp.
#include "../common/types.h"
#include <stddef.h>

namespace Tz {

// One model slot of a MenuObj (0x140 bytes, 4 of them at MenuObj+0x660).
struct MenuObjSlot {
    f32 rot[4];          // 0x000 GetRot / SetRotX / SetRotY
    f32 trans[4];        // 0x010 SetTransZ writes trans[2]
    f32 scale[4];        // 0x020 SetScale
    u32 model;           // 0x030 kn::ModelObj*
    u8 pad_0x34[0x3c];
    u32 objdata;         // 0x070 passed to YS::OBJDATA::get_kna
    u32 field_74;        // 0x074 object with vtable (slot 7 returns f32)
    u32 field_78;        // 0x078 kna from SetAction (first action)
    u32 field_7c;        // 0x07c kna from SetAction (second action)
    f32 mtx[16];         // 0x080 matrix multiplied in Tz__DrawObj__GetBoneMatrix
    u8 pad_0xc0[0x64];
    u32 field_124;       // 0x124 third arg of YS::OBJDATA::get_kna
    u32 field_128;       // 0x128
    f32 field_12c;       // 0x12c
    f32 field_130;       // 0x130
    f32 field_134;       // 0x134
    u8 color[4];         // 0x138 SetColor (r, g, b, a)
    u8 active;           // 0x13c isActive
    u8 pad_0x13d[3];
};

struct MenuObjLayout {
    u32 vtbl;                  // 0x000 tz_menu_obj_vtable (set by the MenuObj constructors)
    u8 pad_0x4[8];
    u32 field_c;               // 0x00c cleared by the constructors
    u8 pad_0x10[0x660 - 0x10];
    MenuObjSlot slots[4];      // 0x660
    u8 field_b60[4];           // 0xb60
    u8 slot_idx[4];            // 0xb64 slot used by entry i
    u8 pad_0xb68[4];
    s32 count;                 // 0xb6c number of entries (SyncAlpha loop)
    s16 adjust_x[4];           // 0xb70 SetAdjustPos
    s16 adjust_y[4];           // 0xb78 SetAdjustPos
    u8 pad_0xb80[0x930];
    u32 sync_laymsg[4];        // 0x14b0 LayMsg* (SetSyncLayMsg)
    u32 sync_sprite[4];        // 0x14c0 dk::Sprite* (SetSyncSprite)
    u32 delay_sprite[4];       // 0x14d0 SetDelaySprite
    u8 pad_0x14e0;
    u8 sync_pos;               // 0x14e1 SetSyncPos
    u8 copy_draw_buff;         // 0x14e2 SetCopyDrawBuff
};

typedef char check_MenuObjSlot_size[(sizeof(MenuObjSlot) == 0x140) ? 1 : -1];
typedef char check_MenuObjSlot_model[(offsetof(MenuObjSlot, model) == 0x30) ? 1 : -1];
typedef char check_MenuObjSlot_objdata[(offsetof(MenuObjSlot, objdata) == 0x70) ? 1 : -1];
typedef char check_MenuObjSlot_mtx[(offsetof(MenuObjSlot, mtx) == 0x80) ? 1 : -1];
typedef char check_MenuObjSlot_field_124[(offsetof(MenuObjSlot, field_124) == 0x124) ? 1 : -1];
typedef char check_MenuObjSlot_color[(offsetof(MenuObjSlot, color) == 0x138) ? 1 : -1];
typedef char check_MenuObjSlot_active[(offsetof(MenuObjSlot, active) == 0x13c) ? 1 : -1];
typedef char check_MenuObjLayout_field_c[(offsetof(MenuObjLayout, field_c) == 0xc) ? 1 : -1];
typedef char check_MenuObjLayout_slots[(offsetof(MenuObjLayout, slots) == 0x660) ? 1 : -1];
typedef char check_MenuObjLayout_slot_idx[(offsetof(MenuObjLayout, slot_idx) == 0xb64) ? 1 : -1];
typedef char check_MenuObjLayout_count[(offsetof(MenuObjLayout, count) == 0xb6c) ? 1 : -1];
typedef char check_MenuObjLayout_adjust_y[(offsetof(MenuObjLayout, adjust_y) == 0xb78) ? 1 : -1];
typedef char check_MenuObjLayout_sync_laymsg[(offsetof(MenuObjLayout, sync_laymsg) == 0x14b0) ? 1 : -1];
typedef char check_MenuObjLayout_delay_sprite[(offsetof(MenuObjLayout, delay_sprite) == 0x14d0) ? 1 : -1];
typedef char check_MenuObjLayout_copy_draw_buff[(offsetof(MenuObjLayout, copy_draw_buff) == 0x14e2) ? 1 : -1];

// Tz::Layout fields (extends the num/nextNum view in ../tozawa/layout.hpp).
struct LayoutFull {
    u32 vtable;          // 0x00
    u8 pad_0x4[0x8];
    u32 field_c;         // 0x0c cleared after allocation
    u8 pad_0x10[0x8];
    u8 field_18[0x18];   // 0x18 sub-object (func_00236a58)
    u8 layout[0x5c];     // 0x30 YI::LAYOUT
    s32 num;             // 0x8c
    s32 nextNum;         // 0x90
    u8 changed;          // 0x94 isChgNext
    u8 pad_0x95[3];
    s32 shown_num;       // 0x98 -10 after update
    s32 field_9c;        // 0x9c
};
typedef char check_LayoutFull_c[(offsetof(LayoutFull, field_c) == 0x0c) ? 1 : -1];
typedef char check_LayoutFull_layout[(offsetof(LayoutFull, layout) == 0x30) ? 1 : -1];
typedef char check_LayoutFull_num[(offsetof(LayoutFull, num) == 0x8c) ? 1 : -1];
typedef char check_LayoutFull_changed[(offsetof(LayoutFull, changed) == 0x94) ? 1 : -1];
typedef char check_LayoutFull_field_9c[(offsetof(LayoutFull, field_9c) == 0x9c) ? 1 : -1];

}  // namespace Tz
