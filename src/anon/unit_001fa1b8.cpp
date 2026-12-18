/*
 * System overview: particle program commands for lens flare and shape parts (the "ppp" effect
 *   scripts, Ke* family), the base versions of the lens parts.
 * What it does in the game: the effect system runs small per-part programs; this file holds the
 *   base lens flare parts (loop, around, column, corner, flash) with their shape updates from the
 *   shape table and their draws (colour scaled by the global colour scale), the DTT shape draw, and a
 *   full-screen sprite effect draw (fullscreen_sprite_effect_draw: scissor, offsets and alpha).
 * Main functions: pppKeShpDttDraw, pppKeLnsLp/pppKeLnsLpDraw, ke_lns_arnd_update_shape,
 *   pppKeLnsClm, ke_lns_fls_update_shape, plus unnamed init and draw programs.
 * Globals: ppp_part_mng, ppp_proj_matrix, ppp_model_packet_last, ppp_part_scale, ppp_stop.
 * Connections: the timed lens part wrappers in unit_001fb350.cpp call into these.
 */
// Linked unit 0x001fa1b8-0x001fb350 (ppp programs and sprite wrappers; one namespace per old matched source, gap functions written for the unit).
#include "../common/types.h"
struct BD_VALUE;
#include "./auto80_199_queue_decls.hpp"
#include "./auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "./unit_001fa1b8_ppp.h"

// 001fa1b8 (gap, written for the unit)
namespace n001fa1b8 {
struct S { u64 a, b, c, d, e, f; u8 pad[496 - 48]; s32 w; s16 h; u8 p2[2]; s16 r; u8 b6; };
s32 func_002fea18(void) asm("func_002fea18");
// Effect program init (another copy): clears the part's work data and picks a random
// value for it.
void func_001fa1b8(u8* self, PppPrgCtx* t) asm("func_001fa1b8");
void func_001fa1b8(u8* self, PppPrgCtx* t) {
    u8* b = self + *t->off;
    S* s = (S*)(b + 0xa0);
    s->b6 = 0;
    s->h = 0;
    s->w = 0;
    s->r = func_002fea18();
    *&s->a = 0;
    s->b = 0;
    s->c = 0;
    s->d = 0;
    s->e = 0;
    s->f = 0;
}
}  // namespace n001fa1b8

// 001fa218 (gap, written for the unit)
namespace n001fa218 {
struct S { u64 a, b, c, d, e, f; };
void func_001fa218(u8* self, PppPrgCtx* t) asm("func_001fa218");
void func_001fa218(u8* self, PppPrgCtx* t) {
    u8* b = self + *t->off;
    S* s = (S*)(b + 0xa0);
    *&s->a = 0;
    s->b = 0;
    s->c = 0;
    s->d = 0;
    s->e = 0;
    s->f = 0;
}
}  // namespace n001fa218

// 001fa248 (gap, written for the unit)
namespace n001fa248 {
void func_001fa248(void) asm("func_001fa248");
void func_001fa248(void) {}
}  // namespace n001fa248

// 001fa250 (gap, written for the unit)
namespace n001fa250 {
void func_001fa250(void) asm("func_001fa250");
void func_001fa250(void) {}
}  // namespace n001fa250

// 001fa258 (gap, written for the unit)
namespace n001fa258 {
void func_001fa258(void) asm("func_001fa258");
void func_001fa258(void) {}
}  // namespace n001fa258

// 001fa260 (gap, written for the unit)
namespace n001fa260 {
void func_001fa260(void) asm("func_001fa260");
void func_001fa260(void) {}
}  // namespace n001fa260

// 001fa268 (gap, written for the unit)
namespace n001fa268 {
void func_001fa268(void) asm("func_001fa268");
void func_001fa268(void) {}
}  // namespace n001fa268

// 001fa270 (gap, written for the unit)
namespace n001fa270 {
void func_001fa270(void) asm("func_001fa270");
void func_001fa270(void) {}
}  // namespace n001fa270

// 001fa278 (gap, written for the unit)
namespace n001fa278 {
struct S { u8 a, b; s16 c, d; u8 p[2]; u8 e; };
// Effect part init: sets the first field of its work to 31 and the rest to 0.
void func_001fa278(u8* self, PppPrgCtx* t) asm("func_001fa278");
void func_001fa278(u8* self, PppPrgCtx* t) {
    S* s = (S*)(self + *t->off + 0xa0);
    s->a = 31;
    s->c = 0;
    s->d = 0;
    s->b = 0;
    s->e = 0;
}
}  // namespace n001fa278

// 001fa2a8 (gap, written for the unit)
namespace n001fa2a8 {
void func_001fa2a8(void) asm("func_001fa2a8");
void func_001fa2a8(void) {}
}  // namespace n001fa2a8

