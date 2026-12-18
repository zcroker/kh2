/*
 * System overview: the camp menu's Customize page.
 * What it does in the game: shows the list of party members and their customize options (probably
 * the ally battle style and item use settings; items show an AI level), changes a member's
 * settings and the MP or Drive related options, and updates the help text.
 * Main class: Tz::CmCustom (UpdateTopList, UpdateCustomList, UpdateIndiCustomList,
 * UpdateItemList, CurPos2CustomType, ChangeCustomInfo, ChageMpDrive, DrawItemAILv, GetFriendInfo,
 * UpdateTopSelActive, UpdateHelpMess, DrawUpdate, SetLoopList, FadeOutAll); Init/Exit are in
 * unit_0026c450.cpp.
 * Connections: Tz::Select, Tz::ScrollBar and the other camp menu parts; the save data for ally
 * settings (src/common/saveram.cpp).
 */
// Linked unit 0x00271b78-0x00274460 (one namespace per old matched source; class methods in their own namespace).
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
#include "unit_00265580_structs.hpp"  // TzCmStatMenu (list buffer), DkSpriteMessage, DkSprite

// Item table entry (from func_00273140 / YS__ITEM_TABLE__Get).
struct CmItemEntry {
    u8 pad_0[4];
    u16 field_4;   // 0x4 passed to func_001a6598
    u8 pad_6[4];
    u16 field_a;   // 0xa
};
typedef char check_CmItemEntry_4[(offsetof(CmItemEntry, field_4) == 0x4) ? 1 : -1];
typedef char check_CmItemEntry_a[(offsetof(CmItemEntry, field_a) == 0xa) ? 1 : -1];
// Object returned by func_00281180 (see also H818 / Y below): pointer to the friend data at 0x244.
struct CmFriendHolder {
    u8 pad_0[0x244];
    u8* save;      // 0x244
};
typedef char check_CmFriendHolder_save[(offsetof(CmFriendHolder, save) == 0x244) ? 1 : -1];

// 00271b78 (was whole asm in src/anon/batch_w3931.s)
namespace n00271b78 {
struct Ent8 { u8 pad[8]; s16 h; };
void dk_obj2d_is_registered(u8*) asm("_Z22dk_obj2d_is_registeredjjjj");
s32 func_002891e8(s32) asm("func_002891e8");
void func_00271b58(s32) asm("_Z13func_00271b58jjjj");
void cmcustom_get_type_table(s32, s8**, s32*) asm("cmcustom_get_type_table");
s32 func_00257140(s32) asm("_ZN2Tz5CmTop18GetFontColorSeqNumEi");
s32 Tz__CmTop__GetItemFontColor(s32, s32, s32) asm("Tz__CmTop__GetItemFontColor");
s32 cmcustom_index_to_type(s32) asm("cmcustom_index_to_type");
void setNum(u8*, s32) asm("_ZN2dk6Sprite6setNumEi");
u8* GetListBuffer() asm("_ZN2Tz5CmTop13GetListBufferEv");
extern s32 D_0035ef6c asm("D_0035ef6c");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern u8* cm_custom_work asm("cm_custom_work");
extern s8* D_01e21ed4 asm("D_01e21ed4");
extern const s16 D_00373990[] asm("D_00373990");
/*TARGET 00271b78*/
void Tz__CmCustom__UpdateTopList(void) asm("Tz__CmCustom__UpdateTopList");
// Font colour of list entry idx in group i (kind 3 has the default colour).
static inline s32 EntryColor(s32 i, s32 idx) {
    if (D_01e21ed4[i] != 3) return func_00257140(Tz__CmTop__GetItemFontColor(((Ent8*)(cm_custom_work + idx * 8))->h, 1, D_01e21ed4[i] == 1));
    return func_00257140(0);
}
static inline s8*& Kinds() { return D_01e21ed4; }
// Menu sprite list setup: 72 sprites of 436 bytes at +0xd30 (three banks of 24), 32-byte entries at +0xae10,
// 4-byte entries at +0xb110. Each group starts on an even slot.
void Tz__CmCustom__UpdateTopList(void) {
    s32 vals[8];
    s32 cnt;
    s32 i, flag, n, tex, base, idx;
    u8* m = GetListBuffer();
    dk_obj2d_is_registered(m);
    flag = func_002891e8(camp_menu_list_sel);
    func_00271b58(flag);
    cmcustom_get_type_table(flag, &D_01e21ed4, &cnt);
    s32 col = func_00257140(0);
    for (i = 0; i < 18; i++) {
        u8* p = m + i * 436;
        setNum(p + 13840, D_0035ef6c);
        setNum(p + 24304, col);
        ((TzCmStatMenu*)m)->list_b[i].text = 0;
        ((TzCmStatMenu*)m)->icon[i].text = 0;
    }
    for (i = 0; i < cnt; i++) vals[i] = cmcustom_index_to_type(D_01e21ed4[i]);
    idx = 0;
    base = 0;
    for (i = 0; i < cnt; i++) {
        n = vals[i];
        tex = D_00373990[Kinds()[i]];
        for (s32 j = 0; j < n; j++) {
            s32 no = base + j + 24;
            setNum(m + no * 436 + 3376, tex);
            u8* e32b = m + 0xae10; u8* e4b = m + 0xb110;
            u8* e32p = e32b + idx * 32; u8* e4p = e4b + idx * 4;
            u8* sp = m + (base + j) * 436;
            col = EntryColor(i, idx);
            setNum(sp + 24304, col);
            // sp is row (base + j) of the list buffer; indexing [base + j] from m changes the code
            ((TzCmStatMenu*)sp)->list_b[0].text = (u32)e32p;
            if (flag && D_01e21ed4[i] != 3) ((TzCmStatMenu*)sp)->icon[0].text = (u32)e4p;
            idx++;
        }
        base += n;
        base += n & 1;
    }
}
}

// 00271e08 (was src/anon/batch_w40.cpp)
namespace n00271e08 {
u32 func_00257770(void) asm("func_00257770");
s32 func_00287bc0(void) asm("func_00287bc0");
void func_0028dac8(u32, u32) asm("func_0028dac8");
s32 func_0028acc8(u32) asm("func_0028acc8");
s32 func_0028acb8(u32) asm("func_0028acb8");
void func_0028aa40(u32) asm("func_0028aa40");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
// When the menu mode is 25, fades out the Customize top list and, if the cursor is active and not
// locked, calls func_0028aa40 on it (probably hides it).
/*TARGET 00271e08*/
void cmcustom_fade_out_top_list(void) asm("cmcustom_fade_out_top_list");
void cmcustom_fade_out_top_list(void) {
    u32 s = func_00257770();
    if (func_00287bc0() == 25) {
        func_0028dac8(s, 142);
        if (func_0028acc8(camp_menu_list_sel) && !func_0028acb8(camp_menu_list_sel)) func_0028aa40(camp_menu_list_sel);
    }
}
}  // namespace n00271e08

// 00271e80 (was src/anon/auto200_999.cpp)
namespace n00271e80 {
void cmtop_leave_list_all(void) asm("_Z20cmtop_leave_list_allv");
void func_0028abe0(u32) asm("_Z13func_0028abe0j");
u32 func_0028acc8(u32) asm("_Z13func_0028acc8j");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
// Leaves the pause top lists and removes the camp list cursor when it is active.
/*TARGET 00271e80*/
void cmcustom_leave_top_list() asm("_Z23cmcustom_leave_top_listv");
void cmcustom_leave_top_list() {
    cmtop_leave_list_all();
    if (func_0028acc8(camp_menu_list_sel) != 0) {
        func_0028abe0(camp_menu_list_sel);
    }
}
}  // namespace n00271e80

// 00271ec8 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n00271ec8 {
u32 cmtop_any_obj_exists(u32, u32, u32, u32) asm("_Z20cmtop_any_obj_existsjjjj");
/*TARGET 00271ec8*/
/*NOSYM*/
u32 cmcustom_any_obj_exists(u32 a0, u32 a1, u32 a2, u32 a3);
// 0x0026aaf8: definition moved into src/anon/unit_0026a900.cpp

u32 cmcustom_any_obj_exists(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    u32 (*fp_call4_00257780)(u32, u32, u32, u32) = cmtop_any_obj_exists;
    r2 = fp_call4_00257780(r4, r5, r6, r7);
    return r2;
}
}  // namespace n00271ec8

