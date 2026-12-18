/*
 * System overview: the level-up info window (dk::LEVELUP_INFO) and point light colour and falloff
 *   helpers.
 * What it does in the game: when a character or a summon levels up, an entry with its messages and
 *   values is queued in a ring buffer and shown in turn; the window can be turned off. The point
 *   light helpers set a light's falloff and colour index.
 * Main functions: dk::LEVELUP_INFO::openChara, openSummon, pushRequest, off,
 *   levelup_info_push_ring_request, pointlight_set_attenuation, pointlight_calc_attenuation,
 *   pointlight_set_color_index, rgba_to_vec4_normalized.
 * Globals: dk_levelup_info_instance, pointlight_src.
 * Connections: the point lights in unit_00153678.cpp.
 */
// Linked unit 0x00153158-0x00153678 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../tozawa/cmenu_top.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../harata/libdk/information.hpp"
inline void* operator new(unsigned int, void* p) { return p; }
inline void* operator new[](unsigned int, void* p) { return p; }

// 00153158 (was src/anon/batch_w2369.cpp)
namespace n00153158 {
struct CallSub { f32 a; u32 b; u32 c; u32 d; u32 e; };
struct CallMgr { u8 pad[24]; CallSub s0; u8 pad2[9644 - 44]; CallSub s1; u8 pad3[12064 - 9664]; CallSub s2; };
extern u32 dk_levelup_info_instance asm("dk_levelup_info_instance");
// CallMgr*, kept as an integer (it is reloaded after the u32 stores)
// The m-relative stores go through a pointer cast (*(T*)&m->sN.f): as plain member stores gcc
// treats them as not aliasing dk_levelup_info_instance and stops reloading it.
void dk__Obj2D__hideGroup(s32) asm("dk__Obj2D__hideGroup");
void dk__Obj2D__leaveGroup(s32) asm("dk__Obj2D__leaveGroup");
/*TARGET 00153158*/
// Reset three sub-records of the manager and set bit 0 of each one's c word.
void dk__LEVELUP_INFO__off(void) asm("_Z21dk__LEVELUP_INFO__offv");
// Reset three sub-records of the manager and set bit 0 of each one's c word.
void dk__LEVELUP_INFO__off(void) {
    dk__Obj2D__hideGroup(14);
    dk__Obj2D__leaveGroup(14);
    {
        CallMgr* m = (CallMgr*)dk_levelup_info_instance;
        CallSub* s = &m->s0;
        *(f32*)&m->s0.a = 0;
        s->b = 0;
        *(u32*)&m->s0.c = 0;
        s->d = 0;
        s->c |= 1;
        *(u32*)&m->s0.e = 0;
    }
    {
        CallMgr* m = (CallMgr*)dk_levelup_info_instance;
        CallSub* s = &m->s1;
        *(f32*)&m->s1.a = 0;
        s->b = 0;
        *(u32*)&m->s1.c = 0;
        s->d = 0;
        s->c |= 1;
        *(u32*)&m->s1.e = 0;
    }
    {
        CallMgr* m = (CallMgr*)dk_levelup_info_instance;
        CallSub* s = &m->s2;
        *(f32*)&m->s2.a = 0;
        s->b = 0;
        *(u32*)&m->s2.c = 0;
        s->d = 0;
        s->c |= 1;
        *(u32*)&m->s2.e = 0;
    }
}
}  // namespace n00153158

