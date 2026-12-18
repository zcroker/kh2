/*
 * System overview: particle program ("ppp") spawn commands (the KeBornRnd family).
 * What it does in the game: effect parts that create new particle objects at random or at points
 *   transformed by the current matrices, with a random chance from the part's settings unless effects
 *   are paused.
 * Main functions: pppKeBornRnd, pppKeBornRnd2, pppKeBornRnd2_Born, pppKeBornRnd3,
 *   pppKeBornRnd3_Born, pppKeBornRnd4_Born and a work set-up command.
 * Globals: ppp_stop, ppp_part_mng, ppp_data_header, ppp_cur_pobj.
 * Connections: KeBornRnd2 and the KeVu0 vector helpers.
 */
// Linked unit 0x001f5978-0x001f6298 (ppp programs; one namespace per old matched source, gap functions written for the unit).
#include "../common/types.h"
#include "unit_001fb350_obj.h"

// Vertex of three s16 coordinates (6 bytes), as read by func_001f59b0.
struct PppSVec3 { s16 x, y, z; };
PPP1FB_CHECK(PppSVec3, z, 0x4);

// 001f5978 (gap, written for the unit)
namespace n001f5978 {
struct S { u64 a, b, c, d; s32 e, f, g, h; };
// Particle program setup: clears its work data.
void func_001f5978(PppPObj* self, PppCmd* t) asm("func_001f5978");
void func_001f5978(PppPObj* self, PppCmd* t) {
    S* s = (S*)(self->work + *t->offs);
    s->g = 0;
    s->e = 0;
    s->f = 0;
    s->h = 0;
    *(u64*)s = 0;  // s->a; the member form schedules differently
    s->b = 0;
    s->c = 0;
    s->d = 0;
}
}  // namespace n001f5978

