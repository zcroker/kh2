/*
 * System overview: Jiminy's Journal (the in-game encyclopedia) main screen.
 * What it does in the game: opens and runs the Journal from the camp menu: loads its data and
 * messages, builds the main frame with the L/R page switch and its titles, the cursors, help line
 * and parent sequences, and reads the world map data the Journal pages use. Also starts the
 * abilities page from the current equipment.
 * Main classes/functions: Tz::Jiminy (LoadData, Setup, Control, Draw, PauseThread, FadeOutAll/
 * LeaveAll, CreateCursor, SetupMainFrame/SetLoopMainFrame/FadeOutMainFrame/LeaveMainFrame,
 * SetupMainFrameLR/SetMainFrameLRMess/GetMainFrameLRMode, SetParentSeqNum, CreateHelp,
 * AreaWorld2JmWorld), Tz_Jiminy_WMRead/WMInit/WMExit; Tz::CmAbility (Init/Exit/SetupFromEquip).
 * Connections: Tz::JmInfo and Tz::JmWorldSel (unit_00292e60.cpp), Tz::JmTreasure and the other Jm
 * pages, Tz::MenuCursor/Tz::LightCur, Tz::CmComm (pad icons), dk::Monochrome, YS::CACHE_BUFF.
 */
// Linked unit 0x00274460-0x002772c8 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "unit_002748a0_structs.hpp"
#include "tiny_auto80_queue_objs.hpp"
#include "../tozawa/jiminy.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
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
#include "tiny_auto80_solver_structs.hpp"
#include "../tozawa/cmenu_stat.hpp"
#include "../tozawa/cmenu_ability.hpp"

// 00274460 (was gap, written for the unit): Jiminy menu exit (frees what 0x273fa0 made)
namespace n00274460 {
struct T32 { u8 d[32]; ~T32() {} } __attribute__((aligned(16)));
struct Ob;
typedef void (*ObFn)(Ob*);
struct Ob { ObFn* vt; };
struct Hp;
struct HpVt { void* a; void (*free)(Hp*, void*); };
struct Hp { HpVt* vt; };
extern s32 jiminy_world_no asm("jiminy_world_no");
extern s32 D_0035f13c asm("D_0035f13c");
extern u32 jiminy_wm_flags asm("jiminy_wm_flags");
extern s32 jiminy_parent_anim_mode asm("jiminy_parent_anim_mode");
extern s8* jiminy_menu_info asm("jiminy_menu_info");
extern void* jiminy_list_sel asm("jiminy_list_sel");
extern Ob* jiminy_parent asm("jiminy_parent");
extern Ob* D_0035f208 asm("D_0035f208");
extern u8* jiminy_main_frame asm("jiminy_main_frame");
extern Ob* jiminy_layout asm("jiminy_layout");
extern void* jiminy_scroll_bar asm("jiminy_scroll_bar");
extern Ob* jiminy_light_cur asm("jiminy_light_cur");
extern u8* jiminy_seq_tbl asm("jiminy_seq_tbl");
extern u8 jiminy_hide_cursor asm("jiminy_hide_cursor");
extern u8 jiminy_menu_hide_light_cursor asm("jiminy_menu_hide_light_cursor");
extern T32* D_0035f224 asm("D_0035f224");
extern s8 D_0035f228 asm("D_0035f228");
extern Hp* menu_allocator asm("menu_allocator");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
void dk__Monochrome__setType(s32) asm("dk__Monochrome__setType");
void JmInfoExit(void) asm("_ZN2Tz6JmInfo4ExitEv");
void Tz__JmTreasure__Exit(void) asm("Tz__JmTreasure__Exit");
void Tz__JmWorldSel__Exit(void) asm("Tz__JmWorldSel__Exit");
void Tz__JmReport__Exit(void) asm("Tz__JmReport__Exit");
void Tz__JmStory__Exit(void) asm("Tz__JmStory__Exit");
void Tz__JmAlbum__Exit(void) asm("Tz__JmAlbum__Exit");
void Tz__JmCollection__Exit(void) asm("Tz__JmCollection__Exit");
void Tz__JmDic__Exit(void) asm("Tz__JmDic__Exit");
void Tz__JmAnsem__Exit(void) asm("Tz__JmAnsem__Exit");
void Tz__JmDiagram__Exit(void) asm("Tz__JmDiagram__Exit");
void Tz__JmBattle__Exit(void) asm("Tz__JmBattle__Exit");
void Tz__JmSynthe__Exit(void) asm("Tz__JmSynthe__Exit");
void Tz__JmMiniGame__Exit(void) asm("Tz__JmMiniGame__Exit");
void Tz__JmQuest__Exit(void) asm("Tz__JmQuest__Exit");
void func_002a9d30(void) asm("func_002a9d30");
void func_002aceb0(void) asm("func_002aceb0");
void Tz__JmPuzzle__Exit(void) asm("Tz__JmPuzzle__Exit");
void SelectDtor(void*) asm("_ZN2Tz6SelectD1Ev");
void Tz__Select__Free(void*) asm("Tz__Select__Free");
void Tz__ScrollBar__dtor(void*) asm("Tz__ScrollBar__dtor");
void dk__Sprite__dtor(u8*) asm("dk__Sprite__dtor");
void dk__Sprite__dtor_2(u8*) asm("dk__Sprite__dtor_2");
void SeqDtor(u8*) asm("_ZN2YI8SEQUENCED1Ev");
void dk__Obj2D__dtor_base(u8*) asm("dk__Obj2D__dtor_base");
void LoadDataFree(void*) asm("func_00106420");
void Tz__MenuCursor__SetPri(s32, s32) asm("_Z22Tz__MenuCursor__SetPrijjjj");
void Tz__SelHist__Exit(void) asm("Tz__SelHist__Exit");
void Tz__UnitLoad__Exit(void) asm("Tz__UnitLoad__Exit");
// Closes Jiminy's Journal: calls Exit on every Journal page (treasure, world
// select, reports, story, album, collection, characters, Ansem reports and the
// rest) and frees its data.
void func_00274460(void) asm("func_00274460");
void func_00274460(void) {
    if (D_0035f228 >= 0) dk__Monochrome__setType(D_0035f228);
    D_0035f228 = -1;
    if (!(jiminy_wm_flags & 4)) JmInfoExit();
    Tz__JmTreasure__Exit();
    Tz__JmWorldSel__Exit();
    Tz__JmReport__Exit();
    Tz__JmStory__Exit();
    Tz__JmAlbum__Exit();
    Tz__JmCollection__Exit();
    Tz__JmDic__Exit();
    Tz__JmAnsem__Exit();
    Tz__JmDiagram__Exit();
    Tz__JmBattle__Exit();
    Tz__JmSynthe__Exit();
    Tz__JmMiniGame__Exit();
    Tz__JmQuest__Exit();
    func_002a9d30();
    func_002aceb0();
    Tz__JmPuzzle__Exit();
    jiminy_parent_anim_mode = -1;
    if (jiminy_list_sel) {
        void* s = jiminy_list_sel;
        SelectDtor(s);
        Tz__Select__Free(s);
        jiminy_list_sel = 0;
    }
    if (jiminy_layout) {
        jiminy_layout->vt[4](jiminy_layout);
        jiminy_layout = 0;
    }
    if (jiminy_parent) {
        jiminy_parent->vt[4](jiminy_parent);
        jiminy_parent = 0;
    }
    if (D_0035f208) {
        D_0035f208->vt[4](D_0035f208);
        D_0035f208 = 0;
    }
    if (jiminy_scroll_bar) {
        void* l = jiminy_scroll_bar;
        Tz__ScrollBar__dtor(l);
        menu_allocator->vt->free(menu_allocator, l);
        jiminy_scroll_bar = 0;
    }
    if (jiminy_light_cur) {
        jiminy_light_cur->vt[4](jiminy_light_cur);
        jiminy_light_cur = 0;
    }
    if (jiminy_main_frame) {
        u8* q = jiminy_main_frame;
        dk__Sprite__dtor_2(q + offsetof(TzJmFrame, item[3]));
        dk__Sprite__dtor_2(q + offsetof(TzJmFrame, item[2]));
        dk__Sprite__dtor_2(q + offsetof(TzJmFrame, item[1]));
        *(u32*)q = (u32)dk_sprite_vtable;
        SeqDtor(q + offsetof(DkSprite, seq));
        dk__Obj2D__dtor_base(q);
        LoadDataFree(q);
        jiminy_main_frame = 0;
    }
    if (jiminy_menu_info) {
        LoadDataFree(jiminy_menu_info);
        jiminy_menu_info = 0;
    }
    if (jiminy_seq_tbl) {
        u8* p = jiminy_seq_tbl;
        u8* e;
        if (p + offsetof(TzJmMenu, list_e)) {
            e = p + sizeof(TzJmMenu); for (;;) { if (p + offsetof(TzJmMenu, list_e) == e) break; e -= 416; ((Ob*)e)->vt[0]((Ob*)e); }
        }
        if (p + offsetof(TzJmMenu, rows2)) {
            e = p + offsetof(TzJmMenu, pad_dc98); for (;;) { if (p + offsetof(TzJmMenu, rows2) == e) break; e -= 408; ((Ob*)e)->vt[3]((Ob*)e); }
        }
        if (p + offsetof(TzJmMenu, rows)) {
            e = p + offsetof(TzJmMenu, rows2); for (;;) { if (p + offsetof(TzJmMenu, rows) == e) break; e -= 408; ((Ob*)e)->vt[3]((Ob*)e); }
        }
        if (p + offsetof(TzJmMenu, list_b)) {
            e = p + offsetof(TzJmMenu, rows); for (;;) { if (p + offsetof(TzJmMenu, list_b) == e) break; e -= 408; ((Ob*)e)->vt[3]((Ob*)e); }
        }
        if (p + offsetof(TzJmMenu, list_a)) {
            e = p + offsetof(TzJmMenu, list_b); for (;;) { if (p + offsetof(TzJmMenu, list_a) == e) break; e -= 408; ((Ob*)e)->vt[3]((Ob*)e); }
        }
        dk__Sprite__dtor_2(p + offsetof(TzJmMenu, item[5]));
        dk__Sprite__dtor_2(p + offsetof(TzJmMenu, item[4]));
        dk__Sprite__dtor_2(p + offsetof(TzJmMenu, item[3]));
        dk__Sprite__dtor_2(p + offsetof(TzJmMenu, item[2]));
        dk__Sprite__dtor_2(p + offsetof(TzJmMenu, item[1]));
        dk__Sprite__dtor_2(p + offsetof(TzJmMenu, item[0]));
        dk__Sprite__dtor(p + offsetof(TzJmMenu, sprite[3]));
        dk__Sprite__dtor(p + offsetof(TzJmMenu, sprite[2]));
        dk__Sprite__dtor(p + offsetof(TzJmMenu, sprite[1]));
        *(u32*)p = (u32)dk_sprite_vtable;
        SeqDtor(p + offsetof(DkSprite, seq));
        dk__Obj2D__dtor_base(p);
        LoadDataFree(p);
        jiminy_seq_tbl = 0;
    }
    if (D_0035f224) {
        delete[] D_0035f224;
        D_0035f224 = 0;
    }
    Tz__MenuCursor__SetPri(D_0035f13c, -1);
    jiminy_world_no = D_0035f13c = -1;
    jiminy_hide_cursor = 0;
    jiminy_menu_hide_light_cursor = 0;
    Tz__SelHist__Exit();
    Tz__UnitLoad__Exit();
}
}  // namespace n00274460

// 002748a0 (was src/anon/batch_w98.cpp)
namespace n002748a0 {
extern u8* jiminy_list_sel asm("jiminy_list_sel");
extern u8* jiminy_parent asm("jiminy_parent");
extern u8* D_0035f208 asm("D_0035f208");
extern u8* jiminy_light_cur asm("jiminy_light_cur");
s32 func_0028acc8(u8*) asm("func_0028acc8");
s32 func_0028acb8(u8*) asm("func_0028acb8");
u8* func_002891b8(u8*, s32) asm("func_002891b8");
void func_0028aa40(u8*) asm("func_0028aa40");
s32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
void jiminy_restore_parent_seq(void) asm("jiminy_restore_parent_seq");
void func_0028f7a0(void) asm("func_0028f7a0");
void func_0028d5d0(u8*) asm("func_0028d5d0");
void Tz__Jiminy__FadeOutHelp(void) asm("Tz__Jiminy__FadeOutHelp");
void Tz__JmWorldSel__FadeOutAll(void) asm("Tz__JmWorldSel__FadeOutAll");
void Tz__JmReport__FadeOutAll(void) asm("Tz__JmReport__FadeOutAll");
void Tz__JmStory__FadeOutAll(void) asm("Tz__JmStory__FadeOutAll");
void Tz__JmAlbum__FadeOutAll(void) asm("Tz__JmAlbum__FadeOutAll");
void Tz__JmCollection__FadeOutAll(void) asm("Tz__JmCollection__FadeOutAll");
void Tz__JmDic__FadeOutAll(void) asm("Tz__JmDic__FadeOutAll");
void Tz__JmAnsem__FadeOutAll(void) asm("Tz__JmAnsem__FadeOutAll");
void func_002a0780(void) asm("func_002a0780");
void Tz__JmTreasure__FadeOutAll(void) asm("Tz__JmTreasure__FadeOutAll");
void Tz__JmBattle__FadeOutAll(void) asm("Tz__JmBattle__FadeOutAll");
void Tz__JmSynthe__FadeOutAll(void) asm("Tz__JmSynthe__FadeOutAll");
void Tz__JmMiniGame__FadeOutAll(void) asm("Tz__JmMiniGame__FadeOutAll");
void Tz__JmQuest__FadeOutAll(void) asm("Tz__JmQuest__FadeOutAll");
void Tz__JmPuzzle__FadeOutAll(void) asm("Tz__JmPuzzle__FadeOutAll");
void Tz__Jiminy__FadeOutMainFrame(void) asm("Tz__Jiminy__FadeOutMainFrame");
static inline bool Busy274(u8* m) { return ((DkSprite*)m)->parent_seq || ((DkSprite*)m)->parent; }
/*TARGET 002748a0*/
// Per-frame update of the menu subsystems.
void Tz__Jiminy__FadeOutAll(void) asm("Tz__Jiminy__FadeOutAll");
// Per-frame update of the menu subsystems.
void Tz__Jiminy__FadeOutAll(void) {
    if (func_0028acc8(jiminy_list_sel) && !func_0028acb8(jiminy_list_sel)) {
        if (!Busy274(func_002891b8(jiminy_list_sel, 0))) func_0028aa40(jiminy_list_sel);
    }
    if (dk_obj2d_is_registered(jiminy_parent)) jiminy_restore_parent_seq();
    if (dk_obj2d_is_registered(D_0035f208)) (*(void (**)(u8*))(*(u8**)D_0035f208 + 20))(D_0035f208);
    func_0028f7a0();
    func_0028d5d0(jiminy_light_cur);
    Tz__Jiminy__FadeOutHelp();
    Tz__JmWorldSel__FadeOutAll();
    Tz__JmReport__FadeOutAll();
    Tz__JmStory__FadeOutAll();
    Tz__JmAlbum__FadeOutAll();
    Tz__JmCollection__FadeOutAll();
    Tz__JmDic__FadeOutAll();
    Tz__JmAnsem__FadeOutAll();
    func_002a0780();
    Tz__JmTreasure__FadeOutAll();
    Tz__JmBattle__FadeOutAll();
    Tz__JmSynthe__FadeOutAll();
    Tz__JmMiniGame__FadeOutAll();
    Tz__JmQuest__FadeOutAll();
    Tz__JmPuzzle__FadeOutAll();
    Tz__Jiminy__FadeOutHelp();
    Tz__Jiminy__FadeOutMainFrame();
}
}  // namespace n002748a0

