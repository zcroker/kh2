/*
 * System overview: the AI personalities of Peter Pan, Tinker Bell and Chicken Little (summons).
 * What it does in the game: their constructors build the friend personality base and set each
 *   character's action table and vtable; Chicken Little's update switches between his first-person
 *   mode and the normal ally AI and aims at the target.
 * Main functions: kn::Peterpan and kn::Tink constructors and destructors, the Chicken Little
 *   update.
 * Globals: kn_peterpan_vtable, kn_tink_vtable.
 * Connections: kn::FriendPersonality (unit_00113628.cpp).
 */
#include "../common/types.h"
#include "tiny_auto80_solver_structs.hpp"
#include "../kn/fvector.hpp"
#include "tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../kn/fmatrix.hpp"
#include "../kn/friend_personality.hpp"
#include "unit_00113628_structs.hpp"

// ---- 0011a260 gap: C2 copy of the ctor after it
namespace n0011a260 {
extern u8 D_00340000 asm("D_00340000");
extern u8 kn_peterpan_action_table asm("kn_peterpan_action_table");
extern u8 kn_peterpan_vtable asm("kn_peterpan_vtable");
void kn__FriendPersonality__FriendPersonality_base(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z45kn__FriendPersonality__FriendPersonality_basejjjjjjjj");
// Peter Pan party AI constructor (second copy): builds the base friend personality and
// sets his action tables.
u32 func_0011a260(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("func_0011a260");
u32 func_0011a260(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 friendPersonality = a0;
    u32 result = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__FriendPersonality_base)(a0, a1, a2, a3, a4, a5, a6, a7);
    u32 action_tbl = (u32)&kn_peterpan_action_table;
    u32 r14 = (u32)&D_00340000;
    ((volatile KnFriendPersonality*)friendPersonality)->action_tbl = action_tbl;
    r14 = (u32)&kn_peterpan_vtable;
    ((KnFriendPersonality*)friendPersonality)->vtbl = r14;
    ((volatile KnFriendPersonality*)friendPersonality)->action_tbl_size = 1;
    return result;
}
}  // namespace n0011a260

// ---- 0011a2a8 from src/anon/tiny_auto80_solver.cpp
namespace n0011a2a8 {
extern u8 D_00340000 asm("D_00340000");
extern u8 kn_peterpan_action_table asm("kn_peterpan_action_table");
extern u8 kn_peterpan_vtable asm("kn_peterpan_vtable");
void kn__FriendPersonality__FriendPersonality_base(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z45kn__FriendPersonality__FriendPersonality_basejjjjjjjj");
// Peter Pan party AI constructor: builds the base friend personality and sets Peter
// Pan's action tables.
u32 kn__Peterpan__Peterpan(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z22kn__Peterpan__Peterpanjjjjjjjj");
u32 kn__Peterpan__Peterpan(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 friendPersonality = a0;
    u32 result = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__FriendPersonality_base)(a0, a1, a2, a3, a4, a5, a6, a7);
    u32 action_tbl = (u32)&kn_peterpan_action_table;
    u32 r14 = (u32)&D_00340000;
    ((volatile KnFriendPersonality*)friendPersonality)->action_tbl = action_tbl;
    r14 = (u32)&kn_peterpan_vtable;
    ((KnFriendPersonality*)friendPersonality)->vtbl = r14;
    ((volatile KnFriendPersonality*)friendPersonality)->action_tbl_size = 1;
    return result;
}
}  // namespace n0011a2a8

// ---- 0011a2f0 from src/anon/tiny_auto80_fptr4.cpp
namespace n0011a2f0 {
u32 kn__FriendPersonality__dtor_base(u32, u32, u32, u32) asm("_Z32kn__FriendPersonality__dtor_basejjjj");
extern u8 kn_peterpan_vtable asm("kn_peterpan_vtable");
// Peter Pan destructor (base variant): restores the Peter Pan vtable and runs the friend personality destructor.
u32 kn__Peterpan__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23kn__Peterpan__dtor_basejjjj");
u32 kn__Peterpan__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&kn_peterpan_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r15;
    u32 (*fp_call4_00113668)(u32, u32, u32, u32) = kn__FriendPersonality__dtor_base;
    r2 = fp_call4_00113668(r4, r5, r6, r7);
    return r2;
}
}  // namespace n0011a2f0

// ---- 0011a318 from src/anon/tiny_auto80_fptr4.cpp
namespace n0011a318 {
u32 kn__FriendPersonality__dtor_base(u32, u32, u32, u32) asm("_Z32kn__FriendPersonality__dtor_basejjjj");
extern u8 kn_peterpan_vtable asm("kn_peterpan_vtable");
// Peter Pan destructor: restores the Peter Pan vtable and runs the friend personality destructor.
u32 kn__Peterpan__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z18kn__Peterpan__dtorjjjj");
u32 kn__Peterpan__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&kn_peterpan_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r15;
    u32 (*fp_call4_00113668)(u32, u32, u32, u32) = kn__FriendPersonality__dtor_base;
    r2 = fp_call4_00113668(r4, r5, r6, r7);
    return r2;
}
}  // namespace n0011a318

