/*
 * System overview: enemies, battle objects and the action (ACT) system.
 * What it does in the game: the shared code of things that fight: picking the damage reaction
 * (small, small in the air, at a spot, tornado, blow-away, large), hit-back, checking for damage
 * and reflect motions, the enemy list (last attacker, stop all, push out), and the action queue
 * and table that start, chain and replace an object's actions.
 * Main classes: YS::ENEMY (Init, Each, GetLastAttacker, StopStartAll, push_out_all, _OVR__dead);
 * YS::BTLOBJ (exec_damage, exec_damage_small/_spot/_air/_tornado, exec_damage_blow,
 * exec_damage_large, set_hitback/exec_hitback, is_damage_motion, is_reflect_motion); YS::ACT
 * (check_start, exec, start, queue_push/queue_push_front/child_push, damage, reflect, listen,
 * TABLE::add/search/remove/clear).
 * Connections: YS::DAMAGE (the damage record passed in), YS::SHEET (mpdrive), YS::OBJ and
 * YS::MOTION.
 */
#include "../common/types.h"
#include "unit_00185d10_obj.h"
#include "../harata/libdk/sprite.hpp"

// yasui/libys battle objects (0x185d10-0x188550): assembled from the matched per-function
// sources. Each source's declarations stay in their own namespace (srcN) and every external
// symbol is bound by asm label. Needs -fno-strict-aliasing; 0x188550 on is unit_00188550.cpp.

// ==== from src/anon/batch_w61.cpp
namespace src0 {
s32 YS__OBJ__is_exist(void*) asm("YS__OBJ__is_exist");
u32 _ZN2YS3OBJ12get_part_numEv(void*) asm("_ZN2YS3OBJ12get_part_numEv");
void YS__FORM_LEVEL__CheckWisdomAndFinal(u32, u8*) asm("YS__FORM_LEVEL__CheckWisdomAndFinal");
void YS__SAVERAM_BATTLE__inc_kill_count(void*, u32) asm("YS__SAVERAM_BATTLE__inc_kill_count");
void YS__ENEMYBASE___OVR__dead(void*) asm("YS__ENEMYBASE___OVR__dead");
extern u8* ys_enemy_last_attacker asm("ys_enemy_last_attacker");
extern u8 saveram_battle[] asm("saveram_battle");

}

// 185d10
namespace src0 {
// Enemy defeat: checks Drive form experience, counts the kill and runs the base defeat.
void YS__ENEMY___OVR__dead(u8* a0) asm("YS__ENEMY___OVR__dead");
void YS__ENEMY___OVR__dead(u8* a0) {
    if (YS__OBJ__is_exist((void*)YS_BTL(a0)->field_ae4)) {
        ys_enemy_last_attacker = YS_BTL(a0)->field_ae4;
        u8* s = YS_BTL(a0)->field_ae4;
        if (YS_BTL(s)->flags_588 & 0x80) YS__FORM_LEVEL__CheckWisdomAndFinal(_ZN2YS3OBJ12get_part_numEv(a0), s);
    }
    YS__SAVERAM_BATTLE__inc_kill_count(saveram_battle, _ZN2YS3OBJ12get_part_numEv(a0));
    YS__ENEMYBASE___OVR__dead(a0);
}
}

// ==== from src/anon/tiny.cpp
namespace src1 {
void YS__STDOBJ___OVR__destroy(void*) asm("YS__STDOBJ___OVR__destroy");
void btlobj_dead_stop_all(void*) asm("btlobj_dead_stop_all");
void YS__BTLOBJ___OVR__destroy(BD_VALUE* bd) asm("YS__BTLOBJ___OVR__destroy");
void YS__BTLOBJ___OVR__dead(BD_VALUE* bd) asm("YS__BTLOBJ___OVR__dead");

}

// 185d98
namespace src1 {
void YS__ENEMY__Init(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__ENEMY__Init");
extern u8 ys_enemy_last_attacker asm("ys_enemy_last_attacker");
void YS__ENEMY__Init(u32 a0, u32 a1, u32 a2, u32 a3) {
    *(u32*)((u32)&ys_enemy_last_attacker) = (u32)0;
}
}

// ==== from src/anon/batch_w16.cpp
namespace src2 {
                 

u32 YS__ENEMY__Each(u32, u32, u32, u32);
u32 YS__OBJ__Each(u32) asm("YS__OBJ__Each");

}

// 185da8
namespace src2 {
// Steps to the next object that is an enemy; null at the end.
u32 YS__ENEMY__Each(u32 a0, u32, u32, u32) asm("_Z15YS__ENEMY__Eachjjjj");
u32 YS__ENEMY__Each(u32 a0, u32, u32, u32) {
    u32 p = a0;
    while ((p = YS__OBJ__Each(p)) && !(YS_BTL(p)->flags_588 & 0x10)) {
    }
    return p;
}
}

// ==== from src/anon/batch_w17.cpp
namespace src3 {
extern void* ys_enemy_last_attacker asm("ys_enemy_last_attacker");
u32 YS__OBJ__is_exist(void*) asm("YS__OBJ__is_exist");
void* _ZN2YS3OBJ9GetPlayerEv(void) asm("_ZN2YS3OBJ9GetPlayerEv");

void* YS__ENEMY__GetLastAttacker(u32, u32, u32, u32) asm("_Z26YS__ENEMY__GetLastAttackerjjjj");void* YS__ENEMY__GetLastAttacker(u32, u32, u32, u32) asm("YS__ENEMY__GetLastAttacker");
u8* YS__OBJ__Each(void*) asm("YS__OBJ__Each");
u8* YS__BTLOBJ__Each(u8* p) asm("YS__BTLOBJ__Each");
extern u32 ys_act_damage_args[2] asm("ys_act_damage_args");
void YS__ACT__callback(void*, u32, void*, u32) asm("YS__ACT__callback");

}

// 185de0
namespace src3 {
void* YS__ENEMY__GetLastAttacker(u32, u32, u32, u32) asm("_Z26YS__ENEMY__GetLastAttackerjjjj");
void* YS__ENEMY__GetLastAttacker(u32, u32, u32, u32) {
    if (YS__OBJ__is_exist(ys_enemy_last_attacker)) return ys_enemy_last_attacker;
    return _ZN2YS3OBJ9GetPlayerEv();
}
}

// ==== from src/anon/batch_w51.cpp
namespace src4 {
u32 YS__ENEMY__Each(u32) asm("YS__ENEMY__Each");
void YS__OBJ__stop(u32, u32, f32) asm("YS__OBJ__stop");

}

// 185e20
namespace src4 {
void YS__ENEMY__StopStartAll(u32 a0) asm("YS__ENEMY__StopStartAll");
void YS__ENEMY__StopStartAll(u32 a0) {
    u32 o = 0;
    while ((o = YS__ENEMY__Each(o)) != 0) YS__OBJ__stop(o, a0, 0.0f);
}
}

// ==== from src/anon/batch_w34.cpp
namespace src5 {
void* YS__ENEMY__Each(void*) asm("YS__ENEMY__Each");
void YS__OBJCLSN__push_out(u32, u32) asm("YS__OBJCLSN__push_out");

}

// 185e78
namespace src5 {
// Pushes every enemy's collision out of the given shape.
void YS__ENEMY__push_out_all(u32 a) asm("YS__ENEMY__push_out_all");
void YS__ENEMY__push_out_all(u32 a) {
    u8* e = 0;
    while ((e = (u8*)YS__ENEMY__Each(e)) != 0) {
        u32 t = YS_BTL(e)->clsn_828;
        if (t) YS__OBJCLSN__push_out(t, a);
    }
}
}

inline void* operator new(unsigned int, void* p) { return p; }

// ==== from src/anon/batch_w1772_nsa.cpp
namespace src6 {

struct V3_w1772 { s32 a, b, c; V3_w1772() : a(0), b(0), c(0) {} };

struct F4_w1772 { f32 x, y, z, w; F4_w1772() { x = w = z = y = 0.0f; } };
void YS__STDOBJ__STDOBJ_base(u8*, u32, u32, u32) asm("YS__STDOBJ__STDOBJ_base");
void _ZN2YS6TARGETC1Ev(u8*) asm("_ZN2YS6TARGETC1Ev");
void YS__OBJ_ATTACK__OBJ_ATTACK(u8*, u8*) asm("YS__OBJ_ATTACK__OBJ_ATTACK");
extern u8 ys_btlobj_vtable asm("ys_btlobj_vtable");
void YS__BTLOBJ__ctor_base(u8* p, u32 a1, u32 a2, u32 a3) asm("YS__BTLOBJ__ctor_base");

}

// 185ed8
namespace src6 {
// Battle object base constructor: builds the standard object, sets the battle object
// vtable, sets up its target and attack slots and clears the hit-back, prize and status
// fields.
void YS__BTLOBJ__ctor_base(u8* p, u32 a1, u32 a2, u32 a3) asm("YS__BTLOBJ__ctor_base");
void YS__BTLOBJ__ctor_base(u8* p, u32 a1, u32 a2, u32 a3) {
    YS__STDOBJ__STDOBJ_base(p, a1, a2, a3);
    *(u32*)p = (u32)&ys_btlobj_vtable;
    _ZN2YS6TARGETC1Ev(YS_BTL(p)->target);
    YS__OBJ_ATTACK__OBJ_ATTACK(p + 2568, p);
    YS_BTL(p)->field_aa4 = 0;
    YS_BTL(p)->field_aa8 = -1;
    YS_BTL(p)->tornado_obj = 0;
    new (YS_BTL(p)->field_abc) V3_w1772;
    YS_BTL(p)->prize_count = 0;
    YS_BTL(p)->present_count = 0;
    new (YS_BTL(p)->hitback) F4_w1772;
    *(s32*)&YS_BTL(p)->hitmark = 0;
    YS_BTL(p)->flags_588 |= 2;
}
}

// 185f70
namespace src6 {
// Battle object constructor: builds the standard object, sets the battle object vtable,
// sets up its target and attack slots and clears the hit-back, prize and status fields.
void YS__BTLOBJ__BTLOBJ(u8* p, u32 a1, u32 a2, u32 a3) asm("YS__BTLOBJ__BTLOBJ");
void YS__BTLOBJ__BTLOBJ(u8* p, u32 a1, u32 a2, u32 a3) {
    YS__STDOBJ__STDOBJ_base(p, a1, a2, a3);
    *(u32*)p = (u32)&ys_btlobj_vtable;
    _ZN2YS6TARGETC1Ev(YS_BTL(p)->target);
    YS__OBJ_ATTACK__OBJ_ATTACK(p + 2568, p);
    YS_BTL(p)->field_aa4 = 0;
    YS_BTL(p)->field_aa8 = -1;
    YS_BTL(p)->tornado_obj = 0;
    new (YS_BTL(p)->field_abc) V3_w1772;
    YS_BTL(p)->prize_count = 0;
    YS_BTL(p)->present_count = 0;
    new (YS_BTL(p)->hitback) F4_w1772;
    *(s32*)&YS_BTL(p)->hitmark = 0;
    YS_BTL(p)->flags_588 |= 2;
}
}

// 186008
namespace src1 {
void YS__BTLOBJ___OVR__destroy(BD_VALUE* bd) asm("YS__BTLOBJ___OVR__destroy");
void YS__BTLOBJ___OVR__destroy(BD_VALUE* bd) { YS__STDOBJ___OVR__destroy(bd); }
}

// ==== from src/anon/auto80_199_queue.cpp
namespace src7 {
void YS__ACT__end(void*) asm("YS__ACT__end");
void _ZN2YS2VM3endEv(u32) asm("_ZN2YS2VM3endEv");
u32 motion_release(...) asm("motion_release");
void _ZN2YS8AREADATA7AddCostEf(f32) asm("_ZN2YS8AREADATA7AddCostEf");
u32 YS__OBJ_ATTACK__clear(...) asm("YS__OBJ_ATTACK__clear");
void _ZN3ryj6EFFECT4killEv(u32 a0) asm("_ZN3ryj6EFFECT4killEv");
void YS__OBJ___OVR_leave_req(u32 a0) asm("YS__OBJ___OVR_leave_req");
void YS__UNIT_GROUP__dead_enemy(u32 a0, u32 a1) asm("YS__UNIT_GROUP__dead_enemy");
void btlobj_dead_stop_all(u32 a0) asm("btlobj_dead_stop_all");
u32 _Z22YS__ACT__TABLE__searchjjjj(u32 a0, u32 a1) asm("_Z22YS__ACT__TABLE__searchjjjj");
void YS__ACT__queue_push(u32 a0, u32 a1) asm("YS__ACT__queue_push");
void _ZN2YS3ACT5clearEv(u32 a0) asm("_ZN2YS3ACT5clearEv");
void YS__ACT__start(u32 a0, u32 a1) asm("YS__ACT__start");
void YS__ACT__push(u32 a0, u32 a1) asm("YS__ACT__push");
void YS__OBJ___OVR_leave_req(u8* a0) asm("YS__OBJ___OVR_leave_req");
void YS__BTLOBJ___OVR_leave_req(u32 a0) asm("YS__BTLOBJ___OVR_leave_req");
void _ZN2YS6BTLOBJ8sys_deadEv(u32 a0) asm("_ZN2YS6BTLOBJ8sys_deadEv");
void YS__ACT__push(u32 a0, u32 a1) asm("YS__ACT__push");
void _ZN2YS3ACT4pushEPc(u32 a0, u32 a1) asm("_ZN2YS3ACT4pushEPc");

}

// 186020
namespace src7 {
// Battle object leave request: clears its attacks and hit mark effect, then runs the
// object leave request.
void YS__BTLOBJ___OVR_leave_req(u32 a0) asm("YS__BTLOBJ___OVR_leave_req");
void YS__BTLOBJ___OVR_leave_req(u32 a0) {
    u32 s0 = a0;
    if ((YS_BTL(s0)->flags_108 & 0x10000000) == 0) {
        YS__OBJ_ATTACK__clear((u32)YS_BTL(s0)->attack);  // array8_free_slots
        u32 hitmark = (u32)YS_BTL(s0)->hitmark;
        if (hitmark != 0) {
            _ZN3ryj6EFFECT4killEv(hitmark);
            *(u32*)&YS_BTL(s0)->hitmark = 0;
        }
    }
    YS__OBJ___OVR_leave_req(s0);
}
}

// 186078
namespace src3 {
// Steps to the next object that is a battle object; null at the end.
u8* YS__BTLOBJ__Each(u8* p) asm("YS__BTLOBJ__Each");
u8* YS__BTLOBJ__Each(u8* p) {
    do {
        p = YS__OBJ__Each(p);
    } while (p && !(YS_BTL(p)->flags_588 & 2));
    return p;
}
}

// ==== from src/anon/batch_w35.cpp
namespace src8 {
void YS__OBJ__get_dir(void*, u32) asm("YS__OBJ__get_dir");

}

// 1860b0
namespace src8 {
// Returns whether the object faces against a direction (dot product below zero).
s32 btlobj_dir_opposes(u32 a, f32* b) asm("btlobj_dir_opposes");
s32 btlobj_dir_opposes(u32 a, f32* b) {
    f32 tmp[4] __attribute__((aligned(16)));
    f32 d;
    YS__OBJ__get_dir(tmp, a);
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvmul.xyz $vf1, $vf1, $vf2\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0"
        : "=f"(d) : "r"(tmp), "r"(b) : "$8", "memory");
    return d < 0.0f;
}
}

