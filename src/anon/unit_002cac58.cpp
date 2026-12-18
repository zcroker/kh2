/*
 * System overview: Worldmap::CloseUpCamera (C2/C1 ctor, update, D2/D1/D0, start, end), the static
 *   init of its two angles and the _GLOBAL__I_ stub.
 * Classes: worldmap::CloseUpCamera (3).
 * Functions: worldmap::CloseUpCamera::end, worldmap::CloseUpCamera::CloseUpCamera,
 *   worldmap::CloseUpCamera::dtor_delete, func_002cac58, func_002cb070, func_002cb090,
 *   func_002cb0a8, func_002cb0e8.
 * Uses: worldmap::CameraManager, worldmap::Camera, YS::TARGET, worldmap::CloseUpCamera, kn,
 *   to_161f48_arg1, worldmap_camera_vtable, worldmap_close_up_camera_vtable.
 */
// Linked unit 0x2cac58-0x2cb200: worldmap::CloseUpCamera (C2/C1 ctor, update, D2/D1/D0, start, end),
// the static init of its two angles and the _GLOBAL__I_ stub. The vtable (0x361e60), the instance
// pointer (0x361e50) and the angles (.bss 0x1e2be10) stay retail data.
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"

// ---- 002cac58: C2 copy of the ctor at 0x2cae60 (never written before). It inlines the member
// ctor at +84 (one zero store) where C1 calls the out-of-line copy 0x31cc28.
namespace n002cac58 {
struct VecE {
    f32 x, y, z, w;
    VecE() {}
    VecE(f32 a, f32 b, f32 c, f32 e) { x = a; y = b; z = c; w = e; }
    VecE operator+(const VecE& o) const {
        VecE r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(this), "r"(&o) : "memory");
        return r;
    }
    VecE operator*(f32 s) const {
        VecE r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(this), "f"(s) : "$8", "memory");
        return r;
    }
    VecE& operator=(const VecE& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct PairE { VecE a; VecE b; };
struct ObjE { void* vt; u8 pad[44]; VecE p48; VecE p64; f32 f50; u8 m84[8]; f32 f5c; f32 f60; };
extern u8 worldmap_camera_vtable[] asm("worldmap_camera_vtable");
extern u8 worldmap_close_up_camera_vtable[] asm("worldmap_close_up_camera_vtable");
extern ObjE* worldmap_close_up_camera_instance asm("worldmap_close_up_camera_instance");
extern f32 D_01e2be10 asm("D_01e2be10");
extern f32 D_01e2be14 asm("D_01e2be14");
void func_0031cc28(void*) asm("func_0031cc28");
void worldmap__Camera__initialize(ObjE*) asm("worldmap__Camera__initialize");
void YS__TARGET__make_camera_collision(s32*, PairE*) asm("YS__TARGET__make_camera_collision");
s32 kn__getProjection(s32) asm("kn__getProjection");
f32 func_001070a0(s32) asm("func_001070a0");
s32 func_0016a020(s32) asm("func_0016a020");
void to_161f48_arg1(f32) asm("to_161f48_arg1");
static inline f32 normE(VecE* v) {
    f32 len;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)\n\t.set reorder"
        : "=f"(len) : "r"(v) : "$8", "memory");
    return len;
}

// Constructor of the world map close-up camera (second copy): sets up the camera,
// collision, projection and start position and angle.
void func_002cac58(ObjE* self, s32* a1, VecE* a2, f32 f) asm("func_002cac58");
void func_002cac58(ObjE* self, s32* a1, VecE* a2, f32 f) {
    PairE pr;
    f32 z0 = 0.0f;
    VecE d;
    VecE v;
    *(u32*)self->m84 = 0;
    self->vt = worldmap_camera_vtable;
    *(u32*)&self->f5c = 0;
    worldmap__Camera__initialize(self);
    *(u32*)&pr.a.w = 0;
    self->vt = worldmap_close_up_camera_vtable;
    worldmap_close_up_camera_instance = self;
    YS__TARGET__make_camera_collision(a1, &pr);
    d.x = z0;
    d.y = -pr.a.z;
    d.z = -pr.a.y;
    d.w = z0;
    f32 len = normE(&d);
    f32 s = len * a2->z;
    f32 k = s / func_001070a0(kn__getProjection(1));
    v.x = a2->x * k;
    v.y = a2->y * k;
    v.z = z0;
    v.w = z0;
    VecE& r = (self->p64 = pr.b + v);
    self->p48 = r + d * s;
    self->p48.x -= a2->x * k;
    if (func_0016a020(*a1) == 1110) self->f60 = D_01e2be14; else self->f60 = D_01e2be10;
    if (f == 0.0f) to_161f48_arg1(8.0f);
    self->f5c = f;
}
}  // namespace n002cac58

