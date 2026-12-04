#include "../common/types.h"

extern "C" {
u32 ssl_send_command(u32, u32, u32, u32);
u32 ssl_clear_bank(u32 a, u32 b);  // 0x002b6adc: definition moved into src/anon/unit_002b6ab8.cpp
}
