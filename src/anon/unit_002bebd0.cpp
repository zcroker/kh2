/*
 * System overview: world map ship, camera and symbols.
 * What it does in the game: on the world map (where the Gummi Ship flies between worlds) it moves
 * and controls the ship, runs the lock-on camera, updates world symbols and their states, runs
 * world map events ("libretto"), and the root window and message widgets.
 * Main classes: worldmap::ActionShip (control, calc_movement), worldmap::LockOnCamera (update,
 * getEyeAt), worldmap::Symbol (setState, _OVR_checkState/_OVR_applyState), worldmap::Event
 * (execLibretto, isActive), worldmap::RootWindow (execTask, get), MessageWidget.
 * Globals: world map work at 0x361980-0x361a70.
 * Connections: FIELD::CreateThread, LIGHTSET, YS::MATH::Bezier4, YS::WORLDFLAG, YS::EVENT::LayerOn,
 * YS::WINDOW_TUTORIAL, YS::SELECTOR, YI::LAYOUT/IMAGE_CACHE.
 */
#include "../common/types.h"
#include "../kn/fvector.hpp"
#include "tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../tozawa/menu_sound.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../worldmap/libretto.hpp"
#include "../worldmap/rootwindow.hpp"
#include "../worldmap/messagewidget.hpp"
#include "../ohori/sebank.hpp"
#include "unit_002bebd0_structs.hpp"

// ---- 002bebd0 from src/anon/batch_w44.cpp
namespace n002bebd0 {
void func_0017f540(void*, s32, f32, f32) asm("func_0017f540");
// World map action ship: plays motion 153 when its speed passes the halfway mark, otherwise the idle motion.
void worldmap__ActionShip__control(void*, WmActionShip* o) asm("worldmap__ActionShip__control");
void worldmap__ActionShip__control(void*, WmActionShip* o) {
    s32 c = 0;
    WmActionShip* s = o;
    f32 f = s->field_1c;
    if (0.0f < f && !(f < (s->field_110 + s->field_114) * 0.5f)) c = 153;
    func_0017f540(s->motion, c, 8.0f, 0.0f);
}
}  // namespace n002bebd0

// ---- 002bec38 from src/anon/batch_w23.cpp
namespace n002bec38 {
void kn__MotionPrototype0__calcLimitValue(void*, void*, f32, f32) asm("kn__MotionPrototype0__calcLimitValue");
// World map ship movement: works out the motion limit values from its parameters.
void* worldmap__ActionShip__calc_movement(void* a, void*, u8* c) asm("worldmap__ActionShip__calc_movement");
void* worldmap__ActionShip__calc_movement(void* a, void*, u8* c) {
    WmMotionLimitParam* t = (WmMotionLimitParam*)((YsPartyObj*)c)->param;
    kn__MotionPrototype0__calcLimitValue(a, c, t->limit_min, t->limit_max);
    return a;
}
}  // namespace n002bec38

// ---- 002bec70 gap
namespace n002bec70 {
void func_002bec70(void*, WmActionShip* o) asm("func_002bec70");
void func_002bec70(void*, WmActionShip* o) {
    o->flags |= 0x4000000;
}
}  // namespace n002bec70

// ---- 002bec88 from src/anon/batch_w76.cpp
namespace n002bec88 {
void menu__Widget__ctor(u8*) asm("menu__Widget__ctor");
u8* func_001050d8(u32) asm("func_001050d8");
void YS__WINDOW_BALLOON__ctor_dup(u8*, u32, s32) asm("YS__WINDOW_BALLOON__ctor_dup");
void YS__WINDOW_TUTORIAL__WINDOW_TUTORIAL(u8*, u32) asm("YS__WINDOW_TUTORIAL__WINDOW_TUTORIAL");
extern u8 worldmap_message_widget_vtable[] asm("worldmap_message_widget_vtable");
union PtrS { u8* p; s32 i; };
// Constructor of a world map message widget (second copy): makes a balloon or tutorial
// window depending on `kind`.
void worldmap__MessageWidget__MessageWidget_2(u8* o, s32 kind, u32 arg) asm("worldmap__MessageWidget__MessageWidget_2");
void worldmap__MessageWidget__MessageWidget_2(u8* o, s32 kind, u32 arg)
{
    menu__Widget__ctor(o);
    WmMessageWidget* w = (WmMessageWidget*)o;
    w->flags = 0;
    *(u32*)&w->vtbl = (u32)worldmap_message_widget_vtable;
    switch (kind) {
    case 0: {
        u8* p = func_001050d8(2924);
        YS__WINDOW_BALLOON__ctor_dup(p, arg, 0);
        w->box = (WmMsgBox*)p;
        ((WmMsgBox*)p)->field_64 = 2;
        WmMsgBox* q = w->box;
        q->field_4 = 256;
        q->field_8 = 48;
        break;
    }
    case 1: {
        u8* p = func_001050d8(4656);
        YS__WINDOW_TUTORIAL__WINDOW_TUTORIAL(p, arg);
        w->box = (WmMsgBox*)p;
        break;
    }
    }
}
}  // namespace n002bec88

// ---- 002bed48 from src/anon/batch_w77.cpp
namespace n002bed48 {
extern u8 worldmap_message_widget_vtable[] asm("worldmap_message_widget_vtable");
void menu__Widget__ctor(u8*) asm("menu__Widget__ctor");
u8* func_001050d8(s32) asm("func_001050d8");
void YS__WINDOW_BALLOON__ctor_dup(u8*, u32, s32) asm("YS__WINDOW_BALLOON__ctor_dup");
void YS__WINDOW_TUTORIAL__WINDOW_TUTORIAL(u8*, u32) asm("YS__WINDOW_TUTORIAL__WINDOW_TUTORIAL");
// Constructor of a world map message widget: makes a balloon or tutorial window
// depending on `kind`.
void worldmap__MessageWidget__MessageWidget(u8* p, s32 kind, u32 c) asm("worldmap__MessageWidget__MessageWidget");
void worldmap__MessageWidget__MessageWidget(u8* p, s32 kind, u32 c)
{
    menu__Widget__ctor(p);
    WmMessageWidget* w = (WmMessageWidget*)p;
    w->flags = 0;
    *(u32*)&w->vtbl = (u32)worldmap_message_widget_vtable;
    switch (kind) {
    case 0: {
        u8* o = func_001050d8(2924);
        YS__WINDOW_BALLOON__ctor_dup(o, c, 0);
        w->box = (WmMsgBox*)o;
        ((WmMsgBox*)o)->field_64 = 2;
        WmMsgBox* q = w->box;
        q->field_4 = 256;
        q->field_8 = 48;
        break;
    }
    case 1: {
        u8* o = func_001050d8(4656);
        YS__WINDOW_TUTORIAL__WINDOW_TUTORIAL(o, c);
        w->box = (WmMsgBox*)o;
        break;
    }
    }
}
}  // namespace n002bed48

// ---- 002bee08 gap
namespace n002bee08 {
extern u8 worldmap_message_widget_vtable[] asm("worldmap_message_widget_vtable");
extern u8 menu_widget_vtable[] asm("menu_widget_vtable");
typedef void (*VFn)(void*);
// World map message widget destructor (second copy): deletes its message box and falls back to the base widget vtable.
void func_002bee08(WmMessageWidget* p) asm("func_002bee08");
void func_002bee08(WmMessageWidget* p) {
    WmMessageWidget* w = p;
    w->vtbl = worldmap_message_widget_vtable;
    WmMsgBox* o = w->box;
    ((VFn*)o->vtbl)[3](o);
    w->vtbl = menu_widget_vtable;
}
}  // namespace n002bee08

// ---- 002bee58 from src/anon/batch_w35.cpp
namespace n002bee58 {
extern u8 worldmap_message_widget_vtable[] asm("worldmap_message_widget_vtable");
extern u8 menu_widget_vtable[] asm("menu_widget_vtable");
typedef void (*VFn)(void*);
// World map message widget destructor: deletes its message box and falls back to the base widget vtable.
void worldmap__MessageWidget__dtor(WmMessageWidget* p) asm("worldmap__MessageWidget__dtor");
void worldmap__MessageWidget__dtor(WmMessageWidget* p) {
    WmMessageWidget* w = p;
    w->vtbl = worldmap_message_widget_vtable;
    WmMsgBox* o = w->box;
    ((VFn*)o->vtbl)[3](o);
    w->vtbl = menu_widget_vtable;
}
}  // namespace n002bee58

