/*
 * System overview: the prize manager of the TR world (YS::PRIZE_TR, probably Space Paranoids), the "dead Sora" action
 *   and the Atlantica dolphin ride action.
 * What it does in the game: YS::PRIZE_TR is a prize manager variant that collects the prizes
 *   still on the field; ACTION_DEADSORA keeps only the falling speed of a knocked-out Sora;
 *   ACTION_LM_DOLPHIN steers the dolphin toward the nearest path point.
 * Main functions: YS::PRIZE_TR constructors and destructors, PrizeTrGetAll,
 *   YS::ACTION_DEADSORA::calc_movement, YS::ACTION_LM_DOLPHIN::control, calc_movement, GetNearVector,
 *   lerp_param_clamped.
 * Globals: ys_prize_tr_instance, ys_prize_tr_vtable, ys_pref_player.
 * Connections: YS::PRIZE (prize_appear_scattered), YS::MOTION and YS::MATH.
 */
#include "../common/types.h"
#include "../tozawa/cmenu_top.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"
#include "../kn/fvector.hpp"
#include "tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../yasui/libys/sora.hpp"

#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")

// ---- 001d2810 from src/anon/tiny_jal_wrappers_reloc.cpp
namespace n001d2810 {
extern u8 ys_prize_tr_instance asm("ys_prize_tr_instance");
u32 YS__PRIZE__PRIZE(u32, u32, u32, u32) asm("_Z16YS__PRIZE__PRIZEjjjj");
extern u8 ys_prize_tr_vtable asm("ys_prize_tr_vtable");
// Prize manager base constructor (TR world): builds the base prize manager and registers
// its instance.
u32 YS__PRIZE_TR__PRIZE_TR_base(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z27YS__PRIZE_TR__PRIZE_TR_basejjjj");
u32 YS__PRIZE_TR__PRIZE_TR_base(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r14 = 0u, r15 = 0u, r16 = 0u;
    r6 = (u32)((s32)0u + (100));
    r7 = (u32)((s32)0u + (96));
    r16 = r4;
    r2 = YS__PRIZE__PRIZE(r4, r5, r6, r7);
    r15 = (u32)&ys_prize_tr_vtable;
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    *(u32*)&ys_prize_tr_instance = r16;
    return r2;
}
}  // namespace n001d2810

// ---- 001d2850 from src/anon/tiny_jal_wrappers_reloc.cpp
namespace n001d2850 {
extern u8 ys_prize_tr_instance asm("ys_prize_tr_instance");
u32 YS__PRIZE__PRIZE(u32, u32, u32, u32) asm("_Z16YS__PRIZE__PRIZEjjjj");
extern u8 ys_prize_tr_vtable asm("ys_prize_tr_vtable");
// Prize manager constructor for one world (TR): builds the base prize manager and
// registers its instance.
u32 YS__PRIZE_TR__PRIZE_TR(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22YS__PRIZE_TR__PRIZE_TRjjjj");
u32 YS__PRIZE_TR__PRIZE_TR(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r14 = 0u, r15 = 0u, r16 = 0u;
    r6 = (u32)((s32)0u + (100));
    r7 = (u32)((s32)0u + (96));
    r16 = r4;
    r2 = YS__PRIZE__PRIZE(r4, r5, r6, r7);
    r15 = (u32)&ys_prize_tr_vtable;
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    *(u32*)&ys_prize_tr_instance = r16;
    return r2;
}
}  // namespace n001d2850

// ---- 001d2890 from src/anon/tiny_auto80_fptr4.cpp
namespace n001d2890 {
extern u8 ys_prize_tr_instance asm("ys_prize_tr_instance");
u32 func_001a4e30(u32, u32, u32, u32) asm("_Z13func_001a4e30jjjj");
extern u8 ys_prize_tr_vtable asm("ys_prize_tr_vtable");
// Prize manager (TR) destructor (base): clears the instance pointer and runs the base
// destructor.
u32 YS__PRIZE_TR__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23YS__PRIZE_TR__dtor_basejjjj");
u32 YS__PRIZE_TR__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r13, r14;
    r14 = (u32)&ys_prize_tr_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r14;
    *(u32*)&ys_prize_tr_instance = 0u;
    u32 (*fp_call4_001a4e30)(u32, u32, u32, u32) = func_001a4e30;
    r2 = fp_call4_001a4e30(r4, r5, r6, r7);
    return r2;
}
}  // namespace n001d2890

// ---- 001d28c0 from src/anon/tiny_auto80_fptr4.cpp
namespace n001d28c0 {
extern u8 ys_prize_tr_instance asm("ys_prize_tr_instance");
u32 func_001a4e30(u32, u32, u32, u32) asm("_Z13func_001a4e30jjjj");
extern u8 ys_prize_tr_vtable asm("ys_prize_tr_vtable");
// Prize manager (TR) destructor: clears the instance pointer and runs the base
// destructor.
u32 YS__PRIZE_TR__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z18YS__PRIZE_TR__dtorjjjj");
u32 YS__PRIZE_TR__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r13, r14;
    r14 = (u32)&ys_prize_tr_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r14;
    *(u32*)&ys_prize_tr_instance = 0u;
    u32 (*fp_call4_001a4e30)(u32, u32, u32, u32) = func_001a4e30;
    r2 = fp_call4_001a4e30(r4, r5, r6, r7);
    return r2;
}
}  // namespace n001d28c0

