/*
 * System overview: script "trap" functions for party friend and object AI.
 * What it does in the game: small native functions that the ally and object AI scripts call
 * ("traps"): friend action parameters, warp points, following enemies, leaving, ability checks,
 * and world-specific allies (Stitch's shots and effects, Genie's form change, Chicken Little).
 * Main entries: kn::trap_* functions taking a BD_VALUE argument (trap_friend_*, trap_obj_*,
 * trap_btlobj_*, trap_stitch_*, trap_genie_change_form, trap_attack_is_finish, trap_empty_func).
 * Globals: the trap table in .data at 0x363a40 and the result vector in .bss at 0x1e2c0c0.
 * Connections: called by the kn::Friend AI script machine (naka party AI); acts on YS::OBJ,
 * YS::BTLOBJ and YS::MOTION objects (yasui) and kn::EffectObserver for effects.
 */
#include "../../common/types.h"
#include "../../yasui/libys/friend_obj.h"

// kn script traps (0x2f0700-0x2f12b0). Linked unit; the trap table is .data at 0x363a40
// and the vector the vector traps return is .bss at 0x1e2c0c0.

namespace kn {

struct FVector {
    f32 x, y, z, w;
    FVector() {}
    ~FVector() {}
    FVector& operator=(const FVector& o) {
        if (this != &o)
            asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));

}  // namespace kn

extern "C" {
void kn__Stitch__set_screen_position(void*, s32);
void kn__Stitch__getPosition(kn::FVector*, void*);
s32 kn__Stitch__startEffect(void*, s32, s32, s32, s32, s32, s32, s32);
void entry64_set_bit30(void*, s32);
void kn__Stitch__move_request(void*, s32);
void kn__Stitch__shotEffect(void*, s32);
void kn__Genie__changeForm(void*, s32);
s32 kn__Genie__getLimitCommand(void*);
void kn__ChickenLittle__get_shoot_target(kn::FVector*, void*);
void kn__ChickenLittle__set_shoot_target(void*, s32);
void kn__ChickenLittle__get_nearest_target(void*, s32, f32, f32);
void* kn__Friend__getEffectObserver(void*);
void kn__Friend__setCommandItem(void*, s32, s32, s32);
void kn__Friend__enableInertia(void*);
kn::FVector* kn__Friend__getMovement(void*);
kn::FVector* kn__Friend__getInertia(void*);
void kn__Friend__followPlayer(void*);
void kn__Friend__invalidateWarpPoint(void*, f32);
void kn__Friend__addWarpPoint(void*);
void kn__Friend__setTarget(void*, s32, s32);
kn::FVector* kn__Friend__getFieldBe0(void*);
void* friend_obj_list_get(s32);
void kn__Friend__startLeave(void*);
s32 kn__Friend__isStartLeave(void*);
void kn__Friend__disableFollowEnemy(void*);
void kn__Friend__enableFollowEnemy(void*);
void kn__Friend__setFlag20000(void*);
void kn__Friend__clearFlag20000(void*);
void friend_obj_set_warp_point(void*, s32, s32);
s32 kn__FriendPersonality__getActionParam(void*, s32);
void kn__EffectObserver__addEntry(void*, s32);
s32 kn__EffectObserver__getIndex(void*, s32);
void YS__OBJ__stop(void*, s32, f32);
void YS__MOTION__cont_push(void*, s32, s32, f32, f32);
s32 YS__MOTION__sync_contains(void*, void*);
s32 YS__BTLOBJ__is_reflect_motion(void*);
void Ts__TARGET_SEARCHER__set_check_hide_from_friend(void*, s32);
}

void* Friend_getPersonality(void*) asm("_ZN2kn6Friend14getPersonalityEv");
void Friend_setLastAction(void*, void*, void*) asm("_ZN2kn6Friend13setLastActionEPNS_12FriendActionEPv");
void Friend_followEnemy(void*) asm("_ZN2kn6Friend11followEnemyEv");
s32 Peterpan_receiveNotifyPlayerTarget(void*) asm("_ZN2kn8Peterpan25receiveNotifyPlayerTargetEv");
void Peterpan_acceptNotifyPlayerTarget(void*) asm("_ZN2kn8Peterpan24acceptNotifyPlayerTargetEv");
s32 Friend_isEquipedAbility(void*, s32, s32) asm("_Z26kn__Friend__equipedAbilityjjjj");
void Friend_disableInertia(void*) asm("_Z26kn__Friend__disableInertiajjjj");
void Friend_removePlayerAttacker(void*, s32) asm("_Z22friend_obj_list_removejjjj");
s32 ATTACK_is_finish(void*) asm("_ZNK2YS6ATTACK9is_finishEv");
void STDOBJ_set_special_command(void*, s32) asm("_ZN2YS6STDOBJ19set_special_commandEi");
void Friend_getTargetLastPosition(void*) asm("_Z33YS__STDOBJ__reset_special_commandjjjj");

