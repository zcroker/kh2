#include "../common/types.h"

extern "C" {
u8* YS__PARTS_COLOR__get_work(u8*, s32);
void YS__FADE__start(u8*, f32, f32, f32);

struct Col1945 { u8 r, g, b, a; };

// Allocates an entry from the list at +0x8e0, stores its packed RGBA colour and sets it up.
void YS__OBJ__set_parts_color(u8* a, f32 f, s32 b, u32 c);  // 0x001945a0: definition moved into src/anon/unit_00193be8.cpp
}
