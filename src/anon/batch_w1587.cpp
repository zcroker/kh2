#include "../common/types.h"
extern "C" {
extern u8 D_0035f4f0;
extern u32 D_0035f230;
extern u32 D_0035f4ec;
extern s32 D_0035ece0;
extern u32 D_0035f234;
void Tz__CmAbility__Init(void);
u32 Tz__ChgWeapon__Set(u32 a0, u32 a1, u32 a2, u32 a3);
u32 func_00243190(s32);
void func_00243020(u32 a0);
void Tz__JmAlbum__UpdateNewMark(void);
u8* func_0014aba8(void);
void func_0014aa58(void*, s32, s32);
void func_00287cc0(s32);
u32 func_00103570(void);
u8* func_001063f0(u32, u32);

void Tz__ChgWeapon__SetPause(void);  // 0x002936d8: definition moved into src/anon/unit_00292e60.cpp

void func_00276fe8(void);  // 0x00276fe8: definition moved into src/anon/unit_002748a0.cpp

void Tz__ChgWeapon__SetOrg(u32 a0, u32 a1, u32 a2);  // 0x00293500: definition moved into src/anon/unit_00292e60.cpp

void Tz_SubMenu_Start(s32 a) asm("_ZN2Tz7SubMenu5StartEi");
void Tz_SubMenu_Start(s32 a);  // 0x002430b0: definition moved into src/anon/unit_00242478.cpp

void Tz__JmAlbum__DrawUpdate(u32 a0, s32 a1);  // 0x00298e20: definition moved into src/anon/unit_002982f0.cpp

void func_0025ee58(void);  // 0x0025ee58: definition moved into src/anon/unit_0025da20.cpp

void Tz__CmConfig__Init(void);  // 0x0027c4d8: definition moved into src/anon/unit_0027a6d8.cpp

struct W1587_S { u32 a; u8* b; };
void Tz__McSys__randomize_buffer(void*);
u8* func_001063f0_n(u32) asm("func_001063f0");
void Tz__McSys__McSys(W1587_S* p, u32 a1);  // 0x00241fd0: definition moved into src/anon/unit_00241fd0.cpp
}
