/*
 * System overview: the screen fade object (dk::Fade), field layout only.
 * What it models: the object returned by dk::getAllFade; mainly its state word (0 idle, 1 after
 * fadeOut), which the map jump effect tasks wait on. Code in fade.cpp.
 */
#pragma once
// Field layout of dk::Fade (object returned by func_0014aba8 / dk::getAllFade).
// Only fields seen in fade.cpp and the jump-effect tasks are named.
#include "../../common/types.h"

struct DkFade {
    u8 pad_0x0[0xf4];
    u8 field_f4;        // 0xf4 set by fadeOut
    u8 pad_0xf5[3];
    u32 field_f8;       // 0xf8
    u32 state;          // 0xfc 0 = idle, 1 after fadeOut; the jump-effect tasks wait for 0 or 4
    f32 field_100;      // 0x100
    f32 field_104;      // 0x104
};
#define DK_FADE_CHECK(f, o) typedef char check_DkFade_##f[(((u32)&((DkFade*)0)->f) == (o)) ? 1 : -1]
DK_FADE_CHECK(field_f4, 0xf4);
DK_FADE_CHECK(state, 0xfc);
DK_FADE_CHECK(field_104, 0x104);
