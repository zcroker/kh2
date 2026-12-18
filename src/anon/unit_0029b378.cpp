/*
 * System overview: the character pages of Jiminy's Journal (Tz::JmDic), world and character lists.
 * What it does in the game: sets up the list of worlds, moves its cursor and opens the chosen
 *   world, then sets up the list of characters met in that world.
 * Main functions: Tz::JmDic::SetupWorldSel, CtrlWorldSel, SetupCharaSel.
 * Globals: jiminy_layout, jiminy_list_sel, jiminy_scroll_bar, jiminy_item_image, jiminy_item_seq.
 * Connections: Tz::Jiminy (the Journal menu), Tz::Select, Tz::SelHist, Tz::ScrollBar.
 */
// Linked unit 0x0029af20-0x0029b698.
#include "../common/types.h"

// 0029af20 (was whole asm in src/anon/batch_w3941.s)
// shared by the functions below (was copied into each namespace)
struct Lay;
struct Obj;
struct Cur;
struct Lay { u8 pad[40]; s32 img; };
struct Obj { u8 pad[408]; s32 x198; u8 pad2[8]; u32 x1a4; u8 pad3[4]; s32 x1ac; s32 x1b0; void* x1b4; };
struct Cur { u8 pad[408]; };

namespace n0029af20 {
extern s32 jiminy_item_image asm("jiminy_item_image");
extern s32 jiminy_item_seq asm("jiminy_item_seq");
extern s32 jiminy_list_sel asm("jiminy_list_sel");
extern s32 jiminy_layout asm("jiminy_layout");
extern s32 jiminy_scroll_bar asm("jiminy_scroll_bar");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern s32* jm_dic_work asm("jm_dic_work");
extern u8 jm_dic_setup_flag asm("jm_dic_setup_flag");
void setOffsetPos(void*, s32, s32) asm("func_00138c68");
void reset_alpha(void*) asm("func_001395f8");
void obj_xyoff(void*) asm("func_00139620");
s32 yi_img(s32, s32) asm("func_00236ca8");
s32 yi_cr(void*) asm("func_0023aa78");
s32 yi_unit(void*, s32) asm("func_0023c4b8");
Lay* lay_get(s32) asm("func_0023f1b0");
u8* jm_parent() asm("func_00276348");
s8* jm_sel() asm("func_00276568");
s32 jm_curpos(s32) asm("func_00276608");
s32 jm_curtop(s32) asm("func_00276620");
u8* jm_scrbar() asm("func_00276678");
void jm_hide(s32) asm("func_002766b0");
u8* jm_seqtbl() asm("func_002766d0");
void Tz__Jiminy__CreateCover(void) asm("Tz__Jiminy__CreateCover");
s32 mb_mode() asm("func_00287bc0");
void sel_set(s32) asm("func_00287cc0");
void Tz__Select__SetItem(s32, s32, s32, s32, s32, s32, s16*, s16*) asm("Tz__Select__SetItem");
Obj* sel_item(s32, s32) asm("func_002891b8");
void Tz__Select__SetCurrent(s32, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void Tz__Select__SetSelectMax(s32, s32) asm("Tz__Select__SetSelectMax");
void Tz__Select__SetSelectTop(s32, s32) asm("Tz__Select__SetSelectTop");
void Tz__Select__SetPageMode(s32, s32) asm("Tz__Select__SetPageMode");
void set_field28_half(s32, s32) asm("set_field28_half");
void Tz__ScrollBar__Create(s32, s32, s32, s32, u8*, s32, s32, u8*, s32) asm("Tz__ScrollBar__Create");
void pz_cfo(void*, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
void mc_as(void*, void*) asm("func_0028dcc0");
s32 Tz__SelHist__isExist(s32) asm("Tz__SelHist__isExist");
void Tz__SelHist__Create(s32, s32, s32) asm("Tz__SelHist__Create");
void jmdic_build_world_mask(void) asm("jmdic_build_world_mask");
void Tz__JmDic__UpdateWorldSel(void) asm("Tz__JmDic__UpdateWorldSel");
void Tz__ScrollBar__SetPos(s32, s32) asm("Tz__ScrollBar__SetPos");
void Tz__JmDic__UpdateHelpMess(void) asm("Tz__JmDic__UpdateHelpMess");
// Sets up the world select list of the Journal character pages: creates the
// list and cover, and enables only worlds that have characters.
void Tz__JmDic__SetupWorldSel(void) asm("Tz__JmDic__SetupWorldSel");
void Tz__JmDic__SetupWorldSel(void) {
    s16 tab[2][4];
    s32 step;
    u8* w2;
    s32 id;
    s32 n;
    s32 i;

    u8* cam = jm_parent();
    u8* w = jm_seqtbl();
    if (Tz__SelHist__isExist(0) == 0) {
        Tz__SelHist__Create(0, -1, 0);
    }
    for (i = 0; i < 2; i++) {
        for (s32 j = 0; j < 4; j++) {
            tab[i][j] = 2;
        }
    }
    s16* r1 = tab[1];
    w2 = w + 0x4C8;
    id = tz_menu_priority - 1;
    Tz__Jiminy__CreateCover();
    pz_cfo(w, id, jiminy_item_seq, jiminy_item_image, jiminy_layout, 90, -1, 0);
    obj_xyoff(w);
    mc_as(w, cam);
    pz_cfo(w2, id, jiminy_item_seq, jiminy_item_image, jiminy_layout, 95, -1, 0);
    obj_xyoff(w2);
    mc_as(w2, cam);
    step = yi_cr(w + 0x18);
    id = tz_menu_priority;
    for (i = 0; i < 10; i++) {
        Tz__Select__SetItem(jiminy_list_sel, i, jiminy_item_seq, jiminy_item_image, jiminy_layout, -1, tab[0], r1);
        Obj* o = sel_item(jiminy_list_sel, i);
        obj_xyoff(o);
        mc_as(o, w);
        setOffsetPos(o, 0, i * step);
        o->x1ac = 3;
        u32 bf = 3u << 29;
        bf |= 8;
        o->x1a4 = bf;
        reset_alpha(o);
        Cur* c = (Cur*)(w + 0xA998) + i;
        pz_cfo(c, id + 1, jiminy_item_seq, jiminy_item_image, jiminy_layout, 2, -1, 0);
        mc_as(c, o);
    }
    jmdic_build_world_mask();
    s32 cnt = 0;
    s32 sel = 0;
    for (i = 0; i < 19; i++) {
        if ((u8)((*jm_dic_work >> i) & 1)) {
            if (*jm_sel() >= 0 && *jm_sel() != 15 && i != 0) {
                if (i - 1 == *jm_sel()) sel = cnt;
            }
            cnt++;
        }
    }
    s32 top;
    if (jm_dic_setup_flag != 0) {
        s32 v = cnt - 10;
        if (sel < v) {
            top = sel;
            n = 0;
        } else {
            top = v < 0 ? 0 : v;
            n = sel - top;
        }
        jm_dic_setup_flag = 0;
    } else {
        s32 m = mb_mode();
        n = jm_curpos(m);
        top = jm_curtop(m);
    }
    Tz__Select__SetSelectMax(jiminy_list_sel, cnt);
    Tz__Select__SetCurrent(jiminy_list_sel, n, 0, -1, -1);
    Tz__Select__SetSelectTop(jiminy_list_sel, top);
    Tz__Select__SetPageMode(jiminy_list_sel, 1);
    set_field28_half(jiminy_list_sel, 10);
    id = tz_menu_priority;
    if (cnt > 10) n = cnt; else n = 10;
    s32 a = yi_unit(lay_get(jiminy_layout), jiminy_item_seq);
    s32 b = yi_img(lay_get(jiminy_layout)->img, jiminy_item_image);
    Tz__ScrollBar__Create(jiminy_scroll_bar, id, a, b, jm_scrbar(), n, 10, w2, 0);
    Tz__ScrollBar__SetPos(jiminy_scroll_bar, top);
    Tz__JmDic__UpdateWorldSel();
    Tz__JmDic__UpdateHelpMess();
    jm_hide(1);
    sel_set(0);
}
}  // namespace n0029af20

// 0029b378 (was src/anon/batch_w120.cpp)
namespace n0029b378 {
// 00180f28: moved to src/yasui/libys/progress.cpp


extern u32 jiminy_list_sel asm("jiminy_list_sel");
s32 select_update_input(u32) asm("select_update_input");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 Tz__Jiminy__isExistParent(void) asm("Tz__Jiminy__isExistParent");
s32 func_0028acc8(u32) asm("func_0028acc8");
s32 Tz__Jiminy__isExistSeqTbl(void) asm("Tz__Jiminy__isExistSeqTbl");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
s32 func_00292630(void) asm("func_00292630");
void func_00287c30(void) asm("func_00287c30");
void func_0028af18(u32, s32) asm("func_0028af18");
s32 func_00276358(void) asm("func_00276358");
void Tz__Jiminy__SetParentSeqNum(s32, s32) asm("Tz__Jiminy__SetParentSeqNum");
void Tz__Jiminy__LoadData(s32) asm("Tz__Jiminy__LoadData");
// state_dispatch_0_1_2
void func_002925c0(void) asm("func_002925c0");
void Tz__JmCollection__Setup(void) asm("Tz__JmCollection__Setup");
s32 func_00289310(u32) asm("func_00289310");
s32 state_is_150(void) asm("state_is_150");
// state_is_150
void Tz__Jiminy__SetLoopMainFrame(void) asm("Tz__Jiminy__SetLoopMainFrame");
void func_00287c90(s32) asm("func_00287c90");
s32 Tz__MenuBase__PadSE(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
void func_00287da0(void) asm("func_00287da0");
s32 func_00288040(void) asm("func_00288040");
void global_zero_4dwords(void) asm("global_zero_4dwords");
// global_zero_4dwords
void Tz__SelHist__FadeOut(s32) asm("Tz__SelHist__FadeOut");
void Tz__Jiminy__FadeOutHelp(void) asm("Tz__Jiminy__FadeOutHelp");
void func_00287c00(s32) asm("func_00287c00");
void func_00287cc0(s32) asm("func_00287cc0");
s32 func_002891e8(u32) asm("func_002891e8");
s32 func_0028b038(u32) asm("func_0028b038");
void func_002765e8(s32, s32, s32) asm("func_002765e8");
void func_002766b0(s32) asm("func_002766b0");
struct SelState { u32 f0; s8 cur; };
extern SelState* jm_dic_work asm("jm_dic_work");
s32 func_00287c10(void) asm("func_00287c10");
void Tz__JmDic__LeaveAll(s32) asm("Tz__JmDic__LeaveAll");
void Tz__JmDic__SetupCharaSel(void) asm("Tz__JmDic__SetupCharaSel");
void Tz__JmDic__SelCheck(void) asm("Tz__JmDic__SelCheck");
void Tz__JmDic__FadeOutAll(void) asm("Tz__JmDic__FadeOutAll");
s8 Tz__JmDic__GetCur2World(s32) asm("Tz__JmDic__GetCur2World");
s32 Tz__JmWorldSel__GetId2WorldName(s32, s32) asm("Tz__JmWorldSel__GetId2WorldName");
void func_0028fb28(s32, s32) asm("func_0028fb28");
// Per-frame control of the world list of the Journal character pages: moves
// the cursor, opens the chosen world's characters or goes back.
/*TARGET 0029b378*/
void Tz__JmDic__CtrlWorldSel(void) asm("Tz__JmDic__CtrlWorldSel");
void Tz__JmDic__CtrlWorldSel(void)
{
    s32 sel = select_update_input(jiminy_list_sel);
    s32 st = func_00287cd0();
    func_00287bc0();
    if (st == 2) {
        if (Tz__Jiminy__isExistParent() || func_0028acc8(jiminy_list_sel) || Tz__Jiminy__isExistSeqTbl()) {
            if (sel != -1) {
                menu_pad_mask_add(0);
                Tz__JmDic__LeaveAll(func_00287c10());
            }
            return;
        }
        if (func_00292630()) return;
        Tz__JmDic__LeaveAll(func_00287c10());
        func_00287c30();
        s32 k = func_00287bc0();
        func_0028af18(jiminy_list_sel, 115);
        Tz__Jiminy__SetParentSeqNum(func_00276358(), 0);
        if (k == 13) {
            Tz__Jiminy__LoadData(13);  // state_dispatch_0_1_2
            func_002925c0();
            func_002766b0(0);
            Tz__JmCollection__Setup();
            return;
        }
        if (k == 15) Tz__JmDic__SetupCharaSel();
        return;
    }
    if ((sel != -1 || func_00289310(jiminy_list_sel)) && !state_is_150()) {
        Tz__Jiminy__SetParentSeqNum(0, 2);
        Tz__Jiminy__SetLoopMainFrame();
    }
    if (st == 0 && state_is_150()) func_00287c90(1);  // state_is_150
    if (func_00242848(Tz__MenuBase__PadSE(sel, func_00289310(jiminy_list_sel), 1, (s32)Tz__JmDic__SelCheck, 1)) == 0) {
        switch (sel) {
        case -1: break;
        case -4:
            func_00287da0();
            break;
        case -2:
            Tz__SelHist__FadeOut(0);  // record884_refresh_by_index
            Tz__JmDic__FadeOutAll();
            Tz__Jiminy__FadeOutHelp();
            Tz__Jiminy__SetParentSeqNum(1, 1);
            func_00287c00(13);
            func_00287cc0(2);
            break;
        default: {
            jm_dic_work->cur = Tz__JmDic__GetCur2World(-1);
            func_0028fb28(1, Tz__JmWorldSel__GetId2WorldName(jm_dic_work->cur, 0));
            Tz__JmDic__FadeOutAll();
            Tz__Jiminy__FadeOutHelp();
            s32 a = func_00287bc0();
            s32 b = func_002891e8(jiminy_list_sel);
            func_002765e8(a, b, func_0028b038(jiminy_list_sel));
            func_002765e8(15, 0, 0);
            Tz__Jiminy__SetParentSeqNum(0, 1);
            func_00287c00(15);
            func_00287cc0(2);
            break;
        }
        }
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n0029b378

// 0029b698 (was whole asm in src/anon/batch_w3917.s): sets up a menu page (two windows, ten list rows each with
// its frame, the scroll bar). Natural shapes that mattered: `w2` is assigned right before its own pz_cfo (after
// mc_as(w, cam)), the second table row is passed as tab[1] (no local), `i * step` and the frame address are left
// to the strength reducer, the attribute word is one expression, one `id` for all three reads of tz_menu_priority.
namespace n0029b698 {
extern s32 jiminy_item_image asm("jiminy_item_image");
extern s32 jiminy_item_seq asm("jiminy_item_seq");
extern s32 jiminy_list_sel asm("jiminy_list_sel");
extern s32 jiminy_layout asm("jiminy_layout");
extern s32 jiminy_scroll_bar asm("jiminy_scroll_bar");
extern s32 tz_menu_priority asm("tz_menu_priority");
struct SelState { u32 f0; s8 f4; s8 cnt; };
extern SelState* jm_dic_work asm("jm_dic_work");
void setOffsetPos(void*, s32, s32) asm("func_00138c68");
void reset_alpha(void*) asm("func_001395f8");
void obj_xyoff(void*) asm("func_00139620");
s32 yi_img(s32, s32) asm("func_00236ca8");
s32 yi_cr(void*) asm("func_0023aa78");
s32 yi_unit(void*, s32) asm("func_0023c4b8");
Lay* lay_get(s32) asm("func_0023f1b0");
u8* jm_parent() asm("func_00276348");
s32 jm_curpos(s32) asm("func_00276608");
s32 jm_curtop(s32) asm("func_00276620");
u8* jm_scrbar() asm("func_00276678");
void jm_x(s32) asm("func_00276690");
void jm_hide(s32) asm("func_002766b0");
u8* jm_seqtbl() asm("func_002766d0");
void Tz__Jiminy__CreateCover() asm("Tz__Jiminy__CreateCover");
s32 mb_mode() asm("func_00287bc0");
void sel_set(s32) asm("func_00287cc0");
void Tz__Select__SetItem(s32, s32, s32, s32, s32, s32, s16*, s16*) asm("Tz__Select__SetItem");
Obj* sel_item(s32, s32) asm("func_002891b8");
void Tz__Select__SetCurrent(s32, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void func_0028af28(s32, s32) asm("func_0028af28");
void Tz__Select__SetSelectMax(s32, s32) asm("Tz__Select__SetSelectMax");
void Tz__Select__SetSelectTop(s32, s32) asm("Tz__Select__SetSelectTop");
void Tz__Select__SetPageMode(s32, s32) asm("Tz__Select__SetPageMode");
void set_field28_half(s32, s32) asm("set_field28_half");
void Tz__ScrollBar__Create(s32, s32, s32, s32, u8*, s32, s32, u8*, s32) asm("Tz__ScrollBar__Create");
void Tz__ScrollBar__SetPos(s32, s32) asm("Tz__ScrollBar__SetPos");
void pz_cfo(void*, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
void mc_as(void*, void*) asm("func_0028dcc0");
s32 Tz__SelHist__isExist(s32) asm("Tz__SelHist__isExist");
void Tz__SelHist__Create(s32, s32, s32) asm("Tz__SelHist__Create");
void Tz__JmDic__GetCharaIdx() asm("Tz__JmDic__GetCharaIdx");
void Tz__JmDic__UpdateCharaSel() asm("Tz__JmDic__UpdateCharaSel");
void Tz__JmDic__UpdateNewMark() asm("Tz__JmDic__UpdateNewMark");
void Tz__JmDic__UpdateHelpMess() asm("Tz__JmDic__UpdateHelpMess");
// Sets up the character list of the Journal for the chosen world: creates the
// list and cover and places the cursor.
void Tz__JmDic__SetupCharaSel(void) asm("Tz__JmDic__SetupCharaSel");
void Tz__JmDic__SetupCharaSel(void) {
    s16 tab[2][4];
    s32 step;
    s32 id;
    u8* w2;
    s32 n;
    s32 i;

    u8* cam = jm_parent();
    u8* w = jm_seqtbl();
    if (mb_mode() == 15) {
        if (Tz__SelHist__isExist(1) == 0) Tz__SelHist__Create(1, -1, 1);
    } else {
        if (Tz__SelHist__isExist(0) == 0) Tz__SelHist__Create(0, -1, 0);
    }
    for (i = 0; i < 2; i++) {
        for (s32 j = 0; j < 4; j++) {
            tab[i][j] = 2;
        }
    }
    id = tz_menu_priority - 1;
    Tz__Jiminy__CreateCover();
    pz_cfo(w, id, jiminy_item_seq, jiminy_item_image, jiminy_layout, 90, -1, 0);
    obj_xyoff(w);
    mc_as(w, cam);
    w2 = w + 0x4C8;
    pz_cfo(w2, id, jiminy_item_seq, jiminy_item_image, jiminy_layout, 95, -1, 0);
    obj_xyoff(w2);
    mc_as(w2, cam);
    step = yi_cr(w + 0x18);
    id = tz_menu_priority;
    for (i = 0; i < 10; i++) {
        Tz__Select__SetItem(jiminy_list_sel, i, jiminy_item_seq, jiminy_item_image, jiminy_layout, -1, tab[0], tab[1]);
        Obj* o = sel_item(jiminy_list_sel, i);
        obj_xyoff(o);
        mc_as(o, w);
        setOffsetPos(o, 0, i * step);
        o->x1ac = 3;
        o->x1a4 = (3u << 29) | 8;
        reset_alpha(o);
        Cur* c = (Cur*)(w + 0xA998) + i;
        pz_cfo(c, id + 1, jiminy_item_seq, jiminy_item_image, jiminy_layout, 2, -1, 0);
        mc_as(c, o);
    }
    Tz__JmDic__GetCharaIdx();
    s32 cnt = jm_dic_work->cnt;
    s32 a0 = jm_curpos(15);
    s32 a1 = jm_curtop(15);
    Tz__Select__SetSelectMax(jiminy_list_sel, cnt ? cnt : 1);
    Tz__Select__SetCurrent(jiminy_list_sel, a0, 0, -1, -1);
    Tz__Select__SetSelectTop(jiminy_list_sel, a1);
    Tz__Select__SetPageMode(jiminy_list_sel, 1);
    set_field28_half(jiminy_list_sel, 10);
    if (cnt == 0) {
        jm_x(1);
        func_0028af28(jiminy_list_sel, 16);
    }
    id = tz_menu_priority;
    if (cnt > 10) n = cnt; else n = 10;
    s32 a = yi_unit(lay_get(jiminy_layout), jiminy_item_seq);
    s32 b = yi_img(lay_get(jiminy_layout)->img, jiminy_item_image);
    Tz__ScrollBar__Create(jiminy_scroll_bar, id, a, b, jm_scrbar(), n, 10, w2, 0);
    Tz__ScrollBar__SetPos(jiminy_scroll_bar, a1);
    Tz__JmDic__UpdateCharaSel();
    Tz__JmDic__UpdateNewMark();
    Tz__JmDic__UpdateHelpMess();
    jm_hide(1);
    sel_set(0);
}
}  // namespace n0029b698
