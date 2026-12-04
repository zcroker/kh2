#include "../common/types.h"

extern "C" {
void func_003058a0(s32);
s32 func_002b9404(s32, s32, s32*, s32*);
s32 ssl_send_command(s32, s32, s32, s32, s32);
struct Ent64 { s32 kind; u8 pad[60]; };
extern Ent64 D_01e22080[];

// Counts table entries of kind 11..14.
s32 ssl_transfer_pending_count(void);  // 0x002b6f78: definition moved into src/anon/unit_002b6f28.cpp

s32 func_002b97d8(s32 a, s32 b, s32 c, s32 d);  // 0x002b97d8: definition moved into src/anon/unit_002b95e8.cpp
}
