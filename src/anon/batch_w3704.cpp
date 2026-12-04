// Partial asm in YS__STDOBJ__STDOBJ_base: three small asm statements only fix sched2 order of the member re-init.
#include "../common/types.h"
extern "C" {
void func_00169398(void*, u32, void*, s32, s32, f32);
void* bar_find_nth(s32, s32, s32);
s32 obj_get_payload(s32);
void func_0017ebe8(void*, s32);
void func_00195858(void*, u32);
void YS__OBJOCC__init(void*, s32, u32);
void YS__SINGLETON_SE__SINGLETON_SE(void*);
void ryj__PAX__init(void*, s32);
extern u8 D_003503e0[];
extern u8 D_00350e48[];

// 001980d0: moved to src/anon/unit_00197fe0.cpp
}
