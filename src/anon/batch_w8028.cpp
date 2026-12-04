#include "../common/types.h"
extern "C" {
s32 Jm_GetSram_w8028(void) asm("_ZN2Tz9JmNewInfo7GetSramEv");
s32 Jm_GetData_w8028(s32) asm("_ZN2Tz6JmInfo7GetDataEi");
u32 Tz__JmNewInfo__GetStoryWorldIdx(s32, s32);
extern s32 D_0035f610;

s32 Tz__JmNewInfo__isStoryHist(s32 a, s32 id);  // 0x002ac110: definition moved into src/anon/unit_002a99c8.cpp
}
