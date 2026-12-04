#include "../common/types.h"

extern "C" {
union W207U { s32 i; u8 c; };
struct W207P { s16 a; char pad[16]; s16 b; char pad2[4]; s16 c; };

void func_0017c870(f32, f32);
void YS__OBJ__get_target_pos(void*) asm("_Z23YS__OBJ__get_target_posjjjj");
void YS__MOTION__start_2(void*, s32, f32, f32);
u32 worldmap__Player__endDash(u32);

void func_0028b120(W207P* p, W207U* r, W207U* q, s32 x);  // 0x0028b120: definition moved into src/anon/unit_00288b00.cpp

u32 YS__ACTION_FLYJUMP__calc_movement(u32 a);  // 0x001b6f48: definition moved into src/anon/unit_001b6a50.cpp

u32 worldmap__Player___OVR_get_lockon_pos(f32* a);  // 0x002c5fb8: definition moved into src/anon/unit_002c53c8.cpp

u32 worldmap__ActionDash__end(u32 a, u32 b);  // 0x002c1950: definition moved into src/anon/unit_002c10e0.cpp
}
