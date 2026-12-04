#pragma once
// Data layouts used by src/anon/unit_00288b00.cpp (Tz::Select, Tz::LaySeq, Tz::LaySeqMess and
// helpers). Field names follow their use in that file; unknown uses keep field_<hex offset>.

#include "../common/types.h"
#include <stddef.h>

// One 8-byte entry of the two per-item tables of a Select (returned by lookup_by_index_align).
struct SelectSeqEntry {
    s16 field_0;
    s16 field_2;
    s16 field_4;
    s16 field_6;
};

// Sprite object kept in Select::items (a dk::Sprite or subclass).
struct SelectItemSprite {
    u8 pad_0[0x12c];
    u32 field_12c;  // read at (sub-object at +0x18) + 0x114
    u8 pad_130[0x54];
    s32 field_184;  // compared with the anim set through func_00138c10
    s32 field_188;
    u8 pad_18c[8];
    u8 field_194;
    u8 pad_195[3];
};

// Full data layout of Tz::Select (the class in ../tozawa/select.hpp has no data members).
struct SelectData {
    s16 current;          // 0x00
    s16 field_2;          // 0x02
    s16 itemMax;          // 0x04
    u16 field_6;          // 0x06
    u16 field_8;          // 0x08
    u16 field_a;          // 0x0a
    u16 field_c;          // 0x0c
    s16 fadeCount;        // 0x0e (isFadeOut: > 0)
    u8 pad_10[2];         // 0x10
    s16 selectTop;        // 0x12
    s16 field_14;         // 0x14
    s16 selectMax;        // 0x16
    s16 field_18;         // 0x18
    s16 field_1a;         // 0x1a
    u16 field_1c;         // 0x1c
    u8 pad_1e[2];         // 0x1e
    u32 selectDisable;    // 0x20 (bit mask)
    u8 selectorLoop;      // 0x24
    u8 field_25;          // 0x25
    u8 mode2D;            // 0x26 (Set2DMode)
    u8 pageMode;          // 0x27 (SetPageMode)
    u8** items;           // 0x28
    u32 seqTableOther;    // 0x2c (SelectSeqEntry[n], Alloc'ed)
    u32 seqTableSelf;     // 0x30 (SelectSeqEntry[n], Alloc'ed)
    u32 enableButton;     // 0x34 (button flags)
};

// Tz::LaySeq (a dk::Sprite subclass).
struct LaySeqData {
    u8 pad_0[0x18c];
    u32 field_18c;        // 0x18c
    u32 field_190;        // 0x190 (sequence from YI__LAYOUT__SearchSequence)
    u8 pad_194[4];
    u32 layout;           // 0x198 (handle given to func_0023f1b0)
    u8 pad_19c[4];
    s16 seqNum[3];        // 0x1a0 (SetSeqNum)
    s16 layNum[3];        // 0x1a6 (SetLayNum)
    s16 field_1ac;        // 0x1ac (last value of the layout's field_4c)
};

// Tz::LaySeqMess (a dk::SpriteMessage subclass).
struct LaySeqMessData {
    u8 pad_0[0x1b4];
    u32 layout;           // 0x1b4
    u8 pad_1b8[4];
    s16 field_1bc[3];     // 0x1bc
    s16 field_1c2[3];     // 0x1c2
    s16 field_1c8;        // 0x1c8
};

// Object returned by func_0023f1b0 (layout).
struct LayoutData4c {
    u8 pad_0[0x4c];
    s32 field_4c;
};

// Tz::LayFile-based object with two words cleared after Init.
struct LayFileData {
    u8 pad_0[0x1c];
    u32 field_1c;
    u32 field_20;
};

// Entry returned by bar_find_nth.
struct BarEntry {
    u8 pad_0[8];
    u32 field_8;
};

// Any object whose first word is a vtable of function words.
struct VCallObj {
    u32* vt;
};

#define U288B00_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]
U288B00_CHECK(SelectItemSprite, field_12c, 0x12c);
U288B00_CHECK(SelectItemSprite, field_184, 0x184);
U288B00_CHECK(SelectItemSprite, field_194, 0x194);
U288B00_CHECK(SelectData, fadeCount, 0x0e);
U288B00_CHECK(SelectData, selectTop, 0x12);
U288B00_CHECK(SelectData, field_1c, 0x1c);
U288B00_CHECK(SelectData, selectDisable, 0x20);
U288B00_CHECK(SelectData, items, 0x28);
U288B00_CHECK(SelectData, enableButton, 0x34);
U288B00_CHECK(LaySeqData, field_18c, 0x18c);
U288B00_CHECK(LaySeqData, layout, 0x198);
U288B00_CHECK(LaySeqData, seqNum, 0x1a0);
U288B00_CHECK(LaySeqData, layNum, 0x1a6);
U288B00_CHECK(LaySeqData, field_1ac, 0x1ac);
U288B00_CHECK(LaySeqMessData, layout, 0x1b4);
U288B00_CHECK(LaySeqMessData, field_1bc, 0x1bc);
U288B00_CHECK(LaySeqMessData, field_1c2, 0x1c2);
U288B00_CHECK(LaySeqMessData, field_1c8, 0x1c8);
U288B00_CHECK(LayoutData4c, field_4c, 0x4c);
U288B00_CHECK(LayFileData, field_20, 0x20);
