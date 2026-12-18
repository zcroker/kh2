/*
 * System overview: the "MegaBirth" particle emitter of the ryj particle programs (the sprite
 *   version; the model version is in unit_0020c580.cpp).
 * What it does in the game: an effect part that spawns many particles: the set-up allocates its
 *   work and decides whether it may emit, each live particle gets a matrix (scale, optional Z
 *   rotation, position in camera space) and is drawn, and the destructor frees its buffers.
 * Main functions: the emitter set-up, megabirth_filter_set_matrix, pppRyjDrawMegaBirth,
 *   pppRyjMegaBirthFilterDes, megabirth_model_filter_can_emit, megabirth_model_filter_rand_spread_s8.
 * Globals: ppp_data_header, ppp_camera_pos, ppp_camera_matrix, ppp_proj_matrix, ppp_part_scale.
 * Connections: the particle physics in unit_00203b48.c.
 * Struct layouts: src/anon/unit_0020ad28_structs.hpp.
 */
// Linked unit 0x0020ad28-0x0020b4e8 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "unit_0020ad28_structs.hpp"

// 0020ad28 (was gap, written for the unit)
// shared by the functions below (was copied into each namespace)
struct VG;
struct EmG;
struct VG { f32 x, y, z, w; } __attribute__((aligned(16)));
struct EmG { u8* parts; u8* work; s32 count; f32 f12; u16 timer; u8 on; };

namespace n0020ad28 {
struct CtxG { u8 pad0[12]; s32* off; };
extern u8* ppp_data_header asm("ppp_data_header");
extern VG ppp_camera_pos asm("ppp_camera_pos");
extern VG ppp_part_pos asm("ppp_part_pos");
u8* pppAlloc(u8*, s32) asm("pppAlloc");
void memset(u8*, s32, s32) asm("_Z6memsetjjjj");
void sceVu0SubVector(VG*, VG*, VG*) asm("sceVu0SubVector");
s32 megabirth_filter_can_emit(EmG*, PppMbBirthDef*) asm("_Z25megabirth_filter_can_emitPhS_");
void megabirth_filter_update(EmG*, PppMbBirthDef*, u8*) asm("megabirth_filter_update");
// Particle program: sets up a "mega birth" emitter that spawns particles, allocating its
// work and deciding if it can emit (range and distance check against the camera).
void func_0020ad28(u8* base, PppMbBirthDef* d, CtxG* c) asm("func_0020ad28");
void func_0020ad28(u8* base, PppMbBirthDef* d, CtxG* c) {
    u8* b = base + c->off[2];
    u8* w = base + c->off[1] + 160;
    EmG* e = (EmG*)(b + 160);
    if (e->parts == 0) {
        e->count = d->count;
        if ((e->parts = pppAlloc(ppp_data_header, e->count * 96)) != 0)
            memset(e->parts, 0, e->count * 96);
        if (d->use_work) {
            if ((e->work = pppAlloc(ppp_data_header, e->count << 5)) != 0)
                memset(e->work, 0, e->count << 5);
        }
    }
    if (!megabirth_filter_can_emit(e, d)) return;
    if (d->dist_check) {
        VG v;
        f32 len;
        sceVu0SubVector(&v, &ppp_camera_pos, &ppp_part_pos);
        asm volatile(
            "lqc2 $vf10,0(%1)\n"
            "vmul.xyz $vf10,$vf10,$vf10\n"
            "vaddx.y $vf10,$vf10,$vf10x\n"
            "vaddy.z $vf10,$vf10,$vf10y\n"
            "vsqrt Q,$vf10z\n"
            "vwaitq\n"
            "vaddq.x $vf10,$vf0,Q\n"
            "qmfc2 %0,$vf10\n" : "=r"(len) : "r"(&v));
        if (d->range < len) {
            e->on = 0;
        } else {
            e->on = 1;
            if (d->range - len < d->fade) e->f12 = (d->range - len) / d->fade;
            else e->f12 = 1.0f;
        }
    }
    if (e->on) megabirth_filter_update(e, d, w);
}
}  // namespace n0020ad28

// 0020aec0 (was src/anon/misc_2.cpp)
namespace n0020aec0 {
/*TARGET 0020aec0*/
void megabirth_filter_nop(void* self) asm("_Z20megabirth_filter_nopPv");
void megabirth_filter_nop(void* self) {}
}  // namespace n0020aec0

