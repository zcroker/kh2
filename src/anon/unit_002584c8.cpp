/*
 * System overview: the pause key and the pause menu thread (Tz::Pause).
 * What it does in the game: on a pause key press (unless the world map is up or a load is busy)
 *   opens the camp menu or the pause screen, runs the pause thread with its lead message, creates the
 *   pause background and waits for the pause task before leaving.
 * Main functions: Tz::Pause::PauseThread, the camp menu open function, the pause key handler and
 *   the exit step.
 * Globals: tz_pause_next_menu_id, pause_layout, pause_bg_sprite, pause_fade_sprite.
 * Connections: Tz::CampMenu, Tz::Layout and TASK_MANAGER.
 */
// Linked unit 0x002582f8-0x002588e8 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "../tozawa/cmenu_pause.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../tz/ui_accessors.hpp"
#include "../tozawa/item_info.hpp"
#include "../tozawa/multi_seq.hpp"
#include "../tozawa/party_info.hpp"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"

// 002582f8 (was unwritten gap)
namespace n002582f8 {
typedef void (*VF)(void*);
struct VO { VF* vt; };
struct Ent { u8 pad[8]; void (*fn)(void); };
extern u8 pause_menu_active asm("pause_menu_active");
extern u8 D_0035f069 asm("D_0035f069");
extern u8 D_0035f06a_b asm("D_0035f06a");
extern s8 D_0035f06b asm("D_0035f06b");
extern s16 D_0035f06c asm("D_0035f06c");
extern s16 tz_pause_next_menu_id asm("tz_pause_next_menu_id");
extern VO* pause_layfile asm("pause_layfile");
extern VO* pause_layout asm("pause_layout");
extern VO* pause_bg_sprite asm("pause_bg_sprite");
extern u32 D_0035f080 asm("D_0035f080");
extern u32 D_0035f084 asm("D_0035f084");
extern VO* pause_fade_sprite asm("pause_fade_sprite");
extern u32 pause_fade_end_cb asm("pause_fade_end_cb");
Ent* campmenu_find_entry(s32) asm("campmenu_find_entry");
s32 MENU__getReserveType(void) asm("MENU__getReserveType");
void Tz__Selector__SetSelectorData(s32, s32, s32) asm("Tz__Selector__SetSelectorData");
void func_0025f578(void) asm("func_0025f578");
void func_00242790(void) asm("func_00242790");
void func_002427c0(void) asm("func_002427c0");
void field_init_sound(void) asm("field_init_sound");
void func_001384a0(s32) asm("func_001384a0");
void movie_sound_pause_request(s32) asm("movie_sound_pause_request");
extern "C" u8 D_0035f06a;
// Opens the camp (pause) menu: finds the entry for the reserved menu type, sets the
// selector data and pauses field and movie sound.
void func_002582f8(void) asm("func_002582f8");
void func_002582f8(void) {
    if (D_0035f06a_b) campmenu_find_entry(D_0035f06c)->fn();
    if (pause_fade_sprite) { pause_fade_sprite->vt[4](pause_fade_sprite); pause_fade_sprite = 0; }
    if (pause_layfile) { pause_layfile->vt[1](pause_layfile); pause_layfile = 0; }
    if (pause_layout) { pause_layout->vt[4](pause_layout); pause_layout = 0; }
    if (pause_bg_sprite) { pause_bg_sprite->vt[4](pause_bg_sprite); pause_bg_sprite = 0; }
    pause_fade_end_cb = 0;
    if (MENU__getReserveType() != 50) {
        D_0035f080 = 0;
        D_0035f084 = 0;
    }
    Tz__Selector__SetSelectorData(0, 0, -1);
    D_0035f06c = -1;
    tz_pause_next_menu_id = -1;
    D_0035f069 = 0;
    func_0025f578();
    D_0035f06a = 0;
    if (D_0035f06b) {
        func_00242790();
        func_002427c0();
        field_init_sound();
    }
    D_0035f06b = 0;
    func_001384a0(0);
    pause_menu_active = 0;
    movie_sound_pause_request(0);
}
}  // namespace

// 00258468 (was unwritten gap)
namespace n00258468 {
void pause_set_lead_mes(u32) asm("pause_set_lead_mes");
void func_00102448(u32, s32) asm("func_00102448");
void Tz__Pause__PauseThread(void) asm("Tz__Pause__PauseThread");
s32 pause_menu_exit_step(void) asm("pause_menu_exit_step");
// Pause menu thread: shows the lead message and runs the pause loop until it ends.
void func_00258468(u32 t) asm("func_00258468");
void func_00258468(u32 t) {
    pause_set_lead_mes(t);
    func_00102448(t, 1);
    Tz__Pause__PauseThread();
    for (;;) {
        if (pause_menu_exit_step()) break;
        func_00102448(t, 0);
    }
}
}  // namespace

