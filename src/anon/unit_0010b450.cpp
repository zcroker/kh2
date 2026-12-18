/*
 * System overview: position trails (kn::PositionBuffer) and vector pairs (kn::VecSet).
 * What it does in the game: keeps a 32-point trail of positions (probably for allies following the
 *   player), pulls far points in, sets a normalized direction pair, and maps ids to slots in a small
 *   table.
 * Main functions: kn::PositionBuffer::entry, invalidate, kn_position_buffer_reset, kn::VecSet::set,
 *   the id lookup helpers.
 */
// Linked unit 0x0010b450-0x0010b978 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "../tozawa/cmenu_top.hpp"
#include <stdarg.h>
#include "../naka/libkn/friend.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../../src/common/types.h"
extern "C" float fabsf(float);
#include "tiny_auto80_solver_structs.hpp"

// 0010b438: second copy of 0x10b450 (C2/C1 pair; never written before)
namespace n0010b438 {
void kn_position_buffer_reset(void*) asm("_Z24kn_position_buffer_resetPv");
void func_0010b438(BD_VALUE* bd) asm("func_0010b438");
void func_0010b438(BD_VALUE* bd) { kn_position_buffer_reset(bd); }
}  // namespace n0010b438

// 0010b450 (was src/anon/tiny.cpp)
namespace n0010b450 {
void kn_position_buffer_reset(void*) asm("_Z24kn_position_buffer_resetPv");
/*TARGET 0010b450*/
// 00109e90: moved to src/anon/unit_00109c30.cpp
void kn_position_buffer_reset_thunk(BD_VALUE* bd) asm("_Z30kn_position_buffer_reset_thunkP8BD_VALUE");
// 00109e90: moved to src/anon/unit_00109c30.cpp
void kn_position_buffer_reset_thunk(BD_VALUE* bd) { kn_position_buffer_reset(bd); }
}  // namespace n0010b450

// 0010b468 (was src/anon/batch_w85.cpp)
namespace n0010b468 {
// 128-bit vector with the engine's self-checking quadword copy
struct Vec4 {
    f32 x, y, z, w;
    Vec4& operator=(const Vec4& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline void vu_sub_to(void* d, const void* a, const void* b) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(d), "r"(a), "r"(b) : "memory");
}
static inline f32 vu_dot(const void* a, const void* b) {
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvmul.xyz $vf1, $vf1, $vf2\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0"
                 : "=f"(r) : "r"(a), "r"(b) : "$8", "memory");
    return r;
}
// position trail: records a new point once it moved 45 units from the last one
struct Trail10b { u8 moved; u8 changed; u8 p2[2]; s32 cur; u8 p8[8]; Vec4 pts[32]; };
// Adds point `a1` to a 32-point position trail: the first call fills every point with
// it; later points are added only when at least 45 units from the last one. Returns 1 if
// the trail changed.
/*TARGET 0010b468*/
u8 kn__PositionBuffer__entry(u32 a0, u32 a1, u32, u32) asm("_Z25kn__PositionBuffer__entryjjjj");
u8 kn__PositionBuffer__entry(u32 a0, u32 a1, u32, u32) {
    Trail10b* t = (Trail10b*)a0;
    const Vec4* v = (const Vec4*)a1;
    t->changed = 0;
    if (t->cur < 0) {
        s32 i;
        Vec4* p = t->pts;
        for (i = 31; i >= 0; i--) { *p = *v; p++; }
        t->cur = 0;
        t->changed = 1;
    } else {
        Vec4 d;
        vu_sub_to(&d, v, &t->pts[t->cur]);
        if (2025.0f <= vu_dot(&d, &d)) {
            t->cur = (t->cur + 1) % 32;
            t->pts[t->cur] = *v;
            t->changed = 1;
            t->moved = 1;
        }
    }
    return t->changed;
}
}  // namespace n0010b468

// 0010b550 (was src/anon/probe.cpp)
namespace n0010b550 {
struct Pair8 { u8 a; u8 b; u8 pad[2]; s32 c; };
// Resets a position buffer to empty.
/*TARGET 0010b550*/
void kn_position_buffer_reset(Pair8* p) asm("kn_position_buffer_reset");
void kn_position_buffer_reset(Pair8* p) {
    p->a = 0;
    p->b = 0;
    p->c = -1;
}
}  // namespace n0010b550

