/*
 * System overview: the player character (Sora) in the field and in battle.
 * What it does in the game: turns pad input into Sora's movement, runs his attacks, magic casts,
 * reaction commands and movement abilities (dodge roll, glide, air slide,
 * the "lkdash" dash), Drive gauge gain, auto-revive (reraise) and opening the save menu.
 * Main class: YS::PLAYER, derived from YS::PARTY (party.cpp) and so from BTLOBJ/OBJ. Its vtable
 * overrides (_OVR_exec, _OVR_pre_exec/_post_exec, _OVR_attack, _OVR_add_hp, _OVR__dead,
 * _OVR_make_movement, _OVR_menu_in, ...) are the per-frame hooks the object system calls.
 * Key functions: PLAYER (ctor), FieldInit/AreaInit (per-area set-up), PadToMovement,
 * exec_reaction_command, cast_magic/lockon_magic, add_drive, ability_* (one per movement ability).
 * Globals: the player resource object in .bss at 0x1c5f530 (static initialiser at the end of the file)
 * and the PLAYER vtable at 0x34e950.
 * Connections: calls YS::MAGIC (magic.cpp) to cast spells, YS::MISSION (mission.cpp) to score
 * attacks, YS::INDICATION and YS::COMMAND for the command menu and lock-on display, YS::MOTION
 * (motion.cpp) for animations, dk::ObjCamera for the player camera, and Tz::CampMenu (the pause
 * menu) when the menu is opened. Minigame player classes (Ti::MG*Player) are probably built on it.
 */
#include "../../common/types.h"
#include "motion_obj.h"
#include "party_obj.h"
#include "player_obj.h"

// YS::PLAYER (0x177dc8-0x17a8f8): Sora as a party object: construction (C2/C1), control, commands,
// damage and the PLAYER vtable entries (retail data at 0x34e950), incl. the never-written entries
// 0x178e80, 0x178eb0, 0x179898, 0x17a1b8, 0x17a208 and 0x17a260, then the static initialiser of the
// player resource object at 0x1c5f530 (.bss) and its I/D stubs (0x17a7e0-0x17a8f8). Each function keeps the declarations of the source it was matched in (namespace qN); every
// symbol is bound by asm label.


// 00177dc8 (src/anon/batch_wcx2.cpp)
namespace q_7dc8 {
extern u8 ys_player_vtable[] asm("ys_player_vtable");
extern u8 ys_player_res[] asm("ys_player_res");
extern u32 D_0034e948__48451 asm("ys_player");
void YS__PARTY__ctor_b(u8*, u32, s32, u32) asm("YS__PARTY__ctor_b");
s32 func_0016a070__48451(u8*) asm("func_0016a070");
u8* func_001a15d0(s32, s32) asm("func_001a15d0");
s32 func_001818a0(void) asm("func_001818a0");
u32 func_0016f6a0(u32, s32) asm("func_0016f6a0");
void YS__PARTY__set_weapon(u8*, u32, s32) asm("YS__PARTY__set_weapon");
void YS__PLAYER__attach(u8*) asm("YS__PLAYER__attach");
static inline bool HasSub7(s32 k)
{
    return k != 0 && k < 7;
}
// Second copy of the player constructor (same body as YS__PLAYER__PLAYER):
// builds the party base and initialises the player-only fields and weapon.
void YS__PLAYER__ctor_b(u8* p, u32 res, s32 kind, u32 a3, u32 t0) asm("YS__PLAYER__ctor_b");
void YS__PLAYER__ctor_b(u8* p, u32 res, s32 kind, u32 b38, u32 partyArg)
{
    YS__PARTY__ctor_b(p, res, 0, partyArg);
    YS_PLAYER(p)->field_b38 = (u64*)b38;
    YS_PLAYER(p)->vt_bytes = ys_player_vtable;
    YS_PLAYER(p)->kind = kind;
    YS_PLAYER(p)->command = (YsPlayerCommand*)ys_player_res;
    YS_PLAYER(p)->field_b4c = -1;
    YS_PLAYER(p)->indication = (u32)ys_player_res;
    YS_PLAYER(p)->lockon = ys_player_res + 2752;
    YS_PLAYER(p)->applied_barrier_id = 0xffff;
    YS_PLAYER(p)->flags_588 |= 0x80;
    YS_PLAYER(p)->field_b48 = 0;
    YS_PLAYER(p)->barrier_effect = 0;
    YS_PLAYER(p)->lkdash_effect = 0;
    YS_PLAYER(p)->command_phase = 0;
    D_0034e948__48451 = (u32)p;
    YS_PLAYER(p)->flags_768 |= 0x10;
    u8* o = func_001a15d0(func_0016a070__48451(p), YS_PLAYER(p)->kind);
    YS_PLAYER(p)->sheet = (YsSheet*)o;
    if (o) {
        ((YsSheet*)o)->owner = p;
        YS_PLAYER(p)->sheet->drive_form = 0;
        if (!func_001818a0()) {
            YS_PLAYER(p)->sheet->flags |= 2;
            YS_PLAYER(p)->sheet->flags |= 4;
        }
    }
    u32 x = func_0016f6a0(res, 0);
    if (x) YS__PARTY__set_weapon(p, x, 0);
    s32 k = YS_PLAYER(p)->kind;
    if (HasSub7(k) || k == 10) {
        x = func_0016f6a0(res, 1);
        if (x) YS__PARTY__set_weapon(p, x, 1);
    }
    YS__PLAYER__attach(p);
}
}  // namespace q_7dc8

// 00177f50 (src/anon/batch_wcx2.cpp)
namespace q_7f50 {
extern u8 ys_player_vtable[] asm("ys_player_vtable");
extern u8 ys_player_res[] asm("ys_player_res");
extern u32 D_0034e948__48451 asm("ys_player");
void YS__PARTY__ctor_b(u8*, u32, s32, u32) asm("YS__PARTY__ctor_b");
s32 func_0016a070__48451(u8*) asm("func_0016a070");
u8* func_001a15d0(s32, s32) asm("func_001a15d0");
s32 func_001818a0(void) asm("func_001818a0");
u32 func_0016f6a0(u32, s32) asm("func_0016f6a0");
void YS__PARTY__set_weapon(u8*, u32, s32) asm("YS__PARTY__set_weapon");
void YS__PLAYER__attach(u8*) asm("YS__PLAYER__attach");
static inline bool HasSub7(s32 k)
{
    return k != 0 && k < 7;
}
// Constructor for the player object: builds the party base, then initialises
// command menu, lock-on, barrier and dash effects, sets the weapon and attaches
// the player to its owner.
void YS__PLAYER__PLAYER(u8* p, u32 res, s32 kind, u32 a3, u32 t0) asm("YS__PLAYER__PLAYER");
void YS__PLAYER__PLAYER(u8* p, u32 res, s32 kind, u32 b38, u32 partyArg)
{
    YS__PARTY__ctor_b(p, res, 0, partyArg);
    YS_PLAYER(p)->field_b38 = (u64*)b38;
    YS_PLAYER(p)->vt_bytes = ys_player_vtable;
    YS_PLAYER(p)->kind = kind;
    YS_PLAYER(p)->command = (YsPlayerCommand*)ys_player_res;
    YS_PLAYER(p)->field_b4c = -1;
    YS_PLAYER(p)->indication = (u32)ys_player_res;
    YS_PLAYER(p)->lockon = ys_player_res + 2752;
    YS_PLAYER(p)->applied_barrier_id = 0xffff;
    YS_PLAYER(p)->flags_588 |= 0x80;
    YS_PLAYER(p)->field_b48 = 0;
    YS_PLAYER(p)->barrier_effect = 0;
    YS_PLAYER(p)->lkdash_effect = 0;
    YS_PLAYER(p)->command_phase = 0;
    D_0034e948__48451 = (u32)p;
    YS_PLAYER(p)->flags_768 |= 0x10;
    u8* o = func_001a15d0(func_0016a070__48451(p), YS_PLAYER(p)->kind);
    YS_PLAYER(p)->sheet = (YsSheet*)o;
    if (o) {
        ((YsSheet*)o)->owner = p;
        YS_PLAYER(p)->sheet->drive_form = 0;
        if (!func_001818a0()) {
            YS_PLAYER(p)->sheet->flags |= 2;
            YS_PLAYER(p)->sheet->flags |= 4;
        }
    }
    u32 x = func_0016f6a0(res, 0);
    if (x) YS__PARTY__set_weapon(p, x, 0);
    s32 k = YS_PLAYER(p)->kind;
    if (HasSub7(k) || k == 10) {
        x = func_0016f6a0(res, 1);
        if (x) YS__PARTY__set_weapon(p, x, 1);
    }
    YS__PLAYER__attach(p);
}
}  // namespace q_7f50

// 001780d8 (src/anon/tiny_auto80_solver.cpp)
namespace q2 {
u32 func_001758b0(u32, u32, u32, u32, u32, u32, u32, u32) asm("func_001758b0");
u32 func_001780d8(u32) asm("func_001780d8");
u32 YS__PLAYER__CheckCrown(u32, u32, u32, u32, u32, u32, u32, u32) asm("YS__PLAYER__CheckCrown");

// Runs a player step, then checks the crown pickup.
u32 func_001780d8(u32 player) {
    u32 savedPlayer = player;
    ((u32(*)(u32))func_001758b0)(player);
    return ((u32(*)(u32))YS__PLAYER__CheckCrown)(savedPlayer);
}
}  // namespace q2

// 00178100 (src/anon/batch_w66.cpp)
namespace q3 {
extern s32 ys_player_camera_type asm("ys_player_camera_type");
u32 YS__AREAINFO__IsIndoor(void) asm("YS__AREAINFO__IsIndoor");
void func_00140d38(u32, s32) asm("func_00140d38");
void func_001586b8(void) asm("func_001586b8");
void dk__LightCycleCamera__start(void) asm("dk__LightCycleCamera__start");

// Starts the player camera kind used in the current world (normal, Light Cycle, others).
void YS__PLAYER__start_player_camera(u32 a) {
    switch (ys_player_camera_type) {
    case 0: func_00140d38(a, YS__AREAINFO__IsIndoor() != 0); break;
    case 1: func_00140d38(a, 0); dk__LightCycleCamera__start(); break;
    case 2: func_00140d38(a, 2); break;
    case 3: func_00140d38(a, 0); func_001586b8(); break;
    }
}
}  // namespace q3

// 001781a8 (src/anon/tiny_auto80_solver.cpp)
namespace q4 {
u32 YS__PLAYER__start_player_camera(u32, u32, u32, u32, u32, u32, u32, u32) asm("YS__PLAYER__start_player_camera");
u32 YS__PLAYER__attach(u32) asm("YS__PLAYER__attach");
u32 YS__UNIT__SetPlayer(u32, u32, u32, u32, u32, u32, u32, u32) asm("YS__UNIT__SetPlayer");  // store_global_35ed04
u32 YS__INDICATION__start(u32, u32, u32, u32, u32, u32, u32, u32) asm("YS__INDICATION__start");
extern u8 ys_player_res asm("ys_player_res");

// Attaches the player: starts his camera, registers him as the unit player and starts his
// indication marker with the player resource.
u32 YS__PLAYER__attach(u32 player) {
    u32 savedPlayer = player;
    ((u32(*)(u32))YS__PLAYER__start_player_camera)(player);
    ((u32(*)(u32))YS__UNIT__SetPlayer)(savedPlayer);
    u32 tex = (u32)&ys_player_res;
    YS_PLAYER(savedPlayer)->indication = tex;
    return ((u32(*)(u32, u32))YS__INDICATION__start)(tex, savedPlayer);
}
}  // namespace q4

// 001781e8 (src/anon/batch_w14.cpp)
namespace q5 {
void worker_start(void*, s32, void (*)(void), s32) asm("worker_start");
void dk__ObjCamera__destroy(void*) asm("dk__ObjCamera__destroy");
void YS__UNIT__SetPlayer(s32) asm("YS__UNIT__SetPlayer");  // store_global_35ed04
void YS__INDICATION__end(void*) asm("YS__INDICATION__end");
void* func_00102c18(s32, s32, void (*)(void)) asm("func_00102c18");

// Player detach: destroys its camera and command hint and clears the player pointer.
void YS__PLAYER__detach(u8* p) {
    dk__ObjCamera__destroy(p);
    YS__UNIT__SetPlayer(0);  // store_global_35ed04
    YS__INDICATION__end((void*)YS_PLAYER(p)->indication);
    YS_PLAYER(p)->indication = 0;
}
}  // namespace q5

// 00178220 (src/anon/batch_w48.cpp)
namespace q6 {
struct S10 { u8 a; u8 b; s16 c[4]; };
extern S10 area_current asm("area_current");
extern S10 area_last_arrived asm("area_last_arrived");
void set_bit_in_table(s32, s32) asm("set_bit_in_table");
void YS__CA_SHIP__ArriveArea(S10*) asm("YS__CA_SHIP__ArriveArea");

// Marks the current area as visited, remembers it and tells the Gummi Ship code.
void player_arrive_area(void) {
    set_bit_in_table(area_current.a, area_current.b);
    area_last_arrived = area_current;
    YS__CA_SHIP__ArriveArea(&area_current);
}
}  // namespace q6

// 00178280 (src/anon/batch_w32.cpp)
namespace q7 {
void YS__PLAYER__detach(void*) asm("YS__PLAYER__detach");
void func_001dc920(void*) asm("func_001dc920");
void YS__PARTY___OVR_leave_req(void*) asm("YS__PARTY___OVR_leave_req");
extern void* ys_player asm("ys_player");

// Player leave request: clears the player pointer, detaches him, frees his dash effect,
// then runs the party leave.
void YS__PLAYER___OVR_leave_req(void*, u32, u32, u32) asm("_Z26YS__PLAYER___OVR_leave_reqjjjj");
void YS__PLAYER___OVR_leave_req(void* player, u32, u32, u32) {
    u8* p = (u8*)player;
    *(u32*)&ys_player = 0;
    YS__PLAYER__detach(p);
    void* e = (void*)YS_PLAYER(p)->lkdash_effect;
    if (e) {
        func_001dc920(e);
        YS_PLAYER(p)->lkdash_effect = 0;
    }
    YS__PARTY___OVR_leave_req(p);
}
}  // namespace q7

// 001782c8 (src/anon/auto80_199_queue.cpp)
// shared by the functions below (was copied into each namespace)
struct VObj;
struct Obj;
struct Arg;
struct VObj {
    u32* vtbl;

};
struct Obj {
    u32* vtbl;

};
struct Arg {
    u8 pad[40];

u32 flags;

};

