#include "../common/types.h"

extern "C" {
void* func_00294000(s32);
s32 Tz__JmNewInfo__isMiniGameNew(s32);  // test_bit_global_c
extern u8* D_0035f610;
s32 Tz__JmNewInfo__isWorldMiniGameNew(s32 id);  // 0x002ab2b0: definition moved into src/anon/unit_002a99c8.cpp

void YS__FADE__start(u32, f32, f32, f32);
void* func_0017e668(void);
s32 YS__OBJ__is_exist(void*);
void* YS__MEMBER__PartToMemberPart(void*);  // arg_map_0_1_2
extern s32 D_00351f30;
extern u32 D_01d49980[];
void YS__SACRIFICE__StartPart(void* a, f32 f) asm("_Z24YS__SACRIFICE__StartPartPvf");
void YS__SACRIFICE__StartPart(void* a, f32 f);  // 0x001c97b0: definition moved into src/yasui/libys/sacrifice.cpp

void kn__DrawParam__DrawParam(void*);
void func_00144450(void*);
void fmatrix_set_identity(void*);
void obj_init_large(u32* a);  // 0x0031e158: definition moved into src/anon/unit_0031b9e0.cpp

void* func_001063c0(s32, s32);
void func_002907c0(void*, s32, s32);
extern s32 D_0035f570;
extern void* D_0035f574;
extern u32* D_0035f578;
void Tz__JmInfo__Init(s32 a);  // 0x00293e00: definition moved into src/anon/unit_00292e60.cpp

f32 atanf(f32);
// 00106fe8: moved to src/naka/libkn/camera.cpp
}
