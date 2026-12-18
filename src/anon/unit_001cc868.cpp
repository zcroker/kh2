/*
 * System overview: YS::PRIZE / PRIZE_CA, second part (0x1cc868-0x1cd078): prize motion callbacks
 *   (fall, scatter, fly to the owner), the pick-up area check, a second effect set (ys_prize_tt_effect) and
 *   the HP-orb drop on hit.
 * Classes: YS::PRIZE_TT (7), YS::PRIZE_CA (4), YS::PRIZEEFFECT (2), YS::OBJ::VTABLE_PRIZE_CA (1).
 * Functions: YS::OBJ::VTABLE_PRIZE_CA::exec, YS::PRIZEEFFECT::phase_ca_vacuum,
 *   YS::PRIZEEFFECT::vacuum_ca, YS::PRIZE_CA::PhaseReturn, YS::PRIZE_CA::VacuumRange,
 *   YS::PRIZE_TT::PRIZE_TT, YS::PRIZE_TT::PRIZE_TT_base, YS::PRIZE_TT::Scatter,
 *   YS::PRIZE_TT::_OVR_check_get, YS::PRIZE_TT::dtor and 7 more.
 * Uses: YS::BTLOBJ, YS::OBJ, YS::PRIZEEFFECT, YS::PRIZE, YS::PRIZEOBJ, dk_vsync_func_frame_time,
 *   prize_appear_scattered, rand_state, ys_prize_tt_vtable.
 */
#include "../common/types.h"
#include "unit_001cc868_obj.h"

// YS::PRIZE / PRIZE_CA, second part (0x1cc868-0x1cd078): prize motion callbacks (fall, scatter,
// fly to the owner), the pick-up area check, a second effect set (ys_prize_tt_effect) and the
// HP-orb drop on hit. unit_001cc048.cpp has the start of the file.

extern "C" {
extern f32 dk_vsync_func_frame_time;
extern u32 rand_state;
}

// ---- 0x1cc868 / 0x1cc888: falling prize
namespace p888 {
struct W63Vec { f32 x, y, z, w; } __attribute__((aligned(16)));
static inline void vsub(W63Vec* d, const W63Vec* a, const W63Vec* b) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(a), "r"(b) : "memory");
}
static inline void vadd(W63Vec* d, const W63Vec* a, const W63Vec* b) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(a), "r"(b) : "memory");
}
static inline void vscale(W63Vec* d, const W63Vec* a, f32 s) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(a), "f"(s) : "$8", "memory");
}
struct W63Body { W63Vec pos; u8 pad[32]; W63Vec vel; };
extern "C" {
s32 YS__PRIZE_CA__PhaseReturn(W63Body* b);
s32 func_001cc868(W63Body* b) {
    s32 (*move)(W63Body*) = YS__PRIZE_CA__PhaseReturn;
    return move(b);
}
// Moves pos a fifth of the way towards vel, with gravity on y; returns pos.y < 0.
s32 YS__PRIZE_CA__PhaseReturn(W63Body* b) {
    W63Vec d;
    W63Vec t;
    vsub(&t, &b->vel, &b->pos);
    vscale(&d, &t, 0.2f);
    d.y = b->vel.y * dk_vsync_func_frame_time;
    b->vel.y += dk_vsync_func_frame_time * 0.4f;
    vadd(&b->pos, &b->pos, &d);
    return b->pos.y < 0.0f;
}
}
}  // namespace p888