// ---- 001d28f0 from src/anon/batch_w18.cpp
namespace n001d28f0 {
void func_00105110(void*) asm("func_00105110");
extern void* ys_prize_tr_vtable asm("ys_prize_tr_vtable");
extern void* ys_prize_tr_instance asm("ys_prize_tr_instance");
void func_001a4e30(void*) asm("func_001a4e30");
// Treasure prize destructor: clears its global instance and frees the prize.
void YS__PRIZE_TR__dtor_delete(void** p) asm("YS__PRIZE_TR__dtor_delete");
void YS__PRIZE_TR__dtor_delete(void** p) {
    *p = &ys_prize_tr_vtable;
    ys_prize_tr_instance = 0;
    func_001a4e30(p);
    func_00105110(p);
}
}  // namespace n001d28f0

// ---- 001d2930 from src/anon/batch_w38.cpp
namespace n001d2930 {
extern void* ys_prize_tr_instance asm("ys_prize_tr_instance");
extern const f32 D_0036e3d0_x asm("D_0036e3d0");
void prize_appear_scattered(void*, const void*, void*) asm("prize_appear_scattered");
// Scatters treasure prizes around a point.
void YS__PRIZE_TR__Scatter(void* a, s32 n) asm("YS__PRIZE_TR__Scatter");
void YS__PRIZE_TR__Scatter(void* a, s32 n) {
    if (ys_prize_tr_instance) {
        for (s32 i = 0; i < n; i++) prize_appear_scattered(ys_prize_tr_instance, &D_0036e3d0_x, a);
    }
}
}  // namespace n001d2930

// ---- 001d29a0 from src/anon/batch_wcx2.cpp
// shared by the functions below (was copied into each namespace)
struct VecD;
struct VA14;
struct QW1d2;
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));
struct VA14 {
    f32 x, y, z, w;
    VA14& operator=(const VA14& s) { if (this != &s) QCOPY(this, &s); return *this; }
} __attribute__((aligned(16)));
struct QW1d2 { f32 x, y, z, w;
    QW1d2() {}
    QW1d2(const QW1d2& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    QW1d2& operator=(const QW1d2& o) { if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); return *this; }
} __attribute__((aligned(16)));

