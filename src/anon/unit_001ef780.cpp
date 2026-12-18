/*
 * System overview: particle program commands for movement and loops (the "ppp" effect scripts).
 * What it does in the game: the effect system runs small per-part programs; this file holds steps
 *   that integrate a value with speed and acceleration, accelerate particles along a direction
 *   (pppEiWfacc), turn angles and scales in a loop (pppAngleLoop, the scale loop), and draw a looping
 *   model part (pppDrawMdlLoop and its Draw).
 * Main functions: pppEiWfacc, pppMoveLoopCon, pppAngleLoop, ppp_scale_loop_init,
 *   ppp_draw_mdl_loop_init, pppDrawMdlLoop/pppDrawMdlLoopDraw, plus unnamed speed programs.
 * Globals: ppp_part_mng, ppp_data_header, ppp_cur_pobj, ppp_stop, ke_lns_default_head and the view
 *   matrix.
 * Connections: the same particle program runtime as unit_001f45f8.cpp and unit_001fb350.cpp.
 */
// Linked unit 0x001ef780-0x001f0868 (ppp programs; one namespace per old matched source, gap functions written for the unit).
#include "../common/types.h"
#include "unit_001e8ac8_ppp.h"  // PppPObj, PppCmd (offs[]), PppIn, PppPObj, PppMng

// Work area of the point/angle/scale loop programs: a vector and the parameter record.
struct PppLoopWork {
    f32 v[3];   // 0x0
    u32 prm;    // 0xc parameter record (cleared by the ...LoopCon programs)
};
typedef char check_PppLoopWork_prm[(offsetof(PppLoopWork, prm) == 0xc) ? 1 : -1];
// Parameter record of pppDrawMdlLoop.
struct PppMdlLoopPrm {
    s32 id;            // 0x00 matched against PppPObj::id
    u8 pad_0x4[8];
    f32 field_c;       // 0x0c
    f32 field_10;      // 0x10
    u8 pad_0x14[4];
    f32 field_18;      // 0x18
    f32 field_1c;      // 0x1c
};
typedef char check_PppMdlLoopPrm_1c[(offsetof(PppMdlLoopPrm, field_1c) == 0x1c) ? 1 : -1];
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"

// 001ef780 (gap, written for the unit)
namespace n001ef780 {
struct S { u8 pad[12]; union { s32 i; f32 f; } a; s32 b; u8 p2[4]; f32 c; f32 e; f32 d; };
// Particle program setup: clears the work counter and copies one value into three fields.
void func_001ef780(PppPObj* o, PppCmd* t) asm("func_001ef780");
void func_001ef780(PppPObj* o, PppCmd* t) {
    S* s = (S*)(o->work + t->offs[0]);
    s->a.i = 0;
    s->b = 0;
    s->c = s->e = s->d = s->a.f;
}
}

// 001ef7b0 (gap, written for the unit)
// shared by the functions below (was copied into each namespace)
struct M;
struct O;
struct C;
struct V;
struct M { u8 pad[0xa8]; u64 flags; };
struct O { u8 pad[12]; s32 id; };
struct C { u8 pad[12]; s32* ofs; };
struct V { f32 x, y, z; };

namespace n001ef7b0 {
struct S { s32 a, b, c; f32 x, y, n; f32 u, v, w; };
struct P { s32 id; s32 a, b, c; f32 x, y; f32 u, v, w; };
extern s32 ppp_stop asm("ppp_stop");
extern M* ppp_part_mng asm("ppp_part_mng");
static inline f32 vsqrt(f32 x) {
    f32 r;
    asm volatile("qmtc2 %1, $vf2\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tvaddq.x $vf2, $vf0, Q\n\tqmfc2 %0, $vf2" : "=r"(r) : "r"(x));
    return r;
}
// Particle step: integrates a value with velocity and acceleration each frame; when the
// command matches the part it also stores its parameters, an x/y pair with its
// normalized x, and adds to the motion values.
void func_001ef7b0(O* o, P* p, C* c) asm("func_001ef7b0");
void func_001ef7b0(O* o, P* p, C* c) {
    S* s = (S*)((u8*)o + c->ofs[0] + 160);
    if (ppp_stop == 0 && !(ppp_part_mng->flags & 0xff0000ff00ULL)) {
        s->v += s->w;
        s->u += s->v;
    }
    if (p->id == o->id) {
        s->a = p->a;
        s->b = p->b;
        s->c = p->c;
        f32 x = p->x;
        s->x = x;
        f32 y = p->y;
        s->y = y;
        s->n = x / vsqrt(x * x + y * y);
        if (ppp_stop == 0 && !(ppp_part_mng->flags & 0xff0000ff00ULL)) {
            s->u += p->u;
            s->v += p->v;
            s->w += p->w;
        }
    }
}
}

