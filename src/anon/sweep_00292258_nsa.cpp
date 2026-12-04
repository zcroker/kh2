#include "../common/types.h"
typedef struct E6 { u8 pad[6]; u8 b; } E6;
typedef struct S18c { u8 pad[0x18c]; u16 h; } S18c;
E6* find_or_default_offset(s32, s32);
s32 func_00292520(s32, u32, u32);
void func_00292258(s32 a0, s32* out, s32 a2, s32 a3, S18c* s);  // 00292258: moved to src/anon/unit_00290f78.cpp
