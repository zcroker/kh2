/*
 * System overview: a crowd event object, probably for a Land of Dragons scene (YS::CROWD_N_MU060), and
 *   one Anti form helper.
 * What it does in the game: CROWD_N_MU060 / Create build the crowd object and its crowd base;
 *   _OVR_appear spawns crowd members at the appear points (random setting, snapped to the ground,
 *   facing away from the spawner); MakeBow makes the members inside a box bow; a static init sets
 *   two position records. YS::ANTI_FORM::IsFinal is true when Sora's Anti form has reached its
 *   final state (form status plus saved form data).
 * Globals: saveram_battle, ys_crowd_n_mu060_vtable.
 */
#include "../common/types.h"
#include "../tozawa/cmenu_top.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "tiny_auto80_solver_structs.hpp"
#include "../tozawa/menu_sound.hpp"

// 001d63a8 (from src/anon/batch_w1262.cpp)
namespace n001d63a8 {
s32 func_001a3570(u32) asm("func_001a3570");
s32 YS__SACRIFICE__GetFormStatus(u32) asm("YS__SACRIFICE__GetFormStatus");
s32 func_00181500(u32) asm("func_00181500");
u8* func_001b90c8(u32) asm("func_001b90c8");
u8* YS__SAVERAM_BATTLE__get_formram(void *, u32) asm("YS__SAVERAM_BATTLE__get_formram");
f32 func_002f8b30(f32, f32) asm("func_002f8b30");
extern u8 saveram_battle[] asm("saveram_battle");
extern u8 *ys_pref_player asm("ys_pref_player");
extern u32 rand_state asm("rand_state");
// Returns nonzero if Sora's Anti form has reached its final state, using the form status
// and the saved form data.
s32 YS__ANTI_FORM__IsFinal(u8 *a0) asm("YS__ANTI_FORM__IsFinal");
s32 YS__ANTI_FORM__IsFinal(u8 *a0)
{
  float new_var;
  u8 *q;
  u8 *g;
  f32 f;
  f32 lim;
  f32 r;
  if (func_001a3570(29) > 0)
  {
    return 0;
  }
  if (YS__SACRIFICE__GetFormStatus(5) != 0)
  {
    return 0;
  }
  if (func_00181500(0x4842) == 0)
  {
    return 0;
  }
  q = func_001b90c8(5);
  if ((*((u8 **) (a0 + 1164)))[433] < q[28])
  {
    return 0;
  }
  q = YS__SAVERAM_BATTLE__get_formram(saveram_battle, 5);
  g = ys_pref_player;
  new_var = 100.0f;
  f = (*((f32 *) (g + 152))) * func_002f8b30(*((f32 *) (g + 156)), (f32) (*((s32 *) (q + 4))));
  lim = *((f32 *) (ys_pref_player + 160));
  if (lim < f)
  {
    f = lim;
  }
  rand_state *= 0x10dcd;
  r = ((f32) rand_state) * 2.3283064365386963e-10f;
  (*((s32 *) (q + 4)))++;
  r = r * new_var;
  if (f <= r)
  {
    return 0;
  }
  *((s32 *) (q + 4)) = 0;
  return 1;
}
} // n001d63a8

// 001d64f8 (never written before)
namespace n001d64f8 {
void YS__CROWD_EVENT__CROWD_EVENT_base(u8* p) asm("YS__CROWD_EVENT__CROWD_EVENT_base");
extern u8 D_01d5ba78[] asm("D_01d5ba78");
extern u8 ys_crowd_n_mu060_vtable[] asm("ys_crowd_n_mu060_vtable");
// Builds the crowd event object of the mu060 scene (mu: probably Land of Dragons).
void func_001d64f8(u8* p) asm("func_001d64f8");
void func_001d64f8(u8* p) {
    YS__CROWD_EVENT__CROWD_EVENT_base(p);
    *(u8**)p = ys_crowd_n_mu060_vtable;
    *(u8**)(p + 2552) = D_01d5ba78;
}
} // n001d64f8

