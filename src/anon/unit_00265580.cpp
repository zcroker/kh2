/*
 * System overview: camp menu Status and Equipment top lists.
 * What it does in the game: the Status page of the pause menu (character sheet, top list with
 * "new" marks, help text, Ansem report mask, changing the selected character) and the top list
 * of the Equipment page (set up per mode, item info, fade out/leave).
 * Main classes: Tz::CmStat (AllocPlayerSheet/FreePlayerSheet, UpdateTopList/UpdateTopListNum/
 * UpdateTopNew/UpdateNew, UpdateHelpList/UpdateHelpMess, GetSelMsg, GetTopSelector, DrawUpdate,
 * FadeOutTopList); Tz::CmEquip (Init, SetupTop, UpdateTopList, FadeOutList/LeaveList).
 * Globals: the camp menu work at 0x373370/0x373380, camp_menu_lay/list_sel/scroll_bar.
 * Connections: Tz::CmTop (pad help, selector enable), Tz::CmNewFlg, Tz::CMenuHelp,
 * Tz::ItemInfo/ItemPicDraw, Tz::PartyInfo, Tz::CmTutorial, Tz::MenuCursor.
 */
// Linked unit 0x00265580-0x00267e00 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "unit_00265580_structs.hpp"
#include "../tozawa/help_gra.hpp"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../tozawa/cmenu_stat.hpp"
#include "../tozawa/cmenu_equip.hpp"
#include "../tozawa/cmenu_top.hpp"

// 00265580 (was src/anon/auto80_199_queue.cpp)
namespace n00265580 {
/*TARGET 00265580*/
// 0x00263db0: definition moved into src/anon/unit_002632d0.cpp

void Tz__CmStat__FadeOutTopList(void) asm("_Z26Tz__CmStat__FadeOutTopListv");
// 0x00263db0: definition moved into src/anon/unit_002632d0.cpp

void Tz__CmStat__FadeOutTopList(void) {
    u32 s0 = func_00257770();

    if (func_00287bc0() != 23) {
        return;
    }

    func_0028dac8(s0, 142);
    if (func_0028acb8(camp_menu_list_sel) == 0) {
        func_0028aa40(camp_menu_list_sel);
    }
}
}  // namespace n00265580

// 002655e8 (was src/anon/batch_w82.cpp)
namespace n002655e8 {
struct VObj82 { struct VT { void* f[8]; }* vt; };
extern u8* camp_menu_list_sel asm("camp_menu_list_sel");
static inline void VCall5_82(VObj82* o) { ((void (*)(VObj82*))o->vt->f[5])(o); }
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_0028acc8(u8*) asm("func_0028acc8");
void func_0028abe0(u8*) asm("func_0028abe0");
u8* func_00257770(void) asm("func_00257770");
void func_00139510(u8*) asm("func_00139510");
/*TARGET 002655e8*/
// 0x0025e370: definition moved into src/anon/unit_0025da20.cpp

void Tz__CmStat__LeaveTopList(void) asm("Tz__CmStat__LeaveTopList");
// 0x0025e370: definition moved into src/anon/unit_0025da20.cpp

void Tz__CmStat__LeaveTopList(void)
{
    u8* base = func_00257770();
    s32 i;
    if (dk_obj2d_is_registered(base)) func_00139510(base);
    for (i = 0; i < 20; i++) {
        u8* e = base + i * 436;
        TzCmStatMenu* m = (TzCmStatMenu*)e;
        if (dk_obj2d_is_registered((u8*)m->list_a)) VCall5_82((VObj82*)m->list_a);
        if (dk_obj2d_is_registered((u8*)m->list_b)) VCall5_82((VObj82*)m->list_b);
    }
    if (func_0028acc8(camp_menu_list_sel)) func_0028abe0(camp_menu_list_sel);
}
}  // namespace n002655e8

// 002656c0 (was src/anon/batch_w56.cpp)
namespace n002656c0 {
// Local type whose non-trivial destructor keeps gcc from emitting a sibling call.
struct NoTail { ~NoTail() {} };
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
// 002656c0
u8* func_00257770(void) asm("func_00257770");
void func_0028acc8(u32) asm("func_0028acc8");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
// Status menu: returns early when any of the top list rows is still on screen, otherwise
// refreshes the list selection.
/*TARGET 002656c0*/
void Tz__CmStat__isExistTopList(void) asm("Tz__CmStat__isExistTopList");
void Tz__CmStat__isExistTopList(void)
{
    NoTail g;
    u8* p = func_00257770();
    if (dk_obj2d_is_registered(p)) return;
    for (s32 i = 0; i < 20; i++) {
        if (dk_obj2d_is_registered(((TzCmStatMenu*)p)->list_a)) return;
        if (dk_obj2d_is_registered(((TzCmStatMenu*)p)->list_b)) return;
        p += 436;
    }
    func_0028acc8(camp_menu_list_sel);
}
}  // namespace n002656c0

// 00265740 (was src/anon/batch_w1581_g.cpp)
namespace n00265740 {
u32 func_00257770() asm("func_00257770");
u32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
/*TARGET 00265740*/
// 0x00262f58: definition moved into src/anon/unit_0025f6b8.cpp

s32 cmstat_is_top_list_seq_141(void) asm("cmstat_is_top_list_seq_141");
// 0x00262f58: definition moved into src/anon/unit_0025f6b8.cpp

s32 cmstat_is_top_list_seq_141(void) {
    u32 p = func_00257770();
    dk_obj2d_is_registered(p);
    return ((DkSprite*)p)->anim == 0x8D;
}
}  // namespace n00265740

// 00265780 (was src/anon/batch_w3.cpp)
namespace n00265780 {
u32 func_00257770() asm("func_00257770");
void func_0028da70(u32, u32) asm("func_0028da70");
/*TARGET 00265780*/
void cmstat_set_top_list_seq_141() asm("cmstat_set_top_list_seq_141");
void cmstat_set_top_list_seq_141() { func_0028da70(func_00257770(), 141); }
}  // namespace n00265780

// 002657a8 (was src/anon/batch_w8010.cpp)
namespace n002657a8 {
// ---- 002657a8
struct Rec { u16 id; u16 x; s16 idx; };
struct Row { Rec r[10]; };
struct Elem { u8 pad[0x18]; u8 sub[0x180]; s32 v; u8 pad2[0x18]; };
struct Big { u8 pad[0x3610]; Elem e[20]; };
struct Info { u8 pad[0x18]; u32 mask; };
struct Tex { s16 h; s16 pad; };
Big* func_00257770(void) asm("func_00257770");
void memset(void*, s32, s32) asm("memset");
void func_00138c10(Elem*, s32) asm("func_00138c10");
void func_00138c68(Elem*, s32, s32) asm("func_00138c68");
s32 func_0023aa98(void*) asm("func_0023aa98");
s32 func_0023aa78(void*) asm("func_0023aa78");
s32 YS__MESSAGE__Get(u16) asm("YS__MESSAGE__Get");
s32 func_0028b040(s32) asm("func_0028b040");
u32 cmstat_mask_nth_set_bit(s32) asm("cmstat_mask_nth_set_bit");
void cmstat_set_top_row_mask(u32) asm("cmstat_set_top_row_mask");
void Tz__CmStat__UpdateTopListNum(void) asm("Tz__CmStat__UpdateTopListNum");
extern s32 D_0035ef6c asm("D_0035ef6c");
extern s32 camp_menu_list_sel asm("camp_menu_list_sel");
extern u8* cm_stat_work asm("cm_stat_work");
extern Tex D_00373500[] asm("D_00373500");
extern Row D_00373530[2] asm("D_00373530");
extern Row D_003735a8[2] asm("D_003735a8");
extern Row D_00373620[2] asm("D_00373620");
// Refreshes the camp menu Status top list: clears it, sets the row mask for the page
// mode and fills each shown row with its text and numbers.
/*TARGET 002657a8*/
void Tz__CmStat__UpdateTopList(void) asm("Tz__CmStat__UpdateTopList");
void Tz__CmStat__UpdateTopList(void) {
    Big* b = func_00257770();
    s32 i;
    Row* tbl[2] = { 0, 0 };
    memset(cm_stat_work + 0x524, 0, 0x280);
    Elem* e = b->e;
    for (i = 19; i >= 0; i--) {
        func_00138c10(e, D_0035ef6c);
        e->v = 0;
        e++;
    }
    u32 t = cmstat_mask_nth_set_bit(func_0028b040(camp_menu_list_sel));
    cmstat_set_top_row_mask(t);
    switch (t) {
    case 0: case 7: case 8: case 9:
        for (i = 0; i < 2; i++) tbl[i] = &D_00373530[i];
        break;
    case 1: case 2: case 3: case 4: case 5:
        for (i = 0; i < 2; i++) tbl[i] = &D_003735a8[i];
        break;
    case 6:
        for (i = 0; i < 2; i++) tbl[i] = &D_00373620[i];
        break;
    }
    Row** tp = tbl;
    s32 off = 0;
    for (i = 0; i < 2; i++, tp++, off += 10 * sizeof(Elem)) {
        s32 cnt = 0;
        for (s32 j = 0; j < 10; j++) {
            if (((Info*)cm_stat_work)->mask & (1 << (i * 10 + j))) {
                Elem* o = &((Big*)(off + (u32)b))->e[j];
                func_00138c10(o, D_00373500[(*tp)->r[j].idx].h);
                s32 a = func_0023aa98(o->sub);
                func_00138c68(o, i * a, cnt * func_0023aa78(o->sub));
                cnt++;
                o->v = YS__MESSAGE__Get((*tp)->r[j].id);
            }
        }
    }
    Tz__CmStat__UpdateTopListNum();
}
}  // namespace n002657a8

