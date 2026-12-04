#include "../common/types.h"

struct O161030 {
    u8 pad[0x80];
    O161030* next;
    u8 pad2[0x1b0 - 0x84];
    s32 f1b0;
};

extern "C" {
void dk__JumpEffect__outInit(void);
void* c8006_getFieldMode(void) asm("_Z12getFieldModev");
void* c8006_create_task(void*, int, int, void*) asm("_ZN12TASK_MANAGER11create_taskEiiPFvP4TASKE");
void TASK_MANAGER__create_thread(s32, s32, s32, void (*)(), s32);
void c8006_clear(void) asm("_ZN2dk20clearDrawFrameEnableEv");
s32 c8006_getAllFade(void) asm("_ZN2dk10getAllFadeEv");
s32 c8006_getImd(int) asm("_ZN2dk8Field2DD6getImdEi");
s32 c8006_getSqd(int) asm("_ZN2dk8Field2DD6getSqdEi");
void c8006_239bf8(void*, u32) asm("_Z23YI__SEQUENCE__SetNumberjjjj");
void func_0015d4e8(void);
void dk__KeyHoleJumpEffect__jumpEffectIn_task(void);
void func_0014aa80(s32, s32, s32);
void YI__IMAGE__Init(void*, s32);
/* Declared as returning s32: this gives the original a2, a0, a1 argument move order. */
s32 YI__SEQUENCE__Init(void*, s32, void*);
extern u8 D_0034af40[];
extern u8 D_0034b0e0[];
extern O161030* D_004f3b38;

// 0015d540: moved to src/anon/unit_0015d440.cpp

// 0015d690: moved to src/anon/unit_0015d440.cpp

static inline O161030* next_161030(O161030* p) {
    if (p == 0) return D_004f3b38;
    return p->next;
}

// 00161030: moved to src/harata/libdk/bgobj.cpp
}