// 002584c8 (was src/anon/batch_w81.cpp)
namespace n002584c8 {
// --- 002584c8: create the global object (inlined constructors) and set it up
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 tz_layout_vtable[] asm("tz_layout_vtable");
extern u8* pause_layout asm("pause_layout");
extern u32 pause_layfile asm("pause_layfile");
extern u32 D_0035f080 asm("D_0035f080");
extern u32 D_0035f084 asm("D_0035f084");
u8* menu_alloc_caller(u32) asm("menu_alloc_caller");
void func_0031a838(u8*) asm("func_0031a838");
void YI__IMAGE_FREEZE__IMAGE_FREEZE(u8*) asm("YI__IMAGE_FREEZE__IMAGE_FREEZE");
// obj_ctor_36eac8
void YI__LAYOUT__LAYOUT(u8*) asm("YI__LAYOUT__LAYOUT");
// obj_ctor_36eae8
u32 func_0023f948(u32, u32) asm("func_0023f948");
u32 func_0023f908(u32, u32) asm("func_0023f908");
void Tz__Layout__create(u8*, u32, u32, u32, u32, u32) asm("Tz__Layout__create");
void Tz__Layout__setNextNum(u8*, s32) asm("Tz__Layout__setNextNum");
void Tz__Layout__SetImageCache(u8*) asm("Tz__Layout__SetImageCache");
void Tz__Selector__SetSelectorData(u32, u32, s32) asm("Tz__Selector__SetSelectorData");
/*TARGET 002584c8*/
// store_session_globals
void Tz__Pause__PauseThread(void) asm("Tz__Pause__PauseThread");
// store_session_globals
void Tz__Pause__PauseThread(void) {
    u8* p = menu_alloc_caller(160);
    *(u32*)p = (u32)dk_obj2d_vtable;
    func_0031a838(p + 12);
    *(u32*)p = (u32)tz_layout_vtable;
    YI__IMAGE_FREEZE__IMAGE_FREEZE(p + 24);  // obj_ctor_36eac8
    YI__LAYOUT__LAYOUT(p + 48);  // obj_ctor_36eae8
    pause_layout = p;
    u32 a = func_0023f948(pause_layfile, 0);
    Tz__Layout__create(pause_layout, 30000, a, func_0023f908(pause_layfile, 0), 0, 0);
    Tz__Layout__setNextNum(pause_layout, -1);
    Tz__Layout__SetImageCache(pause_layout);
    Tz__Selector__SetSelectorData(D_0035f080, D_0035f084, -1);  // store_session_globals
}
}  // namespace n002584c8

// 002585a0 (was src/anon/perm_002585a0.cpp)
namespace n002585a0 {
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
struct P
{
  u8 pad[3];
  u8 b3;
  u8 pad2[0x10];
  s16 h14;
};
extern P *D_0035f080 asm("D_0035f080");
extern s32 D_0035f084 asm("D_0035f084");
extern s16 D_0035f06c asm("D_0035f06c");
extern u8 D_0035f069 asm("D_0035f069");
void Tz__Pause__CreateBg(s32) asm("Tz__Pause__CreateBg");
void Tz__Selector__SetSelectorData(P *, s32, s32) asm("Tz__Selector__SetSelectorData");
// Pause menu: if a selector is pending and the mode is 9, creates the pause background
// and sets the selector data; then clears the pending flag.
/*TARGET 002585a0*/
void pause_create_pending_selector(void) asm("pause_create_pending_selector");
void pause_create_pending_selector(void)
{
  s16 new_var2;
  s16 new_var;
  if (D_0035f080 != 0)
  {
    P **pp;
 do { new_var2 = D_0035f06c; } while (0);
    if (new_var2 == 9)
    {
      new_var = D_0035f080->h14;
      Tz__Pause__CreateBg(new_var = new_var);
      new_var2 = 1;
      Tz__Selector__SetSelectorData(*(&D_0035f080), D_0035f084, (D_0035f069) ? (-new_var2) : (D_0035f080->b3));
    }
  }
  D_0035f069 = 0;
}
}  // namespace n002585a0

