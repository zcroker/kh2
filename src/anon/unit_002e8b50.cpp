/*
 * System overview: script "traps" (functions the event/AI scripts call) in the Ts:: code.
 * What it does in the game: about 19 trap functions for starting attacks, flares, party member
 *   actions and Trinity shots; some return a pointer to one static work vector (0x1e2bf90).
 * Notes: the 128-bit copies are inline asm as in the original (see src/sugi/flare.cpp); gcc's
 *   soft-float double routines are called for a few computations; the object types passed to some
 *   traps (func_002e8c80, func_002e8c90, func_002e9148) are not known yet.
 * Globals: ys_attack_hitmark_pos_a (probably a trap table or constant block).
 */
#include "../common/types.h"
#include "../yasui/libys/friend_obj.h"

// Ts traps (0x2e8b50-0x2e9248): script traps for attacks, flares, friends and Trinity shots, with
// one static work vector (0x1e2bf90) that some traps return a pointer to. The 128-bit lq/sq
// copies are inline asm, as in the original (see src/sugi/flare.cpp).

// gcc's soft-float double libcalls; the routines live in the game.
asm("dptofp = __truncdfsf2");

struct VEC {
    f32 x, y, z, w;
    VEC() {}
    ~VEC() {}
    VEC(const VEC& o) {
        asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory");
    }
    VEC& operator=(const VEC& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));

struct OBJ {
    u32 f0;
    void* f4;
};

// Objects passed by pointer to the trap func_002e8c80 / func_002e8c90 (type not known).
struct TsTrapTarget {
    u8 pad_0x0[0x30];
    void* field_30;  // 0x30 (set to a script object's f4)
    u8 pad_0x34[0x8];
    s32 field_3c;    // 0x3c
};
typedef char check_TsTrapTarget_field_30[(offsetof(TsTrapTarget, field_30) == 0x30) ? 1 : -1];
typedef char check_TsTrapTarget_field_3c[(offsetof(TsTrapTarget, field_3c) == 0x3c) ? 1 : -1];

// Object passed by pointer to the trap func_002e9148 (type not known).
struct TsTrapTarget14 {
    u8 pad_0x0[0x14];
    f32 field_14;    // 0x14
};
typedef char check_TsTrapTarget14_field_14[(offsetof(TsTrapTarget14, field_14) == 0x14) ? 1 : -1];

struct HIT {
    u32 f0;
    u32 f4;
    f32 f8;
    s32 n;
    VEC pos;
};

static VEC ts_trap_result_vector;

extern VEC ys_attack_hitmark_pos_a;

extern "C" {
void YS__ENEMY__StopStartAll(void*);
void Ts__FLARE__Free(void*);
void Ts__FLARE__set_pos(void*, VEC);
void Ts__FLARE__set_radius(u32, f32, f32);
s32 Ts__FLARE__Alloc(void);
void* YS__OBJ__get_pos(void*);
void YS__COLLISION__set(HIT*, void*, void*);
f32 kn__Friend__getFieldBf0(void*);
s32 kn_friend_exchange_cf4(void*, s32);
s32 kn__Friend__callFromScript(void*, s32);
void kn__Friend__disableSystemWishDir(void*);
void kn__Friend__enableSystemWishDir(void*);
s32 YS__LIMIT__GetExecCommand(void);
s32 Ts__TRINITY_SHOT_OBJ__Start(void*, s32, VEC, VEC);
double sqrt(double);  // sqrt
}
void* EachCollision(void*, s32, void*) asm("_ZN2YS3OBJ14each_collisionEiPKNS_14COLLISION_ELEME");
void YS__OBJ__StopEndAll(void*) asm("_Z19YS__OBJ__StopEndAlljjjj");
void Ts__ACTION_LIMIT_HOVER__SetSpec(void*) asm("_Z31Ts__ACTION_LIMIT_HOVER__SetSpecjjjj");
void Ts__TRINITY_SHOT_OBJ__Ensure(void) asm("_Z28Ts__TRINITY_SHOT_OBJ__Ensurejjjj");
s32 kn__Friend__updateTarget(void*, s32) asm("_Z24kn__Friend__updateTargetjjjj");
s32 Ts__SUMMON_ENEMY__Get(void*) asm("_Z21Ts__SUMMON_ENEMY__Getjjjj");
s32 Friend_getToScript(void*) asm("_ZN2kn6Friend11getToScriptEv");
s32 SUMMON_GetMode(void) asm("_ZN2YS6SUMMON7GetModeEv");
s32 LIMIT_reset_hit_counter(void*) asm("_ZN2YS5LIMIT17reset_hit_counterEv");

