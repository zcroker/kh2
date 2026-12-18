/*
 * System overview: the Gummi Ship pause menu and game over screen.
 * What it does in the game: runs the pause menu shown during Gummi Ship stages (top page and the
 * advice pages with their pictures) and the Gummi Ship game over screen; also reloads party info
 * (names, illegal worlds for a member) and draws item pictures for menus.
 * Main classes: Tz::GumiPause (Control, CtrlTop, SetupTop, PauseThread, SetupAdvice/CtrlAdvice,
 * CreateAdvice/FadeOutAdvice/LeaveAdvice, UpdateAdvice/UpdateAdviceGra/CreateAdviceGra,
 * GetAdviceInfo, ChkLoadRequest, Draw); Tz::GumiGameOver (Init/Setup/Control/Draw); Tz::PartyInfo
 * (Reload/GetNameId/isIllegalWorld); Tz::ItemPicDraw (Init/Exit/SetData/Create).
 * Connections: Tz::CmConfig (DrawUpdate), the camp menu parts; the Gummi modes are in
 * src/common/gumibattle.cpp and src/common/gumimenu.cpp.
 */
// Linked unit 0x0027ee48-0x00281cf0 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "../tozawa/gumi_pause.hpp"
#include "../tozawa/cmenu_config.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../tz/ui_accessors.hpp"
#include "../tozawa/item_info.hpp"
#include "../tozawa/multi_seq.hpp"
#include "../tozawa/party_info.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../tozawa/chg_member.hpp"
#include "unit_0027f2b0_structs.hpp"

// 0027ee48 (was gap, written for the unit): init of the gumi pause menu (menu table entry 0x33000b; exit is 0x27f110)
namespace n0027ee48 {
struct Hp;
struct HpVt { void* (*alloc)(Hp*, u32, u32); void (*free)(Hp*, void*); };
struct Hp { HpVt* vt; };
struct Sys { u8 pad[20]; Hp* heap; };
struct Mm { u32 a; u32 b; };
extern u8* gumi_pause_advice_work asm("gumi_pause_advice_work");
extern void* gumi_pause_work asm("gumi_pause_work");
extern u8* D_0035f25c asm("D_0035f25c");
extern u8* D_0035f258 asm("D_0035f258");
extern void* gumi_game_over_sel asm("gumi_game_over_sel");
extern u8* gumi_game_over_layout asm("gumi_game_over_layout");
extern s8 D_0035f268 asm("D_0035f268");
extern Sys* dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_sprite_message_vtable[] asm("dk_sprite_message_vtable");
extern u8 tz_layout_vtable[] asm("tz_layout_vtable");
extern s8 D_00374168[] asm("D_00374168");
void Tz__CMData__FreeDataIdx(s32) asm("Tz__CMData__FreeDataIdx");
void Tz__CmComm__DataLoad(s32) asm("Tz__CmComm__DataLoad");
void SetModeMax(s32, s32) asm("_ZN2Tz8MenuBase10SetModeMaxEii");
void PlaySE(s32, s32) asm("_ZN2Tz9MenuSound6PlaySEEib");
void Tz__MenuCursor__SetPri(s32, s32) asm("Tz__MenuCursor__SetPri");
void* Tz__Select__Alloc(s32) asm("Tz__Select__Alloc");
void select_init_with_tables(void*, s32, s32) asm("select_init_with_tables");
u8* menu_alloc_caller(s32) asm("menu_alloc_caller");
void YI__IMAGE_FREEZE__IMAGE_FREEZE(u8*) asm("YI__IMAGE_FREEZE__IMAGE_FREEZE");
void YI__LAYOUT__LAYOUT(u8*) asm("YI__LAYOUT__LAYOUT");
void func_00239700(u8*) asm("func_00239700");
void func_0031a838(u8*) asm("func_0031a838");
void* LoadDataGetSystem(void) asm("func_00103570");
void* LoadDataAlloc(u32, void*) asm("func_001063c0");
Mm* getMenuMode(void) asm("func_00103eb0");
void TASK_MANAGER__create_thread(u32, s32, s32, void (*)(void), s32) asm("TASK_MANAGER__create_thread");
void func_0027f2f8(void) asm("_ZN2Tz9GumiPause11PauseThreadEP4TASK");
static inline void CtorC2(u8* q) {
    ((GpBase*)q)->vt = (u32)dk_obj2d_vtable;
    func_0031a838(q + 12);
    ((GpBase*)q)->vt = (u32)dk_sprite_vtable;
    func_00239700(q + 24);
    ((GpBase*)q)->vt = (u32)dk_sprite_message_vtable;
    ((DkSpriteMessage*)q)->text = 0;
}
static inline void CtorC(u8* q) {
    ((GpBase*)q)->vt = (u32)dk_obj2d_vtable;
    func_0031a838(q + 12);
    ((GpBase*)q)->vt = (u32)dk_sprite_vtable;
    func_00239700(q + 24);
    ((DkSpriteMessage*)q)->text = 0;
    ((GpBase*)q)->vt = (u32)dk_sprite_message_vtable;
}
static inline void CtorB1(u8* q) {
    ((GpBase*)q)->vt = (u32)dk_obj2d_vtable;
    func_0031a838(q + 12);
    ((GpBase*)q)->vt = (u32)dk_sprite_vtable;
    func_00239700(q + 24);
}
// Opens the Gummi Ship pause menu: loads its menu data, plays the open sound, sets the
// cursor priority and allocates the select list, layout and frozen screen image.
void func_0027ee48(void) asm("func_0027ee48");
void func_0027ee48(void) {
    s32 n = 0;
    Tz__CMData__FreeDataIdx(5);
    Tz__CmComm__DataLoad(5);
    SetModeMax(2, 3);
    PlaySE(11, 1);
    Tz__MenuCursor__SetPri(30026, -1);
    void* s = Tz__Select__Alloc(56);
    select_init_with_tables(s, 9, 0);
    gumi_game_over_sel = s;
    u8* o = menu_alloc_caller(160);
    ((GpBase*)o)->field_c = 0;
    *(u32*)o = (u32)tz_layout_vtable;
    YI__IMAGE_FREEZE__IMAGE_FREEZE(o + 24);
    YI__LAYOUT__LAYOUT(o + 48);
    u8* vt = dk_sprite_vtable;
    gumi_game_over_layout = o;
    u8* q = (u8*)dk_obj2d_heap->heap->vt->alloc(dk_obj2d_heap->heap, 408, 0);
    ((GpBase*)q)->field_c = 0;
    *(u32*)q = (u32)vt;
    func_00239700(q + 24);
    D_0035f258 = q;
    for (s32 i = 0; i < 9; i++) {
        if (D_00374168[i] < 0) {
            if (i != 2) n++;
        }
    }
    u32* a = (u32*)dk_obj2d_heap->heap->vt->alloc(dk_obj2d_heap->heap, n * 872 + 4, 0);
    u8* arr = (u8*)(a + 1);
    *a = n * 2;
    u8* e = arr;
    for (s32 k = n * 2 - 1; k != -1; k--, e += 436) CtorC2(e);
    D_0035f25c = arr;
    gumi_pause_work = LoadDataAlloc(88, LoadDataGetSystem());
    u8* p = (u8*)LoadDataAlloc(1312, LoadDataGetSystem());
    YI__IMAGE_FREEZE__IMAGE_FREEZE(p);
    CtorC(p + 24);
    CtorC(p + 460);
    CtorB1(p + 896);
    gumi_pause_advice_work = p;
    D_0035f268 = -1;
    TASK_MANAGER__create_thread(getMenuMode()->b, 0, 2000, func_0027f2f8, 4096);
}
}  // namespace n0027ee48

// 0027f110 (was gap, written for the unit): exit of the menu whose init is 0x27ee48
namespace n0027f110 {
struct El;
typedef void (*ElFn)(El*);
struct El { ElFn* vt; u8 pad[432]; };
struct Hp;
struct HpVt { void* a; void (*free)(Hp*, void*); };
struct Hp { HpVt* vt; };
struct Sys { u8 pad[20]; Hp* heap; };
struct Ob;
typedef void (*ObFn)(Ob*);
struct Ob { ObFn* vt; };
extern u8* gumi_pause_advice_work asm("gumi_pause_advice_work");
extern void* gumi_pause_work asm("gumi_pause_work");
extern El* D_0035f25c asm("D_0035f25c");
extern Ob* D_0035f258 asm("D_0035f258");
extern void* gumi_game_over_sel asm("gumi_game_over_sel");
extern Ob* gumi_game_over_layout asm("gumi_game_over_layout");
extern s8 D_0035f268 asm("D_0035f268");
extern Sys* dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
void clear_global_call6(void) asm("clear_global_call6");
void dk__Sprite__dtor(u8*) asm("dk__Sprite__dtor");
void dk__Sprite__dtor_2(u8*) asm("dk__Sprite__dtor_2");
void func_00239870(u8*) asm("func_00239870");
void dk__Obj2D__dtor_base(u8*) asm("dk__Obj2D__dtor_base");
void YI__IMAGE_FREEZE__dtor(u8*) asm("YI__IMAGE_FREEZE__dtor");
void func_00106420(void*) asm("func_00106420");
void func_00288b00(void*) asm("func_00288b00");
void Tz__Select__Free(void*) asm("Tz__Select__Free");
void func_002427c0(void) asm("func_002427c0");
// Frees the Gummi Ship pause menu: destroys its sprites, sequences, frozen image and
// selector and frees its heap.
void func_0027f110(void) asm("func_0027f110");
void func_0027f110(void) {
    clear_global_call6();
    u8* p = gumi_pause_advice_work;
    if (p) {
        u8* b = p + 24;
        dk__Sprite__dtor(p + 896);
        dk__Sprite__dtor_2(p + 460);
        *(u8**)b = dk_sprite_vtable;
        func_00239870(p + 48);
        dk__Obj2D__dtor_base(b);
        YI__IMAGE_FREEZE__dtor(p);
        func_00106420(p);
        gumi_pause_advice_work = 0;
    }
    if (gumi_pause_work) { func_00106420(gumi_pause_work); gumi_pause_work = 0; }
    if (D_0035f25c) {
        El* e = D_0035f25c + ((s32*)D_0035f25c)[-1];
        for (;;) {
            if (D_0035f25c == e) break;
            --e;
            e->vt[3](e);
        }
        dk_obj2d_heap->heap->vt->free(dk_obj2d_heap->heap, (u8*)D_0035f25c - 4);
        D_0035f25c = 0;
    }
    if (D_0035f258) { D_0035f258->vt[4](D_0035f258); D_0035f258 = 0; }
    void* s = gumi_game_over_sel;
    if (s) { func_00288b00(s); Tz__Select__Free(s); gumi_game_over_sel = 0; }
    if (gumi_game_over_layout) { gumi_game_over_layout->vt[4](gumi_game_over_layout); gumi_game_over_layout = 0; }
    s8 c = D_0035f268;
    if (c == 1 || c == 7 || c == 8) func_002427c0();
    D_0035f268 = -1;
}
}  // namespace n0027f110

// 0027f2b0 (was src/anon/batch_w26.cpp)
namespace n0027f2b0 {
// set_bit_in_array_b
bool dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
bool select_is_created(...) asm("_ZN2Tz6Select9isCreatedEz");
extern void* gumi_game_over_layout asm("gumi_game_over_layout");
extern void* D_0035f258 asm("D_0035f258");
extern void* gumi_game_over_sel asm("gumi_game_over_sel");
// Returns whether any part of the Gummi pause/game over screen still exists.
/*TARGET 0027f2b0*/
bool gumipause_is_exist(void) asm("gumipause_is_exist");
bool gumipause_is_exist(void) {
    bool r = dk_obj2d_is_registered(gumi_game_over_layout);
    if (!r) {
        r = dk_obj2d_is_registered(D_0035f258);
        if (!r) r = select_is_created(gumi_game_over_sel);
    }
    return r;
}
}  // namespace n0027f2b0

// 0027f2f8 (was src/tozawa/gumi_pause.cpp)
namespace Tz { // method 0027f2f8
void Tz__CmComm__DataLoadWait(u32, u32) asm("Tz__CmComm__DataLoadWait");
void func_00102448(u32, u32) asm("func_00102448");
void func_002806c8() asm("func_002806c8");
void YI__IMAGE_CACHE__Clear() asm("YI__IMAGE_CACHE__Clear");
extern "C" u32 Tz__GumiPause__Control() asm("Tz__GumiPause__Control");
void Tz__GumiPause__Draw() asm("Tz__GumiPause__Draw");
// Gummi Ship pause thread: waits for data, sets up the top page, then runs control and
// draw every frame until the menu exits.
/*TARGET 0027f2f8*/
void GumiPause::PauseThread(TASK* a0) {
    u32 s0 = (u32)a0;
    Tz__CmComm__DataLoadWait(5, s0);
    func_00102448(s0, 1);
    func_002806c8();
    SetupTop();
    while (true) {
        YI__IMAGE_CACHE__Clear();  // clear_64_entries_24
        if (Tz__GumiPause__Control() != 0) {
            break;
        }
        Tz__GumiPause__Draw();
        func_00102448(s0, 0);
    }
}
}  // Tz

