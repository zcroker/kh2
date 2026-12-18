/*
 * System overview: HUD helper sprites, the lock-on mark and flat textured quads (dk::LockOn,
 *   dk::CIRCLE_MASK, dk::Ft4Base, dk::Ft4).
 * What it does in the game: the lock-on mark shows on the targeted enemy; circle masks and follow
 *   sprites track another sprite on screen; Ft4 sprites are flat four-point quads whose GS packets
 *   (GIF tag, colours, UVs, corner positions) are built here.
 * Main functions: the lock-on mark constructor and dk__LockOn__start, dk__CIRCLE_MASK__create and
 *   its draw, dk__Ft4Base__createPacket/calcRot/calcXYZ, Ft4Base::setGsUV, the dk::Ft4 constructors
 *   and drawPacket.
 * Globals: the dk::OBJ2D, dk::Sprite, dk::Sprite3D and dk::LockOn vtables.
 * Connections: the sprite classes in unit_00138480.cpp.
 * Struct layouts: src/anon/unit_0013dfb8_structs.hpp.
 */
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../kn/fvector.hpp"
#include "tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../harata/libdk/lockon.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../tozawa/dbg_smenu.hpp"
#include "../harata/libdk/objcamera.hpp"
#include "unit_0013dfb8_structs.hpp"

#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")

// ---- 0013dfb8 from src/anon/auto80_199_queue.cpp
namespace n0013dfb8 {
// Lock-on mark constructor: sets up the four-point sprite size, centre and colour.
void func_0013dfb8(u32 a0) asm("_Z13func_0013dfb8j");
void func_0013dfb8(u32 a0) {
    func_001391c8(a0);
    u32 s0 = a0 + 32;
    func_0013ee38(s0, 4);
    ((dk::Ft4Base*)s0)->setRot(0.0f);
    func_0013ee18(s0, 0x00032001u);
    func_0014b208(s0, 50, 120);
    ((dk::Ft4Base*)s0)->setCenterXY(-25, -60);
}
}  // namespace n0013dfb8

// ---- 0013e028 gap (SECTOR_MASK draw)
namespace n0013e028 {
void GetActiveXY(u8*, s32*, s32*) asm("_ZN2YI8SEQUENCE11GetActiveXYEPiS1_");
void getPos(u8*, s32*, s32*) asm("_ZN2dk6Sprite6getPosERiS1_");
void getOfs(u8*, s16*, s16*) asm("dk__RectParamBase__getXY");
void setXY(u8*, s16, s16) asm("_ZN2dk13RectParamBase5setXYEss");
void draw(u8*) asm("dk__Ft4__drawPacket");
// Draws a 2D HUD sprite that follows a target sprite: if a target is set, places the
// sprite at the target's position plus its active sequence point and its own offset,
// then draws it.
void func_0013e028(u8* o) asm("func_0013e028");
void func_0013e028(u8* o) {
    s16 x, y;
    s32 a, b, c, d;
    if (*(u8**)(o + 320)) {
        GetActiveXY(*(u8**)(o + 320) + 24, &a, &b);
        getPos(*(u8**)(o + 320), &c, &d);
        s32 px = c + a;
        s32 py = d + b;
        x = 0;
        y = 0;
        getOfs(o + 32, &x, &y);
        px += x;
        py += y;
        setXY(o + 32, px, py);
    }
    draw(o + 32);
}
}  // namespace n0013e028

// ---- 0013e0f8 from src/anon/batch_w89.cpp
namespace n0013e0f8 {
void func_001391c8(u8*, u32, u32) asm("func_001391c8");
void func_0013ee38(u8*, u32) asm("func_0013ee38");
void func_0013edd0(u8*, f32) asm("func_0013edd0");
void func_0013ee18(u8*, u32) asm("func_0013ee18");
void func_0014b208(u8*, s32, s32) asm("func_0014b208");
void func_0013ede0(u8*, s32, s32) asm("func_0013ede0");
void func_0014b5e0(u8*, u32) asm("func_0014b5e0");
void func_0014b618(u8*, u32) asm("func_0014b618");
// Creates a circle mask sprite: a full circle (mode 0) or a smaller offset one with an
// extra frame.
void dk__CIRCLE_MASK__create(u8* o, u32 a1, u32 mode, u32 a3) asm("dk__CIRCLE_MASK__create");
void dk__CIRCLE_MASK__create(u8* o, u32 a1, u32 mode, u32 a3) {
    func_001391c8(o, a1, a3);
    ((CircleMaskFields*)o)->mode = mode;
    u8* s = o + 32;
    func_0013ee38(s, 4);
    func_0013edd0(s, 0.0f);
    func_0013ee18(s, 0x32001);
    if (!mode) { func_0014b208(s, 100, 100); return; }
    func_0014b208(s, 64, 64);
    func_0013ede0(s, -32, -32);
    func_0014b5e0(o + 320, 6);
    func_0014b618(o + 320, 0x32001);
    func_0014b208(o + 320, 64, 64);
}
}  // namespace n0013e0f8

