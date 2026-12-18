/*
 * System overview: the camp (pause) menu's Items page.
 * What it does in the game: shows the item categories and the stock list, lets the player use an
 * item on a party member (with warnings when it cannot be used), confirm throwing an item away,
 * and builds the equipment lists; updates list and help messages.
 * Main class: Tz::CmItem (CtrlTop, SetupStock/CtrlStock, SetupItemUse/CtrlItemUse,
 * SetupItemUseParty/CtrlItemUseParty, SetupItemUseWarning/CtrlItemUseWarning,
 * SetupItemDumpConfirm/CtrlItemDumpConfirm, CreateEquipList/GetEquipList/UpdateEquipList,
 * UpdateStockList, CreateCategory, UpdateListMess, UpdateHelpMess, DrawUpdate,
 * FadeOutAll/LeaveAll).
 * Connections: Tz::Select and Tz::SelHist (lists), Tz::ScrollBar, Tz::CmNewFlg (new item marks),
 * Tz::ItemInfo (messages), Tz::CMenuHelp, Tz::MenuBase (pad sounds), Tz::CmTop
 * (unit_00254020.cpp).
 */
// Linked unit 0x0025f6b8-0x002632d0 (one namespace per old matched source; class methods in their own namespace).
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
#include "unit_0028c878_structs.hpp"  // SprInfo878 (func_0023f1b0 layout)
#include "unit_001a2a50_structs.hpp"  // YsItemEntry24
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../tozawa/scroll_bar.hpp"
#include "../tozawa/cmenu_help.hpp"
#include "unit_00242478_structs.hpp"  // DkSpriteMessage (DkSprite + message)

// 0025f6b8 (was src/tozawa/cmenu_item.cpp)
namespace Tz { // method 0025f6b8
u32 CmItem::isPadHelpVisible() asm("_ZN2Tz6CmItem16isPadHelpVisibleEv");
// Fades out every part of the item menu (top, categories, scroll bar, warnings, stock,
// help and pad help) in the item menu modes.
/*TARGET 0025f6b8*/
void CmItem::FadeOutAll() {
    u32 v0 = (u32)MenuBase::GetMode();
    if (v0 != 1 && v0 != 10 && v0 != 11 && v0 != 12 && v0 != 13 && v0 != 14) {
        return;
    }
    FadeOutTop();
    FadeOutCategory();
    ScrollBar::FadeOut();
    FadeOutWarn();
    FadeOutStock();
    FadeOutHelp();
    if (isPadHelpVisible() != 0) {
        CmTop::FadeOutPadHelp();
    }
}
}  // Tz

// 0025f750 (was src/tozawa/cmenu_item.cpp)
namespace Tz { // method 0025f750
// Closes every part of the camp menu item screen (top, category, stock, warnings, help,
// popup, pad help) when an item screen is open.
/*TARGET 0025f750*/
void CmItem::LeaveAll() {
    u32 v0 = (u32)MenuBase::GetMode();
    if (v0 != 1 && v0 != 10 && v0 != 11 && v0 != 12 && v0 != 13 && v0 != 14) {
        return;
    }
    LeaveTop();
    LeaveCategory();
    LeaveStock();
    LeaveWarn();
    LeaveHelp();
    LeavePopup();
    CmTop::LeavePadHelp();
}
}  // Tz

// 0025f7d8 (was src/anon/tiny_wrappers_more.cpp)
namespace n0025f7d8 {
u32 itempicdraw_reset_state(u32, u32, u32, u32) asm("_Z23itempicdraw_reset_statejjjj");
/*TARGET 0025f7d8*/
u32 func_0025f7d8(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_0025f7d8jjjj");
u32 func_0025f7d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    return itempicdraw_reset_state(a0, a1, a2, a3);
}
}  // namespace n0025f7d8

// 0025f7f0 (was src/anon/batch_w1612.cpp)
namespace n0025f7f0 {
struct E { u8 pad[408]; s32 f408; };
struct F { u8 pad[408]; };
struct Base { u8 pad[0x87d0]; F e[8]; };
extern s32 tz_menu_priority asm("tz_menu_priority");
extern void* cm_top_party_info asm("cm_top_party_info");
extern void* camp_menu_list_sel asm("camp_menu_list_sel");
extern s32 camp_menu_lay_unit_image asm("camp_menu_lay_unit_image");
extern s32 camp_menu_lay_unit_seq asm("camp_menu_lay_unit_seq");
extern s32 camp_menu_lay asm("camp_menu_lay");
extern s32 D_0037327c asm("D_0037327c");
extern s32 D_00373278 asm("D_00373278");
Base* func_00257770(void) asm("func_00257770");
void Tz__SelHist__Create(s32, s32, s32) asm("Tz__SelHist__Create");
s32 func_00281180(void*, s32) asm("func_00281180");
s32 func_00281140(void*, s32) asm("func_00281140");
s32 func_00257100(s32) asm("func_00257100");
void Tz__Select__SetItem(void*, s32, s32, s32, s32, s32, s32, s32) asm("Tz__Select__SetItem");
void Tz__Select__SetExOffset(void*, s32, s32, s32) asm("Tz__Select__SetExOffset");
E* func_002891b8(void*, s32) asm("func_002891b8");
void func_00139620(void*) asm("func_00139620");
void func_001395f8(void*) asm("func_001395f8");
s32 YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
s32 Tz__CmNewFlg__isItemNew(s32) asm("Tz__CmNewFlg__isItemNew");
s32 Tz__CmNewFlg__isItemHist(s32) asm("Tz__CmNewFlg__isItemHist");
void func_0028d8c0(void*, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
void func_0028dcc0(void*, void*) asm("func_0028dcc0");
s32 func_0023aa18(void*) asm("func_0023aa18");
s32 func_0023aa38(void*) asm("func_0023aa38");
void func_00138c68(void*, s32, s32) asm("func_00138c68");
s32 func_00257070(s32) asm("func_00257070");
void func_00257050(s32, s32, s32) asm("func_00257050");
void Tz__Select__SetCurrent(void*, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
u32 func_0028af88(void*) asm("func_0028af88");
s32 Tz__CmTop__isEnableSelector(s32) asm("Tz__CmTop__isEnableSelector");
void func_0028af18(void*, u32) asm("func_0028af18");
void func_0025f7d8(void) asm("func_0025f7d8");
void Tz__CmItem__CreateEquipList(void) asm("Tz__CmItem__CreateEquipList");
void Tz__CmItem__UpdateEquipList(void) asm("Tz__CmItem__UpdateEquipList");
void Tz__CmItem__UpdateHelpMess(void) asm("Tz__CmItem__UpdateHelpMess");
void Tz__CmTop__CreatePadHelp(s32, s32, s32) asm("Tz__CmTop__CreatePadHelp");
void func_00287cc0(s32) asm("func_00287cc0");
// Sets up the camp menu Items page list: builds the category rows (with new marks) and
// the help text; `sel` is the row to select first.
/*TARGET 0025f7f0*/
void cmitem_setup_top(s32 sel) asm("cmitem_setup_top");
void cmitem_setup_top(s32 sel) {
    s32 i, k;
    E* p;
    s32 save;
    Base* b = func_00257770();
    Tz__SelHist__Create(0, -1, 0);
    save = tz_menu_priority;
    tz_menu_priority = 30017;
    k = 0;
    for (i = 0; i < 4; i++) {
        if (func_00281180(cm_top_party_info, i)) {
            s32 x = func_00257100(0);
            Tz__Select__SetItem(camp_menu_list_sel, k, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, -1, x, func_00257100(1));
            Tz__Select__SetExOffset(camp_menu_list_sel, k, 0, -1);
            p = func_002891b8(camp_menu_list_sel, k++);
            func_00139620(p);
            p->f408 = func_00281140(cm_top_party_info, i);
            func_001395f8(p);
        }
    }
    s32 x = func_00257100(0);
    Tz__Select__SetItem(camp_menu_list_sel, k, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, -1, x, func_00257100(1));
    Tz__Select__SetExOffset(camp_menu_list_sel, k, 0, -1);
    p = func_002891b8(camp_menu_list_sel, k);
    func_00139620(p);
    p->f408 = YS__MESSAGE__Get(0x8455);
    func_001395f8(p);
    i = tz_menu_priority + 1;
    if (Tz__CmNewFlg__isItemNew(-1)) {
        s32 t = Tz__CmNewFlg__isItemHist(-1) ? D_0037327c : D_00373278;
        F* e = &b->e[k];
        func_0028d8c0(e, i, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, t, -1, 0);
        func_0028dcc0(e, p);
        s32 y = func_0023aa18((u8*)p + 24);
        func_00138c68(e, y, func_0023aa38((u8*)p + 24));
    }
    tz_menu_priority = save;
    s32 v = func_00257070(1);
    if (sel >= 0 && sel != v) {
        func_00257050(2, 0, 0);
        func_00257050(1, sel, 0);
        v = sel;
    }
    Tz__Select__SetCurrent(camp_menu_list_sel, v, 1, 0, 2);
    u32 f = func_0028af88(camp_menu_list_sel);
    if (Tz__CmTop__isEnableSelector(1)) f |= 0x100;
    func_0028af18(camp_menu_list_sel, f);
    func_0025f7d8();
    Tz__CmItem__CreateEquipList();
    Tz__CmItem__UpdateEquipList();
    Tz__CmItem__UpdateHelpMess();
    if (Tz__CmTop__isEnableSelector(1)) Tz__CmTop__CreatePadHelp(0xb619, -1, -1);
    func_00287cc0(0);
}
}  // namespace n0025f7f0

// 0025fb48 (was src/anon/batch_wcx2.cpp)
// shared by the functions below (was copied into each namespace)
struct VecD;
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));

namespace n0025fb48 {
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
// ---- 0025fb48
extern void* D_0035f01c_fb48 asm("camp_menu_list_sel");
extern void* D_0035f010_fb48 asm("cm_top_party_info");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 select_update_input(void* s) asm("select_update_input");
s32 func_00289310_fb48(void* s) asm("func_00289310");
s32 func_00287c10(void) asm("func_00287c10");
s32 Tz__CmItem__isExistTop(void) asm("Tz__CmItem__isExistTop");
s32 cmtop_list_find_registered(void) asm("cmtop_list_find_registered");
s32 cmtop_list_obj_exists(void) asm("cmtop_list_obj_exists");
s32 Tz__SelHist__isExist(s32 a) asm("Tz__SelHist__isExist");
void menu_pad_mask_add(s32 a) asm("menu_pad_mask_add");
void func_00256ea8(void) asm("func_00256ea8");
void func_00262118(void) asm("func_00262118");
void Tz__SelHist__LeaveAll(void) asm("Tz__SelHist__LeaveAll");
void func_00287c30(void) asm("func_00287c30");
void func_0028af18_fb48(void* s, u32 a) asm("func_0028af18");
void func_0028f7e8(s32 a) asm("func_0028f7e8");
void Tz__CmTop__SetupTop(void) asm("Tz__CmTop__SetupTop");
void Tz__CmEquip__SetupTop(void) asm("Tz__CmEquip__SetupTop");
s32 func_002570a0(s32 a) asm("func_002570a0");
s32 func_00281100_fb48(void* p) asm("func_00281100");
void Tz__CmAbility__SetupFromEquip(s32 a, s32 b) asm("Tz__CmAbility__SetupFromEquip");
void cmitem_set_category(s32 a) asm("cmitem_set_category");
void func_00257050_fb48(s32 a, s32 b, s32 c) asm("func_00257050");
void Tz__CmItem__SetupStock(void) asm("Tz__CmItem__SetupStock");
s32 func_0028ae28(void* s, s32 a) asm("func_0028ae28");
void func_0028ab20(void* s) asm("func_0028ab20");
void func_00256e30(void) asm("func_00256e30");
void func_0028fa98(s32 a) asm("func_0028fa98");
void func_00287c90(s32 a) asm("func_00287c90");
s32 func_0028afa8_fb48(void* s) asm("func_0028afa8");
void Tz__CmItem__SelCheck(void) asm("Tz__CmItem__SelCheck");
s32 func_00287df0_fb48(s32 a, s32 b, s32 c, void (*d)(void), s32 e) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32 a) asm("func_00242848");
s32 func_00257070(s32 a) asm("func_00257070");
s32 func_002891e8_fb48(void* s) asm("func_002891e8");
void func_00287da0(void) asm("func_00287da0");
void func_00256e80(void) asm("func_00256e80");
void Tz__CMenuHelp__FadeOut(void) asm("Tz__CMenuHelp__FadeOut");
// sync_global_index_if_changed
void Tz__SelHist__FadeOut(s32 a) asm("Tz__SelHist__FadeOut");
// record884_refresh_by_index
void func_002620a0(void) asm("func_002620a0");
void func_00287c00(s32 m) asm("func_00287c00");
u8* func_002891b8_fb48(void* p, s32 n) asm("func_002891b8");
void func_0028fb68(s32 a, u32 b) asm("func_0028fb68");
s32 func_00288040(void) asm("func_00288040");
void global_zero_4dwords(void) asm("global_zero_4dwords");
/*TARGET 0025fb48*/
// global_zero_4dwords

void Tz__CmItem__CtrlTop(void) asm("Tz__CmItem__CtrlTop");
// global_zero_4dwords

