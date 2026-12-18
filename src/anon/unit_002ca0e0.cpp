/*
 * System overview: the Gummi route landing menu on the world map (dk::WM_GLANDING).
 * What it does in the game: when Sora picks a Gummi route on the world map, this menu lets the
 *   player choose the departure point; it loads its file and layout, draws the departure list as the
 *   cursor moves and hands back to the total info window when closed.
 * Main functions: the WM_GLANDING constructor and destructors, dk__WM_GLANDING__create/
 *   createSelectDeparture/draw/drawSelectDeparture, the open functions (func_002ca630, func_002cab98)
 *   and the exists check.
 * Globals: dk_wm_glanding_vtable, dk_wm_glanding_instance and the dk::OBJ2D and Tz::Layout vtables.
 * Connections: the world landing menu and total info panel (unit_002c2228.cpp, unit_002c10e0.cpp).
 */
// Linked unit 0x2ca0e0-0x2cac58: world map gummi route landing menu (dk::WM_GLANDING): C2/C1, D2/D1/D0,
// the menu methods, dk::SE::Play (emitted at the end of this file) and the .rodata tables at 0x375818.
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "unit_002ca0e0_structs.hpp"

namespace Tz { class Select { public: u32 isCursorMove(); u32 isSelectTopMove(); }; }

// .rodata 0x375818-0x375868: menu tables of this file. The functions keep the old extern
// declarations (asm-label aliases), so gcc does not fold the reads.
extern "C" const s16 D_00375818[16] = { 0, 2, 1, -1, 3, 5, 4, -1, 6, 9, 8, -1, 10, 5, 4, -1 };
extern "C" const s16 D_00375838[4] = { 14, 16, 15, 0 };
extern "C" const s16 D_00375840[4] = { 0x3a, 0x3c, 0x3b, -1 };
extern "C" const s16 D_00375848[4] = { 0x3a, 0x3c, 0x39, -1 };
extern "C" const u16 D_00375850[12] = { 0x4a4d, 0x4a4e, 0x4a4f, 0x4a50, 0x4a51, 0x4a52, 0x4a53, 0x4a54, 0x4a55, 0, 0, 0 };

// ---- 002ca0e0 (from batch_w64.cpp)
namespace n002ca0e0 {
// ---------------------------------------------------------------------------
extern char dk_wm_glanding_vtable[] asm("dk_wm_glanding_vtable");
extern char dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern char tz_layout_vtable[] asm("tz_layout_vtable");
extern u8* dk_wm_glanding_instance asm("dk_wm_glanding_instance");
void func_0031a838(u8*) asm("func_0031a838");
void YI__IMAGE_FREEZE__IMAGE_FREEZE(u8*) asm("YI__IMAGE_FREEZE__IMAGE_FREEZE");
// obj_ctor_36eac8
void YI__LAYOUT__LAYOUT(u8*) asm("YI__LAYOUT__LAYOUT");
// obj_ctor_36eae8
void func_0028d140(u8*) asm("func_0028d140");
void pad_set_button_map(s32) asm("pad_set_button_map");
void func_002c5f48(void) asm("func_002c5f48");


// Constructor; registers itself as the global instance.
void dk__WM_GLANDING__WM_GLANDING_2(WMGlanding* p) asm("dk__WM_GLANDING__WM_GLANDING_2");
// Constructor; registers itself as the global instance.
void dk__WM_GLANDING__WM_GLANDING_2(WMGlanding* p) {
    *(u32*)&p->layout.vt = (u32)dk_obj2d_vtable;
    *(u32*)&p->vtbl = (u32)dk_wm_glanding_vtable;
    p->field_c = 0;
    p->flags = 0;
    func_0031a838((u8*)&p->layout.flags);
    *(u32*)&p->layout.vt = (u32)tz_layout_vtable;
    YI__IMAGE_FREEZE__IMAGE_FREEZE(p->layout.image_freeze);  // obj_ctor_36eac8
    YI__LAYOUT__LAYOUT(p->layout.layout);  // obj_ctor_36eae8
    p->select = 0;
    func_0028d140((u8*)&p->light_cur);
    p->file_buf = 0;
    p->menu_no = 0;
    p->jump_on_exit = 0;
    p->field_288 = 0;
    *(u32*)&dk_wm_glanding_instance = (u32)p;
    pad_set_button_map(3);
    func_002c5f48();
}
}  // namespace n002ca0e0

