/*
 * Objects of the Pooh "Oarashi" (windstorm) minigame (Ti::MGOarashiPo, the balloon and the tornado
 * actions). The action struct has a timer that counts down by the frame time; the other types are
 * small vector, matrix and vtable views. Used by unit_002d62d0.cpp.
 */
// Struct layouts used by src/anon/unit_002d62d0.cpp (Ti::MGOarashi actions and objects).
#ifndef UNIT_002D62D0_STRUCTS_HPP
#define UNIT_002D62D0_STRUCTS_HPP

#include "../common/types.h"
#include <stddef.h>
#include "unit_002d4548_structs.hpp"

#define U2D62D0_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// A Ti::ACTION_PO_OARASHI_* action: the f32 at 0x0c counts down by the frame time.
struct U2D62D0_Action {
    u8 pad_0[0xc];
    f32 timer;              // 0x0c
};
U2D62D0_CHECK(U2D62D0_Action, timer, 0xc);

// Object cleared by func_002d6b28 (word at 0x0c).
struct U2D62D0_Obj {
    u8 pad_0[0xc];
    u32 field_c;            // 0x0c
};
U2D62D0_CHECK(U2D62D0_Obj, field_c, 0xc);

// Any object seen only through its vtable word.
struct U2D62D0_VObj {
    u32 vt;                 // 0x0
};

// 4x4 draw matrix (correct_draw_matrix lowers m[3][2]).
struct U2D62D0_Matrix {
    f32 m[4][4];
};

// Vector with x, y, z, w.
struct U2D62D0_Vec4 {
    f32 x, y, z, w;
};

#endif
