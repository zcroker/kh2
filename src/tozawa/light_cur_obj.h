#pragma once
// Field layout of Tz::LightCur (0x1bc bytes, built by func_0028d140; vtable 0x347e60 while alive):
// a dk::Sprite plus its own fields. Users: unit_0028c878 (Tz::LightCur methods),
// unit_002ca0e0 (dk::WM_GLANDING+0xc0), unit_002c2228 (dk::WM_LANDING+0x36c).

#include "../common/types.h"
#include "../harata/libdk/sprite_obj.h"
#include <stddef.h>

struct TzLightCur : DkSprite {
    s16 field_198;      // 0x198 sequence number FadeOut compares with anim
    u8 pad_0x19a[2];
    u8 field_19c;       // 0x19c
    u8 field_19d;       // 0x19d
    u8 pad_0x19e[2];
    f32 field_1a0;      // 0x1a0 reset to 30.0f, counts up to 30.0f in update
    u32 field_1a4;      // 0x1a4
    u32 field_1a8;      // 0x1a8
    u32 field_1ac;      // 0x1ac
    u32 field_1b0;      // 0x1b0
    u32 field_1b4;      // 0x1b4
    u32 field_1b8;      // 0x1b8
};
typedef char check_TzLightCur_field_198[(offsetof(TzLightCur, field_198) == 0x198) ? 1 : -1];
typedef char check_TzLightCur_field_19c[(offsetof(TzLightCur, field_19c) == 0x19c) ? 1 : -1];
typedef char check_TzLightCur_field_1a0[(offsetof(TzLightCur, field_1a0) == 0x1a0) ? 1 : -1];
typedef char check_TzLightCur_field_1b8[(offsetof(TzLightCur, field_1b8) == 0x1b8) ? 1 : -1];
typedef char check_TzLightCur_size[(sizeof(TzLightCur) == 0x1bc) ? 1 : -1];