// ---- 002ca170 (from batch_w65.cpp)
namespace n002ca170 {
void func_0031a838(void*) asm("func_0031a838");
// 002e9610: moved to src/sugi/flare.cpp

// 002ee730: moved to src/menu/tutorial_widget.cpp

extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 dk_wm_glanding_vtable[] asm("dk_wm_glanding_vtable");
extern u8 tz_layout_vtable[] asm("tz_layout_vtable");
void YI__IMAGE_FREEZE__IMAGE_FREEZE(void*) asm("YI__IMAGE_FREEZE__IMAGE_FREEZE");
// obj_ctor_36eac8
void YI__LAYOUT__LAYOUT(void*) asm("YI__LAYOUT__LAYOUT");
// obj_ctor_36eae8
void func_0028d140(void*) asm("func_0028d140");
void pad_set_button_map(s32) asm("pad_set_button_map");
void func_002c5f48(void) asm("func_002c5f48");

extern union { WMGlanding* v; u8 c; } dk_wm_glanding_instance asm("dk_wm_glanding_instance");
// Gummi route landing menu constructor: sets vtables, builds its layout, image and light
// cursor, clears its fields, becomes the current instance and sets the pad button map.
void dk__WM_GLANDING__WM_GLANDING(WMGlanding* p) asm("dk__WM_GLANDING__WM_GLANDING");
void dk__WM_GLANDING__WM_GLANDING(WMGlanding* p) {
    *(u32*)&p->layout.vt = (u32)dk_obj2d_vtable;
    *(u32*)&p->vtbl = (u32)dk_wm_glanding_vtable;
    p->field_c = 0;
    p->flags = 0;
    func_0031a838(&p->layout.flags);
    *(u32*)&p->layout.vt = (u32)tz_layout_vtable;
    YI__IMAGE_FREEZE__IMAGE_FREEZE(p->layout.image_freeze);  // obj_ctor_36eac8
    YI__LAYOUT__LAYOUT(p->layout.layout);  // obj_ctor_36eae8
    p->select = 0;
    func_0028d140(&p->light_cur);
    p->file_buf = 0;
    p->menu_no = 0;
    p->jump_on_exit = 0;
    p->field_288 = 0;
    dk_wm_glanding_instance.v = p;
    pad_set_button_map(3);
    func_002c5f48();
}
}  // namespace n002ca170

// ---- 002ca200: D2 dtor (never written before; the D0 at 0x2ca320 without the free)
namespace n002ca200 {
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_wm_glanding_vtable[] asm("dk_wm_glanding_vtable");
extern u8* dk_wm_glanding_instance asm("dk_wm_glanding_instance");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 tz_layout_vtable[] asm("tz_layout_vtable");
void dk__WM_TOTAL_INFO__start(u8*) asm("dk__WM_TOTAL_INFO__start");
void func_00239870(u8*) asm("func_00239870");
void YI__LAYOUT__dtor(u8*) asm("YI__LAYOUT__dtor");
void YI__IMAGE_FREEZE__dtor(u8*) asm("YI__IMAGE_FREEZE__dtor");
// Gummi landing menu destructor: clears the global instance, starts the total info
// window and destroys the light cursor and layout.
void func_002ca200(WMGlanding* o) asm("func_002ca200");
void func_002ca200(WMGlanding* o)
{
    *(u8**)&o->vtbl = dk_wm_glanding_vtable;
    dk_wm_glanding_instance = dk_wm_glanding_instance == (u8*)o ? 0 : dk_wm_glanding_instance;
    dk__WM_TOTAL_INFO__start((u8*)o);
    *(u8**)&o->light_cur.vt = dk_sprite_vtable;
    func_00239870((u8*)&o->light_cur.seq);
    *(u8**)&o->light_cur.vt = dk_obj2d_vtable;
    *(u8**)&o->layout.vt = tz_layout_vtable;
    YI__LAYOUT__dtor(o->layout.layout);
    YI__IMAGE_FREEZE__dtor(o->layout.image_freeze);
    *(u8**)&o->layout.vt = dk_obj2d_vtable;
    *(u8**)&o->vtbl = dk_obj2d_vtable;
}
}  // namespace n002ca200

