/*
 * System overview: the engine camera and projection.
 * What it does in the game: the 3D camera everything is drawn through: position, look-at point,
 * roll, field of view, the projection matrix, and the single-view and multi-view camera sets.
 * Main classes: kn::Camera and kn::Projection.
 * Key functions: Camera (ctor), setPosition/setReference/setUpVector/setRoll, lookAtRoll/
 * lookAt, pan, rotateAroundReference, calcViewMatrix, getEyeFromMatrix; Projection::calcMatrix,
 * getFOV, getScreenZ, getViewClipGsMatrix; getCamera/getProjection, setCameraNumber/
 * setCameraMulti/getCameraMode, save/restoreCameraState.
 * Globals: the camera/projection tables (two sets, single and multi view, plus a saved copy)
 * and the Camera vtable at 0x33cc50.
 * Connections: the game cameras (dk::TargetCamera, dk::ObjCamera, the player camera
 * gb::PLAYER_CAMERA, worldmap::CameraManager) set it; dk::ViewFrustum culls against it.
 */
#include "../../common/types.h"
#include "camera.hpp"
#include "projection.hpp"
#include "../../harata/libdk/viewfrustum.hpp"

// kn camera and projection (0x1065d8-0x108068): the camera/projection tables (two sets, single and
// multi view, plus a saved copy), the projection matrix set-up, the look-at matrix and the camera
// moves. The static initialiser (0x107d20) and its I/D stubs are plain functions; the .ctors/.dtors
// entries and the Camera vtable (0x33cc50) stay retail data.

s32 D_0033cc38_def asm("kn_camera_number") = 0;  // current camera number
s32 D_0033cc3c_def asm("kn_camera_number_prev") = 0;  // previous camera number
s32 D_0033cc40_def asm("kn_camera_index") = 0;  // camera index
u8 D_0033cc44_def asm("kn_camera_multi_view") = 0;   // multi view flag

namespace kn {
extern u32 kn_camera_multi_view asm("kn_camera_multi_view");
extern u32 kn_camera_vtable asm("kn_camera_vtable");
}  // namespace kn

// ---- 001065d8 (from src/anon/batch_w1966.cpp)
// shared by the functions below (was copied into each namespace)
struct W1966Pad;
struct W1966I3;
struct W1966Pair;
struct W1966Pad {
    u8 b[16];
    W1966Pad& operator=(const W1966Pad&) { return *this; }
} __attribute__((aligned(16)));
struct W1966I3 { s32 a, b, c; };
struct W1966Pair { void* a; void* b; } __attribute__((aligned(8)));

namespace n001065d8 {
#define W1966_QCOPY4(d, s) asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)" : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory")
#define W1966_QCOPY1(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct W1966Mat {
    f32 m[4][4];
    W1966Mat& operator=(const W1966Mat& o) { if (this != &o) W1966_QCOPY4(this, &o); return *this; }
} __attribute__((aligned(16)));
struct W1966Vec {
    f32 v[4];
    W1966Vec& operator=(const W1966Vec& o) { if (this != &o) W1966_QCOPY1(this, &o); return *this; }
} __attribute__((aligned(16)));
struct W1966A {
    W1966Mat m0;
    f32 f40;
    s32 i44, i48;
    W1966I3 t4c;
    W1966Pair p58;
    void* p60;
    f32 f64, f68, f6c, f70, f74, f78;
    W1966Mat m80;
    W1966Mat mc0;
};
struct W1966B {
    W1966Pad e0;
    W1966Mat m10;
    W1966Vec v50, v60, v70;
    f32 f80;
};
extern W1966A kn_projection_multi[2] asm("kn_projection_multi");
extern W1966B kn_camera_multi[2] asm("kn_camera_multi");
extern W1966A kn_projection_saved[2] asm("kn_projection_saved");
extern W1966B kn_camera_saved[2] asm("kn_camera_saved");
// Saves both cameras and projections into the saved copy.
void kn__saveCameraState(void) asm("kn__saveCameraState");
void kn__saveCameraState(void) {
    s32 i;
    for (i = 0; i < 2; i++) {
        kn_projection_saved[i] = kn_projection_multi[i];
        kn_camera_saved[i] = kn_camera_multi[i];
    }
}
#undef W1966_QCOPY4
#undef W1966_QCOPY1
}  // namespace n001065d8

// ---- 001067b8 (from src/anon/batch_w1966.cpp)
namespace n001067b8 {
#define W1966_QCOPY4(d, s) asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)" : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory")
#define W1966_QCOPY1(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct W1966Mat {
    f32 m[4][4];
    W1966Mat& operator=(const W1966Mat& o) { if (this != &o) W1966_QCOPY4(this, &o); return *this; }
} __attribute__((aligned(16)));
struct W1966Vec {
    f32 v[4];
    W1966Vec& operator=(const W1966Vec& o) { if (this != &o) W1966_QCOPY1(this, &o); return *this; }
} __attribute__((aligned(16)));
struct W1966A {
    W1966Mat m0;
    f32 f40;
    s32 i44, i48;
    W1966I3 t4c;
    W1966Pair p58;
    void* p60;
    f32 f64, f68, f6c, f70, f74, f78;
    W1966Mat m80;
    W1966Mat mc0;
};
struct W1966B {
    W1966Pad e0;
    W1966Mat m10;
    W1966Vec v50, v60, v70;
    f32 f80;
};
extern W1966A kn_projection_multi[2] asm("kn_projection_multi");
extern W1966B kn_camera_multi[2] asm("kn_camera_multi");
extern W1966A kn_projection_saved[2] asm("kn_projection_saved");
extern W1966B kn_camera_saved[2] asm("kn_camera_saved");
// Restores both cameras and projections from the saved copy.
void kn__restoreCameraState(void) asm("kn__restoreCameraState");
void kn__restoreCameraState(void) {
    s32 i;
    for (i = 0; i < 2; i++) {
        kn_projection_multi[i] = kn_projection_saved[i];
        kn_camera_multi[i] = kn_camera_saved[i];
    }
}
#undef W1966_QCOPY4
#undef W1966_QCOPY1
}  // namespace n001067b8

// ---- 00106998 kn::setCameraMulti
namespace kn {
void setCameraMulti(bool value) { *(u8*)&kn_camera_multi_view = (u8)((u32)value & 0xffu); }
}  // namespace kn

