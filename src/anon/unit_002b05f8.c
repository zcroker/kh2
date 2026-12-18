/*
 * System overview: control of the puzzle tutorial in Jiminy's Journal.
 * What it does in the game: Tz::JmPuzzle::CtrlTutorial waits for input each frame and then goes
 *   back to the puzzle page.
 * Connections: Tz::Jiminy, Tz::MenuBase, jiminy_list_sel and jiminy_scroll_bar; the puzzle page is
 *   in unit_002b3440.cpp and unit_002af418.cpp.
 */
// Linked unit 0x002b05f8-0x002b0950 (C, was src/anon/batch_w1910_nsa.c).
#include "../common/types.h"
struct Bf { u32 b0 : 1; u32 rest : 15; } __attribute__((packed,aligned(2)));
typedef struct Bf Bf;
struct Fl { u8 pad[486]; Bf h486; };
extern void* jiminy_list_sel;
extern void* jiminy_scroll_bar;
s32 select_update_input(void*);
s32 func_00287cd0(void);
s32 func_00287bc0(void);
struct Fl* func_002a9d68(void);
s32 func_00287c10(void);
s32 Tz__Jiminy__isExistParent(void);
s32 func_0028acc8(void*);
s32 Tz__Jiminy__isExistSeqTbl(void);
void menu_pad_mask_add(s32);
void jmpuzzle_leave_on_puzzle_mode(s32);
void func_00287c30(void);
void func_0028af18(void*, s32);
void func_00276690(s32);
s32 func_00276358(void);
void Tz__Jiminy__SetParentSeqNum(s32, s32);
void Tz__JmPuzzle__SetupTop(void);
void Tz__JmPuzzle__SetupGame(void);
s32 func_00289310(void*);
s32 state_is_150(void);
void Tz__Jiminy__SetLoopMainFrame(void);
void func_00287c90(s32);
s32 Tz__MenuBase__PadSE(s32, s32, s32, void*, s32);
void Tz__JmPuzzle__SelCheck(void);
s32 func_00242848(s32);
s32 func_0028b038(void*);
void Tz__ScrollBar__SetPos(void*, s32);
void Tz__JmPuzzle__FadeOutAll(void);
void Tz__Jiminy__FadeOutHelp(void);
s32 func_00276608(s32);
s32 jmpuzzle_nth_flagged_index(s32);
void Tz__JmPuzzle__RequestGraLoad(s32);
void func_00287c00(s32);
void func_00287cc0(s32);
s32 func_00288040(void);
void global_zero_4dwords(void);
s32 func_002891e8(void*);
void func_002765e8(s32, s32, s32);
void func_00287da0(void);

// Per-frame control of the puzzle tutorial in the Journal: waits for input and
// goes back to the puzzle page.
void Tz__JmPuzzle__CtrlTutorial(void) {
    s32 r = select_update_input(jiminy_list_sel);
    s32 st = func_00287cd0();
    s32 m = func_00287bc0();
    struct Fl* f = func_002a9d68();
    if (st == 2) {
        s32 n = func_00287c10();
        if (Tz__Jiminy__isExistParent() || func_0028acc8(jiminy_list_sel) || Tz__Jiminy__isExistSeqTbl()) {
            if (r != -1) {
                menu_pad_mask_add(0);
                jmpuzzle_leave_on_puzzle_mode(n != 29);
            }
            return;
        }
        jmpuzzle_leave_on_puzzle_mode(n != 29);
        func_00287c30();
        m = func_00287bc0();
        func_0028af18(jiminy_list_sel, 115);
        func_00276690(0);
        Tz__Jiminy__SetParentSeqNum(func_00276358(), 0);
        switch (m) {
        case 29: Tz__JmPuzzle__SetupGame(); return;
        case 27: Tz__JmPuzzle__SetupTop(); return;
        }
        return;
    }
    if (r != -1 || func_00289310(jiminy_list_sel)) {
        if (!state_is_150()) {
            Tz__Jiminy__SetParentSeqNum(0, 2);
            Tz__Jiminy__SetLoopMainFrame();
        }
    }
    if (st == 0 && state_is_150()) func_00287c90(1);
    if (!func_00242848(Tz__MenuBase__PadSE(r, func_00289310(jiminy_list_sel), 1, (void*)Tz__JmPuzzle__SelCheck, 1))) {
        if (func_00289310(jiminy_list_sel)) Tz__ScrollBar__SetPos(jiminy_scroll_bar, func_0028b038(jiminy_list_sel));
        switch (r) {
        case -4:
            if (!f->h486.b0) f->h486.b0 = 1;
            {
                s32 a = func_00287bc0();
                s32 b = func_002891e8(jiminy_list_sel);
                func_002765e8(a, b, func_0028b038(jiminy_list_sel));
            }
            func_00287da0();
            break;
        case -1:
            break;
        case -2:
        default: {
        s32 v = 1;
        Tz__JmPuzzle__FadeOutAll();
        Tz__Jiminy__FadeOutHelp();
        if (!f->h486.b0) {
            f->h486.b0 = 1;
            v = m != 30;
        }
        Tz__Jiminy__SetParentSeqNum(v, 1);
        v = 27;
        if (m == 30) {
            v = 29;
            Tz__JmPuzzle__RequestGraLoad(jmpuzzle_nth_flagged_index(func_00276608(28)));
        }
        func_00287c00(v);
        func_00287cc0(2);
        break;
        }}
    }
    if (func_00288040()) global_zero_4dwords();
}
