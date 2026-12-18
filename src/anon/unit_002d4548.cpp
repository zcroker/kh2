/*
 * System overview: MGOarashi minigame player, Piglet and the "Po" objects.
 * What it does in the game: the player of the Oarashi minigame (code "po_06", probably the
 * windstorm
 * game in 100 Acre Wood) and its attacks (tornado attack, attack direction and type, combining
 * with Piglet), Piglet himself (game_end) and the "Po" object that can combine and separate.
 * Main classes: Ti::MGOarashiPlayer (ctor, _OVR_initialize/pre_exec/attack/make_movement/
 * exec_command_player/exec_damage, get_attack_dir, get_current_attack_type, is_combine_ready,
 * is_contact_piglet_ready, stop_tornado_attack); Ti::MGOarashiPiglet; Ti::MGOarashiPo (combine,
 * get_separate_speed); Ti::IntervalVoice for repeated voices.
 * Globals: minigame work near 0x362380-0x362390.
 * Connections: the minigame base and camera are in unit_002cf260.cpp, the gimmick objects in
 * unit_002d2498.cpp; built on YS::BTLOBJ/YS::OBJ.
 */
// Linked unit: Ti::MGOarashi minigame objects (tornado, gimmicks, player). Built from the old per-function sources;
// functions marked "gap function" were never written before.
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
#include <stdarg.h>
#include "unit_002d4548_structs.hpp"


// 002d4548 (was src/anon/batch_w323.cpp)
namespace n002d4548 {
#define QCOPY323(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QV323 {
    f32 x, y, z, w;
    QV323() {}
    QV323(const QV323& o) { QCOPY323(this, &o); }
    QV323& operator=(const QV323& o) { if (this != &o) QCOPY323(this, &o); return *this; }
    QV323 operator-(const QV323& o) const {
        QV323 r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(this), "r"(&o) : "memory");
        return r;
    }
    QV323 operator*(f32 k) const {
        QV323 r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(this), "f"(k) : "$8", "memory");
        return r;
    }
    f32 dot(const QV323& o) const {
        f32 r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvmul.xyz $vf1, $vf1, $vf2\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0" : "=f"(r) : "r"(this), "r"(&o) : "$8", "memory");
        return r;
    }
    f32 lensq() const {
        f32 r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0" : "=f"(r) : "r"(this) : "$8", "memory");
        return r;
    }
    f32 length() const {
        f32 r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0" : "=f"(r) : "r"(this) : "$8", "memory");
        return r;
    }
    void normalize0() {
        asm volatile("lqc2 $vf1, 0(%0)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, $f0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%0)" : : "r"(this) : "$8", "$f0", "memory");
    }
    f32 normalize() {
        f32 len;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)" : "=f"(len) : "r"(this) : "$8", "memory");
        return len;
    }
} __attribute__((aligned(16)));
extern u8* ti_mini_game_current asm("ti_mini_game_current");
QV323& YS__OBJ__get_pos(void) asm("YS__OBJ__get_pos");
// obj_get_attach_or_alt
QV323 Ti__MGOarashi__to_screen_ratio_pos(u8*, const QV323&) asm("Ti__MGOarashi__to_screen_ratio_pos");
f32 rnd2d4548(f32, f32) asm("_Z16kn__vrandf_rangejjjjjjjj");
f32 fabsf(f32) asm("fabsf");
/*TARGET 002d4548*/
// fabsf
void func_002d4548(u8* self) asm("func_002d4548");
// fabsf
void func_002d4548(u8* self) {
    MGOPiglet* s = (MGOPiglet*)self;
    u8* cam = ti_mini_game_current;
    f32 save = s->dir[3];
    QV323 v = YS__OBJ__get_pos();  // obj_get_attach_or_alt
    QV323 r = Ti__MGOarashi__to_screen_ratio_pos(cam, v);
    if ((0.8f < r.x && 0.0f < s->dir[0]) || (r.x < -0.8f && s->dir[0] < 0.0f) ||
        (0.8f < r.y && 0.0f < s->dir[1]) || (r.y < -0.8f && s->dir[1] < 0.0f)) {
        f32 a, b;
        do {
            a = rnd2d4548(-1.0f, 1.0f);
            b = rnd2d4548(-1.0f, 1.0f);
        } while (fabsf(a) < 0.001f && fabsf(b) < 0.001f);  // fabsf
        if (0.7f < r.x) a = -fabsf(a);  // fabsf
        if (r.x < -0.7f) a = fabsf(a);  // fabsf
        if (0.7f < r.y) b = -fabsf(b);  // fabsf
        if (r.y < -0.7f) b = fabsf(b);  // fabsf
        s->dir[0] = a;
        s->dir[1] = b;
        s->dir[2] = 0.0f;
    }
    ((QV323*)s->dir)->normalize0();
    s->dir[3] = save;
}
}  // namespace n002d4548

// 002d47a0 (was never written: gap function)
namespace n002d47a0 {
void func_002d47a0(void) asm("func_002d47a0");
void func_002d47a0(void) {}
}  // namespace n002d47a0

// 002d47a8 (was src/anon/batch_w15.cpp)
namespace n002d47a8 {
// 0x002c1c50: definition moved into src/anon/unit_002c10e0.cpp

extern u8 ti_mg_oarashi_piglet_vtable asm("ti_mg_oarashi_piglet_vtable");
void to_2e7458(void*) asm("to_2e7458");
// to_2e7458
u8 Ti__MGOarashiGimObj__dtor_2(void*) asm("Ti__MGOarashiGimObj__dtor_2");
// Oarashi minigame Piglet destructor: sets its vtable, frees its voice and runs the base destructor.
/*TARGET 002d47a8*/
u8 Ti__MGOarashiPiglet__dtor_2(void** self) asm("Ti__MGOarashiPiglet__dtor_2");
u8 Ti__MGOarashiPiglet__dtor_2(void** self) {
    *self = &ti_mg_oarashi_piglet_vtable;
    to_2e7458(((MGOPiglet*)self)->voice);  // to_2e7458
    return Ti__MGOarashiGimObj__dtor_2(self);
}
}  // namespace n002d47a8

// 002d47e8 (was src/anon/batch_w16.cpp)
namespace n002d47e8 {
u8 to_2e7458(void*) asm("to_2e7458");
// to_2e7458
u8 Ti__MGOarashiGimObj__dtor_2(void*) asm("Ti__MGOarashiGimObj__dtor_2");
extern u8 ti_mg_oarashi_piglet_vtable asm("ti_mg_oarashi_piglet_vtable");
/*TARGET 002d47e8*/
// 0x002c22b8: definition moved into src/anon/unit_002c2228.cpp

u8 Ti__MGOarashiPiglet__dtor(u8* p) asm("Ti__MGOarashiPiglet__dtor");
// 0x002c22b8: definition moved into src/anon/unit_002c2228.cpp

u8 Ti__MGOarashiPiglet__dtor(u8* p) {
    *(void**)p = &ti_mg_oarashi_piglet_vtable;
    to_2e7458(((MGOPiglet*)p)->voice);  // to_2e7458
    return Ti__MGOarashiGimObj__dtor_2(p);
}
}  // namespace n002d47e8

// 002d4828 (was src/anon/batch_w31.cpp)
namespace n002d4828 {
void func_00105110(void*) asm("func_00105110");
extern void* ti_mg_oarashi_piglet_vtable[] asm("ti_mg_oarashi_piglet_vtable");
void to_2e7458(void*) asm("to_2e7458");
// to_2e7458
void Ti__MGOarashiGimObj__dtor_2(void*) asm("Ti__MGOarashiGimObj__dtor_2");
/*TARGET 002d4828*/
// 0x002bbe80: definition moved into src/anon/unit_002bb8b0.cpp

void Ti__MGOarashiPiglet__dtor_delete(void** p) asm("Ti__MGOarashiPiglet__dtor_delete");
// 0x002bbe80: definition moved into src/anon/unit_002bb8b0.cpp

void Ti__MGOarashiPiglet__dtor_delete(void** p) {
    *p = ti_mg_oarashi_piglet_vtable;
    to_2e7458(((MGOPiglet*)p)->voice);  // to_2e7458
    Ti__MGOarashiGimObj__dtor_2(p);
    func_00105110(p);
}
}  // namespace n002d4828

// 002d4868 (was src/anon/batch_w52.cpp)
namespace n002d4868 {
// 0x002d0e10: definition moved into src/anon/unit_002cf260.cpp

void Ti__IntervalVoice__stop(u8*) asm("Ti__IntervalVoice__stop");
void Ti__play_voice_rand(u8*, u32, u8*, f32) asm("Ti__play_voice_rand");
extern u8 D_00362190[] asm("D_00362190");
// Oarashi minigame Piglet at game end: stops its interval voice, plays a random end voice and stops turning.
/*TARGET 002d4868*/
void Ti__MGOarashiPiglet__game_end(u8* p) asm("Ti__MGOarashiPiglet__game_end");
void Ti__MGOarashiPiglet__game_end(u8* p) {
    Ti__IntervalVoice__stop(((MGOPiglet*)p)->voice);
    Ti__play_voice_rand(p, 2, D_00362190, 1.0f);
    *(u32*)&((MGOPiglet*)p)->dir[3] = 0;
}
}  // namespace n002d4868