// ---- 001069a8 (from src/anon/tiny.cpp)
namespace n001069a8 {
u32 kn__getCameraMulti(u32 a0, u32 a1, u32 a2, u32 a3) asm("kn__getCameraMulti");
u32 kn__getCameraMulti(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)D_0033cc44_def;
}
}  // namespace n001069a8

// ---- 001069b8 (from src/anon/probe.cpp)
namespace n001069b8 {
extern u32 kn_camera_number asm("kn_camera_number");
extern u32 kn_camera_number_prev asm("kn_camera_number_prev");
void kn__pushCameraNumber(u32 v) asm("kn__pushCameraNumber");
void kn__pushCameraNumber(u32 v) {
    kn_camera_number_prev = kn_camera_number;
    kn_camera_number = v;
}
}  // namespace n001069b8

// ---- 001069d0 (gap: restores the previous camera number)
namespace n001069d0 {
extern u32 kn_camera_number asm("kn_camera_number");
extern u32 kn_camera_number_prev asm("kn_camera_number_prev");
void func_001069d0(void) asm("func_001069d0");
void func_001069d0(void) { kn_camera_number = kn_camera_number_prev; }
}  // namespace n001069d0

// ---- 001069e8 (from src/anon/tiny.cpp)
namespace n001069e8 {
u32 func_001069e8(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_001069e8");
u32 func_001069e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)D_0033cc38_def;
}
}  // namespace n001069e8

// ---- 001069f8 kn::setCameraNumber
namespace kn {
void setCameraNumber(s32 value) {
    D_0033cc40_def = value;
}
}  // namespace kn

// ---- 00106a08 (from src/anon/tiny.cpp)
namespace n00106a08 {
u32 kn__getCameraIndex(u32 a0, u32 a1, u32 a2, u32 a3) asm("kn__getCameraIndex");
u32 kn__getCameraIndex(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)D_0033cc40_def;
}
}  // namespace n00106a08

// ---- 00106a18 (from src/anon/batch_w33.cpp)
namespace n00106a18 {
struct Buf256 { u8 b[256]; };
extern Buf256 kn_projection_multi[] asm("kn_projection_multi");
extern Buf256 kn_projection_single[] asm("kn_projection_single");
extern s32 kn_camera_index asm("kn_camera_index");
extern u8 kn_camera_multi_view asm("kn_camera_multi_view");
void* kn__getProjection(u8 a) asm("kn__getProjection");
void* kn__getProjection(u8 a) {
    if (a || kn_camera_multi_view) return &kn_projection_multi[kn_camera_index];
    return &kn_projection_single[kn_camera_index];
}
}  // namespace n00106a18

// ---- 00106a60 (from src/anon/batch_w58.cpp)
namespace n00106a60 {
extern u8 kn_camera_multi_view asm("kn_camera_multi_view");
extern s32 kn_camera_index asm("kn_camera_index");
struct E144 { u8 pad[144]; };
extern E144 kn_camera_multi[] asm("kn_camera_multi");
extern E144 kn_camera_single[] asm("kn_camera_single");
E144* kn__getCamera(u8 a) asm("kn__getCamera");
E144* kn__getCamera(u8 a) {
    if (a || kn_camera_multi_view) return &kn_camera_multi[kn_camera_index];
    return &kn_camera_single[kn_camera_index];
}
}  // namespace n00106a60

// ---- 00106ab0 (gap: Projection C2 constructor, empty)
namespace n00106ab0 {
void func_00106ab0(void) asm("func_00106ab0");
void func_00106ab0(void) {}
}  // namespace n00106ab0

