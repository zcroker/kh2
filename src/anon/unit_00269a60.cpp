/*
 * System overview: the Equipment page of the pause (camp) menu (Tz::CmEquip).
 * What it does in the game: shows each party member's equipped weapon, armour and accessories,
 *   lists the items that can go into the chosen slot, updates the help text for the item under the
 *   cursor, and fades, loops and closes the list columns.
 * Main functions: Tz__CmEquip__UpdateTopList/UpdateTopSelActive/UpdateEquipList/UpdateHelpMess,
 *   DrawUpdate, GetItemTbl, FadeOutList/SetLoopList/LeaveList, isExistList/isBaseLoop.
 * Globals: cm_equip_work, cm_top_party_info, camp_menu_list_sel, camp_menu_scroll_bar.
 * Connections: the item stat window (unit_00290f78.cpp) that shows the stat changes.
 */
// Linked unit 0x00269658-0x0026a900 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include <stdarg.h>
#include "../harata/libdk/sprite_obj.h"

// 00269658 (was whole asm src/anon/asm_00269658.s)
// Fills the 9 list rows of a menu page, then walks 5 categories (counts from get_indexed_word, ability mask from
// func_002813b8 & func_00281420) and sets each visible row's icon/text from the s16/u16 tables at 0x00373738...
// cat is the counter of loops 1 and 2 (the live-range pass copies it: retail `move s5,zero ... move s2,s5`);
// D_00373738 is read through a reference accessor (gives the retail order/regs of the three hoisted table chains).
// v also holds the func_0028b038 result before it is reused for the loop-1 value: the extra refs give v a
// higher global-alloc priority than the cat range copy, so v gets s1 (ledger logs O10_00269658, O15_00269658).
namespace n00269658 {
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern u32 camp_menu_scroll_bar asm("camp_menu_scroll_bar");
extern u32 D_0035ef6c asm("D_0035ef6c");
extern s16 D_00373738[] asm("D_00373738");
extern s16 D_00373748[] asm("D_00373748");
extern s16 D_00373758[] asm("D_00373758");
extern u16 D_00373768[] asm("D_00373768");
extern s16 D_00373778[] asm("D_00373778");
extern u16 D_00373788[] asm("D_00373788");
u32 func_00257130(void) asm("func_00257130");
s32 func_00281f18(u32) asm("func_00281f18");
u8* func_00257770(void) asm("func_00257770");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_0028b038(u32) asm("func_0028b038");
void Tz__ScrollBar__SetPos(u32, s32) asm("Tz__ScrollBar__SetPos");
s32 func_00257140(s32) asm("func_00257140");
u8* func_002891b8(u32, s32) asm("func_002891b8");
void func_00138c10(void*, s32) asm("func_00138c10");
s32 get_indexed_word(u32, s32) asm("get_indexed_word");
s32 func_002813b8(void) asm("func_002813b8");
s32 func_00281420(void) asm("func_00281420");
u8* func_00281f30(u32) asm("func_00281f30");
u8* func_00281f20(u32) asm("func_00281f20");
s32 func_0028afa8(u32) asm("func_0028afa8");
s32 YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
s32 Tz__CmTop__GetItemFontColor(u16, u8, s32) asm("Tz__CmTop__GetItemFontColor");
static inline s16& A38(s32 k) { return D_00373738[k]; }
// Refreshes the Equipment page top list: equipped item names per slot and the
// scroll bar.
/*TARGET 00269658*/
void Tz__CmEquip__UpdateTopList(void) asm("Tz__CmEquip__UpdateTopList");
void Tz__CmEquip__UpdateTopList(void)
{
    s32 n[5];
    s32 top;
    s32 mask;
    s32 lim;
    u8* w40;
    u8* w44;
    s32 nwrap;
    u8* base;
    s32 cat = 0;
    s32 slot;
    s32 i;
    s16 a;
    u32 b;
    s32 v;
    nwrap = func_00281f18(func_00257130());
    base = func_00257770();
    dk_obj2d_is_registered(base);
    v = func_0028b038(camp_menu_list_sel);
    Tz__ScrollBar__SetPos(camp_menu_scroll_bar, v);
    v = func_00257140(0);
    for (; cat < 9; cat++) {
        func_00138c10(func_002891b8(camp_menu_list_sel, cat), D_0035ef6c);
        func_00138c10(base + cat * 436 + 24304, v);
        ((DkSpriteMessage*)(base + cat * 436 + 24304))->text = 0;
        func_00138c10(base + cat * 436 + 3376, D_0035ef6c);
        ((DkSpriteMessage*)(base + cat * 436 + 3376))->text = 0;
    }
    for (cat = 0; cat < 5; cat++) n[cat] = get_indexed_word(func_00257130(), cat);

    mask = 0;
    if (n[1]) {
        s32 m = func_002813b8();
        mask = m & func_00281420();
    }
    s32 k = 0;
    slot = 0;
    cat = 0;
    top = func_0028b038(camp_menu_list_sel);
    w40 = func_00281f30(func_00257130());
    w44 = func_00281f20(func_00257130());
    lim = func_0028afa8(camp_menu_list_sel);
    for (;;) {
        if (top + slot >= lim) break;
        for (s32 j = 0; j < n[cat] && slot < 9; j++, k++) {
            if (k < top) continue;
            i = -1;
            if (j == 0 || cat == 1) {
                b = -1;
                a = -1;
                if (cat != 1) {
                    a = D_00373758[cat];
                    b = D_00373768[cat];
                } else {
                    s32 c = 0;
                    for (i = 0; i < 7; i++) {
                        if ((u8)((mask >> i) & 1)) {
                            if (c == j) {
                                a = D_00373778[i];
                                b = D_00373788[i];
                                break;
                            }
                            c++;
                        }
                    }
                }
                u8* o = base + slot * 436 + 3376;
                func_00138c10(o, a);
                ((DkSpriteMessage*)o)->text = YS__MESSAGE__Get(b);
            }
            if (cat != 1) a = A38(cat); else a = D_00373748[i];
            b = (top + slot) % nwrap;
            func_00138c10(func_002891b8(camp_menu_list_sel, slot), a);
            i = func_00257140(0);
            if (cat == 4) {
                i = func_00257140(Tz__CmTop__GetItemFontColor(*(u16*)&w44[b * 6], w44[b * 6 + 2], w44[b * 6 + 3] != 0));
            }
            u8* o = base + slot * 436 + 24304;
            slot++;
            func_00138c10(o, i);
            *(u8**)(o + 408) = w40 + b * 80 + 16;
        }
        if (cat + 1 >= 5 && slot < 9) cat = -1;
        cat++;
        if (cat >= 5 || slot >= 9) break;
    }
}
}  // namespace n00269658

