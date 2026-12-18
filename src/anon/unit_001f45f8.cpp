/*
 * System overview: particle program commands for thunder effects and part transforms (the "ppp"
 *   effect scripts, Ke and Ei families).
 * What it does in the game: the effect system runs small per-part programs; this file holds the
 *   thunder bolt parts (pppKeTh, pppKeThTp and the KeThCp draw), set-up and end steps that clear or
 *   free a part's work area, a step that adds the command's rate values to a part's rotation and
 *   position (and one that undoes them), and a command that creates child particle objects.
 * Main functions: pppKeTh, pppKeThTp, pppEiDrawShipolyDes (frees the work buffer), plus many
 *   unnamed init/step/draw programs (func_001f44xx-001f56xx).
 * Globals: ppp_part_mng, ppp_data_header, ppp_cur_pobj, ppp_part_scale, ppp_stop,
 *   ke_lns_default_head.
 * Connections: the same particle program runtime as the lens flare commands (unit_001fb350.cpp).
 * Struct layouts: src/anon/unit_001f45f8_structs.h.
 */
// Linked unit 0x001f4498-0x001f5670 (ppp programs; one namespace per old matched source, gap functions written for the unit).
#include "../common/types.h"
#include "unit_001fb350_obj.h"  // PppPObj (work areas at 0xa0), PppCmd (offs[])
#include "unit_001f45f8_structs.h"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
// gcc 3.2 soft-float double helpers in this toolchain: bind them to the retail libgcc copies.
asm("dptofp = __truncdfsf2");

// 001f4498 (was gap)
namespace n001f4498 {
typedef unsigned int u128 __attribute__((mode(TI)));
struct S {
    s32 w0; u8 b4; u8 b5; u16 h6; s32 w8;
    f32 f12, f16, f20, f24, f28, f32_, f36, f40;
    u8 pad44[112 - 44];
    u128 q112, q128, q144, q160, q176, q192;
    f32 f208, f212, f216; s32 w220;
};
struct G { u8 pad[171]; u8 b171; };
struct W0 { s32 w0; };  // first word of S, stored through its own view (s->w0 changes the schedule)
extern G* ppp_part_mng asm("ppp_part_mng");
// Effect part set-up: clears the work area of the part (matrices, timers, flags) before
// it starts running.
void func_001f4498(u8* self, PppCmd* t) asm("func_001f4498");
void func_001f4498(u8* self, PppCmd* t) {
 u8* b = self + t->offs[3];
 S* s = (S*)(b + 0xa0);
 ((W0*)(b + 0xa0))->w0 = 0;
 s->q112 = 0; s->q128 = 0; s->q144 = 0; s->q160 = 0; s->q176 = 0; s->q192 = 0;
 s->w220 = 0; s->b4 = 0; s->b5 = 1; s->w8 = 0; s->h6 = 0;
 s->f40 = s->f36 = s->f208 = s->f212 = s->f216 = s->f24 = s->f28 = s->f32_ = s->f12 = s->f16 = s->f20 = 0.0f;
 ppp_part_mng->b171 = 1;
}
}  // namespace n001f4498

// 001f4520 (was gap)
namespace n001f4520 {
typedef unsigned int u128 __attribute__((mode(TI)));
struct R { u8 pad[12]; f32 a12; u8 pad16[32 - 16]; f32 a32; u8 pad36[44 - 36]; f32 a44; u8 pad48[56 - 48]; f32 a56, a60, a64;
           u8 pad68[92 - 68]; f32 a92, a96, a100; u8 pad104[128 - 104]; f32 a128; };
struct S {
    s32 w0; u8 b4; u8 b5; u16 h6; s32 w8;
    f32 f12, f16, f20, f24, f28, f32_, f36, f40;
    u8 pad44[112 - 44];
    f32 f112, f116, f120; u8 pad124[4];
    u128 q128, q144; f32 f160, f164, f168, f172; u128 q176, q192;
    f32 f208, f212, f216; R* r;
};
// Undoes a particle transform's per-frame changes: subtracts the stored rate values from
// the position, rotation and scale fields and clears their velocities.
void func_001f4520(PppPObj* self, PppCmd* t) asm("func_001f4520");
void func_001f4520(PppPObj* self, PppCmd* t) {
    S* s = (S*)(self->work + t->offs[3]);
    R* r = s->r;
    s->f160 -= r->a92;
    s->f164 -= r->a96;
    s->f168 -= r->a100;
    s->q176 = 0;
    s->q192 = 0;
    s->f208 -= r->a128;
    s->f212 = s->f216 = 0.0f;
    s->f112 -= r->a56;
    s->f116 -= r->a60;
    s->f120 -= r->a64;
    s->q128 = 0;
    s->q144 = 0;
    s->f12 -= r->a44;
    s->f16 = s->f20 = 0.0f;
    s->f24 -= r->a32;
    s->f28 = s->f32_ = 0.0f;
}
}  // namespace n001f4520

