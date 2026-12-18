/*
 * System overview: the Light Cycle follow camera (dk::LightCycleCamera), second file.
 * What it does in the game: follows the bike from behind, or from a fixed point when the pad button
 *   toggles the view (unless a cross fade is running); a helper drops a point onto the ground below
 *   it.
 * Connections: the Light Cycle actions (unit_001c9ea0.cpp, unit_001ca148.cpp) and kn::Camera.
 */
#include "../common/types.h"

// The light-cycle follow camera, second file (0x159240-0x159790): follows the bike from behind,
// or from a fixed point when the pad button toggles it.

typedef unsigned int u128 __attribute__((mode(TI)));

struct Q16 {
    u128 v;
    Q16() {}
    Q16(const Q16& o) {
        asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
    }
    Q16& operator=(const Q16& o) {
        if (this != &o)
            asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
};

struct Q16Pair {
    Q16 v[2];
};

struct V159368 {
    f32 x, y, z, w;
    V159368() {}
    ~V159368() {}
    V159368(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }
    V159368& operator=(const V159368& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    V159368 operator-(const V159368& b) const {
        V159368 d;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
            : : "r"(&d), "r"(this), "r"(&b) : "memory");
        return d;
    }
    V159368 operator+(const V159368& b) const {
        V159368 d;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
            : : "r"(&d), "r"(this), "r"(&b) : "memory");
        return d;
    }
    V159368& operator*=(f32 s) {
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
            : : "r"(this), "f"(s) : "$8", "memory");
        return *this;
    }
    f32 Length() const {
        f32 len;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0\n\t.set reorder"
            : "=f"(len) : "r"(this) : "$8", "memory");
        return len;
    }
} __attribute__((aligned(16)));
struct Obj159368;
struct Obj159368Vt { void* f[16]; s32 (*check)(Obj159368*); };
struct Obj159368 { Obj159368Vt* vt; };
struct Cam159368 {
    V159368 pos;
    u8 pad0[32];
    f32 f48;
    f32 f52;
    u8 pad1[12];
    Obj159368* obj;
    u8 pad2[24];
    V159368 f96;
    u8 pad3[16];
    V159368 f128;
};

static inline f32 deg2rad(f32 d) { return d * 3.1415927f / 180.0f; }

static f32 dk_lightcycle_camera_view_angle = deg2rad(60.0f);  // view angle

extern "C" {
u32 dk_lightcycle_camera_fixed_view;  // 1: fixed view

s32 dk__Octree__intersectLineCamera(Q16Pair*, Q16*, Q16*, s32*);
s32 dk__Camera__isCrossFade(void);
void to_161f48_arg1(f32);
void* func_00140df0(void);
u8* func_00167f18(s32);
V159368* YS__OBJ__get_pos(Obj159368*);
void dk__ObjCamera__resetVectors(Cam159368*);

// Drops a point onto the ground below it (or keeps it when nothing is hit).
void camera_probe_vertical(Q16* out, Q16* in) {
    s32 y = 0;
    Q16 x;
    Q16 lo = *in;
    Q16 hi = *in;
    Q16Pair seg;
    Q16* ph = &seg.v[1];
    ((f32*)&lo)[1] -= 100.0f;
    ((f32*)&hi)[1] += 10000.0f;
    seg.v[0] = lo;
    *ph = hi;
    if (!dk__Octree__intersectLineCamera(&seg, out, &x, &y)) *out = *in;
}

struct PadStateV { u8 pad_0[8]; u64 f_8; };
// Light cycle camera: on the button press, switches between the two camera views unless a cross fade is running.
void lightcyclecamera_toggle_view(u8* p) {
    if (((PadStateV*)p)->f_8 & 0x400000) {
        if (!dk__Camera__isCrossFade()) {
            dk_lightcycle_camera_fixed_view ^= 1;
            to_161f48_arg1(12.0f);
        }
    }
}

// Camera follow.
void dk__LightCycleCamera__update(Cam159368* c)
{
    static V159368 s_ofs(600.0f, -500.0f, 0.0f, 1.0f);
    static V159368 s_fixEye(51.0f, -1492.0f, 0.0f, 1.0f);
    static V159368 s_fixAt(256.0f, -1777.0f, 0.0f, 1.0f);
    u8* in = func_00167f18(0);
    if (c->obj->vt->check(c->obj)) lightcyclecamera_toggle_view(in);
    V159368 d;
    V159368 t;
    V159368 p;
    V159368 b;
    V159368 a;
    if (dk_lightcycle_camera_fixed_view) {
        a = s_fixEye;
        b = s_fixAt;
        c->f48 = 1.5f;
    } else {
        a = c->pos;
        t = *YS__OBJ__get_pos(c->obj);
        camera_probe_vertical((Q16*)&p, (Q16*)&t);
        p.y -= 150.0f;
        d = p - a;
        f32 l;
        if (d.Length() < 0.0f) {
            l = 0.0f;
        } else if (d.Length() > 200.0f) {
            l = 200.0f;
        } else {
            l = d.Length();
        }
        d *= l / 200.0f;
        a = a + d;
        b = a + s_ofs;
        c->f48 = dk_lightcycle_camera_view_angle;
    }
    c->f52 = 0.0f;
    c->f128 = a;
    c->f96 = b;
    dk__ObjCamera__resetVectors(c);
}



struct CameraCtlV { u8 pad_0[0x40]; u32 f_40; };
void dk__LightCycleCamera__start(void) {
    dk_lightcycle_camera_fixed_view = 0;
    ((CameraCtlV*)func_00140df0())->f_40 = 5;
}

}