// ---- 0013e1c8 gap (draw with optional second rect)
namespace n0013e1c8 {
void GetActiveXY(u8*, s32*, s32*) asm("_ZN2YI8SEQUENCE11GetActiveXYEPiS1_");
void getPos(u8*, s32*, s32*) asm("_ZN2dk6Sprite6getPosERiS1_");
void getOfs(u8*, u16*, u16*) asm("dk__RectParamBase__getXY");
void setXY(u8*, s16, s16) asm("_ZN2dk13RectParamBase5setXYEss");
void draw(u8*) asm("dk__Ft4__drawPacket");
void draw2(u8*) asm("dk__Rect__drawPacket");
// Draws a circle mask that follows a target sprite: places it at the target's position
// plus its active point; in mode 1 a second layer (at 0x140) is moved by its own offset
// and drawn too.
void func_0013e1c8(u8* o) asm("func_0013e1c8");
void func_0013e1c8(u8* o) {
    u16 x, y;
    s32 a, b, c, d;
    CircleMaskFields* m = (CircleMaskFields*)o;
    if (m->target) {
        GetActiveXY(m->target + 24, &a, &b);
        getPos(m->target, &c, &d);
        s32 px = c + a;
        s32 py = d + b;
        setXY(o + 32, px, py);
        if (m->mode == 1) {
            getOfs(o + 320, &x, &y);
            setXY(o + 320, x + px, y + py);
        }
    }
    draw(o + 32);
    if (m->mode == 1) draw2(o + 320);
}
}  // namespace n0013e1c8

// ---- 0013e2d8 from src/anon/batch_w59.cpp
namespace n0013e2d8 {
u32 func_0013a7e8(u32) asm("func_0013a7e8");
void dk__Sprite__create(u8*, u32, u32, u32, u32, u32) asm("dk__Sprite__create");
void func_00139598(u8*) asm("func_00139598");
void dk__Obj2D__setLocalPause(u8*) asm("dk__Obj2D__setLocalPause");
// Lock-on marker start: creates its two sprites (sprite 4000) at the given place.
void dk__LockOn__start(u8* p, u32 a, u32 b) asm("dk__LockOn__start");
void dk__LockOn__start(u8* p, u32 a, u32 b) {
    ((DkLockOn*)p)->field_1b4 = a;
    dk__Sprite__create(p, 4000, func_0013a7e8(0), b, a, 17);
    dk__Sprite__create(p + 448, 4000, func_0013a7e8(0), b, 20, 17);
    func_00139598(p + 448);
    dk__Obj2D__setLocalPause(p + 448);
}
}  // namespace n0013e2d8

// ---- 0013e378 gap (pool free)
namespace n0013e378 {
struct Elem { u8 d[896]; };
struct Pool { Elem e[9]; s32 free[9]; s32 n; };
extern Pool* dk_lockon_pool asm("dk_lockon_pool");
// Gives an element back to its pool.
void func_0013e378(Elem* p) asm("func_0013e378");
void func_0013e378(Elem* p) {
    Pool* pool = dk_lockon_pool;
    s32 i = p - pool->e;
    pool->free[pool->n++] = i;
}
}  // namespace n0013e378

