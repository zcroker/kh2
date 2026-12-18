/*
 * System overview: particle programs (pppPart.c), part 1.
 * What it does in the game: the small programs that make up a particle effect: running each part
 * and its child particle objects, emitting particles from model vertices or points, building
 * rotation/scale/location matrices in every axis order, and drawing particles as models,
 * semi-transparent models, shapes or matrix-aligned sprites.
 * Main functions: pppRunPart/pppRunPartExec, ppp_mng_exec_and_draw, pppVertexAp/pppVertexApLc/
 * pppVertexApAt/pppVertexAttend, pppPointAp/pppPointRAp, pppMatrixXYZ (and the other five
 * orders), pppMatrixLoc/pppMatrixScl/pppParMatrix, pppChr*SclMatrix,
 * pppDrawMatrix/pppDrawMatrixNoRot/ pppDrawMatrixWood,
 * pppDrawMdlDraw/pppDrawMdlSemiDraw/pppDrawMdlTsDraw, pppDrawShapeDraw, pppDrawVtMime.
 * Connections: the particle manager (unit_001e0cb8.cpp: pppAlloc/pppFree/pppCreatePObject),
 * ppp_model_make_packet (unit_0020f118.cpp), sceVu0 matrix maths; more programs in
 * unit_001ec098.cpp.
 */
// Linked unit 0x001e8ac8-0x001ec098 (pppPart.c: particle programs; one namespace per old matched source, gap
// functions written for the unit). Built as C++ with -G0 -g -fno-strict-aliasing.
#include "../common/types.h"
typedef unsigned int u128 __attribute__((mode(TI)));
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include <stdarg.h>
#include "unit_001e8ac8_ppp.h"

// 001e8ac8 (was src/anon/batch_w76.cpp)
namespace n001e8ac8 {
// 0x001af0c0: definition moved into src/anon/unit_001ada38.cpp
extern char str_ppp_part_assert_fmt[] asm("str_ppp_part_assert_fmt");
extern char str_assert_pdv_nonnull[] asm("str_assert_pdv_nonnull");
extern char str_ppp_part_file_line_fmt[] asm("str_ppp_part_file_line_fmt");
extern char str_ppppart_c[] asm("str_ppppart_c");
void printf(const char*, ...) asm("printf");
// device_vprintf_va
PppPObj* pppCreatePObject(PppMng*, PppEmit*) asm("pppCreatePObject");
static inline void AssertFail(const char* expr, const char* file, u32 line)
{
    printf(str_ppp_part_assert_fmt, expr);  // device_vprintf_va
    printf(str_ppp_part_file_line_fmt, file, line);  // device_vprintf_va
    asm volatile("break");
}
// Starts each particle emitter whose start time has been reached: creates its particle
// object and marks the emitter as started.
/*TARGET 001e8ac8*/
void pppRunPartExec(PppMng* o) asm("pppRunPartExec");
void pppRunPartExec(PppMng* o)
{
    for (s32 i = 0; i < o->n_emit; i++) {
        PppEmit* e = &o->emit[i];
        if (!e) AssertFail(str_assert_pdv_nonnull, str_ppppart_c, 964);
        if (o->time < e->start) continue;
        e->start = 0x7fffffff;
        PppPObj* r = pppCreatePObject(o, e);
        e->obj = (u8*)r;
        r->field_9c = 0;
    }
}
}  // namespace n001e8ac8

// 001e8bb8 (was src/anon/batch_w49.cpp)
namespace n001e8bb8 {
// 00199468: moved to src/anon/unit_001991a8.cpp

struct NoTail { ~NoTail() {} };
// 0x001e7810: definition moved into src/anon/unit_001e0cb8.cpp

void printf(const char*, ...) asm("printf");
/*AMBIG-MULTI*/ // device_vprintf_va
extern "C" char str_ppp_part_assert_fmt[], str_assert_mng_nonnull[], str_ppppart_c[], str_ppp_part_file_line_fmt[];
void ppp_mng_run_pre_exec_handlers(u8*) asm("ppp_mng_run_pre_exec_handlers");
void pppRunPartExec(u8*) asm("pppRunPartExec");
void pppRunPartDraw(u8*) asm("pppRunPartDraw");
static inline void assert1e8bb8(const char* e, const char* f, s32 l) {
    printf(str_ppp_part_assert_fmt, e);  // device_vprintf_va
    printf(str_ppp_part_file_line_fmt, f, l);  // device_vprintf_va
    asm volatile("break");
}
// Runs one particle manager: pre-exec handlers, then exec and draw of its parts.
/*TARGET 001e8bb8*/
void ppp_mng_exec_and_draw(u8* p) asm("ppp_mng_exec_and_draw");
void ppp_mng_exec_and_draw(u8* p) {
    NoTail g;
    if (!p) assert1e8bb8(str_assert_mng_nonnull, str_ppppart_c, 982);
    ppp_mng_run_pre_exec_handlers(p);
    pppRunPartExec(p);
    pppRunPartDraw(p);
}
}  // namespace n001e8bb8

// 001e8c28 (was src/anon/batch_w326.c)
namespace n001e8c28 {
// 0x001e41e0: definition moved into src/anon/unit_001e0cb8.cpp

void printf(const char*, ...) asm("printf");
/*AMBIG-MULTI*/ // device_vprintf_va
extern "C" char str_ppp_part_assert_fmt[], str_assert_mng_nonnull[], str_ppppart_c[], str_ppp_part_file_line_fmt[];
static inline void ryjAssert(const char* e, const char* f, s32 l) {
    printf(str_ppp_part_assert_fmt, e);  // device_vprintf_va
    printf(str_ppp_part_file_line_fmt, f, l);  // device_vprintf_va
    asm volatile("break");
}
void ppp_manager_run_frame(void*, s32) asm("ppp_manager_run_frame");
void ppp_mng_run_handlers_slot24(void*) asm("ppp_mng_run_handlers_slot24");
extern s32 ppp_stop asm("ppp_stop");
extern PppMng* ppp_part_mng asm("ppp_part_mng");
// Runs one frame of a particle effect manager: runs its handlers and, unless paused,
// advances its time. Returns 1 when a non-looping effect reached its end time (or a
// looping one was told to end), else 0.
/*TARGET 001e8c28*/
s32 pppRunPart(PppMng* p, void* b) asm("pppRunPart");
s32 pppRunPart(PppMng* p, void* b) {
    s32 v, nv;
    if (!p) ryjAssert(str_assert_mng_nonnull, str_ppppart_c, 1000);
    ppp_manager_run_frame(p, (s32)b);
    ppp_mng_run_handlers_slot24(p);
    if (ppp_stop != 0 || (ppp_part_mng->flags & 0xff0000ff00ULL)) return 0;
    v = p->time;
    nv = v + 0x1000;
    p->prev_time = v;
    p->time = nv;
    if (p->loop) {
        if (p->loop_end) return p->first == 0;
        if (nv > 0x6fffffff) {
            p->time = 0x70000000;
            p->prev_time = 0x6ffff000;
        }
        return 0;
    }
    return !(nv < p->end_time);
}
}  // namespace n001e8c28

// 001e8d38 (gap, written for the unit)
namespace n001e8d38 {
extern "C" void printf(const char*, ...);
extern "C" char str_ppp_part_assert_fmt[], str_assert_mng_nonnull[], str_ppppart_c[], str_ppp_part_file_line_fmt[];
static inline void ryjAssert(const char* e, const char* f, s32 l) {
    printf(str_ppp_part_assert_fmt, e);
    printf(str_ppp_part_file_line_fmt, f, l);
    asm volatile("break");
}
extern s32 ppp_stop asm("ppp_stop");
extern PppMng* ppp_part_mng asm("ppp_part_mng");
// Advances a particle manager's time by one frame (0x1000). Looping managers clamp the
// time; returns 1 when a non-looping manager has reached its end time (0 while paused).
s32 func_001e8d38(PppMng* p) asm("func_001e8d38");
s32 func_001e8d38(PppMng* p) {
    s32 v, nv;
    if (!p) ryjAssert(str_assert_mng_nonnull, str_ppppart_c, 1030);
    if (ppp_stop != 0 || (ppp_part_mng->flags & 0xff0000ff00ULL)) return 0;
    v = p->time;
    nv = v + 0x1000;
    p->prev_time = v;
    p->time = nv;
    if (p->loop) {
        if (p->loop_end) return p->first == 0;
        if (nv > 0x6fffffff) {
            p->time = 0x70000000;
            p->prev_time = 0x6ffff000;
        }
        return 0;
    }
    return !(nv < p->end_time);
}
}  // namespace n001e8d38

// 001e8e28 (was src/anon/batch_w1893_nsa.cpp)
namespace n001e8e28 {
struct O1893;
struct E1893;
typedef void (*Fn1893)(O1893*, u8*, E1893*);
struct H1893 { u32 x0; Fn1893 fn; };
struct E1893 { H1893* h; u16 off; u16 pad; u32 x8, xc; };
struct Hd1893 { u8 pad[0x20]; s32 x20; u16 x24; s16 n; E1893 e[1]; };
struct O1893 { u32 x0, x4; Hd1893** x8; s32 xc; };
struct G1893 { u8 pad[0xa8]; u64 xa8; };
extern Fn1893 D_00354bb0[] asm("D_00354bb0");
extern O1893* ppp_cur_pobj asm("ppp_cur_pobj");
extern G1893* ppp_part_mng asm("ppp_part_mng");
extern s32 ppp_stop asm("ppp_stop");
static inline s32 inL_w1893(Fn1893 f) {
    Fn1893* p = D_00354bb0;
    s32 r = 0;
    for (; *p != 0; p++) {
        if (f == *p) { r = 1; break; }
    }
    return r;
}
// Runs the program handlers of a particle object for this frame (updating each handler's
// work pointer) and advances its time unless paused.
/*TARGET 001e8e28*/
void ppp_pobj_run_handlers_and_tick(void* a, O1893* o) asm("ppp_pobj_run_handlers_and_tick");
void ppp_pobj_run_handlers_and_tick(void* a, O1893* o) {
    Hd1893* hd = *o->x8;
    u8** s = (u8**)((u8*)o + hd->x20);
    ppp_cur_pobj = o;
    for (s32 i = 0; i < hd->n; i++) {
        E1893* e = &hd->e[i];
        H1893* h = e->h;
        if (h != 0) {
            u8* p = *s;
            if (*(s32*)(p + e->off) == o->xc) { p += e->off; *s = p; }
            s++;
            Fn1893 f = h->fn;
            if (f != 0 && !inL_w1893(f)) f(o, p, e);
        }
    }
    if (ppp_stop == 0 && (ppp_part_mng->xa8 & 0xff0000ff00ULL) == 0) {
        o->xc += 0x1000;
        if (o->xc > 0x6fffffff) o->xc = 0x6ffff000;
    }
}
}  // namespace n001e8e28

// 001e8f98 (gap, written for the unit)
namespace n001e8f98 {
void func_001e8f98(void) asm("func_001e8f98");
void func_001e8f98(void) {}
}  // namespace n001e8f98

// 001e8fa0 (gap, written for the unit)
namespace n001e8fa0 {
void func_001e8fa0(void) asm("func_001e8fa0");
void func_001e8fa0(void) {}
}  // namespace n001e8fa0

// 001e8fa8 (gap, written for the unit)
namespace n001e8fa8 {
void func_001e8fa8(void) asm("func_001e8fa8");
void func_001e8fa8(void) {}
}  // namespace n001e8fa8

// 001e8fb0 (gap, written for the unit)
namespace n001e8fb0 {
void func_001e8fb0(void) asm("func_001e8fb0");
void func_001e8fb0(void) {}
}  // namespace n001e8fb0

// 001e8fb8 (gap, written for the unit)
namespace n001e8fb8 {
void func_001e8fb8(void) asm("func_001e8fb8");
void func_001e8fb8(void) {}
}  // namespace n001e8fb8

// 001e8fc0 (gap, written for the unit)
namespace n001e8fc0 {
void func_001e8fc0(void) asm("func_001e8fc0");
void func_001e8fc0(void) {}
}  // namespace n001e8fc0

// 001e8fc8 (gap, written for the unit)
namespace n001e8fc8 {
void func_001e8fc8(void) asm("func_001e8fc8");
void func_001e8fc8(void) {}
}  // namespace n001e8fc8

// 001e8fd0 (gap, written for the unit)
namespace n001e8fd0 {
void func_001e8fd0(void) asm("func_001e8fd0");
void func_001e8fd0(void) {}
}  // namespace n001e8fd0

// 001e8fd8 (gap, written for the unit)
namespace n001e8fd8 {
void func_001e8fd8(void) asm("func_001e8fd8");
void func_001e8fd8(void) {}
}  // namespace n001e8fd8

// 001e8fe0 (was src/anon/auto80_199_queue.cpp)
namespace n001e8fe0 {
/*TARGET 001e8fe0*/
// 0x001e74d8: definition moved into src/anon/unit_001e0cb8.cpp

void pppGetRotMatrixXYZ(u32 a0, u32 a1) asm("_Z18pppGetRotMatrixXYZjj");
// 0x001e74d8: definition moved into src/anon/unit_001e0cb8.cpp

void pppGetRotMatrixXYZ(u32 a0, u32 a1) {
    u32* s0 = (u32*)a1;
    B64_001e8fe0 b0;
    B64_001e8fe0 b1;
    B64_001e8fe0 b2;
    B64_001e8fe0 b3;

    ppp_rot_matrix_z(&b0, s0[2]);  // table_float_pair_lookup
    ppp_rot_matrix_y(&b1, s0[1]);  // table_float_pair_lookup_b
    sceVu0MulMatrix((u32)&b2, (u32)&b0, (u32)&b1);
    ppp_rot_matrix_x(&b3, s0[0]);  // table_float_pair_lookup_c
    sceVu0MulMatrix(a0, (u32)&b2, (u32)&b3);
}
}  // namespace n001e8fe0

