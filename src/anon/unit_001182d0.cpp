/*
 * System overview: Stitch's ukulele attack and action scoring (kn::Stitch).
 * What it does in the game: counts the visible enemies, checks the HP ratio condition, scores an
 *   action choice (where to move and which way to face) and makes the ukulele attack, hitting each
 *   enemy around Stitch.
 * Main functions: kn::Stitch::ukulele_strike, kn_stitch_count_visible_enemies,
 *   kn_stitch_cond_hp_ratio_with_enemies, the action scoring function.
 * Connections: the other Stitch units (unit_001178b8.cpp, unit_00118958.cpp), YS::ATTACK and
 *   YS::TARGET.
 */
// Linked unit 0x00117778-0x00119bf8.
#include "../naka/libkn/stitch.hpp"
#include "../common/types.h"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>

// 001182d0 (was src/anon/batch_w26.cpp)
namespace n001182d0 {
void* kn__Friend__eachEnemy(void*) asm("kn__Friend__eachEnemy");
s32 obj_is_culling(void*) asm("_ZN2YS3OBJ10is_cullingEv");
/*TARGET 001182d0*/
// Allocates a 288-byte object from the allocator and initialises it.
// 001024b0: moved to src/global/unit_001022c0.cpp

// Counts objects that are not culled.
s32 kn_stitch_count_visible_enemies(void) asm("kn_stitch_count_visible_enemies");
// Allocates a 288-byte object from the allocator and initialises it.
// 001024b0: moved to src/global/unit_001022c0.cpp

// Counts objects that are not culled.
s32 kn_stitch_count_visible_enemies(void) {
    s32 n = 0;
    void* p = 0;
    while ((p = kn__Friend__eachEnemy(p)) != 0) {
        if (!obj_is_culling(p)) n++;
    }
    return n;
}
}  // namespace n001182d0

// 00118328 (was src/anon/tiny_auto80_queue.cpp)
namespace n00118328 {
u32 kn__Friend__checkHpRatio(...) asm("kn__Friend__checkHpRatio");
// count_reached_threshold
extern "C" u32 func_00111e38(...) asm("func_00111e38");
u32 kn_stitch_count_visible_enemies(...) asm("kn_stitch_count_visible_enemies");
// Stitch condition: true when the party member's HP ratio check passes and at least one enemy is
// visible.
/*TARGET 00118328*/
u32 kn_stitch_cond_hp_ratio_with_enemies(u32 a0) asm("_Z36kn_stitch_cond_hp_ratio_with_enemiesj");
u32 kn_stitch_cond_hp_ratio_with_enemies(u32 a0) {
    u32 s0 = a0;
    u32 r2 = func_00111e38(0u);
    u32 friendData = *(u32*)((u32)s0 + (s32)(20));
    u32 cond = ((u32(*)(u32, f32))kn__Friend__checkHpRatio)(r2, *(f32*)((u32)friendData + (s32)(8)));
    u32 result = 0u;
    if (cond != 0u) {
        cond = kn_stitch_count_visible_enemies();
        result = (u32)((s32)0 < (s32)cond);
    }
    return result;
}
}  // namespace n00118328

