/*
 * System overview: one particle draw function, drawDistShipoly (plain C).
 * What it does in the game: draws a distortion polygon strip for an effect: projects the vertices
 *   to the screen (ppp_project_point_on_screen), blends the colour with fade and pulse values and
 *   sends the packet by DMA (gif_dma_wait, dma_wait_and_send).
 * Globals: ppp_proj_matrix.
 * Connections: the Shipoly effect steps in unit_002029a0.cpp.
 */
/* 001f25d0 drawDistShipoly, team w4339 2026-12-18. Row: src/anon/unit_001f25d0.c .rodata@00370178 -G0 -fno-strict-aliasing.
   Source model: offset.x/.y computed whole inside each mode arm from the globals; fade set in an if/else; one
   function-scope float `a` used for the fade frame count (a = c * ratio; a = (f32)(s32)a;) and again as the
   loop-1 value (a = i / (n-1); tA[i] = a; a -= 0.5f; a *= spread + 1; a += 0.5f; tB[i] = a;), so both share
   retail's f2. VU0 lerp/projection stay as asm volatile blocks (lqc2/sqc2/VU0 macro ops gcc cannot emit). */
#include "../common/types.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V25d0;
typedef struct { s32 x, y, z, w; } __attribute__((aligned(16))) I25d0;
typedef unsigned int u128_25d0 __attribute__((mode(TI)));
typedef union { u128_25d0 q; u64 d[2]; u32 w[4]; } Q25d0;

typedef struct {
    u8 pad0[8];
    u8 mode;     /* 0x08 */
    u8 pad9[9];
    u8 count;    /* 0x12 */
    u8 seg;      /* 0x13 */
    u8 zmode;    /* 0x14 */
    u8 blend;    /* 0x15 */
    u8 pulse;    /* 0x16 */
    u8 fade;     /* 0x17 */
    f32 ratio;   /* 0x18 */
} O25d0;

typedef struct {
    u8 pad0[6];
    u16 num;     /* 0x06 */
    u8 pad8[0x10];
    f32 spread;  /* 0x18 */
} P25d0;

typedef struct {
    u8 pad0[8];
    u8 r, g, b, a;
} C25d0;

extern s32 D_00352be4, D_00352be8, D_00352bec, D_00352bf0, D_00352bf4, D_00352bf8, D_00352bfc;
extern f32 ppp_proj_matrix[];
void dma_wait_and_send(u32);
void gif_dma_wait(void);
s32 ppp_project_point_on_screen(V25d0*, I25d0*, f32*);

/* VU0 macro: out = q * t + p * (1 - t) */
#define LERP(out, q, p, t) \
    asm volatile(".set noreorder\n" \
        "lqc2 $vf4,0(%1)\n" \
        "lqc2 $vf5,0(%2)\n" \
        "qmtc2 %3,$vf6\n" \
        "vaddw.x $vf7,$vf0,$vf0w\n" \
        "vsub.x $vf8,$vf7,$vf6\n" \
        "vmulax.xyzw ACC,$vf4,$vf6x\n" \
        "vmaddx.xyzw $vf9,$vf5,$vf8x\n" \
        "sqc2 $vf9,0(%0)\n" \
        ".set reorder\n" : : "r"(out), "r"(q), "r"(p), "r"(t) : "memory")

/* VU0 macro: perspective transform to screen */
#define PROJ(out, v, m, ofs, scl) \
    asm volatile(".set noreorder\n" \
        "lqc2 $vf12,0(%1)\n" \
        "lqc2 $vf4,0(%2)\n" \
        "lqc2 $vf5,16(%2)\n" \
        "lqc2 $vf6,32(%2)\n" \
        "lqc2 $vf7,48(%2)\n" \
        "vmulax.xyzw ACC,$vf4,$vf12x\n" \
        "vmadday.xyzw ACC,$vf5,$vf12y\n" \
        "vmaddaz.xyzw ACC,$vf6,$vf12z\n" \
        "vmaddw.xyzw $vf12,$vf7,$vf12w\n" \
        "vdiv Q,$vf0w,$vf12w\n" \
        "lqc2 $vf4,0(%3)\n" \
        "lqc2 $vf5,0(%4)\n" \
        "vwaitq\n" \
        "vmulq.xyz $vf12,$vf12,Q\n" \
        "vadd.xy $vf12,$vf12,$vf4\n" \
        "vmul.xy $vf12,$vf12,$vf5\n" \
        "sqc2 $vf12,0(%0)\n" \
        ".set reorder\n" : : "r"(out), "r"(v), "r"(m), "r"(ofs), "r"(scl) : "memory")