// 002d48b8 (was src/anon/batch_w53.cpp)
namespace n002d48b8 {
/*TARGET 002d48b8*/
// 002cedd0: moved to src/taito/minigame_base.cpp (linked unit)

// Wrap an angle into [-pi, pi].
f32 angle_wrap_pi_b(f32 x) asm("angle_wrap_pi_b");
// 002cedd0: moved to src/taito/minigame_base.cpp (linked unit)

// Wrap an angle into [-pi, pi].
f32 angle_wrap_pi_b(f32 x) {
    if (0.0f < x) {
        while (3.1415927f < x) x -= 6.2831855f;
    } else {
        while (x < -3.1415927f) x += 6.2831855f;
    }
    return x;
}
}  // namespace n002d48b8

// 002d4950 (was never written: gap function, C2 copy of the ctor at 0x2d49c0)
namespace n002d4950 {
void Ti__MGPlayer__MGPlayer_2(void*) asm("Ti__MGPlayer__MGPlayer_2");
extern u8 ti_mg_oarashi_player_vtable[] asm("ti_mg_oarashi_player_vtable");
typedef struct V4_w3717 { f32 x, y, z, w; } V4_w3717;
typedef struct O2d4_w3717 {
    void* vt;
    u8 pad[0xbec];
    union { s32 i; f32 f; } bf0;
    u8 pad2[0xc];
    V4_w3717 c00;
    f32 c10;
    f32 c14, c18, c1c;
    u8 pad3[0x10];
    f32 c30, c34;
} O2d4_w3717;
// Constructor: base init, vtable, then clears the colour/scale fields.
// x is stored through a plain f32 pointer and c34 as the w of a vector, so the
// scheduler keeps the original store order without any asm.
void func_002d4950(O2d4_w3717* o) asm("func_002d4950");
// Constructor: base init, vtable, then clears the colour/scale fields.
// x is stored through a plain f32 pointer and c34 as the w of a vector, so the
// scheduler keeps the original store order without any asm.
void func_002d4950(O2d4_w3717* o) {
    Ti__MGPlayer__MGPlayer_2(o);
    o->vt = ti_mg_oarashi_player_vtable;
    o->bf0.i = 0;
    V4_w3717* q = &o->c00;
    f32 v = o->bf0.f;
    q->y = v;
    q->z = v;
    q->w = v;
    o->c10 = 0.004f;
    *(f32*)q = v;
    o->c14 = 0.0f;
    o->c18 = 0.0f;
    o->c1c = 0.0f;
    o->c30 = 0.0f;
    ((V4_w3717*)(&o->c30 - 2))->w = 0.0f;
}
}  // namespace n002d4950


// 002d49c0 (was src/anon/batch_w3717.cpp)
namespace n002d49c0 {
void Ti__MGPlayer__MGPlayer_2(void*) asm("Ti__MGPlayer__MGPlayer_2");
extern u8 ti_mg_oarashi_player_vtable[] asm("ti_mg_oarashi_player_vtable");
typedef struct V4_w3717 { f32 x, y, z, w; } V4_w3717;
typedef struct O2d4_w3717 {
    void* vt;
    u8 pad[0xbec];
    union { s32 i; f32 f; } bf0;
    u8 pad2[0xc];
    V4_w3717 c00;
    f32 c10;
    f32 c14, c18, c1c;
    u8 pad3[0x10];
    f32 c30, c34;
} O2d4_w3717;
/*TARGET 002d49c0*/
// Constructor: base init, vtable, then clears the colour/scale fields.
// x is stored through a plain f32 pointer and c34 as the w of a vector, so the
// scheduler keeps the original store order without any asm.
void Ti__MGOarashiPlayer__MGOarashiPlayer(O2d4_w3717* o) asm("Ti__MGOarashiPlayer__MGOarashiPlayer");
// Constructor: base init, vtable, then clears the colour/scale fields.
// x is stored through a plain f32 pointer and c34 as the w of a vector, so the
// scheduler keeps the original store order without any asm.
void Ti__MGOarashiPlayer__MGOarashiPlayer(O2d4_w3717* o) {
    Ti__MGPlayer__MGPlayer_2(o);
    o->vt = ti_mg_oarashi_player_vtable;
    o->bf0.i = 0;
    V4_w3717* q = &o->c00;
    f32 v = o->bf0.f;
    q->y = v;
    q->z = v;
    q->w = v;
    o->c10 = 0.004f;
    *(f32*)q = v;
    o->c14 = 0.0f;
    o->c18 = 0.0f;
    o->c1c = 0.0f;
    o->c30 = 0.0f;
    ((V4_w3717*)(&o->c30 - 2))->w = 0.0f;
}
}  // namespace n002d49c0

// 002d4a30 (was src/anon/batch_w39.cpp)
namespace n002d4a30 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
// 16-byte aligned vector; assignment copies a quadword unless self-assigned.
struct Vec4 {
    f32 x, y, z, w;
    Vec4& operator=(const Vec4& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
// 0x002cf8c0: definition moved into src/anon/unit_002cf260.cpp

// --- 002d4a30
void func_0016aef0(u8*, f32*) asm("func_0016aef0");
// Oarashi player: faces it forward and moves it to a position at its fixed depth.
/*TARGET 002d4a30*/
void oarashi_player_face_front_set_pos(u8* p, Vec4* v) asm("oarashi_player_face_front_set_pos");
void oarashi_player_face_front_set_pos(u8* p, Vec4* v) {
    f32 t[4];
    t[0] = 1.0f;
    t[3] = t[2] = t[1] = 0.0f;
    func_0016aef0(p, t);
    MGOPlayer* s = (MGOPlayer*)p;
    *(Vec4*)s->pos = *v;
    s->pos[2] = s->field_bf0;
}
}  // namespace n002d4a30

// 002d4aa0 (was src/anon/batch_wcx.cpp)
namespace n002d4aa0 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
// 002c6610: moved to src/anon/unit_002c6420.cpp (linked unit)
extern u32 ti_mini_game_current asm("ti_mini_game_current");
void func_001780d8(u8*) asm("func_001780d8");
void func_00198860(u8*, s32) asm("func_00198860");
u8* Ti__MGOarashi__camera_matrix(u32) asm("Ti__MGOarashi__camera_matrix");
// ptr_add160
void func_0016ace0(u8*, V4*) asm("func_0016ace0");
void func_0016aef0(u8*, V4*) asm("func_0016aef0");
void func_0016bd60(u8*, s32) asm("func_0016bd60");
// Oarashi minigame player set-up: base init, faces along the minigame camera, clears its
// facing helper, sets the facing to +X and changes to state 37.
/*TARGET 002d4aa0*/
void Ti__MGOarashiPlayer___OVR_initialize(u8* p) asm("Ti__MGOarashiPlayer___OVR_initialize");
void Ti__MGOarashiPlayer___OVR_initialize(u8* p)
{
    func_001780d8(p);
    func_00198860(p, 6);
    V4 a, b;
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(&a), "r"(Ti__MGOarashi__camera_matrix(ti_mini_game_current) + 48) : "$8", "memory");  // ptr_add160
    *(u32*)&a.z = 0;
    func_0016ace0(p, &a);
    asm volatile("vsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(((MGOPlayer*)p)->face_dir) : "memory");
    f32 z = 0.0f;
    b.x = 1.0f;
    b.y = z;
    b.z = z;
    b.w = z;
    func_0016aef0(p, &b);
    func_0016bd60(p, 37);
}
}  // namespace n002d4aa0

