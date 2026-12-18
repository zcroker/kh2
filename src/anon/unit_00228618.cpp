/*
 * System overview: Musical (Atlantica) minigame gauges and selectors (vtables 0x35e028, 0x35e050).
 * Classes: sa::MUSICAL_GAUGE3 (4), sa::MUSICAL_GAUGE4 (4).
 * Functions: sa::MUSICAL_GAUGE3::init, sa::MUSICAL_GAUGE4::init, sa::MUSICAL_GAUGE3::create,
 *   sa::MUSICAL_GAUGE3::update, sa::MUSICAL_GAUGE4::create, sa::MUSICAL_GAUGE4::update,
 *   musical_create_score_displays, sa::MUSICAL_GAUGE3::calcCursorPos,
 *   sa::MUSICAL_GAUGE4::call_slot7_and_update.
 * Uses: sa::MUSICAL, YI::SEQUENCE, dk::Obj2D, dk::Sprite, sa::MUSICAL_SCORE_BASE, dk_obj2d_heap,
 *   dk_obj2d_is_registered, dk_obj2d_vtable, dk_sprite_set_parent.
 */
// Musical (Atlantica) minigame gauges and selectors (vtables 0x35e028, 0x35e050). Linked unit 0x228618-0x228f18.
#include "../common/types.h"
#include "unit_001391c8_structs.hpp"
#include "unit_0014ecb8_structs.hpp"

#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QV {
    f32 x, y, z, w;
    QV() {}
    void unit() { asm volatile("sqc2 $vf0, 0(%0)" : : "r"(this) : "memory"); }
    QV(const QV& o) { QCOPY(this, &o); }
    QV& operator=(const QV& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));

struct W_w {
    u8 pad[0x188];
    s32 x188;
    void* x18c;
    s32 x190;
    u8 pad2[4];
};
struct O_w3 {
    u8 pad[0x18];
    W_w w[3];
};
struct C8BD8Sel {
    u8 pad[0x188];
    s32 f188;
    void* f18c;
    s32 f190;
};
struct C8BD8O {
    u8 pad0[0x1b0];
    C8BD8Sel s1b0;
    u8 pad[0x348 - 0x1b0 - sizeof(C8BD8Sel)];
    C8BD8Sel s348;
    u8 padb[0x4e0 - 0x348 - sizeof(C8BD8Sel)];
    f32 f4e0;
    f32 f4e4;
    s32 f4e8;
};
struct W78Alloc;
typedef u8* (*W78AllocFn)(W78Alloc*, s32, s32);
struct W78Alloc { W78AllocFn* vt; };
struct W78Item { void* vt; u8 p4[8]; u8 m1[12]; u8 m2[384]; };
typedef u8* (*AF)(void*, s32, s32);

extern "C" {
void func_0031a838(void*);
void func_00239700(void*);
void* musical_score_ptr(void);
void sa__MUSICAL_SCORE__create(void*, s32, void*, void*);
void sa__MUSICAL_SCORE_BASE__create(void*, s32);
s32 func_0022b9e0(void);
s32 func_0022b720(void);
void dk__Sprite__create(void*, s32, s32, s32, s32, s32);
void dk__Obj2D__DoubleSuicideOn(void*);
void dk_sprite_set_parent(void*, s32);
s32 sa__MUSICAL__getScore(void);
void YI__SEQUENCE__SetScaleY(void* p, f32 v);
void sa__MUSICAL__setScore(s32);
QV vec_spring_damper_step(QV, QV, QV, f32, f32, f32, f32);
void func_00138c68(void*, s32, s32);
void func_00138c10(void*, s32);
s32 dk_obj2d_is_registered(void*);
void func_00139570(void*);
void func_00139580(void*);
}

extern u8* dk_obj2d_heap;
extern u8 sa_musical_score_vtable[];
extern u8 dk_obj2d_vtable[];
extern u8 dk_sprite_vtable[];
s32 D_0035dfb0[14] = { 0x96, 0x97, 0x98, 0x99, 0x9a, 0x9b, 0x9c, 0x9d, 0x9e, 0x9f, 0xa0, 0x94, 0x95, 0 };
s32 D_0035dfe8[13] = { 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7, 0xa8, 0xa9, 0xaa, 0xab, 0xac, 0x91, 0x92 };
s32 D_0035e01c[1] __attribute__((aligned(4))) = { 30000 };
extern u8 sa_musical_gauge4_vtable[];
extern u8 sa_musical_gauge3_vtable[];

