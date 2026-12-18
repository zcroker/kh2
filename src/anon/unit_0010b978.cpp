/*
 * System overview: the party member base class (kn::Friend).
 * What it does in the game: every ally (Donald, Goofy, world partners) is a Friend built from
 *   player data; it owns an object observer, hops, takes attack and item commands on a target, steps
 *   through the enemies it may attack, and releases its effects and magic on teardown.
 * Main functions: the kn::Friend constructors, Friend::getObjObserver, kn__Friend___OVR__destroy,
 *   startHop, setCommandAttack/setCommandItem, kn_friend_set_command_target,
 *   kn_friend_can_attack_target, eachEnemy, and an every-object walker (func_0010cd30).
 * Globals: kn_friend_vtable.
 * Connections: the friend personality AI (unit_00113fb0.cpp) sits on top of this class.
 */
// Linked unit 0x0010b978-0x0010cdc8 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "../tozawa/cmenu_top.hpp"
#include <stdarg.h>
#include "../naka/libkn/friend.hpp"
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
#include "../tozawa/menu_sound.hpp"
#include "../../src/common/types.h"
extern "C" float fabsf(float);
#include "tiny_auto80_solver_structs.hpp"
#include "unit_0010b978_friend.hpp"

// 0010b978 (was src/anon/batch_wcx2.cpp)
// shared by the functions below (was copied into each namespace)
struct VecD;
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));

namespace n0010b978 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct VA14 {
    f32 x, y, z, w;
    VA14& operator=(const VA14& s) { if (this != &s) QCOPY(this, &s); return *this; }
} __attribute__((aligned(16)));
static inline VA14 operator-(const VecD& a, const VecD& b)
{
    VA14 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                 : : "r"(&a), "r"(&b), "r"(&r) : "memory");
    return r;
}
// 0x00194a30: definition moved into src/anon/unit_00194790.cpp

