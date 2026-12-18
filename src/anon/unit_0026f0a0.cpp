/*
 * System overview: camp menu Customize page (Tz::CmCustom), part 1.
 * What it does in the game: the Customize page of the pause menu where each party member's
 * settings are changed: the top list, the custom list per member, changing abilities, MP/Drive
 * use, auto-replenishment of items, AI level display and the confirm prompt.
 * Main class: Tz::CmCustom (SetupCustom/SetupCustomList/SetupAutoConfirm, CtrlTop/CtrlCustom/
 * CtrlCustomList/CtrlAutoConfirm, ChageAbility, ChageMpDrive, ChangeAutoReplenishment,
 * Command2Item, CurPos2CustomType, DrawItemAILv, GetFriendInfo, SetIndiCustomDefaultPos,
 * FadeOutAll).
 * Globals: cm_custom_work and the camp menu work near 0x35ef64-0x35f128.
 * Connections: Tz::CMenuHelp; the rest of the page is in unit_00271e08.cpp.
 */
// Linked unit 0x0026f0a0-0x002713c8 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "../tozawa/menu_sound.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../tozawa/cmenu_custom.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "cm_custom_work.hpp"
#include "unit_002588e8_structs.hpp"  // YiLayout259
#include "unit_00295d28_structs.hpp"  // JmLayoutHead

