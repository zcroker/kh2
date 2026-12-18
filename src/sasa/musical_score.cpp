/*
 * System overview: Atlantica musical minigame, score display.
 * What it does in the game: draws the score counters of the Atlantica rhythm minigame (the
 * current score, combo and maximum combo numbers) as 2D sprites.
 * Main classes: sa::MUSICAL_SCORE (create, destroy, update, setBaseParent), sa::MUSICAL_SCORE_BASE
 * (create, updateInit), sa::MUSICAL_SCORE1 (init, update).
 * Key functions: musical_score_create_counters, musical_score1_new, musical_combo_ptr,
 * musical_max_combo_ptr, sa__MUSICAL__getSuccessNg (hit/miss result).
 * Globals: sa_musical_score_vtable, dk_obj2d_heap.
 * Connections: dk::Obj2D and dk::Sprite (2D objects), the other musical files in this folder
 * (musical_combo.cpp, musical_input.cpp, musical_target.cpp, musical_2d.cpp).
 */
// sa::MUSICAL_SCORE: the score counters of the musical (Atlantica) minigame (vtables 0x35e168, 0x35e190).
// Linked unit 0x228f18-0x229840.
#include "../common/types.h"

struct AVT228f18 { void* (*alloc)(struct Alc228f18*, u32, u32); };
struct Alc228f18 { AVT228f18* vt; };
struct Mgr228f18 { u8 pad[20]; Alc228f18* a; };

typedef u8* (*AllocFn)(u8*, u32, u32);

extern "C" {
extern Mgr228f18* dk_obj2d_heap;
extern u8 dk_obj2d_vtable[];
extern u8 dk_sprite_vtable[];
extern u8 sa_musical_score_vtable[];
extern u8 sa_musical_score1_vtable[];
void func_0031a838(void*);
void func_00239700(void*);
void* musical_combo_ptr();
void* musical_max_combo_ptr();
s32 sa__MUSICAL__getSuccessNg(void);
s32 func_0022b9e0(void);
s32 func_0022b720(void);
void dk__Sprite__create(void*, s32, s32, s32, s32, s32);
void dk__Obj2D__DoubleSuicideOn(void*);
void dk_sprite_set_parent(void*, s32);
s32 dk_obj2d_is_registered(void*);
void func_00138c10(void*, s32);
void func_00139660(void*);
void func_00139688(void*);
s32 func_0023aa98(void*);
void func_00138c68(void*, s32, s32);
u8* func_0014aba8(void*);
void dk__Obj2D__setLocalPauseGroup(s32);
void dk__Obj2D__resetLocalPauseGroup(s32);
void dk__Obj2D__update(void*);
void func_00150260(u8*, u32, s32, u32*);
void func_001395a8(u8*);
}
u32 dk_Obj2D_create(void*, s32, s32) asm("_ZN2dk5Obj2D6createEii");

s32 sa_musical_score_counter_desc[14] = { 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4a, 0x3e, 0x3f, 0 };
s32 D_0035e0a8[14] = { 0x4f, 0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x4c, 0x4d, 0 };
s32 D_0035e0e0[13] = { 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x30, 0x31 };
s32 D_0035e114[1] __attribute__((aligned(4))) = { 5 };
s32 D_0035e118[6] __attribute__((aligned(4))) = { 1, 5, 9, 13, 17, 0 };
s32 D_0035e130[6] = { 2, 6, 10, 14, 18, 0 };
s32 D_0035e148[6] = { 3, 7, 11, 15, 19, 0 };

// 408-byte dk::Sprite element.
struct Nd94 { u8 p0[0x188]; s32 x188; struct Nd94* parent; s32 x190; u8 p194[4]; };
// Counter description (the s32 tables sa_musical_score_counter_desc etc.): x0 = digit sprite, x28 = blank digit.
struct Desc94 { s32 x0; u8 p4[0x24]; s32 x28; s32 x2c; s32 x30; };
// sa::MUSICAL_SCORE counter: xb40 points at the shown value (or at xb50), xb44 = last shown value,
// xb48 = digit count, xb4c = Desc94*.
struct Ow94 { u8 p0[0x18]; Nd94 root; Nd94 elems[6]; u8 pad[0xb40 - 0x18 - 408*7]; s32 xb40; s32 xb44; s32 xb48; u32 xb4c; s32 xb50; };
#define OW94_CHECK(T, f, off) typedef char check_##T##_##f[((u32)&((T*)0)->f == (off)) ? 1 : -1]
OW94_CHECK(Nd94, x188, 0x188);
OW94_CHECK(Nd94, parent, 0x18c);
OW94_CHECK(Desc94, x28, 0x28);
OW94_CHECK(Desc94, x30, 0x30);
OW94_CHECK(Ow94, elems, 0x1b0);
OW94_CHECK(Ow94, xb40, 0xb40);
OW94_CHECK(Ow94, xb50, 0xb50);