// ---- 00106ab8 (from src/anon/tiny.cpp)
namespace n00106ab8 {
void kn__Projection__Projection(u32 a0, u32 a1, u32 a2, u32 a3) asm("kn__Projection__Projection");
void kn__Projection__Projection(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
}  // namespace n00106ab8

// ---- 00106ac0 / 00106ac8 kn::Projection D2/D1 (empty)
namespace kn {
Projection::~Projection() {}
}  // namespace kn

// ---- 00106ad0 dk::ViewFrustum::setMatrix
namespace dk {
u32 ViewFrustum::setMatrix(const kn::FMatrix&) { return (u32)((s32)(u32)this + (128)); }
}  // namespace dk

// ---- 00106ae0 kn::Projection::getViewClipGsMatrix
namespace kn {
u32 Projection::getViewClipGsMatrix() { return (u32)reinterpret_cast<ProjectionLayout*>(this)->viewClipGsMatrix; }
}  // namespace kn

// ---- 00106af0 (from src/anon/batch_w93.cpp)
namespace n00106af0 {
void fmatrix_set_identity(f32* m) asm("fmatrix_set_identity");
struct ProjCam {
    u8 pad0[64];
    f32 scale;
    u8 pad1[8];
    f32 aspectX;
    f32 aspectY;
    u8 pad2[24];
    f32 nearZ;
    f32 farZ;
};
// Builds a perspective projection matrix from the camera's near/far planes, scale and
// aspect ratio for a `w` x `h` screen.
void kn__Projection__makePerspective(ProjCam* c, f32* m, f32 w, f32 h) asm("kn__Projection__makePerspective");
void kn__Projection__makePerspective(ProjCam* c, f32* m, f32 w, f32 h)
{
    f32 sx = c->nearZ * w / (c->scale * c->aspectX);
    f32 sy = c->nearZ * h / (c->scale * c->aspectY);
    fmatrix_set_identity(m);
    m[0] = c->nearZ * 2.0f / (sx * 2.0f);
    m[5] = c->nearZ * 2.0f / (sy * 2.0f);
    m[10] = (c->farZ + c->nearZ) / (c->farZ - c->nearZ);
    m[14] = c->farZ * c->nearZ * -2.0f / (c->farZ - c->nearZ);
    m[11] = 1.0f;
    m[15] = 0;
}
}  // namespace n00106af0

// ---- 00106c08 (from src/anon/batch_w100.cpp)
namespace n00106c08 {
void fmatrix_set_identity(f32*) asm("fmatrix_set_identity");
void kn__Projection__makePerspective(f32*, f32*, f32, f32) asm("kn__Projection__makePerspective");
// Builds the projection matrix: makes the perspective matrix and multiplies it
// with the view matrix using VU0 inline assembly. `p` holds the projection
// parameters and result.
void kn__Projection__calcMatrix(f32* p) asm("kn__Projection__calcMatrix");
void kn__Projection__calcMatrix(f32* p) {
    f32 a[16] __attribute__((aligned(16)));
    f32 b[16] __attribute__((aligned(16)));
    f32* pb;
    fmatrix_set_identity(a);
    pb = b;
    a[0] = p[16];
    a[11] = 1.0f;
    a[5] = p[16];
    a[14] = 1.0f;
    a[10] = 0.0f;
    a[15] = 0.0f;
    fmatrix_set_identity(pb);
    b[0] = p[19];
    b[5] = p[20];
    b[10] = p[21];
    b[12] = p[22];
    b[13] = p[23];
    b[14] = p[24];
    asm volatile(
        "lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\t"
        "lqc2 $vf5, 0(%2)\n\tlqc2 $vf6, 16(%2)\n\tlqc2 $vf7, 32(%2)\n\tlqc2 $vf8, 48(%2)\n\t"
        "vmulax.xyzw ACC, $vf1, $vf5x\n\tvmadday.xyzw ACC, $vf2, $vf5y\n\tvmaddaz.xyzw ACC, $vf3, $vf5z\n\tvmaddw.xyzw $vf5, $vf4, $vf5w\n\t"
        "vmulax.xyzw ACC, $vf1, $vf6x\n\tvmadday.xyzw ACC, $vf2, $vf6y\n\tvmaddaz.xyzw ACC, $vf3, $vf6z\n\tvmaddw.xyzw $vf6, $vf4, $vf6w\n\t"
        "vmulax.xyzw ACC, $vf1, $vf7x\n\tvmadday.xyzw ACC, $vf2, $vf7y\n\tvmaddaz.xyzw ACC, $vf3, $vf7z\n\tvmaddw.xyzw $vf7, $vf4, $vf7w\n\t"
        "vmulax.xyzw ACC, $vf1, $vf8x\n\tvmadday.xyzw ACC, $vf2, $vf8y\n\tvmaddaz.xyzw ACC, $vf3, $vf8z\n\tvmaddw.xyzw $vf8, $vf4, $vf8w\n\t"
        "sqc2 $vf5, 0(%0)\n\tsqc2 $vf6, 16(%0)\n\tsqc2 $vf7, 32(%0)\n\tsqc2 $vf8, 48(%0)"
        : : "r"(p), "r"(pb), "r"(a) : "memory");
    kn__Projection__makePerspective(p, p + 32, p[29], p[30]);
    kn__Projection__makePerspective(p, p + 48, 2047.0f, 2047.0f);
}
}  // namespace n00106c08

// ---- 00106d40 (from src/anon/batch_w1782_nsa.cpp)
namespace n00106d40 {
struct P106d40 { u8 pad[0x4c]; f32 f4c, f50, f54, f58, f5c, f60, f64, f68, f6c, f70, f74, f78; };
void kn__Projection__setScreenZ(P106d40*, f32) asm("kn__Projection__setScreenZ");
void kn__Projection__calcMatrix(P106d40*) asm("kn__Projection__calcMatrix");
// Sets the projection parameters (screen size, field of view, near/far clip,
// offsets), the screen Z range, and rebuilds the projection matrix.
void kn__Projection__set(P106d40* o, f32 p0, f32 p1, f32 p2, f32 p3, f32 p4, f32 a, f32 b, f32 c, f32 p8, f32 p9, f32 p10) asm("kn__Projection__set");
void kn__Projection__set(P106d40* o, f32 p0, f32 p1, f32 p2, f32 p3, f32 p4, f32 a, f32 b, f32 c, f32 p8, f32 p9, f32 p10) {
    // Stores as `*(f32*)&o->field`: plain `o->field` stores get a struct alias set and gcc
    // schedules the stack argument loads differently (the old copy was an _nsa file).
    *(f32*)&o->f54 = c * 4000000.0f * (b - a) / (4000000.0f - c);
    *(f32*)&o->f60 = (-b * c + a * 4000000.0f) / (4000000.0f - c);
    *(f32*)&o->f4c = p1;
    *(f32*)&o->f50 = p2;
    *(f32*)&o->f58 = p3;
    *(f32*)&o->f5c = p4;
    *(f32*)&o->f64 = a;
    *(f32*)&o->f68 = b;
    *(f32*)&o->f6c = c;
    *(f32*)&o->f70 = p8;
    *(f32*)&o->f74 = p9;
    *(f32*)&o->f78 = p10;
    kn__Projection__setScreenZ(o, p0);
    kn__Projection__calcMatrix(o);
}
}  // namespace n00106d40

// ---- 00106de8 (from src/anon/batch_w98.cpp)
namespace n00106de8 {
f32 tanf(f32) asm("tanf");
f32 atanf(f32) asm("atanf");
struct Proj106 { u8 pad[64]; f32 dist; f32 fovx; f32 fovy; f32 w; f32 h; };
// Sets the projection field of view: horizontal (or vertical with `vert`) angle `fov`,
// computing the view distance and the other angle for the 512x416 screen.
void kn__Projection__setFOV(Proj106* p, s32 vert, f32 fov) asm("kn__Projection__setFOV");
void kn__Projection__setFOV(Proj106* p, s32 vert, f32 fov) {
    if (!vert) {
        f32 d = 512.0f / p->w * 0.5f / tanf(fov * 0.5f);
        p->fovx = fov;
        p->dist = d;
        p->fovy = atanf(416.0f / p->h * 0.5f / d) * 2;
    } else {
        f32 d = 416.0f / p->h * 0.5f / tanf(fov * 0.5f);
        p->dist = d;
        f32 r = atanf(512.0f / p->w * 0.5f / d) * 2;
        p->fovy = fov;
        p->fovx = r;
    }
}
}  // namespace n00106de8

// ---- 00106f30 kn::Projection::getFOV
namespace kn {
f32 Projection::getFOV(WorH a1) const {
    return (&reinterpret_cast<const ProjectionLayout*>(this)->fovX)[a1];
}
}  // namespace kn

// ---- 00106f40 (from src/anon/batch_w235.cpp)
namespace n00106f40 {
f32 tanf(f32) asm("tanf");
f32 atanf(f32) asm("atanf");
struct W235A { u8 p[76]; f32 w; f32 h; };
// Converts a horizontal field of view to a vertical one for the current screen size.
f32 kn__Projection__fovXToFovY(W235A* o, f32 x) asm("kn__Projection__fovXToFovY");
f32 kn__Projection__fovXToFovY(W235A* o, f32 x) {
    f32 a = 512.0f / o->w;
    f32 t = tanf(x * 0.5f);
    a = a * 0.5f;
    a = a / t;
    f32 b = 416.0f / o->h;
    b = b * 0.5f;
    b = b / a;
    f32 r = atanf(b);
    return r + r;
}
}  // namespace n00106f40

// ---- 00106fe8 (from src/anon/batch_w239.cpp)
namespace n00106fe8 {
f32 atanf(f32) asm("atanf");
// Sets the projection screen distance and works out the view angles from it.
void kn__Projection__setScreenZ(kn::ProjectionLayout* a, f32 x) asm("kn__Projection__setScreenZ");
void kn__Projection__setScreenZ(kn::ProjectionLayout* a, f32 x) {
    f32 k = 0.5f;
    a->screenZ = x;
    a->fovX = atanf(512.0f / a->aspectX * k / x) * 2.0f;
    a->fovY = atanf(416.0f / a->aspectY * k / x) * 2.0f;
}
}  // namespace n00106fe8

// ---- 001070a0 kn::Projection::getScreenZ
namespace kn {
f32 Projection::getScreenZ() const {
    return reinterpret_cast<const ProjectionLayout*>(this)->screenZ;
}
}  // namespace kn

// ---- 001070a8 (from src/anon/tiny_more.cpp)
namespace n001070a8 {
f32 kn__Projection__getNearZ(u32 proj,u32 a1,u32 a2,u32 a3) asm("kn__Projection__getNearZ");
f32 kn__Projection__getNearZ(u32 proj,u32 a1,u32 a2,u32 a3) { (void)a1; (void)a2; (void)a3; return ((kn::ProjectionLayout*)proj)->nearZ; }
}  // namespace n001070a8

// ---- 001070b0 (gap: returns the float at +112)
namespace n001070b0 {
f32 func_001070b0(u32 proj) asm("func_001070b0");
f32 func_001070b0(u32 proj) { return ((kn::ProjectionLayout*)proj)->farZ; }
}  // namespace n001070b0

// ---- 001070b8 (gap: Camera C2 constructor, sets the vptr)
namespace n001070b8 {
extern u32 kn_camera_vtable asm("kn_camera_vtable");
void func_001070b8(u32 camera) asm("func_001070b8");
void func_001070b8(u32 camera) { ((kn::CameraLayout*)camera)->vptr = (u32)&kn_camera_vtable; }
}  // namespace n001070b8

// ---- 001070c8 (from src/anon/tiny.cpp)
namespace n001070c8 {
extern u32 kn_camera_vtable asm("kn_camera_vtable");
void kn__Camera__Camera(u32 camera, u32 a1, u32 a2, u32 a3) asm("kn__Camera__Camera");
void kn__Camera__Camera(u32 camera, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    ((kn::CameraLayout*)camera)->vptr = (u32)&kn_camera_vtable;
}
}  // namespace n001070c8

// ---- 001070d8 / 001070e8 kn::Camera D2/D1
namespace kn {
Camera::~Camera() { reinterpret_cast<CameraLayout*>(this)->vptr = (u32)&kn_camera_vtable; }
}  // namespace kn

// ---- 001070f8 (from src/anon/tiny_auto80_harvest8_force0.cpp)
namespace n001070f8 {
u32 func_00106420(u32, u32, u32, u32, u32, u32, u32, u32) asm("func_00106420");
extern u8 kn_camera_vtable asm("kn_camera_vtable");
u32 kn__Camera__deletingDtor(u32 self, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("kn__Camera__deletingDtor");
u32 kn__Camera__deletingDtor(u32 self, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = self, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, vtable;
    vtable = (u32)&kn_camera_vtable;
    ((kn::CameraLayout*)r4)->vptr = vtable;
    return ((u32(*)())func_00106420)();
}
}  // namespace n001070f8

// ---- 00107118 (from src/anon/batch_w276.cpp)
namespace n00107118 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QV {
    f32 x, y, z, w;
    QV() {}
    QV(const QV& o) { asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory"); }
    QV& operator=(const QV& o) { if (this != &o) QCOPY(this, &o); return *this; }
    void zero() { asm volatile("vsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(this) : "memory"); }
} __attribute__((aligned(16)));
struct QM { QV r[4]; };
static inline f32 normalize(QV* v) {
    f32 len;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)" : "=f"(len) : "r"(v) : "$8", "memory");
    return len;
}
void fmatrix_set_identity(QM*) asm("fmatrix_set_identity");
static inline void vsub3(QV* d, const QV* a, const QV* b) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(a), "r"(b) : "memory");
}
static inline void cross(QV* d, const QV* a, const QV* b) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf3, $vf0, $vf0\n\tvopmula.xyz ACC, $vf1, $vf2\n\tvopmsub.xyz $vf3, $vf2, $vf1\n\tsqc2 $vf3, 0(%0)" : : "r"(d), "r"(a), "r"(b) : "memory");
}
static inline void transl(QM* m, const QV* b) {
    asm volatile("lqc2 $vf1, 48(%0)\n\tlqc2 $vf2, 0(%1)\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 48(%0)" : : "r"(m), "r"(b) : "memory");
}
static inline void invortho(QM* m) {
    asm volatile("lq $8, 0(%0)\n\tlq $9, 16(%0)\n\tlq $10, 32(%0)\n\tqmfc2 $11, $vf0\n\tlqc2 $vf4, 48(%0)\n\tpextlw $12, $9, $8\n\tpextuw $13, $9, $8\n\tpextlw $14, $11, $10\n\tpextuw $15, $11, $10\n\tpcpyld $8, $14, $12\n\tpcpyud $9, $12, $14\n\tpcpyld $10, $15, $13\n\tqmtc2 $8, $vf1\n\tqmtc2 $9, $vf2\n\tqmtc2 $10, $vf3\n\tvmulax.xyz ACC, $vf1, $vf4x\n\tvmadday.xyz ACC, $vf2, $vf4y\n\tvmaddz.xyz $vf4, $vf3, $vf4z\n\tvsub.xyz $vf4, $vf0, $vf4\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsqc2 $vf4, 48(%0)" : : "r"(m) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}
struct Cam { u8 pad[16]; QM m; QV eye; QV at; QV up; f32 roll; };
void fmatrix_set_identity(QM*) asm("fmatrix_set_identity");
void func_0011b768(QM*, f32) asm("func_0011b768");
// Builds the camera view matrix from eye, look-at and up vectors, applies the roll, and
// inverts it into a world-to-view matrix.
void kn__Camera__calcViewMatrix(Cam* c) asm("kn__Camera__calcViewMatrix");
void kn__Camera__calcViewMatrix(Cam* c) {
    QM* m = &c->m;
    fmatrix_set_identity(m);
    vsub3(&m->r[2], &c->at, &c->eye);
    normalize(&m->r[2]);
    cross(&m->r[0], &m->r[2], &c->up);
    normalize(&m->r[0]);
    cross(&m->r[1], &m->r[2], &m->r[0]);
    transl(m, &c->eye);
    invortho(m);
    func_0011b768(m, c->roll);
}
#undef QCOPY
}  // namespace n00107118

// ---- 00107288 (gap: sets position, reference and up vector from three vectors)
namespace n00107288 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
// Sets a camera's position, look target and a third vector.
void func_00107288(kn::CameraLayout* p, u8* a, u8* b, u8* c) asm("func_00107288");
void func_00107288(kn::CameraLayout* p, u8* a, u8* b, u8* c) {
    u8* d = (u8*)&p->positionX;
    if (d != a) QCOPY(d, a);
    d = (u8*)&p->referenceX;
    if (d != b) QCOPY(d, b);
    u8* e = (u8*)&p->upX;
    if (e != c) QCOPY(e, c);
}
#undef QCOPY
}  // namespace n00107288