// ---- 0013e3b0 from src/anon/batch_w48.cpp
namespace n0013e3b0 {
struct Vq {
    f32 x, y, z, w;
    Vq() {}
    Vq(const Vq& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    Vq& operator=(const Vq& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
void dk__Sprite3D__setPos(void*, Vq) asm("dk__Sprite3D__setPos");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void dk__LockOn__setPos(u8* o, Vq* v) asm("dk__LockOn__setPos");
void dk__LockOn__setPos(u8* o, Vq* v) {
    dk__Sprite3D__setPos(o, *v);
    if (dk_obj2d_is_registered(o + 448)) dk__Sprite3D__setPos(o + 448, *v);
}
}  // namespace n0013e3b0

// ---- 0013e410 gap
namespace n0013e410 {
// Sets the lock-on mark sprite scale to field_1b0 * 1e-5 + 0.4, clamped to 0.5-1.0 (field_1b0 is
// probably the target distance).
void func_0013e410(DkLockOn* o) asm("func_0013e410");
void func_0013e410(DkLockOn* o) {
    f32 v = (f32)o->field_1b0 * 1e-05f + 0.4f;
    if (v > 1.0f) v = 1.0f;
    if (v < 0.5f) v = 0.5f;
    o->sprite.scale = v;
}
}  // namespace n0013e410

// ---- 0013e470 from src/anon/tiny_auto80_queue.cpp
namespace n0013e470 {
u32 dk__Sprite3D__update(...) asm("dk__Sprite3D__update");
u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
// Lock-on marker update: updates the sprite, then copies its scale to the second marker sprite if it is shown.
void dk__LockOn__update(u32 a0) asm("_Z18dk__LockOn__updatej");
void dk__LockOn__update(u32 a0) {
    u32 base = a0;
    dk__Sprite3D__update(a0);
    u32 dst = (u32)((s32)base + (448));
    if (dk_obj2d_is_registered(dst) != 0u) {
        ((DkLockOn*)dst)->sprite.scale = ((DkLockOn*)base)->sprite.scale;
    }
}
}  // namespace n0013e470

// ---- 0013e4b8 from src/anon/batch_w47.cpp
namespace n0013e4b8 {
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
struct S13e { u8 pad[388]; s32 f388; u8 pad2[56]; u8 sub[16]; };
void func_00138c10(void*, s32) asm("func_00138c10");
void func_00139510(void*) asm("func_00139510");
// Ends the lock-on mark: plays its closing animation and hides its child sprite.
void dk__LockOn__end(S13e* p) asm("dk__LockOn__end");
void dk__LockOn__end(S13e* p) {
    if (!dk_obj2d_is_registered(p)) return;
    func_00138c10(p, p->f388 - 1);
    if (dk_obj2d_is_registered(p->sub)) func_00139510(p->sub);
}
}  // namespace n0013e4b8

// ---- 0013e520 from src/anon/auto80_199_queue.cpp
namespace n0013e520 {
// Pauses or resumes the sprite at offset 448: with `a1` 1 it is shown and unpaused,
// otherwise hidden and paused.
void func_0013e520(u32 a0, u32 a1) asm("_Z13func_0013e520jj");
void func_0013e520(u32 a0, u32 a1) {
    u32 s0 = a0 + 448;
    u32 s1 = a1 & 0xFF;

    if (dk_obj2d_is_registered(s0) == 0) {
        return;
    }

    if (s1 == 1) {
        func_001395a8(s0);
        dk__Obj2D__resetLocalPause(s0);
    } else {
        func_00139598(s0);
        dk__Obj2D__setLocalPause(s0);
    }
}
}  // namespace n0013e520

// ---- 0013e5a8 from src/anon/batch_w46.cpp
namespace n0013e5a8 {
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void func_00139510(void*) asm("func_00139510");
void lockon_pool_start(u32) asm("lockon_pool_start");
struct O13e { void (**vt)(O13e*); u8 pad[432]; u32 f1b4; u32 pad2[2]; u8 sub[16]; };
static inline void upd13e(u8* s) { if (dk_obj2d_is_registered(s)) func_00139510(s); }
// Changes the lock-on target: updates the mark and starts its effect.
void dk__LockOn__change(O13e* p) asm("dk__LockOn__change");
void dk__LockOn__change(O13e* p) {
    if (dk_obj2d_is_registered(p)) p->vt[5](p);
    upd13e(p->sub);
    lockon_pool_start(p->f1b4);
}
}  // namespace n0013e5a8

// ---- 0013e610 from src/anon/batch_w47.cpp
namespace n0013e610 {
struct Pool13e { u8 pad[8064]; s32 free[9]; s32 n; };
struct G13e { u32 v; };
extern u8* dk_lockon_pool asm("dk_lockon_pool");
extern G13e D_003486a0 asm("D_003486a0");
void dk__LockOn__start(u8*, u32, u32) asm("dk__LockOn__start");
// Takes a lock-on marker from the free pool and starts it on a target.
u8* lockon_pool_start(u32 a) asm("lockon_pool_start");
u8* lockon_pool_start(u32 a) {
    Pool13e* p = (Pool13e*)dk_lockon_pool;
    s32 n = p->n - 1;
    p->n = n;
    u8* r = (u8*)p + p->free[n] * 896;
    dk__LockOn__start(r, a, D_003486a0.v + 32);
    return r;
}
}  // namespace n0013e610

// ---- 0013e678 from src/harata/libdk/lockon.cpp
namespace dk {
extern u32 D_003486a0 asm("D_003486a0");
void* LockOn::getYIImage() {
    u32 p = D_003486a0;
    return (void*)((s32)p + 32);
}
}  // namespace dk

// ---- 0013e688 from src/anon/batch_w3710_nsa.cpp
namespace n0013e688 {
struct Heap;
struct HeapVT { void* (*alloc)(Heap*, u32, s32); };
struct Heap { HeapVT* vt; };
struct Sys { u8 pad[0x14]; Heap* heap; };
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
void func_0031a838(void*) asm("func_0031a838");
void func_00239700(void*) asm("func_00239700");
void* func_001050c8(void) asm("func_001050c8");
u8* func_001063c0(u32, void*) asm("func_001063c0");
void func_002361a0(void*) asm("func_002361a0");
s32 func_0013a7d0(s32) asm("func_0013a7d0");
void dk__SpriteImage__create(void*, s32, s32, s32) asm("dk__SpriteImage__create");
void func_0013e890(void) asm("func_0013e890");
extern u32 dk_sprite3d_vtable[] asm("dk_sprite3d_vtable");
extern u32 dk_lock_on_vtable[] asm("dk_lock_on_vtable");
extern u32 dk_sprite_image_vtable[] asm("dk_sprite_image_vtable");
extern u8* D_003486a0 asm("D_003486a0");
extern u8* dk_lockon_pool asm("dk_lockon_pool");
extern Sys* dk_obj2d_heap asm("dk_obj2d_heap");
// Initializes the lock-on cursor display: allocates its heap and creates the lock-on
// sprite images.
void dk__LockOn__init(void) asm("_Z16dk__LockOn__initv");
void dk__LockOn__init(void) {
    u8* p = func_001063c0(8112, func_001050c8());
    u8* q = p;
    u32* r = (u32*)(p + 12);
    for (s32 i = 8; i != -1; i--) {
        u32 ve60 = (u32)dk_sprite_vtable;
        u32 ve18 = (u32)dk_sprite3d_vtable;
        u32 vb0 = (u32)dk_lock_on_vtable;
        u32 vf98 = (u32)dk_obj2d_vtable;
        r[0] = 0;
        r[-3] = ve60;
        func_00239700(q + 24);
        r[105] = 0;
        r[-3] = vb0;
        r[109] = vf98;
        func_0031a838(q + 460);
        r[109] = ve60;
        func_00239700(q + 472);
        r[109] = ve18;
        r[217] = 0;
        q += 896;
        r += 224;
    }
    Sys** ap = &dk_obj2d_heap;
    for (s32 j = 0; j < 9; j++) ((s32*)(p + 8064))[j] = j;
    ((LockOnPoolFields*)p)->free_count = 9;
    dk_lockon_pool = p;
    Heap* hp = (*ap)->heap;
    u8* o = (u8*)hp->vt->alloc(hp, 448, 0);
    ((LockOnImageFields*)o)->field_c = 0;
    *(u32**)o = dk_sprite_image_vtable;
    func_002361a0(o + 32);
    D_003486a0 = o;
    dk__SpriteImage__create(D_003486a0, 3700, func_0013a7d0(0), 0);
    func_0013e890();
}
}  // namespace n0013e688

// ---- 0013e808 from src/anon/auto80_199_queue.cpp
namespace n0013e808 {
struct Vtbl { u32 f_0; u32 f_4; u32 f_8; u32 f_c; u32 f_10; };
// Frees the lock-on display: releases the main object and destroys the array of lock-on
// mark sprites.
void dk__LockOn__exit(void) asm("_Z16dk__LockOn__exitv");
void dk__LockOn__exit(void) {
    u32 p = D_003486a0;
    if (p != 0) {
        ((void (*)(u32))(((Vtbl*)*(u32*)p)->f_10))(p);
        D_003486a0 = 0;
    }

    u32 s1 = dk_lockon_pool;
    if (s1 != 0) {
        u32 s0 = s1 + 8064;
L0013e84c:
        if (s1 != s0) {
            s0 = s0 - 896;
            ((void (*)(u32))(((Vtbl*)*(u32*)s0)->f_c))(s0);
            goto L0013e84c;
        }

        func_00106420(s1);
        dk_lockon_pool = 0;
    }
}
}  // namespace n0013e808

// ---- 0013e890 from src/harata/libdk/lockon.cpp
namespace dk {
extern void Obj2D_showGroup(s32) asm("_ZN2dk5Obj2D9showGroupEi");
void LockOn::show() { Obj2D_showGroup(0x11); }
}  // namespace dk

// ---- 0013e8a8 from src/anon/tiny.cpp
namespace n0013e8a8 {
void dk__Obj2D__hideGroup(s32) asm("_Z20dk__Obj2D__hideGroupi");
void dk__LockOn__hide(BD_VALUE* bd) asm("_Z16dk__LockOn__hideP8BD_VALUE");
void dk__LockOn__hide(BD_VALUE* bd) { dk__Obj2D__hideGroup(17); }
}  // namespace n0013e8a8

// ---- 0013e8c0 from src/anon/tiny_auto80_solver.cpp
namespace n0013e8c0 {
u32 dk__Ft4Base__Ft4Base(u32) asm("_Z20dk__Ft4Base__Ft4Basej");
u32 dk__Ft4Base__createPacket(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z25dk__Ft4Base__createPacketjjjjjjjj");
void obj_init_fields_14b150(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z22obj_init_fields_14b150jjjjjjjj");
extern u8 dk_ft4_base_vtable asm("dk_ft4_base_vtable");
// Four-point sprite base constructor: clears its rotation and centre and builds its draw
// packet.
u32 dk__Ft4Base__Ft4Base(u32 a0) asm("_Z20dk__Ft4Base__Ft4Basej");
u32 dk__Ft4Base__Ft4Base(u32 a0) {
    u32 s0 = a0;
    ((u32(*)(u32))obj_init_fields_14b150)(a0);
    ((Ft4Fields*)s0)->rot = 0;
    ((Ft4Fields*)s0)->center_x = 0;
    ((Ft4Fields*)s0)->vtbl = &dk_ft4_base_vtable;
    ((Ft4Fields*)s0)->center_y = 0;
    return ((u32(*)(u32))dk__Ft4Base__createPacket)(s0);
}
}  // namespace n0013e8c0

// ---- 0013e900 from src/anon/auto200_999.cpp
namespace n0013e900 {
u32 dk__Ft4Base__createPacket(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z25dk__Ft4Base__createPacketjjjjjjjj");
void obj_init_fields_14b150(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z22obj_init_fields_14b150jjjjjjjj");
extern u8 dk_ft4_base_vtable asm("dk_ft4_base_vtable");
// Flat sprite (Ft4) constructor: sets up the base fields, clears the rotation and
// center, sets the vtable and builds the draw packet.
u32 dk__Ft4Base__Ft4Base_2(u32 a0) asm("_Z22dk__Ft4Base__Ft4Base_2j");
u32 dk__Ft4Base__Ft4Base_2(u32 a0) {
    u32 ft4Fields = a0;
    ((u32 (*)(u32))obj_init_fields_14b150)(a0);
    ((Ft4Fields*)ft4Fields)->rot = 0;
    ((Ft4Fields*)ft4Fields)->center_x = 0;
    ((Ft4Fields*)ft4Fields)->vtbl = &dk_ft4_base_vtable;
    ((Ft4Fields*)ft4Fields)->center_y = 0;
    return ((u32 (*)(u32))dk__Ft4Base__createPacket)(ft4Fields);
}
}  // namespace n0013e900

// ---- 0013e940 from src/anon/batch_w1820_nsa.cpp
namespace n0013e940 {
struct W1820Gs {
    u8 pad[4];
    u16 w, h;
    s16 x, y;
    u32 z;
    u8 b0, b1, b2, b3;
    u8 pad2[12];
    u64 g[22];
    u64 g2[2];
};
void dk__Ft4Base__calcXYZ(W1820Gs*) asm("dk__Ft4Base__calcXYZ");
// Builds the GS packet of a flat textured sprite (Ft4): GIF tag, colours and the corner
// XYZ positions.
void dk__Ft4Base__createPacket(W1820Gs* p) asm("dk__Ft4Base__createPacket");
void dk__Ft4Base__createPacket(W1820Gs* p)
{
    p->g[0] = 0x8000000000000001ULL;
    p->g[1] = 0xEEEEEEEEULL;
    p->g[2] = 0;
    p->g[3] = 0x3f;
    p->g[4] = 0x800d8;
    p->g[5] = 0x4c;
    p->g[6] = 0x31000070;
    p->g[7] = 0x4e;
    p->g[8] = 0;
    p->g[9] = 6;
    p->g[10] = 0x60;
    p->g[11] = 0x14;
    p->g[12] = 0x30000;
    p->g[13] = 0x47;
    p->g[14] = 0x44;
    p->g[15] = 0x42;
    p->g[16] = 5;
    p->g[17] = 8;
    p->g[18] = 0xA400000000008001ULL;
    p->g[19] = 0x5353535310ULL;
    p->g[20] = 0x144;
    p->g[21] = (u64)p->b0 | ((u64)p->b1 << 8) | ((u64)p->b2 << 16) | ((u64)p->b3 << 24) | (1ULL << 32);
    dk__Ft4Base__calcXYZ(p);
}
}  // namespace n0013e940

// ---- 0013ea50 from src/anon/batch_wcx.cpp
namespace n0013ea50 {
union FI { f32 f; s32 i; s16 h; };
void sceVu0ApplyMatrix(FI*) asm("sceVu0ApplyMatrix");
// Projects a point and turns it into screen coordinates in 1/16 pixels.
void dk__Ft4Base__calcRot(u8* p, u32, FI* v, s32* ox, s32* oy) asm("dk__Ft4Base__calcRot");
void dk__Ft4Base__calcRot(u8* p, u32, FI* v, s32* ox, s32* oy)
{
    sceVu0ApplyMatrix(v);
    *ox = (s32)(v[0].f * 16.0f);
    *oy = (s32)(v[1].f * 16.0f);
    *ox = ((FI*)(p + 8))->h * 16 + *ox + 28672;
    *oy = ((FI*)(p + 10))->h * 16 + *oy + 29440;
}
}  // namespace n0013ea50

// ---- 0013eb00 from src/anon/sweep_0013eb00_nsa.cpp
namespace n0013eb00 {
struct W1624Mat {
    f32 m[4][4];
    W1624Mat() {}
    W1624Mat& operator=(const W1624Mat& o) { asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)" : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory"); return *this; }
} __attribute__((aligned(16)));
struct W1624Vec {
    f32 x, y, z, w;
    W1624Vec() {}
    W1624Vec(const W1624Vec& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
} __attribute__((aligned(16)));
struct W1624Ft4 {
    u8 _pad0[4];
    u16 w;
    u16 h;
    s16 ofsX;
    s16 ofsY;
    u32 z;
    u8 _pad10[0xd8 - 0x10];
    u64 xyz0;
    u64 _pad0e0;
    u64 xyz1;
    u64 _pad0f0;
    u64 xyz2;
    u64 _pad100;
    u64 xyz3;
    f32 rot;
    s32 cx;
    s32 cy;
};
#define W1624_GS_XYZ(x, y, z) ((u64)(x) | ((u64)(y) << 16) | ((u64)(z) << 32))
void fmatrix_set_identity(W1624Mat*) asm("fmatrix_set_identity");
void sceVu0RotMatrixZ(f32, W1624Mat*, W1624Mat*) asm("sceVu0RotMatrixZ");
void dk__Ft4Base__calcRot(W1624Ft4*, W1624Mat*, W1624Vec, s32*, s32*) asm("dk__Ft4Base__calcRot");
// Computes the four corner XYZ positions of a flat textured sprite (Ft4) from its
// centre, width, height, rotation and depth.
void dk__Ft4Base__calcXYZ(W1624Ft4* p) asm("dk__Ft4Base__calcXYZ");
void dk__Ft4Base__calcXYZ(W1624Ft4* p)
{
    s32 left = p->cx - (p->w >> 1);
    s32 top = p->cy - (p->h >> 1);
    s32 right = p->cx + (p->w >> 1);
    s32 bottom = p->cy + (p->h >> 1);
    W1624Mat m;
    W1624Vec v;
    W1624Mat mc;
    s32 x, y;
    fmatrix_set_identity(&m);
    sceVu0RotMatrixZ(p->rot, &m, &m);
    v.x = left; v.y = top;
    mc = m;
    dk__Ft4Base__calcRot(p, &mc, v, &x, &y);
    p->xyz0 = W1624_GS_XYZ(x, y, p->z);
    v.x = right; v.y = top;
    mc = m;
    dk__Ft4Base__calcRot(p, &mc, v, &x, &y);
    p->xyz1 = W1624_GS_XYZ(x, y, p->z);
    v.x = left; v.y = bottom;
    mc = m;
    dk__Ft4Base__calcRot(p, &mc, v, &x, &y);
    p->xyz2 = W1624_GS_XYZ(x, y, p->z);
    v.x = right; v.y = bottom;
    mc = m;
    dk__Ft4Base__calcRot(p, &mc, v, &x, &y);
    p->xyz3 = W1624_GS_XYZ(x, y, p->z);
}
}  // namespace n0013eb00
#undef W1624_GS_XYZ

// ---- 0013ed78 gap (Ft4 UV from size)
namespace n0013ed78 {
// Sets the texture coordinates of a sprite quad from its width and height.
void func_0013ed78(dk::Ft4Base* p, u16 w, u16 h) asm("func_0013ed78");
void func_0013ed78(dk::Ft4Base* p, u16 w, u16 h) {
    s32 u = (w << 4) + 8;
    s32 v = (h << 4) + 8;
    p->setGsUV(0x80008, u | 0x80000, ((u64)v << 16) | 8, (u64)u | ((u64)v << 16));
}
}  // namespace n0013ed78

// ---- 0013edd0 from src/harata/libdk/ft4.cpp
namespace dk {
void Ft4Base::setRot(f32 v) { ((Ft4Fields*)this)->rot = v; }
}  // namespace dk

// ---- 0013edd8 from src/anon/misc_1.cpp
namespace n0013edd8 {
f32 dk__Ft4Base__getRot(void* self) asm("_Z19dk__Ft4Base__getRotPv");
f32 dk__Ft4Base__getRot(void* self) { return ((Ft4Fields*)self)->rot; }
}  // namespace n0013edd8

// ---- 0013ede0 from src/harata/libdk/ft4.cpp
namespace dk {
void Ft4Base::setCenterXY(s32 x, s32 y) {
    ((Ft4Fields*)this)->center_x = x;
    ((Ft4Fields*)this)->center_y = y;
}
}  // namespace dk

// ---- 0013edf0 gap (Ft4 getCenterXY)
namespace n0013edf0 {
void func_0013edf0(Ft4Fields* p, s32* x, s32* y) asm("func_0013edf0");
void func_0013edf0(Ft4Fields* p, s32* x, s32* y) {
    *x = p->center_x;
    *y = p->center_y;
}
void func_0013ee08(u8* p, u64 v) asm("func_0013ee08");
void func_0013ee08(u8* p, u64 v) { ((Ft4Fields*)p)->gs_40 = v; }
void func_0013ee10(u8* p, u64 v) asm("func_0013ee10");
void func_0013ee10(u8* p, u64 v) { ((Ft4Fields*)p)->gs_50 = v; }
}  // namespace n0013edf0

// ---- 0013ee18 from src/harata/libdk/ft4.cpp
namespace dk {
void Ft4Base::setGsTest(u64 v) { reinterpret_cast<Ft4BaseLayout*>(this)->gs_test = v; }
}  // namespace dk

// ---- 0013ee20 gap
namespace n0013ee20 {
void func_0013ee20(u8* p, u64 v) asm("func_0013ee20");
void func_0013ee20(u8* p, u64 v) { ((Ft4Fields*)p)->gs_90 = v; }
}  // namespace n0013ee20

// ---- 0013ee28 from src/harata/libdk/ft4.cpp
namespace dk {
void Ft4Base::setGsTex0(u64 v) { reinterpret_cast<Ft4BaseLayout*>(this)->gs_tex0 = v; }
}  // namespace dk

// ---- 0013ee30 from src/anon/misc_1.cpp
namespace n0013ee30 {
void dk__Ft4Base__setGsTex1(void* self, s64 v) asm("_Z22dk__Ft4Base__setGsTex1Pvx");
void dk__Ft4Base__setGsTex1(void* self, s64 v) { ((Ft4Fields*)self)->gs_tex1 = v; }
}  // namespace n0013ee30

// ---- 0013ee38 from src/harata/libdk/ft4.cpp
namespace dk {
void Ft4Base::setGsPrim(u64 v) { reinterpret_cast<Ft4BaseLayout*>(this)->gs_prim = v; }
}  // namespace dk

// ---- 0013ee40 from src/anon/auto200_999.cpp
namespace dk {
// Sets the four GS UV coordinates of a textured quad.
void Ft4Base::setGsUV(u64 a0, u64 a1, u64 a2, u64 a3) {
    Ft4Fields* f = (Ft4Fields*)this;
    f->gs_uv0 = a0;
    f->gs_uv1 = a1;
    f->gs_uv2 = a2;
    f->gs_uv3 = a3;
}
}  // namespace dk

// ---- 0013ee58 from src/anon/tiny_jal_wrappers_reloc.cpp
namespace n0013ee58 {
u32 dk__Ft4Base__Ft4Base(u32, u32, u32, u32) asm("_Z20dk__Ft4Base__Ft4Basejjjj");
extern u8 dk_ft4_vtable asm("dk_ft4_vtable");
// Ft4 constructor: builds the base and sets the Ft4 vtable.
u32 dk__Ft4__Ft4(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z12dk__Ft4__Ft4jjjj");
u32 dk__Ft4__Ft4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r16 = r4;
    r2 = dk__Ft4Base__Ft4Base(r4, r5, r6, r7);
    r15 = (u32)&dk_ft4_vtable;
    ((Ft4Fields*)r16)->vtbl = (void*)r15;
    return r2;
}
}  // namespace n0013ee58

// ---- 0013ee88 from src/anon/tiny_jal_wrappers_reloc.cpp
namespace n0013ee88 {
u32 dk__Ft4Base__Ft4Base(u32, u32, u32, u32) asm("_Z20dk__Ft4Base__Ft4Basejjjj");
extern u8 dk_ft4_vtable asm("dk_ft4_vtable");
// Ft4 constructor body: builds the base and sets the Ft4 vtable.
u32 dk__Ft4__Ft4_2(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z14dk__Ft4__Ft4_2jjjj");
u32 dk__Ft4__Ft4_2(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r16 = r4;
    r2 = dk__Ft4Base__Ft4Base(r4, r5, r6, r7);
    r15 = (u32)&dk_ft4_vtable;
    ((Ft4Fields*)r16)->vtbl = (void*)r15;
    return r2;
}
}  // namespace n0013ee88

// ---- 0013eeb8 from src/anon/batch_w1787_nsa.cpp
namespace n0013eeb8 {
typedef unsigned int u128 __attribute__((mode(TI)));
struct Pkt13eeb8 { u32 a; u32 b; u128* p; };
struct Obj13eeb8 { u8 pad[0x10]; u8 c[4]; u8 pad2[0xc]; union { u128 q[15]; struct { u8 pad[0xa8]; u64 tag; } t; }; };
void dk__Ft4Base__calcXYZ(Obj13eeb8*) asm("dk__Ft4Base__calcXYZ");
void qwbuf_alloc(Pkt13eeb8*, s32) asm("qwbuf_alloc");
void gif_packet_close(Pkt13eeb8*) asm("gif_packet_close");
void cache_buff_handle_release(Pkt13eeb8*) asm("cache_buff_handle_release");
// Draws a 2D flat colored quad: fills its color and screen points and sends the packet.
void dk__Ft4__drawPacket(Obj13eeb8* o) asm("dk__Ft4__drawPacket");
void dk__Ft4__drawPacket(Obj13eeb8* o) {
    o->t.tag = (u64)o->c[0] | ((u64)o->c[1] << 8) | ((u64)o->c[2] << 16) | ((u64)o->c[3] << 24) | ((u64)1 << 32);
    dk__Ft4Base__calcXYZ(o);
    Pkt13eeb8 k;
    k.p = 0; k.b = 0; k.a = 0;
    qwbuf_alloc(&k, 240);
    Pkt13eeb8* pk = &k; u128* src = o->q;
    for (s32 i = 14; i >= 0; i--) { *pk->p = *src++; pk->p++; }
    gif_packet_close(&k);
    cache_buff_handle_release(&k);
}
}  // namespace n0013eeb8