// 002749f0 (was src/anon/batch_w83.cpp)
namespace n002749f0 {
struct VObj20 { virtual void f0(); virtual void f4(); virtual void f8(); virtual void f12(); virtual void f16(); virtual void f20(); };
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
// 0x0026af30: definition moved into src/anon/unit_0026a900.cpp

extern VObj20* D_0035f208 asm("D_0035f208");
extern void* jiminy_light_cur asm("jiminy_light_cur");
void func_00274ac8(void) asm("func_00274ac8");
void Tz__SelHist__LeaveAll(void) asm("Tz__SelHist__LeaveAll");
void func_0028d620(void*) asm("func_0028d620");
void Tz__Jiminy__LeaveHelp(void) asm("Tz__Jiminy__LeaveHelp");
void jmworldsel_leave_on_mode0(void) asm("jmworldsel_leave_on_mode0");
void jmreport_leave_on_mode1_2(void) asm("jmreport_leave_on_mode1_2");
void func_00297010(void) asm("func_00297010");
void Tz__JmAlbum__LeaveAll(s32) asm("Tz__JmAlbum__LeaveAll");
void Tz__JmCollection__LeaveAll(void) asm("Tz__JmCollection__LeaveAll");
void Tz__JmDic__LeaveAll(s32) asm("Tz__JmDic__LeaveAll");
void Tz__JmAnsem__LeaveAll(void) asm("Tz__JmAnsem__LeaveAll");
void Tz__JmDiagram__LeaveAll(s32) asm("Tz__JmDiagram__LeaveAll");
void func_002a2150(void) asm("func_002a2150");
void func_002a4df8(void) asm("func_002a4df8");
void Tz__JmSynthe__LeaveAll(void) asm("Tz__JmSynthe__LeaveAll");
void Tz__JmMiniGame__LeaveAll(void) asm("Tz__JmMiniGame__LeaveAll");
void Tz__JmQuest__LeaveAll(void) asm("Tz__JmQuest__LeaveAll");
void jmpuzzle_leave_on_puzzle_mode(s32) asm("jmpuzzle_leave_on_puzzle_mode");
void Tz__Jiminy__LeaveMainFrame(void) asm("Tz__Jiminy__LeaveMainFrame");
void jiminy_destroy_menu_obj(void) asm("jiminy_destroy_menu_obj");
// Closes every part of Jiminy's Journal: the help, world select, reports, album,
// collection, characters, Ansem reports, diagram, synthesis, minigames, quests, puzzle
// pages, the main frame and the menu object.
/*TARGET 002749f0*/
void Tz__Jiminy__LeaveAll(void) asm("Tz__Jiminy__LeaveAll");
void Tz__Jiminy__LeaveAll(void) {
    func_00274ac8();
    if (dk_obj2d_is_registered(D_0035f208)) D_0035f208->f20();
    Tz__SelHist__LeaveAll();
    func_0028d620(jiminy_light_cur);
    Tz__Jiminy__LeaveHelp();
    jmworldsel_leave_on_mode0();
    jmreport_leave_on_mode1_2();
    func_00297010();
    Tz__JmAlbum__LeaveAll(-1);
    Tz__JmCollection__LeaveAll();
    Tz__JmDic__LeaveAll(-1);
    Tz__JmAnsem__LeaveAll();
    Tz__JmDiagram__LeaveAll(-1);
    func_002a2150();
    func_002a4df8();
    Tz__JmSynthe__LeaveAll();
    Tz__JmMiniGame__LeaveAll();
    Tz__JmQuest__LeaveAll();
    jmpuzzle_leave_on_puzzle_mode(1);
    Tz__Jiminy__LeaveMainFrame();
    jiminy_destroy_menu_obj();
}
}  // namespace n002749f0

// 00274ac8 (was src/tozawa/cmenu_jiminy.cpp)
namespace Tz { // method 00274ac8
extern u32 jiminy_parent asm("jiminy_parent");
extern u32 jiminy_list_sel asm("jiminy_list_sel");
extern u32 jiminy_scroll_bar asm("jiminy_scroll_bar");
u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
u32 func_0028acc8(...) asm("func_0028acc8");
void func_0028abe0(...) asm("func_0028abe0");
u32 func_0028be58(...) asm("func_0028be58");
void func_0028be18(...) asm("func_0028be18");
void Tz__Jiminy__LeaveSeqTbl() asm("Tz__Jiminy__LeaveSeqTbl");
// Leaves a Jiminy's Journal page: closes its list, hides its parent sprite and scroll
// bar, and leaves the sequence table.
/*TARGET 00274ac8*/
void Tz_Jiminy_JmCommonLeave() asm("_ZN2Tz6Jiminy13JmCommonLeaveEv");
void Tz_Jiminy_JmCommonLeave() {
    if (func_0028acc8(jiminy_list_sel) != 0) {
        func_0028abe0(jiminy_list_sel);
    }

    if (dk_obj2d_is_registered(jiminy_parent) != 0) {
        u32 obj = jiminy_parent;
        u32 vtbl = *(u32*)obj;
        u32 fn = ((Ta80Vtbl*)vtbl)->slot_14;
        ((void (*)(u32))fn)(obj);
    }

    if (func_0028be58(jiminy_scroll_bar) != 0) {
        func_0028be18(jiminy_scroll_bar);
    }

    Tz__Jiminy__LeaveSeqTbl();
}
}  // Tz

// 00274b40 (was src/anon/batch_w287.cpp)
namespace n00274b40 {
extern u32 jiminy_wm_flags asm("jiminy_wm_flags");
extern u8 D_0035f222 asm("D_0035f222");
void Tz__CmComm__DataLoadWait(s32, s32) asm("Tz__CmComm__DataLoadWait");
void jiminy_set_lead_text(void) asm("jiminy_set_lead_text");
void func_00293bd0(s32, s32, s32) asm("func_00293bd0");
void journal_msg_load_once(void) asm("journal_msg_load_once");
void Tz__JmSynthe__ReadMixData(void) asm("Tz__JmSynthe__ReadMixData");
void func_002925c0(void) asm("func_002925c0");
void func_00102448(s32, s32) asm("func_00102448");
void YS__CACHE_BUFF__WaitFlush(s32) asm("YS__CACHE_BUFF__WaitFlush");
void jiminy_message_init_once(void) asm("jiminy_message_init_once");
void Tz__JmInfo__SetLeadData(void) asm("Tz__JmInfo__SetLeadData");
void jm_diagram_get_enabled_bits(s32) asm("jm_diagram_get_enabled_bits");
void Tz__JmSynthe__GetMixData(void) asm("Tz__JmSynthe__GetMixData");
s32 func_00292630(void) asm("func_00292630");
s32 func_00287bc0(void) asm("func_00287bc0");
void Tz__Jiminy__LoadData(s32) asm("Tz__Jiminy__LoadData");
// state_dispatch_0_1_2
void Tz__JmPuzzle__SetPiece(void) asm("Tz__JmPuzzle__SetPiece");
void func_002a9d88(void) asm("func_002a9d88");
void Tz__JmComplete__CheckAll(void) asm("Tz__JmComplete__CheckAll");
void Tz__Jiminy__Setup(void) asm("Tz__Jiminy__Setup");
void unitload_init_buffers(void) asm("unitload_init_buffers");
void func_00242618(s32, s32) asm("func_00242618");
void YI__IMAGE_CACHE__Clear(void) asm("YI__IMAGE_CACHE__Clear");
// clear_64_entries_24
s32 Tz__Jiminy__Control(void) asm("Tz__Jiminy__Control");
void Tz__Jiminy__Draw(void) asm("Tz__Jiminy__Draw");
void jiminy_message_exit(void) asm("jiminy_message_exit");
// Background thread of Jiminy's Journal: waits for the data to load, sets the lead text,
// reads the synthesis data and messages, then waits for the cache to flush.
/*TARGET 00274b40*/
void Tz__Jiminy__PauseThread(s32 a0) asm("Tz__Jiminy__PauseThread");
void Tz__Jiminy__PauseThread(s32 a0) {
    Tz__CmComm__DataLoadWait(3, a0);
    jiminy_set_lead_text();
    func_00293bd0(0, 0, 0);
    journal_msg_load_once();
    Tz__JmSynthe__ReadMixData();
    func_002925c0();
    func_00102448(a0, 1);
    YS__CACHE_BUFF__WaitFlush(a0);
    jiminy_message_init_once();
    if (!(jiminy_wm_flags & 4)) {
        Tz__JmInfo__SetLeadData();
        jm_diagram_get_enabled_bits(0);
    }
    Tz__JmSynthe__GetMixData();
    while (func_00292630()) func_00102448(a0, 0);
    Tz__Jiminy__LoadData(func_00287bc0());  // state_dispatch_0_1_2
    func_002925c0();
    func_00102448(a0, 0);
    YS__CACHE_BUFF__WaitFlush(a0);
    for (;;) { if (!D_0035f222) break; func_00102448(a0, 0); }
    Tz__JmPuzzle__SetPiece();
    func_002a9d88();
    Tz__JmComplete__CheckAll();
    Tz__Jiminy__Setup();
    unitload_init_buffers();
    func_00242618(11, 1);
    for (;;) {
        YI__IMAGE_CACHE__Clear();  // clear_64_entries_24
        if (Tz__Jiminy__Control()) break;
        Tz__Jiminy__Draw();
        func_00102448(a0, 0);
    }
    jiminy_message_exit();
    while (func_00292630()) func_00102448(a0, 0);
    return;
}
}  // namespace n00274b40

// 00274cf0 (was src/anon/batch_w86.cpp)
namespace n00274cf0 {
extern s8* jiminy_menu_info asm("jiminy_menu_info");
void func_00293bd0(s32, s32, s32) asm("func_00293bd0");
s32 Tz__JmWorldSel__GetId2Info(s32) asm("Tz__JmWorldSel__GetId2Info");
s32 func_002941d8(s32) asm("func_002941d8");
s32 get_global_36f598(void) asm("get_global_36f598");
// get_global_36f598
s32 get_global_36f594(void) asm("get_global_36f594");
/*TARGET 00274cf0*/
// get_global_36f594
void Tz__Jiminy__LoadData(s32 m) asm("Tz__Jiminy__LoadData");
// get_global_36f594
void Tz__Jiminy__LoadData(s32 m)
{
    switch (m) {
    case 0:
        func_00293bd0(1, 0, 0);
        break;
    case 1:
        func_00293bd0(2, get_global_36f594(), 0);
        break;
    case 2:
        if (*jiminy_menu_info == 1) {
            if (func_002941d8(Tz__JmWorldSel__GetId2Info(1))) {
                func_00293bd0(2, get_global_36f598(), 0);
                break;
            }
        }
        func_00293bd0(2, Tz__JmWorldSel__GetId2Info(*jiminy_menu_info) + 1, 0);
        break;
    case 13:
        func_00293bd0(2, Tz__JmWorldSel__GetId2Info(15) + 1, 0);
        break;
    }
}
}  // namespace n00274cf0

// 00274db8 (was src/anon/tiny_auto80_queue.cpp)
namespace n00274db8 {
void func_00192260(u32, u32) asm("_Z13func_00192260jj");
extern u32 jiminy_wm_flags asm("jiminy_wm_flags");
// Loads the Journal message data once (load slot 5100), guarded by flag bit 0.
/*TARGET 00274db8*/
void journal_msg_load_once() asm("_Z21journal_msg_load_oncev");
void journal_msg_load_once() {
    if ((((*(u8*)(u32)&jiminy_wm_flags) ^ 1u) & 1u & 0xffu) != 0u) {
        func_00192260(101u, 5100u);
        *(u32*)(u32)&jiminy_wm_flags |= 1u;
    }
}
}  // namespace n00274db8

// 00274e08 (was src/anon/tiny_auto80_queue.cpp)
namespace n00274e08 {
void func_00192290(u32, u32) asm("_Z13func_00192290jj");
extern u32 jiminy_wm_flags asm("jiminy_wm_flags");
// Opens the Journal message system once, guarded by a flag bit.
/*TARGET 00274e08*/
void jiminy_message_init_once() asm("_Z24jiminy_message_init_oncev");
void jiminy_message_init_once() {
    if ((*(u32*)(u32)&jiminy_wm_flags & 2u) != 0u) {
        return;
    }
    func_00192290(101u, 0u);
    *(u32*)(u32)&jiminy_wm_flags |= 2u;
}
}  // namespace n00274e08

// 00274e50 (was src/anon/tiny_auto80_queue.cpp)
namespace n00274e50 {
extern u32 jiminy_wm_flags asm("jiminy_wm_flags");
u32 YS__MESSAGE__Exit(...) asm("YS__MESSAGE__Exit");
// Closes the Journal's message window if it is open, unless closing is blocked.
/*TARGET 00274e50*/
void jiminy_message_exit() asm("_Z19jiminy_message_exitv");
void jiminy_message_exit() {
    u32 t6 = *(u32*)(u32)&jiminy_wm_flags;
    if ((t6 & 4u) != 0u) {
        return;
    }
    s32 t7 = -4;
    if ((t6 & 2u) != 0u) {
        YS__MESSAGE__Exit(0u);
        t6 = *(u32*)(u32)&jiminy_wm_flags;
        t7 = -4;
    }
    *(u32*)(u32)&jiminy_wm_flags = (u32)(t6 & (u32)t7);
}
}  // namespace n00274e50

// 00274ea0 (was src/tozawa/cmenu_jiminy.cpp)
namespace Tz { // method 00274ea0
extern u32 jiminy_wm_flags asm("jiminy_wm_flags");
void func_00293bd0(u32, u32, u32) asm("func_00293bd0");
u32 journal_msg_load_once() asm("journal_msg_load_once");
// Reads the Journal data from the world map and marks it as read (flag bit 2).
/*TARGET 00274ea0*/
u32 Tz_Jiminy_WMRead() asm("_ZN2Tz6Jiminy6WMReadEv");
u32 Tz_Jiminy_WMRead() {
    jiminy_wm_flags = 0;
    func_00293bd0(0, 0, 1);
    u32 result = journal_msg_load_once();
    jiminy_wm_flags |= 4u;
    return result;
}
}  // Tz

