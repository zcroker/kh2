/*
 * System overview (header): Ts::TARGET_SEARCHER and the YS::OBJ fields it reads
 *   (unit_002e9a00.cpp).
 * Used by: src/anon/unit_002e9a00.cpp.
 * Types: TsTargetRec, TsTargetSearcher, TsObj.
 */
#pragma once
// Ts::TARGET_SEARCHER and the YS::OBJ fields it reads (unit_002e9a00.cpp).
#include "../common/types.h"

#define U2E9A00_CHECK(T, f, off) typedef char check_##T##_##f[((u32)&((T*)0)->f == (off)) ? 1 : -1]

// One remembered target: object and its collision/target key.
struct TsTargetRec {
    u32 obj;            // 0x0 remembered target object
    u32 key;            // 0x4 collision / target key of the object
};

// Ts::TARGET_SEARCHER: a ring of remembered targets plus the search limits.
struct TsTargetSearcher {
    s32 max;            // 0x00 ring size
    u8 cur;             // 0x04 ring position (wraps at max)
    u8 seen;            // 0x05 targets looked at by the last search
    u8 flags_6[2];      // 0x06 bit 0 of 0x06: check_hide_from_friend
    s32 count;          // 0x08 used ring entries (up to max)
    s32 type;           // 0x0c target type (is_type)
    f32 min_dist;       // 0x10 minimum search distance
    f32 max_dist;       // 0x14 maximum search distance
    f32 max_ang;        // 0x18 maximum angle from the facing direction, in radians
    TsTargetRec recs[1];  // 0x1c ring (max entries)
};
U2E9A00_CHECK(TsTargetSearcher, cur, 0x4);
U2E9A00_CHECK(TsTargetSearcher, count, 0x8);
U2E9A00_CHECK(TsTargetSearcher, type, 0xc);
U2E9A00_CHECK(TsTargetSearcher, recs, 0x1c);

// The YS::OBJ flag words the searcher tests.
struct TsObj {
    u8 pad0[0x108];
    u32 flags_108;      // 0x108 bit 0x8000 hides the object from friends
    u8 pad10c[0x588 - 0x10c];
    u32 flags_588;      // 0x588 bit 0x10 / bit 4 select the target types
};
U2E9A00_CHECK(TsObj, flags_108, 0x108);
U2E9A00_CHECK(TsObj, flags_588, 0x588);