static kn::FVector s_ret;

// The object in bd[0] (its +4 is the game object).
#define OBJ(bd) (*(u8**)((u8*)(bd)[0].p + 4))

static inline bool test(u32 v, u32 m) { return (v & m) != 0; }

// Script trap argument that refers to an object (OBJ() reads the pointer at +4).
struct KnTrapRef {
    u32 field_0;   // 0x0
    s32 obj;   // 0x4
};
YS_FRIEND_CHECK(KnTrapRef, obj, 0x4);

namespace kn {

static void trap_2f0700(BD_VALUE* bd) {}

void trap_empty_func(BD_VALUE* bd) {
    kn__Stitch__set_screen_position(Friend_getPersonality(OBJ(bd)), bd[1].i);
}

// Script call: returns Stitch's position.
static void trap_2f0740(BD_VALUE* bd) {
    FVector t;
    kn__Stitch__getPosition(&t, Friend_getPersonality(OBJ(bd)));
    s_ret = t;
    bd[0].p = &s_ret;
}

}  // namespace kn

extern "C" {

void kn__trap_personality_vslot10(BD_VALUE* bd) {
    void* p = Friend_getPersonality(OBJ(bd));
    (*(void (**)(void*))(*(u8**)p + 40))(p);
}

void kn__trap_personality_vslot11(BD_VALUE* bd) {
    void* p = Friend_getPersonality(OBJ(bd));
    (*(void (**)(void*))(*(u8**)p + 44))(p);
}

// Script call: returns the point Chicken Little aims his shot at.
void kn__trap_chickenlittle_get_shoot_target(BD_VALUE* bd) {
    kn::FVector t;
    kn__ChickenLittle__get_shoot_target(&t, Friend_getPersonality(OBJ(bd)));
    s_ret = t;
    bd[0].p = &s_ret;
}

}

namespace kn {

void trap_obj_set_special_command(BD_VALUE* bd) {
    STDOBJ_set_special_command(OBJ(bd), bd[1].i);
}

void trap_friend_get_target_last_position(BD_VALUE* bd) {
    Friend_getTargetLastPosition(OBJ(bd));
}

static void trap_2f0890(BD_VALUE* bd) {
    s_ret = *kn__Friend__getFieldBe0(OBJ(bd));
    bd[0].p = &s_ret;
}

void trap_genie_change_form(BD_VALUE* bd) {
    kn__Genie__changeForm(Friend_getPersonality(OBJ(bd)), bd[1].i);
}

static void trap_2f0910(BD_VALUE* bd) {
    bd[0].i = kn__Genie__getLimitCommand(Friend_getPersonality(OBJ(bd)));
}

}  // namespace kn

extern "C" void kn__trap_obj_set_stop_timer(BD_VALUE* bd) {
    u8* o = OBJ(bd);
    YS__OBJ__stop(o, bd[1].i, bd[2].f);
}

namespace kn {

// Script call: starts one of Stitch's effects.
void trap_stitch_effect_start(BD_VALUE* bd) {
    void* p = Friend_getPersonality(OBJ(bd));
    bd[0].i = kn__Stitch__startEffect(p, bd[1].i, bd[2].p ? ((KnTrapRef*)bd[2].p)->obj : 0, bd[3].i, bd[4].i,
                            bd[5].i != 0, bd[6].i, bd[7].i);
}

void trap_stitch_shot_effect(BD_VALUE* bd) {
    kn__Stitch__shotEffect(Friend_getPersonality(OBJ(bd)), bd[1].i);
}

static void trap_2f0a10(BD_VALUE* bd) {
    u8* o = OBJ(bd);
    kn__Friend__setTarget(o, bd[1].i, bd[2].i);
}

}  // namespace kn

