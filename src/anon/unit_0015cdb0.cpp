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

static FVec dk_event_camera_pos;  // position (smoothed)
static FVec dk_event_camera_target;  // target (smoothed)
static FVec dk_event_camera_target_goal;  // target goal
static FVec dk_event_camera_target_vel;  // target velocity
static FVec dk_event_camera_pos_goal;  // position goal
static FVec dk_event_camera_pos_vel;  // position velocity
static FVec dk_event_camera_angles;  // angles (smoothed)
static FVec dk_event_camera_angle_goal;  // angle goal
static FVec dk_event_camera_angle_vel;  // angle velocity
static FVec dk_event_camera_saved_target;  // saved target
static FVec dk_event_camera_saved_pos;  // saved position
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

// Event camera start: resets the smoothing, leaves first person view and switches to camera 1.
void EventCamera::start() {
    dk__EventCamera__resetEventInterpolation();
    dk__ObjCamera__cancelSubjective(0.0f);
    kn__pushCameraNumber(1);
    eventcamera_init_interpolation();
}
}  // namespace dk

extern "C" {

// Ends the event camera: switches back to the game camera, optionally saving the event
// camera position, target and projection.
void dk__EventCamera__end(u8 a) {
    u8 b[16];
    u8 c[16];
    kn__pushCameraNumber(0);
    dk__ObjCamera__calcDefaultView(c, b);
    if (a == 1) {
        D_0034af38 = a;
        void* v = kn__getCamera(1);
        kn__Camera__getPosition(v, &dk_event_camera_saved_pos);
        kn__Camera__getReference(v, &dk_event_camera_saved_target);
        D_004f3814 = func_001074b8(v);
        D_004f3810 = func_00106f30(kn__getProjection(1), 0);
    }
}

u8 eventcamera_is_interpolating(void) { return D_0034af38; }
void dk__EventCamera__resetEventInterpolation(void) { D_0034af38 = 0; }
FVec eventcamera_get_saved_position(void) { return dk_event_camera_saved_pos; }
FVec eventcamera_get_saved_reference(void) { return dk_event_camera_saved_target; }
f32 eventcamera_get_saved_fov(void) { return D_004f3810; }
f32 eventcamera_get_saved_roll(void) { return D_004f3814; }

// Starts the event camera's smoothing from the current game camera: position, target and angle all begin at rest
// there.
void eventcamera_init_interpolation(void) {
    FVec* v = func_00140df0();
    dk_event_camera_pos_vel = dk_event_camera_pos_goal = dk_event_camera_pos = v[0];
    dk_event_camera_target_vel = dk_event_camera_target_goal = dk_event_camera_target = v[1];
    dk_event_camera_angle_vel = dk_event_camera_angle_goal = dk_event_camera_angles = v[2];
}

// Event camera: makes the smoothing catch up to the goals.
void eventcamera_sync_interpolation(void) {
    dk_event_camera_pos_vel = dk_event_camera_pos_goal;
    dk_event_camera_target_vel = dk_event_camera_target_goal;
    dk_event_camera_angle_vel = dk_event_camera_angle_goal;
}

static inline void Spring(FVec& cur, FVec& goal, FVec& vel, f32 dt) { cur = vec_spring_damper_step(cur, goal, vel, dt, 2.5f, 0.5f, 1.0f); }

// Moves the event camera eye and target towards their goals with a spring smoothing step.
void eventcamera_interpolate_eye_target(FVec* a, FVec* b) {
    dk_event_camera_pos_goal = *b;
    dk_event_camera_target_goal = *a;
    dk_event_camera_pos = vec_spring_damper_step(dk_event_camera_pos, dk_event_camera_pos_goal, dk_event_camera_pos_vel, 0.099999994f, 2.5f, 0.5f, 1.0f);
    *b = dk_event_camera_pos;
    Spring(dk_event_camera_target, dk_event_camera_target_goal, dk_event_camera_target_vel, 0.07f);
    *a = dk_event_camera_target;
}

// Moves the event camera angles towards their goals with a spring smoothing step.
void eventcamera_interpolate_xy(f32* a, f32* b) {
    dk_event_camera_angle_goal.x = *a;
    dk_event_camera_angle_goal.y = *b;
    dk_event_camera_angles = vec_spring_damper_step(dk_event_camera_angles, dk_event_camera_angle_goal, dk_event_camera_angle_vel, 0.07f, 2.5f, 0.5f, 0.001f);
    *a = dk_event_camera_angles.x;
    *b = dk_event_camera_angles.y;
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