// 00269a60 (was src/anon/batch_w2427.cpp)
namespace n00269a60 {
s32 func_00257070(s32) asm("func_00257070");
s32 func_002570a0(s32) asm("func_002570a0");
s32 func_00257130(void) asm("func_00257130");
u8* func_00257770(void) asm("func_00257770");
void func_00263a58(s32, s32) asm("func_00263a58");
s32 func_00269508(s32) asm("func_00269508");
s32 Tz__CmEquip__CurPos2FormType(s32) asm("Tz__CmEquip__CurPos2FormType");
u16* Tz__CmEquip__GetItemTbl(s32, s32) asm("Tz__CmEquip__GetItemTbl");
s32 func_002811b0(s32, s32) asm("func_002811b0");
void itempicdraw_reset_state(void) asm("itempicdraw_reset_state");
void helpmess_set(u16) asm("helpmess_set");
s32 func_00281f18(s32) asm("func_00281f18");
u8* func_00281f20(s32) asm("func_00281f20");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 func_0028b040(s32) asm("func_0028b040");
void func_00291068(s32, s32, u16, u8*, s32, s32) asm("func_00291068");
void Tz__ItemStat__CreateEquip(s32, s32, s32, u16, u8*, s32, s32) asm("Tz__ItemStat__CreateEquip");
void func_00291358(s32) asm("func_00291358");
extern s32 cm_top_party_info asm("cm_top_party_info");
extern s32 D_0035f018 asm("D_0035f018");
extern s32 camp_menu_list_sel asm("camp_menu_list_sel");
extern s32 cm_equip_work asm("cm_equip_work");
// Updates the help text of the camp menu Equip page for the item under the cursor,
// depending on the current form and slot.
/*TARGET 00269a60*/
void Tz__CmEquip__UpdateHelpMess(void) asm("Tz__CmEquip__UpdateHelpMess");
void Tz__CmEquip__UpdateHelpMess(void)
{
    s32 none = 0;
    u8* buf = func_00257770();
    s32 mode = func_00287bc0();
    s32 idx = func_0028b040(camp_menu_list_sel);
    s32 msg;
    if (mode == 2) goto A;
    if (mode == 5 || mode == 6) {
        if (!func_00281f18(cm_equip_work)) { none = 1; goto B; }
    A:
        if (!Tz__CmEquip__GetItemTbl(idx, -1) || !*Tz__CmEquip__GetItemTbl(idx, -1)) none = 1;
    } else if (!idx || !Tz__CmEquip__GetItemTbl(idx - 1, -1) || !*Tz__CmEquip__GetItemTbl(idx - 1, -1)) {
        none = 1;
    }
B:
    if (mode == 2) {
        if (none) msg = -1;
        else msg = (u16)(Tz__CmEquip__GetItemTbl(idx, -1)[5] | 0x8000);
    } else if (mode == 5 || mode == 6) {
        if (func_00281f18(cm_equip_work)) msg = (u16)(Tz__CmEquip__GetItemTbl(idx, -1)[5] | 0x8000);
        else msg = 0x844a;
    } else if (!idx) {
        if (mode == 7) msg = 0xcb8d;
        else msg = mode == 8 ? 0xcb8e : 0x8469;
    } else {
        msg = (u16)(Tz__CmEquip__GetItemTbl(idx - 1, -1)[5] | 0x8000);
    }
    func_00263a58(msg, 1);
    s32 s4 = func_002811b0(cm_top_party_info, func_00257070(1));
    s32 v;
    if (mode == 2) v = func_0028b040(camp_menu_list_sel);
    else v = func_00257070(2);
    s32 s3;
    if (func_00269508(v) == 1) s3 = Tz__CmEquip__CurPos2FormType(v); else s3 = 0;
    if (none) {
        itempicdraw_reset_state();
        if (mode == 2) {
            func_00291358(D_0035f018);
            return;
        }
        v = *(u16*)(func_00281f20(func_00257130()) + func_002570a0(2) * 6);
        if ((mode == 5 || mode == 6)) Tz__ItemStat__CreateEquip(D_0035f018, 3, v, 0, buf + 0xb350, s4, s3);
        else Tz__ItemStat__CreateEquip(D_0035f018, 2, v, 0, buf + 0xb350, s4, s3);
        return;
    }
    idx -= (u32)(mode - 7) < 3;
    helpmess_set(Tz__CmEquip__GetItemTbl(idx, -1)[10]);
    if (mode == 2) {
        func_00291068(D_0035f018, 1, *Tz__CmEquip__GetItemTbl(idx, -1), buf + 0xb350, s4, s3);
        return;
    }
    v = *(u16*)(func_00281f20(func_00257130()) + func_002570a0(2) * 6);
    if ((mode == 5 || mode == 6)) Tz__ItemStat__CreateEquip(D_0035f018, 3, v, *Tz__CmEquip__GetItemTbl(idx, -1), buf + 0xb350, s4, s3);
    else Tz__ItemStat__CreateEquip(D_0035f018, 2, v, *Tz__CmEquip__GetItemTbl(idx, -1), buf + 0xb350, s4, s3);
}
}  // namespace n00269a60