// 001ef8e0 (was src/anon/batch_w1987.cpp)
namespace n001ef8e0 {
struct Body1987 { f32 x, y, z, r; f32 f10, f14, f18; };
struct Nd1987 { u8 pad[160]; Body1987 b; };
struct Te1987 { s32 f0; s32 p; s32 f8, fc; };
struct Mgr1987 { u8 pad[128]; Te1987* tbl; };
struct Ent1987 { s32 f0; s32 idx1; s32 off1; s32 idx2; s32 off2; f32 f14; };
struct Ent21987 { u8 pad[12]; s32* offs; };
struct V41987 { f32 x, y, z, w; } __attribute__((aligned(16)));
extern Mgr1987* ppp_part_mng asm("ppp_part_mng");
extern Body1987 ke_lns_default_head asm("ke_lns_default_head");
f32 sceVu0InnerProduct(Body1987*, V41987*) asm("sceVu0InnerProduct");
// Particle program "EiWfacc": accelerates particles toward or along a direction taken
// from two table entries (probably wind).
/*TARGET 001ef8e0*/
void pppEiWfacc(u8* base, Ent1987* e, Ent21987* e2) asm("pppEiWfacc");
void pppEiWfacc(u8* base, Ent1987* e, Ent21987* e2)
{
    Body1987* a = &((Nd1987*)(base + e2->offs[0]))->b;
    Body1987* b0;
    Body1987* b1;
    V41987 d;
    f32 len;
    if (e->idx1 != -1) b0 = &((Nd1987*)(ppp_part_mng->tbl[e->idx1].p + e->off1))->b; else b0 = &ke_lns_default_head;
    if (e->idx2 != -1) b1 = &((Nd1987*)(ppp_part_mng->tbl[e->idx2].p + e->off2))->b; else b1 = &ke_lns_default_head;
    d.x = a->x - b1->x;
    d.y = a->y - b1->y;
    d.z = a->z - b1->z;
    asm volatile("lqc2 $vf10, 0(%1)\n\tvadd.xyz $vf8, $vf0, $vf10\n\tvmul.xyz $vf10, $vf10, $vf10\n\tvmove.xyz $vf9, $vf10\n\t"
                 "vaddx.y $vf9, $vf9, $vf9x\n\tvaddy.z $vf9, $vf9, $vf9y\n\tvsqrt Q, $vf9z\n\tvwaitq\n\t"
                 "vaddq.x $vf10, $vf0, Q\n\tqmfc2 %0, $vf10\n\tvdiv Q, $vf0w, $vf10x\n\tvwaitq\n\t"
                 "vmulq.xyz $vf9, $vf8, Q\n\tsqc2 $vf9, 0(%1)"
                 : "=r"(len) : "r"(&d) : "memory");
    if (len < b0->r) {
        f32 t = sceVu0InnerProduct(b0, &d);
        if (b0->f14 < t) {
            Body1987* c = &((Nd1987*)(base + e2->offs[1]))->b;
            f32 k = b0->f18 * ((t - b0->f14) / (1.0f - b0->f14)) * ((b0->r - len) / b0->r) / e->f14;
            c->x += d.x * k;
            c->y += d.y * k;
            c->z += d.z * k;
        }
    }
}
}  // namespace n001ef8e0

// 001efae8 (gap, written for the unit)
namespace n001efae8 {
void func_001efae8(void) asm("func_001efae8");
void func_001efae8(void) {}
}

// 001efaf0 (gap, written for the unit)
namespace n001efaf0 {
void func_001efaf0(void) asm("func_001efaf0");
void func_001efaf0(void) {}
}

// 001efaf8 (gap, written for the unit)
namespace n001efaf8 {
void func_001efaf8(void) asm("func_001efaf8");
void func_001efaf8(void) {}
}

// 001efb00 (gap, written for the unit)
namespace n001efb00 {
void func_001efb00(void) asm("func_001efb00");
void func_001efb00(void) {}
}

// 001efb08 (gap, written for the unit)
namespace n001efb08 {
void func_001efb08(void) asm("func_001efb08");
void func_001efb08(void) {}
}

// 001efb10 (gap, written for the unit)
namespace n001efb10 {
void func_001efb10(void) asm("func_001efb10");
void func_001efb10(void) {}
}

// 001efb18 (was src/anon/batch_w2.cpp)
namespace n001efb18 {
// namespace YS

// 001826e0: moved to src/yasui/libys/areadata.cpp

struct Vec3f { f32 x, y, z; };
// Particle move loop step: clears the move vector in the part's work data.
/*TARGET 001efb18*/
void pppMoveLoopCon(u32 a0, u32 pppCmd, u32, u32) asm("_Z14pppMoveLoopConjjjj");
void pppMoveLoopCon(u32 a0, u32 pppCmd, u32, u32) {
    Vec3f* v = (Vec3f*)(a0 + (u32)((PppCmd*)pppCmd)->offs[1] + 160);
    f32 z = 0.0f;
    v->x = z;
    v->z = z;
    v->y = z;
}
}  // namespace n001efb18

