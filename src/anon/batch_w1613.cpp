#include "../common/types.h"
extern "C" {

void Tz__CmTop__UpdateHelpMess(void);
void func_00263340(s32, s32, s32);
void Tz__CmStat__DrawUpdate(s32, s32, s32);
s32 func_00267270(void);
void Tz__CmEquip__DrawUpdate(s32, s32, s32);
void Tz__CmCustom__DrawUpdate(s32, s32, s32);
void Tz__CmAbility__DrawUpdate(s32, s32, s32);
void func_0027d598(s32, s32, s32);
s32 func_00287cd0(void);
void Tz__Select__SetSeqNum(s32, s32, s32, s32, s32, s32, s32);
void func_002890e0(s32, s32, s32, s32, s32);
void* func_002891d0(s32);
s32 func_002891e8(s32);
s32 func_00289310(s32);
s32 func_00289358(s32);
void Tz__MenuCursor__SetParent(s32, void*);
s32 Tz__MenuCursor__isExist(s32);
void Tz__LightCur__setParent(s32, void*);
s32 func_0028d6e8(s32);
extern s32 D_0035f050;

void Tz__CmTop__DrawSelector(s32 a0, s32 a1, s32 a2);  // 0x002566f0: definition moved into src/anon/unit_00254020.cpp


s32 func_00242848(s32);
void Tz__Jiminy__LoadData(s32);
void Tz__Jiminy__SetLoopMainFrame(void);
void Tz__Jiminy__SetParentSeqNum(s32, s32);
s32 func_00276358(void);
s32 func_00276368(void);
s32 state_is_150(void);
void func_002765e8(s32, s32, s32);
void func_002766b0(s32);
s32 func_00276888(void);
void Tz__Jiminy__FadeOutHelp(void);
s32 func_00287bc0(void);
void func_00287c00(s32);
void func_00287c30(void);
void func_00287c90(s32);
void func_00287cc0(s32);
void func_00287da0(void);
s32 Tz__MenuBase__PadSE(s32, s32, s32, s32, s32);
void func_00287f90(s32);
void global_zero_4dwords(void);
s32 func_00288040(void);
s32 func_00289380(s32);
s32 func_0028acc8(s32);
void func_0028af18(s32, s32);
s32 func_0028b038(s32);
void Tz__SelHist__FadeOut(s32);
void func_002925c0(void);
s32 func_00292630(void);
void Tz__UnitLoad__Init(s32);
void Tz__UnitLoad__Exit(void);
void func_00292870(void);
void Tz__JmCollection__Setup(void);
void Tz__JmTreasure__SetupPieceInfo(void);
void Tz__JmPuzzle__FadeOutAll(void);
void func_002aecf0(s32);
void Tz__JmPuzzle__SetupSel(void);
void Tz__JmPuzzle__SetupTutorial(void);
void Tz__JmPuzzle__SelCheck(void);
extern s32 D_0035f200;
struct S374cb0 { s16 a; s16 b; };
extern S374cb0 D_00374cb0[];

void Tz__JmPuzzle__CtrlTop(void);  // 0x002af0a0: definition moved into src/anon/unit_002aeba0.cpp

s32 func_00233e60(void);
s32 YI__MCARD__Sync(s32);
s32 func_002348a8(s32, s32);
void func_00234570(s32, s32);
s32 func_00240ba0(void);
void func_00240be0(void);
void func_0025dba8(void);
void func_00287bd0(s32, s32);
s32 func_00287c10(void);
void func_00287d20(s32);
s32 func_0028abe0(s32);
s32 func_0028ae28(s32, s32);
void func_0028f7e8(s32);
void func_002b4ee0(void);
void Tz__CmSLBase__LeaveWarningWin(void);
s32 Tz__CmSLBase__isExistWarningWin(void);
s32 Tz__CmSLBase__isWarningWinWait(void);
void Tz__CmSLBase__ResetWarningWinWait(void);
void Tz__CmSLBase__SetWarningMess(s32, s32);
void Tz__CmSLBase__SetupList(void*, s32);
void func_002b5558(void);
bool func_002b55e0(void);
void func_002b5af0(void);
extern u8 D_0035f0b3;
extern s32 D_0035f650;
extern u8 D_00373110[];

void Tz__CmLoad__CtrlErrorConfirm(void);  // 0x0025dfb0: definition moved into src/anon/unit_0025da20.cpp


u8* func_002766d0(void);
s32 func_0028afa8(s32);
void Tz__Select__SetSelectMax(s32, s32);
u8* func_002891b8(s32, s32);
s32 func_00192048(u16);
void func_00138c10(u8*, s32);
s8* func_00276568(void);
s32 Tz__JmDiagram__GetNewInfo(s32, s32);
s32 Tz__JmComplete__isDiagramComp(s32, s32);
s32 Tz__JmNewInfo__isStoryNew(s32, s32);
s32 Tz__JmNewInfo__isStoryHist(s32, s32);
s32 Tz__JmComplete__isStoryComp(s32);
s32 Tz__JmNewInfo__isAlbumNew(s32, s32);
s32 Tz__JmNewInfo__isAlbumHist(s32, s32);
s32 Tz__JmComplete__isAlbumComp(s32);
s32 Tz__JmTreasure__isNoneTreasureWorld(s32);
s32 Tz__JmNewInfo__isTreasureNew(s32);
s32 Tz__JmNewInfo__isTreasureHist(s32);
s32 Tz__JmComplete__isTreasureComp(s32);
s32 Tz__JmPuzzle__isEnable(void);
s32 func_00276c18(void);
s32 Tz__JmNewInfo__isPuzzleInfoNew(s32);
s32 Tz__JmNewInfo__isPuzzleInfoHist(s32);
s32 func_002ae890(s32);
s32 Tz__JmNewInfo__isNaviNew(s32);
s32 Tz__JmNewInfo__isNaviHist(s32);
s32 Tz__JmComplete__isNaviComp(s32);
s32 Tz__JmQuest__isEnable(s32);
s32 Tz__JmNewInfo__isWorldQuestNew(s32);
s32 Tz__JmNewInfo__isWorldQuestHist(s32);
s32 Tz__JmComplete__isQuestComp(s32);
s32 Tz__JmMiniGame__isEnable(s32);
s32 Tz__JmNewInfo__isWorldMiniGameNew(s32);
s32 Tz__JmNewInfo__isWorldMiniGameHist(s32);
s32 Tz__JmComplete__isMiniGameComp(s32);
extern s32 D_00374750;
extern s32 D_00374754;
extern u16 D_00374758[];

void Tz__JmReport__SetupSelMess(void);  // 0x00295d28: definition moved into src/anon/unit_00295d28.cpp

}
