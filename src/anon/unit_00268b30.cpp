/*
 * System overview: the Equipment page of the camp menu (Tz::CmEquip).
 * What it does in the game: moves the cursor between party members and equipment rows, shows the
 *   ability that the selected equipment grants, puts the cursor back on its default entry and handles
 *   the warning window shown when an equip change would remove an ability.
 * Main functions: Tz::CmEquip::CtrlEquip, SetupTitleAbility, SetEquipDefaultPos,
 *   SetupAbilityWarning, CtrlAbilityWarning, CurPos2FormType, the top list control step.
 * Globals: cm_equip_work, camp_menu_lay, camp_menu_list_sel, camp_menu_scroll_bar.
 * Connections: Tz::CmTop, Tz::Select, Tz::SelHist and YS::ITEM_TABLE.
 */
// Linked unit 0x00268b30-0x00269658 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include <stdarg.h>
#include "../tozawa/item_info.hpp"

// 00268b30 (was src/anon/batch_w94.cpp)
namespace n00268b30 {
u8* func_00257770(void) asm("func_00257770");
s32 func_00287bc0(void) asm("func_00287bc0");
u32 func_002570a0(s32) asm("func_002570a0");
u32 Tz__CmEquip__GetItemTbl(u32, s32) asm("Tz__CmEquip__GetItemTbl");
u16* YS__ITEM_TABLE__get_param(u32) asm("YS__ITEM_TABLE__get_param");
u16* YS__ITEM_TABLE__Get(u16) asm("YS__ITEM_TABLE__Get");
// table24_find_by_id
u32 func_00257140(s32) asm("func_00257140");
void func_0028d980(u8*, s32, u32, u32, u32, u32, s32, s32, s32) asm("func_0028d980");
u32 YS__MESSAGE__Get(u16) asm("YS__MESSAGE__Get");
void func_0028dcc0(u8*, u8*) asm("func_0028dcc0");
void func_00139620(u8*) asm("func_00139620");
void func_001395f8(u8*) asm("func_001395f8");
u32 func_0023aa18(u8*) asm("func_0023aa18");
u32 func_0023aa38(u8*) asm("func_0023aa38");
u32 func_0023aa98(u8*) asm("func_0023aa98");
void func_00138c68(u8*, u32, u32) asm("func_00138c68");
extern u32 camp_menu_lay_unit_seq asm("camp_menu_lay_unit_seq");
extern u32 camp_menu_lay_unit_image asm("camp_menu_lay_unit_image");
extern u32 camp_menu_lay asm("camp_menu_lay");
// Layout item at w + 2504 (set up by func_0028d980).
struct CmTitleItem {
    u8 pad_0x0[0x198];
    u32 msg;    // 0x198 message string
    u8 pad_0x19c[0xc];
    u32 field_1a8;    // 0x1a8
    u8 pad_0x1ac[4];
    u32 field_1b0;    // 0x1b0
};
typedef char check_CmTitleItem_field_198[((u32)&((CmTitleItem*)0)->msg == 0x198) ? 1 : -1];
typedef char check_CmTitleItem_field_1a8[((u32)&((CmTitleItem*)0)->field_1a8 == 0x1a8) ? 1 : -1];
typedef char check_CmTitleItem_field_1b0[((u32)&((CmTitleItem*)0)->field_1b0 == 0x1b0) ? 1 : -1];
// Camp menu equip page: in modes 5-6, shows the ability granted by the selected
// equipment as a title message sprite placed by the layout.
/*TARGET 00268b30*/
void Tz__CmEquip__SetupTitleAbility(s32 idx) asm("Tz__CmEquip__SetupTitleAbility");
void Tz__CmEquip__SetupTitleAbility(s32 idx) {
    u8* w = func_00257770();
    u32 st = func_00287bc0();
    if (st - 5 >= 2) return;
    u16 id = YS__ITEM_TABLE__get_param(Tz__CmEquip__GetItemTbl(func_002570a0(2), 2))[1];
    if (!id) return;
    u8* o = w + 2504;
    id = YS__ITEM_TABLE__Get(id)[4];
    u8* m = w + 1656;
    func_0028d980(o, idx + 1, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, func_00257140(2), -1, -1, 0);
    ((CmTitleItem*)o)->msg = YS__MESSAGE__Get(id);
    func_0028dcc0(o, w + 1632);
    func_00139620(o);
    func_001395f8(o);
    u32 a = func_0023aa18(m);
    u32 b = func_0023aa38(m);
    u32 c = func_0023aa98(m);
    func_00138c68(o, a, b);
    ((CmTitleItem*)o)->field_1a8 = c;
    ((CmTitleItem*)o)->field_1b0 = 1;
}
}  // namespace n00268b30

