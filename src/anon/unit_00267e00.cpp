/*
 * System overview: set-up of the camp menu Equipment page (Tz::CmEquip::SetupEquip).
 * What it does in the game: builds and sorts the equipment list for the chosen member, closes the
 *   old lists and sets up the help text and confirm prompt.
 * Main functions: Tz::CmEquip::SetupEquip.
 * Globals: camp_menu_list_sel.
 * Connections: the page control in unit_00268b30.cpp; Tz::CmItem, Tz::CmAbility, Tz::CMenuHelp.
 */
// Linked unit 0x00267e00-0x00268460 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../tozawa/cmenu_stat.hpp"
#include "../tozawa/cmenu_equip.hpp"
#include "../tozawa/cmenu_top.hpp"

// 00267e00 (was src/anon/batch_w1710.cpp)
namespace n00267e00 {
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern u32 D_0035f018 asm("D_0035f018");
extern s16 D_003736c0[6] asm("D_003736c0");
extern u16 D_00373768[] asm("D_00373768");
extern u16 D_00373788[] asm("D_00373788");
s32 select_update_input(u32) asm("select_update_input");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 func_00287c10(void) asm("func_00287c10");
s32 Tz__SelHist__isExist(s32) asm("Tz__SelHist__isExist");
s32 cmtop_list_obj_exists(void) asm("cmtop_list_obj_exists");
s32 Tz__CmEquip__isExistList(void) asm("Tz__CmEquip__isExistList");
s32 Tz__ItemStat__isExist(u32) asm("Tz__ItemStat__isExist");
s32 func_00289310(u32) asm("func_00289310");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
void func_00256ea8(void) asm("func_00256ea8");
void Tz__CmEquip__LeaveList(void) asm("Tz__CmEquip__LeaveList");
void statwin_stop_all_parts(u32) asm("statwin_stop_all_parts");
void func_0028f7e8(s32) asm("func_0028f7e8");
void Tz__SelHist__LeaveAll(void) asm("Tz__SelHist__LeaveAll");
void func_00287c30(void) asm("func_00287c30");
void Tz__MenuCursor__SetPri(u32, s32) asm("Tz__MenuCursor__SetPri");
void cmequip_pack_and_sort(void) asm("cmequip_pack_and_sort");
void cmitem_setup_top(s32) asm("cmitem_setup_top");
s32 func_00257070(s32) asm("func_00257070");
void Tz__CmItem__GetEquipList(s32) asm("Tz__CmItem__GetEquipList");
void Tz__CmEquip__SetupTop(void) asm("Tz__CmEquip__SetupTop");
void Tz__CmAbility__SetupFromEquip(s32, s32) asm("Tz__CmAbility__SetupFromEquip");
void func_00268460(void) asm("func_00268460");
s32 Tz__CmEquip__isBaseLoop(void) asm("Tz__CmEquip__isBaseLoop");
void Tz__CmEquip__SetLoopList(void) asm("Tz__CmEquip__SetLoopList");
void func_00256e30(void) asm("func_00256e30");
void func_0028fa98(s32) asm("func_0028fa98");
void Tz__CmEquip__UpdateHelpMess(void) asm("Tz__CmEquip__UpdateHelpMess");
void func_00287c90(s32) asm("func_00287c90");
s32 func_0028afa8(u32) asm("func_0028afa8");
s32 Tz__MenuBase__PadSE(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
void func_0026b8f0(void) asm("func_0026b8f0");
void func_00256c40(void) asm("func_00256c40");
s32 func_002891e8(u32) asm("func_002891e8");
s32 func_0028b038(u32) asm("func_0028b038");
void func_00257050(s32, s32, s32) asm("func_00257050");
void func_00287da0(void) asm("func_00287da0");
void func_0026b860(s32) asm("func_0026b860");
void Tz__CMenuHelp__FadeOut(void) asm("Tz__CMenuHelp__FadeOut");
void Tz__SelHist__FadeOut(s32) asm("Tz__SelHist__FadeOut");
void Tz__CmEquip__FadeOutList(void) asm("Tz__CmEquip__FadeOutList");
void func_00281b30(void) asm("func_00281b30");
void func_00287cc0(s32) asm("func_00287cc0");
void func_00287c00(s32) asm("func_00287c00");
s32 func_0028b040(u32) asm("func_0028b040");
s32 func_00269508(s32) asm("func_00269508");
s32 func_00287bc0(void) asm("func_00287bc0");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void cmtutorial_start(s32, s32) asm("cmtutorial_start");
s32 cmequip_count_equippable(void) asm("cmequip_count_equippable");
void cmequip_setup_yes_no_confirm(void) asm("cmequip_setup_yes_no_confirm");
void Tz__CmEquip__CtrlAutoConfirm(void) asm("Tz__CmEquip__CtrlAutoConfirm");
void Tz__CmEquip__UpdateTopList(void) asm("Tz__CmEquip__UpdateTopList");
void func_00256e80(void) asm("func_00256e80");
s32 Tz__CmEquip__CurPos2FormType(s32) asm("Tz__CmEquip__CurPos2FormType");
void func_0028fb28(s32, s32) asm("func_0028fb28");
void Tz__ItemPicDraw__ChkLoadEntry(void) asm("Tz__ItemPicDraw__ChkLoadEntry");
void func_00281e20(void) asm("func_00281e20");
s32 func_00288040(void) asm("func_00288040");
void global_zero_4dwords(void) asm("global_zero_4dwords");
// Sets up the Equipment page: builds and sorts the equip list for the chosen
// member, closes old lists, and sets the cursor and help text.
/*TARGET 00267e00*/
void Tz__CmEquip__SetupEquip(void) asm("Tz__CmEquip__SetupEquip");
void Tz__CmEquip__SetupEquip(void)
{
    s32 sel = select_update_input(camp_menu_list_sel);
    s32 st = func_00287cd0();
    s32 mode;
    if (st == 2) {
        s32 move = 0;
        s32 next = func_00287c10();
        if (next == 1 || next == 2) move = Tz__SelHist__isExist(1);
        else if (next == 16) move = Tz__SelHist__isExist(-1);
        if (!(next == 1 || next == 2)) move = move || cmtop_list_obj_exists();
        if (Tz__CmEquip__isExistList() || move || Tz__ItemStat__isExist(D_0035f018)) {
            if (sel != -1 || func_00289310(camp_menu_list_sel)) {
                menu_pad_mask_add(0);
                if (!(next == 1 || next == 2)) func_00256ea8();
                Tz__CmEquip__LeaveList();
                statwin_stop_all_parts(D_0035f018);
                if (next == 1) {
                    func_0028f7e8(1);
                    return;
                }
                if (next == 16) {
                    Tz__SelHist__LeaveAll();
                    return;
                }
            }
            return;
        }
        mode = func_00287c10();
        func_00287c30();
        Tz__MenuCursor__SetPri(0x754a, -1);
        if (mode == 1) {
            func_0028f7e8(1);
            cmequip_pack_and_sort();
            cmitem_setup_top(-1);
            return;
        }
        if (mode == 2) {
            Tz__CmItem__GetEquipList(func_00257070(1));
            Tz__CmEquip__SetupTop();
            return;
        }
        if (mode == 16) {
            Tz__CmAbility__SetupFromEquip(16, func_00257070(1));
            return;
        }
        s32 i;
        for (i = 0; i < 6; i++) {
            if (D_003736c0[i] == mode) break;
        }
        func_00268460();
        return;
    }
    if ((sel != -1 || func_00289310(camp_menu_list_sel)) && !Tz__CmEquip__isBaseLoop()) {
        Tz__CmEquip__SetLoopList();
        func_00256e30();
        func_0028fa98(-1);
    }
    if (st == 0 && Tz__CmEquip__isBaseLoop()) {
        Tz__CmEquip__UpdateHelpMess();
        func_00287c90(1);
    }
    s32 n = func_0028afa8(camp_menu_list_sel);
    if (func_00242848(Tz__MenuBase__PadSE(sel, func_00289310(camp_menu_list_sel), 1, (s32)func_0026b8f0, 1)) == 0) {
        switch (sel) {
        case -1:
            break;
        case -4: {
            statwin_stop_all_parts(D_0035f018);
            cmequip_pack_and_sort();
            func_00256c40();
            s32 cur = func_002891e8(camp_menu_list_sel);
            func_00257050(2, cur, func_0028b038(camp_menu_list_sel));
            func_00287da0();
            break;
        }
        case -11:
        case -10:
            cmequip_pack_and_sort();
            func_0026b860(sel == -10);
            Tz__CMenuHelp__FadeOut();
            Tz__SelHist__FadeOut(1);
            Tz__CmEquip__FadeOutList();
            func_00256c40();
            func_00281b30();
            func_00287cc0(2);
            func_00287c00(2);
            func_00257050(2, 0, 0);
            break;
        case -7: {
            s32 k = func_00269508(func_0028b040(camp_menu_list_sel));
            mode = func_00287bc0();
            func_00287bd0(37, 0);
            if (k == 4) cmtutorial_start(0, mode);
            else if (k == 1) cmtutorial_start(3, mode);
            break;
        }
        case -6:
            if (cmequip_count_equippable()) {
                cmequip_setup_yes_no_confirm();
                func_00287bd0(3, 0);
            } else {
                Tz__CmEquip__CtrlAutoConfirm();
                Tz__CmEquip__UpdateTopList();
            }
            break;
        case -5: {
            cmequip_pack_and_sort();
            Tz__CMenuHelp__FadeOut();
            Tz__SelHist__FadeOut(1);
            Tz__SelHist__FadeOut(0);
            Tz__CmEquip__FadeOutList();
            func_00256e80();
            func_00256c40();
            func_00281b30();
            func_00287cc0(2);
            func_00287c00(16);
            s32 cur = func_002891e8(camp_menu_list_sel);
            func_00257050(2, cur, func_0028b038(camp_menu_list_sel));
            break;
        }
        default:
            if (sel >= 0 && sel < n) {
                s16 t = D_003736c0[func_00269508(sel)];
                if (t == 6) func_0028fb28(2, D_00373788[Tz__CmEquip__CurPos2FormType(sel)]);
                else func_0028fb28(2, D_00373768[func_00269508(sel)]);
                func_00256e80();
                Tz__CMenuHelp__FadeOut();
                Tz__CmEquip__FadeOutList();
                func_00287c90(1);
                func_00287c00(t);
                s32 cur = func_002891e8(camp_menu_list_sel);
                func_00257050(2, cur, func_0028b038(camp_menu_list_sel));
            }
            break;
        case -2: {
            Tz__CMenuHelp__FadeOut();
            Tz__SelHist__FadeOut(1);
            Tz__CmEquip__FadeOutList();
            func_00256c40();
            func_00281b30();
            func_00287cc0(2);
            func_00287c00(1);
            s32 cur = func_002891e8(camp_menu_list_sel);
            func_00257050(2, cur, func_0028b038(camp_menu_list_sel));
            break;
        }
        }
    }
    if (func_00287cd0() == 1) {
        Tz__ItemPicDraw__ChkLoadEntry();
        func_00281e20();
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n00267e00