// 00269e20 (was src/anon/batch_w3714_g.cpp)
// shared by the functions below (was copied into each namespace)
struct E6;
struct E6 { s16 a; s16 b; s16 c; };

namespace n00269e20 {
u32 func_00257770(void) asm("func_00257770");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 func_002570a0(s32) asm("func_002570a0");
s32 func_00269508(s32) asm("func_00269508");
void func_0028dac8(u32, s32) asm("func_0028dac8");
s32 func_0028be58(u32) asm("func_0028be58");
void func_0028bdb8(u32) asm("func_0028bdb8");
extern E6 cm_equip_type_table[] asm("cm_equip_type_table");
extern E6 D_003737c8[] asm("D_003737c8");
extern u32 camp_menu_scroll_bar asm("camp_menu_scroll_bar");
// Fades out the two equipment list columns, using the entry numbers for the current
// character page (or fixed defaults), and hides the scroll bar if it is shown.
/*TARGET 00269e20*/
void Tz__CmEquip__FadeOutList(void) asm("Tz__CmEquip__FadeOutList");
void Tz__CmEquip__FadeOutList(void) {
    u32 p = func_00257770();
    s32 m = func_00287bc0();
    u32 t = m - 5;
    if (t < 5) {
        s32 i = func_00269508(func_002570a0(2));
        func_0028dac8(p, cm_equip_type_table[i].b);
        func_0028dac8(p + 0xb350, D_003737c8[i].b);
    } else {
        func_0028dac8(p, 0xe5);
        func_0028dac8(p + 0xb350, 0x121);
    }
    if (func_0028be58(camp_menu_scroll_bar)) {
        func_0028bdb8(camp_menu_scroll_bar);
    }
}
}  // namespace n00269e20

