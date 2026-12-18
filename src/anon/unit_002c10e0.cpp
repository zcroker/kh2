/*
 * System overview: the world map total info panel and the Gummi Ship routes on the world map
 *   (dk::WM_TOTAL_INFO, worldmap::Gumi, worldmap::Course).
 * What it does in the game: the total info window shows totals on the world map screen with digit
 *   sprites and fades in and out; the Gummi part sets the state of each Gummi route (shown, cleared,
 *   locked) and shows or hides its background parts, and gives the course names.
 * Main functions: the WM_TOTAL_INFO destructors and wm_total_info_fadeout; worldmap__Gumi__ctor,
 *   _OVR_initialize, setState, worldmap__Gumi__Table__setState, func_002c1c88 (course name message),
 *   func_002c1d48 (route object for a course), worldmap__Course__applyStateAll.
 * Globals: dk_wm_total_info_vtable and the dk::Sprite, dk::OBJ2D and Tz::Layout vtables.
 * Connections: the world map manager and objects (unit_002be020.cpp, unit_002c53c8.cpp).
 */
// Linked unit 0x2c10e0-0x2c1e80 (starts after the whole-asm ctor 0x2c0ca0, src/anon/batch_w3940.s).
// dk::WM_TOTAL_INFO (D2/D1/D0, update, task hooks; vtable 0x361a98), the worldmap object classes
// with vtables 0x361ab8 / 0x361ae8, worldmap::Gumi (vtable 0x361b18) and the course flag loop
// 0x2c1dc0. Vtables and .data stay retail data; .rodata 0x3754e8-0x375534 is defined here.
// Bodies come from the old split files named above each function; every callee and global is
// bound by asm label, one namespace per old file, so prototypes from different files do not clash.
#include "../common/types.h"
#include "unit_002c10e0_structs.hpp"
#include "unit_0031b9e0_structs.hpp"

// ---- 002c10e0 from src/anon/batch_wcx2.cpp
namespace n002c10e0 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));
struct VA14;
struct VA14 {
    f32 x, y, z, w;
    VA14& operator=(const VA14& s) { if (this != &s) QCOPY(this, &s); return *this; }
} __attribute__((aligned(16)));
static inline VA14 operator-(const VecD& a, const VecD& b)
{
    VA14 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                 : : "r"(&a), "r"(&b), "r"(&r) : "memory");
    return r;
}
void func_00239870(u8*) asm("func_00239870");
struct V2e2350 {
    f32 x, y, z, w;
    V2e2350() {}
    V2e2350(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }

    V2e2350& operator=(const V2e2350& s) { if (this != &s) QCOPY(this, &s); return *this; }
} __attribute__((aligned(16)));
extern u8 D_00361aa0_2c10e0[] asm("dk_wm_total_info_vtable");
extern u8 D_00347e60_2c10e0[] asm("dk_sprite_vtable");
extern u8 D_00347f98_2c10e0[] asm("dk_obj2d_vtable");
extern u8 D_0035eb98_2c10e0[] asm("tz_layout_vtable");
struct E2c10e0;
struct EVt2c10e0 { void* p[3]; void (*dtor)(E2c10e0*); };
struct E2c10e0 { EVt2c10e0* vt; u8 pad[404]; };
struct X2c10e0 { u32 vt; u8 pad[20]; u8 y[16]; };
struct Z2c10e0 { u32 vt; u8 pad[20]; u8 m24[24]; u8 m48[112]; u32 f160; };
struct O2c10e0 { u32 vt; u8 pad[24]; Z2c10e0 z; X2c10e0 y; u8 p2[368]; E2c10e0 b[3]; X2c10e0 x; u8 p3[368]; E2c10e0 a[2]; u8 p4[188 - 188]; };
extern struct O2c10e0* dk_wm_total_info_instance asm("dk_wm_total_info_instance");
void func_00170950(u32) asm("func_00170950");
void YI__LAYOUT__dtor(u8*) asm("YI__LAYOUT__dtor");
void YI__IMAGE_FREEZE__dtor(u8*) asm("YI__IMAGE_FREEZE__dtor");
// Destructor of the world map total info panel: releases its layout, frozen image and
// parts.
void dk__WM_TOTAL_INFO__dtor_2(O2c10e0* o) asm("dk__WM_TOTAL_INFO__dtor_2");
void dk__WM_TOTAL_INFO__dtor_2(O2c10e0* o)
{
    o->vt = (u32)D_00361aa0_2c10e0;
    func_00170950(o->z.f160);
    if (dk_wm_total_info_instance == o) dk_wm_total_info_instance = 0;
    if (o->a != 0) {
        E2c10e0* p = o->a + 2;
        E2c10e0* b = o->a;
        for (;;) { if (b == p) break; --p; p->vt->dtor(p); }
    }
    X2c10e0* x = &o->x;
    x->vt = (u32)D_00347e60_2c10e0;
    func_00239870(x->y);
    x->vt = (u32)D_00347f98_2c10e0;
    if (o->b != 0) {
        E2c10e0* p = o->b + 3;
        E2c10e0* b = o->b;
        for (;;) { if (b == p) break; --p; p->vt->dtor(p); }
    }
    o->y.vt = (u32)D_00347e60_2c10e0;
    func_00239870(o->y.y);
    o->y.vt = (u32)D_00347f98_2c10e0;
    o->z.vt = (u32)D_0035eb98_2c10e0;
    YI__LAYOUT__dtor(o->z.m48);
    YI__IMAGE_FREEZE__dtor(o->z.m24);
    o->z.vt = (u32)D_00347f98_2c10e0;
    o->vt = (u32)D_00347f98_2c10e0;
}
}  // namespace n002c10e0