// 0027f370 (was src/tozawa/gumi_pause.cpp)
namespace Tz { // method 0027f370
extern u32 gumi_game_over_layout asm("gumi_game_over_layout");
void Tz__MenuUtil__CreateLay(u32, u32, u32, u32, u32, s32, u32, u32, u32) asm("Tz__MenuUtil__CreateLay");
void Tz__Layout__SetImageCache(u32) asm("Tz__Layout__SetImageCache");
void Tz__GumiPause__GetAdviceInfo() asm("Tz__GumiPause__GetAdviceInfo");
void func_00287bd0(u32, u32) asm("func_00287bd0");
void gumi_game_over_build_menu() asm("gumi_game_over_build_menu");
// Sets up the Gummi Ship pause top page: creates its layout, caches its images and gets the advice text.
/*TARGET 0027f370*/
void GumiPause::SetupTop() {
    Tz__MenuUtil__CreateLay(gumi_game_over_layout, 30002, 0, 0, 0, -1, 0, 0, 0);
    Tz__Layout__SetImageCache(gumi_game_over_layout);
    Tz__GumiPause__GetAdviceInfo();
    func_00287bd0(0, 0);
    gumi_game_over_build_menu();
}
}  // Tz

// 0027f3d8 (was src/anon/batch_w89.cpp)
namespace n0027f3d8 {
struct FnHolder { u32 f0; void (*fn)(void); };
s32 func_00287bc0(void) asm("func_00287bc0");
s32 func_00287db0(void) asm("func_00287db0");
s32 gumipause_is_exist(void) asm("gumipause_is_exist");
s32 func_00253918(void) asm("func_00253918");
FnHolder* func_001040f8(void) asm("func_001040f8");
s32 func_00242a00(void) asm("func_00242a00");
void YI__VIBRATION__Enable(void) asm("YI__VIBRATION__Enable");
// set_global_word1
void YI__VIBRATION__Disable(void) asm("YI__VIBRATION__Disable");
// zero_global_d
void MENU__pauseExit(void) asm("MENU__pauseExit");
void Tz__GumiPause__CtrlTop(void) asm("Tz__GumiPause__CtrlTop");
void Tz__GumiPause__CtrlAdvice(void) asm("Tz__GumiPause__CtrlAdvice");
// Gummi Ship pause menu control: on exit request, once the menus are gone it restores
// vibration and leaves pause (returns 1); otherwise runs the top page or the advice
// page. Returns 0 while open.
/*TARGET 0027f3d8*/
s32 Tz__GumiPause__Control(void) asm("Tz__GumiPause__Control");
s32 Tz__GumiPause__Control(void) {
    if (func_00287db0()) {
        if (gumipause_is_exist()) return 0;
        if (func_00253918()) return 0;
        func_001040f8()->fn();
        if (func_00242a00()) YI__VIBRATION__Enable();
        else YI__VIBRATION__Disable();  // zero_global_d
        MENU__pauseExit();
        return 1;
    }
    s32 m = func_00287bc0();
    if (m != 0) {
        if (m == 1) Tz__GumiPause__CtrlAdvice();
    } else Tz__GumiPause__CtrlTop();
    return 0;
}
}  // namespace n0027f3d8

// 0027f4a8 (was src/anon/batch_w1612.cpp)
namespace n0027f4a8 {
struct Sub { u8 pad[184]; u32 flags; void set8() { flags |= 8; } };
struct Win { u8 pad[24]; Sub sub; };
struct E { u8 pad[408]; s32 f408; u8 pad2[20]; s32 f432; };
extern s32 gumi_game_over_layout asm("gumi_game_over_layout");
extern void* gumi_game_over_sel asm("gumi_game_over_sel");
extern Win* D_0035f258 asm("D_0035f258");
union UE { E* p; s32 i; };
extern UE D_0035f25c asm("D_0035f25c");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern u16 D_003740f8[2][9] asm("D_003740f8");
extern u16 D_00374130[] asm("D_00374130");
extern u16 D_00374158[][2] asm("D_00374158");
extern s8 D_00374168[] asm("D_00374168");
void func_0028d8c0(void*, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
void Tz__Select__SetItem(void*, s32, s32, s32, s32, s32, u16*, u16*) asm("Tz__Select__SetItem");
E* func_002891b8(void*, s32) asm("func_002891b8");
void func_00139620(void*) asm("func_00139620");
s32 func_0023aa18(void*) asm("func_0023aa18");
s32 func_0023aa38(void*) asm("func_0023aa38");
s32 func_0023aa98(void*) asm("func_0023aa98");
void func_0028d980(void*, s32, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d980");
void func_0028dcc0(void*, void*) asm("func_0028dcc0");
void func_00138c68(void*, s32, s32) asm("func_00138c68");
void func_001395f8(void*) asm("func_001395f8");
s32 YS__MESSAGE__Get(u16) asm("YS__MESSAGE__Get");
void func_0028af28(void*, s32) asm("func_0028af28");
s32 gumibattle_get_mode_latched(void) asm("gumibattle_get_mode_latched");
void func_0028b1b0(void*, s32) asm("func_0028b1b0");
void Tz__GumiPause__UpdateSubSelector(void) asm("Tz__GumiPause__UpdateSubSelector");
void Tz__Select__SetCurrent(void*, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void func_00287bd0(s32, s32) asm("func_00287bd0");
/*TARGET 0027f4a8*/
// Builds the menu window and its 9 rows, then the per-row sub-items.
void gumi_game_over_build_menu(void) asm("gumi_game_over_build_menu");
// Builds the menu window and its 9 rows, then the per-row sub-items.
void gumi_game_over_build_menu(void) {
    u16 a[2][4];
    s32 i, j;
    func_0028d8c0(D_0035f258, 30003, 1, 0, gumi_game_over_layout, 1, -1, 0);
    D_0035f258->sub.set8();
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 2; j++) {
            for (s32 m = 0; m < 4; m++) a[j][m] = D_003740f8[j][i];
        }
        Tz__Select__SetItem(gumi_game_over_sel, i, 1, 0, gumi_game_over_layout, D_00374130[i], a[0], a[1]);
        func_00139620(func_002891b8(gumi_game_over_sel, i));
        func_002891b8(gumi_game_over_sel, i)->f432 = 2;
    }
    s32 n = tz_menu_priority + 1;
    s32 c = 0;
    for (i = 0; i < 9; i++) {
        if (D_00374168[i] >= 0) continue;
        if (i == 2) continue;
        s32 x = func_0023aa18((u8*)func_002891b8(gumi_game_over_sel, i) + 24);
        s32 y = func_0023aa38((u8*)func_002891b8(gumi_game_over_sel, i) + 24);
        s32 h = func_0023aa98((u8*)func_002891b8(gumi_game_over_sel, i) + 24);
        s32 off = c * 436;
        for (j = 0; j < 2; j++) {
            E* e;
            func_0028d980((E*)((u8*)D_0035f25c.p + off), n, 1, 0, gumi_game_over_layout, 27, -1, -1, 0);
            func_0028dcc0((E*)((u8*)D_0035f25c.p + off), func_002891b8(gumi_game_over_sel, i));
            func_00139620((E*)((u8*)D_0035f25c.p + off));
            func_00138c68((E*)((u8*)D_0035f25c.p + off), x, y);
            x += h;
            func_001395f8((E*)((u8*)D_0035f25c.p + off));
            e = (E*)((u8*)D_0035f25c.p + off);
            e->f408 = YS__MESSAGE__Get(D_00374158[c / 2][j]);
            ((E*)((u8*)D_0035f25c.p + off))->f432 = 2;
            c++;
            off += 436;
        }
    }
    func_0028af28(gumi_game_over_sel, 32);
    if (gumibattle_get_mode_latched() != 3) func_0028b1b0(gumi_game_over_sel, 64);
    Tz__GumiPause__UpdateSubSelector();
    Tz__Select__SetCurrent(gumi_game_over_sel, 0, 1, 0, -1);
    func_00287bd0(0, 0);
}
}  // namespace n0027f4a8

// 0027f7f0 (was src/anon/batch_w1577.cpp)
namespace n0027f7f0 {
struct PauseParam1577 { bool b0; bool b1; bool b2; u8 b3; };
extern s32 gumi_game_over_sel asm("gumi_game_over_sel");
extern s8 D_0035f268 asm("D_0035f268");
extern u8 D_00374168[] asm("D_00374168");
s32 select_update_input(s32) asm("select_update_input");
s32 func_00289310(s32) asm("func_00289310");
void func_002806f0(void) asm("func_002806f0");
s32 Tz__MenuBase__PadSE(s32, s32, s32, void (*)(void), s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
PauseParam1577* func_001040f8(void) asm("func_001040f8");
void func_00287da0(void) asm("func_00287da0");
s32 func_0028b040(s32) asm("func_0028b040");
void Tz__GumiPause__UpdateSubSelector(void) asm("Tz__GumiPause__UpdateSubSelector");
bool func_00242a00(void) asm("func_00242a00");
void Tz__Config__SetVibration(u8) asm("Tz__Config__SetVibration");
void Tz__GumiPause__SetupAdvice(void) asm("Tz__GumiPause__SetupAdvice");
void func_00287bd0(s32, s32) asm("func_00287bd0");
// Control step of the Gummi Ship pause menu's top page: moves the cursor, toggles
// vibration and opens the chosen entry.
/*TARGET 0027f7f0*/
void Tz__GumiPause__CtrlTop(void) asm("Tz__GumiPause__CtrlTop");
void Tz__GumiPause__CtrlTop(void) {
    s32 r = select_update_input(gumi_game_over_sel);
    if (func_00242848(Tz__MenuBase__PadSE(r, func_00289310(gumi_game_over_sel), 1, func_002806f0, 1))) return;
    switch (r) {
    case -4:
    case -2:
        func_001040f8()->b3 = 0;
        func_00287da0();
        return;
    case -13:
    case -12:
        switch (func_0028b040(gumi_game_over_sel)) {
        case 3: { PauseParam1577* p = func_001040f8(); p->b0 = !p->b0; break; }
        case 6: { PauseParam1577* p = func_001040f8(); p->b2 = !p->b2; break; }
        case 5: { PauseParam1577* p = func_001040f8(); p->b1 = !p->b1; break; }
        case 4: Tz__Config__SetVibration(!func_00242a00()); break;
        }
        Tz__GumiPause__UpdateSubSelector();
        return;
    case -1:
        break;
    default:
        if (r == 2) {
            Tz__GumiPause__SetupAdvice();
            func_00287bd0(1, 0);
            return;
        }
        func_001040f8()->b3 = D_00374168[r];
        D_0035f268 = r;
        func_00287da0();
        break;
    }
}
}  // namespace n0027f7f0

// 0027f9b0 (was src/anon/batch_w9.cpp)
namespace n0027f9b0 {
void Tz__GumiPause__CreateAdvice(void) asm("Tz__GumiPause__CreateAdvice");
void func_002800d0(void) asm("func_002800d0");
void func_00287cc0(u32) asm("func_00287cc0");
/*TARGET 0027f9b0*/
// 0x002631b0: definition moved into src/anon/unit_0025f6b8.cpp

void Tz__GumiPause__SetupAdvice(void) asm("Tz__GumiPause__SetupAdvice");
// 0x002631b0: definition moved into src/anon/unit_0025f6b8.cpp

void Tz__GumiPause__SetupAdvice(void) {
    Tz__GumiPause__CreateAdvice();
    func_002800d0();
    func_00287cc0(0);
}
}  // namespace n0027f9b0

// 0027f9d8 (was src/anon/batch_w115.cpp)
namespace n0027f9d8 {
struct Pad { u8 p0[8]; u64 trig; u8 p16[8]; u64 rep; };
struct Cur { u8 p0[4]; s8 count; s8 sel; };
extern Cur* gumi_pause_work asm("gumi_pause_work");
Pad* func_00167f18(s32) asm("func_00167f18");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 Tz__GumiPause__isExistAdvice(void) asm("Tz__GumiPause__isExistAdvice");
void Tz__GumiPause__LeaveAdvice(void) asm("Tz__GumiPause__LeaveAdvice");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_00280458(void) asm("func_00280458");
void Tz__GumiPause__UpdateAdviceGra(void) asm("Tz__GumiPause__UpdateAdviceGra");
s32 gumipause_is_advice_loop(void) asm("gumipause_is_advice_loop");
void gumipause_set_advice_loop(void) asm("gumipause_set_advice_loop");
void func_00287cc0(s32) asm("func_00287cc0");
void func_00242618(s32, s32) asm("func_00242618");
void Tz__GumiPause__FadeOutAdvice(void) asm("Tz__GumiPause__FadeOutAdvice");
void func_002800d0(void) asm("func_002800d0");
// Control loop of the advice page in the Gummi Ship pause menu: changes the advice
// picture, loops pages and leaves on cancel.
/*TARGET 0027f9d8*/
void Tz__GumiPause__CtrlAdvice(void) asm("Tz__GumiPause__CtrlAdvice");
void Tz__GumiPause__CtrlAdvice(void) {
    Pad* pad = func_00167f18(0);
    s32 st = func_00287cd0();
    if (st == 2) {
        if (Tz__GumiPause__isExistAdvice()) {
            if (pad->trig & 0xf8) Tz__GumiPause__LeaveAdvice();
            return;
        }
        func_00287bd0(0, 0);
        return;
    }
    func_00280458();
    Tz__GumiPause__UpdateAdviceGra();
    if (st == 0) {
        if (pad->rep & 0xf8) {
            if (!gumipause_is_advice_loop()) gumipause_set_advice_loop();
        }
        if (gumipause_is_advice_loop()) func_00287cc0(1);
    }
    u64 b = pad->trig;
    s32 d;
    if (b & 0x10) d = -5;
    else if (b & 0x20) d = 5;
    else if (b & 0x40) d = -1;
    else if (b & 0x80) d = 1;
    else {
        if (!(b & 8)) return;
        func_00242618(9, 1);
        Tz__GumiPause__FadeOutAdvice();
        func_00287cc0(2);
        return;
    }
    if (d) func_00242618(7, 1);
    s32 cur = gumi_pause_work->sel;
    s32 n = cur + d;
    if (n < 0) {
        if (cur != 0) cur = 0;
        else cur = gumi_pause_work->count - 1;
    } else if (n >= gumi_pause_work->count) {
        s32 last = gumi_pause_work->count - 1;
        cur = cur < last ? last : 0;
    } else {
        cur = n;
    }
    gumi_pause_work->sel = cur;
    func_002800d0();
}
}  // namespace n0027f9d8

// 0027fba0 (was src/anon/batch_w3785.cpp)
namespace n0027fba0 {
struct VObj { void (**vt)(VObj*); };
s32 func_00287db0(void) asm("func_00287db0");
s32 dk_obj2d_is_registered(VObj*) asm("dk_obj2d_is_registered");
s32 func_0028acc8(u32) asm("func_0028acc8");
void func_0028abe0(u32) asm("func_0028abe0");
s32 func_00289310(u32) asm("func_00289310");
void func_002890e0(u32, s32, s32, s32, s32) asm("func_002890e0");
u32 func_002891e8(u32) asm("func_002891e8");
void Tz__Select__SetSeqNum(u32, u32, s32, s32, s32, s32, s32) asm("Tz__Select__SetSeqNum");
void func_0027fcc0(void) asm("func_0027fcc0");
extern VObj* gumi_game_over_layout asm("gumi_game_over_layout");
extern VObj* D_0035f258 asm("D_0035f258");
extern u32 gumi_game_over_sel asm("gumi_game_over_sel");
// Gummi Ship game over / pause draw: when the menu is active draws the layout, the extra
// sprite and the selection; then if a choice was confirmed updates the selection
// animation and handles the choice.
/*TARGET 0027fba0*/
void Tz__GumiPause__Draw(void) asm("Tz__GumiPause__Draw");
void Tz__GumiPause__Draw(void) {
    if (func_00287db0()) {
        /* empty barrier: keeps reorg from filling the beqz slot from the if body (orig: beqzl stealing lui s1) */
        asm volatile("");
        if (dk_obj2d_is_registered(gumi_game_over_layout)) gumi_game_over_layout->vt[5](gumi_game_over_layout);
        if (dk_obj2d_is_registered(D_0035f258)) D_0035f258->vt[5](D_0035f258);
        if (func_0028acc8(gumi_game_over_sel)) func_0028abe0(gumi_game_over_sel);
        s32 i = 0; s32 c;
        do {
            i++;
            c = i < 9;
             /* hand-written delay nops */



        } while (c);
    }
    if (!func_00289310(gumi_game_over_sel)) return;
    u32 r = func_002891e8(gumi_game_over_sel);
    func_002890e0(gumi_game_over_sel, 1, 2, 0, -1);
    Tz__Select__SetSeqNum(gumi_game_over_sel, r, 1, 1, 2, 0, -1);
    func_0027fcc0();
}
}  // namespace n0027fba0

// 0027fcc0 (was src/tozawa/cmenu_config.cpp)
namespace Tz { // method 0027fcc0
extern u32 gumi_game_over_sel asm("gumi_game_over_sel");
u32 func_0028af88(...) asm("func_0028af88");
u32 func_0028b040(...) asm("func_0028b040");
void func_0028af18(...) asm("func_0028af18");
extern u8 D_00374168 asm("D_00374168");
// Gummi game over select: hides the left/right arrows (bits 0xc) for the current option
// unless it has a value or is option 2.
/*TARGET 0027fcc0*/
void CmConfig::DrawUpdate(Select*, s32, s32) {
    u32 s1 = func_0028af88(gumi_game_over_sel);
    u32 i = func_0028b040(gumi_game_over_sel);
    s8 v = *((s8*)&D_00374168 + i);
    s32 m = -13;
    if (v >= 0) {
        goto clear_bits;
    }
    if (i == 2) {
        goto clear_bits;
    }
    s1 |= 0xcu;
    goto apply;
clear_bits:
    s1 &= (u32)m;
apply:
    func_0028af18(gumi_game_over_sel, s1);
}
}  // Tz

// 0027fd38 (was src/anon/batch_w1905.cpp)
namespace n0027fd38 {
struct S8 { s8 a, b, c; };
S8* func_001040f8(void) asm("func_001040f8");
s32 gumibattle_get_mode_latched(void) asm("gumibattle_get_mode_latched");
void func_00138c10(s32, s32) asm("func_00138c10");
s32 func_00242a00(void) asm("func_00242a00");
extern s32 D_0035f25c asm("D_0035f25c");
extern s32 D_003740f0 asm("D_003740f0");
extern s32 D_003740f4 asm("D_003740f4");
extern s8 D_00374168[] asm("D_00374168");
// Updates the sub selector of the Gummi Ship pause menu (the option values such as
// vibration).
/*TARGET 0027fd38*/
void Tz__GumiPause__UpdateSubSelector(void) asm("Tz__GumiPause__UpdateSubSelector");
void Tz__GumiPause__UpdateSubSelector(void) {
    s32 i, n = 0; s32 k2 = 2, k3 = 3, k4 = 4;
    for (i = 0; i < 9; i++) {
        s32 f;
        if (D_00374168[i] >= 0) continue;
        if (i == k2) continue;
        f = 0;
        if (i == k4) goto c4;
        if (i >= 5) goto ge5;
        if (i == k3) goto c3;
        goto join;
    join:
        if (gumibattle_get_mode_latched() != 3 && i == 6) {
            func_00138c10(D_0035f25c + n*0x368, 0x1b);
            func_00138c10(D_0035f25c + n*0x368 + 0x1b4, 0x1b);
        } else {
            func_00138c10(D_0035f25c + n*0x368, f == 0 ? D_003740f0 : D_003740f4);
            func_00138c10(D_0035f25c + n*0x368 + 0x1b4, f ? D_003740f0 : D_003740f4);
        }
        n++;
        continue;
    c3: f = func_001040f8()->a; goto join;
    ge5:
        if (i == 5) goto c5;
        if (i != 6) goto join;
        f = func_001040f8()->c; goto join;
    c5: f = func_001040f8()->b; goto join;
    c4: f = func_00242a00() == 0; goto join;
    }
}
}  // namespace n0027fd38

// 0027ff00 (was src/anon/batch_w109.cpp)
namespace n0027ff00 {
// ---- f12.cpp
struct List27ff00 {
    u8 pad[4];
    u8 count;
    u8 b5;
    s8 b6;
    s8 b7;
    s8 ids[40];
    s8 keys[40];
};
struct Ent27ff00 {
    s32 id;
    s32 flag;
    u8 pad[12];
    s32 key;
};
extern List27ff00* gumi_pause_work asm("gumi_pause_work");
void memset(void*, s32, s32) asm("memset");
s32 gumi_advice_count(void) asm("gumi_advice_count");
Ent27ff00* entry_ptr(s32) asm("entry_ptr");
s32 bitmask_test(s32) asm("bitmask_test");
// Collects the advice entries for the Gummi Ship pause menu (hints the player has
// unlocked) into the work list.
/*TARGET 0027ff00*/
void Tz__GumiPause__GetAdviceInfo(void) asm("Tz__GumiPause__GetAdviceInfo");
void Tz__GumiPause__GetAdviceInfo(void) {
    s32 n = 0;
    s32 i, j;
    memset(gumi_pause_work, 0, 88);
    gumi_pause_work->b6 = -1;
    gumi_pause_work->b7 = -1;
    gumi_pause_work->b5 = 0;
    s32 cnt = gumi_advice_count();
    for (i = 0; i < cnt; i++) {
        Ent27ff00* e = entry_ptr(i);
        if (e->flag != 0 && !bitmask_test(e->id)) continue;
        for (j = 0; j < n; j++) {
            if (gumi_pause_work->keys[j] == e->key) break;
        }
        if (j < n) continue;
        gumi_pause_work->ids[n] = e->id;
        gumi_pause_work->keys[n] = e->key;
        n++;
    }
    gumi_pause_work->count = n;
    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n; j++) {
            if (gumi_pause_work->keys[i] > gumi_pause_work->keys[j]) {
                s8 t = gumi_pause_work->ids[i];
                gumi_pause_work->ids[i] = gumi_pause_work->ids[j];
                gumi_pause_work->ids[j] = t;
                t = gumi_pause_work->keys[i];
                gumi_pause_work->keys[i] = gumi_pause_work->keys[j];
                gumi_pause_work->keys[j] = t;
            }
        }
    }
}
}  // namespace n0027ff00

