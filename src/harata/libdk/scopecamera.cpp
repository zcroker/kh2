/*
 * System overview: the scope camera (first part).
 * What it does in the game: a first-person aiming camera that looks from the target's head
 * toward a point and blends the eye position into place (probably for aiming or looking through
 * something in a minigame or event).
 * Key functions: dk__ScopeCamera__start, dk__ScopeCamera__update.
 * Globals: dk_light_fadein / dk_light_fadeout share this file's data.
 * Connections: dk::ObjCamera (getInstance, cancelSubjective), YS::OBJ positions. The rest of the
 * file (ScopeCamera::destroy and the light fade values) is src/yasui/libys/light.cpp.
 */
#include "../../common/types.h"
#include "objcamera.hpp"

// dk::ScopeCamera, first part (0x158708-0x158900): the scope (first-person aim) camera. It looks
// from the target's head toward a point and blends the eye position. The rest of the file
// (ScopeCamera::destroy and the light fade values that share its data) is src/yasui/libys/light.cpp.

struct V4 {
    f32 x, y, z, w;
    V4() {}
    V4(const V4& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    V4& operator=(const V4& o) { if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); return *this; }
} __attribute__((aligned(16)));
static inline V4 Lerp(const V4& a, const V4& b, f32 t) {
    V4 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tmfc1 $8, %3\n\tqmtc2 $8, $vf3\n\tvaddw.x $vf4, $vf0, $vf0w\n\tvsub.x $vf4, $vf4, $vf3\n\tvmulax.wxyz ACC, $vf2, $vf3x\n\tvmaddx.wxyz $vf1, $vf1, $vf4x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "r"(&b), "f"(t) : "$8", "memory");
    return r;
}
static inline f32 Normalize(V4* v) {
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)" : "=f"(r) : "r"(v) : "$8", "memory");
    return r;
}
static inline void MulS(V4* v, f32 s) {
    asm volatile("lqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(v), "f"(s) : "$8", "memory");
}
static inline V4 operator-(const V4& a, const V4& b) {
    V4 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline V4 operator+(const V4& a, const V4& b) {
    V4 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
struct C8708 { V4 p0; u8 pad[80]; V4 p96; u8 pad2[16]; V4 p128; };

extern u8* dk_scope_camera_target;  // target object
extern f32 dk_scope_camera_eye_height;  // eye height offset

extern f32 dk_light_fadeout;  // blend factor
extern f32 dk_light_fadein;  // look distance
extern V4 D_0034a9a0;   // eye position

extern "C" {
V4* YS__OBJ__get_pos(u8*);  // obj_get_attach_or_alt
void dk__ObjCamera__cancelSubjective(f32);
u8* func_00140df0(void) asm("_ZN2dk9ObjCamera11getInstanceEv");

// Scope (first-person aim) camera update: places the eye at the target's head and blends
// the look point toward a fixed point.
void dk__ScopeCamera__update(C8708* o) {
    V4 a;
    V4 d;
    a = *YS__OBJ__get_pos(dk_scope_camera_target);  // obj_get_attach_or_alt
    a.y -= dk_scope_camera_eye_height;
    d = a - D_0034a9a0;
    Normalize(&d);
    MulS(&d, dk_light_fadein);
    d = D_0034a9a0 + d;
    o->p96 = Lerp(a, d, dk_light_fadeout);
    o->p128 = D_0034a9a0;
    o->p0 = D_0034a9a0;
}

// Scope camera start: switches to first-person scope mode on the target at an eye
// height.
void dk__ScopeCamera__start(u8* obj, f32 f) {
    dk__ObjCamera__cancelSubjective(30.0f);
    ((dk::ObjCameraLayout*)func_00140df0())->cam_mode = 7;
    dk_scope_camera_target = obj;
    dk_scope_camera_eye_height = f;
    dk_light_fadeout = 0.5f;
    dk_light_fadein = 10.0f;
    asm volatile("sqc2 $vf0, 0(%0)" : : "r"(&D_0034a9a0) : "memory");
}

}  // extern "C"

u8* dk_scope_camera_target = 0;
f32 dk_scope_camera_eye_height = 0.0f;
