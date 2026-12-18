/*
 * System overview: the player of the Pooh honey hunt minigame in the 100 Acre Wood
 *   (Ti::MGHachimitsuPlayer, "hachimitsu" is honey).
 * What it does in the game: a special player object for the minigame: sets up its state, combines
 *   with Pooh on a message, turns stick input into sideways movement, and holds still when the game
 *   is over.
 * Main functions: the MGHachimitsuPlayer constructor, _OVR_initialize, _OVR_pre_exec, the message
 *   handler (func_002d9ad8), the update, after-update and move steps (func_002d9c10-002d9f10).
 * Globals: ti_mg_hachimitsu_player_vtable, ti_mini_game_current, dk_vsync_func_frame_time.
 * Connections: the other Pooh minigame objects (unit_002d62d0.cpp) and the YS player base.
 * Struct layouts: src/anon/unit_002d96d8_structs.hpp.
 */
// Linked unit 0x002d96d8-0x002d9f10 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "../tozawa/cmenu_top.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"
#include "../ti/minigame_accessors.hpp"
#include "../taito/mg_hachimitsu_po.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../taito/mg_jump.hpp"
#include "unit_002d96d8_structs.hpp"

// 002d96d8 (was src/anon/batch_w26.cpp)
namespace n002d96d8 {
void Ti__MGPlayer__MGPlayer_2(void*) asm("Ti__MGPlayer__MGPlayer_2");
extern u8 ti_mg_hachimitsu_player_vtable[] asm("ti_mg_hachimitsu_player_vtable");
/*TARGET 002d96d8*/
// 0x002d72e0: definition moved into src/anon/unit_002d6f70.cpp

void Ti__MGHachimitsuPlayer__MGHachimitsuPlayer(HachiPlayer* o) asm("Ti__MGHachimitsuPlayer__MGHachimitsuPlayer");
// 0x002d72e0: definition moved into src/anon/unit_002d6f70.cpp

void Ti__MGHachimitsuPlayer__MGHachimitsuPlayer(HachiPlayer* o) {
    Ti__MGPlayer__MGPlayer_2(o);
    o->vtbl = ti_mg_hachimitsu_player_vtable;
    o->pot = 0;
    o->pooh = 0;
    o->skip_hit_check = 1;
    o->field_c00 = 0;
    o->field_c04 = 1;
    o->effect_target = 0;
    o->effect_self = 0;
    o->effect = 0;
}
}  // namespace n002d96d8

// 002d9730 (was src/anon/batch_w27.cpp)
namespace n002d9730 {
// 0x002d7338: definition moved into src/anon/unit_002d6f70.cpp

extern u32 ti_mg_hachimitsu_player_vtable asm("ti_mg_hachimitsu_player_vtable");
void Ti__MGPlayer__MGPlayer_2(void*) asm("Ti__MGPlayer__MGPlayer_2");
// Pooh minigame player constructor: base player setup, its vtable and cleared pot, Pooh
// and effect links.
/*TARGET 002d9730*/
void Ti__MGHachimitsuPlayer__MGHachimitsuPlayer_2(HachiPlayer* p) asm("Ti__MGHachimitsuPlayer__MGHachimitsuPlayer_2");
void Ti__MGHachimitsuPlayer__MGHachimitsuPlayer_2(HachiPlayer* p) {
    Ti__MGPlayer__MGPlayer_2(p);
    p->vtbl = &ti_mg_hachimitsu_player_vtable;
    p->pot = 0;
    p->pooh = 0;
    p->skip_hit_check = 1;
    p->field_c00 = 0;
    p->field_c04 = 1;
    p->effect_target = 0;
    p->effect_self = 0;
    p->effect = 0;
}
}  // namespace n002d9730

