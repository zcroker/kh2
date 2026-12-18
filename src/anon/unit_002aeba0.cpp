/*
 * System overview: the puzzle page of Jiminy's Journal (Tz::JmPuzzle), control part.
 * What it does in the game: sets up the puzzle list page, runs the control function of the current
 *   mode (top, select, game, tutorial) each frame, moves the list cursor, opens a puzzle or goes
 *   back, and destroys the page on exit.
 * Main functions: Tz::JmPuzzle::SetupTop, Control, CtrlTop, Exit, jmpuzzle_leave_on_puzzle_mode.
 * Globals: jm_puzzle_work, jm_puzzle_cursor, jm_puzzle_image_info, jiminy_item_image.
 * Connections: Tz::Jiminy, Tz::JmTreasure, Tz::Select and the other JmPuzzle units.
 */
// Linked unit 0x002aeba0-0x002af418 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "../harata/libdk/sprite_obj.h"
#include <stdarg.h>
#include "../tozawa/jm_newinfo.hpp"
#include "../tozawa/jm_complete.hpp"
#include "../tozawa/jm_puzzle.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"

// 002aeba0 (was src/anon/batch_w268.cpp)
namespace n002aeba0 {
struct W268VObj { void (**vt)(W268VObj*); };
extern void* jm_puzzle_work asm("jm_puzzle_work");
extern u8* jm_puzzle_cursor asm("jm_puzzle_cursor");
extern void* jm_puzzle_image_info asm("jm_puzzle_image_info");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
void func_0023f848(void*) asm("func_0023f848");
void func_00106420(void*) asm("func_00106420");
void func_00106450(void*) asm("func_00106450");
void dk__Sprite__dtor_2(void*) asm("dk__Sprite__dtor_2");
void dk__Sprite__dtor(void*) asm("dk__Sprite__dtor");
void func_00239870(void*) asm("func_00239870");
void Tz__ItemPicDraw__Exit(void) asm("Tz__ItemPicDraw__Exit");
// Leaves the Journal Puzzle page: destroys its sprites and 2D objects and the item
// picture drawer.
void Tz__JmPuzzle__Exit(void) asm("Tz__JmPuzzle__Exit");
void Tz__JmPuzzle__Exit(void)
{
    void* lf = jm_puzzle_work;
    if (lf) {
        func_0023f848(lf);
        func_00106420(lf);
        jm_puzzle_work = 0;
    }
    u8* p = jm_puzzle_cursor;
    if (p) {
        dk__Sprite__dtor_2(p + 24212);
        dk__Sprite__dtor_2(p + 23776);
        dk__Sprite__dtor_2(p + 23340);
        dk__Sprite__dtor_2(p + 22904);
        dk__Sprite__dtor_2(p + 22468);
        dk__Sprite__dtor_2(p + 22032);
        dk__Sprite__dtor(p + 21624);
        dk__Sprite__dtor(p + 21216);
        dk__Sprite__dtor(p + 20808);
        if (p + 19992) {
            u8* e = p + 20808;
        top1:
            if (p + 19992 == e) goto out1;
            e -= 408;
            ((W268VObj*)e)->vt[3]((W268VObj*)e);
            goto top1;
        out1:;
        }
        u8* e2 = p + 19584;
        ((DkSprite*)e2)->vt = (u32*)dk_sprite_vtable;
        func_00239870(p + 19608);
        ((DkSprite*)e2)->vt = (u32*)dk_obj2d_vtable;
        if (p) {
            u8* e = e2;
        top2:
            if (p == e) goto out2;
            e -= 408;
            ((W268VObj*)e)->vt[3]((W268VObj*)e);
            goto top2;
        out2:;
        }
        func_00106420(p);
        jm_puzzle_cursor = 0;
    }
    if (jm_puzzle_image_info) {
        func_00106450(jm_puzzle_image_info);
        jm_puzzle_image_info = 0;
    }
    Tz__ItemPicDraw__Exit();
}
}  // namespace n002aeba0

// 002aece8 (was src/anon/misc_2.cpp)
namespace n002aece8 {
void Tz__JmPuzzle__FadeOutAll(void* self) asm("_Z24Tz__JmPuzzle__FadeOutAllPv");
void Tz__JmPuzzle__FadeOutAll(void* self) {}
}  // namespace n002aece8

