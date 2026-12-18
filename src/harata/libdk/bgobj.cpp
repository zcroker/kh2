/*
 * System overview: background objects of the map (moving or animated scenery).
 * What it does in the game: the parts of a level that are models but not characters, such as
 * doors, platforms, machinery and the sky: their animation, colour, visibility and drawing.
 * Main classes: dk::BgObj (one background object) and dk::Sky.
 * Key functions: ctor/dtor, update/updateAnimation/initMotionTime, calcMatrix/move, setColor,
 * setBoundingBox/calcMotionBoundingBox, show/hide/showGroup/hideGroup/showNth/hideNth/getNth,
 * stop/stopGroup, draw/drawList, startTask, reapStopped (the destroy list).
 * Globals: the object lists (all objects, the draw list, the destroy list).
 * Connections: part of dk::Map (map.cpp): models come from dk::MapFile and are kn::ModelObj
 * (naka engine); dk::Octree and dk::Aabbox for culling and collision boxes. Scripts and
 * events show/hide groups (see sasa/event_layout.cpp). The file goes on in
 * src/anon/unit_001611a8.cpp.
 */
// dk::BgObj (0x15f7f0-0x1610c0; the file goes on in unit_001611a8.cpp): the map's background objects. A small derived class (ctor
// C2/C1 0x15f7f0/0x15f8d8, empty draw 0x15f9c0) and dk::BgObj itself: ctor C2/C1, dtor D2/D1/D0,
// motion, bounding box, colour, the exec/draw/destroy tasks, the object lists (all objects,
// the draw list, the destroy list), show/hide by group or number. The re-light loop 0x1610c0 is the
// first function of unit_001611a8.cpp (its colour stores schedule like retail there).
// Each matched function keeps the struct view it was matched with (one namespace per view);
// every symbol is bound by asm label. The vtables (0x34c718, 0x34c748) stay retail data.
#include "../../common/types.h"
#include "bgobj_data.h"

#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
#define MCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)" : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory")

// ---- file globals

s32 dk_bgobj_allocator asm("dk_bgobj_allocator");     // the allocator (dk::BgObj::init)
s32 dk_bgobj_map_file asm("dk_bgobj_map_file");     // the map file
u8 bgobj_global_flag asm("bgobj_global_flag");
// The object lists (static, .bss 0x4f3b30) are defined in unit_001611a8.cpp with the static init.

// ---- 16-byte vector with a qword copy
struct QWord {
    union { u32 v[4]; f32 f[4]; };
    QWord() {}
    QWord(const QWord& o) { QCOPY(this, &o); }
    QWord& operator=(const QWord& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));

// ---- derived object ctor (C2 0x15f7f0, C1 0x15f8d8)
namespace n0015f8d8 {
extern u8 dk_sky_vtable[] asm("dk_sky_vtable");
void dk__BgObj__ctor_a(BgObjData*, u32, u32, QWord, QWord, QWord, u32, s32, u32, u32, u32) asm("dk__BgObj__ctor_a");
void state_set_slot(void*, u32) asm("state_set_slot");
void func_0015f7f0(BgObjData* o, u32 a1, const QWord& a, const QWord& b, const QWord& c, u32 t1, u32 t2) asm("func_0015f7f0");
void dk__Sky__Sky(BgObjData* o, u32 a1, const QWord& a, const QWord& b, const QWord& c, u32 t1, u32 t2) asm("dk__Sky__Sky");
// Sky constructor: builds the background object, switches to the sky vtable, sets a
// plain white colour when no graphics slot is given (otherwise uses the slot), and
// clears its entries and draw flags.
void func_0015f7f0(BgObjData* o, u32 bop, const QWord& a, const QWord& b, const QWord& c, u32 task_prio, u32 gfx_slot) {
    dk__BgObj__ctor_a(o, 0, bop, a, b, c, task_prio, -1, 0, 0, 0);
    o->vt = dk_sky_vtable;
    if (!gfx_slot) {
        o->gfx_flags |= 2;
        o->gfx_color[2] = 0x80;
        o->gfx_color[1] = 0x80;
        o->gfx_color[0] = 0x80;
        o->gfx_color[3] = 0xff;
    }
    state_set_slot(&o->gfx, gfx_slot);
    o->ents = 0;
    o->field_1b0 = 1;
    o->flags &= ~0x80;
    o->flags &= ~0x100;
}
// Sky constructor: builds the background object, switches to the sky vtable, sets a
// plain white colour when no graphics slot is given (otherwise uses the slot), and
// clears its entries and draw flags.
void dk__Sky__Sky(BgObjData* o, u32 bop, const QWord& a, const QWord& b, const QWord& c, u32 task_prio, u32 gfx_slot) {
    dk__BgObj__ctor_a(o, 0, bop, a, b, c, task_prio, -1, 0, 0, 0);
    o->vt = dk_sky_vtable;
    if (!gfx_slot) {
        o->gfx_flags |= 2;
        o->gfx_color[2] = 0x80;
        o->gfx_color[1] = 0x80;
        o->gfx_color[0] = 0x80;
        o->gfx_color[3] = 0xff;
    }
    state_set_slot(&o->gfx, gfx_slot);
    o->ents = 0;
    o->field_1b0 = 1;
    o->flags &= ~0x80;
    o->flags &= ~0x100;
}
// The derived class's draw: nothing.
void func_0015f9c0(void) asm("func_0015f9c0");
void func_0015f9c0(void) {}
}

// ---- dk::BgObj ctor (C2 0x15f9c8, C1 0x15fe18)
// shared by the functions below (copies differed only in field names)
struct Box;
struct Box { QWord mn, mx; };

namespace w3841 {
struct Mtx {
    QWord r[4];
    Mtx() {}
    Mtx(const Mtx& o) { MCOPY(this, &o); }
    Mtx& operator=(const Mtx& o) {
        if (this != &o) MCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));

struct Light {
    QWord dir;
    QWord neg;
    u8 rgb[4];
    u32 mask;
    u32 a, b, c;
    u8 d;
    Light() { mask = 0xffff; a = 0; b = 0; c = 0; d = 0; }
};

#define LIGHT_INIT(l) do { asm volatile("sqc2 $vf0, 0(%0)" : : "r"(&(l).dir) : "memory"); \
    asm volatile("lqc2 $vf4, 0(%1)\n\tvsub.xyz $vf5, $vf0, $vf4\n\tsqc2 $vf5, 0(%0)" : : "r"(&(l).neg), "r"(&(l).dir) : "memory"); } while (0)