// 002800d0 (was src/tozawa/gumi_pause.cpp)
namespace Tz { // method 002800d0
extern u32 gumi_pause_advice_work asm("gumi_pause_advice_work");
extern u32 gumi_pause_work asm("gumi_pause_work");
extern u32 str_02d_gumi_pause asm("str_02d_gumi_pause");
u32 YS__MESSAGE__Get(u32) asm("YS__MESSAGE__Get");
u32 func_00192c40(u32, u32) asm("func_00192c40");
void YS__MESSAGE__Sprintf(u32, u32, s32) asm("YS__MESSAGE__Sprintf");
void gumipause_fade_out_advice_gra() asm("gumipause_fade_out_advice_gra");
// Gummi pause advice update: builds the advice text with the selected value and fades
// out the advice picture.
/*TARGET 002800d0*/
void GumiPause::UpdateAdvice() {
    u32 s0 = gumi_pause_advice_work;
    u32 r = YS__MESSAGE__Get(18694);
    s0 += 1304;
    s0 += func_00192c40(r, s0);

    u8* p = (u8*)gumi_pause_work;
    s8 o = ((GpWork*)p)->sel;
    s32 val = (s32)((GpWork*)p)->keys[o];
    YS__MESSAGE__Sprintf(s0, (u32)&str_02d_gumi_pause, val);

    p = (u8*)gumi_pause_work;
    p[6] = p[5];
    gumipause_fade_out_advice_gra();
}
}  // Tz

// 00280148 (was src/anon/batch_w82.cpp)
namespace n00280148 {
extern u32 gumi_pause_advice_work asm("gumi_pause_advice_work");
extern u32 gumi_game_over_layout asm("gumi_game_over_layout");
void func_0028d980(u8*, s32, s32, s32, u32, s32, s32, s32, s32) asm("func_0028d980");
void func_00139620(u8*) asm("func_00139620");
void func_001395f8(u8*) asm("func_001395f8");
u32 YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
void wt82(u8*, u32, u32) asm("_Z6memsetjjjj");
/*TARGET 00280148*/
// 0x0026a178: definition moved into src/anon/unit_00269a60.cpp

void Tz__GumiPause__CreateAdvice(void) asm("Tz__GumiPause__CreateAdvice");
// 0x0026a178: definition moved into src/anon/unit_00269a60.cpp

void Tz__GumiPause__CreateAdvice(void)
{
    u8* p = (u8*)gumi_pause_advice_work + 24;
    func_0028d980(p, 30045, 0, 0, gumi_game_over_layout, 7, 8, -1, 0);
    func_00139620(p);
    func_001395f8(p);
    ((DkSpriteMessage*)p)->align_type = 2;
    ((DkSpriteMessage*)p)->text = YS__MESSAGE__Get(18691);
    p = (u8*)gumi_pause_advice_work + 460;
    func_0028d980(p, 30046, 0, 0, gumi_game_over_layout, 10, 11, -1, 0);
    wt82((u8*)gumi_pause_advice_work + 1304, 0, 8);
    func_00139620(p);
    func_001395f8(p);
    ((DkSpriteMessage*)p)->align_type = 2;
    ((DkSpriteMessage*)p)->text = gumi_pause_advice_work + 1304;
}
}  // namespace n00280148

