/*
 * System overview: Jiminy's Journal collection pages (Tz::JmCollection) and dictionary (Tz::JmDic).
 * What it does in the game: loads and draws the collection lists, maps the cursor to an entry,
 * shows each entry's message, and sets up and fades out the dictionary pages.
 * Main functions: Tz::JmCollection (Control, CreateGra, Cur2SelNum, SelCheck, SetupSelMess,
 * UpdateLoad, FileAlloc, DrawUpdate, LeaveAll), Tz::JmDic (Setup, Exit, FadeOutAll).
 * Connections: Tz::Jiminy main frame (unit_002748a0.cpp), Ansem report and battle report pages.
 */
// Linked unit 0x00299920-0x0029af20 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "../harata/libdk/sprite_obj.h"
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

// 00299920 (was src/anon/batch_w3862.cpp)
namespace n00299920 {
// 0x0025eee8: definition moved into src/anon/unit_0025da20.cpp

u8* func_002766d0(void) asm("_ZN2Tz6Jiminy9GetSeqTblEv");
s32 sel_GetSelectMax(s32) asm("_ZN2Tz6Select12GetSelectMaxEv");
u8* func_002891b8(s32, s32) asm("func_002891b8");
s32 YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
void func_00138c10(u8*, s32) asm("func_00138c10");
void Tz__Select__SetSelectMax(s32, s32) asm("Tz__Select__SetSelectMax");
s32 jm_isFullOpen(void) asm("_ZN2Tz6Jiminy10isFullOpenEv");
s32 Tz__JmAnsem__isEnableAnsemReport(void) asm("Tz__JmAnsem__isEnableAnsemReport");
s32 Tz__JmNewInfo__isAnsemNew(s32) asm("Tz__JmNewInfo__isAnsemNew");
s32 Tz__JmNewInfo__isAnsemHist(s32) asm("Tz__JmNewInfo__isAnsemHist");
s32 Tz__JmComplete__isAnsemComp(void) asm("Tz__JmComplete__isAnsemComp");
s32 Tz__JmNewInfo__isWorldCharaNew(s32) asm("Tz__JmNewInfo__isWorldCharaNew");
s32 Tz__JmNewInfo__isWorldCharaHist(s32) asm("Tz__JmNewInfo__isWorldCharaHist");
s32 Tz__JmComplete__isCharaComp(s32) asm("Tz__JmComplete__isCharaComp");
s32 Tz__JmNewInfo__isTreasureNew(s32) asm("Tz__JmNewInfo__isTreasureNew");
s32 Tz__JmNewInfo__isTreasureHist(s32) asm("Tz__JmNewInfo__isTreasureHist");
s32 Tz__JmComplete__isTreasureComp(s32) asm("Tz__JmComplete__isTreasureComp");
s32 Tz__JmPuzzle__isEnable(void) asm("Tz__JmPuzzle__isEnable");
s32 Tz__JmNewInfo__isPuzzlePieceNew(s32) asm("Tz__JmNewInfo__isPuzzlePieceNew");
s32 Tz__JmNewInfo__isPuzzleInfoNew(s32) asm("Tz__JmNewInfo__isPuzzleInfoNew");
s32 Tz__JmNewInfo__isPuzzlePieceHist(s32) asm("Tz__JmNewInfo__isPuzzlePieceHist");
s32 Tz__JmNewInfo__isPuzzleInfoHist(s32) asm("Tz__JmNewInfo__isPuzzleInfoHist");
s32 Tz__JmComplete__isPuzzlePieceComp(s32) asm("Tz__JmComplete__isPuzzlePieceComp");
s32 Tz__JmComplete__isPuzzleGameComp(s32) asm("Tz__JmComplete__isPuzzleGameComp");
s32 jmc_isPuzzleInfoComp(s32) asm("_ZN2Tz10JmComplete16isPuzzleInfoCompEi");
s32 Tz__JmNewInfo__isNaviNew(s32) asm("Tz__JmNewInfo__isNaviNew");
s32 Tz__JmNewInfo__isNaviHist(s32) asm("Tz__JmNewInfo__isNaviHist");
s32 Tz__JmComplete__isNaviComp(s32) asm("Tz__JmComplete__isNaviComp");
s32 Tz__JmQuest__isEnable(s32) asm("Tz__JmQuest__isEnable");
s32 Tz__JmNewInfo__isQuestNew(s32) asm("Tz__JmNewInfo__isQuestNew");
s32 Tz__JmNewInfo__isQuestHist(s32) asm("Tz__JmNewInfo__isQuestHist");
s32 Tz__JmComplete__isQuestComp(s32) asm("Tz__JmComplete__isQuestComp");
s32 Tz__JmMiniGame__isEnable(s32) asm("Tz__JmMiniGame__isEnable");
s32 Tz__JmNewInfo__isMiniGameNew(s32) asm("Tz__JmNewInfo__isMiniGameNew");
s32 Tz__JmNewInfo__isMiniGameHist(s32) asm("Tz__JmNewInfo__isMiniGameHist");
s32 Tz__JmComplete__isMiniGameComp(s32) asm("Tz__JmComplete__isMiniGameComp");
s32 Tz__JmBattle__isEnableBattleReport(void) asm("Tz__JmBattle__isEnableBattleReport");
s32 Tz__JmNewInfo__isBattleNew(s32) asm("Tz__JmNewInfo__isBattleNew");
s32 Tz__JmNewInfo__isBattleHist(s32) asm("Tz__JmNewInfo__isBattleHist");
s32 Tz__JmComplete__isBattleComp(void) asm("Tz__JmComplete__isBattleComp");
s32 Tz__JmSynthe__isEnable(void) asm("Tz__JmSynthe__isEnable");
s32 Tz__JmNewInfo__isSynthesisNew(s32) asm("Tz__JmNewInfo__isSynthesisNew");
s32 Tz__JmNewInfo__isSynthesisHist(s32) asm("Tz__JmNewInfo__isSynthesisHist");
s32 Tz__JmComplete__isSynthesisComp(s32) asm("Tz__JmComplete__isSynthesisComp");
s32 Tz__JmDiagram__GetNewInfo(s32, s32) asm("Tz__JmDiagram__GetNewInfo");
s32 Tz__JmComplete__isDiagramComp(s32, s32) asm("Tz__JmComplete__isDiagramComp");
extern s32 jiminy_list_sel asm("jiminy_list_sel");
extern s32 D_00374908 asm("D_00374908");
extern s32 D_0037490c asm("D_0037490c");
extern u16 D_00374910[] asm("D_00374910");
/*TARGET 00299920*/
// Jiminy's journal: fills the menu items with each category's new/complete marks.
void Tz__JmCollection__SetupSelMess(void) asm("Tz__JmCollection__SetupSelMess");
// Jiminy's journal: fills the menu items with each category's new/complete marks.
void Tz__JmCollection__SetupSelMess(void) {
    s32 i = 0;
    s32 n = 0;
    s32 j;
    u8* seq = func_002766d0();
    s32 max = sel_GetSelectMax(jiminy_list_sel);
    for (; i < max; i++) {
        s32 show = 1;
        s32 c = 0;
        s32 b = 0;
        s32 a = 0;
        switch (i) {
        case 0:
            if (!Tz__JmAnsem__isEnableAnsemReport()) {
                if (!jm_isFullOpen()) continue;
                show = 0;
            }
            a = Tz__JmNewInfo__isAnsemNew(-1);
            b = Tz__JmNewInfo__isAnsemHist(-1);
            c = Tz__JmComplete__isAnsemComp();
            break;
        case 1:
            for (j = 0; j < 15; j++) {
                a = Tz__JmNewInfo__isWorldCharaNew(j);
                if (a) goto found;
            }
            a = Tz__JmNewInfo__isWorldCharaNew(16);
            if (a) {
            found:
                for (j = 0; j < 15; j++) {
                    b = Tz__JmNewInfo__isWorldCharaHist(j);
                    if (!b) goto cpart;
                }
                b = Tz__JmNewInfo__isWorldCharaHist(16);
            }
        cpart:
            for (j = 0; j < 15; j++) {
                c = Tz__JmComplete__isCharaComp(j);
                if (!c) goto done;
            }
            c = Tz__JmComplete__isCharaComp(16);
        done:
            break;
        case 2:
            a = Tz__JmNewInfo__isWorldCharaNew(17);
            b = Tz__JmNewInfo__isWorldCharaHist(17);
            c = Tz__JmComplete__isCharaComp(17);
            break;
        case 3:
            a = Tz__JmNewInfo__isWorldCharaNew(18);
            b = Tz__JmNewInfo__isWorldCharaHist(18);
            c = Tz__JmComplete__isCharaComp(18);
            break;
        case 4:
            a = Tz__JmNewInfo__isTreasureNew(-1);
            b = Tz__JmNewInfo__isTreasureHist(-1);
            c = Tz__JmComplete__isTreasureComp(-1);
            break;
        case 5:
            if (!Tz__JmPuzzle__isEnable()) {
                if (!jm_isFullOpen()) continue;
                show = 0;
            }
            a = 0;
            if (Tz__JmNewInfo__isPuzzlePieceNew(-1) || Tz__JmNewInfo__isPuzzleInfoNew(-1)) a = 1;
            if (Tz__JmNewInfo__isPuzzlePieceNew(-1) && !Tz__JmNewInfo__isPuzzleInfoNew(-1)) {
                b = Tz__JmNewInfo__isPuzzlePieceHist(-1);
            } else if (!Tz__JmNewInfo__isPuzzlePieceNew(-1) && Tz__JmNewInfo__isPuzzleInfoNew(-1)) {
                b = Tz__JmNewInfo__isPuzzleInfoHist(-1);
            } else if (Tz__JmNewInfo__isPuzzlePieceNew(-1) && Tz__JmNewInfo__isPuzzleInfoNew(-1)) {
                b = 0;
                if (Tz__JmNewInfo__isPuzzlePieceHist(-1) && Tz__JmNewInfo__isPuzzleInfoHist(-1)) b = 1;
            } else {
                b = 0;
            }
            c = 0;
            if (Tz__JmComplete__isPuzzlePieceComp(-1) && Tz__JmComplete__isPuzzleGameComp(-1) && jmc_isPuzzleInfoComp(-1)) c = 1;
            break;
        case 6:
            a = Tz__JmNewInfo__isNaviNew(-1);
            b = Tz__JmNewInfo__isNaviHist(-1);
            c = Tz__JmComplete__isNaviComp(-1);
            break;
        case 7:
            if (!Tz__JmQuest__isEnable(-1)) {
                if (!jm_isFullOpen()) continue;
                show = 0;
            }
            a = Tz__JmNewInfo__isQuestNew(-1);
            b = Tz__JmNewInfo__isQuestHist(-1);
            c = Tz__JmComplete__isQuestComp(-1);
            break;
        case 8:
            if (!Tz__JmMiniGame__isEnable(-1)) {
                if (!jm_isFullOpen()) continue;
                show = 0;
            }
            a = Tz__JmNewInfo__isMiniGameNew(-1);
            b = Tz__JmNewInfo__isMiniGameHist(-1);
            c = Tz__JmComplete__isMiniGameComp(-1);
            break;
        case 9:
            if (!Tz__JmBattle__isEnableBattleReport()) {
                if (!jm_isFullOpen()) continue;
                show = 0;
            }
            a = Tz__JmNewInfo__isBattleNew(-1);
            b = Tz__JmNewInfo__isBattleHist(-1);
            c = Tz__JmComplete__isBattleComp();
            break;
        case 10:
            if (!Tz__JmSynthe__isEnable()) {
                if (!jm_isFullOpen()) continue;
                show = 0;
            }
            {
                s32 x = Tz__JmNewInfo__isSynthesisNew(-1);  // temp: original sets a0 before copying a
                b = Tz__JmNewInfo__isSynthesisHist(-1);
                a = x;
            }
            c = Tz__JmComplete__isSynthesisComp(-1);
            break;
        case 11: {
            s32 r = Tz__JmDiagram__GetNewInfo(1, -1);
            if (r) {
                a = 1;
                b = r == 2;
            }
            c = Tz__JmComplete__isDiagramComp(1, 16);
            break;
        }
        }
        DkSpriteMessage* item = (DkSpriteMessage*)func_002891b8(jiminy_list_sel, n);
        item->text = YS__MESSAGE__Get(D_00374910[i]);
        if (show && a) {
            s32 v = b ? D_0037490c : D_00374908;
            func_00138c10(seq + n * 408 + 0xa998, v);
        }
        if (show && c) {
            func_00138c10(seq + n * 408 + 30360, 156);
        }
        n++;
    }
    Tz__Select__SetSelectMax(jiminy_list_sel, n);
}
}  // namespace n00299920