// ---- 002beea8 from src/anon/batch_w26.cpp
namespace n002beea8 {
inline void* operator new(unsigned int, void* p) { return p; }
void area_free(void*) asm("_ZN4AREA4FreeEPv");
extern u8 worldmap_message_widget_vtable[] asm("worldmap_message_widget_vtable");
extern u8 menu_widget_vtable[] asm("menu_widget_vtable");
struct Obj { void (**vt)(Obj*); };
// World map message widget destructor: frees its box.
void worldmap__MessageWidget__dtor_delete(u8* o) asm("worldmap__MessageWidget__dtor_delete");
void worldmap__MessageWidget__dtor_delete(u8* o) {
    WmMessageWidget* w = (WmMessageWidget*)o;
    w->vtbl = worldmap_message_widget_vtable;
    Obj* c = (Obj*)w->box;
    (*(void (**)(Obj*))((*(u8**)c) + 12))(c);
    w->vtbl = menu_widget_vtable;
    area_free(o);
}
}  // namespace n002beea8

// ---- 002beef8 from src/anon/auto80_199_queue.cpp
namespace n002beef8 {
// World map message widget update: updates its message box; once the box reaches state 3
// (and the widget is not done) it closes the box, runs a world map callback and marks
// the widget done. Always returns 1.
u32 worldmap_msgwidget_update(WmMessageWidget* self) asm("_Z25worldmap_msgwidget_updatePh");
u32 worldmap_msgwidget_update(WmMessageWidget* self) {
    WmMessageWidget* w = self;
    u32 a0 = (u32)w->box;
    u32 t7 = *(u32*)a0;
    ((void (*)(u32))((u32*)t7)[5])(a0);

    u32 t = w->flags;
    t = t & 1u;
    if (t) {
        return 1;
    }

    WmMsgBox* box = w->box;
    if ((box->state ^ 3u) != 0) {
        return 1;
    }

    u32 vt = (u32)box->vtbl;
    u32 fn = ((u32*)vt)[8];
    ((void (*)(u32))fn)((u32)box);
    func_002baa60();
    w->flags |= 1u;
    return 1;
}
}  // namespace n002beef8

// ---- 002bef78 from src/anon/batch_w2027_nsa.cpp
namespace n002bef78 {
struct W2027Obj {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
};
struct W2027Owner { u8 pad[0x24]; W2027Obj* obj; };
struct W2027Pair { s32 x, y; };
struct W2027Tag { u16 a; u8 b; };
void func_002bef78(W2027Owner* p, W2027Pair v, W2027Tag w) asm("func_002bef78");
void func_002bef78(W2027Owner* p, W2027Pair v, W2027Tag w) {
    p->obj->m4();
}
}  // namespace n002bef78

// ---- 002befa8 from src/worldmap/messagewidget.cpp
namespace worldmap {
// Returns 1 when the world map message box has finished (state 7).
u32 MessageWidget::isEnd() {
    u32 v = ((WmMessageWidget*)this)->box->state;
    v ^= 0x7u;
    return (v < 1u);
}
}  // namespace worldmap

// ---- 002befc0 from src/anon/batch_w76.cpp
namespace n002befc0 {
void* func_001050c8(void) asm("func_001050c8");
void menu__Widget__ctor(u8*) asm("menu__Widget__ctor");
void YI__IMAGE_FREEZE__IMAGE_FREEZE(u8*) asm("YI__IMAGE_FREEZE__IMAGE_FREEZE");
void YI__LAYOUT__LAYOUT(u8*) asm("YI__LAYOUT__LAYOUT");
extern u8 menu_layout_widget_vtable[] asm("menu_layout_widget_vtable");
extern u8 worldmap_root_window_vtable[] asm("worldmap_root_window_vtable");
extern u32 worldmap_root_window_instance asm("worldmap_root_window_instance");
u8* worldmap__Manager__get2ldFile(void) asm("worldmap__Manager__get2ldFile");
u32 func_001708f8(u8*, s32) asm("func_001708f8");
u8* bar_find_nth(u32, s32, s32) asm("bar_find_nth");
void func_002ef1f8(u8*, u32, u32) asm("func_002ef1f8");
void worldmap__RootWindow__execTask(void) asm("worldmap__RootWindow__execTask");
void func_00102c18(s32, u32, void*) asm("func_00102c18");
// World map root window constructor: builds the widget, image and layout, loads the
// world map 2D file and creates the layout from its entries 28 and 29, then starts its
// update task.
void worldmap__RootWindow__RootWindow_2(u8* o) asm("worldmap__RootWindow__RootWindow_2");
void worldmap__RootWindow__RootWindow_2(u8* o)
{
    u32 v = (u32)func_001050c8();
    menu__Widget__ctor(o);
    WmRootWindow* r = (WmRootWindow*)o;
    r->field_24 = v;
    *(u32*)&r->vtbl = (u32)menu_layout_widget_vtable;
    YI__IMAGE_FREEZE__IMAGE_FREEZE(r->image_freeze);
    YI__LAYOUT__LAYOUT(r->layout);
    *(u32*)&r->vtbl = (u32)worldmap_root_window_vtable;
    worldmap_root_window_instance = (u32)o;
    r->cache_buf = func_001708f8(worldmap__Manager__get2ldFile(), -1);
    u8* x = bar_find_nth(r->cache_buf, 28, 0);
    u8* y = bar_find_nth(r->cache_buf, 29, 0);
    func_002ef1f8(o, ((BarEntry*)x)->data, ((BarEntry*)y)->data);
    r->flags |= 1;
    func_00102c18(1, 0x19258, (void*)worldmap__RootWindow__execTask);
}
}  // namespace n002befc0

// ---- 002bf098 from src/anon/batch_w77.cpp
namespace n002bf098 {
extern u8 menu_layout_widget_vtable[] asm("menu_layout_widget_vtable");
extern u8 worldmap_root_window_vtable[] asm("worldmap_root_window_vtable");
extern u8* worldmap_root_window_instance asm("worldmap_root_window_instance");
extern u8 D_002bf308 asm("D_002bf308");
u32 func_001050c8(void) asm("func_001050c8");
void menu__Widget__ctor(u8*) asm("menu__Widget__ctor");
void YI__IMAGE_FREEZE__IMAGE_FREEZE(u8*) asm("YI__IMAGE_FREEZE__IMAGE_FREEZE");
void YI__LAYOUT__LAYOUT(u8*) asm("YI__LAYOUT__LAYOUT");
u32 worldmap__Manager__get2ldFile(void) asm("worldmap__Manager__get2ldFile");
u32 func_001708f8(u32, s32) asm("func_001708f8");
u8* bar_find_nth(u32, s32, s32) asm("bar_find_nth");
void func_002ef1f8(u8*, u32, u32) asm("func_002ef1f8");
void func_00102c18(s32, s32, void*) asm("func_00102c18");
// World map root window constructor: builds the widget, image and layout, loads the
// world map 2D file and creates the layout from its entries 28 and 29, then starts its
// update task.
void worldmap__RootWindow__RootWindow(u8* p) asm("worldmap__RootWindow__RootWindow");
void worldmap__RootWindow__RootWindow(u8* p)
{
    u32 m = func_001050c8();
    menu__Widget__ctor(p);
    WmRootWindow* r = (WmRootWindow*)p;
    r->field_24 = m;
    *(u32*)&r->vtbl = (u32)menu_layout_widget_vtable;
    YI__IMAGE_FREEZE__IMAGE_FREEZE(r->image_freeze);
    YI__LAYOUT__LAYOUT(r->layout);
    r->vtbl = worldmap_root_window_vtable;
    worldmap_root_window_instance = p;
    r->cache_buf = func_001708f8(worldmap__Manager__get2ldFile(), -1);
    u8* a = bar_find_nth(r->cache_buf, 28, 0);
    u8* b = bar_find_nth(r->cache_buf, 29, 0);
    func_002ef1f8(p, ((BarEntry*)a)->data, ((BarEntry*)b)->data);
    r->flags |= 1;
    func_00102c18(1, 0x19258, &D_002bf308);
}
}  // namespace n002bf098