// 0026f0a0 (was src/anon/batch_w1610.cpp)
namespace n0026f0a0 {
struct W1610Ob { u8 pad[408]; s32 id; };
extern s32 camp_menu_list_sel asm("camp_menu_list_sel");
s32 select_update_input(s32) asm("select_update_input");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 func_00287c10(void) asm("func_00287c10");
s32 cmcustom_any_obj_exists(void) asm("cmcustom_any_obj_exists");
s32 Tz__SelHist__isExist(s32) asm("Tz__SelHist__isExist");
s32 cmtop_list_find_registered(void) asm("cmtop_list_find_registered");
s32 func_00289310(s32) asm("func_00289310");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
void cmcustom_leave_top_list(void) asm("cmcustom_leave_top_list");
void func_00287c30(void) asm("func_00287c30");
void func_0028f7e8(s32) asm("func_0028f7e8");
void Tz__CmTop__SetupTop(void) asm("Tz__CmTop__SetupTop");
void Tz__CmCustom__SetupCustomList(void) asm("Tz__CmCustom__SetupCustomList");
s32 func_0028ae28(s32, s32) asm("func_0028ae28");
void func_0028ab20(s32) asm("func_0028ab20");
void func_0028fa98(s32) asm("func_0028fa98");
void Tz__CmCustom__UpdateHelpMess(s32) asm("Tz__CmCustom__UpdateHelpMess");
void func_00287c90(s32) asm("func_00287c90");
s32 func_0028afa8(s32) asm("func_0028afa8");
void func_00273e88(void) asm("func_00273e88");
s32 Tz__MenuBase__PadSE(s32, s32, s32, void (*)(void), s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
W1610Ob* func_002891b8(s32, s32) asm("func_002891b8");
void func_0028fb68(s32, s32) asm("func_0028fb68");
void Tz__CMenuHelp__FadeOut(void) asm("Tz__CMenuHelp__FadeOut");
void cmcustom_fade_out_top_list(void) asm("cmcustom_fade_out_top_list");
void func_00287c00(s32) asm("func_00287c00");
s32 func_00257070(s32) asm("func_00257070");
s32 func_002891e8(s32) asm("func_002891e8");
void func_00257050(s32, s32, s32) asm("func_00257050");
s32 func_00288040(void) asm("func_00288040");
void global_zero_4dwords(void) asm("global_zero_4dwords");
void func_00287da0(void) asm("func_00287da0");
void Tz__SelHist__FadeOut(s32) asm("Tz__SelHist__FadeOut");
// Per-frame control of the Customize page top list: moves the cursor, opens a
// member's custom list or goes back to the pause menu top.
/*TARGET 0026f0a0*/
void Tz__CmCustom__CtrlTop(void) asm("Tz__CmCustom__CtrlTop");
void Tz__CmCustom__CtrlTop(void) {
    s32 r = select_update_input(camp_menu_list_sel);
    s32 v;
    s32 st = func_00287cd0();
    if (st == 2) {
        v = func_00287c10();
        if (cmcustom_any_obj_exists() || (v == 0 && Tz__SelHist__isExist(0)) || cmtop_list_find_registered()) {
            if (r != -1 || func_00289310(camp_menu_list_sel)) {
                menu_pad_mask_add(0);
                cmcustom_leave_top_list();
            }
        } else {
            func_00287c30();
            if (v == 0) {
                func_0028f7e8(0);
                Tz__CmTop__SetupTop();
            } else if ((u32)(v - 26) < 2) {
                Tz__CmCustom__SetupCustomList();
            }
        }
        return;
    }
    if ((r != -1 || func_00289310(camp_menu_list_sel)) && func_0028ae28(camp_menu_list_sel, 0) == 0) {
        func_0028ab20(camp_menu_list_sel);
        func_0028fa98(-1);
    }
    if (st == 0 && func_0028ae28(camp_menu_list_sel, 0)) {
        Tz__CmCustom__UpdateHelpMess(1);
        func_00287c90(1);
    }
    {
        v = func_0028afa8(camp_menu_list_sel);
        if (func_00242848(Tz__MenuBase__PadSE(r, func_00289310(camp_menu_list_sel), 1, func_00273e88, 1)) == 0) {
            switch (r) {
            case -2: {
                Tz__CMenuHelp__FadeOut();
                Tz__SelHist__FadeOut(0);
                cmcustom_fade_out_top_list();
                func_00287c90(1);
                func_00287c00(0);
                v = func_00257070(25);
                if (func_002891e8(camp_menu_list_sel) != v) func_00257050(26, 0, 0);
                func_00257050(25, func_002891e8(camp_menu_list_sel), 0);
                break;
            }
            default: {
                if (r < 0 || r >= v) break;
                v = 26;
                if (r) v = 27;
                func_0028fb68(1, func_002891b8(camp_menu_list_sel, r)->id);
                Tz__CMenuHelp__FadeOut();
                cmcustom_fade_out_top_list();
                func_00287c90(1);
                func_00287c00(v);
                v = func_00257070(25);
                if (func_002891e8(camp_menu_list_sel) != v) func_00257050(26, 0, 0);
                func_00257050(25, func_002891e8(camp_menu_list_sel), 0);
                break;
            }
            case -4: {
                func_00287da0();
                v = func_00257070(25);
                if (func_002891e8(camp_menu_list_sel) != v) func_00257050(26, 0, 0);
                func_00257050(25, func_002891e8(camp_menu_list_sel), 0);
                break;
            }
            case -1:
                break;
            }
        }
    }
    if (func_00288040()) {
        global_zero_4dwords();
    }
}
}  // namespace n0026f0a0

// 0026f388 (was src/anon/batch_w3809_nsamam.cpp)
namespace n0026f388 {
struct Node { u8 pad[392]; s32 f392; u8 pad2[40]; void (*cb)(void); };
struct Cfg { u8 pad[4]; s8 count; };
extern u8 D_0035f128 asm("D_0035f128");
extern s8 D_0035f129 asm("D_0035f129");
extern "C" u32 camp_menu_lay_unit_seq, camp_menu_lay_unit_image, D_0035ef6c, camp_menu_lay;
extern s32 tz_menu_priority asm("tz_menu_priority");
extern u16 D_01e21ec0[2][4] asm("D_01e21ec0");
extern void* camp_menu_list_sel asm("camp_menu_list_sel");
extern void* camp_menu_scroll_bar asm("camp_menu_scroll_bar");
extern Cfg* cm_custom_work asm("cm_custom_work");
u8* func_00257770(void) asm("func_00257770");
void Tz__MenuCursor__SetPri(s32, s32) asm("Tz__MenuCursor__SetPri");
void Tz__SelHist__Create(s32, s32, s32) asm("Tz__SelHist__Create");
void func_0028d8c0(u8*, s32, u32, u32, u32, s32, s32, s32) asm("func_0028d8c0");
void func_0028d980(u8*, s32, u32, u32, u32, s32, s32, s32, s32) asm("func_0028d980");
void Tz__Select__SetItem(void*, s32, u32, u32, u32, s32, u16*, u16*) asm("Tz__Select__SetItem");
Node* func_002891b8(void*, s32) asm("func_002891b8");
void func_00138c10(void*, u32) asm("func_00138c10");
s32 func_0023aa78(void*) asm("func_0023aa78");
s32 func_0023aa18(void*) asm("func_0023aa18");
s32 func_0023aa38(void*) asm("func_0023aa38");
void Tz__Select__SetExOffset(void*, s32, s32, s32) asm("Tz__Select__SetExOffset");
void func_00139620(void*) asm("func_00139620");
void func_0028dcc0(void*, void*) asm("func_0028dcc0");
s32 func_00257140(s32) asm("func_00257140");
void func_001395f8(void*) asm("func_001395f8");
void func_00138c68(void*, s32, s32) asm("func_00138c68");
void func_00272f48(void) asm("func_00272f48");
s32 func_00257070(s32) asm("func_00257070");
s32 func_00257088(s32) asm("func_00257088");
void* func_0023f1b0(u32) asm("func_0023f1b0");
s32 func_0023c4b8(void*, u32) asm("func_0023c4b8");
s32 func_00236ca8(u32, u32) asm("func_00236ca8");
s32 func_002570f0(void) asm("func_002570f0");
void Tz__ScrollBar__Create(void*, s32, s32, s32, s32, s32, s32, u8*, s32) asm("Tz__ScrollBar__Create");
void Tz__Select__SetSelectMax(void*, s32) asm("Tz__Select__SetSelectMax");
s32 func_002892f8(void*) asm("func_002892f8");
void Tz__Select__SetCurrent(void*, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void Tz__Select__SetSelectTop(void*, s32) asm("Tz__Select__SetSelectTop");
void Tz__Select__SetPageMode(void*, s32) asm("Tz__Select__SetPageMode");
void set_field28_half(void*, s32) asm("set_field28_half");
s32 func_0028b040(void*) asm("func_0028b040");
s32 Tz__CmCustom__CurPos2CustomType(s32) asm("Tz__CmCustom__CurPos2CustomType");
void func_0028af40(void*, s32) asm("func_0028af40");
u32 func_0028af88(void*) asm("func_0028af88");
s32 func_0028af18(void*, u32) asm("func_0028af18");
void func_002713c8(void) asm("func_002713c8");
void cmcustom_mark_cur_magic_seen(void) asm("cmcustom_mark_cur_magic_seen");
void Tz__CmCustom__UpdateCustomList(void) asm("Tz__CmCustom__UpdateCustomList");
s32 Tz__CmTutorial__isDrawType(s32) asm("Tz__CmTutorial__isDrawType");
void Tz__CmTop__CreatePadHelp(s32, s32, s32) asm("Tz__CmTop__CreatePadHelp");
void func_00287cc0(s32) asm("func_00287cc0");
// Sets up the Customize list of the chosen party member: creates the list,
// fills its rows with icons and texts and places the cursor.
/*TARGET 0026f388*/
void Tz__CmCustom__SetupCustomList(void) asm("Tz__CmCustom__SetupCustomList");
void Tz__CmCustom__SetupCustomList(void) {
    s32 id;
    s32 h;
    u8* w = func_00257770();
    s32 i, j;
    D_0035f128 = 0;
    D_0035f129 = -1;
    Tz__MenuCursor__SetPri(30021, 0);
    for (i = 0; i < 2; i++)
        for (j = 0; j < 4; j++) D_01e21ec0[i][j] = D_0035ef6c;
    Tz__SelHist__Create(1, -1, 0);
    u32 va = camp_menu_lay_unit_image;
    u32 vb = camp_menu_lay_unit_seq;
    u32 vc = camp_menu_lay;
    id = tz_menu_priority;
    func_0028d8c0(w, id++, va, vb, vc, 227, 228, 0);
    u8* box = w + 34768;
    s32 id1 = id + 1;
    s32 id2 = id + 2;
    u8* lab = w + 24304;
    for (i = 0; i < 9;) {
        u32& r64 = camp_menu_lay_unit_seq;
        Tz__Select__SetItem(camp_menu_list_sel, i, camp_menu_lay_unit_image, r64, camp_menu_lay, -1, D_01e21ec0[0], D_01e21ec0[1]);
        Node* n = func_002891b8(camp_menu_list_sel, i);
        func_00138c10(n, 264);
        h = func_0023aa78((u8*)n + 24);
        asm("" : "+r"(h));
        s32 x = func_0023aa18((u8*)n + 24);
        s32 y = func_0023aa38((u8*)n + 24);
        Tz__Select__SetExOffset(camp_menu_list_sel, i, 0, h);
        i++;
        func_00139620(n);
        func_00138c10(n, D_0035ef6c);
        n->f392 = -1;
        n->cb = func_00272f48;
        func_0028dcc0(n, w);
        func_0028d980(lab, id1, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, func_00257140(0), -1, -1, 0);
        func_0028dcc0(lab, n);
        func_00139620(lab);
        func_001395f8(lab);
        func_0028d8c0(box, id2, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, D_0035ef6c, -1, 0);
        lab += 436;
        func_0028dcc0(box, n);
        func_00138c68(box, x, y);
        box += 408;
    }
    u8* p = w;
    register s32 ph asm("$19"); asm("" : "=r"(ph));
    for (i = 0; i < 9;) {
        u8* e = p + 3376;
        func_0028d980(e, id, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 282, -1, -1, 0);
        func_00138c68(e, 0, func_0023aa78(p + 3400) * i);
        func_00138c10(e, D_0035ef6c);
        func_001395f8(e);
        func_0028dcc0(e, w);
        ((DkSpriteMessage*)(p + 3376))->align_type = 2;
        i++;
        p += 436;
    }
    s32 cnt = cm_custom_work->count;
    if (func_00257070(25)) cnt++;
    s32 a = func_0023c4b8(func_0023f1b0(camp_menu_lay), camp_menu_lay_unit_image);
    s32 b = func_00236ca8(((YiLayout259*)func_0023f1b0(camp_menu_lay))->image_freeze, camp_menu_lay_unit_seq);
    s32 vis = cnt < 10 ? cnt : 9;
    Tz__ScrollBar__Create(camp_menu_scroll_bar, id, a, b, func_002570f0(), cnt, vis, w, 0);
    Tz__Select__SetSelectMax(camp_menu_list_sel, cnt);
    s32 cur = func_00257070(26);
    s32 top = func_00257088(26);
    s32 rows = func_002892f8(camp_menu_list_sel);
    s32 abs = cur + top;
        asm("" :: "r"(ph));
    if (abs >= cnt || cnt < top + rows) {
        while (top > 0) {
            if (cnt >= top + rows) break;
            top--;
        }
        cur = abs - top;
        if (cur < 0) cur = 0;
        if (cur >= rows) cur = rows - 1;
        if (cur + top >= cnt) {
            top = 0;
            cur = 0;
        }
    }
    Tz__Select__SetCurrent(camp_menu_list_sel, cur, 0, -1, -1);
    Tz__Select__SetSelectTop(camp_menu_list_sel, top);
    Tz__Select__SetPageMode(camp_menu_list_sel, 1);
    set_field28_half(camp_menu_list_sel, 9);
    s32 k = Tz__CmCustom__CurPos2CustomType(func_0028b040(camp_menu_list_sel));
    if (k) func_0028af40(camp_menu_list_sel, 512);
    h = -1;
    u32 f = func_0028af88(camp_menu_list_sel); f |= 0xc000; func_0028af18(camp_menu_list_sel, f);
    func_002713c8();
    cmcustom_mark_cur_magic_seen();
    Tz__CmCustom__UpdateCustomList();
    if ((k == 2 && Tz__CmTutorial__isDrawType(0)) || (k == 1 && Tz__CmTutorial__isDrawType(1))) {
        h = 0xcbdd;
        f = func_0028af88(camp_menu_list_sel); f |= 0x400; func_0028af18(camp_menu_list_sel, f);
    }
    Tz__CmTop__CreatePadHelp(0xb61a, h, -1);
    func_00287cc0(0);
}
}  // namespace n0026f388

// 0026f920 (was src/anon/batch_w1711.cpp)
namespace n0026f920 {
extern s32 camp_menu_list_sel asm("camp_menu_list_sel");
extern s32 cm_top_party_info asm("cm_top_party_info");
extern s8 D_0035f129 asm("D_0035f129");
extern u16 D_00373a18[] asm("D_00373a18");
extern u16 D_00373a28[] asm("D_00373a28");
s32 select_update_input(s32) asm("select_update_input");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 func_00287c10(void) asm("func_00287c10");
s32 Tz__SelHist__isExist(s32) asm("Tz__SelHist__isExist");
s32 cmtop_list_obj_exists(void) asm("cmtop_list_obj_exists");
s32 cmcustom_any_obj_or_scroll_busy(void) asm("cmcustom_any_obj_or_scroll_busy");
s32 cmtop_list_find_registered(void) asm("cmtop_list_find_registered");
s32 func_00289310(s32) asm("func_00289310");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
void cmcustom_leave_list_all(void) asm("cmcustom_leave_list_all");
void func_00256ea8(void) asm("func_00256ea8");
void func_00287c30(void) asm("func_00287c30");
void func_0028af18(s32, s32) asm("func_0028af18");
void func_0028f7e8(s32) asm("func_0028f7e8");
void Tz__CmCustom__SetupTop(void) asm("Tz__CmCustom__SetupTop");
void func_00257050(s32, s32, s32) asm("func_00257050");
s32 func_00281140(s32, s32) asm("func_00281140");
void func_0028fb68(s32, s32) asm("func_0028fb68");
s32 func_00257070(s32) asm("func_00257070");
void func_00271b58(s32) asm("func_00271b58");
void Tz__CmCustom__SetupCustomList(void) asm("Tz__CmCustom__SetupCustomList");
void Tz__CmCustom__SetupCustom(void) asm("Tz__CmCustom__SetupCustom");
s32 cmcustom_sel_anim_matches(void) asm("cmcustom_sel_anim_matches");
void Tz__CmCustom__SetLoopList(void) asm("Tz__CmCustom__SetLoopList");
void func_0028fa98(s32) asm("func_0028fa98");
void func_00256e30(void) asm("func_00256e30");
void Tz__CmCustom__UpdateHelpMess(s32) asm("Tz__CmCustom__UpdateHelpMess");
void func_00287c90(s32) asm("func_00287c90");
s32 func_0028afa8(s32) asm("func_0028afa8");
s32 Tz__MenuBase__PadSE(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
void func_00287da0(void) asm("func_00287da0");
s32 func_002891e8(s32) asm("func_002891e8");
s32 func_0028b038(s32) asm("func_0028b038");
s32 func_00288040(void) asm("func_00288040");
void global_zero_4dwords(void) asm("global_zero_4dwords");
s8 func_00273de0(s32, s32) asm("func_00273de0");
void Tz__CMenuHelp__FadeOut(void) asm("Tz__CMenuHelp__FadeOut");
void func_00256e80(void) asm("func_00256e80");
void Tz__SelHist__FadeOut(s32) asm("Tz__SelHist__FadeOut");
void Tz__CmCustom__FadeOutAll(void) asm("Tz__CmCustom__FadeOutAll");
void func_00287c00(s32) asm("func_00287c00");
s32 func_0028b040(s32) asm("func_0028b040");
s32 Tz__CmCustom__CurPos2CustomType(s32) asm("Tz__CmCustom__CurPos2CustomType");
s32 func_00287bc0(void) asm("func_00287bc0");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void cmtutorial_start(s32, s32) asm("cmtutorial_start");
void func_002713c8(void) asm("func_002713c8");
void Tz__CmCustom__ChageMpDrive(void) asm("Tz__CmCustom__ChageMpDrive");
void Tz__CmCustom__ChageAbility(s32) asm("Tz__CmCustom__ChageAbility");
void cmcustom_cycle_selected(s32) asm("cmcustom_cycle_selected");
s32 Tz__CmCustom__isTakeOff(void) asm("Tz__CmCustom__isTakeOff");
void Tz__CmCustom__SetupAutoConfirm(void) asm("Tz__CmCustom__SetupAutoConfirm");
void Tz__CmCustom__ChangeAutoReplenishment(void) asm("Tz__CmCustom__ChangeAutoReplenishment");
void func_0028fb28(s32, s32) asm("func_0028fb28");
void func_00273e88(void) asm("func_00273e88");
// Per-frame control of a party member's Customize list: moves the cursor,
// changes the chosen entry and goes back to the top list.
/*TARGET 0026f920*/
void Tz__CmCustom__CtrlCustomList(void) asm("Tz__CmCustom__CtrlCustomList");
void Tz__CmCustom__CtrlCustomList(void)
{
    s32 flag = 0;
    s32 sel = select_update_input(camp_menu_list_sel);
    s32 st = func_00287cd0();
    if (st == 2) {
        s32 next = func_00287c10();
        if (next >= 25 && next <= 27) flag = Tz__SelHist__isExist(1);
        if (next != 26 && next != 27) flag = flag || cmtop_list_obj_exists();
        if (cmcustom_any_obj_or_scroll_busy() || flag || cmtop_list_find_registered()) {
            if (sel != -1 || func_00289310(camp_menu_list_sel)) {
                menu_pad_mask_add(0);
                cmcustom_leave_list_all();
                if (next != 26 && next != 27) func_00256ea8();
            }
            return;
        }
        func_00287c30();
        func_0028af18(camp_menu_list_sel, 0x73);
        if (next == 25) {
            func_0028f7e8(1);
            Tz__CmCustom__SetupTop();
            return;
        }
        if (next == 26 || next == 27) {
            func_00257050(25, D_0035f129, 0);
            func_0028fb68(1, func_00281140(cm_top_party_info, D_0035f129));
            D_0035f129 = -1;
            func_00271b58(func_00257070(25));
            Tz__CmCustom__SetupCustomList();
            return;
        }
        Tz__CmCustom__SetupCustom();
        return;
    }
    if ((sel != -1 || func_00289310(camp_menu_list_sel)) && !cmcustom_sel_anim_matches()) {
        Tz__CmCustom__SetLoopList();
        func_0028fa98(-1);
        func_00256e30();
    }
    if (st == 0 && cmcustom_sel_anim_matches()) {
        Tz__CmCustom__UpdateHelpMess(1);
        func_00287c90(1);
    }
    s32 type;
    s32 n = func_0028afa8(camp_menu_list_sel);
    if (func_00242848(Tz__MenuBase__PadSE(sel, func_00289310(camp_menu_list_sel), 1, (s32)func_00273e88, 1)) == 0) {
        switch (sel) {
        case -1:
            break;
        case -4: {
            func_00287da0();
            s32 cur = func_002891e8(camp_menu_list_sel);
            func_00257050(26, cur, func_0028b038(camp_menu_list_sel));
            break;
        }
        case -11:
        case -10:
            D_0035f129 = func_00273de0(sel == -10, 0);
            Tz__CMenuHelp__FadeOut();
            func_00256e80();
            Tz__SelHist__FadeOut(1);
            Tz__CmCustom__FadeOutAll();
            func_00287c90(1);
            func_00287c00(D_0035f129 == 0 ? 26 : 27);
            func_00257050(26, 0, 0);
            break;
        case -7: {
            type = Tz__CmCustom__CurPos2CustomType(func_0028b040(camp_menu_list_sel));
            n = func_00287bc0();
            func_00287bd0(37, 0);
            if (type == 2) cmtutorial_start(0, n);
            else if (type == 1) cmtutorial_start(1, n);
            break;
        }
        case -6:
            switch (Tz__CmCustom__CurPos2CustomType(func_0028b040(camp_menu_list_sel))) {
            case 1:
                Tz__CmCustom__ChageMpDrive();
                break;
            case 2:
                if (Tz__CmCustom__isTakeOff()) {
                    Tz__CmCustom__SetupAutoConfirm();
                    func_00287bd0(28, 0);
                } else {
                    Tz__CmCustom__ChangeAutoReplenishment();
                }
                break;
            case 3:
                cmcustom_cycle_selected(-1);
                break;
            case 4:
                Tz__CmCustom__ChageAbility(-1);
                break;
            }
            func_002713c8();
            Tz__CmCustom__UpdateHelpMess(0);
            break;
        case -2: {
            Tz__CMenuHelp__FadeOut();
            func_00256e80();
            Tz__SelHist__FadeOut(1);
            Tz__CmCustom__FadeOutAll();
            func_00287c90(1);
            func_00287c00(25);
            s32 cur = func_002891e8(camp_menu_list_sel);
            func_00257050(26, cur, func_0028b038(camp_menu_list_sel));
            break;
        }
        default:
            if (sel >= 0 && sel < n) {
                s32 id = -1;
                type = Tz__CmCustom__CurPos2CustomType(sel);
                switch (type) {
                case 0: id = 29; break;
                case 1: id = 30; break;
                case 2: id = 31; break;
                case 3: id = 32; break;
                case 4: id = 33; break;
                }
                if (type == 0) func_0028fb28(2, D_00373a28[sel]);
                else func_0028fb28(2, D_00373a18[type]);
                func_00256e80();
                Tz__CMenuHelp__FadeOut();
                Tz__CmCustom__FadeOutAll();
                func_00287c90(1);
                func_00287c00(id);
                id = func_00257070(25);
                if (func_002891e8(camp_menu_list_sel) != id) func_00257050(26, 0, 0);
                s32 cur = func_002891e8(camp_menu_list_sel);
                func_00257050(26, cur, func_0028b038(camp_menu_list_sel));
            }
            break;
        }
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n0026f920

// 0026ff30 (was src/anon/batch_w1736.cpp)
namespace n0026ff30 {
// 0x001c0410: definition moved into src/anon/unit_001bff88.cpp

/* 0026ff30 */
s32 w1736_GetMode(void) asm("_ZN2Tz8MenuBase7GetModeEv");
void w1736_SetState(s32) asm("_ZN2Tz8Selector8SetStateEi");
void Tz__CmTop__SetupWarningWin(s32, s32) asm("Tz__CmTop__SetupWarningWin");
void Tz__CmTop__SetupWarningConfirm(s32) asm("Tz__CmTop__SetupWarningConfirm");
struct w1736_B { u8 b; };
extern w1736_B D_0035f128 asm("D_0035f128");
extern w1736_B D_0035f130 asm("D_0035f130");
// Sets up the Customize auto confirm window: saves the mode and shows a warning with a yes/no prompt.
/*TARGET 0026ff30*/
void Tz__CmCustom__SetupAutoConfirm(void) asm("Tz__CmCustom__SetupAutoConfirm");
void Tz__CmCustom__SetupAutoConfirm(void) {
    D_0035f130.b = w1736_GetMode();
    D_0035f128.b = 0;
    Tz__CmTop__SetupWarningWin(0x846a, 0);
    Tz__CmTop__SetupWarningConfirm(1);
    w1736_SetState(0);
}
}  // namespace n0026ff30

// 0026ff78 (was src/anon/batch_w1582_g.cpp)
namespace n0026ff78 {
s32 func_00287bc0(void) asm("func_00287bc0");
// 0x0026a060: definition moved into src/anon/unit_00269a60.cpp
s32 func_00287cd0(void) asm("func_00287cd0");
s32 func_002576d0(void) asm("func_002576d0");
void func_002575a8(void) asm("func_002575a8");
void func_00287c30(void) asm("func_00287c30");
void func_00287cc0(s32) asm("func_00287cc0");
s32 Tz__CmTop__isLoopWarningWin(s32) asm("Tz__CmTop__isLoopWarningWin");
void func_00287c90(s32) asm("func_00287c90");
s32 select_update_input(u32) asm("select_update_input");
s32 func_00289310(u32) asm("func_00289310");
s32 Tz__MenuBase__PadSE(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
void Tz__CmCustom__ChangeAutoReplenishment(void) asm("Tz__CmCustom__ChangeAutoReplenishment");
void Tz__CmCustom__UpdateCustomList(void) asm("Tz__CmCustom__UpdateCustomList");
void func_00257530(s32) asm("func_00257530");
void func_00287c00(s32) asm("func_00287c00");
extern u32 camp_menu_confirm_sel asm("camp_menu_confirm_sel");
extern u8 D_0035f128 asm("D_0035f128");
extern u8 D_0035f130 asm("D_0035f130");
// Control step of the Customize page's auto-equip confirm window: reads the yes/no input
// and applies or cancels the auto setting.
/*TARGET 0026ff78*/
void Tz__CmCustom__CtrlAutoConfirm(void) asm("Tz__CmCustom__CtrlAutoConfirm");
void Tz__CmCustom__CtrlAutoConfirm(void) {
    s32 m = func_00287cd0();
    func_00287bc0();
    if (m == 2) {
        if (!func_002576d0()) {
            func_002575a8();
            func_00287c30();
            func_00287cc0(1);
        }
        return;
    }
    if (m == 0) {
        if (Tz__CmTop__isLoopWarningWin(0)) func_00287c90(1);
    }
    if (m == 1) {
        s32 r = select_update_input(camp_menu_confirm_sel);
        if (func_00242848(Tz__MenuBase__PadSE(r, func_00289310(camp_menu_confirm_sel), 0, 0, 1))) return;
        switch (r) {
        case -4:
        case -3:
        case -1:
            break;
        case 1:
            if (D_0035f130 == 26 || D_0035f130 == 27) {
                Tz__CmCustom__ChangeAutoReplenishment();
                Tz__CmCustom__UpdateCustomList();
            }
            D_0035f128 = 1;
        case -2:
        case 0:
            func_00257530(0);
            func_00287cc0(2);
            func_00287c00((s8)D_0035f130);
            break;
        }
    }
}
}  // namespace n0026ff78

// 002700f0 (was src/anon/batch_w3824_mam.cpp)
namespace n002700f0 {
u8* func_00257770(void) asm("func_00257770");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 func_002570a0(s32) asm("func_002570a0");
s32 Tz__CmCustom__CurPos2CustomType(s32) asm("Tz__CmCustom__CurPos2CustomType");
void iteminfo_build(s32, s32, s32) asm("iteminfo_build");
void Tz__ItemInfo__AddKnowItemInfo(s32) asm("Tz__ItemInfo__AddKnowItemInfo");
void Tz__ItemInfo__MakeEmptyMsg(s32, s32) asm("Tz__ItemInfo__MakeEmptyMsg");
void Tz__ItemInfo__SortItemInfo(s32) asm("Tz__ItemInfo__SortItemInfo");
s32 func_00281f18(s32) asm("func_00281f18");
void Tz__ItemInfo__MakeCommandMsg(s32, s32, s32) asm("Tz__ItemInfo__MakeCommandMsg");
void Tz__SelHist__Create(s32, s32, s32) asm("Tz__SelHist__Create");
void func_0028d8c0(u8*, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
void func_0028d980(u8*, s32, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d980");
void func_00139620(u8*) asm("func_00139620");
void func_001395f8(u8*) asm("func_001395f8");
void func_0028dcc0(u8*, u8*) asm("func_0028dcc0");
s32 Tz__CmTop__GetItemFontColor(s32, s32, s32) asm("Tz__CmTop__GetItemFontColor");
s32 func_00257140(s32) asm("func_00257140");
void Tz__Select__SetItem(s32, s32, s32, s32, s32, s32, u16*, u16*) asm("Tz__Select__SetItem");
u8* func_002891b8(s32, s32) asm("func_002891b8");
s32 func_0023aa78(u8*) asm("func_0023aa78");
void Tz__Select__SetExOffset(s32, s32, s32, s32) asm("Tz__Select__SetExOffset");
void Tz__CmCustom__DrawItemAILv(void) asm("Tz__CmCustom__DrawItemAILv");
u8* func_0023f1b0(s32) asm("func_0023f1b0");
s32 func_0023c4b8(u8*, s32) asm("func_0023c4b8");
s32 func_00236ca8(s32, s32) asm("func_00236ca8");
s32 func_002570f0(void) asm("func_002570f0");
void Tz__ScrollBar__Create(s32, s32, s32, s32, s32, s32, s32, u8*, s32) asm("Tz__ScrollBar__Create");
void Tz__Select__SetPageMode(s32, s32) asm("Tz__Select__SetPageMode");
void set_field28_half(s32, s32) asm("set_field28_half");
void Tz__Select__SetSelectMax(s32, s32) asm("Tz__Select__SetSelectMax");
void Tz__CmCustom__SetIndiCustomDefaultPos(void) asm("Tz__CmCustom__SetIndiCustomDefaultPos");
s32 Tz__CmTutorial__isDrawType(s32) asm("Tz__CmTutorial__isDrawType");
s32 func_0028af88(s32) asm("func_0028af88");
void func_0028af18(s32, s32) asm("func_0028af18");
void Tz__CmTop__CreatePadHelp(s32, s32, s32) asm("Tz__CmTop__CreatePadHelp");
void func_00287cc0(s32) asm("func_00287cc0");
void Tz__CmCustom__UpdateIndiCustomList(void) asm("Tz__CmCustom__UpdateIndiCustomList");
extern u8 D_0035f128 asm("D_0035f128");
extern u16 D_00373a60[] asm("D_00373a60");
extern u16 D_01e21ec0[2][4] asm("D_01e21ec0");
extern s16 cm_custom_type_table[][3] asm("cm_custom_type_table");
extern s16 D_00373a50[] asm("D_00373a50");
extern u8* cm_custom_work asm("cm_custom_work");
extern s32 D_0035f014 asm("D_0035f014");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern s32 camp_menu_lay_unit_image asm("camp_menu_lay_unit_image");
extern s32 camp_menu_lay_unit_seq asm("camp_menu_lay_unit_seq");
extern s32 camp_menu_lay asm("camp_menu_lay");
extern s32 camp_menu_list_sel asm("camp_menu_list_sel");
extern s32 camp_menu_scroll_bar asm("camp_menu_scroll_bar");
/*TARGET 002700f0*/
/* Sets up the level menu: header objects, then up to 8 entries (436-byte
   objects at base+24740), then the list control. */
void Tz__CmCustom__SetupCustom(void) asm("Tz__CmCustom__SetupCustom");
/* Sets up the level menu: header objects, then up to 8 entries (436-byte
   objects at base+24740), then the list control. */
void Tz__CmCustom__SetupCustom(void) {
    s32 id, t, cnt, k, mode, id1, big;
    u8* m;
    s32 i, j, n, r;
    u8* a;
    u8* b;
    u8* o;
    u8* q;
    i = 0;
    m = func_00257770();
    D_0035f128 = 0;
    mode = func_00287bc0();
    k = func_002570a0(26);
    t = Tz__CmCustom__CurPos2CustomType(k);
    for (; i < 2; i++) {
        for (j = 0; j < 4; j++) D_01e21ec0[i][j] = D_00373a60[t];
    }
    if (t == 0) {
        iteminfo_build(D_0035f014, 0, 10);
        Tz__ItemInfo__AddKnowItemInfo(D_0035f014);
        Tz__ItemInfo__MakeEmptyMsg(D_0035f014, -1);
        Tz__ItemInfo__SortItemInfo(D_0035f014);
        cnt = func_00281f18(D_0035f014);
        Tz__ItemInfo__MakeCommandMsg(D_0035f014, 0, cnt++);
    } else if (t == 1) {
        cnt = 2;
    } else if (t == 2) {
        cnt = 2;
        if (func_002570a0(25)) cnt = 4;
    } else {
        cnt = 6;
        if (t != 3) cnt = 3;
    }
    Tz__SelHist__Create(2, -1, 0);
    big = cnt < 9;
    a = m + 1632;
    b = m + 24304;
    n = 8;
    id = tz_menu_priority;
    func_0028d8c0(m, id, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, cm_custom_type_table[t][0], cm_custom_type_table[t][2], 0);
    id++;
    id1 = id + 1;
    func_0028d980(a, id, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, D_00373a50[t], -1, -1, 0);
    func_00139620(a);
    func_0028dcc0(a, m);
    if (big) n = cnt;
    r = func_00257140(Tz__CmTop__GetItemFontColor(((CmCustomWork*)cm_custom_work)->e[k].id, 1, t == 1));
    func_0028d980(b, id1, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, r, -1, -1, 0);
    *(u8**)(b + 408) = m + k * 32 + 0xae10;
    func_0028dcc0(b, a);
    func_00139620(b);
    func_001395f8(b);
    r = func_00257140(0);
    for (i = 0; i < n; i++) {
        q = m + 24740 + i * 436;
        Tz__Select__SetItem(camp_menu_list_sel, i, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, -1, D_01e21ec0[0], D_01e21ec0[1]);
        o = func_002891b8(camp_menu_list_sel, i);
        Tz__Select__SetExOffset(camp_menu_list_sel, i, 0, func_0023aa78(o + 24));
        func_00139620(o);
        if (mode == 31 && func_002570a0(25)) {
            *(void (**)(void))(func_002891b8(camp_menu_list_sel, i) + 436) = Tz__CmCustom__DrawItemAILv;
        }
        func_0028dcc0(o, m);
        func_0028d980(q, id1, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, r, -1, -1, 0);
        func_0028dcc0(q, o);
        func_00139620(q);
        func_001395f8(q);
    }
    big = cnt < 9;
    n = 8; if (big) n = cnt;
    Tz__ScrollBar__Create(camp_menu_scroll_bar, id, func_0023c4b8(func_0023f1b0(camp_menu_lay), camp_menu_lay_unit_image),
                  func_00236ca8(((JmLayoutHead*)func_0023f1b0(camp_menu_lay))->image_freeze, camp_menu_lay_unit_seq),
                  func_002570f0(), cnt, n, m, 0);
    Tz__Select__SetPageMode(camp_menu_list_sel, 1);
    set_field28_half(camp_menu_list_sel, n);
    if (!big) Tz__Select__SetSelectMax(camp_menu_list_sel, cnt);
    Tz__CmCustom__SetIndiCustomDefaultPos();
    if ((t == 2 && Tz__CmTutorial__isDrawType(0)) || (t == 1 && Tz__CmTutorial__isDrawType(1))) {
        func_0028af18(camp_menu_list_sel, func_0028af88(camp_menu_list_sel) | 0x400);
        Tz__CmTop__CreatePadHelp(0xcbdd, -1, -1);
    }
    func_00287cc0(0);
    Tz__CmCustom__UpdateIndiCustomList();
}
}  // namespace n002700f0

// 00270648 (was src/anon/batch_w1607.cpp)
namespace n00270648 {
struct E270 { s16 id; s8 a; s8 b; u8 pad[4]; };
struct T270 { u8 pad[3]; s8 h3; u8 pad2[4]; E270 e[1]; };
struct L270 { u16 id; u16 pad[2]; };
struct R270 { u8 pad[5]; u8 f5; };
extern s32 camp_menu_list_sel asm("camp_menu_list_sel");
extern T270* cm_custom_work asm("cm_custom_work");
extern s32 D_0035f014 asm("D_0035f014");
extern s32 camp_menu_scroll_bar asm("camp_menu_scroll_bar");
s32 func_002570a0(s32) asm("func_002570a0");
u32 Tz__CmCustom__CurPos2CustomType(s32) asm("Tz__CmCustom__CurPos2CustomType");
s32 func_00281f18(s32) asm("func_00281f18");
L270* func_00281f20(s32) asm("func_00281f20");
R270* Tz__CmCustom__GetFriendInfo(s32, s32) asm("Tz__CmCustom__GetFriendInfo");
void Tz__Select__SetCurrent(s32, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void Tz__Select__SetSelectTop(s32, s32) asm("Tz__Select__SetSelectTop");
void Tz__ScrollBar__SetPos(s32, s32) asm("Tz__ScrollBar__SetPos");
// Puts the cursor of a member's Customize list back on the default row for the
// current custom type, and updates the scroll bar.
/*TARGET 00270648*/
void Tz__CmCustom__SetIndiCustomDefaultPos(void) asm("Tz__CmCustom__SetIndiCustomDefaultPos");
void Tz__CmCustom__SetIndiCustomDefaultPos(void) {
    s32 max = 0;
    s32 cur = 0;
    s32 top = 0;
    s32 idx = func_002570a0(26);
    s32 i;
    switch (Tz__CmCustom__CurPos2CustomType(idx)) {
    case 0: {
        s32 n = func_00281f18(D_0035f014);
        s16 id = cm_custom_work->e[idx].id;
        if (id == 0) {
            cur = 0;
        } else {
            L270* l = func_00281f20(D_0035f014);
            for (i = 0; i < n; i++) {
                if (l[i].id == id) {
                    cur = i + 1;
                    break;
                }
            }
        }
        max = n + 1;
        break;
    }
    case 1:
        max = 2;
        cur = cm_custom_work->e[idx].a != 0;
        break;
    case 2:
        max = 2;
        if (func_002570a0(25)) {
            idx--;
            max = 4;
        }
        cur = cm_custom_work->e[idx].a != 0;
        if (func_002570a0(25) && cm_custom_work->e[idx].b == 2) cur += 2;
        break;
    case 3:
        max = 6;
        for (i = 0; i < 6; i++) {
            if (cm_custom_work->h3 == Tz__CmCustom__GetFriendInfo(3, i)->f5) {
                cur = i;
                break;
            }
        }
        break;
    case 4:
        max = 3;
        if (func_002570a0(25)) idx--;
        for (i = 0; i < 3; i++) {
            if (cm_custom_work->e[idx].b == Tz__CmCustom__GetFriendInfo(4, i)->f5) {
                cur = i;
                break;
            }
        }
        break;
    }
    if (cur >= 8) {
        top = cur - 7;
        cur = 7;
    }
    if (top + cur >= max) {
        top = cur - max + 1;
        cur = max - 1;
    }
    Tz__Select__SetCurrent(camp_menu_list_sel, cur, 0, -1, -1);
    Tz__Select__SetSelectTop(camp_menu_list_sel, top);
    Tz__ScrollBar__SetPos(camp_menu_scroll_bar, top);
}
}  // namespace n00270648

// 002708c0 (was src/anon/batch_w3682.cpp)
namespace n002708c0 {
s32 func_00242848(s32) asm("func_00242848");
s32 func_00256e80(void) asm("func_00256e80");
s32 cmtop_list_obj_exists(void) asm("cmtop_list_obj_exists");
s32 func_002570a0(s32) asm("func_002570a0");
void Tz__CMenuHelp__FadeOut(void) asm("Tz__CMenuHelp__FadeOut");
void Tz__CmCustom__SetupCustomList(void) asm("Tz__CmCustom__SetupCustomList");
void Tz__CmCustom__SetupAutoConfirm(void) asm("Tz__CmCustom__SetupAutoConfirm");
void func_00270c70(s32) asm("func_00270c70");
void Tz__CmCustom__FadeOutAll(void) asm("Tz__CmCustom__FadeOutAll");
void cmcustom_leave_list_all(void) asm("cmcustom_leave_list_all");
s32 cmcustom_any_obj_or_scroll_busy(void) asm("cmcustom_any_obj_or_scroll_busy");
void Tz__CmCustom__SetLoopList(void) asm("Tz__CmCustom__SetLoopList");
s32 cmcustom_sel_anim_matches(void) asm("cmcustom_sel_anim_matches");
s32 Tz__CmCustom__CurPos2CustomType(s32) asm("Tz__CmCustom__CurPos2CustomType");
void Tz__CmCustom__UpdateHelpMess(s32) asm("Tz__CmCustom__UpdateHelpMess");
void cmcustom_change_selected(void) asm("cmcustom_change_selected");
s32 Tz__CmCustom__ChangeAutoReplenishment(void) asm("Tz__CmCustom__ChangeAutoReplenishment");
s32 Tz__CmCustom__isTakeOff(void) asm("Tz__CmCustom__isTakeOff");
void cmtutorial_start(s32, s32) asm("cmtutorial_start");
s32 func_00287bc0(void) asm("func_00287bc0");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_00287c00(s32) asm("func_00287c00");
void func_00287c30(void) asm("func_00287c30");
void func_00287c90(s32) asm("func_00287c90");
void func_00287cc0(s32) asm("func_00287cc0");
s32 func_00287cd0(void) asm("func_00287cd0");
void func_00287da0(void) asm("func_00287da0");
s32 Tz__MenuBase__PadSE(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
void global_zero_4dwords(void) asm("global_zero_4dwords");
s32 func_00288040(void) asm("func_00288040");
s32 func_00289310(s32) asm("func_00289310");
s32 select_update_input(s32) asm("select_update_input");
s32 func_0028afa8(s32) asm("func_0028afa8");
void Tz__SelHist__FadeOut(s32) asm("Tz__SelHist__FadeOut");
void func_0028f7e8(s32) asm("func_0028f7e8");
s32 Tz__SelHist__isExist(s32) asm("Tz__SelHist__isExist");
void func_0028fa98(s32) asm("func_0028fa98");
void func_00273e88(void) asm("func_00273e88");
extern s32 camp_menu_list_sel asm("camp_menu_list_sel");
extern s8 D_0035f128 asm("D_0035f128");
extern s8* cm_custom_work asm("cm_custom_work");
// Per-frame control of the Customize page member list: moves the cursor, opens
// the member's list or changes auto-replenishment.
/*TARGET 002708c0*/
void Tz__CmCustom__CtrlCustom(void) asm("Tz__CmCustom__CtrlCustom");
void Tz__CmCustom__CtrlCustom(void)
{
    s32 sel = select_update_input(camp_menu_list_sel);
    s32 st = func_00287cd0();
    func_00287bc0();
    if (st == 2) {
        if (cmcustom_any_obj_or_scroll_busy() || Tz__SelHist__isExist(2) || cmtop_list_obj_exists()) {
            if (sel != -1 || func_00289310(camp_menu_list_sel)) {
                menu_pad_mask_add(0);
                cmcustom_leave_list_all();
            }
            return;
        }
        if (D_0035f128) {
            Tz__CmCustom__ChangeAutoReplenishment();
            func_00270c70(func_002570a0(25));
            D_0035f128 = 0;
        }
        func_00287c30();
        func_0028f7e8(2);
        Tz__CmCustom__SetupCustomList();
        return;
    }
    if ((sel != -1 || func_00289310(camp_menu_list_sel)) && !cmcustom_sel_anim_matches()) {
        Tz__CmCustom__SetLoopList();
        func_0028fa98(-1);
    }
    if (st == 0 && cmcustom_sel_anim_matches()) {
        Tz__CmCustom__UpdateHelpMess(1);
        func_00287c90(1);
    }
    s32 n = func_0028afa8(camp_menu_list_sel);
    if (func_00242848(Tz__MenuBase__PadSE(sel, func_00289310(camp_menu_list_sel), 1, (s32)func_00273e88, 1)) == 0) {
        s32 off;
        if (D_0035f128) sel = -2;
        switch (sel) {
        case -1: break;
        case -7: {
            s32 r = Tz__CmCustom__CurPos2CustomType(func_002570a0(26));
            n = func_00287bc0();
            func_00287bd0(37, 0);
            if (r == 2) cmtutorial_start(0, n);
            else if (r == 1) cmtutorial_start(1, n);
            break;
        }
        case -2:
            Tz__CMenuHelp__FadeOut();
            Tz__SelHist__FadeOut(2);
            func_00256e80();
            goto C;
        case -4:
            func_00287da0();
            break;
        default:
            if (sel >= 0 && sel < n) {
                n = func_002570a0(26);
                if (Tz__CmCustom__CurPos2CustomType(n) == 2) {
                    if (func_002570a0(25)) n--;
                    off = n * 8;
                    n = ((CmCustomWork*)(off + (s32)cm_custom_work))->e[0].a != 0;
                    if (func_002570a0(25)) {
                        if (((CmCustomWork*)(off + (s32)cm_custom_work))->e[0].b == 2) n += 2;
                    }
                    if (n == sel) goto B;
                    if (Tz__CmCustom__isTakeOff()) {
                        Tz__CmCustom__SetupAutoConfirm();
                        func_00287bd0(28, 0);
                        break;
                    }
                }
                cmcustom_change_selected();
            B:
                Tz__CMenuHelp__FadeOut();
                func_00256e80();
                Tz__SelHist__FadeOut(2);
            C:
                Tz__CmCustom__FadeOutAll();
                func_00287cc0(2);
                {
                    s32 r = func_002570a0(25);
                    s32 v = 26;
                    if (r) v = 27;
                    func_00287c00(v);
                }
            }
            break;
        }
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n002708c0

// .rodata 0x37394c-0x373958
extern const u32 R_0037394c[3] asm("D_0037394c") __attribute__((aligned(4))) = { 0xffff, 0x80000000, 0x50 };

// 00270c70 (was src/anon/batch_w3839_nsa.cpp)
namespace n00270c70 {
struct W1712Entry {
    s16 id;
    s8 flag;
    u8 level;
    u8 pad[4];
};
struct W1712List {
    s8 numDrive;
    s8 numParty;
    s8 numSummon;
    u8 b3;
    s8 total;
    u8 pad[3];
    W1712Entry e[18];
};
struct W1712Sheet {
    u8 pad0[0x12];
    u8 count;
    u8 pad13[0x34 - 0x13];
    u16 a34[8];
    u16 a44[8];
    struct { u16 id : 15; u16 on : 1; } a54[80];
    u8 xf4;
    u8 xf5[1];
};
struct W1712Item {
    u16 id;
    u8 type;
};
struct W1712Rec {
    u8 pad[6];
    u8 kind;
};
void cmcustom_get_type_table(s32, s8**, s32*) asm("cmcustom_get_type_table");
u32 Tz__CmCustom__Command2Item(u32) asm("Tz__CmCustom__Command2Item");
s32 YS__ITEM__MagicToItem(s32) asm("YS__ITEM__MagicToItem");
W1712Rec* YS__ITEM_TABLE__Get(s32) asm("YS__ITEM_TABLE__Get");
s32 kn__FriendSaveRam__item2index(s16, s32) asm("kn__FriendSaveRam__item2index");
u8* W1712_getSaveRam(void) asm("_Z10getSaveRamv");
void W1712_memset(void*, s32, u32) asm("_Z6memsetjjjj");
u8* W1712_GetSheet(void*, s32) asm("_ZN2Tz9PartyInfo8GetSheetEi");
s32 W1712_HasAnsemEntry(u32) asm("_ZN2Tz6JmInfo13HasAnsemEntryEj");
W1712Item* W1712_ItemEach(W1712Item*) asm("_ZN2YS10ITEM_TABLE4EachEPKS0_");
u8 W1712_GetMpDriveStatus(s32) asm("_ZN2YS5MAGIC16GetMpDriveStatusEi");
extern void* cm_top_party_info asm("cm_top_party_info");
extern W1712List* cm_custom_work asm("cm_custom_work");
void W1712_func(s32 arg0) asm("_Z17ctarget0_00270c70v");
// Builds the Customize list for party member `arg0`: counts and fills items,
// magic, summons and Drive forms the member can use, from the save data.
/*TARGET 00270c70*/
void W1712_func(s32 arg0) asm("_Z17ctarget0_00270c70v");
void W1712_func(s32 arg0)
{
    s32 buf[80];
    s8* list;
    s32 num;
    W1712Sheet* sheet;
    W1712Item* item = 0;
    s32 n = 0;
    s32 k;
    s32 i;
    s32 j;
    s32 cnt;
    u32 id;
    s32 x;
    s32 m;

    cmcustom_get_type_table(arg0, &list, &num);
    W1712_memset(cm_custom_work, 0, sizeof(W1712List));
    sheet = *(W1712Sheet**)(W1712_GetSheet(cm_top_party_info, arg0) + 0x244);
    for (k = 0; k < num; k++) {
        switch (list[k]) {
        case 0:
            for (i = 0; i < 4; i++) {
                x = ((u16*)(W1712_getSaveRam() + 0x36f8))[i];
                cm_custom_work->e[n++].id = Tz__CmCustom__Command2Item(x);
            }
            break;
        case 1: {
            s32 mask = 0;
            for (i = 0; i < 6; i++) {
                buf[i] = YS__ITEM__MagicToItem(i);
            }
            while ((item = W1712_ItemEach(item)) != 0) {
                if (item->type == 0x12 && W1712_HasAnsemEntry(item->id) > 0) {
                    for (i = 0; i < 6; i++) {
                        if (buf[i] == item->id) {
                            mask |= 1 << i;
                            break;
                        }
                    }
                }
            }
            cnt = 0;
            for (i = 0; i < 6; i++) {
                if ((u8)((mask >> i) & 1)) {
                    cnt++;
                    cm_custom_work->e[n].id = buf[i];
                    cm_custom_work->e[n++].flag = W1712_GetMpDriveStatus(i);
                }
            }
            cm_custom_work->numDrive = cnt;
            break;
        }
        case 2:
            cnt = 0;
            W1712_memset(buf, 0, sizeof(buf));
            for (i = 0; i < sheet->count; i++) {
                id = sheet->a34[i];
                if (id == 0) {
                    id = sheet->a44[i];
                    if (id == 0) {
                        continue;
                    }
                }
                for (j = 0; j < cnt; j++) {
                    if ((u16)buf[j] == id) {
                        break;
                    }
                }
                if (j < cnt) {
                    continue;
                }
                if (sheet->a44[i] == id) {
                    id |= 0x80000000;
                }
                buf[cnt++] = id;
            }
            for (i = 0; i < cnt; i++) {
                cm_custom_work->e[n].id = buf[i];
                if (arg0 != 0) {
                    u8 lv = sheet->xf5[kn__FriendSaveRam__item2index(cm_custom_work->e[n].id, arg0)];
                    cm_custom_work->e[n].level = lv;
                }
                if (buf[i] & 0x80000000) {
                    cm_custom_work->e[n].flag = 1;
                }
                n++;
            }
            cm_custom_work->numParty = cnt;
            break;
        case 3:
            cm_custom_work->b3 = sheet->xf4;
            break;
        case 4: {
            s32 idx;
            cnt = 0;
            W1712_memset(buf, 0, sizeof(buf));
            for (m = 0; m < 80; m++) {
                id = sheet->a54[m].id;
                if (id != 0 && sheet->a54[m].on && YS__ITEM_TABLE__Get(id)->kind == 2) {
                    buf[cnt++] = id;
                }
            }
            for (m = 0; m < cnt; m++) {
                cm_custom_work->e[n].id = buf[m];
                cm_custom_work->e[n].flag = 1;
                if (arg0 != 0) {
                    u8 lv = sheet->xf5[kn__FriendSaveRam__item2index(cm_custom_work->e[n].id, arg0)];
                    cm_custom_work->e[n].level = lv;
                }
                n++;
            }
            item = 0;
            W1712_memset(buf, 0, sizeof(buf));
            idx = 0;
            for (;;) {
                item = W1712_ItemEach(item);
                if (item == 0) break;
                if (item->type == 0x13) {
                    for (m = 0; m < cnt; m++) {
                        if (cm_custom_work->e[m].id == item->id) {
                            buf[m] = idx;
                        }
                    }
                }
                idx++;
            }
            for (m = 0; m < cnt; m++) {
                for (j = m + 1; j < cnt; j++) {
                    if (buf[m] > buf[j]) {
                        W1712Entry t = cm_custom_work->e[m];
                        cm_custom_work->e[m] = cm_custom_work->e[j];
                        cm_custom_work->e[j] = t;
                        x = buf[m];
                        buf[m] = buf[j];
                        buf[j] = x;
                    }
                }
            }
            cm_custom_work->numSummon = cnt;
            break;
        }
        }
    }
    cm_custom_work->total = n;
    if (list[0] == 0) {
        for (k = 0; k < 4; k++) {
            if (cm_custom_work->e[k].id != 0) {
                for (i = 4; i < cm_custom_work->total; i++) {
                    if (cm_custom_work->e[k].id == cm_custom_work->e[i].id) {
                        cm_custom_work->e[k].flag = cm_custom_work->e[i].flag;
                    }
                }
            }
        }
    }
}
}  // namespace n00270c70

// 002712d8 (gap, written for the unit)
namespace n002712d8 {
extern u32 cm_top_party_info asm("cm_top_party_info");
u8* YS__ITEM_TABLE__Get(s32) asm("YS__ITEM_TABLE__Get");
s32 func_001a3570(s32) asm("func_001a3570");
u8* func_00281180(u32, s32) asm("func_00281180");
// For item `id` gives its value and how many of it party member `who` already has
// equipped in their item slots (0 for both when `id` is 0).
void func_002712d8(s32 who, s32 id, s32* num, s32* val) asm("func_002712d8");
void func_002712d8(s32 who, s32 id, s32* num, s32* val) {
    if (id == 0) {
        *num = 0;
        *val = 0;
        return;
    }
    u8* it = YS__ITEM_TABLE__Get(id);
    *val = func_001a3570(id);
    if (it[2]) return;
    u8* t = *(u8**)(func_00281180(cm_top_party_info, who) + 580);
    s32 n = 0;
    for (s32 i = 0; i < t[18]; i++) {
        if (((u16*)(t + 52))[i] == id) n++;
    }
    *num = n;
}
}  // namespace n002712d8

// 002713a0 (was src/anon/batch_w1727_nsa.cpp)
namespace n002713a0 {
extern u8 cm_custom_type_table0[] asm("cm_custom_type_table0");
extern u8 cm_custom_type_table1[] asm("cm_custom_type_table1");
static inline void set_ptr_len(u8** out_p, s32* out_n, u8* p, s32 n) {
    *out_p = p;
    *out_n = n;
}
// Returns the Customize type table (three entries), one table for Sora and another for the others.
/*TARGET 002713a0*/
void cmcustom_get_type_table(s32 a0, u8** a1, s32* a2) asm("cmcustom_get_type_table");
void cmcustom_get_type_table(s32 a0, u8** a1, s32* a2) {
    if (a0 == 0)
        set_ptr_len(a1, a2, cm_custom_type_table0, 3);
    else
        set_ptr_len(a1, a2, cm_custom_type_table1, 3);
}
}  // namespace n002713a0