// 00271ee8 (was src/anon/batch_w3816.cpp)
namespace n00271ee8 {
struct Ent8 { u8 pad[8]; s16 h; };
u8* func_00257770(void) asm("func_00257770");
void dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
s32 func_0028b038(s32) asm("func_0028b038");
void Tz__ScrollBar__SetPos(s32, s32) asm("Tz__ScrollBar__SetPos");
s32 func_00257070(s32) asm("func_00257070");
void cmcustom_get_type_table(s32, s8**, s32*) asm("cmcustom_get_type_table");
s32 func_00257140(s32) asm("func_00257140");
s32 func_002892f8(s32) asm("func_002892f8");
u8* func_002891b8(s32, s32) asm("func_002891b8");
void func_0028b040(s32) asm("func_0028b040");
s32 Tz__CmTop__GetItemFontColor(s32, s32, s32) asm("Tz__CmTop__GetItemFontColor");
void func_00138c10(u8*, s32) asm("func_00138c10");
s32 cmcustom_index_to_type(s32) asm("cmcustom_index_to_type");
s32 YS__MESSAGE__Get(u32) asm("YS__MESSAGE__Get");
s32 Tz__CmNewFlg__isMagicNew(s32) asm("Tz__CmNewFlg__isMagicNew");
s32 Tz__CmNewFlg__isMagicHist(s32) asm("Tz__CmNewFlg__isMagicHist");
extern s32 D_0035ef6c asm("D_0035ef6c");
extern s32 camp_menu_list_sel asm("camp_menu_list_sel");
extern s32 camp_menu_scroll_bar asm("camp_menu_scroll_bar");
extern u8* cm_custom_work asm("cm_custom_work");
extern s8* D_01e21ed8 asm("D_01e21ed8");
extern s32 D_003739ec asm("D_003739ec");
extern s32 D_003739f0 asm("D_003739f0");
extern s16 D_003739f8[] asm("D_003739f8");
extern s16 D_00373a08[] asm("D_00373a08");
extern u16 D_00373a18[] asm("D_00373a18");
extern u16 D_00373a28[] asm("D_00373a28");
/*TARGET 00271ee8*/
// Sets up the 9 sprite rows and fills them from the current list.
void Tz__CmCustom__UpdateCustomList(void) asm("Tz__CmCustom__UpdateCustomList");
// Sets up the 9 sprite rows and fills them from the current list.
void Tz__CmCustom__UpdateCustomList(void) {
    s32 vals[8];
    s32 cnt;
    s32 v;
    s32 lbl;
    s32 i;
    u8* b = func_00257770();
    dk_obj2d_is_registered(b);
    s32 nEnt = func_0028b038(camp_menu_list_sel);
    Tz__ScrollBar__SetPos(camp_menu_scroll_bar, nEnt);
    cmcustom_get_type_table(func_00257070(25), &D_01e21ed8, &cnt);
    v = func_00257140(0);
    for (i = 0; i < func_002892f8(camp_menu_list_sel); i++)
        func_00138c10(func_002891b8(camp_menu_list_sel, i), D_0035ef6c);
    for (i = 0; i < 9; i++) {
        s32 id = v;
        func_00138c10(b + i * 436 + 24304, id);
        ((TzCmStatMenu*)b)->list_b[i].text = 0;
        func_00138c10(b + i * 436 + 3376, D_0035ef6c);
        ((TzCmStatMenu*)b)->icon[i].text = 0;
        func_00138c10(b + i * 408 + 0x87d0, D_0035ef6c);
    }
    func_0028b040(camp_menu_list_sel);
    for (i = 0; i < cnt; i++) vals[i] = cmcustom_index_to_type(D_01e21ed8[i]);
    s32 lim = ((s8*)cm_custom_work)[4];
    if (func_00257070(25)) lim++;
    if (lim >= 10) lim = 9;
    s32 idx = 0;
    s32 k = 0;
    for (i = 0; i < cnt && k < lim; i++) {
        for (s32 j = 0; j < vals[i] && k < lim; j++, idx++) {
            if (idx < nEnt) continue;
            if (j == 0 || D_01e21ed8[i] == 0) {
                u8* e = b + k * 436 + 3376;
                v = D_00373a08[D_01e21ed8[i]];
                func_00138c10(e, v);
                s8 t = D_01e21ed8[i];
                // lbl is reused for the colour id below (an a1 argument), so it is allocated to a1
                lbl = D_00373a18[t];
                if (!t) lbl = D_00373a28[idx];
                ((DkSpriteMessage*)e)->text = YS__MESSAGE__Get(lbl);
            }
            v = D_003739f8[D_01e21ed8[i]];
            func_00138c10(func_002891b8(camp_menu_list_sel, k), v);
            s8 type = D_01e21ed8[i];
            s32 r;
            if (type != 3) r = func_00257140(Tz__CmTop__GetItemFontColor(((Ent8*)(cm_custom_work + idx * 8))->h, 1, type == 1)); else r = func_00257140(0);
            u8* f = b + k * 436 + 24304;
            func_00138c10(f, r);
            ((DkSpriteMessage*)f)->text = (u32)((TzCmStatMenu*)b)->text_ae10[idx];
            if (Tz__CmNewFlg__isMagicNew(((Ent8*)(cm_custom_work + idx * 8))->h))
            {
                lbl = Tz__CmNewFlg__isMagicHist(((Ent8*)(cm_custom_work + idx * 8))->h) ? D_003739f0 : D_003739ec;
                func_00138c10(b + k * 408 + 0x87d0, lbl);
            }
            k++;
        }
    }
}
}  // namespace n00271ee8

// 00272340 (was src/anon/batch_w67.cpp)
namespace n00272340 {
void* func_00257770(void) asm("func_00257770");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 func_002570a0(s32) asm("func_002570a0");
s32 Tz__CmCustom__CurPos2CustomType(s32) asm("Tz__CmCustom__CurPos2CustomType");
void func_0028dac8(void*, s32) asm("func_0028dac8");
s32 func_0028be58(u32) asm("func_0028be58");
void func_0028bdb8(u32) asm("func_0028bdb8");
struct Entry373 { s16 a; s16 b; s16 c; };
extern Entry373 cm_custom_type_table[] asm("cm_custom_type_table");
extern u32 camp_menu_scroll_bar asm("camp_menu_scroll_bar");
/*TARGET 00272340*/
// 00272340
void Tz__CmCustom__FadeOutAll(void) asm("Tz__CmCustom__FadeOutAll");
// 00272340
void Tz__CmCustom__FadeOutAll(void)
{
    void* s = func_00257770();
    u32 m = func_00287bc0() - 26;
    if (m < 8) {
        s32 v;
        if (m < 2) v = 229;
        else v = cm_custom_type_table[Tz__CmCustom__CurPos2CustomType(func_002570a0(26))].b;
        func_0028dac8(s, v);
        if (func_0028be58(camp_menu_scroll_bar)) func_0028bdb8(camp_menu_scroll_bar);
    }
}
}  // namespace n00272340

// 002723e0 (was src/anon/auto200_999.cpp)
namespace n002723e0 {
void func_0028be18(u32) asm("_Z13func_0028be18j");
u32 func_0028be58(u32) asm("_Z13func_0028be58j");
extern u32 camp_menu_scroll_bar asm("camp_menu_scroll_bar");
void cmcustom_leave_top_list() asm("_Z23cmcustom_leave_top_listv");
// Leaves the Customize top list and removes the scroll bar when it is registered.
/*TARGET 002723e0*/
void cmcustom_leave_list_all() asm("_Z23cmcustom_leave_list_allv");
void cmcustom_leave_list_all() {
    cmcustom_leave_top_list();
    if (func_0028be58(camp_menu_scroll_bar) != 0) {
        func_0028be18(camp_menu_scroll_bar);
    }
}
}  // namespace n002723e0

// 00272428 (was src/anon/tiny_auto80_queue.cpp)
namespace n00272428 {
extern u32 camp_menu_scroll_bar asm("camp_menu_scroll_bar");
u32 cmcustom_any_obj_exists(...) asm("cmcustom_any_obj_exists");
u32 func_0028be58(...) asm("func_0028be58");
// Customize menu: returns true while any menu object or the scroll bar is still busy.
/*TARGET 00272428*/
/*NOSYM*/ u32 cmcustom_any_obj_or_scroll_busy();
u32 cmcustom_any_obj_or_scroll_busy() {
    u32 result = cmcustom_any_obj_exists();
    if (result == 0u) {
        u32 a0 = *(u32*)(u32)&camp_menu_scroll_bar;
        if (a0 != 0u) {
            result = (u32)(0u < func_0028be58(a0));
        }
    }
    return result;
}
}  // namespace n00272428

// 00272468 (was src/anon/batch_w91.cpp)
namespace n00272468 {
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
// --- 0024a270
s32 func_00287bc0(void) asm("func_00287bc0");
// 0x00262588: definition moved into src/anon/unit_0025f6b8.cpp

// --- 00272468
u8* cmtop_list_buffer2(void) asm("_ZN2Tz5CmTop13GetListBufferEv");
u32 cmtop_select_pos(s32) asm("_ZN2Tz5CmTop12GetSelectPosEi");
s32 Tz__CmCustom__CurPos2CustomType(u32) asm("Tz__CmCustom__CurPos2CustomType");
struct T6 { u16 a, b; s16 c; };
extern T6 cm_custom_type_table[] asm("cm_custom_type_table");
void func_00138c10(u8*, s32) asm("func_00138c10");
u32 func_0028be58(u32) asm("func_0028be58");
void func_0028bd60(u32) asm("func_0028bd60");
extern u32 camp_menu_scroll_bar asm("camp_menu_scroll_bar");
// Sets up the looping list of the customize screen for the current list kind.
/*TARGET 00272468*/
void Tz__CmCustom__SetLoopList(void) asm("Tz__CmCustom__SetLoopList");
void Tz__CmCustom__SetLoopList(void) {
    s32 v = 228;
    s32 m = func_00287bc0();
    u8* b = cmtop_list_buffer2();
    if (!(m == 26 || m == 27)) v = cm_custom_type_table[Tz__CmCustom__CurPos2CustomType(cmtop_select_pos(26))].c;
    if (b && dk_obj2d_is_registered(b) && ((DkSprite*)b)->anim != v) func_00138c10(b, v);
    if (func_0028be58(camp_menu_scroll_bar)) func_0028bd60(camp_menu_scroll_bar);
}
}  // namespace n00272468

// 00272538 (was src/anon/batch_w68.cpp)
namespace n00272538 {
/* ---- 00272538 ---- */
struct E13 { s16 a, b, v; };
extern E13 cm_custom_type_table[] asm("cm_custom_type_table");
u8* func_00257770(void) asm("func_00257770");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
u32 func_002570a0(s32) asm("func_002570a0");
s32 Tz__CmCustom__CurPos2CustomType(u32) asm("Tz__CmCustom__CurPos2CustomType");
// Returns 1 when the customize menu sprite shows the animation expected for the current
// mode.
/*TARGET 00272538*/
s32 cmcustom_sel_anim_matches(void) asm("cmcustom_sel_anim_matches");
s32 cmcustom_sel_anim_matches(void) {
    s32 r = 0;
    u8* p = (u8*)func_00257770();
    s32 id = func_00287bc0();
    if (p && dk_obj2d_is_registered(p)) {
        s32 v = 228;
        if (id != 26 && id != 27) v = cm_custom_type_table[Tz__CmCustom__CurPos2CustomType(func_002570a0(26))].v;
        r = ((DkSprite*)p)->anim == v;
    }
    return r;
}
}  // namespace n00272538

// 002725d8 (was src/anon/batch_w1602.cpp)
namespace n002725d8 {
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern u32 camp_menu_scroll_bar asm("camp_menu_scroll_bar");
u8* func_00257770(void) asm("func_00257770");
s32 func_0028b038(u32) asm("func_0028b038");
void Tz__ScrollBar__SetPos(u32, s32) asm("Tz__ScrollBar__SetPos");
s32 func_00257140(s32) asm("func_00257140");
s32 func_002892f8(u32) asm("func_002892f8");
s32 func_002570a0(s32) asm("func_002570a0");
u32 Tz__CmCustom__CurPos2CustomType(s32) asm("Tz__CmCustom__CurPos2CustomType");
void func_00138c10(u8*, s32) asm("func_00138c10");
void cmcustom_redraw_item_list(void) asm("cmcustom_redraw_item_list");
void cmcustom_fill_indi_fixed(void) asm("cmcustom_fill_indi_fixed");
void Tz__CmCustom__UpdateItemList(void) asm("Tz__CmCustom__UpdateItemList");
void cmcustom_fill_indi_friend3(void) asm("cmcustom_fill_indi_friend3");
void cmcustom_fill_indi_friend4(void) asm("cmcustom_fill_indi_friend4");
// Customize page: updates the per-member customize list (scroll bar, clears all rows)
// and fills it by the current customize type.
/*TARGET 002725d8*/
void Tz__CmCustom__UpdateIndiCustomList(void) asm("Tz__CmCustom__UpdateIndiCustomList");
void Tz__CmCustom__UpdateIndiCustomList(void) {
    s32 i = 0;
    u8* p = func_00257770() + 24740;
    Tz__ScrollBar__SetPos(camp_menu_scroll_bar, func_0028b038(camp_menu_list_sel));
    s32 s = func_00257140(0);
    func_002892f8(camp_menu_list_sel);
    for (; i < func_002892f8(camp_menu_list_sel); i++) {
        func_00138c10(p, s);
        ((DkSpriteMessage*)p)->text = 0;
        p += 436;
    }
    switch (Tz__CmCustom__CurPos2CustomType(func_002570a0(26))) {
    case 0: cmcustom_redraw_item_list(); break;
    case 1: cmcustom_fill_indi_fixed(); break;
    case 2: Tz__CmCustom__UpdateItemList(); break;
    case 3: cmcustom_fill_indi_friend3(); break;
    case 4: cmcustom_fill_indi_friend4(); break;
    }
}
}  // namespace n002725d8

