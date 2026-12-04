#include "../common/types.h"

extern u32 D_0032b9d8;
extern u32 D_0032bae0;
extern u32 D_00347d58;
extern u32 D_00347f80;
extern u32 D_003484a0;
extern u32 D_003485e8;
extern u32 D_003486a0;
extern u32 D_00348818;
extern u32 D_00349e00;
extern u32 D_0035037c;
extern u32 D_0035e298;
extern u32 D_0035e370;
extern u32 D_0035ec94;
extern u32 D_0035ecd8;
extern u32 D_0035f1fc;
extern u32 D_0035f5ac;
extern u32 D_00363c2c;

// 00102f70: moved to src/common/title.cpp

// 001070a8: moved to src/naka/libkn/camera.cpp

f32 kn__Friend__getActionTimer(u32 a0,u32 a1,u32 a2,u32 a3);  // 0x0010f8a8: definition moved into src/anon/unit_0010f338.cpp

u32 kn__Friend__isSameAction(u32 a0,u32 a1,u32 a2,u32 a3);  // 0x0010f9e0: definition moved into src/anon/unit_0010f338.cpp

u32 kn__Friend__setFlag(u32 a0,u32 a1,u32 a2,u32 a3);  // 0x00112730: definition moved into src/anon/unit_001117d8.cpp

u32 func_00112760(u32 a0,u32 a1,u32 a2,u32 a3);  // 0x00112760: definition moved into src/anon/unit_001117d8.cpp

void func_00112c58(u32 a0,u32 a1,u32 a2,u32 a3);  // 0x00112c58: definition moved into src/anon/unit_001117d8.cpp

u32 func_00139538(u32 a0,u32 a1,u32 a2,u32 a3) { (void)a1; (void)a2; (void)a3; u32 v = *(u32*)((u32)a0 + (12)); return v & 0x1u; }

extern "C" u32 func_0013a1d8(u32, u32, u32, u32) asm("_ZN2dk5Obj2D12GetAllocatorEv");

void func_0013b2b8(f32 a0,u32 a1,u32 a2,u32 a3);  // 0x0013b2b8: definition moved into src/anon/unit_0013a8b8.cpp

void func_0013b2d8(f32 a0,u32 a1,u32 a2,u32 a3);  // 0x0013b2d8: definition moved into src/anon/unit_0013a8b8.cpp

u32 vtable_get12(u32 a0,u32 a1,u32 a2,u32 a3);  // 0x00141970: definition moved into src/anon/unit_00141458.cpp

u32 func_00143318(u32 a0,u32 a1,u32 a2,u32 a3);  // 0x00143318: definition moved into src/anon/unit_00142c90.cpp

u32 get_byte74(u32 a0,u32 a1,u32 a2,u32 a3);  // 0x0016a090: definition moved into src/anon/unit_00169f98.cpp

extern "C" u32 func_00177860(u32,u32,u32,u32) asm("_ZN2YS5PARTY11get_abilityEv");

// 0017fd20: moved to src/yasui/libys/motion.cpp

u32 YS__ACTION_BLOW__GetLandMotion(u32 a0,u32 a1,u32 a2,u32 a3);  // 0x0019fdb0: definition moved into src/anon/unit_0019fb70.cpp

// 001bc0d0: moved to src/yasui/libys/mission.cpp

u32 func_001c5f78(u32 a0,u32 a1,u32 a2,u32 a3);  // 0x001c5f78: definition moved into src/anon/unit_001c5b90.cpp

u32 id_in_201_204(u32 a0,u32 a1,u32 a2,u32 a3);  // 0x001c90f0: definition moved into src/anon/unit_001c8e80.cpp

u32 func_001ca498(u32 a0,u32 a1,u32 a2,u32 a3);  // 0x001ca498: definition moved into src/anon/unit_001ca148.cpp

void func_001e0e40(u32 a0,u32 a1,u32 a2,u32 a3);  // 0x001e0e40: definition moved into src/anon/unit_001e0cb8.cpp

u32 func_001e0fd0(u32 a0,u32 a1,u32 a2,u32 a3);  // 0x001e0fd0: definition moved into src/anon/unit_001e0cb8.cpp

u32 func_001e2778(u32 a0,u32 a1,u32 a2,u32 a3);  // 0x001e2778: definition moved into src/anon/unit_001e0cb8.cpp

f32 ppp_rand_up_fv_scale(f32 a0,f32 a1,u32 a2,u32 a3);  // 0x001ed2d8: definition moved into src/anon/unit_001ec098.cpp

f32 ppp_rand_down_fv_scale(f32 a0,f32 a1,u32 a2,u32 a3);  // 0x001ed488: definition moved into src/anon/unit_001ec098.cpp

f32 ppp_srand_up_fv_scale(f32 a0,f32 a1,u32 a2,u32 a3);  // 0x001ee7a0: definition moved into src/anon/unit_001ec098.cpp

f32 ppp_srand_down_fv_scale(f32 a0,f32 a1,u32 a2,u32 a3);  // 0x001ee980: definition moved into src/anon/unit_001ec098.cpp

extern "C" u32 func_002283c8(u32,u32,u32,u32) asm("_ZN2sa5EVENT4isLKEv");

u32 sa__EVENT__isTT(u32 a0,u32 a1,u32 a2,u32 a3);  // 0x002283e0: definition moved into src/anon/unit_00224780.cpp

u32 round_up_1024(u32 a0,u32 a1,u32 a2,u32 a3);  // 0x00240440: definition moved into src/anon/unit_0023f5b8.cpp

u32 Tz__MCard__GetPos(u32 a0,u32 a1,u32 a2,u32 a3);  // 0x00240bd0: definition moved into src/anon/unit_0023f5b8.cpp

u32 func_00242e48(u32 a0,u32 a1,u32 a2,u32 a3);  // 0x00242e48: definition moved into src/anon/unit_00242478.cpp

void func_00276578(u32 a0,u32 a1,u32 a2,u32 a3);  // 0x00276578: definition moved into src/anon/unit_002748a0.cpp

void func_0029e950(u32 a0,u32 a1,u32 a2,u32 a3);  // 0x0029e950: definition moved into src/anon/unit_0029d008.cpp

u32 get_sum_fields_minus1(u32 a0,u32 a1,u32 a2,u32 a3);  // 0x002cb920: definition moved into src/taito/path.cpp

// 002e34c8: moved to src/anon/unit_002e2f08.cpp

u32 func_002f1ab8(u32 a0,u32 a1,u32 a2,u32 a3);  // 0x002f1ab8: definition moved into src/anon/unit_002f1a68.cpp
