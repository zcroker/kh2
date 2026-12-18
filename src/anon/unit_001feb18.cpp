/*
 * System overview: particle ("ppp") sprite trail drawing.
 * What it does in the game: draws a trail of sprites along the trail's ring of past positions,
 *   fading colour and scale along the trail and animating the sprite frames.
 * Notes: the VU0 vector helpers are the original's inline-asm macros (bare asm statements, no
 *   clobber lists); the quad trail variants are unit_001f9010.cpp, unit_001f87f0.cpp and
 *   unit_001ff350.cpp.
 * Globals: ppp_part_scale.
 */
#include "../common/types.h"
// 001feb18: draws a trail of sprites along a ring buffer of points, fading colour and scale per step.
// The VU0 vector helpers are the inline-asm macros of the original (bare asm statements, no clobber lists).
typedef f32 FMTX[4][4] __attribute__((aligned(16)));
namespace n001feb18 {
struct Work { u8 pad0[0x10]; FMTX world; FMTX view; };
struct Frame { s16 dataOfs; s16 duration; s8 flags; u8 pad5[3]; };
struct Anim { u8 pad0[6]; s16 count; u8 pad8[8]; Frame frames[1]; };
struct AnimRef { Anim* anim; s32 x4; };
struct Bank { u8 pad0[0x14]; AnimRef* anims; };
struct DrawParam {
    u16 x00; u16 flags; u8 rgba[4];
    u32 x08; s16 x0c; s16 x0e;
    f32 (*viewMtx)[4]; u8* packet;
    s8 x18; u8 pad19[3];
    f32 (*localMtx)[4]; u8 pad20[0x10];
};
struct V16 { f32 x, y, z, w; };
struct Ring { u8 n; u8 cur; u16 f2; u16 f4; u16 f6; u8 pad[8]; V16 arr[1]; };
struct Col { u8 p[8]; u8 c0, c1, c2, c3; };
struct Info { u8 p0[4]; s32 f4; u8 p8[4]; s16 v[4]; f32 f20; f32 f24; u16 f28; u8 f30, f31, f32_, f33, f34, f35; };
struct Offs { u8 p[12]; s32* fc; };
extern Work* ppp_cur_pobj asm("ppp_cur_pobj");
extern Bank* ppp_data_header asm("ppp_data_header");
extern u8* ppp_model_packet_last asm("ppp_model_packet_last");
extern FMTX ppp_camera_matrix asm("ppp_camera_matrix");
extern FMTX ppp_view_matrix asm("ppp_view_matrix");
extern FMTX ppp_proj_matrix asm("ppp_proj_matrix");
extern f32 ppp_part_scale[] asm("ppp_part_scale");
void sceVu0SubVector(f32*, f32*, f32*) asm("sceVu0SubVector");
void sceVu0DivVector(f32*, f32*, f32) asm("sceVu0DivVector");
void sceVu0CopyVector(f32*, f32*) asm("sceVu0CopyVector");
void sceVu0CopyMatrix(f32 (*)[4], f32 (*)[4]) asm("sceVu0CopyMatrix");
void sceVu0UnitMatrix(f32 (*)[4]) asm("sceVu0UnitMatrix");
u8* func_0021d048(u8* data, DrawParam* p, s32 x) asm("func_0021d048");
f32 vec3_length(void* v) asm("vec3_length");

static inline void packCol(u8* dst, f32* src)
{
    asm volatile("lqc2 $vf31,0(%0)\n\tvftoi0.wxyz $vf31,$vf31\n\tqmfc2 $2,$vf31\n\tsb $2,0(%1)\n\tmtsab $0,4\n\tqfsrv $2,$2,$2\n\tsb $2,1(%1)\n\tqfsrv $2,$2,$2\n\tsb $2,2(%1)\n\tqfsrv $2,$2,$2\n\tsb $2,3(%1)" : : "r"(src), "r"(dst) : "$2");
}
static inline void scaleXYZ(f32* dst, f32* src, f32 s)
{
    asm volatile("lqc2 $vf31,0(%1)\n\tlqc2 $vf29,0(%0)\n\tmfc1 $2,%2\n\tqmtc2 $2,$vf30\n\tvmulx.xyz $vf29,$vf31,$vf30x\n\tsqc2 $vf29,0(%0)" : : "r"(dst), "r"(src), "f"(s) : "$2");
}
static inline void scaleW(f32* dst, f32* src, f32 s)
{
    asm volatile("lqc2 $vf31,0(%1)\n\tmfc1 $2,%2\n\tqmtc2 $2,$vf30\n\tvmulx.wxyz $vf31,$vf31,$vf30x\n\tsqc2 $vf31,0(%0)" : : "r"(dst), "r"(src), "f"(s) : "$2");
}
static inline void addV(f32* dst, f32* a, f32* b)
{
    asm volatile("lqc2 $vf31,0(%1)\n\tlqc2 $vf30,0(%2)\n\tvadd.wxyz $vf31,$vf31,$vf30\n\tsqc2 $vf31,0(%0)" : : "r"(dst), "r"(a), "r"(b));
}
static inline void subV(f32* dst, f32* a, f32* b)
{
    asm volatile("lqc2 $vf31,0(%1)\n\tlqc2 $vf30,0(%2)\n\tvsub.wxyz $vf31,$vf31,$vf30\n\tsqc2 $vf31,0(%0)" : : "r"(dst), "r"(a), "r"(b));
}
static inline void cpV(f32* dst, f32* src)
{
    asm volatile("lqc2 $vf31,0(%1)\n\tsqc2 $vf31,0(%0)" : : "r"(dst), "r"(src));
}
static inline f32 lenV(f32* v)
{
    f32 r;
    asm volatile("lqc2 $vf31,0(%1)\n\tvmul.xyz $vf31,$vf31,$vf31\n\tvaddy.x $vf31,$vf31,$vf31y\n\tvaddz.x $vf31,$vf31,$vf31z\n\tvsqrt Q,$vf31x\n\tvwaitq\n\tvaddq.x $vf31,$vf0,Q\n\tqmfc2 $2,$vf31\n\tmtc1 $2,%0" : "=f"(r) : "r"(v) : "$2");
    return r;
}
static inline void applyMat(f32* dst, f32 (*m)[4], f32* v)
{
    asm volatile("lqc2 $vf27,0(%1)\n\tlqc2 $vf28,16(%1)\n\tlqc2 $vf29,32(%1)\n\tlqc2 $vf30,48(%1)\n\tlqc2 $vf31,0(%2)\n\tvmulax.wxyz ACC,$vf27,$vf31x\n\tvmadday.wxyz ACC,$vf28,$vf31y\n\tvmaddaz.wxyz ACC,$vf29,$vf31z\n\tvmaddw.wxyz $vf27,$vf30,$vf31w\n\tsqc2 $vf27,0(%0)" : : "r"(dst), "r"(m), "r"(v));
}
static inline void mulMat(f32 (*d)[4], f32 (*m)[4], f32 (*n)[4])
{
    asm volatile("lqc2 $vf27,0(%1)\n\tlqc2 $vf28,16(%1)\n\tlqc2 $vf29,32(%1)\n\tlqc2 $vf30,48(%1)\n"
        "lqc2 $vf31,0(%2)\n\tvmulax.wxyz ACC,$vf27,$vf31x\n\tvmadday.wxyz ACC,$vf28,$vf31y\n\tvmaddaz.wxyz ACC,$vf29,$vf31z\n\tvmaddw.wxyz $vf26,$vf30,$vf31w\n\tsqc2 $vf26,0(%0)\n"
        "lqc2 $vf31,16(%2)\n\tvmulax.wxyz ACC,$vf27,$vf31x\n\tvmadday.wxyz ACC,$vf28,$vf31y\n\tvmaddaz.wxyz ACC,$vf29,$vf31z\n\tvmaddw.wxyz $vf26,$vf30,$vf31w\n\tsqc2 $vf26,16(%0)\n"
        "lqc2 $vf31,32(%2)\n\tvmulax.wxyz ACC,$vf27,$vf31x\n\tvmadday.wxyz ACC,$vf28,$vf31y\n\tvmaddaz.wxyz ACC,$vf29,$vf31z\n\tvmaddw.wxyz $vf26,$vf30,$vf31w\n\tsqc2 $vf26,32(%0)\n"
        "lqc2 $vf31,48(%2)\n\tvmulax.wxyz ACC,$vf27,$vf31x\n\tvmadday.wxyz ACC,$vf28,$vf31y\n\tvmaddaz.wxyz ACC,$vf29,$vf31z\n\tvmaddw.wxyz $vf26,$vf30,$vf31w\n\tsqc2 $vf26,48(%0)" : : "r"(d), "r"(m), "r"(n));
}

// Draws a trail of sprites along the trail's ring of past positions, fading
// colour and scale along the trail and animating the frames.
void func_001feb18(u8* a, Info* b, Offs* c) asm("func_001feb18");
void func_001feb18(u8* a, Info* b, Offs* c)
{
    FMTX M, Nm;
    V16 P, Q, R, S, colA, dCol;
    DrawParam p;
    u8* data;
    AnimRef* ref;
    s32 cnt;
    Ring* e;
    f32 zero, t, seg, u, step, prog, dp, ds;
    s32 last, nx, i0;
    if (b->f4 == 0xffff) return;
    {
        Col* col = (Col*)(a + c->fc[1] + 160);
        colA.x = (f32)col->c0; colA.y = (f32)col->c1; colA.z = (f32)col->c2; colA.w = (f32)col->c3;
        s16* q = &b->v[0];
        P.x = (f32)(b->v[0] >> 7);
        P.y = (f32)(q[1] >> 7);
        P.z = (f32)(q[2] >> 7);
        P.w = (f32)(q[3] >> 7);
    }
    cnt = b->f28 - 1;
    seg = (f32)cnt;
    sceVu0SubVector(&Q.x, &colA.x, &P.x);
    sceVu0DivVector(&dCol.x, &Q.x, seg);
    ref = &ppp_data_header->anims[b->f4];
    e = (Ring*)(a + c->fc[0] + 160);
    p.x08 = 0; p.x18 = 0; p.viewMtx = Nm;
    if (b->f34 == 0) p.flags = 128; else p.flags = 0;
    if (b->f35 == 1) p.flags |= 0x10;
    if (b->f30) p.flags |= 0x800;
    if (b->f31) p.flags |= 0x400;
    if (b->f32_) p.localMtx = (f32 (*)[4])(a + c->fc[3] + 160); else p.localMtx = 0;
    p.x0c = 0; p.x0e = 0;
    zero = 0.0f;
    prog = 1.0f;
    Anim* anim = ref->anim;
    Frame* fr = anim->frames;
    data = (u8*)anim + fr[e->f6].dataOfs;
    sceVu0CopyMatrix(M, ppp_cur_pobj->world);
    sceVu0UnitMatrix(Nm);
    step = b->f24;
    dp = (1.0f - b->f20) / seg;
    ds = step * dp;
    if (step == zero) cnt = -1;
    nx = e->cur;
    f32* arr = &e->arr[0].x;
    last = e->n - 1;
    f32 z = zero;
    i0 = nx;
    sceVu0CopyVector(&P.x, arr + nx * 4);
    nx++;
    sceVu0CopyVector(&Q.x, &P.x);
    if (i0 == last) nx = 0;
    sceVu0CopyVector(&S.x, arr + nx * 4);
    sceVu0SubVector(&R.x, &S.x, &Q.x);
    u = step;
    seg = vec3_length(&R.x);
    t = seg;
    for (;;) {
        packCol(p.rgba, &colA.x);
        scaleXYZ(&Nm[0][0], &M[0][0], prog * ppp_part_scale[0]);
        scaleXYZ(&Nm[1][0], &M[1][0], prog * ppp_part_scale[1]);
        if (b->f33) applyMat(&Nm[3][0], ppp_camera_matrix, &P.x);
        else applyMat(&Nm[3][0], ppp_view_matrix, &P.x);
        mulMat(Nm, ppp_proj_matrix, Nm);
        p.packet = ppp_model_packet_last;
        ppp_model_packet_last = func_0021d048(data, &p, ref->x4);
        if (cnt == 0) return;
        subV(&colA.x, &colA.x, &dCol.x);
        step -= ds;
        prog -= dp;
        if (step <= z) return;
        for (;;) {
            if (step <= t) {
                scaleW(&P.x, &R.x, u / seg);
                addV(&P.x, &Q.x, &P.x);
                u += step;
                t -= step;
                cnt--;
                break;
            }
            s32 o = nx;
            nx = nx + 1;
            if (o == last) nx = 0;
            if (nx == i0) return;
            cpV(&Q.x, &S.x);
            cpV(&S.x, arr + nx * 4);
            subV(&R.x, &S.x, &Q.x);
            u -= seg;
            seg = lenV(&R.x);
            t += seg;
        }
    }
}
}  // namespace n001feb18
