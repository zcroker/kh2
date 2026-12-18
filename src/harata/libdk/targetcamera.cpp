/*
 * System overview: the lock-on camera.
 * What it does in the game: when Sora locks on to an enemy, the camera keeps both Sora and the
 * target on screen: it eases the eye toward the player, stays above the target, avoids walls,
 * and can be turned with the pad.
 * Main class: dk::TargetCamera (built on dk::ObjCamera, the camera collision code).
 * Key functions: create/destroy, change (switch target), control/targetcamera_pad_control,
 * updateTargetCamera, getTargetPos/lerpTargetPos, checkEyeCollision/updateCollision,
 * checkVisibleObject, the saved-yaw helpers.
 * Connections: reads the target from YS::TARGET (yasui), writes kn::Camera/kn::Projection
 * (naka/libkn/camera.cpp); dk::Obj2D for on-screen checks.
 */
#include "../../common/types.h"
#include "../../yasui/libys/target.hpp"
#include "objcamera.hpp"

// dk::TargetCamera (0x159ce0-0x15a810): camera that follows the locked-on target. The eye
// is eased toward the player, kept on screen and above the target, and turned by the pad.

#define TC_QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")

struct TcVec {
    f32 x, y, z, w;
    TcVec() {}
    TcVec(const TcVec& o) { TC_QCOPY(this, &o); }
    TcVec& operator=(const TcVec& o) { if (this != &o) TC_QCOPY(this, &o); return *this; }
    TcVec operator-(const TcVec& o) const {
        TcVec r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(this), "r"(&o) : "memory");
        return r;
    }
    TcVec& sub(const TcVec& p, const TcVec& q) {
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(this), "r"(&p), "r"(&q) : "memory");
        return *this;
    }
    void normalize(const TcVec& v) { TC_QCOPY(this, &v); normalize(); }
    f32 length() const {
        f32 r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0" : "=f"(r) : "r"(this) : "$8", "memory");
        return r;
    }
    f32 normalize() {
        f32 len;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)" : "=f"(len) : "r"(this) : "$8", "memory");
        return len;
    }
} __attribute__((aligned(16)));

