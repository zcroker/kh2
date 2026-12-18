/*
 * System overview: A model view object (model, light/camera block at +80, a motion sequencer at
 *   +456 with a 4-entry request queue). Linked unit. The vtable (0x363860) stays retail data; the
 *   constructors and destructors are written as plain functions.
 * Classes: menu::ObjWidget (8), menu::Motion (6).
 * Functions: menu::Motion::_start, menu::Motion::ctor, menu::Motion::push,
 *   menu::Motion::push_or_queue, menu::Motion::start, menu::Motion::update,
 *   menu::ObjWidget::ObjWidget, menu::ObjWidget::draw, menu::ObjWidget::dtor,
 *   menu::ObjWidget::dtor_delete and 9 more.
 * Uses: kn::ModelObj, kn::Projection, YS::ANMATR, YS::OBJDATA, SOUND, bar_find_nth,
 *   dk_vsync_func_frame_time, fmatrix_set_identity, menu_obj_widget_vtable.
 */
#include "../common/types.h"
#include "unit_002ee8a8_structs.hpp"

// 0x2ee8a8-0x2ef1f8: a model view object (model, light/camera block at +80, a motion sequencer at
// +456 with a 4-entry request queue). Linked unit. The vtable (0x363860) stays retail data; the
// constructors and destructors are written as plain functions.

struct Ent2eef08 { u8 pad[8]; u32 v; };
struct V4 {
    f32 x, y, z, w;
    void set(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }
};
struct DrawArgX { u32 a; u16 b; };
struct DrawArgY { u16 a; u8 b; };