struct Ent { u32 mask; u8 c[4]; };
struct Model;
struct ModelVt { void* f[16]; };
struct Model { ModelVt* vt; s32* p4; };

struct Obj;
struct ObjList { Obj* head; Obj* tail; };

struct Obj {
    void* vt;               // 0
    Model* model;           // 4
    u8 pad8[8];
    Mtx mtx;                // 16
    QWord pos;              // 80
    QWord rot;              // 96
    QWord scale;            // 112
    Obj* next;              // 128
    u8 pad132[12];
    u8 bound[128];          // 144
    u8 sub[112];            // 272
    u32 state;               // 384
    Ent ent[4];             // 388
    u8 pad420[0];
    struct Col { u32 r:8; u32 g:8; u32 b:8; u32 a:8; } color; // 420
    u32 group, field_1ac, field_1b0; // 424 (group: BgObjData::group)
    u8 pad436[12];
    void* gfx;              // 448
    u8 pad452[4];
    u32 gfx_flags;               // 456
    u8 pad460[32];
    u32 field_1ec;               // 492
    u8 pad496[4];
    Ent* ents;              // 500
    u8 pad504[8];
    Mtx mtx2;               // 512
    Mtx pad576;
    QWord pos2;             // 640
    u8 pad656[40];
    u32 flags;              // 696
    void* pbound;           // 700
    u8 pad704[20];
    u32 bop;               // 724
};

extern u8 dk_bg_obj_vtable[] asm("dk_bg_obj_vtable");
extern void* dk_bgobj_map_file asm("dk_bgobj_map_file");
extern void* dk_bgobj_allocator asm("dk_bgobj_allocator");
extern ObjList dk_bgobj_list asm("dk_bgobj_list");
void dk__Motion__Motion(void*, Obj*) asm("dk__Motion__Motion");
void obj_init_large(void*) asm("obj_init_large");
Model* dk__MapFile__getBgObjModelAddress(void*, u32) asm("dk__MapFile__getBgObjModelAddress");
u32 get_entry12_field124(void*, u32) asm("get_entry12_field124");
void* entry_get_80(void*, u32) asm("entry_get_80");
void kn__ModelObj__setChunkList(void*, u32) asm("kn__ModelObj__setChunkList");
void dk__BgObj__calcMatrix(Obj*) asm("dk__BgObj__calcMatrix");
void func_001444c8(Box*, QWord*, QWord*) asm("func_001444c8");
void dk__Aabbox__generateDrawVertex8(Box*, void*) asm("dk__Aabbox__generateDrawVertex8");
void dk__BgObj__setBoundingBox(Obj*, Mtx) asm("dk__BgObj__setBoundingBox");
void dk__Octree__findDrawObject(void*) asm("dk__Octree__findDrawObject");
void kn__ModelObj__setDefaultTexanm(void*, s32) asm("kn__ModelObj__setDefaultTexanm");
void kn__ModelObj__startAnimation(void*, s32, s32, s32) asm("kn__ModelObj__startAnimation");
void dk__BgObj__draw(Obj*) asm("dk__BgObj__draw");
void dk__Octree__getOnPolygonInfo_2(QWord*, Light*) asm("dk__Octree__getOnPolygonInfo_2");
void dk__BgObj__setColor(Obj*, s32, s32, s32) asm("dk__BgObj__setColor");
void dk__Motion__set_field40(void*, void*) asm("dk__Motion__set_field40");
void dk__Motion__start(void*, s32, f32) asm("dk__Motion__start");
void dk__BgObj__startTask(Obj*, u32) asm("dk__BgObj__startTask");

static inline void SetColor(Obj::Col& c, u32 r, u32 g, u32 b, u32 a) { c.r = r; c.g = g; c.b = b; c.a = a; }

void dk__BgObj__ctor_a(Obj* o, u32 a1, u32 kind, QWord pos, QWord rot, QWord scale, u32 t2, s32 t3, s32 a8, u32 a9, u32 a10) asm("dk__BgObj__ctor_a");
void dk__BgObj__ctor_b(Obj* o, u32 a1, u32 kind, QWord pos, QWord rot, QWord scale, u32 t2, s32 t3, s32 a8, u32 a9, u32 a10) asm("dk__BgObj__ctor_b");

