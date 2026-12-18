/*
 * Window objects reached by the linkonce copies in unit_0031f2f8.cpp. WinChild and its vtable
 * WinChildVt are the YS::WINDOW_OBJ2D child of a window (slot 0x8 is the destructor); Word70Obj
 * and YsList2 are small helper objects named by offset. Reuses the window layouts of
 * unit_0031e268_structs.hpp.
 */
// Layouts seen by the linkonce copies in unit_0031f2f8.cpp. Reuses the window and SE owner layouts
// from unit_0031e268_structs.hpp (Win590, Win398Inner, SeOwner); names are by offset or clear use only.
#ifndef UNIT_0031F2F8_STRUCTS_HPP
#define UNIT_0031F2F8_STRUCTS_HPP
#include "../common/types.h"
#include "./unit_0031e268_structs.hpp"
#include <stddef.h>

#define U31F2F8_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// YS::WINDOW_OBJ2D is YsWindowObj2d (src/yasui/libys/window_obj.h; old view WinObj2d).

// Vtable of the YsWindowObj2d child: slot 0x8 is called by the window dtors, slot 0x10 by draw.
struct WinChildVt {
    u32 fn_0;  // vtable slot 0
    u32 fn_4;  // vtable slot 1
    u32 dtor;     // 0x8 destructor, called by the window destructors
    u32 fn_c;  // vtable slot 3
    u32 draw;     // 0x10 draw function, called by the window draw
};
U31F2F8_CHECK(WinChildVt, dtor, 0x8);
U31F2F8_CHECK(WinChildVt, draw, 0x10);
struct WinChild {
    WinChildVt* vt;  // vtable of the child object
};

// Object whose word at 0x70 is set to 3 by func_0031f8c8.
struct Word70Obj {
    u8 pad_0[0x70];
    u32 field_70;
};
U31F2F8_CHECK(Word70Obj, field_70, 0x70);

// YS::WINDOW_BASE members passed by address are named in YsWindowBase / YsWindowTutorial (old view WinBaseMembers).

// LIST<T> head used by the UNLINK_BODY list removers (the link word sits at a per-type offset in T).
struct YsList2 {
    u32 head;   // 0x0 first element
    u32 tail;   // 0x4 last element
};
typedef char check_YsList2_tail[(offsetof(YsList2, tail) == 4) ? 1 : -1];

#endif
