/*
 * System overview: Journal Album page (Tz::JmAlbum) and Collection page.
 * What it does in the game: the photo Album in Jiminy's Journal: builds the list of owned photos,
 * loads the photo pictures, turns pages, shows the selected photo with its text and "new" marks;
 * plus setup and exit of the Collection page.
 * Main classes: Tz::JmAlbum (Setup, Control, PhotoSetup/PhotoControl, MovePage, RequestGraLoad,
 * FileAlloc, DrawUpdate, UpdateMess, UpdateNewMark, FadeOutAll/LeaveAll) and Tz::JmCollection
 * (Setup, LeaveAll, Exit).
 * Connections: Tz::Jiminy (LoadData, CreateCover, main frame L/R messages, help).
 */
// Linked unit 0x00297e68-0x00299920 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "tiny_auto80_solver_structs.hpp"
#include <stdarg.h>
#include "../tozawa/jm_album.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../tozawa/jm_collection.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "unit_002982f0_structs.hpp"

// Globals reached by address (symbols for the shiftable build).
extern u8 SR_0035f5a9 asm("jm_collection_gra_created");

// 00297e68 (album menu setup; was whole asm src/anon/batch_w3900.s)
namespace n00297e68 {
u8* jm_parent(void) asm("_ZN2Tz6Jiminy9GetParentEv");
u8* jm_seqtbl(void) asm("_ZN2Tz6Jiminy9GetSeqTblEv");
s32 Tz__SelHist__isExist(s32) asm("Tz__SelHist__isExist");
void Tz__SelHist__Create(s32, s32, s32) asm("Tz__SelHist__Create");
void Tz__Jiminy__CreateCover(void) asm("Tz__Jiminy__CreateCover");
void select_clear_items(s32) asm("select_clear_items");
void pz_cfo(void*, s32, s32, s32, s32, s32, s32, s32) asm("_ZN2Tz5Pause16CreateFadeObjectEz");
void obj_xyoff(void*) asm("_ZN2dk5Obj2D17getSeqPraramXYOffEv");
void mc_as(void*, void*) asm("_ZN2Tz10MenuCursor12AttachSpriteEz");
s32 yi_cr(void*) asm("_ZN2YI8SEQUENCE10GetParamCrEv");
void sel_set(s32) asm("_ZN2Tz8Selector8SetStateEi");
s32 mb_mode(void) asm("_ZN2Tz8MenuBase7GetModeEv");
s32 jm_curpos(s32) asm("_ZN2Tz6Jiminy9GetCurPosEi");
void jm_savecur(s32, s32, s32) asm("_ZN2Tz6Jiminy10SaveCurPosEiii");
void jm_hidel(s32) asm("_ZN2Tz6Jiminy18SetHideLightCursorEb");
void jm_hide(s32) asm("_ZN2Tz6Jiminy13SetHideCursorEb");
s8* jm_info(void) asm("_ZN2Tz6Jiminy11GetMenuInfoEv");
u8* jmi_data(s32) asm("_ZN2Tz6JmInfo7GetDataEi");
s32 jmi_album(void*) asm("_ZN2Tz6JmInfo13isEnableAlbumEPKNS_15JmAlbumDataInfoE");
void sel_dis(s32, s32) asm("_ZN2Tz6Select16SetDisableButtonEj");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern s32 jiminy_item_seq asm("jiminy_item_seq");
extern s32 jiminy_item_image asm("jiminy_item_image");
extern s32 jiminy_layout asm("jiminy_layout");
extern s32 jiminy_list_sel asm("jiminy_list_sel");
extern s8 D_0035f5a0 asm("D_0035f5a0");
extern s8 jm_album_load_index asm("jm_album_load_index");
extern s8 jm_album_file_requested asm("jm_album_file_requested");
extern s8 jm_album_gra_load_requested asm("jm_album_gra_load_requested");
struct Fade { u8 pad[408]; };
struct Obj { u8 pad[408]; void* x198; u8 pad2[8]; s32 x1a4; u8 pad3[4]; s32 x1ac; s32 x1b0; u8 pad4[4]; };
void Tz__Select__SetItem(s32, s32, s32, s32, s32, s32, s16*, s16*) asm("Tz__Select__SetItem");
Obj* sel_item(s32, s32) asm("_ZN2Tz6Select10GetItemPtrEi");
void reset_alpha(Obj*) asm("_ZN2dk5Obj2D17resetSeqAlphaOnlyEv");
void set_off(Obj*, s32, s32) asm("_ZN2dk6Sprite12setOffsetPosEii");
void spr_num(Fade*, s32) asm("_ZN2dk6Sprite6setNumEi");
void Tz__Select__SetSelectMax(s32, s32) asm("Tz__Select__SetSelectMax");
void Tz__Select__SetCurrent(s32, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void jmalbum_build_id_list(void) asm("jmalbum_build_id_list");
void select_id_by_state_c(void) asm("select_id_by_state_c");
void Tz__JmAlbum__UpdateNewMark(void) asm("Tz__JmAlbum__UpdateNewMark");
void memset(void*, s32, s32) asm("memset");
void* YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
void Tz__MenuUtil__MakeQuestionStr(s32, void*, s32) asm("Tz__MenuUtil__MakeQuestionStr");
s32 func_002983d8(s32) asm("func_002983d8");
s32 Tz__JmNewInfo__isAlbumNew(s32, s32) asm("Tz__JmNewInfo__isAlbumNew");
s32 Tz__JmNewInfo__isAlbumHist(s32, s32) asm("Tz__JmNewInfo__isAlbumHist");
struct Name { u8 b[64]; };
struct Seq { u8 pad[0x110a0]; Name names[10]; };
struct Album { u8 pad[8]; u16 msg; u8 pad2[2]; };
struct List { s32 count; s16 ids[1]; };
extern List* jm_album_id_list asm("jm_album_id_list");
void msg_dup2(void*, void*) asm("_ZNK2YS7MESSAGE3dupEPc");
extern s32 jm_album_mark_seq_hist asm("jm_album_mark_seq_hist");
extern s32 D_bc asm("D_003747bc");
// Sets up the Journal photo album: builds the list of owned photos with their
// names and places the cursor.
void Tz__JmAlbum__Setup(void) asm("Tz__JmAlbum__Setup");
void Tz__JmAlbum__Setup(void) {
    u8* par = jm_parent();
    Seq* seq = (Seq*)jm_seqtbl();
    D_0035f5a0 = -1;
    jm_album_load_index = -1;
    jm_album_gra_load_requested = 0;
    jm_album_file_requested = 0;
    select_clear_items(jiminy_list_sel);
    if (!Tz__SelHist__isExist(0)) Tz__SelHist__Create(0, -1, 0);
    s32 pg;
    s16 h[2][4];
    s32 i;
    for (i = 0; i < 2; i++)
        for (s32 j = 0; j < 4; j++) h[i][j] = 2;
    s32 n = tz_menu_priority - 1;
    Tz__Jiminy__CreateCover();
    pz_cfo(seq, n, jiminy_item_seq, jiminy_item_image, jiminy_layout, 90, -1, 0);
    obj_xyoff(seq);
    mc_as(seq, par);
    s32 cr = yi_cr((u8*)seq + 24);
    n = tz_menu_priority;
    for (i = 0; i < 8; i++) {
        Tz__Select__SetItem(jiminy_list_sel, i, jiminy_item_seq, jiminy_item_image, jiminy_layout, -1, h[0], h[1]);
        Obj* it = sel_item(jiminy_list_sel, i);
        obj_xyoff(it);
        mc_as(it, seq);
        set_off(it, 0, i * cr);
        u32 bf = 3u << 29;
        bf |= 8;
        it->x1a4 = bf;
        it->x1ac = 3;
        reset_alpha(it);
        Fade* c = (Fade*)((u8*)seq + 0xa998) + i;
        pz_cfo(c, n + 1, jiminy_item_seq, jiminy_item_image, jiminy_layout, 2, -1, 0);
        mc_as(c, it);
    }
    jmalbum_build_id_list();
    memset(seq->names, 0, sizeof(seq->names));
    s32 cnt = jm_album_id_list->count;
    if (cnt == 0) {
        pg = 1;
        jm_hide(1);
        sel_item(jiminy_list_sel, 0)->x198 = YS__MESSAGE__Get(13021);
    } else {
        pg = cnt;
        Album* al = (Album*)(jmi_data(2) + 16);
        for (i = 0; i < cnt; i++) {
            s32 id = func_002983d8(jm_album_id_list->ids[i]);
            s32 en = jmi_album((void*)id);
            id = jm_album_id_list->ids[i];
            s32 m = al[id].msg;
            if (en == 0) Tz__MenuUtil__MakeQuestionStr(m, &seq->names[i], 64);
            else msg_dup2(YS__MESSAGE__Get(m), &seq->names[i]);
            Obj* it = sel_item(jiminy_list_sel, i);
            it->x198 = &seq->names[i];
            Fade* cc = (Fade*)((u8*)seq + 0xa998) + i;
            if (en && Tz__JmNewInfo__isAlbumNew(*jm_info(), id))
                spr_num(cc, Tz__JmNewInfo__isAlbumHist(*jm_info(), id) ? jm_album_mark_seq_hist : D_bc);
        }
    }
    Tz__Select__SetSelectMax(jiminy_list_sel, pg);
    Tz__Select__SetCurrent(jiminy_list_sel, jm_curpos(mb_mode()), 0, -1, -1);
    jm_savecur(mb_mode(), 0, 0);
    if (jm_album_id_list->count == 0) sel_dis(jiminy_list_sel, 16);
    select_id_by_state_c();
    Tz__JmAlbum__UpdateNewMark();
    jm_hidel(1);
    sel_set(0);
}
}  // namespace n00297e68

// 002982f0 (was src/anon/batch_w8011_nsa.cpp)
namespace n002982f0 {
struct Ent12 { s8 id; s8 pad[11]; };
struct Tbl { s32 a; s32 b; s32 count; s32 c; Ent12 e[1]; };
struct IdList { s32 count; s16 ids[1]; };
extern IdList* jm_album_id_list asm("jm_album_id_list");
void memset(void*, s32, s32) asm("memset");
Tbl* func_00294000(s32) asm("func_00294000");
s8* func_00276568() asm("func_00276568");
s32 func_00294348(Ent12*) asm("func_00294348");
s32 func_00276c18() asm("func_00276c18");
// Builds the list of owned photos in the current Journal album.
/*TARGET 002982f0*/
void jmalbum_build_id_list() asm("jmalbum_build_id_list");
void jmalbum_build_id_list() {
    s32 i;
    s32 n = 0;
    memset(jm_album_id_list, 0, 0x14);
    Tbl* t = func_00294000(2);
    s32 id = *func_00276568();
    Ent12* b = t->e;
    i = 0;
    if (t->count > 0) do {
        if (id == b[i].id) { if (func_00294348(&b[i]) || func_00276c18()) jm_album_id_list->ids[n++] = i; }
    } while (++i < t->count);
    jm_album_id_list->count = n;
}
}  // namespace n002982f0

// 002983d8 (was src/anon/tiny_auto80_solver.cpp)
namespace n002983d8 {
u32 func_00294000(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_00294000jjjjjjjj");
// Returns the album entry for index `a0` from Journal data table 2.
/*TARGET 002983d8*/
u32 func_002983d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_002983d8jjjjjjjj");
u32 func_002983d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r4 = (u32)((s32)0u + (2));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00294000)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)((s32)0u + (12));
    r16 = (u32)(r16 * r15);
    r2 = (u32)((s32)r2 + (16));
    r2 = (u32)(r2 + r16);
    return r2;
}
}  // namespace n002983d8