// ---- 002cae60 (from batch_w2000_nsa.cpp)
namespace n002cae60 {
struct VecE {
    f32 x, y, z, w;
    VecE() {}
    VecE(f32 a, f32 b, f32 c, f32 e) { x = a; y = b; z = c; w = e; }
    VecE operator+(const VecE& o) const {
        VecE r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(this), "r"(&o) : "memory");
        return r;
    }
    VecE operator*(f32 s) const {
        VecE r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(this), "f"(s) : "$8", "memory");
        return r;
    }
    VecE& operator=(const VecE& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct PairE { VecE a; VecE b; };
struct ObjE { void* vt; u8 pad[44]; VecE p48; VecE p64; f32 f50; u8 m84[8]; f32 f5c; f32 f60; };
extern u8 worldmap_camera_vtable[] asm("worldmap_camera_vtable");
extern u8 worldmap_close_up_camera_vtable[] asm("worldmap_close_up_camera_vtable");
extern ObjE* worldmap_close_up_camera_instance asm("worldmap_close_up_camera_instance");
extern f32 D_01e2be10 asm("D_01e2be10");
extern f32 D_01e2be14 asm("D_01e2be14");
void func_0031cc28(void*) asm("func_0031cc28");
void worldmap__Camera__initialize(ObjE*) asm("worldmap__Camera__initialize");
void YS__TARGET__make_camera_collision(s32*, PairE*) asm("YS__TARGET__make_camera_collision");
s32 kn__getProjection(s32) asm("kn__getProjection");
f32 func_001070a0(s32) asm("func_001070a0");
s32 func_0016a020(s32) asm("func_0016a020");
void to_161f48_arg1(f32) asm("to_161f48_arg1");
static inline f32 normE(VecE* v) {
    f32 len;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)\n\t.set reorder"
        : "=f"(len) : "r"(v) : "$8", "memory");
    return len;
}

// Constructor of the world map close-up camera: sets up its camera, collision,
// projection and the start position and angle.
void worldmap__CloseUpCamera__CloseUpCamera(ObjE* self, s32* a1, VecE* a2, f32 f) asm("worldmap__CloseUpCamera__CloseUpCamera");
void worldmap__CloseUpCamera__CloseUpCamera(ObjE* self, s32* a1, VecE* a2, f32 f) {
    PairE pr;
    f32 z0 = 0.0f;
    VecE d;
    VecE v;
    self->vt = worldmap_camera_vtable;
    func_0031cc28(self->m84);
    *(u32*)&self->f5c = 0;
    worldmap__Camera__initialize(self);
    *(u32*)&pr.a.w = 0;
    self->vt = worldmap_close_up_camera_vtable;
    worldmap_close_up_camera_instance = self;
    YS__TARGET__make_camera_collision(a1, &pr);
    d.x = z0;
    d.y = -pr.a.z;
    d.z = -pr.a.y;
    d.w = z0;
    f32 len = normE(&d);
    f32 s = len * a2->z;
    f32 k = s / func_001070a0(kn__getProjection(1));
    v.x = a2->x * k;
    v.y = a2->y * k;
    v.z = z0;
    v.w = z0;
    VecE& r = (self->p64 = pr.b + v);
    self->p48 = r + d * s;
    self->p48.x -= a2->x * k;
    self->f60 = func_0016a020(*a1) == 1110 ? D_01e2be14 : D_01e2be10;
    if (f == 0.0f) to_161f48_arg1(8.0f);
    self->f5c = f;
}
}  // namespace n002cae60

// ---- 002cb070: per-frame update: copy the target fov, then the base camera update (never written before)
namespace n002cb070 {
struct NoTail { ~NoTail() {} };
s32 worldmap__Camera__update(u8*) asm("worldmap__Camera__update");
// World map close up camera update: copies its target value then runs the base camera update.
void func_002cb070(u8* p) asm("func_002cb070");
void func_002cb070(u8* p) {
    NoTail nt;
    n002cae60::ObjE* o = (n002cae60::ObjE*)p;
    o->f50 = o->f60;
    worldmap__Camera__update(p);
}
}  // namespace n002cb070

