#include "../common/types.h"

extern "C" {

s32 ssl_send_command(s32, s32, s32, s32, s32, s32, s32);
s32 ssl_se_play(s32 a, s32 b, s32 c, s32 d, s32 e);  // 0x002b726c: definition moved into src/anon/unit_002b6f28.cpp

struct S2b8984 { u8 pad[0x4801c]; u32 a; u32 b; };
s32 func_002b8984(S2b8984* p, u32 a, u32 b);  // 0x002b8984: definition moved into src/anon/unit_002b8274.cpp

}