// --------------------
// Player constructor body: sets up state, then creates the per-character controller.
struct Pair10b978 { u32 a; u32 b; };
struct Mdl10b978 { u8 pad[78]; u16 id; };
struct Pl10b978 {
    u32 vt; u32 f4; Mdl10b978* mdl; u8 pad0[2748 - 12]; u32 flags2; u8 pad1[2896 - 2752];
    s32 f2896; u32 f2900; u32 f2904; u32 f2908; void* ctl; Pair10b978 pair; s32 kind; s32 pad; u32 f2932;
    u32 f2936; u32 flags; u8 pad2[3120 - 2944]; u8 m3120[8]; u8 m3128[40]; u32 f3168; u32 f3172;
    u8 pad3[3280 - 3176]; s32 f3280; u32 f3284[7]; u8 pad4[3324 - 3312]; u32 f3324;
};
extern u8 kn_friend_vtable[] asm("kn_friend_vtable");
extern const Pair10b978 k_friend_normal_exec_pmf asm("k_friend_normal_exec_pmf");
extern const Pair10b978 k_friend_stitch_exec_pmf asm("k_friend_stitch_exec_pmf");
extern const Pair10b978 D_0036a450 asm("D_0036a450");
void YS__FRIEND__ctor_base__10b978(Pl10b978*) asm("YS__FRIEND__ctor_base");
void func_00190128__10b978(void*) asm("func_00190128");
void func_0017bf40__10b978(void*) asm("YS__COMMAND__clear");
void kn_friend_clear_action_history__10b978(Pl10b978*) asm("kn_friend_clear_action_history");
Pl10b978* func_0017df58__10b978(s32) asm("func_0017df58");
s32 func_0016a070__10b978(Pl10b978*) asm("func_0016a070");
void* func_001050d8__10b978(u32) asm("func_001050d8");
s32 check_2924_lt14__10b978(Pl10b978*) asm("check_2924_lt14");
void kn__FriendPersonality__linkActionParam__10b978(void*) asm("kn__FriendPersonality__linkActionParam");
void kn__Friend__disableFollowEnemy__10b978(Pl10b978*) asm("kn__Friend__disableFollowEnemy");
extern s32 D_00341800[] asm("D_00341800");
#define CTL10b978(fn) void fn##__10b978(void*, Pl10b978*, void*) asm(#fn);
CTL10b978(kn__FriendPersonality__FriendPersonality) CTL10b978(kn__Goofy__Goofy) CTL10b978(kn__Donald__Donald) CTL10b978(kn__Beast__Beast_2)
CTL10b978(kn__Sparrow__Sparrow_2) CTL10b978(kn__Mulan__Mulan) CTL10b978(kn__Aladdin__Aladdin_2) CTL10b978(kn__Auron__Auron_2)
CTL10b978(kn__Riku__Riku) CTL10b978(kn__Simba__Simba_2) CTL10b978(kn__Tron__Tron_2) CTL10b978(kn__Genie__Genie)
CTL10b978(kn__Stitch__Stitch) CTL10b978(kn__ChickenLittle__ChickenLittle) CTL10b978(kn__Tink__Tink_2) CTL10b978(kn__Peterpan__Peterpan)
CTL10b978(kn__Pin__Pin_2) CTL10b978(kn__Jack__Jack_2)
static inline void* Tab10b978(s32 k) { return (u8*)D_00341800 + D_00341800[k]; }
#define NEW10b978(sz, fn) { void* c = func_001050d8__10b978(sz); fn##__10b978(c, p, Tab10b978(p->kind)); p->ctl = c; }
#define NEW10b978(sz, fn) { void* c = func_001050d8__10b978(sz); fn##__10b978(c, p, Tab10b978(p->kind)); p->ctl = c; }
static inline void CtorM10b978(u8* m) { func_00190128__10b978(m + 8); func_0017bf40__10b978(m); }
// Second copy of the party member constructor (probably the other constructor
// variant); same setup as kn__Friend__Friend.
/*TARGET 0010b978*/
void kn__Friend__Friend_2(Pl10b978* p) asm("kn__Friend__Friend_2");
void kn__Friend__Friend_2(Pl10b978* p)
{
    YS__FRIEND__ctor_base__10b978(p);
    p->vt = (u32)kn_friend_vtable;
    CtorM10b978(p->m3120);
    p->f2896 = 0;
    p->pair.a = k_friend_normal_exec_pmf.a;
    p->pair.b = k_friend_normal_exec_pmf.b;
    p->flags = 0x10000000;
    p->f3280 = -1;
    p->f2900 = 0;
    p->f2904 = 0;
    p->f2908 = 0;
    p->f2936 = 0;
    p->f3168 = 0;
    p->f3172 = 0;
    kn_friend_clear_action_history__10b978(p);
    p->f3284[0] = 0; p->f3284[1] = 0; p->f3284[2] = 0; p->f3284[3] = 0;
    p->f3284[4] = 0; p->f3284[5] = 0; p->f3284[6] = 0;
    p->kind = 0;
    p->f3324 = 0;
    if (func_0017df58__10b978(0) == p) p->pad = 1;
    else if (func_0017df58__10b978(1) == p) p->pad = 2;
    s32 id = func_0016a070__10b978(p);
    p->ctl = 0;
    switch (id) {
    case 1: case 4: case 14:
        break;
    case 2:
        if (p->mdl->id == 18) p->kind = 12;
        else p->kind = 0;
        NEW10b978(20, kn__Donald__Donald)
        break;
    case 3:
        if (p->mdl->id == 21) p->kind = 13;
        else p->kind = 1;
        NEW10b978(48, kn__Goofy__Goofy)
        break;
    case 5: p->kind = 2; NEW10b978(20, kn__Auron__Auron_2) break;
    case 6: p->kind = 4; NEW10b978(20, kn__Mulan__Mulan) break;
    case 7: p->kind = 5; NEW10b978(20, kn__Aladdin__Aladdin_2) break;
    case 8: p->kind = 6; NEW10b978(20, kn__Sparrow__Sparrow_2) break;
    case 9: p->kind = 7; NEW10b978(20, kn__Beast__Beast_2) break;
    case 10: p->kind = 8; NEW10b978(20, kn__Jack__Jack_2) break;
    case 11: p->kind = 9; NEW10b978(20, kn__Simba__Simba_2) break;
    case 12: p->kind = 10; NEW10b978(20, kn__Tron__Tron_2) break;
    case 13: p->kind = 11; NEW10b978(20, kn__Riku__Riku) break;
    case 15: p->kind = 3; NEW10b978(20, kn__Pin__Pin_2) break;
    case 200: {
        p->kind = 14;
        void* c = func_001050d8__10b978(1936);
        kn__Stitch__Stitch__10b978(c, p, Tab10b978(p->kind));
        p->ctl = c;
        p->pair.a = k_friend_stitch_exec_pmf.a;
        p->pair.b = k_friend_stitch_exec_pmf.b;
        p->flags |= 2;
        break;
    }
    case 201: p->kind = 15; { void* c = func_001050d8__10b978(24); kn__Genie__Genie__10b978(c, p, Tab10b978(p->kind)); p->ctl = c; p->flags |= 0x800; } break;
    case 202: p->kind = 16; { void* c = func_001050d8__10b978(20); kn__Peterpan__Peterpan__10b978(c, p, Tab10b978(p->kind)); p->ctl = c; p->flags |= 0x800; } break;
    case 203: p->kind = 17; { void* c = func_001050d8__10b978(20); kn__Tink__Tink_2__10b978(c, p, Tab10b978(p->kind)); p->ctl = c; p->flags |= 0x802; } break;
    case 204: {
        p->kind = 18;
        void* c = func_001050d8__10b978(80);
        kn__ChickenLittle__ChickenLittle__10b978(c, p, Tab10b978(p->kind));
        p->ctl = c;
        p->pair.a = D_0036a450.a;
        p->pair.b = D_0036a450.b;
        kn__Friend__disableFollowEnemy__10b978(p);
        break;
    }
    default: {
        void* c = func_001050d8__10b978(20);
        kn__FriendPersonality__FriendPersonality__10b978(c, p, Tab10b978(0));
        p->ctl = c;
        break;
    }
    }
    if (check_2924_lt14__10b978(p)) p->flags2 |= 2;
    kn__FriendPersonality__linkActionParam__10b978(p->ctl);
}
}  // namespace n0010b978