namespace q8 {
typedef void (*Fn0)(void);
typedef void (*Fn2)(u32, u32);
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
typedef void (*VCall4)(Obj*, u32);
void YS__PLAYER__make_movement_carpet(u32) asm("YS__PLAYER__make_movement_carpet");
void player_make_movement_ctl_mode2(u32) asm("player_make_movement_ctl_mode2");
void player_make_movement_ctl_obj(u32) asm("player_make_movement_ctl_obj");
void YS__PLAYER___OVR_make_movement(u32) asm("YS__PLAYER___OVR_make_movement");
typedef void (*FnA0)(u32);
typedef void (*VirtCall)(u32 a0, u32 a1, u32 a2);
typedef void (*VirtCall2)(u32 a0, u32 a1);
typedef u32 (*Fn001c9110)(u32);
typedef u32 (*VirtFn)(Obj*, Arg*);
typedef void (*Cb)(u32);
typedef void (*Fn_001d8270)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8310)(u32 a0);
typedef void (*Fn_001d8470)(u32 a0);
typedef void (*Fn_001d8578)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8bd0)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d9288)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef u32 (*Func_001db610_cb)(u32, u32);
typedef void (*Fn1)(u32);
typedef void (*Fn_0028e080)(u32, u32);
typedef void (*VFn)(u32);
typedef void (*VCall20)(void*);
typedef void (*VCall16)(void*);
typedef u32 (*Method1)(u32);
typedef void (*VFn73d8)(u32 a0, u8 a1, u32 a2);
typedef void (*Fn_0031d8f8)(u32, u32);
typedef void (*Fn_0031d9b8)(u32);
typedef void (*Fn_0031f968)(u32);
typedef void (*Fn_0031f9c0)(u32);
typedef void (*Fn_00321de8)(u32);
typedef void (*Fn_00321e60_dtor)(u32);
typedef void (*Fn_00321e60_mgr)(u32, u32);
typedef void (*Fn_00321ef8)(u32);
typedef void (*Fn_00321f70_dtor)(u32);
typedef void (*Fn_00321f70_mgr)(u32, u32);
typedef void (*Fn_00322008)(u32);
typedef void (*Fn_00322080_dtor)(u32);
typedef void (*Fn_00322080_mgr)(u32, u32);
typedef void (*Fn_00322118_dtor)(u32);
typedef void (*Fn_00322118_mgr)(u32, u32);
typedef void (*Fn_003221b0)(u32);
typedef void (*Fn_00322908)(u32, u32);
typedef void (*Fn_00322a98)(u32);
typedef void (*Fn_00322a10)(u32, u32);
typedef void (*Fn_00322b10_dtor)(u32);
typedef void (*Fn_00322b10_mgr)(u32, u32);
typedef void (*FnMgr)(u32, u32);

// Picks the movement routine for the player this frame: the magic carpet
// version, special control modes, or the normal movement override.
void YS__PLAYER__make_movement_dispatch(u32 player) {
    u32 ctl = (u32)YS_PLAYER(player)->ctl_player;
    u32 ctlFlags = ((YsPlayerC*)ctl)->flags_8;

    if ((ctlFlags & 8) != 0) {
        return YS__PLAYER__make_movement_carpet(player);
    }

    ctl = ((YsPlayerC*)ctl)->field_4;
    if ((ctl ^ 0x2) == 0) {
        return player_make_movement_ctl_mode2(player);
    }

    u32 modeDiff = ctl ^ 0x18;
    if (modeDiff == 0) {
        return player_make_movement_ctl_obj(player);
    }

    if ((ctl ^ 0x35) == 0) {
        return player_make_movement_ctl_obj(player);
    }

    return YS__PLAYER___OVR_make_movement(player);
}
}  // namespace q8

// 00178330 (src/anon/batch_w3679.cpp)
namespace q9 {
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
static inline f32 Normalize(QWord* v)
{
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
                 : "=f"(r) : "r"(v) : "$8", "memory");
    return r;
}
struct Mtx {
    QWord r[4];
    Mtx() {}
    Mtx& operator=(const Mtx& o) {
        if (this != &o)
            asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)" : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
        return *this;
    }
    void transpose() {
        asm volatile("lq $8, 0(%0)\n\tlq $9, 16(%0)\n\tlq $10, 32(%0)\n\tlq $11, 48(%0)\n\t"
            "pextlw $12, $9, $8\n\tpextuw $13, $9, $8\n\tpextlw $14, $11, $10\n\tpextuw $15, $11, $10\n\t"
            "pcpyld $8, $14, $12\n\tpcpyud $9, $12, $14\n\tpcpyld $10, $15, $13\n\tpcpyud $11, $13, $15\n\t"
            "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)" : : "r"(this) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
    }
    QWord operator*(const QWord& v) const {
        QWord o;
        asm volatile("lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)" : : "r"(&o), "r"(this), "r"(&v) : "memory");
        return o;
    }
} __attribute__((aligned(16)));
struct CamBase { u8 pad[16]; };
struct Cam : CamBase, Mtx {};
Cam* kn__getCamera(s32) asm("kn__getCamera");

// Converts the left stick vector `in` into a world movement direction relative
// to the camera; writes it to `out` and returns it.
QWord* YS__PLAYER__PadToMovement(QWord* out, const QWord* in) asm("_Z25YS__PLAYER__PadToMovementjjjj");
QWord* YS__PLAYER__PadToMovement(QWord* out, const QWord* in) {
    if (in->f[3] > 0.0f) {
        Mtx m;
        QWord v;
        v.f[0] = in->f[0];
        v.f[1] = 0.0f;
        v.f[2] = -in->f[1];
        v.f[3] = 0.0f;
        // The call sits inside the assignment: operator='s `this` is live across it and takes s2, then
        // drops out after reload (it equals sp), which leaves the unused s2 save the original has.
        m = *static_cast<Mtx*>(kn__getCamera(1));
        m.transpose();
        *out = m * v;
        out->f[1] = 0.0f;
        Normalize(out);
        out->f[3] = in->f[3];
    } else {
        asm volatile("vsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(out) : "memory");
    }
    return out;
}
}  // namespace q9

// 001784a8 (src/anon/batch_w2375.cpp)
namespace q10 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct V4_784 {
    f32 x, y, z, w;
    V4_784& operator=(const V4_784& o) { if (this != &o) QCOPY(this, &o); return *this; }
    void set(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }
} __attribute__((aligned(16)));
struct Tgt_784 { u8 pad[0xa30]; V4_784 pos; };
struct Ob_784 {
    u8 pad[0x10]; V4_784 dir; u8 p2[0x110 - 0x20]; f32 f110, f114;
    u8 p3[0x66c - 0x118]; f32 angle; u8 p4[0xb44 - 0x670]; Tgt_784* target;
};
V4_784 YS__PLAYER__PadToMovement(V4_784*) asm("_Z25YS__PLAYER__PadToMovementjjjj");
f32 sinf(f32) asm("sinf");  // sinf
f32 cosf(f32) asm("cosf");  // cosf

/* 001784a8: aim direction toward the target if it has one (w > 0), else from the facing angle.
   The inline V4::set in the else branch leaves its `this` copy's save slot (unused s1) behind. */
void YS__PLAYER___OVR_make_movement(Ob_784* o) {
    if (o->target->pos.w > 0.0f) {
        o->dir = YS__PLAYER__PadToMovement(&o->target->pos);
        o->dir.w = (o->dir.w < 0.8f) ? o->f110 : o->f114;
    } else {
        o->dir.set(sinf(o->angle), 0.0f, cosf(o->angle), 0.0f);
    }
}
}  // namespace q10

// 00178570 (src/anon/batch_w210.cpp)
namespace q11 {
void YS__FADE__start(void* a, f32 b, f32 c, f32 d) asm("_Z15YS__FADE__startjfff");
u32 YS__MESSAGE__Get(u32) asm("_Z16YS__MESSAGE__Getjjjj");
u32 CopyMessage(u32, u32) asm("_ZN2Tz6CmComm11CopyMessageEPcPKN2YS7MESSAGEE");

// Player movement control mode 2: clears the movement vector; if the command stick is pushed
// (move_vec w > 0) with negative Y, sets movement Y to -1.
void player_make_movement_ctl_mode2(char* a) {
    // VU0: zero vector store
    asm volatile("vsub.xyzw $vf1,$vf0,$vf0\n sqc2 $vf1,0(%0)" :: "r"(a + 16) : "memory");
    YsPlayerCommand* t = YS_PLAYER(a)->command;
    if (0.0f < t->move_vec[3] && t->move_vec[1] < 0.0f) YS_PLAYER(a)->movement[1] = -1.0f;
}
}  // namespace q11

// 001785b8 (src/anon/batch_w259.cpp)
namespace q12 {
struct __attribute__((aligned(16))) W259V4 {
    f32 x, y, z, w;
    W259V4& operator=(const W259V4& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
};
static inline void w259_vscale(W259V4* d, const W259V4* a, f32 s) {
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(d), "r"(a), "f"(s) : "$8", "memory");
}
static inline f32 w259_vnorm(W259V4* v) {
    f32 len;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
        : "=f"(len) : "r"(v) : "$8", "memory");
    return len;
}
static inline void w259_vzero(W259V4* d) {
    asm volatile("vsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(d) : "memory");
}
struct P178 { u64 fl; u8 pad[48 - 8]; u8 m48[12]; f32 f60; };
struct O178 { u8 pad[16]; W259V4 v; u8 p1[272 - 32]; f32 f272; f32 f276; u8 p2[292 - 280]; f32 f292; u8 p3[2872 - 296]; P178* f2872; };
W259V4 YS__PLAYER__PadToMovement(void*) asm("YS__PLAYER__PadToMovement");

// Builds the magic carpet movement vector from the stick (slow or fast speed by tilt)
// plus up/down from the buttons.
void YS__PLAYER__make_movement_carpet(O178* o) {
    w259_vzero(&o->v);
    if (0.0f < o->f2872->f60) {
        o->v = YS__PLAYER__PadToMovement(o->f2872->m48);
        f32 k = (o->f2872->f60 < 0.8f) ? o->f272 : o->f276;
        w259_vscale(&o->v, &o->v, k);
    }
    u64 fl = o->f2872->fl;
    if (!(fl & (1ull << 32))) {
        if (fl & 0x20000000) o->v.y = -o->f292;
        else if (fl & 0x40000000) o->v.y = o->f292;
    }
    o->v.w = w259_vnorm(&o->v);
}
}  // namespace q12

// 001786e0 (src/anon/batch_w41.cpp)
namespace q13 {
typedef unsigned int u128  asm("u128")__attribute__((mode(TI)));
struct Vec16 { f32 x, y, z, w; } __attribute__((aligned(16)));
void operator delete(void*) asm("pax_heap_free_1");
void func_002fd188(void (*)(void)) asm("func_002fd188");  // pool_alloc_block
struct W41VObj2 { void** vt; };
extern W41VObj2* D_00361f60_obj asm("ti_mini_game_current");
extern u32 ti_mini_game_current asm("ti_mini_game_current");
u32 get_global_361f60(void) asm("get_global_361f60");  // get_global_361f60

// Clears the player's movement input vector, then fills it from the minigame override object
// (vtable slot 9) when one is active.
void player_make_movement_ctl_obj(u8* p) {
    Vec16 t;
    u8* d = p + 16;
    asm volatile(".set noreorder\n\tvsub.xyzw $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(d) : "memory");
    if (get_global_361f60()) {  // get_global_361f60
        W41VObj2* o = D_00361f60_obj;
        ((void (*)(Vec16*, W41VObj2*, u32))o->vt[9])(&t, o, (u32)YS_PLAYER(p)->field_b38 + 48);
        if (d != (u8*)&t)
            asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(&t) : "$8", "memory");
    }
}
}  // namespace q13

// 00178758 (src/anon/batch_wcx2.cpp)
namespace q_8758 {
u8* func_00177860(u8*) asm("_ZN2YS5PARTY11get_abilityEv");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
extern u8* ys_pref_player asm("ys_pref_player");
void func_00175af8(u8*) asm("func_00175af8");
void YS__PLAYER__exec_barrier_effect(u8*) asm("YS__PLAYER__exec_barrier_effect");
s32 func_00197920(void) asm("func_00197920");
s32 func_001917c0(void) asm("func_001917c0");
void YS__SHEET__add_drive_time(u8*, f32) asm("YS__SHEET__add_drive_time");
void YS__PLAYER__exec_lkdash_effect(u8*) asm("YS__PLAYER__exec_lkdash_effect");
s32 YS__OBJ__can_control(u8*) asm("YS__OBJ__can_control");  // vtable_call_slot64_flags
void player_arrive_area(u8*) asm("player_arrive_area");
void YS__PLAYER__check_command_start(u8*) asm("YS__PLAYER__check_command_start");
// Player work done before the main update each frame: barrier and dash effects,
// drive form timer, area arrival checks and command start checks.
void YS__PLAYER___OVR_pre_exec(u8* p) asm("YS__PLAYER___OVR_pre_exec");
void YS__PLAYER___OVR_pre_exec(u8* p)
{
    func_00175af8(p);
    YS__PLAYER__exec_barrier_effect(p);
    if ((*(s32 (**)(u8*))(YS_PLAYER(p)->vt_bytes + 64))(p) && (u8*)YS_PLAYER(p)->sheet && !func_00197920()
        && (u32)(YS_PLAYER(p)->sheet->drive_form - 2) < 2) {
        f32 s = dk_vsync_func_frame_time;
        if (!func_001917c0()) s *= ((YsPrefPlayer*)ys_pref_player)->time_scale;
        switch (YS_PLAYER(p)->sheet->drive_form) {
        case 2:
            s *= ((YsAbility*)func_00177860(p))->drive_drain_form2;
            break;
        case 3:
            s *= ((YsAbility*)func_00177860(p))->drive_drain_form3;
            break;
        }
        YS__SHEET__add_drive_time((u8*)YS_PLAYER(p)->sheet, -s);
    }
    YS__PLAYER__exec_lkdash_effect(p);
    if (YS__OBJ__can_control(p)) {  // vtable_call_slot64_flags
        if (!(YS_PLAYER(p)->flags_7f8 & 0x20)) {
            player_arrive_area(p);
            YS_PLAYER(p)->flags_7f8 |= 0x20;
        }
        YS_PLAYER(p)->field_b48 = 0;
    }
    YS__PLAYER__check_command_start(p);
}
}  // namespace q_8758

// 00178888 (src/anon/tiny_auto80_queue.cpp)
namespace q15 {
typedef void (*Fn_002cec50)(u32, u32);
typedef void (*Fn_002cf170)(u32, u32, u32, u32);
typedef u32  (*Fn_002cf1b8)(u32, u32);
typedef void (*Fn_002ead20)(u32, u32, u32);
typedef void (*Fn_002ebc38)(u32, u32, f32);
typedef void (*Fn_002ecdb0)(u32);
typedef void (*Fn_002ecdf8)(u32, u32);
typedef void (*Fn_002ece48)(u32, u32);
typedef void (*Fn_002ed478)(u32);
typedef void (*Fn_002f0798)(u32);
typedef void (*Fn_002f07c8)(u32);
extern "C" u32 YS__INDICATION__exec(...) asm("YS__INDICATION__exec");

// Runs the player's command hint update, if it has one.
void func_00178888(u32 player) {
    u32 indication = YS_PLAYER(player)->indication;
    if (indication != 0u) {
        YS__INDICATION__exec(indication);
    }
}
}  // namespace q15