// ==== from src/anon/batch_wcx2.cpp
namespace src9 {

}

// 186110
namespace src9 {
// Returns 1 for damage kinds 0 and 2-5, else 0 (probably which reactions face the
// attacker).
s32 damage_kind_is_0_or_2_to_5(void*, u8* p) asm("damage_kind_is_0_or_2_to_5");
s32 damage_kind_is_0_or_2_to_5(void*, u8* p) {
    switch (p[36]) {
    case 0: case 2: case 3: case 4: case 5:
        return 1;
    case 1: case 6: case 7: case 8: case 9:
        return 0;
    }
    return 0;
}
}

// ==== from src/anon/tiny_wrappers_more.cpp
namespace src10 {
u32 _Z29YS__ACT__static_init_destructjjjj(u32, u32, u32, u32) asm("_Z29YS__ACT__static_init_destructjjjj");
u32 _Z29YS__UNITSCRIPT__damage_event6jjjj(u32, u32, u32, u32) asm("_Z29YS__UNITSCRIPT__damage_event6jjjj");
u32 _Z17YS__STOP__end_alljjjj(u32, u32, u32, u32) asm("_Z17YS__STOP__end_alljjjj");
u32 _ZN2YS6BTLOBJ16_OVR_exec_damageEPNS_6DAMAGEE(u32 a0, u32 a1, u32 a2, u32 a3) asm("_ZN2YS6BTLOBJ16_OVR_exec_damageEPNS_6DAMAGEE");
u32 btlobj_dead_stop_all(u32 a0, u32 a1, u32 a2, u32 a3) asm("btlobj_dead_stop_all");

}

// 186148
namespace src10 {
u32 _ZN2YS6BTLOBJ16_OVR_exec_damageEPNS_6DAMAGEE(u32 a0, u32 a1, u32 a2, u32 a3) asm("_ZN2YS6BTLOBJ16_OVR_exec_damageEPNS_6DAMAGEE");
u32 _ZN2YS6BTLOBJ16_OVR_exec_damageEPNS_6DAMAGEE(u32 a0, u32 a1, u32 a2, u32 a3) {
    return _Z29YS__UNITSCRIPT__damage_event6jjjj(a0, a1, a2, a3);
}
}

// ==== from src/anon/batch_w1674.cpp
namespace src11 {
}
#define QCOPY186(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
namespace src11 {


struct QV186 {
    f32 x, y, z, w;
    QV186() {}
    QV186(const QV186& o) { QCOPY186(this, &o); }
    QV186& operator=(const QV186& o) { if (this != &o) QCOPY186(this, &o); return *this; }
    QV186 operator-(const QV186& b) const {
        QV186 o;
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&o), "r"(this), "r"(&b) : "memory");
        return o;
    }
    f32 normalize() {
        f32 len;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)" : "=f"(len) : "r"(this) : "$8", "memory");
        return len;
    }
} __attribute__((aligned(16)));

struct Info186 { u32 pad0; s32 kind; };

struct Obj186 { u8 pad0[0xc]; Info186* info; u8 pad10[0x508]; u8 sub518[4]; };

struct Msg186 { QV186 dir; u8 pad10[8]; u32 flags; u8 pad1c[0xa]; u8 action; u8 type; };
extern void* ys_player asm("ys_player");
QV186* YS__OBJ__get_pos(void*) asm("YS__OBJ__get_pos");
s32 YS__STOP__is_damage_reaction(void*) asm("YS__STOP__is_damage_reaction");
void YS__TRPLAYER__ExecDamageReaction(Obj186*, Msg186*) asm("YS__TRPLAYER__ExecDamageReaction");
u32 _ZN2YS6DAMAGE15GetReactionTypeEi(u8) asm("_ZN2YS6DAMAGE15GetReactionTypeEi");
s32 _ZN2YS3OBJ9is_attachEv(Obj186*) asm("_ZN2YS3OBJ9is_attachEv");
void _ZN2YS3OBJ6detachEv(Obj186*) asm("_ZN2YS3OBJ6detachEv");
f32 YS__DAMAGE__get_hitback(Msg186*) asm("YS__DAMAGE__get_hitback");
void ys_btlobj_set_hitback_mark(Obj186*, Msg186*, f32) asm("ys_btlobj_set_hitback_mark");
void YS__BTLOBJ__exec_damage_small_spot(Obj186*, Msg186*) asm("YS__BTLOBJ__exec_damage_small_spot");
void YS__BTLOBJ__exec_damage_small(Obj186*, Msg186*, f32) asm("YS__BTLOBJ__exec_damage_small");
void YS__DAMAGE__get_blow(Msg186*, f32*, f32*) asm("YS__DAMAGE__get_blow");
void YS__BTLOBJ__exec_damage_blow(Obj186*, Msg186*, s32, s32, f32, f32) asm("YS__BTLOBJ__exec_damage_blow");
void btlobj_exec_damage_tornado(Obj186*, Msg186*) asm("btlobj_exec_damage_tornado");
void YS__BTLOBJ__exec_damage_large(Obj186*, Msg186*, f32) asm("YS__BTLOBJ__exec_damage_large");
void YS__PRIZE_TT__ExecDamage(Msg186*) asm("YS__PRIZE_TT__ExecDamage");


static inline bool isType17(Obj186* o) { return o->info->kind == 0x17; }
}

// 186160
namespace src11 {
// Damage handler of a battle object: checks the reaction type of the hit, detaches it if
// needed, turns from the attack and plays the hit sound.
void YS__BTLOBJ__exec_damage(Obj186* obj, Msg186* msg) asm("YS__BTLOBJ__exec_damage");
void YS__BTLOBJ__exec_damage(Obj186* obj, Msg186* msg) {
    u32 fl = msg->flags & 1;
    if ((u8)fl) return;
    if (!YS__STOP__is_damage_reaction(obj->sub518)) return;
    if (isType17(obj)) {
        YS__TRPLAYER__ExecDamageReaction(obj, msg);
        return;
    }
    if ((u32)(msg->type - 15) < 4) {
        msg->dir = *YS__OBJ__get_pos(ys_player) - *YS__OBJ__get_pos(obj);
        msg->dir.y = 0;
        msg->dir.normalize();
    }
    u32 mode = _ZN2YS6DAMAGE15GetReactionTypeEi(msg->action);
    if (_ZN2YS3OBJ9is_attachEv(obj) && mode != 0 && mode != 2) _ZN2YS3OBJ6detachEv(obj);
    switch (mode) {
    case 1:
        ys_btlobj_set_hitback_mark(obj, msg, YS__DAMAGE__get_hitback(msg));
        break;
    case 2:
        YS__BTLOBJ__exec_damage_small_spot(obj, msg);
        break;
    case 3:
        YS__BTLOBJ__exec_damage_small(obj, msg, YS__DAMAGE__get_hitback(msg));
        break;
    case 4: {
        f32 a, b;
        YS__DAMAGE__get_blow(msg, &a, &b);
        YS__BTLOBJ__exec_damage_blow(obj, msg, 16, 18, a, b);
        break;
    }
    case 5:
        btlobj_exec_damage_tornado(obj, msg);
        break;
    case 14:
        YS__BTLOBJ__exec_damage_large(obj, msg, YS__DAMAGE__get_hitback(msg));
        break;
    }
    YS__PRIZE_TT__ExecDamage(msg);
    msg->flags |= 1;
}
}

// ==== from src/anon/tiny_jal_wrappers_flex.cpp
namespace src12 {
u32 YS__BTLOBJ__set_hitback(u32, u32, u32, u32) asm("YS__BTLOBJ__set_hitback");

}

// A small table that sits here in .rodata; the code uses it as D_0036c970 (extern elsewhere).
extern const u16 ro_0036c970[2] asm("D_0036c970") __attribute__((aligned(8))) = { 14, 15 };

// 186378
namespace src12 {
// Battle object: sets the hit back and marks it in the hit data.
u32 ys_btlobj_set_hitback_mark(u32 a0, u32 a1, u32 a2, u32 a3) asm("ys_btlobj_set_hitback_mark");
u32 ys_btlobj_set_hitback_mark(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r16 = r5;
    r2 = YS__BTLOBJ__set_hitback(r4, r5, r6, r7);
    r15 = *(u32*)((u32)r16 + (s32)(24));
    r15 = (u32)(r15 | 0x0001u);
    *(u32*)((u32)r16 + (s32)(24)) = r15;
    return r2;
}
}

// ==== from src/anon/batch_w87.cpp
namespace src13 {
void btlobj_exec_damage_small_air_hitback(void*, s32, f32) asm("btlobj_exec_damage_small_air_hitback");
void YS__BTLOBJ__exec_damage_small_tornado(void*, s32, f32) asm("YS__BTLOBJ__exec_damage_small_tornado");
s32 YS__OBJ__is_jump(void*) asm("YS__OBJ__is_jump");
void YS__ACTION_FLYBLOW__Break(void*) asm("YS__ACTION_FLYBLOW__Break");
void btlobj_exec_damage_small_spot_hitback(void*, s32, f32) asm("btlobj_exec_damage_small_spot_hitback");

static inline bool flags_2_and_40(u32 fl) {
    bool b = false;
    if (fl & 2) { u32 m = fl & 0x40; b = m != 0; }
    return b;
}
}

// 1863a8
namespace src13 {
// Small damage reaction: chooses an air hitback, a tornado (when jumping) or a ground
// hitback, breaking any fly-blow action first.
void YS__BTLOBJ__exec_damage_small(u8* p, s32 a, f32 x) asm("YS__BTLOBJ__exec_damage_small");
void YS__BTLOBJ__exec_damage_small(u8* p, s32 a, f32 x) {
    if (YS_BTL(p)->ctl_btl->flags_8 & 0x10) {
        btlobj_exec_damage_small_air_hitback(p, a, x);
        return;
    }
    s32 r = YS__OBJ__is_jump(p);  // obj_is_enabled
    if (r) {
        YS__BTLOBJ__exec_damage_small_tornado(p, a, x);
        return;
    }
    u32 fl = YS_BTL(p)->ctl_btl->flags_8;
    if (flags_2_and_40(fl)) YS__ACTION_FLYBLOW__Break(p);
    btlobj_exec_damage_small_spot_hitback(p, a, x);
}
}

// ==== from src/anon/batch_w2376.cpp
namespace src14 {
s32 btlobj_dir_opposes(u8*, u8*) asm("btlobj_dir_opposes");
s32 damage_kind_is_0_or_2_to_5(u8*, u8*) asm("damage_kind_is_0_or_2_to_5");
s32 YS__MOTION__is_change(u8*, u16) asm("YS__MOTION__is_change");
void YS__MOTION__start_2(u8*, u16, f32, f32) asm("YS__MOTION__start_2");
void _ZN2YS6MOTION4pushEiffPFvPNS_3OBJEE(u8*, u32, s32, f32, f32) asm("_ZN2YS6MOTION4pushEiffPFvPNS_3OBJEE");
extern u16 ys_btlobj_damage_small_motions[] asm("ys_btlobj_damage_small_motions");

}

// 186478
namespace src14 {
// Battle object small hit on the spot: picks the front/back and left/right flinch motion
// and plays it.
void YS__BTLOBJ__exec_damage_small_spot(u8* a, u8* b) asm("YS__BTLOBJ__exec_damage_small_spot");
void YS__BTLOBJ__exec_damage_small_spot(u8* a, u8* b) {
    s32 i;
    if (btlobj_dir_opposes(a, b)) i = 0; else i = 2;
    if (!damage_kind_is_0_or_2_to_5(a, b)) i++;
    if (!YS__MOTION__is_change(a + 320, ys_btlobj_damage_small_motions[i])) i ^= 1;
    YS__MOTION__start_2(a + 320, ys_btlobj_damage_small_motions[i], 0.0f, 0.0f);
    _ZN2YS6MOTION4pushEiffPFvPNS_3OBJEE(a + 320, 0, 0, 0.0f, 0.0f);
    ((YsDamageMsg*)b)->flags |= 1;
}
}

