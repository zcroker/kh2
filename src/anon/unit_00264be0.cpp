/*
 * System overview: the help list of the camp menu Status page (Tz::CmStat).
 * What it does in the game: builds the list of stat lines the player can choose to read their
 *   explanation, moves its cursor and goes back to the top list.
 * Main functions: Tz::CmStat::SetupHelp, CtrlHelp.
 * Globals: cm_stat_work, camp_menu_lay, camp_menu_list_sel, camp_menu_sub_sel.
 * Connections: the rest of the Status page in unit_002640a8.cpp; Tz::CMenuHelp.
 */
// Linked unit 0x00264be0-0x002653a0 (one namespace per old matched source; class methods in their own namespace).
#include "../tozawa/cmenu_item.hpp"
#include "../tozawa/cmenu_slbase.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../common/types.h"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../tozawa/scroll_bar.hpp"
#include "../tozawa/cmenu_help.hpp"

// 00264be0 (was src/anon/batch_wcx2_gnsa.cpp)
namespace n00264be0 {
u32 func_00257770() asm("func_00257770");
u32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
void Tz__SelHist__Create(s32, s32, s32) asm("Tz__SelHist__Create");
u32 func_00257070(s32) asm("func_00257070");
void cmstat_set_top_row_mask(u32) asm("cmstat_set_top_row_mask");
void func_0028d8c0(u32, s32, u32, u32, u32, u32, s32, s32) asm("func_0028d8c0");
void func_0028d980(u32, s32, u32, u32, u32, u32, s32, s32, s32) asm("func_0028d980");
void Tz__Select__SetItem(u32, s32, u32, u32, u32, s32, s16*, s16*) asm("Tz__Select__SetItem");
void memset(u32, u32, u32) asm("memset");
u32 func_002891b8(u32, s32) asm("func_002891b8");
void func_0028dcc0(u32, u32) asm("func_0028dcc0");
void func_00139620(u32) asm("func_00139620");
void func_001395f8(u32) asm("func_001395f8");
void func_00138c10(u32, s32) asm("func_00138c10");
void func_00138c68(u32, s32, s32) asm("func_00138c68");
s32 func_0023aa18(u32) asm("func_0023aa18");
s32 func_0023aa38(u32) asm("func_0023aa38");
u32 func_00257140(s32) asm("func_00257140");
void Tz__Select__SetSelectMax(u32, s32) asm("Tz__Select__SetSelectMax");
void Tz__Select__SetCurrent(u32, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
u32 func_0028af88(u32) asm("func_0028af88");
void func_0028af18(u32, u32) asm("func_0028af18");
void Tz__Select__SetPageMode(u32, s32) asm("Tz__Select__SetPageMode");
void set_field28_half(u32, s32) asm("set_field28_half");
void Tz__CmStat__UpdateHelpList(void) asm("Tz__CmStat__UpdateHelpList");
void Tz__CmStat__UpdateTopListNum(void) asm("Tz__CmStat__UpdateTopListNum");
void Tz__CmStat__UpdateHelpMess(void) asm("Tz__CmStat__UpdateHelpMess");
void Tz__CmTop__CreatePadHelp(s32, s32, s32) asm("Tz__CmTop__CreatePadHelp");
void func_00287cc0(s32) asm("func_00287cc0");
extern u32 camp_menu_lay_unit_seq asm("camp_menu_lay_unit_seq");
extern u32 camp_menu_lay_unit_image asm("camp_menu_lay_unit_image");
extern u32 camp_menu_lay asm("camp_menu_lay");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern u32 camp_menu_sub_sel asm("camp_menu_sub_sel");
extern u32 cm_stat_work asm("cm_stat_work");
extern u32 D_0035ef6c asm("D_0035ef6c");
extern u16 D_0035ef6c_h asm("D_0035ef6c");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern s16 D_00373502 asm("D_00373502");
extern u8 D_0035f0e8 asm("D_0035f0e8");
struct Num { s16 n;  };
// Tz::CmStat work (cm_stat_work) as seen by SetupHelp.
struct CmStatWork264 {
    u8 pad_0x0[0x18];
    u32 selectable_bits;           // 0x18 bit per entry (idx 0..19); set bits are counted as selectable
    u8 pad_0x1c[4];
    u8 field_20;            // 0x20 cleared by SetupHelp
    u8 pad_0x21[0x524 - 0x21];
    u8 field_524[20][32];   // 0x524 per-entry text buffers (cleared, given to the entry sprites)
};
typedef char check_CmStatWork264_field_18[(offsetof(CmStatWork264, selectable_bits) == 0x18) ? 1 : -1];
typedef char check_CmStatWork264_field_20[(offsetof(CmStatWork264, field_20) == 0x20) ? 1 : -1];
typedef char check_CmStatWork264_field_524[(offsetof(CmStatWork264, field_524) == 0x524) ? 1 : -1];
// Sets up the help list on the Status page: creates the list of stat lines
// that can be chosen, with their texts.
/*TARGET 00264be0*/
void Tz__CmStat__SetupHelp(void) asm("Tz__CmStat__SetupHelp");
void Tz__CmStat__SetupHelp(void) {
    s32 i = 3;
    s32 cnt, col, i10, curId, fadeId;
    Num nums[4];
    u32 base = func_00257770();
    dk_obj2d_is_registered(base);
    Tz__SelHist__Create(1, -1, 0);
    cmstat_set_top_row_mask(func_00257070(0x17));
    { s16* p = &nums[0].n; while (i >= 0) { *p++ = D_0035ef6c_h; i--; } }
    s32 top = tz_menu_priority;
    func_0028d8c0(base, top - 1, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 320, 321, 0);
    curId = top + 1;
    fadeId = top + 2;
    ((CmStatWork264*)cm_stat_work)->field_20 = 0;
    memset(cm_stat_work + 0x524, 0, 0x280);
    col = D_00373502;
    for (i = 0; i < 2; i++) {
        u32 sel = i ? camp_menu_sub_sel : camp_menu_list_sel;
        cnt = 0;
        i10 = i * 10;
        s32 j;
        for (j = 0; j < 10; j++) {
            Tz__Select__SetItem(sel, j, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, -1, &nums[0].n, &nums[0].n);
            s32 idx = i10 + j;
            u32 item = func_002891b8(sel, j);
            func_0028dcc0(item, base);
            func_00139620(item);
            u32 cur = base + idx * 0x1B4 + 0x5EF0;
            func_001395f8(item);
            func_00138c10(item, col);
            s32 px = func_0023aa18(item + 0x18);
            s32 py = func_0023aa38(item + 0x18);
            func_00138c10(item, nums[0].n);
            ((DkSpriteMessage*)item)->text = 0;
            func_0028d980(cur, curId, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, func_00257140(2), -1, -1, 0);
            func_0028dcc0(cur, item);
            func_00139620(cur);
            func_001395f8(cur);
            ((DkSpriteMessage*)cur)->align_type = 1;
            func_00138c68(cur, px, py);
            *(void**)(cur + 0x198) = (void*)(cm_stat_work + idx * 32 + 0x524);
            u32 fade = base + idx * 0x198 + 0x87D0;
            func_0028d8c0(fade, fadeId, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, D_0035ef6c, -1, 0);
            func_0028dcc0(fade, item);
            func_00138c68(fade, px, py);
            if (((CmStatWork264*)cm_stat_work)->selectable_bits & (1 << idx)) cnt++;
        }
        Tz__Select__SetSelectMax(sel, cnt);
    }
    Tz__Select__SetCurrent(camp_menu_list_sel, 0, 1, 0, 2);
    Tz__Select__SetCurrent(camp_menu_sub_sel, 0, 1, 0, 2);
    u32 en = func_0028af88(camp_menu_list_sel);
    en |= 0xC0000;
    en |= 0xC000;
    en &= ~0x10;
    func_0028af18(camp_menu_list_sel, en);
    func_0028af18(camp_menu_sub_sel, en);
    Tz__Select__SetPageMode(camp_menu_list_sel, 1);
    set_field28_half(camp_menu_list_sel, 10);
    Tz__Select__SetPageMode(camp_menu_sub_sel, 1);
    set_field28_half(camp_menu_sub_sel, 10);
    Tz__CmStat__UpdateHelpList();
    Tz__CmStat__UpdateTopListNum();
    Tz__CmStat__UpdateHelpMess();
    D_0035f0e8 = 0;
    Tz__CmTop__CreatePadHelp(0xB61A, -1, -1);
    func_00287cc0(0);
}
}  // namespace n00264be0

// 00265018 (was src/anon/batch_w3692_g.cpp)
namespace n00265018 {
s32 select_update_input(s32) asm("select_update_input");
s32 func_00287cd0() asm("func_00287cd0");
s32 func_00287bc0() asm("func_00287bc0");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
void func_00287c30() asm("func_00287c30");
s32 func_0028af18(s32, s32) asm("func_0028af18");
s32 func_00289310(s32) asm("func_00289310");
void func_00287c90(s32) asm("func_00287c90");
s32 Tz__MenuBase__PadSE(s32, s32, s32, void*, s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
void func_00287da0() asm("func_00287da0");
s32 func_00288040() asm("func_00288040");
void global_zero_4dwords() asm("global_zero_4dwords");
void func_00287c00(s32) asm("func_00287c00");
void func_00287cc0(s32) asm("func_00287cc0");
u32 global_ptr_by_flag32() asm("global_ptr_by_flag32");
s32 func_00287c10() asm("func_00287c10");
s32 cmstat_is_exist_list_all() asm("cmstat_is_exist_list_all");
s32 Tz__SelHist__isExist(s32) asm("Tz__SelHist__isExist");
s32 cmtop_list_find_registered() asm("cmtop_list_find_registered");
s32 cmtop_list_obj_exists() asm("cmtop_list_obj_exists");
void cmstat_leave_list_all() asm("cmstat_leave_list_all");
void func_00256ea8() asm("func_00256ea8");
void func_0028f7e8(s32) asm("func_0028f7e8");
void Tz__CmStat__SetupTop(s32) asm("Tz__CmStat__SetupTop");
void Tz__CmStat__SetupHelp() asm("Tz__CmStat__SetupHelp");
s32 func_0028ae28(u32, s32) asm("func_0028ae28");
s32 cmstat_is_list_seq_321() asm("cmstat_is_list_seq_321");
void func_0028ab20(u32) asm("func_0028ab20");
void cmstat_set_list_seq_321() asm("cmstat_set_list_seq_321");
void func_0028fa98(s32) asm("func_0028fa98");
void func_00256e30() asm("func_00256e30");
void Tz__CmStat__FreePlayerSheet() asm("Tz__CmStat__FreePlayerSheet");
void cmstat_toggle_selector() asm("cmstat_toggle_selector");
void func_002674f8(s32) asm("func_002674f8");
void Tz__CMenuHelp__FadeOut() asm("Tz__CMenuHelp__FadeOut");
void Tz__SelHist__FadeOut(s32) asm("Tz__SelHist__FadeOut");
void cmstat_fade_out_list_all() asm("cmstat_fade_out_list_all");
void func_00256e80() asm("func_00256e80");
extern u8 D_00267590[] asm("D_00267590");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern u32 camp_menu_sub_sel asm("camp_menu_sub_sel");
extern u8 D_0035f0e8 asm("D_0035f0e8");
// Per-frame control of the help list on the Status page: moves the cursor and
// goes back to the top list.
/*TARGET 00265018*/
void Tz__CmStat__CtrlHelp(void) asm("Tz__CmStat__CtrlHelp");
void Tz__CmStat__CtrlHelp(void) {
    u32 sel = global_ptr_by_flag32();
    D_0035f0e8 = 0;
    s32 st = select_update_input(sel);
    s32 mode = func_00287cd0();
    if (mode == 2) {
        s32 f = 0;
        s32 cur = func_00287c10();
        if (cmstat_is_exist_list_all() || Tz__SelHist__isExist(1) || cmtop_list_find_registered()) f = 1;
        if (cur == 23) f = f || cmtop_list_obj_exists();
        if (f) {
            if (st != -1 || func_00289310(sel)) {
                menu_pad_mask_add(0);
                cmstat_leave_list_all();
                if (cur == 23) func_00256ea8();
            }
        } else {
            cmstat_leave_list_all();
            func_00287c30();
            s32 n = func_00287bc0();
            func_0028af18(camp_menu_list_sel, 0x73);
            func_0028af18(camp_menu_sub_sel, 0x73);
            func_0028f7e8(1);
            if (n == 23) Tz__CmStat__SetupTop(0);
            else if (n == 24) Tz__CmStat__SetupHelp();
        }
    } else {
        if (st != -1 || func_00289310(sel)) {
            if (!func_0028ae28(sel, 0) || !cmstat_is_list_seq_321()) {
                func_0028ab20(camp_menu_list_sel);
                func_0028ab20(camp_menu_sub_sel);
                cmstat_set_list_seq_321();
                func_0028fa98(-1);
                func_00256e30();
            }
        }
        if (mode == 0 && func_0028ae28(sel, 0) && cmstat_is_list_seq_321()) func_00287cc0(1);
        if (!func_00242848(Tz__MenuBase__PadSE(st, func_00289310(sel), 1, D_00267590, 1))) {
            switch (st) {
            case -4:
                Tz__CmStat__FreePlayerSheet();
                func_00287da0();
                break;
            case -13:
            case -12:
                cmstat_toggle_selector();
                break;
            case -11:
            case -10:
                func_002674f8(st == -10);
                Tz__CMenuHelp__FadeOut();
                Tz__SelHist__FadeOut(1);
                cmstat_fade_out_list_all();
                func_00287c00(func_00287bc0());
                func_00287cc0(2);
                break;
            case -1:
                break;
            case -2:
                Tz__CMenuHelp__FadeOut();
                Tz__SelHist__FadeOut(1);
                cmstat_fade_out_list_all();
                func_00256e80();
                func_00287c00(23);
                func_00287c90(1);
                break;
            }
        }
        if (func_00288040()) global_zero_4dwords();
    }
}
}  // namespace n00265018