// 001e9078 (was src/anon/batch_w55.cpp)
namespace n001e9078 {
typedef void (*CbW55)(PppPObj*, u32);
extern u32 ppp_draw_hook_table asm("ppp_draw_hook_table");
/*TARGET 001e9078*/
// 0x001d2690: definition moved into src/anon/unit_001d14e0.cpp

// 001d34d0: moved to src/anon/unit_001d30b0.cpp

void pppDrawHookDraw(PppPObj* a, PppPrmHdr8ac8* b, PppCmd* c) asm("pppDrawHookDraw");
// 0x001d2690: definition moved into src/anon/unit_001d14e0.cpp

// 001d34d0: moved to src/anon/unit_001d30b0.cpp

void pppDrawHookDraw(PppPObj* a, PppPrmHdr8ac8* b, PppCmd* c) {
    *(u32*)(a->work + *c->offs) = b->field_4;
    CbW55* t = (CbW55*)ppp_draw_hook_table;
    if (!t) return;
    CbW55 f = t[a->data[14]];
    if (f) f(a, b->field_4);
}
}  // namespace n001e9078

// 001e90d8 (gap, written for the unit)
// shared by the functions below (was copied into each namespace)
struct PMng;
struct PObj;
struct PDesc;
struct V;
struct Slot;
struct Sys;
struct Sys2;
struct Arg1;
struct Arg2;
struct Col;
struct PMng { u8 pad[0xa8]; u64 f0 : 8; u64 f1 : 8; u64 f2 : 16; u64 f4 : 8; u64 f5 : 24; };
struct PObj { u32 p0, p4, p8; s32 id; };
struct PDesc { u32 p0, p4, p8; s32* off; };
struct V { f32 x; f32 y; f32 z; };
struct Slot { u8 pad[28]; u32* h; s32 w32; };
struct Sys { u8 pad[16]; Slot* slots; };
struct Sys2 { u8 pad[16]; u8 a16[64]; u8 a80[64]; s32 w144; s32 w148; };
struct Arg1 { s32 w0; s32 idx; };
struct Arg2 { u8 pad[12]; s32* off; };
struct Col { u8 pad[8]; u8 r, g, b, a; };

namespace n001e90d8 {
extern "C" s32 ppp_stop;
extern "C" PMng* ppp_part_mng;
struct PP { u8 pad[160]; V v; };
struct M { s32 id; V d; };
// Particle program: adds the change passed in for this part to its vector; skipped while
// effects are paused.
void func_001e90d8(PObj* o, M* m, PDesc* d) asm("func_001e90d8");
void func_001e90d8(PObj* o, M* m, PDesc* d)
{
    if (ppp_stop == 0 && ppp_part_mng->f1 == 0 && ppp_part_mng->f4 == 0) {
        if (m->id == o->id) {
            V* v = &((PP*)((u8*)o + d->off[0]))->v;
            v->x += m->d.x; v->y += m->d.y; v->z += m->d.z;
        }
    }
}
}  // namespace n001e90d8

// 001e9160 (gap, written for the unit)
namespace n001e9160 {
struct PP { u8 pad[160]; V v; };
void func_001e9160(u8* o, PDesc* d) asm("func_001e9160");
void func_001e9160(u8* o, PDesc* d) { V* v = &((PP*)(o + d->off[0]))->v; v->x = v->y = v->z = 0.0f; }
}  // namespace n001e9160

// 001e9188 (gap, written for the unit)
namespace n001e9188 {
extern "C" s32 ppp_stop;
extern "C" PMng* ppp_part_mng;
struct PP { u8 pad[160]; V v; };
struct M { s32 id; V d; };
// Particle program: adds the velocity (plus the change passed in for this part) to the
// position; skipped while effects are paused.
void func_001e9188(PObj* o, M* m, PDesc* d) asm("func_001e9188");
void func_001e9188(PObj* o, M* m, PDesc* d)
{
    V* p = &((PP*)((u8*)o + d->off[0]))->v;
    V* v = &((PP*)((u8*)o + d->off[1]))->v;
    if (ppp_stop == 0 && ppp_part_mng->f1 == 0 && ppp_part_mng->f4 == 0) {
        if (m->id == o->id) { v->x += m->d.x; v->y += m->d.y; v->z += m->d.z; }
        p->x += v->x; p->y += v->y; p->z += v->z;
    }
}
}  // namespace n001e9188

// 001e9250 (gap, written for the unit)
namespace n001e9250 {
struct PP { u8 pad[160]; V v; };
void func_001e9250(u8* o, PDesc* d) asm("func_001e9250");
void func_001e9250(u8* o, PDesc* d) { V* v = &((PP*)(o + d->off[1]))->v; v->x = v->y = v->z = 0.0f; }
}  // namespace n001e9250

// 001e9278 (gap, written for the unit)
namespace n001e9278 {
extern "C" s32 ppp_stop;
extern "C" PMng* ppp_part_mng;
struct PP { u8 pad[160]; V v; };
struct M { s32 id; V d; };
// Particle program: adds the velocity (plus the change passed in for this part) to the
// position; skipped while effects are paused.
void func_001e9278(PObj* o, M* m, PDesc* d) asm("func_001e9278");
void func_001e9278(PObj* o, M* m, PDesc* d)
{
    V* p = &((PP*)((u8*)o + d->off[0]))->v;
    V* v = &((PP*)((u8*)o + d->off[1]))->v;
    if (ppp_stop == 0 && ppp_part_mng->f1 == 0 && ppp_part_mng->f4 == 0) {
        if (m->id == o->id) { v->x += m->d.x; v->y += m->d.y; v->z += m->d.z; }
        p->x += v->x; p->y += v->y; p->z += v->z;
    }
}
}  // namespace n001e9278

// 001e9340 (gap, written for the unit)
namespace n001e9340 {
struct PP { u8 pad[160]; V v; };
void func_001e9340(u8* o, PDesc* d) asm("func_001e9340");
void func_001e9340(u8* o, PDesc* d) { V* v = &((PP*)(o + d->off[1]))->v; v->x = v->y = v->z = 0.0f; }
}  // namespace n001e9340

// 001e9368 (gap, written for the unit)
namespace n001e9368 {
extern "C" s32 ppp_stop;
extern "C" PMng* ppp_part_mng;
struct V { s32 x; s32 y; s32 z; };
struct PP { u8 pad[160]; V v; };
struct M { s32 id; V d; };
// Particle program: adds the change passed in for this part to its vector; skipped while
// effects are paused.
void func_001e9368(PObj* o, M* m, PDesc* d) asm("func_001e9368");
void func_001e9368(PObj* o, M* m, PDesc* d)
{
    if (ppp_stop == 0 && ppp_part_mng->f1 == 0 && ppp_part_mng->f4 == 0) {
        if (m->id == o->id) {
            V* v = &((PP*)((u8*)o + d->off[0]))->v;
            v->x += m->d.x; v->y += m->d.y; v->z += m->d.z;
        }
    }
}
}  // namespace n001e9368

// 001e93f0 (gap, written for the unit)
namespace n001e93f0 {
struct V { s32 x; s32 y; s32 z; };
struct PP { u8 pad[160]; V v; };
void func_001e93f0(u8* o, PDesc* d) asm("func_001e93f0");
void func_001e93f0(u8* o, PDesc* d) { V* v = &((PP*)(o + d->off[0]))->v; v->x = v->y = v->z = 0; }
}  // namespace n001e93f0

// 001e9410 (gap, written for the unit)
namespace n001e9410 {
extern "C" s32 ppp_stop;
extern "C" PMng* ppp_part_mng;
struct V { s32 x; s32 y; s32 z; };
struct PP { u8 pad[160]; V v; };
struct M { s32 id; V d; };
// Particle program: adds the velocity (plus the change passed in for this part) to the
// position; skipped while effects are paused.
void func_001e9410(PObj* o, M* m, PDesc* d) asm("func_001e9410");
void func_001e9410(PObj* o, M* m, PDesc* d)
{
    V* p = &((PP*)((u8*)o + d->off[0]))->v;
    V* v = &((PP*)((u8*)o + d->off[1]))->v;
    if (ppp_stop == 0 && ppp_part_mng->f1 == 0 && ppp_part_mng->f4 == 0) {
        if (m->id == o->id) { v->x += m->d.x; v->y += m->d.y; v->z += m->d.z; }
        p->x += v->x; p->y += v->y; p->z += v->z;
    }
}
}  // namespace n001e9410

// 001e94d8 (gap, written for the unit)
namespace n001e94d8 {
struct V { s32 x; s32 y; s32 z; };
struct PP { u8 pad[160]; V v; };
void func_001e94d8(u8* o, PDesc* d) asm("func_001e94d8");
void func_001e94d8(u8* o, PDesc* d) { V* v = &((PP*)(o + d->off[1]))->v; v->x = v->y = v->z = 0; }
}  // namespace n001e94d8

// 001e94f8 (gap, written for the unit)
namespace n001e94f8 {
extern "C" s32 ppp_stop;
extern "C" PMng* ppp_part_mng;
struct V { s32 x; s32 y; s32 z; };
struct PP { u8 pad[160]; V v; };
struct M { s32 id; V d; };
// Particle program: adds the velocity (plus the change passed in for this part) to the
// position; skipped while effects are paused.
void func_001e94f8(PObj* o, M* m, PDesc* d) asm("func_001e94f8");
void func_001e94f8(PObj* o, M* m, PDesc* d)
{
    V* p = &((PP*)((u8*)o + d->off[0]))->v;
    V* v = &((PP*)((u8*)o + d->off[1]))->v;
    if (ppp_stop == 0 && ppp_part_mng->f1 == 0 && ppp_part_mng->f4 == 0) {
        if (m->id == o->id) { v->x += m->d.x; v->y += m->d.y; v->z += m->d.z; }
        p->x += v->x; p->y += v->y; p->z += v->z;
    }
}
}  // namespace n001e94f8

// 001e95c0 (gap, written for the unit)
namespace n001e95c0 {
struct V { s32 x; s32 y; s32 z; };
struct PP { u8 pad[160]; V v; };
void func_001e95c0(u8* o, PDesc* d) asm("func_001e95c0");
void func_001e95c0(u8* o, PDesc* d) { V* v = &((PP*)(o + d->off[1]))->v; v->x = v->y = v->z = 0; }
}  // namespace n001e95c0

// 001e95e0 (gap, written for the unit)
namespace n001e95e0 {
extern "C" s32 ppp_stop;
extern "C" PMng* ppp_part_mng;
struct PP { u8 pad[160]; V v; };
struct M { s32 id; V d; };
// Particle program: adds the change passed in for this part to its vector; skipped while
// effects are paused.
void func_001e95e0(PObj* o, M* m, PDesc* d) asm("func_001e95e0");
void func_001e95e0(PObj* o, M* m, PDesc* d)
{
    if (ppp_stop == 0 && ppp_part_mng->f1 == 0 && ppp_part_mng->f4 == 0) {
        if (m->id == o->id) {
            V* v = &((PP*)((u8*)o + d->off[0]))->v;
            v->x += m->d.x; v->y += m->d.y; v->z += m->d.z;
        }
    }
}
}  // namespace n001e95e0

// 001e9668 (gap, written for the unit)
namespace n001e9668 {
struct PP { u8 pad[160]; V v; };
void func_001e9668(u8* o, PDesc* d) asm("func_001e9668");
void func_001e9668(u8* o, PDesc* d) { V* v = &((PP*)(o + d->off[0]))->v; v->x = v->y = v->z = 0.0f; }
}  // namespace n001e9668

// 001e9690 (gap, written for the unit)
namespace n001e9690 {
extern "C" s32 ppp_stop;
extern "C" PMng* ppp_part_mng;
struct PP { u8 pad[160]; V v; };
struct M { s32 id; V d; };
// Particle program: adds the velocity (plus the change passed in for this part) to the
// position; skipped while effects are paused.
void func_001e9690(PObj* o, M* m, PDesc* d) asm("func_001e9690");
void func_001e9690(PObj* o, M* m, PDesc* d)
{
    V* p = &((PP*)((u8*)o + d->off[0]))->v;
    V* v = &((PP*)((u8*)o + d->off[1]))->v;
    if (ppp_stop == 0 && ppp_part_mng->f1 == 0 && ppp_part_mng->f4 == 0) {
        if (m->id == o->id) { v->x += m->d.x; v->y += m->d.y; v->z += m->d.z; }
        p->x += v->x; p->y += v->y; p->z += v->z;
    }
}
}  // namespace n001e9690

// 001e9758 (gap, written for the unit)
namespace n001e9758 {
struct PP { u8 pad[160]; V v; };
void func_001e9758(u8* o, PDesc* d) asm("func_001e9758");
void func_001e9758(u8* o, PDesc* d) { V* v = &((PP*)(o + d->off[1]))->v; v->x = v->y = v->z = 0.0f; }
}  // namespace n001e9758

// 001e9780 (gap, written for the unit)
namespace n001e9780 {
extern "C" s32 ppp_stop;
extern "C" PMng* ppp_part_mng;
struct PP { u8 pad[160]; V v; };
struct M { s32 id; V d; };
// Particle program: adds the velocity (plus the change passed in for this part) to the
// position; skipped while effects are paused.
void func_001e9780(PObj* o, M* m, PDesc* d) asm("func_001e9780");
void func_001e9780(PObj* o, M* m, PDesc* d)
{
    V* p = &((PP*)((u8*)o + d->off[0]))->v;
    V* v = &((PP*)((u8*)o + d->off[1]))->v;
    if (ppp_stop == 0 && ppp_part_mng->f1 == 0 && ppp_part_mng->f4 == 0) {
        if (m->id == o->id) { v->x += m->d.x; v->y += m->d.y; v->z += m->d.z; }
        p->x += v->x; p->y += v->y; p->z += v->z;
    }
}
}  // namespace n001e9780