namespace n001d29a0 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
static inline VA14 operator-(const VecD& a, const VecD& b)
{
    VA14 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                 : : "r"(&a), "r"(&b), "r"(&r) : "memory");
    return r;
}
void LIGHTSET__init(void* p) asm("LIGHTSET__init");
struct PoolI {
    u8 d[112];
    PoolI() { LIGHTSET__init(this); }
    ~PoolI() {}
} __attribute__((aligned(16)));
void YS__PRIZE__CheckGetGauge(u8*, f32, s32) asm("YS__PRIZE__CheckGetGauge");
void YS__PRIZE_TR___OVR_check_get(u8* a, u8* b) asm("YS__PRIZE_TR___OVR_check_get");
void YS__PRIZE_TR___OVR_check_get(u8* a, u8* b) {
    YS__PRIZE__CheckGetGauge(b, 1.0f, 0);
}
}  // namespace n001d29a0

// parameter block read by 0x1d2930
// an unused zero word, then the block
extern "C++" const s32 R_0036e3cc asm("D_0036e3cc") = 0;
// four words (0.0f, 31.0f, 41, 42); one 16-byte object would get 8-byte alignment and pad the section
extern "C++" const f32 R_0036e3d0 asm("D_0036e3d0") = 0.0f;
extern "C++" const f32 R_0036e3d4 asm("D_0036e3d4") = 31.0f;
extern "C++" const s32 R_0036e3d8 asm("D_0036e3d8") = 41;
extern "C++" const s32 R_0036e3dc asm("D_0036e3dc") = 42;

// ---- 001d29c8 from src/anon/batch_w60.cpp
namespace n001d29c8 {
extern u8* ys_prize_tr_instance asm("ys_prize_tr_instance");
u8* func_001c16f0(void*, void*) asm("func_001c16f0");
void YS__PRIZEEFFECT__get(void*, void*, s32) asm("YS__PRIZEEFFECT__get");
void PrizeTrGetAll(void* o) asm("_ZN2YS8PRIZE_TR6GetAllEPNS_6BTLOBJE");
struct PrizeNodeV { u8 pad_0[0x48]; s32 f_48; };
// Collects all treasure prizes that are still on the field.
void PrizeTrGetAll(void* o) {
    if (!ys_prize_tr_instance) return;
    u8* n = 0;
    while ((n = func_001c16f0(*(void**)(ys_prize_tr_instance + 2548), n))) {
        if (((PrizeNodeV*)n)->f_48 == 0) YS__PRIZEEFFECT__get(n, o, 0);
    }
}
}  // namespace n001d29c8