// 00265a30 (was src/anon/auto80_199_queue.cpp)
namespace n00265a30 {
// Status page: when in mode 24, fades out the list frame (sequence 322) and both the
// list and sub select lists.
/*TARGET 00265a30*/
void cmstat_fade_out_list_all(void) asm("_Z24cmstat_fade_out_list_allv");
void cmstat_fade_out_list_all(void) {
    u32 s0 = func_00257770();

    if (func_00287bc0() != 24) {
        return;
    }

    func_0028dac8(s0, 322);

    if (func_0028acb8(camp_menu_list_sel) == 0) {
        func_0028aa40(camp_menu_list_sel);
    }

    if (func_0028acb8(camp_menu_sub_sel) == 0) {
        func_0028aa40(camp_menu_sub_sel);
    }
}
}  // namespace n00265a30

// 00265ab8 (was src/anon/batch_w90.cpp)
namespace n00265ab8 {
struct VObj { void** vt; };
s32 func_0028acc8(void*) asm("func_0028acc8");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
// 00256f18
extern void* camp_menu_list_sel asm("camp_menu_list_sel");
extern void* camp_menu_sub_sel asm("camp_menu_sub_sel");
// 0x0025d918: definition moved into src/anon/unit_002588e8.cpp

// 00265ab8: stop every active effect slot.
typedef void (*VoidFn)(void*);
static inline void StopIfActive(VObj* o) { if (dk_obj2d_is_registered(o)) ((VoidFn)o->vt[5])(o); }
u8* func_00257770(void) asm("func_00257770");
void func_00139510(void*) asm("func_00139510");
void func_0028abe0(void*) asm("func_0028abe0");
// Closes the status page list rows and its selection lists.
/*TARGET 00265ab8*/
void cmstat_leave_list_all(void) asm("cmstat_leave_list_all");
void cmstat_leave_list_all(void)
{
    u8* w = func_00257770();
    if (dk_obj2d_is_registered(w)) func_00139510(w);
    u8* p = w;
    for (s32 i = 19; i >= 0; i--) {
        StopIfActive((VObj*)((TzCmStatMenu*)p)->list_b);
        p += 436;
    }
    if (func_0028acc8(camp_menu_list_sel)) func_0028abe0(camp_menu_list_sel);
    if (func_0028acc8(camp_menu_sub_sel)) func_0028abe0(camp_menu_sub_sel);
}
}  // namespace n00265ab8

// 00265b88 (was src/anon/batch_wcx2.cpp)
namespace n00265b88 {
// 0x001c0150: definition moved into src/anon/unit_001bff88.cpp

// ---- 00265b88
u8* func_00257770_5b88() asm("func_00257770");
s32 func_00139d78_5b88(u8*) asm("dk_obj2d_is_registered");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern u32 camp_menu_sub_sel asm("camp_menu_sub_sel");
s32 func_0028acc8(u32) asm("func_0028acc8");
struct NoTail_00265b88 { ~NoTail_00265b88() {} };
// Status menu: tests in turn whether the base sprite, any of its 20 list rows, the list selection
// or the sub selection is still on screen, stopping at the first that is (the result is left in
// the return register).
/*TARGET 00265b88*/
void cmstat_is_exist_list_all() asm("cmstat_is_exist_list_all");
void cmstat_is_exist_list_all() {
    NoTail_00265b88 nt;
    u8* o = func_00257770_5b88();
    if (func_00139d78_5b88(o)) return;
    o += 24304;
    for (s32 i = 0; i < 20; i++, o += 436) {
        if (func_00139d78_5b88(o)) return;
    }
    if (func_0028acc8(camp_menu_list_sel)) return;
    func_0028acc8(camp_menu_sub_sel);
}
}  // namespace n00265b88

// 00265c10 (was src/anon/batch_w1581_g.cpp)
namespace n00265c10 {
u32 func_00257770() asm("func_00257770");
u32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
// Returns 1 when the status page list sprite is playing animation 321.
/*TARGET 00265c10*/
s32 cmstat_is_list_seq_321(void) asm("cmstat_is_list_seq_321");
s32 cmstat_is_list_seq_321(void) {
    u32 p = func_00257770();
    dk_obj2d_is_registered(p);
    return ((DkSprite*)p)->anim == 0x141;
}
}  // namespace n00265c10

// 00265c50 (was src/anon/batch_w4.cpp)
namespace n00265c50 {
void* func_00257770(void) asm("func_00257770");
void func_0028da70(void*, s32) asm("func_0028da70");
/*TARGET 00265c50*/
void cmstat_set_list_seq_321(void) asm("cmstat_set_list_seq_321");
void cmstat_set_list_seq_321(void) {
    func_0028da70(func_00257770(), 321);
}
}  // namespace n00265c50

