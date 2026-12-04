#include "../common/types.h"
extern "C" {
s32 func_00289310(void);
void Tz__JmMiniGame__UpdateNewMark(void);
void Tz__JmMiniGame__UpdateList(void);
void Tz__JmQuest__UpdateNewMark(void);
void Tz__JmQuest__UpdateList(void);
void func_00106420(void*);
void* func_00103570(void);
void* func_001063c0(u32, void*);
void func_002fde18(void*, s32, u32);
u32 func_002b64c8(void);
void func_00253b30(char*, u32);
void func_00170518(char*, s32, s32);
u32 func_002b6c04(u32);
extern void* D_0035f5d0;
extern void* D_0035f0e4;
extern u8 D_0035f0e8;
extern s32 D_003616e0;
extern u32 D_01e2a400[];
extern s8 D_003743c0[];

void Tz__JmMiniGame__DrawUpdate(void);  // 0x002a82f8: definition moved into src/anon/unit_002a7308.cpp

void Tz__JmQuest__DrawUpdate(void);  // 0x002a9570: definition moved into src/anon/unit_002a92a0.cpp

void Tz__JmAnsem__Exit(void);  // 0x0029edf8: definition moved into src/anon/unit_0029d008.cpp

void Tz__JmAnsem__Init(void);  // 0x0029edb8: definition moved into src/anon/unit_0029d008.cpp

void Tz__CmStat__Init(void);  // 0x00264388: definition moved into src/anon/unit_002640a8.cpp

s32 func_00285d18(s32 x);  // 0x00285d18: definition moved into src/anon/unit_002853b8.cpp

u32 ResetVoiceState() asm("_ZN2Tz9MenuSound15ResetVoiceStateEv");
u32 ResetVoiceState();  // 0x002ba9c0: definition moved into src/anon/unit_002b9ab8.cpp
}