extern "C" {
extern u8* ys_prize_ca_instance;
struct V920 { f32 x, y, z, w; } __attribute__((aligned(16)));
void YS__OBJ__get_target_pos(V920*, u8*) asm("YS__OBJ__get_target_pos");
u8* func_001cc128(u8*, V920*) asm("_ZN2YS5PRIZE6appearEPKNS_11PRIZEEFFECT5PARAMERKN2kn7FVectorE");
void YS__PRIZEEFFECT__vacuum_ca(u8*, u32);

// Scatter up to n of the object's prizes towards `to`; 1 when it ran out.
u32 c_001cc920(u8* to, u8* from, s32 n) asm("_Z20YS__PRIZE_CA__Vacuumjjjj");
u32 c_001cc920(u8* to, u8* from, s32 n) {
    V920 pos;
    YS__OBJ__get_target_pos(&pos, from);
    s32 i = 0;
    if (n > 0) {
        while (1) {
            if (((YsPrizeHolder*)from)->prize_num == 0) {
                return 1;
            }
            u8* obj = func_001cc128(ys_prize_ca_instance, &pos);
            if (obj == 0) {
                return 1;
            }
            YS__PRIZEEFFECT__vacuum_ca(obj, (u32)to);
            i = i + 1;
            ((YsPrizeHolder*)from)->prize_num = ((YsPrizeHolder*)from)->prize_num - 1;
            if (!(i < n)) {
                break;
            }
        }
    }
    return 0;
}
}

// ---- 0x1cc9c8: send every free prize within r of the object to it
namespace p9c8 {
struct Vc {
    f32 x, y, z, w;
    Vc() {}
    Vc(const Vc& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
} __attribute__((aligned(16)));
extern "C" {
u8* YS__OBJ__get_pos(u8*);
u8* func_001c16f0(u8*, u8*);
// Pulls loose prizes within radius `r` of an object toward it (prize vacuum).
void YS__PRIZE_CA__VacuumRange(u8* o, f32 r) {
    Vc pos(*(Vc*)YS__OBJ__get_pos(o));  // obj_get_attach_or_alt
    u8* e = 0;
    while ((e = func_001c16f0((u8*)((YsPrizeHolder*)ys_prize_ca_instance)->list, e)) != 0) {
        if (((YsPrizeEffect*)e)->owner) continue;
        Vc d;
        f32 len;
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&d), "r"(e), "r"(&pos) : "memory");
        d.y = 0.0f;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2 $8, $vi22\n\tmtc1 $8, %0" : "=f"(len) : "r"(&d) : "$8");
        if (len < r) YS__PRIZEEFFECT__vacuum_ca(e, (u32)o);
    }
}
}
}  // namespace p9c8