// 00265c78 (was src/anon/batch_w3709_g.cpp)
namespace n00265c78 {
u8* func_001058e8() asm("func_001058e8");
s32 func_00287bc0() asm("func_00287bc0");
s32 func_0028b040(u32) asm("func_0028b040");
u32 cmstat_mask_nth_set_bit(s32) asm("cmstat_mask_nth_set_bit");
u32 func_00257070(s32) asm("func_00257070");
u8* func_00281180(u32, s32) asm("func_00281180");
s32 YS__MESSAGE__Sprintf(u8*, const char*, ...) asm("YS__MESSAGE__Sprintf");
s32 YS__PARTRAM__get_next_exp(u32, u32) asm("YS__PARTRAM__get_next_exp");
u8 cmstat_sum_sheet_item_field7(s32) asm("cmstat_sum_sheet_item_field7");
u8* YS__SAVERAM_BATTLE__get_formram(u8*, u32) asm("YS__SAVERAM_BATTLE__get_formram");
u8 YS__FORM_LEVEL__get_total_exp(u32, u8*) asm("YS__FORM_LEVEL__get_total_exp");
u8* form_level_get_entry(u32, u8*) asm("form_level_get_entry");
u8 YS__FORM_LEVEL__GetSummonExp() asm("YS__FORM_LEVEL__GetSummonExp");
u8* YS__FORM_LEVEL__GetSummonTable() asm("YS__FORM_LEVEL__GetSummonTable");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern u32 cm_top_party_info asm("cm_top_party_info");
extern u8* cm_stat_work asm("cm_stat_work");
extern "C" const s32 D_0037336c = 100;  // .rodata word no code loads
extern const char str_d_cm_stat[8] asm("str_d_cm_stat") __attribute__((aligned(4))) = "%d";
extern const char str_d_slash_d_cm_stat[8] asm("str_d_slash_d_cm_stat") __attribute__((aligned(4))) = "%d/%d";
extern const char str_d_percent_cm_stat[8] asm("str_d_percent_cm_stat") __attribute__((aligned(4))) = "%d%%";
// Refreshes the numbers on the Status page for the chosen member: level, HP,
// MP, AP, strength, defence, experience to next level and Drive form levels.
/*TARGET 00265c78*/
void Tz__CmStat__UpdateTopListNum(void) asm("Tz__CmStat__UpdateTopListNum");
void Tz__CmStat__UpdateTopListNum(void) {
    u8* sv;
    u32 v;
    s32 d;
    u8 lv;
    u8* nx;
    sv = func_001058e8() + 0x24F0;
    if (func_00287bc0() == 23) v = cmstat_mask_nth_set_bit(func_0028b040(camp_menu_list_sel));
    else v = func_00257070(23);
    switch (v) {
    case 0: case 7: case 8: case 9: {
        s32 k = v ? v - 6 : 0;
        u8* o;
        if (v) o = func_00281180(cm_top_party_info, k);
        else o = *(u8**)cm_stat_work;
        YsSheet* sh = (YsSheet*)o;
        YS__MESSAGE__Sprintf(cm_stat_work + 0x524, str_d_cm_stat, sh->partram_bytes[0xF]);
        YS__MESSAGE__Sprintf(cm_stat_work + 0x544, str_d_cm_stat, ((YsSaveBattle*)sv)->exp);
        u32 y = sh->part_id;
        YS__MESSAGE__Sprintf(cm_stat_work + 0x564, str_d_cm_stat, YS__PARTRAM__get_next_exp((u32)sh->partram, y));
        { s32 b = sh->max_hp; YS__MESSAGE__Sprintf(cm_stat_work + 0x584, str_d_slash_d_cm_stat, sh->hp, b); }
        YS__MESSAGE__Sprintf(cm_stat_work + 0x5A4, str_d_slash_d_cm_stat, sh->mp, sh->max_mp);
        YS__MESSAGE__Sprintf(cm_stat_work + 0x5C4, str_d_slash_d_cm_stat, cmstat_sum_sheet_item_field7(k), sh->ap);
        YS__MESSAGE__Sprintf(cm_stat_work + 0x664, str_d_cm_stat, sh->attack);
        YS__MESSAGE__Sprintf(cm_stat_work + 0x684, str_d_cm_stat, sh->wisdom);
        YS__MESSAGE__Sprintf(cm_stat_work + 0x6A4, str_d_cm_stat, sh->defence);
        YS__MESSAGE__Sprintf(cm_stat_work + 0x6C4, str_d_percent_cm_stat, 100 - o[0x1A9]);
        YS__MESSAGE__Sprintf(cm_stat_work + 0x6E4, str_d_percent_cm_stat, 100 - o[0x1AA]);
        YS__MESSAGE__Sprintf(cm_stat_work + 0x704, str_d_percent_cm_stat, 100 - o[0x1AB]);
        YS__MESSAGE__Sprintf(cm_stat_work + 0x724, str_d_percent_cm_stat, 100 - o[0x1AC]);
        if (v == 0) {
            if (((TzCmStatWork*)cm_stat_work)->mask & 0x40) YS__MESSAGE__Sprintf(cm_stat_work + 0x5E4, str_d_slash_d_cm_stat, sh->drive_count, sh->drive_count_max);
            if (((TzCmStatWork*)cm_stat_work)->mask & 0x80) YS__MESSAGE__Sprintf(cm_stat_work + 0x604, str_d_cm_stat, ((YsSaveBattle*)sv)->field_1210);
            if (((TzCmStatWork*)cm_stat_work)->mask & 0x20000) YS__MESSAGE__Sprintf(cm_stat_work + 0x744, str_d_cm_stat, YS__SAVERAM_BATTLE__get_formram(sv, 1)[2]);
            if (((TzCmStatWork*)cm_stat_work)->mask & 0x100) YS__MESSAGE__Sprintf(cm_stat_work + 0x624, str_d_cm_stat, YS__SAVERAM_BATTLE__get_formram(sv, 2)[2]);
            if (((TzCmStatWork*)cm_stat_work)->mask & 0x40000) YS__MESSAGE__Sprintf(cm_stat_work + 0x764, str_d_cm_stat, YS__SAVERAM_BATTLE__get_formram(sv, 3)[2]);
            if (((TzCmStatWork*)cm_stat_work)->mask & 0x200) YS__MESSAGE__Sprintf(cm_stat_work + 0x644, str_d_cm_stat, YS__SAVERAM_BATTLE__get_formram(sv, 4)[2]);
            if (((TzCmStatWork*)cm_stat_work)->mask & 0x80000) YS__MESSAGE__Sprintf(cm_stat_work + 0x784, str_d_cm_stat, YS__SAVERAM_BATTLE__get_formram(sv, 5)[2]);
        }
        break;
    }
    case 1: case 2: case 3: case 4: case 5: {
        u8* o = ((u8**)cm_stat_work)[v];
        u8* inf = YS__SAVERAM_BATTLE__get_formram(sv, v);
        d = 0;
        YS__MESSAGE__Sprintf(cm_stat_work + 0x524, str_d_cm_stat, lv = inf[2]);
        YS__MESSAGE__Sprintf(cm_stat_work + 0x544, str_d_cm_stat, YS__FORM_LEVEL__get_total_exp(v, inf));
        nx = form_level_get_entry(v, inf);
        if (nx) d = ((YsFormLevelEntry*)nx)->exp - ((YsFormRam*)inf)->exp;
        YS__MESSAGE__Sprintf(cm_stat_work + 0x564, str_d_cm_stat, d);
        YS__MESSAGE__Sprintf(cm_stat_work + 0x584, str_d_cm_stat, lv + 2);
        YS__MESSAGE__Sprintf(cm_stat_work + 0x664, str_d_cm_stat, ((YsSheet*)o)->attack);
        YS__MESSAGE__Sprintf(cm_stat_work + 0x684, str_d_cm_stat, ((YsSheet*)o)->wisdom);
        YS__MESSAGE__Sprintf(cm_stat_work + 0x6A4, str_d_cm_stat, ((YsSheet*)o)->defence);
        YS__MESSAGE__Sprintf(cm_stat_work + 0x6C4, str_d_percent_cm_stat, 100 - o[0x1A9]);
        YS__MESSAGE__Sprintf(cm_stat_work + 0x6E4, str_d_percent_cm_stat, 100 - o[0x1AA]);
        YS__MESSAGE__Sprintf(cm_stat_work + 0x704, str_d_percent_cm_stat, 100 - o[0x1AB]);
        YS__MESSAGE__Sprintf(cm_stat_work + 0x724, str_d_percent_cm_stat, 100 - o[0x1AC]);
        break;
    }
    case 6: {
        d = 0;
        func_00281180(cm_top_party_info, 0);
        lv = ((YsSaveBattle*)sv)->summon_level;
        YS__MESSAGE__Sprintf(cm_stat_work + 0x524, str_d_cm_stat, lv);
        YS__MESSAGE__Sprintf(cm_stat_work + 0x544, str_d_cm_stat, YS__FORM_LEVEL__GetSummonExp());
        nx = YS__FORM_LEVEL__GetSummonTable();
        if (nx) d = ((YsFormLevelEntry*)nx)->exp - ((YsSaveBattle*)sv)->summon_exp;
        YS__MESSAGE__Sprintf(cm_stat_work + 0x564, str_d_cm_stat, d);
        YS__MESSAGE__Sprintf(cm_stat_work + 0x584, str_d_cm_stat, lv + 2);
        break;
    }
    }
}
}  // namespace n00265c78

// 00266248 (was src/anon/batch_w3728_g.cpp)
namespace n00266248 {
u32 func_00257770() asm("func_00257770");
u32 func_00257070(s32) asm("func_00257070");
u32 func_002891b8(u32, s32) asm("func_002891b8");
s32 YS__MESSAGE__Get(u32) asm("YS__MESSAGE__Get");
void anim_copy4(u32, s32, s16*, s16*) asm("anim_copy4");
void func_00138c10(u32, s32) asm("func_00138c10");
void func_00138c68(u32, s32, s32) asm("func_00138c68");
s32 func_0023aa78(u32) asm("func_0023aa78");
s32 func_0023aa98(u32) asm("func_0023aa98");
void func_0028dcc0(u32, u32) asm("func_0028dcc0");
s32 Tz__CmNewFlg__isStatNew(s32) asm("Tz__CmNewFlg__isStatNew");
s32 cmnew_entry_is_seen(s32) asm("cmnew_entry_is_seen");
enum Slot { SLOT0 };
struct Item6 { u16 id; u16 pad; s16 c; };
struct Col4 { u16 a; u16 v; };
extern Item6 D_00373530[] asm("D_00373530");
extern Item6 D_003735a8[] asm("D_003735a8");
extern Item6 D_00373620[] asm("D_00373620");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern u32 camp_menu_sub_sel asm("camp_menu_sub_sel");
extern u32 cm_stat_work asm("cm_stat_work");
extern s32 D_0035ef6c asm("D_0035ef6c");
extern s32 D_003734f8 asm("D_003734f8");
extern s32 D_003734fc asm("D_003734fc");
extern Col4 D_00373500[] asm("D_00373500");
// The item's +0x198 word is written through a union: such a store may alias anything, so the
// reload of the spilled table cursor is ordered after it (as in the original).
union Tex { u32 v; void* p; };
// Refreshes the help list rows on the Status page: texts and "new" marks for
// each stat line.
/*TARGET 00266248*/
void Tz__CmStat__UpdateHelpList(void) asm("Tz__CmStat__UpdateHelpList");
void Tz__CmStat__UpdateHelpList(void) {
    s16 cols[4];
    u32 tbl[2];
    u32 kind;
    u32 base;
    u32* pt;
    s32 i;
    base = func_00257770();
    *(u64*)tbl = 0;
    kind = func_00257070(23);
    switch (kind) {
    case 0: case 7: case 8: case 9:
        for (i = 0; i < 2; i++) tbl[i] = (u32)(D_00373530 + i * 10);
        break;
    case 1: case 2: case 3: case 4: case 5:
        for (i = 0; i < 2; i++) tbl[i] = (u32)(D_003735a8 + i * 10);
        break;
    case 6:
        for (i = 0; i < 2; i++) tbl[i] = (u32)(D_00373620 + i * 10);
        break;
    }
    pt = tbl;
    for (i = 0; i < 2; i++, pt++) {
        u32 sel = i ? camp_menu_sub_sel : camp_menu_list_sel;
        s32 n = 0;
        s32 j;
        for (j = 0; j < 10; j++) {
            s32 idx = i * 10 + j;
            if (((TzCmStatWork*)cm_stat_work)->mask & (1 << idx)) {
                u32 t;   // one scratch variable: first the item's sub-object, later the stat slot
                u32 item = func_002891b8(sel, n);
                ((Tex*)&((DkSpriteMessage*)item)->text)->v = YS__MESSAGE__Get(((Item6*)*pt)[j].id);
                s32 k;
                for (k = 0; k < 4; k++) cols[k] = D_00373500[((Item6*)*pt)[j].c].v;
                anim_copy4(sel, n, cols, cols);
                func_00138c10(item, cols[0]);
                t = item + 0x18;
                s32 y = func_0023aa98(t);
                func_00138c68(item, i * y, n * func_0023aa78(t));
                func_0028dcc0(base + idx * 0x1B4 + 0x5EF0, item);
                u32 fade = base + idx * 0x198 + 0x87D0;
                func_0028dcc0(fade, item);
                func_00138c10(fade, D_0035ef6c);
                if (i != 0 && kind == 6) {
                    switch ((Slot)idx) {
                    case 10: t = 5; break;
                    case 11: t = 6; break;
                    case 12: t = 7; break;
                    default: t = 8; break;
                    }
                    if (Tz__CmNewFlg__isStatNew(t)) {
                        func_00138c10(base + idx * 0x198 + 0x87D0, cmnew_entry_is_seen(t) ? D_003734fc : D_003734f8);
                    }
                }
                n++;
            }
        }
        for (j = n; j < 10; j++) {
            u32 item = func_002891b8(sel, j);
            func_00138c10(item, D_0035ef6c);
            ((DkSpriteMessage*)item)->text = 0;
        }
        for (j = 0; j < 10; j++) {
            if (!(((TzCmStatWork*)cm_stat_work)->mask & (1 << (i * 10 + j)))) {
                u32 spriteMessage = base + (i * 10 + j) * 0x1B4 + 0x5EF0;
                u32 p2 = base + (i * 10 + j) * 0x198 + 0x87D0;
                func_00138c10(spriteMessage, D_0035ef6c);
                ((DkSpriteMessage*)spriteMessage)->text = 0;
                u32 item = func_002891b8(sel, j);
                func_0028dcc0(spriteMessage, item);
                func_0028dcc0(p2, item);
            }
        }
    }
}
}  // namespace n00266248