// 00299e70 (was src/anon/batch_w3731.cpp)
namespace n00299e70 {
extern s32 jiminy_list_sel asm("jiminy_list_sel");
extern u16 D_00374910[] asm("D_00374910");
s32 select_update_input(s32) asm("select_update_input");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 Tz__Jiminy__isExistParent(void) asm("Tz__Jiminy__isExistParent");
s32 func_0028acc8(s32) asm("func_0028acc8");
s32 Tz__Jiminy__isExistSeqTbl(void) asm("Tz__Jiminy__isExistSeqTbl");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
void Tz__JmCollection__LeaveAll(void) asm("Tz__JmCollection__LeaveAll");
s32 func_00292630(void) asm("func_00292630");
void func_00287c30(void) asm("func_00287c30");
s32 func_0028af18(s32, s32) asm("func_0028af18");
void Tz__Jiminy__LoadData(s32) asm("Tz__Jiminy__LoadData");
void func_002925c0(void) asm("func_002925c0");
s32 func_00276358(void) asm("func_00276358");
void Tz__Jiminy__SetParentSeqNum(s32, s32) asm("Tz__Jiminy__SetParentSeqNum");
void Tz__JmWorldSel__Setup(void) asm("Tz__JmWorldSel__Setup");
void Tz__JmReport__Setup(void) asm("Tz__JmReport__Setup");
void Tz__JmDic__Setup(void) asm("Tz__JmDic__Setup");
void Tz__JmAnsem__SetupTop(void) asm("Tz__JmAnsem__SetupTop");
void Tz__JmPuzzle__SetupTop(void) asm("Tz__JmPuzzle__SetupTop");
void Tz__JmTreasure__Setup(void) asm("Tz__JmTreasure__Setup");
void Tz__JmQuest__Setup(void) asm("Tz__JmQuest__Setup");
void Tz__JmMiniGame__Setup(void) asm("Tz__JmMiniGame__Setup");
void Tz__JmBattle__SetupTop(void) asm("Tz__JmBattle__SetupTop");
void Tz__JmSynthe__Setup(void) asm("Tz__JmSynthe__Setup");
void Tz__JmDiagram__Setup(s32) asm("Tz__JmDiagram__Setup");
void Tz__JmCollection__UpdateLoad(void) asm("Tz__JmCollection__UpdateLoad");
s32 func_00289310(s32) asm("func_00289310");
s32 state_is_150(void) asm("state_is_150");
void Tz__Jiminy__SetLoopMainFrame(void) asm("Tz__Jiminy__SetLoopMainFrame");
void func_00287c90(s32) asm("func_00287c90");
void Tz__JmCollection__SelCheck(void) asm("Tz__JmCollection__SelCheck");
s32 Tz__MenuBase__PadSE(s32, s32, s32, void (*)(void), s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
void func_00287da0(void) asm("func_00287da0");
void Tz__Jiminy__GetMainFrameLRMode(s32, s32*, s32*) asm("Tz__Jiminy__GetMainFrameLRMode");
void Tz__Jiminy__FadeOutHelp(void) asm("Tz__Jiminy__FadeOutHelp");
void func_00287c00(s32) asm("func_00287c00");
void func_00287cc0(s32) asm("func_00287cc0");
s32 Tz__JmCollection__Cur2SelNum(s32) asm("Tz__JmCollection__Cur2SelNum");
void func_0028fb28(s32, u16) asm("func_0028fb28");
void Tz__Jiminy__FadeOutMainFrameLR(void) asm("Tz__Jiminy__FadeOutMainFrameLR");
void func_002765e8(s32, s32, s32) asm("func_002765e8");
s32 func_00288040(void) asm("func_00288040");
void global_zero_4dwords(void) asm("global_zero_4dwords");
// Per-frame control of a Journal collection page: moves the cursor, loads the
// page data and goes back to the parent page.
/*TARGET 00299e70*/
void Tz__JmCollection__Control(void) asm("Tz__JmCollection__Control");
void Tz__JmCollection__Control(void)
{
    s32 r = select_update_input(jiminy_list_sel);
    s32 mode = func_00287cd0();
    s32 m = func_00287bc0();
    if (mode == 2) {
        if (Tz__Jiminy__isExistParent() || func_0028acc8(jiminy_list_sel) || Tz__Jiminy__isExistSeqTbl()) {
            if (r != -1) {
                menu_pad_mask_add(0);
                Tz__JmCollection__LeaveAll();
            }
            return;
        }
        if (func_00292630()) return;
        Tz__JmCollection__LeaveAll();
        func_00287c30();
        m = func_00287bc0();
        func_0028af18(jiminy_list_sel, 115);
        Tz__Jiminy__LoadData(m);
        func_002925c0();
        Tz__Jiminy__SetParentSeqNum(func_00276358(), 0);
        switch (m) {
        case 0: Tz__JmWorldSel__Setup(); break;
        case 2: Tz__JmReport__Setup(); break;
        case 14: case 18: case 21: Tz__JmDic__Setup(); break;
        case 24: Tz__JmAnsem__SetupTop(); break;
        case 27: Tz__JmPuzzle__SetupTop(); break;
        case 26: case 34: Tz__JmTreasure__Setup(); break;
        case 35: Tz__JmQuest__Setup(); break;
        case 36: Tz__JmMiniGame__Setup(); break;
        case 37: Tz__JmBattle__SetupTop(); break;
        case 39: Tz__JmSynthe__Setup(); break;
        case 40: Tz__JmDiagram__Setup(-1); break;
        }
        return;
    }
    Tz__JmCollection__UpdateLoad();
    s32 k;  // also holds the func_00289310 test below (the original reuses it; this keeps k out of mode's register)
    if ((r != -1 || (k = func_00289310(jiminy_list_sel))) && !state_is_150()) {
        Tz__Jiminy__SetParentSeqNum(0, 2);
        Tz__Jiminy__SetLoopMainFrame();
    }
    if (mode == 0 && state_is_150()) func_00287c90(1);
    if (!func_00242848(Tz__MenuBase__PadSE(r, func_00289310(jiminy_list_sel), 1, Tz__JmCollection__SelCheck, 1))) {
        switch (r) {
        case -4:
            func_00287da0();
            break;
        case -1:
            break;
        case -9:
        case -8: {
            s32 a, b;
            Tz__Jiminy__GetMainFrameLRMode(m, &a, &b);
            if (r == -8) {
                mode = b;
                r = 0;
            } else {
                mode = a;
                r = 1;
            }
            Tz__Jiminy__FadeOutHelp();
            Tz__Jiminy__SetParentSeqNum(r, 1);
            func_00287c00(mode);
            func_00287cc0(2);
            break;
        }
        default: {
            k = -1;
            switch (Tz__JmCollection__Cur2SelNum(r)) {
            case 0: k = 24; break;
            case 1: k = 14; break;
            case 2: k = 18; break;
            case 3: k = 21; break;
            case 4: k = 26; break;
            case 5: k = 27; break;
            case 6: k = 34; break;
            case 7: k = 35; break;
            case 8: k = 36; break;
            case 9: k = 37; break;
            case 10: k = 39; break;
            case 11: k = 40; break;
            }
            Tz__Jiminy__SetParentSeqNum(0, 1);
            func_0028fb28(0, D_00374910[Tz__JmCollection__Cur2SelNum(r)]);
            func_00287c00(k);
            Tz__Jiminy__FadeOutHelp();
            Tz__Jiminy__FadeOutMainFrameLR();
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
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n00299e70

// 0029a2a0 (was src/tozawa/jm_collection.cpp)
namespace Tz { // method 0029a2a0
extern u32 jm_collection_layfile asm("jm_collection_layfile");
extern u8 jm_collection_file_requested asm("jm_collection_file_requested");
u32 func_0023f900(u32) asm("func_0023f900");
u32 func_00292630() asm("func_00292630");
u32 Tz__JmWorldSel__GetId2Info(u32) asm("Tz__JmWorldSel__GetId2Info");
u32 func_00293db8(u32, u32) asm("func_00293db8");
void func_0023fa08(u32, u32) asm("func_0023fa08");
// Journal collection page: requests its layout file and the world data file.
/*TARGET 0029a2a0*/
void JmCollection::FileAlloc() {
    func_0023f900(jm_collection_layfile);
    if (func_00292630() == 0) {
        u8* p = (u8*)Tz__JmWorldSel__GetId2Info(15);
        u32 v = func_00293db8(2, (u32)(p + 1));
        func_0023fa08(jm_collection_layfile, v);
        jm_collection_file_requested = 1;
        return;
    }
    jm_collection_file_requested = 0;
}
}  // Tz

// 0029a310 (was src/anon/auto80_199_queue.cpp)
namespace n0029a310 {
// Journal collection: frees its layout file and data if loaded.
/*TARGET 0029a310*/
void jmcollection_file_free(void) asm("_Z22jmcollection_file_freev");
void jmcollection_file_free(void) {
    if (jm_collection_file_requested != 0) {
        if (func_0023f900(jm_collection_layfile) != 0) {
            layfile_free_data(jm_collection_layfile);
        }
    }
    func_00293d80(5101);
    jm_collection_file_requested = 0;
}
}  // namespace n0029a310

// 0029a368 (was src/anon/batch_wcx2.cpp)
namespace n0029a368 {
// 0x00294f00: definition moved into src/anon/unit_00292e60.cpp

// ---- 0029a368
extern bool jm_collection_file_requested asm("jm_collection_file_requested");
extern bool jm_collection_gra_created asm("jm_collection_gra_created");
void func_0029a2a0() asm("func_0029a2a0");
void Tz__JmCollection__CreateGra(u32) asm("Tz__JmCollection__CreateGra");
// Journal collection page load step: allocates the file if needed, then creates the pictures once it has loaded.
/*TARGET 0029a368*/
void Tz__JmCollection__UpdateLoad() asm("Tz__JmCollection__UpdateLoad");
void Tz__JmCollection__UpdateLoad() {
    if (jm_collection_file_requested && jm_collection_gra_created) return;
    if (!jm_collection_file_requested) func_0029a2a0();
    if (jm_collection_file_requested && !jm_collection_gra_created) Tz__JmCollection__CreateGra(1);
}
}  // namespace n0029a368

// 0029a3e0 (was src/anon/batch_w3758.cpp)
namespace n0029a3e0 {
// 0016cc18: moved to src/anon/unit_0016c770.cpp

struct Sub3e0 { u8 pad[184]; u32 f184; };
struct Spr3e0 { u8 pad[24]; Sub3e0 sub; u8 pad2[392-24-188]; s32 f392; u8 pad3[9]; u8 b405; u8 pad4[2]; };
struct Obj3e0 { u8 pad[400]; u8 b400; u8 pad2[15]; };
struct Big3e0 { u8 pad[0x4398]; Spr3e0 spr[2]; u8 pad2[0xdca0 - 0x4398 - 816]; Obj3e0 obj[2]; };
Big3e0* func_002766d0(void) asm("func_002766d0");
s32 func_0023aa18(u8*) asm("func_0023aa18");
s32 func_0023aa38(u8*) asm("func_0023aa38");
s32 func_0023f1b0(u32) asm("func_0023f1b0");
s32 func_0023c4b8(s32, u32) asm("func_0023c4b8");
s32 func_0023f988(u32, s32) asm("func_0023f988");
void YI__IMAGE__Init(Obj3e0*, s32) asm("YI__IMAGE__Init");
void dk__Sprite__create(Spr3e0*, u8*, s32, Obj3e0*, u32, s32) asm("dk__Sprite__create");
void func_00139620(Spr3e0*) asm("func_00139620");
void func_0028dcc0(void*, void*) asm("func_0028dcc0");
void func_00138c68(void*, s32, s32) asm("func_00138c68");
extern u8 jm_collection_file_requested asm("jm_collection_file_requested");
extern u8 jm_collection_gra_created asm("jm_collection_gra_created");
extern u8* tz_menu_priority asm("tz_menu_priority");
extern u32 jm_collection_layfile asm("jm_collection_layfile");
extern u32 D_003748f0 asm("D_003748f0");
extern u32 D_003748f4 asm("D_003748f4");
extern u32 D_003748f8 asm("D_003748f8");
extern u32 D_003748fc asm("D_003748fc");
extern u32 D_00374900 asm("D_00374900");
extern u32 D_00374904 asm("D_00374904");
static inline u32 rd(const u32* p) { return *p; }
/*TARGET 0029a3e0*/
// rd() reads make loop.c hoist the high halves (life 2), which reload then rematerializes as the
// original's lui t6 before each load. `on` is one variable set to 1 before each of the two flag stores:
// set twice, it is allocated across both blocks and takes t6 (t7 is busy at the second store).
void Tz__JmCollection__CreateGra(u8 flag) asm("Tz__JmCollection__CreateGra");
// rd() reads make loop.c hoist the high halves (life 2), which reload then rematerializes as the
// original's lui t6 before each load. `on` is one variable set to 1 before each of the two flag stores:
// set twice, it is allocated across both blocks and takes t6 (t7 is busy at the second store).
void Tz__JmCollection__CreateGra(u8 flag) {
    Big3e0* b = func_002766d0();
    if (jm_collection_file_requested && !jm_collection_gra_created) {
    s32 i;
    u8* base = tz_menu_priority + 4;
    s32 x = func_0023aa18((u8*)b + 24);
    s32 y = func_0023aa38((u8*)b + 24);
    Obj3e0* o = b->obj;
    for (i = 0; i < 2; i++, o++) {
        u32 k1 = rd(&D_003748f4); u32 k0 = rd(&D_003748f0); if (i != 0) k1 = k0; u32 g = rd(&jiminy_layout); u32 k = k1;
        s32 sh = func_0023c4b8(func_0023f1b0(g), k);
        YI__IMAGE__Init(o, func_0023f988(jm_collection_layfile, i));
        u8 on;
        on = 1;
        o->b400 = on;
        u32 col;
        s32 c2;
        if (flag) {
            u32 c1 = rd(&D_00374900); u32 c0 = rd(&D_003748f8); col = i != 0 ? c0 : c1;
            if (i == 0) c2 = D_00374904; else c2 = D_003748fc;
        } else {
            if (i == 0) col = D_00374904; else col = D_003748fc;
            c2 = -1;
        }
        Spr3e0* s = &b->spr[i];
        Sub3e0* sub = &s->sub;
        dk__Sprite__create(s, base, sh, &b->obj[i], col, 0);
        s->f392 = c2;
        func_00139620(s);
        sub->f184 |= 8;
        on = 1;
        s->b405 = on;
        if (i == 0) {
            func_0028dcc0(b->spr, b);
            func_00138c68(b->spr, x, y);
        } else {
            func_0028dcc0(s, (u8*)b + 816);
        }
    }
    jm_collection_gra_created = 1;
    }
}
}  // namespace n0029a3e0

// 0029a5f0 (was src/anon/batch_w259.cpp)
namespace n0029a5f0 {
s32 Tz__JmAnsem__isEnableAnsemReport(void) asm("Tz__JmAnsem__isEnableAnsemReport");
s32 Tz__JmQuest__isEnable(s32) asm("Tz__JmQuest__isEnable");
s32 Tz__JmMiniGame__isEnable(s32) asm("Tz__JmMiniGame__isEnable");
s32 Tz__JmPuzzle__isEnable(void) asm("Tz__JmPuzzle__isEnable");
s32 Tz__JmBattle__isEnableBattleReport(void) asm("Tz__JmBattle__isEnableBattleReport");
s32 Tz__JmSynthe__isEnable(void) asm("Tz__JmSynthe__isEnable");
// Maps a Journal collection list position to its entry number (0-11), skipping entries not
// unlocked yet (Ansem reports, puzzles, quests, minigames, battle reports, synthesis).
/*TARGET 0029a5f0*/
s32 Tz__JmCollection__Cur2SelNum(s32 idx) asm("Tz__JmCollection__Cur2SelNum");
s32 Tz__JmCollection__Cur2SelNum(s32 idx) {
    s32 tbl[12];
    s32* p = tbl;
    for (s32 i = 0; i < 12; i++) {
        if (i == 0 && !Tz__JmAnsem__isEnableAnsemReport()) continue;
        if (i == 7 && !Tz__JmQuest__isEnable(-1)) continue;
        if (i == 8 && !Tz__JmMiniGame__isEnable(-1)) continue;
        if (i == 5 && !Tz__JmPuzzle__isEnable()) continue;
        if (i == 9 && !Tz__JmBattle__isEnableBattleReport()) continue;
        if (i == 10 && !Tz__JmSynthe__isEnable()) continue;
        *p++ = i;
    }
    return tbl[idx];
}
}  // namespace n0029a5f0

// 0029a718 (was src/anon/tiny_auto80_queue.cpp)
namespace n0029a718 {
u32 func_00289310() asm("_ZN2Tz6Select12isCursorMoveEv");
u32 func_0029a740() asm("_ZN2Tz12JmCollection10DrawUpdateEPNS_6SelectEii");
// Updates the Journal collection page after the cursor moves.
/*TARGET 0029a718*/
void jmcollection_on_cursor_move(void) asm("_Z27jmcollection_on_cursor_movev");
void jmcollection_on_cursor_move(void) {
    if (func_00289310() != 0u) {
        func_0029a740();
    }
}
}  // namespace n0029a718

// 0029a740 (was src/tozawa/jm_collection.cpp)
namespace Tz { // method 0029a740
extern u8 jiminy_list_sel asm("jiminy_list_sel");
extern u8 D_00374928 asm("D_00374928");
u32 func_0028b040(u32) asm("func_0028b040");
u32 Tz__JmCollection__Cur2SelNum(u32) asm("Tz__JmCollection__Cur2SelNum");
u32 func_00276c50(u32, u32) asm("func_00276c50");
/*TARGET 0029a740*/
u32 JmCollection::DrawUpdate(Select*, s32, s32) {
    u32 v = func_0028b040(*(u32*)((u8*)&jiminy_list_sel));
    v = Tz__JmCollection__Cur2SelNum(v);
    v <<= 1;
    v = (u32)((u8*)&D_00374928 + v);
    return func_00276c50(*(u16*)v, 0);
}
}  // Tz

// 0029a780 (was src/anon/batch_wcx.cpp)
namespace n0029a780 {
// 0x00293240: definition moved into src/anon/unit_00292e60.cpp

u32 func_00287bc0(void) asm("func_00287bc0");
void Tz__Jiminy__GetMainFrameLRMode(u32, s32*, s32*) asm("Tz__Jiminy__GetMainFrameLRMode");
s8* func_00276568(void) asm("func_00276568");
s32 Tz__JmCollection__Cur2SelNum(s32) asm("Tz__JmCollection__Cur2SelNum");
// Returns whether Journal collection entry `a` can be selected: the two page tabs depend
// on the main frame mode and count, other entries must be within the 12 shown slots.
/*TARGET 0029a780*/
s32 Tz__JmCollection__SelCheck(s32 a) asm("Tz__JmCollection__SelCheck");
s32 Tz__JmCollection__SelCheck(s32 a)
{
    s32 r = 0;
    u32 o = func_00287bc0();
    if ((u32)(a + 9) < 2) {
        s32 x, y;
        Tz__Jiminy__GetMainFrameLRMode(o, &x, &y);
        s32 v = a == -8 ? y : x;
        s32 c = *func_00276568();
        if (v != 2) r = 1;
        else if ((u32)c < 15) r = 1;
    } else {
        r = (u32)Tz__JmCollection__Cur2SelNum(a) < 12;
    }
    return r;
}
}  // namespace n0029a780

// 0029a820 (was src/anon/batch_w3706_g.cpp)
namespace n0029a820 {
s32 func_00103570(void) asm("func_00103570");
s32 func_001063c0(s32, s32) asm("func_001063c0");
void jm_dic_chara_info_ctor(s32) asm("jm_dic_chara_info_ctor");
void menubase_construct_work(s32, u32) asm("menubase_construct_work");
typedef s32 (*VFn)(u32, s32, s32);
extern s32 jm_dic_work asm("jm_dic_work");
extern s32 jm_dic_chara_info asm("jm_dic_chara_info");
extern s8 jm_dic_setup_flag asm("jm_dic_setup_flag");
extern s16 jm_dic_chara_obj_id asm("jm_dic_chara_obj_id");
extern s32 D_0035f5b8 asm("D_0035f5b8");
extern s32 D_0035f5bc asm("D_0035f5bc");
extern s32 glow_menu_task asm("glow_menu_task");
extern s8 D_0035f5c4 asm("D_0035f5c4");
struct Obj2dHeapV { u8 p0[20]; u32 f_14; };
/*TARGET 0029a820*/
void Tz__JmDic__CreateWork(void) asm("Tz__JmDic__CreateWork");
extern u32 dk_obj2d_heap asm("dk_obj2d_heap");
// Allocates the Journal dictionary work (0x388 bytes) and character info (0x1b3c, constructed),
// gets a 0x14f0 byte menu work block from the 2D object heap allocator, and resets the page
// globals.
void Tz__JmDic__CreateWork(void) {
    jm_dic_work = func_001063c0(0x388, func_00103570());
    // The address of the global is taken before the allocation, so the store after the
    // constructor call is ready as soon as the call returns.
    s32* info = &jm_dic_chara_info;
    s32 p = func_001063c0(0x1b3c, func_00103570());
    jm_dic_chara_info_ctor(p);
    *info = p;
    u32 obj = ((Obj2dHeapV*)dk_obj2d_heap)->f_14;
    s32 q = ((VFn)**(u32**)obj)(obj, 0x14f0, 0);
    menubase_construct_work(q, 1);
    s32 m = -1;
    jm_dic_setup_flag = 0; D_0035f5bc = q; jm_dic_chara_obj_id = m; D_0035f5c4 = m; D_0035f5b8 = 0; glow_menu_task = 0;
}
}  // namespace n0029a820

// 0029a8e0 (was src/anon/batch_w269.cpp)
namespace n0029a8e0 {
typedef void (*KVF269)(u8*);
#define KVCALL269(p, off) ((*(KVF269*)(*(u8**)(p) + (off)))(p))
// 0x002843e8: definition moved into src/anon/unit_00284220.cpp

extern u8* jm_dic_work asm("jm_dic_work");
extern u8* jm_dic_chara_info asm("jm_dic_chara_info");
extern u8 jm_dic_setup_flag asm("jm_dic_setup_flag");
extern s16 jm_dic_chara_obj_id asm("jm_dic_chara_obj_id");
extern u32 D_0035f5b8 asm("D_0035f5b8");
extern u8* D_0035f5bc asm("D_0035f5bc");
extern s8 D_0035f5c4 asm("D_0035f5c4");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
void func_00106420(void*) asm("func_00106420");
void dk__Sprite__dtor(u8*) asm("dk__Sprite__dtor");
void dk__Sprite__dtor_2(u8*) asm("dk__Sprite__dtor_2");
void func_00239870(u8*) asm("func_00239870");
void dk__Obj2D__dtor_base(u8*) asm("dk__Obj2D__dtor_base");
// Leaves the Journal Characters page: destroys its sprites and 2D objects.
/*TARGET 0029a8e0*/
void Tz__JmDic__Exit(void) asm("Tz__JmDic__Exit");
void Tz__JmDic__Exit(void) {
    if (jm_dic_work) {
        func_00106420(jm_dic_work);
        jm_dic_work = 0;
    }
    u8* o = jm_dic_chara_info;
    if (o) {
        u8* p;
        dk__Sprite__dtor(o + 6512);
        p = o + 6104;
        dk__Sprite__dtor(p);
        if (o + 3924 != 0) {
            u8* e1 = o + 3924;
        top1:
            if (e1 == p) goto out1;
            p -= 436;
            KVCALL269(p, 12);
            goto top1;
        }
    out1:
        if (o + 1744 != 0) {
            u8* q = o + 3924;
            u8* e2 = o + 1744;
        top2:
            if (e2 == q) goto out2;
            q -= 436;
            KVCALL269(q, 12);
            goto top2;
        }
    out2:
        dk__Sprite__dtor_2(o + 1308);
        dk__Sprite__dtor_2(o + 872);
        dk__Sprite__dtor_2(o + 436);
        *(u32*)o = (u32)dk_sprite_vtable;
        func_00239870(o + 24);
        dk__Obj2D__dtor_base(o);
        func_00106420(o);
        jm_dic_chara_info = 0;
    }
    if (D_0035f5bc) {
        KVCALL269(D_0035f5bc, 16);
        D_0035f5bc = 0;
    }
    jm_dic_setup_flag = 0;
    jm_dic_chara_obj_id = -1;
    D_0035f5b8 = 0;
    D_0035f5c4 = -1;
}
}  // namespace n0029a8e0
#undef KVCALL269

// 0029aa30 (was src/anon/batch_w55.cpp)
namespace n0029aa30 {
struct NoTail { ~NoTail() {} };
s32 func_00287bc0(void) asm("func_00287bc0");
void jmdic_seq_fade_out(void) asm("jmdic_seq_fade_out");
void jmdic_fade_out_base_win(void) asm("jmdic_fade_out_base_win");
void jmdic_row_fade_out(s32) asm("jmdic_row_fade_out");
// Journal characters page: fades out its sequences and lists when one of its modes is
// active.
/*TARGET 0029aa30*/
void Tz__JmDic__FadeOutAll(void) asm("Tz__JmDic__FadeOutAll");
void Tz__JmDic__FadeOutAll(void) {
    NoTail keep_frame; // forces jal instead of a sibling call
    s32 m = func_00287bc0();
    if ((u32)(m - 14) < 2 || m == 18 || m == 21 || m == 16 || m == 19 || m == 22 || m == 17 || m == 20 || m == 23) {
        jmdic_seq_fade_out();
        jmdic_fade_out_base_win();
        jmdic_row_fade_out(0);
        jmdic_row_fade_out(1);
    }
}
}  // namespace n0029aa30

// 0029aac0 (was src/anon/batch_wcx2.cpp)
namespace n0029aac0 {
// 0x0026d620: definition moved into src/anon/unit_0026c450.cpp

extern u8* D_0035f5bc asm("D_0035f5bc");
s32 func_00287bc0(void) asm("func_00287bc0");
void func_00274ac8(void) asm("func_00274ac8");
void func_0028f7e8(s32) asm("func_0028f7e8");
void jmdic_destroy_objs(void) asm("jmdic_destroy_objs");
u8* func_00287dc0(void) asm("func_00287dc0");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void Tz__MenuObj__DestroyObj(u8*) asm("Tz__MenuObj__DestroyObj");
void func_0029e9d0(void) asm("func_0029e9d0");
// Closes the Journal dictionary screen parts, keeping the ones the next mode `k` still
// needs.
/*TARGET 0029aac0*/
void Tz__JmDic__LeaveAll(s32 k) asm("Tz__JmDic__LeaveAll");
void Tz__JmDic__LeaveAll(s32 k)
{
    s32 v = func_00287bc0();
    if (!((u32)(v - 14) < 2 || v == 18 || v == 21 || v == 16 || v == 19 || v == 22 || v == 17 || v == 20 || v == 23)) return;
    func_00274ac8();
    if (!((u32)(k - 14) < 2 || k == 18 || k == 21 || k == 16 || k == 19 || k == 22)) func_0028f7e8(0);
    if (!((u32)(k - 15) < 2 || k == 18 || k == 21)) func_0028f7e8(1);
    jmdic_destroy_objs();
    u8* o = func_00287dc0();
    if (dk_obj2d_is_registered(o)) Tz__MenuObj__DestroyObj(o);
    if (dk_obj2d_is_registered(D_0035f5bc)) Tz__MenuObj__DestroyObj(D_0035f5bc);
    func_0029e9d0();
}
}  // namespace n0029aac0

// 0029ac00 (was src/anon/batch_w265.cpp)
namespace n0029ac00 {
extern u8* jm_dic_chara_info asm("jm_dic_chara_info");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void func_00139510(void*) asm("func_00139510");
struct W265Sub { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); u8 pad[432]; };
struct W265Big { u8 pad[1744]; W265Sub arr[10]; };
// Releases the Journal character list sprites (title, portrait, frame and list rows) if
// they are registered.
/*TARGET 0029ac00*/
void jmdic_destroy_objs(void) asm("jmdic_destroy_objs");
void jmdic_destroy_objs(void) {
    s32 i;
    s32 off;
    if (jm_dic_chara_info == 0) return;
    if (dk_obj2d_is_registered(jm_dic_chara_info)) func_00139510(jm_dic_chara_info);
    if (dk_obj2d_is_registered(jm_dic_chara_info + 436)) func_00139510(jm_dic_chara_info + 436);
    if (dk_obj2d_is_registered(jm_dic_chara_info + 872)) func_00139510(jm_dic_chara_info + 872);
    if (dk_obj2d_is_registered(jm_dic_chara_info + 6104)) func_00139510(jm_dic_chara_info + 6104);
    if (dk_obj2d_is_registered(jm_dic_chara_info + 6512)) func_00139510(jm_dic_chara_info + 6512);
    off = 0;
    for (i = 4; i >= 0; i--) {
        if (dk_obj2d_is_registered(&((W265Big*)jm_dic_chara_info)->arr[off])) ((W265Big*)jm_dic_chara_info)->arr[off].v5();
        if (dk_obj2d_is_registered(&((W265Big*)jm_dic_chara_info)->arr[off + 5])) ((W265Big*)jm_dic_chara_info)->arr[off].v5();
        off++;
    }
}
}  // namespace n0029ac00

// 0029ad40 (was src/anon/batch_w91.cpp)
namespace n0029ad40 {
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
// 0x00292f18: definition moved into src/anon/unit_00292e60.cpp

// --- 0029ad40
// Returns early as soon as any of the menu's sprites is still alive.
extern u8* jm_dic_chara_info asm("jm_dic_chara_info");
struct NoTail91 { ~NoTail91() {} };
// Tests the Journal character info parts one by one with dk_obj2d_is_registered and stops at the
// first one shown; returns nothing, so the result is unused.
/*TARGET 0029ad40*/
void jm_dic_chara_any_registered(void) asm("jm_dic_chara_any_registered");
void jm_dic_chara_any_registered(void) {
    NoTail91 nt;
    if (dk_obj2d_is_registered(jm_dic_chara_info)) return;
    if (dk_obj2d_is_registered(jm_dic_chara_info + 436)) return;
    if (dk_obj2d_is_registered(jm_dic_chara_info + 872)) return;
    if (dk_obj2d_is_registered(jm_dic_chara_info + 1308)) return;
    for (s32 i = 0; i < 5; i++) {
        if (dk_obj2d_is_registered(jm_dic_chara_info + i * 436 + 1744)) return;
        if (dk_obj2d_is_registered(jm_dic_chara_info + i * 436 + 3924)) return;
    }
    if (dk_obj2d_is_registered(jm_dic_chara_info + 6104)) return;
    dk_obj2d_is_registered(jm_dic_chara_info + 6512);
}
}  // namespace n0029ad40

// 0029ae30 (was src/anon/tiny.cpp)
namespace n0029ae30 {
extern u32 jm_dic_setup_flag asm("jm_dic_setup_flag");
/*TARGET 0029ae30*/
// 0x00293bb0: definition moved into src/anon/unit_00292e60.cpp

void jmdic_set_setup_flag(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z20jmdic_set_setup_flagjjjj");
// 0x00293bb0: definition moved into src/anon/unit_00292e60.cpp

void jmdic_set_setup_flag(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    u32 v = (u32)((s32)1);
    *(u8*)&jm_dic_setup_flag = (u8)v;
}
}  // namespace n0029ae30

// .rodata 0x3748f0-0x374940: this file's const tables, read by other code as extern D_
namespace r003748f0 {
extern const u32 R_003748f0[1] asm("D_003748f0") __attribute__((aligned(4))) = { 0x3 };
extern const u32 R_003748f4[1] asm("D_003748f4") __attribute__((aligned(4))) = { 0x4 };
extern const u32 R_003748f8[1] asm("D_003748f8") __attribute__((aligned(4))) = { 0x1 };
extern const u32 R_003748fc[1] asm("D_003748fc") __attribute__((aligned(4))) = { 0x2 };
extern const u32 R_00374900[1] asm("D_00374900") __attribute__((aligned(4))) = { 0x1 };
extern const u32 R_00374904[1] asm("D_00374904") __attribute__((aligned(4))) = { 0x2 };
extern const u32 R_00374908[1] asm("D_00374908") __attribute__((aligned(4))) = { 0x9d };
extern const u32 R_0037490c[1] asm("D_0037490c") __attribute__((aligned(4))) = { 0x9e };
extern const u32 R_00374910[6] asm("D_00374910") __attribute__((aligned(4))) = { 0x367a3679, 0x367c367b, 0x4f4748da, 0x48dc48db, 0x48de48dd, 0x48e048df };
extern const u32 R_00374928[6] asm("D_00374928") __attribute__((aligned(4))) = { 0x48e248e1, 0x48e448e3, 0x4f6b48e5, 0x48e748e6, 0x48e948e8, 0x48eb48ea };
}  // namespace r003748f0

// 0029ae40 (was src/anon/batch_wcx2.cpp)
namespace n0029ae40 {
// 0x002826f8: definition moved into src/anon/unit_00282620.cpp

// --------------------
extern s32 D_0035f200_x9084 asm("jiminy_list_sel");
extern u8 D_00374ad8[] asm("D_00374ad8");
extern s8 D_0035f5c4 asm("D_0035f5c4");
void select_clear_items(s32) asm("select_clear_items");
s32 func_00287bc0() asm("func_00287bc0");
void Tz__SelHist__SetSeqList2(void*) asm("Tz__SelHist__SetSeqList2");
void jmdic_set_setup_flag() asm("jmdic_set_setup_flag");
void Tz__JmDic__SetupWorldSel() asm("Tz__JmDic__SetupWorldSel");
void jmdic_set_image_index(s32) asm("jmdic_set_image_index");
void func_002765e8(s32, s32, s32) asm("func_002765e8");
void Tz__JmDic__SetupCharaSel() asm("Tz__JmDic__SetupCharaSel");
void jmdic_setup_chara_info_page() asm("jmdic_setup_chara_info_page");
// Jiminy's Journal characters section setup for the current mode: world select,
// character list (with the image set for some modes) or character info page.
/*TARGET 0029ae40*/
void Tz__JmDic__Setup() asm("Tz__JmDic__Setup");
void Tz__JmDic__Setup() {
    select_clear_items(D_0035f200_x9084);
    s32 n = func_00287bc0();
    Tz__SelHist__SetSeqList2(D_00374ad8);
    jmdic_set_setup_flag();
    switch (n) {
    case 14:
        Tz__JmDic__SetupWorldSel();
        break;
    case 15: case 18: case 21:
        if (n == 18) jmdic_set_image_index(17);
        else if (n == 21) jmdic_set_image_index(18);
        func_002765e8(15, 0, 0);
        Tz__JmDic__SetupCharaSel();
        break;
    case 16: case 19: case 22:
        D_0035f5c4 = -1;
        jmdic_setup_chara_info_page();
        break;
    }
}
}  // namespace n0029ae40

