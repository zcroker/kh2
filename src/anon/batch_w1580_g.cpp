#include "../common/types.h"

extern "C" {

extern s32 D_0035f010;
void func_00138c10(u8*, s32);
s32 func_00139d78(void*);
s32 func_00192048(s32);
void func_00192e50(s32, s32, s32, s32, s32);
s32 func_00103550(void);
s32 func_00103b38(void);
void Tz__CampMenu__Start(s32, s32);
s32 func_002570a0(s32);
s32 func_00257130(void);
s32 func_00257140(s32);
void Tz__CmTop__SetupWarningConfirm(s32);
void Tz__CmTop__SetupWarningWin_2(s32, s32);
u8* func_00257770(void);
u16 Tz__CmComm__GetItemIconMsgId(u8);
u8* Tz__CmItem__isSoraOnly(s32);
void Tz__CmItem__GetItemInfo(s32);
void set_pair_globals(void);
s32 func_00281198(s32, s32);
s32 func_00281f18(s32);
s32 func_00281f30(s32);
void func_00282240(s32, s32, s32);
void Tz__ItemInfo__MakeMsgTbl(s32, s32, s32);
void func_00287cc0(s32);
extern u8 D_00372ea0[];
void func_00234570(s32, s32);
s32 func_002408d0(s32);
s32 func_00240ba0(void);
void Tz__MCard__SetSizeFullInfo(void);
s32 Tz__MCard__isEnableData(void);
s32 func_00241a48(void);
s16* func_00241f10(void);
s32 func_00287bc0(void);
void func_00287bd0(s32, s32);
void func_00287c00(s32);
void func_00287c30(void);
s32 func_00287cd0(void);
void func_00287d20(s32);
void Tz__CmSLBase__SetupWarningConfirm(s32);
void func_002b4ee0(void);
s32 Tz__CmSLBase__isExistWarningWin(void);
void Tz__CmSLBase__SetWarningMess(s32, s32);
void Tz__CmSLBase__SetupList(void*, s32);
struct VObj { void (**vt)(VObj*); };
extern void* D_0035ee58;
extern void* D_0035ee5c;
extern void* D_0035ee60;
extern VObj* D_0035ee64;
extern VObj* D_0035ee68;
void func_0023f070(void*, s32, s32);
s32 func_0023f0c0(void*);
void func_002519b0(void);
void func_00251d80(void*, s32, s32);
s32 to_28dbf8_entry8_b(s32);
void func_00251fe0(void);
void cana_clear_select_items(void);
s32 func_00252110(s32);
s32 func_00287c50(void);
s32 func_00287db0(void);
void global_zero_4dwords(void);
s32 func_002891d0(void*);
s32 func_002891e8(void*);
void func_0028aa40(void*);
s32 func_0028acb8(void*);
s32 func_0028acc8(void*);
void Tz__MenuCursor__Create(s32, s32, s32, void*, s32, s32);
void record408_alloc_init(s32);
void func_0028ce38(void);
void Tz__MenuCursor__SetType(s32, s32);
void Tz__MenuCursor__SetParent(s32, s32);
void func_0028cf98(s32, s32);
s32 Tz__MenuCursor__isExist(s32);
struct W1580Word4 { u8 b[4]; };
extern void* D_0035f03c;
extern void* D_0035f048;
extern W1580Word4 D_0035f060;
void MENU__pauseExit(void);
void dk__Field2DD__restartCommand(void);
s32 dk__Field2DD__isReadConfigCommand(void);
s32 func_001688b8(void);
W1580Word4* func_001a8bd0(s32);
void Tz__CmTop__LeaveAll(void);
void func_00256aa0(void);
void func_00256f18(void);
void Tz__MenuBase__SaveMode(void);
void* func_00287dc0(void);
s32 Tz__MenuBase__isPressAnyKey(void);
void func_00290420(void*);
s32 func_00290580(void*);
s32 Tz__ChgWeapon__isExist(void);
void Tz__ChgWeapon__ResetPause(void);
s32 Tz__ChgWeapon__isPause(void);
s32 func_002938e0(void);
s32 func_002938f0(void);
s32 Tz__ChgMember__ChkChangeMember(void);
s32 func_00293b70(void);
void Tz__CmTop__CtrlTop(void); void Tz__CmItem__CtrlTop(void); void Tz__CmEquip__SetupEquip(void); void func_002691f8(void);
void Tz__CmEquip__CtrlAbilityWarning(void); void Tz__CmEquip__CtrlEquip(void); void Tz__CmItem__CtrlStock(void); void Tz__CmItem__CtrlItemUse(void);
void Tz__CmItem__CtrlItemUseParty(void); void Tz__CmItem__CtrlItemUseWarning(void); void Tz__CmItem__CtrlItemDumpConfirm(void); void Tz__CmAbility__CtrlSel(void);
void Tz__CmAbility__CtrlTop(void); void Tz__CmAbility__CtrlAbility(void); void Tz__CmParty__Ctrl(void); void Tz__CmParty__CtrlInfo(void);
void Tz__CmParty__Ctrl2ndSel(void); void Tz__CmStat__CtrlTop(void); void Tz__CmStat__CtrlHelp(void); void Tz__CmCustom__CtrlTop(void);
void Tz__CmCustom__CtrlCustomList(void); void Tz__CmCustom__CtrlAutoConfirm(void); void Tz__CmCustom__CtrlCustom(void); void Tz__CmConfig__Ctrl(void);
void Tz__CmTutorial__Ctrl(void);

void Tz__CampMenu__StartHelpGra(void);  // 0x002534e0: definition moved into src/anon/unit_002530c8.cpp

void func_002615b0(void);  // 0x002615b0: definition moved into src/anon/unit_0025f6b8.cpp

void func_00261820(void);  // 0x00261820: definition moved into src/anon/unit_0025f6b8.cpp

void Tz__CmItem__GetEquipList(s32 a);  // 0x00261ce8: definition moved into src/anon/unit_0025f6b8.cpp

void Tz__CmItem__UpdateStockList(void);  // 0x00261fb8: definition moved into src/anon/unit_0025f6b8.cpp

void Tz__CmSave__CtrlChkFreeSize(void);  // 0x0025b5e0: definition moved into src/anon/unit_002588e8.cpp

void Tz__CANA__Draw(void);  // 0x00251a70: definition moved into src/anon/unit_00250fb8.cpp

s32 Tz__CmTop__Control(void);  // 0x00255588: definition moved into src/anon/unit_00254020.cpp

}
