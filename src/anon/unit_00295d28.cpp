/*
 * System overview: Journal Story page (Tz::JmStory) and Report page (Tz::JmReport).
 * What it does in the game: the Story section of Jiminy's Journal (story text per world, help)
 * and the report pages, with a special control path for the Roxas prologue; also some glue of the
 * Journal top menu (cmenu_jiminy).
 * Main classes: Tz::JmStory (Init, Control, GetStoryInfo, LeaveAll, Exit) and Tz::JmReport
 * (Control,
 * ControlRoxas, CreateGra, DrawUpdate, LeaveAll).
 * Connections: Tz::Jiminy (LoadData, CreateCover, main frame L/R, help), Tz::JmComplete is*Comp
 * checks (unit_002a99c8.cpp), Tz::JmAlbum/JmCollection setup.
 */
// Linked unit 0x00295d28-0x002978f0 (Tz Jiminy journal: world select, report, story).
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../tozawa/jiminy.hpp"
#include "../tozawa/cmenu_slbase.hpp"
#include "../tozawa/jm_report.hpp"
#include "../tozawa/jm_story.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "unit_00295d28_structs.hpp"

// 00295d28 (was src/anon/batch_w1613.cpp)
namespace n00295d28 {
extern s32 jiminy_list_sel asm("jiminy_list_sel");
// 0x0025dfb0: definition moved into src/anon/unit_0025da20.cpp


u8* func_002766d0(void) asm("func_002766d0");
s32 func_0028afa8(s32) asm("func_0028afa8");
void Tz__Select__SetSelectMax(s32, s32) asm("Tz__Select__SetSelectMax");
u8* func_002891b8(s32, s32) asm("func_002891b8");
s32 YS__MESSAGE__Get(u16) asm("YS__MESSAGE__Get");
void func_00138c10(u8*, s32) asm("func_00138c10");
s8* func_00276568(void) asm("func_00276568");
s32 Tz__JmDiagram__GetNewInfo(s32, s32) asm("Tz__JmDiagram__GetNewInfo");
s32 Tz__JmComplete__isDiagramComp(s32, s32) asm("Tz__JmComplete__isDiagramComp");
s32 Tz__JmNewInfo__isStoryNew(s32, s32) asm("Tz__JmNewInfo__isStoryNew");
s32 Tz__JmNewInfo__isStoryHist(s32, s32) asm("Tz__JmNewInfo__isStoryHist");
s32 Tz__JmComplete__isStoryComp(s32) asm("Tz__JmComplete__isStoryComp");
s32 Tz__JmNewInfo__isAlbumNew(s32, s32) asm("Tz__JmNewInfo__isAlbumNew");
s32 Tz__JmNewInfo__isAlbumHist(s32, s32) asm("Tz__JmNewInfo__isAlbumHist");
s32 Tz__JmComplete__isAlbumComp(s32) asm("Tz__JmComplete__isAlbumComp");
s32 Tz__JmTreasure__isNoneTreasureWorld(s32) asm("Tz__JmTreasure__isNoneTreasureWorld");
s32 Tz__JmNewInfo__isTreasureNew(s32) asm("Tz__JmNewInfo__isTreasureNew");
s32 Tz__JmNewInfo__isTreasureHist(s32) asm("Tz__JmNewInfo__isTreasureHist");
s32 Tz__JmComplete__isTreasureComp(s32) asm("Tz__JmComplete__isTreasureComp");
s32 Tz__JmPuzzle__isEnable(void) asm("Tz__JmPuzzle__isEnable");
s32 func_00276c18(void) asm("func_00276c18");
s32 Tz__JmNewInfo__isPuzzleInfoNew(s32) asm("Tz__JmNewInfo__isPuzzleInfoNew");
s32 Tz__JmNewInfo__isPuzzleInfoHist(s32) asm("Tz__JmNewInfo__isPuzzleInfoHist");
s32 func_002ae890(s32) asm("func_002ae890");
s32 Tz__JmNewInfo__isNaviNew(s32) asm("Tz__JmNewInfo__isNaviNew");
s32 Tz__JmNewInfo__isNaviHist(s32) asm("Tz__JmNewInfo__isNaviHist");
s32 Tz__JmComplete__isNaviComp(s32) asm("Tz__JmComplete__isNaviComp");
s32 Tz__JmQuest__isEnable(s32) asm("Tz__JmQuest__isEnable");
s32 Tz__JmNewInfo__isWorldQuestNew(s32) asm("Tz__JmNewInfo__isWorldQuestNew");
s32 Tz__JmNewInfo__isWorldQuestHist(s32) asm("Tz__JmNewInfo__isWorldQuestHist");
s32 Tz__JmComplete__isQuestComp(s32) asm("Tz__JmComplete__isQuestComp");
s32 Tz__JmMiniGame__isEnable(s32) asm("Tz__JmMiniGame__isEnable");
s32 Tz__JmNewInfo__isWorldMiniGameNew(s32) asm("Tz__JmNewInfo__isWorldMiniGameNew");
s32 Tz__JmNewInfo__isWorldMiniGameHist(s32) asm("Tz__JmNewInfo__isWorldMiniGameHist");
s32 Tz__JmComplete__isMiniGameComp(s32) asm("Tz__JmComplete__isMiniGameComp");
extern s32 D_00374750 asm("D_00374750");
extern s32 D_00374754 asm("D_00374754");
extern u16 D_00374758[] asm("D_00374758");
// Builds the texts of the Journal report menu rows (diagram, story, album and
// the rest) with their "new" and completed marks.
/*TARGET 00295d28*/
void Tz__JmReport__SetupSelMess(void) asm("Tz__JmReport__SetupSelMess");
void Tz__JmReport__SetupSelMess(void)
{
    s32 i = 0;
    s32 cnt = 0;
    u8* base = func_002766d0();
    s32 n = func_0028afa8(jiminy_list_sel);
    for (; i < n; i++) {
        s32 c = 0;
        s32 b = 0;
        s32 a = 0;
        s32 r;
        switch (i) {
        case 0:
            r = Tz__JmDiagram__GetNewInfo(0, -1);
            if (r) { a = 1; b = r == 2; }
            c = Tz__JmComplete__isDiagramComp(0, *func_00276568());
            break;
        default:
            break;
        case 1:
            a = Tz__JmNewInfo__isStoryNew(*func_00276568(), -1);
            b = Tz__JmNewInfo__isStoryHist(*func_00276568(), -1);
            c = Tz__JmComplete__isStoryComp(*func_00276568());
            break;
        case 2:
            a = Tz__JmNewInfo__isAlbumNew(*func_00276568(), -1);
            b = Tz__JmNewInfo__isAlbumHist(*func_00276568(), -1);
            c = Tz__JmComplete__isAlbumComp(*func_00276568());
            break;
        case 3:
            if (Tz__JmTreasure__isNoneTreasureWorld(*func_00276568())) continue;
            a = Tz__JmNewInfo__isTreasureNew(*func_00276568());
            b = Tz__JmNewInfo__isTreasureHist(*func_00276568());
            c = Tz__JmComplete__isTreasureComp(*func_00276568());
            break;
        case 4:
            if (!Tz__JmPuzzle__isEnable() && !func_00276c18()) continue;
            a = Tz__JmNewInfo__isPuzzleInfoNew(*func_00276568());
            b = Tz__JmNewInfo__isPuzzleInfoHist(*func_00276568());
            c = func_002ae890(*func_00276568());
            break;
        case 5:
            a = Tz__JmNewInfo__isNaviNew(*func_00276568());
            b = Tz__JmNewInfo__isNaviHist(*func_00276568());
            c = Tz__JmComplete__isNaviComp(*func_00276568());
            break;
        case 6:
            if (!Tz__JmQuest__isEnable(*func_00276568())) continue;
            a = Tz__JmNewInfo__isWorldQuestNew(*func_00276568());
            b = Tz__JmNewInfo__isWorldQuestHist(*func_00276568());
            c = Tz__JmComplete__isQuestComp(*func_00276568());
            break;
        case 7:
            if (!Tz__JmMiniGame__isEnable(*func_00276568())) continue;
            a = Tz__JmNewInfo__isWorldMiniGameNew(*func_00276568());
            b = Tz__JmNewInfo__isWorldMiniGameHist(*func_00276568());
            c = Tz__JmComplete__isMiniGameComp(*func_00276568());
            break;
        case 8:
            r = Tz__JmDiagram__GetNewInfo(1, -1);
            if (r) { a = 1; b = r == 2; }
            c = Tz__JmComplete__isDiagramComp(1, 16);
            break;
        }
        u8* o = func_002891b8(jiminy_list_sel, cnt);
        ((DkSpriteMessage*)o)->text = YS__MESSAGE__Get(D_00374758[i]);
        if (a) { s32 v; if (b) v = D_00374754; else v = D_00374750; func_00138c10(base + cnt * 408 + 0xa998, v); }
        if (c) func_00138c10(base + cnt * 408 + 0x7698, 160);
        cnt++;
    }
    Tz__Select__SetSelectMax(jiminy_list_sel, cnt);
}
}  // namespace n00295d28

