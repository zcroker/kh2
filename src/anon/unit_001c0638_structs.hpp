/*
 * System overview (header): Layout of the YS::OBJ fields that src/anon/unit_001c0638.cpp touches.
 *   Only fields seen in that file are named; the rest is padding.
 * Used by: src/anon/unit_001c0638.cpp.
 * Types: YsObjU1c0Info, YsMassEffectElemU1c0, YsMassEffectU1c0, YsObjU1c0, SysTableU1c0.
 */
#pragma once
// Layout of the YS::OBJ fields that src/anon/unit_001c0638.cpp touches.
// Only fields seen in that file are named; the rest is padding.
#include "../common/types.h"
#include "../yasui/libys/obj_obj.h"
#include <stddef.h>

#define U1C0638_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

struct YsObjU1c0;

// What YsObjU1c0::field_c points to.
struct YsObjU1c0Info {
    u32 vt;          // 0x0
    s32 field_4;     // 0x4
    u32 flags_8;     // 0x8 bit 1 tested by attach
};



struct YsMassEffectU1c0;

// One effect element of a YS::MASSEFFECT::MANAGER (linked through next at 0x24).
struct YsMassEffectElemU1c0 {
    f32 pos[3];                       // 0x00 copied out by make_reference
    u8 pad_0xc[8];
    u8 field_14[5];                   // 0x14 bytes copied out by make_reference
    u8 pad_0x19[3];
    YsMassEffectU1c0* owner;          // 0x1c manager that holds this element
    void* ref;                        // 0x20 set by make_reference
    YsMassEffectElemU1c0* next;       // 0x24
};
U1C0638_CHECK(YsMassEffectElemU1c0, field_14, 0x14);
U1C0638_CHECK(YsMassEffectElemU1c0, owner, 0x1c);
U1C0638_CHECK(YsMassEffectElemU1c0, ref, 0x20);
U1C0638_CHECK(YsMassEffectElemU1c0, next, 0x24);

// YS::MASSEFFECT::MANAGER (56 bytes), what YsObjU1c0::mass_effect points to.
struct YsMassEffectU1c0 {
    u32 field_0;                      // 0x00
    s32 type;                         // 0x04 selects the make_reference layout
    s32 field_8;                      // 0x08 set to f * 16 by func_001c2790
    YsMassEffectElemU1c0* head;       // 0x0c element list
    YsMassEffectElemU1c0* tail;       // 0x10
    u8 elem_pool[0x24];                // 0x14 passed to index_pool_free
};
U1C0638_CHECK(YsMassEffectU1c0, type, 0x4);
U1C0638_CHECK(YsMassEffectU1c0, field_8, 0x8);
U1C0638_CHECK(YsMassEffectU1c0, head, 0xc);
U1C0638_CHECK(YsMassEffectU1c0, elem_pool, 0x14);

struct YsObjU1c0 : YsObj {
    u8 pad_0x9b4[0x40];
    YsMassEffectU1c0* mass_effect;          // 0x9f4 YS::MASSEFFECT::MANAGER (MASSOBJ)
    u8 pad_0x9f8[0xb4];
    u32 tornado_target;                // 0xaac target object (tornado actions)
    u8 pad_0xab0[0x8];
    s32 field_ab8;                // 0xab8
};
U1C0638_CHECK(YsObjU1c0, mass_effect, 0x9f4);
U1C0638_CHECK(YsObjU1c0, tornado_target, 0xaac);
U1C0638_CHECK(YsObjU1c0, field_ab8, 0xab8);

// Sorted table header used by the sys_table lookups (count at 4, records from 8).
struct SysTableU1c0 {
    u32 field_0;     // 0x0
    s32 count;       // 0x4 number of records
    u8 data[1];      // 0x8 first record (16, 32 or 64 bytes each)
};
U1C0638_CHECK(SysTableU1c0, count, 0x4);
U1C0638_CHECK(SysTableU1c0, data, 0x8);
