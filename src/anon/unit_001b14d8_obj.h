// YS::LIGHT effect record (40 bytes; 16 in the pool at ys_light_pool, live ones linked from ys_light_list).
// Same layout as Eff1b1560 in unit_001b14d8.cpp, which names the colour part for the frame task.
#ifndef UNIT_001B14D8_OBJ_H
#define UNIT_001B14D8_OBJ_H
#include "../common/types.h"

#define U1B14D8_OFS(T, f) ((unsigned int)&((T*)0)->f)
#define U1B14D8_CHECK(T, f, off) typedef char check1b14d8_##T##_##f[(U1B14D8_OFS(T, f) == (off)) ? 1 : -1]

struct YsLight {
    s32 type;               // 0x00, 1 = starts from the fog defaults
    YsLight* next;          // 0x04 next live effect
    f32 fade;               // 0x08 YS::FADE value (0 = faded out)
    union {
        f32 fade_step;      // 0x0c YS::FADE step (non-zero while moving)
        u32 fade_step_u;    // 0x0c cleared as a word by the constructor
    };
    u32 flags;              // 0x10
    u8 color[4];            // 0x14 r, g, b, a
    f32 near;               // 0x18 fog
    f32 far;                // 0x1c
    f32 min;                // 0x20
    f32 max;                // 0x24
};
U1B14D8_CHECK(YsLight, fade, 0x8);
U1B14D8_CHECK(YsLight, fade_step, 0xc);
U1B14D8_CHECK(YsLight, flags, 0x10);
U1B14D8_CHECK(YsLight, color, 0x14);
U1B14D8_CHECK(YsLight, near, 0x18);
U1B14D8_CHECK(YsLight, max, 0x24);
typedef char check1b14d8_YsLight_size[(sizeof(YsLight) == 40) ? 1 : -1];

#endif