// 001f45f8 (was src/anon/tiny_auto80_queue.cpp)
namespace n001f45f8 {
extern u8 ppp_data_header asm("ppp_data_header");
// alloc_aligned16
extern "C" void pppFree(...) asm("pppFree");
// Effect part end: frees its work buffer.
/*TARGET 001f45f8*/
void pppEiDrawShipolyDes(u32 pppPObj, u8* pppCmd) asm("_Z19pppEiDrawShipolyDesjPh");
void pppEiDrawShipolyDes(u32 pppPObj, u8* pppCmd) {
    WorkShipolyDes* s0 = (WorkShipolyDes*)(((PppPObj*)pppPObj)->work + ((PppCmd*)pppCmd)->offs[3]);
    u32 v = s0->buf;
    if (v != 0) {
        pppFree(*(u32*)&ppp_data_header, v);
        s0->buf = 0;
    }
}
}  // namespace n001f45f8

// 001f4640 (was src/anon/batch_w2438.c)
namespace n001f4640 {
extern s32 D_00352bec asm("D_00352bec");
extern s32 D_00352bf0 asm("D_00352bf0");
static inline int inr_001f4640(s32 v, s32 lo, s32 hi)
{
    if (v < lo) return 0;
    if (v > hi) return 0;
    return 1;
}
/*TARGET 001f4640*/
/* VU0 project + screen clip test. */
s32 ppp_project_point_on_screen(f32* v, s32* o, f32* m) asm("ppp_project_point_on_screen");
/* VU0 project + screen clip test. */
s32 ppp_project_point_on_screen(f32* v, s32* o, f32* m)
{
    s32 cx = D_00352bec;
    s32 cy = D_00352bf0;
    s32 xmin, ymin, xmax, ymax, r;
    xmax = cx + 2048;
    xmin = 2048 - cx;
    ymax = cy + 2048;
    ymin = 2048 - cy;
    asm volatile(
        "lqc2 $vf12,0(%0)\n"
        "lqc2 $vf4,0(%2)\n"
        "lqc2 $vf5,16(%2)\n"
        "lqc2 $vf6,32(%2)\n"
        "lqc2 $vf7,48(%2)\n"
        "vmulax.xyzw ACC,$vf4,$vf12x\n"
        "vmadday.xyzw ACC,$vf5,$vf12y\n"
        "vmaddaz.xyzw ACC,$vf6,$vf12z\n"
        "vmaddw.xyzw $vf14,$vf7,$vf12w\n"
        "vdiv Q,$vf0w,$vf14w\n"
        "vmove.xyzw $vf15,$vf14\n"
        "vsub.w $vf15,$vf15,$vf15\n"
        "vwaitq\n"
        "vmulq.xyz $vf15,$vf15,Q\n"
        "vftoi4.xyz $vf15,$vf15\n"
        "sqc2 $vf15,0(%1)\n"
        : : "r"(v), "r"(o), "r"(m) : "memory");
    r = inr_001f4640(o[0], xmin << 4, xmax << 4);
    s32 lo = ymin << 4, hi = ymax << 4;
    if (o[1] < lo) r = 0;
    else if (o[1] > hi) r = 0;
    if (o[2] <= 0) r = 0;
    return r;
}
}  // namespace n001f4640

