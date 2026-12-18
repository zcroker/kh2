/*
 * System overview: World map camera target (a blend camera base with Init/Update, a derived target
 *   class with ctor C2/C1, dtors D2/D1/D0 and a world-map Update, a factory, the instance getter
 *   and the static init of five offset vectors) (and more).
 * Classes: worldmap::ObjCamera (4), worldmap::Camera (3).
 * Functions: vec3_toward_clamped_speed, worldmap::Camera::clear_flag0,
 *   worldmap::Camera::initialize, worldmap::Camera::update, worldmap::ObjCamera::create,
 *   worldmap::ObjCamera::ctor, worldmap::ObjCamera::ctor_2, worldmap::ObjCamera::update,
 *   func_002c6850, func_002c6880 and 3 more.
 * Uses: YS::OBJ, kn::Camera, kn, kn::Projection, worldmap::CameraManager, dk_vsync_func_frame_time,
 *   dk_vsync_inv_func_frame_time, sinf, table_entry_ptr_b.
 */
// Linked unit 0x2c6420-0x2c6eb8: world map camera target (a blend camera base with Init/Update,
// a derived target class with ctor C2/C1, dtors D2/D1/D0 and a world-map Update, a factory,
// the instance getter and the static init of five offset vectors with its I/D stubs).
// The vtables (0x361da8 base, 0x361dc8 derived), the instance pointer (0x361db8) and the five
// vectors (.bss 0x1e2bdc0..) stay retail data; the functions are written as plain functions.
#include "../common/types.h"
#include "unit_002c6420_structs.hpp"

// ---- 002c6420: base Init (from batch_w46.cpp)
namespace n002c6420 {
u8* kn__getCamera(u32) asm("kn__getCamera");  // buffer_get_by_index
void kn__Camera__getPosition(u8*, u8*) asm("kn__Camera__getPosition");  // vec_copy_at80_if_diff
void kn__Camera__getReference(u8*, u8*) asm("kn__Camera__getReference");  // vec_copy_at96_if_diff
u8* kn__getProjection(u32) asm("kn__getProjection");  // buffer_get_256
f32 func_00106f30(u8*, u32) asm("func_00106f30");
// World map camera setup: copies the current camera position and look-at point.
void worldmap__Camera__initialize(u8* p) asm("worldmap__Camera__initialize");
void worldmap__Camera__initialize(u8* p) {
    WmCamera* c = (WmCamera*)p;
    c->flags = 0;
    u8* v = kn__getCamera(1);  // buffer_get_by_index
    kn__Camera__getPosition(v, (u8*)c->position);  // vec_copy_at80_if_diff
    kn__Camera__getReference(v, (u8*)c->reference);  // vec_copy_at96_if_diff
    f32 f = func_00106f30(kn__getProjection(1), 0);
    c->field_50 = f;
    c->t.u = 0;
}
}

// ---- 002c6490: base Update (from batch_w274.cpp)
namespace n002c6490 {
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
struct C6490 {
    u8 pad[16];
    V4 a0;    // 16
    V4 b0;    // 32
    V4 a1;    // 48
    V4 b1;    // 64
    f32 f80;
    u32 flags;
    f32 t;
    f32 dur;
};
void* kn__getCamera(s32) asm("kn__getCamera");  // buffer_get_by_index
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
void worldmap__Camera__initialize(C6490*) asm("worldmap__Camera__initialize");
f32 sinf(f32) asm("sinf");
void* kn__getProjection(s32) asm("kn__getProjection");  // buffer_get_256
void kn__Camera__lookAtRoll(void*, V4*, V4*, f32) asm("kn__Camera__lookAtRoll");  // copy_blocks_and_store_float
void kn__Projection__setFOV(void*, s32, f32) asm("kn__Projection__setFOV");
// World map camera update: inits it on first use, eases eye and target from their start
// to end values over the duration (sine curve), and sets the camera and FOV. Returns 1.
s32 worldmap__Camera__update(C6490* p) asm("worldmap__Camera__update");
s32 worldmap__Camera__update(C6490* p) {
    u32 m = p->flags & 1;
    if (m == 0) worldmap__Camera__initialize(p);
    V4 a = p->a1;
    V4 b = p->b1;
    if (p->t < p->dur) {
        p->t += dk_vsync_func_frame_time;
        if (p->t < p->dur) {
            f32 s = sinf(p->t / p->dur * 1.5707964f);
            a = Lerp(p->a0, p->a1, s);
            b = Lerp(p->b0, p->b1, s);
        }
    }
    kn__Camera__lookAtRoll(kn__getCamera(1), &a, &b, 0.0f);  // copy_blocks_and_store_float
    kn__Projection__setFOV(kn__getProjection(1), 0, p->f80);
    p->flags |= 1;
    return 1;
}
}