// Draws a distortion polygon strip for an effect: projects the vertices to the
// screen, blends colour with fade and pulse values, and sends the packet by DMA.
void drawDistShipoly(O25d0* self, P25d0* prm, C25d0* col, V25d0* verts)
{
    V25d0 scale;
    V25d0 offset;
    I25d0 colB;
    I25d0 colA;
    Q25d0* bufs[2];
    f32 tA[16];
    f32 tB[16];
    V25d0 v;
    I25d0 o1;
    I25d0 o2;
    s32 w, h;
    s32 cnt;
    s32 dir;
    s32 n;
    s32 j, i, bi, ok, k;
    f32 fade, fadeIn, fadeOut, pulse, pstep;
    Q25d0* p;
    f32 a;

    fadeOut = 0.0f;
    cnt = self->count;
    pulse = 0.0f;
    fadeIn = 0.0f;
    pstep = 0.0f;
    fade = 1.0f;
    dir = 0;
    if (prm->num < 3) return;

    if (self->mode == 1) {
        offset.x = (f32)(D_00352bec / 2 - 2048);
        offset.y = (f32)(D_00352bf0 / 2 - 2048);
    } else {
        offset.x = (f32)(D_00352be4 / 2 - 2048);
        offset.y = (f32)(D_00352be8 / 2 - 2048);
    }
    scale.x = 0.0009765625f;
    scale.y = 0.0009765625f;

    if (self->fade) {
        f32 c = (f32)cnt;
        f32 b;
        a = c * self->ratio;
        a = (f32)(s32)a;
        b = c - a;
        if (a <= 0.0f) fade = 1.0f; else fade = 0.0f;
        if (a > 0.0f) fadeIn = 1.0f / a;
        if (b > 0.0f) fadeOut = 1.0f / b;
    }

    bufs[0] = (Q25d0*)0x70000000;
    bufs[1] = (Q25d0*)0x70002000;
    p = (Q25d0*)0x70000000;
    k = 0;
    p[k].q = 0;
    p[k].w[0] = 0x70000008;
    k++;
    p[k].d[0] = (7ULL << 60) | 0x8001;
    p[k].d[1] = 0xeeeeeee;
    k++;
    if (!self->zmode) {
        p[k].d[0] = 0x7000d;
        p[k].d[1] = 0x47;
        k++;
    } else {
        p[k].d[0] = 0x3000d;
        p[k].d[1] = 0x47;
        k++;
    }
    p[k].d[0] = (u64)(s32)(D_00352bf4 | 0x31000000) | (1ULL << 32);
    p[k].d[1] = 0x4e;
    k++;
    if (self->mode == 1) p[k].d[0] = (u64)(D_00352bf8 << 5) | ((u64)(D_00352bec / 64) << 14) | (10ULL << 26) | (10ULL << 30);
    else p[k].d[0] = (u64)(D_00352bfc << 5) | ((u64)(D_00352be4 / 64) << 14) | (10ULL << 26) | (10ULL << 30);
    p[k].d[1] = 6;
    k++;
    switch (self->blend) {
    case 0: p[k].d[0] = (1ULL << 39) | 0x44; break;
    case 1: p[k].d[0] = (1ULL << 39) | 0x48; break;
    case 2: p[k].d[0] = (1ULL << 39) | 0x42; break;
    }
    p[k].d[1] = 0x42;
    k++;
    p[k].d[0] = 0x60;
    p[k].d[1] = 0x14;
    k++;
    p[k].d[0] = 0;
    p[k].d[1] = 8;
    k++;
    p[k].d[0] = 0;
    p[k].d[1] = 0x3f;
    i = 0;
    dma_wait_and_send(0x70000000);
    gif_dma_wait();

    n = self->seg * 2 + 2;
    {
        Q25d0* b0 = bufs[0];
        Q25d0* b1 = bufs[1];
        b0[0].q = b1[0].q = 0;
        b0[0].w[0] = b1[0].w[0] = (n * 3 + 1) | 0x70000000;
        b0[1].d[0] = b1[1].d[0] = (u64)n | (1ULL << 15) | (1ULL << 46) | (0x5cULL << 47) | (3ULL << 60);
        b0[1].d[1] = b1[1].d[1] = 0x412;
    }
    n = (u32)n >> 1;

    colA.x = col->r;
    colA.y = col->g;
    colA.z = col->b;
    colA.w = col->a;
    colB = colA;

    for (; i < n; i++) {
        a = (f32)i / (f32)(n - 1);
        tA[i] = a;
        if (!self->fade) {
            a -= 0.5f;
            a *= prm->spread + 1.0f;
            a += 0.5f;
            tB[i] = a;
        }
    }

    bi = 0;
    for (j = 0; j < cnt; j++) {
        ok = 1;
        if (self->fade) {
            if (fade >= 1.0f && !dir) dir = 1;
            if (!dir) fade += fadeIn;
            else fade -= fadeOut;
            if (fade < 0.0f) fade = 0.0f;
            else if (fade >= 1.0f) fade = 1.0f;
            for (i = 0; i < n; i++) tB[i] = (tA[i] - 0.5f) * (prm->spread * fade + 1.0f) + 0.5f;
        }
        if (self->pulse) {
            pulse = 0.0f;
            pstep = 2.0f / (f32)(n - 1);
        }
        p = bufs[bi];
        bi ^= 1;
        k = 2;
        for (i = 0; i < n; i++) {
            V25d0* q;
            V25d0* d;
            f32 a = (f32)col->a;
            f32 t = tA[i];
            if (self->pulse) {
                a *= pulse;
                pulse += pstep;
                if (pulse >= 1.0f) {
                    pulse = 1.0f;
                    pstep = -pstep;
                } else if (pulse <= 0.0f) {
                    pulse = 0.0f;
                }
            }
            q = &verts[j];
            colB.w = (s32)a;
            colA.w = (s32)a;
            LERP(&v, q + 256, q, t);
            v.w = 1.0f;
            if (!ppp_project_point_on_screen(&v, &o1, ppp_proj_matrix)) { ok = 0; break; }
            LERP(&v, q + 257, q + 1, t);
            v.w = 1.0f;
            if (!ppp_project_point_on_screen(&v, &o2, ppp_proj_matrix)) { ok = 0; break; }
            t = tB[i];
            LERP(&v, q + 256, q, t);
            v.w = 1.0f;
            d = (V25d0*)&p[k++];
            PROJ(d, &v, ppp_proj_matrix, &offset, &scale);
            d->z = 1.0f;
            d->w = 1.0f;
            *(I25d0*)&p[k++].q = colA;
            o1.x -= 8;
            o1.y -= 8;
            *(I25d0*)&p[k++].q = o1;
            LERP(&v, q + 257, q + 1, t);
            v.w = 1.0f;
            d = (V25d0*)&p[k++];
            PROJ(d, &v, ppp_proj_matrix, &offset, &scale);
            d->z = 1.0f;
            d->w = 1.0f;
            *(I25d0*)&p[k++].q = colB;
            o2.x -= 8;
            o2.y -= 8;
            *(I25d0*)&p[k++].q = o2;
        }
        gif_dma_wait();
        if (ok) dma_wait_and_send((u32)p);
    }
    gif_dma_wait();
}