// 001f46f8 (was src/anon/batch_w3856_nsa.c)
namespace n001f46f8 {
typedef unsigned int u128_46 __attribute__((mode(TI)));
typedef struct { u16 r, g, b, a; } C46;
typedef struct { u8 pad[0x80]; PppTblEnt* tbl; u8 pad84[0x24]; u64 flags; } M46;
typedef struct { u8 pad[0x10]; f32 m0[12]; f32 m1[4]; } K46;
/* emitter parameters */
typedef struct {
    s32 id;          /* 0x00 */
    s32 tex;         /* 0x04 */
    s32 texofs;      /* 0x08 */
    C46 col[4];      /* 0x0c */
    f32 f2c;         /* 0x2c */
    f32 f30;         /* 0x30 */
    f32 f34;         /* 0x34 */
    f32 f38;         /* 0x38 */
    f32 f3c;         /* 0x3c */
    f32 f40;         /* 0x40 */
    f32 f44;         /* 0x44 */
    f32 f48;         /* 0x48 */
    f32 f4c;         /* 0x4c */
    u16 angle;       /* 0x50 */
    u8 b52;          /* 0x52 */
    u8 b53;          /* 0x53 */
    u8 pad54;
    u8 fl55;         /* 0x55 */
    u8 fl56;         /* 0x56 */
    u8 fl57;         /* 0x57 */
    u8 fl58;         /* 0x58 */
} P46;
/* particle state at owner + ofs + 160 */
typedef struct {
    u8 pad0[4];
    u8 flags;        /* 0x04 */
    u8 pad5[0x10 - 5];
    u8 c0[8];        /* 0x10 */
    u8 pad18[4];
    f32 f1c;         /* 0x1c */
    s8 c1[8];        /* 0x20 */
    f32 f28;         /* 0x28 */
    f32 f2c;         /* 0x2c */
    f32 f30;         /* 0x30 */
    f32 f34;         /* 0x34 */
    f32 f38;         /* 0x38 */
    f32 f3c;         /* 0x3c */
    f32 f40;         /* 0x40 */
    f32 f44;         /* 0x44 */
    f32 f48;         /* 0x48 */
    f32 f4c;         /* 0x4c */
    u8 b50;          /* 0x50 */
    u8 b51;          /* 0x51 */
    u8 n;            /* 0x52 */
    u8 pad53[0x60 - 0x53];
    u8* data;        /* 0x60 */
    void* tex;       /* 0x64 */
    f32 f68;         /* 0x68 */
    f32 f6c;         /* 0x6c */
    C46 col[4];      /* 0x70 */
} E46;
typedef struct {
    u8 c0[8];        /* 0x00 */
    u8 pad8[4];
    f32 size;        /* 0x0c */
    s8 c1[8];        /* 0x10 */
    f32 f18;         /* 0x18 */
    f32 f1c;         /* 0x1c */
    f32 f20;         /* 0x20 */
    f32 f24;         /* 0x24 */
    f32 f28;         /* 0x28 */
    f32 f2c;         /* 0x2c */
    f32 f30;         /* 0x30 */
    f32 f34;         /* 0x34 */
    f32 f38;         /* 0x38 */
    f32 f3c;         /* 0x3c */
    u8 b40;          /* 0x40 */
    u8 b41;          /* 0x41 */
    u8 n;            /* 0x42 */
} S46;
typedef PppPObj O46;
typedef PppCmd X46;
typedef struct { E46* e; void* tex; void* c0; u8* data; f32* v80; f32* v64; } A46;
extern s32 ppp_stop asm("ppp_stop");
extern M46* ppp_part_mng asm("ppp_part_mng");
extern K46* ppp_cur_pobj asm("ppp_cur_pobj");
extern u8 ke_lns_default_head[] asm("ke_lns_default_head");
extern s32 D_00352c38 asm("D_00352c38");
void sceVu0CopyMatrix(f32*, f32*) asm("sceVu0CopyMatrix");
void sceVu0ApplyMatrix(f32*, f32*, void*) asm("sceVu0ApplyMatrix");
void sceVu0Normalize(f32*, f32*) asm("sceVu0Normalize");
void sceVu0CopyVector(f32*, f32*) asm("sceVu0CopyVector");
void KeThCp_AddBp(E46*, u8*, f32*, f32*) asm("KeThCp_AddBp");
void KeThCp_Update(A46*) asm("KeThCp_Update");
// Particle program for a thunder effect: places the bolt from the owner's
// matrix and parameters, adds new bolt points and updates the bolt.
/*TARGET 001f46f8*/
void pppKeTh(O46* owner, P46* prm, X46* ctx) asm("pppKeTh");
void pppKeTh(O46* owner, P46* prm, X46* ctx)
{
    f32 m[16];
    f32 dir[4];
    f32 pos[4];
    A46 arg;
    E46* e;
    S46* s;
    u8 n;
    f32 sz;
    s32* ofs = ctx->offs;
    e = (E46*)(owner->work + ofs[0]);
    s = (S46*)(owner->work + ofs[0] + 16);
    {
    void* src = owner->work + ofs[2];
    if (ppp_stop != 0) return;
    if (ppp_part_mng->flags & 0xff0000ff00ULL) return;
    sceVu0CopyMatrix(m, ppp_cur_pobj->m0);
    *(u128_46*)&m[12] = 0;
    m[15] = 1.0f;
    sceVu0ApplyMatrix(dir, m, src);
    }
    sceVu0Normalize(dir, dir);
    sceVu0CopyVector(pos, ppp_cur_pobj->m1);
    if (owner->id == prm->id) {
        if (owner->id == 0) {
            u8* d = owner->work + ctx->offs[1];
            void* t;
            if (prm->tex != -1) t = ppp_part_mng->tbl[prm->tex].base + prm->texofs + 160;
            else t = ke_lns_default_head;
            if (e->tex == ke_lns_default_head) return;
            e->tex = t;
            e->data = d;
            if (prm->fl56 == 0) e->flags |= 8;
            if (prm->fl55 != 0) e->flags |= 4;
            if (prm->fl58 != 0) e->flags |= 0x10;
            if (prm->fl57 != 0) e->flags |= 0x20;
            KeThCp_AddBp(e, e->data, pos, dir);
        }
        e->col[0].r += prm->col[0].r;
        e->col[0].g += prm->col[0].g;
        e->col[0].b += prm->col[0].b;
        e->col[0].a += prm->col[0].a;
        e->col[1].r += prm->col[1].r;
        e->col[1].g += prm->col[1].g;
        e->col[1].b += prm->col[1].b;
        e->col[1].a += prm->col[1].a;
        e->col[2].r += prm->col[2].r;
        e->col[2].g += prm->col[2].g;
        e->col[2].b += prm->col[2].b;
        e->col[2].a += prm->col[2].a;
        e->col[3].r += prm->col[3].r;
        e->col[3].g += prm->col[3].g;
        e->col[3].b += prm->col[3].b;
        e->col[3].a += prm->col[3].a;
        e->f68 = prm->f2c;
        e->f6c += prm->f48;
        s->n = e->data[1] - 1;
        { f32 t2c = s->f2c;
        sz = s->size + prm->f30;
        s->size = sz;
        s->f30 = prm->f38;
        s->f38 = prm->f3c;
        s->f3c = prm->f40;
        s->f24 += prm->f44;
        s->f2c = t2c + prm->f4c; }
        s->f28 = (f32)(prm->angle * 3.141592654 * 0.017453292522222223);
        s->b40 = prm->b52;
        s->b41 = prm->b53;
        s->f1c = (-(sz - sz * prm->f34)) / ((f32)s->n);
    }
    s->f20 = (e->f68) / ((f32)s->n);
    s->f34 = (e->f6c) / (s->f20);
    s->c0[0] = (s16)e->col[0].r >> 7;
    s->c0[1] = (s16)e->col[0].g >> 7;
    s->c0[2] = (s16)e->col[0].b >> 7;
    s->c0[3] = (s16)e->col[0].a >> 7;
    s->c0[4] = (s16)e->col[1].r >> 7;
    s->c0[5] = (s16)e->col[1].g >> 7;
    s->c0[6] = (s16)e->col[1].b >> 7;
    s->c0[7] = (s16)e->col[1].a >> 7;
    s->c1[0] = (s16)e->col[2].r >> 7;
    s->c1[1] = (s16)e->col[2].g >> 7;
    s->c1[2] = (s16)e->col[2].b >> 7;
    s->c1[3] = (s16)e->col[2].a >> 7;
    s->c1[4] = (s16)e->col[3].r >> 7;
    s->c1[5] = (s16)e->col[3].g >> 7;
    s->c1[6] = (s16)e->col[3].b >> 7;
    s->c1[7] = (s16)e->col[3].a >> 7;
    if (D_00352c38 != 0) {
        f32 y; s32 i;
        y = (f32)s->c0[0] * 0.3f + (f32)s->c0[1] * 0.59f + (f32)s->c0[2] * 0.11f;
        s->c0[0] = s->c0[1] = s->c0[2] = (s32)y;
        y = (f32)s->c0[4] * 0.3f + (f32)s->c0[5] * 0.59f + (f32)s->c0[6] * 0.11f;
        s->c0[4] = s->c0[5] = s->c0[6] = (s32)y;
        y = (f32)s->c1[0] * 0.3f + (f32)s->c1[1] * 0.59f + (f32)s->c1[2] * 0.11f;
        s->c1[0] = s->c1[1] = s->c1[2] = (s32)y;
        y = (f32)s->c1[4] * 0.3f + (f32)s->c1[5] * 0.59f + (f32)s->c1[6] * 0.11f;
        s->c1[4] = s->c1[5] = s->c1[6] = (s32)y;
    }
    arg.tex = e->tex;
    arg.data = e->data;
    arg.c0 = e->c0;
    arg.v80 = pos;
    arg.v64 = dir;
    arg.e = e;
    KeThCp_Update(&arg);
}
}  // namespace n001f46f8

