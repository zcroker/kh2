/*
 * System overview: drawing of cord objects (Ti::Cord), ropes or cloth strips.
 * What it does in the game: works out the normal of each quad of the cord with simple lighting,
 *   projects the points with the current projection and builds the draw packet.
 * Main functions: Ti::Cord::draw.
 * Connections: kn::Projection and the soft float helpers (dpadd, dpmul, fptodp).
 */
// team w4122 2026-12-11: MATCHED (unit row .rodata@00376020, -G0 -fno-strict-aliasing -falign-jumps=1). vs w4105: W3830Pt members are W3830QV (same type as the loop-2 buffer, so gcc's field-based alias check separates .x/.y/.z and gives the retail reloads/store order; union with h.width dropped, width = p[0].v0.y); c0/c1 stores in natural x,y,z order; en computed before the q header (gives the second q reload); soft-double helpers called by their real names (only dptofp aliased to __truncdfsf2).
// w4105 2026-12-06 best for 0x002e5518: masked diff 16 lines (w4008 draft 250). Flags -G0 -fno-strict-aliasing (+ -falign-jumps=1 removes the extra .p2align nop after the epilogue). Changes vs w4008: soft-double u written per arm with dpmul in each arm and dpadd after the join, the k!=0 arm through a named local double m (gives the retail unfolded lui/addiu/ld 0 and stops crossjumping of fptodp); en computed after q[1]/q[0]/o; sq before tq in vertex 1; pv declared before c. Left: loop-2 c0/c1 store schedule (8 lines), q header: retail reloads q twice (sched1 puts li 28/q[0] before q[1]), 1 insn short.
// w4008 2026-12-06 best for 0x002e5518 (Ti__Cord__draw): 632 vs 632 insns, frame 272 = 272, all r-loop spill slots (r 120, r1 124, k 128, st 132, en 136, r*656 140, r1*656 148/156) as in the original. Harness diff 323 lines (S98 draft 529), 101 with registers masked (S98 177). Flags: unit row -G0 -fno-strict-aliasing. Changes vs S98: l0 (n[0][r*41+j]) read BEFORE l1 (loop.c hoists the 2nd r*41 and reduces it, so the 1st stays as an in-loop mult like the original); for (r..; r++) { s32 r1 = r + 1; with k declared in its for (slot order follows pseudo creation order); q0/sq/tq f32 variables reused by both vertices and passed as *(u32*)&x (gives the original's q GPR pseudo, lw + 3 mtc1, and the move copies); tag->data before tag->addr.
// L112 2026-11-19 best draft for 0x002e5518 (builds with -fno-strict-aliasing, gcse ON, no other flags). Scorer (difflib, relocs and sp offsets masked) 227 vs 399 for the w3946 draft; 639 vs 644 insns, frame 256 vs 272. Loops 1-3 identical to the original except temp register numbers; remaining: r/r1 spill slots, q reload as lw+3 mtc1 in vertex 2, 20.0f hoist to f23 before the r loop, t0/t1 in f21/f22 swapped.
#include "../common/types.h"

asm("dptofp = __truncdfsf2");