// 0020aec8 (was src/anon/batch_wcx2.cpp)
namespace n0020aec8 {
// 0x001d9b40: definition moved into src/anon/unit_001d7458.cpp

extern f32 ppp_part_scale[3] asm("ppp_part_scale");
extern u8 ppp_camera_matrix[] asm("ppp_camera_matrix");
extern u8 ppp_proj_matrix[] asm("ppp_proj_matrix");
void sceVu0UnitMatrix(f32 (*)[4]) asm("sceVu0UnitMatrix");
// vu_store_w_splat
void sceVu0RotMatrixZ(f32 (*)[4], f32 (*)[4], f32) asm("sceVu0RotMatrixZ");
void sceVu0CopyVector(f32*, u8*) asm("sceVu0CopyVector");
// memcpy16
void sceVu0ApplyMatrix(f32*, u8*, f32*) asm("sceVu0ApplyMatrix");
void sceVu0MulMatrix(f32 (*)[4], u8*, f32 (*)[4]) asm("sceVu0MulMatrix");
// Sets the matrix of a particle birth effect: scale, optional Z rotation, position moved into
// camera space with the Y scale/offset from the birth settings, then times the projection matrix.
// Returns the camera-space Z.
/*TARGET 0020aec8*/
f32 megabirth_filter_set_matrix(u32 a0, f32 (*m)[4], PppMbBirthDef* a2, u32 a3, PppMbPart* s) asm("megabirth_filter_set_matrix");
f32 megabirth_filter_set_matrix(u32 a0, f32 (*m)[4], PppMbBirthDef* a2, u32 a3, PppMbPart* s)
{
    sceVu0UnitMatrix(m);  // vu_store_w_splat
    m[0][0] = s->scale_x * ppp_part_scale[0];
    m[1][1] = s->scale_y * ppp_part_scale[1];
    m[2][2] = s->scale_x * ppp_part_scale[0];
    if (s->rot_z != 0.0f) sceVu0RotMatrixZ(m, m, s->rot_z * 3.14159274f / 180.0f);
    sceVu0CopyVector(m[3], (u8*)s);  // memcpy16
    sceVu0ApplyMatrix(m[3], ppp_camera_matrix, m[3]);
    f32 z = m[3][2];
    m[3][1] *= a2->y_scale;
    m[3][1] += a2->y_offset;
    sceVu0MulMatrix(m, ppp_proj_matrix, m);
    return z;
}
}  // namespace n0020aec8