// ---- 002c65f8: clear flag bit 0 (from tiny.cpp)
namespace n002c65f8 {
void worldmap__Camera__clear_flag0(u32 a0, u32 a1, u32 a2, u32 a3) asm("worldmap__Camera__clear_flag0");
void worldmap__Camera__clear_flag0(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    u32 v = *(u32*)((u32)a0 + (84));
    v &= (u32)((s32)-2);
    *(u32*)((u32)a0 + (84)) = v;
}
}

// ---- 002c6610: scaled step towards a target, clamped (from batch_wcx.cpp)
namespace n002c6610 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
extern f32 dk_vsync_inv_func_frame_time asm("dk_vsync_inv_func_frame_time");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
static inline void VSub(V4* d, V4* a, V4* b)
{
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(a), "r"(b) : "memory");
}
static inline void VScale(V4* d, V4* s, f32 k)
{
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(s), "f"(k) : "$8", "memory");
}
static inline f32 VNormalize(V4* d, V4* s)
{
    f32 r;
    asm volatile("lqc2 $vf1, 0(%2)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
                 : "=f"(r) : "r"(d), "r"(s) : "$8", "memory");
    return r;
}
// Returns a step from `a` toward `b` with speed proportional to the distance, capped at
// a limit.
V4* vec3_toward_clamped_speed(V4* out, u32, V4* a, V4* b, f32 k, f32 lim) asm("vec3_toward_clamped_speed");
V4* vec3_toward_clamped_speed(V4* out, u32, V4* a, V4* b, f32 k, f32 lim)
{
    V4 t, d;
    VSub(&d, b, a);
    VScale(&t, &d, k);
    f32 s = VNormalize(&t, &t) * dk_vsync_inv_func_frame_time;
    if (lim < s) s = lim;
    VScale(out, &t, s * dk_vsync_func_frame_time);
    return out;
}
}

// ---- 002c66b8: derived ctor, C2 copy (from batch_w82.cpp)
namespace n002c66b8 {
union PU82 { u8* p; u32 u; f32 f; };
extern u8 worldmap_camera_vtable[] asm("worldmap_camera_vtable");
extern u8 worldmap_obj_camera_vtable[] asm("worldmap_obj_camera_vtable");
extern u8 D_01e2bdd0[] asm("D_01e2bdd0");
extern u8 D_01e2bdc0[] asm("D_01e2bdc0");
extern PU82 worldmap_obj_camera_instance asm("worldmap_obj_camera_instance");
static inline void QCopy82(void* d, const void* s) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory"); }
void worldmap__Camera__initialize(u8*) asm("worldmap__Camera__initialize");
// World map object camera constructor: follows object `a1` with value `a2`, copies its
// default offsets, sets FOV 65 and a 60 frame blend, and becomes the current camera.
void worldmap__ObjCamera__ctor(u8* a0, u32 a1, u32 a2) asm("worldmap__ObjCamera__ctor");
void worldmap__ObjCamera__ctor(u8* a0, u32 a1, u32 a2)
{
    WmCamera* c = (WmCamera*)a0;
    c->flags = 0;
    c->vt = (u32)worldmap_camera_vtable;
    c->dur.u = 0;
    worldmap__Camera__initialize(a0);
    c->obj = a1;
    c->vt = (u32)worldmap_obj_camera_vtable;
    c->field_64 = a2;
    QCopy82(c->field_70, D_01e2bdd0);
    QCopy82(c->field_80, D_01e2bdc0);
    worldmap_obj_camera_instance.p = a0;
    c->flags |= 1;
    c->field_90 = 65.0f;
    c->dur.f = 60.0f;
    c->t.f = 60.0f;
}
}

