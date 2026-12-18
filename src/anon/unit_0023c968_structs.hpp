/*
 * 2D menu layouts (YI::LAYOUT) and pad vibration (YI::VIBRATION). U23C968_Layout is the layout
 * with its table of placed sequences; each U23C968_SeqRec says which sequence, its start time and
 * its screen position. U23C968_AnimRec is an animation group record and U23C968_VObj the vibration
 * object. Used by unit_0023c968.cpp and unit_0023bc58.cpp.
 */
// Struct layouts used by src/anon/unit_0023c968.cpp (YI::LAYOUT, YI::VIBRATION).
#ifndef UNIT_0023C968_STRUCTS_HPP
#define UNIT_0023C968_STRUCTS_HPP

#include "../common/types.h"
#include <stddef.h>

#define U23C968_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// 24-byte record of YI::LAYOUT.seq_tab: one sequence placed by the layout.
struct U23C968_SeqRec {
    s32 id;                 // 0x00
    u32 seq_index;          // 0x04 index into the 344-byte sequence array
    u32 field_8;            // 0x08 passed with the sequence to func_00239d30
    s32 start;              // 0x0c start time (compared with the layout time)
    s32 x;                  // 0x10 screen x of the placed sequence
    s32 y;                  // 0x14 screen y of the placed sequence
};
U23C968_CHECK(U23C968_SeqRec, seq_index, 0x4);
U23C968_CHECK(U23C968_SeqRec, start, 0xc);
typedef char check_size_U23C968_SeqRec[(sizeof(U23C968_SeqRec) == 24) ? 1 : -1];

// 20-byte record of YI::LAYOUT.anim_tab: a range of seq_tab records.
struct U23C968_AnimRec {
    u16 first;              // 0x00 first seq_tab record
    u16 count;              // 0x02 number of records
    u32 field_4;            // 0x04
    u32 field_8[3];         // 0x08 indexed by yi_layout_get_anim_field
};
U23C968_CHECK(U23C968_AnimRec, count, 0x2);
U23C968_CHECK(U23C968_AnimRec, field_8, 0x8);
typedef char check_size_U23C968_AnimRec[(sizeof(U23C968_AnimRec) == 20) ? 1 : -1];

// YI::LAYOUT (only the fields used in this unit).
struct U23C968_Layout {
    u8 pad_0[0x10];
    u32 seq_tab;            // 0x10 U23C968_SeqRec[]
    u32 anim_tab;           // 0x14 U23C968_AnimRec[]
    u8 pad_18[0x2c - 0x18];
    u32 sequences;          // 0x2c new[] array of 344-byte YiSequence objects (GetLoopMode), destructed by the dtor
    u32 sequences_2;        // 0x30 second new[] YiSequence array
    u8 pad_34[0x38 - 0x34];
    s32 state;              // 0x38 2 and 3 = playing
    u8 pad_3c[0x40 - 0x3c];
    s32 field_40;           // 0x40
    u8 pad_44[0x48 - 0x44];
    f32 frame_scale;           // 0x48 frame scale (layout_get_all_frame_scaled)
    u32 anim_index;         // 0x4c selects anim_tab[]
    u8 field_50;            // 0x50
    u8 pad_51[0x54 - 0x51];
    s32 x;                  // 0x54 layout screen x offset
    s32 y;                  // 0x58 layout screen y offset
};
U23C968_CHECK(U23C968_Layout, seq_tab, 0x10);
U23C968_CHECK(U23C968_Layout, anim_tab, 0x14);
U23C968_CHECK(U23C968_Layout, sequences, 0x2c);
U23C968_CHECK(U23C968_Layout, sequences_2, 0x30);
U23C968_CHECK(U23C968_Layout, state, 0x38);
U23C968_CHECK(U23C968_Layout, field_40, 0x40);
U23C968_CHECK(U23C968_Layout, frame_scale, 0x48);
U23C968_CHECK(U23C968_Layout, field_50, 0x50);
U23C968_CHECK(U23C968_Layout, anim_index, 0x4c);
U23C968_CHECK(U23C968_Layout, x, 0x54);
U23C968_CHECK(U23C968_Layout, y, 0x58);

// Any object seen only through its vtable word.
struct U23C968_VObj {
    u32 vt;                 // 0x0 vtable word, the only field read
};

#endif
