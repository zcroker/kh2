/*
 * Skinned models in libkn (kn::ModelSKL). The model data has the blend mode and a table of 32-byte
 * part entries, each with a kind (main or shadow table) and the offset of its list. Used by
 * unit_00120520.cpp.
 */
// Struct views used by unit_00120520 (kn::Model / kn::ModelSKL).
#pragma once
#include "../common/types.h"
#include <stddef.h>

// 32-byte part entry of the SKL model data (array at KnSklData+0x20).
struct KnSklEntry {
    u32 bits;            // 0x00: kind in bits 0..4 (shadow table) or 6..10 (main table)
    u8 pad_04[0x10];
    s32 list_ofs;        // 0x14: offset (from the data start) of the entry's list
    u8 pad_18[8];
};
typedef char check_KnSklEntry_size[(sizeof(KnSklEntry) == 0x20) ? 1 : -1];

// Model data a kn::ModelSKL points at (also the layout of its shadow data).
struct KnSklData {
    u32 field_00;
    u32 blend_mode;        // 0x04: passed to gs_alpha_for_blend_mode / gs_test_for_blend_mode
    u32 field_08;
    u32 shadow_ofs;      // 0x0c: offset of the shadow data, 0 = none (getShadowData)
    u16 field_10;        // 0x10
    u16 field_12;
    u32 hrc_ofs;         // 0x14: offset of the hierarchy (getHrc)
    u32 ext_ofs;         // 0x18: offset of the extra block (bounding vectors etc.)
    s32 n;               // 0x1c: number of entries
    KnSklEntry e[1];     // 0x20
};
typedef char check_KnSklData_shadow[(offsetof(KnSklData, shadow_ofs) == 0x0c) ? 1 : -1];
typedef char check_KnSklData_10[(offsetof(KnSklData, field_10) == 0x10) ? 1 : -1];
typedef char check_KnSklData_hrc[(offsetof(KnSklData, hrc_ofs) == 0x14) ? 1 : -1];
typedef char check_KnSklData_ext[(offsetof(KnSklData, ext_ofs) == 0x18) ? 1 : -1];
typedef char check_KnSklData_n[(offsetof(KnSklData, n) == 0x1c) ? 1 : -1];
typedef char check_KnSklData_e[(offsetof(KnSklData, e) == 0x20) ? 1 : -1];

// kn::ModelSKL object head.
struct KnModelSKL {
    void* vtable;        // 0x00
    KnSklData* data;     // 0x04
    u32 field_08;
    u32 flags;           // 0x0c: bit 0 / bit 1 collected from the entry bits in the constructor
};
typedef char check_KnModelSKL_flags[(offsetof(KnModelSKL, flags) == 0x0c) ? 1 : -1];

// Texture-fade parameters given to kn__ModelSKL__setTexfade.
struct KnTexfadeParam {
    u8 pad_00[7];
    u8 blend_mode;         // 0x07: blend argument
    u8 pad_08[8];
    u64 gs_frame;        // 0x10: GS register value
    u64 gs_zbuf;        // 0x18: GS register value
    u8 pad_20[8];
    u8 alpha;         // 0x28: alpha (halved)
};
typedef char check_KnTexfadeParam_18[(offsetof(KnTexfadeParam, gs_zbuf) == 0x18) ? 1 : -1];
typedef char check_KnTexfadeParam_28[(offsetof(KnTexfadeParam, alpha) == 0x28) ? 1 : -1];