// ---- 002cb090 / 002cb0a8: D2 / D1 dtors (never written before; the D0 at 0x2cb0c0 without the free)
namespace n002cb090 {
extern u8 worldmap_close_up_camera_instance asm("worldmap_close_up_camera_instance");
extern u8 worldmap_camera_vtable asm("worldmap_camera_vtable");
void func_002cb090(u32 self) asm("func_002cb090");
void func_002cb090(u32 self) {
    *(u32*)((u32)((u32)&worldmap_close_up_camera_instance)) = (u32)(0x00000000u);
    *(u32*)((u32)(self) + 0u) = (u32)((u32)&worldmap_camera_vtable);
}
void func_002cb0a8(u32 self) asm("func_002cb0a8");
void func_002cb0a8(u32 self) {
    *(u32*)((u32)((u32)&worldmap_close_up_camera_instance)) = (u32)(0x00000000u);
    *(u32*)((u32)(self) + 0u) = (u32)((u32)&worldmap_camera_vtable);
}
}  // namespace n002cb090

// ---- 002cb0c0 (from tiny_wrappers_more80_relaxed.cpp)
namespace n002cb0c0 {
u32 func_00105110(u32, u32, u32, u32) asm("func_00105110");
extern u8 worldmap_close_up_camera_instance asm("worldmap_close_up_camera_instance");
extern u8 worldmap_camera_vtable asm("worldmap_camera_vtable");


// World map close up camera deleting destructor: forgets the instance, sets the base vtable and frees it.
u32 worldmap__CloseUpCamera__dtor_delete(u32 self, u32 a1, u32 a2, u32 a3) asm("worldmap__CloseUpCamera__dtor_delete");
u32 worldmap__CloseUpCamera__dtor_delete(u32 self, u32 a1, u32 a2, u32 a3) {
    *(u32*)((u32)((u32)&worldmap_close_up_camera_instance)) = (u32)(0x00000000u);
    *(u32*)((u32)(self) + 0u) = (u32)((u32)&worldmap_camera_vtable);
    return func_00105110(self, a1, a2, a3);
}
}  // namespace n002cb0c0

// ---- 002cb0e8 (from auto80_199_queue.cpp)
namespace n002cb0e8 {


// Starts a world map close-up camera on an object and adds it to the camera manager.
void func_002cb0e8(u32 a0, u32 a1, f32 a2) asm("func_002cb0e8");
void func_002cb0e8(u32 a0, u32 a1, f32 a2) {
    u32 s1 = a0;
    u32 s2 = a1;
    f32 f20 = a2;

    func_002cb160(s1);

    u32 camera = func_001050d8(112);
    worldmap__CloseUpCamera__CloseUpCamera(f20, camera, s1, s2);

    u32 manager = func_002c6218();
    worldmap__CameraManager__append(manager, 2, camera);
}
}  // namespace n002cb0e8

// ---- 002cb160: worldmap::CloseUpCamera::end (from batch_w5.cpp)
namespace n002cb160 {
u32 func_002c6218(void) asm("func_002c6218");
void worldmap__CameraManager__remove(u32, u32) asm("worldmap__CameraManager__remove");
void worldmap_closeup_end(void) asm("_ZN8worldmap13CloseUpCamera3endEv");
void worldmap_closeup_end(void) {
    worldmap__CameraManager__remove(func_002c6218(), 2);
}
}  // namespace n002cb160

// ---- 002cb188: static init of the two close-up angles (65 and 105 degrees) (from batch_w51.cpp)
namespace n002cb188 {
extern f32 D_01e2be10 asm("D_01e2be10");
extern f32 D_01e2be14 asm("D_01e2be14");
void worldmap__CloseUpCamera__static_init_body(u32, u32, u32, u32) asm("_Z41worldmap__CloseUpCamera__static_init_bodyjjjj");
void worldmap__CloseUpCamera__static_init_body(u32 a, u32 b, u32, u32) {
    if (b == 0xffff && a == 1) D_01e2be10 = 1.1344639f;
    if (b == 0xffff && a == 1) D_01e2be14 = 1.8325956f;
}
}  // namespace n002cb188

// ---- 002cb1e0 (from tiny_wrappers_more.cpp)
namespace n002cb1e0 {
u32 worldmap__CloseUpCamera__static_init_body(u32, u32, u32, u32) asm("worldmap__CloseUpCamera__static_init_body");


u32 worldmap__CloseUpCamera__static_init(u32 a0, u32 a1, u32 a2, u32 a3) asm("worldmap__CloseUpCamera__static_init");
u32 worldmap__CloseUpCamera__static_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    return worldmap__CloseUpCamera__static_init_body(0x00000001u, 0x0000ffffu, a2, a3);
}
}  // namespace n002cb1e0

