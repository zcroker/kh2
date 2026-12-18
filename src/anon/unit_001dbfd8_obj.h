/*
 * System overview (header): ryj::EFFECT and ryj::EFFECT_DATA layouts as seen through raw offsets in
 *   unit_001dbfd8.cpp. Only fields that the unit touches are named; everything else is padding.
 * Used by: src/anon/unit_001dbfd8.cpp.
 * Types: RyjEffectObj, RyjEffectDataEntry, RyjEffectDataHdr.
 */
#pragma once
// ryj::EFFECT and ryj::EFFECT_DATA layouts as seen through raw offsets in unit_001dbfd8.cpp.
// Only fields that the unit touches are named; everything else is padding.
#include <stddef.h>
#include "../common/types.h"

// ryj::EFFECT (56 bytes: func_001dcff0 allocates 56 and runs the ctor ryj__EFFECT__EFFECT).
// Live effects form a singly linked list ryj_effect_list (head, tail), linked through `next`.
struct RyjEffectObj {
    u32 vt;                // 0x00 vtable (ryj_effect_vtable)
    s32 type;              // 0x04 ctor arg 2; 4 = no part manager, 3 checked in state_gate_flags
    union {
        u32 flags;         // 0x08 ctor arg 1; bit flags (0x10000 freed, 0x20000 fade-free,
                           //      0x40000 ref pos, 0x80000 ref matrix, 0x800000 no draw)
        struct { u16 flags_lo; s16 flags_hi; };  // 0x08 / 0x0a halves (is_alive reads 0x0a)
    };
    RyjEffectObj* relative;  // 0x0c read by ryj__EFFECT__get_relative_id (its id)
    u32 priority;          // 0x10
    u32 data;              // 0x14 filled by ryj__EFFECT_DATA__no_search
    u32 id;                // 0x18 filled by ryj__EFFECT_DATA__no_search
    u32 mng;               // 0x1c pppPartMng handle (pppStartPartMng / pppDeleteMng)
    f32 alpha;             // 0x20 1.0 at ctor; fades by fade_speed
    f32 fade_speed;        // 0x24 per-frame change of alpha
    RyjEffectObj* next;    // 0x28 next in ryj_effect_list list
    u8 pad_0x2c[4];
    u32 ref;               // 0x30 pppSetReferencePos / pppSetReferenceMatrix arg 1
    u32 ref_arg;           // 0x34 pppSetReferencePos / pppSetReferenceMatrix arg 2
};

// One 32-byte entry of an EFFECT_DATA table.
struct RyjEffectDataEntry {
    u32 data;              // 0x00 relocated by ryj__EFFECT_DATA__Setup
    u32 id;                // 0x04
    s32 key;               // 0x08 searched by ryj__EFFECT_DATA__no_search
    u8 pad_0xc[0x14];
};

// EFFECT_DATA table header (entries follow at 0x10).
struct RyjEffectDataHdr {
    u8 pad_0x0[0xc];
    s32 count;             // 0x0c number of entries
    RyjEffectDataEntry entries[1];  // 0x10
};

#define RYJ_EFF_CHECK(T, f, o) typedef char check_##T##_##f[(offsetof(T, f) == (o)) ? 1 : -1]
RYJ_EFF_CHECK(RyjEffectObj, type, 0x4);
RYJ_EFF_CHECK(RyjEffectObj, flags, 0x8);
RYJ_EFF_CHECK(RyjEffectObj, relative, 0xc);
RYJ_EFF_CHECK(RyjEffectObj, priority, 0x10);
RYJ_EFF_CHECK(RyjEffectObj, id, 0x18);
RYJ_EFF_CHECK(RyjEffectObj, mng, 0x1c);
RYJ_EFF_CHECK(RyjEffectObj, alpha, 0x20);
RYJ_EFF_CHECK(RyjEffectObj, fade_speed, 0x24);
RYJ_EFF_CHECK(RyjEffectObj, next, 0x28);
RYJ_EFF_CHECK(RyjEffectObj, ref, 0x30);
RYJ_EFF_CHECK(RyjEffectObj, ref_arg, 0x34);
RYJ_EFF_CHECK(RyjEffectDataEntry, key, 0x8);
RYJ_EFF_CHECK(RyjEffectDataHdr, count, 0xc);
RYJ_EFF_CHECK(RyjEffectDataHdr, entries, 0x10);
typedef char check_RyjEffectObj_size[(sizeof(RyjEffectObj) == 56) ? 1 : -1];
typedef char check_RyjEffectDataEntry_size[(sizeof(RyjEffectDataEntry) == 32) ? 1 : -1];