void sa__MUSICAL_SCORE__create(Ow94* o, s32 n, s32 b, Desc94* d);
void sa__MUSICAL_SCORE_BASE__create(void* a0, s32 a1);
void func_00229830(Ow94* o);

static inline void* w1992_kalloc(u32 n) { Alc228f18* a = dk_obj2d_heap->a; return a->vt->alloc(a, n, 0); }
struct B228f18 { u32 vt; u8 pad[8]; u8 m12[12]; B228f18() { vt = (u32)dk_obj2d_vtable; func_0031a838(m12); } };
struct Sub228f18 : B228f18 { u8 m24[408 - 24]; Sub228f18() { vt = (u32)dk_sprite_vtable; func_00239700(m24); } };
struct Mid228f18 : B228f18 { Mid228f18() { vt = (u32)sa_musical_score_vtable; } };
struct Outer228f18 : Mid228f18 { Sub228f18 subs[7]; u8 tail[20];
  void* operator new(unsigned int n) { return w1992_kalloc(n); } };
struct B0228f18 { u32 vt; u8 pad[8]; u32 f12; u8 pad2[8]; B0228f18() { vt = (u32)sa_musical_score_vtable; f12 = 0; } };
struct Outer0228f18 : B0228f18 { Sub228f18 subs[7]; u8 tail[20];
  void* operator new(unsigned int n) { return w1992_kalloc(n); } };

// Musical event: creates the score counters.
void musical_score_create_counters() {
    Outer0228f18* a = new Outer0228f18;
    sa__MUSICAL_SCORE__create((Ow94*)a, 3, (s32)musical_combo_ptr(), (Desc94*)sa_musical_score_counter_desc);
    Outer228f18* b = new Outer228f18;
    sa__MUSICAL_SCORE__create((Ow94*)b, 3, (s32)musical_max_combo_ptr(), (Desc94*)D_0035e0a8);
    Outer228f18* c = new Outer228f18;
    sa__MUSICAL_SCORE__create((Ow94*)c, 3, (s32)D_0035e114, (Desc94*)D_0035e0e0);
}

struct W1572_Obj { u8 pad[388]; s32 id; s32 val; u8 pad2[12]; };
struct W1572_Vt { u8 pad[28]; void (*fn)(void*); };
struct W1572_Mgr { W1572_Vt* vt; u8 pad[428]; W1572_Obj objs[5]; u8 pad3[2472 - 432 - 5 * 408]; s32 cur; };

struct S229 { u8 pad[392]; s32 f392; u32 f396; u32 f400; };
static inline void init229(S229* s, u32 x, u32 y) { dk__Sprite__create((u8*)s, 2800, x, y, 21, 11); s->f396 = 0; s->f392 = 22; }

// Sets up the first score counter of the Atlantica rhythm minigame and its sprite.
void sa__MUSICAL_SCORE1__init(u8* p) {
    sa__MUSICAL_SCORE_BASE__create(p, 2800);
    ((W1572_Mgr*)p)->cur = sa__MUSICAL__getSuccessNg();
    u32 x = func_0022b9e0();
    u32 y = func_0022b720();
    S229* s = (S229*)(p + 24);
    init229(s, x, y);
    dk__Obj2D__DoubleSuicideOn((u8*)s);
    if (!s->f396) return;
    s->f400 = 0;
    dk__Obj2D__DoubleSuicideOn((u8*)s);
    if (!s->f400) return;
    dk_sprite_set_parent((u8*)s, 0);
}


// Per-frame update of the rhythm minigame score display: reads success/failure
// counts and creates or updates the digit sprites.
void sa__MUSICAL_SCORE1__update(W1572_Mgr* m) {
    m->vt->fn(m);
    s32 success_count = sa__MUSICAL__getSuccessNg();
    if (m->cur != success_count) {
        s32 a = func_0022b9e0();
        s32 b = func_0022b720();
        s32 i;
        s32 n = 6 - success_count;
        i = 1;
        if (i < n) {
            W1572_Obj* o = m->objs;
            s32 j = 0;
            i = n - 1;
            do {
                if (dk_obj2d_is_registered(o) == 0) {
                    dk__Sprite__create(o, 0xaf0, a, b, D_0035e118[j], 11);
                    o->val = D_0035e130[j];
                } else if (o->id == D_0035e148[j]) {
                    func_00138c10(o, D_0035e118[j]);
                    o->val = D_0035e130[j];
                }
                j++; o++;
            } while (--i != 0);
        }
        s32 k;
        for (k = m->cur; k < success_count; k++) {
            if (k >= 5) break;
            func_00138c10(&m->objs[4 - k], D_0035e148[4 - k]);
        }
    }
    m->cur = success_count;
}

// Allocates the first Atlantica score display from the 2D heap, builds its five sprites
// and inits it.
void musical_score1_new() {
    u8* h = *(u8**)((u8*)dk_obj2d_heap + 20);
    u8* o = (**(AllocFn**)h)(h, 2476, 0);
    ((B0228f18*)o)->f12 = 0;
    *(u8**)o = sa_musical_score1_vtable;
    u8* e = o + 24;
    s32 i = 5;
    do {
        *(u8**)e = dk_obj2d_vtable;
        func_0031a838(e + 12);
        *(u8**)e = dk_sprite_vtable;
        func_00239700(e + 24);
        e += 408;
    } while (--i != -1);
    sa__MUSICAL_SCORE1__init(o);
}