// 00266678 (was src/anon/batch_w1587_g.cpp)
namespace n00266678 {
void Tz__CmStat__UpdateTopList(void) asm("Tz__CmStat__UpdateTopList");
void Tz__CmStat__UpdateNew(void) asm("Tz__CmStat__UpdateNew");
void Tz__CmStat__UpdateHelpMess(void) asm("Tz__CmStat__UpdateHelpMess");
// Status page draw update: refreshes the top list on page 23, the "new" marks and the help text.
/*TARGET 00266678*/
void Tz__CmStat__DrawUpdate(u32 a0, s32 menuId) asm("Tz__CmStat__DrawUpdate");
void Tz__CmStat__DrawUpdate(u32 a0, s32 menuId) {
    if (menuId == 23) Tz__CmStat__UpdateTopList();
    Tz__CmStat__UpdateNew();
    Tz__CmStat__UpdateHelpMess();
}
}  // namespace n00266678

// 002666a8 (was src/anon/perm_002666a8.cpp)
namespace n002666a8 {
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef signed int s32;
struct W1610Ent
{
  u16 a;
  u16 b;
  u16 c;
};
struct W1610Mn
{
  u8 pad[0x20];
  s8 mode;
  u8 pad2[0x7a4 - 0x21];
  u8 buf[160];
};
extern W1610Mn *cm_stat_work asm("cm_stat_work");
extern s32 camp_menu_list_sel asm("camp_menu_list_sel");
extern s32 cm_top_party_info asm("cm_top_party_info");
extern u16 D_00373518[] asm("D_00373518");
extern W1610Ent D_00373530[][10] asm("D_00373530");
extern W1610Ent D_003735a8[][10] asm("D_003735a8");
extern W1610Ent D_00373620[][10] asm("D_00373620");
extern u16 D_00373698[] asm("D_00373698");
extern u16 D_003736a0[] asm("D_003736a0");
extern u16 D_003736a8[] asm("D_003736a8");
extern u16 D_003736b0[] asm("D_003736b0");
extern u16 D_003736b8[] asm("D_003736b8");
s32 func_00287bc0(void) asm("func_00287bc0");
void memset(void *, s32, s32) asm("memset");
s32 func_0028b040(s32) asm("func_0028b040");
u32 cmstat_mask_nth_set_bit(s32) asm("cmstat_mask_nth_set_bit");
s32 YS__MESSAGE__Get(u16) asm("YS__MESSAGE__Get");
s32 func_00281140(s32, s32) asm("func_00281140");
s32 message_format(s32, void *, s32, s32) asm("message_format");
void func_00192b30(s32) asm("func_00192b30");
void func_00192c90(s32, void *) asm("func_00192c90");
void Tz__CMenuHelp__Create_2(void *, s32) asm("Tz__CMenuHelp__Create_2");
s32 global_ptr_by_flag32(void) asm("global_ptr_by_flag32");
u32 func_00257070(s32) asm("func_00257070");
s32 find_free_bit_index(s32) asm("find_free_bit_index");
void func_00263a58(u16, s32) asm("func_00263a58");
// Updates the help text at the bottom of the Status page for the item under the
// cursor.
/*TARGET 002666a8*/
void Tz__CmStat__UpdateHelpMess(void) asm("Tz__CmStat__UpdateHelpMess");
void Tz__CmStat__UpdateHelpMess(void)
{
  s32 new_var;
  W1610Ent *tab = 0;
  s32 obj;
  u32 st = func_00287bc0();
  memset(cm_stat_work->buf, 0, 160);
  if (st == 23)
  {
    u32 v = cmstat_mask_nth_set_bit(func_0028b040(camp_menu_list_sel));
    u16 id = D_00373518[v];
    switch (v)
    {
      case 0:
      {
        ;
        func_00192b30(message_format(YS__MESSAGE__Get(id), cm_stat_work->buf, 160, func_00281140(cm_top_party_info, 0)));
        break;
      }

      case 1:

      case 2:

      case 3:

      case 4:

      case 5:

      case 6:
        func_00192c90(YS__MESSAGE__Get(id), cm_stat_work->buf);
        break;

      case 7:

      case 8:

      case 9:
      {
        obj = v - 6;
        st = YS__MESSAGE__Get(id);
        func_00192b30(message_format(st, cm_stat_work->buf, 160, func_00281140(cm_top_party_info, obj)));
        break;
      }

    }

    Tz__CMenuHelp__Create_2(cm_stat_work->buf, 1);
    return;
  }
  obj = func_0028b040(global_ptr_by_flag32());
  st = func_00257070(23);
  switch (st)
  {
    case 0:

    case 7:

    case 8:

    case 9:
      tab = D_00373530[cm_stat_work->mode];
      break;

    case 1:

    case 2:

    case 3:

    case 4:

    case 5:
      tab = D_003735a8[cm_stat_work->mode];
      break;

    case 6:
      tab = D_00373620[cm_stat_work->mode];
      break;

  }

  s32 r = find_free_bit_index(obj);
  obj = r;
  if (cm_stat_work->mode)
  {
    obj = r - 10;
  }
  u16 id = tab[obj].b;
  new_var = r;
  if (((st - 1) < 5) && (((u32) new_var) < 4))
  {
    u16 *t = 0;
    switch (st)
    {
      case 1:
        t = D_00373698;
        break;

      case 2:
        t = D_003736a0;
        break;

      case 3:
        t = D_003736a8;
        break;

      case 4:
        t = D_003736b0;
        break;

      case 5:
        t = D_003736b8;
        break;

    }

    switch (r)
    {
      case 0:
        obj = 0;
        break;

      case 1:
        obj = 1;
        break;

      case 2:
        obj = 2;
        break;

      case 3:
        obj = 3;
        break;

    }

    id = t[obj];
  }
  func_00263a58(id, 1);
}
}  // namespace n002666a8