// 002d4b40 (was src/anon/batch_wcx2_nsa.cpp)
namespace n002d4b40 {
struct Tgt2d4b40;
#define W2d4b40_QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct W2d4b40Vec {
    f32 x, y, z, w;
    W2d4b40Vec() {}
    W2d4b40Vec(const W2d4b40Vec& o) { W2d4b40_QCOPY(this, &o); }
    W2d4b40Vec& operator=(const W2d4b40Vec& o) { if (this != &o) W2d4b40_QCOPY(this, &o); return *this; }
} __attribute__((aligned(16)));
struct W2d4b40Mtx {
    W2d4b40Vec r0, r1, r2, r3;
    W2d4b40Mtx() {}
    W2d4b40Mtx(const W2d4b40Mtx& o) {
        asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                     "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                     : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
    }
    W2d4b40Mtx& operator=(const W2d4b40Mtx& o) {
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
    W2d4b40Vec operator*(const W2d4b40Vec& v) const {
        W2d4b40Vec o;
        asm volatile(".set noreorder\n\tlqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)\n\t.set reorder" : : "r"(&o), "r"(this), "r"(&v) : "memory");
        return o;
    }
} __attribute__((aligned(16)));
struct O2d4b40 { u8 pad0[2884]; s32 f2884; u8 pad1[3092 - 2888]; void* h3092; void* h3096; void* f3100; u8 pad2[3128 - 3104]; void* f3128; s32 f3132; };
extern void* ti_mini_game_current asm("ti_mini_game_current");
void Ti__MGPlayer___OVR_pre_exec(O2d4b40*) asm("Ti__MGPlayer___OVR_pre_exec");
W2d4b40Vec* YS__OBJ__get_pos(O2d4b40*) asm("YS__OBJ__get_pos");
W2d4b40Mtx* Ti__MGOarashi__pre_camera_matrix(void*) asm("Ti__MGOarashi__pre_camera_matrix");
W2d4b40Mtx* Ti__MGOarashi__camera_matrix(void*) asm("Ti__MGOarashi__camera_matrix");
void o2d4b40_set_pos(O2d4b40*, W2d4b40Vec*) asm("_ZN2YS3OBJ7set_posERKN2kn7FVectorE");
void* YS__OBJ__SearchByEntry(s32) asm("YS__OBJ__SearchByEntry");
s32 oarashi_is_tornado_action(O2d4b40*) asm("oarashi_is_tornado_action");
s32 Ti__MGOarashiPlayer__is_contact_piglet_ready(O2d4b40*) asm("Ti__MGOarashiPlayer__is_contact_piglet_ready");
s32 o2d4b40_is_attach(void*) asm("_ZN2YS3OBJ9is_attachEv");
void func_00190128(Tgt2d4b40*) asm("func_00190128");
void o2d4b40_set_obj(Tgt2d4b40*, void*, s32) asm("_ZN2YS6TARGET7set_objEPNS_3OBJEi");
struct Tgt2d4b40 {
    u8 pad[64];
    Tgt2d4b40(void* obj) { func_00190128(this); o2d4b40_set_obj(this, obj, 0); }
};
void YS__PLAYER_COMMAND__override(s32, s32, s32, Tgt2d4b40*, s32, s32) asm("YS__PLAYER_COMMAND__override");
s32 Ti__MGOarashiPlayer__is_combine_ready(O2d4b40*) asm("Ti__MGOarashiPlayer__is_combine_ready");
void* Ti__MGOarashi__get_attach_ready_tornado(void*, s32) asm("Ti__MGOarashi__get_attach_ready_tornado");
// Pre-step of the Oarashi minigame player each frame: runs the base player step, updates
// the minigame camera matrix from the player position and checks for the tornado action.
/*TARGET 002d4b40*/
void Ti__MGOarashiPlayer___OVR_pre_exec(O2d4b40* o) asm("Ti__MGOarashiPlayer___OVR_pre_exec");
void Ti__MGOarashiPlayer___OVR_pre_exec(O2d4b40* o)
{
    Ti__MGPlayer___OVR_pre_exec(o);
    void* g = ti_mini_game_current;
    if (!g) return;
    {
    W2d4b40Vec p(*YS__OBJ__get_pos(o));
    W2d4b40Mtx m(*Ti__MGOarashi__pre_camera_matrix(g));
    m.invOrtho();
    p.w = 1.0f;
    W2d4b40Vec a = m * p;
    a.z = 0.0f;
    W2d4b40Vec b = *Ti__MGOarashi__camera_matrix(g) * a;
    b.z = 0.0f;
    o2d4b40_set_pos(o, &b);
    }
    if (!o->h3092) o->h3092 = YS__OBJ__SearchByEntry(1565);
    if (!o->h3096) o->h3096 = YS__OBJ__SearchByEntry(1628);
    if (oarashi_is_tornado_action(o)) return;
    if (Ti__MGOarashiPlayer__is_contact_piglet_ready(o) && o->h3092 && o2d4b40_is_attach(o->h3092)) {
        Tgt2d4b40 t(o->f3100);
        YS__PLAYER_COMMAND__override(o->f2884, 1, 497, &t, 1, 100);
        return;
    }
    if (Ti__MGOarashiPlayer__is_combine_ready(o)) {
        Tgt2d4b40 t(o->h3092);
        YS__PLAYER_COMMAND__override(o->f2884, 1, 496, &t, 1, 100);
        return;
    }
    void* r = Ti__MGOarashi__get_attach_ready_tornado(g, 0);
    if (r) {
        Tgt2d4b40 t(r);
        YS__PLAYER_COMMAND__override(o->f2884, 1, 578, &t, 1, 100);
        o->f3128 = r;
        o->f3132 = 0;
        return;
    }
    r = Ti__MGOarashi__get_attach_ready_tornado(g, 1);
    if (r) {
        Tgt2d4b40 t(r);
        YS__PLAYER_COMMAND__override(o->f2884, 1, 579, &t, 1, 100);
        o->f3128 = r;
        o->f3132 = 1;
    }
}
}  // namespace n002d4b40

