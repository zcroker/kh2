#ifndef UNIT_001B87A0_OBJ_H
#define UNIT_001B87A0_OBJ_H
// Fields of a YS::OBJ (any object on the D_01d48da0 list) as used in unit_001b87a0.cpp.
// Only the fields this unit touches are named; the rest is padding.
#include "../common/types.h"
#include <stddef.h>

#define U1B87A0_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

struct U1b87a0Obj {
    u8* vt;                   // 0x000 vtable (slot 40 finalizer, slot 60 priority, slot 64 can-control check)
    u8 pad_0x4[0x104];
    u32 flags_108;            // 0x108 bit 0x80000 = skip finalizer
    u32 flags_10c;            // 0x10c bit 0x80 = hidden, bit 0x200000 = no control
    u8 pad_0x110[0x50];
    u32 flags_160;            // 0x160
    u8 pad_0x164[0x3ac];
    u32 clsn;                 // 0x510 YS::OBJCLSN, passed to YS__OBJCLSN__set
    u8 pad_0x514[4];
    u8 stop_518[0x58];        // 0x518 YS::STOP part (YS__STOP__exec)
    U1b87a0Obj* parent;       // 0x570 attached-to object (when func_001c0cd8 is true)
    u8 pad_0x574[0x14];
    u32 flags_588;            // 0x588 bit 0x20 = skip in Hide/Show
    u8 pad_0x58c[0xe4];
    u32 field_670;            // 0x670 draw if non-zero
    u8 pad_0x674[0x184];
    u32 flags_7f8;            // 0x7f8 bit 0x800 = executed this frame
    u8 pad_0x7fc[4];
    s32 field_800;            // 0x800 start of the YS::OBJOCC part
    u8 pad_0x804[0x28];
    f32 field_82c;            // 0x82c
    u8 pad_0x830[0x84];
    U1b87a0Obj* next;         // 0x8b4 next object in the list
    U1b87a0Obj* exec_next;    // 0x8b8 next object in the executed list (D_01d48db0)
    u8 pad_0x8bc[0x14];
    f32 field_8d0;            // 0x8d0
    u8 pad_0x8d4[0x27c];
    s32 field_b50;            // 0xb50
    u8 pad_0xb54[0x1c];
    s32 field_b70;            // 0xb70
};
U1B87A0_CHECK(U1b87a0Obj, flags_108, 0x108);
U1B87A0_CHECK(U1b87a0Obj, flags_10c, 0x10c);
U1B87A0_CHECK(U1b87a0Obj, flags_160, 0x160);
U1B87A0_CHECK(U1b87a0Obj, clsn, 0x510);
U1B87A0_CHECK(U1b87a0Obj, parent, 0x570);
U1B87A0_CHECK(U1b87a0Obj, flags_588, 0x588);
U1B87A0_CHECK(U1b87a0Obj, field_670, 0x670);
U1B87A0_CHECK(U1b87a0Obj, flags_7f8, 0x7f8);
U1B87A0_CHECK(U1b87a0Obj, field_800, 0x800);
U1B87A0_CHECK(U1b87a0Obj, stop_518, 0x518);
U1B87A0_CHECK(U1b87a0Obj, field_82c, 0x82c);
U1B87A0_CHECK(U1b87a0Obj, next, 0x8b4);
U1B87A0_CHECK(U1b87a0Obj, exec_next, 0x8b8);
U1B87A0_CHECK(U1b87a0Obj, field_8d0, 0x8d0);
U1B87A0_CHECK(U1b87a0Obj, field_b50, 0xb50);
U1B87A0_CHECK(U1b87a0Obj, field_b70, 0xb70);

// YS::WORLDFLAG record passed to YS__WORLDFLAG__exec.
struct U1b87a0WorldFlag {
    u8 pad_0x0[0xc];
    s32 code_ofs;             // 0x0c offset of its code from progress_wldf (0 = none)
};
U1B87A0_CHECK(U1b87a0WorldFlag, code_ofs, 0xc);

// Item table entry (YS__ITEM_TABLE__Get).
struct U1b87a0ItemEntry {
    u8 pad_0x0[0x8];
    u16 message_id;           // 0x08 passed to func_00192048 (message lookup)
    u8 pad_0xa[0x6];
    u16 command_id;           // 0x10 passed to YS__COMMAND_ELEM__Get
};
U1B87A0_CHECK(U1b87a0ItemEntry, message_id, 0x8);
U1B87A0_CHECK(U1b87a0ItemEntry, command_id, 0x10);

// YS::COMMAND_ELEM (YS__COMMAND_ELEM__Get).
struct U1b87a0CommandElem {
    u16 field_0;              // 0x00
    u16 field_2;              // 0x02 another element id (followed while it differs from field_0)
    u8 pad_0x4[8];
    u32 flags_c;              // 0x0c use-restriction bits tested by YS__COMMAND_ELEM__can_use
    u8 pad_0x10[0x1c];
    u16 bits_2c;              // 0x2c bit set tested by func_001b91d0
};
U1B87A0_CHECK(U1b87a0CommandElem, field_2, 0x2);
U1B87A0_CHECK(U1b87a0CommandElem, flags_c, 0xc);
U1B87A0_CHECK(U1b87a0CommandElem, bits_2c, 0x2c);

// Task made by func_00102c18.
struct U1b87a0Task {
    u8 pad_0x0[0x30];
    u32 finalizer;            // 0x30 address of the finalizer function
};
U1B87A0_CHECK(U1b87a0Task, finalizer, 0x30);

// Record read by func_001b8fd8 (s8 at 0x6; -1 and 4 give 0).
struct U1b87a0Rec8fd8 {
    u8 pad_0x0[6];
    s8 field_6;               // 0x06
};
U1B87A0_CHECK(U1b87a0Rec8fd8, field_6, 0x6);

// Record read by halfword_table_3948: field_26 indexes a halfword table at save_data + 0x3948.
struct U1b87a0Rec90a8 {
    u8 pad_0x0[0x26];
    u16 field_26;             // 0x26
};
U1B87A0_CHECK(U1b87a0Rec90a8, field_26, 0x26);

#endif
