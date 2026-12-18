/*
 * System overview: the GS packet builder for particle models with normals
 *   (pppSnoMdlDttNormDrawPacket).
 * What it does in the game: builds and sends the draw packet of a lit particle model, using two
 *   hand-written VU0 blocks (kept as inline asm).
 * Main functions: pppSnoMdlDttNormDrawPacket.
 * Connections: the ppp effect runtime; built with special flags (the file name suffix).
 */
// 0020d528 pppSnoMdlDttNormDrawPacket: GS packet builder around two hand-written VU0 blocks.
// Flags: -G0 -g -fno-strict-aliasing -fno-gcse (file name suffix _gnsa_nogcse).
// less-asm: the VU0 code is inline asm. The packet pointer goes in as an operand; the allocator puts it in $4.
// Notes: pkt points at 224-byte packet halves, so "pkt++" is a single in-place addiu
//   (an assignment "pkt = pkt + 1" goes through a temporary and costs one more insn in the first block's schedule).
//   In the loop, pkt itself takes p24 (no temporary), so it stays in $4 for the call.
//   'fail' is "=&r": the asm writes it before it reads its last inputs, so it must not share an input register.
//   'type' is a 1-byte struct so the loop-bottom reload keeps its own register.
#include "../common/types.h"
typedef unsigned int u128 __attribute__((mode(TI)));
extern "C" {
extern u64 D_00370708;
extern u64 D_00370710;
void dma_wait_and_send(void*);
void* spr_alloc(s32);
void spr_free(s32);
u32 sceGsSyncPath(s32, s32);
struct S3 { s16 x, y, z; };
struct PmTri {
    u8 c[12];
    u16 i12, i14, i16;
    u16 pad18;
    u16 i20, i22, i24;
    u16 pad26;
};
struct PmHdr {
    u8 pad0;
    u8 type;
    s16 n;
    u8 pad4[12];
};
/* Model data at Pm::p28: byte offsets (from the data start) of the part headers and two S3 arrays. */
struct PmData {
    u32 field_0;
    u32 hdr_off;    /* 0x4 PmHdr list */
    u32 off_8;      /* 0x8 S3 array used when Pm::p56 is 0 */
    u32 off_c;      /* 0xc S3 array used when Pm::p60 is 0 */
};
typedef char check_PmData_off_c[(((u32)&((PmData*)0)->off_c) == 0xc) ? 1 : -1];
struct Pm {
    u16 w0;
    u16 pad2;
    u16 w4;
    u16 pad6;
    u64 q8;
    void* p16;
    void* p20;
    u8* p24;
    u8* p28;
    f32 f32_;
    s32 i36;
    u64 q40;
    void* p48;
    void* p52;
    S3* p56;
    S3* p60;
    s32 i64;
    s32 i68;
    u8 b72;
};
struct Scr {
    u64 g[12];
    s32 v96[4], v112[4], v128[4];
    s32 n144[4], n160[4], n176[4];
    f32 c192[12];
    s32 xy240[4];
    u8 pad[288 - 256];
};
struct B8 { u8 v; };
union U8 { u8 u; s8 s; };
struct Pk { u64 d[28]; };
// Builds and sends the GS packet for a particle model with normals, using two
// hand-written VU0 blocks for the transform; `flag` picks the draw mode.
void pppSnoMdlDttNormDrawPacket(Pm* pm, u8 flag)
{
    Pk* pkt;
    PmHdr*  hdrs;
     s32 half;
    u8* h = pm->p28;
    S3* p56 = pm->p56;
    S3* p60 = pm->p60;
    pkt = (Pk*)pm->p24;
    hdrs = (PmHdr*)(h + ((PmData*)h)->hdr_off);
    pkt++;
    Pk* pk2 = pkt;
    *(u128*)pkt = 0x70000002;
    half = 1;
    pkt->d[2] = (1ULL << 60) | 0x8001;
    pkt->d[3] = 14;
    
    if (pm->b72) {
        pkt->d[4] = 0x21001;
        pkt->d[5] = 71;
    } else {
        pkt->d[4] = 0x71001;
        pkt->d[5] = 71;
    }
    dma_wait_and_send(pk2);
    Scr* s = (Scr*)spr_alloc(288);
    if (!p56) p56 = (S3*)(pm->p28 + ((PmData*)pm->p28)->off_8);
    if (!p60) p60 = (S3*)(pm->p28 + ((PmData*)pm->p28)->off_c);
    s->g[0] = D_00370708;
    s->g[1] = D_00370710;
    s->g[2] = pm->q8;
    s->g[3] = 6;
    if (!flag) s->g[6] = 68; else s->g[6] = flag;
    void* x256 = (u8*)s + 256;
    s->g[7] = 66;
    u64 v = pm->q40;
    s->g[11] = 8;
    s->g[10] = ((v & 0x7ff) << 4) | 10 | ((((v >> 16) & 0x7ff) - 1) << 14) | (((v >> 32) & 0x7ff) << 24) | ((((v >> 48) & 0x7ff) - 1) << 34);
    s64 xx = pm->w0; xx -= 8; s->xy240[0] = xx;
    s64 yy = pm->w4; yy -= 8; s->xy240[1] = yy;
    s32 i36 = pm->i36;
    void* p16 = pm->p16;
    void* p20 = pm->p20;
    void* p48 = pm->p48;
    void* p52 = pm->p52;
        asm volatile(".set noreorder\n"
            "\tvsub.wxyz $vf9, $vf0, $vf0\n"
            "\tlqc2 $vf31, 0(%0)\n\tvmove.x $vf1, $vf31\n"
            "\tlqc2 $vf31, 16(%0)\n\tvmove.y $vf1, $vf31\n"
            "\tlqc2 $vf2, 32(%0)\n"
            "\tlqc2 $vf31, 48(%0)\n\tvmove.zw $vf1, $vf31\n"
            "\tlqc2 $vf16, 0(%1)\n\tlqc2 $vf17, 16(%1)\n\tlqc2 $vf18, 32(%1)\n\tlqc2 $vf19, 48(%1)\n"
            "\tlqc2 $vf29, 32(%2)\n"
            "\tlqc2 $vf5, 0(%3)\n\tlqc2 $vf6, 16(%3)\n\tlqc2 $vf8, 48(%3)\n\tlqc2 $vf10, 80(%3)\n"
            "\tlui $2, 0x3a80\n\tqmtc2 $2, $vf31\n\tvaddx.z $vf4, $vf0, $vf31x\n"
            "\tlqc2 $vf12, 240(%3)\n\tvitof4.wxyz $vf12, $vf12\n"
            "\tlui $2, 0x4580\n\tqmtc2 $2, $vf31\n\tvaddx.xy $vf4, $vf0, $vf31x\n"
            "\tlqc2 $vf23, 0(%4)\n\tlqc2 $vf24, 0(%5)\n"
            "\t.set reorder"
            : : "r"(p16), "r"(p20), "r"(pm), "r"(s), "r"(p48), "r"(p52), "r"(x256) : "$2", "memory");

    B8 type; type.v = hdrs->type;
    while (1) {
        s16 n = hdrs->n;
        s8 ty = type.v;
        PmTri* t = (PmTri*)(hdrs + 1);
        if (ty != 1) break;
        hdrs = (PmHdr*)((u8*)t + n * 28);
        for (; n > 0; n--, t++) {
        void* x272 = (u8*)s + 272;
            pkt = (Pk*)pm->p24;
            if (!half) pkt++;
            half ^= 1;
            S3* a;
            a = &p56[t->i12]; s->v96[0] = a->x; s->v96[1] = a->y; s->v96[2] = a->z;
            a = &p56[t->i14]; s->v112[0] = a->x; s->v112[1] = a->y; s->v112[2] = a->z;
            a = &p56[t->i16]; s->v128[0] = a->x; s->v128[1] = a->y; s->v128[2] = a->z;
            s->c192[0] = t->c[0];
            s->c192[1] = t->c[1];
            s->c192[2] = t->c[2];
            s->c192[3] = t->c[3];
            s->c192[4] = t->c[4];
            s->c192[5] = t->c[5];
            s->c192[6] = t->c[6];
            s->c192[7] = t->c[7];
            s->c192[8] = t->c[8];
            s->c192[9] = t->c[9];
            s->c192[10] = t->c[10];
            s->c192[11] = t->c[11];
            a = &p60[t->i20]; s->n144[0] = a->x; s->n144[1] = a->y; s->n144[2] = a->z;
            a = &p60[t->i22]; s->n160[0] = a->x; s->n160[1] = a->y; s->n160[2] = a->z;
            a = &p60[t->i24]; s->n176[0] = a->x; s->n176[1] = a->y; s->n176[2] = a->z;
            s32 i64 = pm->i64;
            s32 i68 = pm->i68;
            s32 fail;
#define pq pkt
            asm volatile(".set noreorder\n"
#define XF(OFF, VO, VS) \
                "\tlqc2 $vf31, " #OFF "(%[s])\n\tvitof0.wxyz $vf31, $vf31\n" \
                "\tvaddax.wxyz ACC, $vf19, $vf0x\n\tvmaddax.wxyz ACC, $vf16, $vf31x\n\tvmadday.wxyz ACC, $vf17, $vf31y\n\tvmaddz.xyz " VO ", $vf18, $vf31z\n" \
                "\tvaddax.wz ACC, $vf1, $vf0x\n\tvmulax.x ACC, $vf1, " VO "x\n\tvmulay.y ACC, $vf1, " VO "y\n\tvmaddz.wxyz " VS ", $vf2, " VO "z\n" \
                "\tvdiv Q, $vf0w, " VS "w\n\tvwaitq\n\tvaddq.w " VO ", $vf1, Q\n\tvmulq.xyz " VS ", " VS ", Q\n\tvnop\n" \
                "\tctc2.ni $0, $vi16\n\tvsub.w $vf0, " VS ", $vf0\n\tvsub.xy $vf0, " VS ", $vf0\n\tvsub.xy $vf0, $vf4, " VS "\n" \
                "\tvnop\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\tcfc2.ni $2, $vi16\n\tandi %[f], $2, 0xc0\n\tbnez %[f], 9f\n\tvnop\n"
                XF(96, "$vf22", "$vf11")
                XF(112, "$vf21", "$vf25")
                XF(128, "$vf20", "$vf26")
#undef XF
                "\tbeqz %[a], 1f\n\tnop\n"
                "\tvsub.xyz $vf28, $vf25, $vf11\n\tvsub.xyz $vf3, $vf26, $vf25\n\tvopmula.xyz ACC, $vf28, $vf3\n\tvopmsub.xyz $vf0, $vf3, $vf28\n"
                "\tvnop\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\tcfc2.ni $2, $vi17\n\tandi $2, $2, 0x20\n\tbnez $2, 9f\n\taddi %[f], $0, 128\n"
                "1:\tsqc2 $vf5, 16(%[q])\n\tsqc2 $vf6, 32(%[q])\n\tsqc2 $vf8, 48(%[q])\n\tsqc2 $vf10, 64(%[q])\n"
#define VX(COFF, POFF, NOFF, VO, VS, ZC, O1, O2, O3) \
                "\tlqc2 $vf30, " #COFF "(%[s])\n\tvmul.wxyz $vf30, $vf30, $vf23\n\tvftoi0.wxyz $vf30, $vf30\n\tsqc2 $vf30, " #O1 "(%[q])\n" \
                "\tbeqz %[b], 2f\n\tnop\n\tvsub.wxyz $vf28, " VO ", $vf19\n\tj 3f\n\tnop\n" \
                "2:\tlqc2 $vf28, " #NOFF "(%[s])\n\tvitof12.wxyz $vf28, $vf28\n\tvaddax.wxyz ACC, $vf0, $vf0x\n\tvmaddax.wxyz ACC, $vf16, $vf28x\n\tvmadday.wxyz ACC, $vf17, $vf28y\n\tvmaddz.xyz $vf28, $vf18, $vf28z\n" \
                "3:\tvmul.xyz $vf31, $vf28, $vf28\n\tvaddy.x $vf31, $vf31, $vf31y\n\tvaddz.x $vf31, $vf31, $vf31z\n\tvsqrt Q, $vf31x\n" \
                "\tvaddz." ZC " $vf14, $vf0, " VS "z\n\tvftoi4.xyz $vf9, " VS "\n\tsqc2 $vf9, " #O2 "(%[q])\n\tvaddw.z $vf15, $vf0, $vf0w\n\tvwaitq\n" \
                "\tvaddq.z $vf12, $vf0, Q\n\tvdiv Q, $vf0w, $vf12z\n\tvwaitq\n\tvmulq.xyz $vf31, $vf28, Q\n" \
                "\tbeqz %[b], 4f\n\tnop\n\tvmove.wxyz $vf28, $vf31\n4:\tbeqz %[c], 5f\n\tnop\n\tvmulz.xy $vf28, $vf28, $vf31z\n" \
                "5:\tvmulx.xyz $vf28, $vf28, $vf29x\n\tvadd.xyz $vf28, $vf28, " VO "\n\tvmulaw.wz ACC, $vf1, $vf0w\n\tvmula.xy ACC, $vf1, $vf28\n\tvmaddz.wxyz $vf28, $vf2, $vf28z\n" \
                "\tvdiv Q, $vf0w, $vf28w\n\tvwaitq\n\tvmulq.xyz $vf28, $vf28, Q\n\tvaddw.z $vf15, $vf0, $vf0w\n\tvsub.xy $vf28, $vf28, $vf12\n\tvmulz.xy $vf15, $vf28, $vf4z\n\tsqc2 $vf15, " #O3 "(%[q])\n"
                VX(192, 0, 144, "$vf22", "$vf11", "x", 96, 112, 80)
                VX(208, 0, 160, "$vf21", "$vf25", "y", 144, 160, 128)
                VX(224, 0, 176, "$vf20", "$vf26", "z", 192, 208, 176)
#undef VX
                "\tvminix.y $vf31, $vf14, $vf14x\n\tvminiy.z $vf31, $vf14, $vf31y\n\tvftoi4.wxyz $vf31, $vf31\n\tsqc2 $vf31, 240(%[s])\n"
                "\tadd %[f], $0, $0\n"
                "9:\n\t.set reorder"
                : [f] "=&r"(fail)
                : [s] "r"(s), [q] "r"(pq), [a] "r"(i64), [b] "r"(i68), [c] "r"(i36), [x] "r"(x272)
                : "$2", "memory");

#undef pq
            if (!fail) {
                pkt->d[1] = 0;
                pkt->d[0] = 0x7000000d;
                dma_wait_and_send(pkt);
            } else {
                while (sceGsSyncPath(1, 0) & 0x10)
                    ;
            }
        }
        if ((s8)(type.v = hdrs->type) == -1) break;
    }
    while (sceGsSyncPath(1, 0) & 0x10)
        ;
    spr_free(288);
}
}
