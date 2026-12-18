/*
 * System overview: the jump minigame in the Hundred Acre Wood (Ti::MGJump), with Pooh as the
 *   player.
 * What it does in the game: sets up Pooh's jump player (start position, stick speed), pushes him
 *   along his direction each frame, builds the minigame objects with their height and settings, and
 *   picks the prize for the final score from one of three tables (probably the difficulty).
 * Main functions: Ti::MGJump::get_prize_data, Ti::MGJumpPooh and Ti::MGJumpPlayer constructors,
 *   _OVR_initialize, _OVR_exec, the pre_exec step, Ti::MGJumpGimObj constructors and destructors.
 * Globals: ti_mini_game_current, ti_mg_jump_player_vtable, ti_mg_jump_gim_obj_vtable.
 * Connections: Ti::MGObj and Ti::MGPlayer (the minigame bases), YS::PLAYER.
 * Struct layouts: src/anon/unit_002dd650_structs.hpp.
 */
// Linked unit 0x002dd650-0x002ddbf0 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "unit_002dd650_structs.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>

// 002dd650 (was src/anon/batch_w1530.cpp)
namespace n002dd650 {
struct W1530_E { s16 h; u8 pad[30]; };
struct W1530_T { u8 pad[8]; s32 n; u8 pad2[4]; W1530_E e[1]; };
struct W1530_B { u8 pad[0x74]; W1530_T* t[3]; u8 pad2[0x8000 - 0x80]; u8 p6c[0x6c]; u8 c6c; u8 pad3[7]; s32 v74; u8 pad4[0x18]; u8 c90; };
// Jump minigame: returns the prize table row for the current score from one of three
// tables.
/*TARGET 002dd650*/
W1530_E* Ti__MGJump__get_prize_data(W1530_B* b) asm("Ti__MGJump__get_prize_data");
W1530_E* Ti__MGJump__get_prize_data(W1530_B* b) {
    s32 idx;
    if (b->c90) idx = 2;
    else idx = b->c6c != 0;
    W1530_T* t = b->t[idx];
    s32 i;
    for (i = 0; i < t->n; i++) {
        if (t->e[i].h >= b->v74) return &t->e[i];
    }
    return &t->e[t->n - 1];
}
}  // namespace n002dd650

// 002dd6d0 (was src/anon/tiny_jal_wrappers_reloc.cpp)
namespace n002dd6d0 {
// obj_init_field1416_bit800
u32 Ti__MGPlayer__MGPlayer_2(u32, u32, u32, u32) asm("_Z24Ti__MGPlayer__MGPlayer_2jjjj");
extern u8 ti_mg_jump_player_vtable asm("ti_mg_jump_player_vtable");
/*TARGET 002dd6d0*/
// 0x002db6b0: definition moved into src/anon/unit_002da040.cpp

u32 Ti__MGJumpPlayer__ctor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22Ti__MGJumpPlayer__ctorjjjj");
// 0x002db6b0: definition moved into src/anon/unit_002da040.cpp

u32 Ti__MGJumpPlayer__ctor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r16 = r4;
    r2 = Ti__MGPlayer__MGPlayer_2(r4, r5, r6, r7);
    r15 = (u32)&ti_mg_jump_player_vtable;
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}
}  // namespace n002dd6d0