// 0020aff8 (was src/anon/batch_w2418_nsa.cpp)
namespace n0020aff8 {
typedef struct W2418Pk { u16 a0; u16 flags; u8 c[4]; u64 f8; void* f10; s32 f14; u8 f18; u32 f1c; u8 pad[16]; } W2418Pk;
typedef struct W2418It { u8 p0[0x24]; u16 f24; u16 f26; s8 c[4]; u8 p2c[0x54 - 0x2c]; f32 f54; u64 f58; } W2418It;
typedef struct W2418Vc { f32 x, y, z, w; u8 p10[16]; } W2418Vc;
typedef struct W2418Q { W2418It* it; W2418Vc* v; s32 n; f32 scale; u8 p10[2]; u8 f12; } W2418Q;
typedef struct W2418T { s32 a; s32 b; s32 c; } W2418T;
typedef struct W2418A2 { u8 p0[0xc]; W2418T* fc; } W2418A2;
typedef struct W2418A1 { u32 p0; s32 f4; u8 p8[4]; u8 fc; u8 p0d[0x94 - 0xd]; f32 f94; f32 f98; } W2418A1;
typedef struct W2418D { u8 p0[16]; s16 f_10; } W2418D;
typedef struct W2418E { u8* data; s32 x; } W2418E;
typedef struct W2418O { u8 p0[0x14]; W2418E* f14; } W2418O;
extern W2418O* ppp_data_header asm("ppp_data_header");
extern s32 ppp_model_packet_last asm("ppp_model_packet_last");
s32 func_0021d048(u8*, W2418Pk*, s32) asm("func_0021d048");
s32 megabirth_filter_can_emit(W2418Q*, W2418A1*) asm("megabirth_filter_can_emit");
void megabirth_filter_nop(void*, W2418A1*, W2418Q*) asm("megabirth_filter_nop");
f32 megabirth_filter_set_matrix(void*, f32 (*)[4], W2418A1*, W2418Q*, W2418It*) asm("megabirth_filter_set_matrix");
// Draws the particles of a "megabirth" emitter: for each live particle sets
// its matrix and scale and draws it.
/*TARGET 0020aff8*/
void pppRyjDrawMegaBirth(u8* a0, W2418A1* a1, W2418A2* a2) asm("pppRyjDrawMegaBirth");
void pppRyjDrawMegaBirth(u8* a0, W2418A1* a1, W2418A2* a2) {
    W2418Q* q = (W2418Q*)(a0 + a2->fc->c + 0xa0);
    W2418It* it = q->it;
    W2418Vc* v = q->v;
    u8* col = a0 + a2->fc->b + 0xa0;
    s32 n = q->n;
    if (megabirth_filter_can_emit(q, a1) && q->f12) {
        s32 id = a1->f4;
        if (__builtin_expect(id != 0xffff, 1)) {
            u8 bufA[64];
            f32 m[4][4] __attribute__((aligned(16)));
            W2418Pk p;
            W2418E* e;
            s32 cr, cg, cb, ca;
            u8* data;
            s32 i;
            megabirth_filter_nop(bufA, a1, q);
            e = &ppp_data_header->f14[id];
            p.flags = 16;
            if (a1->fc) p.flags = 0x810;
            p.f1c = 0;
            p.f8 = 0;
            p.f18 = 0;
            p.f10 = m;
            data = e->data;
            cr = col[8];
            cg = col[9];
            cb = col[10];
            ca = col[11];
            for (i = 0; i < n; i++) {
                if (it->f26 != 0 && !(it->f58 & 0x100)) {
                    f32 d = megabirth_filter_set_matrix(bufA, m, a1, q, it);
                    f32 nr = a1->f94;
                    f32 w = a1->f98;
                    s32 r, g, b, al;
                    u8* a;
                    if (d < nr - w) {
                        it->f54 = 0.0f;
                    } else if (d < nr) {
                        it->f54 *= 1.0f - (nr - d) / w;
                    }
                    { s32 o = it->f24 * 8; a = data + ((W2418D*)(data + o))->f_10; }
                    r = cr + it->c[0];
                    g = cg + it->c[1];
                    b = cb + it->c[2];
                    al = ca + it->c[3];
                    if (v) {
                        r += (s32)v->x;
                        g += (s32)v->y;
                        b += (s32)v->z;
                        al += (s32)v->w;
                    }
                    if (r < 0) r = 0; else if (r >= 256) r = 255;
                    if (g < 0) g = 0; else if (g >= 256) g = 255;
                    if (b < 0) b = 0; else if (b >= 256) b = 255;
                    if (al < 0) al = 0; else if (al >= 128) al = 127;
                    p.c[3] = al;
                    p.c[0] = r;
                    p.c[1] = g;
                    p.c[2] = b;
                    p.c[3] = (s32)((f32)p.c[3] * it->f54 * q->scale);
                    if (p.c[3]) {
                        p.f14 = ppp_model_packet_last;
                        ppp_model_packet_last = func_0021d048(a, &p, e->x);
                    }
                }
                it++;
                if (v) v++;
            }
        }
    }
}
}  // namespace n0020aff8

// 0020b300 (was gap, written for the unit)
namespace n0020b300 {
extern VG ppp_camera_pos asm("ppp_camera_pos");
extern VG ppp_camera_ref asm("ppp_camera_ref");
extern VG D_01da8b90 asm("D_01da8b90");
void sceVu0SubVector(VG*, VG*, VG*) asm("sceVu0SubVector");
void sceVu0Normalize(VG*, VG*) asm("sceVu0Normalize");
// Particle: computes the camera view direction.
void func_0020b300(void) asm("func_0020b300");
void func_0020b300(void) {
    sceVu0SubVector(&D_01da8b90, &ppp_camera_ref, &ppp_camera_pos);
    sceVu0Normalize(&D_01da8b90, &D_01da8b90);
    D_01da8b90.w = 1.0f;
}
}  // namespace n0020b300

// 0020b358 (was gap, written for the unit)
namespace n0020b358 {
extern u8* ppp_part_mng asm("ppp_part_mng");
// Particle program: sets up an emitter work as on with counters cleared.
void func_0020b358(u8* base, u8* c) asm("func_0020b358");
void func_0020b358(u8* base, u8* c) {
    EmG* e = (EmG*)(base + (*(s32**)(c + 12))[2] + 160);
    e->on = 1;
    e->work = 0;
    e->count = 0;
    e->timer = 0;
    e->f12 = 1.0f;
    e->parts = 0;
    ppp_part_mng[171] = 1;
}
}  // namespace n0020b358