// 001f4d90 (gap, written for the unit)
namespace n001f4d90 {
struct UV { f32 u, v; };
extern UV ppp_part_scale asm("ppp_part_scale");
extern u8 D_01d9e900[] asm("D_01d9e900");
extern u8 ppp_model_packet_last[] asm("ppp_model_packet_last");
typedef PppCmd Ctx;
void KeThCp_Draw(u8* p, u8* list, UV* uv, u8* q, u8* pp, u64 tag, u64 mode) asm("KeThCp_Draw");
// Particle draw program: draws a KeThCp effect from the work area with the part scale,
// picking the GS blend tag and mode from the input's draw type (normal, 1 or additive).
void func_001f4d90(PppPObj* obj, u8* in, Ctx* ctx) asm("func_001f4d90");
void func_001f4d90(PppPObj* obj, u8* in, Ctx* ctx) {
    u8* p = obj->work + *ctx->offs;
    UV uv;
    uv.u = ppp_part_scale.u;
    uv.v = ppp_part_scale.v;
    u64 tag = 72;
    u64 mode = 0x51801;
    switch (in[84]) {
    case 0:
        break;
    case 1:
        tag = 66;
        break;
    default:
        tag = 0x80000000a8ULL;
        mode = 0x70000;
        break;
    }
    KeThCp_Draw(p, D_01d9e900, &uv, p + 16, ppp_model_packet_last, tag, mode);
}
}  // namespace n001f4d90

// 001f4e18 (was src/anon/batch_w1760_nsa.cpp)
// shared by the functions below (was copied into each namespace)
struct W1760S2;
struct W1760S3;
struct W1760S2 { u8 pad[0x6c]; s32 a; u64 b, c, d, e; };
struct W1760S3 { u8 pad[0xc]; s32 a; u8 p2[0x24 - 0x10]; s32 b; u8 p3[4]; s32 c; };

namespace n001f4e18 {
void KeThCp_Init(void*) asm("KeThCp_Init");
// 0x00196328: definition moved into src/anon/unit_00195d00.cpp

/*TARGET 001f4e18*/
void pppKeThCon(u8* self, PppCmd* t) asm("pppKeThCon");
void pppKeThCon(u8* self, PppCmd* t) {
    u8* q = self + t->offs[0];
    W1760S2* s = (W1760S2*)(q + 0xa0);
    W1760S3* r = (W1760S3*)(q + 0xb0);
    KeThCp_Init(s);
    s->b = 0;
    s->c = 0;
    s->d = 0;
    s->e = 0;
    s->a = 0;
    r->a = 0;
    r->b = 0;
    r->c = 0;
}
}  // namespace n001f4e18