// 00280240 (was src/anon/batch_w24.cpp)
namespace n00280240 {
void func_0028dac8(u8*, s32) asm("func_0028dac8");
extern u8* gumi_pause_advice_work asm("gumi_pause_advice_work");
// Fades out the three parts of the Gummi Ship pause advice window.
/*TARGET 00280240*/
void Tz__GumiPause__FadeOutAdvice(void) asm("Tz__GumiPause__FadeOutAdvice");
void Tz__GumiPause__FadeOutAdvice(void) {
    func_0028dac8(gumi_pause_advice_work + 24, 9);
    func_0028dac8(gumi_pause_advice_work + 460, 12);
    func_0028dac8(gumi_pause_advice_work + 896, 3);
}
}  // namespace n00280240

// 00280290 (was src/anon/auto80_199_queue.cpp)
namespace n00280290 {
// Gummi pause menu: returns true while any of the three advice windows is shown.
/*TARGET 00280290*/
u32 Tz__GumiPause__isExistAdvice(void) asm("_Z28Tz__GumiPause__isExistAdvicev");
u32 Tz__GumiPause__isExistAdvice(void) {
    u32 v = dk_obj2d_is_registered(gumi_pause_advice_work + 24);
    if (v == 0) {
        v = dk_obj2d_is_registered(gumi_pause_advice_work + 460);
        if (v == 0) {
            v = dk_obj2d_is_registered(gumi_pause_advice_work + 896);
        }
    }
    return v;
}
}  // namespace n00280290

// 002802e8 (was src/anon/auto80_199_queue.cpp)
namespace n002802e8 {
// Removes the Gummi pause advice text and picture sprites if shown.
/*TARGET 002802e8*/
void Tz__GumiPause__LeaveAdvice(void) asm("_Z26Tz__GumiPause__LeaveAdvicev");
void Tz__GumiPause__LeaveAdvice(void) {
    if (dk_obj2d_is_registered(gumi_pause_advice_work + 24) != 0) {
        func_00139510(gumi_pause_advice_work + 24);
    }

    if (dk_obj2d_is_registered(gumi_pause_advice_work + 460) != 0) {
        func_00139510(gumi_pause_advice_work + 460);
    }

    if (dk_obj2d_is_registered(gumi_pause_advice_work + 896) != 0) {
        func_00139510(gumi_pause_advice_work + 896);
    }
}
}  // namespace n002802e8

// 00280368 (was src/anon/auto80_199_queue.cpp)
namespace n00280368 {
// Returns 1 if one of the Gummi advice text sprites has reached its loop animation, else
// 0.
/*TARGET 00280368*/
u32 gumipause_is_advice_loop(void) asm("_Z24gumipause_is_advice_loopv");
u32 gumipause_is_advice_loop(void) {
    u32 ok = 0;
    if (dk_obj2d_is_registered(gumi_pause_advice_work + 24) != 0) {
        ok = (((GpAdvice*)gumi_pause_advice_work)->text[0].sprite.anim == 8);
    }

    if (ok == 0) {
        if (dk_obj2d_is_registered(gumi_pause_advice_work + 460) != 0) {
            ok = (((GpAdvice*)gumi_pause_advice_work)->text[1].sprite.anim == 11);
        }
    }
    return ok;
}
}  // namespace n00280368

// 002803e0 (was src/anon/batch_w21.cpp)
namespace n002803e0 {
void func_0028da70(void*, s32) asm("func_0028da70");
extern u8* gumi_pause_advice_work asm("gumi_pause_advice_work");
/*TARGET 002803e0*/
// 0x00263a58: definition moved into src/anon/unit_002632d0.cpp

void gumipause_set_advice_loop(void) asm("gumipause_set_advice_loop");
// 0x00263a58: definition moved into src/anon/unit_002632d0.cpp

void gumipause_set_advice_loop(void) {
    func_0028da70(gumi_pause_advice_work + 24, 8);
    func_0028da70(gumi_pause_advice_work + 460, 11);
}
}  // namespace n002803e0