// 0010c078 (was src/anon/batch_wcx2.cpp)
namespace n0010c078 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct VA14 {
    f32 x, y, z, w;
    VA14& operator=(const VA14& s) { if (this != &s) QCOPY(this, &s); return *this; }
} __attribute__((aligned(16)));
static inline VA14 operator-(const VecD& a, const VecD& b)
{
    VA14 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                 : : "r"(&a), "r"(&b), "r"(&r) : "memory");
    return r;
}
// --------------------
// Player constructor body: sets up state, then creates the per-character controller.
struct Pair10c078 { u32 a; u32 b; };
struct Mdl10c078 { u8 pad[78]; u16 id; };
struct Pl10c078 {
    u32 vt; u32 f4; Mdl10c078* mdl; u8 pad0[2748 - 12]; u32 flags2; u8 pad1[2896 - 2752];
    s32 f2896; u32 f2900; u32 f2904; u32 f2908; void* ctl; Pair10c078 pair; s32 kind; s32 pad; u32 f2932;
    u32 f2936; u32 flags; u8 pad2[3120 - 2944]; u8 m3120[8]; u8 m3128[40]; u32 f3168; u32 f3172;
    u8 pad3[3280 - 3176]; s32 f3280; u32 f3284[7]; u8 pad4[3324 - 3312]; u32 f3324;
};
extern u8 kn_friend_vtable[] asm("kn_friend_vtable");
extern const Pair10c078 D_0036a440_x11763 asm("k_friend_normal_exec_pmf");
extern const Pair10c078 D_0036a448_x11764 asm("k_friend_stitch_exec_pmf");
extern const Pair10c078 D_0036a450_x11765 asm("D_0036a450");
void YS__FRIEND__ctor_base__10c078(Pl10c078*) asm("YS__FRIEND__ctor_base");
void func_00190128__10c078(void*) asm("func_00190128");
void func_0017bf40__10c078(void*) asm("YS__COMMAND__clear");
void kn_friend_clear_action_history__10c078(Pl10c078*) asm("kn_friend_clear_action_history");
Pl10c078* func_0017df58__10c078(s32) asm("func_0017df58");
s32 func_0016a070__10c078(Pl10c078*) asm("func_0016a070");
void* func_001050d8__10c078(u32) asm("func_001050d8");
s32 check_2924_lt14__10c078(Pl10c078*) asm("check_2924_lt14");
void kn__FriendPersonality__linkActionParam__10c078(void*) asm("kn__FriendPersonality__linkActionParam");
void kn__Friend__disableFollowEnemy__10c078(Pl10c078*) asm("kn__Friend__disableFollowEnemy");
extern s32 D_00341800[] asm("D_00341800");
#define CTL10c078(fn) void fn##__10c078(void*, Pl10c078*, void*) asm(#fn);
CTL10c078(kn__FriendPersonality__FriendPersonality) CTL10c078(kn__Goofy__Goofy) CTL10c078(kn__Donald__Donald) CTL10c078(kn__Beast__Beast_2)
CTL10c078(kn__Sparrow__Sparrow_2) CTL10c078(kn__Mulan__Mulan) CTL10c078(kn__Aladdin__Aladdin_2) CTL10c078(kn__Auron__Auron_2)
CTL10c078(kn__Riku__Riku) CTL10c078(kn__Simba__Simba_2) CTL10c078(kn__Tron__Tron_2) CTL10c078(kn__Genie__Genie)
CTL10c078(kn__Stitch__Stitch) CTL10c078(kn__ChickenLittle__ChickenLittle) CTL10c078(kn__Tink__Tink_2) CTL10c078(kn__Peterpan__Peterpan)
CTL10c078(kn__Pin__Pin_2) CTL10c078(kn__Jack__Jack_2)
static inline void* Tab10c078(s32 k) { return (u8*)D_00341800 + D_00341800[k]; }
#define NEW10c078(sz, fn) { void* c = func_001050d8__10c078(sz); fn##__10c078(c, p, Tab10c078(p->kind)); p->ctl = c; }
static inline void CtorM10c078(u8* m) { func_00190128__10c078(m + 8); func_0017bf40__10c078(m); }
// Constructor of a party member (kn::Friend) from player data `p`: sets up the
// base object, action history and model, and creates the world-specific
// helper object (Stitch, Genie, Peter Pan and the rest).
/*TARGET 0010c078*/
void kn__Friend__Friend(Pl10c078* p) asm("kn__Friend__Friend");
void kn__Friend__Friend(Pl10c078* p)
{
    YS__FRIEND__ctor_base__10c078(p);
    p->vt = (u32)kn_friend_vtable;
    CtorM10c078(p->m3120);
    p->f2896 = 0;
    p->pair.a = D_0036a440_x11763.a;
    p->pair.b = D_0036a440_x11763.b;
    p->flags = 0x10000000;
    p->f3280 = -1;
    p->f2900 = 0;
    p->f2904 = 0;
    p->f2908 = 0;
    p->f2936 = 0;
    p->f3168 = 0;
    p->f3172 = 0;
    kn_friend_clear_action_history__10c078(p);
    p->f3284[0] = 0; p->f3284[1] = 0; p->f3284[2] = 0; p->f3284[3] = 0;
    p->f3284[4] = 0; p->f3284[5] = 0; p->f3284[6] = 0;
    p->kind = 0;
    p->f3324 = 0;
    if (func_0017df58__10c078(0) == p) p->pad = 1;
    else if (func_0017df58__10c078(1) == p) p->pad = 2;
    s32 id = func_0016a070__10c078(p);
    p->ctl = 0;
    switch (id) {
    case 1: case 4: case 14:
        break;
    case 2:
        if (p->mdl->id == 18) p->kind = 12;
        else p->kind = 0;
        NEW10c078(20, kn__Donald__Donald)
        break;
    case 3:
        if (p->mdl->id == 21) p->kind = 13;
        else p->kind = 1;
        NEW10c078(48, kn__Goofy__Goofy)
        break;
    case 5: p->kind = 2; NEW10c078(20, kn__Auron__Auron_2) break;
    case 6: p->kind = 4; NEW10c078(20, kn__Mulan__Mulan) break;
    case 7: p->kind = 5; NEW10c078(20, kn__Aladdin__Aladdin_2) break;
    case 8: p->kind = 6; NEW10c078(20, kn__Sparrow__Sparrow_2) break;
    case 9: p->kind = 7; NEW10c078(20, kn__Beast__Beast_2) break;
    case 10: p->kind = 8; NEW10c078(20, kn__Jack__Jack_2) break;
    case 11: p->kind = 9; NEW10c078(20, kn__Simba__Simba_2) break;
    case 12: p->kind = 10; NEW10c078(20, kn__Tron__Tron_2) break;
    case 13: p->kind = 11; NEW10c078(20, kn__Riku__Riku) break;
    case 15: p->kind = 3; NEW10c078(20, kn__Pin__Pin_2) break;
    case 200: {
        p->kind = 14;
        void* c = func_001050d8__10c078(1936);
        kn__Stitch__Stitch__10c078(c, p, Tab10c078(p->kind));
        p->ctl = c;
        p->pair.a = D_0036a448_x11764.a;
        p->pair.b = D_0036a448_x11764.b;
        p->flags |= 2;
        break;
    }
    case 201: p->kind = 15; { void* c = func_001050d8__10c078(24); kn__Genie__Genie__10c078(c, p, Tab10c078(p->kind)); p->ctl = c; p->flags |= 0x800; } break;
    case 202: p->kind = 16; { void* c = func_001050d8__10c078(20); kn__Peterpan__Peterpan__10c078(c, p, Tab10c078(p->kind)); p->ctl = c; p->flags |= 0x800; } break;
    case 203: p->kind = 17; { void* c = func_001050d8__10c078(20); kn__Tink__Tink_2__10c078(c, p, Tab10c078(p->kind)); p->ctl = c; p->flags |= 0x802; } break;
    case 204: {
        p->kind = 18;
        void* c = func_001050d8__10c078(80);
        kn__ChickenLittle__ChickenLittle__10c078(c, p, Tab10c078(p->kind));
        p->ctl = c;
        p->pair.a = D_0036a450_x11765.a;
        p->pair.b = D_0036a450_x11765.b;
        kn__Friend__disableFollowEnemy__10c078(p);
        break;
    }
    default: {
        void* c = func_001050d8__10c078(20);
        kn__FriendPersonality__FriendPersonality__10c078(c, p, Tab10c078(0));
        p->ctl = c;
        break;
    }
    }
    if (check_2924_lt14__10c078(p)) p->flags2 |= 2;
    kn__FriendPersonality__linkActionParam__10c078(p->ctl);
}
}  // namespace n0010c078

