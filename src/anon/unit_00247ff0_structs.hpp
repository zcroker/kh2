/*
 * System overview (header): Struct layouts used by src/anon/unit_00247ff0.cpp (Tz MUMI / TRTE
 *   sub-menus). dk::Sprite and dk::SpriteMessage are in src/harata/libdk/sprite.hpp.
 * Used by: src/anon/unit_00247ff0.cpp.
 * Types: U247FF0_Seq, U247FF0_Ed60.
 */
// Struct layouts used by src/anon/unit_00247ff0.cpp (Tz MUMI / TRTE sub-menus).
// dk::Sprite and dk::SpriteMessage are in src/harata/libdk/sprite.hpp.
#ifndef UNIT_00247FF0_STRUCTS_HPP
#define UNIT_00247FF0_STRUCTS_HPP

#include "../common/types.h"
#include <stddef.h>

#define U247FF0_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// YI::SEQUENCE (embedded in a dk::Sprite at 0x18): flag word at 0xb8.
struct U247FF0_Seq {
    u8 pad_0[0xb8];
    u32 flags;              // 0xb8
};
U247FF0_CHECK(U247FF0_Seq, flags, 0xb8);

// Object at mumi_help_msg: the word at 0x08 is passed to dk_obj2d_is_registered and func_0023e9b0.
struct U247FF0_Ed60 {
    u8 pad_0[8];
    s32 field_8;            // 0x08
};
U247FF0_CHECK(U247FF0_Ed60, field_8, 0x8);

#endif
