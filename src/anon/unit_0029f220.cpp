/*
 * System overview: the Ansem Reports page of Jiminy's Journal (Tz::JmAnsem).
 * What it does in the game: moves the cursor on the list of reports, opens a report or goes back,
 *   and builds the text page of the chosen report.
 * Main functions: Tz::JmAnsem::CtrlTop, SetupInfo.
 * Globals: jiminy_list_sel, jiminy_layout, jiminy_scroll_bar, jiminy_item_image.
 * Connections: Tz::Jiminy, Tz::Select, Tz::ScrollBar and YS::MESSAGE.
 */
// Linked unit 0x0029f220-0x0029f938.
#include "../common/types.h"

// 0029f220 (was src/anon/batch_w1611.cpp)
namespace n0029f220 {
extern void* jiminy_list_sel asm("jiminy_list_sel");
s32 func_00242848(s32) asm("func_00242848");
void Tz__Jiminy__LoadData(s32) asm("Tz__Jiminy__LoadData");
void Tz__Jiminy__SetLoopMainFrame() asm("Tz__Jiminy__SetLoopMainFrame");
void Tz__Jiminy__SetParentSeqNum(s32, s32) asm("Tz__Jiminy__SetParentSeqNum");
s32 func_00276358() asm("func_00276358");
s32 Tz__Jiminy__isExistParent() asm("Tz__Jiminy__isExistParent");
s32 state_is_150() asm("state_is_150");
void func_002765e8(s32, s32, s32) asm("func_002765e8");
void func_002766b0(s32) asm("func_002766b0");
s32 Tz__Jiminy__isExistSeqTbl() asm("Tz__Jiminy__isExistSeqTbl");
void Tz__Jiminy__FadeOutHelp() asm("Tz__Jiminy__FadeOutHelp");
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
s32 func_002891e8(void*) asm("func_002891e8");
s32 func_00289310(void*) asm("func_00289310");
s32 select_update_input(void*) asm("select_update_input");
s32 func_0028acc8(void*) asm("func_0028acc8");
void func_0028af18(void*, s32) asm("func_0028af18");
s32 func_0028b038(void*) asm("func_0028b038");
void Tz__SelHist__FadeOut(s32) asm("Tz__SelHist__FadeOut");
void func_002925c0() asm("func_002925c0");
s32 func_00292630() asm("func_00292630");
void Tz__JmCollection__Setup() asm("Tz__JmCollection__Setup");
void Tz__JmAnsem__FadeOutAll() asm("Tz__JmAnsem__FadeOutAll");
void Tz__JmAnsem__LeaveAll() asm("Tz__JmAnsem__LeaveAll");
void Tz__JmAnsem__SetupInfo() asm("Tz__JmAnsem__SetupInfo");
extern char D_002a0518[] asm("D_002a0518");
// Per-frame control of the Ansem report list in the Journal: moves the cursor,
// opens a report or goes back to the parent page.
/*TARGET 0029f220*/
void Tz__JmAnsem__CtrlTop(void) asm("Tz__JmAnsem__CtrlTop");
void Tz__JmAnsem__CtrlTop(void) {
    s32 sel = select_update_input(jiminy_list_sel);
    s32 st = func_00287cd0();
    func_00287bc0();
    if (st == 2) {
        if (Tz__Jiminy__isExistParent() || func_0028acc8(jiminy_list_sel) || Tz__Jiminy__isExistSeqTbl()) {
            if (sel != -1) {
                menu_pad_mask_add(0);
                Tz__JmAnsem__LeaveAll();
            }
            return;
        }
        if (func_00292630()) return;
        Tz__JmAnsem__LeaveAll();
        func_00287c30();
        s32 mode = func_00287bc0();
        func_0028af18(jiminy_list_sel, 0x73);
        Tz__Jiminy__SetParentSeqNum(func_00276358(), 0);
        if (mode == 13) {
            Tz__Jiminy__LoadData(13);
            func_002925c0();
            func_002766b0(0);
            Tz__JmCollection__Setup();
        } else if (mode == 25) {
            Tz__JmAnsem__SetupInfo();
        }
        return;
    }
    if ((sel != -1 || func_00289310(jiminy_list_sel)) && !state_is_150()) {
        Tz__Jiminy__SetParentSeqNum(0, 2);
        Tz__Jiminy__SetLoopMainFrame();
    }
    if (st == 0 && state_is_150()) {
        func_00287c90(1);
    }
    if (!func_00242848(Tz__MenuBase__PadSE(sel, func_00289310(jiminy_list_sel), 1, D_002a0518, 1))) {
        switch (sel) {
        default:
            Tz__JmAnsem__FadeOutAll();
            Tz__Jiminy__FadeOutHelp();
            Tz__Jiminy__SetParentSeqNum(0, 1);
            func_00287c00(25);
            func_00287cc0(2);
            {
                s32 a = func_00287bc0();
                s32 b = func_002891e8(jiminy_list_sel);
                func_002765e8(a, b, func_0028b038(jiminy_list_sel));
            }
            break;
        case -4:
            {
                s32 a = func_00287bc0();
                s32 b = func_002891e8(jiminy_list_sel);
                func_002765e8(a, b, func_0028b038(jiminy_list_sel));
            }
            func_00287da0();
            break;
        case -1:
            break;
        case -2:
            Tz__SelHist__FadeOut(0);
            Tz__JmAnsem__FadeOutAll();
            Tz__Jiminy__FadeOutHelp();
            Tz__Jiminy__SetParentSeqNum(1, 1);
            func_00287c00(13);
            func_00287cc0(2);
            {
                s32 a = func_00287bc0();
                s32 b = func_002891e8(jiminy_list_sel);
                func_002765e8(a, b, func_0028b038(jiminy_list_sel));
            }
            break;
        }
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n0029f220

// 0029f520 (was whole asm in src/anon/batch_w3907.s): builds the pause-menu Jiminy page (two fade objects, one
// list item, the selector cursor, scroll bar). The item and the cursor are each set up in a one-iteration loop.
namespace n0029f520 {
u8* jm_parent(void) asm("func_00276348");
u8* jm_seqtbl(void) asm("func_002766d0");
u8* jm_scrbar(void) asm("func_00276678");
void Tz__Jiminy__CreateCover(void) asm("Tz__Jiminy__CreateCover");
void pz_cfo(void*, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
void obj_xyoff(void*) asm("func_00139620");
void mc_as(void*, void*) asm("func_0028dcc0");
void* lay_get(s32) asm("func_0023f1b0");
s32 yi_unit(void*, s32) asm("func_0023c4b8");
s32 yi_img(void*, s32) asm("func_00236ca8");
void Tz__ScrollBar__Create(s32, s32, s32, s32, u8*, s32, s32, u8*, s32) asm("Tz__ScrollBar__Create");
void sel_set(s32) asm("func_00287cc0");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern s32 jiminy_item_seq asm("jiminy_item_seq");
extern s32 jiminy_item_image asm("jiminy_item_image");
extern s32 jiminy_layout asm("jiminy_layout");
extern s32 jiminy_scroll_bar asm("jiminy_scroll_bar");
struct Lay { u8 pad[40]; void* img; };
void Tz__Select__SetItem(s32, s32, s32, s32, s32, s32, s16*, s16*) asm("Tz__Select__SetItem");
struct Obj { u8 pad[408]; s32 x198; u8 pad2[8]; u32 x1a4; u8 pad3[4]; s32 x1ac; s32 x1b0; void* x1b4; };
Obj* sel_item(s32, s32) asm("func_002891b8");
void reset_alpha(Obj*) asm("func_001395f8");
void mc_create(Obj*, s32, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d980");
void Tz__JmAnsem__DrawMess(void) asm("Tz__JmAnsem__DrawMess");
struct Ent2 { u8 pad[2]; u16 x2; u16 x4; };
Ent2* obj4_entry_by_index(s32) asm("obj4_entry_by_index");
s32 jm_selpos(s32) asm("func_00276638");
struct RD { s8 x0; s8 x1; s8 x2; s8 x3; u16 x4; s8 items[1]; };
extern RD* jm_ansem_work asm("jm_ansem_work");
s32 yi_cr(void*) asm("func_0023aa78");
s32 YS__MESSAGE__Get(u32) asm("YS__MESSAGE__Get");
s32 YS__MESSAGE__count_lines(s32) asm("YS__MESSAGE__count_lines");
void Tz__Select__SetSelectMax(s32, s32) asm("Tz__Select__SetSelectMax");
void Tz__Select__SetCurrent(s32, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void Tz__Select__SetSelectTop(s32, s32) asm("Tz__Select__SetSelectTop");
void jm_hide(s32) asm("func_00276690");
void Tz__ScrollBar__SetPos(s32, s32) asm("Tz__ScrollBar__SetPos");
u32 sel_gen(s32) asm("func_0028af88");
void sel_sen(s32, u32) asm("func_0028af18");
s32 Tz__JmAnsem__GetEnableCnt(void) asm("Tz__JmAnsem__GetEnableCnt");
void Tz__Select__SetPageMode(s32, s32) asm("Tz__Select__SetPageMode");
void set_field28_half(s32, s32) asm("set_field28_half");
void sel_loop(s32, s32) asm("func_0028b1e8");
void select_id_by_state_b(void) asm("select_id_by_state_b");
extern s32 jiminy_list_sel asm("jiminy_list_sel");
// Sets up the text page of the chosen Ansem report: creates the list and cover
// and fills it with the report's text lines.
void Tz__JmAnsem__SetupInfo(void) asm("Tz__JmAnsem__SetupInfo");
void Tz__JmAnsem__SetupInfo(void) {
    s32 i; s32 pg; u8* seq2; Obj* c; s32 m; s32 n;
    u8* par = jm_parent();
    u8* seq = jm_seqtbl();
    jm_hide(1);
    s16 h[2][4];
    for (i = 0; i < 2; i++)
        for (s32 j = 0; j < 4; j++) h[i][j] = 2;
    n = tz_menu_priority;
    m = n - 1;
    Tz__Jiminy__CreateCover();
    pz_cfo(seq, m, jiminy_item_seq, jiminy_item_image, jiminy_layout, 97, -1, 0);
    obj_xyoff(seq);
    mc_as(seq, par);
    seq2 = seq + 1224;
    pz_cfo(seq2, m, jiminy_item_seq, jiminy_item_image, jiminy_layout, 100, -1, 0);
    c = (Obj*)(seq + 3376);
    obj_xyoff(seq2);
    mc_as(seq2, par);
    for (i = 0; i < 1; i++) {
    Tz__Select__SetItem(jiminy_list_sel, i, jiminy_item_seq, jiminy_item_image, jiminy_layout, -1, h[0], h[1]);
    obj_xyoff(sel_item(jiminy_list_sel, i));
    mc_as(sel_item(jiminy_list_sel, i), seq);
    sel_item(jiminy_list_sel, i)->x1ac = 3;
    sel_item(jiminy_list_sel, i)->x1a4 = 0x60000008;
    reset_alpha(sel_item(jiminy_list_sel, i));
    }
    sel_item(jiminy_list_sel, 0)->x1b4 = (void*)Tz__JmAnsem__DrawMess;
    pg = 1;
    for (i = 0; i < 1; i++) {
    mc_create(c, n, jiminy_item_seq, jiminy_item_image, jiminy_layout, 98, -1, -1, 0);
    obj_xyoff(c);
    mc_as(c, par);
    c->x1a4 = 0x60000008;
    c->x1ac = 3;
    reset_alpha(c);
    c->x1b0 = 2;
    }
    s32 sp = jm_selpos(24);
    Ent2* e = obj4_entry_by_index(jm_ansem_work->items[sp]);
    jm_ansem_work->x4 = e->x4;
    jm_ansem_work->x2 = yi_cr(seq + 24);
    jm_ansem_work->x1 = YS__MESSAGE__count_lines(YS__MESSAGE__Get(e->x4));
    c->x198 = YS__MESSAGE__Get(e->x2);
    s8 v = jm_ansem_work->x1;
    if (v >= 10) pg = v - 8;
    Tz__Select__SetSelectMax(jiminy_list_sel, pg);
    Tz__Select__SetCurrent(jiminy_list_sel, 0, 0, -1, -1);
    Tz__Select__SetSelectTop(jiminy_list_sel, 0);
    m = tz_menu_priority;
    s32 u = yi_unit(lay_get(jiminy_layout), jiminy_item_seq);
    s32 im = yi_img(((Lay*)lay_get(jiminy_layout))->img, jiminy_item_image);
    Tz__ScrollBar__Create(jiminy_scroll_bar, m, u, im, jm_scrbar(), jm_ansem_work->x1, 9, seq2, 0);
    Tz__ScrollBar__SetPos(jiminy_scroll_bar, 0);
    u32 en = sel_gen(jiminy_list_sel);
    en = Tz__JmAnsem__GetEnableCnt() < 2 ? en : en | 0xc000;
    sel_sen(jiminy_list_sel, en & ~0x10);
    if (pg >= 2) {
        Tz__Select__SetPageMode(jiminy_list_sel, 1);
        set_field28_half(jiminy_list_sel, 9);
    }
    sel_loop(jiminy_list_sel, 0);
    select_id_by_state_b();
    sel_set(0);
}
}  // namespace n0029f520
