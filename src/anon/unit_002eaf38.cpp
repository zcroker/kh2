/*
 * System overview: skateboard actions (Ts::ACTION_SKATEBOARD and friends).
 * What it does in the game: lets Sora ride a skateboard: movement, motion changes, jumps and
 * landings, riding along edges, tricks with their motions, and the trick score counter.
 * Main functions: Ts::ACTION_SKATEBOARD (Ride, Trick, TrickMotionPush, calc_movement,
 * change_motion), Ts::ACTION_SKATEBOARDJUMP (start, jump, fall, land), Ts::ACTION_SKATEBOARDEDGE
 * (Start, jump, land), Ts::ACTION_SKATEBOARDRIDEEDGE (control, calc_movement),
 * Ts::SKATEBOARDSCORE (Start, add_count), Ts::CheckEdge/CheckCancel.
 * Connections: YS::ACTION_JUMP and YS::ACTION_IDLE, YS::MOTION, Ti::Path for edge direction.
 */
#include "../common/types.h"
#include "unit_002eaf38_structs.hpp"

// Ts::ACTION_SKATEBOARD and its states (skate, trick, jump, land, rail grind, path follow), 0x2eaf38-0x2ecd98.
// Linked unit. The globals (0x363540.., 0x1e2c050..) stay retail data; the three angle constants
// set by the static initialiser are .bss at 0x1e2c040.