// 00268c68 (was src/anon/batch_w92.cpp)
namespace n00268c68 {
struct E268 { u16 id; u16 pad[2]; };
s32 func_002570a0(s32) asm("func_002570a0");
u32 func_00269508(s32) asm("func_00269508");
s32 func_00281f18(u32) asm("func_00281f18");
u32 func_00257130(void) asm("func_00257130");
E268* func_00281f20(u32) asm("func_00281f20");
void Tz__Select__SetCurrent(u32, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void Tz__Select__SetSelectTop(u32, s32) asm("Tz__Select__SetSelectTop");
// obj_set_signed18
void Tz__ScrollBar__SetPos(u32, s32) asm("Tz__ScrollBar__SetPos");
extern u32 cm_equip_work asm("cm_equip_work");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern u32 camp_menu_scroll_bar asm("camp_menu_scroll_bar");
// Puts the camp menu Equipment page cursor and scroll bar back on their default entry
// for the current party member.
/*TARGET 00268c68*/
void Tz__CmEquip__SetEquipDefaultPos(void) asm("Tz__CmEquip__SetEquipDefaultPos");
void Tz__CmEquip__SetEquipDefaultPos(void) {
    s32 cur = 0;
    s32 top = 0;
    s32 k = func_002570a0(2);
    u32 mode = func_00269508(k);
    s32 n = func_00281f18(cm_equip_work);
    u16 id = func_00281f20(func_00257130())[k].id;
    if (id) {
        E268* p = func_00281f20(cm_equip_work);
        for (s32 i = 0; i < n; i++, p++) {
            if (p->id == id) {
                cur = i;
                if (mode >= 2) cur = i + 1;
                break;
            }
        }
    }
    if (mode >= 2) n++;
    if (cur >= 8) {
        top = cur - 7;
        cur = 7;
    }
    if (n != 0 && top + cur >= n) {
        top = cur - n + 1;
        cur = n - 1;
    }
    Tz__Select__SetCurrent(camp_menu_list_sel, cur, 0, -1, -1);
    Tz__Select__SetSelectTop(camp_menu_list_sel, top);  // obj_set_signed18
    Tz__ScrollBar__SetPos(camp_menu_scroll_bar, top);
}
}  // namespace n00268c68

// 00268db8 (was src/anon/batch_wcx2.cpp)
// shared by the functions below (was copied into each namespace)
struct VecD;
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));

namespace n00268db8 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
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
// 0x002648b8: definition moved into src/anon/unit_002640a8.cpp