// ---- 002c6780: derived ctor, C1 copy (calls the out-of-line flag member ctor) (from batch_wcx2.cpp)
namespace n002c6780 {
#define QCOPYS_2c6780(d, s) asm volatile("lq $8, 0(%0)\n\tsq $8, 0(%1)" : : "r"(s), "r"(d) : "$8", "memory")
union UA_002c6780 { u32 i; f32 f; u8* p; };
void func_0031cc28(u8*) asm("_Z13func_0031cc28Ph");
void worldmap__Camera__initialize(u8*) asm("worldmap__Camera__initialize");
extern u8 worldmap_camera_vtable[] asm("worldmap_camera_vtable");
extern u8 worldmap_obj_camera_vtable[] asm("worldmap_obj_camera_vtable");
extern UA_002c6780 worldmap_obj_camera_instance asm("worldmap_obj_camera_instance");
extern u8 D_01e2bdd0[] asm("D_01e2bdd0");
extern u8 D_01e2bdc0[] asm("D_01e2bdc0");
// World map camera constructor: sets up the base camera, switches to the target camera
// vtable, stores the two arguments and the default offsets, registers itself as the
// current camera and sets the default view angles (60/65).
void worldmap__ObjCamera__ctor_2(u8* p, u32 a1, u32 a2) asm("worldmap__ObjCamera__ctor_2");
void worldmap__ObjCamera__ctor_2(u8* p, u32 a1, u32 a2) {
    *(u32*)p = (u32)worldmap_camera_vtable;
    func_0031cc28(p + 84);
    ((UA_002c6780*)(p + 92))->i = 0;
    worldmap__Camera__initialize(p);
    *(u32*)p = (u32)worldmap_obj_camera_vtable;
    ((UA_002c6780*)(p + 96))->i = a1;
    ((UA_002c6780*)(p + 100))->i = a2;
    QCOPYS_2c6780(p + 112, D_01e2bdd0);
    QCOPYS_2c6780(p + 128, D_01e2bdc0);
    worldmap_obj_camera_instance.p = p;
    ((UA_002c6780*)(p + 92))->f = 60.0f;
    ((UA_002c6780*)(p + 84))->i |= 1;
    ((UA_002c6780*)(p + 144))->f = 65.0f;
    ((UA_002c6780*)(p + 88))->f = 60.0f;
}
#undef QCOPYS_2c6780
}

// ---- 002c6850 / 002c6880 / 002c68b0: derived dtor D2, D1 and D0 (never written before)
namespace n002c6850 {
extern u8 worldmap_camera_vtable[] asm("worldmap_camera_vtable");
extern u8 worldmap_obj_camera_vtable[] asm("worldmap_obj_camera_vtable");
extern u8* worldmap_obj_camera_instance asm("worldmap_obj_camera_instance");
void func_00105110(u8*) asm("func_00105110");  // operator delete
static inline void Dtor(u8* p) {
    *(u8**)p = worldmap_obj_camera_vtable;
    u8* s = worldmap_obj_camera_instance;
    worldmap_obj_camera_instance = (s == p) ? 0 : s;
    *(u8**)p = worldmap_camera_vtable;
}
void func_002c6850(u8* p) asm("func_002c6850");
void func_002c6850(u8* p) { Dtor(p); }
void func_002c6880(u8* p) asm("func_002c6880");
void func_002c6880(u8* p) { Dtor(p); }
void func_002c68b0(u8* p) asm("func_002c68b0");
void func_002c68b0(u8* p) { Dtor(p); func_00105110(p); }
}

