/*
 * System overview: small script helpers for object motion and screen effects.
 * What it does in the game: starts and steps a timed turn of an object toward an angle (short or
 *   reverse direction, step returns 0 when done); starts a timed scale change; dk::Shake shakes the
 *   camera randomly inside a box for a time; puts an effect at a random offset around the camera;
 *   returns the progress value of the current fade; a task watches a pad flag.
 * Notes: the VU0 vector code uses Sony-style inline asm. Globals: dk_vsync_func_frame_time.
 */
#include "../common/types.h"
#include "unit_00250fb8_structs.hpp"

// Game file 0x2f12b0-0x2f17e0: a timed turn of an object towards an angle, a random effect
// position around the camera, a fade progress helper and the task that watches a pad flag.
// The VU0 vector code uses Sony-style inline asm (lq/sq, lqc2/vadd/vmul*), as before.

extern "C" {
void YS__OBJ__get_dir(void*, u32);
f32 func_0017ce10(f32);
f32 func_002f8ad0(f32, f32);
s32 YS__OBJ__is_valid(u32);
void func_0016aeb8(u32, f32);
s32 func_002fea18(void);
s32 kn__getCamera(s32);
void kn__Camera__getPosition(s32, void*);
f32 func_001074b8(s32);
void fmatrix_set_identity(void*);
void sceVu0RotMatrixZ(void*, void*, f32);
void func_00107330(s32, f32, f32, f32);
void func_00102448(void*, u32);
u8* func_00167f18(u32);
void MENU__pauseExit(void);
u8* func_00103eb0(void);
void* TASK_MANAGER__create_thread(u32, u32, u32, void (*)(void*), u32);
extern f32 dk_vsync_func_frame_time;

void dk__Turn__start(void* s, f32 deg, u32 h, f32 t, s32 flag);
s32 dk__Turn__exec(void* o);
void func_002f1460(u32* a0, u32 a1, f32 f12, f32 f13, f32 f14, f32 f15);
s32 dk__Shake__calc(void* o, f32 s);
void dk__Shake__exec(u8* o);
void func_002f1758(void* t);
void func_002f17a8(void);
}

// --- 002f12b0: start a timed turn towards an angle (degrees) around an object
struct W1816Turn { bool rev; u32 h; f32 time; f32 dst; f32 speed; f32 val; };
struct W1816Q { f32 x, y, z, w; };
// Starts a timed turn of object `h` to angle `deg` over time `t`, in the short or (with
// `flag`) the reverse direction.
void dk__Turn__start(void* sv, f32 deg, u32 h, f32 t, s32 flag) {
    W1816Turn* s = (W1816Turn*)sv;
    s->rev = flag != 0;
    s->h = h; s->time = t;
    s->dst = 3.1415927f - deg * 0.017453292f;
    W1816Q v; YS__OBJ__get_dir(&v, h);
    s->val = func_002f8ad0(v.x, v.z);
    s->val = func_0017ce10(s->val);
    s->dst = func_0017ce10(s->dst);
    f32 d;
    if (s->dst < s->val) { d = s->val - s->dst; if (s->rev == false) d = 6.283185f - d; }
    else { d = s->dst - s->val; if (s->rev == true) d = 6.283185f - d; }
    s->speed = d / s->time;
    if (s->rev == true) s->speed = -s->speed;
}

// --- 002f13b0: step the turn; returns 0 when done
union F25 { f32 f; u8 c; };
struct O21 { u32 f0; u32 h; f32 time; f32 dflt; f32 speed; f32 val; };
extern F25 D_00349e10_u asm("dk_vsync_func_frame_time");
// Turn step: moves the angle by speed times frame time; after the time runs out sets the
// final angle and returns 0, else returns 1.
s32 dk__Turn__exec(void* ov) {
    O21* o = (O21*)ov;
    if (!YS__OBJ__is_valid(o->h)) return 0;
    o->val += o->speed * D_00349e10_u.f;
    o->val = func_0017ce10(o->val);
    o->time -= D_00349e10_u.f;
    if (o->time <= 0.0f) {
        o->val = o->dflt;
        func_0016aeb8(o->h, o->dflt);
        return 0;
    }
    func_0016aeb8(o->h, o->val);
    return 1;
}