// 001fa2b0 (was src/anon/batch_w2331_gnsa.c)
namespace n001fa2b0 {
/* Plain C (partMng family), built without strict aliasing. -g makes no difference here; the name is _gnsa
   only because batch_wcx2_nsa.c / _gnsa.c would share an object name with the workspace .cpp files. */

/* 001fa2b0: particle position integrate, then build and submit a sprite render request. */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V1fa2b0;
typedef struct {
    V1fa2b0 a;
    V1fa2b0 col;
    void* p32;
    u32 w36;
    void* p40;
    s32 w44;
    V1fa2b0 b;
    u64 q64;
    u64 q72;
    u64 q80;
    f32 f88;
    f32 f92;
} Req1fa2b0;
typedef struct { s32 f0; f32 f4, f8, f12, f16, f20; u8 b24; u8 b25; } Ent1fa2b0;
typedef PppPrgCtx Ctx1fa2b0;
extern s32 ppp_stop asm("ppp_stop");
extern PppMng* ppp_part_mng asm("ppp_part_mng");
extern u8 ppp_proj_matrix[] asm("ppp_proj_matrix");
extern u32 ppp_model_packet_last asm("ppp_model_packet_last");
extern u32 D_01d9eaa8 asm("D_01d9eaa8");
extern f32 ppp_part_scale[] asm("ppp_part_scale");
extern "C" s32 D_00352be4, D_00352be8, D_00352bec, D_00352bf0, D_00352bf8, D_00352bfc;
extern u64 D_00352c18 asm("D_00352c18");
void sceVu0ApplyMatrix(V1fa2b0*, V1fa2b0*, V1fa2b0*) asm("sceVu0ApplyMatrix");
void ppp_draw_packet_build_send(Req1fa2b0*) asm("ppp_draw_packet_build_send");
s32 ppp_shape_transform_points(Req1fa2b0*) asm("ppp_shape_transform_points");
void dma_pri_list_add(u32, u32, s32, s32) asm("dma_pri_list_add");
void dma_pri_list256_add(u32, u32, s32, s32) asm("dma_pri_list256_add");
// Draws a particle shape (DTT kind): transforms its position with the VU0 matrix, builds
// the sprite packet and adds it to the DMA priority list.
/*TARGET 001fa2b0*/
void pppKeShpDttDraw(u8* base, Ent1fa2b0* e, Ctx1fa2b0* c) asm("pppKeShpDttDraw");
void pppKeShpDttDraw(u8* base, Ent1fa2b0* e, Ctx1fa2b0* c)
{
    f32* pos = (f32*)(base + c->off[0] + 160);
    V1fa2b0* m = (V1fa2b0*)(base + c->off[2] + 160);
    u8* col;
    Req1fa2b0 r;
    if (ppp_stop == 0 && (ppp_part_mng->flags & 0xff0000ff00ULL) == 0) {
        f32 ax = pos[2];
        f32 vx = pos[1] + ax;
        f32 x = pos[0] + vx;
        pos[1] = vx;
        pos[0] = x;
        if (((PppPObj*)base)->id == e->f0) {
            pos[0] = x + e->f4;
            pos[1] = vx + e->f8;
            pos[2] = ax + e->f12;
        }
    }
    col = base + c->off[1] + 160;
    r.col.x = col[8];
    r.col.y = col[9];
    r.col.z = col[10];
    r.col.w = col[11];
    if (e->b25 & 2) {
        f32* q = (f32*)(base + c->off[3] + 160);
        r.a.x = q[0];
        r.a.y = q[1];
        r.a.z = 512.0f;
        r.a.w = 1.0f;
        r.p40 = ppp_proj_matrix;
    } else {
        r.a = m[3];
        r.p40 = ppp_proj_matrix;
    }
    r.f88 = e->f16 * ppp_part_scale[0];
    r.p32 = ppp_proj_matrix;
    r.w36 = ppp_model_packet_last + 16;
    r.f92 = e->f20 * ppp_part_scale[1];
    if (e->b24 == 0) {
        r.q64 = (D_00352bf8 << 5) | ((u64)(D_00352bec / 64) << 14) | ((u64)85 << 27);
        r.q80 = ((2048 - D_00352bec / 2) << 4) | ((u64)(2048 - D_00352bf0 / 2) << 36);
    } else {
        r.q64 = (D_00352bfc << 5) | ((u64)(D_00352be4 / 64) << 14) | ((u64)85 << 27);
        r.q80 = ((2048 - D_00352be4 / 2) << 4) | ((u64)(2048 - D_00352be8 / 2) << 36);
    }
    r.q72 = D_00352c18;
    r.b.x = r.b.z = r.b.w = 0.0f;
    r.b.y = -pos[0];
    sceVu0ApplyMatrix(&r.b, m, &r.b);
    *(s32*)&r.b.w = e->b25;
    ppp_draw_packet_build_send(&r);
    if (ppp_shape_transform_points(&r)) {
        if (e->b25 & 2) dma_pri_list_add(ppp_model_packet_last, (r.w36 - ppp_model_packet_last) >> 4, 4, 0);
        else dma_pri_list256_add(ppp_model_packet_last, (r.w36 - ppp_model_packet_last) >> 4, r.w44 / 12288, 0);
        D_01d9eaa8 += r.w36 - ppp_model_packet_last;
        ppp_model_packet_last = r.w36;
    }
}
}  // namespace n001fa2b0

