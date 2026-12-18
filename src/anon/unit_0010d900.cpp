/*
 * System overview: target search for party members (kn::Friend).
 * What it does in the game: picks which enemy an ally attacks: searchEnemy_lockon walks the friend
 *   object list and takes the first valid active enemy target; searchEnemy_playerTarget takes the
 *   player's current target when valid and in range; searchEnemy_playerAttacker picks among enemies
 *   in a damage or reflect motion; another picks the closest live attackable enemy. Each writes the
 *   result to `out`.
 * Globals: friend_obj_list. Connections: YS::TARGET (target records) and the per-ally personalities
 *   such as kn::Genie (unit_00119bf8.cpp).
 */
// Linked unit 0x0010d900-0x0010dee8 (one namespace per old matched source; class methods in their own namespace).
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

// 0010d900 (was src/anon/tiny.cpp)
namespace n0010d900 {
void kn__Friend__searchEnemy_free(void*) asm("_Z28kn__Friend__searchEnemy_freePv");
/*TARGET 0010d900*/
void kn__Friend__searchEnemy_lockon(BD_VALUE* bd) asm("_Z30kn__Friend__searchEnemy_lockonP8BD_VALUE");
void kn__Friend__searchEnemy_lockon(BD_VALUE* bd) { kn__Friend__searchEnemy_free(bd); }
}  // namespace n0010d900

// 0010d918 (was src/anon/batch_w3680.cpp)
namespace n0010d918 {
void func_00190128(void*) asm("func_00190128");
struct QW { f32 x, y, z, w; QW() {} } __attribute__((aligned(16)));
struct Tgt {
    s32 a, b, c, d, e;
    Tgt() { func_00190128(this); }
};
struct Hit { s32 p0; f32 r; s32 p8; s32 z; QW v; Hit() { z = 0; } };
extern u32 friend_obj_list[8] asm("friend_obj_list");
extern s32 friend_obj_list_count asm("friend_obj_list_count");
void func_00190878(Tgt*, u32, s32) asm("func_00190878");
s32 YS__TARGET__each(Tgt*, s32) asm("YS__TARGET__each");
s32 func_001901c0(Tgt*) asm("func_001901c0");
s32 kn__Friend__is_active_enemy_obj(u32) asm("kn__Friend__is_active_enemy_obj");
// Ally enemy search: walks the friend object list from the end and, for each object,
// scans its targets for the first one that passes the target check and is an active
// enemy; that target is copied to `out`.
/*TARGET 0010d918*/
void kn__Friend__searchEnemy_playerAttacker(s32 a0, s32 a1, Tgt* out) asm("kn__Friend__searchEnemy_playerAttacker");
void kn__Friend__searchEnemy_playerAttacker(s32 a0, s32 a1, Tgt* out) {
    s32 i;
    for (i = friend_obj_list_count - 1; i >= 0; i--) {
        Hit hit;
        u32 id = friend_obj_list[i];
        Tgt it;
        func_00190878(&it, id, 0);
        s32 k = 0;
        while ((k = YS__TARGET__each(&it, k)) != 0) {
            if (it.a != friend_obj_list[i]) break;
            if (!func_001901c0(&it)) continue;
            if (!kn__Friend__is_active_enemy_obj(friend_obj_list[i])) continue;
            *out = it;
            break;
        }
    }
}
}  // namespace n0010d918

// 0010da40 (was src/anon/batch_w2393_nsa.cpp)
namespace n0010da40 {
/* batch w2393: built with -fno-strict-aliasing (_nsa). */

struct Vec10da40 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct Hnd10da40 { s32 id; s32 a; s32 b; s32 c; s32 d; };
struct Info10da40 { s32 p0; f32 r; s32 p8; s32 pc; Vec10da40 pos; Info10da40() { pc = 0; } };
s32 func_00190140(Hnd10da40*) asm("_ZNK2YS6TARGET8is_existEv");
void func_00190128(Hnd10da40*) asm("func_00190128");
void func_00190878(Hnd10da40*, s32, s32) asm("_ZN2YS6TARGET7set_objEPNS_3OBJEi");
s32 YS__TARGET__each(Hnd10da40*, s32) asm("YS__TARGET__each");
void YS__COLLISION__set(Info10da40*, s32, s32) asm("YS__COLLISION__set");
void* YS__OBJ__get_pos(void*) asm("YS__OBJ__get_pos");
extern Hnd10da40 friend_leader_target asm("friend_leader_target");
extern s32 D_003417c4 asm("D_003417c4");
static inline void vsub10da40(const Vec10da40* a, const Vec10da40* b, Vec10da40* r) {
    asm volatile("lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)" : : "r"(a), "r"(b), "r"(r) : "memory");
}
static inline f32 vlen10da40(const Vec10da40* a) {
    f32 len;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0" : "=f"(len) : "r"(a) : "$8", "memory");
    return len;
}
static inline bool valid10da40(Hnd10da40* h) { return func_00190140(h) && h->id != 0; }
// Picks the player's current target as a party member's target when it is valid and in
// range; writes it to `out`.
/*TARGET 0010da40*/
void kn__Friend__searchEnemy_playerTarget(void* self, s32 unused, Hnd10da40* out) asm("kn__Friend__searchEnemy_playerTarget");
void kn__Friend__searchEnemy_playerTarget(void* self, s32 unused, Hnd10da40* out) {
    if (D_003417c4 == 0) return;
    if (valid10da40(&friend_leader_target) && friend_leader_target.id == D_003417c4) {
        *out = friend_leader_target;
        return;
    }
    Info10da40 info;
    f32 best = 0.0f;
    s32 key = D_003417c4;
    Hnd10da40 it;
    func_00190128(&it);
    s32 cur = 0;
    func_00190878(&it, key, 0);
    while ((cur = YS__TARGET__each(&it, cur)) != 0 && it.id == D_003417c4) {
        YS__COLLISION__set(&info, it.id, cur);
        Vec10da40* p = (Vec10da40*)YS__OBJ__get_pos(self);
        Vec10da40 d;
        vsub10da40(&info.pos, p, &d);
        f32 dist = vlen10da40(&d) - info.r;
        if (best == 0.0f || dist < best) {
            best = dist;
            *out = it;
        }
    }
}
}  // namespace n0010da40

