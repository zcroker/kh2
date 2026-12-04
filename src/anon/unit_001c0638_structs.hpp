#pragma once
// Layout of the YS::OBJ fields that src/anon/unit_001c0638.cpp touches.
// Only fields seen in that file are named; the rest is padding.
#include "../common/types.h"
#include <stddef.h>

#define U1C0638_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

struct YsObjU1c0;

// What YsObjU1c0::field_c points to.
struct YsObjU1c0Info {
    u32 vt;          // 0x0
    s32 field_4;     // 0x4
    u32 flags_8;     // 0x8 bit 1 tested by attach
};

// Link in a parent's list of attached children (node at 0x670, next at 0x75c).
struct YsObjU1c0Node {
    u8 pad_0x0[0xec];
    YsObjU1c0Node* next;  // 0xec
};

struct YsObjU1c0List {
    YsObjU1c0Node* head;
    YsObjU1c0Node* tail;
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
    u8 field_14[0x24];                // 0x14 passed to index_pool_free
};
U1C0638_CHECK(YsMassEffectU1c0, type, 0x4);
U1C0638_CHECK(YsMassEffectU1c0, field_8, 0x8);
U1C0638_CHECK(YsMassEffectU1c0, head, 0xc);
U1C0638_CHECK(YsMassEffectU1c0, field_14, 0x14);

struct YsObjU1c0 {
    u32 vt;                       // 0x000 vtable
    u8 pad_0x4[8];
    YsObjU1c0Info* field_c;       // 0x00c
    u8 pad_0x10[0x50];
    f32 field_60;                 // 0x060
    u8 pad_0x64[4];
    f32 field_68;                 // 0x068
    u8 pad_0x6c[4];
    f32 pos[4];                   // 0x070 position (as given to func_0016ace0)
    u8 pad_0x80[0x1c];
    u8 field_9c[0xa4];            // 0x09c passed to ryj__PAX__start
    u8 motion[0x18];              // 0x140 motion sub-object (YS__MOTION__start_2)
    u8 pad_0x158[8];
    u32 flags_160;                // 0x160 bit 0x40 tested by attach
    u8 pad_0x164[0x24b];
    u8 field_3af;                 // 0x3af
    u8 pad_0x3b0[0x190];
    f32 field_540[4];             // 0x540 cleared by attach
    f32 field_550[4];             // 0x550 cleared by attach
    u8 pad_0x560[0x10];
    YsObjU1c0* attach_parent;     // 0x570 object this one is attached to (0 = none)
    u16 attach_arg;               // 0x574 attach argument a
    u16 attach_flags;             // 0x576 attach argument b
    s32 field_578;                // 0x578
    s32 field_57c;                // 0x57c
    s32 field_580;                // 0x580
    s32 field_584;                // 0x584
    u32 flags_588;                // 0x588
    u8 pad_0x58c[4];
    f32 field_590[4];             // 0x590
    f32 field_5a0[4];             // 0x5a0
    u8 pad_0x5b0[0x10];
    f32 field_5c0[4];             // 0x5c0
    u8 pad_0x5d0[0x30];
    u64 flags_600;                // 0x600
    u8 pad_0x608[4];
    s32 field_60c;                // 0x60c
    u8 pad_0x610[0x60];
    YsObjU1c0Node attach_node;    // 0x670 link in the parent's child list
    YsObjU1c0List children;       // 0x760 attached children
    u32 flags_768;                // 0x768
    u8 pad_0x76c[0x8c];
    u32 flags_7f8;                // 0x7f8
    u8 pad_0x7fc[0x10];
    s32 field_80c;                // 0x80c
    u8 pad_0x810[0x1e4];
    YsMassEffectU1c0* mass_effect;          // 0x9f4 YS::MASSEFFECT::MANAGER (MASSOBJ)
    u8 pad_0x9f8[0xb4];
    u32 field_aac;                // 0xaac target object (tornado actions)
    u8 pad_0xab0[8];
    s32 field_ab8;                // 0xab8
};
U1C0638_CHECK(YsObjU1c0, field_c, 0xc);
U1C0638_CHECK(YsObjU1c0, field_60, 0x60);
U1C0638_CHECK(YsObjU1c0, field_68, 0x68);
U1C0638_CHECK(YsObjU1c0, pos, 0x70);
U1C0638_CHECK(YsObjU1c0, field_9c, 0x9c);
U1C0638_CHECK(YsObjU1c0, motion, 0x140);
U1C0638_CHECK(YsObjU1c0, flags_160, 0x160);
U1C0638_CHECK(YsObjU1c0, field_3af, 0x3af);
U1C0638_CHECK(YsObjU1c0, field_540, 0x540);
U1C0638_CHECK(YsObjU1c0, field_550, 0x550);
U1C0638_CHECK(YsObjU1c0, attach_parent, 0x570);
U1C0638_CHECK(YsObjU1c0, attach_arg, 0x574);
U1C0638_CHECK(YsObjU1c0, attach_flags, 0x576);
U1C0638_CHECK(YsObjU1c0, field_578, 0x578);
U1C0638_CHECK(YsObjU1c0, field_57c, 0x57c);
U1C0638_CHECK(YsObjU1c0, field_580, 0x580);
U1C0638_CHECK(YsObjU1c0, field_584, 0x584);
U1C0638_CHECK(YsObjU1c0, flags_588, 0x588);
U1C0638_CHECK(YsObjU1c0, field_590, 0x590);
U1C0638_CHECK(YsObjU1c0, field_5a0, 0x5a0);
U1C0638_CHECK(YsObjU1c0, field_5c0, 0x5c0);
U1C0638_CHECK(YsObjU1c0, flags_600, 0x600);
U1C0638_CHECK(YsObjU1c0, field_60c, 0x60c);
U1C0638_CHECK(YsObjU1c0, attach_node, 0x670);
U1C0638_CHECK(YsObjU1c0, children, 0x760);
U1C0638_CHECK(YsObjU1c0, flags_768, 0x768);
U1C0638_CHECK(YsObjU1c0, flags_7f8, 0x7f8);
U1C0638_CHECK(YsObjU1c0, field_80c, 0x80c);
U1C0638_CHECK(YsObjU1c0, mass_effect, 0x9f4);
U1C0638_CHECK(YsObjU1c0, field_aac, 0xaac);
U1C0638_CHECK(YsObjU1c0, field_ab8, 0xab8);

// Sorted table header used by the sys_table lookups (count at 4, records from 8).
struct SysTableU1c0 {
    u32 field_0;     // 0x0
    s32 count;       // 0x4 number of records
    u8 data[1];      // 0x8 first record (16, 32 or 64 bytes each)
};
U1C0638_CHECK(SysTableU1c0, count, 0x4);
U1C0638_CHECK(SysTableU1c0, data, 0x8);