// 001e9848 (gap, written for the unit)
namespace n001e9848 {
struct PP { u8 pad[160]; V v; };
void func_001e9848(u8* o, PDesc* d) asm("func_001e9848");
void func_001e9848(u8* o, PDesc* d) { V* v = &((PP*)(o + d->off[1]))->v; v->x = v->y = v->z = 0.0f; }
}  // namespace n001e9848

// 001e9870 (gap, written for the unit)
namespace n001e9870 {
struct PMng { u8 pad[48]; u8 col[16]; u8 pad2[0xa8 - 64]; u64 f0 : 8; u64 f1 : 8; u64 f2 : 16; u64 f4 : 8; u64 f5 : 24; };
extern "C" s32 ppp_stop;
extern "C" PMng* ppp_part_mng;
extern "C" s32 D_00352c38;
struct C4 { u16 x, y, z, w; };
struct V { C4 c; u8 r, g, b, a; };
struct PP { u8 pad[160]; V v; };
struct M { s32 id; C4 d; };
// Particle colour step: adds the colour delta from the message if its id matches, then
// converts the 16-bit colour to bytes scaled by the manager colour; in greyscale mode
// the colour becomes grey.
void func_001e9870(PObj* o, M* m, PDesc* d) asm("func_001e9870");
void func_001e9870(PObj* o, M* m, PDesc* d)
{
    V* v = &((PP*)((u8*)o + d->off[0]))->v;
    if (ppp_stop == 0 && ppp_part_mng->f1 == 0 && ppp_part_mng->f4 == 0) {
        if (m->id == o->id) { v->c.x += m->d.x; v->c.y += m->d.y; v->c.z += m->d.z; v->c.w += m->d.w; }
    }
    f32 lim = 32767.0f;
    // u16 colour * manager colour scale, clamped to I, >> 7, packed to bytes (VU0 macro code)
    asm volatile(
        "lw $2, 4(%0)\n\tpextlw $2, $2, $0\n\tlw $3, 0(%0)\n\tor $2, $2, $3\n\tpextlh $2, $0, $2\n\tqmtc2 $2, $vf1\n"
        "\tlw $2, %2\n\tvitof0.xyzw $vf1, $vf1\n\tlqc2 $vf2, 0(%1)\n\tvmul.xyzw $vf1, $vf1, $vf2\n\tctc2 $2, $vi21\n"
        "\tvminii.xyzw $vf1, $vf1, I\n\tvftoi0.xyzw $vf1, $vf1\n\tqmfc2 $2, $vf1\n\tpsrlw $2, $2, 7\n\tppach $2, $0, $2\n"
        "\tppacb $2, $0, $2\n\tsw $2, 8(%0)"
        : : "r"(v), "r"(ppp_part_mng->col), "m"(lim) : "$2", "$3", "memory");
    if (D_00352c38) {
        s32 g = (s32)(v->r * 0.3f + v->g * 0.59f + v->b * 0.11f);
        v->r = v->g = v->b = g;
    }
}
}  // namespace n001e9870

// 001e99f0 (gap, written for the unit)
namespace n001e99f0 {
struct V { u16 x; u16 y; u16 z; u16 w; };
struct PP { u8 pad[160]; V v; };
void func_001e99f0(u8* o, PDesc* d) asm("func_001e99f0");
void func_001e99f0(u8* o, PDesc* d) { V* v = &((PP*)(o + d->off[0]))->v; v->x = v->y = v->z = v->w = 0; }
}  // namespace n001e99f0

// 001e9a18 (gap, written for the unit)
namespace n001e9a18 {
extern "C" s32 ppp_stop;
extern "C" PMng* ppp_part_mng;
struct V { u16 x; u16 y; u16 z; u16 w; };
struct PP { u8 pad[160]; V v; };
struct M { s32 id; V d; };
// Particle program: adds the velocity (plus the change passed in for this part) to the
// position; skipped while effects are paused.
void func_001e9a18(PObj* o, M* m, PDesc* d) asm("func_001e9a18");
void func_001e9a18(PObj* o, M* m, PDesc* d)
{
    V* p = &((PP*)((u8*)o + d->off[0]))->v;
    V* v = &((PP*)((u8*)o + d->off[1]))->v;
    if (ppp_stop == 0 && ppp_part_mng->f1 == 0 && ppp_part_mng->f4 == 0) {
        if (m->id == o->id) { v->x += m->d.x; v->y += m->d.y; v->z += m->d.z; v->w += m->d.w; }
        p->x += v->x; p->y += v->y; p->z += v->z; p->w += v->w;
    }
}
}  // namespace n001e9a18

// 001e9af8 (gap, written for the unit)
namespace n001e9af8 {
struct V { u16 x; u16 y; u16 z; u16 w; };
struct PP { u8 pad[160]; V v; };
void func_001e9af8(u8* o, PDesc* d) asm("func_001e9af8");
void func_001e9af8(u8* o, PDesc* d) { V* v = &((PP*)(o + d->off[1]))->v; v->x = v->y = v->z = v->w = 0; }
}  // namespace n001e9af8

// 001e9b20 (gap, written for the unit)
namespace n001e9b20 {
extern "C" s32 ppp_stop;
extern "C" PMng* ppp_part_mng;
struct V { u16 x; u16 y; u16 z; u16 w; };
struct PP { u8 pad[160]; V v; };
struct M { s32 id; V d; };
// Particle program: adds the velocity (plus the change passed in for this part) to the
// position; skipped while effects are paused.
void func_001e9b20(PObj* o, M* m, PDesc* d) asm("func_001e9b20");
void func_001e9b20(PObj* o, M* m, PDesc* d)
{
    V* p = &((PP*)((u8*)o + d->off[0]))->v;
    V* v = &((PP*)((u8*)o + d->off[1]))->v;
    if (ppp_stop == 0 && ppp_part_mng->f1 == 0 && ppp_part_mng->f4 == 0) {
        if (m->id == o->id) { v->x += m->d.x; v->y += m->d.y; v->z += m->d.z; v->w += m->d.w; }
        p->x += v->x; p->y += v->y; p->z += v->z; p->w += v->w;
    }
}
}  // namespace n001e9b20

// 001e9c00 (gap, written for the unit)
namespace n001e9c00 {
struct V { u16 x; u16 y; u16 z; u16 w; };
struct PP { u8 pad[160]; V v; };
void func_001e9c00(u8* o, PDesc* d) asm("func_001e9c00");
void func_001e9c00(u8* o, PDesc* d) { V* v = &((PP*)(o + d->off[1]))->v; v->x = v->y = v->z = v->w = 0; }
}  // namespace n001e9c00

// 001e9c28 (was src/anon/batch_w79.cpp)
namespace n001e9c28 {
struct K36 { s16 h0; u8 pad[18]; s16* f20; u8 pad24[12]; };
struct KE { s16 h0; s16 h2; u16* f4; };
struct KG { u8 pad[16]; struct K36* f16; u8 pad20[4]; struct KE* f24; };
extern struct KG* ppp_data_header asm("ppp_data_header");
union FH { f32 f; s16 h; };
void sceVu0ApplyMatrix(union FH*, void*, union FH*) asm("sceVu0ApplyMatrix");
/*TARGET 001e9c28*/
// 001b0798: moved to src/yasui/libys/lookat.cpp

void pppVertexAttend(PppPObj* base, PppPrmVtx8ac8* a1, PppCmd* a2) asm("pppVertexAttend");
// 001b0798: moved to src/yasui/libys/lookat.cpp

void pppVertexAttend(PppPObj* base, PppPrmVtx8ac8* a1, PppCmd* a2) {
    union FH v[4];
    s32 k = a1->vtx;
    if (k >= 0) {
        s32* offs = a2->offs;
        u8* src = base->work + offs[0];
        u8* dst = base->work + offs[1];
        struct KE* e = &ppp_data_header->f24[k];
        s16* p = ppp_data_header->f16[e->h0].f20 + e->f4[*(u16*)src] * 3;
        volatile f32* d = (f32*)dst;
        v[0].f = p[0];
        v[1].f = p[1];
        v[2].f = p[2];
        v[3].f = 1.0f;
        sceVu0ApplyMatrix(v, base->owner_obj->mtx, v);
        d[0] = *(f32*)&v[0].f;
        {
            f32 z = *(volatile f32*)&v[2].f;
            f32 y = *(volatile f32*)&v[1].f;
            d[2] = z;
            d[1] = y;
        }
    }
}
}  // namespace n001e9c28

// 001e9d30 (gap, written for the unit)
namespace n001e9d30 {
struct V { u16 x, y; };
struct PP { u8 pad[160]; V v; };
void func_001e9d30(u8* o, PDesc* d) asm("func_001e9d30");
void func_001e9d30(u8* o, PDesc* d) { V* v = &((PP*)(o + d->off[0]))->v; v->x = 0; v->y = 0; }
}  // namespace n001e9d30

// 001e9d48 (was src/anon/batch_w1815_nsa.cpp)
namespace n001e9d48 {
// 001788b8: moved to src/yasui/libys/player.cpp

struct V4e9 { f32 x, y, z, w; };
struct V3e9 { f32 x, y, z; };
struct Oe9 { u8 p0[0x80]; u8* f80; };
struct Re9 { u32 a; s32 f4; };
struct Ae9 { u8 p0[0xc]; s32 idx; s32 f10; };
extern Oe9* ppp_part_mng asm("ppp_part_mng");
extern PppPObj* ppp_cur_pobj asm("ppp_cur_pobj");
Re9* pppCreatePObject(Oe9*, void*) asm("pppCreatePObject");
void sceVu0ApplyMatrix(V4e9*, void*, V4e9*) asm("sceVu0ApplyMatrix");
// Effect program "apea": creates a new particle part from the given part index and
// places it at the point `a2` turned by the current part's matrix.
/*TARGET 001e9d48*/
void apea(s32 a0, Ae9* a1, s16* a2) asm("apea");
void apea(s32 a0, Ae9* a1, s16* a2) {
    if (a1->idx != -1) {
        Re9* r = 0;
        Oe9* o = ppp_part_mng;
        void* p = o->f80 + a1->idx * 16;
        if (p) {
            r = pppCreatePObject(o, p);
            r->f4 = a0;
        }
        V4e9 v;
        v.x = a2[0]; v.y = a2[1]; v.z = a2[2]; v.w = 1.0f;
        sceVu0ApplyMatrix(&v, (u8*)ppp_cur_pobj->mtx[0], &v);
        V3e9* d = (V3e9*)(((PppPObj*)r)->work + a1->f10);
        d->x = v.x; d->y = v.y; d->z = v.z;
    }
}
}  // namespace n001e9d48

// 001e9e48 (was src/anon/batch_w2505_nsa.c)
namespace n001e9e48 {
typedef struct { s16 a, b, c; } EmitPt1e9e48;
typedef struct { s16 set; s16 count; u16* idx; } EmitTbl1e9e48;
typedef struct { u8 pad0[16]; PppSet8ac8* sets; u8 pad1[4]; EmitTbl1e9e48* tbls; } EmitRes1e9e48;
typedef struct { u8 pad0[144]; EmitPt1e9e48* pts; } EmitOvr1e9e48;
typedef struct { u8 pad0[4]; s16 tbl; u8 num; u8 wait; u8 mode; } Emit1e9e48;
typedef struct { u16 cur; u16 wait; } EmitSt1e9e48;
typedef struct { u8 pad0[12]; s32* off; } EmitCtx1e9e48;
typedef struct { u8 pad0[168]; u64 b168 : 8, stopA : 8, b170 : 8, dead : 8, stopB : 8, b173 : 24; } Part1e9e48;
extern s32 ppp_stop asm("ppp_stop");
extern Part1e9e48* ppp_part_mng asm("ppp_part_mng");
extern s32 D_01d9eab4 asm("D_01d9eab4");
extern EmitRes1e9e48* ppp_data_header asm("ppp_data_header");
extern EmitOvr1e9e48* ppp_cur_pobj asm("ppp_cur_pobj");
void apea(u8*, Emit1e9e48*, EmitPt1e9e48*) asm("apea");
/* VU0 random number in [0,1) (hand-written VU0 macro code) */
static inline f32 rand1e9e48(void)
{
    f32 r;
    asm volatile("addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvitof0.x $vf2, $vf2\n\tvadd.x $vf1, $vf1, $vf2\n\tqmfc2 %0, $vf1"
                 : "=r"(r) : : "$8");
    return r;
}
/*TARGET 001e9e48*/
/* partMng particle emitter: spawn e->num points per tick (sequential or VU0-random pick) */
void pppVertexAp(u8* base, Emit1e9e48* e, EmitCtx1e9e48* c) asm("pppVertexAp");
/* partMng particle emitter: spawn e->num points per tick (sequential or VU0-random pick) */
void pppVertexAp(u8* base, Emit1e9e48* e, EmitCtx1e9e48* c)
{
    EmitSt1e9e48* st = (EmitSt1e9e48*)(((PppPObj*)base)->work + *c->off);
    EmitTbl1e9e48* t;
    EmitPt1e9e48* src;
    EmitPt1e9e48 pt;
    s32 n;
    if (ppp_stop) return;
    if (ppp_part_mng->stopA || ppp_part_mng->stopB) return;
    if (D_01d9eab4) return;
    if (e->tbl < 0) return;
    if (st->wait == 0) {
        t = &ppp_data_header->tbls[e->tbl];
        src = ppp_cur_pobj->pts;
        if (!src) src = (EmitPt1e9e48*)ppp_data_header->sets[t->set].pts;
        n = e->num;
        switch (e->mode) {
        case 0:
            while (n--) {
                if (st->cur >= t->count) st->cur = 0;
                s32 k = t->idx[st->cur++]; pt = src[k];
                apea(base, e, &pt);
            }
            break;
        case 1:
            while (n--) {
                f32 r = rand1e9e48();
                pt = src[t->idx[(s32)(r * (f32)t->count)]];
                apea(base, e, &pt);
            }
            break;
        }
        st->wait = e->wait;
    }
    st->wait--;
}
}  // namespace n001e9e48