// ---- 002c68f0: derived Update, world map camera target (from batch_w3771.cpp, partial asm)
namespace n002c68f0 {
struct W1636V4 {
    f32 x, y, z, w;
    W1636V4() {}
    W1636V4(const W1636V4& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    W1636V4& operator=(const W1636V4& o) { if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); return *this; }
    W1636V4& operator=(const struct W1636V4L& o);
} __attribute__((aligned(16)));
struct W1636V4L { f32 x, y, z, w; } __attribute__((aligned(16)));
inline W1636V4& W1636V4::operator=(const W1636V4L& o) { if ((void*)this != (void*)&o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); return *this; }
static inline W1636V4L W1636Lerp(const W1636V4& a, const W1636V4& b, f32 t) {
    W1636V4L r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tmfc1 $8, %3\n\tqmtc2 $8, $vf3\n\tvaddw.x $vf4, $vf0, $vf0w\n\tvsub.x $vf4, $vf4, $vf3\n\tvmulax.wxyz ACC, $vf2, $vf3x\n\tvmaddx.wxyz $vf1, $vf1, $vf4x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "r"(&b), "f"(t) : "$8", "memory");
    return r;
}
static inline W1636V4 operator-(const W1636V4& a, const W1636V4& b) {
    W1636V4 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline W1636V4 operator+(const W1636V4& a, const W1636V4& b) {
    W1636V4 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline f32 W1636Clamp(f32 v, f32 lo, f32 hi) {
    if (v < lo) return lo;
    if (hi < v) return hi;
    return v;
}
static inline W1636V4 W1636LerpV(const W1636V4& a, const W1636V4& b, f32 t) {
    W1636V4 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tmfc1 $8, %3\n\tqmtc2 $8, $vf3\n\tvaddw.x $vf4, $vf0, $vf0w\n\tvsub.x $vf4, $vf4, $vf3\n\tvmulax.wxyz ACC, $vf2, $vf3x\n\tvmaddx.wxyz $vf1, $vf1, $vf4x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "r"(&b), "f"(t) : "$8", "memory");
    return r;
}
struct W1636Cam {
    u8 pad[16];
    W1636V4 a0;    // 16
    W1636V4 b0;    // 32
    W1636V4 a1;    // 48
    W1636V4 b1;    // 64
    f32 f80;
    u32 flags;
    f32 t;
    f32 dur;
    void* obj;     // 96
    u8 pad100[44];
    f32 f144;
};
struct W1636Flags { u8 state; u8 pad[2]; u8 bits; };
static inline bool W1636Ready(W1636Flags* f) { return f->state >= 2 && !(f->bits & 2); }
extern W1636V4 D_01e2bdc0 asm("D_01e2bdc0");
extern W1636V4 D_01e2bdd0 asm("D_01e2bdd0");
extern W1636V4 D_01e2bde0 asm("D_01e2bde0");
extern W1636V4 D_01e2bdf0 asm("D_01e2bdf0");
extern W1636V4 D_01e2be00 asm("D_01e2be00");
s32 YS__OBJ__is_exist(void*) asm("YS__OBJ__is_exist");
W1636V4* YS__OBJ__get_pos(void*) asm("YS__OBJ__get_pos");  // obj_get_attach_or_alt
W1636Flags* table_entry_ptr_b(s32) asm("table_entry_ptr_b");  // table_entry_ptr_b
void* YS__OBJ__SearchByEntry(s32) asm("YS__OBJ__SearchByEntry");
f32 sinf(f32) asm("sinf");
s32 worldmap__Camera__update(W1636Cam*) asm("worldmap__Camera__update");

// Worldmap camera target update (blends the a/b offsets by distance to object 1110 and by depth).
// The second lerp takes sinf() in its argument list: the inlined parameter b (= &a) is set before
// the call, gets s0 in local-alloc and is later rewritten to the frame address, so s0 is saved but
// unused as in the original. Register pin left: the clamp floor in $f0.
s32 worldmap__ObjCamera__update(W1636Cam* pp) asm("worldmap__ObjCamera__update");
s32 worldmap__ObjCamera__update(W1636Cam* pp)
{
    W1636Cam* p = pp;
    if (!YS__OBJ__is_exist(pp->obj)) return 0;

    W1636V4 pos = *YS__OBJ__get_pos(p->obj);
    if (pos.z < -14000.0f) pos.z = -14000.0f;
    W1636V4 a;
    W1636V4 b;
    if (W1636Ready(table_entry_ptr_b(18))) {
        W1636V4 d = *YS__OBJ__get_pos(YS__OBJ__SearchByEntry(1110)) - pos;
        d.y = 0.0f;
        f32 len;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0" : "=f"(len) : "r"(&d) : "$8", "memory");
        register f32 lo asm("$f0") = d.y;
        f32 t = W1636Clamp((len - 5000.0f) / 8000.0f, lo, 1.0f);
        f32 s = sinf(t * 3.1415927f * 0.5f);
        a = W1636Lerp(D_01e2bdf0, D_01e2bdd0, s);
        b = W1636Lerp(D_01e2bde0, D_01e2bdc0, s);
    } else {
        a = D_01e2bdd0;
        b = D_01e2bdc0;
    }
    if (pos.z < -8000.0f) {
        f32 t = W1636Clamp((pos.z - -14000.0f) / 6000.0f, 0.0f, 1.0f);
        a = W1636LerpV(D_01e2be00, a, sinf(t * 3.1415927f * 0.5f));
    }
    p->a1 = pos + a;
    p->b1 = pos + b;
    p->f80 = p->f144 * 0.017453292f;
    worldmap__Camera__update(p);
    return 1;
}
}

