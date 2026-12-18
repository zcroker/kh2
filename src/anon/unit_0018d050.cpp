/*
 * System overview: attack objects and hit checking.
 * What it does in the game: every hit box of a swing, spell or enemy attack is a YS::ATTACK; this
 * code creates and replaces them, moves them, checks hits against objects and the map, handles
 * guard and reflect, adds hit marks and assigns attack ids so one attack hits a target only once.
 * Main classes: YS::ATTACK (Init, ExecTask, Each/EachMagic, Replace, strike/force_strike, is_guard,
 * check_bg_hit/hit_bg, SetHitmarkPos, get_pos/get_dir, set_team); YS::ATTACK_CHECK (NewAttackId/
 * FreeAttackId, hit/unhit/is_hit, Exec); YS::ATTACK_WORK and YS::ATTACK_WORK_MANAGER (add, check,
 * check_reflect, hitmark, draw_refmark); YS::ATTACK_OBJ::Exec.
 * Globals: the attack lists near 0x34eef0/0x34ef00.
 * Connections: YS::BTLOBJ targets, trap callbacks, YS::COLLISION; damage is handled by YS::DAMAGE.
 */
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../tozawa/menu_sound.hpp"
#include "unit_0018d050_structs.hpp"

// 0018d050 (from src/anon/batch_w296.cpp)
namespace n0018d050 {
extern u8 ys_attack_vtable[] asm("ys_attack_vtable");
extern u8* ys_player asm("ys_player");
s32 YS__ATTACK_CHECK__NewAttackId(void) asm("YS__ATTACK_CHECK__NewAttackId");
s32 func_001c0090(void) asm("func_001c0090");
u8* func_0019fe90(s32, s32) asm("func_0019fe90");
void YS__ATTACK_CHECK__ATTACK_CHECK(void*, s32) asm("YS__ATTACK_CHECK__ATTACK_CHECK");
void YS__ATTACK__set_team(void*, u32) asm("YS__ATTACK__set_team");
s32 YS__LIMIT__GetPax(void) asm("YS__LIMIT__GetPax");
typedef YsAttack W296Obj;
struct W296List { W296Obj* head; W296Obj* tail; };
extern W296List D_list asm("ys_attack_list");
// Constructor of an attack object (a hit box): gives it a new attack id, builds the hit
// check, sets its team and the Limit PAX effect.
void YS__ATTACK__ctor_base(W296Obj* o, u8* a1, u8* a2, s32 a3, s32 a4, s32 a5, s32 a6) asm("YS__ATTACK__ctor_base");
void YS__ATTACK__ctor_base(W296Obj* o, u8* a1, u8* a2, s32 a3, s32 a4, s32 a5, s32 a6) {
    s32 v;
    *(u32*)&o->flags = 0;
    o->field_10 = (YsAtkBtlObj*)a2;
    o->vt = ys_attack_vtable;
    o->owner = (YsAtkBtlObj*)a1;
    o->attacker = (YsAtkBtlObj*)a1;
    o->field_14 = a3;
    o->field_18 = a4;
    o->attack_id = a5 >= 0 ? a5 : YS__ATTACK_CHECK__NewAttackId();
    o->effect_list = a1 ? (u32*)(a1 + 128) : 0;
    o->info = (YsAtkInfo*)func_0019fe90(a3, a4);
    YS__ATTACK_CHECK__ATTACK_CHECK(o->check, 0);
    o->hit_obj = a1;
    o->field_84 = 0;
    o->hit_trap_ref = 0;
    o->field_98 = 0;
    o->field_a4 = 0;
    if (a5 >= 0) o->flags |= 0x400;
    if (o->info->team == 0 && o->attacker != 0) {
        YS__ATTACK__set_team(o, o->attacker->team);
    } else {
        if (o->info->team == 1) o->attacker = (YsAtkBtlObj*)ys_player;
        YS__ATTACK__set_team(o, o->info->team);
    }
    if (o->info->flags_12 & 2) {
        o->effect_list = (u32*)YS__LIMIT__GetPax();
    } else if (o->info->flags_12 & 8) {
        o->effect_list = (u32*)(o->attacker->field_23c + 128);
    }
    o->combo_group = o->info->combo_group ? o->info->combo_group : (a6 >= 0 ? a6 : func_001c0090());
    if (o->owner) o->owner->ref_count++;
    if (o->field_10) o->field_10->ref_count++;
    if (D_list.tail == 0) {
        D_list.tail = o;
        D_list.head = o;
        o->next = 0;
    } else {
        D_list.tail->next = o;
        o->next = 0;
        D_list.tail = o;
    }
}
} // n0018d050

// 0018d238 (from src/anon/batch_w296.cpp)
namespace n0018d238 {
extern u8 ys_attack_vtable[] asm("ys_attack_vtable");
extern u8* ys_player asm("ys_player");
s32 YS__ATTACK_CHECK__NewAttackId(void) asm("YS__ATTACK_CHECK__NewAttackId");
s32 func_001c0090(void) asm("func_001c0090");
u8* func_0019fe90(s32, s32) asm("func_0019fe90");
void YS__ATTACK_CHECK__ATTACK_CHECK(void*, s32) asm("YS__ATTACK_CHECK__ATTACK_CHECK");
void YS__ATTACK__set_team(void*, u32) asm("YS__ATTACK__set_team");
s32 YS__LIMIT__GetPax(void) asm("YS__LIMIT__GetPax");
typedef YsAttack W296Obj;
struct W296List { W296Obj* head; W296Obj* tail; };
extern W296List D_list asm("ys_attack_list");
// Second constructor copy of an attack object; does the same as YS__ATTACK__ctor_base
// (gcc emits one per constructor kind).
void YS__ATTACK__ATTACK_2(W296Obj* o, u8* a1, u8* a2, s32 a3, s32 a4, s32 a5, s32 a6) asm("YS__ATTACK__ATTACK_2");
void YS__ATTACK__ATTACK_2(W296Obj* o, u8* a1, u8* a2, s32 a3, s32 a4, s32 a5, s32 a6) {
    s32 v;
    *(u32*)&o->flags = 0;
    o->field_10 = (YsAtkBtlObj*)a2;
    o->vt = ys_attack_vtable;
    o->owner = (YsAtkBtlObj*)a1;
    o->attacker = (YsAtkBtlObj*)a1;
    o->field_14 = a3;
    o->field_18 = a4;
    o->attack_id = a5 >= 0 ? a5 : YS__ATTACK_CHECK__NewAttackId();
    o->effect_list = a1 ? (u32*)(a1 + 128) : 0;
    o->info = (YsAtkInfo*)func_0019fe90(a3, a4);
    YS__ATTACK_CHECK__ATTACK_CHECK(o->check, 0);
    o->hit_obj = a1;
    o->field_84 = 0;
    o->hit_trap_ref = 0;
    o->field_98 = 0;
    o->field_a4 = 0;
    if (a5 >= 0) o->flags |= 0x400;
    if (o->info->team == 0 && o->attacker != 0) {
        YS__ATTACK__set_team(o, o->attacker->team);
    } else {
        if (o->info->team == 1) o->attacker = (YsAtkBtlObj*)ys_player;
        YS__ATTACK__set_team(o, o->info->team);
    }
    if (o->info->flags_12 & 2) {
        o->effect_list = (u32*)YS__LIMIT__GetPax();
    } else if (o->info->flags_12 & 8) {
        o->effect_list = (u32*)(o->attacker->field_23c + 128);
    }
    o->combo_group = o->info->combo_group ? o->info->combo_group : (a6 >= 0 ? a6 : func_001c0090());
    if (o->owner) o->owner->ref_count++;
    if (o->field_10) o->field_10->ref_count++;
    if (D_list.tail == 0) {
        D_list.tail = o;
        D_list.head = o;
        o->next = 0;
    } else {
        D_list.tail->next = o;
        o->next = 0;
        D_list.tail = o;
    }
}
} // n0018d238

