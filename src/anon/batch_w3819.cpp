#include "../common/types.h"
extern "C" {
u8* func_00257770(void);
s32 func_00139d78(void*);
void func_0028d8c0(void*, s32, s32, s32, s32, s32, s32, s32);
void func_0028d980(void*, s32, s32, s32, s32, s32, s32, s32, s32);
void Tz__ItemPicDraw__SetData(s32, s32, s32, s32, s32, s32, s32);
void store_global_and_clear_flag(void*);
void func_0025f7d8(void);
s32 func_00257070(s32);
s32 func_00257130(void);
s32 func_00281f30(s32);
void func_00139620(void*);
void func_001395f8(void*);
void func_0028dcc0(void*, void*);
s32 func_00257140(s32);
s32 func_0023aa18(void*);
s32 func_0023aa38(void*);
s32 func_0023aa78(void*);
void func_00138c68(void*, s32, s32);
s32 func_002570a0(s32);
s32 func_002635d8(s32);
s32 func_0028acc8(void*);
void Tz__Select__SetItem(void*, s32, s32, s32, s32, s32, s16*, s16*);
u8* func_002891b8(void*, s32);
s32 func_00263660(s32);
s32 func_002637e8(s32);
u32 func_00192048(u16);
void Tz__Select__SetCurrent(void*, s32, s32, s32, s32);
u16* Tz__CmItem__isSoraOnly(s32);
void func_00291068(void*, s32, u16, void*, s32, s32);
void Tz__CmItem__UpdateHelpMess(void);
s32 func_00281c30(void);
void func_00281cf0(u16);
void func_00287cc0(s32);
extern s32 D_0035f3d4;
/* The asm label only changes the symbol text gcse hashes: with it the three
   high-part pseudos get the original stack slot order (sp+32/36/40). */
extern s32 D_0035ef68 asm("D_0035ef68");
extern s32 D_0035ef64;
extern s32 D_0035f03c;
extern void* D_0035f01c;
extern void* D_0035f018;
extern u16 D_00373298[];

/* Sets up the menu objects for the current level, then one or two entries
   (436-byte objects at base+24304) in a loop. */
void Tz__CmItem__SetupItemUse(void);  // 0x00260808: definition moved into src/anon/unit_0025f6b8.cpp
}