namespace Ts {
class FLARE {
public:
    static void Init();
    static s32 IsEmpty();
};
class TRINITY_SHOT_OBJ {
public:
    static void Init();
};
}

extern "C" void func_002e8b50(BD_VALUE* bd) {
    YS__ENEMY__StopStartAll(bd[0].p);
}

namespace Ts {

void trap_attack_hit_mark_pos(BD_VALUE* bd) {
    YS__OBJ__StopEndAll(bd[0].p);
}

}  // namespace Ts

extern "C" void func_002e8b80(BD_VALUE* bd) {
    const VEC& s = ys_attack_hitmark_pos_a;
    ts_trap_result_vector = s;
    bd[0].p = &ts_trap_result_vector;
}

extern "C" void func_002e8ba8(BD_VALUE* bd) {
    *(VEC*)((u8*)bd[0].p + 304) = *(VEC*)bd[1].p;
}

namespace Ts {

void trap_attack_set_reaction_offset(BD_VALUE*) {
    FLARE::Init();
}

}  // namespace Ts

extern "C" void func_002e8be8(BD_VALUE* bd) {
    bd[0].i = Ts__FLARE__Alloc();
}

namespace Ts {

void trap_flare_free(BD_VALUE* bd) {
    Ts__FLARE__Free(bd[0].p);
}

}  // namespace Ts

extern "C" void Ts__trap_flare_set_pos(BD_VALUE* bd) {
    Ts__FLARE__set_pos(bd[0].p, *(VEC*)bd[1].p);
}

extern "C" void Ts__trap_flare_set_radius(BD_VALUE* bd) {
    Ts__FLARE__set_radius(bd[0].u, bd[1].f, bd[2].f);
}

extern "C" void func_002e8c80(BD_VALUE* bd) {
    ((TsTrapTarget*)bd[0].p)->field_3c = bd[1].i;
}

extern "C" void func_002e8c90(BD_VALUE* bd) {
    ((TsTrapTarget*)bd[0].p)->field_30 = ((OBJ*)bd[1].p)->f4;
}

extern "C" void Ts__trap_flare_get_pos(BD_VALUE* bd) {
    VEC t(*(VEC*)bd[0].p);
    ts_trap_result_vector = t;
    bd[0].p = &ts_trap_result_vector;
}

namespace Ts {

void trap_flare_is_empty(BD_VALUE* bd) {
    bd[0].i = FLARE::IsEmpty();
}

}  // namespace Ts

extern "C" void Ts__trap_limit_aladdin_exclamation_mark_pos(BD_VALUE* bd) {
    HIT h;
    void* nd;
    void* e = ((OBJ*)bd[0].p)->f4;
    h.n = 0;
    nd = EachCollision(e, 0, 0);
    if (nd || (nd = EachCollision(e, 1, 0)) != 0) {
        YS__COLLISION__set(&h, e, nd);
        ts_trap_result_vector = h.pos;
        ts_trap_result_vector.y -= h.f8 + 30.0f;
    } else {
        ts_trap_result_vector = *(VEC*)YS__OBJ__get_pos(e);
    }
    bd[0].p = &ts_trap_result_vector;
}

extern "C" void func_002e8de8(BD_VALUE* bd) {
    f32 b = bd[0].f + bd[0].f;
    f32 a = bd[1].f;
    f32 c = (bd[2].f - bd[3].f) * -2.0;
    if (c < 0.0) {
        if (a != 0.0f) {
            f32 d = b * b - a * c * 4.0f;
            if (0.0f < d) {
                f32 s = sqrt(d);
                f32 t1 = (s - b) / a;
                f32 t2 = (-b - s) / a;
                if (t2 < t1) {
                    t1 = bd[0].f + bd[1].f * t2;
                } else {
                    t1 = bd[0].f + bd[1].f * t1;
                }
                bd[0].f = t1;
            }
        }
    }
}

