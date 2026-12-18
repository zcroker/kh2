/*
 * System overview: setup of a Jiminy's Journal list page (Tz::JmBattle::SetupTop).
 * What it does in the game: builds the two frame objects, then up to 10 list rows (the Select item,
 *   its menu cursor and fade object, each row lower than the one before), then the page and scroll
 *   bar.
 * Connections: Tz::Jiminy, Tz::Select, Tz::SelHist, YI::SEQUENCE and the jiminy item images; the
 *   info page is set up in unit_002a5590.cpp.
 */
// Linked unit 0x002a4e38-0x002a52b0 (Jiminy list menu set-up; was whole asm in src/anon/batch_w3942.s).
#include "../common/types.h"

namespace n002a4e38 {
u8* jm_parent(void) asm("_ZN2Tz6Jiminy9GetParentEv");
u8* jm_seqtbl(void) asm("_ZN2Tz6Jiminy9GetSeqTblEv");
u8* jm_scrbar(void) asm("_ZN2Tz6Jiminy15GetScrBarSeqTblEv");
void Tz__JmBattle__GetEnableLimit(void) asm("Tz__JmBattle__GetEnableLimit");
s32 Tz__SelHist__isExist(s32) asm("Tz__SelHist__isExist");
void Tz__SelHist__Create(s32, s32, s32) asm("Tz__SelHist__Create");
void Tz__Jiminy__CreateCover(void) asm("Tz__Jiminy__CreateCover");
void pz_cfo(void*, s32, s32, s32, s32, s32, s32, s32) asm("_ZN2Tz5Pause16CreateFadeObjectEz");
void obj_xyoff(void*) asm("_ZN2dk5Obj2D17getSeqPraramXYOffEv");
void mc_as(void*, void*) asm("_ZN2Tz10MenuCursor12AttachSpriteEz");
s32 yi_cr(void*) asm("_ZN2YI8SEQUENCE10GetParamCrEv");
s32 yi_x(void*) asm("_ZN2YI8SEQUENCE9GetParamXEv");
s32 yi_y(void*) asm("_ZN2YI8SEQUENCE9GetParamYEv");
void* lay_get(s32) asm("_ZN2Tz6Layout9getLayoutEv");
s32 yi_unit(void*, s32) asm("_ZN2YI6LAYOUT15GetSequenceUnitEi");
s32 yi_img(void*, s32) asm("_ZN2YI12IMAGE_FREEZE8GetImageEi");
void Tz__ScrollBar__Create(s32, s32, s32, s32, u8*, s32, s32, u8*, s32) asm("Tz__ScrollBar__Create");
void sel_set(s32) asm("_ZN2Tz8Selector8SetStateEi");
s32 mb_mode(void) asm("_ZN2Tz8MenuBase7GetModeEv");
s32 jm_curpos(s32) asm("_ZN2Tz6Jiminy9GetCurPosEi");
s32 jm_curtop(s32) asm("_ZN2Tz6Jiminy12GetCurTopPosEi");
void jm_hidel(s32) asm("_ZN2Tz6Jiminy18SetHideLightCursorEb");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern s32 jiminy_item_seq asm("jiminy_item_seq");
extern s32 jiminy_item_image asm("jiminy_item_image");
extern s32 jiminy_layout asm("jiminy_layout");
extern s32 jiminy_scroll_bar asm("jiminy_scroll_bar");
extern s32 jiminy_list_sel asm("jiminy_list_sel");
struct Lay { u8 pad[40]; void* img; };
struct Obj { u8 pad[408]; void* x198; u8 pad2[8]; s32 x1a4; u8 pad3[4]; s32 x1ac; s32 x1b0; };
struct Fade { u8 pad[408]; };
void Tz__Select__SetItem(s32, s32, s32, s32, s32, s32, s16*, s16*) asm("Tz__Select__SetItem");
Obj* sel_item(s32, s32) asm("_ZN2Tz6Select10GetItemPtrEi");
void reset_alpha(Obj*) asm("_ZN2dk5Obj2D17resetSeqAlphaOnlyEv");
void set_off(Obj*, s32, s32) asm("_ZN2dk6Sprite12setOffsetPosEii");
void mc_create(Obj*, s32, s32, s32, s32, s32, s32, s32, s32) asm("_ZN2Tz10MenuCursor6CreateEz");
void Tz__Select__SetSelectMax(s32, s32) asm("Tz__Select__SetSelectMax");
void Tz__Select__SetCurrent(s32, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void Tz__Select__SetSelectTop(s32, s32) asm("Tz__Select__SetSelectTop");
void Tz__Select__SetPageMode(s32, s32) asm("Tz__Select__SetPageMode");
void set_field28_half(s32, s32) asm("set_field28_half");
void Tz__JmBattle__UpdateTopList(void) asm("Tz__JmBattle__UpdateTopList");
void Tz__JmBattle__UpdateNewMark(void) asm("Tz__JmBattle__UpdateNewMark");
void select_id_by_state(void) asm("select_id_by_state");
extern u8* jm_battle_work asm("jm_battle_work");
extern Obj* D_0035f5f0 asm("D_0035f5f0");
/*TARGET 002a4e38*/
// Builds the two frame objects, then one row per list entry (at most 10): the Select item, its MenuCursor and its
// fade object, each row `cr` lower than the one before; then the page and scroll bar set-up.
// Notes for matching: the draw priority is kept as `tz_menu_priority - 1` and the rows use n + 1 and n + 2; the same
// variable takes the fresh value for the scroll bar at the end. The row offset is `i * cr` and the fade object
// `base + i` (the loop pass makes the stepping registers). The cursor address is taken at the top of the row
// and again after the item is done: the first one only fixes the order in which the stepping registers are set up.
void Tz__JmBattle__SetupTop(void) asm("Tz__JmBattle__SetupTop");
void Tz__JmBattle__SetupTop(void) {
    u8* par = jm_parent();
    u8* seq = jm_seqtbl();
    Tz__JmBattle__GetEnableLimit();
    if (!Tz__SelHist__isExist(0)) Tz__SelHist__Create(0, -1, 0);
    s16 h[2][4];
    s32 i;
    s32 cr, cnt, x, y;
    u8* seq2;
    for (i = 0; i < 2; i++)
        for (s32 j = 0; j < 4; j++) h[i][j] = 2;
    s32 n = tz_menu_priority - 1;
    Tz__Jiminy__CreateCover();
    seq2 = seq + 1224;
    pz_cfo(seq, n, jiminy_item_seq, jiminy_item_image, jiminy_layout, 110, -1, 0);
    obj_xyoff(seq);
    mc_as(seq, par);
    pz_cfo(seq2, n, jiminy_item_seq, jiminy_item_image, jiminy_layout, 111, -1, 0);
    obj_xyoff(seq2);
    mc_as(seq2, par);
    cr = yi_cr(seq + 24);
    x = yi_x(seq + 24);
    y = yi_y(seq + 24);
    cnt = 10;
    s32 t = *(s8*)jm_battle_work;
    if (t < 10) cnt = t;
    for (i = 0; i < cnt; i++) {
        Obj* p = &D_0035f5f0[i];
        Tz__Select__SetItem(jiminy_list_sel, i, jiminy_item_seq, jiminy_item_image, jiminy_layout, -1, h[0], h[1]);
        Obj* it = sel_item(jiminy_list_sel, i);
        obj_xyoff(it);
        mc_as(it, seq);
        set_off(it, 0, i * cr);
        it->x1ac = 3;
        it->x1a4 = 0x60000008;
        reset_alpha(it);
        p = &D_0035f5f0[i];
        mc_create(p, n + 1, jiminy_item_seq, jiminy_item_image, jiminy_layout, 2, -1, -1, 0);
        obj_xyoff(seq);
        mc_as(p, seq);
        set_off(p, x, y + i * cr);
        p->x1ac = 3;
        p->x1a4 = 0x60000008;
        p->x1b0 = 1;
        p->x198 = jm_battle_work + i * 16 + 31;
        Fade* c = (Fade*)(seq + 0xa998) + i;
        pz_cfo(c, n + 2, jiminy_item_seq, jiminy_item_image, jiminy_layout, 2, -1, 0);
        mc_as(c, p);
    }
    s32 num = *(s8*)jm_battle_work;
    Tz__Select__SetCurrent(jiminy_list_sel, jm_curpos(mb_mode()), 0, -1, -1);
    Tz__Select__SetSelectMax(jiminy_list_sel, num);
    Tz__Select__SetSelectTop(jiminy_list_sel, jm_curtop(mb_mode()));
    if (num >= 2) {
        Tz__Select__SetPageMode(jiminy_list_sel, 1);
        set_field28_half(jiminy_list_sel, 10);
    }
    n = tz_menu_priority;
    if (num > 10) cnt = num; else cnt = 10;
    s32 u = yi_unit(lay_get(jiminy_layout), jiminy_item_seq);
    s32 im = yi_img(((Lay*)lay_get(jiminy_layout))->img, jiminy_item_image);
    Tz__ScrollBar__Create(jiminy_scroll_bar, n, u, im, jm_scrbar(), cnt, 10, seq2, 0);
    Tz__JmBattle__UpdateTopList();
    Tz__JmBattle__UpdateNewMark();
    select_id_by_state();
    jm_hidel(1);
    sel_set(0);
}
}  // namespace n002a4e38