// 00266988 (was src/anon/batch_w1603.cpp)
namespace n00266988 {
// ---- 00266988: menu panel highlight for the current entry (mode 23 = list, else sub-panel)
enum E00266988 { E00266988_0 };
u32 func_00257770() asm("func_00257770");
s32 func_00287bc0() asm("func_00287bc0");
s32 func_0028b040(u32) asm("func_0028b040");
u32 cmstat_mask_nth_set_bit(s32) asm("cmstat_mask_nth_set_bit");
s32 func_00257070(s32) asm("func_00257070");
u32 global_ptr_by_flag32() asm("global_ptr_by_flag32");
s32 find_free_bit_index(s32) asm("find_free_bit_index");
s32 Tz__CmNewFlg__isStatNew(s32) asm("Tz__CmNewFlg__isStatNew");
void cmnewflg_set_sram_bit_204(s32) asm("cmnewflg_set_sram_bit_204");
s32 cmnew_entry_is_seen(s32) asm("cmnew_entry_is_seen");
void func_00138c10(u32, s32) asm("func_00138c10");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern s32 D_003734f8 asm("D_003734f8");
extern s32 D_003734fc asm("D_003734fc");
// Updates the "new" marks on the camp menu Status page: checks each party member's stat
// flags and sets the new bits that were not seen yet.
/*TARGET 00266988*/
void Tz__CmStat__UpdateNew(void) asm("Tz__CmStat__UpdateNew");
void Tz__CmStat__UpdateNew(void) {
    u32 base = func_00257770();
    s32 mode = func_00287bc0();
    s32 v = func_0028b040(camp_menu_list_sel);
    u32 tgt;
    s32 k, n;
    if (mode == 23) {
        tgt = camp_menu_list_sel;
        switch (cmstat_mask_nth_set_bit(v)) {
        case 1: k = 0; break;
        case 2: k = 1; break;
        case 3: k = 2; break;
        case 4: k = 3; break;
        case 5: k = 4; break;
        default: return;
        }
    } else {
        v = func_00257070(23);
        if (v != 6) return;
        tgt = global_ptr_by_flag32();
        if (tgt == camp_menu_list_sel) return;
        switch ((E00266988)find_free_bit_index(func_0028b040(tgt))) {
        case 10: k = 5; break;
        case 11: k = 6; break;
        case 12: k = 7; break;
        default: k = 8; break;
        }
    }
    if (Tz__CmNewFlg__isStatNew(k) == 0) return;
    cmnewflg_set_sram_bit_204(k);
    if (cmnew_entry_is_seen(k) != 0) k = D_003734fc;
    else k = D_003734f8;
    if (mode == 23 || v == 6) {
        s32 i = func_0028b040(tgt);
        if (mode != 23) i = find_free_bit_index(i);
        func_00138c10(base + i * 0x198 + 0x87D0, k);
    }
}
}  // namespace n00266988

// 00266b58 (was src/anon/batch_w1592.cpp)
namespace n00266b58 {
// 0x002593b8: definition moved into src/anon/unit_002588e8.cpp


s32 func_00287bc0(void) asm("func_00287bc0");
u32 func_00257070(s32) asm("func_00257070");
s32 Tz__CmNewFlg__isStatNew(s32) asm("Tz__CmNewFlg__isStatNew");
void cmnewflg_set_sram_bit_204(s32) asm("cmnewflg_set_sram_bit_204");
// Marks the status page entry under the cursor as seen.
/*TARGET 00266b58*/
void Tz__CmStat__UpdateTopNew(void) asm("Tz__CmStat__UpdateTopNew");
void Tz__CmStat__UpdateTopNew(void) {
    s32 n;
    if (func_00287bc0() != 24) return;
    switch (func_00257070(23)) {
    case 1: n = 0; break;
    case 2: n = 1; break;
    case 3: n = 2; break;
    case 4: n = 3; break;
    case 5: n = 4; break;
    default: return;
    }
    if (Tz__CmNewFlg__isStatNew(n)) cmnewflg_set_sram_bit_204(n);
}
}  // namespace n00266b58

// 00266c00 (was src/anon/auto80_199_queue.cpp)
namespace n00266c00 {
extern const u16 D_00373470_def[4] asm("D_00373470") __attribute__((aligned(4))) = { 0x19, 0x9f, 0xa0, 0x17f };
// Returns a bit mask of which of the four tracked Ansem report related items are owned.
/*TARGET 00266c00*/
u32 cmstat_ansem_report_mask(void) asm("_Z24cmstat_ansem_report_maskv");
u32 cmstat_ansem_report_mask(void) {
    s32 s0 = 0;
    u32 result = 0;

    while (s0 < 4) {
        if (func_001a3570((u32)D_00373470[s0]) != 0) {
            result |= (1u << s0);
        }
        s0 += 1;
    }

    return result;
}
}  // namespace n00266c00

// 00266c70 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n00266c70 {
u32 party_member_has_item_stock(u32, u32, u32, u32) asm("_Z27party_member_has_item_stockjjjj");
/*TARGET 00266c70*/
// 0x002631d8: definition moved into src/anon/unit_0025f6b8.cpp

u32 func_00266c70(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_00266c70jjjj");
// 0x002631d8: definition moved into src/anon/unit_0025f6b8.cpp

u32 func_00266c70(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    r4 = (u32)((s32)0u + (1));
    u32 (*fp_call4_00281340)(u32, u32, u32, u32) = party_member_has_item_stock;
    r2 = fp_call4_00281340(r4, r5, r6, r7);
    return r2;
}
}  // namespace n00266c70

// 00266c90 (was src/anon/batch_wcx2.cpp)
namespace n00266c90 {
// --------------------
struct T266c90 { u8 pad[28]; u16 flags; s8 b30; u8 b31; };
union U266c90 { T266c90* p; u32 i; u16 h; u8 b; };
extern U266c90 cm_stat_work asm("cm_stat_work");
extern s32 D_0035f010_x8910 asm("cm_top_party_info");
s32 func_00281100_x8911(s32) asm("func_00281100");
s32 party_member_has_item_stock(s32) asm("party_member_has_item_stock");
s8 cmstat_ansem_report_mask() asm("cmstat_ansem_report_mask");
// Builds the camp menu Status page top selector entries from the available pages (Ansem
// reports and others).
/*TARGET 00266c90*/
void Tz__CmStat__GetTopSelector() asm("Tz__CmStat__GetTopSelector");
void Tz__CmStat__GetTopSelector() {
    s32 i, n;
    cm_stat_work.p->flags = 0;
    cm_stat_work.p->b31 = 0;
    n = func_00281100_x8911(D_0035f010_x8910);
    if (n) cm_stat_work.p->flags |= 1;
    for (i = 1; i < n; i++) cm_stat_work.p->flags |= 1 << (i + 6);
    for (i = 0; i < 7; i++) {
        if (i == 0 || i == 6) continue;
        if (!party_member_has_item_stock(i)) continue;
        n = -1;
        switch (i) {
        case 1: n = 1; break;
        case 2: n = 2; break;
        case 3: n = 3; break;
        case 4: n = 4; break;
        case 5: n = 5; break;
        }
        cm_stat_work.p->flags |= 1 << n;
        cm_stat_work.p->b31 |= 1 << i;
    }
    cm_stat_work.p->b30 = cmstat_ansem_report_mask();
    if (cm_stat_work.p->b30) cm_stat_work.p->flags |= 0x40;
}
}  // namespace n00266c90

// 00266df8 (was src/anon/batch_w1608.cpp)
namespace n00266df8 {
// 00291918: moved to src/anon/unit_00290f78.cpp

struct Info { u8 pad[0x18]; s32 mask; u8 pad2[2]; s8 b1e; s8 b1f; };
s32 func_00266c70(void) asm("func_00266c70");
union InfoP { Info* p; s32 i; };
extern InfoP cm_stat_work asm("cm_stat_work");
// Sets which entries of the camp menu Status top list are shown for page mode `mode`:
// builds a bit mask of rows, adding rows for owned forms and summons.
/*TARGET 00266df8*/
void cmstat_set_top_row_mask(u32 mode) asm("cmstat_set_top_row_mask");
void cmstat_set_top_row_mask(u32 mode) {
    s32 i;
    s32 b;
    cm_stat_work.p->mask = 0;
    switch (mode) {
    case 0: case 7: case 8: case 9:
        for (i = 0; i < 6; i++) cm_stat_work.p->mask |= 1 << i;
        for (i = 10; i < 17; i++) cm_stat_work.p->mask |= 1 << i;
        if (mode == 0) {
            if (func_00266c70()) cm_stat_work.p->mask |= 0x40;
            cm_stat_work.p->mask |= 0x80;
            for (i = 0; i < 7; i++) {
                if (((cm_stat_work.p->b1f >> i) ^ 1) & 1) continue;
                b = 0;
                switch (i) {
                case 1: b = 17; break;
                case 2: b = 8; break;
                case 3: b = 18; break;
                case 4: b = 9; break;
                case 5: b = 19; break;
                }
                cm_stat_work.p->mask |= 1 << b;
            }
        }
        break;
    case 1: case 2: case 3: case 4: case 5:
        for (i = 0; i < 4; i++) cm_stat_work.p->mask |= 1 << i;
        for (i = 10; i < 17; i++) cm_stat_work.p->mask |= 1 << i;
        break;
    case 6:
        for (i = 0; i < 4; i++) cm_stat_work.p->mask |= 1 << i;
        for (i = 0; i < 4; i++) {
            if ((cm_stat_work.p->b1e >> i) & 1) {
                b = 0;
                switch (i) {
                case 0: b = 10; break;
                case 1: b = 11; break;
                case 2: b = 12; break;
                case 3: b = 13; break;
                }
                cm_stat_work.p->mask |= 1 << b;
            }
        }
        break;
    }
}
}  // namespace n00266df8

// 002670a0 (was src/anon/batch_w32.cpp)
namespace n002670a0 {
struct MaskCfg { u16 pad[14]; u16 mask; };
extern MaskCfg* cm_stat_work asm("cm_stat_work");
/*TARGET 002670a0*/
// Index of the n-th set bit among the low 10 bits of the mask, or -1.
s32 cmstat_mask_nth_set_bit(s32 n) asm("cmstat_mask_nth_set_bit");
// Index of the n-th set bit among the low 10 bits of the mask, or -1.
s32 cmstat_mask_nth_set_bit(s32 n) {
    s32 r = -1;
    u16 m = cm_stat_work->mask;
    s32 c = 0;
    for (s32 i = 0; i < 10; i++) {
        if ((u8)((m >> i) & 1)) {
            if (c == n) { r = i; break; }
            c++;
        }
    }
    return r;
}
}  // namespace n002670a0

