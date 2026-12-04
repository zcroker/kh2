#include "../common/types.h"
struct Sub297 { u8 pad[184]; u32 f; void Set8() { f |= 8; } };
extern "C" {
union UP297 { u8* p; u32 u; u8 c; };
extern UP297 D_0035f2d8;
extern UP297 D_0035f2dc;
extern s32 D_0035f2c8;
extern u8 D_00374378[];
void func_00139d78(void*);
void func_0028d980(void*, s32, s32, s32, s32, s32, s32, s32, s32);
void func_00139620(void*);
s32 func_00192048(void*);
s32 func_0023aa18(void*);
s32 func_0023aa38(void*);
s32 func_0023aa78(void*);
void Tz__CmComm__CreateConfirmSelector(void*, s32, s32, s32, s32, s32, void*);
u8* func_002891b8(void*, s32);
void func_0028dcc0(void*, void*);
void func_00138c68(void*, s32, s32);
void func_00288f48(void*, s32, s32, s32, s32);
void func_0028af28(void*, s32);
void Tz__Ending__CreateWin(void* p, u8 flag);  // 0x002854d8: definition moved into src/anon/unit_002853b8.cpp
extern s32 D_0035f3d4;
extern u16 D_00375608[];
extern u16 D_003755d0[];
extern u16 D_003755d8[];
extern u16 D_00375598[];
void* Tz__Select__Alloc(s32);
void func_002889f0(void*, s32, s32);
u8* func_0028c2c8(s32, s32, s32, s32, s32);
s32 func_0023aa98(void*);
void func_00138c68(void*, s32, s32);
void obj_ctor_copy(void*, void*);
s32 func_0023aa18(void*);
s32 func_0023aa38(void*);
void Tz__Select__Set(void*, void*, s32, void*, void*);
void func_00239870(void*);
void Tz__Select__SetCurrent(void*, s32, s32, s32, s32);
void obj_setup_from_args(void*, s32, s32);  // obj_setup_from_args
void Tz__Select__SetSelectMax(void*, s32);  // obj_set_field22_from_arg
void func_00288f48(void*, s32, s32, s32, s32);
void Tz__MenuCursor__SetPri(s32, s32);
void Tz__LightCur__Create(void*, s32, s32, s32, void*, void*, s32);
s32 func_002891d0(void*);
void Tz__LightCur__setParent(void*, s32);  // record_set_value_refresh
void func_001396b0(void*);
void dk__WM_LANDING__createSelectDeparture(u8* p);  // 0x002c4ca8: definition moved into src/anon/unit_002c4ca8.cpp
}
