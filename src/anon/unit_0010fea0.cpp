/*
 * System overview: ally battle and follow behaviour (kn::Friend).
 * What it does in the game: an AI party member follows the player (adjusting its speed by the
 *   follow mode), follows and attacks its enemy target, picks its battle action, and passes attack
 *   and damage events to its personality before the default handling.
 * Main functions: kn::Friend::followPlayer, followEnemy, adjustSpeed, battleAction,
 *   _OVR_attack_callback, kn_friend_get_repeated_action, the default action and damage handler.
 * Globals: kn_friend_party_chara.
 * Connections: kn::FriendPersonality and the other kn::Friend units.
 */
// Linked unit 0x0010fea0-0x001109c8 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "unit_001117d8_structs.hpp"  // FdObj (kn::Friend)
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

// 0010fea0 (was src/anon/batch_w42.cpp)
namespace n0010fea0 {
// 00109360: moved to src/anon/unit_001085a8.cpp

// 0010fea0: common value of three slots, or 0
s32 check_2924_lt14(void*) asm("check_2924_lt14");
/*TARGET 0010fea0*/
// check_2924_lt14
s32 kn_friend_get_repeated_action(u8* p) asm("kn_friend_get_repeated_action");
// check_2924_lt14
s32 kn_friend_get_repeated_action(u8* p)
{
    if (check_2924_lt14(p)) return 0;
    s32* a = (s32*)(p + 3156);
    for (s32 i = 1; i < 3; i++) {
        if (a[0] != a[i]) return 0;
    }
    return a[0];
}
}  // namespace n0010fea0

