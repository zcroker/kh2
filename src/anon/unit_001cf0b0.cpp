/*
 * System overview: special playable characters Mickey and NMPLAYER.
 * What it does in the game: Mickey as a temporary player (appear request, start, commands, the
 * Elixir-style recovery) and NMPLAYER, a player type with a lamp and a gun action (probably used
 * in special missions, with mission checks deciding which actions are allowed).
 * Main classes: YS::MICKEY (ctor, ReadRequest, Start, IsExist, _OVR_pre_exec,
 * _OVR_exec_command_player, recov_elixir); YS::NMPLAYER (ctor, set_param, set_lamp,
 * _OVR_exec_command_player); YS::ACTION_NMGUN::control; YS::SORA ctor.
 * Globals: player work at 0x351eb8/0x351ec0.
 * Connections: YS::COMMAND_MENU, YS::INTERVAL_INFO, YS::LOCKON, YS::DAMAGE (hitback),
 * YS::ACTION_LIGHTCYCLE (light cycle checks), game over screen.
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
#include "unit_001cf0b0_obj.h"

#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")

// ---- 001cefb0 (was whole asm, never written in C): message handler (motion per message id, base handler for the rest).
// Each case calls play then returns push (sibcall); 403/410 pass a local 0.0f (kept in $f20); the base call
// result goes through r (initialised from m) so it stays a jal, like 0x1d1190.
namespace n001cefb0 {
struct Msg1cefb0 { u16 f0; u16 id; };
struct Obj1cefb0 { u8 pad[320]; u8 motion[16]; };
u32 float2608_negative(Obj1cefb0*) asm("_Z18float2608_negativePh");
s32 YS__PLAYER__exec_reaction_command(Obj1cefb0*, Msg1cefb0*) asm("YS__PLAYER__exec_reaction_command");
void YS__MOTION__start_2(void*, s32, f32, f32) asm("YS__MOTION__start_2");
s32 func_0017f5e0(void*, s32, f32, f32, void*) asm("_ZN2YS6MOTION4pushEiffPFvPNS_3OBJEE");

// Message handler (probably Mickey's): messages 401, 402, 403 and 410 start a reaction motion
// (401/402 pick one of two by the sign of a field) and return func_0017f5e0's result; other
// messages go to the normal reaction command.
s32 func_001cefb0(Obj1cefb0* o, Msg1cefb0* m) asm("func_001cefb0");
s32 func_001cefb0(Obj1cefb0* o, Msg1cefb0* m)
{
    s32 r = (s32)m;
    switch (m->id) {
    case 401: if (float2608_negative(o)) { YS__MOTION__start_2(o->motion, 181, 0.0f, 0.0f); } else { YS__MOTION__start_2(o->motion, 184, 0.0f, 0.0f); } return func_0017f5e0(o->motion, 0, 0.0f, 0.0f, 0);
    default: r = YS__PLAYER__exec_reaction_command(o, m); break;
    case 402: if (float2608_negative(o)) { YS__MOTION__start_2(o->motion, 187, 0.0f, 0.0f); } else { YS__MOTION__start_2(o->motion, 188, 0.0f, 0.0f); } return func_0017f5e0(o->motion, 0, 0.0f, 0.0f, 0);
    case 403: { f32 f = 0.0f; YS__MOTION__start_2(o->motion, 189, f, 0.0f); return func_0017f5e0(o->motion, 0, 0.0f, 0.0f, 0); }
    case 410: { f32 f = 0.0f; YS__MOTION__start_2(o->motion, 190, f, 0.0f); return func_0017f5e0(o->motion, 0, 0.0f, 0.0f, 0); }
    }
    return r;
}
}  // namespace n001cefb0

// ---- 001cf0b0 from src/anon/tiny_auto80_queue.cpp
namespace n001cf0b0 {
// Mickey: returns 1 when the move input points left (negative x).
u32 float2608_negative(u8* a0) asm("_Z18float2608_negativePh");
u32 float2608_negative(u8* a0) {
    Ys1cfCommand* command = U1CF_PL(a0)->command;
    f32 f0 = 0.0f;
    f32 f1 = command->move_vec[0];
    if (f1 < f0) {
        return 1;
    }
    return 0;
}
}  // namespace n001cf0b0

// ---- 001cf0d8 from src/anon/batch_w2046_nsa.cpp
namespace n001cf0d8 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct V {
    f32 x, y, z, w;
    V() {}
    V(const V& o) { QCOPY(this, &o); }
    V& operator=(const V& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
static inline V Cross(const V& a, const V& b)
{
    V r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf3, $vf0, $vf0\n\tvopmula.xyz ACC, $vf1, $vf2\n\tvopmsub.xyz $vf3, $vf2, $vf1\n\tsqc2 $vf3, 0(%0)\n\t.set reorder"
                 : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
struct Mot { u8 pad[0x14]; s32 id; };
struct Info { u8 pad[0x2b]; u8 kind; };
struct Tgt { V v; u8 pad[0x10]; Info* info; };
struct Self {
    u8 pad[0x140];
    Mot mot;                            
    u8 pad2[0x58c - 0x158];
    u32 flags;                          
    u8 pad3[0xb6c - 0x590];
    s32 party;                          
};
void mo488_w2046(Mot*, s32, f32, f32) asm("_Z19YS__MOTION__start_2iiff");
void mopush_w2046(Mot*, s32, f32, f32, void*) asm("_ZN2YS6MOTION4pushEiffPFvPNS_3OBJEE");
void ct186a90_w2046(Self*, V*, f32) asm("_Z23YS__BTLOBJ__set_hitbackjjjj");
s32 ct19ba60_w2046(s32) asm("_Z17YS__OBJ__is_existjjjj");
void f16ac38_w2046(s32, s32, s32, s32, s32) asm("_Z18YS__OBJ__start_paxjjjjjjjj");
extern "C" s32 D_0036e318 asm("D_0036e318");
extern "C" s32 D_0036e31c asm("D_0036e31c");
static inline __attribute__((always_inline)) s32 motIdB(Mot* m) { if (m->id == 189) return D_0036e318; return D_0036e31c; }
V YS__OBJ__get_dir(Self*) asm("YS__OBJ__get_dir");
V YS__MATH__VectorRotY(const V&, f32) asm("YS__MATH__VectorRotY");
f32 YS__DAMAGE__get_hitback(Tgt*) asm("YS__DAMAGE__get_hitback");
// Damage reaction of a temporary player (such as Mickey): turns him from the attack
// direction and starts the hit-back motion.
void YS__TRPLAYER__ExecDamageReaction(Self* self, Tgt* t) asm("YS__TRPLAYER__ExecDamageReaction");
void YS__TRPLAYER__ExecDamageReaction(Self* self, Tgt* t)
{
    V n;
    V d;
    n = Cross(YS__OBJ__get_dir(self), t->v);
    switch (t->info->kind) {
    case 0:
        mo488_w2046(&self->mot, 30, 0.0f, 0.0f);
        mopush_w2046(&self->mot, 0, 0.0f, 0.0f, 0);
        break;
    case 1: {
        s32 id = motIdB(&self->mot);
        Mot* m = &self->mot;
        f32 k;
        if (0.0f < n.y) {
            k = 1.5707964f;
            mo488_w2046(m, 32, 0.0f, 0.0f);
            id++;
        } else {
            k = -1.5707964f;
            mo488_w2046(m, 31, 0.0f, 0.0f);
        }
        d = YS__MATH__VectorRotY(YS__OBJ__get_dir(self), k);
        ct186a90_w2046(self, &d, YS__DAMAGE__get_hitback(t));
        if (self->flags & 4) {
            if (ct19ba60_w2046(self->party)) {
                f16ac38_w2046(self->party, id, 1, 0, 0);
            }
        }
        mopush_w2046(m, 0, 0.0f, 0.0f, 0);
        break;
    }
    case 2:
        mo488_w2046(&self->mot, 16, 0.0f, 0.0f);
        mopush_w2046(&self->mot, 0, 0.0f, 0.0f, 0);
        break;
    case 3:
        if (0.0f < n.y) mo488_w2046(&self->mot, 33, 0.0f, 0.0f);
        else mo488_w2046(&self->mot, 34, 0.0f, 0.0f);
        mopush_w2046(&self->mot, 0, 0.0f, 0.0f, 0);
        break;
    }
}
}  // namespace n001cf0d8

// ---- 001cf320 from src/anon/batch_w1965.cpp
namespace n001cf320 {
#define W1965aQCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct W1965aV {
    f32 x, y, z, w;
    W1965aV() {}
    W1965aV(const W1965aV& o) { W1965aQCOPY(this, &o); }
    W1965aV& operator=(const W1965aV& o) { if (this != &o) W1965aQCOPY(this, &o); return *this; }
    W1965aV operator-(const W1965aV& b) const {
        W1965aV r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
} __attribute__((aligned(16)));
static inline W1965aV W1965aCross(const W1965aV& a, const W1965aV& b)
{
    W1965aV r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf3, $vf0, $vf0\n\tvopmula.xyz ACC, $vf1, $vf2\n\tvopmsub.xyz $vf3, $vf2, $vf1\n\tsqc2 $vf3, 0(%0)\n\t.set reorder"
                 : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline f32 W1965aNormalize(W1965aV* v)
{
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
                 : "=f"(r) : "r"(v) : "$8", "memory");
    return r;
}
struct W1965aTgt { u8 pad[12]; u8* obj; };
W1965aV* YS__OBJ__get_pos(u8*) asm("YS__OBJ__get_pos");
W1965aV YS__OBJ__get_dir(u8*) asm("YS__OBJ__get_dir");
W1965aV YS__MATH__VectorRotY(const W1965aV&, f32) asm("YS__MATH__VectorRotY");
s32 YS__ATTACK__is_guard(W1965aTgt*) asm("YS__ATTACK__is_guard");
void YS__BTLOBJ__set_hitback(u8*, W1965aV*, f32) asm("YS__BTLOBJ__set_hitback");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");
void func_0017f5e0(u8*, s32, s32, f32, f32) asm("func_0017f5e0");
// Temporary player reflect: knocks the player back sideways from target `t` (harder if
// `t` guards) and plays side reflect motion 140 or 141.
void YS__TRPLAYER__ExecReflect(u8* o, s32 a1, W1965aTgt* t) asm("YS__TRPLAYER__ExecReflect");
void YS__TRPLAYER__ExecReflect(u8* o, s32 a1, W1965aTgt* t)
{
    f32 spd = 100.0f;
    W1965aV c;
    W1965aV n;
    n = *YS__OBJ__get_pos(t->obj) - *YS__OBJ__get_pos(o);
    W1965aNormalize(&n);
    c = W1965aCross(YS__OBJ__get_dir(o), n);
    s32 id;
    f32 ang;
    if (c.y < 0.0f) { id = 140; ang = 1.5707964f; }
    else { id = 141; ang = -1.5707964f; }
    n = YS__MATH__VectorRotY(YS__OBJ__get_dir(o), ang);
    if (YS__ATTACK__is_guard(t)) spd = 2000.0f;
    YS__BTLOBJ__set_hitback(o, &n, spd);
    YS__MOTION__start_2((u8*)&U1CF_PL(o)->motion, id, 0.0f, 0.0f);
    func_0017f5e0((u8*)&U1CF_PL(o)->motion, 0, 0, 0.0f, 0.0f);
}
}  // namespace n001cf320
// read as globals by 0x1cf0d8 (two motion ids)
extern "C++" const s32 R_0036e318 asm("D_0036e318") = 1;
extern "C++" const s32 R_0036e31c asm("D_0036e31c") = 10;

// ---- 001cf4f8 gap (never-written function)
namespace g001cf4f8 {
void YS__PLAYER___OVR__dead(u8*) asm("YS__PLAYER___OVR__dead");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");
extern u32 ys_status_flags asm("ys_status_flags");
void YS__SIGNAL__Call(s32, s32) asm("YS__SIGNAL__Call");
void gameover_create(u8*, s32) asm("gameover_create");
// Mickey death handler: runs the normal death, plays the fall motion, and starts game over unless a flag is set
// (then signals instead).
void func_001cf4f8(u8* p) asm("func_001cf4f8");
void func_001cf4f8(u8* p) {
    YS__PLAYER___OVR__dead(p);
    YS__MOTION__start_2((u8*)&U1CF_PL(p)->motion, 30, 0.0f, 0.0f);
    if (!(ys_status_flags & 0x20000)) gameover_create(p, 0);
    else YS__SIGNAL__Call(90, 0);
}
}  // namespace g001cf4f8

// ---- 001cf560 from src/anon/batch_w26.cpp
namespace n001cf560 {
inline void* operator new(unsigned int, void* p) { return p; }
s32 YS__ACTION_LIGHTCYCLE__IsRun(void*) asm("YS__ACTION_LIGHTCYCLE__IsRun");
// Returns 1 if the light cycle is running (run action or motion 44).
s32 lightcycle_player_is_running(u8* o) asm("lightcycle_player_is_running");
s32 lightcycle_player_is_running(u8* o) {
    s32 r = 0;
    if (YS__ACTION_LIGHTCYCLE__IsRun(o) || U1CF_PL(o)->motion_id == 44) r = 1;
    return r;
}
}  // namespace n001cf560

// ---- 001cf5b0 from src/anon/match_001cf5b0_nsa.cpp
// shared by the functions below (was copied into each namespace)
struct W1807V4s;
struct W1807Cam;
struct Vq;
struct VecD;
struct VA14;
struct NoTail;
struct W1807V4s { f32 x, y, z, w; void set(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; } };
struct W1807Cam { u32 vt; u8 pad[2924]; W1807V4s a; W1807V4s b; f32 r0, r1, r2, r3; u32 z0, z1; };
struct Vq { f32 x, y, z, w; Vq& operator=(const Vq& s) { if (this != &s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&s) : "$8", "memory"); return *this; } } __attribute__((aligned(16)));
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));
struct VA14 {
    f32 x, y, z, w;
    VA14& operator=(const VA14& s) { if (this != &s) QCOPY(this, &s); return *this; }
} __attribute__((aligned(16)));
struct NoTail { ~NoTail() {} };

namespace n001cf5b0 {
void YS__PLAYER__ctor_b(void*, u32, s32, u32, u32) asm("YS__PLAYER__ctor_b");
void func_00158a90(void*) asm("func_00158a90");
extern u8 ys_nmplayer_vtable[] asm("ys_nmplayer_vtable");
// Mickey as player base constructor: sets the base player, vtable and his camera
// settings.
void YS__NMPLAYER__NMPLAYER_base(W1807Cam* p, u32 a1, u32 a2, u32 a3) asm("YS__NMPLAYER__NMPLAYER_base");
void YS__NMPLAYER__NMPLAYER_base(W1807Cam* p, u32 a1, u32 a2, u32 a3) {
    YS__PLAYER__ctor_b(p, a1, 11, a2, a3);
    p->vt = (u32)ys_nmplayer_vtable;
    p->a.set(0.0f, -200.0f, 200.0f, 1.0f);
    p->b.set(0.0f, 0.0f, -100.0f, 1.0f);
    p->r0 = 0.05235987529158592f; p->r1 = 0.7853981256484985f; p->r2 = 0.01745329238474369f; p->r3 = 0.2617993652820587f;
    p->z0 = 0; p->z1 = 0;
    func_00158a90(p);
}
}  // namespace n001cf5b0

// ---- 001cf698 from src/anon/match_001cf698_nsa.cpp
namespace n001cf698 {
void YS__PLAYER__ctor_b(void*, u32, s32, u32, u32) asm("YS__PLAYER__ctor_b");
void func_00158a90(void*) asm("func_00158a90");
extern u8 ys_nmplayer_vtable[] asm("ys_nmplayer_vtable");
// Mickey as player constructor: sets the base player, vtable and his camera settings.
void YS__NMPLAYER__NMPLAYER(W1807Cam* p, u32 a1, u32 a2, u32 a3) asm("YS__NMPLAYER__NMPLAYER");
void YS__NMPLAYER__NMPLAYER(W1807Cam* p, u32 a1, u32 a2, u32 a3) {
    YS__PLAYER__ctor_b(p, a1, 11, a2, a3);
    p->vt = (u32)ys_nmplayer_vtable;
    p->a.set(0.0f, -200.0f, 200.0f, 1.0f);
    p->b.set(0.0f, 0.0f, -100.0f, 1.0f);
    p->r0 = 0.05235987529158592f; p->r1 = 0.7853981256484985f; p->r2 = 0.01745329238474369f; p->r3 = 0.2617993652820587f;
    p->z0 = 0; p->z1 = 0;
    func_00158a90(p);
}
}  // namespace n001cf698

// ---- 001cf780 gap (never-written function)
namespace g001cf780 {
static inline void VZero(void* p) { asm volatile("vsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(p) : "memory"); }
void func_001780d8(u8*) asm("func_001780d8");
void func_00198860(u8*, s32) asm("func_00198860");
void func_0017a7d8(u8*) asm("func_0017a7d8");
void func_0016bd60(u8*, s32) asm("func_0016bd60");
void YS__OBJ__set_xyzrot(u8*, Vq*) asm("YS__OBJ__set_xyzrot");
// Mickey: resets his state and sets his rotation to zero.
void func_001cf780(u8* p) asm("func_001cf780");
void func_001cf780(u8* p) {
    func_001780d8(p);
    func_00198860(p, 10);
    func_0017a7d8(p);
    func_0016bd60(p, 28);
    Vq z;
    VZero(&z);
    YS__OBJ__set_xyzrot(p, &z);
}
}  // namespace g001cf780

// ---- 001cf7d8 from src/anon/batch_w82.cpp
namespace n001cf7d8 {
struct Mat82 { f32 m[16]; } __attribute__((aligned(16)));
void func_001bc778(u8*) asm("func_001bc778");
u8* YS__COMMAND_MENU__add(u8*, s32, s32, s32) asm("YS__COMMAND_MENU__add");
s32 nmplayer_mission_allows_action(void) asm("nmplayer_mission_allows_action");
void YS__NMPLAYER__set_lamp(u8*, s32) asm("YS__NMPLAYER__set_lamp");
s32 YS__MISSION__IsCountWarning(s32) asm("YS__MISSION__IsCountWarning");
void func_00190128(void*) asm("func_00190128");
void func_00190878(void*, u8*, s32) asm("func_00190878");
void YS__PLAYER_COMMAND__override(u32, s32, s32, void*, s32, s32) asm("YS__PLAYER_COMMAND__override");
void func_00178888(u8*) asm("func_00178888");
// Control step of a special player (NMPLAYER): adds command 411 to its menu, sets its
// lamp (and grays out the command when the mission disallows it), overrides with command
// 412 when a count warning is on, then runs normal control.
void YS__NMPLAYER___OVR_control(u8* a0) asm("YS__NMPLAYER___OVR_control");
void YS__NMPLAYER___OVR_control(u8* a0)
{
    u8 tmp[32] __attribute__((aligned(16)));
    u8* s = (u8*)&U1CF_PL(a0)->command->menu[14];
    u8* v;
    func_001bc778(s);
    v = YS__COMMAND_MENU__add(s, 411, 0, 1);
    v[6] = 1;
    if (nmplayer_mission_allows_action()) {
        YS__NMPLAYER__set_lamp(a0, 0);
    } else {
        YS__NMPLAYER__set_lamp(a0, 1);
        v[5] = 5;
    }
    if (YS__MISSION__IsCountWarning(1)) {
        func_00190128(tmp);
        func_00190878(tmp, a0, 0);
        YS__PLAYER_COMMAND__override((u32)U1CF_PL(a0)->command, 1, 412, tmp, 1, 100);
    }
    func_00178888(a0);
}
}  // namespace n001cf7d8

// ---- 001cf8a8 gap (never-written function)
namespace g001cf8a8 {
void func_001cf8a8(u8* p) asm("func_001cf8a8");
void func_001cf8a8(u8* p) { *(Vq*)U1CF_PL(p)->movement = *(Vq*)U1CF_PL(p)->command->move_vec; }
}  // namespace g001cf8a8

// ---- 001cf8d0 from src/anon/batch_wcx2.cpp
namespace n001cf8d0 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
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
void func_001d86a0(s32, u32) asm("func_001d86a0");
void func_001d8820(s32) asm("func_001d8820");
void func_0017f488_f8d0(u8*, u32, f32, f32) asm("YS__MOTION__start_2");
void func_0017f5e0(u8*, u32, u32, f32, f32) asm("func_0017f5e0");
// Command handler for the special playable character: command 411 starts motion 201 with
// one setting, command 412 motion 161 with another.
void YS__NMPLAYER___OVR_exec_command_player(u8* p, u8* a1) asm("YS__NMPLAYER___OVR_exec_command_player");
void YS__NMPLAYER___OVR_exec_command_player(u8* p, u8* a1) {
    f32 z;
    switch (((Ys1cfMsg*)a1)->id) {
    case 411:
        z = 0.0f;
        func_001d86a0(-1, 1);
        func_0017f488_f8d0((u8*)&U1CF_PL(p)->motion, 201, z, z);
        func_0017f5e0((u8*)&U1CF_PL(p)->motion, 0, 0, z, z);
        break;
    case 412:
        z = 0.0f;
        func_001d8820(1);
        func_0017f488_f8d0((u8*)&U1CF_PL(p)->motion, 161, z, z);
        func_0017f5e0((u8*)&U1CF_PL(p)->motion, 0, 0, z, z);
        break;
    }
}
}  // namespace n001cf8d0

// ---- 001cf998 from src/anon/batch_w26.cpp
namespace n001cf998 {
inline void* operator new(unsigned int, void* p) { return p; }
s32 mission_is_exec(void) asm("_ZN2YS7MISSION6IsExecEv");
s32 mission_get_count(s32) asm("_ZN2YS7MISSION8GetCountEi");
// Returns 1 if no mission is running or its count is above 0.
s32 nmplayer_mission_allows_action(void) asm("nmplayer_mission_allows_action");
s32 nmplayer_mission_allows_action(void) {
    s32 r = 0;
    if (!mission_is_exec() || mission_get_count(1) > 0) r = 1;
    return r;
}
}  // namespace n001cf998

// ---- 001cf9e0 from src/anon/batch_w88.cpp
namespace n001cf9e0 {
u32 YS__OBJ__start_pax(u8*, u32, u32, u32, u32) asm("YS__OBJ__start_pax");
void func_001dc840(u32) asm("func_001dc840");
void func_001940f0(u8*, u32) asm("func_001940f0");
void func_00194108(u8*, u32) asm("func_00194108");
// Switches Mickey's lamp effect: mode 0 starts lamp effect 12 and stops the other, mode
// 1 starts effect 13 and stops the first; each also swaps the two light settings.
// Probably the light/dark lamp states.
void YS__NMPLAYER__set_lamp(u8* p, s32 mode) asm("YS__NMPLAYER__set_lamp");
void YS__NMPLAYER__set_lamp(u8* p, s32 mode) {
    switch (mode) {
    case 0:
        if (!U1CF_NM(p)->lamp_pax[0]) U1CF_NM(p)->lamp_pax[0] = YS__OBJ__start_pax(p, 12, 1, 0, 0);
        if (U1CF_NM(p)->lamp_pax[1]) { func_001dc840(U1CF_NM(p)->lamp_pax[1]); U1CF_NM(p)->lamp_pax[1] = 0; }
        func_001940f0(p, 2);
        func_00194108(p, 1);
        break;
    case 1:
        if (!U1CF_NM(p)->lamp_pax[1]) U1CF_NM(p)->lamp_pax[1] = YS__OBJ__start_pax(p, 13, 1, 0, 0);
        if (U1CF_NM(p)->lamp_pax[0]) { func_001dc840(U1CF_NM(p)->lamp_pax[0]); U1CF_NM(p)->lamp_pax[0] = 0; }
        func_001940f0(p, 1);
        func_00194108(p, 2);
        break;
    }
}
}  // namespace n001cf9e0

// ---- 001cfac0 from src/anon/batch_wcx2.cpp
namespace n001cfac0 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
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
// Sets Mickey's player parameters, turning degrees into radians.
void YS__NMPLAYER__set_param(u8* p, f32 a, f32 b, f32 c, f32 d) asm("YS__NMPLAYER__set_param");
void YS__NMPLAYER__set_param(u8* p, f32 a, f32 b, f32 c, f32 d) {
    U1CF_NM(p)->param[0] = a * 0.017453292f;
    U1CF_NM(p)->param[1] = b * 0.017453292f;
    U1CF_NM(p)->param[2] = c * 0.017453292f;
    U1CF_NM(p)->param[3] = d * 0.017453292f;
}
}  // namespace n001cfac0

// ---- 001cfaf0 from src/anon/batch_w248.cpp
namespace n001cfaf0 {
struct W248V4 {
    f32 x, y, z, w;
    W248V4() {}
    W248V4(const W248V4& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
} __attribute__((aligned(16)));
struct W248Mv { u8 pad[16]; f32 f10, f14; u8 pad2[4]; f32 f1c; u8 pad3[0xb90 - 0x20]; f32 kx, limx, ky, limy; };
static inline f32 W248Clamp(f32 v, f32 lim) {
    f32 lo = -lim;
    if (v < lo) return lo;
    if (lim < v) return lim;
    return v;
}
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
W248V4* func_0016b0a0(W248Mv*) asm("func_0016b0a0");
void YS__OBJ__set_xyzrot(W248Mv*, W248V4*) asm("YS__OBJ__set_xyzrot");
// Gun action: turns the gun with the input while active, inside its limits.
void YS__ACTION_NMGUN__control(void* self, W248Mv* m) asm("YS__ACTION_NMGUN__control");
void YS__ACTION_NMGUN__control(void* self, W248Mv* m) {
    W248V4 v = *func_0016b0a0(m);
    if (0.0f < m->f1c) {
        v.y += m->f10 * m->kx * dk_vsync_func_frame_time;
        v.y = W248Clamp(v.y, m->limx);
        v.x += m->f14 * m->ky * dk_vsync_func_frame_time;
        v.x = W248Clamp(v.x, m->limy);
        YS__OBJ__set_xyzrot(m, &v);
    }
}
}  // namespace n001cfaf0

// ---- 001cfbd8 from src/anon/batch_w259.cpp
namespace n001cfbd8 {
struct S2932 { u32 a; u32 b; u32 pad[6]; u32 c; };
extern u8 ys_mickey_vtable[] asm("ys_mickey_vtable");
struct C32bb30 { u8 pad[15792]; u16 a; u16 b; };
extern C32bb30 save_data asm("save_data");
extern f32 D_0036e3bc asm("D_0036e3bc");
extern u8 ys_mutex_1[] asm("ys_mutex_1");
void YS__PLAYER__ctor_b(u8*, u32, s32, u32, u32) asm("YS__PLAYER__ctor_b");
void YS__PLAYER___OVR_add_hp(u8*, u32, s32, s32) asm("YS__PLAYER___OVR_add_hp");
void func_001a1a50(YsSheet*, s32) asm("func_001a1a50");
void YS__INTERVAL_INFO__start(u8*, s32, f32) asm("YS__INTERVAL_INFO__start");
void func_001c8d80(u8*, s32) asm("func_001c8d80");
// Base constructor of Mickey as a temporary player: sets up the player base, HP and
// Drive values and his interval info.
void YS__MICKEY__MICKEY_base(u8* p, u32 a1, u32 a2, u32 a3) asm("YS__MICKEY__MICKEY_base");
void YS__MICKEY__MICKEY_base(u8* p, u32 a1, u32 a2, u32 a3) {
    YS__PLAYER__ctor_b(p, a1, 11, a2, a3);
    U1CF_MK(p)->timer.u = 0;
    U1CF_MK(p)->field_b6c.u = 0;
    U1CF_PL(p)->vt = (u32)ys_mickey_vtable;
    U1CF_MK(p)->field_b70 = 0;
    S2932* s2 = (S2932*)U1CF_MK(p)->interval_b74;
    u8* s = (u8*)s2;
    s2->a = 0;
    s2->b = 0;
    s2->c = 0;
    U1CF_PL(p)->flags_588 |= 0x2000000;
    U1CF_PL(p)->sheet->drive_gauge = 0;
    U1CF_PL(p)->sheet->drive_count = 0;
    U1CF_PL(p)->sheet->drive_count_max = 3;
    YS__PLAYER___OVR_add_hp(p, U1CF_PL(p)->sheet->max_hp, 0, 0);
    func_001a1a50(U1CF_PL(p)->sheet, 0);
    f32 k = D_0036e3bc;
    U1CF_PL(p)->sheet->drive_form = 1;
    if (save_data.a < 999) save_data.a++;
    if (save_data.b < 999) save_data.b++;
    U1CF_PL(p)->flags_abc |= 0x240;
    YS__INTERVAL_INFO__start(s, 0xbbc2, k);                        
    func_001c8d80(ys_mutex_1, 4);
}
}  // namespace n001cfbd8

// ---- 001cfcf8 from src/anon/batch_w92.cpp
namespace n001cfcf8 {
inline void* operator new(unsigned int, void* p) { return p; }
struct Big1cd { u64 d[0x10fc0 / 8]; } __attribute__((aligned(16)));
struct Sub1cf { u32 a, b; u32 pad[6]; u32 c; };
static inline void init1cf(Sub1cf* p) { p->a = 0; p->b = 0; p->c = 0; }
struct G1cf { u8 pad[15792]; u16 c0; u16 c1; };
void YS__PLAYER__ctor_b(u8*, u32, s32, u32, u32) asm("YS__PLAYER__ctor_b");
void YS__PLAYER___OVR_add_hp(u8*, u32, s32, s32) asm("YS__PLAYER___OVR_add_hp");
void func_001a1a50(YsSheet*, s32) asm("func_001a1a50");
void YS__INTERVAL_INFO__start(u8*, u32, f32) asm("YS__INTERVAL_INFO__start");
void func_001c8d80(void*, s32) asm("func_001c8d80");
extern u8 ys_mickey_vtable asm("ys_mickey_vtable");
extern Big1cd save_data asm("save_data");
extern u8 ys_mutex_1 asm("ys_mutex_1");
extern f32 D_0036e3bc asm("D_0036e3bc");
// Constructor of Mickey as a playable character: builds the player base with type 11,
// sets the vtable, fills HP, sets 3 drive bars, counts his appearances in the save data
// (max 999) and starts his time limit.
void YS__MICKEY__MICKEY(u8* self, u32 a, u32 b, u32 c) asm("YS__MICKEY__MICKEY");
void YS__MICKEY__MICKEY(u8* self, u32 a, u32 b, u32 c) {
    YS__PLAYER__ctor_b(self, a, 11, b, c);
    u8* sub = U1CF_MK(self)->interval_b74;
    U1CF_MK(self)->timer.u = 0;
    U1CF_MK(self)->field_b6c.u = 0;
    U1CF_PL(self)->vt = (u32)&ys_mickey_vtable;
    U1CF_MK(self)->field_b70 = 0;
    init1cf((Sub1cf*)sub);
    U1CF_PL(self)->flags_588 |= 0x2000000;
    U1CF_PL(self)->sheet->drive_gauge = 0;
    U1CF_PL(self)->sheet->drive_count = 0;
    U1CF_PL(self)->sheet->drive_count_max = 3;
    YS__PLAYER___OVR_add_hp(self, U1CF_PL(self)->sheet->max_hp, 0, 0);
    func_001a1a50(U1CF_PL(self)->sheet, 0);
    f32 k = D_0036e3bc;
    U1CF_PL(self)->sheet->drive_form = 1;
    G1cf* g = (G1cf*)&save_data;
    if (g->c0 < 999) g->c0++;
    if (g->c1 < 999) g->c1++;
    U1CF_PL(self)->flags_abc |= 0x240;
    YS__INTERVAL_INFO__start(sub, 0xbbc2, k);                        
    func_001c8d80(&ys_mutex_1, 4);
}
}  // namespace n001cfcf8

// ---- 001cfe18 from src/anon/batch_w61.cpp
namespace n001cfe18 {
void func_001c8d98(void*, u32) asm("func_001c8d98");
void YS__SACRIFICE__return_all(void) asm("YS__SACRIFICE__return_all");
void func_001d2710(void*) asm("func_001d2710");
void YS__VOICE_IOP__dtor(void*) asm("YS__VOICE_IOP__dtor");
void YS__OBJ_ATTACK__clear(void*) asm("YS__OBJ_ATTACK__clear");
void YS__ATTACK_CHECK__dtor(void*) asm("YS__ATTACK_CHECK__dtor");
void big_obj_dtor(void*) asm("big_obj_dtor");
extern u8 ys_mickey_vtable[] asm("ys_mickey_vtable");
extern u8 D_00351eb8[] asm("D_00351eb8");
extern u8 ys_mutex_1[] asm("ys_mutex_1");
extern u8 ys_party_vtable[] asm("ys_party_vtable");
extern u8 ys_btlobj_vtable[] asm("ys_btlobj_vtable");
// Mickey (temporary player) base destructor: same cleanup as the main destructor.
void YS__MICKEY__dtor_base(u8* p) asm("YS__MICKEY__dtor_base");
void YS__MICKEY__dtor_base(u8* p) {
    NoTail g;
    *(u8**)p = ys_mickey_vtable;
    func_001c8d98(D_00351eb8, 0);
    func_001c8d98(ys_mutex_1, 4);
    YS__SACRIFICE__return_all();
    func_001d2710(U1CF_MK(p)->interval_b74);
    *(u8**)p = ys_party_vtable;
    YS__VOICE_IOP__dtor(U1CF_PL(p)->voice_b08);
    *(u8**)p = ys_btlobj_vtable;
    YS__OBJ_ATTACK__clear(U1CF_PL(p)->attack_a08);                      
    YS__ATTACK_CHECK__dtor(U1CF_PL(p)->attack_check);
    big_obj_dtor(p);                 
}
}  // namespace n001cfe18

// ---- 001cfeb0 from src/anon/batch_w62.cpp
namespace n001cfeb0 {
void func_001c8d98(u8*, u32) asm("func_001c8d98");
void YS__SACRIFICE__return_all(void) asm("YS__SACRIFICE__return_all");
void func_001d2710(u8*) asm("func_001d2710");
void YS__VOICE_IOP__dtor(u8*) asm("YS__VOICE_IOP__dtor");
void YS__OBJ_ATTACK__clear(u8*) asm("YS__OBJ_ATTACK__clear");
void YS__ATTACK_CHECK__dtor(u8*) asm("YS__ATTACK_CHECK__dtor");
void big_obj_dtor(u8*) asm("big_obj_dtor");
extern u8 ys_mickey_vtable[] asm("ys_mickey_vtable");
extern u8 ys_party_vtable[] asm("ys_party_vtable");
extern u8 ys_btlobj_vtable[] asm("ys_btlobj_vtable");
extern u8 D_00351eb8[] asm("D_00351eb8");
extern u8 ys_mutex_1[] asm("ys_mutex_1");
// Mickey (temporary player) destructor: restores the swapped data, returns the borrowed
// party members and frees his voice, attack and attack check parts.
void YS__MICKEY__dtor(u8* p) asm("YS__MICKEY__dtor");
void YS__MICKEY__dtor(u8* p) {
    NoTail g;
    *(u32*)p = (u32)ys_mickey_vtable;
    func_001c8d98(D_00351eb8, 0);
    func_001c8d98(ys_mutex_1, 4);
    YS__SACRIFICE__return_all();
    func_001d2710(U1CF_MK(p)->interval_b74);
    *(u32*)p = (u32)ys_party_vtable;
    YS__VOICE_IOP__dtor(U1CF_PL(p)->voice_b08);
    *(u32*)p = (u32)ys_btlobj_vtable;
    YS__OBJ_ATTACK__clear(U1CF_PL(p)->attack_a08);                      
    YS__ATTACK_CHECK__dtor(U1CF_PL(p)->attack_check);
    big_obj_dtor(p);                 
}
}  // namespace n001cfeb0

// ---- 001cff48 from src/anon/batch_w64.cpp
namespace n001cff48 {
extern char ys_mickey_vtable[] asm("ys_mickey_vtable");
extern char ys_party_vtable[] asm("ys_party_vtable");
extern char ys_btlobj_vtable[] asm("ys_btlobj_vtable");
extern char D_00351eb8[] asm("D_00351eb8");
extern char ys_mutex_1[] asm("ys_mutex_1");
void func_001c8d98(void*, s32) asm("func_001c8d98");
void YS__SACRIFICE__return_all(void) asm("YS__SACRIFICE__return_all");
void func_001d2710(u8*) asm("func_001d2710");
void YS__VOICE_IOP__dtor(u8*) asm("YS__VOICE_IOP__dtor");
void YS__OBJ_ATTACK__clear(u8*) asm("YS__OBJ_ATTACK__clear");
void YS__ATTACK_CHECK__dtor(u8*) asm("YS__ATTACK_CHECK__dtor");
void big_obj_dtor(u8*) asm("big_obj_dtor");
void func_00105110(u8*) asm("func_00105110");
// Mickey (temporary player) deleting destructor: restores the swapped data, returns the
// borrowed party members, frees his parts and the object.
void YS__OBJ__VTABLE_MICKEY___delete(u8* p) asm("YS__OBJ__VTABLE_MICKEY___delete");
void YS__OBJ__VTABLE_MICKEY___delete(u8* p) {
    *(void**)p = ys_mickey_vtable;
    func_001c8d98(D_00351eb8, 0);
    func_001c8d98(ys_mutex_1, 4);
    YS__SACRIFICE__return_all();
    func_001d2710(U1CF_MK(p)->interval_b74);
    *(void**)p = ys_party_vtable;
    YS__VOICE_IOP__dtor(U1CF_PL(p)->voice_b08);
    *(void**)p = ys_btlobj_vtable;
    YS__OBJ_ATTACK__clear(U1CF_PL(p)->attack_a08);                      
    YS__ATTACK_CHECK__dtor(U1CF_PL(p)->attack_check);
    big_obj_dtor(p);                 
    func_00105110(p);
}
}  // namespace n001cff48

// ---- 001cffe0 from src/anon/batch_w59.cpp
namespace n001cffe0 {
void func_001780d8(u8*) asm("func_001780d8");
void func_00198860(u8*, u32) asm("func_00198860");
void YS__MOTION__start_2(u8*, u32, f32, f32) asm("YS__MOTION__start_2");
void func_0017f5e0(u8*, u32, u32, f32, f32) asm("func_0017f5e0");
void YS__STDOBJ__start_camera(u8*, void*, u8*) asm("YS__STDOBJ__start_camera");
// Mickey as player init: runs the player init and starts his first motion (191).
void YS__OBJ__VTABLE_MICKEY__initialize(u8* p) asm("YS__OBJ__VTABLE_MICKEY__initialize");
void YS__OBJ__VTABLE_MICKEY__initialize(u8* p) {
    func_001780d8(p);
    func_00198860(p, 1);
    YS__MOTION__start_2((u8*)&U1CF_PL(p)->motion, 191, 0.0f, 0.0f);
    func_0017f5e0((u8*)&U1CF_PL(p)->motion, 0, 0, 0.0f, 0.0f);
    YS__STDOBJ__start_camera(p, (u8*)"00", p);
}
}  // namespace n001cffe0

// ---- 001d0068 from src/anon/batch_w1578_g.cpp
namespace n001d0068 {
void* W1578_YS_TABLE_Get(void) asm("_ZN2YS6MEMBER5TABLE3GetEv");
void* W1578_YS_CACHE_BUFF_Clear(s32) asm("_ZN2YS10CACHE_BUFF5ClearEi");
void W1578_wtarget_0016ed50(void*, u32, u32) asm("_Z25YS__OBJENTRY__ReadRequestjjjj");
// Mickey file reads: clears the cache and asks for his files.
void YS__MICKEY__ReadRequest(void) asm("YS__MICKEY__ReadRequest");
void YS__MICKEY__ReadRequest(void) {
    void* t = W1578_YS_TABLE_Get();
    W1578_YS_CACHE_BUFF_Clear(5000);
    W1578_wtarget_0016ed50(t, 5000, 7);
}
}  // namespace n001d0068

// ---- 001d00a8 from src/anon/batch_wcx2b_g.cpp
namespace n001d00a8 {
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
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
s32 YS_TABLE_Get(void) asm("_ZN2YS6MEMBER5TABLE3GetEv");
u8* YS_PLAYER_Stun(void) asm("_ZN2YS6PLAYER4StunEv");
QWord* YS__OBJ__get_pos(u8*) asm("YS__OBJ__get_pos");
QWord YS_BG_RandomPos(const QWord&, f32, f32, s32) asm("_ZN2YS2BG9RandomPosERKN2kn7FVectorEffi");
u8* AREA_Alloc(u32) asm("_ZN4AREA5AllocEj");
void* JmInfo_GetCharaData(s32) asm("_ZN2Tz6JmInfo12GetCharaDataEj");
f32 f_atan2f(f32, f32) asm("f_atan2f");
void YS__MICKEY__MICKEY(f32, u8*, void*, u32, QWord*) asm("YS__MICKEY__MICKEY");
void YS__MOTION__capture(f32, u8*, u8*, s32) asm("YS__MOTION__capture");
void* YS_EFFECT_GetSystemPax(void) asm("_ZN2YS6EFFECT12GetSystemPaxEv");
s32 ryj__PAX__start(void*, s32, s32, s32, s32, u8*) asm("ryj__PAX__start");
void YS__TARGET__Replace(u8*, u8*) asm("YS__TARGET__Replace");
// Starts Mickey's rescue: picks a ground point near the stunned player, creates Mickey
// there facing the player and captures the player into Mickey's motion.
void YS__MICKEY__Start(void) asm("YS__MICKEY__Start");
void YS__MICKEY__Start(void) {
    s32 id = YS_TABLE_Get();
    u8* pl = YS_PLAYER_Stun();
    QWord pos = *YS__OBJ__get_pos(pl);
    pos.f[1] -= 200.0f;
    QWord tmp = YS_BG_RandomPos(pos, 200.0f, 200.0f, 0x10000);
    pos = tmp;
    QWord d = pos - *YS__OBJ__get_pos(pl);
    u8* w = AREA_Alloc(0xba0);
    void* cd = JmInfo_GetCharaData(id);
    YS__MICKEY__MICKEY(f_atan2f(d.f[0], d.f[2]), w, cd, U1CF_PL(pl)->field_b38, &pos);
    YS__MOTION__capture(0.0f, w + 0x140, pl, 0xfc);
    ryj__PAX__start(YS_EFFECT_GetSystemPax(), 0x11, 1, 1, 0, pl);
    YS__TARGET__Replace(pl, w);
}
}  // namespace n001d00a8

// ---- 001d01e0 from src/anon/tiny_jal_wrappers.cpp
namespace n001d01e0 {
u32 get_data_1c7cc10(u32, u32, u32, u32) asm("_Z16get_data_1c7cc10jjjj");
// Returns a 16-bit value from the Mickey data block (probably).
u32 func_001d01e0(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_001d01e0jjjj");
u32 func_001d01e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = get_data_1c7cc10(r4, r5, r6, r7);                     
    r2 = (u32)(*(u16*)((u32)r2 + (s32)(36)));
    return r2;
}
}  // namespace n001d01e0

// ---- 001d0200 from src/anon/batch_w8.cpp
namespace n001d0200 {
void YS__STDOBJ__reset_special_command(void*) asm("YS__STDOBJ__reset_special_command");
void YS__PLAYER___OVR_leave_req(void*) asm("YS__PLAYER___OVR_leave_req");
void mickey_leave_req(void* o) asm("_ZN2YS3OBJ6VTABLEINS_6MICKEYEE9leave_reqEPS0_");
void mickey_leave_req(void* o) {
    YS__STDOBJ__reset_special_command(o);
    YS__PLAYER___OVR_leave_req(o);
}
}  // namespace n001d0200

// ---- 001d0228 from src/anon/batch_w8008.cpp
// shared by the functions below (was copied into each namespace)
struct W8008Vt;
struct W8008Sub;
struct W8008Obj;
struct W8008Vt { u8 pad[0x20]; void (*f20)(W8008Obj*); u8 pad2[0x78 - 0x24]; s32 (*f78)(W8008Obj*, s32, s32, s32); };
struct W8008Sub { s32 pad; s32 v; };
struct W8008Obj { W8008Vt* vt; u8 pad[0x140 - 4]; u8 mot[0x48c - 0x140]; W8008Sub* sub; };

namespace n001d0228 {
W8008Obj* w8008_StunEnd(void) asm("_ZN2YS6PLAYER7StunEndEv");
void w8008_motion_push(void*, s32, f32, f32, void*) asm("_ZN2YS6MOTION4pushEiffPFvPNS_3OBJEE");
void w8008_wt1987a8(W8008Obj*, char*, W8008Obj*) asm("_Z24YS__STDOBJ__start_camerajjjj");
s32 YS__TARGET__Replace(W8008Obj*, W8008Obj*) asm("YS__TARGET__Replace");
void YS__MOTION__capture(void*, W8008Obj*, s32, f32) asm("YS__MOTION__capture");
void YS__RECOV__Exec(s32) asm("YS__RECOV__Exec");
// Mickey Holy Light recovery: stops the stun, switches the target, plays the recovery
// motion and heals.
void w8008_recov_holylight(W8008Obj* m) asm("_ZN2YS6MICKEY15recov_holylightEv");
void w8008_recov_holylight(W8008Obj* m)
{
    m->vt->f20(m);
    W8008Obj* p = w8008_StunEnd();
    YS__TARGET__Replace(m, p);
    YS__MOTION__capture(m->mot, p, 253, 0.0f);
    w8008_motion_push(p->mot, 0, 0.0f, 0.0f, 0);
    w8008_wt1987a8(m, (char*)"10", p);
    YS__RECOV__Exec(10);
}
}  // namespace n001d0228

// ---- 001d02c8 from src/anon/batch_w8008.cpp
namespace n001d02c8 {
struct W8008Sys { u8 pad[0x54]; f32 scale; };
extern W8008Sys* ys_pref_player asm("ys_pref_player");
W8008Obj* w8008_StunEnd(void) asm("_ZN2YS6PLAYER7StunEndEv");
void w8008_motion_push(void*, s32, f32, f32, void*) asm("_ZN2YS6MOTION4pushEiffPFvPNS_3OBJEE");
void w8008_wt1987a8(W8008Obj*, char*, W8008Obj*) asm("_Z24YS__STDOBJ__start_camerajjjj");
s32 YS__TARGET__Replace(W8008Obj*, W8008Obj*) asm("YS__TARGET__Replace");
void YS__MOTION__capture(void*, W8008Obj*, s32, f32) asm("YS__MOTION__capture");
// Mickey Elixir recovery: stops the stun, switches the target, plays the recovery motion
// and heals.
s32 YS__MICKEY__recov_elixir(W8008Obj* self) asm("YS__MICKEY__recov_elixir");
s32 YS__MICKEY__recov_elixir(W8008Obj* self)
{
    self->vt->f20(self);
    W8008Obj* p = w8008_StunEnd();
    YS__TARGET__Replace(self, p);
    YS__MOTION__capture(self->mot, p, 0xfe, 0.0f);
    w8008_motion_push(p->mot, 0, 0.0f, 0.0f, 0);
    w8008_wt1987a8(self, (char*)"20", p);
    return p->vt->f78(p, (s32)((f32)p->sub->v * ys_pref_player->scale), 0, 0);
}
}  // namespace n001d02c8

// ---- 001d03a0 from src/anon/batch_w112.cpp
namespace n001d03a0 {
struct Iter { u8 d[32]; };
struct Lv { u8 pad[433]; u8 cur; u8 max; };
struct Cfg2 { u8 pad[212]; f32 interval; };
struct Ch {
    u8 pad[320]; u8 mot[844]; Lv* lv; u8 pad2[1716]; u32 f2884; u8 pad3[32]; f32 timer; f32 tick; u8 flag; u8 pad4[3]; u8 eff[4];
};
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
extern f32 D_0036e3bc asm("D_0036e3bc");
extern Cfg2* ys_pref_player asm("ys_pref_player");
void YS__PLAYER___OVR_pre_exec(Ch*) asm("YS__PLAYER___OVR_pre_exec");
s32 YS__MOTION__is_in_loop(u8*) asm("YS__MOTION__is_in_loop");
void YS__SHEET__add_drive(Lv*, u32) asm("YS__SHEET__add_drive");
void YS__MOTION__start_2(u8*, u32, f32, f32) asm("YS__MOTION__start_2");
void func_0017f5e0(u8*, u32, u32, f32, f32) asm("func_0017f5e0");
void func_00190128(Iter*) asm("func_00190128");
void YS__MICKEY__start_pax_10_21(Ch*) asm("YS__MICKEY__start_pax_10_21");
void YS__INTERVAL_INFO__start(u8*, u32, f32) asm("YS__INTERVAL_INFO__start");
void YS__INTERVAL_INFO__push(u8*, u32, f32) asm("YS__INTERVAL_INFO__push");
u32 func_001d14a0(void) asm("func_001d14a0");
void func_00190878(Iter*, u32, u32) asm("func_00190878");
void YS__PLAYER_COMMAND__force_override(u32, u32, u32, Iter*, u32, u32) asm("YS__PLAYER_COMMAND__force_override");
s32 func_00197920(void) asm("func_00197920");
void YS__INTERVAL_INFO__exec(u8*) asm("YS__INTERVAL_INFO__exec");
static inline bool IsFull(Lv* l) { return l->cur >= l->max; }
// Pre-exec step of Mickey as the player: runs the player pre-exec, adds drive gauge,
// handles his motions and timed effects.
void YS__MICKEY___OVR_pre_exec(Ch* o) asm("YS__MICKEY___OVR_pre_exec");
void YS__MICKEY___OVR_pre_exec(Ch* o) {
    Iter it;
    YS__PLAYER___OVR_pre_exec(o);
    if (0.0f < o->timer) {
        if (YS__MOTION__is_in_loop(o->mot)) {
            if ((o->tick -= dk_vsync_func_frame_time) <= 0.0f) {
                YS__SHEET__add_drive(o->lv, 1);                      
                o->tick += ys_pref_player->interval;
            }
        }
        if ((o->timer -= dk_vsync_func_frame_time) <= 0.0f) {
            o->timer = 0.0f;
            YS__MOTION__start_2(o->mot, 5, 0.0f, 0.0f);
            func_0017f5e0(o->mot, 0, 0, 0.0f, 0.0f);
        }
    }
    func_00190128(&it);
    if (IsFull(o->lv)) {
        if (!o->flag) {
            YS__MICKEY__start_pax_10_21(o);
            YS__INTERVAL_INFO__start(o->eff, 0xbbc3, D_0036e3bc);                        
            YS__INTERVAL_INFO__push(o->eff, 0xbbc4, D_0036e3bc);
        }
        func_00190878(&it, func_001d14a0(), 0);
        YS__PLAYER_COMMAND__force_override(o->f2884, 1, 456, &it, 1, 100);
    } else {
        if (func_00197920()) goto done;
        func_00190878(&it, (u32)o, 0);
        YS__PLAYER_COMMAND__force_override(o->f2884, 1, 455, &it, 1, 100);
    }
done:
    YS__INTERVAL_INFO__exec(o->eff);
}
}  // namespace n001d03a0

// ---- 001d0558 from src/anon/auto80_199_queue.cpp
namespace n001d0558 {
// Starts Mickey's effects 10 to 21 on the object and marks them as started.
void YS__MICKEY__start_pax_10_21(u8* a0) asm("_Z27YS__MICKEY__start_pax_10_21Ph");
void YS__MICKEY__start_pax_10_21(u8* a0) {
    s32 i = 10;
    u8* s1 = a0;

    while (1) {
        YS__OBJ__start_pax((u32)s1, (u32)i, 1, 0, 0);
        i = i + 1;
        if (i < 22) {
            continue;
        }
        break;
    }

    U1CF_MK(s1)->field_b70 = 1;
}
}  // namespace n001d0558

// ---- 001d05b8 from src/anon/auto80_199_queue.cpp
namespace n001d05b8 {
// Mickey's per-frame update: when his HP is down to 1 he drops his lock-on and, if
// allowed, uses command 554 on a target (probably his revive or escape move), then runs
// the normal player update.
void func_001d05b8(u32 a0) asm("_Z13func_001d05b8j");
void func_001d05b8(u32 a0) {
    u32 s1 = a0;
    u8 st[16];
    u8 pad[16];
    (void)pad;

    if (U1CF_PL(a0)->sheet->hp == 1) {
        YS__INDICATION__release_lockon(U1CF_PL(a0)->indication);

        U1CF_PL(s1)->flags_108 = U1CF_PL(s1)->flags_108 | 0x100u;

        u32 s2 = YS__COMMAND_ELEM__Get(554);
        if (YS__OBJ__can_decide(s1, s2) != 0) {
            u32 s0 = func_001d14a0();
            func_00190128((u32)st);
            func_00190878((u32)st, s0, 0);
            YS__PARTY__exec_item(s1, s2, (u32)st, 0);
            func_001d07e0(s1);
        }
    }

    YS__PLAYER___OVR_exec(s1);
}
}  // namespace n001d05b8

// ---- 001d0678 from src/anon/batch_w274.cpp
namespace n001d0678 {
struct V4 {
    f32 x, y, z, w;
    V4() {}
    V4(const V4& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    V4& operator=(const V4& o) { if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); return *this; }
} __attribute__((aligned(16)));
struct M4 { V4 r[4]; };
static inline V4 operator*(const M4& m, const V4& v) {
    V4 r;
    asm volatile("lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\t"
                 "vmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\t"
                 "sqc2 $vf5, 0(%0)" : : "r"(&r), "r"(&m), "r"(&v) : "memory");
    return r;
}
static inline V4 operator-(const V4& a, const V4& b) {
    V4 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline V4 operator+(const V4& a, const V4& b) {
    V4 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
void YS__PLAYER___OVR_exec_command_player(u8*, u8*) asm("YS__PLAYER___OVR_exec_command_player");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");
void func_0017f5e0(u8*, s32, f32, f32, void*) asm("func_0017f5e0");
void func_001d07e0(u8*) asm("func_001d07e0");
void func_001d0870(u8*) asm("func_001d0870");
// Handles a command message for Mickey as the player: on some commands starts a motion
// and an end timer, other ones go to the normal player command handler.
void YS__MICKEY___OVR_exec_command_player(u8* p, u8* msg) asm("YS__MICKEY___OVR_exec_command_player");
void YS__MICKEY___OVR_exec_command_player(u8* p, u8* msg) {
    switch (((Ys1cfMsg*)msg)->id) {
    case 452: {
        u8* m = (u8*)&U1CF_PL(p)->motion;
        U1CF_PL(p)->field_af4 = ((Ys1cfMsg*)msg)->field_1c;
        YS__MOTION__start_2(m, 194, 8.0f, 0.0f);
        func_0017f5e0(m, 4, 8.0f, 0.0f, 0);
        break;
    }
    case 455: {
        u8* m = (u8*)&U1CF_PL(p)->motion;
        YS__MOTION__start_2(m, 193, 8.0f, 0.0f);
        ((YsMotion*)m)->on_end = (void (*)(void*))func_001d0870;
        U1CF_MK(p)->timer.f = 120.0f;
        U1CF_MK(p)->field_b6c.f = 0.0f;
        break;
    }
    case 456:
        YS__MOTION__start_2((u8*)&U1CF_PL(p)->motion, 192, 8.0f, 0.0f);
        func_001d07e0(p);
        break;
    case 457:
        U1CF_MK(p)->timer.f = 30.0f;
        break;
    default:
        YS__PLAYER___OVR_exec_command_player(p, msg);
        break;
    }
}
}  // namespace n001d0678

// ---- 001d07e0 from src/anon/batch_w14.cpp
namespace n001d07e0 {
void YS__LOCKON__release(void*) asm("YS__LOCKON__release");
void func_001d2710(void*) asm("func_001d2710");
// Turns off Mickey's indication: stops its timer, releases the lock-on and sets a flag.
void INDICATION_disable(u8*) asm("_ZN2YS10INDICATION7disableEv");
void INDICATION_disable(u8* p) {
    func_001d2710(U1CF_MK(p)->interval_b74);
    YS__LOCKON__release(U1CF_PL(p)->lockon);
    U1CF_PL(p)->flags_10c |= 0x200000;
}
}  // namespace n001d07e0

// ---- 001d0820 from src/anon/tiny_auto80_queue.cpp
namespace n001d0820 {
extern u8 ys_player asm("ys_player");
u32 YS__OBJ__is_exist(...) asm("YS__OBJ__is_exist");
// Returns 1 when the player is Mickey (temporary player flag).
u32 YS__MICKEY__IsExist() asm("_Z19YS__MICKEY__IsExistv");
u32 YS__MICKEY__IsExist() {
    u32 result = 0;
    u8* s0 = *(u8**)&ys_player;
    if (YS__OBJ__is_exist(s0) != 0) {
        u32 t6 = U1CF_PL(s0)->flags_588;
        u32 t7 = 0x02000000;
        t6 = t6 & t7;
        result = (t6 != 0);
    }
    return result;
}
}  // namespace n001d0820

// ---- 001d0870 gap (never-written function)
namespace g001d0870 {
void func_001d0870(u8* p) asm("func_001d0870");
void func_001d0870(u8* p) { U1CF_MK(p)->timer.u = 0; }
}  // namespace g001d0870

// ---- 001d0878 from src/anon/batch_w76.cpp
namespace n001d0878 {
void YS__PLAYER__ctor_b(u8*, u32, s32) asm("YS__PLAYER__ctor_b");
extern u8 ys_sora_vtable[] asm("ys_sora_vtable");
extern u32 ys_sora asm("ys_sora");
s32 func_00181978(void) asm("func_00181978");
extern u32 ys_status_flags asm("ys_status_flags");
void func_001a1c90(u8*, s32, s32) asm("func_001a1c90");
s32 func_001d6d88(void) asm("func_001d6d88");
u8* YS__SELECTOR__SetPauseMode(s32) asm("YS__SELECTOR__SetPauseMode");
u32 YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
void func_001c11a8(s32) asm("func_001c11a8");
// Constructor of Sora as the player (also used for the skateboard, probably): builds the
// player base with `kind`, sets Sora's vtable and global pointer, picks the start drive
// form (Anti, a forced form, Limit or normal) and sets the pause mode (kind 6 shows a
// special pause message).
void skateboard_player_ctor(u8* o, u32 a, s32 kind) asm("skateboard_player_ctor");
void skateboard_player_ctor(u8* o, u32 a, s32 kind)
{
    YS__PLAYER__ctor_b(o, a, kind);
    U1CF_SO(o)->field_b68 = 0;
    U1CF_PL(o)->vt = (u32)ys_sora_vtable;
    U1CF_SO(o)->field_b6c = 0;
    U1CF_PL(o)->flags_588 |= 0x1000000;
    U1CF_SO(o)->skateboard_mode = 0;
    ys_sora = (u32)o;
    if (func_00181978()) {
        if (ys_status_flags & 0x40000) U1CF_PL(o)->sheet->drive_form = 4;
        else if (U1CF_PL(o)->field_b50 == 12) func_001a1c90((u8*)U1CF_PL(o)->sheet, 2, -1);
        else if (func_001d6d88()) U1CF_PL(o)->sheet->drive_form = 3;
        else U1CF_PL(o)->sheet->drive_form = 1;
    }
    if (kind == 6) {
        u8* r = YS__SELECTOR__SetPauseMode(29);                               
        ((Ys1cfPause*)r)->msg = YS__MESSAGE__Get(0xc44f);
    } else {
        func_001c11a8(29);
    }
}
}  // namespace n001d0878

// ---- 001d0980 from src/anon/batch_w1817_nsa.cpp
namespace n001d0980 {
void YS__PLAYER__ctor_b(void*, s32, s32) asm("YS__PLAYER__ctor_b");
s32 func_00181978() asm("func_00181978");
s32 YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
void func_001a1c90(void*, s32, s32) asm("func_001a1c90");
u8* YS__SELECTOR__SetPauseMode(s32) asm("YS__SELECTOR__SetPauseMode");
void func_001c11a8(s32) asm("func_001c11a8");
s32 func_001d6d88() asm("func_001d6d88");
extern u32 ys_status_flags asm("ys_status_flags");
extern void* ys_sora asm("ys_sora");
extern u8 ys_sora_vtable[] asm("ys_sora_vtable");
// Constructor of Sora as the player: builds the player base, sets his Drive form and
// skateboard mode, the selector pause mode and messages.
void YS__SORA__SORA(u8* p, s32 a1, s32 a2) asm("YS__SORA__SORA");
void YS__SORA__SORA(u8* p, s32 a1, s32 a2) {
    YS__PLAYER__ctor_b(p, a1, a2);
    *(void**)&U1CF_PL(p)->vt = ys_sora_vtable;
    U1CF_SO(p)->field_b68 = 0;
    U1CF_SO(p)->field_b6c = 0;
    U1CF_SO(p)->skateboard_mode = 0;
    U1CF_PL(p)->flags_588 |= 0x01000000;
    ys_sora = p;
    if (func_00181978() != 0) {
        if (ys_status_flags & 0x40000) {
            U1CF_PL(p)->sheet->drive_form = 4;
        } else if (U1CF_PL(p)->field_b50 == 0xC) {
            func_001a1c90(U1CF_PL(p)->sheet, 2, -1);
        } else if (func_001d6d88() != 0) {
            U1CF_PL(p)->sheet->drive_form = 3;
        } else {
            U1CF_PL(p)->sheet->drive_form = 1;
        }
    }
    if (a2 == 6) {
        Ys1cfPause* q = (Ys1cfPause*)YS__SELECTOR__SetPauseMode(0x1D);
        q->msg = YS__MESSAGE__Get(0xC44F);
        return;
    }
    func_001c11a8(0x1D);
}
}  // namespace n001d0980


// ---- 001d0a88 (was whole asm, never written in C): _OVR_initialize override, motion set-up by mode.
// A switch on the mode (case 0, case 3, default): the case 0 body then ends in a jump (break), which keeps the
// argument set-up of its three motion calls in source order.
namespace n001d0a88 {
struct QV1d0a88 {
    f32 x, y, z, w;
    QV1d0a88() {}
    QV1d0a88(const QV1d0a88& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    QV1d0a88(int) { asm volatile("vsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(this) : "memory"); }
    static QV1d0a88 Zero() { QV1d0a88 r; r.zero(); return r; }
    void zero() { asm volatile("vsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(this) : "memory"); }
} __attribute__((aligned(16)));
struct Ctl1d0a88 { u8 pad[431]; u8 b431; };
struct Obj1d0a88 {
    u8 pad0[264]; u32 f264;
    u8 pad1[320 - 268]; u8 motion[1164 - 320];
    Ctl1d0a88* ctl;
    u8 pad2[2896 - 1168]; s32 f2896;
    u8 pad3[2924 - 2900]; s32 mode;
};
extern u8 D_00351eb8[] asm("D_00351eb8");
void func_001780d8(Obj1d0a88*) asm("_ZN2YS6PLAYER15_OVR_initializeEv");
void func_00187818(Obj1d0a88*) asm("_ZN2YS6BTLOBJ4deadEv");
void YS__OBJ__fly(Obj1d0a88*, QV1d0a88, f32) asm("YS__OBJ__fly");
void func_001c8d80(void*, s32) asm("_ZN2YS5MUTEX4lockEi");
void YS__OBJ__start_pax(Obj1d0a88*, s32, s32, s32, s32) asm("YS__OBJ__start_pax");
void YS__MOTION__start_2(void*, s32, f32, f32) asm("YS__MOTION__start_2");
void func_0017f5e0(void*, s32, f32, f32, void*) asm("_ZN2YS6MOTION4pushEiffPFvPNS_3OBJEE");
extern u8 D_001d0cb8[] asm("func_001d0cb8");

static inline bool chk1d0a88(s32 v, s32 lo, s32 hi) { return v != lo && v < hi; }
// Mickey (temporary player) leaving step: plays his motion and effect and makes him fly
// off.
void func_001d0a88(Obj1d0a88* o) asm("func_001d0a88");
void func_001d0a88(Obj1d0a88* o)
{
    func_001780d8(o);
    s32 m = o->mode;
    switch (m) {
    case 0:
        if (chk1d0a88(o->f2896, 0, 7)) {
            YS__MOTION__start_2(o->motion, 53, 0.0f, 0.0f);
            func_0017f5e0(o->motion, 6, 8.0f, 0.0f, 0);
            func_0017f5e0(o->motion, 0, 0.0f, 0.0f, 0);
            o->ctl->b431 = 2;
            func_001c8d80(D_00351eb8, 0);
        }
        break;
    case 3: func_00187818(o); break;
    default:
        if (o->f2896 == 0) {
            o->f264 |= 0x100000;
            if (m == 1) {
                YS__MOTION__start_2(o->motion, 0, 0.0f, 0.0f);
                YS__MOTION__start_2(o->motion, 0, 0.0f, 0.0f);
            } else {
                YS__MOTION__start_2(o->motion, 4, 0.0f, 0.0f);
            }
            for (s32 i = 15; i < 28; i++) YS__OBJ__start_pax(o, i, 1, 0, 0);
        } else {
            YS__MOTION__start_2(o->motion, 53, 0.0f, 0.0f);
            if (o->mode == 1) {
                func_0017f5e0(o->motion, 6, 8.0f, 0.0f, 0);
                func_0017f5e0(o->motion, 0, 0.0f, 0.0f, 0);
            } else {
                QV1d0a88 v;
                v.zero();
                YS__OBJ__fly(o, v, 1.0f);
                func_0017f5e0(o->motion, 4, 8.0f, 0.0f, D_001d0cb8);
            }
        }
        break;
    }
}
}