// 001f4e78 (gap, written for the unit)
namespace n001f4e78 {
// Effect program init: clears the part's work values.
void func_001f4e78(u8* self, PppCmd* t) asm("func_001f4e78");
void func_001f4e78(u8* self, PppCmd* t) {
    u8* q = self + t->offs[0];
    W1760S2* s = (W1760S2*)(q + 0xa0);
    W1760S3* r = (W1760S3*)(q + 0xb0);
    s->b = 0;
    s->c = 0;
    s->d = 0;
    s->e = 0;
    s->a = 0;
    r->a = 0;
    r->b = 0;
    r->c = 0;
}
}  // namespace n001f4e78

// 001f4eb0 (gap, written for the unit)
namespace n001f4eb0 {
void func_001f4eb0(void) asm("func_001f4eb0");
void func_001f4eb0(void) {}
}  // namespace n001f4eb0

// 001f4eb8 (was src/anon/batch_w1805_nsa.cpp)
namespace n001f4eb8 {
struct Sub { u8 pad[16]; f32 a; f32 c; f32 b; Sub* link; };
typedef PppTblEnt Ent;
struct Mgr { u8 pad[0x80]; Ent* ents; u8 pad2[0xa8 - 0x84]; u64 flags; };
struct In { s32 id; f32 f4; f32 f8; f32 f12; s32 idx; s32 off; };
typedef PppPObj Obj;
typedef PppCmd Ctx;
// 0x001ae6a8: definition moved into src/anon/unit_001ada38.cpp

extern Mgr* ppp_part_mng asm("ppp_part_mng");
extern s32 ppp_stop asm("ppp_stop");
extern u8* ppp_cur_pobj asm("ppp_cur_pobj");
extern Sub ke_lns_default_head asm("ke_lns_default_head");
void KeVu0CopyVecXYZ(Sub*, u8*) asm("KeVu0CopyVecXYZ");
// Effect program: on the start frame stores three values and links to a parent part (or
// none), then copies the position.
/*TARGET 001f4eb8*/
void pppKeThTp(Obj* obj, In* in, Ctx* ctx) asm("pppKeThTp");
void pppKeThTp(Obj* obj, In* in, Ctx* ctx) {
    Sub* s = (Sub*)(obj->work + *ctx->offs);
    if (obj->id == in->id) {
        s->a = in->f8;
        s->b = in->f4;
        s->c = in->f12;
        Sub* l;
        if (in->idx != -1) l = (Sub*)(ppp_part_mng->ents[in->idx].base + in->off + 0xa0);
        else l = &ke_lns_default_head;
        s->link = l;
        if (l == &ke_lns_default_head) s->link = 0;
    }
    if (ppp_stop == 0 && !(ppp_part_mng->flags & 0xff0000ff00ULL))
        KeVu0CopyVecXYZ(s, ppp_cur_pobj + 0x40);
}
}  // namespace n001f4eb8

// 001f4f98 (gap, written for the unit)
namespace n001f4f98 {
struct S { u8 pad[12]; s32 a; u8 p2[12]; s32 b; };
void func_001f4f98(PppPObj* self, PppCmd* t) asm("func_001f4f98");
void func_001f4f98(PppPObj* self, PppCmd* t) {
    S* s = (S*)(self->work + t->offs[0]);
    s->b = 0;
    s->a = 0;
}
}  // namespace n001f4f98

// 001f4fb8 (gap, written for the unit)
namespace n001f4fb8 {
struct S { u8 pad[12]; f32 a; u8 p2[12]; s32 b; };
// Particle program setup: clears a field and sets the scale to 1.
void func_001f4fb8(PppPObj* self, PppCmd* t) asm("func_001f4fb8");
void func_001f4fb8(PppPObj* self, PppCmd* t) {
    S* s = (S*)(self->work + t->offs[0]);
    s->b = 0;
    s->a = 1.0f;
}
}  // namespace n001f4fb8

// 001f4fe0 (was src/anon/tiny_wrappers_more.cpp)
namespace n001f4fe0 {
u32 KeThResHd_Init(u32, u32, u32, u32) asm("_Z14KeThResHd_Initjjjj");
/*TARGET 001f4fe0*/
u32 pppKeThResCon(u32 pppPObj, u32 pppCmd, u32 a2, u32 a3) asm("_Z13pppKeThResConjjjj");
u32 pppKeThResCon(u32 pppPObj, u32 pppCmd, u32 a2, u32 a3) {
    return KeThResHd_Init((u32)(((PppPObj*)pppPObj)->work + ((PppCmd*)pppCmd)->offs[0]), 0x00000001u, 0x00000003u, a3);
}
}  // namespace n001f4fe0


// 001f5010 (gap, written for the unit)
namespace n001f5010 {
u32 KeThResHd_Init(u32, u32, u32, u32) asm("_Z14KeThResHd_Initjjjj");
u32 func_001f5010(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) asm("func_001f5010");
u32 func_001f5010(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) {
    return KeThResHd_Init((u32)(pppPObj->work + pppCmd->offs[0]), 1, 8, a3);
}
}  // namespace n001f5010

