/*
 * System overview: the Journal puzzle board and puzzle tutorial (Tz::JmPuzzle, second part).
 * What it does in the game: sets up the puzzle game page from the image info, runs the board each
 *   frame (pad input to move around and place pieces) and sets up the puzzle tutorial page.
 * Main functions: Tz__JmPuzzle__SetupGame, CtrlGame, SetupTutorial.
 * Globals: jiminy_list_sel, jiminy_item_seq, jiminy_item_image, tz_menu_priority.
 * Connections: the rest of the puzzle page (unit_002b0950.cpp).
 */
// Linked unit (see linked_units.tsv).
#include "../common/types.h"
#include <stdarg.h>
#include "../harata/libdk/sprite_obj.h"
#include "jm_puzzle_work.hpp"

// 002af748 (was src/anon/batch_wcx2.cpp)
namespace n002af748 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));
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
// 0x0029ba88: definition moved into src/anon/unit_0029ba88.cpp

// ---- 002af748
struct Win2af { u8 pad[486]; u16 flags; };
extern void* jiminy_list_sel asm("jiminy_list_sel");
Win2af* func_002a9d68(void) asm("func_002a9d68");
s32 select_update_input(void* s) asm("select_update_input");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 func_00287c10(void) asm("func_00287c10");
s32 Tz__Jiminy__isExistParent(void) asm("Tz__Jiminy__isExistParent");
s32 func_0028acc8_f748(void* s) asm("func_0028acc8");
s32 Tz__Jiminy__isExistSeqTbl(void) asm("Tz__Jiminy__isExistSeqTbl");
void menu_pad_mask_add(s32 a) asm("menu_pad_mask_add");
void jmpuzzle_leave_on_puzzle_mode(s32 a) asm("jmpuzzle_leave_on_puzzle_mode");
void func_00287c30(void) asm("func_00287c30");
void func_0028af18_f748(void* s, u32 a) asm("func_0028af18");
s32 func_00276358(void) asm("func_00276358");
void Tz__Jiminy__SetParentSeqNum(s32 a, s32 b) asm("Tz__Jiminy__SetParentSeqNum");
void Tz__JmPuzzle__SetupTop(void) asm("Tz__JmPuzzle__SetupTop");
void Tz__JmPuzzle__SetupGame(void) asm("Tz__JmPuzzle__SetupGame");
void Tz__JmPuzzle__SetupTutorial(void) asm("Tz__JmPuzzle__SetupTutorial");
s32 func_00289310_f748(void* s) asm("func_00289310");
s32 state_is_150(void) asm("state_is_150");
// state_is_150
void Tz__Jiminy__SetLoopMainFrame(void) asm("Tz__Jiminy__SetLoopMainFrame");
void func_00287c90(s32 a) asm("func_00287c90");
void func_002b3b78_x5147(void) asm("Tz__JmPuzzle__SelCheck");
s32 func_00287df0_f748(s32 a, s32 b, s32 c, void (*d)(void), s32 e) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32 a) asm("func_00242848");
void Tz__SelHist__FadeOut(s32 a) asm("Tz__SelHist__FadeOut");
// record884_refresh_by_index
void Tz__JmPuzzle__FadeOutAll(void) asm("Tz__JmPuzzle__FadeOutAll");
void Tz__Jiminy__FadeOutHelp(void) asm("Tz__Jiminy__FadeOutHelp");
void func_00287c00(s32 m) asm("func_00287c00");
void func_00287cc0(s32 s) asm("func_00287cc0");
s32 func_002891e8_f748(void* s) asm("func_002891e8");
s32 func_0028b038(void* s) asm("func_0028b038");
void func_002765e8(s32 a, s32 b, s32 c) asm("func_002765e8");
void func_00287da0(void) asm("func_00287da0");
s32 jmpuzzle_nth_flagged_index(s32 a) asm("jmpuzzle_nth_flagged_index");
void Tz__JmPuzzle__RequestGraLoad(s32 a) asm("Tz__JmPuzzle__RequestGraLoad");
s32 func_00288040(void) asm("func_00288040");
void global_zero_4dwords(void) asm("global_zero_4dwords");
/*TARGET 002af748*/
// global_zero_4dwords

