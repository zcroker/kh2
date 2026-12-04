#include "../common/types.h"
// -O0 frame-pointer helpers.
extern "C" {
s32 ssl_send_command(s32, s32, s32, s32);
void ssl_voice_stop(u8*);
s32 func_002b83ec(s32 a, s32 b);  // 0x002b83ec: definition moved into src/anon/unit_002b8274.cpp
void func_002b8a70(u8* p);  // 0x002b8a70: definition moved into src/anon/unit_002b8274.cpp
}