// 0010c778 (was src/naka/libkn/friend.cpp)
namespace kn { // method 0010c778
extern void ObjObserver_Create(void*) asm("_ZN2kn11ObjObserver6CreateEPPS0_");
class Friend;
// Party member: returns the object observer of this friend, creating it on first use.
/*TARGET 0010c778*/
u32 Friend::getObjObserver() {
    FriendObj10b978* f = reinterpret_cast<FriendObj10b978*>(this);
    u32 objObserver = f->obj_observer;
    if (objObserver == 0u) {
        ObjObserver_Create(&f->obj_observer);
        objObserver = f->obj_observer;
    }
    return objObserver;
}
}  // kn

// 0010c7b0 (was src/anon/batch_w21.cpp)
namespace n0010c7b0 {
void kn__EffectObserver__Create(void*) asm("kn__EffectObserver__Create");
/*TARGET 0010c7b0*/
// 001050d8: moved to src/common/area.cpp

u32 kn__Friend__getEffectObserver(u8* p) asm("kn__Friend__getEffectObserver");
// 001050d8: moved to src/common/area.cpp

u32 kn__Friend__getEffectObserver(u8* p) {  // obj_get_sub_lazy
    FriendObj10b978* f = (FriendObj10b978*)p;
    if (f->effect_observer == 0) kn__EffectObserver__Create(&f->effect_observer);
    return f->effect_observer;
}
}  // namespace n0010c7b0