// 001f5040 (gap, written for the unit)
namespace n001f5040 {
u32 KeThResHd_Init(u32, u32, u32, u32) asm("_Z14KeThResHd_Initjjjj");
u32 func_001f5040(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) asm("func_001f5040");
u32 func_001f5040(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) {
    return KeThResHd_Init((u32)(pppPObj->work + pppCmd->offs[0]), 4, 8, a3);
}
}  // namespace n001f5040

// 001f5070 (gap, written for the unit)
namespace n001f5070 {
u32 KeThResHd_Init(u32, u32, u32, u32) asm("_Z14KeThResHd_Initjjjj");
u32 func_001f5070(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) asm("func_001f5070");
u32 func_001f5070(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) {
    return KeThResHd_Init((u32)(pppPObj->work + pppCmd->offs[0]), 128, 8, a3);
}
}  // namespace n001f5070

// 001f50a0 (gap, written for the unit)
namespace n001f50a0 {
u32 KeThResHd_Init(u32, u32, u32, u32) asm("_Z14KeThResHd_Initjjjj");
u32 func_001f50a0(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) asm("func_001f50a0");
u32 func_001f50a0(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) {
    return KeThResHd_Init((u32)(pppPObj->work + pppCmd->offs[0]), 1, 16, a3);
}
}  // namespace n001f50a0

// 001f50d0 (gap, written for the unit)
namespace n001f50d0 {
u32 KeThResHd_Init(u32, u32, u32, u32) asm("_Z14KeThResHd_Initjjjj");
u32 func_001f50d0(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) asm("func_001f50d0");
u32 func_001f50d0(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) {
    return KeThResHd_Init((u32)(pppPObj->work + pppCmd->offs[0]), 4, 16, a3);
}
}  // namespace n001f50d0

// 001f5100 (gap, written for the unit)
namespace n001f5100 {
u32 KeThResHd_Init(u32, u32, u32, u32) asm("_Z14KeThResHd_Initjjjj");
u32 func_001f5100(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) asm("func_001f5100");
u32 func_001f5100(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) {
    return KeThResHd_Init((u32)(pppPObj->work + pppCmd->offs[0]), 64, 16, a3);
}
}  // namespace n001f5100

// 001f5130 (gap, written for the unit)
namespace n001f5130 {
u32 KeThResHd_Init(u32, u32, u32, u32) asm("_Z14KeThResHd_Initjjjj");
u32 func_001f5130(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) asm("func_001f5130");
u32 func_001f5130(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) {
    return KeThResHd_Init((u32)(pppPObj->work + pppCmd->offs[0]), 1, 24, a3);
}
}  // namespace n001f5130

// 001f5160 (gap, written for the unit)
namespace n001f5160 {
u32 KeThResHd_Init(u32, u32, u32, u32) asm("_Z14KeThResHd_Initjjjj");
u32 func_001f5160(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) asm("func_001f5160");
u32 func_001f5160(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) {
    return KeThResHd_Init((u32)(pppPObj->work + pppCmd->offs[0]), 4, 24, a3);
}
}  // namespace n001f5160

// 001f5190 (gap, written for the unit)
namespace n001f5190 {
u32 KeThResHd_Init(u32, u32, u32, u32) asm("_Z14KeThResHd_Initjjjj");
u32 func_001f5190(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) asm("func_001f5190");
u32 func_001f5190(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) {
    return KeThResHd_Init((u32)(pppPObj->work + pppCmd->offs[0]), 1, 32, a3);
}
}  // namespace n001f5190

// 001f51c0 (gap, written for the unit)
namespace n001f51c0 {
u32 KeThResHd_Init(u32, u32, u32, u32) asm("_Z14KeThResHd_Initjjjj");
u32 func_001f51c0(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) asm("func_001f51c0");
u32 func_001f51c0(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) {
    return KeThResHd_Init((u32)(pppPObj->work + pppCmd->offs[0]), 4, 32, a3);
}
}  // namespace n001f51c0

// 001f51f0 (gap, written for the unit)
namespace n001f51f0 {
u32 KeThResHd_Init(u32, u32, u32, u32) asm("_Z14KeThResHd_Initjjjj");
u32 func_001f51f0(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) asm("func_001f51f0");
u32 func_001f51f0(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) {
    return KeThResHd_Init((u32)(pppPObj->work + pppCmd->offs[0]), 32, 32, a3);
}
}  // namespace n001f51f0

// 001f5220 (gap, written for the unit)
namespace n001f5220 {
u32 KeThResHd_Init(u32, u32, u32, u32) asm("_Z14KeThResHd_Initjjjj");
u32 func_001f5220(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) asm("func_001f5220");
u32 func_001f5220(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) {
    return KeThResHd_Init((u32)(pppPObj->work + pppCmd->offs[0]), 1, 40, a3);
}
}  // namespace n001f5220

// 001f5250 (gap, written for the unit)
namespace n001f5250 {
u32 KeThResHd_Init(u32, u32, u32, u32) asm("_Z14KeThResHd_Initjjjj");
u32 func_001f5250(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) asm("func_001f5250");
u32 func_001f5250(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) {
    return KeThResHd_Init((u32)(pppPObj->work + pppCmd->offs[0]), 4, 40, a3);
}
}  // namespace n001f5250