struct W3830V { f32 x, y, z, w; } __attribute__((aligned(16)));
struct W3830QV {
    f32 x, y, z, w;
    W3830QV() {}
    W3830QV(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }
    ~W3830QV() {}
    W3830QV& operator=(const W3830QV& o) { if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); return *this; }
    W3830QV& operator*=(f32 s) { asm volatile("lqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(this), "f"(s) : "$8", "memory"); return *this; }
} __attribute__((aligned(16)));
struct W3830QI { s32 x, y, z; f32 q; } __attribute__((aligned(16)));
struct W3830Mtx {
    W3830V r[4];
    W3830Mtx() {}
    // 128-bit lq/sq copy (hand-written inline asm in the original)
    W3830Mtx(const W3830Mtx& o) { asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory"); }
};
struct W3830Pt { W3830QV v0, pos, vel, acc, frc, imp; };
typedef unsigned int w3830_u128 __attribute__((mode(TI)));
struct W3830Cloth {
    W3830Pt p[41];
    u8 pad[0x1150 - 41 * 96];
    f32 tbl[12];
    W3830QV n[21][41];
    W3830QI scr[21][41];
};
struct W3830GifTag { u64 nloop:15; u64 eop:1; u64 pad:30; u64 pre:1; u64 prim:11; u64 flg:2; u64 nreg:4; u64 r0:4; u64 rr:60; u64 data; u64 addr; };

#define W3830_RGBAQ(r, g, b, a, q) ((u64)(r) | ((u64)(g) << 8) | ((u64)(b) << 16) | ((u64)(a) << 24) | ((u64)(q) << 32))
#define W3830_ST(s, t) ((u64)(s) | ((u64)(t) << 32))
#define W3830_XYZ(x, y, z) ((u64)(x) | ((u64)(y) << 16) | ((u64)(z) << 32))

extern "C" {
s32 w3830_abs(s32) asm("_ZN2YS3absEi");
f32 w3830_screenz(void*) asm("_ZNK2kn10Projection10getScreenZEv");
void* func_00106a18(s32);
f32 func_002f8870(f32);
void* func_00133ba0(s32, s32, s32);

static inline f32 w3830_bitsf(u32 u) { union { f32 f; u32 u; } c; c.u = u; return c.f; }
static inline u32 w3830_fbits(f32 f) { union { f32 f; u32 u; } c; c.f = f; return c.u; }

// VU0 macro code (hand-written inline asm in the original): face normals of the two
// triangles of a quad, added into the vertex normals a[0], a[1], b[0] and a[1], b[0], b[1].
static inline void w3830_quad_normals(W3830QV* c, W3830QV* p, W3830QV* a, W3830QV* b) {
    asm volatile(
        ".set noreorder\n\t"
        "lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 16(%0)\n\tlqc2 $vf3, 0(%1)\n\tlqc2 $vf4, 16(%1)\n\t"
        "vsub.xyz $vf5, $vf4, $vf3\n\tvsub.xyz $vf6, $vf1, $vf4\n\t"
        "vopmula.xyz ACC, $vf5, $vf6\n\tvopmsub.xyz $vf7, $vf6, $vf5\n\t"
        "vmul.xyz $vf8, $vf7, $vf7\n\tvaddy.x $vf8, $vf8, $vf8y\n\tvaddz.x $vf8, $vf8, $vf8z\n\t"
        "vrsqrt Q, $vf0w, $vf8x\n\tvwaitq\n\tvmulq.xyz $vf8, $vf7, Q\n\tvmove.w $vf8, $vf0\n\t"
        "lqc2 $vf5, 0(%2)\n\tlqc2 $vf6, 16(%2)\n\tlqc2 $vf7, 0(%3)\n\t"
        "vadd.wxyz $vf5, $vf5, $vf8\n\tvadd.wxyz $vf6, $vf6, $vf8\n\tvadd.wxyz $vf7, $vf7, $vf8\n\t"
        "sqc2 $vf5, 0(%2)\n\tsqc2 $vf6, 16(%2)\n\tsqc2 $vf7, 0(%3)\n\t"
        "vsub.xyz $vf5, $vf1, $vf2\n\tvsub.xyz $vf6, $vf4, $vf1\n\t"
        "vopmula.xyz ACC, $vf5, $vf6\n\tvopmsub.xyz $vf7, $vf6, $vf5\n\t"
        "vmul.xyz $vf8, $vf7, $vf7\n\tvaddy.x $vf8, $vf8, $vf8y\n\tvaddz.x $vf8, $vf8, $vf8z\n\t"
        "vrsqrt Q, $vf0w, $vf8x\n\tvwaitq\n\tvmulq.xyz $vf8, $vf7, Q\n\tvmove.w $vf8, $vf0\n\t"
        "lqc2 $vf5, 16(%2)\n\tlqc2 $vf6, 0(%3)\n\tlqc2 $vf7, 16(%3)\n\t"
        "vadd.wxyz $vf5, $vf5, $vf8\n\tvadd.wxyz $vf6, $vf6, $vf8\n\tvadd.wxyz $vf7, $vf7, $vf8\n\t"
        "sqc2 $vf5, 16(%2)\n\tsqc2 $vf6, 0(%3)\n\tsqc2 $vf7, 16(%3)\n\t.set reorder"
        : : "r"(c), "r"(p), "r"(a), "r"(b) : "memory");
}

// VU0: normalize v in place (the length comes back in an FPU register and is unused).
static inline void w3830_normalize(W3830QV* v) {
    f32 len;
    asm volatile(
        ".set noreorder\n\t"
        "lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\t"
        "vsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\t"
        "vdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)\n\t.set reorder"
        : "=f"(len) : "r"(v) : "$8", "memory");
}

// VU0: m.r[0..2] *= s.x, s.y, s.z
static inline void w3830_scale(W3830Mtx* m, W3830QV* s) {
    asm volatile(
        ".set noreorder\n\t"
        "lqc2 $vf4, 0(%1)\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 16(%0)\n\tlqc2 $vf3, 32(%0)\n\t"
        "vmulx.wxyz $vf1, $vf1, $vf4x\n\tvmuly.wxyz $vf2, $vf2, $vf4y\n\tvmulz.wxyz $vf3, $vf3, $vf4z\n\t"
        "sqc2 $vf1, 0(%0)\n\tsqc2 $vf2, 16(%0)\n\tsqc2 $vf3, 32(%0)\n\t.set reorder"
        : : "r"(m), "r"(s) : "memory");
}

// VU0: xyz dot product
static inline f32 w3830_dot(W3830QV* a, W3830QV* b) {
    f32 r;
    asm volatile(
        ".set noreorder\n\t"
        "lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvmul.xyz $vf1, $vf1, $vf2\n\t"
        "vaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0\n\t.set reorder"
        : "=f"(r) : "r"(a), "r"(b) : "$8", "memory");
    return r;
}

// VU0: perspective transform of v by m to fixed-point screen coordinates.
static inline void w3830_project(W3830QI* o, W3830Mtx* m, W3830QV* v) {
    asm volatile(
        ".set noreorder\n\t"
        "lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\t"
        "lqc2 $vf5, 0(%2)\n\tvmove.w $vf5, $vf0\n\t"
        "vmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\t"
        "vmaddw.wxyz $vf5, $vf4, $vf5w\n\tvdiv Q, $vf0w, $vf5w\n\tvwaitq\n\tvmove.w $vf5, $vf0\n\t"
        "vmulq.wxyz $vf5, $vf5, Q\n\tvftoi4.xy $vf5, $vf5\n\tvftoi0.z $vf5, $vf5\n\tsqc2 $vf5, 0(%0)\n\t.set reorder"
        : : "r"(o), "r"(m), "r"(v) : "memory");
}

// VU0: screen-space winding (cross product of two edges) of c, b, a into r.
static inline void w3830_winding(W3830QV* r, W3830QI* c, W3830QI* b, W3830QI* a) {
    asm volatile(
        ".set noreorder\n\t"
        "lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tlqc2 $vf3, 0(%3)\n\t"
        "vitof4.xy $vf1, $vf1\n\tvitof4.xy $vf2, $vf2\n\tvitof4.xy $vf3, $vf3\n\t"
        "vsub.xy $vf2, $vf2, $vf1\n\tvsub.xy $vf3, $vf3, $vf1\n\t"
        "vopmula.xyz ACC, $vf2, $vf3\n\tvopmsub.xyz $vf1, $vf3, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
        : : "r"(r), "r"(c), "r"(b), "r"(a) : "memory");
}

static inline u64* w3830_vtx(u64* o, u64 l, u64 q, u64 su, u64 tv, W3830QI* c, u64 adc) {
    o[0] = W3830_RGBAQ(l, l, l, 0x80, q);
    o[1] = 1;
    o[2] = W3830_ST(su, tv);
    o[3] = 2;
    o[4] = W3830_XYZ(c->x, c->y, c->z);
    o[5] = adc;
    return o + 6;
}

// Draws a cord (rope or cloth strip) object: works out quad normals and simple
// lighting, projects the points to the screen, and writes the vertices into
// packet `pk` with texture `tex0`.
void Ti__Cord__draw(W3830Cloth* s, W3830Mtx* mtx, s32 pk, u64 tex0) {
    for (s32 i = 0; i < 21; i++)
        for (s32 j = 0; j < 41; j++)
            s->n[i][j] = W3830QV(0.0f, 0.0f, 0.0f, 0.0f);
    {
        W3830QV buf[4];
        W3830QV* c0 = &buf[0];
        W3830QV* c1 = &buf[1];
        W3830QV* p0 = &buf[2];
        W3830QV* p1 = &buf[3];
        for (s32 i = 0; i < 20; i++) {
            W3830QV* a = s->n[i];
            W3830QV* b = s->n[i + 1];
            f32 d = s->p[0].v0.y / 20.0f;
            f32 z0 = (f32)(i - 10) * d;
            f32 z1 = (f32)(i - 9) * d;
            f32 k0 = s->tbl[w3830_abs(i - 10)];
            f32 k1 = s->tbl[w3830_abs(i - 9)];
            for (s32 j = 0; j < 41; j++) {
                W3830QV* t;
                c0->x = s->p[j].pos.x; c0->y = k0 * s->p[j].pos.y; c0->z = z0; c1->x = s->p[j].pos.x; c1->y = k1 * s->p[j].pos.y; c1->z = z1;
                if (j != 0) {
                    w3830_quad_normals(c0, p0, a, b);
                    a++;
                    b++;
                }
                t = c0; c0 = p0; p0 = t;
                t = c1; c1 = p1; p1 = t;
            }
        }
    }
    W3830QV light(0.0f, -1.0f, 0.0f, 0.0f);
    w3830_normalize(&light);
    W3830Mtx m = *mtx;
    W3830QV v(100.0f, 100.0f, 100.0f, 1.0f);
    w3830_scale(&m, &v);
    f32 lim = 1.0f / func_002f8870(w3830_screenz(func_00106a18(1)));
    for (s32 i = 0; i < 21; i++) {
        for (s32 j = 0; j < 41; j++) {
            W3830QV& n = s->n[i][j];
            n *= 1.0f / n.w;
            f32 l = -w3830_dot(&light, &n) * 128.0f;
            if (l > 128.0f) l = 128.0f;
            if (l < 0.0f) l = 0.0f;
            v.x = s->p[j].pos.x;
            n.w = l;
            v.y = s->tbl[w3830_abs(i - 10)] * s->p[j].pos.y;
            v.z = (f32)(i - 10) * s->p[0].v0.y / 20.0f;
            w3830_project(&s->scr[i][j], &m, &v);
        }
    }
    f32 n20 = 20.0f;
    W3830GifTag* tag = (W3830GifTag*)func_00133ba0(pk, 5082, 0x13000000);
    *(w3830_u128*)tag = 0;
    tag->nloop = 5081;
    tag->eop = 1;
    tag->nreg = 1;
    tag->r0 = 0xe;
    tag->data = tex0;
    tag->addr = 6;
    u64* q = (u64*)(tag + 1);
    W3830QI* pv = 0;
    W3830QI* c = 0;
    W3830QI* pp;
    s32 r;
    for (r = 0; r < 20; r++) { s32 r1 = r + 1;
        f32 t0 = (f32)r / n20;
        f32 t1 = (f32)r1 / n20;
        for (s32 k = 0; k < 2; k++) {
            s32 st = k == 0 ? 0 : 20;
            u64 adc = 4;
            u32 fl = 0;
            s32 en = k != 0 ? 40 : 20;
            q[1] = 0;
            q[0] = 0x1c;
            u64* o = q + 2;
            for (s32 j = st; j <= en; j++) {
                double d;
                if (k != 0) { double m = 0.66015625499999997; d = (1.0f - (f32)(j - st) / 20.0f) * m; }
                else d = (f32)j / 20.0f * 0.66015625499999997;
                f32 u = d + 0.041015625;
                s32 l0 = (s32)s->n[0][r * 41 + j].w;
                s32 l1 = (s32)s->n[r1][j].w;
                pp = pv; pv = c; c = &s->scr[r][j];
                f32 q0 = c->q;
                f32 sq = u * q0;
                f32 tq = t0 * q0;
                fl <<= 1;
                if (lim < q0 || q0 < 0.0f) fl |= 1;
                if (fl & 7) adc = 12;
                else if (j != 0) {
                    w3830_winding(&v, c, pv, pp);
                    bool f = v.z >= 0.0f;
                    adc = f ? 4 : 12;
                }
                o = w3830_vtx(o, l0, *(u32*)&q0, *(u32*)&sq, *(u32*)&tq, c, adc);

                pp = pv; pv = c; c = &s->scr[r1][j];
                q0 = c->q;
                sq = u * q0;
                tq = t1 * q0;
                fl <<= 1;
                if (lim < q0 || q0 < 0.0f) fl |= 1;
                if (fl & 7) adc = 12;
                else if (j != 0) {
                    w3830_winding(&v, c, pv, pp);
                    bool f = v.z >= 0.0f;
                    adc = f ? 12 : 4;
                }
                o = w3830_vtx(o, l1, *(u32*)&q0, *(u32*)&sq, *(u32*)&tq, c, adc);
            }
            q += 254;
        }
    }
}
}