// ---- 0011a340 from src/anon/batch_w23.cpp
namespace n0011a340 {
void kn__FriendPersonality__dtor_base(void*) asm("kn__FriendPersonality__dtor_base");
void func_00105110(void*) asm("func_00105110");
extern u32 kn_peterpan_vtable asm("kn_peterpan_vtable");
// Peter Pan personality destructor.
void kn__Peterpan__deletingDtor(void** p) asm("kn__Peterpan__deletingDtor");
void kn__Peterpan__deletingDtor(void** p) {
    *p = &kn_peterpan_vtable;
    kn__FriendPersonality__dtor_base(p);
    func_00105110(p);
}
}  // namespace n0011a340

// ---- 0011a378 gap: script callback (table 0x3477d8), same body as 0x11a7f0
namespace n0011a378 {
struct ScriptArg { u8 pad_0[0x20]; u32 f_20; };
void func_00188170(u32, u32) asm("func_00188170");
// Ally script attack: with check flag set it copies the ally's current target to `a2`
// and returns 1; otherwise it starts the attack from the script argument. Returns 1.
u32 func_0011a378(KnFriendPersonality* friendPersonality, ScriptArg* a1, u32* a2, u32* a3, u32 a4) asm("func_0011a378");
u32 func_0011a378(KnFriendPersonality* friendPersonality, ScriptArg* a1, u32* a2, u32* a3, u32 a4) {
    if ((a4 & 0xff) != 0) {
        *a3 = 0;
        FpFriend* obj = (FpFriend*)friendPersonality->obj;
        a2[0] = obj->target[0];
        a2[1] = obj->target[1];
        a2[2] = obj->target[2];
        a2[3] = obj->target[3];
        a2[4] = obj->target[4];
        return 1;
    }

    u32 p = friendPersonality->obj;
    func_00188170(p + 0x300, a1->f_20);
    return 1;
}
}  // namespace n0011a378

// ---- 0011a3e0 gap: vtable slot (0x347838)
namespace n0011a3e0 {
u32 YS__OBJ__start_pax(u32, u32, u32, u32, u32) asm("YS__OBJ__start_pax");
u32 func_0011a3e0(u32* a0) asm("func_0011a3e0");
u32 func_0011a3e0(u32* a0) {
    return YS__OBJ__start_pax(a0[1], 10, 1, 0, 0);
}
}  // namespace n0011a3e0