// 001531f8 (was src/anon/perm_001531f8.cpp)
namespace n001531f8 {
typedef unsigned char u8;
typedef signed int s32;
struct M64
{
  u8 d[64];
};
struct Ent
{
  u8 pad[0x1c4];
  s32 p2;
  s32 a0;
  s32 z;
  s32 a3;
  s32 a4;
  M64 m1;
  M64 m2;
  u8 pad2[0x258 - 0x258];
};
struct Q
{
  s32 head;
  s32 tail;
  Ent e[16];
};
struct Mgr
{
  u8 pad[0x24];
  Q q;
};
extern Mgr *dk_levelup_info_instance asm("dk_levelup_info_instance");
void func_00192c90(s32, M64 *) asm("_ZNK2YS7MESSAGE3dupEPc");
void func_00192b30(s32) asm("_ZNK2YS7MESSAGE8get_sizeEv");
inline int inline_fn(s32 arg0, Q *arg1)
{
  return ((arg0 - arg1->tail) + 16) % 16;
}
// Queues a level-up info entry (character `a0`, messages `a1` and `a2`, values `a3` and
// `a4`) in the 16-entry display queue, if there is room.
/*TARGET 001531f8*/
void dk__LEVELUP_INFO__openChara(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4) asm("dk__LEVELUP_INFO__openChara");
void dk__LEVELUP_INFO__openChara(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4)
{
  Q *q = &dk_levelup_info_instance->q;
  s32 h = q->head;
  if (inline_fn(h, q) < 15)
  {
    q->head = (h + 1) % 16;
    Ent *e = &q->e[h];
    func_00192c90(a1, &e->m1);
    func_00192b30(a1);
    if (a2)
    {
      func_00192c90(a2, &e->m2);
      func_00192b30(a2);
    }
    e->a4 = a4;
    e->a0 = a0;
    e->p2 = a2;
    e->a3 = a3;
    e->z = 0;
  }
}
}  // namespace n001531f8

// 00153310 (was src/anon/batch_w22.cpp)
namespace n00153310 {
// 0014d910: moved to src/anon/unit_0014d680.cpp

// --- 00153310
extern u8* dk_levelup_info_instance asm("dk_levelup_info_instance");
void ring16_push_matrices(u8*, u32, u32, u32, u32, u32, u32) asm("ring16_push_matrices");
/*TARGET 00153310*/
void levelup_info_push_ring_request(u32 a, u32 b, u32 c, u32 d, u32 e) asm("levelup_info_push_ring_request");
void levelup_info_push_ring_request(u32 a, u32 b, u32 c, u32 d, u32 e) {
    ring16_push_matrices(dk_levelup_info_instance + 24, 1, a, b, c, d, e);
}
}  // namespace n00153310

// 00153350 (was src/anon/perm_00153350.cpp)
namespace n00153350 {
typedef unsigned char u8;
typedef signed int s32;
struct M64
{
  u8 d[64];
};
struct Ent
{
  u8 pad[0x1c4];
  s32 p2;
  s32 a0;
  s32 z;
  s32 a3;
  s32 a4;
  M64 m1;
  M64 m2;
  u8 pad2[0x258 - 0x258];
};
struct Q
{
  s32 head;
  s32 tail;
  Ent e[4];
};
struct Mgr
{
  u8 pad[0x25b8];
  Q q;
};
extern Mgr *dk_levelup_info_instance asm("dk_levelup_info_instance");
void func_00192c90(s32, M64 *) asm("_ZNK2YS7MESSAGE3dupEPc");
void func_00192b30(s32) asm("_ZNK2YS7MESSAGE8get_sizeEv");
// Queues a level-up info message with its values.
/*TARGET 00153350*/
void dk__LEVELUP_INFO__pushRequest(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4) asm("dk__LEVELUP_INFO__pushRequest");
void dk__LEVELUP_INFO__pushRequest(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4)
{
  int new_var;
  Q *q = &dk_levelup_info_instance->q;
  s32 h = q->head;
  new_var = ((h - q->tail) + 4) % 4;
  if (new_var < 3)
  {
    q->head = (h + 1) % 4;
    Ent *e = &q->e[h];
    func_00192c90(a1, &e->m1);
    func_00192b30(a1);
    if (a2)
    {
      func_00192c90(a2, &e->m2);
      func_00192b30(a2);
    }
    e->a4 = a4;
    e->a0 = a0;
    e->p2 = a2;
    e->a3 = a3;
    e->z = 0;
  }
}
}  // namespace n00153350