// ==== from src/anon/tiny_auto80_queue.cpp
namespace src15 {
 u32 _ZN3ryj6EFFECT4killEv(...) asm("_ZN3ryj6EFFECT4killEv");
 u32 _ZN3ryj6EFFECT4killEv(...) asm("_ZN3ryj6EFFECT4killEv");
 u32 _ZN3ryj6EFFECT4killEv(...) asm("_ZN3ryj6EFFECT4killEv");
 u32 _ZN3ryj6EFFECT4killEv(...) asm("_ZN3ryj6EFFECT4killEv");
 u32 _ZN3ryj6EFFECT9is_activeEv(...) asm("_ZN3ryj6EFFECT9is_activeEv");
 u32 _ZN3ryj6EFFECT9is_activeEv(...) asm("_ZN3ryj6EFFECT9is_activeEv");
 u32 _ZN3ryj6EFFECT9is_activeEv(...) asm("_ZN3ryj6EFFECT9is_activeEv");
 u32 _ZN3ryj6EFFECT9is_activeEv(...) asm("_ZN3ryj6EFFECT9is_activeEv");
 u32 _ZN3ryj6EFFECT9is_activeEv(...) asm("_ZN3ryj6EFFECT9is_activeEv");
 u32 _ZN3ryj6EFFECT9is_activeEv(...) asm("_ZN3ryj6EFFECT9is_activeEv");
 u32 _ZN2YS2VM8callbackEiP8BD_VALUEiPS0_(...) asm("_ZN2YS2VM8callbackEiP8BD_VALUEiPS0_");
 u32 _ZN2YS2VM8callbackEiP8BD_VALUEiPS0_(...) asm("_ZN2YS2VM8callbackEiP8BD_VALUEiPS0_");
 u32 YS__BTLOBJ__exec_damage_small_spot(...) asm("YS__BTLOBJ__exec_damage_small_spot");
 u32 YS__BTLOBJ__set_hitback(...) asm("YS__BTLOBJ__set_hitback");
void btlobj_exec_damage_small_spot_hitback(u32 a0, u32 a1, f32 f12) asm("btlobj_exec_damage_small_spot_hitback");
 u32 YS__BTLOBJ___exec_damage_small_air(...) asm("YS__BTLOBJ___exec_damage_small_air");
 u32 YS__BTLOBJ__exec_damage_hitback(...) asm("YS__BTLOBJ__exec_damage_hitback");
void YS__BTLOBJ__exec_damage_small_tornado(u32 a0, u32 a1, f32 f12) asm("YS__BTLOBJ__exec_damage_small_tornado");
 u32 YS__BTLOBJ___exec_damage_small_air(...) asm("YS__BTLOBJ___exec_damage_small_air");
 u32 YS__BTLOBJ__set_hitback(...) asm("YS__BTLOBJ__set_hitback");
void btlobj_exec_damage_small_air_hitback(u32 a0, u32 a1, f32 f12) asm("btlobj_exec_damage_small_air_hitback");
 u32 _ZN2YS2VM8callbackEiP8BD_VALUEiPS0_(...) asm("_ZN2YS2VM8callbackEiP8BD_VALUEiPS0_");
void YS__BTLOBJ___OVR_exec_reflect_bg(u32 a0, u32 a1) asm("YS__BTLOBJ___OVR_exec_reflect_bg");
 u32 YS__OBJ___OVR_pre_exec(...) asm("YS__OBJ___OVR_pre_exec");
 u32 _ZN3ryj6EFFECT4killEv(...) asm("_ZN3ryj6EFFECT4killEv");
 u32 _ZN3ryj6EFFECT9is_activeEv(...) asm("_ZN3ryj6EFFECT9is_activeEv");
void _ZN2YS6BTLOBJ13_OVR_pre_execEv(u32 a0) asm("_ZN2YS6BTLOBJ13_OVR_pre_execEv");
void _ZN2YS6BTLOBJ4deadEv(u32 a0) asm("_ZN2YS6BTLOBJ4deadEv");
u32 YS__ACT__TABLE__find_free(u32 a0) asm("YS__ACT__TABLE__find_free");
 u32 _Z22YS__ACT__TABLE__searchjjjj(...) asm("_Z22YS__ACT__TABLE__searchjjjj");
void YS__ACT__TABLE__remove(void) asm("YS__ACT__TABLE__remove");
 u32 _Z17ctarget0_00187b90v(...) asm("_Z17ctarget0_00187b90v");
void _ZN2YS3ACT5clearEv(u32 a0) asm("_ZN2YS3ACT5clearEv");
 u32 _ZN2YS3ACT4pushEPc(...) asm("_ZN2YS3ACT4pushEPc");
 u32 _ZN2YS3ACT8is_existEPKc(...) asm("_ZN2YS3ACT8is_existEPKc");
void _ZN2YS3ACT7requestEPKc(u32 a0, u32 a1) asm("_ZN2YS3ACT7requestEPKc");
extern u8 ys_act_shout_list asm("ys_act_shout_list");

}

// 186548
namespace src15 {
// Small spot damage reaction with knock-back.
void btlobj_exec_damage_small_spot_hitback(u32 a0, u32 a1, f32 f12) asm("btlobj_exec_damage_small_spot_hitback");
void btlobj_exec_damage_small_spot_hitback(u32 a0, u32 a1, f32 f12) {
    f32 f20 = f12;
    u32 s0 = a0;
    u32 s1 = a1;
    YS__BTLOBJ__exec_damage_small_spot(a0, a1);
    f12 = f20;
    ((void(*)(u32, u32, f32))YS__BTLOBJ__set_hitback)(s0, s1, f12);
}
}

// ==== from src/anon/batch_w254.cpp
namespace src16 {


                                                                                 
                                                
struct W254PE { s32 key; u8 pad[16]; };

struct W254Pool { W254PE e[128]; s32 idx[128]; s32 count; };
extern W254Pool ys_target_pool asm("ys_target_pool");


static inline __attribute__((always_inline)) W254PE* w254_next(W254PE* prev) {
    W254PE* cur = ys_target_pool.e;
    if (prev) cur = prev + 1;
    while (cur < &ys_target_pool.e[128]) {
        s32 i = cur - ys_target_pool.e;
        s32 j;
        for (j = 0; j < ys_target_pool.count; j++) {
            if (ys_target_pool.idx[j] == i) {
                cur++;
                break;
            }
        }
        if (j == ys_target_pool.count) return cur;
    }
    return 0;
}}
namespace w254_v2 { 
struct Vec {
    f32 x, y, z, w;
    Vec& operator=(const Vec& s) {
        if (this != &s)
            asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&s) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16))); }
namespace src16 {
}
namespace w254_v2 { 
static inline void VecScale(Vec* a, f32 k) {
    asm volatile("lqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(a), "f"(k) : "$8", "memory");
} }
namespace src16 {
}
namespace w254_v2 { extern u16 D_0036c970[] asm("D_0036c970"); }
namespace src16 {
}
namespace w254_v2 { s32 btlobj_dir_opposes(void) asm("btlobj_dir_opposes"); }
namespace src16 {
}
namespace w254_v2 { void _ZN2YS3OBJ7set_dirERKN2kn7FVectorE(u8*, Vec*) asm("_ZN2YS3OBJ7set_dirERKN2kn7FVectorE"); }
namespace src16 {
}
namespace w254_v2 { s32 YS__MOTION__is_change(u8*, u16) asm("YS__MOTION__is_change"); }
namespace src16 {
}
namespace w254_v2 { void YS__MOTION__start_2(u8*, u16, f32, f32) asm("YS__MOTION__start_2"); }
namespace src16 {
}
namespace w254_v2 { void _ZN2YS6MOTION4pushEiffPFvPNS_3OBJEE(u8*, u32, s32, f32, f32) asm("_ZN2YS6MOTION4pushEiffPFvPNS_3OBJEE"); }
namespace src16 {

}

// 186590
namespace src16 {
using namespace w254_v2;
// Small damage reaction in the air: faces the attacker (or away, depending on the hit
// direction), plays the matching air damage motion (front or back), pushes it with `a2`,
// and marks the damage message as handled.
void YS__BTLOBJ___exec_damage_small_air(u8* a0, Vec* damageMsg, u32 a2) asm("YS__BTLOBJ___exec_damage_small_air");
void YS__BTLOBJ___exec_damage_small_air(u8* a0, Vec* damageMsg, u32 a2) {
    Vec v;
    s32 i;
    v = *damageMsg;
    if (btlobj_dir_opposes()) {
        i = 0;
        VecScale(&v, -1.0f);
    } else {
        i = 1;
    }
    _ZN2YS3OBJ7set_dirERKN2kn7FVectorE(a0, &v);
    a0 += 320;
    if (!YS__MOTION__is_change(a0, D_0036c970[i])) i ^= 1;
    YS__MOTION__start_2(a0, D_0036c970[i], 0.0f, 0.0f);
    _ZN2YS6MOTION4pushEiffPFvPNS_3OBJEE(a0, a2, 0, 0.0f, 0.0f);
    ((YsDamageMsg*)damageMsg)->flags |= 1;
}
}

// 1866a0
namespace src15 {
// Small tornado damage reaction: air damage, then the blow-back with the given strength.
void YS__BTLOBJ__exec_damage_small_tornado(u32 a0, u32 a1, f32 f12) asm("YS__BTLOBJ__exec_damage_small_tornado");
void YS__BTLOBJ__exec_damage_small_tornado(u32 a0, u32 a1, f32 f12) {
    f32 f20 = f12;
    u32 s0 = a0;
    u32 s1 = a1;
    YS__BTLOBJ___exec_damage_small_air(a0, a1, (u32)4);
    f12 = f20;
    ((void(*)(u32, u32, f32))YS__BTLOBJ__exec_damage_hitback)(s0, s1, f12);
}
}

// 1866f0
namespace src15 {
// Battle object small air hit with knock back.
void btlobj_exec_damage_small_air_hitback(u32 a0, u32 a1, f32 f12) asm("btlobj_exec_damage_small_air_hitback");
void btlobj_exec_damage_small_air_hitback(u32 a0, u32 a1, f32 f12) {
    f32 f20 = f12;
    u32 s0 = a0;
    u32 s1 = a1;
    u32 a2 = YS_BTL(a0)->field_ab8;
    YS__BTLOBJ___exec_damage_small_air(a0, a1, a2);
    f12 = f20;
    ((void(*)(u32, u32, f32))YS__BTLOBJ__set_hitback)(s0, s1, f12);
}
}

// ==== from src/anon/batch_w267.cpp
namespace src17 {
}
#define QCOPY267(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
namespace src17 {

struct QV267 {
  f32 x, y, z, w;
  QV267() {}
  QV267(const QV267& o) { QCOPY267(this, &o); }
  QV267& operator=(const QV267& o) {
    if (this != &o) QCOPY267(this, &o);
    return *this;
  }
} __attribute__((aligned(16)));

static inline QV267 ScaleQ267(const QV267& a, f32 k) {
  QV267 r;
  asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "f"(k) : "$8", "memory");
  return r;
}
struct V186 { QV267 v; s32 pad[2]; u32 f24; };
s32 btlobj_dir_opposes(u8*, V186*, u32, u32) asm("btlobj_dir_opposes");
void _ZN2YS3OBJ7set_dirERKN2kn7FVectorE(u8*, QV267*) asm("_ZN2YS3OBJ7set_dirERKN2kn7FVectorE");
void YS__MOTION__start_2(u8*, u32, f32, f32) asm("YS__MOTION__start_2");
void _ZN2YS6BTLOBJ4blowERKN2kn7FVectorE(u8*, QV267*) asm("_ZN2YS6BTLOBJ4blowERKN2kn7FVectorE");
s32 _ZNK2YS6DAMAGE9is_finishEv(V186*) asm("_ZNK2YS6DAMAGE9is_finishEv");
void YS__PRIZEBOX__DropNmPresent(u8*, s32) asm("YS__PRIZEBOX__DropNmPresent");

}

// 186740
namespace src17 {
// Battle object blown away by damage `v`: faces toward or away from the hit (picking
// motion `a2` or `a3`), starts the blow with vertical speed `y` and value `w`, flags a
// finishing blow and may drop a present.
void YS__BTLOBJ__exec_damage_blow(u8* p, V186* v, u32 a2, u32 a3, f32 y, f32 w) asm("YS__BTLOBJ__exec_damage_blow");
void YS__BTLOBJ__exec_damage_blow(u8* p, V186* v, u32 a2, u32 a3, f32 y, f32 w) {
  QV267 c;
  QV267 b;
  u32 m;
  if (btlobj_dir_opposes(p, v, a2, a3)) {
    m = a2;
    b = ScaleQ267(v->v, -1.0f);
  } else {
    m = a3;
    b = v->v;
  }
  _ZN2YS3OBJ7set_dirERKN2kn7FVectorE(p, &b);
  c = v->v;
  c.y = y;
  c.w = w;
  YS__MOTION__start_2(p + 320, m, 0.0f, 0.0f);
  _ZN2YS6BTLOBJ4blowERKN2kn7FVectorE(p, &c);
  if (_ZNK2YS6DAMAGE9is_finishEv(v)) YS_BTL(p)->flags_10c |= 0x20000;
  v->f24 |= 1;
  if (YS_BTL(p)->flags_588 & 0x80) YS__PRIZEBOX__DropNmPresent(p, 1);
}
}

