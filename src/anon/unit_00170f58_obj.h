/*
 * System overview (header): Object layout as seen through raw offsets in unit_00170f58.cpp (YS
 *   script object traps). The trap argument bd[0] is either the object itself (sysobj traps) or a
 *   record whose word at +4 is the object (obj traps).
 * Used by: src/anon/unit_00170f58.cpp.
 * Types: U170Obj.
 */
#ifndef UNIT_00170F58_OBJ_H
#define UNIT_00170F58_OBJ_H
// Object layout as seen through raw offsets in unit_00170f58.cpp (YS script object traps).
// The trap argument bd[0] is either the object itself (sysobj traps) or a record whose word at
// +4 is the object (obj traps); both are read through U170Obj. Only the fields this unit touches
// are named; everything else is padding.
#include "../common/types.h"
#include "../yasui/libys/obj_obj.h"
#include "../yasui/libys/objentry_obj.h"
#include "../kn/fvector.hpp"
#include "unit_00185d10_obj.h"

#define U170_OFFSETOF(T, f) ((u32)&((T*)0)->f)
#define U170_CHECK(T, f, off) typedef char check_##T##_##f[(U170_OFFSETOF(T, f) == (off)) ? 1 : -1]


struct U170Obj : YsObj {
    u8 pad_0x9b4[0xf4];
    s32 field_aa8;             // 0xaa8
    u8 pad_0xaac[0x10];
    u32 flags_abc;             // 0xabc
    u8 pad_0xac0[0x80];
    u8* lockon;                // 0xb40 YS::LOCKON
    u8 pad_0xb44[0x2c];
    kn::FVector field_b70;     // 0xb70
    kn::FVector field_b80;     // 0xb80
};
U170_CHECK(U170Obj, field_aa8, 0xaa8);
U170_CHECK(U170Obj, flags_abc, 0xabc);
U170_CHECK(U170Obj, lockon, 0xb40);
U170_CHECK(U170Obj, field_b70, 0xb70);
U170_CHECK(U170Obj, field_b80, 0xb80);

#define U170(p) ((U170Obj*)(p))

#endif
