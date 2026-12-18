/*
 * System overview: the Light Cycle minigame in Space Paranoids (YS::LIGHTCYCLE and the light cycle
 *   player YS::TRPLAYER).
 * What it does in the game: builds the bike, attaches the player to it and links its motions; each
 *   frame the player turns left or right and moves according to queued requests, and the bike reports
 *   its request argument to the 2D minigame.
 * Main functions: YS::LIGHTCYCLE constructors, destructors, Init, check_turn, request,
 *   get_request_arg; YS::TRPLAYER constructors and _OVR_exec; the TRPLAYER initialize step.
 * Globals: ys_lightcycle_instance, ys_player, ys_trplayer_vtable.
 * Connections: Tz::Mg2DTron (the minigame screen), YS::PLAYER and the jump actions.
 * Struct layouts: src/anon/unit_001ce6e8_structs.hpp.
 */
#include "../common/types.h"
#include "../tozawa/cmenu_top.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"
#include "../kn/fvector.hpp"
#include "tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../yasui/libys/sora.hpp"
#include "unit_001ce6e8_structs.hpp"

#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")

// ---- 001ce6e8 gap (never-written function)
namespace g001ce6e8 {
u32 YS__ACTION_JUMP__start(u32, u8*) asm("YS__ACTION_JUMP__start");
u32 func_001ce6e8(u32 a, u8* o) asm("func_001ce6e8");
u32 func_001ce6e8(u32 a, u8* o) {
    ((YsObj1ce6e8*)o)->flags_10c = (((YsObj1ce6e8*)o)->flags_10c | 0x10) & ~0x80000;
    return YS__ACTION_JUMP__start(a, o);
}
}  // namespace g001ce6e8

// ---- 001ce718 gap (never-written function)
namespace g001ce718 {
u32 YS__ACTION_JUMP__end(u32, u8*) asm("YS__ACTION_JUMP__end");
u32 func_001ce718(u32 a, u8* o) asm("func_001ce718");
u32 func_001ce718(u32 a, u8* o) {
    ((YsObj1ce6e8*)o)->flags_10c &= ~0x10;
    return YS__ACTION_JUMP__end(a, o);
}
}  // namespace g001ce718

// ---- 001ce740 gap (never-written function)
// shared by the functions below (was copied into each namespace)
struct Vq;
struct Vq { f32 x, y, z, w; Vq& operator=(const Vq& s) { if (this != &s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&s) : "$8", "memory"); return *this; } } __attribute__((aligned(16)));

namespace g001ce740 {
void YS__ACTION_JUMP__control(u32, u8*) asm("YS__ACTION_JUMP__control");
Vq YS__OBJ__get_wish_dir() asm("YS__OBJ__get_wish_dir");
// Jump move step: once flag 0x80000 is set the move speed is zeroed; before that it uses the
// wished direction (taken when not moving yet) at the param speed, and sets 0x80000 when 0x40000
// is set. Then runs the jump control.
void func_001ce740(u32 a, u8* o) asm("func_001ce740");
void func_001ce740(u32 a, u8* o) {
    YsObj1ce6e8* ob = (YsObj1ce6e8*)o;
    u32 f = ob->flags_10c;
    if (f & 0x80000) {
        ob->movement[3] = 0.0f;
    } else {
        if (f & 0x40000) ob->flags_10c = f | 0x80000;
        if (ob->movement[3] == 0.0f) *(Vq*)ob->movement = YS__OBJ__get_wish_dir();
        ob->movement[3] = ob->param_ce6e8->jump_speed;
    }
    YS__ACTION_JUMP__control(a, o);
}
}  // namespace g001ce740

// ---- 001ce7e8 gap (never-written function)
namespace g001ce7e8 {
Vq action_jump_calc_movement_limit(u32, u8*, f32, f32) asm("action_jump_calc_movement_limit");
Vq func_001ce7e8(u32 a, u8* o) asm("func_001ce7e8");
Vq func_001ce7e8(u32 a, u8* o) {
    YsObjParam* p = ((YsObj1ce6e8*)o)->param_ce6e8;
    return action_jump_calc_movement_limit(a, o, p->field_28, p->field_2c);
}
}  // namespace g001ce7e8