// Model-object constructor (vtable dk_bg_obj_vtable): copies pos/rot/scale, binds the model of `kind`, sets up
// bounds, colour, optional light and effect, then appends the object to the list at dk_bgobj_list.
void dk__BgObj__ctor_a(Obj* o, u32 bop, u32 kind, QWord pos, QWord rot, QWord scale, u32 task_prio, s32 motion_id, s32 motion_frame, u32 group_id, u32 init_flags)
{
    *(u32*)o = (u32)dk_bg_obj_vtable;
    QCOPY(&o->pos, &pos);
    QCOPY(&o->rot, &rot);
    QCOPY(&o->scale, &scale);
    dk__Motion__Motion(o->sub, o);
    o->state = 0;
    {
        // One local holds the colour, then the group: cse cannot tie this 128 to the light alpha below.
        u32 value = 128;
        Obj::Col& k = o->color;
        k.r = value; k.g = value; k.b = value; k.a = value;
        value = group_id;
        o->group = value;
    }
    o->field_1ac = init_flags;
    o->field_1b0 = 0;
    obj_init_large(&o->gfx);
    o->model = dk__MapFile__getBgObjModelAddress(dk_bgobj_map_file, kind);
    o->gfx = ((void* (*)(Model*, void*))o->model->vt->f[9])(o->model, dk_bgobj_allocator);
    kn__ModelObj__setChunkList(o->gfx, get_entry12_field124(dk_bgobj_map_file, kind));
    o->field_1ec = get_entry12_field124(dk_bgobj_map_file, kind);
    dk__BgObj__calcMatrix(o);
    o->mtx2 = o->mtx;
    o->pos2 = o->pos;
    QWord mn, mx;
    Box box;
    {
        ((void (*)(Model*, QWord*, QWord*))o->model->vt->f[4])(o->model, &mn, &mx);
        func_001444c8(&box, &mn, &mx);
        o->pbound = o->bound;
        dk__Aabbox__generateDrawVertex8(&box, o->bound);
    }
    dk__BgObj__setBoundingBox(o, o->mtx);
    dk__Octree__findDrawObject(&o->gfx);
    o->flags = (o->flags & ~8) | 0x20;
    kn__ModelObj__setDefaultTexanm(o->gfx, 0);
    kn__ModelObj__startAnimation(o->gfx, 2, 0, 0);
    if ((u8)(init_flags & 1)) {
        o->flags |= 1;
        dk__BgObj__draw(o);
    }
    if ((init_flags & 2)) {
        Light l; LIGHT_INIT(l);
        dk__Octree__getOnPolygonInfo_2(&o->pos, &l);
        SetColor(o->color, l.rgb[0], l.rgb[1], l.rgb[2], 128);
        dk__BgObj__setColor(o, 128, 128, 128);
    }
    if (o->scale.f[0] * o->scale.f[1] * o->scale.f[2] < 0.0f) o->gfx_flags |= 8;
    if (motion_id != -1) {
        void* e = entry_get_80(dk_bgobj_map_file, kind);
        if (e) {
            o->state |= 2;
            dk__Motion__set_field40(o->sub, e);
            dk__Motion__start(o->sub, motion_id, (f32)motion_frame * 2.0f);
        }
    }
    Model* m = o->model;
    if (*m->p4 == -1) {
        o->bop = bop;
        o->flags |= 0x80;
    }
    o->ents = 0;
    if (((u32 (*)(Model*))m->vt->f[14])(m) & ~1) {
        o->bop = bop;
        o->flags |= 0x100;
        o->ents = o->ent;
        for (s32 i = 0; i < 4; i++) {
            o->ent[i].mask = 1 << (i + 1);
            o->ent[i].c[0] = 0x80;
            o->ent[i].c[1] = 0x80;
            o->ent[i].c[2] = 0x80;
            o->ent[i].c[3] = 0x80;
        }
        o->ent[3].mask = 0;
    }
    ObjList* L = &dk_bgobj_list;
    if (!L->tail) {
        L->tail = o;
        L->head = o;
        o->next = 0;
    } else {
        L->tail->next = o;
        o->next = 0;
        L->tail = o;
    }
    dk__BgObj__startTask(o, task_prio);
}

// Builds a background (map) object: copies position/rotation/scale, loads its
// model from the map file, sets up motion and texture animation, computes the
// matrix and bounding box, registers it in the octree and sets its light colour.
void dk__BgObj__ctor_b(Obj* o, u32 bop, u32 kind, QWord pos, QWord rot, QWord scale, u32 task_prio, s32 motion_id, s32 motion_frame, u32 group_id, u32 init_flags)
{
    *(u32*)o = (u32)dk_bg_obj_vtable;
    QCOPY(&o->pos, &pos);
    QCOPY(&o->rot, &rot);
    QCOPY(&o->scale, &scale);
    dk__Motion__Motion(o->sub, o);
    o->state = 0;
    {
        // One local holds the colour, then the group: cse cannot tie this 128 to the light alpha below.
        u32 value = 128;
        Obj::Col& k = o->color;
        k.r = value; k.g = value; k.b = value; k.a = value;
        value = group_id;
        o->group = value;
    }
    o->field_1ac = init_flags;
    o->field_1b0 = 0;
    obj_init_large(&o->gfx);
    o->model = dk__MapFile__getBgObjModelAddress(dk_bgobj_map_file, kind);
    o->gfx = ((void* (*)(Model*, void*))o->model->vt->f[9])(o->model, dk_bgobj_allocator);
    kn__ModelObj__setChunkList(o->gfx, get_entry12_field124(dk_bgobj_map_file, kind));
    o->field_1ec = get_entry12_field124(dk_bgobj_map_file, kind);
    dk__BgObj__calcMatrix(o);
    o->mtx2 = o->mtx;
    o->pos2 = o->pos;
    QWord mn, mx;
    Box box;
    {
        ((void (*)(Model*, QWord*, QWord*))o->model->vt->f[4])(o->model, &mn, &mx);
        func_001444c8(&box, &mn, &mx);
        o->pbound = o->bound;
        dk__Aabbox__generateDrawVertex8(&box, o->bound);
    }
    dk__BgObj__setBoundingBox(o, o->mtx);
    dk__Octree__findDrawObject(&o->gfx);
    o->flags = (o->flags & ~8) | 0x20;
    kn__ModelObj__setDefaultTexanm(o->gfx, 0);
    kn__ModelObj__startAnimation(o->gfx, 2, 0, 0);
    if ((u8)(init_flags & 1)) {
        o->flags |= 1;
        dk__BgObj__draw(o);
    }
    if ((init_flags & 2)) {
        Light l; LIGHT_INIT(l);
        dk__Octree__getOnPolygonInfo_2(&o->pos, &l);
        SetColor(o->color, l.rgb[0], l.rgb[1], l.rgb[2], 128);
        dk__BgObj__setColor(o, 128, 128, 128);
    }
    if (o->scale.f[0] * o->scale.f[1] * o->scale.f[2] < 0.0f) o->gfx_flags |= 8;
    if (motion_id != -1) {
        void* e = entry_get_80(dk_bgobj_map_file, kind);
        if (e) {
            o->state |= 2;
            dk__Motion__set_field40(o->sub, e);
            dk__Motion__start(o->sub, motion_id, (f32)motion_frame * 2.0f);
        }
    }
    Model* m = o->model;
    if (*m->p4 == -1) {
        o->bop = bop;
        o->flags |= 0x80;
    }
    o->ents = 0;
    if (((u32 (*)(Model*))m->vt->f[14])(m) & ~1) {
        o->bop = bop;
        o->flags |= 0x100;
        o->ents = o->ent;
        for (s32 i = 0; i < 4; i++) {
            o->ent[i].mask = 1 << (i + 1);
            o->ent[i].c[0] = 0x80;
            o->ent[i].c[1] = 0x80;
            o->ent[i].c[2] = 0x80;
            o->ent[i].c[3] = 0x80;
        }
        o->ent[3].mask = 0;
    }
    ObjList* L = &dk_bgobj_list;
    if (!L->tail) {
        L->tail = o;
        L->head = o;
        o->next = 0;
    } else {
        L->tail->next = o;
        o->next = 0;
        L->tail = o;
    }
    dk__BgObj__startTask(o, task_prio);
}
}