// 001d6538 (from src/anon/batch_w20.cpp)
namespace n001d6538 {
void YS__CROWD_EVENT__CROWD_EVENT_base(void*) asm("YS__CROWD_EVENT__CROWD_EVENT_base");
extern void* D_01d5ba78[] asm("D_01d5ba78");
extern void* ys_crowd_n_mu060_vtable[] asm("ys_crowd_n_mu060_vtable");
// Builds the crowd event object of the mu060 scene (mu: probably Land of Dragons).
void YS__CROWD_N_MU060__CROWD_N_MU060(void** p) asm("YS__CROWD_N_MU060__CROWD_N_MU060");
void YS__CROWD_N_MU060__CROWD_N_MU060(void** p) {
    YS__CROWD_EVENT__CROWD_EVENT_base(p);
    *p = ys_crowd_n_mu060_vtable;
    *(void**)((u8*)p + 0x9f8) = D_01d5ba78;
}
} // n001d6538

// 001d6578 (from src/anon/auto80_199_queue.cpp)
namespace n001d6578 {
// Creates the MU060 crowd object and its crowd base.
u32 YS__CROWD_N_MU060__Create(u32 a0, u32 a1, f32 a2) asm("YS__CROWD_N_MU060__Create");
u32 YS__CROWD_N_MU060__Create(u32 a0, u32 a1, f32 a2) {
    f32 f20 = a2;
    u32 s19 = a1;
    u32 s18 = a0;
    u32 s17 = YS__CROWDOBJ__Create(a0, 0, 6000);
    u32 result = func_001050d8(2560);
    YS__CROWD_N_MU060__CROWD_N_MU060(result, s17, s18, s19, f20);
    return result;
}
} // n001d6578