// ---- 002bf170 gap
namespace n002bf170 {
extern u8 worldmap_root_window_vtable asm("worldmap_root_window_vtable");
extern u32 worldmap_root_window_instance asm("worldmap_root_window_instance");
extern u8 menu_layout_widget_vtable asm("menu_layout_widget_vtable");
extern u8 menu_widget_vtable asm("menu_widget_vtable");
void func_00170950(u32) asm("_ZN2YS10CACHE_BUFF4FreeEPv");
void YI__LAYOUT__dtor(void*) asm("YI__LAYOUT__dtor");
void YI__IMAGE_FREEZE__dtor(void*) asm("YI__IMAGE_FREEZE__dtor");
// World map root window destructor: clears the global instance, deletes the child window
// through its vtable, frees the cache buffer, then destroys the layout and frozen image
// and falls back to the base menu widget vtable.
void func_002bf170(WmRootWindow* self) asm("func_002bf170");
void func_002bf170(WmRootWindow* self) {
    WmRootWindow* r = self;
    *(u32*)&r->vtbl = (u32)&worldmap_root_window_vtable;
    worldmap_root_window_instance = 0;

    u32 obj = (u32)r->child;
    if (obj != 0) {
        u32 vt = *(u32*)obj;
        ((void (*)(u32))((u32*)vt)[1])(obj);
    }

    func_00170950(r->cache_buf);
    *(u32*)&r->vtbl = (u32)&menu_layout_widget_vtable;
    YI__LAYOUT__dtor((void*)r->layout);
    YI__IMAGE_FREEZE__dtor((void*)r->image_freeze);
    *(u32*)&r->vtbl = (u32)&menu_widget_vtable;
}
}  // namespace n002bf170

// ---- 002bf1f0 from src/anon/auto80_199_queue.cpp
namespace n002bf1f0 {
// World map root window destructor: clears the global instance, deletes the child window
// through its vtable, frees the cache buffer, then destroys the layout and frozen image
// and falls back to the base menu widget vtable.
void worldmap__RootWindow__dtor(WmRootWindow* self) asm("_Z26worldmap__RootWindow__dtorPh");
void worldmap__RootWindow__dtor(WmRootWindow* self) {
    WmRootWindow* r = self;
    *(u32*)&r->vtbl = (u32)&worldmap_root_window_vtable;
    worldmap_root_window_instance = 0;

    u32 obj = (u32)r->child;
    if (obj != 0) {
        u32 vt = *(u32*)obj;
        ((void (*)(u32))((u32*)vt)[1])(obj);
    }

    func_00170950(r->cache_buf);
    *(u32*)&r->vtbl = (u32)&menu_layout_widget_vtable;
    YI__LAYOUT__dtor((void*)r->layout);
    YI__IMAGE_FREEZE__dtor((void*)r->image_freeze);
    *(u32*)&r->vtbl = (u32)&menu_widget_vtable;
}
}  // namespace n002bf1f0

// ---- 002bf270 from src/anon/auto80_199_queue.cpp
namespace n002bf270 {
// Deleting destructor of the world map root window: deletes its child, frees its file,
// destroys the layout and image and frees the object.
u32 worldmap__RootWindow__dtor_delete(u8* self) asm("_Z33worldmap__RootWindow__dtor_deletePh");
u32 worldmap__RootWindow__dtor_delete(u8* self) {
    WmRootWindow* r = (WmRootWindow*)self;
    *(u32*)&r->vtbl = (u32)&worldmap_root_window_vtable;
    worldmap_root_window_instance = 0;

    u32 obj = (u32)r->child;
    if (obj != 0) {
        u32 vt = *(u32*)obj;
        ((void (*)(u32))((u32*)vt)[1])(obj);
    }

    func_00170950(r->cache_buf);
    *(u32*)&r->vtbl = (u32)&menu_layout_widget_vtable;
    YI__LAYOUT__dtor((void*)r->layout);
    YI__IMAGE_FREEZE__dtor((void*)r->image_freeze);
    *(u32*)&r->vtbl = (u32)&menu_widget_vtable;
    return func_00105110(self);
}
}  // namespace n002bf270

// ---- 002bf2f8 from src/worldmap/root_window.cpp
namespace worldmap {
extern u32 worldmap_root_window_instance asm("worldmap_root_window_instance");
void* RootWindow::get() {
    return reinterpret_cast<void*>(worldmap_root_window_instance);
}
}  // namespace worldmap

// ---- 002bf308 from src/anon/batch_w1771_nsa.cpp
namespace n002bf308 {
struct Pos2bf3 { s32 x, y; Pos2bf3(s32 a, s32 b) { x = a; y = b; } };
struct Col2bf3 { u8 r, g, b, a; Col2bf3(u8 r_, u8 g_, u8 b_, u8 a_) { r = r_; g = g_; b = b_; a = a_; } };
struct Drw2bf3 { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void draw(Pos2bf3, Col2bf3); };
extern Drw2bf3* worldmap_root_window_instance asm("worldmap_root_window_instance");
void TASK__kill(void) asm("TASK__kill");
void YI__IMAGE_CACHE__Clear(void) asm("YI__IMAGE_CACHE__Clear");
s32 menu__Widget__updateAll(Drw2bf3*) asm("menu__Widget__updateAll");
// World map root window task: updates and draws all its widgets each frame; kills itself
// when the window is gone.
void worldmap__RootWindow__execTask(void) asm("worldmap__RootWindow__execTask");
void worldmap__RootWindow__execTask(void) {
    if (worldmap_root_window_instance == 0) {
        TASK__kill();
        return;
    }
    YI__IMAGE_CACHE__Clear();
    if (menu__Widget__updateAll(worldmap_root_window_instance)) {
        worldmap_root_window_instance->draw(Pos2bf3(0, 0), Col2bf3(0x80, 0x80, 0x80, 0x80));
    }
    YI__IMAGE_CACHE__Clear();
}
}  // namespace n002bf308

extern "C" const u32 D_00375420[24] = {
    0x000003a2, 0x00092802,
    0x000003a3, 0x00002a04,
    0x000003a4, 0x00010008,
    0x000003a5, 0x00020005,
    0x000003a6, 0x00050006,
    0x000003a7, 0x0000320c,
    0x000003a8, 0x0007000b,
    0x000003a9, 0x00080010,
    0x000003aa, 0x0003000e,
    0x000003ab, 0x00040007,
    0x000003ac, 0x0006000a,
    0x00000456, 0x00000012,
};

// ---- 002bf398 gap
namespace n002bf398 {
struct Ent_2bf398 { s32 id; u8 b4; u8 pad[3]; };
struct Sub_2bf398 { u8 a, b, c; };
struct Obj_2bf398 {
    void* vt;
    u8 p0[0x584];
    u32 flags;
    u8 p1[0xAE4 - 0x58C];
    Sub_2bf398 sub;
    u8 ae7;
    u8 p2[8];
    f32 af0;
    f32 af4;
    Ent_2bf398* ent;
    s32 afc, b00, b04, b08;
};
extern u8 worldmap_symbol_vtable[] asm("worldmap_symbol_vtable");
extern Ent_2bf398 D_00375420[] asm("D_00375420");
void worldmap__Obj__ctor_2(Obj_2bf398*) asm("worldmap__Obj__ctor_2");
s32 table_entry_ptr_b(u8) asm("table_entry_ptr_b");
void worldmap__Symbol__setState(Obj_2bf398*, s32) asm("worldmap__Symbol__setState");
// World map symbol constructor: base init, clears its fields, finds its entry in the
// 12-symbol table by `*key` and sets its starting state.
void func_002bf398(Obj_2bf398* p, s32* key) asm("func_002bf398");
void func_002bf398(Obj_2bf398* p, s32* key) {
    worldmap__Obj__ctor_2(p);
    p->sub.a = 0;
    p->vt = worldmap_symbol_vtable;
    Sub_2bf398* s = &p->sub;
    s->b = 0; s->c = 0;
    p->ae7 = 0;
    p->af4 = p->af0 = 0.0f;
    p->flags |= 0x80000000;
    p->ent = 0;
    p->afc = 0;
    p->b00 = 0;
    p->b04 = 0;
    p->b08 = 0;
    for (u32 i = 0; i < 12; i++) {
        if (D_00375420[i].id == *key) { p->ent = &D_00375420[i]; break; }
    }
    worldmap__Symbol__setState(p, table_entry_ptr_b(p->ent->b4));
}
}  // namespace n002bf398