// 0018d420 (from src/anon/batch_w81.cpp)
namespace n0018d420 {
struct NoTail81 { ~NoTail81() {} };
typedef YsAttack Node18d;
struct List18d { Node18d* head; Node18d* tail; };
extern List18d ys_attack_list asm("ys_attack_list");
extern u8 ys_attack_vtable[] asm("ys_attack_vtable");
void YS__ATTACK__refresh(Node18d*) asm("YS__ATTACK__refresh");
void YS__ATTACK_CHECK__FreeAttackId(u32) asm("YS__ATTACK_CHECK__FreeAttackId");
void YS__ATTACK_CHECK__dtor(u8*) asm("YS__ATTACK_CHECK__dtor");
// Base destructor of an attack: drops the owner references, unlinks it from the attack list,
// refreshes it and frees its attack id (unless flag 0x400 is set) and destroys its hit check.
void YS__ATTACK__dtor_base(Node18d* o) asm("YS__ATTACK__dtor_base");
void YS__ATTACK__dtor_base(Node18d* o) {
    NoTail81 nt;
    o->vt = ys_attack_vtable;
    if (o->owner) o->owner->ref_count--;
    if (o->field_10) o->field_10->ref_count--;
    Node18d* prev;
    if (o == ys_attack_list.head) {
        prev = 0;
        ys_attack_list.head = o->next;
    } else {
        Node18d* c = ys_attack_list.head->next;
        prev = ys_attack_list.head;
        if (c != o) {
            Node18d* n;
            do { n = c->next; prev = c; c = n; } while (n != o);
        }
        prev->next = o->next;
    }
    if (o == ys_attack_list.tail) ys_attack_list.tail = prev;
    o->next = 0;
    if (!(o->flags & 0x400)) {
        YS__ATTACK__refresh(o);
        YS__ATTACK_CHECK__FreeAttackId(o->attack_id);
    }
    YS__ATTACK_CHECK__dtor(o->check);
}
} // n0018d420

// 0018d500 (never written before)
namespace n0018d500 {
extern u8 ys_attack_vtable asm("ys_attack_vtable");
extern u8 ys_attack_list asm("ys_attack_list");
void list_unlink_off192(void*, void*) asm("list_unlink_off192");
void YS__ATTACK__refresh(void*) asm("YS__ATTACK__refresh");
void YS__ATTACK_CHECK__FreeAttackId(u32) asm("YS__ATTACK_CHECK__FreeAttackId");
void YS__ATTACK_CHECK__dtor(u8*) asm("YS__ATTACK_CHECK__dtor");
void func_0018d500(YsAttack* p) asm("func_0018d500");
struct NoTail { ~NoTail() {} };
// Attack destructor: drops the references to its owner objects, unlinks it, refreshes
// the hit list, frees its attack id and its hit check.
void func_0018d500(YsAttack* p) {
    NoTail nt;
    p->vt = &ys_attack_vtable;
    YsAtkBtlObj* o = p->owner;
    if (o) o->ref_count--;
    o = p->field_10;
    if (o) o->ref_count--;
    list_unlink_off192(&ys_attack_list, p);
    if (!(p->flags & 0x400)) {
        YS__ATTACK__refresh(p);
        YS__ATTACK_CHECK__FreeAttackId(p->attack_id);
    }
    YS__ATTACK_CHECK__dtor(p->check);
}
} // n0018d500

// 0018d590 (from src/anon/batch_w65.cpp)
namespace n0018d590 {
void func_00105110(void*) asm("func_00105110");
extern u8 ys_attack_vtable[] asm("ys_attack_vtable");
extern u8 ys_attack_list[] asm("ys_attack_list");
void list_unlink_off192(void*, void*) asm("list_unlink_off192");
void YS__ATTACK__refresh(void*) asm("YS__ATTACK__refresh");
void YS__ATTACK_CHECK__FreeAttackId(u32) asm("YS__ATTACK_CHECK__FreeAttackId");
void YS__ATTACK_CHECK__dtor(void*) asm("YS__ATTACK_CHECK__dtor");
// Attack destructor: drops its owner/target references, unlinks it from the attack list
// and frees its attack id.
void YS__ATTACK__dtor(YsAttack* p) asm("YS__ATTACK__dtor");
void YS__ATTACK__dtor(YsAttack* p) {
    p->vt = ys_attack_vtable;
    if (p->owner) p->owner->ref_count--;
    if (p->field_10) p->field_10->ref_count--;
    list_unlink_off192(ys_attack_list, p);
    if (!(p->flags & 0x400)) {
        YS__ATTACK__refresh(p);
        YS__ATTACK_CHECK__FreeAttackId(p->attack_id);
    }
    YS__ATTACK_CHECK__dtor(p->check);
    func_00105110(p);
}
} // n0018d590

// 0018d620 (from src/anon/batch_w1578_g.cpp)
namespace n0018d620 {
struct W1578Elem {
    u8 pad[0x1c];
    s32 x1c;
    u8 pad2[0x10];
    W1578Elem() { x1c = 0; }
    ~W1578Elem() {}
} __attribute__((aligned(16)));
void* W1578_AREA_Alloc(u32) asm("_ZN4AREA5AllocEj");
void W1578_AREA_Free(void*) asm("_ZN4AREA4FreeEPv");
struct W1578Cont {
    s32 n;
    W1578Elem e[256];
    W1578Cont() : n(0) {}
    ~W1578Cont() {}
    static void* operator new(unsigned int s) { return W1578_AREA_Alloc(s); }
    static void operator delete(void* p) { W1578_AREA_Free(p); }
};
struct W1578Obj {
    virtual ~W1578Obj();
    virtual void v2();
    virtual void v3();
    virtual void v4(W1578Cont*);
    u32 flags;
    u8 pad[0xc0 - 8];
    W1578Obj* next;
};
void YS__HITMARK__Exec(void) asm("YS__HITMARK__Exec");
void YS__ATTACK_CHECK__Exec(void) asm("YS__ATTACK_CHECK__Exec");
void YS__ATTACK_OBJ__Exec(void) asm("YS__ATTACK_OBJ__Exec");
void YS__ATTACK_WORK_MANAGER__check(W1578Cont*) asm("YS__ATTACK_WORK_MANAGER__check");
extern W1578Obj* ys_attack_list asm("ys_attack_list");
// Attack system task: runs hit marks, attack checks and attack objects, then deletes
// finished attacks (flag 0x800) and updates the rest with a shared context, which the
// work manager checks.
void YS__ATTACK__ExecTask(void) asm("YS__ATTACK__ExecTask");
void YS__ATTACK__ExecTask(void) {
    YS__HITMARK__Exec();
    YS__ATTACK_CHECK__Exec();
    YS__ATTACK_OBJ__Exec();
    W1578Cont* c = new W1578Cont;
    W1578Obj* o = ys_attack_list;
    while (o) {
        W1578Obj* nx = o->next;
        if (o->flags & 0x800) {
            delete o;
        } else {
            o->v4(c);
        }
        o = nx;
    }
    YS__ATTACK_WORK_MANAGER__check(c);
    delete c;
}
} // n0018d620

// 0018d738 (from src/anon/batch_w24.cpp)
namespace n0018d738 {
struct W2 { u32 a; u32 b; };
void YS__ATTACK_CHECK__Init(void) asm("YS__ATTACK_CHECK__Init");
void YS__HITMARK__Init(void) asm("YS__HITMARK__Init");
void func_00102c18(s32, s32, void (*)(void)) asm("func_00102c18");
void YS__ATTACK__ExecTask(void) asm("YS__ATTACK__ExecTask");
extern W2 ys_attack_list asm("ys_attack_list");
extern u8 ys_attack_initialized asm("ys_attack_initialized");
// Sets up the attack system (hit checks, hit marks) and starts its task.
void YS__ATTACK__Init(void) asm("YS__ATTACK__Init");
void YS__ATTACK__Init(void) {
    YS__ATTACK_CHECK__Init();
    YS__HITMARK__Init();
    ys_attack_list.a = 0;
    ys_attack_list.b = 0;
    func_00102c18(1, 21000, YS__ATTACK__ExecTask);
    ys_attack_initialized = 1;
}
} // n0018d738

// 0018d790 (from src/anon/batch_w47.cpp)
namespace n0018d790 {
void YS__ATTACK__Exit(void) asm("_Z16YS__ATTACK__Exitv");
struct O18d { void** vt; u8 pad[188]; O18d* next; };
extern O18d* ys_attack_list asm("ys_attack_list");
extern u8 ys_attack_initialized asm("ys_attack_initialized");
static inline O18d* Next18d(O18d* n) { if (!n) return ys_attack_list; return n->next; }
// Destroys every attack hit box in the list (calls each one's virtual destructor) and clears the
// attack-initialized flag.
void YS__ATTACK__Exit(void) {
    O18d* o = Next18d(0);
    O18d* it = o;
    while (o) {
        it = Next18d(it);
        if (o) ((void (*)(O18d*))o->vt[1])(o);
        o = it;
    }
    ys_attack_initialized = 0;
}
} // n0018d790

// 0018d808 (from src/anon/batch_w18.cpp)
namespace n0018d808 {
struct Vec4 { f32 x, y, z, w; } __attribute__((aligned(16)));
Vec4* YS__OBJ__get_pos(void*) asm("YS__OBJ__get_pos");
// Returns the position of the object an attack belongs to.
Vec4 YS__ATTACK__get_pos(u8* b) asm("YS__ATTACK__get_pos");
Vec4 YS__ATTACK__get_pos(u8* b) {
    Vec4 r;
    Vec4* s = YS__OBJ__get_pos(*(void**)(b + 8));
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(&r), "r"(s) : "$8", "memory");
    return r;
}
} // n0018d808