// 00298410 (was src/anon/batch_w2412.cpp)
namespace n00298410 {
extern s32 jiminy_list_sel asm("jiminy_list_sel");
extern u8 D_0035f5a0 asm("D_0035f5a0");
s32 select_update_input(s32) asm("select_update_input");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 Tz__Jiminy__isExistParent(void) asm("Tz__Jiminy__isExistParent");
s32 func_0028acc8(s32) asm("func_0028acc8");
s32 Tz__Jiminy__isExistSeqTbl(void) asm("Tz__Jiminy__isExistSeqTbl");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
s32 func_00287c10(void) asm("func_00287c10");
void Tz__JmAlbum__LeaveAll(s32) asm("Tz__JmAlbum__LeaveAll");
s32 func_00292630(void) asm("func_00292630");
void func_00276690(s32) asm("func_00276690");
void func_00287c30(void) asm("func_00287c30");
s32 func_0028af18(s32, s32) asm("func_0028af18");
s32 func_00276358(void) asm("func_00276358");
void Tz__Jiminy__SetParentSeqNum(s32, s32) asm("Tz__Jiminy__SetParentSeqNum");
void Tz__Jiminy__LoadData(s32) asm("Tz__Jiminy__LoadData");
void func_002925c0(void) asm("func_002925c0");
void func_002766b0(s32) asm("func_002766b0");
void Tz__JmReport__Setup(void) asm("Tz__JmReport__Setup");
void Tz__JmAlbum__PhotoSetup(void) asm("Tz__JmAlbum__PhotoSetup");
s32 func_00289310(s32) asm("func_00289310");
s32 state_is_150(void) asm("state_is_150");
void Tz__Jiminy__SetLoopMainFrame(void) asm("Tz__Jiminy__SetLoopMainFrame");
void func_00287c90(s32) asm("func_00287c90");
void func_00299408(void) asm("func_00299408");
s32 Tz__MenuBase__PadSE(s32, s32, s32, void (*)(void), s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
void Tz__JmAlbum__FadeOutAll(void) asm("Tz__JmAlbum__FadeOutAll");
void Tz__Jiminy__FadeOutHelp(void) asm("Tz__Jiminy__FadeOutHelp");
void func_002765e8(s32, s32, s32) asm("func_002765e8");
void func_00287c00(s32) asm("func_00287c00");
void func_00287cc0(s32) asm("func_00287cc0");
void func_00287da0(void) asm("func_00287da0");
void Tz__SelHist__FadeOut(s32) asm("Tz__SelHist__FadeOut");
s32 func_00288040(void) asm("func_00288040");
void global_zero_4dwords(void) asm("global_zero_4dwords");
// Per-frame control of the Journal photo album: moves the cursor and goes back
// to the parent page.
/*TARGET 00298410*/
void Tz__JmAlbum__Control(void) asm("Tz__JmAlbum__Control");
void Tz__JmAlbum__Control(void)
{
    s32 r = select_update_input(jiminy_list_sel);
    s32 st = func_00287cd0();
    func_00287bc0();
    if (st == 2) {
        if (Tz__Jiminy__isExistParent() || func_0028acc8(jiminy_list_sel) || Tz__Jiminy__isExistSeqTbl()) {
            if (r != -1) {
                menu_pad_mask_add(0);
                Tz__JmAlbum__LeaveAll(func_00287c10());
            }
            return;
        }
        if (func_00292630()) return;
        func_00276690(0);
        Tz__JmAlbum__LeaveAll(func_00287c10());
        func_00287c30();
        s32 m = func_00287bc0();
        func_0028af18(jiminy_list_sel, 115);
        Tz__Jiminy__SetParentSeqNum(func_00276358(), 0);
        if (m == st) {
            Tz__Jiminy__LoadData(2);
            func_002925c0();
            func_002766b0(0);
            Tz__JmReport__Setup();
        } else if (m == 5) {
            Tz__JmAlbum__PhotoSetup();
        }
        return;
    }
    if ((r != -1 || func_00289310(jiminy_list_sel)) && !state_is_150()) {
        Tz__Jiminy__SetParentSeqNum(0, 2);
        Tz__Jiminy__SetLoopMainFrame();
    }
    if (st == 0 && state_is_150()) func_00287c90(1);
    if (!func_00242848(Tz__MenuBase__PadSE(r, func_00289310(jiminy_list_sel), 1, func_00299408, 1))) {
        switch (r) {
        case -2:
            Tz__SelHist__FadeOut(0);
            Tz__JmAlbum__FadeOutAll();
            Tz__Jiminy__FadeOutHelp();
            Tz__Jiminy__SetParentSeqNum(1, 1);
            func_00287c00(2);
            func_00287cc0(2);
            break;
        case -4:
            func_00287da0();
            break;
        case -1: break;
        default:
            Tz__JmAlbum__FadeOutAll();
            D_0035f5a0 = r;
            Tz__Jiminy__FadeOutHelp();
            func_002765e8(func_00287bc0(), r, 0);
            Tz__Jiminy__SetParentSeqNum(0, 1);
            func_00287c00(5);
            func_00287cc0(2);
            break;
        }
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n00298410

// 002986e0 (was src/anon/batch_w3915.cpp)
namespace n002986e0 {
struct Cnt { s32 n; s16 id[1]; };
u8* func_00276348(void) asm("func_00276348");
u8* func_002766d0(void) asm("func_002766d0");
void select_clear_items(s32) asm("select_clear_items");
void func_00276690(s32) asm("func_00276690");
void func_00298fe8(s32) asm("func_00298fe8");
void Tz__Jiminy__CreateCover(void) asm("Tz__Jiminy__CreateCover");
void func_0028d8c0(u8*, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
void func_0028d980(u8*, s32, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d980");
void func_00139620(u8*) asm("func_00139620");
void func_0028dcc0(u8*, u8*) asm("func_0028dcc0");
void func_001395f8(u8*) asm("func_001395f8");
void Tz__Select__SetItem(s32, s32, s32, s32, s32, s32, s16*, s16*) asm("Tz__Select__SetItem");
u8* func_002891b8(s32, s32) asm("func_002891b8");
s32 func_002983d8(s32) asm("func_002983d8");
void func_00294348(s32) asm("func_00294348");
s32 func_0028af88(s32) asm("func_0028af88");
void func_0028af18(s32, s32) asm("func_0028af18");
void func_0028af28(s32, s32) asm("func_0028af28");
void Tz__JmAlbum__UpdateMess(void) asm("Tz__JmAlbum__UpdateMess");
void select_id_by_state_c(void) asm("select_id_by_state_c");
void func_00287cc0(s32) asm("func_00287cc0");
extern s32 jiminy_item_image asm("jiminy_item_image");
extern s32 jiminy_item_seq asm("jiminy_item_seq");
extern s32 jiminy_list_sel asm("jiminy_list_sel");
extern s32 jiminy_layout asm("jiminy_layout");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern s8 D_0035f5a0 asm("D_0035f5a0");
extern Cnt* jm_album_id_list asm("jm_album_id_list");
// Sets up the zoomed photo view of the Journal Album: clears the list, loads the photo
// file and builds the cover, picture and text.
/*TARGET 002986e0*/
void Tz__JmAlbum__PhotoSetup(void) asm("Tz__JmAlbum__PhotoSetup");
void Tz__JmAlbum__PhotoSetup(void) {
    struct { s16 arr[2][4]; u32 attr; } L;
    register s32 i asm("$16");
    register u8* a asm("$23"); u8* b;
    a = func_00276348();
    b = func_002766d0();
    select_clear_items(jiminy_list_sel);
    func_00276690(1);
    func_00298fe8(D_0035f5a0);
    for (i = 0; i < 2; i++) {
        for (s32 j = 0; j < 4; j++) L.arr[i][j] = 87;
    }
    u8* c = b + 0xd30;
    i = tz_menu_priority - 1; asm("" : "+r"(i));
    L.attr = 0x60000000;
    Tz__Jiminy__CreateCover();
    func_0028d8c0(b, i, jiminy_item_seq, jiminy_item_image, jiminy_layout, 86, -1, 0);
    L.attr |= 8;
    func_00139620(b);
    func_0028dcc0(b, a);
    func_0028d980(c, i, jiminy_item_seq, jiminy_item_image, jiminy_layout, 88, -1, -1, 0);
    func_00139620(c);
    func_0028dcc0(c, a);
    ((DkSpriteMessage*)c)->font_type = 3;
    ((DkSpriteMessage*)c)->color = L.attr;
    func_001395f8(c);
    Tz__Select__SetItem(jiminy_list_sel, 0, jiminy_item_seq, jiminy_item_image, jiminy_layout, -1, L.arr[0], L.arr[1]);
    func_00139620(func_002891b8(jiminy_list_sel, 0));
    func_0028dcc0(func_002891b8(jiminy_list_sel, 0), b);
    ((DkSpriteMessage*)func_002891b8(jiminy_list_sel, 0))->font_type = 3;
    ((DkSpriteMessage*)func_002891b8(jiminy_list_sel, 0))->color = L.attr;
    func_001395f8(func_002891b8(jiminy_list_sel, 0));
    for (i = 0; ({ register s32 n asm("$15") = jm_album_id_list->n; i < n; }); i++) func_00294348(func_002983d8(jm_album_id_list->id[i]));
    func_0028af18(jiminy_list_sel, func_0028af88(jiminy_list_sel) | 0xc000);
    func_0028af28(jiminy_list_sel, 16);
    Tz__JmAlbum__UpdateMess();
    select_id_by_state_c();
    func_00287cc0(0);
}
}  // namespace n002986e0

// 00298988 (was src/anon/batch_wcx2.cpp)
namespace n00298988 {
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
extern s32 D_0035f200_298 asm("jiminy_list_sel");
s32 func_00289380_x10684(s32) asm("select_update_input");
s32 func_00287cd0() asm("func_00287cd0");
s32 func_00287bc0() asm("func_00287bc0");
s32 Tz__Jiminy__isExistParent() asm("Tz__Jiminy__isExistParent");
s32 func_0028acc8_x10688(s32) asm("func_0028acc8");
s32 Tz__Jiminy__isExistSeqTbl() asm("Tz__Jiminy__isExistSeqTbl");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
s32 func_00287c10() asm("func_00287c10");
void Tz__JmAlbum__LeaveAll(s32) asm("Tz__JmAlbum__LeaveAll");
void Tz__JmAlbum__Setup() asm("Tz__JmAlbum__Setup");
void Tz__JmAlbum__PhotoSetup() asm("Tz__JmAlbum__PhotoSetup");
extern s8 D_0035f5a0 asm("D_0035f5a0");
void Tz__JmAlbum__UpdateGra() asm("Tz__JmAlbum__UpdateGra");
void Tz__JmAlbum__MovePage(s32) asm("Tz__JmAlbum__MovePage");
void Tz__JmAlbum__FadeOutAll() asm("Tz__JmAlbum__FadeOutAll");
void func_00287c30() asm("func_00287c30");
void func_0028af18_x10700(s32, s32) asm("func_0028af18");
s32 func_00276358() asm("func_00276358");
void Tz__Jiminy__SetParentSeqNum(s32, s32) asm("Tz__Jiminy__SetParentSeqNum");
void func_00276690(s32) asm("func_00276690");
void func_002766b0(s32) asm("func_002766b0");
s32 func_00289310_x10708(s32) asm("func_00289310");
s32 state_is_150() asm("state_is_150");
void Tz__Jiminy__SetLoopMainFrame() asm("Tz__Jiminy__SetLoopMainFrame");
void func_00287c90(s32) asm("func_00287c90");
void func_00299408() asm("func_00299408");
s32 func_00287df0_298(s32, s32, s32, void (*)(), s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
void func_00287c00(s32) asm("func_00287c00");
void func_00287cc0(s32) asm("func_00287cc0");
void func_002765e8(s32, s32, s32) asm("func_002765e8");
void func_00287da0() asm("func_00287da0");
void Tz__Jiminy__FadeOutHelp() asm("Tz__Jiminy__FadeOutHelp");
s32 func_00288040() asm("func_00288040");
void global_zero_4dwords() asm("global_zero_4dwords");
// Control loop of the Album photo list in Jiminy's Journal: reads the pad, moves the
// cursor through the owned photos, opens or leaves the zoomed photo and handles going
// back to the parent page.
/*TARGET 00298988*/
void Tz__JmAlbum__PhotoControl() asm("Tz__JmAlbum__PhotoControl");
void Tz__JmAlbum__PhotoControl() {
    s32 r = func_00289380_x10684(D_0035f200_298);
    s32 a = func_00287cd0();
    func_00287bc0();
    if (a == 2) {
        if (Tz__Jiminy__isExistParent() || func_0028acc8_x10688(D_0035f200_298) || Tz__Jiminy__isExistSeqTbl()) {
            if (r != -1) {
                menu_pad_mask_add(0);
                Tz__JmAlbum__LeaveAll(func_00287c10());
            }
            return;
        }
        func_00276690(0);
        func_002766b0(1);
        Tz__JmAlbum__LeaveAll(func_00287c10());
        func_00287c30();
        s32 s = func_00287bc0();
        func_0028af18_x10700(D_0035f200_298, 115);
        if (s == 4) {
            Tz__Jiminy__SetParentSeqNum(func_00276358(), 0);
            func_002765e8(func_00287bc0(), D_0035f5a0, 0);
            Tz__JmAlbum__Setup();
        } else if (s == 5) {
            Tz__Jiminy__SetParentSeqNum(func_00276358(), 0);
            Tz__JmAlbum__PhotoSetup();
        }
        return;
    }
    Tz__JmAlbum__UpdateGra();
    if (r != -1 || func_00289310_x10708(D_0035f200_298)) {
        if (!state_is_150()) {
            Tz__Jiminy__SetParentSeqNum(0, 2);
            Tz__Jiminy__SetLoopMainFrame();
        }
    }
    if (!a && state_is_150()) func_00287c90(1);
    if (!func_00242848(func_00287df0_298(r, func_00289310_x10708(D_0035f200_298), 1, func_00299408, 1))) {
        switch (r) {
        case -4:
            func_00287da0();
            break;
        case -9: case -8: case -7: case -6: case -5: case -3: case -1:
            break;
        case -11: case -10:
            Tz__JmAlbum__MovePage(r);
            Tz__JmAlbum__FadeOutAll();
            Tz__Jiminy__SetParentSeqNum(r != -10, 1);
            func_00287c00(func_00287bc0());
            func_00287cc0(2);
            break;
        case -2:
            Tz__JmAlbum__FadeOutAll();
            Tz__Jiminy__FadeOutHelp();
            Tz__Jiminy__SetParentSeqNum(1, 1);
            func_00287c00(4);
            func_00287cc0(2);
            break;
        }
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n00298988
#undef QCOPY

// 00298c60 (was src/anon/batch_w114.cpp)
namespace n00298c60 {
// ---- 00298c60
struct List12 { s32 count; s16 items[1]; };
extern s8 D_0035f5a0 asm("D_0035f5a0");
extern List12* jm_album_id_list asm("jm_album_id_list");
u32 func_002983d8(s32) asm("func_002983d8");
s32 func_00294348(u32) asm("func_00294348");
void Tz__JmAlbum__UpdateNewMark(void) asm("Tz__JmAlbum__UpdateNewMark");
static inline s32 usable12(s32 i) { return func_00294348(func_002983d8(jm_album_id_list->items[i])); }
void Tz__JmAlbum__MovePage(s32 dir) asm("Tz__JmAlbum__MovePage");
// Moves the Journal Album page by `dir` pages, skipping unusable pages, then refreshes
// the new marks.
/*TARGET 00298c60*/
void Tz__JmAlbum__MovePage(s32 dir) asm("Tz__JmAlbum__MovePage");
void Tz__JmAlbum__MovePage(s32 dir) {
    s32 cur = D_0035f5a0;
    s32 i;
    if (dir == -10) {
        for (i = cur + 1; i < jm_album_id_list->count; i++) {
            if (usable12(i)) break;
        }
        if (i >= 8) {
            for (i = 0; i < cur; i++) {
                if (usable12(i)) break;
            }
        }
        cur = i;
        if (i >= jm_album_id_list->count) cur = 0;
    } else {
        for (i = cur - 1; i >= 0; i--) {
            if (usable12(i)) break;
        }
        if (i < 0) {
            for (i = jm_album_id_list->count - 1; cur < i; i--) {
                if (usable12(i)) break;
            }
        }
        cur = i >= 0 ? i : jm_album_id_list->count - 1;
    }
    D_0035f5a0 = cur;
    Tz__JmAlbum__UpdateNewMark();
}
}  // namespace n00298c60

// 00298e20 (was src/anon/batch_w1587.cpp)
namespace n00298e20 {
void Tz__JmAlbum__UpdateNewMark(void) asm("Tz__JmAlbum__UpdateNewMark");
/*TARGET 00298e20*/
void Tz__JmAlbum__DrawUpdate(u32 a0, s32 menuId) asm("Tz__JmAlbum__DrawUpdate");
void Tz__JmAlbum__DrawUpdate(u32 a0, s32 menuId) {
    if (menuId == 4) Tz__JmAlbum__UpdateNewMark();
}
}  // namespace n00298e20

// 00298e48 (was src/anon/batch_w63.cpp)
namespace n00298e48 {
s32 func_00287bc0(void) asm("func_00287bc0");
u8* func_002766d0(void) asm("func_002766d0");
u8* func_002983d8(s32) asm("func_002983d8");
u8* func_002891b8(u32, s32) asm("func_002891b8");
u32 YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
extern s8 D_0035f5a0 asm("D_0035f5a0");
extern s16* jm_album_id_list asm("jm_album_id_list");
extern u32 jiminy_list_sel asm("jiminy_list_sel");
/*TARGET 00298e48*/
// 0028e560: moved to src/anon/unit_0028c878.cpp

void Tz__JmAlbum__UpdateMess(void) asm("Tz__JmAlbum__UpdateMess");
// 0028e560: moved to src/anon/unit_0028c878.cpp

void Tz__JmAlbum__UpdateMess(void) {
    if (func_00287bc0() != 5) return;
    u8* v;
    DkSpriteMessage* s = (DkSpriteMessage*)(func_002766d0() + 3376);
    v = func_002983d8(jm_album_id_list[D_0035f5a0 + 2]);
    s->text = YS__MESSAGE__Get(((JmAlbumEntry*)v)->msg_id);
    DkSpriteMessage* spriteMessage = (DkSpriteMessage*)func_002891b8(jiminy_list_sel, 0);
    spriteMessage->text = YS__MESSAGE__Get(((JmAlbumEntry*)v)->row_msg_id);
}
}  // namespace n00298e48

// 00298ee0 (was src/anon/batch_wcx.cpp)
namespace n00298ee0 {
// 0x00295710: definition moved into src/anon/unit_00292e60.cpp
extern u32 jm_album_layfile asm("jm_album_layfile");
extern s16* jm_album_id_list asm("jm_album_id_list");
extern s8 jm_album_load_index asm("jm_album_load_index");
extern u8 jm_album_file_requested asm("jm_album_file_requested");
void func_0023f900(u32) asm("func_0023f900");
s32 func_00292630(void) asm("func_00292630");
s8* func_002983d8(s16) asm("func_002983d8");
char* func_00293de8(s8) asm("func_00293de8");
void strcpy(char*, const char*) asm("strcpy");
void strcat(char*, const char*) asm("strcat");
u32 func_00293db8(s32, char*) asm("func_00293db8");
void func_0023fa08(u32, u32) asm("func_0023fa08");
// Photo album page: requests its layout file and the image file of the current album
// entry.
/*TARGET 00298ee0*/
void Tz__JmAlbum__FileAlloc(void) asm("Tz__JmAlbum__FileAlloc");
void Tz__JmAlbum__FileAlloc(void)
{
    char buf[32];
    func_0023f900(jm_album_layfile);
    if (func_00292630()) return;
    s8* s = func_002983d8(jm_album_id_list[jm_album_load_index + 2]);
    strcpy(buf, func_00293de8(s[0]));
    strcat(buf, (char*)s + 1);
    func_0023fa08(jm_album_layfile, func_00293db8(3, buf));
    jm_album_file_requested = 1;
}
}  // namespace n00298ee0

// 00298f90 (was src/anon/batch_w25.cpp)
namespace n00298f90 {
void LayFileReset(void) asm("_ZN2Tz12LayFileResetEv");
// 0x00294480: definition moved into src/anon/unit_00292e60.cpp

extern u8 jm_album_file_requested asm("jm_album_file_requested");
extern u32 jm_album_layfile asm("jm_album_layfile");
s32 func_0023f900(u32) asm("func_0023f900");
void layfile_free_data(u32) asm("layfile_free_data");
void func_00293d80(u32) asm("func_00293d80");
// Frees the Journal album layout file when it was loaded and stops its sound.
/*TARGET 00298f90*/
void LayFileReset(void) asm("_ZN2Tz12LayFileResetEv");
void LayFileReset(void) {
    if (jm_album_file_requested) {
        if (func_0023f900(jm_album_layfile)) layfile_free_data(jm_album_layfile);
    }
    func_00293d80(5101);
    jm_album_file_requested = 0;
}
}  // namespace n00298f90

// 00298fe8 (was src/tozawa/jm_album.cpp)
namespace Tz { // method 00298fe8
extern u32 jm_album_id_list asm("jm_album_id_list");
extern s8 jm_album_load_index asm("jm_album_load_index");
extern u8 jm_album_gra_load_requested asm("jm_album_gra_load_requested");
u32 LoadDataIsFlushing() asm("_ZN2Tz18LoadDataIsFlushingEv");
void LayFileBuildData(void*, u32) asm("strcpy");
void LayFileSetImdData(u32, u32) asm("strcat");
void LayFileReset() asm("_ZN2Tz12LayFileResetEv");
void LoadDataFlush() asm("_ZN2Tz13LoadDataFlushEv");
// Journal album page: requests loading the picture of album entry `albumIndex` unless
// the loader is busy, and remembers whether it was requested.
/*TARGET 00298fe8*/
void JmAlbum::RequestGraLoad(s32 albumIndex) {
    u8 buf[32];
    s32 idx = (s8)albumIndex;
    u32 off = (u32)idx;
    off <<= 1;
    off += jm_album_id_list;
    jm_album_load_index = (s8)albumIndex;
    u32 albumData = (u32)GetAlbumData(((s16*)off)[2]);
    if (LoadDataIsFlushing() != 0) {
        jm_album_gra_load_requested = 0;
        return;
    }
    u32 v = GetImageName(*(s8*)albumData);
    LayFileBuildData(buf, v);
    LayFileSetImdData((u32)buf, albumData + 1);
    LayFileReset();
    RequestLoad(3, buf, 0);
    LoadDataFlush();
    jm_album_gra_load_requested = 1;
}
}  // Tz

// 00299090 (was src/anon/perm_00299090.cpp)
namespace n00299090 {
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed char s8;
typedef signed int s32;
struct Sub2990
{
  u8 p[184];
  u32 flags;
};
struct Ctl2990
{
  u8 p0[24];
  Sub2990 sub;
  u8 p1[(392 - 24) - 188];
  s32 mode;
  u8 p2[405 - 396];
  u8 b195;
};
struct Q2990
{
  u8 p[400];
  u8 b190;
};
struct Base2990
{
  u8 p0[24];
  u8 s18[17304 - 24];
  Ctl2990 ctl;
  u8 p1[(0xdca0 - 17304) - (sizeof(Ctl2990))];
  Q2990 q;
};
inline static void SetC(Ctl2990 *c, s32 v)
{
  c->b195 = v;
}
Base2990 *func_002766d0() asm("_ZN2Tz6Jiminy9GetSeqTblEv");
s32 dk_obj2d_is_registered(Ctl2990 *) asm("_Z22dk_obj2d_is_registeredjjjj");
void func_00298fe8(s32) asm("_ZN2Tz7JmAlbum14RequestGraLoadEi");
s32 func_00292630() asm("_ZN2Tz18LoadDataIsFlushingEv");
void Tz__JmAlbum__FileAlloc() asm("Tz__JmAlbum__FileAlloc");
s32 func_0023f1b0(s32) asm("_ZN2Tz6Layout9getLayoutEv");
s32 func_0023c4b8(s32, s32) asm("_ZN2YI6LAYOUT15GetSequenceUnitEi");
s32 func_0023f988(s32, s32) asm("_ZNK2Tz7LayFile13getImdAddressEi");
void YI__IMAGE__Init(Q2990 *, s32) asm("YI__IMAGE__Init");
void dk__Sprite__create(Ctl2990 *, s32, s32, Q2990 *, s32, s32) asm("dk__Sprite__create");
void func_00139620(Ctl2990 *) asm("_ZN2dk5Obj2D17getSeqPraramXYOffEv");
void func_0028dcc0(Ctl2990 *, Base2990 *) asm("_ZN2Tz10MenuCursor12AttachSpriteEz");
s32 func_0023aa18(void *) asm("_ZN2YI8SEQUENCE9GetParamXEv");
s32 func_0023aa38(void *) asm("_ZN2YI8SEQUENCE9GetParamYEv");
void func_00138c68(Ctl2990 *, s32, s32) asm("_ZN2dk6Sprite12setOffsetPosEii");
extern s32 jiminy_layout asm("jiminy_layout");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern s32 jm_album_layfile asm("jm_album_layfile");
extern s8 jm_album_load_index asm("jm_album_load_index");
extern u8 jm_album_gra_load_requested asm("jm_album_gra_load_requested");
// Refreshes the photo pictures on the Journal Album page: loads the image for each shown
// photo and creates its sprite.
/*TARGET 00299090*/
void Tz__JmAlbum__UpdateGra(void) asm("Tz__JmAlbum__UpdateGra");
void Tz__JmAlbum__UpdateGra(void)
{
  Base2990 *base = func_002766d0();
  Ctl2990 *new_var;
  Ctl2990 *c = &base->ctl;
  if (dk_obj2d_is_registered(c))
  {
    return;
  }
  if ((jm_album_gra_load_requested == 0) && (jm_album_load_index >= 0))
  {
    func_00298fe8(jm_album_load_index);
    return;
  }
  if ((double) ((jm_album_load_index < 0) || func_00292630()))
  {
    return;
  }
  Tz__JmAlbum__FileAlloc();
  Q2990 *q = &base->q;
  s32 f = jiminy_layout;
  s32 x = tz_menu_priority;
  void *s = base->s18;
  s32 r = func_0023c4b8(func_0023f1b0(f), 1);
  YI__IMAGE__Init(q, func_0023f988(jm_album_layfile, 0));
  q->b190 = 1;
  dk__Sprite__create(c, x, r, q, 1, 0);
  c->mode = 2;
  new_var = c;
  func_00139620(new_var);
  Sub2990 *sb = &base->ctl.sub;
  sb->flags |= 8;
  SetC(c, 1);
  func_0028dcc0(c, base);
  s32 a = func_0023aa18(s);
  tz_menu_priority += 0;
  func_00138c68(c, a, func_0023aa38(s));
  jm_album_load_index = -1;
  jm_album_gra_load_requested = 0;
}
}  // namespace n00299090

// 00299238 (was src/anon/batch_w1.cpp)
namespace n00299238 {
void* func_002766d0(void) asm("func_002766d0");
void func_0028dac8(void*, s32) asm("func_0028dac8");
/*TARGET 00299238*/
// 0x00281108: definition moved into src/anon/unit_0027f2b0.cpp

void func_00299238(void) asm("func_00299238");
// 0x00281108: definition moved into src/anon/unit_0027f2b0.cpp

void func_00299238(void) {
    func_0028dac8((u8*)func_002766d0() + 17304, 3);
}
}  // namespace n00299238

// 00299260 (was src/anon/batch_w10.cpp)
namespace n00299260 {
s32 func_00287bc0(void) asm("func_00287bc0");
void func_00276c50(s32, s32) asm("func_00276c50");
/*TARGET 00299260*/
// 0x0028b218: definition moved into src/anon/unit_00288b00.cpp

void select_id_by_state_c(void) asm("select_id_by_state_c");
// 0x0028b218: definition moved into src/anon/unit_00288b00.cpp

void select_id_by_state_c(void) {
    func_00276c50(func_00287bc0() == 4 ? 18648 : 18649, 0);
}
}  // namespace n00299260

// 00299290 (was src/anon/batch_w1584_g.cpp)
namespace n00299290 {
extern s32 jiminy_list_sel asm("jiminy_list_sel");
extern s16* jm_album_id_list asm("jm_album_id_list");
extern s8 D_0035f5a0 asm("D_0035f5a0");
void func_00138c10(s32, s32) asm("func_00138c10");
s32 dk_obj2d_is_registered(s32) asm("dk_obj2d_is_registered");
s8* func_00276568() asm("func_00276568");
s32 func_002766d0() asm("func_002766d0");
s32 func_00287bc0() asm("func_00287bc0");
s32 func_002891e8(s32) asm("func_002891e8");
s32 func_0028b040(s32) asm("func_0028b040");
s32 func_00294348(s32) asm("func_00294348");
s32 func_002983d8(s32) asm("func_002983d8");
s32 func_002a9d68() asm("func_002a9d68");
u32 Tz__JmNewInfo__GetAlbumWorldIdx(s32, s32) asm("Tz__JmNewInfo__GetAlbumWorldIdx");
void Tz__JmNewInfo__SetAlbumFlg(s32, s32) asm("Tz__JmNewInfo__SetAlbumFlg");
// Refreshes the "new" marks on the Journal Album page: checks each world's photos and
// clears the album new flag for worlds whose photos have been seen.
/*TARGET 00299290*/
void Tz__JmAlbum__UpdateNewMark(void) asm("Tz__JmAlbum__UpdateNewMark");
void Tz__JmAlbum__UpdateNewMark(void) {
    s32 s2 = func_002a9d68();
    s32 s3 = func_002766d0();
    if (*(s32*)jm_album_id_list == 0) return;
    s32 mode = func_00287bc0();
    s32 idx;
    if (mode == 4) {
        idx = func_0028b040(jiminy_list_sel);
    } else {
        idx = D_0035f5a0;
    }
    s32 id = jm_album_id_list[idx + 2];
    if (func_00294348(func_002983d8(id)) == 0) return;
    s32 c = *func_00276568();
    u32 bit = Tz__JmNewInfo__GetAlbumWorldIdx(c, id);
    s32 q = s2 + c * 4;
    q += (bit >> 5) * 4;
    if (((JmNewInfoWork*)q)->album_flags[0] & (1 << (bit & 0x1f))) return;
    Tz__JmNewInfo__SetAlbumFlg(*func_00276568(), id);
    if (mode != 4) return;
    s32 p = 0x198;
    p = func_002891e8(jiminy_list_sel) * p;
    u8* qq = (u8*)s3;
    qq += p;
    qq += 0xA998;
    p = (s32)qq;
    if (dk_obj2d_is_registered(p) == 0) return;
    func_00138c10(p, 0x5D);
}
}  // namespace n00299290

// 00299408 (gap: album select-check callback)
namespace g00299408 {
struct Ids { s32 n; s16 e[8]; };
extern Ids* jm_album_id_list asm("jm_album_id_list");
s32 func_00287bc0(void) asm("func_00287bc0");
void* func_002983d8(s32) asm("func_002983d8");
s32 func_00294348(void*) asm("func_00294348");
void Tz__JmAlbum__UpdateNewMark(void) asm("Tz__JmAlbum__UpdateNewMark");
// Tests whether Journal Album entry `a0` can be chosen: in mode 4 whether its page is usable (and
// refreshes the new marks), in mode 5 for the page arrows (-11/-10) whether at least two pages are
// usable; otherwise returns 1.
s32 func_00299408(s32 a0) asm("func_00299408");
s32 func_00299408(s32 a0) {
    s32 result;
    u32 mode = func_00287bc0();
    if (mode == 4) goto c4;
    if (mode == 5) goto c5;
dflt:
    result = 1;
done:
    return result;
c5:
    if ((u32)(a0 + 11) >= 2) goto dflt;
    {
        s32 i, c = 0;
        for (i = 0; i < jm_album_id_list->n; i++) {
            if (func_00294348(func_002983d8(jm_album_id_list->e[i]))) c++;
        }
        i = c >= 2;
        result = i;
    }
    goto done;
c4:
    result = 1;
    if (a0 >= 0) result = func_00294348(func_002983d8(jm_album_id_list->e[a0])) != 0;
    Tz__JmAlbum__UpdateNewMark();
    goto done;
}
}  // namespace g00299408

// 002994f8 (was src/anon/batch_w1589_g.cpp)
namespace n002994f8 {
s32 func_00103570(void) asm("func_00103570");
void* func_001063c0(s32, s32) asm("func_001063c0");
void func_0023f800(void*) asm("func_0023f800");
extern u8 jm_collection_file_requested asm("jm_collection_file_requested");
extern u8 jm_collection_gra_created asm("jm_collection_gra_created");
extern void* jm_collection_layfile asm("jm_collection_layfile");
/*TARGET 002994f8*/
// 0x002957b8: definition moved into src/anon/unit_00292e60.cpp

void Tz__JmCollection__Init(void) asm("Tz__JmCollection__Init");
// 0x002957b8: definition moved into src/anon/unit_00292e60.cpp

void Tz__JmCollection__Init(void)
{
    void* o;
    jm_collection_file_requested = 0;
    jm_collection_gra_created = 0;
    o = func_001063c0(28, func_00103570());
    func_0023f800(o);
    jm_collection_layfile = o;
}
}  // namespace n002994f8

// 00299550 (was src/anon/batch_w28.cpp)
namespace n00299550 {
extern u8 jm_collection_file_requested asm("jm_collection_file_requested");
extern u8 jm_collection_gra_created asm("jm_collection_gra_created");
extern u8* jm_collection_layfile asm("jm_collection_layfile");
/*TARGET 00299550*/
// 002924d0: moved to src/anon/unit_00290f78.cpp

void Tz__JmCollection__Exit(void) asm("Tz__JmCollection__Exit");
// 002924d0: moved to src/anon/unit_00290f78.cpp

void Tz__JmCollection__Exit(void) {
    jm_collection_file_requested = 0;
    jm_collection_gra_created = 0;
    if (jm_collection_layfile) {
        u8* o = jm_collection_layfile;
        (*(void (**)(void*))(*(u8**)o + 4))(o);
        jm_collection_layfile = 0;
    }
}
}  // namespace n00299550

// 002995a0 (was src/anon/misc_2.cpp)
namespace n002995a0 {
/*TARGET 002995a0*/
// 0x00297df8: definition moved into src/anon/unit_00295d28.cpp

void Tz__JmCollection__FadeOutAll(void* self) asm("_Z28Tz__JmCollection__FadeOutAllPv");
// 0x00297df8: definition moved into src/anon/unit_00295d28.cpp

void Tz__JmCollection__FadeOutAll(void* self) {}
}  // namespace n002995a0

// 002995a8 (was src/anon/tiny_auto80_queue.cpp)
namespace n002995a8 {
u32 func_00274ac8(...) asm("_ZN2Tz6Jiminy13JmCommonLeaveEv");
u32 func_00287bc0(...) asm("func_00287bc0");
u32 jmcollection_file_free(...) asm("jmcollection_file_free");
// Photo album leave: when the menu mode is 13, frees the album file, calls func_00274ac8 and
// clears SR_0035f5a9.
/*TARGET 002995a8*/
u32 Tz__JmCollection__LeaveAll(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z26Tz__JmCollection__LeaveAlljjjjjjjj");
u32 Tz__JmCollection__LeaveAll(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r2 = ((u32(*)())func_00287bc0)();
    r15 = (u32)((s32)0u + (13));
    if (r2 == r15) {
        r2 = ((u32(*)())jmcollection_file_free)();
        r2 = ((u32(*)())func_00274ac8)();
        SR_0035f5a9 = (u8)0u;
    }
    return r2;
}
}  // namespace n002995a8

// 002995e8 (was src/anon/batch_w3912_mam.cpp)
namespace n002995e8 {
struct E { u8 pad[408]; };
struct Obj { u8 pad[30360]; E a[32]; E b[12]; };
extern void* jiminy_list_sel asm("jiminy_list_sel");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern s32 jiminy_item_image asm("jiminy_item_image");
extern s32 jiminy_item_seq asm("jiminy_item_seq");
extern s32 jiminy_layout asm("jiminy_layout");
void* func_00276348(void) asm("func_00276348");
Obj* func_002766d0(void) asm("func_002766d0");
void func_00276588(s32) asm("func_00276588");
void select_clear_items(void*) asm("select_clear_items");
void Tz__JmAnsem__GetHaveReport(void) asm("Tz__JmAnsem__GetHaveReport");
void func_0029a2a0(void) asm("func_0029a2a0");
void func_00275a80(void) asm("func_00275a80");
s32 func_00287bc0(void) asm("func_00287bc0");
void Tz__Jiminy__GetMainFrameLRMess(s32, s32*, s32*) asm("Tz__Jiminy__GetMainFrameLRMess");
void Tz__Jiminy__SetMainFrameLRMess(s32, s32) asm("Tz__Jiminy__SetMainFrameLRMess");
s32 Tz__JmWorldSel__GetId2WorldName(s32, s32) asm("Tz__JmWorldSel__GetId2WorldName");
void jm_set_part_message(s32) asm("jm_set_part_message");
void func_0028d8c0(void*, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
void func_00139620(void*) asm("func_00139620");
void func_0028dcc0(void*, void*) asm("func_0028dcc0");
s32 func_0023aa78(void*) asm("func_0023aa78");
void Tz__Select__SetItem(void*, s32, s32, s32, s32, s32, s16*, s16*) asm("Tz__Select__SetItem");
u8* func_002891b8(void*, s32) asm("func_002891b8");
void func_00138c68(void*, s32, s32) asm("func_00138c68");
void Tz__JmCollection__CreateGra(s32) asm("Tz__JmCollection__CreateGra");
s32 func_00276608(s32) asm("func_00276608");
void Tz__Select__SetCurrent(void*, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void func_002765e8(s32, s32, s32) asm("func_002765e8");
void Tz__JmCollection__SetupSelMess(void) asm("Tz__JmCollection__SetupSelMess");
s32 func_0028af88(void*) asm("func_0028af88");
void func_0028af18(void*, s32) asm("func_0028af18");
void func_0029a740(void) asm("func_0029a740");
void func_00287cc0(s32) asm("func_00287cc0");
// Sets up the Journal Collection page: clears the list, counts the owned Ansem reports
// and other collection entries and sets the L/R page labels.
/*TARGET 002995e8*/
void Tz__JmCollection__Setup(void) asm("Tz__JmCollection__Setup");
void Tz__JmCollection__Setup(void) {
    s16 a[2][4];
    s32 x, y;
    s32 i, j;
    s32 n;
    s32 h;
    i = 0;
    void* c = func_00276348();
    Obj* o = func_002766d0();
    func_00276588(2);
    select_clear_items(jiminy_list_sel);
    Tz__JmAnsem__GetHaveReport();
    func_0029a2a0();
    func_00275a80();
    Tz__Jiminy__GetMainFrameLRMess(func_00287bc0(), &x, &y);
    Tz__Jiminy__SetMainFrameLRMess(x, y);
    jm_set_part_message(Tz__JmWorldSel__GetId2WorldName(15, 0));
    for (; i < 2; i++) {
        for (j = 0; j < 4; j++) a[i][j] = 3;
    }
    n = tz_menu_priority - 1;
    func_0028d8c0(o, n, jiminy_item_seq, jiminy_item_image, jiminy_layout, 155, -1, 0);
    func_00139620(o);
    func_0028dcc0(o, c);
    u8* o2 = (u8*)o + 816;
    func_0028d8c0(o2, n, jiminy_item_seq, jiminy_item_image, jiminy_layout, 165, -1, 0);
    func_00139620(o2);
    func_0028dcc0(o2, c);
    h = func_0023aa78((u8*)o + 24);
    n = tz_menu_priority;
    for (i = 0; i < 12; i++) {
        Tz__Select__SetItem(jiminy_list_sel, i, jiminy_item_seq, jiminy_item_image, jiminy_layout, -1, a[0], a[1]);
        u8* p = func_002891b8(jiminy_list_sel, i);
        func_00139620(p);
        func_0028dcc0(p, o);
        func_00138c68(p, 0, i * h);
        E* e = &o->a[i];
        func_0028d8c0(e, n + 1, jiminy_item_seq, jiminy_item_image, jiminy_layout, 3, -1, 0);
        func_0028dcc0(e, p);
        e = &o->b[i];
        func_0028d8c0(e, n + 2, jiminy_item_seq, jiminy_item_image, jiminy_layout, 3, -1, 0);
        func_0028dcc0(e, p);
    }
    Tz__JmCollection__CreateGra(0);
    Tz__Select__SetCurrent(jiminy_list_sel, func_00276608(func_00287bc0()), 0, -1, -1);
    func_002765e8(func_00287bc0(), 0, 0);
    Tz__JmCollection__SetupSelMess();
    func_0028af18(jiminy_list_sel, func_0028af88(jiminy_list_sel) | 0x3000);
    func_0029a740();
    func_00287cc0(0);
}
}  // namespace n002995e8