// 0010ff08 (was src/anon/batch_w3903_nsa.cpp)
namespace n0010ff08 {
struct Ent10ff08;
struct Tgt10ff08;
struct Who10ff08;
typedef s32 (Who10ff08::*Pick10ff08)(Ent10ff08*, Tgt10ff08*, s32*, s32);
struct Tgt10ff08;
void func_00190128(Tgt10ff08*) asm("func_00190128");
struct Tgt10ff08 {
    s32 f0, f4, f8, f12, f16;
    Tgt10ff08() { func_00190128(this); }
};
struct V10ff08 {
    f32 x, y, z, w;
    V10ff08() {}
    V10ff08(const V10ff08& o) { asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory"); }
} __attribute__((aligned(16)));
struct Pt10ff08 { f32 x, y, z, w, r; };
struct Q10ff08 { u8 pad[8]; s32 n; };
struct Other10ff08 { u8 pad[384]; s32 level; };
struct Who10ff08 { s32 dummy; };
struct Ent10ff08 {
    u32 flags;
    Pick10ff08 pick;
    u8 pad[4];
    Q10ff08* q;
    u8 pad2[8];
    s32 slot;
    u8 pad3[4];
};
struct Cand10ff08 {
    Ent10ff08* e;
    Tgt10ff08 t;
    s32 score;
};
struct Cam10ff08 {
    u8 pad0[1164];
    Other10ff08* other;
    u8 pad1[2548 - 1168];
    Tgt10ff08 tgt;
    u8 pad1b[2912 - 2568];
    Who10ff08* who;
    u8 pad2[2940 - 2916];
    u32 flags;
    u8 pad3[3072 - 2944];
    V10ff08 dir;
    u8 pad3b[3168 - 3088];
    Ent10ff08* cur;
    s32 score;
    u8 pad4[3304 - 3176];
    s32 count;
};
extern s8 kn_friend_battle_cands_guard asm("kn_friend_battle_cands_guard");
extern Cand10ff08 kn_friend_battle_cands[32] asm("kn_friend_battle_cands");
s32 kn__Friend__emergencyAction(Cam10ff08*) asm("kn__Friend__emergencyAction");
s32 is_field912_set(Cam10ff08*) asm("is_field912_set");
s32 kn__FriendPersonality__getActionTblSize(Who10ff08*) asm("kn__FriendPersonality__getActionTblSize");
Ent10ff08* kn__FriendPersonality__getActionTable(Who10ff08*) asm("kn__FriendPersonality__getActionTable");
s32 YS__SHEET__is_mpdrive(Other10ff08*) asm("YS__SHEET__is_mpdrive");
s32 func_0010f648(s32) asm("func_0010f648");
s32 kn_friend_can_attack_now(Cam10ff08*) asm("kn_friend_can_attack_now");
f32 kn__Friend__getFRand(void) asm("kn__Friend__getFRand");
f32 kn__FriendPersonality__getHopRatio(Who10ff08*) asm("kn__FriendPersonality__getHopRatio");
s32 kn__FriendPersonality__getHopParamNum(Who10ff08*) asm("kn__FriendPersonality__getHopParamNum");
Pt10ff08* kn__FriendPersonality__getHopParam(Who10ff08*, s32) asm("kn__FriendPersonality__getHopParam");
void kn__Friend__startHop(Cam10ff08*, f32, f32, f32, f32, f32) asm("kn__Friend__startHop");
void kn_friend_push_action_history(Cam10ff08*, Ent10ff08*) asm("kn_friend_push_action_history");
void func_0010eed8(Cam10ff08*, Ent10ff08*, s32) asm("func_0010eed8");
void func_00110630(Cam10ff08*) asm("func_00110630");
Ent10ff08* kn_friend_get_repeated_action(Cam10ff08*) asm("kn_friend_get_repeated_action");
u8* func_00112570(Cam10ff08*) asm("func_00112570");
void YS__OBJ__set_wish_dir(Cam10ff08*, V10ff08*) asm("YS__OBJ__set_wish_dir");
/*TARGET 0010ff08*/
// kn__Friend__battleAction: camera target choice. Collects candidate entities whose pick callback accepts them
// (pass 0 skips kind 2 and entities refused by YS__SHEET__is_mpdrive, pass 1 takes only kind 2), then picks one at random.
void kn__Friend__battleAction(Cam10ff08* c) asm("kn__Friend__battleAction");
// kn__Friend__battleAction: camera target choice. Collects candidate entities whose pick callback accepts them
// (pass 0 skips kind 2 and entities refused by YS__SHEET__is_mpdrive, pass 1 takes only kind 2), then picks one at random.
void kn__Friend__battleAction(Cam10ff08* c)
{
    if (kn__Friend__emergencyAction(c)) return;
    if (is_field912_set(c)) return;
    s32 n = kn__FriendPersonality__getActionTblSize(c->who);
    Ent10ff08* ents = kn__FriendPersonality__getActionTable(c->who);
    if (!kn_friend_battle_cands_guard) {
        Cand10ff08* p = kn_friend_battle_cands;
        for (s32 k = 31; k != -1; k--) {
            func_00190128(&p->t);
            p++;
        }
        kn_friend_battle_cands_guard = 1;
    }
    s32 cnt; // one counter for both random picks (point count here, candidate count in the loop below)
    Tgt10ff08 t;
    V10ff08* dp;
    s32 score;
    if (c->cur) {
        if (c->cur->flags & 0x200) {
            c->flags |= 4;
            t = c->tgt;
            score = c->score;
            if ((c->who->*c->cur->pick)(c->cur, &t, &score, 1)) {
                (c->who->*c->cur->pick)(c->cur, &t, &score, 0);
                return;
            }
        }
    }
    if (c->cur && (c->cur->flags & 2) && kn_friend_can_attack_now(c) && kn__Friend__getFRand() < kn__FriendPersonality__getHopRatio(c->who)) {
        cnt = kn__FriendPersonality__getHopParamNum(c->who);
        if (cnt > 0) {
            Pt10ff08* v = kn__FriendPersonality__getHopParam(c->who, func_0010f648(cnt));
            kn__Friend__startHop(c, v->x, v->y, v->z, v->w, v->r);
            c->count = 0;
            func_0010eed8(c, 0, 0);
            return;
        }
    }
    if (!(c->flags & 0x800) && c->count >= 2) {
        func_00110630(c);
        c->count = 0;
        func_0010eed8(c, 0, 0);
        return;
    }
    Ent10ff08* prev;
    s32 refused = 0;
    c->flags &= ~4;
    Cand10ff08* pick = 0;
    s32 pass = 0;
    prev = kn_friend_get_repeated_action(c);
    do {
        cnt = 0;
        for (s32 i = 0; i < n; i++) {
            if (!ents[i].pick) continue;
            u8 kind;
            if (ents[i].slot == -1) kind = 0;
            else kind = func_00112570(c)[ents[i].slot + 1];
            bool skip = false;
            if (!pass) {
                if (kind == 2) {
                    skip = true;
                } else if (ents[i].q && ents[i].q->n > 0) {
                    if (c->other) skip = YS__SHEET__is_mpdrive(c->other) != 0;
                    if (kind == 1 && c->other && c->other->level < ents[i].q->n) skip = true;
                }
            } else {
                skip = kind != 2;
            }
            if (skip) continue;
            func_00190128(&t);
            if ((c->who->*ents[i].pick)(&ents[i], &t, &score, 1) && cnt < 32) {
                kn_friend_battle_cands[cnt].e = &ents[i];
                kn_friend_battle_cands[cnt].t = t;
                kn_friend_battle_cands[cnt].score = score;
                cnt++;
            }
        }
        if (cnt > 0) {
            pick = &kn_friend_battle_cands[func_0010f648(cnt)];
            if (pick->e == prev) {
                pick = 0;
                refused = 1;
            }
        }
        if (pick) goto found;
        pass++;
    } while (refused && pass < 2);
    dp = &c->dir;
    func_00110630(c);
    c->dir.w = 0.0f;
    c->count = 0;
    func_0010eed8(c, 0, 0);
    {
        V10ff08 d = *dp;
        YS__OBJ__set_wish_dir(c, &d);
    }
    return;
found:
    (c->who->*pick->e->pick)(pick->e, &pick->t, &pick->score, 0);
    u32 f = pick->e->flags & 1;
    if (f == 0) {
        kn_friend_push_action_history(c, pick->e);
        c->count++;
    } else {
        c->count = 0;
    }
    func_0010eed8(c, pick->e, pick->score);
}
}  // namespace n0010ff08

// 00110500 (was src/anon/batch_w94.cpp)
namespace n00110500 {
void func_0010e810(u8*, u8*) asm("func_0010e810");
f32 kn__Friend__getMoveSpeed(u8*, s32) asm("kn__Friend__getMoveSpeed");
// float2_get_by_index
extern u8* kn_friend_party_chara asm("kn_friend_party_chara");
static inline f32 vlen(void* v) {
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\t"
                 "vaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2 $8, $vi22\n\tmtc1 $8, %0"
                 : "=f"(r) : "r"(v) : "$8");
    return r;
}
// Ally follow step: updates the follow movement; in follow modes 12/15/16 and 13, when its speed
// is above getMoveSpeed(p, 1) but below the party leader's speed, raises it to the leader's speed
// (plus 2 in modes 12/15/16).
/*TARGET 00110500*/
void kn__Friend__followPlayer(u8* p) asm("kn__Friend__followPlayer");
void kn__Friend__followPlayer(u8* p) {
    func_0010e810(p, p + 2944);
    switch (((FdObj*)p)->field_b6c) {
    case 12:
    case 15:
    case 16:
        if (kn__Friend__getMoveSpeed(p, 1) < ((FdObj*)p)->be0.movement[3]) {  // float2_get_by_index
            f32 l = vlen(kn_friend_party_chara + 0x860);
            if (((FdObj*)p)->be0.movement[3] < l) ((FdObj*)p)->be0.movement[3] = l + 2.0f;
        }
        break;
    case 13:
        if (kn__Friend__getMoveSpeed(p, 1) < ((FdObj*)p)->be0.movement[3]) {  // float2_get_by_index
            f32 l = vlen(kn_friend_party_chara + 0x860);
            if (((FdObj*)p)->be0.movement[3] < l) ((FdObj*)p)->be0.movement[3] = l;
        }
        break;
    }
}
}  // namespace n00110500

