/*
 * System overview: the prize effects (YS::PRIZEEFFECT), the flying orb and munny objects; this is
 *   the rest of the file that unit_001c6e58.cpp starts.
 * What it does in the game: a dropped prize fades in, bounces on the ground, counts down its life
 *   timer and, once picked up, flies toward the player (or toward its owner for drains) before it is
 *   given.
 * Main functions: phase_move, phase_get, phase_al_get, get, can_get, tick_timer,
 *   obj_bounce_on_ground, collision_to_map_from_obj, the static init of the angle constants.
 * Globals: ys_prize_effect_manager, dk_vsync_func_frame_time.
 * Connections: created and collected by YS::PRIZE (unit_001a4db0.cpp).
 * Struct layouts: src/anon/unit_001c7148_structs.hpp.
 */
// Linked unit 0x1c7148-0x1c7b88: rest of the file that src/anon/unit_001c6e58.cpp starts (effect
// objects that fly out of ys_prize_effect_manager, their step callbacks, and the static init + I/D stubs).
// The .bss globals (D_01d498c0, D_01d498c4, ys_prize_effect_manager) stay extern (symbols.ld provides them);
// the static init and both stubs are plain functions, so the retail .ctors entry stays as it is.
#include "../common/types.h"
#include "./unit_001c7148_structs.hpp"

struct NoTail { ~NoTail() {} };

// 001c7148 (from src/anon/batch_w49.cpp)
// shared by the functions below (copies differed only in field names)
struct Vq;
struct Vq {
    f32 x, y, z, w;
    Vq& operator=(const Vq& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));

namespace n001c7148 {
struct M1c7148 { Vq a, b; };
extern M1c7148 ys_prize_effect_manager asm("ys_prize_effect_manager");
void dk__Octree__collisionToMap(M1c7148*) asm("dk__Octree__collisionToMap");
// Prize: runs a map collision test along the prize's movement.
void collision_to_map_from_obj(u8* p) asm("collision_to_map_from_obj");
void collision_to_map_from_obj(u8* p) {
    M1c7148* m = &ys_prize_effect_manager;
    m->a = *(Vq*)((YsPrizeEffect*)p)->pos;
    m->a.y += ((YsPrizeEffect*)p)->prize_param[1];
    m->a.w = 1.0f;
    m->b = *(Vq*)((YsPrizeEffect*)p)->dir;
    m->b.w = 1.0f;
    dk__Octree__collisionToMap(m);
}
} // n001c7148

// 001c71b8 (from src/anon/tiny_auto80_queue.cpp)
namespace n001c71b8 {
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
// Counts down a prize effect's life timer; returns 1 while still alive (or when it does
// not time out), else 0.
s32 YS__PRIZEEFFECT__tick_timer(u8* prizeEffect) asm("YS__PRIZEEFFECT__tick_timer");
s32 YS__PRIZEEFFECT__tick_timer(u8* prizeEffect) {
    if ((((YsPrizeEffect*)prizeEffect)->flags & 4) != 0) {
        return 1;
    }

    f32 timer = ((YsPrizeEffect*)prizeEffect)->timer - dk_vsync_func_frame_time;
    ((YsPrizeEffect*)prizeEffect)->timer = timer;

    if (0.0f < timer) {
        return 1;
    }
    return 0;
}
} // n001c71b8