// ---- dk::BgObj dtor: D2 0x160268, D1 0x1602f8, D0 0x160388
namespace w57 {
void dk__Motion__dtor(void*) asm("dk__Motion__dtor");
extern u8 dk_bg_obj_vtable asm("dk_bg_obj_vtable");
extern u8 dk_bgobj_allocator asm("dk_bgobj_allocator");
struct E16 { u8 d[16]; ~E16() {} };
struct M272 { u8 d[8]; ~M272() { dk__Motion__dtor(this); } };
typedef void (*VF160)(void*, void*, u32);
struct C160 {
    void* vt; void** owner; u8 p[0x88]; E16 arr[8]; M272 m;
    ~C160() {
        vt = &dk_bg_obj_vtable;
        ((VF160*)*owner)[10](owner, *(void**)&dk_bgobj_allocator, ((BgObjData*)this)->gfx);
    }
};
void dk__BgObj__dtor_a(C160* t) asm("dk__BgObj__dtor_a");
void dk__BgObj__dtor_a(C160* t) { t->~C160(); }
}

namespace w1771 {
extern u8 dk_bg_obj_vtable[] asm("dk_bg_obj_vtable");
extern s32 dk_bgobj_allocator asm("dk_bgobj_allocator");
void dk__Motion__dtor(void*) asm("dk__Motion__dtor");
struct I1602 { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void fa(s32, s32); };
struct E1602 { u8 pad[16]; ~E1602() {} } __attribute__((aligned(16)));
struct M1602 { u8 pad[16]; ~M1602() { dk__Motion__dtor(this); } };
struct O1602 {
    u32 vt; I1602* x; u8 pad[0x88]; E1602 arr[8]; M1602 m; u8 pad2[0xa0]; s32 v;
    ~O1602() { vt = (u32)dk_bg_obj_vtable; x->fa(dk_bgobj_allocator, v); }
};
void dk__BgObj__dtor_b(O1602* o) asm("dk__BgObj__dtor_b");
void dk__BgObj__dtor_b(O1602* o) { o->~O1602(); }
}

namespace w1780 {
struct Alloc;
struct AllocVt { void* a; void (*free)(Alloc*, void*); };
struct Alloc { AllocVt* vt; };
extern Alloc* dk_bgobj_allocator asm("dk_bgobj_allocator");
extern u8 dk_bg_obj_vtable[] asm("dk_bg_obj_vtable");
struct Mgr;
struct MgrVt { void* s[10]; void (*rel)(Mgr*, Alloc*, u32); };
struct Mgr { MgrVt* vt; };
void dk__Motion__dtor(void*) asm("dk__Motion__dtor");
struct __attribute__((aligned(16))) V16 { u32 x[4]; ~V16() {} };
struct Obj {
    u32 vt; Mgr* mgr; u8 pad[0x88]; V16 arr[8]; u8 m110[0xb0]; u32 h1c0;
};

// Background object destructor: releases its model and motion, destroys its parts and
// frees it.
void dk__BgObj__dtor(Obj* o) asm("dk__BgObj__dtor");
void dk__BgObj__dtor(Obj* o) {
    o->vt = (u32)dk_bg_obj_vtable;
    Mgr* m = o->mgr; m->vt->rel(m, dk_bgobj_allocator, o->h1c0);
    dk__Motion__dtor(o->m110);
    if (o->arr) {
        V16* p = o->arr + 8;
        for (;;) { p->~V16(); if (o->arr == p) break; --p; }  // gcc pads this empty dtor loop with nops
    }
    dk_bgobj_allocator->vt->free(dk_bgobj_allocator, o);
}
}

// ---- motion / colour
namespace w1752 {
void dk__Motion__calc(void*) asm("dk__Motion__calc");
void dk__Motion__addTime(void*, f32) asm("dk__Motion__addTime");
void kn__ModelObj__playAnimation(f32, u32) asm("kn__ModelObj__playAnimation");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");

// Background object step: updates and plays its motion.
void dk__BgObj__updateAnimation(BgObjData* p) asm("dk__BgObj__updateAnimation");
void dk__BgObj__updateAnimation(BgObjData* p) {
    dk__Motion__calc(p->motion);
    dk__Motion__addTime(p->motion, dk_vsync_func_frame_time);
    kn__ModelObj__playAnimation(dk_vsync_func_frame_time, p->gfx);
}
}

namespace w35 {
// Scales the base colour by (r, g, b)/128 into color2.
void dk__BgObj__setColor(BgObjData* p, u8 r, u8 g, u8 b) asm("dk__BgObj__setColor");
void dk__BgObj__setColor(BgObjData* p, u8 r, u8 g, u8 b) {
    u8 out[3];
    u8* c = p->color;
    out[0] = (r * c[0]) >> 7;
    out[1] = (g * c[1]) >> 7;
    out[2] = (b * c[2]) >> 7;
    p->color2[0] = out[0];
    p->color2[1] = out[1];
    p->color2[2] = out[2];
}
}

namespace tw {
u32 dk__Motion__initMotionTime(u32, u32, u32, u32) asm("dk__Motion__initMotionTime");
u32 kn__ModelObj__setAnimationSpeedRatio(u32, u32, u32, u32) asm("kn__ModelObj__setAnimationSpeedRatio");
u32 dk__BgObj__initMotionTime(BgObjData* bgobj, u32 a1, u32 a2, u32 a3) asm("dk__BgObj__initMotionTime");
u32 dk__BgObj__initMotionTime(BgObjData* bgobj, u32 a1, u32 a2, u32 a3) {
    return dk__Motion__initMotionTime((u32)bgobj->motion, a1, a2, a3);
}
void dk__BgObj__move(u32 a0, u32 a1, u32 a2, u32 a3) asm("dk__BgObj__move");
void dk__BgObj__move(u32 a0, u32 a1, u32 a2, u32 a3) {}
}

