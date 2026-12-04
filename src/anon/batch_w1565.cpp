#include "../common/types.h"

struct E_w1565 { u32 flag : 1; u32 : 31; u8 pad[28]; f32 val; u8 pad2[16]; };

extern "C" {

s32 func_001bb4b0(s32);
void* func_001bbcb0(void);
void YS__MISSION__SetGauge(s32, f32);

void YS__MISSION__AddGauge(s32 i, f32 v);  // 0x001d8d08: definition moved into src/anon/unit_001d7458.cpp

}