// 002960d0 (was src/anon/batch_w1772_g.cpp)
namespace n002960d0 {
u8* GetSeqTbl_w1772(void) asm("_ZN2Tz6Jiminy9GetSeqTblEv");
s8* GetMenuInfo_w1772(void) asm("_ZN2Tz6Jiminy11GetMenuInfoEv");
void jminfo_get_story_msg_ids(s32, s32*, s32*) asm("jminfo_get_story_msg_ids");
s32 tail4_w1772(s32) asm("_Z16YS__MESSAGE__Getjjjj");
// Fills the four text lines of the Journal story page: the world's story title and text
// plus two fixed headings.
/*TARGET 002960d0*/
void jmreport_set_story_mess(void) asm("jmreport_set_story_mess");
void jmreport_set_story_mess(void) {
    u8* s = GetSeqTbl_w1772();
    s8* q = GetMenuInfo_w1772();
    DkSpriteMessage* a = (DkSpriteMessage*)(s + 1632);
    DkSpriteMessage* b = (DkSpriteMessage*)(s + 2068);
    DkSpriteMessage* c = (DkSpriteMessage*)(s + 2504);
    DkSpriteMessage* d = (DkSpriteMessage*)(s + 2940);
    s32 x, y;
    jminfo_get_story_msg_ids(*q, &x, &y);
    a->text = tail4_w1772(x);
    b->text = tail4_w1772(12883);
    c->text = tail4_w1772(y);
    d->text = tail4_w1772(12884);
}
}  // namespace n002960d0

