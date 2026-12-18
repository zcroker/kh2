/*
 * Small 2D object views for the linkonce copies in unit_00323978.cpp: the object behind
 * dk_obj2d_heap, whose allocator frees deleted objects through vtable slot +4, and a generic
 * vtable-only object.
 */
// Struct layouts used by src/anon/unit_00323978.cpp.
#ifndef UNIT_00323978_STRUCTS_HPP
#define UNIT_00323978_STRUCTS_HPP

#include "../common/types.h"
#include <stddef.h>

#define U323978_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// The object dk_obj2d_heap points at: word 0x14 is the allocator that frees deleted dk objects
// (same view as DkAllocHolder in unit_003197d0_structs.hpp).
struct U323978_AllocHolder {
    u8 pad_0[0x14];
    u32 allocator;      // 0x14
};
U323978_CHECK(U323978_AllocHolder, allocator, 0x14);

// Vtable of that allocator: slot +4 frees an object.
struct U323978_AllocVt {
    u32 field_0;        // 0x0
    u32 free;           // 0x4 called with (allocator, object)
};
U323978_CHECK(U323978_AllocVt, free, 0x4);

// Any object seen only through its vtable word.
struct U323978_VObj {
    u32 vt;             // 0x0
};

#endif