// 001ea0d8 (gap, written for the unit)
namespace n001ea0d8 {
void func_001ea0d8(void) asm("func_001ea0d8");
void func_001ea0d8(void) {}
}  // namespace n001ea0d8

// 001ea0e0 (gap, written for the unit)
namespace n001ea0e0 {
void func_001ea0e0(void) asm("func_001ea0e0");
void func_001ea0e0(void) {}
}  // namespace n001ea0e0

// 001ea0e8 (gap, written for the unit)
namespace n001ea0e8 {
struct V { u16 x, y; };
struct PP { u8 pad[160]; V v; };
void func_001ea0e8(u8* o, PDesc* d) asm("func_001ea0e8");
void func_001ea0e8(u8* o, PDesc* d) { V* v = &((PP*)(o + d->off[0]))->v; v->x = 0; v->y = 0; }
}  // namespace n001ea0e8

// 001ea100 (was src/anon/batch_wcx.cpp)
namespace n001ea100 {
extern PppMng* ppp_part_mng asm("ppp_part_mng");
PppPObj* pppCreatePObject(PppMng*, PppEmit*) asm("pppCreatePObject");
union HF { s16 h; f32 f; };
// Effect program that creates a particle from emitter `d->emit` and stores a start
// vector in its work data.
/*TARGET 001ea100*/
void pppVertexApLcCreatePObject(u32 x, PppPrmCreate8ac8* d, HF* v) asm("pppVertexApLcCreatePObject");
void pppVertexApLcCreatePObject(u32 x, PppPrmCreate8ac8* d, HF* v)
{
    s32 k = d->emit;
    if (k == -1) return;
    PppPObj* r = 0;
    PppMng* base = ppp_part_mng;
    PppEmit* a = &base->emit[k];
    if (a) { r = pppCreatePObject(base, a); r->owner = x; }
    f32* q = (f32*)(r->work + d->off);
    q[0] = ((HF*)((s16*)v + 0))->h;
    q[1] = ((HF*)((s16*)v + 1))->h;
    q[2] = ((HF*)((s16*)v + 2))->h;
}
}  // namespace n001ea100

// 001ea1b0 (was src/anon/batch_w2505_nsa.c)
namespace n001ea1b0 {
typedef struct { s16 a, b, c; } EmitPt1e9e48;
typedef struct { s16 set; s16 count; u16* idx; } EmitTbl1e9e48;
typedef struct { u8 pad0[16]; PppSet8ac8* sets; u8 pad1[4]; EmitTbl1e9e48* tbls; } EmitRes1e9e48;
typedef struct { u8 pad0[144]; EmitPt1e9e48* pts; } EmitOvr1e9e48;
typedef struct { u8 pad0[4]; s16 tbl; u8 num; u8 wait; u8 mode; } Emit1e9e48;
typedef struct { u16 cur; u16 wait; } EmitSt1e9e48;
typedef struct { u8 pad0[12]; s32* off; } EmitCtx1e9e48;
typedef struct { u8 pad0[168]; u64 b168 : 8, stopA : 8, b170 : 8, dead : 8, stopB : 8, b173 : 24; } Part1e9e48;
extern s32 ppp_stop asm("ppp_stop");
extern Part1e9e48* ppp_part_mng asm("ppp_part_mng");
extern s32 D_01d9eab4 asm("D_01d9eab4");
extern EmitRes1e9e48* ppp_data_header asm("ppp_data_header");
extern EmitOvr1e9e48* ppp_cur_pobj asm("ppp_cur_pobj");
void pppVertexApLcCreatePObject(u8*, Emit1e9e48*, EmitPt1e9e48*) asm("pppVertexApLcCreatePObject");
/* VU0 random number in [0,1) (hand-written VU0 macro code) */
static inline f32 rand1e9e48(void)
{
    f32 r;
    asm volatile("addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvitof0.x $vf2, $vf2\n\tvadd.x $vf1, $vf1, $vf2\n\tqmfc2 %0, $vf1"
                 : "=r"(r) : : "$8");
    return r;
}
/*TARGET 001ea1b0*/
/* twin of pppVertexAp with a different spawn callee */
void pppVertexApLc(u8* base, Emit1e9e48* e, EmitCtx1e9e48* c) asm("pppVertexApLc");
/* twin of pppVertexAp with a different spawn callee */
void pppVertexApLc(u8* base, Emit1e9e48* e, EmitCtx1e9e48* c)
{
    EmitSt1e9e48* st = (EmitSt1e9e48*)(((PppPObj*)base)->work + *c->off);
    EmitTbl1e9e48* t;
    EmitPt1e9e48* src;
    EmitPt1e9e48 pt;
    s32 n;
    if (ppp_stop) return;
    if (ppp_part_mng->stopA || ppp_part_mng->stopB) return;
    if (D_01d9eab4) return;
    if (e->tbl < 0) return;
    if (st->wait == 0) {
        t = &ppp_data_header->tbls[e->tbl];
        src = ppp_cur_pobj->pts;
        if (!src) src = (EmitPt1e9e48*)ppp_data_header->sets[t->set].pts;
        n = e->num;
        switch (e->mode) {
        case 0:
            while (n--) {
                if (st->cur >= t->count) st->cur = 0;
                s32 k = t->idx[st->cur++]; pt = src[k];
                pppVertexApLcCreatePObject(base, e, &pt);
            }
            break;
        case 1:
            while (n--) {
                f32 r = rand1e9e48();
                pt = src[t->idx[(s32)(r * (f32)t->count)]];
                pppVertexApLcCreatePObject(base, e, &pt);
            }
            break;
        }
        st->wait = e->wait;
    }
    st->wait--;
}
}  // namespace n001ea1b0

// 001ea440 (gap, written for the unit)
namespace n001ea440 {
struct V { u16 x, y; };
struct PP { u8 pad[160]; V v; };
void func_001ea440(u8* o, PDesc* d) asm("func_001ea440");
void func_001ea440(u8* o, PDesc* d) { V* v = &((PP*)(o + d->off[0]))->v; v->x = 0; v->y = 0; }
}  // namespace n001ea440

// 001ea458 (was src/anon/batch_w59.cpp)
namespace n001ea458 {
// 0x001e0de8: definition moved into src/anon/unit_001e0cb8.cpp

// --- 001ea458
extern PppMng* ppp_part_mng asm("ppp_part_mng");
PppPObj* pppCreatePObject(PppMng*, PppEmit*) asm("pppCreatePObject");
// Creates a child particle object from an emitter and stores a 16-bit value in its work
// data.
/*TARGET 001ea458*/
void ppp_create_child_pobject_u16(u32 a, PppPrmCreate8ac8* b, u16 c) asm("ppp_create_child_pobject_u16");
void ppp_create_child_pobject_u16(u32 a, PppPrmCreate8ac8* b, u16 c) {
    if (b->emit == -1) return;
    PppMng* m = ppp_part_mng;
    PppPObj* r = 0;
    PppEmit* e = &m->emit[b->emit];
    if (e) {
        r = pppCreatePObject(m, e);
        r->owner = a;
    }
    *(u16*)(r->work + b->off_u) = c;
}
}  // namespace n001ea458

// 001ea4d8 (was src/anon/batch_w2396.c)
namespace n001ea4d8 {
typedef struct { u8 pad0[0xa8]; u64 flags; } St4d8;
typedef struct { s16 x0; s16 x2; s32 x4; } Ent4d8;
typedef struct { u8 pad0[0x18]; Ent4d8* tbl; } Bank4d8;
typedef struct { u8 pad0[4]; s16 idx; u8 n; u8 reset; u8 mode; } Obj4d8;
typedef struct { u8 pad0[0xc]; s32* ofs; } Arg4d8;
typedef struct { u16 cur; u16 wait; } Cnt4d8;
extern St4d8* ppp_part_mng asm("ppp_part_mng");
extern Bank4d8* ppp_data_header asm("ppp_data_header");
extern s32 ppp_stop asm("ppp_stop");
extern s32 D_01d9eab4 asm("D_01d9eab4");
void ppp_create_child_pobject_u16(s32 a, Obj4d8* o, u16 v) asm("ppp_create_child_pobject_u16");
static __inline__ f32 VRand(void)
{
    f32 u;
    asm volatile("addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvitof0.x $vf2, $vf2\n\tvadd.x $vf1, $vf1, $vf2\n\tqmfc2 %0, $vf1" : "=r"(u) : : "$8");
    return u;
}
// Particle program "VertexApAt": every few frames creates child particles at model
// vertex positions, picking a vertex in order or at random.
/*TARGET 001ea4d8*/
void pppVertexApAt(s32 base, Obj4d8* o, Arg4d8* arg) asm("pppVertexApAt");
void pppVertexApAt(s32 base, Obj4d8* o, Arg4d8* arg)
{
    Cnt4d8* c = (Cnt4d8*)(((PppPObj*)base)->work + *arg->ofs);
    s16 idx;
    if (ppp_stop != 0) return;
    if (ppp_part_mng->flags & 0xff0000ff00ULL) return;
    if (D_01d9eab4 != 0) return;
    idx = o->idx;
    if (idx < 0) return;
    if (c->wait == 0) {
        s32 n = o->n;
        Ent4d8* e = &ppp_data_header->tbl[idx];
        switch (o->mode) {
        case 0:
            while (--n != -1) {
                if (c->cur >= e->x2) c->cur = 0;
                ppp_create_child_pobject_u16(base, o, c->cur++);
            }
            break;
        case 1:
            while (--n != -1) {
                ppp_create_child_pobject_u16(base, o, (u16)(s32)(VRand() * (f32)e->x2));
            }
            break;
        }
        c->wait = o->reset;
    }
    c->wait--;
}
}  // namespace n001ea4d8

// 001ea6c0 (gap, written for the unit)
namespace n001ea6c0 {
extern "C" s32 ppp_stop;
extern "C" PMng* ppp_part_mng;
struct V { f32 x, v, a; };
struct PP { u8 pad[160]; V v; };
struct M { s32 id; s32 pad[2]; f32 x, v, a; };
// Particle program: moves a value by its speed and acceleration, adding the values
// passed in for this part; skipped while effects are paused.
void func_001ea6c0(PObj* o, M* m, PDesc* d) asm("func_001ea6c0");
void func_001ea6c0(PObj* o, M* m, PDesc* d)
{
    V* v = &((PP*)((u8*)o + d->off[0]))->v;
    if (ppp_stop == 0 && ppp_part_mng->f1 == 0 && ppp_part_mng->f4 == 0) {
        v->v += v->a;
        v->x += v->v;
        if (m->id == o->id) { v->x += m->x; v->v += m->v; v->a += m->a; }
    }
}
}  // namespace n001ea6c0

// 001ea758 (was src/anon/batch_w1944_gnsa.cpp)
namespace n001ea758 {
// 001ea758: morph blend of two s16 vertex shapes; -fno-strict-aliasing.
struct W1944SV { s16 x, y, z; };
struct W1944MorphShape { s32 count; u8 pad4[0x10]; W1944SV* verts; u8 pad18[0xc]; };
struct W1944MorphMgr { u8 pad0[0x10]; W1944MorphShape* shapes; };
struct W1944MorphState { f32 t; u8 pad4[8]; W1944SV* buf; };
struct W1944MorphKeys { u32 pad0; s32 from; s32 to; };
struct W1944MorphCtx { u8 pad0[0xc]; s32* offset; };
struct W1944MorphOut { u8 pad0[0x90]; W1944SV* buf; };
extern W1944MorphMgr* ppp_data_header asm("ppp_data_header");
extern W1944MorphOut* ppp_cur_pobj asm("ppp_cur_pobj");
W1944SV* pppAlloc(W1944MorphMgr*, s32) asm("pppAlloc");
// Particle shape morph: blends the vertices of shape `from` toward shape `to` by the
// state's factor into a work buffer (allocated on first use) and uses it for drawing.
/*TARGET 001ea758*/
void pppDrawVtMime(u8* base, W1944MorphKeys* k, W1944MorphCtx* c) asm("pppDrawVtMime");
void pppDrawVtMime(u8* base, W1944MorphKeys* k, W1944MorphCtx* c)
{
    if (k->from == 0xffff && k->to == 0xffff) return;
    W1944MorphState* st = (W1944MorphState*)(((PppPObj*)base)->work + *c->offset);
    W1944SV* va = ppp_data_header->shapes[k->from].verts;
    W1944SV* vb = ppp_data_header->shapes[k->to].verts;
    s32 n = ppp_data_header->shapes[k->from].count;
    if (st->buf == 0) st->buf = pppAlloc(ppp_data_header, n * 6);
    W1944SV* out = st->buf;
    while (n--) {
        out->x = (s16)(s32)((f32)(vb->x - va->x) * st->t + (f32)va->x);
        out->y = (s16)(s32)((f32)(vb->y - va->y) * st->t + (f32)va->y);
        out->z = (s16)(s32)((f32)(vb->z - va->z) * st->t + (f32)va->z);
        va++; vb++; out++;
    }
    ppp_cur_pobj->buf = st->buf;
}
}  // namespace n001ea758

// 001ea8d8 (gap, written for the unit)
namespace n001ea8d8 {
struct V { f32 x, y, z; s32 w; };
struct PP { u8 pad[160]; V v; };
void func_001ea8d8(u8* o, PDesc* d) asm("func_001ea8d8");
void func_001ea8d8(u8* o, PDesc* d) { V* v = &((PP*)(o + d->off[0]))->v; v->x = v->w = v->y = v->z = 0.0f; }
}  // namespace n001ea8d8

