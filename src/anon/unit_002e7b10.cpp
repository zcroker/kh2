/*
 * System overview: script trap functions in the Ts namespace.
 * What it does in the game: built-in calls for object scripts: a target searcher (init, search,
 * count, old target), distance to target, object hop/stop/party attack, prize appear, skateboard
 * tricks and score count, the Twilight Town ball blow, dice/card action specs, bg hit normal,
 * and Larxene's death.
 * Main functions: Ts::trap_target_searcher_init/search_obj/get_target_num/get_old,
 * Ts::trap_target_dist, Ts::trap_obj_hop_direct/stop/party_attack/tt_ball_blow,
 * Ts::trap_prize_appear,
 * Ts::trap_skateboard_trick, Ts::trap_skateboardscore_add_count, Ts::trap_dice_set_spec,
 * Ts::trap_bghit_get_normal, Ts::trap_larxene_dead.
 * Connections: Ts::TARGET_SEARCHER, Ts::ACTION_CARD/ACTION_DICE, Ts::ACTION_SKATEBOARDEDGE,
 * Ts::SKATEBOARDSCORE (unit_002ecdb0.cpp).
 */
// Linked unit 0x002e7ae0-0x002e8b50 (one namespace per old matched source; 26 gap functions written).
#include "../common/types.h"
#include <stdarg.h>
#include "../yasui/libys/attack.hpp"
#include "../yasui/libys/battlereport.hpp"
#include "../yasui/libys/progress.hpp"
#include "../yasui/libys/party_obj.h"
#include "unit_002e7b10_structs.hpp"

// 002e7ae0 (was an unwritten gap)
namespace g002e7ae0 {
void ryj__SHAKE__Start(f32, f32, f32, f32, f32, f32, f32) asm("ryj__SHAKE__Start");
void gap_002e7ae0(f32* v) asm("gap_002e7ae0");
void gap_002e7ae0(f32* v) { ryj__SHAKE__Start(v[0], v[1], v[2], v[3], v[4], v[5], v[6]); }
}  // namespace g002e7ae0

// 002e7b10 (was src/anon/batch_w2.cpp)
namespace n002e7b10 {
void YS__PRIZE__Appear(u32, u32) asm("YS__PRIZE__Appear");
/*TARGET 002e7b10*/
// 0x002ba330: definition moved into src/anon/unit_002b9ab8.cpp

void Ts__trap_prize_appear(u32* v) asm("Ts__trap_prize_appear");
// 0x002ba330: definition moved into src/anon/unit_002b9ab8.cpp

void Ts__trap_prize_appear(u32* v) {
    u32 a = v[0];
    YS__PRIZE__Appear(a, v[1]);
}
}  // namespace n002e7b10

// 002e7b30 (was an unwritten gap)
namespace g002e7b30 {
extern TsTrapObj* ys_player asm("ys_player");
void gap_002e7b30(u32* v) asm("gap_002e7b30");
void gap_002e7b30(u32* v) { v[0] = ys_player->field_b50; }
}  // namespace g002e7b30

