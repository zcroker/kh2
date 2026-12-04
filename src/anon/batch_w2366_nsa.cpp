#include "../common/types.h"

struct In1be { u8 pad[0x6c]; u32 x6c; };
struct Sub1be { u8 b[116]; };
struct S1be {
    u8 pad[0x24];
    Sub1be sub[19];
    u8 pad2[0x8c0 - 0x24 - 19 * 116];
    In1be** p8c0;
    u8 pad3[0xaa4 - 0x8c4];
    u32 aa4;
};

extern "C" {
void func_001bc730(Sub1be*, u32);
void YS__PLAYER_COMMAND__close(S1be*, u32);
void YS__PLAYER_COMMAND__open(S1be*, u32, u32);
void YS__FIELD_COMMAND__set_side(u32, u32, u32, u32) asm("_Z27YS__FIELD_COMMAND__set_sidejjjj");

// Selects entry a1: records the index, sets up sub-entry a1, then refreshes (needs -fno-strict-aliasing).
void YS__FIELD_COMMAND__set_side(u32 a0, u32 a1, u32, u32);  // 0x001be4e0: definition moved into src/anon/unit_001bc568.cpp
}
