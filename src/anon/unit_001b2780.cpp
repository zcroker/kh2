/*
 * System overview: carpet actions, ride collision, Limit attacks and form change.
 * What it does in the game: controls the magic carpet (movement, jumps, blow-back, landing), lets
 * objects stand on moving collision (OBJOCC ride), runs a battle NPC/enemy class (PIERROT) with
 * its damage and EXP, runs Limit attacks (motion, camera, voice, combo hits, command status), and
 * starts the change-in sequence and form objects for Drive Forms.
 * Main classes/functions: YS::ACTION_CARPET (control/calc_movement/jump), ACTION_CARPETJUMP,
 * ACTION_CARPETBLOW, ACTION_CARPETOBJ; YS::OBJOCC (Init/set_matrix/enable/disable,
 * RIDE::check/get_movement); YS::BTLNPC, YS::PIERROT; YS::LIMIT (Init/Start/ExecTask/setup/
 * motion_start/camera_start/PlayVoice/ComboHit/GetExecCommand); YS::CHANGEIN (Start/Thread/
 * Stop/CanExec); YS::CHANGEFORM (constructor/release/cleanup).
 * Connections: YS::OBJ, YS::LIMIT_TABLE, YS::MUTEX, YS::VM, YS::MISSION_GAUGE, TASK_MANAGER.
 */
// Linked unit 0x001b2780-0x001b65e0 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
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
#include "tiny_auto80_solver_structs.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../yasui/libys/levelup.hpp"
#include "unit_001b2780_obj.h"
#include "../yasui/libys/motion_obj.h"
#include "../yasui/libys/party_obj.h"

// 001b2728, 001b2770: never-written trap pair (hide the party leader and its two members; empty hook).
namespace n001b2728 {
struct Obj1b2728 {
    u8 pad0[32]; u8 v[16];
    u8 pad1[240 - 48]; s32 f240;
    u8 pad2[268 - 244]; u32 f268;
    u8 pad3[2808 - 272]; Obj1b2728* member[2];
};
// Object stop: zeroes its movement vector and f240, and sets flag 0x200 on it and on its two
// member objects.
void func_001b2728(void* self, Obj1b2728* o) asm("func_001b2728");
void func_001b2728(void* self, Obj1b2728* o)
{
    asm volatile("vsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(o->v) : "memory");
    o->f240 = 0;
    o->f268 |= 0x200;
    Obj1b2728** p = o->member;
    for (s32 i = 1; i >= 0; i--) {
        Obj1b2728* m = *p++;
        if (m) m->f268 |= 0x200;
    }
}
void func_001b2770(void) asm("func_001b2770");
void func_001b2770(void) {}
}  // namespace n001b2728

// 001b2780 (was src/anon/batch_w20.cpp)
// shared by the functions below (was copied into each namespace)
struct Q16;
struct QWord;
struct NoTail;
struct Obj1b4;
struct Sub72;
struct Sub168;
struct VecD;
struct W8021Sub;
struct W8021Owner;
struct W8021Obj;
struct W8021T;
struct Q16 { u32 w[4]; } __attribute__((aligned(16)));
struct QWord {
    union { u32 v[4]; f32 f[4]; };
    QWord() {}
    QWord(const QWord& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    QWord& operator=(const QWord& o) { if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); return *this; }
} __attribute__((aligned(16)));
struct NoTail { ~NoTail() {} };
struct Obj1b4 { u8 pad[64]; u32 flags; };
struct Sub72 {
    u8* vt;
    u32 f4;
    s32 f8;
    u32 f12;
    u32 f16;
    u32 f20;
};
struct Sub168 {
    u8* vt;
    u32 f4;
    u32 f8;
    u8 f12[36];
    u32 f48;
};
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));
// 001b60e0 and 001b6298 are constructor twins. The flags store goes through a
// byte offset, so it has no MEM_EXPR and sched2 puts the id store before sd ra.
struct W8021Sub { u8 pad[8]; u32 f8; };
struct W8021Owner { u8 pad[0xc]; W8021Sub* p0c; u8 pad2[0x160 - 0x10]; u32 f160; };
struct W8021Obj { u8 pad[4]; void* back; u8 pad2[0x30 - 8]; void* cb; };
struct W8021T { W8021Owner* owner; s32 id; s32 x; u32 flags; s32 f10; s32 f14; W8021Obj* f18; u8 f1c; };

namespace n001b2780 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
void YS__OBJ__prepare_jump(void*, Q16*) asm("YS__OBJ__prepare_jump");
void func_0016bd60(void*, s32) asm("func_0016bd60");
/*TARGET 001b2780*/
// 0x00190140: definition moved into src/anon/unit_001900d0.cpp

// 00191c50: moved to src/yasui/libys/status.cpp

// 001ac1d0: moved to src/anon/unit_001abb28.cpp

// 001b1ff0: moved to src/anon/unit_001b1d20.cpp

void YS__ACTION_CARPET__jump(void* a0, void* a1, Q16* a2) asm("YS__ACTION_CARPET__jump");
// 0x00190140: definition moved into src/anon/unit_001900d0.cpp

// 00191c50: moved to src/yasui/libys/status.cpp

// 001ac1d0: moved to src/anon/unit_001abb28.cpp

// 001b1ff0: moved to src/anon/unit_001b1d20.cpp

void YS__ACTION_CARPET__jump(void* a0, void* obj, Q16* jumpVec) {
    Q16 t;
    QCOPY(&t, jumpVec);
    YS__OBJ__prepare_jump(obj, &t);
    func_0016bd60(obj, 20);
}
}  // namespace n001b2780

// 001b27c0 (was src/anon/batch_w6.cpp)
namespace n001b27c0 {
// 001a6c60: moved to src/anon/unit_001a6a10.cpp

void YS__OBJ__prepare_jump_height(u32) asm("YS__OBJ__prepare_jump_height");
void func_0016bd60(u32, u32) asm("func_0016bd60");
/*TARGET 001b27c0*/
void YS__ACTION_CARPET__jump_height(u32, u32 a) asm("YS__ACTION_CARPET__jump_height");
void YS__ACTION_CARPET__jump_height(u32, u32 a) {
    YS__OBJ__prepare_jump_height(a);
    func_0016bd60(a, 20);
}
}  // namespace n001b27c0

// 001b27f0 (was src/anon/batch_w46.cpp)
namespace n001b27f0 {
// 16-byte vector whose copy constructor is a 128-bit lq/sq (used for by-value passing).
struct Vc {
    f32 x, y, z, w;
    Vc() {}
    Vc(const Vc& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
} __attribute__((aligned(16)));
// 001b2380: moved to src/anon/unit_001b1d20.cpp

// ---- 001b27f0
Vc YS__ACTION_IDLE__Jump(u8*, u32*, u8) asm("YS__ACTION_IDLE__Jump");
void YS__OBJ__prepare_flyjump(u8*, Vc) asm("YS__OBJ__prepare_flyjump");
void YS__MOTION__start_2(u8*, u32, f32, f32) asm("YS__MOTION__start_2");
// Carpet: starts a party member's jump from the carpet with its jump, fall and land
// motions.
/*TARGET 001b27f0*/
void YS__ACTION_CARPET__party_jump(u32, u8* p, u8 f) asm("YS__ACTION_CARPET__party_jump");
void YS__ACTION_CARPET__party_jump(u32, u8* p, u8 f) {
    u32 x;
    Vc v = YS__ACTION_IDLE__Jump(p, &x, f);
    YS__OBJ__prepare_flyjump(p, v);
    U1B_OBJ(p)->field_514 = 4;
    YS__MOTION__start_2(U1B_OBJ(p)->motion, x, 0.0f, 0.0f);
    U1B_OBJ(p)->jump_fall_motion_u = 4;
    U1B_OBJ(p)->jump_land_motion_u = 5;
}
}  // namespace n001b27f0

// 001b2860 (was src/anon/batch_w320.cpp)
namespace n001b2860 {
struct Cfg { u8 pad[172]; f32 f172; u8 pad176[12]; f32 f188; };
extern Cfg* ys_pref_player asm("ys_pref_player");
static inline f32 Normalize(QWord* v) {
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
                 : "=f"(r) : "r"(v) : "$8", "memory");
    return r;
}
static inline f32 Dot(QWord& a, QWord& b) {
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvmul.xyz $vf1, $vf1, $vf2\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0" : "=f"(r) : "r"(&a), "r"(&b) : "$8", "memory");
    return r;
}
static inline void ScaleIn(QWord* v, f32 s) {
    asm volatile("lqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(v), "f"(s) : "$8", "memory");
}
struct P300 { u8 pad[36]; f32 f36; };
struct Ob {
    u8 p0[16]; QWord q16; QWord q32; u8 p48[240 - 48]; f32 f240; u8 p244[272 - 244]; f32 f272; u8 p276[300 - 276]; P300* p300;
    u8 p304[320 - 304]; u8 sub[32]; u32 f352; u8 p356[2208 - 356]; QWord q2208;
};
struct Ob2 { u8 pad[320]; u8 sub[32]; };
extern Ob2* D_00351068 asm("D_00351068");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
void YS__OBJ__get_dir(QWord*) asm("YS__OBJ__get_dir");
s32 YS__ACTION_CARPET__calc_movement(Ob*) asm("YS__ACTION_CARPET__calc_movement");
void func_0017f540(void*, s32, f32, f32) asm("func_0017f540");
// Control step of the magic carpet ride action: turns toward the stick direction and
// works out the carpet's movement.
/*TARGET 001b2860*/
void YS__ACTION_CARPET__control(void* self, Ob* o) asm("YS__ACTION_CARPET__control");
void YS__ACTION_CARPET__control(void* self, Ob* o)
{
    QWord v;
    s32 id = 0;
    v = o->q2208;
    f32 len = Normalize(&v);
    v.f[3] = len;
    if (8.0f < len) {
        QWord t;
        YS__OBJ__get_dir(&t);
        if (Dot(v, t) < -0.865999996662f) o->f240 = 0;
        ScaleIn(&o->q32, 0.5f);
    }
    v = o->q32;
    v.f[1] = 0.0f;
    Normalize(&v);
    if (o->q16.f[3] > o->f272) {
        if (YS__ACTION_CARPET__calc_movement(o)) {
            id = 2;
            o->q16.f[3] = o->p300->f36;
        } else {
            f32 d = Dot(v, o->q16);
            if (ys_pref_player->f172 < d) o->f240 += dk_vsync_func_frame_time;
            else o->f240 = 0;
        }
    } else {
        o->f240 = 0;
    }
    void* sb = o->sub;
    if (o->f352 & 4) {
        f32 k = 12.0f, z = 0.0f;
        func_0017f540(sb, id, k, z);
        func_0017f540(D_00351068->sub, id, k, z);
    }
}
}  // namespace n001b2860

// 001b2a90 (was gap, never written)
namespace n001b2a90 {
static inline f32 Normalize(QWord* v) {
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
                 : "=f"(r) : "r"(v) : "$8", "memory");
    return r;
}
struct Cfg { u8 pad[180]; f32 f180; f32 f184; };
extern Cfg* ys_pref_player asm("ys_pref_player");
struct P300 { u8 pad[40]; f32 f40; f32 f44; };
struct Ob { u8 p0[32]; QWord q32; u8 p48[300 - 48]; P300* p300; };
s32 YS__ACTION_CARPET__calc_movement(Ob*) asm("_Z32YS__ACTION_CARPET__calc_movementPh");
QWord kn__MotionPrototype0__calcLimitValue(Ob*, f32, f32) asm("_Z36kn__MotionPrototype0__calcLimitValuejjff");
// Speed limit: passes the limits at p300+0x40/+0x44 to calcLimitValue, or the player settings'
// values when YS__ACTION_CARPET__calc_movement returns nonzero.
QWord func_001b2a90(void* self, Ob* o) asm("func_001b2a90");
QWord func_001b2a90(void* self, Ob* o) {
    QWord v;
    f32 a = o->p300->f40;
    f32 b = o->p300->f44;
    v = o->q32;
    v.f[1] = 0.0f;
    Normalize(&v);
    if (YS__ACTION_CARPET__calc_movement(o)) {
        Cfg* c = ys_pref_player;
        a = c->f180;
        b = c->f184;
    }
    return kn__MotionPrototype0__calcLimitValue(o, a, b);
}
}


// 001b2b58 (was src/anon/tiny_auto80_queue.cpp)
namespace n001b2b58 {
/*TARGET 001b2b58*/
// 001b1400: moved to src/yasui/libys/databuff.cpp

// 001b1b58: moved to src/anon/unit_001b14d8.cpp

// 001b1c10: moved to src/anon/unit_001b14d8.cpp

// 001b2028: moved to src/anon/unit_001b1d20.cpp

u32 YS__ACTION_CARPET__calc_movement(u8* a0) asm("_Z32YS__ACTION_CARPET__calc_movementPh");
// 001b1400: moved to src/yasui/libys/databuff.cpp

// 001b1b58: moved to src/anon/unit_001b14d8.cpp

// 001b1c10: moved to src/anon/unit_001b14d8.cpp

// 001b2028: moved to src/anon/unit_001b1d20.cpp

extern u32 D_00352130_b2b58 asm("ys_pref_player");
// Carpet: returns 1 when its speed is at least the threshold.
u32 YS__ACTION_CARPET__calc_movement(u8* obj) {
    f32 f1 = U1B_OBJ(obj)->field_f0;
    YsU1bPrefPlayer* p = (YsU1bPrefPlayer*)D_00352130_b2b58;
    f32 f0 = p->field_b0;
    if (f0 <= f1) {
        return 1;
    }
    return 0;
}
}  // namespace n001b2b58

// 001b2b80 (was src/anon/auto80_199_queue.cpp)
namespace n001b2b80 {
/*TARGET 001b2b80*/
// 0x001b03b0: definition moved into src/anon/unit_001ada38.cpp

// 001b04d8: moved to src/yasui/libys/lookat.cpp

// 001b1da0: moved to src/anon/unit_001b1d20.cpp

u32 YS__ACTION_CARPETJUMP__start(u32 a0, u32 a1) asm("_Z28YS__ACTION_CARPETJUMP__startjj");
// 0x001b03b0: definition moved into src/anon/unit_001ada38.cpp

// 001b04d8: moved to src/yasui/libys/lookat.cpp

// 001b1da0: moved to src/anon/unit_001b1d20.cpp

u32 YS__ACTION_CARPETJUMP__start(u32 actionArg, u32 objArg) {
    u32 action = actionArg;
    u32 obj = objArg;

    if (YS__OBJ__is_jump(objArg) == 0) {  // obj_is_enabled
        YsU1bPos* u1bPos = (YsU1bPos*)YS__OBJ__get_pos(obj);  // obj_get_attach_or_alt
        U1B_OBJ(obj)->jump_start_y = u1bPos->y;
    }

    return YS__ACTION_JUMP__start(action, obj);
}
}  // namespace n001b2b80

// 001b2bd8 (was gap, never written)
namespace n001b2bd8 {
#define QCOPY_G(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
void YS__OBJ__prepare_jump(void*, Q16*) asm("YS__OBJ__prepare_jump");
void func_0016bd60(void*, s32) asm("func_0016bd60");
// Magic carpet jump: makes the object jump with the given speed and sets its jump state.
void func_001b2bd8(void* a0, void* obj, Q16* jumpVec) asm("func_001b2bd8");
void func_001b2bd8(void* a0, void* obj, Q16* jumpVec) {
    Q16 t;
    QCOPY_G(&t, jumpVec);
    YS__OBJ__prepare_jump(obj, &t);
    func_0016bd60(obj, 20);
}
#undef QCOPY_G
}


// 001b2c18 (was src/anon/batch_w7.cpp)
namespace n001b2c18 {
void YS__OBJ__prepare_jump_height(u32) asm("YS__OBJ__prepare_jump_height");
void func_0016bd60(u32, u32) asm("func_0016bd60");
/*TARGET 001b2c18*/
// 0x001ae650: definition moved into src/anon/unit_001ada38.cpp

void YS__ACTION_CARPETJUMP__jump_height(u32 a0, u32 a1) asm("YS__ACTION_CARPETJUMP__jump_height");
// 0x001ae650: definition moved into src/anon/unit_001ada38.cpp

void YS__ACTION_CARPETJUMP__jump_height(u32 a0, u32 obj) {
    YS__OBJ__prepare_jump_height(obj);
    func_0016bd60(obj, 20);
}
}  // namespace n001b2c18

// 001b2c48 (was src/anon/batch_w1786.cpp)
namespace n001b2c48 {
struct W1786V4 { f32 x, y, z, w;
  W1786V4& operator=(const W1786V4& o) { if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); return *this; }
} __attribute__((aligned(16)));
struct W1786VC { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(void*); };
// 0x00190a80: definition moved into src/anon/unit_001900d0.cpp

W1786V4 action_jump_calc_movement_limit(f32, f32) asm("action_jump_calc_movement_limit");
s32 YS__ACTION_CARPETJUMP__CheckLand(void*, W1786V4*) asm("YS__ACTION_CARPETJUMP__CheckLand");
// Carpet blow back action: moves with a damped jump and checks for landing.
/*TARGET 001b2c48*/
W1786V4 YS__ACTION_CARPETBLOW__calc_movement(W1786VC* c, void* x) asm("YS__ACTION_CARPETBLOW__calc_movement");
W1786V4 YS__ACTION_CARPETBLOW__calc_movement(W1786VC* c, void* x) {
    W1786V4 d;
    W1786V4 r;
    r = action_jump_calc_movement_limit(0.9f, 0.95f);
    if (r.y > 0.0f && YS__ACTION_CARPETJUMP__CheckLand(x, &r)) c->f5(x);
    return r;
}
}  // namespace n001b2c48

// 001b2cf8 (was src/anon/tiny_wrappers_more.cpp)
namespace n001b2cf8 {
u32 YS__ACTION_JUMP___land(u32, u32, u32, u32) asm("_Z22YS__ACTION_JUMP___landjjjj");
/*TARGET 001b2cf8*/
// 001b2708: moved to src/anon/unit_001b1d20.cpp

u32 YS__ACTION_CARPETJUMP__land(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z27YS__ACTION_CARPETJUMP__landjjjj");
// 001b2708: moved to src/anon/unit_001b1d20.cpp

u32 YS__ACTION_CARPETJUMP__land(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS__ACTION_JUMP___land(a0, a1, 0x0000000au, a3);
}
}  // namespace n001b2cf8

// 001b2d10 (was src/anon/batch_wcx.cpp)
namespace n001b2d10 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
// 0x001ae8d8: definition moved into src/anon/unit_001ada38.cpp

V4* YS__OBJ__get_pos(u8*) asm("YS__OBJ__get_pos");
// obj_get_attach_or_alt
f32 YS__OBJ__get_shadow_height(u8*) asm("YS__OBJ__get_shadow_height");
// Carpet jump landing check: returns 1 when the next height would reach 100 below the shadow
// height (step q[1] set to 0) or the jump start height (step clamped to it); else 0.
/*TARGET 001b2d10*/
s32 YS__ACTION_CARPETJUMP__CheckLand(u8* p, f32* q) asm("YS__ACTION_CARPETJUMP__CheckLand");
s32 YS__ACTION_CARPETJUMP__CheckLand(u8* p, f32* q)
{
    V4 t;
    V4* src = YS__OBJ__get_pos(p);  // obj_get_attach_or_alt
    // 128-bit copy (lq/sq)
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(&t), "r"(src) : "$8", "memory");
    f32 s = t.y + q[1];
    if (YS__OBJ__get_shadow_height(p) - 100.0f <= s) { q[1] = 0; return 1; }
    if (U1B_OBJ(p)->jump_start_y <= s) { q[1] = U1B_OBJ(p)->jump_start_y - t.y; return 1; }
    return 0;
}
}  // namespace n001b2d10

