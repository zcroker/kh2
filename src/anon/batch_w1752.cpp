#include "../common/types.h"

extern "C" {
void dk__Motion__calc(void*);
void dk__Motion__addTime(void*, f32);
void kn__ModelObj__playAnimation(f32, u32);
extern f32 D_00349e10;

// 00160430: moved to src/harata/libdk/bgobj.cpp

struct W1752Tbl { u8 pad[0xa00]; s32 arr[128]; };
extern W1752Tbl D_01c60d50;
extern s32 D_01c61950;
extern u8 D_01c60d10[];
void w1752_wt_001cd660(void*) asm("_Z25YS__PRIORITYTARGET__clearjjjj");

void YS__TARGET__Init(void);  // 0x001900d0: definition moved into src/anon/unit_001900d0.cpp
}