struct HV {
    f32 x, y, z, w;
    HV() {}
    HV(const HV& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    HV& operator=(const HV& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));

typedef unsigned int u128 __attribute__((mode(TI)));
namespace YS { struct OBJ; }

void h_0017c4c8(void*, HV*) asm("YS__OBJ__prepare_jump");
void h_0017c430(void*) asm("YS__OBJ__prepare_jump_height");
void h_0017c660(void*, void*) asm("YS__ACTION_JUMP__end");
HV h_0017c870(void*, void*, f32, f32) asm("action_jump_calc_movement_limit");
void h_change_action(void*, s32) asm("_ZN2YS3OBJ13change_actionENS_6ACTION2IDE");
void h_set_pos(void*, HV*) asm("_ZN2YS3OBJ7set_posERKN2kn7FVectorE");
HV h_get_current_pos(void*) asm("_ZN2Ti4Path15get_current_posEv");
void h_reset_current_pointer(void*, HV*) asm("_ZN2Ti4Path21reset_current_pointerERKN2kn7FVectorE");
HV* h_0016c028(void*) asm("YS__OBJ__get_pos");
void h_set_skateboard_mode(void*, s32) asm("_ZN2YS4SORA19set_skateboard_modeEi");
void h_score_stop(void*) asm("_ZN2Ts15SKATEBOARDSCORE4stopEv");
void h_0017f5f8(void*, s32, s32, f32, f32) asm("YS__MOTION__cont_push");
void h_motion_push(void*, s32, s32, f32, f32) asm("_ZN2YS6MOTION4pushEiffPFvPNS_3OBJEE");
HV h_00184540(void*, f32, f32) asm("kn__MotionPrototype0__calcLimitValue");
HV h_002eaf48(void*, s32) asm("Ts__ACTION_SKATEBOARDEDGE__Start");
HV h_002eb4f0(void*) asm("Ts__ACTION_SKATEBOARD__calc_movement");
void h_002eb4b0(void*) asm("skateboard_jump_up");
void h_002eb6f8(void*, s32, f32) asm("Ts__skateboard_motion_start");
void h_002eb778(void*, s32, s32, f32) asm("Ts__skateboard_motion_change");
void h_002eb778_3(void*, s32, s32) asm("Ts__skateboard_motion_change");
void h_002eb7f0(void*, s32, f32) asm("Ts__ACTION_SKATEBOARD__TrickMotionPush");
void h_002eb9d8(void*, void*, s32, f32) asm("Ts__ACTION_SKATEBOARD__change_motion");
void h_002eba78(void*, void*) asm("obj_set_floats_272_276_b");
void h_002ebac0(void*, void*) asm("skateboard_set_speed_motion_254");
extern s32 D_00363540 asm("D_00363540");
extern u32 D_00363560 asm("D_00363560");
extern u8 D_00363548 asm("D_00363548");
extern void* ts_skateboard_score_instance asm("ts_skateboard_score_instance");
extern HV D_01e2c050 asm("D_01e2c050");

void skateboard_nop(void* p) {}

u8* skateboard_get_field_23c(void* p) {
    return ((TsSkateObj*)p)->field_23c;
}

void skateboard_jump_toward(u8* o, HV* q) asm("_Z22skateboard_jump_towardjjjj");

extern f32 s_turn_small asm("D_01e2c040");   // set by the static initialiser in unit_002ec5f8.cpp
extern f32 s_turn_big asm("D_01e2c044");

// ---- 2eaf48 (src/anon/batch_w94.cpp)
namespace n2eaf48 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
static inline void qcopy(V4* d, V4* s) {
    if (d != s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
}
u8* YS__OBJ__get_pos(u8*) asm("YS__OBJ__get_pos");
double fptodp(f32) asm("fptodp");
s32 dpcmp(double, double) asm("dpcmp");
void Ti__Path__get_current_dir(void*, u32) asm("Ti__Path__get_current_dir");
void YS__OBJ__get_dir(void*, u8*) asm("YS__OBJ__get_dir");
double fptodp(f32) asm("fptodp");
s32 dpcmp(double, double) asm("dpcmp");
void* func_002cb8b8(u32) asm("func_002cb8b8");
void* func_002cb8e0(u32) asm("func_002cb8e0");
u8* YS__OBJ__get_pos(u8*) asm("YS__OBJ__get_pos");
void func_002cb7a0(u32, s32, void*) asm("func_002cb7a0");
struct V4e { f32 x, y, z, w; } __attribute__((aligned(16)));
static inline void qcopy(V4e* d, void* s) {
    if (d != s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
}
static inline f32 vdot(V4e* a, V4e* b) {
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvmul.xyz $vf1, $vf1, $vf2\n\t"
                 "vaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0"
                 : "=f"(r) : "r"(a), "r"(b) : "$8", "memory");
    return r;
}
extern "C" V4e* Ts__ACTION_SKATEBOARDEDGE__Start(V4e* out, u8* obj, u8 notify) {
    u32 h = (u32)((TsSkateObj*)obj)->path_vp;
    V4e t;
    Ti__Path__get_current_dir(&t, h);
    qcopy(out, &t);
    *(u32*)&out->y = 0;
    YS__OBJ__get_dir(&t, obj);
    if (dpcmp(fptodp(vdot(out, &t)), 0.0) < 0) {  // double_compare
        qcopy(out, func_002cb8b8(h));
        if (notify) func_002cb7a0(h, 0, YS__OBJ__get_pos(obj));
    } else {
        qcopy(out, func_002cb8e0(h));
        if (notify) func_002cb7a0(h, 1, YS__OBJ__get_pos(obj));
    }
    return out;
}
}

// ---- 2eb068
extern "C" u32 skateboard_is_action_3d_or_33(u8* p) {
    s32 t = ((TsSkateObj*)p)->ctl_skate->id;
    u32 r = 0;
    if ((t ^ 0x3d) == 0 || (t ^ 0x33) == 0) r = 1;
    return r;
}

// ---- 2eb098 (src/anon/batch_w1818.cpp)
namespace n2eb098 {
#define QCOPY1818(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct Vec1818 {
    f32 x, y, z, w;
    Vec1818() {}
    Vec1818(const Vec1818& o) { QCOPY1818(this, &o); }
    Vec1818& operator=(const Vec1818& o) { if (this != &o) QCOPY1818(this, &o); return *this; }
} __attribute__((aligned(16)));
static inline Vec1818 operator-(const Vec1818& a, const Vec1818& b) {
    Vec1818 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
        : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline f32 vlensq1818(const Vec1818& v) {
    f32 l;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0\n\t.set reorder"
        : "=f"(l) : "r"(&v) : "$8", "memory");
    return l;
}
struct Obj1818 { u32 a, b; s32* id; };
struct Act1818 { u8 pad[0x508]; u32 p; };
Vec1818* YS__OBJ__get_pos(Obj1818*) asm("YS__OBJ__get_pos");
Vec1818* func_0016c028_a(Act1818*) asm("YS__OBJ__get_pos");
Vec1818 func_002cbed8(u32) asm("func_002cbed8");
extern "C" s32 Ts__ACTION_SKATEBOARDRIDEEDGE__calc_movement(Act1818* a) {
    s32 r = 0;
    if (a->p) {
        Vec1818 t = func_002cbed8(a->p);
        f32 h = 30.0f;
        if (func_0016c028_a(a)->y - h < t.y && t.y < func_0016c028_a(a)->y + h) {
            Vec1818 d;
            d = *func_0016c028_a(a) - t;
            d.y = 0;
            r = vlensq1818(d) < 2500.0f;
        }
    }
    return r;
}
}

// ---- 2eb1a0
extern "C" void Ts__ACTION_SKATEBOARDRIDEEDGE__control(u8* o) {
    HV t = h_get_current_pos(((TsSkateObj*)o)->path_vp);
    h_set_pos(o, &t);
    h_change_action(o, 51);
}