// 00274ee8 (was src/tozawa/cmenu_jiminy.cpp)
namespace Tz { // method 00274ee8
extern u32 jiminy_wm_flags asm("jiminy_wm_flags");
void jiminy_message_init_once() asm("jiminy_message_init_once");
void Tz__JmInfo__Init(u32) asm("Tz__JmInfo__Init");
void Tz__JmInfo__SetLeadData() asm("Tz__JmInfo__SetLeadData");
void jm_diagram_get_enabled_bits(u32) asm("jm_diagram_get_enabled_bits");
// Journal on the world map: sets up its messages, info data and lead data once.
/*TARGET 00274ee8*/
void Tz_Jiminy_WMInit(ALLOCATOR* a0) asm("_ZN2Tz6Jiminy6WMInitEP9ALLOCATOR");
void Tz_Jiminy_WMInit(ALLOCATOR* a0) {
    if ((jiminy_wm_flags & 8) == 0) {
        u32 s0 = (u32)a0;
        jiminy_message_init_once();
        Tz__JmInfo__Init(s0);
        Tz__JmInfo__SetLeadData();
        jm_diagram_get_enabled_bits(0);
        jiminy_wm_flags |= 8;
    }
}
}  // Tz

// 00274f50 (was src/tozawa/cmenu_jiminy.cpp)
namespace Tz { // method 00274f50
u32 jiminy_message_exit(...) asm("jiminy_message_exit");
// record_set_value_refresh
extern "C" void func_00293eb0() asm("_ZN2Tz6JmInfo4ExitEv");
u32 func_00293d80(...) asm("func_00293d80");
// Leaves the Journal from the world map: clears its flags, closes the message window and frees its data.
/*TARGET 00274f50*/
u32 Tz_Jiminy_WMExit() asm("_ZN2Tz6Jiminy6WMExitEv");
u32 Tz_Jiminy_WMExit() {
    *(u32*)((u8*)&jiminy_wm_flags) &= (u32)-13;
    ((u32(*)())jiminy_message_exit)();
    func_00293eb0();
    u32 result = ((u32(*)(u32))func_00293d80)(0);
    *(u32*)((u8*)&jiminy_wm_flags) = 0;
    return result;
}
}  // Tz

// 00274f98 (was src/tozawa/cmenu_jiminy.cpp)
namespace Tz { // method 00274f98
extern u32 jiminy_world_no asm("jiminy_world_no");
/*TARGET 00274f98*/
void Tz_Jiminy_InitWorldNo(s32 value) asm("_ZN2Tz6Jiminy11InitWorldNoEi");
void Tz_Jiminy_InitWorldNo(s32 value) {
    jiminy_world_no = (u32)value;
}
}  // Tz

// 00274fa8 (was src/anon/batch_w111.cpp)
namespace n00274fa8 {
struct Pt27 { s16 x; s16 pad; s16 y; };
struct Heap27 { void** vt; };
typedef void* (*AllocFn27)(Heap27*, s32, void*);
struct Sys27 { u8 pad[20]; Heap27* heap; };
struct Item27 { void* vt; u8 pad[8]; s32 f12; u8 pad2[8]; u8 sub[384]; };
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 tz_layout_vtable[] asm("tz_layout_vtable");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern union { u8* p; s16 h; } jiminy_layout asm("jiminy_layout");
extern Item27* jiminy_parent asm("jiminy_parent");
extern void* jiminy_item_image asm("jiminy_item_image");
extern void* jiminy_item_seq asm("jiminy_item_seq");
extern u8 D_00373d78[] asm("D_00373d78");
extern u8 D_00373d80[] asm("D_00373d80");
extern Sys27* dk_obj2d_heap asm("dk_obj2d_heap");
Pt27* global_ptr_by_flag2(void) asm("global_ptr_by_flag2");
// global_ptr_by_flag2
void* menu_alloc_caller(s32) asm("menu_alloc_caller");
void func_0031a838(void*) asm("func_0031a838");
void YI__IMAGE_FREEZE__IMAGE_FREEZE(void*) asm("YI__IMAGE_FREEZE__IMAGE_FREEZE");
// obj_ctor_36eac8
void YI__LAYOUT__LAYOUT(void*) asm("YI__LAYOUT__LAYOUT");
// obj_ctor_36eae8
void Tz__MenuUtil__CreateLay(void*, s32, s32, s32, s32, s32, s32, s32, s32) asm("Tz__MenuUtil__CreateLay");
void Tz__Layout__SetImageCache(void*) asm("Tz__Layout__SetImageCache");
void Tz__SelHist__Init(void*, void*, void*, void*, void*) asm("Tz__SelHist__Init");
void jiminy_clear_tables(void) asm("jiminy_clear_tables");
void func_00239700(void*) asm("func_00239700");
void Tz__Jiminy__SetParentSeqNum(s32, s32) asm("Tz__Jiminy__SetParentSeqNum");
void jiminy_create_main_frame_cursor(void) asm("jiminy_create_main_frame_cursor");
s32 func_00287bc0(void) asm("func_00287bc0");
void Tz__JmWorldSel__Setup(void) asm("Tz__JmWorldSel__Setup");
void Tz__JmReport__SetupRoxas(void) asm("Tz__JmReport__SetupRoxas");
void Tz__JmReport__Setup(void) asm("Tz__JmReport__Setup");
void func_00276588(s32) asm("func_00276588");
void func_0028fb28(s32, s32) asm("func_0028fb28");
void Tz__JmMiniGame__Setup(void) asm("Tz__JmMiniGame__Setup");
/*TARGET 00274fa8*/
// Creates this screen's main object and item, then enters the mode-specific setup.
void Tz__Jiminy__Setup(void) asm("Tz__Jiminy__Setup");
// Creates this screen's main object and item, then enters the mode-specific setup.
void Tz__Jiminy__Setup(void)
{
    Pt27* p = global_ptr_by_flag2();  // global_ptr_by_flag2
    u8* o = (u8*)menu_alloc_caller(160);
    *(u32*)o = (u32)dk_obj2d_vtable;
    func_0031a838(o + 12);
    *(u32*)o = (u32)tz_layout_vtable;
    YI__IMAGE_FREEZE__IMAGE_FREEZE(o + 24);  // obj_ctor_36eac8
    YI__LAYOUT__LAYOUT(o + 48);  // obj_ctor_36eae8
    jiminy_layout.p = o;
    Tz__MenuUtil__CreateLay(o, 30039, 0, 0, p->x, p->y, 0, 0, 0);
    Tz__Layout__SetImageCache(jiminy_layout.p);
    Tz__SelHist__Init(jiminy_item_image, jiminy_item_seq, jiminy_layout.p, D_00373d78, D_00373d80);
    jiminy_clear_tables();
    Heap27* h = dk_obj2d_heap->heap;
    Item27* it = (Item27*)((AllocFn27)h->vt[0])(h, 408, 0);
    it->f12 = 0;
    it->vt = dk_sprite_vtable;
    func_00239700(it->sub);
    jiminy_parent = it;
    Tz__Jiminy__SetParentSeqNum(0, 0);
    jiminy_create_main_frame_cursor();
    switch (func_00287bc0()) {
    case 0: Tz__JmWorldSel__Setup(); break;
    case 1: Tz__JmReport__SetupRoxas(); break;
    case 2: Tz__JmReport__Setup(); break;
    case 11:
        func_00276588(1);
        func_0028fb28(0, 12881);
        Tz__JmMiniGame__Setup();
        break;
    }
}
}  // namespace n00274fa8

// 00275180 (was src/anon/batch_w1905_g.cpp)
namespace n00275180 {
void Tz__JmWorldSel__Control(void) asm("Tz__JmWorldSel__Control");
void Tz__JmReport__ControlRoxas(void) asm("Tz__JmReport__ControlRoxas");
void Tz__JmReport__Control(void) asm("Tz__JmReport__Control");
void Tz__JmStory__Control(void) asm("Tz__JmStory__Control");
void Tz__JmAlbum__Control(void) asm("Tz__JmAlbum__Control");
void Tz__JmAlbum__PhotoControl(void) asm("Tz__JmAlbum__PhotoControl");
void Tz__JmTreasure__CtrlPieceInfo(void) asm("Tz__JmTreasure__CtrlPieceInfo");
void Tz__JmCollection__Control(void) asm("Tz__JmCollection__Control");
void Tz__JmDic__CtrlWorldSel(void) asm("Tz__JmDic__CtrlWorldSel");
void Tz__JmDic__CtrlCharaSel(void) asm("Tz__JmDic__CtrlCharaSel");
void Tz__JmDic__CtrlCharaInfo(void) asm("Tz__JmDic__CtrlCharaInfo");
void Tz__JmDic__CtrlZoom(void) asm("Tz__JmDic__CtrlZoom");
void Tz__JmAnsem__CtrlTop(void) asm("Tz__JmAnsem__CtrlTop");
void Tz__JmAnsem__CtrlInfo(void) asm("Tz__JmAnsem__CtrlInfo");
void Tz__JmPuzzle__Control(void) asm("Tz__JmPuzzle__Control");
void Tz__JmTreasure__Control(void) asm("Tz__JmTreasure__Control");
void Tz__JmQuest__Control(void) asm("Tz__JmQuest__Control");
void Tz__JmMiniGame__Control(void) asm("Tz__JmMiniGame__Control");
void Tz__JmBattle__CtrlTop(void) asm("Tz__JmBattle__CtrlTop");
void Tz__JmBattle__CtrlInfo(void) asm("Tz__JmBattle__CtrlInfo");
void Tz__JmSynthe__Control(void) asm("Tz__JmSynthe__Control");
void Tz__JmDiagram__CtrlSel(void) asm("Tz__JmDiagram__CtrlSel");
u8* global_ptr_by_flag2(void) asm("global_ptr_by_flag2");
void Tz__MenuBase__SaveMode(void) asm("Tz__MenuBase__SaveMode");
void jiminy_clear_select_items(void) asm("jiminy_clear_select_items");
s32 func_00287db0(void) asm("func_00287db0");
u32 func_00287dc0(void) asm("func_00287dc0");
s32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
void Tz__Jiminy__LeaveAll(void) asm("Tz__Jiminy__LeaveAll");
s32 func_002887c8(void) asm("func_002887c8");
void func_002766c0(void) asm("func_002766c0");
void func_00288750(void (*)(void)) asm("func_00288750");
void MENU__pauseExit(void) asm("MENU__pauseExit");
s32 func_0023f0c0(u32) asm("func_0023f0c0");
s32 Tz__MenuBase__isPressAnyKey(void) asm("Tz__MenuBase__isPressAnyKey");
void func_0023f070(u32, s32, s32) asm("func_0023f070");
u32 func_00287bc0(void) asm("func_00287bc0");
extern u32 jiminy_layout asm("jiminy_layout");
extern u32 jiminy_wm_flags asm("jiminy_wm_flags");
extern u8 D_0035f222 asm("D_0035f222");
// Per-frame control of Jiminy's Journal: when closing, waits for its parts to go, leaves all pages
// and exits the pause menu, returning 1 once done; otherwise runs the open page and returns 0.
/*TARGET 00275180*/
s32 Tz__Jiminy__Control(void) asm("Tz__Jiminy__Control");
s32 Tz__Jiminy__Control(void) {
    TzJmSelPt* p = (TzJmSelPt*)global_ptr_by_flag2();
    Tz__MenuBase__SaveMode();
    jiminy_clear_select_items();
    if (func_00287db0()) {
        if (dk_obj2d_is_registered(func_00287dc0())) return 0;
        if (dk_obj2d_is_registered(jiminy_layout)) goto out;
        Tz__Jiminy__LeaveAll();
        if (jiminy_wm_flags & 4) {
            if (D_0035f222) return 0;
            if (func_002887c8()) {
                D_0035f222 = 1;
                func_00288750(func_002766c0);
            }
        }
        if (D_0035f222) goto out;
        MENU__pauseExit();
        return 1;
    }
    goto other;
out:
    return 0;
other:
    if (dk_obj2d_is_registered(jiminy_layout) && func_0023f0c0(jiminy_layout) != p->y) {
        if (!Tz__MenuBase__isPressAnyKey()) goto out;
        func_0023f070(jiminy_layout, p->y, -1);
    }
    switch (func_00287bc0()) {
    case 0:
        Tz__JmWorldSel__Control();
        return 0;
    case 1:
        Tz__JmReport__ControlRoxas();
        return 0;
    case 2:
        Tz__JmReport__Control();
        return 0;
    case 3:
        Tz__JmStory__Control();
        return 0;
    case 4:
        Tz__JmAlbum__Control();
        return 0;
    case 5:
        Tz__JmAlbum__PhotoControl();
        return 0;
    case 8:
        Tz__JmTreasure__CtrlPieceInfo();
        return 0;
    case 13:
        Tz__JmCollection__Control();
        return 0;
    case 14:
        Tz__JmDic__CtrlWorldSel();
        return 0;
    case 15:
    case 18:
    case 21:
        Tz__JmDic__CtrlCharaSel();
        return 0;
    case 16:
    case 19:
    case 22:
        Tz__JmDic__CtrlCharaInfo();
        return 0;
    case 17:
    case 20:
    case 23:
        Tz__JmDic__CtrlZoom();
        return 0;
    case 24:
        Tz__JmAnsem__CtrlTop();
        return 0;
    case 25:
        Tz__JmAnsem__CtrlInfo();
        return 0;
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
        Tz__JmPuzzle__Control();
        return 0;
    case 7:
    case 9:
    case 26:
    case 34:
        Tz__JmTreasure__Control();
        return 0;
    case 10:
    case 35:
        Tz__JmQuest__Control();
        return 0;
    case 11:
    case 36:
        Tz__JmMiniGame__Control();
        return 0;
    case 37:
        Tz__JmBattle__CtrlTop();
        return 0;
    case 38:
        Tz__JmBattle__CtrlInfo();
        return 0;
    case 39:
        Tz__JmSynthe__Control();
        return 0;
    case 6:
    case 12:
    case 40:
        Tz__JmDiagram__CtrlSel();
        return 0;
    }
    goto out;
}
}  // namespace n00275180

