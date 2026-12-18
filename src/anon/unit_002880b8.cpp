/*
 * System overview: the basic menu frame (Tz::MenuBasic) that hosts the camp (pause) menu and its
 *   sub menus.
 * What it does in the game: opens the menu managers and the menu thread, loads the basic menu
 *   layout, runs the menu loop until it asks to leave, fades in and out with an end-of-fade callback
 *   and closes the open camp or sub menu on exit; also has selector grid set-up helpers.
 * Main functions: Tz::MenuBasic::Init, Exit, Setup, the menu thread, StartFade, EndFade,
 *   isExistFade, CheckFade, GetMenuId, select_init_fields, select_init_with_tables.
 * Globals: menu_basic_next_menu, menu_basic_fade_sprite, menu_basic_layout, dk_obj2d_heap.
 * Connections: Tz::Pause, TASK_MANAGER, YI::LAYOUT and the camp menu pages.
 */
// Linked unit 0x002880b8-0x00288b00 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "./tiny_auto80_queue_objs.hpp"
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
#include "../tozawa/cmenu_newflg.hpp"
#include "../tozawa/cmenu_slbase.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../tozawa/cmenu_selector.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../tz/ui_accessors.hpp"
#include "../tozawa/cmenu_item.hpp"

// 002880b8 (was src/anon/batch_w3715_g.cpp)
namespace n002880b8 {
s32 func_00103570(void) asm("func_00103570");
s32 func_001063c0(s32, s32) asm("func_001063c0");
void func_0023f800(s32) asm("func_0023f800");
void YI__IMAGE_FREEZE__IMAGE_FREEZE(s32) asm("YI__IMAGE_FREEZE__IMAGE_FREEZE");
void func_00239700(void*) asm("func_00239700");
void YI__LAYOUT__LAYOUT(s32) asm("YI__LAYOUT__LAYOUT");
u8* func_00103eb0(void) asm("func_00103eb0");
void TASK_MANAGER__create_thread(s32, s32, s32, void*, s32) asm("TASK_MANAGER__create_thread");
struct Alloc;
struct AllocVt { void* (*alloc)(Alloc*, s32, s32); };
struct Alloc { AllocVt* vt; };
struct Holder { u8 pad[0x14]; s32 a; };
extern Holder* dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 D_00288308[] asm("D_00288308");
extern s16 menu_basic_next_menu asm("menu_basic_next_menu");
extern s16 menu_basic_next_menu2 asm("menu_basic_next_menu2");
extern u8 menu_basic_thread_running asm("menu_basic_thread_running");
extern void* menu_basic_fade_sprite asm("menu_basic_fade_sprite");
extern s32 menu_basic_image_freeze asm("menu_basic_image_freeze");
extern s32 menu_basic_layout asm("menu_basic_layout");
extern s32 menu_basic_layfile asm("menu_basic_layfile");
/*TARGET 002880b8*/
// Startup: creates the managers kept in menu_basic_layfile..menu_basic_layout and starts a thread.
void Tz__MenuBasic__Init(void) asm("Tz__MenuBasic__Init");
// Startup: creates the managers kept in menu_basic_layfile..menu_basic_layout and starts a thread.
void Tz__MenuBasic__Init(void) {
    // Taking the reference first creates the store's high half early, so the store is ready
    // before the dk_obj2d_heap field load (retail order).
    s32& g334 = menu_basic_layfile;
    menu_basic_next_menu = -1;
    menu_basic_next_menu2 = -1;
    s32 r = func_001063c0(0x1C, func_00103570());
    func_0023f800(r);
    Holder* h = dk_obj2d_heap;
    g334 = r;
    Alloc* a = (Alloc*)h->a;
    u8* p = (u8*)a->vt->alloc(a, 0x198, 0);
    ((DkSprite*)p)->flags = 0;
    *(void**)p = dk_sprite_vtable;
    func_00239700(p + 0x18);
    menu_basic_fade_sprite = p;
    r = func_001063c0(0x18, func_00103570());
    YI__IMAGE_FREEZE__IMAGE_FREEZE(r);
    menu_basic_image_freeze = r;
    r = func_001063c0(0x5C, func_00103570());
    YI__LAYOUT__LAYOUT(r);
    menu_basic_layout = r;
    menu_basic_thread_running = 0;
    TASK_MANAGER__create_thread(((Ta80Sys*)func_00103eb0())->task_mgr, 0, 0x7CE, D_00288308, 0x1000);
}
}  // namespace n002880b8