extern "C" void kn__trap_sysobj_motion_cont_push(BD_VALUE* bd) {
    YS__MOTION__cont_push((u8*)bd[0].p + 320, bd[1].i, 0, bd[2].f, 0.0f);
}

namespace kn {

void trap_stitch_effect_kill(BD_VALUE* bd) {
    entry64_set_bit30(Friend_getPersonality(OBJ(bd)), bd[1].i);
}

static void trap_2f0aa0(BD_VALUE* bd) {
    bd[0].i = test(YS_FRIEND(bd[0].p)->flags_588, 0x800);
}

static void trap_2f0ab8(BD_VALUE* bd) {
    bd[0].i = test(YS_FRIEND(bd[0].p)->flags_588, 0x400);
}

static void trap_2f0ad0(BD_VALUE* bd) {
    bd[0].i = test(YS_FRIEND(bd[0].p)->flags_10c, 0x10000);
}

}  // namespace kn

extern "C" {

// Script call: makes the party member follow Sora and stores its movement and inertia.
void kn__trap_friend_follow_player(BD_VALUE* bd) {
    u8* o = OBJ(bd);
    kn__Friend__followPlayer(o);
    *(kn::FVector*)(o + 16) = *kn__Friend__getMovement(o);
    *(kn::FVector*)(o + 32) = *kn__Friend__getInertia(o);
}

// Script call: makes the party member follow its enemy and stores its movement and inertia.
void kn__trap_friend_follow_enemy(BD_VALUE* bd) {
    u8* o = OBJ(bd);
    Friend_followEnemy(o);
    *(kn::FVector*)(o + 16) = *kn__Friend__getMovement(o);
    *(kn::FVector*)(o + 32) = *kn__Friend__getInertia(o);
}

}