// 001c71f8 (from src/anon/batch_w1972.cpp)
namespace n001c71f8 {
struct W1972Vq {
    f32 x, y, z, w;
    W1972Vq& operator=(const W1972Vq& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));

struct W1972Glob { W1972Vq a, b, c, res; u8 pad40[0x30]; u64 flags; };
struct W1972Own { u8 pad0[4]; f32 y; s32 f8; };
struct W1972Ent {
    W1972Vq pos;        // 0x00
    u32 state;          // 0x10
    u8 pad14[0x14];
    u32 flags;          // 0x28
    u8 pad2c[4];
    W1972Vq vel;        // 0x30
    u8 pad40[4];
    u8 cnt;             // 0x44
    u8 pad45[7];
    W1972Own* own;      // 0x4c
};

extern W1972Glob ys_prize_effect_manager asm("ys_prize_effect_manager");
extern u8 D_001c7520[] asm("func_001c7520");

static inline W1972Vq w1972_vsub(const W1972Vq& a, const W1972Vq& b) {
    W1972Vq r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
        : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline void w1972_vzero(W1972Vq* v) {
    asm volatile("vsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(v) : "memory");
}

void collision_to_map_from_obj(W1972Ent*) asm("collision_to_map_from_obj");
void sound_create_se_at_pos(s32, W1972Ent*) asm("sound_create_se_at_pos");
f32 fabsf(f32) asm("fabsf");

// Makes a flying effect object bounce on the ground: on map contact reflects and damps
// its velocity by `k` and plays a landing sound.
void obj_bounce_on_ground(W1972Ent* o, f32 k) asm("obj_bounce_on_ground");
void obj_bounce_on_ground(W1972Ent* o, f32 k) {
    collision_to_map_from_obj(o);
    f32 vy = o->vel.y;
    if (0.0f <= vy && !(ys_prize_effect_manager.flags & (1ULL << 32))) {
        if (5.0f < vy) {
            o->vel.y = vy * k;
            if (o->cnt < 2) sound_create_se_at_pos(o->own->f8, o);
            o->cnt++;
        } else {
            w1972_vzero(&o->vel);
            o->state = (u32)D_001c7520;
        }
    }
    W1972Vq d;
    d = w1972_vsub(ys_prize_effect_manager.res, ys_prize_effect_manager.a);
    f32 lim = 0.1f;
    if (lim < fabsf(d.x - o->vel.x)) o->vel.x = -o->vel.x;
    if (lim < fabsf(d.z - o->vel.z)) o->vel.z = -o->vel.z;
    o->pos = ys_prize_effect_manager.res;
    o->pos.y -= o->own->y;
    f32 v = o->vel.y + 3.0f;
    o->vel.y = v;
    if (50.0f < v) o->vel.y = 50.0f;
    o->vel.x *= 0.95f;
    o->vel.z *= 0.95f;
    if (0.0f <= o->vel.y) o->flags |= 1;
}
} // n001c71f8

// 001c73e0 (from src/anon/batch_wlit.cpp)
namespace n001c73e0 {
u8 obj_bounce_on_ground(u32 p, f32 f) asm("obj_bounce_on_ground");
u8 YS__PRIZEEFFECT__phase_move(u32 p, u32 z) asm("YS__PRIZEEFFECT__phase_move");
u32 prize_effect_bounce_move(u32 p, u32, u32, u32) asm("_Z24prize_effect_bounce_movejjjj");
u32 prize_effect_bounce_move(u32 p, u32, u32, u32) { obj_bounce_on_ground(p, -0.8f); return YS__PRIZEEFFECT__phase_move(p, 0); }
} // n001c73e0

// 001c7420 (from src/anon/tiny_auto80_fptr4.cpp)
namespace n001c7420 {
u32 prize_effect_bounce_move(u32, u32, u32, u32) asm("_Z24prize_effect_bounce_movejjjj");
u32 YS__PRIZEEFFECT__PhaseMove_thunk(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__PRIZEEFFECT__PhaseMove_thunk");
u32 YS__PRIZEEFFECT__PhaseMove_thunk(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    u32 (*fp_call4_001c73e0)(u32, u32, u32, u32) = prize_effect_bounce_move;
    r2 = fp_call4_001c73e0(r4, r5, r6, r7);
    return r2;
}
} // n001c7420

// 001c7440 (from src/anon/batch_w90.cpp)
// Fade-in alpha while timer < 12, otherwise tick a countdown and call a hook.
namespace n001c7440 {
struct VObj { void** vt; };
void collision_to_map_from_obj(void*) asm("collision_to_map_from_obj");
void YS__PRIZEEFFECT__tick_timer(void*) asm("YS__PRIZEEFFECT__tick_timer");
void YS__PRIZEEFFECT__PhaseMove_thunk(void) asm("YS__PRIZEEFFECT__PhaseMove_thunk");
extern u64 D_01d49940 asm("D_01d49940");
// Prize effect move phase: fades it in over the first 12 frames; after that, every 30
// frames (when `flag` is set) checks map collision and may switch phase, and calls the
// owner's move handler. Then ticks the timer.
void YS__PRIZEEFFECT__phase_move(u8* self, u8 flag) asm("YS__PRIZEEFFECT__phase_move");
void YS__PRIZEEFFECT__phase_move(u8* self, u8 flag)
{
    NoTail g;
    f32 lim = 12.0f;
    f32 t = ((YsPrizeEffect*)self)->timer;
    if (t < lim) {
        ((YsPrizeEffect*)self)->alpha = (s32)(t * 255.0f / lim);
    } else {
        if (flag) {
            if (--((YsPrizeEffect*)self)->countdown == 0) {
                collision_to_map_from_obj(self);
                if (D_01d49940 & (1ULL << 32)) ((YsPrizeEffect*)self)->phase_fn = (u32)YS__PRIZEEFFECT__PhaseMove_thunk;
                ((YsPrizeEffect*)self)->countdown = 30;
            }
        }
        VObj* o = (VObj*)((YsPrizeEffect*)self)->owner;
        ((void (*)(void*, void*))o->vt[22])(o, self);
    }
    YS__PRIZEEFFECT__tick_timer(self);
}
} // n001c7440

// 001c7520 (gap, never written before): step callback, YS__PRIZEEFFECT__phase_move(self, 1).
namespace n001c7520 {
void YS__PRIZEEFFECT__phase_move(u8* self, u8 flag) asm("YS__PRIZEEFFECT__phase_move");
void func_001c7520(u8* self) asm("func_001c7520");
void func_001c7520(u8* self) {
    NoTail g;
    YS__PRIZEEFFECT__phase_move(self, 1);
}
} // n001c7520

// 001c7540 (from src/anon/batch_w289.cpp)
namespace n001c7540 {
#define QCOPY289(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QWord {
    union { u32 v[4]; f32 f[4]; };
    QWord() {}
    QWord(const QWord& o) { QCOPY289(this, &o); }
    QWord& operator=(const QWord& o) {
        if (this != &o) QCOPY289(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
struct QMat {
    QWord r[4];
    QMat() {}
    QMat& operator=(const QMat& o) {
        if (this != &o)
            asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                         : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
#undef QCOPY289
static inline QWord Add(const QWord& a, const QWord& b)
{
    QWord r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline QWord Scale(const QWord& a, f32 s)
{
    QWord r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(&r), "r"(&a), "f"(s) : "$8", "memory");
    return r;
}
static inline QWord MulV(const QMat& m, const QWord& v)
{
    QWord r;
    asm volatile("lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)"
                 : : "r"(&r), "r"(&m), "r"(&v) : "memory");
    return r;
}
extern f32 D_01d498c4 asm("D_01d498c4");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
s32 YS__OBJ__is_exist(u32) asm("YS__OBJ__is_exist");
void fmatrix_set_identity(QMat*) asm("fmatrix_set_identity");
QMat* func_0011b720(QMat*, f32) asm("func_0011b720");
QWord YS__OBJ__get_center_pos(u32) asm("YS__OBJ__get_center_pos");
// Prize get phase: counts the timer down and ends (returns 0) when it runs out or the
// target is gone; otherwise spirals the prize into the target's center and fades it with
// the timer. Returns 1.
s32 YS__PRIZEEFFECT__phase_get(u8* o) asm("YS__PRIZEEFFECT__phase_get");
s32 YS__PRIZEEFFECT__phase_get(u8* o) {
    f32 t = ((YsPrizeEffect*)o)->timer - dk_vsync_func_frame_time;
    ((YsPrizeEffect*)o)->timer = t;
    if (t <= 0.0f || !YS__OBJ__is_exist(((YsPrizeEffect*)o)->target)) return 0;
    f32 w = ((YsPrizeEffect*)o)->dir[3];
    f32 r = ((YsPrizeEffect*)o)->timer / 40.0f;
    QMat m;
    fmatrix_set_identity(&m);
    f32 s = 30.0f / (w * r);
    m = *func_0011b720(&m, s < D_01d498c4 ? s : D_01d498c4);
    *(QWord*)((YsPrizeEffect*)o)->dir = MulV(m, *(QWord*)((YsPrizeEffect*)o)->dir);
    ((YsPrizeEffect*)o)->dir[3] = w;
    *(QWord*)((YsPrizeEffect*)o)->pos = Add(Scale(*(QWord*)((YsPrizeEffect*)o)->dir, w * r), YS__OBJ__get_center_pos(((YsPrizeEffect*)o)->target));
    ((YsPrizeEffect*)o)->alpha = (s32)(r * 255.0f);
    return 1;
}
} // n001c7540

// 001c7700 (gap, never written before): step callback, YS__PRIZEEFFECT__phase_get(self).
namespace n001c7700 {
u32 YS__PRIZEEFFECT__phase_get(u32, u32, u32, u32) asm("YS__PRIZEEFFECT__phase_get");
u32 func_001c7700(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_001c7700");
u32 func_001c7700(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 (*fp)(u32, u32, u32, u32) = YS__PRIZEEFFECT__phase_get;
    return fp(a0, a1, a2, a3);
}
} // n001c7700

// 001c7720 (from src/anon/batch_w3777.cpp)
// Steers a homing object: counts f40 down, turns v30 toward the target with a
// rotation limited by 150/(speed*t), then sets pos from v30 scaled by speed*t plus the target.
// Partial asm: the "+f"(w) tie stops gcc reusing the first w*t product (the original multiplies twice),
// the "+r"(pm) tie keeps &m in s0 as the original does, and a is pinned to $f0.
namespace n001c7720 {
#define QCOPY1577(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
#define QCOPY4_1577(d, s) asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)" : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory")
struct QV1577 {
    f32 x, y, z, w;
    QV1577() {}
    QV1577(const QV1577& o) { QCOPY1577(this, &o); }
    QV1577& operator=(const QV1577& o) { if (this != &o) QCOPY1577(this, &o); return *this; }
    QV1577 operator*(f32 s) const {
        QV1577 d;
        asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&d), "r"(this), "f"(s) : "$8", "memory");
        return d;
    }
    QV1577 operator+(const QV1577& b) const {
        QV1577 r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
} __attribute__((aligned(16)));
struct QM1577 {
    QV1577 r[4];
    QM1577() {}
    QM1577& operator=(const QM1577& o) { if (this != &o) QCOPY4_1577(this, &o); return *this; }
    QV1577 operator*(const QV1577& v) const {
        QV1577 o;
        asm volatile("lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)" : : "r"(&o), "r"(this), "r"(&v) : "memory");
        return o;
    }
} __attribute__((aligned(16)));
#undef QCOPY1577
#undef QCOPY4_1577
struct Obj1c7720 {
    QV1577 pos;
    u8 pad10[6];
    u8 b16;
    u8 pad17[0x19];
    QV1577 v30;
    f32 f40;
    u32 pad44;
    u32 p48;
};
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
extern f32 D_01d498c0 asm("D_01d498c0");
void fmatrix_set_identity(QM1577*) asm("fmatrix_set_identity");
QM1577* func_0011b720(QM1577*, f32) asm("func_0011b720");
QV1577 YS__OBJ__get_center_pos(u32) asm("YS__OBJ__get_center_pos");
s32 YS__OBJ__is_exist(u32) asm("YS__OBJ__is_exist");
// Prize effect "fly to owner" phase: counts the timer down and ends (returns 0) when it
// runs out or the owner is gone; otherwise turns the direction toward the owner, moves
// closer and fades with the timer. Returns 1.
s32 YS__PRIZEEFFECT__phase_al_get(Obj1c7720* p) asm("YS__PRIZEEFFECT__phase_al_get");
s32 YS__PRIZEEFFECT__phase_al_get(Obj1c7720* p) {
    if ((p->f40 -= dk_vsync_func_frame_time) <= 0.0f || !YS__OBJ__is_exist(p->p48)) return 0;
    f32 w = p->v30.w;
    f32 t = p->f40 / 80.0f;
    QM1577 m;
    QM1577* pm = &m;
    fmatrix_set_identity(pm);
    f32 x = 150.0f / (w * t);
    f32 a = (x < D_01d498c0) ? x : D_01d498c0;
    *pm = *func_0011b720(&m, a);
    p->v30 = m * p->v30;
    p->v30.w = w;
    p->pos = p->v30 * (w * t) + YS__OBJ__get_center_pos(p->p48);
    p->b16 = (s32)(t * 255.0f);
    return 1;
}
} // n001c7720

// 001c78e0 (gap, never written before): step callback, YS__PRIZEEFFECT__phase_al_get(self).
namespace n001c78e0 {
u32 YS__PRIZEEFFECT__phase_al_get(u32, u32, u32, u32) asm("YS__PRIZEEFFECT__phase_al_get");
u32 func_001c78e0(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_001c78e0");
u32 func_001c78e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 (*fp)(u32, u32, u32, u32) = YS__PRIZEEFFECT__phase_al_get;
    return fp(a0, a1, a2, a3);
}
} // n001c78e0

// 001c7900 (from src/anon/tiny_auto80_solver.cpp)
namespace n001c7900 {
// Prize effect: calls slot 22 of its owner.
u32 YS__PRIZEEFFECT__call_owner_slot22(u32 prizeEffect, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("YS__PRIZEEFFECT__call_owner_slot22");
u32 YS__PRIZEEFFECT__call_owner_slot22(u32 prizeEffect, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 obj = (u32)((YsPrizeEffect*)prizeEffect)->owner;
    void (**vt)() = *(void (***)())obj;
    ((void (*)(u32, u32, u32, u32, u32, u32, u32, u32))vt[22])(obj, prizeEffect, a2, a3, a4, a5, a6, a7);
    return 1;
}
} // n001c7900

// 001c7930 (from src/anon/tiny_auto80_fptr4.cpp)
namespace n001c7930 {
u32 YS__PRIZEEFFECT__call_owner_slot22(u32, u32, u32, u32) asm("YS__PRIZEEFFECT__call_owner_slot22");
u32 YS__PRIZEEFFECT__call_owner_slot22_thunk(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__PRIZEEFFECT__call_owner_slot22_thunk");
u32 YS__PRIZEEFFECT__call_owner_slot22_thunk(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    u32 (*fp_call4_001c7900)(u32, u32, u32, u32) = YS__PRIZEEFFECT__call_owner_slot22;
    r2 = fp_call4_001c7900(r4, r5, r6, r7);
    return r2;
}
} // n001c7930

// 001c7950 (from src/anon/batch_w30.cpp)
namespace n001c7950 {
s32 YS__PRIZE__CanGet(void*, void*) asm("YS__PRIZE__CanGet");
struct F28 {
    u8 pad[0x28];
    u32 on : 1;
};
// Returns whether the prize is active and the object is close enough to pick it up.
s32 YS__PRIZEEFFECT__can_get(u8* p, void* o) asm("YS__PRIZEEFFECT__can_get");
s32 YS__PRIZEEFFECT__can_get(u8* p, void* o) {  // copy_quad_if_flag
    if (!((F28*)p)->on) return 0;
    f32 v[4] __attribute__((aligned(16)));
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(v), "r"(p) : "$8", "memory");
    v[1] += ((YsPrizeEffect*)p)->prize_param[1];
    return YS__PRIZE__CanGet(o, v);
}
} // n001c7950

// 001c79a0 (from src/anon/batch_w95.cpp)
namespace n001c79a0 {
static inline Vq operator-(const Vq& a, const Vq& b) {
    Vq r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline f32 Normalize(Vq& d) {
    f32 len;
    asm volatile(
        "lqc2 $vf1, 0(%1)\n\t"
        "vmul.xyz $vf2, $vf1, $vf1\n\t"
        "vaddy.x $vf2, $vf2, $vf2y\n\t"
        "vaddz.x $vf2, $vf2, $vf2z\n\t"
        "vsqrt Q, $vf2x\n\t"
        "vwaitq\n\t"
        "cfc2.ni $8, $vi22\n\t"
        "vaddq.x $vf2, $vf0, Q\n\t"
        "mtc1 $8, %0\n\t"
        "vnop\n\t"
        "vdiv Q, $vf0w, $vf2x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf1, $vf1, Q\n\t"
        "sqc2 $vf1, 0(%1)"
        : "=f"(len) : "r"(&d) : "$8", "memory");
    return len;
}
struct Homing { Vq pos; void (*step)(void); u8 pad20[28]; Vq dir; f32 speed; u32 pad68; u32 target; u32* owner; };
Vq YS__OBJ__get_center_pos(u32) asm("YS__OBJ__get_center_pos");
void sound_create_se_at_pos(u32, Vq*) asm("sound_create_se_at_pos");
void func_001c7700(void) asm("func_001c7700");
void func_001c78e0(void) asm("func_001c78e0");
// Sends a prize effect flying to `target`: stores the direction from the target's
// centre, sets speed and step routine by `mode` (40 slow, 80 fast) and plays its sound
// at the target.
void YS__PRIZEEFFECT__get(Homing* h, u32 target, s32 mode) asm("YS__PRIZEEFFECT__get");
void YS__PRIZEEFFECT__get(Homing* h, u32 target, s32 mode) {
    h->target = target;
    Vq v;
    v = YS__OBJ__get_center_pos(target);
    h->dir = h->pos - v;
    h->dir.w = Normalize(h->dir);
    switch (mode) {
    case 0:
        h->speed = 40.0f;
        h->step = func_001c7700;
        break;
    case 1:
        h->speed = 80.0f;
        h->step = func_001c78e0;
        break;
    }
    sound_create_se_at_pos(h->owner[3], &v);
}
} // n001c79a0

// 001c7ab8 (from src/anon/batch_w2032_g.cpp): static initializer (initialize, priority)
namespace n001c7ab8 {
extern f32 D_01d498c0 asm("D_01d498c0");
extern f32 D_01d498c4 asm("D_01d498c4");
extern u8 ys_prize_effect_manager asm("ys_prize_effect_manager");
void obj_reset_state_vectors(u8*) asm("obj_reset_state_vectors");
// Static setup for prize effects: sets their angle constants.
void YS__PRIZEEFFECT__static_init_destruct(u32 a, u32 b, u32, u32) asm("_Z37YS__PRIZEEFFECT__static_init_destructjjjj");
void YS__PRIZEEFFECT__static_init_destruct(u32 a, u32 b, u32, u32) {
    NoTail nt;
    if (b == 0xffff) { if (a == 1) D_01d498c0 = 0.52359873f; }
    if (b == 0xffff) { if (a == 1) D_01d498c4 = 0.5934119f; }
    if (b == 0xffff) { if (a == 1) obj_reset_state_vectors(&ys_prize_effect_manager); }
}
} // n001c7ab8

// 001c7b48 _GLOBAL__I_ stub (from src/anon/tiny_wrappers_more.cpp)
namespace n001c7b48 {
u32 YS__PRIZEEFFECT__static_init_destruct(u32, u32, u32, u32) asm("_Z37YS__PRIZEEFFECT__static_init_destructjjjj");
u32 YS__PRIZEEFFECT__static_init(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__PRIZEEFFECT__static_init");
u32 YS__PRIZEEFFECT__static_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS__PRIZEEFFECT__static_init_destruct(0x00000001u, 0x0000ffffu, a2, a3);
}
} // n001c7b48

// 001c7b68 _GLOBAL__D_ stub (gap, never written before)
namespace n001c7b68 {
u32 YS__PRIZEEFFECT__static_init_destruct(u32, u32, u32, u32) asm("_Z37YS__PRIZEEFFECT__static_init_destructjjjj");
u32 func_001c7b68(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_001c7b68");
u32 func_001c7b68(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS__PRIZEEFFECT__static_init_destruct(0x00000000u, 0x0000ffffu, a2, a3);
}
} // n001c7b68
