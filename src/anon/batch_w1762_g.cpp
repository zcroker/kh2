#include "../common/types.h"

// C++ linkage: the build binds these to their absolute addresses.
void dk__Clock__iupdatePlayTime(void);
void func_003058d0(s32);

extern "C" {
void func_0014ca48(void);
void func_0014d4e8(void);
extern volatile s32 D_00349e04;
extern volatile s32 D_00349e08;

s32 dk__Vsync__vSyncCallback(void);  // 0x0014cf18: definition moved into src/anon/unit_0014c7f0.cpp
}
