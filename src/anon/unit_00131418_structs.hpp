/*
 * System overview (header): Struct layouts used by src/anon/unit_00131418.cpp (kn:: animation
 *   works, chunks, Vif1 packet buffer).
 * Used by: src/anon/unit_00131418.cpp.
 * Types: U131418_VObj, U131418_Chunk, U131418_AnimationWork, U131418_TEXAnmWork,
 *   U131418_TexAnmData, U131418_UVScrollWork, U131418_Vif1PacketBuffer, U131418_DmaTag,
 *   U131418_GsReg, U131418_MotionRawData, U131418_MotionRAW, U131418_ChunkNode and 1 more.
 */
// Struct layouts used by src/anon/unit_00131418.cpp (kn:: animation works, chunks, Vif1 packet buffer).
#ifndef UNIT_00131418_STRUCTS_HPP
#define UNIT_00131418_STRUCTS_HPP

#include "../common/types.h"
#include <stddef.h>

#define U131418_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]
#define U131418_SIZE(T, n) typedef char check_size_##T[(sizeof(T) == (n)) ? 1 : -1]

// Any kn:: object: the first word is the vtable pointer.
struct U131418_VObj {
    u32 vtbl;  // vtable pointer
};

// kn::Chunk header (getTag reads +0, getSize reads +4).
struct U131418_Chunk {
    u32 tag;  // chunk tag (getTag)
    u32 size;  // chunk size in bytes (getSize)
};
U131418_CHECK(U131418_Chunk, size, 0x4);

// kn::AnimationWork (base of TEXAnmWork and UVScrollWork).
struct U131418_AnimationWork {
    u32 vtbl;                       // 0x00 vtable pointer
    u32 owner;                      // 0x04 compared with the owner argument of getActiveTEXAnmWork
    u32 type;                       // 0x08 getType: 1 = TEXAnmWork, 2 = UVScrollWork
    u32 field_c;                    // 0x0c
    u32 chunk;                      // 0x10 passed to kn::Chunk::getData
    u32 flags;                      // 0x14 work state bits
    f32 ratio;                      // 0x18 setRatio
    U131418_AnimationWork* next;    // 0x1c list link
    s32 field_20;                   // 0x20
};
U131418_CHECK(U131418_AnimationWork, owner, 0x4);
U131418_CHECK(U131418_AnimationWork, type, 0x8);
U131418_CHECK(U131418_AnimationWork, chunk, 0x10);
U131418_CHECK(U131418_AnimationWork, flags, 0x14);
U131418_CHECK(U131418_AnimationWork, ratio, 0x18);
U131418_CHECK(U131418_AnimationWork, next, 0x1c);
U131418_CHECK(U131418_AnimationWork, field_20, 0x20);

// kn::TEXAnmWork: four 144-byte members at +0x30, then the tail fields.
struct U131418_TEXAnmWork {
    U131418_AnimationWork base;     // 0x000 kn::AnimationWork head
    u8 pad_24[0x30 - 0x24];
    u8 members[4][144];             // 0x030 four texture animation members (member_index selects one)
    u32 member_index;               // 0x270 selects members[]
    u8* default_seq;                // 0x274 set by setDefaultSequence
    u32 field_278;                  // 0x278
    s32 busy;                  // 0x27c nonzero = busy (isBusy)
};
U131418_CHECK(U131418_TEXAnmWork, members, 0x30);
U131418_CHECK(U131418_TEXAnmWork, member_index, 0x270);
U131418_CHECK(U131418_TEXAnmWork, default_seq, 0x274);
U131418_CHECK(U131418_TEXAnmWork, field_278, 0x278);
U131418_CHECK(U131418_TEXAnmWork, busy, 0x27c);
U131418_SIZE(U131418_TEXAnmWork, 0x280);

// Chunk data of a TEXAnmWork (what kn__TEXAnmWork__getChunkData returns).
struct U131418_TexAnmData {
    u16 field_0;                    // 0x00
    u16 id;                         // 0x02 compared with the id in getActiveTEXAnmWork
    u8 pad_4[0x10 - 0x4];
    u16 field_10;                   // 0x10
    u16 field_12;                   // 0x12
    u16 field_14;                   // 0x14
    u16 field_16;                   // 0x16
    s32 field_18;                   // 0x18
    s32 seq_tab;                    // 0x1c offset of the sequence offset table
    u32 field_20;                   // 0x20
    u32 field_24;                   // 0x24
};
U131418_CHECK(U131418_TexAnmData, id, 0x2);
U131418_CHECK(U131418_TexAnmData, field_10, 0x10);
U131418_CHECK(U131418_TexAnmData, field_16, 0x16);
U131418_CHECK(U131418_TexAnmData, seq_tab, 0x1c);
U131418_CHECK(U131418_TexAnmData, field_24, 0x24);

