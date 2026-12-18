/*
 * "PO" prizes and prize effects for the 100 Acre Wood minigames. YS::PRIZEEFFECT_PO is a
 * YS::PRIZEEFFECT (0x54 bytes) with extra fields such as a fall vector; YS::PRIZE_PO reaches a
 * size block through its list. Used by unit_001ca8e0.cpp.
 */
#pragma once
// YS::PRIZEEFFECT_PO / YS::PRIZE_PO layouts as seen by unit_001ca8e0.cpp.
#include "../common/types.h"
#include "unit_001c7148_structs.hpp"

#define U1CA8E0_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// YS::PRIZEEFFECT_PO: a YS::PRIZEEFFECT (0x54 bytes) with PO fields after it (alloc size 192).
struct YsPrizeEffectPo {
    YsPrizeEffect base;   // 0x00
    u32 field_54;         // 0x54 last constructor argument
    u32 field_58;         // 0x58 cleared by the constructor
    u8 pad_5c[0x90 - 0x5c];
    f32 fly_offset[4];      // 0x90 vector; [3] (0x9c) scales it in the fall phase
};
U1CA8E0_CHECK(YsPrizeEffectPo, field_54, 0x54);
U1CA8E0_CHECK(YsPrizeEffectPo, field_58, 0x58);
U1CA8E0_CHECK(YsPrizeEffectPo, fly_offset, 0x90);

// Size block holder reached from YS::PRIZE_PO (+0x9f4, then +0x14).
struct YsPrizePoBlock {
    u32 field_0;          // 0x0
    u32 field_4;          // 0x4
    u32 field_8;          // 0x8 zero: nothing can be allocated
};
struct YsPrizePoPool {
    u8 pad0[0x14];
    YsPrizePoBlock block; // 0x14 passed to YS__SIZEBLOCK__alloc
};
U1CA8E0_CHECK(YsPrizePoPool, block, 0x14);
struct YsPrizePo {
    u8 pad0[0x9f4];
    YsPrizePoPool* pool;  // 0x9f4
};
U1CA8E0_CHECK(YsPrizePo, pool, 0x9f4);

// 16-byte entries of the table at ys_prize_po_table.
struct YsPoTableEntry {
    u32 field_0;          // 0x0
    f32 field_4;          // 0x4
    u32 field_8;          // 0x8
    u32 field_c;          // 0xc
};
typedef char check_YsPoTableEntry_size[(sizeof(YsPoTableEntry) == 16) ? 1 : -1];

// The matrix an object's vtable slot 0xa0 returns; row 3 is the position.
struct YsObjMatrix {
    f32 r[3][4];          // 0x00
    f32 trans[4];         // 0x30
};
U1CA8E0_CHECK(YsObjMatrix, trans, 0x30);