// 0010dc08, 0010dd80 (were gap, never written): nearest target of the friend's targets (two filters).
namespace g0010dc08 {
struct Tgt { u32 obj; u32 a, b, c, d; };
struct TI { f32 f0; f32 r; f32 f8; u32 f12; f32 pos[4]; } __attribute__((aligned(16)));
struct Q { f32 v[4]; } __attribute__((aligned(16)));
struct Kind { u8 pad[8]; u32 flags; };
struct Obj { u8 pad[12]; Kind* kind; };
void tgt_ctor(Tgt*) asm("_ZN2YS6TARGETC1Ev");
u32 YS__TARGET__each(Tgt*, u32) asm("YS__TARGET__each");
s32 kn__Friend__is_active_enemy_target(Tgt*) asm("kn__Friend__is_active_enemy_target");
s32 can_attack(Tgt*) asm("_ZNK2YS6TARGET10can_attackEv");
s32 YS__BTLOBJ__is_damage_motion(u32) asm("_Z28YS__BTLOBJ__is_damage_motionjjjj");
s32 YS__BTLOBJ__is_reflect_motion(u32) asm("YS__BTLOBJ__is_reflect_motion");
void YS__COLLISION__set(TI*, u32, u32) asm("YS__COLLISION__set");
Q* YS__OBJ__get_pos(u8*) asm("YS__OBJ__get_pos");
// Picks an enemy target for a party member from the enemies that are currently in a damage or
// reflect motion; writes it to `out`.
void func_0010dc08(u8* self, u32, Tgt* out) asm("func_0010dc08");
void func_0010dc08(u8* self, u32, Tgt* out)
{
    TI ti;
    Tgt t;
    Q d;
    f32 best = 0.0f;
    u32 cur = 0;
    ti.f12 = 0;
    tgt_ctor(&t);
    while ((cur = YS__TARGET__each(&t, cur)) != 0) {
        if (!kn__Friend__is_active_enemy_target(&t)) continue;
        if (!can_attack(&t)) continue;
        u32 o = t.obj;
        if (!YS__BTLOBJ__is_damage_motion(o) && !YS__BTLOBJ__is_reflect_motion(o)) continue;
        YS__COLLISION__set(&ti, o, cur);
        f32 len;
        asm volatile("lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)" : : "r"(ti.pos), "r"(YS__OBJ__get_pos(self)), "r"(&d) : "memory");
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0" : "=f"(len) : "r"(&d) : "$8");
        len = len - ti.r;
        if (best == 0.0f || len < best) {
            best = len;
            *out = t;
        }
    }
}
// Picks an enemy target for a party member: keeps the closest live, attackable enemy and
// writes it to `out`.
void func_0010dd80(u8* self, u32, Tgt* out) asm("func_0010dd80");
void func_0010dd80(u8* self, u32, Tgt* out)
{
    TI ti;
    Tgt t;
    Q d;
    f32 best = 0.0f;
    u32 cur = 0;
    ti.f12 = 0;
    tgt_ctor(&t);
    while ((cur = YS__TARGET__each(&t, cur)) != 0) {
        if (!kn__Friend__is_active_enemy_target(&t)) continue;
        if (!can_attack(&t)) continue;
        Obj* o = (Obj*)t.obj;
        if (!o->kind) continue;
        if (!(o->kind->flags & 0x40)) continue;
        YS__COLLISION__set(&ti, (u32)o, cur);
        f32 len;
        asm volatile("lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)" : : "r"(ti.pos), "r"(YS__OBJ__get_pos(self)), "r"(&d) : "memory");
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0" : "=f"(len) : "r"(&d) : "$8");
        len = len - ti.r;
        if (best == 0.0f || len < best) {
            best = len;
            *out = t;
        }
    }
}
}  // namespace g0010dc08