// 00272758 (was src/anon/batch_w2389.cpp)
namespace n00272758 {
struct Ent272 { u8 pad[408]; void* data; u8 pad2[24]; };
struct Base272 { u8 pad[24740]; Ent272 e[16]; };
struct Item272 { u16 id; u8 pad[4]; };
extern s32 D_0035f014 asm("D_0035f014");
extern s32 camp_menu_list_sel asm("camp_menu_list_sel");
Base272* func_00257770(void) asm("func_00257770");
s32 func_0028b038(s32) asm("func_0028b038");
s32 func_00281f18(s32) asm("func_00281f18");
s32 func_00257140(s32) asm("func_00257140");
void func_00138c10(Ent272*, s32) asm("func_00138c10");
void* func_00282d58(s32) asm("func_00282d58");
u8* func_00281f30(s32) asm("func_00281f30");
Item272* func_00281f20(s32) asm("func_00281f20");
s32 Tz__CmTop__GetItemFontColor(s32, s32, s32) asm("Tz__CmTop__GetItemFontColor");
// Redraws the item list of the camp menu Customize page with each item's name and font
// colour.
/*TARGET 00272758*/
void cmcustom_redraw_item_list(void) asm("cmcustom_redraw_item_list");
void cmcustom_redraw_item_list(void) {
    s32 k = 0;
    Base272* b = func_00257770();
    s32 skip = func_0028b038(camp_menu_list_sel);
    s32 n = func_00281f18(D_0035f014);
    s32 max, i;
    u8* d;
    if (skip == 0) {
        Ent272* e = &b->e[0];
        k = 1;
        func_00138c10(e, func_00257140(0));
        n++;
        e->data = func_00282d58(D_0035f014);
    } else {
        skip--;
    }
    max = n < 9 ? n : 8;
    d = func_00281f30(D_0035f014);
    for (i = 0; i < n && k < max; i++) {
        if (i >= skip) {
            Item272* l = func_00281f20(D_0035f014);
            Ent272* e = &b->e[k];
            func_00138c10(e, func_00257140(Tz__CmTop__GetItemFontColor(l[i].id, 1, 0)));
            e->data = d + i * 80 + 16;
            k++;
        }
    }
}
}  // namespace n00272758

// 002728c8 (was src/anon/batch_owner1022b.cpp)
namespace n002728c8 {
u8* func_00257770() asm("func_00257770");
s32 func_00257140(s32) asm("func_00257140");
void func_00138c10(u8*, s32) asm("func_00138c10");
s32 YS__MESSAGE__Get(u16) asm("YS__MESSAGE__Get");
extern u16 cm_custom_indi_msg_ids[] asm("cm_custom_indi_msg_ids");
// Customize menu: fills the two fixed indicator sprites with their sequence and message
// text.
/*TARGET 002728c8*/
void cmcustom_fill_indi_fixed() asm("cmcustom_fill_indi_fixed");
void cmcustom_fill_indi_fixed()
{
    u8* p = func_00257770() + 24740;
    u16* id = cm_custom_indi_msg_ids;
    for (s32 i = 0; i < 2; i++) {
        func_00138c10(p, func_00257140(0));
        ((DkSpriteMessage*)p)->text = YS__MESSAGE__Get(*id++);
        p += 436;
    }
}
}  // namespace n002728c8

// 00272938 (was src/anon/batch_w84.cpp)
namespace n00272938 {
// lookup_by_index_align
void func_00138c10(void*, s32) asm("func_00138c10");
u8* func_00257770(void) asm("func_00257770");
u32 func_00257140(s32) asm("func_00257140");
u32 YS__MESSAGE__Get(u16) asm("YS__MESSAGE__Get");
s32 func_00257070(s32) asm("func_00257070");
extern u16 cm_custom_item_list_msg_ids[] asm("cm_custom_item_list_msg_ids");
// Customize page: fills the two item rows (and two more for the second list when a
// member is selected) with their fixed messages.
/*TARGET 00272938*/
void Tz__CmCustom__UpdateItemList(void) asm("Tz__CmCustom__UpdateItemList");
void Tz__CmCustom__UpdateItemList(void) {
    s32 i;
    u16* t;
    u8* s;
    u8* b = func_00257770();
    s = b + 24740;
    for (i = 0; i < 2; i++) {
        func_00138c10(s, func_00257140(0));
        ((DkSpriteMessage*)s)->text = YS__MESSAGE__Get(cm_custom_item_list_msg_ids[i]);
        s += 436;
    }
    if (func_00257070(25)) {
        s = b + 25612;
        for (i = 0; i < 2; i++) {
            func_00138c10(s, func_00257140(0));
            ((DkSpriteMessage*)s)->text = YS__MESSAGE__Get(cm_custom_item_list_msg_ids[i]);
            s += 436;
        }
    }
}
}  // namespace n00272938

// 00272a00 (was src/anon/batch_w39.cpp)
namespace n00272a00 {
// table_word_indexed_by_3
void func_00138c10(u8*, u32) asm("func_00138c10");
// 0x00267320: definition moved into src/anon/unit_00265580.cpp

// --- 00272a00
u8* func_00257770(void) asm("func_00257770");
u32 func_00257140(int) asm("func_00257140");
u16* Tz__CmCustom__GetFriendInfo(int, int) asm("Tz__CmCustom__GetFriendInfo");
// state_dispatch_2_3
u32 YS__MESSAGE__Get(u16) asm("YS__MESSAGE__Get");
// Fills the six friend entries of the Customize page with their names.
/*TARGET 00272a00*/
void cmcustom_fill_indi_friend3(void) asm("cmcustom_fill_indi_friend3");
void cmcustom_fill_indi_friend3(void) {
    u8* p = func_00257770() + 24740;
    for (int i = 0; i < 6; i++, p += 436) {
        func_00138c10(p, func_00257140(0));
        ((DkSpriteMessage*)p)->text = YS__MESSAGE__Get(*Tz__CmCustom__GetFriendInfo(3, i));
    }
}
}  // namespace n00272a00

// 00272a70 (was src/anon/batch_w40.cpp)
namespace n00272a70 {
u32 func_00257770(void) asm("func_00257770");
u32 func_00257140(u32) asm("func_00257140");
void func_00138c10(u8*, u32) asm("func_00138c10");
u16* Tz__CmCustom__GetFriendInfo(u32, s32) asm("Tz__CmCustom__GetFriendInfo");
// state_dispatch_2_3
u32 YS__MESSAGE__Get(u16) asm("YS__MESSAGE__Get");
// Fills the three friend entries of the Customize page (friend set 4) with their names.
/*TARGET 00272a70*/
void cmcustom_fill_indi_friend4(void) asm("cmcustom_fill_indi_friend4");
void cmcustom_fill_indi_friend4(void) {
    u8* s = (u8*)func_00257770() + 24740;
    for (s32 i = 0; i < 3; i++, s += 436) {
        func_00138c10(s, func_00257140(0));
        ((DkSpriteMessage*)s)->text = YS__MESSAGE__Get(*Tz__CmCustom__GetFriendInfo(4, i));
    }
}
}  // namespace n00272a70

// 00272ae0 (was src/anon/debug_g.cpp)
namespace n00272ae0 {
extern s32 camp_menu_list_sel asm("camp_menu_list_sel");
void func_00287bc0(void) asm("func_00287bc0");
s32 func_0028b040(s32) asm("func_0028b040");
u32 Tz__CmCustom__CurPos2CustomType(s32) asm("Tz__CmCustom__CurPos2CustomType");
u16* func_00273140(s32) asm("func_00273140");
s32 Tz__CmNewFlg__isMagicNew(u32) asm("Tz__CmNewFlg__isMagicNew");
void Tz__CmNewFlg__SetMagicFlg(u32) asm("Tz__CmNewFlg__SetMagicFlg");
// Marks the magic under the customize screen cursor as seen.
/*TARGET 00272ae0*/
void cmcustom_mark_cur_magic_seen(void) asm("cmcustom_mark_cur_magic_seen");
void cmcustom_mark_cur_magic_seen(void) {
    func_00287bc0();
    s32 v = func_0028b040(camp_menu_list_sel);
    if (Tz__CmCustom__CurPos2CustomType(v) < 2) {
        u16* r = func_00273140(v);
        if (r) {
            u32 id = *r;
            if (Tz__CmNewFlg__isMagicNew(id)) {
                Tz__CmNewFlg__SetMagicFlg(id);
            }
        }
    }
}
}  // namespace n00272ae0

// 00272b60 (was src/anon/perm_00272b60.cpp)
namespace n00272b60 {
typedef signed char s8;
typedef signed int s32;
s32 func_00257070(s32) asm("_ZN2Tz5CmTop9GetCurPosEi");
void cmcustom_get_type_table(s32, s8 **, s32 *) asm("cmcustom_get_type_table");
s32 cmcustom_index_to_type(s32) asm("cmcustom_index_to_type");
extern s8 *cm_custom_type_list asm("cm_custom_type_list");
// Camp menu Customize page: converts cursor row `n` into the customize option type of
// the current member by summing the row counts of each type. Returns the type, or -1.
/*TARGET 00272b60*/
s32 Tz__CmCustom__CurPos2CustomType(s32 n) asm("Tz__CmCustom__CurPos2CustomType");
s32 Tz__CmCustom__CurPos2CustomType(s32 n)
{
  s32 cnt;
  s32 sum = 0;
  s32 *new_var;
  s32 r = -1;
  s32 i;
  new_var = &cnt;
  cmcustom_get_type_table(i = func_00257070(25), &cm_custom_type_list, new_var);
  for (i = 0; i < cnt; i++)
  {
    sum += cmcustom_index_to_type(cm_custom_type_list[i]);
    if (n < sum)
    {
      r = cm_custom_type_list[i];
      break;
    }
  }

  return r;
}
}  // namespace n00272b60

// 00272c20 (was src/anon/batch_w1519.cpp)
namespace n00272c20 {
extern s8* cm_custom_work asm("cm_custom_work");
/*TARGET 00272c20*/
// 0x001d8f38: definition moved into src/anon/unit_001d7458.cpp

s32 cmcustom_index_to_type(u32 i) asm("cmcustom_index_to_type");
// 0x001d8f38: definition moved into src/anon/unit_001d7458.cpp

s32 cmcustom_index_to_type(u32 i) {
    s32 r = -1;
    switch (i) {
    case 0: return 4;
    case 1: return cm_custom_work[0];
    case 2: return cm_custom_work[1];
    case 3: return 1;
    case 4: r = cm_custom_work[2]; break;
    }
    return r;
}
}  // namespace n00272c20