// 002dd700 (was src/anon/tiny_jal_wrappers_reloc.cpp)
namespace n002dd700 {
// obj_init_field1416_bit800
u32 Ti__MGPlayer__MGPlayer_2(u32, u32, u32, u32) asm("_Z24Ti__MGPlayer__MGPlayer_2jjjj");
extern u8 ti_mg_jump_player_vtable asm("ti_mg_jump_player_vtable");
// Pooh jump minigame player constructor body: builds the base player and sets its
// vtable.
/*TARGET 002dd700*/
u32 Ti__MGJumpPooh__MGJumpPooh(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z26Ti__MGJumpPooh__MGJumpPoohjjjj");
u32 Ti__MGJumpPooh__MGJumpPooh(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r16 = r4;
    r2 = Ti__MGPlayer__MGPlayer_2(r4, r5, r6, r7);
    r15 = (u32)&ti_mg_jump_player_vtable;
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}
}  // namespace n002dd700

// 002dd730 (was src/anon/batch_w46.cpp)
namespace n002dd730 {
// 16-byte vector; assignment copies with a 128-bit lq/sq.
struct Vq {
    f32 x, y, z, w;
    Vq& operator=(const Vq& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
// 002ceb48: moved to src/taito/minigame_base.cpp (linked unit)

// ---- 002dd730
void func_001780d8(u8*) asm("func_001780d8");
void func_00198860(u8*, u32) asm("func_00198860");
void func_0017a7d8(u8*) asm("func_0017a7d8");
// Pooh jump player initialise: runs the base init, saves the start position and sets the stick scale to 1.
/*TARGET 002dd730*/
void Ti__MGJumpPlayer___OVR_initialize(u8* p) asm("Ti__MGJumpPlayer___OVR_initialize");
void Ti__MGJumpPlayer___OVR_initialize(u8* p) {
    func_001780d8(p);
    func_00198860(p, 8);
    *(Vq*)((MgJumpPlayer*)p)->last_pos = *(Vq*)((MgJumpPlayer*)p)->player.pos;
    func_0017a7d8(p);
    ((MgJumpPlayer*)p)->stick_scale = 1.0f;
}
}  // namespace n002dd730

// 002dd790 (was src/anon/batch_w11.cpp)
namespace n002dd790 {
// 0x002db730: definition moved into src/anon/unit_002da040.cpp

void Ti__MGPlayer___OVR_pre_exec(void*) asm("Ti__MGPlayer___OVR_pre_exec");
// Jump minigame player pre-update: runs the base pre-update and copies a position.
/*TARGET 002dd790*/
void YS__OBJ__VTABLE_MGJumpPlayer__pre_exec(u8* p) asm("YS__OBJ__VTABLE_MGJumpPlayer__pre_exec");
void YS__OBJ__VTABLE_MGJumpPlayer__pre_exec(u8* p) {
    Ti__MGPlayer___OVR_pre_exec(p);
    u8* d = (u8*)((MgJumpPlayer*)p)->last_pos;
    u8* s = (u8*)((MgJumpPlayer*)p)->player.pos;
    if (d != s) {
        asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
    }
}
}  // namespace n002dd790

// 002dd7d0 (was src/anon/batch_w2484.cpp)
namespace n002dd7d0 {
typedef struct V4 { f32 x, y, z, w; } V4;
void YS__PLAYER___OVR_exec(void*) asm("YS__PLAYER___OVR_exec");
void YS__OBJ__set_movement(f32, void*, void*) asm("YS__OBJ__set_movement");
TiMgJumpConfig* func_002dc7c8(s32) asm("func_002dc7c8");
f32 func_002dc808(s32) asm("func_002dc808");
f32 fabsf(f32) asm("fabsf");
extern s32 ti_mini_game_current asm("ti_mini_game_current");
/*TARGET 002dd7d0*/
// Applies a push along the owner's direction vector, then eases the value at +0xc00 within the param range.
void Ti__MGJumpPlayer___OVR_exec(u8* p) asm("Ti__MGJumpPlayer___OVR_exec");
// Applies a push along the owner's direction vector, then eases the value at +0xc00 within the param range.
void Ti__MGJumpPlayer___OVR_exec(u8* p) {
    YS__PLAYER___OVR_exec(p);
    s32 id = ti_mini_game_current;
    V4 v;
    f32 s = func_002dc808(id) * 10.0f;
    V4* dir = (V4*)((MgJumpPlayer*)p)->player.command->move_vec;
    v.w = v.z = v.y = 0.0f;
    v.x = dir->x;
    YS__OBJ__set_movement(s, p, &v);
    if (((MgJumpPlayer*)p)->player.command->req_flags & 2) {
        ((MgJumpPlayer*)p)->player.flags_108 |= 0x10000;
    }
    TiMgJumpConfig* prm = func_002dc7c8(id);
    f32* lo = &func_002dc7c8(id)->stick_scale_min;
    f32* hi = &func_002dc7c8(id)->stick_scale_max;
    if (fabsf(((MgJumpPlayer*)p)->player.command->move_vec[1]) < 0.1f) {
        f32 d = 1.0f - ((MgJumpPlayer*)p)->stick_scale;
        f32 m = (fabsf(d) < prm->stick_scale_step) ? fabsf(d) : prm->stick_scale_step;
        if (d < 0.0f) ((MgJumpPlayer*)p)->stick_scale = ((MgJumpPlayer*)p)->stick_scale - m;
        else ((MgJumpPlayer*)p)->stick_scale = ((MgJumpPlayer*)p)->stick_scale + m;
    } else {
        ((MgJumpPlayer*)p)->stick_scale = ((MgJumpPlayer*)p)->stick_scale + ((MgJumpPlayer*)p)->player.command->move_vec[1] * prm->stick_scale_step;
    }
    f32 c = ((MgJumpPlayer*)p)->stick_scale;
    if (c < *lo) ((MgJumpPlayer*)p)->stick_scale = *lo;
    else if (*hi < c) ((MgJumpPlayer*)p)->stick_scale = *hi;
}
}  // namespace n002dd7d0

// 002dd968 (was src/anon/auto80_199_queue.cpp)
namespace n002dd968 {
/*TARGET 002dd968*/
// 0x002da8f0: definition moved into src/anon/unit_002da040.cpp

void mgjumpplayer_override_cmd565(u32 a0) asm("_Z28mgjumpplayer_override_cmd565j");
// 0x002da8f0: definition moved into src/anon/unit_002da040.cpp

void mgjumpplayer_override_cmd565(u32 playerObj) {
    u32 scratch[8];
    func_00190128(scratch);
    func_00190878(scratch, playerObj, 0);
    YS__PLAYER_COMMAND__override((u32)((YsPlayerObj*)playerObj)->command, 1, 565, scratch, 1, 100);
}
}  // namespace n002dd968

// 002dd9c0 (was never written: gap function)
// shared by the functions below (was copied into each namespace)
struct C;
struct J;
struct K;
struct C { void* vt; s32 f4; s32 f8; f32 f12; f32 f16; f32 f20; u8 pad[32]; s32 f56; };
struct J { u8 pad[49]; u8 b49; u8 pad2[10]; f32 f60; f32 f64; f32 f68; };
struct K { void** vt; u8 pad[80]; u8 b84; u8 pad2[7]; f32 f92; };

namespace n002dd9c0 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct V {
    f32 x, y, z, w;
    V() {}
    V(const V& o) { QCOPY(this, &o); }
    V& operator*=(f32 k)
    {
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(this), "f"(k) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
extern u8 ti_mg_jump_gim_obj_vtable asm("ti_mg_jump_gim_obj_vtable");
extern u8 ti_action_po_jump_vtable[] asm("ti_action_po_jump_vtable");
extern u8* ti_mini_game_current asm("ti_mini_game_current");
extern u8 D_00362bf0[] asm("D_00362bf0");
u32 Ti__MGObj__dtor_2(u32, u32, u32, u32) asm("_Z17Ti__MGObj__dtor_2jjjj");
void func_002d00a0(u8*) asm("func_002d00a0");
void func_0016bd60(u8*, s32) asm("func_0016bd60");
void YS__MOTION__start_2(u8*, u32, f32, f32) asm("YS__MOTION__start_2");
u8* mgjump_current_get_cord(u8*) asm("mgjump_current_get_cord");
void Ti__Cord__add_vertical_force(u8*, f32, f32) asm("Ti__Cord__add_vertical_force");
void func_002e0858(u8*) asm("_ZN2Ti12MGJumpPlayer19ready_jump_reactionEv");
u8* config(u8*) asm("_ZN2Ti6MGJump6configEv");
void* YS__OBJ__SearchByEntry(s32) asm("YS__OBJ__SearchByEntry");
void Ti__play_voice_rand(void*, s32, void*, f32) asm("Ti__play_voice_rand");
void Ti__MiniGame__stop(u8*) asm("Ti__MiniGame__stop");
void area_jump_target_build(u8*, s32, s32) asm("area_jump_target_build");
void idset_groups_init_all(void) asm("idset_groups_init_all");
void AREA__MapJump(u8*, s32, s32, s32, s32) asm("AREA__MapJump");
u32 init(u32, u32, u32, u32) asm("_Z21Ti__MG_ALEscape__execjjjj");

void Ti__MGObj___OVR__destroy(u8*) asm("Ti__MGObj___OVR__destroy");

void func_002dd9c0(u8* p) asm("func_002dd9c0");
void func_002dd9c0(u8* p) { ((YsPlayerObj*)p)->flags_108 |= 0x10000; }
}  // namespace n002dd9c0

// 002dd9d8 (was never written: gap function)
namespace n002dd9d8 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct V {
    f32 x, y, z, w;
    V() {}
    V(const V& o) { QCOPY(this, &o); }
    V& operator*=(f32 k)
    {
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(this), "f"(k) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
extern u8 ti_mg_jump_gim_obj_vtable asm("ti_mg_jump_gim_obj_vtable");
extern u8 ti_action_po_jump_vtable[] asm("ti_action_po_jump_vtable");
extern u8* ti_mini_game_current asm("ti_mini_game_current");
extern u8 D_00362bf0[] asm("D_00362bf0");
u32 Ti__MGObj__dtor_2(u32, u32, u32, u32) asm("_Z17Ti__MGObj__dtor_2jjjj");
void func_002d00a0(u8*) asm("func_002d00a0");
void func_0016bd60(u8*, s32) asm("func_0016bd60");
void YS__MOTION__start_2(u8*, u32, f32, f32) asm("YS__MOTION__start_2");
u8* mgjump_current_get_cord(u8*) asm("mgjump_current_get_cord");
void Ti__Cord__add_vertical_force(u8*, f32, f32) asm("Ti__Cord__add_vertical_force");
void func_002e0858(u8*) asm("_ZN2Ti12MGJumpPlayer19ready_jump_reactionEv");
u8* config(u8*) asm("_ZN2Ti6MGJump6configEv");
void* YS__OBJ__SearchByEntry(s32) asm("YS__OBJ__SearchByEntry");
void Ti__play_voice_rand(void*, s32, void*, f32) asm("Ti__play_voice_rand");
void Ti__MiniGame__stop(u8*) asm("Ti__MiniGame__stop");
void area_jump_target_build(u8*, s32, s32) asm("area_jump_target_build");
void idset_groups_init_all(void) asm("idset_groups_init_all");
void AREA__MapJump(u8*, s32, s32, s32, s32) asm("AREA__MapJump");
u32 init(u32, u32, u32, u32) asm("_Z21Ti__MG_ALEscape__execjjjj");

void Ti__MGObj___OVR__destroy(u8*) asm("Ti__MGObj___OVR__destroy");

s32 func_002dd9d8(void) asm("func_002dd9d8");
s32 func_002dd9d8(void) { return 1; }
}  // namespace n002dd9d8

// 002dd9e0 (was src/anon/batch_w67.cpp)
namespace n002dd9e0 {
// Word accessed through a union: aliases everything, as the original assumes.
union Word { f32 f; u32 u; };
// 001c7f10: constructor; registers itself in a two-slot table
// 0x1c7f10: moved to src/yasui/libys/summon.cpp

void obj_init_field1416_bit800(u8*, void*, s32, s32) asm("obj_init_field1416_bit800");
// obj_init_field1416_bit800
extern u8 ti_mg_jump_gim_obj_vtable[] asm("ti_mg_jump_gim_obj_vtable");
/*TARGET 002dd9e0*/
// 002dd9e0: constructor
void Ti__MGJumpGimObj__MGJumpGimObj_2(u8* o, Word* p, s32 c) asm("Ti__MGJumpGimObj__MGJumpGimObj_2");
// 002dd9e0: constructor
void Ti__MGJumpGimObj__MGJumpGimObj_2(u8* o, Word* p, s32 c)
{
    obj_init_field1416_bit800(o, p, 3, c);  // obj_init_field1416_bit800
    *(u8**)o = ti_mg_jump_gim_obj_vtable;
    ((MgJumpGimObj*)o)->field_b18 = 300.0f;
    switch (p->u) {
    case 1637: ((MgJumpGimObj*)o)->gim_kind = 1; break;
    case 1636: ((MgJumpGimObj*)o)->gim_kind = 2; break;
    case 1638: ((MgJumpGimObj*)o)->gim_kind = 0; break;
    case 1639: ((MgJumpGimObj*)o)->gim_kind = 3; break;
    }
}
}  // namespace n002dd9e0

// 002dda88 (was src/anon/batch_w68.cpp)
namespace n002dda88 {
/* ---- 002dda88 ---- */
void obj_init_field1416_bit800(void*, void*, u32, u32) asm("obj_init_field1416_bit800");
// obj_init_field1416_bit800
extern void* ti_mg_jump_gim_obj_vtable asm("ti_mg_jump_gim_obj_vtable");
union U20 { u32 id; f32 f; };
// Jump minigame object constructor: sets its vtable, height and settings by object id.
/*TARGET 002dda88*/
void Ti__MGJumpGimObj__MGJumpGimObj(u8* o, U20* a1, u32 a2) asm("Ti__MGJumpGimObj__MGJumpGimObj");
void Ti__MGJumpGimObj__MGJumpGimObj(u8* o, U20* a1, u32 a2) {
    obj_init_field1416_bit800(o, a1, 3, a2);  // obj_init_field1416_bit800
    *(u32*)o = (u32)&ti_mg_jump_gim_obj_vtable;
    ((MgJumpGimObj*)o)->field_b18 = 300.0f;
    switch (a1->id) {
    case 1636: ((MgJumpGimObj*)o)->gim_kind = 2; break;
    case 1637: ((MgJumpGimObj*)o)->gim_kind = 1; break;
    case 1638: ((MgJumpGimObj*)o)->gim_kind = 0; break;
    case 1639: ((MgJumpGimObj*)o)->gim_kind = 3; break;
    }
}
}  // namespace n002dda88

// 002ddb30 (was never written: gap function)
namespace n002ddb30 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct V {
    f32 x, y, z, w;
    V() {}
    V(const V& o) { QCOPY(this, &o); }
    V& operator*=(f32 k)
    {
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(this), "f"(k) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
extern u8 ti_mg_jump_gim_obj_vtable asm("ti_mg_jump_gim_obj_vtable");
extern u8 ti_action_po_jump_vtable[] asm("ti_action_po_jump_vtable");
extern u8* ti_mini_game_current asm("ti_mini_game_current");
extern u8 D_00362bf0[] asm("D_00362bf0");
u32 Ti__MGObj__dtor_2(u32, u32, u32, u32) asm("_Z17Ti__MGObj__dtor_2jjjj");
void func_002d00a0(u8*) asm("func_002d00a0");
void func_0016bd60(u8*, s32) asm("func_0016bd60");
void YS__MOTION__start_2(u8*, u32, f32, f32) asm("YS__MOTION__start_2");
u8* mgjump_current_get_cord(u8*) asm("mgjump_current_get_cord");
void Ti__Cord__add_vertical_force(u8*, f32, f32) asm("Ti__Cord__add_vertical_force");
void func_002e0858(u8*) asm("_ZN2Ti12MGJumpPlayer19ready_jump_reactionEv");
u8* config(u8*) asm("_ZN2Ti6MGJump6configEv");
void* YS__OBJ__SearchByEntry(s32) asm("YS__OBJ__SearchByEntry");
void Ti__play_voice_rand(void*, s32, void*, f32) asm("Ti__play_voice_rand");
void Ti__MiniGame__stop(u8*) asm("Ti__MiniGame__stop");
void area_jump_target_build(u8*, s32, s32) asm("area_jump_target_build");
void idset_groups_init_all(void) asm("idset_groups_init_all");
void AREA__MapJump(u8*, s32, s32, s32, s32) asm("AREA__MapJump");
u32 init(u32, u32, u32, u32) asm("_Z21Ti__MG_ALEscape__execjjjj");

void Ti__MGObj___OVR__destroy(u8*) asm("Ti__MGObj___OVR__destroy");

// Jump minigame object destructor body: puts back its vtable and runs the base
// destructor.
u32 func_002ddb30(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_002ddb30");
u32 func_002ddb30(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&ti_mg_jump_gim_obj_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r15;
    u32 (*fp_call4_002cff98)(u32, u32, u32, u32) = Ti__MGObj__dtor_2;
    r2 = fp_call4_002cff98(r4, r5, r6, r7);
    return r2;
}
}  // namespace n002ddb30

// 002ddb58 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n002ddb58 {
u32 Ti__MGObj__dtor_2(u32, u32, u32, u32) asm("_Z17Ti__MGObj__dtor_2jjjj");
extern u8 ti_mg_jump_gim_obj_vtable asm("ti_mg_jump_gim_obj_vtable");
/*TARGET 002ddb58*/
// 0x002db708: definition moved into src/anon/unit_002da040.cpp

u32 Ti__MGJumpGimObj__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22Ti__MGJumpGimObj__dtorjjjj");
// 0x002db708: definition moved into src/anon/unit_002da040.cpp

u32 Ti__MGJumpGimObj__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&ti_mg_jump_gim_obj_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r15;
    u32 (*fp_call4_002cff98)(u32, u32, u32, u32) = Ti__MGObj__dtor_2;
    r2 = fp_call4_002cff98(r4, r5, r6, r7);
    return r2;
}
}  // namespace n002ddb58

// 002ddb80 (was src/anon/batch_w12.cpp)
namespace n002ddb80 {
void func_00105110(void*) asm("func_00105110");
void Ti__MGObj__dtor_2(void*) asm("Ti__MGObj__dtor_2");
extern u8 ti_mg_jump_gim_obj_vtable asm("ti_mg_jump_gim_obj_vtable");
/*TARGET 002ddb80*/
// 0x002cb708: definition moved into src/taito/path.cpp

// Deleting destructor: reset vtable, run base dtor, free.
void Ti__MGJumpGimObj__dtor_delete(void** p) asm("Ti__MGJumpGimObj__dtor_delete");
// 0x002cb708: definition moved into src/taito/path.cpp

// Deleting destructor: reset vtable, run base dtor, free.
void Ti__MGJumpGimObj__dtor_delete(void** p) {
    *p = &ti_mg_jump_gim_obj_vtable;
    Ti__MGObj__dtor_2(p);
    func_00105110(p);
}
}  // namespace n002ddb80

// 002ddbb8 (was src/anon/batch_w5.cpp)
namespace n002ddbb8 {
// 0x0029e148: definition moved into src/anon/unit_0029d008.cpp

struct S2dd { u8 pad[0x12]; u16 flags; };
// Returns 1 when a Pooh jump object's trigger is set.
/*TARGET 002ddbb8*/
u32 Ti__MGJumpGimObj__is_trigger(u8* p) asm("Ti__MGJumpGimObj__is_trigger");
u32 Ti__MGJumpGimObj__is_trigger(u8* p) {  // get_bit0_of_field2808
    S2dd* s = *(S2dd**)(p + 0xaf8);
    if (s) return (s->flags & 1) != 0;
    return 0;
}
}  // namespace n002ddbb8

// 002ddbd8 (was src/anon/tiny_wrappers_more.cpp)
namespace n002ddbd8 {
u32 Ti_MGObj_OVR_initialize(u32, u32, u32, u32) asm("_ZN2Ti5MGObj15_OVR_initializeEv");
/*TARGET 002ddbd8*/
// 0x002dd1d0: definition moved into src/anon/unit_002da040.cpp

u32 func_002ddbd8(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002ddbd8jjjj");
// 0x002dd1d0: definition moved into src/anon/unit_002da040.cpp

u32 func_002ddbd8(u32 a0, u32 a1, u32 a2, u32 a3) {
    return Ti_MGObj_OVR_initialize(a0, a1, a2, a3);
}
}  // namespace n002ddbd8

