#include "../common/types.h"
extern "C" {
void Tz__MenuCommon__SetOneInter();
s32 func_002888c8();
s32 func_002535d0(s32);
void Tz__MenuSound__SetPause(s32);
s32 func_0028cbf8();
s16 func_0028d0c8(s32);
void Tz__MenuBase__Init(s32, s32, s32);
s32 func_00103570();
void Tz__MenuCursor__Init(s32, s32);
void Tz__CampMenu__InitPriority();
void Tz__MenuSound__SetCommonSE(s32);
struct W1595Fns { void (*f0)(); void (*f4)(); };
W1595Fns* func_00253330(s32);
extern s32 D_0035f3d4;
union W1595U { s32 i; u8 c; };
extern W1595U D_0035f3d4u asm("D_0035f3d4");
extern volatile s32 D_0035f3d4v asm("D_0035f3d4");
struct W1595Pair { s16 a, b; };
extern W1595Pair D_01dae6a8;

void Tz__CampMenu__Init(s32 id);  // 0x00252fe8: definition moved into src/anon/unit_00252fe8.cpp
}