// 002881c0 (was src/anon/batch_w268.cpp)
namespace n002881c0 {
struct W268VObj { void (**vt)(W268VObj*); };
struct W268FnHolder { u8 pad[8]; void (*fn)(void); };
extern u8 menu_basic_thread_running asm("menu_basic_thread_running");
extern s16 menu_basic_menu_id asm("menu_basic_menu_id");
extern s16 menu_basic_next_menu asm("menu_basic_next_menu");
extern s16 menu_basic_next_menu2 asm("menu_basic_next_menu2");
extern W268VObj* menu_basic_layfile asm("menu_basic_layfile");
extern W268VObj* menu_basic_fade_sprite asm("menu_basic_fade_sprite");
extern W268VObj* menu_basic_image_freeze asm("menu_basic_image_freeze");
extern W268VObj* menu_basic_layout asm("menu_basic_layout");
extern s32 menu_basic_fade_end_cb asm("menu_basic_fade_end_cb");
extern u8 lead_data_layfile[] asm("lead_data_layfile");
extern s32 func_00103398(s32) asm("func_00103398");
extern s32 func_001033b0(s32) asm("func_001033b0");
extern W268FnHolder* campmenu_find_entry(s32) asm("campmenu_find_entry");
extern W268FnHolder* submenu_find_entry_by_id(s32) asm("submenu_find_entry_by_id");
extern void layfile_free_data(void*) asm("layfile_free_data");
// Closes the basic menu frame: runs the exit function of the open camp menu or sub menu
// (freeing the lead data for sub menus), releases its handle, fade sprite, image and
// layout, and resets the menu ids.
/*TARGET 002881c0*/
void Tz__MenuBasic__Exit(void) asm("Tz__MenuBasic__Exit");
void Tz__MenuBasic__Exit(void)
{
    if (menu_basic_thread_running) {
        s32 id = func_00103398(menu_basic_menu_id);
        if (func_001033b0(menu_basic_menu_id) != 1) {
            campmenu_find_entry(id)->fn();
        } else {
            submenu_find_entry_by_id(id)->fn();
            layfile_free_data(lead_data_layfile);
        }
    }
    if (menu_basic_layfile) { menu_basic_layfile->vt[1](menu_basic_layfile); menu_basic_layfile = 0; }
    if (menu_basic_fade_sprite) { menu_basic_fade_sprite->vt[4](menu_basic_fade_sprite); menu_basic_fade_sprite = 0; }
    if (menu_basic_image_freeze) { menu_basic_image_freeze->vt[1](menu_basic_image_freeze); menu_basic_image_freeze = 0; }
    if (menu_basic_layout) { menu_basic_layout->vt[1](menu_basic_layout); menu_basic_layout = 0; }
    menu_basic_menu_id = -1;
    menu_basic_fade_end_cb = 0;
    menu_basic_next_menu = -1;
    menu_basic_thread_running = 0;
    menu_basic_next_menu2 = -1;
}
}  // namespace n002881c0

// 00288308 (was gap, written for the unit)
namespace n00288308 {
void menubasic_set_lead_mes(void) asm("menubasic_set_lead_mes");
void func_00102448(void*, s32) asm("func_00102448");
void func_00288370(void) asm("_ZN2Tz9MenuBasic5SetupEv");
void YI__IMAGE_CACHE__Clear(void) asm("YI__IMAGE_CACHE__Clear");
s32 func_00288400(void*) asm("func_00288400");
void menubasic_leave_fade_obj(void*, s32) asm("menubasic_leave_fade_obj");
// Basic menu thread: shows the lead message and runs the menu loop until it asks to
// leave.
void func_00288308(void* t) asm("func_00288308");
void func_00288308(void* t) {
    menubasic_set_lead_mes();
    func_00102448(t, 1);
    func_00288370();
    for (;;) {
        YI__IMAGE_CACHE__Clear();
        if (func_00288400(t)) { menubasic_leave_fade_obj(t, 0); return; }
        func_00102448(t, 0);
    }
}
}  // namespace n00288308

