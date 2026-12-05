#pragma once

#include "../common/types.h"
#include <stddef.h>

// kn::FriendPersonality (and kn::ChickenLittle, which derives from it), as seen from unit_0011a660.
struct KnFriendPersonality {
    u32 vt;          // 0x00 vtable
    u32 obj;         // 0x04 the friend object (a YS::PARTY object, see YsPartyObj)
    u8 pad_0x8[4];
    u32 field_c;     // 0x0c set to 1 by the constructor
    u32 vt2;         // 0x10 second vtable
    u8 pad_0x14[0xc];
    u32 flags;       // 0x20 bit 0 cleared by ChickenLittle::end_limit
    u8 pad_0x24[0xc];
    void* lockon;    // 0x30 dk::LockOn, ended by end_limit
};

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
KN_FP_CHECK(KnFriendPersonality, field_c, 0xc);
KN_FP_CHECK(KnFriendPersonality, vt2, 0x10);
KN_FP_CHECK(KnFriendPersonality, flags, 0x20);
KN_FP_CHECK(KnFriendPersonality, lockon, 0x30);
KN_FP_CHECK(KnCameraView, field_28, 0x28);
KN_FP_CHECK(KnCameraView, field_38, 0x38);