// 00153468 (was src/anon/batch_w83.cpp)
namespace n00153468 {
struct Entry600 {
    u8 pad[452];
    s32 f452;
    s32 f456;
    s32 f460;
    s32 f464;
    s32 f468;
    char name[128];
};
struct Ring600 {
    s32 head;
    s32 tail;
    Entry600 e[4];
};
extern u8* dk_levelup_info_instance asm("dk_levelup_info_instance");
void func_00192c90(char*, char*) asm("func_00192c90");
void func_00192b30(char*) asm("func_00192b30");
/*TARGET 00153468*/
// Push an entry into a 4-slot ring buffer if there is room.
void dk__LEVELUP_INFO__openSummon(s32 a, char* name, s32 b) asm("dk__LEVELUP_INFO__openSummon");
// Push an entry into a 4-slot ring buffer if there is room.
void dk__LEVELUP_INFO__openSummon(s32 a, char* name, s32 b) {
    Ring600* r = (Ring600*)(dk_levelup_info_instance + 12076);
    s32 idx = r->head;
    s32 n = (idx - r->tail + 4) % 4;
    if (n < 3) {
        r->head = (idx + 1) % 4;
        Entry600* e = &r->e[idx];
        func_00192c90(name, e->name);
        func_00192b30(name);
        e->f456 = a;
        e->f464 = b;
        e->f452 = 0;
        e->f460 = 0;
        e->f468 = 0;
    }
}
}  // namespace n00153468

// 00153540 (was src/anon/batch_w38.cpp)
namespace n00153540 {
/*TARGET 00153540*/
// 0x00166808: definition moved into src/anon/unit_001664c0.cpp

// RGBA bytes to a float colour normalised by 255 (VU0).
void rgba_to_vec4_normalized(f32* v, u8 r, u8 g, u8 b, u8 a) asm("rgba_to_vec4_normalized");
// 0x00166808: definition moved into src/anon/unit_001664c0.cpp

// RGBA bytes to a float colour normalised by 255 (VU0).
void rgba_to_vec4_normalized(f32* v, u8 r, u8 g, u8 b, u8 a) {
    v[0] = r;
    v[1] = g;
    v[2] = b;
    v[3] = a;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyzw $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
                 : : "r"(v), "f"(255.0f) : "$8", "memory");
}
}  // namespace n00153540

// 001535b0 (was src/anon/batch_w23.cpp)
namespace n001535b0 {
// 0014a470: moved to src/anon/unit_00149fa8.cpp

struct E24 { u8 pad[20]; u8 a, b, c, d; };
extern E24* pointlight_src asm("pointlight_src");
void rgba_to_vec4_normalized(void*, u32, u32, u32, u32) asm("rgba_to_vec4_normalized");
/*TARGET 001535b0*/
void pointlight_set_color_index(u8* p, s32 i) asm("pointlight_set_color_index");
void pointlight_set_color_index(u8* p, s32 i) {
    E24* e = (E24*)(i * 24 + (u32)pointlight_src);
    rgba_to_vec4_normalized(p + 32, e->a, e->b, e->c, e->d);
}
}  // namespace n001535b0

// 001535f0 (was src/anon/tiny_auto80_queue.cpp)
namespace n001535f0 {
extern u32 pointlight_atten_const asm("pointlight_atten_const");
extern u32 pointlight_atten_linear asm("pointlight_atten_linear");
extern u32 pointlight_atten_quad asm("pointlight_atten_quad");
// Sets the point light falloff.
/*TARGET 001535f0*/
void pointlight_set_attenuation(f32 a0, f32 a1, f32 a2) asm("_Z26pointlight_set_attenuationfff");
void pointlight_set_attenuation(f32 a0, f32 a1, f32 a2) {
    *(f32*)&pointlight_atten_const = a0;
    *(f32*)&pointlight_atten_linear = a1;
    *(f32*)&pointlight_atten_quad = a2;
}
}  // namespace n001535f0

// 00153610 (was src/anon/batch_w36.cpp)
namespace n00153610 {
extern f32 pointlight_atten_const asm("pointlight_atten_const");
extern f32 pointlight_atten_linear asm("pointlight_atten_linear");
extern f32 pointlight_atten_quad asm("pointlight_atten_quad");
/*TARGET 00153610*/
// 0x00142208: definition moved into src/anon/unit_00141458.cpp

// 00149c40: moved to src/harata/libdk/area.cpp

f32 pointlight_calc_attenuation(f32 x) asm("pointlight_calc_attenuation");
// 0x00142208: definition moved into src/anon/unit_00141458.cpp

// 00149c40: moved to src/harata/libdk/area.cpp

f32 pointlight_calc_attenuation(f32 x) {
    f32 r = 1.0f / (pointlight_atten_const + pointlight_atten_linear * x + pointlight_atten_quad * x * x);
    if (1.0f < r) r = 1.0f;
    if (r < 0.0f) r = 0.0f;
    return r;
}
}  // namespace n00153610