// 00296168 (was src/anon/batch_w3692_g.cpp)
namespace n00296168 {
extern s32 jiminy_list_sel asm("jiminy_list_sel");
extern u8 D_00296f28[] asm("D_00296f28");
extern u16 D_00374758[] asm("D_00374758");
s32 select_update_input(s32) asm("select_update_input");
s32 func_00287cd0() asm("func_00287cd0");
s32 func_00287bc0() asm("func_00287bc0");
s32 func_0028af18(s32, s32) asm("func_0028af18");
s32 Tz__Jiminy__isExistParent() asm("Tz__Jiminy__isExistParent");
s32 func_0028acc8(s32) asm("func_0028acc8");
s32 Tz__Jiminy__isExistSeqTbl() asm("Tz__Jiminy__isExistSeqTbl");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
void jmreport_leave_on_mode1_2() asm("jmreport_leave_on_mode1_2");
s32 func_00292630() asm("func_00292630");
void func_00287c30() asm("func_00287c30");
void Tz__Jiminy__LoadData(s32) asm("Tz__Jiminy__LoadData");
void func_002925c0() asm("func_002925c0");
s32 func_00276358() asm("func_00276358");
void Tz__Jiminy__SetParentSeqNum(s32, s32) asm("Tz__Jiminy__SetParentSeqNum");
void Tz__JmWorldSel__Setup() asm("Tz__JmWorldSel__Setup");
void Tz__JmCollection__Setup() asm("Tz__JmCollection__Setup");
void Tz__JmStory__Setup() asm("Tz__JmStory__Setup");
void Tz__JmAlbum__Setup() asm("Tz__JmAlbum__Setup");
void Tz__JmTreasure__Setup() asm("Tz__JmTreasure__Setup");
void Tz__JmTreasure__SetupPieceInfo() asm("Tz__JmTreasure__SetupPieceInfo");
void Tz__JmDiagram__Setup(s32) asm("Tz__JmDiagram__Setup");
void Tz__JmMiniGame__Setup() asm("Tz__JmMiniGame__Setup");
void Tz__JmQuest__Setup() asm("Tz__JmQuest__Setup");
void Tz__JmReport__UpdateLoad() asm("Tz__JmReport__UpdateLoad");
s32 func_00289310(s32) asm("func_00289310");
s32 state_is_150() asm("state_is_150");
void Tz__Jiminy__SetLoopMainFrame() asm("Tz__Jiminy__SetLoopMainFrame");
void func_00287c90(s32) asm("func_00287c90");
s32 Tz__MenuBase__PadSE(s32, s32, s32, void*, s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
void func_00287da0() asm("func_00287da0");
s32 func_00288040() asm("func_00288040");
void global_zero_4dwords() asm("global_zero_4dwords");
void Tz__Jiminy__GetMainFrameLRMode(s32, s32*, s32*) asm("Tz__Jiminy__GetMainFrameLRMode");
void Tz__Jiminy__FadeOutHelp() asm("Tz__Jiminy__FadeOutHelp");
void func_00287c00(s32) asm("func_00287c00");
void func_00287cc0(s32) asm("func_00287cc0");
s32 func_00296da8(s32) asm("func_00296da8");
void func_0028fb28(s32, u16) asm("func_0028fb28");
void Tz__Jiminy__FadeOutMainFrameLR() asm("Tz__Jiminy__FadeOutMainFrameLR");
void func_002765e8(s32, s32, s32) asm("func_002765e8");
/*TARGET 00296168*/
// 0x00265018: definition moved into src/anon/unit_00264be0.cpp

void Tz__JmReport__Control(void) asm("Tz__JmReport__Control");
// 0x00265018: definition moved into src/anon/unit_00264be0.cpp

void Tz__JmReport__Control(void) {
    s32 r = select_update_input(jiminy_list_sel);
    s32 st = func_00287cd0();
    s32 m = func_00287bc0();
    if (st == 2) {
        if (Tz__Jiminy__isExistParent() != 0 || func_0028acc8(jiminy_list_sel) != 0 || Tz__Jiminy__isExistSeqTbl() != 0) {
            if (r != -1) {
                menu_pad_mask_add(0);
                jmreport_leave_on_mode1_2();
            }
            return;
        }
        if (func_00292630() != 0) return;
        jmreport_leave_on_mode1_2();
        func_00287c30();
        m = func_00287bc0();
        func_0028af18(jiminy_list_sel, 0x73);
        Tz__Jiminy__LoadData(m);
        func_002925c0();
        Tz__Jiminy__SetParentSeqNum(func_00276358(), 0);
        if (m == 0) {
            Tz__JmWorldSel__Setup();
        } else if (m == 13) {
            Tz__JmCollection__Setup();
        } else if (m == 3) {
            Tz__JmStory__Setup();
        } else if (m == 4) {
            Tz__JmAlbum__Setup();
        } else if (m == 7 || m == 9) {
            Tz__JmTreasure__Setup();
        } else if (m == 8) {
            Tz__JmTreasure__SetupPieceInfo();
        } else if (m == 6 || m == 12) {
            Tz__JmDiagram__Setup(-1);
        } else if (m == 11) {
            Tz__JmMiniGame__Setup();
        } else if (m == 10) {
            Tz__JmQuest__Setup();
        }
        return;
    }
    Tz__JmReport__UpdateLoad();
    if ((r != -1 || func_00289310(jiminy_list_sel) != 0) && state_is_150() == 0) {
        Tz__Jiminy__SetParentSeqNum(0, 2);
        Tz__Jiminy__SetLoopMainFrame();
    }
    if (st == 0 && state_is_150() != 0) {
        func_00287c90(1);
    }
    if (func_00242848(Tz__MenuBase__PadSE(r, func_00289310(jiminy_list_sel), 1, D_00296f28, 1)) == 0) {
        s32 x;
        s32 a;
        s32 b0, b1;
        switch (r) {
        case -4:
            func_00287da0();
            break;
        case -1:
            break;
        case -9:
        case -8:
            Tz__Jiminy__GetMainFrameLRMode(m, &b0, &b1);
            if (r == -8) {
                x = b1;
                a = 0;
            } else {
                x = b0;
                a = 1;
            }
            Tz__Jiminy__SetParentSeqNum(a, 1);
            Tz__Jiminy__FadeOutHelp();
            func_00287c00(x);
            func_00287cc0(2);
            break;
        default: {
            s32 v = func_00296da8(r);
            Tz__Jiminy__SetParentSeqNum(0, 1);
            func_0028fb28(0, D_00374758[v]);
            s32 k;
            switch (v) {
            case 0: k = 6; break;
            case 1: k = 3; break;
            case 2: k = 4; break;
            case 3: k = 7; break;
            case 4: k = 8; break;
            case 5: k = 9; break;
            case 6: k = 10; break;
            case 7: k = 11; break;
            case 8:
            default: k = 12; break;
            }
            func_00287c00(k);
            Tz__Jiminy__FadeOutMainFrameLR();
            Tz__Jiminy__FadeOutHelp();
            func_00287cc0(2);
            func_002765e8(m, r, 0);
            break;
        }
        case -2:
            Tz__Jiminy__SetParentSeqNum(1, 1);
            Tz__Jiminy__FadeOutHelp();
            func_00287c00(0);
            func_00287cc0(2);
            break;
        }
    }
    if (func_00288040() != 0) {
        global_zero_4dwords();
    }
}
}  // namespace n00296168

// 00296588 (was src/anon/batch_w3815_g.cpp)
namespace n00296588 {
extern s32 jiminy_item_image asm("jiminy_item_image");
extern s32 jiminy_item_seq asm("jiminy_item_seq");
extern s32 jiminy_list_sel asm("jiminy_list_sel");
extern s32 jiminy_layout asm("jiminy_layout");
extern s32 tz_menu_priority asm("tz_menu_priority");
void func_001395f8(u8*) asm("func_001395f8");
void func_00139620(u8*) asm("func_00139620");
u8* func_00276348() asm("func_00276348");
void func_00276690(s32) asm("func_00276690");
u8* func_002766d0() asm("func_002766d0");
void func_00287cc0(s32) asm("func_00287cc0");
void Tz__Select__SetItem(s32, s32, s32, s32, s32, s32, s16*, s16*) asm("Tz__Select__SetItem");
void select_clear_items(s32) asm("select_clear_items");
u8* func_002891b8(s32, s32) asm("func_002891b8");
void func_0028af28(s32, s32) asm("func_0028af28");
void func_0028d8c0(u8*, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
void func_0028d980(u8*, s32, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d980");
void func_0028dcc0(u8*, u8*) asm("func_0028dcc0");
void jmreport_set_story_mess() asm("jmreport_set_story_mess");
void Tz__JmReport__FileAlloc() asm("Tz__JmReport__FileAlloc");
void Tz__JmReport__CreateGra(s32) asm("Tz__JmReport__CreateGra");
struct Sub { u8 pad[0xb8]; u32 fl; };
// Sets up the Roxas report page in the Journal: clears the list, loads the files,
// creates the pictures and text of each story entry and lays them out.
/*TARGET 00296588*/
void Tz__JmReport__SetupRoxas(void) asm("Tz__JmReport__SetupRoxas");
void Tz__JmReport__SetupRoxas(void)
{
    u8 *cam, *w; s32 base, id; u8 *cur, *par, *par2; Sub* s;
    s16 tab[4];
    // One s0 variable: first the second 816-byte item, then the constant 1 stored to the 0x195 flags.
    register u32 one asm("$16");
    cam = func_00276348();
    w = func_002766d0();
    select_clear_items(jiminy_list_sel);
    Tz__JmReport__FileAlloc();
    for (s32 i = 0; i < 4; i++) tab[i] = 3;
    base = tz_menu_priority;
    id = base - 1;
    func_0028d8c0(w, id, jiminy_item_seq, jiminy_item_image, jiminy_layout, 163, -1, 0);
    one = (u32)w + 0x330; asm("" : "+r"(one));
    func_00139620(w);
    func_0028dcc0(w, cam);
    func_0028d8c0((u8*)one, id, jiminy_item_seq, jiminy_item_image, jiminy_layout, 166, -1, 0);
    id = base + 3;
    func_00139620((u8*)one);
    func_0028dcc0((u8*)one, cam);
    one = 1;
    cur = w + 0x660;
    func_0028d980(cur, id, jiminy_item_seq, jiminy_item_image, jiminy_layout, 170, -1, -1, 0);
    func_001395f8(cur);
    func_0028dcc0(cur, cam);
    par = cur;
    cur = w + 0x814;
    s = (Sub*)(w + 0x678); s->fl |= 8;
    par[0x195] = one;
    func_0028d980(cur, id, jiminy_item_seq, jiminy_item_image, jiminy_layout, 3, -1, -1, 0);
    func_00139620(cur);
    func_0028dcc0(cur, par);
    ((DkSpriteMessage*)cur)->align_type = 2;
    s = (Sub*)(w + 0x82C); s->fl |= 8;
    cur[0x195] = one;
    cur = w + 0x9C8;
    func_0028d980(cur, id, jiminy_item_seq, jiminy_item_image, jiminy_layout, 171, -1, -1, 0);
    func_001395f8(cur);
    func_0028dcc0(cur, cam);
    par2 = cur;
    cur = w + 0xB7C;
    s = (Sub*)(w + 0x9E0); s->fl |= 8;
    par2[0x195] = one;
    func_0028d980(cur, id, jiminy_item_seq, jiminy_item_image, jiminy_layout, 3, -1, -1, 0);
    func_00139620(cur);
    func_0028dcc0(cur, par2);
    ((DkSpriteMessage*)cur)->align_type = 2;
    s = (Sub*)(w + 0xB94); s->fl |= 8;
    cur[0x195] = one;
    Tz__Select__SetItem(jiminy_list_sel, 0, jiminy_item_seq, jiminy_item_image, jiminy_layout, -1, tab, tab);
    func_00139620(func_002891b8(jiminy_list_sel, 0));
    func_0028dcc0(func_002891b8(jiminy_list_sel, 0), w);
    Tz__JmReport__CreateGra(0);
    jmreport_set_story_mess();
    func_00276690(1);
    func_0028af28(jiminy_list_sel, 16);
    func_00287cc0(0);
}
}  // namespace n00296588

// 002968d8 (was src/anon/batch_w95.cpp)
namespace n002968d8 {
extern u32 jiminy_list_sel asm("jiminy_list_sel");
s32 select_update_input(u32) asm("select_update_input");
s32 func_00287cd0(void) asm("func_00287cd0");
void Tz__JmReport__UpdateLoad(void) asm("Tz__JmReport__UpdateLoad");
s32 func_00289310(u32) asm("func_00289310");
s32 state_is_150(void) asm("state_is_150");
// state_is_150
void Tz__Jiminy__SetParentSeqNum(u32, u32) asm("Tz__Jiminy__SetParentSeqNum");
void func_00287c90(u32) asm("func_00287c90");
u32 Tz__MenuBase__PadSE(s32, s32, u32, u32, u32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(u32) asm("func_00242848");
void func_00287da0(void) asm("func_00287da0");
// Journal Roxas report page control: updates input and loading, sets the parent
// sequence, plays pad sounds, and goes back on cancel.
/*TARGET 002968d8*/
void Tz__JmReport__ControlRoxas(void) asm("Tz__JmReport__ControlRoxas");
void Tz__JmReport__ControlRoxas(void) {
    s32 sel = select_update_input(jiminy_list_sel);
    s32 busy = func_00287cd0();
    Tz__JmReport__UpdateLoad();
    if (sel != -1 || func_00289310(jiminy_list_sel)) {
        if (!state_is_150()) Tz__Jiminy__SetParentSeqNum(0, 2);  // state_is_150
    }
    if (!busy && state_is_150()) func_00287c90(1);  // state_is_150
    if (func_00242848(Tz__MenuBase__PadSE(sel, func_00289310(jiminy_list_sel), 1, 0, 1))) return;
    switch (sel) {
    case -4:
    case -2:
        func_00287da0();
        break;
    case -1:
        break;
    }
}
}  // namespace n002968d8

// 002969e0 (was src/anon/batch_w77.cpp)
namespace n002969e0 {
extern u32 jm_report_layfile asm("jm_report_layfile");
extern u8 jm_report_file_requested asm("jm_report_file_requested");
void func_0023f900(u32) asm("func_0023f900");
s32 func_00292630(void) asm("func_00292630");
s8* func_00276568(void) asm("func_00276568");
s32 func_00287bc0(void) asm("func_00287bc0");
u32 Tz__JmWorldSel__GetId2Info(s32) asm("Tz__JmWorldSel__GetId2Info");
s32 func_002941d8(u32) asm("func_002941d8");
u32 get_global_36f598(void) asm("get_global_36f598");
// get_global_36f598
u32 get_global_36f594(void) asm("get_global_36f594");
// get_global_36f594
u32 func_00293db8(s32, u32) asm("func_00293db8");
void func_0023fa08(u32, u32) asm("func_0023fa08");
// Journal report page: loads the report layout file for the selected world (or the
// default one) unless the data is already loaded; remembers whether a request was made.
/*TARGET 002969e0*/
void Tz__JmReport__FileAlloc(void) asm("Tz__JmReport__FileAlloc");
void Tz__JmReport__FileAlloc(void)
{
    func_0023f900(jm_report_layfile);
    if (!func_00292630()) {
        s8 c = *func_00276568();
        u32 v;
        if (func_00287bc0() == 2) {
            if (c == 1 && func_002941d8(Tz__JmWorldSel__GetId2Info(1))) v = get_global_36f598();
            else v = Tz__JmWorldSel__GetId2Info(c) + 1;
        } else {
            v = get_global_36f594();  // get_global_36f594
        }
        func_0023fa08(jm_report_layfile, func_00293db8(2, v));
        jm_report_file_requested = 1;
    } else {
        jm_report_file_requested = 0;
    }
}
}  // namespace n002969e0

// 00296ab0 (was src/anon/auto80_199_queue.cpp)
namespace n00296ab0 {
// Journal report: frees its layout file and data if loaded.
/*TARGET 00296ab0*/
void Tz__JmReport__LeaveAll(void) asm("_Z22Tz__JmReport__LeaveAllv");
void Tz__JmReport__LeaveAll(void) {
    if (jm_report_file_requested != 0) {
        if (func_0023f900(jm_report_layfile) != 0) {
            layfile_free_data(jm_report_layfile);
        }
    }
    func_00293d80(5101);
    jm_report_file_requested = 0;
}
}  // namespace n00296ab0

// 00296b08 (was src/anon/batch_w42.cpp)
namespace n00296b08 {
// 00296b08
extern u8 jm_report_file_requested asm("jm_report_file_requested");
extern u8 jm_report_panels_created asm("jm_report_panels_created");
void Tz__JmReport__FileAlloc(void) asm("Tz__JmReport__FileAlloc");
void Tz__JmReport__CreateGra(s32) asm("Tz__JmReport__CreateGra");
// Journal story page load step: allocates the file if needed, then creates the pictures once it has loaded.
/*TARGET 00296b08*/
void Tz__JmReport__UpdateLoad(void) asm("Tz__JmReport__UpdateLoad");
void Tz__JmReport__UpdateLoad(void)
{
    if (!(jm_report_file_requested && jm_report_panels_created)) {
        if (!jm_report_file_requested) Tz__JmReport__FileAlloc();
        if (jm_report_file_requested && !jm_report_panels_created) Tz__JmReport__CreateGra(1);
    }
}
}  // namespace n00296b08

// 00296b80 (was src/anon/batch_w3717.cpp)
namespace n00296b80 {
u8* func_002766d0(void) asm("func_002766d0");
s32 func_0023aa18(u8*) asm("func_0023aa18");
s32 func_0023aa38(u8*) asm("func_0023aa38");
s32 func_0023f1b0(s32) asm("func_0023f1b0");
s32 func_0023c4b8(s32, s32) asm("func_0023c4b8");
s32 func_0023f988(s32, s32) asm("func_0023f988");
void YI__IMAGE__Init(u8*, s32) asm("YI__IMAGE__Init");
void dk__Sprite__create(u8*, s32, s32, u8*, s32, s32) asm("dk__Sprite__create");
void func_00139620(u8*) asm("func_00139620");
void func_0028dcc0(u8*, u8*) asm("func_0028dcc0");
void func_00138c68(u8*, s32, s32) asm("func_00138c68");
extern u8 jm_report_file_requested asm("jm_report_file_requested");
extern u8 jm_report_panels_created asm("jm_report_panels_created");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern s32 jiminy_layout asm("jiminy_layout");
extern s32 jm_report_layfile asm("jm_report_layfile");
extern s32 D_0037473c asm("D_0037473c");
extern s32 D_00374740 asm("D_00374740");
extern s32 D_00374744 asm("D_00374744");
extern s32 D_00374748 asm("D_00374748");
extern s32 D_0037474c asm("D_0037474c");
extern s32 D_00374738 asm("D_00374738");
/*TARGET 00296b80*/
// Sets up the two party-member panels (i = 0, 1) once, then marks jm_report_panels_created.
// The globals read through block-local pointers (pd, pa, pb, pg) and the constant in `one` are
// loop invariants that live two or more insns, so the loop pass moves them out; they get no
// register and are loaded again at each use. p is set inside the i == 0 arm; the loop pass moves it out too (s7).
void Tz__JmReport__CreateGra(u8 flag) asm("Tz__JmReport__CreateGra");
// Sets up the two party-member panels (i = 0, 1) once, then marks jm_report_panels_created.
// The globals read through block-local pointers (pd, pa, pb, pg) and the constant in `one` are
// loop invariants that live two or more insns, so the loop pass moves them out; they get no
// register and are loaded again at each use. p is set inside the i == 0 arm; the loop pass moves it out too (s7).
void Tz__JmReport__CreateGra(u8 flag) {
    u8* w = func_002766d0();
    if (jm_report_file_requested == 0) return;
    if (jm_report_panels_created != 0) return;
    u8* q0 = w + 0x18;
    s32 i = 0;
    s32 a = func_0023aa18(q0);
    s32 b = func_0023aa38(q0);
    do {
        s32* pd = &tz_menu_priority; s32* pa = &D_0037473c; s32* pb = &D_00374738; s32 d = *pd; s32 id = d + 2; s32 m; if (i == 0) { m = *pa; } else { id = d + 1; m = *pb; }
        s32* pg = &jiminy_layout; u8 one = 1; s32 c = func_0023c4b8(func_0023f1b0(*pg), m);
        s32 e = func_0023f988(jm_report_layfile, i);
        u8* q = w + i * 0x1a0 + 0xdca0;
        YI__IMAGE__Init(q, e);
        q[0x190] = one;
        s32 x, y;
        if (flag) {
            x = i == 0 ? D_00374748 : D_00374740;
            y = i == 0 ? D_0037474c : D_00374744;
        } else {
            x = i == 0 ? D_0037474c : D_00374744;
            y = -1;
        }
        u8* ob = w + i * 0x198;
        u8* o = ob + 0x4398;
        JmSpriteSeq* o2 = (JmSpriteSeq*)(ob + 0x43b0);
        dk__Sprite__create(o, id, c, w + i * 0x1a0 + 0xdca0, x, 0);
        ((DkSprite*)o)->sq_num = y;
        func_00139620(o);
        o2->flags_b8 |= 8;
        o[0x195] = 1;
        if (i == 0) {
            u8* p = w + 0x4398;
            func_0028dcc0(p, w);
            func_00138c68(p, a, b);
        } else {
            func_0028dcc0(o, w + 0x330);
        }
        i++;
    } while (i < 2);
    jm_report_panels_created = 1;
}
}  // namespace n00296b80

// 00296da8 (was src/anon/batch_w76.cpp)
namespace n00296da8 {
// 0028de08: moved to src/anon/unit_0028c878.cpp

s8* func_00276568(void) asm("func_00276568");
s32 Tz__JmTreasure__isNoneTreasureWorld(s8) asm("Tz__JmTreasure__isNoneTreasureWorld");
s32 Tz__JmPuzzle__isEnable(void) asm("Tz__JmPuzzle__isEnable");
s32 Tz__JmQuest__isEnable(s8) asm("Tz__JmQuest__isEnable");
s32 Tz__JmMiniGame__isEnable(s8) asm("Tz__JmMiniGame__isEnable");
s32 JmReport_GetIndex(u32 idx) asm("_ZN2Tz8JmReport8GetIndexEj");
// Maps a Journal report page index to its section, skipping sections not open in the
// current world (treasure, puzzle, quest, minigame).
/*TARGET 00296da8*/
s32 JmReport_GetIndex(u32 idx) asm("_ZN2Tz8JmReport8GetIndexEj");
s32 JmReport_GetIndex(u32 idx)
{
    s32 list[9];
    s32* p = list;
    for (s32 i = 0; i < 9; i++) {
        if (i == 3 && Tz__JmTreasure__isNoneTreasureWorld(*func_00276568())) continue;
        if (i == 4 && !Tz__JmPuzzle__isEnable()) continue;
        if (i == 6 && !Tz__JmQuest__isEnable(*func_00276568())) continue;
        if (i == 7 && !Tz__JmMiniGame__isEnable(*func_00276568())) continue;
        *p++ = i;
    }
    return list[idx];
}
}  // namespace n00296da8

// 00296ea8 (was src/tozawa/cmenu_jiminy.cpp)
namespace Tz { // method 00296ea8
u32 func_00289310() asm("_ZN2Tz6Select12isCursorMoveEv");
void func_00296ed0() asm("_ZN2Tz8JmReport10DrawUpdateEPNS_6SelectEii");
// Updates the Journal story page drawing after the cursor moves.
/*TARGET 00296ea8*/
void Jiminy::DrawSelector(Select*, s32, s32) {
    if (func_00289310() != 0u) {
        func_00296ed0();
    }
}
}  // Tz

// 00296ed0 (was src/tozawa/jm_report.cpp)
namespace Tz { // method 00296ed0
extern u16 jm_report_help_msg_ids[] asm("jm_report_help_msg_ids");
extern u32 jiminy_list_sel asm("jiminy_list_sel");
// Journal report page: draws the help message for the selected list entry, or message
// 18751 in mode 1.
/*TARGET 00296ed0*/
void JmReport::DrawUpdate(Select*, s32, s32) {
    u32 a0 = 0;
    u32 v0 = (u32)MenuBase::GetMode();
    if (v0 == 1) {
        goto special;
    }
    v0 = GetData(jiminy_list_sel);
    v0 = GetIndex(v0);
    v0 <<= 1;
    v0 = (u32)(((u8*)jm_report_help_msg_ids) + v0);
    a0 = *(u16*)v0;
    goto call;
special:
    a0 = 18751;
call:
    DrawMessage(a0, 0);
}
}  // Tz

// 00296f28 (gap: report draw-update callback)
namespace g00296f28 {
s32 func_00287bc0(void) asm("func_00287bc0");
void Tz__Jiminy__GetMainFrameLRMode(s32, s32*, s32*) asm("Tz__Jiminy__GetMainFrameLRMode");
u32 func_00296da8(s32) asm("func_00296da8");
// Journal story list callback: returns 1 for the two side keys (setting the L/R mode),
// otherwise whether the entry is below 9.
s32 cb(s32 a0) asm("D_00296f28");
s32 cb(s32 a0) {
    s32 x, y;
    s32 r = func_00287bc0();
    if ((u32)(a0 + 9) < 2) {
        Tz__Jiminy__GetMainFrameLRMode(r, &x, &y);
        return 1;
    }
    return func_00296da8(a0) < 9;
}
}  // namespace g00296f28

// 00296f80 (was src/anon/tiny.cpp)
namespace n00296f80 {
extern u32 D_0035f584[2] asm("D_0035f584");
/*TARGET 00296f80*/
u32 get_global_36f594(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z17get_global_36f594jjjj");
u32 get_global_36f594(u32 a0, u32 a1, u32 a2, u32 a3) {  // get_global_36f594
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return D_0035f584[0];
}
}  // namespace n00296f80

// 00296f90 (was src/anon/tiny.cpp)
namespace n00296f90 {
extern u32 D_0035f584[2] asm("D_0035f584");
/*TARGET 00296f90*/
u32 get_global_36f598(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z17get_global_36f598jjjj");
u32 get_global_36f598(u32 a0, u32 a1, u32 a2, u32 a3) {  // get_global_36f598
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return D_0035f584[1];
}
}  // namespace n00296f90

// 00296fa0 (was src/tozawa/jm_story.cpp)
namespace Tz { // method 00296fa0
u32 LoadDataGetSystem() asm("_ZN2Tz17LoadDataGetSystemEv");
u32 LoadDataAlloc(u32, u32) asm("_ZN2Tz13LoadDataAllocEjj");
extern u32 jm_story_work asm("jm_story_work");
// Allocates the Journal story work area.
/*TARGET 00296fa0*/
u32 JmStory::Init() {
    u32 result = LoadDataGetSystem();
    result = LoadDataAlloc(520, result);
    jm_story_work = result;
    return result;
}
}  // Tz

// 00296fd0 (was src/anon/tiny_auto80_queue.cpp)
namespace n00296fd0 {
extern u32 jm_story_work asm("jm_story_work");
u32 func_00106420(...) asm("func_00106420");
// Journal story: frees its work memory.
/*TARGET 00296fd0*/
void Tz__JmStory__Exit(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z17Tz__JmStory__Exitjjjjjjjj");
void Tz__JmStory__Exit(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = jm_story_work;
    r4 = r15;
    if (r15 != 0u) {
        ((void(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
        jm_story_work = 0u;
    }
}
}  // namespace n00296fd0

// 00297008 (was src/anon/misc_2.cpp)
namespace n00297008 {
/*TARGET 00297008*/
void Tz__JmStory__FadeOutAll(void* self) asm("_Z23Tz__JmStory__FadeOutAllPv");
void Tz__JmStory__FadeOutAll(void* self) {}
}  // namespace n00297008

// 00297010 (was src/tozawa/jm_story.cpp)
namespace Tz { // method 00297010
void func_00274ac8() asm("_ZN2Tz6Jiminy13JmCommonLeaveEv");
// Leaves the Journal story page and its sprites when it is the current mode.
/*TARGET 00297010*/
void JmStory::LeaveAll() {
    if (MenuBase::GetMode() == 3) {
        func_00274ac8();
        LeaveAllPost(0);
    }
}
}  // Tz

// 00297050 (was src/anon/batch_w1614.cpp)
namespace n00297050 {
// 0x00260418: definition moved into src/anon/unit_0025f6b8.cpp
struct LE8 { s16 a; s16 b; s16 c; s16 x; };
struct LL8 { s16 n; s16 pad[3]; LE8 e[1]; };
extern LL8* jm_story_work asm("jm_story_work");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern s32 jiminy_item_seq asm("jiminy_item_seq");
extern s32 jiminy_item_image asm("jiminy_item_image");
extern s32 jiminy_layout asm("jiminy_layout");
extern s32 jiminy_list_sel asm("jiminy_list_sel");
extern s32 jiminy_scroll_bar asm("jiminy_scroll_bar");
struct W436 { u8 pad[420]; u32 f420; u8 pad2[12]; void (*f436)(void); };
void* func_00276348(void) asm("func_00276348");
u8* func_002766d0(void) asm("func_002766d0");
void func_00276690(s32) asm("func_00276690");
void select_clear_items(s32) asm("select_clear_items");
void Tz__SelHist__Create(s32, s32, s32) asm("Tz__SelHist__Create");
void Tz__Jiminy__CreateCover(void) asm("Tz__Jiminy__CreateCover");
void func_0028d8c0_m7050(u8*, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
void func_00139620_m7050(void*) asm("func_00139620");
void func_0028dcc0_m7050(void*, void*) asm("func_0028dcc0");
void func_00288d80_m7050(s32, s32, s32, s32, s32, s32, s16*, s16*) asm("Tz__Select__SetItem");
W436* func_002891b8_m7050(s32, s32) asm("func_002891b8");
void func_002978f0(void) asm("func_002978f0");
void func_001395f8_m7050(void*) asm("func_001395f8");
s32 func_0023aa78(u8*) asm("func_0023aa78");
void func_00138c68_m7050(u8*, s32, s32) asm("func_00138c68");
void Tz__JmStory__GetStoryInfo(void) asm("Tz__JmStory__GetStoryInfo");
void Tz__Select__SetSelectMax(s32, s32) asm("Tz__Select__SetSelectMax");
void func_002891f0_m7050(s32, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void Tz__Select__SetSelectTop(s32, s32) asm("Tz__Select__SetSelectTop");
void* func_0023f1b0(s32) asm("func_0023f1b0");
s32 func_0023c4b8(void*, s32) asm("func_0023c4b8");
s32 func_00236ca8(s32, s32) asm("func_00236ca8");
s32 func_00276678(void) asm("func_00276678");
void Tz__ScrollBar__Create(s32, s32, s32, s32, s32, s32, s32, u8*, s32) asm("Tz__ScrollBar__Create");
void Tz__ScrollBar__SetPos(s32, s32) asm("Tz__ScrollBar__SetPos");
void func_0028af28(s32, s32) asm("func_0028af28");
void Tz__Select__SetPageMode(s32, s32) asm("Tz__Select__SetPageMode");
void set_field28_half(s32, s32) asm("set_field28_half");
void func_0028b1e8_m7050(s32, s32) asm("func_0028b1e8");
void Tz__JmStory__UpdateNewMark(void) asm("Tz__JmStory__UpdateNewMark");
void jmstory_show_help_48d7(void) asm("jmstory_show_help_48d7");
void func_00287cc0(s32) asm("func_00287cc0");
// Sets up the Journal story page for the chosen world: creates the list and
// cover and the story text rows.
/*TARGET 00297050*/
void Tz__JmStory__Setup(void) asm("Tz__JmStory__Setup");
void Tz__JmStory__Setup(void)
{
    s16 c[2][4];
    s32 i;
    s32 j;
    s32 y;
    void* o = func_00276348();
    u8* w = func_002766d0();
    func_00276690(1);
    select_clear_items(jiminy_list_sel);
    Tz__SelHist__Create(0, -1, 0);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) c[i][j] = 2;
    }
    s32 m = tz_menu_priority - 1;
    u8* w2 = w + 1224;
    y = 0;
    Tz__Jiminy__CreateCover();
    func_0028d8c0_m7050(w, m, jiminy_item_seq, jiminy_item_image, jiminy_layout, 96, -1, 0);
    func_00139620_m7050(w);
    func_0028dcc0_m7050(w, o);
    func_0028d8c0_m7050(w2, m, jiminy_item_seq, jiminy_item_image, jiminy_layout, 100, -1, 0);
    func_00139620_m7050(w2);
    func_0028dcc0_m7050(w2, o);
    func_00288d80_m7050(jiminy_list_sel, 0, jiminy_item_seq, jiminy_item_image, jiminy_layout, -1, c[0], c[1]);
    func_00139620_m7050(func_002891b8_m7050(jiminy_list_sel, 0));
    func_0028dcc0_m7050(func_002891b8_m7050(jiminy_list_sel, 0), w);
    *(u32*)&func_002891b8_m7050(jiminy_list_sel, 0)->f436 = (u32)func_002978f0;
    *(u32*)&func_002891b8_m7050(jiminy_list_sel, 0)->f420 = 0x60000008;
    func_001395f8_m7050(func_002891b8_m7050(jiminy_list_sel, 0));
    m = tz_menu_priority;
    s32 h = func_0023aa78(w + 24);
    for (i = 0; i < 10; i++) {
        u8* p = w + 0xa998 + i * 408;
        func_0028d8c0_m7050(p, m + 1, jiminy_item_seq, jiminy_item_image, jiminy_layout, 2, -1, 0);
        func_0028dcc0_m7050(p, w);
        func_00138c68_m7050(p, 0, y);
        y += h;
    }
    Tz__JmStory__GetStoryInfo();
    s32 tot = 0;
    for (i = 0; i < jm_story_work->n - 1; i++) tot += jm_story_work->e[i].x;
    s32 sum = tot;
    s32 last = jm_story_work->e[jm_story_work->n - 1].x;
    tot = sum + 1;
    if (last > 10) { s32 ex = last - 10; tot += ex; }
    Tz__Select__SetSelectMax(jiminy_list_sel, tot);
    func_002891f0_m7050(jiminy_list_sel, 0, 0, -1, -1);
    Tz__Select__SetSelectTop(jiminy_list_sel, sum);
    s32 r1 = func_0023c4b8(func_0023f1b0(jiminy_layout), jiminy_item_seq);
    s32 r2 = func_00236ca8(((JmLayoutHead*)func_0023f1b0(jiminy_layout))->image_freeze, jiminy_item_image);
    s32 last2 = jm_story_work->e[jm_story_work->n - 1].x;
    m = tz_menu_priority;
    s32 v = sum + 10;
    if (last2 >= 10) v = sum + last2;
    Tz__ScrollBar__Create(jiminy_scroll_bar, m, r1, r2, func_00276678(), v, 10, w2, 0);
    Tz__ScrollBar__SetPos(jiminy_scroll_bar, sum);
    func_0028af28(jiminy_list_sel, 16);
    Tz__Select__SetPageMode(jiminy_list_sel, 1);
    set_field28_half(jiminy_list_sel, 10);
    func_0028b1e8_m7050(jiminy_list_sel, 0);
    Tz__JmStory__UpdateNewMark();
    jmstory_show_help_48d7();
    func_00287cc0(0);
}
}  // namespace n00297050

// 00297478 (was src/anon/batch_w3760_nsa.cpp)
// shared by the functions below (was copied into each namespace)
struct Ent;
struct Ent { u16 id; s16 idx; s16 mul; s16 val; };

namespace n00297478 {
struct Hdr { s16 n; u16 m; s16 z; s16 pad; Ent e[64]; };
struct Src { s8 k; u8 pad[7]; u16 id; u16 pad2; };
struct SrcList { u8 pad[8]; s32 n; u8 pad2[4]; Src s[1]; };
struct Lim { u8 pad[0x14]; s32 v; };
extern Hdr* jm_story_work asm("jm_story_work");
s32 func_002766d0(void) asm("func_002766d0");
SrcList* func_00294000(s32) asm("func_00294000");
void memset(void*, s32, s32) asm("memset");
s8* func_00276568(void) asm("func_00276568");
s32 func_00294268(Src*) asm("func_00294268");
u16 func_0023aa78(s32) asm("func_0023aa78");
s32 func_0023aa58(s32) asm("func_0023aa58");
Lim* func_001aae68(s32) asm("func_001aae68");
s32 YS__MESSAGE__Get(u16) asm("YS__MESSAGE__Get");
s16 YS__MESSAGE__count_lines(s32) asm("YS__MESSAGE__count_lines");
// Collects the story entries for a Journal Story page: text, line counts and positions.
/*TARGET 00297478*/
void Tz__JmStory__GetStoryInfo(void) asm("Tz__JmStory__GetStoryInfo");
void Tz__JmStory__GetStoryInfo(void) {
    s32 base = func_002766d0();
    SrcList* l = func_00294000(1);
    Src* s = l->s;
    s32 cnt = 0;
    s32 i = 0;
    memset(jm_story_work, 0, 0x208);
    for (; i < l->n; i++) {
        s8 c = *func_00276568();
        if (s[i].k == c && func_00294268(&s[i])) {
            jm_story_work->e[cnt].id = s[i].id;
            jm_story_work->e[cnt].idx = i;
            cnt++;
        }
    }
    jm_story_work->n = cnt;
    u16 m = func_0023aa78(base + 0x18);
    s32 d = 15;
    s32 t = func_0023aa58(base + 0x18);
    if (t != 0) d = t;
    Lim* lim = func_001aae68(3);
    jm_story_work->m = m;
    t = m - d - lim->v;
    if (t < 0) jm_story_work->m -= t;
    for (i = 0; i < jm_story_work->n; i++) {
        jm_story_work->e[i].val = YS__MESSAGE__count_lines(YS__MESSAGE__Get(jm_story_work->e[i].id));
        jm_story_work->e[i].mul = (u16)jm_story_work->e[i].val * jm_story_work->m;
    }
    jm_story_work->z = 0;
}
}  // namespace n00297478

// 00297630 (was src/anon/batch_w109.cpp)
namespace n00297630 {
// 0x0027ff00: definition moved into src/anon/unit_0027f2b0.cpp

// ---- f14.cpp
extern s32 jiminy_list_sel asm("jiminy_list_sel");
s32 select_update_input(s32) asm("select_update_input");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 Tz__Jiminy__isExistParent(void) asm("Tz__Jiminy__isExistParent");
s32 func_0028acc8(s32) asm("func_0028acc8");
s32 Tz__Jiminy__isExistSeqTbl(void) asm("Tz__Jiminy__isExistSeqTbl");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
void func_00297010(void) asm("func_00297010");
s32 func_00292630(void) asm("func_00292630");
void func_00276690(s32) asm("func_00276690");
void func_00287c30(void) asm("func_00287c30");
void func_0028af18(s32, s32) asm("func_0028af18");
void func_0028b1e8(s32, s32) asm("func_0028b1e8");
void Tz__Jiminy__LoadData(s32) asm("Tz__Jiminy__LoadData");
// state_dispatch_0_1_2
void func_002925c0(void) asm("func_002925c0");
s32 func_00276358(void) asm("func_00276358");
void Tz__Jiminy__SetParentSeqNum(s32, s32) asm("Tz__Jiminy__SetParentSeqNum");
void Tz__JmReport__Setup(void) asm("Tz__JmReport__Setup");
s32 func_00289310(s32) asm("func_00289310");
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
// record884_refresh_by_index
void Tz__JmStory__FadeOutAll(void) asm("Tz__JmStory__FadeOutAll");
void Tz__Jiminy__FadeOutHelp(void) asm("Tz__Jiminy__FadeOutHelp");
void func_00287c00(s32) asm("func_00287c00");
void func_00287cc0(s32) asm("func_00287cc0");
// Control loop of the Journal Story page: reads input, moves through the story entries,
// changes world and goes back to the parent page on cancel.
/*TARGET 00297630*/
void Tz__JmStory__Control(void) asm("Tz__JmStory__Control");
void Tz__JmStory__Control(void) {
    s32 a = select_update_input(jiminy_list_sel);
    s32 st = func_00287cd0();
    func_00287bc0();
    if (st == 2) {
        if (Tz__Jiminy__isExistParent() || func_0028acc8(jiminy_list_sel) || Tz__Jiminy__isExistSeqTbl()) {
            if (a != -1) {
                menu_pad_mask_add(0);
                func_00297010();
            }
            return;
        }
        if (func_00292630()) return;
        func_00276690(0);
        func_00297010();
        func_00287c30();
        s32 b = func_00287bc0();
        func_0028af18(jiminy_list_sel, 115);
        func_0028b1e8(jiminy_list_sel, 1);
        Tz__Jiminy__LoadData(b);  // state_dispatch_0_1_2
        func_002925c0();
        Tz__Jiminy__SetParentSeqNum(func_00276358(), 0);
        if (b == st) Tz__JmReport__Setup();
        return;
    }
    if (a != -1 || func_00289310(jiminy_list_sel)) {
        if (!state_is_150()) {  // state_is_150
            Tz__Jiminy__SetParentSeqNum(0, 2);
            Tz__Jiminy__SetLoopMainFrame();
        }
    }
    if (st == 0 && state_is_150()) func_00287c90(1);  // state_is_150
    if (!func_00242848(Tz__MenuBase__PadSE(a, func_00289310(jiminy_list_sel), 1, 0, 1))) {
        switch (a) {
        case -4:
            func_00287da0();
            break;
        case -1:
            break;
        case -2:
            Tz__SelHist__FadeOut(0);  // record884_refresh_by_index
            Tz__JmStory__FadeOutAll();
            Tz__Jiminy__FadeOutHelp();
            Tz__Jiminy__SetParentSeqNum(1, 1);
            func_00287c00(2);
            func_00287cc0(2);
            break;
        }
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n00297630

// 00297878 (gap: story select step)
namespace g00297878 {
extern s32 jiminy_scroll_bar asm("jiminy_scroll_bar");
s32 func_00289310(s32) asm("func_00289310");
s32 func_0028b038(s32) asm("func_0028b038");
void Tz__ScrollBar__SetPos(s32, s32) asm("Tz__ScrollBar__SetPos");
void Tz__JmStory__UpdateNewMark(void) asm("Tz__JmStory__UpdateNewMark");
// Journal story: after the cursor moves, updates the scroll bar position and the "new" marks.
void func_00297878(s32 a0, u32 a1, s32 a2) asm("func_00297878");
void func_00297878(s32 a0, u32 a1, s32 a2) {
    if (func_00289310(a0)) {
        Tz__ScrollBar__SetPos(jiminy_scroll_bar, func_0028b038(a0));
        Tz__JmStory__UpdateNewMark();
    }
}
}  // namespace g00297878

// 002978d0 (was src/anon/tiny_wrappers_more.cpp)
namespace n002978d0 {
u32 func_00276c50(u32, u32, u32, u32) asm("_Z13func_00276c50jjjj");
/*TARGET 002978d0*/
u32 jmstory_show_help_48d7(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22jmstory_show_help_48d7jjjj");
u32 jmstory_show_help_48d7(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_00276c50(0x000048d7u, 0x00000000u, a2, a3);
}
}  // namespace n002978d0


// 002978f0 (gap: story list draw)
namespace n002978f0 {

struct Hdr { s16 n; s16 m; s16 z; s16 pad; Ent e[64]; };
struct Rc { u8 pad[20]; s32 w; };
extern s32 jiminy_list_sel asm("jiminy_list_sel");
extern u8* D_0035f224 asm("D_0035f224");
extern Hdr* jm_story_work asm("jm_story_work");
u8* func_002766d0(void) asm("func_002766d0");
s32 func_0028b040(s32) asm("func_0028b040");
void scis_set_rect(void*, s16, s16, u16, u16) asm("scis_set_rect");
void gif_send_2qw(void*) asm("gif_send_2qw");
s32 func_0023aa58(void*) asm("func_0023aa58");
s32 func_0023aa78(void*) asm("func_0023aa78");
Rc* func_001aae68(s32) asm("func_001aae68");
s32 YS__MESSAGE__Get(u16) asm("YS__MESSAGE__Get");
void YS__MESSAGEDRAW__MESSAGEDRAW(void*, s32, s32, s32, s32) asm("YS__MESSAGEDRAW__MESSAGEDRAW");
void YS__MESSAGEDRAW__set_line_space(void*, s32) asm("YS__MESSAGEDRAW__set_line_space");
void YS__MESSAGEDRAW__draw(void*, s32, s32, s32) asm("YS__MESSAGEDRAW__draw");
// Draws the story text of the Journal Story page at `x`/`y` inside a scissor rectangle.
// `z` is probably the scroll offset.
void func_002978f0(s32 x, s32 y, s32 z) asm("func_002978f0");
void func_002978f0(s32 x, s32 y, s32 z) {
    u8 buf[96];
    s32 lo;
    s32 sel;
    s32 i;
    s32 zz = z;
    lo = 15;
    i = 0;
    u8* ent = func_002766d0() + 24;
    s32 v = func_0028b040(jiminy_list_sel);
    s32 lim;
    s32 py;
    s32 b, acc, w;
    scis_set_rect(D_0035f224 + 32, x, y, 512 - x, jm_story_work->m * 10);
    gif_send_2qw(D_0035f224 + 32);
    lim = y + jm_story_work->m * 10;
    py = y;
    sel = 0;
    acc = func_0023aa58(ent);
    b = func_0023aa78(ent);
    if (acc) lo = acc;
    acc = 0;
    for (; i < jm_story_work->n; i++) {
        if (v == acc || v < acc + jm_story_work->e[i].val) {
            py = py - (v - acc) * jm_story_work->m;
            sel = i;
            break;
        }
        acc += jm_story_work->e[i].val;
    }
    {
        Rc* r = func_001aae68(3);
        w = b - lo - r->w;
    }
    if (w < 0) w = 0;
    for (i = sel; i < jm_story_work->n; i++) {
        YS__MESSAGEDRAW__MESSAGEDRAW(buf, 3, YS__MESSAGE__Get(jm_story_work->e[i].id), lo, 0);
        YS__MESSAGEDRAW__set_line_space(buf, w);
        YS__MESSAGEDRAW__draw(buf, x, py, zz);
        py += jm_story_work->e[i].mul;
        if (py >= lim) break;
    }
    gif_send_2qw(D_0035f224);
}
}  // namespace n002978f0