// ---- 002ca290: D1 dtor (never written before; same body as D2)
namespace n002ca290 {
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_wm_glanding_vtable[] asm("dk_wm_glanding_vtable");
extern u8* dk_wm_glanding_instance asm("dk_wm_glanding_instance");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 tz_layout_vtable[] asm("tz_layout_vtable");
void dk__WM_TOTAL_INFO__start(u8*) asm("dk__WM_TOTAL_INFO__start");
void func_00239870(u8*) asm("func_00239870");
void YI__LAYOUT__dtor(u8*) asm("YI__LAYOUT__dtor");
void YI__IMAGE_FREEZE__dtor(u8*) asm("YI__IMAGE_FREEZE__dtor");
// Gummi landing menu destructor (second copy): clears the global instance, starts the
// total info window and destroys the light cursor and layout.
void func_002ca290(WMGlanding* o) asm("func_002ca290");
void func_002ca290(WMGlanding* o)
{
    *(u8**)&o->vtbl = dk_wm_glanding_vtable;
    dk_wm_glanding_instance = dk_wm_glanding_instance == (u8*)o ? 0 : dk_wm_glanding_instance;
    dk__WM_TOTAL_INFO__start((u8*)o);
    *(u8**)&o->light_cur.vt = dk_sprite_vtable;
    func_00239870((u8*)&o->light_cur.seq);
    *(u8**)&o->light_cur.vt = dk_obj2d_vtable;
    *(u8**)&o->layout.vt = tz_layout_vtable;
    YI__LAYOUT__dtor(o->layout.layout);
    YI__IMAGE_FREEZE__dtor(o->layout.image_freeze);
    *(u8**)&o->layout.vt = dk_obj2d_vtable;
    *(u8**)&o->vtbl = dk_obj2d_vtable;
}
}  // namespace n002ca290

// ---- 002ca320 (from batch_w67.cpp)
namespace n002ca320 {
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
typedef void (*VFn2)(void*, void*);
extern u8 dk_wm_glanding_vtable[] asm("dk_wm_glanding_vtable");
extern u8* dk_wm_glanding_instance asm("dk_wm_glanding_instance");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 tz_layout_vtable[] asm("tz_layout_vtable");
extern u8* dk_obj2d_heap asm("dk_obj2d_heap");
void dk__WM_TOTAL_INFO__start(u8*) asm("dk__WM_TOTAL_INFO__start");
void func_00239870(u8*) asm("func_00239870");
void YI__LAYOUT__dtor(u8*) asm("YI__LAYOUT__dtor");
// set_vtbl_36eae8_then_call
void YI__IMAGE_FREEZE__dtor(u8*) asm("YI__IMAGE_FREEZE__dtor");
  // set_vtbl_36eac8_then_call

// 002ca320: destructor
void dk__WM_GLANDING__dtor_delete(WMGlanding* o) asm("dk__WM_GLANDING__dtor_delete");
// set_vtbl_36eac8_then_call

// 002ca320: destructor
void dk__WM_GLANDING__dtor_delete(WMGlanding* o)
{
    *(u8**)&o->vtbl = dk_wm_glanding_vtable;
    dk_wm_glanding_instance = dk_wm_glanding_instance == (u8*)o ? 0 : dk_wm_glanding_instance;
    dk__WM_TOTAL_INFO__start((u8*)o);
    *(u8**)&o->light_cur.vt = dk_sprite_vtable;
    func_00239870((u8*)&o->light_cur.seq);
    *(u8**)&o->light_cur.vt = dk_obj2d_vtable;
    *(u8**)&o->layout.vt = tz_layout_vtable;
    YI__LAYOUT__dtor(o->layout.layout);  // set_vtbl_36eae8_then_call
    YI__IMAGE_FREEZE__dtor(o->layout.image_freeze);  // set_vtbl_36eac8_then_call
    *(u8**)&o->layout.vt = dk_obj2d_vtable;
    *(u8**)&o->vtbl = dk_obj2d_vtable;
    u8* m = *(u8**)(dk_obj2d_heap + 20);
    (*(VFn2*)(*(u8**)m + 4))(m, o);
}
}  // namespace n002ca320