extern "C" void func_002e8f08(BD_VALUE* bd) {
    bd[0].f = kn__Friend__getFieldBf0(((OBJ*)bd[0].p)->f4);
}

extern "C" void func_002e8f38(BD_VALUE* bd) {
    YsFriendSub* p = ((YsObj*)((OBJ*)bd[0].p)->f4)->ctl_friend;
    s32 r = -1;
    if (p) r = p->field_4;
    bd[0].i = r;
}

namespace Ts {

void trap_friend_get_current_action(BD_VALUE* bd) {
    bd[0].i = kn_friend_exchange_cf4(((OBJ*)bd[0].p)->f4, bd[1].i);
}

void trap_friend_get_main_status(BD_VALUE* bd) {
    bd[0].i = Friend_getToScript(((OBJ*)bd[0].p)->f4);
}

void trap_friend_update_target(BD_VALUE* bd) {
    bd[0].i = kn__Friend__updateTarget(((OBJ*)bd[0].p)->f4, bd[1].i != 0);
}

void trap_obj_limit_hover_set_spec(BD_VALUE* bd) {
    Ts__ACTION_LIMIT_HOVER__SetSpec(bd[0].p);
}

void trap_trinity_shot_init(BD_VALUE*) {
    TRINITY_SHOT_OBJ::Init();
}

}  // namespace Ts

extern "C" void func_002e9028(BD_VALUE* bd) {
    bd[0].i = Ts__TRINITY_SHOT_OBJ__Start(((OBJ*)bd[0].p)->f4, bd[1].i, *(VEC*)bd[2].p, *(VEC*)bd[3].p);
}

namespace Ts {

void trap_trinity_shot_ensure(BD_VALUE*) {
    Ts__TRINITY_SHOT_OBJ__Ensure();
}

}  // namespace Ts

struct OBJ84 {
    u8 pad[84];
    u8 f84;
};

extern "C" void func_002e9098(BD_VALUE* bd) {
    OBJ84* o = (OBJ84*)bd[0].p;
    s32 v = bd[1].i;
    o->f84 = v;
}

namespace Ts {

void trap_friend_disable_system_wishdir(BD_VALUE* bd) {
    kn__Friend__disableSystemWishDir(((OBJ*)bd[0].p)->f4);
}

}  // namespace Ts

extern "C" void func_002e90c8(BD_VALUE* bd) {
    kn__Friend__enableSystemWishDir(((OBJ*)bd[0].p)->f4);
}

extern "C" void func_002e90e8(BD_VALUE* bd) {
    bd[0].i = kn__Friend__callFromScript(((OBJ*)bd[0].p)->f4, bd[1].i);
}

namespace Ts {

void trap_friend_call(BD_VALUE* bd) {
    bd[0].i = YS__LIMIT__GetExecCommand();
}

}  // namespace Ts

extern "C" void func_002e9148(BD_VALUE* bd) {
    ((TsTrapTarget14*)bd[0].p)->field_14 = bd[1].f;
}

namespace Ts {

void trap_enemy_summon_entry(BD_VALUE* bd) {
    bd[0].i = Ts__SUMMON_ENEMY__Get(((OBJ*)bd[0].p)->f4);
}

}  // namespace Ts

extern "C" void func_002e9188(BD_VALUE* bd) {
    *(void**)((u8*)bd[0].p + 276) = ((OBJ*)bd[1].p)->f4;
}

namespace Ts {

void trap_attack_set_rc_owner(BD_VALUE* bd) {
    bd[0].i = (SUMMON_GetMode() != 0);
}

void trap_limit_reset_hit_counter(BD_VALUE* bd) {
    bd[0].i = LIMIT_reset_hit_counter(bd[0].p);
}

}  // namespace Ts
