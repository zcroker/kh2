/*
 * System overview: the book camera and the dangle camera.
 * What it does in the game: a camera that orbits a point with a pad-controlled angle and keeps
 * its last state between uses (saveState/restoreState), probably for a "book" screen (the code
 * notes guess the world map; not confirmed). The same file has the dangle camera, which hangs
 * behind the target and avoids walls.
 * Main classes: dk::BookCamera (create, update, saveState, restoreState), dk::DangleCamera
 * (create, control, update, calcEyeTarget, destroy).
 * Connections: dk::ObjCamera (target yaw, up/down, collision), dk::Octree
 * (intersectLineCamera for wall checks), camera config yaw options, YS::OBJ and YS::MATH.
 */
#include "../../common/types.h"

// dk::BookCamera (0x1589d0-0x159070): camera for the book (world map) screens. It orbits a
// point with a pad-controlled angle and remembers its last state between uses.

struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct M4 { V4 r[4]; } __attribute__((aligned(16)));

static inline void QCOPY(void* d, const void* s) {
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
}
static inline void VAssign(V4* d, const V4* s) {
    if (d != s) QCOPY(d, s);
}
static inline void ApplyM(V4* d, M4* m, V4* v) {
    asm volatile("lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)" : : "r"(d), "r"(m), "r"(v) : "memory");
}
static inline void ApplyTo(V4* d, M4* m, V4* v) {
    V4 t;
    ApplyM(&t, m, v);
    VAssign(d, &t);
}
static inline void VAddTo(V4* d, V4* a, V4* b) {
    V4 t;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&t), "r"(a), "r"(b) : "memory");
    VAssign(d, &t);
}

// A camera vector kept between uses (empty constructor and destructor).
struct BcVec {
    f32 x, y, z, w;
    BcVec() {}
    ~BcVec() {}
    BcVec& operator=(const BcVec& o) {
        if (this != &o) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));

// Pad input and camera state as this file sees them.
struct BcPad { u64 p0; u64 flags; u8 pad[44 - 16]; f32 speed; };
struct BcTarget;
struct BcTargetVt { void* f[16]; s32 (*IsValid)(BcTarget*); };
struct BcTarget { BcTargetVt* vt; };
// The dk::ObjCamera object (dk::ObjCamera::getInstance) as this file sees it.
struct BcCam {
    V4 v0;           // 0x00
    V4 cur;          // 0x10
    u8 pad20[32];
    s32 mode;        // 0x40 camera mode (10 book, 6 dangle)
    BcTarget* target;  // 0x44
    f32 radius;      // 0x48
    f32 val;         // 0x4c
    f32 out;         // 0x50
    u8 pad54[12];
    V4 v96;          // 0x60
    V4 v112;         // 0x70
    V4 v128;         // 0x80
    V4 v144;         // 0x90
    u8 padA0[0x30];
    f32 field_d0;    // 0xd0
    u8 padD4[4];
    f32 field_d8;    // 0xd8
};
#define BC_OFF(T, f) ((u32)&((T*)0)->f)
typedef char check_BcCam_mode[(BC_OFF(BcCam, mode) == 0x40) ? 1 : -1];
typedef char check_BcCam_radius[(BC_OFF(BcCam, radius) == 0x48) ? 1 : -1];
typedef char check_BcCam_v96[(BC_OFF(BcCam, v96) == 0x60) ? 1 : -1];
typedef char check_BcCam_v144[(BC_OFF(BcCam, v144) == 0x90) ? 1 : -1];
typedef char check_BcCam_field_d8[(BC_OFF(BcCam, field_d8) == 0xd8) ? 1 : -1];

// The book object passed to dk::BookCamera::create.
struct BcBook {
    u8 pad0[0x40];
    M4 m;            // 0x40 matrix applied to the two points below
    u8 pad80[0xb70 - 0x80];
    V4 field_b70;    // 0xb70
    V4 field_b80;    // 0xb80
};
typedef char check_BcBook_m[(BC_OFF(BcBook, m) == 0x40) ? 1 : -1];
typedef char check_BcBook_field_b70[(BC_OFF(BcBook, field_b70) == 0xb70) ? 1 : -1];
typedef char check_BcBook_field_b80[(BC_OFF(BcBook, field_b80) == 0xb80) ? 1 : -1];
struct BcSeg { BcVec a, b; };

