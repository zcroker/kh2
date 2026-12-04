#include "../common/types.h"

/* Built with -fmove-all-movables (_mam). */
extern "C" {
u8* func_00257770(void);
s32 func_00287bc0(void);
s32 func_002570a0(s32);
s32 Tz__CmCustom__CurPos2CustomType(s32);
void func_00282240(s32, s32, s32);
void Tz__ItemInfo__AddKnowItemInfo(s32);
void Tz__ItemInfo__MakeEmptyMsg(s32, s32);
void Tz__ItemInfo__SortItemInfo(s32);
s32 func_00281f18(s32);
void Tz__ItemInfo__MakeCommandMsg(s32, s32, s32);
void Tz__SelHist__Create(s32, s32, s32);
void func_0028d8c0(u8*, s32, s32, s32, s32, s32, s32, s32);
void func_0028d980(u8*, s32, s32, s32, s32, s32, s32, s32, s32);
void func_00139620(u8*);
void func_001395f8(u8*);
void func_0028dcc0(u8*, u8*);
s32 Tz__CmTop__GetItemFontColor(s32, s32, s32);
s32 func_00257140(s32);
void Tz__Select__SetItem(s32, s32, s32, s32, s32, s32, u16*, u16*);
u8* func_002891b8(s32, s32);
s32 func_0023aa78(u8*);
void Tz__Select__SetExOffset(s32, s32, s32, s32);
void Tz__CmCustom__DrawItemAILv(void);
u8* func_0023f1b0(s32);
s32 func_0023c4b8(u8*, s32);
s32 func_00236ca8(s32, s32);
s32 func_002570f0(void);
void Tz__ScrollBar__Create(s32, s32, s32, s32, s32, s32, s32, u8*, s32);
void Tz__Select__SetPageMode(s32, s32);
void set_field28_half(s32, s32);
void Tz__Select__SetSelectMax(s32, s32);
void Tz__CmCustom__SetIndiCustomDefaultPos(void);
s32 func_00283ab8(s32);
s32 func_0028af88(s32);
void func_0028af18(s32, s32);
void Tz__CmTop__CreatePadHelp(s32, s32, s32);
void func_00287cc0(s32);
void Tz__CmCustom__UpdateIndiCustomList(void);
extern u8 D_0035f128;
extern u16 D_00373a60[];
extern u16 D_01e21ec0[2][4];
extern s16 D_00373a30[][3];
extern s16 D_00373a50[];
extern u8* D_0035f12c;
extern s32 D_0035f014;
extern s32 D_0035f3d4;
extern s32 D_0035ef68;
extern s32 D_0035ef64;
extern s32 D_0035f03c;
extern s32 D_0035f01c;
extern s32 D_0035f04c;


/* Sets up the level menu: header objects, then up to 8 entries (436-byte
   objects at base+24740), then the list control. */
void Tz__CmCustom__SetupCustom(void);  // 0x002700f0: definition moved into src/anon/unit_0026f0a0.cpp
}
