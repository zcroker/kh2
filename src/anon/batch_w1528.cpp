#include "../common/types.h"

extern "C" {
s32 func_00242a00();
void YI__VIBRATION__Enable();
void YI__VIBRATION__Disable();
s32 func_00242a68();
void func_002b6bc4(s32);

struct W1528_S5 { u8 pad[0x2c]; u16* volatile a; u16* volatile b; };

void func_00288f60(W1528_S5* p, s32 n, u16* s, u16* t);  // 0x00288f60: definition moved into src/anon/unit_00288b00.cpp

void func_00242908();  // 0x00242908: definition moved into src/anon/unit_00242478.cpp
}