// 0018d840 (from src/anon/batch_w79.cpp)
namespace n0018d840 {
typedef unsigned int u128 __attribute__((mode(TI)));
struct Q16 {
    u128 v;
    Q16() {}
    Q16(const Q16& o) {
        asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
    }
    Q16& operator=(const Q16& o) {
        if (this != &o)
            asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
};
Q16* YS__OBJ__get_pos(void*) asm("YS__OBJ__get_pos");
void YS__OBJ__get_dir(Q16*, void*) asm("YS__OBJ__get_dir");
static inline void vu0_scaled(Q16& r, const Q16& v, f32 s) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\t"
                 "vmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(&r), "r"(&v), "f"(s) : "$8", "memory");
}
static inline void vu0_sub(Q16& r, const Q16& a, const Q16& b) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(&r), "r"(&a), "r"(&b) : "memory");
}
static inline void vu0_normalize_f1(Q16& v) {
    asm volatile("lqc2 $vf1, 0(%0)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\t"
                 "vaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\t"
                 "vaddq.x $vf2, $vf0, Q\n\tmtc1 $8, $f1\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\t"
                 "vmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(&v) : "$8", "$f1", "memory");
}
// Returns in `out` the push direction of attack `o` on object `a`: the flat direction
// from the attacker to the object, or the object's reversed facing when there is no
// attacker.
Q16* YS__ATTACK__get_dir(Q16* out, YsAttack* o, void* a) asm("YS__ATTACK__get_dir");
Q16* YS__ATTACK__get_dir(Q16* out, YsAttack* o, void* a) {
    if (o->attacker != 0) {
        Q16 d;
        vu0_sub(d, *YS__OBJ__get_pos(a), *(Q16*)o->attacker->pos);
        *out = d;
        ((s32*)out)[1] = 0;
        vu0_normalize_f1(*out);
        ((f32*)out)[3] = 1.0f;
    } else {
        Q16 d;
        Q16 t;
        YS__OBJ__get_dir(&t, a);
        vu0_scaled(d, t, -1.0f);
        *out = d;
    }
    return out;
}
} // n0018d840

// 0018d940 (from src/anon/batch_w243.cpp)
namespace n0018d940 {
struct w243_T { u8 pad[4]; u8 kind; };
struct w243_B { u8 pad[0x3b0]; u32 idx; };
struct w243_A { u8 pad[0xc]; w243_B* c; w243_B* d; u8 pad2[0x14]; w243_T* t; u8 pad3; u8 m; };
s32 YS__GAMEOVER__IsExec(w243_A*, w243_B*) asm("YS__GAMEOVER__IsExec");
s32 YS__ATTACK_CHECK__is_strike(void*, w243_A*) asm("YS__ATTACK_CHECK__is_strike");
s32 YS__OBJ__is_hit_attack(w243_B*) asm("YS__OBJ__is_hit_attack");
s32 YS__OBJ__is_exist(w243_B*) asm("YS__OBJ__is_exist");
s32 YS__OBJ__is_stop(w243_B*) asm("YS__OBJ__is_stop");
static inline bool w243_kind(w243_A* a) { return (u8)(a->t->kind - 5) < 2; }
// Attack: returns 1 if the attack can hit this object (game over, strike check, team and
// target mask tests).
s32 w243_ctarget(w243_A* a, w243_B* b) asm("_Z21YS__ATTACK__is_strikejjjj");
s32 w243_ctarget(w243_A* a, w243_B* b) {
    if (YS__GAMEOVER__IsExec(a, b)) return 0;
    if (!YS__ATTACK_CHECK__is_strike((u8*)b + 0xa50, a)) return 0;
    if (w243_kind(a)) return 1;
    if (!YS__OBJ__is_hit_attack(b)) return 0;
    if (a->c == b || a->d == b) return 0;
    if (((a->m >> b->idx) & 1) == 0) return 0;
    if (YS__OBJ__is_exist(a->c) && YS__OBJ__is_stop(a->c)) return 0;
    return 1;
}
} // n0018d940

// 0018da18 (from src/anon/batch_w98.cpp)
namespace n0018da18 {
static inline u32 ActFlags18d(YsAtkBtlObj* a) {
    u32* f = a->act_flags;
    return (f[0] | f[1]) & ~f[2];
}
YsAtkDamage* YS__DAMAGE__Alloc(void*, void*, void*) asm("YS__DAMAGE__Alloc");
void YS__STDOBJ__call_se(void*, s32) asm("YS__STDOBJ__call_se");
s32 func_001de2e0(u32*, u64) asm("func_001de2e0");
void YS__BTLOBJ__bind_hitmark(void*, u32*, s32) asm("YS__BTLOBJ__bind_hitmark");
// Forces attack `o` to hit battle object `act` with hit info `info`: creates the damage
// record, flags the attacker and the attack, and unless the hit was blocked plays the
// hit sound and the hit mark effect. Returns the damage record.
YsAtkDamage* YS__ATTACK__force_strike(YsAttack* o, YsAtkBtlObj* act, YsAtkInfo* info) asm("YS__ATTACK__force_strike");
YsAtkDamage* YS__ATTACK__force_strike(YsAttack* o, YsAtkBtlObj* act, YsAtkInfo* info) {
    YsAtkDamage* r = YS__DAMAGE__Alloc(o, info, act);
    if (o->attacker) o->attacker->flags_108 |= 0x2000000;
    o->flags |= 2;
    if (r->flags & 4) return r;
    if (ActFlags18d(act) & 0x2000) return r;
    if (info->se >= 0) YS__STDOBJ__call_se(o->field_10, info->se);
    u32* e = o->effect_list;
    if (!e) return r;
    if (!*e) return r;
    u8 n = info->hitmark;
    if (!n) return r;
    u64 bit = (u64)1 << 32 << (n - 1);
    s32 k = func_001de2e0(e, (act->flags_588 & 0x80) ? bit | 0x400 : bit | 0x800);
    if (k >= 0) YS__BTLOBJ__bind_hitmark(act, o->effect_list, k);
    return r;
}
} // n0018da18

// 0018db38 (from src/anon/batch_w60.cpp)
namespace n0018db38 {
s32 YS__ATTACK__is_strike(void*, void*, s32, void*) asm("YS__ATTACK__is_strike");
void* YS__ATTACK_CHECK__hit(void*, void*, void*) asm("YS__ATTACK_CHECK__hit");
YsAtkDamage* YS__ATTACK__force_strike(void*, void*, void*, void*) asm("YS__ATTACK__force_strike");
// Tests an attack against a target and, if it hits, makes the damage record for it.
YsAtkDamage* YS__ATTACK__strike(void* a, YsAtkBtlObj* b, s32 c, void* d) asm("YS__ATTACK__strike");
YsAtkDamage* YS__ATTACK__strike(void* a, YsAtkBtlObj* b, s32 c, void* d) {
    u8 flag[16];
    if (!YS__ATTACK__is_strike(a, b, c, d)) return 0;
    YsAtkDamage* r = YS__ATTACK__force_strike(a, b, YS__ATTACK_CHECK__hit(b->attack_check, a, flag), d);
    r->field_24 = c;
    if (!flag[0]) r->flags |= 3;
    return r;
}
} // n0018db38

// 0018dbd8 (from src/anon/batch_w2363.cpp)
namespace YS {
struct ATTACK {
    u32 pad;
    u32 flags;
    bool hit_flag() const { u32 m = flags & 8; return m || (flags & 0x10); }
    bool is_hit();
};
bool ATTACK::is_hit() { return (flags & 2) || hit_flag() || (flags & 0x200); }
}

