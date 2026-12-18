/*
 * System overview (header): Layouts seen through raw offsets in unit_002bebd0.cpp.
 * Used by: src/anon/unit_002bebd0.cpp.
 * Types: WmMsgBox, WmMessageWidget, WmRootWindow, WmActionShip, WmSymbol, WmLayerObj, WmSys,
 *   WmMotionLimitParam.
 */
#pragma once
// Layouts seen through raw offsets in unit_002bebd0.cpp.
#include "../common/types.h"
#include "../yasui/libys/obj_obj.h"
#include "../yasui/libys/stdobj_obj.h"
#include <stddef.h>

#include "../yasui/libys/party_obj.h"
#include "../yasui/libys/areadata.h"

#define U2BEBD0_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// Message box object owned by worldmap::MessageWidget (made by YS__WINDOW_BALLOON__ctor_dup / YS__WINDOW_TUTORIAL__WINDOW_TUTORIAL).
struct WmMsgBox {
    void* vtbl;             // 0x00 vtable pointer
    s32 field_4;            // 0x04
    s32 field_8;            // 0x08
    u8 pad_0xc[0x64 - 0xc];
    s32 field_64;           // 0x64
    u8 pad_0x68[0x70 - 0x68];
    u32 state;              // 0x70 (isEnd: == 7)
};
U2BEBD0_CHECK(WmMsgBox, field_4, 0x4);
U2BEBD0_CHECK(WmMsgBox, field_64, 0x64);
U2BEBD0_CHECK(WmMsgBox, state, 0x70);

// worldmap::MessageWidget (derived from menu::Widget).
struct WmMessageWidget {
    void* vtbl;             // 0x00 vtable pointer
    u8 pad_0x4[0x24 - 0x4];
    WmMsgBox* box;          // 0x24 owned message box window
    u32 flags;              // 0x28 widget state flags (bit 0 set / cleared by show and hide)
};
U2BEBD0_CHECK(WmMessageWidget, box, 0x24);
U2BEBD0_CHECK(WmMessageWidget, flags, 0x28);

// worldmap::RootWindow (derived from menu::Widget).
struct WmRootWindow {
    void* vtbl;             // 0x00 vtable pointer
    u32 flags;              // 0x04 menu::Widget flags (bits 0 and 1 hide it)
    void* child;            // 0x08 (deleted through its vtable in the dtor)
    u8 pad_0xc[0x24 - 0xc];
    u32 field_24;           // 0x24 (from func_001050c8)
    u8 image_freeze[0x40 - 0x28];   // 0x28 YI::IMAGE_FREEZE
    u8 layout[0x9c - 0x40];         // 0x40 YI::LAYOUT
    u32 cache_buf;          // 0x9c (YS::CACHE_BUFF block)
};
U2BEBD0_CHECK(WmRootWindow, flags, 0x4);
U2BEBD0_CHECK(WmRootWindow, child, 0x8);
U2BEBD0_CHECK(WmRootWindow, field_24, 0x24);
U2BEBD0_CHECK(WmRootWindow, image_freeze, 0x28);
U2BEBD0_CHECK(WmRootWindow, layout, 0x40);
U2BEBD0_CHECK(WmRootWindow, cache_buf, 0x9c);

// worldmap::ActionShip
struct WmActionShip {
    u8 pad_0x0[0x1c];
    f32 field_1c;           // 0x1c
    u8 pad_0x20[0x108 - 0x20];
    u32 flags;              // 0x108 object flags (bit 0x80000000 set here)
    u8 pad_0x10c[0x110 - 0x10c];
    f32 field_110;          // 0x110
    f32 field_114;          // 0x114
    u8 pad_0x118[0x140 - 0x118];
    u8 motion[4];        // 0x140 (passed to func_0017f540)
};
U2BEBD0_CHECK(WmActionShip, field_1c, 0x1c);
U2BEBD0_CHECK(WmActionShip, flags, 0x108);
U2BEBD0_CHECK(WmActionShip, field_110, 0x110);
U2BEBD0_CHECK(WmActionShip, motion, 0x140);

// worldmap::Symbol (a YS::STDOBJ: its constructor calls YS__STDOBJ__STDOBJ_base)
struct WmSymbol : YsStdObj {
    u8 pad_0x9f4[0xf0];
    u8 field_ae4;           // 0xae4
    u8 pad_0xae5[0x2];
    u8 field_ae7;           // 0xae7
    u8 pad_0xae8[0x10];
    u8* field_af8;          // 0xaf8
};
U2BEBD0_CHECK(WmSymbol, field_ae4, 0xae4);
U2BEBD0_CHECK(WmSymbol, field_ae7, 0xae7);
U2BEBD0_CHECK(WmSymbol, field_af8, 0xaf8);

// Object behind ys_player + 0xb40.
struct WmLayerObj {
    u8 pad_0x0[0x2c];
    u32 flags;              // 0x2c bit 0 set by the world map to suspend the layer
};
U2BEBD0_CHECK(WmLayerObj, flags, 0x2c);
struct WmSys {
    u8 pad_0x0[0xb40];
    WmLayerObj* layer;      // 0xb40 player's layer object
};
U2BEBD0_CHECK(WmSys, layer, 0xb40);

// Parameter record at YsPartyObj.field_12c, as read by worldmap__ActionShip__calc_movement (limits for calcLimitValue).
struct WmMotionLimitParam {
    u8 pad_0x0[0x28];
    f32 limit_min;          // 0x28 first limit passed to kn__MotionPrototype0__calcLimitValue
    f32 limit_max;          // 0x2c second limit
};
U2BEBD0_CHECK(WmMotionLimitParam, limit_min, 0x28);
U2BEBD0_CHECK(WmMotionLimitParam, limit_max, 0x2c);
