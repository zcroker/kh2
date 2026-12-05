#pragma once

#include "./types.h"

namespace SAVERAM {

struct Layout {
    u32 magic;          // 0x0 saveram_get_save_magic()
    u32 field_4;        // 0x4 58 on a new game
    char _pad8[9368 - 8];
    s32 gameLevel;      // 0x2498
    char _pad249c[18904 - 9372];
    u32 field_49d8;     // 0x49d8
    u32 field_49dc;     // 0x49dc
};
typedef char check_Layout_gameLevel[((u32)&((Layout*)0)->gameLevel == 0x2498) ? 1 : -1];
typedef char check_Layout_field_49d8[((u32)&((Layout*)0)->field_49d8 == 0x49d8) ? 1 : -1];

s32 GetGameLevel(void* self);

}  // namespace SAVERAM