BcVec dk_book_camera_center;          // orbit centre
BcVec dk_book_camera_saved_v144;          // saved v144
BcVec dk_book_camera_saved_v112;          // saved v112
f32 dk_book_camera_saved_radius = 0.0f;     // saved radius
f32 dk_book_camera_saved_out = 0.0f;     // saved out
u8 dk_book_camera_first_update = 0;         // first update pending

static u8* dk_book_camera_data __attribute__((aligned(4)));                     // book data
static inline f32 Radians(f32 deg) { return deg * 0.0174532925f; }

static f32 dk_book_camera_turn_speed __attribute__((aligned(4))) = Radians(3.0f);    // turn speed
static f32 dk_book_camera_tilt_speed __attribute__((aligned(4))) = Radians(10.0f);   // tilt speed

extern "C" {
extern f32 dk_vsync_func_frame_time;  // frame time
u8* func_00140df0(void);   // dk::ObjCamera::getInstance
s32 func_00140dc0(void);   // dk::ObjCamera::getMode
void func_00140dd0(u8*);   // dk::ObjCamera::returnMode
void dk__ObjCamera__cancelSubjective(f32);
f32 dk__ObjCamera__getTargetYaw(BcCam*);
void func_0013fd78(BcCam*);
s32 func_0019c4d0(BcTarget*);
void dk__ObjCamera__objectiveUpDown(BcCam*, BcPad*, f32);
s32 cameraconfig_is_yaw_dec(BcPad*);
s32 cameraconfig_is_yaw_inc(BcPad*);
f32 func_0017ce10(f32);
f32 YS__MATH__TurnRadian(f32, f32, f32);
void fmatrix_set_identity(M4*);
void func_0011b720(M4*, f32);
s32 func_00167f18(s32);
s32 dk__ObjCamera__collision_2(V4*, V4*, V4*, s32, s32);
BcVec ys_obj_get_aim_pos(BcTarget*);
BcVec* YS__OBJ__get_pos(BcTarget*);
s32 dk__Octree__intersectLineCamera(BcSeg*, BcVec*, f32*, s32*);

// Book camera update: moves the camera eye and target through the book's matrix.
void dk__BookCamera__update(u8* p) {
    M4* m = &((BcBook*)dk_book_camera_data)->m;
    ApplyTo(&((BcCam*)p)->v96, m, &((BcBook*)dk_book_camera_data)->field_b70);
    ApplyTo(&((BcCam*)p)->v128, m, &((BcBook*)dk_book_camera_data)->field_b80);
    VAssign(&((BcCam*)p)->cur, &((BcCam*)p)->v96);
    VAssign(&((BcCam*)p)->v0, &((BcCam*)p)->v128);
}

}

namespace dk {
class BookCamera {
public:
    static u8* create(u8* book);
};

// Book camera create: starts the object camera in mode 10 and remembers the book data.
u8* BookCamera::create(u8* book) {
    u8* cam = func_00140df0();
    ((BcCam*)cam)->mode = 10;
    dk_book_camera_data = book;
    return cam;
}
}  // namespace dk