// ---- 001d2a50 gap (never-written function)
namespace g001d2a50 {
static inline void VZero(void* p) { asm volatile("vsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(p) : "memory"); }
void func_001d2a50(u32, u8* o) asm("func_001d2a50");
void func_001d2a50(u32, u8* o) { VZero(o + 32); }
}  // namespace g001d2a50

// ---- 001d2a68 from src/anon/batch_w95.cpp
#undef QCOPY
namespace n001d2a68 {
static inline void QCOPY(void* d, const void* s) {
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
}
struct Vq {
    f32 x, y, z, w;
    Vq& operator=(const Vq& s) {
        if (this != &s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&s) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline Vq operator-(const Vq& a, const Vq& b) {
    Vq r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
union FI { f32 f; s32 i; };
static inline Vq operator*(const Vq& a, f32 s) {
    Vq r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "f"(s) : "$8", "memory");
    return r;
}
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) < (b) ? (b) : (a))
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
f32 func_00184a90(u8*) asm("func_00184a90");
Vq* YS__OBJ__get_pos(u8*) asm("YS__OBJ__get_pos");
struct VqI { FI x, y, z, w; } __attribute__((aligned(16)));
// Movement of the "dead Sora" action: keeps only the vertical speed, slowing it near the
// ground and speeding up (to 6) higher up.
Vq YS__ACTION_DEADSORA__calc_movement(u32, u8* o) asm("YS__ACTION_DEADSORA__calc_movement");
Vq YS__ACTION_DEADSORA__calc_movement(u32, u8* o) {
    VqI v;
    QCOPY(&v, o + 2144);
    v.x.i = 0;
    v.z.i = 0;
    f32 z = v.x.f;
    if (v.y.f < z) v.y.f = z;
    f32 h = MAX(z, func_00184a90(o) - YS__OBJ__get_pos(o)->y);
    if (h < 300.0f) {
        v.y.f = (v.y.f - 0.5f) * 0.95f + 0.5f;
    } else {
        v.y.f = MIN(v.y.f + dk_vsync_func_frame_time * 0.2f, 6.0f);
    }
    return *(Vq*)&v * dk_vsync_func_frame_time;
}
}  // namespace n001d2a68

// ---- 001d2bb0 gap (never-written function)
namespace g001d2bb0 {
static inline QW1d2 operator*(const QW1d2& a, f32 k) {
    QW1d2 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "f"(k) : "$8", "memory");
    return r;
}
struct Cfg { u8 p[228]; f32 f228; f32 f232; u8 q[268 - 236]; f32 lo268, hi272, lo276; };
struct Obj1d2 { u8 p0[12]; u8* f12; u8 pp[12]; f32 f28; QW1d2 v32; u8 p1[340 - 48]; s32 f340; u8 rest[2920 - 344]; f32 timer; };
extern Cfg* ys_pref_player asm("ys_pref_player");
QW1d2 v2e68(void*, Obj1d2*) asm("YS__ACTION_LM_DOLPHIN__GetNearVector");
f32 lerp_param_clamped(void*, f32) asm("lerp_param_clamped");
// Sets a homing velocity toward a target and a travel time clamped by the player
// settings.
void func_001d2bb0(void* a0, Obj1d2* o) asm("func_001d2bb0");
void func_001d2bb0(void* a0, Obj1d2* o) {
    Cfg* c = ys_pref_player;
    QW1d2 r = v2e68(a0, o);
    o->v32 = r * lerp_param_clamped(a0, r.w);
    f32 t = r.w * c->lo268;
    f32 x;
    if (t < c->lo276) x = c->lo276; else if (c->hi272 < t) x = c->hi272; else x = t;
    o->timer = x;
}
}  // namespace g001d2bb0

// ---- 001d2c78 from src/anon/batch_w1951_nsa.cpp
namespace n001d2c78 {
static inline QW1d2 operator*(const QW1d2& a, f32 k) {
    QW1d2 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "f"(k) : "$8", "memory");
    return r;
}
static inline f32 Normalize1d2(QW1d2* v) {
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
                 : "=f"(r) : "r"(v) : "$8", "memory");
    return r;
}
struct Res1d2 { s32 a, b, c; f32 f; };
struct Cfg1d2 { u8 p[280]; f32 k; };
struct Obj1d2 { u8 p0[32]; QW1d2 v32; u8 p1[320 - 48]; u8 mot[2548 - 320]; u8 tgt[2920 - 2548]; f32 timer; };
static inline __attribute__((always_inline)) void SubL(const QW1d2& a, const QW1d2& b, QW1d2* r) {asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(r), "r"(&a), "r"(&b) : "memory");}
Res1d2 YS__ACTION_LM_DOLPHIN__GetNearVector(void*, Obj1d2*) asm("YS__ACTION_LM_DOLPHIN__GetNearVector");
f32 lerp_param_clamped(void*, f32) asm("lerp_param_clamped");
void YS__OBJ__set_movement(Obj1d2*, Res1d2*, f32) asm("YS__OBJ__set_movement");
void YS__OBJ__set_wish_dir(Obj1d2*, QW1d2*) asm("YS__OBJ__set_wish_dir");
s32 Tgt1d2_is_exist(void*) asm("_ZNK2YS6TARGET8is_existEv");
QW1d2 YS__TARGET__get_pos(void*) asm("YS__TARGET__get_pos");
QW1d2 ctarget_0016bda8_1d2(Obj1d2*) asm("_Z23YS__OBJ__get_target_posjjjj");
void f17f488_1d2(void*, s32, f32, f32) asm("_Z19YS__MOTION__start_2iiff");
void push_1d2(void*, s32, f32, f32, void*) asm("_ZN2YS6MOTION4pushEiffPFvPNS_3OBJEE");
void chg_1d2(Obj1d2*, s32) asm("_ZN2YS3OBJ13change_actionENS_6ACTION2IDE");
extern Cfg1d2* ys_pref_player asm("ys_pref_player");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
// Ariel dolphin ride control: moves toward the nearest path point and, when the timer
// ends, aims at the target, plays motion 153 and changes to action 29.
void YS__ACTION_LM_DOLPHIN__control(void* a0, Obj1d2* o) asm("YS__ACTION_LM_DOLPHIN__control");
void YS__ACTION_LM_DOLPHIN__control(void* a0, Obj1d2* o) {
    Cfg1d2* cfg = ys_pref_player;
    Res1d2 r = YS__ACTION_LM_DOLPHIN__GetNearVector(a0, o);
    YS__OBJ__set_movement(o, &r, lerp_param_clamped(a0, r.f));
    QW1d2 v(o->v32);
    YS__OBJ__set_wish_dir(o, &v);
    o->timer -= dk_vsync_func_frame_time;
    if (o->timer <= 0.0f) {
        if (Tgt1d2_is_exist(o->tgt)) {
            SubL(YS__TARGET__get_pos(o->tgt), ctarget_0016bda8_1d2(o), &v);
            Normalize1d2(&v);
            o->v32 = v * cfg->k;
        }
        f17f488_1d2(o->mot, 153, 0.0f, 0.0f);
        push_1d2(o->mot, 0, 0.0f, 0.0f, 0);
        chg_1d2(o, 29);
    }
}
}  // namespace n001d2c78