// 001fa5f8 (gap, written for the unit)
namespace n001fa5f8 {
void func_001fa5f8(u8* self, PppPrgCtx* t) asm("func_001fa5f8");
void func_001fa5f8(u8* self, PppPrgCtx* t) {
    PppWork1fa5f8* w = (PppWork1fa5f8*)(self + *t->off + 0xa0);
    w->field_0 = 0;
    w->field_8 = 0;
}
}  // namespace n001fa5f8

// 001fa610 (was src/anon/batch_w1671.cpp)
namespace n001fa610 {
// Particle program (lens loop): when the input is for this part, adds two input values to its work
// and copies two others.
/*TARGET 001fa610*/
void pppKeLnsLp(u8* pppPObj, PppPrmLnsLp* a1, PppPrgCtx* a2) asm("pppKeLnsLp");
void pppKeLnsLp(u8* pppPObj, PppPrmLnsLp* a1, PppPrgCtx* a2) {
    PppWorkLnsLp* p = (PppWorkLnsLp*)(pppPObj + *a2->off + 160);
    if (a1->id == ((PppPObj*)pppPObj)->id) {
        p->field_a8 += a1->field_8;
        p->field_8e = a1->field_c;
        p->field_9c += a1->field_4;
        p->refresh_vec = a1->refresh_vec;
    }
}
}  // namespace n001fa610

// 001fa668 (was src/anon/batch_w1807_nsa.cpp)
namespace n001fa668 {
typedef unsigned int w1807_u128 __attribute__((mode(TI)));
// ---- 001fa668
extern PppMtxBlk* ppp_cur_pobj asm("ppp_cur_pobj");
extern u8 ppp_view_matrix[] asm("ppp_view_matrix");
extern u8 ppp_proj_matrix[] asm("ppp_proj_matrix");
void sceVu0ApplyMatrix(void*, void*, void*) asm("sceVu0ApplyMatrix");
void KeVu0CopyVecXYZ(u8*, void*) asm("KeVu0CopyVecXYZ");
void KeLnsLp_Update(void*) asm("KeLnsLp_Update");
struct W1807V4 { f32 x, y, z, w; };
struct W1807Arg { u8* s; u8* m; void* a; void* b; };
// Particle KeLnsLp (lens/line loop) draw program: optionally updates its position from
// the current object matrix, copies the object's colour/settings and updates it with the
// view and projection matrices.
/*TARGET 001fa668*/
void pppKeLnsLpDraw(u8* a, u32 a1, PppPrgCtx* c) asm("pppKeLnsLpDraw");
void pppKeLnsLpDraw(u8* a, u32 a1, PppPrgCtx* c) {
    u8* d = a + (u32)*c->off;
    PppWorkLnsLp* s = (PppWorkLnsLp*)(d + 160);
    W1807V4 v;
    if (s->refresh_vec) {
        *(w1807_u128*)&v = 0;
        v.w = v.z = 1.0f;
        sceVu0ApplyMatrix(&v, ppp_cur_pobj->mtx, &v);
        KeVu0CopyVecXYZ(d + 304, &v);
    }
    s->field_80 = ppp_cur_pobj->field_40;
    s->field_84 = ppp_cur_pobj->field_44;
    s->field_88 = ppp_cur_pobj->field_48;
    W1807Arg g;
    g.a = ppp_view_matrix; g.m = (u8*)&ppp_cur_pobj->field_40; g.b = ppp_proj_matrix; g.s = (u8*)s;
    KeLnsLp_Update(&g);
}
}  // namespace n001fa668

// 001fa750 (gap, written for the unit)
// shared by the functions below (was copied into each namespace)
struct S;
struct Prm;
struct Spr;
struct S { u8 pad[156]; s32 a; u8 p2[8]; s32 b; };
struct Prm { u8 pad[8]; u8 c[4]; f32 f; u16 h0, h1; };
struct Spr { u8* p; u8 c[4]; void* tex; f32 f; u16 h0, h1; void* uv; };

namespace n001fa750 {
void KeLnsLp_Init(S*) asm("KeLnsLp_Init");
// Particle program setup: starts the lens loop work and clears two fields.
void func_001fa750(u8* self, PppPrgCtx* t) asm("func_001fa750");
void func_001fa750(u8* self, PppPrgCtx* t) {
    S* s = (S*)(self + *t->off + 0xa0);
    KeLnsLp_Init(s);
    s->a = 0;
    s->b = 0;
}
}  // namespace n001fa750

// 001fa790 (gap, written for the unit)
namespace n001fa790 {
void func_001fa790(u8* self, PppPrgCtx* t) asm("func_001fa790");
void func_001fa790(u8* self, PppPrgCtx* t) {
    S* s = (S*)(self + *t->off + 0xa0);
    s->a = 0;
    s->b = 0;
}
}  // namespace n001fa790