// 0010c7e8 (was src/naka/libkn/friend.cpp)
namespace kn { // method 0010c7e8
class Friend;
/*TARGET 0010c7e8*/
s32 Friend::getPersonality() { return reinterpret_cast<FriendLayout*>(this)->personality; }
}  // kn

// 0010c7f0 (was src/anon/batch_w22.cpp)
namespace n0010c7f0 {
// 00104da0: moved to src/common/area.cpp

// --- 0010c7f0
void YS__FRIEND___OVR_initialize(void*) asm("YS__FRIEND___OVR_initialize");
typedef void (*VFn)(void*);
// Party member start-up: runs the base start-up, then starts its personality.
/*TARGET 0010c7f0*/
void kn__Friend___OVR_initialize(u8* p) asm("kn__Friend___OVR_initialize");
void kn__Friend___OVR_initialize(u8* p) {
    YS__FRIEND___OVR_initialize(p);
    void* o = ((FriendObj10b978*)p)->field_b60;
    (*(VFn*)((*(u8**)o) + 20))(o);
}
}  // namespace n0010c7f0

// 0010c828 (was src/anon/batch_w1.cpp)
namespace n0010c828 {
/*TARGET 0010c828*/
// Virtual call: slot 6 of the object held at +0xb60.
void func_0010c828(u8* p) asm("func_0010c828");
// Virtual call: slot 6 of the object held at +0xb60.
void func_0010c828(u8* p) {
    void* o = ((FriendObj10b978*)p)->field_b60;
    (*(void (**)(void*))(*(u8**)o + 24))(o);
}
}  // namespace n0010c828