namespace w75_h2 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct M4 { V4 r[4]; };
static inline void VCopyM(M4* d, M4* s)
{
    if (d != s) asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)" : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory");
}
void fmatrix_set_identity(M4*) asm("fmatrix_set_identity");
M4* func_0011b7b0(M4*, u8*) asm("_ZN2kn7FMatrix9rotateXYZERKNS_7FVectorE");
// Builds a background object's matrix from its rotation and position.
void dk__BgObj__calcMatrix(BgObjData* p) asm("dk__BgObj__calcMatrix");
void dk__BgObj__calcMatrix(BgObjData* p)
{
    M4* m = (M4*)p->mtx;
    fmatrix_set_identity(m);
    VCopyM(m, func_0011b7b0(m, (u8*)p->rot));
    asm volatile("lqc2 $vf1, 48(%0)\n\tlqc2 $vf2, 0(%1)\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 48(%0)" : : "r"(m), "r"(p->pos) : "memory");
    asm volatile("lqc2 $vf4, 0(%1)\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 16(%0)\n\tlqc2 $vf3, 32(%0)\n\tvmulx.wxyz $vf1, $vf1, $vf4x\n\tvmuly.wxyz $vf2, $vf2, $vf4y\n\tvmulz.wxyz $vf3, $vf3, $vf4z\n\tsqc2 $vf1, 0(%0)\n\tsqc2 $vf2, 16(%0)\n\tsqc2 $vf3, 32(%0)" : : "r"(m), "r"(p->scale) : "memory");
}
}

namespace w1877 {
#define QCOPY1877(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QV1877 {
    f32 x, y, z, w;
    QV1877() {}
    QV1877(const QV1877& o) { QCOPY1877(this, &o); }
    QV1877& operator=(const QV1877& o) { if (this != &o) QCOPY1877(this, &o); return *this; }
} __attribute__((aligned(16)));
struct QM1877 {
    QV1877 r[4];
    QV1877 operator*(const QV1877& v) const {
        QV1877 o;
        asm volatile(".set noreorder\n\tlqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)\n\t.set reorder" : : "r"(&o), "r"(this), "r"(&v) : "memory");
        return o;
    }
} __attribute__((aligned(16)));
struct Box1877 { u8 pad[0x90]; QV1877 c[8]; u8 pad2[0x290 - 0x110]; u8 box[1]; };
void func_001447e0(void*, QV1877*, QV1877*) asm("func_001447e0");

// Transform the 8 box corners in place and compute their min/max.
void dk__BgObj__setBoundingBox(Box1877* self, QM1877* m) asm("dk__BgObj__setBoundingBox");
void dk__BgObj__setBoundingBox(Box1877* self, QM1877* m) {
    QV1877 mn, mx, p;
    for (s32 i = 0; i < 8; i++) {
        self->c[i] = *m * self->c[i];
        p = self->c[i];
        if (i == 0) {
            mn = mx = p;
        } else {
            if (p.x < mn.x) mn.x = p.x; else if (mx.x < p.x) mx.x = p.x;
            if (p.y < mn.y) mn.y = p.y; else if (mx.y < p.y) mx.y = p.y;
            if (p.z < mn.z) mn.z = p.z; else if (mx.z < p.z) mx.z = p.z;
        }
    }
    func_001447e0(self->box, &mn, &mx);
}
}

namespace w295 {
#define QCOPY295(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
#define MCOPY295(d, s) asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)" : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory")
struct QWord {
    union { u32 v[4]; f32 f[4]; };
    QWord() {}
    QWord(const QWord& o) { QCOPY295(this, &o); }
    QWord& operator=(const QWord& o) { if (this != &o) QCOPY295(this, &o); return *this; }
} __attribute__((aligned(16)));
struct QMat {
    QWord r[4];
    QMat() {}
    QMat(const QMat& o) { MCOPY295(this, &o); }
    QMat& operator=(const QMat& o) { if (this != &o) MCOPY295(this, &o); return *this; }
} __attribute__((aligned(16)));
static inline void ScaleIn2(QWord& d, QWord& v, f32 s) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&d), "r"(&v), "f"(s) : "$8", "memory");
}
static inline void ScaleIn(QWord& v, f32 s) {
    asm volatile("lqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&v), "f"(s) : "$8", "memory");
}
static inline void MulIn(QMat& a, QMat& b) {
    asm volatile("lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 16(%0)\n\tlqc2 $vf3, 32(%0)\n\tlqc2 $vf4, 48(%0)\n\t"
        "lqc2 $vf5, 0(%1)\n\tlqc2 $vf6, 16(%1)\n\tlqc2 $vf7, 32(%1)\n\tlqc2 $vf8, 48(%1)\n\t"
        "vmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\t"
        "vmulax.wxyz ACC, $vf1, $vf6x\n\tvmadday.wxyz ACC, $vf2, $vf6y\n\tvmaddaz.wxyz ACC, $vf3, $vf6z\n\tvmaddw.wxyz $vf6, $vf4, $vf6w\n\t"
        "vmulax.wxyz ACC, $vf1, $vf7x\n\tvmadday.wxyz ACC, $vf2, $vf7y\n\tvmaddaz.wxyz ACC, $vf3, $vf7z\n\tvmaddw.wxyz $vf7, $vf4, $vf7w\n\t"
        "vmulax.wxyz ACC, $vf1, $vf8x\n\tvmadday.wxyz ACC, $vf2, $vf8y\n\tvmaddaz.wxyz ACC, $vf3, $vf8z\n\tvmaddw.wxyz $vf8, $vf4, $vf8w\n\t"
        "sqc2 $vf5, 0(%0)\n\tsqc2 $vf6, 16(%0)\n\tsqc2 $vf7, 32(%0)\n\tsqc2 $vf8, 48(%0)" : : "r"(&a), "r"(&b) : "memory");
}
struct Src;
typedef f32 (*SF)(Src*);
struct Src { SF* vt; };
struct Ob { u32 w0; Src* src; u8 p8[8]; QMat m16; u8 p80[64]; QMat m144; u8 p208[64]; QMat m272; u8 p336[20]; f32 f[6]; u8 p380[260]; QWord v640; };
void bx_init(Box*) asm("_ZN2dk6Aabbox4initEv");
void bx_set(Box*, f32, f32, f32, f32, f32, f32) asm("_ZN2dk6Aabbox3setEffffff");
void dk__Aabbox__generateVertex8(Box*, QMat*) asm("dk__Aabbox__generateVertex8");
void dk__BgObj__setBoundingBox(Ob*, QMat) asm("dk__BgObj__setBoundingBox");
// Motion bounding box: the world matrix with y/z flipped times the motion matrix, padded by the radius.
void dk__BgObj__calcMotionBoundingBox(Ob* o) asm("dk__BgObj__calcMotionBoundingBox");
void dk__BgObj__calcMotionBoundingBox(Ob* o) {
    Box b;
    bx_init(&b);
    QMat m;
    QWord& r1 = m.r[1]; QWord& r2 = m.r[2]; QWord& r3 = m.r[3];
    m = o->m16;
    f32 k = -1.0f;
    ScaleIn2(r1, r1, k);
    ScaleIn(r2, k);
    { QMat n = o->m272; MulIn(m, n); }
    o->v640 = r3;
    f32* f = o->f;
    f32 d = o->src->vt[3](o->src);
    bx_set(&b, f[0] - d, f[1] - d, f[2] - d, f[3] + d, f[4] + d, f[5] + d);
    dk__Aabbox__generateVertex8(&b, &o->m144);
    dk__BgObj__setBoundingBox(o, m);
}
}