// 001d65f8 (from src/anon/batch_w1948.cpp)
namespace n001d65f8 {
struct V1d65f8 {
    f32 x, y, z, w;
    V1d65f8() {}
    V1d65f8& operator=(const V1d65f8& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
void YS__BG__GetGroundPos(unsigned int, unsigned int, unsigned int, float, float) asm("YS__BG__GetGroundPos");
static inline V1d65f8 sub_1d65f8(const V1d65f8& a, const V1d65f8& b) {
    V1d65f8 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
        : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
extern u32 rand_state asm("rand_state");
static inline s32 rnd_1d65f8(s32 n) {
    rand_state = rand_state * 0x10dcd;
    return ((u64)rand_state * n) >> 32;
}
struct O1d65f8 { u8 p0[64]; V1d65f8 v40; u8 p50[4]; void* cb; void* owner; u8 p5c[4]; };
struct T1d65f8 { u8 p0[2548]; T1d65f8* p9f4; };
V1d65f8* YS__OBJ__get_pos(void*) asm("YS__OBJ__get_pos");
void copy_2quads_and_ratio(void*, V1d65f8*, void*, void*) asm("copy_2quads_and_ratio");
s32 YS__MASSOBJ__APPEAR_ITER__exec(void*, V1d65f8*, s32) asm("YS__MASSOBJ__APPEAR_ITER__exec");
O1d65f8* YS__SIZEBLOCK__alloc(void*, s32, void*) asm("YS__SIZEBLOCK__alloc");
void YS__CROWDEFFECT__CROWDEFFECT(O1d65f8*, T1d65f8*, V1d65f8*, V1d65f8*) asm("YS__CROWDEFFECT__CROWDEFFECT");
void func_001ce618(void) asm("func_001ce618");
extern V1d65f8 D_01d5ba78 asm("D_01d5ba78");
extern V1d65f8 D_01d5ba88 asm("D_01d5ba88");
// Crowd appear callback (Mu060): for each spawn point from the appear iterator, picks
// one of two random settings, snaps the point to the ground and allocates a crowd effect
// object there, aimed away from the spawner.
void YS__CROWD_N_MU060___OVR_appear(T1d65f8* self, void* a, void* b) asm("YS__CROWD_N_MU060___OVR_appear");
void YS__CROWD_N_MU060___OVR_appear(T1d65f8* self, void* a, void* b) {
    u8 obj[80];
    V1d65f8 v;
    copy_2quads_and_ratio(obj, YS__OBJ__get_pos(self), a, b);
    T1d65f8* s = self->p9f4->p9f4;
    while (YS__MASSOBJ__APPEAR_ITER__exec(obj, &v, 1)) {
    V1d65f8* sel = rnd_1d65f8(2) == 0 ? &D_01d5ba78 : &D_01d5ba88;
    YS__BG__GetGroundPos((u32)&v, (u32)&v, 4, 1000.0f, 200.0f);
    v.y -= sel->z;
    O1d65f8* o = YS__SIZEBLOCK__alloc((u8*)s + 20, 96, __builtin_return_address(0));
    YS__CROWDEFFECT__CROWDEFFECT(o, s, &v, sel);
    o->v40 = sub_1d65f8(v, *YS__OBJ__get_pos(self));
    o->v40.w = 1.0f;
    o->owner = self;
    o->cb = (void*)func_001ce618;
    }
}
} // n001d65f8

// 001d6790 (from src/anon/batch_w83.cpp)
namespace n001d6790 {
struct Trig { f32 x, y, z; u8 pad[8]; u8 cnt; u8 pad2[2]; u8 flag; u8 pad3[68]; s32* ref; };
void* func_0016e920(s32) asm("func_0016e920");
u8* YS__CROWDOBJ__Search(void*) asm("YS__CROWDOBJ__Search");
Trig* func_001c16f0(void*, Trig*) asm("func_001c16f0");
// Crowd (mu060 scene): bows the crowd members that are inside the given box.
void YS__CROWD_N_MU060__MakeBow(f32* box) asm("YS__CROWD_N_MU060__MakeBow");
void YS__CROWD_N_MU060__MakeBow(f32* box) {
    void* list = *(void**)(YS__CROWDOBJ__Search(func_0016e920(2120)) + 2548);
    Trig* it = 0;
    while ((it = func_001c16f0(list, it))) {
        if (it->cnt != *it->ref) continue;
        if (box[0] <= it->x && it->x <= box[3] && box[2] <= it->z && it->z <= box[5]) {
            it->flag = 0;
            it->cnt++;
        }
    }
}
} // n001d6790

// 001d6850 (from src/anon/batch_w1672.cpp)
namespace n001d6850 {
struct W3w1672 { u32 a; u32 b; f32 c; };
extern W3w1672 D_01d5ba78 asm("D_01d5ba78");
extern W3w1672 D_01d5ba88 asm("D_01d5ba88");
// Static init: sets two global records to (0, 0, 108.8) and (3, 0, 112.0) when called for unit
// init.
void wt_001d6850(u32 a, u32 b, u32, u32) asm("_Z35unit_001d63a8__static_init_destructjjjj");
void wt_001d6850(u32 a, u32 b, u32, u32) {
    if (b == 0xffff && a == 1) {
        D_01d5ba78.a = 0;
        D_01d5ba78.b = 0;
        D_01d5ba78.c = 108.8f;
    }
    if (b == 0xffff && a == 1) {
        D_01d5ba88.a = 3;
        D_01d5ba88.b = 0;
        D_01d5ba88.c = 112.0f;
    }
}
} // n001d6850

// 001d68c0 (from src/anon/tiny_wrappers_more.cpp)
namespace n001d68c0 {
u32 unit_001d63a8__static_init_destruct(u32, u32, u32, u32) asm("unit_001d63a8__static_init_destruct");
u32 YS__CROWD_N_MU060__static_init(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__CROWD_N_MU060__static_init");
u32 YS__CROWD_N_MU060__static_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    return unit_001d63a8__static_init_destruct(0x00000001u, 0x0000ffffu, a2, a3);
}
} // n001d68c0
