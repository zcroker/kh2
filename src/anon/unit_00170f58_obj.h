#ifndef UNIT_00170F58_OBJ_H
#define UNIT_00170F58_OBJ_H
// Object layout as seen through raw offsets in unit_00170f58.cpp (YS script object traps).
// The trap argument bd[0] is either the object itself (sysobj traps) or a record whose word at
// +4 is the object (obj traps); both are read through U170Obj. Only the fields this unit touches
// are named; everything else is padding.
#include "../common/types.h"
#include "../kn/fvector.hpp"
#include "unit_00185d10_obj.h"

#define U170_OFFSETOF(T, f) ((u32)&((T*)0)->f)
#define U170_CHECK(T, f, off) typedef char check_##T##_##f[(U170_OFFSETOF(T, f) == (off)) ? 1 : -1]

// Object at U170Obj.field_8.
struct U170Sub8 {
    u8 pad_0x0[0x50];
    f32 field_50;              // 0x50
};
U170_CHECK(U170Sub8, field_50, 0x50);

struct U170Obj {
    void** vt;                 // 0x000 vtable
    U170Obj* field_4;          // 0x004 object (obj traps) / object with a vtable
    U170Sub8* field_8;         // 0x008
    u8 pad_0xc[0x140 - 0xc];
    u8 motion[0x14];           // 0x140 YS::MOTION (YS__MOTION__start_2)
    s32 field_154;             // 0x154
    u8 pad_0x158[0x160 - 0x158];
    u32 flags_160;             // 0x160
    u8 pad_0x164[0x300 - 0x164];
    YsAct act;                 // 0x300 YS::ACT
    u8 pad_0x3a0[0x3b0 - 0x3a0];
    s32 field_3b0;             // 0x3b0
    u8 pad_0x3b4[0x588 - 0x3b4];
    u32 flags_588;             // 0x588
    u8 pad_0x58c[0x800 - 0x58c];
    u32 occ[4];                // 0x800 YS::OCC (YS_OCC_enable/disable)
    u32 field_810;             // 0x810
    u8 pad_0x814[0xaa8 - 0x814];
    s32 field_aa8;             // 0xaa8
    u8 pad_0xaac[0xabc - 0xaac];
    u32 flags_abc;             // 0xabc
    u8 pad_0xac0[0xb40 - 0xac0];
    u8* lockon;                // 0xb40 YS::LOCKON
    u8 pad_0xb44[0xb70 - 0xb44];
    kn::FVector field_b70;     // 0xb70
    kn::FVector field_b80;     // 0xb80
};
U170_CHECK(U170Obj, field_4, 0x4);
U170_CHECK(U170Obj, field_8, 0x8);
U170_CHECK(U170Obj, motion, 0x140);
U170_CHECK(U170Obj, field_154, 0x154);
U170_CHECK(U170Obj, flags_160, 0x160);
U170_CHECK(U170Obj, act, 0x300);
U170_CHECK(U170Obj, field_3b0, 0x3b0);
U170_CHECK(U170Obj, flags_588, 0x588);
U170_CHECK(U170Obj, occ, 0x800);
U170_CHECK(U170Obj, field_810, 0x810);
U170_CHECK(U170Obj, field_aa8, 0xaa8);
U170_CHECK(U170Obj, flags_abc, 0xabc);
U170_CHECK(U170Obj, lockon, 0xb40);
U170_CHECK(U170Obj, field_b70, 0xb70);
U170_CHECK(U170Obj, field_b80, 0xb80);

#define U170(p) ((U170Obj*)(p))

#endif