// 00269ef8 (was src/anon/batch_w44.cpp)
namespace n00269ef8 {
void cmtop_leave_list_all(void) asm("cmtop_leave_list_all");
s32 func_0028be58(void*) asm("func_0028be58");
void func_0028be18(void*) asm("func_0028be18");
s32 func_0028acc8(void*) asm("func_0028acc8");
void func_0028abe0(void*) asm("func_0028abe0");
extern void* camp_menu_scroll_bar asm("camp_menu_scroll_bar");
extern void* camp_menu_list_sel asm("camp_menu_list_sel");
// Leaves the equip page list: removes the top lists, scroll bar and list cursor.
/*TARGET 00269ef8*/
void Tz__CmEquip__LeaveList(void) asm("Tz__CmEquip__LeaveList");
void Tz__CmEquip__LeaveList(void) {
    cmtop_leave_list_all();
    if (func_0028be58(camp_menu_scroll_bar)) func_0028be18(camp_menu_scroll_bar);
    if (func_0028acc8(camp_menu_list_sel)) func_0028abe0(camp_menu_list_sel);
}
}  // namespace n00269ef8

// 00269f58 (was src/anon/batch_w43.cpp)
namespace n00269f58 {
s32 cmtop_any_obj_exists(void) asm("cmtop_any_obj_exists");
extern void* camp_menu_scroll_bar asm("camp_menu_scroll_bar");
extern void* camp_menu_list_sel asm("camp_menu_list_sel");
s32 func_0028be58(void*) asm("func_0028be58");
s32 func_0028acc8(void*) asm("func_0028acc8");
// Returns whether any part of the equipment list still exists.
/*TARGET 00269f58*/
s32 Tz__CmEquip__isExistList(void) asm("Tz__CmEquip__isExistList");
s32 Tz__CmEquip__isExistList(void) {
    s32 r = cmtop_any_obj_exists();
    if (r) return r;
    if (camp_menu_scroll_bar) r = func_0028be58(camp_menu_scroll_bar) != 0;
    if (r) return r;
    if (camp_menu_list_sel) r = func_0028acc8(camp_menu_list_sel) != 0;
    return r;
}
}  // namespace n00269f58

