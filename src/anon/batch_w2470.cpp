#include "../common/types.h"
extern "C" {
u8* func_00257770(void);
void Tz__MenuCursor__SetPri(s32, s32);
s32 Tz__SelHist__isExist(s32);
void Tz__SelHist__Create(s32, s32, s32);
void func_0028d8c0(u8*, s32, s32, s32, s32, s32, s32, s32);
void Tz__Select__SetItem(s32, s32, s32, s32, s32, s32, u16*, u16*);
u8* func_002891b8(s32, s32);
void func_00138c10(u8*, s32);
s32 func_0023aa78(u8*);
void Tz__Select__SetExOffset(s32, s32, s32, s32);
void func_00139620(u8*);
void func_001395f8(u8*);
void func_0028dcc0(u8*, u8*);
s32 func_00257140(s32);
void func_0028d980(u8*, s32, s32, s32, s32, s32, s32, s32, s32);
void func_00138c68(u8*, s32, s32);
u8* func_0023f1b0(s32);
s32 func_0023c4b8(u8*, s32);
s32 func_00236ca8(s32, s32);
s32 func_00257130(void);
s32 func_00281f18(s32);
s32 func_002570f0(void);
void Tz__ScrollBar__Create(s32, s32, s32, s32, s32, s32, s32, u8*, s32);
void Tz__ItemPicDraw__SetData(s32, s32, s32, s32, s32, s32, s32);
void store_global_and_clear_flag(u8*);
void func_002677d8(void);
s32 func_00257070(s32);
s32 func_00281198(s32, s32);
void func_00282240(s32, s32, s32);
void Tz__ItemInfo__MakeMsgTbl(s32, s32, s32);
void Tz__Select__SetSelectMax(s32, s32);
void Tz__Select__SetCurrent(s32, s32, s32, s32, s32);
s32 func_00257088(s32);
void Tz__Select__SetSelectTop(s32, s32);
s32 func_0028b040(s32);
s32 func_00269508(s32);
s32 func_0028af88(s32);
s32 Tz__CmTop__isEnableSelector(s32);
void func_0028af18(s32, s32);
void Tz__Select__SetPageMode(s32, s32);
void set_field28_half(s32, s32);
void Tz__CmEquip__UpdateTopList(void);
s32 func_00283ab8(s32);
void Tz__CmTop__CreatePadHelp(s32, s32, s32);
void func_00287cc0(s32);
extern s32 D_0035ef6c;
extern s32 D_0035ef68;
extern s32 D_0035ef64;
extern s32 D_0035f03c;
extern s32 D_0035f01c;
extern s32 D_0035f04c;
extern s32 D_0035f3d4;
extern s32 D_0035f010;

/* 436-byte menu object (fields at +24, +392, +432). */
struct Obj { u8 b[436]; };
#define OBJ(base, i) ((u8*)&((Obj*)(base))[i])
/* Menu screen setup: base object, 9 items with their cursors, 9 icons, footer. */
void Tz__CmEquip__SetupTop(void);  // 0x002678a8: definition moved into src/anon/unit_00265580.cpp
}