// 00288370 (was src/tozawa/cmenu_slbase.cpp)
namespace Tz { // method 00288370
extern u32 menu_basic_layfile asm("menu_basic_layfile");
extern u32 menu_basic_image_freeze asm("menu_basic_image_freeze");
extern u32 menu_basic_layout asm("menu_basic_layout");
u32 func_0023f948(...) asm("func_0023f948");
u32 func_0023f908(...) asm("func_0023f908");
u32 func_00103570(...) asm("func_00103570");
void func_00236a58(...) asm("func_00236a58");
void func_0023c100(...) asm("func_0023c100");
// Menu basic setup: loads the image freeze and layout of the basic menu screen.
/*TARGET 00288370*/
void MenuBasic::Setup() {
    u32 s2 = func_0023f948(menu_basic_layfile, 0);
    u32 s0 = func_0023f908(menu_basic_layfile, 0);
    u32 t = func_00103570();

    func_00236a58(menu_basic_image_freeze, s0, t);
    t = func_00103570();

    func_0023c100(menu_basic_layout, s2, menu_basic_image_freeze, t);
}
}  // Tz

// 002883f8 (was src/anon/misc_2.cpp)
namespace n002883f8 {
/*TARGET 002883f8*/
void func_002883f8(void* self) asm("_Z13func_002883f8Pv");
void func_002883f8(void* self) {}
}  // namespace n002883f8

// 00288400 (was src/anon/auto80_199_queue.cpp)
namespace n00288400 {
// Menu basic step: with no menu leaves pause and returns 1. Otherwise, on an exit request calls
// reset_globals_chain, then always runs the menu thread (menu_basic_thread_running set while it runs) and returns
// 0.
/*TARGET 00288400*/
u32 func_00288400(u32 a0) asm("_Z13func_00288400j");
u32 func_00288400(u32 a0) {
    if (menu_basic_menu_id < 0) {
        MENU__pauseExit();
        return 1;
    }

    if (func_00287db0() != 0) {
        reset_globals_chain();
    }

    menu_basic_thread_running = 1;
    Tz__MenuBasic__MenuThread(a0);
    menu_basic_thread_running = 0;
    return 0;
}
}  // namespace n00288400

// 00288478 (was src/anon/batch_w92.cpp)
namespace n00288478 {
struct VT288 { void (*f0)(void); void (*f4)(void); void (*f8)(void); };
void func_002883f8(void*) asm("func_002883f8");
void func_00102448(void*, s32) asm("func_00102448");
s32 func_00103398(s16) asm("func_00103398");
s32 func_001033b0(s16) asm("func_001033b0");
void Tz__SubMenu__InitPriority(void) asm("Tz__SubMenu__InitPriority");
VT288* submenu_find_entry_by_id(s32) asm("submenu_find_entry_by_id");
void Tz__CampMenu__InitPriority(void) asm("Tz__CampMenu__InitPriority");
// set_state_30012
VT288* campmenu_find_entry(s32) asm("campmenu_find_entry");
void MENU__SetPauseExitCallBack(void (*)(void)) asm("MENU__SetPauseExitCallBack");
// set_hook_ptr
void func_00288638(void) asm("func_00288638");
void YI__IMAGE_CACHE__Clear(void) asm("YI__IMAGE_CACHE__Clear");
// clear_64_entries_24
void menubasic_run_end_fade_callback(void) asm("menubasic_run_end_fade_callback");
void layfile_free_data(void*) asm("layfile_free_data");
extern s16 menu_basic_menu_id asm("menu_basic_menu_id");
extern s16 menu_basic_next_menu asm("menu_basic_next_menu");
extern s16 menu_basic_next_menu2 asm("menu_basic_next_menu2");
extern u8 D_0035f330 asm("D_0035f330");
extern u8 lead_data_layfile asm("lead_data_layfile");
// Main menu thread: starts the camp menu or a sub menu, sets their priorities and pause
// state and runs them until closed.
/*TARGET 00288478*/
void Tz__MenuBasic__MenuThread(void* ctx) asm("Tz__MenuBasic__MenuThread");
void Tz__MenuBasic__MenuThread(void* ctx) {
    func_002883f8(ctx);
    func_00102448(ctx, 1);
    s32 id = func_00103398(menu_basic_menu_id);
    s32 kind = func_001033b0(menu_basic_menu_id);
    if (kind != 1) {
        Tz__CampMenu__InitPriority();  // set_state_30012
        campmenu_find_entry(id)->f4();
    } else {
        Tz__SubMenu__InitPriority();
        submenu_find_entry_by_id(id)->f4();
    }
    D_0035f330 = 0;
    MENU__SetPauseExitCallBack(func_00288638);  // set_hook_ptr
    for (;;) {
        YI__IMAGE_CACHE__Clear();  // clear_64_entries_24
        menubasic_run_end_fade_callback();
        if (D_0035f330) break;
        func_00102448(ctx, 0);
    }
    if (kind != 1) {
        campmenu_find_entry(id)->f8();
    } else {
        submenu_find_entry_by_id(id)->f8();
        layfile_free_data(&lead_data_layfile);
    }
    menu_basic_menu_id = menu_basic_next_menu;
    menu_basic_next_menu = menu_basic_next_menu2;
    menu_basic_next_menu2 = -1;
}
}  // namespace n00288478

