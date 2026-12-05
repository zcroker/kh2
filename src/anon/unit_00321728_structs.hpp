// Structs for src/anon/unit_00321728.cpp (raw offsets turned into fields; bytes unchanged).
#ifndef UNIT_00321728_STRUCTS_HPP
#define UNIT_00321728_STRUCTS_HPP
#include "../common/types.h"
#include <stddef.h>

#define CHECK_OFS_321(T, f, o) typedef char check_##T##_##f[(offsetof(T, f) == (o)) ? 1 : -1]
#define CHECK_SIZE_321(T, s) typedef char check_size_##T[(sizeof(T) == (s)) ? 1 : -1]

// Any object with a vtable word at +0 (stored as a plain address).
struct VObj321 {
    u32 vt;
};
// Vtable layout as used here: slot 3 is called on each array element in the destructors.
struct VObjVt321 {
    u32 fn_0;
    u32 fn_4;
    u32 fn_8;
    u32 dtor;
    u32 fn_10;
    u32 fn_14;
};
CHECK_OFS_321(VObjVt321, dtor, 12);
CHECK_OFS_321(VObjVt321, fn_14, 20);

// Allocator object: slot 1 of its vtable frees a block (called as free(alloc, ptr)).
struct AllocVt321 {
    u32 fn_0;
    u32 free;
};
CHECK_OFS_321(AllocVt321, free, 4);

// Object behind the global dk_obj2d_heap: the allocator pointer is at +20.
struct HeapRoot321 {
    u8 pad_0x0[20];
    u32 alloc;
};
CHECK_OFS_321(HeapRoot321, alloc, 20);

// Object with vtable D_003503e0: a sub-object at +2492 (own vtable) and two 12-byte nodes at +2524.
struct Node12_321 {
    u8 data[12];
};
struct Obj3503e0 {
    u32 vt;
    u8 pad_0x4[2488];
    u32 sub_vt;             // +0x9bc, start of the sub-object freed by YS__VOICE__dtor_base
    u8 pad_0x9c0[28];
    Node12_321 nodes[2];    // +0x9dc
};
CHECK_OFS_321(Obj3503e0, sub_vt, 0x9bc);
CHECK_OFS_321(Obj3503e0, nodes, 0x9dc);
CHECK_SIZE_321(Obj3503e0, 0x9f4);

// 436-byte element (final vtable dk_sprite_message_vtable): sub-objects at +12 and +24, a word at +408.
struct Elem436_321 {
    u32 vt;
    u8 pad_0x4[8];
    u8 m0c[12];
    u8 m18[384];
    u32 field_198;
    u8 pad_0x19c[24];
};
CHECK_OFS_321(Elem436_321, m0c, 12);
CHECK_OFS_321(Elem436_321, m18, 24);
CHECK_OFS_321(Elem436_321, field_198, 408);
CHECK_SIZE_321(Elem436_321, 436);

// 408-byte element (vtable dk_sprite_vtable): a word at +12, sub-object at +24.
struct Elem408_321 {
    u32 vt;
    u8 pad_0x4[8];
    u32 field_c;
    u8 pad_0x10[8];
    u8 m18[384];
};
CHECK_OFS_321(Elem408_321, field_c, 12);
CHECK_OFS_321(Elem408_321, m18, 24);
CHECK_SIZE_321(Elem408_321, 408);

// Base of the sa__MUSICAL_* objects (440 bytes): sub-objects at +12 and +24, a word and a byte at +432/+436.
struct MusicalBase321 {
    u32 vt;
    u8 pad_0x4[8];
    u8 m0c[12];
    u8 m18[408];
    s32 field_1b0;
    u8 field_1b4;
    u8 pad_0x1b5[3];
};
CHECK_OFS_321(MusicalBase321, field_1b0, 0x1b0);
CHECK_OFS_321(MusicalBase321, field_1b4, 0x1b4);
CHECK_SIZE_321(MusicalBase321, 440);

// Object with vtable sa_musical_combo_vtable (sa__MUSICAL_COMBO): member arrays from +440, a sub-object at +2560.
struct Musical35e1b8_321 {
    MusicalBase321 base;
    u8 elems_1b8[2120];
    u32 sub_vt_a00;
    u8 pad_0xa04[8];
    u32 field_a0c;
    u8 pad_0xa10[8];
    u8 m_a18[16];
};
CHECK_OFS_321(Musical35e1b8_321, sub_vt_a00, 0xa00);
CHECK_OFS_321(Musical35e1b8_321, field_a0c, 0xa0c);
CHECK_OFS_321(Musical35e1b8_321, m_a18, 0xa18);

// Object with vtable D_0035e238: 3 x 412-byte elements at +440, 4 x 848-byte elements at +1680,
// a sub-object at +5072.
struct Musical35e238_321 {
    MusicalBase321 base;
    u8 elems_1b8[4632];
    u32 sub_vt_13d0;
    u8 pad_0x13d4[8];
    s32 field_13dc;
    u8 pad_0x13e0[8];
    u8 m_13e8[16];
};
CHECK_OFS_321(Musical35e238_321, sub_vt_13d0, 0x13d0);
CHECK_OFS_321(Musical35e238_321, field_13dc, 0x13dc);
CHECK_OFS_321(Musical35e238_321, m_13e8, 0x13e8);

// sa__COUNTDOWN: second vtable word at +416 (secondary base), sub-object at +448.
struct Countdown321 {
    u32 vt;
    u8 pad_0x4[412];
    u32 vt2;
    u8 pad_0x1a4[28];
    u8 m1c0[16];
};
CHECK_OFS_321(Countdown321, vt2, 416);
CHECK_OFS_321(Countdown321, m1c0, 448);

// Intrusive singly linked list header: first and last node.
struct List321 {
    u32 head;
    u32 tail;
};
CHECK_OFS_321(List321, tail, 4);

// 848-byte element (vtable D_0035e280 when built): vtable words of sub-objects at +32, +320, +576.
struct Elem848_321 {
    u32 vt;
    u8 pad_0x4[28];
    u32 sub_vt_20;
    u8 pad_0x24[284];
    u32 sub_vt_140;
    u8 pad_0x144[252];
    u32 sub_vt_240;
    u8 pad_0x244[268];
};
CHECK_OFS_321(Elem848_321, sub_vt_20, 32);
CHECK_OFS_321(Elem848_321, sub_vt_140, 320);
CHECK_OFS_321(Elem848_321, sub_vt_240, 576);
CHECK_SIZE_321(Elem848_321, 848);

#endif