// ---- 002c1200 from src/anon/batch_w258.cpp
namespace n002c1200 {
extern u8 dk_wm_total_info_vtable[] asm("dk_wm_total_info_vtable");
extern u8* dk_wm_total_info_instance asm("dk_wm_total_info_instance");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 tz_layout_vtable[] asm("tz_layout_vtable");
void CACHE_BUFF_Free(void*) asm("_ZN2YS10CACHE_BUFF4FreeEPv");
void SEQUENCE_dtor(u8*) asm("_ZN2YI8SEQUENCED1Ev");
void YI__LAYOUT__dtor(u8*) asm("YI__LAYOUT__dtor");
void YI__IMAGE_FREEZE__dtor(u8*) asm("YI__IMAGE_FREEZE__dtor");
typedef void (*VF12)(u8*);
// Destructor of the world map total info window: frees its digits, sequences, layout and
// frozen image and its cache memory.
void dk__WM_TOTAL_INFO__dtor(WmTotalInfo* p) asm("dk__WM_TOTAL_INFO__dtor");
void dk__WM_TOTAL_INFO__dtor(WmTotalInfo* p) {
    DkSprite* e;
    p->vt = dk_wm_total_info_vtable;
    CACHE_BUFF_Free((void*)p->obj2d.cache_buf);
    dk_wm_total_info_instance = (dk_wm_total_info_instance == (u8*)p) ? 0 : dk_wm_total_info_instance;
    if (p->digits2) {
        e = p->digits2 + 2;
    L1:
        if (p->digits2 != e) {
            e--;
            (*(VF12*)((u8*)e->vt + 12))((u8*)e);
            goto L1;
        }
    }
    e = &p->seq_720;
    p->seq_720.vt = (u32*)dk_sprite_vtable;
    SEQUENCE_dtor((u8*)&p->seq_720.seq);
    p->seq_720.vt = (u32*)dk_obj2d_vtable;
    if (p->digits) {
    L2:
        if (p->digits != e) {
            e--;
            (*(VF12*)((u8*)e->vt + 12))((u8*)e);
            goto L2;
        }
    }
    p->seq_c0.vt = (u32*)dk_sprite_vtable;
    SEQUENCE_dtor((u8*)&p->seq_c0.seq);
    p->seq_c0.vt = (u32*)dk_obj2d_vtable;
    p->obj2d.vt = tz_layout_vtable;
    YI__LAYOUT__dtor(p->obj2d.layout);
    YI__IMAGE_FREEZE__dtor(p->obj2d.image_freeze);
    p->obj2d.vt = dk_obj2d_vtable;
    p->vt = dk_obj2d_vtable;
}
}  // namespace n002c1200