// 001f5280 (gap, written for the unit)
namespace n001f5280 {
u32 KeThResHd_Init(u32, u32, u32, u32) asm("_Z14KeThResHd_Initjjjj");
u32 func_001f5280(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) asm("func_001f5280");
u32 func_001f5280(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) {
    return KeThResHd_Init((u32)(pppPObj->work + pppCmd->offs[0]), 1, 48, a3);
}
}  // namespace n001f5280

// 001f52b0 (gap, written for the unit)
namespace n001f52b0 {
u32 KeThResHd_Init(u32, u32, u32, u32) asm("_Z14KeThResHd_Initjjjj");
u32 func_001f52b0(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) asm("func_001f52b0");
u32 func_001f52b0(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) {
    return KeThResHd_Init((u32)(pppPObj->work + pppCmd->offs[0]), 4, 48, a3);
}
}  // namespace n001f52b0

// 001f52e0 (gap, written for the unit)
namespace n001f52e0 {
u32 KeThResHd_Init(u32, u32, u32, u32) asm("_Z14KeThResHd_Initjjjj");
u32 func_001f52e0(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) asm("func_001f52e0");
u32 func_001f52e0(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) {
    return KeThResHd_Init((u32)(pppPObj->work + pppCmd->offs[0]), 1, 64, a3);
}
}  // namespace n001f52e0

// 001f5310 (gap, written for the unit)
namespace n001f5310 {
u32 KeThResHd_Init(u32, u32, u32, u32) asm("_Z14KeThResHd_Initjjjj");
u32 func_001f5310(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) asm("func_001f5310");
u32 func_001f5310(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) {
    return KeThResHd_Init((u32)(pppPObj->work + pppCmd->offs[0]), 4, 64, a3);
}
}  // namespace n001f5310

// 001f5340 (gap, written for the unit)
namespace n001f5340 {
u32 KeThResHd_Init(u32, u32, u32, u32) asm("_Z14KeThResHd_Initjjjj");
u32 func_001f5340(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) asm("func_001f5340");
u32 func_001f5340(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) {
    return KeThResHd_Init((u32)(pppPObj->work + pppCmd->offs[0]), 16, 64, a3);
}
}  // namespace n001f5340

// 001f5370 (gap, written for the unit)
namespace n001f5370 {
u32 KeThResHd_Init(u32, u32, u32, u32) asm("_Z14KeThResHd_Initjjjj");
u32 func_001f5370(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) asm("func_001f5370");
u32 func_001f5370(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) {
    return KeThResHd_Init((u32)(pppPObj->work + pppCmd->offs[0]), 1, 128, a3);
}
}  // namespace n001f5370

// 001f53a0 (gap, written for the unit)
namespace n001f53a0 {
u32 KeThResHd_Init(u32, u32, u32, u32) asm("_Z14KeThResHd_Initjjjj");
u32 func_001f53a0(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) asm("func_001f53a0");
u32 func_001f53a0(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) {
    return KeThResHd_Init((u32)(pppPObj->work + pppCmd->offs[0]), 4, 128, a3);
}
}  // namespace n001f53a0

// 001f53d0 (gap, written for the unit)
namespace n001f53d0 {
u32 KeThResHd_Init(u32, u32, u32, u32) asm("_Z14KeThResHd_Initjjjj");
u32 func_001f53d0(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) asm("func_001f53d0");
u32 func_001f53d0(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) {
    return KeThResHd_Init((u32)(pppPObj->work + pppCmd->offs[0]), 8, 128, a3);
}
}  // namespace n001f53d0

// 001f5400 (gap, written for the unit)
namespace n001f5400 {
u32 KeThResHd_Init(u32, u32, u32, u32) asm("_Z14KeThResHd_Initjjjj");
u32 func_001f5400(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) asm("func_001f5400");
u32 func_001f5400(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) {
    return KeThResHd_Init((u32)(pppPObj->work + pppCmd->offs[0]), 1, 255, a3);
}
}  // namespace n001f5400

// 001f5430 (gap, written for the unit)
namespace n001f5430 {
u32 KeThResHd_Init(u32, u32, u32, u32) asm("_Z14KeThResHd_Initjjjj");
u32 func_001f5430(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) asm("func_001f5430");
u32 func_001f5430(PppPObj* pppPObj, PppCmd* pppCmd, u32 a2, u32 a3) {
    return KeThResHd_Init((u32)(pppPObj->work + pppCmd->offs[0]), 4, 255, a3);
}
}  // namespace n001f5430

