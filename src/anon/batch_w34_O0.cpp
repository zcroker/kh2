#include "../common/types.h"

u32 ssl_se_stop(u32, u32, u32) asm("_Z11ssl_se_stopjjjj");

extern "C" {
u32 ssl_send_command(u32, u32, ...);

u32 func_002b7ca4(u32 a, u32 b);  // 0x002b7ca4: definition moved into src/anon/unit_002b6f28.cpp
}

u32 ssl_se_stop(u32 a, u32 b, u32 c);  // 0x002b72e4: definition moved into src/anon/unit_002b6f28.cpp