// 002885d0 (was src/anon/tiny_auto80_queue.cpp)
namespace n002885d0 {
extern void* menu_basic_fade_sprite asm("menu_basic_fade_sprite");
u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
// Removes the menu fade sprite when it is registered (virtual slot 5).
/*TARGET 002885d0*/
void menubasic_leave_fade_obj() asm("_Z24menubasic_leave_fade_objv");
void menubasic_leave_fade_obj() {
    if (dk_obj2d_is_registered(menu_basic_fade_sprite) != 0u) {
        void* p = menu_basic_fade_sprite;
        ((void (*)(void*))(*(u32*)(*(u32*)p + 20u)))(p);
    }
}
}  // namespace n002885d0

// 00288610 (was src/anon/batch_w7.cpp)
namespace n00288610 {
u32 func_002537c8(u32) asm("func_002537c8");
void func_0023fa08(u32, u32) asm("func_0023fa08");
extern u32 menu_basic_layfile asm("menu_basic_layfile");
/*TARGET 00288610*/
void menubasic_set_lead_mes(void) asm("menubasic_set_lead_mes");
void menubasic_set_lead_mes(void) {
    func_0023fa08(menu_basic_layfile, func_002537c8(0));
}
}  // namespace n00288610

// 00288638 (was gap, written for the unit)
namespace n00288638 {
extern u8 D_0035f330 asm("D_0035f330");
void func_00288638(void) asm("func_00288638");
void func_00288638(void) {
    D_0035f330 = 1;
}
}  // namespace n00288638

