/*
 * System overview (header): Data layouts used by unit_00324808.cpp (linkonce copies: destructors
 *   and intrusive lists). YS::STDOBJ fields come from unit_00197fe0_obj.h (StdObj).
 * Used by: src/anon/unit_00324808.cpp.
 * Types: U324808VtObj, U324808List, U324808Node94, U324808Node20, U324808Obj325500.
 */
#ifndef UNIT_00324808_STRUCTS_HPP
#define UNIT_00324808_STRUCTS_HPP
// Data layouts used by unit_00324808.cpp (linkonce copies: destructors and intrusive lists).
// YS::STDOBJ fields come from unit_00197fe0_obj.h (StdObj).
#include "../common/types.h"
#include "unit_00197fe0_obj.h"

#define U324808_CHECK(T, f, off) typedef char check_##T##_##f[((unsigned)&((T*)0)->f == (off)) ? 1 : -1]

// Any polymorphic object: vtable pointer at 0x0.
struct U324808VtObj {
    u32 vtbl;            // 0x0
};

// Intrusive singly linked list owner (list_remove_by_ptr, list_unlink_off32).
struct U324808List {
    u32 head;            // 0x0, first node
    u32 tail;            // 0x4, last node
};
U324808_CHECK(U324808List, tail, 0x4);

// Node of the list handled by list_remove_by_ptr (link at 0x94).
struct U324808Node94 {
    u8 pad_0x00[0x94];
    u32 next;            // 0x94
};
U324808_CHECK(U324808Node94, next, 0x94);

// Node of the list handled by list_unlink_off32 (link at 0x20).
struct U324808Node20 {
    u8 pad_0x00[0x20];
    u32 next;            // 0x20
};
U324808_CHECK(U324808Node20, next, 0x20);

// Object read by func_00325500 (same code as YS__SHEET__is_mpdrive, other offset).
struct U324808Obj325500 {
    u8 pad_0x000[0xc00];
    f32 field_c00;       // 0xc00, func_00325500 returns field_c00 > 0
};
U324808_CHECK(U324808Obj325500, field_c00, 0xc00);

#endif