// 00272c90 (was src/anon/batch_w3803.cpp)
namespace n00272c90 {
struct Slot272 { u8 p0[3]; s8 b3; u8 p4[7]; s8 bb; };
struct Pair272 { u16 a; u16 b; u16 c; u16 d; };
struct Rec272 { u16 a; u16 id; };
extern s32 camp_menu_list_sel asm("camp_menu_list_sel");
extern s32 D_0035f014 asm("D_0035f014");
extern u8* cm_custom_work asm("cm_custom_work");
extern s32 D_003739c4 asm("D_003739c4");
extern s32 D_003739c8 asm("D_003739c8");
extern u16 D_00373a80[] asm("D_00373a80");
extern u16 D_00373a90[] asm("D_00373a90");
extern Pair272 D_00373af8[] asm("D_00373af8");
s32 func_00287bc0(void) asm("func_00287bc0");
u8* func_00257770(void) asm("func_00257770");
s32 func_0028b040(s32) asm("func_0028b040");
s32 func_002570a0(s32) asm("func_002570a0");
s32 Tz__CmCustom__CurPos2CustomType(s32) asm("Tz__CmCustom__CurPos2CustomType");
Rec272* Tz__CmCustom__GetFriendInfo(s32, s32) asm("Tz__CmCustom__GetFriendInfo");
u8* func_00273140(s32) asm("func_00273140");
u8* func_00281f20(s32) asm("func_00281f20");
u8* YS__ITEM_TABLE__Get(u32) asm("YS__ITEM_TABLE__Get");
u32 YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
s32 func_00192c90(u32, u8*) asm("func_00192c90");
void Tz__CMenuHelp__Create_2(u8*, s32) asm("Tz__CMenuHelp__Create_2");
/*TARGET 00272c90*/
// Looks up the message id for the current menu mode and draws that message.
// Partial inline asm (asm_review.tsv): register pins for id/mode/has/k/t/i/o and one pinned subu.
void Tz__CmCustom__UpdateHelpMess(void) asm("Tz__CmCustom__UpdateHelpMess");
// Looks up the message id for the current menu mode and draws that message.
// Partial inline asm (asm_review.tsv): register pins for id/mode/has/k/t/i/o and one pinned subu.
void Tz__CmCustom__UpdateHelpMess(void)
{
    s32 id = -1;
    s32 id2 = -1;
    register s32 mode asm("$18") = func_00287bc0();
    u8* base = func_00257770();
    register s32 has asm("$22");
    s32 v;
    s32 r;
    if (mode == 25) has = func_0028b040(camp_menu_list_sel);
    else has = func_002570a0(25);
    if (mode == 25) {
        if (!func_0028b040(camp_menu_list_sel)) id = D_003739c4;
        else id = D_003739c8;
    } else if ((u32)(mode - 26) < 3) {
        v = func_0028b040(camp_menu_list_sel);
        register s32 k asm("$20") = Tz__CmCustom__CurPos2CustomType(v);
        if (k == 3) {
            id = Tz__CmCustom__GetFriendInfo(3, ((Slot272*)cm_custom_work)->b3)->id;
        } else {
            asm("" : "+r"(k));
            register s32 t asm("$15") = has != 0;
            register s32 i asm("$17");
            asm("subu %0,%1,%2" : "=r"(i) : "r"(v), "r"(t));
            u8* p = func_00273140(i);
            if (p) id = ((CmItemEntry*)p)->field_a;
            if (mode == 27) { register u32 o asm("$14") = i * 8; o += (u32)cm_custom_work; id2 = Tz__CmCustom__GetFriendInfo(k, ((Slot272*)o)->bb)->id; }
        }
    } else if (mode == 29) {
        v = func_0028b040(camp_menu_list_sel);
        if (v) id = ((CmItemEntry*)YS__ITEM_TABLE__Get(*(u16*)(func_00281f20(D_0035f014) + v * 6 - 6)))->field_a;
        else id = 0x9df7;
    } else if (mode == 30) {
        v = func_0028b040(camp_menu_list_sel);
        u16* o = &D_00373a80[v];
        id = *o;
    } else if (mode == 31) {
        v = func_0028b040(camp_menu_list_sel);
        id = D_00373a90[v % 2];
        if (has) id2 = D_00373af8[v / 2].b;
    } else if (mode == 32) {
        v = func_0028b040(camp_menu_list_sel);
        id = Tz__CmCustom__GetFriendInfo(3, v)->id;
    } else {
        v = func_0028b040(camp_menu_list_sel);
        id = Tz__CmCustom__GetFriendInfo(4, v)->id;
    }
    r = 0;
    if (id > 0) r = func_00192c90(YS__MESSAGE__Get(id), base + 0xb1d0);
    if (id2 > 0) {
        s32 t = r - (r != 0);
        r = t + func_00192c90(YS__MESSAGE__Get(id2), base + t + 0xb1d0);
    }
    Tz__CMenuHelp__Create_2(r ? base + 0xb1d0 : 0, 1);
}
}  // namespace n00272c90

// 00272f48 (gap, written for the unit)
namespace n00272f48 {
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
s32 func_00287bc0(void) asm("func_00287bc0");
u8* func_00257770(void) asm("func_00257770");
s32 Tz__Select__GetPtr2Idx(u32, u8*) asm("Tz__Select__GetPtr2Idx");
s32 func_0028afa8(u32) asm("func_0028afa8");
s32 Tz__CmCustom__CurPos2CustomType(s32) asm("Tz__CmCustom__CurPos2CustomType");
void YS__MESSAGEDRAW__MESSAGEDRAW(u8*, u32, u8*, u32, u32) asm("YS__MESSAGEDRAW__MESSAGEDRAW");
void dk__Sprite__getPosAddOffset(u8*, s32*, s32*) asm("dk__Sprite__getPosAddOffset");
void func_00138cb8(u8*, s32*, s32*) asm("func_00138cb8");
s32 func_0023aa18(u8*) asm("func_0023aa18");
s32 func_0023aa38(u8*) asm("func_0023aa38");
u32 func_0023a918(u8*) asm("func_0023a918");
void YS__MESSAGEDRAW__draw(u8*, s32, s32, u32) asm("YS__MESSAGEDRAW__draw");
// Draws the value text next to a customize list row (in modes 27-28, for valid rows) at
// the row's text position.
void func_00272f48(s32 a0, s32 a1, u32 a2, u32 a3, u8* o) asm("func_00272f48");
void func_00272f48(s32 a0, s32 a1, u32 a2, u32 a3, u8* o) {
    u8 buf[96];
    s32 x, y, w, h;
    s32 m = func_00287bc0();
    TzCmStatMenu* p = (TzCmStatMenu*)func_00257770();
    s32 n = Tz__Select__GetPtr2Idx(camp_menu_list_sel, o);
    if ((u32)(m - 27) < 2 && n < func_0028afa8(camp_menu_list_sel) && Tz__CmCustom__CurPos2CustomType(n) != 3) {
        YS__MESSAGEDRAW__MESSAGEDRAW(buf, 1, p->text_b110[n], ((DkSpriteMessage*)o)->font_size, 1);
        dk__Sprite__getPosAddOffset(o, &x, &y);
        func_00138cb8(o, &w, &h);
        w += func_0023aa18(o + 24) + x;
        h += func_0023aa38(o + 24) + y;
        YS__MESSAGEDRAW__draw(buf, w, h, func_0023a918(o + 24));
    }
}
}  // namespace n00272f48

// 00273078 (was src/anon/batch_w85.cpp)
namespace n00273078 {
extern void* camp_menu_list_sel asm("camp_menu_list_sel");
struct Ent273 { u16 id; u8 pad[6]; };
extern Ent273 D_00373af8[] asm("D_00373af8");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 Tz__Select__GetPtr2Idx(void*, u8*) asm("Tz__Select__GetPtr2Idx");
// find_index_in_array
u32 YS__MESSAGE__Get(u16) asm("YS__MESSAGE__Get");
void YS__MESSAGEDRAW__MESSAGEDRAW(void*, s32, u32, u32, s32) asm("YS__MESSAGEDRAW__MESSAGEDRAW");
s32 func_0023aa98(void*) asm("func_0023aa98");
u32 func_0023a918(void*) asm("func_0023a918");
void YS__MESSAGEDRAW__draw(void*, u8*, u32, u32) asm("YS__MESSAGEDRAW__draw");
// Customize menu: draws the AI level text next to a party member list entry.
/*TARGET 00273078*/
void Tz__CmCustom__DrawItemAILv(u8* base, u32 a1, u32 a2, u32 a3, u8* p) asm("Tz__CmCustom__DrawItemAILv");
void Tz__CmCustom__DrawItemAILv(u8* base, u32 a1, u32 a2, u32 a3, u8* p) {
    u8 buf[96];
    s32 v;
    u32 x;
    if (func_00287bc0() != 31) return;
    v = Tz__Select__GetPtr2Idx(camp_menu_list_sel, p);  // find_index_in_array
    x = ((DkSpriteMessage*)p)->font_size;
    YS__MESSAGEDRAW__MESSAGEDRAW(buf, 1, YS__MESSAGE__Get(D_00373af8[v / 2].id), x, 0);
    YS__MESSAGEDRAW__draw(buf, base + func_0023aa98(p + 24), a1, func_0023a918(p + 24));
}
}  // namespace n00273078

// 00273140 (was src/tozawa/cmenu_custom.cpp)
namespace Tz { // method 00273140
extern u32 cm_custom_work asm("cm_custom_work");
u32 YS__ITEM_TABLE__Get(...) asm("YS__ITEM_TABLE__Get");
/*TARGET 00273140*/
// table24_find_by_id

struct CmItemSlot { u8 pad_0[8]; s16 h; };  // h at 0x8 (same view as Ent8)
// Returns the item table entry for a Customize slot, or 0 when the slot is empty.
u32 Tz_CmCustom_GetItemTbl(s32 index) asm("_ZN2Tz8CmCustom10GetItemTblEi");
u32 Tz_CmCustom_GetItemTbl(s32 index) {
    CmItemSlot* p = (CmItemSlot*)(((u32)index << 3) + cm_custom_work);
    s32 v = p->h;
    if (v != 0) {
        return YS__ITEM_TABLE__Get((u32)v);  // table24_find_by_id
    }
    return 0u;
}
}  // Tz

// 00273180 (was src/anon/batch_wcx.cpp)
namespace n00273180 {
// 0x0026d8c0: definition moved into src/anon/unit_0026c450.cpp
extern u8 D_00373ab0[] asm("D_00373ab0");
extern u8 D_00373af8[] asm("D_00373af8");
extern u8 D_00373ae0[] asm("D_00373ae0");
// Returns the customize info entry with id `id` for party member kind `k` (2, 3 or 4),
// or the whole table when `id` is negative.
/*TARGET 00273180*/
u8* Tz__CmCustom__GetFriendInfo(s32 k, s32 id) asm("Tz__CmCustom__GetFriendInfo");
u8* Tz__CmCustom__GetFriendInfo(s32 k, s32 id)
{
    u8* r = 0;
    u8* t = 0;
    s32 n = 0;
    switch (k) {
    case 3: t = D_00373ab0; n = 6; break;
    case 2: t = D_00373af8; n = 2; break;
    case 4: t = D_00373ae0; n = 3; break;
    }
    if (id < 0) return t;
    for (s32 i = 0; i < n; i++)
        if (t[i * 8 + 5] == id) { r = t + i * 8; break; }
    return r;
}
}  // namespace n00273180