// ---- 001d2e28 from src/anon/tiny_auto80_queue.cpp
namespace n001d2e28 {
struct PrefPlayerV { u8 pad_0[0xec]; f32 f_ec; };
extern u8 ys_pref_player asm("ys_pref_player");
void kn__MotionPrototype0__calcLimitValue(u32, u32, f32, f32) asm("_Z36kn__MotionPrototype0__calcLimitValuejjff");
// Dolphin ride action (Atlantica): works out the movement from the motion and the player speed setting.
void* YS__ACTION_LM_DOLPHIN__calc_movement(void* a0, u32 a1, u32 a2) asm("_Z36YS__ACTION_LM_DOLPHIN__calc_movementPvjj");
void* YS__ACTION_LM_DOLPHIN__calc_movement(void* a0, u32 a1, u32 a2) {
    (void)a1;
    PrefPlayerV* prefPlayerV = (PrefPlayerV*)(*(u8**)&ys_pref_player);
    f32 f12 = prefPlayerV->f_ec;
    kn__MotionPrototype0__calcLimitValue(a0, a2, f12, f12);
    return a0;
}
}  // namespace n001d2e28

// ---- 001d2e68 from src/anon/batch_w8009_nsa.cpp
namespace n001d2e68 {
struct V1d2e68 {
    f32 x, y, z, w;
    V1d2e68() {}
    V1d2e68& operator=(const V1d2e68& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline V1d2e68 sub_1d2e68(const V1d2e68& a, const V1d2e68& b) {
    V1d2e68 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
        : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline f32 norm_1d2e68(V1d2e68* v) {
    f32 len;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)\n\t.set reorder"
        : "=f"(len) : "r"(v) : "$8", "memory");
    return len;
}
struct P1d2e68 { u8 p0[256]; f32 f100; f32 f104; f32 f108; };
struct S1d2e68 { f32 a, b, c; s32 d; V1d2e68 pos; u8 pad[16]; };
struct O1d2e68 { u8 p0[2548]; u8 tgt[4]; };
extern u8 ys_pref_player[] asm("ys_pref_player");
s32 func_00190140(void*) asm("_ZNK2YS6TARGET8is_existEv");
void YS__TARGET__make_collision(void*, S1d2e68*) asm("YS__TARGET__make_collision");
V1d2e68 YS__OBJ__get_target_pos(O1d2e68*) asm("_Z23YS__OBJ__get_target_posjjjj");
V1d2e68 YS__MATH__VectorRotY(V1d2e68*, f32) asm("YS__MATH__VectorRotY");
V1d2e68 YS__OBJ__get_dir(O1d2e68*) asm("YS__OBJ__get_dir");
// Returns a vector toward the nearest target for the Atlantica dolphin action, rotated
// into the object's facing.
V1d2e68 YS__ACTION_LM_DOLPHIN__GetNearVector(void* self, O1d2e68* o) asm("YS__ACTION_LM_DOLPHIN__GetNearVector");
V1d2e68 YS__ACTION_LM_DOLPHIN__GetNearVector(void* self, O1d2e68* o) {
    V1d2e68 r;
    P1d2e68* prm = *(P1d2e68**)ys_pref_player;
    S1d2e68 s;
    s.d = 0;
    if (func_00190140(o->tgt)) {
        YS__TARGET__make_collision(o->tgt, &s);
        r = sub_1d2e68(s.pos, YS__OBJ__get_target_pos(o));
        f32 d = norm_1d2e68(&r) - s.b;
        if (d < 0.0f) d = 0.0f;
        if (d < prm->f104) {
            f32 t = (d - prm->f104) / (prm->f108 - prm->f104);
            f32 c;
            if (t < 0.0f) c = 0.0f;
            else if (1.0f < t) c = 1.0f;
            else c = t;
            r = YS__MATH__VectorRotY(&r, prm->f100 * c);
        }
        r.w = d;
    } else {
        r = YS__OBJ__get_dir(o);
        *(s32*)&r.w = 0;
    }
    return r;
}
}  // namespace n001d2e68

// ---- 001d3000 from src/anon/batch_w27.cpp
namespace n001d3000 {
struct Lerp1d3000 { u8 pad[240]; f32 hiVal; f32 loVal; f32 hi; f32 lo; };
extern Lerp1d3000* ys_pref_player asm("ys_pref_player");
// Maps a value to the player's preference curve, linear between the limits and clamped
// outside.
f32 lerp_param_clamped(f32 x) asm("lerp_param_clamped");
f32 lerp_param_clamped(f32 x) {
    Lerp1d3000* t = ys_pref_player;
    if (x >= t->hi) return t->hiVal;
    if (x <= t->lo) return t->loVal;
    x -= t->lo;
    f32 r = x / (t->hi - t->lo);
    return t->loVal + (t->hiVal - t->loVal) * r;
}
}  // namespace n001d3000

// ---- 001d3060 from src/anon/batch_wcx2.cpp
namespace n001d3060 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
static inline VA14 operator-(const VecD& a, const VecD& b)
{
    VA14 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                 : : "r"(&a), "r"(&b), "r"(&r) : "memory");
    return r;
}
void LIGHTSET__init(void* p) asm("LIGHTSET__init");
struct PoolI {
    u8 d[112];
    PoolI() { LIGHTSET__init(this); }
    ~PoolI() {}
} __attribute__((aligned(16)));
extern f32 D_01d5ba08 asm("D_01d5ba08");
void unit_001d2810__static_init_destruct(u32, u32, u32, u32) asm("_Z35unit_001d2810__static_init_destructjjjj");
void unit_001d2810__static_init_destruct(u32 a0, u32 a1, u32, u32) {
    if (a1 == 0xffff && a0 == 1) D_01d5ba08 = 1.57079625f;
}
}  // namespace n001d3060

// ---- 001d3090 from src/anon/tiny_wrappers_more.cpp
namespace n001d3090 {
u32 unit_001d2810__static_init_destruct(u32, u32, u32, u32) asm("_Z35unit_001d2810__static_init_destructjjjj");
u32 YS__ACTION_LM_DOLPHIN__static_init(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z34YS__ACTION_LM_DOLPHIN__static_initjjjj");
u32 YS__ACTION_LM_DOLPHIN__static_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    return unit_001d2810__static_init_destruct(0x00000001u, 0x0000ffffu, a2, a3);
}
}  // namespace n001d3090

