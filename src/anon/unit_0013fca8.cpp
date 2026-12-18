/*
 * System overview: the field camera (dk::ObjCamera).
 * What it does in the game: the normal game camera that follows Sora: auto camera, aiming at the
 * target, the first-person ("subjective") view, camera presets, returning to the home position,
 * copying from the event camera, and player camera settings (pitch/yaw direction).
 * Main class: dk::ObjCamera (update, auto_camera, objective_control, subjective_control,
 * calcAtTarget, calcDefaultView, calcSubjective/cancelSubjective, loadPreset0/1, reloadPreset,
 * setHome/resetToHome/checkHomeRequest, copyFromEventCamera, initRadius/initLockRadius, destroy).
 * Connections: the special cameras dk::BookCamera, CannonCamera, DangleCamera, FPSCamera,
 * LightCycleCamera and EventCamera; YS::OBJ subjective position; camera config flags.
 */
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../kn/fvector.hpp"
#include "tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../harata/libdk/lockon.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../tozawa/dbg_smenu.hpp"
#include "../harata/libdk/objcamera.hpp"
#include "unit_0013fca8_structs.hpp"

// Globals reached by address (symbols for the shiftable build).
extern u32 SR_00348754 asm("D_00348754");

#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")

// ---- 0013fca8 from src/anon/tiny_auto80_solver.cpp
namespace n0013fca8 {
u32 dk__ObjCamera__collision_2(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z26dk__ObjCamera__collision_2jjjjjjjj");
// Game camera: runs the collision test between the camera position and its target,
// probably to push the camera out of walls.
u32 func_0013fca8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_0013fca8jjjjjjjj");
u32 func_0013fca8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    a1 = a0;
    a2 = a0 + 96;
    a3 = 1;
    a0 = a0 + 112;
    a1 = a1 + 128;
    a4 = 0;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__ObjCamera__collision_2)(a0, a1, a2, a3, a4, a5, a6, a7);
}
}  // namespace n0013fca8

// ---- 0013fcd8 from src/anon/tiny_auto80_queue.cpp
namespace n0013fcd8 {
f32 func_002f8ad0(f32, f32) asm("_Z13func_002f8ad0ff");
// Flips a vector in X and Z and passes it on (probably camera direction).
void func_0013fcd8(u32 a0, f32* a1) asm("_Z13func_0013fcd8jPf");
void func_0013fcd8(u32 a0, f32* a1) {
    f32 f0 = -a1[0];
    f32 f1 = -a1[2];
    a1[0] = f0;
    a1[2] = f1;
    func_002f8ad0(f0, f1);
}
}  // namespace n0013fcd8

