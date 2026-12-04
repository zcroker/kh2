#include "../common/types.h"
extern "C" {
struct P191e40 { u8 pad[0x160]; u32 flags; u8 pad2[0xb50 - 0x164]; s32 state; };
extern P191e40* D_0034e948;
extern u8 D_00351ec0[];
s32 func_00191ab8();
s32 c191e40_001c8db8(void*, s32) asm("_Z18YS__MUTEX__is_lockjjjj");
s32 c191e40_CanOpenCampMenu() asm("_ZN2YS8PROGRESS15CanOpenCampMenuEv");
s32 c191e40_0019ba60(P191e40*) asm("_Z17YS__OBJ__is_existjjjj");
s32 YS__MAGIC__IsFriendCasting();
// 00191e40: moved to src/yasui/libys/status.cpp
}
