/*
 * System overview: the Hundred Acre Wood jumping game and the carpet escape minigame.
 * What it does in the game: a Pooh minigame where Pooh bounces from friend to friend (Tigger, Roo)
 * and on balloons along a course, hitting gimmick objects that burst and give prizes, and the
 * carpet escape (MG_ALEscape, Agrabah, world code "al") with its own movement and camera control.
 * Main classes: Ti::ACTION_PO_JUMP and its variants ACTION_PO_JUMP_PLAYER/_TIGGER/_ROO (jump,
 * land, fall, balloon), Ti::MGJumpPooh, Ti::MGJumpGimObj (burst, freeze, prize),
 * Ti::MG_ALEscape (init, exec, movement, collision, matrices), Ti::MapPathOpt (course info),
 * Ti::Afp (node matrices), Ti::MGJump, Ti::MGObj, Ti::MiniGame, Ti::Cord.
 * Connections: YS::OBJ and YS::MOTION, AREA::MapJump (leaving the minigame, common/area.cpp),
 * Ti::play_voice_rand, the minigame base in src/taito. See also unit_002da040.cpp.
 */
// Linked unit 0x002de3c8-0x002e18f8 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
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
#include "./unit_002de3c8_structs.hpp"
#include "../naka/libkn/camera.hpp"
#include <stdarg.h>

// 002de3c8 (was never written: gap function)
namespace n002de3c8 {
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

struct C { void* vt; s32 f4; s32 f8; f32 f12; f32 f16; f32 f20; u8 pad[32]; s32 f56; };
struct J { u8 pad[49]; u8 b49; u8 pad2[10]; f32 f60; f32 f64; f32 f68; };
struct K { void** vt; u8 pad[80]; u8 b84; u8 pad2[7]; f32 f92; };
void Ti__MGObj___OVR__destroy(u8*) asm("Ti__MGObj___OVR__destroy");

void func_002de3c8(u8* o) asm("func_002de3c8");
void func_002de3c8(u8* o) { Ti__MGObj___OVR__destroy(o); }
}  // namespace n002de3c8

// 002de3e0 (was src/anon/batch_w258.cpp)
namespace n002de3e0 {
struct V4w258 {
    f32 x, y, z, w;
    V4w258() {}
    V4w258(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }
    V4w258& operator=(const V4w258& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    V4w258 operator-(const V4w258& b) const {
        V4w258 d;
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&d), "r"(this), "r"(&b) : "memory");
        return d;
    }
    V4w258 operator*(f32 k) const {
        V4w258 d;
        asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&d), "r"(this), "f"(k) : "$8", "memory");
        return d;
    }
    f32 len() const {
        f32 r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0" : "=f"(r) : "r"(this) : "$8");
        return r;
    }
} __attribute__((aligned(16)));
struct Box3w258 { f32 mn[3]; f32 mx[3]; };
// 0x002c1200: definition moved into src/anon/unit_002c10e0.cpp

void Aabbox_init(Box3w258*) asm("_ZN2dk6Aabbox4initEv");
void YS__OBJ__start_pax(u8*, s32, s32, s32, s32) asm("YS__OBJ__start_pax");
void YS__OBJCLSN__calc_bounding_box(void*, Box3w258*) asm("YS__OBJCLSN__calc_bounding_box");
V4w258* YS__OBJ__get_pos(u8*) asm("YS__OBJ__get_pos");
// obj_get_attach_or_alt
void Ti__MGJumpGimObj__appear_prize(u8*, V4w258*) asm("Ti__MGJumpGimObj__appear_prize");
void Ti__LFlag__set(u8*, s32, s32) asm("_Z14Ti__LFlag__setjjjj");
// Jumping minigame gimmick burst: starts its effect, drops a prize at the centre of its
// collision box (or its position) and sets its broken flags.
/*TARGET 002de3e0*/
void Ti__MGJumpGimObj__burst(u8* p) asm("Ti__MGJumpGimObj__burst");
void Ti__MGJumpGimObj__burst(u8* p) {
    V4w258 t;
    YS__OBJ__start_pax(p, 0, 1, 0, 0);
    if (((MgYsObj*)p)->clsn != 0) {
        Box3w258 b;
        Aabbox_init(&b);
        YS__OBJCLSN__calc_bounding_box(((MgYsObj*)p)->clsn, &b);
        V4w258 c(b.mn[0] + b.mx[0], b.mn[1] + b.mx[1], b.mn[2] + b.mx[2], 0.0f);
        t = c * 0.5f;
    } else {
        t = *YS__OBJ__get_pos(p);  // obj_get_attach_or_alt
    }
    t.z = 0.0f;
    Ti__MGJumpGimObj__appear_prize(p, &t);
    Ti__LFlag__set(p + 2800, 4, 0);
    Ti__LFlag__set(p + 2800, 0x4000, 0);
}
}  // namespace n002de3e0