// ---- 001072d0 (from src/anon/batch_w8.cpp)
namespace n001072d0 {
// Camera: sets the camera position and look-at point from two vectors.
void kn__Camera__lookAt_2(kn::CameraLayout* c, u8* a, u8* b) asm("kn__Camera__lookAt_2");
void kn__Camera__lookAt_2(kn::CameraLayout* c, u8* a, u8* b) {
    u8* d = (u8*)&c->positionX;
    if (d != a) {
        asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(a) : "$8", "memory");
    }
    u8* p = (u8*)&c->referenceX;
    if (p != b) {
        asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(p), "r"(b) : "$8", "memory");
    }
}
}  // namespace n001072d0

// ---- 00107300 (from src/anon/batch_w9.cpp)
namespace n00107300 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
// Sets a camera's position, look-at point and roll.
void kn__Camera__lookAtRoll(kn::CameraLayout* p, u8* a, u8* b, f32 f) asm("kn__Camera__lookAtRoll");
void kn__Camera__lookAtRoll(kn::CameraLayout* p, u8* a, u8* b, f32 f) {
    u8* d = (u8*)&p->positionX;
    if (d != a) QCOPY(d, a);
    d = (u8*)&p->referenceX;
    if (d != b) QCOPY(d, b);
    p->roll = f;
}
#undef QCOPY
}  // namespace n00107300