// ---- 2eb1e8 (src/anon/batch_w3828.cpp)
namespace n2eb1e8 {
struct V3 {
    f32 x, y, z, w;
    V3() {}
    V3& operator=(const V3& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct B3 { f32 v[8]; };
extern u8* ys_player asm("ys_player");
s32 skateboard_is_action_3d_or_33(u8*) asm("skateboard_is_action_3d_or_33");
void* YS__UNIT_GROUP__Search(s32) asm("YS__UNIT_GROUP__Search");
s32 YS__OBJ__set_path(u8*, s32, void*) asm("YS__OBJ__set_path");
V3* YS__OBJ__get_pos(u8*) asm("YS__OBJ__get_pos");
void func_002cbec0(void*, V3*) asm("func_002cbec0");
V3 func_002cbed8(void*) asm("func_002cbed8");
V3 Ts__ACTION_SKATEBOARDEDGE__Start(u8*, s32) asm("Ts__ACTION_SKATEBOARDEDGE__Start");
s32 skateboard_get_field_23c(u8*) asm("skateboard_get_field_23c");
void func_00190128(B3*) asm("func_00190128");
void func_00190878(B3*, s32, s32) asm("func_00190878");
s32 YS__PLAYER_COMMAND__override(s32, s32, s32, B3*, s32, s32) asm("YS__PLAYER_COMMAND__override");
double fptodp(f32) asm("fptodp") __attribute__((const));
s32 dpcmp(double, double) asm("dpcmp") __attribute__((const));
static inline __attribute__((always_inline)) void vsub(const V3* a, const V3* b, V3* d) {
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
        : : "r"(a), "r"(b), "r"(d) : "memory");
}
static inline __attribute__((always_inline)) V3 operator-(const V3& a, const V3& b) {
    V3 r; vsub(&a, &b, &r); return r;
}
static inline __attribute__((always_inline)) f32 vlen(const V3* v) {
    f32 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0\n\t.set reorder"
        : "=f"(r) : "r"(v) : "$8", "memory");
    return r;
}
V3* func_002cbed8r(V3*, void*) asm("func_002cbed8");
V3* func_002eaf48r(V3*, u8*, s32) asm("Ts__ACTION_SKATEBOARDEDGE__Start");
extern "C" void Ts__CheckEdge(u8* self) {
    if (skateboard_is_action_3d_or_33(self)) return;
    void* t = YS__UNIT_GROUP__Search(((TsSkateObj*)self)->unit_group_id);
    if (!t) return;
    if (!YS__OBJ__set_path(self, -1, t)) return;
    void* m = ((TsSkateObj*)self)->path_vp;
    V3 d, B, A;
    func_002cbec0(m, YS__OBJ__get_pos(self));
    d = (func_002cbed8r(&A, m), vsub(&A, YS__OBJ__get_pos(self), &B), B);
    f32 len = vlen(&d);
    func_002eaf48r(&A, self, 0);
    vsub(&A, YS__OBJ__get_pos(self), &B);
    d = B;
    if (dpcmp(fptodp(len), 300.0) >= 0) return;
    if (!(300.0f < vlen(&d))) return;
    {
    s32 o = ((TsSkateObj*)ys_player)->field_b44;
    s32 e = skateboard_get_field_23c(self);
    B3 b;
    void* tc = &b;
    func_00190128((B3*)tc);
    func_00190878((B3*)tc, e, 0);
    YS__PLAYER_COMMAND__override(o, 1, 523, (B3*)tc, 1, 100);
    }
}
}

// ---- 2eb3b8 (src/anon/batch_wcx.cpp)
namespace n2eb3b8 {
u32 skateboard_get_field_23c(u8*) asm("skateboard_get_field_23c");
s32 func_001c0cd8(u32) asm("func_001c0cd8");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");
s32 YS__OBJ__is_jump(u8*) asm("YS__OBJ__is_jump");
void YS__OBJ__prepare_jump_height(u8*, s32, f32) asm("YS__OBJ__prepare_jump_height");
void func_0016bd60(u8*, s32) asm("func_0016bd60");
extern "C" s32 Ts__CheckCancel(u8* p)
{
    u32 r = skateboard_get_field_23c(p);
    u8* q = (u8*)&((TsSkateObj*)p)->motion;
    if ((((TsSkateObj*)p)->flags_160 & 0x4000) && func_001c0cd8(r)) return 0;
    if (((TsSkateObj*)p)->flags_160 & 0x4000) YS__MOTION__start_2(q, 0, 0.0f, 0.0f);
    if (YS__OBJ__is_jump(p)) {  // obj_is_enabled
        YS__OBJ__prepare_jump_height(p, 0, 0.0f);
        func_0016bd60(p, 1);
    } else {
        func_0016bd60(p, 0);
    }
    return 1;
}
}

// ---- 2eb460
void skateboard_jump_toward(u8* o, HV* q) {
    HV t(*q);
    h_0017c4c8(o, &t);
    ((TsSkateObj*)o)->jump_fall_motion = 256;
    ((TsSkateObj*)o)->jump_land_motion = 257;
    h_change_action(o, 49);
}

// ---- 2eb4b0
extern "C" void skateboard_jump_up(u8* p) {
    h_0017c430(p);
    ((TsSkateObj*)p)->jump_fall_motion = 256;
    ((TsSkateObj*)p)->jump_land_motion = 257;
    h_change_action(p, 49);
}