// 001ea900 (gap, written for the unit)
namespace n001ea900 {
struct PP { u8 pad[160]; V v; };
void func_001ea900(u8* o, PDesc* d) asm("func_001ea900");
void func_001ea900(u8* o, PDesc* d) { V* v = &((PP*)(o + d->off[0]))->v; v->x = v->y = v->z = 0.0f; }
}  // namespace n001ea900

// 001ea928 (was src/anon/batch_w32.cpp)
namespace n001ea928 {
void pppFree(void*, void*) asm("pppFree");
extern void* ppp_data_header asm("ppp_data_header");
/*TARGET 001ea928*/
// 0x001dc738: definition moved into src/anon/unit_001dbfd8.cpp

void pppVtMimeDes(PppPObj* a, PppCmd* b) asm("pppVtMimeDes");
// 0x001dc738: definition moved into src/anon/unit_001dbfd8.cpp

void pppVtMimeDes(PppPObj* a, PppCmd* b) {
    PppWorkVtMime8ac8* s = (PppWorkVtMime8ac8*)(a->work + *b->offs);
    void* e = s->buf;
    if (e) {
        pppFree(ppp_data_header, e);
        s->buf = 0;
    }
}
}  // namespace n001ea928

// 001ea970 (was src/anon/batch_w247.cpp)
namespace n001ea970 {
union PtrF247 { u8* p; f32 f; PppPObj* o; };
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
// Effect program: builds the part matrix from an X-Y-Z rotation, scales its axes and
// sets its translation.
/*TARGET 001ea970*/
void pppMatrixXYZ(u8* base, u32 unused, PppCmd* desc) asm("pppMatrixXYZ");
void pppMatrixXYZ(u8* base, u32 unused, PppCmd* desc)
{
    u32* d = (u32*)desc->offs;
    u8* p0 = ((PppPObj*)base)->work + d[0];
    u8* p1 = ((PppPObj*)base)->work + d[1];
    u8* p2 = ((PppPObj*)base)->work + d[2];
    f32* t = (f32*)p0;
    f32* s = (f32*)p2;
    pppGetRotMatrixXYZ((u8*)ppp_cur_pobj.o->mtx[0], p1);
    ScaleRow247((u8*)ppp_cur_pobj.o->mtx[0], s[0]);
    ScaleRow247((u8*)ppp_cur_pobj.o->mtx[1], s[1]);
    ScaleRow247((u8*)ppp_cur_pobj.o->mtx[2], s[2]);
    ppp_cur_pobj.o->mtx[3][0] = t[0];
    ppp_cur_pobj.o->mtx[3][1] = t[1];
    ppp_cur_pobj.o->mtx[3][2] = t[2];
}
}  // namespace n001ea970

// 001eaa58 (was src/anon/batch_w248.cpp)
namespace n001eaa58 {
union W248Cam { u8* p; f32 f; PppPObj* o; };
extern W248Cam ppp_cur_pobj asm("ppp_cur_pobj");
void ppp_rot_matrix_xzy(void*, void*) asm("ppp_rot_matrix_xzy");
static inline void W248Scale(void* row, f32 s) {
    asm volatile("qmtc2 %1, $vf9\n\tlqc2 $vf10, 0(%0)\n\tvmulx.xyz $vf10, $vf10, $vf9x\n\tsqc2 $vf10, 0(%0)" : : "r"(row), "r"(s) : "memory");
}
// Effect program that builds the part matrix: X-Z-Y rotation, per-axis scale and
// position.
/*TARGET 001eaa58*/
void pppMatrixXZY(u8* o, u32 a1, PppCmd* x) asm("pppMatrixXZY");
void pppMatrixXZY(u8* o, u32 a1, PppCmd* x) {
    s32* off = x->offs;
    f32* pos = (f32*)(((PppPObj*)o)->work + off[0]);
    f32* rot = (f32*)(((PppPObj*)o)->work + off[1]);
    f32* scl = (f32*)(((PppPObj*)o)->work + off[2]);
    ppp_rot_matrix_xzy((u8*)ppp_cur_pobj.o->mtx[0], rot);
    W248Scale((u8*)ppp_cur_pobj.o->mtx[0], scl[0]);
    W248Scale((u8*)ppp_cur_pobj.o->mtx[1], scl[1]);
    W248Scale((u8*)ppp_cur_pobj.o->mtx[2], scl[2]);
    ppp_cur_pobj.o->mtx[3][0] = pos[0];
    ppp_cur_pobj.o->mtx[3][1] = pos[1];
    ppp_cur_pobj.o->mtx[3][2] = pos[2];
}
}  // namespace n001eaa58

// 001eab40 (was src/anon/batch_w248.cpp)
namespace n001eab40 {
union W248Cam { u8* p; f32 f; PppPObj* o; };
extern W248Cam ppp_cur_pobj asm("ppp_cur_pobj");
void ppp_rot_matrix_yzx(void*, void*) asm("ppp_rot_matrix_yzx");
static inline void W248Scale(void* row, f32 s) {
    asm volatile("qmtc2 %1, $vf9\n\tlqc2 $vf10, 0(%0)\n\tvmulx.xyz $vf10, $vf10, $vf9x\n\tsqc2 $vf10, 0(%0)" : : "r"(row), "r"(s) : "memory");
}
// Effect program that builds the part matrix: Y-Z-X rotation, per-axis scale and
// position.
/*TARGET 001eab40*/
void pppMatrixYZX(u8* o, u32 a1, PppCmd* x) asm("pppMatrixYZX");
void pppMatrixYZX(u8* o, u32 a1, PppCmd* x) {
    s32* off = x->offs;
    f32* pos = (f32*)(((PppPObj*)o)->work + off[0]);
    f32* rot = (f32*)(((PppPObj*)o)->work + off[1]);
    f32* scl = (f32*)(((PppPObj*)o)->work + off[2]);
    ppp_rot_matrix_yzx((u8*)ppp_cur_pobj.o->mtx[0], rot);
    W248Scale((u8*)ppp_cur_pobj.o->mtx[0], scl[0]);
    W248Scale((u8*)ppp_cur_pobj.o->mtx[1], scl[1]);
    W248Scale((u8*)ppp_cur_pobj.o->mtx[2], scl[2]);
    ppp_cur_pobj.o->mtx[3][0] = pos[0];
    ppp_cur_pobj.o->mtx[3][1] = pos[1];
    ppp_cur_pobj.o->mtx[3][2] = pos[2];
}
}  // namespace n001eab40

// 001eac28 (was src/anon/batch_w247.cpp)
namespace n001eac28 {
union PtrF247 { u8* p; f32 f; PppPObj* o; };
extern PtrF247 ppp_cur_pobj asm("ppp_cur_pobj");
void ppp_rot_matrix_yxz(u8*, u8*) asm("ppp_rot_matrix_yxz");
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
// Effect program: builds the part matrix from a Y-X-Z rotation, scales its axes and sets
// its translation.
/*TARGET 001eac28*/
void pppMatrixYXZ(u8* base, u32 unused, PppCmd* desc) asm("pppMatrixYXZ");
void pppMatrixYXZ(u8* base, u32 unused, PppCmd* desc)
{
    u32* d = (u32*)desc->offs;
    u8* p0 = ((PppPObj*)base)->work + d[0];
    u8* p1 = ((PppPObj*)base)->work + d[1];
    u8* p2 = ((PppPObj*)base)->work + d[2];
    f32* t = (f32*)p0;
    f32* s = (f32*)p2;
    ppp_rot_matrix_yxz((u8*)ppp_cur_pobj.o->mtx[0], p1);
    ScaleRow247((u8*)ppp_cur_pobj.o->mtx[0], s[0]);
    ScaleRow247((u8*)ppp_cur_pobj.o->mtx[1], s[1]);
    ScaleRow247((u8*)ppp_cur_pobj.o->mtx[2], s[2]);
    ppp_cur_pobj.o->mtx[3][0] = t[0];
    ppp_cur_pobj.o->mtx[3][1] = t[1];
    ppp_cur_pobj.o->mtx[3][2] = t[2];
}
}  // namespace n001eac28

// 001ead10 (was src/anon/batch_w91.cpp)
namespace n001ead10 {
// 0x001e1070: definition moved into src/anon/unit_001e0cb8.cpp

// --- 001ead10
// Scales the work matrix rows by the bone's scale and copies its translation.
union GP91 { u8* p; f32 f; PppPObj* o; };
extern GP91 ppp_cur_pobj asm("ppp_cur_pobj");
void ppp_rot_matrix_zxy(u8*, u8*) asm("ppp_rot_matrix_zxy");
static inline void vscl91(u8* m, u32 s) {
    asm volatile("qmtc2 %1, $vf9\n\tlqc2 $vf10, 0(%0)\n\tvmulx.xyz $vf10, $vf10, $vf9x\n\tsqc2 $vf10, 0(%0)" : : "r"(m), "r"(s) : "memory");
}
// Effect program that builds the part matrix: Z-X-Y rotation, per-axis scale and
// position.
/*TARGET 001ead10*/
void pppMatrixZXY(PppPObj* base, u32, PppCmd* a2) asm("pppMatrixZXY");
void pppMatrixZXY(PppPObj* base, u32, PppCmd* a2) {
    u32* t = (u32*)a2->offs;
    u8* m = base->work + t[1];
    f32* tr = (f32*)(base->work + t[0]);
    u32* sc = (u32*)(base->work + t[2]);
    ppp_rot_matrix_zxy((u8*)ppp_cur_pobj.o->mtx[0], m);
    vscl91((u8*)ppp_cur_pobj.o->mtx[0], sc[0]);
    vscl91((u8*)ppp_cur_pobj.o->mtx[1], sc[1]);
    vscl91((u8*)ppp_cur_pobj.o->mtx[2], sc[2]);
    ppp_cur_pobj.o->mtx[3][0] = tr[0];
    ppp_cur_pobj.o->mtx[3][1] = tr[1];
    ppp_cur_pobj.o->mtx[3][2] = tr[2];
}
}  // namespace n001ead10

// 001eadf8 (was src/anon/batch_w76.cpp)
namespace n001eadf8 {
// 001dbe78: moved to src/anon/unit_001dbbe0.cpp

union PtrF { u8* p; f32 f; PppPObj* o; };
extern PtrF ppp_cur_pobj asm("ppp_cur_pobj");
void ppp_rot_matrix_zyx(u8*, u8*) asm("ppp_rot_matrix_zyx");
static inline void ScaleRow(u8* row, f32 k)
{
    asm volatile(
        "qmtc2 %1, $vf9\n\t"
        "lqc2 $vf10, 0(%0)\n\t"
        "vmulx.xyz $vf10, $vf10, $vf9x\n\t"
        "sqc2 $vf10, 0(%0)"
        : : "r"(row), "r"(k) : "memory");
}
// Effect program: builds the part matrix from a Z-Y-X rotation, scales its axes and sets
// its translation.
/*TARGET 001eadf8*/
void pppMatrixZYX(u8* base, u32 unused, PppCmd* desc) asm("pppMatrixZYX");
void pppMatrixZYX(u8* base, u32 unused, PppCmd* desc)
{
    u32* d = (u32*)desc->offs;
    u8* p0 = ((PppPObj*)base)->work + d[0];
    u8* p1 = ((PppPObj*)base)->work + d[1];
    u8* p2 = ((PppPObj*)base)->work + d[2];
    f32* t = (f32*)p0;
    f32* s = (f32*)p2;
    ppp_rot_matrix_zyx((u8*)ppp_cur_pobj.o->mtx[0], p1);
    ScaleRow((u8*)ppp_cur_pobj.o->mtx[0], s[0]);
    ScaleRow((u8*)ppp_cur_pobj.o->mtx[1], s[1]);
    ScaleRow((u8*)ppp_cur_pobj.o->mtx[2], s[2]);
    ppp_cur_pobj.o->mtx[3][0] = t[0];
    ppp_cur_pobj.o->mtx[3][1] = t[1];
    ppp_cur_pobj.o->mtx[3][2] = t[2];
}
}  // namespace n001eadf8

// 001eaee0 (was src/anon/batch_w3713.cpp)
namespace n001eaee0 {
struct G2_1eaee0 { u8 pad[0x40]; f32 x, y, z; };
union U2_1eaee0 { G2_1eaee0* p; u32 u; u8 c; };
void sceVu0UnitMatrix(void*) asm("sceVu0UnitMatrix");
extern U2_1eaee0 ppp_cur_pobj asm("ppp_cur_pobj");
/*TARGET 001eaee0*/
// Copies the owner's 3-float vector at +0xa0 into the global object's x/y/z (after sceVu0UnitMatrix on it).
void pppMatrixLoc(s32 a0, s32 a1, u32** a2) asm("pppMatrixLoc");
// Copies the owner's 3-float vector at +0xa0 into the global object's x/y/z (after sceVu0UnitMatrix on it).
// The vector pointer is formed before the call, so it stays a separate register (t5) after it.
void pppMatrixLoc(s32 a0, s32 a1, u32** pppCmd) {
    u8* p = (u8*)(a0 + *((PppCmd*)pppCmd)->offs);
    f32* v = (f32*)(p + 160);
    sceVu0UnitMatrix((u8*)ppp_cur_pobj.p + 0x10);
    ppp_cur_pobj.p->x = v[0];
    ppp_cur_pobj.p->y = v[1];
    ppp_cur_pobj.p->z = v[2];
}
}  // namespace n001eaee0

// 001eaf50 (was src/anon/batch_wcx2.cpp)
namespace n001eaf50 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));
struct VA14 {
    f32 x, y, z, w;
    VA14& operator=(const VA14& s) { if (this != &s) QCOPY(this, &s); return *this; }
} __attribute__((aligned(16)));
static inline VA14 operator-(const VecD& a, const VecD& b)
{
    VA14 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                 : : "r"(&a), "r"(&b), "r"(&r) : "memory");
    return r;
}
// 0x0011bfa0: definition moved into src/anon/unit_0011b3f8.cpp

