// Layouts seen by the linkonce copies in unit_0031f2f8.cpp. Reuses the window and SE owner layouts
// from unit_0031e268_structs.hpp (Win590, Win398Inner, SeOwner); names are by offset or clear use only.
#ifndef UNIT_0031F2F8_STRUCTS_HPP
#define UNIT_0031F2F8_STRUCTS_HPP
#include "../common/types.h"
#include "./unit_0031e268_structs.hpp"
#include <stddef.h>

#define U31F2F8_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// YS::WINDOW_OBJ2D: vtable at 0 and an owned object at 0x18 (drawn and destroyed through its vtable).
struct WinObj2d {
    u32 vt;
    u8 pad_4[0x18 - 0x4];
    u32 child;
};
U31F2F8_CHECK(WinObj2d, child, 0x18);

// Vtable of the WinObj2d child: slot 0x8 is called by the window dtors, slot 0x10 by draw.
struct WinChildVt {
    u32 fn_0;
    u32 fn_4;
    u32 dtor;     // 0x8
    u32 fn_c;
    u32 draw;     // 0x10
};
U31F2F8_CHECK(WinChildVt, dtor, 0x8);
U31F2F8_CHECK(WinChildVt, draw, 0x10);
struct WinChild {
    WinChildVt* vt;
};

// Object whose word at 0x70 is set to 3 by func_0031f8c8.
struct Word70Obj {
    u8 pad_0[0x70];
    u32 field_70;
};
U31F2F8_CHECK(Word70Obj, field_70, 0x70);

// YS::WINDOW_BASE members passed by address: the select member at 0x33c, the tail member at 0x4ac
// and the member at 0xb6c used by ys_window_set_tutorial_part.
struct WinBaseMembers {
    u8 pad_0[0x33c];
    u8 select[0x4ac - 0x33c];
    u8 tail[0xb6c - 0x4ac];
    u8 field_b6c[4];
};
U31F2F8_CHECK(WinBaseMembers, select, 0x33c);
U31F2F8_CHECK(WinBaseMembers, tail, 0x4ac);
U31F2F8_CHECK(WinBaseMembers, field_b6c, 0xb6c);

// LIST<T> head used by the UNLINK_BODY list removers (the link word sits at a per-type offset in T).
struct YsList2 {
    u32 head;   // 0x0 first element
    u32 tail;   // 0x4 last element
};
typedef char check_YsList2_tail[(offsetof(YsList2, tail) == 4) ? 1 : -1];

#endif