// ---- 0011a408 from src/anon/tiny_auto80_solver.cpp
namespace n0011a408 {
u32 kn__Friend__getFlag(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z19kn__Friend__getFlagjjjjjjjj");
u32 friend_state_timer_expired(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z26friend_state_timer_expiredjjjjjjjj");
u32 func_0011a408(u32) asm("_Z13func_0011a408j");
// Gets the friend flag object of the ally personality's owner and returns friend_state_timer_expired applied to
// it.
u32 func_0011a408(u32 friendPersonality) asm("_Z13func_0011a408j");
u32 func_0011a408(u32 friendPersonality) {
    u32 obj = ((u32(*)(u32))kn__Friend__getFlag)(((KnFriendPersonality*)friendPersonality)->obj);
    u32 ret = ((u32(*)(u32))friend_state_timer_expired)(obj);
    if (ret != 0) {
        return ret;
    }
    return ret;
}
}  // namespace n0011a408

// ---- 0011a430 from src/anon/batch_w10.cpp
namespace n0011a430 {
u32 kn__Friend__getFlag(void*) asm("kn__Friend__getFlag");
void kn__Friend__setFlag(void*, u32) asm("kn__Friend__setFlag");
void Peterpan_acceptNotifyPlayerTarget(void*) asm("_ZN2kn8Peterpan24acceptNotifyPlayerTargetEv");
void Peterpan_acceptNotifyPlayerTarget(void* s) {
    kn__Friend__setFlag((void*)((KnFriendPersonality*)s)->obj, kn__Friend__getFlag((void*)((KnFriendPersonality*)s)->obj) | 0x200);
}
}  // namespace n0011a430

// ---- 0011a460 from src/anon/tiny_jal_wrappers_reloc.cpp
namespace n0011a460 {
u32 kn__FriendPersonality__FriendPersonality_base(u32, u32, u32, u32) asm("_Z45kn__FriendPersonality__FriendPersonality_basejjjj");
extern u8 kn_tink_vtable asm("kn_tink_vtable");
// Tinker Bell constructor: builds the friend personality base and sets her vtable.
u32 kn__Tink__Tink(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z14kn__Tink__Tinkjjjj");
u32 kn__Tink__Tink(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r16 = r4;
    r2 = kn__FriendPersonality__FriendPersonality_base(r4, r5, r6, r7);
    r15 = (u32)&kn_tink_vtable;
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}
}  // namespace n0011a460

// ---- 0011a490 from src/anon/tiny_jal_wrappers_reloc.cpp
namespace n0011a490 {
u32 kn__FriendPersonality__FriendPersonality_base(u32, u32, u32, u32) asm("_Z45kn__FriendPersonality__FriendPersonality_basejjjj");
extern u8 kn_tink_vtable asm("kn_tink_vtable");
// Tinker Bell ally constructor body: builds the base personality and sets her vtable.
u32 kn__Tink__Tink_2(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z16kn__Tink__Tink_2jjjj");
u32 kn__Tink__Tink_2(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r16 = r4;
    r2 = kn__FriendPersonality__FriendPersonality_base(r4, r5, r6, r7);
    r15 = (u32)&kn_tink_vtable;
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}
}  // namespace n0011a490

// ---- 0011a4c0 from src/anon/tiny_auto80_fptr4.cpp
namespace n0011a4c0 {
u32 kn__FriendPersonality__dtor_base(u32, u32, u32, u32) asm("_Z32kn__FriendPersonality__dtor_basejjjj");
extern u8 kn_tink_vtable asm("kn_tink_vtable");
// Tinker Bell destructor (base variant): restores the Tinker Bell vtable and runs the friend personality
// destructor.
u32 kn__Tink__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z19kn__Tink__dtor_basejjjj");
u32 kn__Tink__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&kn_tink_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r15;
    u32 (*fp_call4_00113668)(u32, u32, u32, u32) = kn__FriendPersonality__dtor_base;
    r2 = fp_call4_00113668(r4, r5, r6, r7);
    return r2;
}
}  // namespace n0011a4c0

// ---- 0011a4e8 from src/anon/tiny_auto80_fptr4.cpp
namespace n0011a4e8 {
u32 kn__FriendPersonality__dtor_base(u32, u32, u32, u32) asm("_Z32kn__FriendPersonality__dtor_basejjjj");
extern u8 kn_tink_vtable asm("kn_tink_vtable");
// Tinker Bell destructor: restores her vtable and runs the friend personality destructor.
u32 kn__Tink__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z14kn__Tink__dtorjjjj");
u32 kn__Tink__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&kn_tink_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r15;
    u32 (*fp_call4_00113668)(u32, u32, u32, u32) = kn__FriendPersonality__dtor_base;
    r2 = fp_call4_00113668(r4, r5, r6, r7);
    return r2;
}
}  // namespace n0011a4e8

// ---- 0011a510 from src/anon/batch_w11.cpp
namespace n0011a510 {
void kn__FriendPersonality__dtor_base(void*) asm("kn__FriendPersonality__dtor_base");
void func_00105110(void*) asm("func_00105110");
extern u32 kn_tink_vtable asm("kn_tink_vtable");
// Tinker Bell personality destructor.
void kn__Tink__deletingDtor(void** p) asm("kn__Tink__deletingDtor");
void kn__Tink__deletingDtor(void** p) {
    *p = &kn_tink_vtable;
    kn__FriendPersonality__dtor_base(p);
    func_00105110(p);
}
}  // namespace n0011a510

// ---- 0011a548 gap: follow the player target, or the attach point plus front * 200
namespace n0011a548 {
struct V {
    f32 x, y, z, w;
    V() {}
    V& operator=(const V& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline V operator*(const V& a, f32 k) {
    V r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "f"(k) : "$8", "memory");
    return r;
}
static inline V operator+(const V& a, const V& b) {
    V r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
struct Tgt { s32 a, b, c, d, e; };
struct Owner { u8 p0[32]; u32 flags; u8 p24[28]; V pos; };
struct Self { u8 p0[2548]; Tgt tgt; u8 pa08[344]; Owner* owner; };
void kn__ChickenLittle__exec_fps(Owner*) asm("kn__ChickenLittle__exec_fps");
void kn__Friend__normal_exec(Self*) asm("kn__Friend__normal_exec");
s32 func_00190140(Tgt*) asm("func_00190140");
V YS__TARGET__get_pos(Tgt*) asm("YS__TARGET__get_pos");
V* YS__OBJ__get_pos(Self*) asm("YS__OBJ__get_pos");
V YS__OBJ__get_dir(Self*) asm("YS__OBJ__get_dir");

static inline u8 valid(Tgt* t) {
    u8 ok = 0;
    if (func_00190140(t)) ok = t->a != 0;
    return ok;
}
// Chicken Little AI update: runs his first-person mode or the normal friend AI and aims
// at the target (or 200 ahead).
void func_0011a548(Self* self) asm("func_0011a548");
void func_0011a548(Self* self) {
    Tgt* t = &self->tgt;
    u32 flags = self->owner->flags; if (flags & 1) {
        kn__ChickenLittle__exec_fps(self->owner);
        return;
    }
    kn__Friend__normal_exec(self);
    if (valid(t)) {
        self->owner->pos = YS__TARGET__get_pos(t);
    } else {
        self->owner->pos = *YS__OBJ__get_pos(self) + YS__OBJ__get_dir(self) * 200.0f;
    }
}
}  // namespace n0011a548