// ---- 00268db8
extern void* D_0035f01c_8db8 asm("camp_menu_list_sel");
extern void* D_0035f018_8db8 asm("D_0035f018");
extern void* D_0035f010_8db8 asm("cm_top_party_info");
extern void* cm_equip_work asm("cm_equip_work");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 select_update_input(void* s) asm("select_update_input");
s32 func_00289310_8db8(void* s) asm("func_00289310");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 Tz__CmEquip__isExistList(void) asm("Tz__CmEquip__isExistList");
s32 Tz__ItemStat__isExist(void* p) asm("Tz__ItemStat__isExist");
s32 Tz__SelHist__isExist(s32 a) asm("Tz__SelHist__isExist");
s32 cmtop_list_obj_exists(void) asm("cmtop_list_obj_exists");
s32 cmtop_list_find_registered(void) asm("cmtop_list_find_registered");
void menu_pad_mask_add(s32 a) asm("menu_pad_mask_add");
void func_00256c40(void) asm("func_00256c40");
void Tz__CmEquip__LeaveList(void) asm("Tz__CmEquip__LeaveList");
void statwin_stop_all_parts(void* p) asm("statwin_stop_all_parts");
s32 func_00287c10(void) asm("func_00287c10");
void func_00287c30(void) asm("func_00287c30");
void func_0028f7e8(s32 a) asm("func_0028f7e8");
void Tz__CmEquip__CheckAutoReplenishment(void) asm("Tz__CmEquip__CheckAutoReplenishment");
s32 func_00257070(s32 a) asm("func_00257070");
// Record returned by func_00281180; only the word passed to YS__PARTRAM__recharge is known.
struct CmMemberRec {
    u8 pad_0x0[0x244];
    u32 partram;    // 0x244 YS::PARTRAM handle
};
typedef char check_CmMemberRec_field_244[((u32)&((CmMemberRec*)0)->partram == 0x244) ? 1 : -1];
CmMemberRec* func_00281180(void* p, s32 i) asm("func_00281180");
void YS__PARTRAM__recharge(u32 a) asm("YS__PARTRAM__recharge");
void Tz__CmEquip__SetupTop(void) asm("Tz__CmEquip__SetupTop");
s32 Tz__CmEquip__isBaseLoop(void) asm("Tz__CmEquip__isBaseLoop");
void Tz__CmEquip__SetLoopList(void) asm("Tz__CmEquip__SetLoopList");
void func_0028fa98(s32 a) asm("func_0028fa98");
void Tz__CmEquip__UpdateHelpMess(void) asm("Tz__CmEquip__UpdateHelpMess");
void func_00287c90(s32 a) asm("func_00287c90");
s32 func_0028afa8_8db8(void* s) asm("func_0028afa8");
void func_0026b8f0(void) asm("func_0026b8f0");
s32 func_00287df0_8db8(s32 a, s32 b, s32 c, void (*d)(void), s32 e) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32 a) asm("func_00242848");
struct Ent268 { u16 id; u8 pad[4]; };
Ent268* func_00281f20(void* p) asm("func_00281f20");
s32 Tz__CmEquip__isApFull(void) asm("Tz__CmEquip__isApFull");
void Tz__CmEquip__SetupAbilityWarning(void) asm("Tz__CmEquip__SetupAbilityWarning");
void func_00287bd0(s32 a, s32 b) asm("func_00287bd0");
void func_00287c00(s32 m) asm("func_00287c00");
void Tz__ItemPicDraw__ChkLoadEntry(void) asm("Tz__ItemPicDraw__ChkLoadEntry");
void func_00281e20(void) asm("func_00281e20");
s32 func_00288040(void) asm("func_00288040");
void global_zero_4dwords(void) asm("global_zero_4dwords");
// global_zero_4dwords
void cmequip_equip_selected(u32 id) asm("cmequip_equip_selected");
void Tz__SelHist__FadeOut(s32 a) asm("Tz__SelHist__FadeOut");
// record884_refresh_by_index
void func_00256e80(void) asm("func_00256e80");
void Tz__CMenuHelp__FadeOut(void) asm("Tz__CMenuHelp__FadeOut");
// sync_global_index_if_changed
void Tz__CmEquip__FadeOutList(void) asm("Tz__CmEquip__FadeOutList");
void func_00281b30_8db8(void) asm("func_00281b30");
void cmtutorial_start(s32 a, s32 b) asm("cmtutorial_start");
void func_00287cc0(s32 s) asm("func_00287cc0");
void cmequip_pack_and_sort(void) asm("cmequip_pack_and_sort");
void func_00287da0(void) asm("func_00287da0");
/*TARGET 00268db8*/
// Item-list menu: per-frame state update.
void Tz__CmEquip__CtrlEquip(void) asm("Tz__CmEquip__CtrlEquip");
// Item-list menu: per-frame state update.
void Tz__CmEquip__CtrlEquip(void) {
    s32 busy = 0;
    s32 cur = select_update_input(D_0035f01c_8db8);
    s32 st = func_00287cd0();
    s32 mode = func_00287bc0();
    if (st == 2) {
        if (Tz__CmEquip__isExistList() || Tz__ItemStat__isExist(D_0035f018_8db8) || Tz__SelHist__isExist(2) || cmtop_list_obj_exists()) busy = 1;
        if (busy || cmtop_list_find_registered()) {
            if (cur == -1 && !func_00289310_8db8(D_0035f01c_8db8)) return;
            menu_pad_mask_add(0);
            func_00256c40();
            Tz__CmEquip__LeaveList();
            statwin_stop_all_parts(D_0035f018_8db8);
            return;
        }
        func_00287c10();
        func_00287c30();
        func_0028f7e8(2);
        Tz__CmEquip__CheckAutoReplenishment();
        YS__PARTRAM__recharge(func_00281180(D_0035f010_8db8, func_00257070(1))->partram);
        Tz__CmEquip__SetupTop();
        return;
    }
    if (cur != -1 || func_00289310_8db8(D_0035f01c_8db8)) {
        if (!Tz__CmEquip__isBaseLoop()) {
            Tz__CmEquip__SetLoopList();
            func_0028fa98(-1);
        }
    }
    if (st == 0 && Tz__CmEquip__isBaseLoop()) {
        Tz__CmEquip__UpdateHelpMess();
        func_00287c90(1);
    }
    s32 max = func_0028afa8_8db8(D_0035f01c_8db8);
    if (!func_00242848(func_00287df0_8db8(cur, func_00289310_8db8(D_0035f01c_8db8), 1, func_0026b8f0, 1))) {
        switch (cur) {
        case -4:
            cmequip_pack_and_sort();
            statwin_stop_all_parts(D_0035f018_8db8);
            Tz__CmEquip__CheckAutoReplenishment();
            YS__PARTRAM__recharge(func_00281180(D_0035f010_8db8, func_00257070(1))->partram);
            func_00287da0();
            break;
        case -7:
            func_00287bd0(37, 0);
            if (mode == 9) cmtutorial_start(0, 9);
            else if (mode == 6) cmtutorial_start(3, 6);
            break;
        case -2:
            Tz__CMenuHelp__FadeOut();  // sync_global_index_if_changed
            Tz__SelHist__FadeOut(2);  // record884_refresh_by_index
            func_00256e80();
            Tz__CmEquip__FadeOutList();
            func_00281b30_8db8();
            func_00287cc0(2);
            func_00287c00(2);
            break;
        case -1:
            break;
        default:
            if (cur >= 0 && cur < max) {
                Ent268* tbl = func_00281f20(cm_equip_work);
                if (Tz__CmEquip__isApFull()) {
                    Tz__CmEquip__SetupAbilityWarning();
                    func_00287bd0(4, 0);
                    func_00287c00(mode);
                } else {
                    s32 idx = cur - (mode != 5 && mode != 6);
                    cmequip_equip_selected(idx >= 0 ? tbl[idx].id : 0);
                    Tz__SelHist__FadeOut(2);  // record884_refresh_by_index
                    func_00256e80();
                    Tz__CMenuHelp__FadeOut();  // sync_global_index_if_changed
                    Tz__CmEquip__FadeOutList();
                    func_00281b30_8db8();
                    func_00287c90(1);
                    func_00287c00(2);
                }
            }
            break;
        }
    }
    if (func_00287cd0() == 1) {
        Tz__ItemPicDraw__ChkLoadEntry();
        func_00281e20();
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n00268db8

// 002691c8 (was src/anon/batch_w7.cpp)
namespace n002691c8 {
void Tz__CmTop__SetupWarningWin(u32, u32) asm("Tz__CmTop__SetupWarningWin");
void Tz__CmTop__SetupWarningConfirm(u32) asm("Tz__CmTop__SetupWarningConfirm");
void func_00287cc0(u32) asm("func_00287cc0");
/*TARGET 002691c8*/
// 0x00258a88: definition moved into src/anon/unit_002588e8.cpp

void cmequip_setup_yes_no_confirm(void) asm("cmequip_setup_yes_no_confirm");
// 0x00258a88: definition moved into src/anon/unit_002588e8.cpp

void cmequip_setup_yes_no_confirm(void) {
    Tz__CmTop__SetupWarningWin(0x846a, 0);
    Tz__CmTop__SetupWarningConfirm(1);
    func_00287cc0(0);
}
}  // namespace n002691c8

// 002691f8 (was src/anon/batch_wcx2.cpp)
namespace n002691f8 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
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
extern u32 camp_menu_confirm_sel asm("camp_menu_confirm_sel");
// --------------------
s32 func_00289380_x8962(s32) asm("select_update_input");
s32 func_00287cd0() asm("func_00287cd0");
void func_00287bc0_x8964() asm("func_00287bc0");
s32 func_002576d0() asm("func_002576d0");
void func_002575a8() asm("func_002575a8");
void func_00287c30() asm("func_00287c30");
void func_00287cc0(s32) asm("func_00287cc0");
s32 func_00289310_x8969(s32) asm("func_00289310");
s32 Tz__CmTop__isLoopWarningWin(s32) asm("Tz__CmTop__isLoopWarningWin");
void func_00257670(s32) asm("func_00257670");
void func_00287c90(s32) asm("func_00287c90");
s32 Tz__MenuBase__PadSE(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
void Tz__CmEquip__CtrlAutoConfirm() asm("Tz__CmEquip__CtrlAutoConfirm");
void Tz__CmEquip__UpdateTopList() asm("Tz__CmEquip__UpdateTopList");
void func_00257530(s32) asm("func_00257530");
void func_00287c00(s32) asm("func_00287c00");
void Tz__ItemPicDraw__ChkLoadEntry() asm("Tz__ItemPicDraw__ChkLoadEntry");
void func_00281e20() asm("func_00281e20");
// Control step of the camp menu Equipment page's top list: moves the cursor between
// party members and slots and opens the chosen equip list.
/*TARGET 002691f8*/
void func_002691f8() asm("func_002691f8");
void func_002691f8() {
    s32 r = func_00289380_x8962(camp_menu_confirm_sel);
    s32 a = func_00287cd0();
    func_00287bc0_x8964();
    if (a == 2) {
        if (!func_002576d0()) {
            func_002575a8();
            func_00287c30();
            func_00287cc0(1);
        }
        return;
    }
    if (r != -1 || func_00289310_x8969(camp_menu_confirm_sel)) {
        if (!Tz__CmTop__isLoopWarningWin(0)) func_00257670(0);
    }
    if (!a && Tz__CmTop__isLoopWarningWin(0)) func_00287c90(1);
    if (!func_00242848(Tz__MenuBase__PadSE(r, func_00289310_x8969(camp_menu_confirm_sel), 0, 0, 1))) {
        switch (r) {
        case 1:
            Tz__CmEquip__CtrlAutoConfirm();
            Tz__CmEquip__UpdateTopList();
        case -2: case 0:
            func_00257530(0);
            func_00287cc0(2);
            func_00287c00(2);
            break;
        case -4: case -3: case -1:
            break;
        }
    }
    Tz__ItemPicDraw__ChkLoadEntry();
    func_00281e20();
}
}  // namespace n002691f8

// 00269378 (was src/anon/batch_w8.cpp)
namespace n00269378 {
// 0x00258dc8: definition moved into src/anon/unit_002588e8.cpp

void Tz__CmTop__SetupWarningWin(u32, u32) asm("Tz__CmTop__SetupWarningWin");
void Tz__CmTop__SetupWarningConfirm(u32) asm("Tz__CmTop__SetupWarningConfirm");
void func_00287cc0(u32) asm("func_00287cc0");
// Shows the equip "ability" warning window without a confirm prompt.
/*TARGET 00269378*/
void Tz__CmEquip__SetupAbilityWarning(void) asm("Tz__CmEquip__SetupAbilityWarning");
void Tz__CmEquip__SetupAbilityWarning(void) {
    Tz__CmTop__SetupWarningWin(0xc22e, 0);
    Tz__CmTop__SetupWarningConfirm(0);
    func_00287cc0(0);
}
}  // namespace n00269378

// 002693a8 (was src/anon/batch_w272.cpp)
namespace n002693a8 {
extern s32 camp_menu_confirm_sel asm("camp_menu_confirm_sel");
s32 select_update_input(s32) asm("select_update_input");
s32 func_00287cd0(void) asm("func_00287cd0");
void func_00287bc0(void) asm("func_00287bc0");
s32 func_002576d0(void) asm("func_002576d0");
void func_002575a8(void) asm("func_002575a8");
void func_00287c30(void) asm("func_00287c30");
void func_00287cc0(s32) asm("func_00287cc0");
s32 func_00289310(s32) asm("func_00289310");
s32 Tz__CmTop__isLoopWarningWin(s32) asm("Tz__CmTop__isLoopWarningWin");
void func_00257670(s32) asm("func_00257670");
void func_00287c90(s32) asm("func_00287c90");
s32 Tz__MenuBase__PadSE(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
void func_00257530(s32) asm("func_00257530");
void Tz__ItemPicDraw__ChkLoadEntry(void) asm("Tz__ItemPicDraw__ChkLoadEntry");
void func_00281e20(void) asm("func_00281e20");
// Handles the ability warning window on the camp menu Equipment page: waits for the
// player's choice and closes or keeps the window.
/*TARGET 002693a8*/
void Tz__CmEquip__CtrlAbilityWarning(void) asm("Tz__CmEquip__CtrlAbilityWarning");
void Tz__CmEquip__CtrlAbilityWarning(void) {
    s32 a = select_update_input(camp_menu_confirm_sel);
    s32 b = func_00287cd0();
    func_00287bc0();
    if (b == 2) {
        if (func_002576d0()) return;
        func_002575a8();
        func_00287c30();
        func_00287cc0(1);
        return;
    }
    if (a != -1 || func_00289310(camp_menu_confirm_sel)) {
        if (!Tz__CmTop__isLoopWarningWin(0)) func_00257670(0);
    }
    if (b == 0 && Tz__CmTop__isLoopWarningWin(0)) func_00287c90(1);
    if (!func_00242848(Tz__MenuBase__PadSE(a, func_00289310(camp_menu_confirm_sel), 0, 0, 1))) {
        if (a == -2) goto d;
        if (a < -1) goto e;
        if (a == -1) goto e;
        if (a != 0) goto e;
    d:
        func_00257530(0);
        func_00287cc0(2);
    e:;
    }
    Tz__ItemPicDraw__ChkLoadEntry();
    func_00281e20();
}
}  // namespace n002693a8

// 00269508 (was src/tozawa/item_info.cpp)
namespace Tz { // method 00269508
u32 func_00257130(...) asm("func_00257130");
u32 get_indexed_word(...) asm("get_indexed_word");
/*TARGET 00269508*/
// get_indexed_word

u32 ItemInfo::GetEquipMax(s32 a0) {
    u32 arr[5];
    s32 i = 0;
    while (i < 5) {
        u32 v = func_00257130();
        v = get_indexed_word(v, i);  // get_indexed_word
        arr[i] = v;
        i = i + 1;
    }

    s32 sum = 0;
    i = 0;
    while (1) {
        sum += (s32)arr[i];
        if (a0 < sum) {
            break;
        }
        i = i + 1;
        if (i >= 5) {
            break;
        }
    }

    return (u32)i;
}
}  // Tz

// 002695a0 (was src/anon/batch_w1593.cpp)
namespace n002695a0 {
// 0x00258630: definition moved into src/anon/unit_002584c8.cpp

// ---- 002695a0
u32 func_00257130() asm("func_00257130");
s32 get_indexed_word(u32, s32) asm("get_indexed_word");
s32 func_002813b8() asm("func_002813b8");
s32 func_00281420() asm("func_00281420");
// Equipment page: turns cursor row `a` (after the weapon rows) into a form type index
// (0-6) counting only the forms the player has. Returns 7 if none matches.
/*TARGET 002695a0*/
s32 Tz__CmEquip__CurPos2FormType(s32 a) asm("Tz__CmEquip__CurPos2FormType");
s32 Tz__CmEquip__CurPos2FormType(s32 a) {
    s32 v[5];
    s32 i, n;
    s32 m;
    for (i = 0; i < 5; i++) v[i] = get_indexed_word(func_00257130(), i);
    i = 0;
    m = func_002813b8() & func_00281420();
    a -= v[0];
    n = 0;
    for (; i < 7; i++) {
        if ((u8)((m >> i) & 1)) {
            if (a == n) return i;
            n++;
        }
    }
    return i;
}
}  // namespace n002695a0