static inline u8* alloc(s32 n) {
    void* a = (void*)((Obj2DManager*)dk_obj2d_heap)->allocator;
    return (**(AF**)a)(a, n, 0);
}
static inline void elems(u8* e) {
    s32 i;
    for (i = 6; i != -1; i--) {
        *(void**)e = dk_obj2d_vtable;
        func_0031a838(e + 12);
        *(void**)e = dk_sprite_vtable;
        func_00239700(e + 24);
        e += 408;
    }
}

// Creates the score counter displays of the Atlantica rhythm minigame.
void musical_create_score_displays(void) {
    u8* o = alloc(2900);
    ((Obj2DData*)o)->flags = 0;
    *(void**)o = sa_musical_score_vtable;
    elems(o + 24);
    sa__MUSICAL_SCORE__create(o, 6, musical_score_ptr(), D_0035dfb0);
    o = alloc(2900);
    *(void**)o = dk_obj2d_vtable;
    func_0031a838(o + 12);
    *(void**)o = sa_musical_score_vtable;
    elems(o + 24);
    sa__MUSICAL_SCORE__create(o, 6, D_0035e01c, D_0035dfe8);
}

static inline void Upd_w(W_w* w) {
    dk__Obj2D__DoubleSuicideOn(w);
    if (w->x18c) {
        w->x190 = 0;
        dk__Obj2D__DoubleSuicideOn(w);
        if (w->x190)
            dk_sprite_set_parent(w, 0);
    }
}

// Creates the Atlantica musical gauge type 4: the score base on layer 2800 and three
// sprites (sequences 32, 30 and 35), the second one parented to the first.
void sa__MUSICAL_GAUGE4__create(O_w3* o) {
    sa__MUSICAL_SCORE_BASE__create(o, 2800);
    W_w* w1 = &o->w[1];
    W_w* w2 = &o->w[2];
    s32 a = func_0022b9e0();
    s32 b = func_0022b720();
    W_w* w0 = &o->w[0];
    dk__Sprite__create(w0, 2800, a, b, 32, 11);
    w0->x188 = 33;
    w0->x18c = 0;
    Upd_w(w0);
    dk__Sprite__create(w1, 2800, a, b, 30, 11);
    w1->x18c = w0;
    Upd_w(w1);
    dk__Sprite__create(w2, 2800, a, b, 35, 11);
    w2->x188 = 36;
    w2->x18c = 0;
    Upd_w(w2);
}

static inline f32 w1781_clamp(f32 x, f32 lo, f32 hi) {
    f32 r;
    if (x < lo) r = lo;
    else if (hi < x) r = hi;
    else r = x;
    return r;
}

// Atlantica gauge 4 update: scales the gauge by the remaining part of the score (out of 10000).
void sa__MUSICAL_GAUGE4__update(u8* self) {
    f32 v = (f32)sa__MUSICAL__getScore() / 10000.0f;
    v = w1781_clamp(v, 0.0f, 1.0f);
    v = 1.0f - v;
    v = w1781_clamp(v, 0.0f, 1.0f);
    YI__SEQUENCE__SetScaleY(self + 0x1c8, v);
}

void sa__MUSICAL_GAUGE4__call_slot7_and_update(void** p) {
    (*(void (***)(void*))p)[7](p);
    sa__MUSICAL_GAUGE4__update((u8*)p);
}

// Allocates the fourth Atlantica gauge display from the 2D heap, builds its three
// sprites and creates it.
void sa__MUSICAL_GAUGE4__init(void) {
    W78Alloc* a = (W78Alloc*)((Obj2DManager*)dk_obj2d_heap)->allocator;
    u8* v = a->vt[0](a, 1248, 0);
    ((Obj2DData*)v)->flags = 0;
    *(u8**)v = sa_musical_gauge4_vtable;
    W78Item* it = (W78Item*)(v + 24);
    s32 i = 2;
    do {
        it->vt = dk_obj2d_vtable;
        func_0031a838(it->m1);
        it->vt = dk_sprite_vtable;
        func_00239700(it->m2);
        it++;
    } while (--i != -1);
    sa__MUSICAL_GAUGE4__create((O_w3*)v);
}

static inline void Settle228(u8* m) {
    dk__Obj2D__DoubleSuicideOn(m);
    if (((DkSprite*)m)->parent) {
        ((DkSprite*)m)->parent_seq = 0;
        dk__Obj2D__DoubleSuicideOn(m);
        if (((DkSprite*)m)->parent_seq) dk_sprite_set_parent(m, 0);
    }
}

