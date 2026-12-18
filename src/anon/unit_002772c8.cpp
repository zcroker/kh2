/*
 * System overview: setup of the camp menu Abilities page top screen (Tz::CmAbility::SetupTop).
 * What it does in the game: builds the party member selection list (one row per member from the
 *   party info) with its "new" flags and cursor history, then sets the page flags.
 * Connections: Tz::CmTop (the top camp menu), Tz::Select, Tz::SelHist, Tz::CmNewFlg, camp_menu_lay
 *   and cm_ability_work; the rest of the page is in unit_00278dd0.cpp and unit_0027a108.cpp.
 * Build: -fmove-all-movables (see the register notes in the file).
 */
// Linked unit 0x002772c8-0x00277708 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "../harata/libdk/sprite_obj.h"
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

// 002772c8 (was src/anon/batch_w3831_mam.cpp)
namespace n002772c8 {
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern u32 cm_top_party_info asm("cm_top_party_info");
extern u32 camp_menu_lay asm("camp_menu_lay");
extern u32 camp_menu_lay_unit_image asm("camp_menu_lay_unit_image");
extern u32 camp_menu_lay_unit_seq asm("camp_menu_lay_unit_seq");
extern s32 D_0035ef6c asm("D_0035ef6c");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern u8* cm_ability_work asm("cm_ability_work");
extern s32 D_00373dfc asm("D_00373dfc");
extern s32 D_00373e00 asm("D_00373e00");
u8* func_00257770(void) asm("func_00257770");
void Tz__SelHist__Create(s32, s32, s32) asm("Tz__SelHist__Create");
s32 func_00257100(s32) asm("func_00257100");
void Tz__Select__SetItem(u32, s32, u32, u32, u32, s32, s32, s32) asm("Tz__Select__SetItem");
void Tz__Select__SetExOffset(u32, s32, s32, s32) asm("Tz__Select__SetExOffset");
u8* func_002891b8(u32, s32) asm("func_002891b8");
void func_00139620(u8*) asm("func_00139620");
void func_001395f8(u8*) asm("func_001395f8");
s32 func_00281140(u32, s32) asm("func_00281140");
s32 func_00281180(u32, s32) asm("func_00281180");
s32 func_00281100(u32) asm("func_00281100");
s32 func_0023aa98(u8*) asm("func_0023aa98");
s32 Tz__CmAbility__SetupFormSelector(s32) asm("Tz__CmAbility__SetupFormSelector");
void func_00138c68(u8*, s32, s32) asm("func_00138c68");
s32 func_00257070(s32) asm("func_00257070");
s32 func_002892f8(u32) asm("func_002892f8");
void func_00257050(s32, s32, s32) asm("func_00257050");
void Tz__Select__SetCurrent(u32, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
s32 func_0028afa8(u32) asm("func_0028afa8");
void cmability_split_type_index(s32, s32*, s32*) asm("cmability_split_type_index");
s32 Tz__CmNewFlg__isAbilityNewMember(s32, s32) asm("Tz__CmNewFlg__isAbilityNewMember");
s32 Tz__CmNewFlg__isAbilityHistMember(s32, s32) asm("Tz__CmNewFlg__isAbilityHistMember");
s32 cmability_nth_type_bit(s32) asm("cmability_nth_type_bit");
s32 Tz__CmNewFlg__isAbilityNewForm(s32, s32) asm("Tz__CmNewFlg__isAbilityNewForm");
s32 Tz__CmNewFlg__isAbilityHistForm(s32, s32) asm("Tz__CmNewFlg__isAbilityHistForm");
void func_0028d8c0(u8*, s32, u32, u32, u32, s32, s32, s32) asm("func_0028d8c0");
void func_0028dcc0(u8*, u8*) asm("func_0028dcc0");
s32 func_0023aa18(u8*) asm("func_0023aa18");
s32 func_0023aa38(u8*) asm("func_0023aa38");
void Tz__CmAbility__CreateTopList(void) asm("Tz__CmAbility__CreateTopList");
void Tz__CmAbility__UpdateTopList(void) asm("Tz__CmAbility__UpdateTopList");
s32 func_0028af88(u32) asm("func_0028af88");
s32 Tz__CmTop__isEnableSelector(s32) asm("Tz__CmTop__isEnableSelector");
void Tz__CmTop__CreatePadHelp(s32, s32, s32) asm("Tz__CmTop__CreatePadHelp");
void func_0028af18(u32, s32) asm("func_0028af18");
void func_00287cc0(s32) asm("func_00287cc0");
/*TARGET 002772c8*/
// 002772c8: sets up the list in camp_menu_list_sel (first entry, up to three more entries chosen by
// func_00281180, then one row per entry), then sets its flags. Built with -fmove-all-movables.
void Tz__CmAbility__SetupTop(s32 arg) asm("Tz__CmAbility__SetupTop");
// 002772c8: sets up the list in camp_menu_list_sel (first entry, up to three more entries chosen by
// func_00281180, then one row per entry), then sets its flags. Built with -fmove-all-movables.
// One pointer variable p serves the entries and the row walk (base + 0x87d0): its live range in the
// row loop conflicts with s0, so global-alloc gives it s2 as in the original. w doubles as the first
// product term so it gets s1.
void Tz__CmAbility__SetupTop(s32 arg)
{
    s32 flag;
    s32 w;
    s32 id;
    s32 saved;
    s32 i = 1;
    u8* base = func_00257770();
    Tz__SelHist__Create(0, -1, 0);
    saved = tz_menu_priority;
    tz_menu_priority = 0x7541;
    s32 a = func_00257100(0);
    s32 b = func_00257100(1);
    Tz__Select__SetItem(camp_menu_list_sel, 0, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, -1, a, b);
    Tz__Select__SetExOffset(camp_menu_list_sel, 0, 0, -1);
    u8* p = func_002891b8(camp_menu_list_sel, 0);
    func_00139620(p);
    ((DkSpriteMessage*)p)->text = func_00281140(cm_top_party_info, 0);
    func_001395f8(p);
    s32 x = func_0023aa98(p + 0x18);
    s32 m = Tz__CmAbility__SetupFormSelector(1);
    s32 n = m + 1;
    w = func_0023aa98(func_002891b8(camp_menu_list_sel, m) + 0x18);
    { s32 q = w * m; m = q; }
    x += m;
    do {
        if (func_00281180(cm_top_party_info, i)) {
            m = func_00257100(0);
            s32 b2 = func_00257100(1);
            Tz__Select__SetItem(camp_menu_list_sel, n, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, -1, m, b2);
            p = func_002891b8(camp_menu_list_sel, n++);
            w = func_0023aa98(p + 0x18);
            func_00138c68(p, 0, x);
            x += w;
            func_00139620(p);
            ((DkSpriteMessage*)p)->text = func_00281140(cm_top_party_info, i);
            func_001395f8(p);
        }
        i++;
    } while (i < 4);
    tz_menu_priority = saved;
    cm_ability_work[6] = n;
    s32 sel = func_00257070(15);
    if (arg >= 0) {
        s32 v = 0;
        if (arg != 0) v = func_002892f8(camp_menu_list_sel) - func_00281100(cm_top_party_info) + arg;
        if (sel != v) {
            sel = v;
            func_00257050(16, 0, 0);
            func_00257050(15, v, 0);
        }
    }
    Tz__Select__SetCurrent(camp_menu_list_sel, sel, 1, 0, 2);
    i = 0;
    s32 cnt = func_0028afa8(camp_menu_list_sel);
    if (cnt > 0) {
        p = base + 0x87d0;
        do {
            cmability_split_type_index(i, &flag, &id);
            s32 c = D_0035ef6c;
            s32 r;
            if (!flag) {
                if (!Tz__CmNewFlg__isAbilityNewMember(id, -1)) goto skip;
                r = Tz__CmNewFlg__isAbilityHistMember(id, -1);
            } else {
                if (!Tz__CmNewFlg__isAbilityNewForm(cmability_nth_type_bit(id), -1)) goto skip;
                r = Tz__CmNewFlg__isAbilityHistForm(cmability_nth_type_bit(id), -1);
            }
            c = r ? D_00373e00 : D_00373dfc;
        skip:
            func_0028d8c0(p, 0x7541, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, c, -1, 0);
            u8* p3 = func_002891b8(camp_menu_list_sel, i++);
            func_0028dcc0(p, p3);
            u8* f = p3 + 0x18;
            s32 g = func_0023aa18(f);
            func_00138c68(p, g, func_0023aa38(f));
            p += 0x198;
        } while (i < cnt);
    }
    Tz__CmAbility__CreateTopList();
    Tz__CmAbility__UpdateTopList();
    s32 fl = func_0028af88(camp_menu_list_sel);
    if (Tz__CmTop__isEnableSelector(0)) {
        fl |= 0x100;
        Tz__CmTop__CreatePadHelp(0xb373, -1, -1);
    }
    func_0028af18(camp_menu_list_sel, fl);
    func_00287cc0(0);
}
}  // namespace n002772c8