// ---- 2eb4f0 (src/anon/batch_w1997.cpp)
namespace n2eb4f0 {
struct Vec4f0 {
    f32 x, y, z, w;
    Vec4f0() {}
    Vec4f0(const Vec4f0& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    Vec4f0& operator=(const Vec4f0& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct Obj4f0 { u8 pad[16]; Vec4f0 v10; Vec4f0 v20; u8 pad2[284 - 48]; f32 f11c; };
Vec4f0 YS__OBJ__get_dir(Obj4f0*) asm("YS__OBJ__get_dir");
void YS__OBJ__turn_to_dir(Obj4f0*, Vec4f0*, f32) asm("YS__OBJ__turn_to_dir");
void kn__MotionPrototype0__calcLimitValue(u8*, u32, f32, f32) asm("kn__MotionPrototype0__calcLimitValue");
f32 cosf(f32) asm("cosf");
f32 fabsf(f32) asm("fabsf");
u64 fptodp(f32) asm("fptodp") __attribute__((const));
s32 dpcmp(u64, u64) asm("dpcmp") __attribute__((const));
extern s8 D_01e2c068 asm("D_01e2c068");
extern f32 D_01e2c070 asm("D_01e2c070");
static inline f32 v4f0_len(const Vec4f0& v) {
    f32 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0\n\t.set reorder"
        : "=f"(r) : "r"(&v) : "$8", "memory");
    return r;
}
static inline Vec4f0 v4f0_scale(const Vec4f0& v, f32 s) {
    Vec4f0 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
        : : "r"(&r), "r"(&v), "f"(s) : "$8", "memory");
    return r;
}
static inline f32 v4f0_norm(Vec4f0* v) {
    f32 len;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)\n\t.set reorder"
        : "=f"(len) : "r"(v) : "$8", "memory");
    return len;
}
static inline f32 v4f0_dot(const Vec4f0& a, const Vec4f0& b) {
    f32 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvmul.xyz $vf1, $vf1, $vf2\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0\n\t.set reorder"
        : "=f"(r) : "r"(&a), "r"(&b) : "$8", "memory");
    return r;
}
extern "C" u8* Ts__ACTION_SKATEBOARD__calc_movement(u8* ret, Obj4f0* o) {
    if (!D_01e2c068) {
        D_01e2c070 = cosf(0.34906584f);
        D_01e2c068 = 1;
    }
    Vec4f0 a;
    if (dpcmp(0, fptodp(o->v10.w)) < 0) {
        YS__OBJ__turn_to_dir(o, &o->v10, o->f11c);
        a = YS__OBJ__get_dir(o);
        f32 l = v4f0_len(o->v20);
        o->v20 = v4f0_scale(a, l);
        a.w = o->v10.w;
        o->v10 = a;
    }
    a = o->v20;
    v4f0_norm(&a);
    Vec4f0 b = YS__OBJ__get_dir(o);
    f32 d = fabsf(v4f0_dot(a, b));
    f32 k = d < D_01e2c070 ? 0.1f : 0.015f;
    kn__MotionPrototype0__calcLimitValue(ret, (u32)o, 0.4f, 1.0f - k);
    return ret;
}
}

// ---- 2eb6f8 (src/anon/batch_wcx2.cpp)
namespace n2eb6f8 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct HeapE;
void* operator new[](unsigned int, HeapE*) asm("func_001063f0");
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));
struct VA14;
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
void motion_start_or_capture(u8*, u32, f32) asm("motion_start_or_capture");
u8* skateboard_get_field_23c(u8*) asm("skateboard_get_field_23c");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");
extern "C" void Ts__skateboard_motion_start(u8* p, s32 id, f32 x) {
    if (id < 0) return;
    motion_start_or_capture((u8*)&((TsSkateObj*)p)->motion, id, x);
    skateboard_get_field_23c(p);
    YS__MOTION__start_2((u8*)&((TsSkateObj*)skateboard_get_field_23c(p))->motion, id - 101, x, 0.0f);
}
}

// ---- 2eb778 (src/anon/batch_w2432.cpp)
namespace n2eb778 {
void Ts__skateboard_motion_start(u8*, s32, f32) asm("Ts__skateboard_motion_start");
#define W2432_AI static inline __attribute__((always_inline))
W2432_AI bool w2432_c5(u32 f) { bool r = false; if (f & 4) goto y; if (f & 8) goto y; if (!(f & 0x10)) goto n; y: r = true; n: return r; }
extern "C" void Ts__skateboard_motion_change(u8* p, s32 a1, bool a2, f32 x)
{
    if (!a2) {
        u32 f = ((TsSkateObj*)p)->flags_160;
        if (!w2432_c5(f) && !(f & 0x10)) return;
        if (((TsSkateObj*)p)->motion_id == a1) return;
    }
    Ts__skateboard_motion_start(p, a1, x);
}
}

// ---- 2eb7f0
extern "C" void Ts__ACTION_SKATEBOARD__TrickMotionPush(u8* o, s32 n, f32 f) {
    h_0017f5f8((u8*)&((TsSkateObj*)o)->motion, n, 0, f, 0.0f);
    h_motion_push((u8*)&((TsSkateObj*)skateboard_get_field_23c(o))->motion, n - 101, 0, f, 0.0f);
}

// ---- 2eb868
extern "C" void Ts__ACTION_SKATEBOARD__Ride(u8* p) {
    D_00363540 = 0;
    h_002eb778_3(p, 252, 0);
}

