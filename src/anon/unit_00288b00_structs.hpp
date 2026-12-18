/*
 * System overview (header): Data layouts used by src/anon/unit_00288b00.cpp (Tz::Select,
 *   Tz::LaySeq, Tz::LaySeqMess and helpers). Field names follow their use in that file; unknown
 *   uses keep field_<hex offset>.
 * Used by: src/anon/unit_00288b00.cpp.
 * Types: SelectSeqEntry, SelectData, LaySeqMessData, LayoutData4c, LayFileData, VCallObj.
 */
#pragma once
// Data layouts used by src/anon/unit_00288b00.cpp (Tz::Select, Tz::LaySeq, Tz::LaySeqMess and
// helpers). Field names follow their use in that file; unknown uses keep field_<hex offset>.

#include "../common/types.h"
#include "../common/bar_entry.h"
#include <stddef.h>
#include "../harata/libdk/sprite_obj.h"
#include "../tozawa/layseq_obj.h"

// One 8-byte entry of the two per-item tables of a Select (returned by lookup_by_index_align).
struct SelectSeqEntry {
    s16 field_0;
    s16 field_2;
    s16 field_4;
    s16 field_6;
};

// Full data layout of Tz::Select (the class in ../tozawa/select.hpp has no data members).
struct SelectData {
    s16 current;          // 0x00 index of the selected item
    s16 field_2;          // 0x02
    s16 itemMax;          // 0x04 number of items
    u16 field_6;          // 0x06
    u16 field_8;          // 0x08
    u16 field_a;          // 0x0a
    u16 field_c;          // 0x0c
    s16 fadeCount;        // 0x0e (isFadeOut: > 0)
    u8 pad_10[2];         // 0x10
    s16 selectTop;        // 0x12 index of the first visible item (scroll position)
    s16 field_14;         // 0x14
    s16 selectMax;        // 0x16 number of visible items per page
    s16 field_18;         // 0x18
    s16 field_1a;         // 0x1a
    u16 field_1c;         // 0x1c
    u8 pad_1e[2];         // 0x1e
    u32 selectDisable;    // 0x20 (bit mask)
    u8 selectorLoop;      // 0x24 nonzero = the cursor wraps around at the ends
    u8 field_25;          // 0x25
    u8 mode2D;            // 0x26 (Set2DMode)
    u8 pageMode;          // 0x27 (SetPageMode)
    u8** items;           // 0x28 item sprite pointers (itemMax entries)
    u32 seqTableOther;    // 0x2c (SelectSeqEntry[n], Alloc'ed)
    u32 seqTableSelf;     // 0x30 (SelectSeqEntry[n], Alloc'ed)
    u32 enableButton;     // 0x34 (button flags)
};

// Tz::LaySeq: TzLaySeq in ../tozawa/layseq_obj.h.

// Tz::LaySeqMess (a dk::SpriteMessage subclass).
struct LaySeqMessData {
    u8 pad_0[0x1b4];
    u32 layout;           // 0x1b4 layout object the message sprite is placed in
    u8 pad_1b8[4];
    s16 field_1bc[3];     // 0x1bc
    s16 field_1c2[3];     // 0x1c2
    s16 field_1c8;        // 0x1c8
};

// Object returned by func_0023f1b0 (layout).
struct LayoutData4c {
    u8 pad_0[0x4c];
    s32 cur_seq;  // current sequence index of the layout
};

// Tz::LayFile-based object with two words cleared after Init.
struct LayFileData {
    u8 pad_0[0x1c];
    u32 field_1c;
    u32 field_20;
};

// Any object whose first word is a vtable of function words.
struct VCallObj {
    u32* vt;  // vtable (array of function addresses)
};

#define U288B00_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]
U288B00_CHECK(SelectData, fadeCount, 0x0e);
U288B00_CHECK(SelectData, selectTop, 0x12);
U288B00_CHECK(SelectData, field_1c, 0x1c);
U288B00_CHECK(SelectData, selectDisable, 0x20);
U288B00_CHECK(SelectData, items, 0x28);
U288B00_CHECK(SelectData, enableButton, 0x34);
U288B00_CHECK(LaySeqMessData, layout, 0x1b4);
U288B00_CHECK(LaySeqMessData, field_1bc, 0x1bc);
U288B00_CHECK(LaySeqMessData, field_1c2, 0x1c2);
U288B00_CHECK(LaySeqMessData, field_1c8, 0x1c8);
U288B00_CHECK(LayoutData4c, cur_seq, 0x4c);
U288B00_CHECK(LayFileData, field_20, 0x20);