// ---- 002ca3d0 (from tiny_auto80_fptr4.cpp)
namespace n002ca3d0 {
extern u8 D_00375818 asm("D_00375818");


// Gummi landing menu: returns a value from its fixed table for the current entry and
// column `a1`.
u32 func_002ca3d0(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_002ca3d0");
u32 func_002ca3d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r14, r15;
    r15 = (u32)((WMGlanding*)r4)->field_288;
    r14 = (u32)&D_00375818;
    r15 = (u32)(r15 << 2);
    r15 = (u32)(r15 + r5);
    r15 = (u32)(r15 << 1);
    r15 = (u32)(r15 + r14);
    r2 = (u32)(s32)(*(s16*)((u32)r15 + (s32)(0)));
    return r2;
}
}  // namespace n002ca3d0

// ---- 002ca3f8: row of the base number table for the current mode (never written before)
namespace n002ca3f8 {
extern s16 D_00375818[] asm("D_00375818");
s16* func_002ca3f8(WMGlanding* p) asm("func_002ca3f8");
s16* func_002ca3f8(WMGlanding* p) { return &D_00375818[p->field_288 * 4]; }
}  // namespace n002ca3f8

// ---- 002ca410 (from auto80_199_queue.cpp)
namespace n002ca410 {


// Closes the world map gummi landing menu: removes its cameras, frees the selector and
// file buffer and jumps to the gummi menu if needed.
void func_002ca410(WMGlanding* a0) asm("func_002ca410");
void func_002ca410(WMGlanding* a0) {
    WMGlanding* s1 = a0;

    func_00170950(a0->file_buf);
    func_002c5f60();

    u32 v0 = func_002c6218();
    worldmap__CameraManager__remove(v0, 2);

    u32 t6 = (u32)s1->jump_on_exit;
    if (t6 != 0) {
        if (t6 == 1) {
            u32 a = (u32)s1->menu_no;
            dk__WM_EXIT__jumpGumiMenu(a - 1);
        }
    }

    pad_set_button_map(1);

    u32 s0 = s1->select;
    if (s0 != 0) {
        func_00288b00(s0);
        Tz__Select__Free(s0);
    }

    if (s1 != 0) {
        u32* vt = *(u32**)s1;
        ((VCall16)vt[4])(s1);
    }

    func_001384a0(0);
    func_0014f2b0();
}
}  // namespace n002ca410