namespace w60 {
void dk__Aabbox__getCenter(void*, void*) asm("dk__Aabbox__getCenter");
void* func_0016b0d0(void) asm("func_0016b0d0");
f32* YS__OBJ__get_pos(void*) asm("YS__OBJ__get_pos");
// Draw step: sets the object's position to the centre of its bounding box; when the player's
// height is inside the box's height range, uses the player's height instead.
void dk__BgObj__draw(BgObjData* bgobj) asm("dk__BgObj__draw");
void dk__BgObj__draw(BgObjData* bgobj) {
    u32 tmp[4] __attribute__((aligned(16)));
    dk__Aabbox__getCenter(bgobj->box, tmp);
    if ((u8*)bgobj->pos2 != (u8*)tmp) QCOPY(bgobj->pos2, tmp);
    void* player = func_0016b0d0();
    if (player) {
        f32 y = YS__OBJ__get_pos(player)[1];
        if (bgobj->box[1] <= y && y <= bgobj->box[4]) bgobj->pos2[1] = y;
    }
}
}

namespace tw2 {
u32 kn__ModelObj__setAnimationSpeedRatio(u32, u32, u32, u32) asm("kn__ModelObj__setAnimationSpeedRatio");
u32 dk__BgObj__setAnimationSpeedRatio(BgObjData* bgobj, u32 ratio, u32 a2, u32 a3) asm("dk__BgObj__setAnimationSpeedRatio");
u32 dk__BgObj__setAnimationSpeedRatio(BgObjData* bgobj, u32 ratio, u32 a2, u32 a3) {
    return kn__ModelObj__setAnimationSpeedRatio(bgobj->gfx, ratio, 0x00000000u, 0x00000000u);
}
}

namespace a80 {
void dk__BgObj__calcMotionBoundingBox(void*) asm("dk__BgObj__calcMotionBoundingBox");
void dk__BgObj__draw(void*) asm("dk__BgObj__draw");
void dk__Octree__insertDrawObject(void*) asm("dk__Octree__insertDrawObject");
void dk_octree_request_draw_object(void*) asm("dk_octree_request_draw_object");
// Background object update: recomputes the motion bounding box when it is animated, then
// draws it and adds it to the octree draw list when visible.
void dk__BgObj__update(BgObjData* bgobj) asm("dk__BgObj__update");
void dk__BgObj__update(BgObjData* bgobj) {
    if ((bgobj->state & 2u) != 0u) {
        dk__BgObj__calcMotionBoundingBox(bgobj);
        u32 visible = bgobj->flags & 1u;
        if (visible != 0u) {
            dk__BgObj__draw(bgobj);
        }
        return dk__Octree__insertDrawObject(&bgobj->gfx);
    }

    u32 visible = bgobj->flags & 1u;
    if (visible != 0u) {
        dk__BgObj__draw(bgobj);
    }
    return dk_octree_request_draw_object(&bgobj->gfx);
}
}

// ---- tasks
namespace task {
struct Obj;
struct ObjVt { void (*f0)(Obj*); void (*f1)(Obj*); };
struct Obj { ObjVt* vt; u8 p4[124]; Obj* next; Obj* dnext; u8 p136[248]; u32 f384; };
struct TASK { u8 p0[4]; Obj* obj; };
struct List { Obj* head; Obj* tail; };
extern List dk_bgobj_draw_list asm("dk_bgobj_draw_list");
extern u32 ys_status_flags asm("ys_status_flags");
extern u8 bgobj_global_flag asm("bgobj_global_flag");
void TASK__kill(TASK*) asm("TASK__kill");
void dk__BgObj__stop(Obj*) asm("dk__BgObj__stop");

// Exec task: a stopped object ends its task; otherwise move and animate it (unless paused)
// and put it on the draw list.
void func_001609e0(TASK* t) asm("func_001609e0");
void func_001609e0(TASK* t) {
    Obj* o = t->obj;
    if ((o->f384 & 1) == 1) {
        TASK__kill(t);
        return;
    }
    if (!(ys_status_flags & 0x20) && !bgobj_global_flag) {
        o->vt->f0(o);
        o->vt->f1(o);
    }
    List* l = &dk_bgobj_draw_list;
    if (!l->tail) {
        l->tail = o;
        l->head = o;
        o->dnext = 0;
    } else {
        l->tail->dnext = o;
        o->dnext = 0;
        l->tail = o;
    }
}

// Exec task finalizer: stop the object.
void func_00160a90(TASK* t) asm("func_00160a90");
void func_00160a90(TASK* t) {
    Obj* o = t->obj;
    if ((o->f384 & 1) == 0) dk__BgObj__stop(o);
}
}