namespace kn {

// Script call: returns whether the party member's control flag 0x40 is set.
static void trap_2f0bd0(BD_VALUE* bd) {
    YsFriendSub* t = YS_FRIEND(bd[0].p)->ctl_friend;
    s32 result = 0;
    if (t) result = test(t->flags_8, 0x40);
    bd[0].i = result;
}

static void trap_2f0bf8(BD_VALUE* bd) {
    bd[0].i = YS_FRIEND(OBJ(bd))->field_ae4 == ((KnTrapRef*)bd[1].p)->obj;
}

void tarp_friend_is_equiped_ability(BD_VALUE* bd) {
    bd[0].i = Friend_isEquipedAbility(OBJ(bd), bd[1].i, -1);
}

void trap_peterpan_receive_notify_player_target(BD_VALUE* bd) {
    bd[0].i = Peterpan_receiveNotifyPlayerTarget(Friend_getPersonality(OBJ(bd)));
}

// Script call: lets Peter Pan accept Sora's target when he is told about it.
void trap_peterpan_accept_notify_player_target(BD_VALUE* bd) {
    void* p = Friend_getPersonality(OBJ(bd));
    if (Peterpan_receiveNotifyPlayerTarget(p))
        Peterpan_acceptNotifyPlayerTarget(p);
}

void trap_friend_disable_inertia(BD_VALUE* bd) {
    Friend_disableInertia(OBJ(bd));
}

static void trap_2f0d00(BD_VALUE* bd) {
    kn__Friend__enableInertia(OBJ(bd));
}

static void trap_2f0d20(BD_VALUE* bd) {
    kn__Friend__setCommandItem(OBJ(bd), bd[1].i, ((KnTrapRef*)bd[2].p)->obj, bd[3].i);
}

// Script call: returns whether the ally's controller is active and the ally has flag 0x20000 set.
static void trap_2f0d50(BD_VALUE* bd) {
    u8* o = (u8*)bd[0].p;
    YsFriendSub* t = YS_FRIEND(o)->ctl_friend;
    s32 result = 0;
    if (t && (t->flags_8 & 0x40))
        result = test(YS_FRIEND(o)->flags_10c, 0x20000);
    bd[0].i = result;
}

static void trap_2f0d88(BD_VALUE* bd) {
    bd[0].i = test(YS_FRIEND(bd[0].p)->flags_588, 0x400000);
}

void trap_friend_get_player_attacker(BD_VALUE* bd) {
    kn__Stitch__move_request(Friend_getPersonality(OBJ(bd)), bd[1].i);
}

// Script call: returns the last ally in the list and, if asked, removes it as a player attacker.
static void trap_2f0de0(BD_VALUE* bd) {
    s32 add = bd[0].p != 0;
    void* p = friend_obj_list_get(-1);
    bd[0].p = p;
    if (add)
        Friend_removePlayerAttacker(p, 1);
}

void trap_friend_remove_player_attacker(BD_VALUE* bd) {
    Friend_removePlayerAttacker(bd[0].p, bd[1].i != 0);
}

void trap_friend_get_action_param(BD_VALUE* bd) {
    bd[0].i = kn__FriendPersonality__getActionParam(Friend_getPersonality(OBJ(bd)), bd[1].i);
}

// Script call: returns whether the ally is in any of three states (flags 4, 8 or 0x10).
static void trap_2f0ea0(BD_VALUE* bd) {
    u32 f = YS_FRIEND(OBJ(bd))->flags_160;
    s32 result = 0;
    if (test(f, 4) || test(f, 8) || test(f, 0x10))
        result = 1;
    bd[0].i = result;
}

static void trap_2f0ee0(BD_VALUE* bd) {
    bd[0].i = test(YS_FRIEND(OBJ(bd))->flags_160, 0x40000000);
}

void trap_attack_is_finish(BD_VALUE* bd) {
    bd[0].i = ATTACK_is_finish(bd[0].p);
}

void trap_friend_action_clear(BD_VALUE* bd) {
    Friend_setLastAction(OBJ(bd), 0, 0);
}

static void trap_2f0f58(BD_VALUE* bd) {
    bd[0].i = YS__MOTION__sync_contains(OBJ(bd) + 320, OBJ(bd + 1) + 320);
}

void trap_friend_is_start_leave(BD_VALUE* bd) {
    kn__Friend__startLeave(OBJ(bd));
}

static void trap_2f0fb8(BD_VALUE* bd) {
    bd[0].i = kn__Friend__isStartLeave(OBJ(bd));
}

static void trap_2f0fe8(BD_VALUE* bd) {
    s32 value = bd[1].i;
    YS_FRIEND(OBJ(bd))->field_af4 = value;
}

static void trap_2f1000(BD_VALUE* bd) {
    YsFriendSub* t = YS_FRIEND(OBJ(bd))->ctl_friend;
    bd[0].i = test(t->flags_8, 0x10);
}

static void trap_2f1020(BD_VALUE* bd) {
    bd[0].f = YS_FRIEND(bd[0].p)->field_1b4;
}

void trap_friend_disable_follow_enemy(BD_VALUE* bd) {
    kn__Friend__disableFollowEnemy(OBJ(bd));
}

static void trap_2f1050(BD_VALUE* bd) {
    kn__Friend__enableFollowEnemy(OBJ(bd));
}

static void trap_2f1070(BD_VALUE* bd) {
    kn__Friend__setFlag20000(OBJ(bd));
}

static void trap_2f1090(BD_VALUE* bd) {
    kn__Friend__clearFlag20000(OBJ(bd));
}

static void trap_2f10b0(BD_VALUE* bd) {
    bd[0].i = YS_FRIEND(bd[0].p)->field_180;
}

}  // namespace kn

extern "C" void kn__trap_chickenlittle_get_nearest_target(BD_VALUE* bd) {
    void* p = Friend_getPersonality(OBJ(bd));
    s32 i = bd[1].i;
    kn__ChickenLittle__get_nearest_target(p, i, bd[2].f, bd[3].f);
}

namespace kn {

static void trap_2f1100(BD_VALUE* bd) {
    bd[0].i = YS__BTLOBJ__is_reflect_motion(OBJ(bd));
}

void trap_btlobj_is_reflect_motion(BD_VALUE* bd) {
    kn__EffectObserver__addEntry(kn__Friend__getEffectObserver(OBJ(bd)), bd[1].i);
}

static void trap_2f1168(BD_VALUE* bd) {
    bd[0].i = kn__EffectObserver__getIndex(kn__Friend__getEffectObserver(OBJ(bd)), bd[1].i) >= 0;
}

void trap_target_searcher_set_check_hide_from_friend(BD_VALUE* bd) {
    Ts__TARGET_SEARCHER__set_check_hide_from_friend(bd[0].p, bd[1].i != 0);
}

void trap_friend_invalidate_warp_point(BD_VALUE* bd) {
    kn__Friend__invalidateWarpPoint(bd[0].p, bd[1].f);
}

static void trap_2f11f0(BD_VALUE* bd) {
    kn__Friend__addWarpPoint(bd[0].p);
}

void trap_friend_add_warp_point(BD_VALUE* bd) {
    u8* o = OBJ(bd);
    friend_obj_set_warp_point(o, bd[1].i, bd[2].i);
}

void trap_chickenlittle_set_shoot_target(BD_VALUE* bd) {
    kn__ChickenLittle__set_shoot_target(Friend_getPersonality(OBJ(bd)), bd[1].i);
}

struct TRAP { void (*fn)(BD_VALUE*); u32 flags; };

}  // namespace kn