// ---- 002bf468 from src/anon/batch_w1798_nsa.cpp
namespace n002bf468 {
struct Ent_2bf468 { s32 id; u8 b4; u8 pad[3]; };
struct Sub_2bf468 { u8 a, b, c; };
struct Obj_2bf468 {
    void* vt;
    u8 p0[0x584];
    u32 flags;
    u8 p1[0xAE4 - 0x58C];
    Sub_2bf468 sub;
    u8 ae7;
    u8 p2[8];
    f32 af0;
    f32 af4;
    Ent_2bf468* ent;
    s32 afc, b00, b04, b08;
};
extern u8 worldmap_symbol_vtable[] asm("worldmap_symbol_vtable");
extern Ent_2bf468 D_00375420[] asm("D_00375420");
void worldmap__Obj__ctor_2(Obj_2bf468*) asm("worldmap__Obj__ctor_2");
s32 table_entry_ptr_b(u8) asm("table_entry_ptr_b");
void worldmap__Symbol__setState(Obj_2bf468*, s32) asm("worldmap__Symbol__setState");
// World map symbol constructor: base init, clears its fields, finds its entry in the
// 12-symbol table by `*key` and sets its starting state.
void worldmap__Symbol__ctor(Obj_2bf468* p, s32* key) asm("worldmap__Symbol__ctor");
void worldmap__Symbol__ctor(Obj_2bf468* p, s32* key) {
    worldmap__Obj__ctor_2(p);
    p->sub.a = 0;
    p->vt = worldmap_symbol_vtable;
    Sub_2bf468* s = &p->sub;
    s->b = 0; s->c = 0;
    p->ae7 = 0;
    p->af4 = p->af0 = 0.0f;
    p->flags |= 0x80000000;
    p->ent = 0;
    p->afc = 0;
    p->b00 = 0;
    p->b04 = 0;
    p->b08 = 0;
    for (u32 i = 0; i < 12; i++) {
        if (D_00375420[i].id == *key) { p->ent = &D_00375420[i]; break; }
    }
    worldmap__Symbol__setState(p, table_entry_ptr_b(p->ent->b4));
}
}  // namespace n002bf468

// ---- 002bf538 gap
namespace n002bf538 {
void YS__COLLISION_FLAG__enable(u8*, s32) asm("YS__COLLISION_FLAG__enable");
void YS__OBJ___OVR_exec(u8*) asm("YS__OBJ___OVR_exec");
typedef void (*Msg2bf538)(u8*, s32, s32, u8*, s32);
// Probably enables a world map symbol's collision and sends it a message once it is active, then runs its base update.
void func_002bf538(u8* p) asm("func_002bf538");
void func_002bf538(u8* p) {
    if (!(((WmSymbol*)p)->field_ae4 < 2) && (((WmSymbol*)p)->field_ae7 & 2)) {
        YS__COLLISION_FLAG__enable(p + 1140, 1);
        (*(Msg2bf538**)p)[20](p, 258, 1, p, 0);
    }
    YS__OBJ___OVR_exec(p);
}
}  // namespace n002bf538

// ---- 002bf5a0 from src/anon/batch_w49.cpp
namespace n002bf5a0 {
struct B2bf5a0 { u8 b0 : 1; };
u8* table_entry_ptr_b(u8) asm("table_entry_ptr_b");
void YS__OBJ__start_pax(u8*, s32, s32, s32, s32) asm("YS__OBJ__start_pax");
void worldmap__Symbol___OVR_checkState(u8* p) asm("worldmap__Symbol___OVR_checkState");
void worldmap__Symbol___OVR_checkState(u8* p) {
    u8* v = table_entry_ptr_b(((WmSymbol*)p)->field_af8[4]);
    if (!((B2bf5a0*)&((WmSymbol*)p)->field_ae7)->b0 && ((B2bf5a0*)(v + 3))->b0) YS__OBJ__start_pax(p, 0, 1, 0, 0);
}
}  // namespace n002bf5a0

// ---- 002bf618 from src/anon/batch_w14.cpp
namespace n002bf618 {
s32 table_entry_ptr_b(u8) asm("table_entry_ptr_b");
void worldmap__Symbol__setState(void*, s32) asm("worldmap__Symbol__setState");
void worldmap__Symbol___OVR_applyState(u8* p) asm("worldmap__Symbol___OVR_applyState");
void worldmap__Symbol___OVR_applyState(u8* p) {
    worldmap__Symbol__setState(p, table_entry_ptr_b(((WmSymbol*)p)->field_af8[4]));
}
}  // namespace n002bf618

extern "C" const u32 D_00375480[6] = {0x00000000, 0x80202020, 0x80808080, 0x80808080, 0x80808080, 0x80808080};

// ---- 002bf650 from src/anon/batch_w324.cpp
namespace n002bf650 {
struct W324C4 { u8 r, g, b, a; };
struct W324Sub { u8 pad[4]; u8 kind; u8 id; };
struct W324Obj {
    u8 p0[0x108]; u32 b0:1; u32 b1:1; u32 b2:3; u32 b5:1; u32 b6:1; u32 brest:25;
    u8 p1[0x140 - 0x10c]; u8 mot[0x3ac - 0x140]; W324C4 col;
    u8 p2[0xae4 - 0x3b0]; W324C4 cur;
    u8 p3[0xaf8 - 0xae8]; W324Sub* sub; void* afc; void* b00; u8 p4[4]; u8 eff[4];
};
extern u32 D_00375480[] asm("D_00375480");
void worldmap__BG__showGroup(u8) asm("worldmap__BG__showGroup");
void worldmap__BG__hideGroup(u8) asm("worldmap__BG__hideGroup");
void func_0017f540(void*, s32, f32, f32) asm("func_0017f540");
void* func_0016abf8(W324Obj*, s32, s32, s32) asm("func_0016abf8");
void* YS__OBJ__start_pax(W324Obj*, s32, s32, s32, s32) asm("YS__OBJ__start_pax");
void func_001dc920(void*) asm("func_001dc920");
void func_002f1990(void*) asm("func_002f1990");
s32 func_00181500(s32) asm("func_00181500");
void YS__SINGLETON_EFFECT__start_bind(void*, s32, W324Obj*) asm("YS__SINGLETON_EFFECT__start_bind");
static inline bool cf(W324C4* p) { if (p->r < 2) return false; u32 m = p->a & 2; u32 r = m == 0; return r; }
static inline bool big(W324C4* p) { return p->r >= 3; }
// Sets the state of a world map symbol (a world or place icon): shows or hides its
// background groups and starts or stops its effects.
void worldmap__Symbol__setState(W324Obj* o, W324C4* p) asm("worldmap__Symbol__setState");
void worldmap__Symbol__setState(W324Obj* o, W324C4* p) {
    s32 m = 151;
    if (p->r != 0) {
        if (p->r != 1) {
            o->b1 = 0; o->b5 = 0;
            worldmap__BG__showGroup(o->sub->id);
        } else {
            o->b1 = 0; o->b5 = 1;
            m = 161;
            worldmap__BG__hideGroup(o->sub->id);
        }
    } else {
        o->b1 = 1; o->b5 = 1;
        m = 161;
        worldmap__BG__hideGroup(o->sub->id);
    }
    func_0017f540(o->mot, m, 0.0f, 0.0f);
    if (cf(p)) o->b6 = 0;
    else o->b6 = 1;
    if (p->a & 1) {
        if (o->afc == 0) o->afc = func_0016abf8(o, 3, 1, 0);
    } else if (o->afc) {
        func_001dc920(o->afc);
        o->afc = 0;
    }
    if (big(p)) {
        if (o->b00 == 0) o->b00 = YS__OBJ__start_pax(o, 5, 1, 0, 0);
    } else if (o->b00) {
        func_001dc920(o->b00);
        o->b00 = 0;
    }
    u32 cv = D_00375480[p->r];
    W324C4* d = &o->col; d->r = cv; d->g = cv >> 8; d->b = cv >> 16; d->a = cv >> 24;
    if (o->sub->kind == 18) {
        if (p->r < 2) func_002f1990(o->eff);
        else if (func_00181500(0x481c)) YS__SINGLETON_EFFECT__start_bind(o->eff, 8, o);
        else YS__SINGLETON_EFFECT__start_bind(o->eff, 6, o);
    }
    o->cur = *p;
}
}  // namespace n002bf650

// ---- 002bf8a8 gap
namespace n002bf8a8 {
void YS__OBJ__start_pax(u8*, s32, s32, s32, s32) asm("YS__OBJ__start_pax");
void start_effect_2bf8a8(u8*, s32, s32, s32) asm("_ZN2YS3OBJ12start_effectEiii");
void func_002bf8a8(u8* p) asm("func_002bf8a8");
void func_002bf8a8(u8* p) {
    YS__OBJ__start_pax(p, 2, 1, 0, 0);
    start_effect_2bf8a8(p, 1, 1, 0);
}
}  // namespace n002bf8a8