// 00258630 (was src/anon/batch_w1593.cpp)
namespace n00258630 {
// ---- 00258630
struct MenuMode1593 { u32 a; u32 list; };
MenuMode1593* getMenuMode1593() asm("_Z11getMenuModev");
s32 TASK_MANAGER__hasTask(u32, u32) asm("TASK_MANAGER__hasTask");
void TASK_MANAGER__create_thread(u32, u32, u32, u32, u32) asm("TASK_MANAGER__create_thread");
void MENU__pauseExit() asm("MENU__pauseExit");
void Tz__CampMenu__InitPriority() asm("Tz__CampMenu__InitPriority");
void pause_bg_exists() asm("pause_bg_exists");
void reset_globals_chain() asm("reset_globals_chain");
s32 func_00287db0() asm("func_00287db0");
extern u8 D_002586e0[] asm("D_002586e0");
extern s16 D_0035f06c asm("D_0035f06c");
// Pause menu exit step: waits for the pause task, exits the pause when done, otherwise
// starts the camp menu thread.
/*TARGET 00258630*/
s32 pause_menu_exit_step(void) asm("pause_menu_exit_step");
s32 pause_menu_exit_step(void) {
    u32 list = getMenuMode1593()->list;
    u32 key = (u32)D_002586e0;
    if (TASK_MANAGER__hasTask(list, key)) return 0;
    if (D_0035f06c < 0) {
        pause_bg_exists();
        MENU__pauseExit();
        return 1;
    }
    if (func_00287db0()) reset_globals_chain();
    Tz__CampMenu__InitPriority();
    TASK_MANAGER__create_thread(getMenuMode1593()->list, 0, 1999, key, 0x1000);
    return 0;
}
}  // namespace n00258630


// 002586e0 (was src/anon/asm_002586e0.s: whole asm, never written in C)
namespace n002586e0 {
struct MenuFn { void (*f0)(); void (*f4)(); void (*f8)(); };
extern u8 D_0035f069 asm("D_0035f069");
extern u8 D_0035f06a asm("D_0035f06a");
extern s16 D_0035f06c asm("D_0035f06c");
extern s16 tz_pause_next_menu_id asm("tz_pause_next_menu_id");
extern u8 D_0035f070 asm("D_0035f070");
void pause_create_pending_selector() asm("pause_create_pending_selector");
void func_00102448(u32, s32) asm("func_00102448");
s32 dk__WM_COMMON__isWorldMap() asm("dk__WM_COMMON__isWorldMap");
s32 YS__CACHE_BUFF__IsFlushing() asm("YS__CACHE_BUFF__IsFlushing");
u32 func_001050c8() asm("func_001050c8");
void func_00274ee8(u32) asm("func_00274ee8");
void func_002535b0(s32) asm("func_002535b0");
void Tz__CampMenu__SetWorldMapType(s32) asm("Tz__CampMenu__SetWorldMapType");
MenuFn* campmenu_find_entry(s32) asm("campmenu_find_entry");
void MENU__SetPauseExitCallBack(void (*)()) asm("MENU__SetPauseExitCallBack");
void func_00258ab0() asm("func_00258ab0");
void pause_run_end_fade_callback() asm("_Z27pause_run_end_fade_callbackv");
s32 func_0025f568() asm("func_0025f568");
void func_00258b28(s32) asm("func_00258b28");
void pause_leave_bg() asm("pause_leave_bg");

// Handles a pause key press: unless the world map is up or a load is busy, opens the
// camp menu or the world map menu and sets its exit callback. `key` is the pressed
// button.
/*TARGET 002586e0*/
void func_002586e0(u32 key) asm("func_002586e0");
void func_002586e0(u32 key) {
    D_0035f06a = 1;
    pause_create_pending_selector();
    func_00102448(key, 1);
    if (D_0035f06c == 4 && dk__WM_COMMON__isWorldMap()) {
        while (YS__CACHE_BUFF__IsFlushing()) func_00102448(key, 0);
        func_00274ee8(func_001050c8());
        func_002535b0(0);
    } else if (D_0035f06c == 1) {
        Tz__CampMenu__SetWorldMapType(2);
    }
    campmenu_find_entry(D_0035f06c)->f4();
    D_0035f070 = 0;
    MENU__SetPauseExitCallBack(func_00258ab0);
    for (;;) {
        pause_run_end_fade_callback();
        if (!D_0035f070) goto W;
        if (D_0035f06c != 3) goto T1;
        if (func_0025f568()) goto M1;
        goto E3;
    W:
        func_00102448(key, 1);
        continue;
    E3:
        D_0035f069 = 1;
        tz_pause_next_menu_id = 9;
        break;
    T1:
        if (D_0035f06c != 1) goto T4;
        D_0035f069 = 1;
        tz_pause_next_menu_id = 9;
        break;
    M1:
        func_00258b28(1);
        tz_pause_next_menu_id = -1;
        break;
    T4:
        if (D_0035f06c == 4) {
            tz_pause_next_menu_id = 9;
            D_0035f069 = 1;
        }
        break;
    }
    if (tz_pause_next_menu_id < 0) pause_leave_bg();
    func_00102448(key, 1);
    campmenu_find_entry(D_0035f06c)->f8();
    D_0035f06c = tz_pause_next_menu_id;
    tz_pause_next_menu_id = -1;
    D_0035f06a = 0;
}
}  // namespace n002586e0