// 002d9788 (was src/anon/sweep_002d9788_nsa.cpp)
namespace n002d9788 {
typedef struct V4 { f32 x, y, z, w; } V4;
typedef struct O4s { u8 pad[8]; u32 fl; } O4s;
typedef struct O4 { u8 pad[0xc]; O4s* s; u8 pad2[0x108 - 0x10]; u32 fl; } O4;
void func_001780d8(O4*) asm("_Z13func_001780d8P2O4");
void func_00198860(O4*, s32) asm("_Z13func_00198860P2O4i");
void func_0016bd60(O4*, s32) asm("_Z13func_0016bd60P2O4i");
void YS__OBJ__set_xyzrot(O4*, V4*) asm("_Z19YS__OBJ__set_xyzrotP2O4P2V4");
void func_0017a7d8(O4*) asm("_Z13func_0017a7d8P2O4");
static inline void vset(V4* v, f32 x, f32 y, f32 z, f32 w) { v->x = x; v->y = y; v->z = z; v->w = w; }
// Hunny pot minigame player setup: sets its state, flags and zero rotation.
/*TARGET 002d9788*/
void Ti__MGHachimitsuPlayer___OVR_initialize(O4* p) asm("_Z39Ti__MGHachimitsuPlayer___OVR_initializeP2O4");
void Ti__MGHachimitsuPlayer___OVR_initialize(O4* p) {
    V4 v;
    func_001780d8(p);
    func_00198860(p, 7);
    func_0016bd60(p, 3);
    if (p->s) p->s->fl |= 0x800;
    vset(&v, 0.0f, 0.0f, 0.0f, 0.0f);
    p->fl |= 3;
    YS__OBJ__set_xyzrot(p, &v);
    func_0017a7d8(p);
}
}  // namespace n002d9788