// 0018dc28 (from src/anon/batch_w1337.cpp)
namespace n0018dc28 {
#define QCOPY1337(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QV1337 {
    f32 x, y, z, w;
    QV1337() {}
    QV1337(const QV1337& o) { QCOPY1337(this, &o); }
    QV1337& operator=(const QV1337& o) { if (this != &o) QCOPY1337(this, &o); return *this; }
} __attribute__((aligned(16)));
struct Seg1337 {
    QV1337 p0, p1;
    void set(const QV1337& a, const QV1337& b) { p0 = a; p1 = b; p1.w = 1.0f; p0.w = 1.0f; }
};
struct Hit1337 { u8 pad[16]; };
struct CollInfo1337 { u8 pad[0x12]; u8 enable : 1; u8 : 7; u8 pad13[0x15]; u8 height28; };
struct Obj1337 {
    u32 pad0;
    union { struct { u32 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 3, b8 : 1, : 23; }; u32 flags; };
    u8 pad8[0x20];
    CollInfo1337* coll;
    bool isB3() { if (flags & 8) return true; return false; }
    bool isB4() { if (flags & 0x10) return true; return false; }
    bool isB1() { if (flags & 2) return true; return false; }
    bool isBusy() { return isB3() || isB4(); }
};
s32 dk__Octree__intersectLine(Seg1337*, Hit1337*, u16*, s32*, s32) asm("dk__Octree__intersectLine");
void YS__ATTACK__hit_bg(Obj1337*, u16, Hit1337*, s32*) asm("YS__ATTACK__hit_bg");
// Checks whether an attack's line from `from` to `to` hits the map. On a hit runs the
// background hit handling. Returns nonzero on a hit.
s32 YS__ATTACK__check_bg_hit(Obj1337* self, const QV1337* from, const QV1337* to) asm("YS__ATTACK__check_bg_hit");
s32 YS__ATTACK__check_bg_hit(Obj1337* self, const QV1337* from, const QV1337* to) {
    Seg1337 seg;
    u16 id;
    Hit1337 hit;
    s32 res;
    seg.set(*from, *to);
    res = 0;

    if (self->coll->enable && !self->isBusy() && (self->b8 || !self->isB1())) {
        if (dk__Octree__intersectLine(&seg, &hit, &id, &res, 4) != 0) {
            goto found;
        }
        if (self->coll->height28 != 0) {
            seg.p0 = *to;
            seg.p1 = *to;
            seg.p1.y += (f32)self->coll->height28;
            seg.p1.w = 1.0f;
            seg.p0.w = 1.0f;
            if (dk__Octree__intersectLine(&seg, &hit, &id, &res, 4) != 0) {
            found:
                YS__ATTACK__hit_bg(self, id, &hit, &res);
                return 1;
            }
        }
    }
    return 0;
}
} // n0018dc28

// 0018ddc0 (from src/anon/batch_w1962.cpp)
namespace n0018ddc0 {
struct W1962QVb {
    f32 x, y, z, w;
    W1962QVb& operator=(const W1962QVb& o) { if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); return *this; }
} __attribute__((aligned(16)));
struct W1962OcF;
struct W1962Tri { u32 a; W1962OcF* f; };
struct W1962Hit { W1962Tri* t; };
struct W1962Cnt { u32 n; };
struct W1962Inf { u8 p[11]; u8 lv; };
struct W1962Pl { u8 p[0x588]; u32 fl; };
struct W1962Ob;
typedef void (*W1962VF)(void*, W1962Ob*);
struct W1962Hd { W1962VF* vt; };
struct W1962Ob { u32 f0; u32 fl; u32 f8; W1962Hd* hd; W1962Pl* pl; u8 p14[0x10]; W1962Cnt* cnt; W1962Inf* inf; u8 p2c[0x84]; W1962QVb pos; };
W1962QVb oc_get_normal(u16, bool) asm("_ZN2dk6Octree9getNormalEtb");
s32 oc_get_attr_kind(u16, bool) asm("_ZN2dk6Octree11getAttrKindEtb");
u32* ocf_get_attr(W1962OcF*, u16) asm("_ZN2dk11OctCollFile7getAttrEt");
W1962QVb* w1962_effect_angle(void*) asm("_ZN3ryj6EFFECT5angleEv");
W1962QVb dk__OctCollFile__getNormal(W1962OcF*, u16) asm("dk__OctCollFile__getNormal");
void* YS__EFFECT__CategoryStart(W1962Cnt*, u64, W1962QVb*, s32, s32, s32) asm("YS__EFFECT__CategoryStart");
W1962QVb YS__MATH__VectorToAngle(const W1962QVb&) asm("YS__MATH__VectorToAngle");
void YS__HITMARK__Add(void*) asm("YS__HITMARK__Add");
void YS__STDOBJ__call_se(W1962Pl*, s32) asm("YS__STDOBJ__call_se");
// Handles an attack hitting the background at `pos`: reads the polygon normal and
// attribute, plays the matching hit effect and adds a hit mark.
void YS__ATTACK__hit_bg(W1962Ob* o, u16 id, W1962QVb* pos, W1962Hit* h) asm("YS__ATTACK__hit_bg");
void YS__ATTACK__hit_bg(W1962Ob* o, u16 id, W1962QVb* pos, W1962Hit* h) {
    W1962QVb n;
    s32 kind;
    if (h->t == 0) {
        n = oc_get_normal(id, 0);
        kind = oc_get_attr_kind(id, 0);
    } else {
        n = dk__OctCollFile__getNormal(h->t->f, id);
        kind = *ocf_get_attr(h->t->f, id) & 0xf;
    }
    u64 t;
    if (kind == 1) { o->fl |= 0x10; t = 0x100; }
    else { o->fl |= 8; t = 2; }
    o->pos = *pos;
    if (o->cnt->n != 0) {
        u8 lv = o->inf->lv;
        if (lv != 0) {
            t |= (1ULL << 32) << (lv - 1);
            void* e = YS__EFFECT__CategoryStart(o->cnt, t, pos, 1, 1, 10000);
            if (e != 0) {
                *w1962_effect_angle(e) = YS__MATH__VectorToAngle(n);
                YS__HITMARK__Add(e);
            }
        }
    }
    if (o->pl->fl & 0x40) YS__STDOBJ__call_se(o->pl, 0x7a12a);
    if (!(o->fl & 0x100)) o->hd->vt[28](o->hd, o);
}
} // n0018ddc0

// 0018df90 (from src/anon/batch_wcx.cpp)
namespace n0018df90 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
static inline void VCopyChk(V4* d, V4* s)
{
    if (d != s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
}
static inline f32 VNormalize(V4* d, V4* s)
{
    f32 r;
    asm volatile("lqc2 $vf1, 0(%2)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
                 : "=f"(r) : "r"(d), "r"(s) : "$8", "memory");
    return r;
}
static inline void VSub(V4* d, V4* a, V4* b)
{
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(a), "r"(b) : "memory");
}
typedef void (*PosFn)(V4*, u8*);
// Returns the horizontal direction from a target to the attacker (normalized, Y zeroed).
V4* ys_attack_dir_xz(V4* out, YsAttack* p, u8* o) asm("ys_attack_dir_xz");
V4* ys_attack_dir_xz(V4* out, YsAttack* p, u8* o)
{
    V4 d, a;
    u8* q = (u8*)p->attacker->pos;
    (*(PosFn*)(*(u8**)o + 8))(&a, o);
    VSub(&d, (V4*)q, &a);
    VCopyChk(out, &d);
    *(u32*)&out->y = 0;
    VNormalize(out, out);
    return out;
}
} // n0018df90

// 0018e040 (from src/anon/batch_w1774.cpp)
namespace n0018e040 {
struct W1774Node { u8 pad[0x30]; u8 sub[0x90]; W1774Node* next; };
extern W1774Node* ys_attack_list asm("ys_attack_list");
YsAtkBtlObj* YS__BTLOBJ__Each(YsAtkBtlObj*) asm("YS__BTLOBJ__Each");
void YS__ATTACK_CHECK__unhit(void*, s32) asm("YS__ATTACK_CHECK__unhit");
static inline W1774Node* w1774_next(W1774Node* q) { if (!q) return ys_attack_list; return q->next; }
// Attack: removes attack id `a0` from every battle object's hit records so it can hit
// again.
void YS__ATTACK__refresh(s32 a0) asm("YS__ATTACK__refresh");
void YS__ATTACK__refresh(s32 a0) {
    YsAtkBtlObj* p = 0;
    while ((p = YS__BTLOBJ__Each(p)) != 0) {
        YS__ATTACK_CHECK__unhit(p->attack_check, a0);
        if (p->attack_id == a0) p->attack_id = 0;
    }
    W1774Node* q = 0;
    while ((q = w1774_next(q)) != 0) YS__ATTACK_CHECK__unhit(q->sub, a0);
}
} // n0018e040

// 0018e0d8 (from src/anon/batch_w2361.cpp)
namespace n0018e0d8 {
struct W2361Mode { u8 pad[44]; u8 mode; u8 mask; };
void YS__ATTACK__set_team(W2361Mode* p, s32 mode) asm("YS__ATTACK__set_team");
void YS__ATTACK__set_team(W2361Mode* p, s32 mode) {
    p->mode = (mode == 3) ? (u8)4 : (u8)mode;
    p->mask = ~((1 << p->mode) | 1);
}
} // n0018e0d8

