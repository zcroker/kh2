#pragma once

#include "../common/types.h"
#include "../naka/libkn/friend_personality_obj.h"
#include <stddef.h>

// kn camera (kn__getCamera): only the three floats read here (0x18/0x28/0x38, one matrix column).
struct KnCameraView {
    u8 pad_0x0[0x18];
    f32 field_18;    // 0x18
    u8 pad_0x1c[0xc];
    f32 field_28;    // 0x28
    u8 pad_0x2c[0xc];
    f32 field_38;    // 0x38
};

#define KN_FP_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]
KN_FP_CHECK(KnCameraView, field_28, 0x28);
KN_FP_CHECK(KnCameraView, field_38, 0x38);