// 002d4e30 (was never written: gap function)
namespace n002d4e30 {
struct V {
    f32 x, y, z, w;
    V& operator=(const V& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
void YS__PLAYER___OVR_exec(u8*) asm("YS__PLAYER___OVR_exec");
u32 Ti__MGOarashiPlayer__is_attack_move(u8*) asm("Ti__MGOarashiPlayer__is_attack_move");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");
u32 func_001dc9d0(u32) asm("func_001dc9d0");
V* func_001dc5f8(u32) asm("func_001dc5f8");
void func_001dc920(u32) asm("func_001dc920");
V YS__OBJ__get_target_pos(u8*) asm("YS__OBJ__get_target_pos");
// Per-frame update of the Oarashi minigame player: runs the player update and starts
// attack motions and effects.
void func_002d4e30(u8* o) asm("func_002d4e30");
void func_002d4e30(u8* o)
{
    MGOPlayer* s = (MGOPlayer*)o;
    YS__PLAYER___OVR_exec(o);
    if (Ti__MGOarashiPlayer__is_attack_move(o)) {
        u8* m = s->motion;
        if ((s->flags_160 & 0x10) && 0.0f < s->movement[3]) YS__MOTION__start_2(m, 0, 8.0f, 0.0f);
    }
    if (s->target_effect) {
        if (func_001dc9d0(s->target_effect)) {
            *func_001dc5f8(s->target_effect) = YS__OBJ__get_target_pos(s->target_obj);
        } else {
            func_001dc920(s->target_effect);
            s->target_effect = 0;
        }
    }
    if (s->self_effect) {
        if (func_001dc9d0(s->self_effect)) {
            *func_001dc5f8(s->self_effect) = YS__OBJ__get_target_pos(o);
        } else {
            func_001dc920(s->self_effect);
            s->self_effect = 0;
        }
    }
}
u32 Ti__MGPlayer___OVR_post_exec(void) asm("Ti__MGPlayer___OVR_post_exec");
u32 func_002d4f48(void) asm("func_002d4f48");
u32 func_002d4f48(void) { return Ti__MGPlayer___OVR_post_exec(); }
}  // namespace n002d4e30

// 002d4f60 (was src/anon/batch_w97.cpp)
// shared by the functions below (was copied into each namespace)
struct Vq;
struct Vq {
    f32 x, y, z, w;
    Vq& operator=(const Vq& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));

namespace n002d4f60 {
// ---- shared VU0 helpers
static inline Vq vsubn(const Vq& a, const Vq& b) {
    Vq r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
                 : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
// Normalises xyz in place; returns the original length.
static inline f32 vnormalize(Vq* v) {
    f32 len;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
        : "=f"(len) : "r"(v) : "$8", "memory");
    return len;
}
static inline void vcopy(Vq* d, const Vq* s) {
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
}
// 0x002c5b20: definition moved into src/anon/unit_002c53c8.cpp

// ---- 002d4f60
union W2d4 { u32 u; f32 f; };
struct Quad2d4 { W2d4 v[4]; };
struct Rec2d4 { u32 a; Quad2d4 b; };
struct Src2d4 { u32 f0; Rec2d4 r; };
struct Obj2d4 { u8 pad[1344]; Vq pos; u8 pad1360[2548 - 1360]; Rec2d4 r; u8 pad2568[3104 - 2568]; Vq dir; };
Vq YS__TARGET__get_pos(const void*) asm("YS__TARGET__get_pos");
/*TARGET 002d4f60*/
// vec4_from_arg
Vq Ti__MGOarashiPlayer__get_attack_dir(Obj2d4* o) asm("Ti__MGOarashiPlayer__get_attack_dir");
// vec4_from_arg
Vq Ti__MGOarashiPlayer__get_attack_dir(Obj2d4* o) {
    Rec2d4* rr = &o->r;
    Rec2d4* sr = &(*(Src2d4**)((u8*)o + 2880))->r;
    o->r.a = sr->a;
    o->r.b = sr->b;
    Vq d;
    d.w = d.z = d.y = d.x = 0.0f;
    if (rr->b.v[2].u == 6) {
        d = vsubn(YS__TARGET__get_pos(rr), o->pos);  // vec4_from_arg
        vnormalize(&d);
        o->dir = d;
    }
    Vq r;
    vcopy(&r, &o->dir);
    return r;
}
}  // namespace n002d4f60

// 002d5088 (was src/anon/batch_w274.cpp)
namespace n002d5088 {
struct V4 {
    f32 x, y, z, w;
    V4() {}
    V4(const V4& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    V4& operator=(const V4& o) { if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); return *this; }
} __attribute__((aligned(16)));
static inline f32 Normalize(V4* v) {
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)" : "=f"(r) : "r"(v) : "$8", "memory");
    return r;
}
static inline V4 operator+(const V4& a, const V4& b) {
    V4 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline void Zero(V4* v) {
    asm volatile(".set noreorder\n\tvsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(v) : "memory");
}
static inline f32 Length(const V4* v) {
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0" : "=f"(r) : "r"(v) : "$8", "memory");
    return r;
}
struct C5088 { u8 pad[16]; V4 v; u8 pad2[2840]; u8* o2872; u8 pad3[228]; V4 v3104; };
// 00158708: moved to src/harata/libdk/scopecamera.cpp
extern u8* ti_mini_game_current asm("ti_mini_game_current");
s32 YS__OBJ__can_control(void) asm("YS__OBJ__can_control");
// vtable_call_slot64_flags
s32 oarashi_is_tornado_action(C5088*) asm("oarashi_is_tornado_action");
u8* func_002d1878(u8*) asm("func_002d1878");
// Oarashi minigame player movement: reads the stick direction (flat) and, when big
// enough, moves that way at normal speed (or tornado speed). No movement without
// control.
/*TARGET 002d5088*/
void Ti__MGOarashiPlayer___OVR_make_movement(C5088* p) asm("Ti__MGOarashiPlayer___OVR_make_movement");
void Ti__MGOarashiPlayer___OVR_make_movement(C5088* p) {
    Zero(&p->v);
    if (!YS__OBJ__can_control()) return;
    u8* cfg = ti_mini_game_current;
    V4 a = *(V4*)(p->o2872 + 48);
    a.z = 0.0f;
    a.w = Length(&a);
    V4 b;
    f32 z = a.z;
    b.x = a.x; b.y = a.y; b.z = z; b.w = z;
    if (Normalize(&b) < 0.1f) {
        b.w = z;
    } else {
        p->v3104 = b;
        ((MGOPlayer*)p)->face_dir[3] = 1.0f;
        if (oarashi_is_tornado_action(p)) b.w = ((MGOConfig*)func_002d1878(cfg))->field_cc;
        else b.w = ((MGOConfig*)func_002d1878(cfg))->field_4;
    }
    p->v = b;
}
}  // namespace n002d5088

// 002d51f0 (was src/anon/tiny.cpp)
namespace n002d51f0 {
/*TARGET 002d51f0*/
// 0x002d1f30: definition moved into src/anon/unit_002cf260.cpp

u32 obj_state_is_14(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z15obj_state_is_14jjjj");
// 0x002d1f30: definition moved into src/anon/unit_002cf260.cpp

u32 obj_state_is_14(u32 a0, u32 a1, u32 a2, u32 a3) {  // obj_state_is_14
    (void)a1;
    (void)a2;
    (void)a3;
    return ((*(u32*)((u32)a0 + (340)) ^ 0x000eu) == 0);
}
}  // namespace n002d51f0

// 002d5200 (was src/anon/batch_wcx2_nsa.cpp)
namespace n002d5200 {
struct O2d5200;
// --------------------
// 002d5200: Ti::MGOarashi player bumped into an object (stop motions, prize/effect, knock-back)
struct V2d5200 {
    f32 x, y, z, w;
    V2d5200() {}
    void Set(f32 ax, f32 ay, f32 az, f32 aw) { x = ax; y = ay; z = az; w = aw; }
    void Zero() { asm volatile(".set noreorder\n\tvsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(this) : "memory"); }
    void Set3(f32 ax, f32 ay, f32 az) { x = ax; y = ay; z = az; w = 0.0f; }
    V2d5200(f32 ax, f32 ay, f32 az, f32 aw) { x = ax; y = ay; z = az; w = aw; }
    V2d5200(const V2d5200& o) { asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory"); }
    V2d5200 operator+(const V2d5200& b) const
    {
        V2d5200 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
    V2d5200& operator+=(const V2d5200& b)
    {
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&b) : "memory");
        return *this;
    }
    V2d5200& operator*=(f32 k)
    {
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(this), "f"(k) : "$8", "memory");
        return *this;
    }
    V2d5200& operator=(const V2d5200& o)
    {
        if (this != &o) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    V2d5200 operator-(const V2d5200& b) const
    {
        V2d5200 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
    f32 normalize()
    {
        f32 len;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)\n\t.set reorder" : "=f"(len) : "r"(this) : "$8", "memory");
        return len;
    }
} __attribute__((aligned(16)));
struct Cfg2d5200 { u8 pad[136]; f32 knock; };
struct O2d5200Vt { void* f[24]; s32 (*busy)(O2d5200*); };
struct O2d5200 {
    O2d5200Vt* vt;
    u8 pad1[316];
    u8 motion[1416 - 320];
    u32 flags;
    u8 pad2[2780 - 1420];
    f32 height;
    u8 pad3[2800 - 2784];
    u8 lflag[3092 - 2800];
    O2d5200* h3092;
    O2d5200* h3096;
    bool InAir() { return 0.0f < height; }
};
struct G2d5200 { u8 pad[320]; u8 f320; };
struct Hit2d5200 { u8 pad[16]; O2d5200* other; u8 pad2[8]; s32 f28; };
extern G2d5200* g2d5200_game asm("ti_mini_game_current");
extern V2d5200 g2d5200_zero asm("ys_attack_hitmark_pos_a");
V2d5200 o2d5200_0016bda8(O2d5200*) asm("_Z23YS__OBJ__get_target_posjjjj");
s32 obj_state_is_14(O2d5200*) asm("obj_state_is_14");
void YS__MOTION__start_2(void*, s32, f32, f32) asm("YS__MOTION__start_2");
void o2d5200_push(void*, s32, f32, f32, void*) asm("_ZN2YS6MOTION4pushEiffPFvPNS_3OBJEE");
s32 o2d5200_is_attach(void*) asm("_ZN2YS3OBJ9is_attachEv");
void Ti__MGOarashiPo__separate(O2d5200*, V2d5200*) asm("Ti__MGOarashiPo__separate");
void* o2d5200_start_effect(O2d5200*, s32, s32, s32) asm("_ZN2YS3OBJ12start_effectEiii");
V2d5200* o2d5200_effect_pos(void*) asm("_ZN3ryj6EFFECT3posEv");
void o2d5200_set(void*, u32, s32) asm("_Z14Ti__LFlag__setjjjj");
void Ti__MGOarashiGimObj__force_destroy(O2d5200*) asm("Ti__MGOarashiGimObj__force_destroy");
Cfg2d5200* o2d5200_config(void*) asm("_ZN2Ti9MGOarashi6configEv");
void o2d5200_00186a90(O2d5200*, V2d5200*, f32) asm("_Z23YS__BTLOBJ__set_hitbackjjjj");
f32 fabsf(f32) asm("fabsf");
// Damage handler of the player in the Oarashi (blustery) minigame: knocks the player
// back, starts the damage motion and effect and probably lets go of the carried Po.
/*TARGET 002d5200*/
void Ti__MGOarashiPlayer___OVR_exec_damage(O2d5200* o, Hit2d5200* h) asm("Ti__MGOarashiPlayer___OVR_exec_damage");
void Ti__MGOarashiPlayer___OVR_exec_damage(O2d5200* o, Hit2d5200* h)
{
    G2d5200* g = g2d5200_game;
    if (!g) return;
    if (o->vt->busy(o)) return;
    V2d5200 d = o2d5200_0016bda8(o) - o2d5200_0016bda8(h->other);
    d.z = 0.0f;
    if (d.normalize() < 0.01f) {
        f32 zero = 0.0f;
        d.x = 1.0f; d.z = zero; d.y = zero;
    }
    if (!obj_state_is_14(o)) {
        O2d5200* t = h->other;
        if (t && (t->flags & 0x08000000) && t->InAir()) return;
        YS__MOTION__start_2(o->motion, 14, 0.0f, 0.0f);
        o2d5200_push(o->motion, 0, 0.0f, 0.0f, 0);
        if (o->h3096) {
            YS__MOTION__start_2(o->h3096->motion, 14, 0.0f, 0.0f);
            o2d5200_push(o->h3096->motion, 0, 0.0f, 0.0f, 0);
        }
        if (o->h3092 && o2d5200_is_attach(o->h3092)) {
            g->f320 = 1;
            Ti__MGOarashiPo__separate(o->h3092, &d);
        }
        if (h->f28) {
            void* e = o2d5200_start_effect(h->other, 1, 1, 0);
            if (e) *o2d5200_effect_pos(e) = g2d5200_zero;
        }
        if (h->other && (h->other->flags & 0x08000000)) {
            o2d5200_set(h->other->lflag, 256, 0);
            Ti__MGOarashiGimObj__force_destroy(h->other);
        }
    }
    if (o2d5200_config(g)->knock < 0.0f) d.Zero();
    o2d5200_00186a90(o, &d, fabsf(o2d5200_config(g)->knock));
}
}  // namespace n002d5200

// 002d54a8 (was src/anon/batch_w85.cpp)
namespace n002d54a8 {
// 0x002ad9f8: definition moved into src/anon/unit_002a99c8.cpp
s32 Ti__MGOarashiPlayer__is_attack_move(u8*) asm("Ti__MGOarashiPlayer__is_attack_move");
// is_field340_eq151
void YS__PLAYER___OVR_attack(u8*) asm("YS__PLAYER___OVR_attack");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");
void func_0017f5e0(u8*, s32, s32, f32, f32) asm("func_0017f5e0");
#define TAIL     YS__PLAYER___OVR_attack(o); \
        if (((MGOPlayer*)o)->field_c18) { f32 z = 0.0f; \
            YS__MOTION__start_2(((MGOPlayer*)((MGOPlayer*)o)->field_c18)->motion, 151, z, z); \
            func_0017f5e0(((MGOPlayer*)((MGOPlayer*)o)->field_c18)->motion, 0, 0, z, z); }
// Oarashi player attack: when it is not in its attack move (or flag 0x10 is set) and has no facing
// direction yet, sets the facing x to +1 or -1 from the sign of its x rotation.
/*TARGET 002d54a8*/
void Ti__MGOarashiPlayer___OVR_attack(u8* o) asm("Ti__MGOarashiPlayer___OVR_attack");
void Ti__MGOarashiPlayer___OVR_attack(u8* o) {
    MGOPlayer* s = (MGOPlayer*)o;
    if (!Ti__MGOarashiPlayer__is_attack_move(o) || (s->flags_160 & 0x10)) {  // is_field340_eq151
        if (s->face_dir[3] == 0.0f) {
            if (0.0f <= s->xyzrot[0]) s->face_dir[0] = 1.0f;
            else s->face_dir[0] = -1.0f;
        }
        TAIL
    }
}
}  // namespace n002d54a8

// 002d5578 (was src/anon/tiny.cpp)
namespace n002d5578 {
/*TARGET 002d5578*/
u32 Ti__MGOarashiPlayer__is_attack_move(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z35Ti__MGOarashiPlayer__is_attack_movejjjj");
u32 Ti__MGOarashiPlayer__is_attack_move(u32 a0, u32 a1, u32 a2, u32 a3) {  // is_field340_eq151
    (void)a1;
    (void)a2;
    (void)a3;
    return ((*(u32*)((u32)a0 + (340)) ^ 0x0097u) == 0);
}
}  // namespace n002d5578

// 002d5588 (was src/anon/batch_w1731.cpp)
namespace n002d5588 {
// --- 002d5588: true when the linked object's id is 0x38 or 0x37
struct I_w1731 { u8 pad[4]; s32 id; };
struct P_w1731 { u8 pad[12]; I_w1731* i; };
// Returns 1 when the Oarashi minigame player's action id is a tornado action (0x37 or 0x38).
/*TARGET 002d5588*/
s32 oarashi_is_tornado_action(P_w1731* p) asm("oarashi_is_tornado_action");
s32 oarashi_is_tornado_action(P_w1731* p) {
    s32 t = p->i->id;
    s32 r = 0;
    if ((t ^ 0x38) == 0 || (t ^ 0x37) == 0) r = 1;
    return r;
}
}  // namespace n002d5588

// 002d55b8 (was src/anon/batch_w1809_nsa.cpp)
namespace n002d55b8 {
struct W1809V2d5 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct W1809R2d5 { u8 pad[16]; s16 h10; };
// 0016c808: moved to src/anon/unit_0016c770.cpp

// 0016c8f8: moved to src/anon/unit_0016c770.cpp

extern s32 ti_mini_game_current asm("ti_mini_game_current");
s32 func_001c0cd8(void*) asm("func_001c0cd8");
W1809R2d5* YS__OBJ__search_collision(void*, s32, s32) asm("YS__OBJ__search_collision");
void YS__OBJ__get_target_pos(W1809V2d5*, void*) asm("YS__OBJ__get_target_pos");
/*TARGET 002d55b8*/
// VU0 macro code: d = a - b, then the xyz length of d.
s32 Ti__MGOarashiPlayer__is_combine_ready(u8* a0) asm("Ti__MGOarashiPlayer__is_combine_ready");
// VU0 macro code: d = a - b, then the xyz length of d.
s32 Ti__MGOarashiPlayer__is_combine_ready(u8* mgoPlayer) {
    s32 r = 0;
    if (ti_mini_game_current != 0) {
        void* t = ((MGOPlayer*)mgoPlayer)->target_obj;
        if (t != 0) {
            if (func_001c0cd8(t) != 0) goto no;
            {
            W1809V2d5 d, a, b;
            W1809V2d5* pd = &d;
            f32 len;
            f32 range = YS__OBJ__search_collision(((MGOPlayer*)mgoPlayer)->target_obj, 5, -1)->h10;
            YS__OBJ__get_target_pos(&a, mgoPlayer);
            YS__OBJ__get_target_pos(&b, ((MGOPlayer*)mgoPlayer)->target_obj);
            asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(pd), "r"(&a), "r"(&b) : "memory");
            pd->z = 0.0f;
            asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0\n\t.set reorder" : "=f"(len) : "r"(pd) : "$8", "memory");
            r = 1;
            if (len < range) goto out;
            }
        no:
            r = 0;
        }
    }
out:
    return r;
}
}  // namespace n002d55b8

// 002d56a0 (was src/anon/batch_w66.cpp)
namespace n002d56a0 {
static inline Vq vsub(const Vq& a, const Vq& b) {
    Vq r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline f32 vlen(const Vq& a) {
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0"
                 : "=f"(r) : "r"(&a) : "$8", "memory");
    return r;
}
// ---- 002d56a0
u8* func_0016bc20p(u32, s32, s32) asm("YS__OBJ__search_collision");
Vq* func_0016c028v(u32) asm("YS__OBJ__get_pos");
struct CollV { u8 p0[16]; s16 f_10; };
// Oarashi minigame: returns 1 if the player is within the contact radius of the Piglet
// object.
/*TARGET 002d56a0*/
s32 Ti__MGOarashiPlayer__is_contact_piglet_ready(u8* p) asm("Ti__MGOarashiPlayer__is_contact_piglet_ready");
s32 Ti__MGOarashiPlayer__is_contact_piglet_ready(u8* p) {
    MGOPlayer* s = (MGOPlayer*)p;
    Vq* pos = (Vq*)s->pos;
    if (!s->piglet_obj) return 0;
    CollV* v = (CollV*)func_0016bc20p(s->piglet_obj, 5, -1);
    f32 rad = v->f_10;
    Vq* q = func_0016c028v(s->piglet_obj);
    f32 l = vlen(vsub(*pos, *q));
    return l < rad ? 1 : 0;
}
}  // namespace n002d56a0

// 002d5748 (was src/anon/batch_w1881.cpp)
namespace n002d5748 {
struct V5748 {
    f32 x, y, z, w;
    V5748() {}
    V5748& operator=(const V5748& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct Mg5748 { u8 pad[0x140]; u8 f140; };
struct Act5748 {
    u8 pad[0xc14]; void* c14; u8 p2[4]; s32 c1c; u8 p3[0x10]; void* c30; void* c34;
};
s32 st_eff5748(Act5748*, s32, s32, s32) asm("_ZN2YS3OBJ12start_effectEiii");
V5748* epos5748(void*) asm("_ZN3ryj6EFFECT3posEv");
void ekill5748(void*) asm("_ZN3ryj6EFFECT4killEv");
V5748 getpos5748(void*) asm("_Z23YS__OBJ__get_target_posjjjj");
void tornado5748(Act5748*) asm("_ZN2Ti15MGOarashiPlayer20start_tornado_attackEv");
extern Mg5748* ti_mini_game_current asm("ti_mini_game_current");
void Ti__MGOarashiPo__combine(void*) asm("Ti__MGOarashiPo__combine");
void YS__SIGNAL__Call(s32, s32) asm("YS__SIGNAL__Call");
void Ti__MGOarashiPiglet__game_end(s32) asm("Ti__MGOarashiPiglet__game_end");
// Hundred Acre Wood Oarashi minigame player message: 0x1f0 combines the pot and restarts
// the link and self effects; 0x1f1 sends signal 21 and ends Piglet's game; 0x242/0x243
// trigger the tornado.
/*TARGET 002d5748*/
void Ti__MGOarashiPlayer___OVR_exec_command_player(Act5748* self, u16* msg) asm("Ti__MGOarashiPlayer___OVR_exec_command_player");
void Ti__MGOarashiPlayer___OVR_exec_command_player(Act5748* self, u16* msg)
{
    Mg5748* g = ti_mini_game_current;
    if (g == 0) return;
    s32 c = *msg;
    if ((u16)c == 0x1f0) {
        Ti__MGOarashiPo__combine(self->c14);
        g->f140 = 0;
        if (self->c34) ekill5748(self->c34);
        void* e = (void*)st_eff5748(self, 1, 0, 0);
        self->c34 = e;
        if (e) *epos5748(e) = getpos5748(self->c14);
        if (self->c30) ekill5748(self->c30);
        e = (void*)st_eff5748(self, 0, 0, 0);
        self->c30 = e;
        if (e) *epos5748(e) = getpos5748(self);
    } else if ((u16)c == 0x1f1) {
        YS__SIGNAL__Call(21, 0);
        Ti__MGOarashiPiglet__game_end(self->c1c);
    } else if ((u32)((c - 0x242) & 0xffff) < 2) {
        tornado5748(self);
    }
}
}  // namespace n002d5748

// 002d5890 (was never written: gap function)
namespace n002d5890 {
struct V {
    f32 x, y, z, w;
    V() {}
    V operator-(const V& b) const {
        V r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
    f32 length() const {
        f32 len;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0" : "=f"(len) : "r"(this) : "$8", "memory");
        return len;
    }
} __attribute__((aligned(16)));
extern u8* ti_mini_game_current asm("ti_mini_game_current");
u32 func_001c0cd8(u8*) asm("func_001c0cd8");
u8* config(u8*) asm("_ZN2Ti9MGOarashi6configEv");
// Oarashi minigame: returns true if the point is within the player's reach (a different
// reach when holding an object).
bool func_002d5890(u8* o, const V& p) asm("func_002d5890");
bool func_002d5890(u8* o, const V& p)
{
    u8* g = ti_mini_game_current;
    if (!g) return 0;
    f32 r;
    u8* e = ((MGOPlayer*)o)->target_obj;
    if (e && func_001c0cd8(e)) r = ((MGOConfig*)config(g))->field_1c;
    else r = ((MGOConfig*)config(g))->field_20;
    return (*(V*)((MGOPlayer*)o)->pos - p).length() <= r;
}
}  // namespace n002d5890

// 002d5950 (was src/anon/misc_2.cpp)
namespace n002d5950 {
/*TARGET 002d5950*/
// 0x002d00d8: definition moved into src/anon/unit_002cf260.cpp

void Ti__MGOarashiPiglet__set_field3100(void* self, s32 v) asm("_Z34Ti__MGOarashiPiglet__set_field3100Pvi");
// 0x002d00d8: definition moved into src/anon/unit_002cf260.cpp

void Ti__MGOarashiPiglet__set_field3100(void* self, s32 v) { ((MGOPlayer*)self)->piglet_obj = v; }
}  // namespace n002d5950

// 002d5958 (was src/anon/batch_w112.cpp)
namespace n002d5958 {
struct QV { f32 x, y, z, w; } __attribute__((aligned(16)));
struct Info64 { u8 pad[48]; QV pos; };
extern u32 ti_mini_game_current asm("ti_mini_game_current");
void YS__OBJ__get_bone_matrix(u32, u32, Info64*) asm("YS__OBJ__get_bone_matrix");
u8* YS__OBJ__Each(u8*) asm("YS__OBJ__Each");
s32 func_0016a060(u8*) asm("func_0016a060");
s32 func_002cf270(u8*, u32) asm("func_002cf270");
s32 Ti__MiniGame__obj_is_visible_2(u32, u8*) asm("Ti__MiniGame__obj_is_visible_2");
QV* YS__OBJ__get_pos(u8*) asm("YS__OBJ__get_pos");
static inline void qcopy(QV* d, const QV* s) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory"); }
static inline void vsub(QV* d, const QV* a, const QV* b) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(a), "r"(b) : "memory");
}
static inline f32 vlen(const QV* v) {
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0" : "=f"(r) : "r"(v) : "$8");
    return r;
}
/*TARGET 002d5958*/
// Returns the nearest active actor of kind 20 that passes the area checks.
u8* mg_find_nearest_actor_kind20(u32 id) asm("mg_find_nearest_actor_kind20");
// Returns the nearest active actor of kind 20 that passes the area checks.
u8* mg_find_nearest_actor_kind20(u32 id) {
    u8* best = 0;
    f32 bestd = 0.0f;
    u32 area = ti_mini_game_current;
    Info64 info;
    QV pos;
    u8* a = 0;
    YS__OBJ__get_bone_matrix(id, 67, &info);
    qcopy(&pos, &info.pos);
    while ((a = YS__OBJ__Each(a))) {
        if (!(((MGOAnyObj*)a)->flags_588 & 0x8000000)) continue;
        if (func_0016a060(a) != 20) continue;
        if (func_002cf270(((MGOAnyObj*)a)->field_af0, 128)) continue;
        if (!Ti__MiniGame__obj_is_visible_2(area, a)) continue;
        if (best) {
            QV d;
            vsub(&d, YS__OBJ__get_pos(a), &pos);  // obj_get_attach_or_alt
            if (vlen(&d) < bestd) best = a;
        } else {
            QV d;
            best = a;
            vsub(&d, YS__OBJ__get_pos(a), &pos);  // obj_get_attach_or_alt
            bestd = vlen(&d);
        }
    }
    return best;
}
}  // namespace n002d5958

// 002d5af0 (was src/anon/auto80_199_queue.cpp)
namespace n002d5af0 {
// Oarashi minigame player: starts the tornado attack on the gimmick object and plays the
// matching action (55 or 56).
/*TARGET 002d5af0*/
void func_002d5af0(u32 a0) asm("_Z13func_002d5af0j");
void func_002d5af0(u32 a0) {
    u32 s0 = a0;
    MGOPlayer* s = (MGOPlayer*)s0;
    u32 p = s->tornado_obj;
    func_002cf2b0(p + 2800, 1);
    Ti__MGOarashiGimObj__start_tornado_attack(s->tornado_obj);
    func_00190128((u32)s->field_9f4);
    u32 a1 = 56;
    if (s->field_c3c == 0) {
        a1 = 55;
    }
    func_0016bd60(s0, a1);
}
}  // namespace n002d5af0

// 002d5b48 (was src/anon/auto80_199_queue.cpp)
namespace n002d5b48 {
// Ends the tornado attack in the Oarashi minigame: if a tornado object is active it is
// stopped through its vtable and cleared, and the player's action state is set back to
// 37.
/*TARGET 002d5b48*/
void Ti__MGOarashiPlayer__stop_tornado_attack(u32 a0) asm("_Z40Ti__MGOarashiPlayer__stop_tornado_attackj");
void Ti__MGOarashiPlayer__stop_tornado_attack(u32 a0) {
    MGOPlayer* s0 = (MGOPlayer*)a0;
    s32 t7 = -1;
    MGOPlayer* s = s0;
    u32 tornado_obj = s->tornado_obj;
    if (tornado_obj != 0) {
        if (s->field_c3c >= 0) {
            u32* vtbl = *(u32**)tornado_obj;
            ((void (*)(u32))vtbl[8])(tornado_obj);
            t7 = -1;
        }
    }
    s->tornado_obj = 0;
    s->field_c3c = t7;
    func_0016bd60(a0, 37);
}
}  // namespace n002d5b48

// 002d5ba8 (was never written: gap function)
namespace n002d5ba8 {
u32 YS__PLAYER___OVR_is_control(u8*) asm("YS__PLAYER___OVR_is_control");
// Returns whether the Oarashi minigame player is under player control, never for kind 0x38.
u32 func_002d5ba8(u8* o) asm("func_002d5ba8");
u32 func_002d5ba8(u8* o)
{
    u32 r = 0;
    bool is = (u32)((MGOPlayer*)o)->ctl_mgo->kind == 0x38;
    if (!is) r = YS__PLAYER___OVR_is_control(o);
    return r;
}
}  // namespace n002d5ba8

// 002d5bd8 (was src/anon/batch_w1736.cpp)
namespace n002d5bd8 {
// 0x0026ff30: definition moved into src/anon/unit_0026f0a0.cpp

/* 002d5bd8 */
struct w1736_In { u8 p[4]; s32 kind; };
struct w1736_Ob { u8 p[0xc]; w1736_In* in; };
u8 YS__PLAYER___OVR_is_star(w1736_Ob*) asm("YS__PLAYER___OVR_is_star");
// Returns 1 for the Oarashi player when in a tornado action, else the normal player check.
/*TARGET 002d5bd8*/
s32 YS__BTLOBJ__VTABLE_MGOarashiPlayer__is_star(w1736_Ob* o) asm("YS__BTLOBJ__VTABLE_MGOarashiPlayer__is_star");
s32 YS__BTLOBJ__VTABLE_MGOarashiPlayer__is_star(w1736_Ob* o) {
    u32 k = o->in->kind;
    if ((k ^ 0x38) == 0 || (k ^ 0x37) == 0) return 1;
    return YS__PLAYER___OVR_is_star(o);
}
}  // namespace n002d5bd8

// 002d5c20 (was src/anon/batch_w4.cpp)
namespace n002d5c20 {
/*TARGET 002d5c20*/
// 0x002c5460: definition moved into src/anon/unit_002c53c8.cpp

f32* vec4_clear(f32* v) asm("vec4_clear");
// 0x002c5460: definition moved into src/anon/unit_002c53c8.cpp

f32* vec4_clear(f32* v) {  // vec4_clear
    v[3] = v[2] = v[1] = v[0] = 0.0f;
    return v;
}
}  // namespace n002d5c20

// 002d5c40 (was src/anon/auto80_199_queue.cpp)
namespace n002d5c40 {
// Returns the Oarashi player's current attack type: 1 during the attack move, 2 for
// control 0x37, 3 for 0x38, else 0.
/*TARGET 002d5c40*/
u32 Ti__MGOarashiPlayer__get_current_attack_type(u32 a0) asm("_Z44Ti__MGOarashiPlayer__get_current_attack_typej");
u32 Ti__MGOarashiPlayer__get_current_attack_type(u32 a0) {
    MGOPlayer* mgoPlayer = (MGOPlayer*)a0;
    u32 result;
    if (Ti__MGOarashiPlayer__is_attack_move(a0) != 0) {  // is_field340_eq151
        result = 1;
    } else {
        u32 kind = mgoPlayer->ctl_mgo->kind;
        result = 2;
        if ((kind ^ 0x37) != 0) {
            u32 a0v = kind ^ 0x38;
            u32 t7 = 3;
            result = 0;
            if (a0v == 0) {
                result = t7;
            }
        }
    }
    return result;
}
}  // namespace n002d5c40

// 002d5c98 (was src/anon/tiny_auto80_queue.cpp)
namespace n002d5c98 {
u32 func_001c0cd8(...) asm("func_001c0cd8");
// Oarashi player: returns 1 when its object at offset 3092 exists and func_001c0cd8 on it is
// nonzero, else 0.
/*TARGET 002d5c98*/
u32 func_002d5c98(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_002d5c98jjjjjjjj");
u32 func_002d5c98(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r2 = 0u;
    r15 = *(u32*)((u32)r4 + (s32)(3092));
    r4 = r15;
    if (r15 != 0u) {
        r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001c0cd8)(r4, r5, r6, r7, r8, r9, r10, r11);
        r2 = ((u32)0u < (u32)r2);
    }
    return r2;
}
}  // namespace n002d5c98

// 002d5cc8 (was src/anon/tiny_auto80_queue.cpp)
namespace n002d5cc8 {
u32 Ti__MGOarashiPlayer__is_attack_move(...) asm("Ti__MGOarashiPlayer__is_attack_move");
// Oarashi player: returns 1 when it is in an attack move and flag bit 0 is set.
/*TARGET 002d5cc8*/
u32 Ti__MGOarashiPlayer__is_attack_move_bit0(u32 mgoPlayer) asm("_Z40Ti__MGOarashiPlayer__is_attack_move_bit0j");
u32 Ti__MGOarashiPlayer__is_attack_move_bit0(u32 mgoPlayer) {
    u32 result = 0;

    if (Ti__MGOarashiPlayer__is_attack_move(mgoPlayer) != 0) {  // is_field340_eq151
        u32 t7 = ((MGOPlayer*)mgoPlayer)->flags_238;
        t7 &= 1u;
        result = (0u < t7) ? 1u : 0u;
    }

    return result;
}
}  // namespace n002d5cc8

// 002d5d10 (was src/anon/batch_w17.cpp)
namespace n002d5d10 {
// 0x002c6158: definition moved into src/worldmap/cameramanager.cpp

extern u32 ti_mg_oarashi_po_vtable asm("ti_mg_oarashi_po_vtable");
void obj_init_field1416_bit800(void*, u32, u32, u32) asm("obj_init_field1416_bit800");
// obj_init_field1416_bit800
void Ti__IntervalVoice__IntervalVoice(void*) asm("Ti__IntervalVoice__IntervalVoice");
// Oarashi minigame Pooh constructor: builds the base object, sets its vtable and starts its interval voice.
/*TARGET 002d5d10*/
void Ti__MGOarashiPo__ctor(u8* p, u32 a, u32 b) asm("Ti__MGOarashiPo__ctor");
void Ti__MGOarashiPo__ctor(u8* p, u32 a, u32 b) {
    obj_init_field1416_bit800(p, a, 1, b);  // obj_init_field1416_bit800
    *(void**)p = &ti_mg_oarashi_po_vtable;
    Ti__IntervalVoice__IntervalVoice(((MGOPo*)p)->voice);
}
}  // namespace n002d5d10

// 002d5d50 (was src/anon/batch_w18.cpp)
namespace n002d5d50 {
// 0x002d1840: definition moved into src/anon/unit_002cf260.cpp

extern u32 ti_mg_oarashi_po_vtable asm("ti_mg_oarashi_po_vtable");
void obj_init_field1416_bit800(void*, u32, u32, u32) asm("obj_init_field1416_bit800");
// obj_init_field1416_bit800
void Ti__IntervalVoice__IntervalVoice(void*) asm("Ti__IntervalVoice__IntervalVoice");
// Oarashi minigame Pooh constructor: builds the base object, sets its vtable and starts its interval voice.
/*TARGET 002d5d50*/
void Ti__MGOarashiPo__ctor_2(u8* p, u32 a, u32 b) asm("Ti__MGOarashiPo__ctor_2");
void Ti__MGOarashiPo__ctor_2(u8* p, u32 a, u32 b) {
    obj_init_field1416_bit800(p, a, 1, b);  // obj_init_field1416_bit800
    *(void**)p = &ti_mg_oarashi_po_vtable;
    Ti__IntervalVoice__IntervalVoice(((MGOPo*)p)->voice);
}
}  // namespace n002d5d50

// 002d5d90 (was never written: gap function)
namespace n002d5d90 {
extern u8 ti_mg_oarashi_po_vtable[] asm("ti_mg_oarashi_po_vtable");
void to_2e7458(u8*) asm("to_2e7458");
void Ti__MGObj__dtor_2(u8*) asm("Ti__MGObj__dtor_2");
struct NoTail { ~NoTail() {} };
// Oarashi minigame object destructor: sets its vtable, frees its voice and runs the base destructor.
void func_002d5d90(u8* o) asm("func_002d5d90");
void func_002d5d90(u8* o)
{
    NoTail nt;
    *(u8**)o = ti_mg_oarashi_po_vtable;
    to_2e7458(((MGOPo*)o)->voice);
    Ti__MGObj__dtor_2(o);
}
}  // namespace n002d5d90

// 002d5dd0 (was src/anon/batch_w19.cpp)
namespace n002d5dd0 {
u8 Ti__MGObj__dtor_2(void*) asm("Ti__MGObj__dtor_2");
u8 to_2e7458(void*) asm("to_2e7458");
extern u8 ti_mg_oarashi_po_vtable[] asm("ti_mg_oarashi_po_vtable");
// Oarashi minigame Pooh destructor: sets its vtable, frees its voice and runs the base destructor.
/*TARGET 002d5dd0*/
u32 Ti__MGOarashiPo__dtor(u8* p) asm("Ti__MGOarashiPo__dtor");
u32 Ti__MGOarashiPo__dtor(u8* p) {
    *(void**)p = ti_mg_oarashi_po_vtable;
    to_2e7458(((MGOPo*)p)->voice);  // to_2e7458
    return Ti__MGObj__dtor_2(p);
}
}  // namespace n002d5dd0

// 002d5e10 (was src/anon/batch_w32.cpp)
namespace n002d5e10 {
extern u8 ti_mg_oarashi_po_vtable[] asm("ti_mg_oarashi_po_vtable");
void to_2e7458(void*) asm("to_2e7458");
// to_2e7458
void Ti__MGObj__dtor_2(void*) asm("Ti__MGObj__dtor_2");
void func_00105110(void*) asm("func_00105110");
/*TARGET 002d5e10*/
// 0x002bc398: definition moved into src/anon/unit_002bb8b0.cpp

void Ti__MGOarashiPo__dtor_delete(void** p) asm("Ti__MGOarashiPo__dtor_delete");
// 0x002bc398: definition moved into src/anon/unit_002bb8b0.cpp

void Ti__MGOarashiPo__dtor_delete(void** p) {
    p[0] = ti_mg_oarashi_po_vtable;
    to_2e7458(((MGOPo*)p)->voice);  // to_2e7458
    Ti__MGObj__dtor_2(p);
    func_00105110(p);
}
}  // namespace n002d5e10

// 002d5e50 (was src/anon/batch_w90.cpp)
namespace n002d5e50 {
// 0x002ab368: definition moved into src/anon/unit_002a99c8.cpp

// 002d5e50
void func_002d00a0(void*) asm("func_002d00a0");
s32 func_00181500(s32) asm("func_00181500");
u32 func_002d1260(void) asm("func_002d1260");
void YS__OBJ__attach(void*, u32, s32, s32) asm("YS__OBJ__attach");
u8* func_002d1878(void*) asm("func_002d1878");
void Ti__IntervalVoice__start(void*, void*, s32, void*, f32, f32) asm("Ti__IntervalVoice__start");
extern u8 D_00362380[] asm("D_00362380");
extern u8 D_00362388[] asm("D_00362388");
union PtrWord { void* p; u32 w; };
extern PtrWord ti_mini_game_current asm("ti_mini_game_current");
// Oarashi minigame Po set-up: base init, picks its voice set by a story flag, attaches
// it to the player, clears movement and starts its interval voice.
/*TARGET 002d5e50*/
void Ti__MGOarashiPo___OVR_initialize(u8* self) asm("Ti__MGOarashiPo___OVR_initialize");
void Ti__MGOarashiPo___OVR_initialize(u8* self)
{
    func_002d00a0(self);
    s32 z = func_00181500(9271) == 0;
    D_00362380[1] = 21 - z;
    YS__OBJ__attach(self, func_002d1260(), 67, 0);
    MGOPo* s = (MGOPo*)self;
    s->flags_108 |= 2;
    asm volatile("vsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(s->move_dir) : "memory");
    s->field_b30 = 0;
    *(u32*)&s->separate_time = 0;
    u8* x = s->voice;
    void* q = ti_mini_game_current.p;
    if (q) {
        MGOConfig* a = (MGOConfig*)func_002d1878(q);
        MGOConfig* b = (MGOConfig*)func_002d1878(q);
        Ti__IntervalVoice__start(x, self, 3, D_00362388, a->voice_interval_0, b->voice_interval_1);
    }
}
}  // namespace n002d5e50

// 002d5f48 (was src/anon/batch_w1337.cpp)
namespace n002d5f48 {
#define QCOPY1337(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
#define QCOPY4_1337(d, s) asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)" : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory")
struct QV1337 {
    f32 x, y, z, w;
    QV1337() {}
    QV1337(const QV1337& o) { QCOPY1337(this, &o); }
    QV1337& operator=(const QV1337& o) { if (this != &o) QCOPY1337(this, &o); return *this; }
} __attribute__((aligned(16)));
struct QM1337 {
    QV1337 r[4];
    QM1337() {}
    QM1337(const QM1337& o) { QCOPY4_1337(this, &o); }
    QV1337 operator*(const QV1337& v) const {
        QV1337 o;
        asm volatile("lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)" : : "r"(&o), "r"(this), "r"(&v) : "memory");
        return o;
    }
    void invOrtho() {
        asm volatile("lq $8, 0(%0)\n\tlq $9, 16(%0)\n\tlq $10, 32(%0)\n\tqmfc2 $11, $vf0\n\tlqc2 $vf4, 48(%0)\n\t"
            "pextlw $12, $9, $8\n\tpextuw $13, $9, $8\n\tpextlw $14, $11, $10\n\tpextuw $15, $11, $10\n\t"
            "pcpyld $8, $14, $12\n\tpcpyud $9, $12, $14\n\tpcpyld $10, $15, $13\n\t"
            "qmtc2 $8, $vf1\n\tqmtc2 $9, $vf2\n\tqmtc2 $10, $vf3\n\t"
            "vmulax.xyz ACC, $vf1, $vf4x\n\tvmadday.xyz ACC, $vf2, $vf4y\n\tvmaddz.xyz $vf4, $vf3, $vf4z\n\tvsub.xyz $vf4, $vf0, $vf4\n\t"
            "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsqc2 $vf4, 48(%0)" : : "r"(this) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
    }
} __attribute__((aligned(16)));
// 0x002d0718: definition moved into src/anon/unit_002cf260.cpp


extern u8* ti_mini_game_current asm("ti_mini_game_current");
void BtlObj_pre_exec(void*) asm("_ZN2YS6BTLOBJ13_OVR_pre_execEv");
s32 Obj_is_attach(void*) asm("_ZN2YS3OBJ9is_attachEv");
void Obj_set_pos(void*, const QV1337*) asm("_ZN2YS3OBJ7set_posERKN2kn7FVectorE");
QV1337* YS__OBJ__get_pos(void*) asm("YS__OBJ__get_pos");
QM1337* Ti__MGOarashi__pre_camera_matrix(u8*) asm("Ti__MGOarashi__pre_camera_matrix");
QM1337* Ti__MGOarashi__camera_matrix(u8*) asm("Ti__MGOarashi__camera_matrix");
void YS__OBJ__set_wish_dir(void*, QV1337*) asm("YS__OBJ__set_wish_dir");
// Oarashi minigame honey pot before update: when free it is kept in the camera's plane
// (z flattened) as the camera moves, facing its move direction; when attached it is
// flagged as held.
/*TARGET 002d5f48*/
void Ti__MGOarashiPo___OVR_pre_exec(u8* self) asm("Ti__MGOarashiPo___OVR_pre_exec");
void Ti__MGOarashiPo___OVR_pre_exec(u8* self) {
    u8* other;
    BtlObj_pre_exec(self);
    other = ti_mini_game_current;
    if (other == 0) return;
    if (Obj_is_attach(self) == 0) {
        QV1337 pos(*YS__OBJ__get_pos(self));
        QM1337 m(*Ti__MGOarashi__pre_camera_matrix(other));
        m.invOrtho();
        pos.w = 1.0f;
        QV1337 local = m * pos;
        local.z = 0.0f;
        QV1337 world = *Ti__MGOarashi__camera_matrix(other) * local;
        world.z = 0.0f;
        Obj_set_pos(self, &world);
        QV1337 v(*(QV1337*)((MGOPo*)self)->move_dir);
        YS__OBJ__set_wish_dir(self, &v);
    } else {
        ((MGOPo*)self)->flags_108 |= 2;
    }
}
}  // namespace n002d5f48

// 002d60e8 (was src/anon/batch_w79.cpp)
namespace n002d60e8 {
extern void* ti_mini_game_current asm("ti_mini_game_current");
u8* func_002d1878(void*) asm("func_002d1878");
/*TARGET 002d60e8*/
// 0x002c5c50: definition moved into src/anon/unit_002c53c8.cpp

// Interpolates between two keys by the current time.
f32 Ti__MGOarashiPo__get_separate_speed(u8* p) asm("Ti__MGOarashiPo__get_separate_speed");
// 0x002c5c50: definition moved into src/anon/unit_002c53c8.cpp

// Interpolates between two keys by the current time.
f32 Ti__MGOarashiPo__get_separate_speed(u8* p) {
    void* o = ti_mini_game_current;
    MGOConfig* a = (MGOConfig*)func_002d1878(o);
    MGOConfig* b = (MGOConfig*)func_002d1878(o);
    MGOConfig* c = (MGOConfig*)func_002d1878(o);
    MGOConfig* d = (MGOConfig*)func_002d1878(o);
    f32 x = ((MGOPo*)p)->separate_time;
    f32 k = b->separate_hold_time;
    f32 w;
    if (x < k) return a->separate_speed_start;
    w = c->separate_blend_time;
    if (x < k + w) {
        f32 t = (x - k) / w;
        return a->separate_speed_start * (1.0f - t) + d->separate_speed_end * t;
    }
    return d->separate_speed_end;
}
}  // namespace n002d60e8

// 002d61c0 (was never written: gap function)
namespace n002d61c0 {
struct V {
    f32 x, y, z, w;
    V() {}
    V(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }
    void Zero() { asm volatile("vsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(this) : "memory"); }
    V& operator=(const V& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    f32 normalize() {
        f32 len;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)\n\t.set reorder"
            : "=f"(len) : "r"(this) : "$8", "memory");
        return len;
    }
} __attribute__((aligned(16)));
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
void YS__OBJ___OVR_exec(u8*) asm("YS__OBJ___OVR_exec");
u32 func_001c0cd8(u8*) asm("func_001c0cd8");
void YS__OBJ__set_xyzrot(u8*, V*) asm("YS__OBJ__set_xyzrot");
void func_0016ace0(u8*, V*) asm("func_0016ace0");
void Ti__Path__search_near_point_from_pre_point_nocycle(u8*) asm("Ti__Path__search_near_point_from_pre_point_nocycle");
f32 Ti__MGOarashiPo__get_separate_speed(u8*) asm("Ti__MGOarashiPo__get_separate_speed");
// Oarashi minigame Po update: when attached it holds a fixed rotation and stops;
// otherwise follows its path and moves away at its separate speed, counting the separate
// time.
void func_002d61c0(u8* o) asm("func_002d61c0");
void func_002d61c0(u8* o)
{
    MGOPo* s = (MGOPo*)o;
    V* d = (V*)s->movement;
    YS__OBJ___OVR_exec(o);
    d->Zero();
    if (func_001c0cd8(o)) {
        V a(-1.5707963f, -1.5707963f, 0.0f, 0.0f);
        YS__OBJ__set_xyzrot(o, &a);
        V b(0.0f, 0.0f, 0.0f, 0.0f);
        func_0016ace0(o, &b);
    } else {
        Ti__Path__search_near_point_from_pre_point_nocycle(o);
        *d = *(V*)s->move_dir;
        d->normalize();
        s->movement[3] = Ti__MGOarashiPo__get_separate_speed(o);
        s->separate_time += dk_vsync_func_frame_time;
    }
}
}  // namespace n002d61c0