// 001788b8 (src/anon/batch_w1815_nsa.cpp)
namespace q16 {
void YS__DAMAGE__static_init_destruct(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z32YS__DAMAGE__static_init_destructjjjj");
struct B178 { u16 id; u16 pad; u32 flags; };
struct D178 { u32 a; B178 b; };
struct O178 {
    void** vt; u8 p4[0xc]; u8 v10[16]; u8 p20[0x10c - 0x20]; u32 f10c; u8 p110[0x160 - 0x110]; u32 f160;
    u8 p164[0x7f8 - 0x164]; u32 f7f8; u8 p7fc[0xb44 - 0x7fc]; D178* b44; u32 b48;
};
void func_00179dd0(O178*, u16) asm("func_00179dd0");
void YS__SIGNAL__Call(s32, u16) asm("YS__SIGNAL__Call");
void* YS__PARTY__exec_command(O178*, B178*) asm("YS__PARTY__exec_command");
void YS__MISSION__score_on_exec(void*) asm("YS__MISSION__score_on_exec");
void YS__PLAYER__check_message_wall(O178*) asm("YS__PLAYER__check_message_wall");
void YS__PARTY__exec_hook(O178*) asm("YS__PARTY__exec_hook");
static inline __attribute__((always_inline)) u32 tA(u32 x) { return x & 4; }
static inline __attribute__((always_inline)) u32 tB(u32 x) { return x & 8; }
static inline __attribute__((always_inline)) u32 tC(u32 x) { return x & 0x10; }
static inline __attribute__((always_inline)) bool busyC(u32 x) { return tA(x) || tB(x) || tC(x); }

// VU0 asm: zero a 128-bit vector (vsub + sqc2), no C equivalent.
void YS__PLAYER___OVR_exec(O178* o) {
    if (!(o->f7f8 & 4)) {
        ((void (*)(O178*))o->vt[0x90 / 4])(o);
        D178* p = o->b44;
        if (p->b.id) {
            o->b48 = 0;
            if (p->b.flags & 0x10) func_00179dd0(o, p->b.id);
            YS__SIGNAL__Call(31, o->b44->b.id);
        }
        void* cmdResult = YS__PARTY__exec_command(o, o->b44 ? &o->b44->b : 0);
        if (cmdResult) {
            o->f10c &= ~2;
            YS__MISSION__score_on_exec(cmdResult);
        }
        u32 x = o->f160;
        bool b = busyC(x);
        if (!b && (s32)x >= 0) {
            asm volatile("vsub.xyzw $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" :: "r"(o->v10) : "memory");
        }
        YS__PLAYER__check_message_wall(o);
    }
    YS__PARTY__exec_hook(o);
}
}  // namespace q16

// 001789b8 (src/anon/batch_w63.cpp)
namespace q17 {
typedef void (*VFn)(void*);
s32 dk__ObjCamera__isSubjective(u32) asm("dk__ObjCamera__isSubjective");
s32 YS__OBJ__can_control(u32) asm("YS__OBJ__can_control");  // vtable_call_slot64_flags
void YS__OBJ__add_rot(u32, f32) asm("YS__OBJ__add_rot");
void YS__PARTY___OVR_post_exec(u32) asm("YS__PARTY___OVR_post_exec");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
typedef void (*VFn3)(void*, void*, void*);

// Player post-update: in first-person view, when he can be controlled, turns him left or right by
// input flags 0x100000/0x200000, then runs the party post-update.
void YS__PLAYER___OVR_post_exec(u32, u32, u32, u32) asm("_Z26YS__PLAYER___OVR_post_execjjjj");
void YS__PLAYER___OVR_post_exec(u32 player, u32, u32, u32) {
    if (dk__ObjCamera__isSubjective(player) && YS__OBJ__can_control(player)) {
        u64 fl = *YS_PLAYER(player)->field_b38;
        if (fl & 0x100000) YS__OBJ__add_rot(player, dk_vsync_func_frame_time * -0.052359879f);
        else if (fl & 0x200000) YS__OBJ__add_rot(player, dk_vsync_func_frame_time * 0.052359879f);
    }
    YS__PARTY___OVR_post_exec(player);
}
}  // namespace q17

// 00178a50 (src/anon/batch_w64.cpp)
namespace q18 {
typedef void (*VFn)(void*);
typedef s32 (*IFn)(void*);
s32 func_00190140(u8*) asm("func_00190140");
void dk__ReactionCamera__create(u8*) asm("dk__ReactionCamera__create");

// Moves the camera for a player command: starts the reaction camera or aims at the lock-
// on target, by the command's camera type.
void YS__PLAYER__exec_command_camera(u8* p, u8* q) {
    if (!func_00190140((u8*)&YS_PLAYER(p)->command->field_c)) return;
    switch (q[29]) {
    case 1:
        dk__ReactionCamera__create((u8*)&YS_PLAYER(p)->command->field_c);
        break;
    case 3:
        if (YS_PLAYER(p)->lockon && func_00190140(YS_PLAYER(p)->lockon + 4))
            dk__ReactionCamera__create(YS_PLAYER(p)->lockon + 4);
        break;
    }
}
}  // namespace q18

// 00178ae8 (src/anon/batch_w1819.cpp)
namespace q19 {
struct S2 { u16 a; u16 id; };
struct B { u8 pad[6]; u16 h; u8 pad2[4]; s32 v; };
struct A { u8 pad[0xb44]; B* b; };
void YS__PLAYER__exec_reaction_command(A*, S2*) asm("YS__PLAYER__exec_reaction_command");
void YS__PLAYER__move_stop(A*) asm("YS__PLAYER__move_stop");
void YS__PLAYER__savemenu(A*, s32) asm("YS__PLAYER__savemenu");
void YS__SIGNAL__Call(u32, s32) asm("YS__SIGNAL__Call");
void YS__SYSRC__check(s32, A*, void*) asm("YS__SYSRC__check");
void YS__SYSRC__talk(s32, A*, void*) asm("YS__SYSRC__talk");
void YS__TREASURE_BOX__open(s32, A*) asm("YS__TREASURE_BOX__open");

// Runs a field command chosen by the player from the command menu: talk, check,
// signal call, save menu, opening a treasure chest or a reaction command.
void YS__PLAYER___OVR_exec_command_player(A* a, S2* m) {
    switch (m->id) {
    case 0x1f:
        YS__PLAYER__move_stop(a);
        YS__SYSRC__talk(a->b->v + 0x500, a, &a->b->v);
        return;
    case 0x1e:
        YS__PLAYER__move_stop(a);
        YS__SYSRC__check(a->b->v + 0x500, a, &a->b->v);
        return;
    case 0x7f:
        YS__SIGNAL__Call(a->b->h, 0);
        return;
    case 0x37:
        YS__PLAYER__savemenu(a, a->b->v);
        return;
    case 0x20:
        YS__TREASURE_BOX__open(a->b->v, a);
        return;
    default:
        YS__PLAYER__exec_reaction_command(a, m);
        return;
    }
}
}  // namespace q19

// 00178bf0 (src/anon/batch_w82.cpp)
namespace q20 {
extern u8 saveram_battle[] asm("saveram_battle");
struct V82z { f32 v[4]; } __attribute__((aligned(16)));
static inline void VZero82(void* p) { asm volatile("vsub.xyzw $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(p) : "memory"); }
s32 func_00181a70(u8*) asm("func_00181a70");
void YS__SAVERAM_BATTLE__inc_rccount(u8*, u16) asm("YS__SAVERAM_BATTLE__inc_rccount");
s32 YS__OBJ__is_valid(u32) asm("YS__OBJ__is_valid");  // list_contains_ptr
void YS__PARTY__reset_combo(u8*) asm("YS__PARTY__reset_combo");  // set_bytes_2820_2821
void func_0016bae8(u32, u8*, u16, u8*) asm("func_0016bae8");
void func_0016bd60(u8*, s32) asm("func_0016bd60");

// Runs a reaction command `rcmd` for the player: counts it in save data, resets
// the combo, stops movement and starts the reaction's action.
void YS__PLAYER__exec_reaction_command(u8* player, u8* rcmd)
{
    YsPlayerCommand* t;
    if (((YsReactionCmd*)rcmd)->rc_id && func_00181a70(player))
        YS__SAVERAM_BATTLE__inc_rccount(saveram_battle, ((YsReactionCmd*)rcmd)->rc_id);
    if (!YS__OBJ__is_valid(YS_PLAYER(player)->command->field_c)) return;
    YS__PARTY__reset_combo(player);  // set_bytes_2820_2821
    switch (rcmd[37]) {
    case 0:
        break;
    case 1:
        if (YS_PLAYER(player)->ctl_player->field_4) func_0016bd60(player, 0);
        VZero82(YS_PLAYER(player)->field_ad0);
        break;
    case 2: {
        V82z tmp;
        VZero82(YS_PLAYER(player)->vel);
        VZero82(&tmp);
        {
            YsPlayerC* o = YS_PLAYER(player)->ctl_player;
            (*(void (**)(YsPlayerC*, u8*, V82z*))(o->vt + 8))(o, player, &tmp);
        }
        VZero82(YS_PLAYER(player)->field_ad0);
        break;
    }
    }
    t = YS_PLAYER(player)->command;
    func_0016bae8(t->field_c, player, t->field_4, (u8*)&t->field_c);
}
}  // namespace q20

// 00178cf8 (src/anon/batch_w6.cpp)
namespace q21 {
void ys_area_read(void* task) asm("_ZN2YS8AreaReadEP4TASK");
void ys_prepare_scene(void) asm("_ZN2YS5EVENT12PrepareSceneEv");
u32 ys_is_mark_history(void) asm("_ZN2YS8FIELDOBJ15is_mark_historyEv");
u32 ys_can_end(void) asm("_ZN2YS9SACRIFICE6CanEndEv");
void func_00170888(void*) asm("func_00170888");
void func_001badd8(void) asm("func_001badd8");
void func_001afaf0(void*) asm("func_001afaf0");

// Zero three VU0 vectors.
void YS__PLAYER__move_stop(u8* p) {  // clear_vecs_three
    asm volatile("vsub.xyzw $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(YS_PLAYER(p)->vel) : "memory");
    asm volatile("vsub.xyzw $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(YS_PLAYER(p)->command->move_vec) : "memory");
    asm volatile(".set noreorder\n\tvsub.xyzw $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(p + 16) : "memory");
}
}  // namespace q21

// 00178d28 (src/anon/batch_w98.cpp)
namespace q22 {
struct Tmp178 { u8 pad[112]; };
u8* func_00176fb0(u8*, s32) asm("func_00176fb0");
s32 YS__PARTYATTACK__is_active(u8*, u8*) asm("YS__PARTYATTACK__is_active");
void YS__CHOOSE_ATTACK__CHOOSE_ATTACK(Tmp178*, u8*, u32) asm("YS__CHOOSE_ATTACK__CHOOSE_ATTACK");
u8* YS__CHOOSE_ATTACK__get_attack(Tmp178*) asm("YS__CHOOSE_ATTACK__get_attack");
void YS__PARTY__partyattack(u8*, u8*, u32) asm("YS__PARTY__partyattack");
void YS__MOTION__start_2(u8*, u16, f32, f32) asm("YS__MOTION__start_2");
void func_0017f5e0(u8*, s32, s32, f32, f32) asm("func_0017f5e0");
void YS__MISSION__score_on_attack(u8*) asm("YS__MISSION__score_on_attack");
void func_00178e80(void) asm("func_00178e80");
extern u8* D_00351068 asm("D_00351068");

// Picks or builds the effect entry for this object, then applies it.
void YS__PLAYER___OVR_attack(u8* p) {
    u8* m = YS_PLAYER(p)->motion;
    u8* e = 0;
    if (YS_MOTION(m)->cur == 42) {
        e = func_00176fb0(p, 39);
        if (e && !YS__PARTYATTACK__is_active(e, p)) e = 0;
    }
    u32 k = YS_PLAYER(p)->ctl_player->field_4;
    if ((k ^ 0x16) == 0 || (k ^ 0x1a) == 0) {
        e = func_00176fb0(p, 41);
        if (e && !YS__PARTYATTACK__is_active(e, p)) e = 0;
    }
    if (!e) {
        Tmp178 t;
        YS__CHOOSE_ATTACK__CHOOSE_ATTACK(&t, p, (u32)YS_PLAYER(p)->lockon + 4);
        e = YS__CHOOSE_ATTACK__get_attack(&t);
    }
    YS__PARTY__partyattack(p, e, (u32)YS_PLAYER(p)->lockon + 4);
    if (YS_PLAYER(p)->ctl_player->flags_8 & 0x20) {
        u16 id = ((YsAttackEntry*)e)->id;
        if (id > 210) {
        YS__MOTION__start_2(D_00351068 + 320, id, 0.0f, 0.0f);
        func_0017f5e0(D_00351068 + 320, 0, 0, 0.0f, 0.0f);
        YS_PLAYER(m - 320)->motion_callback = (void*)func_00178e80;
        }
    }
    YS__MISSION__score_on_attack(e);
}
}  // namespace q22

// 00178e80 .. 00178eb0 (never written before; PLAYER vtable entries)
namespace q_8e80 {
extern u8* D_00351068 asm("D_00351068");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");
s32 YS__PARTY__reset_combo(u8*) asm("YS__PARTY__reset_combo");
s32 YS__PLAYER__ability_lkdash(u8*) asm("YS__PLAYER__ability_lkdash");
s32 YS__PLAYER__ability_glide(u8*) asm("YS__PLAYER__ability_glide");
s32 YS__PLAYER__ability_attack(u8*, s32) asm("YS__PLAYER__ability_attack");
s32 YS__PLAYER___OVR_ability_2(u8*) asm("YS__PLAYER___OVR_ability_2");
s32 YS__PLAYER__ability_dodgeroll(u8*) asm("YS__PLAYER__ability_dodgeroll");
s32 YS__PLAYER__ability_airslide(u8*) asm("YS__PLAYER__ability_airslide");

static inline bool BitTest(u32 v, u32 m) { return (v & m) != 0; }

static inline bool Moving(u8* o) { u32 fl = YS_PLAYER(o)->flags_160; return BitTest(fl, 4) || BitTest(fl, 8) || BitTest(fl, 0x10); }
// 00178e80: reset the player's motion
void func_00178e80(void) asm("func_00178e80");
void func_00178e80(void) {
    YS__MOTION__start_2(D_00351068 + 320, 0, 0.0f, 0.0f);
}

// 00178eb0: the player's command decision chain
s32 func_00178eb0(u8* o) asm("func_00178eb0");
s32 func_00178eb0(u8* o) {
    if (YS_PLAYER(o)->ctl_player->flags_8 & 0x800) return 0;
    if (Moving(o)) YS__PARTY__reset_combo(o);
    s32 result = 0;
    if (YS__PLAYER__ability_lkdash(o) || YS__PLAYER__ability_glide(o) || YS__PLAYER__ability_attack(o, 37) || YS__PLAYER__ability_attack(o, 12) ||
        YS__PLAYER__ability_attack(o, 38) || (YS_PLAYER(o)->movement[3] == 0.0f && YS__PLAYER___OVR_ability_2(o)) || YS__PLAYER__ability_dodgeroll(o) ||
        YS__PLAYER__ability_airslide(o) || YS__PLAYER___OVR_ability_2(o))
        result = 1;
    return result;
}
}  // namespace q_8e80

// 00178fe8 (src/anon/batch_w1800.cpp)
namespace q23 {
struct Cc30Obj { u8 pad[0x104]; s32 action; u32 flags108; u8 pad2[0x140 - 0x10c]; u8 mot[0x28]; u32 flags168; };
struct Fe8Atk { u32 x0; u32 b0 : 1; u32 b1 : 1; u32 combo : 1; bool isCombo() { return combo; } };
struct Fe8Party { u8 pad[0x108]; u32 f108; u8 pad2[0x160 - 0x10c]; u32 f160; u32 pad3; u32 f168; u8 pad4[0xb40 - 0x16c]; s32 fb40; bool chk108(u32 m) { return (f108 & m) != 0; } u32 get108(u32 m) { return f108 & m; } };
/* 0017cc30 */
void motion_start_or_capture(u8*, s32, f32) asm("motion_start_or_capture");
void cc30_17f488(u8*, s32, f32, f32) asm("_Z19YS__MOTION__start_2iiff");
void cc30_push(u8*, s32, f32, f32, void*) asm("_ZN2YS6MOTION4pushEiffPFvPNS_3OBJEE");
s32 cc30_is_exist(u8*, s32) asm("_ZN2YS6MOTION8is_existEi");
void cc30_change_action(Cc30Obj*, u32) asm("_ZN2YS3OBJ13change_actionENS_6ACTION2IDE");
void YS__ACTION_JUMP___land(u32, Cc30Obj*, u32, u32) asm("_Z22YS__ACTION_JUMP___landjjjj");
void YS__ACTION_JUMP___land(u32 a0, Cc30Obj* o, u32 act, u32 a3) asm("YS__ACTION_JUMP___land");
/* 001cb0a8 */
void* b0a8_current(void) asm("_ZN2Ti8MGPlayer7currentEv");
/* 00178fe8 */
Fe8Atk* fe8_get_partyattack(Fe8Party*, s32) asm("_ZN2YS5PARTY15get_partyattackEi");
bool fe8_is_combo_finish(Fe8Party*, s32) asm("_ZN2YS5PARTY15is_combo_finishEi");
bool YS__PARTYATTACK__is_active(Fe8Atk*, Fe8Party*) asm("YS__PARTYATTACK__is_active");
bool YS__PARTY__check_combo_continue(Fe8Party*, bool) asm("YS__PARTY__check_combo_continue");
void YS__PARTY__partyattack(Fe8Party*, Fe8Atk*, s32) asm("YS__PARTY__partyattack");

// Runs ability attack slot `i` if it is active and the combo rules allow it (combo
// attack or combo not finished, attack input pressed, combo may continue). Returns 1 if
// the attack started.
bool YS__PLAYER__ability_attack(Fe8Party* self, s32 i) {
    Fe8Atk* a = fe8_get_partyattack(self, i);
    if (a) {
        if (YS__PARTYATTACK__is_active(a, self)) {
            if (a->isCombo() || !fe8_is_combo_finish(self, 0)) {
                if ((self->f160 & 0x400) || (self->f168 & 0x20)) {
                    if (YS__PARTY__check_combo_continue(self, self->chk108(0x2000000))) {
                        YS__PARTY__partyattack(self, a, self->fb40 + 4);
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
}  // namespace q23

// 001790c0 (src/anon/batch_w61.cpp)
namespace q24 {
union HP;
u8* dmatag_add_call(HP*, u32, u32, u32, u32) asm("_Z15dmatag_add_calljjjj");
u32 YS__SAVERAM_BATTLE__get_partram(u32, u32, u32, u32) asm("_Z31YS__SAVERAM_BATTLE__get_partramjjjj");
void skateboard_static_init(u32, u32, u32, u32) asm("_Z22skateboard_static_initjjjj");
u8* func_00176fb0(u8*, u32) asm("func_00176fb0");
s32 YS__PARTYATTACK__is_active(u8*, u8*) asm("YS__PARTYATTACK__is_active");
s32 YS__OBJ__can_control(u8*) asm("YS__OBJ__can_control");  // vtable_call_slot64_flags
void YS__PARTY__partyattack(u8*, u8*, u32) asm("YS__PARTY__partyattack");

// Player ability: starts a party attack (team attack) when one is ready and allowed.
s32 YS__PLAYER___OVR_ability_2(u8* player) {
    u8* partyAttack = func_00176fb0(player, 11);
    if (partyAttack && YS__PARTYATTACK__is_active(partyAttack, player) && YS__OBJ__can_control(player)) {
        YS__PARTY__partyattack(player, partyAttack, (u32)YS_PLAYER(player)->lockon + 4);
        asm volatile("vsub.xyzw $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(player + 16) : "memory");
        return 1;
    }
    return 0;
}
}  // namespace q24

// 00179148 (src/anon/batch_w1775.cpp)
namespace q25 {
struct W1775Ctl { u8 pad[8]; u32 flags; };
struct W1775Obj { u8 pad0[0xc]; W1775Ctl* ctl; u8 pad10[0x160 - 0x10]; u32 flags160; };
s32 YS__OBJ__is_jump(W1775Obj*) asm("YS__OBJ__is_jump");
s32 YS__OBJ__can_control(W1775Obj*) asm("YS__OBJ__can_control");
u8 YS__PLAYER__ability_airslide_sub(W1775Obj*, void*) asm("YS__PLAYER__ability_airslide_sub");
static inline bool W1775_CtlBusy(W1775Obj* o) { return (o->ctl->flags & 2) || (o->flags160 & 0x40); }
static inline bool W1775_CanAct(W1775Obj* o) { bool r = false; if (YS__OBJ__is_jump(o) || W1775_CtlBusy(o)) r = true; return !r; }

// Player air slide: tries it if the player can act and is under control.
s32 YS__PLAYER__ability_airslide(W1775Obj* o) {
    if (W1775_CanAct(o)) {
        if (YS__OBJ__can_control(o)) return YS__PLAYER__ability_airslide_sub(o, (u8*)o + 0x10);
        return 0;
    }
    return 0;
}
}  // namespace q25

// 001791e8 (src/anon/batch_w99.cpp)
namespace q26 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct V1791 {
    f32 x, y, z, w;
    V1791& operator=(const V1791& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));

static inline V1791 operator*(const V1791& v, f32 s)
{
    V1791 r;
    asm("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
        : : "r"(&r), "r"(&v), "f"(s) : "$8", "memory");
    return r;
}

union W1791 { f32 f; u32 u; };
struct D1791 { u8 pad[12]; f32 f12; f32 scale; f32 f20; f32 f24; f32 f28; };
u32 func_00177860(u8*) asm("func_00177860");
s32 YS__ABILITY__get_level(u32, s32) asm("YS__ABILITY__get_level");
D1791* to_1ce2a0_index_minus1(s32) asm("to_1ce2a0_index_minus1");  // to_1ce2a0_index_minus1
void func_0016aef0(u8*, V1791*) asm("func_0016aef0");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");
void YS__OBJ__start_pax(u8*, s32, s32, s32, s32) asm("YS__OBJ__start_pax");
void func_0016bd60(u8*, s32) asm("func_0016bd60");
void func_00176a60(u8*, f32) asm("func_00176a60");

// Starts the Aerial Dodge / air slide ability: velocity scales with the ability
// level, starts the motion and effect. Returns nonzero if it started.
s32 YS__PLAYER__ability_airslide_sub(u8* o, V1791* v) asm("YS__PLAYER__ability_airslide_sub");
s32 YS__PLAYER__ability_airslide_sub(u8* o, V1791* v)
{
    s32 n = YS__ABILITY__get_level(func_00177860(o), 1);
    if (n > 0) {
    D1791* d = to_1ce2a0_index_minus1(n);  // to_1ce2a0_index_minus1
    *(V1791*)YS_PLAYER(o)->vel = *v * d->scale;
    YS_PLAYER(o)->field_f0 = d->f20;
    YS_PLAYER(o)->field_f4 = d->f12;
    YS_PLAYER(o)->field_f8 = d->f24;
    func_0016aef0(o, v);
    YS__MOTION__start_2(o + 320, 203, 0.0f, 0.0f);
    if (n >= 2) YS__OBJ__start_pax(o, n + 108, 1, 0, 0);
    func_0016bd60(o, 16);
    ((W1791*)&YS_PLAYER(o)->flags_10c)->u |= 4;
    func_00176a60(o, d->f28);
    return 1;
    }
    return 0;
}

}  // namespace q26

// 00179308 (src/anon/batch_w94.cpp)
namespace q27 {
u32 func_00177860(u8*) asm("func_00177860");
s32 YS__ABILITY__get_level(u32, s32) asm("YS__ABILITY__get_level");
s32 YS__OBJ__is_jump(u8*) asm("YS__OBJ__is_jump");  // obj_is_enabled
s32 YS__OBJ__can_control(u8*) asm("YS__OBJ__can_control");  // vtable_call_slot64_flags
u8* to_1ce2a0_index_minus1(s32) asm("to_1ce2a0_index_minus1");  // to_1ce2a0_index_minus1
f32 func_00184a90(u8*) asm("func_00184a90");
u8* YS__OBJ__get_pos(u8*) asm("YS__OBJ__get_pos");  // obj_get_attach_or_alt
void func_0016bd60(u8*, s32) asm("func_0016bd60");
static inline u8 busy(u8* p) {
    u8 result = 0;
    if ((YS_PLAYER(p)->ctl_player->flags_8 & 2) || (YS_PLAYER(p)->flags_160 & 0x40)) result = 1;
    return result;
}

// Starts Glide when Sora has the Glide ability, is in the air, can be controlled and is
// high enough above the ground for its level. Returns 1 if gliding starts.
s32 YS__PLAYER__ability_glide(u8* p) {
    s32 glideLevel = YS__ABILITY__get_level(func_00177860(p), 3);
    if (glideLevel > 0 && !busy(p) && YS__OBJ__is_jump(p) && YS__OBJ__can_control(p)) {  // obj_is_enabled
        u8* e = to_1ce2a0_index_minus1(glideLevel);  // to_1ce2a0_index_minus1
        f32 d = func_00184a90(p) - ((f32*)YS__OBJ__get_pos(p))[1] > 0.0f
                    ? func_00184a90(p) - ((f32*)YS__OBJ__get_pos(p))[1] : 0.0f;
        if (((YsAbilityLevel*)e)->glide_min_height < d) {
            YS_PLAYER(p)->field_f0_ptr = e;
            if (YS_PLAYER(p)->movement[3] == 0.0f) func_0016bd60(p, 17);
            else func_0016bd60(p, 18);
            YS_PLAYER(p)->flags_10c |= 4;
            return 1;
        }
    }
    return 0;
}
}  // namespace q27

// 00179450 (src/anon/batch_w80.cpp)
namespace q28 {
struct U0_Sub { u32 f0; u32 f4; u32 f8; };
struct U0_Act { u8 pad[12]; U0_Sub* sub; u8 pad2[12]; f32 f28; u8 pad3[352 - 32]; u32 f352; u8 pad4[2896 - 356]; s32 state; };
struct U0_Mot { u8 pad[20]; u32 f20; };
struct HasF4 { u32 f0; f32 f4; };
struct U11_CurObj { u8 pad[24]; u8 sub[184]; u32 f208; u8 pad2[392 - 212]; u32 f392; u8 pad3[405 - 396]; u8 f405; u8 pad4[2]; u8* f408; u8 pad5[428 - 412]; u32 f428; u32 f432; };
struct U21_DObj;
struct U21_DObjVt { void (*dtor)(U21_DObj*); };
struct U21_DObj { U21_DObjVt* vt; u8 pad[340]; };
#define U21_W80_DTOR_ARR(base, off, n) \
    if ((u32)(base) != (u32)-(off)) { \
        U21_DObj* e_ = (U21_DObj*)((base) + (off)) + (n); \
        U21_DObj* b_ = (U21_DObj*)((base) + (off)); \
        for (;;) { \
            if (b_ == e_) break; \
            e_--; \
            e_->vt->dtor(e_); \
        } \
    }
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
struct U24_W80Vec {
    f32 x, y, z, w;
    U24_W80Vec& operator=(const U24_W80Vec& v) {
        if (this != &v) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&v) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct U24_W80Param { u32 a, b, c, d, e; };
struct U24_W80Eff { u8 pad[64]; U24_W80Vec pos; u8 pad2[100 - 80]; U24_W80Param prm; };
struct U24_W80Own { u8 pad[2548]; u8* heap; };
s32 YS__OBJ__is_jump(U0_Act*) asm("YS__OBJ__is_jump");  // obj_is_enabled
s32 YS__OBJ__can_control(U0_Act*) asm("YS__OBJ__can_control");  // vtable_call_slot64_flags
U0_Mot* func_00177860(U0_Act*) asm("func_00177860");
void func_0016bd60(U0_Act*, u32) asm("func_0016bd60");
HasF4* YS__OBJ__get_pos(void*) asm("YS__OBJ__get_pos");  // obj_get_attach_or_alt
void TASK_MANAGER__create_thread(u32, u32, u32, void (*)(void), u32) asm("TASK_MANAGER__create_thread");
U23_W80Vec* w80_pos_vec(void*) asm("YS__OBJ__get_pos");
void Ts__TRINITY_SHOT_EFFECT__setup_2(U24_W80Eff*, U24_W80Own*, u32, u32, void (*)(void)) asm("Ts__TRINITY_SHOT_EFFECT__setup_2");
void w80_MenuCursor_Create(U11_CurObj* c, u32 a1, u32 a2, u32 a3, u32 sprA, u32 t1, u32 t2, s32 t3, u32 st) asm("_ZN2Tz10MenuCursor6CreateEz");
void w80_JmBattle_LeaveAllInner(void) asm("_ZN2Tz8JmBattle13LeaveAllInnerEv");
static inline bool func_00179450_flag(U0_Act* a) { return (a->sub->f8 & 2) || (a->f352 & 0x40); }
static inline bool func_00179450_busy(U0_Act* a) { bool b = YS__OBJ__is_jump(a) || func_00179450_flag(a); return b == false; }

// Starts action 22 and returns 1 when the player is in state 7, func_00179450_busy is nonzero, it
// can be controlled, f28 is positive and ability flag 0x40 is set; else 0.
s32 YS__PLAYER__ability_lkdash(U0_Act* a) {
    if (a->state == 7) {
        if (!func_00179450_busy(a)) return 0;
        if (a->sub->f4 == 0 && YS__OBJ__can_control(a)) {  // vtable_call_slot64_flags
            if (!(a->f28 > 0.0f)) return 0;
            if (func_00177860(a)->f20 & 0x40) {
                func_0016bd60(a, 22);
                return 1;
            }
        }
    }
    return 0;
}
}  // namespace q28

// 00179530 (src/anon/batch_w100.cpp)
namespace q29 {
u32 func_00177860(u8*) asm("func_00177860");
s32 YS__ABILITY__get_level(u32, s32) asm("YS__ABILITY__get_level");
s32 YS__OBJ__is_jump(u8*) asm("YS__OBJ__is_jump");  // obj_is_enabled
s32 YS__OBJ__can_control(u8*) asm("YS__OBJ__can_control");  // vtable_call_slot64_flags
void func_0016aef0(u8*, u8*) asm("func_0016aef0");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");
void func_0017f5e0(u8*, s32, s32, f32, f32) asm("func_0017f5e0");
u8* to_1ce2a0_index_minus1(s32) asm("to_1ce2a0_index_minus1");  // to_1ce2a0_index_minus1
void func_00176a60(u8*, f32) asm("func_00176a60");
static inline bool IsLocked(u8* o) {
    bool result = false;
    if ((YS_PLAYER(o)->ctl_player->flags_8 & 2) || (YS_PLAYER(o)->flags_160 & 0x40)) result = true;
    return result;
}
static inline bool IsBusy(u8* o) {
    bool result = false;
    if (YS__OBJ__is_jump(o) || IsLocked(o)) result = true;
    return result;
}
static inline bool CanAct3(u8* o) { return !IsBusy(o); }

// Dodge Roll ability: when owned and Sora can act, turns him and starts the roll motion.
s32 YS__PLAYER__ability_dodgeroll(u8* o) {
    s32 n = YS__ABILITY__get_level(func_00177860(o), 4);
    if (n > 0 && CanAct3(o) && YS__OBJ__can_control(o)) {  // vtable_call_slot64_flags
        func_0016aef0(o, o + 16);
        YS__MOTION__start_2(o + 320, 209, 0.0f, 0.0f);
        func_0017f5e0(o + 320, 0, 0, 0.0f, 0.0f);
        func_00176a60(o, ((YsAbilityLevel*)to_1ce2a0_index_minus1(n))->field_40);
        return 1;
    }
    return 0;
}
}  // namespace q29

// 00179648 (src/anon/batch_w55.cpp)
namespace q30 {
typedef void (*CbW55)(u8*, u32);
void YS__RECOV__Exec(s32) asm("YS__RECOV__Exec");
void func_00177710(void) asm("func_00177710");
extern u8 save_data[] asm("save_data");
u8 func_0016c008(u32, s32) asm("func_0016c008");
s32 func_0016a070(u32) asm("func_0016a070");
s32 func_0016a020(u32) asm("func_0016a020");
void Tz__CampMenu__Start(s32, s32) asm("Tz__CampMenu__Start");
void func_002fd188(void (*)(void)) asm("func_002fd188");  // pool_alloc_block

// save_data fields written by the save menu entry.
struct SaveDataQ30 {
    u8 pad_0x0[0xe];
    u8 field_e;              // 0x000e
    u8 pad_0xf[0x248d];
    u32 flags_249c;          // 0x249c bit 0: opened from a save point of kind 14
};
YS_CHECK_OFFSET(SaveDataQ30, field_e, 0xe);
YS_CHECK_OFFSET(SaveDataQ30, flags_249c, 0x249c);

// Save point: heals the party, stores the save point id and opens the save menu.
void YS__PLAYER__savemenu(u32 a, u32 b) {
    YS__RECOV__Exec(7);
    func_00177710();
    SaveDataQ30* s = (SaveDataQ30*)save_data;
    s->field_e = func_0016c008(b, 1);
    if (func_0016a070(a) == 14) s->flags_249c |= 1;
    else s->flags_249c &= ~1;
    Tz__CampMenu__Start(1, func_0016a020(b) == 0x239 ? 0 : 2);
}
}  // namespace q30

// 001796e8 (src/anon/tiny_jal_wrappers_flex.cpp)
namespace q31 {
u32 YS__PLAYER__PadToMovement(u32, u32, u32, u32) asm("YS__PLAYER__PadToMovement");

// Player: turns the pad input into Sora's movement using the command block of the player
// and returns the result buffer.
u32 func_001796e8(u32 retBuf, u32 player, u32 a2, u32 a3) {
    u32 retBufCopy = retBuf, cmdBuf = player, r6 = a2, r7 = a3, result = 0u, savedRet = 0u;
    savedRet = retBufCopy;
    cmdBuf = (u32)YS_PLAYER(cmdBuf)->command;
    cmdBuf = (u32)((s32)cmdBuf + (2608));
    result = YS__PLAYER__PadToMovement(retBufCopy, cmdBuf, r6, r7);
    result = savedRet;
    return result;
}
}  // namespace q31

// 00179718 (src/anon/batch_w279.cpp)
namespace q32 {
struct W279Vq {
    f32 x, y, z, w;
    W279Vq& operator=(const W279Vq& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
u8* item_get_info(void*) asm("_ZN2Tz8ItemInfo7GetInfoEv");
s32 menu_get_mode(void) asm("_ZN2Tz8MenuBase7GetModeEv");
s32 cmtop_get_select_pos(s32) asm("_ZN2Tz5CmTop12GetSelectPosEi");
s32 cmtop_get_cur_pos(s32) asm("_ZN2Tz5CmTop9GetCurPosEi");
s32 jm_report_get_data(u32) asm("_ZN2Tz8JmReport7GetDataEj");
u8* party_get_sheet(void*, s32) asm("_ZN2Tz9PartyInfo8GetSheetEi");
s32 map_is_pax_exist(void) asm("_ZN2dk3Map10isPaxExistEv");
void* map_get_pax(void) asm("_ZN2dk3Map6getPaxEv");
s32 effect_is_alive(void*) asm("_ZN3ryj6EFFECT8is_aliveEv");
void effect_kill(void*) asm("_ZN3ryj6EFFECT4killEv");
W279Vq* effect_pos(void*) asm("_ZN3ryj6EFFECT3posEv");
W279Vq* effect_angle(void*) asm("_ZN3ryj6EFFECT5angleEv");
s32 pax_search_id(void*, u64) asm("_ZN3ryj3PAX9search_idEy");
void* ryj__PAX__start(void*, s32, s32, s32, s32, s32) asm("ryj__PAX__start");  // scan_list_by_half
W279Vq octree_get_normal(u16, bool) asm("_ZN2dk6Octree9getNormalEtb");
W279Vq YS__MATH__VectorToAngle(const W279Vq&) asm("YS__MATH__VectorToAngle");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
typedef void (*W279VFn1)(u8*, s32);

// Per-frame update of the player's barrier effect: when the barrier id changes
// it kills the old effect and starts the matching map PAX effect, then places it
// on the ground normal at the barrier position until its timer runs out.
void YS__PLAYER__exec_barrier_effect(u8* o) {
    if (!map_is_pax_exist()) return;
    if (YS_PLAYER(o)->barrier_effect) {
        if (!effect_is_alive(YS_PLAYER(o)->barrier_effect)) {
            effect_kill(YS_PLAYER(o)->barrier_effect);
            YS_PLAYER(o)->barrier_effect = 0;
        }
    }
    u32 id = YS_PLAYER(o)->barrier_id;
    if (id != 0xffff) {
        if (YS_PLAYER(o)->barrier_effect == 0 && id != YS_PLAYER(o)->applied_barrier_id) {
            s32 k = pax_search_id(map_get_pax(), 1);
            if (k >= 0) {
                void* h = ryj__PAX__start(map_get_pax(), k, 0, 2, 40000, 0);  // scan_list_by_half
                YS_PLAYER(o)->barrier_effect = h;
                if (h) {
                    W279Vq n = octree_get_normal(id, 0);
                    *effect_pos(YS_PLAYER(o)->barrier_effect) = *(W279Vq*)YS_PLAYER(o)->barrier_pos;
                    *effect_angle(YS_PLAYER(o)->barrier_effect) = YS__MATH__VectorToAngle(n);
                }
            }
            s32 barrierId = YS_PLAYER(o)->barrier_id;
            YS_PLAYER(o)->applied_barrier_id = barrierId;
            ((W279VFn1*)YS_PLAYER(o)->vt_bytes)[37](o, barrierId);
        }
        YS_PLAYER(o)->barrier_timer = 30.0f;
    } else {
        f32 t = YS_PLAYER(o)->barrier_timer;
        if (0.0f < t) {
            f32 remain = t - dk_vsync_func_frame_time;
            YS_PLAYER(o)->barrier_timer = remain;
            if (remain <= 0.0f) YS_PLAYER(o)->applied_barrier_id = id;
        }
    }
}
}  // namespace q32

// 00179898 (never written before; PLAYER vtable entry)
namespace q_9898 {
// Records reached through the reflect argument (only the fields read here).
struct ReflTarget { u8 pad_0x0[0xaa4]; u32 field_aa4; };
struct ReflSrc { u8 pad_0x0[0x20]; u16 field_20; };
struct ReflHit {
    u8 pad_0x0[0xc];
    ReflTarget* target;      // 0x0c
    u8 pad_0x10[0x18];
    ReflSrc* src;            // 0x28
};
YS_CHECK_OFFSET(ReflTarget, field_aa4, 0xaa4);
YS_CHECK_OFFSET(ReflSrc, field_20, 0x20);
YS_CHECK_OFFSET(ReflHit, target, 0xc);
YS_CHECK_OFFSET(ReflHit, src, 0x28);
void YS__PARTY___OVR_exec_reflect(u8*, u8*, ReflHit**) asm("YS__PARTY___OVR_exec_reflect");
// Player reflect hit: runs the party reflect and copies the attack source's value to the target.
void func_00179898(u8* a, u8* b, ReflHit** c) asm("func_00179898");
void func_00179898(u8* a, u8* b, ReflHit** c) {
    YS__PARTY___OVR_exec_reflect(a, b, c);
    if (c) {
        ReflHit* x = *c;
        x->target->field_aa4 = x->src->field_20;
    }
}
}  // namespace q_9898

// 001798d8 (src/anon/batch_wcx2.cpp)
namespace q_98d8 {
struct Tune37 { u8 pad[96]; f32 f96; f32 f100; u8 pad2[12]; f32 f116; };
extern Tune37* D_00352130__67414 asm("ys_pref_player");
struct Sub37 { u8 pad[431]; u8 st; u8 pad2[4]; f32 f436; };
struct Arg37 { u8 pad[41]; u8 k; };
u8* func_0017df58(s32) asm("func_0017df58");
s32 YS__OBJ__is_exist(u8*) asm("YS__OBJ__is_exist");
void func_0016cce8__67414(u32, s32, u32*, s32, s32) asm("func_0016cce8");
void YS__PLAYER__add_drive(u8*, f32) asm("YS__PLAYER__add_drive");
void func_001a1b68__67414(Sub37*, f32) asm("YS__SHEET__add_drive_time");
void YS__PARTY___OVR_attack_callback(u8*, u8*, u32, Arg37*) asm("YS__PARTY___OVR_attack_callback");
// Override called when the player's attack hits `t`: first sends the hit to both party members'
// script VMs, then, when the attack has a gauge value and the target allows it, adds drive gauge
// (or lowers the form gauge in sheet state 2). Ends with the generic party attack callback.
void YS__PLAYER___OVR_attack_callback(u8* o, u8* t, u32 v, Arg37* a) asm("YS__PLAYER___OVR_attack_callback");
void YS__PLAYER___OVR_attack_callback(u8* o, u8* t, u32 v, Arg37* a)
{
    for (s32 i = 0; i < 2; i++) {
        u8* e = func_0017df58(i);
        if (!e) continue;
        if (!YS__OBJ__is_exist(e)) continue;
        if (!YS_PARTY(e)->vm) continue;
        u32 m[2];
        m[0] = (u32)t;
        m[1] = v;
        func_0016cce8__67414(YS_PARTY(e)->vm, 15, m, 2, 0);
    }
    if (a->k && (YS_PARTY(t)->flags_588 & 0x10)) {
        u32 fl = YS_PARTY(t)->flags_588;
        f32 f = a->k;
        Sub37* s = (Sub37*)YS_PLAYER(o)->sheet;
        switch (s->st) {
        case 3:
            if (s->f436 == 0.0f) break;
        case 1:
            if (fl & 0x800) f *= D_00352130__67414->f96;
            YS__PLAYER__add_drive(o, f);
            break;
        case 2:
            f = -f * D_00352130__67414->f116;
            if (fl & 0x800) f *= D_00352130__67414->f100;
            func_001a1b68__67414(s, f);
            break;
        }
    }
    YS__PARTY___OVR_attack_callback(o, t, v, a);
}
}  // namespace q_98d8

// 00179a68 (src/anon/batch_w84.cpp)
namespace q34 {
typedef void (*VFn)(void*);
struct Cfg {
    u8 _0[60];
    f32 f60;
    u8 _64[20];
    f32 f84;
    u8 _88[24];
    f32 f112;
    u8 _116[4];
    f32 f120;
};
extern Cfg* ys_pref_player asm("ys_pref_player");
s32 YS__SHEET__is_mpdrive(void*) asm("YS__SHEET__is_mpdrive");
Cfg* func_00177860(void*) asm("func_00177860");
f32 mission_get_field_530(void) asm("mission_get_field_530");
void YS__SHEET__add_drive(void*, s32) asm("YS__SHEET__add_drive");  // ring_buffer_index
void YS__SHEET__add_drive_time(void*, f32) asm("YS__SHEET__add_drive_time");
static inline bool Is12(u8* p) { return YS_PLAYER(p)->kind == 12; }

// Adds Drive gauge or form time for the player: in forms 2 and 3 adds form time; in form
// 1 adds Drive (scaled in MP drive and by the mission rate).
void YS__PLAYER__add_drive(u8* p, f32 f) {
    YsSheet* q = YS_PLAYER(p)->sheet;
    switch (q->drive_form) {
    case 2:
        if (Is12(p)) break;
    case 3:
        YS__SHEET__add_drive_time(q, f * ys_pref_player->f112);
        break;
    case 1:
        if (YS__SHEET__is_mpdrive(q)) {
            f *= ys_pref_player->f120 * func_00177860(p)->f60;
        }
        f *= mission_get_field_530();
        YS__SHEET__add_drive(YS_PLAYER(p)->sheet, (s32)f);  // ring_buffer_index
        break;
    }
}
}  // namespace q34

// 00179b68 (src/anon/batch_w49.cpp)
namespace q35 {
// Record returned by YS__TEAMWORK__Alloc.
struct TeamworkQ35 { u32 field_0; u32 field_4; };
TeamworkQ35* YS__TEAMWORK__Alloc(u32, u32) asm("YS__TEAMWORK__Alloc");
s32 YS__PARTY___OVR_is_star(u32) asm("YS__PARTY___OVR_is_star");

// Returns 1 if Sora is invincible (teamwork attack or party invincibility).
s32 YS__PLAYER___OVR_is_star(u32 a) {
    s32 result = 0;
    if (YS__TEAMWORK__Alloc(0x10002, 12)->field_4 || YS__PARTY___OVR_is_star(a)) result = 1;
    return result;
}
}  // namespace q35

// 00179bc8 (src/anon/tiny_wrappers_more80_reloc.cpp)
namespace q36 {
u32 YS__INDICATION__init_field(u32, u32, u32, u32) asm("YS__INDICATION__init_field");
extern u8 ys_player_res asm("ys_player_res");

u32 YS__PLAYER__FieldInit(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS__INDICATION__init_field((u32)&ys_player_res, a1, a2, a3);
}
}  // namespace q36

// 00179be8 (src/anon/tiny_wrappers_more80_reloc.cpp)
namespace q37 {
u32 YS__INDICATION__init_area(u32, u32, u32, u32) asm("YS__INDICATION__init_area");
extern u8 ys_player_res asm("ys_player_res");

u32 YS__PLAYER__AreaInit(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS__INDICATION__init_area((u32)&ys_player_res, a1, a2, a3);
}
}  // namespace q37

// 00179c08 (src/anon/auto80_199_queue.cpp)
namespace q38 {
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
u32 YS__COMMAND_ELEM__can_use(u32, u32) asm("YS__COMMAND_ELEM__can_use");
u32 YS__OBJ__can_decide(u32, u32) asm("YS__OBJ__can_decide");
s32 YS__COMMAND_SLOT__GetStatus(u32, u32, u32) asm("YS__COMMAND_SLOT__GetStatus");
typedef u32 (*Fn001c9110)(u32);
typedef u32 (*VirtFn)(Obj*, Arg*);
typedef u32 (*Func_001db610_cb)(u32, u32);
typedef s32 (*Cb_0028d730)(u32);
typedef u32 (*Method1)(u32);

// Returns 1 if command element `elem` can be used and chosen by the object and its slot
// status is below 4.
u32 func_00179c08(u32 obj, u32 elem) {
    u32 objArg = obj;
    u32 elemArg = elem;
    u32 usable = 0;

    if (YS__COMMAND_ELEM__can_use(elemArg, objArg) != 0) {
        u32 a2v = 0;
        if (YS__OBJ__can_decide(objArg, elemArg) != 0) {
            s32 status = YS__COMMAND_SLOT__GetStatus(elemArg, objArg, a2v);
            usable = (u32)(status < 4);
        }
    }

    return usable;
}
}  // namespace q38

// 00179c80 (src/anon/batch_w13.cpp)
namespace q39 {
extern void (*yi_mcard_command_table[])(void);
typedef s32 (*VFn2)(void*, s32);

// Returns 1 when the player is of kind 7 and in motion 203 or 204, else 0.
s32 YS__PLAYER__is_lkdash_motion(u8* p) {
    s32 result = 0;
    if (YS_PLAYER(p)->kind == 7) {
        s32 x = YS_PLAYER(p)->motion_id;
        if (x == 203) goto yes;
        if (x == 204) goto yes;
        goto no;
    yes:
        result = 1;
    }
no:
    return result;
}
}  // namespace q39

// 00179cb8 (src/anon/batch_wcx2.cpp)
namespace q40 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
#define QCOPYN(d, s) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(d), "r"(s) : "$8", "memory")
struct Vec4 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct HeapE;
void* operator new[](unsigned int, HeapE*) asm("func_001063f0");
void YS__OBJ__get_dir(Vec4*, u8*) asm("YS__OBJ__get_dir");
typedef s32 (*Fn5)(void*, void*, u32, void*, u32, u32, u8, u32);
s32 YS__PLAYER__is_lkdash_motion(u8*) asm("YS__PLAYER__is_lkdash_motion");
void func_001dc818(u32) asm("func_001dc818");
u32* func_0015ef28(void) asm("func_0015ef28");
s32 func_001de2e0(u32*, u64) asm("func_001de2e0");
u32 ryj__PAX__start(u32*, s32, s32, s32, s32, s32) asm("ryj__PAX__start");  // scan_list_by_half
Vec4* func_001dc5f8(u32) asm("func_001dc5f8");
Vec4* YS__OBJ__get_pos(u8*) asm("YS__OBJ__get_pos");  // obj_get_attach_or_alt
Vec4* func_001dc648(u32) asm("func_001dc648");
void YS__MATH__VectorToAngle(Vec4*, Vec4*) asm("YS__MATH__VectorToAngle");

// Per-frame update of the LK dash effect (Pride Lands lion dash): starts the PAX effect when a dash
// motion begins and keeps it at the player's position and facing.
void YS__PLAYER__exec_lkdash_effect(u8* p)
{
    if (YS__PLAYER__is_lkdash_motion(p)) {
        u32 h = YS_PLAYER(p)->lkdash_effect;
        if (!h) {
            u32* o = func_0015ef28();
            if (*o) {
                s32 k = func_001de2e0(o, 1LL << 50);
                if (k >= 0) {
                    h = YS_PLAYER(p)->lkdash_effect = ryj__PAX__start(o, k, 1, 2, 10001, 0);  // scan_list_by_half
                    goto have;
                }
            }
            h = YS_PLAYER(p)->lkdash_effect;
        have:
            if (!h) return;
        }
        Vec4* d = func_001dc5f8(h);
        Vec4* s = YS__OBJ__get_pos(p);  // obj_get_attach_or_alt
        if (d != s) QCOPY(d, s);
        Vec4* m = func_001dc648(YS_PLAYER(p)->lkdash_effect);
        Vec4 b, a;
        YS__OBJ__get_dir(&a, p);
        YS__MATH__VectorToAngle(&b, &a);
        if (m != &b) QCOPY(m, &b);
    } else if (YS_PLAYER(p)->lkdash_effect) {
        func_001dc818(YS_PLAYER(p)->lkdash_effect);
        YS_PLAYER(p)->lkdash_effect = 0;
    }
}
}  // namespace q40

// 00179dd0 (src/anon/tiny_auto80_fptr4.cpp)
namespace q41 {
u32 YS__COMMAND_ELEM__Get(u32, u32, u32, u32) asm("YS__COMMAND_ELEM__Get");

// Gets the command element for `elemArg` and stores its id in the player (or 0 when the
// element has flag bit 9 set); returns the element.
u32 func_00179dd0(u32 player, u32 elemArg, u32 a2, u32 a3) {
    u32 callArg0 = player, callArg1 = elemArg, callArg2 = a2, callArg3 = a3, elem, elemFlag, b48Value, savedPlayer;
    savedPlayer = callArg0;
    b48Value = callArg1;
    callArg0 = callArg1;
    u32 (*fp_call4_001b8e88)(u32, u32, u32, u32) = YS__COMMAND_ELEM__Get;
    elem = fp_call4_001b8e88(callArg0, callArg1, callArg2, callArg3);
    elemFlag = *(u32*)((u32)elem + (s32)(12));
    elemFlag = (u32)((s32)elemFlag >> 9);
    elemFlag = (u32)(elemFlag & 0x0001u);
    if (elemFlag != 0u) b48Value = 0u;
    YS_PLAYER(savedPlayer)->field_b48 = b48Value;
    return elem;
}
}  // namespace q41

// 00179e18 (src/anon/batch_w7.cpp)
namespace q42 {
void YS__INDICATION__release_lockon(u32) asm("YS__INDICATION__release_lockon");
void YS__PARTY___OVR__dead(u32) asm("YS__PARTY___OVR__dead");

// Sora death: releases his lock-on, clears a field and runs the party death handler.
void YS__PLAYER___OVR__dead(u8* player) {
    YS__INDICATION__release_lockon(YS_PLAYER(player)->indication);
    YS_PLAYER(player)->field_b48 = 0;
    YS__PARTY___OVR__dead((u32)player);
}
}  // namespace q42

// 00179e48 (src/anon/auto80_199_queue.cpp)
namespace q43 {
typedef void (*Fn0)(void);
typedef void (*Fn2)(u32, u32);
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
typedef void (*VCall4)(Obj*, u32);
extern u32 ys_player asm("ys_player");
u32 YS__OBJ__is_exist(...) asm("YS__OBJ__is_exist");
void ys_trap_player_detach(u32) asm("ys_trap_player_detach");
extern u32 ys_player_saved asm("ys_player_saved");
typedef void (*FnA0)(u32);
typedef void (*VirtCall)(u32 a0, u32 a1, u32 a2);
typedef void (*VirtCall2)(u32 a0, u32 a1);
typedef u32 (*Fn001c9110)(u32);
typedef u32 (*VirtFn)(Obj*, Arg*);
typedef void (*Cb)(u32);
typedef void (*Fn_001d8270)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8310)(u32 a0);
typedef void (*Fn_001d8470)(u32 a0);
typedef void (*Fn_001d8578)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8bd0)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d9288)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef u32 (*Func_001db610_cb)(u32, u32);
typedef void (*Fn1)(u32);
typedef void (*Fn_0028e080)(u32, u32);
typedef void (*VFn)(u32);
typedef void (*VCall20)(void*);
typedef void (*VCall16)(void*);
typedef u32 (*Method1)(u32);
typedef void (*VFn73d8)(u32 a0, u8 a1, u32 a2);
typedef void (*Fn_0031d8f8)(u32, u32);
typedef void (*Fn_0031d9b8)(u32);
typedef void (*Fn_0031f968)(u32);
typedef void (*Fn_0031f9c0)(u32);
typedef void (*Fn_00321de8)(u32);
typedef void (*Fn_00321e60_dtor)(u32);
typedef void (*Fn_00321e60_mgr)(u32, u32);
typedef void (*Fn_00321ef8)(u32);
typedef void (*Fn_00321f70_dtor)(u32);
typedef void (*Fn_00321f70_mgr)(u32, u32);
typedef void (*Fn_00322008)(u32);
typedef void (*Fn_00322080_dtor)(u32);
typedef void (*Fn_00322080_mgr)(u32, u32);
typedef void (*Fn_00322118_dtor)(u32);
typedef void (*Fn_00322118_mgr)(u32, u32);
typedef void (*Fn_003221b0)(u32);
typedef void (*Fn_00322908)(u32, u32);
typedef void (*Fn_00322a98)(u32);
typedef void (*Fn_00322a10)(u32, u32);
typedef void (*Fn_00322b10_dtor)(u32);
typedef void (*Fn_00322b10_mgr)(u32, u32);
typedef void (*FnMgr)(u32, u32);

// Hides Sora from the game temporarily: detaches him and saves the player pointer.
u32 func_00179e48() {
    if (ys_player_saved == 0) {
        YS__OBJ__is_exist(ys_player);
    }

    ys_trap_player_detach(ys_player);

    u32 prevPlayer = ys_player;
    ys_player = 0;
    ys_player_saved = prevPlayer;
    return prevPlayer;
}
}  // namespace q43

// 00179ea0 (src/anon/tiny.cpp)
namespace q44 {
void YS__PLAYER__detach(void*) asm("YS__PLAYER__detach");

// 001688a0: moved to src/yasui/libys/file.cpp
void ys_trap_player_detach(BD_VALUE* bd) { YS__PLAYER__detach(bd); }
}  // namespace q44

// 00179eb8 (src/anon/auto80_199_queue.cpp)
namespace q45 {
typedef void (*Fn0)(void);
typedef void (*Fn2)(u32, u32);
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
typedef void (*VCall4)(Obj*, u32);
extern u32 ys_player asm("ys_player");
u32 YS__OBJ__is_exist(...) asm("YS__OBJ__is_exist");
extern u32 ys_player_saved asm("ys_player_saved");
void YS__PLAYER__reraise_attach(u32) asm("YS__PLAYER__reraise_attach");
typedef void (*FnA0)(u32);
typedef void (*VirtCall)(u32 a0, u32 a1, u32 a2);
typedef void (*VirtCall2)(u32 a0, u32 a1);
typedef u32 (*Fn001c9110)(u32);
typedef u32 (*VirtFn)(Obj*, Arg*);
typedef void (*Cb)(u32);
typedef void (*Fn_001d8270)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8310)(u32 a0);
typedef void (*Fn_001d8470)(u32 a0);
typedef void (*Fn_001d8578)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8bd0)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d9288)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef u32 (*Func_001db610_cb)(u32, u32);
typedef void (*Fn1)(u32);
typedef void (*Fn_0028e080)(u32, u32);
typedef void (*VFn)(u32);
typedef void (*VCall20)(void*);
typedef void (*VCall16)(void*);
typedef u32 (*Method1)(u32);
typedef void (*VFn73d8)(u32 a0, u8 a1, u32 a2);
typedef void (*Fn_0031d8f8)(u32, u32);
typedef void (*Fn_0031d9b8)(u32);
typedef void (*Fn_0031f968)(u32);
typedef void (*Fn_0031f9c0)(u32);
typedef void (*Fn_00321de8)(u32);
typedef void (*Fn_00321e60_dtor)(u32);
typedef void (*Fn_00321e60_mgr)(u32, u32);
typedef void (*Fn_00321ef8)(u32);
typedef void (*Fn_00321f70_dtor)(u32);
typedef void (*Fn_00321f70_mgr)(u32, u32);
typedef void (*Fn_00322008)(u32);
typedef void (*Fn_00322080_dtor)(u32);
typedef void (*Fn_00322080_mgr)(u32, u32);
typedef void (*Fn_00322118_dtor)(u32);
typedef void (*Fn_00322118_mgr)(u32, u32);
typedef void (*Fn_003221b0)(u32);
typedef void (*Fn_00322908)(u32, u32);
typedef void (*Fn_00322a98)(u32);
typedef void (*Fn_00322a10)(u32, u32);
typedef void (*Fn_00322b10_dtor)(u32);
typedef void (*Fn_00322b10_mgr)(u32, u32);
typedef void (*FnMgr)(u32, u32);

// Restores the saved player object when the player pointer is empty and re-attaches it;
// returns the player.
u32 func_00179eb8() {
    if (ys_player == 0) {
        YS__OBJ__is_exist(ys_player_saved);
    }

    u32 savedPlayer = ys_player_saved;
    ys_player_saved = 0;
    ys_player = savedPlayer;

    YS__PLAYER__reraise_attach(savedPlayer);

    return ys_player;
}
}  // namespace q45

// 00179f10 (src/anon/tiny_auto80_solver.cpp)
namespace q46 {
u32 func_0016bd10(u32, u32, u32, u32, u32, u32, u32, u32) asm("func_0016bd10");
u32 func_0016bd60(u32, u32) asm("func_0016bd60");
u32 func_00179f10(u32) asm("func_00179f10");
u32 YS__OBJ__set_ground_pos(u32, u32, u32, u32, u32, u32, u32, u32) asm("YS__OBJ__set_ground_pos");
u32 func_0016bd60(u32 a0, u32 a1) asm("func_0016bd60");

// Player: clears a flag, puts him on the ground, runs the shared state change and makes
// him owner of his command menu.
u32 func_00179f10(u32 player) {
    u32 savedPlayer = player;
    YS_PLAYER(player)->flags_7f8 &= (u32)-5;
    ((u32(*)(u32))YS__OBJ__set_ground_pos)(player);
    u32 result = ((u32(*)(u32, u32))func_0016bd60)(savedPlayer, 0);
    YS_PLAYER(savedPlayer)->command->owner = (u8*)savedPlayer;
    return result;
}
}  // namespace q46

// 00179f58 (src/anon/batch_w1.cpp)
namespace q47 {
void func_00179f10(void*) asm("func_00179f10");
void YS__PLAYER__attach(void*) asm("YS__PLAYER__attach");

void YS__PLAYER__reraise_attach(void* p) {
    func_00179f10(p);
    YS__PLAYER__attach(p);
}
}  // namespace q47

// 00179f80 (src/anon/batch_w31.cpp)
namespace q48 {
typedef void (*VFn)(void*);
void func_00179f10(void*) asm("func_00179f10");
void func_001d6ab0(u32) asm("func_001d6ab0");
typedef int (*VFn4)(void*, u32, int, int);

// Revives the player with full HP: runs two reset calls (player state and indication), then its
// virtual heal with the max HP.
int YS__PLAYER__reraise_full_hp(u8* p) {
    func_00179f10(p);
    func_001d6ab0(YS_PLAYER(p)->indication);
    u32 a = YS_PLAYER(p)->sheet->max_hp;
    return (*(VFn4*)(YS_PLAYER(p)->vt_bytes + 120))(p, a, 0, 0);
}
}  // namespace q48

// 00179fd0 (src/anon/batch_w112.cpp)
namespace q49 {
u32 func_00167f18(u32) asm("func_00167f18");
void* func_001050d8(u32) asm("func_001050d8");
void Ti__MGOarashiPlayer__MGOarashiPlayer(void*, u32*, u32, u32, f32) asm("Ti__MGOarashiPlayer__MGOarashiPlayer");
void Ti__MGHachimitsuPlayer__MGHachimitsuPlayer_2(void*, u32*, u32, u32, f32) asm("Ti__MGHachimitsuPlayer__MGHachimitsuPlayer_2");
void Ti__MGJumpPooh__MGJumpPooh(void*, u32*, u32, u32, f32) asm("Ti__MGJumpPooh__MGJumpPooh");
void YS__LMPLAYER__LMPLAYER(void*, u32*, u32, u32, f32) asm("YS__LMPLAYER__LMPLAYER");
void YS__NMPLAYER__NMPLAYER(void*, u32*, u32, u32, f32) asm("YS__NMPLAYER__NMPLAYER");
void YS__TRPLAYER__TRPLAYER(void*, u32*, u32, u32, f32) asm("YS__TRPLAYER__TRPLAYER");
void YS__SORA__SORA(void*, u32*, u32, u32, u32, f32) asm("YS__SORA__SORA");

// Creates the object class matching the spawn entry's type id.
void* YS__PLAYER__Appear(u32* info, u32 a1, u32 a2, f32 t) {
    u32 m = func_00167f18(0);
    void* o;
    switch (*info) {
    case 859:
        o = func_001050d8(3136);
        Ti__MGOarashiPlayer__MGOarashiPlayer(o, info, m, a2, t);
        break;
    case 860:
        o = func_001050d8(3360);
        Ti__MGHachimitsuPlayer__MGHachimitsuPlayer_2(o, info, m, a2, t);
        break;
    case 861:
        o = func_001050d8(3088);
        Ti__MGJumpPooh__MGJumpPooh(o, info, m, a2, t);
        break;
    case 958:
        o = func_001050d8(2928);
        YS__LMPLAYER__LMPLAYER(o, info, m, a2, t);
        break;
    case 968:
        o = func_001050d8(2992);
        YS__NMPLAYER__NMPLAYER(o, info, m, a2, t);
        break;
    case 1525:
        o = func_001050d8(2944);
        YS__TRPLAYER__TRPLAYER(o, info, m, a2, t);
        break;
    default:
        o = func_001050d8(2944);
        YS__SORA__SORA(o, info, a1, m, a2, t);
        break;
    }
    return o;
}
}  // namespace q49

// 0017a1b8 (never written before; PLAYER vtable entry)
namespace q_a1b8 {
u32 func_0017a1b8(u8* o) asm("func_0017a1b8");
u32 func_0017a1b8(u8* o) { return YS_PLAYER(o)->kind == 0; }
}  // namespace q_a1b8

// 0017a1c8 (src/anon/batch_w22.cpp)
namespace q_a1c8 {
void YS__PARTY___OVR_exec_damage(void*) asm("YS__PARTY___OVR_exec_damage");
void kn__Friend__notify_player(u32, void*) asm("kn__Friend__notify_player");
// Sora damage: clears a flag, runs the party damage handler and tells the allies.
void BTLOBJ_exec_damage(u8*, void*) asm("_ZN2YS6BTLOBJ6VTABLEINS_6PLAYEREE11exec_damageEPS0_PNS_6DAMAGEE");
void BTLOBJ_exec_damage(u8* o, void* dmg) {
    YS_PLAYER(o)->flags_10c &= ~2;
    YS__PARTY___OVR_exec_damage(o);
    kn__Friend__notify_player(0, dmg);
}
}  // namespace q_a1c8

// 0017a208 (never written before; PLAYER vtable entry)
namespace q_a208 {
void YS__BTLOBJ__exec_damage(u8*) asm("YS__BTLOBJ__exec_damage");
void func_0017a208(u8* o) asm("func_0017a208");
void func_0017a208(u8* o) {
    if (!(YS_PLAYER(o)->flags_7f8 & 4)) YS__BTLOBJ__exec_damage(o);
}
}  // namespace q_a208

// 0017a230 (src/anon/batch_w16.cpp)
namespace q51 {
typedef void (*VFn)(void*);
typedef void (*VFn1)(void*, void*);
typedef u32 (*VFnR)(void*);
void YS__PLAYER_COMMAND__close_submenu(u32) asm("YS__PLAYER_COMMAND__close_submenu");
void YS__PARTY___OVR_menu_in(void*) asm("YS__PARTY___OVR_menu_in");

void YS__PLAYER___OVR_menu_in(u8* p) {
    YS__PLAYER_COMMAND__close_submenu((u32)YS_PLAYER(p)->command);
    YS__PARTY___OVR_menu_in(p);
}
}  // namespace q51

// 0017a260 (never written before; PLAYER vtable entry)
namespace q_a260 {
void func_001a11b0(u8*, u32) asm("func_001a11b0");
void YS__PARTY___OVR_menu_out(u8*) asm("YS__PARTY___OVR_menu_out");
// Leaving the menu: applies the sheet changes and runs the party menu-out handler.
void func_0017a260(u8* o) asm("func_0017a260");
void func_0017a260(u8* o) {
    u8* p = (u8*)YS_PLAYER(o)->sheet;
    if (p) func_001a11b0(p, YS_PLAYER(o)->kind);
    YS__PARTY___OVR_menu_out(o);
}
}  // namespace q_a260

// 0017a298 (src/anon/tiny_auto80_queue.cpp)
namespace q52 {
typedef u32  (*Fn_002cf1b8)(u32, u32);
extern "C" u32 func_00140dc0(...) asm("func_00140dc0");
extern "C" u32 dk__ObjCamera__isExist(...) asm("dk__ObjCamera__isExist");
u32 dk__ObjCamera__isSubjective(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("dk__ObjCamera__isSubjective");
extern "C" u32 YS__PARTY___OVR_is_wish_dir(...) asm("YS__PARTY___OVR_is_wish_dir");

// Player: returns 1 when the party wished-direction check passes and the camera is not in
// subjective (first-person) mode.
u32 YS__PLAYER___OVR_is_wish_dir(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, ret, wish;
    ret = ((u32(*)())YS__PARTY___OVR_is_wish_dir)();
    wish = 0u;
    if (ret != 0u) {
        ret = ((u32(*)())dk__ObjCamera__isSubjective)();
        wish = ((u32)ret < 0x00000001u);
    }
    ret = wish;
    return ret;
}
}  // namespace q52

// 0017a2d0 (src/anon/batch_w81.cpp)
namespace q53 {
struct Vq81 {
    f32 x, y, z, w;
    Vq81& operator=(const Vq81& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline void vnorm81(Vq81& v) {
    asm volatile("lqc2 $vf1, 0(%0)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\t"
                 "vsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, $f0\n\tvnop\n\t"
                 "vdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(&v) : "$8", "$f0", "memory");
}
static inline Vq81 vscale81(const Vq81& a, f32 s) {
    Vq81 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(&r), "r"(&a), "f"(s) : "$8", "memory");
    return r;
}
typedef s32 (*VFn81)(...);
typedef void (*VFnV81)(...);
struct VObj0 { void (**vt)(VObj0*); };
extern VObj0* D_003485f8 asm("D_003485f8");
extern VObj0* D_003485f4 asm("D_003485f4");
extern VObj0* dk_gauge_draw_friend1 asm("dk_gauge_draw_friend1");
extern VObj0* D_003485ec asm("D_003485ec");
extern VObj0* D_003485e8 asm("D_003485e8");
void dk_gauge_draw_destroy_all(void) asm("_Z25dk_gauge_draw_destroy_allv");
void dk_gauge_draw_destroy_all(void) asm("dk_gauge_draw_destroy_all");
extern u32 ys_message_wall_msg_id asm("ys_message_wall_msg_id");
void func_00143e50(Vq81*, u16, u32) asm("func_00143e50");
s32 YS__OBJ__is_jump_area(u8*, Vq81*) asm("YS__OBJ__is_jump_area");
u32 YS__MESSAGE__Get(u32) asm("YS__MESSAGE__Get");
void billboard_show_disable_reason(u32, f32) asm("billboard_show_disable_reason");

// Message wall check: when the player touches a message wall and a message id is set, shows that
// message as a billboard (60) if YS__OBJ__is_jump_area passes for the reversed wall direction.
void YS__PLAYER__check_message_wall(u8* o) {
    u32 id = YS_PLAYER(o)->message_wall_id;
    if (id == 0xffff) return;
    if (!ys_message_wall_msg_id) return;
    Vq81 wallDir;
    func_00143e50(&wallDir, id, 0);
    wallDir.y = 0;
    vnorm81(wallDir);
    Vq81 d = vscale81(wallDir, -1.0f);
    if (YS__OBJ__is_jump_area(o, &d)) billboard_show_disable_reason(YS__MESSAGE__Get(ys_message_wall_msg_id), 60.0f);
}
}  // namespace q53

// 0017a3b0 (src/anon/auto80_199_queue.cpp)
namespace q54 {
typedef void (*Fn0)(void);
typedef void (*Fn2)(u32, u32);
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
typedef void (*VCall4)(Obj*, u32);
u32 func_001ad938() asm("func_001ad938");
void YS__PLAYER__set_command_phase(u32, u32) asm("YS__PLAYER__set_command_phase");
typedef void (*FnA0)(u32);
typedef void (*VirtCall)(u32 a0, u32 a1, u32 a2);
typedef void (*VirtCall2)(u32 a0, u32 a1);
typedef u32 (*Fn001c9110)(u32);
typedef u32 (*VirtFn)(Obj*, Arg*);
typedef void (*Cb)(u32);
typedef void (*Fn_001d8270)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8310)(u32 a0);
typedef void (*Fn_001d8470)(u32 a0);
typedef void (*Fn_001d8578)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8bd0)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d9288)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef u32 (*Func_001db610_cb)(u32, u32);
u32 fn(...) asm("fn");
typedef void (*Fn1)(u32);
typedef void (*Fn_0028e080)(u32, u32);
typedef void (*VFn)(u32);
typedef void (*VCall20)(void*);
typedef void (*VCall16)(void*);
typedef u32 (*Method1)(u32);
typedef void (*VFn73d8)(u32 a0, u8 a1, u32 a2);
typedef void (*Fn_0031d8f8)(u32, u32);
typedef void (*Fn_0031d9b8)(u32);
typedef void (*Fn_0031f968)(u32);
typedef void (*Fn_0031f9c0)(u32);
typedef void (*Fn_00321de8)(u32);
typedef void (*Fn_00321e60_dtor)(u32);
typedef void (*Fn_00321e60_mgr)(u32, u32);
typedef void (*Fn_00321ef8)(u32);
typedef void (*Fn_00321f70_dtor)(u32);
typedef void (*Fn_00321f70_mgr)(u32, u32);
typedef void (*Fn_00322008)(u32);
typedef void (*Fn_00322080_dtor)(u32);
typedef void (*Fn_00322080_mgr)(u32, u32);
typedef void (*Fn_00322118_dtor)(u32);
typedef void (*Fn_00322118_mgr)(u32, u32);
typedef void (*Fn_003221b0)(u32);
typedef void (*Fn_00322908)(u32, u32);
typedef void (*Fn_00322a98)(u32);
typedef void (*Fn_00322a10)(u32, u32);
typedef void (*Fn_00322b10_dtor)(u32);
typedef void (*Fn_00322b10_mgr)(u32, u32);
typedef void (*FnMgr)(u32, u32);

// Starts Sora's command phase when he can act (or a forced command is pending) and no
// command is running.
void YS__PLAYER__check_command_start(u32 player) {
    u32 savedPlayer = player;

    if (YS_PLAYER(player)->command_phase != 0) {
        return;
    }

    u32 fn = (u32)YS_PLAYER(player)->vtbl[16];

    if (((u32(*)(u32))fn)(player) != 0 || func_001ad938() != 0) {
        return YS__PLAYER__set_command_phase(savedPlayer, 1);
    }
}
}  // namespace q54

// 0017a418 (src/anon/batch_w46.cpp)
namespace q55 {
void func_001d6ae0(u32) asm("func_001d6ae0");
void YS__INDICATION__hide(u32) asm("YS__INDICATION__hide");

// Sets the player's command phase and shows or hides the command hint to match.
void YS__PLAYER__set_command_phase(u8* p, s32 m) {
    switch (m) {
    case 1: func_001d6ae0(YS_PLAYER(p)->indication); break;
    case 2: YS__INDICATION__hide(YS_PLAYER(p)->indication); break;
    }
    YS_PLAYER(p)->command_phase = m;
}
}  // namespace q55

// 0017a480 (src/anon/auto80_199_queue.cpp)
namespace q56 {
typedef void (*Fn0)(void);
typedef void (*Fn2)(u32, u32);
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
typedef void (*VCall4)(Obj*, u32);
u32 func_00177860(...) asm("func_00177860");
void YS__PLAYER__add_drive(u32, f32) asm("YS__PLAYER__add_drive");
void YS__PARTY___OVR_add_hp(u32, u32, u32, u32) asm("YS__PARTY___OVR_add_hp");
typedef void (*FnA0)(u32);
typedef void (*VirtCall)(u32 a0, u32 a1, u32 a2);
typedef void (*VirtCall2)(u32 a0, u32 a1);
typedef u32 (*Fn001c9110)(u32);
typedef u32 (*VirtFn)(Obj*, Arg*);
typedef void (*Cb)(u32);
typedef void (*Fn_001d8270)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8310)(u32 a0);
typedef void (*Fn_001d8470)(u32 a0);
typedef void (*Fn_001d8578)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8bd0)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d9288)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef u32 (*Func_001db610_cb)(u32, u32);
typedef void (*Fn1)(u32);
typedef s32 (*Cb_0028d730)(u32);
typedef void (*Fn_0028e080)(u32, u32);
typedef void (*VFn)(u32);
typedef void (*VCall20)(void*);
typedef void (*VCall16)(void*);
typedef u32 (*Method1)(u32);
typedef void (*VFn73d8)(u32 a0, u8 a1, u32 a2);
typedef void (*Fn_0031d8f8)(u32, u32);
typedef void (*Fn_0031d9b8)(u32);
typedef void (*Fn_0031f968)(u32);
typedef void (*Fn_0031f9c0)(u32);
typedef void (*Fn_00321de8)(u32);
typedef void (*Fn_00321e60_dtor)(u32);
typedef void (*Fn_00321e60_mgr)(u32, u32);
typedef void (*Fn_00321ef8)(u32);
typedef void (*Fn_00321f70_dtor)(u32);
typedef void (*Fn_00321f70_mgr)(u32, u32);
typedef void (*Fn_00322008)(u32);
typedef void (*Fn_00322080_dtor)(u32);
typedef void (*Fn_00322080_mgr)(u32, u32);
typedef void (*Fn_00322118_dtor)(u32);
typedef void (*Fn_00322118_mgr)(u32, u32);
typedef void (*Fn_003221b0)(u32);
typedef void (*Fn_00322908)(u32, u32);
typedef void (*Fn_00322a98)(u32);
typedef void (*Fn_00322a10)(u32, u32);
typedef void (*Fn_00322b10_dtor)(u32);
typedef void (*Fn_00322b10_mgr)(u32, u32);
typedef void (*FnMgr)(u32, u32);

// Override of HP gain/loss for the player: adds drive gauge when in certain drive
// forms, then calls the party version.
void YS__PLAYER___OVR_add_hp(u32 obj, u32 amount, u32 hpArg2, u32 hpArg3) {
    u32 savedObj = obj;
    u32 hpDelta = amount;
    u32 savedArg2 = hpArg2;
    u32 hpFlag = hpArg3 & 0xff;

    u32 sheet = (u32)YS_PLAYER(obj)->sheet;
    if (sheet != 0) {
        u8 driveForm = ((YsSheet*)sheet)->drive_form;
        if (driveForm == 1) {
            if ((s32)hpDelta < 0) {
                u32 loss = (u32)(-(s32)hpDelta);
                s32 maxHp = ((YsSheet*)sheet)->max_hp;
                f32 fDivisor = (f32)maxHp;
                f32 driveGain = (f32)(s32)loss;
                driveGain = driveGain / fDivisor;

                YsAbility* ability = (YsAbility*)func_00177860(savedObj);
                fDivisor = ability->drive_gain_form1;
                driveGain = driveGain * fDivisor;
                YS__PLAYER__add_drive(savedObj, driveGain);
            }
        }
    }

    return YS__PARTY___OVR_add_hp(savedObj, hpDelta, savedArg2, hpFlag);
}
}  // namespace q56

// 0017a538 (src/anon/batch_w34.cpp)
namespace q57 {
s32 func_0016a070(void*) asm("func_0016a070");
static inline s32 inRange(s32 v) {
    if (v == 0) return 0;
    if (v < 7) return 1;
    return 0;
}

// Returns whether the player is changing form (probably a Drive or a Limit form in progress).
s32 YS__PLAYER__is_changing(u8* p) {
    s32 result = 0;
    if (func_0016a070(p) == 1) result = inRange(YS_PLAYER(p)->kind);
    return result;
}
}  // namespace q57

// 0017a590 (src/anon/auto80_199_queue.cpp)
namespace q58 {
typedef void (*Fn0)(void);
typedef void (*Fn2)(u32, u32);
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
typedef void (*VCall4)(Obj*, u32);
u32 func_00177870(u32) asm("func_00177870");
u32 func_00177860(...) asm("func_00177860");
u32 YS__OBJ__is_jump(...) asm("YS__OBJ__is_jump");
u32 func_001778c0(u32, u32) asm("func_001778c0");
u32 YS__MAGIC__Cast(u32, u32, u32) asm("YS__MAGIC__Cast");
typedef void (*FnA0)(u32);
typedef void (*VirtCall)(u32 a0, u32 a1, u32 a2);
typedef void (*VirtCall2)(u32 a0, u32 a1);
typedef u32 (*Fn001c9110)(u32);
typedef u32 (*VirtFn)(Obj*, Arg*);
typedef void (*Cb)(u32);
typedef void (*Fn_001d8270)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8310)(u32 a0);
typedef void (*Fn_001d8470)(u32 a0);
typedef void (*Fn_001d8578)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8bd0)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d9288)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef u32 (*Func_001db610_cb)(u32, u32);
typedef void (*Fn1)(u32);
typedef s32 (*Cb_0028d730)(u32);
typedef void (*Fn_0028e080)(u32, u32);
typedef void (*VFn)(u32);
typedef void (*VCall20)(void*);
typedef void (*VCall16)(void*);
typedef u32 (*Method1)(u32);
typedef void (*VFn73d8)(u32 a0, u8 a1, u32 a2);
typedef void (*Fn_0031d8f8)(u32, u32);
typedef void (*Fn_0031d9b8)(u32);
typedef void (*Fn_0031f968)(u32);
typedef void (*Fn_0031f9c0)(u32);
typedef void (*Fn_00321de8)(u32);
typedef void (*Fn_00321e60_dtor)(u32);
typedef void (*Fn_00321e60_mgr)(u32, u32);
typedef void (*Fn_00321ef8)(u32);
typedef void (*Fn_00321f70_dtor)(u32);
typedef void (*Fn_00321f70_mgr)(u32, u32);
typedef void (*Fn_00322008)(u32);
typedef void (*Fn_00322080_dtor)(u32);
typedef void (*Fn_00322080_mgr)(u32, u32);
typedef void (*Fn_00322118_dtor)(u32);
typedef void (*Fn_00322118_mgr)(u32, u32);
typedef void (*Fn_003221b0)(u32);
typedef void (*Fn_00322908)(u32, u32);
typedef void (*Fn_00322a98)(u32);
typedef void (*Fn_00322a10)(u32, u32);
typedef void (*Fn_00322b10_dtor)(u32);
typedef void (*Fn_00322b10_mgr)(u32, u32);
typedef void (*FnMgr)(u32, u32);
u32 func_001778c0(u32 a0, u32 a1) asm("func_001778c0");

// Casts magic `magicId` for Sora (except in kind 7) and marks him as casting.
void YS__PLAYER__cast_magic(u32 player, u32 magicId) {
    u32 result = 0;
    u32 savedPlayer = player;
    u32 savedMagicId = magicId;

    if (YS_PLAYER(player)->kind != 7) {
        result = func_001778c0(player, 0);
    }

    result = YS__MAGIC__Cast(savedPlayer, savedMagicId, result);
    YS_PLAYER(savedPlayer)->magic = result;
    YS_PLAYER(savedPlayer)->flags_10c |= 0x00040000;
}
}  // namespace q58

// 0017a600 (src/anon/batch_w53.cpp)
namespace q59 {
typedef void (*Fn0)(u8*);
typedef void (*Fn1)(void*, void*);
typedef void (*Fn3)(u32, u32, u32);
typedef u32 (*Fn8)(u8*, u32, u32, u32, u32, u32, u8, u32);
typedef void (*VFn)(u8*);
typedef void (*VFn0)(void);
u32 func_00190140(u8*) asm("func_00190140");
void YS__TARGET__search_auto_lockon(u8*, u8*, f32) asm("YS__TARGET__search_auto_lockon");
void func_0019ca90(u32, u32, u8*) asm("func_0019ca90");
void func_0019d358(u32) asm("func_0019d358");

// Player magic: auto locks on to a target if none is locked yet.
void YS__PLAYER__lockon_magic(u8* p) {
    u8* s = YS_PLAYER(p)->target;
    if (!func_00190140(s)) {
        YS__TARGET__search_auto_lockon(s, p, 0.0f);
        if (func_00190140(s)) {
            func_0019ca90((u32)YS_PLAYER(p)->lockon, 1, s);
            func_0019d358((u32)YS_PLAYER(p)->lockon);
        }
    }
}
}  // namespace q59

// 0017a680 (src/anon/tiny_auto80_queue.cpp)
namespace q60 {
typedef u32  (*Fn_002cf1b8)(u32, u32);
extern "C" u32 YS__PARTY___OVR_is_control(...) asm("YS__PARTY___OVR_is_control");
extern "C" u32 YS__MISSION__allows_control(...) asm("YS__MISSION__allows_control");

// Returns 1 if Sora can be controlled now (the mission and the party checks allow it),
// else 0.
u32 YS__PLAYER___OVR_is_control(u32 player) {
    u32 arg = player, ret, savedPlayer, allowed;
    savedPlayer = arg;
    allowed = 0u;
    ret = ((u32(*)(u32))YS__MISSION__allows_control)(arg);
    arg = savedPlayer;
    if (ret != 0u) {
        ret = ((u32(*)(u32))YS__PARTY___OVR_is_control)(arg);
        allowed = ((u32)0u < (u32)ret);
    }
    ret = allowed;
    return ret;
}
}  // namespace q60

// 0017a6c8 (src/anon/batch_w32.cpp)
namespace q61 {
extern void* ys_player asm("ys_player");
s32 YS__OBJ__is_exist(void*) asm("YS__OBJ__is_exist");

// Returns whether the player is in motion capture mode.
u32 YS__PLAYER__IsMotionCapture(void) {
    u32 result = 0;
    if (YS__OBJ__is_exist(ys_player)) {
        u32 m = YS_PLAYER(ys_player)->flags_160 & 0x4000;
        result = m != 0;
    }
    return result;
}
}  // namespace q61

// 0017a718 (src/anon/batch_w54.cpp)
namespace q62 {
extern void (*menu_pause_exit_callback)(void);
typedef s32 (*VFn124)(void*, s32, s32, s32, s32, s32, u8, s32);
s32 YS__ITEM__GetNum(u32, s32) asm("YS__ITEM__GetNum");
void func_00194070(void*, u8) asm("func_00194070");
extern u16 ys_player_crown_items[3] asm("ys_player_crown_items");
extern u8 ys_player_crown_by_count[] asm("ys_player_crown_by_count");

// Picks Sora's crown from how many of the 3 crown items he has.
void YS__PLAYER__CheckCrown(void* p) {
    s32 n = 0;
    s32 i;
    for (i = 0; i < 3; i++) n += YS__ITEM__GetNum(ys_player_crown_items[i], 100) > 0;
    func_00194070(p, ys_player_crown_by_count[n]);
}
}  // namespace q62

// 0017a798 (src/anon/tiny_auto80_queue.cpp)
namespace q63 {
typedef void (*Fn_002cec50)(u32, u32);
typedef void (*Fn_002cf170)(u32, u32, u32, u32);
typedef u32  (*Fn_002cf1b8)(u32, u32);
typedef void (*Fn_002ead20)(u32, u32, u32);
typedef void (*Fn_002ebc38)(u32, u32, f32);
typedef void (*Fn_002ecdb0)(u32);
typedef void (*Fn_002ecdf8)(u32, u32);
typedef void (*Fn_002ece48)(u32, u32);
typedef void (*Fn_002ed478)(u32);
typedef void (*Fn_002f0798)(u32);
typedef void (*Fn_002f07c8)(u32);
extern "C" u32 YS__OBJ__is_exist(...) asm("YS__OBJ__is_exist");
extern "C" u32 YS__PLAYER__CheckCrown(...) asm("YS__PLAYER__CheckCrown");
extern u8 ys_player asm("ys_player");

// Checks the crown pickup for Sora, if Sora exists.
void player_check_crown() {
    if (YS__OBJ__is_exist(*(u32*)&ys_player) == 0u) {
        return;
    }
    YS__PLAYER__CheckCrown(*(u32*)&ys_player);
}
}  // namespace q63

// 0017a7d8 YS::PLAYER::lockon_end (src/yasui/libys/player.cpp)
namespace q_a7d8 {
void PLAYER_lockon_end(u8*) asm("_ZN2YS6PLAYER10lockon_endEv");
void PLAYER_lockon_end(u8*) {}
}  // namespace q_a7d8

// 0017a7e0: static initialiser of the player resource object at 0x1c5f530 (a YS object built by the
// base ctor 0x1bcf80, with three YS::TARGETs, a YS::LOCKON and a list head), and its I/D stubs.
// The members' ctors are called out of line, as gcc does inside the synthesized ctor.
namespace q_a7e0 {
void YS__PLAYER_COMMAND__PLAYER_COMMAND(void*) asm("YS__PLAYER_COMMAND__PLAYER_COMMAND");
void TARGET_ctor(void*) asm("_ZN2YS6TARGETC1Ev");
void YS__LOCKON__reset(void*) asm("YS__LOCKON__reset");
void LOCKON_dtor(void*) asm("_ZN2YS6LOCKOND1Ev");
void func_0031e2b8(void*) asm("_Z13func_0031e2b8Pv");
void YS__SPECIAL_COMMAND__reset(void*) asm("_Z26YS__SPECIAL_COMMAND__resetjjjj");
extern u8 ys_field_command_vtable[] asm("ys_field_command_vtable");
extern u8 ys_player_command_vtable[] asm("ys_player_command_vtable");
struct PlayerRes {
    u8 body[2664];
    u32 t0[5];
    u32 t1[5];
    u32 t2[5];
    u8 pad[28];
    u8 lock[48];
    u32 head;
    u8 pad2[12];
    PlayerRes()
    {
        YS__PLAYER_COMMAND__PLAYER_COMMAND(this);
        *(u8**)this = ys_field_command_vtable;
        TARGET_ctor(t0);
        TARGET_ctor(t1);
        TARGET_ctor(t2);
        YS__LOCKON__reset(lock);
        func_0031e2b8(&head);
    }
    ~PlayerRes()
    {
        LOCKON_dtor(lock);
        *(u8**)this = ys_player_command_vtable;
        void (*d)(void*) = YS__SPECIAL_COMMAND__reset;  // called, not tail-jumped, as in retail
        d(body + 2496);
    }
} __attribute__((aligned(16)));
static PlayerRes s_res asm("ys_player_res");
}  // namespace q_a7e0