void sa__MUSICAL_SCORE_BASE__create(void* obj, s32 a1) { dk_Obj2D_create(obj, a1, 11); }

// Object returned by func_0014aba8.
struct Pause94 { u8 pad_0[0xfc]; u32 field_fc; /* 0xfc, nonzero = local pause group on */ };
OW94_CHECK(Pause94, field_fc, 0xfc);

// Atlantica score display: pauses or resumes its own pause group depending on the pause
// flag, then updates the 2D object.
void sa__MUSICAL_SCORE_BASE__updateInit(void* obj) {
    Pause94* p = (Pause94*)func_0014aba8(obj);
    if (p->field_fc != 0) {
        dk__Obj2D__setLocalPauseGroup(11);
    } else {
        dk__Obj2D__resetLocalPauseGroup(11);
    }
    dk__Obj2D__update(obj);
}

// Destroys an Atlantica display object through its delete method.
void func_00229498(u8* p) {
    if (p != 0) {
        (*(void (**)(u8*))(*(u8**)p + 16))(p);
    }
}

static inline void setParent_2294c8(Nd94* n, Nd94* p) {
    n->parent = p;
    dk__Obj2D__DoubleSuicideOn(n);
    if (n->parent) {
        n->x190 = 0;
        dk__Obj2D__DoubleSuicideOn(n);
        if (n->x190) dk_sprite_set_parent(n, 0);
    }
}

// Creates the rhythm minigame score layout with `n` elements: digit sprites,
// parent links and the score base widget.
void sa__MUSICAL_SCORE__create(Ow94* o, s32 n, s32 b, Desc94* d) {
    s32 i = 0;
    s32 r1 = func_0022b9e0();
    s32 r2 = func_0022b720();
    o->xb48 = n;
    o->xb40 = b;
    o->xb4c = (u32)d;
    dk__Sprite__create(&o->root, 2800, r1, r2, d->x2c, 11);
    s32 k = o->xb48 - 1;
    for (; i < o->xb48; i++, k--) {
        Nd94* e = &o->elems[i];
        dk__Sprite__create(e, 2800, r1, r2, ((Desc94*)o->xb4c)->x0, 11);
        setParent_2294c8(e, &o->root);
        dk__Obj2D__DoubleSuicideOn(e);
        func_00139660(e);
        func_00139688(e);
        func_00138c68(e, k * func_0023aa98((u8*)o + 456), 0);
    }
    sa__MUSICAL_SCORE_BASE__create(o, 2800);
    setParent_2294c8(&o->root, 0);
    func_00229830(o);
    o->xb44 = -1;
}

namespace dk { struct Sprite; }
namespace sa {
struct MUSICAL_SCORE { void setBaseParent(dk::Sprite*, int); };

// Sets the parent sprite of the Atlantica score display (unlinking it if the parent is
// gone) and its base value.
void MUSICAL_SCORE::setBaseParent(dk::Sprite* parent, int base) {
    Ow94* self = (Ow94*)this;
    Nd94* s = &self->root;
    s->parent = (Nd94*)parent;
    dk__Obj2D__DoubleSuicideOn(s);
    if (s->parent != 0) {
        s->x190 = 0;
        dk__Obj2D__DoubleSuicideOn(s);
        if (s->x190 != 0) {
            dk_sprite_set_parent(s, 0);
        }
    }
    self->xb50 = base;
    self->xb40 = (s32)&self->xb50;
}
}  // namespace sa

// Destroys the Atlantica score display through its delete method.
void sa__MUSICAL_SCORE__destroy(u8* p) {
    if (p != 0) {
        (*(void (**)(u8*))(*(u8**)p + 16))(p);
    }
}

// Per-frame update of the rhythm score layout elements.
void sa__MUSICAL_SCORE__update(u8* o) {
    u32 buf[6];
    s32 i;
    s32 j;
    Ow94* w = (Ow94*)o;
    u32 cur = *(u32*)w->xb40;
    if ((u32)w->xb44 != cur) {
        func_00150260((u8*)w->xb4c, cur, 6, buf);
        for (i = w->xb48 - 1; i >= 0; i--) {
            u8* e = (u8*)&w->elems[i];
            func_00138c10(e, buf[i]);
            func_001395a8(e);
        }
        for (j = w->xb48 - 1; j > 0; j--) {
            Desc94* t = (Desc94*)w->xb4c;
            if (buf[j] != (u32)t->x0) break;
            func_00138c10(&w->elems[j], t->x28);
        }
    }
    w->xb44 = cur;
}

void func_00229830(Ow94* o) {
    o->root.x188 = ((Desc94*)o->xb4c)->x30;
}