// 001fa7b0 (was src/anon/auto80_199_queue.cpp)
namespace n001fa7b0 {
extern u32 ppp_data_header asm("ppp_data_header");
// Updates a line shape for the "around" line effect from the shape table.
/*TARGET 001fa7b0*/
void ke_lns_arnd_update_shape(PppPObj* a0, PppPrmLnsShp* a1, PppPrgCtx* a2) asm("_Z24ke_lns_arnd_update_shapejjj");
void ke_lns_arnd_update_shape(PppPObj* a0, PppPrmLnsShp* a1, PppPrgCtx* a2) {
    s32* off = a2->off;
    u32 t5 = a1->id;
    u32 t7 = off[0];
    u32 t6 = a0->id;
    u32 t4 = (u32)a0 + t7;
    PppWorkLnsShp* t2 = (PppWorkLnsShp*)(t4 + 160);

    if (t5 != t6) {
        return;
    }

    u32 t7b = off[1];
    u32 t7p = (u32)a0 + t7b + 160;
    ((PppWorkLnsShp*)(t4 + 160))->link = t7p;

    u32 t6b = a1->shp;
    if (t6b == 0xFFFF) {
        t2->shp = 0;
        return;
    }

    u32 t3off = t6b << 3;
    u32 t4p = t2->shp;
    PppDataHdr* t6c = (PppDataHdr*)ppp_data_header;
    u32 t5c = t6c->shp_tbl;
    u32 t5ptr = t5c + t3off;
    if (t5ptr == t4p) {
        return;
    }

    t2->shp = t5ptr;
    PppShpHdr* t7d = (PppShpHdr*)(*(u32*)t5ptr);
    u16 t6h = t7d->field_12;
    t2->field_a = 0;
    t2->field_8 = t6h;
}
}  // namespace n001fa7b0

// 001fa830 (was src/anon/tiny.cpp)
namespace n001fa830 {
void ke_lns_arnd_update_shape(void*) asm("_Z24ke_lns_arnd_update_shapePv");
/*TARGET 001fa830*/
// 0x001e6630: definition moved into src/anon/unit_001e0cb8.cpp
void pppKeLnsArnd(BD_VALUE* bd) asm("_Z12pppKeLnsArndP8BD_VALUE");
// 0x001e6630: definition moved into src/anon/unit_001e0cb8.cpp
void pppKeLnsArnd(BD_VALUE* bd) { ke_lns_arnd_update_shape(bd); }
}  // namespace n001fa830

// 001fa848 (gap, written for the unit)
namespace n001fa848 {
struct Prm { u8 pad[8]; u8 c[4]; f32 f; };
struct Spr { u8* p; u8 c[4]; void* tex; f32 f; void* uv; };
extern PppMng* ppp_part_mng asm("ppp_part_mng");
extern u8 ppp_proj_matrix[] asm("ppp_proj_matrix");
extern u8 ppp_part_scale[] asm("ppp_part_scale");
void KeLnsArnd_Draw(Spr*, s32) asm("KeLnsArnd_Draw");
// Effect program draw: scales the part color by the global color scale and draws a lens
// ring sprite.
void func_001fa848(u8* o, Prm* prm, PppPrgCtx* c) asm("func_001fa848");
void func_001fa848(u8* o, Prm* prm, PppPrgCtx* c) {
    Spr s;
    PppMng* m = ppp_part_mng;
    s.c[0] = (s32)((f32)prm->c[0] * m->col_scale[0]);
    s.c[1] = (s32)((f32)prm->c[1] * m->col_scale[1]);
    s.c[2] = (s32)((f32)prm->c[2] * m->col_scale[2]);
    s.c[3] = (s32)((f32)prm->c[3] * m->col_scale[3]);
    s.f = prm->f;
    s.tex = ppp_proj_matrix;
    s.uv = ppp_part_scale;
    s.p = o + *c->off + 160;
    KeLnsArnd_Draw(&s, 0);
}
}  // namespace n001fa848

// 001fa928 (was src/anon/batch_w4.cpp)
namespace n001fa928 {
void KeLnsArnd_Init(void*) asm("KeLnsArnd_Init");
/*TARGET 001fa928*/
void pppKeLnsArndCon(u8* p, PppPrgCtx* q) asm("pppKeLnsArndCon");
void pppKeLnsArndCon(u8* p, PppPrgCtx* q) {
    KeLnsArnd_Init(p + *q->off + 160);
}
}  // namespace n001fa928

// 001fa950 (was src/anon/auto80_199_queue.cpp)
namespace n001fa950 {
extern u32 ppp_data_header asm("ppp_data_header");
// Particle program: sets up a line shape for the column effect, filling its oscillator
// start values from the shape table.
/*TARGET 001fa950*/
void pppKeLnsClm(PppPObj* a0, PppPrmLnsShp* a1, PppPrgCtx* a2) asm("_Z11pppKeLnsClmjjj");
void pppKeLnsClm(PppPObj* a0, PppPrmLnsShp* a1, PppPrgCtx* a2) {
    PppPrmLnsShp* s0 = a1;
    s32* off = a2->off;
    u32 t5 = a1->id;
    u32 t7 = off[0];
    u32 t6 = a0->id;
    u32 t4 = (u32)a0 + t7;
    PppWorkLnsShp2* s1 = (PppWorkLnsShp2*)(t4 + 160);

    if (t5 == t6) {
        u32 t7b = off[1];
        u32 t7p = (u32)a0 + t7b + 160;
        ((PppWorkLnsShp*)(t4 + 160))->link = t7p;

        u32 t6b = a1->shp;
        if (t6b == 0xFFFF) {
            s1->shp = 0;
        } else {
            u32 t3off = t6b << 3;
            u32 oldp = s1->shp;
            PppDataHdr* t6c = (PppDataHdr*)ppp_data_header;
            u32 t5c = t6c->shp_tbl;
            u32 t7c = t5c + t3off;
            if (t7c != oldp) {
                u32 a2c = s0->field_16;
                ke_osc_set_init((u32)s1, t7c, a2c);
            }
        }

        u16 t7h = s0->field_12;
        s1->field_a = t7h;
        u16 t6h = s0->field_10;
        s1->field_c = t6h;
        u8 t7u = s0->field_17;
        s1->field_e = t7u;
    }
}
}  // namespace n001fa950