// 00269fc0 (was src/anon/batch_wcx.cpp)
namespace n00269fc0 {
struct E6 { s16 a, b, c; };
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
extern E6 cm_equip_type_table[] asm("cm_equip_type_table");
u8* func_00257770(void) asm("func_00257770");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 func_002570a0(s32) asm("func_002570a0");
s32 func_00269508(s32) asm("func_00269508");
// Returns 1 if the equip screen's base sprite is on its loop animation for the current
// mode, else 0.
/*TARGET 00269fc0*/
s32 Tz__CmEquip__isBaseLoop(void) asm("Tz__CmEquip__isBaseLoop");
s32 Tz__CmEquip__isBaseLoop(void)
{
    s32 r = 0;
    u8* o = func_00257770();
    s32 k = func_00287bc0();
    if (o && dk_obj2d_is_registered(o)) {
        s32 v = 228;
        if (k != 2) v = cm_equip_type_table[func_00269508(func_002570a0(2))].c;
        r = ((DkSprite*)o)->anim == v;
    }
    return r;
}
}  // namespace n00269fc0

// 0026a060 (was src/anon/batch_w1582_g.cpp)
namespace n0026a060 {
u8* func_00257770(void) asm("func_00257770");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 func_002570a0(s32) asm("func_002570a0");
s32 func_00269508(s32) asm("func_00269508");
s32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
void func_00138c10(u8*, s32) asm("func_00138c10");
s32 func_0028be58(u32) asm("func_0028be58");
void func_0028bd60(u32) asm("func_0028bd60");
extern E6 cm_equip_type_table[] asm("cm_equip_type_table");
extern E6 D_003737c8[] asm("D_003737c8");
extern u32 camp_menu_scroll_bar asm("camp_menu_scroll_bar");
static inline void set_0026a060(u8* q, s32 v) {
    if (dk_obj2d_is_registered(q) && ((DkSprite*)q)->anim != v) func_00138c10(q, v);
}
// Restarts the looping animation of the two equipment list columns, using the entry
// numbers for the current character page (or fixed defaults in mode 2), and shows the
// scroll bar's loop if it is visible.
/*TARGET 0026a060*/
void Tz__CmEquip__SetLoopList(void) asm("Tz__CmEquip__SetLoopList");
void Tz__CmEquip__SetLoopList(void) {
    u8* p = func_00257770();
    s32 a, b;
    if (func_00287bc0() == 2) {
        a = 0xe4; b = 0x120;
    } else {
        s32 i = func_00269508(func_002570a0(2));
        a = cm_equip_type_table[i].c;
        b = D_003737c8[i].c;
    }
    if (p) set_0026a060(p, a);
    if (p) set_0026a060(p + 0xb350, b);
    if (func_0028be58(camp_menu_scroll_bar)) {
        func_0028bd60(camp_menu_scroll_bar);
    }
}
}  // namespace n0026a060

// 0026a178 (was src/anon/batch_w82.cpp)
namespace n0026a178 {
s32 func_00287bc0(void) asm("func_00287bc0");
extern u32 cm_equip_work asm("cm_equip_work");
u32 func_00257130(void) asm("func_00257130");
u8* func_00281f20(u32) asm("func_00281f20");
u8* YS__ITEM_TABLE__Get(u32) asm("YS__ITEM_TABLE__Get");
// table24_find_by_id
s32 func_00281f18(u32) asm("func_00281f18");
/*TARGET 0026a178*/
// Looks up entry idx of the current table (mode 2 = active slot) and returns its item record.
u8* Tz__CmEquip__GetItemTbl(s32 idx, s32 mode) asm("Tz__CmEquip__GetItemTbl");
// Looks up entry idx of the current table (mode 2 = active slot) and returns its item record.
u8* Tz__CmEquip__GetItemTbl(s32 idx, s32 mode)
{
    u8* tbl;
    s32 ok;
    if (mode < 0) mode = func_00287bc0();
    if (mode == 2) {
        tbl = func_00281f20(func_00257130());
        ok = func_00281f18(func_00257130());
    } else {
        tbl = func_00281f20(cm_equip_work);
        ok = func_00281f18(cm_equip_work);
    }
    if (ok) {
        u16 id = *(u16*)(tbl + idx * 6);
        if (id) return YS__ITEM_TABLE__Get(id);  // table24_find_by_id
    }
    return 0;
}
}  // namespace n0026a178