// 001efb40 (was src/anon/tiny_wrappers_more.cpp)
namespace n001efb40 {
u32 pppMoveLoopCon(u32, u32, u32, u32) asm("_Z14pppMoveLoopConjjjj");
/*TARGET 001efb40*/
// 0x001e7050: definition moved into src/anon/unit_001e0cb8.cpp

u32 pppMoveLoopCon2(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z15pppMoveLoopCon2jjjj");
// 0x001e7050: definition moved into src/anon/unit_001e0cb8.cpp

u32 pppMoveLoopCon2(u32 a0, u32 a1, u32 a2, u32 a3) {
    return pppMoveLoopCon(a0, a1, a2, a3);
}
}  // namespace n001efb40

// 001efb58 (gap, written for the unit)
namespace n001efb58 {
struct P { s32 id; V v; };
extern s32 ppp_stop asm("ppp_stop");
extern s32 D_01d9eab4 asm("D_01d9eab4");
extern M* ppp_part_mng asm("ppp_part_mng");
// Effect program: adds the program speed to a speed value on the start frame, then adds
// the speed to the position each frame (float).
void func_001efb58(O* o, P* p, C* c) asm("func_001efb58");
void func_001efb58(O* o, P* p, C* c) {
    V* a = (V*)((u8*)o + c->ofs[0] + 160);
    V* b = (V*)((u8*)o + c->ofs[1] + 160);
    if (ppp_stop != 0) return;
    if (ppp_part_mng->flags & 0xff0000ff00ULL) return;
    if (p->id == o->id) {
        f32 x = b->x + p->v.x; f32 y = b->y + p->v.y; f32 z = b->z + p->v.z;
        b->x = x; b->y = y; b->z = z;
    }
    if (D_01d9eab4 != 0) return;
    {
        f32 x = a->x + b->x; f32 y = a->y + b->y; f32 z = a->z + b->z;
        a->x = x; a->y = y; a->z = z;
    }
}
}

// 001efc28 (was src/anon/batch_w4.cpp)
namespace n001efc28 {
struct Vec3u {
    u32 x, y, z;
};
/*TARGET 001efc28*/
// 0x001d71f0: definition moved into src/anon/unit_001d68e0.cpp

void pppAngMoveLoopCon(u8* p, u8* q) asm("pppAngMoveLoopCon");
// 0x001d71f0: definition moved into src/anon/unit_001d68e0.cpp

void pppAngMoveLoopCon(u8* p, u8* q) {
    Vec3u* r = (Vec3u*)(((PppPObj*)p)->work + ((PppCmd*)q)->offs[1]);
    r->x = 0;
    r->z = 0;
    r->y = 0;
}
}  // namespace n001efc28

// 001efc48 (was src/anon/tiny_wrappers_more.cpp)
namespace n001efc48 {
u32 pppAngMoveLoopCon(u32, u32, u32, u32) asm("_Z17pppAngMoveLoopConjjjj");
/*TARGET 001efc48*/
u32 pppAngMoveLoopCon2(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z18pppAngMoveLoopCon2jjjj");
u32 pppAngMoveLoopCon2(u32 a0, u32 a1, u32 a2, u32 a3) {
    return pppAngMoveLoopCon(a0, a1, a2, a3);
}
}  // namespace n001efc48

// 001efc60 (gap, written for the unit)
namespace n001efc60 {
struct V { s32 x, y, z; };
struct P { s32 id; V v; };
extern s32 ppp_stop asm("ppp_stop");
extern s32 D_01d9eab4 asm("D_01d9eab4");
extern M* ppp_part_mng asm("ppp_part_mng");
// Effect program: adds the program speed to a speed value on the start frame, then adds
// the speed to the position each frame (integer).
void func_001efc60(O* o, P* p, C* c) asm("func_001efc60");
void func_001efc60(O* o, P* p, C* c) {
    V* a = (V*)((u8*)o + c->ofs[0] + 160);
    V* b = (V*)((u8*)o + c->ofs[1] + 160);
    if (ppp_stop != 0) return;
    if (ppp_part_mng->flags & 0xff0000ff00ULL) return;
    if (p->id == o->id) {
        s32 x = b->x + p->v.x; s32 y = b->y + p->v.y; s32 z = b->z + p->v.z;
        b->x = x; b->y = y; b->z = z;
    }
    if (D_01d9eab4 != 0) return;
    {
        s32 x = a->x + b->x; s32 y = a->y + b->y; s32 z = a->z + b->z;
        a->x = x; a->y = y; a->z = z;
    }
}
}

// 001efd38 (was src/anon/batch_w3.cpp)
namespace n001efd38 {
// namespace YS
void pppSclMoveLoopCon(u32, u32, u32, u32) asm("_Z17pppSclMoveLoopConjjjj");
// namespace YS

struct Vec3 {
    f32 x, y, z;
};
// Particle loop setup: clears the scale movement.
/*TARGET 001efd38*/
void pppSclMoveLoopCon(u32 a0, u32 pppCmd, u32, u32) asm("_Z17pppSclMoveLoopConjjjj");
void pppSclMoveLoopCon(u32 a0, u32 pppCmd, u32, u32) {
    a0 += (u32)((PppCmd*)pppCmd)->offs[1];
    Vec3* v = (Vec3*)(a0 + 160);
    v->x = v->y = v->z = 0.0f;
}
}  // namespace n001efd38

// 001efd60 (was src/anon/tiny_wrappers_more.cpp)
namespace n001efd60 {
u32 pppSclMoveLoopCon(u32, u32, u32, u32) asm("_Z17pppSclMoveLoopConjjjj");
/*TARGET 001efd60*/
u32 pppSclMoveLoopCon2(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z18pppSclMoveLoopCon2jjjj");
u32 pppSclMoveLoopCon2(u32 a0, u32 a1, u32 a2, u32 a3) {
    return pppSclMoveLoopCon(a0, a1, a2, a3);
}
}  // namespace n001efd60

// 001efd78 (gap, written for the unit)
namespace n001efd78 {
struct P { s32 id; V v; };
extern s32 ppp_stop asm("ppp_stop");
extern s32 D_01d9eab4 asm("D_01d9eab4");
extern M* ppp_part_mng asm("ppp_part_mng");
// Effect program: adds the program speed to a speed value on the start frame, then adds
// the speed to the position each frame (float).
void func_001efd78(O* o, P* p, C* c) asm("func_001efd78");
void func_001efd78(O* o, P* p, C* c) {
    V* a = (V*)((u8*)o + c->ofs[0] + 160);
    V* b = (V*)((u8*)o + c->ofs[1] + 160);
    if (ppp_stop != 0) return;
    if (ppp_part_mng->flags & 0xff0000ff00ULL) return;
    if (p->id == o->id) {
        f32 x = b->x + p->v.x; f32 y = b->y + p->v.y; f32 z = b->z + p->v.z;
        b->x = x; b->y = y; b->z = z;
    }
    if (D_01d9eab4 != 0) return;
    {
        f32 x = a->x + b->x; f32 y = a->y + b->y; f32 z = a->z + b->z;
        a->x = x; a->y = y; a->z = z;
    }
}
}

// 001efe48 (was src/anon/batch_w247.cpp)
namespace n001efe48 {
union PtrF247 { u8* p; f32 f; };
extern PtrF247 ppp_cur_pobj asm("ppp_cur_pobj");
void pppGetRotMatrixXYZ(u8*, u8*) asm("pppGetRotMatrixXYZ");
// VU0 macro: scale row xyz by k.
static inline void ScaleRow247(u8* row, f32 k)
{
    asm volatile(
        "qmtc2 %1, $vf9\n\t"
        "lqc2 $vf10, 0(%0)\n\t"
        "vmulx.xyz $vf10, $vf10, $vf9x\n\t"
        "sqc2 $vf10, 0(%0)"
        : : "r"(row), "r"(k) : "memory");
}
/*TARGET 001efe48*/
// 0x001eac28: definition moved into src/anon/unit_001e8ac8.cpp
void pppMatrixLoop(u8* base, u32 unused, u8* desc) asm("pppMatrixLoop");
// 0x001eac28: definition moved into src/anon/unit_001e8ac8.cpp
void pppMatrixLoop(u8* base, u32 unused, u8* desc)
{
    u32* d = (u32*)((PppCmd*)desc)->offs;
    u8* p0 = base + d[0];
    u8* p1 = base + d[1];
    u8* p2 = base + d[2];
    f32* t = (f32*)(p0 + 160);
    f32* s = (f32*)(p2 + 160);
    pppGetRotMatrixXYZ(ppp_cur_pobj.p + 16, p1 + 160);
    ScaleRow247(ppp_cur_pobj.p + 16, s[0]);
    ScaleRow247(ppp_cur_pobj.p + 32, s[1]);
    ScaleRow247(ppp_cur_pobj.p + 48, s[2]);
    ((PppPObj*)ppp_cur_pobj.p)->mtx[3][0] = t[0];
    ((PppPObj*)ppp_cur_pobj.p)->mtx[3][1] = t[1];
    ((PppPObj*)ppp_cur_pobj.p)->mtx[3][2] = t[2];
}
}  // namespace n001efe48

// 001eff30 (was src/anon/tiny_auto80_queue.cpp)
namespace n001eff30 {
/*TARGET 001eff30*/
// 0x001ef578: definition moved into src/anon/unit_001ec098.cpp

void ppp_point_loop_init(u32 a0, u8* a1) asm("_Z19ppp_point_loop_initjPh");
// 0x001ef578: definition moved into src/anon/unit_001ec098.cpp

void ppp_point_loop_init(u32 prm, u8* pppLoopWork) {
    f32 z = 0.0f;
    ((PppLoopWork*)pppLoopWork)->prm = prm;
    ((PppLoopWork*)pppLoopWork)->v[2] = z;
    ((PppLoopWork*)pppLoopWork)->v[1] = z;
    ((PppLoopWork*)pppLoopWork)->v[0] = z;
}
}  // namespace n001eff30

// 001eff48 (gap, written for the unit)
namespace n001eff48 {
void func_001eff48(u8* o, u8* t) asm("func_001eff48");
void func_001eff48(u8* o, u8* t) { ((PppLoopWork*)(((PppPObj*)o)->work + ((PppCmd*)t)->offs[0]))->prm = 0; }
}

// 001eff60 (gap, written for the unit)
namespace n001eff60 {
struct T { s32 id; V v; };
struct S { V v; T* t; };
// Particle step: makes the position relative to its target (float values).
void func_001eff60(PppPObj* o, u8* t) asm("func_001eff60");
void func_001eff60(PppPObj* o, u8* t) {
    S* s = (S*)(o->work + ((PppCmd*)t)->offs[0]);
    f32 x = s->v.x - s->t->v.x; f32 y = s->v.y - s->t->v.y; f32 z = s->v.z - s->t->v.z;
    s->v.x = x; s->v.y = y; s->v.z = z;
}
}

// 001effa8 (was src/anon/batch_w2377.c)
namespace n001effa8 {
/* partMng (C): add an event's vector to a part's per-object vector work area.
 * The work vector and the event vector share one struct type, so gcc can tell
 * that different fields never overlap (needed for the original load order). */
typedef struct { f32 x, y, z; } PVec3;
typedef struct { PVec3 v; s32 init; } PAddWork;
typedef struct { s32 id; PVec3 v; } PAddArg;
typedef struct { u8 pad[0xc]; s32* offs; } PAddDesc;
typedef struct { u8 pad[0xc]; s32 id; } PObj;
typedef struct { u8 pad[0xa8]; u64 flags; } PSys;
extern s32 ppp_stop asm("ppp_stop");
extern PSys* ppp_part_mng asm("ppp_part_mng");
void ppp_point_loop_init(PAddArg*, PAddWork*) asm("ppp_point_loop_init");
/*TARGET 001effa8*/
/* 001effa8 */
void pppPointLoop(PObj* obj, PAddArg* arg, PAddDesc* desc) asm("pppPointLoop");
/* 001effa8 */
void pppPointLoop(PObj* obj, PAddArg* arg, PAddDesc* desc)
{
    PAddWork* w = (PAddWork*)((u8*)obj + *desc->offs + 0xa0);
    if (ppp_stop != 0) return;
    if (ppp_part_mng->flags & 0xff0000ff00ULL) return;
    if (w->init == 0) ppp_point_loop_init(arg, w);
    if (arg->id != obj->id) return;
    w->v.x += arg->v.x;
    w->v.y += arg->v.y;
    w->v.z += arg->v.z;
}
}  // namespace n001effa8

// 001f0080 (was src/anon/tiny_auto80.cpp)
namespace n001f0080 {
/*TARGET 001f0080*/
// 0x001e0cb8: definition moved into src/anon/unit_001e0cb8.cpp

struct Quad { u32 w[4]; };
void ppp_angle_loop_init(u32 a0, Quad* q) asm("_Z19ppp_angle_loop_initjjjj");
// 0x001e0cb8: definition moved into src/anon/unit_001e0cb8.cpp

void ppp_angle_loop_init(u32 a0, Quad* q) {
    q->w[1] = 0;
    q->w[0] = 0;
    q->w[3] = a0;
    q->w[2] = 0;
}
}  // namespace n001f0080

// 001f0098 (gap, written for the unit)
namespace n001f0098 {
void func_001f0098(u8* o, u8* t) asm("func_001f0098");
void func_001f0098(u8* o, u8* t) { ((PppLoopWork*)(((PppPObj*)o)->work + ((PppCmd*)t)->offs[0]))->prm = 0; }
}

// 001f00b0 (gap, written for the unit)
namespace n001f00b0 {
struct V { s32 x, y, z; };
struct T { s32 id; V v; };
struct S { V v; T* t; };
// Particle step: makes the position relative to its target (integer values).
void func_001f00b0(PppPObj* o, u8* t) asm("func_001f00b0");
void func_001f00b0(PppPObj* o, u8* t) {
    S* s = (S*)(o->work + ((PppCmd*)t)->offs[0]);
    s32 x = s->v.x - s->t->v.x; s32 y = s->v.y - s->t->v.y; s32 z = s->v.z - s->t->v.z;
    s->v.x = x; s->v.y = y; s->v.z = z;
}
}

// 001f00f8 (was src/anon/auto80_199_queue.cpp)
namespace n001f00f8 {
/*TARGET 001f00f8*/
// 0x001e8fe0: definition moved into src/anon/unit_001e8ac8.cpp

void angle3_wrap_fixed16(s32* a0) asm("_Z19angle3_wrap_fixed16Pi");
// 0x001e8fe0: definition moved into src/anon/unit_001e8ac8.cpp

void angle3_wrap_fixed16(s32* a0) {
    s32 v = a0[0];
    if (v > 0x10000) {
        while (1) {
            s32 t = v + (s32)0xFFFF0000;
            if (t > 0x10000) {
                v = t;
            } else {
                a0[0] = t;
                break;
            }
        }
        v = a0[1];
    } else {
        v = a0[1];
    }

    if (v > 0x10000) {
        while (1) {
            s32 t = v + (s32)0xFFFF0000;
            if (t > 0x10000) {
                v = t;
            } else {
                a0[1] = t;
                break;
            }
        }
        v = a0[2];
    } else {
        v = a0[2];
    }

    if (v > 0x10000) {
        while (1) {
            s32 t = v + (s32)0xFFFF0000;
            if (t > 0x10000) {
                v = t;
            } else {
                a0[2] = t;
                break;
            }
        }
    }
}
}  // namespace n001f00f8

// 001f01b8 (was src/anon/batch_w2381_nsa.c)
namespace n001f01b8 {
/* Plain C (partMng / pppPart range), built with -fno-strict-aliasing. */

/* ---- 001f01b8: add an offset vector to a part's position, then refresh it */
typedef struct { s32 x, y, z, w; } W2381Vec;
typedef struct { u8 pad[0xa0]; W2381Vec pos; } W2381Part;
typedef struct { s32 id; W2381Vec d; } W2381Move;
typedef struct { u32 p0, p4, p8; s32 id; } W2381Owner;
typedef struct { u32 p0, p4, p8; s32* off; } W2381Desc;
typedef struct { u64 f0:8; u64 f1:8; u64 f2:16; u64 f4:8; u64 f5:24; } W2381Bits;
typedef struct { u8 pad[0xa8]; W2381Bits b; } W2381Mng;
extern s32 ppp_stop asm("ppp_stop");
extern W2381Mng* ppp_part_mng asm("ppp_part_mng");
void ppp_angle_loop_init(W2381Move*, W2381Vec*) asm("ppp_angle_loop_init");
void angle3_wrap_fixed16(W2381Vec*) asm("angle3_wrap_fixed16");
// Effect program that turns the part's angles by a speed each frame and wraps them.
/*TARGET 001f01b8*/
void pppAngleLoop(W2381Owner* o, W2381Move* m, W2381Desc* d) asm("pppAngleLoop");
void pppAngleLoop(W2381Owner* o, W2381Move* m, W2381Desc* d)
{
    W2381Vec* v = &((W2381Part*)((u8*)o + *d->off))->pos;
    if (ppp_stop == 0 && ppp_part_mng->b.f1 == 0 && ppp_part_mng->b.f4 == 0) {
        if (v->w == 0) ppp_angle_loop_init(m, v);
        if (m->id == o->id) {
            v->x += m->d.x;
            v->y += m->d.y;
            v->z += m->d.z;
            angle3_wrap_fixed16(v);
        }
    }
}
}  // namespace n001f01b8

// 001f02b0 (was src/anon/tiny_auto80_queue.cpp)
namespace n001f02b0 {
// Particle scale loop init: stores its parameters and zeroes its vector.
/*TARGET 001f02b0*/
void ppp_scale_loop_init(u32 prm, u8* pppLoopWork) asm("_Z19ppp_scale_loop_initjPh");
void ppp_scale_loop_init(u32 prm, u8* pppLoopWork) {
    f32 z = 0.0f;
    ((PppLoopWork*)pppLoopWork)->prm = prm;
    ((PppLoopWork*)pppLoopWork)->v[2] = z;
    ((PppLoopWork*)pppLoopWork)->v[1] = z;
    ((PppLoopWork*)pppLoopWork)->v[0] = z;
}
}  // namespace n001f02b0

// 001f02c8 (gap, written for the unit)
namespace n001f02c8 {
void func_001f02c8(u8* o, u8* t) asm("func_001f02c8");
void func_001f02c8(u8* o, u8* t) { ((PppLoopWork*)(((PppPObj*)o)->work + ((PppCmd*)t)->offs[0]))->prm = 0; }
}

// 001f02e0 (gap, written for the unit)
namespace n001f02e0 {
struct T { s32 id; V v; };
struct S { V v; T* t; };
// Particle step: makes the position relative to its target (float values).
void func_001f02e0(PppPObj* o, u8* t) asm("func_001f02e0");
void func_001f02e0(PppPObj* o, u8* t) {
    S* s = (S*)(o->work + ((PppCmd*)t)->offs[0]);
    f32 x = s->v.x - s->t->v.x; f32 y = s->v.y - s->t->v.y; f32 z = s->v.z - s->t->v.z;
    s->v.x = x; s->v.y = y; s->v.z = z;
}
}

// 001f0328 (was src/anon/batch_w2377.c)
namespace n001f0328 {
/* partMng (C): add an event's vector to a part's per-object vector work area.
 * The work vector and the event vector share one struct type, so gcc can tell
 * that different fields never overlap (needed for the original load order). */
typedef struct { f32 x, y, z; } PVec3;
typedef struct { PVec3 v; s32 init; } PAddWork;
typedef struct { s32 id; PVec3 v; } PAddArg;
typedef struct { u8 pad[0xc]; s32* offs; } PAddDesc;
typedef struct { u8 pad[0xc]; s32 id; } PObj;
typedef struct { u8 pad[0xa8]; u64 flags; } PSys;
extern s32 ppp_stop asm("ppp_stop");
extern PSys* ppp_part_mng asm("ppp_part_mng");
void ppp_scale_loop_init(PAddArg*, PAddWork*) asm("ppp_scale_loop_init");
/*TARGET 001f0328*/
/* 001f0328: same as 001effa8 with its own init helper */
void pppScaleLoop(PObj* obj, PAddArg* arg, PAddDesc* desc) asm("pppScaleLoop");
/* 001f0328: same as 001effa8 with its own init helper */
void pppScaleLoop(PObj* obj, PAddArg* arg, PAddDesc* desc)
{
    PAddWork* w = (PAddWork*)((u8*)obj + *desc->offs + 0xa0);
    if (ppp_stop != 0) return;
    if (ppp_part_mng->flags & 0xff0000ff00ULL) return;
    if (w->init == 0) ppp_scale_loop_init(arg, w);
    if (arg->id != obj->id) return;
    w->v.x += arg->v.x;
    w->v.y += arg->v.y;
    w->v.z += arg->v.z;
}
}  // namespace n001f0328

// 001f0400 (was src/anon/tiny_wrappers_more80_reloc.cpp)
namespace n001f0400 {
extern u8 ppp_cur_pobj asm("ppp_cur_pobj");
u32 sceVu0MulMatrix(u32, u32, u32, u32) asm("_Z15sceVu0MulMatrixjjjj");
extern u8 D_01d9e900 asm("D_01d9e900");
/*TARGET 001f0400*/
// 0x001eb2a0: definition moved into src/anon/unit_001e8ac8.cpp

u32 pppDrawMatrixLoop(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z17pppDrawMatrixLoopjjjj");
// 0x001eb2a0: definition moved into src/anon/unit_001e8ac8.cpp

u32 pppDrawMatrixLoop(u32 a0, u32 a1, u32 a2, u32 a3) {
    return sceVu0MulMatrix(((u32)(((u32)(*(u32*)&ppp_cur_pobj))) + 80u), (u32)&D_01d9e900, ((u32)(((u32)(*(u32*)&ppp_cur_pobj))) + 16u), a3);
}
}  // namespace n001f0400

// 001f0430 (was src/anon/batch_w2026_nsa.cpp)
namespace n001f0430 {
struct V30 { u8 pad[8]; f32 f8; u8 pad2[8]; f32 f14; };
struct R30 { V30* p; f32 a, b, c, d, e, f; };
// Particle program: sets up the draw-model loop state from its parameters.
/*TARGET 001f0430*/
void ppp_draw_mdl_loop_init(V30* v, R30* r) asm("ppp_draw_mdl_loop_init");
void ppp_draw_mdl_loop_init(V30* v, R30* r) {
    f32 z = 0.0f;
    r->a = v->f8;
    r->d = v->f14;
    r->f = z;
    r->e = z;
    r->c = z;
    r->b = z;
    r->p = v;
}
}  // namespace n001f0430

// 001f0460 (gap, written for the unit)
namespace n001f0460 {
void func_001f0460(u8* o, u8* t) asm("func_001f0460");
void func_001f0460(u8* o, u8* t) { *(s32*)(((PppPObj*)o)->work + ((PppCmd*)t)->offs[2]) = 0; }
}

// 001f0478 (gap, written for the unit)
namespace n001f0478 {
struct S { u8 pad[8]; f32 a; f32 d; u8 p2[4]; f32 c; f32 b; };
void func_001f0478(PppPObj* o, PppCmd* t) asm("func_001f0478");
void func_001f0478(PppPObj* o, PppCmd* t) {
    S* s = (S*)(o->work + t->offs[2]);
    s->a = s->d = s->c = s->b = 0.0f;
}
}

// 001f04a0 (gap, written for the unit)
namespace n001f04a0 {
void func_001f04a0(void) asm("func_001f04a0");
void func_001f04a0(void) {}
}

// 001f04a8 (was src/anon/batch_w94.cpp)
namespace n001f04a8 {
void ppp_draw_mdl_loop_init(u8*, f32*) asm("ppp_draw_mdl_loop_init");
f32 to_2f9a38(f32, f32) asm("to_2f9a38");
// to_2f9a38
extern s32 ppp_stop asm("ppp_stop");
extern u8* ppp_part_mng asm("ppp_part_mng");
extern s32 D_01d9eab4 asm("D_01d9eab4");
// Particle model loop program: sets up the loop state on first use, adds the message's
// speed/acceleration changes when its id matches, then steps two looping values (wrapped
// at 32768) unless paused.
/*TARGET 001f04a8*/
void pppDrawMdlLoop(u8* self, u8* ent, PppCmd* desc) asm("pppDrawMdlLoop");
void pppDrawMdlLoop(u8* self, u8* ent, PppCmd* desc) {
    f32* s = (f32*)(self + (u32)desc->offs[2] + 160);
    if (*(u32*)s == 0) ppp_draw_mdl_loop_init(ent, s);
    if (ppp_stop) return;
    if (((PppMng*)ppp_part_mng)->flags & 0xff0000ff00ULL) return;
    if (*(u32*)ent == (u32)((PppPObj*)self)->id) {
        s[2] += ((PppMdlLoopPrm*)ent)->field_c;
        s[3] += ((PppMdlLoopPrm*)ent)->field_10;
        s[5] += ((PppMdlLoopPrm*)ent)->field_18;
        s[6] += ((PppMdlLoopPrm*)ent)->field_1c;
    }
    if (D_01d9eab4) return;
    s[2] += s[3];
    s[1] += s[2];
    s[5] += s[6];
    s[4] += s[5];
    s[1] = to_2f9a38(s[1], 32768.0f);  // to_2f9a38
    s[4] = to_2f9a38(s[4], 32768.0f);  // to_2f9a38
}
}  // namespace n001f04a8

// 001f0600 (was whole asm, src/anon/batch_w3883.s): model render request. *& stores for w12/w28 keep
// the ppp_cur_pobj/ppp_model_packet_last loads after them (a field store lets sched1 hoist the loads).
namespace n001f0600 {
typedef struct { f32 m[4][4]; } __attribute__((aligned(16))) M1f0600;
typedef struct {
    u32 flags;
    void* p4;
    u16 tex;
    u8 b10;
    u8 pad11;
    s32 w12;
    s32 y;
    s32 x;
    u8 rgba[4];
    s32 w28;
    void* p32;
    void* p36;
    void* p40;
    void* p44;
    M1f0600* mtx;
    s32 p52;
    s32 p56;
    s32 p60;
    s32 w64;
    s32 w68;
    u8 pad72[4];
    u8 b76;
    u8 b77;
    u8 pad78[18];
} Req1f0600;
typedef struct { u32 flags; u8 pad[18]; u16 tex; } Mdl1f0600;
typedef struct { u8 pad0[4]; s32 set; u8 pad1[24]; union { u16 tex; u8 texlo; } t; u8 mode; u8 b35; u8 b36; u8 b37; } Ent1f0600;
typedef struct { u8 pad0[12]; s32* off; } Ctx1f0600;
typedef struct { u8 pad0[16]; u8* sets; } Res1f0600;
typedef struct { u8 pad0[16]; M1f0600 m16; u8 pad1[80 - 80]; u8 m80[64]; s32 p144; s32 p148; } Ovr1f0600;
extern Res1f0600* ppp_data_header asm("ppp_data_header");
extern Ovr1f0600* ppp_cur_pobj asm("ppp_cur_pobj");
extern M1f0600 ppp_view_matrix asm("ppp_view_matrix");
extern u8 D_01d9eac0[] asm("D_01d9eac0");
extern u8 D_01d9e9c0[] asm("D_01d9e9c0");
extern u8 D_01d9e980[] asm("D_01d9e980");
extern s32 ppp_model_packet_last asm("ppp_model_packet_last");
void sceVu0MulMatrix(M1f0600*, M1f0600*, M1f0600*) asm("sceVu0MulMatrix");
s32 ppp_model_make_packet(Mdl1f0600*, Req1f0600*, s32) asm("ppp_model_make_packet");
// Draws a looping particle model: multiplies the matrices and builds the model packet.
void pppDrawMdlLoopDraw(u8* base, Ent1f0600* e, Ctx1f0600* c) asm("pppDrawMdlLoopDraw");
void pppDrawMdlLoopDraw(u8* base, Ent1f0600* e, Ctx1f0600* c)
{
    f32* pos = (f32*)(base + c->off[2] + 160);
    Mdl1f0600* m;
    u8* col;
    Req1f0600 r;
    M1f0600 tmp;
    Ovr1f0600* g;
    if (e->set == 0xffff) return;
    m = (Mdl1f0600*)((PppSet8ac8*)ppp_data_header->sets)[e->set].mdl;
    col = base + c->off[0] + 160;
    r.rgba[0] = col[8];
    r.rgba[1] = col[9];
    r.rgba[3] = col[11];
    r.rgba[2] = col[10];
    if (col[11] == 0) return;
    r.flags = 0;
    if (e->mode & 2) r.flags = 4;
    else if (e->mode & 1) r.flags = 128;
    if ((m->flags & 1) == 0) r.flags |= 8;
    if (!(m->flags & 2)) r.flags |= 16;
    if (e->b35) r.flags |= 0x200;
    if (e->b36) r.flags |= 0x100;
    if (e->b37) {
        r.flags = (r.flags & ~16) | 0x2000;
        r.mtx = &tmp;
        sceVu0MulMatrix(&tmp, &ppp_view_matrix, &ppp_cur_pobj->m16);
    } else {
        r.mtx = 0;
    }
    r.p4 = D_01d9eac0;
    if (e->t.texlo == 255) r.tex = m->tex;
    else r.tex = e->t.tex;
    *&r.w12 = 0;
    r.b10 = 0;
    r.y = (s32)(pos[1] * 65536.0f);
    r.x = (s32)(pos[4] * 65536.0f);
    r.p36 = D_01d9e9c0;
    r.p40 = D_01d9e980;
    *&r.w28 = 0;
    r.w68 = 0;
    g = ppp_cur_pobj;
    r.p32 = g->m80;
    r.p44 = &g->m16;
    r.p52 = ppp_model_packet_last;
    r.p56 = g->p144;
    r.p60 = g->p148;
    r.w64 = 0;
    r.b76 = 0;
    r.b77 = 0;
    ppp_model_packet_last = ppp_model_make_packet(m, &r, ((PppSet8ac8*)ppp_data_header->sets)[e->set].field_20);
}
}  // namespace n001f0600