// 00273228 (was src/anon/batch_w8003.cpp)
namespace n00273228 {
void Tz__CmCustom__UpdateTopList(void) asm("Tz__CmCustom__UpdateTopList");
void cmcustom_mark_cur_magic_seen(void) asm("cmcustom_mark_cur_magic_seen");
void Tz__CmCustom__UpdateCustomList(void) asm("Tz__CmCustom__UpdateCustomList");
void Tz__CmCustom__UpdateIndiCustomList(void) asm("Tz__CmCustom__UpdateIndiCustomList");
void Tz__CmCustom__UpdateHelpMess(s32) asm("Tz__CmCustom__UpdateHelpMess");
s32 func_0028b040(s32) asm("func_0028b040");
s32 Tz__CmCustom__CurPos2CustomType(s32) asm("Tz__CmCustom__CurPos2CustomType");
u32 func_0028af88(s32) asm("func_0028af88");
s32 Tz__CmTutorial__isDrawType(s32) asm("Tz__CmTutorial__isDrawType");
void Tz__CmTop__CreatePadHelp(s32, s32, s32) asm("Tz__CmTop__CreatePadHelp");
void func_0028af18(s32, u32) asm("func_0028af18");
/*TARGET 00273228*/
// One Tz__CmCustom__UpdateHelpMess(1) call per branch: crossjumping merges them, and the
// merged label gets the original's alignment nop after the a1 == 25 path.
void Tz__CmCustom__DrawUpdate(s32 a0, s32 a1) asm("Tz__CmCustom__DrawUpdate");
// One Tz__CmCustom__UpdateHelpMess(1) call per branch: crossjumping merges them, and the
// merged label gets the original's alignment nop after the a1 == 25 path.
void Tz__CmCustom__DrawUpdate(s32 a0, s32 a1)
{
    s32 s1;
    u32 fl;
    s32 snd;
    if (a1 == 25) {
        Tz__CmCustom__UpdateTopList();
        Tz__CmCustom__UpdateHelpMess(1);
    } else if (a1 == 26 || a1 == 27) {
        cmcustom_mark_cur_magic_seen();
        Tz__CmCustom__UpdateCustomList();
        Tz__CmCustom__UpdateHelpMess(1);
    } else {
        Tz__CmCustom__UpdateIndiCustomList();
        Tz__CmCustom__UpdateHelpMess(1);
    }
    if (a1 == 26 || a1 == 27) {
        s1 = Tz__CmCustom__CurPos2CustomType(func_0028b040(a0));
        fl = func_0028af88(a0);
        if (s1) fl |= 0x200; else fl &= ~0x200;
        snd = -1;
        if ((s1 == 2 && Tz__CmTutorial__isDrawType(0)) || (s1 == 1 && Tz__CmTutorial__isDrawType(1))) {
            fl |= 0x400;
            snd = 0xcbdd;
        } else {
            fl &= ~0x400;
        }
        Tz__CmTop__CreatePadHelp(0xb61a, snd, -1);
        func_0028af18(a0, fl);
    }
}
}  // namespace n00273228

// 00273368 (was src/anon/batch_w114.cpp)
namespace n00273368 {
extern s32 tz_menu_priority asm("tz_menu_priority");
extern u32 camp_menu_lay_unit_image asm("camp_menu_lay_unit_image");
extern u32 camp_menu_lay_unit_seq asm("camp_menu_lay_unit_seq");
extern u32 camp_menu_lay asm("camp_menu_lay");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern s16 D_00373a60[] asm("D_00373a60");
u8* func_00257770(void) asm("func_00257770");
s32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 Tz__MenuCursor__isExist(u8*) asm("Tz__MenuCursor__isExist");
void func_00139510(u8*) asm("func_00139510");
void func_00256c40(void) asm("func_00256c40");
u32 func_002570a0(s32) asm("func_002570a0");
s32 Tz__CmCustom__CurPos2CustomType(u32) asm("Tz__CmCustom__CurPos2CustomType");
void func_0028d8c0(u8*, s32, u32, u32, u32, s32, s32, s32) asm("func_0028d8c0");
void func_0028dcc0(u8*, u8*) asm("func_0028dcc0");
u8* func_0028d0e0(u8*) asm("func_0028d0e0");
void func_00138c78(u32, s32*, s32*) asm("func_00138c78");
void func_00138c68(u8*, s32, s32) asm("func_00138c68");
u32 func_0028b040(u32) asm("func_0028b040");
void func_00256bb0(u8*) asm("func_00256bb0");
void Tz__CmCustom__UpdateTopSelActive(u8* p, u8 flag) asm("Tz__CmCustom__UpdateTopSelActive");
// Shows the top selector of the camp menu Customize page as active or inactive (`flag`),
// moving the cursor and colour.
/*TARGET 00273368*/
void Tz__CmCustom__UpdateTopSelActive(u8* p, u8 flag) asm("Tz__CmCustom__UpdateTopSelActive");
void Tz__CmCustom__UpdateTopSelActive(u8* p, u8 flag) {
    u8* m = func_00257770();
    u8* e = m + 816;
    s32 busy = dk_obj2d_is_registered(e);
    s32 mode = func_00287bc0();
    s32 x, y;
    if (Tz__MenuCursor__isExist(p)) {
        if (!busy) {
            s32 id = tz_menu_priority + 2;
            s32 c = 249;
            if ((u32)(mode - 26) >= 2) c = D_00373a60[Tz__CmCustom__CurPos2CustomType(func_002570a0(26)) + 5];
            func_0028d8c0(e, id, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, c, -1, 0);
            func_0028dcc0(e, m);
            func_00138c78(((DkSprite*)func_0028d0e0(p))->parent, &x, &y);
            func_00138c68(e, x, y);
        }
        if (flag) {
            func_00138c78(((DkSprite*)func_0028d0e0(p))->parent, &x, &y);
            func_00138c68(e, x, y);
        }
        if (dk_obj2d_is_registered(m + 2504) && !flag) return;
        if ((u32)(mode - 26) < 2 && Tz__CmCustom__CurPos2CustomType(func_0028b040(camp_menu_list_sel))) {
            func_00256bb0(func_0028d0e0(p));
            return;
        }
    } else if (busy) {
        func_00139510(e);
    }
    func_00256c40();
}
}  // namespace n00273368

// .rodata 0x3739c4-0x3739d0
extern const u32 R_003739c4[1] asm("D_003739c4") __attribute__((aligned(4))) = { 0xbb89 };
extern const u32 R_003739c8[2] asm("D_003739c8") __attribute__((aligned(4))) = { 0xbb8a, 0x9df7 };

// 00273530 (was src/anon/batch_wcx2.cpp)
namespace n00273530 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));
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
extern "C" u32 camp_menu_list_sel, camp_menu_sub_sel;
// 0x002691f8: definition moved into src/anon/unit_00268b30.cpp

// --------------------
struct E273530 { u8 pad[2]; s8 a; s8 b; u8 pad2[4]; };
extern E273530* cm_custom_work asm("cm_custom_work");
s32 func_002570a0(s32) asm("func_002570a0");
s32 Tz__CmCustom__CurPos2CustomType(s32) asm("Tz__CmCustom__CurPos2CustomType");
s32 func_0028b040_x9020(s32) asm("func_0028b040");
void Tz__CmCustom__ChangeCustomInfo() asm("Tz__CmCustom__ChangeCustomInfo");
void Tz__CmCustom__ChageMpDrive() asm("Tz__CmCustom__ChageMpDrive");
void Tz__CmCustom__ChangeAutoReplenishment() asm("Tz__CmCustom__ChangeAutoReplenishment");
void cmcustom_cycle_selected(s32) asm("cmcustom_cycle_selected");
void Tz__CmCustom__ChageAbility(s32) asm("Tz__CmCustom__ChageAbility");
void func_00270c70(s32) asm("func_00270c70");
// Applies a change to the selected option on the camp menu Customize page: the customize
// info, MP/Drive setting or auto replenishment, depending on the cursor.
/*TARGET 00273530*/
void cmcustom_change_selected() asm("cmcustom_change_selected");
void cmcustom_change_selected() {
    s32 i = func_002570a0(26);
    s32 m = Tz__CmCustom__CurPos2CustomType(i);
    s32 cur = func_0028b040_x9020(camp_menu_list_sel);
    s32 k;
    switch (m) {
    case 0:
        Tz__CmCustom__ChangeCustomInfo();
        break;
    case 1:
        k = cm_custom_work[i + 1].a != 0;
        if (k != cur) Tz__CmCustom__ChageMpDrive();
        break;
    case 2:
        if (func_002570a0(25)) i = i - 1;
        k = cm_custom_work[i + 1].a != 0;
        if (func_002570a0(25) && cm_custom_work[i + 1].b == 2) k += 2;
        if (k != cur) Tz__CmCustom__ChangeAutoReplenishment();
        break;
    case 3:
        cmcustom_cycle_selected(cur);
        break;
    case 4:
        Tz__CmCustom__ChageAbility(cur);
        break;
    }
    func_00270c70(func_002570a0(25));
}
}  // namespace n00273530

// 00273678 (was src/anon/perm_00273678.cpp)
namespace n00273678 {
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
extern s32 camp_menu_list_sel asm("camp_menu_list_sel");
extern s32 D_0035f014 asm("D_0035f014");
s32 func_0028b040(s32) asm("_ZN2Tz8JmReport7GetDataEj");
u8 *func_00281f20(s32) asm("_ZN2Tz8ItemInfo7GetInfoEv");
s16 YS__ITEM__GetCommand(u16) asm("YS__ITEM__GetCommand");
s32 func_002570a0(s32) asm("_ZN2Tz5CmTop12GetSelectPosEi");
u8 *func_001058e8(void) asm("_Z10getSaveRamv");
typedef struct S6
{
  u16 a;
  u16 b;
  u16 c;
} S6;
typedef struct Q
{
  u8 pad[8];
  s16 a[8];
} Q;
// Customize menu: applies the selected item as the shortcut/custom command of the party
// member.
/*TARGET 00273678*/
void Tz__CmCustom__ChangeCustomInfo(void) asm("Tz__CmCustom__ChangeCustomInfo");
void Tz__CmCustom__ChangeCustomInfo(void)
{
  s16 r = 0;
  s32 v = func_0028b040(camp_menu_list_sel);
  if (v != 0)
  {
    r = YS__ITEM__GetCommand(((S6 *) func_00281f20(D_0035f014))[v - 1].a);
  }
  v = func_002570a0(0x1a);
  ((Q *) ((func_001058e8() + 0x36f0) + (v * 2)))->a[0] = r;
}
}  // namespace n00273678

