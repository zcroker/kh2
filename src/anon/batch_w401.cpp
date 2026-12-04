#include "../common/types.h"

struct S109 { u8 pad[168]; u8 f168; };

extern "C" {
int pppIsDrawFirst(S109* a0);  // 0x001e3590: definition moved into src/anon/unit_001e0cb8.cpp

int pppIsDrawLast(S109* a0);  // 0x001e35f0: definition moved into src/anon/unit_001e0cb8.cpp
}