// 0010c850 (was src/anon/auto80_199_queue.cpp)
namespace n0010c850 {
/*TARGET 0010c850*/
// 0010a580: moved to src/anon/unit_00109c30.cpp

void kn__Friend___OVR__destroy(u8* a0) asm("_Z25kn__Friend___OVR__destroyPh");
// 0010a580: moved to src/anon/unit_00109c30.cpp

// The observers' vtables: slot 1 (+4) is called on destroy.
struct ObsVt10b978 { u32 slot_0; u32 slot_4; };
// Destroys a party member's overlay data: releases its effect and object observers and
// its extra slot, then calls the shared friend overlay destroy.
void kn__Friend___OVR__destroy(u8* a0) {
    u8* s0 = a0;
    FriendObj10b978* f = (FriendObj10b978*)s0;

    u32 p = (u32)f->obj_observer;
    if (p != 0) {
        u32 vtbl = *(u32*)p;
        u32 fn = ((ObsVt10b978*)vtbl)->slot_4;
        ((void (*)(u32))fn)(p);
        f->obj_observer = 0;
    }

    p = (u32)f->effect_observer;
    if (p != 0) {
        u32 vtbl = *(u32*)p;
        u32 fn = ((ObsVt10b978*)vtbl)->slot_4;
        ((void (*)(u32))fn)(p);
        f->effect_observer = 0;
    }

    p = (u32)f->field_b60;
    if (p != 0) {
        u32 vtbl = *(u32*)p;
        u32 fn = ((ObsVt10b978*)vtbl)->slot_4;
        ((void (*)(u32))fn)(p);
        f->field_b60 = 0;
    }

    YS__FRIEND___OVR__destroy(s0);
}
}  // namespace n0010c850

// 0010c8d8 (was gap, never written)
namespace n0010c8d8 {
struct C; struct CVt { void* f0; void* f4; void (*f8)(C*); void (*f12)(C*, u8*); };
struct C { CVt* vt; };
void YS__MAGIC__Delete(u32) asm("YS__MAGIC__Delete");
void area_free(u32) asm("_ZN4AREA4FreeEPv");
void YS__FRIEND___OVR_force_destroy(u8*) asm("YS__FRIEND___OVR_force_destroy");
// Ally teardown: notifies its controller, deletes its magic and frees its area buffer, then forces the override
// state off.
void func_0010c8d8(u8* p) asm("func_0010c8d8");
void func_0010c8d8(u8* p) {
    FriendObj10b978* f = (FriendObj10b978*)p;
    C* c = (C*)f->field_b60;
    c->vt->f8(c);
    if (f->magic) { YS__MAGIC__Delete(f->magic); f->magic = 0; }
    if (f->area_buf) { area_free(f->area_buf); f->area_buf = 0; }
    YS__FRIEND___OVR_force_destroy(p);
}
}