// 0018e108 (from src/anon/batch_w20.cpp)
namespace n0018e108 {
struct Q16 { u32 w[4]; } __attribute__((aligned(16)));
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
extern Q16 ys_attack_hitmark_pos_a asm("ys_attack_hitmark_pos_a");
extern Q16 ys_attack_hitmark_pos_b asm("ys_attack_hitmark_pos_b");
void YS__ATTACK__SetHitmarkPos(Q16* a, Q16* b) asm("YS__ATTACK__SetHitmarkPos");
void YS__ATTACK__SetHitmarkPos(Q16* a, Q16* b) {
    if (a != &ys_attack_hitmark_pos_a) QCOPY(&ys_attack_hitmark_pos_a, a);
    if (b != &ys_attack_hitmark_pos_b) QCOPY(&ys_attack_hitmark_pos_b, b);
}
} // n0018e108

// 0018e140 (from src/anon/tiny_auto80_fptr4.cpp)
namespace n0018e140 {
u32 func_0018ca90(u32, u32, u32, u32) asm("func_0018ca90");
// Returns a value from an attack's info data.
u32 func_0018e140(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0018e140");
u32 func_0018e140(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)((YsAttack*)r4)->info;
    r4 = (u32)(((YsAtkInfo*)r15)->field_a);
    u32 (*fp_call4_0018ca90)(u32, u32, u32, u32) = func_0018ca90;
    r2 = fp_call4_0018ca90(r4, r5, r6, r7);
    return r2;
}
} // n0018e140

// 0018e160 (from src/anon/batch_w93.cpp)
namespace n0018e160 {
struct W93V { f32 x, y, z, w; } __attribute__((aligned(16)));
static inline __attribute__((always_inline)) void W93Set(W93V* d, const W93V* s)
{
    if (d != s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
}
struct W93Vec { W93V v; W93Vec& operator=(const W93Vec& o) { W93Set(&v, &o.v); return *this; } };
static inline __attribute__((always_inline)) W93Vec operator-(const W93Vec& a, const W93Vec& b)
{ W93Vec r; asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "r"(&b) : "memory"); return r; }
static inline __attribute__((always_inline)) W93Vec operator+(const W93Vec& a, const W93Vec& b)
{ W93Vec r; asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "r"(&b) : "memory"); return r; }
static inline __attribute__((always_inline)) W93Vec operator*(const W93Vec& a, f32 k)
{ W93Vec r; asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "f"(k) : "$8", "memory"); return r; }
struct W93Orb { u8 pad[4]; f32 dist; f32 radius; u8 p2[4]; W93V center; };
struct W93Pos { u8 pad[32]; W93V pos; };
f32 fabsf(f32) asm("fabsf");
W93V YS__ATTACK_WORK__get_hitmark_pos(const W93Pos* p, const W93Orb* o) asm("YS__ATTACK_WORK__get_hitmark_pos");
W93V YS__ATTACK_WORK__get_hitmark_pos(const W93Pos* p, const W93Orb* o)
{
    W93V d;
    W93V tmp;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&tmp), "r"(&p->pos), "r"(&o->center) : "memory");
    W93Set(&d, &tmp);
    f32 r = o->radius;
    f32 y;
    if (d.y < -r) y = -r;
    else if (r < d.y) y = r;
    else y = d.y;
    f32 c = fabsf(y / r);
    f32 s = __builtin_sqrtf(1.0f - c * c);
    d.y = 0;
    asm volatile("lqc2 $vf1, 0(%0)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\t"
                 "vsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, $f2\n\tvnop\n\t"
                 "vdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(&d) : "$8", "$f2", "memory");
    f32 k = o->dist * s;
    asm volatile("lqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&d), "f"(k) : "$8", "memory");
    d.y = y;
    W93V out;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&out), "r"(&o->center), "r"(&d) : "memory");
    return out;
}
} // n0018e160

// 0018e298 (from src/anon/batch_w280.cpp)
namespace n0018e298 {
typedef s32 (*VF)(...);
typedef void (*VV)(...);
#define VT(o,i) ((VF)((*(void***)(o))[i]))
#define VTv(o,i) ((VV)((*(void***)(o))[i]))
s32 YS__ATTACK_CHECK__is_hit(void*, void*) asm("YS__ATTACK_CHECK__is_hit");
YsAtkDamage* YS__ATTACK__strike(void*, void*, u32, u32) asm("YS__ATTACK__strike");
void YS__ATTACK_WORK__hitmark(void*, void*, void*, void*, s32) asm("YS__ATTACK_WORK__hitmark");
void ys_trap_ref_syscallback(void*, void*, s32) asm("ys_trap_ref_syscallback");
void YS__DAMAGE__Free(void*) asm("YS__DAMAGE__Free");
// Hit step of an attack work: checks if the attack hits the object, then strikes it,
// shows the hit mark and frees the damage record.
void YS__ATTACK_WORK__hit(YsAttack** a0, YsAtkBtlObj* a1, YsAtkHit* a2) asm("YS__ATTACK_WORK__hit");
void YS__ATTACK_WORK__hit(YsAttack** a0, YsAtkBtlObj* a1, YsAtkHit* a2)
{
    s32 mode;
    if (VT(a1, 24)(a1) != 0 || YS__ATTACK_CHECK__is_hit(a1->attack_check, *a0) == 0) {
        mode = 4;
    } else {
        mode = 1;
        (*a0)->flags |= 0x1000;
    }
    YsAtkHitData* t = a2->field_c;
    YsAtkDamage* r = YS__ATTACK__strike(*a0, a1, t->field_2, t->field_1);
    u32* f = a1->act_flags;
    if (!((f[0] | f[1]) & ~f[2] & 0x2000))
        YS__ATTACK_WORK__hitmark(a0, a1, r, a2, mode);
    {
        YsAttack* c = *a0;
        void* o = c->hit_obj;
        VTv(o, 29)(o, a1, c, r->field_20);
    }
    if ((*a0)->hit_trap_ref) {
        struct { void* a; void* b; void* c; } st;
        st.a = (*a0)->field_94;
        st.b = a1;
        st.c = *a0;
        ys_trap_ref_syscallback(&(*a0)->hit_trap_ref, &st, 3);
    }
    (*a0)->flags &= ~0x1000;

    u8 x = (*a0)->info->field_2f;
    if (x) {
        void* o = (*a0)->attacker;
        VT(o, 30)(o, x, 0, 0);
    }
    VTv(a1, 25)(a1, r);
    YS__DAMAGE__Free(r);
}
} // n0018e298