// ---- 002bf8f0 from src/anon/perm_002bf8f0.cpp
namespace n002bf8f0 {
typedef unsigned char u8;
typedef signed int s32;
typedef struct OB2
{
  u8 pad[4];
  u8 b4;
} OB2;
typedef struct O2
{
  u8 pad[0xae4];
  u8 kind;
  u8 pad2[0xaf8 - 0xae5];
  OB2 *q;
  u8 pad3[8];
  u8 w[4];
} O2;
void *landing_find_entry_by_kind(u8, void *) asm("landing_find_entry_by_kind");
s32 test_bit_by_halfword(void *) asm("test_bit_by_halfword");
void YS__SINGLETON_EFFECT__start_bind(void *, s32, void *) asm("YS__SINGLETON_EFFECT__start_bind");
// World map symbol: if any landing point of its kind has its episode flag set, starts
// the episode appear effect on it (kinds 2 and up only).
void worldmap__Symbol__appearEpisode(O2 *p) asm("worldmap__Symbol__appearEpisode");
void worldmap__Symbol__appearEpisode(O2 *p)
{
  O2 *new_var;
  void *e;
  if (p->kind < 2)
  {
    return;
  }
  e = 0;
  while ((e = landing_find_entry_by_kind(p->q->b4, e)) != 0)
  {
    if (test_bit_by_halfword(e))
    {
      new_var = p;
      YS__SINGLETON_EFFECT__start_bind(p->w, 4, new_var);
      return;
    }
  }

}
}  // namespace n002bf8f0

// ---- 002bf978 from src/anon/batch_w42.cpp
namespace n002bf978 {
u8* worldmap__Obj__next(void*) asm("worldmap__Obj__next");
void worldmap__Symbol__appearEpisode(void*) asm("worldmap__Symbol__appearEpisode");
// Makes every world map symbol with the episode flag (bit 31) appear for its episode.
void worldmap__Symbol__appearEpisodeAll(void) asm("worldmap__Symbol__appearEpisodeAll");
void worldmap__Symbol__appearEpisodeAll(void)
{
    u8* o = 0;
    while ((o = worldmap__Obj__next(o)) != 0) {
        if (((WmSymbol*)o)->flags_588 & 0x80000000) worldmap__Symbol__appearEpisode(o);
    }
}
}  // namespace n002bf978

// ---- 002bf9d8 from src/anon/batch_owner1025.cpp
namespace n002bf9d8 {
void* FIELD__CreateThread(s32, s32, void (*)(void), s32) asm("FIELD__CreateThread");
void* func_001050d8(s32) asm("func_001050d8");
void worldmap__Event__ctor(void*, void*, void*) asm("worldmap__Event__ctor");
void func_002bfd90(void) asm("func_002bfd90");
void func_002bfdb0(void) asm("func_002bfdb0");
// Creates a world map event: starts its run thread with an end task and builds the event object.
void worldmap__Event__create(void* arg) asm("worldmap__Event__create");
void worldmap__Event__create(void* arg)
{
    u8* t = (u8*)FIELD__CreateThread(1, 15000, func_002bfd90, 16384);
    *(void (**)(void))(t + 48) = func_002bfdb0;
    worldmap__Event__ctor(func_001050d8(8), t, arg);
}
}  // namespace n002bf9d8

// ---- 002bfa40 from src/anon/batch_owner1025.cpp
namespace n002bfa40 {
extern u8* ys_player asm("ys_player");
extern void* D_00361a50 asm("D_00361a50");
void YS__SELECTOR__SetPauseMode(s32) asm("YS__SELECTOR__SetPauseMode");
void func_00197760(void) asm("func_00197760");
void func_00197c90(void) asm("func_00197c90");
void dk__Obj2D__hideGroup(s32) asm("dk__Obj2D__hideGroup");
// World map event constructor: stores its arguments, pauses the selector and hides the
// HUD.
void worldmap__Event__ctor_2(void** p, void* a, void* b) asm("worldmap__Event__ctor_2");
void worldmap__Event__ctor_2(void** p, void* a, void* b)
{
    p[0] = a;
    p[1] = b;
    D_00361a50 = p;
    YS__SELECTOR__SetPauseMode(12);
    ((WmSys*)ys_player)->layer->flags |= 1;
    func_00197760();
    func_00197c90();
    dk__Obj2D__hideGroup(201);
}
}  // namespace n002bfa40

// ---- 002bfa98 from src/anon/batch_w1671.cpp
namespace n002bfa98 {
extern s32 D_00361a50 asm("D_00361a50");
extern u8* ys_player asm("ys_player");
void YS__SELECTOR__SetPauseMode(s32) asm("YS__SELECTOR__SetPauseMode");
void func_00197760(void) asm("func_00197760");
void func_00197c90(void) asm("func_00197c90");
void dk__Obj2D__hideGroup(s32) asm("dk__Obj2D__hideGroup");
// World map event start: stores its values, sets pause mode and hides the HUD group.
void worldmap__Event__ctor(s32* a0, s32 a1, s32 a2) asm("worldmap__Event__ctor");
void worldmap__Event__ctor(s32* a0, s32 a1, s32 a2) {
    a0[0] = a1; a0[1] = a2;
    D_00361a50 = (s32)a0;
    YS__SELECTOR__SetPauseMode(12);
    ((WmSys*)ys_player)->layer->flags |= 1;
    func_00197760();
    func_00197c90();
    dk__Obj2D__hideGroup(201);
}
}  // namespace n002bfa98

// ---- 002bfaf0 from src/anon/batch_w27.cpp
namespace n002bfaf0 {
extern u32 D_00361a50 asm("D_00361a50");
extern u8* ys_player asm("ys_player");
void func_001c11a8(u32) asm("func_001c11a8");
void func_00197780(void) asm("func_00197780");
void YS__EVENT__LayerOn(void) asm("YS__EVENT__LayerOn");
void func_00139858(u32) asm("func_00139858");
// World map event end: clears the current event, calls func_001c11a8(12), clears the player's
// layer flag, turns event layers back on and shows HUD group 201.
void worldmap__Event__dtor(void) asm("worldmap__Event__dtor");
void worldmap__Event__dtor(void) {
    D_00361a50 = 0;
    func_001c11a8(12);
    WmLayerObj* t = ((WmSys*)ys_player)->layer;
    t->flags &= ~1;
    func_00197780();
    YS__EVENT__LayerOn();
    func_00139858(201);
}
}  // namespace n002bfaf0

// ---- 002bfb40 from src/anon/batch_w28.cpp
namespace n002bfb40 {
void func_001c11a8(u32) asm("func_001c11a8");
void func_00197780(void) asm("func_00197780");
void YS__EVENT__LayerOn(void) asm("YS__EVENT__LayerOn");
void func_00139858(u32) asm("func_00139858");
extern u32 D_00361a50 asm("D_00361a50");
extern u8* ys_player asm("ys_player");
// World map event end: clears the current event, calls func_001c11a8(12), clears the player's
// layer flag, turns event layers back on and shows HUD group 201.
void worldmap__Event__dtor_2(void) asm("worldmap__Event__dtor_2");
void worldmap__Event__dtor_2(void) {
    D_00361a50 = 0;
    func_001c11a8(12);
    WmLayerObj* q = ((WmSys*)ys_player)->layer;
    q->flags &= ~1;
    func_00197780();
    YS__EVENT__LayerOn();
    func_00139858(201);
}
}  // namespace n002bfb40

// ---- 002bfb90 from src/anon/batch_wcx2.cpp
// shared by the functions below (was copied into each namespace)
struct VecD;
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));

namespace n002bfb90 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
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
struct V62 {
    f32 x, y, z, w;
    V62() {}
    V62(const V62& o) { QCOPY(this, &o); }
} __attribute__((aligned(16)));
struct Obj81 { u32 p0; u32 p4; };
struct Ent81 { u8 pad[8]; u32 k; };
void worldmap__Event__execLibretto(Obj81*, u32) asm("worldmap__Event__execLibretto");
u32 func_002c6218(void) asm("func_002c6218");
void worldmap__CameraManager__remove(u32, s32) asm("worldmap__CameraManager__remove");
s32 YS__WORLDFLAG__GetUpdateFlag(u8*) asm("YS__WORLDFLAG__GetUpdateFlag");
void func_00102448(u32, s32) asm("func_00102448");
Ent81* func_001b8800_101452(u8) asm("YS__WORLDFLAG__Get");
void YS__WORLDFLAG__exec(Ent81*, s32) asm("YS__WORLDFLAG__exec");
void qsort(void*, s32, s32, void*) asm("qsort");
s32 func_002bfcf8(const void*, const void*) asm("func_002bfcf8");
// Per-frame update of world map events: runs the event script, applies world flag
// changes, sorts events and removes cameras that are no longer used.
void worldmap__Event__exec(Obj81* o) asm("worldmap__Event__exec");
void worldmap__Event__exec(Obj81* o)
{
    if (o->p4) {
        worldmap__Event__execLibretto(o, o->p4);
    } else {
        u8 ids[256];
        u32 seen[256];
        s32 n = YS__WORLDFLAG__GetUpdateFlag(ids);
        if (!n) return;
        func_00102448(o->p0, 0);
        s32 i;
        s32 cnt = 0;
        for (i = 0; i < n; i++) YS__WORLDFLAG__exec(func_001b8800_101452(ids[i]), 1);
        qsort(ids, n, 1, (void*)func_002bfcf8);
        for (s32 j = 0; j < n; j++) {
            Ent81* e = func_001b8800_101452(ids[j]);
            u32 k = e->k;
            if (!k) continue;
            s32 t;
            for (t = 0; t < cnt; t++) {
                if (seen[t] == k) break;
            }
            if (t != cnt) continue;
            worldmap__Event__execLibretto(o, e->k);
            seen[cnt++] = e->k;
        }
    }
    worldmap__CameraManager__remove(func_002c6218(), 2);
}
}  // namespace n002bfb90

