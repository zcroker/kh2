// batch w2382 (built with -fno-strict-aliasing)
#include "../common/types.h"

// ---- 0016c060
struct W2382Res { u32 f0; u32 f4; u32 data; };
struct W2382Dict { u8 pad[0x10]; void* h; };
extern s8 D_0036c1f0[8];
// Four-character tag read from a byte string (little endian).
static inline u32 W2382Tag(const s8* s) { return s[0] | (s[1] << 8) | (s[2] << 16) | (s[3] << 24); }
extern "C" {
W2382Res* bar_find_named(void*, s32, s32, s32);

// Reads entries 24 and 25 (tagged by the name at D_0036c1f0) from the dictionary at o+0x7a0.
// Returns 1 when both are present and non-zero. The handle goes through a pointer local so its
// null test gets the pointer branch heuristic (that sets the original's s-register order).
s32 YS__OBJ__get_face(u8* o, u32* first, u32* second);  // 0x0016c060: definition moved into src/anon/unit_00169f98.cpp
}