// ---- 002c1320 from src/anon/batch_w265.cpp
namespace n002c1320 {
extern u8 dk_wm_total_info_vtable[] asm("dk_wm_total_info_vtable");
extern u8* dk_wm_total_info_instance asm("dk_wm_total_info_instance");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 tz_layout_vtable[] asm("tz_layout_vtable");
extern void* dk_obj2d_heap asm("dk_obj2d_heap");
void func_00170950(u32) asm("func_00170950");
void func_00239870(u8*) asm("func_00239870");
void YI__LAYOUT__dtor(u8*) asm("YI__LAYOUT__dtor");
void YI__IMAGE_FREEZE__dtor(u8*) asm("YI__IMAGE_FREEZE__dtor");
typedef void (*VF265)(u8*);
typedef void (*VF265b)(u8*, u8*);
// Deleting destructor of the world map total info window: frees its cache, layout and
// frozen image, then the object.
void dk__WM_TOTAL_INFO__dtor_delete(WmTotalInfo* p) asm("dk__WM_TOTAL_INFO__dtor_delete");
void dk__WM_TOTAL_INFO__dtor_delete(WmTotalInfo* p) {
    p->vt = dk_wm_total_info_vtable;
    func_00170950(p->obj2d.cache_buf);
    dk_wm_total_info_instance = (dk_wm_total_info_instance == (u8*)p) ? 0 : dk_wm_total_info_instance;
    if (p->digits2 != 0) {
        DkSprite* e = p->digits2 + 2;
    top1:
        if (p->digits2 == e) goto out1;
        e--;
        ((VF265*)e->vt)[3]((u8*)e);
        goto top1;
    out1:;
    }
    {
        DkSprite* m = &p->seq_720;
        m->vt = (u32*)dk_sprite_vtable;
        func_00239870((u8*)&p->seq_720.seq);
        m->vt = (u32*)dk_obj2d_vtable;
        if (p->digits != 0) {
        top2:
            if (p->digits == m) goto out2;
            m--;
            ((VF265*)m->vt)[3]((u8*)m);
            goto top2;
        out2:;
        }
    }
    p->seq_c0.vt = (u32*)dk_sprite_vtable;
    func_00239870((u8*)&p->seq_c0.seq);
    p->seq_c0.vt = (u32*)dk_obj2d_vtable;
    p->obj2d.vt = tz_layout_vtable;
    YI__LAYOUT__dtor(p->obj2d.layout);
    YI__IMAGE_FREEZE__dtor(p->obj2d.image_freeze);
    p->obj2d.vt = dk_obj2d_vtable;
    *(void**)p = dk_obj2d_vtable;
    {
        SysAllocator* o = ((SysRoot*)dk_obj2d_heap)->alloc;
        o->vt->free(o, p);
    }
}
}  // namespace n002c1320

// ---- 002c1460 from src/worldmap/wm_total_info.cpp (dk::WM_TOTAL_INFO::getBaseNum)
namespace n002c1460 {
extern u32 worldmap_total_info_base_num_table asm("worldmap_total_info_base_num_table");
s32 getBaseNum(void*, s32 index) asm("_ZN2dk13WM_TOTAL_INFO10getBaseNumEi");
s32 getBaseNum(void*, s32 index) {
    return (s32)(*(s16*)((u32)&worldmap_total_info_base_num_table + ((u32)index << 1)));
}
}  // namespace n002c1460

