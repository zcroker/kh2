/*
 * System overview: the minigame framework.
 * What it does in the game: the shared base of the minigames, such as the 100 Acre Wood games
 * (Ti::MGHachimitsu, Ti::MGJump, Ti::MGOarashi, probably the honey, Pooh jump and blustery
 * games): creating the game task, readiness, stopping, view culling of game objects and prizes,
 * and data file paths.
 * Main class: Ti::MiniGame (current game pointer at 0x361f60, vtable 0x361f70).
 * Key functions: create_task/task_proc_view_info/task_last/_finalizer, be_ready, exec, stop,
 * type, make_data_path, _prepare_zone, is_visible/bbox_is_visible/obj_is_visible/prize_is_visible,
 * check_obj_collision_ok, is_enable_unit.
 * Connections: game objects are Ti::MGObj; kn::getCamera/kn::getProjection and
 * dk::ViewFrustum for culling; Ti::IntervalVoice for voice lines; Ti::Path (path.cpp) for routes.
 * The constructor pair is in minigame_ctor.cpp.
 */
// Ti::MiniGame: the minigame base (current game in 0x361f60, vtable 0x361f70). Linked unit
// 0x2cea28-0x2cf268; the constructor pair in front (0x2ce958) is in minigame_ctor.cpp (other flags).
#include "../common/types.h"
#include <stddef.h>
#include "../naka/libkn/camera.hpp"

#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
#define QCOPYN(d, s) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(d), "r"(s) : "$8", "memory")

struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct M4 { V4 r[4]; } __attribute__((aligned(16)));
static inline void MCOPY(M4* d, const M4* s) {
    asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)" : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory");
}
static inline void MMul(M4* d, M4* a, M4* b) {
    asm volatile(
        "lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\t"
        "lqc2 $vf5, 0(%2)\n\tlqc2 $vf6, 16(%2)\n\tlqc2 $vf7, 32(%2)\n\tlqc2 $vf8, 48(%2)\n\t"
        "vmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\t"
        "vmulax.wxyz ACC, $vf1, $vf6x\n\tvmadday.wxyz ACC, $vf2, $vf6y\n\tvmaddaz.wxyz ACC, $vf3, $vf6z\n\tvmaddw.wxyz $vf6, $vf4, $vf6w\n\t"
        "vmulax.wxyz ACC, $vf1, $vf7x\n\tvmadday.wxyz ACC, $vf2, $vf7y\n\tvmaddaz.wxyz ACC, $vf3, $vf7z\n\tvmaddw.wxyz $vf7, $vf4, $vf7w\n\t"
        "vmulax.wxyz ACC, $vf1, $vf8x\n\tvmadday.wxyz ACC, $vf2, $vf8y\n\tvmaddaz.wxyz ACC, $vf3, $vf8z\n\tvmaddw.wxyz $vf8, $vf4, $vf8w\n\t"
        "sqc2 $vf5, 0(%0)\n\tsqc2 $vf6, 16(%0)\n\tsqc2 $vf7, 32(%0)\n\tsqc2 $vf8, 48(%0)"
        : : "r"(d), "r"(a), "r"(b) : "memory");
}
static inline void MMulTo(M4* d, M4* a, M4* b) {
    M4 t;
    MMul(&t, a, b);
    if (d != &t) MCOPY(d, &t);
}
struct MdlRef { u32 a; u8* mdl; };
struct E16 { u32 a; u32 b; u32 c; u8* obj; };

