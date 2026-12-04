#include "../common/types.h"
extern "C" {
s32 ssl_send_command(s32, s32, s32, s32, s32, s32);
// Forwards to ssl_send_command(5, 29, ...), capping d at 64 for large c.
s32 func_002b7c34(s32 a, s32 b, s32 c, s32 d);  // 0x002b7c34: definition moved into src/anon/unit_002b6f28.cpp
}