// ---- 002bfcf8 gap
namespace n002bfcf8 {
u8* YS__WORLDFLAG__Get(u8) asm("YS__WORLDFLAG__Get");
// Sort compare for world flags: by their third byte.
s32 func_002bfcf8(u8* a, u8* b) asm("func_002bfcf8");
s32 func_002bfcf8(u8* a, u8* b) {
    u8* x = YS__WORLDFLAG__Get(*a);
    u8* y = YS__WORLDFLAG__Get(*b);
    return x[2] - y[2];
}
}  // namespace n002bfcf8

// ---- 002bfd48 from src/anon/batch_w29.cpp
namespace n002bfd48 {
void worldmap__Libretto__start(u32) asm("worldmap__Libretto__start");
u32 func_002be4a0(void) asm("func_002be4a0");
void func_00102448(u32, u32) asm("func_00102448");
void worldmap__Event__execLibretto(u32* p, u32 a) asm("worldmap__Event__execLibretto");
void worldmap__Event__execLibretto(u32* p, u32 a) {
    worldmap__Libretto__start(a);
    while (func_002be4a0()) func_00102448(p[0], 0);
}
}  // namespace n002bfd48

// ---- 002bfd90 gap
namespace n002bfd90 {
extern u8* D_00361a50 asm("D_00361a50");
void worldmap__Event__exec(u8*) asm("worldmap__Event__exec");
void worldmap__Symbol__appearEpisodeAll(void) asm("worldmap__Symbol__appearEpisodeAll");
void worldmap__Event__dtor_2(u8*) asm("worldmap__Event__dtor_2");
void AREA_Free_2bfd90(void*) asm("_ZN4AREA4FreeEPv");
void func_002bfd90(void) asm("func_002bfd90");
void func_002bfd90(void) {
    worldmap__Event__exec(D_00361a50);
}
// World map: shows all episode symbols and ends the current world map event.
void func_002bfdb0(void) asm("func_002bfdb0");
void func_002bfdb0(void) {
    worldmap__Symbol__appearEpisodeAll();
    u8* p = D_00361a50;
    if (p) {
        struct NoTail { ~NoTail() {} } nt;
        worldmap__Event__dtor_2(p);
        AREA_Free_2bfd90(p);
    }
}
}  // namespace n002bfd90

