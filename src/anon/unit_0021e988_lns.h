/*
 * System overview (header): Layouts seen through raw offsets in unit_0021e988.cpp (KeLns*
 *   lens-flare code, ppp rotations, a flagged node list). Only the fields this unit touches are
 *   named; the rest is padding.
 * Used by: src/anon/unit_0021e988.cpp.
 * Types: KeLnsObj, KeLnsHead, PppRotAngles, KeShpHdr, KeShpState, FlagNode, FlagNodeOwner.
 */
#pragma once
// Layouts seen through raw offsets in unit_0021e988.cpp (KeLns* lens-flare code, ppp rotations,
// a flagged node list). Only the fields this unit touches are named; the rest is padding.
#include <stddef.h>
#include "../common/types.h"

#define U21E_CHECK(T, f, off) typedef char check_u21e_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

/* Lens object (KeLnsLp_Init/KeLnsLp_Update, read by the KeLns* draw functions).
   The empty/default one is ke_lns_default_head. */
struct KeLnsObj {
    f32 m[4][4];        /* 0x00 world matrix */
    f32 r[3][4];        /* 0x40 facing rows (KeLnsLp_Init writes a unit 4x4 here, row 3 = v) */
    f32 v[4];           /* 0x70 x, y, scale, alpha */
    f32 ofs[3];         /* 0x80 */
    u8 pad8c[2];
    u8 near;            /* 0x8e */
    u8 mode;            /* 0x8f */
    f32 dir[4];         /* 0x90 (w = cone) */
    f32 pada0;
    f32 len;            /* 0xa4 */
    f32 range;          /* 0xa8 */
    f32 field_ac;       /* 0xac set to 1.0f by KeLnsLp_Init */
};
U21E_CHECK(KeLnsObj, r, 0x40);
U21E_CHECK(KeLnsObj, v, 0x70);
U21E_CHECK(KeLnsObj, ofs, 0x80);
U21E_CHECK(KeLnsObj, near, 0x8e);
U21E_CHECK(KeLnsObj, mode, 0x8f);
U21E_CHECK(KeLnsObj, dir, 0x90);
U21E_CHECK(KeLnsObj, len, 0xa4);
U21E_CHECK(KeLnsObj, range, 0xa8);
U21E_CHECK(KeLnsObj, field_ac, 0xac);

/* Head of a KeLns* drawer (KeLnsClm/Arnd/Crn/Fls _Init set obj = &ke_lns_default_head, field_4 = 0). */
struct KeLnsHead {
    KeLnsObj* obj;      /* 0x0 */
    u32 field_4;        /* 0x4 count, or the shape for KeLnsCrn_SetShp */
    u8 field_8;         /* 0x8 */
    u8 field_9;         /* 0x9 */
};
U21E_CHECK(KeLnsHead, field_4, 0x4);
U21E_CHECK(KeLnsHead, field_9, 0x9);

/* Three rotation angles read by ppp_rot_matrix_xzy and friends. */
struct PppRotAngles {
    u32 x;              /* 0x0 */
    u32 y;              /* 0x4 */
    u32 z;              /* 0x8 */
};
U21E_CHECK(PppRotAngles, z, 0x8);

/* ke_shp_anim_init: shape state reset from a shape header. */
struct KeShpHdr {
    u8 pad0[0x12];
    u16 field_12;       /* 0x12 */
};
U21E_CHECK(KeShpHdr, field_12, 0x12);
struct KeShpState {
    u16 field_0;        /* 0x0 */
    u8 field_2;         /* 0x2 */
};
U21E_CHECK(KeShpState, field_2, 0x2);

/* Node list walked by list_set_flag_clear. */
struct FlagNode {
    u8 pad0[8];
    FlagNode* next;     /* 0x08 */
    u32 field_c;        /* 0x0c */
    u8 pad10[0x2e];
    u16 flags;          /* 0x3e */
};
U21E_CHECK(FlagNode, next, 0x08);
U21E_CHECK(FlagNode, field_c, 0x0c);
U21E_CHECK(FlagNode, flags, 0x3e);
struct FlagNodeOwner {
    u8 pad0[0x18];
    FlagNode* head;     /* 0x18 */
};
U21E_CHECK(FlagNodeOwner, head, 0x18);