// 00110618 (was src/naka/libkn/friend.cpp)
namespace kn { // method 00110618
extern void Friend_followMove(void*, void const*) asm("_ZN2kn6Friend10followMoveEPKNS_6VecSetE");
class Friend;
/*TARGET 00110618*/
void Friend::followEnemy() {
    Friend_followMove(this, reinterpret_cast<u8 const*>(this) + 2992u);
}
}  // kn

// 00110630 (was src/anon/auto80_199_queue.cpp)
namespace n00110630 {
u32 kn_friend_can_attack_target(u8* a0) asm("_Z27kn_friend_can_attack_targetPh");
// Ally default action: if the ally is not locked out (flag 0x1000) and can attack its
// target it switches to the attack routine; otherwise, unless flag 0x20000 is set, it
// follows the player.
/*TARGET 00110630*/
/*AMBIG*/ void func_00110630(u8* a0);
void func_00110630(u8* fdObjArg) {
    u8* fdObj = fdObjArg;
    u32 flags = ((FdObj*)fdObj)->flags;

    if ((flags & 0x1000) == 0) {
        if (kn_friend_can_attack_target(fdObj) != 0) {
            func_00110618(fdObj);
            return;
        }
        flags = ((FdObj*)fdObj)->flags;
    }

    if ((flags & 0x20000) != 0) {
        return;
    }

    kn__Friend__followPlayer(fdObj);
}
}  // namespace n00110630