// 0020b3a0 (was src/anon/auto80_199_queue.cpp)
namespace n0020b3a0 {
extern u8 ppp_data_header asm("ppp_data_header");
// Destroys a MegaBirth filter particle: frees its parts buffer and work buffer.
/*TARGET 0020b3a0*/
void pppRyjMegaBirthFilterDes(u32 a0, PppCmd* pppCmd) asm("_Z24pppRyjMegaBirthFilterDesjj");
void pppRyjMegaBirthFilterDes(u32 a0, PppCmd* pppCmd) {
    u32 t7 = (u32)pppCmd->offs;
    u32 t6 = ((u32*)t7)[2];
    u32 s0 = a0 + t6;
    PppMbEmit* pppMbEmit = (PppMbEmit*)(s0 + 160);

    u32 parts = (u32)pppMbEmit->parts;
    if (parts != 0) {
        pppFree(*(u32*)&ppp_data_header, parts);
        pppMbEmit->parts = 0;
    }

    u32 work = (u32)pppMbEmit->work;
    if (work != 0) {
        pppFree(*(u32*)&ppp_data_header, work);
        pppMbEmit->work = 0;
    }
}
}  // namespace n0020b3a0

// 0020b410 (was src/anon/batch_w51.cpp)
namespace n0020b410 {
/*TARGET 0020b410*/
// VU0 random float (hand-written VU0 asm).
f32 vu0_rand01_b(void) asm("vu0_rand01_b");
// VU0 random float (hand-written VU0 asm).
f32 vu0_rand01_b(void) {  // vu0_rand01_b
    u32 b;
    asm volatile(
        "addi $8, $0, -1\n\t"
        "qmtc2 $8, $vf2\n\t"
        "vrxor R, $vf2x\n\t"
        "vrnext.x $vf1, R\n\t"
        "vrxor R, $vf2x\n\t"
        "vrnext.x $vf1, R\n\t"
        "vrxor R, $vf2x\n\t"
        "vrnext.x $vf1, R\n\t"
        "vrxor R, $vf2x\n\t"
        "vrnext.x $vf1, R\n\t"
        "vrxor R, $vf2x\n\t"
        "vrnext.x $vf1, R\n\t"
        "vitof0.x $vf2, $vf2\n\t"
        "vadd.x $vf1, $vf1, $vf2\n\t"
        "qmfc2 %0, $vf1"
        : "=r"(b) : : "$8");
    union { u32 u; f32 f; } c;
    c.u = b;
    return c.f;
}
}  // namespace n0020b410

// 0020b458 (was src/anon/auto80_199_queue.cpp)
namespace n0020b458 {
// Model particle filter: with w the low byte of `a0`, returns rand * 2w - w/2 as a signed byte (a
// random value between -w/2 and 3w/2).
/*TARGET 0020b458*/
s32 megabirth_model_filter_rand_spread_s8(u32 a0) asm("_Z37megabirth_model_filter_rand_spread_s8j");
s32 megabirth_model_filter_rand_spread_s8(u32 a0) {
    u32 s0 = a0 & 0xff;
    f32 f20 = (f32)(s32)(s0 << 1);
    f32 f0 = vu0_rand01_b(a0);  // vu0_rand01_b
    f20 = f20 * f0;
    f0 = (f32)(s32)(s0 >> 1);
    f20 = f20 - f0;
    s32 result = (s32)f20;
    return (s8)result;
}
}  // namespace n0020b458

// 0020b4b8 (was src/anon/tiny_auto80_queue.cpp)
namespace n0020b4b8 {
// Model particle filter: returns 1 if the emitter has parts and may emit now.
/*TARGET 0020b4b8*/
s32 megabirth_model_filter_can_emit(PppMbEmit* a0, PppMbFilterDef* a1) asm("_Z31megabirth_model_filter_can_emitPhS_");
s32 megabirth_model_filter_can_emit(PppMbEmit* a0, PppMbFilterDef* a1) {
    if (a0->parts == 0) {
        return 0;
    }
    if (a1->use_work == 0 || a0->work != 0) {
        return 1;
    }
    return 0;
}
}  // namespace n0020b4b8