// kn::UVScrollWork.
struct U131418_UVScrollWork {
    U131418_AnimationWork base;     // 0x00 kn::AnimationWork head
    u32 field_24;                   // 0x24
    u32 field_28;                   // 0x28
};
U131418_CHECK(U131418_UVScrollWork, field_24, 0x24);
U131418_CHECK(U131418_UVScrollWork, field_28, 0x28);

// kn::Vif1PacketBuffer: double buffer, buf_sel picks buf0 or buf1.
struct U131418_Vif1PacketBuffer {
    u8 buf_sel;                     // 0x00 0 = buf0, 1 = buf1 is the current buffer
    u8 pad_1[3];
    u32 field_4;                    // 0x04
    u32 buf0;                       // 0x08 address of the first packet buffer
    u32 buf1;                       // 0x0c address of the second packet buffer
    u32 buf_size;                   // 0x10 size of one buffer
    u32 field_14;                   // 0x14
    u32 cur;                        // 0x18 write pointer (getCurrent)
    u32 saved;                      // 0x1c saved write pointer
    u32 top;                        // 0x20 open GS register packet
};
U131418_CHECK(U131418_Vif1PacketBuffer, field_4, 0x4);
U131418_CHECK(U131418_Vif1PacketBuffer, buf0, 0x8);
U131418_CHECK(U131418_Vif1PacketBuffer, buf1, 0xc);
U131418_CHECK(U131418_Vif1PacketBuffer, buf_size, 0x10);
U131418_CHECK(U131418_Vif1PacketBuffer, field_14, 0x14);
U131418_CHECK(U131418_Vif1PacketBuffer, cur, 0x18);
U131418_CHECK(U131418_Vif1PacketBuffer, saved, 0x1c);
U131418_CHECK(U131418_Vif1PacketBuffer, top, 0x20);
U131418_SIZE(U131418_Vif1PacketBuffer, 0x24);

// One 16-byte DMA tag with two VIF codes.
struct U131418_DmaTag {
    u16 qwc;                        // 0x0 quadword count of the transfer
    u8 field_2;                     // 0x2
    u8 id;                          // 0x3 tag id bits
    u32 addr;                       // 0x4 DMA address
    u32 vif0;                       // 0x8 first VIF code
    u32 vif1;                       // 0xc second VIF code
};
U131418_CHECK(U131418_DmaTag, id, 0x3);
U131418_CHECK(U131418_DmaTag, addr, 0x4);
U131418_CHECK(U131418_DmaTag, vif1, 0xc);
U131418_SIZE(U131418_DmaTag, 0x10);

// GS register write (data, register number).
struct U131418_GsReg {
    u64 data;  // value written to the register
    u64 reg;  // GS register number
};
U131418_CHECK(U131418_GsReg, reg, 0x8);
// kn::MotionRAW: +4 points at its motion data.
struct U131418_MotionRawData {
    u8 pad_0[0x10];
    s32 matrix_count;               // 0x10 matrices per frame
    u8 pad_14[0x28 - 0x14];
    s32 matrix_off;                 // 0x28 offset of the per-frame matrices (64 bytes each)
    s32 position_off;               // 0x2c offset of the position matrices, 0 = none
};
U131418_CHECK(U131418_MotionRawData, matrix_count, 0x10);
U131418_CHECK(U131418_MotionRawData, matrix_off, 0x28);
U131418_CHECK(U131418_MotionRawData, position_off, 0x2c);
struct U131418_MotionRAW {
    u32 vtbl;  // vtable pointer
    U131418_MotionRawData* data;    // 0x4 motion data (frame matrices)
};
U131418_CHECK(U131418_MotionRAW, data, 0x4);

// Relocatable chunk tree node (chunk_tree_rebase, entry_ptr_from_header).
// type -1: count at +4, child offsets from +8. type 0: table of 144-byte entries.
struct U131418_ChunkNode {
    s16 type;                       // 0x00 -1 = group, 0 = table
    u16 field_2;                    // 0x02
    s32 count;                      // 0x04 group: child count; table: entry index
    s32 field_8;                    // 0x08 group: first child offset; table: last entry index
    u8 pad_c[0x14 - 0xc];
    s32 entries;                    // 0x14 table: offset of the 144-byte entries
    u8 pad_18[0x20 - 0x18];
    s32 field_20;                   // 0x20 table: offset added in entry_ptr_from_header
};
U131418_CHECK(U131418_ChunkNode, count, 0x4);
U131418_CHECK(U131418_ChunkNode, field_8, 0x8);
U131418_CHECK(U131418_ChunkNode, entries, 0x14);
U131418_CHECK(U131418_ChunkNode, field_20, 0x20);

// 144-byte entry of a type-0 chunk node; ptr at +116 is rebased.
struct U131418_ChunkEntry {
    u8 pad_0[0x74];
    u32 ptr;                        // 0x74 pointer stored as an offset, rebased on load
    u8 pad_78[0x90 - 0x78];
};
U131418_CHECK(U131418_ChunkEntry, ptr, 0x74);
U131418_SIZE(U131418_ChunkEntry, 0x90);

#endif