// 001faa00 (gap, written for the unit)
namespace n001faa00 {
void pppKeLnsClm(u8*, u8*, u8*) asm("_Z11pppKeLnsClmjjj");
void func_001faa00(u8* a, u8* b, u8* c) asm("func_001faa00");
void func_001faa00(u8* a, u8* b, u8* c) { pppKeLnsClm(a, b, c); }
}  // namespace n001faa00

// 001faa18 (gap, written for the unit)
namespace n001faa18 {
struct Prm { u8 pad[8]; u8 c[4]; f32 f; u8 p2[4]; u16 h; };
struct Spr { u8* p; u8 c[4]; void* tex; f32 f; f32 h; void* uv; };
extern PppMng* ppp_part_mng asm("ppp_part_mng");
extern u8 ppp_proj_matrix[] asm("ppp_proj_matrix");
extern u8 ppp_part_scale[] asm("ppp_part_scale");
void KeLnsClm_Draw(Spr*, s32) asm("KeLnsClm_Draw");
// Effect program draw: scales the part color by the global color scale and draws a lens
// column sprite.
void func_001faa18(u8* o, Prm* prm, PppPrgCtx* c) asm("func_001faa18");
void func_001faa18(u8* o, Prm* prm, PppPrgCtx* c) {
    Spr s;
    PppMng* m = ppp_part_mng;
    s.h = prm->h;
    s.c[0] = (s32)((f32)prm->c[0] * m->col_scale[0]);
    s.c[1] = (s32)((f32)prm->c[1] * m->col_scale[1]);
    s.c[2] = (s32)((f32)prm->c[2] * m->col_scale[2]);
    s.c[3] = (s32)((f32)prm->c[3] * m->col_scale[3]);
    s.f = prm->f;
    s.tex = ppp_proj_matrix;
    s.p = o + *c->off + 160;
    s.uv = ppp_part_scale;
    KeLnsClm_Draw(&s, 0);
}
}  // namespace n001faa18

// 001fab08 (was src/anon/batch_w19.cpp)
namespace n001fab08 {
void KeLnsClm_Init(void*) asm("KeLnsClm_Init");
// Particle program setup: starts the lens column work in mode 4.
/*TARGET 001fab08*/
void pppKeLnsClmCon(u8* p, PppPrgCtx* q) asm("pppKeLnsClmCon");
void pppKeLnsClmCon(u8* p, PppPrgCtx* q) {
    u8* s = p + *q->off + 160;
    KeLnsClm_Init(s);
    s[8] = 4;
}
}  // namespace n001fab08

// 001fab48 (was src/anon/batch_w60.cpp)
namespace n001fab48 {
extern PppDataHdr* ppp_data_header asm("ppp_data_header");
// vec4_normalize
void KeLnsCrn_SetShp(void*, u32) asm("KeLnsCrn_SetShp");
// 0x001e7d20: definition moved into src/anon/unit_001e0cb8.cpp

void ke_lns_crn_update_shape(u8* a, PppPrmLnsShp* b, PppPrgCtx* c) asm("_Z23ke_lns_crn_update_shapePv");
/*TARGET 001fab48*/
void ke_lns_crn_update_shape(u8* a, PppPrmLnsShp* b, PppPrgCtx* c) asm("_Z23ke_lns_crn_update_shapePv");
void ke_lns_crn_update_shape(u8* a, PppPrmLnsShp* b, PppPrgCtx* c) {
    u32* offs = (u32*)c->off;
    u8* t = a + offs[0];
    PppWorkLnsShp* q = (PppWorkLnsShp*)(t + 160);
    if ((u32)b->id != (u32)((PppPObj*)a)->id) return;
    ((PppWorkLnsShp*)(t + 160))->link = (u32)(a + offs[1] + 160);
    if (b->shp == 0xffff) {
        q->shp = 0;
        return;
    }
    u32 x = ppp_data_header->shp_tbl + b->shp * 8;
    if (x != q->shp) KeLnsCrn_SetShp(q, x);
}
}  // namespace n001fab48

// 001fabc8 (was src/anon/tiny.cpp)
namespace n001fabc8 {
void ke_lns_crn_update_shape(void*) asm("_Z23ke_lns_crn_update_shapePv");
/*TARGET 001fabc8*/
void pppKeLnsCrn(BD_VALUE* bd) asm("_Z11pppKeLnsCrnP8BD_VALUE");
void pppKeLnsCrn(BD_VALUE* bd) { ke_lns_crn_update_shape(bd); }
}  // namespace n001fabc8

