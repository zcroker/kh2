#pragma once

#include "../../common/types.h"
#include <stddef.h>

// dk::Fade data layout (0x110 bytes; see fade.cpp: ctor, fadeSetup, fadeIn/fadeOut, update).
struct DkFadeData {
    u32 vt;            // 0x000 vtable (dk_rect_vtable)
    u8 pad_0x4[0xf];
    u8 alpha;          // 0x013 colour alpha, 0..0x80
    u8 pad_0x14[0xe0];
    u8 white;          // 0x0f4 0: black fade (GS alpha 68), else white (72)
    u8 pad_0xf5[3];
    s32 count;         // 0x0f8 frames to hold before state 1 moves on
    s32 state;         // 0x0fc 0 idle, 1 hold, 2 fading in, 3 fading out, 4 done
    f32 t;             // 0x100 time left (2 * frames at setup)
    f32 scale;         // 0x104 128 / t at setup
    u8 pad_0x108[8];
};
typedef char check_DkFadeData_alpha[(offsetof(DkFadeData, alpha) == 0x13) ? 1 : -1];
typedef char check_DkFadeData_white[(offsetof(DkFadeData, white) == 0xf4) ? 1 : -1];
typedef char check_DkFadeData_count[(offsetof(DkFadeData, count) == 0xf8) ? 1 : -1];
typedef char check_DkFadeData_state[(offsetof(DkFadeData, state) == 0xfc) ? 1 : -1];
typedef char check_DkFadeData_t[(offsetof(DkFadeData, t) == 0x100) ? 1 : -1];
typedef char check_DkFadeData_scale[(offsetof(DkFadeData, scale) == 0x104) ? 1 : -1];
typedef char check_DkFadeData_size[(sizeof(DkFadeData) == 0x110) ? 1 : -1];

class Fade;

namespace dk {

    class Fade {
    public:
     void fadeSetup(u32 a0);
     void update(void);
     void fadeOut(u32 a0, bool a1);
     void fadeIn(u32 a0, bool a1);
     ~Fade();
    };

}  // namespace dk