// 002736f8 (was src/anon/batch_w1589.cpp)
namespace n002736f8 {
s32 func_00287bc0(void) asm("func_00287bc0");
s32 func_0028b040(s32) asm("func_0028b040");
s32 func_002570a0(s32) asm("func_002570a0");
u8* func_00273140(s32) asm("func_00273140");
s32 func_001a6598(u16) asm("func_001a6598");
void cmcustom_set_mp_drive(s32, s32) asm("cmcustom_set_mp_drive");
extern s32 camp_menu_list_sel asm("camp_menu_list_sel");
// Updates the MP or Drive value shown for the selected Customize party member.
/*TARGET 002736f8*/
void Tz__CmCustom__ChageMpDrive(void) asm("Tz__CmCustom__ChageMpDrive");
void Tz__CmCustom__ChageMpDrive(void)
{
    s32 s;
    if (func_00287bc0() == 26) s = func_0028b040(camp_menu_list_sel);
    else s = func_002570a0(26);
    cmcustom_set_mp_drive(s, func_001a6598(((CmItemEntry*)func_00273140(s))->field_4) == 0);
}
}  // namespace n002736f8

// 00273760 (was src/anon/batch_w1789.cpp)
namespace n00273760 {
struct W1789Ent { s16 id; u8 f; u8 pad; u32 x; };
struct W1789Tbl { u32 a; s8 n; u8 pad[3]; W1789Ent e[1]; };
struct W1789Rec { u32 a; u16 id; };
extern W1789Tbl* cm_custom_work asm("cm_custom_work");
W1789Rec* func_00273140() asm("func_00273140");
void YS__MAGIC__MpDriveEnable(s32) asm("YS__MAGIC__MpDriveEnable");
void func_001a6548(s32) asm("func_001a6548");
s32 func_001a6598(s32) asm("func_001a6598");
// Customize menu: turns MP drive on or off for a party member and updates every list
// entry for that member.
/*TARGET 00273760*/
void cmcustom_set_mp_drive(s32 idx, u8 on) asm("cmcustom_set_mp_drive");
void cmcustom_set_mp_drive(s32 idx, u8 on) {
    s32 id = func_00273140()->id;
    if (on) YS__MAGIC__MpDriveEnable(id);
    else func_001a6548(id);
    u8 v = func_001a6598(id) != 0;
    id = cm_custom_work->e[idx].id;
    for (s32 i = 0; i < cm_custom_work->n; i++)
        if (cm_custom_work->e[i].id == id) cm_custom_work->e[i].f = v;
}
}  // namespace n00273760

// 00273818 (was src/anon/batch_w1900_nsa.cpp)
namespace n00273818 {
struct E818 { s16 id; s8 a; s8 b; s32 pad; };
struct T818 { u8 pad0[4]; s8 x4; u8 pad5[3]; E818 e[1]; };
struct O818 { u8 pad[18]; u8 n; u8 pad2[33]; u16 a[8]; u16 b[8]; u8 pad3[161]; u8 c[1]; };
struct H818 { u8 pad[580]; O818* o; };
s32 func_00287bc0(void) asm("func_00287bc0");
s32 func_0028b040(u32) asm("func_0028b040");
s32 func_002570a0(s32) asm("func_002570a0");
H818* func_00281180(u32, s32) asm("func_00281180");
s32 kn__FriendSaveRam__item2index(s32) asm("kn__FriendSaveRam__item2index");
void Tz__CmEquip__SortItem(s32) asm("Tz__CmEquip__SortItem");
void func_00270c70(s32) asm("func_00270c70");
void func_002713c8(void) asm("func_002713c8");
void cmcustom_clamp_list_cursor(void) asm("cmcustom_clamp_list_cursor");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern u32 cm_top_party_info asm("cm_top_party_info");
extern T818* cm_custom_work asm("cm_custom_work");
static inline s32 tf(s32 x) { return x != 0; }
// Turns auto replenishment on or off for the selected member and slot on the camp menu
// Customize page, then re-sorts the items.
/*TARGET 00273818*/
void Tz__CmCustom__ChangeAutoReplenishment(void) asm("Tz__CmCustom__ChangeAutoReplenishment");
void Tz__CmCustom__ChangeAutoReplenishment(void) {
    s32 m = func_00287bc0();
    s32 idx;
    if ((u32)(m - 26) < 3) idx = func_0028b040(camp_menu_list_sel);
    else idx = func_002570a0(26);
    s32 v = func_002570a0(25);
    if (v) idx--;
    s16 id = cm_custom_work->e[idx].id;
    s32 flag;
    s32 r;
    if (!v) {
        flag = cm_custom_work->e[idx].a == 0;
    } else {
        if (m == 31) {
            r = func_0028b040(camp_menu_list_sel);
        } else {
            r = tf(cm_custom_work->e[idx].b);
            r <<= 1;
            r |= cm_custom_work->e[idx].a;
            r++;
            if (r >= 4) r = 0;
        }
        cm_custom_work->e[idx].a = r & 1;
        cm_custom_work->e[idx].b = tf(r & 2) << 1;
        flag = cm_custom_work->e[idx].a != 0;
    }
    O818* o = func_00281180(cm_top_party_info, v)->o;
    s32 i;
    for (i = 0; i < o->n; i++) {
        if (o->a[i] == id || o->b[i] == id) o->b[i] = flag ? id : 0;
    }
    if (v) {
        r = kn__FriendSaveRam__item2index(cm_custom_work->e[idx].id);
        o->c[r] = cm_custom_work->e[idx].b;
    }
    Tz__CmEquip__SortItem(25);
    if ((u32)(m - 26) < 3) {
        s32 old = cm_custom_work->x4;
        func_00270c70(v);
        func_002713c8();
        if (old != cm_custom_work->x4) cmcustom_clamp_list_cursor();
    }
}
}  // namespace n00273818