// 002e7b48 (was src/anon/tiny_wrappers_imp.cpp)
namespace n002e7b48 {
u32 func_0016bd60(u32, u32, u32, u32) asm("_Z13func_0016bd60jjjj");
/*TARGET 002e7b48*/
// 0x002df1a8: definition moved into src/anon/unit_002de3c8.cpp

// 002e3890: moved to src/anon/unit_002e2f08.cpp

u32 func_002e7b48(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002e7b48jjjj");
// 0x002df1a8: definition moved into src/anon/unit_002de3c8.cpp

// 002e3890: moved to src/anon/unit_002e2f08.cpp

extern u32 ys_player asm("ys_player");
u32 func_002e7b48(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3;
    r5 = (u32)((s32)0u + (43));
    r4 = ys_player;
    return func_0016bd60(r4, r5, r6, r7);
}
}  // namespace n002e7b48

// 002e7b68 (was src/anon/tiny_wrappers_imp.cpp)
namespace n002e7b68 {
u32 func_0016bd60(u32, u32, u32, u32) asm("_Z13func_0016bd60jjjj");
/*TARGET 002e7b68*/
u32 func_002e7b68(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002e7b68jjjj");
extern u32 ys_player asm("ys_player");
u32 func_002e7b68(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3;
    r5 = (u32)((s32)0u + (46));
    r4 = ys_player;
    return func_0016bd60(r4, r5, r6, r7);
}
}  // namespace n002e7b68

// 002e7b88 (was src/anon/batch_w3.cpp)
namespace n002e7b88 {
// 0x002c0700: definition moved into src/anon/unit_002bebd0.cpp

void Ts__ACTION_DICE__SetSpec(f32, f32, f32, f32) asm("Ts__ACTION_DICE__SetSpec");
/*TARGET 002e7b88*/
void Ts__trap_dice_set_spec(f32* v) asm("Ts__trap_dice_set_spec");
void Ts__trap_dice_set_spec(f32* v) { Ts__ACTION_DICE__SetSpec(v[0], v[1], v[2], v[3]); }
}  // namespace n002e7b88

// 002e7bb0 (was an unwritten gap)
namespace g002e7bb0 {
void Ts__ACTION_CARD__SetSpec(f32, f32, f32, f32, f32, f32, f32) asm("Ts__ACTION_CARD__SetSpec");
void gap_002e7bb0(f32* v) asm("gap_002e7bb0");
void gap_002e7bb0(f32* v) { Ts__ACTION_CARD__SetSpec(v[0], v[1], v[2], v[3], v[4], v[5], v[6]); }
}  // namespace g002e7bb0

// 002e7be0 (was src/anon/batch_w3.cpp)
namespace n002e7be0 {
void Ts__TARGET_SEARCHER__init(s32, s32) asm("Ts__TARGET_SEARCHER__init");
/*TARGET 002e7be0*/
void Ts__trap_target_searcher_init(BD_VALUE* bd) asm("Ts__trap_target_searcher_init");
void Ts__trap_target_searcher_init(BD_VALUE* bd) {
    BD_VALUE a = bd[0];
    Ts__TARGET_SEARCHER__init(a.i, bd[1].i);
}
}  // namespace n002e7be0

// 002e7c00 (was src/anon/tiny_wrappers_more.cpp)
namespace n002e7c00 {
u32 Ts__TARGET_SEARCHER__reset(u32, u32, u32, u32) asm("_Z26Ts__TARGET_SEARCHER__resetjjjj");
/*TARGET 002e7c00*/
// 002e7aa0: _GLOBAL__I_ stub, now made by gcc in src/anon/unit_002e7658.cpp

u32 func_002e7c00(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002e7c00jjjj");
// 002e7aa0: _GLOBAL__I_ stub, now made by gcc in src/anon/unit_002e7658.cpp

u32 func_002e7c00(u32 a0, u32 a1, u32 a2, u32 a3) {
    return Ts__TARGET_SEARCHER__reset((((u32*)a0)[0]), a1, a2, a3);
}
}  // namespace n002e7c00

// 002e7c18 (was src/anon/batch_w48.cpp)
namespace n002e7c18 {
struct Vq {
    f32 x, y, z, w;
    Vq() {}
    Vq(const Vq& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    Vq& operator=(const Vq& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
// 002e3b88: moved to src/anon/unit_002e2f08.cpp

void Ts__TARGET_SEARCHER__operator_call(u32, u32, const Vq&, const Vq&, s32, s32, s32) asm("Ts__TARGET_SEARCHER__operator_call");
// Script built-in: runs the target searcher with the given centre, direction and
// options.
/*TARGET 002e7c18*/
void Ts__trap_target_seracher_search(u32* o) asm("Ts__trap_target_seracher_search");
void Ts__trap_target_seracher_search(u32* o) {
    u32 a = o[0];
    Vq d = *(Vq*)o[3];
    Vq c = *(Vq*)o[2];
    s32 g = o[6] != 0;
    s32 e = o[4] != 0;
    s32 f = o[5] != 0;
    Ts__TARGET_SEARCHER__operator_call(a, o[1], c, d, e, f, g);
}
}  // namespace n002e7c18

// 002e7c78 (was src/anon/batch_w6.cpp)
namespace n002e7c78 {
// 002e7768: moved to src/anon/unit_002e7658.cpp

void YS__OBJ__stop(u32, u32, f32) asm("YS__OBJ__stop");
/*TARGET 002e7c78*/
void Ts__trap_obj_stop(u32* p) asm("Ts__trap_obj_stop");
void Ts__trap_obj_stop(u32* p) {
    u32 o = ((u32*)p[0])[1];
    YS__OBJ__stop(o, p[1], *(f32*)&p[2]);
}
}  // namespace n002e7c78

// 002e7ca0 (was src/anon/tiny_jal_wrappers_flex.cpp)
namespace n002e7ca0 {
u32 YS__OBJ__is_stop(u32, u32, u32, u32) asm("_Z16YS__OBJ__is_stopjjjj");
/*TARGET 002e7ca0*/
// 0x002e1140: definition moved into src/anon/unit_002de3c8.cpp

// 002e3510: moved to src/anon/unit_002e2f08.cpp

// 002e3810: moved to src/anon/unit_002e2f08.cpp

// 002e3ad8: moved to src/anon/unit_002e2f08.cpp

// 002e3c70: moved to src/anon/unit_002e2f08.cpp

// 002e3da8: moved to src/anon/unit_002e2f08.cpp

u32 func_002e7ca0(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002e7ca0jjjj");
// 0x002e1140: definition moved into src/anon/unit_002de3c8.cpp

// 002e3510: moved to src/anon/unit_002e2f08.cpp

// 002e3810: moved to src/anon/unit_002e2f08.cpp

// 002e3ad8: moved to src/anon/unit_002e2f08.cpp

// 002e3c70: moved to src/anon/unit_002e2f08.cpp

// 002e3da8: moved to src/anon/unit_002e2f08.cpp

u32 func_002e7ca0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r16 = r4;
    r15 = ((u32*)r4)[0];
    r4 = (u32)((TsTrapRef*)r15)->obj;
    r2 = YS__OBJ__is_stop(r4, r5, r6, r7);
    ((u32*)r16)[0] = r2;
    return r2;
}
}  // namespace n002e7ca0

// 002e7cd0 (was src/anon/tiny_wrappers_more.cpp)
namespace n002e7cd0 {
// 0x0016a9a0: definition moved into src/anon/unit_00169f98.cpp

u32 YS__OBJ__stop_end(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z17YS__OBJ__stop_endjjjj");
/*TARGET 002e7cd0*/
u32 func_002e7cd0(u32* a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002e7cd0jjjj");
u32 func_002e7cd0(u32* a0, u32 a1, u32 a2, u32 a3) {
    return YS__OBJ__stop_end(((u32)((TsTrapRef*)a0[0])->obj), (a0[1]), a2, a3);
}
}  // namespace n002e7cd0

// 002e7cf0 (was src/anon/tiny_jal_wrappers_flex.cpp)
namespace n002e7cf0 {
u32 YS__OBJ__is_hit_attack(u32, u32, u32, u32) asm("_Z22YS__OBJ__is_hit_attackjjjj");
// Script call adapter: asks whether the object was hit by an attack and writes the
// answer back.
/*TARGET 002e7cf0*/
u32 func_002e7cf0(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002e7cf0jjjj");
u32 func_002e7cf0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r16 = r4;
    r15 = ((u32*)r4)[0];
    r4 = (u32)((TsTrapRef*)r15)->obj;
    r2 = YS__OBJ__is_hit_attack(r4, r5, r6, r7);
    ((u32*)r16)[0] = r2;
    return r2;
}
}  // namespace n002e7cf0

// 002e7d20 (was src/anon/batch_wcx2.cpp)
// shared by the functions below (was copied into each namespace)
struct VecD;
struct QV;
struct O;
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));
struct QV {
    f32 x, y, z, w;
    QV() {}
    QV(const QV& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    QV& operator=(const QV& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct O { u8 pad[4]; u32 obj; };

namespace n002e7d20 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct Vec4 { f32 x, y, z, w; } __attribute__((aligned(16)));
// 00185138: moved to src/anon/unit_00183088.cpp

struct B32 { f32 a, y, c; u32 d; Vec4 pos; };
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
// 0x0029aac0: definition moved into src/anon/unit_00299920.cpp

struct VB30 {
    f32 x, y, z, w;
    VB30& operator=(const VB30& s) { if (this != &s) QCOPY(this, &s); return *this; }
    VB30 operator-(const VB30& b) const
    {
        VB30 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                     : : "r"(this), "r"(&b), "r"(&r) : "memory");
        return r;
    }
} __attribute__((aligned(16)));
union UD30 { u32 u; u8* p; VB30* v; };
struct B30 { f32 a, rad, c; UD30 d; VB30 pos; };
void YS__COLLISION__set(B32*, u8*, u32) asm("YS__COLLISION__set");
s32 YS__OBJ__is_exist(u8*) asm("YS__OBJ__is_exist");
u8* func_0016bba8(u8*, s32, u8*) asm("func_0016bba8");
struct Find30 { s32 idx; VB30* target; };
// Script trap: finds the target object's part that is nearest to a point.
/*TARGET 002e7d20*/
void Ts__trap_obj_near_parts(Find30* f) asm("Ts__trap_obj_near_parts");
void Ts__trap_obj_near_parts(Find30* f)
{
    f32 best = 0.0f;
    s32 idx = -1;
    u8* obj = *(u8**)(*(u8**)f + 4);
    VB30* t = f->target;
    VB30 d;
    B30 b;
    b.d.u = 0;
    YS__OBJ__is_exist(obj);
    u8* o = 0;
    while ((o = func_0016bba8(obj, 2, o)) != 0) {
        YS__COLLISION__set((B32*)&b, obj, (u32)o);
        d = *t - b.pos;
        f32 l2;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0"
                     : "=f"(l2) : "r"(&d) : "$8", "memory");
        d.w = l2;
        if (idx < 0 || l2 < best) {
            best = l2;
            idx = o[1];
        }
    }
    f->idx = idx;
}
}  // namespace n002e7d20

// 002e7e28 (was an unwritten gap)
namespace g002e7e28 {
extern QV ts_trap_result_vec asm("ts_trap_result_vec");
void gap_002e7e28(u32* v) asm("gap_002e7e28");
void gap_002e7e28(u32* v) {
    ts_trap_result_vec = *(QV*)((TsTrapRef*)v[0])->obj->field_8a0;
    v[0] = (u32)&ts_trap_result_vec;
}
}  // namespace g002e7e28

// 002e7e58 (was src/anon/batch_w66.cpp)
namespace n002e7e58 {
struct Vq {
    f32 x, y, z, w;
    Vq& operator=(const Vq& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
// 0x002d56a0: definition moved into src/anon/unit_002d4548.cpp
// ---- 002e7e58
void func_0016bd60(u8*, s32) asm("func_0016bd60");
// Script call that blows the Twilight Town ball: sets its velocity from a direction and
// speed and plays its blow motion.
/*TARGET 002e7e58*/
void Ts__trap_obj_tt_ball_blow(u8** p) asm("Ts__trap_obj_tt_ball_blow");
void Ts__trap_obj_tt_ball_blow(u8** p) {
    TsTrapObj* o = ((TsTrapRef*)p[0])->obj;
    Vq* v = (Vq*)o->field_20;
    *v = *(Vq*)p[1];
    o->field_20_u[1] = 0;
    asm volatile("lqc2 $vf1, 0(%0)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\t"
                 "vsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, $f0\n\tvnop\n\t"
                 "vdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(v) : "$8", "$f0", "memory");
    asm volatile("lqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(v), "f"(((f32*)p)[3]) : "$8", "memory");
    o->field_20[1] = -((f32*)p)[2];
    func_0016bd60((u8*)o, 36);
}
}  // namespace n002e7e58

// 002e7ef8 (was an unwritten gap)
namespace g002e7ef8 {
void Ts__ACTION_LIMIT_HOVER__Start(u32, QV, f32, f32) asm("Ts__ACTION_LIMIT_HOVER__Start");
void gap_002e7ef8(BD_VALUE* bd) asm("gap_002e7ef8");
void gap_002e7ef8(BD_VALUE* bd) { BD_VALUE a = bd[0]; u32 o = ((O*)a.p)->obj; Ts__ACTION_LIMIT_HOVER__Start(o, *(QV*)bd[1].p, bd[2].f, bd[3].f); }
}  // namespace g002e7ef8

// 002e7f38 (was src/anon/tiny_wrappers_more.cpp)
namespace n002e7f38 {
u32 Ts__TARGET_SEARCHER__add(u32, u32, u32, u32) asm("_Z24Ts__TARGET_SEARCHER__addjjjj");
/*TARGET 002e7f38*/
u32 func_002e7f38(u32* a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002e7f38jjjj");
u32 func_002e7f38(u32* a0, u32 a1, u32 a2, u32 a3) {
    return Ts__TARGET_SEARCHER__add((a0[0]), ((u32)((TsTrapRef*)a0[1])->obj), 0xffffffffu, a3);
}
}  // namespace n002e7f38

// 002e7f60 (was an unwritten gap)
namespace g002e7f60 {
void Ts__TARGET_SEARCHER__add_2(s32, s32) asm("Ts__TARGET_SEARCHER__add_2");
void gap_002e7f60(BD_VALUE* bd) asm("gap_002e7f60");
void gap_002e7f60(BD_VALUE* bd) {
    BD_VALUE a = bd[0];
    Ts__TARGET_SEARCHER__add_2(a.i, bd[1].i);
}
}  // namespace g002e7f60

// 002e7f80 (was src/anon/batch_w45.cpp)
namespace n002e7f80 {
void func_00190128(void*) asm("func_00190128");
void Ts__TARGET_SEARCHER__operator_call(u8*, void*, void*, void*, u32, u32, u32) asm("Ts__TARGET_SEARCHER__operator_call");
/*TARGET 002e7f80*/
// 0x002d6ec8: definition moved into src/anon/unit_002d62d0.cpp

// 002e3a78: moved to src/anon/unit_002e2f08.cpp

void Ts__trap_target_searcher_get_target_num(u32* a0) asm("Ts__trap_target_searcher_get_target_num");
// 0x002d6ec8: definition moved into src/anon/unit_002d62d0.cpp

// 002e3a78: moved to src/anon/unit_002e2f08.cpp

void Ts__trap_target_searcher_get_target_num(u32* a0) {
    u8 m[32] __attribute__((aligned(16)));
    u8 v1[16] __attribute__((aligned(16)));
    u8 v2[16] __attribute__((aligned(16)));
    func_00190128(m);
    u8* s = (u8*)a0[0];
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(v1), "r"(a0[2]) : "$8", "memory");
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(v2), "r"(a0[1]) : "$8", "memory");
    Ts__TARGET_SEARCHER__operator_call(s, m, v2, v1, 1, a0[3] != 0, 0);
    a0[0] = s[5];
}
}  // namespace n002e7f80

// 002e7ff8 (was src/anon/batch_w13.cpp)
namespace n002e7ff8 {
struct Q128 { u32 w[4]; };
f32 YS__TARGET__get_dist(void*, void*) asm("YS__TARGET__get_dist");
extern void (*yi_mcard_command_table[])(void) asm("yi_mcard_command_table");
/*TARGET 002e7ff8*/
// 0x002de810: definition moved into src/anon/unit_002de3c8.cpp

void Ts__trap_target_dist(u32* p) asm("Ts__trap_target_dist");
// 0x002de810: definition moved into src/anon/unit_002de3c8.cpp

void Ts__trap_target_dist(u32* p) {
    Q128 t;
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(&t), "r"(p[1]) : "$8", "memory");
    *(f32*)p = YS__TARGET__get_dist((void*)p[0], &t);
}
}  // namespace n002e7ff8

// 002e8038 (was src/anon/batch_w15.cpp)
namespace n002e8038 {
// Batch w15: small wrappers, destructors, list searches and leaf helpers.

struct Q16 { u32 w[4]; } __attribute__((aligned(16)));
// 0x002db7d0: definition moved into src/anon/unit_002da040.cpp

void Ts__TARGET_SEARCHER__Search(u32, u32, void*) asm("Ts__TARGET_SEARCHER__Search");
// Script call: runs a target searcher search from a given position.
/*TARGET 002e8038*/
void Ts__trap_target_searcher_search_obj(u32* p) asm("Ts__trap_target_searcher_search_obj");
void Ts__trap_target_searcher_search_obj(u32* p) {
    Q16 tmp;
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(&tmp), "r"(p[2]) : "$8", "memory");
    Ts__TARGET_SEARCHER__Search(p[0], ((u32*)p[1])[1], &tmp);
}
}  // namespace n002e8038

// 002e8070 (was src/anon/batch_w4.cpp)
namespace n002e8070 {
void func_002e9cb8(u32, u32, u32) asm("func_002e9cb8");
// 0x002d5c20: definition moved into src/anon/unit_002d4548.cpp

struct Args002e8070 {
    u32 a, b, c;
};
// Script call: gets the old target from a target searcher.
/*TARGET 002e8070*/
void Ts__trap_target_searcher_get_old(Args002e8070* p) asm("Ts__trap_target_searcher_get_old");
void Ts__trap_target_searcher_get_old(Args002e8070* p) {
    u32 b = p->b;
    u32 a = p->a;
    func_002e9cb8(a, b, p->c);
}
}  // namespace n002e8070

// 002e8098 (was an unwritten gap)
namespace g002e8098 {
void func_00190128_g(u32) asm("_ZN2YS6TARGETC1Ev");
void gap_002e8098(u32* v) asm("gap_002e8098");
void gap_002e8098(u32* v) { func_00190128_g(v[0]); }
}  // namespace g002e8098

// 002e80b0 (was src/anon/tiny_wrappers_more.cpp)
namespace n002e80b0 {
u32 YS_TARGET_set_obj(u32, u32, u32, u32) asm("_ZN2YS6TARGET7set_objEPNS_3OBJEi");
/*TARGET 002e80b0*/
u32 func_002e80b0(u32* a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002e80b0jjjj");
u32 func_002e80b0(u32* a0, u32 a1, u32 a2, u32 a3) {
    return YS_TARGET_set_obj((a0[0]), (((TsTrapRef*)a0[0])->field_0), (a0[1]), a3);
}
}  // namespace n002e80b0

// 002e80d8 (was an unwritten gap)
namespace g002e80d8 {
void gap_002e80d8(u32* v) asm("gap_002e80d8");
void gap_002e80d8(u32* v) { v[0] = (u32)((TsTrapRef*)v[0])->obj; }
}  // namespace g002e80d8

// 002e80e8 (was src/anon/tiny_wrappers_more.cpp)
namespace n002e80e8 {
u32 kn__Friend__forceWarp(u32, u32, u32, u32) asm("_Z21kn__Friend__forceWarpjjjj");
/*TARGET 002e80e8*/
u32 func_002e80e8(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002e80e8jjjj");
u32 func_002e80e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    return kn__Friend__forceWarp(((u32)((TsTrapRef*)((u32*)a0)[0])->obj), a1, a2, a3);
}
}  // namespace n002e80e8

// 002e8108 (was an unwritten gap)
namespace g002e8108 {
u32 func_0017df58(u32) asm("func_0017df58");
void gap_002e8108(u32* v) asm("gap_002e8108");
void gap_002e8108(u32* v) { v[0] = func_0017df58(v[0]); }
}  // namespace g002e8108

// 002e8138 (was src/anon/tiny_wrappers_more.cpp)
namespace n002e8138 {
u32 kn__Friend__setWarpLevel(u32, u32, u32, u32) asm("_Z24kn__Friend__setWarpLeveljjjj");
/*TARGET 002e8138*/
u32 func_002e8138(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002e8138jjjj");
u32 func_002e8138(u32 a0, u32 a1, u32 a2, u32 a3) {
    return kn__Friend__setWarpLevel((((u32*)a0)[0]), a1, a2, a3);
}
}  // namespace n002e8138

// 002e8150 (was src/ys/traps.cpp)
namespace n002e8150 {
extern void dk_LockOn_show(void*) asm("_ZN2dk6LockOn4showEv");
/*TARGET 002e8150*/
void trap_lockon_hide(BD_VALUE* bd) asm("_ZN2Ts16trap_lockon_hideEP8BD_VALUE");
void trap_lockon_hide(BD_VALUE* bd) { dk_LockOn_show(bd); }
}  // namespace n002e8150

// 002e8168 (was an unwritten gap)
namespace g002e8168 {
void dk__LockOn__hide() asm("dk__LockOn__hide");
void gap_002e8168(u32* v) asm("gap_002e8168");
void gap_002e8168(u32* v) { dk__LockOn__hide(); }
extern u32 ys_status_flags asm("ys_status_flags");
void gap_002e8180(u32* v) asm("gap_002e8180");
void gap_002e8180(u32* v) { ys_status_flags |= 0x800; }
void gap_002e8198(u32* v) asm("gap_002e8198");
void gap_002e8198(u32* v) { ys_status_flags &= ~0x800; }
}  // namespace g002e8168

// 002e81b0 (was src/anon/tiny_jal_tail_wrappers.cpp)
namespace n002e81b0 {
u32 YS__PRIZE__aladdin_drain_all() asm("_Z28YS__PRIZE__aladdin_drain_allv");
u32 ys_prizebox_get_all() asm("_Z19ys_prizebox_get_allv");
/*TARGET 002e81b0*/
// 0x00271b58: definition moved into src/anon/unit_00271900.cpp


u32 func_002e81b0(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002e81b0jjjj");
// 0x00271b58: definition moved into src/anon/unit_00271900.cpp


u32 func_002e81b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = YS__PRIZE__aladdin_drain_all();
    return ys_prizebox_get_all();
}
}  // namespace n002e81b0

// 002e81d0 (was an unwritten gap)
namespace g002e81d0 {
void skateboard_begin_ride(u32, u32) asm("skateboard_begin_ride");
void gap_002e81d0(BD_VALUE* bd) asm("gap_002e81d0");
void gap_002e81d0(BD_VALUE* bd) { O* x = (O*)bd[0].p; O* y = (O*)bd[1].p; skateboard_begin_ride(y->obj, x->obj); }
void skateboard_play_motion(u32, u32, f32) asm("skateboard_play_motion");
void gap_002e81f8(BD_VALUE* bd) asm("gap_002e81f8");
void gap_002e81f8(BD_VALUE* bd) { BD_VALUE a = bd[0]; u32 x = ((O*)a.p)->obj; skateboard_play_motion(x, bd[1].u, bd[2].f); }
}  // namespace g002e81d0

// 002e8220 (was src/anon/batch_w7.cpp)
namespace n002e8220 {
void func_002eb990(u32, u32, f32) asm("func_002eb990");
// Script-style argument block: {ptr, int, float, int}
struct Args { u32 a; u32 b; f32 c; u32 d; };
/*TARGET 002e8220*/
// 0x002ba948: definition moved into src/anon/unit_002b9ab8.cpp

void Ts__trap_skateboard_trick(Args* a) asm("Ts__trap_skateboard_trick");
// 0x002ba948: definition moved into src/anon/unit_002b9ab8.cpp

void Ts__trap_skateboard_trick(Args* a) {
    u32 p = (u32)((TsTrapRef*)a->a)->obj;
    func_002eb990(p, a->b, a->c);
}
}  // namespace n002e8220

// 002e8248 (was src/anon/tiny_wrappers_more.cpp)
namespace n002e8248 {
u32 skateboard_edge_start_on_path(u32, u32, u32, u32) asm("_Z29skateboard_edge_start_on_pathjjjj");
/*TARGET 002e8248*/
u32 func_002e8248(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002e8248jjjj");
u32 func_002e8248(u32 a0, u32 a1, u32 a2, u32 a3) {
    return skateboard_edge_start_on_path(((u32)((TsTrapRef*)((u32*)a0)[0])->obj), a1, a2, a3);
}
}  // namespace n002e8248

// 002e8268 (was an unwritten gap)
namespace g002e8268 {
void Ts__ACTION_SKATEBOARDEDGE__Jump(u32, u32, u32) asm("Ts__ACTION_SKATEBOARDEDGE__Jump");
void gap_002e8268(BD_VALUE* bd) asm("gap_002e8268");
void gap_002e8268(BD_VALUE* bd) { BD_VALUE a = bd[0]; u32 y = bd[1].u; u32 x = ((O*)a.p)->obj; Ts__ACTION_SKATEBOARDEDGE__Jump(x, y, bd[2].u); }
}  // namespace g002e8268

// 002e8290 (was src/anon/batch_w8.cpp)
namespace n002e8290 {
// 0x002bb070: definition moved into src/anon/unit_002bb070.cpp

void Ts__SKATEBOARDSCORE__add_count(u32, u32, f32) asm("Ts__SKATEBOARDSCORE__add_count");
extern u32 ts_skateboard_score_instance asm("ts_skateboard_score_instance");
struct S2e8290 { u32 a; f32 f; };
/*TARGET 002e8290*/
void Ts__trap_skateboardscore_add_count(S2e8290* p) asm("Ts__trap_skateboardscore_add_count");
void Ts__trap_skateboardscore_add_count(S2e8290* p) {
    u32 g = ts_skateboard_score_instance;
    Ts__SKATEBOARDSCORE__add_count(g, p->a, p->f);
}
}  // namespace n002e8290

// 002e82b8 (was src/anon/tiny_wrappers_more.cpp)
namespace n002e82b8 {
u32 YS_OBJ_attach_camera(u32, u32, u32, u32) asm("_ZN2YS3OBJ13attach_cameraEPN2kn7FMatrixE");
/*TARGET 002e82b8*/
u32 func_002e82b8(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002e82b8jjjj");
u32 func_002e82b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS_OBJ_attach_camera(((u32)((TsTrapRef*)((u32*)a0)[0])->obj), 0x00000000u, a2, a3);
}
}  // namespace n002e82b8

// 002e82d8 (was src/anon/tiny_wrappers_more.cpp)
namespace n002e82d8 {
u32 YS__OBJ__detach_camera(u32, u32, u32, u32) asm("_Z22YS__OBJ__detach_camerajjjj");
/*TARGET 002e82d8*/
u32 func_002e82d8(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002e82d8jjjj");
u32 func_002e82d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS__OBJ__detach_camera(((u32)((TsTrapRef*)((u32*)a0)[0])->obj), a1, a2, a3);
}
}  // namespace n002e82d8

// 002e82f8 (was an unwritten gap)
namespace g002e82f8 {
void gap_002e82f8(u32* v) asm("gap_002e82f8");
void gap_002e82f8(u32* v) { u32 m = ((TsTrapRef*)v[0])->obj->flags_10c & 0x40; v[0] = m != 0; }
}  // namespace g002e82f8

// 002e8318 (was src/anon/tiny_wrappers_more.cpp)
namespace n002e8318 {
u32 YS_OBJ_change_action(u32, u32, u32, u32) asm("_ZN2YS3OBJ13change_actionENS_6ACTION2IDE");
/*TARGET 002e8318*/
u32 func_002e8318(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002e8318jjjj");
u32 func_002e8318(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS_OBJ_change_action(((u32)((TsTrapRef*)((u32*)a0)[0])->obj), 0x00000032u, a2, a3);
}
}  // namespace n002e8318

// 002e8338 (was src/anon/tiny_wrappers_more.cpp)
namespace n002e8338 {
u32 YS_OBJ_change_action(u32, u32, u32, u32) asm("_ZN2YS3OBJ13change_actionENS_6ACTION2IDE");
/*TARGET 002e8338*/
u32 func_002e8338(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002e8338jjjj");
u32 func_002e8338(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS_OBJ_change_action(((u32)((TsTrapRef*)((u32*)a0)[0])->obj), 0x00000034u, a2, a3);
}
}  // namespace n002e8338

// 002e8358 (was src/anon/tiny_wrappers_more.cpp)
namespace n002e8358 {
u32 YS_OBJ_change_action(u32, u32, u32, u32) asm("_ZN2YS3OBJ13change_actionENS_6ACTION2IDE");
/*TARGET 002e8358*/
u32 func_002e8358(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002e8358jjjj");
u32 func_002e8358(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS_OBJ_change_action(((u32)((TsTrapRef*)((u32*)a0)[0])->obj), 0x00000039u, a2, a3);
}
}  // namespace n002e8358

// 002e8378 (was an unwritten gap)
namespace g002e8378 {
void gap_002e8378(u32* v) asm("gap_002e8378");
void gap_002e8378(u32* v) { ((TsTrapRef*)v[0])->obj->flags_10c |= 0x200; }
}  // namespace g002e8378

// 002e8390 (was src/anon/batch_w33.cpp)
namespace n002e8390 {
// 0x002de698: definition moved into src/anon/unit_002de3c8.cpp

struct Own2e8 { u8 pad[4]; void* h; };
struct Obj2e8 { Own2e8* o; void* v; f32 a; f32 b; };
void YS__OBJ__prepare_hop(void*, void*, f32, f32) asm("YS__OBJ__prepare_hop");
void func_0016bd60(void*, s32) asm("func_0016bd60");
// Script call: prepares an object hop toward a target position and switches it to action 9.
/*TARGET 002e8390*/
void Ts__trap_obj_hop_direct(Obj2e8* o) asm("Ts__trap_obj_hop_direct");
void Ts__trap_obj_hop_direct(Obj2e8* o) {
    u8 tmp[16] __attribute__((aligned(16)));
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(tmp), "r"(o->v) : "$8", "memory");
    YS__OBJ__prepare_hop(o->o->h, tmp, o->a, o->b);
    func_0016bd60(o->o->h, 9);
}
}  // namespace n002e8390

// 002e83e8 (was src/anon/tiny_wrappers_more.cpp)
namespace n002e83e8 {
u32 YS__SPECIAL_COMMAND__set_entry_488(u32, u32, u32, u32) asm("_Z34YS__SPECIAL_COMMAND__set_entry_488jjjj");
/*TARGET 002e83e8*/
u32 func_002e83e8(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002e83e8jjjj");
u32 func_002e83e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS__SPECIAL_COMMAND__set_entry_488((((u32*)a0)[0]), a1, a2, a3);
}
}  // namespace n002e83e8

// 002e8400 (was src/anon/batch_wcx.cpp)
namespace n002e8400 {
// 002e2440: moved to src/anon/unit_002e1908.cpp

u8* YS__OBJ__Each(u8*) asm("YS__OBJ__Each");
s32 YS__OBJ__is_stop(u32) asm("YS__OBJ__is_stop");
void YS__OBJ__stop(u8*, u32, f32) asm("YS__OBJ__stop");
/*TARGET 002e8400*/
struct StopAllArgs { TsTrapRef* a; u32 type; f32 time; TsTrapRef* b; };
// Script call: stops every stoppable object except the two given ones.
void Ts__trap_obj_rc_stop_all(StopAllArgs* p) asm("Ts__trap_obj_rc_stop_all");
void Ts__trap_obj_rc_stop_all(StopAllArgs* p)
{
    u8* a = (u8*)p->a->obj;
    u8* b = (u8*)p->b->obj;
    u8* n = 0;
    while ((n = YS__OBJ__Each(n))) {
        if (n == a || n == b) continue;
        if ((((TsTrapObj*)n)->flags_588 & 0x40) && !YS__OBJ__is_stop(((TsTrapObj*)n)->field_9f4)) continue;
        YS__OBJ__stop(n, p->type, p->time);
    }
}
}  // namespace n002e8400

// 002e84a8 (was an unwritten gap)
namespace g002e84a8 {
void YS__OBJ__StopEndAll(u32) asm("YS__OBJ__StopEndAll");
void gap_002e84a8(u32* v) asm("gap_002e84a8");
void gap_002e84a8(u32* v) { YS__OBJ__StopEndAll(v[0]); }
}  // namespace g002e84a8

// 002e84c0 (was src/anon/tiny_wrappers_more.cpp)
namespace n002e84c0 {
u32 YS__OBJ__StopAllByType(u32, u32, u32, u32) asm("_Z22YS__OBJ__StopAllByTypejjjj");
/*TARGET 002e84c0*/
u32 func_002e84c0(u32* a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002e84c0jjjj");
u32 func_002e84c0(u32* a0, u32 a1, u32 a2, u32 a3) {
    return YS__OBJ__StopAllByType((a0[0]), (a0[1]), a2, a3);
}
}  // namespace n002e84c0

// 002e84e0 (was an unwritten gap)
namespace g002e84e0 {
void YS__ACT__child_push(u32, u32) asm("YS__ACT__child_push");
void gap_002e84e0(u32* v) asm("gap_002e84e0");
void gap_002e84e0(u32* v) { YS__ACT__child_push((u32)((TsTrapRef*)v[0])->obj->act_300, v[1]); }
u32 YS__BGHIT__check_line(u32, QV*, QV*, u32) asm("YS__BGHIT__check_line");
// Script built-in: tests a line against the map.
void gap_002e8508(u32* v) asm("gap_002e8508");
void gap_002e8508(u32* v) {
    QV a;
    QV b;
    a = *(QV*)v[1];
    b = *(QV*)v[2];
    a.w = 1.0f;
    b.w = 1.0f;
    v[0] = YS__BGHIT__check_line(v[0], &a, &b, v[3]);
}
}  // namespace g002e84e0

// 002e8578 (was src/anon/batch_w31.cpp)
namespace n002e8578 {
void func_001d3698(void*, u32) asm("func_001d3698");
extern u8 ts_trap_result_vec[] asm("ts_trap_result_vec");
// Script built-in: gets the normal of the last map hit.
/*TARGET 002e8578*/
void Ts__trap_bghit_get_normal(u8* p) asm("Ts__trap_bghit_get_normal");
void Ts__trap_bghit_get_normal(u8* p) {
    u32 tmp[4] __attribute__((aligned(16)));
    func_001d3698(tmp, *(u32*)p);
    u8* d = ts_trap_result_vec;
    if ((u8*)tmp != d) {
        asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(tmp) : "$8", "memory");
    }
    *(u8**)p = d;
}
}  // namespace n002e8578

// 002e85c0 (was an unwritten gap)
namespace g002e85c0 {
void gap_002e85c0(u32* v) asm("gap_002e85c0");
struct Gap2e85c0V { u8 p0[20]; u32 f_14; };
void gap_002e85c0(u32* v) { v[0] = ~((Gap2e85c0V*)v[0])->f_14 != 0; }
extern QV ts_trap_result_vec asm("ts_trap_result_vec");
void gap_002e85d8(u32* v) asm("gap_002e85d8");
void gap_002e85d8(u32* v) {
    ts_trap_result_vec = *(QV*)v[0];
    v[0] = (u32)&ts_trap_result_vec;
}
}  // namespace g002e85c0

// 002e8600 (was src/ys/traps.cpp)
namespace n002e8600 {
s32 YS__BGHIT__get_kind(s32) asm("YS__BGHIT__get_kind");
/*TARGET 002e8600*/
// 002e8ce0: moved to src/anon/unit_002e8b50.cpp

// 002e9120: moved to src/anon/unit_002e8b50.cpp

void trap_bghit_get_cross_pos(BD_VALUE* bd) asm("_ZN2Ts24trap_bghit_get_cross_posEP8BD_VALUE");
// 002e8ce0: moved to src/anon/unit_002e8b50.cpp

// 002e9120: moved to src/anon/unit_002e8b50.cpp

void trap_bghit_get_cross_pos(BD_VALUE* bd) { bd->i = YS__BGHIT__get_kind(bd->i); }
}  // namespace n002e8600

// 002e8630 (was src/anon/tiny_jal_wrappers_flex.cpp)
namespace n002e8630 {
u32 Ts__XEMNAS__Get(u32, u32, u32, u32) asm("_Z15Ts__XEMNAS__Getjjjj");
// Probably gets the Xemnas object linked to an object.
/*TARGET 002e8630*/
u32 func_002e8630(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002e8630jjjj");
u32 func_002e8630(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r16 = 0u;
    r16 = r4;
    r4 = ((u32*)r4)[0];
    r2 = Ts__XEMNAS__Get(r4, r5, r6, r7);
    ((u32*)r16)[0] = r2;
    return r2;
}
}  // namespace n002e8630

// 002e8660 (was an unwritten gap)
namespace g002e8660 {
// Script call: stores three bytes into the target object's work block.
void gap_002e8660(u32* v) asm("gap_002e8660");
void gap_002e8660(u32* v) {
    u8* p = ((TsTrapRef*)v[0])->obj->field_678;
    p[41] = v[1];
    p[42] = v[2];
    p[43] = v[3];
}
void gap_002e8688(u32* v) asm("gap_002e8688");
void gap_002e8688(u32* v) { v[0] = ((TsTrapRef*)v[0])->obj->field_aec != 0; }
}  // namespace g002e8660

// 002e86a0 (was src/anon/tiny_wrappers_more.cpp)
namespace n002e86a0 {
u32 YS_OBJ_change_action(u32, u32, u32, u32) asm("_ZN2YS3OBJ13change_actionENS_6ACTION2IDE");
/*TARGET 002e86a0*/
u32 func_002e86a0(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002e86a0jjjj");
u32 func_002e86a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS_OBJ_change_action(((u32)((TsTrapRef*)((u32*)a0)[0])->obj), 0x00000013u, a2, a3);
}
}  // namespace n002e86a0

// 002e86c0 (was src/anon/tiny_jal_wrappers_flex.cpp)
namespace n002e86c0 {
u32 YS__BTLOBJ__is_damage_motion(u32, u32, u32, u32) asm("_Z28YS__BTLOBJ__is_damage_motionjjjj");
// Script call adapter: asks whether the object is playing a damage (hit reaction) motion
// and writes the answer back.
/*TARGET 002e86c0*/
u32 func_002e86c0(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002e86c0jjjj");
u32 func_002e86c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r16 = r4;
    r15 = ((u32*)r4)[0];
    r4 = (u32)((TsTrapRef*)r15)->obj;
    r2 = YS__BTLOBJ__is_damage_motion(r4, r5, r6, r7);
    ((u32*)r16)[0] = r2;
    return r2;
}
}  // namespace n002e86c0

// 002e86f0 (was src/anon/tiny_wrappers_more.cpp)
namespace n002e86f0 {
u32 YS__OBJ__show_shadow(u32, u32, u32, u32) asm("_Z20YS__OBJ__show_shadowjjjj");
/*TARGET 002e86f0*/
u32 func_002e86f0(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002e86f0jjjj");
u32 func_002e86f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS__OBJ__show_shadow(((u32)((TsTrapRef*)((u32*)a0)[0])->obj), a1, a2, a3);
}
}  // namespace n002e86f0

// 002e8710 (was an unwritten gap)
namespace g002e8710 {
void gap_002e8710(u32* v) asm("gap_002e8710");
void gap_002e8710(u32* v) {
    if (v[1]) ((TsTrapRef*)v[0])->obj->flags_768 |= 0x20;
    else ((TsTrapRef*)v[0])->obj->flags_768 &= ~0x20;
}
void gap_002e8750(u32* v) asm("gap_002e8750");
void gap_002e8750(u32* v) {
    u8* p = (u8*)((TsTrapRef*)v[0])->obj->field_ad0;
    asm volatile(".set noreorder\n\tvsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(p) : "memory");
}
}  // namespace g002e8710

// 002e8770 (was src/anon/batch_w49.cpp)
namespace n002e8770 {
// 00199468: moved to src/anon/unit_001991a8.cpp

struct NoTail { ~NoTail() {} };
// 0x002636b0: definition moved into src/anon/unit_002632d0.cpp

u32 func_00190140(u8*) asm("func_00190140");
u32 func_00176fb0(u8*, u32) asm("func_00176fb0");
void YS__PARTY__partyattack(u8*, u32, u8*) asm("YS__PARTY__partyattack");
// Script built-in: makes a party member start a party attack on its lock-on target.
/*TARGET 002e8770*/
void Ts__trap_obj_party_attack(u8** a) asm("Ts__trap_obj_party_attack");
void Ts__trap_obj_party_attack(u8** a) {
    NoTail g;
    YsPartyObj* o = (YsPartyObj*)a[0];
    if (o->flags_588 & 0x80) {
        u8* q = (u8*)o->lockon + 4;
        func_00190140(q);
        YS__PARTY__partyattack((u8*)o, func_00176fb0((u8*)o, (u32)a[1]), q);
    }
}
}  // namespace n002e8770

// 002e87e0 (was src/anon/batch_wcx2.cpp)
namespace n002e87e0 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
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
#define QCOPY_2e87e0(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct V2e87e0 {
    f32 x, y, z, w;
    V2e87e0() {}
    V2e87e0(const V2e87e0& o) { QCOPY_2e87e0(this, &o); }
    V2e87e0& operator=(const V2e87e0& o) { if (this != &o) QCOPY_2e87e0(this, &o); return *this; }
} __attribute__((aligned(16)));
static inline V2e87e0 Cross2e87e0(const V2e87e0& a, const V2e87e0& b)
{
    V2e87e0 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf3, $vf0, $vf0\n\t"
                 "vopmula.xyz ACC, $vf1, $vf2\n\tvopmsub.xyz $vf3, $vf2, $vf1\n\tsqc2 $vf3, 0(%0)\n\t.set reorder"
                 : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline V2e87e0 Scale2e87e0(const V2e87e0& a, f32 k)
{
    V2e87e0 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(&r), "r"(&a), "f"(k) : "$8", "memory");
    return r;
}
static inline f32 Normalize2e87e0(V2e87e0* v)
{
    f32 len;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\t"
                 "vsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\t"
                 "vdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
                 : "=f"(len) : "r"(v) : "$8", "memory");
    return len;
}
struct M2e87e0 { V2e87e0 r[4]; V2e87e0 t; };
struct A2e87e0 { V2e87e0* dir; V2e87e0* up; };
extern V2e87e0 ts_trap_result_vec asm("ts_trap_result_vec");
void func_0011b6a8_2e87e0(M2e87e0*) asm("fmatrix_set_identity");
void fmatrix_to_euler_nearest(M2e87e0*, V2e87e0*) asm("fmatrix_to_euler_nearest");
// Script trap helper: builds an orientation from a direction and up vector and turns it
// into Euler angles.
/*TARGET 002e87e0*/
void func_002e87e0(A2e87e0* a) asm("func_002e87e0");
void func_002e87e0(A2e87e0* a)
{
    M2e87e0 m;
    V2e87e0& r1 = m.r[1];
    V2e87e0& r2 = m.r[2];
    V2e87e0 z(*a->dir);
    V2e87e0* up = a->up;
    Normalize2e87e0(&z);
    Normalize2e87e0(up);
    z.w = 0.0f;
    up->w = 0.0f;
    if (up == &z) {
        z.z = z.w;
        z.y = -1.0f;
        z.x = z.w;
    }
    func_0011b6a8_2e87e0(&m);
    m.r[0] = Cross2e87e0(*up, z);
    Normalize2e87e0(&m.r[0]);
    m.r[0].w = 0.0f;
    r2 = Scale2e87e0(z, -1.0f);
    r2.w = 0.0f;
    *up = Cross2e87e0(z, m.r[0]);
    r1 = Cross2e87e0(r2, m.r[0]);
    Normalize2e87e0(&r1);
    r1.w = 0.0f;
    asm volatile("vsub.xyzw $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(&ts_trap_result_vec) : "memory");
    fmatrix_to_euler_nearest(&m, &ts_trap_result_vec);
    a->dir = &ts_trap_result_vec;
}
}  // namespace n002e87e0

// 002e8a28 (was src/anon/batch_w51.cpp)
namespace n002e8a28 {
typedef void (*VFn)(void*);
u32 func_0016a070(void*) asm("func_0016a070");
s32 YS__OBJ__Each(u32) asm("YS__OBJ__Each");
/*TARGET 002e8a28*/
// Call slot 17 on every other object with the same part number as this one.
void Ts__trap_larxene_dead(u32** p) asm("Ts__trap_larxene_dead");
// Call slot 17 on every other object with the same part number as this one.
void Ts__trap_larxene_dead(u32** p) {
    u32 me = (*p)[1];
    u32 type = func_0016a070((void*)me);
    u32 o = 0;
    while ((o = YS__OBJ__Each(o)) != 0) {
        if (func_0016a070((void*)o) == type && o != me) (*(VFn**)o)[17]((void*)o);
    }
}
}  // namespace n002e8a28

// 002e8ab0 (was an unwritten gap)
namespace g002e8ab0 {
u32 YS__STDOBJ__call_se(u32, u32) asm("YS__STDOBJ__call_se");
void gap_002e8ab0(u32* v) asm("gap_002e8ab0");
void gap_002e8ab0(u32* v) { v[0] = YS__STDOBJ__call_se((u32)((TsTrapRef*)v[0])->obj, v[1]); }
}  // namespace g002e8ab0

// 002e8ae8 (was src/anon/tiny_wrappers_more.cpp)
namespace n002e8ae8 {
u32 SOUND__destroySe(u32, u32, u32, u32) asm("_Z16SOUND__destroySejjjj");
/*TARGET 002e8ae8*/
u32 func_002e8ae8(u32* a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002e8ae8jjjj");
u32 func_002e8ae8(u32* a0, u32 a1, u32 a2, u32 a3) {
    return SOUND__destroySe((a0[0]), (a0[1]), a2, a3);
}
}  // namespace n002e8ae8

// 002e8b08 (was src/anon/batch_w1665.cpp)
namespace n002e8b08 {
// 002e3ef0: moved to src/anon/unit_002e2f08.cpp
void wt_2e8b08(u32 a, u32 b, u32 c, u32 d) asm("_Z20Ts__static_init_bodyjjjj");
/*TARGET 002e8b08*/
void wt_2e8b08(u32 a, u32 b, u32 c, u32 d) asm("_Z20Ts__static_init_bodyjjjj");
void wt_2e8b08(u32 a, u32 b, u32 c, u32 d) {}
}  // namespace n002e8b08

// 002e8b10 (was src/anon/tiny_wrappers_more.cpp)
namespace n002e8b10 {
u32 Ts__static_init_body(u32, u32, u32, u32) asm("_Z20Ts__static_init_bodyjjjj");
/*TARGET 002e8b10*/
u32 Ts__static_init(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z15Ts__static_initjjjj");
u32 Ts__static_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    return Ts__static_init_body(0x00000001u, 0x0000ffffu, a2, a3);
}
}  // namespace n002e8b10

// 002e8b30 (was an unwritten gap)
namespace g002e8b30 {
void func_002e8b08_g(u32, u32) asm("Ts__static_init_body");
void gap_002e8b30(u32* v) asm("gap_002e8b30");
void gap_002e8b30(u32* v) { func_002e8b08_g(0, 0xffff); }
}  // namespace g002e8b30

