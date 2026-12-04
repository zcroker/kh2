#include "../common/types.h"
extern "C" {
struct Ob1a8778 {
    u8 pad0[320];
    u8 sub[2548 - 320];
    u8 flag;
    u8 pad1[3];
    s32 p;
};
extern char D_0036d610[];
void YS__MOTION__start_2(void*, s32, f32, f32);
void YS__MOTION__capture(void*, Ob1a8778*, s32, f32);
void func_0017f5e0(void*, s32, s32, f32, f32);
void wt_1c0d38(Ob1a8778*, Ob1a8778*, u32, u32) asm("_Z15YS__OBJ__attachjjjj");
void wt_1987a8(Ob1a8778*, char*, Ob1a8778*) asm("_Z24YS__STDOBJ__start_camerajjjj");
s32 YS__TREASURE__TABLE__Get(s32, s32, s32);
void func_001a8418(s32);
void func_001a8678(Ob1a8778*);
void YS__TREASURE__ShowInfo(void);
void YS__TREASURE_BOX__open(Ob1a8778* a, Ob1a8778* b);  // 0x001a8778: definition moved into src/anon/unit_001a8618.cpp
}