// 0018e420 (from src/anon/batch_w2049.cpp)
namespace n0018e420 {
struct W2049Q {
    union { struct { f32 x, y, z, w; }; u8 b[16]; };
    W2049Q() {}
    W2049Q(const W2049Q& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    W2049Q& operator=(const W2049Q& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct W2049Fx { u8 pad0[11]; u8 count; u8 pad0c[0x24 - 0xc]; u8 slot; u8 pad25[0x2d - 0x25]; u8 spread; };
struct W2049Hit { u8 pad0[0x18]; u32 flags; u8 pad1c[4]; W2049Fx* fx; };
struct W2049List { u32 n; };
struct W2049Ctx { u8 pad0[0x24]; W2049List* list; };
extern W2049Q ys_attack_hitmark_pos_a asm("ys_attack_hitmark_pos_a");
extern s32 rand_state asm("rand_state");
W2049Q YS__ATTACK_WORK__get_hitmark_pos(W2049Ctx**, void*) asm("YS__ATTACK_WORK__get_hitmark_pos");
void YS__ATTACK__SetHitmarkPos(W2049Q*, W2049Hit*) asm("YS__ATTACK__SetHitmarkPos");
s32 YS__EFFECT__CategoryStart(void*, u64, W2049Q*, s32, s32, s32) asm("YS__EFFECT__CategoryStart");
void* func_001a3a78(void) asm("func_001a3a78");
s32 ryj__PAX__start(void*, s32, s32, s32, s32, s32) asm("ryj__PAX__start");
W2049Q* func_001dc5f8(s32) asm("func_001dc5f8");
W2049Q* func_001dc648(s32) asm("func_001dc648");
void YS__MATH__VectorToAngle(W2049Q*, W2049Hit*) asm("YS__MATH__VectorToAngle");
void YS__HITMARK__Add(s32) asm("YS__HITMARK__Add");
u64 __udivdi3(u64, u64) asm("__udivdi3");
// Places the hit mark (hit spark effect) for a hit: works out its position and angle and
// starts the PAX and hit effect for the hit kind.
void YS__ATTACK_WORK__hitmark(W2049Ctx** ctx, u8* obj, W2049Hit* hit, void* src, u64 mask) asm("YS__ATTACK_WORK__hitmark");
void YS__ATTACK_WORK__hitmark(W2049Ctx** ctx, u8* obj, W2049Hit* hit, void* src, u64 mask)
{
    W2049Fx* fx = hit->fx;
    {
    W2049Q v = YS__ATTACK_WORK__get_hitmark_pos(ctx, src);
    YS__ATTACK__SetHitmarkPos(&v, hit);
    if ((*ctx)->list->n) {
        s32 n = fx->count;
        s32 z = n != 0; if (z > 0) {
            s32 id;
            if (hit->flags & 4) {
                id = ryj__PAX__start(func_001a3a78(), 18, 1, 1, 10000, 0);
                *func_001dc5f8(id) = ys_attack_hitmark_pos_a;
            } else {
                u32 k = fx->spread;
                if (k) {
                    s32 seed = rand_state * 0x10dcd;
                    u64 bit = 0x100000000ULL;
                    s32 sh = n - 1;
                    rand_state = seed;
                    sh += (s32)__udivdi3((u32)seed, __udivdi3((u64)(k - 1) + bit, (u64)k));
                    bit <<= sh;
                    mask |= bit;
                } else {
                    mask |= 0x100000000ULL << (n - 1);
                }
                id = YS__EFFECT__CategoryStart((*ctx)->list, mask, &ys_attack_hitmark_pos_a, 1, 1, 10000);
            }
            if (id) {
                W2049Q* m = func_001dc648(id);
                YS__MATH__VectorToAngle(&v, hit);
                *m = v;
                YS__HITMARK__Add(id);
            }
        }
    }
    }
    u32* lst = &((YsAtkBtlObj*)obj)->effect_list;
    if (*lst && fx->slot && !(((YsAtkBtlObj*)obj)->flags_108 & 0x200) && !(hit->flags & 4)) {
        W2049Q v = ys_attack_hitmark_pos_a;
        v.y -= 1.0f;
        mask = (0x100000000ULL << (fx->slot - 1)) | 0x200;
        YS__EFFECT__CategoryStart(lst, mask, &v, 1, 1, 10000);
    }
}
} // n0018e420

// 0018e698 (from src/anon/batch_w260.cpp)
namespace n0018e698 {
struct W260V {
    f32 x, y, z, w;
    W260V() {}
    W260V(const W260V& o) { if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    W260V& operator=(const W260V& o) { if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); return *this; }
} __attribute__((aligned(16)));
static inline __attribute__((always_inline)) f32 W260Dot(const W260V& a, const W260V& b)
{
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvmul.xyz $vf1, $vf1, $vf2\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0" : "=f"(r) : "r"(&a), "r"(&b) : "$8", "memory");
    return r;
}
struct W260Lim { u8 pad[34]; u8 b34; s8 b35; };
struct W260Own { u8 pad[12]; int f12; u8 pad2[24]; W260Lim* p40; };
struct W260Tgt;
struct W260TgtVT { void* p[3]; W260V (*f12)(W260Tgt*, int); };
struct W260Tgt { W260TgtVT* vt; };
struct W260Ctl { W260Own* own; };
f32 cosf(f32) asm("cosf");
W260V YS__OBJ__get_dir(int) asm("YS__OBJ__get_dir");
W260V YS__MATH__VectorRotY(const W260V&, f32) asm("YS__MATH__VectorRotY");
// Reflect angle check: returns 1 when the attack's angle byte is 0, else whether the target vector
// (vtable slot 3) lies within that angle of the reverse of the attacker's facing (turned by the
// offset byte).
int YS__ATTACK_WORK__is_reflect_range(W260Ctl* c, W260Tgt** t) asm("YS__ATTACK_WORK__is_reflect_range");
int YS__ATTACK_WORK__is_reflect_range(W260Ctl* c, W260Tgt** t)
{
    u8 b = c->own->p40->b34;
    if (!b) return 1;
    f32 lim = -cosf((f32)b * 0.017453292f);
    W260V d;
    d = YS__OBJ__get_dir(c->own->f12);
    s8 e = c->own->p40->b35;
    if (e) d = YS__MATH__VectorRotY(d, (f32)(e * 2) * 0.017453292f);
    W260V w = (*t)->vt->f12(*t, c->own->f12);
    return W260Dot(w, d) < lim;
}
} // n0018e698

// 0018e7c0 (from src/anon/batch_w2385_nsa.cpp)
namespace n0018e7c0 {
struct W1833Info { u8 pad[0x13]; u8 kind; };
struct W1833Obj;
struct W1833Vt;
struct W1833Sub { W1833Vt* vt; };
struct W1833Vt { void* pad[27]; void (*fn)(W1833Sub*, W1833Obj**, struct W1833B**); };
struct W1833Obj {
    u8 pad0[4]; u32 flags; u8 pad8[4]; W1833Sub* sub; u8 pad10[0x18]; W1833Info* info;
    u8 pad2c[4]; u8 a30[0x54]; s32 v84; u8 pad88[0x10]; s32 v98; u8 pad9c[4]; s32 va0; u8 cnt;
};
struct W1833B { u8 pad[0xc]; s32 vc; u8 pad10[0x18]; W1833Info* info; };
struct W1833Arg { s32 a; W1833Obj* o; W1833B* b; };
s32 YS__ATTACK__is_guard(W1833B*) asm("YS__ATTACK__is_guard");
void YS__ATTACK_CHECK__hit(void*, W1833B*, void*) asm("YS__ATTACK_CHECK__hit");
void ys_trap_ref_syscallback(void*, W1833Arg*, s32) asm("ys_trap_ref_syscallback");
// Handles an attack being reflected (guarded or trapped): runs the hit check and calls
// the reflect callback.
void YS__ATTACK_WORK__reflect(W1833Obj** pp, W1833B** pb) asm("YS__ATTACK_WORK__reflect");
void YS__ATTACK_WORK__reflect(W1833Obj** pp, W1833B** pb) {
    u8 buf[16];
    (*pp)->cnt++;
    if (YS__ATTACK__is_guard(*pb) == 0 || (*pb)->info->kind != 2) {
        YS__ATTACK_CHECK__hit((*pp)->a30, *pb, buf);
        if (!((*pp)->flags & 0x100)) {
            YS__ATTACK_CHECK__hit((u8*)(*pp)->sub + 0xa50, *pb, buf);
        }
    }
    if ((*pp)->info->kind != 2) {
        (*pp)->flags |= 0x200;
        (*pp)->v84 = (*pb)->vc;
    }
    if (!((*pp)->flags & 0x100)) {
        W1833Sub* s = (*pp)->sub;
        s->vt->fn(s, pp, pb);
    }
    s32* q = &(*pp)->v98;
    if (*q != 0) {
        W1833B* vb = *pb;
        W1833Arg a;
        a.a = (*pp)->va0;
        a.o = *pp;
        a.b = vb;
        ys_trap_ref_syscallback(q, &a, 3);
    }
}
} // n0018e7c0

// 0018e8f0 (from src/anon/batch_w93.cpp)
namespace n0018e8f0 {
struct W93V { f32 x, y, z, w; } __attribute__((aligned(16)));
static inline __attribute__((always_inline)) void W93Set(W93V* d, const W93V* s)
{
    if (d != s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
}
struct W93Vec { W93V v; W93Vec& operator=(const W93Vec& o) { W93Set(&v, &o.v); return *this; } };
static inline __attribute__((always_inline)) W93Vec operator-(const W93Vec& a, const W93Vec& b)
{ W93Vec r; asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "r"(&b) : "memory"); return r; }
static inline __attribute__((always_inline)) W93Vec operator+(const W93Vec& a, const W93Vec& b)
{ W93Vec r; asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "r"(&b) : "memory"); return r; }
static inline __attribute__((always_inline)) W93Vec operator*(const W93Vec& a, f32 k)
{ W93Vec r; asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "f"(k) : "$8", "memory"); return r; }
static inline __attribute__((always_inline)) void W93Normalize(W93Vec* v)
{
    asm volatile("lqc2 $vf1, 0(%0)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\t"
                 "vsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, $f0\n\tvnop\n\t"
                 "vdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(v) : "$8", "$f0", "memory");
}
struct W93Hdr { u32 p0; u32 flags; };
struct W93Act { W93Hdr* h; u8 pad[16]; f32 f20; u8 p2[8]; W93Vec pos; };
void* ryj__PAX__start(u32, u32, s32, s32, s32, s32) asm("ryj__PAX__start");
W93Vec* func_001dc5f8(void*) asm("func_001dc5f8");
void YS__HITMARK__Add(void*) asm("YS__HITMARK__Add");
void set_flag_80_when_ne2(W93Hdr*) asm("set_flag_80_when_ne2");
// Draws the "reflect" spark where two attacks clash: unless either is already marked,
// starts effect (x, y) at a point between them, adds it as a hit mark and marks both
// attacks.
void YS__ATTACK_WORK__draw_refmark(W93Act* a, u32 x, u32 y, W93Act* b) asm("YS__ATTACK_WORK__draw_refmark");
void YS__ATTACK_WORK__draw_refmark(W93Act* a, u32 x, u32 y, W93Act* b)
{
    if (a->h->flags & 0x80) return;
    if (b->h->flags & 0x80) return;
    void* r = ryj__PAX__start(x, y, 1, 1, 10000, 0);
    if (r) {
        W93Vec d;
        d = b->pos - a->pos;
        W93Normalize(&d);
        *func_001dc5f8(r) = a->pos + d * a->f20;
        YS__HITMARK__Add(r);
    }
    set_flag_80_when_ne2(a->h);
    set_flag_80_when_ne2(b->h);
}
} // n0018e8f0

// 0018ea40 (from src/anon/auto80_199_queue.cpp)
namespace n0018ea40 {
// Draws the hit marks of an attack work (the effect shown where a hit lands).
void func_0018ea40(u32 a0, u32 a1) asm("func_0018ea40");
void func_0018ea40(u32 a0, u32 a1) {
    YsAttack* o0 = (YsAttack*)(*(u32*)a0);
    if ((o0->flags & 0x80) != 0) {
        return;
    }

    u32 o1 = *(u32*)a1;
    if ((((YsAttack*)o1)->flags & 0x80) != 0) {
        return;
    }

    u32 p = (u32)o0->effect_list;
    if (*(u32*)p == 0) {
        return;
    }

    u32 q = (u32)o0->info;
    u32 idx = (u32)((YsAtkInfo*)q)->hitmark;
    if (idx == 0) {
        return;
    }

    u64 mask = 1;
    mask <<= 32;
    mask <<= (idx - 1);
    mask |= 0x10;
    s32 r = func_001de2e0(p, mask);
    if (r < 0) {
        return;
    }

    YS__ATTACK_WORK__draw_refmark(a0, (u32)(*(YsAttack**)a0)->effect_list, (u32)r, a1);
}
} // n0018ea40

// 0018eaf8 (from src/anon/batch_w1775_nsa.cpp)
namespace n0018eaf8 {
typedef unsigned int u128 __attribute__((mode(TI)));
struct W1775Q { u128 q; W1775Q& operator=(const W1775Q& o) { if (this != &o) asm volatile("lq $8,0(%1)\n\tsq $8,0(%0)" :: "r"(this), "r"(&o) : "$8", "memory"); return *this; } } __attribute__((aligned(16)));
struct W1775B { s32 a; f32 y; f32 z; s32 w; W1775B& operator=(const W1775B& o) { a = o.a; y = o.y; z = o.z; w = o.w; return *this; } } __attribute__((aligned(16)));
struct W1775Ent { s32 id; W1775B b; W1775Q v; };
struct W1775List { s32 n; u8 pad[0xc]; W1775Ent e[256]; };
void YS__ATTACK_WORK_MANAGER__check_reflect(W1775List*, W1775Ent*) asm("YS__ATTACK_WORK_MANAGER__check_reflect");
// Adds an attack record to the attack work list (max 256), checking reflects first.
s32 YS__ATTACK_WORK_MANAGER__add(W1775List* l, W1775Ent* e) asm("YS__ATTACK_WORK_MANAGER__add");
s32 YS__ATTACK_WORK_MANAGER__add(W1775List* l, W1775Ent* e) {
    YS__ATTACK_WORK_MANAGER__check_reflect(l, e);
    if (l->n >= 256) return 0;
    l->e[l->n++] = *e;
    return 1;
}
} // n0018eaf8

// 0018eb98 (from src/anon/batch_wcx2.cpp)
namespace n0018eb98 {
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));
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
struct Kind9 { u8 pad[4]; u8 k; };
struct Obj9 { u8 pad[12]; u8* owner; u8 pad2[24]; Kind9* kind; u8 team; };
struct Ent9 { Obj9* obj; u8 pad[12]; u8 sub[32]; };
struct List9 { s32 n; u8 pad[12]; Ent9 e[1]; };
extern u8 ys_attack_kind_hit_table[][7] asm("ys_attack_kind_hit_table");
s32 YS__ATTACK_CHECK__is_hit(u8*, Obj9*) asm("YS__ATTACK_CHECK__is_hit");
s32 state_dispatch_0_1_3(u8*, u8*) asm("state_dispatch_0_1_3");
s32 YS__ATTACK_WORK__is_reflect_range(Ent9*, Ent9*) asm("YS__ATTACK_WORK__is_reflect_range");
void func_0018ea40(Ent9*, Ent9*) asm("func_0018ea40");
void YS__ATTACK_WORK__reflect(Ent9*, Ent9*) asm("YS__ATTACK_WORK__reflect");
// Checks attack `q` against each attack in the list for a reflect (attacks of different
// teams that hit each other and are in reflect range), and makes both reflect.
void YS__ATTACK_WORK_MANAGER__check_reflect(List9* l, Ent9* q) asm("YS__ATTACK_WORK_MANAGER__check_reflect");
void YS__ATTACK_WORK_MANAGER__check_reflect(List9* l, Ent9* q)
{
    for (s32 i = 0; i < l->n; i++) {
        Ent9* e = (Ent9*)((u8*)(i * 48) + (u32)l + 16);
        Obj9* a = e->obj;
        Obj9* b = q->obj;
        if (a->team == b->team) continue;
        if (!ys_attack_kind_hit_table[a->kind->k][b->kind->k]) continue;
        if (!YS__ATTACK_CHECK__is_hit((u8*)a + 48, b)) continue;
        if (!YS__ATTACK_CHECK__is_hit((u8*)q->obj + 48, e->obj)) continue;
        if (!YS__ATTACK_CHECK__is_hit(e->obj->owner + 2640, q->obj)) continue;
        if (!YS__ATTACK_CHECK__is_hit(q->obj->owner + 2640, e->obj)) continue;
        if (!state_dispatch_0_1_3(e->sub, q->sub)) continue;
        if (!YS__ATTACK_WORK__is_reflect_range(e, q)) continue;
        if (!YS__ATTACK_WORK__is_reflect_range(q, e)) continue;
        func_0018ea40(e, q);
        func_0018ea40(q, e);
        YS__ATTACK_WORK__reflect(e, q);
        YS__ATTACK_WORK__reflect(q, e);
    }
}
} // n0018eb98

