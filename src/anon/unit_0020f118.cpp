/*
 * System overview: shape packet builders, part 1 in address order (draw/shape.c).
 * What it does in the game: builds the GPU packets that draw a model part, with and without
 * clipping, and sends small GS register changes (alpha test, z-buffer only) through DMA.
 * Main functions: func_0020f1e0 (draw one model part into the packet buffer; path 4 draws
 * directly), func_0020f338 (model draw), ppp_model_make_packet, gs_send_test1_alpha_greater,
 * gs_send_test1_zbuffer_only, gs_resend_cached_ad_pair.
 * Main data: the packet write pointer, bytes used and packet limit; the 0x50-byte model header
 * copied into the work area; the 0x2800-byte work block of the clipping variant.
 * Connections: sceDmaSend/sceGsSyncPath; part 2 is unit_00213ea8.cpp, part 3 is
 * unit_0021aee8.cpp; ppp_model_make_packet links it to the particle system (unit_001e0cb8.cpp).
 */
// Linked unit 0x0020f118-0x00212338: draw/shape.c shape packet builders before whole-asm 0x212338 (.rodata 0x3707f0).
#include "../common/types.h"
typedef unsigned int u128 __attribute__((mode(TI)));

// 0020f118 (was src/anon/batch_w14.cpp)
namespace n0020f118 {
void sceGsSyncPath(s32, s32) asm("sceGsSyncPath");
u8 sceDmaSend(void*, void*) asm("sceDmaSend");
extern void* ppp_gif_dma_chan asm("ppp_gif_dma_chan");
extern u8 ppp_gs_test1_alpha_greater_packet[] asm("ppp_gs_test1_alpha_greater_packet");
/*TARGET 0020f118*/
// 0x001ddc08: definition moved into src/anon/unit_001dd920.cpp

s32 gs_send_test1_alpha_greater(void) asm("gs_send_test1_alpha_greater");
// 0x001ddc08: definition moved into src/anon/unit_001dd920.cpp

s32 gs_send_test1_alpha_greater(void) {
    sceGsSyncPath(0, 0);
    return sceDmaSend(ppp_gif_dma_chan, ppp_gs_test1_alpha_greater_packet);
}
}  // namespace n0020f118

// 0020f150 (was src/anon/batch_w15.cpp)
namespace n0020f150 {
// 0x001e1ce0: definition moved into src/anon/unit_001e0cb8.cpp

void sceGsSyncPath(u32, u32) asm("sceGsSyncPath");
u8 sceDmaSend(u32, void*) asm("sceDmaSend");
extern u32 ppp_gif_dma_chan asm("ppp_gif_dma_chan");
extern u8 ppp_gs_test1_zbuffer_only_packet asm("ppp_gs_test1_zbuffer_only_packet");
/*TARGET 0020f150*/
u8 gs_send_test1_zbuffer_only(void) asm("gs_send_test1_zbuffer_only");
u8 gs_send_test1_zbuffer_only(void) {
    sceGsSyncPath(0, 0);
    return sceDmaSend(ppp_gif_dma_chan, &ppp_gs_test1_zbuffer_only_packet);
}
}  // namespace n0020f150

// 0020f188 (was src/anon/batch_w30.cpp)
namespace n0020f188 {
extern u64 D_01da8bb0[] asm("D_01da8bb0");
extern u64 ppp_gs_cached_ad_pair_packet[] asm("ppp_gs_cached_ad_pair_packet");
extern u32 ppp_gif_dma_chan asm("ppp_gif_dma_chan");
void sceGsSyncPath(u32, u32) asm("sceGsSyncPath");
u8 sceDmaSend(u32, void*) asm("sceDmaSend");
// Sends the cached GS register pair again.
/*TARGET 0020f188*/
s32 gs_resend_cached_ad_pair(void) asm("gs_resend_cached_ad_pair");
s32 gs_resend_cached_ad_pair(void) {
    ppp_gs_cached_ad_pair_packet[4] = D_01da8bb0[8];
    ppp_gs_cached_ad_pair_packet[5] = D_01da8bb0[9];
    sceGsSyncPath(0, 0);
    return sceDmaSend(ppp_gif_dma_chan, ppp_gs_cached_ad_pair_packet);
}
}  // namespace n0020f188

// 0020f1e0 (was src/anon/batch_w2388_nsa.c)
namespace n0020f1e0 {
/* 0020f1e0: draw one model part into the packet buffer. Path 4 draws directly; otherwise checks the
   packet space, dispatches on flags 0x80/0x300 and adds the bytes written to the used count.
   The used count is updated through the packet pointer's address (eaa4 + 4 = eaa8): the original
   did not share the eaa8 address with the overflow test, which only a different symbol form gives. */
typedef struct {
    s32 flags;
    u8 pad4[0x48];
    union { struct { s8 a; s8 b; } c; u16 h; } u;
} Part20f1e0;
extern char str_model_packet_over_fmt[] asm("str_model_packet_over_fmt");
extern s32 ppp_model_packet_last asm("ppp_model_packet_last");
/* packet write pointer */
extern s32 D_01d9eaa8 asm("D_01d9eaa8");
/* bytes used */
extern s32 D_01d9eab0 asm("D_01d9eab0");
/* packet limit */
void gs_send_test1_alpha_greater(void) asm("gs_send_test1_alpha_greater");
void gs_send_test1_zbuffer_only(void) asm("gs_send_test1_zbuffer_only");
void gs_resend_cached_ad_pair(void) asm("gs_resend_cached_ad_pair");
void printf(const char*, ...) asm("printf");
s32 func_0021aee8(s32, Part20f1e0*) asm("func_0021aee8");
s32 func_00217d80(s32, Part20f1e0*) asm("func_00217d80");
s32 func_00212338(s32, Part20f1e0*) asm("func_00212338");
s32 func_0020f338(s32, Part20f1e0*) asm("func_0020f338");
s32 func_00215f28(s32, Part20f1e0*) asm("func_00215f28");
s32 func_00213ea8(s32, Part20f1e0*) asm("func_00213ea8");
// Builds the GS packet for a model part `p` (`n` entries): sets alpha and Z test and the
// part's texture and vertex data. Returns the packet size.
/*TARGET 0020f1e0*/
s32 ppp_model_make_packet(s32 h, Part20f1e0* p, s32 n) asm("ppp_model_make_packet");
s32 ppp_model_make_packet(s32 h, Part20f1e0* p, s32 n)
{
    s32 r;
    if (p->flags & 4) {
        if (p->u.c.b != 0) gs_send_test1_alpha_greater();
        else if (p->u.c.a != 0) gs_send_test1_zbuffer_only();
        if (p->flags & 0x300) r = func_0021aee8(h, p);
        else r = func_00217d80(h, p);
        if (p->u.h != 0) gs_resend_cached_ad_pair();
        return r;
    }
    if (D_01d9eaa8 + n >= D_01d9eab0) {
        printf(str_model_packet_over_fmt, n);
        return ppp_model_packet_last;
    }
    if (p->flags & 0x80) {
        if (p->flags & 0x300) { r = func_00212338(h, p); (&ppp_model_packet_last)[1] += r - ppp_model_packet_last; }
        else { r = func_0020f338(h, p); (&ppp_model_packet_last)[1] += r - ppp_model_packet_last; }
    } else {
        if (p->flags & 0x300) { r = func_00215f28(h, p); (&ppp_model_packet_last)[1] += r - ppp_model_packet_last; }
        else { r = func_00213ea8(h, p); (&ppp_model_packet_last)[1] += r - ppp_model_packet_last; }
    }
    return r;
}
}  // namespace n0020f1e0

// 0020f338 (was src/anon/batch_w1661_nsa.c)
namespace n0020f338 {
/* Model header, copied from the caller into the work area (0x50 bytes). */
typedef struct MdlHdr {
    u32 flags;                      /* 0x00 */
    u8* vtx;                        /* 0x04 transformed vertex/normal buffer */
    union { s16 h; u8 b[2]; } alpha; /* 0x08 */
    u16 pad0a;                      /* 0x0a */
    u16 tex12;                      /* 0x0c */
    u16 tex14;                      /* 0x0e */
    s32 uvScaleU;                   /* 0x10 */
    s32 uvScaleV;                   /* 0x14 */
    union { u32 w; u8 b[4]; } col;  /* 0x18 */
    u32 col2;                       /* 0x1c */
    void* mtx32;                    /* 0x20 */
    void* mtx36;                    /* 0x24 */
    void* m40;                      /* 0x28 */
    void* m44;                      /* 0x2c */
    u32 m48;                        /* 0x30 */
    u32 ret;                        /* 0x34 */
    u8* pos;                        /* 0x38 */
    u8* nrm;                        /* 0x3c */
    u32 m64;                        /* 0x40 */
    void* m68;                      /* 0x44 */
    u32 m72;                        /* 0x48 */
    u32 m76;                        /* 0x4c */
} MdlHdr;
typedef struct Mdl {
    u32 flags;      /* 0x00 */
    s32 primOff;    /* 0x04 */
    s32 posOff;     /* 0x08 */
    s32 nrmOff;     /* 0x0c */
    u16 m16;        /* 0x10 */
    s16 nvtx;       /* 0x12 */
    s16 nnrm;       /* 0x14 */
    u8 alpha0;      /* 0x16 */
    u8 alpha1;      /* 0x17 */
} Mdl;
typedef struct Prim {
    u8 b0;          /* 0x00 */
    s8 type;        /* 0x01 */
    s16 count;      /* 0x02 */
    u32 m4;         /* 0x04 */
    s32 tex0;       /* 0x08 */
    s32 tex1;       /* 0x0c */
} Prim;
/* Work block (0x2800 bytes) of the clipping variant. */
typedef struct MdlWorkC {
    u8 pad0[0x100];
    u64 dmaTag;     /* 0x100 */
    u64 d264;       /* 0x108 */
    u64 gifTag;     /* 0x110 */
    u64 gifRegs;    /* 0x118 */
    u32 tex0lo;     /* 0x120 */
    u32 tex0hi;     /* 0x124 */
    u64 r296;       /* 0x128 */
    u32 alpha0;     /* 0x130 */
    u32 alpha1;     /* 0x134 */
    u64 r312;       /* 0x138 */
    u128 q320;      /* 0x140 */
    u128 q336;      /* 0x150 */
    u64 d352;       /* 0x160 */
    u64 d360;       /* 0x168 */
    u8 pad170[0x180 - 0x170];
    void* m384;     /* 0x180 */
    u8 pad184[0x1e0 - 0x184];
    union { u128 q; u32 w[4]; } cnt; /* 0x1e0 */
    union { u64 d; u8 b[8]; } primTag; /* 0x1f0 */
    u64 primRegs;   /* 0x1f8 */
    u8 pad200[0x2c0 - 0x200];
    u16 vtxBytes;   /* 0x2c0 GIF bytes per vertex */
    u16 vtxQw;      /* 0x2c2 qwords per vertex (NREG + 2) */
    u8 pad2c4[0x300 - 0x2c4];
    MdlHdr hdr;     /* 0x300 */
    u128 colScale;  /* 0x350 */
    union { u128 q; s32 w[4]; } uvScale; /* 0x360 UV scale (u, v) */
    u128 col2;      /* 0x370 */
    u8 pad380[0x10];
    u8* nrmOut;     /* 0x390 */
    u8* vtxOut;     /* 0x394 */
} MdlWorkC;
typedef struct MdlCounters { s32 c[6]; } MdlCounters;
extern s32 ppp_work_stack_depth asm("ppp_work_stack_depth");
extern u8* ppp_work_stack[] asm("ppp_work_stack");
extern s32 D_00352c38 asm("D_00352c38");
extern u32 D_00359180[] asm("D_00359180");
extern u128 D_00359970[] asm("D_00359970");
extern MdlCounters ppp_perf_counters asm("ppp_perf_counters");
extern u128 ppp_gs_fogcol_packet[] asm("ppp_gs_fogcol_packet");
extern u128 D_01da8bb0[] asm("D_01da8bb0");
extern u8 dma_pri_list256[] asm("dma_pri_list256");
void func_00224600(void*, void*, void*) asm("func_00224600");
#define QCOPY(d, s) asm volatile("lq $2,0(%1)\n\tsq $2,0(%0)" : : "r"(d), "r"(s) : "$2", "memory")
#define DMA_WAIT() do { \
        volatile u32* chcr = (u32*)0x1000d000; \
        register u32 v asm("$14"); \
        register u32 busy asm("$15"); \
        do { \
            v = *chcr; \
            busy = v & 0x100; \
             \
        } while (busy); \
        asm volatile("nop\n\tnop\n\tnop\n\tnop"); \
    } while (0)
