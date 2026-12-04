#include "../common/types.h"
extern "C" {
extern s32 D_00348060[];
extern s32 D_00348420[];
u32 table_by_arg_flags(void*, void*, u8, s32, s32, s32);  // table_by_arg_flags
void dk__COMMAND_DRAW__checkOverRide(void*, void*, s32, s32, u8*, s32, s32*, s32*);
u32 is_zero_arg(void*, s32);  // is_zero_arg
u32 func_0013b9e0(void*, s32);
u8* YS__COMMAND_ELEM__Get(u16);
u32 func_00192048(u32);
u8* dk__COMMAND_DRAW__open(void*, s32, s32, void*, u8, s32, s32, u32, f32, u32, s32);
void dk__COMMAND_DRAW__drawCurrentIcon(void*, void*, s32, s32, u8, u32, u8*, u8*);

void dk__COMMAND_DRAW__drawCurrent(u8* p, u8* a1, s32 a2, s32 a3, u8 t0, s32 t1, s32 t2, s32 t3, u8* s6);  // 0x0013c190: definition moved into src/anon/unit_0013a8b8.cpp

s32 YI__SPRITE___GetScrollMode(...);

union W319U { u32 w; u16 h[2]; u8* p; };
struct W319BF { u32 b0:4; u32 b4:1; u32 b5:1; u32 b6:1; u32 b7:1; u32 b8:1; u32 b9:1; u32 b10:1; u32 rest:21; };
void YI__SEQUENCE__Calc(u8* p);  // 0x0023aab8: definition moved into src/anon/unit_00239988.cpp

extern s32 D_0035f3d4;
extern u16 D_00375850[];
extern u8 D_00375840[];
extern u8 D_00375848[];
extern u8 D_00375838[];
u32 Tz__Select__Alloc(...);
u8* func_0023f1b0(...);
u32 func_0023c4b8(...);
u32 func_00236ca8(...);
u8* func_0028c2c8(...);
s32 func_0023aa98(...);
u32 func_00138c68(...);
u32 obj_ctor_copy(...);
s32 func_0023aa18(...);
s32 func_0023aa38(...);
u32 Tz__Select__Set(...);
u32 func_00239870(...);
u32 Tz__Select__SetCurrent(...);
u32 obj_setup_from_args(...);  // obj_setup_from_args
u32 Tz__Select__SetSelectMax(...);  // obj_set_field22_from_arg
u32 func_00288f48(...);
u32 Tz__MenuCursor__SetPri(...);
u32 Tz__LightCur__Create(...);
u32 func_002891d0(...);
u32 Tz__LightCur__setParent(...);  // record_set_value_refresh
u32 func_001396b0(...);

struct W319C { void f(s32, s32) asm("func_002889f0"); };
void dk__WM_GLANDING__createSelectDeparture(u8* p);  // 0x2ca828: moved to src/anon/unit_002ca0e0.cpp

}