void Tz__CmItem__CtrlTop(void) {
    s32 cur = select_update_input(D_0035f01c_fb48);
    s32 st = func_00287cd0();
    if (st == 2) {
        s32 busy = 0;
        s32 next = func_00287c10();
        if (Tz__CmItem__isExistTop() || cmtop_list_find_registered()) busy = 1;
        if (next != 2) busy = busy || cmtop_list_obj_exists();
        if (busy || ((next == 0 || next == 15) && Tz__SelHist__isExist(0))) {
            if (cur == -1 && !func_00289310_fb48(D_0035f01c_fb48)) return;
            menu_pad_mask_add(0);
            if (next != 2) func_00256ea8();
            func_00262118();
            if (next == 0 || next == 15) Tz__SelHist__LeaveAll();
            return;
        }
        func_00287c30();
        func_0028af18_fb48(D_0035f01c_fb48, 115);
        if (next == 0) {
            func_0028f7e8(0);
            Tz__CmTop__SetupTop();
        } else if (next == 2) {
            Tz__CmEquip__SetupTop();
        } else if (next == 15) {
            s32 c = func_002570a0(1);
            if (!(c < func_00281100_fb48(D_0035f010_fb48))) c = 0;
            Tz__CmAbility__SetupFromEquip(15, c);
        } else {
            func_00256ea8();
            cmitem_set_category(0);
            func_00257050_fb48(10, 0, 0);
            Tz__CmItem__SetupStock();
        }
        return;
    }
    if (cur != -1 || func_00289310_fb48(D_0035f01c_fb48)) {
        if (!func_0028ae28(D_0035f01c_fb48, 0)) {
            func_0028ab20(D_0035f01c_fb48);
            func_00256e30();
            func_0028fa98(-1);
        }
    }
    if (st == 0 && func_0028ae28(D_0035f01c_fb48, 0)) func_00287c90(1);
    s32 max = func_0028afa8_fb48(D_0035f01c_fb48);
    if (!func_00242848(func_00287df0_fb48(cur, func_00289310_fb48(D_0035f01c_fb48), 1, Tz__CmItem__SelCheck, 1))) {
        s32 m;
        switch (cur) {
        case -4: {
            s32 c = func_00257070(1);
            if (func_002891e8_fb48(D_0035f01c_fb48) != c) func_00257050_fb48(2, 0, 0);
            func_00257050_fb48(1, func_002891e8_fb48(D_0035f01c_fb48), 0);
            func_00287da0();
            break;
        }
        case -5:
            func_00256e80();
            Tz__CMenuHelp__FadeOut();  // sync_global_index_if_changed
            Tz__SelHist__FadeOut(0);  // record884_refresh_by_index
            func_002620a0();
            func_00287c90(1);
            func_00287c00(15);
            {
                s32 c = func_00257070(1);
                if (func_002891e8_fb48(D_0035f01c_fb48) != c) func_00257050_fb48(2, 0, 0);
                func_00257050_fb48(1, func_002891e8_fb48(D_0035f01c_fb48), 0);
            }
            break;
        case -2:
            func_00256e80();
            Tz__CMenuHelp__FadeOut();  // sync_global_index_if_changed
            Tz__SelHist__FadeOut(0);  // record884_refresh_by_index
            func_002620a0();
            func_00287c90(1);
            func_00287c00(0);
            {
                s32 c = func_00257070(1);
                if (func_002891e8_fb48(D_0035f01c_fb48) != c) func_00257050_fb48(2, 0, 0);
                func_00257050_fb48(1, func_002891e8_fb48(D_0035f01c_fb48), 0);
            }
            break;
        case -1:
            break;
        default:
            if (cur >= 0 && cur < max) {
                if (cur == max - 1) {
                    func_00256e80();
                    m = 10;
                } else {
                    m = 2;
                }
                func_0028fb68(1, ((DkSpriteMessage*)func_002891b8_fb48(D_0035f01c_fb48, cur))->text);
                Tz__CMenuHelp__FadeOut();  // sync_global_index_if_changed
                func_002620a0();
                func_00287c90(1);
                func_00287c00(m);
                s32 c = func_00257070(1);
                if (func_002891e8_fb48(D_0035f01c_fb48) != c) func_00257050_fb48(2, 0, 0);
                func_00257050_fb48(1, func_002891e8_fb48(D_0035f01c_fb48), 0);
            }
            break;
        }
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n0025fb48

// 0025ffd0 (was src/anon/batch_w3909.cpp)
namespace n0025ffd0 {
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern u32 camp_menu_lay asm("camp_menu_lay");
extern u32 camp_menu_scroll_bar asm("camp_menu_scroll_bar");
extern u32 camp_menu_lay_unit_image asm("camp_menu_lay_unit_image");
extern u32 camp_menu_lay_unit_seq asm("camp_menu_lay_unit_seq");
extern s32 D_0035ef6c asm("D_0035ef6c");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern u8 D_00373280 asm("D_00373280");
u8* func_00257770(void) asm("func_00257770");
void Tz__SelHist__Create(s32, s32, s32) asm("Tz__SelHist__Create");
u8* func_00256b68(s32) asm("func_00256b68");
void func_0028d8c0(u8*, s32, u32, u32, u32, s32, s32, s32) asm("func_0028d8c0");
void Tz__ItemPicDraw__SetData(s32, u32, u32, u32, s32, u8*, s32) asm("Tz__ItemPicDraw__SetData");
void Tz__CmItem__GetItemInfo(s32) asm("Tz__CmItem__GetItemInfo");
s32 func_00257130(void) asm("func_00257130");
s32 func_00281f18(s32) asm("func_00281f18");
void Tz__Select__SetItem(u32, s32, u32, u32, u32, s32, s16*, s16*) asm("Tz__Select__SetItem");
u8* func_002891b8(u32, s32) asm("func_002891b8");
void func_00138c10(u8*, s32) asm("func_00138c10");
s32 func_0023aa98(u8*) asm("func_0023aa98");
s32 func_0023aa78(u8*) asm("func_0023aa78");
s32 func_0023aa18(u8*) asm("func_0023aa18");
s32 func_0023aa38(u8*) asm("func_0023aa38");
void func_00138c68(u8*, s32, s32) asm("func_00138c68");
void func_00139620(u8*) asm("func_00139620");
void func_00263210(void) asm("func_00263210");
void func_0028dcc0(u8*, u8*) asm("func_0028dcc0");
u8* func_0023f1b0(u32) asm("func_0023f1b0");
s32 func_0023c4b8(u8*, u32) asm("func_0023c4b8");
s32 func_00236ca8(s32, u32) asm("func_00236ca8");
s32 func_002570f0(void) asm("func_002570f0");
void Tz__ScrollBar__Create(u32, s32, s32, s32, s32, s32, s32, u8*, s32) asm("Tz__ScrollBar__Create");
void cmitem_fix_cursor_after_remove(s32) asm("cmitem_fix_cursor_after_remove");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 func_00257070(s32) asm("func_00257070");
s32 func_00257088(s32) asm("func_00257088");
void Tz__Select__SetCurrent(u32, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void Tz__Select__SetSelectMax(u32, s32) asm("Tz__Select__SetSelectMax");
void Tz__Select__SetSelectTop(u32, s32) asm("Tz__Select__SetSelectTop");
void obj_setup_from_args(u32, s32, s32) asm("obj_setup_from_args");
void Tz__Select__SetPageMode(u32, s32) asm("Tz__Select__SetPageMode");
void set_field28_half(u32, s32) asm("set_field28_half");
s32 func_0028af88(u32) asm("func_0028af88");
void func_0028af18(u32, s32) asm("func_0028af18");
void func_0025f7d8(void) asm("func_0025f7d8");
void Tz__CmItem__UpdateListMess(void) asm("Tz__CmItem__UpdateListMess");
void Tz__CmItem__DrawUpdate(void) asm("Tz__CmItem__DrawUpdate");
void func_00257708(s32) asm("func_00257708");
s32 Tz__CmItem__isExistStock(void) asm("Tz__CmItem__isExistStock");
void Tz__CmItem__CreateCategory(void) asm("Tz__CmItem__CreateCategory");
void func_00287cc0(s32) asm("func_00287cc0");
// Sets up the item stock list on the Items page: creates the list, item
// pictures and texts for the chosen category.
/*TARGET 0025ffd0*/
void Tz__CmItem__SetupStock(void) asm("Tz__CmItem__SetupStock");
void Tz__CmItem__SetupStock(void)
{
    s16 tab[2][4];
    s32 cnt;
    s32 saved;
    s32 i = 0;
    u8* p;
    u8* base = func_00257770();
    Tz__SelHist__Create(1, -1, 0);
    for (; i < 2; i++) {
        for (s32 k = 0; k < 4; k++) tab[i][k] = (i == 0) + 303;
    }
    u8* h = func_00256b68(1);
    func_0028d8c0(h, 0x753d, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 293, 294, 0);
    u8* t = h + 24;
    *(s32*)&((YiSequence*)t)->flags.w |= 8;
    Tz__ItemPicDraw__SetData(0x753f, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 0, &D_00373280, 0);
    saved = tz_menu_priority;
    tz_menu_priority = 0x753e;
    Tz__CmItem__GetItemInfo(-1);
    cnt = func_00281f18(func_00257130());
    u8* q = base + 0x87d0;
    for (i = 0; i < 18; ) {
        Tz__Select__SetItem(camp_menu_list_sel, i, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, -1, tab[0], tab[1]);
        p = func_002891b8(camp_menu_list_sel, i);
        func_00138c10(p, 304);
        ((DkSpriteMessage*)p)->sprite.sq_num = -1;
        u8* b = p + 24;
        s32 w = func_0023aa98(b);
        s32 hh = func_0023aa78(b);
        s32 x = func_0023aa18(b);
        s32 y = func_0023aa38(b);
        func_00138c68(p, (i % 2) * w, (i / 2) * hh);
        func_00139620(p);
        if (i++ < cnt) *(void (**)(void))(p + 436) = func_00263210;
        func_0028dcc0(p, h);
        func_0028d8c0(q, 0x7540, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, D_0035ef6c, -1, 0);
        func_0028dcc0(q, p);
        func_00138c68(q, x, y);
        q += 408;
    }
    tz_menu_priority = saved;
    s32 n = cnt ? cnt : 1;
    h = func_00256b68(1);
    s32 c = func_0023c4b8(func_0023f1b0(camp_menu_lay), camp_menu_lay_unit_image);
    s32 d = func_00236ca8(((SprInfo878*)func_0023f1b0(camp_menu_lay))->image_freeze, camp_menu_lay_unit_seq);
    // p is reused for the half count (one pseudo for p and half gives the original registers)
    p = (u8*)(n / 2);
    p += n & 1;
    Tz__ScrollBar__Create(camp_menu_scroll_bar, 0x753e, c, d, func_002570f0(), (s32)p, 9, h, 0);
    cmitem_fix_cursor_after_remove(n);
    d = func_00287bc0();
    Tz__Select__SetCurrent(camp_menu_list_sel, func_00257070(d), 1, 0, 2);
    Tz__Select__SetSelectMax(camp_menu_list_sel, n);
    Tz__Select__SetSelectTop(camp_menu_list_sel, func_00257088(d));
    obj_setup_from_args(camp_menu_list_sel, 2, 9);
    Tz__Select__SetPageMode(camp_menu_list_sel, 1);
    set_field28_half(camp_menu_list_sel, 18);
    s32 fl = func_0028af88(camp_menu_list_sel);
    fl |= 0xc000;
    if (!cnt) fl &= ~0x10;
    func_0028af18(camp_menu_list_sel, fl);
    func_0025f7d8();
    Tz__CmItem__UpdateListMess();
    Tz__CmItem__DrawUpdate();
    if (!cnt) func_00257708(1);
    if (!Tz__CmItem__isExistStock()) Tz__CmItem__CreateCategory();
    func_00287cc0(0);
}
}  // namespace n0025ffd0

// 00260418 (was src/anon/batch_w1614.cpp)
namespace n00260418 {
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
// 0x0025aa10: definition moved into src/anon/unit_002588e8.cpp
s32 select_update_input(s32) asm("select_update_input");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 func_00287c10(void) asm("func_00287c10");
s32 Tz__CmItem__isExistStock(void) asm("Tz__CmItem__isExistStock");
s32 Tz__SelHist__isExist(s32) asm("Tz__SelHist__isExist");
s32 Tz__CmItem__isExistCategory(void) asm("Tz__CmItem__isExistCategory");
s32 cmtop_list_find_registered(void) asm("cmtop_list_find_registered");
s32 func_00281c30(void) asm("func_00281c30");
s32 func_00289310(s32) asm("func_00289310");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
void func_00262208(void) asm("func_00262208");
void func_00262588(void) asm("func_00262588");
void func_00257708(s32) asm("func_00257708");
void func_00287c30(void) asm("func_00287c30");
void func_0028b0e0(s32) asm("func_0028b0e0");
s32 func_00287bc0(void) asm("func_00287bc0");
void func_0028af18(s32, s32) asm("func_0028af18");
void func_0028f7e8(s32) asm("func_0028f7e8");
void cmitem_setup_top(s32) asm("cmitem_setup_top");
void Tz__CmItem__SetupStock(void) asm("Tz__CmItem__SetupStock");
void Tz__CmItem__SetupItemUse(void) asm("Tz__CmItem__SetupItemUse");
s32 cmitem_is_base_seq_294(void) asm("cmitem_is_base_seq_294");
void cmitem_set_base_seq_294(void) asm("cmitem_set_base_seq_294");
void cmitem_set_stock_seq_242(void) asm("cmitem_set_stock_seq_242");
void func_0028fa98(s32) asm("func_0028fa98");
void func_00287c90(s32) asm("func_00287c90");
void Tz__CmItem__SelCheck(void) asm("Tz__CmItem__SelCheck");
s32 func_00287df0_p(s32, s32, s32, void (*)(void), s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
void func_00287da0(void) asm("func_00287da0");
void cmitem_cycle_category(s32) asm("cmitem_cycle_category");
void Tz__CMenuHelp__FadeOut(void) asm("Tz__CMenuHelp__FadeOut");
void func_002621a0(void) asm("func_002621a0");
void func_00281b30(void) asm("func_00281b30");
void func_00287c00(s32) asm("func_00287c00");
void func_00257050(s32, s32, s32) asm("func_00257050");
void func_0025f7d8(void) asm("func_0025f7d8");
void func_00262538(void) asm("func_00262538");
s32 func_002891e8(s32) asm("func_002891e8");
s32 func_0028b038(s32) asm("func_0028b038");
void Tz__SelHist__FadeOut(s32) asm("Tz__SelHist__FadeOut");
void Tz__ItemPicDraw__ChkLoadEntry(void) asm("Tz__ItemPicDraw__ChkLoadEntry");
void func_00281e20(void) asm("func_00281e20");
s32 func_00288040(void) asm("func_00288040");
void global_zero_4dwords(void) asm("global_zero_4dwords");
// Per-frame control of the item stock list on the Items page: moves the
// cursor, uses or moves the chosen item, and goes back to the categories.
/*TARGET 00260418*/
void Tz__CmItem__CtrlStock(void) asm("Tz__CmItem__CtrlStock");
void Tz__CmItem__CtrlStock(void)
{
    s32 x = 0;
    s32 r = select_update_input(camp_menu_list_sel);
    s32 st = func_00287cd0();
    if (st == 2) {
        st = func_00287c10();
        if (st != 10) {
            x = Tz__CmItem__isExistStock();
            if (st == 1) x = x || Tz__SelHist__isExist(1);
        }
        if (Tz__CmItem__isExistCategory() || x || cmtop_list_find_registered() || func_00281c30()) {
            if (r != -1 || func_00289310(camp_menu_list_sel)) {
                menu_pad_mask_add(0);
                func_00262208();
                if (st != 10) func_00262588();
            }
            return;
        }
        func_00257708(0);
        func_00287c30();
        func_0028b0e0(camp_menu_list_sel);
        s32 m = func_00287bc0();
        func_0028af18(camp_menu_list_sel, 115);
        if (m == 1) {
            func_0028f7e8(1);
            cmitem_setup_top(-1);
        } else if (m == 10) {
            Tz__CmItem__SetupStock();
        } else if (m == 11) {
            Tz__CmItem__SetupItemUse();
        }
        return;
    }
    if ((r != -1 || func_00289310(camp_menu_list_sel)) && !cmitem_is_base_seq_294()) {
        cmitem_set_base_seq_294();
        cmitem_set_stock_seq_242();
        func_0028fa98(-1);
    }
    if (st == 0 && cmitem_is_base_seq_294()) func_00287c90(1);
    if (!func_00242848(func_00287df0_p(r, func_00289310(camp_menu_list_sel), 1, Tz__CmItem__SelCheck, 1))) {
        switch (r) {
        case -4:
            func_00287da0();
            break;
        case -1:
            break;
        case -11:
        case -10:
            cmitem_cycle_category(r);
            Tz__CMenuHelp__FadeOut();
            func_002621a0();
            func_00281b30();
            func_00287c90(1);
            func_00287c00(func_00287bc0());
            func_00257050(10, 0, 0);
            func_0025f7d8();
            break;
        default:
            Tz__CMenuHelp__FadeOut();
            func_002621a0();
            func_00262538();
            func_00281b30();
            func_00287c90(1);
            func_00287c00(11);
            {
                s32 a = func_002891e8(camp_menu_list_sel);
                func_00257050(10, a, func_0028b038(camp_menu_list_sel));
            }
            func_0025f7d8();
            break;
        case -2:
            Tz__CMenuHelp__FadeOut();
            func_00262538();
            Tz__SelHist__FadeOut(1);
            func_002621a0();
            func_00281b30();
            func_00287c90(1);
            func_00287c00(1);
            func_0025f7d8();
            func_00257050(10, 0, 0);
            break;
        }
    }
    if (func_00287cd0() == 1) {
        Tz__ItemPicDraw__ChkLoadEntry();
        func_00281e20();
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n00260418

// 00260808 (was src/anon/batch_w3819.cpp)
namespace n00260808 {
u8* func_00257770(void) asm("func_00257770");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void func_0028d8c0(void*, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
void func_0028d980(void*, s32, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d980");
void Tz__ItemPicDraw__SetData(s32, s32, s32, s32, s32, s32, s32) asm("Tz__ItemPicDraw__SetData");
void store_global_and_clear_flag(void*) asm("store_global_and_clear_flag");
void func_0025f7d8(void) asm("func_0025f7d8");
s32 func_00257070(s32) asm("func_00257070");
s32 func_00257130(void) asm("func_00257130");
s32 func_00281f30(s32) asm("func_00281f30");
void func_00139620(void*) asm("func_00139620");
void func_001395f8(void*) asm("func_001395f8");
void func_0028dcc0(void*, void*) asm("func_0028dcc0");
s32 func_00257140(s32) asm("func_00257140");
s32 func_0023aa18(void*) asm("func_0023aa18");
s32 func_0023aa38(void*) asm("func_0023aa38");
s32 func_0023aa78(void*) asm("func_0023aa78");
void func_00138c68(void*, s32, s32) asm("func_00138c68");
s32 func_002570a0(s32) asm("func_002570a0");
s32 func_002635d8(s32) asm("func_002635d8");
s32 func_0028acc8(void*) asm("func_0028acc8");
void Tz__Select__SetItem(void*, s32, s32, s32, s32, s32, s16*, s16*) asm("Tz__Select__SetItem");
u8* func_002891b8(void*, s32) asm("func_002891b8");
s32 is_halfword14_set(s32) asm("is_halfword14_set");
s32 cmitem_check_usable(s32) asm("cmitem_check_usable");
u32 YS__MESSAGE__Get(u16) asm("YS__MESSAGE__Get");
void Tz__Select__SetCurrent(void*, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
u16* Tz__CmItem__isSoraOnly(s32) asm("Tz__CmItem__isSoraOnly");
void func_00291068(void*, s32, u16, void*, s32, s32) asm("func_00291068");
void Tz__CmItem__UpdateHelpMess(void) asm("Tz__CmItem__UpdateHelpMess");
s32 func_00281c30(void) asm("func_00281c30");
void helpmess_set(u16) asm("helpmess_set");
void func_00287cc0(s32) asm("func_00287cc0");
extern "C" s32 tz_menu_priority;
/* The asm label only changes the symbol text gcse hashes: with it the three
   high-part pseudos get the original stack slot order (sp+32/36/40). */
extern s32 camp_menu_lay_unit_image asm("camp_menu_lay_unit_image");
extern "C" s32 camp_menu_lay_unit_seq;
extern "C" s32 camp_menu_lay;
extern "C" void* camp_menu_list_sel;
extern "C" void* D_0035f018;
extern "C" u16 D_00373298[];
/*TARGET 00260808*/
/* Sets up the menu objects for the current level, then one or two entries
   (436-byte objects at base+24304) in a loop. */
void Tz__CmItem__SetupItemUse(void) asm("Tz__CmItem__SetupItemUse");
/* Sets up the menu objects for the current level, then one or two entries
   (436-byte objects at base+24304) in a loop. */
void Tz__CmItem__SetupItemUse(void) {
    s16 tbl[2][4];
    u8* base;
    s32 i;
    s32 j;
    s32 r;
    s32 h;
    s32 lvl;
    s32 lm;
    u8* p;
    u8* q;
    u8* q2;
    u8* e;
    u8* o;
    u8* m;
    s32 x;
    s32 y;
    s32 k;
    s32 mo = -1;
    s32 n;
    s32 r2;

    i = 0;
    r = 0;
    base = func_00257770();
    for (; i < 2; i++) {
        for (j = 0; j < 4; j++) tbl[i][j] = 0x123;
    }
    lvl = tz_menu_priority;
    lm = lvl - 1;
    if (!dk_obj2d_is_registered(base)) func_0028d8c0(base, lm, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 296, 297, 0);
    p = base + 0xb350;
    if (!dk_obj2d_is_registered(p)) func_0028d980(p, lm, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 305, 306, -1, 0);
    q = base + 0x660;
    Tz__ItemPicDraw__SetData(lvl, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 0, 0, 0);
    store_global_and_clear_flag(p);
    func_0025f7d8();
    h = func_00257070(10);
    if (!dk_obj2d_is_registered(q)) {
        func_0028d980(q, lvl, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 292, -1, -1, 0);
        r = func_00281f30(func_00257130());
        func_00139620(q);
        func_0028dcc0(q, base);
        ((DkSpriteMessage*)q)->text = r + h * 80 + 16;
    }
    q2 = base + 0xd30;
    if (!dk_obj2d_is_registered(q2)) {
        func_0028d980(q2, lvl + 1, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, func_00257140(2), -1, -1, 0);
        func_00139620(q2);
        func_001395f8(q2);
        func_0028dcc0(q2, q);
        m = base + 1656;
        x = func_0023aa18(m);
        y = func_0023aa38(m);
        func_00138c68(q2, x, y);
        ((DkSpriteMessage*)q2)->align_type = 1;
        ((DkSpriteMessage*)q2)->text = r + h * 80;
    }
    h = func_002570a0(10);
    r2 = func_002635d8(h) ? 2 : 1;
    if (!func_0028acc8(camp_menu_list_sel)) {
        i = 0;
        if (i < r2) { o = base + 24304; do {
            Tz__Select__SetItem(camp_menu_list_sel, i, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, mo, tbl[0], tbl[1]);
            e = func_002891b8(camp_menu_list_sel, i);
            ((DkSpriteMessage*)e)->sprite.sq_num = mo;
            func_00138c68(e, 0, func_0023aa78(e + 24) * i);
            func_00139620(e);
            func_0028dcc0(e, base);
            if (!is_halfword14_set(h) && cmitem_check_usable(i)) k = 1; else k = 0;
            func_0028d980(o, lvl + 1, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay,
                          func_00257140(k), -1, -1, 0);
            func_00139620(o);
            func_001395f8(o);
            func_0028dcc0(o, e);
            n = i;
            n++;
            if (!func_002635d8(h)) i = n;
            ((DkSpriteMessage*)o)->text = YS__MESSAGE__Get(D_00373298[i]);
            i = n;
            o += 436;
        } while (i < r2); }
        Tz__Select__SetCurrent(camp_menu_list_sel, 0, 1, 0, 2);
    }
    func_00291068(D_0035f018, 0, *Tz__CmItem__isSoraOnly(h), base + 0xb350, -1, 0);
    Tz__CmItem__UpdateHelpMess();
    if (!func_00281c30()) helpmess_set(Tz__CmItem__isSoraOnly(h)[10]);
    func_00287cc0(0);
}
}  // namespace n00260808

// 00260ce0 (was src/anon/batch_w1611.cpp)
namespace n00260ce0 {
s32 func_00242848(s32) asm("func_00242848");
s32 func_00287bc0() asm("func_00287bc0");
void func_00287c00(s32) asm("func_00287c00");
void func_00287c30() asm("func_00287c30");
void func_00287c90(s32) asm("func_00287c90");
void func_00287cc0(s32) asm("func_00287cc0");
s32 func_00287cd0() asm("func_00287cd0");
void func_00287da0() asm("func_00287da0");
s32 Tz__MenuBase__PadSE(s32, s32, s32, void*, s32) asm("Tz__MenuBase__PadSE");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
void global_zero_4dwords() asm("global_zero_4dwords");
s32 func_00288040() asm("func_00288040");
s32 func_00289310(void*) asm("func_00289310");
s32 select_update_input(void*) asm("select_update_input");
void func_0028af18(void*, s32) asm("func_0028af18");
extern void* camp_menu_list_sel asm("camp_menu_list_sel");
extern void* D_0035f018 asm("D_0035f018");
s32 func_00287c10() asm("func_00287c10");
s32 cmitem_any_list_obj_exists() asm("cmitem_any_list_obj_exists");
s32 cmitem_is_any_part_exist() asm("cmitem_is_any_part_exist");
s32 func_00281c30() asm("func_00281c30");
s32 Tz__ItemStat__isExist(void*) asm("Tz__ItemStat__isExist");
void func_00281c50() asm("func_00281c50");
void statwin_stop_all_parts(void*) asm("statwin_stop_all_parts");
void func_00262cb8() asm("func_00262cb8");
void cmitem_leave_list_sub_win() asm("cmitem_leave_list_sub_win");
void Tz__CmItem__SetupStock() asm("Tz__CmItem__SetupStock");
void Tz__CmItem__SetupItemUseParty() asm("Tz__CmItem__SetupItemUseParty");
void func_00257718(s32) asm("func_00257718");
s32 is_state_0x129_or_0x132() asm("is_state_0x129_or_0x132");
void cmitem_set_seq_129_132() asm("cmitem_set_seq_129_132");
s32 cmitem_check_usable(s32) asm("cmitem_check_usable");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void Tz__CmItem__SetupItemDumpConfirm() asm("Tz__CmItem__SetupItemDumpConfirm");
void func_00281b30() asm("func_00281b30");
void func_0025f7d8() asm("func_0025f7d8");
void cmitem_set_seq_307() asm("cmitem_set_seq_307");
void Tz__CMenuHelp__FadeOut() asm("Tz__CMenuHelp__FadeOut");
void func_00262c40() asm("func_00262c40");
void Tz__ItemPicDraw__ChkLoadEntry() asm("Tz__ItemPicDraw__ChkLoadEntry");
void func_00281e20() asm("func_00281e20");
extern char D_002638e0[] asm("D_002638e0");
// Per-frame control of using an item from the Items page: picks the target
// party member, uses the item and closes the sub window.
/*TARGET 00260ce0*/
void Tz__CmItem__CtrlItemUse(void) asm("Tz__CmItem__CtrlItemUse");
void Tz__CmItem__CtrlItemUse(void) {
    s32 sel = select_update_input(camp_menu_list_sel);
    s32 st = func_00287cd0();
    if (st == 2) {
        s32 m, f, mode;
        m = func_00287c10();
        if (m != 10) goto L1;
        f = cmitem_is_any_part_exist();
    L2:
        if (!f) {
            if (func_00281c30() || Tz__ItemStat__isExist(D_0035f018)) f = 1;
        }
        if (f) {
            if (sel == -1 && !func_00289310(camp_menu_list_sel)) return;
            menu_pad_mask_add(0);
            func_00281c50();
            statwin_stop_all_parts(D_0035f018);
            if (m == 10) func_00262cb8();
            else cmitem_leave_list_sub_win();
            return;
        }
        func_00287c30();
        mode = func_00287bc0();
        func_0028af18(camp_menu_list_sel, 0x73);
        if (mode == 10) Tz__CmItem__SetupStock();
        else Tz__CmItem__SetupItemUseParty();
        func_00257718(1);
        return;
    L1:
        f = cmitem_any_list_obj_exists();
        goto L2;
    }
    if ((sel != -1 || func_00289310(camp_menu_list_sel)) && !is_state_0x129_or_0x132()) {
        cmitem_set_seq_129_132();
    }
    if (st == 0 && is_state_0x129_or_0x132()) {
        func_00287c90(1);
    }
    if (!func_00242848(Tz__MenuBase__PadSE(sel, func_00289310(camp_menu_list_sel), 1, D_002638e0, 1))) {
        switch (sel) {
        default:
            if (!cmitem_check_usable(sel)) {
                func_00257718(0);
                func_00281b30();
                func_0025f7d8();
                cmitem_set_seq_307();
                func_00287c00(12);
                func_00287c90(1);
            } else {
                func_00287bd0(14, 0);
                Tz__CmItem__SetupItemDumpConfirm();
                func_00287cc0(1);
            }
            break;
        case -4:
            func_00287da0();
            break;
        case -1:
            break;
        case -2:
            Tz__CMenuHelp__FadeOut();
            func_00262c40();
            func_00281b30();
            func_00287c90(1);
            func_00287c00(10);
            func_0025f7d8();
            break;
        }
    }
    if (func_00287cd0() == 1) {
        Tz__ItemPicDraw__ChkLoadEntry();
        func_00281e20();
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n00260ce0

// 00261000 (was src/anon/batch_w1609.cpp)
namespace n00261000 {
s32 YS__MESSAGE__Get(u32) asm("YS__MESSAGE__Get");
void func_00287cc0(s32) asm("func_00287cc0");
// 0x00259998: definition moved into src/anon/unit_002588e8.cpp
extern s32 tz_menu_priority asm("tz_menu_priority");
extern s32 camp_menu_lay_unit_image asm("camp_menu_lay_unit_image");
extern s32 camp_menu_lay_unit_seq asm("camp_menu_lay_unit_seq");
extern s32 camp_menu_lay asm("camp_menu_lay");
extern s32 camp_menu_sub_sel asm("camp_menu_sub_sel");
extern s32 cm_top_party_info asm("cm_top_party_info");
u8* func_00257770(void) asm("func_00257770");
void func_0028d8c0(u8*, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
void func_0028d980(u8*, s32, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d980");
s32 func_00257130(void) asm("func_00257130");
void func_00281f30(s32) asm("func_00281f30");
void func_00139620(u8*) asm("func_00139620");
void func_0028dcc0(u8*, u8*) asm("func_0028dcc0");
s32 func_002570a0(s32) asm("func_002570a0");
s32 cmitem_cur_id_in_range_5_7_131(s32) asm("cmitem_cur_id_in_range_5_7_131");
s32 cmitem_id_in_list(s32) asm("cmitem_id_in_list");
s32 func_00281100(s32) asm("func_00281100");
s32 func_00281140(s32, s32) asm("func_00281140");
void Tz__Select__SetItem(s32, s32, s32, s32, s32, s32, s16*, s16*) asm("Tz__Select__SetItem");
u8* func_002891b8(s32, s32) asm("func_002891b8");
s32 func_0023aa78(u8*) asm("func_0023aa78");
void func_00138c68(u8*, s32, s32) asm("func_00138c68");
void func_0028b1e8(s32, s32) asm("func_0028b1e8");
void Tz__Select__SetCurrent(s32, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void func_00288f48(s32, s32, s32, s32, s32) asm("func_00288f48");
u8* func_00281f20(s32) asm("func_00281f20");
s32 copy_static_data(u16) asm("copy_static_data");
void Tz__SimpleStat__Create(s32, s32, s32) asm("Tz__SimpleStat__Create");
// Sets up the party member list for using an item on the camp menu Items page (who can
// receive it, with names and sprites).
/*TARGET 00261000*/
void Tz__CmItem__SetupItemUseParty(void) asm("Tz__CmItem__SetupItemUseParty");
void Tz__CmItem__SetupItemUseParty(void)
{
    s16 h[2][4];
    s32 i, j, n, k, cnt;
    u8* base = func_00257770();
    for (i = 0; i < 2; i++)
        for (j = 0; j < 4; j++)
            h[i][j] = 291;
    n = tz_menu_priority;
    u8* a = base + 408;
    u8* b = base + 2068;
    func_0028d8c0(a, n - 1, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 299, 300, 0);
    func_0028d980(b, n, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 292, -1, -1, 0);
    func_00281f30(func_00257130());
    func_00139620(b);
    func_0028dcc0(b, a);
    ((DkSpriteMessage*)b)->text = YS__MESSAGE__Get(0xb943);
    k = func_002570a0(10);
    if (cmitem_cur_id_in_range_5_7_131(k) || cmitem_id_in_list(k)) cnt = 1;
    else cnt = func_00281100(cm_top_party_info);
    for (i = 0; i < cnt; i++) {
        Tz__Select__SetItem(camp_menu_sub_sel, i, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, -1, h[0], h[1]);
        u8* p = func_002891b8(camp_menu_sub_sel, i);
        ((DkSpriteMessage*)p)->sprite.sq_num = -1;
        func_00138c68(p, 0, func_0023aa78(p + 24) * i);
        func_00139620(p);
        func_0028dcc0(p, a);
        ((DkSpriteMessage*)p)->text = cmitem_cur_id_in_range_5_7_131(k) ? YS__MESSAGE__Get(0xb944) : func_00281140(cm_top_party_info, i);
    }
    func_0028b1e8(camp_menu_sub_sel, 1);
    Tz__Select__SetCurrent(camp_menu_sub_sel, 0, 1, 0, 2);
    func_00288f48(camp_menu_sub_sel, 16, 32, 0, 0);
    s32 t = copy_static_data(*(u16*)(func_00281f20(func_00257130()) + k * 6));
    Tz__SimpleStat__Create(1, t, cmitem_id_in_list(k) ? 0 : 4);
    func_00287cc0(0);
}
}  // namespace n00261000

// 002612c8 (was src/anon/batch_w1610.cpp)
namespace n002612c8 {
s32 select_update_input(s32) asm("select_update_input");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 func_00287c10(void) asm("func_00287c10");
s32 func_00289310(s32) asm("func_00289310");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
void func_00287c30(void) asm("func_00287c30");
void func_00287c90(s32) asm("func_00287c90");
s32 Tz__MenuBase__PadSE(s32, s32, s32, void (*)(void), s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
void func_00287c00(s32) asm("func_00287c00");
s32 func_00288040(void) asm("func_00288040");
void global_zero_4dwords(void) asm("global_zero_4dwords");
void func_00287da0(void) asm("func_00287da0");
extern s32 camp_menu_sub_sel asm("camp_menu_sub_sel");
s32 Tz__CmItem__isExistUseList(void) asm("Tz__CmItem__isExistUseList");
s32 cmitem_is_any_part_exist(void) asm("cmitem_is_any_part_exist");
void func_00262ff8(void) asm("func_00262ff8");
void func_00262cb8(void) asm("func_00262cb8");
s32 func_00287bc0(void) asm("func_00287bc0");
void func_0028b1e8(s32, s32) asm("func_0028b1e8");
void func_0028af18(s32, s32) asm("func_0028af18");
void Tz__CmItem__SetupStock(void) asm("Tz__CmItem__SetupStock");
void Tz__CmItem__SetupItemUse(void) asm("Tz__CmItem__SetupItemUse");
s32 is_field796_eq300(void) asm("is_field796_eq300");
void cmitem_set_use_list_seq_300(void) asm("cmitem_set_use_list_seq_300");
s32 Tz__CmItem__SelCheck(s32) asm("Tz__CmItem__SelCheck");
s32 func_00263720(s32) asm("func_00263720");
void func_00242618(s32, s32) asm("func_00242618");
void Tz__CmItem__UseItem(s32) asm("Tz__CmItem__UseItem");
void func_00262fa0(void) asm("func_00262fa0");
void func_00262c40(void) asm("func_00262c40");
void func_00257728(void) asm("func_00257728");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void Tz__CmItem__SetupItemUseWarning(void) asm("Tz__CmItem__SetupItemUseWarning");
void func_00287cc0(s32) asm("func_00287cc0");
void func_0027e6e0(void) asm("func_0027e6e0");
// Per-frame control of choosing the party member to use an item on: moves the
// cursor, uses the item and goes back to the stock list.
/*TARGET 002612c8*/
void Tz__CmItem__CtrlItemUseParty(void) asm("Tz__CmItem__CtrlItemUseParty");
void Tz__CmItem__CtrlItemUseParty(void) {
    s32 r = select_update_input(camp_menu_sub_sel);
    s32 st = func_00287cd0();
    if (st == 2) {
        s32 m = func_00287c10();
        s32 v = Tz__CmItem__isExistUseList();
        if (!v && m == 10) v = cmitem_is_any_part_exist();
        if (v) {
            if (r != -1 || func_00289310(camp_menu_sub_sel)) {
                menu_pad_mask_add(0);
                func_00262ff8();
                if (m == 10) func_00262cb8();
            }
        } else {
            func_00287c30();
            r = func_00287bc0();
            func_0028b1e8(camp_menu_sub_sel, 0);
            func_0028af18(camp_menu_sub_sel, 115);
            if (r == 10) Tz__CmItem__SetupStock();
            else if (r == 11) Tz__CmItem__SetupItemUse();
        }
        return;
    }
    if ((r != -1 || func_00289310(camp_menu_sub_sel)) && is_field796_eq300() == 0) {
        cmitem_set_use_list_seq_300();
    }
    if (st == 0 && is_field796_eq300()) {
        func_00287c90(1);
    }
    if ((r >= 0 && Tz__CmItem__SelCheck(r)) || func_00242848(Tz__MenuBase__PadSE(r, func_00289310(camp_menu_sub_sel), 1, (void (*)(void))Tz__CmItem__SelCheck, 1)) == 0) {
        switch (r) {
        case -2:
            func_00262fa0();
            func_00287c90(1);
            func_00287c00(11);
            break;
        default:
            if (func_00263720(r)) {
                func_00242618(17, 1);
                Tz__CmItem__UseItem(r);
                func_00262fa0();
                func_00262c40();
                func_00287c90(1);
                func_00257728();
                func_00287c00(10);
            } else {
                func_00242618(8, 1);
                func_00287bd0(13, 0);
                Tz__CmItem__SetupItemUseWarning();
                func_00287cc0(1);
            }
            break;
        case -4:
            func_0027e6e0();
            func_00287da0();
            break;
        case -1:
            break;
        }
    }
    if (func_00288040()) {
        global_zero_4dwords();
    }
}
}  // namespace n002612c8

// 002615b0 (was src/anon/batch_w1580_g.cpp)
namespace n002615b0 {
s32 YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
void message_format(s32, s32, s32, s32, s32) asm("message_format");
s32 func_002570a0(s32) asm("func_002570a0");
void Tz__CmTop__SetupWarningConfirm(s32) asm("Tz__CmTop__SetupWarningConfirm");
void Tz__CmTop__SetupWarningWin_2(s32, s32) asm("Tz__CmTop__SetupWarningWin_2");
u8* func_00257770(void) asm("func_00257770");
u16 Tz__CmComm__GetItemIconMsgId(u8) asm("Tz__CmComm__GetItemIconMsgId");
u8* Tz__CmItem__isSoraOnly(s32) asm("Tz__CmItem__isSoraOnly");
void func_00287cc0(s32) asm("func_00287cc0");
// Item menu: builds the "cannot use this item" warning message for the selected item,
// with its icon and name.
/*TARGET 002615b0*/
void Tz__CmItem__SetupItemUseWarning(void) asm("Tz__CmItem__SetupItemUseWarning");
void Tz__CmItem__SetupItemUseWarning(void) {
    s32 base = (s32)func_00257770();
    u8* p = Tz__CmItem__isSoraOnly(func_002570a0(10));
    s32 a = YS__MESSAGE__Get(0xBB90);
    s32 b = YS__MESSAGE__Get(Tz__CmComm__GetItemIconMsgId(p[2]));
    s32 c = YS__MESSAGE__Get(((YsItemEntry24*)p)->message_id);
    base += 0xB290;
    message_format(a, base, 0xC0, b, c);
    Tz__CmTop__SetupWarningWin_2(base, 0);
    Tz__CmTop__SetupWarningConfirm(0);
    func_00287cc0(0);
}
}  // namespace n002615b0

// 00261668 (was src/anon/batch_wcx2.cpp)
namespace n00261668 {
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
// 0x0025dbd8: definition moved into src/anon/unit_0025da20.cpp

// --------------------
extern s32 D_0035f024_261b asm("camp_menu_confirm_sel");
s32 func_00289380_x10550(s32) asm("select_update_input");
s32 func_00287cd0() asm("func_00287cd0");
s32 func_00287c10() asm("func_00287c10");
s32 func_002576d0() asm("func_002576d0");
s32 func_00289310_x10554(s32) asm("func_00289310");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
void func_002575a8() asm("func_002575a8");
void func_00287c30() asm("func_00287c30");
s32 func_00287bc0() asm("func_00287bc0");
void func_0028af18_x10559(s32, s32) asm("func_0028af18");
void func_00287cc0(s32) asm("func_00287cc0");
s32 Tz__CmTop__isLoopWarningWin(s32) asm("Tz__CmTop__isLoopWarningWin");
void func_00257670(s32) asm("func_00257670");
void func_00287c90(s32) asm("func_00287c90");
s32 Tz__MenuBase__PadSE(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
void func_00257530(s32) asm("func_00257530");
void func_00287c00(s32) asm("func_00287c00");
// Control step of the item use warning window on the camp menu Items page: reads the
// yes/no input and uses the item or goes back.
/*TARGET 00261668*/
void Tz__CmItem__CtrlItemUseWarning() asm("Tz__CmItem__CtrlItemUseWarning");
void Tz__CmItem__CtrlItemUseWarning() {
    s32 r = func_00289380_x10550(D_0035f024_261b);
    s32 a = func_00287cd0();
    if (a == 2) {
        func_00287c10();
        if (!func_002576d0()) goto idle;
        if (r != -1 || func_00289310_x10554(D_0035f024_261b)) {
            menu_pad_mask_add(0);
            func_002575a8();
        }
        return;
    idle:
        func_00287c30();
        func_00287bc0();
        func_0028af18_x10559(D_0035f024_261b, 115);
        func_00287cc0(1);
        return;
    }
    if (r != -1 || func_00289310_x10554(D_0035f024_261b)) {
        if (!Tz__CmTop__isLoopWarningWin(0)) func_00257670(0);
    }
    if (!a && Tz__CmTop__isLoopWarningWin(0)) func_00287c90(1);
    if (func_00242848(Tz__MenuBase__PadSE(r, func_00289310_x10554(D_0035f024_261b), 0, 0, 1))) return;
    switch (r) {
    case -4: case -3: case -1:
        break;
    case -2: case 0: case 1:
        func_00257530(0);
        func_00287c90(1);
        func_00287c00(12);
        break;
    }
}
}  // namespace n00261668

// 00261820 (was src/anon/batch_w1580_g.cpp)
namespace n00261820 {
s32 YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
void message_format(s32, s32, s32, s32, s32) asm("message_format");
s32 func_002570a0(s32) asm("func_002570a0");
void Tz__CmTop__SetupWarningConfirm(s32) asm("Tz__CmTop__SetupWarningConfirm");
void Tz__CmTop__SetupWarningWin_2(s32, s32) asm("Tz__CmTop__SetupWarningWin_2");
u8* func_00257770(void) asm("func_00257770");
u16 Tz__CmComm__GetItemIconMsgId(u8) asm("Tz__CmComm__GetItemIconMsgId");
u8* Tz__CmItem__isSoraOnly(s32) asm("Tz__CmItem__isSoraOnly");
void func_00287cc0(s32) asm("func_00287cc0");
// Item menu: builds the "discard this item?" confirm message for the selected item, with
// its icon and name.
/*TARGET 00261820*/
void Tz__CmItem__SetupItemDumpConfirm(void) asm("Tz__CmItem__SetupItemDumpConfirm");
void Tz__CmItem__SetupItemDumpConfirm(void) {
    s32 base = (s32)func_00257770();
    u8* p = Tz__CmItem__isSoraOnly(func_002570a0(10));
    s32 a = YS__MESSAGE__Get(0xB94F);
    s32 b = YS__MESSAGE__Get(Tz__CmComm__GetItemIconMsgId(p[2]));
    s32 c = YS__MESSAGE__Get(((YsItemEntry24*)p)->message_id);
    base += 0xB290;
    message_format(a, base, 0xC0, b, c);
    Tz__CmTop__SetupWarningWin_2(base, 0);
    Tz__CmTop__SetupWarningConfirm(1);
    func_00287cc0(0);
}
}  // namespace n00261820

// 002618d8 (was src/anon/batch_wcx2.cpp)
namespace n002618d8 {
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
// 0x00259fb8: definition moved into src/anon/unit_002588e8.cpp

// --------------------
extern s32 D_0035f024_261 asm("camp_menu_confirm_sel");
s32 func_00289380_x9720(s32) asm("select_update_input");
s32 func_00287cd0() asm("func_00287cd0");
s32 func_00287c10() asm("func_00287c10");
s32 func_002576d0() asm("func_002576d0");
s32 cmitem_is_any_part_exist() asm("cmitem_is_any_part_exist");
s32 func_00289310_x9725(s32) asm("func_00289310");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
void func_002575a8() asm("func_002575a8");
void func_00262cb8() asm("func_00262cb8");
void func_00287c30() asm("func_00287c30");
s32 func_00287bc0() asm("func_00287bc0");
void func_0028af18_x9731(s32, s32) asm("func_0028af18");
void Tz__CmItem__SetupStock() asm("Tz__CmItem__SetupStock");
void Tz__CmItem__SetupItemUse() asm("Tz__CmItem__SetupItemUse");
s32 Tz__CmTop__isLoopWarningWin(s32) asm("Tz__CmTop__isLoopWarningWin");
void func_00257670(s32) asm("func_00257670");
void func_00287c90(s32) asm("func_00287c90");
s32 Tz__MenuBase__PadSE(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
void func_00257530(s32) asm("func_00257530");
void func_00287c00(s32) asm("func_00287c00");
s32 func_002570a0(s32) asm("func_002570a0");
u16* Tz__CmItem__isSoraOnly(s32) asm("Tz__CmItem__isSoraOnly");
void func_001a3458(s32, s32) asm("func_001a3458");
void func_00262c40() asm("func_00262c40");
// Control loop of the "throw away this item?" check on the camp menu Items page: yes
// removes the item, no or cancel goes back.
/*TARGET 002618d8*/
void Tz__CmItem__CtrlItemDumpConfirm() asm("Tz__CmItem__CtrlItemDumpConfirm");
void Tz__CmItem__CtrlItemDumpConfirm() {
    s32 r = func_00289380_x9720(D_0035f024_261);
    s32 a = func_00287cd0();
    if (a == 2) {
        s32 st = func_00287c10();
        s32 v = func_002576d0();
        if (v == 0) {
            if (st == 10) v = cmitem_is_any_part_exist();
            if (v == 0) goto idle;
        }
        if (r != -1 || func_00289310_x9725(D_0035f024_261)) {
            menu_pad_mask_add(0);
            func_002575a8();
            if (st == 10) func_00262cb8();
        }
        return;
    idle: {
        func_00287c30();
        s32 s = func_00287bc0();
        func_0028af18_x9731(D_0035f024_261, 115);
        if (s == 10) Tz__CmItem__SetupStock();
        else if (s == 11) Tz__CmItem__SetupItemUse();
        return;
    }
    }
    if (r != -1 || func_00289310_x9725(D_0035f024_261)) {
        if (!Tz__CmTop__isLoopWarningWin(0)) func_00257670(0);
    }
    if (!a && Tz__CmTop__isLoopWarningWin(0)) func_00287c90(1);
    if (func_00242848(Tz__MenuBase__PadSE(r, func_00289310_x9725(D_0035f024_261), 0, 0, 1))) return;
    switch (r) {
    case -2: case 0:
        func_00257530(0);
        func_00287c90(1);
        func_00287c00(11);
        break;
    case 1:
        func_001a3458(*Tz__CmItem__isSoraOnly(func_002570a0(10)), 100);
        func_00257530(0);
        func_00262c40();
        func_00287c90(1);
        func_00287c00(10);
        break;
    case -4: case -3: case -1:
        break;
    }
}
}  // namespace n002618d8

// 00261b30 (was src/anon/batch_w110.cpp)
namespace n00261b30 {
extern u32 camp_menu_lay_unit_seq asm("camp_menu_lay_unit_seq");
extern u32 camp_menu_lay_unit_image asm("camp_menu_lay_unit_image");
extern u32 D_0035ef6c asm("D_0035ef6c");
extern u32 camp_menu_lay asm("camp_menu_lay");
u8* func_00257770(void) asm("func_00257770");
s32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
void func_0028d8c0(u8*, s32, u32, u32, u32, s32, s32, s32) asm("func_0028d8c0");
void func_0028d980(u8*, s32, u32, u32, u32, s32, s32, s32, s32) asm("func_0028d980");
s32 func_0023aa98(u8*) asm("func_0023aa98");
s32 func_0023aa78(u8*) asm("func_0023aa78");
void func_00138c10(u8*, u32) asm("func_00138c10");
void func_00138c68(u8*, s32, s32) asm("func_00138c68");
void func_0028dcc0(u8*, u8*) asm("func_0028dcc0");
void func_00139688(u8*) asm("func_00139688");
void func_00139620(u8*) asm("func_00139620");
s32 func_00257140(s32) asm("func_00257140");
void func_001395f8(u8*) asm("func_001395f8");
/*TARGET 00261b30*/
// Builds the 20 grid cells (2 columns) of the window and their labels.
void Tz__CmItem__CreateEquipList(void) asm("Tz__CmItem__CreateEquipList");
// Builds the 20 grid cells (2 columns) of the window and their labels.
void Tz__CmItem__CreateEquipList(void) {
    u8* w = func_00257770();
    dk_obj2d_is_registered(w);
    func_0028d8c0(w, 30013, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 140, 141, 100);
    u8* p = w;
    s32 i = 0;
    do {
        u8* cell = p + 13840;
        func_0028d980(cell, 30014, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 150, -1, -1, 100);
        u8* label = p + 24304;
        s32 h = func_0023aa98(p + 13864);
        s32 wd = func_0023aa78(p + 13864);
        p += 436;
        func_00138c10(cell, D_0035ef6c);
        func_00138c68(cell, (i % 2) * h, (i / 2) * wd);
        func_0028dcc0(cell, w);
        func_00139688(cell);
        func_00139620(cell);
        func_0028d980(label, 30015, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, func_00257140(0), -1, -1, 100);
        func_0028dcc0(label, cell);
        func_00139620(label);
        func_001395f8(label);
        i++;
    } while (i < 20);
}
}  // namespace n00261b30

// 00261ce8 (was src/anon/batch_w1580_g.cpp)
namespace n00261ce8 {
extern s32 cm_top_party_info asm("cm_top_party_info");
s32 func_00257130(void) asm("func_00257130");
s32 func_00281198(s32, s32) asm("func_00281198");
void iteminfo_build(s32, s32, s32) asm("iteminfo_build");
void Tz__ItemInfo__MakeMsgTbl(s32, s32, s32) asm("Tz__ItemInfo__MakeMsgTbl");
// Builds the equip item list for a party member and its message table.
/*TARGET 00261ce8*/
void Tz__CmItem__GetEquipList(s32 a) asm("Tz__CmItem__GetEquipList");
void Tz__CmItem__GetEquipList(s32 a) {
    s32 n = func_00281198(cm_top_party_info, a) + 5;
    iteminfo_build(func_00257130(), n, 0);
    Tz__ItemInfo__MakeMsgTbl(func_00257130(), 0, 0);
}
}  // namespace n00261ce8

// 00261d48 (was src/anon/match_00261d48_mam.cpp)
namespace n00261d48 {
extern s32 D_0035ef6c asm("D_0035ef6c");
extern s32 camp_menu_list_sel asm("camp_menu_list_sel");
extern s16 D_00373240[] asm("D_00373240");
struct Slot261 { u8 pad[408]; u8* ptr; u8 pad2[24]; };
struct G261 { u8 pad[13840]; Slot261 a[24]; Slot261 b[20]; };
struct E261d48 { u16 id; u8 a; u8 b; u16 pad; };
u8* func_00257770(void) asm("func_00257770");
void dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
s32 func_00257140(s32) asm("func_00257140");
s32 func_00257130(void) asm("func_00257130");
s32 Tz__CmTop__GetItemFontColor(u16, u8, s32) asm("Tz__CmTop__GetItemFontColor");
void func_00138c10(u8*, s32) asm("func_00138c10");
s32 func_002891e8(s32) asm("func_002891e8");
s32 func_00289300(s32) asm("func_00289300");
void Tz__CmItem__UpdateStockList(void) asm("Tz__CmItem__UpdateStockList");
void Tz__CmItem__GetEquipList(s32) asm("Tz__CmItem__GetEquipList");
s32 get_indexed_word(s32, s32) asm("get_indexed_word");
u8* func_00281f30(s32) asm("func_00281f30");
E261d48* func_00281f20(s32) asm("func_00281f20");
// Refreshes the equipment list on the camp menu Items page: gets the equip list for the
// selected member and updates the stock list.
/*TARGET 00261d48*/
void Tz__CmItem__UpdateEquipList(void) asm("Tz__CmItem__UpdateEquipList");
void Tz__CmItem__UpdateEquipList(void) {
    s32 cnt[5];
    s32 pos;
    G261* g = (G261*)func_00257770();
    s32 i, j, n, k, sel, c;
    s16 col;
    u8* b;
    E261d48* l;
    dk_obj2d_is_registered((u8*)g);
    c = func_00257140(0);
    for (i = 0; i < 20; i++) {
        func_00138c10((u8*)&g->a[i], D_0035ef6c);
        func_00138c10((u8*)&g->b[i], c);
        g->b[i].ptr = 0;
    }
    sel = func_002891e8(camp_menu_list_sel);
    if (sel >= func_00289300(camp_menu_list_sel)) {
        Tz__CmItem__UpdateStockList();
        return;
    }
    Tz__CmItem__GetEquipList(sel);
    for (i = 0; i < 5; i++) {
        cnt[i] = get_indexed_word(func_00257130(), i);
    }
    pos = 0;
    b = func_00281f30(func_00257130());
    l = func_00281f20(func_00257130());
    k = 0;
    for (i = 0; i < 5; i++) {
        if (i == 1) continue;
        col = D_00373240[i];
        n = cnt[i];
        if (i == 0) n += cnt[1];
        for (j = 0; j < n; j++) {
            if (i == 0) col = (j == 0) ? col : 151;
            func_00138c10((u8*)&g->a[pos + j], col);
            c = func_00257140(0);
            if (i == 4) c = func_00257140(Tz__CmTop__GetItemFontColor(l[k].id, l[k].a, l[k].b != 0));
            Slot261* s = &g->b[pos + j];
            func_00138c10((u8*)s, c);
            s->ptr = b + 16 + k * 80;
            k++;
        }
        pos += n;
        pos += n & 1;
    }
}
}  // namespace n00261d48

// 00261fb8 (was src/anon/batch_w1580_g.cpp)
namespace n00261fb8 {
void func_00138c10(u8*, s32) asm("func_00138c10");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_00257130(void) asm("func_00257130");
s32 func_00257140(s32) asm("func_00257140");
u8* func_00257770(void) asm("func_00257770");
void Tz__CmItem__GetItemInfo(s32) asm("Tz__CmItem__GetItemInfo");
s32 func_00281f18(s32) asm("func_00281f18");
s32 func_00281f30(s32) asm("func_00281f30");
void Tz__ItemInfo__MakeMsgTbl(s32, s32, s32) asm("Tz__ItemInfo__MakeMsgTbl");
// Refreshes the item menu stock list: rebuilds the message table and sets the sprites of
// up to 20 rows.
/*TARGET 00261fb8*/
void Tz__CmItem__UpdateStockList(void) asm("Tz__CmItem__UpdateStockList");
void Tz__CmItem__UpdateStockList(void) {
    u8* p = func_00257770();
    dk_obj2d_is_registered(p);
    Tz__CmItem__GetItemInfo(0);
    s32 k = func_00257140(0);
    s32 q = func_00281f30(func_00257130());
    s32 n = func_00281f18(func_00257130()) < 20 ? func_00281f18(func_00257130()) : 20;
    Tz__ItemInfo__MakeMsgTbl(func_00257130(), 0, n);
    for (s32 i = 0; i < n; i++) {
        u8* e = p + i * 0x1B4;
        func_00138c10(e + 0x3610, 0x8F);
        func_00138c10(e + 0x5EF0, k);
        ((DkSpriteMessage*)(e + 0x5EF0))->text = q + 16 + i * 0x50;
    }
}
}  // namespace n00261fb8

// 002620a0 (was src/anon/batch_w38.cpp)
namespace n002620a0 {
void CmItem_FadeOutTop(void*) asm("_ZN2Tz6CmItem10FadeOutTopEv");
u8* func_00257770(void) asm("func_00257770");
s32 func_00287bc0(void) asm("func_00287bc0");
void func_0028dac8(void*, s32) asm("func_0028dac8");
s32 func_0028acc8(void*) asm("func_0028acc8");
s32 func_0028acb8(void*) asm("func_0028acb8");
void func_0028aa40(void*) asm("func_0028aa40");
extern void* camp_menu_list_sel asm("camp_menu_list_sel");
// When the menu mode is 1, fades out the camp item top list and, if the cursor is active and not
// locked, calls func_0028aa40 on it (probably hides it).
/*TARGET 002620a0*/
void CmItem_FadeOutTop(void*) asm("_ZN2Tz6CmItem10FadeOutTopEv");
void CmItem_FadeOutTop(void*) {
    u8* b = func_00257770();
    if (func_00287bc0() == 1) {
        func_0028dac8(b, 142);
        if (func_0028acc8(camp_menu_list_sel) && !func_0028acb8(camp_menu_list_sel)) func_0028aa40(camp_menu_list_sel);
    }
}
}  // namespace n002620a0

// 00262118 (was src/anon/tiny_auto80_queue.cpp)
namespace n00262118 {
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
void cmtop_leave_list_all(...) asm("cmtop_leave_list_all");
void func_0028abe0(...) asm("func_0028abe0");
u32 func_0028acc8(...) asm("func_0028acc8");
// Leaves the pause top lists and removes the camp list cursor when it is active.
/*TARGET 00262118*/
void func_00262118() asm("_Z13func_00262118v");
void func_00262118() {
    cmtop_leave_list_all();
    if (func_0028acc8(camp_menu_list_sel) != 0) {
        func_0028abe0(camp_menu_list_sel);
    }
}
}  // namespace n00262118

// 00262160 (was src/anon/tiny_auto80_queue.cpp)
namespace n00262160 {
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
u32 func_0028acc8(...) asm("func_0028acc8");
u32 cmtop_any_obj_exists(...) asm("cmtop_any_obj_exists");
// Returns 1 when the item menu top part is on screen or its list selection is active.
/*TARGET 00262160*/
u32 Tz__CmItem__isExistTop() asm("_Z22Tz__CmItem__isExistTopv");
u32 Tz__CmItem__isExistTop() {
    u32 result = cmtop_any_obj_exists();
    if (result == 0) {
        u32 t6 = camp_menu_list_sel;
        if (t6 != 0) {
            result = func_0028acc8(t6);
            result = (u32)(0 < result);
        }
    }
    return result;
}
}  // namespace n00262160

// 002621a0 (was src/anon/batch_w48.cpp)
namespace n002621a0 {
s32 GetMode287bc0(void) asm("_ZN2Tz8MenuBase7GetModeEv");
void* func_00256b68(s32) asm("func_00256b68");
void func_0028dac8(void*, s32) asm("func_0028dac8");
s32 func_0028be58(void*) asm("func_0028be58");
void func_0028bdb8(void*) asm("func_0028bdb8");
extern void* camp_menu_scroll_bar asm("camp_menu_scroll_bar");
void FadeOutCategory2621a0(void) asm("_ZN2Tz6CmItem15FadeOutCategoryEv");
// Fades out the camp item category list and hides the scroll bar, when that page is the current mode.
/*TARGET 002621a0*/
void FadeOutCategory2621a0(void) asm("_ZN2Tz6CmItem15FadeOutCategoryEv");
void FadeOutCategory2621a0(void) {
    if (GetMode287bc0() != 10) return;
    func_0028dac8(func_00256b68(1), 295);
    if (func_0028be58(camp_menu_scroll_bar)) func_0028bdb8(camp_menu_scroll_bar);
}
}  // namespace n002621a0

// 00262208 (was src/anon/batch_w63.cpp)
namespace n00262208 {
typedef void (*VFn)(void*);
u8* func_00256b68(s32) asm("func_00256b68");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_0028acc8(u32) asm("func_0028acc8");
void func_0028abe0(u32) asm("func_0028abe0");
s32 func_0028be58(u32) asm("func_0028be58");
void func_0028be18(u32) asm("func_0028be18");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern u32 camp_menu_scroll_bar asm("camp_menu_scroll_bar");
void cmitem_leave(void) asm("_ZN2Tz6CmItem13LeaveCategoryEv");
// Leaves the camp item page: removes its sprite, its list cursor and its scroll bar.
/*TARGET 00262208*/
void cmitem_leave(void) asm("_ZN2Tz6CmItem13LeaveCategoryEv");
void cmitem_leave(void) {
    u8* o = func_00256b68(1);
    if (dk_obj2d_is_registered(o)) (*(VFn*)(*(u8**)o + 20))(o);
    if (func_0028acc8(camp_menu_list_sel)) func_0028abe0(camp_menu_list_sel);
    if (func_0028be58(camp_menu_scroll_bar)) func_0028be18(camp_menu_scroll_bar);
}
}  // namespace n00262208

// 00262290 (was src/anon/batch_w36.cpp)
namespace n00262290 {
s32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
u32 func_00256b68(u32) asm("func_00256b68");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern u32 camp_menu_scroll_bar asm("camp_menu_scroll_bar");
s32 func_0028acc8(u32) asm("func_0028acc8");
s32 func_0028be58(u32) asm("func_0028be58");
// Returns whether any part of the camp item list still exists.
/*TARGET 00262290*/
s32 Tz__CmItem__isExistCategory(void) asm("Tz__CmItem__isExistCategory");
s32 Tz__CmItem__isExistCategory(void) {
    s32 r = dk_obj2d_is_registered(func_00256b68(1));
    if (r) return r;
    if (camp_menu_list_sel) r = func_0028acc8(camp_menu_list_sel) != 0;
    if (r) return r;
    if (camp_menu_scroll_bar) r = func_0028be58(camp_menu_scroll_bar) != 0;
    return r;
}
}  // namespace n00262290

// 00262300 (was src/anon/auto80_199_queue.cpp)
namespace n00262300 {
/*TARGET 00262300*/
// 0x0025f588: definition moved into src/anon/unit_0025da20.cpp

u32 cmitem_is_base_seq_294(void) asm("_Z22cmitem_is_base_seq_294v");
// 0x0025f588: definition moved into src/anon/unit_0025da20.cpp

u32 cmitem_is_base_seq_294(void) {
    u32 result = 0;
    S_00262300* s0 = func_00256b68(1);

    if (s0 != 0) {
        if (dk_obj2d_is_registered((void*)s0) != 0) {
            result = (((u32)s0->v388 ^ 0x126) < 1);
        }
    }

    return result;
}
}  // namespace n00262300

// 00262360 (was src/anon/auto80_199_queue.cpp)
namespace n00262360 {
// Sets the item screen's base sprite to animation 294 if it is shown.
/*TARGET 00262360*/
void cmitem_set_base_seq_294(void) asm("_Z23cmitem_set_base_seq_294v");
void cmitem_set_base_seq_294(void) {
    S_00262360* s0 = func_00256b68(1);
    if (s0 == 0) {
        return;
    }
    if (dk_obj2d_is_registered((void*)s0) == 0) {
        return;
    }
    if (s0->v388 == 294) {
        return;
    }
    func_00138c10((void*)s0, 294);
}
}  // namespace n00262360

// 002623c8 (was src/anon/perm_002623c8.cpp)
namespace n002623c8 {
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
extern s32 tz_menu_priority asm("tz_menu_priority");
extern u32 camp_menu_lay_unit_image asm("camp_menu_lay_unit_image");
extern u32 camp_menu_lay_unit_seq asm("camp_menu_lay_unit_seq");
extern u32 camp_menu_lay asm("camp_menu_lay");
extern u16 D_00373288[] asm("D_00373288");
u8 *func_00257770(void) asm("_ZN2Tz5CmTop13GetListBufferEv");
s32 dk_obj2d_is_registered(u8 *) asm("_Z22dk_obj2d_is_registeredjjjj");
void func_0028d980(u8 *, s32, u32, u32, u32, s32, s32, s32, s32) asm("_ZN2Tz10MenuCursor6CreateEz");
s32 func_0023aa98(u8 *) asm("_ZN2YI8SEQUENCE10GetParamExEv");
s32 func_0023aa58(u8 *) asm("_ZN2YI8SEQUENCE12GetParamSizeEv");
s32 func_00257140(s32) asm("_ZN2Tz5CmTop18GetFontColorSeqNumEi");
void func_0028dcc0(u8 *, u8 *) asm("_ZN2Tz10MenuCursor12AttachSpriteEz");
void func_00139620(u8 *) asm("_ZN2dk5Obj2D17getSeqPraramXYOffEv");
void func_00138c68(u8 *, s32, s32) asm("_ZN2dk6Sprite12setOffsetPosEii");
s32 YS__MESSAGE__Get(s32) asm("_Z16YS__MESSAGE__Getjjjj");
void func_00262768(void) asm("_ZN2Tz6CmItem11ChgCategoryEi");
// Builds the category list on the camp menu Items page: one entry per item category,
// with its name text, icon and new-mark, from the item stock.
/*TARGET 002623c8*/
void Tz__CmItem__CreateCategory(void) asm("Tz__CmItem__CreateCategory");
void Tz__CmItem__CreateCategory(void)
{
  unsigned short new_var2;
  s32 y = 0;
  u8 *p = func_00257770();
  u8 *new_var;
  u8 *hdr = p + 2504;
  u8 *sz;
  dk_obj2d_is_registered(hdr);
  new_var = hdr;
  new_var2 = 241;
  u8 *e = p + 3376;
  s32 id = tz_menu_priority;
  func_0028d980(new_var, id++, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, new_var2, 242, -1, 0);
  s32 step = func_0023aa98(p + 2528);
  s32 i = 4;
  s32 w = func_0023aa58(p + 2528);
  s32 k = func_00257140(0);
  u16 *t = D_00373288;
  do
  {
    if (1)
    {
      func_0028d980(e, id, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, k, -1, -1, 0);
      func_0028dcc0(e, hdr);
      func_00139620(e);
      *((s32 *) (e + 432)) = 2;
    }
    new_var = e;
    func_00138c68(new_var, y, 0);
    y += step;
    *((s32 *) (e + 408)) = YS__MESSAGE__Get(*(t++));
    *((s32 *) (e + 424)) = w;
    i--;
    e += 436;
  }
  while (i >= 0);
  func_00262768();
}
}  // namespace n002623c8

// 00262538 (was src/yw/scrollbar.cpp)
namespace Tz { // method 00262538
u32 func_00257770() asm("func_00257770");
u32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
void func_0028dac8(...) asm("func_0028dac8");
// Fades out the camp item list scroll bar when it is registered.
/*TARGET 00262538*/
void ScrollBar::FadeOut() {
    u32 s0 = func_00257770() + 2504;
    if (dk_obj2d_is_registered(s0) != 0) {
        func_0028dac8(s0, 243);
    }
}
}  // Tz

// 00262588 (was src/anon/batch_w91.cpp)
namespace n00262588 {
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
void func_00139510(void*) asm("func_00139510");
// --- 00262588  Tz::CmItem::LeaveStock
u8* cmtop_list_buffer(void) asm("_ZN2Tz5CmTop13GetListBufferEv");
void LeaveStock(void*) asm("_ZN2Tz6CmItem10LeaveStockEv");
// Item menu: closes the stock list parts.
/*TARGET 00262588*/
void LeaveStock(void*) asm("_ZN2Tz6CmItem10LeaveStockEv");
void LeaveStock(void*) {
    u8* b = cmtop_list_buffer();
    if (dk_obj2d_is_registered(b + 2504)) func_00139510(b + 2504);
    for (s32 i = 0; i < 5; i++) {
        u8* o = b + 3376 + i * 436;
        if (dk_obj2d_is_registered(o)) (*(void (**)(u8*))(*(u8**)o + 20))(o);
    }
    if (dk_obj2d_is_registered(b + 816)) func_00139510(b + 816);
}
}  // namespace n00262588

// 00262650 (was src/anon/batch_w1581_g.cpp)
namespace n00262650 {
u32 func_00257770() asm("func_00257770");
u32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
// Returns nonzero when any of the item menu's stock sprites (the list, its five rows or
// the header) is still on screen.
/*TARGET 00262650*/
u32 Tz__CmItem__isExistStock(void) asm("Tz__CmItem__isExistStock");
u32 Tz__CmItem__isExistStock(void) {
    u32 base = func_00257770();
    u32 r = dk_obj2d_is_registered(base + 0x9C8);
    if (r == 0) {
        s32 i;
        for (i = 0; i < 5; i++) {
            if (dk_obj2d_is_registered(base + 0xD30 + i * 0x1B4) != 0) { r = 1; break; }
        }
        if (r == 0) r = dk_obj2d_is_registered(base + 0x330);
    }
    return r;
}
}  // namespace n00262650

// 002626f0 (was gap)
namespace n002626f0 {
u8* func_00257770() asm("func_00257770");
s32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern u32 cmenu_help_mess asm("cmenu_help_mess");
s32 Tz__Select__GetPtr2Idx(u32, u8*) asm("Tz__Select__GetPtr2Idx");
u32 func_00257130() asm("func_00257130");
s32 func_00281f30(u32) asm("func_00281f30");
void YS__MESSAGEDRAW__MESSAGEDRAW(u8*, s32, s32, u32, s32) asm("YS__MESSAGEDRAW__MESSAGEDRAW");
s32 func_0023aa18(u8*) asm("func_0023aa18");
s32 func_0023aa38(u8*) asm("func_0023aa38");
u32 func_0023a918(u8*) asm("func_0023a918");
void YS__MESSAGEDRAW__draw(u8*, s32, s32, u32) asm("YS__MESSAGEDRAW__draw");

// Returns 1 when the camp item stock sprite plays animation 242.
s32 func_002626f0() asm("func_002626f0");
s32 func_002626f0() {
    u8* o = func_00257770() + 2504;
    dk_obj2d_is_registered(o);
    return ((DkSprite*)o)->anim == 0xf2;
}

}  // namespace n002626f0

// 00262730 (was src/anon/batch_w1581_g.cpp)
namespace n00262730 {
u32 func_00257770() asm("func_00257770");
u32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
void func_0028da70(u32, s32) asm("func_0028da70");
// Plays animation 242 on the camp item stock sprite.
/*TARGET 00262730*/
void cmitem_set_stock_seq_242(void) asm("cmitem_set_stock_seq_242");
void cmitem_set_stock_seq_242(void) {
    u32 p = func_00257770() + 0x9C8;
    dk_obj2d_is_registered(p);
    func_0028da70(p, 0xF2);
}
}  // namespace n00262730

// 00262768 (was src/anon/auto80_199_queue.cpp)
namespace n00262768 {
// Items page: creates the item picture sprite if needed, attaches it to the item frame
// and moves it to the position of the currently selected item row.
/*TARGET 00262768*/
void func_00262768(void) asm("_Z13func_00262768v");
void func_00262768(void) {
    u32 s1 = func_00257770();
    u32 s0 = s1 + 816;

    if (dk_obj2d_is_registered(s0) == 0) {
        func_0028d8c0(s0, (u32)(tz_menu_priority + 2), (u32)camp_menu_lay_unit_image, (u32)camp_menu_lay_unit_seq, (u32)camp_menu_lay, 240, (u32)-1, 0);
    }

    func_0028dcc0(s0, s1 + 2504);

    s32 v0;
    s32 v1;
    s32 idx = (s32)D_0035f0b5;
    u32 p = s1 + 3376 + (u32)(idx * 436);

    func_00138c78(p, (u32)&v0, (u32)&v1);
    ((dk::Sprite*)(u32)s0)->setOffsetPos((u32)v0, (u32)v1);
}
}  // namespace n00262768

// 00262820 (was src/anon/batch_w109.cpp)
namespace n00262820 {
// ---- f19.cpp
extern s32 camp_menu_list_sel asm("camp_menu_list_sel");
extern s32 D_0035ef6c asm("D_0035ef6c");
extern s32 camp_menu_scroll_bar asm("camp_menu_scroll_bar");
extern s32 D_00373278 asm("D_00373278");
extern s32 D_0037327c asm("D_0037327c");
u8* func_00257770(void) asm("func_00257770");
s32 func_00257130(void) asm("func_00257130");
s32 func_00281f18(s32) asm("func_00281f18");
s32 func_002892f8(s32) asm("func_002892f8");
u8* func_002891b8(s32, s32) asm("func_002891b8");
void func_00138c10(u8*, s32) asm("func_00138c10");
s32 YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
void Tz__CmItem__UpdateHelpMess(void) asm("Tz__CmItem__UpdateHelpMess");
s32 func_0028b038(s32) asm("func_0028b038");
void Tz__ItemInfo__MakeMsgTbl(s32, s32, s32) asm("Tz__ItemInfo__MakeMsgTbl");
u8* func_00281f30(s32) asm("func_00281f30");
struct E262820 { u16 id; u16 pad[2]; };
E262820* func_00281f20(s32) asm("func_00281f20");
void Tz__ScrollBar__SetPos(s32, s32) asm("Tz__ScrollBar__SetPos");
s32 Tz__CmNewFlg__isItemNew(u16) asm("Tz__CmNewFlg__isItemNew");
s32 Tz__CmNewFlg__isItemHist(u16) asm("Tz__CmNewFlg__isItemHist");
// Refreshes the help text for the item under the cursor on the camp menu Items page.
/*TARGET 00262820*/
void Tz__CmItem__UpdateListMess(void) asm("Tz__CmItem__UpdateListMess");
void Tz__CmItem__UpdateListMess(void) {
    s32 i;
    u8* g = func_00257770();
    s32 cnt = func_00281f18(func_00257130());
    s32 n = func_002892f8(camp_menu_list_sel);
    for (i = 0; i < n; i++) {
        *(s32*)&((DkSpriteMessage*)func_002891b8(camp_menu_list_sel, i))->text = 0;
        func_00138c10(g + 0x87d0 + i * 408, D_0035ef6c);
    }
    if (cnt == 0) {
        func_00138c10(func_002891b8(camp_menu_list_sel, 0), 302);
        DkSpriteMessage* p = (DkSpriteMessage*)func_002891b8(camp_menu_list_sel, 0);
        p->text = YS__MESSAGE__Get(0x845a);
        ((DkSpriteMessage*)func_002891b8(camp_menu_list_sel, 0))->align_type = 2;
    } else {
        s32 sel = func_0028b038(camp_menu_list_sel);
        Tz__ItemInfo__MakeMsgTbl(func_00257130(), sel, 18);
        u8* b = func_00281f30(func_00257130());
        E262820* l = func_00281f20(func_00257130());
        Tz__ScrollBar__SetPos(camp_menu_scroll_bar, sel / 2);
        u8* q = g + 0x87d0;
        for (i = 0; i < 18; i++) {
            if (i + sel >= cnt) break;
            ((DkSpriteMessage*)func_002891b8(camp_menu_list_sel, i))->text = (u32)(b + 16 + i * 80);
            if (Tz__CmNewFlg__isItemNew(l[sel + i].id)) func_00138c10(q, Tz__CmNewFlg__isItemHist(l[sel + i].id) ? D_0037327c : D_00373278);
            q += 408;
        }
    }
    Tz__CmItem__UpdateHelpMess();
}
}  // namespace n00262820

// 00262a30 (was src/anon/batch_w1581_g.cpp)
namespace n00262a30 {
u32 func_00257770() asm("func_00257770");
u32 func_00257130() asm("func_00257130");
u32 func_00281f20(u32) asm("func_00281f20");
s32 func_0028b040(u32) asm("func_0028b040");
s32 Tz__CmNewFlg__isItemNew(u32) asm("Tz__CmNewFlg__isItemNew");
s32 Tz__CmNewFlg__isItemHist(u32) asm("Tz__CmNewFlg__isItemHist");
void cmnewflg_set_sram_bit(u32) asm("cmnewflg_set_sram_bit");
s32 func_002891e8(u32) asm("func_002891e8");
void func_00138c10(u32, s32) asm("func_00138c10");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern s32 D_00373278 asm("D_00373278");
extern s32 D_0037327c asm("D_0037327c");
// Item menu: clears the "new" mark of the selected item once it is seen.
/*TARGET 00262a30*/
void Tz__CmItem__DrawUpdate(void) asm("Tz__CmItem__DrawUpdate");
void Tz__CmItem__DrawUpdate(void) {
    u32 base = func_00257770();
    u32 info = func_00281f20(func_00257130());
    u16* e = (u16*)(func_0028b040(camp_menu_list_sel) * 6 + info);
    s32 n;
    if (Tz__CmNewFlg__isItemNew(*e) == 0) return;
    cmnewflg_set_sram_bit(*e);
    if (Tz__CmNewFlg__isItemHist(*e) != 0) n = D_0037327c;
    else n = D_00373278;
    func_00138c10(base + func_002891e8(camp_menu_list_sel) * 0x198 + 0x87D0, n);
}
}  // namespace n00262a30

// 00262af8 (was src/anon/batch_w92.cpp)
namespace n00262af8 {
struct I262 { u16 h0; u16 pad[4]; u16 h10; u16 pad2[4]; u16 h20; };
s32 func_00287bc0(void) asm("func_00287bc0");
s32 func_002891e8(u32) asm("func_002891e8");
s32 func_00289300(u32) asm("func_00289300");
void func_00263a58(s32, s32) asm("func_00263a58");
u32 func_00257130(void) asm("func_00257130");
s32 func_00281f18(u32) asm("func_00281f18");
u32 func_0028b040(u32) asm("func_0028b040");
I262* Tz__CmItem__isSoraOnly(u32) asm("Tz__CmItem__isSoraOnly");
void helpmess_set(u16) asm("helpmess_set");
s32 func_002570a0(s32) asm("func_002570a0");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
// Camp menu items: sets the help text for the current mode: category hint in the
// category list, the selected item's description (with a Sora-only note) in the item
// list, and the item's text when using it.
/*TARGET 00262af8*/
void Tz__CmItem__UpdateHelpMess(void) asm("Tz__CmItem__UpdateHelpMess");
void Tz__CmItem__UpdateHelpMess(void) {
    s32 m = func_00287bc0();
    u32 t;
    if (m == 1) {
        t = func_002891e8(camp_menu_list_sel);
        func_00263a58((s32)t >= func_00289300(camp_menu_list_sel) ? 0xbb87 : 0xbb86, 1);
    } else if (m == 10) {
        if (!func_00281f18(func_00257130())) {
            func_00263a58(-1, 1);
            return;
        }
        t = func_0028b040(camp_menu_list_sel);
        if (!Tz__CmItem__isSoraOnly(t)) return;
        if (!Tz__CmItem__isSoraOnly(t)->h0) return;
        func_00263a58((u16)(Tz__CmItem__isSoraOnly(t)->h10 | 0x8000), 1);
        helpmess_set(Tz__CmItem__isSoraOnly(t)->h20);
    } else if ((u32)(m - 11) < 2) {
        func_00263a58((u16)(Tz__CmItem__isSoraOnly(func_002570a0(10))->h10 | 0x8000), 1);
    }
}
}  // namespace n00262af8

// 00262c40 (was src/anon/batch_w38.cpp)
namespace n00262c40 {
void CmItem_FadeOutWarn(void*) asm("_ZN2Tz6CmItem11FadeOutWarnEv");
u8* func_00257770(void) asm("func_00257770");
s32 func_00287bc0(void) asm("func_00287bc0");
void func_0028dac8(void*, s32) asm("func_0028dac8");
// Fades out the camp item warning parts.
/*TARGET 00262c40*/
void CmItem_FadeOutWarn(void*) asm("_ZN2Tz6CmItem11FadeOutWarnEv");
void CmItem_FadeOutWarn(void*) {
    s32 m = func_00287bc0();
    u8* b = func_00257770();
    if ((u32)(m - 11) < 4) {
        func_0028dac8(b, 298);
        func_0028dac8(b + 0xb350, 307);
    }
}
}  // namespace n00262c40

// 00262cb8 (was src/anon/batch_wcx2.cpp)
namespace n00262cb8 {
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
struct ObB74 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    u8 pad[432];
};
struct Sys74 {
    u8 w0[816];
    u8 w1[816];
    u8 w2[3376 - 1632];
    ObB74 a[24];
    u8 pad[24304 - 3376 - 24 * 436];
    ObB74 b[24];
};
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern u32 camp_menu_sub_sel asm("camp_menu_sub_sel");
extern u32 camp_menu_confirm_sel asm("camp_menu_confirm_sel");
Sys74* func_00257770(void) asm("func_00257770");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void func_00139510__97494(void*) asm("func_00139510");
s32 func_0028acc8(u32) asm("func_0028acc8");
void func_0028abe0(u32) asm("func_0028abe0");
void LeaveWarn74(void) asm("_ZN2Tz6CmItem9LeaveWarnEv");
// Hides the item menu warning windows and lists: releases the windows, closes the three
// select lists and every registered row sprite.
/*TARGET 00262cb8*/
void LeaveWarn74(void) asm("_ZN2Tz6CmItem9LeaveWarnEv");
void LeaveWarn74(void)
{
    Sys74* s = func_00257770();
    if (dk_obj2d_is_registered(s)) func_00139510__97494(s);
    if (dk_obj2d_is_registered(s->w2)) func_00139510__97494(s->w2);
    u8* x = (u8*)s + 0xb350;
    if (dk_obj2d_is_registered(x)) func_00139510__97494(x);
    if (func_0028acc8(camp_menu_list_sel)) func_0028abe0(camp_menu_list_sel);
    if (func_0028acc8(camp_menu_sub_sel)) func_0028abe0(camp_menu_sub_sel);
    if (func_0028acc8(camp_menu_confirm_sel)) func_0028abe0(camp_menu_confirm_sel);
    for (s32 i = 0; i < 24; i++) {
        if (dk_obj2d_is_registered(&s->a[i])) s->a[i].v5();
        if (dk_obj2d_is_registered(&s->b[i])) s->b[i].v5();
    }
    if (dk_obj2d_is_registered(s->w1)) func_00139510__97494(s->w1);
}
}  // namespace n00262cb8

// 00262e30 (was src/anon/batch_w83.cpp)
namespace n00262e30 {
u8* func_00257770(void) asm("func_00257770");
extern void* camp_menu_list_sel asm("camp_menu_list_sel");
extern void* camp_menu_sub_sel asm("camp_menu_sub_sel");
extern void* camp_menu_confirm_sel asm("camp_menu_confirm_sel");
u8 func_00139d78c(void*) asm("dk_obj2d_is_registered");
u8 func_0028acc8c(void*) asm("func_0028acc8");
/*TARGET 00262e30*/
// Is anything in this menu still busy?
u8 cmitem_is_any_part_exist(void) asm("cmitem_is_any_part_exist");
// Is anything in this menu still busy?
u8 cmitem_is_any_part_exist(void) {
    u8 r;
    u8* s = func_00257770();
    if ((r = func_00139d78c(s))) return r;
    if ((r = func_00139d78c(s + 1632))) return r;
    if ((r = func_00139d78c(s + 0xb350))) return r;
    if ((r = func_0028acc8c(camp_menu_list_sel))) return r;
    if ((r = func_0028acc8c(camp_menu_sub_sel))) return r;
    if ((r = func_0028acc8c(camp_menu_confirm_sel))) return r;
    s32 i;
    u8* e;
    for (i = 0, e = s; i < 24; i++, e += 436) {
        if ((r = func_00139d78c(e + 3376))) return r;
        if ((r = func_00139d78c(e + 24304))) return r;
    }
    r = func_00139d78c(s + 816);
    return r;
}
}  // namespace n00262e30

// 00262f18 (was src/anon/tiny_auto80_queue.cpp)
namespace n00262f18 {
u32 func_00257770(...) asm("func_00257770");
// Returns 1 if either of the two item menu list sprites is playing animation 0x129 or
// 0x132, otherwise 0.
/*TARGET 00262f18*/
u32 is_state_0x129_or_0x132(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z23is_state_0x129_or_0x132jjjjjjjj");
u32 is_state_0x129_or_0x132(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r2 = ((u32(*)())func_00257770)();
    r15 = ((u32*)(u32)r2)[97];
    r14 = (u32)(0u | 0xb350u);
    r14 = (u32)(r2 + r14);
    r15 = (u32)(r15 ^ 0x0129u);
    r2 = ((u32)r15 < 0x00000001u);
    if (r2 == 0u) {
        r15 = ((u32*)(u32)r14)[97];
        r15 = (u32)(r15 ^ 0x0132u);
        r2 = ((u32)r15 < 0x00000001u);
    }
    return r2;
}
}  // namespace n00262f18

// 00262f58 (was src/anon/batch_w1581_g.cpp)
namespace n00262f58 {
u32 func_00257770() asm("func_00257770");
void func_0028da70(u32, s32) asm("func_0028da70");
// Plays animations 0x129 and 0x132 on the camp item page sprites.
/*TARGET 00262f58*/
void cmitem_set_seq_129_132(void) asm("cmitem_set_seq_129_132");
void cmitem_set_seq_129_132(void) {
    u32 p = func_00257770();
    func_0028da70(p, 0x129);
    func_0028da70(p + 0xB350, 0x132);
}
}  // namespace n00262f58

// 00262fa0 (was src/anon/batch_w62.cpp)
namespace n00262fa0 {
s32 func_00287bc0(void) asm("func_00287bc0");
u8* func_00257770(void) asm("func_00257770");
void func_0028dac8(u8*, u32) asm("func_0028dac8");
void func_0027e6e0(void) asm("func_0027e6e0");
void cm_FadeOutStock(void* self) asm("_ZN2Tz6CmItem12FadeOutStockEv");
// Fades out the stock display in camp menu mode 12.
/*TARGET 00262fa0*/
void cm_FadeOutStock(void* self) asm("_ZN2Tz6CmItem12FadeOutStockEv");
void cm_FadeOutStock(void* self) {
    s32 m = func_00287bc0();
    u8* o = func_00257770();
    if (m == 12) {
        func_0028dac8(o + 408, 301);
        func_0027e6e0();
    }
}
}  // namespace n00262fa0

// 00262ff8 (was src/anon/batch_w83.cpp)
namespace n00262ff8 {
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_0028acc8(void*) asm("func_0028acc8");
void func_0028abe0(void*) asm("func_0028abe0");
u8* func_00257770(void) asm("func_00257770");
extern void* camp_menu_sub_sel asm("camp_menu_sub_sel");
extern void* camp_menu_confirm_sel asm("camp_menu_confirm_sel");
void func_00139510(void*) asm("func_00139510");
s32 Tz__SimpleStat__isExist(void) asm("Tz__SimpleStat__isExist");
void Tz__SimpleStat__Leave(void) asm("Tz__SimpleStat__Leave");
// Tz CmItem LeaveHelp
void LeaveHelp(void*) asm("_ZN2Tz6CmItem9LeaveHelpEv");
/*TARGET 00262ff8*/
void LeaveHelp(void*) asm("_ZN2Tz6CmItem9LeaveHelpEv");
void LeaveHelp(void*) {
    u8* s = func_00257770();
    u8* w = s + 408;
    if (dk_obj2d_is_registered(w)) func_00139510(w);
    w = s + 2068;
    if (dk_obj2d_is_registered(w)) func_00139510(w);
    if (func_0028acc8(camp_menu_sub_sel)) func_0028abe0(camp_menu_sub_sel);
    if (func_0028acc8(camp_menu_confirm_sel)) func_0028abe0(camp_menu_confirm_sel);
    if (Tz__SimpleStat__isExist()) Tz__SimpleStat__Leave();
    w = s + 1224;
    if (dk_obj2d_is_registered(w)) func_00139510(w);
}
}  // namespace n00262ff8

// 002630d8 (was src/anon/batch_w64.cpp)
namespace n002630d8 {
// Disables sibling calls (empty destructor keeps a cleanup pending).
struct NoTail { ~NoTail() {} };
// ---------------------------------------------------------------------------
u8* func_00257770(void) asm("func_00257770");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_0028acc8(u32) asm("func_0028acc8");
extern u32 camp_menu_sub_sel asm("camp_menu_sub_sel");
extern u32 camp_menu_confirm_sel asm("camp_menu_confirm_sel");
void Tz__SimpleStat__isExist(void) asm("Tz__SimpleStat__isExist");
// Item menu: void "is exist" check: returns at the first use-list part that is still shown or
// busy, otherwise calls Tz__SimpleStat__isExist (its result is dropped).
/*TARGET 002630d8*/
void Tz__CmItem__isExistUseList(void) asm("Tz__CmItem__isExistUseList");
void Tz__CmItem__isExistUseList(void) {
    NoTail nt;
    u8* o = func_00257770();
    if (dk_obj2d_is_registered(o + 408)) return;
    if (dk_obj2d_is_registered(o + 2068)) return;
    if (dk_obj2d_is_registered(o + 1224)) return;
    if (func_0028acc8(camp_menu_sub_sel)) return;
    if (func_0028acc8(camp_menu_confirm_sel)) return;
    Tz__SimpleStat__isExist();
}
}  // namespace n002630d8

// 00263160 (was src/anon/tiny_jal_wrappers.cpp)
namespace n00263160 {
u32 func_00257770(u32, u32, u32, u32) asm("_Z13func_00257770jjjj");
// Probably returns whether the camp menu top work is in state 300.
/*TARGET 00263160*/
u32 is_field796_eq300(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z17is_field796_eq300jjjj");
u32 is_field796_eq300(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = func_00257770(r4, r5, r6, r7);
    r2 = *(u32*)((u32)r2 + (s32)(796));
    r2 = (u32)(r2 ^ 0x012cu);
    r2 = ((u32)r2 < 0x00000001u);
    return r2;
}
}  // namespace n00263160

// 00263188 (was src/anon/batch_w1.cpp)
namespace n00263188 {
void* func_00257770(void) asm("func_00257770");
void func_0028da70(void*, s32) asm("func_0028da70");
/*TARGET 00263188*/
void cmitem_set_use_list_seq_300(void) asm("cmitem_set_use_list_seq_300");
void cmitem_set_use_list_seq_300(void) {
    func_0028da70((u8*)func_00257770() + 408, 300);
}
}  // namespace n00263188

// 002631b0 (was src/anon/batch_w9.cpp)
namespace n002631b0 {
u8* func_00257770(void) asm("func_00257770");
void func_0028da70(void*, u32) asm("func_0028da70");
/*TARGET 002631b0*/
// 0x0025a1d0: definition moved into src/anon/unit_002588e8.cpp

void cmitem_set_seq_307(void) asm("cmitem_set_seq_307");
// 0x0025a1d0: definition moved into src/anon/unit_002588e8.cpp

void cmitem_set_seq_307(void) {
    func_0028da70(func_00257770() + 0xb350, 307);
}
}  // namespace n002631b0

// 002631d8 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n002631d8 {
u32 cmtop_any_list_obj_exists(u32, u32, u32, u32) asm("_Z25cmtop_any_list_obj_existsjjjj");
/*TARGET 002631d8*/
// 0x002595b8: definition moved into src/anon/unit_002588e8.cpp

u32 cmitem_any_list_obj_exists(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z26cmitem_any_list_obj_existsjjjj");
// 0x002595b8: definition moved into src/anon/unit_002588e8.cpp

u32 cmitem_any_list_obj_exists(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    u32 (*fp_call4_00257910)(u32, u32, u32, u32) = cmtop_any_list_obj_exists;
    r2 = fp_call4_00257910(r4, r5, r6, r7);
    return r2;
}
}  // namespace n002631d8

// 002631f8 (was src/anon/tiny.cpp)
namespace n002631f8 {
void Tz__CmTop__LeaveListSubWin(void*) asm("_Z26Tz__CmTop__LeaveListSubWinPv");
/*TARGET 002631f8*/
// 0x0025f550: definition moved into src/anon/unit_0025da20.cpp
void cmitem_leave_list_sub_win(BD_VALUE* bd) asm("_Z25cmitem_leave_list_sub_winP8BD_VALUE");
// 0x0025f550: definition moved into src/anon/unit_0025da20.cpp
void cmitem_leave_list_sub_win(BD_VALUE* bd) { Tz__CmTop__LeaveListSubWin(bd); }
}  // namespace n002631f8


// 00263210 (was gap): item name draw: printer set-up from the sequence position, then draw at it.
namespace n00263210 {
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
s32 Tz__Select__GetPtr2Idx(u32, u8*) asm("Tz__Select__GetPtr2Idx");
u32 func_00257130() asm("func_00257130");
s32 func_00281f30(u32) asm("func_00281f30");
void YS__MESSAGEDRAW__MESSAGEDRAW(u8*, s32, s32, u32, s32) asm("YS__MESSAGEDRAW__MESSAGEDRAW");
s32 func_0023aa18(u8*) asm("func_0023aa18");
s32 func_0023aa38(u8*) asm("func_0023aa38");
u32 func_0023a918(u8*) asm("func_0023a918");
void YS__MESSAGEDRAW__draw(u8*, s32, s32, u32) asm("YS__MESSAGEDRAW__draw");
static inline u32 Get(u8* p, s32 off) { return *(u32*)(p + off); }
// Draws an item list entry's text at its row position in the camp item list.
void func_00263210(s32 x, s32 y, s32 a2, s32 a3, u8* o) asm("func_00263210");
void func_00263210(s32 x, s32 y, s32 a2, s32 a3, u8* o) {
    u8 buf[96];
    s32 n = Tz__Select__GetPtr2Idx(camp_menu_list_sel, o);
    s32 w = func_00281f30(func_00257130()) + n * 80;
    YS__MESSAGEDRAW__MESSAGEDRAW(buf, 1, w, Get(o, 424), 1);
    YS__MESSAGEDRAW__draw(buf, func_0023aa18(o + 24) + x, func_0023aa38(o + 24) + y, func_0023a918(o + 24));
}
}  // namespace n00263210