// 001f5460 (gap, written for the unit)
namespace n001f5460 {
typedef PppTblEnt El;
struct Mgr { u8 pad[0x80]; El* arr; u8 pad2[0xa8 - 0x84]; u64 flags; };
struct Obj { u8 p[4]; void* owner; };
struct Mat { u8 p[48]; };
struct Node {
    Node* next;
    u8 pad[50];
    u8 sel;
    u8 p55;
    union {
        struct { u64 lo : 54; u64 b54 : 1; u64 m55 : 4; u64 b59 : 1; u64 hi : 4; } q;
        struct { u16 h56, h58, h60, h62; } h;
    } u;
    Mat m[1];
};
struct P { s32 id; s32 idx; s32 off; u8 on; };
struct ListW { Node* head; };
typedef PppPObj O;
typedef PppCmd C;
extern s32 ppp_stop asm("ppp_stop");
extern Mgr* ppp_part_mng asm("ppp_part_mng");
Obj* pppCreatePObject(Mgr*, El*) asm("pppCreatePObject");
void KeVu0CopyVecXYZ(void*, void*) asm("KeVu0CopyVecXYZ");
// Particle program: creates the child particle objects listed in the program work and
// copies their start positions.
void func_001f5460(O* o, P* p, C* c) asm("func_001f5460");
void func_001f5460(O* o, P* p, C* c) {
    u8* w;
    u8* fl = o->work + c->offs[1];
    if (o->id == p->id) {
        if (p->on) *fl |= 2;
        else *fl &= ~2;
    }
    if (ppp_stop != 0) return;
    if (ppp_part_mng->flags & 0xff0000ff00ULL) return;
    if (p->idx == -1) return;
    Node* n = ((ListW*)(o->work + c->offs[0]))->head;
    if (*fl & 2) {
        for (; n; n = n->next) {
            if (n->u.h.h62 & 0x800) {
                Mgr* m = ppp_part_mng;
                Obj* e = 0;
                El* el = &m->arr[p->idx];
                if (el) { e = pppCreatePObject(m, el); e->owner = o; }
                w = (u8*)e + p->off + 160;
                KeVu0CopyVecXYZ(w, &n->m[n->sel]);
            }
        }
    } else {
        for (; n; n = n->next) {
            if (n->u.q.b59 && !n->u.q.b54) {
                Mgr* m = ppp_part_mng;
                Obj* e = 0;
                El* el = &m->arr[p->idx];
                if (el) { e = pppCreatePObject(m, el); e->owner = o; }
                w = (u8*)e + p->off + 160;
                KeVu0CopyVecXYZ(w, &n->m[n->sel]);
            }
        }
    }
}
}  // namespace n001f5460

// 001f5658 (gap, written for the unit)
namespace n001f5658 {
void func_001f5658(PppPObj* self, PppCmd* t) asm("func_001f5658");
void func_001f5658(PppPObj* self, PppCmd* t) {
    *(self->work + t->offs[1]) = 0;
}
}  // namespace n001f5658

// 001f5670 (was whole asm; gap code written for the unit)
namespace n001f5670 {
struct C4 { u16 r, g, b, a; };
struct M { u8 pad[0xa8]; u64 flags; };
struct P { s32 id; C4 c0, c1, c2, c3; f32 x, y, r, z; u8 b; };
struct W { C4 c0, c1, c2, c3; f32 x, y, r, z; };
struct V { u8 pad[80]; u8 b; u8 p4[27]; f32 r; C4 c0, c1, c2, c3; };
struct S { u8 pad[12]; f32 x; u8 p1[20]; f32 y; u8 p2[4]; f32 z; };
typedef PppPObj O;
typedef PppCmd X;
extern s32 ppp_stop asm("ppp_stop");
extern M* ppp_part_mng asm("ppp_part_mng");
// Particle step: when the command matches the part, adds the command's rate values
// (rotation, position and four corner colors) to the part's rates; then adds the rates
// to the part's rotation, position and colors.
void func_001f5670(O* o, P* p, X* c) asm("func_001f5670");
void func_001f5670(O* o, P* p, X* c) {
    if (ppp_stop != 0) return;
    if (ppp_part_mng->flags & 0xff0000ff00ULL) return;
    s32* d = c->offs;
    W* w = (W*)(o->work + d[0]);
    V* v = (V*)(o->work + d[1]);
    S* s = (S*)(o->work + d[1] + 16);
    if (o->id == p->id) {
        v->b = p->b;
        w->r += p->r; w->x += p->x; w->y += p->y; w->z += p->z;
        w->c0.r += p->c0.r; w->c0.g += p->c0.g; w->c0.b += p->c0.b; w->c0.a += p->c0.a;
        w->c1.r += p->c1.r; w->c1.g += p->c1.g; w->c1.b += p->c1.b; w->c1.a += p->c1.a;
        w->c2.r += p->c2.r; w->c2.g += p->c2.g; w->c2.b += p->c2.b; w->c2.a += p->c2.a;
        w->c3.r += p->c3.r; w->c3.g += p->c3.g; w->c3.b += p->c3.b; w->c3.a += p->c3.a;
        if (o->id == 0 && o->field_9d == 0) return;
    }
    v->r += w->r; s->x += w->x; s->y += w->y; s->z += w->z;
    v->c0.r += w->c0.r; v->c0.g += w->c0.g; v->c0.b += w->c0.b; v->c0.a += w->c0.a;
    v->c1.r += w->c1.r; v->c1.g += w->c1.g; v->c1.b += w->c1.b; v->c1.a += w->c1.a;
    v->c2.r += w->c2.r; v->c2.g += w->c2.g; v->c2.b += w->c2.b; v->c2.a += w->c2.a;
    v->c3.r += w->c3.r; v->c3.g += w->c3.g; v->c3.b += w->c3.b; v->c3.a += w->c3.a;
}
}  // namespace n001f5670