// 0018ed18 (from src/anon/batch_w81.cpp)
namespace n0018ed18 {
struct Ent18e { u8* obj; u8 pad[12]; u8 x[32]; };
struct List18e { s32 n; u8 pad[12]; Ent18e e[1]; };
u8* YS__BTLOBJ__Each(u8*) asm("YS__BTLOBJ__Each");
s32 YS__OBJ__is_hit_attack(u8*) asm("YS__OBJ__is_hit_attack");
s32 YS__ATTACK__is_strike(u8*, u8*) asm("YS__ATTACK__is_strike");
s32 YS__ATTACK__is_guard(u8*) asm("YS__ATTACK__is_guard");
u32 YS__OBJCLSN__check_collision(u32, u8*) asm("YS__OBJCLSN__check_collision");
void YS__ATTACK_WORK__hit(Ent18e*, u8*, u32) asm("YS__ATTACK_WORK__hit");
// Attack check pass: for every battle object that can be hit, tests each active attack
// in the list against its collision and handles the hits.
void YS__ATTACK_WORK_MANAGER__check(List18e* l) asm("YS__ATTACK_WORK_MANAGER__check");
void YS__ATTACK_WORK_MANAGER__check(List18e* l) {
    u8* e = 0;
    while ((e = YS__BTLOBJ__Each(e)) != 0) {
        if (!YS__OBJ__is_hit_attack(e)) continue;
        s32 i;
        for (i = 0; i < l->n; i++) {
            Ent18e* t = &l->e[i];
            if (!YS__ATTACK__is_strike(t->obj, e)) continue;
            if (((YsAttack*)t->obj)->flags & 0x40) continue;
            if (YS__ATTACK__is_guard(t->obj)) continue;
            u32 v = YS__OBJCLSN__check_collision(((YsAtkBtlObj*)e)->clsn, t->x);
            if (v) { YS__ATTACK_WORK__hit(t, e, v); break; }
        }
    }
}
} // n0018ed18

