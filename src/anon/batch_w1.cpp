/*
 * System overview: small file for func_00366db0, probably kept apart from its neighbours because it
 *   needs its own compile options (see the file name suffix).
 * 1 function is built from this file.
 * Functions: func_00366db0.
 */
#include "../common/types.h"

extern "C" {
void dk__Octree__intersectLine(u32, u32, u32*, u32*, u32);
void dk__TIMER__create(void*, u32, u32, u32, u32, s32);
void dk__Obj2D__localHideByOwner(s32);
void dk__Obj2D__setLocalPauseGroup(s32);
void func_00179f10(void*);
void YS__PLAYER__attach(void*);
void YS__BTLOBJ__set_hitback(void*, s32, f32);
void ys_btlobj_set_hitback_mark(void*, s32, f32);
void func_001b0700(void*, f32);
void YS__PARTRAM__set_item_max(s32, s32);
void YS__ATTACK_MAGIC__set_pos(s32, s32);
u32* YS__TREASURE__GetInfo(void);
void dk__TREASURE_INFO__openBoxInfo(u32, u32);
void KeLnsFls_Init(void*);
void* func_00257770(void);
void func_0028da70(void*, s32);
void* func_002766d0(void);
void func_0028dac8(void*, s32);
void* func_00281238(void);
void func_0016e920(void*);
void func_00076160(u32);
void fpscamera_calc_look_angles(void*);
void dk__ObjCamera__setHome(void*);

extern s32 dk_obj2d_heap;
extern s32 dk_obj2d_saved_heap;
extern u8* dk_glow_panel_first;
extern s32 screen_blend_b_alpha;
extern f32 ys_areadata_cost;
extern f32 ys_areadata_cost_max;
extern struct { u32 a, b; } ys_window_list;
extern s32 D_00351eb8;
extern s32 ys_mutex_1;
extern s32 ys_mutex_2;
extern s32 sa_event_heap_size;
extern s32 yi_vibration_enabled;
extern s32 yi_vibration_active;
extern s32 yi_vibration_task_state;
extern s32 D_0035f118;
extern s32 selector_data;
extern u8 D_0035f120;
extern f32 D_00363440;
extern f32 D_00363448;
extern f32 D_0036344c;
extern f32 D_00363450;

// Virtual call: slot 6 of the object held at +0xb60.
void func_0010c828(u8* p);  // 0x0010c828: definition moved into src/anon/unit_0010b978.cpp

// 128-bit copy of *s into the quadword at d+0x40 (skipped on self-assignment).
void kn__ChickenLittle__set_shoot_target(u8* d, u8* s);  // 0x0011a918: definition moved into src/anon/unit_0011a660.cpp

// Virtual call: slot 0.
void call_vtable_slot0(void** o);  // 0x00127da0: definition moved into src/anon/unit_00127a88.cpp

void dk__Obj2D__popManager(void);  // 0x0013a200: definition moved into src/anon/unit_001393c8.cpp

void dk__Octree__intersectLine_2(u32 a0, u32 a1, u32 a2);  // 0x00143b60: definition moved into src/anon/unit_00142c90.cpp

void dk_timer_create_with_param(u8* p, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5);  // 0x00150de0: definition moved into src/anon/unit_0014ecb8.cpp

// 00154b18: moved to src/anon/unit_00153ea0.cpp
void dk__GAUGE_ENEMY__end(u8* p);

// Clamp to [0, 128].
void screen_blend_b_set_alpha(s32 v);  // 0x00161a58: definition moved into src/anon/unit_001614e8.cpp

void trap_obj_set_hitback(BD_VALUE* bd);  // 0x001713f0: definition moved into src/anon/unit_00170f58.cpp

void YS__trap_obj_look_end(BD_VALUE* bd);  // 0x00172830: definition moved into src/anon/unit_00171e58.cpp

// 00177a58: moved to src/yasui/libys/party.cpp

// 00179f58: moved to src/yasui/libys/player.cpp

void ys_trap_set_hitback(BD_VALUE* bd);  // 0x0018f2d0: definition moved into src/anon/unit_0018f140.cpp

// 001a8548: moved to src/anon/unit_001a82f0.cpp

// 001ac778: moved to src/anon/unit_001abb28.cpp

// 001c8de0 YS__MUTEX__Init: moved to src/yasui/libys/mutex.cpp (linked unit).

void pppKeLnsFlsCon(u8* p, u8* q);  // 0x001fae80: definition moved into src/anon/unit_001fa1b8.cpp

// VU0: return max(x, y).
f32 vec2_max_element(f32 x, f32 y);  // 0x00222678: definition moved into src/anon/unit_00222548.cpp

// VU0: meant to copy xy of s into d, but stores vf31 (bug in the original).
void func_002226a0(f32* d, f32* s);  // 0x002226a0: definition moved into src/anon/unit_00222548.cpp

// VU0: d.xy = a.xy - b.xy (zw kept).
void vec2_dst_sub(f32* d, f32* a, f32* b);  // 0x00222770: definition moved into src/anon/unit_00222548.cpp

s32 sa__EVENT__getEventPriority(void);  // 0x002282d8: definition moved into src/anon/unit_00224780.cpp

void YI__VIBRATION__Reset(void);  // 0x0023cdb8: definition moved into src/anon/unit_0023c968.cpp

void cmitem_set_use_list_seq_300(void);  // 0x00263188: definition moved into src/anon/unit_0025f6b8.cpp

void Tz__Selector__SetSelectorData(s32 a0, s32 a1, s32 a2);  // 0x0026dd18: definition moved into src/anon/unit_0026c450.cpp

void partyinfo_get_chara_data(void);  // 0x00281108: definition moved into src/anon/unit_0027f2b0.cpp

void func_00299238(void);  // 0x00299238: definition moved into src/anon/unit_002982f0.cpp

void Ts__ACTION_DICE__SetSpec(f32 a, f32 b, f32 c, f32 d);  // 002eac70: moved to src/anon/unit_002eaa68.cpp

// VU0: d = a / s.
void sceVu0DivVector(f32* d, f32* a, f32 s);  // 0x002f3e90: definition moved into src/sdk/libvu0_002f3cd8.s

// VU0: d = a + b.
void sceVu0AddVector(f32* d, f32* a, f32* b);  // 0x002f3ef8: definition moved into src/sdk/libvu0_002f3cd8.s

// VU0: float vector -> 12.4 fixed-point ints.
void sceVu0FTOI4Vector(s32* d, f32* a);  // 0x002f3fc0: definition moved into src/sdk/libvu0_002f3cd8.s

// VU0: d = clamp(a, lo, hi) per component.
void sceVu0ClampVector(f32* d, f32* a, f32 lo, f32 hi);  // 0x002f42e8: definition moved into src/sdk/libvu0_002f42e8.s

// fabsf by clearing the sign bit.
f32 fabsf(f32 f);  // 0x002f8870: definition moved into src/newlib/libm/sf_fabs.c

void func_00366db0(u32 a0) {
    func_00076160(a0 & 0xffff);
    asm volatile("sync");
}
}