// 001b2db0 (was gap, never written)
namespace n001b2db0 {
void func_001b2db0(u32, u8* p) asm("func_001b2db0");
void func_001b2db0(u32, u8* p) { U1B_OBJ(p)->field_f0 = 0; }
}


// 001b2db8 (was src/anon/batch_w271.cpp)
namespace n001b2db8 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct V4_w271 {
    f32 x, y, z, w;
    V4_w271() {}
    V4_w271(const V4_w271& o) { QCOPY(this, &o); }
} __attribute__((aligned(16)));
struct VT_w271 { void* f[32]; };
struct Obj_w271 { VT_w271* vt; };
extern u32 ys_player asm("ys_player");
u32 YS__OBJ__is_exist(u32) asm("YS__OBJ__is_exist");
u32 YS__OBJ__is_jump(u32) asm("YS__OBJ__is_jump");
// obj_is_enabled
u32 func_0019c5d0(Obj_w271*) asm("func_0019c5d0");
f32 YS__OBJ__get_shadow_height(u32) asm("YS__OBJ__get_shadow_height");
u32 c5d0f(Obj_w271*, f32) asm("func_0019c5d0");
V4_w271* YS__OBJ__get_pos(u32) asm("YS__OBJ__get_pos");
// obj_get_attach_or_alt
f32 func_0016afe0(u32) asm("func_0016afe0");
void func_0016aeb8(Obj_w271*, f32) asm("func_0016aeb8");
void func_0016ace0(Obj_w271*, V4_w271*) asm("func_0016ace0");
void func_0016ad68(Obj_w271*, u32) asm("func_0016ad68");
void YS__OBJ__start_pax(Obj_w271*, s32, s32, s32, s32) asm("YS__OBJ__start_pax");
// Magic carpet object control: when the player is in the air it follows the player's
// position (never going below its own height) and turns with him; on the ground it
// follows him and may start a particle effect. Clears its movement each frame.
/*TARGET 001b2db8*/
void YS__ACTION_CARPETOBJ__control(u32 self, Obj_w271* o) asm("YS__ACTION_CARPETOBJ__control");
void YS__ACTION_CARPETOBJ__control(u32 self, Obj_w271* o) {
    u32 w = ys_player;
    if (YS__OBJ__is_exist(w)) {
        if (YS__OBJ__is_jump(w)) {  // obj_is_enabled
            if (!c5d0f(o, 0.0f)) {
                f32 a = YS__OBJ__get_shadow_height(w);
                if (a < YS__OBJ__get_pos((u32)o)->y) ((void (*)(Obj_w271*))o->vt->f[17])(o);  // obj_get_attach_or_alt
            }
            func_0016aeb8(o, func_0016afe0(w));
            V4_w271 t(*YS__OBJ__get_pos(w));  // obj_get_attach_or_alt
            t.y = (YS__OBJ__get_pos((u32)o)->y < t.y) ? t.y : YS__OBJ__get_pos((u32)o)->y;
            func_0016ace0(o, &t);
        } else {
            func_0016ad68(o, w);
            if (func_0019c5d0(o)) {
                YS__OBJ__start_pax(o, 1, 1, 0, 0);
                ((void (*)(Obj_w271*))o->vt->f[18])(o);
            }
        }
    }
    asm volatile("vsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"((u8*)o + 16) : "memory");
}
}  // namespace n001b2db8

// 001b2f10 (was src/anon/batch_w12.cpp)
namespace n001b2f10 {
void* func_001050c8(void) asm("func_001050c8");
void dk__ObjOcc__init(void*) asm("dk__ObjOcc__init");
extern s32 ys_objocc_next_id asm("ys_objocc_next_id");
/*TARGET 001b2f10*/
// 0x001b0148: definition moved into src/anon/unit_001ada38.cpp

// 001b1328: moved to src/yasui/libys/lookat.cpp

void YS__OBJOCC__Init(void) asm("YS__OBJOCC__Init");
// 0x001b0148: definition moved into src/anon/unit_001ada38.cpp

// 001b1328: moved to src/yasui/libys/lookat.cpp

void YS__OBJOCC__Init(void) {
    ys_objocc_next_id = 1;
    dk__ObjOcc__init(func_001050c8());
}
}  // namespace n001b2f10

// 001b2f38 (was src/anon/batch_w1806_nsa.cpp)
namespace n001b2f38 {
struct W1806Ent { s32 a; s32 off; };
struct W1806Hdr { s32 x; s32 n; W1806Ent e[1]; };
struct W1806Item { u8 pad[128]; s32 h; u8 pad2[12]; };
struct W1806Set { W1806Hdr* h; W1806Item* e; s32 p8; s32 id; };
void* func_001050d8(s32) asm("func_001050d8");
void dk__ObjOcc__disableWall(s32) asm("dk__ObjOcc__disableWall");
s32 dk__ObjOcc__create(void*, s32) asm("dk__ObjOcc__create");
extern s32 ys_objocc_next_id asm("ys_objocc_next_id");
// Object occlusion set: creates an occlusion collision for each entry of the data,
// turning walls off unless flagged.
/*TARGET 001b2f38*/
void YS__OBJOCC__init(W1806Set* o, W1806Hdr* h, u8 flag) asm("YS__OBJOCC__init");
void YS__OBJOCC__init(W1806Set* o, W1806Hdr* h, u8 flag) {
    s32 i;
    o->h = h;
    o->e = (W1806Item*)func_001050d8(h->n * 144);
    for (i = 0; i < o->h->n; i++) {
        o->e[i].h = dk__ObjOcc__create((u8*)o->h + o->h->e[i].off, ys_objocc_next_id);
        if (!flag) dk__ObjOcc__disableWall(o->e[i].h);
    }
    o->id = ys_objocc_next_id++;
}
}  // namespace n001b2f38

// 001b3018 (was src/anon/batch_w65.cpp)
namespace n001b3018 {
void func_00105110(void*) asm("func_00105110");
// 001a3a88: moved to src/yasui/libys/effect.cpp

void dk__ObjOcc__destroy(u32) asm("dk__ObjOcc__destroy");
// Frees all occlusion objects of an object.
/*TARGET 001b3018*/
void YS__OBJOCC__dtor(u32* p) asm("YS__OBJOCC__dtor");
void YS__OBJOCC__dtor(u32* p) {
    if (p[0]) {
        s32 i;
        for (i = 0; i < ((YsOccHdr*)p[0])->count; i++) dk__ObjOcc__destroy(((YsOccEntry*)p[1])[i].occ);
        func_00105110((void*)p[1]);
        p[0] = 0;
    }
}
}  // namespace n001b3018

// 001b3098 (was src/anon/batch_w50.cpp)
namespace n001b3098 {
struct Arr144 { u8* hdr; u8* arr; };
void dk__ObjOcc__destroy(u32) asm("dk__ObjOcc__destroy");
void func_00105110(void*) asm("func_00105110");
// Destroys every occlusion object in the list and frees the list.
/*TARGET 001b3098*/
void occ_list_destroy(Arr144* s) asm("occ_list_destroy");
void occ_list_destroy(Arr144* s) {
    if (!s->hdr) return;
    for (s32 i = 0; i < ((YsOccHdr*)s->hdr)->count; i++) dk__ObjOcc__destroy(((YsOccEntry*)s->arr)[i].occ);
    func_00105110(s->arr);
    s->hdr = 0;
}
}  // namespace n001b3098

// 001b3118 (was src/anon/batch_w82.cpp)
namespace n001b3118 {
struct Mat82 { f32 m[16]; } __attribute__((aligned(16)));
struct Lst001b { u8 pad[4]; s32 count; struct { u32 item; u32 x; } e[1]; };
struct Bones001b { Lst001b* t; u8* arr; s32 idx; };
// 64-byte quadword copy (four lq then four sq).
static inline void Copy64_82(void* d, const void* s)
{
    asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
        : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory");
}
void YS__OBJ__get_bone_matrix(u32, u32, u8*) asm("YS__OBJ__get_bone_matrix");
void dk__ObjOcc__setMatrix(u32, Mat82*) asm("dk__ObjOcc__setMatrix");
/*TARGET 001b3118*/
// Updates each bone matrix into the current double-buffer half, then flips halves.
void YS__OBJOCC__set_matrix(Bones001b* b, u32 a1) asm("YS__OBJOCC__set_matrix");
// Updates each bone matrix into the current double-buffer half, then flips halves.
void YS__OBJOCC__set_matrix(Bones001b* b, u32 obj)
{
    s32 i;
    if (!b->t) return;
    for (i = 0; i < b->t->count; i++) {
        Mat82 m;
        YS__OBJ__get_bone_matrix(obj, b->t->e[i].item, b->arr + i * 144 + b->idx * 64);
        Copy64_82(&m, b->arr + i * 144 + b->idx * 64);
        dk__ObjOcc__setMatrix(((YsOccEntry*)b->arr)[i].occ, &m);
    }
    b->idx ^= 1;
}
}  // namespace n001b3118

// 001b3208 (was src/anon/batch_wcx2.cpp)
namespace YS { // method 001b3208
struct HeapE;
void* operator new[](unsigned int, HeapE*) asm("func_001063f0");
struct OEnt_001b3208 { s32 id; u32 y; };
struct OTab_001b3208 { u32 x; s32 n; OEnt_001b3208 e[1]; };
union OFl_001b3208 { u32 f; OTab_001b3208* t; };
struct OObj_001b3208 { u8 pad[128]; OFl_001b3208* p; u8 pad2[12]; };
struct OBJOCC { OTab_001b3208* tab; OObj_001b3208* objs; void disable(int); };
// Turns off the object occlusion entry with the given id.
/*TARGET 001b3208*/
void OBJOCC::disable(int id) {
    for (s32 i = 0; i < tab->n; i++) {
        if (tab->e[i].id == id) objs[i].p[2].f |= 2;
    }
}
}  // YS

// 001b3270 (was src/anon/batch_w57.cpp)
namespace n001b3270 {
extern void (**crt_dtors_ptr)() asm("crt_dtors_ptr");
// 0x001aaf98: definition moved into src/anon/unit_001aaea8.cpp

// OBJOCC::disable_all(): flag every occupant entry as disabled.
struct OccHdr { s32 f0; s32 count; };
struct OccObj { u32 a, b, flags; };
struct OccEnt { u8 p[128]; OccObj* obj; u8 q[12]; };
struct OccSelf { union { OccHdr* h; u32 uh; }; union { OccEnt* arr; u32 uarr; }; };
void OccDisableAll(OccSelf* t) asm("_ZN2YS6OBJOCC11disable_allEv");
// Turns off every occlusion object of the area.
/*TARGET 001b3270*/
void OccDisableAll(OccSelf* t) asm("_ZN2YS6OBJOCC11disable_allEv");
void OccDisableAll(OccSelf* t) {
    if (t->uh) {
        for (s32 i = 0; i < ((OccHdr*)t->uh)->count; i++) {
            ((OccEnt*)t->uarr)[i].obj->flags |= 2;
        }
    }
}
}  // namespace n001b3270

// 001b32c8 (was gap, never written): YS::OBJOCC::enable(int)
namespace n001b32c8 {
struct OEnt { s32 id; u32 y; };
struct OTab { u32 x; s32 n; OEnt e[1]; };
union OFl { u32 f; OTab* t; };
struct OObj { u8 pad[128]; OFl* p; u8 pad2[12]; };
struct OCC { OTab* tab; OObj* objs; };
// Turns on the object occlusion entry with the given id.
void func_001b32c8(OCC* o, int id) asm("func_001b32c8");
void func_001b32c8(OCC* o, int id) {
    for (s32 i = 0; i < o->tab->n; i++) {
        if (o->tab->e[i].id == id) o->objs[i].p[2].f &= ~2;
    }
}
}


// 001b3330 (was src/anon/batch_w56.cpp)
namespace n001b3330 {
struct OccS;
struct OccH;
union OccF { u32 v; s32 i; OccS* s; OccH* h; };
struct OccE { u8 pad[8]; OccF fl; };
struct OccS { u8 pad[128]; OccE* e; u8 pad2[12]; };
struct OccH { u32 x; s32 n; };
struct OccSet { OccH* h; OccS* s; };
void occ_enable_all(OccSet* self) asm("_ZN2YS6OBJOCC10enable_allEv");
// Turns on all object occlusion entries.
/*TARGET 001b3330*/
void occ_enable_all(OccSet* self) asm("_ZN2YS6OBJOCC10enable_allEv");
void occ_enable_all(OccSet* self)
{
    if (!self->h) return;
    for (s32 i = 0; i < self->h->n; i++) self->s[i].e->fl.v &= ~2;
}
}  // namespace n001b3330

// 001b3388 (was src/anon/batch_w1778_nsa.cpp)
namespace n001b3388 {
struct W1778Item { u8 pad[0x80]; s32 key; u8 pad2[0x90 - 0x84]; };
struct W1778Tbl { u32 a; s32 n; };
struct W1778Grp { u8 pad[0x800]; W1778Tbl* t; W1778Item* items; };
struct W1778Res { W1778Grp* g; W1778Item* it; };
W1778Grp* YS__OBJ__Each(W1778Grp*) asm("YS__OBJ__Each");
// Finds the object group and item that holds ride key `key`; result is cleared if not
// found.
/*TARGET 001b3388*/
void YS__OBJOCC__RIDE__check(W1778Res* r, s32 key) asm("YS__OBJOCC__RIDE__check");
void YS__OBJOCC__RIDE__check(W1778Res* r, s32 key) {
    W1778Grp* g = 0;
    while ((g = YS__OBJ__Each(g)) != 0) {
        if (g->t == 0) continue;
        for (s32 i = 0; i < g->t->n; i++) {
            if (g->items[i].key == key) {
                r->g = g;
                r->it = &g->items[i];
                return;
            }
        }
    }
    r->g = 0;
}
}  // namespace n001b3388