// 00280420 (was src/anon/tiny_wrappers_more80_reloc.cpp)
namespace n00280420 {
u32 sprintf(u32, u32, u32, u32) asm("_Z7sprintfjjjj");
extern u8 region_data_language asm("region_data_language");
extern u8 gumi_pause_work asm("gumi_pause_work");
extern u8 str_gumibattle_advice_imz_fmt asm("str_gumibattle_advice_imz_fmt");
/*TARGET 00280420*/
u32 format_gumi_advice_path(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23format_gumi_advice_pathjjjj");
u32 format_gumi_advice_path(u32 a0, u32 a1, u32 a2, u32 a3) {
    return sprintf(a0, (u32)&str_gumibattle_advice_imz_fmt, ((u32)(*(u32*)((u32)((u32)&region_data_language)))), ((u32)(*(s8*)((u32)(((u32)(((u32)(*(u32*)((u32)((u32)&gumi_pause_work))))) + (u32)(a1))) + 8u))));
}
}  // namespace n00280420

// 00280458 (was src/tozawa/gumi_pause.cpp)
namespace Tz { // method 00280458
extern u32 gumi_pause_work asm("gumi_pause_work");
u32 func_00253918() asm("func_00253918");
u32 gumipause_is_exist_advice_gra() asm("gumipause_is_exist_advice_gra");
void clear_global_call6() asm("clear_global_call6");
void format_gumi_advice_path(void*, s32) asm("format_gumi_advice_path");
void Tz__CMData__BackRead(u32, void*) asm("Tz__CMData__BackRead");
// Checks for pending load requests of the Gummi Ship pause menu: when an advice image is
// needed and not loaded yet, builds its path and starts reading it.
/*TARGET 00280458*/
void GumiPause::ChkLoadRequest() {
    u8 buf[64];
    if (func_00253918() != 0) {
        return;
    }

    u8* p = (u8*)gumi_pause_work;
    if ((s8)p[6] < 0) {
        return;
    }
    if ((s8)p[7] >= 0) {
        return;
    }

    if (gumipause_is_exist_advice_gra() != 0) {
        return;
    }

    clear_global_call6();
    u8* p1 = (u8*)gumi_pause_work;
    format_gumi_advice_path(buf, (s32)(s8)p1[6]);
    Tz__CMData__BackRead(6, buf);

    u8* p2 = (u8*)gumi_pause_work;
    u8 b = p2[6];
    p2[7] = b;
    u8* p3 = (u8*)gumi_pause_work;
    p3[6] = 0xff;
}
}  // Tz

// 002804f0 (was src/anon/tiny_auto80_queue.cpp)
namespace n002804f0 {
extern u32 gumi_pause_work asm("gumi_pause_work");
void cmdata_release_slot(u32 a0) asm("_Z19cmdata_release_slotj");
// Releases the Gummi pause menu data slot if it is in use.
/*TARGET 002804f0*/
void clear_global_call6() asm("_Z18clear_global_call6v");
void clear_global_call6() {
    u32 p = *(u32*)(u32)&gumi_pause_work;
    if (*(u32*)p == 0u) {
        return;
    }
    *(u32*)p = 0u;
    cmdata_release_slot(6u);
}
}  // namespace n002804f0

// 00280528 (was src/anon/batch_w67.cpp)
namespace n00280528 {
s32 func_00103570(void) asm("func_00103570");
// 002e3540
// 002e3540: moved to src/anon/unit_002e2f08.cpp

s32 func_00253918(void) asm("func_00253918");
s32 func_002537c8(s32) asm("func_002537c8");
void YI__IMAGE_FREEZE__free_images(u32) asm("YI__IMAGE_FREEZE__free_images");
void func_00236a58(u32, s32, s32) asm("func_00236a58");
void Tz__GumiPause__CreateAdviceGra(void) asm("Tz__GumiPause__CreateAdviceGra");
struct State280 { s32 v; s8 pad[2]; s8 b6; s8 b7; };
union StatePtr { State280* p; u8 c; };
extern StatePtr gumi_pause_work asm("gumi_pause_work");
extern u32 gumi_pause_advice_work asm("gumi_pause_advice_work");
/*TARGET 00280528*/
// 00280528
void Tz__GumiPause__UpdateAdviceGra(void) asm("Tz__GumiPause__UpdateAdviceGra");
// 00280528
void Tz__GumiPause__UpdateAdviceGra(void)
{
    if (func_00253918()) return;
    if (gumi_pause_work.p->b7 < 0) return;
    gumi_pause_work.p->b7 = -1;
    gumi_pause_work.p->v = func_002537c8(6);
    if (gumi_pause_work.p->b6 >= 0) return;
    YI__IMAGE_FREEZE__free_images(gumi_pause_advice_work);
    func_00236a58(gumi_pause_advice_work, gumi_pause_work.p->v, func_00103570());
    Tz__GumiPause__CreateAdviceGra();
}
}  // namespace n00280528

// 002805d0 (was src/anon/batch_wcx.cpp)
namespace n002805d0 {
extern u8* gumi_pause_advice_work asm("gumi_pause_advice_work");
extern u32 gumi_game_over_layout asm("gumi_game_over_layout");
void gumipause_is_exist_advice_gra(void) asm("gumipause_is_exist_advice_gra");
u32 func_0023f1b0(u32) asm("func_0023f1b0");
u32 func_0023c4b8(u32, s32) asm("func_0023c4b8");
u32 func_00236ca8(u8*, s32) asm("func_00236ca8");
void dk__Sprite__create(u8*, s32, u32, u32, s32, s32) asm("dk__Sprite__create");
// Creates the advice picture sprite on the Gummi game over screen.
/*TARGET 002805d0*/
void Tz__GumiPause__CreateAdviceGra(void) asm("Tz__GumiPause__CreateAdviceGra");
void Tz__GumiPause__CreateAdviceGra(void)
{
    gumipause_is_exist_advice_gra();
    u8* s0 = gumi_pause_advice_work;
    u8* sprite = s0 + 896;
    s0 += 920;
    u32 x = func_0023c4b8(func_0023f1b0(gumi_game_over_layout), 0);
    u32 y = func_00236ca8(gumi_pause_advice_work, 0);
    dk__Sprite__create(sprite, 30047, x, y, 1, 0);
    ((DkSprite*)sprite)->sq_num = 2;
    ((DkSprite*)sprite)->field_195 = 1;
    ((YiSequence*)s0)->flags.w |= 8;
}
}  // namespace n002805d0

// 00280678 (was src/anon/tiny_wrappers_imp.cpp)
namespace n00280678 {
u32 func_0028dac8(u32, u32, u32, u32) asm("_Z13func_0028dac8jjjj");
/*TARGET 00280678*/
u32 gumipause_fade_out_advice_gra(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z29gumipause_fade_out_advice_grajjjj");
extern u32 gumi_pause_advice_work asm("gumi_pause_advice_work");
u32 gumipause_fade_out_advice_gra(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r15 = 0u;
    r5 = (u32)((s32)0u + (3));
    r4 = gumi_pause_advice_work;
    r4 = (u32)((s32)r4 + (896));
    return func_0028dac8(r4, r5, r6, r7);
}
}  // namespace n00280678

// 002806a0 (was src/anon/batch_w3.cpp)
namespace n002806a0 {
// 0x00265780: definition moved into src/anon/unit_00265580.cpp

extern u32 gumi_pause_advice_work asm("gumi_pause_advice_work");
u8 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
/*TARGET 002806a0*/
u32 gumipause_is_exist_advice_gra() asm("gumipause_is_exist_advice_gra");
u32 gumipause_is_exist_advice_gra() { return dk_obj2d_is_registered(gumi_pause_advice_work + 896); }
}  // namespace n002806a0

// 002806c8 (was src/anon/batch_w10.cpp)
namespace n002806c8 {
void* func_002537c8(s32) asm("func_002537c8");
void* func_0023fa08(void*, void*) asm("func_0023fa08");
extern u8 lead_data_layfile asm("lead_data_layfile");
void* CMData_GetPtr(s32) asm("_ZN2Tz6CMData6GetPtrEi");
/*TARGET 002806c8*/
void* CMData_GetPtr(s32) asm("_ZN2Tz6CMData6GetPtrEi");
void* CMData_GetPtr(s32) {
    return func_0023fa08(&lead_data_layfile, func_002537c8(5));
}
}  // namespace n002806c8

// 002806f0 (was gap, written for the unit)
namespace n002806f0 {
extern s8 D_00374168[] asm("D_00374168");
// Returns 1 when a Gummi Ship pause entry is enabled (negative index, entry 2, or a set table value).
s32 func_002806f0(s32 i) asm("func_002806f0");
s32 func_002806f0(s32 i) {
    if (i < 0) return 1;
    if (i == 2) return 1;
    return D_00374168[i] >= 0;
}
}  // namespace n002806f0

// 00280720 (was src/anon/batch_w3715_nsa.cpp)
namespace n00280720 {
typedef u8* (*AllocFn)(...);
struct Alloc { AllocFn* vt; };
void func_002427c0(void) asm("func_002427c0");
void Tz__CMData__FreeDataIdx(s32) asm("Tz__CMData__FreeDataIdx");
void Tz__CmComm__DataLoad(s32) asm("Tz__CmComm__DataLoad");
void func_00287b18(s32, s32) asm("func_00287b18");
void func_00242618(s32, s32) asm("func_00242618");
void Tz__MenuCursor__SetPri(s32, s32) asm("Tz__MenuCursor__SetPri");
u8* Tz__Select__Alloc(s32) asm("Tz__Select__Alloc");
void select_init_with_tables(u8*, s32, s32) asm("select_init_with_tables");
u8* menu_alloc_caller(u32) asm("menu_alloc_caller");
void func_0031a838(u8*) asm("func_0031a838");
void YI__IMAGE_FREEZE__IMAGE_FREEZE(u8*) asm("YI__IMAGE_FREEZE__IMAGE_FREEZE");
void YI__LAYOUT__LAYOUT(u8*) asm("YI__LAYOUT__LAYOUT");
void func_00239700(u8*) asm("func_00239700");
u8* func_00103eb0(void) asm("func_00103eb0");
void func_002809d8(u32) asm("func_002809d8");
void TASK_MANAGER__create_thread(u32, u32, u32, void (*)(u32), u32) asm("TASK_MANAGER__create_thread");
extern u8* dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_sprite_message_vtable[] asm("dk_sprite_message_vtable");
extern u8 tz_layout_vtable[] asm("tz_layout_vtable");
extern u8* gumi_game_over_layout asm("gumi_game_over_layout");
extern u8* gumi_game_over_sel asm("gumi_game_over_sel");
extern u8* D_0035f258 asm("D_0035f258");
extern u8* D_0035f25c asm("D_0035f25c");
/*TARGET 00280720*/
// Startup: builds the global managers (gumi_game_over_layout..5c) and starts a thread.
void Tz__GumiGameOver__Init(void) asm("Tz__GumiGameOver__Init");
// Startup: builds the global managers (gumi_game_over_layout..5c) and starts a thread.
void Tz__GumiGameOver__Init(void) {
    // Reference taken up front (before the calls): its store then issues ahead of the dk_obj2d_heap load.
    u8*& inst = gumi_game_over_layout;
    func_002427c0();
    Tz__CMData__FreeDataIdx(5);
    Tz__CmComm__DataLoad(5);
    func_00287b18(1, 3);
    func_00242618(11, 1);
    Tz__MenuCursor__SetPri(30026, -1);
    u8* p0 = Tz__Select__Alloc(56);
    select_init_with_tables(p0, 3, 0);
    gumi_game_over_sel = p0;
    u8* gpBase = menu_alloc_caller(160);
    ((GpBase*)gpBase)->vt = (u32)dk_obj2d_vtable;
    func_0031a838(gpBase + 12);
    ((GpBase*)gpBase)->vt = (u32)tz_layout_vtable;
    YI__IMAGE_FREEZE__IMAGE_FREEZE(gpBase + 24);
    YI__LAYOUT__LAYOUT(gpBase + 48);
    inst = gpBase;
    Alloc* al = *(Alloc**)(dk_obj2d_heap + 20);
    u8* p2 = al->vt[0](al, 408, 0);
    ((GpBase*)p2)->field_c = 0;
    ((GpBase*)p2)->vt = (u32)dk_sprite_vtable;
    func_00239700(p2 + 24);
    D_0035f258 = p2;
    Alloc* al2 = *(Alloc**)(dk_obj2d_heap + 20);
    u8* p3 = al2->vt[0](al2, 1312, 0);
    *(u32*)p3 = 3;
    u8* a = p3 + 4;
    u8* q = a;
    for (s32 i = 2; i != -1; i--, q += 436) {
        ((GpBase*)q)->vt = (u32)dk_obj2d_vtable;
        func_0031a838(q + 12);
        ((GpBase*)q)->vt = (u32)dk_sprite_vtable;
        func_00239700(q + 24);
        ((GpBase*)q)->vt = (u32)dk_sprite_message_vtable;
        ((DkSpriteMessage*)q)->text = 0;
    }
    D_0035f25c = a;
    TASK_MANAGER__create_thread(((n0027ee48::Mm*)func_00103eb0())->b, 0, 2000, func_002809d8, 4096);
}
}  // namespace n00280720

// 002808e8 (was gap, written for the unit)
namespace n002808e8 {
struct El;
typedef void (*ElFn)(El*);
struct El { ElFn* vt; u8 pad[432]; };
struct Hp;
struct HpVt { void* a; void (*free)(Hp*, void*); };
struct Hp { HpVt* vt; };
struct Sys { u8 pad[20]; Hp* heap; };
struct Ob;
typedef void (*ObFn)(Ob*);
struct Ob { ObFn* vt; };
extern El* D_0035f25c asm("D_0035f25c");
extern Ob* D_0035f258 asm("D_0035f258");
extern void* gumi_game_over_sel asm("gumi_game_over_sel");
extern Ob* gumi_game_over_layout asm("gumi_game_over_layout");
extern Sys* dk_obj2d_heap asm("dk_obj2d_heap");
void func_00288b00(void*) asm("func_00288b00");
void Tz__Select__Free(void*) asm("Tz__Select__Free");
// Frees the Gummi Ship game over menu: destroys the sprite array, the window, the select
// list, the layout and other objects.
void func_002808e8(void) asm("func_002808e8");
void func_002808e8(void) {
    if (D_0035f25c) {
        El* e = D_0035f25c + ((s32*)D_0035f25c)[-1];
        for (;;) {
            if (D_0035f25c == e) break;
            --e;
            e->vt[3](e);
        }
        dk_obj2d_heap->heap->vt->free(dk_obj2d_heap->heap, (u8*)D_0035f25c - 4);
        D_0035f25c = 0;
    }
    if (D_0035f258) { D_0035f258->vt[4](D_0035f258); D_0035f258 = 0; }
    void* s = gumi_game_over_sel;
    if (s) { func_00288b00(s); Tz__Select__Free(s); gumi_game_over_sel = 0; }
    if (gumi_game_over_layout) { gumi_game_over_layout->vt[4](gumi_game_over_layout); gumi_game_over_layout = 0; }
}
}  // namespace n002808e8

// 002809d8 (was src/anon/auto80_199_queue.cpp)
namespace n002809d8 {
// Runs the Gummi Ship game over menu in its own thread until it finishes.
/*TARGET 002809d8*/
void func_002809d8(u32 a0) asm("_Z13func_002809d8j");
void func_002809d8(u32 a0) {
    Tz__CmComm__DataLoadWait(5, a0);
    func_00102448(a0, 1);
    func_002806c8();
    Tz__GumiGameOver__Setup();
    while (true) {
        YI__IMAGE_CACHE__Clear();  // clear_64_entries_24
        if (Tz__GumiGameOver__Control() != 0) {
            break;
        }
        Tz__GumiGameOver__Draw();
        func_00102448(a0, 0);
    }
}
}  // namespace n002809d8

// 00280a50 (was src/anon/batch_w1910.cpp)
namespace n00280a50 {
extern s32 gumi_game_over_layout asm("gumi_game_over_layout");
extern s32 gumi_game_over_sel asm("gumi_game_over_sel");
extern s32 D_0035f258 asm("D_0035f258");
extern u16 D_00374120[2][3] asm("D_00374120");
extern u16 D_00374148[] asm("D_00374148");
extern u16 D_00374150[] asm("D_00374150");
void Tz__MenuUtil__CreateLay(s32, s32, s32, s32, s32, s32, s32, s32, s32) asm("Tz__MenuUtil__CreateLay");
void Tz__Layout__SetImageCache(s32) asm("Tz__Layout__SetImageCache");
void func_0028d8c0(s32, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
s32 func_00103550(void) asm("func_00103550");
void Tz__Select__SetItem(s32, s32, s32, s32, s32, s32, s16*, s16*) asm("Tz__Select__SetItem");
u8* func_002891b8(s32, s32) asm("func_002891b8");
void func_00139620(u8*) asm("func_00139620");
void func_0028af28(s32, s32) asm("func_0028af28");
void Tz__Select__SetCurrent(s32, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
static inline void setf8(u8* p) { ((YiSequence*)p)->flags.w |= 8; }
static inline void set432(u8* p, s32 v) { ((DkSpriteMessage*)p)->align_type = v; }
// Sets up the Gummi Ship game over screen: creates the layout and title, then the three
// options (text depends on a game mode) and selects the first.
/*TARGET 00280a50*/
void Tz__GumiGameOver__Setup(void) asm("Tz__GumiGameOver__Setup");
void Tz__GumiGameOver__Setup(void) {
    s16 arr[2][4];
    s32 i, j, k;
    Tz__MenuUtil__CreateLay(gumi_game_over_layout, 30002, 0, 0, 0, -1, 0, 0, 0);
    Tz__Layout__SetImageCache(gumi_game_over_layout);
    func_0028d8c0(D_0035f258, 30003, 1, 0, gumi_game_over_layout, 0, -1, 0);
    setf8((u8*)D_0035f258 + 24);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 2; j++)
            for (k = 0; k < 4; k++) arr[j][k] = D_00374120[j][i];
        u16* t = D_00374148;
        if (func_00103550() == 53) t = D_00374150;
        Tz__Select__SetItem(gumi_game_over_sel, i, 1, 0, gumi_game_over_layout, t[i], arr[0], arr[1]);
        func_00139620(func_002891b8(gumi_game_over_sel, i));
        set432(func_002891b8(gumi_game_over_sel, i), 2);
    }
    func_0028af28(gumi_game_over_sel, 32);
    func_0028af28(gumi_game_over_sel, 64);
    Tz__Select__SetCurrent(gumi_game_over_sel, 0, 1, 0, -1);
}
}  // namespace n00280a50

// 00280c38 (was src/anon/batch_w251.cpp)
namespace n00280c38 {
extern u32 gumi_game_over_layout asm("gumi_game_over_layout");
extern u32 gumi_game_over_sel asm("gumi_game_over_sel");
extern u32 D_0035f258 asm("D_0035f258");
extern u8 D_00374178[] asm("D_00374178");
struct F { u8 pad[3]; u8 b3; void (*fn)(void); };
s32 func_00287db0(void) asm("func_00287db0");
s32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
s32 func_0028acc8(u32) asm("func_0028acc8");
F* func_001040f8(void) asm("func_001040f8");
void MENU__pauseExit(void) asm("MENU__pauseExit");
s32 select_update_input(u32) asm("select_update_input");
s32 func_00289310(u32) asm("func_00289310");
s32 Tz__MenuBase__PadSE(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
void func_00287da0(void) asm("func_00287da0");
// Gummi Ship game over screen control: while closing waits for the layouts and selection
// to finish, then runs the end callback and leaves the pause (returns 1). Otherwise
// reads input and stores the chosen option. Returns 0 while running.
/*TARGET 00280c38*/
s32 Tz__GumiGameOver__Control(void) asm("Tz__GumiGameOver__Control");
s32 Tz__GumiGameOver__Control(void)
{
    s32 r;
    if (func_00287db0()) {
        if (dk_obj2d_is_registered(gumi_game_over_layout)) { r = 0; goto out; }
        if (dk_obj2d_is_registered(D_0035f258)) { r = 0; goto out; }
        if (func_0028acc8(gumi_game_over_sel)) { r = 0; goto out; }
        func_001040f8()->fn();
        MENU__pauseExit();
        r = 1;
    } else {
        s32 s = select_update_input(gumi_game_over_sel);
        if (func_00242848(Tz__MenuBase__PadSE(s, func_00289310(gumi_game_over_sel), 0, 0, 1))) { r = 0; goto out; }
        if (s != -1) {
        func_001040f8()->b3 = D_00374178[s];
        func_00287da0();
        }
        r = 0;
    }
out:
    return r;
}
}  // namespace n00280c38

// 00280d40 (was src/anon/batch_w98.cpp)
namespace n00280d40 {
s32 func_0028acc8(u8*) asm("func_0028acc8");
s32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
// 0x00285e30: definition moved into src/anon/unit_002853b8.cpp

struct W280 { void** vt; u8 pad[432]; };
extern u8* gumi_game_over_layout asm("gumi_game_over_layout");
extern u8* D_0035f258 asm("D_0035f258");
extern u8* gumi_game_over_sel asm("gumi_game_over_sel");
extern W280* D_0035f25c asm("D_0035f25c");
s32 func_00287db0(void) asm("func_00287db0");
void func_0028abe0(u8*) asm("func_0028abe0");
s32 func_00289310(u8*) asm("func_00289310");
s32 func_002891e8(u8*) asm("func_002891e8");
void func_002890e0(u8*, s32, s32, s32, s32) asm("func_002890e0");
void Tz__Select__SetSeqNum(u8*, s32, s32, s32, s32, s32, s32) asm("Tz__Select__SetSeqNum");
/*TARGET 00280d40*/
// Closes the open sub-windows and resets the list cursor.
void Tz__GumiGameOver__Draw(void) asm("Tz__GumiGameOver__Draw");
// Closes the open sub-windows and resets the list cursor.
void Tz__GumiGameOver__Draw(void) {
    if (func_00287db0()) {
        if (dk_obj2d_is_registered(gumi_game_over_layout)) (*(void (**)(u8*))(*(u8**)gumi_game_over_layout + 20))(gumi_game_over_layout);
        if (dk_obj2d_is_registered(D_0035f258)) (*(void (**)(u8*))(*(u8**)D_0035f258 + 20))(D_0035f258);
        if (func_0028acc8(gumi_game_over_sel)) func_0028abe0(gumi_game_over_sel);
        for (s32 i = 0; i < 3; i++) {
            if (dk_obj2d_is_registered((u8*)&D_0035f25c[i])) (*(void (**)(W280*))((u8*)D_0035f25c[i].vt + 20))(&D_0035f25c[i]);
        }
    }
    if (func_00289310(gumi_game_over_sel)) {
        s32 s = func_002891e8(gumi_game_over_sel);
        func_002890e0(gumi_game_over_sel, 1, 2, 0, -1);
        Tz__Select__SetSeqNum(gumi_game_over_sel, s, 1, 1, 2, 0, -1);
    }
}
}  // namespace n00280d40

// 00280e98 (was gap, written for the unit)
namespace n00280e98 {
u32 partyinfo_setup(u32*, u32, u32, u32) asm("partyinfo_setup");
u32 func_00280e98(u32* a0, u32 a1, u32 a2, u32 a3) asm("func_00280e98");
u32 func_00280e98(u32* a0, u32 a1, u32 a2, u32 a3) {
    *a0 = 0;
    return partyinfo_setup(a0, a1, a2, a3);
}
}  // namespace n00280e98

// 00280eb0 (was src/anon/tiny_wrappers_more.cpp)
namespace n00280eb0 {
u32 partyinfo_setup(u32, u32, u32, u32) asm("_Z15partyinfo_setupjjjj");
/*TARGET 00280eb0*/
u32 func_00280eb0(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_00280eb0jjjj");
u32 func_00280eb0(u32 a0, u32 a1, u32 a2, u32 a3) {
    *(u32*)((u32)(a0) + 0u) = (u32)(0x00000000u);
    return partyinfo_setup(a0, a1, a2, a3);
}
}  // namespace n00280eb0

// 00280ec8 (was src/anon/tiny.cpp)
namespace n00280ec8 {
void Tz__PartyInfo__dtor(void*) asm("_Z19Tz__PartyInfo__dtorPv");
/*TARGET 00280ec8*/
void partyinfo_bd_destroy_alt(BD_VALUE* bd) asm("_Z24partyinfo_bd_destroy_altP8BD_VALUE");
void partyinfo_bd_destroy_alt(BD_VALUE* bd) { Tz__PartyInfo__dtor(bd); }
}  // namespace n00280ec8

// 00280ee0 (was src/anon/tiny.cpp)
namespace n00280ee0 {
void Tz__PartyInfo__dtor(void*) asm("_Z19Tz__PartyInfo__dtorPv");
/*TARGET 00280ee0*/
void partyinfo_bd_destroy(BD_VALUE* bd) asm("_Z20partyinfo_bd_destroyP8BD_VALUE");
void partyinfo_bd_destroy(BD_VALUE* bd) { Tz__PartyInfo__dtor(bd); }
}  // namespace n00280ee0

// 00280ef8 (was src/anon/batch_w1597.cpp)
namespace n00280ef8 {
// 00280ef8: fill the 4 slots of a list object from key's entries; o->n = number of valid ones
struct W1597E20 { s16 id; s16 v; s16 w; s16 pad; s32 a; s32 b; s32 c; };
struct W1597C20 { s32 pad0; s16 id; s16 v; s16 w; s16 pad; s32 a; s32 b; s32 c[0]; };
union W1597KU { s32 v; s16 h; };
struct W1597Obj { s32 n; W1597E20 e[4]; W1597KU key; };
void memset(void*, s32, s32) asm("memset");
s32 func_001a8c10(s32, s32) asm("func_001a8c10");
s32 partyinfo_get_chara_data(W1597Obj*, s32) asm("partyinfo_get_chara_data");
s32 func_001b77a8(s32) asm("func_001b77a8");
s32 YS__SHEET__AllocPart(s32, s32) asm("YS__SHEET__AllocPart");
s32 get_bits5_at(s32, s32) asm("get_bits5_at");
void partyinfo_setup(W1597Obj* o, s32 key) asm("_Z15partyinfo_setupjjjj");
// Fills the party info for one member (`key`): character data, sheet and stats from the
// save data.
/*TARGET 00280ef8*/
void partyinfo_setup(W1597Obj* o, s32 key) asm("_Z15partyinfo_setupjjjj");
void partyinfo_setup(W1597Obj* o, s32 key)
{
    s32 n = 0;
    s32 i = 0;
    s32 w = 18;
    W1597C20* p = (W1597C20*)o;
    W1597C20* q = (W1597C20*)o;
    memset((u8*)o + 4, 0, 80);
    o->key.v = key;
    do {
        p->v = 0;
        p->w = w;
        q->id = i;
        p++;
        s32 v = func_001a8c10(o->key.v, i);
        q->v = v;
        if (v) {
            s32 b = partyinfo_get_chara_data(o, i);
            q->b = b;
            if (b) {
                n++;
                q->a = func_001b77a8(v);
                q->c[0] = YS__SHEET__AllocPart(v, 0);
                q->w = get_bits5_at(key, i);
                q++;
            }
        }
        i++;
    } while (i < 4);
    o->n = n;
}
}  // namespace n00280ef8

// 00281008 (was src/anon/batch_w30.cpp)
namespace n00281008 {
void YS__SHEET__Free(u32) asm("YS__SHEET__Free");
void func_00281008_impl(void*) asm("_Z19Tz__PartyInfo__dtorPv");
/*TARGET 00281008*/
// 0x00174d98: definition moved into src/anon/unit_00171e58.cpp

void func_00281008_impl(void* p) asm("_Z19Tz__PartyInfo__dtorPv");
// 0x00174d98: definition moved into src/anon/unit_00171e58.cpp

void func_00281008_impl(void* p) {
    u32* e = (u32*)((u8*)p + 20);
    s32 i;
    for (i = 3; i >= 0; i--) {
        if (*e) YS__SHEET__Free(*e);
        e += 5;
    }
}
}  // namespace n00281008

// 00281058 (was src/anon/auto80_199_queue.cpp)
namespace n00281058 {
// Reloads the status sheet of each party info entry that has an object (all four entries, or only
// entry `a1` when it is not negative).
/*TARGET 00281058*/
void Tz__PartyInfo__Reload(u32 partyInfoData, s32 a1) asm("_Z21Tz__PartyInfo__Reloadji");
void Tz__PartyInfo__Reload(u32 partyInfoData, s32 a1) {
    s32 i = 0;
    do {
        if ((a1 < 0) || (i == a1)) {
            if (((PartyInfoData*)partyInfoData)->e[0].obj != 0) {
                func_001a1460(((PartyInfoData*)partyInfoData)->e[0].sheet);
            }
        }
        i += 1;
        partyInfoData += 20;
    } while (i < 4);
}
}  // namespace n00281058

// 002810c8 (was src/anon/batch_w11.cpp)
namespace n002810c8 {
void Tz__PartyInfo__dtor(void*, void*) asm("Tz__PartyInfo__dtor");
void partyinfo_setup(void*, void*) asm("partyinfo_setup");
/*TARGET 002810c8*/
void partyinfo_rebuild(void* a, void* b) asm("partyinfo_rebuild");
void partyinfo_rebuild(void* a, void* b) {
    Tz__PartyInfo__dtor(a, b);
    partyinfo_setup(a, b);
}
}  // namespace n002810c8

// 00281100 (was src/tz/ui_accessors.cpp)
namespace Tz { // method 00281100
/*TARGET 00281100*/
// 0x002595e0: definition moved into src/anon/unit_002588e8.cpp
s32 PartyInfo::GetPartyMax() { return reinterpret_cast<PartyInfoLayout*>(this)->partyMax; }
}  // Tz

// 00281108 (was src/anon/batch_w1.cpp)
namespace n00281108 {
void* func_00281238(void) asm("func_00281238");
void func_0016e920(void*) asm("func_0016e920");
/*TARGET 00281108*/
void partyinfo_get_chara_data(void) asm("partyinfo_get_chara_data");
void partyinfo_get_chara_data(void) {
    func_0016e920(func_00281238());
}
}  // namespace n00281108

// 00281128 (was src/anon/tiny.cpp)
namespace n00281128 {
/*TARGET 00281128*/
// 00242408: moved to src/tozawa/crc.cpp (linked unit)

u32 get_entry20_field16(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z19get_entry20_field16jjjj");
// 00242408: moved to src/tozawa/crc.cpp (linked unit)

u32 get_entry20_field16(u32 partyInfoData, u32 a1, u32 a2, u32 a3) {  // get_entry20_field16
    (void)a2;
    (void)a3;
    return ((PartyInfoData*)partyInfoData)->e[a1].obj;
}
}  // namespace n00281128

// 00281140 (was src/tz/ui_accessors.cpp)
namespace Tz { // method 00281140
/*TARGET 00281140*/
u32 PartyInfo::GetName(s32 index) {
    return ((PartyInfoData*)this)->e[index].name;
}
}  // Tz

// 00281158 (was src/anon/tiny_auto80_solver.cpp)
namespace n00281158 {
u32 YS__OBJPART__GetMessageId(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z25YS__OBJPART__GetMessageIdjjjjjjjj");
// Returns the name message id of a party member.
/*TARGET 00281158*/
u32 Tz__PartyInfo__GetNameId(u32 a0, u32 a1) asm("_Z24Tz__PartyInfo__GetNameIdjj");
u32 Tz__PartyInfo__GetNameId(u32 a0, u32 a1) {  // entry_short_at
    a1 *= 20;
    a1 += a0;
    return ((u32(*)(s32))YS__OBJPART__GetMessageId)(((PartyInfoData*)a1)->e[0].obj_entry);
}
}  // namespace n00281158

// 00281180 (was src/tz/ui_accessors.cpp)
namespace Tz { // method 00281180
/*TARGET 00281180*/
u32 PartyInfo::GetSheet(s32 index) {
    return ((PartyInfoData*)this)->e[index].sheet;
}
}  // Tz

// 00281198 (was src/tz/ui_accessors.cpp)
namespace Tz { // method 00281198
/*TARGET 00281198*/
s32 PartyInfo::GetParty(s32 index) {
    return (s32)(((PartyInfoData*)this)->e[index].party);
}
}  // Tz

// 002811b0 (was src/anon/tiny_auto80_queue.cpp)
namespace n002811b0 {
// Returns the object entry id of party info entry `a1`, or 0 when the index is out of
// range.
/*TARGET 002811b0*/
u32 func_002811b0(u32 partyInfoData, s32 a1) asm("_Z13func_002811b0ji");
u32 func_002811b0(u32 partyInfoData, s32 a1) {
    if (a1 < 0) {
        goto fail;
    }
    if (!(a1 < (s32)(*(u32*)partyInfoData))) {
        goto fail;
    }
    return (u32)(s32)(((PartyInfoData*)partyInfoData)->e[a1].obj_entry);
fail:
    return 0u;
}
}  // namespace n002811b0

// 002811e0 (was src/anon/tiny_more2.cpp)
namespace n002811e0 {
/*TARGET 002811e0*/
u32 party_info_entry_field4(u32 partyInfoData,u32 a1,u32 a2,u32 a3) asm("_Z23party_info_entry_field4jjjj");
u32 party_info_entry_field4(u32 partyInfoData,u32 a1,u32 a2,u32 a3) { (void)a2; (void)a3; return (u32)(s32)(((PartyInfoData*)partyInfoData)->e[a1].field_4); }
}  // namespace n002811e0

// 002811f8 (was src/anon/batch_w22.cpp)
namespace n002811f8 {
// --- 002811f8
// Index of the entry with the given id, or -1.
struct E281 { s16 id; s16 pad; u32 x[4]; };
struct T281 { s32 n; E281 e[1]; };
// Returns the index of the entry with a given id, or -1.
/*TARGET 002811f8*/
s32 find_halfword_index(T281* t, s32 key) asm("find_halfword_index");
s32 find_halfword_index(T281* t, s32 key) {  // find_halfword_index
    s32 i;
    for (i = 0; i < t->n; i++) {
        if (t->e[i].id == key) break;
    }
    if (i < t->n) return i;
    return -1;
}
}  // namespace n002811f8

// 00281238 (was src/tz/ui_accessors.cpp)
namespace Tz { // method 00281238
u32 func_001a8bd0(...) asm("func_001a8bd0");
u32 get_bits5_at(...) asm("get_bits5_at");
// get_bits5_at
extern u32 party_info_entry_ids asm("party_info_entry_ids");
// Returns the party entry id for slot `index`: finds which of the 4 party slots matches
// the member and reads the id from table party_info_entry_ids.
/*TARGET 00281238*/
u32 PartyInfo::GetEntryId(s32 index) {
    u32 i = 0;
    while (true) {
        u32 t = func_001a8bd0(-1);
        u32 l = get_bits5_at(t, i);  // get_bits5_at
        u32 r = get_bits5_at(((PartyInfoData*)this)->key, (u32)index);  // get_bits5_at
        if (l == r) {
            break;
        }
        i += 1;
        if ((s32)i >= 4) {
            break;
        }
    }
    return ((u32*)&party_info_entry_ids)[i];
}
}  // Tz

// 002812c8 (was src/anon/tiny_more2.cpp)
namespace n002812c8 {
extern u32 party_info_entry_ids asm("party_info_entry_ids");
/*TARGET 002812c8*/
u32 party_info_get_entry_id(u32 a0,u32 a1,u32 a2,u32 a3) asm("_Z23party_info_get_entry_idjjjj");
u32 party_info_get_entry_id(u32 a0,u32 a1,u32 a2,u32 a3) { (void)a1; (void)a2; (void)a3; return *(u32*)((u32)&party_info_entry_ids + ((u32)a0 << 2) + (0)); }
}  // namespace n002812c8

// 002812e0 (was src/anon/batch_w36.cpp)
namespace n002812e0 {
u8* func_001058e8(void) asm("func_001058e8");
extern s8 party_info_illegal_world_list[] asm("party_info_illegal_world_list");
/*TARGET 002812e0*/
// 0x002637e8: definition moved into src/anon/unit_002632d0.cpp

// Is the current id in the -1-terminated table?
s32 Tz__PartyInfo__isIllegalWorld(void) asm("Tz__PartyInfo__isIllegalWorld");
// 0x002637e8: definition moved into src/anon/unit_002632d0.cpp

// Is the current id in the -1-terminated table?
s32 Tz__PartyInfo__isIllegalWorld(void) {
    s32 r = 0;
    u8 c = func_001058e8()[12];
    s32 i;
    for (i = 0; party_info_illegal_world_list[i] >= 0; i++) {
        if (party_info_illegal_world_list[i] == c) {
            r = 1;
            break;
        }
    }
    return r;
}
}  // namespace n002812e0

// 00281340 (was src/anon/tiny_auto80_queue.cpp)
namespace n00281340 {
u32 func_001a3570(...) asm("func_001a3570");
u32 func_001a36e0(...) asm("func_001a36e0");
u32 Tz__PartyInfo__isIllegalWorld(...) asm("Tz__PartyInfo__isIllegalWorld");
// Returns 1 if the party member has the item from func_001a36e0 in stock (always 0 in
// restricted worlds).
/*TARGET 00281340*/
u32 party_member_has_item_stock(u32 a0) asm("_Z27party_member_has_item_stockj");
u32 party_member_has_item_stock(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))Tz__PartyInfo__isIllegalWorld)(r4);
    r4 = r16;
    r15 = 0u;
    if (r2 == 0u) {
        r2 = ((u32(*)(u32))func_001a36e0)(r4);
        r4 = r2;
        r2 = ((u32(*)(u32))func_001a3570)(r4);
        r15 = ((u32)0u < (u32)r2);
    }
    r2 = r15;
    return r2;
}
}  // namespace n00281340

// 00281388 (was src/tz/ui_accessors.cpp)
namespace Tz { // method 00281388
// Returns 1 for the Drive forms that hold two weapons (indexes 1, 4 and 5).
/*TARGET 00281388*/
u32 PartyInfo::isDoubleWeaponForm(s32 index) {
    u32 result = 0u;
    if ((u32)index == 1u || (u32)index == 4u || (u32)index == 5u) {
        result = 1u;
    }
    return result;
}
}  // Tz

// 002813b8 (was src/tz/ui_accessors.cpp)
namespace Tz { // method 002813b8
u32 party_member_has_item_stock(...) asm("party_member_has_item_stock");
// Returns a bit mask of the drive forms the player owns (forms 1 to 6).
/*TARGET 002813b8*/
u32 PartyInfo::GetAllHaveForm() {
    u32 mask = 0;
    for (s32 i = 0; i < 7; i++) {
        if (i != 0) {
            if (party_member_has_item_stock((u32)i) != 0) {
                mask |= (1u << (u32)i);
            }
        }
    }
    return mask;
}
}  // Tz

// 00281420 (was src/tz/ui_accessors.cpp)
namespace Tz { // method 00281420
u32 PartyInfo::isDoubleWeaponForm(s32 index) asm("_ZN2Tz9PartyInfo18isDoubleWeaponFormEi");
// Party info: returns a bit mask of the Drive forms (0-6) that wield two weapons.
/*TARGET 00281420*/
u32 PartyInfo::GetAllDoubleWeaponForm() {
    u32 mask = 0;
    for (s32 i = 0; i < 7; i++) {
        if (isDoubleWeaponForm(i) != 0) {
            mask |= (1u << (u32)i);
        }
    }
    return mask;
}
}  // Tz

// 00281480 (was src/tz/ui_accessors.cpp)
namespace Tz { // method 00281480
// Returns 1 when the party slot holds an object whose character id is Sora (1).
/*TARGET 00281480*/
u32 PartyInfo::isSora(s32 index) {
    u32 obj = ((PartyInfoData*)this)->e[index].obj;
    u32 result = 0u;
    if (obj != 0u) {
        result = (u32)(*(u16*)(obj + 76u) == 1u);
    }
    return result;
}
}  // Tz

// 002814b0 (was src/anon/tiny_auto80_queue.cpp)
namespace n002814b0 {
u32 func_001058e8(...) asm("func_001058e8");
u32 YS__SAVERAM_BATTLE__get_formram(...) asm("YS__SAVERAM_BATTLE__get_formram");
// Returns the first saved value of form `a0` (probably its level), or 0.
/*TARGET 002814b0*/
u32 func_002814b0(u32 a0, u32 a1) asm("_Z13func_002814b0jj");
u32 func_002814b0(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32))func_001058e8)(r4, r5);
    r4 = (u32)((s32)r2 + (9456));
    r5 = r16;
    r2 = ((u32(*)(u32,u32))YS__SAVERAM_BATTLE__get_formram)(r4, r5);
    r15 = 0u;
    if (r2 != 0u) {
        r15 = (u32)(*(u16*)((u32)r2 + (s32)(0)));
    }
    r2 = r15;
    return r2;
}
}  // namespace n002814b0