// 00288648 (was src/anon/tiny.cpp)
namespace n00288648 {
/*TARGET 00288648*/
void menubasic_set_menu_id(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21menubasic_set_menu_idjjjj");
extern u16 D_0035f32a_88648 asm("menu_basic_menu_id");
void menubasic_set_menu_id(u32 a0, u32 a1, u32 a2, u32 a3) {
    D_0035f32a_88648 = (u16)a0;
}
}  // namespace n00288648

// 00288658 (was src/tozawa/cmenu_slbase.cpp)
namespace Tz { // method 00288658
extern u32 menu_basic_next_menu asm("menu_basic_next_menu");
extern u32 menu_basic_next_menu2 asm("menu_basic_next_menu2");
/*TARGET 00288658*/
void MenuBasic::SetNextMenu(s32 nextMenu, s32 nextMenu2) {
    *(u16*)&menu_basic_next_menu = (u16)nextMenu;
    *(u16*)&menu_basic_next_menu2 = (u16)nextMenu2;
}
}  // Tz

// 00288670 (was src/anon/batch_w246.cpp)
namespace n00288670 {
struct W246Sub { u8 pad[184]; u32 flags; inline void set(u32 f) { flags |= f; } };
struct W246Obj { u8 pad[24]; W246Sub sub; };
union W246UP { u8* c; W246Obj* o; s32* i; };
s32 isPause(void) asm("_ZN2Tz5Pause7isPauseEv");
void StartFade(void (*)()) asm("_ZN2Tz5Pause9StartFadeEPFvvE");
void dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
void* GetSequenceUnit(void*, s32) asm("_ZN2YI6LAYOUT15GetSequenceUnitEi");
u8* GetImage(void*, s32) asm("_ZN2YI12IMAGE_FREEZE8GetImageEi");
void dk__Sprite__create(void*, s32, void*, void*, s32, s32) asm("dk__Sprite__create");
extern W246UP menu_basic_fade_sprite asm("menu_basic_fade_sprite");
extern void* menu_basic_image_freeze asm("menu_basic_image_freeze");
extern void* menu_basic_layout asm("menu_basic_layout");
extern void (*menu_basic_fade_end_cb)() asm("menu_basic_fade_end_cb");
// Starts the camp menu fade-out with done callback `cb`. When paused it uses the plain
// fade; otherwise it sets up the fade sprite from the menu layout and plays it.
/*TARGET 00288670*/
void Tz__MenuBasic__StartFade(void (*cb)()) asm("Tz__MenuBasic__StartFade");
void Tz__MenuBasic__StartFade(void (*cb)()) {
    if (isPause()) {
        StartFade(cb);
        return;
    }
    s32 on = 1;
    dk_obj2d_is_registered(menu_basic_fade_sprite.c);
    void* seq = GetSequenceUnit(menu_basic_layout, 0);
    u8* img = GetImage(menu_basic_image_freeze, 0);
    img[400] = on;
    dk__Sprite__create(menu_basic_fade_sprite.c, 30036, seq, img, 5, 0);
    ((DkSprite*)menu_basic_fade_sprite.c)->sq_num = on;
    menu_basic_fade_sprite.o->sub.set(8);
    menu_basic_fade_sprite.c[405] = on;
    menu_basic_fade_end_cb = cb;
}
}  // namespace n00288670

// 00288750 (was src/tozawa/cmenu_slbase.cpp)
namespace Tz { // method 00288750
extern u32 menu_basic_fade_sprite asm("menu_basic_fade_sprite");
extern u32 menu_basic_fade_end_cb asm("menu_basic_fade_end_cb");
u32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
void func_00138c10(u32, u32) asm("func_00138c10");
u32 func_00258cd8(...) asm("func_00258cd8");
void func_00258bc0(u32) asm("func_00258bc0");
// Starts the menu fade out (fade sprite animation 4) and stores `cb` to run when it ends; when
// func_00258cd8(cb) is nonzero it passes cb to func_00258bc0 instead.
/*TARGET 00288750*/
void MenuBasic::EndFade(void (*cb)()) {
    u32 s1 = (u32)cb;
    if (func_00258cd8(s1) != 0) {
        func_00258bc0(s1);
        return;
    }

    dk_obj2d_is_registered(menu_basic_fade_sprite);
    func_00138c10(menu_basic_fade_sprite, 4);
    ((DkSprite*)menu_basic_fade_sprite)->sq_num = 0xFFFFFFFFu;
    menu_basic_fade_end_cb = s1;
}
}  // Tz

// 002887c8 (was src/tozawa/cmenu_slbase.cpp)
namespace Tz { // method 002887c8
extern u32 menu_basic_fade_sprite asm("menu_basic_fade_sprite");
u32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
u32 func_00258cd8(...) asm("func_00258cd8");
u32 func_00258c18(...) asm("func_00258c18");
// Returns nonzero while the menu fade is still running (the save menu fade if active,
// else the fade sprite).
/*TARGET 002887c8*/
u32 MenuBasic::isExistFade() {
    u32 result = 0;

    if (func_00258cd8() != 0) {
        result = func_00258c18();
        goto ret;
    }

    {
        u32 t7 = menu_basic_fade_sprite;
        if (t7 != 0) {
            result = dk_obj2d_is_registered(t7);
        }
    }

ret:
    return result;
}
}  // Tz

// 00288820 (was src/tozawa/cmenu_slbase.cpp)
namespace Tz { // method 00288820
u32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
u32 func_00258cd8(...) asm("func_00258cd8");
u32 func_00258c48(...) asm("func_00258c48");
// Returns 1 when the menu fade has finished.
/*TARGET 00288820*/
u32 MenuBasic::CheckFade() {
    u32 result;
    if (func_00258cd8() != 0u) {
        result = func_00258c48();
    } else {
        dk_obj2d_is_registered(*(u32*)((u8*)&menu_basic_fade_sprite));
        u32 t6 = *(u32*)((u8*)&menu_basic_fade_sprite);
        result = (*(u32*)(t6 + 388u)) == 1u;
    }
    return result;
}
}  // Tz

// 00288870 (was src/anon/auto80_199_queue.cpp)
namespace n00288870 {
// Runs and clears the pending end-of-fade callback, once the fade sprite is gone or func_00288820
// returns nonzero.
/*TARGET 00288870*/
void menubasic_run_end_fade_callback(void) asm("_Z31menubasic_run_end_fade_callbackv");
void menubasic_run_end_fade_callback(void) {
    if (menu_basic_fade_end_cb == 0) {
        return;
    }

    if (dk_obj2d_is_registered(menu_basic_fade_sprite) != 0) {
        if (func_00288820() == 0) {
            return;
        }
    }

    ((void(*)(void))menu_basic_fade_end_cb)();
    menu_basic_fade_end_cb = 0;
}
}  // namespace n00288870

// 002888c8 (was src/tozawa/cmenu_slbase.cpp)
namespace Tz { // method 002888c8
extern u16 menu_basic_menu_id asm("menu_basic_menu_id");
s32 func_00103398(u32) asm("func_00103398");
// Returns the current menu id passed through func_00103398, or -1 when the stored id is negative.
/*TARGET 002888c8*/
s32 MenuBasic::GetMenuId() {
    s32 a0 = (s16)menu_basic_menu_id;
    s32 result = -1;
    if (a0 >= 0) {
        result = (s32)func_00103398((u32)a0);
    }
    return result;
}
}  // Tz

// 002888f8 (was src/anon/batch_w83.cpp)
namespace n002888f8 {
void select_alloc_tables(void*, s16) asm("select_alloc_tables");
void func_00288f48(void*, s32, s32, s32, s32) asm("func_00288f48");
void func_0028af18(void*, s32) asm("func_0028af18");
void func_0028b1b0(void*, s32) asm("func_0028b1b0");
union S16Ptr { s16* p; s16 h; };
struct Grid { s16 h0, h2, h4, pad6, pad8, pad10, pad12, h14, h16, h18, h20, h22, h24, h26, h28, pad30, pad32, pad34; u8 b36, b37, b38, b39; u32 pad40; S16Ptr f44; S16Ptr f48; };
// Initialises the fields of a selector grid of `n` entries of `kind`: allocates the
// tables and sets the item layout values.
/*TARGET 002888f8*/
void select_init_fields(Grid* g, s32 n, u8 kind) asm("select_init_fields");
void select_init_fields(Grid* g, s32 n, u8 kind) {
    g->h0 = 0;
    g->h16 = n;
    g->h2 = -1;
    g->h28 = 1;
    g->b36 = kind;
    g->h20 = -1;
    g->h4 = 0;
    g->h18 = 0;
    g->h22 = 0;
    g->h24 = 0;
    g->h26 = 0;
    g->b37 = 0;
    g->b38 = 0;
    g->b39 = 0;
    select_alloc_tables(g, n);
    func_00288f48(g, 16, 32, 0, 0);
    for (s32 i = 0; i < g->h16; i++) {
        for (s32 j = 0; j < 4; j++) {
            g->f44.p[i * 4 + j] = -1;
            g->f48.p[i * 4 + j] = -1;
        }
    }
    g->h14 = 0;
    func_0028af18(g, 115);
    func_0028b1b0(g, 0);
}
}  // namespace n002888f8

// 002889f0 (was src/anon/batch_w84.cpp)
namespace n002889f0 {
void select_alloc_tables(void*, s16) asm("select_alloc_tables");
void func_00288f48(void*, s32, s32, s32, s32) asm("func_00288f48");
void func_0028af18(void*, s32) asm("func_0028af18");
void func_0028b1b0(void*, s32) asm("func_0028b1b0");
union PU { s16 (*p)[4]; s16 s; };
struct Tbl {
    s16 f0, f2, f4, f6_, f8_, f10_, f12_, f14;
    s16 n, f18, f20, f22, f24, f26, f28, f30;
    u32 f32_;
    u8 c36, c37, c38, c39;
    u32 f40;
    PU a;
    PU b;
};
// Initialises a selector from `n` entries of table `p`: allocates the tables and sets
// the item layout values.
/*TARGET 002889f0*/
void select_init_with_tables(Tbl* p, s32 n, u8 c) asm("select_init_with_tables");
void select_init_with_tables(Tbl* p, s32 n, u8 c) {
    p->f0 = 0;
    p->n = n;
    p->f2 = -1;
    p->f28 = 1;
    p->c36 = c;
    p->f20 = -1;
    p->f4 = 0;
    p->f18 = 0;
    p->f22 = 0;
    p->f24 = 0;
    p->f26 = 0;
    p->c37 = 0;
    p->c38 = 0;
    p->c39 = 0;
    select_alloc_tables(p, n);
    func_00288f48(p, 16, 32, 0, 0);
    for (s32 i = 0; i < p->n; i++) {
        for (s32 j = 0; j < 4; j++) {
            p->a.p[i][j] = -1;
            p->b.p[i][j] = -1;
        }
    }
    p->f14 = 0;
    func_0028af18(p, 115);
    func_0028b1b0(p, 0);
}
}  // namespace n002889f0

// 00288ae8 (was gap, written for the unit)
namespace n00288ae8 {
u32 select_free_tables(u32, u32, u32, u32) asm("select_free_tables");
u32 func_00288ae8(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_00288ae8");
u32 func_00288ae8(u32 a0, u32 a1, u32 a2, u32 a3) {
    return select_free_tables(a0, a1, a2, a3);
}
}  // namespace n00288ae8