// ---- 002c1478 from src/anon/tiny_auto80.cpp
namespace n002c1478 {
// Calls virtual slot 16 of the world map total info object if it exists.
void dk_wm_total_info_call_slot16_if_set(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z35dk_wm_total_info_call_slot16_if_setjjjj");
void dk_wm_total_info_call_slot16_if_set(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r14, r15;
    if (r4 != 0u) {
        r15 = *(u32*)((u32)r4 + (s32)(0));
        r14 = *(u32*)((u32)r15 + (s32)(16));
        ((void(*)(u32,u32,u32,u32))(u32)r14)(r4, r5, r6, r7);
    }
}
}  // namespace n002c1478

// ---- 002c14a8 from src/anon/batch_w24.cpp
namespace n002c14a8 {
void wm_total_info_fadeout(void*) asm("_ZN2dk13WM_TOTAL_INFO7fadeoutEv");
void func_00138c10(u8*, s32) asm("func_00138c10");
// Starts the world map total info window's fade out animation (77) when not already playing.
void wm_total_info_fadeout(void* self) {
    DkSprite* s = &((WmTotalInfo*)self)->seq_c0;
    if (s->anim != 77) {
        func_00138c10((u8*)s, 77);
        s->sq_num = -1;
    }
}
}  // namespace n002c14a8

// ---- 002c14e8 from src/anon/batch_w109.cpp
namespace n002c14e8 {
void YI__IMAGE_CACHE__Clear(u8*) asm("YI__IMAGE_CACHE__Clear");
s32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
void func_00139510(u8*) asm("func_00139510");
s32 func_00139538(u8*) asm("func_00139538");
void func_0014cbe0(s32*, s32*, s32*, s32*) asm("func_0014cbe0");
s32 dk__WM_LANDING__makeNumber(s32, s32, s32*) asm("dk__WM_LANDING__makeNumber");
s32 func_0023aa98(u8*) asm("func_0023aa98");
s32 func_001396c0(u8*) asm("func_001396c0");
void func_00138c10(u8*, s32) asm("func_00138c10");
void func_00138c68(u8*, s32, s32) asm("func_00138c68");
void func_00139580(u8*) asm("func_00139580");
void func_00139570(u8*) asm("func_00139570");
void func_0023f0c0(u8*) asm("func_0023f0c0");
void func_002c1460(u8*, s32) asm("func_002c1460");
typedef void (*VFn2c14e8)(u8*);
// Updates the world map total info window: clears the image cache and refreshes the
// numbers and icons shown.
void dk__WM_TOTAL_INFO__update(WmTotalInfo* self) asm("dk__WM_TOTAL_INFO__update");
void dk__WM_TOTAL_INFO__update(WmTotalInfo* self) {
    s32 ids[3];
    s32 ids2[2];
    s32 a, b, c, d;
    YI__IMAGE_CACHE__Clear((u8*)self);
    if (self->flag_18) {
        if (dk_obj2d_is_registered((u8*)&self->obj2d)) func_00139510((u8*)&self->obj2d);
        (*(VFn2c14e8*)((u8*)self->vt + 20))((u8*)self);
        return;
    }
    if (func_00139538((u8*)&self->seq_c0)) {
        self->flag_18 = 1;
        return;
    }
    func_0014cbe0(&a, &b, &c, &d);
    s32 pos = 0;
    s32 n = dk__WM_LANDING__makeNumber(a, 3, ids);
    s32 step = func_0023aa98((u8*)&self->digits[0].seq);
    if (!func_001396c0((u8*)&self->seq_c0)) {
        for (s32 i = 0; i < 3; i++) {
            u8* o = (u8*)&self->digits[i];
            func_00138c10(o, ids[i] + 39);
            func_00138c68(o, pos, 0);
            if (2 - i < n) {
                func_00139580(o);
                pos += step;
            } else {
                func_00139570(o);
            }
        }
    }
    func_00138c68((u8*)&self->seq_720, pos, 0);
    pos += func_0023aa98((u8*)&self->seq_720.seq);
    dk__WM_LANDING__makeNumber(b, 2, ids2);
    u8* o = (u8*)self->digits2;
    for (s32 i = 0; i < 2; i++) {
        func_00138c10(o, ids2[i] + 39);
        func_00138c68(o, pos, 0);
        pos += step;
        o += 408;
    }
    func_0023f0c0((u8*)&self->obj2d);
    func_002c1460((u8*)self, 2);
}
}  // namespace n002c14e8

// ---- 002c16e8 (gap, never written): dk::WM_TOTAL_INFO vtable 0x361a98 slot 2
namespace n002c16e8 {
void to_236830(u32) asm("to_236830");
s32 isLeave(u8*) asm("_ZN2dk5Obj2D7isLeaveEv");
void getNum(u8*) asm("_ZN2Tz6Layout6getNumEv");
void getBaseNum(u8*, s32) asm("_ZN2dk13WM_TOTAL_INFO10getBaseNumEi");
// Updates the world map total info window: loads its image and refreshes its numbers when shown.
void func_002c16e8(WmTotalInfo* self) asm("func_002c16e8");
void func_002c16e8(WmTotalInfo* self) {
    u8* s = (u8*)&self->obj2d;
    to_236830(self->image);
    if (isLeave(s)) return;
    getNum(s);
    getBaseNum((u8*)self, 2);
}
}  // namespace n002c16e8

// ---- 002c1750 from src/anon/tiny_auto80_queue.cpp
namespace n002c1750 {
extern u32 dk_wm_total_info_instance asm("dk_wm_total_info_instance");
extern SysRoot* dk_obj2d_heap asm("dk_obj2d_heap");
void dk__WM_TOTAL_INFO__WM_TOTAL_INFO(...) asm("dk__WM_TOTAL_INFO__WM_TOTAL_INFO");
// Creates the world map total info screen if it does not exist yet.
void dk__WM_TOTAL_INFO__start() asm("_Z24dk__WM_TOTAL_INFO__startv");
void dk__WM_TOTAL_INFO__start() {
    if (dk_wm_total_info_instance != 0) {
        return;
    }
    SysAllocator* alloc = dk_obj2d_heap->alloc;
    u32 v0 = ((u32(*)(SysAllocator*, u32, u32))alloc->vt->fn_0)(alloc, sizeof(WmTotalInfo), 0);
    dk__WM_TOTAL_INFO__WM_TOTAL_INFO(v0);
}
}  // namespace n002c1750

// ---- 002c17a0 from src/worldmap/wm_total_info.cpp (dk::WM_TOTAL_INFO::exit)
namespace n002c17a0 {
extern u32 dk_wm_total_info_instance asm("dk_wm_total_info_instance");
void fadeout(u32) asm("_ZN2dk13WM_TOTAL_INFO7fadeoutEv");
// Fades out and forgets the world map window.
void wm_exit() asm("_ZN2dk13WM_TOTAL_INFO4exitEv");
void wm_exit() {
    u32 ptr = dk_wm_total_info_instance;
    if (ptr) {
        fadeout(ptr);
        dk_wm_total_info_instance = 0;
    }
}
}  // namespace n002c17a0

// ---- 002c17d8 from src/anon/batch_w41.cpp
namespace n002c17d8 {
void YS__MOTION__start_2(u8*, u32, f32, f32) asm("YS__MOTION__start_2");
void func_0017f5e0(u8*, u32, u32, f32, f32) asm("func_0017f5e0");
// World map warp action start: stops the ship and starts the warp.
void worldmap__ActionWarp__start(u32, WmActor* p) asm("worldmap__ActionWarp__start");
void worldmap__ActionWarp__start(u32, WmActor* p) {
    p->flags_108 |= 2;
    asm volatile("vsub.xyzw $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(p->field_20) : "memory");
    f32 z = 0.0f;
    u8* q = p->motion;
    YS__MOTION__start_2(q, 161, z, z);
    func_0017f5e0(q, 0, 0, z, z);
}
}  // namespace n002c17d8

// ---- 002c1848 (gap, never written): vtable 0x361ab8 slot 1
namespace n002c1848 {
void func_002c1848(u32, WmActor* p) asm("func_002c1848");
void func_002c1848(u32, WmActor* p) {
    p->flags_108 &= ~2;
}
}  // namespace n002c1848

// ---- 002c1860 from src/anon/batch_w42.cpp
namespace n002c1860 {
void change_action(void*, s32) asm("_ZN2YS3OBJ13change_actionENS_6ACTION2IDE");
void worldmap__Warp__exec(void*) asm("worldmap__Warp__exec");
static inline bool positive(f32 x) { return 0.0f < x; }
// World map warp action: runs the warp and goes to action 47 once its timer ends.
void worldmap__ActionWarp__control(u32, WmActor* obj) asm("worldmap__ActionWarp__control");
void worldmap__ActionWarp__control(u32, WmActor* obj)
{
    WmActWarp* s = &obj->warp;
    worldmap__Warp__exec(s);
    if (!positive(s->time_left)) change_action(obj, 47);
}
}  // namespace n002c1860

// ---- 002c18d0 (gap, never written): vtable 0x361ab8 slot 7, returns a zero vector by hidden pointer
namespace n002c18d0 {
u8* func_002c18d0(u8* r) asm("func_002c18d0");
u8* func_002c18d0(u8* r) {
    asm volatile("vsub.xyzw $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(r) : "memory");
    return r;
}
}  // namespace n002c18d0

// ---- 002c18e0 from src/anon/batch_w36.cpp
namespace n002c18e0 {
struct Q16 { u32 w[4]; } __attribute__((aligned(16)));
void YS__MOTION__start_2(u8*, u32, f32, f32) asm("YS__MOTION__start_2");
void func_002c5f78(u8*) asm("func_002c5f78");
// World map dash action start: sets the dash velocity from the direction and speed and
// plays the dash motion.
void worldmap__ActionDash__start(u32, WmActor* p) asm("worldmap__ActionDash__start");
void worldmap__ActionDash__start(u32, WmActor* p) {
    Q16 tmp;
    Q16* d = (Q16*)p->field_20;
    f32 s = p->param->field_24;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
        : : "r"(&tmp), "r"(p->field_10), "f"(s) : "$8", "memory");
    if (d != &tmp) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(&tmp) : "$8", "memory");
    YS__MOTION__start_2(p->motion, 154, 0.0f, 0.0f);
    func_002c5f78((u8*)p);
}
}  // namespace n002c18e0

// ---- 002c1950 from src/anon/batch_w207.cpp
namespace n002c1950 {
void YS__MOTION__start_2(void*, s32, f32, f32) asm("YS__MOTION__start_2");
u32 worldmap__Player__endDash(u32) asm("worldmap__Player__endDash");
u32 worldmap__ActionDash__end(u32 a, u32 b) asm("worldmap__ActionDash__end");
u32 worldmap__ActionDash__end(u32 a, u32 b) {
    YS__MOTION__start_2(((WmActor*)b)->motion, 0, 8.0f, 0.0f);
    return worldmap__Player__endDash(b);
}
}  // namespace n002c1950

// ---- 002c1990 from src/anon/tiny_wrappers_more.cpp
namespace n002c1990 {
extern "C" u32 YS_OBJ_change_action(u32, u32, u32, u32) asm("_ZN2YS3OBJ13change_actionENS_6ACTION2IDE");
u32 worldmap__ActionDash__party_jump(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z32worldmap__ActionDash__party_jumpjjjj");
u32 worldmap__ActionDash__party_jump(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS_OBJ_change_action(a1, 0x0000003bu, a2, a3);
}
}  // namespace n002c1990

// ---- 002c19b0 (gap, never written): vtable 0x361ae8 slot 6
namespace n002c19b0 {
s32 YS__MOTION__is_in_loop(u8*) asm("_Z22YS__MOTION__is_in_loopjjjj");
void change_action(u8*, s32) asm("_ZN2YS3OBJ13change_actionENS_6ACTION2IDE");
// World map actor: copies its speed, and when its motion has looped without a request, changes to action 47.
void func_002c19b0(u32, WmActor* o) asm("func_002c19b0");
void func_002c19b0(u32, WmActor* o) {
    o->field_10[3] = o->param->field_24;
    if (!YS__MOTION__is_in_loop(o->motion)) return;
    u32 t = o->field_b44->req_flags & 1;
    if (t) return;
    change_action((u8*)o, 47);
}
}  // namespace n002c19b0

// ---- 002c1a18 from src/anon/batch_wlit.cpp
namespace n002c1a18 {
void kn__MotionPrototype0__calcLimitValue(u8* p, u32 a, f32 x, f32 y) asm("kn__MotionPrototype0__calcLimitValue");
u8* worldmap__ActionDash__calc_movement(u8* p, u32 a, u32 b) asm("worldmap__ActionDash__calc_movement");
u8* worldmap__ActionDash__calc_movement(u8* p, u32 a, u32 b) { f32 f = 0.95f; kn__MotionPrototype0__calcLimitValue(p, b, f, f); return p; }
}  // namespace n002c1a18

// .rodata tables of this file, emitted in place: worldmap::Gumi::getCourseName message ids
// (0x3754f0) and the per-course triples used by 0x2c1ae8 (0x375518).
extern const u32 R_003754f0[9] asm("worldmap_gumi_course_name_msg_ids") = {
    0x8224, 0x8225, 0x8226, 0x8227, 0x8228, 0x8229, 0x822a, 0x822b, 0x822c,
};
extern const u8 R_00375518[9][3] asm("worldmap_gumi_course_bg_ids") = {
    { 0x00, 0x09, 0x12 }, { 0x01, 0x0a, 0x13 }, { 0x05, 0x0e, 0x14 }, { 0x06, 0x0f, 0x15 },
    { 0x02, 0x0b, 0x16 }, { 0x07, 0x10, 0x17 }, { 0x03, 0x0c, 0x18 }, { 0x04, 0x0d, 0x19 },
    { 0x08, 0x11, 0x1a },
};

// ---- 002c1a58 from src/anon/batch_w58.cpp
namespace n002c1a58 {
void worldmap__Obj__ctor_2(u8*) asm("worldmap__Obj__ctor_2");
extern u8 worldmap_gumi_vtable[] asm("worldmap_gumi_vtable");
// World map Gummi Ship constructor (second copy): builds the base object, sets its vtable and clears its state.
void worldmap__Gumi__ctor_2(WmGumi* p) asm("worldmap__Gumi__ctor_2");
void worldmap__Gumi__ctor_2(WmGumi* p) {
    worldmap__Obj__ctor_2((u8*)p);
    p->state = 0;
    p->vt = worldmap_gumi_vtable;
    p->flags_58c |= 1;
    p->bg_ids = 0;
}
}  // namespace n002c1a58

// ---- 002c1aa0 from src/anon/batch_w59.cpp
namespace n002c1aa0 {
void worldmap__Obj__ctor_2(u8*) asm("worldmap__Obj__ctor_2");
extern u8 worldmap_gumi_vtable[] asm("worldmap_gumi_vtable");
// World map Gummi Ship constructor: builds the base object, sets its vtable and clears its state.
void worldmap__Gumi__ctor(WmGumi* p) asm("worldmap__Gumi__ctor");
void worldmap__Gumi__ctor(WmGumi* p) {
    worldmap__Obj__ctor_2((u8*)p);
    p->vt = worldmap_gumi_vtable;
    p->flags_58c |= 1;
    p->state = 0;
    p->bg_ids = 0;
}
}  // namespace n002c1aa0

// ---- 002c1ae8 from src/anon/batch_w43.cpp
namespace n002c1ae8 {
s32 func_002c1b48(void*) asm("func_002c1b48");
struct B3 { u8 b[3]; };
extern B3 worldmap_gumi_course_bg_ids[] asm("worldmap_gumi_course_bg_ids");
u32 func_001c2b58(s32) asm("func_001c2b58");
void worldmap__Gumi__setState(void*, u32) asm("worldmap__Gumi__setState");
void YS__STDOBJ___OVR_initialize(void*) asm("YS__STDOBJ___OVR_initialize");
// World map Gummi Ship initialise: gets its background ids and state for its course, then runs the base init.
void worldmap__Gumi___OVR_initialize(WmGumi* p) asm("worldmap__Gumi___OVR_initialize");
void worldmap__Gumi___OVR_initialize(WmGumi* p) {
    p->bg_ids = worldmap_gumi_course_bg_ids[func_002c1b48(p) - 1].b;
    worldmap__Gumi__setState(p, func_001c2b58(func_002c1b48(p)));
    YS__STDOBJ___OVR_initialize(p);
}
}  // namespace n002c1ae8

// ---- 002c1b48 from src/worldmap/gumi.cpp (worldmap::Gumi::getCourse)
namespace n002c1b48 {
u32 get_unit_arg(void*, int) asm("_ZN2YS3OBJ12get_unit_argEi");
u32 getCourse(void* self) asm("_ZN8worldmap4Gumi9getCourseEv");
u32 getCourse(void* self) {
    return get_unit_arg(self, 1);
}
}  // namespace n002c1b48

// ---- 002c1b60 from src/anon/batch_w61.cpp
namespace n002c1b60 {
void worldmap__Gumi__Table__setState(u32, u8) asm("worldmap__Gumi__Table__setState");
// Sets the state of the Gummi Ship on the world map: states 1 and 2 clear its hide
// flags, others set them; updates its BG table.
void worldmap__Gumi__setState(WmGumi* p, u8* a) asm("worldmap__Gumi__setState");
void worldmap__Gumi__setState(WmGumi* p, u8* a) {
    if (*a == 1) goto clr;
    if (*a != 2) goto set;
clr:
    p->flags_108 &= ~2;
    p->flags_108 &= ~0x20;
    p->flags_108 &= ~0x40;
    goto done;
set:
    p->flags_108 |= 0x62;
done:
    worldmap__Gumi__Table__setState((u32)p->bg_ids, *a);
    p->state = *a;
}
}  // namespace n002c1b60

// ---- 002c1be0 (gap, never written): worldmap::Gumi vtable 0x361b18 last slot
namespace n002c1be0 {
u32 getCourse(WmGumi*) asm("_ZN8worldmap4Gumi9getCourseEv");
u8* courseGet(u32) asm("_ZN2YS6COURSE3GetEi");
void YS__OBJ__start_pax(WmGumi*, s32, s32, s32, s32) asm("YS__OBJ__start_pax");
void func_002c1be0(WmGumi* p) asm("func_002c1be0");
void func_002c1be0(WmGumi* p) {
    u8* c = courseGet(getCourse(p));
    if (p->state == 1 && c[0] == 2) YS__OBJ__start_pax(p, 0, 1, 0, 0);
}
}  // namespace n002c1be0

// ---- 002c1c50 from src/anon/batch_w15.cpp
namespace n002c1c50 {
u32 func_002c1b48(void*) asm("func_002c1b48");
u32 func_001c2b58(u32) asm("func_001c2b58");
void worldmap__Gumi__setState(void*, u32) asm("worldmap__Gumi__setState");
void worldmap__Gumi___OVR_applyState(void* p) asm("worldmap__Gumi___OVR_applyState");
void worldmap__Gumi___OVR_applyState(void* p) {
    worldmap__Gumi__setState(p, func_001c2b58(func_002c1b48(p)));
}
}  // namespace n002c1c50

// ---- 002c1c88 from src/anon/tiny_auto80_fptr4.cpp
namespace n002c1c88 {
u32 YS__MESSAGE__Get(u32, u32, u32, u32) asm("_Z16YS__MESSAGE__Getjjjj");
extern u8 worldmap_gumi_course_name_msg_ids asm("worldmap_gumi_course_name_msg_ids");
// Returns the message text for Gummi course a0 (1-based index into the course name id table).
u32 func_002c1c88(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002c1c88jjjj");
u32 func_002c1c88(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r15;
    r15 = (u32)&worldmap_gumi_course_name_msg_ids;
    r4 = (u32)(r4 << 2);
    r4 = (u32)(r4 + r15);
    r4 = *(u32*)((u32)r4 + (s32)(-4));
    return YS__MESSAGE__Get(r4, r5, r6, r7);
}
}  // namespace n002c1c88

// ---- 002c1cb0 from src/anon/batch_w52.cpp
namespace n002c1cb0 {
void dk__BgObj__hideNth(u8) asm("dk__BgObj__hideNth");
void dk__BgObj__showNth(u8) asm("dk__BgObj__showNth");
// Shows or hides the three background parts of a Gummi table: mode 1 shows the first,
// mode 2 the other two, other modes hide all.
void worldmap__Gumi__Table__setState(u8* c, s32 mode) asm("worldmap__Gumi__Table__setState");
void worldmap__Gumi__Table__setState(u8* c, s32 mode) {
    switch (mode) {
    case 1:
        dk__BgObj__showNth(c[0]);
        dk__BgObj__hideNth(c[1]);
        dk__BgObj__hideNth(c[2]);
        break;
    case 2:
        dk__BgObj__hideNth(c[0]);
        dk__BgObj__showNth(c[1]);
        dk__BgObj__showNth(c[2]);
        break;
    default:
        dk__BgObj__hideNth(c[0]);
        dk__BgObj__hideNth(c[1]);
        dk__BgObj__hideNth(c[2]);
        break;
    }
}
}  // namespace n002c1cb0

// ---- 002c1d48 (gap, never written): find the Gumi object of a course
namespace n002c1d48 {
u8* nextObj(u8*) asm("_Z13YS__OBJ__Eachjjjj");
u32 getCourse(u8*) asm("_ZN8worldmap4Gumi9getCourseEv");
// Returns the active Gummi route object for course `course`, or 0.
u8* func_002c1d48(u32 course) asm("func_002c1d48");
u8* func_002c1d48(u32 course) {
    u8* o = 0;
    u8* r;
    while ((o = nextObj(o)) != 0) {
        u32 flags = ((WmGumi*)o)->flags_58c;
        if (flags & 1) {
            if (getCourse(o) == course) { r = o; goto done; }
        }
    }
    r = 0;
done:
    return r;
}
}  // namespace n002c1d48

// ---- 002c1dc0 from src/anon/auto80_199_queue.cpp
namespace n002c1dc0 {
extern u8 D_00361ba8 asm("D_00361ba8");
u8* func_001c2b58(...) asm("_ZN2YS6COURSE3GetEi");
void worldmap__BG__hideObj(u32) asm("worldmap__BG__hideObj");
void worldmap__BG__hideGroup(u32) asm("worldmap__BG__hideGroup");
void worldmap__BG__showObj(u32) asm("worldmap__BG__showObj");
void worldmap__BG__showGroup(u32) asm("worldmap__BG__showGroup");
// Applies the state of all world map courses: shows or hides their background objects
// and groups.
void worldmap__Course__applyStateAll() asm("_Z31worldmap__Course__applyStateAllv");
void worldmap__Course__applyStateAll() {
    u8* s0 = &D_00361ba8;
    u32 s1 = 1;
    while ((s32)s1 < 22) {
        u8 t7 = func_001c2b58(s1)[0];
        switch (t7) {
        case 1:
            worldmap__BG__showObj(s0[1]);
            worldmap__BG__hideObj(s0[0]);
            worldmap__BG__hideGroup(s0[2]);
            break;
        case 2:
            worldmap__BG__hideObj(s0[1]);
            worldmap__BG__showObj(s0[0]);
            worldmap__BG__showGroup(s0[2]);
            break;
        default:
            worldmap__BG__hideObj(s0[1]);
            worldmap__BG__hideObj(s0[0]);
            worldmap__BG__hideGroup(s0[2]);
            break;
        }
        s1 = s1 + 1;
        s0 = s0 + 3;
    }
}
}  // namespace n002c1dc0