// --------------------
struct P1eaf50 { f32 x, y, z; };
struct M1eaf50 { u8 pad[16]; f32 m[4][4]; };
union G1eaf50 { M1eaf50* p; u32 u; };
extern G1eaf50 D_01d9e6e8_1eaf50 asm("ppp_cur_pobj");
struct O1eaf50 { u32 a; u32 b; };
struct H1eaf50 { u8 pad[0xc]; O1eaf50* ofs; };
void sceVu0UnitMatrix(f32 (*)[4]) asm("sceVu0UnitMatrix");
// Effect program: sets the part matrix to a plain scale and translation.
/*TARGET 001eaf50*/
void pppMatrixScl(u8* base, u32, H1eaf50* h) asm("pppMatrixScl");
void pppMatrixScl(u8* base, u32, H1eaf50* h)
{
    O1eaf50* o = h->ofs;
    u8* r = ((PppPObj*)base)->work + o->a;
    u8* q = ((PppPObj*)base)->work + o->b;
    P1eaf50* s = (P1eaf50*)q;
    sceVu0UnitMatrix(D_01d9e6e8_1eaf50.p->m);
    P1eaf50* t = (P1eaf50*)r;
    D_01d9e6e8_1eaf50.p->m[0][0] = s->x;
    D_01d9e6e8_1eaf50.p->m[1][1] = s->y;
    D_01d9e6e8_1eaf50.p->m[2][2] = s->z;
    D_01d9e6e8_1eaf50.p->m[3][0] = t->x;
    D_01d9e6e8_1eaf50.p->m[3][1] = t->y;
    D_01d9e6e8_1eaf50.p->m[3][2] = t->z;
}
}  // namespace n001eaf50

