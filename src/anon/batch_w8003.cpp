#include "../common/types.h"
extern "C" {
void Tz__CmCustom__UpdateTopList(void);
void func_00272ae0(void);
void Tz__CmCustom__UpdateCustomList(void);
void Tz__CmCustom__UpdateIndiCustomList(void);
void Tz__CmCustom__UpdateHelpMess(s32);
s32 func_0028b040(s32);
s32 Tz__CmCustom__CurPos2CustomType(s32);
u32 func_0028af88(s32);
s32 func_00283ab8(s32);
void Tz__CmTop__CreatePadHelp(s32, s32, s32);
void func_0028af18(s32, u32);

// One Tz__CmCustom__UpdateHelpMess(1) call per branch: crossjumping merges them, and the
// merged label gets the original's alignment nop after the a1 == 25 path.
void Tz__CmCustom__DrawUpdate(s32 a0, s32 a1);  // 0x00273228: definition moved into src/anon/unit_00271e08.cpp
}