#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QV {
    f32 x, y, z, w;
    QV() {}
    QV(const QV& o) { QCOPY(this, &o); }
    QV& operator=(const QV& o) { if (this != &o) QCOPY(this, &o); return *this; }
    QV operator+(const QV& v) const {
        QV o;
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&o), "r"(this), "r"(&v) : "memory");
        return o;
    }
} __attribute__((aligned(16)));
struct QM {
    QV r[4];
    QV operator*(const QV& v) const {
        QV o;
        asm volatile("lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)" : : "r"(&o), "r"(this), "r"(&v) : "memory");
        return o;
    }
} __attribute__((aligned(16)));
// dk::Shake: random camera shake inside a box (sx, sy, sz) for `duration` seconds.
struct Obj {
    f32 sx, sy, sz;     // 0x00 box size
    s32 mode;           // 0x0c fade mode (dk__Shake__exec)
    f32 duration;       // 0x10
    f32 elapsed;        // 0x14
    f32 p18, p1c;
    QV pos;             // 0x20 last camera position
};
typedef char check_Obj_mode[((u32)&((Obj*)0)->mode == 0xc) ? 1 : -1];
typedef char check_Obj_elapsed[((u32)&((Obj*)0)->elapsed == 0x14) ? 1 : -1];
typedef char check_Obj_pos[((u32)&((Obj*)0)->pos == 0x20) ? 1 : -1];

// Starts a timed scale change on an object.
void func_002f1460(u32* obj, u32 mode, f32 f12, f32 f13, f32 f14, f32 duration) {
    ((Obj*)obj)->mode = mode;
    *(u32*)&((Obj*)obj)->elapsed = 0;
    ((Obj*)obj)->sx = f12;
    ((Obj*)obj)->sy = f13;
    ((Obj*)obj)->sz = f14;
    ((Obj*)obj)->duration = duration;
}

// --- 002f1480: put the effect at a random offset (scaled box) around the camera
s32 dk__Shake__calc(void* ov, f32 s)
{
    Obj* o = (Obj*)ov;
    QV v;
    QM m;
    QV c;
    f32 k = 2147483520.0f;
    f32 x = (f32)func_002fea18() / k * o->sx;
    x -= o->sx / 2.0f;
    x = x * s;
    f32 y = (f32)func_002fea18() / k * o->sy - o->sy / 2.0f;
    y = y * s;
    f32 z = (f32)func_002fea18() / k * o->sz - o->sz / 2.0f;
    z = z * s;
    s32 cam = kn__getCamera(1);
    kn__Camera__getPosition(cam, &c);
    f32 a = func_001074b8(cam);
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = 1.0f;
    fmatrix_set_identity(&m);
    sceVu0RotMatrixZ(&m, &m, a);
    v = m * v;
    o->pos = c + v;
    func_00107330(cam, o->pos.x, o->pos.y, o->pos.z);
    o->elapsed += dk_vsync_func_frame_time;
    if (o->duration <= o->elapsed) return 0;
    return 1;
}

// --- 002f1670: progress value for the current fade state
// local with an empty destructor: keeps the final call a jal (no sibcall)
struct NoTail81 { ~NoTail81() {} };
// Screen shake update: computes the shake strength from the mode (constant, rise and
// fall, fade in or fade out over its duration) and applies it.
void dk__Shake__exec(u8* o) {
    NoTail81 nt;
    f32 r = 0.0f;
    switch (((Obj*)o)->mode) {
    case 0:
        r = 1.0f;
        break;
    case 1:
        r = ((Obj*)o)->elapsed / ((Obj*)o)->duration;
        if (0.5f < r) r = (1.0f - r) + (1.0f - r);
        else r = r + r;
        break;
    case 2:
        r = ((Obj*)o)->elapsed / ((Obj*)o)->duration;
        break;
    case 3:
        r = 1.0f - ((Obj*)o)->elapsed / ((Obj*)o)->duration;
        break;
    }
    dk__Shake__calc(o, r);
}

// --- 002f1758: task: every frame, if pad flag bit 1 is set, call MENU__pauseExit.
void func_002f1758(void* t) {
    func_00102448(t, 1);
    for (;;) {
        if (((U250Pad*)func_00167f18(0))->trig & 2) MENU__pauseExit();
        func_00102448(t, 0);
    }
}

// --- 002f17a8: start that task (2000, 4 KB stack).
void func_002f17a8(void) {
    TASK_MANAGER__create_thread(((U250TaskInfo*)func_00103eb0())->heap, 0, 2000, func_002f1758, 0x1000);
}