// 0026a238 (was src/anon/batch_wcx2.cpp)
namespace n0026a238 {
// 0x0025adf0: definition moved into src/anon/unit_002588e8.cpp

void func_00281b30(u32) asm("func_00281b30");
s32 func_00289358(u32) asm("func_00289358");
void Tz__CmEquip__UpdateTopList(void) asm("Tz__CmEquip__UpdateTopList");
void Tz__CmEquip__UpdateEquipList(void) asm("Tz__CmEquip__UpdateEquipList");
void cmequip_mark_cur_item_seen(void) asm("cmequip_mark_cur_item_seen");
void Tz__CmEquip__UpdateHelpMess(void) asm("Tz__CmEquip__UpdateHelpMess");
u32 func_0028b040(u32) asm("func_0028b040");
s32 func_00269508(u32) asm("func_00269508");
u32 func_0028af88(u32) asm("func_0028af88");
s32 Tz__CmTutorial__isDrawType(s32) asm("Tz__CmTutorial__isDrawType");
s32 Tz__CmTop__isEnableSelector(s32) asm("Tz__CmTop__isEnableSelector");
// get_global_bit
void Tz__CmTop__CreatePadHelp(s32, s32, s32) asm("Tz__CmTop__CreatePadHelp");
void func_0028af18(u32, u32) asm("func_0028af18");
// Per-frame draw update of the camp menu Equipment page: refreshes the top list, equip
// list and help text depending on the page state.
/*TARGET 0026a238*/
void Tz__CmEquip__DrawUpdate(u32 p, s32 k) asm("Tz__CmEquip__DrawUpdate");
void Tz__CmEquip__DrawUpdate(u32 p, s32 k)
{
    func_00281b30(p);
    if (func_00289358(p)) {
        if (k == 2) {
            Tz__CmEquip__UpdateTopList();
        } else if ((u32)(k - 5) < 5) {
            Tz__CmEquip__UpdateEquipList();
            cmequip_mark_cur_item_seen();
        }
    } else if ((u32)(k - 5) < 5) {
        cmequip_mark_cur_item_seen();
    }
    Tz__CmEquip__UpdateHelpMess();
    if (k != 2) return;
    s32 st = func_00269508(func_0028b040(p));
    u32 f = func_0028af88(p);
    if (st == 4) f |= 0x200;
    else f &= ~0x200;
    s32 snd = -1;
    if ((st == 4 && Tz__CmTutorial__isDrawType(0)) || (st == 1 && Tz__CmTutorial__isDrawType(3))) {
        f |= 0x400;
        snd = 0xcbdd;
    } else {
        f &= ~0x400;
    }
    if (Tz__CmTop__isEnableSelector(1)) Tz__CmTop__CreatePadHelp(0xb619, 0xb61a, snd);  // get_global_bit
    else if (snd >= 0) Tz__CmTop__CreatePadHelp(snd, -1, -1);
    func_0028af18(p, f);
}
}  // namespace n0026a238