// ---- 0013fd10 from src/anon/batch_w48.cpp
namespace n0013fd10 {
struct Vq {
    f32 x, y, z, w;
    Vq() {}
    Vq(const Vq& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    Vq& operator=(const Vq& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
Vq YS__OBJ__get_dir(u32) asm("YS__OBJ__get_dir");
void func_0013fcd8(void*, Vq) asm("func_0013fcd8");
// Game camera: passes the facing direction of the camera target to func_0013fcd8 (probably sets
// the target yaw from it).
void dk__ObjCamera__getTargetYaw(u8* o) asm("dk__ObjCamera__getTargetYaw");
void dk__ObjCamera__getTargetYaw(u8* o) {
    Vq v;
    v = YS__OBJ__get_dir(((ObjCamData*)o)->target);
    func_0013fcd8(o, v);
}
}  // namespace n0013fd10

// ---- 0013fd78 from src/harata/libdk/objcamera.cpp
namespace dk {
void ObjCamera::initRadius() {
    ObjCameraLayout* c = reinterpret_cast<ObjCameraLayout*>(this);
    c->radius = c->defaultRadius;
}
}  // namespace dk

// ---- 0013fd88 from src/anon/misc_1.cpp
namespace n0013fd88 {
void dk_objcamera_clear_c4(void* self) asm("_Z21dk_objcamera_clear_c4Pv");
void dk_objcamera_clear_c4(void* self) { *(s32*)&((ObjCamData*)self)->subj_pitch = 0; }
}  // namespace n0013fd88

// ---- 0013fd90 from src/harata/libdk/objcamera.cpp
namespace dk {
void ObjCamera::initLockRadius() {
    ObjCameraLayout* c = reinterpret_cast<ObjCameraLayout*>(this);
    c->radius = c->defaultLockRadius;
}
}  // namespace dk

// ---- 0013fda0 from src/anon/tiny_auto80_queue.cpp
namespace n0013fda0 {
// Clamps the camera distance to its minimum; returns 1 when it was clamped.
u32 obj_clamp_min(u32 a0) asm("_Z13obj_clamp_minj");
u32 obj_clamp_min(u32 a0) {                  
    ObjCamData* c = (ObjCamData*)a0;
    f32 radius = c->radius;
    f32 min_radius = c->min_radius;
    u32 result = 0u;
    if (radius <= min_radius) {
        c->radius = min_radius;
        result = 1u;
    }
    return result;
}
}  // namespace n0013fda0

// ---- 0013fdc8 from src/anon/tiny_auto80_queue.cpp
namespace n0013fdc8 {
// Clamps the camera distance to its maximum; returns 1 when it was clamped.
u32 obj_clamp_max(u32 a0) asm("_Z13obj_clamp_maxj");
u32 obj_clamp_max(u32 a0) {                  
    ObjCamData* c = (ObjCamData*)a0;
    f32 radius = c->radius;
    f32 max_radius = c->max_radius;
    u32 result = 0u;
    if (max_radius <= radius) {
        c->radius = max_radius;
        result = 1u;
    }
    return result;
}
}  // namespace n0013fdc8

// ---- 0013fdf0 from src/anon/batch_w82.cpp
namespace n0013fdf0 {
s32 cameraconfig_is_pitch_inc(void*) asm("cameraconfig_is_pitch_inc");
s32 cameraconfig_is_pitch_dec(void*) asm("cameraconfig_is_pitch_dec");
void obj_clamp_min(void*) asm("obj_clamp_min");
void obj_clamp_max(void*) asm("obj_clamp_max");
// Game camera: moves the camera nearer or farther when the pitch inputs are pressed,
// inside its limits.
void dk__ObjCamera__objectiveUpDown(ObjCamData* o, ObjCamInput* p, f32 s) asm("dk__ObjCamera__objectiveUpDown");
void dk__ObjCamera__objectiveUpDown(ObjCamData* o, ObjCamInput* p, f32 s)
{
    if (cameraconfig_is_pitch_inc(p)) {
        o->radius -= p->field_2c * 8.0f * s;
        obj_clamp_min(o);
    } else if (cameraconfig_is_pitch_dec(p)) {
        o->radius += p->field_2c * 8.0f * s;
        obj_clamp_max(o);
    }
}
}  // namespace n0013fdf0

// ---- 0013fec0 from src/anon/batch_w27.cpp
namespace n0013fec0 {
f32 dk__ObjCamera__getTargetYaw(void*) asm("dk__ObjCamera__getTargetYaw");
void func_0013fd78(void*) asm("func_0013fd78");
// Game camera: resets the camera behind the player to its home yaw and look point.
void dk__ObjCamera__resetToHome(u8* p) asm("dk__ObjCamera__resetToHome");
void dk__ObjCamera__resetToHome(u8* p) {
    ObjCamData* c = (ObjCamData*)p;
    c->target_yaw = dk__ObjCamera__getTargetYaw(p);
    func_0013fd78(p);
    u8* d = (u8*)c->at;
    u8* s = (u8*)c->eye_target;
    if (d != s) {
        asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
    }
}
}  // namespace n0013fec0

// ---- 0013ff08 from src/anon/batch_w286.cpp
namespace n0013ff08 {
#define QCOPY_bfa0(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QV_bfa0 {
    f32 x, y, z, w;
    QV_bfa0() {}
    QV_bfa0(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }
    QV_bfa0(const QV_bfa0& o) { QCOPY_bfa0(this, &o); }
    QV_bfa0& operator=(const QV_bfa0& o) { if (this != &o) QCOPY_bfa0(this, &o); return *this; }
} __attribute__((aligned(16)));
static inline QV_bfa0 operator-(const QV_bfa0& a, const QV_bfa0& b) {
    QV_bfa0 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline QV_bfa0 operator+(const QV_bfa0& a, const QV_bfa0& b) {
    QV_bfa0 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline QV_bfa0 operator*(const QV_bfa0& a, f32 k) {
    QV_bfa0 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "f"(k) : "$8", "memory");
    return r;
}
#define QCOPY_b0a8(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QV_b0a8 {
    f32 x, y, z, w;
    QV_b0a8() {}
    QV_b0a8(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }
    QV_b0a8(const QV_b0a8& o) { QCOPY_b0a8(this, &o); }
} __attribute__((aligned(16)));
struct In13 { u64 x0; u64 x8; u8 p10[0x1c]; f32 x2c; u8 p30[0xc]; f32 x3c; };
struct Ob13 { u8 p0[0x3a]; u8 x3a; u8 p3b[5]; s32 x40; u8* x44; u8 p48[4]; f32 x4c; f32 x50; u8 p54[0x6c]; f32 xc0; };
extern f32 D_004573e8 asm("D_004573e8");
s32 YS__OBJ__can_subjective(u8*) asm("YS__OBJ__can_subjective");
s32 func_0019c4d0(u8*) asm("func_0019c4d0");
void dk_objcamera_clear_c4(Ob13*) asm("dk_objcamera_clear_c4");
void YS__FADE__start(u8*, f32, f32, f32) asm("YS__FADE__start");
void dk__ObjCamera__objectiveUpDown(Ob13*, In13*, f32) asm("dk__ObjCamera__objectiveUpDown");
void dk__ObjCamera__resetToHome(Ob13*) asm("dk__ObjCamera__resetToHome");
s32 func_001585a0(In13*) asm("func_001585a0");
s32 cameraconfig_is_yaw_dec(In13*) asm("cameraconfig_is_yaw_dec");
s32 cameraconfig_is_yaw_inc(In13*) asm("cameraconfig_is_yaw_inc");
f32 func_0017ce10(f32) asm("func_0017ce10");
// Controls the field camera in normal (objective) mode for time step `dt`: reset to
// home, yaw input, fade and following. Returns a state value.
s32 dk__ObjCamera__objective_control(Ob13* o, In13* in, f32 dt) asm("dk__ObjCamera__objective_control");
s32 dk__ObjCamera__objective_control(Ob13* o, In13* in, f32 dt) {
  s32 r = 0;
  if (YS__OBJ__can_subjective(o->x44) && (in->x8 & 0x400000)) {
    o->x40 = 1;
    o->xc0 = o->x4c + 0x1.921fb4p+1f;
    dk_objcamera_clear_c4(o);
    { f32 c = 30.0f; f32 a = 1.0f; YS__FADE__start(o->x44 + 0x834, a, 0.0f, c); }
  } else if (in->x8 & 0x20000) {
    dk__ObjCamera__resetToHome(o);
    r = 0;
    if (in->x3c != 0.0f) r = 1;
  } else if (cameraconfig_is_yaw_dec(in)) {
    o->x4c += D_004573e8 * in->x2c * dt;
    o->x50 = o->x4c = func_0017ce10(o->x4c);
  } else if (cameraconfig_is_yaw_inc(in)) {
    o->x4c -= D_004573e8 * in->x2c * dt;
    o->x50 = o->x4c = func_0017ce10(o->x4c);
  }
  if (!func_0019c4d0(o->x44) || (in->x0 & (1ull << 32))) {
    dk__ObjCamera__objectiveUpDown(o, in, dt);
  }
  o->x3a = 1;
  if (func_001585a0(in)) o->x3a = 0;
  return r;
}
}  // namespace n0013ff08
#undef QCOPY_bfa0
#undef QCOPY_b0a8

// ---- 001400b0 from src/anon/batch_wcx.cpp
namespace n001400b0 {
f32 fabsf(f32) asm("fabsf");
void obj_clamp_min(ObjCamData*) asm("obj_clamp_min");
void obj_clamp_max(ObjCamData*) asm("obj_clamp_max");
// Moves the camera distance toward the default lock-on distance by `x` each step,
// clamped to the allowed range.
void dk__ObjCamera__stepRadiusToDefaultLock(ObjCamData* p, f32 x) asm("dk__ObjCamera__stepRadiusToDefaultLock");
void dk__ObjCamera__stepRadiusToDefaultLock(ObjCamData* p, f32 x)
{
    if (fabsf(p->radius - p->defaultLockRadius) >= 1.0f) {
        if (p->defaultLockRadius < p->radius) {
            p->radius = p->radius - x;
            obj_clamp_min(p);
        } else {
            p->radius = p->radius + x;
            obj_clamp_max(p);
        }
    }
}
}  // namespace n001400b0

// ---- 00140150 from src/anon/batch_wcx.cpp
namespace n00140150 {
f32 fabsf(f32) asm("fabsf");
void obj_clamp_min(ObjCamData*) asm("obj_clamp_min");
void obj_clamp_max(ObjCamData*) asm("obj_clamp_max");
// Moves the camera distance toward its default by half of `x` per call (only when it is off by at
// least 1), clamped to the allowed range.
void dk__ObjCamera__stepRadiusHalfToDefault(ObjCamData* p, f32 x) asm("dk__ObjCamera__stepRadiusHalfToDefault");
void dk__ObjCamera__stepRadiusHalfToDefault(ObjCamData* p, f32 x)
{
    if (fabsf(p->radius - p->defaultRadius) >= 1.0f) {
        if (p->defaultRadius < p->radius) {
            p->radius = p->radius - x * 0.5f;
            obj_clamp_min(p);
        } else {
            p->radius = p->radius + x * 0.5f;
            obj_clamp_max(p);
        }
    }
}
}  // namespace n00140150

// ---- 00140210 from src/anon/batch_w100.cpp
namespace n00140210 {
extern f32 D_004573e0 asm("D_004573e0");
extern f32 D_004573e4 asm("D_004573e4");
s32 YS__OBJ__is_moved_xz(u32) asm("YS__OBJ__is_moved_xz");
f32 dk__ObjCamera__getTargetYaw(ObjCamData*) asm("dk__ObjCamera__getTargetYaw");
f32 fabsf(f32) asm("fabsf");
f32 YS__MATH__TurnRadian(f32, f32, f32) asm("YS__MATH__TurnRadian");
void dk__ObjCamera__stepRadiusHalfToDefault(ObjCamData*, f32) asm("dk__ObjCamera__stepRadiusHalfToDefault");
// Auto camera: when the target moves and the stick is not used, turns the camera yaw
// toward the target's facing at a speed based on the movement.
void dk__ObjCamera__auto_camera(ObjCamData* o, ObjCamInput* b, f32 k) asm("dk__ObjCamera__auto_camera");
void dk__ObjCamera__auto_camera(ObjCamData* o, ObjCamInput* b, f32 k) {
    f32 h, r, sc, v, a, c;
    if (!YS__OBJ__is_moved_xz(o->target)) return;
    if (b->field_3c == 0.0f) return;
    if (b->field_2c != 0.0f) return;
    if (!(b->field_34 < 0.9f)) return;
    h = 1.0f;
    r = dk__ObjCamera__getTargetYaw(o);
    sc = D_004573e0 + D_004573e4 * (((ObjCamTarget*)o->target)->turn_speed_scale - 8.0f);
    a = (fabsf(b->field_34) + h) * ((fabsf(b->field_30) + h) * 2.0f) * b->field_3c * sc * k;
    v = YS__MATH__TurnRadian(o->yaw, r, a);
    o->yaw = v;
    o->target_yaw = v;
    dk__ObjCamera__stepRadiusHalfToDefault(o, k);
}
}  // namespace n00140210

// ---- 00140370 from src/anon/tiny_auto80_queue.cpp
namespace n00140370 {
u32 dk__ObjCamera__resetToHome(...) asm("dk__ObjCamera__resetToHome");
// If a camera home (reset behind Sora) request is pending, clears it, resets the camera
// and returns 1; otherwise passes `a1` through.
u32 dk__ObjCamera__checkHomeRequest(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z31dk__ObjCamera__checkHomeRequestjjjjjjjj");
u32 dk__ObjCamera__checkHomeRequest(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r15 = (u32)((s32)0u + (1));
    r14 = (u32)(((ObjCamData*)r4)->home_request);
    r16 = (u32)(r5 & 0x00ffu);
    if (r14 == r15) {
        ((ObjCamData*)r4)->home_request = (u8)0u;
        r16 = (u32)((s32)0u + (1));
        r2 = ((u32(*)())dk__ObjCamera__resetToHome)();
    }
    r2 = r16;
    return r2;
}
}  // namespace n00140370

// ---- 001403b0 from src/anon/batch_w90.cpp
namespace n001403b0 {
struct VObj { void** vt; };
typedef s32 (*VFn)(void*);
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
void dk__ObjCamera__setDefaultFovRoll(void*) asm("dk__ObjCamera__setDefaultFovRoll");
s32 func_00167f18(s32) asm("func_00167f18");
s32 dk__ObjCamera__objective_control(void*, s32, f32) asm("dk__ObjCamera__objective_control");
s32 dk__ObjCamera__checkHomeRequest(void*, s32) asm("dk__ObjCamera__checkHomeRequest");
void dk__ObjCamera__auto_camera(void*, s32, f32) asm("dk__ObjCamera__auto_camera");
void dk__ObjCamera__setTargetFromObj(void*) asm("dk__ObjCamera__setTargetFromObj");
void dk__ObjCamera__calcEyeTarget(void*, void*, s32) asm("dk__ObjCamera__calcEyeTarget");
void func_0013fca8(void*) asm("func_0013fca8");
// Game camera update: sets default FOV, runs manual control from the right stick, home
// (reset) requests or the auto camera, then computes the eye and target.
void dk__ObjCamera__updateObjective(u8* self) asm("dk__ObjCamera__updateObjective");
void dk__ObjCamera__updateObjective(u8* self)
{
    s32 r = 0;
    dk__ObjCamera__setDefaultFovRoll(self);                         
    s32 g = func_00167f18(0);
    VObj* o = (VObj*)((ObjCamData*)self)->target;
    f32 dt = dk_vsync_func_frame_time;
    if (((VFn)o->vt[16])(o)) r = dk__ObjCamera__objective_control(self, g, dt);
    r = dk__ObjCamera__checkHomeRequest(self, r);
    if (!r && ((ObjCamData*)self)->auto_camera == 1) dk__ObjCamera__auto_camera(self, g, dt);
    dk__ObjCamera__setTargetFromObj(self);
    dk__ObjCamera__calcEyeTarget(self, ((ObjCamData*)self)->at_target, r);
    func_0013fca8(self);
}
}  // namespace n001403b0

// ---- 00140480 from src/anon/batch_w54.cpp
namespace n00140480 {
typedef unsigned int u128 __attribute__((mode(TI)));
struct Q16 {
    u128 v;
    Q16& operator=(const Q16& o) {
        if (this != &o)
            asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
};
struct Q16Pair {
    Q16 v[2];
};
s32 dk__Octree__intersectLineCamera(Q16Pair*, Q16*, void*, s32*) asm("dk__Octree__intersectLineCamera");
// Pulls the camera eye in to where the line from the target to the eye hits the room
// collision, if it does.
void dk__ObjCamera__calcAtTarget(Q16* p) asm("dk__ObjCamera__calcAtTarget");
void dk__ObjCamera__calcAtTarget(Q16* p) {
    Q16Pair in;
    Q16 out;
    s32 x;
    s32 y;
    Q16* pi = &in.v[1];
    Q16* ps = p + 1;
    in.v[0] = p[0];
    *pi = *ps;
    y = 0;
    Q16* po = &out;
    s32* px = &x;
    if (dk__Octree__intersectLineCamera(&in, po, px, &y)) *p = *po;
}
}  // namespace n00140480

// ---- 00140500 from src/anon/batch_w94.cpp
namespace n00140500 {
f32 func_0017ce10(f32) asm("func_0017ce10");
void fmatrix_set_identity(f32*) asm("fmatrix_set_identity");
void func_0011b6d8(f32*, f32) asm("func_0011b6d8");
void func_0011b720(f32*, f32) asm("func_0011b720");
extern f32 dk_objcamera_subj_pitch_min asm("dk_objcamera_subj_pitch_min");
extern f32 dk_objcamera_subj_pitch_max asm("dk_objcamera_subj_pitch_max");
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
static inline void qcopy(V4* d, V4* s) {
    if (d != s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
}
static inline void mulv(V4* out, f32* m, V4* v) {
    V4 t;
    asm volatile("lqc2 $vf5, 0(%1)\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 16(%0)\n\tlqc2 $vf3, 32(%0)\n\tlqc2 $vf4, 48(%0)\n\t"
                 "vmulax.xyzw ACC, $vf1, $vf5x\n\tvmadday.xyzw ACC, $vf2, $vf5y\n\tvmaddaz.xyzw ACC, $vf3, $vf5z\n\t"
                 "vmaddw.xyzw $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%2)" : : "r"(m), "r"(v), "r"(&t) : "memory");
    qcopy(out, &t);
}
static inline void addv(V4* out, V4* a, V4* b) {
    V4 t;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(&t), "r"(a), "r"(b) : "memory");
    qcopy(out, &t);
}
// First-person (subjective) camera: wraps yaw and pitch into range, clamps pitch to its
// limits, and sets the look-at point 350 units ahead of the eye along that yaw/pitch.
void dk__ObjCamera__calcSubjective(ObjCamData* p) asm("dk__ObjCamera__calcSubjective");
void dk__ObjCamera__calcSubjective(ObjCamData* p) {
    p->subj_yaw = func_0017ce10(p->subj_yaw);
    f32 v = func_0017ce10(p->subj_pitch);
    f32* pv = &p->subj_pitch;
    *pv = v;
    if (dk_objcamera_subj_pitch_max < v) *pv = dk_objcamera_subj_pitch_max;
    else if (v < dk_objcamera_subj_pitch_min) *pv = dk_objcamera_subj_pitch_min;
    V4 d;
    f32 m[16] __attribute__((aligned(16)));
    d.w = d.y = d.x = 0.0f;
    d.z = 350.0f;
    fmatrix_set_identity(m);
    func_0011b6d8(m, p->subj_pitch);
    func_0011b720(m, p->subj_yaw);
    mulv(&d, m, &d);
    addv((V4*)p->at_target, (V4*)p->eye_target, &d);
}
}  // namespace n00140500

// ---- 00140618 from src/anon/batch_w92.cpp
namespace n00140618 {
struct V140 {
    f32 x, y, z, w;
    V140& operator=(const V140& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct In140 { u64 f0; u64 f8; u8 pad[20]; f32 f36; u32 pad2; f32 f44; };
s32 YS__OBJ__can_subjective(u32) asm("YS__OBJ__can_subjective");
s32 func_0019c4d0(u32) asm("func_0019c4d0");
void dk__ObjCamera__cancelSubjective(f32) asm("dk__ObjCamera__cancelSubjective");
f32 dk__ObjCamera__getTargetYaw(u8*) asm("dk__ObjCamera__getTargetYaw");
void dk__ObjCamera__setTargetFromObj(u8*) asm("dk__ObjCamera__setTargetFromObj");
void dk__ObjCamera__calcEyeTarget(u8*, u8*, s32) asm("dk__ObjCamera__calcEyeTarget");
void dk_objcamera_clear_c4(u8*) asm("dk_objcamera_clear_c4");
V140 YS__OBJ__get_subjective_camera_pos(u32) asm("YS__OBJ__get_subjective_camera_pos");
void dk__ObjCamera__calcSubjective(u8*) asm("dk__ObjCamera__calcSubjective");
extern f32 D_004573ec asm("D_004573ec");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
// First-person camera control: leaves first person if not allowed or cancelled;
// otherwise puts the camera at the target's first-person point, follows its yaw and
// turns the pitch with the stick.
void dk__ObjCamera__subjective_control(ObjCamData* c, In140* in) asm("dk__ObjCamera__subjective_control");
void dk__ObjCamera__subjective_control(ObjCamData* c, In140* in) {
    u8* p = (u8*)c;
    if (!YS__OBJ__can_subjective(c->target) || (in->f8 & 0x400000)) {
        dk__ObjCamera__cancelSubjective(30.0f);
        c->yaw = c->target_yaw = dk__ObjCamera__getTargetYaw(p);
        dk__ObjCamera__setTargetFromObj(p);
        dk__ObjCamera__calcEyeTarget(p, (u8*)c->at_target, 0);
        return;
    }
    if (in->f8 & 0x20000) dk_objcamera_clear_c4(p);
    f32 k = dk_vsync_func_frame_time;
    *(V140*)c->eye_target = YS__OBJ__get_subjective_camera_pos(c->target);
    f32 x = dk__ObjCamera__getTargetYaw(p);
    c->target_yaw = x;
    c->yaw = x;
    c->subj_yaw = x + 3.1415925f;
    if (!func_0019c4d0(c->target) && (in->f0 & 0xc0000)) {
        c->subj_pitch -= in->f36 * in->f44 * D_004573ec * k;
    }
    dk__ObjCamera__calcSubjective(p);
}
}  // namespace n00140618

// ---- 00140760 from src/anon/batch_w37.cpp
namespace n00140760 {
void dk__ObjCamera__setDefaultFovRoll(void*) asm("dk__ObjCamera__setDefaultFovRoll");
u32 func_00167f18(u32) asm("func_00167f18");
void dk__ObjCamera__subjective_control(void*, u32) asm("dk__ObjCamera__subjective_control");
typedef s32 (*VFn)(void*);
// First person camera update: sets the field of view and roll and follows the target.
void dk__ObjCamera__updateSubjective(u8* p) asm("dk__ObjCamera__updateSubjective");
void dk__ObjCamera__updateSubjective(u8* p) {
    dk__ObjCamera__setDefaultFovRoll(p);                         
    u32 v = func_00167f18(0);
    u8* o = (u8*)((ObjCamData*)p)->target;
    if ((*(VFn*)(*(u8**)o + 64))(o)) dk__ObjCamera__subjective_control(p, v);
}
}  // namespace n00140760

// ---- 001407d0 from src/anon/batch_w55.cpp
namespace n001407d0 {
struct Q16 { u32 w[4]; } __attribute__((aligned(16)));
static inline void copyQ(void* d, const void* s) {
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
}
struct FpW55 { s32 cls; u32 sign; s32 exp; u32 pad; u64 frac; } __attribute__((aligned(16)));
s32 eventcamera_is_interpolating(void) asm("eventcamera_is_interpolating");
void eventcamera_get_saved_reference(Q16*) asm("eventcamera_get_saved_reference");
void eventcamera_get_saved_position(Q16*) asm("eventcamera_get_saved_position");
f32 eventcamera_get_saved_fov(void) asm("eventcamera_get_saved_fov");
f32 eventcamera_get_saved_roll(void) asm("eventcamera_get_saved_roll");
void dk__EventCamera__resetEventInterpolation(void) asm("dk__EventCamera__resetEventInterpolation");
// Copies the saved event camera (look-at point, position, field of view) into the game
// camera while the event camera is blending back.
void dk__ObjCamera__copyFromEventCamera(u8* p) asm("dk__ObjCamera__copyFromEventCamera");
void dk__ObjCamera__copyFromEventCamera(u8* p) {
    if (!eventcamera_is_interpolating()) return;
    Q16 t;
    eventcamera_get_saved_reference(&t);
    if ((Q16*)p != &t) copyQ(p, &t);
    u8* q = p + 16;
    eventcamera_get_saved_position(&t);
    if ((Q16*)q != &t) copyQ(q, &t);
    ((ObjCamData*)p)->fov = eventcamera_get_saved_fov();
    ((ObjCamData*)p)->roll = eventcamera_get_saved_roll();
    dk__EventCamera__resetEventInterpolation();                       
}
}  // namespace n001407d0

// ---- 00140850 from src/anon/batch_w26.cpp
namespace n00140850 {
static inline void qcopy(void* d, const void* s) {
    if (d != s) {
        asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
    }
}
inline void* operator new(unsigned int, void* p) { return p; }
// Game camera: saves the current position, target and angle as the previous ones.
void dk__ObjCamera__savePrevious(ObjCamData* p) asm("dk__ObjCamera__savePrevious");
void dk__ObjCamera__savePrevious(ObjCamData* p) {
    qcopy(p->prev_at_target, p->at_target);
    qcopy(p->prev_eye_target, p->eye_target);
    qcopy(p->field_b0, p->field_a0);
}
}  // namespace n00140850

// ---- 001408a0 from src/anon/batch_w1625.cpp
namespace n001408a0 {
struct W1625V4 {
    f32 x, y, z, w;
    W1625V4() {}
    W1625V4(const W1625V4& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    W1625V4& operator=(const W1625V4& o)
    {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    void set(const W1625V4& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
} __attribute__((aligned(16)));
struct W1625Target { u8 pad[0x114]; f32 dist; };
struct W1625Cam {
    W1625V4 eye;             
    W1625V4 at;              
    W1625V4 up;                                  
    u8 pad30[0x10];
    u32 mode;                
    W1625Target* target;         
    u8 pad48[0x18];
    W1625V4 at2;             
    W1625V4 at3;             
    W1625V4 eyeGoal;         
    W1625V4 eyeVel;          
    W1625V4 upGoal;          
    W1625V4 upVel;           
};
void Spring_13f6e8(W1625V4* out, W1625V4* pos, W1625V4* goal, W1625V4* vel, f32 dt, f32 k, f32 damp, f32 rest) asm("vec_spring_damper_step");
u8 dk__ObjCamera__collision_2(W1625V4*, W1625Cam*, W1625V4*, s32, s32) asm("dk__ObjCamera__collision_2");
void dk__ObjCamera__calcAtTarget(W1625Cam*) asm("dk__ObjCamera__calcAtTarget");
void func_0015a4e0(W1625Cam*) asm("func_0015a4e0");
u8* kn__getProjection(s32) asm("kn__getProjection");
void kn__Projection__setFOV(u8*, s32, f32) asm("kn__Projection__setFOV");
u8* kn__getCamera(s32) asm("kn__getCamera");
void kn__Camera__lookAtRoll(u8*, W1625V4*, W1625Cam*, f32) asm("kn__Camera__lookAtRoll");
// Sets the field camera for this frame: springs the eye and target toward their goals,
// checks camera collision and sets the projection and look-at.
void dk__ObjCamera__setCamera(W1625Cam* c, u8 noUpdate) asm("dk__ObjCamera__setCamera");
void dk__ObjCamera__setCamera(W1625Cam* c, u8 noUpdate)
{
    W1625V4 out, pos, goal, vel;
    f32 dt = 0.07f;
    if (!noUpdate && c->target) dt += (c->target->dist - 8.0f) * 0.0006f;
    pos.set(c->eye); goal.set(c->eyeGoal); vel.set(c->eyeVel);
    Spring_13f6e8(&out, &pos, &goal, &vel, dt + 0.03f, 2.5f, 0.5f, 1.0f);
    c->eye = out;
    pos.set(c->at); goal.set(c->at2); vel.set(c->at3);
    Spring_13f6e8(&out, &pos, &goal, &vel, dt, 2.5f, 0.5f, 1.0f);
    c->at = out;
    pos.set(c->up); goal.set(c->upGoal); vel.set(c->upVel);
    Spring_13f6e8(&out, &pos, &goal, &vel, dt, 2.5f, 0.5f, 0.001f);
    c->up = out;
    if (noUpdate) return;
    switch (c->mode) {
    case 0: case 3: case 6: case 8:
        if (dk__ObjCamera__collision_2(&c->at3, c, &c->at, 1, 0)) c->at2 = c->at;
        break;
    case 2:
        func_0015a4e0(c);
        break;
    case 1: case 7: case 9: case 10:
        dk__ObjCamera__calcAtTarget(c);
        break;
    case 11:
        break;
    }
    kn__Projection__setFOV(kn__getProjection(1), 0, c->up.x);
    kn__Camera__lookAtRoll(kn__getCamera(1), &c->at, c, c->up.y);
}
}  // namespace n001408a0

// ---- 00140b68 from src/anon/batch_wcx2.cpp
namespace n00140b68 {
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
void LIGHTSET__init(void* p) asm("LIGHTSET__init");
struct PoolI {
    u8 d[112];
    PoolI() { LIGHTSET__init(this); }
    ~PoolI() {}
} __attribute__((aligned(16)));
u32 func_001069e8(void) asm("func_001069e8");
void dk__ObjCamera__savePrevious(u8*) asm("dk__ObjCamera__savePrevious");
void dk__ObjCamera__updateObjective(u8*) asm("dk__ObjCamera__updateObjective");
void dk__ObjCamera__initAngle(u8*) asm("dk__ObjCamera__initAngle");
void func_00140f30(u8*) asm("func_00140f30");
void dk__ObjCamera__copyFromEventCamera(u8*) asm("dk__ObjCamera__copyFromEventCamera");
void dk__ObjCamera__setCamera(u8*, u8) asm("dk__ObjCamera__setCamera");
void dk__ObjCamera__updateSubjective(u8*) asm("dk__ObjCamera__updateSubjective");
void func_0015a5a8(u8*) asm("func_0015a5a8");
void func_00159070_x8002(u8*) asm("dk__ReactionCamera__update");
void func_00159b00(u8*) asm("func_00159b00");
void dk__LightCycleCamera__update(u8*) asm("dk__LightCycleCamera__update");
void dk__DangleCamera__update(u8*) asm("dk__DangleCamera__update");
void dk__ScopeCamera__update(u8*) asm("dk__ScopeCamera__update");
void dk__CannonCamera__update(u8*) asm("dk__CannonCamera__update");
void dk__FPSCamera__update(u8*) asm("dk__FPSCamera__update");
void dk__BookCamera__update(u8*) asm("dk__BookCamera__update");
// Field camera update: unless paused (and `flag` is 0), saves the previous state and
// runs the update for the current camera mode (follow, first person, light cycle, scope,
// cannon, book and others), then applies the angle, the event camera and sets the
// camera.
void dk__ObjCamera__update(u8* p, u8 flag) asm("_Z21dk__ObjCamera__updatejjjj");
void dk__ObjCamera__update(u8* p, u8 flag) {
    if (((ObjCamData*)p)->target == 0) return;
    if (flag == 0 && func_001069e8() != 0) return;
    dk__ObjCamera__savePrevious(p);
    switch (((ObjCamData*)p)->mode) {
    case 0: dk__ObjCamera__updateObjective(p); break;
    case 1: dk__ObjCamera__updateSubjective(p); break;
    case 2: func_0015a5a8(p); break;
    case 3: func_00159070_x8002(p); break;
    case 4: func_00159b00(p); break;
    case 5: dk__LightCycleCamera__update(p); break;
    case 6: dk__DangleCamera__update(p); break;
    case 7: dk__ScopeCamera__update(p); break;
    case 8: dk__CannonCamera__update(p); break;
    case 9: dk__FPSCamera__update(p); break;
    case 10: dk__BookCamera__update(p); break;
    case 11: break;
    }
    dk__ObjCamera__initAngle(p);
    func_00140f30(p);
    dk__ObjCamera__copyFromEventCamera(p);
    dk__ObjCamera__setCamera(p, flag);
}
}  // namespace n00140b68

// ---- 00140cc8 from src/anon/tiny_wrappers_more80_reloc.cpp
namespace n00140cc8 {
u32 dk__ObjCamera__update(u32, u32, u32, u32) asm("_Z21dk__ObjCamera__updatejjjj");
extern u8 dk_obj_camera_instance asm("dk_obj_camera_instance");
u32 func_00140cc8(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_00140cc8jjjj");
u32 func_00140cc8(u32 a0, u32 a1, u32 a2, u32 a3) {
    return dk__ObjCamera__update((u32)&dk_obj_camera_instance, 0x00000000u, a2, a3);
}
}  // namespace n00140cc8

// ---- 00140ce8 from src/anon/batch_w29.cpp
namespace n00140ce8 {
void createTask(void) asm("_ZN2dk9ObjCamera10createTaskEv");
void camera_task(void) asm("_ZN2dk11camera_taskEP4TASK");
void dk__EventCamera__resetEventInterpolation(void) asm("dk__EventCamera__resetEventInterpolation");
void kn__pushCameraNumber(u32) asm("kn__pushCameraNumber");
void dk__ObjCamera__reset(void*) asm("dk__ObjCamera__reset");
struct GameMode { u32 field_0; u32 field_4; };
GameMode* func_00102c80(void) asm("func_00102c80");
void func_00102788(u32, u32, u32, void*) asm("func_00102788");
extern u8 dk_obj_camera_instance[] asm("dk_obj_camera_instance");
// Starts the game camera task: resets the event blend, selects camera 0 and resets the object camera.
void createTask(void) {
    dk__EventCamera__resetEventInterpolation();                       
    kn__pushCameraNumber(0);                     
    dk__ObjCamera__reset(dk_obj_camera_instance);
    func_00102788(func_00102c80()->field_4, 1, 26000, (void*)camera_task);
}
}  // namespace n00140ce8

// ---- 00140d38 from src/anon/auto80_199_queue.cpp
namespace n00140d38 {
// Points the field camera at object `target` with camera preset `preset`: unless the
// current camera mode is 7 it reloads the preset and, outside mode 1, pushes camera
// number 0.
void func_00140d38(u32 target, u32 preset) asm("_Z13func_00140d38jj");
void func_00140d38(u32 target, u32 preset) {
    ObjCamData* s0 = (ObjCamData*)dk_obj_camera_instance;
    s0->target = target;

    if (func_00140dc0() == 7) {
        return;
    }

    s0->preset = preset;
    s0->mode = 0;
    dk__ObjCamera__reloadPreset((u32)s0);

    if (func_001069e8() == 1) {
        return;
    }

    kn__pushCameraNumber(0);                     
}
}  // namespace n00140d38

// ---- 00140db0 from src/anon/tiny.cpp
namespace n00140db0 {
void dk__ObjCamera__destroy(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22dk__ObjCamera__destroyjjjj");
void dk__ObjCamera__destroy(u32 a0, u32 a1, u32 a2, u32 a3) {
    SR_00348754 = (u32)0;
}
}  // namespace n00140db0

// ---- 00140dc0 from src/harata/libdk/objcamera.cpp
namespace dk {
extern u32 dk_obj_camera_mode asm("dk_obj_camera_mode");
s32 ObjCamera::getMode() { return (s32)dk_obj_camera_mode; }
}  // namespace dk

// ---- 00140dd0 from src/anon/auto200_999.cpp
namespace dk {
// Camera returns to its normal mode (or mode 2 when a lock is set).
void ObjCamera::returnMode() {
    ObjCameraLayout* c = reinterpret_cast<ObjCameraLayout*>(this);
    if (c->field_3b != 0) {
        c->cam_mode = 2;
        return;
    }
    c->cam_mode = 0;
}
}  // namespace dk

// ---- 00140df0 from src/harata/libdk/objcamera.cpp
namespace dk {
extern ObjCamera dk_obj_camera_instance asm("dk_obj_camera_instance");
ObjCamera* ObjCamera::getInstance() { return &dk_obj_camera_instance; }
}  // namespace dk

// ---- 00140e00 from src/anon/tiny_wrappers_more.cpp
namespace n00140e00 {
u32 dk__ObjCamera__loadPreset(u32, u32, u32, u32) asm("_Z25dk__ObjCamera__loadPresetjjjj");
u32 dk__ObjCamera__loadPreset1(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z26dk__ObjCamera__loadPreset1jjjj");
u32 dk__ObjCamera__loadPreset1(u32 a0, u32 a1, u32 a2, u32 a3) {
    return dk__ObjCamera__loadPreset(a0, 0x00000001u, a2, a3);
}
}  // namespace n00140e00

// ---- 00140e18 from src/anon/tiny_wrappers_more.cpp
namespace n00140e18 {
u32 dk__ObjCamera__loadPreset(u32, u32, u32, u32) asm("_Z25dk__ObjCamera__loadPresetjjjj");
u32 dk__ObjCamera__loadPreset0(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z26dk__ObjCamera__loadPreset0jjjj");
u32 dk__ObjCamera__loadPreset0(u32 a0, u32 a1, u32 a2, u32 a3) {
    return dk__ObjCamera__loadPreset(a0, 0x00000000u, a2, a3);
}
}  // namespace n00140e18

// ---- 00140e30 from src/anon/batch_w77.cpp
namespace n00140e30 {
void dk__ObjCamera__loadPreset(u32 a, u32 b, u32 c, u32 d) asm("_Z25dk__ObjCamera__loadPresetjjjj");
extern f32 D_004573f8[] asm("D_004573f8");
void dk__ObjCamera__setDefaultFovRoll(ObjCamData*) asm("dk__ObjCamera__setDefaultFovRoll");
void dk__ObjCamera__initAngle(ObjCamData*) asm("dk__ObjCamera__initAngle");
void func_0013fd78(ObjCamData*) asm("func_0013fd78");
static inline f32 Get(s32 i)
{
    return D_004573f8[i];
}
// Loads camera preset `b`: field of view, default and lock-on radius, min and max radius
// and one more value from the preset table, then resets angle and roll.
void dk__ObjCamera__loadPreset(u32 a, u32 b, u32 c, u32 d)
{
    ObjCamData* p = (ObjCamData*)a;
    s32 i = b * 6;
    p->preset_fov = Get(i);
    p->preset_roll = 0.0f;
    dk__ObjCamera__setDefaultFovRoll(p);                         
    dk__ObjCamera__initAngle(p);
    p->defaultRadius = Get(i + 1);
    p->defaultLockRadius = Get(i + 2);
    p->min_radius = Get(i + 3);
    p->max_radius = Get(i + 4);
    p->height_coef = Get(i + 5);
    func_0013fd78(p);
}
}  // namespace n00140e30

// ---- 00140ef8 from src/anon/tiny_wrappers_more.cpp
namespace n00140ef8 {
u32 dk__ObjCamera__loadPreset(u32, u32, u32, u32) asm("_Z25dk__ObjCamera__loadPresetjjjj");
u32 dk__ObjCamera__reloadPreset(u32 objCamData, u32 a1, u32 a2, u32 a3) asm("_Z27dk__ObjCamera__reloadPresetjjjj");
u32 dk__ObjCamera__reloadPreset(u32 objCamData, u32 a1, u32 a2, u32 a3) {
    return dk__ObjCamera__loadPreset(objCamData, ((ObjCamData*)objCamData)->preset, a2, a3);
}
}  // namespace n00140ef8

// ---- 00140f10 from src/anon/tiny.cpp
namespace n00140f10 {
void func_00140f10(u32 objCamData, u32 a1, u32 a2, u32 a3) asm("_Z13func_00140f10jjjj");
void func_00140f10(u32 objCamData, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    u32 v = (u32)((s32)1);
    ((ObjCamData*)objCamData)->warp_request = (u8)v;
}
}  // namespace n00140f10

// ---- 00140f20 from src/anon/tiny.cpp
namespace n00140f20 {
void dk__ObjCamera__setHome(u32 objCamData, u32 a1, u32 a2, u32 a3) asm("_Z22dk__ObjCamera__setHomejjjj");
void dk__ObjCamera__setHome(u32 objCamData, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    u32 v = (u32)((s32)1);
    ((ObjCamData*)objCamData)->home_request = (u8)v;
}
}  // namespace n00140f20

// ---- 00140f30 from src/anon/tiny_auto80_queue.cpp
namespace n00140f30 {
u32 dk__ObjCamera__setDefaultFovRoll(...) asm("dk__ObjCamera__setDefaultFovRoll");
u32 dk__ObjCamera__resetVectors(...) asm("dk__ObjCamera__resetVectors");
// Game camera: handles a warp request by resetting the camera.
void func_00140f30(u32 objCamData) asm("_Z13func_00140f30j");
void func_00140f30(u32 objCamData) {
    if (((ObjCamData*)objCamData)->warp_request == (u8)0u) {
        return;
    }
    u32 s0 = objCamData;
    ((ObjCamData*)objCamData)->warp_request = (u8)0u;
    dk__ObjCamera__setDefaultFovRoll(objCamData);                         
    dk__ObjCamera__resetVectors(s0);
}
}  // namespace n00140f30

// ---- 00140f78 from src/anon/batch_w52.cpp
namespace n00140f78 {
u32 func_00140dc0(void) asm("func_00140dc0");
extern u8 dk_obj_camera_instance[] asm("dk_obj_camera_instance");
void func_0013fd78(ObjCamData*) asm("func_0013fd78");
void dk__ObjCamera__reset(ObjCamData*) asm("dk__ObjCamera__reset");
void dk__ObjCamera__update(ObjCamData*, u32) asm("dk__ObjCamera__update");
// Computes the game camera's default view (resets and updates it once) and returns its
// look-at point and position.
void dk__ObjCamera__calcDefaultView(u8* a, u8* b) asm("dk__ObjCamera__calcDefaultView");
void dk__ObjCamera__calcDefaultView(u8* a, u8* b) {
    u32 v = func_00140dc0();
    ObjCamData* g = (ObjCamData*)dk_obj_camera_instance;
    g->mode = 0;
    func_0013fd78(g);
    dk__ObjCamera__reset(g);
    dk__ObjCamera__update(g, 1);
    if (a != (u8*)g->at) QCOPY(a, g->at);
    if (b != (u8*)g) QCOPY(b, g);
    g->mode = v;
}
}  // namespace n00140f78

// ---- 00141010 from src/anon/batch_w49.cpp
namespace n00141010 {
s32 dk__ObjCamera__isSubjective(f32) asm("dk__ObjCamera__isSubjective");
void YS__FADE__start(u32, f32, f32, f32) asm("YS__FADE__start");
struct S348710 { u8 pad[64]; u32 f64; u32 f68; };
extern S348710 dk_obj_camera_instance asm("dk_obj_camera_instance");
// Game camera: leaves first-person view by fading the player back in.
void dk__ObjCamera__cancelSubjective(f32 x) asm("dk__ObjCamera__cancelSubjective");
void dk__ObjCamera__cancelSubjective(f32 x) {
    if (dk__ObjCamera__isSubjective(x)) {
        S348710* s = &dk_obj_camera_instance;
        if (s->f68) {
            YS__FADE__start(s->f68 + 2100, 0.0f, 1.0f, x);
            s->f64 = 0;
        }
    }
}
}  // namespace n00141010

// ---- 00141070 from src/anon/tiny.cpp
namespace n00141070 {
extern u32 D_00348730 asm("D_00348730");
f32 func_00141070(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_00141070jjjj");
f32 func_00141070(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return *(f32*)&D_00348730;
}
}  // namespace n00141070

// ---- 00141080 from src/anon/tiny_auto80_queue.cpp
namespace n00141080 {
u32 func_00140dc0(...) asm("func_00140dc0");
u32 dk__ObjCamera__isExist(...) asm("dk__ObjCamera__isExist");
// Returns 1 if the game camera exists and is in first-person (subjective) mode, else 0.
u32 dk__ObjCamera__isSubjective(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z27dk__ObjCamera__isSubjectivejjjjjjjj");
u32 dk__ObjCamera__isSubjective(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r2 = ((u32(*)())dk__ObjCamera__isExist)();
    r15 = 0u;
    if (r2 != 0u) {
        r2 = ((u32(*)())func_00140dc0)();
        r2 = (u32)(r2 ^ 0x0001u);
        r15 = ((u32)r2 < 0x00000001u);
    }
    r2 = r15;
    return r2;
}
}  // namespace n00141080

// ---- 001410b8 from src/anon/tiny.cpp
namespace n001410b8 {
extern u32 D_00348754 asm("D_00348754");
u32 dk__ObjCamera__isExist(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22dk__ObjCamera__isExistjjjj");
u32 dk__ObjCamera__isExist(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (D_00348754 != 0);
}
}  // namespace n001410b8

// ---- 001410c8 from src/anon/tiny_auto80_queue.cpp
namespace n001410c8 {
u32 func_00140dc0(...) asm("func_00140dc0");
u32 dk__ObjCamera__isExist(...) asm("dk__ObjCamera__isExist");
// Returns 1 when the game camera exists and is in mode 7.
u32 dk__ObjCamera__isMode7(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z22dk__ObjCamera__isMode7jjjjjjjj");
u32 dk__ObjCamera__isMode7(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r2 = ((u32(*)())dk__ObjCamera__isExist)();
    r15 = 0u;
    if (r2 != 0u) {
        r2 = ((u32(*)())func_00140dc0)();
        r2 = (u32)(r2 ^ 0x0007u);
        r15 = ((u32)r2 < 0x00000001u);
    }
    r2 = r15;
    return r2;
}
}  // namespace n001410c8

