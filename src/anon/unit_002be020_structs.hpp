/*
 * System overview (header): Struct layouts used by src/anon/unit_002be020.cpp (worldmap::Libretto,
 *   worldmap::Obj). worldmap::Libretto itself is in src/worldmap/libretto.hpp.
 * Used by: src/anon/unit_002be020.cpp.
 * Types: U2BE020_LibrettoSlot, U2BE020_BarEntry, U2BE020_ObjWidget, U2BE020_Flag1ac, U2BE020_Obj,
 *   U2BE020_VObj.
 */
// Struct layouts used by src/anon/unit_002be020.cpp (worldmap::Libretto, worldmap::Obj).
// worldmap::Libretto itself is in src/worldmap/libretto.hpp.
#ifndef UNIT_002BE020_STRUCTS_HPP
#define UNIT_002BE020_STRUCTS_HPP

#include "../common/types.h"
#include <stddef.h>

#define U2BE020_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// Libretto slot (Libretto.slot): word 0x10 is passed to YS__CACHE_BUFF__WaitFlush.
struct U2BE020_LibrettoSlot {
    u8 pad_0[0x10];
    u32 cache_buf;           // 0x10
};
U2BE020_CHECK(U2BE020_LibrettoSlot, cache_buf, 0x10);

// BAR archive entry returned by bar_find_nth (16 bytes).
struct U2BE020_BarEntry {
    u32 field_0;            // 0x0
    u32 field_4;            // 0x4
    u32 motion_id;            // 0x8 motion / voice argument
    u32 field_c;            // 0xc
};
U2BE020_CHECK(U2BE020_BarEntry, motion_id, 0x8);

// worldmap::ObjWidget (560 bytes, stored in Libretto.widgets[]).
struct U2BE020_ObjWidget {
    u8 pad_0[0x210];
    f32 vec[4];             // 0x210 set by entry_set_vec4
    u8 pad_220[0x230 - 0x220];
};
U2BE020_CHECK(U2BE020_ObjWidget, vec, 0x210);

// Object whose byte at 0x1ac is set by func_002be760.
struct U2BE020_Flag1ac {
    u8 pad_0[0x1ac];
    u8 field_1ac;           // 0x1ac
};
U2BE020_CHECK(U2BE020_Flag1ac, field_1ac, 0x1ac);

// worldmap::Obj (a YS::BTLOBJ): bit 0x40000000 of the word at 0x588 marks world-map objects.
struct U2BE020_Obj {
    u8 pad_0[0x588];
    u32 flags_588;          // 0x588
};
U2BE020_CHECK(U2BE020_Obj, flags_588, 0x588);

// Any object called through its vtable.
struct U2BE020_VObj {
    void (**vt)(void*);     // 0x0
};

#endif