// ---- 0x1ccaa0 / 0x1ccac0 / 0x1ccc38: prize flying to its owner
namespace pac0 {
static inline u32 rnd(void) { return rand_state *= 0x10dcd; }
static inline f32 frnd(void) { return (f32)rnd() * 2.3283064365386963e-10f; }
static inline f32 rng(f32 a, f32 b) { return b + frnd() * a; }
struct V4 { f32 x, y, z, w; };
struct VH {
    f32 x, y, z, w;
    VH() {}
    VH(const VH& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    VH& operator=(const VH& o) { if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); return *this; }
    f32 Normalize() {
        f32 r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)" : "=f"(r) : "r"(this) : "$8", "memory");
        return r;
    }
    VH& operator*=(f32 s) {
        asm volatile("lqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(this), "f"(s) : "$8", "memory");
        return *this;
    }
    VH& operator+=(const VH& b) {
        asm volatile("lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(this), "r"(&b) : "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline VH operator-(const VH& a, const VH& b) {
    VH r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline VH operator*(const VH& a, f32 s) {
    VH r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "f"(s) : "$8", "memory");
    return r;
}
static inline VH Lerp(const VH& a, const VH& b, f32 t) {
    VH r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tmfc1 $8, %3\n\tqmtc2 $8, $vf3\n\tvaddw.x $vf4, $vf0, $vf0w\n\tvsub.x $vf4, $vf4, $vf3\n\tvmulax.wxyz ACC, $vf2, $vf3x\n\tvmaddx.wxyz $vf1, $vf1, $vf4x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "r"(&b), "f"(t) : "$8", "memory");
    return r;
}
struct ObjH { VH pos; u8 pad[32]; VH vel; u8 pad2[8]; u8* owner; };
extern "C" {
VH func_0016bda8h(u8*) asm("YS__OBJ__get_target_pos");
s32 YS__PRIZEEFFECT__phase_ca_vacuum(ObjH* a0);
s32 func_001ccaa0(ObjH* effect) {
    s32 (*move)(ObjH*) = YS__PRIZEEFFECT__phase_ca_vacuum;
    return move(effect);
}
// Prize vacuum: gives the prize a random velocity and switches it to the pull-in phase.
void YS__PRIZEEFFECT__vacuum_ca(u8* prizeEffect, u32 owner) {
    *(u32*)&((YsPrizeEffect*)prizeEffect)->phase = (u32)func_001ccaa0;
    *(u32*)&((YsPrizeEffect*)prizeEffect)->owner = owner;
    V4* v = (V4*)((YsPrizeEffect*)prizeEffect)->vel;
    f32 x = rng(20.0f, -10.0f);
    f32 y = rng(10.0f, -30.0f);
    f32 z = rng(20.0f, -10.0f);
    v->x = x; v->y = y; v->z = z; v->w = 0;
}
// Prize pickup "vacuum" phase: pulls the prize toward its owner with smoothed speed and
// collects it when close.
s32 YS__PRIZEEFFECT__phase_ca_vacuum(ObjH* effect) {
    VH d = func_0016bda8h(effect->owner) - effect->pos;
    f32 len = d.Normalize();
    d *= 20.0f;
    effect->vel = Lerp(effect->vel, d, 0.1f);
    effect->pos += effect->vel * dk_vsync_func_frame_time;
    if (len < 100.0f) {
        ++((YsPrizeHolder*)effect->owner)->prize_num;
        return 0;
    }
    return 1;
}
}
}  // namespace pac0

extern "C" {
// Returns how many prizes the CA prize holder has out, or 0.
u32 GetAppearNum(void) asm("_ZN2YS8PRIZE_CA12GetAppearNumEv");
u32 GetAppearNum(void) {
    u8* prizeHolder = ys_prize_ca_instance;
    if (prizeHolder != 0) {
        YsPrizeList* t7b = ((YsPrizeHolder*)prizeHolder)->list;
        return t7b->appear_num;
    }
    u32 result = 0;
    return result;
}

void YS__PRIZEOBJ___OVR_exec(u8*);
void* func_001c16f0v(void*, void*) asm("func_001c16f0");
void* func_00186078v(void*) asm("YS__BTLOBJ__Each");
// Drains two iterators.
void YS__OBJ__VTABLE_PRIZE_CA__exec(u8* p) {
    YS__PRIZEOBJ___OVR_exec(p);
    for (void* v = 0; (v = func_001c16f0v(((YsPrizeHolder*)p)->list, v)) != 0;) ;
    for (void* w = 0; (w = func_00186078v(w)) != 0;) ;
}

void func_001ccdf0(void) {}

// ---- the second effect set (vtable ys_prize_tt_vtable, instance ys_prize_tt_effect)
extern u8 ys_prize_tt_vtable;
extern void* ys_prize_tt_effect;
u32 YS__PRIZE__PRIZE(u32, u32, u32, u32);
u32 func_001a4e30(...);
void func_001a4e30v(void*) asm("func_001a4e30");
void func_00105110(void*);

u32 YS__PRIZE_TT__PRIZE_TT_base(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r14 = 0u, r15 = 0u, r16 = 0u;
    r6 = (u32)((s32)0u + (256));
    r7 = (u32)((s32)0u + (96));
    r16 = r4;
    r2 = YS__PRIZE__PRIZE(r4, r5, r6, r7);
    r15 = (u32)&ys_prize_tt_vtable;
    ((YsVtHead*)r16)->vt = r15;
    *(u32*)&ys_prize_tt_effect = r16;
    return r2;
}

// Prize manager constructor for Twilight Town: builds the base prize manager and
// registers its instance.
u32 YS__PRIZE_TT__PRIZE_TT(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r14 = 0u, r15 = 0u, r16 = 0u;
    r6 = (u32)((s32)0u + (256));
    r7 = (u32)((s32)0u + (96));
    r16 = r4;
    r2 = YS__PRIZE__PRIZE(r4, r5, r6, r7);
    r15 = (u32)&ys_prize_tt_vtable;
    ((YsVtHead*)r16)->vt = r15;
    *(u32*)&ys_prize_tt_effect = r16;
    return r2;
}

// Prize (TT) base destructor: sets the vtable back, clears the shared prize effect and
// runs the base destructor.
u32 YS__PRIZE_TT__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r13, r14;
    r14 = (u32)&ys_prize_tt_vtable;
    ((YsVtHead*)r4)->vt = r14;
    *(u32*)&ys_prize_tt_effect = 0u;
    u32 (*fp_call4_001a4e30)(u32, u32, u32, u32) = (u32 (*)(u32, u32, u32, u32))func_001a4e30;
    r2 = fp_call4_001a4e30(r4, r5, r6, r7);
    return r2;
}

// Prize (TT) destructor: sets the vtable back, clears the shared prize effect and runs
// the base destructor.
u32 YS__PRIZE_TT__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r13, r14;
    r14 = (u32)&ys_prize_tt_vtable;
    ((YsVtHead*)r4)->vt = r14;
    *(u32*)&ys_prize_tt_effect = 0u;
    u32 (*fp_call4_001a4e30)(u32, u32, u32, u32) = (u32 (*)(u32, u32, u32, u32))func_001a4e30;
    r2 = fp_call4_001a4e30(r4, r5, r6, r7);
    return r2;
}

// Twilight Town prize destructor: clears its global effect and frees the prize.
void YS__PRIZE_TT__dtor_delete(void* p) {
    *(void**)p = &ys_prize_tt_vtable;
    ys_prize_tt_effect = 0;
    func_001a4e30v(p);
    func_00105110(p);
}

extern u8 D_0036e278[][16];
u8* prize_appear_scattered(void*, void*, void*);
// Prize TT: scatters `n` prizes and flags them.
void YS__PRIZE_TT__Scatter(void* a0, s32 a1, s32 n) {
    if (ys_prize_tt_effect) {
        s32 i;
        for (i = 0; i < n; i++) {
            YsPrizeEffect* r = (YsPrizeEffect*)prize_appear_scattered(ys_prize_tt_effect, D_0036e278[a1], a0);
            r->flags |= 4;
        }
    }
}

s32 YS__BTLOBJ__is_damage_motion(u8*);
s32 YS__BTLOBJ__is_reflect_motion(u8*);  // check_size140to150
s32 func_001c7950b(void*, void*, f32, f32) asm("YS__PRIZEEFFECT__can_get");
void func_001c79a0b(void*, void*, s32) asm("YS__PRIZEEFFECT__get");
void func_001d86a0(s32, s32);
u8* func_00186078b(u8*) asm("YS__BTLOBJ__Each");
struct Fl40 { u32 on:1; u32 rest:31; };
// Prize pickup check: gives the prize to the first battle object that can take it (not
// in damage or reflect motion) and is close enough.
void YS__PRIZE_TT___OVR_check_get(void* self, u8* a) {
    if (((Fl40*)&((YsPrizeEffect*)a)->flags)->on) {
        u8* it = 0;
        while ((it = func_00186078b(it)) != 0) {
            if (YS__BTLOBJ__is_damage_motion(it)) continue;
            if (YS__BTLOBJ__is_reflect_motion(it)) continue;
            if (((YsPrizeHolder*)it)->flags_168 & 0x40) continue;
            if (!func_001c7950b(a, it, 0.0f, 0.0f)) continue;
            func_001c79a0b(a, it, 0);
            u32 m = ((YsPrizeHolder*)it)->flags & 0x80;
            func_001d86a0(1, m == 0);
            return;
        }
    }
}
}