// ---- 002c6c60: create the target and register it (from auto80_199_queue.cpp)
namespace n002c6c60 {
u32 func_001050d8(...) asm("func_001050d8");
u32 func_002c6218() asm("func_002c6218");
u32 worldmap__CameraManager__append(...) asm("worldmap__CameraManager__append");
void worldmap__ObjCamera__ctor_2(u32, u32, u32) asm("worldmap__ObjCamera__ctor_2");
// Creates a world map camera target object and adds it to the world map camera manager.
void worldmap__ObjCamera__create(u32 a0, u32 a1) asm("worldmap__ObjCamera__create");
void worldmap__ObjCamera__create(u32 a0, u32 a1) {
    u32 s1 = a0;
    u32 s2 = a1;

    u32 camera = func_001050d8(160);
    worldmap__ObjCamera__ctor_2(camera, s1, s2);

    u32 manager = func_002c6218();
    worldmap__CameraManager__append(manager, 0, camera);
}
}

// ---- 002c6cc8: instance getter (never written before)
namespace n002c6cc8 {
extern u8* worldmap_obj_camera_instance asm("worldmap_obj_camera_instance");
u8* func_002c6cc8() asm("func_002c6cc8");
u8* func_002c6cc8() { return worldmap_obj_camera_instance; }
}

// ---- 002c6cd8: static initializer for five vectors (from batch_w284.cpp)
namespace n002c6cd8 {
struct V4w284 { f32 x, y, z, w; };
static inline void set4w284(V4w284* v, f32 x, f32 y, f32 z, f32 w) { v->x = x; v->y = y; v->z = z; v->w = w; }
extern V4w284 D_01e2bdc0 asm("D_01e2bdc0");
extern V4w284 D_01e2bdd0 asm("D_01e2bdd0");
extern V4w284 D_01e2bde0 asm("D_01e2bde0");
extern V4w284 D_01e2bdf0 asm("D_01e2bdf0");
extern V4w284 D_01e2be00 asm("D_01e2be00");
// World map camera static init: sets the default camera target and eye positions.
void worldmap__Camera__static_init_body(u32, u32, u32, u32) asm("_Z34worldmap__Camera__static_init_bodyjjjj");
void worldmap__Camera__static_init_body(u32 a, u32 b, u32, u32) {
    if (b == 0xffff && a == 1) { f32 z = 0.0f; set4w284(&D_01e2bdc0, z, -500.0f, z, 1.0f); }
    if (b == 0xffff && a == 1) set4w284(&D_01e2bdd0, 0.0f, -2300.0f, -3000.0f, 1.0f);
    if (b == 0xffff && a == 1) set4w284(&D_01e2bde0, 0.0f, -1760.0f, -3180.0f, 1.0f);
    if (b == 0xffff && a == 1) set4w284(&D_01e2bdf0, 0.0f, -790.0f, -8580.0f, 1.0f);
    if (b == 0xffff && a == 1) set4w284(&D_01e2be00, 0.0f, -2500.0f, -2000.0f, 1.0f);
}
}

// ---- 002c6e78 / 002c6e98: _GLOBAL__I_ stub (from tiny_wrappers_more.cpp) and _GLOBAL__D_ stub (never written)
namespace n002c6e78 {
u32 worldmap__Camera__static_init_body(u32, u32, u32, u32) asm("_Z34worldmap__Camera__static_init_bodyjjjj");
u32 worldmap__Camera__static_init(u32 a0, u32 a1, u32 a2, u32 a3) asm("worldmap__Camera__static_init");
u32 worldmap__Camera__static_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    return worldmap__Camera__static_init_body(0x00000001u, 0x0000ffffu, a2, a3);
}
u32 func_002c6e98(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_002c6e98");
u32 func_002c6e98(u32 a0, u32 a1, u32 a2, u32 a3) {
    return worldmap__Camera__static_init_body(0, 0x0000ffffu, a2, a3);
}
}