namespace w50 {
void* func_00102788(void*, s32, u32, void*) asm("func_00102788");
void func_001609e0(void) asm("func_001609e0");
void func_00160a90(void) asm("func_00160a90");
extern void* dk_bgobj_task_manager asm("dk_bgobj_task_manager");
// The task made by func_00102788: the object at +4, the finalizer at +0x30.
struct TaskData { u8 pad_0x0[4]; u32 obj; u8 pad_0x8[40]; void* fin; };
typedef char check_TaskData_fin[((u32)&((TaskData*)0)->fin == 0x30) ? 1 : -1];
// Starts the task that runs a background object.
void dk__BgObj__startTask(u32 bgobj, u32 task_prio) asm("dk__BgObj__startTask");
void dk__BgObj__startTask(u32 bgobj, u32 task_prio) {
    TaskData* task = (TaskData*)func_00102788(dk_bgobj_task_manager, 0, task_prio, (void*)func_001609e0);
    task->obj = bgobj;
    task->fin = (void*)func_00160a90;
}
}

namespace w37 {
struct Obj160 { void** vt; u8 _4[128]; Obj160* next; u8 _88[248]; u32 flags; };
struct L160 { Obj160* head; u32 tail; };
extern L160 dk_bgobj_draw_list asm("dk_bgobj_draw_list");
typedef void (*VFn0)(void*);
static inline Obj160* nx160b(Obj160* o) { return !o ? dk_bgobj_draw_list.head : o->next; }
// Draw task: draw every object on the draw list, then empty it.
void dk__BgObj__drawList(void) asm("dk__BgObj__drawList");
void dk__BgObj__drawList(void) {
    Obj160* o = 0;
    while ((o = nx160b(o)) != 0) {
        if (!(o->flags & 4)) ((VFn0)o->vt[2])(o);
    }
    dk_bgobj_draw_list.head = 0;
    dk_bgobj_draw_list.tail = 0;
}
}

namespace task2 {
struct List { void* head; void* tail; };
extern List dk_bgobj_draw_list asm("dk_bgobj_draw_list");
extern s32 dk_bgobj_task_manager asm("dk_bgobj_task_manager");
void TASK_MANAGER__execAllTasks(s32) asm("TASK_MANAGER__execAllTasks");
void TASK_MANAGER__destroy(s32) asm("TASK_MANAGER__destroy");
// Background object draw: clears the draw list and runs all their tasks.
void func_00160b88(void) asm("func_00160b88");
void func_00160b88(void) {
    List* l = &dk_bgobj_draw_list;
    l->head = 0;
    l->tail = 0;
    TASK_MANAGER__execAllTasks(dk_bgobj_task_manager);
}
void func_00160bb8(void) asm("func_00160bb8");
void func_00160bb8(void) { TASK_MANAGER__destroy(dk_bgobj_task_manager); }
}

namespace w1673 {
struct O160bd8 { void** vt; u8 pad[0x7c]; O160bd8* next; u8 pad2[0xfc]; u32 flags : 1; };
struct L160bd8 { O160bd8* head; O160bd8* tail; };
extern L160bd8 dk_bgobj_list asm("dk_bgobj_list");
extern L160bd8 dk_bgobj_destroy_list asm("dk_bgobj_destroy_list");
// Destroy task: delete the objects on the destroy list, then move the stopped ones there.
void dk__BgObj__reapStopped() asm("dk__BgObj__reapStopped");
void dk__BgObj__reapStopped() {
    O160bd8* p = dk_bgobj_destroy_list.head;
    while (p) {
        O160bd8* n = p->next;
        if (p) ((void (*)(O160bd8*))p->vt[4])(p);
        p = n;
    }
    dk_bgobj_destroy_list.head = 0;
    dk_bgobj_destroy_list.tail = 0;
    p = dk_bgobj_list.head;
    if (p) {
        O160bd8* c;
        do {
            c = p;
            c = c->next;
            if (p->flags) {
                O160bd8* prev;
                if (p == dk_bgobj_list.head) {
                    prev = 0;
                    dk_bgobj_list.head = p->next;
                } else {
                    prev = dk_bgobj_list.head;
                    while (prev->next != p) prev = prev->next;
                    prev->next = p->next;
                }
                if (p == dk_bgobj_list.tail) dk_bgobj_list.tail = prev;
                p->next = 0;
                if (!dk_bgobj_destroy_list.tail) {
                    dk_bgobj_destroy_list.tail = p;
                    dk_bgobj_destroy_list.head = p;
                    p->next = 0;
                } else {
                    dk_bgobj_destroy_list.tail->next = p;
                    p->next = 0;
                    dk_bgobj_destroy_list.tail = p;
                }
            }
            p = c;
        } while (c);
    }
}
// Destroy task finalizer: run it twice (the second pass deletes what the first one moved).
void func_00160cf0(void* t) asm("func_00160cf0");
void func_00160bd8_t(void*) asm("dk__BgObj__reapStopped");
void func_00160cf0(void* t) {
    func_00160bd8_t(t);
    func_00160bd8_t(t);
}
}

namespace tiny {
void dk__BgObj__stop(BgObjData* bgobj, u32 a1, u32 a2, u32 a3) asm("dk__BgObj__stop");
void dk__BgObj__stop(BgObjData* bgobj, u32 a1, u32 a2, u32 a3) {
    u32 state = bgobj->state;
    state |= 0x0001u;
    bgobj->state = state;
}
void dk__BgObj__hide(BgObjData* bgobj, u32 a1, u32 a2, u32 a3) asm("dk__BgObj__hide");
void dk__BgObj__hide(BgObjData* bgobj, u32 a1, u32 a2, u32 a3) {
    u32 state = bgobj->state;
    state |= 0x0004u;
    bgobj->state = state;
}
void dk__BgObj__show(BgObjData* bgobj, u32 a1, u32 a2, u32 a3) asm("dk__BgObj__show");
void dk__BgObj__show(BgObjData* bgobj, u32 a1, u32 a2, u32 a3) {
    u32 state = bgobj->state;
    state &= (u32)((s32)-5);
    bgobj->state = state;
}
bool isModelLod(BgObjData* p) asm("_ZN2dk5BgObj10isModelLodEv");
bool isModelLod(BgObjData* p) { u32 f = p->flags & 0x80; return f; }
bool isPartsLod(BgObjData* p) asm("_ZN2dk5BgObj10isPartsLodEv");
bool isPartsLod(BgObjData* p) { u32 f = p->flags & 0x100; return f; }
}

