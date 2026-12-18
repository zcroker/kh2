/*
 * System overview: flares (a pool of small objects that push each other apart).
 * What it does in the game: keeps a pool of 30 flare objects with collision; a task pushes them
 * apart from each other and out of the field's collision shapes every frame. Probably the light
 * orbs or drops that float around in some battles.
 * Main class: Ts::FLARE (Init, IsEmpty, Alloc, Free, next, set_pos, set_radius,
 * resolve_collision). Key functions: Ts__ExecAllFlare and its finalizer, CreateTask,
 * CollisionMake.
 * Connections: YS::COLLISION (make, set), YS::OBJ, ryj::EFFECT (is_active), AREA::GetAllocator
 * (the area heap, src/common/area.cpp), FIELD::CreateTask, ys_player.
 */
#include "flare.hpp"

// Ts::FLARE (0x2e9248-0x2e99c8): a pool of 30 flare objects with collision. A task pushes them
// apart from each other and out of the field's collision shapes every frame. The 128-bit lq/sq
// copies and VU0 vector math are hand-written inline asm (VU0 macro code), as in the original.

struct VEC {
    f32 x, y, z, w;
    VEC() {}
    VEC(const VEC& o) {
        asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory");
    }
    VEC& operator=(const VEC& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    VEC operator*(f32 s) const {
        VEC r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
            : : "r"(&r), "r"(this), "f"(s) : "$8", "memory");
        return r;
    }
    VEC operator+(const VEC& b) const {
        VEC r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
            : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
    VEC operator-(const VEC& b) const {
        VEC r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
            : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
} __attribute__((aligned(16)));

// YS::COLLISION (32 bytes).
struct COLLISION {
    u8 d0[12];
    s32 f12;
    VEC pos;
    COLLISION() { f12 = 0; }
    ~COLLISION() {}
};

struct FLARE_OBJ {
    VEC pos;            // 0
    COLLISION col;      // 16
    s32 f48;            // 48
    f32 x;              // 52
    f32 y;              // 56
    void* eff;          // 60
    FLARE_OBJ();
    ~FLARE_OBJ() {}
    static void* operator new(u32, void* p) { return p; }
};

struct HEAP { void** vt; };
typedef void* (*ALLOC_FN)(HEAP*, s32, s32);
HEAP* GetAllocator(void) asm("_ZN4AREA12GetAllocatorEv");
u8* CreateTask(s32, s32, void (*)(void*)) asm("_ZN5FIELD10CreateTaskEiiPFvP4TASKE");
s32 EffectIsActive(void*) asm("_ZN3ryj6EFFECT9is_activeEv");
void CollisionMake(COLLISION*, s32, f32, f32) asm("_ZN2YS9COLLISION4makeEiff");

extern "C" void func_00106420(void*);

struct FLARE_POOL {
    FLARE_OBJ item[30];
    s32 free[30];
    s32 count;
    static void* operator new(u32 n) {
        HEAP* h = GetAllocator();
        return ((ALLOC_FN)h->vt[0])(h, n, 0);
    }
    static void operator delete(void* p) { func_00106420(p); }
};

// The field's collision shapes the flares are pushed out of.
struct FIELD_COLS {
    s32 count;
    COLLISION e[4];
};

extern "C" {
extern u8* flare_task;          // the task
extern void* ys_player;
FLARE_POOL* flare_pool;
s32 flare_alloc_count;
s32 YS__OBJ__is_exist(void*);
void* func_0016bba8(void*, s32, void*);
void YS__COLLISION__set(COLLISION*, void*, void*);
s32 state_dispatch_0_1_3(COLLISION*, COLLISION*);
void body_pushout_if_round(COLLISION*, COLLISION*, VEC*);
double fptodp(f32);           // float_to_double
s32 dpcmp(double, double);   // double_compare
u32 func_001dc9e0(void*);
VEC* func_001dc5f8(void*);
FLARE_OBJ* Ts__FLARE__next(FLARE_OBJ*);
void Ts__FLARE__set_pos(FLARE_OBJ*, const VEC&);
void Ts__FLARE__resolve_collision(FLARE_OBJ*);
}
FIELD_COLS ts_flare_field_collisions;

extern "C" {

// Collects the field's collision shapes.
void Ts__ExecAllFlare(void) {
    void* x = 0;
    ts_flare_field_collisions.count = 0;
    void* s = ys_player;
    if (!YS__OBJ__is_exist(s)) return;
    while ((x = func_0016bba8(s, 4, x))) {
        YS__COLLISION__set(&ts_flare_field_collisions.e[ts_flare_field_collisions.count], s, x);
        ts_flare_field_collisions.count++;
    }
}

void func_002e92e8(void*) {
    Ts__ExecAllFlare();
    FLARE_OBJ* o = Ts__FLARE__next(0);
    while (o) {
        Ts__FLARE__resolve_collision(o);
        o = Ts__FLARE__next(o);
    }
}

void Ts__ExecAllFlareFinalizer(void*) {
    delete flare_pool;
    flare_pool = 0;
    flare_task = 0;
}

}  // extern "C"

FLARE_OBJ::FLARE_OBJ() {
    f48 = 0;
    eff = 0;
}

extern "C" {

// Flare collision: pushes this flare and every overlapping flare apart (half each), then
// pushes it out of the fixed collision bodies. Drops its effect when finished.
void Ts__FLARE__resolve_collision(FLARE_OBJ* self) {
    Ts__FLARE__next(0);
    if (self->eff != 0 && !EffectIsActive(self->eff)) self->eff = 0;
    VEC push;
    FLARE_OBJ* o = 0;
    while ((o = Ts__FLARE__next(o)) != 0) {
        if (o != self && state_dispatch_0_1_3(&self->col, &o->col)) {
            body_pushout_if_round(&self->col, &o->col, &push);
            Ts__FLARE__set_pos(o, VEC(o->pos) + push * 0.5f);
            Ts__FLARE__set_pos(self, VEC(self->pos) + push * -0.5f);
        }
    }
    s32 i;
    for (i = 0; i < ts_flare_field_collisions.count; i++) {
        if (state_dispatch_0_1_3(&self->col, &ts_flare_field_collisions.e[i])) {
            body_pushout_if_round(&self->col, &ts_flare_field_collisions.e[i], &push);
            Ts__FLARE__set_pos(self, VEC(self->pos) - push);
        }
    }
}

void Ts__FLARE__set_radius(FLARE_OBJ* p, f32 x, f32 y) {
    p->y = y;
    p->x = x;
    if (dpcmp(0.0, fptodp(y)) < 0) CollisionMake(&p->col, 0, x, y);
    else CollisionMake(&p->col, 3, x, x);
}

void Ts__FLARE__set_pos(FLARE_OBJ* a, const VEC& b) {
    a->pos = b;
    a->col.pos = b;
    void* o = a->eff;
    if (o && func_001dc9e0(o)) *func_001dc5f8(a->eff) = b;
}

}  // extern "C"

namespace Ts {

// Inits the flares: on first use creates the flare task and the 30-entry pool; then
// resets the free list and count.
void FLARE::Init() {
    if (flare_task == 0) {
        u8* t = CreateTask(1, 0x501e, func_002e92e8);
        flare_task = t;
        *(void (**)(void*))(t + 0x30) = Ts__ExecAllFlareFinalizer;
        FLARE_POOL** pp = &flare_pool;
        FLARE_POOL* p = new FLARE_POOL;
        s32 i;
        for (i = 0; i < 30; i++) p->free[i] = i;
        p->count = 30;
        *pp = p;
    }
    FLARE_POOL* q = flare_pool;
    flare_alloc_count = 0;
    s32 j;
    for (j = 0; j < 30; j++) q->free[j] = j;
    q->count = 30;
}

}  // namespace Ts

extern "C" {

// The next object in use after p (0: the first).
FLARE_OBJ* Ts__FLARE__next(FLARE_OBJ* p) {
    FLARE_POOL* pool = flare_pool;
    FLARE_OBJ* q = p ? p + 1 : pool->item;
    while (q < pool->item + 30) {
        s32 idx = q - pool->item;
        s32 n = pool->count;
        s32 j;
        for (j = 0; j < n; j++) if (pool->free[j] == idx) { q++; break; }
        if (j == n) return q;
    }
    return 0;
}

}  // extern "C"

namespace Ts {

u32 FLARE::IsEmpty() {
    return flare_pool->count == 30;
}

}  // namespace Ts

extern "C" {

// Takes a flare object from the free pool and constructs it.
FLARE_OBJ* Ts__FLARE__Alloc(void) {
    flare_alloc_count++;
    FLARE_POOL* p = flare_pool;
    p->count--;
    FLARE_OBJ* obj = &p->item[p->free[p->count]];
    new (obj) FLARE_OBJ;
    return obj;
}

// Returns a flare object to the free pool.
void Ts__FLARE__Free(FLARE_OBJ* e) {
    FLARE_POOL* p = flare_pool;
    flare_alloc_count--;
    s32 n = p->count;
    s32* s = (s32*)((u8*)(n * 4) + (u32)p->free);
    n++;
    p->count = n;
    *s = e - p->item;
}

}  // extern "C"
