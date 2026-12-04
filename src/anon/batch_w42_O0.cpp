#include "../common/types.h"
extern "C" {
s32 ssl_send_command(s32, s32, u32, u32, u32, u32, u32, u32);
s32 ssl_bgm_play(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);  // 0x002b7010: definition moved into src/anon/unit_002b6f28.cpp
}