// 0010c940 (was src/anon/batch_w67.cpp)
namespace n0010c940 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
#define QCOPYN(d, s) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(d), "r"(s) : "$8", "memory")
// 16-byte aligned vector: copy-construct = quadword copy, assignment skips self.
struct Vec4 {
    f32 x, y, z, w;
    Vec4() {}
    Vec4(const Vec4& o) { QCOPYN(this, &o); }
    Vec4& operator=(const Vec4& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
void YS__OBJ__prepare_jump(void*, Vec4) asm("YS__OBJ__prepare_jump");
void YS__MOTION__start_2(void*, s32, f32, f32) asm("YS__MOTION__start_2");
// The friend's personality controller (ctl): the word at +4 is its state.
struct Ctl10b978 { u32 field_0; s32 state; };
static inline bool stateIsOne(u8* c) { return ((Ctl10b978*)c)->state == 1; }
/*TARGET 0010c940*/
// 0010c940
void kn__Friend__jump(u8* p, s32 n, f32 t) asm("kn__Friend__jump");
// 0010c940
void kn__Friend__jump(u8* p, s32 n, f32 t)
{
    FriendObj10b978* f = (FriendObj10b978*)p;
    u8* c = f->ctl;
    if (c && stateIsOne(c)) return;
    f32 m = f->jump_height;
    if (m < t) t = m;
    Vec4 v;
    v = *(Vec4*)f->movement;
    v.y = t;
    YS__OBJ__prepare_jump(p, v);
    YS__MOTION__start_2(f->motion, n, 0.0f, 0.0f);
    f->jump_fall_motion = n + 1;
    f->jump_land_motion = n + 2;
    f->flags_108 |= 0x10000;
}
}  // namespace n0010c940

// 0010c9f8 (was src/anon/batch_w91.cpp)
namespace n0010c9f8 {
// 16-byte vector whose copy constructor is a 128-bit lq/sq (used for by-value passing).
struct Vc {
    f32 x, y, z, w;
    Vc() {}
    Vc(const Vc& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
} __attribute__((aligned(16)));
// --- 0010c9f8
// Sets a direction vector from a yaw (degrees, relative to the current one) and resets motion.
f32 sinf(f32) asm("sinf");
f32 cosf(f32) asm("cosf");
void YS__OBJ__prepare_hop(u8*, Vc, f32, f32) asm("YS__OBJ__prepare_hop");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");
// Party member hop: jumps in direction `a` degrees from its facing with the given height
// and speed, using the hop motions.
/*TARGET 0010c9f8*/
void kn__Friend__startHop(u8* p, f32 a, f32 b, f32 c, f32 d, f32 e) asm("kn__Friend__startHop");
void kn__Friend__startHop(u8* p, f32 a, f32 b, f32 c, f32 d, f32 e) {
    FriendObj10b978* f = (FriendObj10b978*)p;
    a = f->yaw + a * 0.017453292f;
    Vc v;
    v.x = sinf(a);
    v.z = cosf(a);
    v.y = b;
    v.w = c;
    YS__OBJ__prepare_hop(p, v, e, d);
    YS__MOTION__start_2(f->motion, 3, 0.0f, 0.0f);
    f->jump_fall_motion = 4;
    f->jump_land_motion = 5;
}
}  // namespace n0010c9f8

// 0010cac8 (was src/anon/tiny_auto80_queue.cpp)
namespace n0010cac8 {
// Ally: queues a command value and time, and sets its command flag.
/*TARGET 0010cac8*/
void set_bit_and_fields(u8* a0, u32 a1, f32 f12) asm("_Z18set_bit_and_fieldsPhjf");
void set_bit_and_fields(u8* a0, u32 a1, f32 f12) {  // set_bit_and_fields
    FriendObj10b978* f = (FriendObj10b978*)a0;
    u64 t6 = *(u64*)&f->command_kind;
    u64 t7 = ((u64)1) << 33;
    f->field_c50 = a1;
    t6 |= t7;
    f->field_c4c = f12;
    *(u64*)&f->command_kind = t6;
}
}  // namespace n0010cac8

// 0010cae8 (was src/anon/batch_w2031_nsa.cpp)
namespace n0010cae8 {
struct W2031_V5 { s32 v[5]; };
/*TARGET 0010cae8*/
void kn__Friend__setCommandAttack(u8* a0, u8* a1) asm("kn__Friend__setCommandAttack");
// Command attack data: the word at +8 is tested, then its low byte is kept.
struct CmdAtk10b978 { u32 field_0; u32 field_4; union { s32 field_8; u8 field_8_b; }; };
// Ally: sets an attack command on its current target.
void kn__Friend__setCommandAttack(u8* a0, u8* a1) {
    FriendObj10b978* f = (FriendObj10b978*)a0;
    f->command_kind = 1;
    f->cmd_target = f->target;
    f->field_b78 = 0;
    f->cmd_atk = a1;
    if (f->sheet_s != 0 && ((CmdAtk10b978*)a1)->field_8 != 0) f->field_c35 = ((CmdAtk10b978*)a1)->field_8_b;
    else f->field_c35 = 0;
}
}  // namespace n0010cae8

// 0010cb50 (was src/anon/auto80_199_queue.cpp)
namespace n0010cb50 {
// Gives an ally a command target: stores the command and switches its target to `a2`.
/*TARGET 0010cb50*/
void kn_friend_set_command_target(FriendObj10b978* a0, s32 a1, u32 a2) asm("_Z28kn_friend_set_command_targetPhij");
void kn_friend_set_command_target(FriendObj10b978* a0, s32 a1, u32 a2) {
    FriendObj10b978* f = a0;
    YsTarget* p = &f->target;
    if (a2 == 0) {
        return;
    }
    f->field_c32 = (s16)a1;
    f->field_b78 = 0;
    f->field_c35 = 0;
    f->command_kind = 2;
    if (f->target.obj != a2) {
        func_00190878(p, a2, 0);
    }
    f->cmd_target = f->target;
}
}  // namespace n0010cb50

// 0010cbc8 (was src/anon/batch_w1773.cpp)
namespace n0010cbc8 {
/* 0010cbc8 */
void YS_TARGET_set_obj(void* t, void* o, s32) asm("_ZN2YS6TARGET7set_objEPNS_3OBJEi");
void* YS_ITEM_GetCommandElem(s32) asm("_ZN2YS4ITEM14GetCommandElemEi");
void YS__PARTY__exec_item(void*, void*, void*, s32) asm("YS__PARTY__exec_item");
// Gives an ally an item command to use on an object, targeting that object.
/*TARGET 0010cbc8*/
void kn__Friend__setCommandItem(u8* p, s32 item, void* obj, s32 d) asm("kn__Friend__setCommandItem");
void kn__Friend__setCommandItem(u8* p, s32 item, void* obj, s32 d) {
    FriendObj10b978* f = (FriendObj10b978*)p;
    void* t = &f->target;
    if (obj == 0) return;
    f->field_b78 = 0;
    if ((void*)f->target.obj != obj) YS_TARGET_set_obj(t, obj, 0);
    YS__PARTY__exec_item(p, YS_ITEM_GetCommandElem(item), t, d);
}
}  // namespace n0010cbc8

// 0010cc60 (was gap, never written)
namespace n0010cc60 {
u8* func_0010cc60(u8* p) asm("func_0010cc60");
u8* func_0010cc60(u8* p) { return ((FriendObj10b978*)p)->field_b80; }
}

// 0010cc70 (was src/anon/tiny.cpp)
namespace n0010cc70 {
/*TARGET 0010cc70*/
// 0010ae90: moved to src/anon/unit_0010a918.cpp

u32 kn__Friend__getEnemyVec(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23kn__Friend__getEnemyVecjjjj");
// 0010ae90: moved to src/anon/unit_0010a918.cpp

u32 kn__Friend__getEnemyVec(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)((FriendObj10b978*)a0)->enemy_vec;
}
}  // namespace n0010cc70

// 0010cc80 (was src/anon/auto80_199_queue.cpp)
namespace n0010cc80 {
// Returns 1 if the ally may attack: not blocked (flag 0x40) and its target is an active
// enemy that passes the target check.
/*TARGET 0010cc80*/
u32 kn_friend_can_attack_target(u8* a0) asm("_Z27kn_friend_can_attack_targetPh");
u32 kn_friend_can_attack_target(u8* a0) {
    FriendObj10b978* f = (FriendObj10b978*)a0;
    u8* target = (u8*)&f->target;
    u32 result = 0;

    if ((f->flags_b7c & 0x40) == 0) {
        if (kn__Friend__is_active_enemy_target(target) != 0) {
            u32 v0 = func_001901c0(target);
            result = (v0 != 0);
        }
    }

    return result;
}
}  // namespace n0010cc80

// 0010cce0 (was src/anon/batch_w59.cpp)
namespace n0010cce0 {
// 00109140: moved to src/anon/unit_001085a8.cpp

// --- 0010cce0
// Advance the object iterator until an object passing the check is found.
void* func_001b9bc8p(void*) asm("YS__OBJ__Each");
bool kn__Friend__is_active_enemy_obj(void*) asm("kn__Friend__is_active_enemy_obj");
// Steps to the next enemy that an ally can attack.
/*TARGET 0010cce0*/
void* kn__Friend__eachEnemy(void* p) asm("kn__Friend__eachEnemy");
void* kn__Friend__eachEnemy(void* p) {
    while ((p = func_001b9bc8p(p)) != 0) {
        if (kn__Friend__is_active_enemy_obj(p)) break;
    }
    return p;
}
}  // namespace n0010cce0

// 0010cd30 (was gap, never written)
namespace n0010cd30 {
typedef s32 (*FA)(u32*, u32);
typedef void (*FB)(s32, u32, u32);
typedef s32 (*FC)(s32, u32);
u32 YS__OBJ__Each(u32) asm("_Z13YS__OBJ__Eachjjjj");
// Walks every object: runs the optional start callback, calls the per-object callback on each, then the optional
// finish callback; returns its result.
s32 func_0010cd30(FA a, FB b, FC c, u32 x) asm("func_0010cd30");
s32 func_0010cd30(FA a, FB b, FC c, u32 x) {
    u32 h = 0;
    s32 r = 0;
    if (a) r = a(&h, x);
    while ((h = YS__OBJ__Each(h)) != 0) b(r, h, x);
    if (c) r = c(r, x);
    return r;
}
}