// ---- 2eb890 (src/anon/batch_w1672.cpp)
namespace n2eb890 {
struct Q16w1672 {
    u32 w[4];
    Q16w1672& operator=(const Q16w1672& o) {
        if (this != &o) asm volatile("lq $8,0(%1)\n sq $8,0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
extern u32 D_00363544 asm("D_00363544");
extern u32 D_00363560 asm("D_00363560");
void Ts__SKATEBOARDSCORE__Start(void) asm("Ts__SKATEBOARDSCORE__Start");
void set_special_command_w1672(u32, s32) asm("_ZN2YS6STDOBJ19set_special_commandEi");
void change_action_w1672(u8*, u32) asm("_ZN2YS3OBJ13change_actionENS_6ACTION2IDE");
void Ts__ACTION_SKATEBOARD__Ride(u8*, f32) asm("Ts__ACTION_SKATEBOARD__Ride");
extern "C" void skateboard_begin_ride(u8* p, u32 b) {
    Q16w1672 z;
    asm volatile("vsub.xyzw $vf1,$vf0,$vf0\n sqc2 $vf1,0(%0)" : : "r"(&z) : "memory");
    *(Q16w1672*)((TsSkateObj*)p)->vel = z;
    ((TsSkateObj*)p)->jump_fall_motion = 4;
    ((TsSkateObj*)p)->jump_land_motion = 5;
    D_00363544 = 0;
    D_00363560 = 0;
    Ts__SKATEBOARDSCORE__Start();
    set_special_command_w1672(b, 2);
    change_action_w1672(p, 48);
    Ts__ACTION_SKATEBOARD__Ride(p, 0.0f);
}
}

// ---- 2eb920
extern "C" void skateboard_play_motion(u8* o, s32 n, f32 f) {
    skateboard_nop(o);
    h_002eb778(o, n, 1, f);
    if ((((TsSkateObj*)o)->ctl_skate->id ^ 0x31) == 0)
        ((TsSkateObj*)o)->flags_10c &= ~1;
}

// ---- 2eb990
namespace Ts {
struct ACTION_SKATEBOARD {
    static void Trick(YS::OBJ* o, s32 n, f32 f);
};
void ACTION_SKATEBOARD::Trick(YS::OBJ* o, s32 n, f32 f) {
    skateboard_nop(o);
    h_002eb7f0(o, n, f);
}
}

// ---- 2eb9d8
extern "C" void Ts__ACTION_SKATEBOARD__change_motion(void* c, u8* o, s32 k, f32 f) {
    u32 fl = ((TsSkateObj*)o)->flags_160;
    YsMotion* m = &((TsSkateObj*)o)->motion_obj;
    if (!(fl & 4)) {
        if (!(fl & 0x10)) return;
        if (k == 252) return;
    }
    if (m->cur == k) return;
    h_002eb6f8(o, k, f);
}

// ---- 2eba30
extern "C" void skateboard_change_motion_252_stop(void* c, u8* o) {
    D_00363540 = 0;
    h_002eb9d8(c, o, 252, 8.0f);
    u8* v = (u8*)((TsSkateObj*)o)->vel;
    asm volatile("vsub.xyzw $vf1,$vf0,$vf0\n sqc2 $vf1,0(%0)" : : "r"(v) : "memory");
}

// ---- 2eba78
extern "C" void obj_set_floats_272_276_b(void* a, u8* b) {
    ((TsSkateObj*)b)->move_speed_2 = ((TsSkateObj*)b)->move_speed_1 = 16.0f;
    ((TsSkateObj*)b)->turn_speed = s_turn_small;
    h_002eb9d8(a, b, 253, 8.0f);
}

// ---- 2ebac0
extern "C" void skateboard_set_speed_motion_254(void* a, u8* b) {
    ((TsSkateObj*)b)->move_speed_2 = ((TsSkateObj*)b)->move_speed_1 = 20.0f;
    ((TsSkateObj*)b)->turn_speed = s_turn_big;
    h_002eb9d8(a, b, 254, 4.0f);
}

// Skateboard jump start: sets jump height 385 and skate mode 1, then by the horizontal jump speed
// calls h_002ebac0 (8 or more) or h_002eba78 (any smaller non-zero speed).
void skate_2ebb08(void* c, u8* o) {
    D_00363560 = 0;
    ((TsSkateObj*)o)->jump_height = 385.0f;
    h_set_skateboard_mode(o, 1);
    HV v;
    v = *(HV*)((TsSkateObj*)o)->jump_vel;
    v.y = 0.0f;
    f32 len;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0"
                 : "=f"(len) : "r"(&v) : "$8", "memory");
    if (8.0f <= len)
        h_002ebac0(c, o);
    else if (v.y < len)
        h_002eba78(c, o);
}

// Copies the skateboard move speeds, turn speed and jump height from its parameters.
void skate_2ebbd8(void* c, u8* o) {
    f32* t = ((TsSkateObj*)o)->param_f;
    ((TsSkateObj*)o)->move_speed_1 = t[0];
    ((TsSkateObj*)o)->move_speed_2 = t[1];
    ((TsSkateObj*)o)->turn_speed = t[3];
    ((TsSkateObj*)o)->jump_height = t[2];
}

extern "C" void Ts__ACTION_SKATEBOARD__jump(void* c, u8* o, HV* q) {
    skateboard_jump_toward(o, q);
}

void skate_2ebc20(void* c, u8* o) {
    h_002eb4b0(o);
}

extern "C" void Ts__ACTION_SKATEBOARD__fall(void** c, u8* o) {
    (*(void (**)(void*, void*, f32))(*(u8**)c + 12))(c, o, 0.0f);
    ((TsSkateObj*)o)->flags_108 |= 0x4000000;
}

void skate_2ebc78(void* c, u8* o) {}

// ---- 2ebc80 (src/anon/batch_wcx2_nsa.cpp)
namespace n2ebc80 {
inline void* operator new(unsigned int, void* p) { return p; }
#define W2db210_QCOPY(d, s) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(d), "r"(s) : "$8", "memory")
struct W2db210Vec {
    f32 x, y, z, w;
    W2db210Vec() {}
    W2db210Vec(f32 ax, f32 ay, f32 az, f32 aw) { x = ax; y = ay; z = az; w = aw; }
    W2db210Vec operator*(f32 k) const
    {
        W2db210Vec r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "f"(k) : "$8", "memory");
        return r;
    }
    void Zero() { asm volatile(".set noreorder\n\tvsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(this) : "memory"); }
    W2db210Vec(const W2db210Vec& o) { W2db210_QCOPY(this, &o); }
    W2db210Vec& operator=(const W2db210Vec& o) { if (this != &o) W2db210_QCOPY(this, &o); return *this; }
} __attribute__((aligned(16)));
static inline W2db210Vec operator*(f32 k, const W2db210Vec& v) { return v * k; }
struct V2ebc80 {
    f32 x, y, z, w;
    V2ebc80() {}
    V2ebc80& operator=(const V2ebc80& o)
    {
        if (this != &o) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    f32 length() const
    {
        f32 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0\n\t.set reorder" : "=f"(r) : "r"(this) : "$8", "memory");
        return r;
    }
} __attribute__((aligned(16)));
struct O2ebc80 {
    u8 pad0[16];
    f32 x, y, z, w;
    f32 tx, ty, tz, tw;
    u8 pad1[320 - 48];
    struct { u8 pad[20]; s32 id; } mot;
    s32 motion() { return mot.id; }
    u8 pad2[8];
    u32 flags;
    u8 pad3[2144 - 356];
    V2ebc80 vel;
};
extern s32 D_00363540 asm("D_00363540");
extern f32 D_01e2c044 asm("D_01e2c044");
void Ts__CheckEdge(O2ebc80*) asm("Ts__CheckEdge");
s32 Ts__CheckCancel(O2ebc80*) asm("Ts__CheckCancel");
void skateboard_change_motion_252_stop(void*, O2ebc80*) asm("skateboard_change_motion_252_stop");
void obj_set_floats_272_276_b(void*, O2ebc80*) asm("obj_set_floats_272_276_b");
void skateboard_set_speed_motion_254(void*, O2ebc80*) asm("skateboard_set_speed_motion_254");
void Ts__skateboard_motion_change(O2ebc80*, s32, s32, f32) asm("Ts__skateboard_motion_change");
f32 func_002f8ad0(f32, f32) asm("func_002f8ad0");
f32 func_0017ce10(f32) asm("func_0017ce10");
extern "C" void Ts__ACTION_SKATEBOARD__control(void* c, O2ebc80* o)
{
    Ts__CheckEdge(o);
    if (Ts__CheckCancel(o)) return;
    V2ebc80 v;
    v = o->vel;
    v.y = 0.0f;
    f32 spd = v.length();
    if (o->w == v.y) {
        if (spd < 2.0f) {
            skateboard_change_motion_252_stop(c, o);
            return;
        }
        if (o->w == 0.0f) {
            if (o->motion() == 253 || o->motion() == 252 || (o->flags & 2)) {
                Ts__skateboard_motion_change(o, 254, 0, 8.0f);
                if (spd < 16.0f) D_00363540 = 0;
            } else if (o->motion() == 262 || o->motion() == 261) {
                Ts__skateboard_motion_change(o, 254, 0, 16.0f);
            }
            return;
        }
    }
    typeof(o->mot)* mo = &o->mot;
    if (mo->id == 252) {
        obj_set_floats_272_276_b(c, o);
        return;
    }
    if (mo->id == 253) {
        if (!(o->flags & 2)) return;
        if (++D_00363540 <= 0) return;
        if (8.0f <= spd) skateboard_set_speed_motion_254(c, o);
        return;
    }
    if (D_00363540 > 0) {
        s32 next = 254;
        f32 d = func_0017ce10(func_002f8ad0(o->tx, o->tz) - func_002f8ad0(o->x, o->z));
        if (D_01e2c044 * 0.6f < d) next = 261;
        else if (d < D_01e2c044 * -0.6f) next = 262;
        if (__builtin_expect(mo->id == 253, 1)) Ts__skateboard_motion_change(o, next, 0, 4.0f);
        else Ts__skateboard_motion_change(o, next, 0, 16.0f);
    } else {
        obj_set_floats_272_276_b(c, o);
    }
}
}

// ---- 2ebf10
HV skate_2ebf10(void* c, u8* o) {
    HV r;
    r = h_002eb4f0(o);
    return r;
}

// ---- 2ebf50 (src/anon/batch_w3708_nsa.cpp)
namespace n2ebf50 {
struct Vec {
    f32 x, y, z, w;
    Vec() {}
    Vec(const Vec& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    Vec& operator=(const Vec& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline f32 vnorm(Vec* v) {
    f32 len;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)\n\t.set reorder"
        : "=f"(len) : "r"(v) : "$8", "memory");
    return len;
}
struct Obj { u8 pad[16]; Vec v16; Vec v32; u8 pad2[256 - 48]; s32 w256; s32 w260; u8 pad3[1300 - 264]; u8 b1300; };
extern void* ts_skateboard_score_instance asm("ts_skateboard_score_instance");
void Ts__SKATEBOARDSCORE__add_count(void*, s32, f32) asm("Ts__SKATEBOARDSCORE__add_count");
typedef int ti128 __attribute__((mode(TI)));
Vec YS__ACTION_IDLE__Jump(Obj*, ti128*, u8) asm("YS__ACTION_IDLE__Jump");
void YS__OBJ__prepare_jump(Obj*, Vec) asm("YS__OBJ__prepare_jump");
void Ts__skateboard_motion_change(Obj*, s32, s32, f32) asm("Ts__skateboard_motion_change");
extern "C" void Ts__ACTION_SKATEBOARD__party_jump(void* self, Obj* o, u8 k) {
    Vec v = o->v32;
    f32 len = vnorm(&v);
    v.w = len;
    if (o->v16.w < len) o->v16 = v;
    Ts__SKATEBOARDSCORE__add_count(ts_skateboard_score_instance, 1, 60.0f);
    ti128 t;
    v = YS__ACTION_IDLE__Jump(o, &t, k);
    v.y = 385.0f;
    YS__OBJ__prepare_jump(o, v);
    o->b1300 = 8;
    Ts__skateboard_motion_change(o, 255, 0, 0.0f);
    o->w256 = 256;
    o->w260 = 257;
}
}

// ---- 2ec088 (src/anon/batch_w36.cpp)
namespace n2ec088 {
extern f32 D_01e2c048 asm("D_01e2c048");
void func_001d14b0(u8*, u32) asm("func_001d14b0");
void YS__ACTION_JUMP__start(u32, u8*) asm("YS__ACTION_JUMP__start");
extern "C" void Ts__ACTION_SKATEBOARDJUMP__start(u32 a, u8* p) {
    ((TsSkateObj*)p)->move_speed_2 = ((TsSkateObj*)p)->move_speed_1 = 20.0f;
    ((TsSkateObj*)p)->turn_speed = D_01e2c048;
    ((TsSkateObj*)p)->turn_speed = ((TsSkateObj*)p)->param_f[3];
    func_001d14b0(p, 2);
    YS__ACTION_JUMP__start(a, p);
}
}

// ---- 2ec0f8
void jump_2ec0f8(void* c, u8* o) {
    h_0017c660(c, o);
    f32* t = ((TsSkateObj*)o)->param_f;
    ((TsSkateObj*)o)->move_speed_1 = t[0];
    ((TsSkateObj*)o)->move_speed_2 = t[1];
    ((TsSkateObj*)o)->turn_speed = t[3];
}

extern "C" void Ts__ACTION_SKATEBOARDJUMP__jump(void* c, u8* o, HV* q) {
    skateboard_jump_toward(o, q);
}

void jump_2ec158(void* c, u8* o) {
    h_002eb4b0(o);
}

// ---- 2ec170 (src/anon/batch_w49.cpp)
namespace n2ec170 {
void Ts__skateboard_motion_change(u8*, u32, s32, f32) asm("Ts__skateboard_motion_change");
extern "C" void Ts__ACTION_SKATEBOARDJUMP__fall(u32, u8* p) {
    Ts__skateboard_motion_change(p, ((TsSkateObj*)p)->jump_fall_motion, 0, 8.0f);
    ((TsSkateObj*)p)->flags_10c &= ~1;
    ((TsSkateObj*)p)->flags_108 |= 0x4000000;
}
}

// ---- 2ec1d0
namespace Ts {
struct ACTION_SKATEBOARDJUMP {
    void land(YS::OBJ* o);
};
// Skateboard jump landing: plays the landing motion and sound, goes back to the ride
// action and stops the trick score.
void ACTION_SKATEBOARDJUMP::land(YS::OBJ* obj) {
    u8* o = (u8*)obj;
    h_002eb778(o, ((TsSkateObj*)o)->jump_land_motion, 1, 0.0f);
    h_002eb7f0(o, 252, 0.0f);
    h_change_action(o, 48);
    ((TsSkateObj*)o)->flags_108 |= 0x8000000;
    h_score_stop(ts_skateboard_score_instance);
}
}

// ---- 2ec248
extern "C" void Ts__CheckEdge(u8*);
extern "C" s32 Ts__CheckCancel(u8*);
s32 h_0017cb48(void*, void*) asm("YS__ACTION_JUMP__is_change_fall_motion");
extern f32* ys_pref_player asm("ys_pref_player");

// Skateboard rail step: checks for the end of the rail edge and cancel input; when
// leaving the rail, starts the jump timers and stops the trick score.
void rail_2ec248(void** c, u8* o) {
    Ts__CheckEdge(o);
    if (Ts__CheckCancel(o)) return;
    if (6.0f < ((TsSkateObj*)o)->jump_time && ((TsSkateObj*)o)->jump_time < ((TsSkateObj*)o)->jump_up_time && (((TsSkateObj*)o)->flags_108 & 0x400000)) {
        (*(void (**)(void*, void*))(*(u8**)c + 16))(c, o);
        void** m = (void**)((TsSkateObj*)o)->ctl_skate;
        (*(void (**)(void*, void*, f32))(*(u8**)m + 12))(m, o, 0.0f);
        u32 f = ((TsSkateObj*)o)->flags_108;
        f &= ~0x20000;
        f &= ~0x40000;
        ((TsSkateObj*)o)->flags_108 = f;
        if (((TsSkateObj*)o)->flags_588 & 4) ((TsSkateObj*)o)->field_9b0_f = ys_pref_player[1];
    }
    if ((((TsSkateObj*)o)->flags_108 & 0x40000) && 6.0f < ((TsSkateObj*)o)->jump_time && ((TsSkateObj*)o)->jump_time < ((TsSkateObj*)o)->jump_up_time - 5.0f) {
        (*(void (**)(void*, void*))(*(u8**)c + 16))(c, o);
        void** m = (void**)((TsSkateObj*)o)->ctl_skate;
        (*(void (**)(void*, void*, f32))(*(u8**)m + 12))(m, o, 5.102040f);
        ((TsSkateObj*)o)->flags_108 &= ~0x40000;
    } else if (h_0017cb48(c, o) && ((TsSkateObj*)o)->jump_up_time <= ((TsSkateObj*)o)->jump_time + 5.0f) {
        (*(void (**)(void*, void*))(*(u8**)c + 16))(c, o);
        ((TsSkateObj*)o)->flags_108 &= ~0x20000;
    }
    HV v;
    v = *(HV*)((TsSkateObj*)o)->field_8a0;
    v.y = 0.0f;
    f32 len;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0"
                 : "=f"(len) : "r"(&v) : "$8", "memory");
    if (5.0f < len) h_score_stop(ts_skateboard_score_instance);
}

HV rail_2ec468(void* c, void* o) {
    return h_0017c870(c, o, 0.9f, 0.984999955f);
}

// ---- 2ec4a8 (src/anon/batch_w1783_nsa.cpp)
namespace n2ec4a8 {
struct EO { u8 _0[0x90]; u32 _90; };
struct EA { u8 _0[0x508]; EO* _508; };
void func_001d14b0(EA*, s32) asm("func_001d14b0");
u8 func_002cd008(EO*, u32) asm("func_002cd008");
void Ts__SKATEBOARDSCORE__add_count(u32, s32, f32) asm("Ts__SKATEBOARDSCORE__add_count");
void func_002edaf8(u32) asm("func_002edaf8");
extern u32 D_00363560 asm("D_00363560");
extern u8 D_01e2c064 asm("D_01e2c064");
extern u32 ts_skateboard_score_instance asm("ts_skateboard_score_instance");
extern f32 D_0036354c asm("D_0036354c");
extern "C" void Ts__ACTION_SKATEBOARDEDGE__start(u32 a0, EA* a1) {
    func_001d14b0(a1, 3);
    D_01e2c064 = func_002cd008(a1->_508, D_00363560) ^ 1;
    u8 v = D_01e2c064;
    D_00363560 = a1->_508->_90;
    if (v) Ts__SKATEBOARDSCORE__add_count(ts_skateboard_score_instance, 20, 60.0f);
    else func_002edaf8(ts_skateboard_score_instance);
    D_0036354c = 12.0f;
}
}

// ---- 2ec550
void rail_2ec550(void) {
    D_00363548 = 0;
}

extern "C" void Ts__ACTION_SKATEBOARDEDGE__jump(void* c, u8* o, HV* q) {
    skateboard_jump_toward(o, q);
}

void rail_2ec580(void* c, u8* o) {
    h_002eb4b0(o);
}

void rail_2ec598(void* c, u8* o) {
    ((TsSkateObj*)o)->flags_108 |= 0x4000000;
}

extern "C" void Ts__ACTION_SKATEBOARDEDGE__land(void* c, u8* o) {
    h_002eb778(o, 269, 0, 0.0f);
    ((TsSkateObj*)o)->flags_108 |= 0x8000000;
}