// 001826f8: moved to src/yasui/libys/areadata.cpp

// 0015e038: moved to src/anon/unit_0015d828.cpp

namespace dk {
class GAUGE {
  public:
    static void init();
};
class ObjCamera {
  public:
    static ObjCamera* getInstance();
};
class Area {
  public:
    static void init();
};
class FPSCamera {
  public:
    static void adjust();
};

// 00149ca0: moved to src/harata/libdk/area.cpp
// 0014ec20: moved to src/harata/libdk/fpscamera.cpp
} // namespace dk

// YS OBJ ControlOn(int), declared by asm label (no qualified name in this file)
// so the layout resolver does not attribute it to this file.
void YS_OBJ_ControlOn(s32) asm("_ZN2YS3OBJ9ControlOnEi");

namespace YS {
class EVENT {
  public:
    static void ControlOn();
};

// 0016e688: moved to src/anon/unit_0016d2e0.cpp
void trap_attack_set_pos(BD_VALUE* bd);  // 0x0018f770: definition moved into src/anon/unit_0018f140.cpp
void trap_camera_reset(BD_VALUE*);  // 0x00174bc8: definition moved into src/anon/unit_00171e58.cpp
// 0x00197780 YS::EVENT::ControlOn: definition moved into src/anon/unit_00195d00.cpp
} // namespace YS