// ---- 00107330..00107360 kn::Camera setters
namespace kn {
void Camera::setPosition(f32 x, f32 y, f32 z) {
    CameraLayout* c = reinterpret_cast<CameraLayout*>(this);
    c->positionX = x;
    c->positionY = y;
    c->positionZ = z;
}
void Camera::setReference(f32 x, f32 y, f32 z) {
    CameraLayout* c = reinterpret_cast<CameraLayout*>(this);
    c->referenceX = x;
    c->referenceY = y;
    c->referenceZ = z;
}
void Camera::setUpVector(f32 x, f32 y, f32 z) {
    CameraLayout* c = reinterpret_cast<CameraLayout*>(this);
    c->upX = x;
    c->upY = y;
    c->upZ = z;
}
void Camera::setRoll(f32 roll) { reinterpret_cast<CameraLayout*>(this)->roll = roll; }
}  // namespace kn

// ---- 00107368 (from src/anon/batch_w4.cpp)
namespace n00107368 {
// Gets the camera position.
void kn__Camera__getPosition(kn::CameraLayout* p, void* dst) asm("kn__Camera__getPosition");
void kn__Camera__getPosition(kn::CameraLayout* p, void* dst) {
    void* src = &p->positionX;
    if (dst != src) {
        asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(dst), "r"(src) : "$8", "memory");
    }
}
}  // namespace n00107368

// ---- 00107388 (from src/anon/batch_w85.cpp)
namespace n00107388 {
static inline void vu_scale_to(void* d, const void* s, f32 k) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(d), "r"(s), "f"(k) : "$8", "memory");
}
static inline void vu_mulmv(void* out, const void* m, const void* v) {
    asm volatile("lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\t"
                 "vmulax.xyzw ACC, $vf1, $vf5x\n\tvmadday.xyzw ACC, $vf2, $vf5y\n\tvmaddaz.xyzw ACC, $vf3, $vf5z\n\tvmaddw.xyzw $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)"
                 : : "r"(out), "r"(m), "r"(v) : "memory");
}
static inline void vu_mcopy(f32 (*d)[4], const u8* s) {
    asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                 : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory");
}
static inline void vu_qcopy(f32* d, const f32* s) {
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
}
static inline void vu_unit(f32* d) {
    asm volatile("sqc2 $vf0, 0(%0)" : : "r"(d) : "memory");
}
static inline void vu_minv(f32 (*d)[4], f32 (*s)[4]) {
    asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tqmfc2 $11, $vf0\n\tlqc2 $vf4, 48(%1)\n\t"
                 "pextlw $12, $9, $8\n\tpextuw $13, $9, $8\n\tpextlw $14, $11, $10\n\tpextuw $15, $11, $10\n\t"
                 "pcpyld $8, $14, $12\n\tpcpyud $9, $12, $14\n\tpcpyld $10, $15, $13\n\t"
                 "qmtc2 $8, $vf1\n\tqmtc2 $9, $vf2\n\tqmtc2 $10, $vf3\n\t"
                 "vmulax.xyz ACC, $vf1, $vf4x\n\tvmadday.xyz ACC, $vf2, $vf4y\n\tvmaddz.xyz $vf4, $vf3, $vf4z\n\tvsub.xyz $vf4, $vf0, $vf4\n\t"
                 "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsqc2 $vf4, 48(%0)"
                 : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}
// Gets the camera eye position by inverting its view matrix.
f32* kn__Camera__getEyeFromMatrix(f32* out, kn::CameraLayout* o) asm("kn__Camera__getEyeFromMatrix");
f32* kn__Camera__getEyeFromMatrix(f32* out, kn::CameraLayout* o) {
    f32 m[4][4] __attribute__((aligned(16)));
    f32 t[4] __attribute__((aligned(16)));
    f32 r[4] __attribute__((aligned(16)));
    f32* row3 = m[3];
    vu_mcopy(m, (const u8*)o->viewMatrix);
    vu_qcopy(t, row3);
    vu_unit(row3);
    vu_minv(m, m);
    vu_mulmv(r, m, t);
    vu_scale_to(out, r, -1.0f);
    return out;
}
}  // namespace n00107388

