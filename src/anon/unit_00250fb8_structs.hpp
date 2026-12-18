/*
 * Shared views for the small world-specific pause menus of the camp menu code (Tz menus such as
 * TTPT, HBTE, LMMU and TTMY): the global 2D object heap and its allocator, the thread record used
 * to start a menu thread, and the pad state. Sprites come from ../harata/libdk/sprite.hpp. Used by
 * unit_00250fb8.cpp and about six other menu units.
 */
#ifndef UNIT_00250FB8_STRUCTS_HPP
#define UNIT_00250FB8_STRUCTS_HPP
// Data layouts used by unit_00250fb8.cpp (Tz camp-menu parts: cana / ALCA screens).
// Sprites use DkSprite / DkSpriteMessage from ../harata/libdk/sprite.hpp.
#include "../common/types.h"
#include "../ishi/sequence_obj.h"

#define U250FB8_CHECK(T, f, off) typedef char check_##T##_##f[((unsigned)&((T*)0)->f == (off)) ? 1 : -1]

// Global dk_obj2d_heap.
struct U250Root {
    u8 pad_0x00[0x14];
    void* alloc;         // 0x14, allocator (vtable call slot 0 allocates)
};
U250FB8_CHECK(U250Root, alloc, 0x14);

// Record returned by func_00103eb0.
struct U250TaskInfo {
    u32 field_0;         // 0x0
    u32 heap;         // 0x4, first argument of TASK_MANAGER__create_thread
};
U250FB8_CHECK(U250TaskInfo, heap, 0x4);

// Pad state returned by func_00167f18.
struct U250Pad {
    u8 pad_0x00[0x8];
    u64 trig;            // 0x8, buttons pressed this frame
};
U250FB8_CHECK(U250Pad, trig, 0x8);

// Entry of the ALCA table alca_table (three halfwords).
struct U250AlcaEntry {
    u16 field_0;         // 0x0
    u16 field_2;         // 0x2
    s16 field_4;         // 0x4, id compared with func_0023f0c0
};
U250FB8_CHECK(U250AlcaEntry, field_4, 0x4);

#endif