// 002d9810 (was src/anon/batch_wcx2_nsa.cpp)
namespace n002d9810 {
struct Tgt2d9810;
#define W2d9810_QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct W2d9810Vec {
    f32 x, y, z, w;
    W2d9810Vec() {}
    W2d9810Vec(const W2d9810Vec& o) { W2d9810_QCOPY(this, &o); }
    W2d9810Vec& operator=(const W2d9810Vec& o) { if (this != &o) W2d9810_QCOPY(this, &o); return *this; }
} __attribute__((aligned(16)));
struct W2d9810Mtx {
    W2d9810Vec r0, r1, r2, r3;
    W2d9810Mtx() {}
    W2d9810Mtx(const W2d9810Mtx& o) {
        asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                     "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                     : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
    }
    W2d9810Mtx& operator=(const W2d9810Mtx& o) {
        if (this != &o) {
            asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                         "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                         : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
        }
        return *this;
    }
    // inverse of a rigid (orthonormal) transform in place: transpose + negated translation
    void invOrtho() {
        asm volatile(".set noreorder\n\t"
                 "lq $8, 0(%0)\n\tlq $9, 16(%0)\n\tlq $10, 32(%0)\n\tqmfc2 $11, $vf0\n\tlqc2 $vf4, 48(%0)\n\t"
            "pextlw $12, $9, $8\n\tpextuw $13, $9, $8\n\tpextlw $14, $11, $10\n\tpextuw $15, $11, $10\n\t"
            "pcpyld $8, $14, $12\n\tpcpyud $9, $12, $14\n\tpcpyld $10, $15, $13\n\t"
            "qmtc2 $8, $vf1\n\tqmtc2 $9, $vf2\n\tqmtc2 $10, $vf3\n\t"
            "vmulax.xyz ACC, $vf1, $vf4x\n\tvmadday.xyz ACC, $vf2, $vf4y\n\tvmaddz.xyz $vf4, $vf3, $vf4z\n\t"
            "vsub.xyz $vf4, $vf0, $vf4\n\t"
            "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsqc2 $vf4, 48(%0)\n\t.set reorder"
            : : "r"(this) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
    }
    // VU0 matrix * column vector.
    W2d9810Vec operator*(const W2d9810Vec& v) const {
        W2d9810Vec o;
        asm volatile(".set noreorder\n\tlqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)\n\t.set reorder" : : "r"(&o), "r"(this), "r"(&v) : "memory");
        return o;
    }
} __attribute__((aligned(16)));
void o2d9810_00190128(Tgt2d9810*) asm("func_00190128");
void o2d9810_set_obj(Tgt2d9810*, void*, s32) asm("_ZN2YS6TARGET7set_objEPNS_3OBJEi");
struct Tgt2d9810 {
    s32 f0, f4, f8, f12, f16;
    Tgt2d9810(void* obj) { o2d9810_00190128(this); o2d9810_set_obj(this, obj, 0); }
};
struct G2d9810 { u8 pad[201]; u8 over; u8 pad2[336 - 202]; W2d9810Mtx view; };
struct O2d9810 {
    u8 pad0[2884]; s32 f2884; u8 pad1[3056 - 2888];
    void* pot; void* pooh; f32 f3064; u8 f3068; u8 pad2[3]; f32 f3072; bool f3076; u8 pad3[11];
    W2d9810Mtx m;
};
extern G2d9810* g2d9810_game asm("ti_mini_game_current");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
void o2d9810_002d10a0(O2d9810*) asm("Ti__MGPlayer___OVR_pre_exec");
void* o2d9810_0016b740(s32) asm("YS__OBJ__SearchByEntry");
void Ti__MGHachimitsuPo__combine(void*, bool) asm("Ti__MGHachimitsuPo__combine");
s32 o2d9810_is_attach(void*) asm("_ZN2YS3OBJ9is_attachEv");
void o2d9810_001c0d38(void*, O2d9810*, s32, s32) asm("_Z15YS__OBJ__attachjjjj");
s32 Ti__MGHachimitsuPlayer__is_gopher_ready(O2d9810*) asm("Ti__MGHachimitsuPlayer__is_gopher_ready");
void* o2d9810_get_gopher(G2d9810*) asm("_ZN2Ti12MGHachimitsu10get_gopherEv");
s32 Ti__MGHachimitsuPlayer__is_combine_ready(O2d9810*) asm("Ti__MGHachimitsuPlayer__is_combine_ready");
s32 Ti__MGHachimitsu__is_player_operation(G2d9810*) asm("Ti__MGHachimitsu__is_player_operation");
s32 o2d9810_IsExec(void) asm("_ZN2YS5EVENT6IsExecEv");
void o2d9810_001bd3e0(s32, s32, s32, Tgt2d9810*, s32, s32) asm("YS__PLAYER_COMMAND__override");
W2d9810Vec* o2d9810_0016c028(O2d9810*) asm("YS__OBJ__get_pos");
void o2d9810_0011b6a8(W2d9810Mtx*) asm("fmatrix_set_identity");
W2d9810Vec* o2d9810_get_xyzrot(O2d9810*) asm("_ZN2YS3OBJ10get_xyzrotEv");
void o2d9810_rotateXYZ(W2d9810Mtx*, W2d9810Vec*) asm("_ZN2kn7FMatrix9rotateXYZERKNS_7FVectorE");
// Pre-step of the Hachimitsu minigame player each frame: combines Pooh with the player,
// checks the attach state and whether the gopher is ready.
/*TARGET 002d9810*/
void Ti__MGHachimitsuPlayer___OVR_pre_exec(O2d9810* o) asm("Ti__MGHachimitsuPlayer___OVR_pre_exec");
void Ti__MGHachimitsuPlayer___OVR_pre_exec(O2d9810* o)
{
    o2d9810_002d10a0(o);
    G2d9810* g = g2d9810_game;
    if (g->over) return;
    void* pot = o->pot;
    if (pot || (o->pot = pot = o2d9810_0016b740(1630)) != 0) {
        if (o->f3076) {
            Ti__MGHachimitsuPo__combine(pot, !o->f3076);
            o->f3076 = 0;
        }
    }
    void* pooh = o->pooh;
    if (pooh || (o->pooh = pooh = o2d9810_0016b740(1633)) != 0) {
        if (!o2d9810_is_attach(pooh)) o2d9810_001c0d38(o->pooh, o, 0x4000, 0);
    }
    if (Ti__MGHachimitsuPlayer__is_gopher_ready(o)) {
        Tgt2d9810 t(o2d9810_get_gopher(g));
        o2d9810_001bd3e0(o->f2884, 1, 498, &t, 1, 100);
    } else if (Ti__MGHachimitsuPlayer__is_combine_ready(o) && Ti__MGHachimitsu__is_player_operation(g) && !o2d9810_IsExec()) {
        Tgt2d9810 t(o->pot);
        o2d9810_001bd3e0(o->f2884, 1, 461, &t, 1, 100);
    }
    o->f3064 = 0.0f;
    if (!o->f3068) {
        W2d9810Mtx m(g->view);
        m.invOrtho();
        W2d9810Vec p(*o2d9810_0016c028(o));
        p.w = 1.0f;
        W2d9810Vec q = m * p;
        q.w = 1.0f;
        o->f3064 = q.x;
        q.y = 0.0f;
        q.z = 0.0f;
    }
    o2d9810_0011b6a8(&o->m);
    o2d9810_rotateXYZ(&o->m, o2d9810_get_xyzrot(o));
    o->m.r3 = *o2d9810_0016c028(o);
    o->m.r3.w = 1.0f;
    if (0.0f < o->f3072) o->f3072 -= dk_vsync_func_frame_time;
}
}  // namespace n002d9810