// 0026a3b8 (was src/anon/batch_w108.cpp)
namespace n0026a3b8 {
extern u32 camp_menu_lay_unit_seq asm("camp_menu_lay_unit_seq");
extern u32 camp_menu_lay_unit_image asm("camp_menu_lay_unit_image");
extern u32 camp_menu_lay asm("camp_menu_lay");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern s16 D_003737e8[] asm("D_003737e8");
u8* func_00257770(void) asm("func_00257770");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 Tz__MenuCursor__isExist(void*) asm("Tz__MenuCursor__isExist");
void func_00139510(void*) asm("func_00139510");
void func_00256c40(void) asm("func_00256c40");
s32 func_002570a0(s32) asm("func_002570a0");
s32 func_00269508(s32) asm("func_00269508");
void func_0028d8c0(u8*, s32, u32, u32, u32, s32, s32, s32) asm("func_0028d8c0");
void func_0028dcc0(u8*, u8*) asm("func_0028dcc0");
u8* func_0028d0e0(void*) asm("func_0028d0e0");
void func_00138c78(u32, s32*, s32*) asm("func_00138c78");
void func_00138c68(u8*, s32, s32) asm("func_00138c68");
s32 func_0028b040(u32) asm("func_0028b040");
void func_00256bb0(u8*) asm("func_00256bb0");
// Updates the active look of the top list on the camp menu Equip page: highlights the
// selected slot and moves the cursor to `target` (`follow` makes it follow).
/*TARGET 0026a3b8*/
void Tz__CmEquip__UpdateTopSelActive(void* target, u8 follow) asm("Tz__CmEquip__UpdateTopSelActive");
void Tz__CmEquip__UpdateTopSelActive(void* target, u8 follow)
{
    u8* work = func_00257770();
    u8* obj = work + 816;
    s32 active = dk_obj2d_is_registered(obj);
    s32 mode = func_00287bc0();
    s32 kind;
    s32 x;
    s32 y;

    if (Tz__MenuCursor__isExist(target)) {
        if (!active) {
            s32 id = 249;
            s32 n = tz_menu_priority + 2;
            if (mode != 2) {
                kind = func_00269508(func_002570a0(2));
                id = D_003737e8[kind + 5];
            }
            func_0028d8c0(obj, n, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, id, -1, 0);
            func_0028dcc0(obj, work);
            func_00138c78(((DkSprite*)func_0028d0e0(target))->parent, &x, &y);
            func_00138c68(obj, x, y);
        }
        if (follow) {
            func_00138c78(((DkSprite*)func_0028d0e0(target))->parent, &x, &y);
            func_00138c68(obj, x, y);
        }
        if (dk_obj2d_is_registered(work + 2504) && !follow) return;
        if (mode == 2) {
            kind = func_00269508(func_0028b040(camp_menu_list_sel));
        } else {
            kind = func_00269508(func_002570a0(2));
        }
        if (mode == 2 && kind == 4) {
            func_00256bb0(func_0028d0e0(target));
            return;
        }
    } else {
        if (active) {
            func_00139510(obj);
            return;
        }
    }
    if ((u32)(mode - 5) < 2) return;
    func_00256c40();
}
}  // namespace n0026a3b8

