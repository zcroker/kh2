/*
 * System overview: the ability list of the camp menu Abilities page (Tz::CmAbility), second part.
 * What it does in the game: refreshes the visible rows of the ability list (names, AP costs, on or
 *   off, greyed out rows), reports whether the list is still busy and fades it out.
 * Main functions: Tz::CmAbility::UpdateSelList, FadeOutSelList, isExistSelList.
 * Globals: cm_ability_work, camp_menu_list_sel, camp_menu_scroll_bar.
 * Connections: the first part is unit_002793b0.cpp; Tz::CmNewFlg and Tz::CmCustom.
 */
// Linked unit 0x0027a108-0x0027a6d8 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include <stdarg.h>
#include "../tozawa/menu_sound.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../harata/libdk/sprite.hpp"

// 0027a108 (was src/anon/batch_w41.cpp)
namespace n0027a108 {
// 0x00259510: definition moved into src/anon/unit_002588e8.cpp

u32 func_00257770(void) asm("func_00257770");
s32 func_00287bc0(void) asm("func_00287bc0");
void func_0028dac8(u32, u32) asm("func_0028dac8");
s32 func_0028acc8(u32) asm("func_0028acc8");
s32 func_0028acb8(u32) asm("func_0028acb8");
void func_0028aa40(u32) asm("func_0028aa40");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
// When the menu mode is 15, fades out the camp ability list and, if the cursor is active and not
// locked, calls func_0028aa40 on it (probably hides it).
/*TARGET 0027a108*/
void Tz__CmAbility__FadeOutSelList(void) asm("Tz__CmAbility__FadeOutSelList");
void Tz__CmAbility__FadeOutSelList(void) {
    u32 o = func_00257770();
    if (func_00287bc0() == 15) {
        func_0028dac8(o, 142);
        if (func_0028acc8(camp_menu_list_sel) && !func_0028acb8(camp_menu_list_sel)) func_0028aa40(camp_menu_list_sel);
    }
}
}  // namespace n0027a108

// 0027a180 (was src/anon/auto200_999.cpp)
namespace n0027a180 {
void cmtop_leave_list_all(void) asm("_Z20cmtop_leave_list_allv");
void func_0028abe0(u32) asm("_Z13func_0028abe0j");
u32 func_0028acc8(u32) asm("_Z13func_0028acc8j");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
/*TARGET 0027a180*/
// 0x00271e80: definition moved into src/anon/unit_00271e08.cpp

void Tz__CmAbility__LeaveSelList() asm("_Z27Tz__CmAbility__LeaveSelListv");
// 0x00271e80: definition moved into src/anon/unit_00271e08.cpp

void Tz__CmAbility__LeaveSelList() {
    cmtop_leave_list_all();
    if (func_0028acc8(camp_menu_list_sel) != 0) {
        func_0028abe0(camp_menu_list_sel);
    }
}
}  // namespace n0027a180

// 0027a1c8 (was src/anon/tiny_auto80_queue.cpp)
namespace n0027a1c8 {
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
u32 func_0028acc8(...) asm("func_0028acc8");
// 0x00262118: definition moved into src/anon/unit_0025f6b8.cpp

extern "C" u32 cmtop_any_obj_exists(...) asm("cmtop_any_obj_exists");
// Ability menu: returns true while the top menu objects or the list are still busy.
/*TARGET 0027a1c8*/
u32 Tz__CmAbility__isExistSelList() asm("_Z29Tz__CmAbility__isExistSelListv");
u32 Tz__CmAbility__isExistSelList() {
    u32 v0 = cmtop_any_obj_exists();
    if (v0 == 0u) {
        u32 a0 = *(u32*)(u32)&camp_menu_list_sel;
        if (a0 != 0u) {
            v0 = (u32)(0u < func_0028acc8(a0));
        }
    }
    return v0;
}
}  // namespace n0027a1c8