// 002814f0 (was src/anon/tiny_auto80_queue.cpp)
namespace n002814f0 {
u32 YS__SAVERAM_BATTLE__get_formram(...) asm("YS__SAVERAM_BATTLE__get_formram");
u32 func_001058e8(...) asm("func_001058e8");
// Writes a value into the saved battle data of a Drive Form.
/*TARGET 002814f0*/
void func_002814f0(u32 a0, u32 a1) asm("_Z13func_002814f0jj");
void func_002814f0(u32 a0, u32 a1) {
    u32 s0 = a0;
    u32 s1 = a1;
    u32 p = YS__SAVERAM_BATTLE__get_formram((void*)(func_001058e8() + 9456u), s0);
    if (p != 0u) {
        *(u16*)p = (u16)s1;
    }
}
}  // namespace n002814f0

// 00281538 (was src/tz/ui_accessors.cpp)
namespace Tz { // method 00281538
u32 PartyInfo::GetEntryId(s32 index) asm("_ZN2Tz9PartyInfo10GetEntryIdEi");
u32 func_00281180(...) asm("func_00281180");
u32 func_00281198(...) asm("func_00281198");
u32 get_entry20_field16(...) asm("get_entry20_field16");
// get_entry20_field16
extern "C" u32 func_001a9758(...) asm("func_001a9758");
// Returns 1 when the party entry `index` has its model loaded.
/*TARGET 00281538*/
u32 PartyInfo::isLoadObj(s32 index) {
    u32 ok = func_00281180((u32)this, (u32)index);
    u32 out = 0;
    if (ok != 0) {
        u32 t = func_00281198((u32)this, (u32)index);
        u32 obj = GetEntryId((s32)t);
        u32 tmp = get_entry20_field16((u32)this, (u32)index);  // get_entry20_field16
        (void)tmp;
        out = func_001a9758(obj, 0);
    }
    return out;
}
}  // Tz