// 002670f8 (was src/anon/batch_w33.cpp)
namespace n002670f8 {
struct Pad267 { u8 pad[28]; u16 mask; };
extern Pad267* cm_stat_work asm("cm_stat_work");
/*TARGET 002670f8*/
// Index among the set bits of a 10-bit mask: how many set bits precede bit n (-1 if none).
s32 mask_bit_rank(s32 n) asm("mask_bit_rank");
// Index among the set bits of a 10-bit mask: how many set bits precede bit n (-1 if none).
s32 mask_bit_rank(s32 n) {
    s32 r = -1;
    s32 m = cm_stat_work->mask;
    s32 c = 0;
    for (s32 i = 0; i < 10; i++) {
        if ((u8)((m >> i) & 1)) {
            if (i == n) { r = c; break; }
            c++;
        }
    }
    return r;
}
}  // namespace n002670f8

// 00267150 (was src/anon/batch_w62.cpp)
namespace n00267150 {
// 0x00262fa0: definition moved into src/anon/unit_0025f6b8.cpp

extern u32 cm_top_party_info asm("cm_top_party_info");
u8* func_00281180(u32, u32) asm("func_00281180");
u8* YS__ITEM_TABLE__Get(u16) asm("YS__ITEM_TABLE__Get");
// table24_find_by_id
struct Ent267 { u16 id : 15; u16 on : 1; };
/*TARGET 00267150*/
// Sums byte 7 of every enabled entry's record over the 80-entry list.
s32 cmstat_sum_sheet_item_field7(u32 a) asm("cmstat_sum_sheet_item_field7");
// Sums byte 7 of every enabled entry's record over the 80-entry list.
s32 cmstat_sum_sheet_item_field7(u32 a) {
    u8* o = func_00281180(cm_top_party_info, a);
    Ent267* p = (Ent267*)(((YsSheet*)o)->partram_bytes + 84);
    s32 sum = 0;
    for (s32 i = 79; i >= 0; i--) {
        u16 id = p->id;
        if (id && p->on) sum += YS__ITEM_TABLE__Get(id)[7];
        p++;
    }
    return sum;
}
}  // namespace n00267150

// 002671e8 (was src/anon/batch_w43.cpp)
namespace n002671e8 {
extern u8* cm_stat_work asm("cm_stat_work");
// Returns the bit index of the `n`th set bit on the current page (10 bits per page) of
// the status menu mask, or -1.
/*TARGET 002671e8*/
s32 find_free_bit_index(s32 n) asm("find_free_bit_index");
s32 find_free_bit_index(s32 n) {  // find_free_bit_index
    s32 r = -1;
    s32 cnt = 0;
    TzCmStatWork* g = (TzCmStatWork*)cm_stat_work;
    s32 base = g->page * 10;
    u32 bits = g->mask;
    for (s32 i = 0; i < 10; i++) {
        s32 b = base + i;
        if (bits & (1 << b)) {
            if (cnt == n) { r = b; break; }
            cnt++;
        }
    }
    return r;
}
}  // namespace n002671e8

// 00267248 (was src/anon/tiny_auto80_queue.cpp)
namespace n00267248 {
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern u32 camp_menu_sub_sel asm("camp_menu_sub_sel");
extern u32 cm_stat_work asm("cm_stat_work");
/*TARGET 00267248*/
// 0x00264458: definition moved into src/anon/unit_002640a8.cpp

u32 global_ptr_by_flag32() asm("_Z20global_ptr_by_flag32v");
// 0x00264458: definition moved into src/anon/unit_002640a8.cpp

u32 global_ptr_by_flag32() {  // global_ptr_by_flag32
    if (*(s8*)((*(u32*)(u32)&cm_stat_work) + 32u) != 0) {
        return *(u32*)(u32)&camp_menu_sub_sel;
    }
    return *(u32*)(u32)&camp_menu_list_sel;
}
}  // namespace n00267248

// 00267270 (was src/tozawa/cmenu_stat.cpp)
namespace Tz { // method 00267270
extern u8 D_0035f0e8 asm("D_0035f0e8");
/*TARGET 00267270*/
u32 CmStat_ChgSelector() asm("_ZN2Tz6CmStat11ChgSelectorEv");
u32 CmStat_ChgSelector() {
    (void)D_0035f0e8;
    return (u32)(*(u8*)((u32)&D_0035f0e8));
}
}  // Tz