struct Vec4 {
    f32 x, y, z, w;
    Vec4() {}
    Vec4(const Vec4& o) { QCOPYN(this, &o); }
    Vec4& operator=(const Vec4& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
struct Mtx {
    Vec4 r[4];
    Mtx() {}
    Mtx& operator=(const Mtx& o) {
        if (this != &o)
            asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                         "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                         : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
        return *this;
    }
} __attribute__((aligned(16)));

struct W41S24 { u32 w[6]; };

struct V2c {
    f32 x, y, z, w;
    V2c() {}
    V2c(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }
    V2c& operator=(const V2c& o) {
        if (this != &o) asm volatile("lq $8,0(%1)\n\tsq $8,0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct Box2c { V2c a, b; };
struct Mat2c { V2c r[4]; };

struct V2cf {
    f32 x, y, z, w;
    V2cf() {}
    V2cf(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }
} __attribute__((aligned(16)));
struct M2cf { V2cf r[4]; };
struct T2cf { u16 f0; u16 kind; f32 x, y, z; };
struct Box2cf { u8 d[32]; } __attribute__((aligned(16)));

struct MG;
struct MGVt {
    void* f0;
    void (*dtor)(MG*);
    void* f8;
    void (*slot_0c)(MG*, u32);
    u32 (*is_enable_unit)(MG*, u32);
    void (*slot_14)(MG*, u32, u32, u32);
    void* f18;
    void* f1c;
    u32 (*slot_20)(MG*, u32);
};
struct MG { MGVt* vt; u8 drawn; u8 pad5[75]; s32 type; u8 pad54[4]; u8 active; u8 pad89[7]; MG* f60; };
#define MG_CHECK(T, f, o) typedef char check_##T##_##f[(offsetof(T, f) == (o)) ? 1 : -1]
MG_CHECK(MG, drawn, 0x4);
MG_CHECK(MG, type, 0x50);
MG_CHECK(MG, active, 0x58);
MG_CHECK(MG, f60, 0x60);
MG_CHECK(MGVt, slot_20, 0x20);
// Task made by Ti__MiniGame__create_task (func_00102788).
struct MGTask { u32 f0; MG* game; E16* entry; u8 padc[0x24]; u32 field_30; };
MG_CHECK(MGTask, entry, 0x8);
MG_CHECK(MGTask, field_30, 0x30);
// Minigame object as seen by the visibility / collision helpers.
struct MGObj {
    u32 f0;
    f32 x, y, z;      // 0x04
    u32 f10;
    f32 field_14;     // 0x14 (angle passed to func_0011b720)
    u8 pad18[0x50];
    u32 flags_68;     // 0x68 (bit 0: inside the view zone)
    T2cf* zone;       // 0x6c
    u8 pad70[0x518];
    u32 flags_588;    // 0x588
    u8 pad58c[0x1b4];
    W41S24 bbox;      // 0x740
    u8 pad758[0x39c];
    u32 field_af4;    // 0xaf4
};
MG_CHECK(MGObj, field_14, 0x14);
MG_CHECK(MGObj, flags_68, 0x68);
MG_CHECK(MGObj, zone, 0x6c);
MG_CHECK(MGObj, flags_588, 0x588);
MG_CHECK(MGObj, bbox, 0x740);
MG_CHECK(MGObj, field_af4, 0xaf4);
struct TaskRoot { u32 f0; u32 field_4; };

extern "C" {
void sprintf(char*, const char*, ...);
u32 Ti__MGObj__release_work(void*);
void func_00105110(void*);
void func_00170950(MG*);
u32 aabbox_transform_vertices(void*, void*);
u32 kn__getProjection(u32);
M4* func_00106ad0(u32);
kn::CameraLayout* kn__getCamera(u32);
void copy_quad4_if_diff(u8*, M4*);
u32 Ti__MGObj__check_all_leave(void*);
TaskRoot* func_00102c80(void);
MGTask* func_00102788(u32, u32, u32, u32);
void Ti__MGObj__get_bbox_for_appear_check(void*);
void fmatrix_set_identity(void*);
void func_0011b720(void*, f32);
void dk__Aabbox__mulMatrix(void*, void*);
void func_001444c8(void*, void*, void*);
u32 Ti__IntervalVoice__update_all(void*);
}

extern u8 ti_mini_game_vtable[];
MG* ti_mini_game_current;

u32 vf_culling(void* f, void* box) asm("_ZN2dk11ViewFrustum7cullingERKNS_6AabboxE");

namespace Ti {
struct MiniGame {
    void make_data_path(char* out, char* name);
    static s32 type();
    static u8 be_ready();
    u32 is_visible(const void* box);
    static u32 task_last(void* t);
    u32 bbox_is_visible(const void* box);
    u32 exec();
};
}

// Minigame destructor (base variant): releases its work and clears the current minigame.
void Ti__MiniGame__dtor_base(MG* p) {
    p->vt = (MGVt*)ti_mini_game_vtable;
    Ti__MGObj__release_work(p);
    ti_mini_game_current = 0;
    p->active = 0;
}

// Minigame destructor: frees the minigame's work memory and clears the current minigame.
void Ti__MiniGame__dtor(MG* p) {
    p->vt = (MGVt*)ti_mini_game_vtable;
    Ti__MGObj__release_work(p);
    ti_mini_game_current = 0;
    p->active = 0;
}

// Minigame deleting destructor: releases its work, clears the current minigame and frees it.
void Ti__MiniGame__dtor_delete(MG* p) {
    p->vt = (MGVt*)ti_mini_game_vtable;
    Ti__MGObj__release_work(p);
    ti_mini_game_current = 0;
    p->active = 0;
    func_00105110(p);
}

void Ti::MiniGame::make_data_path(char* out, char* name) {
    sprintf(out, "minigame/%s.bar", name);
}

// Returns the current minigame type, or 6 when there is no minigame.
s32 Ti::MiniGame::type() {
    MG* g = ti_mini_game_current;
    s32 game_type = 6;
    if (g != 0) game_type = g->type;
    return game_type;
}

// Returns whether the current minigame is ready.
u8 Ti::MiniGame::be_ready() {
    MG* g = ti_mini_game_current;
    if (g == 0) return 0;
    return g->active;
}

// Minigame shutdown: frees its data and destroys the current minigame.
void Ti__MiniGame___finalizer(void) {
    if (!ti_mini_game_current) return;
    if (ti_mini_game_current->f60) {
        func_00170950(ti_mini_game_current->f60);
        MG** p = &ti_mini_game_current->f60;
        *p = 0;
    }
    if (ti_mini_game_current) ti_mini_game_current->vt->dtor(ti_mini_game_current);
    ti_mini_game_current = 0;
}

u32 get_global_361f60(void) { return ti_mini_game_current != 0; }

void wt_2cebc0(u32 a, u32 b, u32 c, u32 d) asm("_Z18Ti__MiniGame__stopjjjj");
void wt_2cebc0(u32 a, u32 b, u32 c, u32 d) {}

u32 Ti__MiniGame__is_enable_unit(u32 a) {
    MG* o = ti_mini_game_current;
    if (o) return o->vt->is_enable_unit(o, a);
    return 0;
}

u32 vf_culling(void* f, void* box) { return aabbox_transform_vertices((u8*)f + 16, box); }

// Returns whether the minigame object is drawn and inside the view.
u32 Ti::MiniGame::is_visible(const void* box) {
    u32 visible = 0;
    if (((MG*)this)->drawn != 0) {
        visible = vf_culling(this, (void*)box) != 0;
    }
    return visible;
}

// Calls the current minigame's virtual function at vtable offset 0x0c (entry 3), if there is a
// minigame.
void minigame_current_call_slot12(u32 a0) {
    MG* o = ti_mini_game_current;
    if (o != 0) {
        o->vt->slot_0c(o, a0);
    }
}

// Minigame view task: builds the view-projection matrix and copies it to the model's matrix slot,
// then marks the current minigame as drawn if it is active.
void Ti__MiniGame__task_proc_view_info(MdlRef* view_ref) {
    u8* mdl = view_ref->mdl + 16;
    M4 m;
    MCOPY(&m, func_00106ad0(kn__getProjection(1)));
    MMulTo(&m, &m, (M4*)kn__getCamera(1)->viewMatrix);
    copy_quad4_if_diff(mdl, &m);
    if (ti_mini_game_current && ti_mini_game_current->active) ti_mini_game_current->drawn = 1;
}

u32 Ti::MiniGame::task_last(void* t) { return Ti__MGObj__check_all_leave(t); }

// Minigame: creates a task for each entry and links them to the current game.
void Ti__MiniGame__create_task(s32 n, E16* e) {
    for (s32 i = 0; i < n; i++, e++) {
        MGTask* o = func_00102788(func_00102c80()->field_4, 1, e->a, e->b);
        o->entry = e;
        o->game = ti_mini_game_current;
        e->obj = (u8*)o;
        if (e->c) o->field_30 = e->c;
    }
}

// Minigame check: returns 1 if the object's appear bounding box (rotated and moved to
// its position) is inside the camera view.
s32 Ti__MiniGame__obj_is_visible(void* a, u8* p)
{
    MGObj* o = (MGObj*)p;
    u8 buf[32] __attribute__((aligned(16)));
    Ti__MGObj__get_bbox_for_appear_check(buf);
    Mtx m;
    fmatrix_set_identity(&m);
    func_0011b720(&m, o->field_14);
    Vec4 t;
    t.x = o->x;
    t.y = o->y;
    t.z = o->z;
    t.w = 0.0f;
    asm volatile("lqc2 $vf1, 48(%0)\n\tlqc2 $vf2, 0(%1)\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 48(%0)" : : "r"(&m), "r"(&t) : "memory");
    dk__Aabbox__mulMatrix(buf, &m);
    return vf_culling(a, buf) != 0;
}

// Returns whether the minigame object's bounding box is inside the view.
bool Ti__MiniGame__obj_is_visible_2(u32, u8* p) {
    MG* d = ti_mini_game_current;
    W41S24* s = &((MGObj*)p)->bbox;
    W41S24 t = *s;
    return vf_culling(d, &t) != 0;
}

u32 Ti::MiniGame::bbox_is_visible(const void* box) {
    return vf_culling(ti_mini_game_current, (void*)box) != 0;
}

// Returns 1 if a prize at `pos` is on screen (a 200-unit box around it is not culled),
// else 0.
u8 Ti__MiniGame__prize_is_visible(void* a0, V2c* pos) {
    V2c lo(-100.0f, -100.0f, -100.0f, 0.0f);
    V2c hi(100.0f, 100.0f, 100.0f, 0.0f);
    Box2c box;
    Mat2c m;
    V2c* trans_row = &m.r[3];
    func_001444c8(&box, &lo, &hi);
    fmatrix_set_identity(&m);
    *trans_row = *pos;
    m.r[3].w = 1.0f;
    dk__Aabbox__mulMatrix(&box, &m);
    return vf_culling(ti_mini_game_current, &box) != 0;
}

static inline void trans2cf(M2cf* m, V2cf* v) {
    asm volatile("lqc2 $vf1,48(%0)\n\tlqc2 $vf2,0(%1)\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,48(%0)" : : "r"(m), "r"(v) : "memory");
}

// Builds the world matrix of a minigame zone object and tests its bounding box
// against the view; sets a visibility flag on `obj`.
void wt_002cf058(u8* self, MGObj* obj) asm("_Z27Ti__MiniGame___prepare_zonejjjj");
void wt_002cf058(u8* self, MGObj* obj) {
    T2cf* t = obj->zone;
    if (t->kind != 3) return;
    f32 zero = 0.0f;
    V2cf zone_pos(t->x, t->y, t->z, zero);
    M2cf m;
    fmatrix_set_identity(&m);
    trans2cf(&m, &zone_pos);
    V2cf lo, hi;
    Box2cf box;
    lo.x = 1.0f;
    lo.y = 1.0f;
    hi.x = -1.0f;
    hi.y = -1.0f;
    lo.z = 1.0f;
    lo.w = zero;
    hi.z = -1.0f;
    hi.w = zero;
    func_001444c8(&box, &hi, &lo);
    dk__Aabbox__mulMatrix(&box, &m);
    if (vf_culling(self, &box)) obj->flags_68 |= 1;
    else obj->flags_68 &= ~1;
}

// Calls the current minigame's virtual function at vtable offset 0x14 (entry 5) with three
// arguments, if there is a minigame.
void minigame_current_call_slot20(u32 a0, u32 a1, u32 a2) {
    MG* o = ti_mini_game_current;
    if (o != 0) {
        o->vt->slot_14(o, a0, a1, a2);
    }
}

// Calls the current minigame's virtual function at vtable offset 0x20 (entry 8); returns 1 if
// there is no minigame.
u32 Ti__MiniGame__current_vcall20(u32 a0) asm("_Z29Ti__MiniGame__current_vcall20jjjj");
u32 Ti__MiniGame__current_vcall20(u32 a0) {
    MG* o = ti_mini_game_current;
    if (o != 0) {
        return o->vt->slot_20(o, a0);
    }
    return 1;
}

// Minigame collision check: during a minigame, two objects that both have flag 0x8000000 may
// collide only if their field_af4 (probably team) matches; otherwise returns 1.
s32 Ti__MiniGame__check_obj_collision_ok(u8* pa, u8* pb) {
    MGObj* a = (MGObj*)pa;
    MGObj* b = (MGObj*)pb;
    if (ti_mini_game_current && (a->flags_588 & 0x8000000) && (b->flags_588 & 0x8000000))
        return a->field_af4 == b->field_af4;
    return 1;
}

u32 Ti::MiniGame::exec() { return Ti__IntervalVoice__update_all(this); }