// 002aecf0 (was src/anon/auto80_199_queue.cpp)
namespace n002aecf0 {
// In the Journal puzzle modes, hides the puzzle page (when `a0` is set) and its sequence
// table.
u32 jmpuzzle_leave_on_puzzle_mode(u32 a0) asm("_Z29jmpuzzle_leave_on_puzzle_modej");
u32 jmpuzzle_leave_on_puzzle_mode(u32 a0) {
    u32 s0 = a0 & 0xff;
    u32 v0 = func_00287bc0();

    if ((u32)(v0 - 27) < 4 || v0 == 33 || v0 == 32 || v0 == 31) {
        if (s0 != 0) {
            Tz__JmPuzzle__LeaveAll();
        }
        func_00274ac8();
        return Tz__JmPuzzle__LeaveSeqTbl();
    }

    return v0;
}
}  // namespace n002aecf0

// 002aed60 (was src/anon/batch_w2410_gnsa_nogcse.cpp)
namespace n002aed60 {
void Tz__UnitLoad__Exit(void) asm("Tz__UnitLoad__Exit");
void Tz__UnitLoad__Init(s32) asm("Tz__UnitLoad__Init");
void unitload_init_buffers(void) asm("unitload_init_buffers");
s32 func_00276348(void) asm("func_00276348");
s32 func_002766d0(void) asm("func_002766d0");
s32 Tz__SelHist__isExist(s32) asm("Tz__SelHist__isExist");
void Tz__SelHist__Create(s32, s32, s32) asm("Tz__SelHist__Create");
void func_002aeb28(void) asm("func_002aeb28");
void Tz__Jiminy__CreateCover(void) asm("Tz__Jiminy__CreateCover");
void func_0028d8c0(s32, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
void func_00139620(s32) asm("func_00139620");
void func_0028dcc0(s32, s32) asm("func_0028dcc0");
s32 func_0023aa78(s32) asm("func_0023aa78");
void Tz__Select__SetItem(s32, s32, s32, s32, s32, s32, s16*, s16*) asm("Tz__Select__SetItem");
s32 func_002891b8(s32, s32) asm("func_002891b8");
void func_00138c68(s32, s32, s32) asm("func_00138c68");
void func_001395f8(s32) asm("func_001395f8");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 func_00276608(s32) asm("func_00276608");
void Tz__Select__SetCurrent(s32, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void Tz__Select__SetSelectMax(s32, s32) asm("Tz__Select__SetSelectMax");
void Tz__Select__SetSelectTop(s32, s32) asm("Tz__Select__SetSelectTop");
void Tz__Select__SetPageMode(s32, s32) asm("Tz__Select__SetPageMode");
void set_field28_half(s32, s32) asm("set_field28_half");
void Tz__JmPuzzle__UpdateTopList(void) asm("Tz__JmPuzzle__UpdateTopList");
void Tz__JmPuzzle__UpdateHelpMess(void) asm("Tz__JmPuzzle__UpdateHelpMess");
void func_002766b0(s32) asm("func_002766b0");
void func_00287cc0(s32) asm("func_00287cc0");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern s32 jiminy_item_seq asm("jiminy_item_seq");
extern s32 jiminy_item_image asm("jiminy_item_image");
extern s32 jiminy_layout asm("jiminy_layout");
extern s32 jiminy_list_sel asm("jiminy_list_sel");
// Sets up the Journal Puzzle top page: resets the unit loader, creates the select
// history and the cover, pictures and list rows.
void Tz__JmPuzzle__SetupTop(void) asm("Tz__JmPuzzle__SetupTop");
void Tz__JmPuzzle__SetupTop(void) {
    s16 arr[2][4];
    s32 a, b, i, j, n, sz, off, r, c;
    Tz__UnitLoad__Exit();
    Tz__UnitLoad__Init(0);
    unitload_init_buffers();
    a = func_00276348();
    b = func_002766d0();
    if (!Tz__SelHist__isExist(0)) {
        Tz__SelHist__Create(0, -1, 0);
        func_002aeb28();
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) arr[i][j] = 2;
    }
    n = tz_menu_priority - 1;
    Tz__Jiminy__CreateCover();
    {s32 z = jiminy_item_seq, y = jiminy_item_image, x = jiminy_layout;
    func_0028d8c0(b, n, z, y, x, 90, -1, 0);}
    func_00139620(b);
    func_0028dcc0(b, a);
    sz = func_0023aa78(b + 0x18);
    n = tz_menu_priority;
    n++;
    c = b + 0xa998;
    off = 0;
    for (i = 0; i < 3; i++) {
        Tz__Select__SetItem(jiminy_list_sel, i, jiminy_item_seq, jiminy_item_image, jiminy_layout, -1, arr[0], arr[1]);
        r = func_002891b8(jiminy_list_sel, i);
        func_00139620(r);
        func_0028dcc0(r, b);
        func_00138c68(r, 0, off);
        off += sz;
        ((s32*)r)[0x1a4/4] = 0x60000008;
        ((s32*)r)[0x1ac/4] = 3;
        func_001395f8(r);
        func_0028d8c0(c, n, jiminy_item_seq, jiminy_item_image, jiminy_layout, 2, -1, 0);
        func_0028dcc0(c, r);
        c += 0x198;
    }
    Tz__Select__SetCurrent(jiminy_list_sel, func_00276608(func_00287bc0()), 0, -1, -1);
    Tz__Select__SetSelectMax(jiminy_list_sel, 3);
    Tz__Select__SetSelectTop(jiminy_list_sel, 0);
    Tz__Select__SetPageMode(jiminy_list_sel, 1);
    set_field28_half(jiminy_list_sel, 10);
    Tz__JmPuzzle__UpdateTopList();
    Tz__JmPuzzle__UpdateHelpMess();
    func_002766b0(1);
    func_00287cc0(0);
}
}  // namespace n002aed60

// 002af010 (was src/anon/batch_w1591.cpp)
namespace n002af010 {
s32 func_00287bc0() asm("func_00287bc0");
void Tz__JmPuzzle__CtrlTop() asm("Tz__JmPuzzle__CtrlTop");
void Tz__JmPuzzle__CtrlSel() asm("Tz__JmPuzzle__CtrlSel");
void Tz__JmPuzzle__CtrlGame() asm("Tz__JmPuzzle__CtrlGame");
void Tz__JmPuzzle__CtrlTutorial() asm("Tz__JmPuzzle__CtrlTutorial");
void Tz__JmPuzzle__CtrlItemGet() asm("Tz__JmPuzzle__CtrlItemGet");
void Tz__JmTreasure__CtrlPieceInfo() asm("Tz__JmTreasure__CtrlPieceInfo");
// Journal puzzle screen: runs the control function for the current menu mode (top,
// select, game, tutorial, item get, piece info).
void Tz__JmPuzzle__Control(void) asm("Tz__JmPuzzle__Control");
void Tz__JmPuzzle__Control(void) {
    switch (func_00287bc0()) {
    case 27: Tz__JmPuzzle__CtrlTop(); return;
    case 28: Tz__JmPuzzle__CtrlSel(); return;
    case 29: Tz__JmPuzzle__CtrlGame(); return;
    case 30: case 31: Tz__JmPuzzle__CtrlTutorial(); return;
    case 32: Tz__JmPuzzle__CtrlItemGet(); return;
    case 33: Tz__JmTreasure__CtrlPieceInfo(); return;
    }
}
}  // namespace n002af010

// 002af0a0 (was src/anon/batch_w1613.cpp)
namespace n002af0a0 {
s32 func_00287cd0(void) asm("func_00287cd0");
s32 func_002891e8(s32) asm("func_002891e8");
s32 func_00289310(s32) asm("func_00289310");
s32 func_00242848(s32) asm("func_00242848");
void Tz__Jiminy__LoadData(s32) asm("Tz__Jiminy__LoadData");
void Tz__Jiminy__SetLoopMainFrame(void) asm("Tz__Jiminy__SetLoopMainFrame");
void Tz__Jiminy__SetParentSeqNum(s32, s32) asm("Tz__Jiminy__SetParentSeqNum");
s32 func_00276358(void) asm("func_00276358");
s32 Tz__Jiminy__isExistParent(void) asm("Tz__Jiminy__isExistParent");
s32 state_is_150(void) asm("state_is_150");
void func_002765e8(s32, s32, s32) asm("func_002765e8");
void func_002766b0(s32) asm("func_002766b0");
s32 Tz__Jiminy__isExistSeqTbl(void) asm("Tz__Jiminy__isExistSeqTbl");
void Tz__Jiminy__FadeOutHelp(void) asm("Tz__Jiminy__FadeOutHelp");
s32 func_00287bc0(void) asm("func_00287bc0");
void func_00287c00(s32) asm("func_00287c00");
void func_00287c30(void) asm("func_00287c30");
void func_00287c90(s32) asm("func_00287c90");
void func_00287cc0(s32) asm("func_00287cc0");
void func_00287da0(void) asm("func_00287da0");
s32 Tz__MenuBase__PadSE(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
void global_zero_4dwords(void) asm("global_zero_4dwords");
s32 func_00288040(void) asm("func_00288040");
s32 select_update_input(s32) asm("select_update_input");
s32 func_0028acc8(s32) asm("func_0028acc8");
void func_0028af18(s32, s32) asm("func_0028af18");
s32 func_0028b038(s32) asm("func_0028b038");
void Tz__SelHist__FadeOut(s32) asm("Tz__SelHist__FadeOut");
void func_002925c0(void) asm("func_002925c0");
s32 func_00292630(void) asm("func_00292630");
void Tz__UnitLoad__Init(s32) asm("Tz__UnitLoad__Init");
void Tz__UnitLoad__Exit(void) asm("Tz__UnitLoad__Exit");
void unitload_init_buffers(void) asm("unitload_init_buffers");
void Tz__JmCollection__Setup(void) asm("Tz__JmCollection__Setup");
void Tz__JmTreasure__SetupPieceInfo(void) asm("Tz__JmTreasure__SetupPieceInfo");
void Tz__JmPuzzle__FadeOutAll(void) asm("Tz__JmPuzzle__FadeOutAll");
void jmpuzzle_leave_on_puzzle_mode(s32) asm("jmpuzzle_leave_on_puzzle_mode");
void Tz__JmPuzzle__SetupSel(void) asm("Tz__JmPuzzle__SetupSel");
void Tz__JmPuzzle__SetupTutorial(void) asm("Tz__JmPuzzle__SetupTutorial");
void Tz__JmPuzzle__SelCheck(void) asm("Tz__JmPuzzle__SelCheck");
extern s32 jiminy_list_sel asm("jiminy_list_sel");
struct S374cb0 { s16 a; s16 b; };
extern S374cb0 D_00374cb0[] asm("D_00374cb0");
// Per-frame control of the Journal puzzle list: moves the cursor, opens a
// puzzle or goes back to the parent page.
void Tz__JmPuzzle__CtrlTop(void) asm("Tz__JmPuzzle__CtrlTop");
void Tz__JmPuzzle__CtrlTop(void)
{
    s32 sel = select_update_input(jiminy_list_sel);
    s32 st = func_00287cd0();
    func_00287bc0();
    if (st == 2) {
        if (Tz__Jiminy__isExistParent() || func_0028acc8(jiminy_list_sel) || Tz__Jiminy__isExistSeqTbl()) {
            if (sel != -1) {
                menu_pad_mask_add(0);
                jmpuzzle_leave_on_puzzle_mode(1);
            }
            return;
        }
        if (func_00292630()) return;
        jmpuzzle_leave_on_puzzle_mode(1);
        func_00287c30();
        s32 k = func_00287bc0();
        func_0028af18(jiminy_list_sel, 115);
        Tz__Jiminy__SetParentSeqNum(func_00276358(), 0);
        switch (k) {
        case 13:
            Tz__Jiminy__LoadData(13);
            func_002925c0();
            func_002766b0(0);
            Tz__UnitLoad__Exit();
            Tz__UnitLoad__Init(1);
            unitload_init_buffers();
            Tz__JmCollection__Setup();
            return;
        case 33: Tz__JmTreasure__SetupPieceInfo(); return;
        case 31: Tz__JmPuzzle__SetupTutorial(); return;
        case 28: Tz__JmPuzzle__SetupSel(); return;
        }
        return;
    }
    if ((sel != -1 || func_00289310(jiminy_list_sel)) && !state_is_150()) {
        Tz__Jiminy__SetParentSeqNum(0, 2);
        Tz__Jiminy__SetLoopMainFrame();
    }
    if (st == 0 && state_is_150()) func_00287c90(1);
    if (func_00242848(Tz__MenuBase__PadSE(sel, func_00289310(jiminy_list_sel), 1, (s32)Tz__JmPuzzle__SelCheck, 1)) == 0) {
        switch (sel) {
        case -1: break;
        case -4: {
            s32 a = func_00287bc0();
            s32 b = func_002891e8(jiminy_list_sel);
            func_002765e8(a, b, func_0028b038(jiminy_list_sel));
            func_00287da0();
            break;
        }
        case -2: {
            Tz__SelHist__FadeOut(0);
            Tz__JmPuzzle__FadeOutAll();
            Tz__Jiminy__FadeOutHelp();
            Tz__Jiminy__SetParentSeqNum(1, 1);
            func_00287c00(13);
            func_00287cc0(2);
            s32 a = func_00287bc0();
            s32 b = func_002891e8(jiminy_list_sel);
            func_002765e8(a, b, func_0028b038(jiminy_list_sel));
            break;
        }
        default: {
            Tz__JmPuzzle__FadeOutAll();
            Tz__Jiminy__FadeOutHelp();
            Tz__Jiminy__SetParentSeqNum(0, 1);
            func_00287c00(D_00374cb0[sel].b);
            func_00287cc0(2);
            s32 a = func_00287bc0();
            s32 b = func_002891e8(jiminy_list_sel);
            func_002765e8(a, b, func_0028b038(jiminy_list_sel));
            break;
        }
        }
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n002af0a0

