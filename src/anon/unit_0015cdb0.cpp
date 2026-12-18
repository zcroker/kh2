/*
 * System overview: Dk::EventCamera (0x15cdb0-0x15d440): event camera state with spring-smoothed
 *   position, target and angles.
 * Classes: dk::EventCamera (4).
 * Functions: dk::EventCamera::start, dk::EventCamera::end, dk::EventCamera::lookAt,
 *   dk::EventCamera::resetEventInterpolation, eventcamera_get_saved_fov,
 *   eventcamera_get_saved_position, eventcamera_get_saved_reference, eventcamera_get_saved_roll,
 *   eventcamera_init_interpolation, eventcamera_interpolate_eye_target and 3 more.
 * Uses: dk::ObjCamera, kn::Camera, kn, kn::Projection, vec_spring_damper_step.
 */
#include "../common/types.h"

// dk::EventCamera (0x15cdb0-0x15d440): event camera state with spring-smoothed position,
// target and angles.

struct FVec {
    f32 x, y, z, w;
    FVec() {}
    ~FVec() {}
    FVec(const FVec& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    FVec& operator=(const FVec& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));

u8 D_0034af38 = 0;  // event camera active

static FVec D_004f3760;  // position (smoothed)
static FVec D_004f3770;  // target (smoothed)
static FVec D_004f3780;  // target goal
static FVec D_004f3790;  // target velocity
static FVec D_004f37a0;  // position goal
static FVec D_004f37b0;  // position velocity
static FVec D_004f37c0;  // angles (smoothed)
static FVec D_004f37d0;  // angle goal
static FVec D_004f37e0;  // angle velocity
static FVec D_004f37f0;  // saved target
static FVec D_004f3800;  // saved position
static f32 D_004f3810 __attribute__((aligned(4)));
static f32 D_004f3814 __attribute__((aligned(4)));

extern "C" {
void kn__pushCameraNumber(u32);  // swap_global_word
void dk__ObjCamera__cancelSubjective(f32);
void dk__ObjCamera__calcDefaultView(void*, void*);
void* kn__getCamera(s32);  // buffer_get_by_index
void* kn__getProjection(s32);  // buffer_get_256
void kn__Camera__getPosition(void*, void*);  // vec_copy_at80_if_diff
void kn__Camera__getReference(void*, void*);  // vec_copy_at96_if_diff
f32 func_001074b8(void*);
f32 func_00106f30(void*, s32);
FVec* func_00140df0(void);  // dk::ObjCamera::getInstance
FVec vec_spring_damper_step(FVec, FVec, FVec, f32, f32, f32, f32);  // spring step
s32 func_001069e8(void);
f32 func_0017ce10(f32);
void dk__ObjCamera__collision_2(u8*, u8*, u8*, u8, s32);
void kn__Camera__lookAtRoll(void*, u8*, u8*, f32);  // copy_blocks_and_store_float
void kn__Projection__setFOV(void*, u8*, f32);

void dk__EventCamera__resetEventInterpolation(void);
void eventcamera_init_interpolation(void);
}

namespace dk {
struct EventCamera {
    static void start();
};

void EventCamera::start() {
    dk__EventCamera__resetEventInterpolation();
    dk__ObjCamera__cancelSubjective(0.0f);
    kn__pushCameraNumber(1);
    eventcamera_init_interpolation();
}
}  // namespace dk

extern "C" {

void dk__EventCamera__end(u8 a) {
    u8 b[16];
    u8 c[16];
    kn__pushCameraNumber(0);
    dk__ObjCamera__calcDefaultView(c, b);
    if (a == 1) {
        D_0034af38 = a;
        void* v = kn__getCamera(1);
        kn__Camera__getPosition(v, &D_004f3800);
        kn__Camera__getReference(v, &D_004f37f0);
        D_004f3814 = func_001074b8(v);
        D_004f3810 = func_00106f30(kn__getProjection(1), 0);
    }
}

u8 eventcamera_is_interpolating(void) { return D_0034af38; }
void dk__EventCamera__resetEventInterpolation(void) { D_0034af38 = 0; }
FVec eventcamera_get_saved_position(void) { return D_004f3800; }
FVec eventcamera_get_saved_reference(void) { return D_004f37f0; }
f32 eventcamera_get_saved_fov(void) { return D_004f3810; }
f32 eventcamera_get_saved_roll(void) { return D_004f3814; }

void eventcamera_init_interpolation(void) {
    FVec* v = func_00140df0();
    D_004f37b0 = D_004f37a0 = D_004f3760 = v[0];
    D_004f3790 = D_004f3780 = D_004f3770 = v[1];
    D_004f37e0 = D_004f37d0 = D_004f37c0 = v[2];
}

void eventcamera_sync_interpolation(void) {
    D_004f37b0 = D_004f37a0;
    D_004f3790 = D_004f3780;
    D_004f37e0 = D_004f37d0;
}

static inline void Spring(FVec& cur, FVec& goal, FVec& vel, f32 dt) { cur = vec_spring_damper_step(cur, goal, vel, dt, 2.5f, 0.5f, 1.0f); }

void eventcamera_interpolate_eye_target(FVec* a, FVec* b) {
    D_004f37a0 = *b;
    D_004f3780 = *a;
    D_004f3760 = vec_spring_damper_step(D_004f3760, D_004f37a0, D_004f37b0, 0.099999994f, 2.5f, 0.5f, 1.0f);
    *b = D_004f3760;
    Spring(D_004f3770, D_004f3780, D_004f3790, 0.07f);
    *a = D_004f3770;
}

void eventcamera_interpolate_xy(f32* a, f32* b) {
    D_004f37d0.x = *a;
    D_004f37d0.y = *b;
    D_004f37c0 = vec_spring_damper_step(D_004f37c0, D_004f37d0, D_004f37e0, 0.07f, 2.5f, 0.5f, 0.001f);
    *a = D_004f37c0.x;
    *b = D_004f37c0.y;
}

// Camera mode 1 update: fix the radian, smooth if asked, then apply to the camera.
void dk__EventCamera__lookAt(u8* a0, u8* a1, u8* a2, u8 a3, u8 a4, u8 a5, f32 f0, f32 f1) {
    s32 m = func_001069e8();
    void* c;
    if (m != 1) return;
    eventcamera_sync_interpolation();
    f0 = func_0017ce10(f0);
    c = kn__getCamera(1);
    if (a3 == m) dk__ObjCamera__collision_2(a0, a1, a0, a4, 0);
    if (a5 == m) {
        eventcamera_interpolate_eye_target((FVec*)a0, (FVec*)a1);
        eventcamera_interpolate_xy(&f1, &f0);
    }
    kn__Camera__lookAtRoll(c, a0, a1, f0);
    kn__Projection__setFOV(kn__getProjection(1), a2, f1);
}

}