void Tz__JmPuzzle__CtrlSel(void) asm("Tz__JmPuzzle__CtrlSel");
// global_zero_4dwords

void Tz__JmPuzzle__CtrlSel(void) {
    Win2af* w = func_002a9d68();
    s32 cur = select_update_input(jiminy_list_sel);
    s32 st = func_00287cd0();
    func_00287bc0();
    if (st == 2) {
        s32 next = func_00287c10();
        if (Tz__Jiminy__isExistParent() || func_0028acc8_f748(jiminy_list_sel) || Tz__Jiminy__isExistSeqTbl()) {
            if (cur == -1) return;
            menu_pad_mask_add(0);
            jmpuzzle_leave_on_puzzle_mode(next != 29);
            return;
        }
        jmpuzzle_leave_on_puzzle_mode(next != 29);
        func_00287c30();
        s32 mode = func_00287bc0();
        func_0028af18_f748(jiminy_list_sel, 115);
        Tz__Jiminy__SetParentSeqNum(func_00276358(), 0);
        switch (mode) {
        case 27: Tz__JmPuzzle__SetupTop(); break;
        case 29: Tz__JmPuzzle__SetupGame(); break;
        case 30: Tz__JmPuzzle__SetupTutorial(); break;
        }
        return;
    }
    if (cur != -1 || func_00289310_f748(jiminy_list_sel)) {
        if (!state_is_150()) {  // state_is_150
            Tz__Jiminy__SetParentSeqNum(0, 2);
            Tz__Jiminy__SetLoopMainFrame();
        }
    }
    if (st == 0 && state_is_150()) func_00287c90(1);  // state_is_150
    if (!func_00242848(func_00287df0_f748(cur, func_00289310_f748(jiminy_list_sel), 1, func_002b3b78_x5147, 1))) {
        switch (cur) {
        case -2: {
            Tz__SelHist__FadeOut(1);  // record884_refresh_by_index
            Tz__JmPuzzle__FadeOutAll();
            Tz__Jiminy__FadeOutHelp();
            Tz__Jiminy__SetParentSeqNum(1, 1);
            func_00287c00(27);
            func_00287cc0(2);
            s32 m = func_00287bc0();
            s32 a = func_002891e8_f748(jiminy_list_sel);
            func_002765e8(m, a, func_0028b038(jiminy_list_sel));
            break;
        }
        case -4: {
            s32 m = func_00287bc0();
            s32 a = func_002891e8_f748(jiminy_list_sel);
            func_002765e8(m, a, func_0028b038(jiminy_list_sel));
            func_00287da0();
            break;
        }
        case -1:
            break;
        default: {
            Tz__JmPuzzle__FadeOutAll();
            Tz__Jiminy__FadeOutHelp();
            Tz__Jiminy__SetParentSeqNum(0, 1);
            func_00287cc0(2);
            s32 m = func_00287bc0();
            s32 a = func_002891e8_f748(jiminy_list_sel);
            func_002765e8(m, a, func_0028b038(jiminy_list_sel));
            if (w->flags & 1) {
                func_00287c00(29);
                Tz__JmPuzzle__RequestGraLoad(jmpuzzle_nth_flagged_index(func_002891e8_f748(jiminy_list_sel)));
            } else {
                func_00287c00(30);
            }
            break;
        }
        }
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n002af748

// 002afaf0 (was src/anon/batch_w3694_gnsa.cpp)
namespace n002afaf0 {
struct S638 { u8 pad[28]; s16 a[2]; s16 b[2]; s16 c; s16 d; u8 pad2[4]; s32 f44; s32 f48; u32 flags; };
struct Obj { union { u32 w; s16 h; }; u8 sub[4]; };
union U638 { S638* p; s16 h; u32 w; u8 c; };
s32 func_00276348(void) asm("func_00276348");
s32 func_002766d0(void) asm("func_002766d0");
Obj* Tz__JmPuzzle__GetImageInfo(s32) asm("Tz__JmPuzzle__GetImageInfo");
void jmpuzzle_set_piece_flg_current(s32) asm("jmpuzzle_set_piece_flg_current");
void Tz__Jiminy__CreateCover(void) asm("Tz__Jiminy__CreateCover");
void func_0028d8c0(s32, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
void func_0028d980(s32, s32, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d980");
void func_00139620(s32) asm("func_00139620");
void func_0028dcc0(s32, s32) asm("func_0028dcc0");
s32 func_0023aa98(s32) asm("func_0023aa98");
void func_00138c68(s32, s32, s32) asm("func_00138c68");
void func_001395f8(s32) asm("func_001395f8");
s32 jmpuzzle_get_image_help_msg(void) asm("jmpuzzle_get_image_help_msg");
s32 YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
void jm_puzzle_show_piece_name(void) asm("jm_puzzle_show_piece_name");
void Tz__JmPuzzle__UpdateGra(void) asm("Tz__JmPuzzle__UpdateGra");
void Tz__JmPuzzle__UpdateHelpMess(void) asm("Tz__JmPuzzle__UpdateHelpMess");
void func_002766b0(s32) asm("func_002766b0");
void func_00287cc0(s32) asm("func_00287cc0");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern s32 jiminy_item_seq asm("jiminy_item_seq");
extern s32 jiminy_item_image asm("jiminy_item_image");
extern s32 jiminy_layout asm("jiminy_layout");
extern U638 jm_puzzle_work asm("jm_puzzle_work");
extern s32 jm_puzzle_cursor asm("jm_puzzle_cursor");
extern s8 jm_puzzle_grid_layout_table[2][4] asm("jm_puzzle_grid_layout_table");
extern s16 D_00374cc0[2] asm("D_00374cc0");
// Sets up the Journal puzzle game page: reads the image info, sets the current piece
// flags and creates the cover, pictures and text.
/*TARGET 002afaf0*/
void Tz__JmPuzzle__SetupGame(void) asm("Tz__JmPuzzle__SetupGame");
void Tz__JmPuzzle__SetupGame(void) {
    s32 a, b, i, n, n1, q, r, attr;
    Obj* o;
    a = func_00276348();
    b = func_002766d0();
    o = Tz__JmPuzzle__GetImageInfo(-1);
    jmpuzzle_set_piece_flg_current(-1);
    for (i = 0; i < 2; i++) {
        jm_puzzle_work.p->a[i] = 0;
        jm_puzzle_work.p->b[i] = 0;
    }
    jm_puzzle_work.p->c = jm_puzzle_grid_layout_table[(o->w >> 27) & 1][0];
    attr = 0x60000008;
    jm_puzzle_work.p->d = jm_puzzle_grid_layout_table[(o->w >> 27) & 1][1];
    jm_puzzle_work.p->flags &= ~0x400;
    jm_puzzle_work.p->flags &= ~0x800;
    jm_puzzle_work.p->flags &= ~0x3000;
    { S638* p = jm_puzzle_work.p; p->f44 = 0; p->f48 = 0; }
    n = tz_menu_priority;
    Tz__Jiminy__CreateCover();
    n1 = n - 1;
    func_0028d8c0(b, n1, jiminy_item_seq, jiminy_item_image, jiminy_layout, 112, -1, 0);
    n1 = n + 1;
    func_00139620(b);
    func_0028dcc0(b, a);
    q = jm_puzzle_cursor + 21216;
    func_0028d8c0(q, n1, jiminy_item_seq, jiminy_item_image, jiminy_layout, D_00374cc0[(o->w >> 27) & 1], -1, 0);
    func_00139620(q);
    func_0028dcc0(q, a);
    r = jm_puzzle_cursor + 22032;
    func_0028d980(r, n1, jiminy_item_seq, jiminy_item_image, jiminy_layout, 2, -1, -1, 0);
    func_00139620(r);
    func_0028dcc0(r, b);
    ((DkSpriteMessage*)r)->font_type = 3;
    ((DkSpriteMessage*)r)->color = attr;
    func_001395f8(r);
    ((DkSpriteMessage*)r)->text = (s32)o->sub;
    r = jm_puzzle_cursor + 22468;
    func_0028d980(r, n1, jiminy_item_seq, jiminy_item_image, jiminy_layout, 2, -1, -1, 0);
    func_00139620(r);
    func_0028dcc0(r, b);
    func_00138c68(r, 0, func_0023aa98(b + 24));
    ((DkSpriteMessage*)r)->font_type = 3;
    ((DkSpriteMessage*)r)->color = attr;
    func_001395f8(r);
    ((DkSpriteMessage*)r)->text = YS__MESSAGE__Get(jmpuzzle_get_image_help_msg());
    if (o->w & 0x4000000) jm_puzzle_show_piece_name();
    Tz__JmPuzzle__UpdateGra();
    Tz__JmPuzzle__UpdateHelpMess();
    func_002766b0(1);
    func_00287cc0(0);
}
}  // namespace n002afaf0

// 002afe18 (was src/anon/batch_w1586_g.cpp)
namespace n002afe18 {
void func_00287cc0(s32) asm("func_00287cc0");
extern s32 jiminy_list_sel asm("jiminy_list_sel");
// 0x002acc98: definition moved into src/anon/unit_002a99c8.cpp
s32 func_00242848(s32) asm("func_00242848");
s32 Tz__Jiminy__SetLoopMainFrame() asm("Tz__Jiminy__SetLoopMainFrame");
s32 Tz__Jiminy__SetParentSeqNum(s32, s32) asm("Tz__Jiminy__SetParentSeqNum");
s32 func_00276358() asm("func_00276358");
s32 Tz__Jiminy__isExistParent() asm("Tz__Jiminy__isExistParent");
s32 state_is_150() asm("state_is_150");
s32 func_002765e8(s32, s32, s32) asm("func_002765e8");
s32 func_00276608(s32) asm("func_00276608");
s32 Tz__Jiminy__isExistSeqTbl() asm("Tz__Jiminy__isExistSeqTbl");
s32 Tz__Jiminy__FadeOutHelp() asm("Tz__Jiminy__FadeOutHelp");
s32 func_00287bc0() asm("func_00287bc0");
s32 func_00287bd0(s32, s32) asm("func_00287bd0");
s32 func_00287c00(s32) asm("func_00287c00");
s32 func_00287c30() asm("func_00287c30");
s32 func_00287c90(s32) asm("func_00287c90");
s32 func_00287cd0() asm("func_00287cd0");
s32 func_00287da0() asm("func_00287da0");
s32 menu_pad_mask_add(s32) asm("menu_pad_mask_add");
s32 global_zero_4dwords() asm("global_zero_4dwords");
s32 func_00288040() asm("func_00288040");
s32 func_002891e8(s32) asm("func_002891e8");
s32 func_0028b038(s32) asm("func_0028b038");
s32 Tz__JmPuzzle__FadeOutAll() asm("Tz__JmPuzzle__FadeOutAll");
s32 jmpuzzle_leave_on_puzzle_mode(s32) asm("jmpuzzle_leave_on_puzzle_mode");
void Tz__JmPuzzle__SetupSel(void) asm("Tz__JmPuzzle__SetupSel");
s32 Tz__JmPuzzle__SetupGame() asm("Tz__JmPuzzle__SetupGame");
s32 Tz__JmPuzzle__SetupTutorial() asm("Tz__JmPuzzle__SetupTutorial");
s32 Tz__JmPuzzle__CtrlPad() asm("Tz__JmPuzzle__CtrlPad");
s32 jm_puzzle_sel_pad_action(s32) asm("jm_puzzle_sel_pad_action");
s32 Tz__JmPuzzle__PieceRot(s32) asm("Tz__JmPuzzle__PieceRot");
s32 Tz__JmPuzzle__PieceSel(s32) asm("Tz__JmPuzzle__PieceSel");
s32 Tz__JmPuzzle__ChangeImage(s32) asm("Tz__JmPuzzle__ChangeImage");
s32 Tz__JmPuzzle__SetupItemGet() asm("Tz__JmPuzzle__SetupItemGet");
s32 jm_puzzle_cleanup_when_gone() asm("jm_puzzle_cleanup_when_gone");
s32 jmpuzzle_nth_flagged_index(s32) asm("jmpuzzle_nth_flagged_index");
s32 Tz__JmPuzzle__RequestGraLoad(s32) asm("Tz__JmPuzzle__RequestGraLoad");
s32 Tz__JmPuzzle__UpdateGra() asm("Tz__JmPuzzle__UpdateGra");
s32 Tz__JmPuzzle__LeaveAll() asm("Tz__JmPuzzle__LeaveAll");
s32 func_002b2c80() asm("func_002b2c80");
s32 jmpuzzle_any_obj_exists() asm("jmpuzzle_any_obj_exists");
s32 Tz__JmPuzzle__UpdateCursor(s32) asm("Tz__JmPuzzle__UpdateCursor");
s32 Tz__JmPuzzle__CheckComplete() asm("Tz__JmPuzzle__CheckComplete");
extern JmPuzzleWork* jm_puzzle_work asm("jm_puzzle_work");
// Per-frame control of the Journal puzzle board: reads the pad to move around
// the board and goes back to the puzzle list when the player leaves.
/*TARGET 002afe18*/
void Tz__JmPuzzle__CtrlGame(void) asm("Tz__JmPuzzle__CtrlGame");
void Tz__JmPuzzle__CtrlGame(void) {
    s32 f = Tz__JmPuzzle__CtrlPad();
    s32 st = func_00287cd0();
    func_00287bc0();
    if (st == 2) {
        if (Tz__Jiminy__isExistParent() || jm_puzzle_cleanup_when_gone() || Tz__Jiminy__isExistSeqTbl()) {
            if (f) {
                menu_pad_mask_add(0);
                jmpuzzle_leave_on_puzzle_mode(1);
            }
            return;
        }
        jmpuzzle_leave_on_puzzle_mode(1);
        func_00287c30();
        s32 m = func_00287bc0();
        Tz__JmPuzzle__LeaveAll();
        Tz__Jiminy__SetParentSeqNum(func_00276358(), 0);
        switch (m) {
        case 28: Tz__JmPuzzle__SetupSel(); return;
        case 30: Tz__JmPuzzle__SetupTutorial(); return;
        case 29:
            Tz__JmPuzzle__RequestGraLoad(jmpuzzle_nth_flagged_index(func_00276608(28)));
            Tz__JmPuzzle__SetupGame();
            return;
        }
        return;
    }
    Tz__JmPuzzle__UpdateGra();
    if (f && !state_is_150()) {
        Tz__Jiminy__SetParentSeqNum(0, 2);
        Tz__Jiminy__SetLoopMainFrame();
    }
    if (st == 0 && state_is_150()) func_00287c90(1);
    if (!jmpuzzle_any_obj_exists()) f = 0;
    if (!func_00242848(jm_puzzle_sel_pad_action(f))) {
        if (f & 0xf0) {
            Tz__JmPuzzle__UpdateCursor(0);
        } else if (f & 0xc0000) {
            Tz__JmPuzzle__PieceRot(f);
        } else if (f & 0x100) {
            s32 a = func_00287bc0();
            s32 b = func_002891e8(jiminy_list_sel);
            func_002765e8(a, b, func_0028b038(jiminy_list_sel));
            func_002b2c80();
            func_00287da0();
        } else {
            s32 e = f & 8;
            if (f & 0x30008) {
                if (e && (jm_puzzle_work->flags & 0x800)) goto l48;
                Tz__JmPuzzle__FadeOutAll();
                func_002b2c80();
                if (e) {
                    Tz__Jiminy__FadeOutHelp();
                    Tz__Jiminy__SetParentSeqNum(1, 1);
                    func_00287c00(28);
                    func_00287cc0(2);
                } else {
                    Tz__JmPuzzle__ChangeImage(f);
                    Tz__Jiminy__SetParentSeqNum(((f >> 16) ^ 1) & 1, 1);
                    func_00287c00(func_00287bc0());
                    func_00287cc0(2);
                }
                goto l49;
            }
            if (f & 0x2000) {
                Tz__JmPuzzle__FadeOutAll();
                func_002b2c80();
                Tz__Jiminy__FadeOutHelp();
                Tz__Jiminy__SetParentSeqNum(0, 1);
                func_00287c00(30);
                func_00287cc0(2);
            } else if (f & 4) {
            l48:
                Tz__JmPuzzle__PieceSel(f);
            }
        }
    l49:
        if ((f & 0xc0004) && Tz__JmPuzzle__CheckComplete()) {
            func_00287bd0(32, 0);
            Tz__JmPuzzle__SetupItemGet();
        }
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n002afe18

// 002b01d8 (Jiminy menu setup; was whole asm src/anon/batch_w3939.s)
namespace n002b01d8 {
u8* jm_parent(void) asm("_ZN2Tz6Jiminy9GetParentEv");
u8* jm_seqtbl(void) asm("_ZN2Tz6Jiminy9GetSeqTblEv");
s32 mb_mode(void) asm("_ZN2Tz8MenuBase7GetModeEv");
s32 Tz__SelHist__isExist(s32) asm("Tz__SelHist__isExist");
s32 halfword_table_374cb0(s32) asm("halfword_table_374cb0");
void Tz__SelHist__Create(s32, s32, s32) asm("Tz__SelHist__Create");
void Tz__Jiminy__CreateCover(void) asm("Tz__Jiminy__CreateCover");
void pz_cfo(void*, s32, s32, s32, s32, s32, s32, s32) asm("_ZN2Tz5Pause16CreateFadeObjectEz");
void mc_create(void*, s32, s32, s32, s32, s32, s32, s32, s32) asm("_ZN2Tz10MenuCursor6CreateEz");
void obj_xyoff(void*) asm("_ZN2dk5Obj2D17getSeqPraramXYOffEv");
void mc_as(void*, void*) asm("_ZN2Tz10MenuCursor12AttachSpriteEz");
s32 yi_cr(void*) asm("_ZN2YI8SEQUENCE10GetParamCrEv");
void reset_alpha(void*) asm("_ZN2dk5Obj2D17resetSeqAlphaOnlyEv");
void Tz__Select__SetItem(s32, s32, s32, s32, s32, s32, s16*, s16*) asm("Tz__Select__SetItem");
struct Obj { u8 pad[408]; s32 x198; u8 pad2[8]; s32 x1a4; u8 pad3[4]; s32 x1ac; s32 x1b0; s32 x1b4; };
Obj* sel_item(s32, s32) asm("_ZN2Tz6Select10GetItemPtrEi");
s32 u_tail4(s32) asm("_Z16YS__MESSAGE__Getjjjj");
s32 YS__MESSAGE__count_lines(s32) asm("YS__MESSAGE__count_lines");
void Tz__Select__SetSelectMax(s32, s32) asm("Tz__Select__SetSelectMax");
void Tz__Select__SetCurrent(s32, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void Tz__Select__SetSelectTop(s32, s32) asm("Tz__Select__SetSelectTop");
void* lay_get(s32) asm("_ZN2Tz6Layout9getLayoutEv");
s32 yi_unit(void*, s32) asm("_ZN2YI6LAYOUT15GetSequenceUnitEi");
s32 yi_img(void*, s32) asm("_ZN2YI12IMAGE_FREEZE8GetImageEi");
u8* jm_scrbar(void) asm("_ZN2Tz6Jiminy15GetScrBarSeqTblEv");
void Tz__ScrollBar__Create(s32, s32, s32, s32, void*, s32, s32, s32, s32) asm("Tz__ScrollBar__Create");
void Tz__ScrollBar__SetPos(s32, s32) asm("Tz__ScrollBar__SetPos");
struct Sram { u8 pad[486]; u16 flags; };
Sram* jm_sram(void) asm("_ZN2Tz9JmNewInfo7GetSramEv");
u32 sel_getbtn(s32) asm("_ZN2Tz6Select15GetEnableButtonEv");
void sel_setbtn(s32, u32) asm("_ZN2Tz6Select15SetEnableButtonEj");
void Tz__Select__SetPageMode(s32, s32) asm("Tz__Select__SetPageMode");
void set_field28_half(s32, s32) asm("set_field28_half");
void sel_loop(s32, s32) asm("_ZN2Tz6Select15SetSelectorLoopEb");
void Tz__JmPuzzle__UpdateHelpMess(void) asm("Tz__JmPuzzle__UpdateHelpMess");
void jm_hide(s32) asm("_ZN2Tz6Jiminy13SetHideCursorEb");
void jm_hidel(s32) asm("_ZN2Tz6Jiminy18SetHideLightCursorEb");
void sel_set(s32) asm("_ZN2Tz8Selector8SetStateEi");
void Tz__JmPuzzle__DrawMess(void) asm("Tz__JmPuzzle__DrawMess");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern s32 jiminy_item_seq asm("jiminy_item_seq");
extern s32 jiminy_item_image asm("jiminy_item_image");
extern s32 jiminy_layout asm("jiminy_layout");
extern s32 jiminy_list_sel asm("jiminy_list_sel");
extern s32 jiminy_scroll_bar asm("jiminy_scroll_bar");
extern s32 jm_puzzle_cursor asm("jm_puzzle_cursor");
struct Rec { u8 pad[40]; s16 a, b; };
extern Rec* jm_puzzle_work asm("jm_puzzle_work");
// Sets up the puzzle tutorial page in the Journal: creates the list and cover
// and fills it with the tutorial text lines.
/*TARGET 002b01d8*/
void Tz__JmPuzzle__SetupTutorial(void) asm("Tz__JmPuzzle__SetupTutorial");
void Tz__JmPuzzle__SetupTutorial(void) {
    s32 v; u8* par; u8* seq; s32 mode; s32 n; u8* c; u32 bf; Obj* r; Obj* q; s32 m; s32 r1; s32 r2; Sram* sr; s32 i;
    par = jm_parent();
    seq = jm_seqtbl();
    mode = mb_mode();
    if (mode != 31 && !Tz__SelHist__isExist(1)) Tz__SelHist__Create(1, halfword_table_374cb0(0), 0);
    s16 h[2][4];
    for (i = 0; i < 2; i++)
        for (s32 j = 0; j < 4; j++) h[i][j] = 2;
    v = 1;
    n = tz_menu_priority;
    m = n - 1;
    Tz__Jiminy__CreateCover();
    pz_cfo(seq, m, jiminy_item_seq, jiminy_item_image, jiminy_layout, 97, -1, 0);
    obj_xyoff(seq);
    mc_as(seq, par);
    c = seq + 1224;
    pz_cfo(c, m, jiminy_item_seq, jiminy_item_image, jiminy_layout, 100, -1, 0);
    obj_xyoff(c);
    mc_as(c, par);
    for (i = 0; i < 1; i++) {
        bf = 3u << 29;
        Tz__Select__SetItem(jiminy_list_sel, i, jiminy_item_seq, jiminy_item_image, jiminy_layout, -1, h[0], h[1]);
        bf |= 8;
        r = sel_item(jiminy_list_sel, i);
        obj_xyoff(r);
        mc_as(r, seq);
        r->x1a4 = bf;
        r->x1ac = 3;
        reset_alpha(r);
        r->x1b4 = (s32)Tz__JmPuzzle__DrawMess;
    }
    q = (Obj*)(jm_puzzle_cursor + 22032);
    mc_create(q, n, jiminy_item_seq, jiminy_item_image, jiminy_layout, 98, -1, -1, 0);
    q->x198 = u_tail4(20421);
    obj_xyoff(q);
    mc_as(q, par);
    q->x1a4 = bf;
    q->x1ac = 3;
    reset_alpha(q);
    q->x1b0 = 2;
    jm_puzzle_work->a = yi_cr(seq + 24);
    jm_puzzle_work->b = YS__MESSAGE__count_lines(u_tail4(20298));
    if (jm_puzzle_work->b >= 10) v = jm_puzzle_work->b - 8;
    Tz__Select__SetSelectMax(jiminy_list_sel, v);
    Tz__Select__SetCurrent(jiminy_list_sel, 0, 0, -1, -1);
    Tz__Select__SetSelectTop(jiminy_list_sel, 0);
    m = tz_menu_priority;
    r1 = yi_unit(lay_get(jiminy_layout), jiminy_item_seq);
    r2 = yi_img(*(void**)((u8*)lay_get(jiminy_layout) + 40), jiminy_item_image);
    Tz__ScrollBar__Create(jiminy_scroll_bar, m, r1, r2, jm_scrbar(), jm_puzzle_work->b, 9, (s32)c, 0);
    Tz__ScrollBar__SetPos(jiminy_scroll_bar, 0);
    sr = jm_sram();
    if (mode == 31 || (sr->flags & 1)) sel_setbtn(jiminy_list_sel, sel_getbtn(jiminy_list_sel) & ~0x10);
    if (v >= 2) {
        Tz__Select__SetPageMode(jiminy_list_sel, 1);
        set_field28_half(jiminy_list_sel, 9);
    }
    sel_loop(jiminy_list_sel, 0);
    Tz__JmPuzzle__UpdateHelpMess();
    jm_hide(1);
    jm_hidel(1);
    sel_set(0);
}
}  // namespace n002b01d8
