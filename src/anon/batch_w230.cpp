#include "../common/types.h"

extern "C" {
/* 0031a790 */
extern char D_00347d70[]; extern char D_00347f98[];
void dk__TREASURE_PRIZE_INFO__dtor(void*);
void dk__TREASURE_BOX_INFO__dtor(void*);
void func_0031a790(char* t);  // 0x0031a790: definition moved into src/anon/unit_003197d0.cpp

/* 002bea88 */
extern u8 D_00361898;
struct W230Z { char p[0x4c]; f32 f; };
extern W230Z* D_00352130;
void func_002be6f0(void);
void YS__DARKNESS__Init(void);
void* func_002c6218(void);
void worldmap__CameraManager__initialize(void*);
void* func_001050d8(int);
void worldmap__RootWindow__RootWindow(void*);
void func_00191bf0(f32);
void func_00191c30(f32);
void func_002c1dc0(void);
void dk__WM_TOTAL_INFO__start(void);
void worldmap__Event__Event(int);
void worldmap__Manager__initialize(void);  // 0x002bea88: definition moved into src/anon/unit_002be020.cpp

/* 00176dd8 */
union W230U16 { u16 h; u8 c; };
struct W230T { char p[0xb2c]; W230U16 h2c; u16 h2e; void* w30; };
struct W230A { char p[4]; u16 h4; };
void* func_0016a070(void*);
void YS__MOTION__start_2(void*, int, f32, f32);
void func_0017f5e0(void*, int, int, f32, f32);
// 00176dd8: moved to src/yasui/libys/party.cpp
}
