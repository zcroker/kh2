#include "../common/types.h"

struct Inner_1abba8 { u8 pad[0x148]; s32 a; s32 b; };
struct A_1abba8 { u32 pad[3]; s32 c; s32 d; Inner_1abba8 in; };

extern "C" {
void YI__SEQUENCE__Control(void*);
void YI__SEQUENCE__Draw(void*);

// 001abba8: moved to src/anon/unit_001abb28.cpp
}