// ---- 002ca4c0 (from batch_w87.cpp)
namespace n002ca4c0 {
s32 func_002891e8(void*) asm("func_002891e8");
// ---- 0x2ca4c0 ----
s32 select_update_input(void*) asm("select_update_input");
s32 func_00289310(void*) asm("func_00289310");
void Tz__MenuBase__PadSE(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
void func_002cac40(s32) asm("func_002cac40");
void func_002ca5b8(WMGlanding*) asm("func_002ca5b8");
void func_002ca0a8(void) asm("func_002ca0a8");

// Handles input on the world map gummi landing menu: plays the pad sound and moves to
// the chosen landing point.
void dk__WM_GLANDING__select(WMGlanding* p) asm("dk__WM_GLANDING__select");
void dk__WM_GLANDING__select(WMGlanding* p) {
    s32 a = select_update_input((void*)p->select);
    Tz__MenuBase__PadSE(a, func_00289310((void*)p->select), 0, 0, 1);
    switch (a) {
    case -2:
        func_002cac40(4);
        p->jump_on_exit = 0;
        func_002ca5b8(p);
        break;
    case -4:
    case -1:
        break;
    default:
        if (func_002891e8((void*)p->select) == 0) {
            func_002cac40(2);
            p->jump_on_exit = 1;
            p->flags |= 1;
            func_002ca5b8(p);
            func_002ca0a8();
        } else {
            func_002cac40(2);
            p->jump_on_exit = 0;
            func_002ca5b8(p);
        }
        break;
    }
}
}  // namespace n002ca4c0

// ---- 002ca5b8 (from auto80_199_queue.cpp)
namespace n002ca5b8 {


// Gummi landing menu update: refreshes the layout, runs the selection list and the light
// cursor.
void func_002ca5b8(WMGlanding* a0) asm("func_002ca5b8");
void func_002ca5b8(WMGlanding* a0) {
    WMGlanding* s0 = a0;

    u32 v0 = func_002ca3d0((u32)a0, 1);
    TzLightCur* light_cur = &s0->light_cur;

    func_0023f070(&s0->layout, v0, -1);
    func_0028aa40(s0->select);
    func_0028ce38();

    if (func_0028d6e8(light_cur) != 0) {
        func_00139510(light_cur);
    }
}
}  // namespace n002ca5b8

// ---- 002ca630 (from auto80_199_queue.cpp)
namespace n002ca630 {


// Opens the world map gummi landing menu: clears the image cache, sets up the layout and
// selector and starts the info panel.
void func_002ca630(WMGlanding* a0) asm("func_002ca630");
void func_002ca630(WMGlanding* a0) {
    WMGlanding* s0 = a0;
    YI__IMAGE_CACHE__Clear();  // clear_64_entries_24
    TzLayout* layout = &s0->layout;

    if (dk_obj2d_is_registered(layout) != 0) {
        if (func_00139538(layout) != 0) {
            if (func_0028acc8(s0->select) != 0) {
                func_0028abe0(s0->select);
            }
        }
    }

    if (dk_obj2d_is_registered(layout) == 0) {
        u32* vt = *(u32**)s0;
        ((VCall20)vt[5])(s0);
        return;
    }

    dk__WM_GLANDING_INFO__start((u32)s0->menu_no);
    u32 s2 = func_0023f0c0(layout);
    u32 v0 = func_002ca3d0((u32)s0, 2);
    if (s2 != v0) {
        return;
    }

    dk__WM_GLANDING__select((u32)s0);
}
}  // namespace n002ca630

// ---- 002ca6f8 (from auto80_199_queue.cpp)
namespace n002ca6f8 {
class Select { public: u32 isCursorMove(); u32 isSelectTopMove(); };


void func_002890e0(Obj_002890e0* self, u32 a1, s32 a2, u32 a3, s32 a4) asm("func_002890e0");


// World map landing menu: when the departure list cursor moves, redraws the list
// highlight on the new item and moves the light cursor to it.
void dk__WM_GLANDING__drawSelectDeparture(WMGlanding* a0) asm("dk__WM_GLANDING__drawSelectDeparture");
void dk__WM_GLANDING__drawSelectDeparture(WMGlanding* a0) {
    TzLightCur* light_cur = &a0->light_cur;
    u32 select = a0->select;

    if (((Tz::Select*)select)->isCursorMove() == 0) {
        return;
    }

    u32 s0 = func_002891e8(select);
    func_002890e0(select, 1, 2, 0, -1);
    Tz__Select__SetSeqNum(select, s0, 1, 1, 2, 0, -1);

    u32 v0 = func_002891d0(select);
    Tz__LightCur__setParent(light_cur, v0);  // record_set_value_refresh
    dk__Obj2D__DoubleSuicideOn(light_cur);
}
}  // namespace n002ca6f8

// ---- 002ca7b0 (from auto80_199_queue.cpp)
namespace n002ca7b0 {


void dk__WM_GLANDING__drawSelectDeparture(u8* a0) asm("dk__WM_GLANDING__drawSelectDeparture");


// Gummi landing menu draw: draws the departure selection when the layout is on that
// animation.
void dk__WM_GLANDING__draw(WMGlanding* a0) asm("dk__WM_GLANDING__draw");
void dk__WM_GLANDING__draw(WMGlanding* a0) {
    TzLayout* layout = &a0->layout;
    WMGlanding* s1 = a0;

    if (func_00139538(layout) == 0) {
        u32 v1 = func_0023f0c0(layout);
        u32 v0 = func_002ca3d0((u32)s1, 2);
        if (v1 == v0) {
            dk__WM_GLANDING__drawSelectDeparture((u32)s1);
            return;
        }
    }
}
}  // namespace n002ca7b0

// ---- 002ca828 (from batch_w319.cpp)
namespace n002ca828 {
extern s32 tz_menu_priority asm("tz_menu_priority");
extern u16 D_00375850[] asm("D_00375850");
extern u8 D_00375840[] asm("D_00375840");
extern u8 D_00375848[] asm("D_00375848");
extern u8 D_00375838[] asm("D_00375838");
u32 Tz__Select__Alloc(...) asm("Tz__Select__Alloc");
u8* func_0023f1b0(...) asm("func_0023f1b0");
u32 func_0023c4b8(...) asm("func_0023c4b8");
u32 func_00236ca8(...) asm("func_00236ca8");
u8* menuitem_alloc_from_pool(...) asm("menuitem_alloc_from_pool");
s32 func_0023aa98(...) asm("func_0023aa98");
u32 func_00138c68(...) asm("func_00138c68");
u32 obj_ctor_copy(...) asm("obj_ctor_copy");
s32 func_0023aa18(...) asm("func_0023aa18");
s32 func_0023aa38(...) asm("func_0023aa38");
u32 Tz__Select__Set(...) asm("Tz__Select__Set");
u32 func_00239870(...) asm("func_00239870");
u32 Tz__Select__SetCurrent(...) asm("Tz__Select__SetCurrent");
u32 obj_setup_from_args(...) asm("obj_setup_from_args");
// obj_setup_from_args
u32 Tz__Select__SetSelectMax(...) asm("Tz__Select__SetSelectMax");
// obj_set_field22_from_arg
u32 func_00288f48(...) asm("func_00288f48");
u32 Tz__MenuCursor__SetPri(...) asm("Tz__MenuCursor__SetPri");
u32 Tz__LightCur__Create(...) asm("Tz__LightCur__Create");
u32 func_002891d0(...) asm("func_002891d0");
u32 Tz__LightCur__setParent(...) asm("Tz__LightCur__setParent");
// record_set_value_refresh
u32 dk__Obj2D__DoubleSuicideOn(...) asm("dk__Obj2D__DoubleSuicideOn");
struct W319C { void f(s32, s32) asm("select_init_with_tables"); };

void dk__WM_GLANDING__createSelectDeparture(WMGlanding* p) asm("dk__WM_GLANDING__createSelectDeparture");
struct LayoutV { u8 p0[40]; u32 image_freeze; };
// Builds the "select departure" list on the world map gummi landing menu: one selector
// item per place you can leave from, with layout, image and text positions.
void dk__WM_GLANDING__createSelectDeparture(WMGlanding* p) {
    u8 buf[352];
    s32 i;
    u32 select;
    u32 s7;
    u32 s6;
    tz_menu_priority = 30020;
    select = Tz__Select__Alloc(56);
    ((W319C*)select)->f(2, 1);
    p->select = select;
    s7 = func_0023c4b8(func_0023f1b0(&p->layout), 1);
    s6 = func_00236ca8(((LayoutV*)func_0023f1b0(&p->layout))->image_freeze, 1);
    for (i = 0; i < 2; i++) {
        DkSpriteMessage* v;
        u8* o;
        s32 a, b;
        v = (DkSpriteMessage*)menuitem_alloc_from_pool(s7, s6, 58, i ? 18564 : D_00375850[p->menu_no - 1], 0);
        v->sprite.sq_num = 59;
        o = (u8*)&v->sprite.seq;
        func_00138c68(v, 0, func_0023aa98(o) * i);
        v->align_type = 2;
        obj_ctor_copy(buf, o);
        a = -func_0023aa18(buf);
        b = -func_0023aa38(buf);
        v->text_off_x = a;
        v->text_off_y = b;
        Tz__Select__Set(select, v, i, D_00375840, D_00375848);
        func_00239870(buf);
    }
    Tz__Select__SetCurrent(select, 0, 1, 0, 2);
    obj_setup_from_args(select, 1, 2);  // obj_setup_from_args
    Tz__Select__SetSelectMax(select, 2);  // obj_set_field22_from_arg
    func_00288f48(select, 16, 32, 64, 128);
    Tz__MenuCursor__SetPri(30040, -1);
    Tz__LightCur__Create(&p->light_cur, 30050, 1, 1, &p->layout, D_00375838, 0);
    Tz__LightCur__setParent((u8*)&p->light_cur, func_002891d0(select));  // record_set_value_refresh
    dk__Obj2D__DoubleSuicideOn((u8*)&p->light_cur);
}
}  // namespace n002ca828

// ---- 002caa50 (from batch_w88.cpp)
namespace n002caa50 {
// record408_set_and_refresh
u32 func_001708f8(u32, s32) asm("func_001708f8");
u32 func_002ca3d0(WMGlanding*, u32) asm("func_002ca3d0");
void Tz__Layout__create(u8*, u32, u32, u32, u32, u32) asm("Tz__Layout__create");
void Tz__Layout__SetImageCache(u8*) asm("Tz__Layout__SetImageCache");
void Tz__Layout__setNextNum(u8*, u32) asm("Tz__Layout__setNextNum");
void dk__WM_GLANDING__createSelectDeparture(WMGlanding*) asm("dk__WM_GLANDING__createSelectDeparture");
void func_001391c8(WMGlanding*, u32, u32) asm("func_001391c8");
struct T2caa50 { u8 d[32]; };
void func_0023f800(T2caa50*) asm("func_0023f800");
void func_0023fa08(T2caa50*, u32) asm("func_0023fa08");
u32 func_0023f948(T2caa50*, u32) asm("func_0023f948");
u32 func_0023f908(T2caa50*, u32) asm("func_0023f908");
void func_0023f848(T2caa50*) asm("func_0023f848");

// Creates the Gummi route landing menu: loads its file, creates the layout (layer 30001)
// with its first and next layouts, the departure select list and the frame sprite.
void dk__WM_GLANDING__create(WMGlanding* p, u32 a, u32 b) asm("dk__WM_GLANDING__create");
void dk__WM_GLANDING__create(WMGlanding* p, u32 a, u32 b) {
    p->menu_no = b;
    p->field_288 = 0;
    T2caa50 t;
    func_0023f800(&t);
    u32 r = func_001708f8(a, -1);
    p->file_buf = r;
    func_0023fa08(&t, r);
    u32 x = func_0023f948(&t, 0);
    u32 y = func_0023f908(&t, 0);
    Tz__Layout__create((u8*)&p->layout, 30001, x, y, func_002ca3d0(p, 0), 0);
    Tz__Layout__SetImageCache((u8*)&p->layout);
    Tz__Layout__setNextNum((u8*)&p->layout, func_002ca3d0(p, 2));
    dk__WM_GLANDING__createSelectDeparture(p);
    func_001391c8(p, 30002, 0);
    func_0023f848(&t);
}
}  // namespace n002caa50

// ---- 002cab48: dk::WM_GLANDING::get_jump_flag (from src/worldmap/wm_glanding.cpp)
namespace n002cab48 {
u32 WM_GLANDING_get_jump_flag(WMGlanding* p) asm("_ZN2dk11WM_GLANDING13get_jump_flagEv");
u32 WM_GLANDING_get_jump_flag(WMGlanding* p) {
    u32 v = p->flags;
    return v & 0x1u;
}
}  // namespace n002cab48

// ---- 002cab58 (from tiny_auto80_queue.cpp)
namespace n002cab58 {
extern "C" u32 func_002cab48(...) asm("func_002cab48");


u32 func_002cab58() asm("func_002cab58");
extern u32 D_00361e28_cab58 asm("dk_wm_glanding_instance");
// Returns 1 if the Gummi route landing menu exists and passes its check.
u32 func_002cab58() {
    u32 v = D_00361e28_cab58;
    if (v != 0) {
        if (func_002cab48(v) != 0) {
            return 1;
        }
    }
    return 0;
}
}  // namespace n002cab58

// ---- 002cab98 (from auto80_199_queue.cpp)
namespace n002cab98 {


// Opens the world map Gummi route landing menu (if not already open): sets up 2D,
// allocates and creates the menu from the world map layout file with argument `a0`, and
// switches to state 3.
void func_002cab98(u32 a0) asm("func_002cab98");
void func_002cab98(u32 a0) {
    u32 s1 = a0;

    if (dk_wm_glanding_instance != 0) {
        return;
    }

    func_00138480(0);
    func_0014f2d8();

    SysRoot* sysRoot = (SysRoot*)dk_obj2d_heap;
    u32 obj = (u32)sysRoot->alloc;
    u32* vt = *(u32**)obj;
    u32 s0 = ((FnAlloc)vt[0])(obj, 652, 0);

    dk__WM_GLANDING__WM_GLANDING(s0);
    u32 v0 = worldmap__Manager__get2ldFile();
    dk__WM_GLANDING__create(s0, v0, s1);

    func_002cac40(3);
}
}  // namespace n002cab98

// ---- 002cac40 (from tiny_wrappers_more.cpp)
namespace n002cac40 {
u32 SOUND__createSe(u32, u32, u32, u32) asm("SOUND__createSe");


u32 func_002cac40(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_002cac40");
u32 func_002cac40(u32 a0, u32 a1, u32 a2, u32 a3) {
    return SOUND__createSe(a0, a1, a2, a3);
}
}  // namespace n002cac40

