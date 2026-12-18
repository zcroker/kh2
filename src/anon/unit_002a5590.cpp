/*
 * System overview: Tz__JmBattle__SetupInfo : Jiminy battle page setup: two fade objects, the list
 *   item and the cursor objects, the limit entry text into jm_battle_work+31, then the list and
 *   scroll bar.
 * Classes: Tz::JmBattle (1).
 * Functions: Tz::JmBattle::SetupInfo.
 * Uses: Tz::Select, YS::MESSAGE, Tz::JmBattle, Tz::ScrollBar, Tz::Jiminy, jiminy_item_image,
 *   jiminy_item_seq, jiminy_layout, jiminy_list_sel.
 */
// 002a5590 Tz__JmBattle__SetupInfo (was whole asm in src/anon/batch_w3950.s): Jiminy battle page setup: two fade
// objects, the list item and the cursor objects, the limit entry text into jm_battle_work+31, then the list and
// scroll bar. Same template as 0029f520 (unit_0029f220.cpp) and 002b01d8 (unit_002af748.cpp): one variable m holds
// n-1 and the second read of tz_menu_priority, the item block is a one-iteration loop that starts with fl |= 8.
#include "../common/types.h"
extern "C" {
u8* jm_parent(void) asm("func_00276348");
u8* jm_seqtbl(void) asm("func_002766d0");
u8* jm_scrbar(void) asm("func_00276678");
void jm_hide(s32) asm("func_00276690");
void Tz__Jiminy__CreateCover(void);
void pz_cfo(void*, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
void obj_xyoff(void*) asm("func_00139620");
void mc_as(void*, void*) asm("func_0028dcc0");
void* lay_get(s32) asm("func_0023f1b0");
s32 yi_unit(void*, s32) asm("func_0023c4b8");
s32 yi_img(void*, s32) asm("func_00236ca8");
void func_0028bae0(s32, s32, s32, s32, u8*, s32, s32, u8*, s32) asm("Tz__ScrollBar__Create");
void sel_set(s32) asm("func_00287cc0");
extern s32 tz_menu_priority;
extern s32 jiminy_item_seq;
extern s32 jiminy_item_image;
extern s32 D_0035f210 asm("jiminy_layout");
extern s32 D_0035f214 asm("jiminy_scroll_bar");
struct Lay { u8 pad[40]; void* img; };
void Tz__Select__SetItem(s32, s32, s32, s32, s32, s32, s16*, s16*);
struct Obj { u8 pad[408]; s32 x198; u8 pad2[8]; s32 x1a4; u8 pad3[4]; s32 x1ac; s32 x1b0; void* x1b4; };
Obj* sel_item(s32, s32) asm("func_002891b8");
void reset_alpha(Obj*) asm("func_001395f8");
void mc_create(Obj*, s32, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d980");
s32 seq_px(void*) asm("func_0023aa18");
s32 seq_py(void*) asm("func_0023aa38");
void spr_off(void*, s32, s32) asm("func_00138c68");
void Tz__JmBattle__DrawMess(void);
struct Ent { u16 x0; u16 x2; u16 x4; };
Ent* func_002a6368(s32) asm("jmbattle_get_entry");
s32 jm_selpos(s32) asm("func_00276638");
struct RD { s8 x0; s8 x1; s8 x2; s8 x3; u16 x4; s8 items[1]; };
extern RD* D_0035f5ec asm("jm_battle_work");
extern Obj* D_0035f5f0;
s32 yi_cr(void*) asm("func_0023aa78");
s32 YS__MESSAGE__Get(u32);
s32 func_00192b80(s32) asm("YS__MESSAGE__count_lines");
s32 lim_entry(s32) asm("func_001d44d8");
s32 lim_en(s32) asm("func_001d4550");
s32 func_00192cc0(u8*, u32*, ...) asm("YS__MESSAGE__Sprintf");
extern u32 D_00374ba8;
s32 func_00192b30(s32);
void func_00192c90(s32, u8*);
void Tz__Select__SetSelectMax(s32, s32);
void Tz__Select__SetCurrent(s32, s32, s32, s32, s32);
void func_0028afd0(s32, s32) asm("Tz__Select__SetSelectTop");
void Tz__ScrollBar__SetPos(s32, s32);
u32 sel_gen(s32) asm("func_0028af88");
void sel_sen(s32, u32) asm("func_0028af18");
s32 func_002a6290(void) asm("Tz__JmBattle__GetEnableCnt");
void Tz__Select__SetPageMode(s32, s32);
void func_0028b248(s32, s32) asm("set_field28_half");
void sel_loop(s32, s32) asm("func_0028b1e8");
void func_002a65a0(void) asm("select_id_by_state");
extern s32 D_0035f200 asm("jiminy_list_sel");
}
extern "C" void func_002a5590(void) asm("Tz__JmBattle__SetupInfo");
extern "C" void func_002a5590(void) {
    s32 i; s32 pg; u8* seq2; Obj* c; s32 m; s32 n; Obj* t; Obj* d; s32 x;
    u8* sb;
    u8* par = jm_parent();
    u8* seq = jm_seqtbl();
    jm_hide(1);
    s16 h[2][4]; u32 fl;
    for (i = 0; i < 2; i++)
        for (s32 j = 0; j < 4; j++) h[i][j] = 2;
    fl = 0x60000000;
    n = tz_menu_priority;
    seq2 = seq + 1224;
    sb = seq + 3400;
    Tz__Jiminy__CreateCover();
    m = n - 1;
    pz_cfo(seq, m, jiminy_item_seq, jiminy_item_image, D_0035f210, 97, -1, 0);
    obj_xyoff(seq);
    mc_as(seq, par);
    c = (Obj*)(seq + 3376);
    pz_cfo(seq2, m, jiminy_item_seq, jiminy_item_image, D_0035f210, 100, -1, 0);
    obj_xyoff(seq2);
    mc_as(seq2, par);
    for (i = 0; i < 1; i++) {
    fl |= 8;
    Tz__Select__SetItem(D_0035f200, i, jiminy_item_seq, jiminy_item_image, D_0035f210, -1, h[0], h[1]);
    t = sel_item(D_0035f200, i);
    obj_xyoff(t);
    mc_as(t, seq);
    t->x1ac = 3;
    t->x1a4 = fl;
    reset_alpha(t);
    t->x1b4 = (void*)Tz__JmBattle__DrawMess;
    }
    pg = 1;
    mc_create(c, n, jiminy_item_seq, jiminy_item_image, D_0035f210, 99, -1, -1, 0);
    obj_xyoff(c);
    mc_as(c, par);
    c->x1ac = 3;
    c->x1a4 = fl;
    reset_alpha(c);
    d = D_0035f5f0;
    mc_create(d, n + 1, jiminy_item_seq, jiminy_item_image, D_0035f210, 2, -1, -1, 0);
    obj_xyoff(seq);
    mc_as(d, c);
    x = seq_px(sb);
    spr_off(d, x, seq_py(sb));
    d->x1ac = 3;
    d->x1b0 = pg;
    d->x1a4 = fl;
    d->x198 = (s32)((u8*)D_0035f5ec + 31);
    s32 k = jm_selpos(37);
    Ent* e = func_002a6368(D_0035f5ec->items[k]);
    D_0035f5ec->x4 = e->x4;
    D_0035f5ec->x2 = yi_cr(seq + 24);
    D_0035f5ec->x1 = func_00192b80(YS__MESSAGE__Get(e->x4));
    c->x198 = YS__MESSAGE__Get(e->x2);
    s32 len = func_00192b30(func_00192cc0((u8*)D_0035f5ec + 31, &D_00374ba8, lim_en(lim_entry(e->x0))));
    func_00192c90(YS__MESSAGE__Get(19206), (u8*)D_0035f5ec + len + 31);
    s8 v = D_0035f5ec->x1;
    if (v >= 10) pg = v - 8;
    Tz__Select__SetSelectMax(D_0035f200, pg);
    Tz__Select__SetCurrent(D_0035f200, 0, 0, -1, -1);
    func_0028afd0(D_0035f200, 0);
    m = tz_menu_priority;
    s32 u = yi_unit(lay_get(D_0035f210), jiminy_item_seq);
    s32 im = yi_img(((Lay*)lay_get(D_0035f210))->img, jiminy_item_image);
    func_0028bae0(D_0035f214, m, u, im, jm_scrbar(), D_0035f5ec->x1, 9, seq2, 0);
    Tz__ScrollBar__SetPos(D_0035f214, 0);
    u32 en = sel_gen(D_0035f200);
    en = func_002a6290() < 2 ? en : en | 0xc000;
    sel_sen(D_0035f200, en & ~0x10);
    if (pg >= 2) {
        Tz__Select__SetPageMode(D_0035f200, 1);
        func_0028b248(D_0035f200, 9);
    }
    sel_loop(D_0035f200, 0);
    func_002a65a0();
    sel_set(0);
}