// 00118378 (was src/anon/batch_w2043.cpp)
namespace n00118378 {
struct W2043b_Tg;
// 0x0010e130: definition moved into src/anon/unit_0010dee8.cpp


struct W2043b_Vq {
    f32 x, y, z, w;
    W2043b_Vq& operator=(const W2043b_Vq& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline W2043b_Vq W2043b_vsub(const W2043b_Vq& a, const W2043b_Vq& b) {
    W2043b_Vq r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
                 : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline f32 W2043b_vnormalize(W2043b_Vq* v) {
    f32 len;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
        : "=f"(len) : "r"(v) : "$8", "memory");
    return len;
}
struct W2043b_TgVt { u8 pad[0x60]; s32 (*f60)(W2043b_Tg*); void (*f64)(W2043b_Tg*, void*); };
struct W2043b_Tg { W2043b_TgVt* vt; };
struct W2043b_Hdl { W2043b_Tg* p; u8 pad[0x1c]; };
struct W2043b_Res { W2043b_Vq a; W2043b_Vq b; };
struct W2043b_Ent { W2043b_Vq v; u8 pad[8]; u32 f18; };
struct W2043b_Obj { u8 p0[4]; u32 f4; u8 p1[0x620 - 8]; void* f620; s32 f624; };
void* kn__getCamera(s32) asm("kn__getCamera");
void kn__Camera__getPosition(void*, W2043b_Vq*) asm("kn__Camera__getPosition");
void* func_001050d8(u32) asm("func_001050d8");
void YS__ATTACK__ATTACK_2(void*, u32, u32, u32, u32, s32, s32) asm("YS__ATTACK__ATTACK_2");
void func_00190128(void*) asm("func_00190128");
void* YS__TARGET__each(W2043b_Hdl*, void*) asm("YS__TARGET__each");
s32 kn__Friend__is_active_enemy_target(W2043b_Hdl*) asm("kn__Friend__is_active_enemy_target");
s32 func_001901c0(W2043b_Hdl*) asm("func_001901c0");
s32 YS__ATTACK__is_strike(void*, W2043b_Tg*) asm("YS__ATTACK__is_strike");
s32 func_0019c410(W2043b_Tg*) asm("func_0019c410");
void* kn__Friend__target2hitCollision(W2043b_Hdl*) asm("kn__Friend__target2hitCollision");
void YS__COLLISION__set(W2043b_Res*, W2043b_Tg*, void*) asm("YS__COLLISION__set");
W2043b_Ent* YS__ATTACK__strike(void*, W2043b_Tg*, u32, u32) asm("YS__ATTACK__strike");
void YS__DAMAGE__Free(W2043b_Ent*) asm("YS__DAMAGE__Free");
void YS__PRIZE__Appear(W2043b_Vq*, s32) asm("YS__PRIZE__Appear");
// Stitch's ukulele attack (the summon friend): makes the attack at Stitch's position and
// hits each enemy target in range.
/*TARGET 00118378*/
void kn__Stitch__ukulele_strike(W2043b_Obj* o, s32 a1) asm("kn__Stitch__ukulele_strike");
void kn__Stitch__ukulele_strike(W2043b_Obj* o, s32 a1) {
    W2043b_Vq base;
    W2043b_Vq dir;
    kn__Camera__getPosition(kn__getCamera(1), &base);
    if (o->f620 == 0) {
        void* p = func_001050d8(208);
        YS__ATTACK__ATTACK_2(p, o->f4, 0, 1210, 0, -1, -1);
        o->f620 = p;
        o->f624 = a1;
    }
    void* n = 0;
    W2043b_Hdl it;
    func_00190128(&it);
    W2043b_Res r;
    r.a.w = 0;
    func_00190128(&it);
    while ((n = YS__TARGET__each(&it, n)) != 0) {
        if (!kn__Friend__is_active_enemy_target(&it)) continue;
        if (!func_001901c0(&it)) continue;
        W2043b_Tg* t = it.p;
        if (!YS__ATTACK__is_strike(o->f620, t)) continue;
        if (func_0019c410(t)) continue;
        void* v = kn__Friend__target2hitCollision(&it);
        if (!v) continue;
        YS__COLLISION__set(&r, t, v);
        dir = W2043b_vsub(r.b, base);
        W2043b_vnormalize(&dir);
        W2043b_Ent* e = YS__ATTACK__strike(o->f620, t, 0, 0);
        if (!e) continue;
        s32 f = (e->f18 & 1) ^ 1;
        e->v = dir;
        t->vt->f64(t, e);
        YS__DAMAGE__Free(e);
        if (!f) continue;
        if (!t->vt->f60(t)) YS__PRIZE__Appear(&r.b, 111);
    }
}
}  // namespace n00118378


// 001185b0: never-written friend action handler (same shape as 0x118998).
namespace n001185b0 {
struct V1185b0b {
    f32 x, y, z, w;
    V1185b0b() {}
};
struct V1185b0 {
    f32 x, y, z, w;
    V1185b0() {}
    V1185b0& operator=(const V1185b0& o)
    {
        if (this != &o) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    V1185b0& operator=(const V1185b0b& o)
    {
        if ((void*)this != (void*)&o) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    V1185b0b sub(const V1185b0& b) const
    {
        V1185b0b r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
    V1185b0 operator-(const V1185b0& b) const
    {
        V1185b0 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
    void zero() { asm volatile(".set noreorder\n\tvsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(this) : "memory"); }
    f32 normalize()
    {
        f32 len;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)\n\t.set reorder" : "=f"(len) : "r"(this) : "$8", "memory");
        return len;
    }
} __attribute__((aligned(16)));
struct Tgt1185b0;
void func_00190128(Tgt1185b0*) asm("_ZN2YS6TARGETC1Ev");
struct Tgt1185b0 {
    s32 f0, f4, f8, f12, f16;
    Tgt1185b0() { func_00190128(this); }
};
struct Model1185b0 { u8 pad0[268]; u32 f268; u8 pad1[340 - 272]; s32 f340; u8 pad2[352 - 344]; u32 f352; };
struct Who1185b0 {
    u8 pad0[4];
    Model1185b0* model;
    u8 pad1[1576 - 8];
    f32 maxSpeed;
    u8 pad2[1588 - 1580];
    s32 state;
    u8 pad3[1600 - 1592];
    V1185b0 from;
    V1185b0 to;
    V1185b0 dir;
};
extern f32 dk_vsync_inv_func_frame_time asm("dk_vsync_inv_func_frame_time");
void func_00190878(Tgt1185b0*, s32, s32) asm("_ZN2YS6TARGET7set_objEPNS_3OBJEi");
s32 func_001b58a8(void) asm("_ZN2YS5LIMIT6IsExecEv");
s32 kn__Friend__isContinueAction(Model1185b0*) asm("kn__Friend__isContinueAction");
u32 kn_stitch_cond_hp_ratio_with_enemies(Who1185b0*) asm("_Z36kn_stitch_cond_hp_ratio_with_enemiesj");
void kn__Stitch__calc_move_target(Who1185b0*, s32) asm("kn__Stitch__calc_move_target");
void kn__Stitch__updateYawFromDir(Who1185b0*) asm("kn__Stitch__updateYawFromDir");
s32 kn__Stitch__isNearTarget(Who1185b0*) asm("kn__Stitch__isNearTarget");
void YS__MOTION__start_2(void*, s32, f32, f32) asm("YS__MOTION__start_2");
void func_0017f5e0(void*, s32, f32, f32, void*) asm("func_0017f5e0");
void* kn__Stitch__startEffect(Who1185b0*, s32, Model1185b0*, s32, s32, s32, s32, s32) asm("kn__Stitch__startEffect");
void entry64_set_bit10(Who1185b0*, void*) asm("entry64_set_bit10");
void kn__Stitch__ukulele_strike(Who1185b0*, s32) asm("kn__Stitch__ukulele_strike");

// Scores one action choice for Stitch: checks HP and enemies, works out where
// to move and his facing, and writes the score. Returns whether the action can
// be used (probably).
s32 func_001185b0(Who1185b0* w, void* e, Tgt1185b0* t, s32* score, u8 check) asm("func_001185b0");
s32 func_001185b0(Who1185b0* w, void* e, Tgt1185b0* t, s32* score, u8 check)
{
    if (check) {
        *score = 0;
        Tgt1185b0 tmp;
        func_00190878(&tmp, 0, 0);
        *t = tmp;
        if (func_001b58a8()) return 0;
        if (w->model->f268 & 0x800) return 0;
        if (w->model->f352 & 0x40000000) return 0;
        if (!kn__Friend__isContinueAction(w->model)) {
            if (!kn_stitch_cond_hp_ratio_with_enemies(w)) return 0;
        ret1:
            return 1;
        }
        switch (w->state) {
        case 0: case 1: case 2: case 3: return 1;
        case 4: return 0;
        }
        goto ret1;
    }
    if (!kn__Friend__isContinueAction(w->model)) {
        w->state = 0;
        kn__Stitch__calc_move_target(w, 6);
    }
    switch (w->state) {
    case 0: {
        w->dir = w->to - w->from;
        f32 len = w->dir.normalize();
        f32 sp = len * dk_vsync_inv_func_frame_time;
        w->dir.w = sp;
        if (w->maxSpeed < sp) w->dir.w = w->maxSpeed;
        kn__Stitch__updateYawFromDir(w);
        if (len < 100.0f) {
            w->to.w = 0.0f;
            w->state++;
        }
        break;
    }
    case 1: {
        w->dir = w->to.sub(w->from);
        f32 sp = w->dir.normalize() * dk_vsync_inv_func_frame_time;
        w->dir.w = sp;
        if (w->maxSpeed < sp) w->dir.w = w->maxSpeed;
        if (kn__Stitch__isNearTarget(w)) w->state++;
        break;
    }
    case 2: case 3: {
        w->dir.zero();
        w->from = w->to;
        if (w->state == 2) {
            YS__MOTION__start_2((u8*)w->model + 320, 203, 0.0f, 0.0f);
            func_0017f5e0((u8*)w->model + 320, 0, 0.0f, 0.0f, 0);
            kn__Stitch__startEffect(w, 12, 0, -1, 203, 0, 1, 0);
            entry64_set_bit10(w, kn__Stitch__startEffect(w, 13, w->model, 19, 203, 0, 1, 0));
            w->state++;
        } else if (w->model->f340 != 203 || (w->model->f352 & 2)) {
            w->state++;
        }
        kn__Stitch__ukulele_strike(w, 203);
        break;
    }
    }
    return 1;
}
}  // namespace n001185b0
