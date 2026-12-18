/*
 * System overview: ally (party member) helpers of kn::Friend.
 * What it does in the game: decides whether an AI party member may use an action entry now (member,
 *   flags, target, facing), whether it may use an item, whether an ability is equipped and on, sets
 *   its random action timer, turns inertia off and picks the enemy it should deal with first (the
 *   emergency target).
 * Main functions: kn_friend_check_action_conditions, kn::Friend::canItemAction, equipedAbility,
 *   getActionTimer, setActionTimer, getInertia, disableInertia, getMovement, isSameAction,
 *   updateEmergencyTarget.
 * Connections: kn::FriendPersonality and the ally AI in the kn units.
 * Struct layouts: src/anon/unit_0010f338_structs.hpp.
 */
// Linked unit 0x0010f338-0x0010fb10 (one namespace per old matched source; class methods in their own namespace).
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
#include "unit_0010f338_structs.hpp"

// 0010f338 (was src/anon/batch_w1664.cpp)
namespace n0010f338 {
/*TARGET 0010f338*/
f32 kn__Friend__getFieldBf0(u8* p) asm("kn__Friend__getFieldBf0");
f32 kn__Friend__getFieldBf0(u8* p) { return ((FrObj*)p)->field_bf0; }
}  // namespace n0010f338

// 0010f340 (was src/anon/auto200_999_queue.cpp)
namespace n0010f340 {
/*TARGET 0010f340*/
// 00108c00: moved to src/anon/unit_001085a8.cpp

u32 kn__Friend__isInActionRange(u32 a0, u32 a1, u32 a2, f32 a3) asm("_Z27kn__Friend__isInActionRangejjjf");
// 00108c00: moved to src/anon/unit_001085a8.cpp

u32 kn__Friend__isInActionRange(u32 a0, u32 a1, u32 a2, f32 a3) {
    (void)a0;
    FrRelPos* pos = (FrRelPos*)a1;
    FrActRange* r = (FrActRange*)a2;
    u32 flags = r->flags;

    if ((flags & 1u) == 0) {
        f32 f1 = pos->field_2c;
        if (r->field_14 + a3 < f1) {
            return 0;
        }
        if (f1 < (r->field_10 - a3)) {
            return 0;
        }
    }

    if ((flags & 2u) == 0) {
        u32 ok = 1;
        if ((flags & 8u) != 0) {
            f32 f1 = pos->field_2c;
            if (r->field_30 + a3 < f1) goto clear_ok;
            if (f1 < (r->field_2c - a3)) goto clear_ok;
            goto after_ok_check;
clear_ok:
            ok = 0;
after_ok_check:
            ;
        }

        if (ok != 0) {
            f32 f1 = pos->x;
            if (f1 < (-r->field_1c - a3)) {
                return 0;
            }
            if ((a3 - r->field_18) < f1) {
                return 0;
            }
        }
    }

    {
        f32 f1 = pos->field_2c;
        if (!(f1 < r->field_34)) {
            return 1;
        }
        f32 v = fabsf(pos->x);  // fabsf
        if (r->field_38 < v) {
            return 0;
        }
    }
    return 1;
}
}  // namespace n0010f340