// ---- 001ce820 from src/anon/tiny_wrappers_more.cpp
namespace n001ce820 {
u32 YS__ACTION_JUMP___land(u32, u32, u32, u32) asm("_Z22YS__ACTION_JUMP___landjjjj");
u32 YS__ACTION_LKDASH_JUMP__land(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z28YS__ACTION_LKDASH_JUMP__landjjjj");
u32 YS__ACTION_LKDASH_JUMP__land(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS__ACTION_JUMP___land(a0, a1, 0x00000016u, a3);
}
}  // namespace n001ce820

// ---- 001ce838 from src/anon/tiny.cpp
namespace n001ce838 {
void YS__ACTION__jump(void*) asm("_Z16YS__ACTION__jumpPv");
void YS__ACTION_LKDASH_JUMP__jump(BD_VALUE* bd) asm("_Z28YS__ACTION_LKDASH_JUMP__jumpP8BD_VALUE");
void YS__ACTION_LKDASH_JUMP__jump(BD_VALUE* bd) { YS__ACTION__jump(bd); }
}  // namespace n001ce838

// ---- 001ce850 gap (never-written function)
namespace g001ce850 {
void YS__OBJ__prepare_jump_height(u8*) asm("YS__OBJ__prepare_jump_height");
void func_0016bd60(u8*, s32) asm("func_0016bd60");
void func_001ce850(u32, u8* o) asm("func_001ce850");
void func_001ce850(u32, u8* o) {
    YS__OBJ__prepare_jump_height(o);
    func_0016bd60(o, 26);
}
}  // namespace g001ce850

// ---- 001ce880 from src/anon/tiny_auto80_solver.cpp
namespace n001ce880 {
u32 Tz__Mg2DTron__Mg2DTron(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z22Tz__Mg2DTron__Mg2DTronjjjjjjjj");
// Light cycle base constructor: resets its state and request and builds its parts.
u32 YS__LIGHTCYCLE__LIGHTCYCLE_base(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z31YS__LIGHTCYCLE__LIGHTCYCLE_basejjjjjjjj");
u32 YS__LIGHTCYCLE__LIGHTCYCLE_base(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    ((LightCycle*)r4)->state = 0;
    r16 = r4;
    ((LightCycle*)r16)->req = 0u;
    r4 = (u32)((s32)r4 + (12));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__Mg2DTron__Mg2DTron)(r4, r5, r6, r7, r8, r9, r10, r11);
    ((LightCycle*)r16)->req1_arg = 0u;
    ((LightCycle*)r16)->req2_arg = 0u;
    return r2;
}
}  // namespace n001ce880

// ---- 001ce8b8 from src/anon/tiny_auto80_solver.cpp
namespace n001ce8b8 {
u32 Tz__Mg2DTron__Mg2DTron(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z22Tz__Mg2DTron__Mg2DTronjjjjjjjj");
// Light cycle constructor: resets its state and request and builds its parts.
u32 YS__LIGHTCYCLE__LIGHTCYCLE(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z26YS__LIGHTCYCLE__LIGHTCYCLEjjjjjjjj");
u32 YS__LIGHTCYCLE__LIGHTCYCLE(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    ((LightCycle*)r4)->state = 0;
    r16 = r4;
    ((LightCycle*)r16)->req = 0u;
    r4 = (u32)((s32)r4 + (12));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__Mg2DTron__Mg2DTron)(r4, r5, r6, r7, r8, r9, r10, r11);
    ((LightCycle*)r16)->req1_arg = 0u;
    ((LightCycle*)r16)->req2_arg = 0u;
    return r2;
}
}  // namespace n001ce8b8

// ---- 001ce8f0 from src/anon/tiny_auto80_fptr4.cpp
namespace n001ce8f0 {
u32 Tz__Mg2DTron__dtor(u32, u32, u32, u32) asm("_Z18Tz__Mg2DTron__dtorjjjj");
// Light cycle destructor (base variant): runs the light cycle 2D minigame destructor on its part.
u32 YS__LIGHTCYCLE__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z25YS__LIGHTCYCLE__dtor_basejjjj");
u32 YS__LIGHTCYCLE__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    r4 = (u32)((s32)r4 + (12));
    u32 (*fp_call4_00287760)(u32, u32, u32, u32) = Tz__Mg2DTron__dtor;
    r2 = fp_call4_00287760(r4, r5, r6, r7);
    return r2;
}
}  // namespace n001ce8f0

// ---- 001ce910 from src/anon/tiny_auto80_fptr4.cpp
namespace n001ce910 {
u32 Tz__Mg2DTron__dtor(u32, u32, u32, u32) asm("_Z18Tz__Mg2DTron__dtorjjjj");
// Light cycle destructor: runs the light cycle 2D minigame destructor on its embedded part.
u32 YS__LIGHTCYCLE__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z20YS__LIGHTCYCLE__dtorjjjj");
u32 YS__LIGHTCYCLE__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    r4 = (u32)((s32)r4 + (12));
    u32 (*fp_call4_00287760)(u32, u32, u32, u32) = Tz__Mg2DTron__dtor;
    r2 = fp_call4_00287760(r4, r5, r6, r7);
    return r2;
}
}  // namespace n001ce910

// ---- 001ce930 from src/anon/batch_w92.cpp
namespace n001ce930 {
inline void* operator new(unsigned int, void* p) { return p; }
struct S1ce { s32 state; u32 f4; union { struct { u32 r0 : 1; u32 r1 : 1; } b; u32 req; }; };
u32 func_00167f18(s32) asm("func_00167f18");
void YS__LIGHTCYCLE__create_seq_sides(S1ce*, s32) asm("YS__LIGHTCYCLE__create_seq_sides");
s32 YS__BTLOBJ__is_damage_motion(u8*) asm("YS__BTLOBJ__is_damage_motion");
void YS__LIGHTCYCLE__check_turn(S1ce*, u8*, u32) asm("YS__LIGHTCYCLE__check_turn");
extern u8* ys_player asm("ys_player");
// Light cycle state step: builds the side sequence, handles damage motions and checks
// for turns.
void wt_001ce930(S1ce*) asm("_Z20YS__LIGHTCYCLE__execjjjj");
void wt_001ce930(S1ce* s) {
    s32 on = 2;
    s32 one = 1;
    u32 v = func_00167f18(0);
    u8* t = ys_player;
    if (s->b.r1) {
        s32 st = s->state;
        if (st < 2) {
            YS__LIGHTCYCLE__create_seq_sides(s, 2);
            s->state = on;
            st = on;
        }
        if (st == on && (!YS__BTLOBJ__is_damage_motion(t) || (((YsObj1ce6e8*)t)->flags_160 & 0x10))) YS__LIGHTCYCLE__check_turn(s, t, v);
    } else if (s->b.r0) {
        if (s->state <= 0) {
            YS__LIGHTCYCLE__create_seq_sides(s, 0);
            s->state = one;
        }
    } else {
        switch (s->state) {
        case 1: YS__LIGHTCYCLE__create_seq_sides(s, 1); break;
        case 2: YS__LIGHTCYCLE__create_seq_sides(s, 4); break;
        }
        s->state = 0;
    }
    s->req = 0;
}
}  // namespace n001ce930

// ---- 001cea48 from src/anon/batch_w89.cpp
namespace n001cea48 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QWord {
    union { u32 v[4]; f32 f[4]; };
    QWord() {}
    QWord(const QWord& o) { QCOPY(this, &o); }
    QWord& operator=(const QWord& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
static inline QWord operator-(const QWord& a, const QWord& b)
{
    QWord r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
                 : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
struct Cea { s32 state; u32 b0 : 1; u32 b1 : 1; u32 rest : 30; };
void Tz__Mg2DTron__CreateSeq(u8*, u32, u32) asm("Tz__Mg2DTron__CreateSeq");
// Light Cycle minigame: on left/right pad input, plays the turn arrow animation and sets
// the bike's turn state (1 left, 2 right).
void YS__LIGHTCYCLE__check_turn(Cea* o, u8* e, u64* pad) asm("YS__LIGHTCYCLE__check_turn");
void YS__LIGHTCYCLE__check_turn(Cea* o, u8* e, u64* pad) {
    u64 b = *pad;
    if ((b & (1ULL << 34)) && (u8)o->b0) {
        Tz__Mg2DTron__CreateSeq((u8*)o + 12, 0, 3);
        if (o->b1) Tz__Mg2DTron__CreateSeq((u8*)o + 12, 1, 4);
        ((YsObj1ce6e8*)e)->turn_state = 1;
        o->state = 3;
    } else if ((b & (1ULL << 35)) && o->b1) {
        Tz__Mg2DTron__CreateSeq((u8*)o + 12, 1, 3);
        if ((u8)o->b0) Tz__Mg2DTron__CreateSeq((u8*)o + 12, 0, 4);
        ((YsObj1ce6e8*)e)->turn_state = 2;
        o->state = 3;
    }
}
}  // namespace n001cea48

// ---- 001ceb40 from src/anon/auto80_199_queue.cpp
namespace n001ceb40 {
// Creates the light cycle trail sequences for each side flagged in the light cycle's
// side mask.
void YS__LIGHTCYCLE__create_seq_sides(u8* lightCycle, u32 a1) asm("_Z32YS__LIGHTCYCLE__create_seq_sidesPhj");
void YS__LIGHTCYCLE__create_seq_sides(u8* lightCycle, u32 a1) {
    s32 i = 0;
    while (i < 2) {
        s32 x = ((LightCycle*)lightCycle)->sides;
        s32 v = (x >> i) & 1;
        u8 b = (u8)v;
        if (b != 0) {
            Tz__Mg2DTron__CreateSeq((u32)((LightCycle*)lightCycle)->tron, (u32)i, a1);
        }
        i = i + 1;
    }
}
}  // namespace n001ceb40

// ---- 001cebb0 from src/anon/batch_w2365.cpp
namespace n001cebb0 {
struct TASK;
typedef void (*W2365_TaskFn)(TASK*);
struct W2365_Task { u8 pad[0x30]; W2365_TaskFn next; };
void* W2365_AreaAlloc(u32) asm("_ZN4AREA5AllocEj");
W2365_Task* W2365_CreateTask(s32, s32, W2365_TaskFn) asm("_ZN5FIELD10CreateTaskEiiPFvP4TASKE");
struct W2365_Obj;
void YS__LIGHTCYCLE__LIGHTCYCLE(W2365_Obj*) asm("YS__LIGHTCYCLE__LIGHTCYCLE");
void YS__LIGHTCYCLE__Exec(TASK*) asm("YS__LIGHTCYCLE__Exec");
void func_001cec28(TASK*) asm("func_001cec28");
struct W2365_Obj {
    u8 data[60];
    static void* operator new(unsigned int n) { return W2365_AreaAlloc(n); }
    W2365_Obj() { YS__LIGHTCYCLE__LIGHTCYCLE(this); }
};
extern W2365_Obj* ys_lightcycle_instance asm("ys_lightcycle_instance");
// Creates the light cycle (Space Paranoids) object and starts its task.
void YS__LIGHTCYCLE__Init(void) asm("YS__LIGHTCYCLE__Init");
void YS__LIGHTCYCLE__Init(void)
{
    ys_lightcycle_instance = new W2365_Obj;
    W2365_CreateTask(1, 14001, YS__LIGHTCYCLE__Exec)->next = func_001cec28;
}
}  // namespace n001cebb0

// ---- 001cec08 from src/anon/tiny_wrappers_imp.cpp
namespace n001cec08 {
u32 YS__LIGHTCYCLE__exec(u32, u32, u32, u32) asm("_Z20YS__LIGHTCYCLE__execjjjj");
u32 YS__LIGHTCYCLE__Exec(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z20YS__LIGHTCYCLE__Execjjjj");
extern u32 D_003521d0_g asm("ys_lightcycle_instance");
// Runs the light cycle minigame update.
u32 YS__LIGHTCYCLE__Exec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3;
    r4 = D_003521d0_g;

    return YS__LIGHTCYCLE__exec(r4, r5, r6, r7);
}
}  // namespace n001cec08

// ---- 001cec28 gap (never-written function)
namespace g001cec28 {
extern u8* ys_lightcycle_instance asm("ys_lightcycle_instance");
void YS__LIGHTCYCLE__dtor(u8*) asm("YS__LIGHTCYCLE__dtor");
void func_00105110(u8*) asm("func_00105110");
// Frees the Light Cycle object if it exists.
void func_001cec28() asm("func_001cec28");
void func_001cec28() {
    u8* p = ys_lightcycle_instance;
    if (p) {
        YS__LIGHTCYCLE__dtor(p);
        func_00105110(p);
    }
    ys_lightcycle_instance = 0;
}
}  // namespace g001cec28

// ---- 001cec70 from src/anon/auto80_199_queue.cpp
namespace n001cec70 {
// Queues a light cycle request with the given side flags `sides` and values `a0`/`a2`.
void YS__LIGHTCYCLE__request(u32 a0, u32 sides, u32 a2) asm("_Z23YS__LIGHTCYCLE__requestjjj");
void YS__LIGHTCYCLE__request(u32 a0, u32 sides, u32 a2) {
    u32 p = ys_lightcycle_instance;
    if (p == 0) {
        return;
    }

    a2 = a2 & 0xffu;
    ((LightCycle*)p)->sides = sides;

    if (a2 != 0) {
        u32 lightCycle = ys_lightcycle_instance;
        u32 t = ((LightCycle*)lightCycle)->req;
        t = t | 1u;
        ((LightCycle*)lightCycle)->req = t;

        u32 p2 = ys_lightcycle_instance;
        ((LightCycle*)p2)->req1_arg = a0;
        return;
    }

    u32 lightCycle = ys_lightcycle_instance;
    u32 t = ((LightCycle*)lightCycle)->req;
    t = t | 2u;
    ((LightCycle*)lightCycle)->req = t;

    u32 p2 = ys_lightcycle_instance;
    ((LightCycle*)p2)->req2_arg = a0;
}
}  // namespace n001cec70

// ---- 001cecc8 from src/anon/tiny_auto80_queue.cpp
namespace n001cecc8 {
extern u8 ys_lightcycle_instance asm("ys_lightcycle_instance");
// Returns the request argument of the light cycle (the Space Paranoids bike), depending
// on its state.
u32 YS__LIGHTCYCLE__get_request_arg() asm("_Z31YS__LIGHTCYCLE__get_request_argv");
u32 YS__LIGHTCYCLE__get_request_arg() {
    LightCycle* v0 = *(LightCycle**)&ys_lightcycle_instance;
    s32 state;
    s32 t7;

    if (v0 == 0) {
        goto ret0;
    }

    state = v0->state;
    if (state <= 0) {
        goto ret0;
    }

    t7 = state < 3;
    if (t7 != 0) {
        goto ret52;
    }

    t7 = 3;
    if (state == t7) {
        goto ret56;
    }

ret0:
    return 0;

ret56:
    return v0->req2_arg;

ret52:
    return v0->req1_arg;
}
}  // namespace n001cecc8

// ---- 001ced10 from src/anon/batch_w34.cpp
namespace n001ced10 {
void YS__PLAYER__ctor_b(void*, u32, u32, u32, u32) asm("YS__PLAYER__ctor_b");
void YS__SINGLETON_SE__SINGLETON_SE(void*) asm("YS__SINGLETON_SE__SINGLETON_SE");
extern void* ys_trplayer_vtable[] asm("ys_trplayer_vtable");
// Probably the Light Cycle player constructor body: builds the player and clears its
// turn state.
void YS__TRPLAYER__TRPLAYER_base(u8* p, u32 a, u32 b, u32 c) asm("YS__TRPLAYER__TRPLAYER_base");
void YS__TRPLAYER__TRPLAYER_base(u8* p, u32 a, u32 b, u32 c) {
    YS__PLAYER__ctor_b(p, a, 0, b, c);
    ((YsObj1ce6e8*)p)->field_b68 = 0;
    ((YsObj1ce6e8*)p)->turn_state = 0;
    ((YsObj1ce6e8*)p)->vtable = ys_trplayer_vtable;
    YS__SINGLETON_SE__SINGLETON_SE(((YsObj1ce6e8*)p)->singleton_se);
    ((YsObj1ce6e8*)p)->flags_58c |= 4;
}
}  // namespace n001ced10

// ---- 001ced68 from src/anon/batch_w35.cpp
namespace n001ced68 {
void YS__PLAYER__ctor_b(void*, u32, u32, u32, u32) asm("YS__PLAYER__ctor_b");
void YS__SINGLETON_SE__SINGLETON_SE(void*) asm("YS__SINGLETON_SE__SINGLETON_SE");
extern u8 ys_trplayer_vtable[] asm("ys_trplayer_vtable");
// Probably the Light Cycle (Tron) player constructor: builds the player and clears its
// turn state.
void YS__TRPLAYER__TRPLAYER(u8* p, u32 a1, u32 a2, u32 a3) asm("YS__TRPLAYER__TRPLAYER");
void YS__TRPLAYER__TRPLAYER(u8* p, u32 a1, u32 a2, u32 a3) {
    YS__PLAYER__ctor_b(p, a1, 0, a2, a3);
    ((YsObj1ce6e8*)p)->field_b68 = 0;
    ((YsObj1ce6e8*)p)->turn_state = 0;
    ((YsObj1ce6e8*)p)->vtable = ys_trplayer_vtable;
    YS__SINGLETON_SE__SINGLETON_SE(((YsObj1ce6e8*)p)->singleton_se);
    ((YsObj1ce6e8*)p)->flags_58c |= 4;
}
}  // namespace n001ced68

// ---- 001cedc0 from src/anon/batch_wcx2.cpp
namespace n001cedc0 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));
struct VA14;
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
void LIGHTSET__init(void* p) asm("LIGHTSET__init");
struct PoolI {
    u8 d[112];
    PoolI() { LIGHTSET__init(this); }
    ~PoolI() {}
} __attribute__((aligned(16)));
void func_001780d8(u8*) asm("func_001780d8");
u8* func_0016b740_edc0(u32) asm("YS__OBJ__SearchByEntry");
void YS__OBJ__attach(u8*, u8*, u32, u32) asm("YS__OBJ__attach");
void func_0017fd30(u8*, u8*) asm("func_0017fd30");
void func_0017f488_edc0(u8*, u32, f32, f32) asm("YS__MOTION__start_2");
void func_0017f5e0(u8*, u32, u32, f32, f32) asm("func_0017f5e0");
void func_0016bd60_edc0(u8*, u32) asm("func_0016bd60");
void func_00198860(u8*, u32) asm("func_00198860");
// Light Cycle player setup: creates the bike, attaches the player to it, links the
// motions and starts the riding pose.
void YS__OBJ__VTABLE_TRPLAYER__initialize(u8* p) asm("YS__OBJ__VTABLE_TRPLAYER__initialize");
void YS__OBJ__VTABLE_TRPLAYER__initialize(u8* p) {
    func_001780d8(p);
    u8* r = func_0016b740_edc0(1620);
    ((YsObj1ce6e8*)p)->attached = (YsObj1ce6e8*)r;
    if (r) {
        YS__OBJ__attach(r, p, 16386, 0);
        func_0017fd30(((YsObj1ce6e8*)p)->motion, ((YsObj1ce6e8*)p)->attached->motion);
    }
    f32 z = 0.0f;
    func_0017f488_edc0(((YsObj1ce6e8*)p)->motion, 44, z, z);
    func_0017f5e0(((YsObj1ce6e8*)p)->motion, 0, 0, z, z);
    func_0016bd60_edc0(p, 23);
    func_00198860(p, 9);
}
}  // namespace n001cedc0