// 0027a208 (was src/anon/asm_0027a208.s, whole asm until 2026-11-21)
namespace n0027a208 {
/* List rows: reset every row, then one row per table entry from the scroll top: group header when the
 * group byte changes, name, optional count text, icon and a colour for the equip state.
 * v is the one scratch value of the function (selector, colour, icon byte): it keeps s0 busy, so the
 * table address high part and the row pointers land in s1 like the original. */
struct Ent { s8 b0; s8 b1; s8 b2; u8 b3; u16 h; s8 f; u8 pad; };
struct Tbl { u8 pad[7]; s8 count; Ent e[1]; };
u8* func_00257770(void) asm("func_00257770");
s32 func_002892f8(void*) asm("func_002892f8");
u8* func_002891b8(void*, s32) asm("func_002891b8");
void func_00138c10(void*, s32) asm("func_00138c10");
s32 func_00257140(s32) asm("func_00257140");
s32 YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
s32 func_0028b038(void*) asm("func_0028b038");
void Tz__ScrollBar__SetPos(void*, s32) asm("Tz__ScrollBar__SetPos");
s32 func_002570a0(s32) asm("func_002570a0");
void cmability_split_type_index(s32, s32*, s32*) asm("cmability_split_type_index");
void anim_store4(void*, s32, s32, s32) asm("anim_store4");
s32 ability_entry_selectable(s32) asm("ability_entry_selectable");
s32 func_00259618(u16, u8*, s32) asm("func_00259618");
s32 YS__MESSAGE__Sprintf(u8*, void*, s32) asm("YS__MESSAGE__Sprintf");
u8* Tz__CmCustom__GetFriendInfo(s32, s32) asm("Tz__CmCustom__GetFriendInfo");
s32 func_002595b8(s32, u8*, s32) asm("func_002595b8");
s32 Tz__CmNewFlg__isAbilityNewMember(s32, s32) asm("Tz__CmNewFlg__isAbilityNewMember");
s32 Tz__CmNewFlg__isAbilityHistMember(s32, s32) asm("Tz__CmNewFlg__isAbilityHistMember");
s32 cmability_nth_type_bit(s32) asm("cmability_nth_type_bit");
s32 Tz__CmNewFlg__isAbilityNewForm(s32, s32) asm("Tz__CmNewFlg__isAbilityNewForm");
s32 Tz__CmNewFlg__isAbilityHistForm(s32, s32) asm("Tz__CmNewFlg__isAbilityHistForm");
extern void* camp_menu_list_sel asm("camp_menu_list_sel");
extern s32 D_0035ef6c asm("D_0035ef6c");
extern Tbl* cm_ability_work asm("cm_ability_work");
extern void* camp_menu_scroll_bar asm("camp_menu_scroll_bar");
extern s16 D_00373e18[] asm("D_00373e18");
extern s16 D_00373e20[] asm("D_00373e20");
extern u16 D_00373e28[] asm("D_00373e28");
extern u8 str_d_cm_ability[] asm("str_d_cm_ability");
extern s32 D_00373dfc asm("D_00373dfc");
extern s32 D_00373e00 asm("D_00373e00");
// Refreshes the visible rows of the ability list: names, AP costs, on/off
// state and greyed-out rows, plus the scroll bar.
/*TARGET 0027a208*/
void Tz__CmAbility__UpdateSelList(void) asm("Tz__CmAbility__UpdateSelList");
void Tz__CmAbility__UpdateSelList(void) {
    s32 flag;
    s32 id;
    u8* base;
    s32 n;
    s32 i;
    s32 k;
    s32 cur;
    u8* o;
    u8* o2;
    u8* p;
    s32 v;
    u16 h;
    s8 qq;

    i = 0;
    base = func_00257770();
    n = func_002892f8(camp_menu_list_sel);
    for (; i < n; i++) {
        func_00138c10(func_002891b8(camp_menu_list_sel, i), D_0035ef6c);
        o = base + i * 436 + 24304;
        func_00138c10(o, D_0035ef6c);
        ((DkSpriteMessage*)o)->text = 0;
        o = base + i * 436 + 3376;
        func_00138c10(o, D_0035ef6c);
        ((DkSpriteMessage*)o)->text = 0;
        o = base + i * 436 + 13840;
        func_00138c10(o, D_0035ef6c);
        ((DkSpriteMessage*)o)->text = 0;
        func_00138c10(base + i * 408 + 0x87d0, D_0035ef6c);
    }
    if (cm_ability_work->count == 0) {
        o = base + 24304;
        func_00138c10(func_002891b8(camp_menu_list_sel, 0), 236);
        func_00138c10(o, func_00257140(0));
        ((DkSpriteMessage*)o)->align_type = 2;
        ((DkSpriteMessage*)o)->text = YS__MESSAGE__Get(0xb372);
        return;
    }
    k = func_0028b038(camp_menu_list_sel);
    Tz__ScrollBar__SetPos(camp_menu_scroll_bar, k);
    v = func_002570a0(15);
    cmability_split_type_index(v, &flag, &id);
    if (k != 0 && cm_ability_work->e[k].b0 == cm_ability_work->e[k + 1].b0) cur = cm_ability_work->e[k].b0; else cur = -1;
    for (i = 0; i < n; i++, k++) {
        s8 c;
        if (k >= cm_ability_work->count) return;
        c = cm_ability_work->e[k + 1].b0;
        if (cur != c) {
            u8* p1 = base + i * 436 + 3376;
            func_00138c10(p1, D_00373e20[c]);
            ((DkSpriteMessage*)p1)->text = YS__MESSAGE__Get(D_00373e28[c]);
        }
        cur = cm_ability_work->e[k + 1].b0;
        func_00138c10(func_002891b8(camp_menu_list_sel, i), v = D_00373e18[cur]);
        anim_store4(camp_menu_list_sel, i, v, v);
        o2 = base + i * 436;
        h = cm_ability_work->e[k].h;
        func_00138c10(p = o2 + 24304, func_00257140(ability_entry_selectable(k) == 0));
        ((DkSpriteMessage*)p)->text = func_00259618(h, base + i * 32 + 0xae10, cm_ability_work->e[k].f != 0);
        if (!flag) {
            p = o2 + 13840;
            if (cm_ability_work->e[k + 1].b1) {
                o = p;
                func_00138c10(o, 251);
                ((DkSpriteMessage*)o)->text = YS__MESSAGE__Sprintf(base + i * 4 + 0xb170, str_d_cm_ability, cm_ability_work->e[k + 1].b1);
            }
        }
        if (cm_ability_work->e[k + 1].b2 >= 0) {
            v = Tz__CmCustom__GetFriendInfo(4, cm_ability_work->e[k + 1].b2)[4];
            func_002595b8(v, base + i * 4 + 0xb110, 1);
        }
        if (cm_ability_work->e[k + 1].b3 != 0xff) {

            if (!flag) {
                if (!Tz__CmNewFlg__isAbilityNewMember(id, (s8)cm_ability_work->e[k + 1].b3)) continue;
                v = Tz__CmNewFlg__isAbilityHistMember(id, (s8)cm_ability_work->e[k + 1].b3) ? D_00373e00 : D_00373dfc;
            } else {
                qq = cm_ability_work->e[k + 1].b3 & 0x7f;
                if ((s8)cm_ability_work->e[k + 1].b3 & 0x80) {
                    if (!Tz__CmNewFlg__isAbilityNewForm(cmability_nth_type_bit(id), qq)) continue;
                    v = Tz__CmNewFlg__isAbilityHistForm(cmability_nth_type_bit(id), qq) ? D_00373e00 : D_00373dfc;
                } else {
                    if (!Tz__CmNewFlg__isAbilityNewMember(0, qq)) continue;
                    v = Tz__CmNewFlg__isAbilityHistMember(0, qq) ? D_00373e00 : D_00373dfc;
                }
            }
            func_00138c10(base + i * 408 + 0x87d0, v);
        }
    }
}
}  // namespace n0027a208