// 0018ee10 (from src/anon/tiny_auto80_queue.cpp)
namespace n0018ee10 {
extern u32 ys_attack_list asm("ys_attack_list");
// Steps through the live attack list: the first attack for null, else the next.
u32 YS__ATTACK__Each(u32 attack) asm("YS__ATTACK__Each");
u32 YS__ATTACK__Each(u32 attack) {
    if (attack == 0u) {
        return ys_attack_list;
    }
    return (u32)((YsAttack*)attack)->next;
}
} // n0018ee10

// 0018ee28 (from src/anon/tiny_auto80_queue.cpp)
namespace n0018ee28 {
extern u32 ys_attack_list asm("ys_attack_list");
// Steps through the attack list to the next magic attack (flag 0x100) after `attack`;
// with `attack` 0 it starts at the head. Returns 0 at the end.
u32 YS__ATTACK__EachMagic(u32 attack) asm("YS__ATTACK__EachMagic");
u32 YS__ATTACK__EachMagic(u32 attack) {
    u32 t6 = ys_attack_list;
L0:
    u32 result = t6;
    if (attack != 0u) {
        result = (u32)((YsAttack*)attack)->next;
    }
    if ((attack = result) == 0u) goto L2;
    {
        u32 t7b = ((YsAttack*)attack)->flags;
        t7b = (u32)(t7b & 0x100u);
        if (t7b == 0u) goto L0;
    }
L2:
    return result;
}
} // n0018ee28

// 0018ee60 (from src/anon/batch_w86.cpp)
namespace n0018ee60 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QWord {
    u32 v[4];
    QWord() {}
    QWord& operator=(const QWord& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
struct Res { QWord q; u8 p16[8]; u32 f24; };
struct Tgt;
typedef void (*TFn)(Tgt*, Res*);
struct Tgt { TFn* vt; };
struct Q { u8 p0[40]; s32 f40; };
Q* func_001050d8(s32) asm("func_001050d8");
void YS__ATTACK__ATTACK_2(Q*, s32, s32, s32, s32, s32, s32) asm("YS__ATTACK__ATTACK_2");
Res* YS__ATTACK__force_strike(Q*, Tgt*, s32, s32) asm("YS__ATTACK__force_strike");
Res* YS__ATTACK__strike(Q*, Tgt*, s32, s32) asm("YS__ATTACK__strike");
void YS__DAMAGE__Free(Res*) asm("YS__DAMAGE__Free");
void func_0018f028(Q*) asm("func_0018f028");
// Makes a one-off attack (attack id `a` of object `b`) hit target `t`, forced when
// `flag` is set. Sends the damage with position `v` to the target and returns 1 if the
// hit was not guarded.
s32 YS__ATTACK__Strike(s32 a, s32 b, Tgt* t, QWord* v, u8 flag) asm("YS__ATTACK__Strike");
s32 YS__ATTACK__Strike(s32 a, s32 b, Tgt* t, QWord* v, u8 flag)
{
    s32 r = 0;
    Q* q = func_001050d8(208);
    YS__ATTACK__ATTACK_2(q, a, 0, b, 0, -1, -1);
    Res* res;
    if (flag) res = YS__ATTACK__force_strike(q, t, q->f40, 0);
    else res = YS__ATTACK__strike(q, t, 0, 0);
    if (res) {
        r = (res->f24 & 1) ^ 1;
        res->q = *v;
        t->vt[25](t, res);
        YS__DAMAGE__Free(res);
    }
    func_0018f028(q);
    return r;
}
} // n0018ee60

// 0018ef68 (from src/anon/batch_w10.cpp)
namespace n0018ef68 {
void YS__VM__syscallback(void*, void*, void*, void*, s32) asm("YS__VM__syscallback");
void ys_trap_ref_syscallback(u8* p, void* a, void* b) asm("ys_trap_ref_syscallback");
void ys_trap_ref_syscallback(u8* p, void* a, void* b) {
    YS__VM__syscallback(*(void**)p, *(void**)(p + 4), a, b, 0);
}
} // n0018ef68

// 0018ef98 (from src/anon/batch_w32.cpp)
namespace n0018ef98 {
void* YS__ATTACK__Each(void*) asm("YS__ATTACK__Each");
// Changes every attack that uses one key so it uses a new key instead.
void YS__ATTACK__Replace(s32 key, s32 val) asm("YS__ATTACK__Replace");
void YS__ATTACK__Replace(s32 key, s32 val) {
    s32* it = 0;
    while ((it = (s32*)YS__ATTACK__Each(it)) != 0) {
        if (it[3] == key) it[3] = val;
    }
}
} // n0018ef98

// 0018efe8 (from src/anon/tiny_auto80_queue.cpp)
namespace n0018efe8 {
// Sets flag 0x80 on an attack unless its type is 2.
void set_flag_80_when_ne2(u32 attack) asm("set_flag_80_when_ne2");
void set_flag_80_when_ne2(u32 attack) {
    if (((YsAttack*)attack)->info->field_13 == (u8)2u) return;
    u32 flags = ((YsAttack*)attack)->flags;
    flags = (u32)(flags | 0x80u);
    ((YsAttack*)attack)->flags = flags;
}
} // n0018efe8

// 0018f010 (from src/anon/auto200_999.cpp)
namespace n0018f010 {
// Returns whether an attack is a guard kind (kinds 2 and 3).
u32 YS__ATTACK__is_guard(u32 attack) asm("YS__ATTACK__is_guard");
u32 YS__ATTACK__is_guard(u32 attack) {
    u32 p = (u32)((YsAttack*)attack)->info;
    u32 v = ((YsAtkInfo*)p)->kind;
    v -= 2;
    v = v < 2;
    u8 ret = (u8)v;
    return ret;
}
} // n0018f010

// 0018f028 (from src/anon/tiny_auto80_queue.cpp)
namespace n0018f028 {
extern u8 ys_attack_initialized asm("ys_attack_initialized");
u32 YS__ATTACK__is_exist(...) asm("YS__ATTACK__is_exist");
// Marks an attack as finished (flag 0x800) if the attack system is running.
void func_0018f028(u32 attackArg) asm("func_0018f028");
void func_0018f028(u32 attackArg) {
    YsAttack* attack = (YsAttack*)attackArg;
    u32 t6 = ys_attack_initialized;
    if (t6 == 0u) {
        return;
    }
    if (YS__ATTACK__is_exist() == 0u) {
        return;
    }
    u32 t7v = attack->flags;
    t7v = (u32)(t7v | 0x800u);
    attack->flags = t7v;
}
} // n0018f028

// 0018f070 (from src/anon/batch_w1734.cpp)
namespace n0018f070 {
struct Node_18f070 { u8 pad[0xc0]; Node_18f070* next; };
extern Node_18f070* ys_attack_list asm("ys_attack_list");
static inline Node_18f070* next_18f070(Node_18f070* p) {
    if (p == 0) return ys_attack_list;
    return p->next;
}
// Returns whether the attack is still in the live attack list.
int YS__ATTACK__is_exist(Node_18f070* a) asm("YS__ATTACK__is_exist");
int YS__ATTACK__is_exist(Node_18f070* a) {
    if (!a) return 0;
    Node_18f070* p = 0;
    while ((p = next_18f070(p)) != 0)
        if (p == a) return 1;
    return 0;
}
} // n0018f070

// 0018f0b0 (from src/anon/batch_w212.cpp)
namespace n0018f0b0 {
struct W212P { u32 a, b; void clr() { this->a = 0; this->b = 0; } };
struct W212R { f32 f; u32 pad; W212P p; };
extern W212R D_01c60cd0 asm("D_01c60cd0");
void YS__ATTACK__static_init_destruct(s32 a, s32 b) asm("YS__ATTACK__static_init_destruct");
void YS__ATTACK__static_init_destruct(s32 a, s32 b) {
    if (b == 0xffff) { if (a == 1) { D_01c60cd0.f = 0.7853981256484985f; } }
    if (b == 0xffff) { if (a == 1) { D_01c60cd0.p.clr(); } }
}
} // n0018f0b0

// 0018f100 (from src/ys/traps.cpp; _GLOBAL__I_ stub)
struct BD_VALUE;
namespace n0018f100 {
void YS__ATTACK__static_init_destruct(s32, s32) asm("YS__ATTACK__static_init_destruct");
}
namespace YS {
void trap_btlobj_target(BD_VALUE* bd) {
    (void)bd;
    n0018f100::YS__ATTACK__static_init_destruct(1, 0xffff);
}
}

// 0018f120 (_GLOBAL__D_ stub, never written before)
namespace n0018f120 {
u32 YS__ATTACK__static_init_destruct(u32, u32, u32, u32) asm("YS__ATTACK__static_init_destruct");
u32 func_0018f120(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0018f120");
u32 func_0018f120(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS__ATTACK__static_init_destruct(0, 0x0000ffffu, a2, a3);
}
} // n0018f120