extern "C" {
kn::TRAP kn_trap_table[60] = {
    { kn::trap_2f0700, 0 },
    { kn::trap_empty_func, 2 },
    { kn::trap_2f0740, 0x40000001 },
    { kn__trap_personality_vslot10, 1 },
    { kn__trap_personality_vslot11, 1 },
    { kn__trap_chickenlittle_get_shoot_target, 0x40000001 },
    { kn::trap_obj_set_special_command, 2 },
    { kn::trap_friend_get_target_last_position, 1 },
    { kn::trap_2f0890, 0x40000001 },
    { kn::trap_genie_change_form, 2 },
    { kn::trap_2f0910, 0x40000001 },
    { kn__trap_obj_set_stop_timer, 3 },
    { kn::trap_stitch_effect_start, 0x40000008 },
    { kn::trap_stitch_shot_effect, 2 },
    { kn::trap_2f0a10, 3 },
    { kn__trap_sysobj_motion_cont_push, 3 },
    { kn::trap_stitch_effect_kill, 2 },
    { kn::trap_2f0aa0, 0x40000001 },
    { kn::trap_2f0ab8, 0x40000001 },
    { kn::trap_2f0ad0, 0x40000001 },
    { kn__trap_friend_follow_player, 1 },
    { kn__trap_friend_follow_enemy, 1 },
    { kn::trap_2f0bd0, 0x40000001 },
    { kn::trap_2f0bf8, 0x40000002 },
    { kn::tarp_friend_is_equiped_ability, 0x40000002 },
    { kn::trap_peterpan_receive_notify_player_target, 0x40000001 },
    { kn::trap_peterpan_accept_notify_player_target, 1 },
    { kn::trap_friend_disable_inertia, 1 },
    { kn::trap_2f0d00, 1 },
    { kn::trap_2f0d20, 4 },
    { kn::trap_2f0d50, 0x40000001 },
    { kn::trap_2f0d88, 0x40000001 },
    { kn::trap_friend_get_player_attacker, 2 },
    { kn::trap_2f0de0, 0x40000001 },
    { kn::trap_friend_remove_player_attacker, 2 },
    { kn::trap_friend_get_action_param, 0x40000002 },
    { kn::trap_2f0ea0, 0x40000001 },
    { kn::trap_2f0ee0, 0x40000001 },
    { kn::trap_attack_is_finish, 0x40000001 },
    { kn::trap_friend_action_clear, 1 },
    { kn::trap_2f0f58, 0x40000002 },
    { kn::trap_friend_is_start_leave, 1 },
    { kn::trap_2f0fb8, 0x40000001 },
    { kn::trap_2f0fe8, 2 },
    { kn::trap_2f1000, 0x40000001 },
    { kn::trap_2f1020, 0x40000001 },
    { kn::trap_friend_disable_follow_enemy, 1 },
    { kn::trap_2f1050, 1 },
    { kn::trap_2f1070, 1 },
    { kn::trap_2f1090, 1 },
    { kn::trap_2f10b0, 0x40000001 },
    { kn__trap_chickenlittle_get_nearest_target, 4 },
    { kn::trap_2f1100, 0x40000001 },
    { kn::trap_btlobj_is_reflect_motion, 2 },
    { kn::trap_2f1168, 0x40000002 },
    { kn::trap_target_searcher_set_check_hide_from_friend, 2 },
    { kn::trap_friend_invalidate_warp_point, 2 },
    { kn::trap_2f11f0, 1 },
    { kn::trap_friend_add_warp_point, 3 },
    { kn::trap_chickenlittle_set_shoot_target, 2 },
};
}