// 001f59b0 (was src/anon/batch_w3829b_nsa.c)
namespace n001f59b0 {
typedef struct { f32 x, y, z, w; } W2417Vec;
typedef struct { s16 x, y, z; } W2417Pt;
typedef struct { u8 pad[0x80]; u8* tbl; u8 pad84[0x24]; u64 flags; } W2417Mgr;
typedef struct { u8 pad[0x10]; f32 m0[12]; f32 m1[4]; u8 pad50[0x40]; W2417Pt* pts; } W2417Cam;
typedef struct { u8 pad[4]; void* owner; } W2417Ent;
typedef struct { s16 a; s16 cnt; u16* list; } W2417Grp;
typedef struct { u8 pad[0x14]; W2417Pt* pts; u8 pad18[0xc]; } W2417Mdl;
typedef struct { u8 pad[0x10]; W2417Mdl* mdl; u8 pad14[4]; W2417Grp* grp; } W2417Tab;
typedef struct { u8 pad[4]; s16 g0; s16 g1; u8 n; u8 mask; u8 rnd; u8 padb; s32 idx; s32 o10; s32 o14; s32 o18; } W2417Prm;
typedef struct { u8 pad[0xc]; s32* ofs; } W2417Ctx;
extern s32 ppp_stop asm("ppp_stop");
extern W2417Mgr* ppp_part_mng asm("ppp_part_mng");
extern W2417Tab* ppp_data_header asm("ppp_data_header");
extern W2417Cam* ppp_cur_pobj asm("ppp_cur_pobj");
s32 KeVu0RndI(void) asm("KeVu0RndI");
W2417Ent* pppCreatePObject(W2417Mgr*, u8*) asm("pppCreatePObject");
void sceVu0CopyMatrix(f32*, f32*) asm("sceVu0CopyMatrix");
void sceVu0ApplyMatrix(void*, void*, W2417Vec*) asm("sceVu0ApplyMatrix");
void KeVu0SubVecXYZ(void*, W2417Vec*, void*) asm("KeVu0SubVecXYZ");
/*TARGET 001f59b0*/
// 001f59b0: particle emitter variant (partMng): picks a point index (random or sequential), spawns an
// object per point, transforms the s16 point pairs by two matrices and stores the result.
// Partial asm (no extra code): the lui/lw of ppp_cur_pobj are single-instruction asms pinned to t7/a1 so
// sched2 keeps them after the arg setup like the original; the empty asm ties only add sched2 readers
// (t: idx so idx++ is issued before move v0,zero; a/q inputs place the lui after addiu s0 and before addu t6).
void pppKeBornRnd(void* owner, W2417Prm* prm_, W2417Ctx* c) asm("pppKeBornRnd");
// 001f59b0: particle emitter variant (partMng): picks a point index (random or sequential), spawns an
// object per point, transforms the s16 point pairs by two matrices and stores the result.
// Partial asm (no extra code): the lui/lw of ppp_cur_pobj are single-instruction asms pinned to t7/a1 so
// sched2 keeps them after the arg setup like the original; the empty asm ties only add sched2 readers
// (t: idx so idx++ is issued before move v0,zero; a/q inputs place the lui after addiu s0 and before addu t6).
void pppKeBornRnd(void* owner, W2417Prm* prm_, W2417Ctx* c)
{
    W2417Prm* prm = prm_;
    register s32 r asm("$17");
    W2417Grp* g;
    W2417Grp* g2;
    u8* base;
    u16* slot;
    W2417Pt* pts;
    W2417Pt* p1;
    s32 rnd;
    s32 idx;
    s32 n;
    f32 m[16];
    W2417Vec v;
    if (ppp_stop != 0) return;
    if (ppp_part_mng->flags & 0xff0000ff00ULL) return;
    r = KeVu0RndI();
    if (prm->mask == 255) return;
    if ((r >> 8) & prm->mask) return;
    if (prm->idx == -1) return;
    if (prm->o14 == -1) return;
    g = &ppp_data_header->grp[prm->g0];
    g2 = (W2417Grp*)((u32)(prm->g1 * 8) + (u32)ppp_data_header->grp);
    base = (u8*)owner + *c->ofs;
    slot = (u16*)(base + 160);
    pts = ppp_cur_pobj->pts;
    p1 = ppp_data_header->mdl[g2->a].pts;
    if (g->cnt != g2->cnt) return;
    if (pts == 0) pts = ppp_data_header->mdl[g->a].pts;
    rnd = prm->rnd;
    v.w = 1.0f;
    sceVu0CopyMatrix(m, ppp_cur_pobj->m0);
    if (rnd != 0) idx = r % g->cnt;
    else idx = *slot;
    for (n = prm->n; n > 0; n--) {
        W2417Mgr* st; s32 k; u8* t; W2417Ent* e; u8* a; u8* q;
        { register u16* lp asm("$13") = (u16*)(idx * 2); lp = (u16*)((u8*)lp + (u32)g->list); idx++; k = *lp; }
        st = ppp_part_mng;
        t = st->tbl + prm->idx * 16;
        asm("" : "+r"(t) : "r"(idx));
        e = 0;
        if (t != 0) {
            e = pppCreatePObject(st, t);
            e->owner = owner;
        }
        k *= 6;
        a = (u8*)e + prm->o10 + 160;
        q = (u8*)e + prm->o18 + 160;
        {
        register u32 h asm("$15");
        register W2417Cam* cam asm("$5");
        u8* pp = (u8*)pts + k;
        asm("lui %0,%%hi(ppp_cur_pobj)" : "=r"(h) : "r"(a));
        asm("lw %0,%%lo(ppp_cur_pobj)(%2)" : "=r"(cam), "+r"(pp) : "r"(h), "r"(q));
        v.x = ((PppSVec3*)pp)->x;
        v.y = ((PppSVec3*)pp)->y;
        v.z = ((PppSVec3*)pp)->z;
        sceVu0ApplyMatrix(a, cam->m0, &v);
        }
        v.x = ((PppSVec3*)((u8*)p1 + k))->x;
        v.y = ((PppSVec3*)((u8*)p1 + k))->y;
        v.z = ((PppSVec3*)((u8*)p1 + k))->z;
        sceVu0ApplyMatrix(&v, m, &v);
        KeVu0SubVecXYZ(q, &v, ppp_cur_pobj->m1);
        if (rnd != 0) {
            idx = KeVu0RndI() % g->cnt;
        } else {
            if (!(idx < g->cnt)) idx = 0;
        }
    }
    *slot = idx;
}
}  // namespace n001f59b0