// ---- 002bfdf8 from src/anon/tiny.cpp
namespace n002bfdf8 {
extern u32 D_00361a50 asm("D_00361a50");
u32 worldmap__Event__isActive(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z25worldmap__Event__isActivejjjj");
u32 worldmap__Event__isActive(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (D_00361a50 != 0);
}
}  // namespace n002bfdf8

// ---- 002bfe08 from src/anon/batch_w282.cpp
namespace n002bfe08 {
struct V4w282b {
    f32 x, y, z, w;
    V4w282b() {}
    V4w282b(const V4w282b& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    V4w282b& operator=(const V4w282b& o) { if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); return *this; }
} __attribute__((aligned(16)));
static inline V4w282b Lerp_w282(const V4w282b& a, const V4w282b& b, f32 t) {
    V4w282b r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tmfc1 $8, %3\n\tqmtc2 $8, $vf3\n\tvaddw.x $vf4, $vf0, $vf0w\n\tvsub.x $vf4, $vf4, $vf3\n\tvmulax.wxyz ACC, $vf2, $vf3x\n\tvmaddx.wxyz $vf1, $vf1, $vf4x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "r"(&b), "f"(t) : "$8", "memory");
    return r;
}
static inline V4w282b operator-(const V4w282b& a, const V4w282b& b) {
    V4w282b r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline V4w282b operator+(const V4w282b& a, const V4w282b& b) {
    V4w282b r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline V4w282b operator*(const V4w282b& a, f32 s) {
    V4w282b r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "f"(s) : "$8", "memory");
    return r;
}
struct O2bfe08 { u32 vt; u8 pad[12]; V4w282b m16; V4w282b m32; u8 pad2[36]; u32 f84; u8 pad3[4]; u32 f92; u32 f96; f32 f100; u8 pad4[8];
    V4w282b m112; V4w282b m128; V4w282b m144; V4w282b m160; V4w282b m176; V4w282b m192; };
extern u8 worldmap_camera_vtable[] asm("worldmap_camera_vtable");
extern u8 worldmap_event_camera_vtable[] asm("worldmap_event_camera_vtable");
void worldmap__Camera__initialize(O2bfe08*) asm("worldmap__Camera__initialize");
// World map event camera constructor: sets up the base camera and computes the start,
// end and in-between points (20% and 95%) of the camera move over time `f`.
void worldmap__EventCamera__ctor_2(O2bfe08* o, V4w282b* a, V4w282b* b, f32 f) asm("worldmap__EventCamera__ctor_2");
void worldmap__EventCamera__ctor_2(O2bfe08* o, V4w282b* a, V4w282b* b, f32 f) {
    o->f84 = 0;
    o->vt = (u32)worldmap_camera_vtable;
    o->f92 = 0;
    worldmap__Camera__initialize(o);
    o->f96 = 0;
    o->vt = (u32)worldmap_event_camera_vtable;
    o->m112 = o->m16;
    o->m160 = *a + *b;
    o->m128 = Lerp_w282(o->m16, o->m160, 0.2f);
    o->m144 = Lerp_w282(o->m16, o->m160, 0.95f);
    o->m176 = o->m32 - o->m16;
    o->m192 = *b * -1.0f;
    o->f100 = f;
    o->f92 = 0;
}
}  // namespace n002bfe08

// ---- 002bff98 from src/anon/batch_w1948.cpp
namespace n002bff98 {
struct V2bff98 {
    f32 x, y, z, w;
    V2bff98() {}
    V2bff98& operator=(const V2bff98& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline V2bff98 add_2bff98(const V2bff98& a, const V2bff98& b) {
    V2bff98 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
        : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline V2bff98 sub_2bff98(const V2bff98& a, const V2bff98& b) {
    V2bff98 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
        : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline V2bff98 lerp_2bff98(const V2bff98& a, const V2bff98& b, f32 t) {
    V2bff98 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tmfc1 $8, %3\n\tqmtc2 $8, $vf3\n\tvaddw.x $vf4, $vf0, $vf0w\n\tvsub.x $vf4, $vf4, $vf3\n\tvmulax.wxyz ACC, $vf2, $vf3x\n\tvmaddx.wxyz $vf1, $vf1, $vf4x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
        : : "r"(&r), "r"(&a), "r"(&b), "f"(t) : "$8", "memory");
    return r;
}
static inline V2bff98 scale_2bff98(const V2bff98& a, f32 s) {
    V2bff98 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
        : : "r"(&r), "r"(&a), "f"(s) : "$8", "memory");
    return r;
}
struct O2bff98 {
    u32 vt;
    u8 p4[12];
    V2bff98 a;
    V2bff98 b;
    u8 p30[0x54 - 0x30];
    u8 sub[8];
    s32 f5c;
    s32 f60;
    f32 f64;
    u8 p68[8];
    V2bff98 v70;
    V2bff98 v80;
    V2bff98 v90;
    V2bff98 va0;
    V2bff98 vb0;
    V2bff98 vc0;
};
void func_0031cc28(void*) asm("_Z13func_0031cc28Pv");
void worldmap__Camera__initialize(O2bff98*) asm("worldmap__Camera__initialize");
extern u8 worldmap_camera_vtable asm("worldmap_camera_vtable");
extern u8 worldmap_event_camera_vtable asm("worldmap_event_camera_vtable");
// World map event camera constructor: sets up the base camera and computes the start,
// end and in-between points (20% and 95%) of the camera move over time `t`.
void worldmap__EventCamera__ctor(O2bff98* self, V2bff98* p, V2bff98* q, f32 t) asm("worldmap__EventCamera__ctor");
void worldmap__EventCamera__ctor(O2bff98* self, V2bff98* p, V2bff98* q, f32 t) {
    self->vt = (u32)&worldmap_camera_vtable;
    func_0031cc28(self->sub);
    self->f5c = 0;
    worldmap__Camera__initialize(self);
    self->f60 = 0;
    self->vt = (u32)&worldmap_event_camera_vtable;
    self->v70 = self->a;
    self->va0 = add_2bff98(*p, *q);
    self->v80 = lerp_2bff98(self->a, self->va0, 0.2f);
    self->v90 = lerp_2bff98(self->a, self->va0, 0.95f);
    self->vb0 = sub_2bff98(self->b, self->a);
    self->vc0 = scale_2bff98(*q, -1.0f);
    self->f64 = t;
    self->f5c = 0;
}
}  // namespace n002bff98

// ---- 002c0130 from src/anon/auto80_199_queue.cpp
namespace n002c0130 {
// Creates a world map event camera and adds it to the camera manager in slot 2.
u32 func_002c0130(u32 a0, u32 a1, f32 a2) asm("_Z13func_002c0130jjf");
u32 func_002c0130(u32 a0, u32 a1, f32 a2) {
    u32 s18 = func_001050d8(208);
    worldmap__EventCamera__ctor(s18, a0, a1, a2);
    u32 v0 = func_002c6218();
    return worldmap__CameraManager__append(v0, 2, s18);
}
}  // namespace n002c0130

// ---- 002c01a8 gap
namespace n002c01a8 {
typedef n002bff98::V2bff98 V;
struct O2c01a8 {
    u32 vt;
    u8 p4[0x2c];
    V eye;
    V at;
    u8 p50[0x10];
    f32 f60;
    f32 f64;
    u8 p68[8];
    V v70;
    V v80;
    V v90;
    V va0;
    V vb0;
    V vc0;
};
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
V YS__MATH__Bezier4(V*, f32) asm("YS__MATH__Bezier4");
void worldmap__Camera__update(O2c01a8*) asm("worldmap__Camera__update");
// World map camera move step: advances the time, moves the eye along a Bezier curve and
// the look-at point along a blended offset, then updates the camera. Returns 1.
s32 func_002c01a8(O2c01a8* p) asm("func_002c01a8");
s32 func_002c01a8(O2c01a8* p) {
    if (p->f60 < p->f64) {
        p->f60 += dk_vsync_func_frame_time;
        if (p->f64 < p->f60) p->f60 = p->f64;
    }
    f32 t;
    if (0.0f < p->f64) {
        f32 r = p->f60 / p->f64;
        t = (r < 1.0f) ? r : 1.0f;
    } else {
        t = 1.0f;
    }
    p->eye = YS__MATH__Bezier4(&p->v70, t);
    {
        V d = n002bff98::lerp_2bff98(p->vb0, p->vc0, t);
        p->at = n002bff98::add_2bff98(p->eye, d);
    }
    worldmap__Camera__update(p);
    return 1;
}
}  // namespace n002c01a8

// ---- 002c02d0 gap
namespace n002c02d0 {
union UA_002c02d0 { u32 i; f32 f; u8* p; };
void worldmap__Camera__initialize(u8*) asm("worldmap__Camera__initialize");
extern u8 worldmap_camera_vtable[] asm("worldmap_camera_vtable");
extern u8 worldmap_lock_on_camera_vtable[] asm("worldmap_lock_on_camera_vtable");
extern UA_002c02d0 D_00361a70 asm("D_00361a70");
// World map lock-on camera constructor: sets up the base camera, switches to the lock-on
// vtable and copies the target settings.
void func_002c02d0(u8* p, u32 a1, UA_002c02d0* a2) asm("func_002c02d0");
void func_002c02d0(u8* p, u32 a1, UA_002c02d0* a2) {
    *(u32*)p = (u32)worldmap_camera_vtable;
    ((UA_002c02d0*)(p + 84))->i = 0;
    ((UA_002c02d0*)(p + 92))->i = 0;
    worldmap__Camera__initialize(p);
    ((UA_002c02d0*)(p + 96))->i = a1;
    *(u32*)p = (u32)worldmap_lock_on_camera_vtable;
    ((UA_002c02d0*)(p + 100))->i = a2[0].i;
    ((UA_002c02d0*)(p + 104))->i = a2[1].i;
    ((UA_002c02d0*)(p + 108))->i = a2[2].i;
    ((UA_002c02d0*)(p + 112))->i = a2[3].i;
    ((UA_002c02d0*)(p + 116))->i = a2[4].i;
    D_00361a70.p = p;
    ((UA_002c02d0*)(p + 92))->f = 30.0f;
}
}  // namespace n002c02d0

// ---- 002c0370 from src/anon/batch_wcx2.cpp
namespace n002c0370 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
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
void LIGHTSET__init(void* p) asm("LIGHTSET__init");
struct PoolI {
    u8 d[112];
    PoolI() { LIGHTSET__init(this); }
    ~PoolI() {}
} __attribute__((aligned(16)));
union UA_002c0370 { u32 i; f32 f; u8* p; };
void func_0031cc28(u8*) asm("func_0031cc28");
void worldmap__Camera__initialize(u8*) asm("worldmap__Camera__initialize");
extern u8 worldmap_camera_vtable[] asm("worldmap_camera_vtable");
extern u8 worldmap_lock_on_camera_vtable[] asm("worldmap_lock_on_camera_vtable");
extern UA_002c0370 D_00361a70 asm("D_00361a70");
// World map lock-on camera constructor: sets up the base camera, switches to the lock-on
// vtable and copies the target settings.
void worldmap__LockOnCamera__ctor(u8* p, u32 a1, UA_002c0370* a2) asm("worldmap__LockOnCamera__ctor");
void worldmap__LockOnCamera__ctor(u8* p, u32 a1, UA_002c0370* a2) {
    *(u32*)p = (u32)worldmap_camera_vtable;
    func_0031cc28(p + 84);
    ((UA_002c0370*)(p + 92))->i = 0;
    worldmap__Camera__initialize(p);
    ((UA_002c0370*)(p + 96))->i = a1;
    *(u32*)p = (u32)worldmap_lock_on_camera_vtable;
    ((UA_002c0370*)(p + 100))->i = a2[0].i;
    ((UA_002c0370*)(p + 104))->i = a2[1].i;
    ((UA_002c0370*)(p + 108))->i = a2[2].i;
    ((UA_002c0370*)(p + 112))->i = a2[3].i;
    ((UA_002c0370*)(p + 116))->i = a2[4].i;
    D_00361a70.p = p;
    ((UA_002c0370*)(p + 92))->f = 30.0f;
}
}  // namespace n002c0370

// ---- 002c0418 gap
namespace n002c0418 {
extern u32 D_00361a70 asm("D_00361a70");
extern u8 worldmap_camera_vtable[] asm("worldmap_camera_vtable");
void func_002c0418(u8* p) asm("func_002c0418");
void func_002c0418(u8* p) {
    D_00361a70 = 0;
    *(u8**)p = worldmap_camera_vtable;
}
void func_002c0430(u8* p) asm("func_002c0430");
void func_002c0430(u8* p) {
    D_00361a70 = 0;
    *(u8**)p = worldmap_camera_vtable;
}
}  // namespace n002c0418

// ---- 002c0448 from src/anon/tiny_wrappers_more80_relaxed.cpp
namespace n002c0448 {
u32 func_00105110(u32, u32, u32, u32) asm("_Z13func_00105110jjjj");
extern u8 D_00361a70 asm("D_00361a70");
extern u8 worldmap_camera_vtable asm("worldmap_camera_vtable");
// World map lock-on camera deleting destructor: forgets the instance, sets the base vtable and frees it.
u32 worldmap__LockOnCamera__dtor_delete(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z35worldmap__LockOnCamera__dtor_deletejjjj");
u32 worldmap__LockOnCamera__dtor_delete(u32 a0, u32 a1, u32 a2, u32 a3) {
    *(u32*)((u32)((u32)&D_00361a70)) = (u32)(0x00000000u);
    *(u32*)((u32)(a0) + 0u) = (u32)((u32)&worldmap_camera_vtable);
    return func_00105110(a0, a1, a2, a3);
}
}  // namespace n002c0448

// ---- 002c0470 from src/anon/batch_w34.cpp
namespace n002c0470 {
s32 func_00190140(void*) asm("func_00190140");
void worldmap__LockOnCamera__getEyeAt(void*, void*, void*) asm("worldmap__LockOnCamera__getEyeAt");
void worldmap__Camera__update(void*) asm("worldmap__Camera__update");
// World map lock-on camera update: while its lock-on target is valid, gets the eye and look-at
// points and updates the camera, returning 1; returns 0 when the target is gone.
s32 worldmap__LockOnCamera__update(u8* p) asm("worldmap__LockOnCamera__update");
s32 worldmap__LockOnCamera__update(u8* p) {
    if (!func_00190140(p + 100)) return 0;
    worldmap__LockOnCamera__getEyeAt(p, p + 48, p + 64);
    worldmap__Camera__update(p);
    return 1;
}
}  // namespace n002c0470

// ---- 002c04c8 from src/anon/batch_w1958_nsa.cpp
namespace n002c04c8 {
struct V58a {
    f32 x, y, z, w;
    V58a() {}
    V58a& operator=(const V58a& o) { if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); return *this; }
} __attribute__((aligned(16)));
struct O58a { u8 pad[0x60]; void* x60; u8 x64[0x10]; };
struct V58e {
    f32 x, y, z, w;
    V58e() {}
    V58e& operator=(const V58e& o) { if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); return *this; }
    void normalize() {
        f32 len;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)" : "=f"(len) : "r"(this) : "$8", "memory");
    }
} __attribute__((aligned(16)));
static inline V58e operator-(const V58e& a, const V58e& b) {
    V58e r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder" : : "r"(&a), "r"(&b), "r"(&r) : "memory");
    return r;
}
static inline V58e operator+(const V58e& a, const V58e& b) {
    V58e r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder" : : "r"(&a), "r"(&b), "r"(&r) : "memory");
    return r;
}
static inline void w1958_lerp(V58a* r, const V58a* a, const V58a* b, f32 t) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tmfc1 $8, %3\n\tqmtc2 $8, $vf3\n\tvaddw.x $vf4, $vf0, $vf0w\n\tvsub.x $vf4, $vf4, $vf3\n\tvmulax.wxyz ACC, $vf2, $vf3x\n\tvmaddx.wxyz $vf1, $vf1, $vf4x\n\tsqc2 $vf1, 0(%0)" : : "r"(r), "r"(a), "r"(b), "f"(t) : "$8", "memory");
}
static inline void w1958a_vsub(V58a* r, const V58a* a, const V58a* b) {
    asm volatile("lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)" : : "r"(a), "r"(b), "r"(r) : "memory");
}
static inline void w1958a_vadd(V58a* r, const V58a* a, const V58a* b) {
    asm volatile("lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)" : : "r"(a), "r"(b), "r"(r) : "memory");
}
static inline f32 w1958a_vlen(const V58a* a) {
    f32 len;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0" : "=f"(len) : "r"(a) : "$8", "memory");
    return len;
}
void* YS__OBJ__get_pos(void*) asm("YS__OBJ__get_pos");
void YS__TARGET__get_camera_collision_pos(V58a*, void*) asm("YS__TARGET__get_camera_collision_pos");
extern V58a D_01e2bc70 asm("D_01e2bc70");
extern V58a D_01e2bc80 asm("D_01e2bc80");
extern V58a D_01e2bc90 asm("D_01e2bc90");
// World map lock-on camera: computes the eye (`out1`) and look-at (`out2`) points from a
// point 15% of the way from the ship to the target, with an eye offset that blends from
// near to far as the distance goes from 1000 to 6000.
void worldmap__LockOnCamera__getEyeAt(O58a* o, V58a* out1, V58a* out2) asm("worldmap__LockOnCamera__getEyeAt");
void worldmap__LockOnCamera__getEyeAt(O58a* o, V58a* out1, V58a* out2) {
    V58a c;
    V58a a;
    V58a b;
    V58a* p = (V58a*)YS__OBJ__get_pos(o->x60);
    YS__TARGET__get_camera_collision_pos(&a, o->x64);
    w1958_lerp(&c, p, &a, 0.15f);
    V58a* q = (V58a*)YS__OBJ__get_pos(o->x60);
    YS__TARGET__get_camera_collision_pos(&b, o->x64);
    w1958a_vsub(&a, q, &b);
    f32 len = w1958a_vlen(&a);
    f32 t = 0.0f;
    if (1000.0f < len) {
        if (len < 6000.0f) t = (len - 1000.0f) / 5000.0f;
        else t = 1.0f;
    }
    w1958_lerp(&b, &D_01e2bc80, &D_01e2bc90, t);
    w1958a_vadd(&a, &c, &b);
    *out1 = a;
    w1958a_vadd(&a, &c, &D_01e2bc70);
    *out2 = a;
}
}  // namespace n002c04c8