// 001eb000 (was src/anon/tiny_wrappers_imp.cpp)
namespace n001eb000 {
extern u32 ppp_cur_pobj asm("ppp_cur_pobj");
u32 sceVu0ApplyMatrix(u32, u32, u32, u32) asm("_Z17sceVu0ApplyMatrixjjjj");
// Particle program: applies the owner's matrix to the part's position.
/*TARGET 001eb000*/
u32 pppParMatrix(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z12pppParMatrixjjjj");
u32 pppParMatrix(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r14 = 0u, r15 = 0u;
    r14 = r4;
    r4 = ppp_cur_pobj;
    r5 = ((PppPObj*)r14)->owner;
    r4 = (u32)((s32)r4 + (64));
    r5 = (u32)((s32)r5 + (16));
    r6 = r4;
    return sceVu0ApplyMatrix(r4, r5, r6, r7);
}
}  // namespace n001eb000

// 001eb030 (was src/anon/batch_w54.cpp)
namespace n001eb030 {
void sceVu0UnitMatrix(f32*) asm("sceVu0UnitMatrix");
// vu_store_w_splat
void sceVu0MulMatrix(void*, f32*, void*) asm("sceVu0MulMatrix");
extern PppMng* ppp_part_mng asm("ppp_part_mng");
extern PppPObj* ppp_cur_pobj asm("ppp_cur_pobj");
/*TARGET 001eb030*/
// scale matrix built from two clamped factors
void pppChrSclXYZMatrix(void* a0, f32* s) asm("pppChrSclXYZMatrix");
// scale matrix built from two clamped factors
void pppChrSclXYZMatrix(void* a0, f32* s) {
    f32 m[16];
    sceVu0UnitMatrix(m);  // vu_store_w_splat
    f32 k = s[1];
    f32 mx = s[2];
    PppMng* t = ppp_part_mng;
    f32 x = t->chr_scale_x;
    m[0] = x + x * k;
    if (mx < m[0]) m[0] = mx;
    m[10] = m[0];
    f32 y = t->chr_scale_y;
    m[5] = y + y * k;
    if (mx < m[5]) m[5] = mx;
    sceVu0MulMatrix((u8*)ppp_cur_pobj->mtx[0], m, (u8*)ppp_cur_pobj->mtx[0]);
}
}  // namespace n001eb030

// 001eb0c8 (was src/anon/batch_w37.cpp)
namespace n001eb0c8 {
// 0x001e78e0: definition moved into src/anon/unit_001e0cb8.cpp

void sceVu0UnitMatrix(void*) asm("sceVu0UnitMatrix");
// vu_store_w_splat
void sceVu0MulMatrix(void*, void*, void*) asm("sceVu0MulMatrix");
extern PppMng* ppp_part_mng asm("ppp_part_mng");
extern PppPObj* ppp_cur_pobj asm("ppp_cur_pobj");
// Particle matrix: scales a character effect part in X and Z from its settings, clamped
// to a limit.
/*TARGET 001eb0c8*/
void pppChrSclXZMatrix(void* unused, f32* s) asm("pppChrSclXZMatrix");
void pppChrSclXZMatrix(void* unused, f32* s) {
    f32 m[16];
    sceVu0UnitMatrix(m);  // vu_store_w_splat
    f32 base = ppp_part_mng->chr_scale_x;
    f32 lim = s[2];
    u8* t = (u8*)ppp_cur_pobj->mtx[0];
    m[0] = base + base * s[1];
    if (lim < m[0]) m[0] = lim;
    m[10] = m[0];
    sceVu0MulMatrix(t, m, t);
}
}  // namespace n001eb0c8

// 001eb140 (was src/anon/batch_w44.cpp)
namespace n001eb140 {
void sceVu0UnitMatrix(void*) asm("sceVu0UnitMatrix");
// vu_store_w_splat
void sceVu0MulMatrix(void*, void*, void*) asm("sceVu0MulMatrix");
// 0x001dd2b8: definition moved into src/anon/unit_001dd2b8.cpp

extern PppMng* ppp_part_mng asm("ppp_part_mng");
extern PppPObj* ppp_cur_pobj asm("ppp_cur_pobj");
// Particle program: scales the part matrix on Y by the part height, capped at a limit.
/*TARGET 001eb140*/
void pppChrSclYMatrix(void*, f32* v) asm("pppChrSclYMatrix");
void pppChrSclYMatrix(void*, f32* v) {
    f32 m[4][4];
    sceVu0UnitMatrix(m);  // vu_store_w_splat
    f32 h = ppp_part_mng->chr_scale_y;
    f32 y = h + h * v[1];
    m[1][1] = y;
    if (v[2] < y) m[1][1] = v[2];
    u8* p = (u8*)ppp_cur_pobj->mtx[0];
    sceVu0MulMatrix(p, m, p);
}
}  // namespace n001eb140

// 001eb1b0 (was src/anon/batch_w44.cpp)
namespace n001eb1b0 {
void sceVu0UnitMatrix(void*) asm("sceVu0UnitMatrix");
// vu_store_w_splat
void sceVu0MulMatrix(void*, void*, void*) asm("sceVu0MulMatrix");
// 0x001dd2b8: definition moved into src/anon/unit_001dd2b8.cpp

extern PppMng* ppp_part_mng asm("ppp_part_mng");
extern PppPObj* ppp_cur_pobj asm("ppp_cur_pobj");
// Particle matrix: computes a Y scale from the manager height and settings (clamped to v[2]), but
// the chained assignment then resets the diagonal from m[2][2], so as written the part matrix is
// multiplied by identity.
/*TARGET 001eb1b0*/
void pppChrYSclXYZMatrix(void*, f32* v) asm("pppChrYSclXYZMatrix");
void pppChrYSclXYZMatrix(void*, f32* v) {
    f32 m[4][4];
    sceVu0UnitMatrix(m);  // vu_store_w_splat
    f32 h = ppp_part_mng->chr_scale_y;
    f32 y = h + h * v[1];
    m[1][1] = y;
    if (v[2] < y) m[1][1] = v[2];
    m[0][0] = m[1][1] = m[2][2];
    u8* p = (u8*)ppp_cur_pobj->mtx[0];
    sceVu0MulMatrix(p, m, p);
}
}  // namespace n001eb1b0

// 001eb228 (was src/anon/batch_w45.cpp)
namespace n001eb228 {
void sceVu0UnitMatrix(f32*) asm("sceVu0UnitMatrix");
// vu_store_w_splat
void sceVu0MulMatrix(u8*, f32*, u8*) asm("sceVu0MulMatrix");
extern PppMng* ppp_part_mng asm("ppp_part_mng");
extern PppPObj* ppp_cur_pobj asm("ppp_cur_pobj");
/*TARGET 001eb228*/
// scale matrix (clamped) applied to the global transform
void pppChrXSclXYZMatrix(u32 a0, f32* a1) asm("pppChrXSclXYZMatrix");
// scale matrix (clamped) applied to the global transform
void pppChrXSclXYZMatrix(u32 a0, f32* a1) {
    f32 m[16] __attribute__((aligned(16)));
    sceVu0UnitMatrix(m);  // vu_store_w_splat
    f32 s = ppp_part_mng->chr_scale_x;
    f32 v = s + s * a1[1];
    m[0] = v;
    if (a1[2] < v) m[0] = a1[2];
    m[10] = m[0];
    m[5] = m[0];
    u8* p = (u8*)ppp_cur_pobj->mtx[0];
    sceVu0MulMatrix(p, m, p);
}
}  // namespace n001eb228

// 001eb2a0 (was src/anon/tiny_wrappers_more80_reloc.cpp)
namespace n001eb2a0 {
extern u8 ppp_cur_pobj asm("ppp_cur_pobj");
u32 sceVu0MulMatrix(u32, u32, u32, u32) asm("_Z15sceVu0MulMatrixjjjj");
extern u8 D_01d9e900 asm("D_01d9e900");
/*TARGET 001eb2a0*/
// 0x001d9ad8: definition moved into src/anon/unit_001d7458.cpp

// 001e0428: moved to src/anon/unit_001e0398.cpp

// 001e0670: moved to src/anon/unit_001e0398.cpp

u32 pppDrawMatrix(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13pppDrawMatrixjjjj");
// 0x001d9ad8: definition moved into src/anon/unit_001d7458.cpp

// 001e0428: moved to src/anon/unit_001e0398.cpp

// 001e0670: moved to src/anon/unit_001e0398.cpp

u32 pppDrawMatrix(u32 a0, u32 a1, u32 a2, u32 a3) {
    return sceVu0MulMatrix(((u32)(((u32)(*(u32*)&ppp_cur_pobj))) + 80u), (u32)&D_01d9e900, ((u32)(((u32)(*(u32*)&ppp_cur_pobj))) + 16u), a3);
}
}  // namespace n001eb2a0

// 001eb2d0 (gap, written for the unit)
namespace n001eb2d0 {
extern "C" f32 ppp_part_scale[3];
extern "C" PppPObj* ppp_cur_pobj;
extern "C" u8 ppp_view_matrix[], ppp_proj_matrix[];
void sceVu0ScaleVector(void*, void*, f32) asm("sceVu0ScaleVector");
void sceVu0ApplyMatrix(void*, void*, void*) asm("sceVu0ApplyMatrix");
void sceVu0MulMatrix(void*, void*, void*) asm("sceVu0MulMatrix");
// Effect part: scales its matrix by the part scale.
void func_001eb2d0(void) asm("func_001eb2d0");
void func_001eb2d0(void)
{
    sceVu0ScaleVector((u8*)ppp_cur_pobj->mtx2[0], (u8*)ppp_cur_pobj->mtx[0], ppp_part_scale[0]);
    sceVu0ScaleVector((u8*)ppp_cur_pobj->mtx2[1], (u8*)ppp_cur_pobj->mtx[1], ppp_part_scale[1]);
    sceVu0ScaleVector((u8*)ppp_cur_pobj->mtx2[2], (u8*)ppp_cur_pobj->mtx[2], ppp_part_scale[2]);
    sceVu0ApplyMatrix((u8*)ppp_cur_pobj->mtx2[3], ppp_view_matrix, (u8*)ppp_cur_pobj->mtx[3]);
    sceVu0MulMatrix((u8*)ppp_cur_pobj->mtx2[0], ppp_proj_matrix, (u8*)ppp_cur_pobj->mtx2[0]);
}
}  // namespace n001eb2d0

// 001eb368 (was src/anon/batch_w86.cpp)
namespace n001eb368 {
struct M { u8 p0[16]; u8 a[16]; u8 b[16]; u8 c[16]; u8 d[16]; u8 r0[16]; u8 r1[16]; u8 r2[16]; f32 t[4]; };
union MP { M* p; f32 f; };
extern MP ppp_cur_pobj asm("ppp_cur_pobj");
extern f32 ppp_part_scale[] asm("ppp_part_scale");
extern f32 ppp_view_matrix[] asm("ppp_view_matrix");
extern u8 ppp_proj_matrix[] asm("ppp_proj_matrix");
void sceVu0ScaleVector(void*, void*, f32) asm("sceVu0ScaleVector");
// vec_scale_by_f12
void sceVu0MulVector(void*, void*, f32*) asm("sceVu0MulVector");
void sceVu0MulMatrix(void*, void*, void*) asm("sceVu0MulMatrix");
// Builds the current particle part's draw matrix without rotation: scales its axes and
// applies the camera matrix.
/*TARGET 001eb368*/
void pppDrawMatrixNoRot(void) asm("pppDrawMatrixNoRot");
void pppDrawMatrixNoRot(void)
{
    sceVu0ScaleVector(ppp_cur_pobj.p->r0, ppp_cur_pobj.p->a, ppp_part_scale[0]);  // vec_scale_by_f12
    sceVu0ScaleVector(ppp_cur_pobj.p->r1, ppp_cur_pobj.p->b, ppp_part_scale[1]);  // vec_scale_by_f12
    sceVu0ScaleVector(ppp_cur_pobj.p->r2, ppp_cur_pobj.p->c, ppp_part_scale[2]);  // vec_scale_by_f12
    sceVu0MulVector(ppp_cur_pobj.p->t, ppp_cur_pobj.p->d, ppp_part_scale);
    ppp_cur_pobj.p->t[0] += ppp_view_matrix[12];
    ppp_cur_pobj.p->t[1] += ppp_view_matrix[13];
    ppp_cur_pobj.p->t[2] += ppp_view_matrix[14];
    ppp_cur_pobj.p->t[3] = 1.0f;
    sceVu0MulMatrix(ppp_cur_pobj.p->r0, ppp_proj_matrix, ppp_cur_pobj.p->r0);
}
}  // namespace n001eb368

// 001eb458 (gap, written for the unit)
namespace n001eb458 {
void func_001eb458(void) asm("func_001eb458");
void func_001eb458(void) {}
}  // namespace n001eb458

// 001eb460 (was src/anon/batch_wcx.cpp)
namespace n001eb460 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
extern f32 ppp_part_scale[3] asm("ppp_part_scale");
extern u8 D_01d9e940[] asm("D_01d9e940");
extern u8 D_01d9e900[] asm("D_01d9e900");
void sceVu0ScaleVector(u8*, u8*, f32) asm("sceVu0ScaleVector");
// vec_scale_by_f12
void sceVu0MulMatrix(u8*, u8*, u8*) asm("sceVu0MulMatrix");
void sceVu0ApplyMatrix(u8*, u8*, u8*) asm("sceVu0ApplyMatrix");
union GPV { u8* p; V4 v; PppPObj* o; };
extern GPV D_01d9e6e8u asm("ppp_cur_pobj");
// Particle program (wood model variant): builds the part's draw matrix by scaling the rows by the
// part scale and transforming it by two global matrices; it does not draw.
/*TARGET 001eb460*/
void pppDrawMatrixWood(void) asm("pppDrawMatrixWood");
void pppDrawMatrixWood(void)
{
    f32* s = ppp_part_scale;
    sceVu0ScaleVector((u8*)D_01d9e6e8u.o->mtx2[0], (u8*)D_01d9e6e8u.o->mtx[0], s[0]);  // vec_scale_by_f12
    sceVu0ScaleVector((u8*)D_01d9e6e8u.o->mtx2[1], (u8*)D_01d9e6e8u.o->mtx[1], s[1]);  // vec_scale_by_f12
    sceVu0ScaleVector((u8*)D_01d9e6e8u.o->mtx2[2], (u8*)D_01d9e6e8u.o->mtx[2], s[2]);  // vec_scale_by_f12
    *(V4*)D_01d9e6e8u.o->mtx2[3] = *(V4*)D_01d9e6e8u.o->mtx[3];
    sceVu0MulMatrix((u8*)D_01d9e6e8u.o->mtx2[0], D_01d9e940, (u8*)D_01d9e6e8u.o->mtx2[0]);
    sceVu0ApplyMatrix((u8*)D_01d9e6e8u.o->mtx2[3], D_01d9e900, (u8*)D_01d9e6e8u.o->mtx[3]);
}
}  // namespace n001eb460

// 001eb508 (gap, written for the unit)
namespace n001eb508 {
extern "C" u8* D_01d9ea94;
void func_001eb508(u8* o, void* m, PDesc* d) asm("func_001eb508");
void func_001eb508(u8* o, void* m, PDesc* d) { D_01d9ea94 = ((PppPObj*)o)->work + d->off[0]; }
}  // namespace n001eb508

// 001eb528 (was src/anon/batch_w3832_nsa.c)
namespace n001eb528 {
struct Prm {
    s32 flags; void* p4; u16 h8; u8 b10; u8 pad11; s32 w12; s32 w16; s32 w20;
    u8 c24, c25, c26, c27; s32 w28; void* p32; void* p36; void* p40; void* p44; s32 w48; s32 w52; s32 w56; s32 w60; s32 w64; s32 w68; s32 w72; u8 b76; u8 b77; u8 pad78[2]; s32 pad80[4];
};
extern Sys* ppp_data_header asm("ppp_data_header");
extern Sys2* ppp_cur_pobj asm("ppp_cur_pobj");
extern s32 ppp_model_packet_last asm("ppp_model_packet_last");
extern u8 D_01d9eac0[] asm("D_01d9eac0");
extern u8 D_01d9e9c0[] asm("D_01d9e9c0");
extern u8 D_01d9e980[] asm("D_01d9e980");
s32 ppp_model_make_packet(u32*, Prm*, s32) asm("ppp_model_make_packet");
// Particle program: draws a model particle with colour and scale from its work slots.
/*TARGET 001eb528*/
void pppDrawMdlDraw(PppPObj* base, Arg1* a, Arg2* b) asm("pppDrawMdlDraw");
void pppDrawMdlDraw(PppPObj* base, Arg1* a, Arg2* b) {
    Prm prm;
    s32 idx = a->idx;
    if (idx == 0xffff) return;
    Col* c = (Col*)(base->work + *b->off);
    prm.c27 = c->a;
    if (prm.c27 == 0) return;
    Slot* s = &ppp_data_header->slots[idx];
    u32* h = s->h;
    u32 h1 = *h & 1; if (h1) *(s32*)&prm = 128; else *(s32*)&prm = 12;
    if (!(*h & 2)) *(s32*)&prm |= 0x10;
    Sys2* g = ppp_cur_pobj;
    *(u16*)&prm.h8 = ((u16*)h)[0x16 / 2];
    prm.b10 = 0;
    *(s32*)&prm.w28 = 0;
    prm.w56 = g->w144;
    prm.w60 = g->w148;
    prm.p4 = D_01d9eac0;
    prm.c24 = c->r;
    prm.c25 = c->g;
    prm.c26 = c->b;
    prm.p32 = g->a80;
    prm.p36 = D_01d9e9c0;
    prm.p40 = D_01d9e980;
    prm.p44 = g->a16;
    prm.w52 = ppp_model_packet_last;
    prm.w12 = 0;
    *(s64*)&prm.w16 = 0;
    prm.w64 = 0;
    prm.w68 = 0;
    prm.b76 = 0;
    prm.b77 = 0;
    ppp_model_packet_last = ppp_model_make_packet(h, &prm, s->w32);
}
}  // namespace n001eb528

// 001eb668 (was src/anon/batch_w8009_nsa.cpp)
namespace n001eb668 {
// 001eb668: the h8 store goes through a byte-offset cast. As a plain field store it
// ranks lhu above the lui of ppp_cur_pobj in sched2.
struct Prm1eb668 {
    s32 flags; void* p4; u16 h8; u8 b10; u8 pad11; s32 w12; s64 d16;
    u8 c24, c25, c26, c27; s32 w28; void* p32; void* p36; void* p40; void* p44; s32 w48; s32 w52; s32 w56; s32 w60; s32 w64; s32 w68; s32 w72; s32 w76; s32 pad80[4];
};
struct Slot1eb668 { u8 pad[28]; u32* h; s32 w32; };
struct Sys1eb668 { u8 pad[16]; Slot1eb668* slots; };
struct Sys21eb668 { u8 pad[16]; u8 a16[64]; u8 a80[64]; s32 w144; s32 w148; };
struct Arg11eb668 { s32 w0; s32 idx; u16 h8; };
struct Arg21eb668 { u8 pad[12]; s32* off; };
struct Pos1eb668 { s16 v[4]; };
extern Sys1eb668* ppp_data_header asm("ppp_data_header");
extern Sys21eb668* ppp_cur_pobj asm("ppp_cur_pobj");
extern s32 ppp_model_packet_last asm("ppp_model_packet_last");
extern u8 D_01d9eac0[] asm("D_01d9eac0");
extern u8 D_01d9e9c0[] asm("D_01d9e9c0");
extern u8 D_01d9e980[] asm("D_01d9e980");
s32 ppp_model_make_packet(u32*, Prm1eb668*, s32) asm("ppp_model_make_packet");
// Particle program: draws a semi-transparent model particle with colour and scale from
// its work slots.
/*TARGET 001eb668*/
void pppDrawMdlSemiDraw(PppPObj* base, Arg11eb668* a, Arg21eb668* b) asm("pppDrawMdlSemiDraw");
void pppDrawMdlSemiDraw(PppPObj* base, Arg11eb668* a, Arg21eb668* b) {
    Prm1eb668 prm;
    s32 idx = a->idx;
    if (idx == 0xffff) return;
    Pos1eb668* q = (Pos1eb668*)(((PppPObj*)base)->work + *b->off);
    Pos1eb668* ps = q;
    prm.c27 = ps->v[3] >> 7;
    if (prm.c27 == 0) return;
    Slot1eb668* s = &ppp_data_header->slots[idx];
    u32* h = s->h;
    prm.flags = 0x80;
    if (!(*h & 2)) prm.flags = 0x90;
    Sys21eb668* g = ppp_cur_pobj;
    *(u16*)&prm.h8 = a->h8;
    prm.b10 = 0;
    prm.w28 = 0;
    prm.w56 = g->w144;
    prm.w60 = g->w148;
    prm.p4 = D_01d9eac0;
    prm.w12 = 0;
    prm.d16 = 0;
    prm.w64 = 0;
    prm.c24 = q->v[0] >> 7;
    prm.c25 = ps->v[1] >> 7;
    prm.c26 = ps->v[2] >> 7;
    prm.p32 = g->a80;
    prm.p36 = D_01d9e9c0;
    prm.p40 = D_01d9e980;
    prm.p44 = g->a16;
    prm.w52 = ppp_model_packet_last;
    prm.w68 = 0;
    ppp_model_packet_last = ppp_model_make_packet(h, &prm, s->w32);
}
}  // namespace n001eb668

// 001eb7a0 (gap, written for the unit)
namespace n001eb7a0 {
struct V { f32 a; f32 b; f32 c; f32 d; f32 e; f32 f; };
struct PP { u8 pad[160]; V v; };
void func_001eb7a0(u8* o, PDesc* d) asm("func_001eb7a0");
void func_001eb7a0(u8* o, PDesc* d) { V* v = &((PP*)(o + d->off[2]))->v; v->a = v->b = v->c = v->d = v->e = v->f = 0.0f; }
}  // namespace n001eb7a0

// 001eb7d0 (gap, written for the unit)
namespace n001eb7d0 {
extern "C" s32 ppp_stop;
extern "C" PMng* ppp_part_mng;
struct V { f32 a, b, c, d, e, f; };
struct PP { u8 pad[160]; V v; };
struct M { s32 id; s32 pad; f32 a, b, c, d, e, f; };
// Effect program that moves a value with velocity and acceleration each frame (two
// sets), adding the source's values when the ids match.
void func_001eb7d0(PObj* o, M* m, PDesc* d) asm("func_001eb7d0");
void func_001eb7d0(PObj* o, M* m, PDesc* d)
{
    V* v = &((PP*)((u8*)o + d->off[2]))->v;
    if (ppp_stop == 0 && ppp_part_mng->f1 == 0 && ppp_part_mng->f4 == 0) {
        v->b += v->c;
        v->a += v->b;
        v->e += v->f;
        v->d += v->e;
        if (m->id == o->id) {
            v->a += m->a; v->b += m->b; v->c += m->c;
            v->d += m->d; v->e += m->e; v->f += m->f;
        }
    }
}
}  // namespace n001eb7d0

// 001eb8a8 (was src/anon/batch_w3793_nsa.c)
namespace n001eb8a8 {
struct Prm {
    union { s32 flags; struct { u32 lo : 4; u32 b4 : 1; } bits; }; void* p4; u16 h8; u8 b10; u8 pad11; s32 w12; s32 w16; s32 w20;
    u8 c24, c25, c26, c27; s32 w28; void* p32; void* p36; void* p40; void* p44; s32 w48; s32 w52; s32 w56; s32 w60; s32 w64; s32 w68; s32 w72; u8 b76; u8 b77; u8 pad78[2]; s32 pad80[4];
};
struct Pos { f32 x, y, z, w; };
extern Sys* ppp_data_header asm("ppp_data_header");
extern Sys2* ppp_cur_pobj asm("ppp_cur_pobj");
extern s32 ppp_model_packet_last asm("ppp_model_packet_last");
extern u8 D_01d9eac0[] asm("D_01d9eac0");
extern u8 D_01d9e9c0[] asm("D_01d9e9c0");
extern u8 D_01d9e980[] asm("D_01d9e980");
s32 ppp_model_make_packet(u32*, Prm*, s32) asm("ppp_model_make_packet");
// Particle program: draws a model particle with a colour and scale taken from its work
// slots.
/*TARGET 001eb8a8*/
void pppDrawMdlTsDraw(PppPObj* base, Arg1* a, Arg2* b) asm("pppDrawMdlTsDraw");
void pppDrawMdlTsDraw(PppPObj* base, Arg1* a, Arg2* b) {
    Prm prm;
    s32* off = b->off;
    s32 idx = a->idx;
    Pos* ps = (Pos*)(base->work + off[2]);
    if (idx == 0xffff) return;
    Col* c = (Col*)(base->work + off[0]);
    prm.c27 = c->a;
    if (prm.c27 == 0) return;
    Slot* s = &ppp_data_header->slots[idx];
    u32* h = s->h;
    if ((*h & 1) == 1) *(s32*)&prm = 128; else *(s32*)&prm = 12;
    if (!(*h & 2)) *(s32*)&prm |= 0x10;
    *(u16*)&prm.h8 = ((u16*)h)[0x16 / 2];
    Sys2* g = ppp_cur_pobj;
    prm.b10 = 0;
    *(s32*)&prm.w28 = 0;
    prm.w56 = g->w144;
    prm.w60 = g->w148;
    prm.p4 = D_01d9eac0;
    prm.c24 = c->r;
    prm.w16 = (s32)(ps->x * 65536.0f);
    prm.c25 = c->g;
    prm.c26 = c->b;
    prm.w12 = 0;
    prm.p32 = g->a80;
    prm.p36 = D_01d9e9c0;
    prm.p40 = D_01d9e980;
    prm.w20 = (s32)(ps->w * 65536.0f);
    prm.p44 = g->a16;
    prm.w64 = 0;
    prm.w52 = ppp_model_packet_last;
    prm.w68 = 0;
    prm.b76 = 0;
    prm.b77 = 0;
    ppp_model_packet_last = ppp_model_make_packet(h, &prm, s->w32);
}
}  // namespace n001eb8a8

// 001eba20 (gap, written for the unit)
namespace n001eba20 {
struct V { u16 x; u16 y; u16 z; };
struct PP { u8 pad[160]; V v; };
void func_001eba20(u8* o, PDesc* d) asm("func_001eba20");
void func_001eba20(u8* o, PDesc* d) { V* v = &((PP*)(o + d->off[0]))->v; v->x = v->y = v->z = 0; }
}  // namespace n001eba20

// 001eba40 (gap, written for the unit)
namespace n001eba40 {
extern "C" s32 ppp_stop;
extern "C" PMng* ppp_part_mng;
struct AK { u8 p0[2]; s16 dur; s8 flags; u8 p5[3]; };
struct AN { u8 p0[6]; s16 count; u8 p8[8]; AK k[1]; };
struct AE { AN* an; u32 p4; };
struct G { u8 pad[20]; AE* tbl; };
extern "C" G* ppp_data_header;
struct V { u16 cnt, frame, idx; };
struct PP { u8 pad[160]; V v; };
struct M { s32 p0; s32 id; u16 spd; };
// Particle step: advances a texture animation by the command's speed, moving to the next
// key when the current one's time is used up; at the end it loops (flag 0x80) or holds
// the last key.
void func_001eba40(u8* o, M* m, PDesc* d) asm("func_001eba40");
void func_001eba40(u8* o, M* m, PDesc* d)
{
    if (ppp_stop == 0 && ppp_part_mng->f1 == 0 && ppp_part_mng->f4 == 0) {
        V* v = &((PP*)(o + d->off[0]))->v;
        s32 id = m->id;
        if (id == 0xffff) return;
        AN* an = *(AN**)((u8*)ppp_data_header->tbl + (id << 3));
        u16 fr = v->frame;
        AK* k = &an->k[v->idx];
        v->idx = fr;
        v->cnt += m->spd;
        if (v->cnt >= k->dur) {
            v->cnt -= k->dur;
            v->frame = fr + 1;
            if ((u16)(fr + 1) >= an->count) {
                if (k->flags & 0x80) { v->frame = 0; v->cnt = 0; }
                else { v->frame = fr; v->cnt = 0; }
            }
        }
    }
}
}  // namespace n001eba40

// 001ebb30 (was src/anon/batch_w1815_nsa.cpp)
namespace n001ebb30 {
struct PppQ4V { u32 f_0; u16 f_4; };
struct PppDataOffV { u8 pad_0[0x10]; s16 f_10; };
extern PppPObj* ppp_cur_pobj asm("ppp_cur_pobj");
struct Peb { u16 a0; u16 flags; u8 c[4]; u64 f8; u8* f10; s32 f14; u8 f18; u32 f1c; u8 pad[16]; };
struct Teb { s32 a; s32 b; };
struct A2eb { u8 p0[0xc]; Teb* fc; };
struct A1eb { u32 p0; s32 f4; u8 p8[4]; u8 bc; u8 bd; };
struct Eeb { u8* data; s32 x; };
struct Oeb { u8 p0[0x14]; Eeb* f14; };
extern Oeb* ppp_data_header asm("ppp_data_header");
extern s32 ppp_model_packet_last asm("ppp_model_packet_last");
s32 func_0021d048(u8*, Peb*, s32) asm("func_0021d048");
// Particle command: draws a shape model from the particle data with the part's color and
// current matrix, adding it to the model packet chain.
/*TARGET 001ebb30*/
void pppDrawShapeDraw(PppPObj* pppPObj, A1eb* a1, A2eb* a2) asm("pppDrawShapeDraw");
void pppDrawShapeDraw(PppPObj* pppPObj, A1eb* a1, A2eb* a2) {
    PppQ4V* q = (PppQ4V*)(((PppPObj*)pppPObj)->work + a2->fc->a);
    u8* t = pppPObj->work + a2->fc->b;
    if (a1->f4 != 0xffff) {
        Eeb* e = &ppp_data_header->f14[a1->f4];
        Peb p;
        p.f10 = (u8*)ppp_cur_pobj->mtx2[0];
        p.f8 = 0;
        p.f18 = 0;
        p.f1c = 0;
        if (!a1->bc) p.flags = 0x80; else p.flags = 0;
        if (a1->bd == 1) p.flags |= 0x10;
        s32 old = ppp_model_packet_last;
        p.c[0] = t[8]; p.c[1] = t[9]; p.c[2] = t[10]; p.c[3] = t[11];
        s32 o = q->f_4 * 8;
        u8* d = e->data;
        u8* a = d + ((PppDataOffV*)(d + o))->f_10;
        p.f14 = old;
        s32 x = e->x;
        ppp_model_packet_last = func_0021d048(a, &p, x);
    }
}
}  // namespace n001ebb30

// 001ebc30 (gap, written for the unit)
namespace n001ebc30 {
struct E16 { u32 p0; u8* obj; u32 p8, pc; };
struct PMng { u8 pad[0x80]; E16* tbl; u8 pad2[0xa8 - 0x84]; u64 f0 : 8; u64 f1 : 8; u64 f2 : 16; u64 f4 : 8; u64 f5 : 24; };
extern "C" s32 ppp_stop;
extern "C" PMng* ppp_part_mng;
struct V3 { f32 x, y, z; };
extern "C" V3 ke_lns_default_head;
struct V { f32 x, y, z; V3* src; };
struct PP { u8 pad[160]; V v; };
struct M { s32 id; s32 k; s32 off; };
// Effect program: on the start frame links the part to a source position (another part
// or the default) and copies it.
void func_001ebc30(PObj* o, M* m, PDesc* d) asm("func_001ebc30");
void func_001ebc30(PObj* o, M* m, PDesc* d)
{
    if (ppp_stop == 0 && ppp_part_mng->f1 == 0 && ppp_part_mng->f4 == 0) {
        V* v = &((PP*)((u8*)o + d->off[0]))->v;
        if (m->id == o->id) {
            V3* n;
            if (m->k != -1) n = (V3*)(((PppPObj*)ppp_part_mng->tbl[m->k].obj)->work + m->off);
            else n = &ke_lns_default_head;
            v->src = n;
        }
        V3* s = v->src;
        f32 x = s->x, y = s->y, z = s->z;
        v->x = x; v->y = y; v->z = z;
    }
}
}  // namespace n001ebc30

// 001ebcd8 (gap, written for the unit)
namespace n001ebcd8 {
struct V { u8 a, b; };
struct PP { u8 pad[160]; V v; };
void func_001ebcd8(u8* o, PDesc* d) asm("func_001ebcd8");
void func_001ebcd8(u8* o, PDesc* d) { V* v = &((PP*)(o + d->off[1]))->v; v->b = 0; }
}  // namespace n001ebcd8

// 001ebcf0 (was src/anon/batch_w1836_nsa.cpp)
namespace n001ebcf0 {
struct W1836Ebc { u8 pad[128]; u8* tbl; u8 pad2[36]; s64 flags; };
struct W1836EbOff { s32 a; s32 b; };
struct W1836EbArg2 { u8 pad[12]; W1836EbOff* off; };
struct W1836EbArg1 { s32 pad0; s32 idx; s32 ofs; u8 reset; u8 cnt; };
struct W1836V3c { f32 x, y, z; };
// 0x001e3330: definition moved into src/anon/unit_001e0cb8.cpp

PppPObj* pppCreatePObject(W1836Ebc*, u8*) asm("pppCreatePObject");
extern s32 ppp_stop asm("ppp_stop");
extern W1836Ebc* ppp_part_mng asm("ppp_part_mng");
// Particle program "PointAp": every few frames creates new particle objects at points
// taken from a table of positions, advancing the table index. `a0` is the particle base,
// `a1` the part and `a2` its work data.
/*TARGET 001ebcf0*/
void pppPointAp(u8* a0, W1836EbArg1* a1, W1836EbArg2* a2) asm("pppPointAp");
void pppPointAp(u8* a0, W1836EbArg1* a1, W1836EbArg2* a2)
{
    W1836EbOff* o = a2->off;
    f32* src = (f32*)(((PppPObj*)a0)->work + o->a);
    u8* st = ((PppPObj*)a0)->work + o->b;
    s32 n;

    if (ppp_stop != 0)
        return;
    if (ppp_part_mng->flags & 0xff0000ff00LL)
        return;
    if (st[1] == 0) {
        n = a1->cnt;
        while (n-- != 0) {
            PppPObj* v = 0;
            u8* t = ppp_part_mng->tbl + a1->idx * 16;
            if (t != 0) {
                v = pppCreatePObject(ppp_part_mng, t);
                v->owner_p = a0;
            }
            W1836V3c* d = (W1836V3c*)(v->work + a1->ofs);
            W1836V3c* sp = (W1836V3c*)src;
            d->x = sp->x;
            d->y = sp->y;
            d->z = sp->z;
        }
        st[1] = a1->reset;
    }
    st[1]--;
}
}  // namespace n001ebcf0

// 001ebe28 (gap, written for the unit)
namespace n001ebe28 {
struct V { u8 a, b; };
struct PP { u8 pad[160]; V v; };
void func_001ebe28(u8* o, PDesc* d) asm("func_001ebe28");
void func_001ebe28(u8* o, PDesc* d) { V* v = &((PP*)(o + d->off[1]))->v; v->b = 0; }
}  // namespace n001ebe28

// 001ebe40 (was src/anon/batch_w3917_nsa.c)
namespace n001ebe40 {
typedef struct { f32 x, y, z; } SpV1ebe40;
typedef struct { u8 pad0[4]; f32 rad; f32 speed; s32 obj; s32 posOff; u8 pad1[4]; s32 velOff; u8 wait; } Spawn1ebe40;
typedef struct { u8 pad0[1]; u8 wait; } SpSt1ebe40;
typedef struct { u8 pad0[12]; s32* off; } SpCtx1ebe40;
typedef struct { u8 pad0[128]; u8* objs; u8 pad1[168 - 132]; u64 b168 : 8, stopA : 8, b170 : 8, dead : 8, stopB : 8, b173 : 24; } Part1ebe40;
typedef struct { u8 pad0[4]; u8* base; } SpObj1ebe40;
extern s32 ppp_stop asm("ppp_stop");
extern Part1ebe40* ppp_part_mng asm("ppp_part_mng");
extern f32 ppp_sin_table[] asm("ppp_sin_table");
/* sine table, 4096 entries for a 65536 turn */
SpObj1ebe40* pppCreatePObject(Part1ebe40*, u8*) asm("pppCreatePObject");
#define SIN1ebe40(a) ppp_sin_table[((u32)(a) >> 4) & 0xfff]
#define COS1ebe40(a) ppp_sin_table[((u32)(a) + 16384 >> 4) & 0xfff]
#define RAND1ebe40(r) asm volatile("addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvitof0.x $vf2, $vf2\n\tvadd.x $vf1, $vf1, $vf2\n\tqmfc2 %0, $vf1" : "=r"(r) : : "$8")
/*TARGET 001ebe40*/
/* Particle emitter step: when the wait counter runs out, spawn one object at a random
   point on a sphere of radius e->rad around pos, moving outwards at e->speed. */
void pppPointRAp(u8* base, Spawn1ebe40* e, SpCtx1ebe40* c) asm("pppPointRAp");
/* Particle emitter step: when the wait counter runs out, spawn one object at a random
   point on a sphere of radius e->rad around pos, moving outwards at e->speed. */
void pppPointRAp(u8* base, Spawn1ebe40* e, SpCtx1ebe40* c)
{
    SpSt1ebe40* st = (SpSt1ebe40*)(((PppPObj*)base)->work + c->off[1]);
    SpV1ebe40* pos;
    SpObj1ebe40* o;
    u8* tmpl;
    SpV1ebe40* p;
    SpV1ebe40* v;
    s32 a;
    f32 r, sa, ca, sb;

    if (ppp_stop) return;
    if (ppp_part_mng->stopA || ppp_part_mng->stopB) return;
    if (st->wait == 0) {
        pos = (SpV1ebe40*)(((PppPObj*)base)->work + c->off[0]);
        if (e->obj == -1) return;
        tmpl = ppp_part_mng->objs + e->obj * 16;
        if (!tmpl) {
            o = 0;
        } else {
            o = pppCreatePObject(ppp_part_mng, tmpl);
            o->base = base;
        }
        RAND1ebe40(r);
        a = r * 32768.0f - 16384.0f;
        sa = SIN1ebe40(a) * e->rad;
        ca = COS1ebe40(a) * e->rad;
        RAND1ebe40(r);
        a = r * 32768.0f * 2.0f;
        sb = SIN1ebe40(a) * ca;
        ca = ca * COS1ebe40(a);
        p = (SpV1ebe40*)(((PppPObj*)o)->work + e->posOff);
        v = (SpV1ebe40*)(((PppPObj*)o)->work + e->velOff);
        p->x = pos->x + sb;
        p->y = pos->y + sa;
        p->z = pos->z + ca;
        v->x = sb * e->speed;
        v->y = sa * e->speed;
        v->z = ca * e->speed;
        st->wait = e->wait;
    }
    st->wait--;
}
}  // namespace n001ebe40

