#include "../common/types.h"
extern "C" {
u32 func_001bb4a0();
u32 func_001bbcb0();
extern s8* D_0035f12c;
void func_00181d30(s16*, s16*, s16*);

struct W1519E38 { u8 pad[0xf4]; u32 on : 1; u32 : 31; };
u32 YS__MISSION__IsCountWarning(s32 i);  // 0x001d8898: definition moved into src/anon/unit_001d7458.cpp

struct W1519E34 { u8 pad[0x19c]; u32 on : 1; u32 : 31; };
u32 IsGaugeWarning_w1519(s32 i) asm("_ZN2YS7MISSION14IsGaugeWarningEi");
u32 IsGaugeWarning_w1519(s32 i);  // 0x001d8f38: definition moved into src/anon/unit_001d7458.cpp

s32 func_00272c20(u32 i);  // 0x00272c20: definition moved into src/anon/unit_00271e08.cpp

// 00181cc0: moved to src/yasui/libys/areadata.cpp
}