// VU0 helpers
static inline void vu0_sub(TcVec& r, const TcVec& a, const TcVec& b) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
}
static inline void vu0_add(TcVec& r, const TcVec& a, const TcVec& b) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
}
static inline void vu0_scale(TcVec& v, f32 s) {
    asm volatile("lqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&v), "f"(s) : "$8", "memory");
}

struct M159 { f32 m[4][4]; } __attribute__((aligned(16)));
static inline void mulmat159(M159* d, const void* a, const void* b) {
    asm volatile(
        "lqc2 $vf1,0(%1)\n\tlqc2 $vf2,16(%1)\n\tlqc2 $vf3,32(%1)\n\tlqc2 $vf4,48(%1)\n\t"
        "lqc2 $vf5,0(%2)\n\tlqc2 $vf6,16(%2)\n\tlqc2 $vf7,32(%2)\n\tlqc2 $vf8,48(%2)\n\t"
        "vmulax.wxyz ACC,$vf1,$vf5x\n\tvmadday.wxyz ACC,$vf2,$vf5y\n\tvmaddaz.wxyz ACC,$vf3,$vf5z\n\tvmaddw.wxyz $vf5,$vf4,$vf5w\n\t"
        "vmulax.wxyz ACC,$vf1,$vf6x\n\tvmadday.wxyz ACC,$vf2,$vf6y\n\tvmaddaz.wxyz ACC,$vf3,$vf6z\n\tvmaddw.wxyz $vf6,$vf4,$vf6w\n\t"
        "vmulax.wxyz ACC,$vf1,$vf7x\n\tvmadday.wxyz ACC,$vf2,$vf7y\n\tvmaddaz.wxyz ACC,$vf3,$vf7z\n\tvmaddw.wxyz $vf7,$vf4,$vf7w\n\t"
        "vmulax.wxyz ACC,$vf1,$vf8x\n\tvmadday.wxyz ACC,$vf2,$vf8y\n\tvmaddaz.wxyz ACC,$vf3,$vf8z\n\tvmaddw.wxyz $vf8,$vf4,$vf8w\n\t"
        "sqc2 $vf5,0(%0)\n\tsqc2 $vf6,16(%0)\n\tsqc2 $vf7,32(%0)\n\tsqc2 $vf8,48(%0)"
        : : "r"(d), "r"(a), "r"(b) : "memory");
}

struct TcCam {
    u8 pad0[0x44];
    u32 target;      // 0x44
    f32 f72;         // 0x48
    f32 f76;         // 0x4c
    f32 f80;         // 0x50
    u8 pad54[0x2c];
    TcVec eye;       // 0x80
};
struct TcPad { u64 f0; u64 f8; u8 pad[28]; f32 speed; };

namespace dk {
class ObjCamera;
class TargetCamera {
public:
    static u32 checkVisibleObject(TcVec obj, s32* box);
    static void control(TcPad* pad, TcCam* cam);
    static void updateCollision(ObjCamera* cam);
    static void checkEyeCollision(TcCam* cam);
    static void updateTargetCamera(TcCam* cam, TcVec* target, f32 t);
    static void update(TcCam* cam);
    static void change(YS::TARGET* t);
    static void create(YS::TARGET* t);
    static void destroy(void);
};
}  // namespace dk


struct ChangeFlag { u8 changed; };

struct TcPoint { f32 x, y, z, w; } __attribute__((aligned(16)));

// Turn speed of the pad (a constant with an empty destructor, set by the static initialiser).
struct TcSpeed {
    f32 v;
    TcSpeed(f32 a) { v = a; }
    ~TcSpeed() {}
};

s32 dk_target_camera_screen_box[4] = {32, 480, 8, 408};  // on-screen box (x0, x1, y0, y1)
ChangeFlag dk_target_camera_change = {1};
f32 dk_target_camera_yaw_offset = 0.0f;                  // yaw offset
TcPoint dk_target_camera_points[2];                  // target and player
static TcSpeed dk_target_camera_yaw_speed __attribute__((aligned(4))) = TcSpeed(0.0523598753f);  // 3 degrees
YS::TARGET dk_target_camera_lock_target;                  // locked-on target
f32 dk_target_camera_height = 0.0f;                  // camera height
f32 D_0034aa88 = 10000.0f;

extern "C" {
extern f32 dk_vsync_func_frame_time;  // frame time
TcVec* YS__OBJ__get_pos(u32);  // obj_get_attach_or_alt
u8* kn__getProjection(s32);  // buffer_get_256
u8* kn__getCamera(s32);  // buffer_get_by_index
s32* dk__Obj2D__get2DPos(void*, M159*);
s32 cameraconfig_is_pitch_inc(TcPad*);
s32 cameraconfig_is_pitch_dec(TcPad*);
s32 obj_clamp_min(TcCam*);
void obj_clamp_max(TcCam*);
f32 func_002f8ad0(f32, f32);  // atan2
f32 func_0017ce10(f32);
void* cameraconfig_is_yaw_dec(TcPad*);
s32 cameraconfig_is_yaw_inc(TcPad*);
void* func_0019c4d0(u32);
void func_0013fd90(TcCam*);
void dk__ObjCamera__stepRadiusToDefaultLock(f32, TcCam*);
void dk__ObjCamera__collision_2(void*, void*, void*, u32, u32);
void dk__ObjCamera__calcEyeTarget(TcCam*, TcVec*, u32);
void func_0013fca8(TcCam*);
void YS__TARGET__get_camera_collision_pos(void*, YS::TARGET*);
u32 func_00167f18(s32);
void dk__ObjCamera__cancelSubjective(f32);
u8* func_00140df0(void);
s32 func_00140dc0(void);
void func_00140dd0(u8*);

// The player's position, 170 below.
void dk__TargetCamera__getTargetPos(TcCam* c, TcVec* out) {
    TcVec* r = YS__OBJ__get_pos(c->target);
    *out = *r;
    out->y -= 170.0f;
}

// out = from + (to - from) * t
void dk__TargetCamera__lerpTargetPos(TcCam* c, const TcVec* to, TcVec* out, f32 t) {
    TcVec from;
    dk__TargetCamera__getTargetPos(c, &from);
    TcVec d;
    vu0_sub(d, *to, from);
    vu0_scale(d, t);
    TcVec r;
    vu0_add(r, from, d);
    *out = r;
}

// Projects through the current view matrices and returns screen-clip outcode bits.
u32 dk::TargetCamera::checkVisibleObject(TcVec obj, s32* rc) {
    M159 m;
    u8* a = kn__getProjection(1);
    u8* b = kn__getCamera(1);
    mulmat159(&m, a, b ? b + 16 : 0);
    s32* r = dk__Obj2D__get2DPos(&obj, &m);
    u32 f = (r[0] < rc[0]) << 2;
    if (rc[1] < r[0]) f |= 8;
    f |= r[1] < rc[2];
    if (rc[3] < r[1]) f |= 2;
    if (r[2] <= 0) f |= 0x10;
    if (r[2] > 4000000) f |= 0x20;
    return f;
}

// Target camera: saves the camera eye and the locked-on target's position into the saved camera points.
void targetcamera_save_eye_and_target(TcCam* c) {
    TcVec* src = &c->eye;
    TcVec* v = YS__OBJ__get_pos(c->target);
    TcVec* d = (TcVec*)dk_target_camera_points;
    *d = *src;
    d++;
    *d = *v;
}

// A global constant in the original: it stays in .rodata although the multiply becomes an add.
extern const f32 D_0036b37c = 2.0f;

// Target camera: when the camera is clipped from below only, tilts its pitch; returns whether it did.
u32 targetcamera_adjust_pitch_on_clip(TcCam* c, u32 clip) {
    f32 k = dk_vsync_func_frame_time;
    if (clip & 1) return 0;
    if (!(clip & 2)) return 0;
    c->f72 = c->f72 - k * D_0036b37c;
    return 1;
}

// Target camera: sets a 20 degree yaw offset to the left or right when the view is blocked on that side.
s32 targetcamera_set_yaw_offset_from_clip(TcCam*, u32 clip) {
    dk_target_camera_yaw_offset = 0.0f;
    if (clip & 4) dk_target_camera_yaw_offset = 0.34906584f;        // 20 degrees
    else if (clip & 8) dk_target_camera_yaw_offset = -0.34906584f;
    return 1;
}

// Target camera: moves the camera height up or down with the pitch inputs, inside its
// limits.
void targetcamera_pad_control(TcCam* b, TcPad* in, f32 dt) {
    if (cameraconfig_is_pitch_inc(in)) {
        dk_target_camera_height = b->f72 -= in->speed * 8.0f * dt;
        obj_clamp_min(b);
    } else if (cameraconfig_is_pitch_dec(in)) {
        dk_target_camera_height = b->f72 += in->speed * 8.0f * dt;
        obj_clamp_max(b);
    } else return;
    dk_target_camera_change.changed = 0;
}

}

// A by-value vector copy here checks for self-assignment too.
struct TcVecC {
    f32 x, y, z, w;
    TcVecC() {}
    TcVecC(const TcVecC& o) { if (this != &o) TC_QCOPY(this, &o); }
    TcVecC& operator=(const TcVecC& o) { if (this != &o) TC_QCOPY(this, &o); return *this; }
} __attribute__((aligned(16)));
static inline TcVecC SubC(const TcVecC& a, const TcVecC& b) {
    TcVecC r;
    asm volatile("lqc2 $vf1,0(%1)\n\tlqc2 $vf2,0(%2)\n\tvsub.wxyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,0(%0)" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline f32 YawC(TcVecC v) { return func_002f8ad0(v.x, v.z); }

extern "C" {

// Yaw from the player to the target.
f32 targetcamera_calc_saved_yaw(void) {
    TcVecC a, d;
    TcVecC* p = (TcVecC*)dk_target_camera_points;
    a = p[0];
    d = SubC(p[1], p[0]);
    d.w = 1.0f;
    a.w = 1.0f;
    return YawC(d);
}

void targetcamera_apply_saved_yaw(TcCam* c) {
    c->f80 = func_0017ce10(targetcamera_calc_saved_yaw() + dk_target_camera_yaw_offset);
}

// Lock-on camera control: turns the yaw with the camera buttons, runs pad control
// (always when the target allows it), and on a button press snaps the yaw back behind
// the player and saves the height.
void dk::TargetCamera::control(TcPad* p, TcCam* o) {
    f32 k = dk_vsync_func_frame_time;
    if (cameraconfig_is_yaw_dec(p)) {
        o->f76 += dk_target_camera_yaw_speed.v * p->speed * k;
        o->f80 = o->f76 = func_0017ce10(o->f76);
    } else if (cameraconfig_is_yaw_inc(p)) {
        o->f76 -= dk_target_camera_yaw_speed.v * p->speed * k;
        o->f80 = o->f76 = func_0017ce10(o->f76);
    }
    if (!func_0019c4d0(o->target)) targetcamera_pad_control(o, p, k);
    else if (p->f0 & 0x100000000ull) targetcamera_pad_control(o, p, k);
    if (p->f8 & 0x20000) {
        o->f80 = targetcamera_calc_saved_yaw();
        func_0013fd90(o);
        dk_target_camera_height = o->f72;
    }
}

// Per-frame update of the lock-on camera: lerps toward the target, checks the
// target is visible, adjusts pitch/yaw when clipped and clamps the radius.
void dk::TargetCamera::updateTargetCamera(TcCam* self, TcVec* target, f32 t) {
    TcVec cur;
    dk__TargetCamera__lerpTargetPos(self, target, &cur, t);
    targetcamera_save_eye_and_target(self);
    TcVec pos = *YS__OBJ__get_pos(self->target);
    pos.y -= 100.0f;
    s32 id0 = checkVisibleObject(*target, dk_target_camera_screen_box);
    s32 id1 = checkVisibleObject(pos, dk_target_camera_screen_box);
    s32 vis0 = targetcamera_adjust_pitch_on_clip(self, id0);
    s32 vis1 = targetcamera_adjust_pitch_on_clip(self, id1);
    obj_clamp_min(self);
    obj_clamp_max(self);
    TcVec dir;
    TcVec a; a = cur;
    TcVec b; b = pos;
    TcVec c; c = a;
    TcVec e; e = dir.sub(b, a);
    e.w = 1.0f;
    c.w = 1.0f;
    dir.normalize(e);
    if (e.length() > 300.0f && dir.y > 0.5f) {
        dk__TargetCamera__getTargetPos(self, &cur);
    } else {
        if (vis0 == 0 && vis1 == 0) dk__ObjCamera__stepRadiusToDefaultLock(dk_vsync_func_frame_time, self);
        s32 id;
        if (id0 != 0) {
            id = id0;
        } else {
            if (id1 == 0) goto set_eye;
            id = id1;
        }
        if (targetcamera_set_yaw_offset_from_clip(self, id)) {
            self->eye = cur;
            targetcamera_apply_saved_yaw(self);
        }
        return;
    }
set_eye:
    self->eye = cur;
}

}

namespace dk {

// Target camera: keeps the camera out of walls.
void TargetCamera::updateCollision(ObjCamera* o) {
    TcVec p;
    dk__TargetCamera__getTargetPos((TcCam*)o, &p);
    dk__ObjCamera__collision_2((u8*)o + 112, &p, (u8*)o + 16, 1, 0);
}

}  // namespace dk

extern "C" {

// Collision step with the eye at the player.
void dk::TargetCamera::checkEyeCollision(TcCam* c) {
    TcVec saved(c->eye);
    TcVec target_pos;
    dk__TargetCamera__getTargetPos(c, &target_pos);
    dk__ObjCamera__calcEyeTarget(c, &target_pos, 0);
    c->eye = target_pos;
    func_0013fca8(c);
    c->eye = saved;
}

// Target camera update: keeps the player and target in view, takes pad input and checks
// the eye collision.
void dk::TargetCamera::update(TcCam* c) {
    u8 buf[16];
    YS__TARGET__get_camera_collision_pos(buf, &dk_target_camera_lock_target);
    updateTargetCamera(c, (TcVec*)buf, 0.3f);
    TcPad* s = (TcPad*)func_00167f18(0);
    void* o = (void*)c->target;
    if ((*(s32 (**)(void*))(*(u8**)o + 64))(o)) control(s, c);
    checkEyeCollision(c);
}

// Starts the lock-on target camera for target `t` (not in some camera modes), keeping
// the current camera height.
void dk::TargetCamera::create(YS::TARGET* t) {
    dk__ObjCamera__cancelSubjective(30.0f);
    u8* o = func_00140df0();
    o[59] = 1;
    s32 m = func_00140dc0();
    if (m == 6 || m == 8) return;
    dk::ObjCameraLayout* oc = (dk::ObjCameraLayout*)o;
    f32 x = oc->radius;
    oc->cam_mode = 2;
    dk_target_camera_height = x;
    change(t);
}

}

namespace dk {

void TargetCamera::change(YS::TARGET* t) {
    dk_target_camera_lock_target = *t;
    dk_target_camera_change.changed = 1;
}

}  // namespace dk

// Target camera: turns it off and switches back to the normal camera when that is the
// current mode.
void dk::TargetCamera::destroy(void) {
    u8* o = func_00140df0();
    o[59] = 0;
    s32 m = func_00140dc0();
    if (m == 6) return;
    if (m == 8) return;
    if (m != 2) return;
    func_00140dd0(o);
}
