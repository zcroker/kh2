/*
 * System overview: collection file of short functions from different systems, grouped by build
 *   options rather than by system.
 * Not in the current build list (no object file is made from it); 2 unit files note that code came
 *   from here, so it is probably kept as a record of the earlier split.
 */
#include "../common/types.h"

extern "C" {
extern u32 ys_status_flags;
void* func_0010c778(void*); void func_00135aa0(void*); u8* func_00111e38(s32);
void func_001c0e60(void*); void YS__STDOBJ__reset_special_command(void*); void dk__LockOn__end(void*);
void func_0014ebd8(void); void YS__FADE__start(void*, f32, f32, f32); void func_00190128(void*);
void YS__LOCKON__release(void*); void func_0016bd60(void*, s32);
void kn__ChickenLittle__end_limit(u8* p);  // 0x0011b250: definition moved into src/anon/unit_0011a660.cpp

u8* menu_alloc_caller(s32); void func_0031a838(void*); void YI__IMAGE_FREEZE__IMAGE_FREEZE(void*); void YI__LAYOUT__LAYOUT(void*);  // obj_ctor_36eae8
void Tz__MenuUtil__CreateLay(void*, s32, s32, s32, s32, s32, s32, s32, s32);
void Tz__Selector__CreateObj(void); s32 func_00287bc0(void); void Tz__Selector__SetupSelector(void);
void* func_0023f1b0(void*); void* YI__LAYOUT__SearchSequence(void*, s32, s32);
s32 dk_obj2d_is_registered(void*); void func_0028dd28(void*, void*);
s32 func_002892f8(void*); void* func_002891b8(void*, s32);
void Tz__Selector__AdjustSeqPos(void); void func_0028af28(void*, s32); void func_00287cc0(s32);
extern u8* selector_layout; extern u8* selector_sprites; extern void* selector_sel; extern u8* D_0035f118;
extern u8 dk_obj2d_vtable[]; extern u8 tz_layout_vtable[];
void PauseTaskBegin_impl(void) asm("_ZN2Tz14PauseTaskBeginEv");
void PauseTaskBegin_impl(void);  // 0x0026dda0: definition moved into src/anon/unit_0026c450.cpp
}
