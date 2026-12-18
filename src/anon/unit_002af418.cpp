/*
 * System overview: setup of the Jiminy's Journal puzzle select list (Tz::JmPuzzle::SetupSel).
 * What it does in the game: builds the ten list rows (two labels each) from the puzzle image info,
 *   restores the last cursor position and counts the finished puzzles.
 * Globals: tz_menu_priority, jiminy_item_seq, jiminy_item_image, jiminy_layout, jiminy_list_sel.
 * Flags: -G0 -g -fno-strict-aliasing.
 */
// Tz__JmPuzzle__SetupSel: builds the ten list rows (two labels each), then counts the flagged entries.
// Row flags: -G0 -g -fno-strict-aliasing. What the match needed: one variable `n` for both loads of
// tz_menu_priority (count - 1, then count), the row base as b + i * 0x198 at the loop top, the attribute
// word in a local set before the two stores, and the last loop written counting up.
#include "../common/types.h"
#include "../harata/libdk/sprite_obj.h"
extern "C" {
s32 func_00276348(void);
s32 func_002766d0(void);
s32 Tz__SelHist__isExist(s32);
void Tz__SelHist__Create(s32, s32, s32);
s32 halfword_table_374cb0(s32);
void Tz__JmPuzzle__ChkImageInfo(void);
void Tz__JmPuzzle__UpdateSelList(void);
struct E { u32 flags; u8 pad[32]; };
extern E* jm_puzzle_image_info;
void func_00276e78(void);
void func_0028d8c0(s32, s32, s32, s32, s32, s32, s32, s32);
void func_00139620(s32);
void func_0028dcc0(s32, s32);
s32 func_0023aa78(s32);
void func_00288d80(s32, s32, s32, s32, s32, s32, s16*, s16*);
s32 func_002891b8(s32, s32);
void func_00138c68(s32, s32, s32);
void func_001395f8(s32);
s32 func_00287bc0(void);
s32 func_00276608(s32);
void func_002891f0(s32, s32, s32, s32, s32);
void func_0028af90(s32, s32);
void Tz__Select__SetSelectTop(s32, s32);
void func_0028b218(s32, s32);
void set_field28_half(s32, s32);
void func_002b1a00(void);
void func_002766b0(s32);
void func_00287cc0(s32);
extern s32 tz_menu_priority;
extern s32 jiminy_item_seq;
extern s32 jiminy_item_image;
extern s32 jiminy_layout;
extern s32 jiminy_list_sel;
// Sets up the Journal puzzle select list: builds the ten rows (two labels each) from the
// puzzle image info, restores the last cursor position and counts the finished puzzles.
void Tz__JmPuzzle__SetupSel(void) {
    s16 arr[2][4]; s32 sz; s32 a; u32 w; s32 n, b, i, j, off, r, c, cnt; E* e;
    a = func_00276348();
    b = func_002766d0();
    Tz__JmPuzzle__ChkImageInfo();
    if (!Tz__SelHist__isExist(1)) {
        Tz__SelHist__Create(1, halfword_table_374cb0(0), 0);
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) arr[i][j] = 2;
    }
    n = tz_menu_priority - 1;
    func_00276e78();
    func_0028d8c0(b, n, jiminy_item_seq, jiminy_item_image, jiminy_layout, 90, -1, 0);
    func_00139620(b);
    func_0028dcc0(b, a);
    sz = func_0023aa78(b + 0x18);
    n = tz_menu_priority;
    off = 0;
    for (i = 0; i < 10; i++) {
        c = b + i * 0x198;
        func_00288d80(jiminy_list_sel, i, jiminy_item_seq, jiminy_item_image, jiminy_layout, -1, arr[0], arr[1]);
        r = func_002891b8(jiminy_list_sel, i);
        func_00139620(r);
        func_0028dcc0(r, b);
        func_00138c68(r, 0, off);
        off += sz;
        w = 0x60000008;
        ((DkSpriteMessage*)r)->font_type = 3;
        ((DkSpriteMessage*)r)->color = w;
        func_001395f8(r);
        s32 d = c + 0xa998;
        func_0028d8c0(d, n + 1, jiminy_item_seq, jiminy_item_image, jiminy_layout, 2, -1, 0);
        func_0028dcc0(d, r);
        d = c + 0x7698;
        func_0028d8c0(d, n + 2, jiminy_item_seq, jiminy_item_image, jiminy_layout, 2, -1, 0);
        func_0028dcc0(d, r);
    }
    cnt = 0;
    e = jm_puzzle_image_info;
    for (i = 0; i < 10; i++, e++) {
        if (e->flags & 0x01000000) cnt++;
    }
    func_002891f0(jiminy_list_sel, func_00276608(func_00287bc0()), 0, -1, -1);
    func_0028af90(jiminy_list_sel, cnt);
    Tz__Select__SetSelectTop(jiminy_list_sel, 0);
    if (cnt >= 2) {
        func_0028b218(jiminy_list_sel, 1);
        set_field28_half(jiminy_list_sel, 10);
    }
    Tz__JmPuzzle__UpdateSelList();
    func_002b1a00();
    func_002766b0(1);
    func_00287cc0(0);
}
}