// 001fabe0 (gap, written for the unit)
namespace n001fabe0 {
extern PppMng* ppp_part_mng asm("ppp_part_mng");
extern u8 ppp_proj_matrix[] asm("ppp_proj_matrix");
extern u8 ppp_part_scale[] asm("ppp_part_scale");
void KeLnsCrn_Draw(Spr*, s32) asm("KeLnsCrn_Draw");
// Effect program: draws a corner sprite with the program colour scaled by the effect
// colour.
void func_001fabe0(u8* o, Prm* prm, PppPrgCtx* c) asm("func_001fabe0");
void func_001fabe0(u8* o, Prm* prm, PppPrgCtx* c) {
    Spr s;
    PppMng* m = ppp_part_mng;
    s.c[0] = (s32)((f32)prm->c[0] * m->col_scale[0]);
    s.c[1] = (s32)((f32)prm->c[1] * m->col_scale[1]);
    s.c[2] = (s32)((f32)prm->c[2] * m->col_scale[2]);
    s.c[3] = (s32)((f32)prm->c[3] * m->col_scale[3]);
    s.h0 = prm->h0;
    s.h1 = prm->h1;
    s.f = prm->f;
    s.tex = ppp_proj_matrix;
    s.p = o + *c->off + 160;
    s.uv = ppp_part_scale;
    KeLnsCrn_Draw(&s, 0);
}
}  // namespace n001fabe0

// 001facd0 (was src/anon/batch_w5.cpp)
namespace n001facd0 {
// 0x1c8a90: moved to src/yasui/libys/summon.cpp

void KeLnsCrn_Init(u8*) asm("KeLnsCrn_Init");
/*TARGET 001facd0*/
void pppKeLnsCrnCon(u8* base, PppPrgCtx* o) asm("pppKeLnsCrnCon");
void pppKeLnsCrnCon(u8* base, PppPrgCtx* o) {
    KeLnsCrn_Init(base + *o->off + 160);
}
}  // namespace n001facd0

// 001facf8 (was src/anon/auto80_199_queue.cpp)
namespace n001facf8 {
extern u32 ppp_data_header asm("ppp_data_header");
// Updates a line shape for the flash line effect from the shape table.
/*TARGET 001facf8*/
void ke_lns_fls_update_shape(PppPObj* a0, PppPrmLnsShp* a1, PppPrgCtx* a2) asm("_Z23ke_lns_fls_update_shapejjj");
void ke_lns_fls_update_shape(PppPObj* a0, PppPrmLnsShp* a1, PppPrgCtx* a2) {
    s32* off = a2->off;
    u32 t5 = a1->id;
    u32 t7 = off[0];
    u32 t6 = a0->id;
    u32 t4 = (u32)a0 + t7;
    PppWorkLnsShp* t2 = (PppWorkLnsShp*)(t4 + 160);

    if (t5 != t6) {
        return;
    }

    u32 t7b = off[1];
    u32 t7p = (u32)a0 + t7b + 160;
    ((PppWorkLnsShp*)(t4 + 160))->link = t7p;

    u32 t6b = a1->shp;
    if (t6b == 0xFFFF) {
        t2->shp = 0;
        return;
    }

    u32 t3off = t6b << 3;
    u32 oldp = t2->shp;
    PppDataHdr* t6c = (PppDataHdr*)ppp_data_header;
    u32 t5c = t6c->shp_tbl;
    u32 t5ptr = t5c + t3off;
    if (t5ptr == oldp) {
        return;
    }

    t2->shp = t5ptr;
    PppShpHdr* t7d = (PppShpHdr*)(*(u32*)t5ptr);
    u16 t6h = t7d->field_12;
    t2->field_a = 0;
    t2->field_8 = t6h;
}
}  // namespace n001facf8

// 001fad78 (was src/anon/tiny.cpp)
namespace n001fad78 {
void ke_lns_fls_update_shape(void*) asm("_Z23ke_lns_fls_update_shapePv");
/*TARGET 001fad78*/
void pppKeLnsFls(BD_VALUE* bd) asm("_Z11pppKeLnsFlsP8BD_VALUE");
void pppKeLnsFls(BD_VALUE* bd) { ke_lns_fls_update_shape(bd); }
}  // namespace n001fad78

// 001fad90 (gap, written for the unit)
namespace n001fad90 {
extern PppMng* ppp_part_mng asm("ppp_part_mng");
extern u8 ppp_proj_matrix[] asm("ppp_proj_matrix");
extern u8 ppp_part_scale[] asm("ppp_part_scale");
void KeLnsFls_Draw(Spr*, s32) asm("KeLnsFls_Draw");
// Effect program: draws a flash sprite with the program colour scaled by the effect
// colour.
void func_001fad90(u8* o, Prm* prm, PppPrgCtx* c) asm("func_001fad90");
void func_001fad90(u8* o, Prm* prm, PppPrgCtx* c) {
    Spr s;
    PppMng* m = ppp_part_mng;
    s.c[0] = (s32)((f32)prm->c[0] * m->col_scale[0]);
    s.c[1] = (s32)((f32)prm->c[1] * m->col_scale[1]);
    s.c[2] = (s32)((f32)prm->c[2] * m->col_scale[2]);
    s.c[3] = (s32)((f32)prm->c[3] * m->col_scale[3]);
    s.f = prm->f;
    s.h0 = prm->h0;
    s.h1 = prm->h1;
    s.tex = ppp_proj_matrix;
    s.p = o + *c->off + 160;
    s.uv = ppp_part_scale;
    KeLnsFls_Draw(&s, 0);
}
}  // namespace n001fad90

