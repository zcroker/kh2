// Layouts seen by the linkonce copies in unit_0031e268.cpp. Names are by offset or by clear use only;
// vtable words are written as u32 like the original code.
#ifndef UNIT_0031E268_STRUCTS_HPP
#define UNIT_0031E268_STRUCTS_HPP
#include "../common/types.h"
#include <stddef.h>

#define U31E268_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]
#define U31E268_SIZE(T, n) typedef char check_size_##T[(sizeof(T) == (n)) ? 1 : -1]

// One 12-byte entry of the array torn down with YS__SINGLETON_SE__dtor (back to front).
struct SeNode12 {
    u32 w[3];
};
U31E268_SIZE(SeNode12, 12);

// Object torn down by the big_obj_dtor family (copies of 0x00319fb0 and its derived destructors):
// vtable at 0, a YS::VOICE member at 0x9bc, two SeNode12 at 0x9dc, the OBJ_ATTACK slots at 0xa08,
// the member cleared by YS__ATTACK_CHECK__dtor at 0xa50 and a YS::VOICE_IOP member at 0xb08.
struct SeOwner {
    u32 vt;
    u8 pad_4[0x9bc - 0x4];
    u32 voice_vt;              // vtable word of the YS::VOICE member at 0x9bc
    u8 pad_9c0[0x9dc - 0x9c0];
    SeNode12 se_nodes[2];
    u8 pad_9f4[0xa08 - 0x9f4];
    u32 attack_slots;          // first word of the YS::OBJ_ATTACK slot array (array8_free_slots)
    u8 pad_a0c[0xa50 - 0xa0c];
    u32 field_a50;
    u8 pad_a54[0xb08 - 0xa54];
    u32 voice_iop_vt;          // vtable word of the member at 0xb08
};
U31E268_CHECK(SeOwner, voice_vt, 0x9bc);
U31E268_CHECK(SeOwner, se_nodes, 0x9dc);
U31E268_CHECK(SeOwner, attack_slots, 0xa08);
U31E268_CHECK(SeOwner, field_a50, 0xa50);
U31E268_CHECK(SeOwner, voice_iop_vt, 0xb08);

// Head of an intrusive singly linked list: first and last node (as u32 addresses).
struct ListHead {
    u32 first;
    u32 last;
};
U31E268_SIZE(ListHead, 8);

// Nodes of those lists; only the link word is known.
struct LinkNode28 {
    u8 pad_0[0x28];
    u32 next;
};
U31E268_CHECK(LinkNode28, next, 0x28);
struct LinkNode3c {
    u8 pad_0[0x3c];
    u32 next;
};
U31E268_CHECK(LinkNode3c, next, 0x3c);
struct LinkNodeC0 {
    u8 pad_0[0xc0];
    u32 next;
};
U31E268_CHECK(LinkNodeC0, next, 0xc0);

// Object whose flag word at 0x10c gets bits set/cleared (copies of 0x0010f908 and a wrapper).
struct Flags10cObj {
    u8 pad_0[0x10c];
    u32 flags;
};
U31E268_CHECK(Flags10cObj, flags, 0x10c);

// Object read by the copy of 0x00105868.
struct Word_a00Obj {
    u8 pad_0[0xa00];
    s32 field_a00;
};
U31E268_CHECK(Word_a00Obj, field_a00, 0xa00);

// Object torn down by big_obj_dtor_b: vtable at 0, sub-objects at 0x1e4/0x350/0x4b0 (func_00239870),
// a YI::SEQUENCE member at 0x84 and an array of 344-byte objects with vtables from 0x608 to 0xb68.
struct Win590 {
    u32 vt;
    u8 pad_4[0x84 - 0x4];
    u32 seq_vt;                // vtable word of the YI::SEQUENCE member at 0x84
    u8 pad_88[0x1e4 - 0x88];
    u8 m1e4[0x350 - 0x1e4];
    u8 m350[0x4b0 - 0x350];
    u8 m4b0[0x608 - 0x4b0];
    u8 items[4][344];
};
U31E268_CHECK(Win590, seq_vt, 0x84);
U31E268_CHECK(Win590, m1e4, 0x1e4);
U31E268_CHECK(Win590, m350, 0x350);
U31E268_CHECK(Win590, m4b0, 0x4b0);
U31E268_CHECK(Win590, items, 0x608);
U31E268_SIZE(Win590, 0xb68);

// Objects seen only through their first word.
struct VtWord {
    u32 vt;
};
struct S32Word {
    s32 field_0;
};
struct U32Word {
    u32 field_0;
};

// Tutorial widget: its list link (passed to isClose/unlink) is at 0x24.
struct TutorialWidgetObj {
    u32 vt;
    u8 pad_4[0x24 - 0x4];
    u8 m24[4];
};
U31E268_CHECK(TutorialWidgetObj, m24, 0x24);

// Win590 extended with a second array of 344-byte objects (torn down by YS__TUTORIAL_PAUSE__dtor_delete).
struct Win398Inner {
    Win590 base;
    u8 pad_b68[0xb78 - 0xb68];
    u8 mb78[0xcd0 - 0xb78];    // released with func_00239870
    u8 items2[4][344];
};
U31E268_CHECK(Win398Inner, mb78, 0xb78);
U31E268_CHECK(Win398Inner, items2, 0xcd0);
U31E268_SIZE(Win398Inner, 0x1230);

// Object deleted by YS__TUTORIAL_PAUSE__dtor_delete: vtables at 0 and 0x24, a Win398Inner at 0x50.
struct Obj398 {
    u32 vt;
    u8 pad_4[0x24 - 0x4];
    u32 vt_24;
    u8 pad_28[0x50 - 0x28];
    Win398Inner inner;
};
U31E268_CHECK(Obj398, vt_24, 0x24);
U31E268_CHECK(Obj398, inner, 0x50);

#endif