// Creates the third Atlantica gauge: the two sprites (one a child of the other) and the
// starting score.
void sa__MUSICAL_GAUGE3__create(u8* o) {
    u8* m1 = o + 432;
    u8* m2 = o + 24;
    sa__MUSICAL_SCORE_BASE__create(o, 2800);
    u32 a = func_0022b9e0();
    u32 b = func_0022b720();
    dk__Sprite__create(m2, 2800, a, b, 28, 11);
    ((DkSprite*)m2)->sq_num = 29;
    dk__Sprite__create(m1, 2800, a, b, 23, 11);
    ((DkSprite*)m1)->parent = (u32)m2;
    Settle228(m1);
    ((DkSprite*)m2)->parent = 0;
    Settle228(m2);
    ((C8BD8O*)o)->f4e0 = ((C8BD8O*)o)->f4e4 = 0.0f;
    ((C8BD8O*)o)->f4e8 = sa__MUSICAL__getScore();
}

static inline __attribute__((always_inline)) void c8bd8_setflag(C8BD8Sel* s, void* f) {
    s->f18c = f;
    dk__Obj2D__DoubleSuicideOn(s);
    if (s->f18c) {
        s->f190 = 0;
        dk__Obj2D__DoubleSuicideOn(s);
        if (s->f190) dk_sprite_set_parent(s, 0);
    }
}

// Moves the cursor on the Atlantica musical gauge (type 3): springs the cursor toward
// the current score position and creates or updates the cursor sprites.
void sa__MUSICAL_GAUGE3__calcCursorPos(C8BD8O* o) {
    s32 v = ((s32 (*)(C8BD8O*))sa__MUSICAL__getScore)(o);
    s32 c = v < -10000 ? -10000 : (v > 10000 ? 10000 : v);
    sa__MUSICAL__setScore(c);
    v = v / 100;
    v = v < -100 ? -100 : (v > 100 ? 100 : v);
    QV a, b, d;
    v = -v;
    a.unit(); b.unit(); d.unit();
    f32 f = o->f4e0;
    d.x = (f32)v;
    o->f4e4 = f;
    a.x = f;
    b.x = f;
    b = vec_spring_damper_step(b, d, a, 0.4f, 1.2f, 0.5f, 0.1f);
    o->f4e0 = b.x;
    func_00138c68(&o->s1b0, 0, (s32)b.x);
    if (o->f4e8 != c) {
        C8BD8Sel* s1 = &o->s1b0;
        func_00138c10(s1, o->f4e8 >= c ? 24 : 26);
        s1->f188 = 23;
        if (c >= 6000) {
            C8BD8Sel* s = &o->s348;
            if (!dk_obj2d_is_registered(s)) {
                s32 r0 = func_0022b9e0();
                s32 r1 = func_0022b720();
                dk__Sprite__create(s, 2800, r0, r1, 25, 11);
                c8bd8_setflag(s, s1);
                func_00139580(s);
            } else {
                func_00138c10(s, 25);
                func_00139580(s);
            }
        } else {
            if (dk_obj2d_is_registered(&o->s348)) func_00139570(&o->s348);
        }
    }
    o->f4e8 = c;
}

void sa__MUSICAL_GAUGE3__update(void** o) {
    ((void (*)(void**))(*(void***)o)[7])(o);
    sa__MUSICAL_GAUGE3__calcCursorPos((C8BD8O*)o);
}

static inline u8* alloc_obj(s32 size) {
    u8* a = (u8*)((Obj2DManager*)dk_obj2d_heap)->allocator;
    return (**(AF**)a)(a, size, 0);
}

// Allocates the third Atlantica gauge display from the 2D heap, builds its three sprites
// and creates it.
void sa__MUSICAL_GAUGE3__init(void) {
    u8* v = alloc_obj(1260);
    u8* e;
    s32 i;
    ((Obj2DData*)v)->flags = 0;
    *(u32*)v = (u32)sa_musical_gauge3_vtable;
    e = v + 24;
    for (i = 2; i != -1; i--) {
        *(u32*)e = (u32)dk_obj2d_vtable;
        func_0031a838(e + 12);
        *(u32*)e = (u32)dk_sprite_vtable;
        func_00239700(e + 24);
        e += 408;
    }
    sa__MUSICAL_GAUGE3__create(v);
}