// 002815b8 (was src/tz/ui_accessors.cpp)
namespace Tz { // method 002815b8
u32 func_001058e8(...) asm("func_001058e8");
/*TARGET 002815b8*/
u32 PartyInfo::GetNowForm() {
    u32 result = func_001058e8();
    result = (u32)(*(u8*)((u32)result + (s32)(13604)));
    return result;
}
}  // Tz

// 002815d8 (was src/anon/batch_w1825_nsa.cpp)
namespace n002815d8 {
struct W1825Heap;
struct W1825HeapVt { u8* (*alloc)(W1825Heap*, s32, s32); };
struct W1825Heap { W1825HeapVt* vt; };
struct W1825Sys { u8 pad[20]; W1825Heap* heap; };
extern u8* dk_obj2d_heap asm("dk_obj2d_heap");
#define SYS ((W1825Sys*)dk_obj2d_heap)
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8* item_pic_draw_help_sprite asm("item_pic_draw_help_sprite");
extern u8* cm_item_help_sprite asm("cm_item_help_sprite");
extern u8* item_pic_draw_sprite asm("item_pic_draw_sprite");
extern u8* item_pic_draw_image asm("item_pic_draw_image");
extern s16 help_mess_current_id asm("help_mess_current_id");
extern s8 D_0035f299 asm("D_0035f299");
extern s32 D_0035f274 asm("D_0035f274");
extern s32 item_pic_draw_lay_id asm("item_pic_draw_lay_id");
extern s32 item_pic_draw_lay_image asm("item_pic_draw_lay_image");
extern s32 item_pic_draw_lay_seq asm("item_pic_draw_lay_seq");
extern s32 item_pic_draw_lay asm("item_pic_draw_lay");
void func_00239700(u8*) asm("func_00239700");
u32 func_00103570() asm("func_00103570");
u8* func_001063c0(s32, u32) asm("func_001063c0");
void func_002361a0(u8*) asm("func_002361a0");
void itempicdraw_reset_state() asm("itempicdraw_reset_state");
static inline __attribute__((always_inline)) u8* w1825_mk() {
    u8* a = SYS->heap->vt->alloc(SYS->heap, 408, 0);
    *(u8**)&((GpBase*)a)->vt = dk_sprite_vtable;
    ((GpBase*)a)->field_c = 0;
    func_00239700(a + 24);
    return a;
}
// Sets up the item picture drawer used in menus: creates its sprites and image buffer,
// clears the loaded ids and resets its state.
/*TARGET 002815d8*/
void Tz__ItemPicDraw__Init(void) asm("Tz__ItemPicDraw__Init");
void Tz__ItemPicDraw__Init(void)
{
    u8* a; u8* c;
    item_pic_draw_help_sprite = w1825_mk();
    cm_item_help_sprite = item_pic_draw_help_sprite;
    item_pic_draw_sprite = w1825_mk();
    c = func_001063c0(416, func_00103570());
    func_002361a0(c);
    item_pic_draw_image = c;
    help_mess_current_id = item_pic_draw_lay_seq = item_pic_draw_lay_image = item_pic_draw_lay_id = D_0035f274 = -1;
    D_0035f299 = 1;
    item_pic_draw_lay = 0;
    itempicdraw_reset_state();
}
}  // namespace n002815d8

// 002816f0 (was src/anon/batch_w87.cpp)
namespace n002816f0 {
// ---- 0x2816f0: reset state and release three owned objects ----
typedef void (*VFn)(void*);
extern s16 help_mess_current_id asm("help_mess_current_id");
extern s32 D_0035f274 asm("D_0035f274");
extern u8 D_0035f299 asm("D_0035f299");
extern s32 item_pic_draw_lay_id asm("item_pic_draw_lay_id");
extern s32 item_pic_draw_lay_image asm("item_pic_draw_lay_image");
extern s32 item_pic_draw_lay_seq asm("item_pic_draw_lay_seq");
extern s32 item_pic_draw_lay asm("item_pic_draw_lay");
extern void* item_pic_draw_help_sprite asm("item_pic_draw_help_sprite");
extern void* item_pic_draw_sprite asm("item_pic_draw_sprite");
extern void* item_pic_draw_image asm("item_pic_draw_image");
// Closes the item picture display: resets its ids and state, and releases its extra
// object, sprite and image.
/*TARGET 002816f0*/
void Tz__ItemPicDraw__Exit(void) asm("Tz__ItemPicDraw__Exit");
void Tz__ItemPicDraw__Exit(void) {
    D_0035f274 = -1;
    item_pic_draw_lay_id = -1;
    item_pic_draw_lay_image = -1;
    item_pic_draw_lay_seq = -1;
    help_mess_current_id = -1;
    item_pic_draw_lay = 0;
    D_0035f299 = 1;
    if (item_pic_draw_help_sprite) {
        (*(VFn*)((*(u8**)item_pic_draw_help_sprite) + 16))(item_pic_draw_help_sprite);
        item_pic_draw_help_sprite = 0;
    }
    if (item_pic_draw_sprite) {
        (*(VFn*)((*(u8**)item_pic_draw_sprite) + 16))(item_pic_draw_sprite);
        item_pic_draw_sprite = 0;
    }
    if (item_pic_draw_image) {
        (*(VFn*)((*(u8**)item_pic_draw_image) + 4))(item_pic_draw_image);
        item_pic_draw_image = 0;
    }
}
}  // namespace n002816f0

