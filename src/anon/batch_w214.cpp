#include "../common/types.h"
extern "C" {

// VU0 macro sequence (hand-written original): length of the vector at +0x20 scaled by a global factor.
void YS__ACTION_BLOW__start(u32 a0, u8* a1);  // 0x0019fb70: definition moved into src/anon/unit_0019fb70.cpp

extern f32 kn__vrandf_range();
struct W214O { u8 pad[24]; f32 f; };
void set_float24_scaled(W214O* o, f32 a, f32 b);  // 0x002deac0: definition moved into src/anon/unit_002de3c8.cpp

s32 func_002e64e8(u32 a0, u32 a1, u8* a2);  // 0x002e64e8: definition moved into src/anon/unit_002e5f70.cpp
}