// 002d9ad8 (was never written: gap function)
// shared by the functions below (was copied into each namespace)
struct V;
struct Snd;
struct V {
    f32 x, y, z, w;
    V& operator*=(f32 k)
    {
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(this), "f"(k) : "$8", "memory");
        return *this;
    }
    V& operator=(const V& o)
    {
        if (this != &o) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    void Zero() { asm volatile("vsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(this) : "memory"); }
} __attribute__((aligned(16)));
struct Snd { void** vt; };

namespace n002d9ad8 {
extern HachiGame* ti_mini_game_current asm("ti_mini_game_current");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
s32 Ti__MGObj__get_prize_count(s32) asm("Ti__MGObj__get_prize_count");
Snd* YS__OBJ__SearchByEntry(s32) asm("YS__OBJ__SearchByEntry");
void func_001d86a0(s32, s32) asm("func_001d86a0");
u8* func_002d9210(HachiGame*) asm("func_002d9210");
void Ti__MGHachimitsuGopher__combine(u8*) asm("Ti__MGHachimitsuGopher__combine");
void Ti__MGHachimitsuPo__combine(u8*, s32) asm("Ti__MGHachimitsuPo__combine");
void func_001dc920(u32) asm("func_001dc920");
u32 func_0016abf8(HachiPlayer*, s32, s32, s32) asm("func_0016abf8");
V* func_001dc5f8(u32) asm("func_001dc5f8");
V YS__OBJ__get_target_pos(u8*) asm("YS__OBJ__get_target_pos");
u32 func_001dc9d0(u32) asm("func_001dc9d0");
void YS__PLAYER___OVR_exec(HachiPlayer*) asm("YS__PLAYER___OVR_exec");
s32 is_field340_eq14(HachiPlayer*) asm("is_field340_eq14");
void func_0017f540(u8*, s32, f32, f32) asm("func_0017f540");
s32 func_001c0cd8(u8*) asm("func_001c0cd8");
void Ti__MGPlayer___OVR_post_exec(HachiPlayer*) asm("Ti__MGPlayer___OVR_post_exec");
void func_0016ace0(HachiPlayer*, V*) asm("func_0016ace0");
void YS__OBJ__set_xyzrot(HachiPlayer*, V*) asm("YS__OBJ__set_xyzrot");
void Ti__MGHachimitsuPlayer__decide_pos_with_pooh(HachiPlayer*) asm("Ti__MGHachimitsuPlayer__decide_pos_with_pooh");
s32 Ti__MGHachimitsu__check_collision(HachiGame*, HachiPlayer*, u8*, u8*) asm("Ti__MGHachimitsu__check_collision");
void Ti__MGHachimitsuPlayer__damage(HachiPlayer*) asm("Ti__MGHachimitsuPlayer__damage");
s32 Ti__MGHachimitsu__is_player_operation(HachiGame*) asm("Ti__MGHachimitsu__is_player_operation");
s32 Ti__MGHachimitsu__is_reverse_control(HachiGame*) asm("Ti__MGHachimitsu__is_reverse_control");
f32* func_002d73f0(HachiGame*) asm("func_002d73f0");


// Hundred Acre Wood honey minigame: reacts to a player message `m`. Message 498 combines
// the current gopher, 461 combines the honey pot; then it (re)starts the link effect on
// the player and the target effect at that object's position.
void func_002d9ad8(HachiPlayer* o, u16* m) asm("func_002d9ad8");
void func_002d9ad8(HachiPlayer* o, u16* m)
{
    u8* s = 0;
    if (*m == 498) {
        u8* t = func_002d9210(ti_mini_game_current);
        if (!t) return;
        Ti__MGHachimitsuGopher__combine(t);
        s = t;
    } else if (*m == 461) {
        Ti__MGHachimitsuPo__combine(o->pot, 1);
        s = o->pot;
    }
    if (s) {
        if (o->effect) func_001dc920(o->effect);
        o->effect = func_0016abf8(o, 1, 0, 0);
        if (o->effect) {
            *func_001dc5f8(o->effect) = YS__OBJ__get_target_pos(s);
            o->effect_target = s;
        }
        if (o->effect_self) func_001dc920(o->effect_self);
        o->effect_self = func_0016abf8(o, 0, 0, 0);
        if (o->effect_self) *func_001dc5f8(o->effect_self) = YS__OBJ__get_target_pos((u8*)o);
    }
}
}  // namespace n002d9ad8

// 002d9c10 (was never written: gap function)
namespace n002d9c10 {
extern HachiGame* ti_mini_game_current asm("ti_mini_game_current");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
s32 Ti__MGObj__get_prize_count(s32) asm("Ti__MGObj__get_prize_count");
Snd* YS__OBJ__SearchByEntry(s32) asm("YS__OBJ__SearchByEntry");
void func_001d86a0(s32, s32) asm("func_001d86a0");
u8* func_002d9210(HachiGame*) asm("func_002d9210");
void Ti__MGHachimitsuGopher__combine(u8*) asm("Ti__MGHachimitsuGopher__combine");
void Ti__MGHachimitsuPo__combine(u8*, s32) asm("Ti__MGHachimitsuPo__combine");
void func_001dc920(u32) asm("func_001dc920");
u32 func_0016abf8(HachiPlayer*, s32, s32, s32) asm("func_0016abf8");
V* func_001dc5f8(u32) asm("func_001dc5f8");
V YS__OBJ__get_target_pos(u8*) asm("YS__OBJ__get_target_pos");
u32 func_001dc9d0(u32) asm("func_001dc9d0");
void YS__PLAYER___OVR_exec(HachiPlayer*) asm("YS__PLAYER___OVR_exec");
s32 is_field340_eq14(HachiPlayer*) asm("is_field340_eq14");
void func_0017f540(u8*, s32, f32, f32) asm("func_0017f540");
s32 func_001c0cd8(u8*) asm("func_001c0cd8");
void Ti__MGPlayer___OVR_post_exec(HachiPlayer*) asm("Ti__MGPlayer___OVR_post_exec");
void func_0016ace0(HachiPlayer*, V*) asm("func_0016ace0");
void YS__OBJ__set_xyzrot(HachiPlayer*, V*) asm("YS__OBJ__set_xyzrot");
void Ti__MGHachimitsuPlayer__decide_pos_with_pooh(HachiPlayer*) asm("Ti__MGHachimitsuPlayer__decide_pos_with_pooh");
s32 Ti__MGHachimitsu__check_collision(HachiGame*, HachiPlayer*, u8*, u8*) asm("Ti__MGHachimitsu__check_collision");
void Ti__MGHachimitsuPlayer__damage(HachiPlayer*) asm("Ti__MGHachimitsuPlayer__damage");
s32 Ti__MGHachimitsu__is_player_operation(HachiGame*) asm("Ti__MGHachimitsu__is_player_operation");
s32 Ti__MGHachimitsu__is_reverse_control(HachiGame*) asm("Ti__MGHachimitsu__is_reverse_control");
f32* func_002d73f0(HachiGame*) asm("func_002d73f0");


// Per-frame update of the player in the honey hunt minigame: runs the normal player
// update, then handles the pot and Pooh link, the movement and the hit effects on the
// target.
void func_002d9c10(HachiPlayer* o) asm("func_002d9c10");
void func_002d9c10(HachiPlayer* o)
{
    YS__PLAYER___OVR_exec(o);
    HachiGame* g = ti_mini_game_current;
    if (g->over || g->field_1e0) return;
    if (!is_field340_eq14(o) || (is_field340_eq14(o) && (o->flags & 0x10) && o->move_x != 0.0f)) {
        s32 a = 0, b = 0;
        if (o->move_x < 0.0f) { a = 152; b = 154; }
        else if (0.0f < o->move_x) { a = 153; b = 155; }
        func_0017f540(o->motion, a, 8.0f, 0.0f);
        if (o->pooh) func_0017f540(o->pooh + 320, a, 8.0f, 0.0f);
        if (o->pot && func_001c0cd8(o->pot)) func_0017f540(o->pot + 320, b, 8.0f, 0.0f);
    }
    if (o->effect) {
        if (func_001dc9d0(o->effect)) {
            *func_001dc5f8(o->effect) = YS__OBJ__get_target_pos(o->effect_target);
        } else {
            func_001dc920(o->effect);
            o->effect = 0;
        }
    }
    if (o->effect_self) {
        if (func_001dc9d0(o->effect_self)) {
            *func_001dc5f8(o->effect_self) = YS__OBJ__get_target_pos((u8*)o);
        } else {
            func_001dc920(o->effect_self);
            o->effect_self = 0;
        }
    }
}
}  // namespace n002d9c10

// 002d9e00 (was never written: gap function)
namespace n002d9e00 {
extern HachiGame* ti_mini_game_current asm("ti_mini_game_current");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
s32 Ti__MGObj__get_prize_count(s32) asm("Ti__MGObj__get_prize_count");
Snd* YS__OBJ__SearchByEntry(s32) asm("YS__OBJ__SearchByEntry");
void func_001d86a0(s32, s32) asm("func_001d86a0");
u8* func_002d9210(HachiGame*) asm("func_002d9210");
void Ti__MGHachimitsuGopher__combine(u8*) asm("Ti__MGHachimitsuGopher__combine");
void Ti__MGHachimitsuPo__combine(u8*, s32) asm("Ti__MGHachimitsuPo__combine");
void func_001dc920(u32) asm("func_001dc920");
u32 func_0016abf8(HachiPlayer*, s32, s32, s32) asm("func_0016abf8");
V* func_001dc5f8(u32) asm("func_001dc5f8");
V YS__OBJ__get_target_pos(u8*) asm("YS__OBJ__get_target_pos");
u32 func_001dc9d0(u32) asm("func_001dc9d0");
void YS__PLAYER___OVR_exec(HachiPlayer*) asm("YS__PLAYER___OVR_exec");
s32 is_field340_eq14(HachiPlayer*) asm("is_field340_eq14");
void func_0017f540(u8*, s32, f32, f32) asm("func_0017f540");
s32 func_001c0cd8(u8*) asm("func_001c0cd8");
void Ti__MGPlayer___OVR_post_exec(HachiPlayer*) asm("Ti__MGPlayer___OVR_post_exec");
void func_0016ace0(HachiPlayer*, V*) asm("func_0016ace0");
void YS__OBJ__set_xyzrot(HachiPlayer*, V*) asm("YS__OBJ__set_xyzrot");
void Ti__MGHachimitsuPlayer__decide_pos_with_pooh(HachiPlayer*) asm("Ti__MGHachimitsuPlayer__decide_pos_with_pooh");
s32 Ti__MGHachimitsu__check_collision(HachiGame*, HachiPlayer*, u8*, u8*) asm("Ti__MGHachimitsu__check_collision");
void Ti__MGHachimitsuPlayer__damage(HachiPlayer*) asm("Ti__MGHachimitsuPlayer__damage");
s32 Ti__MGHachimitsu__is_player_operation(HachiGame*) asm("Ti__MGHachimitsu__is_player_operation");
s32 Ti__MGHachimitsu__is_reverse_control(HachiGame*) asm("Ti__MGHachimitsu__is_reverse_control");
f32* func_002d73f0(HachiGame*) asm("func_002d73f0");


// Honey hunt player after update: when the game is over holds him at zero offset and
// rotation; otherwise moves him along the path next to Pooh and checks collision for
// damage (unless already hit this frame or in a state that ignores it).
void func_002d9e00(HachiPlayer* o) asm("func_002d9e00");
void func_002d9e00(HachiPlayer* o)
{
    Ti__MGPlayer___OVR_post_exec(o);
    HachiGame* g = ti_mini_game_current;
    if (g->over) {
        V v;
        v.w = v.z = v.y = v.x = 0.0f;
        func_0016ace0(o, &v);
        v.w = v.z = v.y = v.x = 0.0f;
        YS__OBJ__set_xyzrot(o, &v);
        return;
    }
    o->field_bf8 += o->move_x;
    Ti__MGHachimitsuPlayer__decide_pos_with_pooh(o);
    if (!o->skip_hit_check) {
        if (Ti__MGHachimitsu__check_collision(g, o, o->field_c50, o->field_c10) > 0 && !is_field340_eq14(o) &&
            !((s32 (*)(HachiPlayer*))((void**)o->vtbl)[24])(o))
            Ti__MGHachimitsuPlayer__damage(o);
    }
    if (o->skip_hit_check) o->skip_hit_check = 0;
}
}  // namespace n002d9e00


// 002d9f10 (F17: was whole asm, src/anon/asm_002d9f10.s)
namespace n002d9f10 {
// Sideways push of a minigame object: (target's v.x, 0, 0, 0) * 15 * rate * frame time * 0.5, negated by a mode test.
// The x component is read as a field of the same vector type (`t->v.x`): a store to V::w/y/z can then never
// overlap that read, so only the x store waits for it and the 15.0f load is not pulled in front of the stores.
struct V {
    f32 x, y, z, w;
    V(f32 ax, f32 ay, f32 az, f32 aw) { x = ax; y = ay; z = az; w = aw; }
    V& operator*=(f32 k)
    {
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(this), "f"(k) : "$8", "memory");
        return *this;
    }
    V& operator=(const V& o)
    {
        if (this != &o) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    void Zero() { asm volatile("vsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(this) : "memory"); }
} __attribute__((aligned(16)));
struct Tgt {
    u8 pad0[8];
    u32 flags;
    u8 pad1[2608 - 12];
    V v;
};
struct Obj {
    u8 pad0[16];
    V move;
    u8 pad1[2884 - 32];
    Tgt* target;
    u8 pad2[3068 - 2888];
    u8 f3068;
};
extern u8* ti_mini_game_current asm("ti_mini_game_current");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
s32 Ti__MGHachimitsu__is_player_operation(u8*) asm("Ti__MGHachimitsu__is_player_operation");
s32 Ti__MGHachimitsu__is_reverse_control(u8*) asm("Ti__MGHachimitsu__is_reverse_control");
f32* func_002d73f0(u8*) asm("func_002d73f0");

// Honey minigame player move: sideways movement from the stick X, scaled by entry 2 (target flag
// 4) or 1 of the game speed table, and negated unless the controls are reversed.
void func_002d9f10(Obj* o) asm("func_002d9f10");
void func_002d9f10(Obj* o)
{
    o->move.Zero();
    u8* g = ti_mini_game_current;
    if (!g || o->f3068) return;
    if (!Ti__MGHachimitsu__is_player_operation(g)) return;
    Tgt* t = o->target;
    V d(t->v.x, 0.0f, 0.0f, 0.0f);
    f32 k = 15.0f;
    if (t->flags & 4) k = func_002d73f0(g)[2] * k;
    else k = func_002d73f0(g)[1] * k;
    d *= k * dk_vsync_func_frame_time * 0.5f;
    if (!Ti__MGHachimitsu__is_reverse_control(g)) d *= -1.0f;
    o->move = d;
}
}  // namespace n002d9f10