// ==== from src/anon/batch_w76.cpp
namespace src18 {


struct FV {
    f32 x, y, z, w;
    FV() {}
    FV& operator=(const FV& o)
    {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));

static inline void Normalize(FV* v)
{
    asm volatile(
        "lqc2 $vf1, 0(%0)\n\t"
        "vmul.xyz $vf2, $vf1, $vf1\n\t"
        "vaddy.x $vf2, $vf2, $vf2y\n\t"
        "vaddz.x $vf2, $vf2, $vf2z\n\t"
        "vsqrt Q, $vf2x\n\t"
        "vwaitq\n\t"
        "cfc2.ni $8, $vi22\n\t"
        "vaddq.x $vf2, $vf0, Q\n\t"
        "mtc1 $8, $f1\n\t"
        "vnop\n\t"
        "vdiv Q, $vf0w, $vf2x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf1, $vf1, Q\n\t"
        "sqc2 $vf1, 0(%0)"
        : : "r"(v) : "$8", "$f1", "memory");
}
static inline void Scale(FV* d, const FV* s, f32 k)
{
    asm volatile(
        "lqc2 $vf1, 0(%1)\n\t"
        "mfc1 $8, %2\n\t"
        "qmtc2 $8, $vf2\n\t"
        "vmulx.wxyz $vf1, $vf1, $vf2x\n\t"
        "sqc2 $vf1, 0(%0)"
        : : "r"(d), "r"(s), "f"(k) : "$8", "memory");
}void YS__ACTION__blow(u32, u8*) asm("YS__ACTION__blow");

void btl_blow(u8* self, const FV& v) asm("_ZN2YS6BTLOBJ4blowERKN2kn7FVectorE");
}

// 186888
namespace src18 {
// Blows an object back along `v` (horizontal direction times strength, with upward
// speed) and starts the blow action.
void btl_blow(u8* self, const FV& v) asm("_ZN2YS6BTLOBJ4blowERKN2kn7FVectorE");
void btl_blow(u8* self, const FV& v)
{
    YS_BTL(self)->flags_10c &= ~0x20000;
    FV t;
    t = v;
    t.y = 0.0f;
    Normalize(&t);
    FV* dir = (FV*)YS_BTL(self)->vel;
    FV r;
    Scale(&r, &t, v.w);
    *dir = r;
    YS_BTL(self)->vel[1] = -v.y;
    YS__ACTION__blow((u32)YS_BTL(self)->ctl_btl, self);
}
}

// ==== from src/anon/batch_w11.cpp
namespace src19 {
s32 btlobj_dir_opposes(void*) asm("btlobj_dir_opposes");
void YS__BTLOBJ__tornado(void*, u32, s32) asm("YS__BTLOBJ__tornado");

}

// 186948
namespace src19 {
void btlobj_exec_damage_tornado(void* a, u8* b) asm("btlobj_exec_damage_tornado");
void btlobj_exec_damage_tornado(void* a, u8* b) {
    s32 v = btlobj_dir_opposes(a);
    YS__BTLOBJ__tornado(a, ((YsDamageMsg*)b)->field_1c, v);
}
}

// ==== from src/anon/batch_w84.cpp
namespace src20 {


                                                          
struct Vq {
    f32 x, y, z, w;
    Vq& operator=(const Vq& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));

static inline Vq VScale(const Vq& v, f32 s) {
    Vq r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(&r), "r"(&v), "f"(s) : "$8", "memory");
    return r;
}

                                                                
struct LNode { u8 _0[44]; LNode* next; };

struct LList {
    LNode* head;
    LNode* tail;
};

struct LOwner { u8 _0[396]; LList list; };

static inline __attribute__((always_inline)) void LRemove(LList* l, LNode* n) {
    LNode* prev;
    if (n == l->head) {
        prev = 0;
        l->head = n->next;
    } else {
        for (prev = l->head; prev->next != n; prev = prev->next) {}
        prev->next = n->next;
    }
    if (n == l->tail) l->tail = prev;
    n->next = 0;
}
static inline __attribute__((always_inline)) LNode* LNext(LOwner* o, LNode* n) {
    if (!n) return o->list.head;
    return n->next;
}

struct Mv { Vq v; u8 _16[8]; u32 flags; };
s32 btlobj_dir_opposes(u8*, Mv*) asm("btlobj_dir_opposes");
void _ZN2YS3OBJ7set_dirERKN2kn7FVectorE(u8*, Vq*) asm("_ZN2YS3OBJ7set_dirERKN2kn7FVectorE");
void YS__MOTION__start_2(void*, s32, f32, f32) asm("YS__MOTION__start_2");
void _ZN2YS6MOTION4pushEiffPFvPNS_3OBJEE(void*, s32, s32, f32, f32) asm("_ZN2YS6MOTION4pushEiffPFvPNS_3OBJEE");
void YS__BTLOBJ__set_hitback(u8*, Mv*, f32) asm("YS__BTLOBJ__set_hitback");

}

// 186988
namespace src20 {
// Large damage reaction: picks the front or back knock motion depending on the hit
// direction, faces the object, starts the motion, applies the hit-back push and marks
// the hit as handled.
void YS__BTLOBJ__exec_damage_large(u8* p, Mv* m, f32 f) asm("YS__BTLOBJ__exec_damage_large");
void YS__BTLOBJ__exec_damage_large(u8* p, Mv* m, f32 f) {
    Vq t;
    s32 k;
    if (btlobj_dir_opposes(p, m)) {
        k = 23;
        t = VScale(m->v, -1.0f);
    } else {
        k = 24;
        t = m->v;
    }
    _ZN2YS3OBJ7set_dirERKN2kn7FVectorE(p, &t);
    YS__MOTION__start_2(p + 320, k, 0.0f, 0.0f);
    _ZN2YS6MOTION4pushEiffPFvPNS_3OBJEE(p + 320, 0, 0, 0.0f, 0.0f);
    YS__BTLOBJ__set_hitback(p, m, f);
    m->flags |= 1;
}
}

// ==== from src/anon/batch_w77.cpp
namespace src21 {
}
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
namespace src21 {
}
namespace n00186a90 { 
struct QWord {
    u32 v[4];
    QWord() {}
    QWord(const QWord& o) { QCOPY(this, &o); }
    QWord& operator=(const QWord& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16))); }
namespace src21 {
}
namespace n00186a90 { 
static inline QWord Scale(const QWord& a, f32 k)
{
    QWord r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "f"(k) : "$8", "memory");
    return r;
} }
namespace src21 {
}
namespace n00186a90 { 
static inline f32 Normalize(QWord* v)
{
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
                 : "=f"(r) : "r"(v) : "$8", "memory");
    return r;
} }
namespace src21 {
}
namespace n00186a90 { 
struct Ent { u8 pad[1164]; YsSheet* tgt; u8 pad2[2768 - 1168]; QWord dir; f32 f2784; }; }
namespace src21 {
}
namespace n00186a90 { 
void YS__BTLOBJ__set_hitback(Ent* p, QWord* v, f32 k) asm("_Z23YS__BTLOBJ__set_hitbackjjjj"); }
namespace src21 {
}
namespace n00186a90 { s32 YS__OBJ__can_hitback(Ent*) asm("YS__OBJ__can_hitback"); }
namespace src21 {

}

// 186a90
namespace src21 {
using namespace n00186a90;
// Sets an object's hitback direction and strength (negative strength pushes the other
// way), adding the target's extra hitback.
void YS__BTLOBJ__set_hitback(Ent* p, QWord* v, f32 k) asm("_Z23YS__BTLOBJ__set_hitbackjjjj");
void YS__BTLOBJ__set_hitback(Ent* p, QWord* v, f32 k)
{
    if (!YS__OBJ__can_hitback(p)) return;
    if (k < 0.0f) {
        k = -k;
        p->dir = Scale(*v, -1.0f);
    } else {
        p->dir = *v;
    }
    if (p->tgt) k += p->tgt->hitback_add;
    Normalize(&p->dir);
    YS_BTL(p)->hitback[3] = k * 0.1f;
}
}