// 001106a0 (was src/anon/batch_w2352.cpp)
namespace n001106a0 {
/* VU0 macro-mode vector helpers (hand-written asm in the original math library). */
struct V6a0 {
    f32 x, y, z, w;
    V6a0() {}
    V6a0& operator=(const V6a0& o)
    {
        if (this != &o) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    V6a0 operator+(const V6a0& b) const
    {
        V6a0 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
    V6a0 operator*(f32 k) const
    {
        V6a0 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "f"(k) : "$8", "memory");
        return r;
    }
    V6a0& operator+=(const V6a0& b)
    {
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&b) : "memory");
        return *this;
    }
    void zero() { asm volatile(".set noreorder\n\tvsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(this) : "memory"); }
    f32 normalize()
    {
        f32 len;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)\n\t.set reorder" : "=f"(len) : "r"(this) : "$8", "memory");
        return len;
    }
} __attribute__((aligned(16)));
struct St6a0 { s32 f0; u32 state; };
struct O6a0 {
    u8 pad0[12];
    St6a0* st;
    u8 pad1[2940 - 16];
    u32 flags;          /* 2940 */
    u8 pad2[3072 - 2944];
    V6a0 dir;           /* 3072, w = zoom value */
    u8 pad3[3184 - 3088];
    V6a0 hist[6];       /* 3184: ring of recent directions */
    s32 hist_pos;       /* 3280 */
};
f32 kn__Friend__getMoveSpeed(O6a0*, s32) asm("kn__Friend__getMoveSpeed");
/*TARGET 001106a0*/
/* 001106a0: smooth the look direction over the last six frames, then snap the zoom value (dir.w) to a level. */
void kn__Friend__adjustSpeed(O6a0* o) asm("kn__Friend__adjustSpeed");
/* 001106a0: smooth the look direction over the last six frames, then snap the zoom value (dir.w) to a level. */
void kn__Friend__adjustSpeed(O6a0* o)
{
    V6a0 v;
    s32 i;
    if (o->st && o->st->state == 2) return;
    if (o->flags & 0x10) v.zero();
    else v = o->dir * o->dir.w;
    if (o->hist_pos < 0) {
        for (i = 0; i < 5; i++) o->hist[i] = v;
        o->hist_pos = 5;
    }
    o->hist[o->hist_pos] = v;
    if (++o->hist_pos >= 6) o->hist_pos = 0;
    v.zero();
    for (i = 0; i < 6; i++) v += o->hist[i];
    v.w = v.normalize() / 6.0f;
    o->dir = (o->dir + v) * 0.5f;
    {
        f32 a = kn__Friend__getMoveSpeed(o, 1);
        f32 b = kn__Friend__getMoveSpeed(o, 2);
        if (o->dir.w < b) {
            if (o->dir.w < a * 0.5f) o->dir.w = 0.0f;
            else if (o->dir.w < (a + b) * 0.5f) o->dir.w = a;
            else o->dir.w = b;
        }
    }
    if (o->flags & 0x10) o->dir.w = kn__Friend__getMoveSpeed(o, 1);
}
}  // namespace n001106a0

// 001108f0 (was gap, never written)
namespace n001108f0 {
struct C; struct CVt { void* f0; void* f4; void* f8; void (*f12)(C*); };
struct C { CVt* vt; };
void YS__FRIEND___OVR_exec_damage(u8*, u8*) asm("YS__FRIEND___OVR_exec_damage");
s32 kn__Friend__is_active_enemy_obj(u32) asm("kn__Friend__is_active_enemy_obj");
// Damage record passed to func_001108f0.
struct Dmg1108f0 {
    u8 pad_0[0x10];
    u32 attacker;       // 0x10, object checked with kn__Friend__is_active_enemy_obj
};
typedef char check_Dmg1108f0_field_10[(offsetof(Dmg1108f0, attacker) == 0x10) ? 1 : -1];
// Party member damage handler: calls the personality's damage hook, runs the default damage, and
// records the attacker as last_attacker when it is an active enemy.
void func_001108f0(u8* p, u8* m) asm("func_001108f0");
void func_001108f0(u8* p, u8* m) {
    C* c = (C*)((FdObj*)p)->personality;
    c->vt->f12(c);
    YS__FRIEND___OVR_exec_damage(p, m);
    if (((Dmg1108f0*)m)->attacker && kn__Friend__is_active_enemy_obj(((Dmg1108f0*)m)->attacker)) ((FdObj*)p)->last_attacker = ((Dmg1108f0*)m)->attacker;
}
}

// 00110960 (was src/anon/auto80_199_queue.cpp)
namespace n00110960 {
// Party member attack callback: notifies its personality, then runs the party attack
// callback.
/*TARGET 00110960*/
void kn__Friend___OVR_attack_callback(u8* fdObjArg, u32 a1, u32 a2, u32 a3) asm("_Z32kn__Friend___OVR_attack_callbackPhjjj");
void kn__Friend___OVR_attack_callback(u8* fdObjArg, u32 a1, u32 a2, u32 a3) {
    u8* fdObj = fdObjArg;
    u32 s3 = a1;
    u32 s1 = a2;
    u32 s2 = a3;

    u32 p = (u32)((FdObj*)fdObj)->personality;
    u32 vtbl = *(u32*)p;
    u32 fn = ((u32*)vtbl)[4];
    ((void (*)(u32))fn)(p);

    YS__PARTY___OVR_attack_callback(fdObj, s3, s1, s2);
}
}  // namespace n00110960

