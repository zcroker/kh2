#include "../common/types.h"
struct W2024d_St { s32 mode; s32 f4; s32 step; u8 flag; u8 pad[3]; s32 f10; u8 f14[0x1c]; u8 f30[4]; };
struct W2024d_Pl { u8 pad[0xfc]; s32 fc; };
extern s32 D_0034e948;
extern u8 D_00351eb8[];
extern u8 D_00351ec0[];
extern "C" {
void func_002bc788(void);
s32 func_00197920(void);
W2024d_Pl* func_0014ac08(void);
void func_002bc798(void);
void YS__OBJ__set_ground_pos(s32);
void YS__GAMEOVER__Reraise(void);
void YS__PRIZE__ClearAll(void);
void func_00197738(void);
void func_001c8948(void);
s32 YS__MUTEX__is_lock(void*, s32);
s32 YS__CACHE_BUFF__IsFlushing(void);
void func_001c8d80(void*, s32);
void func_001c98f0(f32);
void YS__MICKEY__ReadRequest(void);
void func_001af8d8(W2024d_St*);
void func_00170888(s32);
s32 YS__SACRIFICE__IsExec(void);
s32 request_pool_block64(s32);
void Tz__CampMenu__StartSelector(s32, void*);
void func_001af778(W2024d_St*);
void dk__BGM__Continue(void);
void YS__MICKEY__Start(void);
s32 YS__GAMEOVER__exec(W2024d_St* self);  // 0x001af420: definition moved into src/anon/unit_001ada38.cpp
}
