/*
 * System overview (header): C views for the ppp "shipoly" trail program (batch_w3853b_nsa.c). The
 *   ppp particle object is the same object as PppPObj in ../ryj/ppp_obj.h (C++ only); the offsets
 *   named here agree with it.
 * Used by: src/anon/batch_w3853b_nsa.c, src/anon/unit_00203408.c.
 */
#ifndef BATCH_W3853B_NSA_H
#define BATCH_W3853B_NSA_H
/* C views for the ppp "shipoly" trail program (batch_w3853b_nsa.c). The ppp particle object is the
   same object as PppPObj in ../ryj/ppp_obj.h (C++ only); the offsets named here agree with it. */
#include "../common/types.h"

#define W3853B_OFF(T, f) ((u32)&((T*)0)->f)
#define W3853B_CHECK(T, f, off) typedef char check_##T##_##f[(W3853B_OFF(T, f) == (off)) ? 1 : -1]

/* ppp particle object (ppp_cur_pobj, first argument of the program callbacks). */
typedef struct {
    u8 pad0[0x10];
    f32 mtx_10[4][4];   /* 0x10 object matrix */
    f32 mtx_50[4][4];   /* 0x50 draw matrix; row 3 (0x80) is its position */
    s32 field_90;       /* 0x90 */
    s32 field_94;       /* 0x94 */
    u8 pad98[8];
    u8 work[1];         /* 0xa0 program work areas (PppCmd offs[i] from here) */
} PppPObjC;
W3853B_CHECK(PppPObjC, mtx_10, 0x10);
W3853B_CHECK(PppPObjC, mtx_50, 0x50);
W3853B_CHECK(PppPObjC, field_90, 0x90);
W3853B_CHECK(PppPObjC, work, 0xa0);

/* Shipoly program parameters (second argument). */
typedef struct {
    u8 pad0[4];
    s32 set_id;         /* 0x04 0xffff = none */
    u8 pad8[5];
    u8 hold;            /* 0x0d nonzero: the sample ring does not advance */
    u8 samples;         /* 0x0e sample count (clamped to 4..32) */
    u8 padf[5];
    u8 fade;            /* 0x14 fade the strip along its length */
    u8 relative;        /* 0x15 key points are relative to ppp_part_pos */
} ShipolyPrm;
W3853B_CHECK(ShipolyPrm, set_id, 0x4);
W3853B_CHECK(ShipolyPrm, hold, 0xd);
W3853B_CHECK(ShipolyPrm, samples, 0xe);
W3853B_CHECK(ShipolyPrm, fade, 0x14);
W3853B_CHECK(ShipolyPrm, relative, 0x15);

/* Colour work area (rgba at +8). */
typedef struct {
    u8 pad0[8];
    u8 rgba[4];         /* 0x8 */
} ShipolyColWork;
W3853B_CHECK(ShipolyColWork, rgba, 0x8);

/* Polygon data: header word 1 is the byte offset of the first record. */
typedef struct {
    s32 field_0;        /* 0x0 */
    s32 rec_off;        /* 0x4 */
} ShipolyDataHdr;

/* Strip records after a PolyHdr: type 4 (24 bytes) and type 6 (40 bytes, with uv pairs). */
typedef struct {
    u8 rgba[4][4];      /* 0x00 one colour per vertex */
    s16 idx[4];         /* 0x10 vertex numbers */
} ShipolyRec4;
typedef struct {
    u8 rgba[4][4];      /* 0x00 */
    s16 idx[4];         /* 0x10 */
    s16 uv[4][2];       /* 0x18 */
} ShipolyRec6;
typedef char check_ShipolyRec4_size[(sizeof(ShipolyRec4) == 24) ? 1 : -1];
typedef char check_ShipolyRec6_size[(sizeof(ShipolyRec6) == 40) ? 1 : -1];

#endif