// 0026a5a0 (was whole asm src/anon/batch_w3912.s)
// The two list/menu globals are read through inline accessors returning a reference: the BLOCK notes of the
// inlined body sit between each `high` and its load, which gives the loop-2 highs a loop.c lifetime of 2 so they
// are hoisted, spilled and rematerialised (retail's lui s0/t5/t6).
namespace n0026a5a0 {
struct P { u8 pad[408]; s32 f408; };
struct E1 { u8 pad[408]; s32 f408; u8 pad2[24]; };
struct E2 { u8 pad[408]; };
struct B { u8 pad[3376]; E1 a[64]; };
struct R1 { u16 h0; u16 h2; };
struct R2 { u8 pad[8]; u16 h8; };
extern s32 cm_equip_work asm("cm_equip_work");
extern s32 camp_menu_list_sel asm("camp_menu_list_sel");
extern s32 camp_menu_scroll_bar asm("camp_menu_scroll_bar");
extern s32 D_0035ef6c asm("D_0035ef6c");
extern s16 D_00373800[] asm("D_00373800");
extern s32 D_00373730 asm("D_00373730");
extern s32 D_00373734 asm("D_00373734");
s32 func_00281f18(s32) asm("func_00281f18");
B* func_00257770(void) asm("func_00257770");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 func_0028b038(s32) asm("func_0028b038");
void Tz__ScrollBar__SetPos(s32, s32) asm("Tz__ScrollBar__SetPos");
s32 func_002892f8(s32) asm("func_002892f8");
P* func_002891b8(s32, s32) asm("func_002891b8");
void func_00138c10(void*, s32) asm("func_00138c10");
void Tz__ItemInfo__MakeMsgTbl(s32, s32, s32) asm("Tz__ItemInfo__MakeMsgTbl");
s32 func_002570a0(s32) asm("func_002570a0");
s32 func_00269508(s32) asm("func_00269508");
s32 func_00282d68(void) asm("func_00282d68");
s32 YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
s32 func_00281f30(s32) asm("func_00281f30");
s32 func_00282d58(s32) asm("func_00282d58");
u16* Tz__CmEquip__GetItemTbl(s32, s32) asm("Tz__CmEquip__GetItemTbl");
R1* YS__ITEM_TABLE__get_param(u16*) asm("YS__ITEM_TABLE__get_param");
R2* YS__ITEM_TABLE__Get(u16) asm("YS__ITEM_TABLE__Get");
s32 Tz__CmNewFlg__isItemNew(u16) asm("Tz__CmNewFlg__isItemNew");
s32 Tz__CmNewFlg__isItemHist(u16) asm("Tz__CmNewFlg__isItemHist");
void Tz__CmEquip__UpdateEquipList(void) asm("Tz__CmEquip__UpdateEquipList");
static inline s32& Lst() { return camp_menu_list_sel; }
static inline s32& Mnu() { return cm_equip_work; }
// Refreshes the list of items that can be equipped in the chosen slot: names,
// counts and the scroll bar.
void Tz__CmEquip__UpdateEquipList(void) {
    s32 adj;
    s32 st;
    s32 i;
    s32 sel;
    s32 k;
    s32 h;
    s32 base;
    s32 c0;
    s32 fl;
    s32 f;
    s32 s;
    s32 n;
    s32 v;
    s32 j;
    s32 cnt;
    B* b;
    c0 = func_00281f18(Mnu());
    b = func_00257770();
    dk_obj2d_is_registered(b);
    st = func_00287bc0();
    sel = func_0028b038(Lst());
    Tz__ScrollBar__SetPos(camp_menu_scroll_bar, sel);
    v = func_002892f8(Lst());
    n = v;
    for (i = 0; i < n; i++) {
        func_002891b8(Lst(), i)->f408 = 0;
        E1* e = &b->a[i];
        if (dk_obj2d_is_registered(e)) {
            func_00138c10(e, D_0035ef6c);
            e->f408 = 0;
        }
        func_00138c10(&((E2*)((u8*)b + 0x87d0))[i], D_0035ef6c);
    }
    s = sel;
    v = func_00281f18(Mnu());
    f = (st == 5 || st == 6);
    if (v >= 9) v = 8;
    if (!f) s = sel - (sel > 0);
    Tz__ItemInfo__MakeMsgTbl(Mnu(), s, v);
    if (f) h = D_00373800[func_00269508(func_002570a0(2))];
    else h = -1;
    if ((st == 5 || st == 6) && c0 == 0) {
        P* p = func_002891b8(Lst(), 0);
        p->f408 = YS__MESSAGE__Get(func_00282d68());
        return;
    }
    i = sel;
    cnt = 0;
    k = 0;
    base = func_00281f30(Mnu());
    adj = !(st == 5 || st == 6);
    n = adj + c0;
    for (; i < n; i++) {
        fl = (st == 5 || st == 6);
        if (k >= 8) break;
        j = i;
        if (!fl) {
            if (i == 0) {
                k++;
                func_002891b8(Lst(), 0)->f408 = func_00282d58(Mnu());
                continue;
            }
            j = i - 1;
        }
        func_002891b8(Lst(), k)->f408 = base + cnt * 80 + 16;
        cnt++;
        if ((st == 5 || st == 6)) {
            u16 x = YS__ITEM_TABLE__get_param(Tz__CmEquip__GetItemTbl(j, -1))->h2;
            if (x) {
                s = YS__ITEM_TABLE__Get(x)->h8;
                E1* e = &b->a[k];
                func_00138c10(e, h);
                e->f408 = YS__MESSAGE__Get(s);
            }
        }
        if (Tz__CmNewFlg__isItemNew(*Tz__CmEquip__GetItemTbl(j, -1))) {
            s = Tz__CmNewFlg__isItemHist(*Tz__CmEquip__GetItemTbl(j, -1)) ? D_00373734 : D_00373730;
            func_00138c10(&((E2*)((u8*)b + 0x87d0))[k], s);
        }
        k++;
    }
}
}  // namespace n0026a5a0
