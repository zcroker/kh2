#include "../common/types.h"

extern "C" {
void YS__OBJ__is_exist(u32);
u32 YS__OBJ__search_collision(u32, u32, u32);
void YS__COLLISION__set(void*, void*, u32);
void YS__TARGET__make_collision(void*, void*);
void func_002ff2e8(void*, void*);
void func_00227da8(void*);
void func_00239700(void*);
extern u8 D_0034a660;
extern u8 D_00347e60;

void YS__TARGET__make_talk_camera_collision(u32* a, u8* b);  // 0x001904f0: definition moved into src/anon/unit_001900d0.cpp

struct K_w225 { s32 a, b, c, d, e; u8 f0, f1, f2, f3; u8 g[24]; };
void sa__EVENT__set_chara(u8* o);  // 0x0022f528: definition moved into src/anon/unit_0022d358.cpp

void func_0031bed8(u8* t);  // 0x0031bed8: definition moved into src/anon/unit_0031b9e0.cpp
}