// 00273a28 (was src/anon/batch_w1596.cpp)
namespace n00273a28 {
// ---- 00273a28
struct S273a28 { u8 pad[4]; s8 n; };
extern S273a28* cm_custom_work asm("cm_custom_work");
extern s32 camp_menu_list_sel asm("camp_menu_list_sel");
extern s32 camp_menu_scroll_bar asm("camp_menu_scroll_bar");
s32 func_00257070(s32) asm("func_00257070");
s32 func_002891e8(s32) asm("func_002891e8");
s32 func_0028b038(s32) asm("func_0028b038");
s32 func_002892f8(s32) asm("func_002892f8");
void Tz__ScrollBar__SetMax(s32, s32) asm("Tz__ScrollBar__SetMax");
void Tz__ScrollBar__SetPos(s32, s32) asm("Tz__ScrollBar__SetPos");
void Tz__Select__SetCurrent(s32, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void Tz__Select__SetSelectTop(s32, s32) asm("Tz__Select__SetSelectTop");
void Tz__Select__SetSelectMax(s32, s32) asm("Tz__Select__SetSelectMax");
// Customize page: clamps the list's cursor and scroll position after the list size
// changed, then updates the scroll bar and select list.
/*TARGET 00273a28*/
void cmcustom_clamp_list_cursor() asm("cmcustom_clamp_list_cursor");
void cmcustom_clamp_list_cursor() {
    s32 n = cm_custom_work->n;
    if (func_00257070(25)) n++;
    s32 a = func_002891e8(camp_menu_list_sel);
    s32 b = func_0028b038(camp_menu_list_sel);
    s32 c = func_002892f8(camp_menu_list_sel);
    if (a == 0) {
        if (b != 0) b--;
    } else if (b != 0 && n < b + c) {
        b--;
    } else if (a != 0 && a >= n) {
        a--;
    }
    Tz__ScrollBar__SetMax(camp_menu_scroll_bar, n);
    Tz__ScrollBar__SetPos(camp_menu_scroll_bar, b);
    Tz__Select__SetCurrent(camp_menu_list_sel, a, 0, -1, -1);
    Tz__Select__SetSelectTop(camp_menu_list_sel, b);
    Tz__Select__SetSelectMax(camp_menu_list_sel, n);
}
}  // namespace n00273a28

// 00273b30 (was src/anon/batch_w3765.cpp)
namespace n00273b30 {
struct E8 { s16 id; s8 f; u8 pad[5]; };
struct T8 { u8 hdr[8]; E8 e[1]; };
struct X244 { u8 pad[18]; u8 cnt; u8 pad2[33]; u16 a[8]; u16 b[8]; };
struct Y { u8 pad[580]; X244* x; };
extern T8* cm_custom_work asm("cm_custom_work");
extern s32 camp_menu_list_sel asm("camp_menu_list_sel");
extern s32 cm_top_party_info asm("cm_top_party_info");
s32 func_00287bc0() asm("func_00287bc0");
s32 func_0028b040(s32) asm("func_0028b040");
s32 func_002570a0(s32) asm("func_002570a0");
s32 func_00257070(s32) asm("func_00257070");
Y* func_00281180(s32, s32) asm("func_00281180");
/*TARGET 00273b30*/
// Returns 1 when the selected entry's id is in some slot's b list but not in its a list.
s32 Tz__CmCustom__isTakeOff(void) asm("Tz__CmCustom__isTakeOff");
// The entry flag is read into its own bool before the mode test and copied into ok in the 26/27
// case (ok then shares the lb register t7, not v0). `% 2 == 0` keeps the andi/sltiu pair that
// `!(x & 1)` folds to xori.
s32 Tz__CmCustom__isTakeOff(void)
{
    s32 mode = func_00287bc0();
    s32 k;
    switch (mode) {
    case 26: case 27: k = func_0028b040(camp_menu_list_sel); break;
    default: k = func_002570a0(26); break;
    }
    if (func_002570a0(25)) k--;
    T8* bp = cm_custom_work;
    s16 id = bp->e[k].id;
    bool entryOk = bp->e[k].f != 0;
    bool ok;
    if (mode == 26 || mode == 27) ok = entryOk;
    else ok = func_0028b040(camp_menu_list_sel) % 2 == 0;
    if (ok) {
        X244* x = func_00281180(cm_top_party_info, func_00257070(25))->x;
        s32 n = x->cnt;
        for (s32 i = 0; i < n; i++) {
            if (x->a[i] == id) continue;
            if (x->b[i] != id) continue;
            if (x->a[i] != id) return 1;
        }
    }
    return 0;
}
}  // namespace n00273b30

// 00273c40 (was src/anon/auto80_199_queue.cpp)
namespace n00273c40 {
struct CmCustomWorkV { u8 p0[3]; u8 f_3; };
/*TARGET 00273c40*/
/*NOSYM*/
void cmcustom_cycle_selected(s32 a0);
// 0x0026ed48: definition moved into src/anon/unit_0026c450.cpp

void cmcustom_cycle_selected(s32 value) {
    u32 selPos = (u32)Tz::CmTop::GetSelectPos(25);
    CmFriendHolder* p = (CmFriendHolder*)func_00281180(cm_top_party_info, selPos);
    u8* b = p->save;

    if (value < 0) {
        u32 n = (u32)b[244] + 1;
        b[244] = (u8)n;
        if ((n & 0xffu) >= 6) {
            b[244] = 0;
        }
    } else {
        b[244] = (u8)value;
    }

    ((CmCustomWorkV*)cm_custom_work)->f_3 = b[244];
}
}  // namespace n00273c40

// 00273cb8 (was src/anon/batch_w95.cpp)
namespace n00273cb8 {
struct ColEnt { u8 pad[5]; u8 col; u8 pad6[2]; };
struct ColSlot { s16 id; u8 pad2; s8 col; u8 pad4[4]; };
// 0x0026cda0: definition moved into src/anon/unit_0026c450.cpp

extern u32 cm_top_party_info asm("cm_top_party_info");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern ColSlot* cm_custom_work asm("cm_custom_work");
s32 func_00287bc0(void) asm("func_00287bc0");
ColEnt* Tz__CmCustom__GetFriendInfo(u32, s32) asm("Tz__CmCustom__GetFriendInfo");
// state_dispatch_2_3
u32 func_002570a0(u32) asm("func_002570a0");
u8* func_00281180(u32, u32) asm("func_00281180");
s32 func_0028b040(u32) asm("func_0028b040");
u8* kn__FriendSaveRam__item2index(u32) asm("kn__FriendSaveRam__item2index");
// Camp menu Customize page: sets the chosen option of the selected party member to entry
// `sel` of the option table (with `sel` < 0 it cycles to the next one) and writes it to
// his save data.
/*TARGET 00273cb8*/
void Tz__CmCustom__ChageAbility(s32 sel) asm("Tz__CmCustom__ChageAbility");
void Tz__CmCustom__ChageAbility(s32 sel) {
    s32 k = func_00287bc0();
    ColEnt* tbl = Tz__CmCustom__GetFriendInfo(4, -1);  // state_dispatch_2_3
    u32 alt = (u32)(k - 26) < 2;
    u32 off = (u32)((CmFriendHolder*)func_00281180(cm_top_party_info, func_002570a0(25)))->save;
    s32 idx;
    if (alt) idx = func_0028b040(camp_menu_list_sel);
    else idx = func_002570a0(26);
    u8* r = kn__FriendSaveRam__item2index(cm_custom_work[idx].id);
    if (sel < 0) {
        for (s32 j = 0; j < 3; j++) {
            if (cm_custom_work[idx].col == tbl[j].col) {
                sel = j;
                break;
            }
        }
        sel++;
        if (sel >= 3) sel = 0;
    }
    r[off + 245] = tbl[sel].col;
    cm_custom_work[idx].col = tbl[sel].col;
}
}  // namespace n00273cb8

// 00273de0 (was src/anon/batch_wcx.cpp)
namespace n00273de0 {
// 0x0026c760: definition moved into src/anon/unit_0026c450.cpp

// Tz::Jiminy::Init
extern u8* cm_top_party_info asm("cm_top_party_info");
s32 func_00257070(s32) asm("func_00257070");
s32 func_00281100(u8*) asm("func_00281100");
void func_00257050(s32, s32, s32) asm("func_00257050");
u32 func_00281140(u8*, s32) asm("func_00281140");
void func_0028fb68(s32, u32) asm("func_0028fb68");
s32 Jiminy_Init(u8, u8) asm("_ZN2Tz6Jiminy4InitEv");
// Moves the Customize page's party member selection forward or back (wrapping). When
// `apply` is set it stores it and shows the member's name. Returns the new index.
/*TARGET 00273de0*/
s32 Jiminy_Init(u8 fwd, u8 apply) asm("_ZN2Tz6Jiminy4InitEv");
s32 Jiminy_Init(u8 fwd, u8 apply)
{
    s32 cur = func_00257070(25);
    s32 n = func_00281100(cm_top_party_info);
    if (fwd) {
        cur++;
        if (!(cur < n)) cur = 0;
    } else {
        cur--;
        if (cur < 0) cur = n - 1;
    }
    if (apply) {
        func_00257050(25, cur, 0);
        func_0028fb68(1, func_00281140(cm_top_party_info, cur));
    }
    return cur;
}
}  // namespace n00273de0

// .rodata 0x3739e4-0x373b08: tables that old code reads as extern D_
extern const u32 R_003739e4[2] asm("D_003739e4") __attribute__((aligned(4))) = { 0x2, 0x1 };
extern const u32 R_003739ec[1] asm("D_003739ec") __attribute__((aligned(4))) = { 0x32 };
extern const u32 R_003739f0[2] asm("D_003739f0") __attribute__((aligned(4))) = { 0x31, 0x0 };
extern const u32 R_003739f8[4] asm("D_003739f8") __attribute__((aligned(4))) = { 0x1070108, 0xfa0106, 0xf8, 0x0 };
extern const u32 R_00373a08[4] asm("D_00373a08") __attribute__((aligned(4))) = { 0x119011a, 0x1150118, 0x114, 0x0 };
extern const u32 R_00373a18[4] asm("D_00373a18") __attribute__((aligned(4))) = { 0x8481847d, 0x84838482, 0x8484, 0x0 };
extern const u32 R_00373a28[2] asm("D_00373a28") __attribute__((aligned(4))) = { 0x847e847d, 0x8480847f };
extern const u32 R_00373a30[8] asm("cm_custom_type_table") __attribute__((aligned(4))) = { 0xc800c6, 0xbd00c7, 0xbe00bf, 0xb600b4, 0xa200b5, 0xa300a4, 0x9b0099, 0x9a };
extern const u32 R_00373a50[4] asm("D_00373a50") __attribute__((aligned(4))) = { 0xc500ce, 0xaa00bc, 0xa1, 0x0 };
extern const u32 R_00373a60[6] asm("D_00373a60") __attribute__((aligned(4))) = { 0xc100ca, 0xa600b8, 0xc9009d, 0xb700c0, 0x9c00a5, 0x0 };
extern const u32 R_00373a78[2] asm("cm_custom_indi_msg_ids") __attribute__((aligned(4))) = { 0x9df89df9, 0x0 };
extern const u32 R_00373a80[2] asm("D_00373a80") __attribute__((aligned(4))) = { 0x9dfa9dfb, 0x0 };
extern const u32 R_00373a88[2] asm("cm_custom_item_list_msg_ids") __attribute__((aligned(4))) = { 0x9dfc9dfd, 0x0 };
extern const u32 R_00373a90[2] asm("D_00373a90") __attribute__((aligned(4))) = { 0x9dfe9dff, 0x0 };
extern const u32 R_00373a98[2] asm("cm_custom_type_table0") __attribute__((aligned(4))) = { 0x20100, 0x0 };
extern const u32 R_00373aa0[2] asm("cm_custom_type_table1") __attribute__((aligned(4))) = { 0x20403, 0x0 };
extern const u32 R_00373aa8[2] asm("D_00373aa8") __attribute__((aligned(4))) = { 0x23242225, 0x0 };
extern const u32 R_00373ab0[12] asm("D_00373ab0") __attribute__((aligned(4))) = { 0x9e558486, 0x1d, 0x9e568487, 0x11d, 0x9e578488, 0x21d, 0x9e588489, 0x31d, 0x9e59848a, 0x41d, 0x9e5a848b, 0x51d };
extern const u32 R_00373ae0[6] asm("D_00373ae0") __attribute__((aligned(4))) = { 0x9e5b9e4e, 0x1a, 0x9e5c9e4f, 0x11b, 0x9e5d9e50, 0x21c };
extern const u32 R_00373af8[4] asm("D_00373af8") __attribute__((aligned(4))) = { 0x9e5e9e51, 0x1a, 0x9e5f9e52, 0x21c };

// 00273e88 (was gap, written for the unit): Jiminy menu: is entry k selectable in the current mode
namespace n00273e88 {
struct E8 { s16 id; s16 a; s16 b; s16 c; };
struct H8 { u8 p0[8]; E8 e[1]; };
extern u32 cm_top_party_info asm("cm_top_party_info");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern H8* cm_custom_work asm("cm_custom_work");
s32 GetMode(void) asm("_ZN2Tz8MenuBase7GetModeEv");
s32 GetPartyMax(u32) asm("_ZN2Tz9PartyInfo11GetPartyMaxEv");
s32 GetSelectPos(s32) asm("_ZN2Tz5CmTop12GetSelectPosEi");
s32 GetData(u32) asm("func_0028b040");
s32 Tz__CmCustom__CurPos2CustomType(s32) asm("Tz__CmCustom__CurPos2CustomType");
// Returns the customize data value for entry `k` of the camp menu Customize page for the
// selected party member.
s32 func_00273e88(s32 k) asm("func_00273e88");
s32 func_00273e88(s32 k)
{
    s32 r;
    s32 m = GetMode();
    if (m == 25) {
        r = 1;
    } else if (m == 26 || m == 27) {
        if (k == -11 || k == -10) {
            r = (GetPartyMax(cm_top_party_info) < 2) == 0;
        } else {
            r = 1;
            if (GetSelectPos(25)) {
                Tz__CmCustom__CurPos2CustomType(GetData(camp_menu_list_sel));
            } else {
                m = GetData(camp_menu_list_sel);
                if (Tz__CmCustom__CurPos2CustomType(m) == 1 && (k >= 0 || k == -6)) {
                    if (cm_custom_work->e[m].id == 24) r = 0;
                }
            }
        }
    } else {
        m = Tz__CmCustom__CurPos2CustomType(GetSelectPos(26));
        r = m != 0x21;
    }
    return r;
}
}  // namespace n00273e88
// 00273fa0: Jiminy menu init (mode 41; exit thread 0x274b40). The store order between the two Tz__MenuCursor__SetPri calls is the final
// order; the f20c/f21c objects are real new-expressions (their address highs are evaluated before the allocation calls).
namespace n00273fa0 {
struct Sys;
void scis_init_packet(void*) asm("scis_init_packet");
struct T32 { u8 d[32]; T32() { scis_init_packet(this); } ~T32() {} } __attribute__((aligned(16)));
void* operator new[](unsigned int, Sys*) asm("_Znaj");
struct Hp;
struct HpVt { void* (*alloc)(Hp*, u32, void*); void (*free)(Hp*, void*); };
struct Hp { HpVt* vt; };
struct Sys { u8 pad[20]; Hp* heap; };
struct Mm { u32 a; u32 b; };
extern u32 jiminy_world_no asm("jiminy_world_no");
extern s32 D_0035f13c asm("D_0035f13c");
extern u32 jiminy_wm_flags asm("jiminy_wm_flags");
extern s32 jiminy_parent_anim_mode asm("jiminy_parent_anim_mode");
extern u32 jiminy_item_image asm("jiminy_item_image");
extern u32 jiminy_item_seq asm("jiminy_item_seq");
extern u32 D_0035f150 asm("D_0035f150");
extern s8* jiminy_menu_info asm("jiminy_menu_info");
struct Cur;
extern Cur* jiminy_list_sel asm("jiminy_list_sel");
extern u32 jiminy_parent asm("jiminy_parent");
extern u32 D_0035f208 asm("D_0035f208");
extern u8* jiminy_main_frame asm("jiminy_main_frame");
extern u32 jiminy_layout asm("jiminy_layout");
struct Lst;
extern Lst* jiminy_scroll_bar asm("jiminy_scroll_bar");
struct IStat;
extern IStat* jiminy_light_cur asm("jiminy_light_cur");
extern void* jiminy_seq_tbl asm("jiminy_seq_tbl");
extern u8 jiminy_hide_cursor asm("jiminy_hide_cursor");
extern u8 jiminy_menu_hide_light_cursor asm("jiminy_menu_hide_light_cursor");
extern u8 D_0035f222 asm("D_0035f222");
extern T32* D_0035f224 asm("D_0035f224");
extern s8 D_0035f228 asm("D_0035f228");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern Hp* menu_allocator asm("menu_allocator");
extern Sys* dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_sprite_message_vtable[] asm("dk_sprite_message_vtable");
void func_00292540(void) asm("func_00292540");
void SetModeMax(s32, s32) asm("_ZN2Tz8MenuBase10SetModeMaxEii");
void Tz__CMData__FreeDataIdx(s32) asm("Tz__CMData__FreeDataIdx");
void Tz__CmComm__DataLoad(s32) asm("Tz__CmComm__DataLoad");
s32 GetPri(s32) asm("_ZN2Tz10MenuCursor6GetPriEi");
void Tz__MenuCursor__SetPri(s32, s32) asm("_Z22Tz__MenuCursor__SetPrijjjj");
void* Tz__Select__Alloc(s32) asm("Tz__Select__Alloc");
void select_init_with_tables(void*, s32, s32) asm("select_init_with_tables");
struct Cur { u8 d[56]; Cur(s32 a, s32 b) { select_init_with_tables(this, a, b); } static void* operator new(unsigned int n) { return Tz__Select__Alloc(n); } };
void Tz__ScrollBar__ctor(void*) asm("Tz__ScrollBar__ctor");
struct Lst { u8 d[52]; Lst() { Tz__ScrollBar__ctor(this); } static void* operator new(unsigned int n, Hp* h) { return h->vt->alloc(h, n, __builtin_return_address(0)); } };
struct IStat { u8 d[444]; IStat(); static void* operator new(unsigned int n, Hp* h, void* ra) { return h->vt->alloc(h, n, ra); } };
void ItemStatCtor(void*) asm("_ZN2Tz8ItemStatC1Ev");
inline IStat::IStat() { ItemStatCtor(this); }
Sys* LoadDataGetSystem(void) asm("func_00103570");
void* LoadDataAlloc(u32, Sys*) asm("func_001063c0");
void SeqCtor(u8*) asm("_ZN2YI8SEQUENCEC1Ev");
void func_0031a838(u8*) asm("func_0031a838");
void obj_11320_ctor(void*) asm("obj_11320_ctor");
u8* NewArr(u32, void*) asm("_Znaj");
s32 isMonochrome(void) asm("_ZN2dk10Monochrome12isMonochromeEv");
s8 dk__Monochrome__setType(s32) asm("dk__Monochrome__setType");
s32 Tz__CampMenu__GetJmStartMenu(void) asm("Tz__CampMenu__GetJmStartMenu");
s8 Tz__Jiminy__AreaWorld2JmWorld(u32) asm("Tz__Jiminy__AreaWorld2JmWorld");
void Tz__JmInfo__Init(void*) asm("Tz__JmInfo__Init");
void Tz__MenuBasic__StartFade(void (*)(void)) asm("Tz__MenuBasic__StartFade");
void func_002766c0(void) asm("func_002766c0");
void Tz__JmTreasure__Init(void) asm("Tz__JmTreasure__Init");
void Tz__JmNewInfo__Init(void) asm("Tz__JmNewInfo__Init");
void Tz__JmComplete__Init(void) asm("Tz__JmComplete__Init");
void Tz__JmWorldSel__Init(void) asm("Tz__JmWorldSel__Init");
void Tz__JmReport__Init(void) asm("Tz__JmReport__Init");
void func_00296fa0(void) asm("func_00296fa0");
void Tz__JmAlbum__Init(void) asm("Tz__JmAlbum__Init");
void Tz__JmCollection__Init(void) asm("Tz__JmCollection__Init");
void Tz__JmDic__CreateWork(void) asm("Tz__JmDic__CreateWork");
void Tz__JmAnsem__Init(void) asm("Tz__JmAnsem__Init");
void Tz__JmDiagram__Init(void) asm("Tz__JmDiagram__Init");
void Tz__JmBattle__Init(void) asm("Tz__JmBattle__Init");
void Tz__JmSynthe__Init(void) asm("Tz__JmSynthe__Init");
void Tz__JmMiniGame__Init(void) asm("Tz__JmMiniGame__Init");
void Tz__JmQuest__Init(void) asm("Tz__JmQuest__Init");
void Tz__JmPuzzle__Init(void) asm("Tz__JmPuzzle__Init");
void Tz__UnitLoad__Init(s32) asm("Tz__UnitLoad__Init");
void NextModeToMode(s32, s32) asm("func_00287bd0");
void SetState(s32) asm("_ZN2Tz8Selector8SetStateEi");
Mm* getMenuMode(void) asm("func_00103eb0");
void TASK_MANAGER__create_thread(u32, s32, s32, void (*)(void), s32) asm("TASK_MANAGER__create_thread");
void PauseThread(void) asm("Tz__Jiminy__PauseThread");
static inline void CtorA(u8* q) {
    ((DkSpriteMessage*)q)->sprite.flags = 0;
    *(u32*)q = (u32)dk_sprite_vtable;
    SeqCtor(q + 24);
    *(u32*)q = (u32)dk_sprite_message_vtable;
    ((DkSpriteMessage*)q)->text = 0;
}
static inline void CtorB1(u8* q, u32 f98) {
    *(u32*)q = f98;
    func_0031a838(q + 12);
    *(u32*)q = (u32)dk_sprite_vtable;
    SeqCtor(q + 24);
    ((DkSpriteMessage*)q)->text = 0;
    *(u32*)q = (u32)dk_sprite_message_vtable;
}
static inline void CtorB2(u8* q, u32 f98) {
    *(u32*)q = f98;
    func_0031a838(q + 12);
    *(u32*)q = (u32)dk_sprite_vtable;
    SeqCtor(q + 24);
    ((DkSpriteMessage*)q)->text = 0;
    *(u32*)q = (u32)dk_sprite_message_vtable;
}
static inline void CtorB3(u8* q, u32 f98) {
    *(u32*)q = f98;
    func_0031a838(q + 12);
    *(u32*)q = (u32)dk_sprite_vtable;
    SeqCtor(q + 24);
    *(u32*)q = (u32)dk_sprite_message_vtable;
    ((DkSpriteMessage*)q)->text = 0;
}
struct Q4 { u8 d[1872]; Q4() { u8* q = (u8*)this; u32 k98 = (u32)dk_obj2d_vtable; CtorA(q); CtorB1(q + 436, k98); CtorB2(q + 872, k98); CtorB3(q + 1308, k98); } static void* operator new(unsigned int n, Sys* s) { return LoadDataAlloc(n, s); } };
struct Big { u8 d[0x11320]; Big() { obj_11320_ctor(this); } static void* operator new(unsigned int n, Sys* s) { return LoadDataAlloc(n, s); } };
// Loads the camp menu data and starts the first page (probably on opening the
// pause menu): frees old data, loads the common data and sets monochrome mode
// and the Journal start page.
void func_00273fa0(void) asm("func_00273fa0");
void func_00273fa0(void) {
    s32 sel;
    s32 mode;
    func_00292540();
    SetModeMax(41, 3);
    Tz__CMData__FreeDataIdx(3);
    Tz__CmComm__DataLoad(3);
    D_0035f13c = GetPri(0);
    Tz__MenuCursor__SetPri(30065, -1);
    jiminy_scroll_bar = 0;
    jiminy_light_cur = 0;
    if (!(jiminy_wm_flags & 4)) jiminy_wm_flags = 0;
    jiminy_item_seq = 5;
    jiminy_parent_anim_mode = -1;
    jiminy_item_image = 0;
    D_0035f150 = 1;
    jiminy_layout = 0;
    jiminy_parent = 0;
    D_0035f208 = 0;
    Tz__MenuCursor__SetPri(30065, -1);
    jiminy_list_sel = new Cur(18, 1);
    jiminy_scroll_bar = new (menu_allocator) Lst;
    jiminy_light_cur = new (dk_obj2d_heap->heap, 0) IStat;
    jiminy_main_frame = (u8*)new (LoadDataGetSystem()) Q4;
    jiminy_menu_info = (s8*)LoadDataAlloc(4, LoadDataGetSystem());
    jiminy_seq_tbl = new (LoadDataGetSystem()) Big;
    D_0035f224 = new (LoadDataGetSystem()) T32[2];
    jiminy_menu_info[0] = -1;
    D_0035f228 = -1;
    if (isMonochrome()) D_0035f228 = dk__Monochrome__setType(0);
    tz_menu_priority = 30045;
    sel = Tz__CampMenu__GetJmStartMenu();
    if (sel < 0) sel = 0;
    jiminy_menu_info[2] = sel == 2;
    if (sel != 2) {
        s8* p = jiminy_menu_info;
        *p = Tz__Jiminy__AreaWorld2JmWorld(jiminy_world_no);
        if (jiminy_menu_info[0] < 0) sel = 0;
    }
    mode = 0;
    switch (sel) {
    case 0: jiminy_menu_info[0] = -1; break;
    case 1: mode = 2; break;
    case 2: mode = 1; jiminy_menu_info[0] = 19; break;
    case 3: mode = 11; break;
    }
    if (!(jiminy_wm_flags & 4)) {
        Tz__JmInfo__Init((void*)LoadDataGetSystem());
        D_0035f222 = 0;
    } else {
        D_0035f222 = 1;
        Tz__MenuBasic__StartFade(func_002766c0);
    }
    jiminy_hide_cursor = 0;
    jiminy_menu_hide_light_cursor = 0;
    Tz__JmTreasure__Init();
    Tz__JmNewInfo__Init();
    Tz__JmComplete__Init();
    Tz__JmWorldSel__Init();
    Tz__JmReport__Init();
    func_00296fa0();
    Tz__JmAlbum__Init();
    Tz__JmCollection__Init();
    Tz__JmDic__CreateWork();
    Tz__JmAnsem__Init();
    Tz__JmDiagram__Init();
    Tz__JmBattle__Init();
    Tz__JmSynthe__Init();
    Tz__JmMiniGame__Init();
    Tz__JmQuest__Init();
    Tz__JmPuzzle__Init();
    Tz__UnitLoad__Init(1);
    jiminy_menu_info[1] = 0;
    NextModeToMode(mode, 0);
    SetState(0);
    TASK_MANAGER__create_thread(getMenuMode()->b, 0, 2000, PauseThread, 4096);
}
}  // namespace n00273fa0