extern "C" {

// Book camera: saves its radius, offset and vectors.
void dk__BookCamera__saveState(BcCam* c) {
    VAssign((V4*)&dk_book_camera_saved_v144, &c->v144);
    VAssign((V4*)&dk_book_camera_saved_v112, &c->v112);
    dk_book_camera_saved_radius = c->radius;
    dk_book_camera_saved_out = c->out;
}

// Book camera: restores the saved radius, offset and vectors.
void dk__BookCamera__restoreState(BcCam* c) {
    c->radius = dk_book_camera_saved_radius;
    c->out = dk_book_camera_saved_out;
    *(BcVec*)&c->v144 = dk_book_camera_saved_v144;
    *(BcVec*)&c->v112 = dk_book_camera_saved_v112;
}

void dk__DangleCamera__calcEyeTarget(BcCam* c);

// Steps the angle toward its target (or snaps it while the hold flag is set).
void dk__DangleCamera__control(BcPad* a, BcCam* b) {
    f32 k = dk_vsync_func_frame_time;
    if (a->flags & 0x20000) {
        b->out = dk__ObjCamera__getTargetYaw(b);
        func_0013fd78(b);
        VAssign(&b->cur, &b->v96);
    } else if (cameraconfig_is_yaw_dec(a)) {
        b->val += dk_book_camera_turn_speed * a->speed * k;
        b->out = b->val = func_0017ce10(b->val);
    } else if (cameraconfig_is_yaw_inc(a)) {
        b->val -= dk_book_camera_turn_speed * a->speed * k;
        b->out = b->val = func_0017ce10(b->val);
    }
    if (!func_0019c4d0(b->target)) dk__ObjCamera__objectiveUpDown(b, a, k);
    dk__DangleCamera__calcEyeTarget(b);
}

// Book camera eye and target: turns the angle toward the wanted one, places the eye at
// the set radius around the center and lowers it by a height that grows with the
// distance.
void dk__DangleCamera__calcEyeTarget(BcCam* c) {
    VAssign(&c->v128, (V4*)&dk_book_camera_center);
    f32 d = c->radius - c->field_d0;
    f32 dt = dk_vsync_func_frame_time;
    f32 h = c->field_d8 * (d * d);
    c->val = YS__MATH__TurnRadian(c->val, c->out, dk_book_camera_tilt_speed * dt);
    V4 offset;
    offset.w = offset.y = offset.x = 0.0f;
    offset.z = c->radius;
    M4 m;
    fmatrix_set_identity(&m);
    func_0011b720(&m, c->val);
    ApplyTo(&offset, &m, &offset);
    VAddTo(&c->v96, &c->v128, &offset);
    c->v96.y = c->v128.y - -220.0f - h;
}

// Per-frame update of the "dangle" camera variant: follows the target's aim
// point, handles control input and collision with the map, and computes the eye
// and look-at point.
void dk__DangleCamera__update(BcCam* c) {
    BcPad* mode = (BcPad*)func_00167f18(0);
    if (!c->target->vt->IsValid(c->target)) return;
    dk__BookCamera__saveState(c);
    if (dk_book_camera_first_update == 1) {
        BcVec pos = ys_obj_get_aim_pos(c->target);
        BcSeg seg;
        BcVec* pa = &seg.a;
        BcVec& target_pos = *YS__OBJ__get_pos(c->target);
        BcVec* pb = &seg.b;
        *pa = target_pos;
        *pb = pos;
        BcVec hit;
        f32 t;
        s32 n = 0;
        f32* pt = &t;
        if (dk__Octree__intersectLineCamera(&seg, &hit, pt, &n)) dk_book_camera_center = hit;
        else dk_book_camera_center = pos;
        c->out = dk__ObjCamera__getTargetYaw(c);
        dk_book_camera_first_update = 0;
    } else {
        dk__DangleCamera__control(mode, c);
        if (dk__ObjCamera__collision_2(&c->v112, &c->v128, &c->v96, 1, 1)) {
            dk__BookCamera__restoreState(c);
            dk__DangleCamera__calcEyeTarget(c);
            dk__ObjCamera__collision_2(&c->v112, &c->v128, &c->v96, 1, 1);
        }
    }
}

// Dangle camera: starts the book camera in mode 6.
void dk__DangleCamera__create(void) {
    dk__ObjCamera__cancelSubjective(30.0f);
    BcCam* p = (BcCam*)func_00140df0();
    func_00140dc0();
    p->mode = 6;
    dk_book_camera_first_update = 1;
}

void dk__DangleCamera__destroy(void) {
    u8* cam = func_00140df0();
    if (func_00140dc0() == 6) func_00140dd0(cam);
}

}