// ---- 001cee80 gap (never-written function)
namespace g001cee80 {
// Sets the movement direction of an attached object: +1 or -1 along X from its owner's
// speed, or its own facing when still.
void func_001cee80(YsObj1ce6e8* p) asm("func_001cee80");
void func_001cee80(YsObj1ce6e8* p) {
    YsObj1ce6e8* o = p;
    YsObj1ce6e8* q = o->field_b44;
    f32 v = q->field_a30 * q->field_a3c;
    if (v != 0.0f) {
        f32 s;
        if (v > 0.0f) s = 1.0f; else s = -1.0f;
        o->movement[0] = s; o->movement[1] = 0.0f; o->movement[2] = 0.0f; o->movement[3] = o->move_speed_1;
    } else {
        *(Vq*)o->movement = *(Vq*)o->xyzrot;
        o->movement[3] = 0.0f;
    }
}
}  // namespace g001cee80

// ---- 001ceef8 from src/anon/batch_w1789_nsa.cpp
namespace n001ceef8 {
struct W1789Vec { u8 b[16]; };
struct W1789Obj { u8 pad[0x7f8]; u32 flags; u8 pad2[0xb70 - 0x7fc]; s32 state; };
void YS__OBJ__get_dir(W1789Vec*, W1789Obj*) asm("YS__OBJ__get_dir");
void YS__MATH__VectorRotY(W1789Vec*, W1789Vec*, f32) asm("YS__MATH__VectorRotY");
void func_0016aef0(W1789Obj*, W1789Vec*) asm("func_0016aef0");
void YS__PLAYER___OVR_exec(W1789Obj*) asm("YS__PLAYER___OVR_exec");
// Temporary player update: turns and moves by its current state (turn left, turn right,
// ...) unless paused.
void YS__TRPLAYER___OVR_exec(W1789Obj* p) asm("YS__TRPLAYER___OVR_exec");
void YS__TRPLAYER___OVR_exec(W1789Obj* p) {
    if (p->flags & 4) return;
    s32 s = p->state;
    if (s != 0) {
        switch (s) {
        case 1: { W1789Vec b; W1789Vec a; YS__OBJ__get_dir(&a, p); YS__MATH__VectorRotY(&b, &a, -1.57079637f); func_0016aef0(p, &b); } break;
        case 2: { W1789Vec b; W1789Vec a; YS__OBJ__get_dir(&a, p); YS__MATH__VectorRotY(&b, &a, 1.57079637f); func_0016aef0(p, &b); } break;
        }
        p->state = 0;
    }
    YS__PLAYER___OVR_exec(p);
}
}  // namespace n001ceef8