// 00275438 (was src/anon/batch_w8017_g.cpp)
namespace n00275438 {
u32 func_00287bc0(void) asm("func_00287bc0");
s16* global_ptr_by_flag2(void) asm("global_ptr_by_flag2");
s32 func_00287db0(void) asm("func_00287db0");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_0023f0c0(void*) asm("func_0023f0c0");
void func_0023f070(void*, s32, s32) asm("func_0023f070");
s32 func_0028acc8(void*) asm("func_0028acc8");
s32 func_0028acb8(void*) asm("func_0028acb8");
u8* func_002891b8(void*, s32) asm("func_002891b8");
void func_0028aa40(void*) asm("func_0028aa40");
void func_0028f7a0(void) asm("func_0028f7a0");
void func_0028d5d0(u32) asm("func_0028d5d0");
void Tz__Jiminy__FadeOutAll(void) asm("Tz__Jiminy__FadeOutAll");
void Tz__Jiminy__LeaveHelp(void) asm("Tz__Jiminy__LeaveHelp");
void func_0028ce38(void) asm("func_0028ce38");
void global_zero_4dwords(void) asm("global_zero_4dwords");
void jiminy_clear_select_items(void) asm("jiminy_clear_select_items");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 Tz__MenuCursor__isExist(s32) asm("Tz__MenuCursor__isExist");
s32 func_002891d0(void*) asm("func_002891d0");
void Tz__Jiminy__CreateCursor(s32, s32) asm("Tz__Jiminy__CreateCursor");
void func_002759e8(s32) asm("func_002759e8");
void func_0028d620(u32) asm("func_0028d620");
void record408_alloc_init(s32) asm("record408_alloc_init");
s32 func_0028d6e8(u32) asm("func_0028d6e8");
void OvlShop__ItemShop__DrawSelector(void*, u32, s32) asm("OvlShop__ItemShop__DrawSelector");
struct VObj { void (**vt)(VObj*); };
extern void* jiminy_list_sel asm("jiminy_list_sel");
extern VObj* D_0035f208 asm("D_0035f208");
extern void* jiminy_layout asm("jiminy_layout");
extern u32 jiminy_light_cur asm("jiminy_light_cur");
extern u8 jiminy_hide_cursor asm("jiminy_hide_cursor");
extern u8 jiminy_menu_hide_light_cursor asm("jiminy_menu_hide_light_cursor");
static inline bool busy_00275438(u8* v) { return ((DkSprite*)v)->parent_seq || ((DkSprite*)v)->parent; }
static inline void tailL() { if (func_0028d6e8(jiminy_light_cur)) func_0028d5d0(jiminy_light_cur); }
// Draws Jiminy's Journal main screen: the frame, the page layouts, the cursor and the
// current page, unless loading is busy.
/*TARGET 00275438*/
void Tz__Jiminy__Draw(void) asm("Tz__Jiminy__Draw");
void Tz__Jiminy__Draw(void) {
    u32 mode = func_00287bc0();
    s16* q = global_ptr_by_flag2();
    void* p;
    if (func_00287db0()) {
        if (dk_obj2d_is_registered(jiminy_layout)) {
            if (func_0023f0c0(jiminy_layout) != q[1]) func_0023f070(jiminy_layout, q[1], -1);
        }
        if (func_0028acc8(jiminy_list_sel) && !func_0028acb8(jiminy_list_sel)) {
            u8* v = func_002891b8(jiminy_list_sel, 0);
            if (!busy_00275438(v)) func_0028aa40(jiminy_list_sel);
        }
        if (dk_obj2d_is_registered(D_0035f208)) D_0035f208->vt[5](D_0035f208);
        func_0028f7a0();
        func_0028d5d0(jiminy_light_cur);
        Tz__Jiminy__FadeOutAll();
        Tz__Jiminy__LeaveHelp();
        func_0028ce38();
    }
    global_zero_4dwords();
    jiminy_clear_select_items();
    if (func_00287db0()) return;
    p = jiminy_list_sel;
    if (mode != 7 && mode != 9 && mode != 26 && mode != 34) {
        if (!jiminy_hide_cursor) {
            if (func_0028acc8(p) && func_00287cd0() == 1) {
                if (!Tz__MenuCursor__isExist(0)) {
                    Tz__Jiminy__CreateCursor(0, func_002891d0(p));
                    if (!jiminy_menu_hide_light_cursor) func_002759e8(func_002891d0(p));
                    else func_0028d620(jiminy_light_cur);
                }
            } else if (func_00287cd0() == 2) {
                if (Tz__MenuCursor__isExist(0)) { record408_alloc_init(0); tailL(); } else tailL();
            }
        } else {
            if (Tz__MenuCursor__isExist(0)) record408_alloc_init(0);
            tailL();
        }
    }
    switch (mode) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6:
    case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19:
    case 20: case 21: case 22: case 23: case 24: case 25: case 27: case 28: case 29:
    case 35: case 36: case 37: case 38: case 40:
        OvlShop__ItemShop__DrawSelector(p, mode, 0);
        break;
    }
}
}  // namespace n00275438

// 002756f8 (was src/anon/batch_w1608.cpp)
namespace n002756f8 {
s32 func_00287cd0(s32) asm("func_00287cd0");
s32 func_002891d0(s32) asm("func_002891d0");
void func_002891e8(s32) asm("func_002891e8");
s32 func_00289310(s32) asm("func_00289310");
s32 func_00289358(s32) asm("func_00289358");
void Tz__MenuCursor__SetParent(s32, s32) asm("Tz__MenuCursor__SetParent");
s32 Tz__MenuCursor__isExist(s32) asm("Tz__MenuCursor__isExist");
void Tz__LightCur__setParent(s32, s32) asm("Tz__LightCur__setParent");
s32 func_0028d6e8(s32) asm("func_0028d6e8");
void jmworldsel_on_cursor_move(s32, u32, s32) asm("jmworldsel_on_cursor_move");
void func_00296ea8(s32, u32, s32) asm("func_00296ea8");
void func_00297878(s32, u32, s32) asm("func_00297878");
void Tz__JmAlbum__DrawUpdate(s32, u32, s32) asm("Tz__JmAlbum__DrawUpdate");
void jmcollection_on_cursor_move(s32, u32, s32) asm("jmcollection_on_cursor_move");
void jmdic_on_select_change(s32, u32, s32) asm("jmdic_on_select_change");
void Tz__JmAnsem__DrawUpdate(s32, u32, s32) asm("Tz__JmAnsem__DrawUpdate");
void Tz__JmBattle__DrawUpdate(s32, u32, s32) asm("Tz__JmBattle__DrawUpdate");
void Tz__JmMiniGame__DrawUpdate(s32, u32, s32) asm("Tz__JmMiniGame__DrawUpdate");
void Tz__JmQuest__DrawUpdate(s32, u32, s32) asm("Tz__JmQuest__DrawUpdate");
extern s32 jiminy_light_cur asm("jiminy_light_cur");
// Draws the selector of a list page: sets its state and attaches the cursor and light
// cursor to it.
/*TARGET 002756f8*/
void OvlShop__ItemShop__DrawSelector(s32 a0, u32 a1, s32 a2) asm("OvlShop__ItemShop__DrawSelector");
void OvlShop__ItemShop__DrawSelector(s32 a0, u32 a1, s32 a2) {
    if (func_00287cd0(a0) != 1) return;
    if (func_00289310(a0)) {
        func_002891e8(a0);
        if (Tz__MenuCursor__isExist(a2)) Tz__MenuCursor__SetParent(a2, func_002891d0(a0));
        if (func_0028d6e8(jiminy_light_cur)) Tz__LightCur__setParent(jiminy_light_cur, func_002891d0(a0));
    }
    if (func_00289310(a0) || func_00289358(a0)) {
        switch (a1) {
        case 0: jmworldsel_on_cursor_move(a0, a1, a2); return;
        case 1: case 2: func_00296ea8(a0, a1, a2); return;
        case 3: func_00297878(a0, a1, a2); return;
        case 4: case 5: Tz__JmAlbum__DrawUpdate(a0, a1, a2); return;
        case 13: jmcollection_on_cursor_move(a0, a1, a2); return;
        case 14: case 15: case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23:
            jmdic_on_select_change(a0, a1, a2); return;
        case 24: case 25: Tz__JmAnsem__DrawUpdate(a0, a1, a2); return;
        default: return;
        case 10: case 35: Tz__JmQuest__DrawUpdate(a0, a1, a2); return;
        case 11: case 36: Tz__JmMiniGame__DrawUpdate(a0, a1, a2); return;
        case 37: case 38: Tz__JmBattle__DrawUpdate(a0, a1, a2); return;
        }
    }
}
}  // namespace n002756f8

// 00275980 (was src/anon/auto80_199_queue.cpp)
namespace n00275980 {
// Creates the Journal cursor if it does not exist yet.
/*TARGET 00275980*/
void Tz__Jiminy__CreateCursor(u32 a0, u32 a1) asm("_Z24Tz__Jiminy__CreateCursorjj");
void Tz__Jiminy__CreateCursor(u32 a0, u32 a1) {
    u32 s0 = a0;
    u32 s1 = a1;
    if (Tz__MenuCursor__isExist(s0, s1) == 0) {
        Tz__MenuCursor__Create(s0, jiminy_item_seq, jiminy_item_image, jiminy_layout, 33, 33);
    }
    Tz__MenuCursor__SetParent(s0, s1);  // record408_set_and_refresh
}
}  // namespace n00275980

// 002759e8 (was src/tozawa/cmenu_jiminy.cpp)
namespace Tz { // method 002759e8
class Sprite;
extern u32 jiminy_light_cur asm("jiminy_light_cur");
extern u32 jiminy_item_seq asm("jiminy_item_seq");
extern u32 jiminy_item_image asm("jiminy_item_image");
extern u32 jiminy_layout asm("jiminy_layout");
extern u32 D_00373d80 asm("D_00373d80");
u32 func_0028d6e8(...) asm("func_0028d6e8");
void Tz__LightCur__Create(...) asm("Tz__LightCur__Create");
void Tz__LightCur__setParent(...) asm("Tz__LightCur__setParent");
// Creates the Journal light cursor or moves it to sprite `a0`.
/*TARGET 002759e8*/
void Tz_Jiminy_CreateLightCursor(::dk::Sprite* a0) asm("_ZN2Tz6Jiminy17CreateLightCursorEPN2dk6SpriteE");
void Tz_Jiminy_CreateLightCursor(::dk::Sprite* a0) {
    u32 s0 = (u32)a0;
    u32 v0 = func_0028d6e8(jiminy_light_cur);
    if (v0 == 0) {
        Tz__LightCur__Create(jiminy_light_cur, 30065, jiminy_item_seq, jiminy_item_image, jiminy_layout, (u32)&D_00373d80, 0);
    } else {
        u32 p = jiminy_light_cur;
        if (((DkSprite*)p)->parent == s0) {
            return;
        }
        Tz__LightCur__setParent(p, s0);  // record_set_value_refresh
        return;
    }
    Tz__LightCur__setParent(jiminy_light_cur, s0);  // record_set_value_refresh
}
}  // Tz

// 00275a80 (was src/tozawa/cmenu_jiminy.cpp)
namespace Tz { // method 00275a80
extern u32 jiminy_main_frame asm("jiminy_main_frame");
extern u32 jiminy_item_seq asm("jiminy_item_seq");
extern u32 jiminy_item_image asm("jiminy_item_image");
extern u32 jiminy_layout asm("jiminy_layout");
u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
void Tz__Jiminy__SetupMainFrameLR() asm("Tz__Jiminy__SetupMainFrameLR");
void func_0028d980(...) asm("func_0028d980");
// Sets up the Journal main frame's third item once, then the rest of the main frame.
/*TARGET 00275a80*/
void Tz_Jiminy_SetupMainFrame() asm("_ZN2Tz6Jiminy14SetupMainFrameEv");
void Tz_Jiminy_SetupMainFrame() {
    if (dk_obj2d_is_registered(jiminy_main_frame + offsetof(TzJmFrame, item[2])) == 0) {
        func_0028d980(jiminy_main_frame + offsetof(TzJmFrame, item[2]), 30040, jiminy_item_seq, jiminy_item_image, jiminy_layout, 53, 54, -1, 0);
        ((TzJmFrame*)jiminy_main_frame)->item[2].align_type = 2;
    }
    Tz__Jiminy__SetupMainFrameLR();
}
}  // Tz

// 00275af8 (was src/anon/auto80_199_queue.cpp)
namespace n00275af8 {
// Creates the Journal main frame cursor sprite once.
/*TARGET 00275af8*/
void jiminy_create_main_frame_cursor() asm("_Z31jiminy_create_main_frame_cursorv");
void jiminy_create_main_frame_cursor() {
    if (dk_obj2d_is_registered(jiminy_main_frame + offsetof(TzJmFrame, item[3])) == 0) {
        func_0028d980(jiminy_main_frame + offsetof(TzJmFrame, item[3]), 30040, jiminy_item_seq, jiminy_item_image, jiminy_layout, 44, 45, -1, 0);
    }
}
}  // namespace n00275af8

// 00275b60 (was src/anon/batch_w92.cpp)
namespace n00275b60 {
struct Sub275 { u8 pad[388]; s32 anim; s32 f392; u8 pad2[40]; };
struct Obj275 { Sub275 sub[4]; };
s32 dk_obj2d_is_registered(Sub275*) asm("dk_obj2d_is_registered");
void func_00138c10(void*, s32) asm("func_00138c10");
extern Obj275* jiminy_main_frame asm("jiminy_main_frame");
static inline void reset275(s32 i, s32 id) {
    if (dk_obj2d_is_registered(&jiminy_main_frame->sub[i])) {
        Sub275* s = &jiminy_main_frame->sub[i];
        if (s->anim != id) {
            func_00138c10(s, id);
            jiminy_main_frame->sub[i].f392 = -1;
        }
    }
}
/*TARGET 00275b60*/
// puts the four menu cursors back on their idle animations
void Tz__Jiminy__SetLoopMainFrame(void) asm("Tz__Jiminy__SetLoopMainFrame");
// puts the four menu cursors back on their idle animations
void Tz__Jiminy__SetLoopMainFrame(void) {
    reset275(2, 54);
    reset275(3, 45);
    reset275(0, 48);
    reset275(1, 51);
}
}  // namespace n00275b60

// 00275c78 (was src/anon/batch_w23.cpp)
namespace n00275c78 {
extern u8* jiminy_main_frame asm("jiminy_main_frame");
void func_0028dac8(void*, s32) asm("func_0028dac8");
void Tz__Jiminy__FadeOutMainFrameLR(void) asm("Tz__Jiminy__FadeOutMainFrameLR");
// Fades out the Journal main frame parts and its left/right arrows.
/*TARGET 00275c78*/
void Tz__Jiminy__FadeOutMainFrame(void) asm("Tz__Jiminy__FadeOutMainFrame");
void Tz__Jiminy__FadeOutMainFrame(void) {
    func_0028dac8(jiminy_main_frame + offsetof(TzJmFrame, item[2]), 55);
    func_0028dac8(jiminy_main_frame + offsetof(TzJmFrame, item[3]), 46);
    Tz__Jiminy__FadeOutMainFrameLR();
}
}  // namespace n00275c78

// 00275cb8 (was src/anon/auto80_199_queue.cpp)
namespace n00275cb8 {
// Hides the parts of the Journal main frame that are still on screen.
/*TARGET 00275cb8*/
void Tz__Jiminy__LeaveMainFrame() asm("_Z26Tz__Jiminy__LeaveMainFramev");
void Tz__Jiminy__LeaveMainFrame() {
    if (dk_obj2d_is_registered(jiminy_main_frame + offsetof(TzJmFrame, item[2])) != 0) {
        func_00139510(jiminy_main_frame + offsetof(TzJmFrame, item[2]));
    }

    if (dk_obj2d_is_registered(jiminy_main_frame + offsetof(TzJmFrame, item[3])) != 0) {
        func_00139510(jiminy_main_frame + offsetof(TzJmFrame, item[3]));
    }

    Tz__Jiminy__LeaveMainFrameLR();
}
}  // namespace n00275cb8