// 001b3428 (was src/anon/batch_w1651_nsa.cpp)
namespace n001b3428 {
inline void* operator new(unsigned int, void* p) { return p; }
struct W1651Vec {
    f32 x, y, z, w;
    W1651Vec() {}
    W1651Vec(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }
    W1651Vec& operator=(const W1651Vec& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    W1651Vec operator-(const W1651Vec& o) const {
        W1651Vec r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "r"(&o) : "memory");
        return r;
    }
} __attribute__((aligned(16)));
struct W1651Mtx {
    W1651Vec r[4];
    W1651Mtx() {}
    W1651Mtx& operator=(const W1651Mtx& o) {
        if (this != &o)
            asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                         "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                         : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
        return *this;
    }
    void inverse(const W1651Mtx& src) {
        *this = src;
        asm volatile(
            "lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 16(%0)\n\tlqc2 $vf3, 32(%0)\n\tlqc2 $vf4, 48(%0)\n\t"
            "vopmula.xyz ACC, $vf2, $vf3\n\tvopmsub.xyz $vf5, $vf3, $vf2\n\t"
            "vopmula.xyz ACC, $vf3, $vf1\n\tvopmsub.xyz $vf6, $vf1, $vf3\n\t"
            "vopmula.xyz ACC, $vf1, $vf2\n\tvopmsub.xyz $vf7, $vf2, $vf1\n\t"
            "vmul.xyz $vf8, $vf1, $vf5\n\tvmul.xyz $vf1, $vf4, $vf5\n\tvmul.xyz $vf2, $vf4, $vf6\n\tvmul.xyz $vf3, $vf4, $vf7\n\t"
            "vaddy.x $vf8, $vf8, $vf8y\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddx.y $vf2, $vf2, $vf2x\n\tvaddx.z $vf3, $vf3, $vf3x\n\t"
            "vaddz.x $vf8, $vf8, $vf8z\n\tvaddz.x $vf4, $vf1, $vf1z\n\tvaddz.y $vf4, $vf2, $vf2z\n\tvaddy.z $vf4, $vf3, $vf3y\n\t"
            "vdiv Q, $vf0w, $vf8x\n\t"
            "qmfc2 $8, $vf5\n\tqmfc2 $9, $vf6\n\tqmfc2 $10, $vf7\n\tqmfc2 $11, $vf0\n\t"
            "pextlw $12, $9, $8\n\tpextuw $13, $9, $8\n\tpextlw $14, $11, $10\n\tpextuw $15, $11, $10\n\t"
            "pcpyld $8, $14, $12\n\tpcpyud $9, $12, $14\n\tpcpyld $10, $15, $13\n\t"
            "qmtc2 $8, $vf1\n\tqmtc2 $9, $vf2\n\tqmtc2 $10, $vf3\n\t"
            "vsub.xyz $vf4, $vf0, $vf4\n\tvwaitq\n\t"
            "vmulq.xyzw $vf1, $vf1, Q\n\tvmulq.xyzw $vf2, $vf2, Q\n\tvmulq.xyzw $vf3, $vf3, Q\n\tvmulq.xyz $vf4, $vf4, Q\n\t"
            "sqc2 $vf1, 0(%0)\n\tsqc2 $vf2, 16(%0)\n\tsqc2 $vf3, 32(%0)\n\tsqc2 $vf4, 48(%0)"
            : : "r"(this) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
    }
    W1651Vec operator*(const W1651Vec& v) const {
        W1651Vec o;
        asm volatile("lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)" : : "r"(&o), "r"(this), "r"(&v) : "memory");
        return o;
    }
} __attribute__((aligned(16)));
// Double-buffered transform entry (144 bytes); the owner picks the current buffer.
struct W1651Entry { W1651Mtx m[2]; s32 pad80[4]; };
struct W1651Owner { u8 pad[0x808]; s32 cur; };
struct W1651Ref { W1651Owner* owner; W1651Entry* entry; };
struct W1651Actor;
extern s8 ys_objocc_ride_movement_guard asm("ys_objocc_ride_movement_guard");
extern W1651Vec ys_objocc_ride_movement_dir asm("ys_objocc_ride_movement_dir");
void func_001b3740(void) asm("func_001b3740");
void func_002fd188(void (*)(void)) asm("func_002fd188");
W1651Vec* YS__OBJ__get_pos(W1651Actor*) asm("YS__OBJ__get_pos");
f32 func_002f8ad0(f32, f32) asm("func_002f8ad0");
void YS__OBJ__add_rot(W1651Actor*, f32) asm("YS__OBJ__add_rot");
// Returns how much a rider object moves with the object it stands on (ride movement):
// the change in the ride's matrix since last frame.
/*TARGET 001b3428*/
W1651Vec YS__OBJOCC__RIDE__get_movement(W1651Ref* ref, W1651Actor* act) asm("YS__OBJOCC__RIDE__get_movement");
W1651Vec YS__OBJOCC__RIDE__get_movement(W1651Ref* ref, W1651Actor* act)
{
    if (!ys_objocc_ride_movement_guard) {
        new (&ys_objocc_ride_movement_dir) W1651Vec(0.0f, 0.0f, 1.0f, 0.0f);
        ys_objocc_ride_movement_guard = 1;
        func_002fd188(func_001b3740);
    }
    W1651Vec pos;
    W1651Vec dir;
    W1651Mtx m;
    W1651Vec* pd = &dir;
    W1651Mtx* pm = &m;
    pos = *YS__OBJ__get_pos(act);
    pos.w = 1.0f;
    pm->inverse(ref->entry->m[ref->owner->cur]);
    W1651Vec ret;
    ret = m * pos;
    ret.w = 1.0f;
    *pd = m * ys_objocc_ride_movement_dir;
    m = ref->entry->m[ref->owner->cur ^ 1];
    ret = m * ret - pos;
    *pd = m * *pd;
    YS__OBJ__add_rot(act, func_002f8ad0(pd->x, pd->z));
    return ret;
}
}  // namespace n001b3428

// .rodata objects between the literal pools (retail 0x36d9f4-0x36da17)
extern "C" const u32 D_0036d9f4 = 0;
extern "C" const u8 D_0036d9f8[32] __attribute__((aligned(4))) = { 0x00, 0x01, 0x00, 0x02, 0x03, 0x04, 0x05, 0x00, 0x00, 0x00, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00, 0x00, 0x0d, 0x00, 0x00, 0x00, 0x00 };

// 001b3740 (was gap, never written)
namespace n001b3740 {
void func_001b3740() asm("func_001b3740");
void func_001b3740() {}
}


// 001b3748 (was src/anon/batch_w1623_g.cpp)
namespace n001b3748 {
struct W1623Vec {
    f32 x, y, z, w;
    W1623Vec() {}
    W1623Vec(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }
    W1623Vec& operator=(const W1623Vec& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    f32 normalize() {
        f32 r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
                     : "=f"(r) : "r"(this) : "$8", "memory");
        return r;
    }
    W1623Vec operator-(const W1623Vec& o) const {
        W1623Vec r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(this), "r"(&o) : "memory");
        return r;
    }
} __attribute__((aligned(16)));
struct W1623Obj { u8 pad[1360]; W1623Vec dir; };
extern u8 D_0036d9f8[] asm("D_0036d9f8");
s32 map_is_pax_exist(void) asm("_ZN2dk3Map10isPaxExistEv");
void* map_get_pax(void) asm("_ZN2dk3Map6getPaxEv");
s32 obj_get_ground(W1623Obj*) asm("_ZN2YS3OBJ10get_groundEv");
s32 pax_search_id(void*, u64) asm("_ZN3ryj3PAX9search_idEy");
W1623Vec* effect_pos(void*) asm("_ZN3ryj6EFFECT3posEv");
W1623Vec* effect_angle(void*) asm("_ZN3ryj6EFFECT5angleEv");
void* ryj__PAX__start(void*, s32, s32, s32, s32, s32) asm("ryj__PAX__start");
W1623Vec YS__OBJ__get_bone_pos(f32, W1623Obj*, u32) asm("YS__OBJ__get_bone_pos");
W1623Vec* YS__OBJ__get_pos(W1623Obj*) asm("YS__OBJ__get_pos");
s32 YS__BG__GetFootPrintPos(W1623Vec*, W1623Vec*, s32) asm("YS__BG__GetFootPrintPos");
W1623Vec YS__MATH__VectorToAngle(const W1623Vec&) asm("YS__MATH__VectorToAngle");
/*TARGET 001b3748*/
// Spawns the effect for a map trigger of the given type: even types aim from the 0x8028 point
// towards 0x802c, odd types from 0x8029 towards 0x802d; any other type uses the object itself.
void YS__OBJ__footprint(W1623Obj* obj, u32 type) asm("YS__OBJ__footprint");
// Spawns the effect for a map trigger of the given type: even types aim from the 0x8028 point
// towards 0x802c, odd types from 0x8029 towards 0x802d; any other type uses the object itself.
void YS__OBJ__footprint(W1623Obj* obj, u32 type)
{
    W1623Vec pos;
    W1623Vec tgt;
    W1623Vec dir;
    W1623Vec hit;
    s32 ok = 1;
    W1623Vec* pdir = &dir;
    W1623Vec* phit = &hit;
    if (!map_is_pax_exist()) return;
    u8 g = D_0036d9f8[obj_get_ground(obj)];
    if (!g) return;
    u64 mask = (u64)1 << g | (u64)1 << (type + 32);
    s32 k = pax_search_id(map_get_pax(), mask);
    if (k < 0) return;
    switch (type) {
    case 0: case 2: case 4: case 6: case 8: case 10: case 12: case 14: case 16: case 18:
        pos = YS__OBJ__get_bone_pos(1.0f, obj, 0x8028);
        pos.y = YS__OBJ__get_pos(obj)->y;
        tgt = YS__OBJ__get_bone_pos(1.0f, obj, 0x802c);
        *pdir = tgt - pos;
        dir.y = 0.0f;
        pdir->normalize();
        ok = YS__BG__GetFootPrintPos(&pos, phit, 0);
        break;
    case 1: case 3: case 5: case 7: case 9: case 11: case 13: case 15: case 17: case 19:
        pos = YS__OBJ__get_bone_pos(1.0f, obj, 0x8029);
        pos.y = YS__OBJ__get_pos(obj)->y;
        tgt = YS__OBJ__get_bone_pos(1.0f, obj, 0x802d);
        *pdir = tgt - pos;
        dir.y = 0.0f;
        pdir->normalize();
        ok = YS__BG__GetFootPrintPos(&pos, phit, 0);
        break;
    default:
        *phit = *YS__OBJ__get_pos(obj);
        *pdir = obj->dir;
        break;
    }
    if (!ok) return;
    void* e = ryj__PAX__start(map_get_pax(), k, 1, 2, 10001, 0);
    *effect_pos(e) = *phit;
    *effect_angle(e) = YS__MATH__VectorToAngle(*pdir);
}
}  // namespace n001b3748

// 4-char ids (retail 0x36da6c-0x36da87)
extern "C" const u32 D_0036da6c = 0;
extern "C" const char str_tag_dead[8] __attribute__((aligned(4))) = "dead";
extern "C" const char str_tag_comb[8] __attribute__((aligned(4))) = "comb";
extern "C" const char str_tag_gage[8] __attribute__((aligned(4))) = "gage";

// 001b3a10 (was gap, never written) (C2 copy of 0x1b3a90)
namespace n001b3a10 {
u32 func_0016a070(void*) asm("func_0016a070");
void func_001b3b70(void*, u32, u32, u32) asm("_Z13func_001b3b70jjjjjjjj");
extern u8 ys_btlnpc_vtable[] asm("ys_btlnpc_vtable");
extern void* D_00351068 asm("D_00351068");
// Battle NPC constructor: builds the object, marks it as an NPC and sets its vtable.
void func_001b3a10(u8* p, u32 a1, u32 a2) asm("func_001b3a10");
void func_001b3a10(u8* p, u32 a1, u32 a2) {
    func_001b3b70(p, a1, 2, a2);
    U1B_OBJ(p)->flags_588 |= 0x10000;
    *(void**)p = ys_btlnpc_vtable;
    U1B_OBJ(p)->flags_600 &= ~0x78;
    U1B_OBJ(p)->field_3b0_u = 1;
    if (func_0016a070(p) == 5008) D_00351068 = p;
}
}


// 001b3a90 (was src/anon/batch_w51.cpp)
namespace n001b3a90 {
u32 func_0016a070(void*) asm("func_0016a070");
// 001a5e38: moved to src/yasui/libys/magic.cpp

void func_001b3b70(void*, u32, u32, u32) asm("func_001b3b70");
extern u8 ys_btlnpc_vtable[] asm("ys_btlnpc_vtable");
extern void* D_00351068 asm("D_00351068");
// Battle NPC constructor: builds the object, marks it as an NPC and sets its vtable.
/*TARGET 001b3a90*/
void YS__BTLNPC__BTLNPC(u8* p, u32 a1, u32 a2) asm("YS__BTLNPC__BTLNPC");
void YS__BTLNPC__BTLNPC(u8* p, u32 a1, u32 a2) {
    func_001b3b70(p, a1, 2, a2);
    U1B_OBJ(p)->flags_588 |= 0x10000;
    *(void**)p = ys_btlnpc_vtable;
    U1B_OBJ(p)->flags_600 &= ~0x78;
    U1B_OBJ(p)->field_3b0_u = 1;
    if (func_0016a070(p) == 5008) D_00351068 = p;
}
}  // namespace n001b3a90

// 001b3b10 (was src/anon/auto80_199_queue.cpp)
namespace n001b3b10 {
// Object setup: searches its kind-3 target, runs the standard object setup and, for entry 5008
// only, sets state 19.
/*TARGET 001b3b10*/
u32 func_001b3b10(u32 objArg) asm("_Z13func_001b3b10j");
u32 func_001b3b10(u32 objArg) {
    u32 obj = objArg;
    YS__TARGET__search_by_kind((u32)U1B_OBJ(objArg)->target, 3, obj);
    YS__STDOBJ___OVR_initialize(obj);
    u32 entryId = func_0016a070(obj);

    u32 a1 = 19;
    if (entryId != 5008) {
        return;
    }
    return func_0016bd60(obj, a1);
}
}  // namespace n001b3b10