// 0010f448 (was src/anon/batch_w3839_nsa.cpp)
namespace n0010f448 {
// w3839: 0010f448 and 00270c70 (both need -fno-strict-aliasing for 00270c70; 0010f448 matches either way).
struct QWf44 { f32 x, y, z, w;
    QWf44() {}
    QWf44(const QWf44& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
} __attribute__((aligned(16)));
static inline f32 Dotf44(const QWf44& a, const QWf44& b) {
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvmul.xyz $vf1, $vf1, $vf2\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0" : "=f"(r) : "r"(&a), "r"(&b) : "$8", "memory");
    return r;
}
struct Kf44 { s32 i0; s32 i4; };
struct Tf44 { s32 i0; s32 i4; s32 i8; u32 flags; };
struct Hf44 { s32 i0; s32 i4; s32 i8; };
struct Of44 {
    u8 p0[12]; Kf44* k; u8 p1[352 - 16]; u32 f160; u8 p2[1164 - 356]; Hf44* h;
    u8 p3[1360 - 1168]; QWf44 v550; u8 p4[2940 - 1376]; u32 fb7c; u8 p5[2992 - 2944]; QWf44 vbb0;
    u8 p6[3024 - 3008]; QWf44 vbd0; u8 p7[3056 - 3040]; f32 fbf0;
};
struct Af44 { u32 flags; s32 i4; s32 i8; s32 ic; Tf44* t; s32 i14; s32 i18; s32 i1c; };
u8* getFSR_f44(Of44*) asm("_ZN2kn6Friend16getFriendSaveRamEv");
s32 ct_10f7b0_f44(Of44*, s32, s32) asm("_Z26kn__Friend__equipedAbilityjjjj");
s32 uc_1a1de0_f44(Hf44*) asm("_Z21YS__SHEET__is_mpdrivejjjj");
s32 kn_friend_can_attack_target(Of44*) asm("kn_friend_can_attack_target");
s32 kn__Friend__isInActionRange(Of44*, QWf44*, Tf44*, f32) asm("kn__Friend__isInActionRange");
/*TARGET 0010f448*/
// Checks whether an action entry may be used now (party member, flags, save state, target, facing).
// The ==3 return shares its block with the failed ctarget call (goto zero) so if-conversion keeps it,
// and the function ends on return 1, which makes cross-jumping keep that early return-0 block.
s32 kn_friend_check_action_conditions(Of44* o, Af44* a, u8 c1, u8 c2) asm("kn_friend_check_action_conditions");
// Checks whether an action entry may be used now (party member, flags, save state, target, facing).
// The ==3 return shares its block with the failed ctarget call (goto zero) so if-conversion keeps it,
// and the function ends on return 1, which makes cross-jumping keep that early return-0 block.
s32 kn_friend_check_action_conditions(Of44* o, Af44* a, u8 c1, u8 c2) {
    if (c1) {
        Kf44* k = o->k;
        if (!k) return 0;
        if (k->i4 != 0 && k->i4 != 31) return 0;
    }
    if (c2 && !(o->f160 & 4)) return 0;
    if (a->i14) {
        if (a->i1c == -1) return 0;
        if ((getFSR_f44(o) + a->i1c)[1] == 3) { zero: return 0; }
        if (!ct_10f7b0_f44(o, a->i14, a->i18)) goto zero;
    }
    if (a->t) {
        if (o->h && a->t->i8 > 0) {
            if (!(o->fb7c & 0x20)) return 0;
            if (uc_1a1de0_f44(o->h)) return 0;
        }
        if (a->flags & 2) {
            if (!kn_friend_can_attack_target(o)) return 0;
            f32 f = o->fbf0;
            if (!kn__Friend__isInActionRange(o, &o->vbb0, a->t, f)) return 0;
            if (!(a->t->flags & 0x10)) {
                QWf44 v(o->v550);
                v.y = 0.0f;
                if (Dotf44(v, o->vbd0) < v.y) return 0;
            }
        }
    } else if (a->flags & 2) return 0;
    return 1;
}
}  // namespace n0010f448

// 0010f600 (was src/anon/batch_w34.cpp)
namespace n0010f600 {
s32 kn_friend_can_attack_target(void*) asm("kn_friend_can_attack_target");
/*TARGET 0010f600*/
// Selects the current id; falls back to a saved slot when the id is unknown.
// 00103500: moved to src/common/unit_001031b0.cpp

s32 kn_friend_can_attack_now(u8* p) asm("kn_friend_can_attack_now");
// Selects the current id; falls back to a saved slot when the id is unknown.
// 00103500: moved to src/common/unit_001031b0.cpp

s32 kn_friend_can_attack_now(u8* p) {
    FrKind* q = ((FrObj*)p)->ctl_fr;
    if (q == 0) return 0;
    if (q->kind != 0) return 0;
    if (!(((FrObj*)p)->flags_160 & 4)) return 0;
    return kn_friend_can_attack_target(p) != 0;
}
}  // namespace n0010f600

// 0010f648 (was src/anon/tiny.cpp)
namespace n0010f648 {
void kn__vrand(void*) asm("_Z9kn__vrandPv");
/*TARGET 0010f648*/
void func_0010f648(BD_VALUE* bd) asm("_Z13func_0010f648P8BD_VALUE");
void func_0010f648(BD_VALUE* bd) { kn__vrand(bd); }
}  // namespace n0010f648

// 0010f660 (was src/anon/batch_w215.cpp)
namespace n0010f660 {
extern u32 kn__vrand(u32) asm("kn__vrand");
/*TARGET 0010f660*/
// int_to_float_scaled

float kn__Friend__getFRand() asm("kn__Friend__getFRand");
// int_to_float_scaled

float kn__Friend__getFRand() { return (float)kn__vrand(20001) * 0.00005f; }
}  // namespace n0010f660

// 0010f6b8 (was src/anon/batch_w11.cpp)
namespace n0010f6b8 {
/*TARGET 0010f6b8*/
// Is base*scale over the limit?
s32 kn__Friend__checkHpRatio(FrObj* p, f32 scale) asm("kn__Friend__checkHpRatio");
// Is base*scale over the limit?
s32 kn__Friend__checkHpRatio(FrObj* p, f32 scale) {  // count_reached_threshold
    YsSheet* l = p->sheet;
    if (l != 0) {
        s32 n = (s32)((f32)l->max_hp * scale);
        if (l->hp < n) return 1;
    }
    return 0;
}
}  // namespace n0010f6b8

// 0010f6f8 (was src/anon/batch_w64.cpp)
namespace n0010f6f8 {
/*TARGET 0010f6f8*/
// Returns the index of the first of 19 table entries the check rejects (0 if none).
// 00105f00: moved to src/common/world.cpp

// ---------------------------------------------------------------------------
s32 kn__Friend__checkMpRatio(u8* p, f32 f) asm("kn__Friend__checkMpRatio");
// Returns the index of the first of 19 table entries the check rejects (0 if none).
// 00105f00: moved to src/common/world.cpp

// ---------------------------------------------------------------------------
s32 kn__Friend__checkMpRatio(u8* p, f32 f) {  // count_reached_threshold_b
    FrObj* o = (FrObj*)p;
    if (o->flags_7f8 & 4) return 0;
    YsSheet* q = o->sheet;
    if (q) {
        s32 lim = (s32)((f32)q->max_mp * f);
        if (q->mp < lim) return 1;
    }
    return 0;
}
}  // namespace n0010f6f8

// 0010f748 (was src/anon/batch_w43.cpp)
namespace n0010f748 {
u8* func_0016a070(void) asm("func_0016a070");
s32 YS__ITEM__GetNum(u32, u8*) asm("YS__ITEM__GetNum");
// Returns whether an ally can use an item now (right mode and state).
/*TARGET 0010f748*/
s32 kn__Friend__canItemAction(u8* p, u32 b) asm("kn__Friend__canItemAction");
s32 kn__Friend__canItemAction(u8* p, u32 b) {
    FrKind* q = ((FrObj*)p)->ctl_fr;
    if (!q) return 0;
    s32 t = q->kind;
    if (t != 0 && t != 31) return 0;
    if (!(((FrObj*)p)->flags_160 & 4)) return 0;
    return YS__ITEM__GetNum(b, func_0016a070()) > 0;
}
}  // namespace n0010f748

// 0010f7b0 (was src/anon/batch_w76.cpp)
namespace n0010f7b0 {
s32 func_00114620(u32) asm("func_00114620");
u32 func_0016a070(u32) asm("func_0016a070");
s32 YS__ITEM__GetNum(s32, u32) asm("YS__ITEM__GetNum");
u8* func_001058e8(void) asm("func_001058e8");
u8* YS__SAVERAM_BATTLE__get_partram(u8*, u32) asm("YS__SAVERAM_BATTLE__get_partram");
struct Entry { u16 id : 15; u16 on : 1; };
u32 kn__Friend__equipedAbility(u32, u32, s32, u32) asm("_Z26kn__Friend__equipedAbilityjjjj");
// Returns 1 if ability `id` (or the ally's default when negative) is owned and turned on
// in the party member's saved ability list, otherwise 0.
/*TARGET 0010f7b0*/
u32 kn__Friend__equipedAbility(u32 a, u32 b, s32 id, u32 d) asm("_Z26kn__Friend__equipedAbilityjjjj");
u32 kn__Friend__equipedAbility(u32 a, u32 b, s32 id, u32 d)
{
    if (id < 0) id = func_00114620(b);
    if (id == 0) return 0;
    if (YS__ITEM__GetNum(id, func_0016a070(a)) <= 0) return 0;
    u8* base = func_001058e8() + 9456;
    u8* r = YS__SAVERAM_BATTLE__get_partram(base, func_0016a070(a));
    u16 key = id;
    Entry* p = (Entry*)(r + 84);
    for (s32 i = 0; i < 80; i++) {
        Entry e = *p++;
        u32 on = e.on;
        if (e.id == key && on) return 1;
    }
    return 0;
}
}  // namespace n0010f7b0

// 0010f880 (was src/anon/tiny_auto80_queue.cpp)
namespace n0010f880 {
f32 kn__vrandf_range(u32,u32,u32,u32,u32,u32,u32,u32) asm("_Z16kn__vrandf_rangejjjjjjjj");
// Sets the party member's action timer to a random time in a range.
/*TARGET 0010f880*/
void kn__Friend__setActionTimer(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z26kn__Friend__setActionTimerjjjjjjjj");
void kn__Friend__setActionTimer(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    FrObj* frObj = (FrObj*)a0;
    f32 action_timer = kn__vrandf_range(a0, a1, a2, a3, a4, a5, a6, a7);
    frObj->action_timer = action_timer;
}
}  // namespace n0010f880

// 0010f8a8 (was src/anon/tiny_more.cpp)
namespace n0010f8a8 {
/*TARGET 0010f8a8*/
// 00102f70: moved to src/common/title.cpp

// 001070a8: moved to src/naka/libkn/camera.cpp

f32 kn__Friend__getActionTimer(u32 a0,u32 a1,u32 a2,u32 a3) asm("_Z26kn__Friend__getActionTimerjjjj");
// 00102f70: moved to src/common/title.cpp

// 001070a8: moved to src/naka/libkn/camera.cpp

f32 kn__Friend__getActionTimer(u32 frObj,u32 a1,u32 a2,u32 a3) { (void)a1; (void)a2; (void)a3; return ((FrObj*)frObj)->action_timer; }
}  // namespace n0010f8a8

// 0010f8b0 (was gap, never written) / 0010f8b8
namespace n0010f8b0 {
void func_0010f8b0(u8* p, u32 v) asm("func_0010f8b0");
void func_0010f8b0(u8* p, u32 v) { ((FrObj*)p)->field_cf0 = v; }
u32 func_0010f8b8(u8* p) asm("func_0010f8b8");
u32 func_0010f8b8(u8* p) { return ((FrObj*)p)->field_cf0; }
}

// 0010f8c0 (was src/anon/tiny_leaf.cpp)
namespace n0010f8c0 {
/*TARGET 0010f8c0*/
// 00105710: moved to src/anon/unit_001056e8.cpp

u32 kn__Friend__isContinueAction(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z28kn__Friend__isContinueActionjjjj");
// 00105710: moved to src/anon/unit_001056e8.cpp

u32 kn__Friend__isContinueAction(u32 a0, u32 a1, u32 a2, u32 a3) {  // test_field2940_bit2
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = ((FrObj*)r4)->flags;
    r2 = (u32)((s32)r2 >> 2);
    r2 = (u32)(r2 & 0x0001u);
    return r2;
}
}  // namespace n0010f8c0

// 0010f8d0 (was src/anon/tiny.cpp)
namespace n0010f8d0 {
/*TARGET 0010f8d0*/
u32 is_field912_set(u32 frObj, u32 a1, u32 a2, u32 a3) asm("_Z15is_field912_setjjjj");
u32 is_field912_set(u32 frObj, u32 a1, u32 a2, u32 a3) {  // is_field912_set
    (void)a1;
    (void)a2;
    (void)a3;
    return (((FrObj*)frObj)->field_390 != 0);
}
}  // namespace n0010f8d0

// 0010f8e0 (was src/anon/tiny_leaf.cpp)
namespace n0010f8e0 {
/*TARGET 0010f8e0*/
u32 get_bit3_of_field2940(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21get_bit3_of_field2940jjjj");
u32 get_bit3_of_field2940(u32 a0, u32 a1, u32 a2, u32 a3) {  // get_bit3_of_field2940
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = ((FrObj*)r4)->flags;
    r2 = (u32)((s32)r2 >> 3);
    r2 = (u32)(r2 & 0x0001u);
    return r2;
}
}  // namespace n0010f8e0

// 0010f8f0 (was src/anon/tiny.cpp)
namespace n0010f8f0 {
/*TARGET 0010f8f0*/
// 00109330: moved to src/anon/unit_001085a8.cpp

void kn__Friend__disableSystemWishDir(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z32kn__Friend__disableSystemWishDirjjjj");
// 00109330: moved to src/anon/unit_001085a8.cpp

void kn__Friend__disableSystemWishDir(u32 frObj, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    u32 v = ((FrObj*)frObj)->flags;
    v &= (u32)((s32)-1025);
    ((FrObj*)frObj)->flags = v;
}
}  // namespace n0010f8f0

// 0010f908 (was src/anon/batch_w1666.cpp)
namespace n0010f908 {
/*TARGET 0010f908*/
// 00292540: moved to src/anon/unit_00290f78.cpp
void kn__Friend__enableSystemWishDir(u8* p) asm("kn__Friend__enableSystemWishDir");
// 00292540: moved to src/anon/unit_00290f78.cpp
void kn__Friend__enableSystemWishDir(u8* p) { ((FrObj*)p)->flags |= 0x400; }
}  // namespace n0010f908

// 0010f918 (was src/anon/batch_w55.cpp)
namespace n0010f918 {
void func_0016bd60(u32, s32) asm("func_0016bd60");
void kn__Friend__disableInertia(u32, u32, u32, u32) asm("_Z26kn__Friend__disableInertiajjjj");
/*TARGET 0010f918*/
// Clears bit 14 of the flags word unless the target kind is 32.
void kn__Friend__disableInertia(u32 a, u32, u32, u32) asm("_Z26kn__Friend__disableInertiajjjj");
// Clears bit 14 of the flags word unless the target kind is 32.
void kn__Friend__disableInertia(u32 a, u32, u32, u32) {
    FrObj* p = (FrObj*)((u8*)a);
    if (p->ctl_fr->kind == 32) {
        func_0016bd60(a, 31);
        return;
    }
    p->flags &= ~0x4000;
}
}  // namespace n0010f918

// 0010f960 (was src/anon/batch_w19.cpp)
namespace n0010f960 {
void func_0016bd60(void*, s32) asm("func_0016bd60");
/*TARGET 0010f960*/
// 001045b8: moved to src/common/gumimenu.cpp

void kn__Friend__enableInertia(u8* p) asm("kn__Friend__enableInertia");
// 001045b8: moved to src/common/gumimenu.cpp

void kn__Friend__enableInertia(u8* p) {
    if (((FrObj*)p)->ctl_fr->kind == 31) {
        func_0016bd60(p, 32);
        return;
    }
    ((FrObj*)p)->flags |= 0x4000;
}
}  // namespace n0010f960

// 0010f9a0 (was gap, never written) / 0010f9c0
namespace n0010f9a0 {
u32 func_0010f9a0(u8* p) asm("func_0010f9a0");
u32 func_0010f9a0(u8* p) { u32* q = ((FrObj*)p)->action; if (!q) return 0; u32 t = *q & 2; return t != 0; }
u32 func_0010f9c0(u8* p) asm("func_0010f9c0");
u32 func_0010f9c0(u8* p) { u32* q = ((FrObj*)p)->action; if (!q) return 0; u32 t = *q & 1; return t != 0; }
}

// 0010f9e0 (was src/anon/tiny_more.cpp)
namespace n0010f9e0 {
/*TARGET 0010f9e0*/
u32 kn__Friend__isSameAction(u32 frObj,u32 a1,u32 a2,u32 a3) asm("_Z24kn__Friend__isSameActionjjjj");
u32 kn__Friend__isSameAction(u32 frObj,u32 a1,u32 a2,u32 a3) { (void)a2; (void)a3; u32 v = (u32)((FrObj*)frObj)->action; v ^= a1; return (v < (u32)1); }
}  // namespace n0010f9e0

// 0010f9f0 (was src/anon/batch_w22.cpp)
namespace n0010f9f0 {
/*TARGET 0010f9f0*/
// --- 0010f9f0
void kn__Friend__setMovement(u8* p, u8* src, u8 flag) asm("kn__Friend__setMovement");
// --- 0010f9f0
void kn__Friend__setMovement(u8* p, u8* src, u8 flag) {  // obj_set_vec_flag
    u8* dst = (u8*)((FrObj*)p)->movement;
    if (dst != src) {
        asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(dst), "r"(src) : "$8", "memory");
    }
    if (flag) ((FrObj*)p)->flags |= 0x80;
    else ((FrObj*)p)->flags &= ~0x80;
}
}  // namespace n0010f9f0

// 0010fa28 (was src/anon/tiny.cpp)
namespace n0010fa28 {
// Returns the ally's movement data.
/*TARGET 0010fa28*/
u32 kn__Friend__getMovement(u32 frObj, u32 a1, u32 a2, u32 a3) asm("_Z23kn__Friend__getMovementjjjj");
u32 kn__Friend__getMovement(u32 frObj, u32 a1, u32 a2, u32 a3) {  // ptr_add3072
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)((FrObj*)frObj)->movement;
}
}  // namespace n0010fa28

// 0010fa38 (was gap, never written)
namespace n0010fa38 {
struct Q { u32 v[4]; Q& operator=(const Q& o) { if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); return *this; } } __attribute__((aligned(16)));
void func_0010fa38(u8* p, const Q* v) asm("func_0010fa38");
void func_0010fa38(u8* p, const Q* v) { *(Q*)((FrObj*)p)->inertia = *v; }
}

// 0010fa58 (was src/anon/tiny.cpp)
namespace n0010fa58 {
/*TARGET 0010fa58*/
u32 kn__Friend__getInertia(u32 frObj, u32 a1, u32 a2, u32 a3) asm("_Z22kn__Friend__getInertiajjjj");
u32 kn__Friend__getInertia(u32 frObj, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)((FrObj*)frObj)->inertia;
}
}  // namespace n0010fa58

// 0010fa68 (was src/anon/auto80_199_queue.cpp)
namespace n0010fa68 {
// Updates an ally's emergency target (the enemy it should deal with first), probably
// from the danger counts in its sheet.
/*TARGET 0010fa68*/
void kn__Friend__updateEmergencyTarget(u8* frObjArg) asm("_Z33kn__Friend__updateEmergencyTargetPh");
void kn__Friend__updateEmergencyTarget(u8* frObjArg) {
    u8* frObj = frObjArg;
    u32 s1;

    u32 g = kn_friend_party_chara;
    if (g != 0) {
        if (count_div4_compare((u32)((FrObj*)g)->sheet) != 0) {  // count_div4_compare
            g = kn_friend_party_chara;
            ((FrObj*)frObj)->emergency_target = g;
            return;
        }
    }

    if (check_2924_lt14(frObj) != 0) {  // check_2924_lt14
        ((FrObj*)frObj)->emergency_target = 0;
        return;
    }

    if (count_div4_compare((u32)((FrObj*)frObj)->sheet) != 0) {  // count_div4_compare
        ((FrObj*)frObj)->emergency_target = (u32)frObj;
        return;
    }

    s1 = func_00111e20(frObj);
    if (s1 == 0) {
        goto set_zero;
    }
    if (count_div4_compare((u32)((FrObj*)s1)->sheet) == 0) {  // count_div4_compare
        goto set_zero;
    }
    ((FrObj*)frObj)->emergency_target = s1;
    return;

set_zero:
    ((FrObj*)frObj)->emergency_target = 0;
}
}  // namespace n0010fa68

// 0010fb08 (was src/anon/batch_w1664.cpp)
namespace n0010fb08 {
/*TARGET 0010fb08*/
u32 kn__Friend__getEmergencyTarget(u8* p) asm("kn__Friend__getEmergencyTarget");
u32 kn__Friend__getEmergencyTarget(u8* p) { return ((FrObj*)p)->emergency_target; }
}  // namespace n0010fb08

