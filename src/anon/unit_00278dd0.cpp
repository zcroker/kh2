/*
 * System overview: control of the camp menu Abilities page (Tz::CmAbility).
 * What it does in the game: CtrlAbility is the page loop: reads input, moves through the list,
 *   turns abilities on or off (checking the AP left) and leaves the page on cancel; GetAbilityInfo
 *   collects the ability list for the chosen member and type (own, weapon, Drive form or party
 *   member abilities) with AP costs and counts.
 * Connections: YS::ITEM_TABLE (ability data), Tz::SelHist (cursor memory), Tz::CMenuHelp and
 *   camp_menu_list_sel; the list drawing is in unit_0027a108.cpp.
 */
// Linked unit 0x00278dd0-0x002793b0 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include <stdarg.h>
#include "../tozawa/menu_sound.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "unit_0027a6d8_structs.hpp"

// 00278dd0 (was src/anon/batch_w1607.cpp)
namespace n00278dd0 {
s32 func_00287bc0(void) asm("func_00287bc0");
void func_00287c00(s32) asm("func_00287c00");
void func_00287c30(void) asm("func_00287c30");
s32 func_00287cd0(void) asm("func_00287cd0");
void func_00287da0(void) asm("func_00287da0");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
void global_zero_4dwords(void) asm("global_zero_4dwords");
s32 func_00288040(void) asm("func_00288040");
void Tz__SelHist__FadeOut(s32) asm("Tz__SelHist__FadeOut");
extern s32 camp_menu_list_sel asm("camp_menu_list_sel");
void Tz__CmAbility__SelCheck(void) asm("Tz__CmAbility__SelCheck");
s32 select_update_input(s32) asm("select_update_input");
s32 func_00287c10(void) asm("func_00287c10");
s32 Tz__CmAbility__isExistAbilityList(void) asm("Tz__CmAbility__isExistAbilityList");
s32 Tz__SelHist__isExist(s32) asm("Tz__SelHist__isExist");
s32 cmtop_list_obj_exists(void) asm("cmtop_list_obj_exists");
s32 func_00289310(s32) asm("func_00289310");
void Tz__CmAbility__LeaveAbilityList(void) asm("Tz__CmAbility__LeaveAbilityList");
void Tz__CmAbility__GetAbilityInfo(void) asm("Tz__CmAbility__GetAbilityInfo");
void Tz__CmAbility__SetupSel(void) asm("Tz__CmAbility__SetupSel");
s32 cmability_sel_anim_matches(void) asm("cmability_sel_anim_matches");
void cmability_set_list_sequence(void) asm("cmability_set_list_sequence");
void func_0028fa98(s32) asm("func_0028fa98");
void Tz__CmAbility__UpdateHelpMess(void) asm("Tz__CmAbility__UpdateHelpMess");
void func_00287c90(s32) asm("func_00287c90");
s32 func_0028afa8(s32) asm("func_0028afa8");
s32 Tz__MenuBase__PadSE(s32, s32, s32, void (*)(void), s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
void Tz__CmAbility__ChgEquipAbility(void) asm("Tz__CmAbility__ChgEquipAbility");
void Tz__CMenuHelp__FadeOut(void) asm("Tz__CMenuHelp__FadeOut");
void func_00256e80(void) asm("func_00256e80");
void Tz__CmAbility__FadeOutAbilityList(void) asm("Tz__CmAbility__FadeOutAbilityList");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void cmtutorial_start(s32, s32) asm("cmtutorial_start");
// Control loop of the camp menu Abilities page: reads input, moves through the ability
// list, turns abilities on or off (checking AP) and leaves the page on cancel.
/*TARGET 00278dd0*/
void Tz__CmAbility__CtrlAbility(void) asm("Tz__CmAbility__CtrlAbility");
void Tz__CmAbility__CtrlAbility(void) {
    s32 r = select_update_input(camp_menu_list_sel);
    s32 st = func_00287cd0();
    if (st == 2) {
        s32 m = func_00287c10();
        if (Tz__CmAbility__isExistAbilityList() || Tz__SelHist__isExist(2) || cmtop_list_obj_exists()) {
            if (r != -1 || func_00289310(camp_menu_list_sel)) {
                menu_pad_mask_add(0);
                Tz__CmAbility__LeaveAbilityList();
            }
        } else {
            func_00287c30();
            if (m == 16) {
                Tz__CmAbility__GetAbilityInfo();
                Tz__CmAbility__SetupSel();
            }
        }
        return;
    }
    if ((r != -1 || func_00289310(camp_menu_list_sel)) && cmability_sel_anim_matches() == 0) {
        cmability_set_list_sequence();
        func_0028fa98(-1);
    }
    if (st == 0 && cmability_sel_anim_matches()) {
        Tz__CmAbility__UpdateHelpMess();
        func_00287c90(1);
    }
    {
        s32 n = func_0028afa8(camp_menu_list_sel);
        if (func_00242848(Tz__MenuBase__PadSE(r, func_00289310(camp_menu_list_sel), 1, Tz__CmAbility__SelCheck, 1)) == 0) {
            switch (r) {
            case -1:
                break;
            default:
                if (r < 0 || r >= n) break;
                Tz__CmAbility__ChgEquipAbility();
            case -2:
                Tz__CMenuHelp__FadeOut();
                func_00256e80();
                Tz__SelHist__FadeOut(2);
                Tz__CmAbility__FadeOutAbilityList();
                func_00287c90(1);
                func_00287c00(16);
                break;
            case -7: {
                s32 m = func_00287bc0();
                func_00287bd0(37, 0);
                cmtutorial_start(2, m);
                break;
            }
            case -4:
                func_00287da0();
                break;
            }
        }
    }
    if (func_00288040()) {
        global_zero_4dwords();
    }
}
}  // namespace n00278dd0

// 00279040 (was src/anon/batch_w3809b_gnsa.c)
namespace n00279040 {
u8* func_002859a0(void) asm("func_002859a0");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 func_0028b040(u32) asm("func_0028b040");
s32 func_002570a0(s32) asm("func_002570a0");
void cmability_split_type_index(s32, s32*, s32*) asm("cmability_split_type_index");
u8* func_00281180(u32, s32) asm("func_00281180");
u8* YS__ITEM_TABLE__Get(s32) asm("YS__ITEM_TABLE__Get");
s32 func_002811b0(u32, s32) asm("func_002811b0");
s32 func_001b7818(s32) asm("func_001b7818");
void Tz__CmAbility__GetWeaponAbilityInfo(void) asm("Tz__CmAbility__GetWeaponAbilityInfo");
void Tz__CmAbility__GetFormAbilityInfo(void) asm("Tz__CmAbility__GetFormAbilityInfo");
void Tz__CmAbility__GetFriendAbilityAI(void) asm("Tz__CmAbility__GetFriendAbilityAI");
void Tz__CmAbility__CalcEquipAp(void) asm("Tz__CmAbility__CalcEquipAp");
void Tz__CmAbility__SortAbilityInfo(void) asm("Tz__CmAbility__SortAbilityInfo");
typedef struct Ent_00279040 { u16 id; u8 hi; u8 idx; s8 cat; u8 b5; s8 b6; s8 pos; } Ent_00279040;
typedef struct Hdr_00279040 { u16 h0; u16 h2; u8 pad4[3]; s8 count; u8 cnt[4]; Ent_00279040 e[1]; } Hdr_00279040;
extern Hdr_00279040* cm_ability_work asm("cm_ability_work");
extern u32 cm_top_party_info asm("cm_top_party_info");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
// Collects the ability list for the chosen member and type (own, weapon, Drive
// form or party member abilities) with AP costs and counts.
/*TARGET 00279040*/
void Tz__CmAbility__GetAbilityInfo(void) asm("Tz__CmAbility__GetAbilityInfo");
void Tz__CmAbility__GetAbilityInfo(void) {
    s32 sp0, sp4;
    u8* base = func_002859a0();
    s32 v;
    u16* src;
    s32 i, n, k;
    s32 who;
    if (func_00287bc0() == 15) v = func_0028b040(camp_menu_list_sel);
    else v = func_002570a0(15);
    cmability_split_type_index(v, &sp0, &sp4);
    who = 0;
    if (sp0 == 0) who = sp4;
    n = 0;
    i = 0;
    src = (u16*)(((CmPartyInfo27*)func_00281180(cm_top_party_info, who))->member_rec + 80);
    cm_ability_work->h2 = ((CmPartyInfo27*)func_00281180(cm_top_party_info, who))->ap_max;
    for (i = 0; i < 80; i++, src++) {
        u16 id = src[2] & 0x7fff;
        u8* info;
        Ent_00279040* e;
        if (id == 0) continue;
        info = YS__ITEM_TABLE__Get(id);
        if (sp0 != 0) {
            if (info[6] != 0) continue;
            if (!(src[2] >> 15)) continue;
        }
        cm_ability_work->e[n].id = src[2] & 0x7fff;
        cm_ability_work->e[n].hi = src[2] >> 15;
        cm_ability_work->e[n].idx = i;
        if (who == 0) {
            u16* t = (u16*)(base + 208);
            for (k = 0; k < 80; k++) {
                if (t[k] == cm_ability_work->e[n].id) break;
            }
            if (k < 80) cm_ability_work->e[n].pos = k; else cm_ability_work->e[n].pos = -1;
        } else {
            s32 row = func_001b7818(func_002811b0(cm_top_party_info, who)) - 2;
            u16* t = (u16*)(row * 96 + (u32)base + 368);
            for (k = 0; k < 48; k++) {
                if (t[k] == cm_ability_work->e[n].id) break;
            }
            if (k < 48) cm_ability_work->e[n].pos = k; else cm_ability_work->e[n].pos = -1;
        }
        switch (info[6]) {
        case 0: cm_ability_work->e[n].cat = 2; break;
        case 1: case 2: cm_ability_work->e[n].cat = 0; break;
        case 3: cm_ability_work->e[n].cat = 1; break;
        }
        cm_ability_work->e[n].b5 = info[7];
        cm_ability_work->e[n].b6 = -1;
        n++;
    }
    // count goes through k (the loop counter variable reused): one more reader of n, which keeps n in s5 and who in s6
    k = n;
    cm_ability_work->count = k;
    Tz__CmAbility__GetWeaponAbilityInfo();
    Tz__CmAbility__GetFormAbilityInfo();
    Tz__CmAbility__GetFriendAbilityAI();
    Tz__CmAbility__CalcEquipAp();
    for (i = 0; i < 4; i++) cm_ability_work->cnt[i] = 0;
    for (i = 0; i < cm_ability_work->count; i++) cm_ability_work->cnt[cm_ability_work->e[i].cat]++;
    Tz__CmAbility__SortAbilityInfo();
}
}  // namespace n00279040