// 002de500 (was src/anon/batch_w283.cpp)
namespace n002de500 {
struct W283_V4 {
    f32 x, y, z, w;
    W283_V4& operator=(const W283_V4& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct W283_JCfg { u8 pad[188]; f32 step; f32 f192; f32 f196; f32 f200; };
struct W283_JTbl { s16 f0; s16 n; u8 e[1]; };
struct W283_JObj { u8 pad[64]; f32 f64; u8 pad2[28]; f32 f96, f100, f104; u8 pad3[4]; W283_V4 pos; u8 pad4[32]; f32 ang; u8 pad5[4]; f32 f168; f32 f172; u8 pad6[4]; f32 f180; };
extern void* ti_mini_game_current asm("ti_mini_game_current");
W283_JCfg* W283_MGJump_config(void*) asm("_ZN2Ti6MGJump6configEv");
W283_JTbl* Ti__MGJump__get_prize_data(void*) asm("Ti__MGJump__get_prize_data");
W283_JObj* YS__PRIZE_PO__AppearForPO08(W283_V4*, u32) asm("YS__PRIZE_PO__AppearForPO08");
// Spawns the jump minigame prizes at `pos`: for each prize table entry creates its count of prize
// objects of that kind, spread evenly around a circle, with the configured speeds.
/*TARGET 002de500*/
void Ti__MGJumpGimObj__appear_prize(void* self, W283_V4* pos) asm("Ti__MGJumpGimObj__appear_prize");
void Ti__MGJumpGimObj__appear_prize(void* self, W283_V4* pos) {
    void* mg = ti_mini_game_current;
    if (mg == 0) return;
    W283_JCfg* cfg = W283_MGJump_config(mg);
    f32* step = &cfg->step;
    f32* p192 = &cfg->f192;
    f32* p196 = &cfg->f196;
    W283_JTbl* t = Ti__MGJump__get_prize_data(mg);
    s32 n = t->n;
    for (s32 j = 0; j < n; j++) {
        f32 y = (f32)j * *step;
        u32 kind = ((u8*)t)[4 + j * 2];
        s32 cnt = ((u8*)t)[5 + j * 2];
        for (s32 i = 0; i < cnt; i++) {
            W283_JObj* o = YS__PRIZE_PO__AppearForPO08(pos, kind);
            if (o == 0) continue;
            f32 a = (f32)i * 6.2831855f / (f32)cnt - 3.1415927f;
            o->pos = *pos;
            o->ang = a;
            o->f168 = *p196;
            o->f172 = 0.0f;
            o->f180 = *p192;
            o->f96 = y;
            o->f100 = 120.0f;
            o->f104 = step[3];
            o->f64 = 0.0f;
        }
    }
}
}  // namespace n002de500

// 002de698 (was src/anon/batch_w33.cpp)
namespace n002de698 {
// 0x002db928: definition moved into src/anon/unit_002da040.cpp

extern void* ti_mini_game_current asm("ti_mini_game_current");
void Ti__LFlag__set(void*, s32, s32) asm("Ti__LFlag__set");
u8* func_002dc7c8(void*) asm("func_002dc7c8");
// Freezes a Pooh jump object: clears its flag 8 and starts its freeze timer from the minigame settings.
/*TARGET 002de698*/
void Ti__MGJumpGimObj__freeze(u8* p) asm("Ti__MGJumpGimObj__freeze");
void Ti__MGJumpGimObj__freeze(u8* p) {
    void* m = ti_mini_game_current;
    Ti__LFlag__set(((MgJumpGimObj*)p)->lflag, 8, 0);
    ((MgJumpGimObj*)p)->freeze_time = ((TiMgJumpConfig*)func_002dc7c8(m))->freeze_time;
}
}  // namespace n002de698

// 002de6e8 (was src/anon/tiny_auto80_queue.cpp)
namespace n002de6e8 {
u32 YS__OBJ__search_collision(...) asm("YS__OBJ__search_collision");
void YS__COLLISION__set(...) asm("YS__COLLISION__set");
/*TARGET 002de6e8*/
// 0x002dd4a8: definition moved into src/anon/unit_002da040.cpp

f32 Ti__MGJumpGimObj__get_top_pos(u32 a0) asm("_Z29Ti__MGJumpGimObj__get_top_posj");
// 0x002dd4a8: definition moved into src/anon/unit_002da040.cpp

f32 Ti__MGJumpGimObj__get_top_pos(u32 obj) {
    u32 objSaved = obj;
    u32 collision = YS__OBJ__search_collision(obj, 2, 0xffffffffu);

    u32 w[6];
    w[3] = 0;
    YS__COLLISION__set((u32)w, objSaved, collision);

    return *(f32*)&w[5] - *(f32*)&w[2];
}
}  // namespace n002de6e8

// 002de738 (was src/anon/tiny_auto80_queue.cpp)
namespace n002de738 {
// Pooh minigame: returns the signed 16-bit value at offset 22 of the object attached at offset
// 2808, or -1 when there is none.
/*TARGET 002de738*/
u32 func_002de738(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_002de738jjjjjjjj");
u32 func_002de738(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = *(u32*)((u32)r4 + (s32)(2808));
    r2 = (u32)((s32)0u + (-1));
    if (r15 != 0u) {
        r2 = (u32)(s32)(*(s16*)((u32)r15 + (s32)(22)));
    }
    return r2;
}
}  // namespace n002de738

// 002de750 (was src/anon/tiny_jal_wrappers_reloc.cpp)
namespace n002de750 {
u32 obj_init_field1416_bit800(u32, u32, u32, u32) asm("_Z25obj_init_field1416_bit800jjjj");
extern u8 ti_mg_jump_pooh_vtable asm("ti_mg_jump_pooh_vtable");
// Pooh jump minigame object constructor copy: runs the base object setup and sets its
// vtable.
/*TARGET 002de750*/
u32 Ti__MGJumpPooh__MGJumpPooh_2(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z28Ti__MGJumpPooh__MGJumpPooh_2jjjj");
u32 Ti__MGJumpPooh__MGJumpPooh_2(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r7 = r6;
    r6 = 0u;
    r16 = r4;
    r2 = obj_init_field1416_bit800(r4, r5, r6, r7);  // obj_init_field1416_bit800
    r15 = (u32)&ti_mg_jump_pooh_vtable;
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}
}  // namespace n002de750

// 002de788 (was src/anon/tiny_jal_wrappers_reloc.cpp)
namespace n002de788 {
u32 obj_init_field1416_bit800(u32, u32, u32, u32) asm("_Z25obj_init_field1416_bit800jjjj");
extern u8 ti_mg_jump_pooh_vtable asm("ti_mg_jump_pooh_vtable");
// Pooh jump minigame object constructor: runs the base object setup and sets its vtable.
/*TARGET 002de788*/
u32 obj_ctor_arg(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z12obj_ctor_argjjjj");
u32 obj_ctor_arg(u32 a0, u32 a1, u32 a2, u32 a3) {  // obj_ctor_arg
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r7 = r6;
    r6 = 0u;
    r16 = r4;
    r2 = obj_init_field1416_bit800(r4, r5, r6, r7);  // obj_init_field1416_bit800
    r15 = (u32)&ti_mg_jump_pooh_vtable;
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}
}  // namespace n002de788

// 002de7c0 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n002de7c0 {
u32 Ti__MGObj__dtor_2(u32, u32, u32, u32) asm("_Z17Ti__MGObj__dtor_2jjjj");
extern u8 ti_mg_jump_pooh_vtable asm("ti_mg_jump_pooh_vtable");
// Pooh jump minigame player destructor body: puts back its vtable and runs the base
// destructor.
/*TARGET 002de7c0*/
u32 Ti__MGJumpPooh__dtor_2(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22Ti__MGJumpPooh__dtor_2jjjj");
u32 Ti__MGJumpPooh__dtor_2(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&ti_mg_jump_pooh_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r15;
    u32 (*fp_call4_002cff98)(u32, u32, u32, u32) = Ti__MGObj__dtor_2;
    r2 = fp_call4_002cff98(r4, r5, r6, r7);
    return r2;
}
}  // namespace n002de7c0

// 002de7e8 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n002de7e8 {
u32 Ti__MGObj__dtor_2(u32, u32, u32, u32) asm("_Z17Ti__MGObj__dtor_2jjjj");
extern u8 ti_mg_jump_pooh_vtable asm("ti_mg_jump_pooh_vtable");
// Pooh jump minigame player destructor body: puts back its vtable and runs the base
// destructor.
/*TARGET 002de7e8*/
u32 Ti__MGJumpPooh__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z20Ti__MGJumpPooh__dtorjjjj");
u32 Ti__MGJumpPooh__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&ti_mg_jump_pooh_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r15;
    u32 (*fp_call4_002cff98)(u32, u32, u32, u32) = Ti__MGObj__dtor_2;
    r2 = fp_call4_002cff98(r4, r5, r6, r7);
    return r2;
}
}  // namespace n002de7e8

// 002de810 (was src/anon/batch_w13.cpp)
namespace n002de810 {
void func_00105110(void*) asm("func_00105110");
void Ti__MGObj__dtor_2(void*) asm("Ti__MGObj__dtor_2");
extern void (*yi_mcard_command_table[])(void) asm("yi_mcard_command_table");
extern u8 ti_mg_jump_pooh_vtable asm("ti_mg_jump_pooh_vtable");
/*TARGET 002de810*/
// 0x002cd910: definition moved into src/taito/path.cpp

void Ti__MGJumpPooh__dtor_delete(void** p) asm("Ti__MGJumpPooh__dtor_delete");
// 0x002cd910: definition moved into src/taito/path.cpp

void Ti__MGJumpPooh__dtor_delete(void** p) {
    *p = &ti_mg_jump_pooh_vtable;
    Ti__MGObj__dtor_2(p);
    func_00105110(p);
}
}  // namespace n002de810

// 002de848 (was never written: gap function)
namespace n002de848 {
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

struct C { void* vt; s32 f4; s32 f8; f32 f12; f32 f16; f32 f20; u8 pad[32]; s32 f56; };
struct J { u8 pad[49]; u8 b49; u8 pad2[10]; f32 f60; f32 f64; f32 f68; };
struct K { void** vt; u8 pad[80]; u8 b84; u8 pad2[7]; f32 f92; };
void Ti__MGObj___OVR__destroy(u8*) asm("Ti__MGObj___OVR__destroy");

// Initialises a minigame object, switches it to action 3 and sets flag 0.
void func_002de848(u8* p) asm("func_002de848");
void func_002de848(u8* p) {
    func_002d00a0(p);
    func_0016bd60(p, 3);
    ((HmObj*)p)->flags_108 |= 1;
}
}  // namespace n002de848

// 002de888 (was src/anon/auto80_199_queue.cpp)
namespace n002de888 {
// Pooh minigame object step: runs the base step and attaches it to Sora when it is not
// linked.
/*TARGET 002de888*/
void func_002de888(u32 obj) asm("_Z13func_002de888j");
void func_002de888(u32 obj) {
    func_00187750(obj);
    if (func_001c0cd8(obj) != 0) {
        return;
    }
    u32 v = ys_player;
    if (v == 0) {
        return;
    }
    YS__OBJ__attach(obj, v, 67, 0);
}
}  // namespace n002de888

// 002de8e8 (was src/anon/batch_w62.cpp)
namespace n002de8e8 {
// 00188170: moved to src/anon/unit_00185d10.cpp

s32 func_001c0cd8(u8*) asm("func_001c0cd8");
// 0x002d3f18: definition moved into src/anon/unit_002d2498.cpp

void YS__STDOBJ___OVR_post_exec(u8*) asm("YS__STDOBJ___OVR_post_exec");
void YS__OBJ__set_xyzrot(u8*, f32*) asm("YS__OBJ__set_xyzrot");
void func_0016ace0(u8*, f32*) asm("func_0016ace0");
// Jump minigame Pooh post-update: runs the base post-update; while linked, sets the rotation to
// (-90, -90, 0) degrees and zeroes the func_0016ace0 vector.
/*TARGET 002de8e8*/
void YS__OBJ__VTABLE_MGJumpPooh__post_exec(u8* p) asm("YS__OBJ__VTABLE_MGJumpPooh__post_exec");
void YS__OBJ__VTABLE_MGJumpPooh__post_exec(u8* p) {
    f32 a[4];
    f32 b[4];
    YS__STDOBJ___OVR_post_exec(p);
    if (!func_001c0cd8(p)) return;
    a[1] = a[0] = -1.57079625f;
    a[3] = a[2] = 0.0f;
    YS__OBJ__set_xyzrot(p, a);
    b[3] = b[2] = b[1] = b[0] = 0.0f;
    func_0016ace0(p, b);
}
}  // namespace n002de8e8

// 002de968 (was src/anon/batch_w54.cpp)
namespace n002de968 {
/*TARGET 002de968*/
// 0x002dba40: definition moved into src/anon/unit_002da040.cpp

// wrap an angle into [-pi, pi]
f32 clamp_angle(f32 a) asm("clamp_angle");
// 0x002dba40: definition moved into src/anon/unit_002da040.cpp

// wrap an angle into [-pi, pi]
f32 clamp_angle(f32 a) {  // clamp_angle
    if (a > 0.0f) {
        if (a > 3.1415927f) {
            do a -= 6.2831855f;
            while (a > 3.1415927f);
        }
    } else {
        while (a < -3.1415927f) a += 6.2831855f;
    }
    return a;
}
}  // namespace n002de968

// 002dea00 (was src/anon/batch_w50.cpp)
namespace n002dea00 {
extern u8 ti_action_po_jump_vtable[] asm("ti_action_po_jump_vtable");
/*TARGET 002dea00*/
// 0x002dc1b8: definition moved into src/anon/unit_002da040.cpp

void obj_init_with_floats(u8* o, f32 a, f32 b) asm("obj_init_with_floats");
// 0x002dc1b8: definition moved into src/anon/unit_002da040.cpp

void obj_init_with_floats(u8* o, f32 a, f32 b) {  // obj_init_with_floats
    ((ActPoJump*)o)->field_4 = 30;
    ((ActPoJump*)o)->field_8 = 256;
    *(u8**)o = ti_action_po_jump_vtable;
    ((ActPoJump*)o)->field_c = b;
    ((ActPoJump*)o)->field_10 = 10.0f;
    ((ActPoJump*)o)->field_14 = a;
    ((ActPoJump*)o)->player_near = -1;
}
}  // namespace n002dea00

// 002dea40 (was never written: gap function)
namespace n002dea40 {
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

struct C { void* vt; s32 f4; s32 f8; f32 f12; f32 f16; f32 f20; u8 pad[32]; s32 f56; };
struct J { u8 pad[49]; u8 b49; u8 pad2[10]; f32 f60; f32 f64; f32 f68; };
struct K { void** vt; u8 pad[80]; u8 b84; u8 pad2[7]; f32 f92; };
void Ti__MGObj___OVR__destroy(u8*) asm("Ti__MGObj___OVR__destroy");

void func_002dea40(C* o, f32 a, f32 b) asm("func_002dea40");
void func_002dea40(C* o, f32 a, f32 b) {
    o->f4 = 30; o->f8 = 256; o->vt = ti_action_po_jump_vtable; o->f12 = b; o->f16 = 10.0f; o->f20 = a; o->f56 = -1;
}
}  // namespace n002dea40

// 002dea80 (was src/anon/tiny.cpp)
namespace n002dea80 {
extern u32 ti_action_po_jump_vtable asm("ti_action_po_jump_vtable");
/*TARGET 002dea80*/
// 0x002dc7e8: definition moved into src/anon/unit_002da040.cpp

void set_vtbl_362d20(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z15set_vtbl_362d20jjjj");
// 0x002dc7e8: definition moved into src/anon/unit_002da040.cpp

void set_vtbl_362d20(u32 self, u32 a1, u32 a2, u32 a3) {  // set_vtbl_362d20
    (void)a1;
    (void)a2;
    (void)a3;
    *(u32*)((u32)self + (0)) = (u32)&ti_action_po_jump_vtable;
}
}  // namespace n002dea80

// 002dea90 (was never written: gap function)
namespace n002dea90 {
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

struct C { void* vt; s32 f4; s32 f8; f32 f12; f32 f16; f32 f20; u8 pad[32]; s32 f56; };
struct J { u8 pad[49]; u8 b49; u8 pad2[10]; f32 f60; f32 f64; f32 f68; };
struct K { void** vt; u8 pad[80]; u8 b84; u8 pad2[7]; f32 f92; };
void Ti__MGObj___OVR__destroy(u8*) asm("Ti__MGObj___OVR__destroy");

void func_002dea90(C* o) asm("func_002dea90");
void func_002dea90(C* o) { o->vt = ti_action_po_jump_vtable; }
}  // namespace n002dea90

// 002deaa0 (was src/anon/tiny_auto80_harvest8_force0.cpp)
namespace n002deaa0 {
u32 func_00106420(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_00106420jjjjjjjj");
extern u8 ti_action_po_jump_vtable asm("ti_action_po_jump_vtable");
/*TARGET 002deaa0*/
// 0x00288f48: definition moved into src/anon/unit_00288b00.cpp

u32 Ti__ACTION_PO_JUMP__dtor_delete(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z31Ti__ACTION_PO_JUMP__dtor_deletejjjjjjjj");
// 0x00288f48: definition moved into src/anon/unit_00288b00.cpp

u32 Ti__ACTION_PO_JUMP__dtor_delete(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)&ti_action_po_jump_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r15;
    return ((u32(*)())func_00106420)();
}
}  // namespace n002deaa0

// 002deac0 (was src/anon/batch_w214.cpp)
namespace n002deac0 {
// 0x0019fb70: definition moved into src/anon/unit_0019fb70.cpp

f32 kn__vrandf_range(f32, f32) asm("kn__vrandf_range");
struct W214O { u8 pad[24]; f32 f; };
// Sets a random value between a and b (or a when equal), scaled by 0.01.
/*TARGET 002deac0*/
void set_float24_scaled(W214O* o, f32 a, f32 b) asm("set_float24_scaled");
void set_float24_scaled(W214O* o, f32 a, f32 b) {  // set_float24_scaled
    if (a == b) o->f = a;
    else o->f = kn__vrandf_range(a, b);
    o->f = o->f * 0.01f;
}
}  // namespace n002deac0

// 002deb18 (was src/anon/batch_w58.cpp)
namespace n002deb18 {
struct Vec4 { f32 x, y, z, w; } __attribute__((aligned(16)));
// 128-bit copy.
static inline void cpq(void* d, const void* s) {
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
}
// 0x002c1a58: definition moved into src/anon/unit_002c10e0.cpp

void Ti__ACTION_PO_JUMP__reset_jump_state(u32) asm("Ti__ACTION_PO_JUMP__reset_jump_state");
Vec4* YS__OBJ__get_pos(u32) asm("YS__OBJ__get_pos");
// obj_get_attach_or_alt
f32 ActPoJump_get_field24(u32) asm("ActPoJump_get_field24");
void func_0016ace0(u32, Vec4*) asm("func_0016ace0");
extern const f32 D_00375d40 asm("D_00375d40");
// Pooh jump action start: resets the jump state and sets the jump height from the action
// settings.
/*TARGET 002deb18*/
void Ti__ACTION_PO_JUMP__start(u32 action, u32 obj) asm("Ti__ACTION_PO_JUMP__start");
void Ti__ACTION_PO_JUMP__start(u32 action, u32 obj) {
    Vec4 v;
    Ti__ACTION_PO_JUMP__reset_jump_state(action);
    cpq(&v, YS__OBJ__get_pos(obj));  // obj_get_attach_or_alt
    f32 r = ActPoJump_get_field24(action);
    v.z = 0;
    v.y = -r * 100.0f - D_00375d40;
    func_0016ace0(obj, &v);
}
}  // namespace n002deb18

// 002deba0 (was src/anon/batch_w1958_nsa.cpp)
namespace n002deba0 {
struct A58b { u8 pad[0x588]; u32 x588; };
struct O58b { u8 pad[0x34]; s32 x34; s32 x38; };
struct V58e {
    f32 x, y, z, w;
    V58e() {}
    V58e& operator=(const V58e& o) { if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); return *this; }
    void normalize() {
        f32 len;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)" : "=f"(len) : "r"(this) : "$8", "memory");
    }
} __attribute__((aligned(16)));
static inline V58e operator+(const V58e& a, const V58e& b) {
    V58e r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder" : : "r"(&a), "r"(&b), "r"(&r) : "memory");
    return r;
}
void* YS__OBJ__get_pos(void*) asm("YS__OBJ__get_pos");
void Ti__MGJump__get_move_range(s32, f32*, f32*) asm("Ti__MGJump__get_move_range");
f32 kn__vrandf(f32) asm("kn__vrandf");
extern s32 ti_mini_game_current asm("ti_mini_game_current");
extern void* ys_player asm("ys_player");
/*TARGET 002deba0*/
// 0x002c04c8: definition moved into src/anon/unit_002bebd0.cpp

void Ti__ACTION_PO_JUMP__decide_way(O58b* o, A58b* act, f32 a, f32 b) asm("Ti__ACTION_PO_JUMP__decide_way");
// 0x002c04c8: definition moved into src/anon/unit_002bebd0.cpp

void Ti__ACTION_PO_JUMP__decide_way(O58b* o, A58b* act, f32 a, f32 b) {
    f32 lo, hi;
    if (act->x588 & 0x80) return;
    Ti__MGJump__get_move_range(ti_mini_game_current, &lo, &hi);
    lo *= 0.8f;
    hi *= 0.8f;
    f32* p = (f32*)YS__OBJ__get_pos(act);
    if (o->x38 != 0) {
        o->x38 = -1;
        f32 v = kn__vrandf(1.0f);
        s32 s;
        if (v < a) {
            if (o->x34 <= 0) o->x34 = 1;
            else o->x34 = -1;
            s = o->x38;
        } else if (v < a + b) {
            s = o->x38 = 0;
        } else {
            s = o->x38;
        }
        if (s >= 0) goto L;
        if (o->x34 >= 0) {
            if (hi <= *p) o->x34 = -1;
            if (o->x34 > 0) return;
        }
        if (*p <= lo) o->x34 = 1;
        return;
    }
L:
    {
        f32* q = (f32*)YS__OBJ__get_pos(ys_player);
        f32* m = (f32*)YS__OBJ__get_pos(act);
        o->x34 = (*q >= *m) ? 1 : -1;
        if (o->x34 >= 0 && hi <= *p) o->x34 = 0;
        if (o->x34 <= 0 && *p <= lo) o->x34 = 0;
    }
}
}  // namespace n002deba0

// 002ded60 (was never written: gap function)
namespace n002ded60 {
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

struct C { void* vt; s32 f4; s32 f8; f32 f12; f32 f16; f32 f20; u8 pad[32]; s32 f56; };
struct J { u8 pad[49]; u8 b49; u8 pad2[10]; f32 f60; f32 f64; f32 f68; };
struct K { void** vt; u8 pad[80]; u8 b84; u8 pad2[7]; f32 f92; };
void Ti__MGObj___OVR__destroy(u8*) asm("Ti__MGObj___OVR__destroy");

s32 func_002ded60(void) asm("func_002ded60");
s32 func_002ded60(void) { return 3; }
}  // namespace n002ded60

// 002ded68 (was never written: gap function)
namespace n002ded68 {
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

struct C { void* vt; s32 f4; s32 f8; f32 f12; f32 f16; f32 f20; u8 pad[32]; s32 f56; };
struct J { u8 pad[49]; u8 b49; u8 pad2[10]; f32 f60; f32 f64; f32 f68; };
struct K { void** vt; u8 pad[80]; u8 b84; u8 pad2[7]; f32 f92; };
void Ti__MGObj___OVR__destroy(u8*) asm("Ti__MGObj___OVR__destroy");

s32 func_002ded68(void) asm("func_002ded68");
s32 func_002ded68(void) { return 4; }
}  // namespace n002ded68

// 002ded70 (was never written: gap function)
namespace n002ded70 {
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

struct C { void* vt; s32 f4; s32 f8; f32 f12; f32 f16; f32 f20; u8 pad[32]; s32 f56; };
struct J { u8 pad[49]; u8 b49; u8 pad2[10]; f32 f60; f32 f64; f32 f68; };
struct K { void** vt; u8 pad[80]; u8 b84; u8 pad2[7]; f32 f92; };
void Ti__MGObj___OVR__destroy(u8*) asm("Ti__MGObj___OVR__destroy");

s32 func_002ded70(void) asm("func_002ded70");
s32 func_002ded70(void) { return 5; }
}  // namespace n002ded70

// 002ded78 (was never written: gap function)
namespace n002ded78 {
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

struct C { void* vt; s32 f4; s32 f8; f32 f12; f32 f16; f32 f20; u8 pad[32]; s32 f56; };
struct J { u8 pad[49]; u8 b49; u8 pad2[10]; f32 f60; f32 f64; f32 f68; };
struct K { void** vt; u8 pad[80]; u8 b84; u8 pad2[7]; f32 f92; };
void Ti__MGObj___OVR__destroy(u8*) asm("Ti__MGObj___OVR__destroy");

// Returns the object's movement vector scaled by its length, flattened onto the ground (z 0).
V func_002ded78(u8* self, MgYsObj* x) asm("func_002ded78");
V func_002ded78(u8* self, MgYsObj* x) {
    V r = *(V*)x->movement;
    r *= r.w;
    r.z = 0.0f;
    return r;
}
}  // namespace n002ded78

// 002deda8 (was src/anon/batch_w2393_nsa.cpp)
namespace n002deda8 {
struct W2393Obj;
void* YS__OBJ__get_pos(void*) asm("YS__OBJ__get_pos");
#define W2393QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct W2393V {
    f32 x, y, z, w;
    W2393V() {}
    W2393V(const W2393V& o) { W2393QCOPY(this, &o); }
    W2393V& operator=(const W2393V& o) { if (this != &o) W2393QCOPY(this, &o); return *this; }
    f32 length() const {
        f32 len;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0" : "=f"(len) : "r"(this) : "$8", "memory");
        return len;
    }
    f32 normalize() {
        f32 len;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)" : "=f"(len) : "r"(this) : "$8", "memory");
        return len;
    }
    void scale(f32 s) {
        asm volatile("lqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(this), "f"(s) : "$8", "memory");
    }
} __attribute__((aligned(16)));
struct W2393Ent { u8 pad0[16]; W2393V vel; };
typedef void (*W2393Fn)(W2393Obj*, W2393Ent*, f32);
typedef void (*W2393Fn2)(W2393Obj*, W2393Ent*);
struct W2393Obj { void** vt; u8 pad4[36]; f32 f40; };
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
extern const f32 D_00375d40 asm("D_00375d40");
s32 ActPoJump_get_field30(W2393Obj*) asm("_Z21ActPoJump_get_field30Pv");
f32 ActPoJump_get_field24(W2393Obj*) asm("_Z21ActPoJump_get_field24Pv");
f32 mgjump_clamp_to_move_range_global(W2393Obj*, f32) asm("mgjump_clamp_to_move_range_global");
/*TARGET 002deda8*/
/* 002deda8: scales the entity velocity by its w, snaps x to the height from mgjump_clamp_to_move_range_global (two
   paths, kept apart so cross-jumping only merges from the v.x store on), then recomputes y and
   renormalises the velocity, keeping its length in w. */
void func_002deda8(W2393Obj* self, W2393Ent* e) asm("func_002deda8");
/* 002deda8: scales the entity velocity by its w, snaps x to the height from mgjump_clamp_to_move_range_global (two
   paths, kept apart so cross-jumping only merges from the v.x store on), then recomputes y and
   renormalises the velocity, keeping its length in w. */
void func_002deda8(W2393Obj* self, W2393Ent* e) {
    W2393V* pos = (W2393V*)YS__OBJ__get_pos(e);
    W2393V v = e->vel;
    v.scale(v.w);
    f32 old = self->f40;
    if (ActPoJump_get_field30(self)) {
        f32 h = mgjump_clamp_to_move_range_global(self, pos->x);
        v.x = h - pos->x;
        ((W2393Fn)self->vt[9])(self, e, h);
    } else {
        f32 t = pos->x + v.x;
        t = mgjump_clamp_to_move_range_global(self, t);
        v.x = t - pos->x;
        ((W2393Fn)self->vt[9])(self, e, t);
    }
    if (old >= 0.0f && self->f40 < 0.0f) ((W2393Fn2)self->vt[14])(self, e);
    f32 g = ActPoJump_get_field24(self);
    v.y = (-g * 100.0f - D_00375d40 - pos->y) / dk_vsync_func_frame_time;
    v.z = 0.0f;
    e->vel = v;
    f32 len = e->vel.length();
    e->vel.normalize();
    e->vel.w = len;
}
}  // namespace n002deda8

// 002def70 (was src/anon/auto80_199_queue.cpp)
namespace n002def70 {
// Pooh jump action landing: starts the landing motion and the follow-up motion on the
// object.
/*TARGET 002def70*/
void Ti__ACTION_PO_JUMP__on_land(u32 action, u32 obj) asm("_Z27Ti__ACTION_PO_JUMP__on_landjj");
void Ti__ACTION_PO_JUMP__on_land(u32 action, u32 obj) {
    u32 a = obj + 320;
    f32 z = 0.0f;

    u32 v = call_vt_48(action);
    ((u32(*)(u32, u32, f32, f32))YS__MOTION__start_2)(a, v, z, z);

    v = call_vt_40(action);
    ((u32(*)(u32, u32, u32, f32, f32))func_0017f5e0)(a, v, 0, z, z);
}
}  // namespace n002def70

// 002deff0 (was never written: gap function)
namespace n002deff0 {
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

struct C { void* vt; s32 f4; s32 f8; f32 f12; f32 f16; f32 f20; u8 pad[32]; s32 f56; };
struct J { u8 pad[49]; u8 b49; u8 pad2[10]; f32 f60; f32 f64; f32 f68; };
struct K { void** vt; u8 pad[80]; u8 b84; u8 pad2[7]; f32 f92; };
void Ti__MGObj___OVR__destroy(u8*) asm("Ti__MGObj___OVR__destroy");

// Starts the motion returned by the action's virtual slot 11 with an 8 frame blend.
void func_002deff0(void*** o, u8* p) asm("func_002deff0");
void func_002deff0(void*** o, u8* p) {
    u8* m = p + 320;
    u32 v = ((u32 (*)(void*))(*o)[11])(o);
    YS__MOTION__start_2(m, v, 8.0f, 0.0f);
}
}  // namespace n002deff0

// 002df038 (was never written: gap function)
namespace n002df038 {
void func_002df038(void) asm("func_002df038");
void func_002df038(void) {}
}  // namespace n002df038

// 002df040 (was src/anon/batch_w1552.cpp)
namespace n002df040 {
struct V4_df040 {
    f32 x, y, z, w;
    V4_df040() {}
    V4_df040(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {}
    V4_df040(const V4_df040& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    V4_df040& operator=(const V4_df040& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); return *this; }
} __attribute__((aligned(16)));
void func_0016aef0(u8*, V4_df040*) asm("func_0016aef0");
V4_df040* YS__OBJ__get_pos(u8*) asm("YS__OBJ__get_pos");
void func_0016ace0(u8*, V4_df040*) asm("func_0016ace0");
void func_002deda8(u8*, u8*) asm("func_002deda8");
// Pooh jump action: faces forward and moves Pooh to the jump depth.
/*TARGET 002df040*/
void Ti__ACTION_PO_JUMP__control(u8* actPoJump, u8* a1) asm("Ti__ACTION_PO_JUMP__control");
void Ti__ACTION_PO_JUMP__control(u8* actPoJump, u8* a1) {
    V4_df040 v(0.0f, 0.0f, -1.0f, 0.0f);
    func_0016aef0(a1, &v);
    v = *YS__OBJ__get_pos(a1);
    v.z = ((ActPoJump*)actPoJump)->field_14;
    func_0016ace0(a1, &v);
    func_002deda8(actPoJump, a1);
}
}  // namespace n002df040

// 002df0d0 (was never written: gap function)
namespace n002df0d0 {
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

struct C { void* vt; s32 f4; s32 f8; f32 f12; f32 f16; f32 f20; u8 pad[32]; s32 f56; };
struct J { u8 pad[49]; u8 b49; u8 pad2[10]; f32 f60; f32 f64; f32 f68; };
struct K { void** vt; u8 pad[80]; u8 b84; u8 pad2[7]; f32 f92; };
void Ti__MGObj___OVR__destroy(u8*) asm("Ti__MGObj___OVR__destroy");

void func_002df0d0(void) asm("func_002df0d0");
void func_002df0d0(void) {}
}  // namespace n002df0d0

// 002df0d8 (was src/anon/batch_w48.cpp)
namespace n002df0d8 {
// 0x002bcbf0: definition moved into src/anon/unit_002bc978.cpp

struct VObj { s32 (**vt)(VObj*); };
// Pooh minigame: returns 1 if the object is not in the action's motion yet and its
// motion time is at least 8.
/*TARGET 002df0d8*/
s32 mgpooh_motion_off_action_time_ge_8(VObj* o, u8* b) asm("mgpooh_motion_off_action_time_ge_8");
s32 mgpooh_motion_off_action_time_ge_8(VObj* o, u8* b) {
    YsMotion* s = (YsMotion*)((MgYsObj*)b)->motion;
    s32 x = s->cur;
    s32 r = 0;
    if (x != ((s32 (*)(VObj*))(((void**)o->vt)[12]))(o)) {
        if (s->time >= 8.0f) r = 1;
    }
    return r;
}
}  // namespace n002df0d8

// 002df140 (was src/anon/tiny_wrappers_imp.cpp)
namespace n002df140 {
u32 Ti__MGJump__get_cord(u32, u32, u32, u32) asm("_Z20Ti__MGJump__get_cordjjjj");
/*TARGET 002df140*/
// 0x002be408: definition moved into src/anon/unit_002be020.cpp

u32 mgjump_current_get_cord(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23mgjump_current_get_cordjjjj");
// 0x002be408: definition moved into src/anon/unit_002be020.cpp

extern u32 ti_mini_game_current asm("ti_mini_game_current");
u32 mgjump_current_get_cord(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r15 = 0u;
    r4 = ti_mini_game_current;
    return Ti__MGJump__get_cord(r4, r5, r6, r7);
}
}  // namespace n002df140

// 002df160 (was src/anon/batch_w21.cpp)
namespace n002df160 {
/*TARGET 002df160*/
// 0x002db8e8: definition moved into src/anon/unit_002da040.cpp

void Ti__ACTION_PO_JUMP__reset_jump_state(f32* p) asm("Ti__ACTION_PO_JUMP__reset_jump_state");
// 0x002db8e8: definition moved into src/anon/unit_002da040.cpp

void Ti__ACTION_PO_JUMP__reset_jump_state(f32* p) {
    p[8] = 0.0f;
    f32 a = p[6];
    f32 b = p[8];
    ((u8*)p)[48] = 0;
    ((u8*)p)[49] = 0;
    p[7] = a;
    p[10] = b;
    p[9] = a;
    p[11] = b;
}
}  // namespace n002df160

// 002df188 (was never written: gap function)
namespace n002df188 {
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

struct C { void* vt; s32 f4; s32 f8; f32 f12; f32 f16; f32 f20; u8 pad[32]; s32 f56; };
struct J { u8 pad[49]; u8 b49; u8 pad2[10]; f32 f60; f32 f64; f32 f68; };
struct K { void** vt; u8 pad[80]; u8 b84; u8 pad2[7]; f32 f92; };
void Ti__MGObj___OVR__destroy(u8*) asm("Ti__MGObj___OVR__destroy");

f32 func_002df188(u8* o) asm("func_002df188");
f32 func_002df188(u8* o) { return ((ActPoJump*)o)->field_18; }
}  // namespace n002df188

// 002df190 (was never written: gap function)
namespace n002df190 {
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

struct C { void* vt; s32 f4; s32 f8; f32 f12; f32 f16; f32 f20; u8 pad[32]; s32 f56; };
struct J { u8 pad[49]; u8 b49; u8 pad2[10]; f32 f60; f32 f64; f32 f68; };
struct K { void** vt; u8 pad[80]; u8 b84; u8 pad2[7]; f32 f92; };
void Ti__MGObj___OVR__destroy(u8*) asm("Ti__MGObj___OVR__destroy");

f32 func_002df190(u8* o) asm("func_002df190");
f32 func_002df190(u8* o) { return ((ActPoJump*)o)->field_28; }
}  // namespace n002df190

// 002df198 (was src/anon/misc_2.cpp)
namespace n002df198 {
/*TARGET 002df198*/
// 0x002d9208: definition moved into src/anon/unit_002d6f70.cpp

u8 ActPoJump_get_field30(void* self) asm("_Z21ActPoJump_get_field30Pv");
// 0x002d9208: definition moved into src/anon/unit_002d6f70.cpp

u8 ActPoJump_get_field30(void* self) { return (u8)(((ActPoJump*)self)->field_30); }
}  // namespace n002df198

// 002df1a0 (was src/anon/misc_2.cpp)
namespace n002df1a0 {
/*TARGET 002df1a0*/
f32 ActPoJump_get_field24(void* self) asm("_Z21ActPoJump_get_field24Pv");
f32 ActPoJump_get_field24(void* self) { return (f32)(((ActPoJump*)self)->field_24); }
}  // namespace n002df1a0

// 002df1a8 (was src/anon/tiny_wrappers_imp.cpp)
namespace n002df1a8 {
u32 Ti__MGJump__clamp_to_move_range(u32, u32, u32, u32) asm("_Z31Ti__MGJump__clamp_to_move_rangejjjj");
/*TARGET 002df1a8*/
u32 mgjump_clamp_to_move_range_global(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z33mgjump_clamp_to_move_range_globaljjjj");
extern u32 ti_mini_game_current asm("ti_mini_game_current");
u32 mgjump_clamp_to_move_range_global(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r15 = 0u;
    r4 = ti_mini_game_current;
    return Ti__MGJump__clamp_to_move_range(r4, r5, r6, r7);
}
}  // namespace n002df1a8

// 002df1c8 (was never written: gap function)
namespace n002df1c8 {
struct P;
struct O {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void s10(); virtual void s11(); virtual void s12();
    virtual void land(P*);
    virtual void s14();
    virtual void jump(P*, s32);
    virtual s32 ready(P*, f32);
    virtual void wait(P*, f32, f32, f32);
    u8 pad0[12];
    f32 grav;
    u8 pad1[4];
    f32 top;
    f32 base;
    f32 v0;
    f32 y;
    f32 vel;
    f32 time;
    u8 onGround;
    u8 big;
};
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
extern u8* ti_mini_game_current asm("ti_mini_game_current");
void* mgjump_current_get_cord(O*) asm("mgjump_current_get_cord");
f32 Ti__Cord__get_vertical_pos(void*, f32) asm("Ti__Cord__get_vertical_pos");
u8* config(u8*) asm("_ZN2Ti6MGJump6configEv");
void set_float24_scaled(O*, f32, f32) asm("set_float24_scaled");
void Ti__ACTION_PO_JUMP__start(O*, P*) asm("Ti__ACTION_PO_JUMP__start");

struct Q { u8 pad[52]; s32 f52; };
// Jump physics step of Pooh in the 100 Acre Wood jump game: from the cord height works
// out the jump speed, applies gravity and switches between wait, ready, jump and land
// states.
void func_002df1c8(O* o, P* p, f32 x) asm("func_002df1c8");
void func_002df1c8(O* o, P* p, f32 x)
{
    void* fld = mgjump_current_get_cord(o);
    x *= 0.01f;
    f32 h = Ti__Cord__get_vertical_pos(fld, x);
    f32 h1 = Ti__Cord__get_vertical_pos(fld, x + 0.2f);
    f32 h2 = Ti__Cord__get_vertical_pos(fld, x - 0.2f);
    if (h < h1) h = h1;
    if (h < h2) h = h2;
    if (o->onGround) {
        o->wait(p, o->time, x, 0.0f);
        if (o->ready(p, o->time)) {
            f32 d = o->top - o->base;
            o->onGround = 0;
            o->base = h;
            o->y = h;
            o->vel = 0.0f;
            o->time = 0.0f;
            o->v0 = __builtin_sqrtf((o->grav + o->grav) * d);
            o->jump(p, 0);
        } else {
            o->y = h;
            o->time += dk_vsync_func_frame_time;
        }
        return;
    }
    f32 t = o->time / 60.0f;
    o->vel = o->v0 - o->grav * t;
    o->y = o->base + o->v0 * t - o->grav * 0.5f * t * t;
    o->time += dk_vsync_func_frame_time;
    if (o->vel < 0.0f && o->y <= h) {
        o->y = h;
        o->onGround = 1;
        o->time = 0.0f;
        o->land(p);
        o->big = 0;
    }
}
}  // namespace n002df1c8

// 002df3f0 (was never written: gap function)
namespace n002df3f0 {
struct P;
struct O {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void s10(); virtual void s11(); virtual void s12();
    virtual void land(P*);
    virtual void s14();
    virtual void jump(P*, s32);
    virtual s32 ready(P*, f32);
    virtual void wait(P*, f32, f32, f32);
    u8 pad0[12];
    f32 grav;
    u8 pad1[4];
    f32 top;
    f32 base;
    f32 v0;
    f32 y;
    f32 vel;
    f32 time;
    u8 onGround;
    u8 big;
};
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
extern u8* ti_mini_game_current asm("ti_mini_game_current");
void* mgjump_current_get_cord(O*) asm("mgjump_current_get_cord");
f32 Ti__Cord__get_vertical_pos(void*, f32) asm("Ti__Cord__get_vertical_pos");
u8* config(u8*) asm("_ZN2Ti6MGJump6configEv");
void set_float24_scaled(O*, f32, f32) asm("set_float24_scaled");
void Ti__ACTION_PO_JUMP__start(O*, P*) asm("Ti__ACTION_PO_JUMP__start");

struct Q { u8 pad[52]; s32 f52; };
// Jump minigame: places Tigger at his start position from the config.
void func_002df3f0(O* o, P* p) asm("func_002df3f0");
void func_002df3f0(O* o, P* p)
{
    u8* g = ti_mini_game_current;
    u8* c = config(g);
    set_float24_scaled(o, ((TiMgJumpConfig*)c)->tigger_start_a, ((TiMgJumpConfig*)config(g))->tigger_start_b);
    Ti__ACTION_PO_JUMP__start(o, p);
    ((Q*)o)->f52 = 1;
}
}  // namespace n002df3f0

// 002df470 (was src/anon/batch_w52.cpp)
namespace n002df470 {
// 0x002d4868: definition moved into src/anon/unit_002d4548.cpp

void Ti__ACTION_PO_JUMP__on_land(u8*, u32) asm("Ti__ACTION_PO_JUMP__on_land");
u8* func_002dc7c8(u32) asm("func_002dc7c8");
void set_float24_scaled(u8*, f32, f32) asm("set_float24_scaled");
// set_float24_scaled
void Ti__ACTION_PO_JUMP__decide_way(u8*, u32, f32, f32) asm("Ti__ACTION_PO_JUMP__decide_way");
extern u32 ti_mini_game_current asm("ti_mini_game_current");
// Pooh jump onto Tigger: does the normal landing and sets the Tigger bounce values from
// the minigame settings.
/*TARGET 002df470*/
void Ti__ACTION_PO_JUMP_TIGGER__on_land(u8* p, u32 b) asm("Ti__ACTION_PO_JUMP_TIGGER__on_land");
void Ti__ACTION_PO_JUMP_TIGGER__on_land(u8* p, u32 b) {
    Ti__ACTION_PO_JUMP__on_land(p, b);
    u32 g = ti_mini_game_current;
    TiMgJumpConfig* tiMgJumpConfig = (TiMgJumpConfig*)func_002dc7c8(g);
    TiMgJumpConfig* startCfgB = (TiMgJumpConfig*)func_002dc7c8(g);
    set_float24_scaled(p, tiMgJumpConfig->tigger_start_a, startCfgB->tigger_start_b);  // set_float24_scaled
    TiMgJumpConfig* wayCfgA = (TiMgJumpConfig*)func_002dc7c8(g);
    TiMgJumpConfig* wayCfgB = (TiMgJumpConfig*)func_002dc7c8(g);
    Ti__ACTION_PO_JUMP__decide_way(p, b, wayCfgA->tigger_way_a, wayCfgB->tigger_way_b);
}
}  // namespace n002df470

// 002df500 (was src/anon/batch_w1965.cpp)
namespace n002df500 {
#define W1965bQCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct W1965bV {
    f32 x, y, z, w;
    W1965bV() {}
    W1965bV(const W1965bV& o) { W1965bQCOPY(this, &o); }
    W1965bV& operator=(const W1965bV& o) { if (this != &o) W1965bQCOPY(this, &o); return *this; }
    W1965bV operator-(const W1965bV& b) const {
        W1965bV r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
    W1965bV& operator*=(f32 s) {
        asm volatile("lqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(this), "f"(s) : "$8", "memory");
        return *this;
    }
    f32 length() const {
        f32 len;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0" : "=f"(len) : "r"(this) : "$8", "memory");
        return len;
    }
    f32 normalize() {
        f32 r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
                     : "=f"(r) : "r"(this) : "$8", "memory");
        return r;
    }
} __attribute__((aligned(16)));
struct W1965bPrm { u8 pad[216]; f32 f216; u8 pad2[16]; f32 f236; };
struct W1965bCtl { u8 pad[52]; s32 i52; s32 i56; };
struct W1965bBod { u8 pad[16]; W1965bV vel; };
struct W1965bBodV { u8 pad[16]; f32 vx; u8 pad2[8]; f32 spd; };
extern s32 ti_mini_game_current asm("ti_mini_game_current");
extern u8* ys_player asm("ys_player");
W1965bV* w1965_pos(void*) asm("YS__OBJ__get_pos");
void Ti__ACTION_PO_JUMP__control(void) asm("Ti__ACTION_PO_JUMP__control");
W1965bPrm* func_002dc7c8(s32) asm("func_002dc7c8");
void Ti__MGJump__get_move_range(s32, f32*, f32*) asm("Ti__MGJump__get_move_range");
// Pooh jumping minigame, Tigger action: same as the Roo version with Tigger's step and
// near distance; steers Pooh sideways inside 95% of the move range and flags when the
// player is close.
/*TARGET 002df500*/
void Ti__ACTION_PO_JUMP_TIGGER__control(W1965bCtl* a, W1965bBod* b) asm("Ti__ACTION_PO_JUMP_TIGGER__control");
void Ti__ACTION_PO_JUMP_TIGGER__control(W1965bCtl* a, W1965bBod* b)
{
    Ti__ACTION_PO_JUMP__control();
    s32 id = ti_mini_game_current;
    W1965bV p = *w1965_pos(b);
    W1965bV* vel = &b->vel;
    p.x += func_002dc7c8(id)->f216 * (f32)a->i52;
    f32 lo, hi;
    Ti__MGJump__get_move_range(id, &lo, &hi);
    hi *= 0.95f;
    lo *= 0.95f;
    if (hi < p.x) p.x = hi;
    if (p.x < lo) p.x = lo;
    *vel *= ((W1965bBodV*)b)->spd;
    ((W1965bBodV*)b)->vx = p.x - w1965_pos(b)->x;
    f32 len = vel->length();
    vel->normalize();
    ((W1965bBodV*)b)->spd = len;
    if (a->i56 == 0) {
        W1965bV d = *w1965_pos(ys_player) - p;
        f32 dl = d.length();
        if (dl <= func_002dc7c8(id)->f236) a->i56 = 1;
    }
}
}  // namespace n002df500

// 002df6d8 (was src/anon/perm_002df6d8.cpp)
namespace n002df6d8 {
typedef unsigned char u8;
typedef signed int s32;
typedef float f32;
extern s32 ti_mini_game_current asm("ti_mini_game_current");
extern u8 D_00362c08[] asm("D_00362c08");
s32 YS__VOICE__is_play(s32) asm("YS__VOICE__is_play");
u8 *func_002dc7c8(s32) asm("func_002dc7c8");
void Ti__play_voice_rand(f32, void *, s32, void *) asm("Ti__play_voice_rand");
typedef struct W
{
  u8 pad[0x9b8];
  s32 h;
} W;
// Jumping minigame, Tigger jump: plays a random voice unless one is already playing.
/*TARGET 002df6d8*/
void Ti__ACTION_PO_JUMP_TIGGER__on_jump(void *action, W *p) asm("Ti__ACTION_PO_JUMP_TIGGER__on_jump");
void Ti__ACTION_PO_JUMP_TIGGER__on_jump(void *action, W *p)
{
  s32 r;
  u8 *new_var2;
  s32 g = ti_mini_game_current;
  u8 *new_var;
  s32 h;
  r = 0;
  h = p->h;
  new_var2 = D_00362c08;
  if (h)
  {
    r = YS__VOICE__is_play(h);
  }
  if (!((u8) r))
  {
    new_var = new_var2;
    Ti__play_voice_rand(((TiMgJumpConfig *) func_002dc7c8(g))->voice_param, p, 6, new_var);
  }
}
}  // namespace n002df6d8

// 002df758 (was src/anon/auto80_199_queue.cpp)
namespace n002df758 {
// Pooh minigame: starts Pooh's jump towards Roo using the Roo start values from the
// minigame config, then the common jump start.
/*TARGET 002df758*/
void Ti__ACTION_PO_JUMP_ROO__start(u32 a0, u32 obj) asm("_Z29Ti__ACTION_PO_JUMP_ROO__startjj");
void Ti__ACTION_PO_JUMP_ROO__start(u32 actPoJump, u32 obj) {
    u32 p = ti_mini_game_current;
    TiMgJumpConfig* s = (TiMgJumpConfig*)func_002dc7c8(p);
    TiMgJumpConfig* t = (TiMgJumpConfig*)func_002dc7c8(p);

    set_float24_scaled(actPoJump, s->roo_start_a, t->roo_start_b);  // set_float24_scaled
    Ti__ACTION_PO_JUMP__start(actPoJump, obj);
    ((ActPoJump*)actPoJump)->dir = 0xffffffffu;
}
}  // namespace n002df758

// 002df7d8 (was src/anon/batch_w53.cpp)
namespace n002df7d8 {
extern u32 ti_mini_game_current asm("ti_mini_game_current");
void Ti__ACTION_PO_JUMP__on_land(u8*) asm("Ti__ACTION_PO_JUMP__on_land");
u8* func_002dc7c8(u32) asm("func_002dc7c8");
void set_float24_scaled(u8*, f32, f32) asm("set_float24_scaled");
// set_float24_scaled
void Ti__ACTION_PO_JUMP__decide_way(u8*, u32, f32, f32) asm("Ti__ACTION_PO_JUMP__decide_way");
/*TARGET 002df7d8*/
// 0x002db808: definition moved into src/anon/unit_002da040.cpp

void Ti__ACTION_PO_JUMP_ROO__on_land(u8* p, u32 b) asm("Ti__ACTION_PO_JUMP_ROO__on_land");
// 0x002db808: definition moved into src/anon/unit_002da040.cpp

void Ti__ACTION_PO_JUMP_ROO__on_land(u8* p, u32 b) {
    Ti__ACTION_PO_JUMP__on_land(p);
    u32 s = ti_mini_game_current;
    TiMgJumpConfig* tiMgJumpConfig = (TiMgJumpConfig*)func_002dc7c8(s);
    TiMgJumpConfig* startCfgB = (TiMgJumpConfig*)func_002dc7c8(s);
    set_float24_scaled(p, tiMgJumpConfig->roo_start_a, startCfgB->roo_start_b);  // set_float24_scaled
    TiMgJumpConfig* wayCfgA = (TiMgJumpConfig*)func_002dc7c8(s);
    TiMgJumpConfig* wayCfgB = (TiMgJumpConfig*)func_002dc7c8(s);
    Ti__ACTION_PO_JUMP__decide_way(p, b, wayCfgA->roo_way_a, wayCfgB->roo_way_b);
}
}  // namespace n002df7d8

// 002df868 (was src/anon/batch_w293.cpp)
namespace n002df868 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QWord {
    f32 v[4];
    QWord() {}
    QWord(const QWord& o) { QCOPY(this, &o); }
} __attribute__((aligned(16)));
static inline QWord Sub(const QWord& a, const QWord& b)
{
    QWord r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline void ScaleIn(QWord* a, f32 k)
{
    asm volatile("lqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(a), "f"(k) : "$8", "memory");
}
static inline f32 Length(const QWord* v)
{
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0" : "=f"(r) : "r"(v) : "$8", "memory");
    return r;
}
static inline void Normalize(QWord* v)
{
    asm volatile("lqc2 $vf1, 0(%0)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, $f0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%0)" : : "r"(v) : "$8", "$f0", "memory");
}
extern u8* ti_mini_game_current asm("ti_mini_game_current");
extern u8* ys_player asm("ys_player");
void Ti__ACTION_PO_JUMP__control(u8*, u8*) asm("Ti__ACTION_PO_JUMP__control");
QWord* YS__OBJ__get_pos(u8*) asm("YS__OBJ__get_pos");
// obj_get_attach_or_alt
u8* func_002dc7c8(u8*) asm("func_002dc7c8");
void Ti__MGJump__get_move_range(u8*, f32*, f32*) asm("Ti__MGJump__get_move_range");
// Pooh jumping minigame, Roo action: runs the shared jump control, then steers Pooh
// sideways by Roo's step in the jump direction, clamped to 95% of the move range, and
// sets the near-player flag once the player comes within Roo's near distance.
/*TARGET 002df868*/
void Ti__ACTION_PO_JUMP_ROO__control(u8* s, u8* o) asm("Ti__ACTION_PO_JUMP_ROO__control");
void Ti__ACTION_PO_JUMP_ROO__control(u8* s, u8* o)
{
    Ti__ACTION_PO_JUMP__control(s, o);
    u8* m = ti_mini_game_current;
    QWord t = *YS__OBJ__get_pos(o);  // obj_get_attach_or_alt
    QWord* d = (QWord*)((MgYsObj*)o)->movement;
    t.v[0] = t.v[0] + ((TiMgJumpConfig*)func_002dc7c8(m))->roo_step * (f32)((ActPoJump*)s)->dir;
    f32 lo, hi;
    Ti__MGJump__get_move_range(m, &lo, &hi);
    hi *= 0.95f;
    lo *= 0.95f;
    if (hi < t.v[0]) t.v[0] = hi;
    if (t.v[0] < lo) t.v[0] = lo;
    ScaleIn(d, ((MgYsObj*)o)->movement[3]);
    ((MgYsObj*)o)->movement[0] = t.v[0] - YS__OBJ__get_pos(o)->v[0];
    f32 len = Length(d);
    Normalize(d);
    ((MgYsObj*)o)->movement[3] = len;
    if (((ActPoJump*)s)->player_near == 0) {
        QWord e = Sub(*YS__OBJ__get_pos(ys_player), t);  // obj_get_attach_or_alt
        f32 dist = Length(&e);
        if (dist <= ((TiMgJumpConfig*)func_002dc7c8(m))->roo_near_dist) ((ActPoJump*)s)->player_near = 1;
    }
}
}  // namespace n002df868

// 002dfa40 (was src/anon/perm_002dfa40.cpp)
namespace n002dfa40 {
typedef unsigned char u8;
typedef signed int s32;
typedef float f32;
extern s32 ti_mini_game_current asm("ti_mini_game_current");
extern u8 D_00362c00[] asm("D_00362c00");
s32 YS__VOICE__is_play(s32) asm("YS__VOICE__is_play");
u8 *func_002dc7c8(s32) asm("func_002dc7c8");
void Ti__play_voice_rand(f32, void *, s32, void *) asm("Ti__play_voice_rand");
typedef struct W
{
  u8 pad[0x9b8];
  s32 h;
} W;
inline f32 inline_fn(s32 miniGame)
{
  return ((f32 *) func_002dc7c8(miniGame))[0xcc / 4];
}
// Jumping minigame, Roo jump: plays a random voice unless one is already playing.
/*TARGET 002dfa40*/
void Ti__ACTION_PO_JUMP_ROO__on_jump(void *action, W *p) asm("Ti__ACTION_PO_JUMP_ROO__on_jump");
void Ti__ACTION_PO_JUMP_ROO__on_jump(void *action, W *p)
{
  s32 r;
  s32 g = ti_mini_game_current;
  u8 *new_var;
  s32 h;
  r = 0;
  h = p->h;
  new_var = D_00362c00;
  if (h)
  {
    r = YS__VOICE__is_play(h);
  }
  if (!((u8) r))
  {
    Ti__play_voice_rand(inline_fn(g), p, 6, new_var);
  }
}
}  // namespace n002dfa40

// 002dfac0 (was src/anon/batch_w212.cpp)
namespace n002dfac0 {
extern void obj_init_with_floats(f32, f32) asm("obj_init_with_floats");
extern u32 ti_action_po_jump_player_vtable asm("ti_action_po_jump_player_vtable");
// Pooh jump player action constructor: builds the base action, sets flag 0x800 and its vtable.
/*TARGET 002dfac0*/
void Ti__ACTION_PO_JUMP_PLAYER__ACTION_PO_JUMP_PLAYER(u32* t) asm("Ti__ACTION_PO_JUMP_PLAYER__ACTION_PO_JUMP_PLAYER");
void Ti__ACTION_PO_JUMP_PLAYER__ACTION_PO_JUMP_PLAYER(u32* t) {
    obj_init_with_floats(0.0f, 50.0f);  // obj_init_with_floats
    t[2] |= 0x800;
    t[0] = (u32)&ti_action_po_jump_player_vtable;
}
}  // namespace n002dfac0

// 002dfb10 (was src/anon/batch_w212.cpp)
namespace n002dfb10 {
extern void obj_init_with_floats(f32, f32) asm("obj_init_with_floats");
extern u32 ti_action_po_jump_player_vtable asm("ti_action_po_jump_player_vtable");
// Pooh jump player action constructor (second copy): builds the base action, sets flag 0x800 and its vtable.
/*TARGET 002dfb10*/
void Ti__ACTION_PO_JUMP_PLAYER__ACTION_PO_JUMP_PLAYER_2(u32* t) asm("Ti__ACTION_PO_JUMP_PLAYER__ACTION_PO_JUMP_PLAYER_2");
void Ti__ACTION_PO_JUMP_PLAYER__ACTION_PO_JUMP_PLAYER_2(u32* t) {
    obj_init_with_floats(0.0f, 50.0f);  // obj_init_with_floats
    t[2] |= 0x800;
    t[0] = (u32)&ti_action_po_jump_player_vtable;
}
}  // namespace n002dfb10

// 002dfb60 (was never written: gap function)
namespace n002dfb60 {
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

struct C { void* vt; s32 f4; s32 f8; f32 f12; f32 f16; f32 f20; u8 pad[32]; s32 f56; };
struct J { u8 pad[49]; u8 b49; u8 pad2[10]; f32 f60; f32 f64; f32 f68; };
struct K { void** vt; u8 pad[80]; u8 b84; u8 pad2[7]; f32 f92; };
void Ti__MGObj___OVR__destroy(u8*) asm("Ti__MGObj___OVR__destroy");

s32 func_002dfb60(u8* o) asm("func_002dfb60");
s32 func_002dfb60(u8* o) { return o[49] ? 3 : 154; }
}  // namespace n002dfb60

// 002dfb78 (was never written: gap function)
namespace n002dfb78 {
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

struct C { void* vt; s32 f4; s32 f8; f32 f12; f32 f16; f32 f20; u8 pad[32]; s32 f56; };
struct J { u8 pad[49]; u8 b49; u8 pad2[10]; f32 f60; f32 f64; f32 f68; };
struct K { void** vt; u8 pad[80]; u8 b84; u8 pad2[7]; f32 f92; };
void Ti__MGObj___OVR__destroy(u8*) asm("Ti__MGObj___OVR__destroy");

s32 func_002dfb78(u8* o) asm("func_002dfb78");
s32 func_002dfb78(u8* o) { return o[49] ? 4 : 155; }
}  // namespace n002dfb78

// 002dfb90 (was never written: gap function)
namespace n002dfb90 {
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

struct C { void* vt; s32 f4; s32 f8; f32 f12; f32 f16; f32 f20; u8 pad[32]; s32 f56; };
struct J { u8 pad[49]; u8 b49; u8 pad2[10]; f32 f60; f32 f64; f32 f68; };
struct K { void** vt; u8 pad[80]; u8 b84; u8 pad2[7]; f32 f92; };
void Ti__MGObj___OVR__destroy(u8*) asm("Ti__MGObj___OVR__destroy");

s32 func_002dfb90(u8* o) asm("func_002dfb90");
s32 func_002dfb90(u8* o) { return o[49] ? 5 : 156; }
}  // namespace n002dfb90

// 002dfba8 (was src/anon/batch_w99.cpp)
namespace n002dfba8 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct V2dfb {
    f32 x, y, z, w;
    V2dfb& operator=(const V2dfb& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
struct P2dfb {
    u8 pad[24]; f32 f24; u8 pad2[21]; u8 b49; u8 pad3[10]; f32 f60; f32 f64; f32 f68; u32 w72;
    u8 pad4[8]; u8 b84; u8 pad5[3]; f32 f88; f32 f92; u32 w96; u8 pad6[12]; V2dfb pos;
};
extern u32 ti_mini_game_current asm("ti_mini_game_current");
f32 Ti__MGJump__cfg_get_field10(u32, s32) asm("Ti__MGJump__cfg_get_field10");
void Ti__ACTION_PO_JUMP__start(P2dfb*, u8*) asm("Ti__ACTION_PO_JUMP__start");
V2dfb* func_0016c028_2dfba8(u8*) asm("YS__OBJ__get_pos");
f32* func_002dc7c8(u32) asm("func_002dc7c8");
// Jumping minigame, player jump start: sets the jump speed from the minigame settings
// (in percent), starts the base jump, clears its state, remembers the start position and
// reads the jump limits from the settings.
/*TARGET 002dfba8*/
void Ti__ACTION_PO_JUMP_PLAYER__start(P2dfb* p, u8* o) asm("Ti__ACTION_PO_JUMP_PLAYER__start");
void Ti__ACTION_PO_JUMP_PLAYER__start(P2dfb* p, u8* o)
{
    u32 m = ti_mini_game_current;
    f32 k = 0.01f;
    p->f24 = Ti__MGJump__cfg_get_field10(m, 0) * k;
    Ti__ACTION_PO_JUMP__start(p, o);
    p->b49 = 0;
    p->w72 = 0;
    p->b84 = 0;
    p->pos = *func_0016c028_2dfba8(o);
    p->w96 = 0;
    p->f24 = Ti__MGJump__cfg_get_field10(m, 0) * k;
    p->f88 = 10.0f;
    p->f92 = func_002dc7c8(m)[36];
    p->f60 = func_002dc7c8(m)[1];
    p->f64 = func_002dc7c8(m)[2];
    p->f68 = func_002dc7c8(m)[3];
}
}  // namespace n002dfba8

// 002dfcb0 (was src/anon/batch_w280.cpp)
namespace n002dfcb0 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QWord {
    union { u32 v[4]; f32 f[4]; };
    QWord() {}
    QWord(f32 x, f32 y, f32 z, f32 w) { f[0] = x; f[1] = y; f[2] = z; f[3] = w; }
    QWord(const QWord& o) { QCOPY(this, &o); }
    QWord& operator=(const QWord& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
static inline void QZero(QWord* p)
{
    asm volatile("vsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(p) : "memory");
}
extern u8* ti_mini_game_current asm("ti_mini_game_current");
void func_0016aef0(u8*, QWord*) asm("func_0016aef0");
QWord* YS__OBJ__get_pos(u8*) asm("YS__OBJ__get_pos");
// obj_get_attach_or_alt
void func_0016ace0(u8*, QWord*) asm("func_0016ace0");
void Ti__ACTION_PO_JUMP_PLAYER__exec_land_balloon(u8*, u8*) asm("Ti__ACTION_PO_JUMP_PLAYER__exec_land_balloon");
void Ti__ACTION_PO_JUMP_PLAYER__check_collision(u8*, u8*) asm("Ti__ACTION_PO_JUMP_PLAYER__check_collision");
void func_002deda8(u8*, u8*) asm("func_002deda8");
f32 Ti__MGJumpGimObj__get_top_pos(u32) asm("Ti__MGJumpGimObj__get_top_pos");
f32 const_minus_field112(u8*) asm("const_minus_field112");
// Control step of Pooh's jump action in the 100 Acre Wood jump game: moves him, checks
// collision, and handles landing on a balloon or a friend's head.
/*TARGET 002dfcb0*/
void Ti__ACTION_PO_JUMP_PLAYER__control(u8* a, u8* b) asm("Ti__ACTION_PO_JUMP_PLAYER__control");
void Ti__ACTION_PO_JUMP_PLAYER__control(u8* a, u8* b)
{
    u8* g = ti_mini_game_current;
    if (!g) return;
    {
        QWord v(0.0f, 0.0f, -1.0f, 0.0f);
        func_0016aef0(b, &v);
    }
    QWord p = *YS__OBJ__get_pos(b);  // obj_get_attach_or_alt
    p.f[2] = 0.0f;
    func_0016ace0(b, &p);
    if (((ActPoJump*)a)->gim_obj) Ti__ACTION_PO_JUMP_PLAYER__exec_land_balloon(a, b);
    else Ti__ACTION_PO_JUMP_PLAYER__check_collision(a, b);
    if (((ActPoJump*)a)->gim_obj) {
        QZero((QWord*)((MgYsObj*)b)->movement);
        QWord w = *YS__OBJ__get_pos(b);  // obj_get_attach_or_alt
        w.f[1] = Ti__MGJumpGimObj__get_top_pos(((ActPoJump*)a)->gim_obj);
        func_0016ace0(b, &w);
    } else {
        func_002deda8(a, b);
    }
    if (((ActPoJump*)a)->field_28 <= 0.0f) {
        if (const_minus_field112(g) <= p.f[1]) ((ActPoJump*)a)->field_54 = 0;
    }
    u8 r = 0;
    if (((ActPoJump*)a)->field_54) {
        if (p.f[1] < const_minus_field112(g)) r = 1;
    }
    ((TiMgJump*)g)->field_806c = r;
    ((HmObj*)b)->flags_108 &= 0xfffeffff;
}
}  // namespace n002dfcb0

// 002dfe38 (was src/anon/batch_w261.cpp)
namespace n002dfe38 {
union W261Vf { u32 (*f)(void*); u8 c; };
struct W261Act {
    W261Vf* vt; u8 pad4[24]; f32 f28; u8 pad32[8]; f32 f40; f32 f44; u8 b48; u8 b49; u8 pad50[22];
    u32 f72; f32 f76; u32 f80;
};
extern const f32 D_00375d40 asm("D_00375d40");
extern u8 D_00362bf8[] asm("D_00362bf8");
// 001a82f0: moved to src/anon/unit_001a82f0.cpp

void Ti__MGJumpGimObj__freeze(u32) asm("Ti__MGJumpGimObj__freeze");
void YS__MOTION__start_2(u8*, u32, f32, f32) asm("YS__MOTION__start_2");
s32 Ti__MGJumpGimObj__is_trigger(u32) asm("Ti__MGJumpGimObj__is_trigger");
// get_bit0_of_field2808
void* YS__OBJ__SearchByEntry(s32) asm("YS__OBJ__SearchByEntry");
void Ti__play_voice_rand(void*, s32, void*, f32) asm("Ti__play_voice_rand");
// Pooh jump game: lands Pooh on a balloon object, freezes it, starts the landing motion
// and sets the bounce speed; if the balloon is a trigger, a friend plays a random voice
// line.
/*TARGET 002dfe38*/
void Ti__ACTION_PO_JUMP_PLAYER__land_balloon(W261Act* o, u8* obj, u32 gimObj, u32 a3, f32 f) asm("Ti__ACTION_PO_JUMP_PLAYER__land_balloon");
void Ti__ACTION_PO_JUMP_PLAYER__land_balloon(W261Act* o, u8* obj, u32 gimObj, u32 a3, f32 f) {
    Ti__MGJumpGimObj__freeze(gimObj);
    o->f72 = gimObj;
    o->f80 = a3;
    o->f76 = f;
    o->b49 = 0;
    u32 v = o->vt[12].f(o);
    YS__MOTION__start_2(obj + 320, v, 0.0f, 0.0f);
    o->f40 = 0.0f;
    o->f44 = 0.0f;
    o->f28 = -(o->f76 + D_00375d40) * 0.01f;
    if (Ti__MGJumpGimObj__is_trigger(o->f72)) {  // get_bit0_of_field2808
        void* p = YS__OBJ__SearchByEntry(1635);
        if (p) Ti__play_voice_rand(p, 2, D_00362bf8, 1.0f);
    }
}
}  // namespace n002dfe38

// 002dff60 (was src/anon/batch_w2414_nsa.cpp)
namespace n002dff60 {
struct P2dff60;
struct P2dff60Vt { void* f[15]; void (*land)(P2dff60*, void*, bool); };
struct P2dff60 {
    P2dff60Vt* vt;
    u8 pad0[20];
    f32 vx, vy, vz, f36;
    s32 f40;
    f32 f44;
    u8 pad1;
    u8 fell;
    u8 pad2[22];
    void* gim;
    f32 f76;
    s32 lane;
    u8 f84;
    u8 pad3[3];
    f32 f88;
    u8 pad4[4];
    f32 f96;
};
struct H2dff60 { u8 pad[264]; u32 flags; };
struct G2dff60 { u8 pad[128]; s32 mode; u8 pad2[0x8000 + 108 - 132]; u8 alt; };
extern G2dff60* ti_mini_game_current asm("ti_mini_game_current");
extern const f32 D_00375d40 asm("D_00375d40");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
s32 Ti__MGJumpGimObj__is_trigger(void*) asm("Ti__MGJumpGimObj__is_trigger");
f32 Ti__MGJump__cfg_get_field74(G2dff60*) asm("Ti__MGJump__cfg_get_field74");
s32 p2dff60_reset_stage(void*) asm("_ZN2Ti12MGJumpGimObj18get_reset_stage_idEv");
void Ti__MGJump__start_special_mode(G2dff60*, s32) asm("Ti__MGJump__start_special_mode");
f32 Ti__MGJumpGimObj__get_top_pos(void*) asm("Ti__MGJumpGimObj__get_top_pos");
f32 Ti__MGJump__cfg_get_field10(G2dff60*, s32) asm("Ti__MGJump__cfg_get_field10");
f32 get_float_indexed(G2dff60*, s32) asm("get_float_indexed");
void scale_float_sq(P2dff60*, f32*, f32*, f32*) asm("scale_float_sq");
void Ti__MGJumpGimObj__burst(void*) asm("Ti__MGJumpGimObj__burst");
void Ti__MGJump__add_combo_count(G2dff60*, s32) asm("Ti__MGJump__add_combo_count");
void p2dff60_AddCount(s32, s32) asm("_ZN2YS7MISSION8AddCountEii");
void p2dff60_ready(P2dff60*, H2dff60*) asm("_ZN2Ti12MGJumpPlayer19ready_jump_reactionEv");
// Pooh jump minigame: handles Pooh landing on a balloon: if it is a trigger balloon
// starts the special mode or resets the stage, otherwise bounces him up from its top
// position.
/*TARGET 002dff60*/
void Ti__ACTION_PO_JUMP_PLAYER__exec_land_balloon(P2dff60* p, H2dff60* h) asm("Ti__ACTION_PO_JUMP_PLAYER__exec_land_balloon");
void Ti__ACTION_PO_JUMP_PLAYER__exec_land_balloon(P2dff60* p, H2dff60* h)
{
    G2dff60* g = ti_mini_game_current;
    s32 hit = 0;
    if (!Ti__MGJumpGimObj__is_trigger(p->gim) && (h->flags & 0x10000)) {
        p->fell = 1;
        hit = 1;
    }
    if (Ti__MGJump__cfg_get_field74(g) <= p->f44 || p->fell) {
        if (g->alt && p->lane == 3 && p2dff60_reset_stage(p->gim) > 0) Ti__MGJump__start_special_mode(g, p2dff60_reset_stage(p->gim));
        f32 t = Ti__MGJumpGimObj__get_top_pos(p->gim);
        f32 d[1];
        s32 lane;
        if (Ti__MGJumpGimObj__is_trigger(p->gim)) {
            p->fell = 1;
            p->f84 = 1;
            lane = g->alt ? 11 : 10;
            f32 a = Ti__MGJump__cfg_get_field10(g, lane) * 0.01f;
            d[0] = a - (-t - D_00375d40) * 0.01f;
            p->vx = a;
        } else {
            lane = p->lane * 2 + (!p->fell ? 2 : 3);
            f32 e = -(p->f76 - t);
            f32 a = (Ti__MGJump__cfg_get_field10(g, lane) + e) * 0.01f;
            d[0] = a;
            p->vx = -(t + D_00375d40) * 0.01f + a;
        }
        f32 z = get_float_indexed(g, lane);
        f32 y = -(t + D_00375d40) * 0.01f;
        p->vz = z;
        p->vy = y;
        scale_float_sq(p, &p->f88, &p->vz, d);
        p->f36 = p->vy;
        p->f40 = 0;
        p->f44 = 0.0f;
        p->f96 = p->vz / p->f88;
        Ti__MGJumpGimObj__burst(p->gim);
        p->vt->land(p, h, hit);
        p->gim = 0;
        Ti__MGJump__add_combo_count(g, 1);
        if (g->mode == 1) p2dff60_AddCount(1, 0);
    } else {
        p2dff60_ready(p, h);
        p->f36 = -D_00375d40 * 0.01f;
        p->f44 += dk_vsync_func_frame_time;
    }
}
}  // namespace n002dff60

// 002e0230 (was src/anon/batch_w2424_nsa.cpp)
namespace n002e0230 {
struct V2e0230 {
    f32 x, y, z, w;
    V2e0230() {}
    ~V2e0230() {}
    V2e0230(f32 ax, f32 ay, f32 az, f32 aw) { x = ax; y = ay; z = az; w = aw; }
    V2e0230(const V2e0230& o) { asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory"); }
    V2e0230& operator=(const V2e0230& o)
    {
        if (this != &o) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    V2e0230 operator-(const V2e0230& b) const
    {
        V2e0230 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
    V2e0230 operator+(const V2e0230& b) const
    {
        V2e0230 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
    V2e0230 operator*(f32 k) const
    {
        V2e0230 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "f"(k) : "$8", "memory");
        return r;
    }
} __attribute__((aligned(16)));
struct Box2e0230 { f32 x, y, z; s32 pc; V2e0230 pos; };
struct Info2e0230 { f32 x, y, z; s32 pc; V2e0230 pos; Info2e0230() { pc = 0; } };
struct Col2e0230 { u8 pad[8]; s16 x, top, z, bottom; };
struct Kind2e0230 { u8 pad[5]; u8 kind; };
struct Obj2e0230 { u8 pad0[8]; Kind2e0230* info; u8 pad1[2800 - 12]; u8 flag[36]; s32 f2836; };
struct Self2e0230 { u8 pad0[40]; f32 f40; u8 pad1[112 - 44]; V2e0230 pos; };
V2e0230* YS__OBJ__get_pos(void*) asm("YS__OBJ__get_pos");
Col2e0230* func_0016bba8(void*, s32, s32) asm("func_0016bba8");
void YS__COLLISION__set(void*, void*, void*) asm("YS__COLLISION__set");
Obj2e0230* YS__OBJ__Each(Obj2e0230*) asm("YS__OBJ__Each");
s32 func_0019c768(Obj2e0230*) asm("func_0019c768");
s32 func_0019c5d0(Obj2e0230*) asm("func_0019c5d0");
s32 func_002cf270(void*, s32) asm("func_002cf270");
void* YS__OBJ__search_collision(Obj2e0230*, s32, s32) asm("YS__OBJ__search_collision");
s32 state_dispatch_0_1_3(void*, void*) asm("state_dispatch_0_1_3");
s32 ActPoJump_get_field30(Self2e0230*) asm("ActPoJump_get_field30");
void Ti__ACTION_PO_JUMP_PLAYER__land_balloon(Self2e0230*, void*, Obj2e0230*, s32, f32) asm("Ti__ACTION_PO_JUMP_PLAYER__land_balloon");
// Pooh jump minigame: checks Pooh's collision against the other objects (balloons,
// friends) and starts the matching action. Returns nonzero on a hit.
/*TARGET 002e0230*/
s32 Ti__ACTION_PO_JUMP_PLAYER__check_collision(Self2e0230* self, void* ent) asm("Ti__ACTION_PO_JUMP_PLAYER__check_collision");
s32 Ti__ACTION_PO_JUMP_PLAYER__check_collision(Self2e0230* self, void* ent)
{
    V2e0230 prev = self->pos;
    V2e0230 cur = *YS__OBJ__get_pos(ent);
    Col2e0230* col = func_0016bba8(ent, 6, 0);
    if (!col) return 0;
    V2e0230 a[5];
    Box2e0230 me;
    YS__COLLISION__set(&me, ent, col);
    for (s32 i = 1; i < 5; i++) {
        f32 k = (f32)i / 5.0f;
        a[i] = (cur - prev) * k + prev;
    }
    V2e0230 b[5];
    {
        V2e0230 ofs((f32)col->x, (f32)(col->top - col->bottom), (f32)col->z, 1.0f);
        for (s32 i = 1; i < 5; i++) b[i] = a[i] + ofs;
    }
    f32 h = 0.0f;
    s32 hit = 0;
    Obj2e0230* o = 0;
    while (!hit && (o = YS__OBJ__Each(o)) != 0) {
        if (func_0019c768(o)) continue;
        if (func_0019c5d0(o)) continue;
        if (o->info->kind != 22) continue;
        if (func_002cf270(o->flag, 4)) continue;
        void* t = YS__OBJ__search_collision(o, 2, -1);
        if (!t) continue;
        Info2e0230 box;
        YS__COLLISION__set(&box, o, t);
        for (s32 j = 1; j < 5; j++) {
            me.pos = b[j];
            if (state_dispatch_0_1_3(&me, &box)) {
                hit++;
                h = box.pos.y - box.z;
                break;
            }
        }
    }
    if (hit > 0 && o && !ActPoJump_get_field30(self) && self->f40 < 0.0f) {
        s32 k = o->f2836;
        Ti__ACTION_PO_JUMP_PLAYER__land_balloon(self, ent, o, k, h);
    }
    self->pos = cur;
    return hit;
}
}  // namespace n002e0230

// 002e05a8 (was never written: gap function)
namespace n002e05a8 {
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

struct C { void* vt; s32 f4; s32 f8; f32 f12; f32 f16; f32 f20; u8 pad[32]; s32 f56; };
struct J { u8 pad[49]; u8 b49; u8 pad2[10]; f32 f60; f32 f64; f32 f68; };
struct K { void** vt; u8 pad[80]; u8 b84; u8 pad2[7]; f32 f92; };
void Ti__MGObj___OVR__destroy(u8*) asm("Ti__MGObj___OVR__destroy");

// Pooh cord jump: lands, bounces or adds a vertical force to the cord depending on height.
void func_002e05a8(J* o, HmObj* p, f32 x, f32 y, f32 z) asm("func_002e05a8");
void func_002e05a8(J* o, HmObj* p, f32 x, f32 y, f32 z) {
    if (o->f68 <= x) {
        if (p->flags_108 & 0x10000) o->b49 = 1;
        else func_002e0858((u8*)o);
    }
    if (!o->b49 && x < o->f64) Ti__Cord__add_vertical_force(mgjump_current_get_cord((u8*)o), y, -z);
}
}  // namespace n002e05a8

// 002e0670 (was never written: gap function)
namespace n002e0670 {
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

struct C { void* vt; s32 f4; s32 f8; f32 f12; f32 f16; f32 f20; u8 pad[32]; s32 f56; };
struct J { u8 pad[49]; u8 b49; u8 pad2[10]; f32 f60; f32 f64; f32 f68; };
struct K { void** vt; u8 pad[80]; u8 b84; u8 pad2[7]; f32 f92; };
void Ti__MGObj___OVR__destroy(u8*) asm("Ti__MGObj___OVR__destroy");

s32 func_002e0670(J* o, f32 x) asm("func_002e0670");
s32 func_002e0670(J* o, f32 x) {
    return o->f60 <= x || o->b49;
}
}  // namespace n002e0670

// 002e0698 (was src/anon/batch_wcx2.cpp)
namespace n002e0698 {
// 0x002aaa38: definition moved into src/anon/unit_002a99c8.cpp

// ---- 002e0698
extern u8* ti_mini_game_current asm("ti_mini_game_current");
struct VT_002e0698 { u8 pad[48]; u32 (*f)(void*); };
void motion_start_or_capture(u8*, u32, f32) asm("motion_start_or_capture");
s32 func_00197920() asm("func_00197920");
void func_001d86a0(s32, u32) asm("func_001d86a0");
void Ti__MGJump__reset_combo_count(u8*) asm("Ti__MGJump__reset_combo_count");
// Pooh jump action on landing: starts the land motion, calls func_001d86a0(-1, 1) when a combo is
// running in play mode 2, then always resets the combo count.
/*TARGET 002e0698*/
void Ti__ACTION_PO_JUMP_PLAYER__on_land(VT_002e0698** o, u8* p) asm("Ti__ACTION_PO_JUMP_PLAYER__on_land");
void Ti__ACTION_PO_JUMP_PLAYER__on_land(VT_002e0698** o, u8* p) {
    u32 t = (*o)->f(o);
    motion_start_or_capture(p + 320, t, 0.0f);
    u8* g = ti_mini_game_current;
    if (((TiMgJump*)g)->combo_count > 0 && ((TiMgJump*)g)->play_mode == 2 && !func_00197920()) func_001d86a0(-1, 1);
    Ti__MGJump__reset_combo_count(g);
}
}  // namespace n002e0698

// 002e0720 (was src/anon/batch_wcx2.cpp)
namespace n002e0720 {
struct O2e0720;
struct VT2e0720 { u8 pad[44]; s32 (*f44)(O2e0720*); };
struct O2e0720 { VT2e0720* vt; };
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");
/*TARGET 002e0720*/
void Ti__ACTION_PO_JUMP_PLAYER__on_fall(O2e0720* o, u8* p) asm("Ti__ACTION_PO_JUMP_PLAYER__on_fall");
void Ti__ACTION_PO_JUMP_PLAYER__on_fall(O2e0720* o, u8* p) {
    u8* q = p + 320;
    YS__MOTION__start_2(q, o->vt->f44(o), 8.0f, 0.0f);
}
}  // namespace n002e0720

// 002e0768 (was never written: gap function)
namespace n002e0768 {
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

struct C { void* vt; s32 f4; s32 f8; f32 f12; f32 f16; f32 f20; u8 pad[32]; s32 f56; };
struct J { u8 pad[49]; u8 b49; u8 pad2[10]; f32 f60; f32 f64; f32 f68; };
struct K { void** vt; u8 pad[80]; u8 b84; u8 pad2[7]; f32 f92; };
void Ti__MGObj___OVR__destroy(u8*) asm("Ti__MGObj___OVR__destroy");

// Pooh jump game: starts the bounce motion and picks the normal or alternate jump
// settings; unless muted, a friend plays a voice line.
void func_002e0768(K* o, u8* p, s32 flag) asm("func_002e0768");
void func_002e0768(K* o, u8* p, s32 flag) {
    u32 v = ((u32 (*)(K*))o->vt[10])(o);
    YS__MOTION__start_2(p + 320, v, 0.0f, 0.0f);
    u8* g = ti_mini_game_current;
    if (flag) {
        ((TiMgJump*)g)->use_alt_config = 1;
        o->f92 = ((TiMgJumpConfig*)config(g))->field_b8;
    } else {
        ((TiMgJump*)g)->use_alt_config = 0;
        o->f92 = ((TiMgJumpConfig*)config(g))->field_90;
    }
    if (o->b84) return;
    void* s = YS__OBJ__SearchByEntry(1635);
    if (s) Ti__play_voice_rand(s, 5, D_00362bf0, ((TiMgJumpConfig*)config(g))->voice_param);
}
}  // namespace n002e0768

// 002e0858 (was src/anon/tiny_wrappers_more.cpp)
namespace n002e0858 {
u32 mgjumpplayer_override_cmd565(u32, u32, u32, u32) asm("_Z28mgjumpplayer_override_cmd565jjjj");
/*TARGET 002e0858*/
u32 func_002e0858(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002e0858jjjj");
u32 func_002e0858(u32 a0, u32 a1, u32 a2, u32 a3) {
    return mgjumpplayer_override_cmd565(a1, a1, a2, a3);
}
}  // namespace n002e0858

// 002e0870 (was src/anon/tiny_leaf_fpu.cpp)
namespace n002e0870 {
/*TARGET 002e0870*/
// 0x0013f5f0: definition moved into src/anon/unit_0013ef70.cpp

void scale_float_sq(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z14scale_float_sqjjjj");
// 0x0013f5f0: definition moved into src/anon/unit_0013ef70.cpp

void scale_float_sq(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3;
    f32 f0 = 0.0f, f1 = 0.0f;
    f1 = *(f32*)((u32)r4 + (s32)(32));
    f0 = *(f32*)((u32)r7 + (s32)(0));
    f1 = f1 * f1;
    f0 = f0 + f0;
    f1 = f1 / f0;
    *(f32*)((u32)r5 + (s32)(0)) = f1;
}
}  // namespace n002e0870

// 002e0898 (was src/anon/batch_wcx2_nsa.cpp)
namespace n002e0898 {
// 0x002db210: definition moved into src/anon/unit_002da040.cpp

// --------------------
// 002e0898: jumping object update: sample ground height at three points, wait on the ground, launch, then fall back and land
struct P2e0898;
struct O2e0898 {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void s10(); virtual void s11(); virtual void s12();
    virtual void land(P2e0898*);
    virtual void s14();
    virtual void jump(P2e0898*, s32);
    virtual s32 ready(P2e0898*, f32);
    virtual void wait(P2e0898*, f32, f32, f32);
    u8 pad0[8];
    f32 f12;
    u8 pad1[8];
    f32 top;
    f32 base;
    f32 v0;
    f32 y;
    f32 vel;
    f32 time;
    u8 onGround;
    u8 big;
    u8 pad2[38];
    f32 grav;
    f32 f92;
    f32 dur;
};
struct G2e0898 { u8 pad[3072]; f32 speed; };
extern void* g2e0898_game asm("ti_mini_game_current");
extern G2e0898* g2e0898_gs asm("ys_player");
extern f32 g2e0898_one asm("dk_vsync_func_frame_time");
void* mgjump_current_get_cord(void) asm("mgjump_current_get_cord");
f32 Ti__Cord__get_vertical_pos(void*, f32) asm("Ti__Cord__get_vertical_pos");
void Ti__Cord__add_vertical_force(void*, f32, f32) asm("Ti__Cord__add_vertical_force");
f32 fabsf(f32) asm("fabsf");
f32 Ti__MGJump__cfg_get_field10(void*, s32) asm("Ti__MGJump__cfg_get_field10");
f32 get_float_indexed(void*, s32) asm("get_float_indexed");
void scale_float_sq(O2e0898*, f32*, f32*, f32*) asm("scale_float_sq");
// Pooh jump minigame: moves the jumper along the current cord (friend) with offset `x`,
// waits until ready, then adds the vertical force for the jump or lands, using the
// config jump values.
/*TARGET 002e0898*/
void mgjump_jumper_move_on_cord(O2e0898* o, P2e0898* p, f32 x) asm("mgjump_jumper_move_on_cord");
void mgjump_jumper_move_on_cord(O2e0898* o, P2e0898* p, f32 x)
{
    void* g = g2e0898_game;
    x *= 0.01f;
    void* fld = mgjump_current_get_cord();
    f32 h = Ti__Cord__get_vertical_pos(fld, x);
    f32 h1 = Ti__Cord__get_vertical_pos(fld, x + 0.2f);
    f32 h2 = Ti__Cord__get_vertical_pos(fld, x - 0.2f);
    if (h < h1) h = h1;
    if (h < h2) h = h2;
    f32 bounce = fabsf(o->vel * o->f12) * 0.3f;
    if (o->onGround) {
        o->wait(p, o->time, x, bounce);
        if (o->ready(p, o->time)) {
            s32 big = o->big != 0;
            o->base = h;
            o->onGround = 0;
            o->top = Ti__MGJump__cfg_get_field10(g, big) * 0.01f;
            f32 dist = o->top - o->base;
            o->v0 = get_float_indexed(g, big);
            scale_float_sq(o, &o->grav, &o->v0, &dist);
            o->vel = 0.0f;
            o->y = o->base;
            o->time = 0.0f;
            o->dur = o->v0 / o->grav;
            o->jump(p, o->big != 0);
        } else {
            o->y = h;
            o->time += g2e0898_one;
        }
        return;
    }
    f32 t = o->time / 60.0f;
    G2e0898* gs = g2e0898_gs;
    f32 rate = 1.0f;
    if (o->dur < t) {
        rate = gs->speed;
        f32 dt = t - o->dur;
        o->vel = -o->f92 * dt;
        o->y = o->top - o->f92 * 0.5f * dt * dt;
    } else {
        gs->speed = rate;
        o->vel = o->v0 - o->grav * t;
        o->y = o->base + (o->v0 * t - o->grav * 0.5f * t * t);
    }
    o->time += g2e0898_one * rate;
    if (o->vel < 0.0f && o->y <= h) {
        o->y = h;
        Ti__Cord__add_vertical_force(fld, x, -bounce);
        o->time = 0.0f;
        o->onGround = 1;
        o->land(p);
        o->big = 0;
    }
}
}  // namespace n002e0898

// 002e0bb0 (was src/anon/batch_w9.cpp)
namespace n002e0bb0 {
void* func_001050d8(u32) asm("func_001050d8");
void Ti__MG_ALEscape__MG_ALEscape(void*, u32) asm("Ti__MG_ALEscape__MG_ALEscape");
/*TARGET 002e0bb0*/
// 0x002bc158: definition moved into src/anon/unit_002bb8b0.cpp

void Ti__MG_ALEscape__init(u32 a) asm("Ti__MG_ALEscape__init");
// 0x002bc158: definition moved into src/anon/unit_002bb8b0.cpp

void Ti__MG_ALEscape__init(u32 a) {
    Ti__MG_ALEscape__MG_ALEscape(func_001050d8(240), a);
}
}  // namespace n002e0bb0

// 002e0be0 (was src/anon/batch_w267.cpp)
namespace n002e0be0 {
extern char ti_mg_al_escape_vtable[] asm("ti_mg_al_escape_vtable");
extern char str_al_14[] asm("str_al_14");
extern char ti_mg_alescape_task_table[] asm("ti_mg_alescape_task_table");
extern u8* ys_player asm("ys_player");
void Ti__MiniGame__MiniGame(void*, s32, u32, s32) asm("Ti__MiniGame__MiniGame");
void Ti__MapPathOpt__MapPathOpt(void*) asm("Ti__MapPathOpt__MapPathOpt");
void func_002ceae8(void*, char*, char*) asm("func_002ceae8");
u32 func_001708f8(char*, s32) asm("func_001708f8");
u8* bar_find_nth(u32, s32, s32) asm("bar_find_nth");
// entry_array_find_nth
void Ti__MapPathOpt__set(void*, u32) asm("Ti__MapPathOpt__set");
u32 func_001050c8(void) asm("func_001050c8");
void* func_001063c0(s32, u32) asm("func_001063c0");
void Ti__Afp__Afp(void*, u32) asm("Ti__Afp__Afp");
void func_00102c80(void) asm("func_00102c80");
void Ti__MG_ALEscape__init_control_params(void*) asm("Ti__MG_ALEscape__init_control_params");
void Ti__MiniGame__create_task(s32, char*) asm("Ti__MiniGame__create_task");
void func_0016bd60(u8*, s32) asm("func_0016bd60");
u8* YS__OBJ__SearchByEntry(s32) asm("YS__OBJ__SearchByEntry");
struct S2e0 {
  void* vt; char pad[84];
  u8 f88; char pad2[7];
  u32 f96; u32 pad3;
  char f104[4];
  u32 f108;
  void* f112;
};
// Constructor of the Agrabah carpet escape minigame (Ti::MG_ALEscape): sets up the minigame
// base, the map path from the "al_14" bar and its work fields.
/*TARGET 002e0be0*/
void Ti__MG_ALEscape__MG_ALEscape_2(S2e0* p, u32 a1) asm("Ti__MG_ALEscape__MG_ALEscape_2");
void Ti__MG_ALEscape__MG_ALEscape_2(S2e0* p, u32 a1) {
  char buf[64];
  u8* o;
  void* n;
  u32 v;
  Ti__MiniGame__MiniGame(p, 4, a1, 0);
  p->vt = ti_mg_al_escape_vtable;
  Ti__MapPathOpt__MapPathOpt(p->f104);
  p->f108 = 0;
  func_002ceae8(p, buf, "al_14");
  v = func_001708f8(buf, -1);
  p->f96 = v;
  Ti__MapPathOpt__set(p->f104, ((MgBarEnt*)bar_find_nth(v, 42, 0))->field_8);
  p->f108 = ((MgBarEnt*)bar_find_nth(v, 42, 1))->field_8;  // entry_array_find_nth
  n = func_001063c0(12, func_001050c8());
  Ti__Afp__Afp(n, p->f108);
  p->f112 = n;
  func_00102c80();
  Ti__MG_ALEscape__init_control_params(p);
  Ti__MiniGame__create_task(3, ti_mg_alescape_task_table);
  o = ys_player;
  func_0016bd60(o, 24);
  ((HmObj*)o)->flags_108 |= 1;
  o = YS__OBJ__SearchByEntry(1514);
  func_0016bd60(o, 25);
  ((HmObj*)o)->flags_108 |= 1;
  p->f88 = 1;
}
}  // namespace n002e0be0

// 002e0d28 (was src/anon/batch_w99.cpp)
namespace n002e0d28 {
// ---- 002cd770
struct Vec2cd { f32 x, y, z, w; } __attribute__((aligned(16)));
static inline Vec2cd operator+(const Vec2cd& a, const Vec2cd& b)
{
    Vec2cd r;
    asm("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
        : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
struct Buf2e0d { u8 b[64]; };
extern u8 ti_mg_al_escape_vtable[] asm("ti_mg_al_escape_vtable");
extern u8 str_al_14[] asm("str_al_14");
extern u8 ti_mg_alescape_task_table[] asm("ti_mg_alescape_task_table");
extern u8* ys_player asm("ys_player");
void Ti__MiniGame__MiniGame(u8*, s32, u32, s32) asm("Ti__MiniGame__MiniGame");
void Ti__MapPathOpt__MapPathOpt(u8*) asm("Ti__MapPathOpt__MapPathOpt");
void func_002ceae8(u8*, Buf2e0d*, void*) asm("func_002ceae8");
u8* func_001708f8(Buf2e0d*, s32) asm("func_001708f8");
u8* bar_find_nth(u8*, s32, s32) asm("bar_find_nth");
// entry_array_find_nth
void Ti__MapPathOpt__set(u8*, u32) asm("Ti__MapPathOpt__set");
u32 func_001050c8(void) asm("func_001050c8");
u8* func_001063c0(u32, u32) asm("func_001063c0");
void Ti__Afp__Afp(u8*, u32) asm("Ti__Afp__Afp");
void func_00102c80(void) asm("func_00102c80");
void Ti__MG_ALEscape__init_control_params(u8*) asm("Ti__MG_ALEscape__init_control_params");
void Ti__MiniGame__create_task(s32, void*) asm("Ti__MiniGame__create_task");
void func_0016bd60(u8*, s32) asm("func_0016bd60");
u8* YS__OBJ__SearchByEntry(s32) asm("YS__OBJ__SearchByEntry");
// Constructor of the Agrabah carpet escape minigame (Ti::MG_ALEscape): sets up the minigame
// base, the map path from the "al_14" bar and its Afp data.
/*TARGET 002e0d28*/
void Ti__MG_ALEscape__MG_ALEscape(u8* p, u32 a) asm("Ti__MG_ALEscape__MG_ALEscape");
void Ti__MG_ALEscape__MG_ALEscape(u8* p, u32 a)
{
    Buf2e0d s;
    Ti__MiniGame__MiniGame(p, 4, a, 0);
    *(u8**)p = ti_mg_al_escape_vtable;
    Ti__MapPathOpt__MapPathOpt(((MgALEscape*)p)->path);
    ((MgALEscape*)p)->afp_data = 0;
    func_002ceae8(p, &s, (u8*)"al_14");
    u8* r = func_001708f8(&s, -1);
    ((MgALEscape*)p)->bar_data = r;
    Ti__MapPathOpt__set(((MgALEscape*)p)->path, ((MgBarEnt*)bar_find_nth(r, 42, 0))->field_8);
    ((MgALEscape*)p)->afp_data = ((MgBarEnt*)bar_find_nth(r, 42, 1))->field_8;
    u8* x = func_001063c0(12, func_001050c8());
    Ti__Afp__Afp(x, ((MgALEscape*)p)->afp_data);
    ((MgALEscape*)p)->afp = x;
    func_00102c80();
    Ti__MG_ALEscape__init_control_params(p);
    Ti__MiniGame__create_task(3, ti_mg_alescape_task_table);
    u8* o = ys_player;
    func_0016bd60(o, 24);
    ((HmObj*)o)->flags_108 |= 1;
    o = YS__OBJ__SearchByEntry(1514);
    func_0016bd60(o, 25);
    ((HmObj*)o)->flags_108 |= 1;
    ((MgALEscape*)p)->field_58 = 1;
}
}  // namespace n002e0d28

// 002e0e70 (was src/anon/batch_w28.cpp)
namespace n002e0e70 {
void Ti__Afp__dtor(void*) asm("Ti__Afp__dtor");
void func_00106420(void*) asm("func_00106420");
u8 Ti__MiniGame__dtor_base(void*) asm("Ti__MiniGame__dtor_base");
extern u8 ti_mg_al_escape_vtable[] asm("ti_mg_al_escape_vtable");
/*TARGET 002e0e70*/
// 002cebc8: moved to src/taito/minigame_base.cpp (linked unit)

u8 Ti__MG_ALEscape__dtor(u8* p) asm("Ti__MG_ALEscape__dtor");
// 002cebc8: moved to src/taito/minigame_base.cpp (linked unit)

u8 Ti__MG_ALEscape__dtor(u8* p) {
    *(void**)p = ti_mg_al_escape_vtable;
    u8* s = ((MgALEscape*)p)->afp;
    if (s) {
        Ti__Afp__dtor(s);
        func_00106420(s);
    }
    return Ti__MiniGame__dtor_base(p);
}
}  // namespace n002e0e70

// 002e0ec8 (was src/anon/batch_w29.cpp)
namespace n002e0ec8 {
void Ti__Afp__dtor(void*) asm("Ti__Afp__dtor");
void func_00106420(void*) asm("func_00106420");
u8 Ti__MiniGame__dtor_base(void*) asm("Ti__MiniGame__dtor_base");
extern u8 ti_mg_al_escape_vtable[] asm("ti_mg_al_escape_vtable");
/*TARGET 002e0ec8*/
// 0x002daa50: definition moved into src/anon/unit_002da040.cpp

u8 Ti__MG_ALEscape__dtor_2(u8* p) asm("Ti__MG_ALEscape__dtor_2");
// 0x002daa50: definition moved into src/anon/unit_002da040.cpp

u8 Ti__MG_ALEscape__dtor_2(u8* p) {
    *(void**)p = ti_mg_al_escape_vtable;
    void* q = ((MgALEscape*)p)->afp;
    if (q) {
        Ti__Afp__dtor(q);
        func_00106420(q);
    }
    return Ti__MiniGame__dtor_base(p);
}
}  // namespace n002e0ec8

// 002e0f20 (was src/anon/auto80_199_queue.cpp)
namespace n002e0f20 {
// Escape minigame destructor: frees its animation data and the object.
/*TARGET 002e0f20*/
void Ti__MG_ALEscape__dtor_delete(u32 a0) asm("_Z28Ti__MG_ALEscape__dtor_deletej");
void Ti__MG_ALEscape__dtor_delete(u32 mgALEscape) {
    *(u32*)mgALEscape = (u32)&ti_mg_al_escape_vtable;
    u32 p = (u32)((MgALEscape*)mgALEscape)->afp;
    if (p != 0) {
        Ti__Afp__dtor(p);
        func_00106420(p);
    }
    Ti__MiniGame__dtor_base(mgALEscape);
    func_00105110(mgALEscape);
}
}  // namespace n002e0f20

// 002e0f80 (was never written: gap function)
namespace n002e0f80 {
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

struct C { void* vt; s32 f4; s32 f8; f32 f12; f32 f16; f32 f20; u8 pad[32]; s32 f56; };
struct J { u8 pad[49]; u8 b49; u8 pad2[10]; f32 f60; f32 f64; f32 f68; };
struct K { void** vt; u8 pad[80]; u8 b84; u8 pad2[7]; f32 f92; };
void Ti__MGObj___OVR__destroy(u8*) asm("Ti__MGObj___OVR__destroy");

void func_002e0f80(u8* o) asm("func_002e0f80");
void func_002e0f80(u8* o) { Ti__MiniGame__stop(o); }
}  // namespace n002e0f80

// 002e0f98 (was never written: gap function)
namespace n002e0f98 {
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

struct C { void* vt; s32 f4; s32 f8; f32 f12; f32 f16; f32 f20; u8 pad[32]; s32 f56; };
struct J { u8 pad[49]; u8 b49; u8 pad2[10]; f32 f60; f32 f64; f32 f68; };
struct K { void** vt; u8 pad[80]; u8 b84; u8 pad2[7]; f32 f92; };
void Ti__MGObj___OVR__destroy(u8*) asm("Ti__MGObj___OVR__destroy");

u8 func_002e0f98(u8* o) asm("func_002e0f98");
u8 func_002e0f98(u8* o) { return o[133]; }
}  // namespace n002e0f98

// 002e0fa0 (was src/anon/batch_w2030_nsa.cpp)
namespace n002e0fa0 {
struct W2030Q { s32 v; };
struct W2030P {
    u8 pad0[0x64];
    s32* r;            // 0x64
    W2030Q q;          // 0x68
    u8 pad6c[0x74 - 0x6c];
    s32 a;             // 0x74
    f32 f;             // 0x78
    u8 pad7c[0x85 - 0x7c];
    u8 b;              // 0x85
};
s32* Ti__MapPathOpt__get_course_info(W2030Q*, s32) asm("Ti__MapPathOpt__get_course_info");
/*TARGET 002e0fa0*/
// 002bacc0: moved to src/anon/unit_002bac78.cpp

void Ti__MG_ALEscape__player_control_ok(W2030P* p, s32 a) asm("Ti__MG_ALEscape__player_control_ok");
// 002bacc0: moved to src/anon/unit_002bac78.cpp

void Ti__MG_ALEscape__player_control_ok(W2030P* p, s32 a) {
    p->a = a;
    p->r = Ti__MapPathOpt__get_course_info(&p->q, a);
    p->f = (f32)*p->r;
    p->b = 1;
}
}  // namespace n002e0fa0

// 002e0fe8 (was src/anon/tiny_auto80_queue.cpp)
namespace n002e0fe8 {
u32 Ti__MapPathOpt__get_course_info(...) asm("Ti__MapPathOpt__get_course_info");
/*TARGET 002e0fe8*/
// list_walk_stride12

u32 func_002e0fe8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_002e0fe8jjjjjjjj");
// list_walk_stride12

u32 func_002e0fe8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r5 = (u32)((MgALEscape*)r4)->course;
    r4 = (u32)((s32)r4 + (104));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MapPathOpt__get_course_info)(r4, r5, r6, r7, r8, r9, r10, r11);
    r14 = (u32)(*(u8*)((u32)r2 + (s32)(8)));
    r15 = (u32)((s32)0u + (1));
    r2 = 0u;
    if (r14 != r15) {
        r15 = (u32)(r14 ^ 0x0005u);
        r2 = ((u32)0u < (u32)r15);
    }
    return r2;
}
}  // namespace n002e0fe8

// 002e1020 (was src/anon/batch_w1779_nsa.cpp)
namespace n002e1020 {
// 0x002cb5d8: definition moved into src/taito/path.cpp

struct W1779V4 {
    f32 x, y, z, w;
    W1779V4() {}
    W1779V4(f32 ax, f32 ay, f32 az, f32 aw) { x = ax; y = ay; z = az; w = aw; }
    W1779V4& operator=(const W1779V4& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct W1779Obj { u8 pad[0x7c]; s32 m7c; u8 p80[4]; u8 m84; u8 p85[0xd0 - 0x85]; W1779V4 md0; W1779V4 me0; };
void Ti__MG_ALEscape__player_control_ok(W1779Obj*, s32) asm("Ti__MG_ALEscape__player_control_ok");
// Sets the default control values for the Pooh escape minigame and blocks player control.
/*TARGET 002e1020*/
void Ti__MG_ALEscape__init_control_params(W1779Obj* p) asm("Ti__MG_ALEscape__init_control_params");
void Ti__MG_ALEscape__init_control_params(W1779Obj* p) {
    p->m7c = 100;
    p->m84 = 0;
    p->md0 = W1779V4(80.0f, 155.0f, 0.0f, 0.0f);
    p->me0 = W1779V4(100.0f, 85.0f, 0.0f, 0.0f);
    Ti__MG_ALEscape__player_control_ok(p, 0);
}
}  // namespace n002e1020

// 002e10c0 (was src/anon/tiny.cpp)
namespace n002e10c0 {
/*TARGET 002e10c0*/
u32 Ti__MG_ALEscape__pre_camera_matrix(u32 self, u32 a1, u32 a2, u32 a3) asm("_Z34Ti__MG_ALEscape__pre_camera_matrixjjjj");
u32 Ti__MG_ALEscape__pre_camera_matrix(u32 self, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)((s32)self + (144));
}
}  // namespace n002e10c0

// 002e10d0 (was src/anon/tiny_jal_wrappers_flex.cpp)
namespace n002e10d0 {
u32 Ti__Afp__calc_node_world_matrix(u32, u32, u32, u32) asm("_Z31Ti__Afp__calc_node_world_matrixjjjj");
/*TARGET 002e10d0*/
// 0x002dd4f8: definition moved into src/anon/unit_002da040.cpp

u32 Ti__MG_ALEscape__calc_afp_matrix_1(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z34Ti__MG_ALEscape__calc_afp_matrix_1jjjj");
// 0x002dd4f8: definition moved into src/anon/unit_002da040.cpp

u32 Ti__MG_ALEscape__calc_afp_matrix_1(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r7 = (u32)((s32)0u + (1));
    r16 = r4;
    r15 = (u32)((MgALEscape*)r5)->course_info;
    r5 = (u32)((MgALEscape*)r5)->afp;
    r6 = (u32)(*(u8*)((u32)r15 + (s32)(8)));
    r2 = Ti__Afp__calc_node_world_matrix(r4, r5, r6, r7);
    r2 = r16;
    return r2;
}
}  // namespace n002e10d0

// 002e1108 (was src/anon/tiny_jal_wrappers_flex.cpp)
namespace n002e1108 {
u32 Ti__Afp__calc_node_world_matrix(u32, u32, u32, u32) asm("_Z31Ti__Afp__calc_node_world_matrixjjjj");
// Gets an AFP animation matrix for the escape minigame course (node 2).
/*TARGET 002e1108*/
u32 Ti__MG_ALEscape__calc_afp_matrix_2(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z34Ti__MG_ALEscape__calc_afp_matrix_2jjjj");
u32 Ti__MG_ALEscape__calc_afp_matrix_2(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r7 = (u32)((s32)0u + (2));
    r16 = r4;
    r15 = (u32)((MgALEscape*)r5)->course_info;
    r5 = (u32)((MgALEscape*)r5)->afp;
    r6 = (u32)(*(u8*)((u32)r15 + (s32)(8)));
    r2 = Ti__Afp__calc_node_world_matrix(r4, r5, r6, r7);
    r2 = r16;
    return r2;
}
}  // namespace n002e1108

// 002e1140 (was src/anon/tiny_jal_wrappers_flex.cpp)
namespace n002e1140 {
u32 Ti__Afp__calc_node_world_matrix(u32, u32, u32, u32) asm("_Z31Ti__Afp__calc_node_world_matrixjjjj");
// Gets an AFP animation matrix for the escape minigame course (node 3).
/*TARGET 002e1140*/
u32 Ti__MG_ALEscape__calc_afp_matrix_3(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z34Ti__MG_ALEscape__calc_afp_matrix_3jjjj");
u32 Ti__MG_ALEscape__calc_afp_matrix_3(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r7 = (u32)((s32)0u + (3));
    r16 = r4;
    r15 = (u32)((MgALEscape*)r5)->course_info;
    r5 = (u32)((MgALEscape*)r5)->afp;
    r6 = (u32)(*(u8*)((u32)r15 + (s32)(8)));
    r2 = Ti__Afp__calc_node_world_matrix(r4, r5, r6, r7);
    r2 = r16;
    return r2;
}
}  // namespace n002e1140

// 002e1178 (was src/anon/batch_w254.cpp)
namespace n002e1178 {
struct Mtx { f32 m[16]; } __attribute__((aligned(16)));
static inline void MtxCopy(Mtx* d, const Mtx* s) {
    if (d != s)
        asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                     "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                     : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory");
}
// In-place inverse of an orthonormal affine matrix: transpose rotation, negate rotated translation (VU0).
static inline void MtxInverseOrtho(Mtx* m) {
    asm volatile(
        "lq $8, 0(%0)\n\tlq $9, 16(%0)\n\tlq $10, 32(%0)\n\tqmfc2 $11, $vf0\n\tlqc2 $vf4, 48(%0)\n\t"
        "pextlw $12, $9, $8\n\tpextuw $13, $9, $8\n\tpextlw $14, $11, $10\n\tpextuw $15, $11, $10\n\t"
        "pcpyld $8, $14, $12\n\tpcpyud $9, $12, $14\n\tpcpyld $10, $15, $13\n\t"
        "qmtc2 $8, $vf1\n\tqmtc2 $9, $vf2\n\tqmtc2 $10, $vf3\n\t"
        "vmulax.xyz ACC, $vf1, $vf4x\n\tvmadday.xyz ACC, $vf2, $vf4y\n\tvmaddz.xyz $vf4, $vf3, $vf4z\n\t"
        "vsub.xyz $vf4, $vf0, $vf4\n\t"
        "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsqc2 $vf4, 48(%0)"
        : : "r"(m) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}
extern f32 ti_mg_al_escape_fov asm("ti_mg_al_escape_fov");
u8* kn__getProjection(s32) asm("kn__getProjection");
// buffer_get_256
void kn__Projection__setFOV(u8*, s32, f32) asm("kn__Projection__setFOV");
void kn__Projection__calcMatrix(u8*) asm("kn__Projection__calcMatrix");
u8* kn__getCamera(s32) asm("kn__getCamera");
// buffer_get_by_index
void Ti__Afp__calc_node_world_matrix(Mtx*, u32, u8, s32) asm("Ti__Afp__calc_node_world_matrix");
void Ti__MG_ALEscape__task_update_camera(u8* a0, u32, u32, u32) asm("_Z35Ti__MG_ALEscape__task_update_camerajjjj");
/*TARGET 002e1178*/
// Set camera FOV from degrees, rebuild projection, then store the inverse of a fresh view matrix.
void Ti__MG_ALEscape__task_update_camera(u8* a0, u32, u32, u32) asm("_Z35Ti__MG_ALEscape__task_update_camerajjjj");
// Set camera FOV from degrees, rebuild projection, then store the inverse of a fresh view matrix.
void Ti__MG_ALEscape__task_update_camera(u8* mgALEscape, u32, u32, u32) {
    u8* v = kn__getProjection(1);  // buffer_get_256
    Mtx tmp;
    Mtx* d;
    kn__Projection__setFOV(v, 1, ti_mg_al_escape_fov * 0.017453292f);
    kn__Projection__calcMatrix(v);
    kn::CameraLayout* c = (kn::CameraLayout*)kn__getCamera(1);  // buffer_get_by_index
    Ti__Afp__calc_node_world_matrix(&tmp, (u32)((MgALEscape*)mgALEscape)->afp, ((MgALEscape*)mgALEscape)->course_info[8], 1);
    d = (Mtx*)c->viewMatrix;
    MtxCopy(d, &tmp);
    MtxInverseOrtho(d);
}
}  // namespace n002e1178

// 002e1288 (was src/anon/batch_w269.cpp)
namespace n002e1288 {
struct NM269 {
    f32 m[16];
    NM269() {}
    NM269& operator=(const NM269& o) {
        if (this != &o)
            asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                         "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                         : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline __attribute__((always_inline)) void ncopy269(NM269* d, const NM269* s) { *d = *s; }
struct NI269 { s32 h0; s32 frames; u8 b8; };
struct NO269 {
    u8 pad[100];
    NI269* info;   // 100
    u8 sub[8];     // 104
    s32 f112;      // 112
    s32 idx;       // 116
    f32 time;      // 120
    s32 speed;     // 124
    u32 pad128;
    u8 stop;       // 132
    u8 flag;       // 133
    u8 pad134[10];
    NM269 mtx;     // 144
};
// 0x002da520: definition moved into src/anon/unit_002da040.cpp

extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
s32 Ti__MapPathOpt__get_course_count(u8*) asm("Ti__MapPathOpt__get_course_count");
// obj_get_field8_by_vtable
void YS__SIGNAL__Call(s32, s32) asm("YS__SIGNAL__Call");
void Ti__MG_ALEscape__player_control_ok(NO269*, s32) asm("Ti__MG_ALEscape__player_control_ok");
NM269 Ti__Afp__calc_node_world_matrix(s32, u8, s32) asm("Ti__Afp__calc_node_world_matrix");
void wt269(NO269* a0, u32, u32, u32) asm("_Z26Ti__MG_ALEscape__post_execjjjj");
// Agrabah carpet escape minigame step: advances the path time by the speed (unless stopped);
// at the end of a course moves to the next one (or calls signal 21 after the last) and
// updates the path node matrix.
/*TARGET 002e1288*/
void wt269(NO269* escape, u32, u32, u32) asm("_Z26Ti__MG_ALEscape__post_execjjjj");
void wt269(NO269* escape, u32, u32, u32) {
    escape->flag = 0;
    if (!escape->stop) {
        escape->time += (f32)escape->speed * dk_vsync_func_frame_time * 0.5f / 100.0f;
    }
    if ((f32)escape->info->frames + 1.0f <= escape->time) {
        escape->idx++;
        if (escape->idx >= Ti__MapPathOpt__get_course_count(escape->sub)) {  // obj_get_field8_by_vtable
            YS__SIGNAL__Call(21, 0);
            escape->idx = Ti__MapPathOpt__get_course_count(escape->sub) - 1;
            escape->time = (f32)escape->info->frames;
        } else {
            Ti__MG_ALEscape__player_control_ok(escape, escape->idx);
        }
    }
    NM269 t = Ti__Afp__calc_node_world_matrix(escape->f112, escape->info->b8, 1);
    ncopy269(&escape->mtx, &t);
}
}  // namespace n002e1288

// 002e13d8 (was src/anon/tiny_auto80_queue.cpp)
namespace n002e13d8 {
void Ti__Afp__calc_all_matrix(u32, f32) asm("_Z24Ti__Afp__calc_all_matrixjf");
/*TARGET 002e13d8*/
void Ti__MG_ALEscape__calc_afp_matrix(u32 a0) asm("_Z32Ti__MG_ALEscape__calc_afp_matrixj");
void Ti__MG_ALEscape__calc_afp_matrix(u32 mgALEscape) {
    Ti__Afp__calc_all_matrix((u32)((MgALEscape*)mgALEscape)->afp, ((MgALEscape*)mgALEscape)->path_pos);
}
}  // namespace n002e13d8

// 002e13f8 (was never written: gap function)
namespace n002e13f8 {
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

struct C { void* vt; s32 f4; s32 f8; f32 f12; f32 f16; f32 f20; u8 pad[32]; s32 f56; };
struct J { u8 pad[49]; u8 b49; u8 pad2[10]; f32 f60; f32 f64; f32 f68; };
struct K { void** vt; u8 pad[80]; u8 b84; u8 pad2[7]; f32 f92; };
void Ti__MGObj___OVR__destroy(u8*) asm("Ti__MGObj___OVR__destroy");

// Leaves the Pooh minigame by jumping to map 61.
void func_002e13f8(void) asm("func_002e13f8");
void func_002e13f8(void) {
    u8 buf[16];
    area_jump_target_build(buf, 61, -1);
    idset_groups_init_all();
    AREA__MapJump(buf, 1, 0, 0, 0);
}
}  // namespace n002e13f8

// 002e1440 (was src/anon/batch_w2040.cpp)
namespace n002e1440 {
struct C2040Vec {
    f32 x, y, z, w;
    C2040Vec() {}
    C2040Vec(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {}
    C2040Vec& operator=(const C2040Vec& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct C2040Mtx {
    f32 m[16];
    C2040Mtx() {}
    C2040Mtx(const C2040Mtx& o) {
        asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                     "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                     : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
    }
    C2040Mtx& operator=(const C2040Mtx& o) {
        if (this != &o)
            asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                         "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                         : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
        return *this;
    }
    // inverse of a rotation + translation matrix, in place
    void invOrtho() {
        asm volatile("lq $8, 0(%0)\n\tlq $9, 16(%0)\n\tlq $10, 32(%0)\n\tqmfc2 $11, $vf0\n\tlqc2 $vf4, 48(%0)\n\t"
            "pextlw $12, $9, $8\n\tpextuw $13, $9, $8\n\tpextlw $14, $11, $10\n\tpextuw $15, $11, $10\n\t"
            "pcpyld $8, $14, $12\n\tpcpyud $9, $12, $14\n\tpcpyld $10, $15, $13\n\t"
            "qmtc2 $8, $vf1\n\tqmtc2 $9, $vf2\n\tqmtc2 $10, $vf3\n\t"
            "vmulax.xyz ACC, $vf1, $vf4x\n\tvmadday.xyz ACC, $vf2, $vf4y\n\tvmaddz.xyz $vf4, $vf3, $vf4z\n\tvsub.xyz $vf4, $vf0, $vf4\n\t"
            "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsqc2 $vf4, 48(%0)" : : "r"(this) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
    }
    C2040Mtx inverse() const {
        C2040Mtx r(*this);
        r.invOrtho();
        return r;
    }
    C2040Vec operator*(const C2040Vec& v) const {
        C2040Vec r;
        asm volatile(".set noreorder\n\tlqc2 $vf5, 0(%1)\n\tlqc2 $vf1, 0(%2)\n\tlqc2 $vf2, 16(%2)\n\tlqc2 $vf3, 32(%2)\n\tlqc2 $vf4, 48(%2)\n\t"
                     "vmulax.xyzw ACC, $vf1, $vf5x\n\tvmadday.xyzw ACC, $vf2, $vf5y\n\tvmaddaz.xyzw ACC, $vf3, $vf5z\n\tvmaddw.xyzw $vf5, $vf4, $vf5w\n\t"
                     "sqc2 $vf5, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&v), "r"(this) : "memory");
        return r;
    }
    C2040Mtx operator*(const C2040Mtx& b) const {
        C2040Mtx r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\t"
                     "lqc2 $vf5, 0(%2)\n\tlqc2 $vf6, 16(%2)\n\tlqc2 $vf7, 32(%2)\n\tlqc2 $vf8, 48(%2)\n\t"
                     "vmulax.xyzw ACC, $vf1, $vf5x\n\tvmadday.xyzw ACC, $vf2, $vf5y\n\tvmaddaz.xyzw ACC, $vf3, $vf5z\n\tvmaddw.xyzw $vf5, $vf4, $vf5w\n\t"
                     "vmulax.xyzw ACC, $vf1, $vf6x\n\tvmadday.xyzw ACC, $vf2, $vf6y\n\tvmaddaz.xyzw ACC, $vf3, $vf6z\n\tvmaddw.xyzw $vf6, $vf4, $vf6w\n\t"
                     "vmulax.xyzw ACC, $vf1, $vf7x\n\tvmadday.xyzw ACC, $vf2, $vf7y\n\tvmaddaz.xyzw ACC, $vf3, $vf7z\n\tvmaddw.xyzw $vf7, $vf4, $vf7w\n\t"
                     "vmulax.xyzw ACC, $vf1, $vf8x\n\tvmadday.xyzw ACC, $vf2, $vf8y\n\tvmaddaz.xyzw ACC, $vf3, $vf8z\n\tvmaddw.xyzw $vf8, $vf4, $vf8w\n\t"
                     "sqc2 $vf5, 0(%0)\n\tsqc2 $vf6, 16(%0)\n\tsqc2 $vf7, 32(%0)\n\tsqc2 $vf8, 48(%0)"
                     : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
} __attribute__((aligned(16)));
extern f32 ti_mg_al_escape_fov asm("ti_mg_al_escape_fov");
C2040Mtx Ti__MG_ALEscape__calc_afp_matrix_1(void*) asm("Ti__MG_ALEscape__calc_afp_matrix_1");
f32 tanf(f32) asm("tanf");
f32 fabsf(f32) asm("fabsf");
/*TARGET 002e1440*/
// 0x002dc4e0: definition moved into src/anon/unit_002da040.cpp
void Ti__MG_ALEscape__correct_pos(void* self, C2040Vec* v, C2040Vec* mn, C2040Vec* mx) asm("Ti__MG_ALEscape__correct_pos");
// 0x002dc4e0: definition moved into src/anon/unit_002da040.cpp
void Ti__MG_ALEscape__correct_pos(void* self, C2040Vec* v, C2040Vec* mn, C2040Vec* mx) {
    C2040Mtx m = Ti__MG_ALEscape__calc_afp_matrix_1(self);
    C2040Mtx inv = m.inverse();
    v->w = 1.0f;
    *v = inv * *v;
    f32 t = tanf(ti_mg_al_escape_fov * 0.5f * 0.017453292f) * fabsf(v->z);
    f32 hx = t * 4.0f / 3.0f;
    if (hx - mx->x < v->x) v->x = hx - mx->x;
    if (v->x < mn->x - hx) v->x = mn->x - hx;
    if (t - mx->y < v->y) v->y = t - mx->y;
    if (v->y < mn->y - t) v->y = mn->y - t;
    *v = m * *v;
}
}  // namespace n002e1440

// 002e1668 (was src/anon/batch_w80.cpp)
namespace n002e1668 {
// ---- unit 23 (n3.cpp)
struct U23_W80Vec {
    f32 x, y, z, w;
    U23_W80Vec() {}
    U23_W80Vec(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }
    U23_W80Vec operator-(const U23_W80Vec& b) const {
        U23_W80Vec r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
    U23_W80Vec operator+(const U23_W80Vec& b) const {
        U23_W80Vec r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
    U23_W80Vec& operator=(const U23_W80Vec& v) {
        if (this != &v) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&v) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline void U23_w80_vsub(U23_W80Vec* d, const U23_W80Vec* a, const U23_W80Vec* b) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(a), "r"(b) : "memory");
}
struct U23_W80Obj { u8 pad[88]; u8 active; u8 pad2[208 - 89]; U23_W80Vec f208; U23_W80Vec f224; };
static inline void U23_w80_vadd(U23_W80Vec* d, const U23_W80Vec* a, const U23_W80Vec* b) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(a), "r"(b) : "memory");
}
static inline void U23_w80_vcopy(U23_W80Vec* d, const U23_W80Vec* s) {
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
}
s32 func_00197920(U23_W80Obj*) asm("func_00197920");
void Ti__MG_ALEscape__correct_pos(U23_W80Obj*, U23_W80Vec*, U23_W80Vec*, U23_W80Vec*) asm("Ti__MG_ALEscape__correct_pos");
U23_W80Vec* w80_pos_vec(void*) asm("YS__OBJ__get_pos");
/*TARGET 002e1668*/
// 0x002d8a78: definition moved into src/anon/unit_002d6f70.cpp
void Ti__MG_ALEscape___check_collision(U23_W80Obj* o, void* p, const U23_W80Vec* ofs, U23_W80Vec* acc) asm("Ti__MG_ALEscape___check_collision");
// 0x002d8a78: definition moved into src/anon/unit_002d6f70.cpp
void Ti__MG_ALEscape___check_collision(U23_W80Obj* o, void* p, const U23_W80Vec* ofs, U23_W80Vec* acc) {
    if (func_00197920(o)) return;
    if (!o->active) return;
    if (!(((MgYsObj*)p)->flags_588 & 0x80)) return;
    {
        U23_W80Vec u, t;
        U23_w80_vadd(&t, w80_pos_vec(p), ofs);
        U23_w80_vadd(&u, &t, acc);
        U23_w80_vcopy(&t, &u);
        Ti__MG_ALEscape__correct_pos(o, &t, &o->f208, &o->f224);
        {
            U23_W80Vec x, w;
            U23_w80_vsub(&w, &t, &u);
            U23_w80_vadd(&x, &w, acc);
            *acc = x;
        }
    }
}
}  // namespace n002e1668

// 002e1758 (was src/anon/tiny.cpp)
namespace n002e1758 {
void Ti__MG_ALEscape__calc_afp_matrix(s32) asm("_Z32Ti__MG_ALEscape__calc_afp_matrixi");
/*TARGET 002e1758*/
// 0x002dd200: definition moved into src/anon/unit_002da040.cpp
void bd_mg_alescape_calc_afp_matrix(BD_VALUE* bd) asm("_Z30bd_mg_alescape_calc_afp_matrixP8BD_VALUE");
// 0x002dd200: definition moved into src/anon/unit_002da040.cpp
void bd_mg_alescape_calc_afp_matrix(BD_VALUE* bd) { Ti__MG_ALEscape__calc_afp_matrix(bd[1].i); }
}  // namespace n002e1758

// 002e1770 (was src/anon/tiny_wrappers_more.cpp)
namespace n002e1770 {
u32 Ti__MG_ALEscape__task_update_camera(u32, u32, u32, u32) asm("_Z35Ti__MG_ALEscape__task_update_camerajjjj");
/*TARGET 002e1770*/
u32 Ti__MG_ALEscape__task_update_camera_thunk(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z41Ti__MG_ALEscape__task_update_camera_thunkjjjj");
u32 Ti__MG_ALEscape__task_update_camera_thunk(u32 a0, u32 a1, u32 a2, u32 a3) {
    return Ti__MG_ALEscape__task_update_camera(((u32)(*(u32*)((u32)(a0) + 4u))), a1, a2, a3);
}
}  // namespace n002e1770

// 002e1788 (was src/anon/tiny_wrappers_more.cpp)
namespace n002e1788 {
u32 Ti__MG_ALEscape__post_exec(u32, u32, u32, u32) asm("_Z26Ti__MG_ALEscape__post_execjjjj");
/*TARGET 002e1788*/
u32 Ti__MG_ALEscape__task_post_exec(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z31Ti__MG_ALEscape__task_post_execjjjj");
u32 Ti__MG_ALEscape__task_post_exec(u32 a0, u32 a1, u32 a2, u32 a3) {
    return Ti__MG_ALEscape__post_exec(((u32)(*(u32*)((u32)(a0) + 4u))), a1, a2, a3);
}
}  // namespace n002e1788

// 002e17a0 (was src/anon/batch_w83.cpp)
namespace n002e17a0 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct Vec4 {
    f32 x, y, z, w;
    Vec4() {}
    Vec4(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }
    Vec4(const Vec4& o) { QCOPY(this, &o); }
    Vec4& operator=(const Vec4& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
// 0x002da308: definition moved into src/anon/unit_002da040.cpp

s32 func_002e0fe8(void*) asm("func_002e0fe8");
/*TARGET 002e17a0*/
// Direction (scaled xy, normalized) with its length in w; zero if a is not ready.
Vec4 Ti__MG_ALEscape__calc_movement(void* a, f32* b) asm("Ti__MG_ALEscape__calc_movement");
// Direction (scaled xy, normalized) with its length in w; zero if a is not ready.
Vec4 Ti__MG_ALEscape__calc_movement(void* a, f32* b) {
    if (!func_002e0fe8(a)) {
        return Vec4(0.0f, 0.0f, 0.0f, 0.0f);
    }
    Vec4 t;
    t.x = b[0];
    t.y = b[1];
    t.w = t.z = 0.0f;
    f32 k = 25.0f;
    asm volatile("lqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(&t), "f"(k) : "$8", "memory");
    f32 len;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\t"
                 "vaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2 $8, $vi22\n\t"
                 "vaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\t"
                 "vmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
                 : "=f"(len) : "r"(&t) : "$8", "memory");
    t.w = len;
    return t;
}
}  // namespace n002e17a0

// 002e1878 (was src/anon/batch_w51.cpp)
namespace n002e1878 {
void Ti__MG_ALEscape__exec(u32, u32, u32, u32) asm("_Z21Ti__MG_ALEscape__execjjjj");
// 002cf1f8: moved to src/taito/minigame_base.cpp (linked unit)

struct Vec4f { f32 x, y, z, w; };
extern Vec4f D_00362d80 asm("D_00362d80");
// Pooh escape minigame static init: sets a default camera offset (z 590).
/*TARGET 002e1878*/
void Ti__MG_ALEscape__exec(u32 a, u32 b, u32, u32) asm("_Z21Ti__MG_ALEscape__execjjjj");
void Ti__MG_ALEscape__exec(u32 a, u32 b, u32, u32) {
    if (b == 0xffff && a == 1) {
        D_00362d80.x = D_00362d80.y = D_00362d80.w = 0.0f;
        D_00362d80.z = 590.0f;
    }
}
}  // namespace n002e1878

// 002e18b8 (was src/anon/tiny_wrappers_more.cpp)
namespace n002e18b8 {
u32 Ti__MG_ALEscape__exec(u32, u32, u32, u32) asm("_Z21Ti__MG_ALEscape__execjjjj");
/*TARGET 002e18b8*/
u32 Ti__MG_ALEscape__task_exec(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z26Ti__MG_ALEscape__task_execjjjj");
u32 Ti__MG_ALEscape__task_exec(u32 a0, u32 a1, u32 a2, u32 a3) {
    return Ti__MG_ALEscape__exec(0x00000001u, 0x0000ffffu, a2, a3);
}
}  // namespace n002e18b8

// 002e18d8 (was never written: gap function)
namespace n002e18d8 {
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

struct C { void* vt; s32 f4; s32 f8; f32 f12; f32 f16; f32 f20; u8 pad[32]; s32 f56; };
struct J { u8 pad[49]; u8 b49; u8 pad2[10]; f32 f60; f32 f64; f32 f68; };
struct K { void** vt; u8 pad[80]; u8 b84; u8 pad2[7]; f32 f92; };
void Ti__MGObj___OVR__destroy(u8*) asm("Ti__MGObj___OVR__destroy");

u32 func_002e18d8(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_002e18d8");
u32 func_002e18d8(u32 a0, u32 a1, u32 a2, u32 a3) { return init(0, 0xffff, a2, a3); }
}  // namespace n002e18d8


// ---- 2e18f8 (gap, was src/anon/asm_002e18f8.s): sets bit 0x40 in the flag word at +0xabc of the second argument.
namespace n002e18f8 {
void func_002e18f8(void*, u8* p) asm("func_002e18f8");
void func_002e18f8(void*, u8* p) { ((MgYsObj*)p)->flags_abc |= 0x40; }
}  // namespace n002e18f8