// 00267280 (was src/anon/batch_w1779_g.cpp)
namespace n00267280 {
u32 global_ptr_by_flag32(void) asm("global_ptr_by_flag32");
void Tz__Select__SetCurrent(u32, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
s32 func_0028afa8(u32) asm("func_0028afa8");
s32 func_0028b040(u32) asm("func_0028b040");
extern u8* cm_stat_work asm("cm_stat_work");
extern u8 D_0035f0e8 asm("D_0035f0e8");
// Status menu: switches between the two selectors and moves the cursor to the same row
// (clamped to the new list's length).
/*TARGET 00267280*/
void cmstat_toggle_selector(void) asm("cmstat_toggle_selector");
void cmstat_toggle_selector(void) {
    u32 a, b;
    s32 sel, n;
    D_0035f0e8 = 1;
    a = global_ptr_by_flag32();
    cm_stat_work[0x20] ^= 1;
    b = global_ptr_by_flag32();
    sel = func_0028b040(a);
    n = func_0028afa8(b);
    if (sel < n) Tz__Select__SetCurrent(b, sel, 0, -1, -1);
    else Tz__Select__SetCurrent(b, n - 1, 0, -1, -1);
}
}  // namespace n00267280

// 00267320 (was src/anon/batch_w39.cpp)
namespace n00267320 {
// Word accessed through a union: gcc treats it as aliasing everything, which
// reproduces the reloads / ordering the original shows at these sites.
union Word { f32 f; u32 u; };
// --- 00267320
extern u32 cm_top_party_info asm("cm_top_party_info");
extern u32* cm_stat_work asm("cm_stat_work");
u32 func_002811b0(u32, int) asm("func_002811b0");
u32 func_001a1728(u32, int) asm("func_001a1728");
/*TARGET 00267320*/
void Tz__CmStat__AllocPlayerSheet(void) asm("Tz__CmStat__AllocPlayerSheet");
void Tz__CmStat__AllocPlayerSheet(void) {
    u32 h = func_002811b0(cm_top_party_info, 0);
    for (int i = 0; i < 6; i++) ((Word*)&cm_stat_work[i])->u = func_001a1728(h, i);
}
}  // namespace n00267320

// 00267398 (was src/anon/auto80_199_queue.cpp)
namespace n00267398 {
// Frees the six stat sheets loaded for the Status page.
/*TARGET 00267398*/
void Tz__CmStat__FreePlayerSheet(void) asm("_Z27Tz__CmStat__FreePlayerSheetv");
void Tz__CmStat__FreePlayerSheet(void) {
    s32 s0 = 0;

    while (s0 < 6) {
        u32* base = cm_stat_work;
        u32 idx = (u32)s0;
        u32 v0 = base[idx];

        if (v0 != 0) {
            YS__SHEET__Free(v0);
            base = cm_stat_work;
            base[idx] = 0;
        }

        s0 += 1;
    }
}
}  // namespace n00267398

// 00267408 (was src/anon/batch_wcx2.cpp)
namespace n00267408 {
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
// --------------------
extern s32 D_0035f010_x8940 asm("cm_top_party_info");
u16* func_0026b850(s32) asm("func_0026b850");
s32 func_002670a0_x8942(s32) asm("cmstat_mask_nth_set_bit");
s32 Tz__PartyInfo__GetNameId(s32, s32) asm("Tz__PartyInfo__GetNameId");
// Returns the message id shown for status menu row `a`: the character name, an entry
// from the stats table, a fixed message or a party member's name.
/*TARGET 00267408*/
s32 Tz__CmStat__GetSelMsg(s32 a) asm("Tz__CmStat__GetSelMsg");
s32 Tz__CmStat__GetSelMsg(s32 a) {
    u16* t = func_0026b850(a);
    s32 n = func_002670a0_x8942(a);
    s32 r = 0;
    switch (n) {
    case 0: r = Tz__PartyInfo__GetNameId(D_0035f010_x8940, 0); break;
    case 1: r = t[1]; break;
    case 2: r = t[2]; break;
    case 3: r = t[3]; break;
    case 4: r = t[4]; break;
    case 5: r = t[5]; break;
    case 6: r = 0xc5b1; break;
    case 7: case 8: case 9: r = Tz__PartyInfo__GetNameId(D_0035f010_x8940, n - 6); break;
    }
    return r;
}
}  // namespace n00267408

// 002674b8 (was src/anon/tiny_auto80_queue.cpp)
namespace n002674b8 {
extern u32 cm_stat_work asm("cm_stat_work");
// Counts the set bits in the 10-bit status menu mask.
/*TARGET 002674b8*/
u32 cmstat_mask_count_bits() asm("_Z22cmstat_mask_count_bitsv");
u32 cmstat_mask_count_bits() {
    u32 result = 0u;
    u32 c = 0u;
    s32 bits = *(u16*)((*(u32*)(u32)&cm_stat_work) + 28u);
    do {
        u32 next = result + 1u;
        u32 t = (((bits >> c) ^ 1u) & 1u);
        c += 1u;
        if (t == 0u) {
            result = next;
        }
    } while ((s32)c < 10);
    return result;
}
}  // namespace n002674b8

// 002674f8 (was src/tozawa/cmenu_stat.cpp)
namespace Tz { // method 002674f8
u32 func_00257070(...) asm("func_00257070");
void func_00257050(...) asm("func_00257050");
u32 mask_bit_rank(...) asm("mask_bit_rank");
u32 cmstat_mask_count_bits(...) asm("cmstat_mask_count_bits");
u32 cmstat_mask_nth_set_bit(...) asm("cmstat_mask_nth_set_bit");
u32 Tz__CmStat__GetSelMsg(...) asm("Tz__CmStat__GetSelMsg");
u32 func_0028fb28(...) asm("func_0028fb28");
u32 Tz__CmStat__UpdateTopNew(...) asm("Tz__CmStat__UpdateTopNew");
// Switches the selected character on the camp menu Status page forward or back among the
// shown party members. Returns the new selection.
/*TARGET 002674f8*/
u32 CmStat_ChgSelChara(bool forward) asm("_ZN2Tz6CmStat11ChgSelCharaEb");
u32 CmStat_ChgSelChara(bool forward) {
    u32 forwardFlag = (u32)forward & 0xFF;
    u32 current = func_00257070(23);
    current = mask_bit_rank(current);
    u32 count = cmstat_mask_count_bits();
    u32 sel = current;
    s32 last = (s32)count - 1;

    if (forwardFlag != 0) {
        sel = sel + 1;
        if (!((s32)sel < (s32)count)) {
            sel = 0;
        }
    } else {
        sel = sel - 1;
        if ((s32)sel < 0) {
            sel = (u32)last;
        }
    }

    u32 idx = cmstat_mask_nth_set_bit(sel);
    func_00257050(23, idx, 0);
    func_0028fb28(1, Tz__CmStat__GetSelMsg(sel));
    return Tz__CmStat__UpdateTopNew();
}
}  // Tz

// 00267590 (was gap)
namespace n00267590 {
s32 func_00287bc0() asm("func_00287bc0");
s32 cmstat_mask_count_bits() asm("cmstat_mask_count_bits");
// Probably returns whether a camp status entry may be chosen.
s32 func_00267590(s32 a) asm("func_00267590");
s32 func_00267590(s32 a) {
    s32 m = func_00287bc0();
    s32 r = 1;
    if (m == 23) return r;
    if ((u32)(a + 11) >= 2) return r;
    s32 t = cmstat_mask_count_bits() < 2;
    return t == 0;
}
}  // namespace n00267590

// 002675e8 (was src/anon/batch_w3.cpp)
namespace n002675e8 {
void cmequip_alloc_item_info() asm("cmequip_alloc_item_info");
extern u32 cm_equip_work asm("cm_equip_work");
void CmEquip_Init() asm("_ZN2Tz7CmEquip4InitEv");
void CmEquip_Init() {
    cm_equip_work = 0;
    cmequip_alloc_item_info();
}
}  // namespace n002675e8

// 00267608 (was src/anon/tiny.cpp)
namespace n00267608 {
void cmequip_free_item_info(void*) asm("_Z22cmequip_free_item_infoPv");
/*TARGET 00267608*/
// 0x002631f8: definition moved into src/anon/unit_0025f6b8.cpp
void Tz__CmEquip__Exit(BD_VALUE* bd) asm("_Z17Tz__CmEquip__ExitP8BD_VALUE");
// 0x002631f8: definition moved into src/anon/unit_0025f6b8.cpp
void Tz__CmEquip__Exit(BD_VALUE* bd) { cmequip_free_item_info(bd); }
}  // namespace n00267608

// 00267620 (was src/anon/auto80_199_queue.cpp)
namespace n00267620 {
// Equip menu: creates the item info window the first time and fills it for the party
// member.
/*TARGET 00267620*/
u32 cmequip_alloc_item_info() asm("_Z23cmequip_alloc_item_infov");
u32 cmequip_alloc_item_info() {
    if (cm_equip_work == 0) {
        Obj0* o = menu_allocator;
        u32 s0 = o->vtbl->fn0(o, 4196, __builtin_return_address(0));
        item_info_ctor_b(s0);
        cm_equip_work = s0;
    }
    return func_00281f40(cm_equip_work, cm_top_party_info);
}
}  // namespace n00267620

// 00267690 (was src/anon/auto80_199_queue.cpp)
namespace n00267690 {
// Equip menu: frees the item info window.
/*TARGET 00267690*/
void cmequip_free_item_info() asm("_Z22cmequip_free_item_infov");
void cmequip_free_item_info() {
    u32 s0 = cm_equip_work;
    if (s0 != 0) {
        item_info_dtor(s0);
        Obj1* o = (Obj1*)menu_allocator;
        o->vtbl->fn1(o, s0);
        cm_equip_work = 0;
    }
}
}  // namespace n00267690

// 002676e8 (was src/tozawa/cmenu_equip.cpp)
namespace Tz { // method 002676e8
u32 func_00287bc0() asm("func_00287bc0");
u32 func_00287db0() asm("func_00287db0");
void Tz__CmEquip__FadeOutList() asm("Tz__CmEquip__FadeOutList");
void func_00281b30() asm("func_00281b30");
// Equipment menu: fades out its list, shortcut info and party panel when one of its
// modes is active.
/*TARGET 002676e8*/
void CmEquip_FadeOutAll() asm("_ZN2Tz7CmEquip10FadeOutAllEv");
void CmEquip_FadeOutAll() {
    u32 v = func_00287bc0();
    if (v == 2 || v == 5 || v == 6 || v == 7 || v == 8 || v == 9) {
        Tz__CmEquip__FadeOutList();
        CmTop::LeaveShortCutInfo();
        func_00281b30();
        if (func_00287db0() != 0) {
            CmTop::FadeOutPadHelp();
        }
    }
}
}  // Tz

// 00267768 (was src/tozawa/cmenu_equip.cpp)
namespace Tz { // method 00267768
u32 func_00287bc0() asm("func_00287bc0");
void func_00256ea8(...) asm("func_00256ea8");
void Tz__CmEquip__LeaveList() asm("Tz__CmEquip__LeaveList");
void func_00281c50() asm("func_00281c50");
// Pause menu equipment page: if one of its screen modes is active, closes the list, the
// shortcut info and the page.
/*TARGET 00267768*/
void CmEquip_LeaveAll() asm("_ZN2Tz7CmEquip8LeaveAllEv");
void CmEquip_LeaveAll() {
    u32 v = func_00287bc0();
    if (v == 2 || v == 5 || v == 6 || v == 7 || v == 8 || v == 9) {
        Tz__CmEquip__LeaveList();
        CmTop::LeaveShortCutInfo();
        func_00281c50();
        func_00256ea8();
    }
}
}  // Tz

// 002677d8 (was src/anon/tiny.cpp)
namespace n002677d8 {
void itempicdraw_reset_state(void*) asm("_Z23itempicdraw_reset_statePv");
/*TARGET 002677d8*/
void cmequip_bd_reset_itempic(BD_VALUE* bd) asm("_Z24cmequip_bd_reset_itempicP8BD_VALUE");
void cmequip_bd_reset_itempic(BD_VALUE* bd) { itempicdraw_reset_state(bd); }
}  // namespace n002677d8

// 002677f0 (was src/anon/auto80_199_queue.cpp)
namespace n002677f0 {
// Camp menu: opens the equip (or, for `mode` 1, the item) top list for party member
// `chara`, updating the stored member if it changed.
/*TARGET 002677f0*/
u32 cmequip_setup_top_by_mode(u32 mode, u32 chara) asm("_Z25cmequip_setup_top_by_modejj");
u32 cmequip_setup_top_by_mode(u32 mode, u32 chara) {
    u32 modeArg = mode;
    u32 charaArg = chara;

    u16* p = func_002570e0(modeArg);
    func_0028fb28(0, p[9]);
    func_00257050(0, 0, 0);

    if (modeArg == 1) {
        return cmitem_setup_top(charaArg);
    }

    if (func_00257070(1) != charaArg) {
        func_00257050(2, 0, 0);
        func_00257050(1, charaArg, 0);
    }

    u32 partyInfo = func_00281140(cm_top_party_info, charaArg);
    func_0028fb68(1, partyInfo);
    return Tz__CmEquip__SetupTop();
}
}  // namespace n002677f0

// 002678a8 (was src/anon/batch_w2470.cpp)
namespace n002678a8 {
u8* func_00257770(void) asm("func_00257770");
void Tz__MenuCursor__SetPri(s32, s32) asm("Tz__MenuCursor__SetPri");
s32 Tz__SelHist__isExist(s32) asm("Tz__SelHist__isExist");
void Tz__SelHist__Create(s32, s32, s32) asm("Tz__SelHist__Create");
void func_0028d8c0(u8*, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
void Tz__Select__SetItem(s32, s32, s32, s32, s32, s32, u16*, u16*) asm("Tz__Select__SetItem");
u8* func_002891b8(s32, s32) asm("func_002891b8");
void func_00138c10(u8*, s32) asm("func_00138c10");
s32 func_0023aa78(u8*) asm("func_0023aa78");
void Tz__Select__SetExOffset(s32, s32, s32, s32) asm("Tz__Select__SetExOffset");
void func_00139620(u8*) asm("func_00139620");
void func_001395f8(u8*) asm("func_001395f8");
void func_0028dcc0(u8*, u8*) asm("func_0028dcc0");
s32 func_00257140(s32) asm("func_00257140");
void func_0028d980(u8*, s32, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d980");
void func_00138c68(u8*, s32, s32) asm("func_00138c68");
u8* func_0023f1b0(s32) asm("func_0023f1b0");
s32 func_0023c4b8(u8*, s32) asm("func_0023c4b8");
s32 func_00236ca8(s32, s32) asm("func_00236ca8");
s32 func_00257130(void) asm("func_00257130");
s32 func_00281f18(s32) asm("func_00281f18");
s32 func_002570f0(void) asm("func_002570f0");
void Tz__ScrollBar__Create(s32, s32, s32, s32, s32, s32, s32, u8*, s32) asm("Tz__ScrollBar__Create");
void Tz__ItemPicDraw__SetData(s32, s32, s32, s32, s32, s32, s32) asm("Tz__ItemPicDraw__SetData");
void store_global_and_clear_flag(u8*) asm("store_global_and_clear_flag");
void cmequip_bd_reset_itempic(void) asm("cmequip_bd_reset_itempic");
s32 func_00257070(s32) asm("func_00257070");
s32 func_00281198(s32, s32) asm("func_00281198");
void iteminfo_build(s32, s32, s32) asm("iteminfo_build");
void Tz__ItemInfo__MakeMsgTbl(s32, s32, s32) asm("Tz__ItemInfo__MakeMsgTbl");
void Tz__Select__SetSelectMax(s32, s32) asm("Tz__Select__SetSelectMax");
void Tz__Select__SetCurrent(s32, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
s32 func_00257088(s32) asm("func_00257088");
void Tz__Select__SetSelectTop(s32, s32) asm("Tz__Select__SetSelectTop");
s32 func_0028b040(s32) asm("func_0028b040");
s32 func_00269508(s32) asm("func_00269508");
s32 func_0028af88(s32) asm("func_0028af88");
s32 Tz__CmTop__isEnableSelector(s32) asm("Tz__CmTop__isEnableSelector");
void func_0028af18(s32, s32) asm("func_0028af18");
void Tz__Select__SetPageMode(s32, s32) asm("Tz__Select__SetPageMode");
void set_field28_half(s32, s32) asm("set_field28_half");
void Tz__CmEquip__UpdateTopList(void) asm("Tz__CmEquip__UpdateTopList");
s32 Tz__CmTutorial__isDrawType(s32) asm("Tz__CmTutorial__isDrawType");
void Tz__CmTop__CreatePadHelp(s32, s32, s32) asm("Tz__CmTop__CreatePadHelp");
void func_00287cc0(s32) asm("func_00287cc0");
extern s32 D_0035ef6c asm("D_0035ef6c");
extern s32 camp_menu_lay_unit_image asm("camp_menu_lay_unit_image");
extern s32 camp_menu_lay_unit_seq asm("camp_menu_lay_unit_seq");
extern s32 camp_menu_lay asm("camp_menu_lay");
extern s32 camp_menu_list_sel asm("camp_menu_list_sel");
extern s32 camp_menu_scroll_bar asm("camp_menu_scroll_bar");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern s32 cm_top_party_info asm("cm_top_party_info");
/* 436-byte menu object (fields at +24, +392, +432). */
struct Obj { u8 b[436]; };
#define OBJ(base, i) ((u8*)&((Obj*)(base))[i])
/*TARGET 002678a8*/
/* Menu screen setup: base object, 9 items with their cursors, 9 icons, footer. */
void Tz__CmEquip__SetupTop(void) asm("Tz__CmEquip__SetupTop");
/* Menu screen setup: base object, 9 items with their cursors, 9 icons, footer. */
void Tz__CmEquip__SetupTop(void) {
    u16 buf[4];
    s32 lay;
    s32 i;
    u8* m;
    s32 id, v, img, t, fl;
    u8* w;
    s32 sz;
    m = func_00257770();
    i = 0;
    Tz__MenuCursor__SetPri(30021, 0);
    for (; i < 4; i++) buf[i] = D_0035ef6c;
    if (!Tz__SelHist__isExist(0)) Tz__SelHist__Create(0, -1, 0);
    if (!Tz__SelHist__isExist(1)) Tz__SelHist__Create(1, -1, 0);
    id = tz_menu_priority;
    func_0028d8c0(m, id, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 227, 228, 0);
    id++;
    i = 0;
    v = id + 1;
    sz = 436;
    for (; i < 9; i++) {
        u8* q = m + 24304 + i * sz;
        Tz__Select__SetItem(camp_menu_list_sel, i, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, -1, buf, buf);
        func_00138c10(func_002891b8(camp_menu_list_sel, i), 265);
        Tz__Select__SetExOffset(camp_menu_list_sel, i, 0, func_0023aa78(func_002891b8(camp_menu_list_sel, i) + 24));
        func_00139620(func_002891b8(camp_menu_list_sel, i));
        func_00138c10(func_002891b8(camp_menu_list_sel, i), D_0035ef6c);
        *(s32*)&((DkSprite*)func_002891b8(camp_menu_list_sel, i))->sq_num = -1;  // s32 lvalue keeps the store order
        func_0028dcc0(func_002891b8(camp_menu_list_sel, i), m);
        func_0028d980(q, v, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, func_00257140(0), -1, -1, 0);
        func_0028dcc0(q, func_002891b8(camp_menu_list_sel, i));
        func_00139620(q);
        func_001395f8(q);
    }
    i = 0;
    for (; i < 9; i++) {
        func_0028d980(OBJ(m + 3376, i), id, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 283, -1, -1, 0);
        func_00138c68(OBJ(m + 3376, i), 0, func_0023aa78(OBJ(m + 3376, i) + 24) * i);
        func_00138c10(OBJ(m + 3376, i), D_0035ef6c);
        func_001395f8(OBJ(m + 3376, i));
        func_0028dcc0(OBJ(m + 3376, i), m);
        ((DkSpriteMessage*)OBJ(m + 3376, i))->align_type = 2;
    }
    lay = func_0023c4b8(func_0023f1b0(camp_menu_lay), camp_menu_lay_unit_image);
    img = func_00236ca8(((TzLayoutHead*)func_0023f1b0(camp_menu_lay))->image_freeze, camp_menu_lay_unit_seq);
    v = func_00281f18(func_00257130());
    i = 9;
    if (v < 10) i = v;
    Tz__ScrollBar__Create(camp_menu_scroll_bar, id, lay, img, func_002570f0(), v, i, m, 0);
    w = m + 0xb350;
    id = tz_menu_priority;
    func_0028d980(w, id, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 287, 288, -1, 0);
    Tz__ItemPicDraw__SetData(30015, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 0, 0, 0);
    store_global_and_clear_flag(w);
    cmequip_bd_reset_itempic();
    v = func_00281198(cm_top_party_info, func_00257070(1)) + 5;
    iteminfo_build(func_00257130(), v, 0);
    v = 0xc000;
    Tz__ItemInfo__MakeMsgTbl(func_00257130(), 0, 0);
    Tz__Select__SetSelectMax(camp_menu_list_sel, func_00281f18(func_00257130()));
    Tz__Select__SetCurrent(camp_menu_list_sel, func_00257070(2), 0, -1, -1);
    Tz__Select__SetSelectTop(camp_menu_list_sel, func_00257088(2));
    t = func_00269508(func_0028b040(camp_menu_list_sel));
    fl = func_0028af88(camp_menu_list_sel);
    if (Tz__CmTop__isEnableSelector(1)) v = 0xc100;
    if (t == 4) v |= 0x200;
    func_0028af18(camp_menu_list_sel, fl | v);
    v = -1;
    Tz__Select__SetPageMode(camp_menu_list_sel, 1);
    set_field28_half(camp_menu_list_sel, 9);
    Tz__CmEquip__UpdateTopList();
    if ((t == 4 && Tz__CmTutorial__isDrawType(0)) || (t == 1 && Tz__CmTutorial__isDrawType(3))) {
        v = 0xcbdd;
        fl = func_0028af88(camp_menu_list_sel) | 0x400;
        func_0028af18(camp_menu_list_sel, fl);
    }
    if (Tz__CmTop__isEnableSelector(1)) Tz__CmTop__CreatePadHelp(0xb619, 0xb61a, v);
    func_00287cc0(0);
}
}  // namespace n002678a8