// ==== from src/anon/batch_w85.cpp
namespace src22 {

                                                               
struct Vec4 {
    f32 x, y, z, w;
    Vec4& operator=(const Vec4& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");

static inline void vu_scale_to(void* d, const void* s, f32 k) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(d), "r"(s), "f"(k) : "$8", "memory");
}
static inline void vu_zero(void* d) {
    asm volatile("vsub.xyzw $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(d) : "memory");
}f32 f_powf(f32, f32) asm("f_powf");

static inline u32 pos186(f32 f) { return 0.0f < f; }
}

// 186b90
namespace src22 {
// Returns the hit-back movement for this frame and lets it fade out (scaled by 0.9 per
// frame); clears it when it drops below 1.
Vec4* YS__BTLOBJ__exec_hitback(Vec4* out, u8* o) asm("YS__BTLOBJ__exec_hitback");
Vec4* YS__BTLOBJ__exec_hitback(Vec4* out, u8* o) {
    f32 f = YS_BTL(o)->hitback[3];
    if ((u8)pos186(f)) {
        if (f < 1.0f) {
            YS_BTL(o)->hitback[3] = 0.0f;
        } else {
            Vec4 t;
            vu_scale_to(&t, YS_BTL(o)->hitback, f * dk_vsync_func_frame_time);
            *out = t;
            YS_BTL(o)->hitback[3] *= f_powf(0.9f, dk_vsync_func_frame_time);
            return out;
        }
    }
    vu_zero(out);
    return out;
}
}

// ==== from src/anon/batch_w50.cpp
namespace src23 {

                                   

typedef unsigned int u128 __attribute__((mode(TI)));

typedef void (*VFn3)(void*, void*, void*);


                                                                                 
struct Vec4 {
    f32 x, y, z, w;
    Vec4() {}
    Vec4(const Vec4& o) { QCOPY(this, &o); }
    Vec4& operator=(const Vec4& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));


                                                               
struct Q16 { f32 x, y, z, w; } __attribute__((aligned(16)));

union VP { u8* vt; f32 f; };
s32 YS__OBJ__can_hitback(void*) asm("YS__OBJ__can_hitback");
extern u8* ys_pref_player asm("ys_pref_player");

}

// 186c58
namespace src23 {
// Battle object: knocks it back along `v` with a speed scaled by the player settings, if
// it can be knocked back.
void YS__BTLOBJ__exec_damage_hitback(u8* o, Q16* v, f32 s) asm("YS__BTLOBJ__exec_damage_hitback");
void YS__BTLOBJ__exec_damage_hitback(u8* o, Q16* v, f32 s) {
    if (!YS__OBJ__can_hitback(o)) return;
    Q16 t;
    QCOPY(&t, v);
    VP* h = (VP*)YS_BTL(o)->ctl_btl;
    t.w = s * ((YsPrefPlayer*)ys_pref_player)->hitback_scale;
    t.y = 50.0f;
    (*(VFn3*)(h->vt + 8))(h, o, &t);
}
}

// ==== from src/anon/batch_w6.cpp
namespace src24 {

}

// 186ce8
namespace src24 {
// Returns whether the battle object is playing a damage reaction motion (motion kinds 10
// to 39).
u32 YS__BTLOBJ__is_damage_motion(u32 a0, u32, u32, u32) asm("_Z28YS__BTLOBJ__is_damage_motionjjjj");
u32 YS__BTLOBJ__is_damage_motion(u32 a0, u32, u32, u32) {
    u32* p = YS_BTL(a0)->motion_w;
    if (p[0] == 0) return 0;
    s32 v = p[5];
    if (v < 10) return 0;
    if (v < 40) return 1;
    return 0;
}
}

// ==== from src/anon/batch_w7.cpp
namespace src25 {

}

// 186d18
namespace src25 {
// Returns whether the battle object is playing a reflect (guard) motion (kinds 140 to
// 150).
bool YS__BTLOBJ__is_reflect_motion(u8* a0) asm("YS__BTLOBJ__is_reflect_motion");
bool YS__BTLOBJ__is_reflect_motion(u8* a0) {  // check_size140to150
    u32* p = YS_BTL(a0)->motion_w;
    if (*p == 0) return false;
    s32 v = p[5];
    if (v < 140) return false;
    if (v < 151) return true;
    return false;
}
}

// ==== from src/anon/batch_w1937_nsa.cpp
namespace src26 {
}
namespace w1937_a { 
struct W1937Obj; }
namespace src26 {
}
namespace w1937_a { 
struct W1937Msk { s32 m0, m1, m2; }; }
namespace src26 {
}
namespace w1937_a { 
struct W1937VT {
    u8 pad[0x58];
    s32 (*f58)(W1937Obj*);
    u8 pad2[0x78 - 0x5c];
    s32 (*f78)(W1937Obj*, s32, u8, s32);
}; }
namespace src26 {
}
namespace w1937_a { 
struct W1937Ent { s32 a; s32 b; s32 c; }; }
namespace src26 {
}
namespace w1937_a { 
struct W1937Obj {
    W1937VT* vt;
    u8 pad[0x48c - 4];
    W1937Ent* ents;
    u8 pad2[0xabc - 0x490];
    W1937Msk m;
}; }
namespace src26 {
}
namespace w1937_a { 
struct W1937Kind { u8 pad[4]; u8 k; u8 pad2[0x12 - 5]; u8 fl; }; }
namespace src26 {
}
namespace w1937_a { 
struct W1937Owner { u8 pad[0xc]; W1937Obj* o; }; }
namespace src26 {
}
namespace w1937_a { 
struct W1937Arg {
    u8 pad[0x18];
    s32 flags;
    W1937Owner* own;
    W1937Kind* kind;
    u8 pad2;
    u8 idx;
    u8 pad3[2];
    s32 val;
}; }
namespace src26 {
}
namespace w1937_a { 
static inline u8 w1937_isKind(W1937Kind* k) { return k->k == 5 || k->k == 6; } }
namespace src26 {
}
namespace w1937_a { s32 _ZNK2YS6DAMAGE9is_normalEv(W1937Arg*) asm("_ZNK2YS6DAMAGE9is_normalEv"); }
namespace src26 {
}
namespace w1937_a { s32 _ZNK2YS6DAMAGE16is_player_attackEv(W1937Arg*) asm("_ZNK2YS6DAMAGE16is_player_attackEv"); }
namespace src26 {

}

// 186d48
namespace src26 {
using namespace w1937_a;
// Adds damage `a` to a battle object: applies the damage values to its health, with
// special handling for normal and player attacks.
void YS__BTLOBJ__add_damage(W1937Obj* self, W1937Arg* a) asm("YS__BTLOBJ__add_damage");
void YS__BTLOBJ__add_damage(W1937Obj* self, W1937Arg* a) {
    if (a->flags & 2) return;
    a->flags |= 2;
    W1937Ent* e0 = self->ents;
    if (e0 == 0) return;
    W1937Kind* k = a->kind;
    s32 v = a->val;
    s32 f;
    if (w1937_isKind(k)) {
        f = 0;
        if (a->own->o != self) { u32 t = k->fl; f = (t >> 4) & 1; }
        self->vt->f78(self, v, a->idx, f);
    } else {
        W1937Ent* e = &e0[a->idx];
        if (e->c >= e->a - v && self->vt->f58(self)) {
            v = e->a - e->c - 1;
            if (v < 0) v = 0;
        }
        if (v >= 2) {
            W1937Msk* m = &self->m;
            if (((m->m0 | m->m1) & ~m->m2 & 0x8000) && _ZNK2YS6DAMAGE9is_normalEv(a)) {
                if (!_ZNK2YS6DAMAGE16is_player_attackEv(a)) v = 1;
            }
        }
        self->vt->f78(self, -v, a->idx, 0);
    }
}
}

// ==== from src/anon/batch_w1825_nsa.cpp
namespace src27 {

struct W1825Heap;

struct W1825HeapVt { u8* (*alloc)(W1825Heap*, s32, s32); };

struct W1825Heap { W1825HeapVt* vt; };

struct W1825Sys { u8 pad[20]; W1825Heap* heap; };
extern u8* dk_obj2d_heap asm("dk_obj2d_heap");
}
#define SYS ((W1825Sys*)dk_obj2d_heap)
namespace src27 {
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
void _ZN2YI8SEQUENCEC1Ev(u8*) asm("_ZN2YI8SEQUENCEC1Ev");

static inline __attribute__((always_inline)) u8* w1825_mk() {
    u8* a = SYS->heap->vt->alloc(SYS->heap, 408, 0);
    ((DkSprite*)a)->vt = (u32*)dk_sprite_vtable;
    ((DkSprite*)a)->flags = 0;
    _ZN2YI8SEQUENCEC1Ev(a + 24);
    return a;
}

           
struct W1825QV {
    f32 x, y, z, w;
    W1825QV operator*(f32 s) const {
        W1825QV r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
            : : "r"(&r), "r"(this), "f"(s) : "$8", "memory");
        return r;
    }
    W1825QV operator+(const W1825QV& b) const {
        W1825QV r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
            : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
} __attribute__((aligned(16)));


           
struct W1825Flags {
    u32 a, b, c;
    u32 get() { return (a | b) & ~c; }
};

struct W1825Obj {
    u8 pad0[352]; u32 f352;
    u8 pad1[1416 - 356]; u32 f1416;
    u8 pad2[2748 - 1420]; W1825Flags flags;
    u32 fl() { W1825Flags* f = &flags; return (flags.a | f->b) & ~f->c; }
};

struct W1825Oth { u8 pad0[16]; W1825Obj* owner; u8 pad1[37 - 20]; u8 b37; u8 b38; };
s32 YS__DAMAGE__is_killboss(W1825Oth*) asm("YS__DAMAGE__is_killboss");
s32 YS__BTLOBJ___OVR_is_withstand(W1825Obj* o, W1825Oth* p) asm("YS__BTLOBJ___OVR_is_withstand");
}
#define W1825QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
namespace src27 {


           
struct W1825V {
    f32 x, y, z, w;
    W1825V() {}
    W1825V(const W1825V& o) { W1825QCOPY(this, &o); }
    W1825V& operator=(const W1825V& o) { if (this != &o) W1825QCOPY(this, &o); return *this; }
    W1825V operator+(const W1825V& b) const {
        W1825V r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
    W1825V operator-(const W1825V& b) const {
        W1825V r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
    f32 length() const {
        f32 len;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0" : "=f"(len) : "r"(this) : "$8", "memory");
        return len;
    }
} __attribute__((aligned(16)));

struct W1825Act { u8 pad[1376]; W1825V pos; };

struct W1825Tgt { W1825Act* owner; };
s32 YS__BTLOBJ___turn_to_target_range(W1825Act*, W1825Tgt*, f32) asm("YS__BTLOBJ___turn_to_target_range");
s32 _ZNK2YS6TARGET8is_validEv(W1825Tgt*) asm("_ZNK2YS6TARGET8is_validEv");
W1825V YS__TARGET__get_pos(W1825Tgt*) asm("YS__TARGET__get_pos");
W1825V* YS__OBJ__get_pos(W1825Act*) asm("YS__OBJ__get_pos");
void YS__OBJ__set_wish_dir(W1825Act*, W1825V) asm("YS__OBJ__set_wish_dir");

s32 YS__BTLOBJ___turn_to_target(W1825Act* o, W1825Tgt* t, f32 r) asm("_Z27YS__BTLOBJ___turn_to_targetjjjj");
}

// 186ec0
namespace src27 {
// Returns 1 if the battle object withstands the hit `p` without the damage reaction
// (super armour flags, unless it is a boss-killing blow), otherwise 0.
s32 YS__BTLOBJ___OVR_is_withstand(W1825Obj* o, W1825Oth* p) asm("YS__BTLOBJ___OVR_is_withstand");
s32 YS__BTLOBJ___OVR_is_withstand(W1825Obj* o, W1825Oth* p)
{
    u32 m = o->fl();
    if (m & 0x200) return 1;
    if (m & 0x400) {
        if ((m & 0x80000) || !p->b37) {
            if (!YS__DAMAGE__is_killboss(p)) return 1;
        }
    }
    if ((o->fl() & 0x800) || p->b37) {
        if (!YS__DAMAGE__is_killboss(p) && !(p->owner->f1416 & 0x80)) return 1;
    }
    if (!(o->f1416 & 0x80)) return 0;
    if ((o->f352 & 0x4000) && !p->b38) return 1;
    return 0;
}
}

// 186fd8
namespace src15 {
// Battle object: calls script callback 19 when it bounces off the map.
void YS__BTLOBJ___OVR_exec_reflect_bg(u32 a0, u32 a1) asm("YS__BTLOBJ___OVR_exec_reflect_bg");
void YS__BTLOBJ___OVR_exec_reflect_bg(u32 a0, u32 a1) {
    u32 t6 = a1;
    u32 vm_p = (u32)YS_BTL(a0)->vm_p;
    if (vm_p != 0u) {
        struct { u32 w0; u32 w1; } sp;
        sp.w0 = t6;
        sp.w1 = 0u;
        _ZN2YS2VM8callbackEiP8BD_VALUEiPS0_(vm_p, (u32)19, (u32)&sp, (u32)2, 0u);
    }
}
}

// ==== from src/anon/batch_w1574.cpp
namespace src28 {

struct QW187 { f32 x, y, z, w; QW187() {} } __attribute__((aligned(16)));

struct Kind187 { s32 p0; s32 type; };

struct Obj187 { u8 p0[12]; Kind187* kind; u8 p1[320 - 16]; u8 mot[1]; };

struct Ev187 { s32 p0; u32 flags; };

static inline void Scale187(QW187* r, QW187* a, f32 k) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(r), "r"(a), "f"(k) : "$8", "memory");
}void YS__TRPLAYER__ExecReflect(Obj187*, Ev187*, s32, s32, f32) asm("YS__TRPLAYER__ExecReflect");
s32 YS__OBJ__is_jump(Obj187*) asm("YS__OBJ__is_jump");

void f17f488_187(void*, s32, f32, f32) asm("_Z19YS__MOTION__start_2iiff");
void push_187(void*, s32, f32, f32, void*) asm("_ZN2YS6MOTION4pushEiffPFvPNS_3OBJEE");void YS__OBJ__get_dir(QW187*, Obj187*) asm("YS__OBJ__get_dir");
void YS__BTLOBJ__exec_damage_hitback(Obj187*, QW187*, f32) asm("YS__BTLOBJ__exec_damage_hitback");

void ctarget_00186a90_187(Obj187*, QW187*, f32) asm("_Z23YS__BTLOBJ__set_hitbackjjjj");
static inline void Back187(QW187* t, Obj187* self) { QW187 v; YS__OBJ__get_dir(&v, self); Scale187(t, &v, -1.0f); }
}

// 187018
namespace src28 {
// Default reflect reaction of a battle object (its attack bounced off): Trinity players
// use their own handler; otherwise plays a reflect motion (air or ground, default 43 or
// 41) and pushes it back at speed `spd` (default 50). Runs once per event.
void YS__BTLOBJ__exec_reflect_default(Obj187* self, Ev187* ev, s32 a2, s32 mot, f32 spd) asm("YS__BTLOBJ__exec_reflect_default");
void YS__BTLOBJ__exec_reflect_default(Obj187* self, Ev187* ev, s32 a2, s32 mot, f32 spd) {
    QW187 t;
    if (ev->flags & 0x40) return;
    u32 d = self->kind->type ^ 0x17; if (d == 0) { YS__TRPLAYER__ExecReflect(self, ev, a2, mot, spd); return; }
    if (spd < 0.0f) spd = 50.0f;
    if (YS__OBJ__is_jump(self)) {
        f17f488_187(self->mot, mot < 0 ? 43 : mot, 0.0f, 0.0f);
        push_187(self->mot, 4, 0.0f, 0.0f, 0);
        if (spd > 0.0f) {
            Back187(&t, self);
            YS__BTLOBJ__exec_damage_hitback(self, &t, spd);
        }
    } else {
        f17f488_187(self->mot, mot < 0 ? 41 : mot, 0.0f, 0.0f);
        if (spd > 0.0f) {
            Back187(&t, self);
            ctarget_00186a90_187(self, &t, spd);
        }
        push_187(self->mot, 0, 0.0f, 0.0f, 0);
    }
    ev->flags |= 0x40;
}
}

// 1871c8
namespace src27 {
// Battle object turns toward target `t`. With range `r` > 0 it uses the ranged version;
// otherwise, if the target is valid and not itself, it sets the wished direction toward
// the target when farther than 50 units. Returns 1 on success.
s32 YS__BTLOBJ___turn_to_target(W1825Act* o, W1825Tgt* t, f32 r) asm("_Z27YS__BTLOBJ___turn_to_targetjjjj");
s32 YS__BTLOBJ___turn_to_target(W1825Act* o, W1825Tgt* t, f32 r)
{
    s32 res;
    if (0.0f < r) {
        res = YS__BTLOBJ___turn_to_target_range(o, t, r);
    } else if (!_ZNK2YS6TARGET8is_validEv(t)) {
        res = 0;
    } else {
        if (t->owner != o) {
            W1825V d;
            d = YS__TARGET__get_pos(t) - (*YS__OBJ__get_pos(o) + o->pos);
            d.y = 0.0f;
            if (50.0f < d.length()) YS__OBJ__set_wish_dir(o, d);
        }
        res = 1;
    }
    return res;
}
}

// ==== from src/anon/tiny_auto80_fptr4.cpp
namespace src29 {
u32 YS__BTLOBJ___turn_to_target(u32, u32, u32, u32) asm("YS__BTLOBJ___turn_to_target");
u32 YS__BTLOBJ___turn_to_target_range(u32, u32, u32, u32) asm("YS__BTLOBJ___turn_to_target_range");
u32 YS__BTLOBJ__turn_to_target(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__BTLOBJ__turn_to_target");

}

// 1872e0
namespace src29 {
// Turns the battle object towards its current target.
u32 YS__BTLOBJ__turn_to_target(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__BTLOBJ__turn_to_target");
u32 YS__BTLOBJ__turn_to_target(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    r5 = (u32)((s32)r4 + (2548));
    u32 (*fp_call4_001871c8)(u32, u32, u32, u32) = YS__BTLOBJ___turn_to_target;
    r2 = fp_call4_001871c8(r4, r5, r6, r7);
    return r2;
}
}

// ==== from src/anon/batch_w1816.cpp
namespace src30 {
}
#define W1816_AI __attribute__((always_inline))
namespace src30 {


               
struct W1816V {
    f32 x, y, z, w;
    W1816V& operator=(const W1816V& o) {
        if (this != &o) {
            asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory");
        }
        return *this;
    }
} __attribute__((aligned(16)));

static inline W1816_AI W1816V operator+(const W1816V& a, const W1816V& b) {
    W1816V r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline W1816_AI W1816V operator-(const W1816V& a, const W1816V& b) {
    W1816V r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline W1816_AI f32 W1816Len(const W1816V& v) {
    f32 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0\n\t.set reorder" : "=f"(r) : "r"(&v) : "$8", "memory");
    return r;
}
struct W1816Ob { u8 pad[1376]; W1816V pos; };

struct W1816Tg { W1816Ob* owner; };
s32 _ZNK2YS6TARGET8is_validEv(W1816Tg*) asm("_ZNK2YS6TARGET8is_validEv");
void YS__TARGET__get_pos(W1816V*, W1816Tg*) asm("YS__TARGET__get_pos");
W1816V* YS__OBJ__get_pos(W1816Ob*) asm("YS__OBJ__get_pos");
void YS__OBJ__turn_to_dir(W1816Ob*, W1816V*, f32) asm("YS__OBJ__turn_to_dir");

static inline W1816V W1816Pos(W1816Tg* t) { W1816V r; YS__TARGET__get_pos(&r, t); return r; }
s32 YS__BTLOBJ___turn_to_target_range(W1816Ob* self, W1816Tg* t, f32 r) asm("_Z33YS__BTLOBJ___turn_to_target_rangejjjj");
}

// 187300
namespace src30 {
// Battle object: turns toward a valid target when it is more than 50 units away.
s32 YS__BTLOBJ___turn_to_target_range(W1816Ob* self, W1816Tg* t, f32 r) asm("_Z33YS__BTLOBJ___turn_to_target_rangejjjj");
s32 YS__BTLOBJ___turn_to_target_range(W1816Ob* self, W1816Tg* t, f32 r) {
    if (!_ZNK2YS6TARGET8is_validEv(t)) return 0;
    if (t->owner != self) {
        W1816V v; v = W1816Pos(t) - (*YS__OBJ__get_pos(self) + self->pos);
        v.y = 0.0f;
        if (50.0f < W1816Len(v)) YS__OBJ__turn_to_dir(self, &v, r);
    }
    return 1;
}
}

// 187400
namespace src29 {
// Turns the battle object towards its target within a range.
u32 YS__BTLOBJ__turn_to_target_range(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__BTLOBJ__turn_to_target_range");
u32 YS__BTLOBJ__turn_to_target_range(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    r5 = (u32)((s32)r4 + (2548));
    u32 (*fp_call4_00187300)(u32, u32, u32, u32) = YS__BTLOBJ___turn_to_target_range;
    r2 = fp_call4_00187300(r4, r5, r6, r7);
    return r2;
}
}

// ==== from src/anon/batch_w1529.cpp
namespace src31 {
s32 YS__OBJ__is_exist(void*) asm("YS__OBJ__is_exist");
void _ZN2YS6LOCKON9auto_lockEv(s32) asm("_ZN2YS6LOCKON9auto_lockEv");
s32 YS__BTLOBJ___turn_to_target(s32, s32, f32) asm("YS__BTLOBJ___turn_to_target");
extern u8* ys_player asm("ys_player");

}

// 187420
namespace src31 {
// Turns an object toward Sora's lock-on target (updating auto lock first); returns 1 if
// it turned.
s32 YS__BTLOBJ__turn_to_lockon(s32 a, f32 f) asm("YS__BTLOBJ__turn_to_lockon");
s32 YS__BTLOBJ__turn_to_lockon(s32 a, f32 f) {
    u8* s = ys_player;
    s32 ok = YS__OBJ__is_exist(s);
    s32 r = 0;
    if (ok != 0) {
        if ((s32)YS_BTL(s)->lockon != 0) {
            _ZN2YS6LOCKON9auto_lockEv((s32)YS_BTL(s)->lockon);
            r = YS__BTLOBJ___turn_to_target(a, (s32)YS_BTL(s)->lockon + 4, f);
        }
    }
    return r;
}
}

// ==== from src/anon/batch_w60.cpp
namespace src32 {
extern u8* ys_player asm("ys_player");
s32 YS__OBJ__is_exist(void*) asm("YS__OBJ__is_exist");
void _ZN2YS6LOCKON9auto_lockEv(void*) asm("_ZN2YS6LOCKON9auto_lockEv");
s32 YS__BTLOBJ___turn_to_target_range(void*, void*, f32) asm("YS__BTLOBJ___turn_to_target_range");

}

// 1874a0
namespace src32 {
// Turns an object toward Sora's lock-on target within a turn range; returns 0 when there
// is no target.
s32 YS__BTLOBJ__turn_to_lockon_range(void* a, f32 f) asm("YS__BTLOBJ__turn_to_lockon_range");
s32 YS__BTLOBJ__turn_to_lockon_range(void* a, f32 f) {
    u8* o = ys_player;
    s32 r;
    if (!YS__OBJ__is_exist(o) || !(void*)YS_BTL(o)->lockon) {
        r = 0;
    } else {
        _ZN2YS6LOCKON9auto_lockEv((void*)YS_BTL(o)->lockon);
        r = YS__BTLOBJ___turn_to_target_range(a, YS_BTL(o)->lockon + 4, f);
    }
    return r;
}
}

// ==== from src/anon/batch_w92.cpp
namespace src33 {

struct E187 { u32 f0; u32 f4; u32 f8; };
s32 YS__FRIEND__stun_recov(u8*, s32) asm("YS__FRIEND__stun_recov");
s32 YS__SHEET___add_hp(E187*, s32, s32) asm("YS__SHEET___add_hp");
void dk__GAUGE__cure(u8*) asm("dk__GAUGE__cure");
void YS__LOCKON__Cure(u8*, s32, s32) asm("YS__LOCKON__Cure");
void YS__LOCKON__Damage(u8*, s32, s32) asm("YS__LOCKON__Damage");
void _ZN2YS6BTLOBJ4deadEv(u8*) asm("_ZN2YS6BTLOBJ4deadEv");

}

// 187520
namespace src33 {
// Adds `n` HP to a battle object's sheet entry `idx`. Allies in stun recover from it,
// others may react; then the sheet changes, the gauge and lock-on update, and the main
// entry hitting 0 kills the object. Returns the new HP.
s32 YS__BTLOBJ___OVR_add_hp(u8* self, s32 n, s32 idx, u8 flag) asm("YS__BTLOBJ___OVR_add_hp");
s32 YS__BTLOBJ___OVR_add_hp(u8* self, s32 n, s32 idx, u8 flag) {
    E187* t = (E187*)YS_BTL(self)->sheet_p;
    if (!t || !t[idx].f4) return 0;
    if (YS_BTL(self)->flags_588 & 0x4000) {
        if (n > 0) {
            if (YS_BTL(self)->flags_7f8 & 4) {
                n = YS__FRIEND__stun_recov(self, n);
            } else if (flag) {
                ((void (**)(u8*, s32, s32))YS_BTL(self)->vt)[21](self, 20, 0);
            }
        }
    }
    if (YS_BTL(self)->flags_7f8 & 4) return 0;
    s32 r = YS__SHEET___add_hp((E187*)YS_BTL(self)->sheet_p, n, idx);  // entry12_add_clamped
    if (n > 0) {
        dk__GAUGE__cure(self);
        YS__LOCKON__Cure(self, idx, r);
    } else {
        YS__LOCKON__Damage(self, idx, r);
    }
    if (!r && !idx) _ZN2YS6BTLOBJ4deadEv(self);
    return r;
}
}

// ==== from src/anon/batch_w81.cpp
namespace src34 {

typedef void (*VFnV81)(...);

struct VObjV81 { VFnV81* vt; };
void _ZN2YS5SHEET7mpdriveEf(u8*, f32) asm("_ZN2YS5SHEET7mpdriveEf");
s32 _ZN2YS5SHEET7_add_mpEi(u8*, s32) asm("_ZN2YS5SHEET7_add_mpEi");

s32 YS__BTLOBJ__add_mp(u8* o, s32 n, u32 flag, u32) asm("_Z18YS__BTLOBJ__add_mpjjjj");
}

// 187650
namespace src34 {
// Adds `n` to the object's MP. Returns 0 without a stat sheet or when locked. If the
// result would go below zero it triggers MP recharge instead. Returns the change made.
s32 YS__BTLOBJ__add_mp(u8* o, s32 n, u32 flag, u32) asm("_Z18YS__BTLOBJ__add_mpjjjj");
s32 YS__BTLOBJ__add_mp(u8* o, s32 n, u32 flag, u32) {
    u8* t = YS_BTL(o)->sheet_p;
    s32 r = 0;
    flag &= 0xff;
    if (t == 0 || (YS_BTL(o)->flags_7f8 & 4)) return 0;
    if ((YS_BTL(o)->flags_588 & 0x4000) && n > 0 && flag && !(YS_BTL(o)->flags_160 & 0x4000)) {
        ((VObjV81*)o)->vt[21](o, 20, 0);
        t = YS_BTL(o)->sheet_p;
    }
    if (YS_SHEET(t)->mp + n < 0) {
        _ZN2YS5SHEET7mpdriveEf(o, 1.0f);
    } else {
        r = _ZN2YS5SHEET7_add_mpEi(t, n);
    }
    return r;
}
}

// 187728 (from src/yasui/libys/sheet.cpp)
namespace YS {
class SHEET { public: void mpdrive(f32 ratio); };
}
extern "C" void YS__SHEET__set_mpdrive_time(u32, f32);
// Sets the sheet's MP charge (MP drive) time to `ratio` times its full time.
void YS::SHEET::mpdrive(f32 ratio) {
    f32 f0 = ratio;
    YsSheetSub12c* t7 = (YsSheetSub12c*)YS_SHEET(this)->field_12c;
    f32 f12 = t7->mpdrive_time;
    u32 sheet = ((YsSheetMpdrive*)this)->sheet;
    f12 = (f32)(f12 * f0);
    YS__SHEET__set_mpdrive_time(sheet, f12);
}
// 187750
namespace src15 {
// Battle object pre-update: drops the hit mark effect once it has finished playing, then
// runs the base object pre-update.
void _ZN2YS6BTLOBJ13_OVR_pre_execEv(u32 a0) asm("_ZN2YS6BTLOBJ13_OVR_pre_execEv");
void _ZN2YS6BTLOBJ13_OVR_pre_execEv(u32 a0) {
    u32 s0 = a0;
    u32 hitmark = (u32)YS_BTL(a0)->hitmark;
    if (hitmark != 0u) {
        a0 = hitmark;
        if (_ZN3ryj6EFFECT9is_activeEv(a0) != 0u) goto L1;
        _ZN3ryj6EFFECT4killEv((u32)YS_BTL(s0)->hitmark);
        *(u32*)&YS_BTL(s0)->hitmark = 0u;
    }
L1:
    YS__OBJ___OVR_pre_exec(s0);
}
}

// ==== from src/anon/batch_w44.cpp
namespace src35 {
void _ZN3ryj6EFFECT12fadeout_killEf(void*, f32) asm("_ZN3ryj6EFFECT12fadeout_killEf");
void* ryj__PAX__start(u32, u32, u32, u32, u32, void*) asm("ryj__PAX__start");

}

// 1877a0
namespace src35 {
void YS__BTLOBJ__bind_hitmark(u8* o, u32 a, u32 b) asm("YS__BTLOBJ__bind_hitmark");
void YS__BTLOBJ__bind_hitmark(u8* o, u32 a, u32 b) {
    if ((void*)YS_BTL(o)->hitmark) _ZN3ryj6EFFECT12fadeout_killEf((void*)YS_BTL(o)->hitmark, 10.0f);
    *(void**)&YS_BTL(o)->hitmark = ryj__PAX__start(a, b, 0, 1, 10000, o);
}
}

// 187818
namespace src15 {
// Battle object death: calls its dead handler unless it is flagged as not able to die.
void _ZN2YS6BTLOBJ4deadEv(u32 a0) asm("_ZN2YS6BTLOBJ4deadEv");
void _ZN2YS6BTLOBJ4deadEv(u32 a0) {
    if ((YS_BTL(a0)->flags_7f8 & 0x0004u) == 0u) {
        u32 t7 = YS_BTL(a0)->vt;
        u32 t6 = *(u32*)((u32)t7 + (s32)(92));
        ((void(*)(u32))(u32)t6)(a0);
    }
}
}

// 187850
namespace src1 {
void YS__BTLOBJ___OVR__dead(BD_VALUE* bd) asm("YS__BTLOBJ___OVR__dead");
void YS__BTLOBJ___OVR__dead(BD_VALUE* bd) { btlobj_dead_stop_all(bd); }
}

// 187868
namespace src10 {
u32 btlobj_dead_stop_all(u32 a0, u32 a1, u32 a2, u32 a3) asm("btlobj_dead_stop_all");
u32 btlobj_dead_stop_all(u32 a0, u32 a1, u32 a2, u32 a3) {
    *(u32*)((u32)(a0) + 2040u) = (u32)(((u32)(((u32)(*(u32*)((u32)(a0) + 2040u)))) | 0x4u));
    return _Z17YS__STOP__end_alljjjj(((u32)(a0) + 1304u), a1, a2, a3);
}
}

// 187890
namespace src7 {
// Battle object system death: unless flagged, tells its unit group an enemy died and runs the death handling.
void _ZN2YS6BTLOBJ8sys_deadEv(u32 a0) asm("_ZN2YS6BTLOBJ8sys_deadEv");
void _ZN2YS6BTLOBJ8sys_deadEv(u32 a0) {
    u32 s0 = a0;
    if ((YS_BTL(a0)->flags_7f8 & 4) != 0) return;
    u32 unit_group_u = YS_BTL(a0)->unit_group_u;
    if (unit_group_u != 0) YS__UNIT_GROUP__dead_enemy(unit_group_u, s0);
    btlobj_dead_stop_all(s0);
}
}

// ==== from src/anon/auto200_999.cpp
namespace src36 {
void YS__ATTACK_CHECK__unhit(u32, u32) asm("YS__ATTACK_CHECK__unhit");
void YS__BTLOBJ__reset_tornado(u32 a0, u32, u32, u32);

}

// 1878e8
namespace src36 {
// Removes the hit record of the tornado the object is caught in, if any.
void YS__BTLOBJ__reset_tornado(u32 a0, u32, u32, u32) asm("_Z25YS__BTLOBJ__reset_tornadojjjj");
void YS__BTLOBJ__reset_tornado(u32 a0, u32, u32, u32) {
    u32 v = (u32)YS_BTL(a0)->tornado_obj;
    if (v == 0) return;
    YS__ATTACK_CHECK__unhit(a0 + 2640, v);
}
}

// ==== from src/anon/batch_w88.cpp
namespace src37 {
s32 _ZN2YS4STOP7is_starEv(u8*) asm("_ZN2YS4STOP7is_starEv");
s32 _ZN4AREA13IsMapJumpExecEv(void) asm("_ZN4AREA13IsMapJumpExecEv");
s32 _Z18YS__MUTEX__is_lockjjjj(u8*, u32) asm("_Z18YS__MUTEX__is_lockjjjj");
extern u8 ys_mutex_2[] asm("ys_mutex_2");


static inline bool Bit187920(u32 x, u32 m) { return (x & m) != 0; }
}

// 187920
namespace src37 {
// Returns whether a battle object is invincible now: any of several flags, its stop state, a
// running map jump or a locked ys_mutex_2.
s32 YS__BTLOBJ___OVR_is_star(u8* p) asm("YS__BTLOBJ___OVR_is_star");
s32 YS__BTLOBJ___OVR_is_star(u8* p) {
    s32 r = 0;
    if (Bit187920(YS_BTL(p)->flags_108, 0x100) || Bit187920(YS_BTL(p)->flags_160, 0x400000) || _ZN2YS4STOP7is_starEv(YS_BTL(p)->stop) ||
        Bit187920(YS_BTL(p)->flags_108, 0x10000000) || Bit187920(YS_BTL(p)->flags_108, 0x80000) || Bit187920(YS_BTL(p)->flags_7f8, 0x10) ||
        Bit187920(YS_BTL(p)->flags_7f8, 0x200) || _ZN4AREA13IsMapJumpExecEv() || _Z18YS__MUTEX__is_lockjjjj(ys_mutex_2, 0))
        r = 1;
    return r;
}
}

// ==== from src/anon/batch_w1668.cpp
namespace src38 {

}

// 1879f0
namespace src38 {
void YS__ACT__TABLE__clear(u32* p) asm("YS__ACT__TABLE__clear");
void YS__ACT__TABLE__clear(u32* p) {
    s32 i = 127;
    do { *p = 0; i--;  p += 8; } while (i >= 0);
}
}

// ==== from src/anon/batch_w66.cpp
namespace src39 {
u8* _Z22YS__ACT__TABLE__searchjjjj(u32, u32) asm("_Z22YS__ACT__TABLE__searchjjjj");
u8* YS__ACT__TABLE__find_free(u32) asm("YS__ACT__TABLE__find_free");

struct S187 { u32 f0; s16 lo; s16 hi; s16 d; u16 v[11]; };

}

// 187a18
namespace src39 {
// Adds or updates an action table entry: finds or allocates it and copies its 11 values.
void YS__ACT__TABLE__add(u32 a, u32 b, s32 c, s32 d, u32* src) asm("YS__ACT__TABLE__add");
void YS__ACT__TABLE__add(u32 a, u32 b, s32 c, s32 d, u32* src) {
    S187* v = (S187*)_Z22YS__ACT__TABLE__searchjjjj(a, b);
    if (!v) {
        v = (S187*)YS__ACT__TABLE__find_free(a);
        v->f0 = b;
    }
    v->d = d;
    v->hi = c >> 16;
    v->lo = c;
    for (s32 i = 0; i < 11; i++) v->v[i] = src[i];
}
}

// ==== from src/anon/batch_w224.cpp
namespace src40 {
extern u32 strcmp(u32, u32) asm("strcmp");
           
u32 YS__ACT__TABLE__search(u32* t, u32 b, u32 c, u32 d) asm("_Z22YS__ACT__TABLE__searchjjjj");
}

// 187ab8
namespace src40 {
// Finds the entry named `b` in a 128-entry action table; returns its address, or 0.
u32 YS__ACT__TABLE__search(u32* t, u32 b, u32 c, u32 d) asm("_Z22YS__ACT__TABLE__searchjjjj");
u32 YS__ACT__TABLE__search(u32* t, u32 b, u32 c, u32 d) {
  u32 r = 0;
  if (t) {
    u32* p = t;
    for (int i = 0; i < 128; i++, p += 8) {
      r = *p;
      if (r && !strcmp(b, r)) { r = (u32)p; goto out; }
    }
    r = 0;
  }
out:
  return r;
}
}

// 187b30
namespace src15 {
// Returns the first free slot of an action table (128 slots), or 0.
u32 YS__ACT__TABLE__find_free(u32 a0) asm("YS__ACT__TABLE__find_free");
u32 YS__ACT__TABLE__find_free(u32 a0) {
    if (a0 == 0u) return 0u;
    u32 p = a0;
    for (s32 i = 0; i < (s32)128; i = i + 1, p = (u32)((s32)p + (32))) {
        if (*(u32*)((u32)p + (s32)0) == 0u) return p;
    }
    return 0u;
}
}

// 187b68
namespace src15 {
// Removes the matching action table entry, if any.
void YS__ACT__TABLE__remove(void) asm("YS__ACT__TABLE__remove");
void YS__ACT__TABLE__remove(void) {
    u32 v0 = _Z22YS__ACT__TABLE__searchjjjj();
    if (v0 != 0u) {
        *(u32*)((u32)v0 + (s32)0) = 0u;
    }
}
}

// ==== from src/anon/batch_w1752_nsa.cpp
namespace src41 {


struct W1752C0 { u8 pad[0x88]; u32 v88; u8 pad2[4]; u8* p90; u32 p94; };
void act_owner_vm_syscallback(W1752C0*, u32, u32*, s32) asm("act_owner_vm_syscallback");
void YS__VM__list_append(u32) asm("YS__VM__list_append");

void w1752_ct0_00187b90(W1752C0* c) asm("_Z17ctarget0_00187b90v");
}

// 187b90
namespace src41 {
// Action: calls the end callback of a running action's script and frees the script.
void w1752_ct0_00187b90(W1752C0* c) asm("_Z17ctarget0_00187b90v");
void w1752_ct0_00187b90(W1752C0* c) {
    if (c->p94) {
        YsActDesc* p = (YsActDesc*)c->p90;
        u32 t = c->v88;
        act_owner_vm_syscallback(c, p->field_a, &t, 1);
        YS__VM__list_append(c->p94);
        c->p94 = 0;
        c->p90 = 0;
    }
}
}

// ==== from src/anon/batch_w1788.cpp
namespace src42 {

struct W1788QEnt { s32* p; s32 flags; };

struct W1788Q { s32 rd; s32 wr; W1788QEnt e[16]; u8 pad[0x98 - 0x88]; s32 busy; };
void* Ts__XEMNAS__Get(s32) asm("Ts__XEMNAS__Get");
void _ZN2YS3ACT4pushEPc(void*, s32) asm("_ZN2YS3ACT4pushEPc");
void YS__ACT__start(W1788Q*, s32*) asm("YS__ACT__start");

}

// 187be8
namespace src42 {
// Starts the next queued action from the 16-entry queue if not busy. Entries with flag 1
// are passed to Xemnas instead and the next one is tried. Returns 1 if an action
// started.
s32 YS__ACT__check_start(W1788Q* q) asm("YS__ACT__check_start");
s32 YS__ACT__check_start(W1788Q* q) {
    s32 r;
    if (q->wr != q->rd) {
        r = 0;
        if (!q->busy) {
            s32 i = q->wr;
            q->wr = (i + 1) % 16;
            W1788QEnt* e = &q->e[i];
            s32 m = e->flags & 1;
            if (m) {
                void* p = Ts__XEMNAS__Get(1);
                if (p) _ZN2YS3ACT4pushEPc((u8*)p + 0x300, *e->p);
                r = YS__ACT__check_start(q);
            } else {
                YS__ACT__start(q, e->p);
                r = 1;
            }
        }
    } else r = 0;
    return r;
}
}

// ==== from src/anon/perm_00187ca0.cpp
namespace src43 {



typedef struct Obj187 Obj187;

struct Obj187
{
  u8 pad0[0x8c];
  s32 x8c;
  u8 pad90[4];
  s32 x94;
  s32 x98;
  u32 x9c;
  s32 xa0;
  u8 padA4[4];
  f32 xa8;
};
extern u32 D_01c60bc0[] asm("D_01c60bc0");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
s32 YS__VM__exec(s32, s32) asm("YS__VM__exec");

void _Z23YS__VM__list_delete_allv(void) asm("_Z23YS__VM__list_delete_allv");
void _Z17ctarget0_00187b90v(Obj187 *) asm("_Z17ctarget0_00187b90v");s32 YS__ACT__check_start(Obj187 *) asm("YS__ACT__check_start");
s32 act_owner_has_battle_flag_40000(Obj187 *) asm("act_owner_has_battle_flag_40000");
s32 YS__ACT__is_damage_motion(Obj187 *) asm("YS__ACT__is_damage_motion");
void YS__ACT__listen(Obj187 *, s32 *) asm("YS__ACT__listen");
s32 func_001886d0(Obj187 *) asm("func_001886d0");

}

// 187ca0
namespace src43 {
// Runs an object's action (ACT) system for one frame: listens for events,
// starts a new action when allowed, and runs the action script.
void YS__ACT__exec(Obj187 *p) asm("YS__ACT__exec");
void YS__ACT__exec(Obj187 *p)
{
  s32 mx = 0;
  if (p->x8c == 0)
  {
    return;
  }
  s32 *q = &p->xa0;
  if ((*q) != 0)
  {
    p->xa8 -= dk_vsync_func_frame_time;
    if (p->xa8 <= 0.0f)
    {
      YS__ACT__listen(p, q);
      p->xa0 = 0;
    }
  }
  D_01c60bc0[0] = (u32) p;
  if (1)
  {
    p->x9c |= 2;
  }
  for (;;)
  {
    if (act_owner_has_battle_flag_40000(p))
    {
      break;
    }
    u32 fl;
    if (YS__ACT__check_start(p) == 0)
    {
      u32 g = *((volatile u32 *) (&p->x9c));
      if (dk_vsync_func_frame_time)
      {
        fl = g;
      }
      else
      {
        fl = g;
      }
      if (!(g & 2))
      {
        break;
      }
    }
    else
    {
      fl = p->x9c;
    }
    p->x9c = fl & (~2);
    if (p->x94 == 0)
    {
      continue;
    }
    if (p->x9c & 4)
    {
      if (!func_001886d0(p))
      {
        break;
      }
      p->x9c &= ~4;
    }
    if (mx < p->x98)
    {
      mx = p->x98;
    }
    if ((mx < 300) && YS__ACT__is_damage_motion(p))
    {
      break;
    }
    if (YS__VM__exec(p->x94, 0) && (!(p->x9c & 2)))
    {
      _Z17ctarget0_00187b90v(p);
      p->x98 = 0;
    }
  }

  D_01c60bc0[0] = 0;
  _Z23YS__VM__list_delete_allv();
}
}

// 187e20
namespace src36 {
// Returns 1 when the action's owner object has the 0x40000 battle flag set (and the
// action is not locked).
u32 act_owner_has_battle_flag_40000(u32 a0) asm("act_owner_has_battle_flag_40000");
u32 act_owner_has_battle_flag_40000(u32 a0) {
    u32 t7 = YS_ACT(a0)->flags_9c;
    t7 = (u32)((u8)(t7 & 1u));
    u32 ret = 0;
    if (t7 == 0u) {
        u32 q = (u32)((YsActOwner*)YS_ACT(a0)->owner)->obj;
        u32 mask = 0x40000;
        ret = (YS_BTL(q)->flags_160 & mask) != 0;
    }
    return ret;
}
}

// ==== from src/anon/batch_w1773.cpp
namespace src44 {


              
struct W1773Tgt { u8 pad[0x154]; s32 kind; u8 pad2[0x588 - 0x158]; u32 flags; };

struct W1773Link { u32 x0; W1773Tgt* t; };

struct W1773Obj { u8 pad[0x88]; W1773Link* l; u8 pad2[0x9c - 0x8c]; u32 off : 1; u32 rest : 31; };

s32 YS__BTLOBJ__is_damage_motion(W1773Tgt*) asm("_Z28YS__BTLOBJ__is_damage_motionjjjj");s32 YS__BTLOBJ__is_reflect_motion(W1773Tgt*) asm("YS__BTLOBJ__is_reflect_motion");

}

// 187e58
namespace src44 {
// Returns whether the battle object's target is in a damage motion.
s32 YS__ACT__is_damage_motion(W1773Obj* a) asm("YS__ACT__is_damage_motion");
s32 YS__ACT__is_damage_motion(W1773Obj* a) {
    if ((u8)a->off) return 0;
    if ((a->l->t->flags & 2) && (YS__BTLOBJ__is_damage_motion(a->l->t) || YS__BTLOBJ__is_reflect_motion(a->l->t))) return 1;
    W1773Tgt* t = a->l->t;
    if (t->flags & 8) return t->kind == 0x32;
    return 0;
}
}

// ==== from src/anon/batch_w2369.cpp
namespace src45 {

struct RingEnt { s32 v; s32 t; };

struct Ring16 { s32 head; s32 tail; RingEnt ent[16]; };
void _ZN9W1637TabAIvE5ClearEv(s32*) asm("_ZN9W1637TabAIvE5ClearEv");

}

// 187ef0
namespace src45 {
// Pushes action `v` onto the end of a 16-entry action ring (ignored when full).
void YS__ACT__queue_push(Ring16* r, s32 v) asm("YS__ACT__queue_push");
void YS__ACT__queue_push(Ring16* r, s32 v) {
    s32 i = r->head;
    s32 c = (i - r->tail + 16) % 16;
    if (c < 15) {
        RingEnt* p = &r->ent[i];
        r->head = (i + 1) % 16;
        RingEnt e;
        e.v = v;
        e.t = 0;
        _ZN9W1637TabAIvE5ClearEv(&e.t);
        *p = e;
    }
}
}

// 187f90
namespace src15 {
// Clears an action's state and its target, unless the action is locked.
void _ZN2YS3ACT5clearEv(u32 a0) asm("_ZN2YS3ACT5clearEv");
void _ZN2YS3ACT5clearEv(u32 a0) {
    u32 t7 = YS_ACT(a0)->flags_9c;
    t7 = (u32)((u8)(t7 & 1u));
    u32 s0 = a0;
    if (t7 == 0u) {
        _Z17ctarget0_00187b90v();
        *(u32*)((u32)s0 + (s32)0) = 0u;
        *(u32*)((u32)s0 + (s32)4) = 0u;
        *(u32*)((u32)s0 + (s32)152) = 0u;
    }
}
}

// ==== from src/anon/batch_w1804_nsa.cpp
namespace src46 {

                                                                              

struct W1804C1 { u8 pad[0x1c]; s32 flags; };

struct W1804C2 { u8 pad[0x484]; W1804C1* p; };

struct W1804C3 { u8 pad[4]; W1804C2* p; };

struct W1804Desc { u16 m0, m2, m4; union { u16 m6; u8 b6; struct { u8 b0:1; } bf; }; u16 m8; u8 pad[0x16-0xa]; u16 m16; };

struct W1804Obj { u8 pad[0x88]; W1804C3* m88; u8 pad2[4]; W1804Desc* m90; s32 m94; s32 m98; s32 m9c; };

struct W1804Loc { W1804C3* p; u32 pad[3]; };
void _Z17ctarget0_00187b90v(W1804Obj*) asm("_Z17ctarget0_00187b90v");
s32 _ZN2YS2VM3dupEiiP8BD_VALUEi(W1804C1*, s32, s32, W1804Loc*, s32) asm("_ZN2YS2VM3dupEiiP8BD_VALUEi");
void act_owner_vm_syscallback(W1804Obj*, s32, W1804Loc*, s32) asm("act_owner_vm_syscallback");

}

// 187fd8
namespace src46 {
// Starts action `d` on the object: duplicates the action's script VM, stores the action
// and its flags, and calls the start callback.
void YS__ACT__start(W1804Obj* o, W1804Desc* d) asm("YS__ACT__start");
void YS__ACT__start(W1804Obj* o, W1804Desc* d)
{
    if (!(o->m88->p->p->flags & 2)) {
    _Z17ctarget0_00187b90v(o);
    W1804Loc l;
    l.p = o->m88; o->m94 = _ZN2YS2VM3dupEiiP8BD_VALUEi(l.p->p->p, 0, d->m8, &l, 1);
    o->m90 = d;
    o->m98 = d->m4;
    o->m9c = 0;
    if (d->m6 & 2) o->m9c = 1;
    if (!(d->b6 & 1)) o->m9c |= 4;
    o->m9c |= 2;
    act_owner_vm_syscallback(o, d->m16, &l, 1);
    }
}
}

// 1880b0
namespace src7 {
// Pushes an action by name: finds it in the action table and starts it, unless actions
// are locked.
void _ZN2YS3ACT4pushEPc(u32 a0, u32 a1) asm("_ZN2YS3ACT4pushEPc");
void _ZN2YS3ACT4pushEPc(u32 a0, u32 a1) {
    u32 s0 = a0;
    if ((YS_ACT(a0)->flags_9c & 1) != 0) return;
    u32 s1 = _Z22YS__ACT__TABLE__searchjjjj(YS_ACT(a0)->table, a1);
    if (s1 == 0) return;
    _ZN2YS3ACT5clearEv(s0);
    YS__ACT__start(s0, s1);
}
}

// 188120
namespace src15 {
// Requests action `a1`: pushes it when it exists in the action table.
void _ZN2YS3ACT7requestEPKc(u32 a0, u32 a1) asm("_ZN2YS3ACT7requestEPKc");
void _ZN2YS3ACT7requestEPKc(u32 a0, u32 a1) {
    u32 s0 = a0;
    u32 s1 = a1;
    u32 v0 = _ZN2YS3ACT8is_existEPKc(a0, a1);
    a0 = s0;
    a1 = s1;
    if (v0 != 0u) {
        _ZN2YS3ACT4pushEPc(a0, a1);
        return;
    }
}
}

// ==== from src/anon/batch_w62.cpp
namespace src47 {


struct Act { u8 pad[140]; u32 f8c; u8 pad2[8]; s32 f98; u32 f9c; };

struct Pri { u16 h0; u16 h2; u16 h4; };
Pri* _Z22YS__ACT__TABLE__searchjjjj(u32) asm("_Z22YS__ACT__TABLE__searchjjjj");
void _ZN2YS3ACT5clearEv(Act*) asm("_ZN2YS3ACT5clearEv");
void YS__ACT__start(Act*, Pri*) asm("YS__ACT__start");

void act_pri_start(Act* a) asm("_ZN2YS3ACT9pri_startEPc");
}

// 188170
namespace src47 {
// Action: starts the action for the current priority entry if it is high enough.
void act_pri_start(Act* a) asm("_ZN2YS3ACT9pri_startEPc");
void act_pri_start(Act* a) {
    u32 m = a->f9c & 1;
    u8 on = m;
    if (on) return;
    Pri* r = _Z22YS__ACT__TABLE__searchjjjj(a->f8c);
    if (!r) return;
    if (r->h4 < a->f98) return;
    _ZN2YS3ACT5clearEv(a);
    YS__ACT__start(a, r);
}
}

// 1881f8
namespace src7 {
// Queues the battle action with the given id for the object, unless its action queue is locked.
void YS__ACT__push(u32 a0, u32 a1) asm("YS__ACT__push");
void YS__ACT__push(u32 a0, u32 a1) {
    u32 s0 = a0;
    if ((YS_ACT(a0)->flags_9c & 1) != 0) return;
    u32 v0 = _Z22YS__ACT__TABLE__searchjjjj(YS_ACT(a0)->table, a1);
    if (v0 == 0) return;
    YS__ACT__queue_push(s0, v0);
}
}

// 188250
namespace src7 {
// Pushes action `a1` on the action stack and marks the slot just before the read
// position (in the 16-entry ring) as a child action.
void YS__ACT__child_push(u32 a0, u32 a1) asm("YS__ACT__child_push");
void YS__ACT__child_push(u32 a0, u32 a1) {
    u32 s0 = a0;
    YS__ACT__push(s0, a1);

    s32 t15 = YS_ACT(s0)->rd;
    s32 t14 = t15 + 15;
    s32 t13 = 0;
    if (t14 < 0) t13 = 1;
    t15 = t15 + 30;
    if (t13 == 0) t15 = t14;
    t15 = (t15 >> 4) << 4;
    t14 = t14 - t15;

    u32 p = s0 + ((u32)t14 << 3);
    YS_ACT(s0)->ent[t14].flags |= 1;
}
}

// ==== from src/anon/batch_w53.cpp
namespace src48 {

struct Pair { u32 a; u32 b; };

void ctarget0_00187b90(u8*) asm("_Z17ctarget0_00187b90v");u32 _Z22YS__ACT__TABLE__searchjjjj(u32) asm("_Z22YS__ACT__TABLE__searchjjjj");
void _ZN9W1637TabAIvE5ClearEv(u32*) asm("_ZN9W1637TabAIvE5ClearEv");

}

// 1882a8
namespace src48 {
// Pushes the next action chosen from the object's action table to the front of its
// 16-entry action queue.
void YS__ACT__queue_push_front(u8* p) asm("YS__ACT__queue_push_front");
void YS__ACT__queue_push_front(u8* p) {
    u32 v = _Z22YS__ACT__TABLE__searchjjjj(YS_ACT(p)->table);
    if (v) {
        ctarget0_00187b90(p);
        Pair t;
        t.a = v;
        t.b = 0;
        YS_ACT(p)->wr = (YS_ACT(p)->wr + 15) % 16;
        Pair* e = (Pair*)YS_ACT(p)->ent + YS_ACT(p)->wr;
        _ZN9W1637TabAIvE5ClearEv(&t.b);
        *e = t;
        YS_ACT(p)->field_98 = 0;
    }
}
}

// ==== from src/anon/batch_w52.cpp
namespace src49 {
u32 act_owner_vm_syscallback(u8*, u32, u32*, u32) asm("act_owner_vm_syscallback");

}

// 188340
namespace src49 {
// Runs action callback `i` of an object's action script with the given arguments (the
// owner by default).
u32 YS__ACT__callback(u8* p, s32 i, u32* a2, u32 a3) asm("YS__ACT__callback");
u32 YS__ACT__callback(u8* p, s32 i, u32* a2, u32 a3) {
    u8* t = YS_ACT(p)->desc;
    if (!t) return 0;
    if (YS_ACT(p)->flags_9c & 4) return 0;
    u32 owner;
    if (!a2) {
        owner = (u32)YS_ACT(p)->owner;
        a2 = &owner;
        a3 = 1;
    }
    return act_owner_vm_syscallback(p, (&((YsActDesc*)t)->field_a)[i], a2, a3);
}
}

// ==== from src/anon/batch_w12.cpp
namespace src50 {
void YS__VM__syscallback(void*, void*, void*, void*, s32) asm("YS__VM__syscallback");

}

// 188398
namespace src50 {
// Action: calls a script callback on the owner's script; returns 1 if it was called.
s32 act_owner_vm_syscallback(u8* o, void* a, void* b, void* c) asm("act_owner_vm_syscallback");
s32 act_owner_vm_syscallback(u8* o, void* a, void* b, void* c) {
    void* w;
    YsActOwner* x = (YsActOwner*)YS_ACT(o)->owner;
    w = (void*)YS_BTL(x->obj)->vm_p;
    if (w) {
        if (a) { YS__VM__syscallback(w, a, b, c, 0); return 1; }
    }
    return 0;
}
}

// ==== from src/anon/tiny_jal_wrappers.cpp
namespace src51 {
u32 _Z22YS__ACT__TABLE__searchjjjj(u32, u32, u32, u32) asm("_Z22YS__ACT__TABLE__searchjjjj");

}

// 1883d8
namespace src51 {
// Returns whether the battle object's action table has an action with the given name.
u32 _ZN2YS3ACT8is_existEPKc(u32 a0, u32 a1, u32 a2, u32 a3) asm("_ZN2YS3ACT8is_existEPKc");
u32 _ZN2YS3ACT8is_existEPKc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r4 = YS_ACT(r4)->table;
    r2 = _Z22YS__ACT__TABLE__searchjjjj(r4, r5, r6, r7);
    r2 = ((u32)0u < (u32)r2);
    return r2;
}
}

// 1883f8
namespace src3 {
// Sends a damage callback to an act with its owner and a value.
void YS__ACT__damage(u8* p, u32 a) asm("YS__ACT__damage");
void YS__ACT__damage(u8* p, u32 a) {
    ys_act_damage_args[0] = (u32)YS_ACT(p)->owner;
    ys_act_damage_args[1] = a;
    YS__ACT__callback(p, 3, ys_act_damage_args, 2);
}
}

// ==== from src/anon/batch_w13.cpp
namespace src52 {
void YS__ACT__callback(void*, s32, void*, s32) asm("YS__ACT__callback");
extern u32 ys_act_reflect_args[3] asm("ys_act_reflect_args");

}

// 188430
namespace src52 {
// Battle action reflect: runs the action's reflect callback with its owner and the two arguments.
void YS__ACT__reflect(u8* p, u32 a1, u32 a2) asm("YS__ACT__reflect");
void YS__ACT__reflect(u8* p, u32 a1, u32 a2) {
    u32* t = ys_act_reflect_args;
    t[0] = (u32)YS_ACT(p)->owner;
    t[1] = a1;
    t[2] = a2;
    YS__ACT__callback(p, 7, t, 3);
}
}

// ==== from src/anon/batch_w1726.cpp
namespace src53 {
void act_shout_list_add(void*, void*) asm("act_shout_list_add");

}

// 188470
namespace src53 {
void ys_act_add_shout(void* a, void* b) asm("ys_act_add_shout");
void ys_act_add_shout(void* a, void* b) { act_shout_list_add(b, (void*)YS_ACT(a)->owner); }
}

// ==== from src/anon/batch_w1670.cpp
namespace src54 {

struct E12_1c608c0 { s32 a; s32 b; f32 c; };
extern E12_1c608c0 ys_act_shout_list[64] asm("ys_act_shout_list");

}

// 188490
namespace src54 {
// Adds a shout (voice line) to the first free slot of the 64-entry list.
void act_shout_list_add(s32 a, s32 b, f32 c) asm("act_shout_list_add");
void act_shout_list_add(s32 a, s32 b, f32 c) {
    s32 i = 0;
    E12_1c608c0* e = ys_act_shout_list;
    do {
        if (e->a == 0) { e->a = a; e->b = b; e->c = c; return; }
        i++; e++;
    } while (i < 64);
}
}

// ==== from src/anon/batch_w56.cpp
namespace src55 {


           
union U188 { u16 h; u32 w; };
extern u32 D_01c60be0[] asm("D_01c60be0");
u8* _Z22YS__ACT__TABLE__searchjjjj(void*, u32) asm("_Z22YS__ACT__TABLE__searchjjjj");
void act_owner_vm_syscallback(u8*, u16, u32*, s32) asm("act_owner_vm_syscallback");

}

// 1884d0
namespace src55 {
// Passes an incoming action signal to the owner's script callback when the action table
// has an entry for that signal id.
void YS__ACT__listen(u8* a, u32* b) asm("YS__ACT__listen");
void YS__ACT__listen(u8* a, u32* b)
{
    void* q = (void*)YS_ACT(a)->table;
    if (!q) return;
    u8* r = _Z22YS__ACT__TABLE__searchjjjj(q, b[0]);
    if (!r) return;
    D_01c60be0[0] = (u32)YS_ACT(a)->owner;
    D_01c60be0[1] = b[1];
    act_owner_vm_syscallback(a, ((YsActTableEnt*)r)->field_14.h, D_01c60be0, 2);
}
}

// ==== from src/anon/batch_w100.cpp
namespace src56 {
}
namespace w100_a11 { 
struct E11 { u32 a; u32 b; f32 t; }; }
namespace src56 {
}
namespace w100_a11 { extern E11 ys_act_shout_list[64] asm("ys_act_shout_list"); }
namespace src56 {
}
namespace w100_a11 { extern u32 rand_state asm("rand_state"); }
namespace src56 {
}
namespace w100_a11 { u8* YS__OBJ__Each(u8*) asm("YS__OBJ__Each"); }
namespace src56 {
}
namespace w100_a11 { void YS__ACT__listen(u8*, E11*) asm("YS__ACT__listen"); }
namespace src56 {

}