namespace w1562 {
extern BgObjData* dk_bgobj_list asm("dk_bgobj_list");
void dk__BgObj__stop(BgObjData*) asm("dk__BgObj__stop");
static inline BgObjData* w1562_next(BgObjData* p) { if (!p) return dk_bgobj_list; return p->next; }
void dk__BgObj__stopGroup(s32 k) asm("dk__BgObj__stopGroup");
void dk__BgObj__stopGroup(s32 k) {
    BgObjData* p = 0;
    while ((p = w1562_next(p)) != 0) {
        if (p->group == k) dk__BgObj__stop(p);
    }
}
}

namespace w46 {
struct Node160 { u8 pad[128]; Node160* next; u8 pad2[292]; u32 id; };
extern Node160* dk_bgobj_list asm("dk_bgobj_list");
void dk__BgObj__hide(Node160*) asm("dk__BgObj__hide");
static inline Node160* Next160(Node160* n) {
    if (!n) return dk_bgobj_list;
    return n->next;
}
// Hides every background object in the given group.
void dk__BgObj__hideGroup(u32 id, u32, u32, u32) asm("_Z20dk__BgObj__hideGroupjjjj");
void dk__BgObj__hideGroup(u32 id, u32, u32, u32) {
    Node160* n = 0;
    while ((n = Next160(n))) {
        if (n->id == id) dk__BgObj__hide(n);
    }
}
}

namespace w47 {
struct N160 { u8 pad[128]; N160* next; u8 pad2[292]; s32 key; };
extern N160* dk_bgobj_list asm("dk_bgobj_list");
void dk__BgObj__show(N160*) asm("dk__BgObj__show");
static inline N160* Next160(N160* n) { if (!n) return dk_bgobj_list; return n->next; }
// Shows every background object in the given group.
void dk__BgObj__showGroup(s32 k) asm("dk__BgObj__showGroup");
void dk__BgObj__showGroup(s32 k) {
    N160* n = 0;
    while ((n = Next160(n))) {
        if (n->key == k) dk__BgObj__show(n);
    }
}
}

namespace all {
struct N { u8 pad[128]; N* next; };
extern N* dk_bgobj_list asm("dk_bgobj_list");
void dk__BgObj__hide(N*) asm("dk__BgObj__hide");
void dk__BgObj__show(N*) asm("dk__BgObj__show");
static inline N* Next(N* n) { if (!n) return dk_bgobj_list; return n->next; }
void func_00160ec0(void) asm("func_00160ec0");
void func_00160ec0(void) {
    N* n = 0;
    while ((n = Next(n))) dk__BgObj__hide(n);
}
}

namespace w48 {
extern BgObjData* dk_bgobj_list asm("dk_bgobj_list");
void dk__BgObj__initMotionTime(BgObjData*) asm("dk__BgObj__initMotionTime");
static inline BgObjData* next160(BgObjData* p) {
    if (!p) return dk_bgobj_list;
    return p->next;
}
// Resets the motion time of every background object in the group.
void dk__BgObj__initMotionTimeGroup(s32 id) asm("dk__BgObj__initMotionTimeGroup");
void dk__BgObj__initMotionTimeGroup(s32 id) {
    BgObjData* p = 0;
    while ((p = next160(p))) {
        if (p->group == id) dk__BgObj__initMotionTime(p);
    }
}
}

namespace all2 {
using all::N;
using all::Next;
void func_00160f80(void) asm("func_00160f80");
void func_00160f80(void) {
    N* n = 0;
    while ((n = Next(n))) all::dk__BgObj__show(n);
}
}

namespace taq {
u32 dk__BgObj__show(u32) asm("dk__BgObj__show");
u32 dk__BgObj__hide(u32) asm("dk__BgObj__hide");
u32 dk__BgObj__getNth(void) asm("dk__BgObj__getNth");
// Shows the background object picked by the current index, if there is one.
void dk__BgObj__showNth() asm("dk__BgObj__showNth");
void dk__BgObj__showNth() {
    u32 bgobj = dk__BgObj__getNth();
    if (bgobj == 0u) {
        return;
    }
    dk__BgObj__show(bgobj);
}
// Hides the background object picked by the current index, if there is one.
void dk__BgObj__hideNth() asm("dk__BgObj__hideNth");
void dk__BgObj__hideNth() {
    u32 bgobj = dk__BgObj__getNth();
    if (bgobj == 0u) {
        return;
    }
    dk__BgObj__hide(bgobj);
}
}

namespace w8006 {
struct O161030 {
    u8 pad[0x80];
    O161030* next;
    u8 pad2[0x1b0 - 0x84];
    s32 f1b0;
};
extern O161030* dk_bgobj_list asm("dk_bgobj_list");
static inline O161030* next_161030(O161030* p) {
    if (p == 0) return dk_bgobj_list;
    return p->next;
}
// Returns the `n`-th visible background object, or 0.
O161030* dk__BgObj__getNth(s32 n) asm("dk__BgObj__getNth");
O161030* dk__BgObj__getNth(s32 n) {
    O161030* p = 0;
    s32 i = 0;
    while ((p = next_161030(p)) != 0) {
        if (p->f1b0 == 0) {
            if (i == n) return p;
            i++;
        }
    }
    return 0;
}
}

namespace find {
struct Pos { u8 pad[36]; s32 id; };
struct N { u8 pad[128]; N* next; u8 pad2[592]; Pos* pos; };
extern N* dk_bgobj_list asm("dk_bgobj_list");
static inline N* Next(N* n) { if (!n) return dk_bgobj_list; return n->next; }
// The object placed by this map position.
N* func_00161078(s32 id) asm("func_00161078");
N* func_00161078(s32 id) {
    N* n = 0;
    while ((n = Next(n))) {
        if (n->pos && n->pos->id == id) return n;
    }
    return 0;
}
}