// 00275d10 (was src/anon/batch_w76.cpp)
namespace n00275d10 {
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
union PtrI { u8* p; s32 i; };
extern PtrI jiminy_main_frame asm("jiminy_main_frame");
extern u32 jiminy_item_seq asm("jiminy_item_seq");
extern u32 jiminy_item_image asm("jiminy_item_image");
extern u32 jiminy_layout asm("jiminy_layout");
void func_0028d980(u8*, s32, u32, u32, u32, s32, s32, s32, s32) asm("func_0028d980");
// Creates the left and right parts of the Journal main frame if they are not on screen.
/*TARGET 00275d10*/
void Tz__Jiminy__SetupMainFrameLR(void) asm("Tz__Jiminy__SetupMainFrameLR");
void Tz__Jiminy__SetupMainFrameLR(void)
{
    if (!dk_obj2d_is_registered(jiminy_main_frame.p)) {
        func_0028d980(jiminy_main_frame.p, 30040, jiminy_item_seq, jiminy_item_image, jiminy_layout, 47, 48, -1, 0);
        ((TzJmFrame*)jiminy_main_frame.p)->item[0].align_type = 2;
    }
    if (!dk_obj2d_is_registered(jiminy_main_frame.p + offsetof(TzJmFrame, item[1]))) {
        func_0028d980(jiminy_main_frame.p + offsetof(TzJmFrame, item[1]), 30040, jiminy_item_seq, jiminy_item_image, jiminy_layout, 50, 51, -1, 0);
        ((TzJmFrame*)jiminy_main_frame.p)->item[1].align_type = 2;
    }
}
}  // namespace n00275d10

