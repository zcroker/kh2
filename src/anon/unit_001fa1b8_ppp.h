// Structs for the ppp programs in unit_001fa1b8.cpp (KeShpDtt, KeLnsLp, KeLnsArnd, KeLnsClm, KeLnsCrn, KeLnsFls).
// Every ppp program function gets (obj, prm, ctx): ctx->off[i] is the offset of the program's i-th work area,
// found at (u8*)obj + ctx->off[i] + 0xa0.
#ifndef UNIT_001FA1B8_PPP_H
#define UNIT_001FA1B8_PPP_H
#include "../common/types.h"
#include <stddef.h>

// Program context (third argument of every ppp program function).
struct PppPrgCtx {
    u8 pad_0x0[0xc];
    s32* off;              // 0x0c work area offsets (relative to obj + 0xa0)
};

// ppp_part_mng (current part manager / draw state).
struct PppMgr {
    u8 pad_0x0[0x30];
    f32 s[4];              // 0x30 colour scale (r, g, b, a)
    u8 pad_0x40[0x68];
    u64 flags;             // 0xa8 nonzero bits under 0xff0000ff00 stop pppKeShpDttDraw from moving
};

// Work area cleared by func_001fa5f8 (obj + off[0] + 0xa0).
struct PppWork1fa5f8 {
    u64 field_0;           // 0x00
    u32 field_8;           // 0x08
};

// Particle object (first argument); only the id is read through it here.
struct PppPObj {
    u8 pad_0x0[0xc];
    s32 id;                // 0x0c compared with PppPrmHdr::id before a parameter is applied
};

// Common head of a program parameter block (second argument).
struct PppPrmHdr {
    s32 id;                // 0x00 object id this parameter applies to
};

// Parameter of pppKeLnsLp (func_001fa610).
struct PppPrmLnsLp {
    s32 id;                // 0x00
    f32 field_4;           // 0x04 added to work +0x9c
    f32 field_8;           // 0x08 added to work +0xa8
    u8 field_c;            // 0x0c copied to work +0x8e
    u8 field_d;            // 0x0d copied to work +0x8f
};

// Work area of pppKeLnsLp (obj + off[0] + 0xa0).
struct PppWorkLnsLp {
    u8 pad_0x0[0x80];
    f32 field_80;          // 0x80 \ copied from ppp_cur_pobj + 0x40..0x48
    f32 field_84;          // 0x84 |
    f32 field_88;          // 0x88 /
    u8 pad_0x8c[2];
    u8 field_8e;           // 0x8e
    u8 field_8f;           // 0x8f nonzero: refresh the vector at +0x90
    u8 pad_0x90[0xc];
    f32 field_9c;          // 0x9c
    u8 pad_0xa0[8];
    f32 field_a8;          // 0xa8
};

// Parameter of the Arnd / Crn / Fls set functions (ke_lns_arnd_update_shape, pppKeLnsClm, ke_lns_crn_update_shape, ke_lns_fls_update_shape).
struct PppPrmLnsShp {
    s32 id;                // 0x00
    u32 shp;               // 0x04 shape index into (ppp_data_header + 0x14) (8 bytes each), 0xffff = none
    u8 pad_0x8[8];
    u16 field_10;          // 0x10
    u16 field_12;          // 0x12
    u8 pad_0x14[2];
    u8 field_16;           // 0x16 passed to ke_osc_set_init
    u8 field_17;           // 0x17
};

// Work area of the Arnd / Fls set functions (obj + off[0] + 0xa0).
struct PppWorkLnsShp {
    u32 link;              // 0x00 address of the work area at obj + off[1] + 0xa0
    u32 shp;               // 0x04 current shape entry (0 = none)
    u16 field_8;           // 0x08 u16 at +0x12 of the shape's first word
    u8 field_a;            // 0x0a cleared when the shape changes
};

// Work area of pppKeLnsClm (obj + off[0] + 0xa0).
struct PppWorkLnsShp2 {
    u32 link;              // 0x00
    u32 shp;               // 0x04
    u8 field_8;            // 0x08 set to 4 by pppKeLnsClmCon
    u8 pad_0x9;
    u16 field_a;           // 0x0a from PppPrmLnsShp::field_12
    u16 field_c;           // 0x0c from PppPrmLnsShp::field_10
    u8 field_e;            // 0x0e from PppPrmLnsShp::field_17
};

// Shape entry header (first word of a shape entry points here).
struct PppShpHdr {
    u8 pad_0x0[0x12];
    u16 field_12;          // 0x12
};

// ppp_data_header (ppp data header): shape table at +0x14.
struct PppDataHdr {
    u8 pad_0x0[0x14];
    u32 shp_tbl;           // 0x14 8-byte shape entries
};

// ppp_cur_pobj (ppp camera/matrix block).
struct PppMtxBlk {
    u8 pad_0x0[0x10];
    u8 mtx[0x30];          // 0x10 matrix passed to sceVu0ApplyMatrix
    f32 field_40;          // 0x40
    f32 field_44;          // 0x44
    f32 field_48;          // 0x48
};

#define PPP1FA_CHECK(T, f, o) typedef char check1fa_##T##_##f[(offsetof(T, f) == (o)) ? 1 : -1]
PPP1FA_CHECK(PppPrgCtx, off, 0xc);
PPP1FA_CHECK(PppPObj, id, 0xc);
PPP1FA_CHECK(PppMgr, s, 0x30);
PPP1FA_CHECK(PppMgr, flags, 0xa8);
PPP1FA_CHECK(PppWork1fa5f8, field_8, 0x8);
PPP1FA_CHECK(PppPrmLnsLp, field_d, 0xd);
PPP1FA_CHECK(PppWorkLnsLp, field_80, 0x80);
PPP1FA_CHECK(PppWorkLnsLp, field_8e, 0x8e);
PPP1FA_CHECK(PppWorkLnsLp, field_9c, 0x9c);
PPP1FA_CHECK(PppWorkLnsLp, field_a8, 0xa8);
PPP1FA_CHECK(PppPrmLnsShp, field_10, 0x10);
PPP1FA_CHECK(PppPrmLnsShp, field_16, 0x16);
PPP1FA_CHECK(PppPrmLnsShp, field_17, 0x17);
PPP1FA_CHECK(PppWorkLnsShp, field_a, 0xa);
PPP1FA_CHECK(PppWorkLnsShp2, field_8, 0x8);
PPP1FA_CHECK(PppWorkLnsShp2, field_e, 0xe);
PPP1FA_CHECK(PppShpHdr, field_12, 0x12);
PPP1FA_CHECK(PppDataHdr, shp_tbl, 0x14);
PPP1FA_CHECK(PppMtxBlk, field_40, 0x40);
PPP1FA_CHECK(PppMtxBlk, field_48, 0x48);

#endif