// 001f5cb0 (gap, written for the unit)
namespace n001f5cb0 {
void func_001f5cb0(PppPObj* self, PppCmd* t) asm("func_001f5cb0");
void func_001f5cb0(PppPObj* self, PppCmd* t) {
    *(s16*)&self->work[*t->offs] = 0;
}
}  // namespace n001f5cb0

// 001f5cc8 (was src/anon/batch_w1833_nsa.cpp)
namespace n001f5cc8 {
// 001081c8: moved to src/anon/unit_00108068.cpp
struct W1833Vec { f32 x, y, z, w; };
struct W1833Mgr { u8 pad[0x80]; u8* tbl; };
struct W1833Cam { u8 pad[0x10]; f32 m0[12]; f32 m1[4]; };
struct W1833Ent { u8 pad[4]; void* owner; };
struct W1833Prm { u8 pad[8]; f32 scale; u8 padc[4]; s32 idx; s32 o20; u8 pad18[4]; s32 o28; };
extern W1833Mgr* ppp_part_mng asm("ppp_part_mng");
extern W1833Cam* ppp_cur_pobj asm("ppp_cur_pobj");
W1833Ent* pppCreatePObject(W1833Mgr*, u8*) asm("pppCreatePObject");
void sceVu0ApplyMatrix(W1833Vec*, void*, W1833Vec*) asm("sceVu0ApplyMatrix");
void KeVu0CopyVecXYZ(void*, W1833Vec*) asm("KeVu0CopyVecXYZ");
void sceVu0SubVector(W1833Vec*, W1833Vec*, void*) asm("sceVu0SubVector");
void sceVu0Normalize(W1833Vec*, W1833Vec*) asm("sceVu0Normalize");
void sceVu0ScaleVector(W1833Vec*, W1833Vec*, f32) asm("sceVu0ScaleVector");
// Particle step: spawns a new particle object at point `pos` (transformed by the current
// matrix) with a velocity pointing away from the emitter center, scaled by the
// parameter.
/*TARGET 001f5cc8*/
void pppKeBornRnd2_Born(void* owner, W1833Prm* prm, s16* pos) asm("pppKeBornRnd2_Born");
void pppKeBornRnd2_Born(void* owner, W1833Prm* prm, s16* pos) {
    W1833Ent* e = 0;
    u8* t = ppp_part_mng->tbl + prm->idx * 16;
    if (t != 0) {
        e = pppCreatePObject(ppp_part_mng, t);
        e->owner = owner;
    }
    u8* p1 = (u8*)e + prm->o28 + 160;
    u8* p0 = (u8*)e + prm->o20 + 160;
    W1833Vec v;
    v.x = pos[0];
    v.y = pos[1];
    v.z = pos[2];
    v.w = 1.0f;
    sceVu0ApplyMatrix(&v, ppp_cur_pobj->m0, &v);
    KeVu0CopyVecXYZ(p0, &v);
    sceVu0SubVector(&v, &v, ppp_cur_pobj->m1);
    sceVu0Normalize(&v, &v);
    sceVu0ScaleVector(&v, &v, prm->scale);
    KeVu0CopyVecXYZ(p1, &v);
}
}  // namespace n001f5cc8

// 001f5df8 (was src/anon/batch_w82.cpp)
namespace n001f5df8 {
extern s32 D_01d9eab4 asm("D_01d9eab4");
extern s32 ppp_stop asm("ppp_stop");
extern u8* ppp_part_mng asm("ppp_part_mng");
struct Ev001f { u8 pad[4]; s16 f4; u8 pad2[6]; u8 f12; u8 f13; u8 f14; u8 pad3; s32 f16; s32 f20; s32 f24; };
s32 KeVu0RndI(void) asm("KeVu0RndI");
// vu_const_5f_d
void pppKeBornRnd2_Born(void) asm("pppKeBornRnd2_Born");
void KeBornRnd2(u8*, Ev001f*, void*, u8*, s16, u8, u8) asm("KeBornRnd2");
/*TARGET 001f5df8*/
// 0x001e1d20: definition moved into src/anon/unit_001e0cb8.cpp

void pppKeBornRnd2(u8* a0, Ev001f* e, u8* a2) asm("pppKeBornRnd2");
// 0x001e1d20: definition moved into src/anon/unit_001e0cb8.cpp

void pppKeBornRnd2(u8* pppPObj, Ev001f* e, u8* pppCmd)
{
    if (D_01d9eab4) return;
    if (ppp_stop) return;
    if (((PppMng*)ppp_part_mng)->flags & 0xff0000ff00ULL) return;
    if (e->f13 == 255) return;
    if ((KeVu0RndI() >> 8) & e->f13) return;
    if (e->f16 == -1) return;
    if (e->f24 == -1) return;
    KeBornRnd2(pppPObj, e, (void*)pppKeBornRnd2_Born, ((PppPObj*)pppPObj)->work + *((PppCmd*)pppCmd)->offs, e->f4, e->f14, e->f12);
}
}  // namespace n001f5df8

