/*
 * System overview (header): Structs for src/anon/unit_001d9d00.cpp (YS::JIGSAWPIECE, YS::CROWDOBJ
 *   and helpers).
 * Used by: src/anon/unit_001d9d00.cpp.
 * Types: YsJigsawPiece1d9, YsCrowdObj1d9, IndexPool1d9, YsZoneCylinder1d9, YsJigsawEntry1d9,
 *   YsJigsawTable1d9, YsZoneRot1d9, YsZone1d9.
 */
// Structs for src/anon/unit_001d9d00.cpp (YS::JIGSAWPIECE, YS::CROWDOBJ and helpers).
#ifndef UNIT_001D9D00_STRUCTS_HPP
#define UNIT_001D9D00_STRUCTS_HPP

#include "../common/types.h"
#include <stddef.h>

#define U1D9D00_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// YS::JIGSAWPIECE (built on YS::STDOBJ).
struct YsJigsawPiece1d9 {
    u8* vtbl;                    // 0x000 vtable (slot +0x20 called after start)
    u8 pad_0x4[0x9f4 - 0x4];
    u32 effect;                  // 0x9f4 handle from YS::OBJ::start_pax, killed with ryj::EFFECT::fadeout_kill
    u32 jigsaw_entry;            // 0x9f8 entry from YS::JIGSAW::GetTable (u16 at +2 read)
};
U1D9D00_CHECK(YsJigsawPiece1d9, vtbl, 0x0);
U1D9D00_CHECK(YsJigsawPiece1d9, effect, 0x9f4);
U1D9D00_CHECK(YsJigsawPiece1d9, jigsaw_entry, 0x9f8);

// YS::CROWDOBJ (allocated with size 0xa00).
struct YsCrowdObj1d9 {
    u8* vtbl;                    // 0x000 vtable (slot +0x20 called when child_count reaches 0)
    u8 pad_0x4[0x8 - 0x4];
    u32 id;                      // 0x008 compared in YS::CROWDOBJ::Search
    u8 pad_0xc[0x588 - 0xc];
    u32 flags_588;               // 0x588 bit 0x10000000 = is a crowd object
    u8 pad_0x58c[0x9f8 - 0x58c];
    s32 child_count;             // 0x9f8 inc_child / dec_child
    u8 pad_0x9fc[0xa00 - 0x9fc];
};
U1D9D00_CHECK(YsCrowdObj1d9, vtbl, 0x0);
U1D9D00_CHECK(YsCrowdObj1d9, id, 0x8);
U1D9D00_CHECK(YsCrowdObj1d9, flags_588, 0x588);
U1D9D00_CHECK(YsCrowdObj1d9, child_count, 0x9f8);
typedef char check_YsCrowdObj1d9_size[(sizeof(YsCrowdObj1d9) == 0xa00) ? 1 : -1];

// Index pool filled by index_pool_reset.
struct IndexPool1d9 {
    u8 pad_0x0[0x8];
    s32 count;                   // 0x08 probably the number of indices in use
    u8 pad_0xc[0x10 - 0xc];
    s32* indices;                // 0x10 index array
    u8 pad_0x14[0x18 - 0x14];
    s32 capacity;                // 0x18 size of the index array
};
U1D9D00_CHECK(IndexPool1d9, count, 0x8);
U1D9D00_CHECK(IndexPool1d9, indices, 0x10);
U1D9D00_CHECK(IndexPool1d9, capacity, 0x18);

// YS::ZONE_CYLINDER: point is moved into the zone's space with matrix, then
// tested against |y| <= ey and (x/ex)^2 + (z/ez)^2 <= 1.
struct YsZoneCylinder1d9 {
    u8 pad_0x0[0x10];
    f32 matrix[16];              // 0x10 world -> zone transform
    f32 ex;                      // 0x50 x radius
    f32 ey;                      // 0x54 half height
    f32 ez;                      // 0x58 z radius
};
U1D9D00_CHECK(YsZoneCylinder1d9, matrix, 0x10);
U1D9D00_CHECK(YsZoneCylinder1d9, ex, 0x50);
U1D9D00_CHECK(YsZoneCylinder1d9, ey, 0x54);
U1D9D00_CHECK(YsZoneCylinder1d9, ez, 0x58);

// YS::JIGSAW table (ys_jigsaw_table): a count followed by 10-byte entries.
struct YsJigsawEntry1d9 {
    u16 field_0;                 // 0x0
    u16 message_id;              // 0x2 passed to YS__MESSAGE__Get (prize info text)
    u8 field_4[6];               // 0x4
};
struct YsJigsawTable1d9 {
    u32 field_0;                 // 0x0
    s32 count;                   // 0x4 number of entries
    YsJigsawEntry1d9 entries[1]; // 0x8 jigsaw entries (count of them)
};
U1D9D00_CHECK(YsJigsawEntry1d9, message_id, 0x2);
U1D9D00_CHECK(YsJigsawTable1d9, count, 0x4);
U1D9D00_CHECK(YsJigsawTable1d9, entries, 0x8);
typedef char check_YsJigsawEntry1d9_size[(sizeof(YsJigsawEntry1d9) == 10) ? 1 : -1];

// Object behind YS::ZONE::is_jump's argument (only the pointer it follows).
struct YsZoneRot1d9 {
    u8 pad_0x0[0x20];
    f32 field_20;                // 0x20 angle, subtracted from -pi/2
};
struct YsZone1d9 {
    u8 pad_0x0[0x6c];
    YsZoneRot1d9* field_6c;      // 0x6c
};
U1D9D00_CHECK(YsZoneRot1d9, field_20, 0x20);
U1D9D00_CHECK(YsZone1d9, field_6c, 0x6c);

#endif