// 00275dd0 (was src/anon/tiny_auto80_solver.cpp)
namespace n00275dd0 {
u32 Tz__Jiminy__FadeOutMainFrameLR(void) asm("_Z30Tz__Jiminy__FadeOutMainFrameLRv");
u32 func_0028dac8(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_0028dac8jjjjjjjj");
extern u8 jiminy_main_frame asm("jiminy_main_frame");
/*TARGET 00275dd0*/
u32 Tz__Jiminy__FadeOutMainFrameLR(void) asm("_Z30Tz__Jiminy__FadeOutMainFrameLRv");
u32 Tz__Jiminy__FadeOutMainFrameLR(void) {
    ((u32(*)(u32, u32))func_0028dac8)(*(u32*)((u8*)&jiminy_main_frame), 49);
    return ((u32(*)(u32, u32))func_0028dac8)(*(u32*)((u8*)&jiminy_main_frame) + 436, 52);
}
}  // namespace n00275dd0

// 00275e08 (was src/anon/batch_w45.cpp)
namespace n00275e08 {
s32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
void func_00139510(u8*) asm("func_00139510");
extern u8* jiminy_main_frame asm("jiminy_main_frame");
/*TARGET 00275e08*/
void Tz__Jiminy__LeaveMainFrameLR(void) asm("Tz__Jiminy__LeaveMainFrameLR");
void Tz__Jiminy__LeaveMainFrameLR(void) {
    if (dk_obj2d_is_registered(jiminy_main_frame)) func_00139510(jiminy_main_frame);
    if (dk_obj2d_is_registered(jiminy_main_frame + offsetof(TzJmFrame, item[1]))) func_00139510(jiminy_main_frame + offsetof(TzJmFrame, item[1]));
}
}  // namespace n00275e08

// 00275e68 (was src/anon/batch_w47.cpp)
namespace n00275e68 {
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
// 0x00259350: definition moved into src/anon/unit_002588e8.cpp

extern u8* jiminy_main_frame asm("jiminy_main_frame");
u32 YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
// Sets the Journal main frame part message, or clears it for a negative id.
/*TARGET 00275e68*/
void jm_set_part_message(s32 a) asm("jm_set_part_message");
void jm_set_part_message(s32 a) {
    dk_obj2d_is_registered(jiminy_main_frame + offsetof(TzJmFrame, item[2]));
    if (a < 0) ((TzJmFrame*)jiminy_main_frame)->item[2].text = 0;
    else { u8* o = jiminy_main_frame + offsetof(TzJmFrame, item[2]); ((DkSpriteMessage*)o)->text = YS__MESSAGE__Get(a); }
}
}  // namespace n00275e68

// 00275ec8 (was src/anon/batch_w11.cpp)
namespace n00275ec8 {
extern u8* jiminy_main_frame asm("jiminy_main_frame");
void dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
/*TARGET 00275ec8*/
void jiminy_set_main_frame_mess(u32 v) asm("jiminy_set_main_frame_mess");
void jiminy_set_main_frame_mess(u32 v) {
    dk_obj2d_is_registered(jiminy_main_frame + offsetof(TzJmFrame, item[2]));
    ((TzJmFrame*)jiminy_main_frame)->item[2].text = v;
}
}  // namespace n00275ec8

// 00275f08 (was src/anon/batch_w48.cpp)
namespace n00275f08 {
// vec_copy_at416_if_diff
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
// 0x002621a0: definition moved into src/anon/unit_0025f6b8.cpp

extern u8* jiminy_main_frame asm("jiminy_main_frame");
s32 YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
struct S275 { u8 pad[408]; s32 v; };
static inline S275* sub275() { return (S275*)(jiminy_main_frame + offsetof(TzJmFrame, item[3])); }
// Sets the text of item 3 in the Journal frame (clears it for -1).
/*TARGET 00275f08*/
void jiminy_frame_set_item3_text(s32 i) asm("jiminy_frame_set_item3_text");
void jiminy_frame_set_item3_text(s32 i) {
    dk_obj2d_is_registered(sub275());
    if (i < 0) {
        ((TzJmFrame*)jiminy_main_frame)->item[3].text = 0;
        return;
    }
    sub275()->v = YS__MESSAGE__Get(i);
}
}  // namespace n00275f08

// 00275f68 (was src/anon/batch_w258.cpp)
namespace n00275f68 {
extern u8* jiminy_main_frame asm("jiminy_main_frame");
void dk_obj2d_is_registered(u8*) asm("_Z22dk_obj2d_is_registeredjjjj");
s32 Tz__CmComm__GetPadIcon(s32) asm("Tz__CmComm__GetPadIcon");
u8* YS__MESSAGE__Get(s32) asm("_Z16YS__MESSAGE__Getjjjj");
void CmComm_FontIcon(s32, char*, bool) asm("_ZN2Tz6CmComm8FontIconEiPcb");
s32 CmComm_GetIconMsgSize(void) asm("_ZN2Tz6CmComm14GetIconMsgSizeEv");
u8* CmComm_CopyMessage(char*, u8*) asm("_ZN2Tz6CmComm11CopyMessageEPcPKN2YS7MESSAGEE");
s32 MESSAGE_get_size(u8*) asm("_ZNK2YS7MESSAGE8get_sizeEv");
// Sets the left and right button hint texts on the Journal main frame, with the pad
// icons for messages `a` and `b`.
/*TARGET 00275f68*/
void Tz__Jiminy__SetMainFrameLRMess(s32 a, s32 b) asm("Tz__Jiminy__SetMainFrameLRMess");
void Tz__Jiminy__SetMainFrameLRMess(s32 a, s32 b) {
    char* s;
    s32 m;
    dk_obj2d_is_registered(jiminy_main_frame + offsetof(TzJmFrame, item[3]));
    if (a < 0) {
        ((TzJmFrame*)jiminy_main_frame)->item[0].text = 0;
    } else {
        m = Tz__CmComm__GetPadIcon(1024);
        s = ((TzJmFrame*)jiminy_main_frame)->mess_l;
        CmComm_FontIcon(m, s, 1);
        s += CmComm_GetIconMsgSize();
        CmComm_CopyMessage(s, YS__MESSAGE__Get(a));
        ((TzJmFrame*)jiminy_main_frame)->item[0].text = (u32)((TzJmFrame*)jiminy_main_frame)->mess_l;
    }
    if (b < 0) {
        ((TzJmFrame*)jiminy_main_frame)->item[1].text = 0;
    } else {
        m = Tz__CmComm__GetPadIcon(2048);
        s = ((TzJmFrame*)jiminy_main_frame)->mess_r;
        s += MESSAGE_get_size(CmComm_CopyMessage(s, YS__MESSAGE__Get(b)));
        CmComm_FontIcon(m, s, 1);
        ((TzJmFrame*)jiminy_main_frame)->item[1].text = (u32)((TzJmFrame*)jiminy_main_frame)->mess_r;
    }
}
}  // namespace n00275f68

// 00276088 (was src/anon/batch_w3827_nosched.c; plain C since 2026-12-18)
namespace n00276088 {
extern const u16 D_00373d70[3] asm("D_00373d70");
extern u8* jiminy_menu_info asm("jiminy_menu_info");
/*TARGET 00276088*/
/* Picks the previous/next entries of a 3-slot ring (index from mode a) out of the const u16 table D_00373d70.
   The table is const (.rodata), so its loads do not depend on the *l store; that sets the retail schedule. */
void Tz__Jiminy__GetMainFrameLRMess(s32 a, s32* l, s32* r) asm("Tz__Jiminy__GetMainFrameLRMess");
void Tz__Jiminy__GetMainFrameLRMess(s32 a, s32* l, s32* r) {
    s32 next, prev;
    s32 i = 0;
    if (a < 3) {
        if (a > 0) goto one;
    } else if (a == 13) goto two_;
    goto done;
one:
    i = 1;
    goto done;
two_:
    i = 2;
done:;
    if (i == 0) prev = 2; else prev = i - 1;
    {
        const u16* A = &D_00373d70[prev];
        next = i < 2 ? i + 1 : 0;
        *l = *A;
    }
    *r = D_00373d70[next];
    if (*jiminy_menu_info >= 15) {
        s32 k;
        if (i != 2) k = 2; else k = 0;
        if (prev == 1) *l = D_00373d70[k];
        if (next == 1) *r = D_00373d70[k];
    }
}
}  // namespace n00276088

// 00276150 (was src/anon/batch_w76.cpp)
namespace n00276150 {
void Tz__Jiminy__GetMainFrameLRMess(u32, s32*, s32*) asm("Tz__Jiminy__GetMainFrameLRMess");
extern u16 D_00373d70[3] asm("D_00373d70");
// Jiminy's Journal: gets the left and right frame message ids for page `a` and turns
// each into a frame mode (0, 2, 13 or -1).
/*TARGET 00276150*/
void Tz__Jiminy__GetMainFrameLRMode(u32 a, s32* out0, s32* out1) asm("Tz__Jiminy__GetMainFrameLRMode");
void Tz__Jiminy__GetMainFrameLRMode(u32 a, s32* out0, s32* out1)
{
    s32 v0, v1;
    Tz__Jiminy__GetMainFrameLRMess(a, &v0, &v1);
    for (s32 k = 0; k < 2; k++) {
        s32 x;
        if (k == 0) x = v0; else x = v1;
        for (s32 j = 0; j < 3; j++) {
            if (D_00373d70[j] == x) { x = j; break; }
        }
        s32 r = -1;
        switch (x) {
        case 0: r = 0; break;
        case 1: r = 2; break;
        case 2: r = 13; break;
        }
        if (k == 0) *out0 = r; else *out1 = r;
    }
}
}  // namespace n00276150

// 00276220 (was src/anon/batch_w85.cpp)
namespace n00276220 {
extern s16 jiminy_parent_seq_table0[] asm("jiminy_parent_seq_table0");
extern s16 jiminy_parent_seq_table1[] asm("jiminy_parent_seq_table1");
extern u8* jiminy_parent asm("jiminy_parent");
extern u32 jiminy_item_seq asm("jiminy_item_seq");
extern u32 jiminy_item_image asm("jiminy_item_image");
extern u32 jiminy_layout asm("jiminy_layout");
extern s32 jiminy_parent_anim_mode asm("jiminy_parent_anim_mode");
s32 Tz__Jiminy__isExistParent(void) asm("Tz__Jiminy__isExistParent");
void func_00138c10(void*, s32) asm("func_00138c10");
void func_0028d8c0(void*, s32, u32, u32, u32, s32, s32, s32) asm("func_0028d8c0");
/*TARGET 00276220*/
// plays the selected entry's cue (mode picks the table)
void Tz__Jiminy__SetParentSeqNum(s32 mode, s32 idx) asm("Tz__Jiminy__SetParentSeqNum");
// plays the selected entry's cue (mode picks the table)
void Tz__Jiminy__SetParentSeqNum(s32 mode, s32 idx) {
    s16* t;
    if (!mode) t = jiminy_parent_seq_table0; else t = jiminy_parent_seq_table1;
    if (!Tz__Jiminy__isExistParent())
        func_0028d8c0(jiminy_parent, 30041, jiminy_item_seq, jiminy_item_image, jiminy_layout, t[idx], -1, 0);
    else
        func_00138c10(jiminy_parent, t[idx]);
    if (idx == 0) ((DkSprite*)jiminy_parent)->sq_num = t[2]; else ((DkSprite*)jiminy_parent)->sq_num = -1;
    jiminy_parent_anim_mode = mode;
}
}  // namespace n00276220

// 00276300 (was src/anon/tiny_auto80_queue.cpp)
namespace n00276300 {
void Tz__Jiminy__SetParentSeqNum(...) asm("Tz__Jiminy__SetParentSeqNum");
extern u8 jiminy_parent asm("jiminy_parent");
u32 Tz__Jiminy__isExistParent(void) asm("_Z25Tz__Jiminy__isExistParentv");
// Journal: puts the parent sequence back to its normal number if it is not already
// there.
/*TARGET 00276300*/
void jiminy_restore_parent_seq() asm("_Z25jiminy_restore_parent_seqv");
void jiminy_restore_parent_seq() {
    if (Tz__Jiminy__isExistParent() == 0u) {
        return;
    }
    u32 t6 = *(u32*)(u32)&jiminy_parent;
    if (*(u32*)(t6 + 388u) == 154u) {
        return;
    }
    Tz__Jiminy__SetParentSeqNum(1u, 1u);
}
}  // namespace n00276300

// 00276348 (was src/tozawa/cmenu_jiminy.cpp)
namespace Tz { // method 00276348
extern u32 jiminy_parent asm("jiminy_parent");
/*TARGET 00276348*/
void* Tz_Jiminy_GetParent() asm("_ZN2Tz6Jiminy9GetParentEv");
void* Tz_Jiminy_GetParent() {
    return reinterpret_cast<void*>(jiminy_parent);
}
}  // Tz

// 00276358 (was src/tozawa/cmenu_jiminy.cpp)
namespace Tz { // method 00276358
extern u32 jiminy_parent_anim_mode asm("jiminy_parent_anim_mode");
/*TARGET 00276358*/
s32 Tz_Jiminy_GetParentAnimMode() asm("_ZN2Tz6Jiminy17GetParentAnimModeEv");
s32 Tz_Jiminy_GetParentAnimMode() {
    return static_cast<s32>(jiminy_parent_anim_mode);
}
}  // Tz

// 00276368 (was src/anon/tiny_auto80_queue.cpp)
namespace n00276368 {
u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern u8 jiminy_parent asm("jiminy_parent");
// Returns whether the Journal parent object exists and is still registered.
/*TARGET 00276368*/
u32 Tz__Jiminy__isExistParent(void) asm("_Z25Tz__Jiminy__isExistParentv");
u32 Tz__Jiminy__isExistParent(void) {
    u32 r14 = *(u32*)((u32)&jiminy_parent + (s32)(0));
    u32 result = 0u;
    if (r14 != 0u) {
        result = dk_obj2d_is_registered(r14);
    }
    return result;
}
}  // namespace n00276368

// 00276398 (was src/anon/tiny_jal_wrappers.cpp)
namespace n00276398 {
extern u32 jiminy_parent asm("jiminy_parent");
u32 Tz__Jiminy__isExistParent(u32, u32, u32, u32) asm("_Z25Tz__Jiminy__isExistParentjjjj");
/*TARGET 00276398*/
// 0x0026ed20: definition moved into src/anon/unit_0026c450.cpp

u32 state_is_150(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z12state_is_150jjjj");
// 0x0026ed20: definition moved into src/anon/unit_0026c450.cpp

u32 state_is_150(u32 a0, u32 a1, u32 a2, u32 a3) {  // state_is_150
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r14 = 0u, r15 = 0u;
    r2 = Tz__Jiminy__isExistParent(r4, r5, r6, r7);
    r14 = jiminy_parent;
    r2 = ((DkSprite*)r14)->anim;
    r2 = (u32)(r2 ^ 0x0098u);
    r2 = ((u32)r2 < 0x00000001u);
    return r2;
}
}  // namespace n00276398

// 002763c8 (was src/anon/tiny_auto80_queue.cpp)
namespace n002763c8 {
u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
u32 Tz__MenuObj__DestroyObj(...) asm("Tz__MenuObj__DestroyObj");
u32 func_00287dc0(...) asm("func_00287dc0");
// Destroys the Journal's main menu object if it is still on screen.
/*TARGET 002763c8*/
u32 jiminy_destroy_menu_obj(u32 a0) asm("_Z23jiminy_destroy_menu_objj");
u32 jiminy_destroy_menu_obj(u32 a0) {
    u32 r4 = a0, r2, r16;
    r2 = ((u32(*)())func_00287dc0)();
    r16 = r2;
    r4 = r2;
    r2 = ((u32(*)(u32))dk_obj2d_is_registered)(r4);
    if (r2 != 0u) {
        r4 = r16;
        return ((u32(*)(u32))Tz__MenuObj__DestroyObj)(r4);
    }
    return r2;
}
}  // namespace n002763c8

// 00276410 (was src/anon/batch_w7.cpp)
namespace n00276410 {
u32 func_002537c8(u32) asm("func_002537c8");
void func_0023fa08(u32, u32) asm("func_0023fa08");
extern char lead_data_layfile[] asm("lead_data_layfile");
/*TARGET 00276410*/
// 0x002691c8: definition moved into src/anon/unit_00268b30.cpp

void jiminy_set_lead_text(void) asm("jiminy_set_lead_text");
// 0x002691c8: definition moved into src/anon/unit_00268b30.cpp

void jiminy_set_lead_text(void) {
    func_0023fa08((u32)lead_data_layfile, func_002537c8(3));
}
}  // namespace n00276410

// 00276438 (was src/anon/batch_w39.cpp)
namespace n00276438 {
// --- 00276438
extern u32 jiminy_list_sel asm("jiminy_list_sel");
int func_002892f8(u32) asm("func_002892f8");
int func_0028acc8(u32) asm("func_0028acc8");
void select_clear_items(u32) asm("select_clear_items");
// Clears the Journal list items when the list exists, has items and is not busy.
/*TARGET 00276438*/
void jiminy_clear_select_items(void) asm("jiminy_clear_select_items");
void jiminy_clear_select_items(void) {
    if (!jiminy_list_sel) return;
    int a = func_002892f8(jiminy_list_sel);
    if (func_0028acc8(jiminy_list_sel)) return;
    if (!a) return;
    select_clear_items(jiminy_list_sel);
}
}  // namespace n00276438

// .rodata 0x373cec
extern const u32 R_00373cec[1] asm("D_00373cec") __attribute__((aligned(4))) = { 0x2 };

// 002764b0 (was src/anon/batch_w403.cpp)
namespace n002764b0 {
extern u8 area_current asm("area_current");
/*TARGET 002764b0*/
/* Index lookup with a hole-y switch; negative input means "use the current value"
   (byte at 0x32bae0). default sits mid-switch in the original (body order proves it). */
s32 Tz__Jiminy__AreaWorld2JmWorld(s32 a) asm("Tz__Jiminy__AreaWorld2JmWorld");
/* Index lookup with a hole-y switch; negative input means "use the current value"
   (byte at 0x32bae0). default sits mid-switch in the original (body order proves it). */
s32 Tz__Jiminy__AreaWorld2JmWorld(s32 a) {
    if (a < 0) a = area_current;
    switch (a) {
    case 2: return 0;
    case 4: return 1;
    case 5: return 2;
    case 1: case 6: return 3;
    case 7: return 4;
    case 8: return 5;
    case 9: return 6;
    case 10: return 7;
    case 11: return 8;
    case 12: return 9;
    case 13: return 10;
    case 14: return 11;
    default: return -1;
    case 16: return 12;
    case 17: return 13;
    case 18: return 14;
    }
}
}  // namespace n002764b0

// 00276568 (was src/tozawa/cmenu_jiminy.cpp)
namespace Tz { // method 00276568
extern u32 jiminy_menu_info asm("jiminy_menu_info");
/*TARGET 00276568*/
void* Tz_Jiminy_GetMenuInfo() asm("_ZN2Tz6Jiminy11GetMenuInfoEv");
void* Tz_Jiminy_GetMenuInfo() {
    return reinterpret_cast<void*>(jiminy_menu_info);
}
}  // Tz

// 00276578 (was src/anon/tiny_more.cpp)
namespace n00276578 {
extern u32 jiminy_menu_info asm("jiminy_menu_info");
/*TARGET 00276578*/
void jiminy_menu_info_set_field0(u32 a0,u32 a1,u32 a2,u32 a3) asm("_Z27jiminy_menu_info_set_field0jjjj");
void jiminy_menu_info_set_field0(u32 a0,u32 a1,u32 a2,u32 a3) { (void)a1; (void)a2; (void)a3; u32 p = jiminy_menu_info; ((TzJmMenuInfo*)p)->field_0 = (u8)a0; }
}  // namespace n00276578

// 00276588 (was src/tozawa/cmenu_jiminy.cpp)
namespace Tz { // method 00276588
extern u32 jiminy_menu_info asm("jiminy_menu_info");
/*TARGET 00276588*/
void Tz_Jiminy_SetCover(s32 value) asm("_ZN2Tz6Jiminy8SetCoverEi");
void Tz_Jiminy_SetCover(s32 value) {
    u32 p = jiminy_menu_info;
    ((TzJmMenuInfo*)p)->cover = (u8)value;
}
}  // Tz

// 00276598 (was src/anon/tiny_auto80_queue.cpp)
namespace n00276598 {
// 0x0026eda8: definition moved into src/anon/unit_0026c450.cpp

extern u8 jiminy_cur_pos asm("jiminy_cur_pos");
// Clears the two Journal cursor position tables (41 halfwords each).
/*TARGET 00276598*/
void jiminy_clear_tables() asm("_Z19jiminy_clear_tablesv");
void jiminy_clear_tables() {
    s32 c = 0;
    s32 d = 0;
    do {
        u16* p = (u16*)((u8*)&jiminy_cur_pos + d);
        s32 e = 40;
        do {
            *p = 0u;
            e -= 1;
            p += 1;
        } while (e >= 0);
        c += 1;
        d += 82;
    } while (c < 2);
}
}  // namespace n00276598

// 002765e8 (was src/tozawa/cmenu_jiminy.cpp)
namespace Tz { // method 002765e8
extern u32 jiminy_cur_pos asm("jiminy_cur_pos");
// Saves a Journal page's cursor and top row positions.
/*TARGET 002765e8*/
void Tz_Jiminy_SaveCurPos(s32 index, s32 pos, s32 topPos) asm("_ZN2Tz6Jiminy10SaveCurPosEiii");
void Tz_Jiminy_SaveCurPos(s32 index, s32 pos, s32 topPos) {
    u32 p = (u32)&jiminy_cur_pos + ((u32)index << 1);
    ((TzJmCurPos*)p)->cur[0] = (u16)pos;
    *(u16*)(p + offsetof(TzJmCurPos, top)) = (u16)topPos;
}
}  // Tz

// 00276608 (was src/tozawa/cmenu_jiminy.cpp)
namespace Tz { // method 00276608
extern u32 jiminy_cur_pos asm("jiminy_cur_pos");
/*TARGET 00276608*/
s32 Tz_Jiminy_GetCurPos(s32 index) asm("_ZN2Tz6Jiminy9GetCurPosEi");
s32 Tz_Jiminy_GetCurPos(s32 index) {
    return static_cast<s32>(*(s16*)((u32)&jiminy_cur_pos + ((u32)index << 1)));
}
}  // Tz

// 00276620 (was src/tozawa/cmenu_jiminy.cpp)
namespace Tz { // method 00276620
extern u32 jiminy_cur_pos asm("jiminy_cur_pos");
/*TARGET 00276620*/
s32 Tz_Jiminy_GetCurTopPos(s32 index) asm("_ZN2Tz6Jiminy12GetCurTopPosEi");
s32 Tz_Jiminy_GetCurTopPos(s32 index) {
    u32 p = (u32)&jiminy_cur_pos + ((u32)index << 1);
    return static_cast<s32>(*(s16*)(p + offsetof(TzJmCurPos, top)));
}
}  // Tz

// 00276638 (was src/tozawa/cmenu_jiminy.cpp)
namespace Tz { // method 00276638
s32 Tz_Jiminy_GetCurPos(s32 index) asm("_ZN2Tz6Jiminy9GetCurPosEi");
s32 Tz_Jiminy_GetCurTopPos(s32 index) asm("_ZN2Tz6Jiminy12GetCurTopPosEi");
/*TARGET 00276638*/
s32 Tz_Jiminy_GetSelectPos(s32 index) asm("_ZN2Tz6Jiminy12GetSelectPosEi");
s32 Tz_Jiminy_GetSelectPos(s32 index) {
    return Tz_Jiminy_GetCurPos(index) + Tz_Jiminy_GetCurTopPos(index);
}
}  // Tz

// 00276678 (was src/tozawa/cmenu_jiminy.cpp)
namespace Tz { // method 00276678
extern u32 jiminy_scr_bar_seq_table asm("jiminy_scr_bar_seq_table");
/*TARGET 00276678*/
void* Tz_Jiminy_GetScrBarSeqTbl() asm("_ZN2Tz6Jiminy15GetScrBarSeqTblEv");
void* Tz_Jiminy_GetScrBarSeqTbl() { return &jiminy_scr_bar_seq_table; }
}  // Tz

// 00276688 (gap, written for the unit)
namespace n00276688 {
s32 func_00276688(void) asm("func_00276688");
s32 func_00276688(void) { return 0; }
}  // namespace n00276688

// 00276690 (was src/tozawa/cmenu_jiminy.cpp)
namespace Tz { // method 00276690
extern u8 jiminy_hide_cursor asm("jiminy_hide_cursor");
void Tz_Jiminy_SetHideLightCursor(bool value) asm("_ZN2Tz6Jiminy18SetHideLightCursorEb");
// Sets the Journal hide cursor flag and hides or shows the light cursor too.
/*TARGET 00276690*/
void Tz_Jiminy_SetHideCursor(bool value) asm("_ZN2Tz6Jiminy13SetHideCursorEb");
void Tz_Jiminy_SetHideCursor(bool value) {
    u32 v = (u32)value & 0xffu;
    jiminy_hide_cursor = (u8)v;
    Tz_Jiminy_SetHideLightCursor(value);
}
}  // Tz

// 002766b0 (was src/tozawa/cmenu_jiminy.cpp)
namespace Tz { // method 002766b0
extern u8 jiminy_menu_hide_light_cursor asm("jiminy_menu_hide_light_cursor");  // jiminy_menu_info + 37 (hide-light-cursor flag)
/*TARGET 002766b0*/
void Tz_Jiminy_SetHideLightCursor(bool value) asm("_ZN2Tz6Jiminy18SetHideLightCursorEb");
void Tz_Jiminy_SetHideLightCursor(bool value) {
    u32 v = (u32)value & 0xffu;
    jiminy_menu_hide_light_cursor = (u8)v;
}
}  // Tz

// 002766c0 (gap, written for the unit)
namespace n002766c0 {
extern u8 D_0035f222 asm("D_0035f222");  // jiminy_menu_info + 38
void func_002766c0(void) asm("func_002766c0");
void func_002766c0(void) { D_0035f222 = 0; }
}  // namespace n002766c0

// 002766d0 (was src/tozawa/cmenu_jiminy.cpp)
namespace Tz { // method 002766d0
extern u32 jiminy_seq_tbl asm("jiminy_seq_tbl");
/*TARGET 002766d0*/
void* Tz_Jiminy_GetSeqTbl() asm("_ZN2Tz6Jiminy9GetSeqTblEv");
void* Tz_Jiminy_GetSeqTbl() {
    return reinterpret_cast<void*>(jiminy_seq_tbl);
}
}  // Tz

// 002766e0 (was src/anon/batch_w108.cpp)
namespace n002766e0 {
struct Task276;
struct Task276Vt {
    void* pad[5];
    void (*update)(Task276*);
};
struct Task276 {
    Task276Vt* vt;
    u8 body[404];
};
struct Big276 {
    u8 a[408];
    u8 b[408];
    u8 c[408];
    u8 d[408];
    u8 e[436];
    u8 f[436];
    u8 g[436];
    u8 h[436];
    u8 i[436];
    u8 pad[436];
    Task276 tasks0[32];
    Task276 tasks1[32];
};
extern Big276* jiminy_seq_tbl asm("jiminy_seq_tbl");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void func_00139510(void*) asm("func_00139510");
void jiminy_leave_list_rows(void) asm("jiminy_leave_list_rows");
void jiminy_leave_list_rows2(void) asm("jiminy_leave_list_rows2");
// Leaves (hides) all Journal sequence table entries and list rows.
/*TARGET 002766e0*/
void Tz__Jiminy__LeaveSeqTbl(void) asm("Tz__Jiminy__LeaveSeqTbl");
void Tz__Jiminy__LeaveSeqTbl(void)
{
    s32 i;

    if (dk_obj2d_is_registered(jiminy_seq_tbl->a)) func_00139510(jiminy_seq_tbl->a);
    if (dk_obj2d_is_registered(jiminy_seq_tbl->b)) func_00139510(jiminy_seq_tbl->b);
    if (dk_obj2d_is_registered(jiminy_seq_tbl->c)) func_00139510(jiminy_seq_tbl->c);
    if (dk_obj2d_is_registered(jiminy_seq_tbl->d)) func_00139510(jiminy_seq_tbl->d);
    if (dk_obj2d_is_registered(jiminy_seq_tbl->e)) func_00139510(jiminy_seq_tbl->e);
    if (dk_obj2d_is_registered(jiminy_seq_tbl->f)) func_00139510(jiminy_seq_tbl->f);
    if (dk_obj2d_is_registered(jiminy_seq_tbl->g)) func_00139510(jiminy_seq_tbl->g);
    if (dk_obj2d_is_registered(jiminy_seq_tbl->h)) func_00139510(jiminy_seq_tbl->h);
    if (dk_obj2d_is_registered(jiminy_seq_tbl->i)) func_00139510(jiminy_seq_tbl->i);
    for (i = 0; i < 32; i++) {
        if (dk_obj2d_is_registered(&jiminy_seq_tbl->tasks0[i])) {
            Task276* t = ((Big276*)(i * sizeof(Task276) + (u32)jiminy_seq_tbl))->tasks0;
            t->vt->update(t);
        }
        if (dk_obj2d_is_registered(&jiminy_seq_tbl->tasks1[i])) {
            Task276* t = ((Big276*)(i * sizeof(Task276) + (u32)jiminy_seq_tbl))->tasks1;
            t->vt->update(t);
        }
    }
    jiminy_leave_list_rows();
    jiminy_leave_list_rows2();
}
}  // namespace n002766e0

// 00276888 (was src/anon/batch_w114.cpp)
namespace n00276888 {
extern u8* jiminy_seq_tbl asm("jiminy_seq_tbl");
s32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
s32 jiminy_is_exist_list_rows(void) asm("jiminy_is_exist_list_rows");
s32 jiminy_is_exist_list_rows2(void) asm("jiminy_is_exist_list_rows2");
s32 Tz__Jiminy__isExistSeqTbl(void) asm("Tz__Jiminy__isExistSeqTbl");
// Tests whether the Journal's sequence table still has live entries (its list rows are
// registered). Returns nonzero if any exist.
/*TARGET 00276888*/
s32 Tz__Jiminy__isExistSeqTbl(void) asm("Tz__Jiminy__isExistSeqTbl");
s32 Tz__Jiminy__isExistSeqTbl(void) {
    s32 r = 0, i;
    if (dk_obj2d_is_registered(jiminy_seq_tbl)) r = 1;
    if (r) return r;
    if (dk_obj2d_is_registered(jiminy_seq_tbl + offsetof(TzJmMenu, sprite[1]))) r = 1;
    if (r) return r;
    r = dk_obj2d_is_registered(jiminy_seq_tbl + offsetof(TzJmMenu, sprite[2])) != 0;
    if (r) return r;
    if (dk_obj2d_is_registered(jiminy_seq_tbl + offsetof(TzJmMenu, sprite[3]))) r = 1;
    if (r) return r;
    r = dk_obj2d_is_registered(jiminy_seq_tbl + offsetof(TzJmMenu, item[0])) != 0;
    if (r) return r;
    if (dk_obj2d_is_registered(jiminy_seq_tbl + offsetof(TzJmMenu, item[1]))) r = 1;
    if (r) return r;
    r = dk_obj2d_is_registered(jiminy_seq_tbl + offsetof(TzJmMenu, item[2])) != 0;
    if (r) return r;
    if (dk_obj2d_is_registered(jiminy_seq_tbl + offsetof(TzJmMenu, item[3]))) r = 1;
    if (r) return r;
    r = dk_obj2d_is_registered(jiminy_seq_tbl + offsetof(TzJmMenu, item[4])) != 0;
    if (r) return r;
    for (i = 0; i < 32; i++) {
        if (dk_obj2d_is_registered(jiminy_seq_tbl + i * sizeof(DkSprite) + offsetof(TzJmMenu, list_a)) || dk_obj2d_is_registered(jiminy_seq_tbl + i * sizeof(DkSprite) + offsetof(TzJmMenu, list_b))) { r = 1; break; }
    }
    if (r) return r;
    r = jiminy_is_exist_list_rows();
    if (!r) r = jiminy_is_exist_list_rows2();
    return r;
}
}  // namespace n00276888

// 00276a18 (was src/anon/auto80_199_queue.cpp)
namespace n00276a18 {
// Hides the 32 Journal list row sprites that are shown.
/*TARGET 00276a18*/
void jiminy_leave_list_rows() asm("_Z22jiminy_leave_list_rowsv");
void jiminy_leave_list_rows() {
    s32 s0 = 0;
    s32 s1 = 31;
    do {
        if (dk_obj2d_is_registered(jiminy_seq_tbl + s0 + offsetof(TzJmMenu, rows)) != 0) {
            u32 p = s0 + jiminy_seq_tbl;
            u32 vt = *(u32*)(p + offsetof(TzJmMenu, rows));
            u32 fn = ((Ta80Vtbl*)vt)->slot_14;
            ((void (*)(u32))fn)(p + offsetof(TzJmMenu, rows));
        }
        s1 -= 1;
        s0 += 408;
    } while (s1 >= 0);
}
}  // namespace n00276a18

// 00276a90 (was src/anon/batch_w57.cpp)
namespace n00276a90 {
extern void (**crt_dtors_ptr)() asm("crt_dtors_ptr");
// 0x00263e18: definition moved into src/anon/unit_002632d0.cpp

// Does any of the 32 records satisfy the predicate?
u32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
extern u8* jiminy_seq_tbl asm("jiminy_seq_tbl");
// Probably returns 1 when any of the 32 Journal list row sprites is still registered.
/*TARGET 00276a90*/
u32 jiminy_is_exist_list_rows(void) asm("jiminy_is_exist_list_rows");
u32 jiminy_is_exist_list_rows(void) {
    u32 r = 0;
    for (s32 i = 0; i < 32; i++) {
        if (dk_obj2d_is_registered((u32)jiminy_seq_tbl + i * sizeof(DkSprite) + offsetof(TzJmMenu, rows))) { r = 1; break; }
    }
    return r;
}
}  // namespace n00276a90

// 00276b10 (was src/anon/batch_w61.cpp)
namespace n00276b10 {
// 00108600: moved to src/anon/unit_001085a8.cpp

struct VObj { s32 (**vt)(...); };
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
// 0x0026b508: definition moved into src/anon/unit_0026a900.cpp

extern u8* jiminy_seq_tbl asm("jiminy_seq_tbl");
// Closes all 32 rows of the Journal list that are still registered.
/*TARGET 00276b10*/
void jiminy_leave_list_rows2(void) asm("jiminy_leave_list_rows2");
void jiminy_leave_list_rows2(void) {
    for (s32 i = 0; i < 32; i++) {
        if (dk_obj2d_is_registered(jiminy_seq_tbl + i * sizeof(DkSprite) + offsetof(TzJmMenu, rows2))) {
            VObj* o = (VObj*)(i * sizeof(DkSprite) + (u32)jiminy_seq_tbl + offsetof(TzJmMenu, rows2));
            ((void (*)(VObj*))o->vt[5])(o);
        }
    }
}
}  // namespace n00276b10

// 00276b90 (was src/anon/batch_w52.cpp)
namespace n00276b90 {
extern u8* jiminy_seq_tbl asm("jiminy_seq_tbl");
u32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
// Returns 1 if any of the 32 Journal list rows is shown, else 0.
/*TARGET 00276b90*/
u32 jiminy_is_exist_list_rows2(void) asm("jiminy_is_exist_list_rows2");
u32 jiminy_is_exist_list_rows2(void) {
    s32 i;
    u32 r = 0;
    u8* q;
    for (i = 0; i < 32; i++) {
        q = jiminy_seq_tbl;
        if (dk_obj2d_is_registered(q + i * sizeof(DkSprite) + offsetof(TzJmMenu, rows2))) {
            r = 1;
            break;
        }
    }
    return r;
}
}  // namespace n00276b90

// 00276c18 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n00276c18 {
u32 func_00181500(u32, u32, u32, u32) asm("_Z13func_00181500jjjj");
/*TARGET 00276c18*/
u32 func_00276c18(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_00276c18jjjj");
u32 func_00276c18(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    r4 = (u32)((s32)0u + (18487));
    u32 (*fp_call4_00181500)(u32, u32, u32, u32) = func_00181500;
    r2 = fp_call4_00181500(r4, r5, r6, r7);
    return r2;
}
}  // namespace n00276c18

// 00276c38 (was src/tozawa/cmenu_jiminy.cpp)
namespace Tz { // method 00276c38
extern u32 jiminy_font_color_seq_table asm("jiminy_font_color_seq_table");
/*TARGET 00276c38*/
s32 Tz_Jiminy_GetFontColorSeqNum(s32 index) asm("_ZN2Tz6Jiminy18GetFontColorSeqNumEi");
s32 Tz_Jiminy_GetFontColorSeqNum(s32 index) {
    return static_cast<s32>(*(s16*)((u32)&jiminy_font_color_seq_table + ((u32)index << 1)));
}
}  // Tz

// 00276c50 (was src/anon/batch_w22.cpp)
namespace n00276c50 {
// --- 00276c50
// Tz JmReport DrawMessage
u32 YS__MESSAGE__Get(u32) asm("YS__MESSAGE__Get");
u32 Tz__Jiminy__CreateHelp(u32, u8) asm("Tz__Jiminy__CreateHelp");
u32 JmReport_DrawMessage(s32, u8) asm("_ZN2Tz8JmReport11DrawMessageEjj");
// Shows the Journal help window with a message, or empty for a negative id.
/*TARGET 00276c50*/
u32 JmReport_DrawMessage(s32 a, u8 b) asm("_ZN2Tz8JmReport11DrawMessageEjj");
u32 JmReport_DrawMessage(s32 a, u8 b) {
    u32 p = 0;
    if (a >= 0) p = YS__MESSAGE__Get(a);
    return Tz__Jiminy__CreateHelp(p, b);
}
}  // namespace n00276c50

// 00276c88 (was src/anon/batch_w98.cpp)
namespace n00276c88 {
s32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
void func_0028dcc0(u8*, u32) asm("func_0028dcc0");
void func_001395f8(u8*) asm("func_001395f8");
extern u8* jiminy_seq_tbl asm("jiminy_seq_tbl");
extern u8* jiminy_main_frame asm("jiminy_main_frame");
extern u32 jiminy_item_image asm("jiminy_item_image");
extern u32 jiminy_item_seq asm("jiminy_item_seq");
extern u32 jiminy_layout asm("jiminy_layout");
s32 Tz__Jiminy__isExistHelp(void) asm("Tz__Jiminy__isExistHelp");
void func_0028d980(u8*, s32, u32, u32, u32, s32, s32, s32, s32) asm("func_0028d980");
void func_00138c10(u8*, s32) asm("func_00138c10");
u32 func_0023aa18(u8*) asm("func_0023aa18");
u32 func_0023aa38(u8*) asm("func_0023aa38");
void func_00138c68(u8*, u32, u32) asm("func_00138c68");
/*TARGET 00276c88*/
// Opens (or retargets) the info window for id; optionally fills it from the current entry.
void Tz__Jiminy__CreateHelp(u32 id, u8 flag) asm("Tz__Jiminy__CreateHelp");
// Opens (or retargets) the info window for id; optionally fills it from the current entry.
void Tz__Jiminy__CreateHelp(u32 id, u8 flag) {
    u8* w = jiminy_seq_tbl + offsetof(TzJmMenu, item[5]);
    if (!Tz__Jiminy__isExistHelp()) {
        func_0028d980(w, 30045, jiminy_item_seq, jiminy_item_image, jiminy_layout, 145, -1, -1, 0);
        if (dk_obj2d_is_registered(jiminy_main_frame + offsetof(TzJmFrame, item[3]))) func_0028dcc0(w, (u32)(jiminy_main_frame + offsetof(TzJmFrame, item[3])));
        ((DkSpriteMessage*)w)->text = id;
        func_001395f8(w);
        if (flag) {
            dk_obj2d_is_registered(jiminy_main_frame + offsetof(TzJmFrame, item[3]));
            u32 x = func_0023aa18((u8*)&((TzJmFrame*)jiminy_main_frame)->item[3].sprite.seq);
            func_00138c68(w, x, func_0023aa38((u8*)&((TzJmFrame*)jiminy_main_frame)->item[3].sprite.seq));
        }
    } else {
        ((DkSpriteMessage*)w)->text = id;
        if (((DkSpriteMessage*)w)->sprite.anim != 145) {
            func_00138c10(w, 145);
            ((DkSpriteMessage*)w)->sprite.sq_num = -1;
        }
    }
}
}  // namespace n00276c88

// 00276dc0 (was src/anon/tiny_auto80_queue.cpp)
namespace n00276dc0 {
extern u32 jiminy_seq_tbl asm("jiminy_seq_tbl");
u32 func_0028dac8(...) asm("func_0028dac8");
// Fades out the Journal help window, when the Journal sprites exist.
/*TARGET 00276dc0*/
void Tz__Jiminy__FadeOutHelp() asm("_Z23Tz__Jiminy__FadeOutHelpv");
void Tz__Jiminy__FadeOutHelp() {
    u32 t6 = *(u32*)(u32)&jiminy_seq_tbl;
    if (t6 == 0u) {
        return;
    }
    func_0028dac8((void*)(t6 + 3812u), 146u);
}
}  // namespace n00276dc0

// 00276df8 (was src/anon/batch_w7.cpp)
namespace n00276df8 {
u8 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
extern u32 jiminy_seq_tbl asm("jiminy_seq_tbl");
// Returns 1 when the Journal help sprite exists.
/*TARGET 00276df8*/
u32 Tz__Jiminy__isExistHelp(void) asm("Tz__Jiminy__isExistHelp");
u32 Tz__Jiminy__isExistHelp(void) {
    u32 p = jiminy_seq_tbl;
    if (p == 0) return 0;
    return dk_obj2d_is_registered(p + offsetof(TzJmMenu, item[5]));
}
}  // namespace n00276df8

// 00276e28 (was src/anon/tiny_auto80_queue.cpp)
namespace n00276e28 {
u32 func_00139510(...) asm("func_00139510");
u32 Tz__Jiminy__isExistHelp(...) asm("Tz__Jiminy__isExistHelp");
/*TARGET 00276e28*/
extern u8* D_0035f21c_e28 asm("jiminy_seq_tbl");
s32 func_00276df8_e28(void) asm("Tz__Jiminy__isExistHelp");
void func_00139510_e28(u8*) asm("func_00139510");
// Removes the Journal help sprite when it exists.
void Tz__Jiminy__LeaveHelp(void) asm("_Z21Tz__Jiminy__LeaveHelpjjjjjjjj");
void Tz__Jiminy__LeaveHelp(void) {
    if (D_0035f21c_e28 == 0) return;
    if (func_00276df8_e28() == 0) return;
    func_00139510_e28(D_0035f21c_e28 + offsetof(TzJmMenu, item[5]));
}
}  // namespace n00276e28

// 00276e78 (was src/anon/batch_w1582_g.cpp)
namespace n00276e78 {
s32 func_00287bc0(void) asm("func_00287bc0");
s32 func_00276348(void) asm("func_00276348");
void func_0028d8c0(u8*, s32, u32, u32, u32, s32, s32, s32) asm("func_0028d8c0");
void func_00139620(u8*) asm("func_00139620");
void func_0028dcc0(u8*, s32) asm("func_0028dcc0");
extern u32 jiminy_item_image asm("jiminy_item_image");
extern u32 jiminy_item_seq asm("jiminy_item_seq");
extern u32 jiminy_layout asm("jiminy_layout");
extern s8* jiminy_menu_info asm("jiminy_menu_info");
extern u8* jiminy_seq_tbl asm("jiminy_seq_tbl");
extern u16 D_00373d40[] asm("D_00373d40");
// Journal: creates the cover sprite for the current page.
/*TARGET 00276e78*/
void Tz__Jiminy__CreateCover(void) asm("Tz__Jiminy__CreateCover");
void Tz__Jiminy__CreateCover(void) {
    s32 r = func_00276348();
    s32 mode = func_00287bc0();
    s32 i = jiminy_menu_info[1];
    if (mode == 16 || mode == 19 || mode == 22) i += 2;
    func_0028d8c0(jiminy_seq_tbl + offsetof(TzJmMenu, sprite[1]), 30042, jiminy_item_seq, jiminy_item_image, jiminy_layout, D_00373d40[i], -1, 0);
    func_00139620(jiminy_seq_tbl + offsetof(TzJmMenu, sprite[1]));
    func_0028dcc0(jiminy_seq_tbl + offsetof(TzJmMenu, sprite[1]), r);
}
}  // namespace n00276e78

// 00276f38 (was src/anon/batch_w2.cpp)
namespace n00276f38 {
extern u8* jiminy_seq_tbl asm("jiminy_seq_tbl");
// id_in_range_5_7_131
u8 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
/*TARGET 00276f38*/
// 0x00263688: definition moved into src/anon/unit_002632d0.cpp

u8 Tz__Jiminy__isExistCover(void) asm("Tz__Jiminy__isExistCover");
// 0x00263688: definition moved into src/anon/unit_002632d0.cpp

u8 Tz__Jiminy__isExistCover(void) {
    return dk_obj2d_is_registered(jiminy_seq_tbl + offsetof(TzJmMenu, sprite[1]));
}
}  // namespace n00276f38

// 00276f60 (was src/anon/tiny_auto80_queue.cpp)
namespace n00276f60 {
u32 func_00139510(...) asm("func_00139510");
u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
/*TARGET 00276f60*/
extern u8* D_0035f21c_f60 asm("jiminy_seq_tbl");
s32 func_00139d78_f60(u8*) asm("dk_obj2d_is_registered");
void func_00139510_f60(u8*) asm("func_00139510");
void Tz__Jiminy__LeaveCover(void) asm("_Z22Tz__Jiminy__LeaveCoverjjjjjjjj");
void Tz__Jiminy__LeaveCover(void) {
    if (func_00139d78_f60(D_0035f21c_f60 + offsetof(TzJmMenu, sprite[1])) == 0) return;
    func_00139510_f60(D_0035f21c_f60 + offsetof(TzJmMenu, sprite[1]));
}
}  // namespace n00276f60

// 00276fa8 (was src/anon/tiny_auto80_queue.cpp)
namespace n00276fa8 {
extern u32 jiminy_menu_info asm("jiminy_menu_info");
extern u8  D_00373d50 asm("D_00373d50");
extern u8  D_00373d58 asm("D_00373d58");
// Returns one of two Journal menu tables, chosen by a flag in the Journal menu info.
/*TARGET 00276fa8*/
u32 global_ptr_by_flag2() asm("_Z19global_ptr_by_flag2v");
u32 global_ptr_by_flag2() {  // global_ptr_by_flag2
    if (*(s8*)((*(u32*)(u32)&jiminy_menu_info) + 2u) != 0) {
        return (u32)&D_00373d58;
    }
    return (u32)&D_00373d50;
}
}  // namespace n00276fa8

// 00276fd0 (was src/tozawa/cmenu_jiminy.cpp)
namespace Tz { // method 00276fd0
u32 jmcomplete_get_percent(...) asm("jmcomplete_get_percent");
/*TARGET 00276fd0*/
u32 Tz_Jiminy_GetAccomplishmentRate() asm("_ZN2Tz6Jiminy21GetAccomplishmentRateEv");
u32 Tz_Jiminy_GetAccomplishmentRate() {
    return jmcomplete_get_percent();
}
}  // Tz

// 00276fe8 (was src/anon/batch_w1587.cpp)
namespace n00276fe8 {
extern u32 cm_ability_work asm("cm_ability_work");
void Tz__CmAbility__Init(void) asm("Tz__CmAbility__Init");
/*TARGET 00276fe8*/
void cmability_reset_and_init(void) asm("cmability_reset_and_init");
void cmability_reset_and_init(void) { cm_ability_work = 0; Tz__CmAbility__Init(); }
}  // namespace n00276fe8

// 00277008 (was src/anon/tiny.cpp)
namespace n00277008 {
void Tz__CmAbility__Exit(void*) asm("_Z19Tz__CmAbility__ExitPv");
/*TARGET 00277008*/
// 0x002677d8: definition moved into src/anon/unit_00265580.cpp
void cmability_bd_exit(BD_VALUE* bd) asm("_Z17cmability_bd_exitP8BD_VALUE");
// 0x002677d8: definition moved into src/anon/unit_00265580.cpp
void cmability_bd_exit(BD_VALUE* bd) { Tz__CmAbility__Exit(bd); }
}  // namespace n00277008

// 00277020 (was src/anon/batch_w1589.cpp)
namespace n00277020 {
s32 func_00103570(void) asm("func_00103570");
void* func_001063c0(s32, s32) asm("func_001063c0");
void memset(void*, s32, s32) asm("memset");
struct W1589En { u8 x[2]; s8 a; u8 y[2]; s8 b; u8 z[2]; };
struct W1589S { u8 pad[4]; u16 h4; u8 pad6; s8 n; u8 p8[4]; W1589En e[1]; };
/* union with a u16 member: the original reloads the pointer after each u16 store */
union W1589G { W1589S* p; void* v; u16 h; s8 c; };
extern W1589G cm_ability_work asm("cm_ability_work");
// Allocates and clears the camp ability page work area, once.
/*TARGET 00277020*/
void Tz__CmAbility__Init(void) asm("Tz__CmAbility__Init");
void Tz__CmAbility__Init(void)
{
    if (cm_ability_work.v == 0) {
        cm_ability_work.v = func_001063c0(668, func_00103570());
    }
    memset(cm_ability_work.v, 0, 668);
}
}  // namespace n00277020

// 00277070 (was src/anon/tiny_auto80_queue.cpp)
namespace n00277070 {
extern u32 cm_ability_work asm("cm_ability_work");
u32 func_00106420(...) asm("func_00106420");
// Ability menu exit: frees its work memory.
/*TARGET 00277070*/
void Tz__CmAbility__Exit(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z19Tz__CmAbility__Exitjjjjjjjj");
void Tz__CmAbility__Exit(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = cm_ability_work;
    r4 = r15;
    if (r15 != 0u) {
        ((void(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
        cm_ability_work = 0u;
    }
}
}  // namespace n00277070

// 002770a8 (was src/tozawa/cmenu_stat.cpp)
namespace n002770a8 { // method 002770a8
// 0x00267270: definition moved into src/anon/unit_00265580.cpp

extern "C" u32 func_00287bc0(...) asm("func_00287bc0");
u32 func_00287db0(...) asm("func_00287db0");
void func_00256e80(...) asm("func_00256e80");
void Tz__CmAbility__FadeOutSelList(...) asm("Tz__CmAbility__FadeOutSelList");
void cmability_fade_out_list(...) asm("cmability_fade_out_list");
void Tz__CmAbility__FadeOutAbilityList(...) asm("Tz__CmAbility__FadeOutAbilityList");
void cmability_fade_out_sub_win(...) asm("cmability_fade_out_sub_win");
/*TARGET 002770a8*/
// 0x002674f8: definition moved into src/anon/unit_00265580.cpp

void Tz_CmStat_FadeOutAll() asm("Tz__CmAbility__FadeOutAll");
void Tz_CmStat_FadeOutAll() {
    u32 mode = func_00287bc0();
    if ((u32)(mode - 15) >= 5) {
        return;
    }

    Tz__CmAbility__FadeOutSelList();
    cmability_fade_out_list(1);
    Tz__CmAbility__FadeOutAbilityList();

    if (func_00287db0() != 0) {
        func_00256e80();
    }

    if (func_00287db0() == 0) {
        return;
    }

    func_00256e80();
    cmability_fade_out_sub_win();
}
}  // Tz

// 00277128 (was src/tozawa/cmenu_ability.cpp)
namespace n00277128 { // method 00277128
u32 func_00287bc0() asm("func_00287bc0");
void Tz__CmAbility__LeaveSelList() asm("Tz__CmAbility__LeaveSelList");
void cmability_leave_list(u32) asm("cmability_leave_list");
void Tz__CmAbility__LeaveAbilityList() asm("Tz__CmAbility__LeaveAbilityList");
void func_00256ea8() asm("func_00256ea8");
// Pause menu abilities page: if one of its screen modes is active, closes the selection
// list, the ability list and the page.
/*TARGET 00277128*/
void Tz_CmAbility_LeaveAll() asm("_ZN2Tz9CmAbility8LeaveAllEv");
void Tz_CmAbility_LeaveAll() {
    if ((u32)(func_00287bc0() - 15u) >= 5u) {
        return;
    }
    Tz__CmAbility__LeaveSelList();
    cmability_leave_list(1u);
    Tz__CmAbility__LeaveAbilityList();
    func_00256ea8();
}
}  // Tz

// 00277178 (was src/anon/batch_w269.cpp)
namespace n00277178 {
union PU269 { u8* p; u16 h; u8 c; };
// 0x0019dbc0: definition moved into src/anon/unit_0019ba60.cpp

extern PU269 cm_ability_work asm("cm_ability_work");
extern s32 cm_top_party_info asm("cm_top_party_info");
u8* func_002570e0(void) asm("func_002570e0");
void func_0028fb28(s32, u16) asm("func_0028fb28");
void func_00257050(s32, s32, s32) asm("func_00257050");
s32 func_00257070(s32) asm("func_00257070");
void Tz__CmAbility__SetupTop(s32) asm("Tz__CmAbility__SetupTop");
u16 func_002813b8(void) asm("func_002813b8");
s32 cmability_count_type_bits(void) asm("cmability_count_type_bits");
s32 func_00281100(s32) asm("func_00281100");
s32 func_0027aa78(void) asm("func_0027aa78");
s32 func_00281140(s32, s32) asm("func_00281140");
void func_0028fb68(s32, s32) asm("func_0028fb68");
void Tz__CmAbility__GetAbilityInfo(void) asm("Tz__CmAbility__GetAbilityInfo");
void Tz__CmAbility__SetupSel(void) asm("Tz__CmAbility__SetupSel");
// Camp menu abilities: sets up the ability page for party member `a1`, coming from the
// equip page `a0` (15 goes to the top setup). Stores the member's ability data and
// count, updates the menu selection and builds the ability list.
/*TARGET 00277178*/
void Tz__CmAbility__SetupFromEquip(s32 a0, s32 a1) asm("Tz__CmAbility__SetupFromEquip");
void Tz__CmAbility__SetupFromEquip(s32 a0, s32 a1) {
    func_0028fb28(0, ((u16*)func_002570e0())[27]);
    func_00257050(0, 1, 0);
    if (a0 == 15) {
        Tz__CmAbility__SetupTop(a1);
        return;
    }
    PU269* p = (PU269*)cm_ability_work.p;
    p->h = func_002813b8();
    u8* q = cm_ability_work.p;
    s32 r = cmability_count_type_bits();
    q[6] = r + func_00281100(cm_top_party_info);
    if (func_0027aa78()) *(u16*)cm_ability_work.p |= 0x80;
    if (a1) a1 += cmability_count_type_bits();
    if (func_00257070(15) != a1) {
        func_00257050(16, 0, 0);
        func_00257050(15, a1, 0);
    }
    if (a1) a1 -= cmability_count_type_bits();
    func_0028fb68(1, func_00281140(cm_top_party_info, a1));
    Tz__CmAbility__GetAbilityInfo();
    Tz__CmAbility__SetupSel();
}
}  // namespace n00277178

// .rodata 0x373d3c-0x373db0: Jiminy tables that old code reads as extern D_
extern const u32 R_00373d3c[1] asm("D_00373d3c") __attribute__((aligned(4))) = { 0x0 };
extern const u32 R_00373d40[4] asm("D_00373d40") __attribute__((aligned(4))) = { 0x200001, 0x1f001e, 0x1d, 0x0 };
extern const u32 R_00373d50[2] asm("D_00373d50") __attribute__((aligned(4))) = { 0x20000, 0x1 };
extern const u32 R_00373d58[2] asm("D_00373d58") __attribute__((aligned(4))) = { 0x50003, 0x4 };
extern const u32 R_00373d60[2] asm("jiminy_parent_seq_table0") __attribute__((aligned(4))) = { 0x970099, 0x98 };
extern const u32 R_00373d68[2] asm("jiminy_parent_seq_table1") __attribute__((aligned(4))) = { 0x9a0096, 0x98 };
extern const u32 R_00373d70[2] asm("D_00373d70") __attribute__((aligned(4))) = { 0x2f622f60, 0x2f61 };
extern const u32 R_00373d78[2] asm("D_00373d78") __attribute__((aligned(4))) = { 0x890087, 0x88 };
extern const u32 R_00373d80[2] asm("D_00373d80") __attribute__((aligned(4))) = { 0x250023, 0x24 };
extern const u32 R_00373d88[6] asm("jiminy_scr_bar_seq_table") __attribute__((aligned(4))) = { 0x8b0001, 0x8c008a, 0x8b0001, 0x8c008a, 0x8b0001, 0x8c008a };
extern const u32 R_00373da0[4] asm("jiminy_font_color_seq_table") __attribute__((aligned(4))) = { 0x8e0094, 0x930095, 0x8f0090, 0x8d };