// 001f5ef8 (gap, written for the unit)
namespace n001f5ef8 {
void func_001f5ef8(PppPObj* self, PppCmd* t) asm("func_001f5ef8");
void func_001f5ef8(PppPObj* self, PppCmd* t) {
    *(s16*)&self->work[*t->offs] = 0;
}
}  // namespace n001f5ef8

// 001f5f10 (was src/anon/batch_w1828_nsa.cpp)
namespace n001f5f10 {
struct S1f5 { s16 x, y, z; };
struct A1f5 { u8 pad[0xc]; s32 idx; s32 off10; s32 pad14; s32 off18; };
struct M1f5 { u8 pad[0x80]; u8* tbl; };
struct R1f5 { s32 f0; s32 f4; };
extern M1f5* ppp_part_mng asm("ppp_part_mng");
extern u8* ppp_cur_pobj asm("ppp_cur_pobj");
R1f5* pppCreatePObject(M1f5*, u8*) asm("pppCreatePObject");
void KeVu0CopyVecXYZ(void*, f32*) asm("KeVu0CopyVecXYZ");
void sceVu0ApplyMatrix(f32*, void*, f32*) asm("sceVu0ApplyMatrix");
void sceVu0SubVector(f32*, f32*, void*) asm("sceVu0SubVector");
void sceVu0Normalize(f32*, f32*) asm("sceVu0Normalize");
/*TARGET 001f5f10*/
// 0x001bc568: definition moved into src/anon/unit_001bc568.cpp

void pppKeBornRnd3_Born(s32 id, A1f5* a, S1f5* s) asm("pppKeBornRnd3_Born");
// 0x001bc568: definition moved into src/anon/unit_001bc568.cpp

void pppKeBornRnd3_Born(s32 id, A1f5* a, S1f5* s) {
    f32 v[4] __attribute__((aligned(16)));
    R1f5* r = 0;
    u8* p = ppp_part_mng->tbl + a->idx * 16;
    if (p) {
        r = pppCreatePObject(ppp_part_mng, p);
        r->f4 = id;
    }
    u8* d0 = (u8*)r + a->off10 + 0xa0;
    u8* d1 = (u8*)r + a->off18 + 0xa0;
    v[0] = s->x;
    v[1] = s->y;
    v[2] = s->z;
    v[3] = 1.0f;
    sceVu0ApplyMatrix(v, ppp_cur_pobj + 16, v);
    KeVu0CopyVecXYZ(d0, v);
    sceVu0SubVector(v, v, ppp_cur_pobj + 64);
    sceVu0Normalize(v, v);
    KeVu0CopyVecXYZ(d1, v);
}
}  // namespace n001f5f10

