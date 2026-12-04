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
    s32 count;                   // 0x08
    u8 pad_0xc[0x10 - 0xc];
    s32* indices;                // 0x10
    u8 pad_0x14[0x18 - 0x14];
    s32 capacity;                // 0x18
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

#endif