// 001b3b70 (was src/anon/tiny_auto80_solver.cpp)
namespace n001b3b70 {
u32 YS__BTLOBJ__ctor_base(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z21YS__BTLOBJ__ctor_basejjjjjjjj");
u32 func_001b3b70(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_001b3b70jjjjjjjj");
extern u8 ys_pierrot_vtable asm("ys_pierrot_vtable");
// Battle object base constructor: battle object setup, then the ys_pierrot_vtable vtable, flag 2
// and no attacker.
/*TARGET 001b3b70*/
u32 func_001b3b70(u32 objArg, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_001b3b70jjjjjjjj");
u32 func_001b3b70(u32 objArg, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 obj = objArg;
    u32 result = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__BTLOBJ__ctor_base)(objArg, a1, a2, a3, a4, a5, a6, a7);
    u32 mask = U1B_OBJ(obj)->flags_58c;
    u32 vtbl = (u32)&ys_pierrot_vtable;
    U1B_OBJ(obj)->attacker = 0;
    mask |= 2;
    U1B_OBJ(obj)->vt = vtbl;
    U1B_OBJ(obj)->field_aec = 0;
    U1B_OBJ(obj)->flags_58c = mask;
    return result;
}
}  // namespace n001b3b70

// 001b3bb8 (was src/anon/auto200_999.cpp)
namespace n001b3bb8 {
// store_global_35ed04
u32 YS__BTLOBJ__ctor_base(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z21YS__BTLOBJ__ctor_basejjjjjjjj");
extern u8 ys_pierrot_vtable asm("ys_pierrot_vtable");
/*TARGET 001b3bb8*/
// 0x001a98e8: definition moved into src/anon/unit_001a9130.cpp

// 001d3328: moved to src/anon/unit_001d30b0.cpp

u32 YS__PIERROT__PIERROT(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                  u32 a7) asm("_Z20YS__PIERROT__PIERROTjjjjjjjj");
// 0x001a98e8: definition moved into src/anon/unit_001a9130.cpp

// 001d3328: moved to src/anon/unit_001d30b0.cpp

u32 YS__PIERROT__PIERROT(u32 objArg, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                  u32 a7) {
    u32 obj = objArg;
    u32 result = ((u32 (*)(u32, u32, u32, u32, u32, u32, u32, u32))YS__BTLOBJ__ctor_base)(
        objArg, a1, a2, a3, a4, a5, a6, a7);
    u32 mask = U1B_OBJ(obj)->flags_58c;
    u32 vtbl = (u32)&ys_pierrot_vtable;
    U1B_OBJ(obj)->attacker = 0;
    mask |= 2;
    U1B_OBJ(obj)->vt = vtbl;
    U1B_OBJ(obj)->field_aec = 0;
    U1B_OBJ(obj)->flags_58c = mask;
    return result;
}
}  // namespace n001b3bb8

// 001b3c00 (was src/anon/auto80_199_queue.cpp)
namespace n001b3c00 {
// Gives the object its own copy of enemy stat sheet `enemyId`, freeing the old one.
/*TARGET 001b3c00*/
void func_001b3c00(u32 ownerArg, u32 enemyIdArg) asm("_Z13func_001b3c00jj");
void func_001b3c00(u32 ownerArg, u32 enemyIdArg) {
    u32 owner = ownerArg;
    u32 enemyId = enemyIdArg;

    u32 sheet_p = (u32)U1B_OBJ(ownerArg)->sheet_p;
    if (sheet_p != 0) {
        YS__SHEET__Free(sheet_p);
    }

    u32 sheet = YS__SHEET__AllocEnemy(enemyId);
    U1B_OBJ(owner)->sheet_p = (u8*)sheet;
    if (sheet != 0) {
        ((YsSheet*)sheet)->owner = owner;
    }
}
}  // namespace n001b3c00

// 001b3c58 (was src/anon/auto80_199_queue.cpp)
namespace n001b3c58 {
// Gives the Pierrot object its own copy of enemy stat sheet `enemyId`, freeing the old
// one.
/*TARGET 001b3c58*/
void YS__PIERROT__dup_sheet(u32 ownerArg, u32 enemyIdArg) asm("_Z22YS__PIERROT__dup_sheetjj");
void YS__PIERROT__dup_sheet(u32 ownerArg, u32 enemyIdArg) {
    u32 owner = ownerArg;
    u32 enemyId = enemyIdArg;

    u32 sheet_p = (u32)U1B_OBJ(ownerArg)->sheet_p;
    if (sheet_p != 0) {
        YS__SHEET__Free(sheet_p);
    }

    u32 sheet = enemy_sheet_find_or_alloc(enemyId);
    U1B_OBJ(owner)->sheet_p = (u8*)sheet;
    if (sheet != 0) {
        ((YsSheet*)sheet)->owner = owner;
    }
}
}  // namespace n001b3c58

// 001b3cb0 (was src/anon/tiny_auto80_queue.cpp)
namespace n001b3cb0 {
// 0x0018ffb8: definition moved into src/anon/unit_0018f140.cpp

extern "C" u32 YS__OBJ__is_exist(...) asm("YS__OBJ__is_exist");
// Records who attacked this object and, when the attacker is of a given kind, also keeps
// it as the object to react to.
/*TARGET 001b3cb0*/
void YS__PIERROT__set_attacker(u8* selfArg, u32 attackerArg) asm("_Z25YS__PIERROT__set_attackerPhj");
void YS__PIERROT__set_attacker(u8* selfArg, u32 attackerArg) {
    u8* self = selfArg;
    u32 attacker = attackerArg;
    U1B_OBJ(self)->attacker = attacker;
    if (YS__OBJ__is_exist(attacker) != 0) {
        if (U1B_OBJ(attacker)->field_3b0_u == 1) {
            U1B_OBJ(self)->field_aec = attacker;
        }
    }
}
}  // namespace n001b3cb0

// 001b3d00 (was src/anon/batch_wcx2.cpp)
namespace n001b3d00 {
// 0x0018eb98: definition moved into src/anon/unit_0018d050.cpp

struct Mask11 { u32 on, set, off; u32 Get() { return (on | set) & ~off; } };
struct Hit11 { u8 pad[24]; u32 flags; u32 src; u32* def; };
struct Chr11 { void** vt; };
s32 func_001b58a8(void) asm("func_001b58a8");
s32 func_0018cdd0(Hit11*) asm("func_0018cdd0");
void YS__LIMIT__ComboHit(void) asm("YS__LIMIT__ComboHit");
void YS__PIERROT__damage_se(Chr11*, Hit11*) asm("YS__PIERROT__damage_se");
void YS__PIERROT__set_attacker(Chr11*, u32) asm("YS__PIERROT__set_attacker");
void YS__BTLOBJ__add_damage(Chr11*, Hit11*) asm("YS__BTLOBJ__add_damage");
void YS__PATTERN__Convert(u32, Hit11*, Chr11*) asm("YS__PATTERN__Convert");
void YS__ACT__damage(u8*, Hit11*) asm("YS__ACT__damage");
void func_0016cce8(u32, s32, Hit11**, s32, s32) asm("func_0016cce8");
void func_00186148(Chr11*, Hit11*) asm("func_00186148");
// Handles damage to a Pierrot (Limit partner object, probably): adds combo hits, plays
// the damage sound, sets the attacker and applies damage.
/*TARGET 001b3d00*/
void YS__PIERROT___OVR_exec_damage(Chr11* p, Hit11* h) asm("YS__PIERROT___OVR_exec_damage");
void YS__PIERROT___OVR_exec_damage(Chr11* p, Hit11* h)
{
    u8* b = (u8*)p;
    Mask11* m = (Mask11*)U1B_OBJ(b)->mask_abc;
    if (m->Get() & 0x2000) {
        func_00186148(p, h);
        return;
    }
    {
        if (func_001b58a8() && func_0018cdd0(h)) YS__LIMIT__ComboHit();
        if (!(h->flags & 4)) YS__PIERROT__damage_se(p, h);
        if (U1B_OBJ(b)->flags_7f8 & 4) return;
        if (((s32 (*)(Chr11*))p->vt[24])(p)) return;
        U1B_OBJ(b)->field_ae8 = *h->def;
        YS__PIERROT__set_attacker(p, ((YsU1bSrc*)h->src)->attacker);
        YS__BTLOBJ__add_damage(p, h);
        if (!(U1B_OBJ(b)->flags_7f8 & 4) || !(U1B_OBJ(b)->flags_588 & 0x800)) YS__PATTERN__Convert((U1B_OBJ(b)->mask_abc[0] | m->set) & ~m->off, h, p);
        if (U1B_OBJ(b)->vm) {
            YS__ACT__damage(U1B_OBJ(b)->act_bytes, h);
            u32 t = (u32)h;
            func_0016cce8(U1B_OBJ(b)->vm, 6, (Hit11**)&t, 1, 0);
        }
        ((void (*)(Chr11*, Hit11*))p->vt[26])(p, h);
    }
    func_00186148(p, h);
}
}  // namespace n001b3d00

// 001b3e88 (was src/anon/batch_w89.cpp)
namespace n001b3e88 {
s32 func_0018ca48(u8) asm("func_0018ca48");
void YS__STDOBJ__call_se(u8*, s32) asm("YS__STDOBJ__call_se");
/*TARGET 001b3e88*/
// check_div1000_500
void YS__PIERROT__damage_se(u8* o, u8* e) asm("YS__PIERROT__damage_se");
// check_div1000_500
void YS__PIERROT__damage_se(u8* o, u8* e) {
    u8* p = U1B_OBJ(o)->se_bank_p;
    s32 id = p ? ((YsU1bSeRef*)p)->se_id : -1;
    if (id >= 0) {
        s32 k = -1;
        bool isK = ((YsU1bObjData*)U1B_OBJ(o)->ctl)->kind == 0x17;
        if (isK) {
            switch (((u8*)((n001b3d00::Hit11*)e)->def)[43]) {
            case 0: k = 0; break;
            case 1: k = 2; break;
            }
        } else {
            switch (func_0018ca48(e[39])) {
            case 1: case 3: case 5: k = 0; break;
            case 4: k = 2; break;
            }
        }
        if (k >= 0) {
            YS__STDOBJ__call_se(o, id * 1000 + k + (U1B_OBJ(o)->se_count & 1));  // check_div1000_500
            U1B_OBJ(o)->se_count++;
        }
    }
}
}  // namespace n001b3e88

// 001b3f88 (was gap, never written)
namespace n001b3f88 {
struct D40 { u8 p[19]; u8 f19; u8 f20; u8 f21; s16 f22; u32 f24; };
struct O { u32 f0; u32 f4; u8 p[32]; D40* f40; };
void w3cb0(u8*, u32) asm("_Z25YS__PIERROT__set_attackerjjjj");
void YS__ACT__reflect(u8*, O*, u8*) asm("YS__ACT__reflect");
u32 func_0016cce8(...) asm("_ZN2YS2VM8callbackEiP8BD_VALUEiPS0_");
void YS__BTLOBJ__exec_reflect_default(u8*, O*, u8*, u32, f32) asm("YS__BTLOBJ__exec_reflect_default");
void act_clear(u8*) asm("_ZN2YS3ACT5clearEv");
u32 YS__ATTACKPARAM__get_reflect_act(D40*) asm("YS__ATTACKPARAM__get_reflect_act");
void act_push(u8*, u32) asm("_ZN2YS3ACT4pushEPc");
// Reflect handler: retargets the attacker, lets the script VM react (event 19), runs the
// default reflect unless already handled or reflect type 2, and pushes the reflect
// action. Marks the attack handled.
void func_001b3f88(u8* self, O** po, u8** pk) asm("func_001b3f88");
void func_001b3f88(u8* self, O** po, u8** pk) {
    w3cb0(self, ((YsU1bSrc*)*pk)->attacker);
    if (U1B_OBJ(self)->vm) {
        YS__ACT__reflect(U1B_OBJ(self)->act_bytes, *po, *pk);
        u32 args[2];
        args[0] = (u32)*po;
        args[1] = (u32)*pk;
        func_0016cce8(U1B_OBJ(self)->vm, 19, args, 2, 0);
    }
    if ((*po)->f4 & 0x40) return;
    if ((*po)->f40->f19 == 2) return;
    u8 c = (*po)->f40->f21;
    if (c) {
        YS__BTLOBJ__exec_reflect_default(self, *po, *pk, c, (f32)(*po)->f40->f22);
        act_clear(U1B_OBJ(self)->act_bytes);
    }
    D40* d = (*po)->f40;
    if (d->f24) act_push(U1B_OBJ(self)->act_bytes, YS__ATTACKPARAM__get_reflect_act(d));
    (*po)->f4 |= 0x40;
}
}


// 001b4098 (was src/anon/tiny_auto80_queue.cpp)
namespace n001b4098 {
u32 func_0016cce8(...) asm("func_0016cce8");
// Pierrot attack callback: sends the attack arguments to the object's script VM.
/*TARGET 001b4098*/
void YS__PIERROT___OVR_attack_callback(u8* a0, u32 a1, u32 a2) asm("_Z33YS__PIERROT___OVR_attack_callbackPhjj");
void YS__PIERROT___OVR_attack_callback(u8* a0, u32 a1, u32 a2) {
    u32 t1 = a1;
    u32 t2 = a2;
    u32* p = (u32*)U1B_OBJ(a0)->vm;
    if (p != 0) {
        u32 args[2];
        args[0] = t1;
        args[1] = t2;
        func_0016cce8((u32)p, 15, args, 2, 0);
    }
}
}  // namespace n001b4098

// 001b40e0 (was src/anon/batch_wcx.cpp)
namespace n001b40e0 {
extern u8 str_tag_dead[] asm("str_tag_dead");
s32 func_001883d8(u8*, u8*) asm("func_001883d8");
void func_001880b0(u8*, u8*) asm("func_001880b0");
struct Tmp48 { u8 d[16]; };
void ys_obj_get_aim_pos(Tmp48*, u8*) asm("ys_obj_get_aim_pos");
void YS__PIERROT__AddExp(u8*, u32, Tmp48*) asm("YS__PIERROT__AddExp");
void func_0016be00(u8*, u16) asm("func_0016be00");
void YS__BTLOBJ___OVR__dead(u8*) asm("YS__BTLOBJ___OVR__dead");
// Pierrot (enemy) death override: ends its dead tag, gives its EXP at its aim position,
// drops its prize, then runs the normal battle object death.
/*TARGET 001b40e0*/
void YS__PIERROT___OVR__dead(u8* p) asm("YS__PIERROT___OVR__dead");
void YS__PIERROT___OVR__dead(u8* p)
{
    u8* q = U1B_OBJ(p)->act_bytes;
    if (func_001883d8(q, str_tag_dead)) func_001880b0(q, str_tag_dead);
    YsSheet* t = (YsSheet*)U1B_OBJ(p)->sheet_p;
    if (t && t->enemy_param) {
        Tmp48 tmp;
        ys_obj_get_aim_pos(&tmp, p);
        YS__PIERROT__AddExp(((YsSheet*)U1B_OBJ(p)->sheet_p)->enemy_param, U1B_OBJ(p)->attacker, &tmp);
        u16 v = ((YsU1bExpData*)((YsSheet*)U1B_OBJ(p)->sheet_p)->enemy_param)->field_58;
        if (v) func_0016be00(p, v);
    }
    YS__BTLOBJ___OVR__dead(p);
}
}  // namespace n001b40e0

// 001b4198 (was src/anon/batch_wcx2.cpp)
namespace n001b4198 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct V62 {
    f32 x, y, z, w;
    V62() {}
    V62(const V62& o) { QCOPY(this, &o); }
} __attribute__((aligned(16)));
struct Obj62 { u8 pad[86]; u16 pow; u8 pad2[2]; u16 se; };
struct Itm62 { u8 pad[10]; u16 atk; };
struct Hp62 { s32 hp; s32 max; };
struct Tune62 { u8 pad[324]; f32 thr; };
extern u8* ys_player asm("ys_player");
extern s32 D_0032dfc8 asm("D_0032dfc8");
extern Tune62* D_00352130__89182 asm("ys_pref_player");
s32 YS__LEVELUP__CanAddExp(Obj62*) asm("YS__LEVELUP__CanAddExp");
u8* func_00177860(u8*) asm("func_00177860");
Itm62* get_global_35c63c(void) asm("get_global_35c63c");
// get_global_35c63c
s32 YS__OBJ__is_exist(u8*) asm("YS__OBJ__is_exist");
s32 YS__LEVELUP__AddExp(s32) asm("YS__LEVELUP__AddExp");
void dk__Exp__print(V62*, s32, s32) asm("dk__Exp__print");
void func_001c0890(u16) asm("func_001c0890");
// Gives EXP from a defeated enemy `e` at `pos` (Pierrot partner case): adds it if
// allowed, prints the EXP number and plays the sound.
/*TARGET 001b4198*/
void YS__PIERROT__AddExp(Obj62* o, u8* e, const V62* pos) asm("YS__PIERROT__AddExp");
void YS__PIERROT__AddExp(Obj62* o, u8* e, const V62* pos)
{
    if (YS__LEVELUP__CanAddExp(o)) {
        u8* pl = ys_player;
        u8* st = func_00177860(pl);
        s32 dmg = (get_global_35c63c()->atk * o->pow + 99) / 100;
        if (dmg > 0) {
            if (D_0032dfc8 == 3) {
                dmg = dmg * 75 / 100;
                if (!dmg) dmg = 1;
            }
            if (YS__OBJ__is_exist(e) && (U1B_OBJ(e)->flags_588 & 0x80)) {
                Hp62* h = (Hp62*)U1B_OBJ(pl)->sheet_p;
                if ((f32)h->hp / (f32)h->max <= D_00352130__89182->thr) dmg *= st[47];
            }
            s32 r = YS__LEVELUP__AddExp(dmg);
            if (r > 0) {
                V62 p = *pos;
                dk__Exp__print(&p, dmg, r);
            }
        }
    }
    if (o->se) func_001c0890(o->se);
}
}  // namespace n001b4198

// 001b4300 (was src/anon/batch_w14.cpp)
namespace n001b4300 {
void* func_00102c18(s32, s32, void (*)(void)) asm("func_00102c18");
void YS__LIMIT__ExecTask(void) asm("YS__LIMIT__ExecTask");
void YS__LIMIT__Finalizer(void) asm("YS__LIMIT__Finalizer");
extern void* ys_limit_instance asm("ys_limit_instance");
/*TARGET 001b4300*/
// 0x001a0678: definition moved into src/anon/unit_0019fb70.cpp

void YS__LIMIT__Init(void) asm("YS__LIMIT__Init");
// 0x001a0678: definition moved into src/anon/unit_0019fb70.cpp

void YS__LIMIT__Init(void) {
    ys_limit_instance = 0;
    u8* p = (u8*)func_00102c18(1, 0x5078, YS__LIMIT__ExecTask);
    ((TASK*)p)->finalizer_fn = (void (*)())YS__LIMIT__Finalizer;
}
}  // namespace n001b4300

// 001b4340 (was src/anon/batch_w1778.cpp)
namespace n001b4340 {
struct W1778Obj;
struct W1778ObjVt { void* f[16]; s32 (*isOk)(W1778Obj*); };
struct W1778Obj { W1778ObjVt* vt; };
extern W1778Obj* ys_player asm("ys_player");
extern s32 ys_limit_instance asm("ys_limit_instance");
extern u8 D_00351eb8[] asm("D_00351eb8");
s32 YS__OBJ__is_exist(W1778Obj*) asm("YS__OBJ__is_exist");
void YS__LIMIT__exec(s32, s32) asm("YS__LIMIT__exec");
bool YS__MUTEX__is_lock(void*, s32) asm("YS__MUTEX__is_lock");
void YS__LIMIT_TABLE__CheckRead(void) asm("YS__LIMIT_TABLE__CheckRead");
// Limit task: loads the limit table when no limit is running and Sora is ready,
// otherwise runs the active limit.
/*TARGET 001b4340*/
void YS__LIMIT__ExecTask(void) asm("YS__LIMIT__ExecTask");
void YS__LIMIT__ExecTask(void) {
    W1778Obj* o = ys_player;
    if (ys_limit_instance == 0) {
        if (YS__OBJ__is_exist(o) && o->vt->isOk(o)) {
            bool b = !YS__MUTEX__is_lock(D_00351eb8, 0);
            if (b) YS__LIMIT_TABLE__CheckRead();
        }
    } else {
        YS__LIMIT__exec(ys_limit_instance, 0);
    }
}
}  // namespace n001b4340

// 001b43e0 (was src/anon/batch_w33.cpp)
namespace n001b43e0 {
// 0x001af778: definition moved into src/anon/unit_001ada38.cpp

extern Obj1b4* ys_limit_instance asm("ys_limit_instance");
void YS__LIMIT__destroy(Obj1b4*) asm("YS__LIMIT__destroy");
void YS__LIMIT__dtor2(Obj1b4*) asm("YS__LIMIT__dtor2");
void func_00105110(void*) asm("func_00105110");
/*TARGET 001b43e0*/
// Destroy and free the singleton at ys_limit_instance.
void YS__LIMIT__Finalizer(void) asm("YS__LIMIT__Finalizer");
// Destroy and free the singleton at ys_limit_instance.
void YS__LIMIT__Finalizer(void) {
    if (ys_limit_instance) {
        YS__LIMIT__destroy(ys_limit_instance);
        Obj1b4* p = ys_limit_instance;
        if (p) {
            NoTail g; // keeps the free a plain call (no sibcall)
            YS__LIMIT__dtor2(p);
            func_00105110(p);
        }
    }
}
}  // namespace n001b43e0

// 001b4430 (was src/anon/batch_wcx2.cpp)
namespace n001b4430 {
// 00107700: moved to src/naka/libkn/camera.cpp

struct Rec91 { u16 id; u8 pad[26]; u8 b28; u8 pad2[3]; u16 h32; };
struct Dat91 { u8 pad; u8 kind; };
struct Wk91 { u8 pad[52]; u32 snd; };
union U91 { Wk91* p; u8 c; };
extern U91 D_01d48cb0_106899 asm("ys_limit_instance");
Rec91* YS__COMMAND_ELEM__Get(u32) asm("YS__COMMAND_ELEM__Get");
Dat91* YS__LIMIT_TABLE__Get(u16) asm("YS__LIMIT_TABLE__Get");
Wk91* func_001050d8_106899(s32) asm("func_001050d8");
void YS__LIMIT__LIMIT(Wk91*, Dat91*, u8*, f32) asm("YS__LIMIT__LIMIT");
s32 func_001d3f80(Dat91*) asm("func_001d3f80");
void YS__PLAYER__add_drive(u8*, f32) asm("YS__PLAYER__add_drive");
s32 to_1bbf80_field28(Rec91*) asm("to_1bbf80_field28");
// to_1bbf80_field28
void YS__BTLOBJ__add_mp(u8*, s32, s32) asm("YS__BTLOBJ__add_mp");
void func_00176d68(u8*, u8) asm("func_00176d68");
u8* func_0017df58(s32) asm("func_0017df58");
s32 YS__OBJ__is_exist(u8*) asm("YS__OBJ__is_exist");
void func_001c9780(u8*, f32) asm("func_001c9780");
void YS__LIMIT__exec(Wk91*, s32) asm("YS__LIMIT__exec");
void YS__FORM_LEVEL__CheckLimit(u8*, u32) asm("YS__FORM_LEVEL__CheckLimit");
void func_0016cce8_106899(u32, s32, u32*, s32, s32) asm("func_0016cce8");
// Starts Limit attack `id` from command element `e`: builds the Limit object, takes its
// cost (Drive/MP) and plays its start sound.
/*TARGET 001b4430*/
void YS__LIMIT__Start(u32 id, u8* e) asm("YS__LIMIT__Start");
void YS__LIMIT__Start(u32 id, u8* e)
{
    Rec91* r = YS__COMMAND_ELEM__Get(id);
    Dat91* d = YS__LIMIT_TABLE__Get(r->id);
    if (d) {
        Wk91* w = func_001050d8_106899(220);
        YS__LIMIT__LIMIT(w, d, e, r->h32);
        D_01d48cb0_106899.p = w;
        if (func_001d3f80(d)) YS__PLAYER__add_drive(e, -r->b28);
        else YS__BTLOBJ__add_mp(e, -to_1bbf80_field28(r), 0);
        if (d->kind != 1) func_00176d68(e, d->kind);
        for (s32 i = 0; i < 2; i++) {
            u8* p = func_0017df58(i);
            if (!YS__OBJ__is_exist(p)) continue;
            if (U1B_OBJ(p)->flags_588 & 0x400000) continue;
            if (U1B_OBJ(p)->field_b4c) continue;
            func_001c9780(p, 0.0f);
        }
        YS__LIMIT__exec(D_01d48cb0_106899.p, 1);
    } else {
        YS__FORM_LEVEL__CheckLimit(e, id);
        u32 arg[1];
        arg[0] = id;
        func_0016cce8_106899(D_01d48cb0_106899.p->snd, 23, arg, 1, 0);
    }
}
}  // namespace n001b4430

// 001b45b0 (was gap, never written): C2 copy of the 0x1b47d8 constructor
namespace n001b45b0 {
extern u8 ys_voice_ee_vtable[] asm("ys_voice_ee_vtable");
extern u8 ys_mission2d_vtable[] asm("ys_mission2d_vtable");
extern u8 ys_mission_gauge_vtable[] asm("ys_mission_gauge_vtable");
extern u8 D_00351eb8 asm("D_00351eb8");
void func_001ddd10(u8*) asm("func_001ddd10");
void obj_ctor_3525c8(u8*) asm("obj_ctor_3525c8");
// obj_ctor_3525c8
void func_00320400(u8*) asm("func_00320400");
void YS__MISSION2D__init(u8*, s32) asm("YS__MISSION2D__init");
// obj_init_28bytes
s32 func_001b5cb8(u8*) asm("func_001b5cb8");
s32 YS__LIMIT_TABLE__is_change_idle(u32) asm("YS__LIMIT_TABLE__is_change_idle");
// type_is_282_344_484
void func_0016bd60(u8*, s32) asm("func_0016bd60");
u8* func_0017e668(u32) asm("func_0017e668");
void YS__LIMIT__dup_vm_func22(u8*, f32) asm("YS__LIMIT__dup_vm_func22");
void YS__LIMIT__setup(u8*) asm("YS__LIMIT__setup");
s32 YS__LIMIT__get_cost(u8*) asm("YS__LIMIT__get_cost");
void YS__LIMIT__dup_member_vm_func22(u8*) asm("YS__LIMIT__dup_member_vm_func22");
void func_001c8d80(void*, s32) asm("func_001c8d80");
u8* func_001b1928(s32) asm("func_001b1928");
/*TARGET 001b47d8*/
// Constructor-style init: sets up the sub-objects and spawns up to three child entities from data[1..3].
void func_001b45b0(u8* self, u8* data, u8* owner, f32 scale) asm("func_001b45b0");
// Constructor-style init: sets up the sub-objects and spawns up to three child entities from data[1..3].
void func_001b45b0(u8* self, u8* data, u8* owner, f32 scale)
{
    s32 i;
    u8* p;

    U1B_LIMIT(self)->owner = owner;
    U1B_LIMIT(self)->data = (YsLimitData*)data;
    U1B_LIMIT(self)->bar = 0;
    U1B_LIMIT(self)->field_8 = 0;
    func_001ddd10((u8*)&U1B_LIMIT(self)->pax);
    U1B_LIMIT(self)->vm = 0;
    U1B_LIMIT(self)->limit_fx = 0;
    U1B_LIMIT(self)->special_command_count = 0;
    U1B_LIMIT(self)->flags_40 = 0;
    U1B_LIMIT(self)->field_44 = 0;
    {
        Sub72* q = (Sub72*)&U1B_LIMIT(self)->voice;
        q->f20 = 6144;
        q->f8 = -1;
        q->f12 = 0;
        q->f16 = 0;
        q->f4 = 0;
        *(u32*)&q->vt = (u32)ys_voice_ee_vtable;
    }
    obj_ctor_3525c8((u8*)&U1B_LIMIT(self)->count);  // obj_ctor_3525c8
    U1B_LIMIT(self)->gauge.field_4 = 0;
    U1B_LIMIT(self)->gauge.field_8 = 0;
    U1B_LIMIT(self)->gauge.vt = ys_mission2d_vtable;
    func_00320400((u8*)&U1B_LIMIT(self)->gauge.flags_w);
    {
        Sub168* sub = (Sub168*)&U1B_LIMIT(self)->gauge;
        YS__MISSION2D__init((u8*)sub, -1);  // obj_init_28bytes
        sub->f48 = 0;
        sub->vt = ys_mission_gauge_vtable;
    }
    if (!func_001b5cb8(self)) {
        U1B_OBJ(U1B_LIMIT(self)->owner)->flags_10c |= 0x10000;
    }
    if (YS__LIMIT_TABLE__is_change_idle((u32)U1B_LIMIT(self)->data)) {  // type_is_282_344_484
        func_0016bd60(U1B_LIMIT(self)->owner, 0);
    }
    U1B_LIMIT(self)->member[0] = 0;
    U1B_LIMIT(self)->member[1] = 0;
    {
        s32 n = 0;
        for (i = 0; i < 3; i++) {
            u8 c = data[i + 1];
            if (c < 2) continue;
            U1B_LIMIT(self)->member[n] = func_0017e668(c);
            U1B_OBJ(U1B_LIMIT(self)->member[n])->field_b4c = 1;
            U1B_OBJ(U1B_LIMIT(self)->member[n])->flags_10c |= 0x10000;
            if (YS__LIMIT_TABLE__is_change_idle((u32)U1B_LIMIT(self)->data)) {  // type_is_282_344_484
                func_0016bd60(U1B_LIMIT(self)->member[n], 0);
            }
            n++;
        }
    }
    if (func_001b5cb8(self)) {
        YS__LIMIT__dup_vm_func22(self, scale);
    } else {
        YS__LIMIT__setup(self);
        if (YS__LIMIT__get_cost(self)) {
            YS__LIMIT__dup_member_vm_func22(self);
        } else {
            func_001c8d80(&D_00351eb8, 0);
        }
    }
    p = func_001b1928(0);
    U1B_LIMIT(self)->limit_fx = (u32)p;
    ((YsU1bLimitFx*)p)->flags |= 2;
    U1B_LIMIT(self)->flags_40 |= 1;
}
}  // namespace n001b45b0

// 001b47d8 (was src/anon/batch_w108.cpp)
namespace n001b47d8 {
extern u8 ys_voice_ee_vtable[] asm("ys_voice_ee_vtable");
extern u8 ys_mission2d_vtable[] asm("ys_mission2d_vtable");
extern u8 ys_mission_gauge_vtable[] asm("ys_mission_gauge_vtable");
extern u8 D_00351eb8 asm("D_00351eb8");
void func_001ddd10(u8*) asm("func_001ddd10");
void obj_ctor_3525c8(u8*) asm("obj_ctor_3525c8");
// obj_ctor_3525c8
void func_00320400(u8*) asm("func_00320400");
void YS__MISSION2D__init(u8*, s32) asm("YS__MISSION2D__init");
// obj_init_28bytes
s32 func_001b5cb8(u8*) asm("func_001b5cb8");
s32 YS__LIMIT_TABLE__is_change_idle(u32) asm("YS__LIMIT_TABLE__is_change_idle");
// type_is_282_344_484
void func_0016bd60(u8*, s32) asm("func_0016bd60");
u8* func_0017e668(u32) asm("func_0017e668");
void YS__LIMIT__dup_vm_func22(u8*, f32) asm("YS__LIMIT__dup_vm_func22");
void YS__LIMIT__setup(u8*) asm("YS__LIMIT__setup");
s32 YS__LIMIT__get_cost(u8*) asm("YS__LIMIT__get_cost");
void YS__LIMIT__dup_member_vm_func22(u8*) asm("YS__LIMIT__dup_member_vm_func22");
void func_001c8d80(void*, s32) asm("func_001c8d80");
u8* func_001b1928(s32) asm("func_001b1928");
/*TARGET 001b47d8*/
// Constructor-style init: sets up the sub-objects and spawns up to three child entities from data[1..3].
void YS__LIMIT__LIMIT(u8* self, u8* data, u8* owner, f32 scale) asm("YS__LIMIT__LIMIT");
// Constructor-style init: sets up the sub-objects and spawns up to three child entities from data[1..3].
void YS__LIMIT__LIMIT(u8* self, u8* data, u8* owner, f32 scale)
{
    s32 i;
    u8* p;

    U1B_LIMIT(self)->owner = owner;
    U1B_LIMIT(self)->data = (YsLimitData*)data;
    U1B_LIMIT(self)->bar = 0;
    U1B_LIMIT(self)->field_8 = 0;
    func_001ddd10((u8*)&U1B_LIMIT(self)->pax);
    U1B_LIMIT(self)->vm = 0;
    U1B_LIMIT(self)->limit_fx = 0;
    U1B_LIMIT(self)->special_command_count = 0;
    U1B_LIMIT(self)->flags_40 = 0;
    U1B_LIMIT(self)->field_44 = 0;
    {
        Sub72* q = (Sub72*)&U1B_LIMIT(self)->voice;
        q->f20 = 6144;
        q->f8 = -1;
        q->f12 = 0;
        q->f16 = 0;
        q->f4 = 0;
        *(u32*)&q->vt = (u32)ys_voice_ee_vtable;
    }
    obj_ctor_3525c8((u8*)&U1B_LIMIT(self)->count);  // obj_ctor_3525c8
    U1B_LIMIT(self)->gauge.field_4 = 0;
    U1B_LIMIT(self)->gauge.field_8 = 0;
    U1B_LIMIT(self)->gauge.vt = ys_mission2d_vtable;
    func_00320400((u8*)&U1B_LIMIT(self)->gauge.flags_w);
    {
        Sub168* sub = (Sub168*)&U1B_LIMIT(self)->gauge;
        YS__MISSION2D__init((u8*)sub, -1);  // obj_init_28bytes
        sub->f48 = 0;
        sub->vt = ys_mission_gauge_vtable;
    }
    if (!func_001b5cb8(self)) {
        U1B_OBJ(U1B_LIMIT(self)->owner)->flags_10c |= 0x10000;
    }
    if (YS__LIMIT_TABLE__is_change_idle((u32)U1B_LIMIT(self)->data)) {  // type_is_282_344_484
        func_0016bd60(U1B_LIMIT(self)->owner, 0);
    }
    U1B_LIMIT(self)->member[0] = 0;
    U1B_LIMIT(self)->member[1] = 0;
    {
        s32 n = 0;
        for (i = 0; i < 3; i++) {
            u8 c = data[i + 1];
            if (c < 2) continue;
            U1B_LIMIT(self)->member[n] = func_0017e668(c);
            U1B_OBJ(U1B_LIMIT(self)->member[n])->field_b4c = 1;
            U1B_OBJ(U1B_LIMIT(self)->member[n])->flags_10c |= 0x10000;
            if (YS__LIMIT_TABLE__is_change_idle((u32)U1B_LIMIT(self)->data)) {  // type_is_282_344_484
                func_0016bd60(U1B_LIMIT(self)->member[n], 0);
            }
            n++;
        }
    }
    if (func_001b5cb8(self)) {
        YS__LIMIT__dup_vm_func22(self, scale);
    } else {
        YS__LIMIT__setup(self);
        if (YS__LIMIT__get_cost(self)) {
            YS__LIMIT__dup_member_vm_func22(self);
        } else {
            func_001c8d80(&D_00351eb8, 0);
        }
    }
    p = func_001b1928(0);
    U1B_LIMIT(self)->limit_fx = (u32)p;
    ((YsU1bLimitFx*)p)->flags |= 2;
    U1B_LIMIT(self)->flags_40 |= 1;
}
}  // namespace n001b47d8

// 001b4a00 (was src/anon/batch_w2352_nsa.cpp)
namespace n001b4a00 {
struct Ent { u8 pad[0x28]; u16 id; };
struct Res { u8 pad[8]; s32 v; };
struct Sub {
    u32 vt;
    s32 f4, f8, fc, f10, f14, f18, f1c;
};
struct Obj {
    Ent* ent;       /* 0x00 */
    s32 h;          /* 0x04 */
    s32 f8;         /* 0x08 */
    u8 pad0c[0x0c];
    u8 s18[0x1c];   /* 0x18 */
    s32 f34;        /* 0x34 */
    u8 pad38[0x0c];
    Sub* psub;      /* 0x44 */
    Sub sub;        /* 0x48 */
    u8 s68[4];      /* 0x68 */
    u8 s6c[0x3c];   /* 0x6c */
    u8 sa8[4];      /* 0xa8 */
    u8 sac[4];      /* 0xac */
};
extern u8 ys_voice_ee_vtable[] asm("ys_voice_ee_vtable");
extern u8 str_tag_comb[] asm("str_tag_comb");
extern u8 str_tag_gage[] asm("str_tag_gage");
Res* bar_find_nth(s32, s32, s32) asm("bar_find_nth");
void func_0016cbc8(s32, s32, void*, s32) asm("func_0016cbc8");
s32 func_0016d080(s32, s32) asm("func_0016d080");
s32 func_001708f8(s32, s32) asm("func_001708f8");
void YS__LIMIT__set_image(Obj*, void*, void*) asm("YS__LIMIT__set_image");
void YS__LIMIT__set_special_command(Obj*, s32) asm("YS__LIMIT__set_special_command");
void YS__MISSION2D__set_param(void*, s32, s32, s32) asm("YS__MISSION2D__set_param");
void func_001d16e8(void*, s32, s32) asm("func_001d16e8");
void YS__MISSION_COUNT__set_param(void*, s32, s32, s32) asm("YS__MISSION_COUNT__set_param");
void func_001d1d00(void*) asm("func_001d1d00");
void YS__MISSION_GAUGE__set(void*, f32) asm("YS__MISSION_GAUGE__set");
void func_001d20a8(void*) asm("func_001d20a8");
void YS__MISSION2D__update_peak(void*, s32) asm("YS__MISSION2D__update_peak");
s32 YS__LIMIT_TABLE__get_filename(Ent*) asm("YS__LIMIT_TABLE__get_filename");
s32 func_001d4550(Ent*) asm("func_001d4550");
void ryj__PAX__init(void*, s32) asm("ryj__PAX__init");
static inline bool valid(Res* r) { return r && r->v; }
/*TARGET 001b4a00*/
/* 001b4a00: set-up step of an entity: reads its parameters (0x14, 0x12, 3, 0x22) and initialises the sub-objects. */
void YS__LIMIT__setup(Obj* self, f32 f) asm("YS__LIMIT__setup");
/* 001b4a00: set-up step of an entity: reads its parameters (0x14, 0x12, 3, 0x22) and initialises the sub-objects. */
void YS__LIMIT__setup(Obj* self, f32 f)
{
    Res* r;
    self->h = func_001708f8(YS__LIMIT_TABLE__get_filename(self->ent), -1);
    r = bar_find_nth(self->h, 0x14, 0);
    if (valid(r)) {
        self->f8 = r->v;
    }
    r = bar_find_nth(self->h, 0x12, 0);
    if (valid(r)) {
        ryj__PAX__init(self->s18, r->v);
    }
    r = bar_find_nth(self->h, 3, 0);
    if (valid(r)) {
        Obj* tmp;
        s32 m = func_0016d080(r->v, 0);
        self->f34 = m;
        tmp = self;
        func_0016cbc8(m, 0x16, &tmp, 1);
    }
    r = bar_find_nth(self->h, 0x22, 0);
    if (valid(r)) {
        s32 v = r->v;
        Sub* s = &self->sub;
        /* Cast stores (*(s32*)&s->f): as plain field stores gcc reorders them
           (it can tell the fields apart). */
        *(s32*)&s->f8 = -1;
        *(s32*)&s->f14 = 0x1800;
        *(s32*)&s->fc = 0;
        *(s32*)&s->f10 = 0;
        s->f1c = v;
        s->vt = (u32)ys_voice_ee_vtable;
        *(s32*)&s->f4 = 2;
        self->psub = s;
    }
    YS__LIMIT__set_image(self, self->s6c, str_tag_comb);
    YS__MISSION_COUNT__set_param(self->s68, 0, 999, 0);
    YS__MISSION2D__update_peak(self->s68, func_001d4550(self->ent));
    if (self->ent->id != 0x1e4 && self->ent->id != 0x26c) {
        func_001d20a8(self->s68);
    }
    YS__LIMIT__set_image(self, self->sac, str_tag_gage);
    func_001d16e8(self->sa8, 1, 12);
    {
        s32 i = (s32)f;
        YS__MISSION2D__set_param(self->sa8, i, i, 0);
    }
    YS__MISSION_GAUGE__set(self->sa8, f);
    func_001d1d00(self->sa8);
    if (self->ent->id == 0x1e4) {
        YS__LIMIT__set_special_command(self, 3);
    }
}
}  // namespace n001b4a00

// 001b4c48 (was src/anon/batch_wcx2.cpp)
namespace n001b4c48 {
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
// ---- 001b4c48
u8* func_00168b88_4c48(u32, u32, s32, u32) asm("bar_find_named");
static inline s32 rd4_1b4c48(s8* b) { return b[0] | (b[1] << 8) | (b[2] << 16) | (b[3] << 24); }
// Gets the two images of a Limit command from its archive.
/*TARGET 001b4c48*/
void YS__LIMIT__set_image(u8* p, u32* out, s8* b) asm("YS__LIMIT__set_image");
void YS__LIMIT__set_image(u8* p, u32* out, s8* b) {
    BarEntry* x = (BarEntry*)func_00168b88_4c48(U1B_LIMIT(p)->bar, 24, rd4_1b4c48(b), 0);
    BarEntry* y = (BarEntry*)func_00168b88_4c48(U1B_LIMIT(p)->bar, 25, rd4_1b4c48(b), 0);
    u32 a = x->data;
    u32 c = y->data;
    out[0] = a;
    out[1] = c;
}
}  // namespace n001b4c48

// 001b4d10 (was src/anon/auto80_199_queue.cpp)
namespace n001b4d10 {
// Limit: starts a copy of the first member's script function 22 for this limit.
/*TARGET 001b4d10*/
void YS__LIMIT__dup_member_vm_func22(u32 limitArg) asm("_Z31YS__LIMIT__dup_member_vm_func22j");
void YS__LIMIT__dup_member_vm_func22(u32 limitArg) {
    u32 limit = limitArg;
    u32 vm = U1B_OBJ(U1B_LIMIT(limitArg)->member[0])->vm;
    if (vm != 0) {
        u32 stack0 = limit;
        u32 funcAddr = func_0016cb88(vm, 22);
        u32 newVm = func_0016cf00(vm, 0, funcAddr, &stack0, 1);
        U1B_LIMIT(limit)->vm = (u8*)newVm;
    }
}
}  // namespace n001b4d10

// 001b4d70 (was src/anon/auto80_199_queue.cpp)
namespace n001b4d70 {
// Limit: starts a copy of the owner's script function 22 for this limit.
/*TARGET 001b4d70*/
void YS__LIMIT__dup_vm_func22(u32 limitArg) asm("_Z24YS__LIMIT__dup_vm_func22j");
void YS__LIMIT__dup_vm_func22(u32 limitArg) {
    u32 limit = limitArg;
    u32 vm = U1B_OBJ(U1B_LIMIT(limitArg)->owner)->vm;
    if (vm != 0) {
        u32 stack0 = limit;
        u32 funcAddr = func_0016cb88(vm, 22);
        u32 newVm = func_0016cf00(vm, 0, funcAddr, &stack0, 1);
        U1B_LIMIT(limit)->vm = (u8*)newVm;
    }
}
}  // namespace n001b4d70

// 001b4dd0 (was src/anon/batch_wcx2.cpp)
namespace n001b4dd0 {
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
extern u32 ys_limit_instance asm("ys_limit_instance");
extern u8 D_00351eb8[] asm("D_00351eb8");
extern u8 ys_mission_gauge_vtable[] asm("ys_mission_gauge_vtable");
extern u8 ys_voice_ee_vtable[] asm("ys_voice_ee_vtable");
s32 YS__OBJ__is_exist(u8*) asm("YS__OBJ__is_exist");
void YS__VM__dtor(u8*) asm("YS__VM__dtor");
void func_0016c7d8(u8*) asm("func_0016c7d8");
void ryj__PAX__ensure(u8*) asm("ryj__PAX__ensure");
void fade_to_zero(u32, f32) asm("fade_to_zero");
void YS__OBJ__StopEndAll(s32) asm("YS__OBJ__StopEndAll");
void YS__LIMIT_TABLE__update_score(u32, u32) asm("YS__LIMIT_TABLE__update_score");
void func_00170950(u32) asm("func_00170950");
s32 YS__LIMIT__get_cost(u8*) asm("YS__LIMIT__get_cost");
s32 func_001b5cb8(u8*) asm("func_001b5cb8");
void func_001c8d98(u8*, s32) asm("func_001c8d98");
void YS__MISSION_GAUGE__destroy(u8*) asm("YS__MISSION_GAUGE__destroy");
void YS__COMBOCOUNTER__dtor(u8*) asm("YS__COMBOCOUNTER__dtor");
void YS__VOICE__dtor_base(u8*) asm("YS__VOICE__dtor_base");
void func_001ddd88(u8*) asm("func_001ddd88");
struct NoTail14 { ~NoTail14() {} };
// Destructor of a Limit attack: stops its script, effects and voice, updates the limit
// score and frees its data.
/*TARGET 001b4dd0*/
void YS__LIMIT__dtor(u8* p) asm("YS__LIMIT__dtor");
void YS__LIMIT__dtor(u8* p)
{
    NoTail14 nt;
    U1B_OBJ(U1B_LIMIT(p)->owner)->flags_10c &= ~0x10000;
    u8* q = p;
    for (s32 i = 0; i < 2; i++, q += 4) {
        if (YS__OBJ__is_exist(U1B_LIMIT(q)->member[0])) {
            U1B_OBJ(U1B_LIMIT(q)->member[0])->flags_10c &= ~0x10000;
            U1B_OBJ(U1B_LIMIT(q)->member[0])->field_b4c = 0;
        }
    }
    u8* o = U1B_LIMIT(p)->vm;
    if (o) {
        YS__VM__dtor(o);
        func_0016c7d8(o);
    }
    u8* a = (u8*)&U1B_LIMIT(p)->pax;
    if (U1B_LIMIT(p)->pax.field_0) ryj__PAX__ensure(a);
    u8* w = (u8*)&U1B_LIMIT(p)->count;
    fade_to_zero(U1B_LIMIT(p)->limit_fx, 30.0f);
    YS__OBJ__StopEndAll(1);
    YS__LIMIT_TABLE__update_score((u32)U1B_LIMIT(p)->data, ((YsLimitCount*)w)->score);
    if (U1B_LIMIT(p)->bar) func_00170950(U1B_LIMIT(p)->bar);
    ys_limit_instance = 0;
    if (!YS__LIMIT__get_cost(p) && !func_001b5cb8(p)) func_001c8d98(D_00351eb8, 0);
    U1B_LIMIT(p)->gauge.vt = ys_mission_gauge_vtable;
    YS__MISSION_GAUGE__destroy((u8*)&U1B_LIMIT(p)->gauge);
    YS__COMBOCOUNTER__dtor(w);
    U1B_LIMIT(p)->voice.vt = (u32)ys_voice_ee_vtable;
    YS__VOICE__dtor_base((u8*)&U1B_LIMIT(p)->voice);
    func_001ddd88(a);
}
}  // namespace n001b4dd0

// 001b4f40 (was src/anon/batch_w275.cpp)
namespace n001b4f40 {
// 0017d1d8: moved to src/anon/unit_0017c400.cpp

extern s32 D_01D48CB0 asm("D_01D48CB0");
extern u8 D_00351eb8 asm("D_00351eb8");
extern u8 ys_mission_gauge_vtable asm("ys_mission_gauge_vtable");
extern u8 ys_voice_ee_vtable asm("ys_voice_ee_vtable");
s32 YS__OBJ__is_exist(void*) asm("YS__OBJ__is_exist");
void YS__VM__dtor(void*) asm("YS__VM__dtor");
void func_0016c7d8(void*) asm("func_0016c7d8");
void ryj__PAX__ensure(void*) asm("ryj__PAX__ensure");
void fade_to_zero(void*, f32) asm("fade_to_zero");
void YS__OBJ__StopEndAll(s32) asm("YS__OBJ__StopEndAll");
void YS__LIMIT_TABLE__update_score(void*, void*) asm("YS__LIMIT_TABLE__update_score");
void func_00170950(void*) asm("func_00170950");
s32 YS__LIMIT__get_cost(void*) asm("YS__LIMIT__get_cost");
s32 func_001b5cb8(void*) asm("func_001b5cb8");
void func_001c8d98(void*, s32) asm("func_001c8d98");
void YS__MISSION_GAUGE__destroy(void*) asm("YS__MISSION_GAUGE__destroy");
void YS__COMBOCOUNTER__dtor(void*) asm("YS__COMBOCOUNTER__dtor");
void YS__VOICE__dtor_base(void*) asm("YS__VOICE__dtor_base");
void func_001ddd88(void*) asm("func_001ddd88");
// Destructor of a Limit attack: stops its effects and voice, updates the Limit score
// table, releases the PAX effects and VM, and frees the gauge bar data.
/*TARGET 001b4f40*/
void YS__LIMIT__dtor2(u8* p) asm("YS__LIMIT__dtor2");
void YS__LIMIT__dtor2(u8* p) {
    NoTail nt;
    u32* q = (u32*)p;
    s32 i;
    U1B_OBJ(U1B_LIMIT(p)->owner)->flags_10c &= ~0x10000;
    for (i = 1; i >= 0; i--, q++) {
        if (YS__OBJ__is_exist(U1B_LIMIT(q)->member[0])) {
            U1B_OBJ(U1B_LIMIT(q)->member[0])->flags_10c &= ~0x10000;
            U1B_OBJ(U1B_LIMIT(q)->member[0])->field_b4c = 0;
        }
    }
    void* o = U1B_LIMIT(p)->vm;
    if (o) { YS__VM__dtor(o); func_0016c7d8(o); }
    u8* m24 = (u8*)&U1B_LIMIT(p)->pax;
    if (U1B_LIMIT(p)->pax.field_0) ryj__PAX__ensure(m24);
    u8* m = (u8*)&U1B_LIMIT(p)->count;
    fade_to_zero((void*)U1B_LIMIT(p)->limit_fx, 30.0f);
    YS__OBJ__StopEndAll(1);
    YS__LIMIT_TABLE__update_score(U1B_LIMIT(p)->data, (void*)((YsLimitCount*)m)->score);
    void* o4 = (void*)U1B_LIMIT(p)->bar; if (o4) func_00170950(o4);
    D_01D48CB0 = 0;
    if (!YS__LIMIT__get_cost(p) && !func_001b5cb8(p)) func_001c8d98(&D_00351eb8, 0);
    U1B_LIMIT(p)->gauge.vt = &ys_mission_gauge_vtable;
    YS__MISSION_GAUGE__destroy(&U1B_LIMIT(p)->gauge);
    YS__COMBOCOUNTER__dtor(m);
    U1B_LIMIT(p)->voice.vt = (u32)&ys_voice_ee_vtable;
    YS__VOICE__dtor_base(&U1B_LIMIT(p)->voice);
    func_001ddd88(m24);
}
}  // namespace n001b4f40

// 001b50b0 (was src/anon/batch_w8.cpp)
namespace n001b50b0 {
// 001b1bb8: moved to src/anon/unit_001b14d8.cpp

void func_001802d8(u32, u32, void*, u32, u32, void*) asm("func_001802d8");
/*TARGET 001b50b0*/
void YS__LIMIT__motion_start(u8* p, u32 a, u32 b) asm("YS__LIMIT__motion_start");
void YS__LIMIT__motion_start(u8* p, u32 a, u32 b) {
    func_001802d8(0, U1B_LIMIT(p)->field_8, &U1B_LIMIT(p)->pax, a, b, &U1B_LIMIT(p)->special_command_count);
}
}  // namespace n001b50b0

// 001b50e0 (was src/anon/batch_wcx2.cpp)
namespace n001b50e0 {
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
struct VB13 {
    f32 x, y, z, w;
    VB13() {}
    VB13(const VB13& s) { QCOPY(this, &s); }
    VB13& operator=(const VB13& s) { QCOPY(this, &s); return *this; }
} __attribute__((aligned(16)));
struct Shk13 { u32 a; f32 b, c; u32 d; VB13 pos; };
s32 YS__LIMIT__get_cost(u8*) asm("YS__LIMIT__get_cost");
u8* bar_find_named(u32, s32, u32, s32) asm("bar_find_named");
// find_entry16_by_half_word
u32 YS__STDOBJ__get_camera_data(u32, s8*) asm("YS__STDOBJ__get_camera_data");
void func_00185278(u32, u8, f32) asm("func_00185278");
void func_0016af58__52620(VB13*, u32) asm("YS__OBJ__get_dir");
void func_0016b010__52620(u32, VB13*) asm("YS__OBJ__set_wish_dir");
double fptodp(f32) asm("fptodp");
// float_to_double
s32 dpcmp(double, double) asm("dpcmp");
// double_compare
VB13* func_0016c028__52620(u32) asm("YS__OBJ__get_pos");
void YS__ENEMY__push_out_all(Shk13*) asm("YS__ENEMY__push_out_all");
u8* func_001050d8(s32) asm("func_001050d8");
void YS__EVENT__EVENT(u8*, s32, u32) asm("YS__EVENT__EVENT");
void YS__EVENT__set_camera_target(u8*, u32) asm("YS__EVENT__set_camera_target");
void YS__EVENT__start(u8*) asm("YS__EVENT__start");
#define ID4(s) ((s)[0] | ((s)[1] << 8) | ((s)[2] << 16) | ((s)[3] << 24))
static inline bool Valid13(u8* r) { return r && ((BarEntry*)r)->data; }
// Starts the camera of a Limit attack: looks up the camera data named by `id` in the
// Limit's bar file and starts it with the given flag and shake strength.
/*TARGET 001b50e0*/
void YS__LIMIT__camera_start(u8* p, s8* id, u8 flag, f32 shake) asm("YS__LIMIT__camera_start");
void YS__LIMIT__camera_start(u8* p, s8* id, u8 flag, f32 shake)
{
    u32 v = 0;
    if (YS__LIMIT__get_cost(p)) {
        v = YS__STDOBJ__get_camera_data((u32)U1B_LIMIT(p)->member[0], id);
    } else {
        u8* r = bar_find_named(U1B_LIMIT(p)->bar, 22, ID4(id), 0);  // find_entry16_by_half_word
        if (Valid13(r)) v = ((BarEntry*)r)->data;
    }
    if (!v) return;
    func_00185278((u32)U1B_LIMIT(p)->owner, flag, 500.0f);
    VB13 t;
    func_0016af58__52620(&t, (u32)U1B_LIMIT(p)->owner);
    func_0016b010__52620((u32)U1B_LIMIT(p)->owner, &t);
    if (dpcmp(0.0, fptodp(shake)) < 0) {  // double_compare
        Shk13 s;
        VB13* q = func_0016c028__52620((u32)U1B_LIMIT(p)->owner);
        s.a = 0;
        s.b = shake;
        s.c = shake;
        s.d = 0;
        s.pos = *q;
        YS__ENEMY__push_out_all(&s);
    }
    u8* o = func_001050d8(176);
    YS__EVENT__EVENT(o, 11, v);
    YS__EVENT__set_camera_target(o, (u32)U1B_LIMIT(p)->owner);
    YS__EVENT__start(o);
}
}  // namespace n001b50e0

// 001b5250 (was src/anon/batch_w1886.cpp)
namespace n001b5250 {
/* 001b5250 */
struct W1886Obj {
    u8 pad[0x34]; s32 p34; u8 pad2[8]; u32 flags; s32 p44;
    inline ~W1886Obj() __attribute__((always_inline));
    static void operator delete(void*) asm("func_00105110");
};
void YS__LIMIT__dtor2(W1886Obj*) asm("YS__LIMIT__dtor2");
inline W1886Obj::~W1886Obj() { YS__LIMIT__dtor2(this); }
// 0x0018a670: definition moved into src/anon/unit_00189d38.cpp

extern u32 ys_status_flags asm("ys_status_flags");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
s32 YS__LIMIT__can_end(W1886Obj*) asm("YS__LIMIT__can_end");
void YS__LIMIT__destroy(W1886Obj*) asm("YS__LIMIT__destroy");
void YS__ENEMY__StopStartAll(s32) asm("YS__ENEMY__StopStartAll");
s32 func_00197920(void) asm("func_00197920");
void YS__OBJ__StopEndAll(s32) asm("YS__OBJ__StopEndAll");
void YS__VOICE__exec(s32) asm("YS__VOICE__exec");
s32 YS__VM__exec(s32, s32) asm("YS__VM__exec");
void func_001b5588(W1886Obj*) asm("func_001b5588");
s32 YS__LIMIT__is_add_time(W1886Obj*) asm("YS__LIMIT__is_add_time");
void limit_gauge_drain(W1886Obj*, f32) asm("limit_gauge_drain");
// Limit attack per-frame update: frees the limit when it is done; otherwise stops
// enemies on start and resumes them later, runs its voice and script and drains the
// limit gauge while time passes.
/*TARGET 001b5250*/
void YS__LIMIT__exec(W1886Obj* t, u8 flag) asm("YS__LIMIT__exec");
void YS__LIMIT__exec(W1886Obj* t, u8 flag)
{
    if ((t->flags & 4) && YS__LIMIT__can_end(t)) {
        YS__LIMIT__destroy(t);
        delete t;
        return;
    }
    if (!flag) {
        if (ys_status_flags & 0x20) return;
        if ((t->flags & 1) == 1) {
            YS__ENEMY__StopStartAll(1);
            t->flags = (t->flags & ~1) | 2;
        } else if ((t->flags & 2) && !func_00197920()) {
            YS__OBJ__StopEndAll(1);
            t->flags &= ~2;
        }
    }
    if (t->p44) YS__VOICE__exec(t->p44);
    if (t->p34 && YS__VM__exec(t->p34, 0) == 1) func_001b5588(t);
    if (YS__LIMIT__is_add_time(t)) limit_gauge_drain(t, dk_vsync_func_frame_time);
}
}  // namespace n001b5250

// 001b53b0 (was src/anon/batch_w1670.cpp)
namespace n001b53b0 {
u8* ys_party_get_ability_w1670(u32) asm("_ZN2YS5PARTY11get_abilityEv");
void YS__MISSION_GAUGE__set(f32, u8*) asm("YS__MISSION_GAUGE__set");
/*TARGET 001b53b0*/
// 0x001ae788: definition moved into src/anon/unit_001ada38.cpp

// 001cc310: moved to src/anon/unit_001cc048.cpp

void limit_gauge_drain(u8* o, f32 x) asm("limit_gauge_drain");
// 0x001ae788: definition moved into src/anon/unit_001ada38.cpp

// 001cc310: moved to src/anon/unit_001cc048.cpp

void limit_gauge_drain(u8* o, f32 x) {
    u8* p = (u8*)&U1B_LIMIT(o)->gauge;
    YS__MISSION_GAUGE__set(((YsMissionGauge*)p)->value + -x * ((YsU1bAbility*)ys_party_get_ability_w1670((u32)U1B_LIMIT(o)->owner))->field_60, p);
}
}  // namespace n001b53b0

// 001b5400 (was src/anon/batch_w33.cpp)
namespace n001b5400 {
// 0x001af778: definition moved into src/anon/unit_001ada38.cpp

extern Obj1b4* ys_limit_instance asm("ys_limit_instance");
void YS__LIMIT__destroy(Obj1b4*) asm("YS__LIMIT__destroy");
void YS__LIMIT__dtor2(Obj1b4*) asm("YS__LIMIT__dtor2");
void func_00105110(void*) asm("func_00105110");
void YS__LIMIT__DestroyGlobal(void) asm("_Z24YS__LIMIT__DestroyGlobalv");
// Ends and deletes the current limit attack object, if any.
/*TARGET 001b5400*/
void YS__LIMIT__DestroyGlobal(void) asm("_Z24YS__LIMIT__DestroyGlobalv");
void YS__LIMIT__DestroyGlobal(void) {
    if (ys_limit_instance) {
        ys_limit_instance->flags |= 0x10;
         // the original reloads the global after the flag store
        YS__LIMIT__destroy(ys_limit_instance);
        Obj1b4* p = ys_limit_instance;
        if (p) {
            NoTail g;
            YS__LIMIT__dtor2(p);
            func_00105110(p);
        }
    }
}
}  // namespace n001b5400

// 001b5460 (was src/anon/batch_w98.cpp)
namespace n001b5460 {
// 0x001aa558: definition moved into src/anon/unit_001a9130.cpp

s32 YS__LIMIT__get_cost(u8*) asm("YS__LIMIT__get_cost");
s32 func_001b5cb8(u8*) asm("func_001b5cb8");
u8* YS__OBJ__Each(u8*) asm("YS__OBJ__Each");
void YS__VM__dtor(u8*) asm("YS__VM__dtor");
void func_0016c7d8(u8*) asm("func_0016c7d8");
void ryj__PAX__kill_all(u8*) asm("ryj__PAX__kill_all");
void func_001c9770(void) asm("func_001c9770");
void YS__SACRIFICE__return_all(void) asm("YS__SACRIFICE__return_all");
void func_001d1c70(u8*) asm("func_001d1c70");
void YS__MISSION_GAUGE__destroy(u8*) asm("YS__MISSION_GAUGE__destroy");
void YS__LIMIT__reset_special_command(u8*) asm("YS__LIMIT__reset_special_command");
void func_001b5588(u32) asm("func_001b5588");
extern u32 ys_limit_instance asm("ys_limit_instance");
/*TARGET 001b5460*/
// Shutdown: releases owned resources and hands off to the next stage.
void YS__LIMIT__destroy(u8* o) asm("YS__LIMIT__destroy");
// Shutdown: releases owned resources and hands off to the next stage.
void YS__LIMIT__destroy(u8* o) {
    if (!YS__LIMIT__get_cost(o) && !func_001b5cb8(o)) {
        u8* e = 0;
        while ((e = YS__OBJ__Each(e)) != 0) {
            if ((*(s32 (**)(u8*))(*(u8**)e + 60))(e) == 5000) (*(void (**)(u8*))(*(u8**)e + 40))(e);
        }
    }
    u8* t = U1B_LIMIT(o)->vm;
    if (t) {
        YS__VM__dtor(t);
        func_0016c7d8(t);
        U1B_LIMIT(o)->vm = 0;
    }
    u8* h = (u8*)&U1B_LIMIT(o)->pax;
    if (*(u32*)h) ryj__PAX__kill_all(h);
    if (!YS__LIMIT__get_cost(o)) {
        if (U1B_LIMIT(o)->flags_40 & 0x10) func_001c9770();
        else YS__SACRIFICE__return_all();
    }
    func_001d1c70((u8*)&U1B_LIMIT(o)->count);
    YS__MISSION_GAUGE__destroy((u8*)&U1B_LIMIT(o)->gauge);
    YS__LIMIT__reset_special_command(o);
    func_001b5588(ys_limit_instance);
}
}  // namespace n001b5460

// 001b5588 (was src/anon/auto80_199_queue.cpp)
namespace n001b5588 {
// Turns off a limit attack's mission counter display once (when it was active).
/*TARGET 001b5588*/
void func_001b5588(u32 limitArg) asm("_Z13func_001b5588j");
void func_001b5588(u32 limitArg) {
    u32 limit = limitArg;
    u32 flags_40 = U1B_LIMIT(limit)->flags_40;
    u32 a0p = (u32)&U1B_LIMIT(limitArg)->count;
    if ((flags_40 & 4) == 0) {
        if ((U1B_LIMIT(limit)->count.flags_c & 4) != 0) {
            YS__MISSION_COUNT__limit_deactivate((void*)a0p);
        }
        func_001b5878(limit);
        flags_40 = U1B_LIMIT(limit)->flags_40;
    }
    U1B_LIMIT(limit)->flags_40 = flags_40 | 4;
}
}  // namespace n001b5588

// 001b55e8 (was src/anon/batch_w59.cpp)
namespace n001b55e8 {
// 0x00190388: definition moved into src/anon/unit_001900d0.cpp

// --- 001b55e8
u32 YS__OBJENTRY__GetCacheBuffStatus(u32, u32) asm("YS__OBJENTRY__GetCacheBuffStatus");
u32 YS__MISSION_COUNT__is_open(u8*) asm("YS__MISSION_COUNT__is_open");
u32 YS__MISSION_GAUGE__is_open(u8*) asm("YS__MISSION_GAUGE__is_open");
u32 YS__SACRIFICE__IsExec(void) asm("YS__SACRIFICE__IsExec");
// Returns whether a Limit may end: its file is not loading (status bit 8), its mission counter and
// gauge are closed, no ally is leaving, and its effect and special command counts are 0.
/*TARGET 001b55e8*/
u32 YS__LIMIT__can_end(u8* p) asm("YS__LIMIT__can_end");
u32 YS__LIMIT__can_end(u8* p) {
    u32 o = U1B_LIMIT(p)->data->objentry;
    if (o && (YS__OBJENTRY__GetCacheBuffStatus(o, 0) & 8)) return 0;
    if (YS__MISSION_COUNT__is_open((u8*)&U1B_LIMIT(p)->count)) return 0;
    if (YS__MISSION_GAUGE__is_open((u8*)&U1B_LIMIT(p)->gauge)) return 0;
    if (YS__SACRIFICE__IsExec()) return 0;
    return U1B_LIMIT(p)->pax.field_c == 0 && U1B_LIMIT(p)->special_command_count == 0;
}
}  // namespace n001b55e8

// 001b5680 (was src/anon/auto80_199_queue.cpp)
namespace n001b5680 {
// Tests whether a Limit attack may add time: only while its mission gauge is open and neither the
// owner nor any Limit member has bit 0 of flags_168 set. Returns 1 if so, else 0.
/*TARGET 001b5680*/
u32 YS__LIMIT__is_add_time(u32 limitArg) asm("_Z22YS__LIMIT__is_add_timej");
u32 YS__LIMIT__is_add_time(u32 limitArg) {
    u32 limit = limitArg;
    u32 result = 0;

    if (YS__MISSION_GAUGE__is_open((void*)&U1B_LIMIT(limitArg)->gauge) == 0) {
        return result;
    }

    if (((U1B_OBJ(U1B_LIMIT(limit)->owner)->flags_168 & 1) & 0xff) != 0) {
        return result;
    }

    u32* p = (u32*)U1B_LIMIT(limit)->member;
    for (s32 i = 0; i < 2; i++) {
        u32 member = *p;
        p += 1;
        if (member != 0) {
            if (((U1B_OBJ(member)->flags_168 & 1) & 0xff) != 0) {
                return result;
            }
        }
    }

    result = 1;
    return result;
}
}  // namespace n001b5680

// 001b5708 (was src/anon/batch_w83.cpp)
namespace n001b5708 {
// 0x001a0a48: definition moved into src/anon/unit_0019fb70.cpp

struct Rgba8 { s8 r, g, b, a; };
extern Rgba8 str_tag_comd asm("str_tag_comd");
void* bar_find_named(void*, s32, u32, s32) asm("bar_find_named");
// find_entry16_by_half_word
void YS__PLAYER_COMMAND__set_special_command(void*, void*, void*, void*, s32) asm("YS__PLAYER_COMMAND__set_special_command");
static inline u32 packRgba(const Rgba8& c) { return c.r | (c.g << 8) | (c.b << 16) | (c.a << 24); }
struct R8 { u8 pad[8]; void* p; };
struct Obj1b5708 { u32 pad; void* d; };
// Limit: gives the player the special command named in the limit data.
/*TARGET 001b5708*/
void YS__LIMIT__set_special_command(Obj1b5708* p, void* a) asm("YS__LIMIT__set_special_command");
void YS__LIMIT__set_special_command(Obj1b5708* p, void* a) {
    R8* r0 = (R8*)bar_find_named(p->d, 24, packRgba(str_tag_comd), 0);  // find_entry16_by_half_word
    void* d = p->d;
    u32 c = packRgba(str_tag_comd);
    void* v0 = r0->p;
    R8* r1 = (R8*)bar_find_named(d, 25, c, 0);  // find_entry16_by_half_word
    YS__PLAYER_COMMAND__set_special_command(U1B_OBJ(U1B_LIMIT(p)->owner)->command, a, v0, r1->p, 0);
    U1B_LIMIT(p)->flags_40 |= 8;
    U1B_LIMIT(p)->special_command_count += 1;
}
}  // namespace n001b5708

// 001b57f8 (was src/anon/auto80_199_queue.cpp)
namespace n001b57f8 {
// Limit: if a special command was set, asks the owner's command menu to drop it and
// lowers the special command count.
/*TARGET 001b57f8*/
void YS__LIMIT__reset_special_command(u32 limitArg) asm("_Z32YS__LIMIT__reset_special_commandj");
void YS__LIMIT__reset_special_command(u32 limitArg) {
    if ((U1B_LIMIT(limitArg)->flags_40 & 8) != 0) {
        u32 limit = limitArg;
        u32 obj = (u32)U1B_OBJ(U1B_LIMIT(limitArg)->owner)->command;
        FnA0 fn = (*(FnA0**)obj)[6];
        fn(obj);
        U1B_LIMIT(limit)->special_command_count = U1B_LIMIT(limit)->special_command_count - 1;
        U1B_LIMIT(limit)->flags_40 = U1B_LIMIT(limit)->flags_40 & (u32)-9;
    }
}
}  // namespace n001b57f8

// 001b5858 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n001b5858 {
u32 func_001d3f80(u32, u32, u32, u32) asm("_Z13func_001d3f80jjjj");
/*TARGET 001b5858*/
// 0x001b01b0: definition moved into src/anon/unit_001ada38.cpp

u32 YS__LIMIT__get_cost(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z19YS__LIMIT__get_costjjjj");
// 0x001b01b0: definition moved into src/anon/unit_001ada38.cpp

u32 YS__LIMIT__get_cost(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    r4 = *(u32*)((u32)r4 + (s32)(0));
    u32 (*fp_call4_001d3f80)(u32, u32, u32, u32) = func_001d3f80;
    r2 = fp_call4_001d3f80(r4, r5, r6, r7);
    return r2;
}
}  // namespace n001b5858

// 001b5878 (was src/anon/batch_w202.cpp)
namespace n001b5878 {
extern void YS__MISSION_GAUGE__deactivate(u8*) asm("YS__MISSION_GAUGE__deactivate");
void YS_LIMIT_close_gauge(u8* a) asm("_ZN2YS5LIMIT11close_gaugeEv");
/*TARGET 001b5878*/
void YS_LIMIT_close_gauge(u8* a) asm("_ZN2YS5LIMIT11close_gaugeEv");
void YS_LIMIT_close_gauge(u8* a) { u32 f = U1B_LIMIT(a)->gauge.flags_w & 4; u8* p = (u8*)&U1B_LIMIT(a)->gauge; if (f) YS__MISSION_GAUGE__deactivate(p); }
}  // namespace n001b5878

// 001b58a8 (was src/anon/tiny.cpp)
namespace n001b58a8 {
extern u32 ys_limit_instance asm("ys_limit_instance");
/*TARGET 001b58a8*/
// 0x001b0320: definition moved into src/anon/unit_001ada38.cpp

// 001b1e58: moved to src/anon/unit_001b1d20.cpp

u32 func_001b58a8(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_001b58a8jjjj");
// 0x001b0320: definition moved into src/anon/unit_001ada38.cpp

// 001b1e58: moved to src/anon/unit_001b1d20.cpp

u32 func_001b58a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (ys_limit_instance != 0);
}
}  // namespace n001b58a8

// 001b58b8 (was src/anon/batch_w14.cpp)
namespace n001b58b8 {
void obj_list_insert(void*, s32, void*, void*, void*) asm("obj_list_insert");
extern void* ys_limit_instance asm("ys_limit_instance");
/*TARGET 001b58b8*/
void ys_limit_vm_list_insert(void* a, void* b, void* c) asm("ys_limit_vm_list_insert");
void ys_limit_vm_list_insert(void* a, void* b, void* c) {
    obj_list_insert(U1B_LIMIT(ys_limit_instance)->vm, 0, a, b, c);
}
}  // namespace n001b58b8

// 001b58f0 (was src/anon/batch_w2.cpp)
namespace n001b58f0 {
void ryj__PAX__start(void*, u32, u32, u32, u32, u32) asm("ryj__PAX__start");
/*TARGET 001b58f0*/
// 0x001a91f8: definition moved into src/anon/unit_001a9130.cpp

void YS__LIMIT__start_effect(u8* p, u32 a1, u32 a2, u32 a3) asm("YS__LIMIT__start_effect");
// 0x001a91f8: definition moved into src/anon/unit_001a9130.cpp

void YS__LIMIT__start_effect(u8* p, u32 a1, u32 a2, u32 a3) {
    ryj__PAX__start(&U1B_LIMIT(p)->pax, a1, a2, 1, 30000, a3);  // scan_list_by_half
}
}  // namespace n001b58f0

// 001b5918 (was src/anon/auto80_199_queue.cpp)
namespace n001b5918 {
// Starts an animated effect of a Limit attack on `target` via its PAX effect.
/*TARGET 001b5918*/
u32 YS__LIMIT__AnmatrEffect(u32 target, u32 a1, u32 a2, u32 a3) asm("_Z23YS__LIMIT__AnmatrEffectjjjj");
u32 YS__LIMIT__AnmatrEffect(u32 target, u32 a1, u32 a2, u32 a3) {
    u32 result;
    u32 limit = ys_limit_instance;
    u32 pax;
    if (limit == 0) {
        goto ret0;
    }

    pax = (u32)&U1B_LIMIT(limit)->pax;
    if (target == pax) {
        goto callpath;
    }

ret0:
    result = 0;
    goto done;

callpath:
    u32 args[3];
    args[0] = a1;
    args[1] = a2;
    args[2] = a3;
    func_0016cce8((u32)U1B_LIMIT(limit)->vm, 24, args, 3, 0);
    result = 1;
done:
    return result;
}
}  // namespace n001b5918

// 001b5970 (was src/anon/tiny_auto80_queue.cpp)
namespace n001b5970 {
u32 func_0016cce8(...) asm("func_0016cce8");
/*TARGET 001b5970*/
extern u32 ys_limit_instance asm("ys_limit_instance");
// Sends a limit target command to the running limit's script VM for a valid object.
void func_001b5970(u32 objArg, u32 a1) asm("_Z13func_001b5970jj");
void func_001b5970(u32 objArg, u32 a1) {
    u32* d = (u32*)ys_limit_instance;
    if (d == 0) {
        return;
    }
    u32 obj = objArg;
    u32* vtbl = *(u32**)objArg;
    if ((U1B_OBJ(vtbl)->flags_588 & 4) == 0) {
        return;
    }
    func_0016cce8((u32)U1B_LIMIT(d)->vm, 25, obj, a1, 0);
}
}  // namespace n001b5970

// 001b59c0 (was src/anon/tiny_auto80_queue.cpp)
namespace n001b59c0 {
u32 func_0016cce8(...) asm("func_0016cce8");
/*TARGET 001b59c0*/
extern u32 ys_limit_instance asm("ys_limit_instance");
// Sends a limit command (three arguments) to the running limit's script VM, if a limit
// is active.
void func_001b59c0(u32 a0, u32 a1, u32 a2) asm("_Z13func_001b59c0jjj");
void func_001b59c0(u32 a0, u32 a1, u32 a2) {
    u32 t1 = a1;
    u32 t2 = a2;
    u32* p = (u32*)ys_limit_instance;
    if (p != 0) {
        u32 args[3];
        args[0] = a0;
        args[1] = t1;
        args[2] = t2;
        func_0016cce8(p[13], 26, args, 3, 0);
    }
}
}  // namespace n001b59c0

// 001b5a10 (was src/anon/batch_w34.cpp)
namespace n001b5a10 {
s32 func_001b5cb8(u8*) asm("func_001b5cb8");
extern u8* ys_limit_instance asm("ys_limit_instance");
/*TARGET 001b5a10*/
// 0x001a8c78: definition moved into src/anon/unit_001a8618.cpp

// 001ac858: moved to src/anon/unit_001abb28.cpp

// 001b1448: moved to src/yasui/libys/databuff.cpp

void* YS__LIMIT__GetPax(void) asm("YS__LIMIT__GetPax");
// 0x001a8c78: definition moved into src/anon/unit_001a8618.cpp

// 001ac858: moved to src/anon/unit_001abb28.cpp

// 001b1448: moved to src/yasui/libys/databuff.cpp

void* YS__LIMIT__GetPax(void) {
    if (!ys_limit_instance) return 0;
    if (func_001b5cb8(ys_limit_instance)) return U1B_OBJ(U1B_LIMIT(ys_limit_instance)->owner)->pax_80;
    return &U1B_LIMIT(ys_limit_instance)->pax;
}
}  // namespace n001b5a10

// 001b5a60 (was src/anon/tiny_auto80_queue.cpp)
namespace n001b5a60 {
void YS__VOICE__request(...) asm("YS__VOICE__request");
/*TARGET 001b5a60*/
extern u32 ys_limit_instance asm("ys_limit_instance");
// Plays a voice line through the current limit attack's voice player, if any.
void YS__LIMIT__PlayVoice(u32 a0, u32 a1, u32 a2) asm("_Z20YS__LIMIT__PlayVoicejjj");
void YS__LIMIT__PlayVoice(u32 a0, u32 a1, u32 a2) {
    u32 t1 = a0;
    u32 t2 = a1;
    u32* p = (u32*)ys_limit_instance;
    u32 t3 = a2;
    if (p == 0) {
        return;
    }
    u32 q = U1B_LIMIT(p)->field_44;
    if (q == 0) {
        return;
    }
    YS__VOICE__request(q, t1, t2, t3);
}
}  // namespace n001b5a60

// 001b5ab0 (was src/anon/tiny_auto80_queue.cpp)
namespace n001b5ab0 {
u32 func_001b58a8(...) asm("func_001b58a8");
void mission2d_add_count(...) asm("mission2d_add_count");
// Counts a combo hit of the limit for the mission gauge when a limit is running.
/*TARGET 001b5ab0*/
void YS__LIMIT__ComboHit() asm("_Z19YS__LIMIT__ComboHitv");
void YS__LIMIT__ComboHit() {
    if (func_001b58a8() != 0) {
        ((void(*)(u32, u32, f32))mission2d_add_count)((u32)&U1B_LIMIT(ys_limit_instance)->count, 1, 0.0f);
    }
}
}  // namespace n001b5ab0

// 001b5af0 (was src/anon/batch_w9.cpp)
namespace n001b5af0 {
extern u8* ys_limit_instance asm("ys_limit_instance");
/*TARGET 001b5af0*/
// 0x001a1db8: definition moved into src/anon/unit_0019fb70.cpp

// 001b1fc8: moved to src/anon/unit_001b1d20.cpp

u16 YS__LIMIT__GetExecCommand(void) asm("YS__LIMIT__GetExecCommand");
// 0x001a1db8: definition moved into src/anon/unit_0019fb70.cpp

// 001b1fc8: moved to src/anon/unit_001b1d20.cpp

u16 YS__LIMIT__GetExecCommand(void) {
    u8* p = ys_limit_instance;
    if (p == 0 || (U1B_LIMIT(p)->flags_40 & 4)) return 0;
    return U1B_LIMIT(p)->data->command_id;
}
}  // namespace n001b5af0

// 001b5b20 (was src/anon/batch_w92.cpp)
namespace n001b5b20 {
struct C1b5 { u8 pad[384]; s32 f384; u8 pad2[48]; f32 f436; };
void* YS__LIMIT_TABLE__Get(u16) asm("YS__LIMIT_TABLE__Get");
s32 func_001b58a8(void) asm("func_001b58a8");
s32 YS__MUTEX__is_lock(void*, s32) asm("YS__MUTEX__is_lock");
s32 func_001d3f80(void*) asm("func_001d3f80");
s32 to_1bbf80_field28(u16*) asm("to_1bbf80_field28");
// to_1bbf80_field28
s32 YS__SHEET__is_mpdrive(C1b5*) asm("YS__SHEET__is_mpdrive");
void* func_0017df58(s32) asm("func_0017df58");
s32 YS__OBJ__is_exist(void*) asm("YS__OBJ__is_exist");
s32 YS__FRIEND__can_sacrifice_leave(void*) asm("YS__FRIEND__can_sacrifice_leave");
extern u8 ys_mutex_1 asm("ys_mutex_1");
// Returns the status of a Limit command `ev` (usable, locked, no MP, party member not
// available).
/*TARGET 001b5b20*/
s32 YS__LIMIT__GetCommandStatus(u8* self, u16* ev, s32 r) asm("YS__LIMIT__GetCommandStatus");
s32 YS__LIMIT__GetCommandStatus(u8* self, u16* ev, s32 r) {
    void* o = YS__LIMIT_TABLE__Get(ev[0]);
    if (!o) return r;
    if (func_001b58a8()) {
        r = 5;
    } else if (ev[1] == 81 && YS__MUTEX__is_lock(&ys_mutex_1, 0)) {
        r = 5;
    } else if (func_001d3f80(o)) {
        if (((C1b5*)U1B_OBJ(self)->sheet_p)->f436 == 0.0f) r = 5;
    } else {
        s32 n = to_1bbf80_field28(ev);  // to_1bbf80_field28
        if (n > 0) {
            if (YS__SHEET__is_mpdrive((C1b5*)U1B_OBJ(self)->sheet_p)) r = 5;
            else if (((C1b5*)U1B_OBJ(self)->sheet_p)->f384 < n) r = 2;
        }
    }
    if (ev[1] == 707 && r < 4) {
        for (s32 i = 0; i < 2; i++) {
            void* q = func_0017df58(i);
            if (YS__OBJ__is_exist(q) && !YS__FRIEND__can_sacrifice_leave(q)) { r = 5; break; }
        }
    }
    return r;
}
}  // namespace n001b5b20

// 001b5c60 (was src/anon/tiny_wrappers_more.cpp)
namespace n001b5c60 {
u32 YS__MISSION__get_count_warning_se(u32, u32, u32, u32) asm("_Z33YS__MISSION__get_count_warning_sejjjj");
/*TARGET 001b5c60*/
u32 to_1bbf80_field28(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z17to_1bbf80_field28jjjj");
u32 to_1bbf80_field28(u32 u1bWarn, u32 a1, u32 a2, u32 a3) {  // to_1bbf80_field28
    return YS__MISSION__get_count_warning_se(((u32)((YsU1bWarn*)u1bWarn)->field_1c), a1, a2, a3);
}
}  // namespace n001b5c60

// 001b5c78 (was src/anon/batch_w21.cpp)
namespace n001b5c78 {
// to_306698_arg10
void YS__COMBOCOUNTER__reset(void*) asm("YS__COMBOCOUNTER__reset");
void func_001d20a8(void*) asm("func_001d20a8");
u32 YS_LIMIT_reset_hit_counter(u8*) asm("_ZN2YS5LIMIT17reset_hit_counterEv");
/*TARGET 001b5c78*/
// 0x001ae620: definition moved into src/anon/unit_001ada38.cpp

u32 YS_LIMIT_reset_hit_counter(u8* self) asm("_ZN2YS5LIMIT17reset_hit_counterEv");
// 0x001ae620: definition moved into src/anon/unit_001ada38.cpp

u32 YS_LIMIT_reset_hit_counter(u8* self) {
    u8* h = (u8*)&U1B_LIMIT(self)->count;
    u32 n = ((YsLimitCount*)h)->hit_count;
    YS__COMBOCOUNTER__reset(h);
    func_001d20a8(h);
    return n;
}
}  // namespace n001b5c78

// 001b5cb8 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n001b5cb8 {
u32 is_halfword42_zero(u32, u32, u32, u32) asm("_Z18is_halfword42_zerojjjj");
/*TARGET 001b5cb8*/
u32 func_001b5cb8(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_001b5cb8jjjj");
u32 func_001b5cb8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    r4 = *(u32*)((u32)r4 + (s32)(0));
    u32 (*fp_call4_001d4808)(u32, u32, u32, u32) = is_halfword42_zero;
    r2 = fp_call4_001d4808(r4, r5, r6, r7);
    return r2;
}
}  // namespace n001b5cb8

// 001b5cd8 (was gap, never written) (C2 copy of 0x1b5ce8)
namespace n001b5cd8 {
// Fills a change-in record with an object and two values.
void func_001b5cd8(YsChangeIn* a0, u32 a1, u32 a2, u32 a3) asm("func_001b5cd8");
void func_001b5cd8(YsChangeIn* changeIn, u32 a1, u32 obj, u32 a3) {
    changeIn->field_0 = a1;
    changeIn->obj = obj;
    changeIn->field_8 = a3;
}
}


// 001b5ce8 (was src/anon/tiny_auto80.cpp)
namespace n001b5ce8 {
/*TARGET 001b5ce8*/
// 0x0019f480: definition moved into src/anon/unit_0019ee80.cpp

// 001ac6a0: moved to src/anon/unit_001abb28.cpp

void YS__CHANGEIN__CHANGEIN(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22YS__CHANGEIN__CHANGEINjjjj");
// 0x0019f480: definition moved into src/anon/unit_0019ee80.cpp

// 001ac6a0: moved to src/anon/unit_001abb28.cpp

void YS__CHANGEIN__CHANGEIN(u32 changeInArg, u32 a1, u32 a2, u32 a3) {
    u32 changeIn = changeInArg, r5 = a1, r6 = a2, r7 = a3;
    ((YsChangeIn*)changeIn)->field_0 = r5;
    ((YsChangeIn*)changeIn)->obj = r6;
    ((YsChangeIn*)changeIn)->field_8 = r7;
}
}  // namespace n001b5ce8

// 4-char id (retail 0x36da94-0x36da9f)
extern "C" const u32 D_0036da94 = 0;
extern "C" const char str_tag_comd[8] __attribute__((aligned(4))) = "comd";

// 001b5cf8 (was src/anon/batch_w298.cpp)
namespace n001b5cf8 {
#define QCOPY298(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QV298 {
    f32 x, y, z, w;
    QV298() {}
    QV298(const QV298& o) { QCOPY298(this, &o); }
    QV298& operator=(const QV298& o) { if (this != &o) QCOPY298(this, &o); return *this; }
} __attribute__((aligned(16)));
struct O5cf8 { s32 f0; u8* p4; s32 f8; };
// 0022a3d0: moved to src/sasa/musical_input.cpp (linked unit)

s32 func_0016a070(u8*) asm("func_0016a070");
QV298* YS__OBJ__get_pos(u8*) asm("YS__OBJ__get_pos");
// obj_get_attach_or_alt
void YS__CACHE_BUFF__RemoveByPriority(s32) asm("YS__CACHE_BUFF__RemoveByPriority");
void func_001afb80(void*, s32, s32, s32) asm("func_001afb80");
void YS__OBJENTRY__ReadRequest(s32, s32, s32) asm("YS__OBJENTRY__ReadRequest");
void func_00170888(void*) asm("func_00170888");
void YS__SACRIFICE__WaitStable(void*) asm("YS__SACRIFICE__WaitStable");
s32 YS__FRIEND__AppearNearPlayer(s32, QV298*, f32, f32, f32) asm("YS__FRIEND__AppearNearPlayer");
void func_001617d8(void) asm("func_001617d8");
void YS__FADE__start(u8*, f32, f32, f32) asm("YS__FADE__start");
s32 YS__OBJ__is_valid(u8*) asm("YS__OBJ__is_valid");
// list_contains_ptr
void func_00102448(void*, s32) asm("func_00102448");
// Runs the form change (drive) in step: fades, swaps the player's model files through
// the cache buffer and starts the new form. Returns nonzero when done.
/*TARGET 001b5cf8*/
s32 YS__CHANGEIN__exec(O5cf8* o, void* a1) asm("YS__CHANGEIN__exec");
s32 YS__CHANGEIN__exec(O5cf8* o, void* a1)
{
    s32 s5 = -1;
    s32 s6 = func_0016a070(o->p4);
    s32 id = ((s32 (*)(u8*))(*(void***)o->p4)[15])(o->p4);
    s32 s4 = U1B_OBJ(o->p4)->objdata_bar_s;
    switch (id) {
    case 2410: s5 = 5; break;
    case 2420: s5 = 6; break;
    }
    QV298 pos;
    pos = *YS__OBJ__get_pos(o->p4);  // obj_get_attach_or_alt
    switch (o->f0) {
    case 0: {
        u8* p = o->p4;
        if (!(U1B_OBJ(p)->flags_7f8 & 0x10)) { f32 c = 8.0f; YS__FADE__start(U1B_OBJ(p)->fade_82c_bytes, 1.0f, 0.0f, c); }
        U1B_OBJ(p)->flags_7f8 |= 0x10;
        while (YS__OBJ__is_valid(o->p4)) func_00102448(a1, 0);  // list_contains_ptr
        func_00102448(a1, 1);
        break;
    }
    case 1:
        ((void (*)(u8*))(*(void***)o->p4)[36])(o->p4);
        break;
    }
    YS__CACHE_BUFF__RemoveByPriority(id);
    YS__CACHE_BUFF__RemoveByPriority(id + 1);
    YS__CACHE_BUFF__RemoveByPriority(id + 2);
    func_001afb80(a1, s4, s6, o->f8);
    YS__OBJENTRY__ReadRequest(o->f8, id, s5);
    func_00170888(a1);
    YS__SACRIFICE__WaitStable(a1);
    s32 r = YS__FRIEND__AppearNearPlayer(o->f8, &pos, 100.0f, 200.0f, 300.0f);
    if (o->f0 == 1) func_001617d8();
    return r;
}
}  // namespace n001b5cf8

// 001b5ef0 (was src/anon/batch_wcx2.cpp)
namespace n001b5ef0 {
// 0x00197318: definition moved into src/anon/unit_00195d00.cpp

// ---- 001b5ef0
extern u32 ys_task_manager asm("ys_task_manager");
union UDf_001b5ef0 { u8* p; void (*f)(); u32 i; };
extern UDf_001b5ef0 ys_changein_thread asm("ys_changein_thread");
extern u8 ys_mutex_1[] asm("ys_mutex_1");
void YS__CHANGEIN__Thread() asm("YS__CHANGEIN__Thread");
void func_001b5fe0() asm("func_001b5fe0");
u8* TASK_MANAGER__create_thread(u32, u32, u32, void (*)(), u32) asm("TASK_MANAGER__create_thread");
void func_001c8d80(u8*, u32) asm("func_001c8d80");
// Starts the form change in thread and sets its end handler.
/*TARGET 001b5ef0*/
void YS__CHANGEIN__Start(u8* p) asm("YS__CHANGEIN__Start");
void YS__CHANGEIN__Start(u8* p) {
    u8* t = TASK_MANAGER__create_thread(ys_task_manager, 0, 2, YS__CHANGEIN__Thread, 8192);
    ((TASK*)t)->arg = p;
    ((TASK*)t)->finalizer_fn = func_001b5fe0;
    ys_changein_thread.p = t;
    func_001c8d80(ys_mutex_1, 2);
    U1B_OBJ(p)->flags_108 |= 0x100;
}
}  // namespace n001b5ef0

// 001b5f68 (was src/anon/auto80_199_queue.cpp)
namespace n001b5f68 {
// Task that runs a character change-in (party member swap in): builds the change object,
// runs it and sends a message to the new object.
/*TARGET 001b5f68*/
void YS__CHANGEIN__Thread(u32 a0) asm("_Z20YS__CHANGEIN__Threadj");
void YS__CHANGEIN__Thread(u32 task) {
    u32 taskSaved = task;
    u32 arg = (u32)((TASK*)task)->arg;
    u32 stack_buf[4];

    u32 a3 = func_0017df70(3);
    YS__CHANGEIN__CHANGEIN(stack_buf, 0, arg, a3);

    ((TASK*)taskSaved)->work = func_0016a070(arg);

    u32 obj = YS__CHANGEIN__exec(stack_buf, taskSaved);
    VirtCall fn = (*(VirtCall**)obj)[21];
    fn(obj, 17, 0);
}
}  // namespace n001b5f68

// 001b5fe0 (was src/anon/auto80_199_queue.cpp)
namespace n001b5fe0 {
// Form change end handler: puts the party member back at the end of the list and ends
// the voice read.
/*TARGET 001b5fe0*/
void func_001b5fe0(u32 a0) asm("_Z13func_001b5fe0j");
void func_001b5fe0(u32 taskArg) {
    TASK* task = (TASK*)taskArg;
    u32 v0 = func_001a8bd0(-1);
    party_move_member_to_last(v0, task->work);
    YS__VOICE__ReadEnd();
    func_001c8d98((u32)&ys_mutex_1, 2);
    ys_changein_thread = 0;
}
}  // namespace n001b5fe0

// 001b6038 (was src/anon/auto200_999.cpp)
namespace n001b6038 {
extern u8 ys_changein_thread asm("ys_changein_thread");
extern u8 ys_task_manager asm("ys_task_manager");
void to_1025f8(u32, u32) asm("_Z9to_1025f8jj");
/*TARGET 001b6038*/
// 0x001d5698: definition moved into src/anon/unit_001d4f40.cpp

void YS__CHANGEIN__Stop() asm("_Z18YS__CHANGEIN__Stopv");
// 0x001d5698: definition moved into src/anon/unit_001d4f40.cpp

void YS__CHANGEIN__Stop() {
    u32 handle = *(u32 *)&ys_changein_thread;
    if (handle == 0) {
        return;
    }
    to_1025f8(*(u32 *)&ys_task_manager, handle);  // to_1025f8
}
}  // namespace n001b6038

// 001b6070 (was src/anon/batch_w47.cpp)
namespace n001b6070 {
// 0x001aa728: definition moved into src/anon/unit_001a9130.cpp

s32 func_001b58a8(void) asm("func_001b58a8");
u32 func_001a8bd0(s32) asm("func_001a8bd0");
s32 get_bits5_at(u32, s32) asm("get_bits5_at");
// get_bits5_at
s32 YS__MUTEX__is_lock(void*, s32) asm("YS__MUTEX__is_lock");
extern u8 ys_mutex_1[] asm("ys_mutex_1");
// Returns whether a form change can start now (not blocked, not in a special state, mutex free).
/*TARGET 001b6070*/
s32 YS__CHANGEIN__CanExec(void) asm("YS__CHANGEIN__CanExec");
s32 YS__CHANGEIN__CanExec(void) {
    if (func_001b58a8()) return 0;
    s32 r = 0;
    if (get_bits5_at(func_001a8bd0(-1), 3) != 18) r = YS__MUTEX__is_lock(ys_mutex_1, 0) == 0;
    return r;
}
}  // namespace n001b6070

// 001b60e0 (was src/anon/batch_w8021_nsa.cpp)
namespace n001b60e0 {
extern W8021T* ys_changeform_instance asm("ys_changeform_instance");
extern u32 ys_task_manager asm("ys_task_manager");
extern u8 ys_mutex_1[] asm("ys_mutex_1");
void YS__CHANGEFORM__End(void) asm("YS__CHANGEFORM__End");
s32 YS__SHEET__AllocPart(s32, s32) asm("YS__SHEET__AllocPart");
s32 func_001d1438(s32) asm("func_001d1438");
s32 YS__OBJ__is_jump(W8021Owner*) asm("YS__OBJ__is_jump");
void func_001c8d80(void*, s32) asm("func_001c8d80");
W8021Obj* TASK_MANAGER__create_thread(u32, u32, u32, void*, s32) asm("TASK_MANAGER__create_thread");
void func_00102788(u32, u32, u32, void*) asm("func_00102788");
void func_001b6ca8(void) asm("func_001b6ca8");
void func_001b6cc8(void) asm("func_001b6cc8");
void func_001b6a50(void) asm("func_001b6a50");
static inline __attribute__((always_inline)) bool ok(s32 id) { return id != 0 && id < 7; }
static inline __attribute__((always_inline)) bool isA(u32 f) {
    bool r = false;
    if (f & 0x20) goto yes;
    if (f & 0x1000000) goto yes;
    goto no;
yes: r = true;
no: return r;
}
static inline __attribute__((always_inline)) bool isB(u32 f) {
    bool r = false;
    if (isA(f)) goto yes;
    if (f & 0x40) goto yes;
    goto no;
yes: r = true;
no: return r;
}
// Constructor of a Drive form change for owner `o` to form `id`: allocates the form's
// sheet parts, sets the flags and creates the form change thread.
/*TARGET 001b60e0*/
void YS__CHANGEFORM__CHANGEFORM(W8021T* t, W8021Owner* o, s32 id, s32 x) asm("YS__CHANGEFORM__CHANGEFORM");
void YS__CHANGEFORM__CHANGEFORM(W8021T* t, W8021Owner* o, s32 id, s32 x) {
    t->owner = o;
    t->id = id;
    t->x = x;
    *(u32*)&t->flags = 0;  /* cast store: the plain field form makes gcc reorder the stores */
    t->f10 = 0;
    t->f14 = 0;
    t->f1c = 0;
    if (ys_changeform_instance) YS__CHANGEFORM__End();
    ys_changeform_instance = t;
    if (ok(id)) t->f14 = YS__SHEET__AllocPart(1, -1);
    if (t->x == 0) t->x = func_001d1438(t->id);
    if (YS__OBJ__is_jump(t->owner)) {
        W8021Owner* ow = t->owner;
        t->flags |= 1;
        if (!isB(ow->f160)) {
            u32 g = ow->p0c->f8;
            if (g & 0x40) goto out;
            if (g & 0x4000) goto out;
            t->flags |= 2;
        }
    }
out:
    func_001c8d80(ys_mutex_1, 1);
    t->f18 = TASK_MANAGER__create_thread(ys_task_manager, 0, 1, (void*)func_001b6ca8, 0x2000);
    t->f18->back = t;
    t->f18->cb = (void*)func_001b6cc8;
    if (t->f14) func_00102788(ys_task_manager, 0, 1, (void*)func_001b6a50);
}
}  // namespace n001b60e0

// 001b6298 (was src/anon/batch_w8021_nsa.cpp)
namespace n001b6298 {
extern W8021T* ys_changeform_instance asm("ys_changeform_instance");
extern u32 ys_task_manager asm("ys_task_manager");
extern u8 ys_mutex_1[] asm("ys_mutex_1");
void YS__CHANGEFORM__End(void) asm("YS__CHANGEFORM__End");
s32 YS__SHEET__AllocPart(s32, s32) asm("YS__SHEET__AllocPart");
s32 func_001d1438(s32) asm("func_001d1438");
s32 YS__OBJ__is_jump(W8021Owner*) asm("YS__OBJ__is_jump");
void func_001c8d80(void*, s32) asm("func_001c8d80");
W8021Obj* TASK_MANAGER__create_thread(u32, u32, u32, void*, s32) asm("TASK_MANAGER__create_thread");
void func_00102788(u32, u32, u32, void*) asm("func_00102788");
void func_001b6ca8(void) asm("func_001b6ca8");
void func_001b6cc8(void) asm("func_001b6cc8");
void func_001b6a50(void) asm("func_001b6a50");
static inline __attribute__((always_inline)) bool ok(s32 id) { return id != 0 && id < 7; }
static inline __attribute__((always_inline)) bool isA(u32 f) {
    bool r = false;
    if (f & 0x20) goto yes;
    if (f & 0x1000000) goto yes;
    goto no;
yes: r = true;
no: return r;
}
static inline __attribute__((always_inline)) bool isB(u32 f) {
    bool r = false;
    if (isA(f)) goto yes;
    if (f & 0x40) goto yes;
    goto no;
yes: r = true;
no: return r;
}
void YS__CHANGEFORM__begin(W8021T* t, W8021Owner* o, s32 id, s32 x) asm("_Z21YS__CHANGEFORM__beginjjjj");
// Starts a Drive form change for owner `o` to form `id`: allocates the form's sheet
// parts, sets the flags (also when jumping) and creates the form change thread.
/*TARGET 001b6298*/
void YS__CHANGEFORM__begin(W8021T* t, W8021Owner* o, s32 id, s32 x) asm("_Z21YS__CHANGEFORM__beginjjjj");
void YS__CHANGEFORM__begin(W8021T* t, W8021Owner* o, s32 id, s32 x) {
    t->owner = o;
    t->id = id;
    t->x = x;
    *(u32*)&t->flags = 0;  /* cast store: the plain field form makes gcc reorder the stores */
    t->f10 = 0;
    t->f14 = 0;
    t->f1c = 0;
    if (ys_changeform_instance) YS__CHANGEFORM__End();
    ys_changeform_instance = t;
    if (ok(id)) t->f14 = YS__SHEET__AllocPart(1, -1);
    if (t->x == 0) t->x = func_001d1438(t->id);
    if (YS__OBJ__is_jump(t->owner)) {
        W8021Owner* ow = t->owner;
        t->flags |= 1;
        if (!isB(ow->f160)) {
            u32 g = ow->p0c->f8;
            if (g & 0x40) goto out;
            if (g & 0x4000) goto out;
            t->flags |= 2;
        }
    }
out:
    func_001c8d80(ys_mutex_1, 1);
    t->f18 = TASK_MANAGER__create_thread(ys_task_manager, 0, 1, (void*)func_001b6ca8, 0x2000);
    t->f18->back = t;
    t->f18->cb = (void*)func_001b6cc8;
    if (t->f14) func_00102788(ys_task_manager, 0, 1, (void*)func_001b6a50);
}
}  // namespace n001b6298

// 001b6450 (was src/anon/auto80_199_queue.cpp)
namespace n001b6450 {
// Ends a Drive form change: removes the form's light and blur, returns sacrificed party
// members and destroys the change-form object `changeForm`.
/*TARGET 001b6450*/
void YS__CHANGEFORM__release(u32 a0) asm("_Z23YS__CHANGEFORM__releasej");
void YS__CHANGEFORM__release(u32 changeForm) {
    u32 self = changeForm;
    u32 p = ((YsChangeForm*)changeForm)->light;
    if (p != 0) {
        YS__LIGHT__destroy(p);  // alloc_from_pool_magic_b
        ((YsChangeForm*)self)->light = 0;
    }

    YS__BLUR__stop((u32)&ys_blur_work);
    YS__CHANGEFORM__dtor(self);

    if (((YsChangeForm*)self)->field_1c != 0) {
        YS__SACRIFICE__return_all();
    }
    func_001c8d98((u32)&ys_mutex_1, 1);

    u32 mutex = (u32)&D_00351eb8;
    if ((((YsChangeForm*)self)->flags & 8) == 0) {
        u32 locked = YS__MUTEX__is_lock(mutex, 0);
        if (locked != 0) {
            func_001c8d98(mutex, 0);
        }
    }

    u32 t6 = ys_changeform_instance;
    if ((t6 ^ self) == 0) {
        t6 = 0;
    }
    ys_changeform_instance = t6;
}
}  // namespace n001b6450

// 001b6518 (was src/anon/auto80_199_queue.cpp)
namespace n001b6518 {
// Cleans up after a form change: destroys its light and blur, returns sacrificed members
// and frees the form change object.
/*TARGET 001b6518*/
void YS__CHANGEFORM__cleanup(u32 a0) asm("_Z23YS__CHANGEFORM__cleanupj");
void YS__CHANGEFORM__cleanup(u32 changeForm) {
    u32 s0 = changeForm;
    u32 p = ((YsChangeForm*)changeForm)->light;
    if (p != 0) {
        YS__LIGHT__destroy(p);  // alloc_from_pool_magic_b
        ((YsChangeForm*)s0)->light = 0;
    }

    YS__BLUR__stop((u32)&ys_blur_work);
    YS__CHANGEFORM__dtor(s0);

    if (((YsChangeForm*)s0)->field_1c != 0) {
        YS__SACRIFICE__return_all();
    }
    func_001c8d98((u32)&ys_mutex_1, 1);

    u32 s1 = (u32)&D_00351eb8;
    if ((((YsChangeForm*)s0)->flags & 8) == 0) {
        u32 v0 = YS__MUTEX__is_lock(s1, 0);
        if (v0 != 0) {
            func_001c8d98(s1, 0);
        }
    }

    u32 t6 = ys_changeform_instance;
    if ((t6 ^ s0) == 0) {
        t6 = 0;
    }
    ys_changeform_instance = t6;
}
}  // namespace n001b6518