// ---- 00107478 (from src/anon/batch_w5.cpp)
namespace n00107478 {
// Gets the camera look-at point.
void kn__Camera__getReference(u8* src, u8* dst) asm("kn__Camera__getReference");
void kn__Camera__getReference(u8* src, u8* dst) {
    src += 0x60;
    if (dst != src) {
        asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(dst), "r"(src) : "$8", "memory");
    }
}
}  // namespace n00107478

// ---- 00107498 (gap: copies the up vector out)
namespace n00107498 {
void func_00107498(u8* src, u8* dst) asm("func_00107498");
void func_00107498(u8* src, u8* dst) {
    src += 0x70;
    if (dst != src) {
        asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(dst), "r"(src) : "$8", "memory");
    }
}
}  // namespace n00107498

// ---- 001074b8 kn::Camera::getRoll
namespace kn {
f32 Camera::getRoll() const { return reinterpret_cast<const CameraLayout*>(this)->roll; }
}  // namespace kn

// ---- 001074c0 (from src/anon/batch_w280.cpp)
namespace n001074c0 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QWord {
    union { u32 v[4]; f32 f[4]; };
    QWord() {}
    QWord(const QWord& o) { QCOPY(this, &o); }
    QWord& operator=(const QWord& o) {
        if (this != &o) QCOPY(this, &o);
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
// FIXME static fn in C++ ctx ('namespace w280_a1',)
static inline QWord Sub(const QWord& a, const QWord& b)
{
    QWord r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
                 : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
// FIXME static fn in C++ ctx ('namespace w280_a1',)
static inline QWord Add(const QWord& a, const QWord& b)
{
    QWord r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
// FIXME static fn in C++ ctx ('namespace w280_a1',)
static inline void CrossTo(QWord* r, const QWord& a, const QWord& b)
{
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf3, $vf0, $vf0\n\tvopmula.xyz ACC, $vf1, $vf2\n\tvopmsub.xyz $vf3, $vf2, $vf1\n\tsqc2 $vf3, 0(%0)"
                 : : "r"(r), "r"(&a), "r"(&b) : "memory");
}
// FIXME static fn in C++ ctx ('namespace w280_a1',)
static inline QWord MulV(const QMat& m, const QWord& v)
{
    QWord r;
    asm volatile("lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)"
                 : : "r"(&r), "r"(&m), "r"(&v) : "memory");
    return r;
}
f32 sinf(f32) asm("sinf");
f32 cosf(f32) asm("cosf");
QMat fmatrix_from_axis_angle(const QWord*) asm("fmatrix_from_axis_angle");
// Rotates the camera position around its reference (look-at) point by `ang`;
// `mode` picks the axis (around up, or around the side axis).
void kn__Camera__rotateAroundReference(kn::CameraLayout* o, s32 mode, f32 ang) asm("kn__Camera__rotateAroundReference");
void kn__Camera__rotateAroundReference(kn::CameraLayout* o, s32 mode, f32 ang)
{
    QWord* pos = (QWord*)&o->positionX;
    QWord* ctr = (QWord*)&o->referenceX;
    QWord d, ax;
    QMat m;
    QWord* pax = &ax;
    QMat* pm = &m;
    d = Sub(*pos, *ctr);
    switch (mode) {
    case 0: {
        f32 s = sinf(ang);
        f32 c = cosf(ang);
        f32 x = c * d.f[0] + s * d.f[2];
        f32 z = -s * d.f[0] + c * d.f[2];
        o->positionX = o->referenceX + x;
        o->positionZ = o->referenceZ + z;
        break;
    }
    case 1: {
        CrossTo(pax, d, *(QWord*)&o->upX);
        ax.f[3] = ang;
        *pm = fmatrix_from_axis_angle(pax);
        *pos = Add(*ctr, MulV(*pm, d));
        break;
    }
    }
}
#undef QCOPY
}  // namespace n001074c0

// ---- 00107648 (gap: moves the position along the view line by a factor, kept if not too short)
namespace n00107648 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QWord {
    f32 f[4];
    QWord() {}
    QWord& operator=(const QWord& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
static inline QWord Sub(const QWord& a, const QWord& b)
{
    QWord r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline QWord Add(const QWord& a, const QWord& b)
{
    QWord r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
                 : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline void Scale(QWord& v, f32 k)
{
    asm volatile("lqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(&v), "f"(k) : "$8", "memory");
}
static inline f32 Length(const QWord& v)
{
    f32 len;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0"
                 : "=f"(len) : "r"(&v) : "$8", "memory");
    return len;
}
// Camera: zooms by moving the camera along its view line by factor `k`.
void func_00107648(kn::CameraLayout* o, f32 k) asm("func_00107648");
void func_00107648(kn::CameraLayout* o, f32 k)
{
    QWord* pos = (QWord*)&o->positionX;
    QWord* ref = (QWord*)&o->referenceX;
    QWord d;
    d = Sub(*pos, *ref);
    Scale(d, k + 1.0f);
    if (Length(d) < 1e-5f) return;
    *pos = Add(*ref, d);
}
#undef QCOPY
}  // namespace n00107648

// ---- 00107700 (from src/anon/batch_wcx2.cpp)
namespace n00107700 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct V86 {
    f32 x, y, z, w;
    V86() {}
    V86& operator=(const V86& o) { if (this != &o) QCOPY(this, &o); return *this; }
} __attribute__((aligned(16)));
static inline V86 Sub86(const V86& a, const V86& b)
{
    V86 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1,0(%1)\n\tlqc2 $vf2,0(%2)\n\tvsub.wxyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,0(%0)\n\t.set reorder"
                 : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline void Norm86(V86& v)
{
    asm volatile("lqc2 $vf1,0(%0)\n\tvmul.xyz $vf2,$vf1,$vf1\n\tvaddy.x $vf2,$vf2,$vf2y\n\tvaddz.x $vf2,$vf2,$vf2z\n\t"
                 "vsqrt Q,$vf2x\n\tvwaitq\n\tcfc2.ni $8,$vi22\n\tvaddq.x $vf2,$vf0,Q\n\tmtc1 $8,$f0\n\tvnop\n\t"
                 "vdiv Q,$vf0w,$vf2x\n\tvwaitq\n\tvmulq.xyz $vf1,$vf1,Q\n\tsqc2 $vf1,0(%0)"
                 : : "r"(&v) : "$8", "$f0", "memory");
}
static inline void Cross86(V86& r, const V86& a, const V86& b)
{
    asm volatile("lqc2 $vf1,0(%1)\n\tlqc2 $vf2,0(%2)\n\tvsub.wxyz $vf3,$vf0,$vf0\n\t"
                 "vopmula.xyz ACC,$vf1,$vf2\n\tvopmsub.xyz $vf3,$vf2,$vf1\n\tsqc2 $vf3,0(%0)"
                 : : "r"(&r), "r"(&a), "r"(&b) : "memory");
}
static inline void AddTo86(V86& a, const V86& b)
{
    asm volatile("lqc2 $vf1,0(%0)\n\tlqc2 $vf2,0(%1)\n\tvadd.wxyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,0(%0)"
                 : : "r"(&a), "r"(&b) : "memory");
}
struct Cam86 { u8 pad[80]; V86 eye; V86 at; V86 up; };
// Pans the camera: moves both the eye and the look-at point sideways by `dx` and up by
// `dy` in the camera's own axes.
void kn__Camera__pan(Cam86* c, f32 dx, f32 dy) asm("kn__Camera__pan");
void kn__Camera__pan(Cam86* c, f32 dx, f32 dy)
{
    V86 side, up, fwd;
    fwd = Sub86(c->eye, c->at);
    Norm86(fwd);
    up = c->up;
    Norm86(up);
    Cross86(side, up, fwd);
    Norm86(side);
    Cross86(up, fwd, side);
    fwd.x = side.x * dx + up.x * dy;
    fwd.y = side.y * dx + up.y * dy;
    fwd.z = side.z * dx + up.z * dy;
    AddTo86(c->eye, fwd);
    AddTo86(c->at, fwd);
}
#undef QCOPY
}  // namespace n00107700

// ---- 00107888 (from src/anon/batch_w2399.cpp)
namespace n00107888 {
#define W2399_QCOPY4(d, s) asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)" : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory")
#define W2399_QCOPY1(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct W2399Mat {
    f32 m[4][4];
    W2399Mat& operator=(const W2399Mat& o) { if (this != &o) W2399_QCOPY4(this, &o); return *this; }
} __attribute__((aligned(16)));
struct W2399Vec {
    f32 v[4];
    W2399Vec& operator=(const W2399Vec& o) { if (this != &o) W2399_QCOPY1(this, &o); return *this; }
} __attribute__((aligned(16)));
struct W2399Pad {
    u8 b[16];
    W2399Pad& operator=(const W2399Pad&) { return *this; }
} __attribute__((aligned(16)));
struct W2399I3 { s32 a, b, c; };
struct W2399Pair { void* a; void* b; } __attribute__((aligned(8)));
struct W2399A {
    W2399Mat m0;
    f32 f40;
    s32 i44, i48;
    W2399I3 t4c;
    W2399Pair p58;
    void* p60;
    f32 f64, f68, f6c, f70, f74, f78;
    W2399Mat m80;
    W2399Mat mc0;
};
struct W2399B {
    W2399Pad e0;
    W2399Mat m10;
    W2399Vec v50, v60, v70;
    f32 f80;
};
extern W2399A kn_projection_multi[2] asm("kn_projection_multi");
extern W2399B kn_camera_multi[2] asm("kn_camera_multi");
extern W2399A kn_projection_single[2] asm("kn_projection_single");
extern W2399B kn_camera_single[2] asm("kn_camera_single");
extern s32 kn_camera_index asm("kn_camera_index");
void kn__Projection__calcMatrix(W2399A*) asm("kn__Projection__calcMatrix");
void kn__Camera__calcViewMatrix(W2399B*) asm("kn__Camera__calcViewMatrix");
// Camera task: copies the camera and projection to the single view copies and works out the matrices.
void kn__camera_task(void) asm("kn__camera_task");
void kn__camera_task(void)
{
    kn_projection_single[kn_camera_index] = kn_projection_multi[kn_camera_index];
    kn_camera_single[kn_camera_index] = kn_camera_multi[kn_camera_index];
    kn__Projection__calcMatrix(&kn_projection_multi[kn_camera_index]);
    kn__Camera__calcViewMatrix(&kn_camera_multi[kn_camera_index]);
}
#undef W2399_QCOPY4
#undef W2399_QCOPY1
}  // namespace n00107888

// ---- 00107a90 (from src/anon/batch_wcx2.cpp)
namespace n00107a90 {
extern u8 kn_projection_multi[] asm("kn_projection_multi");
extern u8 kn_camera_multi[] asm("kn_camera_multi");
void func_00106998(s32) asm("func_00106998");
void kn__pushCameraNumber(s32) asm("kn__pushCameraNumber");
void func_001069f8(s32) asm("func_001069f8");
void kn__Projection__set(void*, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32) asm("kn__Projection__set");
void kn__Projection__setFOV(void*, s32, f32) asm("kn__Projection__setFOV");
void func_00107330(void*, f32, f32, f32) asm("func_00107330");
void func_00107340(void*, f32, f32, f32) asm("func_00107340");
void func_00107350(void*, f32, f32, f32) asm("func_00107350");
void func_00107360(void*, f32) asm("func_00107360");
// Gummi battle camera set-up: sets two projections and two cameras with fixed eye, look-
// at, up vectors and roll, and FOV 1.5.
void gb__PLAYER_CAMERA__exec(void) asm("gb__PLAYER_CAMERA__exec");
void gb__PLAYER_CAMERA__exec(void) {
    func_00106998(0);
    kn__pushCameraNumber(0);
    func_001069f8(0);
    kn__Projection__set(kn_projection_multi, 512.0f, 0.7999999523162842f, 0.8666666150093079f, 2048.0f, 2048.0f, 1.0f, 16770000.0f, 1.0f, 4000000.0f, 256.0f, 208.0f);
    kn__Projection__set(kn_projection_multi + 256, 512.0f, 0.7999999523162842f, 0.8666666150093079f, 2048.0f, 2048.0f, 1.0f, 16770000.0f, 1.0f, 4000000.0f, 256.0f, 208.0f);
    func_00107330(kn_camera_multi, 0.0f, -600.0f, -10000.0f);
    func_00107340(kn_camera_multi, 1000.0f, -1000.0f, 0.0f);
    func_00107350(kn_camera_multi, 0.0f, -1.0f, 0.0f);
    func_00107360(kn_camera_multi, 0.0f);
    func_00107330(kn_camera_multi + 144, 0.0f, -600.0f, -10000.0f);
    func_00107340(kn_camera_multi + 144, 1000.0f, -1000.0f, 0.0f);
    func_00107350(kn_camera_multi + 144, 0.0f, -1.0f, 0.0f);
    func_00107360(kn_camera_multi + 144, 0.0f);
    kn__Projection__setFOV(kn_projection_multi, 0, 1.5f);
    kn__Projection__setFOV(kn_projection_multi + 256, 0, 1.5f);
}
void func_00106998(s32) asm("func_00106998");
}  // namespace n00107a90

// ---- 00107d20 (from src/anon/batch_wcx2.cpp)
namespace n00107d20 {
struct W1633Big { u8 pad[256]; };
struct W1633Virt { void (**vtbl)(W1633Virt*); u8 pad[140]; };
extern W1633Big w1633_003a7b70[2] asm("kn_projection_multi");
extern W1633Big w1633_003a7d70[2] asm("kn_projection_single");
extern W1633Virt w1633_003a7f70[2] asm("kn_camera_multi");
extern W1633Virt w1633_003a8090[2] asm("kn_camera_single");
extern W1633Big w1633_003a81b0[2] asm("kn_projection_saved");
extern W1633Virt w1633_003a83b0[2] asm("kn_camera_saved");
void w1633_00106ab8(W1633Big*) asm("kn__Projection__Projection");
void w1633_00106ac8(W1633Big*) asm("func_00106ac8");
void w1633_001070c8(W1633Virt*) asm("kn__Camera__Camera");
// Compiler-style static initialiser/destructor for the camera module: when
// `init` is set and `prio` is 0xffff it sets up the static camera objects,
// otherwise it tears them down.
void camera_static_init_destruct(int init, int prio) asm("camera_static_init_destruct");
void camera_static_init_destruct(int init, int prio) {
    if (prio == 0xffff && init == 1) {
        w1633_00106ab8(&w1633_003a7b70[0]);
        w1633_00106ab8(&w1633_003a7b70[1]);
    }
    if (prio == 0xffff && init == 1) {
        w1633_00106ab8(&w1633_003a7d70[0]);
        w1633_00106ab8(&w1633_003a7d70[1]);
    }
    if (prio == 0xffff && init == 1) {
        w1633_001070c8(&w1633_003a7f70[0]);
        w1633_001070c8(&w1633_003a7f70[1]);
    }
    if (prio == 0xffff && init == 1) {
        w1633_001070c8(&w1633_003a8090[0]);
        w1633_001070c8(&w1633_003a8090[1]);
    }
    if (prio == 0xffff && init == 1) {
        w1633_00106ab8(&w1633_003a81b0[0]);
        w1633_00106ab8(&w1633_003a81b0[1]);
    }
    if (prio == 0xffff && init == 1) {
        w1633_001070c8(&w1633_003a83b0[0]);
        w1633_001070c8(&w1633_003a83b0[1]);
    }
    if (prio == 0xffff && init == 0) {
        u32 t = (u32)w1633_003a83b0;
        if (t != 0) {
            W1633Virt* p = (W1633Virt*)t + 2;
            W1633Virt* base = (W1633Virt*)t;
        loop_D_003a83b0:
            if (p == base) goto done_D_003a83b0;
            --p;
            p->vtbl[0](p);
            goto loop_D_003a83b0;
        done_D_003a83b0:;
        }
    }
    if (prio == 0xffff && init == 0) {
        u32 t = (u32)w1633_003a81b0;
        if (t != 0) {
            W1633Big* p = (W1633Big*)t + 2;
            W1633Big* base = (W1633Big*)t;
        loop_D_003a81b0:
            if (p == base) goto done_D_003a81b0;
            --p;
            w1633_00106ac8(p);
            goto loop_D_003a81b0;
        done_D_003a81b0:;
        }
    }
    if (prio == 0xffff && init == 0) {
        u32 t = (u32)w1633_003a8090;
        if (t != 0) {
            W1633Virt* p = (W1633Virt*)t + 2;
            W1633Virt* base = (W1633Virt*)t;
        loop_D_003a8090:
            if (p == base) goto done_D_003a8090;
            --p;
            p->vtbl[0](p);
            goto loop_D_003a8090;
        done_D_003a8090:;
        }
    }
    if (prio == 0xffff && init == 0) {
        u32 t = (u32)w1633_003a7f70;
        if (t != 0) {
            W1633Virt* p = (W1633Virt*)t + 2;
            W1633Virt* base = (W1633Virt*)t;
        loop_D_003a7f70:
            if (p == base) goto done_D_003a7f70;
            --p;
            p->vtbl[0](p);
            goto loop_D_003a7f70;
        done_D_003a7f70:;
        }
    }
    if (prio == 0xffff && init == 0) {
        u32 t = (u32)w1633_003a7d70;
        if (t != 0) {
            W1633Big* p = (W1633Big*)t + 2;
            W1633Big* base = (W1633Big*)t;
        loop_D_003a7d70:
            if (p == base) goto done_D_003a7d70;
            --p;
            w1633_00106ac8(p);
            goto loop_D_003a7d70;
        done_D_003a7d70:;
        }
    }
    if (prio == 0xffff && init == 0) {
        u32 t = (u32)w1633_003a7b70;
        if (t != 0) {
            W1633Big* p = (W1633Big*)t + 2;
            W1633Big* base = (W1633Big*)t;
        loop_D_003a7b70:
            if (p == base) goto done_D_003a7b70;
            --p;
            w1633_00106ac8(p);
            goto loop_D_003a7b70;
        done_D_003a7b70:;
        }
    }
}
}  // namespace n00107d20

// ---- 00108028 (from src/anon/tiny.cpp)
namespace n00108028 {
void camera_static_init_destruct(s32, s32) asm("camera_static_init_destruct");
void camera_global_ctors(BD_VALUE* bd) asm("camera_global_ctors");
void camera_global_ctors(BD_VALUE* bd) { camera_static_init_destruct(1, 0xffff); }
}  // namespace n00108028

// ---- 00108048 (gap: _GLOBAL__D_ stub, runs the destructors)
namespace n00108048 {
void camera_static_init_destruct(s32, s32) asm("camera_static_init_destruct");
void func_00108048(void) asm("func_00108048");
void func_00108048(void) { camera_static_init_destruct(0, 0xffff); }
}  // namespace n00108048