// ---- 002c0688 from src/anon/auto80_199_queue.cpp
namespace n002c0688 {
// Replaces the world map camera with a lock-on camera.
u32 func_002c0688(u32 a0, u32 a1) asm("_Z13func_002c0688jj");
u32 func_002c0688(u32 a0, u32 a1) {
    u32 v0 = func_002c6218();
    ((void(*)(u32, u32))worldmap__CameraManager__remove)(v0, 1);
    u32 s0 = func_001050d8(128);
    worldmap__LockOnCamera__ctor(s0, a0, a1);
    v0 = func_002c6218();
    return worldmap__CameraManager__append(v0, 1, s0);
}
}  // namespace n002c0688

// ---- 002c0700 from src/anon/batch_w3.cpp
namespace n002c0700 {
u32 func_002c6218() asm("func_002c6218");
void worldmap__CameraManager__remove(u32, u32) asm("worldmap__CameraManager__remove");
void worldmap__LockOnCamera__end() asm("worldmap__LockOnCamera__end");
void worldmap__LockOnCamera__end() { worldmap__CameraManager__remove(func_002c6218(), 1); }
}  // namespace n002c0700

// ---- 002c0728 gap
namespace n002c0728 {
extern u32 D_00361a70 asm("D_00361a70");
u32 func_002c0728(void) asm("func_002c0728");
u32 func_002c0728(void) {
    return D_00361a70;
}
}  // namespace n002c0728

// ---- 002c0738 from src/anon/batch_w76.cpp
namespace n002c0738 {
struct V4f { f32 x, y, z, w; };
extern V4f D_01e2bc70 asm("D_01e2bc70");
extern V4f D_01e2bc80 asm("D_01e2bc80");
extern V4f D_01e2bc90 asm("D_01e2bc90");
static inline void Set4(V4f* v, f32 x, f32 y, f32 z, f32 w) { v->x = x; v->y = y; v->z = z; v->w = w; }
// World map static init: sets the default camera target and eye positions.
void unit_002bebd0__static_init_body(u32 a, u32 b, u32 c, u32 d) asm("_Z31unit_002bebd0__static_init_bodyjjjj");
void unit_002bebd0__static_init_body(u32 a, u32 b, u32 c, u32 d)
{
    if (b == 0xffff && a == 1) Set4(&D_01e2bc70, 0.0f, -500.0f, 0.0f, 1.0f);
    if (b == 0xffff && a == 1) Set4(&D_01e2bc80, 0.0f, -1840.0f, -2400.0f, 0.0f);
    if (b == 0xffff && a == 1) Set4(&D_01e2bc90, 0.0f, -3450.0f, -3000.0f, 0.0f);
}
}  // namespace n002c0738

// ---- 002c0820 from src/anon/tiny_wrappers_more.cpp
namespace n002c0820 {
u32 unit_002bebd0__static_init_body(u32, u32, u32, u32) asm("_Z31unit_002bebd0__static_init_bodyjjjj");
u32 unit_002bebd0__static_init(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z26unit_002bebd0__static_initjjjj");
u32 unit_002bebd0__static_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    return unit_002bebd0__static_init_body(0x00000001u, 0x0000ffffu, a2, a3);
}
}  // namespace n002c0820

// ---- 002c0840 gap
namespace n002c0840 {
u32 unit_002bebd0__static_init_body(u32, u32, u32, u32) asm("_Z31unit_002bebd0__static_init_bodyjjjj");
u32 func_002c0840(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_002c0840");
u32 func_002c0840(u32 a0, u32 a1, u32 a2, u32 a3) {
    return unit_002bebd0__static_init_body(0x00000000u, 0x0000ffffu, a2, a3);
}
}  // namespace n002c0840