// 001fae80 (was src/anon/batch_w1.cpp)
namespace n001fae80 {
void KeLnsFls_Init(void*) asm("KeLnsFls_Init");
/*TARGET 001fae80*/
// 0x0018f2d0: definition moved into src/anon/unit_0018f140.cpp

// 001a8548: moved to src/anon/unit_001a82f0.cpp

// 001ac778: moved to src/anon/unit_001abb28.cpp

// 001c8de0 YS__MUTEX__Init: moved to src/yasui/libys/mutex.cpp (linked unit).

void pppKeLnsFlsCon(u8* p, PppPrgCtx* q) asm("pppKeLnsFlsCon");
// 0x0018f2d0: definition moved into src/anon/unit_0018f140.cpp

// 001a8548: moved to src/anon/unit_001a82f0.cpp

// 001ac778: moved to src/anon/unit_001abb28.cpp

// 001c8de0 YS__MUTEX__Init: moved to src/yasui/libys/mutex.cpp (linked unit).

void pppKeLnsFlsCon(u8* p, PppPrgCtx* q) {
    KeLnsFls_Init(p + *q->off + 160);
}
}  // namespace n001fae80


// 001faea8 (was whole asm src/anon/asm_001faea8.s; C since 2026-11-19)
// partMng: builds the GS draw-environment packet (sceGsDrawEnv1 layout), then every (step+1) frames projects the
// object's position, clips a w*h box to the scissor rectangle, reads that part of the z-buffer back
// (sceGsSetDefStoreImage / sceGsExecStoreImage shapes) and counts the pixels nearer than the object:
// vis = count / (w*h), alpha *= vis.
// Matching notes: the three store-image calls return int (unused); the scissor Y0 temp reuses the loop counter k
// and is read first; the loop walks its own pointer q so the buffer pointer p stays cold.
namespace n001faea8 {
typedef unsigned int u128 __attribute__((mode(TI)));
typedef struct { u64 FBP:9; u64 p0:7; u64 FBW:6; u64 p1:2; u64 PSM:6; u64 p2:2; u64 FBMSK:32; } GsFrame4ea8;
typedef struct { u64 ZBP:9; u64 p0:15; u64 PSM:4; u64 p1:4; u64 ZMSK:1; u64 p2:31; } GsZbuf4ea8;
typedef struct { u64 OFX:16; u64 p0:16; u64 OFY:16; u64 p1:16; } GsXyoffset4ea8;
typedef struct { u64 SCAX0:11; u64 p0:5; u64 SCAX1:11; u64 p1:5; u64 SCAY0:11; u64 p2:5; u64 SCAY1:11; u64 p3:5; } GsScissor4ea8;
typedef struct {
    union { u128 q; struct { GsFrame4ea8 v; u64 addr; } r; } frame;
    union { u128 q; struct { GsZbuf4ea8 v; u64 addr; } r; } zbuf;
    union { u128 q; struct { GsXyoffset4ea8 v; u64 addr; } r; } xyoffset;
    union { u128 q; struct { GsScissor4ea8 v; u64 addr; } r; } scissor;
    union { u128 q; struct { u64 v; u64 addr; } r; } prmodecont;
    union { u128 q; struct { u64 v; u64 addr; } r; } colclamp;
    union { u128 q; struct { u64 v; u64 addr; } r; } dthe;
    union { u128 q; struct { u64 v; u64 addr; } r; } test;
} Env4ea8;
typedef struct { s32 x, y, z, w; } Pt4ea8;
typedef struct { s32 x0, y0, x1, y1; } Rect4ea8;
typedef struct {
    u8 pad0[124]; f32 alpha;        /* 0x7c */
    u8 pad80[12]; u8 phase;         /* 0x8c */
    u8 step;                        /* 0x8d */
    u8 pad8e[30]; f32 vis;          /* 0xac */
    f32 pos[4];                     /* 0xb0 */
    u8 w, h;                        /* 0xc0 */
} Obj4ea8;
extern u64 D_00352c00 asm("D_00352c00");
extern u64 D_00352c08 asm("D_00352c08");
extern u64 D_00352c10 asm("D_00352c10");
extern u64 D_00352c18 asm("D_00352c18");
extern u64 D_00352c20 asm("D_00352c20");
extern u64 D_00352c28 asm("D_00352c28");
extern u64 D_00352c30 asm("D_00352c30");
extern Env4ea8 D_01da8ad0 asm("D_01da8ad0");
void* spr_alloc(s32) asm("spr_alloc");
void spr_free(s32) asm("spr_free");
void func_002f3fc0(Pt4ea8*, f32*) asm("func_002f3fc0");
int func_002f2aa0(void*, s16, s16, s16, s16, s16, s16, s16) asm("func_002f2aa0");
void func_003058a0(s32) asm("func_003058a0");
int func_002f2d60(void*, u8*) asm("func_002f2d60");
int func_002f25a0(s32, s32) asm("func_002f25a0");
// Draws a full-screen sprite effect for `frame`: sets scissor, offsets and
// alpha, draws the sprite, then frees it.
void fullscreen_sprite_effect_draw(Obj4ea8* o, s32 unused, s32 frame) asm("fullscreen_sprite_effect_draw");
void fullscreen_sprite_effect_draw(Obj4ea8* o, s32 unused, s32 frame)
{
    Env4ea8* e;
    Pt4ea8 scr;
    Rect4ea8 r;
    Rect4ea8 c;
    u8 work[112];
    s32 a, n, nx, ny, sx, sy, bw, k, w, h;
    u32 zlim;
    u8* p;
    u8* q;
    GsScissor4ea8 sc;
    s32 sx0, sx1, sy1;
    f32 sum;
    *(u128*)((u32)&D_01da8ad0 + 0) = D_00352c00;
    *(u128*)((u32)&D_01da8ad0 + 16) = D_00352c08;
    *(u128*)((u32)&D_01da8ad0 + 32) = D_00352c10;
    *(u128*)((u32)&D_01da8ad0 + 48) = D_00352c18;
    *(u128*)((u32)&D_01da8ad0 + 64) = 0;
    *(u128*)((u32)&D_01da8ad0 + 80) = D_00352c30;
    *(u128*)((u32)&D_01da8ad0 + 96) = D_00352c28;
    *(u128*)((u32)&D_01da8ad0 + 112) = D_00352c20;
    D_01da8ad0.frame.r.addr = 0x4c;
    D_01da8ad0.zbuf.r.addr = 0x4e;
    D_01da8ad0.xyoffset.r.addr = 0x18;
    D_01da8ad0.scissor.r.addr = 0x40;
    D_01da8ad0.prmodecont.r.addr = 0x1a;
    D_01da8ad0.colclamp.r.addr = 0x46;
    D_01da8ad0.dthe.r.addr = 0x45;
    D_01da8ad0.test.r.addr = 0x47;
    if (o->alpha == 0.0f) return;
    n = o->step + 1;
    if (o->phase % n != frame % n) {
        o->alpha = o->alpha * o->vis;
        return;
    }
    e = &D_01da8ad0;
    sx = e->xyoffset.r.v.OFX;
    sy = e->xyoffset.r.v.OFY;
    sc = e->scissor.r.v;
    k = sc.SCAY0;
    sx0 = sc.SCAX0;
    sx1 = sc.SCAX1;
    sy1 = sc.SCAY1;
    c.x0 = sx + (sx0 << 4);
    c.y0 = sy + (k << 4);
    c.x1 = sx + ((sx1 + 1) << 4);
    c.y1 = sy + ((sy1 + 1) << 4);
    func_002f3fc0(&scr, o->pos);
    w = o->w;
    h = o->h;
    r.x0 = scr.x - w * 8;
    r.y0 = scr.y - h * 8;
    r.x1 = scr.x + w * 8;
    r.y1 = scr.y + h * 8;
    if (r.x0 < c.x0) r.x0 = c.x0; else if (r.x0 > c.x1) r.x0 = c.x1;
    if (r.y0 < c.y0) r.y0 = c.y0; else if (r.y0 > c.y1) r.y0 = c.y1;
    if (r.x1 < c.x0) r.x1 = c.x0; else if (r.x1 > c.x1) r.x1 = c.x1;
    if (r.y1 < c.y0) r.y1 = c.y0; else if (r.y1 > c.y1) r.y1 = c.y1;
    nx = (r.x1 - r.x0 + 15) >> 4;
    ny = (r.y1 - r.y0 + 15) >> 4;
    if (nx <= 0 || ny <= 0) {
        o->alpha = 0.0f;
        o->vis = 0.0f;
        return;
    }
    sum = 0.0f;
    sx = (r.x0 - sx) >> 4;
    sy = (r.y0 - sy) >> 4;
    bw = (nx + 7) & ~7;
    a = (ny + 3) & ~3;
    p = (u8*)spr_alloc(0x3060);
    func_002f2aa0(work, (*(u16*)&e->zbuf & 0x1ff) << 5, e->frame.r.v.FBW, 49, sx, sy, bw, a);
    p += 96;
    func_003058a0(0);
    func_002f2d60(work, p);
    func_002f25a0(0, 0);
    zlim = scr.z >> 4;
    q = p;
    for (n = 0; n < ny; n++) {
        for (k = 0; k < nx; k++) {
            if ((u32)(q[0] | (q[1] << 8) | (q[2] << 16)) < zlim) sum += 1.0f;
            q += 3;
        }
        q += (bw - nx) * 3;
    }
    spr_free(0x3060);
    sum = sum / (f32)(w * h);
    o->vis = sum;
    o->alpha = o->alpha * sum;
}
}  // namespace n001faea8