// 0010b568 (was src/anon/batch_w66.cpp)
namespace n0010b568 {
struct Vq {
    f32 x, y, z, w;
    Vq& operator=(const Vq& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline Vq vsubn(const Vq& a, const Vq& b) {
    Vq r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
                 : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline f32 vlen2(const Vq& a) {
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0"
                 : "=f"(r) : "r"(&a) : "$8", "memory");
    return r;
}
// 0010a4d0: moved to src/anon/unit_00109c30.cpp
// ---- 0010b568
void kn__PositionBuffer__entry(u8*, Vq*) asm("kn__PositionBuffer__entry");
void kn__PositionBuffer__invalidate(u8* a, Vq* b, f32 r) asm("_Z30kn__PositionBuffer__invalidatejjjj");
// Position buffer: adds a point, then pulls all 32 stored points that are farther than
// `r` to that point.
/*TARGET 0010b568*/
void kn__PositionBuffer__invalidate(u8* a, Vq* b, f32 r) asm("_Z30kn__PositionBuffer__invalidatejjjj");
void kn__PositionBuffer__invalidate(u8* a, Vq* b, f32 r) {
    f32 r2 = r * r;
    kn__PositionBuffer__entry(a, b);
    Vq* p = (Vq*)(a + 16);
    for (s32 i = 0; i < 32; i++, p++) {
        Vq d;
        d = vsubn(*p, *b);
        if (r2 < vlen2(d)) *p = *b;
    }
}
}  // namespace n0010b568

// 0010b620 (was src/anon/batch_w86.cpp)
namespace n0010b620 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QWord {
    u32 v[4];
    QWord() {}
    QWord(const QWord& o) { QCOPY(this, &o); }
    QWord& operator=(const QWord& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
static inline QWord Sub(const QWord& a, const QWord& b)
{
    QWord r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline f32 Normalize(QWord* v)
{
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
                 : "=f"(r) : "r"(v) : "$8", "memory");
    return r;
}
struct Obj { f32 f0; u32 pad[3]; QWord a; QWord b; };
#define F(q,i) (((f32*)&(q))[i])
void kn__VecSet__set(Obj* o, const QWord* p, const QWord* q) asm("kn__VecSet__set");
// Sets a vector pair: the difference of two points and its flat part, both normalized.
/*TARGET 0010b620*/
/*NOSYM*/ void kn__VecSet__set(Obj* o, const QWord* p, const QWord* q);
void kn__VecSet__set(Obj* o, const QWord* p, const QWord* q)
{
    o->a = Sub(*p, *q);
    o->f0 = F(o->a, 1);
    o->b = o->a;
    o->b.v[1] = 0;
    F(o->a, 3) = Normalize(&o->a);
    F(o->b, 3) = Normalize(&o->b);
}
}  // namespace n0010b620

// 0010b6e8 (was gap, never written)
namespace n0010b6e8 {
// Maps id `id` (2, 3, 5-13, 15, 200-204) to its table index 0-18, or -1 if unknown.
s32 func_0010b6e8(s32 id) asm("func_0010b6e8");
s32 func_0010b6e8(s32 id) {
    switch (id) {
    case 2: return 0;
    case 3: return 1;
    case 5: return 2;
    case 15: return 3;
    case 6: return 4;
    case 7: return 5;
    case 8: return 6;
    case 9: return 7;
    case 10: return 8;
    case 11: return 9;
    case 12: return 10;
    case 13: return 11;
    case 200: return 14;
    case 201: return 15;
    case 202: return 16;
    case 203: return 17;
    case 204: return 18;
    }
    return -1;
}
}

// 0010b7e0 (was gap, never written): id -> pointer into the D_00341800 block (same id map as 0x10b6e8).
namespace n0010b7e0 {
extern s32 D_00341800[] asm("D_00341800");
// The offset must be read as *(s32*)((u8*)D + k*4): as D[k] (or through an inline helper) gcc builds the
// base first and CSEs it into each load; retail shares the lui only for k == 0.
#define TAB(k) { s32 o = *(s32*)((u8*)D_00341800 + (k) * 4); return (u8*)D_00341800 + o; }
// Returns the table entry for id `id` (ids 2, 3, 5-13, 15 and 200-204 map to slots
// 0-18), or 0 if unknown.
void* func_0010b7e0(s32 id) asm("func_0010b7e0");
void* func_0010b7e0(s32 id) {
    switch (id) {
    case 2: TAB(0)
    case 3: TAB(1)
    case 5: TAB(2)
    case 15: TAB(3)
    case 6: TAB(4)
    case 7: TAB(5)
    case 8: TAB(6)
    case 9: TAB(7)
    case 10: TAB(8)
    case 11: TAB(9)
    case 12: TAB(10)
    case 13: TAB(11)
    case 200: TAB(14)
    case 201: TAB(15)
    case 202: TAB(16)
    case 203: TAB(17)
    case 204: TAB(18)
    }
    return 0;
}
#undef TAB
}  // namespace n0010b7e0