extern "C" {
extern u8 menu_obj_widget_vtable[];
extern u8 menu_widget_vtable[];
extern f32 dk_vsync_func_frame_time;
void menu__Widget__ctor(u8*);
void YS__OBJDATA__clear(u8*);
void YS__OBJDATA__set(u8*, u32, s32);
void kn__Projection__Projection(u8*);
void kn__DrawParam__DrawParam(u8*);
void** func_001a93e8(u8*);
u32 func_001a9420(u8*);
void kn__ModelObj__setChunkList(u32, u32);
void kn__Projection__set(u8*, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void kn__Projection__calcMatrix(u8*);
void fmatrix_set_identity(u8*);
void func_00106ac8(u8*);
void func_001a9350(u8*);
void func_00106420(u8*);
void kn__ModelObj__playAnimation(s32, f32);
void kn__ModelObj__calcWithMatrix(s32, void*, s32, s32, s32, s32, f32);
void kn__ModelObj__drawImmediate(s32, void*, void*, void*, s32);
void sceGsSyncPath(s32, s32);
void kn__ModelObj__setTexanm(s32, s32);
Ent2eef08* bar_find_nth(u32, s32, s32);
void YS__ANMATR__each_range(u32, void (*)(u8*, u8*), u32, f32);
void YS__ANMATR__each_trigger(u32, s32 (*)(u8*), void*, f32, f32);
s32 SOUND__createSe(s32);
}


extern "C" {

void menu__Motion__ctor(Seq2ee8a8* s, u8* user);
void menu__Motion__push(Seq2ee8a8* s, u32 id, f32 len);
void menu__Motion___start(Seq2ee8a8* s, f32 from, f32 to);
void menu__Motion__update(Seq2ee8a8* s, f32 dt);

// Initialises a model view object: widget, object data, projection, draw parameters and
// motion.
static inline void ViewInit(u8* p, u32 a, u32 b) {
    menu__Widget__ctor(p);
    MenuObjWidget* w = (MenuObjWidget*)p;
    w->model_no = a;
    w->field_24 = 0;
    *(u32*)p = (u32)menu_obj_widget_vtable;
    YS__OBJDATA__clear(p + 44);
    YS__OBJDATA__set(p + 44, b, 0);
    kn__Projection__Projection(p + 80);
    kn__DrawParam__DrawParam(p + 400);
    menu__Motion__ctor((Seq2ee8a8*)(p + 456), p);
    void** v = func_001a93e8(p + 44);
    w->model = ((u32 (*)(void*, u32))(*(void***)v)[9])(v, w->model_no);
    u32 s = func_001a9420(p + 44);
    kn__ModelObj__setChunkList(w->model, s);
    w->draw.field_24 = s;
    w->draw.fog_color[0] = 0x80;
    w->draw.fog_color[1] = 0x80;
    w->draw.fog_color[2] = 0x80;
    *(f32*)&w->draw.field_20 = 80000.0f;
    w->draw.flags |= 2;
    w->draw.field_b = 0xff;
    kn__Projection__set(p + 80, 512.0f, 0.799999952f, 0.866666615f, 2048.0f, 2048.0f, 1.0f, 16770000.0f, 1.0f, 4000000.0f, 256.0f, 208.0f);
    kn__Projection__calcMatrix(p + 80);
    fmatrix_set_identity(p + 336);
    ((V4*)(p + 384))->set(0.0f, 0.0f, 500.0f, 1.0f);
}

void view_init_wrapper(u8* p, u32 a, u32 b) {
    ViewInit(p, a, b);
}

void menu__ObjWidget__ObjWidget(u8* p, u32 a, u32 b) {
    ViewInit(p, a, b);
}

static inline void ViewFini(u8* p) {
    *(u32*)p = (u32)menu_obj_widget_vtable;
    void** v = func_001a93e8(p + 44);
    ((void (*)(void*, u32, u32))(*(void***)v)[10])(v, ((MenuObjWidget*)p)->model_no, ((MenuObjWidget*)p)->model);
    func_00106ac8(p + 80);
    func_001a9350(p + 44);
    *(u32*)p = (u32)menu_widget_vtable;
}

void func_002eec58(u8* p) {
    ViewFini(p);
}

void menu__ObjWidget__dtor(u8* p) {
    ViewFini(p);
}

void menu__ObjWidget__dtor_delete(u8* p) {
    ViewFini(p);
    func_00106420(p);
}

void menu__Motion__start(Seq2ee8a8* s, u32 id, f32 len);
void menu__Motion__push_or_queue(Seq2ee8a8* s, u32 id, f32 len);

void menu__ObjWidget__startMotion(u8* p, u32 id, f32 len) {
    menu__Motion__start((Seq2ee8a8*)(p + 456), id, len);
}

void menu__ObjWidget__pushMotion(u8* p, u32 id, f32 len) {
    menu__Motion__push_or_queue((Seq2ee8a8*)(p + 456), id, len);
}

// Menu model widget update: steps its motion, plays the model animation and calculates
// its matrix.
s32 menu__ObjWidget__update(u8* p) {
    f32 t = dk_vsync_func_frame_time;
    Seq2ee8a8* s = (Seq2ee8a8*)(p + 456);
    menu__Motion__update(s, t);
    kn__ModelObj__playAnimation(((MenuObjWidget*)p)->model, t);
    f32 y = s->t;
    s32 x = (s32)s->src;
    kn__ModelObj__calcWithMatrix(((MenuObjWidget*)p)->model, p + 336, x, 0, 0, 0, y);
    return 1;
}

void menu__ObjWidget__draw(u8* p, DrawArgX x, DrawArgY y) {
    kn__ModelObj__drawImmediate(((MenuObjWidget*)p)->model, p + 0x50, p + 0x150, p + 0x190, 0);
    sceGsSyncPath(0, 0);
}

void menu__ObjWidget__setTexanm(u8* p, s32 id) {
    kn__ModelObj__setTexanm(((MenuObjWidget*)p)->model, id);
}

static inline void SeqInit(Seq2ee8a8* s, u8* user) {
    s->user = user;
    *(u32*)s = 0;
    s->src = 0;
    s->t = 0;
    s->len = 0;
    s->queue.w[0] = 0;
    s->queue.w[1] = 0;
}

void seq_2eeec8(Seq2ee8a8* s, u8* user) {
    SeqInit(s, user);
}

void menu__Motion__ctor(Seq2ee8a8* s, u8* user) {
    SeqInit(s, user);
}

// Starts a menu motion from an archive entry.
void menu__Motion__push(Seq2ee8a8* s, u32 id, f32 len) {
    s->src = (VObj*)bar_find_nth(id, 9, 0)->v;
    s->target = bar_find_nth(id, 16, 0)->v;
    VObj* o = s->src;
    s->t = len;
    s->len = (f32)o->vt->get(o);
    menu__Motion___start(s, len, -1.0f);
}

// Starts a menu model motion: clears its queue and pushes the new motion.
void menu__Motion__start(Seq2ee8a8* s, u32 id, f32 len) {
    s->queue.w[0] = 0;
    s->queue.w[1] = 0;
    menu__Motion__push(s, id, len);
}

// Plays a model motion right away, or queues it (4-entry ring) when another motion is
// already playing.
void menu__Motion__push_or_queue(Seq2ee8a8* s, u32 id, f32 len) {
    SeqQ2ee8a8* q = &s->queue;
    if (!s->src) {
        menu__Motion__push(s, id, len);
        return;
    }
    s32 i = q->w[0];
    q->w[0] = (i + 1) % 4;
    QEnt2ee8a8* e = (QEnt2ee8a8*)((u8*)q + 8) + i;
    e->id = id;
    e->len = len;
}

void seq_2ef148(u8* ev, u8* user);

// Advances a menu model's motion by `dt`: on reaching the end, plays the next queued
// motion (4-entry ring) or loops the current one, then updates the attached animation
// targets.
void menu__Motion__update(Seq2ee8a8* s, f32 dt) {
    if (!s->src) return;
    if (!s->busy) {
        f32 old = s->t;
        s->t = old + dt;
        menu__Motion___start(s, old, s->t);
        if (s->t >= s->len) {
            SeqQ2ee8a8* q = &s->queue;
            s32 h = q->w[1];
            if (h != q->w[0]) {
                q->w[1] = (h + 1) % 4;
                QEnt2ee8a8* e = (QEnt2ee8a8*)((u8*)q + 8) + h;
                menu__Motion__push(s, e->id, e->len);
            } else {
                f32 l = ((f32 (*)(VObj*))((void**)s->src->vt)[7])(s->src);
                s->t = s->t - s->len + l;
                menu__Motion___start(s, l, s->t);
            }
        }
    }
    if (s->target) YS__ANMATR__each_range(s->target, seq_2ef148, (u32)s->user, dt);
    s->busy = 0;
}

void seq_2ef148(u8* ev, u8* user) {
    if (ev[4] == 23)
        menu__ObjWidget__setTexanm(user, ((AnmatrRangeEv*)ev)->texanm_id);
}

s32 seq_2ef1b8(u8* ev);

void menu__Motion___start(Seq2ee8a8* s, f32 from, f32 to) {
    if (s->target) YS__ANMATR__each_trigger(s->target, seq_2ef1b8, s, from, to);
}

// Animation trigger event: plays a sound effect when the event type is 8.
s32 seq_2ef1b8(u8* ev) {
    s32 r;
    if (ev[2] == 8)
        r = SOUND__createSe(((AnmatrTriggerEv*)ev)->se_hi * 1000 + ((AnmatrTriggerEv*)ev)->se_lo);
    return r;
}

}
