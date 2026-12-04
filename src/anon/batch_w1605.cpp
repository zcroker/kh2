#include "../common/types.h"
struct F11c { u8 pad[24]; void (*fn)(s32, s32); };
extern "C" {
s32 func_00289380(u32);
void func_002892f8(u32);
s32 func_00289310(u32);
s32 Tz__MenuBase__PadSE(s32, s32, s32, s32, s32);
void func_00258af0(s32);
void YS__MISSION__Quit(s32);
void func_00242790(void);
s32 func_001bba88(void);
void func_0026e840(void);
void func_00225e28(void);
void dk__BGSE__terminate(void);
void func_002427c0(void);
void YS__EVENT__SetSkipFlag(void);
void func_00287da0(void);
void func_00242660(s32);
extern u32 D_0035f10c;
extern s16* D_0035f114;
extern F11c* D_0035f11c;
extern s8 D_0035f120;
void Tz__Selector__CtrlSelector(s32 a0);  // 0x0026e638: definition moved into src/anon/unit_0026c450.cpp
// ---- 0029fee8
struct List29f {
    s8 count;
    u8 pad[5];
    s8 items[1];
};
s32 func_00276620(s32);
s32 func_00276638(s32);
s32 obj4_entry_by_index(s32);
s32 func_002943e8(s32);
extern List29f* D_0035f5d0;
void func_002765e8(s32, s32, s32);
void Tz__JmAnsem__UpdateNewMark(void);
void Tz__JmAnsem__MovePage(s32 dir);  // 0x0029fee8: definition moved into src/anon/unit_0029f938.cpp
}