// 002817b8 (was src/anon/tiny_auto80_solver.cpp)
namespace n002817b8 {
void itempicdraw_reset_state(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z23itempicdraw_reset_statejjjjjjjj");
extern u8 help_mess_current_id asm("help_mess_current_id");
extern u8 itempicdraw_load_wait asm("itempicdraw_load_wait");
extern u8 D_0035f298 asm("D_0035f298");
// Resets the item picture drawer: no item and no load wait.
/*TARGET 002817b8*/
void itempicdraw_reset_state(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z23itempicdraw_reset_statejjjjjjjj");
void itempicdraw_reset_state(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    *(u16*)((u32)&help_mess_current_id) = (u16)-1;
    *(u32*)((u32)&itempicdraw_load_wait) = 0u;
    *(u8*)((u32)&D_0035f298) = 0u;
}
}  // namespace n002817b8

// 002817d8 (was src/anon/batch_w86.cpp)
namespace n002817d8 {
extern s32 item_pic_draw_lay_id asm("item_pic_draw_lay_id");
extern s32 D_0035f274 asm("D_0035f274");
extern s32 item_pic_draw_lay_image asm("item_pic_draw_lay_image");
extern s32 item_pic_draw_lay_seq asm("item_pic_draw_lay_seq");
extern s32 item_pic_draw_lay asm("item_pic_draw_lay");
extern s32 item_pic_draw_help_sprite asm("item_pic_draw_help_sprite");
extern s32 cm_item_help_sprite asm("cm_item_help_sprite");
extern u8 D_0035f299 asm("D_0035f299");
extern u16 D_0035f2a0[3] asm("D_0035f2a0");
extern u16 D_0035f2a8[2] asm("D_0035f2a8");
extern u16 D_003741a8[] asm("D_003741a8");
// Sets the item picture draw data: position and size values, the optional 3 picture ids
// (`f`) and 2 colour/style values (`g`, default table).
/*TARGET 002817d8*/
void Tz__ItemPicDraw__SetData(s32 a, s32 b, s32 c, s32 d, s32 e, u16* f, u16* g) asm("Tz__ItemPicDraw__SetData");
void Tz__ItemPicDraw__SetData(s32 a, s32 b, s32 c, s32 d, s32 e, u16* f, u16* g)
{
    item_pic_draw_lay_id = a;
    item_pic_draw_lay_image = b;
    item_pic_draw_lay_seq = c;
    item_pic_draw_lay = d;
    D_0035f274 = e;
    if (f) {
        cm_item_help_sprite = item_pic_draw_help_sprite;
        D_0035f299 = 1;
    } else {
        cm_item_help_sprite = 0;
        D_0035f299 = 0;
    }
    for (s32 i = 0; i < 3; i++) D_0035f2a0[i] = f ? f[i] : 0xffff;
    if (!g) g = D_003741a8;
    for (s32 i = 0; i < 2; i++) D_0035f2a8[i] = g[i];
}
}  // namespace n002817d8

// 002818b8 (was src/anon/batch_w2050_nsa.cpp)
namespace n002818b8 {
typedef void (*VFn_w2050b)(void*);
s32 cmitem_is_exist_help(void) asm("cmitem_is_exist_help");
s32 dk_obj2d_is_registered(s32) asm("dk_obj2d_is_registered");
void func_0028d8c0(s32, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
s32 func_001b1e70(void) asm("func_001b1e70");
s32 Tz__UnitLoad__GetAddr(s32) asm("Tz__UnitLoad__GetAddr");
void YI__IMAGE__Init(u8*, s32) asm("YI__IMAGE__Init");
void dk__Sprite__create(u8*, s32, s32, u8*, s32, s32) asm("dk__Sprite__create");
s32 func_0023aa98(s32) asm("func_0023aa98");
s32 func_0023f1b0(s32) asm("func_0023f1b0");
s32 YI__LAYOUT__SearchSequence(s32, s32, s32) asm("YI__LAYOUT__SearchSequence");
void dk__Obj2D__DoubleSuicideOn(u8*) asm("dk__Obj2D__DoubleSuicideOn");
void dk_sprite_set_parent(u8*, s32) asm("dk_sprite_set_parent");
void func_0031ac78(u8*, s32) asm("func_0031ac78");
u64 fptodp(f32) asm("fptodp");
u64 dpdiv(u64, u64)  asm("dpdiv")__attribute__((const));
f32 __truncdfsf2(u64) asm("__truncdfsf2");
extern s32 item_pic_draw_lay_id asm("item_pic_draw_lay_id");
extern s32 D_0035f274 asm("D_0035f274");
extern s32 item_pic_draw_lay_image asm("item_pic_draw_lay_image");
extern s32 item_pic_draw_lay_seq asm("item_pic_draw_lay_seq");
extern s32 item_pic_draw_lay asm("item_pic_draw_lay");
extern s32 cm_item_help_sprite asm("cm_item_help_sprite");
extern u8* item_pic_draw_sprite asm("item_pic_draw_sprite");
extern u8* item_pic_draw_image asm("item_pic_draw_image");
extern s16 D_0035f2a0[3] asm("D_0035f2a0");
extern s16 D_0035f2a8[2] asm("D_0035f2a8");
// Creates the item picture drawer (the picture of the selected item in menus): loads its
// image from the unit loader and creates the sprite.
/*TARGET 002818b8*/
void Tz__ItemPicDraw__Create(s32 arg0) asm("Tz__ItemPicDraw__Create");
void Tz__ItemPicDraw__Create(s32 arg0) {
    s32 n;
    u8* o;
    if (cmitem_is_exist_help() != 0) {
        (*(VFn_w2050b*)(*(u8**)item_pic_draw_sprite + 0x14))(item_pic_draw_sprite);
        return;
    }
    if (D_0035f274 == 0 && dk_obj2d_is_registered(cm_item_help_sprite) == 0) {
        func_0028d8c0(cm_item_help_sprite, item_pic_draw_lay_id, item_pic_draw_lay_image, item_pic_draw_lay_seq, item_pic_draw_lay, D_0035f2a0[0], D_0035f2a0[2], 0);
    }
    s32 r = func_001b1e70();
    YI__IMAGE__Init(item_pic_draw_image, Tz__UnitLoad__GetAddr(arg0));
    item_pic_draw_image[0x190] = 1;
    dk__Sprite__create(item_pic_draw_sprite, item_pic_draw_lay_id, r, item_pic_draw_image, D_0035f2a8[0], 0);
    if (D_0035f274 == 0) {
        n = func_0023aa98(cm_item_help_sprite + 0x18);
        u8* p = item_pic_draw_sprite;
        ((DkSprite*)p)->parent = cm_item_help_sprite;
        dk__Obj2D__DoubleSuicideOn(p);
        if (((DkSprite*)p)->parent != 0) {
            ((DkSprite*)p)->parent_seq = 0;
            dk__Obj2D__DoubleSuicideOn(p);
            if (((DkSprite*)p)->parent_seq != 0) dk_sprite_set_parent(p, 0);
        }
    } else {
        n = func_0023aa98(YI__LAYOUT__SearchSequence(func_0023f1b0(item_pic_draw_lay), D_0035f2a0[2], 0));
        o = item_pic_draw_sprite;
        ((DkSprite*)o)->parent_seq = YI__LAYOUT__SearchSequence(func_0023f1b0(item_pic_draw_lay), D_0035f2a0[2], 0);
        dk__Obj2D__DoubleSuicideOn(o);
        if (((DkSprite*)o)->parent_seq != 0) {
            ((DkSprite*)o)->parent = 0;
            dk__Obj2D__DoubleSuicideOn(o);
            if (((DkSprite*)o)->parent != 0) func_0031ac78(o, 0);
        }
    }
    if (n <= 0) n = 100;
    YiSequence* s = (YiSequence*)(item_pic_draw_sprite + 0x18);
    s->flags.w |= 8;
    u64 d = fptodp((f32)n);
    DkSprite* q = (DkSprite*)item_pic_draw_sprite;
    q->scale = __truncdfsf2(dpdiv(d, 0x4059000000000000ULL));
    ((DkSprite*)item_pic_draw_sprite)->field_195 = 1;
    dk__Obj2D__DoubleSuicideOn(item_pic_draw_sprite);
}
}  // namespace n002818b8

// 00281b30 (was src/anon/batch_wcx.cpp)
namespace n00281b30 {
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
// Tz::CmItem::FadeOutHelp
extern u8 D_0035f299 asm("D_0035f299");
extern u32 D_0035f274 asm("D_0035f274");
extern u8* cm_item_help_sprite asm("cm_item_help_sprite");
extern u8* item_pic_draw_sprite asm("item_pic_draw_sprite");
extern s16 D_0035f2a2 asm("D_0035f2a2");
extern s16 D_0035f2aa asm("D_0035f2aa");
extern s16 help_mess_current_id asm("help_mess_current_id");
void func_0028dac8(u8*, s32) asm("func_0028dac8");
s32 func_00281c30(void) asm("func_00281c30");
void CmItem_FadeOutHelp(void) asm("_ZN2Tz6CmItem11FadeOutHelpEv");
// Item menu: fades out the help text and item picture when they are showing.
/*TARGET 00281b30*/
void CmItem_FadeOutHelp(void) asm("_ZN2Tz6CmItem11FadeOutHelpEv");
void CmItem_FadeOutHelp(void)
{
    if (D_0035f299 && !D_0035f274 && dk_obj2d_is_registered(cm_item_help_sprite) && ((DkSprite*)cm_item_help_sprite)->anim != D_0035f2a2) {
        func_0028dac8(cm_item_help_sprite, D_0035f2a2);
        help_mess_current_id = -1;
    }
    if (func_00281c30() && ((DkSprite*)item_pic_draw_sprite)->anim != D_0035f2aa) {
        func_0028dac8(item_pic_draw_sprite, D_0035f2aa);
        help_mess_current_id = -1;
    }
}
}  // namespace n00281b30

// 00281be0 (was src/anon/tiny_auto80_queue.cpp)
namespace n00281be0 {
extern u32 D_0035f274 asm("D_0035f274");
extern u32 cm_item_help_sprite asm("cm_item_help_sprite");
extern u8  D_0035f299 asm("D_0035f299");
u32 func_00281c30(...) asm("func_00281c30");
u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
// Returns whether the item help window is shown.
/*TARGET 00281be0*/
u32 cmitem_is_exist_help() asm("_Z20cmitem_is_exist_helpv");
u32 cmitem_is_exist_help() {
    u32 result = 0u;
    if (*(u32*)(u32)&D_0035f274 == 0u) {
        if (*(u8*)(u32)&D_0035f299 != 0u) {
            result = dk_obj2d_is_registered((void*)(*(u32*)(u32)&cm_item_help_sprite));
        }
    }
    if (result == 0u) {
        result = func_00281c30();
    }
    return result;
}
}  // namespace n00281be0

// 00281c30 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n00281c30 {
u32 dk_obj2d_is_registered(u32, u32, u32, u32) asm("_Z22dk_obj2d_is_registeredjjjj");
/*TARGET 00281c30*/
u32 func_00281c30(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_00281c30jjjj");
extern u32 item_pic_draw_sprite asm("item_pic_draw_sprite");
u32 func_00281c30(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r4 = item_pic_draw_sprite;
    u32 (*fp_call4_00139d78)(u32, u32, u32, u32) = dk_obj2d_is_registered;
    r2 = fp_call4_00139d78(r4, r5, r6, r7);
    return r2;
}
}  // namespace n00281c30

// 00281c50 (was src/anon/batch_w67.cpp)
namespace n00281c50 {
typedef void (*VFn)(void*);
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
extern u32 D_0035f274 asm("D_0035f274");
extern u8 D_0035f299 asm("D_0035f299");
extern void* cm_item_help_sprite asm("cm_item_help_sprite");
extern void* item_pic_draw_sprite asm("item_pic_draw_sprite");
extern s16 help_mess_current_id asm("help_mess_current_id");
extern u32 itempicdraw_load_wait asm("itempicdraw_load_wait");
extern u8 D_0035f298 asm("D_0035f298");
void cmItemLeavePopup(void) asm("_ZN2Tz6CmItem10LeavePopupEv");
// Gummi pause menu: closes the item pop-up and its picture and resets its state.
/*TARGET 00281c50*/
void cmItemLeavePopup(void) asm("_ZN2Tz6CmItem10LeavePopupEv");
void cmItemLeavePopup(void)
{
    if (!D_0035f274 && D_0035f299) {
        if (dk_obj2d_is_registered(cm_item_help_sprite)) (*(VFn*)(*(u8**)cm_item_help_sprite + 20))(cm_item_help_sprite);
    }
    if (dk_obj2d_is_registered(item_pic_draw_sprite)) (*(VFn*)(*(u8**)item_pic_draw_sprite + 20))(item_pic_draw_sprite);
    help_mess_current_id = -1;
    itempicdraw_load_wait = 0;
    D_0035f298 = 0;
}
}  // namespace n00281c50