// 001f6030 (was src/anon/batch_w83.cpp)
namespace n001f6030 {
extern s32 D_01d9eab4 asm("D_01d9eab4");
extern s32 ppp_stop asm("ppp_stop");
extern u8* ppp_part_mng asm("ppp_part_mng");
void pppKeBornRnd3_Born() asm("pppKeBornRnd3_Born");
s32 KeVu0RndI(void) asm("KeVu0RndI");
// vu_const_5f_d
void KeBornRnd2(void*, void*, void (*)(), void*, s32, u32, u32) asm("KeBornRnd2");
/*TARGET 001f6030*/
// pppKeBornRnd3 input record.
struct BornRnd3In {
    u8 pad_0[4];
    s16 field_4;    // 0x4
    u8 field_6;     // 0x6
    u8 rand_mask;     // 0x7, random mask (255 = never)
    u8 field_8;     // 0x8
    u8 pad_9[3];
    s32 field_c;    // 0xc, -1 = off
    u8 pad_10[4];
    s32 field_14;   // 0x14, -1 = off
};
PPP1FB_CHECK(BornRnd3In, rand_mask, 0x7);
PPP1FB_CHECK(BornRnd3In, field_c, 0xc);
PPP1FB_CHECK(BornRnd3In, field_14, 0x14);
// Particle program: emits a new particle with random chance from the part's settings
// unless effects are stopped.
void pppKeBornRnd3(u8* p, u8* e, PppCmd* c) asm("pppKeBornRnd3");
void pppKeBornRnd3(u8* p, u8* e, PppCmd* c) {
    if (D_01d9eab4) return;
    if (ppp_stop) return;
    BornRnd3In* in = (BornRnd3In*)e;
    if (((PppMng*)ppp_part_mng)->flags & 0xff0000ff00ull) return;
    if (in->rand_mask == 255) return;
    if ((KeVu0RndI() >> 8) & in->rand_mask) return;
    if (in->field_c == -1) return;
    if (in->field_14 == -1) return;
    KeBornRnd2(p, e, pppKeBornRnd3_Born, ((PppPObj*)p)->work + *c->offs, in->field_4, in->field_8, in->field_6);
}
}  // namespace n001f6030

// 001f6130 (gap, written for the unit)
namespace n001f6130 {
void func_001f6130(PppPObj* self, PppCmd* t) asm("func_001f6130");
void func_001f6130(PppPObj* self, PppCmd* t) {
    *(s16*)&self->work[*t->offs] = 0;
}
}  // namespace n001f6130

// 001f6148 (was src/anon/batch_w3713_nsa.cpp)
namespace n001f6148 {
struct V6148 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct St6148 { u8 pad[0x80]; u8* tbl; };
struct A6148 { u8 pad[8]; f32 f8; u8 p0[4]; s32 f10; s32 f14; u8 p1[4]; s32 f1c; u8 p2[4]; s32 f24; };
struct R6148 { u8 pad[4]; s32 f4; };
extern St6148* ppp_part_mng asm("ppp_part_mng");
extern u8* ppp_cur_pobj asm("ppp_cur_pobj");
R6148* pppCreatePObject(St6148*, u8*) asm("pppCreatePObject");
void sceVu0ApplyMatrix(void*, void*, void*) asm("sceVu0ApplyMatrix");
void KeVu0CopyVecXYZ(void*, void*) asm("KeVu0CopyVecXYZ");
void sceVu0SubVector(void*, void*, void*) asm("sceVu0SubVector");
void sceVu0Normalize(void*, void*) asm("sceVu0Normalize");
void sceVu0ScaleVector(void*, void*, f32) asm("sceVu0ScaleVector");
/*TARGET 001f6148*/
// Spawns an effect object from the manager table and runs a point through three matrix stages,
// storing results into three of the object's slots.
void pppKeBornRnd4_Born(s32 a0, A6148* a, s16* pos) asm("pppKeBornRnd4_Born");
// Spawns an effect object from the manager table and runs a point through three matrix stages,
// storing results into three of the object's slots.
void pppKeBornRnd4_Born(s32 a0, A6148* a, s16* pos)
{
    St6148* st = ppp_part_mng;
    u8* e = st->tbl + a->f10 * 16;
    R6148* r = 0;
    if (e) { r = pppCreatePObject(st, e); r->f4 = a0; }
    V6148 v; v.x = pos[0]; v.y = pos[1]; v.z = pos[2]; v.w = 1.0f;
    u8* p0 = (u8*)r + a->f14 + 160;
    u8* p2 = (u8*)r + a->f1c + 160;
    u8* p1 = (u8*)r + a->f24 + 160;
    sceVu0ApplyMatrix(&v, ppp_cur_pobj + 16, &v);
    KeVu0CopyVecXYZ(p0, &v);
    sceVu0SubVector(&v, &v, ppp_cur_pobj + 64);
    sceVu0Normalize(&v, &v);
    KeVu0CopyVecXYZ(p1, &v);
    sceVu0ScaleVector(&v, &v, a->f8);
    KeVu0CopyVecXYZ(p2, &v);
}
}  // namespace n001f6148