// Builds the DMA/GIF packet that draws one model part: copies positions,
// normals, colours and alpha from the model data in `src` into the packet,
// using the part's matrices. Returns the size or end of the packet written
// (probably the next free quadword).
/*TARGET 0020f338*/
u32 func_0020f338(Mdl* m_, u128* src) asm("func_0020f338");
u32 func_0020f338(Mdl* const m, u128* const src) {
    MdlWorkC* w;
    MdlHdr* h;
    u8* pos;
    register u8* nrm asm("$23");
    u8* vtx;
    u8* nout;
    Prim* prim;
    u32 flags;
    register u8* nrmOut asm("$14");
    u8* vtxOut;
    s32 i;
    s32 tmp;        /* h->pos test, primOff, then prim->type */
    u32 fl;         /* 0x40-path output pointer, then the header flags */

    asm volatile("");
    i = ppp_work_stack_depth;
    w = (MdlWorkC*)ppp_work_stack[i++];
    ppp_work_stack_depth = i;
    ppp_work_stack[i] = (u8*)w + 0x2800;
    h = &w->hdr;
    QCOPY((u128*)h, src);
    QCOPY((u128*)h + 1, src + 1);
    QCOPY((u128*)h + 2, src + 2);
    QCOPY((u128*)h + 3, src + 3);
    QCOPY((u128*)h + 4, src + 4);

    asm volatile("sq $0,%0" : "=m"(w->cnt));
    h->ret = (h->ret + 63) & 0x0fffffc0;
    {
        tmp = (s32)h->pos;
        u8* t2;
        s32 ofs;
        if (tmp == 0) { ofs = m->posOff; pos = (u8*)m + ofs; }
        else pos = (u8*)tmp;
        t2 = h->nrm;
        nrm = t2;
        if (t2 == 0) { ofs = m->nrmOff; nrm = (u8*)m + ofs; }
    }
    h->pos = pos;
    h->nrm = nrm;
    if (D_00352c38 != 0) {
        s32 l = (s32)(h->col.b[0] * 0.3f + h->col.b[1] * 0.59f + h->col.b[2] * 0.11f);
        h->col.b[0] = l;
        h->col.b[1] = l;
        h->col.b[2] = l;
    }
    asm volatile(".set noreorder\n.set noat\n"
        "move $2,%[r_t7]\n"
        "pextlb $2,$0,$2\n"
        "pextlh $2,$0,$2\n"
        "qmtc2 $2,$vf31\n"
        "lui $3,0x3c00\n"
        "pextlw $3,$3,$3\n"
        "pextlw $3,$3,$3\n"
        "qmtc2 $3,$vf30\n"
        "vitof0.wxyz $vf31,$vf31\n"
        "vmul.wxyz $vf31,$vf31,$vf30\n"
        "sqc2 $vf31,848(%[r_s3])\n"
        ".set at\n.set reorder"
        :
        : [r_t7] "r" (h->col.w), [r_s3] "r" (w)
        : "$2", "$3", "memory");
    asm volatile(".set noreorder\n.set noat\n"
        "lw $2,0(%[r_t6])\n"
        "pextlb $2,$0,$2\n"
        "pextlh $2,$0,$2\n"
        "qmtc2 $2,$vf31\n"
        "vitof0.wxyz $vf31,$vf31\n"
        "sqc2 $vf31,880(%[r_s3])\n"
        ".set at\n.set reorder"
        :
        : [r_t6] "r" (&h->col2), [r_s3] "r" (w)
        : "$2", "memory");
    nrmOut = h->vtx + m->nvtx * 16;
    asm("" : "+r"(nrmOut));
    w->nrmOut = nrmOut;
    vtxOut = h->vtx;
    w->vtxOut = vtxOut;
    asm volatile("" ::: "memory");
    flags = h->flags;
    if (!(flags & 0x40)) {
        {
            register void* mv asm("$2");
            register s32 nv asm("$10");
            register u64 pv asm("$8");
            register void* m68 asm("$2");
            asm volatile(".set noreorder\n.set noat\n"
                "vmove.wxyz $vf28,$vf0\n"
                ".set at\n"
                "dli $9,0xffffffff\n"
                ".set noat\n"
                ".set at\n.set reorder"
                :
                :
                : "$9", "memory");
            mv = h->mtx32;
            asm volatile(".set noreorder\n.set noat\n"
                "lqc2 $vf24,0(%[r_v0])\n"
                "lqc2 $vf25,16(%[r_v0])\n"
                "lqc2 $vf26,32(%[r_v0])\n"
                "lqc2 $vf27,48(%[r_v0])\n"
                ".set at\n.set reorder"
                :
                : [r_v0] "r" (mv)
                : "memory");
            nv = (u16)m->nvtx;
            pv = (u32)h->pos;
            m68 = h->m68;
            asm volatile(".set noreorder\n.set noat\n"
                "bnez %[r_v0],1f\n"
                "lwu $7,916(%[r_s3])\n"
                "lw %[r_v0],32(%[r_s6])\n"
                "sw %[r_v0],68(%[r_s6])\n"
                "blez %[r_t2],2f\n"
                "5:\n"
                "lh %[r_v0],4(%[r_t0])\n"
                "and %[r_v0],%[r_v0],$9\n"
                "lh $3,2(%[r_t0])\n"
                "lh $4,0(%[r_t0])\n"
                "and $4,$4,$9\n"
                "dsll32 $3,$3,0x0\n"
                "or $3,$3,$4\n"
                "pcpyld %[r_v0],%[r_v0],$3\n"
                "qmtc2 %[r_v0],$vf29\n"
                "vitof0.xyz $vf28,$vf29\n"
                "vmulax.wxyz ACC,$vf24,$vf28x\n"
                "vmadday.wxyz ACC,$vf25,$vf28y\n"
                "vmaddaz.wxyz ACC,$vf26,$vf28z\n"
                "vmaddw.wxyz $vf31,$vf27,$vf28w\n"
                "vnop\n"
                "vnop\n"
                "vnop\n"
                "vdiv Q,$vf0w,$vf31w\n"
                "cfc2.ni %[r_v0],$vi17\n"
                "andi %[r_v0],%[r_v0],0x11\n"
                "beqz %[r_v0],3f\n"
                "sqc2 $vf0,0($7)\n"
                "b 4f\n"
                "3:\n"
                "vwaitq\n"
                "vmulq.xyz $vf29,$vf31,Q\n"
                "vmulq.w $vf29,$vf0,Q\n"
                "sqc2 $vf29,0($7)\n"
                "4:\n"
                "addi %[r_t2],%[r_t2],-1\n"
                "addiu %[r_t0],%[r_t0],6\n"
                "bgtz %[r_t2],5b\n"
                "addiu $7,$7,16\n"
                "b 2f\n"
                "nop\n"
                "1:\n"
                "lqc2 $vf20,0(%[r_v0])\n"
                "lqc2 $vf21,16(%[r_v0])\n"
                "lqc2 $vf22,32(%[r_v0])\n"
                "lqc2 $vf23,48(%[r_v0])\n"
                "blez %[r_t2],2f\n"
                "8:\n"
                "lh %[r_v0],4(%[r_t0])\n"
                "and %[r_v0],%[r_v0],$9\n"
                "lh $3,2(%[r_t0])\n"
                "lh $4,0(%[r_t0])\n"
                "and $4,$4,$9\n"
                "dsll32 $3,$3,0x0\n"
                "or $3,$3,$4\n"
                "pcpyld %[r_v0],%[r_v0],$3\n"
                "qmtc2 %[r_v0],$vf29\n"
                "vitof0.xyz $vf28,$vf29\n"
                "vmulax.wxyz ACC,$vf24,$vf28x\n"
                "vmadday.wxyz ACC,$vf25,$vf28y\n"
                "vmaddaz.wxyz ACC,$vf26,$vf28z\n"
                "vmaddw.wxyz $vf31,$vf27,$vf28w\n"
                "vnop\n"
                "vnop\n"
                "vnop\n"
                "vdiv Q,$vf0w,$vf31w\n"
                "cfc2.ni %[r_v0],$vi17\n"
                "andi %[r_v0],%[r_v0],0x11\n"
                "beqz %[r_v0],6f\n"
                "sqc2 $vf0,0($7)\n"
                "b 7f\n"
                "6:\n"
                "vmulax.wxyz ACC,$vf20,$vf28x\n"
                "vmadday.wxyz ACC,$vf21,$vf28y\n"
                "vmaddaz.wxyz ACC,$vf22,$vf28z\n"
                "vmaddw.wxyz $vf30,$vf23,$vf28w\n"
                "vwaitq\n"
                "vmulq.xyz $vf29,$vf31,Q\n"
                "vmulq.w $vf29,$vf0,Q\n"
                "vdiv Q,$vf0w,$vf30w\n"
                "vwaitq\n"
                "vmulq.z $vf29,$vf30,Q\n"
                "sqc2 $vf29,0($7)\n"
                "7:\n"
                "addi %[r_t2],%[r_t2],-1\n"
                "addiu %[r_t0],%[r_t0],6\n"
                "bgtz %[r_t2],8b\n"
                "addiu $7,$7,16\n"
                "2:\n"
                ".set at\n.set reorder"
                : [r_t2] "+r" (nv), [r_t0] "+r" (pv), [r_v0] "+r" (m68)
                : [r_s6] "r" (h), [r_s3] "r" (w)
                : "$3", "$4", "$7", "memory");
        }
        if (m->nnrm != 0) {
            u128 mtx[4];
            register u8* o asm("$17");
            register s32 n asm("$24");
            register u8* p asm("$15");
            if (!(flags & 0x20)) {
                o = nrmOut;
                func_00224600(mtx, h->m40, h->m44);
                asm volatile(".set noreorder\n.set noat\n"
                    "lqc2 $vf20,0(%[r_sp])\n"
                    "lqc2 $vf21,16(%[r_sp])\n"
                    "lqc2 $vf22,32(%[r_sp])\n"
                    "lqc2 $vf23,48(%[r_sp])\n"
                    ".set at\n.set reorder"
                    :
                    : [r_sp] "r" (mtx)
                    : "memory");
                asm volatile(".set noreorder\n.set noat\n"
                    "lqc2 $vf24,0(%[r_t7])\n"
                    "lqc2 $vf25,16(%[r_t7])\n"
                    "lqc2 $vf26,32(%[r_t7])\n"
                    "lqc2 $vf27,48(%[r_t7])\n"
                    ".set at\n.set reorder"
                    :
                    : [r_t7] "r" (h->mtx36)
                    : "memory");
                n = m->nnrm;
                p = nrm;
            top:
                if (n <= 0) goto out;
                asm volatile(".set noreorder\n.set noat\n"
                    ".set at\n"
                    "dli $9,0xffffffff\n"
                    ".set noat\n"
                    "li $6,4096\n"
                    "lh $7,4(%[r_t7])\n"
                    "and $7,$7,$9\n"
                    "dsll32 $6,$6,0x0\n"
                    "or $6,$6,$7\n"
                    "lh $7,2(%[r_t7])\n"
                    "lh $8,0(%[r_t7])\n"
                    "and $8,$8,$9\n"
                    "dsll32 $7,$7,0x0\n"
                    "or $7,$7,$8\n"
                    "pcpyld $6,$6,$7\n"
                    "qmtc2 $6,$vf29\n"
                    "vitof12.wxyz $vf30,$vf29\n"
                    "vsub.wxyz $vf31,$vf31,$vf31\n"
                    "vmulax.wxyz ACC,$vf20,$vf30x\n"
                    "vmadday.wxyz ACC,$vf21,$vf30y\n"
                    "vmaddaz.wxyz ACC,$vf22,$vf30z\n"
                    "vmaddw.wxyz $vf30,$vf23,$vf30w\n"
                    "vmax.wxyz $vf30,$vf30,$vf31\n"
                    "vmulax.wxyz ACC,$vf24,$vf30x\n"
                    "vmadday.wxyz ACC,$vf25,$vf30y\n"
                    "vmaddaz.wxyz ACC,$vf26,$vf30z\n"
                    "vmaddw.wxyz $vf30,$vf27,$vf30w\n"
                    "vmax.wxyz $vf30,$vf30,$vf31\n"
                    "sqc2 $vf30,0(%[r_s1])\n"
                    ".set at\n.set reorder"
                    :
                    : [r_t7] "r" (p), [r_s1] "r" (o)
                    : "$6", "$7", "$8", "$9", "memory");
                o += 16;
                p += 6;
                n--;
                goto top;
            } else {
                vtx = vtxOut;
                nout = nrmOut;
                goto common;
            }
        }
    out:
        vtx = w->vtxOut;
        nout = w->nrmOut;
    } else {
        u8* o2;
        register s32 n asm("$16");
        register void* pa asm("$12");
        register void* pb asm("$15");
        register void* pc asm("$14");
        register void* pd asm("$13");
        register u8* pp asm("$24");
        register u64 mk asm("$11");
        register u64 one asm("$10");
        vtx = w->vtxOut;
        nout = w->nrmOut;
        pa = h->mtx32;
        fl = (u32)vtx;
        asm volatile("");
        n = m->nvtx;
        o2 = nout;
        pb = h->mtx36;
        pc = h->m40;
        pd = h->m44;
        asm volatile(".set noreorder\n.set noat\n"
            "lqc2 $vf16,0(%[r_t4])\n"
            "lqc2 $vf17,16(%[r_t4])\n"
            "lqc2 $vf18,32(%[r_t4])\n"
            "lqc2 $vf19,48(%[r_t4])\n"
            "lqc2 $vf20,0(%[r_t7])\n"
            "lqc2 $vf21,16(%[r_t7])\n"
            "lqc2 $vf22,32(%[r_t7])\n"
            "lqc2 $vf23,48(%[r_t7])\n"
            "lqc2 $vf24,0(%[r_t6])\n"
            "lqc2 $vf25,16(%[r_t6])\n"
            "lqc2 $vf26,32(%[r_t6])\n"
            "lqc2 $vf27,48(%[r_t6])\n"
            "lqc2 $vf28,0(%[r_t5])\n"
            "lqc2 $vf29,16(%[r_t5])\n"
            "lqc2 $vf30,32(%[r_t5])\n"
            "lqc2 $vf31,48(%[r_t5])\n"
            "vmul.xyz $vf1,$vf28,$vf28\n"
            "vaddy.x $vf1,$vf1,$vf1y\n"
            "vaddz.x $vf1,$vf1,$vf1z\n"
            "vsqrt Q,$vf1x\n"
            "vwaitq\n"
            "vaddq.x $vf1,$vf0,Q\n"
            "vdiv Q,$vf0w,$vf1x\n"
            "vsub.wxyz $vf2,$vf0,$vf0\n"
            "vwaitq\n"
            "vmulq.xyz $vf12,$vf28,Q\n"
            "vmul.xyz $vf1,$vf29,$vf29\n"
            "vaddy.x $vf1,$vf1,$vf1y\n"
            "vaddz.x $vf1,$vf1,$vf1z\n"
            "vsqrt Q,$vf1x\n"
            "vwaitq\n"
            "vaddq.x $vf1,$vf0,Q\n"
            "vdiv Q,$vf0w,$vf1x\n"
            "vsub.wxyz $vf2,$vf0,$vf0\n"
            "vwaitq\n"
            "vmulq.xyz $vf13,$vf29,Q\n"
            "vmul.xyz $vf1,$vf30,$vf30\n"
            "vaddy.x $vf1,$vf1,$vf1y\n"
            "vaddz.x $vf1,$vf1,$vf1z\n"
            "vsqrt Q,$vf1x\n"
            "vwaitq\n"
            "vaddq.x $vf1,$vf0,Q\n"
            "vdiv Q,$vf0w,$vf1x\n"
            "vsub.wxyz $vf2,$vf0,$vf0\n"
            "vwaitq\n"
            "vmulq.xyz $vf14,$vf30,Q\n"
            ".set at\n"
            "dli %[r_t3],0xffffffff\n"
            ".set noat\n"
            "li %[r_t2],1\n"
            "dsll32 %[r_t2],%[r_t2],0x0\n"
            ".set at\n.set reorder"
            : [r_t3] "=r" (mk), [r_t2] "=r" (one)
            : [r_t4] "r" (pa), [r_t7] "r" (pb), [r_t6] "r" (pc), [r_t5] "r" (pd)
            : "memory");
        pp = pos;
        for (; n > 0; n--) {
            asm volatile(".set noreorder\n.set noat\n"
                "lh $6,4(%[r_t8])\n"
                "lh $7,2(%[r_t8])\n"
                "lh $8,0(%[r_t8])\n"
                "and $6,$6,%[r_t3]\n"
                "or $6,%[r_t2],$6\n"
                "and $8,$8,%[r_t3]\n"
                "dsll32 $7,$7,0x0\n"
                "or $7,$7,$8\n"
                "pcpyld $6,$6,$7\n"
                "qmtc2 $6,$vf1\n"
                "vitof0.wxyz $vf1,$vf1\n"
                "vmulax.wxyz ACC,$vf28,$vf1x\n"
                "vmadday.wxyz ACC,$vf29,$vf1y\n"
                "vmaddaz.wxyz ACC,$vf30,$vf1z\n"
                "vmaddw.wxyz $vf2,$vf31,$vf1w\n"
                "vsub.xyz $vf8,$vf24,$vf2\n"
                "vsub.xyz $vf9,$vf25,$vf2\n"
                "vsub.xyz $vf10,$vf26,$vf2\n"
                "vsub.xyz $vf11,$vf27,$vf2\n"
                "vmul.xyz $vf4,$vf8,$vf8\n"
                "vmul.xyz $vf5,$vf9,$vf9\n"
                "vmul.xyz $vf6,$vf10,$vf10\n"
                "vmul.xyz $vf7,$vf11,$vf11\n"
                "vaddy.x $vf4,$vf4,$vf4y\n"
                "vaddy.x $vf5,$vf5,$vf5y\n"
                "vaddy.x $vf6,$vf6,$vf6y\n"
                "vaddy.x $vf7,$vf7,$vf7y\n"
                "vaddz.x $vf4,$vf4,$vf4z\n"
                "vaddz.x $vf5,$vf5,$vf5z\n"
                "vaddz.x $vf6,$vf6,$vf6z\n"
                "vaddz.x $vf7,$vf7,$vf7z\n"
                "vsub.wxyz $vf3,$vf3,$vf3\n"
                "vdiv Q,$vf0w,$vf4x\n"
                "vmulw.xyz $vf8,$vf8,$vf24w\n"
                "vwaitq\n"
                "vmulq.xyz $vf8,$vf8,Q\n"
                "vdiv Q,$vf0w,$vf5x\n"
                "vmulw.xyz $vf9,$vf9,$vf25w\n"
                "vwaitq\n"
                "vmulq.xyz $vf9,$vf9,Q\n"
                "vdiv Q,$vf0w,$vf6x\n"
                "vmulw.xyz $vf10,$vf10,$vf26w\n"
                "vwaitq\n"
                "vmulq.xyz $vf10,$vf10,Q\n"
                "vdiv Q,$vf0w,$vf7x\n"
                "vmulw.xyz $vf11,$vf11,$vf27w\n"
                "vwaitq\n"
                "vmulq.xyz $vf11,$vf11,Q\n"
                "vmove.w $vf8,$vf3\n"
                "vmove.w $vf9,$vf3\n"
                "vmove.w $vf10,$vf3\n"
                "vmove.w $vf11,$vf3\n"
                "qmfc2 $2,$vf8\n"
                "qmfc2 $3,$vf9\n"
                "qmfc2 $4,$vf10\n"
                "qmfc2 $5,$vf11\n"
                "pextlw $6,$3,$2\n"
                "pextuw $7,$3,$2\n"
                "pextlw $8,$5,$4\n"
                "pextuw $9,$5,$4\n"
                "pcpyld $2,$8,$6\n"
                "pcpyud $3,$6,$8\n"
                "pcpyld $4,$9,$7\n"
                "pcpyud $5,$7,$9\n"
                "qmtc2 $2,$vf8\n"
                "qmtc2 $3,$vf9\n"
                "qmtc2 $4,$vf10\n"
                "qmtc2 $5,$vf11\n"
                "vmulax.wxyz ACC,$vf8,$vf12x\n"
                "vmadday.wxyz ACC,$vf9,$vf12y\n"
                "vmaddz.wxyz $vf4,$vf10,$vf12z\n"
                "vmulax.wxyz ACC,$vf8,$vf13x\n"
                "vmadday.wxyz ACC,$vf9,$vf13y\n"
                "vmaddz.wxyz $vf5,$vf10,$vf13z\n"
                "vmulax.wxyz ACC,$vf8,$vf14x\n"
                "vmadday.wxyz ACC,$vf9,$vf14y\n"
                "vmaddz.wxyz $vf6,$vf10,$vf14z\n"
                "vmulax.wxyz ACC,$vf16,$vf1x\n"
                "vmadday.wxyz ACC,$vf17,$vf1y\n"
                "vmaddaz.wxyz ACC,$vf18,$vf1z\n"
                "vmaddw.wxyz $vf2,$vf19,$vf1w\n"
                "vdiv Q,$vf0w,$vf2w\n"
                "vwaitq\n"
                "vmulq.xyz $vf2,$vf2,Q\n"
                "vmulq.w $vf2,$vf0,Q\n"
                "sqc2 $vf2,0(%[r_s2])\n"
                "lh $6,4(%[r_s7])\n"
                "lh $7,2(%[r_s7])\n"
                "lh $8,0(%[r_s7])\n"
                "and $6,$6,%[r_t3]\n"
                "or $6,%[r_t2],$6\n"
                "and $8,$8,%[r_t3]\n"
                "dsll32 $7,$7,0x0\n"
                "or $7,$7,$8\n"
                "pcpyld $6,$6,$7\n"
                "qmtc2 $6,$vf1\n"
                "vitof12.wxyz $vf1,$vf1\n"
                "vsub.wxyz $vf3,$vf3,$vf3\n"
                "vmulax.wxyz ACC,$vf4,$vf1x\n"
                "vmadday.wxyz ACC,$vf5,$vf1y\n"
                "vmaddaz.wxyz ACC,$vf6,$vf1z\n"
                "vmaddw.wxyz $vf1,$vf11,$vf1w\n"
                "vmax.wxyz $vf1,$vf1,$vf3\n"
                "vmulax.wxyz ACC,$vf20,$vf1x\n"
                "vmadday.wxyz ACC,$vf21,$vf1y\n"
                "vmaddaz.wxyz ACC,$vf22,$vf1z\n"
                "vmaddw.wxyz $vf1,$vf23,$vf1w\n"
                "vmax.wxyz $vf1,$vf1,$vf3\n"
                "sqc2 $vf1,0(%[r_s1])\n"
                "addiu %[r_t8],%[r_t8],6\n"
                "addiu %[r_s2],%[r_s2],16\n"
                "addiu %[r_s7],%[r_s7],6\n"
                "addiu %[r_s1],%[r_s1],16\n"
                ".set at\n.set reorder"
                : [r_t8] "+r" (pp), [r_s7] "+r" (nrm), [r_s2] "+r" (fl), [r_s1] "+r" (o2)
                : [r_t3] "r" (mk), [r_t2] "r" (one)
                : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "memory");
        }
    }
common:
    {
    tmp = m->primOff;
    w->gifTag = 0x5000000000008001ULL;
    w->gifRegs = 0xeeeeeULL;
    w->r296 = 6;
    asm volatile("");
    prim = (Prim*)m;
    prim = (Prim*)((u8*)prim + tmp);
    }
    if (h->alpha.h != 0) {
        w->alpha0 = h->alpha.b[0];
        w->alpha1 = h->alpha.b[1];
    } else {
        w->alpha0 = m->alpha0;
        w->alpha1 = m->alpha1;
    }
    {
        register u128* tp asm("$15");
        tp = ppp_gs_fogcol_packet;
        asm("" : "+r"(tp));
        {
            register u64 c66 asm("$14") = 66;
            w->r312 = c66;
        }
        w->q320 = tp[4];
        tp = D_01da8bb0;
        asm("" : "+r"(tp));
        w->q336 = tp[3];
    }
    if (m->flags & 4) {
        w->d352 = 0;
    } else {
        w->d352 = 5;
    }
    w->d360 = 8;
    asm volatile(".set noreorder\n.set noat\n"
        "lqc2 $vf27,48(%[r_t6])\n"
        "lqc2 $vf28,64(%[r_t6])\n"
        "lqc2 $vf29,80(%[r_t6])\n"
        ".set at\n.set reorder"
        :
        : [r_t6] "r" (D_00359970)
        : "memory");
    w->m384 = dma_pri_list256;
    DMA_WAIT();
    for (;;) {
        register s32 n asm("$24");
        s32 type;
        s32 tsw = prim->type; switch (tsw) {
        case 0:
        case 1:
            w->dmaTag = 0x20000009;
            w->primTag.d = 0x8025c00000008001ULL;
            w->primRegs = 0x414141ee;
            n = prim->count;
            ppp_perf_counters.c[1] += n;
            if (prim->type != 1) {
                prim = (Prim*)((u8*)prim + 16);
                asm volatile(".set noreorder\n.set noat\n"
                    "sq $16,1008(%[r_s3])\n"
                    "sq $17,992(%[r_s3])\n"
                    "sq $18,976(%[r_s3])\n"
                    ".set at\n.set reorder"
                    :
                    : [r_s3] "r" (w)
                    : "$17", "$18", "memory");
                {
                    register u8* vp asm("$17");
                    register u32 q asm("$2");
                    fl = w->hdr.flags;
                    vp = vtx;
                    vtxOut = (u8*)4096;
                    {
                        register u64 mlo asm("$10");
                        register u64 mqw asm("$11");
                        asm volatile("");
                        mlo = -65536;
                        asm("" : "+r"(mlo));
                        mlo >>= 32;
                        mqw = (mlo << 32) | mlo;
                        asm volatile(".set noreorder\n.set noat\n"
                            "pcpyld %[r_t3],%[r_t2],%[r_t3]\n"
                            ".set at\n.set reorder"
                            : [r_t3] "+r" (mqw)
                            : [r_t2] "r" (mlo)
                            : "memory");
                    }
                    q = (w->primTag.b[7] >> 4) + 2;
                    w->vtxQw = q;
                    q <<= 4;
                    w->vtxBytes = q;
                    asm volatile("");
                    {
                        s32 k;
                        register u32 c asm("$2");
                        k = 0;
                        c = 0x1000000;
                        asm volatile(".set noreorder\n.set noat\n"
                            ".set at\n"
                            "li $3,0xffffffff\n"
                            ".set noat\n"
                            "pextlb %[r_v0],$0,%[r_v0]\n"
                            "pextlh %[r_v0],$0,%[r_v0]\n"
                            "pextlb $3,$0,$3\n"
                            "pextlh $3,$0,$3\n"
                            "qmtc2 %[r_v0],$vf19\n"
                            "qmtc2 $3,$vf20\n"
                            "vitof0.wxyz $vf19,$vf19\n"
                            "vitof0.wxyz $vf20,$vf20\n"
                            "8:\n"
                            "beqz %[r_t8],1f\n"
                            "andi %[r_t5],%[r_t5],0x1\n"
                            "sll $3,%[r_t5],0xc\n"
                            "add $15,%[r_s3],$3\n"
                            "addi $15,$15,2048\n"
                            "move $14,$0\n"
                            "7:\n"
                            "move $9,$0\n"
                            "lhu %[r_v0],12(%[r_t9])\n"
                            "lhu $3,14(%[r_t9])\n"
                            "lhu $4,16(%[r_t9])\n"
                            "dsll %[r_v0],%[r_v0],0x4\n"
                            "dsll $3,$3,0x4\n"
                            "dsll $4,$4,0x4\n"
                            "add %[r_v0],%[r_v0],%[r_s1]\n"
                            "add $3,$3,%[r_s1]\n"
                            "add $4,$4,%[r_s1]\n"
                            "lqc2 $vf15,0(%[r_v0])\n"
                            "lqc2 $vf16,0($3)\n"
                            "lqc2 $vf17,0($4)\n"
                            "andi %[r_v0],%[r_s2],0x10\n"
                            "beqz %[r_v0],2f\n"
                            "nop\n"
                            "vsub.wxyz $vf7,$vf15,$vf16\n"
                            "vsub.wxyz $vf8,$vf17,$vf16\n"
                            "vopmula.xyz ACC,$vf7,$vf8\n"
                            "vopmsub.xyz $vf9,$vf8,$vf7\n"
                            "vftoi4.z $vf9,$vf9\n"
                            "qmfc2 $6,$vf9\n"
                            "pextuw %[r_v0],$0,$6\n"
                            "sll %[r_v0],%[r_v0],0x0\n"
                            "bgez %[r_v0],3f\n"
                            "nop\n"
                            "2:\n"
                            "move $8,$0\n"
                            "vsub.xyz $vf1,$vf15,$vf27\n"
                            "vsub.xyz $vf2,$vf16,$vf27\n"
                            "vsub.xyz $vf3,$vf17,$vf27\n"
                            "vnop\n"
                            "vmax.xyz $vf5,$vf1,$vf2\n"
                            "vmax.xyz $vf5,$vf5,$vf3\n"
                            "vmini.xyz $vf6,$vf1,$vf2\n"
                            "vmini.xyz $vf6,$vf6,$vf3\n"
                            "vclipw.xy $vf5,$vf28w\n"
                            "vclipw.xy $vf6,$vf28w\n"
                            "vclipw.xy $vf5,$vf29w\n"
                            "vclipw.xy $vf6,$vf29w\n"
                            ".set at\n"
                            "li %[r_v0],0x28514a\n"
                            ".set noat\n"
                            "li $3,2064\n"
                            "vnop\n"
                            "vnop\n"
                            "vnop\n"
                            "vnop\n"
                            "cfc2.ni $4,$vi18\n"
                            "vclipw.z $vf5,$vf27w\n"
                            "vclipw.z $vf6,$vf27w\n"
                            "and $4,$4,%[r_v0]\n"
                            "bnez $4,3f\n"
                            "nop\n"
                            "vnop\n"
                            "vnop\n"
                            "vnop\n"
                            "vnop\n"
                            "cfc2.ni $4,$vi18\n"
                            "and $4,$4,$3\n"
                            "bnez $4,3f\n"
                            "nop\n"
                            "qmfc2 $6,$vf21\n"
                            "lw %[r_v0],0(%[r_t9])\n"
                            "lw $3,4(%[r_t9])\n"
                            "lw $4,8(%[r_t9])\n"
                            "pextlb %[r_v0],$0,%[r_v0]\n"
                            "pextlb $3,$0,$3\n"
                            "pextlb $4,$0,$4\n"
                            "pextlh %[r_v0],$0,%[r_v0]\n"
                            "pextlh $3,$0,$3\n"
                            "pextlh $4,$0,$4\n"
                            "qmtc2 %[r_v0],$vf4\n"
                            "qmtc2 $3,$vf5\n"
                            "qmtc2 $4,$vf6\n"
                            "lqc2 $vf9,880(%[r_s3])\n"
                            "lqc2 $vf10,848(%[r_s3])\n"
                            "vitof0.wxyz $vf4,$vf4\n"
                            "vitof0.wxyz $vf5,$vf5\n"
                            "vitof0.wxyz $vf6,$vf6\n"
                            "vmul.wxyz $vf1,$vf4,$vf10\n"
                            "vmul.wxyz $vf2,$vf5,$vf10\n"
                            "vmul.wxyz $vf3,$vf6,$vf10\n"
                            "vadd.wxyz $vf1,$vf1,$vf9\n"
                            "vadd.wxyz $vf2,$vf2,$vf9\n"
                            "vadd.wxyz $vf3,$vf3,$vf9\n"
                            "vmini.wxyz $vf1,$vf1,$vf20\n"
                            "vmini.wxyz $vf2,$vf2,$vf20\n"
                            "vmini.wxyz $vf3,$vf3,$vf20\n"
                            "vmax.wxyz $vf1,$vf1,$vf19\n"
                            "vmax.wxyz $vf2,$vf2,$vf19\n"
                            "vmax.wxyz $vf3,$vf3,$vf19\n"
                            "vftoi0.wxyz $vf1,$vf1\n"
                            "vftoi0.wxyz $vf2,$vf2\n"
                            "vftoi0.wxyz $vf3,$vf3\n"
                            "sqc2 $vf1,64($15)\n"
                            "sqc2 $vf2,96($15)\n"
                            "sqc2 $vf3,128($15)\n"
                            "vftoi4.xyz $vf15,$vf15\n"
                            "vftoi4.xyz $vf16,$vf16\n"
                            "vftoi4.xyz $vf17,$vf17\n"
                            "qmfc2 %[r_v0],$vf15\n"
                            "qmfc2 $3,$vf16\n"
                            "qmfc2 $4,$vf17\n"
                            "pand %[r_v0],%[r_v0],$11\n"
                            "pand $3,$3,$11\n"
                            "pand $4,$4,$11\n"
                            "sq %[r_v0],80($15)\n"
                            "sq $3,112($15)\n"
                            "sq $4,144($15)\n"
                            "paddw %[r_v0],%[r_v0],$3\n"
                            "paddw %[r_v0],%[r_v0],$4\n"
                            "pexew %[r_v0],%[r_v0]\n"
                            "li $3,0x9000\n"
                            "pdivw %[r_v0],$3\n"
                            "lq $3,256(%[r_s3])\n"
                            "lq $4,496(%[r_s3])\n"
                            "lq $6,304(%[r_s3])\n"
                            "lq %[r_v0],352(%[r_s3])\n"
                            "sq $3,0($15)\n"
                            "sq $4,16($15)\n"
                            "sq $6,32($15)\n"
                            "sq %[r_v0],48($15)\n"
                            "pmflo %[r_v0]\n"
                            "sltiu $3,%[r_v0],256\n"
                            "bnez $3,4f\n"
                            "slt $4,%[r_v0],$0\n"
                            "bnez $4,5f\n"
                            "li %[r_v0],255\n"
                            "b 4f\n"
                            "nop\n"
                            "5:\n"
                            "move %[r_v0],$0\n"
                            "4:\n"
                            "lhu $6,704(%[r_s3])\n"
                            "multu $6,$14\n"
                            "sll %[r_v0],%[r_v0],0x4\n"
                            "lw $3,384(%[r_s3])\n"
                            "add %[r_v0],$3,%[r_v0]\n"
                            "sll $5,$14,0x2\n"
                            "add $5,$5,%[r_s3]\n"
                            "sw %[r_v0],576($5)\n"
                            "lw $3,8(%[r_v0])\n"
                            "mflo $6\n"
                            "lw $7,820(%[r_s3])\n"
                            "add $7,$7,$6\n"
                            "sw $15,8(%[r_v0])\n"
                            "addiu %[r_v0],%[r_v0],16\n"
                            "sw $7,4($3)\n"
                            "sw %[r_v0],4($15)\n"
                            "addi $15,$15,160\n"
                            "addi $14,$14,1\n"
                            "3:\n"
                            "addi %[r_t8],%[r_t8],-1\n"
                            "addi %[r_v0],$14,-8\n"
                            "addi %[r_t9],%[r_t9],20\n"
                            "bgez %[r_v0],6f\n"
                            "addi $3,$3,1\n"
                            "bgtz %[r_t8],7b\n"
                            "nop\n"
                            "6:\n"
                            "lw %[r_v0],480(%[r_s3])\n"
                            "add %[r_v0],%[r_v0],$14\n"
                            "sw %[r_v0],480(%[r_s3])\n"
                            "beqz $14,8b\n"
                            "sll $4,%[r_t5],0xc\n"
                            "add $4,%[r_s3],$4\n"
                            "addi $4,$4,2048\n"
                            "move %[r_v0],$14\n"
                            "lhu $3,704(%[r_s3])\n"
                            "addi $7,%[r_s3],576\n"
                            "lw $5,820(%[r_s3])\n"
                            "9:\n"
                            "addi %[r_v0],%[r_v0],-1\n"
                            "lw $6,0($7)\n"
                            "sw $5,8($6)\n"
                            "addiu $7,$7,4\n"
                            "add $5,$5,$3\n"
                            "bgtz %[r_v0],9b\n"
                            "nop\n"
                            ".set at\n"
                            "li %[r_v0],0x1000d000\n"
                            ".set noat\n"
                            "10:\n"
                            "lw $3,0(%[r_v0])\n"
                            "nop\n"
                            "nop\n"
                            "nop\n"
                            "nop\n"
                            "andi $3,$3,0x100\n"
                            "bne $0,$3,10b\n"
                            "lhu $6,706(%[r_s3])\n"
                            "multu $6,$14\n"
                            "sw $4,128(%[r_v0])\n"
                            "lw $5,820(%[r_s3])\n"
                            "sw $5,16(%[r_v0])\n"
                            "mflo $6\n"
                            "sw $6,32(%[r_v0])\n"
                            "sll $6,$6,0x4\n"
                            "add $6,$6,$5\n"
                            "sw $6,820(%[r_s3])\n"
                            "li $4,256\n"
                            "sw $4,0(%[r_v0])\n"
                            "b 8b\n"
                            "addi %[r_t5],%[r_t5],1\n"
                            "1:\n"
                            ".set at\n.set reorder"
                            : [r_t9] "+r" (prim), [r_t8] "+r" (n), [r_s2] "+r" (fl), [r_s1] "+r" (vp), [r_t4] "+r" (vtxOut), [r_t5] "+r" (k), [r_v0] "+r" (c)
                            : [r_s3] "r" (w), [r_s4] "r" (vtx)
                            : "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$14", "$15", "memory");
                    }
                    DMA_WAIT();
                    asm volatile(".set noreorder\n.set noat\n"
                        "lq $18,976(%[r_s3])\n"
                        "lq $17,992(%[r_s3])\n"
                        "lq $16,1008(%[r_s3])\n"
                        ".set at\n.set reorder"
                        :
                        : [r_s3] "r" (w)
                        : "$16", "$17", "$18", "memory");
                }
            } else {
                prim = (Prim*)((u8*)prim + 16);
                asm volatile(".set noreorder\n.set noat\n"
                    "sq $16,1008(%[r_s3])\n"
                    "sq $17,992(%[r_s3])\n"
                    "sq $18,976(%[r_s3])\n"
                    ".set at\n.set reorder"
                    :
                    : [r_s3] "r" (w)
                    : "$17", "$18", "memory");
                {
                    register u8* vp asm("$17");
                    register u32 q asm("$2");
                    fl = w->hdr.flags;
                    vp = vtx;
                    vtxOut = (u8*)4096;
                    {
                        register u64 mlo asm("$10");
                        register u64 mqw asm("$11");
                        asm volatile("");
                        mlo = -65536;
                        asm("" : "+r"(mlo));
                        mlo >>= 32;
                        mqw = (mlo << 32) | mlo;
                        asm volatile(".set noreorder\n.set noat\n"
                            "pcpyld %[r_t3],%[r_t2],%[r_t3]\n"
                            ".set at\n.set reorder"
                            : [r_t3] "+r" (mqw)
                            : [r_t2] "r" (mlo)
                            : "memory");
                    }
                    q = (w->primTag.b[7] >> 4) + 2;
                    w->vtxQw = q;
                    q <<= 4;
                    w->vtxBytes = q;
                    asm volatile("");
                    {
                        s32 k;
                        register u32 c asm("$2");
                        k = 0;
                        c = 0x1000000;
                        asm volatile(".set noreorder\n.set noat\n"
                            ".set at\n"
                            "li $3,0xffffffff\n"
                            ".set noat\n"
                            "pextlb %[r_v0],$0,%[r_v0]\n"
                            "pextlh %[r_v0],$0,%[r_v0]\n"
                            "pextlb $3,$0,$3\n"
                            "pextlh $3,$0,$3\n"
                            "qmtc2 %[r_v0],$vf19\n"
                            "qmtc2 $3,$vf20\n"
                            "vitof0.wxyz $vf19,$vf19\n"
                            "vitof0.wxyz $vf20,$vf20\n"
                            "8:\n"
                            "beqz %[r_t8],1f\n"
                            "andi %[r_t5],%[r_t5],0x1\n"
                            "sll $3,%[r_t5],0xc\n"
                            "add $15,%[r_s3],$3\n"
                            "addi $15,$15,2048\n"
                            "move $14,$0\n"
                            "7:\n"
                            "lhu %[r_v0],12(%[r_t9])\n"
                            "lhu $3,14(%[r_t9])\n"
                            "lhu $4,16(%[r_t9])\n"
                            "dsll %[r_v0],%[r_v0],0x4\n"
                            "dsll $3,$3,0x4\n"
                            "dsll $4,$4,0x4\n"
                            "add %[r_v0],%[r_v0],%[r_s1]\n"
                            "add $3,$3,%[r_s1]\n"
                            "add $4,$4,%[r_s1]\n"
                            "lqc2 $vf15,0(%[r_v0])\n"
                            "lqc2 $vf16,0($3)\n"
                            "lqc2 $vf17,0($4)\n"
                            "andi %[r_v0],%[r_s2],0x10\n"
                            "beqz %[r_v0],2f\n"
                            "nop\n"
                            "vsub.wxyz $vf7,$vf15,$vf16\n"
                            "vsub.wxyz $vf8,$vf17,$vf16\n"
                            "vopmula.xyz ACC,$vf7,$vf8\n"
                            "vopmsub.xyz $vf9,$vf8,$vf7\n"
                            "vftoi4.z $vf9,$vf9\n"
                            "qmfc2 $6,$vf9\n"
                            "pextuw %[r_v0],$0,$6\n"
                            "sll %[r_v0],%[r_v0],0x0\n"
                            "bgez %[r_v0],3f\n"
                            "nop\n"
                            "2:\n"
                            "vsub.xyz $vf1,$vf15,$vf27\n"
                            "vsub.xyz $vf2,$vf16,$vf27\n"
                            "vsub.xyz $vf3,$vf17,$vf27\n"
                            "vnop\n"
                            "vmax.xyz $vf5,$vf1,$vf2\n"
                            "vmax.xyz $vf5,$vf5,$vf3\n"
                            "vmini.xyz $vf6,$vf1,$vf2\n"
                            "vmini.xyz $vf6,$vf6,$vf3\n"
                            "vclipw.xy $vf5,$vf28w\n"
                            "vclipw.xy $vf6,$vf28w\n"
                            "vclipw.xy $vf5,$vf29w\n"
                            "vclipw.xy $vf6,$vf29w\n"
                            ".set at\n"
                            "li %[r_v0],0x28514a\n"
                            ".set noat\n"
                            "li $3,2064\n"
                            "vnop\n"
                            "vnop\n"
                            "vnop\n"
                            "vnop\n"
                            "cfc2.ni $4,$vi18\n"
                            "vclipw.z $vf5,$vf27w\n"
                            "vclipw.z $vf6,$vf27w\n"
                            "and $4,$4,%[r_v0]\n"
                            "bnez $4,3f\n"
                            "nop\n"
                            "vnop\n"
                            "vnop\n"
                            "vnop\n"
                            "vnop\n"
                            "cfc2.ni $4,$vi18\n"
                            "and $4,$4,$3\n"
                            "bnez $4,3f\n"
                            "nop\n"
                            "lhu %[r_v0],20(%[r_t9])\n"
                            "lhu $3,22(%[r_t9])\n"
                            "lhu $4,24(%[r_t9])\n"
                            "dsll %[r_v0],%[r_v0],0x4\n"
                            "dsll $3,$3,0x4\n"
                            "dsll $4,$4,0x4\n"
                            "add %[r_v0],%[r_v0],%[r_s5]\n"
                            "add $3,$3,%[r_s5]\n"
                            "add $4,$4,%[r_s5]\n"
                            "lqc2 $vf22,0(%[r_v0])\n"
                            "lqc2 $vf23,0($3)\n"
                            "lqc2 $vf24,0($4)\n"
                            "lw %[r_v0],0(%[r_t9])\n"
                            "lw $3,4(%[r_t9])\n"
                            "lw $4,8(%[r_t9])\n"
                            "pextlb %[r_v0],$0,%[r_v0]\n"
                            "pextlb $3,$0,$3\n"
                            "pextlb $4,$0,$4\n"
                            "pextlh %[r_v0],$0,%[r_v0]\n"
                            "pextlh $3,$0,$3\n"
                            "pextlh $4,$0,$4\n"
                            "qmtc2 %[r_v0],$vf1\n"
                            "qmtc2 $3,$vf2\n"
                            "qmtc2 $4,$vf3\n"
                            "vitof0.wxyz $vf1,$vf1\n"
                            "vitof0.wxyz $vf2,$vf2\n"
                            "vitof0.wxyz $vf3,$vf3\n"
                            "lqc2 $vf9,880(%[r_s3])\n"
                            "lqc2 $vf10,848(%[r_s3])\n"
                            "vmul.xyz $vf1,$vf1,$vf22\n"
                            "vmul.xyz $vf2,$vf2,$vf23\n"
                            "vmul.xyz $vf3,$vf3,$vf24\n"
                            "vmul.wxyz $vf1,$vf1,$vf10\n"
                            "vmul.wxyz $vf2,$vf2,$vf10\n"
                            "vmul.wxyz $vf3,$vf3,$vf10\n"
                            "vadd.wxyz $vf1,$vf1,$vf9\n"
                            "vadd.wxyz $vf2,$vf2,$vf9\n"
                            "vadd.wxyz $vf3,$vf3,$vf9\n"
                            "vmini.wxyz $vf1,$vf1,$vf20\n"
                            "vmini.wxyz $vf2,$vf2,$vf20\n"
                            "vmini.wxyz $vf3,$vf3,$vf20\n"
                            "vmax.wxyz $vf1,$vf1,$vf19\n"
                            "vmax.wxyz $vf2,$vf2,$vf19\n"
                            "vmax.wxyz $vf3,$vf3,$vf19\n"
                            "vftoi0.wxyz $vf1,$vf1\n"
                            "vftoi0.wxyz $vf2,$vf2\n"
                            "vftoi0.wxyz $vf3,$vf3\n"
                            "sqc2 $vf1,64($15)\n"
                            "sqc2 $vf2,96($15)\n"
                            "sqc2 $vf3,128($15)\n"
                            "vftoi4.xyz $vf15,$vf15\n"
                            "vftoi4.xyz $vf16,$vf16\n"
                            "vftoi4.xyz $vf17,$vf17\n"
                            "qmfc2 %[r_v0],$vf15\n"
                            "qmfc2 $3,$vf16\n"
                            "qmfc2 $4,$vf17\n"
                            "pand %[r_v0],%[r_v0],$11\n"
                            "pand $3,$3,$11\n"
                            "pand $4,$4,$11\n"
                            "sq %[r_v0],80($15)\n"
                            "sq $3,112($15)\n"
                            "sq $4,144($15)\n"
                            "paddw %[r_v0],%[r_v0],$3\n"
                            "paddw %[r_v0],%[r_v0],$4\n"
                            "pexew %[r_v0],%[r_v0]\n"
                            "li $3,0x9000\n"
                            "pdivw %[r_v0],$3\n"
                            "lq $3,256(%[r_s3])\n"
                            "lq $4,496(%[r_s3])\n"
                            "lq $6,304(%[r_s3])\n"
                            "lq %[r_v0],352(%[r_s3])\n"
                            "sq $3,0($15)\n"
                            "sq $4,16($15)\n"
                            "sq $6,32($15)\n"
                            "sq %[r_v0],48($15)\n"
                            "pmflo %[r_v0]\n"
                            "sltiu $3,%[r_v0],256\n"
                            "bnez $3,4f\n"
                            "slt $4,%[r_v0],$0\n"
                            "bnez $4,5f\n"
                            "li %[r_v0],255\n"
                            "b 4f\n"
                            "nop\n"
                            "5:\n"
                            "move %[r_v0],$0\n"
                            "4:\n"
                            "lhu $6,704(%[r_s3])\n"
                            "multu $6,$14\n"
                            "sll %[r_v0],%[r_v0],0x4\n"
                            "lw $3,384(%[r_s3])\n"
                            "add %[r_v0],$3,%[r_v0]\n"
                            "sll $5,$14,0x2\n"
                            "add $5,$5,%[r_s3]\n"
                            "sw %[r_v0],576($5)\n"
                            "lw $3,8(%[r_v0])\n"
                            "mflo $6\n"
                            "lw $7,820(%[r_s3])\n"
                            "add $7,$7,$6\n"
                            "sw $15,8(%[r_v0])\n"
                            "addiu %[r_v0],%[r_v0],16\n"
                            "sw $7,4($3)\n"
                            "sw %[r_v0],4($15)\n"
                            "addi $15,$15,160\n"
                            "addi $14,$14,1\n"
                            "3:\n"
                            "move $9,$0\n"
                            "addi %[r_t8],%[r_t8],-1\n"
                            "addi %[r_v0],$14,-8\n"
                            "addi %[r_t9],%[r_t9],28\n"
                            "bgez %[r_v0],6f\n"
                            "addi $3,$3,1\n"
                            "bgtz %[r_t8],7b\n"
                            "nop\n"
                            "6:\n"
                            "lw %[r_v0],480(%[r_s3])\n"
                            "add %[r_v0],%[r_v0],$14\n"
                            "sw %[r_v0],480(%[r_s3])\n"
                            "beqz $14,8b\n"
                            "sll $4,%[r_t5],0xc\n"
                            "add $4,%[r_s3],$4\n"
                            "addi $4,$4,2048\n"
                            "move %[r_v0],$14\n"
                            "lhu $3,704(%[r_s3])\n"
                            "addi $7,%[r_s3],576\n"
                            "lw $5,820(%[r_s3])\n"
                            "9:\n"
                            "addi %[r_v0],%[r_v0],-1\n"
                            "lw $6,0($7)\n"
                            "sw $5,8($6)\n"
                            "addiu $7,$7,4\n"
                            "add $5,$5,$3\n"
                            "bgtz %[r_v0],9b\n"
                            "nop\n"
                            ".set at\n"
                            "li %[r_v0],0x1000d000\n"
                            ".set noat\n"
                            "10:\n"
                            "lw $3,0(%[r_v0])\n"
                            "nop\n"
                            "nop\n"
                            "nop\n"
                            "nop\n"
                            "andi $3,$3,0x100\n"
                            "bne $0,$3,10b\n"
                            "lhu $6,706(%[r_s3])\n"
                            "multu $6,$14\n"
                            "sw $4,128(%[r_v0])\n"
                            "lw $5,820(%[r_s3])\n"
                            "sw $5,16(%[r_v0])\n"
                            "mflo $6\n"
                            "sw $6,32(%[r_v0])\n"
                            "sll $6,$6,0x4\n"
                            "add $6,$6,$5\n"
                            "sw $6,820(%[r_s3])\n"
                            "li $4,256\n"
                            "sw $4,0(%[r_v0])\n"
                            "b 8b\n"
                            "addi %[r_t5],%[r_t5],1\n"
                            "1:\n"
                            ".set at\n.set reorder"
                            : [r_t9] "+r" (prim), [r_t8] "+r" (n), [r_s2] "+r" (fl), [r_s1] "+r" (vp), [r_t4] "+r" (vtxOut), [r_t5] "+r" (k), [r_v0] "+r" (c)
                            : [r_s3] "r" (w), [r_s4] "r" (vtx), [r_s5] "r" (nout)
                            : "$3", "$4", "$5", "$6", "$7", "$9", "$14", "$15", "memory");
                    }
                    DMA_WAIT();
                    asm volatile(".set noreorder\n.set noat\n"
                        "lq $18,976(%[r_s3])\n"
                        "lq $17,992(%[r_s3])\n"
                        "lq $16,1008(%[r_s3])\n"
                        ".set at\n.set reorder"
                        :
                        : [r_s3] "r" (w)
                        : "$16", "$17", "$18", "memory");
                }
            }
            continue;
        case 2:
        case 3: {
            u32* tbl;
            s32 su;
            register s32 sv asm("$15");
            w->dmaTag = 0x2000000d;
            tbl = D_00359180;
            w->primTag.d = 0xc02dc00000008001ULL;
            w->primRegs = 0x412412412eeeULL;
            w->tex0lo = prim->tex0 + h->tex12;
            w->tex0hi = prim->tex1 + (h->tex14 << 5);
            w->r296 = 6;
            su = h->uvScaleU;
            sv = h->uvScaleV;
            asm volatile("sq $0,%0" : "=m"(w->uvScale.q));
            {
                register s64 tx asm("$2");
                s64 iw;
                register s64 ih asm("$4");
                tx = *(s64*)&w->tex0lo;
                tx >>= 24;
                iw = tx & 0x3c;
                asm volatile("");
                tx >>= 4;
                ih = tx & 0x3c;
                {
                    register s32* pw asm("$3");
                    register s32* ph asm("$4");
                    register s64 vw asm("$3");
                    register s64 vh asm("$4");
                    register s64 d asm("$5");
                    register s32 q asm("$5");
                    asm volatile(".set noreorder\n.set noat\n"
                        "add %[r_v1],%[r_v1],%[r_t4]\n"
                        "add %[r_a0],%[r_a0],%[r_t4]\n"
                        ".set at\n.set reorder"
                        : [r_v1] "=r" (pw), [r_a0] "=r" (ph)
                        : [i_v1] "[r_v1]" (iw), [i_a0] "[r_a0]" (ih), [r_t4] "r" (tbl)
                        : "memory");
                    vw = *pw;
                    vh = *ph;
                    d = vw << 16;
                    asm volatile(".set noreorder\n.set noat\n"
                        ".set at\n"
                        "div %[r_t6],%[r_t6],%[r_a1]\n"
                        ".set noat\n"
                        "mfhi %[r_a1]\n"
                        "dsra %[r_a1],%[r_a1],0x4\n"
                        ".set at\n"
                        "div %[r_a1],%[r_a1],%[r_v1]\n"
                        ".set noat\n"
                        "mflo %[r_a1]\n"
                        ".set at\n.set reorder"
                        : [r_t6] "+r" (su), [r_a1] "=r" (q)
                        : [i_a1] "[r_a1]" (d), [r_v1] "r" (vw)
                        : "memory");
                    w->uvScale.w[0] = q;
                    d = vh << 16;
                    asm volatile(".set noreorder\n.set noat\n"
                        ".set at\n"
                        "div %[r_t7],%[r_t7],%[r_a1]\n"
                        ".set noat\n"
                        "mfhi %[r_a1]\n"
                        "dsra %[r_a1],%[r_a1],0x4\n"
                        ".set at\n"
                        "div %[r_a1],%[r_a1],%[r_a0]\n"
                        ".set noat\n"
                        "mflo %[r_a1]\n"
                        ".set at\n.set reorder"
                        : [r_t7] "+r" (sv), [r_a1] "=r" (q)
                        : [i_a1] "[r_a1]" (d), [r_a0] "r" (vh)
                        : "memory");
                    w->uvScale.w[1] = q;
                    asm volatile("");
                }
            }
            n = prim->count;
            ppp_perf_counters.c[1] += n;
            {
                s32 type3 = prim->type;
                if (type3 != 3) {
                prim = (Prim*)((u8*)prim + 16);
                asm volatile(".set noreorder\n.set noat\n"
                    "sq $16,1008(%[r_s3])\n"
                    "sq $17,992(%[r_s3])\n"
                    "sq $18,976(%[r_s3])\n"
                    ".set at\n.set reorder"
                    :
                    : [r_s3] "r" (w)
                    : "$17", "$18", "memory");
                {
                    register u8* vp asm("$17");
                    register u32 q asm("$2");
                    fl = w->hdr.flags;
                    vp = vtx;
                    vtxOut = (u8*)4096;
                    {
                        register u64 mlo asm("$10");
                        register u64 mqw asm("$11");
                        asm volatile("");
                        mlo = -65536;
                        asm("" : "+r"(mlo));
                        mlo >>= 32;
                        mqw = (mlo << 32) | mlo;
                        asm volatile(".set noreorder\n.set noat\n"
                            "pcpyld %[r_t3],%[r_t2],%[r_t3]\n"
                            ".set at\n.set reorder"
                            : [r_t3] "+r" (mqw)
                            : [r_t2] "r" (mlo)
                            : "memory");
                    }
                    q = (w->primTag.b[7] >> 4) + 2;
                    w->vtxQw = q;
                    q <<= 4;
                    w->vtxBytes = q;
                    asm volatile("");
                    {
                        s32 k;
                        register u32 c asm("$2");
                        k = 0;
                        c = 0x1000000;
                        asm volatile(".set noreorder\n.set noat\n"
                            ".set at\n"
                            "li $3,0xffffffff\n"
                            ".set noat\n"
                            "pextlb %[r_v0],$0,%[r_v0]\n"
                            "pextlh %[r_v0],$0,%[r_v0]\n"
                            "pextlb $3,$0,$3\n"
                            "pextlh $3,$0,$3\n"
                            "qmtc2 %[r_v0],$vf19\n"
                            "qmtc2 $3,$vf20\n"
                            "vitof0.wxyz $vf19,$vf19\n"
                            "vitof0.wxyz $vf20,$vf20\n"
                            "8:\n"
                            "beqz %[r_t8],1f\n"
                            "andi %[r_t5],%[r_t5],0x1\n"
                            "sll $3,%[r_t5],0xc\n"
                            "add $15,%[r_s3],$3\n"
                            "addi $15,$15,2048\n"
                            "move $14,$0\n"
                            "7:\n"
                            "move $9,$0\n"
                            "lhu %[r_v0],12(%[r_t9])\n"
                            "lhu $3,14(%[r_t9])\n"
                            "lhu $4,16(%[r_t9])\n"
                            "dsll %[r_v0],%[r_v0],0x4\n"
                            "dsll $3,$3,0x4\n"
                            "dsll $4,$4,0x4\n"
                            "add %[r_v0],%[r_v0],%[r_s1]\n"
                            "add $3,$3,%[r_s1]\n"
                            "add $4,$4,%[r_s1]\n"
                            "lqc2 $vf15,0(%[r_v0])\n"
                            "lqc2 $vf16,0($3)\n"
                            "lqc2 $vf17,0($4)\n"
                            "andi %[r_v0],%[r_s2],0x10\n"
                            "beqz %[r_v0],2f\n"
                            "nop\n"
                            "vsub.wxyz $vf7,$vf15,$vf16\n"
                            "vsub.wxyz $vf8,$vf17,$vf16\n"
                            "vopmula.xyz ACC,$vf7,$vf8\n"
                            "vopmsub.xyz $vf9,$vf8,$vf7\n"
                            "vftoi4.z $vf9,$vf9\n"
                            "qmfc2 $6,$vf9\n"
                            "pextuw %[r_v0],$0,$6\n"
                            "sll %[r_v0],%[r_v0],0x0\n"
                            "bgez %[r_v0],3f\n"
                            "nop\n"
                            "2:\n"
                            "move $8,$0\n"
                            "vsub.xyz $vf1,$vf15,$vf27\n"
                            "vsub.xyz $vf2,$vf16,$vf27\n"
                            "vsub.xyz $vf3,$vf17,$vf27\n"
                            "vnop\n"
                            "vmax.xyz $vf5,$vf1,$vf2\n"
                            "vmax.xyz $vf5,$vf5,$vf3\n"
                            "vmini.xyz $vf6,$vf1,$vf2\n"
                            "vmini.xyz $vf6,$vf6,$vf3\n"
                            "vclipw.xy $vf5,$vf28w\n"
                            "vclipw.xy $vf6,$vf28w\n"
                            "vclipw.xy $vf5,$vf29w\n"
                            "vclipw.xy $vf6,$vf29w\n"
                            ".set at\n"
                            "li %[r_v0],0x28514a\n"
                            ".set noat\n"
                            "li $3,2064\n"
                            "vnop\n"
                            "vnop\n"
                            "vnop\n"
                            "vnop\n"
                            "cfc2.ni $4,$vi18\n"
                            "vclipw.z $vf5,$vf27w\n"
                            "vclipw.z $vf6,$vf27w\n"
                            "and $4,$4,%[r_v0]\n"
                            "bnez $4,3f\n"
                            "nop\n"
                            "vnop\n"
                            "vnop\n"
                            "vnop\n"
                            "vnop\n"
                            "cfc2.ni $4,$vi18\n"
                            "and $4,$4,$3\n"
                            "bnez $4,3f\n"
                            "nop\n"
                            "qmfc2 $6,$vf21\n"
                            "lw %[r_v0],0(%[r_t9])\n"
                            "lw $3,4(%[r_t9])\n"
                            "lw $4,8(%[r_t9])\n"
                            "pextlb %[r_v0],$0,%[r_v0]\n"
                            "pextlb $3,$0,$3\n"
                            "pextlb $4,$0,$4\n"
                            "pextlh %[r_v0],$0,%[r_v0]\n"
                            "pextlh $3,$0,$3\n"
                            "pextlh $4,$0,$4\n"
                            "qmtc2 %[r_v0],$vf4\n"
                            "qmtc2 $3,$vf5\n"
                            "qmtc2 $4,$vf6\n"
                            "lqc2 $vf9,880(%[r_s3])\n"
                            "lqc2 $vf10,848(%[r_s3])\n"
                            "vitof0.wxyz $vf4,$vf4\n"
                            "vitof0.wxyz $vf5,$vf5\n"
                            "vitof0.wxyz $vf6,$vf6\n"
                            "vmul.wxyz $vf1,$vf4,$vf10\n"
                            "vmul.wxyz $vf2,$vf5,$vf10\n"
                            "vmul.wxyz $vf3,$vf6,$vf10\n"
                            "vadd.wxyz $vf1,$vf1,$vf9\n"
                            "vadd.wxyz $vf2,$vf2,$vf9\n"
                            "vadd.wxyz $vf3,$vf3,$vf9\n"
                            "vmini.wxyz $vf1,$vf1,$vf20\n"
                            "vmini.wxyz $vf2,$vf2,$vf20\n"
                            "vmini.wxyz $vf3,$vf3,$vf20\n"
                            "vmax.wxyz $vf1,$vf1,$vf19\n"
                            "vmax.wxyz $vf2,$vf2,$vf19\n"
                            "vmax.wxyz $vf3,$vf3,$vf19\n"
                            "vftoi0.wxyz $vf1,$vf1\n"
                            "vftoi0.wxyz $vf2,$vf2\n"
                            "vftoi0.wxyz $vf3,$vf3\n"
                            "sqc2 $vf1,96($15)\n"
                            "sqc2 $vf2,144($15)\n"
                            "sqc2 $vf3,192($15)\n"
                            "lq $6,864(%[r_s3])\n"
                            "lw %[r_v0],20(%[r_t9])\n"
                            "lw $3,24(%[r_t9])\n"
                            "lw $4,28(%[r_t9])\n"
                            "and %[r_v0],%[r_v0],$10\n"
                            "and $3,$3,$10\n"
                            "and $4,$4,$10\n"
                            "pextlh %[r_v0],$0,%[r_v0]\n"
                            "pextlh $3,$0,$3\n"
                            "pextlh $4,$0,$4\n"
                            "pcpyld %[r_v0],%[r_t4],%[r_v0]\n"
                            "pcpyld $3,%[r_t4],$3\n"
                            "pcpyld $4,%[r_t4],$4\n"
                            "paddw %[r_v0],%[r_v0],$6\n"
                            "paddw $3,$3,$6\n"
                            "paddw $4,$4,$6\n"
                            "qmtc2 %[r_v0],$vf1\n"
                            "qmtc2 $3,$vf2\n"
                            "qmtc2 $4,$vf3\n"
                            "vitof12.xyz $vf1,$vf1\n"
                            "vitof12.xyz $vf2,$vf2\n"
                            "vitof12.xyz $vf3,$vf3\n"
                            "vmulw.xyz $vf4,$vf1,$vf15w\n"
                            "vmulw.xyz $vf5,$vf2,$vf16w\n"
                            "vmulw.xyz $vf6,$vf3,$vf17w\n"
                            "sqc2 $vf4,80($15)\n"
                            "sqc2 $vf5,128($15)\n"
                            "sqc2 $vf6,176($15)\n"
                            "vftoi4.xyz $vf15,$vf15\n"
                            "vftoi4.xyz $vf16,$vf16\n"
                            "vftoi4.xyz $vf17,$vf17\n"
                            "qmfc2 %[r_v0],$vf15\n"
                            "qmfc2 $3,$vf16\n"
                            "qmfc2 $4,$vf17\n"
                            "pand %[r_v0],%[r_v0],$11\n"
                            "pand $3,$3,$11\n"
                            "pand $4,$4,$11\n"
                            "sq %[r_v0],112($15)\n"
                            "sq $3,160($15)\n"
                            "sq $4,208($15)\n"
                            "paddw %[r_v0],%[r_v0],$3\n"
                            "paddw %[r_v0],%[r_v0],$4\n"
                            "pexew %[r_v0],%[r_v0]\n"
                            "li $3,0x9000\n"
                            "pdivw %[r_v0],$3\n"
                            "lq $3,256(%[r_s3])\n"
                            "lq $4,496(%[r_s3])\n"
                            "lq $5,288(%[r_s3])\n"
                            "lq $6,304(%[r_s3])\n"
                            "lq %[r_v0],352(%[r_s3])\n"
                            "sq $3,0($15)\n"
                            "sq $4,16($15)\n"
                            "sq $5,32($15)\n"
                            "sq $6,48($15)\n"
                            "sq %[r_v0],64($15)\n"
                            "pmflo %[r_v0]\n"
                            "sltiu $3,%[r_v0],256\n"
                            "bnez $3,4f\n"
                            "slt $4,%[r_v0],$0\n"
                            "bnez $4,5f\n"
                            "li %[r_v0],255\n"
                            "b 4f\n"
                            "nop\n"
                            "5:\n"
                            "move %[r_v0],$0\n"
                            "4:\n"
                            "lhu $6,704(%[r_s3])\n"
                            "multu $6,$14\n"
                            "sll %[r_v0],%[r_v0],0x4\n"
                            "lw $3,384(%[r_s3])\n"
                            "add %[r_v0],$3,%[r_v0]\n"
                            "sll $5,$14,0x2\n"
                            "add $5,$5,%[r_s3]\n"
                            "sw %[r_v0],576($5)\n"
                            "lw $3,8(%[r_v0])\n"
                            "mflo $6\n"
                            "lw $7,820(%[r_s3])\n"
                            "add $7,$7,$6\n"
                            "sw $15,8(%[r_v0])\n"
                            "addiu %[r_v0],%[r_v0],16\n"
                            "sw $7,4($3)\n"
                            "sw %[r_v0],4($15)\n"
                            "addi $15,$15,224\n"
                            "addi $14,$14,1\n"
                            "3:\n"
                            "addi %[r_t8],%[r_t8],-1\n"
                            "addi %[r_v0],$14,-8\n"
                            "addi %[r_t9],%[r_t9],32\n"
                            "bgez %[r_v0],6f\n"
                            "addi $3,$3,1\n"
                            "bgtz %[r_t8],7b\n"
                            "nop\n"
                            "6:\n"
                            "lw %[r_v0],480(%[r_s3])\n"
                            "add %[r_v0],%[r_v0],$14\n"
                            "sw %[r_v0],480(%[r_s3])\n"
                            "beqz $14,8b\n"
                            "sll $4,%[r_t5],0xc\n"
                            "add $4,%[r_s3],$4\n"
                            "addi $4,$4,2048\n"
                            "move %[r_v0],$14\n"
                            "lhu $3,704(%[r_s3])\n"
                            "addi $7,%[r_s3],576\n"
                            "lw $5,820(%[r_s3])\n"
                            "9:\n"
                            "addi %[r_v0],%[r_v0],-1\n"
                            "lw $6,0($7)\n"
                            "sw $5,8($6)\n"
                            "addiu $7,$7,4\n"
                            "add $5,$5,$3\n"
                            "bgtz %[r_v0],9b\n"
                            "nop\n"
                            ".set at\n"
                            "li %[r_v0],0x1000d000\n"
                            ".set noat\n"
                            "10:\n"
                            "lw $3,0(%[r_v0])\n"
                            "nop\n"
                            "nop\n"
                            "nop\n"
                            "nop\n"
                            "andi $3,$3,0x100\n"
                            "bne $0,$3,10b\n"
                            "lhu $6,706(%[r_s3])\n"
                            "multu $6,$14\n"
                            "sw $4,128(%[r_v0])\n"
                            "lw $5,820(%[r_s3])\n"
                            "sw $5,16(%[r_v0])\n"
                            "mflo $6\n"
                            "sw $6,32(%[r_v0])\n"
                            "sll $6,$6,0x4\n"
                            "add $6,$6,$5\n"
                            "sw $6,820(%[r_s3])\n"
                            "li $4,256\n"
                            "sw $4,0(%[r_v0])\n"
                            "b 8b\n"
                            "addi %[r_t5],%[r_t5],1\n"
                            "1:\n"
                            ".set at\n.set reorder"
                            : [r_t9] "+r" (prim), [r_t8] "+r" (n), [r_s2] "+r" (fl), [r_s1] "+r" (vp), [r_t4] "+r" (vtxOut), [r_t5] "+r" (k), [r_v0] "+r" (c)
                            : [r_s3] "r" (w), [r_s4] "r" (vtx)
                            : "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$14", "$15", "memory");
                    }
                    DMA_WAIT();
                    asm volatile(".set noreorder\n.set noat\n"
                        "lq $18,976(%[r_s3])\n"
                        "lq $17,992(%[r_s3])\n"
                        "lq $16,1008(%[r_s3])\n"
                        ".set at\n.set reorder"
                        :
                        : [r_s3] "r" (w)
                        : "$16", "$17", "$18", "memory");
                }
            } else {
                prim = (Prim*)((u8*)prim + 16);
                asm volatile(".set noreorder\n.set noat\n"
                    "sq $16,1008(%[r_s3])\n"
                    "sq $17,992(%[r_s3])\n"
                    "sq $18,976(%[r_s3])\n"
                    ".set at\n.set reorder"
                    :
                    : [r_s3] "r" (w)
                    : "$17", "$18", "memory");
                {
                    register u8* vp asm("$17");
                    register u32 q asm("$2");
                    fl = w->hdr.flags;
                    vp = vtx;
                    vtxOut = (u8*)4096;
                    {
                        register u64 mlo asm("$10");
                        register u64 mqw asm("$11");
                        asm volatile("");
                        mlo = -65536;
                        asm("" : "+r"(mlo));
                        mlo >>= 32;
                        mqw = (mlo << 32) | mlo;
                        asm volatile(".set noreorder\n.set noat\n"
                            "pcpyld %[r_t3],%[r_t2],%[r_t3]\n"
                            ".set at\n.set reorder"
                            : [r_t3] "+r" (mqw)
                            : [r_t2] "r" (mlo)
                            : "memory");
                    }
                    q = (w->primTag.b[7] >> 4) + 2;
                    w->vtxQw = q;
                    q <<= 4;
                    w->vtxBytes = q;
                    asm volatile("");
                    {
                        s32 k;
                        register u32 c asm("$2");
                        k = 0;
                        c = 0x1000000;
                        asm volatile(".set noreorder\n.set noat\n"
                            ".set at\n"
                            "li $3,0xffffffff\n"
                            ".set noat\n"
                            "pextlb %[r_v0],$0,%[r_v0]\n"
                            "pextlh %[r_v0],$0,%[r_v0]\n"
                            "pextlb $3,$0,$3\n"
                            "pextlh $3,$0,$3\n"
                            "qmtc2 %[r_v0],$vf19\n"
                            "qmtc2 $3,$vf20\n"
                            "vitof0.wxyz $vf19,$vf19\n"
                            "vitof0.wxyz $vf20,$vf20\n"
                            "8:\n"
                            "beqz %[r_t8],1f\n"
                            "andi %[r_t5],%[r_t5],0x1\n"
                            "sll $3,%[r_t5],0xc\n"
                            "add $15,%[r_s3],$3\n"
                            "addi $15,$15,2048\n"
                            "move $14,$0\n"
                            "7:\n"
                            "lhu %[r_v0],12(%[r_t9])\n"
                            "lhu $3,14(%[r_t9])\n"
                            "lhu $4,16(%[r_t9])\n"
                            "dsll %[r_v0],%[r_v0],0x4\n"
                            "dsll $3,$3,0x4\n"
                            "dsll $4,$4,0x4\n"
                            "add %[r_v0],%[r_v0],%[r_s1]\n"
                            "add $3,$3,%[r_s1]\n"
                            "add $4,$4,%[r_s1]\n"
                            "lqc2 $vf15,0(%[r_v0])\n"
                            "lqc2 $vf16,0($3)\n"
                            "lqc2 $vf17,0($4)\n"
                            "andi %[r_v0],%[r_s2],0x10\n"
                            "beqz %[r_v0],2f\n"
                            "nop\n"
                            "vsub.wxyz $vf7,$vf15,$vf16\n"
                            "vsub.wxyz $vf8,$vf17,$vf16\n"
                            "vopmula.xyz ACC,$vf7,$vf8\n"
                            "vopmsub.xyz $vf9,$vf8,$vf7\n"
                            "vftoi4.z $vf9,$vf9\n"
                            "qmfc2 $6,$vf9\n"
                            "pextuw %[r_v0],$0,$6\n"
                            "sll %[r_v0],%[r_v0],0x0\n"
                            "bgez %[r_v0],3f\n"
                            "nop\n"
                            "2:\n"
                            "vsub.xyz $vf1,$vf15,$vf27\n"
                            "vsub.xyz $vf2,$vf16,$vf27\n"
                            "vsub.xyz $vf3,$vf17,$vf27\n"
                            "vnop\n"
                            "vmax.xyz $vf5,$vf1,$vf2\n"
                            "vmax.xyz $vf5,$vf5,$vf3\n"
                            "vmini.xyz $vf6,$vf1,$vf2\n"
                            "vmini.xyz $vf6,$vf6,$vf3\n"
                            "vclipw.xy $vf5,$vf28w\n"
                            "vclipw.xy $vf6,$vf28w\n"
                            "vclipw.xy $vf5,$vf29w\n"
                            "vclipw.xy $vf6,$vf29w\n"
                            ".set at\n"
                            "li %[r_v0],0x28514a\n"
                            ".set noat\n"
                            "li $3,2064\n"
                            "vnop\n"
                            "vnop\n"
                            "vnop\n"
                            "vnop\n"
                            "cfc2.ni $4,$vi18\n"
                            "vclipw.z $vf5,$vf27w\n"
                            "vclipw.z $vf6,$vf27w\n"
                            "and $4,$4,%[r_v0]\n"
                            "bnez $4,3f\n"
                            "nop\n"
                            "vnop\n"
                            "vnop\n"
                            "vnop\n"
                            "vnop\n"
                            "cfc2.ni $4,$vi18\n"
                            "and $4,$4,$3\n"
                            "bnez $4,3f\n"
                            "nop\n"
                            "lhu %[r_v0],32(%[r_t9])\n"
                            "lhu $3,34(%[r_t9])\n"
                            "lhu $4,36(%[r_t9])\n"
                            "dsll %[r_v0],%[r_v0],0x4\n"
                            "dsll $3,$3,0x4\n"
                            "dsll $4,$4,0x4\n"
                            "add %[r_v0],%[r_v0],%[r_s5]\n"
                            "add $3,$3,%[r_s5]\n"
                            "add $4,$4,%[r_s5]\n"
                            "lqc2 $vf22,0(%[r_v0])\n"
                            "lqc2 $vf23,0($3)\n"
                            "lqc2 $vf24,0($4)\n"
                            "lw %[r_v0],0(%[r_t9])\n"
                            "lw $3,4(%[r_t9])\n"
                            "lw $4,8(%[r_t9])\n"
                            "pextlb %[r_v0],$0,%[r_v0]\n"
                            "pextlb $3,$0,$3\n"
                            "pextlb $4,$0,$4\n"
                            "pextlh %[r_v0],$0,%[r_v0]\n"
                            "pextlh $3,$0,$3\n"
                            "pextlh $4,$0,$4\n"
                            "qmtc2 %[r_v0],$vf1\n"
                            "qmtc2 $3,$vf2\n"
                            "qmtc2 $4,$vf3\n"
                            "vitof0.wxyz $vf1,$vf1\n"
                            "vitof0.wxyz $vf2,$vf2\n"
                            "vitof0.wxyz $vf3,$vf3\n"
                            "lqc2 $vf9,880(%[r_s3])\n"
                            "lqc2 $vf10,848(%[r_s3])\n"
                            "vmul.xyz $vf1,$vf1,$vf22\n"
                            "vmul.xyz $vf2,$vf2,$vf23\n"
                            "vmul.xyz $vf3,$vf3,$vf24\n"
                            "vmul.wxyz $vf1,$vf1,$vf10\n"
                            "vmul.wxyz $vf2,$vf2,$vf10\n"
                            "vmul.wxyz $vf3,$vf3,$vf10\n"
                            "vadd.wxyz $vf1,$vf1,$vf9\n"
                            "vadd.wxyz $vf2,$vf2,$vf9\n"
                            "vadd.wxyz $vf3,$vf3,$vf9\n"
                            "vmini.wxyz $vf1,$vf1,$vf20\n"
                            "vmini.wxyz $vf2,$vf2,$vf20\n"
                            "vmini.wxyz $vf3,$vf3,$vf20\n"
                            "vmax.wxyz $vf1,$vf1,$vf19\n"
                            "vmax.wxyz $vf2,$vf2,$vf19\n"
                            "vmax.wxyz $vf3,$vf3,$vf19\n"
                            "vftoi0.wxyz $vf1,$vf1\n"
                            "vftoi0.wxyz $vf2,$vf2\n"
                            "vftoi0.wxyz $vf3,$vf3\n"
                            "sqc2 $vf1,96($15)\n"
                            "sqc2 $vf2,144($15)\n"
                            "sqc2 $vf3,192($15)\n"
                            "lq $6,864(%[r_s3])\n"
                            "lw %[r_v0],20(%[r_t9])\n"
                            "lw $3,24(%[r_t9])\n"
                            "lw $4,28(%[r_t9])\n"
                            "and %[r_v0],%[r_v0],$10\n"
                            "and $3,$3,$10\n"
                            "and $4,$4,$10\n"
                            "pextlh %[r_v0],$0,%[r_v0]\n"
                            "pextlh $3,$0,$3\n"
                            "pextlh $4,$0,$4\n"
                            "pcpyld %[r_v0],%[r_t4],%[r_v0]\n"
                            "pcpyld $3,%[r_t4],$3\n"
                            "pcpyld $4,%[r_t4],$4\n"
                            "paddw %[r_v0],%[r_v0],$6\n"
                            "paddw $3,$3,$6\n"
                            "paddw $4,$4,$6\n"
                            "qmtc2 %[r_v0],$vf1\n"
                            "qmtc2 $3,$vf2\n"
                            "qmtc2 $4,$vf3\n"
                            "vitof12.xyz $vf1,$vf1\n"
                            "vitof12.xyz $vf2,$vf2\n"
                            "vitof12.xyz $vf3,$vf3\n"
                            "vmulw.xyz $vf4,$vf1,$vf15w\n"
                            "vmulw.xyz $vf5,$vf2,$vf16w\n"
                            "vmulw.xyz $vf6,$vf3,$vf17w\n"
                            "sqc2 $vf4,80($15)\n"
                            "sqc2 $vf5,128($15)\n"
                            "sqc2 $vf6,176($15)\n"
                            "vftoi4.xyz $vf15,$vf15\n"
                            "vftoi4.xyz $vf16,$vf16\n"
                            "vftoi4.xyz $vf17,$vf17\n"
                            "qmfc2 %[r_v0],$vf15\n"
                            "qmfc2 $3,$vf16\n"
                            "qmfc2 $4,$vf17\n"
                            "pand %[r_v0],%[r_v0],$11\n"
                            "pand $3,$3,$11\n"
                            "pand $4,$4,$11\n"
                            "sq %[r_v0],112($15)\n"
                            "sq $3,160($15)\n"
                            "sq $4,208($15)\n"
                            "paddw %[r_v0],%[r_v0],$3\n"
                            "paddw %[r_v0],%[r_v0],$4\n"
                            "pexew %[r_v0],%[r_v0]\n"
                            "li $3,0x9000\n"
                            "pdivw %[r_v0],$3\n"
                            "lq $3,256(%[r_s3])\n"
                            "lq $4,496(%[r_s3])\n"
                            "lq $5,288(%[r_s3])\n"
                            "lq $6,304(%[r_s3])\n"
                            "lq %[r_v0],352(%[r_s3])\n"
                            "sq $3,0($15)\n"
                            "sq $4,16($15)\n"
                            "sq $5,32($15)\n"
                            "sq $6,48($15)\n"
                            "sq %[r_v0],64($15)\n"
                            "pmflo %[r_v0]\n"
                            "sltiu $3,%[r_v0],256\n"
                            "bnez $3,4f\n"
                            "slt $4,%[r_v0],$0\n"
                            "bnez $4,5f\n"
                            "li %[r_v0],255\n"
                            "b 4f\n"
                            "nop\n"
                            "5:\n"
                            "move %[r_v0],$0\n"
                            "4:\n"
                            "lhu $6,704(%[r_s3])\n"
                            "multu $6,$14\n"
                            "sll %[r_v0],%[r_v0],0x4\n"
                            "lw $3,384(%[r_s3])\n"
                            "add %[r_v0],$3,%[r_v0]\n"
                            "sll $5,$14,0x2\n"
                            "add $5,$5,%[r_s3]\n"
                            "sw %[r_v0],576($5)\n"
                            "lw $3,8(%[r_v0])\n"
                            "mflo $6\n"
                            "lw $7,820(%[r_s3])\n"
                            "add $7,$7,$6\n"
                            "sw $15,8(%[r_v0])\n"
                            "addiu %[r_v0],%[r_v0],16\n"
                            "sw $7,4($3)\n"
                            "sw %[r_v0],4($15)\n"
                            "addi $15,$15,224\n"
                            "addi $14,$14,1\n"
                            "3:\n"
                            "move $9,$0\n"
                            "addi %[r_t8],%[r_t8],-1\n"
                            "addi %[r_v0],$14,-8\n"
                            "addi %[r_t9],%[r_t9],40\n"
                            "bgez %[r_v0],6f\n"
                            "addi $3,$3,1\n"
                            "bgtz %[r_t8],7b\n"
                            "nop\n"
                            "6:\n"
                            "lw %[r_v0],480(%[r_s3])\n"
                            "add %[r_v0],%[r_v0],$14\n"
                            "sw %[r_v0],480(%[r_s3])\n"
                            "beqz $14,8b\n"
                            "sll $4,%[r_t5],0xc\n"
                            "add $4,%[r_s3],$4\n"
                            "addi $4,$4,2048\n"
                            "move %[r_v0],$14\n"
                            "lhu $3,704(%[r_s3])\n"
                            "addi $7,%[r_s3],576\n"
                            "lw $5,820(%[r_s3])\n"
                            "9:\n"
                            "addi %[r_v0],%[r_v0],-1\n"
                            "lw $6,0($7)\n"
                            "sw $5,8($6)\n"
                            "addiu $7,$7,4\n"
                            "add $5,$5,$3\n"
                            "bgtz %[r_v0],9b\n"
                            "nop\n"
                            ".set at\n"
                            "li %[r_v0],0x1000d000\n"
                            ".set noat\n"
                            "10:\n"
                            "lw $3,0(%[r_v0])\n"
                            "nop\n"
                            "nop\n"
                            "nop\n"
                            "nop\n"
                            "andi $3,$3,0x100\n"
                            "bne $0,$3,10b\n"
                            "lhu $6,706(%[r_s3])\n"
                            "multu $6,$14\n"
                            "sw $4,128(%[r_v0])\n"
                            "lw $5,820(%[r_s3])\n"
                            "sw $5,16(%[r_v0])\n"
                            "mflo $6\n"
                            "sw $6,32(%[r_v0])\n"
                            "sll $6,$6,0x4\n"
                            "add $6,$6,$5\n"
                            "sw $6,820(%[r_s3])\n"
                            "li $4,256\n"
                            "sw $4,0(%[r_v0])\n"
                            "b 8b\n"
                            "addi %[r_t5],%[r_t5],1\n"
                            "1:\n"
                            ".set at\n.set reorder"
                            : [r_t9] "+r" (prim), [r_t8] "+r" (n), [r_s2] "+r" (fl), [r_s1] "+r" (vp), [r_t4] "+r" (vtxOut), [r_t5] "+r" (k), [r_v0] "+r" (c)
                            : [r_s3] "r" (w), [r_s4] "r" (vtx), [r_s5] "r" (nout)
                            : "$3", "$4", "$5", "$6", "$7", "$9", "$14", "$15", "memory");
                    }
                    DMA_WAIT();
                    asm volatile(".set noreorder\n.set noat\n"
                        "lq $18,976(%[r_s3])\n"
                        "lq $17,992(%[r_s3])\n"
                        "lq $16,1008(%[r_s3])\n"
                        ".set at\n.set reorder"
                        :
                        : [r_s3] "r" (w)
                        : "$16", "$17", "$18", "memory");
                }
            }
            }
            continue;
        }
        case 4:
        case 5:
            w->dmaTag = 0x2000000b;
            w->primTag.d = 0xa026400000008001ULL;
            w->primRegs = 0x41414141eeULL;
            n = prim->count;
            ppp_perf_counters.c[0] += n;
            type = prim->type;
            if (type != 5) {
                prim = (Prim*)((u8*)prim + 16);
                asm volatile(".set noreorder\n.set noat\n"
                    "sq $16,1008(%[r_s3])\n"
                    "sq $17,992(%[r_s3])\n"
                    "sq $18,976(%[r_s3])\n"
                    ".set at\n.set reorder"
                    :
                    : [r_s3] "r" (w)
                    : "$17", "$18", "memory");
                {
                    register u8* vp asm("$17");
                    register u32 q asm("$2");
                    fl = w->hdr.flags;
                    vp = vtx;
                    vtxOut = (u8*)4096;
                    {
                        register u64 mlo asm("$10");
                        register u64 mqw asm("$11");
                        asm volatile("");
                        mlo = -65536;
                        asm("" : "+r"(mlo));
                        mlo >>= 32;
                        mqw = (mlo << 32) | mlo;
                        asm volatile(".set noreorder\n.set noat\n"
                            "pcpyld %[r_t3],%[r_t2],%[r_t3]\n"
                            ".set at\n.set reorder"
                            : [r_t3] "+r" (mqw)
                            : [r_t2] "r" (mlo)
                            : "memory");
                    }
                    q = (w->primTag.b[7] >> 4) + 2;
                    w->vtxQw = q;
                    q <<= 4;
                    w->vtxBytes = q;
                    asm volatile("");
                    {
                        s32 k;
                        register u32 c asm("$2");
                        k = 0;
                        c = 0x1000000;
                        asm volatile(".set noreorder\n.set noat\n"
                            ".set at\n"
                            "li $3,0xffffffff\n"
                            ".set noat\n"
                            "pextlb %[r_v0],$0,%[r_v0]\n"
                            "pextlh %[r_v0],$0,%[r_v0]\n"
                            "pextlb $3,$0,$3\n"
                            "pextlh $3,$0,$3\n"
                            "qmtc2 %[r_v0],$vf19\n"
                            "qmtc2 $3,$vf20\n"
                            "vitof0.wxyz $vf19,$vf19\n"
                            "vitof0.wxyz $vf20,$vf20\n"
                            "8:\n"
                            "beqz %[r_t8],1f\n"
                            "andi %[r_t5],%[r_t5],0x1\n"
                            "sll $3,%[r_t5],0xc\n"
                            "add $15,%[r_s3],$3\n"
                            "addi $15,$15,2048\n"
                            "move $14,$0\n"
                            "7:\n"
                            "move $9,$0\n"
                            "lhu %[r_v0],16(%[r_t9])\n"
                            "lhu $3,18(%[r_t9])\n"
                            "lhu $4,20(%[r_t9])\n"
                            "lhu $5,22(%[r_t9])\n"
                            "dsll %[r_v0],%[r_v0],0x4\n"
                            "dsll $3,$3,0x4\n"
                            "dsll $4,$4,0x4\n"
                            "dsll $5,$5,0x4\n"
                            "add %[r_v0],%[r_v0],%[r_s1]\n"
                            "add $3,$3,%[r_s1]\n"
                            "add $4,$4,%[r_s1]\n"
                            "add $5,$5,%[r_s1]\n"
                            "lqc2 $vf15,0(%[r_v0])\n"
                            "lqc2 $vf16,0($3)\n"
                            "lqc2 $vf17,0($4)\n"
                            "lqc2 $vf18,0($5)\n"
                            "andi %[r_v0],%[r_s2],0x10\n"
                            "beqz %[r_v0],2f\n"
                            "nop\n"
                            "vsub.wxyz $vf7,$vf15,$vf16\n"
                            "vsub.wxyz $vf8,$vf17,$vf16\n"
                            "vopmula.xyz ACC,$vf7,$vf8\n"
                            "vopmsub.xyz $vf9,$vf8,$vf7\n"
                            "vftoi4.z $vf9,$vf9\n"
                            "qmfc2 $6,$vf9\n"
                            "pextuw %[r_v0],$0,$6\n"
                            "sll %[r_v0],%[r_v0],0x0\n"
                            "bgez %[r_v0],3f\n"
                            "nop\n"
                            "2:\n"
                            "move $8,$0\n"
                            "vsub.xyz $vf1,$vf15,$vf27\n"
                            "vsub.xyz $vf2,$vf16,$vf27\n"
                            "vsub.xyz $vf3,$vf17,$vf27\n"
                            "vsub.xyz $vf4,$vf18,$vf27\n"
                            "vmax.xyz $vf5,$vf1,$vf2\n"
                            "vmax.xyz $vf5,$vf5,$vf3\n"
                            "vmax.xyz $vf5,$vf5,$vf4\n"
                            "vmini.xyz $vf6,$vf1,$vf2\n"
                            "vmini.xyz $vf6,$vf6,$vf3\n"
                            "vmini.xyz $vf6,$vf6,$vf4\n"
                            "vclipw.xy $vf5,$vf28w\n"
                            "vclipw.xy $vf6,$vf28w\n"
                            "vclipw.xy $vf5,$vf29w\n"
                            "vclipw.xy $vf6,$vf29w\n"
                            ".set at\n"
                            "li %[r_v0],0x28514a\n"
                            ".set noat\n"
                            "li $3,2064\n"
                            "vnop\n"
                            "vnop\n"
                            "vnop\n"
                            "vnop\n"
                            "cfc2.ni $4,$vi18\n"
                            "vclipw.z $vf5,$vf27w\n"
                            "vclipw.z $vf6,$vf27w\n"
                            "and $4,$4,%[r_v0]\n"
                            "bnez $4,3f\n"
                            "nop\n"
                            "vnop\n"
                            "vnop\n"
                            "vnop\n"
                            "vnop\n"
                            "cfc2.ni $4,$vi18\n"
                            "and $4,$4,$3\n"
                            "bnez $4,3f\n"
                            "nop\n"
                            "qmfc2 $6,$vf21\n"
                            "lw %[r_v0],0(%[r_t9])\n"
                            "lw $3,4(%[r_t9])\n"
                            "lw $4,8(%[r_t9])\n"
                            "lw $5,12(%[r_t9])\n"
                            "pextlb %[r_v0],$0,%[r_v0]\n"
                            "pextlb $3,$0,$3\n"
                            "pextlb $4,$0,$4\n"
                            "pextlb $5,$0,$5\n"
                            "pextlh %[r_v0],$0,%[r_v0]\n"
                            "pextlh $3,$0,$3\n"
                            "pextlh $4,$0,$4\n"
                            "pextlh $5,$0,$5\n"
                            "qmtc2 %[r_v0],$vf5\n"
                            "qmtc2 $3,$vf6\n"
                            "qmtc2 $4,$vf7\n"
                            "qmtc2 $5,$vf8\n"
                            "lqc2 $vf9,880(%[r_s3])\n"
                            "lqc2 $vf10,848(%[r_s3])\n"
                            "vitof0.wxyz $vf5,$vf5\n"
                            "vitof0.wxyz $vf6,$vf6\n"
                            "vitof0.wxyz $vf7,$vf7\n"
                            "vitof0.wxyz $vf8,$vf8\n"
                            "vmul.wxyz $vf1,$vf5,$vf10\n"
                            "vmul.wxyz $vf2,$vf6,$vf10\n"
                            "vmul.wxyz $vf3,$vf7,$vf10\n"
                            "vmul.wxyz $vf4,$vf8,$vf10\n"
                            "vadd.wxyz $vf1,$vf1,$vf9\n"
                            "vadd.wxyz $vf2,$vf2,$vf9\n"
                            "vadd.wxyz $vf3,$vf3,$vf9\n"
                            "vadd.wxyz $vf4,$vf4,$vf9\n"
                            "vmini.wxyz $vf1,$vf1,$vf20\n"
                            "vmini.wxyz $vf2,$vf2,$vf20\n"
                            "vmini.wxyz $vf3,$vf3,$vf20\n"
                            "vmini.wxyz $vf4,$vf4,$vf20\n"
                            "vmax.wxyz $vf1,$vf1,$vf19\n"
                            "vmax.wxyz $vf2,$vf2,$vf19\n"
                            "vmax.wxyz $vf3,$vf3,$vf19\n"
                            "vmax.wxyz $vf4,$vf4,$vf19\n"
                            "vftoi0.wxyz $vf1,$vf1\n"
                            "vftoi0.wxyz $vf2,$vf2\n"
                            "vftoi0.wxyz $vf3,$vf3\n"
                            "vftoi0.wxyz $vf4,$vf4\n"
                            "sqc2 $vf1,64($15)\n"
                            "sqc2 $vf2,96($15)\n"
                            "sqc2 $vf3,128($15)\n"
                            "sqc2 $vf4,160($15)\n"
                            "vftoi4.xyz $vf15,$vf15\n"
                            "vftoi4.xyz $vf16,$vf16\n"
                            "vftoi4.xyz $vf17,$vf17\n"
                            "vftoi4.xyz $vf18,$vf18\n"
                            "qmfc2 %[r_v0],$vf15\n"
                            "qmfc2 $3,$vf16\n"
                            "qmfc2 $4,$vf17\n"
                            "qmfc2 $5,$vf18\n"
                            "pand %[r_v0],%[r_v0],$11\n"
                            "pand $3,$3,$11\n"
                            "pand $4,$4,$11\n"
                            "pand $5,$5,$11\n"
                            "li $6,0x8000\n"
                            "sq %[r_v0],80($15)\n"
                            "sq $3,112($15)\n"
                            "sq $4,144($15)\n"
                            "sq $5,176($15)\n"
                            "sw $6,92($15)\n"
                            "sw $6,124($15)\n"
                            "paddw %[r_v0],%[r_v0],$3\n"
                            "paddw %[r_v0],%[r_v0],$4\n"
                            "paddw %[r_v0],%[r_v0],$5\n"
                            "pexew %[r_v0],%[r_v0]\n"
                            "li $3,0xc000\n"
                            "pdivw %[r_v0],$3\n"
                            "lq $3,256(%[r_s3])\n"
                            "lq $4,496(%[r_s3])\n"
                            "lq $6,304(%[r_s3])\n"
                            "lq %[r_v0],352(%[r_s3])\n"
                            "sq $3,0($15)\n"
                            "sq $4,16($15)\n"
                            "sq $6,32($15)\n"
                            "sq %[r_v0],48($15)\n"
                            "pmflo %[r_v0]\n"
                            "sltiu $3,%[r_v0],256\n"
                            "bnez $3,4f\n"
                            "slt $4,%[r_v0],$0\n"
                            "bnez $4,5f\n"
                            "li %[r_v0],255\n"
                            "b 4f\n"
                            "nop\n"
                            "5:\n"
                            "move %[r_v0],$0\n"
                            "4:\n"
                            "lhu $6,704(%[r_s3])\n"
                            "multu $6,$14\n"
                            "sll %[r_v0],%[r_v0],0x4\n"
                            "lw $3,384(%[r_s3])\n"
                            "add %[r_v0],$3,%[r_v0]\n"
                            "sll $5,$14,0x2\n"
                            "add $5,$5,%[r_s3]\n"
                            "sw %[r_v0],576($5)\n"
                            "lw $3,8(%[r_v0])\n"
                            "mflo $6\n"
                            "lw $7,820(%[r_s3])\n"
                            "add $7,$7,$6\n"
                            "sw $15,8(%[r_v0])\n"
                            "addiu %[r_v0],%[r_v0],16\n"
                            "sw $7,4($3)\n"
                            "sw %[r_v0],4($15)\n"
                            "addi $15,$15,192\n"
                            "addi $14,$14,1\n"
                            "3:\n"
                            "addi %[r_t8],%[r_t8],-1\n"
                            "addi %[r_v0],$14,-8\n"
                            "addi %[r_t9],%[r_t9],24\n"
                            "bgez %[r_v0],6f\n"
                            "addi $3,$3,1\n"
                            "bgtz %[r_t8],7b\n"
                            "nop\n"
                            "6:\n"
                            "lw %[r_v0],484(%[r_s3])\n"
                            "add %[r_v0],%[r_v0],$14\n"
                            "sw %[r_v0],484(%[r_s3])\n"
                            "beqz $14,8b\n"
                            "sll $4,%[r_t5],0xc\n"
                            "add $4,%[r_s3],$4\n"
                            "addi $4,$4,2048\n"
                            "move %[r_v0],$14\n"
                            "lhu $3,704(%[r_s3])\n"
                            "addi $7,%[r_s3],576\n"
                            "lw $5,820(%[r_s3])\n"
                            "9:\n"
                            "addi %[r_v0],%[r_v0],-1\n"
                            "lw $6,0($7)\n"
                            "sw $5,8($6)\n"
                            "addiu $7,$7,4\n"
                            "add $5,$5,$3\n"
                            "bgtz %[r_v0],9b\n"
                            "nop\n"
                            ".set at\n"
                            "li %[r_v0],0x1000d000\n"
                            ".set noat\n"
                            "10:\n"
                            "lw $3,0(%[r_v0])\n"
                            "nop\n"
                            "nop\n"
                            "nop\n"
                            "nop\n"
                            "andi $3,$3,0x100\n"
                            "bne $0,$3,10b\n"
                            "lhu $6,706(%[r_s3])\n"
                            "multu $6,$14\n"
                            "sw $4,128(%[r_v0])\n"
                            "lw $5,820(%[r_s3])\n"
                            "sw $5,16(%[r_v0])\n"
                            "mflo $6\n"
                            "sw $6,32(%[r_v0])\n"
                            "sll $6,$6,0x4\n"
                            "add $6,$6,$5\n"
                            "sw $6,820(%[r_s3])\n"
                            "li $4,256\n"
                            "sw $4,0(%[r_v0])\n"
                            "b 8b\n"
                            "addi %[r_t5],%[r_t5],1\n"
                            "1:\n"
                            ".set at\n.set reorder"
                            : [r_t9] "+r" (prim), [r_t8] "+r" (n), [r_s2] "+r" (fl), [r_s1] "+r" (vp), [r_t4] "+r" (vtxOut), [r_t5] "+r" (k), [r_v0] "+r" (c)
                            : [r_s3] "r" (w), [r_s4] "r" (vtx)
                            : "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$14", "$15", "memory");
                    }
                    DMA_WAIT();
                    asm volatile(".set noreorder\n.set noat\n"
                        "lq $18,976(%[r_s3])\n"
                        "lq $17,992(%[r_s3])\n"
                        "lq $16,1008(%[r_s3])\n"
                        ".set at\n.set reorder"
                        :
                        : [r_s3] "r" (w)
                        : "$16", "$17", "$18", "memory");
                }
            } else {
                prim = (Prim*)((u8*)prim + 16);
                asm volatile(".set noreorder\n.set noat\n"
                    "sq $16,1008(%[r_s3])\n"
                    "sq $17,992(%[r_s3])\n"
                    "sq $18,976(%[r_s3])\n"
                    ".set at\n.set reorder"
                    :
                    : [r_s3] "r" (w)
                    : "$17", "$18", "memory");
                {
                    register u8* vp asm("$17");
                    register u32 q asm("$2");
                    fl = w->hdr.flags;
                    vp = vtx;
                    vtxOut = (u8*)4096;
                    {
                        register u64 mlo asm("$10");
                        register u64 mqw asm("$11");
                        asm volatile("");
                        mlo = -65536;
                        asm("" : "+r"(mlo));
                        mlo >>= 32;
                        mqw = (mlo << 32) | mlo;
                        asm volatile(".set noreorder\n.set noat\n"
                            "pcpyld %[r_t3],%[r_t2],%[r_t3]\n"
                            ".set at\n.set reorder"
                            : [r_t3] "+r" (mqw)
                            : [r_t2] "r" (mlo)
                            : "memory");
                    }
                    q = (w->primTag.b[7] >> 4) + 2;
                    w->vtxQw = q;
                    q <<= 4;
                    w->vtxBytes = q;
                    asm volatile("");
                    {
                        s32 k;
                        register u32 c asm("$2");
                        k = 0;
                        c = 0x1000000;
                        asm volatile(".set noreorder\n.set noat\n"
                            ".set at\n"
                            "li $3,0xffffffff\n"
                            ".set noat\n"
                            "pextlb %[r_v0],$0,%[r_v0]\n"
                            "pextlh %[r_v0],$0,%[r_v0]\n"
                            "pextlb $3,$0,$3\n"
                            "pextlh $3,$0,$3\n"
                            "qmtc2 %[r_v0],$vf19\n"
                            "qmtc2 $3,$vf20\n"
                            "vitof0.wxyz $vf19,$vf19\n"
                            "vitof0.wxyz $vf20,$vf20\n"
                            "8:\n"
                            "beqz %[r_t8],1f\n"
                            "andi %[r_t5],%[r_t5],0x1\n"
                            "sll $3,%[r_t5],0xc\n"
                            "add $15,%[r_s3],$3\n"
                            "addi $15,$15,2048\n"
                            "move $14,$0\n"
                            "7:\n"
                            "lhu %[r_v0],16(%[r_t9])\n"
                            "lhu $3,18(%[r_t9])\n"
                            "lhu $4,20(%[r_t9])\n"
                            "lhu $5,22(%[r_t9])\n"
                            "dsll %[r_v0],%[r_v0],0x4\n"
                            "dsll $3,$3,0x4\n"
                            "dsll $4,$4,0x4\n"
                            "dsll $5,$5,0x4\n"
                            "add %[r_v0],%[r_v0],%[r_s1]\n"
                            "add $3,$3,%[r_s1]\n"
                            "add $4,$4,%[r_s1]\n"
                            "add $5,$5,%[r_s1]\n"
                            "lqc2 $vf15,0(%[r_v0])\n"
                            "lqc2 $vf16,0($3)\n"
                            "lqc2 $vf17,0($4)\n"
                            "lqc2 $vf18,0($5)\n"
                            "andi %[r_v0],%[r_s2],0x10\n"
                            "beqz %[r_v0],2f\n"
                            "nop\n"
                            "vsub.wxyz $vf7,$vf15,$vf16\n"
                            "vsub.wxyz $vf8,$vf17,$vf16\n"
                            "vopmula.xyz ACC,$vf7,$vf8\n"
                            "vopmsub.xyz $vf9,$vf8,$vf7\n"
                            "vftoi4.z $vf9,$vf9\n"
                            "qmfc2 $6,$vf9\n"
                            "pextuw %[r_v0],$0,$6\n"
                            "sll %[r_v0],%[r_v0],0x0\n"
                            "bgez %[r_v0],3f\n"
                            "nop\n"
                            "2:\n"
                            "vsub.xyz $vf1,$vf15,$vf27\n"
                            "vsub.xyz $vf2,$vf16,$vf27\n"
                            "vsub.xyz $vf3,$vf17,$vf27\n"
                            "vsub.xyz $vf4,$vf18,$vf27\n"
                            "vmax.xyz $vf5,$vf1,$vf2\n"
                            "vmax.xyz $vf5,$vf5,$vf3\n"
                            "vmax.xyz $vf5,$vf5,$vf4\n"
                            "vmini.xyz $vf6,$vf1,$vf2\n"
                            "vmini.xyz $vf6,$vf6,$vf3\n"
                            "vmini.xyz $vf6,$vf6,$vf4\n"
                            "vclipw.xy $vf5,$vf28w\n"
                            "vclipw.xy $vf6,$vf28w\n"
                            "vclipw.xy $vf5,$vf29w\n"
                            "vclipw.xy $vf6,$vf29w\n"
                            ".set at\n"
                            "li %[r_v0],0x28514a\n"
                            ".set noat\n"
                            "li $3,2064\n"
                            "vnop\n"
                            "vnop\n"
                            "vnop\n"
                            "vnop\n"
                            "cfc2.ni $4,$vi18\n"
                            "vclipw.z $vf5,$vf27w\n"
                            "vclipw.z $vf6,$vf27w\n"
                            "and $4,$4,%[r_v0]\n"
                            "bnez $4,3f\n"
                            "nop\n"
                            "vnop\n"
                            "vnop\n"
                            "vnop\n"
                            "vnop\n"
                            "cfc2.ni $4,$vi18\n"
                            "and $4,$4,$3\n"
                            "bnez $4,3f\n"
                            "nop\n"
                            "lhu %[r_v0],24(%[r_t9])\n"
                            "lhu $3,26(%[r_t9])\n"
                            "lhu $4,28(%[r_t9])\n"
                            "lhu $5,30(%[r_t9])\n"
                            "dsll %[r_v0],%[r_v0],0x4\n"
                            "dsll $3,$3,0x4\n"
                            "dsll $4,$4,0x4\n"
                            "dsll $5,$5,0x4\n"
                            "add %[r_v0],%[r_v0],%[r_s5]\n"
                            "add $3,$3,%[r_s5]\n"
                            "add $4,$4,%[r_s5]\n"
                            "add $5,$5,%[r_s5]\n"
                            "lqc2 $vf22,0(%[r_v0])\n"
                            "lqc2 $vf23,0($3)\n"
                            "lqc2 $vf24,0($4)\n"
                            "lqc2 $vf25,0($5)\n"
                            "lw %[r_v0],0(%[r_t9])\n"
                            "lw $3,4(%[r_t9])\n"
                            "lw $4,8(%[r_t9])\n"
                            "lw $5,12(%[r_t9])\n"
                            "pextlb %[r_v0],$0,%[r_v0]\n"
                            "pextlb $3,$0,$3\n"
                            "pextlb $4,$0,$4\n"
                            "pextlb $5,$0,$5\n"
                            "pextlh %[r_v0],$0,%[r_v0]\n"
                            "pextlh $3,$0,$3\n"
                            "pextlh $4,$0,$4\n"
                            "pextlh $5,$0,$5\n"
                            "qmtc2 %[r_v0],$vf1\n"
                            "qmtc2 $3,$vf2\n"
                            "qmtc2 $4,$vf3\n"
                            "qmtc2 $5,$vf4\n"
                            "vitof0.wxyz $vf1,$vf1\n"
                            "vitof0.wxyz $vf2,$vf2\n"
                            "vitof0.wxyz $vf3,$vf3\n"
                            "vitof0.wxyz $vf4,$vf4\n"
                            "lqc2 $vf9,880(%[r_s3])\n"
                            "lqc2 $vf10,848(%[r_s3])\n"
                            "vmul.xyz $vf1,$vf1,$vf22\n"
                            "vmul.xyz $vf2,$vf2,$vf23\n"
                            "vmul.xyz $vf3,$vf3,$vf24\n"
                            "vmul.xyz $vf4,$vf4,$vf25\n"
                            "vmul.wxyz $vf1,$vf1,$vf10\n"
                            "vmul.wxyz $vf2,$vf2,$vf10\n"
                            "vmul.wxyz $vf3,$vf3,$vf10\n"
                            "vmul.wxyz $vf4,$vf4,$vf10\n"
                            "vadd.wxyz $vf1,$vf1,$vf9\n"
                            "vadd.wxyz $vf2,$vf2,$vf9\n"
                            "vadd.wxyz $vf3,$vf3,$vf9\n"
                            "vadd.wxyz $vf4,$vf4,$vf9\n"
                            "vmini.wxyz $vf1,$vf1,$vf20\n"
                            "vmini.wxyz $vf2,$vf2,$vf20\n"
                            "vmini.wxyz $vf3,$vf3,$vf20\n"
                            "vmini.wxyz $vf4,$vf4,$vf20\n"
                            "vmax.wxyz $vf1,$vf1,$vf19\n"
                            "vmax.wxyz $vf2,$vf2,$vf19\n"
                            "vmax.wxyz $vf3,$vf3,$vf19\n"
                            "vmax.wxyz $vf4,$vf4,$vf19\n"
                            "vftoi0.wxyz $vf1,$vf1\n"
                            "vftoi0.wxyz $vf2,$vf2\n"
                            "vftoi0.wxyz $vf3,$vf3\n"
                            "vftoi0.wxyz $vf4,$vf4\n"
                            "sqc2 $vf1,64($15)\n"
                            "sqc2 $vf2,96($15)\n"
                            "sqc2 $vf3,128($15)\n"
                            "sqc2 $vf4,160($15)\n"
                            "vftoi4.xyz $vf15,$vf15\n"
                            "vftoi4.xyz $vf16,$vf16\n"
                            "vftoi4.xyz $vf17,$vf17\n"
                            "vftoi4.xyz $vf18,$vf18\n"
                            "qmfc2 %[r_v0],$vf15\n"
                            "qmfc2 $3,$vf16\n"
                            "qmfc2 $4,$vf17\n"
                            "qmfc2 $5,$vf18\n"
                            "pand %[r_v0],%[r_v0],$11\n"
                            "pand $3,$3,$11\n"
                            "pand $4,$4,$11\n"
                            "pand $5,$5,$11\n"
                            "li $6,0x8000\n"
                            "sq %[r_v0],80($15)\n"
                            "sq $3,112($15)\n"
                            "sq $4,144($15)\n"
                            "sq $5,176($15)\n"
                            "sw $6,92($15)\n"
                            "sw $6,124($15)\n"
                            "paddw %[r_v0],%[r_v0],$3\n"
                            "paddw %[r_v0],%[r_v0],$4\n"
                            "paddw %[r_v0],%[r_v0],$5\n"
                            "pexew %[r_v0],%[r_v0]\n"
                            "li $3,0xc000\n"
                            "pdivw %[r_v0],$3\n"
                            "lq $3,256(%[r_s3])\n"
                            "lq $4,496(%[r_s3])\n"
                            "lq $6,304(%[r_s3])\n"
                            "lq %[r_v0],352(%[r_s3])\n"
                            "sq $3,0($15)\n"
                            "sq $4,16($15)\n"
                            "sq $6,32($15)\n"
                            "sq %[r_v0],48($15)\n"
                            "pmflo %[r_v0]\n"
                            "sltiu $3,%[r_v0],256\n"
                            "bnez $3,4f\n"
                            "slt $4,%[r_v0],$0\n"
                            "bnez $4,5f\n"
                            "li %[r_v0],255\n"
                            "b 4f\n"
                            "nop\n"
                            "5:\n"
                            "move %[r_v0],$0\n"
                            "4:\n"
                            "lhu $6,704(%[r_s3])\n"
                            "multu $6,$14\n"
                            "sll %[r_v0],%[r_v0],0x4\n"
                            "lw $3,384(%[r_s3])\n"
                            "add %[r_v0],$3,%[r_v0]\n"
                            "sll $5,$14,0x2\n"
                            "add $5,$5,%[r_s3]\n"
                            "sw %[r_v0],576($5)\n"
                            "lw $3,8(%[r_v0])\n"
                            "mflo $6\n"
                            "lw $7,820(%[r_s3])\n"
                            "add $7,$7,$6\n"
                            "sw $15,8(%[r_v0])\n"
                            "addiu %[r_v0],%[r_v0],16\n"
                            "sw $7,4($3)\n"
                            "sw %[r_v0],4($15)\n"
                            "addi $15,$15,192\n"
                            "addi $14,$14,1\n"
                            "3:\n"
                            "move $9,$0\n"
                            "addi %[r_t8],%[r_t8],-1\n"
                            "addi %[r_v0],$14,-8\n"
                            "addi %[r_t9],%[r_t9],32\n"
                            "bgez %[r_v0],6f\n"
                            "addi $3,$3,1\n"
                            "bgtz %[r_t8],7b\n"
                            "nop\n"
                            "6:\n"
                            "lw %[r_v0],484(%[r_s3])\n"
                            "add %[r_v0],%[r_v0],$14\n"
                            "sw %[r_v0],484(%[r_s3])\n"
                            "beqz $14,8b\n"
                            "sll $4,%[r_t5],0xc\n"
                            "add $4,%[r_s3],$4\n"
                            "addi $4,$4,2048\n"
                            "move %[r_v0],$14\n"
                            "lhu $3,704(%[r_s3])\n"
                            "addi $7,%[r_s3],576\n"
                            "lw $5,820(%[r_s3])\n"
                            "9:\n"
                            "addi %[r_v0],%[r_v0],-1\n"
                            "lw $6,0($7)\n"
                            "sw $5,8($6)\n"
                            "addiu $7,$7,4\n"
                            "add $5,$5,$3\n"
                            "bgtz %[r_v0],9b\n"
                            "nop\n"
                            ".set at\n"
                            "li %[r_v0],0x1000d000\n"
                            ".set noat\n"
                            "10:\n"
                            "lw $3,0(%[r_v0])\n"
                            "nop\n"
                            "nop\n"
                            "nop\n"
                            "nop\n"
                            "andi $3,$3,0x100\n"
                            "bne $0,$3,10b\n"
                            "lhu $6,706(%[r_s3])\n"
                            "multu $6,$14\n"
                            "sw $4,128(%[r_v0])\n"
                            "lw $5,820(%[r_s3])\n"
                            "sw $5,16(%[r_v0])\n"
                            "mflo $6\n"
                            "sw $6,32(%[r_v0])\n"
                            "sll $6,$6,0x4\n"
                            "add $6,$6,$5\n"
                            "sw $6,820(%[r_s3])\n"
                            "li $4,256\n"
                            "sw $4,0(%[r_v0])\n"
                            "b 8b\n"
                            "addi %[r_t5],%[r_t5],1\n"
                            "1:\n"
                            ".set at\n.set reorder"
                            : [r_t9] "+r" (prim), [r_t8] "+r" (n), [r_s2] "+r" (fl), [r_s1] "+r" (vp), [r_t4] "+r" (vtxOut), [r_t5] "+r" (k), [r_v0] "+r" (c)
                            : [r_s3] "r" (w), [r_s4] "r" (vtx), [r_s5] "r" (nout)
                            : "$3", "$4", "$5", "$6", "$7", "$9", "$14", "$15", "memory");
                    }
                    DMA_WAIT();
                    asm volatile(".set noreorder\n.set noat\n"
                        "lq $18,976(%[r_s3])\n"
                        "lq $17,992(%[r_s3])\n"
                        "lq $16,1008(%[r_s3])\n"
                        ".set at\n.set reorder"
                        :
                        : [r_s3] "r" (w)
                        : "$16", "$17", "$18", "memory");
                }
            }
            continue;
        case 6:
        case 7: {
            u32* tbl;
            s32 su;
            register s32 sv asm("$15");
            u32 save;
            w->dmaTag = 0x20000010;
            w->primTag.d = 0xf02e400000008001ULL;
            tbl = D_00359180;
            w->primRegs = 0x412412412412eeeULL;
            w->tex0lo = prim->tex0 + h->tex12;
            w->tex0hi = prim->tex1 + (h->tex14 << 5);
            w->r296 = 6;
            su = h->uvScaleU;
            sv = h->uvScaleV;
            asm volatile("sq $0,%0" : "=m"(w->uvScale.q));
            {
                register s64 tx asm("$2");
                s64 iw;
                register s64 ih asm("$4");
                tx = *(s64*)&w->tex0lo;
                tx >>= 24;
                iw = tx & 0x3c;
                asm volatile("");
                tx >>= 4;
                ih = tx & 0x3c;
                {
                    register s32* pw asm("$3");
                    register s32* ph asm("$4");
                    register s64 vw asm("$3");
                    register s64 vh asm("$4");
                    register s64 d asm("$5");
                    register s32 q asm("$5");
                    asm volatile(".set noreorder\n.set noat\n"
                        "add %[r_v1],%[r_v1],%[r_t4]\n"
                        "add %[r_a0],%[r_a0],%[r_t4]\n"
                        ".set at\n.set reorder"
                        : [r_v1] "=r" (pw), [r_a0] "=r" (ph)
                        : [i_v1] "[r_v1]" (iw), [i_a0] "[r_a0]" (ih), [r_t4] "r" (tbl)
                        : "memory");
                    vw = *pw;
                    vh = *ph;
                    d = vw << 16;
                    asm volatile(".set noreorder\n.set noat\n"
                        ".set at\n"
                        "div %[r_t6],%[r_t6],%[r_a1]\n"
                        ".set noat\n"
                        "mfhi %[r_a1]\n"
                        "dsra %[r_a1],%[r_a1],0x4\n"
                        ".set at\n"
                        "div %[r_a1],%[r_a1],%[r_v1]\n"
                        ".set noat\n"
                        "mflo %[r_a1]\n"
                        ".set at\n.set reorder"
                        : [r_t6] "+r" (su), [r_a1] "=r" (q)
                        : [i_a1] "[r_a1]" (d), [r_v1] "r" (vw)
                        : "memory");
                    w->uvScale.w[0] = q;
                    d = vh << 16;
                    asm volatile(".set noreorder\n.set noat\n"
                        ".set at\n"
                        "div %[r_t7],%[r_t7],%[r_a1]\n"
                        ".set noat\n"
                        "mfhi %[r_a1]\n"
                        "dsra %[r_a1],%[r_a1],0x4\n"
                        ".set at\n"
                        "div %[r_a1],%[r_a1],%[r_a0]\n"
                        ".set noat\n"
                        "mflo %[r_a1]\n"
                        ".set at\n.set reorder"
                        : [r_t7] "+r" (sv), [r_a1] "=r" (q)
                        : [i_a1] "[r_a1]" (d), [r_a0] "r" (vh)
                        : "memory");
                    w->uvScale.w[1] = q;
                    asm volatile("");
                }
            }
            n = prim->count;
            ppp_perf_counters.c[0] += n;
            {
                u32* ps;
                register u32 rv asm("$2") = w->hdr.ret;
                asm("" : "=r"(ps) : "0"(&save));
                *ps = rv;
            }
            asm volatile("");
            {
            tmp = prim->type;
            if (tmp != 7) {
                prim = (Prim*)((u8*)prim + 16);
                asm volatile(".set noreorder\n.set noat\n"
                    "sq $16,1008(%[r_s3])\n"
                    "sq $17,992(%[r_s3])\n"
                    "sq $18,976(%[r_s3])\n"
                    ".set at\n.set reorder"
                    :
                    : [r_s3] "r" (w)
                    : "$17", "$18", "memory");
                {
                    register u8* vp asm("$17");
                    register u32 q asm("$2");
                    fl = w->hdr.flags;
                    vp = vtx;
                    vtxOut = (u8*)4096;
                    {
                        register u64 mlo asm("$10");
                        register u64 mqw asm("$11");
                        asm volatile("");
                        mlo = -65536;
                        asm("" : "+r"(mlo));
                        mlo >>= 32;
                        mqw = (mlo << 32) | mlo;
                        asm volatile(".set noreorder\n.set noat\n"
                            "pcpyld %[r_t3],%[r_t2],%[r_t3]\n"
                            ".set at\n.set reorder"
                            : [r_t3] "+r" (mqw)
                            : [r_t2] "r" (mlo)
                            : "memory");
                    }
                    q = (w->primTag.b[7] >> 4) + 2;
                    w->vtxQw = q;
                    q <<= 4;
                    w->vtxBytes = q;
                    asm volatile("");
                    {
                        s32 k;
                        register u32 c asm("$2");
                        k = 0;
                        c = 0x1000000;
                        asm volatile(".set noreorder\n.set noat\n"
                            ".set at\n"
                            "li $3,0xffffffff\n"
                            ".set noat\n"
                            "pextlb %[r_v0],$0,%[r_v0]\n"
                            "pextlh %[r_v0],$0,%[r_v0]\n"
                            "pextlb $3,$0,$3\n"
                            "pextlh $3,$0,$3\n"
                            "qmtc2 %[r_v0],$vf19\n"
                            "qmtc2 $3,$vf20\n"
                            "vitof0.wxyz $vf19,$vf19\n"
                            "vitof0.wxyz $vf20,$vf20\n"
                            "8:\n"
                            "beqz %[r_t8],1f\n"
                            "andi %[r_t5],%[r_t5],0x1\n"
                            "sll $3,%[r_t5],0xc\n"
                            "add $15,%[r_s3],$3\n"
                            "addi $15,$15,2048\n"
                            "move $14,$0\n"
                            "7:\n"
                            "move $9,$0\n"
                            "lhu %[r_v0],16(%[r_t9])\n"
                            "lhu $3,18(%[r_t9])\n"
                            "lhu $4,20(%[r_t9])\n"
                            "lhu $5,22(%[r_t9])\n"
                            "dsll %[r_v0],%[r_v0],0x4\n"
                            "dsll $3,$3,0x4\n"
                            "dsll $4,$4,0x4\n"
                            "dsll $5,$5,0x4\n"
                            "add %[r_v0],%[r_v0],%[r_s1]\n"
                            "add $3,$3,%[r_s1]\n"
                            "add $4,$4,%[r_s1]\n"
                            "add $5,$5,%[r_s1]\n"
                            "lqc2 $vf15,0(%[r_v0])\n"
                            "lqc2 $vf16,0($3)\n"
                            "lqc2 $vf17,0($4)\n"
                            "lqc2 $vf18,0($5)\n"
                            "andi %[r_v0],%[r_s2],0x10\n"
                            "beqz %[r_v0],2f\n"
                            "nop\n"
                            "vsub.wxyz $vf7,$vf15,$vf16\n"
                            "vsub.wxyz $vf8,$vf17,$vf16\n"
                            "vopmula.xyz ACC,$vf7,$vf8\n"
                            "vopmsub.xyz $vf9,$vf8,$vf7\n"
                            "vftoi4.z $vf9,$vf9\n"
                            "qmfc2 $6,$vf9\n"
                            "pextuw %[r_v0],$0,$6\n"
                            "sll %[r_v0],%[r_v0],0x0\n"
                            "bgez %[r_v0],3f\n"
                            "nop\n"
                            "2:\n"
                            "move $8,$0\n"
                            "vsub.xyz $vf1,$vf15,$vf27\n"
                            "vsub.xyz $vf2,$vf16,$vf27\n"
                            "vsub.xyz $vf3,$vf17,$vf27\n"
                            "vsub.xyz $vf4,$vf18,$vf27\n"
                            "vmax.xyz $vf5,$vf1,$vf2\n"
                            "vmax.xyz $vf5,$vf5,$vf3\n"
                            "vmax.xyz $vf5,$vf5,$vf4\n"
                            "vmini.xyz $vf6,$vf1,$vf2\n"
                            "vmini.xyz $vf6,$vf6,$vf3\n"
                            "vmini.xyz $vf6,$vf6,$vf4\n"
                            "vclipw.xy $vf5,$vf28w\n"
                            "vclipw.xy $vf6,$vf28w\n"
                            "vclipw.xy $vf5,$vf29w\n"
                            "vclipw.xy $vf6,$vf29w\n"
                            ".set at\n"
                            "li %[r_v0],0x28514a\n"
                            ".set noat\n"
                            "li $3,2064\n"
                            "vnop\n"
                            "vnop\n"
                            "vnop\n"
                            "vnop\n"
                            "cfc2.ni $4,$vi18\n"
                            "vclipw.z $vf5,$vf27w\n"
                            "vclipw.z $vf6,$vf27w\n"
                            "and $4,$4,%[r_v0]\n"
                            "bnez $4,3f\n"
                            "nop\n"
                            "vnop\n"
                            "vnop\n"
                            "vnop\n"
                            "vnop\n"
                            "cfc2.ni $4,$vi18\n"
                            "and $4,$4,$3\n"
                            "bnez $4,3f\n"
                            "nop\n"
                            "qmfc2 $6,$vf21\n"
                            "lw %[r_v0],0(%[r_t9])\n"
                            "lw $3,4(%[r_t9])\n"
                            "lw $4,8(%[r_t9])\n"
                            "lw $5,12(%[r_t9])\n"
                            "pextlb %[r_v0],$0,%[r_v0]\n"
                            "pextlb $3,$0,$3\n"
                            "pextlb $4,$0,$4\n"
                            "pextlb $5,$0,$5\n"
                            "pextlh %[r_v0],$0,%[r_v0]\n"
                            "pextlh $3,$0,$3\n"
                            "pextlh $4,$0,$4\n"
                            "pextlh $5,$0,$5\n"
                            "qmtc2 %[r_v0],$vf5\n"
                            "qmtc2 $3,$vf6\n"
                            "qmtc2 $4,$vf7\n"
                            "qmtc2 $5,$vf8\n"
                            "lqc2 $vf9,880(%[r_s3])\n"
                            "lqc2 $vf10,848(%[r_s3])\n"
                            "vitof0.wxyz $vf5,$vf5\n"
                            "vitof0.wxyz $vf6,$vf6\n"
                            "vitof0.wxyz $vf7,$vf7\n"
                            "vitof0.wxyz $vf8,$vf8\n"
                            "vmul.wxyz $vf1,$vf5,$vf10\n"
                            "vmul.wxyz $vf2,$vf6,$vf10\n"
                            "vmul.wxyz $vf3,$vf7,$vf10\n"
                            "vmul.wxyz $vf4,$vf8,$vf10\n"
                            "vadd.wxyz $vf1,$vf1,$vf9\n"
                            "vadd.wxyz $vf2,$vf2,$vf9\n"
                            "vadd.wxyz $vf3,$vf3,$vf9\n"
                            "vadd.wxyz $vf4,$vf4,$vf9\n"
                            "vmini.wxyz $vf1,$vf1,$vf20\n"
                            "vmini.wxyz $vf2,$vf2,$vf20\n"
                            "vmini.wxyz $vf3,$vf3,$vf20\n"
                            "vmini.wxyz $vf4,$vf4,$vf20\n"
                            "vmax.wxyz $vf1,$vf1,$vf19\n"
                            "vmax.wxyz $vf2,$vf2,$vf19\n"
                            "vmax.wxyz $vf3,$vf3,$vf19\n"
                            "vmax.wxyz $vf4,$vf4,$vf19\n"
                            "vftoi0.wxyz $vf1,$vf1\n"
                            "vftoi0.wxyz $vf2,$vf2\n"
                            "vftoi0.wxyz $vf3,$vf3\n"
                            "vftoi0.wxyz $vf4,$vf4\n"
                            "sqc2 $vf1,96($15)\n"
                            "sqc2 $vf2,144($15)\n"
                            "sqc2 $vf3,192($15)\n"
                            "sqc2 $vf4,240($15)\n"
                            "lq $6,864(%[r_s3])\n"
                            "lw %[r_v0],24(%[r_t9])\n"
                            "lw $3,28(%[r_t9])\n"
                            "lw $4,32(%[r_t9])\n"
                            "lw $5,36(%[r_t9])\n"
                            "and %[r_v0],%[r_v0],$10\n"
                            "and $3,$3,$10\n"
                            "and $4,$4,$10\n"
                            "and $5,$5,$10\n"
                            "pextlh %[r_v0],$0,%[r_v0]\n"
                            "pextlh $3,$0,$3\n"
                            "pextlh $4,$0,$4\n"
                            "pextlh $5,$0,$5\n"
                            "pcpyld %[r_v0],%[r_t4],%[r_v0]\n"
                            "pcpyld $3,%[r_t4],$3\n"
                            "pcpyld $4,%[r_t4],$4\n"
                            "pcpyld $5,%[r_t4],$5\n"
                            "paddw %[r_v0],%[r_v0],$6\n"
                            "paddw $3,$3,$6\n"
                            "paddw $4,$4,$6\n"
                            "paddw $5,$5,$6\n"
                            "qmtc2 %[r_v0],$vf1\n"
                            "qmtc2 $3,$vf2\n"
                            "qmtc2 $4,$vf3\n"
                            "qmtc2 $5,$vf4\n"
                            "vitof12.xyz $vf1,$vf1\n"
                            "vitof12.xyz $vf2,$vf2\n"
                            "vitof12.xyz $vf3,$vf3\n"
                            "vitof12.xyz $vf4,$vf4\n"
                            "vmulw.xyz $vf5,$vf1,$vf15w\n"
                            "vmulw.xyz $vf6,$vf2,$vf16w\n"
                            "vmulw.xyz $vf7,$vf3,$vf17w\n"
                            "vmulw.xyz $vf8,$vf4,$vf18w\n"
                            "sqc2 $vf5,80($15)\n"
                            "sqc2 $vf6,128($15)\n"
                            "sqc2 $vf7,176($15)\n"
                            "sqc2 $vf8,224($15)\n"
                            "vftoi4.xyz $vf15,$vf15\n"
                            "vftoi4.xyz $vf16,$vf16\n"
                            "vftoi4.xyz $vf17,$vf17\n"
                            "vftoi4.xyz $vf18,$vf18\n"
                            "qmfc2 %[r_v0],$vf15\n"
                            "qmfc2 $3,$vf16\n"
                            "qmfc2 $4,$vf17\n"
                            "qmfc2 $5,$vf18\n"
                            "pand %[r_v0],%[r_v0],$11\n"
                            "pand $3,$3,$11\n"
                            "pand $4,$4,$11\n"
                            "pand $5,$5,$11\n"
                            "li $6,0x8000\n"
                            "sq %[r_v0],112($15)\n"
                            "sq $3,160($15)\n"
                            "sq $4,208($15)\n"
                            "sq $5,256($15)\n"
                            "sw $6,124($15)\n"
                            "sw $6,172($15)\n"
                            "paddw %[r_v0],%[r_v0],$3\n"
                            "paddw %[r_v0],%[r_v0],$4\n"
                            "paddw %[r_v0],%[r_v0],$5\n"
                            "pexew %[r_v0],%[r_v0]\n"
                            "li $3,0xc000\n"
                            "pdivw %[r_v0],$3\n"
                            "lq $3,256(%[r_s3])\n"
                            "lq $4,496(%[r_s3])\n"
                            "lq $5,288(%[r_s3])\n"
                            "lq $6,304(%[r_s3])\n"
                            "lq %[r_v0],352(%[r_s3])\n"
                            "sq $3,0($15)\n"
                            "sq $4,16($15)\n"
                            "sq $5,32($15)\n"
                            "sq $6,48($15)\n"
                            "sq %[r_v0],64($15)\n"
                            "pmflo %[r_v0]\n"
                            "sltiu $3,%[r_v0],256\n"
                            "bnez $3,4f\n"
                            "slt $4,%[r_v0],$0\n"
                            "bnez $4,5f\n"
                            "li %[r_v0],255\n"
                            "b 4f\n"
                            "nop\n"
                            "5:\n"
                            "move %[r_v0],$0\n"
                            "4:\n"
                            "lhu $6,704(%[r_s3])\n"
                            "multu $6,$14\n"
                            "sll %[r_v0],%[r_v0],0x4\n"
                            "lw $3,384(%[r_s3])\n"
                            "add %[r_v0],$3,%[r_v0]\n"
                            "sll $5,$14,0x2\n"
                            "add $5,$5,%[r_s3]\n"
                            "sw %[r_v0],576($5)\n"
                            "lw $3,8(%[r_v0])\n"
                            "mflo $6\n"
                            "lw $7,820(%[r_s3])\n"
                            "add $7,$7,$6\n"
                            "sw $15,8(%[r_v0])\n"
                            "addiu %[r_v0],%[r_v0],16\n"
                            "sw $7,4($3)\n"
                            "sw %[r_v0],4($15)\n"
                            "addi $15,$15,272\n"
                            "addi $14,$14,1\n"
                            "3:\n"
                            "addi %[r_t8],%[r_t8],-1\n"
                            "addi %[r_v0],$14,-8\n"
                            "addi %[r_t9],%[r_t9],40\n"
                            "bgez %[r_v0],6f\n"
                            "addi $3,$3,1\n"
                            "bgtz %[r_t8],7b\n"
                            "nop\n"
                            "6:\n"
                            "lw %[r_v0],484(%[r_s3])\n"
                            "add %[r_v0],%[r_v0],$14\n"
                            "sw %[r_v0],484(%[r_s3])\n"
                            "beqz $14,8b\n"
                            "sll $4,%[r_t5],0xc\n"
                            "add $4,%[r_s3],$4\n"
                            "addi $4,$4,2048\n"
                            "move %[r_v0],$14\n"
                            "lhu $3,704(%[r_s3])\n"
                            "addi $7,%[r_s3],576\n"
                            "lw $5,820(%[r_s3])\n"
                            "9:\n"
                            "addi %[r_v0],%[r_v0],-1\n"
                            "lw $6,0($7)\n"
                            "sw $5,8($6)\n"
                            "addiu $7,$7,4\n"
                            "add $5,$5,$3\n"
                            "bgtz %[r_v0],9b\n"
                            "nop\n"
                            ".set at\n"
                            "li %[r_v0],0x1000d000\n"
                            ".set noat\n"
                            "10:\n"
                            "lw $3,0(%[r_v0])\n"
                            "nop\n"
                            "nop\n"
                            "nop\n"
                            "nop\n"
                            "andi $3,$3,0x100\n"
                            "bne $0,$3,10b\n"
                            "lhu $6,706(%[r_s3])\n"
                            "multu $6,$14\n"
                            "sw $4,128(%[r_v0])\n"
                            "lw $5,820(%[r_s3])\n"
                            "sw $5,16(%[r_v0])\n"
                            "mflo $6\n"
                            "sw $6,32(%[r_v0])\n"
                            "sll $6,$6,0x4\n"
                            "add $6,$6,$5\n"
                            "sw $6,820(%[r_s3])\n"
                            "li $4,256\n"
                            "sw $4,0(%[r_v0])\n"
                            "b 8b\n"
                            "addi %[r_t5],%[r_t5],1\n"
                            "1:\n"
                            ".set at\n.set reorder"
                            : [r_t9] "+r" (prim), [r_t8] "+r" (n), [r_s2] "+r" (fl), [r_s1] "+r" (vp), [r_t4] "+r" (vtxOut), [r_t5] "+r" (k), [r_v0] "+r" (c)
                            : [r_s3] "r" (w), [r_s4] "r" (vtx)
                            : "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$14", "$15", "memory");
                    }
                    DMA_WAIT();
                    asm volatile(".set noreorder\n.set noat\n"
                        "lq $18,976(%[r_s3])\n"
                        "lq $17,992(%[r_s3])\n"
                        "lq $16,1008(%[r_s3])\n"
                        ".set at\n.set reorder"
                        :
                        : [r_s3] "r" (w)
                        : "$16", "$17", "$18", "memory");
                }
            } else {
                prim = (Prim*)((u8*)prim + 16);
                asm volatile(".set noreorder\n.set noat\n"
                    "sq $16,1008(%[r_s3])\n"
                    "sq $17,992(%[r_s3])\n"
                    "sq $18,976(%[r_s3])\n"
                    ".set at\n.set reorder"
                    :
                    : [r_s3] "r" (w)
                    : "$17", "$18", "memory");
                {
                    register u8* vp asm("$17");
                    register u32 q asm("$2");
                    fl = w->hdr.flags;
                    vp = vtx;
                    vtxOut = (u8*)4096;
                    {
                        register u64 mlo asm("$10");
                        register u64 mqw asm("$11");
                        asm volatile("");
                        mlo = -65536;
                        asm("" : "+r"(mlo));
                        mlo >>= 32;
                        mqw = (mlo << 32) | mlo;
                        asm volatile(".set noreorder\n.set noat\n"
                            "pcpyld %[r_t3],%[r_t2],%[r_t3]\n"
                            ".set at\n.set reorder"
                            : [r_t3] "+r" (mqw)
                            : [r_t2] "r" (mlo)
                            : "memory");
                    }
                    q = (w->primTag.b[7] >> 4) + 2;
                    w->vtxQw = q;
                    q <<= 4;
                    w->vtxBytes = q;
                    asm volatile("");
                    {
                        s32 k;
                        register u32 c asm("$2");
                        k = 0;
                        c = 0x1000000;
                        asm volatile(".set noreorder\n.set noat\n"
                            ".set at\n"
                            "li $3,0xffffffff\n"
                            ".set noat\n"
                            "pextlb %[r_v0],$0,%[r_v0]\n"
                            "pextlh %[r_v0],$0,%[r_v0]\n"
                            "pextlb $3,$0,$3\n"
                            "pextlh $3,$0,$3\n"
                            "qmtc2 %[r_v0],$vf19\n"
                            "qmtc2 $3,$vf20\n"
                            "vitof0.wxyz $vf19,$vf19\n"
                            "vitof0.wxyz $vf20,$vf20\n"
                            "8:\n"
                            "beqz %[r_t8],1f\n"
                            "andi %[r_t5],%[r_t5],0x1\n"
                            "sll $3,%[r_t5],0xc\n"
                            "add $15,%[r_s3],$3\n"
                            "addi $15,$15,2048\n"
                            "move $14,$0\n"
                            "7:\n"
                            "lhu %[r_v0],16(%[r_t9])\n"
                            "lhu $3,18(%[r_t9])\n"
                            "lhu $4,20(%[r_t9])\n"
                            "lhu $5,22(%[r_t9])\n"
                            "dsll %[r_v0],%[r_v0],0x4\n"
                            "dsll $3,$3,0x4\n"
                            "dsll $4,$4,0x4\n"
                            "dsll $5,$5,0x4\n"
                            "add %[r_v0],%[r_v0],%[r_s1]\n"
                            "add $3,$3,%[r_s1]\n"
                            "add $4,$4,%[r_s1]\n"
                            "add $5,$5,%[r_s1]\n"
                            "lqc2 $vf15,0(%[r_v0])\n"
                            "lqc2 $vf16,0($3)\n"
                            "lqc2 $vf17,0($4)\n"
                            "lqc2 $vf18,0($5)\n"
                            "andi %[r_v0],%[r_s2],0x10\n"
                            "beqz %[r_v0],2f\n"
                            "nop\n"
                            "vsub.wxyz $vf7,$vf15,$vf16\n"
                            "vsub.wxyz $vf8,$vf17,$vf16\n"
                            "vopmula.xyz ACC,$vf7,$vf8\n"
                            "vopmsub.xyz $vf9,$vf8,$vf7\n"
                            "vftoi4.z $vf9,$vf9\n"
                            "qmfc2 $6,$vf9\n"
                            "pextuw %[r_v0],$0,$6\n"
                            "sll %[r_v0],%[r_v0],0x0\n"
                            "bgez %[r_v0],3f\n"
                            "nop\n"
                            "2:\n"
                            "vsub.xyz $vf1,$vf15,$vf27\n"
                            "vsub.xyz $vf2,$vf16,$vf27\n"
                            "vsub.xyz $vf3,$vf17,$vf27\n"
                            "vsub.xyz $vf4,$vf18,$vf27\n"
                            "vmax.xyz $vf5,$vf1,$vf2\n"
                            "vmax.xyz $vf5,$vf5,$vf3\n"
                            "vmax.xyz $vf5,$vf5,$vf4\n"
                            "vmini.xyz $vf6,$vf1,$vf2\n"
                            "vmini.xyz $vf6,$vf6,$vf3\n"
                            "vmini.xyz $vf6,$vf6,$vf4\n"
                            "vclipw.xy $vf5,$vf28w\n"
                            "vclipw.xy $vf6,$vf28w\n"
                            "vclipw.xy $vf5,$vf29w\n"
                            "vclipw.xy $vf6,$vf29w\n"
                            ".set at\n"
                            "li %[r_v0],0x28514a\n"
                            ".set noat\n"
                            "li $3,2064\n"
                            "vnop\n"
                            "vnop\n"
                            "vnop\n"
                            "vnop\n"
                            "cfc2.ni $4,$vi18\n"
                            "vclipw.z $vf5,$vf27w\n"
                            "vclipw.z $vf6,$vf27w\n"
                            "and $4,$4,%[r_v0]\n"
                            "bnez $4,3f\n"
                            "nop\n"
                            "vnop\n"
                            "vnop\n"
                            "vnop\n"
                            "vnop\n"
                            "cfc2.ni $4,$vi18\n"
                            "and $4,$4,$3\n"
                            "bnez $4,3f\n"
                            "nop\n"
                            "lhu %[r_v0],40(%[r_t9])\n"
                            "lhu $3,42(%[r_t9])\n"
                            "lhu $4,44(%[r_t9])\n"
                            "lhu $5,46(%[r_t9])\n"
                            "dsll %[r_v0],%[r_v0],0x4\n"
                            "dsll $3,$3,0x4\n"
                            "dsll $4,$4,0x4\n"
                            "dsll $5,$5,0x4\n"
                            "add %[r_v0],%[r_v0],%[r_s5]\n"
                            "add $3,$3,%[r_s5]\n"
                            "add $4,$4,%[r_s5]\n"
                            "add $5,$5,%[r_s5]\n"
                            "lqc2 $vf22,0(%[r_v0])\n"
                            "lqc2 $vf23,0($3)\n"
                            "lqc2 $vf24,0($4)\n"
                            "lqc2 $vf25,0($5)\n"
                            "lw %[r_v0],0(%[r_t9])\n"
                            "lw $3,4(%[r_t9])\n"
                            "lw $4,8(%[r_t9])\n"
                            "lw $5,12(%[r_t9])\n"
                            "pextlb %[r_v0],$0,%[r_v0]\n"
                            "pextlb $3,$0,$3\n"
                            "pextlb $4,$0,$4\n"
                            "pextlb $5,$0,$5\n"
                            "pextlh %[r_v0],$0,%[r_v0]\n"
                            "pextlh $3,$0,$3\n"
                            "pextlh $4,$0,$4\n"
                            "pextlh $5,$0,$5\n"
                            "qmtc2 %[r_v0],$vf1\n"
                            "qmtc2 $3,$vf2\n"
                            "qmtc2 $4,$vf3\n"
                            "qmtc2 $5,$vf4\n"
                            "vitof0.wxyz $vf1,$vf1\n"
                            "vitof0.wxyz $vf2,$vf2\n"
                            "vitof0.wxyz $vf3,$vf3\n"
                            "vitof0.wxyz $vf4,$vf4\n"
                            "lqc2 $vf9,880(%[r_s3])\n"
                            "lqc2 $vf10,848(%[r_s3])\n"
                            "vmul.xyz $vf1,$vf1,$vf22\n"
                            "vmul.xyz $vf2,$vf2,$vf23\n"
                            "vmul.xyz $vf3,$vf3,$vf24\n"
                            "vmul.xyz $vf4,$vf4,$vf25\n"
                            "vmul.wxyz $vf1,$vf1,$vf10\n"
                            "vmul.wxyz $vf2,$vf2,$vf10\n"
                            "vmul.wxyz $vf3,$vf3,$vf10\n"
                            "vmul.wxyz $vf4,$vf4,$vf10\n"
                            "vadd.wxyz $vf1,$vf1,$vf9\n"
                            "vadd.wxyz $vf2,$vf2,$vf9\n"
                            "vadd.wxyz $vf3,$vf3,$vf9\n"
                            "vadd.wxyz $vf4,$vf4,$vf9\n"
                            "vmini.wxyz $vf1,$vf1,$vf20\n"
                            "vmini.wxyz $vf2,$vf2,$vf20\n"
                            "vmini.wxyz $vf3,$vf3,$vf20\n"
                            "vmini.wxyz $vf4,$vf4,$vf20\n"
                            "vmax.wxyz $vf1,$vf1,$vf19\n"
                            "vmax.wxyz $vf2,$vf2,$vf19\n"
                            "vmax.wxyz $vf3,$vf3,$vf19\n"
                            "vmax.wxyz $vf4,$vf4,$vf19\n"
                            "vftoi0.wxyz $vf1,$vf1\n"
                            "vftoi0.wxyz $vf2,$vf2\n"
                            "vftoi0.wxyz $vf3,$vf3\n"
                            "vftoi0.wxyz $vf4,$vf4\n"
                            "sqc2 $vf1,96($15)\n"
                            "sqc2 $vf2,144($15)\n"
                            "sqc2 $vf3,192($15)\n"
                            "sqc2 $vf4,240($15)\n"
                            "lq $6,864(%[r_s3])\n"
                            "lw %[r_v0],24(%[r_t9])\n"
                            "lw $3,28(%[r_t9])\n"
                            "lw $4,32(%[r_t9])\n"
                            "lw $5,36(%[r_t9])\n"
                            "and %[r_v0],%[r_v0],$10\n"
                            "and $3,$3,$10\n"
                            "and $4,$4,$10\n"
                            "and $5,$5,$10\n"
                            "pextlh %[r_v0],$0,%[r_v0]\n"
                            "pextlh $3,$0,$3\n"
                            "pextlh $4,$0,$4\n"
                            "pextlh $5,$0,$5\n"
                            "pcpyld %[r_v0],%[r_t4],%[r_v0]\n"
                            "pcpyld $3,%[r_t4],$3\n"
                            "pcpyld $4,%[r_t4],$4\n"
                            "pcpyld $5,%[r_t4],$5\n"
                            "paddw %[r_v0],%[r_v0],$6\n"
                            "paddw $3,$3,$6\n"
                            "paddw $4,$4,$6\n"
                            "paddw $5,$5,$6\n"
                            "qmtc2 %[r_v0],$vf1\n"
                            "qmtc2 $3,$vf2\n"
                            "qmtc2 $4,$vf3\n"
                            "qmtc2 $5,$vf4\n"
                            "vitof12.xyz $vf1,$vf1\n"
                            "vitof12.xyz $vf2,$vf2\n"
                            "vitof12.xyz $vf3,$vf3\n"
                            "vitof12.xyz $vf4,$vf4\n"
                            "vmulw.xyz $vf5,$vf1,$vf15w\n"
                            "vmulw.xyz $vf6,$vf2,$vf16w\n"
                            "vmulw.xyz $vf7,$vf3,$vf17w\n"
                            "vmulw.xyz $vf8,$vf4,$vf18w\n"
                            "sqc2 $vf5,80($15)\n"
                            "sqc2 $vf6,128($15)\n"
                            "sqc2 $vf7,176($15)\n"
                            "sqc2 $vf8,224($15)\n"
                            "vftoi4.xyz $vf15,$vf15\n"
                            "vftoi4.xyz $vf16,$vf16\n"
                            "vftoi4.xyz $vf17,$vf17\n"
                            "vftoi4.xyz $vf18,$vf18\n"
                            "qmfc2 %[r_v0],$vf15\n"
                            "qmfc2 $3,$vf16\n"
                            "qmfc2 $4,$vf17\n"
                            "qmfc2 $5,$vf18\n"
                            "pand %[r_v0],%[r_v0],$11\n"
                            "pand $3,$3,$11\n"
                            "pand $4,$4,$11\n"
                            "pand $5,$5,$11\n"
                            "li $6,0x8000\n"
                            "sq %[r_v0],112($15)\n"
                            "sq $3,160($15)\n"
                            "sq $4,208($15)\n"
                            "sq $5,256($15)\n"
                            "sw $6,124($15)\n"
                            "sw $6,172($15)\n"
                            "paddw %[r_v0],%[r_v0],$3\n"
                            "paddw %[r_v0],%[r_v0],$4\n"
                            "paddw %[r_v0],%[r_v0],$5\n"
                            "pexew %[r_v0],%[r_v0]\n"
                            "li $3,0xc000\n"
                            "pdivw %[r_v0],$3\n"
                            "lq $3,256(%[r_s3])\n"
                            "lq $4,496(%[r_s3])\n"
                            "lq $5,288(%[r_s3])\n"
                            "lq $6,304(%[r_s3])\n"
                            "lq %[r_v0],352(%[r_s3])\n"
                            "sq $3,0($15)\n"
                            "sq $4,16($15)\n"
                            "sq $5,32($15)\n"
                            "sq $6,48($15)\n"
                            "sq %[r_v0],64($15)\n"
                            "pmflo %[r_v0]\n"
                            "sltiu $3,%[r_v0],256\n"
                            "bnez $3,4f\n"
                            "slt $4,%[r_v0],$0\n"
                            "bnez $4,5f\n"
                            "li %[r_v0],255\n"
                            "b 4f\n"
                            "nop\n"
                            "5:\n"
                            "move %[r_v0],$0\n"
                            "4:\n"
                            "lhu $6,704(%[r_s3])\n"
                            "multu $6,$14\n"
                            "sll %[r_v0],%[r_v0],0x4\n"
                            "lw $3,384(%[r_s3])\n"
                            "add %[r_v0],$3,%[r_v0]\n"
                            "sll $5,$14,0x2\n"
                            "add $5,$5,%[r_s3]\n"
                            "sw %[r_v0],576($5)\n"
                            "lw $3,8(%[r_v0])\n"
                            "mflo $6\n"
                            "lw $7,820(%[r_s3])\n"
                            "add $7,$7,$6\n"
                            "sw $15,8(%[r_v0])\n"
                            "addiu %[r_v0],%[r_v0],16\n"
                            "sw $7,4($3)\n"
                            "sw %[r_v0],4($15)\n"
                            "addi $15,$15,272\n"
                            "addi $14,$14,1\n"
                            "3:\n"
                            "move $9,$0\n"
                            "addi %[r_t8],%[r_t8],-1\n"
                            "addi %[r_v0],$14,-8\n"
                            "addi %[r_t9],%[r_t9],48\n"
                            "bgez %[r_v0],6f\n"
                            "addi $3,$3,1\n"
                            "bgtz %[r_t8],7b\n"
                            "nop\n"
                            "6:\n"
                            "lw %[r_v0],484(%[r_s3])\n"
                            "add %[r_v0],%[r_v0],$14\n"
                            "sw %[r_v0],484(%[r_s3])\n"
                            "beqz $14,8b\n"
                            "sll $4,%[r_t5],0xc\n"
                            "add $4,%[r_s3],$4\n"
                            "addi $4,$4,2048\n"
                            "move %[r_v0],$14\n"
                            "lhu $3,704(%[r_s3])\n"
                            "addi $7,%[r_s3],576\n"
                            "lw $5,820(%[r_s3])\n"
                            "9:\n"
                            "addi %[r_v0],%[r_v0],-1\n"
                            "lw $6,0($7)\n"
                            "sw $5,8($6)\n"
                            "addiu $7,$7,4\n"
                            "add $5,$5,$3\n"
                            "bgtz %[r_v0],9b\n"
                            "nop\n"
                            ".set at\n"
                            "li %[r_v0],0x1000d000\n"
                            ".set noat\n"
                            "10:\n"
                            "lw $3,0(%[r_v0])\n"
                            "nop\n"
                            "nop\n"
                            "nop\n"
                            "nop\n"
                            "andi $3,$3,0x100\n"
                            "bne $0,$3,10b\n"
                            "lhu $6,706(%[r_s3])\n"
                            "multu $6,$14\n"
                            "sw $4,128(%[r_v0])\n"
                            "lw $5,820(%[r_s3])\n"
                            "sw $5,16(%[r_v0])\n"
                            "mflo $6\n"
                            "sw $6,32(%[r_v0])\n"
                            "sll $6,$6,0x4\n"
                            "add $6,$6,$5\n"
                            "sw $6,820(%[r_s3])\n"
                            "li $4,256\n"
                            "sw $4,0(%[r_v0])\n"
                            "b 8b\n"
                            "addi %[r_t5],%[r_t5],1\n"
                            "1:\n"
                            ".set at\n.set reorder"
                            : [r_t9] "+r" (prim), [r_t8] "+r" (n), [r_s2] "+r" (fl), [r_s1] "+r" (vp), [r_t4] "+r" (vtxOut), [r_t5] "+r" (k), [r_v0] "+r" (c)
                            : [r_s3] "r" (w), [r_s4] "r" (vtx), [r_s5] "r" (nout)
                            : "$3", "$4", "$5", "$6", "$7", "$9", "$14", "$15", "memory");
                    }
                    DMA_WAIT();
                    asm volatile(".set noreorder\n.set noat\n"
                        "lq $18,976(%[r_s3])\n"
                        "lq $17,992(%[r_s3])\n"
                        "lq $16,1008(%[r_s3])\n"
                        ".set at\n.set reorder"
                        :
                        : [r_s3] "r" (w)
                        : "$16", "$17", "$18", "memory");
                }
            }
            }
            continue;
        }
        default:
            goto done;
        }
    }
done:
    ppp_perf_counters.c[5] += w->cnt.w[0];
    ppp_perf_counters.c[4] += w->cnt.w[1];
    ppp_work_stack_depth--;
    return w->hdr.ret;
}
}  // namespace n0020f338

