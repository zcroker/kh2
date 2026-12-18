/*
 * System overview: lock-on, reaction-command search and object state queries.
 * What it does in the game: the L1/R1 target lock (auto lock, retarget, release, lock mark,
 * "libra" scan display), searching nearby objects for a Reaction Command, and the many yes/no
 * tests on game objects that battle code asks (in battle mode, can land, can be locked on,
 * is jumping, is falling, is heavy, hit by an attack, ...).
 * Main classes: YS::LOCKON (LOCKON/exec/check_lockon/retarget/release/reset/update_mark/libra/
 * auto_lock/Damage/Cure); YS::RC_SEARCHER (set/check_set/check_obj/get_command_elem); YS::RECOM
 * (init/release); YS::OBJ is_* and can_* queries and check_battle_to_relax.
 * Globals: the lock-on state at 0x350444.
 * Connections: YS::COMMAND_ELEM/COMMAND_SLOT for the reaction command, YS::ATTACK::EachMagic,
 * YS::COLLISION, YS::BG::IsCulling, YS::ITEM_TABLE, YS::OBJ::Each/SearchByEntry.
 */
#include "../common/types.h"
#include "../kn/fvector.hpp"
#include "tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../yasui/libys/obj.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../yasui/libys/lockon.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "unit_0019ba60_obj.h"

// ---- 0019ba60 from src/anon/tiny_auto80_queue.cpp
namespace n0019ba60 {
u32 YS__OBJ__is_valid(...) asm("YS__OBJ__is_valid");
u32 func_0019baa8(...) asm("func_0019baa8");
// Returns 1 when an object pointer is valid and the object is not being removed.
u32 YS__OBJ__is_exist(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z17YS__OBJ__is_existjjjj");
u32 YS__OBJ__is_exist(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 s0 = a0;
    u32 result = 0;
    u32 r = YS__OBJ__is_valid(s0);                      
    if (r != 0) {
        u32 r2 = func_0019baa8(s0);
        result = (r2 == 0) ? 1u : 0u;
    }
    return result;
}
}  // namespace n0019ba60

// ---- 0019baa8 from src/yasui/libys/obj.cpp
namespace YS {  // n0019baa8
// Returns 1 if the object is leaving (flag 0x80000 or 0x10000000 set), else 0.
u32 OBJ::is_leave() {
    u32 t6 = YS_OBJ(this)->flags_108;
    u32 t7 = (u32)(0x0008u << 16);
    t7 = (u32)(t6 & t7);
    u32 result = 0u;
    if (t7 != 0u) goto L1;
    t7 = (u32)(0x1000u << 16);
    t7 = (u32)(t6 & t7);
    if (t7 == 0u) goto L0;
L1:
    result = 1u;
L0:
    return result;
}
}  // namespace YS (0019baa8)

// ---- 0019bad8 from src/anon/batch_w1735.cpp
namespace n0019bad8 {
struct Obj {
    u8 pad0[0x108];
    u32 flag108 : 1;
    u32 rest108 : 31;
    u8 pad1[0x7f8 - 0x10c];
    u32 flag7f8 : 1;
    u32 rest7f8 : 31;
};
s32 w1735_Obj_is_attach(Obj*) asm("_ZN2YS3OBJ9is_attachEv");
// Returns whether the object should hit the background (collision on and not attached).
s32 YS__OBJ__is_hit_bg(Obj* o) asm("YS__OBJ__is_hit_bg");
s32 YS__OBJ__is_hit_bg(Obj* o) {
    if (!o->flag7f8) return 0;
    if (o->flag108) return 0;
    return w1735_Obj_is_attach(o) == 0;
}
}  // namespace n0019bad8

// ---- 0019bb18 from src/anon/tiny_auto80_queue.cpp
namespace n0019bb18 {
// Returns 1 if an object has active block (guard) collisions and is not prevented by its
// flags, else 0. Probably the guard check.
u32 obj_is_blocked(u32 a0) asm("_Z14obj_is_blockedj");
u32 obj_is_blocked(u32 a0) {                   
    u32 result = 0u;
    u32 t7 = YS_OBJ(a0)->flags_108;
    t7 = (u32)(t7 & 0x0002u);
    if (t7 != 0u) {
        return result;
    }
    t7 = YS_OBJ(a0)->flags_7f8;
    t7 = (u32)(t7 & 0x1000u);
    if (t7 != 0u) {
        return result;
    }
    a0 = (u32)YS_OBJ(a0)->clsn_828_p;
    if (a0 == 0u) {
        return result;
    }
    t7 = *(u32*)a0;
    result = (u32)((s32)t7 > 0);
    return result;
}
}  // namespace n0019bb18

// ---- 0019bb58 from src/anon/tiny_auto80_queue.cpp
namespace n0019bb58 {
// Returns 1 if an object has active attack hit collisions (not disabled by its flags),
// else 0.
u32 YS__OBJ__is_hit_attack(u32 a0) asm("_Z22YS__OBJ__is_hit_attackj");
u32 YS__OBJ__is_hit_attack(u32 a0) {
    u32 result = 0u;
    u32 t7 = YS_OBJ(a0)->flags_7f8;
    t7 = (u32)(t7 & 0x0004u);
    if (t7 != 0u) {
        return result;
    }
    t7 = YS_OBJ(a0)->flags_108;
    t7 = (u32)(t7 & 0x0008u);
    if (t7 != 0u) {
        return result;
    }
    a0 = (u32)YS_OBJ(a0)->clsn_510_p;
    if (a0 == 0u) {
        return result;
    }
    t7 = *(u32*)a0;
    result = (u32)((s32)t7 > 0);
    return result;
}
}  // namespace n0019bb58

// ---- 0019bb98 from src/anon/batch_w68.cpp
namespace n0019bb98 {
f32 YS__OBJ__get_weight(void*) asm("YS__OBJ__get_weight");
s32 func_001c0cd8(void*) asm("func_001c0cd8");
s32 YS__OBJ__is_stop(void*) asm("YS__OBJ__is_stop");
// Returns whether the object is too heavy to be moved (no weight, flagged, in reaction, locked or stopped).
s32 YS__OBJ__is_heavy(u8* p) asm("YS__OBJ__is_heavy");
s32 YS__OBJ__is_heavy(u8* p) {
    s32 r = 0;
    if (YS__OBJ__get_weight(p) == 0.0f || (YS_OBJ(p)->flags_108 & 4) || (YS_OBJ(p)->flags_160 & 0x2000000)
        || func_001c0cd8(p) || (YS_OBJ(p)->ctl_ba60->flags_8 & 4) || YS__OBJ__is_stop(p))
        r = 1;
    return r;
}
}  // namespace n0019bb98

// ---- 0019bc38 from src/anon/batch_w1798.cpp
namespace n0019bc38 {
struct Obj_19bc38 { u8 p0[0x108]; u32 f108; u8 p1[0x570 - 0x10c]; u8* p570; u8 p2[0x7f8 - 0x574]; u32 f7f8; };
u32 get_type_19bc38(Obj_19bc38*) asm("_ZN2YS3OBJ8get_typeEv");
s32 each_coll_19bc38(Obj_19bc38*, s32, void*) asm("_ZN2YS3OBJ14each_collisionEiPKNS_14COLLISION_ELEME");
s32 battle_19bc38(void) asm("_ZN2YS6STATUS12IsBattleModeEv");
s32 attach_19bc38(Obj_19bc38*) asm("_ZN2YS3OBJ9is_attachEv");
extern u32 ys_status_flags asm("ys_status_flags");
// Returns 1 if the object can be locked on: not hidden by its rider, lock-on flag set,
// not leaving, and it has a lock-on collision; some types never can.
s32 YS__OBJ__can_lockon(Obj_19bc38* p) asm("YS__OBJ__can_lockon");
s32 YS__OBJ__can_lockon(Obj_19bc38* p) {
    switch (get_type_19bc38(p)) {
    case 8: case 13:
        if (battle_19bc38() && (ys_status_flags & 0x10000)) return 0;
    default:
        if (attach_19bc38(p) && (YS_OBJ(p->p570)->flags_588 & 0x80)) return 0;
        if (!(p->f7f8 & 0x400)) return 0;
        if (p->f108 & 0x20) return 0;
        if (each_coll_19bc38(p, 3, 0)) return 1;
    case 0: case 1: case 5:
        return 0;
    }
}
}  // namespace n0019bc38

// ---- 0019bd08 from src/anon/batch_w80.cpp
namespace n0019bd08 {
struct U1_Lock { u8 pad[4]; u32 mask; };
struct U1_Lk { u8 pad[1140]; u8 a[8]; u8 b[8]; u8 pad2[2264 - 1156]; U1_Lock* lock; };
s32 bitset_test(u8*, s32) asm("bitset_test");
s32 bitset_test_after_count(u8*, s32) asm("bitset_test_after_count");
// Returns whether collision is on for an object part, checking the lock and two bit
// sets.
s32 YS__OBJ__is_enable_collision(U1_Lk* o, s32 n) asm("YS__OBJ__is_enable_collision");
s32 YS__OBJ__is_enable_collision(U1_Lk* o, s32 n) {
    if (!o->lock) return 0;
    if (bitset_test(o->b, n)) return 1;
    if (bitset_test_after_count(o->b, n)) return 0;
    if (bitset_test(o->a, n)) return 1;
    if (bitset_test_after_count(o->a, n)) return 0;
    return (o->lock->mask & (1 << n)) != 0;
}
}  // namespace n0019bd08

// ---- 0019bdc8 from src/anon/batch_w76.cpp
namespace n0019bdc8 {
u8 has_entry12_flag_set(u8*, u32, u32) asm("has_entry12_flag_set");
u8 has_entry12_flag_clear(u8*, u32, u32) asm("has_entry12_flag_clear");
u8 YS__OBJ__is_enable_collision(u8*, u32) asm("YS__OBJ__is_enable_collision");
// Returns whether collision is on for an object, checking two override lists first.
u8 obj_is_collision_enabled_override(u8* o, u32 a, u32 b) asm("obj_is_collision_enabled_override");
u8 obj_is_collision_enabled_override(u8* o, u32 a, u32 b)
{
    u8* s = o + 1044;
    if (has_entry12_flag_set(s, a, b)) return 1;
    if (has_entry12_flag_clear(s, a, b)) return 0;
    s = o + 948;
    if (has_entry12_flag_set(s, a, b)) return 1;
    if (has_entry12_flag_clear(s, a, b)) return 0;
    return YS__OBJ__is_enable_collision(o, b);
}
}  // namespace n0019bdc8

// ---- 0019be88 from src/anon/auto80_199_queue.cpp
namespace n0019be88 {
extern "C" u32 YS_STATUS_IsBattleMode(void) asm("_ZN2YS6STATUS12IsBattleModeEv");
// When a battle-capable object is in battle mode but the game has left battle, clears
// its battle flag (0x00100000) so it goes back to relaxed.
void YS__OBJ__check_battle_to_relax(u32 a0) asm("_Z30YS__OBJ__check_battle_to_relaxj");
void YS__OBJ__check_battle_to_relax(u32 a0) {
    u32 v0 = (*(u32 (**)(u32))((u32)YS_OBJ(a0)->vtbl + 0x40))(a0);
    if (v0 == 0) {
        return;
    }
    if ((YS_OBJ(a0)->flags_588 & 4) == 0) {
        return;
    }
    if ((YS_OBJ(a0)->flags_108 & 0x00100000) == 0) {
        return;
    }
    if (YS_STATUS_IsBattleMode() != 0) {
        return;
    }
    YS_OBJ(a0)->flags_108 = YS_OBJ(a0)->flags_108 & 0xffefffff;
}
}  // namespace n0019be88

// ---- 0019bf00 from src/anon/batch_w26.cpp
namespace n0019bf00 {
inline void* operator new(unsigned int, void* p) { return p; }
s32 YS__PLAYER__is_changing(void*) asm("YS__PLAYER__is_changing");
// Returns whether the object is in battle mode: object flag 0x100000 is set, or it has flag 0x80
// (probably the player) and is changing forms.
s32 YS__OBJ__is_battle_mode(u8* o) asm("YS__OBJ__is_battle_mode");
s32 YS__OBJ__is_battle_mode(u8* o) {
    if (YS_OBJ(o)->flags_588 & 0x80) {
        if (YS__PLAYER__is_changing(o)) return 1;
    }
    u32 m = YS_OBJ(o)->flags_108 & 0x100000;
    return m != 0;
}
}  // namespace n0019bf00

// ---- 0019bf50 from src/anon/batch_w62.cpp
namespace n0019bf50 {
struct u128 { u32 w[4]; } __attribute__((aligned(16)));
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct Vq {
    union { u128 q; f32 f[4]; };
    Vq() {}
    Vq(const Vq& o) { QCOPY(this, &o); }
    void operator=(const Vq& o) { if (this != &o) QCOPY(this, &o); }
};
struct S19b {
    u8 pad[1344];
    Vq a;
    u8 pad2[64];
    Vq b;
    Vq c;
    u8 pad3[80];
    u64 w;
};
void func_00185118(S19b*) asm("func_00185118");
void dk__Octree__collisionToMap(Vq*) asm("dk__Octree__collisionToMap");
// Returns whether the object would fall at a position (no map floor under it).
s32 YS__OBJ__is_fall(S19b* p, Vq* v) asm("YS__OBJ__is_fall");
s32 YS__OBJ__is_fall(S19b* p, Vq* v) {
    func_00185118(p);
    p->b = p->a;
    p->c = *v;
    p->w &= ~1ULL;
    dk__Octree__collisionToMap(&p->b);
    return (s32)(p->w >> 32) & 1;
}
}  // namespace n0019bf50

// ---- 0019bfd0 from src/anon/batch_w1792.cpp
namespace n0019bfd0 {
struct QW1792 {
    f32 x, y, z, w;
    QW1792& operator=(const QW1792& o) {
                                 
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct Obj1792 {
    u8 pad[0x590];
    QW1792 pos;                 
    QW1792 rot;                 
    u8 pad2[0x10];
    QW1792 tgt;                 
    u8 pad3[0x30];
    u64 flags;                  
};
void func_00185118(Obj1792*, QW1792*) asm("func_00185118");
void dk__Octree__collisionToMap(QW1792*) asm("dk__Octree__collisionToMap");
// Moves the object to `v` and snaps it to the map collision; returns true if it moved
// less than 5 units, meaning it can hang there.
s32 YS__OBJ__check_hang(Obj1792* self, QW1792* v) asm("YS__OBJ__check_hang");
s32 YS__OBJ__check_hang(Obj1792* self, QW1792* v)
{
    func_00185118(self, v);
    self->pos = *v;
    self->pos.w = 1.0f;
                                  
    asm volatile("sqc2 $vf0, 0(%0)" : : "r"(&self->rot) : "memory");
    self->flags |= 1;
    dk__Octree__collisionToMap(&self->pos);
    QW1792 d;
    f32 len;
                                        
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder" : : "r"(&self->tgt), "r"(v), "r"(&d) : "memory");
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0\n\t.set reorder" : "=f"(len) : "r"(&d) : "$8", "memory");
    return len < 5.0f;
}
}  // namespace n0019bfd0

// ---- 0019c090 from src/anon/batch_w1762.cpp
namespace n0019c090 {
struct T9_1762 { u8 pad[8]; u32 f:1; bool F() { return f; } };
struct RB1762 { u32 r0:24; u32 r24:1; u32 r25:7; };
struct T10_1762 {
    u8 pad[12]; T9_1762* p; u8 pad2[0x108 - 16];
    u32 q0:23; u32 q23:1; u32 q24:8;
    u8 p3[0x160 - 0x10c];
    u32 r0:5; u32 r5:1; u32 r6:18; u32 r24:1; u32 r25:7;
                                                                                            
    bool A() { bool b = false; if (r5 || ((RB1762*)&p3[0x160 - 0x10c])->r24) b = true; return b; }
};
// Returns 1 if the object is in the air (jumping or falling).
s32 YS__OBJ__is_jump(T10_1762* a0) asm("YS__OBJ__is_jump");
s32 YS__OBJ__is_jump(T10_1762* a0) {
    s32 r = 0;
    if (a0->p->F() || a0->A() || a0->q23) r = 1;
    return r;
}
}  // namespace n0019c090

// ---- 0019c0f8 from src/anon/batch_w27.cpp
namespace n0019c0f8 {
s32 YS__OBJ__is_jump(void*) asm("YS__OBJ__is_jump");
// Returns 1 if the object is in a jump and is allowed to land.
s32 YS__OBJ__can_land(u8* p) asm("YS__OBJ__can_land");
s32 YS__OBJ__can_land(u8* p) {
    s32 r = 0;
    if (YS__OBJ__is_jump(p)) {                   
        if (!(YS_OBJ(p)->flags_160 & 0x20)) {
            u32 m = YS_OBJ(p)->ctl_ba60->flags_8 & 0x200;
            r = m == 0;
        }
    }
    return r;
}
}  // namespace n0019c0f8

// ---- 0019c158 from src/anon/batch_w1667.cpp
namespace n0019c158 {
u8 YS__OBJ__is_entry_fly(u8* p) asm("YS__OBJ__is_entry_fly");
u8 YS__OBJ__is_entry_fly(u8* p) { return (YS_OBJ(p)->entry->flags16 >> 3) & 1; }
}  // namespace n0019c158

// ---- 0019c170 from src/anon/batch_w235.cpp
namespace n0019c170 {
struct W235B { u8 p[352]; u32 fl; u8 q[1060]; u32 fl2; u8 r[644]; W235B* o2064; u8 r2[712]; f32 f; };
s32 func_0016a040(W235B*) asm("func_0016a040");
static inline bool w235_pos(f32 x) { return 0.0f < x; }
// Returns 1 if the object is "straddling" something: flag 0x800000, riding an active
// carrier, standing on a special position, or in state 15.
s32 YS__OBJ__is_straddle(W235B* o) asm("YS__OBJ__is_straddle");
s32 YS__OBJ__is_straddle(W235B* o) {
    s32 r = 0;
    W235B* p;
    if (o->fl & 0x800000) goto set;
    p = o->o2064;
    if (p) {
        if (!(p->fl & 0x10000000)) {
            if (!(p->fl2 & 0x8000)) goto set;
        }
    }
    if (o->fl2 & 2) {
        bool b = w235_pos(o->f);
        if (b) goto set;
    }
    if (func_0016a040(o) == 15) {
        set:
        r = 1;
    }
    return r;
}
}  // namespace n0019c170

// ---- 0019c218 from src/anon/batch_w1946.cpp
namespace n0019c218 {
struct A19 { u8 p0[0x140]; s32 f140; u8 p1[0x1c]; s32 f160; s32 p164; s32 f168; u8 p2[0x50c - 0x16c]; s32 f50c; u8 p3[0x9b0 - 0x510]; f32 f9b0; };
struct B19 { u16 h0; u16 p2[5]; s32 f0c; u8 p10[0x12]; u16 h22; };
s32 YS__OBJ__is_jump(A19*, B19*) asm("YS__OBJ__is_jump");
s32 func_001917c0(void) asm("func_001917c0");
static inline __attribute__((always_inline)) bool anyf_0019c218(s32 f) {
    bool v = 0;
    if (f & 4) goto s;
    if (f & 8) goto s;
    if (!(f & 0x10)) goto e;
s:
    v = 1;
e:
    return v;
}
static inline __attribute__((always_inline)) s32 h2_0019c218(A19* a, B19* b) {
    s32 r = 0;
    if (a->f9b0 <= 0.0f) {
        if (a->f140 == 0) goto one;
        if (anyf_0019c218(a->f160)) goto one;
        if ((u8)((b->f0c >> 7) & 1)) goto t4;
        if (a->f160 & 0x400) goto one;
        if (a->f168 & 0x20) goto one;
    t4:
        if (b->f0c & 4) {
        one:
            r = 1;
        }
    }
    return r;
}
static inline __attribute__((always_inline)) s32 h1_0019c218(A19* a, B19* b) {
    if ((b->f0c & 2) && YS__OBJ__is_jump(a, b)) return 0;
    if ((a->f160 & 0x20000) && a->f50c == b->h0) return 1;
    if (b->h22 != 0 && (a->f160 & 0x200000) && a->f50c == b->h22) return 1;
    if (a->f160 & 0x40000000) return 0;
    if ((u8)((b->f0c >> 4) & 1)) {
    } else if (func_001917c0()) return 0;
    if ((u8)((b->f0c >> 8) & 1) && (a->f160 & 0x80000)) return 1;
    return h2_0019c218(a, b);
}
s32 YS__OBJ__can_decide(A19* a, B19* b) asm("YS__OBJ__can_decide");
s32 YS__OBJ__can_decide(A19* a, B19* b) {
    return h1_0019c218(a, b);
}
}  // namespace n0019c218

// ---- 0019c3a8 gap function (unwritten before; flag test on +0x160)
namespace n0019c3a8 {
static inline bool g0019c3a8_bit(u32 v, u32 m) { return (v & m) != 0; }
static inline bool g0019c3a8_low(u32 f) { return g0019c3a8_bit(f, 4) || g0019c3a8_bit(f, 8) || g0019c3a8_bit(f, 0x10); }
// Returns 1 if the object can probably not be locked on (one of its lock flags is set).
u32 func_0019c3a8(u8* o) asm("func_0019c3a8");
u32 func_0019c3a8(u8* o) {
    u32 f = YS_OBJ(o)->flags_160;
    u32 r = 0;
    if ((f & 0x200000) || g0019c3a8_low(f)) r = 1;
    return r;
}
}  // namespace n0019c3a8

// ---- 0019c400 from src/yasui/libys/obj.cpp
namespace YS {  // n0019c400
u32 OBJ::is_xyzrot() {
    u32 v = YS_OBJ(this)->flags_7f8;
    v &= 0x0008u;
    return (v != 0);
}
}  // namespace YS (0019c400)

// ---- 0019c410 from src/yasui/libys/obj.cpp
namespace YS {  // n0019c410
u32 YS__BG__IsCulling(...) asm("YS__BG__IsCulling");
// Returns 1 if the object can be culled and its box is outside the view.
u32 OBJ::is_culling() {
    u32 result = 0u;
    u32 r15 = YS_OBJ(this)->flags_7f8;
    r15 = (u32)(r15 & 0x0400u);
    u32 r4 = (u32)((s32)(u32)this + (1856));
    if (r15 != 0u) {
        result = ((u32(*)(u32))YS__BG__IsCulling)(r4);
    }
    return result;
}
}  // namespace YS (0019c410)

// ---- 0019c440 from src/anon/auto200_999.cpp
namespace n0019c440 {
struct Info_0019c440 {
    u8 pad0[72];
    u16 bits0 : 5;
    u16 bit5 : 1;
    bool flag5() { return bit5; }
};
struct Obj_0019c440 {
    u8 pad0[8];
    Info_0019c440* info;  // +8
    u8 pad1[2268 - 12];
    u8 state;             // +2268
};
u32 YS__OBJ__is_pirate_shade(u32 a0, u32, u32, u32) asm("_Z24YS__OBJ__is_pirate_shadejjjj");
u32 YS__OBJ__is_pirate_shade(u32 a0, u32, u32, u32) {
    Obj_0019c440* o = (Obj_0019c440*)a0;
    return o->info->flag5() && o->state == 1;
}
}  // namespace n0019c440

// ---- 0019c470 from src/anon/tiny_jal_wrappers.cpp
namespace n0019c470 {
u32 func_0016a070(u32, u32, u32, u32) asm("_Z13func_0016a070jjjj");
// Returns whether the object's part id is 0x65.
u32 func_0019c470(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_0019c470jjjj");
u32 func_0019c470(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = func_0016a070(r4, r5, r6, r7);
    r2 = (u32)(r2 ^ 0x0065u);
    r2 = ((u32)r2 < 0x00000001u);
    return r2;
}
}  // namespace n0019c470

// ---- 0019c498 from src/anon/auto200_999.cpp
namespace n0019c498 {
struct Info_0019c498 {
    u8 pad0[8];
    u32 flags;  // +8
};
struct Obj_0019c498 {
    u8 pad0[12];
    Info_0019c498* info;  // +12
    u8 pad1[352 - 16];
    u32 f352;             // +352
    u32 f356;
    u32 f360;             // +360
};
u32 YS__OBJ__can_subjective(u32 a0) asm("_Z23YS__OBJ__can_subjectivej");
u32 YS__OBJ__can_subjective(u32 a0) {
    Obj_0019c498* o = (Obj_0019c498*)a0;
    return (o->info->flags & 0x80) && !(o->f352 & 0x4000) && !(o->f360 & 2);
}
}  // namespace n0019c498

// ---- 0019c4d0 from src/yasui/libys/obj.cpp
namespace YS {  // n0019c4d0
u32 OBJ::is_updown() {
    u32 v = YS_OBJ(this)->ctl_ba60->flags_8;
    v &= 0x8u;
    return (0u < v);
}
}  // namespace YS (0019c4d0)

// ---- 0019c4e8 from src/yasui/libys/obj.cpp
namespace YS {  // n0019c4e8
u32 OBJ::can_capture_control() {
    u32 v = YS_OBJ(this)->flags_160;
    v &= 0x0004u;
    return (v != 0);
}
}  // namespace YS (0019c4e8)

// ---- 0019c4f8 from src/anon/perm_0019c4f8.cpp
namespace n0019c4f8 {
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
s32 YS__OBJ__is_stop(u8 *) asm("YS__OBJ__is_stop");
// Returns 1 if an object cannot be used for reaction commands (disabled, leaving, hidden
// or similar flags), else 0.
s32 YS__OBJ__is_disable_rc(u8 *p) asm("YS__OBJ__is_disable_rc");
s32 YS__OBJ__is_disable_rc(u8 *p)
{
  u32 f = *((u32 *) (p + 2040));
  u32 m;
  u32 n = f & 4;
  s32 r = 0;
  if (((((n || (!(f & 0x400))) || ((*((u32 *) (p + 264))) & 0x40)) || ((*((u32 *) (p + 352))) & 0x8000000)) || YS__OBJ__is_stop(p)) || ((*((u32 *) ((*((u8 **) (p + 12))) + 8))) & 0x2000))
  {
    r = 1;
  }
  return r;
}
}  // namespace n0019c4f8

// ---- 0019c590 from src/anon/batch_w8016.c
namespace n0019c590 {
typedef struct Sum { u8 pad[0x588]; u32 w; } Sum;
s32 Sum_GetMode0(void) asm("_ZN2YS6SUMMON7GetModeEv");
// Returns whether the summon can be used now (not blocked and in summon mode 1).
s32 func_0019c590(Sum* s) asm("func_0019c590");
s32 func_0019c590(Sum* s) {
    u32 w = s->w;
    if (w & 4) return 0;
    if (w & 0x40) return 0;
    return Sum_GetMode0() == 1;
}
}  // namespace n0019c590

// ---- 0019c5d0 from src/anon/auto80_199_queue.cpp
namespace n0019c5d0 {
// Returns an object's state check result (probably whether it can be targeted), from its
// flags and helper checks.
u32 func_0019c5d0(u32 a0) asm("_Z13func_0019c5d0j");
u32 func_0019c5d0(u32 a0) {
    u32 uVar1;
    u32 s0 = a0;
    u32 t7;
    u32 t6;

    t7 = YS_OBJ(s0)->flags_10c;
    t6 = t7 & 0x100;
    t7 = t7 & 0x80;
    uVar1 = 0;
    if (t7 != 0) {
        goto LAB_TRUE;
    }
    if (t6 != 0) {
        uVar1 = 1;
        goto LAB_RET;
    }
    if (func_0019c590() != 0) {
        goto LAB_TRUE;
    }
    if (func_0019c768(s0) != 0) {
        uVar1 = 1;
        goto LAB_RET;
    }
    if (func_002be5f8() != 0) {
LAB_TRUE:
        uVar1 = 1;
    }
LAB_RET:
    return uVar1;
}
}  // namespace n0019c5d0

// ---- 0019c650 from src/anon/batch_wcx.cpp
namespace n0019c650 {
extern u8 ys_light_lights_off asm("ys_light_lights_off");
extern u32 ys_status_flags asm("ys_status_flags");
s32 func_0019c590(void) asm("func_0019c590");
s32 func_0019c768(u8*) asm("func_0019c768");
s32 func_002be5f8(void) asm("func_002be5f8");
// Lock-on: returns whether target lock is blocked (object flags, a global block, pause
// and status flags).
s32 lockon_is_blocked(u8* p) asm("lockon_is_blocked");
s32 lockon_is_blocked(u8* p)
{
    s32 r;
    u32 f = YS_OBJ(p)->flags_10c;
    u32 b = f & 0x80;
    u32 a = f & 0x200;
    r = 0;
    if (b || a || ys_light_lights_off || func_0019c590() || (ys_status_flags & 0x1000) || func_0019c768(p) || func_002be5f8()) r = 1;
    return r;
}
}  // namespace n0019c650

// ---- 0019c6f0 from src/anon/auto80_199_queue.cpp
namespace n0019c6f0 {
// Returns 1 if an object is stopped: by the Stop status, by one of two object states, or
// by a global pause check.
u32 YS__OBJ__is_stop(u32 a0) asm("_Z16YS__OBJ__is_stopj");
u32 YS__OBJ__is_stop(u32 a0) {
    u32 s0 = a0;
    u32 uVar1;

    uVar1 = 0;
    if (func_001d7b80(a0 + 0x518) != 0) {
        goto LAB_TRUE;
    }
    if (func_0019c590(s0) != 0) {
        goto LAB_TRUE;
    }
    if (func_0019c768(s0) != 0) {
        uVar1 = 1;
        goto LAB_RET;
    }
    if (func_002be5f8() != 0) {
LAB_TRUE:
        uVar1 = 1;
    }
LAB_RET:
    return uVar1;
}
}  // namespace n0019c6f0

// ---- 0019c768 from src/yasui/libys/obj.cpp
namespace YS {  // n0019c768
u32 OBJ::is_ghost() {
    u32 v = YS_OBJ(this)->flags_108;
    v &= 0x0400u;
    return (v != 0);
}
}  // namespace YS (0019c768)

// ---- 0019c778 from src/anon/batch_w82.cpp
namespace n0019c778 {
struct Vec82 {
    f32 x, y, z, w;
    Vec82& operator=(const Vec82& o)
    {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct V82z { f32 v[4]; } __attribute__((aligned(16)));
static inline f32 Dot82(const void* a, const void* b)
{
    f32 d;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvmul.xyz $vf1, $vf1, $vf2\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0"
        : "=f"(d) : "r"(a), "r"(b) : "$8", "memory");
    return d;
}
s32 YS__OBJ__can_control(u8*, u8*) asm("YS__OBJ__can_control");
void YS__OBJ__get_dir(void*, u8*) asm("YS__OBJ__get_dir");
// Returns 1 if the object can be controlled, is moving, and both its facing and movement
// point within about 45 degrees of direction `a1` (used for jump-to areas).
s32 YS__OBJ__is_jump_area(u8* a0, u8* a1) asm("YS__OBJ__is_jump_area");
s32 YS__OBJ__is_jump_area(u8* a0, u8* a1)
{
    s32 r = 0;
    Vec82 t;
    if (YS__OBJ__can_control(a0, a1) && 0.0f < YS_OBJ(a0)->movement[3]) {                             
        YS__OBJ__get_dir(&t, a0);
        if (Dot82(a1, &t) >= 0.7f && Dot82(a1, YS_OBJ(a0)->movement) >= 0.7f) r = 1;
    }
    return r;
}
}  // namespace n0019c778

// ---- 0019c838 from src/anon/batch_w28.cpp
namespace n0019c838 {
u32 YS__OBJ__is_hit_bg(void*) asm("YS__OBJ__is_hit_bg");
// Returns whether an object can be knocked back (hit a wall or flagged, and not locked).
u32 YS__OBJ__can_hitback(u8* p) asm("YS__OBJ__can_hitback");
u32 YS__OBJ__can_hitback(u8* p) {
    u32 r = 0;
    if (YS__OBJ__is_hit_bg(p) || (YS_OBJ(p)->flags_588 & 0x8000000)) {
        u32 m = YS_OBJ(p)->flags_108 & 0x80;
        r = m == 0;
    }
    return r;
}
}  // namespace n0019c838

// ---- 0019c898 from src/yasui/libys/obj.cpp
namespace YS {  // n0019c898
// Returns whether the object kind is one of the 13 mushroom (kinoko) enemies.
u32 OBJ::IsKinoko(int v) {
    u32 r4 = (u32)v;
    r4 = (u32)((s32)r4 + (-1047));
    r4 = ((u32)r4 < 0x0000000du);
    u32 result = r4;
    return result;
}
}  // namespace YS (0019c898)

// ---- 0019c8a8 from src/anon/batch_w3.cpp
namespace n0019c8a8 {
u8 func_0019c898(u32) asm("func_0019c898");
u32 func_0016a070() asm("func_0016a070");
u32 YS__OBJ__is_kinoko() asm("YS__OBJ__is_kinoko");
u32 YS__OBJ__is_kinoko() { return func_0019c898(func_0016a070()); }
}  // namespace n0019c8a8

// ---- 0019c8d0 from src/anon/batch_w27.cpp
namespace n0019c8d0 {
void func_00190128(void*) asm("func_00190128");
void func_0019ca20(void*) asm("func_0019ca20");
extern void* ys_lockon_instance asm("ys_lockon_instance");
// Lock-on constructor: clears its state and registers it as the lock-on object if none.
void YS__LOCKON__LOCKON(u32* p) asm("YS__LOCKON__LOCKON");
void YS__LOCKON__LOCKON(u32* p) {
    p[0] = 0;
    func_00190128(p + 1);
    p[6] = 0;
    p[8] = 0;
    p[11] = 0;
    func_0019ca20(p);
    ys_lockon_instance = ys_lockon_instance ? ys_lockon_instance : p;
}
}  // namespace n0019c8d0

// ---- 0019c920 from src/anon/batch_w28.cpp
namespace n0019c920 {
void func_00190128(void*) asm("func_00190128");
void func_0019ca20(void*) asm("func_0019ca20");
extern void* ys_lockon_instance asm("ys_lockon_instance");
// Lock-on reset: clears the mode, target, mark and scan, and registers this as the lock-
// on object if none.
void YS__LOCKON__reset(u8* p) asm("YS__LOCKON__reset");
void YS__LOCKON__reset(u8* p) {
    YS_LOCKON(p)->mode = 0;
    func_00190128(YS_LOCKON(p)->target);
    YS_LOCKON(p)->mark = 0;
    YS_LOCKON(p)->libra = 0;
    YS_LOCKON(p)->field_2c = 0;
    func_0019ca20(p);
    ys_lockon_instance = ys_lockon_instance ? ys_lockon_instance : p;
}
}  // namespace n0019c920

// ---- 0019c970 from src/anon/batch_w13.cpp
namespace n0019c970 {
void YS__LOCKON__release(void*) asm("YS__LOCKON__release");
extern void* ys_lockon_instance asm("ys_lockon_instance");
void lockon_unregister(void* p) asm("lockon_unregister");
void lockon_unregister(void* p) {
    YS__LOCKON__release(p);
    ys_lockon_instance = (ys_lockon_instance == p) ? 0 : ys_lockon_instance;
}
}  // namespace n0019c970

// ---- 0019c9a8 from src/anon/batch_w14.cpp
namespace n0019c9a8 {
void YS__LOCKON__release(void*) asm("YS__LOCKON__release");
extern void* ys_lockon_instance asm("ys_lockon_instance");
void LOCKON_dtor(void*) asm("_ZN2YS6LOCKOND1Ev");
void LOCKON_dtor(void* l) {
    YS__LOCKON__release(l);
    ys_lockon_instance = ys_lockon_instance == l ? 0 : ys_lockon_instance;
}
}  // namespace n0019c9a8

// ---- 0019c9e0 from src/anon/tiny_auto80_queue.cpp
namespace n0019c9e0 {
u32 dk__TargetCamera__create(...) asm("dk__TargetCamera__create");
// Links the lock-on to the player and, in mode 2, creates the target camera.
void func_0019c9e0(u32 a0, u32 player) asm("_Z13func_0019c9e0jj");
void func_0019c9e0(u32 a0, u32 player) {
    *(u32*)&YS_LOCKON(a0)->player = player;
    u32 s0 = a0;
    if ((u32)YS_LOCKON(s0)->mode == 2u) {
        dk__TargetCamera__create((u32)((s32)a0 + (4)));
    }
    YS_LOCKON(s0)->field_2c = 0u;
}
}  // namespace n0019c9e0

// ---- 0019ca20 from src/yasui/libys/lockon.cpp
namespace YS {  // n0019ca20
void LOCKON::reset_player() { reinterpret_cast<LOCKONLayout*>(this)->player = 0; }
}  // namespace YS (0019ca20)

// ---- 0019ca28 from src/anon/batch_w43.cpp
namespace n0019ca28 {
void YS__TARGET__make_collision(void*, void*) asm("YS__TARGET__make_collision");
// Sets the lock-on target and rebuilds its collision data.
void lockon_set_target(u8* p, u32* s) asm("lockon_set_target");
void lockon_set_target(u8* p, u32* s) {
    u32 buf[8];
    buf[3] = 0;
    YS_LOCKON(p)->target[0] = s[0];
    YS_LOCKON(p)->target[1] = s[1];
    YS_LOCKON(p)->target[2] = s[2];
    YS_LOCKON(p)->target[3] = s[3];
    YS_LOCKON(p)->target[4] = s[4];
    YS__TARGET__make_collision(YS_LOCKON(p)->target, buf);
    YS_LOCKON(p)->field_24 = ((u8*)buf[3])[1];
}
}  // namespace n0019ca28

// ---- 0019ca90 from src/anon/auto80_199_queue.cpp
namespace n0019ca90 {
// Locks on to a target: releases the old lock, sets the new target, starts the lock-on
// camera and marks, and probably shows the Scan info.
void func_0019ca90(u32 a0, u32 a1, u32 a2) asm("_Z13func_0019ca90jjj");
void func_0019ca90(u32 a0, u32 a1, u32 a2) {
    u32 s0 = a0;
    u32 s1 = a1;
    u32 s2 = a2;
    u32 uVar1;

    if (*(u32 *)s0 != 0) {
        YS__LOCKON__release();
    }
    *(u32 *)s0 = s1;
    if ((s2 != 0) && (func_00190140(s2) != 0)) {
        lockon_set_target(s0, s2);
    }
    if (s1 == 1) {
        goto LAB_SET_ZERO;
    }
    if (s1 == 2) {
        func_002ba2e8(7, 0);
        lockon_start_camera(s0);
        uVar1 = func_0016bff0(*(u32 *)s2);
        YS__SIGNAL__Call(0x9e, uVar1);
    }
LAB_TAIL:
    YS__LOCKON__libra(s0);
    YS__LOCKON__update_mark(s0);
    return;
LAB_SET_ZERO:
    YS_LOCKON(s0)->field_1c = 0;
    goto LAB_TAIL;
}
}  // namespace n0019ca90

// ---- 0019cb48 from src/anon/batch_w231.cpp
namespace n0019cb48 {
struct W231Ent { u32 a; u32 b; u32 c; };
struct W231Q { char p[0x108]; u32 flags; char q[0x48c - 0x10c]; W231Ent* tab; };
struct W231S { char p[4]; W231Q* q; char r[0x18]; u32 w20; u32 idx; W231Q* q28; };
void lockon_release_libra(W231S*) asm("lockon_release_libra");
u32* func_00177860(W231Q*) asm("func_00177860");
s32 YS__OBJ__is_exist(W231Q*) asm("YS__OBJ__is_exist");
u32 gauge_enemy_set_hp(u32, u32) asm("gauge_enemy_set_hp");
// Libra (scan) on the locked target: releases the old scan, and if the target allows it
// and exists, shows its HP gauge from its HP table entry.
void YS__LOCKON__libra(W231S* s) asm("YS__LOCKON__libra");
void YS__LOCKON__libra(W231S* s) {
    u32 z[5];
    z[3] = 0;
    lockon_release_libra(s);
    if (s->q28->tab) {
        if (*func_00177860(s->q28) & 0x80000) {
            if (YS__OBJ__is_exist(s->q)) {
                if (!(s->q->flags & 0x4000)) {
                    W231Ent* t = s->q->tab;
                    if (t) {
                        W231Ent* e = (W231Ent*)(s->idx * 12 + (u32)t);
                        s->w20 = gauge_enemy_set_hp(e->a, e->b);
                    }
                }
            }
        }
    }
}
}  // namespace n0019cb48

// ---- 0019cbe8 from src/anon/tiny_auto80_queue.cpp
namespace n0019cbe8 {
u32 gauge_enemy_end_thunk(...) asm("gauge_enemy_end_thunk");
// Releases the lock-on target's Libra (HP gauge) display.
void lockon_release_libra(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z20lockon_release_librajjjjjjjj");
void lockon_release_libra(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15, r16;
    r16 = r4;
    r15 = YS_LOCKON(r4)->libra;
    r4 = r15;
    if (r15 != 0u) {
        ((void(*)(u32,u32,u32,u32,u32,u32,u32,u32))gauge_enemy_end_thunk)(r4, r5, r6, r7, r8, r9, r10, r11);
        YS_LOCKON(r16)->libra = 0u;
    }
}
}  // namespace n0019cbe8

// ---- 0019cc20 from src/anon/batch_w44.cpp
namespace n0019cc20 {
void lockon_release_mark(void*) asm("lockon_release_mark");
void lockon_release_libra(void*) asm("lockon_release_libra");
void func_0019d480(void*) asm("func_0019d480");
void func_00190128(void*) asm("func_00190128");
// Lock-on: releases the target lock, its mark and its scan display.
void YS__LOCKON__release(s32* p) asm("YS__LOCKON__release");
void YS__LOCKON__release(s32* p) {
    if (*p) {
        lockon_release_mark(p);
        lockon_release_libra(p);
        if (*p == 2) func_0019d480(p);
        *p = 0;
        func_00190128(p + 1);
    }
}
}  // namespace n0019cc20

// ---- 0019cc88 from src/anon/auto80_199_queue.cpp
namespace n0019cc88 {
void func_0019ca90(u32 a0, u32 a1, u32 a2) asm("_Z13func_0019ca90jjj");
// Moves the lock-on to the next target and starts the lock-on change effect (and the
// Scan display).
void YS__LOCKON__retarget(u32 a0, u32 a1) asm("_Z20YS__LOCKON__retargetjj");
void YS__LOCKON__retarget(u32 a0, u32 a1) {
    u32 s0 = a0 + 4;
    u32 s1 = a0;
    u32 s2 = a1;
    u32 v0;
    u32 mark;

    if (func_00190680(s0) != 0) {
        return;
    }
    v0 = obj_first_target_is_active(s0);
    s0 = v0;
    v0 = obj_first_target_is_active(s2);
    if (s0 != v0) {
        func_0019ca90(s1, *(u32 *)s1, s2);
        goto LAB_TAIL;
    }
    lockon_set_target(s1, s2, s2);
    mark = YS_LOCKON(s1)->mark;
    if (mark != 0) {
        YS_LOCKON(s1)->mark = dk__LockOn__change(mark);
    }
LAB_TAIL:
    YS__LOCKON__libra(s1);
}
}  // namespace n0019cc88

// ---- 0019cd40 from src/anon/batch_w251.cpp
namespace n0019cd40 {
struct JV { f32 x, y, z, w; } __attribute__((aligned(16)));
struct JO;
typedef void (*JVF)(JV*, JO*);
struct JO { JVF* vt; };
struct JP { u8 pad[0x588]; u32 flags; };
struct JA { s32 state; JP* p; u8 pad[32]; JO* o; };
s32 func_00190140(void*) asm("func_00190140");
f32 func_00191c20(void) asm("func_00191c20");
f32 func_00191c40(void) asm("func_00191c40");
f32 YS__TARGET__get_dist(void*, JV*) asm("YS__TARGET__get_dist");
void YS__LOCKON__release(JA*) asm("YS__LOCKON__release");
// Checks whether the lock-on must be released (target gone, too far or not lockable) and
// releases it.
void YS__LOCKON__check_release(JA* a) asm("YS__LOCKON__check_release");
void YS__LOCKON__check_release(JA* a)
{
    JV t[3];
    t[0].w = 0;
    switch (a->state) {
    case 0:
        return;
    case 1:
        if (!func_00190140(&a->p)) break;
        return;
    case 2:
        if (func_00190140(&a->p)) {
            if (a->p->flags & 0x400) {
                if (!(func_00191c20() < 1.0f)) return;
            }
            JV v;
            a->o->vt[39](&v, a->o);
            f32 d = YS__TARGET__get_dist(&a->p, &v);
            if (!(func_00191c40() < d)) return;
        }
        break;
    default:
        return;
    }
    YS__LOCKON__release(a);
}
}  // namespace n0019cd40

// ---- 0019ce48 from src/anon/batch_w1720.cpp
namespace n0019ce48 {
struct W1720Rec { s32 w[5]; };
struct W1720Flags { u8 pad0[8]; u64 flags; };
struct W1720Owner { u8 pad0[0xb38]; W1720Flags* xb38; };
struct W1720Ent { u8 pad0[8]; u64 flags; u8 pad10[0x10]; u8 x20[4]; };
struct W1720Obj {
    s32 state;
    W1720Rec rec;
    s32 x18;
    f32 timer;
    u8 pad20[8];
    W1720Owner* owner;
};
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
void func_00190128(W1720Rec*) asm("func_00190128");
s32 func_00190140(W1720Rec*) asm("func_00190140");
void YS__TARGET__search_by_kind(W1720Rec*, s32, W1720Owner*) asm("YS__TARGET__search_by_kind");
W1720Rec YS__TARGET__change(f32, W1720Rec*, W1720Owner*) asm("YS__TARGET__change");
W1720Rec YS__TARGET__change_dir(W1720Rec*, W1720Owner*, void*) asm("YS__TARGET__change_dir");
W1720Ent* entry384_get(s32) asm("entry384_get");
s32 YS__OBJ__is_hit_attack(s32) asm("YS__OBJ__is_hit_attack");
s32 YS__OBJ__can_lockon(s32) asm("YS__OBJ__can_lockon");
void func_0019ca90(W1720Obj*, s32, W1720Rec*) asm("func_0019ca90");
void YS__LOCKON__release(W1720Obj*) asm("YS__LOCKON__release");
void YS__LOCKON__retarget(W1720Obj*, W1720Rec*) asm("YS__LOCKON__retarget");
s32 link28_obj_has_flag_20000000(W1720Obj*) asm("link28_obj_has_flag_20000000");
void func_002ba2e8(s32, s32) asm("func_002ba2e8");
void func_002c0688(W1720Owner*, W1720Rec*) asm("func_002c0688");
void func_0015a6c8(W1720Rec*) asm("func_0015a6c8");
// Per-frame lock-on check for an object: keeps, changes or releases the
// locked target depending on input, range and whether the target can still be
// locked.
void YS__LOCKON__check_lockon(W1720Obj* self) asm("YS__LOCKON__check_lockon");
void YS__LOCKON__check_lockon(W1720Obj* self) {
    W1720Flags* f = self->owner->xb38;
    s32 next = -1;
    W1720Rec rec;
    func_00190128(&rec);
    W1720Ent* ent = entry384_get(0);
    s32 state = self->state;
    switch (state) {
    case 0:
        if (f->flags & 0x800) {
            next = 4;
            state = 2;
        } else if (link28_obj_has_flag_20000000(self) == 0) {
            next = 6;
            state = 1;
        }
        break;
    case 1:
        if (f->flags & 0x800) {
            rec = self->rec;
            func_0019ca90(self, 2, &rec);
        } else if (self->timer > 0.0f && YS__OBJ__is_hit_attack(self->rec.w[0]) != 0) {
            self->timer -= dk_vsync_func_frame_time;
        } else {
            YS__TARGET__search_by_kind(&rec, 6, self->owner);
            if (func_00190140(&rec) != 0) {
                YS__LOCKON__retarget(self, &rec);
            } else {
                YS__LOCKON__release(self);
            }
        }
        break;
    case 2: {
        W1720Rec* cur = &self->rec;
        if (YS__OBJ__can_lockon(cur->w[0]) == 0 || (f->flags & 0x800)) {
            func_002ba2e8(8, 0);
            YS__LOCKON__release(self);
        } else if (link28_obj_has_flag_20000000(self) != 0) {
            if (ent->flags & 0xf0000) {
                rec = YS__TARGET__change_dir(cur, self->owner, ent->x20);
                if (func_00190140(&rec) != 0) {
                    YS__LOCKON__retarget(self, &rec);
                    func_002c0688(self->owner, &rec);
                }
            }
        } else {
            if (f->flags & (1ull << 36)) {
                rec = YS__TARGET__change(-1.0f, cur, self->owner);
            } else if (f->flags & (1ull << 37)) {
                rec = YS__TARGET__change(1.0f, cur, self->owner);
            } else {
                break;
            }
            if (func_00190140(&rec) != 0) {
                YS__LOCKON__retarget(self, &rec);
                func_0015a6c8(&rec);
            }
        }
        break;
    }
    }
    if (next != -1) {
        YS__TARGET__search_by_kind(&rec, next, self->owner);
        if (func_00190140(&rec) != 0) {
            if (state == self->state) {
                YS__LOCKON__retarget(self, &rec);
            } else {
                func_0019ca90(self, state, &rec);
            }
        }
    }
}
}  // namespace n0019ce48

// ---- 0019d188 from src/anon/batch_w64.cpp
namespace n0019d188 {
typedef s32 (*IFn)(void*);
s32 func_001c8ab0(u8*) asm("func_001c8ab0");
extern u32 ys_status_flags asm("ys_status_flags");
void YS__LOCKON__release(u8*) asm("YS__LOCKON__release");
void YS__LOCKON__check_release(u8*) asm("YS__LOCKON__check_release");
void YS__LOCKON__check_lockon(u8*) asm("YS__LOCKON__check_lockon");
void YS__LOCKON__update_mark(u8*) asm("YS__LOCKON__update_mark");
// Updates the L1/R1 lock-on: releases it when not allowed or the target is gone,
// otherwise checks release, new targets and the mark.
void YS__LOCKON__exec(u8* p) asm("YS__LOCKON__exec");
void YS__LOCKON__exec(u8* p) {
    u8* o;
    if (func_001c8ab0(p) == 1 || (ys_status_flags & 0x4000) || !(o = (u8*)YS_LOCKON(p)->player) ||
        (YS_OBJ(o)->ctl_ba60->flags_8 & 0x20000)) {
        YS__LOCKON__release(p);
        return;
    }
    if (((IFn)YS_OBJ(o)->vtbl[16])(o)) {
        YS__LOCKON__check_release(p);
        YS__LOCKON__check_lockon(p);
    }
    YS__LOCKON__update_mark(p);
}
}  // namespace n0019d188

// ---- 0019d228 from src/anon/tiny_auto80_queue.cpp
namespace n0019d228 {
u32 dk__LockOn__end(...) asm("dk__LockOn__end");
// Lock-on: ends the lock mark effect if one is shown and forgets it.
void lockon_release_mark(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z19lockon_release_markjjjjjjjj");
void lockon_release_mark(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15, r16;
    r16 = r4;
    r15 = YS_LOCKON(r4)->mark;
    r4 = r15;
    if (r15 != 0u) {
        ((void(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__LockOn__end)(r4, r5, r6, r7, r8, r9, r10, r11);
        YS_LOCKON(r16)->mark = 0u;
    }
}
}  // namespace n0019d228

// ---- 0019d260 from src/anon/batch_w250.cpp
namespace n0019d260 {
struct Q { u8 pad[0x588]; u32 f588; u8 pad2[0xac8-0x58c]; s32 fac8; s32 facc; };
struct Obj;
struct ObjVt { void* s[7]; void (*f7)(Obj*, void*); };
struct Obj { ObjVt* vt; };
struct P { s32 mode; Q* q; u8 pad[0x10]; Obj* obj; u8 pad2[8]; s32 x24; u8 pad3[4]; u32 x2c; };
Obj* lockon_pool_start(s32) asm("lockon_pool_start");
void YS__TARGET__get_pos(void*, Q**) asm("YS__TARGET__get_pos");
void func_0013e520(Obj*, s32) asm("func_0013e520");
void lockon_release_mark(P*) asm("lockon_release_mark");
// Updates the lock-on mark: releases or starts the mark effect and moves it to the
// locked target's position.
void YS__LOCKON__update_mark(P* p) asm("YS__LOCKON__update_mark");
void YS__LOCKON__update_mark(P* p) {
  u32 m = p->x2c & 1;
  if (m) {
    lockon_release_mark(p);
  } else {
    switch (p->mode) {
    case 2:
      if (!p->obj) p->obj = lockon_pool_start(p->x24 == 0 ? 27 : 23);
      break;
    case 1:
      if (!p->obj) p->obj = lockon_pool_start(p->x24 == 0 ? 5 : 1);
      break;
    default:
      lockon_release_mark(p);
      break;
    }
  }
  if (p->obj) {
    u8 buf[16] __attribute__((aligned(16)));
    YS__TARGET__get_pos(buf, &p->q);                  
    p->obj->vt->f7(p->obj, buf);
    s32 flag = 0;
    Q* q = p->q;
    if (q->f588 & 2) {
      if (q->fac8 > 0 || q->facc > 0) flag = 1;
    }
    func_0013e520(p->obj, flag);
  }
}
}  // namespace n0019d260

// ---- 0019d358 from src/yasui/libys/lockon.cpp
namespace YS {  // n0019d358
// Auto lock: in mode 1, copies field_68 of the player's field_130 object into the lock value.
void LOCKON::auto_lock() {
    if (reinterpret_cast<LOCKONLayout*>(this)->mode != 1) {
        return;
    }
    u32 target = (u32)YS_LOCKON(this)->player;
    YsObjSub130* obj = (YsObjSub130*)YS_OBJ(target)->field_130_ba60;
    reinterpret_cast<LOCKONLayout*>(this)->lock_value = obj->field_68;
}
}  // namespace YS (0019d358)

// ---- 0019d380 from src/anon/batch_w11.cpp
namespace n0019d380 {
struct G19d { u32 pad0; s32 a; u8 pad8[24]; s32 v; s32 b; };
extern G19d* ys_lockon_instance asm("ys_lockon_instance");
// Returns the lock-on value when its two keys match, else 0.
s32 match_global_entry(s32 a, s32 b) asm("match_global_entry");
s32 match_global_entry(s32 a, s32 b) {
    G19d* g = ys_lockon_instance;
    s32 v = g->v;
    if (v != 0 && g->a == a && g->b == b) return v;
    return 0;
}
}  // namespace n0019d380

// ---- 0019d3b8 from src/anon/tiny_auto80_queue.cpp
namespace n0019d3b8 {
u32 dk__GAUGE_ENEMY__damage(...) asm("dk__GAUGE_ENEMY__damage");
u32 match_global_entry(...) asm("match_global_entry");
// Lock-on: tells the enemy HP gauge of the target that it took damage.
void YS__LOCKON__Damage(u32 a0, u32 a1, u32 a2) asm("_Z18YS__LOCKON__Damagejjj");
void YS__LOCKON__Damage(u32 a0, u32 a1, u32 a2) {
    u32 s0 = a2;
    u32 v0 = match_global_entry(a0, a1);
    a0 = v0;
    a1 = s0;
    if (v0 != 0u) {
        dk__GAUGE_ENEMY__damage(a0, a1);
        return;
    }
}
}  // namespace n0019d3b8

// ---- 0019d3f8 from src/anon/tiny_auto80_queue.cpp
namespace n0019d3f8 {
u32 dk__GAUGE_ENEMY__cure(...) asm("dk__GAUGE_ENEMY__cure");
u32 match_global_entry(...) asm("match_global_entry");
// Lock-on: tells the enemy HP gauge of the target that it was healed.
void YS__LOCKON__Cure(u32 a0, u32 a1, u32 a2) asm("_Z16YS__LOCKON__Curejjj");
void YS__LOCKON__Cure(u32 a0, u32 a1, u32 a2) {
    u32 s0 = a2;
    u32 v0 = match_global_entry(a0, a1);
    a0 = v0;
    a1 = s0;
    if (v0 != 0u) {
        dk__GAUGE_ENEMY__cure(a0, a1);
        return;
    }
}
}  // namespace n0019d3f8

// ---- 0019d438 from src/anon/batch_w27.cpp
namespace n0019d438 {
s32 link28_obj_has_flag_20000000(void*) asm("link28_obj_has_flag_20000000");
void func_002c0688(u32, void*) asm("func_002c0688");
void dk__TargetCamera__create(void*, void*) asm("dk__TargetCamera__create");
// Starts the lock-on camera: the world map one on the world map, else the target camera.
void lockon_start_camera(u8* p) asm("lockon_start_camera");
void lockon_start_camera(u8* p) {
    if (link28_obj_has_flag_20000000(p)) {
        func_002c0688((u32)YS_LOCKON(p)->player, YS_LOCKON(p)->target);
    } else {
        dk__TargetCamera__create(YS_LOCKON(p)->target, YS_LOCKON(p)->target);
    }
}
}  // namespace n0019d438

// ---- 0019d480 from src/anon/tiny_auto80_queue.cpp
namespace n0019d480 {
u32 dk__TargetCamera__destroy(...) asm("dk__TargetCamera__destroy");
u32 link28_obj_has_flag_20000000(...) asm("link28_obj_has_flag_20000000");
u32 worldmap__LockOnCamera__end(...) asm("worldmap__LockOnCamera__end");
// Ends the lock-on camera: the world map one when on the world map, else the target camera.
void func_0019d480(void) asm("_Z13func_0019d480v");
void func_0019d480(void) {
    if (link28_obj_has_flag_20000000() != 0u) {
        worldmap__LockOnCamera__end();
        return;
    }
    dk__TargetCamera__destroy();
}
}  // namespace n0019d480

// ---- 0019d4a8 from src/anon/tiny_auto80_queue.cpp
namespace n0019d4a8 {
u32 YS__OBJ__is_exist(...) asm("YS__OBJ__is_exist");
u32 link28_obj_has_flag_20000000(...) asm("link28_obj_has_flag_20000000");
// Returns 1 if the object linked at offset 0x28 still exists and has flag 0x20000000 set
// in its word at 0x588, otherwise 0.
u32 link28_obj_has_flag_20000000(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("link28_obj_has_flag_20000000");
u32 link28_obj_has_flag_20000000(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15, r16, r17;
    r16 = r4;
    r17 = 0u;
    r4 = ((u32*)(u32)r4)[10];
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ__is_exist)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x2000u << 16);
    if (r2 != 0u) {
        r13 = ((u32*)(u32)r16)[10];
        r14 = ((u32*)(u32)r13)[354];
        r14 = (u32)(r14 & r15);
        r17 = ((u32)0u < (u32)r14);
    }
    r2 = r17;
    return r2;
}
}  // namespace n0019d4a8

// ---- 0019d4f8 from src/anon/batch_w1725.cpp
namespace n0019d4f8 {
void recom_clear(void* p) asm("recom_clear");
// Reaction command entry init: clears two fields and then the rest of the entry (recom_clear).
void YS__RECOM__init(u8* p) asm("YS__RECOM__init");
void YS__RECOM__init(u8* p) {
    YS_RECOM(p)->field_4 = 0;
    YS_RECOM(p)->field_8 = 0;
    recom_clear(p);
}
}  // namespace n0019d4f8

// ---- 0019d518 from src/anon/batch_w1669.cpp
namespace n0019d518 {
void func_001bc688(void*) asm("_ZN2YS12COMMAND_SLOT5clearEv");
void func_00190128(void*) asm("func_00190128");
void recom_clear(u8* p) asm("recom_clear");
void recom_clear(u8* p) {
    func_001bc688(&YS_RECOM(p)->slot);
    func_00190128(YS_RECOM(p)->target);
}
}  // namespace n0019d518

// ---- 0019d548 from src/anon/tiny_auto80_queue.cpp
namespace n0019d548 {
u32 dk__LockOn__end(...) asm("dk__LockOn__end");
// Reaction command cleanup: when it holds a lock-on (field 8), ends it with dk__LockOn__end and
// clears fields 4 and 8.
void recom_end_effect(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z16recom_end_effectjjjjjjjj");
void recom_end_effect(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15, r16;
    r16 = r4;
    r15 = *(u32*)((u32)r4 + (s32)(8));
    r4 = r15;
    if (r15 != 0u) {
        ((void(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__LockOn__end)(r4, r5, r6, r7, r8, r9, r10, r11);
        *(u32*)((u32)r16 + (s32)(4)) = 0u;
        *(u32*)((u32)r16 + (s32)(8)) = 0u;
    }
}
}  // namespace n0019d548

// .rodata table at 0x36d3b8 (read by 0x19d588 through its extern; no code loads it directly)
extern "C" const s32 recom_lockon_types[9] = { 50, 52, 54, 56, 58, 60, 62, 64, 66 };

// ---- 0019d588 from src/anon/batch_w41.cpp
namespace n0019d588 {
struct W41S19 { u32 f0; s32 id; u32 res; };
void recom_end_effect(W41S19*) asm("recom_end_effect");
u32 lockon_pool_start(u32) asm("lockon_pool_start");
extern u32 recom_lockon_types[] asm("recom_lockon_types");
// Reaction command: sets its id, ending the old effect when the id changes and starting the effect
// for a nonzero id when none is running.
void recom_set_id(W41S19* p, s32 id) asm("recom_set_id");
void recom_set_id(W41S19* p, s32 id) {
    if (id != p->id) recom_end_effect(p);
    if (id != 0 && p->res == 0) p->res = lockon_pool_start(recom_lockon_types[id - 1]);
    p->id = id;
}
}  // namespace n0019d588

// ---- 0019d5f8 from src/anon/batch_w260.cpp
namespace n0019d5f8 {
struct W260B20 { union { int w[5]; u8 c; }; };
struct W260Hdr { u16 h0; u16 h2; u8 b4; u8 b5; u8 b6, b7; W260B20* p8; };
struct W260Ent { u8 pad[12]; W260B20 d; u8 pad2[4]; W260Hdr hdr; };
struct W260Z { u8 pad[12]; int f12; u8 pad2[20]; u8 b36; };
W260Z* w260_u_call4(int) asm("_Z21YS__COMMAND_ELEM__Getjjjj");
int w260_is_same(void*, void*) asm("_ZNK2YS6TARGET7is_sameERKS0_");
void recom_end_effect(W260Ent*) asm("recom_end_effect");
void recom_set_id(W260Ent*, int) asm("recom_set_id");
// Reaction command: starts or updates a reaction command entry from its header, ending
// the old effect when it changed.
void YS__RECOM__start(W260Ent* e, W260Hdr* h) asm("YS__RECOM__start");
void YS__RECOM__start(W260Ent* e, W260Hdr* h)
{
    W260Z* z = w260_u_call4(h->h2);
    if (e->hdr.h2 != h->h2 || !w260_is_same(&e->d, h->p8)) recom_end_effect(e);
    if (e->hdr.h2 == h->h2 && e->hdr.b5 != h->b5 && e->hdr.b5 == 8 && (u8)((z->f12 >> 3) & 1)) h->h0 |= 2;
    e->hdr = *h;
    __builtin_memcpy(&e->d, h->p8, 20);
    e->hdr.p8 = &e->d;
    recom_set_id(e, h->b5 == 8 ? 0 : z->b36);
}
}  // namespace n0019d5f8

// ---- 0019d720 from src/anon/batch_w8.cpp
namespace n0019d720 {
void recom_end_effect(void*) asm("recom_end_effect");
void YS__RECOM__init(void*) asm("YS__RECOM__init");
void recom_release_and_init(void* p) asm("recom_release_and_init");
void recom_release_and_init(void* p) {
    recom_end_effect(p);
    YS__RECOM__init(p);
}
}  // namespace n0019d720

// ---- 0019d748 from src/anon/batch_w24.cpp
namespace n0019d748 {
s32 YS__PROGRESS__CanRc(u32*) asm("YS__PROGRESS__CanRc");
// Returns whether a reaction command is allowed now and enabled.
s32 recom_can_rc(u32* p) asm("recom_can_rc");
s32 recom_can_rc(u32* p) {
    s32 r = 0;
    if (YS__PROGRESS__CanRc(p)) {
        u32 m = p[8] & 1;
        r = m != 0;
    }
    return r;
}
}  // namespace n0019d748

// ---- 0019d790 from src/anon/batch_w2352_gnsa.cpp
namespace n0019d790 {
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
struct Obj { u8 pad[0x7f8]; u32 flags; };
struct Tgt { Obj* obj; u8 pad[0x10]; s32 f14; u8 pad2[0x8]; };
struct Slot { u8 pad[0xc]; };
struct Buf {
    void* owner;            
    Slot slot;              
    Tgt tgt;                
    u8 pad[0x60 - 0x30];
};
struct Sub0c { u8 pad[8]; u32 f8; };
struct Q {
    u8 pad[0xc];
    Sub0c* f0c;              
    u8 pad1[0x168 - 0x10];
    u32 f168;                 
    u8 pad2[0x508 - 0x16c];
    void* path;               
    u8 pad3[0xb50 - 0x50c];
    s32 fb50;                 
};
struct P { u8 pad[0x9e0]; Q* q; };
typedef void (*VFn)(void*, V);
struct VObj { VFn* vt; };
bool tgt_exist(Tgt*) asm("_ZNK2YS6TARGET8is_existEv");
void tgt_setobj(Tgt*, void*, s32) asm("_ZN2YS6TARGET7set_objEPNS_3OBJEi");
bool slot_exist(Slot*) asm("_ZN2YS12COMMAND_SLOT8is_existEv");
V path_pos(void*) asm("_ZN2Ti4Path15get_current_posEv");
s32 recom_can_rc(u8*) asm("recom_can_rc");
void YS__RECOM__release(Buf*, u8*) asm("YS__RECOM__release");
void YS__RC_SEARCHER__exec(Buf*) asm("YS__RC_SEARCHER__exec");
void YS__RECOM__start(u8*, Slot*) asm("YS__RECOM__start");
void recom_release_and_init(u8*) asm("recom_release_and_init");
void YS__SAVEPOINT__recover(Obj*) asm("YS__SAVEPOINT__recover");
void* YS__OBJ__SearchByEntry(s32) asm("YS__OBJ__SearchByEntry");
void func_00190128(Tgt*) asm("func_00190128");
V YS__TARGET__get_pos(Tgt*) asm("YS__TARGET__get_pos");
static inline bool hasobj(u8* s) { bool r = false; if (tgt_exist((Tgt*)YS_RECOM(s)->target)) r = ((Tgt*)YS_RECOM(s)->target)->obj != 0; return r; }
static inline bool is6(Q* q) { return q->fb50 == 6; }
static inline bool low(u8* s) { return YS_RECOM(s)->slot.state < 4; }
#define SELF_P(s)   (*(P**)&YS_RECOM(s)->owner)
#define SELF_VO(s)  (*(VObj**)&YS_RECOM(s)->field_8)
#define SELF_TGT(s) ((Tgt*)YS_RECOM(s)->target)
#define SELF_ID(s)  (YS_RECOM(s)->slot.id)
#define SELF_ST(s)  (YS_RECOM(s)->slot.state)
// Per-frame update of the reaction command: searches for an available reaction command
// and starts it, or releases it when it is no longer possible.
void YS__RECOM__exec(u8* self) asm("YS__RECOM__exec");
void YS__RECOM__exec(u8* self)
{
    Buf b;
    if (!recom_can_rc(self)) return;
    YS__RECOM__release(&b, self);
    YS__RC_SEARCHER__exec(&b);
    if (slot_exist(&b.slot)) {
        bool has;
        Q* q;
        YS__RECOM__start(self, &b.slot);
        has = hasobj(self);
        if (has) SELF_TGT(self)->obj->flags |= 0x2000;
        q = SELF_P(self)->q;
        if (is6(q) || (q->f0c->f8 & 0x8000) || (q->f168 & 0x80)) SELF_ST(self) = 5;
    } else {
        recom_release_and_init(self);
    }
    if (low(self) && SELF_ID(self) == 55) YS__SAVEPOINT__recover(SELF_TGT(self)->obj);
    if (b.tgt.f14 > 0 && (b.tgt.f14 & 0x40000000)) SELF_ST(self) = 5;
    if (SELF_VO(self)) {
        V pos;
        switch (SELF_ID(self)) {
        case 440:
        case 464: {
            void* o = YS__OBJ__SearchByEntry(1762);
            if (o) {
                Tgt t;
                func_00190128(&t);
                tgt_setobj(&t, o, 0);
                pos = YS__TARGET__get_pos(&t);
            } else {
                pos = YS__TARGET__get_pos(SELF_TGT(self));
            }
            break;
        }
        case 523:
            pos = path_pos(SELF_P(self)->q->path);
            break;
        default:
            pos = YS__TARGET__get_pos(SELF_TGT(self));
            break;
        }
        SELF_VO(self)->vt[7](SELF_VO(self), pos);
    }
}
}  // namespace n0019d790

// ---- 0019d9d8 gap function (unwritten C2 copy of the ctor at 0x19da20)
namespace n0019d9d8 {
void func_001bc688(void*) asm("func_001bc688");
void func_00190128(void*) asm("func_00190128");
// Reaction command release copy: releases the command slot and target and resets its
// priority.
void func_0019d9d8(u8* o, u32 a) asm("func_0019d9d8");
void func_0019d9d8(u8* o, u32 a) {
    *(u32*)o = a;
    YS_RCS(o)->slot = 0;
    func_001bc688(&YS_RCS(o)->slot);
    func_00190128(YS_RCS(o)->target);
    YS_RCS(o)->field_3c = 0;
    YS_RCS(o)->sub_priority = -1;
    *(u32*)&YS_RCS(o)->priority = 0;
}
}  // namespace n0019d9d8

// ---- 0019da20 from src/anon/batch_w25.cpp
namespace n0019da20 {
void func_001bc688(void*) asm("func_001bc688");
void func_00190128(void*) asm("func_00190128");
// Reaction command: releases the command slot and target and resets its priority.
void YS__RECOM__release(u8* o, u32 a) asm("YS__RECOM__release");
void YS__RECOM__release(u8* o, u32 a) {
    *(u32*)o = a;
    YS_RCS(o)->slot = 0;
    func_001bc688(&YS_RCS(o)->slot);
    func_00190128(YS_RCS(o)->target);
    YS_RCS(o)->field_3c = 0;
    YS_RCS(o)->sub_priority = -1;
    *(u32*)&YS_RCS(o)->priority = 0;
}
}  // namespace n0019da20

// ---- 0019da68 from src/anon/batch_w1883.cpp
namespace n0019da68 {
struct QV { f32 x, y, z, w; } __attribute__((aligned(16)));
struct S20 { s32 v[5]; };
static inline __attribute__((always_inline)) QV vsub_w1883(const QV& p, const QV* q) {
    QV d;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&d), "r"(&p), "r"(q) : "memory");
    return d;
}
void YS__COMMAND_SLOT__set(u8*, u8*, u8*, u8*, s32) asm("YS__COMMAND_SLOT__set");
QV YS__TARGET__get_pos(u8*) asm("YS__TARGET__get_pos");
QV* YS__OBJ__get_pos(u8*) asm("YS__OBJ__get_pos");
// Sets a reaction command candidate: copies the target, fills the command slot, stores
// the priorities and lowers the priority (bit 0x40000000) when the target is beyond the
// command's range.
void YS__RC_SEARCHER__set(u8* a0, u8* commandRec, u8* a2, s32 a3, s32 a4) asm("YS__RC_SEARCHER__set");
void YS__RC_SEARCHER__set(u8* a0, u8* commandRec, u8* a2, s32 a3, s32 a4) {
    u8* o = (u8*)YS_RCS(a0)->owner->command->owner;
    *(S20*)YS_RCS(a0)->target = *(S20*)a2;
    YS__COMMAND_SLOT__set((u8*)&YS_RCS(a0)->slot, commandRec, o, (u8*)YS_RCS(a0)->target, 1);
    YS_RCS(a0)->sub_priority = a4;
    YS_RCS(a0)->priority = a3;
    if (a3 != 0xc9 && ((s32)YS_OBJ(o)->flags_588 & 0x80)) {
        YS_OBJ(o)->field_b48 = 0;
    }
    if (((YsCommandRec*)commandRec)->range != 0 && YS_RCS(a0)->sub_priority <= 0x3fffffff) {
        QV d = vsub_w1883(YS__TARGET__get_pos(a2), YS__OBJ__get_pos(o));
        f32 len;
        d.y = 0;
                                                                      
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0" : "=f"(len) : "r"(&d) : "$8", "memory");
        if ((f32)((YsCommandRec*)commandRec)->range < len) {
            YS_RCS(a0)->sub_priority |= 0x40000000;
        }
    }
}
}  // namespace n0019da68

// ---- 0019dbc0 from src/anon/batch_w269.cpp
namespace n0019dbc0 {
#define QCOPYL269(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct LV269 {
    f32 x, y, z, w;
    LV269() {}
    LV269(const LV269& o) { QCOPYL269(this, &o); }
    LV269& operator=(const LV269& o) { if (this != &o) QCOPYL269(this, &o); return *this; }
} __attribute__((aligned(16)));
static inline LV269 operator*(const LV269& a, f32 k) {
    LV269 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "f"(k) : "$8", "memory");
    return r;
}
static inline LV269 operator+(const LV269& a, const LV269& b) {
    LV269 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
struct NM269 {
    f32 m[16];
    NM269() {}
    NM269& operator=(const NM269& o) {
        if (this != &o)
            asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                         "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                         : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
u16* YS__COMMAND_ELEM__Get(s32) asm("YS__COMMAND_ELEM__Get");
s32 YS__COMMAND_ELEM__can_use(u16*, s32) asm("YS__COMMAND_ELEM__can_use");
s32 YS__SELECTOR__GetCurrent(void) asm("YS__SELECTOR__GetCurrent");
s32 func_00190140(u32*) asm("func_00190140");
s32 YS__OBJ__is_disable_rc(u32) asm("YS__OBJ__is_disable_rc");
void YS__RC_SEARCHER__set(u8*, u16*, u32*, s32, s32) asm("YS__RC_SEARCHER__set");
// Sets a reaction command for the searcher when its command element can be used and has
// the higher priority. Returns nonzero if set.
s32 YS__RC_SEARCHER__check_set(u8* a0, s32 a1, u32* a2, s32 a3, s32 a4) asm("YS__RC_SEARCHER__check_set");
s32 YS__RC_SEARCHER__check_set(u8* a0, s32 a1, u32* a2, s32 a3, s32 a4) {
    if (a3 >= YS_RCS(a0)->priority) {
        if (a3 != YS_RCS(a0)->priority) goto body;
        if (a4 < YS_RCS(a0)->sub_priority) goto body;
    }
    return 0;
body:
    u16* v = YS__COMMAND_ELEM__Get(a1);
    if (a3 != 201) {
        s32 k = (s32)YS_RCS(a0)->owner->command->owner;
        if (!YS__COMMAND_ELEM__can_use(v, k)) return 0;
        if (*v == 30 || *v == 604) {
            if (YS__SELECTOR__GetCurrent()) return 0;
        }
        if (*v != 456) {
            u32 ok = 0;
            if (func_00190140(a2)) ok = *a2 != 0;
            if ((u8)ok) {
                if (YS__OBJ__is_disable_rc(*a2)) return 0;
            }
        }
    }
    YS__RC_SEARCHER__set(a0, v, a2, a3, a4);
    return 1;
}
}  // namespace n0019dbc0

// ---- 0019dd10 from src/anon/batch_w1984_nsa.cpp
namespace n0019dd10 {
struct TgtD { u8 pad[32]; };
extern s32 ys_status_flags asm("ys_status_flags");
void func_00190128(void*) asm("func_00190128");
void dd_set_obj(TgtD*, u32, s32) asm("_ZN2YS6TARGET7set_objEPNS_3OBJEi");
s32 YS__OBJ__is_disable_rc(u8*) asm("YS__OBJ__is_disable_rc");
s32 YS__RC_SEARCHER__check_set(u8* a0, s32 a1, void* a2, s32 a3, s32 a4) asm("YS__RC_SEARCHER__check_set");
u8* dd_get_override(void*, s32) asm("_ZN2YS14PLAYER_COMMAND12get_overrideEi");
s32 dd_is_exec(void) asm("_ZN2YS5LIMIT6IsExecEv");
u8* YS__OBJ__search_collision(void* a, s32 b, s32 id) asm("YS__OBJ__search_collision");
void YS__COLLISION__set(u8*, u8*, u8*) asm("YS__COLLISION__set");
void YS__RC_SEARCHER__check_all_obj(u8*) asm("YS__RC_SEARCHER__check_all_obj");
void YS__RC_SEARCHER__check_magic(u8*) asm("YS__RC_SEARCHER__check_magic");
s32 dd_is_exist(u8*) asm("_ZN2YS12COMMAND_SLOT8is_existEv");
s32 dd_is_pinch(u32) asm("_ZNK2YS5SHEET8is_pinchEv");
s32 YS__RC_SEARCHER__check_auto_summon(u8*, u8*) asm("YS__RC_SEARCHER__check_auto_summon");
s32 lockon_can_auto_lock(u8*, u8*) asm("lockon_can_auto_lock");
void YS__RC_SEARCHER__set_limit_auto_command(u8*, u8*) asm("YS__RC_SEARCHER__set_limit_auto_command");
struct Sub140 { u8 pad[32]; u32 flags; u8 pad2[216]; u32 obj; };
// Searches for a reaction command: checks the objects near the player that allow one
// (overrides and collision), and sets the best one found.
void YS__RC_SEARCHER__exec(u8* self) asm("YS__RC_SEARCHER__exec");
void YS__RC_SEARCHER__exec(u8* self)
{
    TgtD tgt;
    u8* ob = (u8*)YS_RCS(self)->owner->command->owner;
    func_00190128(&tgt);
    if (YS__OBJ__is_disable_rc(ob)) return;
    if (ys_status_flags & 0x4000) return;
    if (YS_OBJ(ob)->flags_588 & 0x80) {
        s32 a1 = YS_OBJ(ob)->field_b48;
        if (a1 && YS__RC_SEARCHER__check_set(self, a1, ob + 0x9f4, 201, 0)) self[9] = 8;
    }
    {
        u8* v = dd_get_override(**(void***)self, 1);
        if (v) YS__RC_SEARCHER__check_set(self, ((YsCommandOverride*)v)->command_id, ((YsCommandOverride*)v)->target, 203, 0);
    }
    Sub140* sub = (Sub140*)(ob + 0x140);
    if (YS_OBJ(ob)->flags_160 & 0x100000) {
        dd_set_obj(&tgt, sub->obj, 0);
        if (YS__RC_SEARCHER__check_set(self, YS_OBJ(ob)->field_50c, &tgt, 204, 0)) self[9] = 7;
    }
    if (dd_is_exec()) return;
    if (YS_OBJ(ob)->flags_588 & 0x2000000) return;
    {
        u8* t = YS__OBJ__search_collision(ob, 1, -1);
        if (t) {
            YS__COLLISION__set(self + 48, ob, t);
            YS__RC_SEARCHER__check_all_obj(self);
            YS__RC_SEARCHER__check_magic(self);
        }
    }
    {
        s32 f = YS_RCS(self)->sub_priority;
        if (f >= 0 && (f & 0x40000000)) self[9] = 5;
    }
    if (dd_is_exist(self + 4)) return;
    if (!(YS_OBJ(ob)->flags_588 & 0x80)) return;
    if (YS_OBJ(ob)->flags_160 & 0x4000) return;
    if (!dd_is_pinch((u32)YS_OBJ(ob)->command->stack_u8)) return;
    if (YS__RC_SEARCHER__check_auto_summon(self, ob)) return;
    if (lockon_can_auto_lock(self, ob)) return;
    YS__RC_SEARCHER__set_limit_auto_command(self, ob);
}
}  // namespace n0019dd10

// ---- 0019df08 from src/anon/batch_w1721_nsa.cpp
namespace n0019df08 {
struct W1721V4 {
    f32 x, y, z, w;
    W1721V4() {}
    W1721V4& operator=(const W1721V4& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    W1721V4 operator-(const W1721V4& o) const {
        W1721V4 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "r"(&o) : "memory");
        return r;
    }
    f32 dot(const W1721V4& o) const {
        f32 r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvmul.xyz $vf1, $vf1, $vf2\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0" : "=f"(r) : "r"(this), "r"(&o) : "$8", "memory");
        return r;
    }
    f32 normalize() {
        f32 len;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)" : "=f"(len) : "r"(this) : "$8", "memory");
        return len;
    }
} __attribute__((aligned(16)));
struct W1721Target;
struct W1721Obj { u8 pad0[0x588]; s32 flags; u8 pad58c[0xb40 - 0x58c]; u8* b40; };
struct W1721Owner { u8 pad0[0x9e0]; W1721Obj* obj; };
struct W1721Head { W1721Owner* owner; };
struct W1721Self { W1721Head* head; u8 pad4[0x3c]; W1721V4 pos; };
struct W1721Param { u8 pad0[0xc]; s32 flags; f32 angle; f32 cone; f32 range; };
static inline bool W1721_lt(f32 a, f32 b) { return a < b; }
s32 func_00190680(W1721Target*, void*) asm("_ZNK2YS6TARGET7is_sameERKS0_");
W1721V4 YS__TARGET__get_pos(W1721Target*) asm("YS__TARGET__get_pos");
void YS__OBJ__get_dir(W1721V4*, W1721Obj*) asm("YS__OBJ__get_dir");
W1721V4 YS__MATH__VectorRotY(f32, s32) asm("YS__MATH__VectorRotY");
s32 YS__OBJ__is_jump(W1721Obj*) asm("YS__OBJ__is_jump");
// Adjusts the score `dmg` (probably a distance) of reaction-command target `tgt`: scales it down
// for preferred targets, caps it, and sets bit 30 when the target is outside the view angle or
// cone, or (by flag) while the owner jumps. Returns the score.
s32 YS__RC_SEARCHER__get_dist(W1721Self* self, W1721Param* prm, W1721Target* tgt, s32 a3, s32 dmg) asm("YS__RC_SEARCHER__get_dist");
s32 YS__RC_SEARCHER__get_dist(W1721Self* self, W1721Param* prm, W1721Target* tgt, s32 a3, s32 dmg)
{
    W1721Obj* o = self->head->owner->obj;
    if ((o->flags & 0x80) && func_00190680(tgt, o->b40 + 4)) {
        dmg = (s32)(dmg * 0.5f);
    } else if (func_00190680(tgt, (u8*)self->head + 12)) {
        dmg = (s32)(dmg * 0.8f);
    }
    if (dmg > 0x3fffffff) dmg = 0x3fffffff;
    W1721V4 d;
    W1721V4 t2;
    d = YS__TARGET__get_pos(tgt) - self->pos;
    d.normalize();
    if (-1.0f < prm->angle) {
        W1721V4 t;
        YS__OBJ__get_dir(&t, o);
        if (W1721_lt(d.dot(t), prm->angle)) dmg |= 0x40000000;
    }
    if (-1.0f < prm->range) {
        t2 = YS__MATH__VectorRotY(prm->cone + 3.1415927f, a3);
        if (d.dot(t2) < prm->range) dmg |= 0x40000000;
    }
    if ((prm->flags >> 1) & 1) {
        if (YS__OBJ__is_jump(o)) dmg |= 0x40000000;
    }
    return dmg;
}
}  // namespace n0019df08

// ---- 0019e170 from src/anon/batch_wcx.cpp
namespace n0019e170 {
u8* YS__OBJ__Each(u8*) asm("YS__OBJ__Each");
void YS__RC_SEARCHER__check_obj(u8**, u32) asm("YS__RC_SEARCHER__check_obj");
// Reaction command search: checks the one fixed target when the owner has one, otherwise
// checks every object.
void YS__RC_SEARCHER__check_all_obj(u8** p) asm("YS__RC_SEARCHER__check_all_obj");
void YS__RC_SEARCHER__check_all_obj(u8** p)
{
    u8* o = (u8*)YS_RCS(p)->owner->command->owner;
    if (YS_OBJ(o)->flags_588 & 0x20000000) {
        u32* s = YS_OBJ(o)->field_b40;
        if (s[0] == 2) { YS__RC_SEARCHER__check_obj(p, s[1]); return; }
    }
    u8* n = 0;
    while ((n = YS__OBJ__Each(n))) YS__RC_SEARCHER__check_obj(p, (u32)n);
}
}  // namespace n0019e170

// ---- 0019e210 from src/anon/batch_w2397.cpp
namespace n0019e210 {
struct W2397V {
    f32 x, y, z, w;
    W2397V() {}
    W2397V& operator=(const W2397V& o) {
        if (this != &o) {
            asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory");
        }
        return *this;
    }
    W2397V operator-(const W2397V& b) const {
        W2397V r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
            : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
    f32 normalize() {
        f32 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)\n\t.set reorder"
                 : "=f"(r) : "r"(this) : "$8", "memory");
        return r;
    }
    f32 dot(const W2397V& b) const {
        f32 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvmul.xyz $vf1, $vf1, $vf2\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0\n\t.set reorder"
                 : "=f"(r) : "r"(this), "r"(&b) : "$8", "memory");
        return r;
    }
} __attribute__((aligned(16)));
struct W2397Col { W2397V a; W2397V b; };
struct W2397Elem { u8 b0; u8 b1; u16 id; u8 kind; };
struct W2397Sub { u8 pad[0x2c]; u16 id; };
struct W2397Obj { u8 pad[0x81c]; W2397Sub* sub; u8 pad2[0xaa4 - 0x820]; u32 id; };
struct W2397Coll { u8 pad[0x30]; W2397Col col; };
struct W2397Tgt { u8 d[32]; };
struct W2397X { u8 d[16]; };
s32 YS__OBJ__is_disable_rc(W2397Obj*) asm("YS__OBJ__is_disable_rc");
W2397Elem* W2397Obj_select(W2397Obj*, u32, W2397Elem*) asm("_ZN2YS3OBJ16select_collisionEjPKNS_14COLLISION_ELEME");
s32 obj_is_collision_enabled_override(W2397Obj*, u32, u32) asm("obj_is_collision_enabled_override");
u16* YS__RC_SEARCHER__get_command_elem(W2397Coll*, u32) asm("YS__RC_SEARCHER__get_command_elem");
void YS__COLLISION__set(W2397Col*, W2397Obj*, W2397Elem*) asm("YS__COLLISION__set");
s32 state_dispatch_0_1_3(W2397Col*, W2397Col*) asm("state_dispatch_0_1_3");
void func_00190128(W2397Tgt*) asm("func_00190128");
void W2397Tgt_set_obj(W2397Tgt*, W2397Obj*, s32) asm("_ZN2YS6TARGET7set_objEPNS_3OBJEi");
s32 W2397Coll_draw(W2397Coll*, u16*) asm("_ZN2YS9COLLISION4drawEji");
void YS__OBJ__get_dir(W2397X*, W2397Obj*) asm("YS__OBJ__get_dir");
s32 YS__RC_SEARCHER__get_dist(W2397Coll*, u16*, W2397Tgt*, W2397X*, s32) asm("YS__RC_SEARCHER__get_dist");
void YS__RC_SEARCHER__check_set(W2397Coll*, u32, W2397Tgt*, s32, s32) asm("YS__RC_SEARCHER__check_set");
// Checks one object for the reaction command search: if it has a reaction command that
// is enabled and in range of the player, it is set as the candidate.
void YS__RC_SEARCHER__check_obj(W2397Coll* self, W2397Obj* obj) asm("YS__RC_SEARCHER__check_obj");
void YS__RC_SEARCHER__check_obj(W2397Coll* self, W2397Obj* obj) {
    if (YS__OBJ__is_disable_rc(obj)) return;
    W2397Elem* el = 0; W2397V* cb = &self->col.b; u32 k5 = 5; u32 k131 = 131;
    for (;;) {
        el = W2397Obj_select(obj, 0x4020, el);
        if (!el) break;
        u32 id;
        if (el->kind == k5) {
            id = el->id;
            if (id == k131 && obj->sub) id = obj->sub->id;
        } else {
            id = obj->id;
        }
        if (!obj_is_collision_enabled_override(obj, id, el->b0)) continue;
        u16* e = YS__RC_SEARCHER__get_command_elem(self, id);
        if (!e) continue;
        W2397Col c;
        YS__COLLISION__set(&c, obj, el);
        if (!state_dispatch_0_1_3(&c, &self->col)) continue;
        W2397V d = c.b - *cb;
        d.y = 0;
        s32 dist = (s32)d.normalize();
        u8 k = el->b0;
        W2397Tgt tgt;
        func_00190128(&tgt);
        W2397Tgt_set_obj(&tgt, obj, k);
        s32 r = W2397Coll_draw(self, e);
        W2397X x;
        YS__OBJ__get_dir(&x, obj);
        YS__RC_SEARCHER__check_set(self, *e, &tgt, r, YS__RC_SEARCHER__get_dist(self, e, &tgt, &x, dist));
    }
}
}  // namespace n0019e210

// ---- 0019e400 from src/anon/batch_w2398_nsa.cpp
namespace n0019e400 {
struct E4V {
    f32 x, y, z, w;
    E4V() {}
    E4V& operator=(const E4V& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    E4V operator+(const E4V& o) const {
        E4V r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(this), "r"(&o) : "memory");
        return r;
    }
    E4V operator-(const E4V& o) const {
        E4V r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(this), "r"(&o) : "memory");
        return r;
    }
    f32 normalize() {
        f32 len;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)" : "=f"(len) : "r"(this) : "$8", "memory");
        return len;
    }
} __attribute__((aligned(16)));
struct E4Hit { s32 a; f32 b; s32 x8; s32 c; E4V v; E4Hit() { c = 0; } };
struct E4Tgt { u8 pad[32]; };
struct E4Obj;
struct E4Ent;
typedef E4V (*E4VFn)(E4Ent*, E4Obj*);
struct E4Ent {
    E4VFn* vt; u8 pad4[0xe0 - 4]; E4V pa; u8 padf0[0x114 - 0xf0];
    u32 f114; u32 f118; f32 f11c; f32 f120; u8 pad124[0x130 - 0x124]; E4V pb;
};
struct E4Owner { u8 pad0[0x9e0]; E4Obj* obj; };
struct E4Head { E4Owner* owner; };
struct E4Self { E4Head* head; u8 pad4[0x2c]; E4Hit hit; };
struct E4Prm { u16 id; };
void func_00190128(E4Tgt*) asm("func_00190128");
E4Ent* YS__ATTACK__EachMagic(E4Ent*) asm("YS__ATTACK__EachMagic");
E4Prm* YS__RC_SEARCHER__get_command_elem(E4Self*, u32) asm("YS__RC_SEARCHER__get_command_elem");
void e4_make(E4Hit*, s32, f32, f32) asm("_ZN2YS9COLLISION4makeEiff");
s32 state_dispatch_0_1_3(E4Hit*, E4Hit*) asm("state_dispatch_0_1_3");
void target_record_set(E4Tgt*, E4Ent*, u32) asm("target_record_set");
E4V YS__TARGET__get_pos(E4Tgt*) asm("YS__TARGET__get_pos");
s32 e4_draw(E4Self*, E4Prm*) asm("_ZN2YS9COLLISION4drawEji");
s32 YS__RC_SEARCHER__get_dist(E4Self*, E4Prm*, E4Tgt*, const E4V&, s32) asm("YS__RC_SEARCHER__get_dist");
s32 YS__RC_SEARCHER__check_set(E4Self*, s32, E4Tgt*, s32, s32) asm("YS__RC_SEARCHER__check_set");
// Searches spells that can trigger a reaction command: walks the active magic, makes and
// draws reaction entries for valid targets.
void YS__RC_SEARCHER__check_magic(E4Self* self) asm("YS__RC_SEARCHER__check_magic");
void YS__RC_SEARCHER__check_magic(E4Self* self)
{
    E4Hit hit;
    E4V d;
    E4V d2;
    E4Tgt tgt;
    E4Ent* e;
    E4Obj* o;
    func_00190128(&tgt);
    e = 0;
    o = self->head->owner->obj;
    while ((e = YS__ATTACK__EachMagic(e)) != 0) {
        E4Prm* p; s32 len; s32 v;
        if (!e->f118) continue;
        p = YS__RC_SEARCHER__get_command_elem(self, e->f118);
        if (!p) continue;
        e4_make(&hit, 0, e->f11c, e->f120);
        hit.v = e->pa + e->pb;
        if (!state_dispatch_0_1_3(&hit, &self->hit)) continue;
        target_record_set(&tgt, e, e->f114);
        d = YS__TARGET__get_pos(&tgt) - self->hit.v;
        d.y = 0.0f;
        len = (s32)d.normalize();
        v = e4_draw(self, p);
        YS__RC_SEARCHER__check_set(self, p->id, &tgt, v, YS__RC_SEARCHER__get_dist(self, p, &tgt, e->vt[3](e, o), len));
    }
}
}  // namespace n0019e400

// ---- 0019e5f8 from src/anon/batch_w2369.cpp
namespace n0019e5f8 {
struct FindEnt { u8 pad[12]; s32 flags; u8 pad2[34 - 16]; u16 id; };
struct FindPl { u8 pad[0x160]; u32 st; u8 pad2[0x50c - 0x164]; u32 id; };
struct FindWk { u8 pad[0x9e0]; FindPl* pl; };
struct FindCtx { FindWk** w; };
FindEnt* YS__COMMAND_ELEM__Get(s32) asm("YS__COMMAND_ELEM__Get");
s32 func_001917c0(void) asm("func_001917c0");
// Returns the command element `id` for the lock-on searcher if it can be used now
// (checks the command flags against the player's state and id), else 0.
FindEnt* YS__RC_SEARCHER__get_command_elem(FindCtx* c, s32 id) asm("YS__RC_SEARCHER__get_command_elem");
FindEnt* YS__RC_SEARCHER__get_command_elem(FindCtx* c, s32 id) {
    FindPl* pl = (*c->w)->pl;
    if (id == 0) return 0;
    FindEnt* e = YS__COMMAND_ELEM__Get(id);
    if (func_001917c0() != 0) {
        u8 b = (e->flags >> 4) & 1;
        if (!b) return 0;
    }
    u8 b6 = (e->flags >> 6) & 1;
    if (b6) {
        if (!(pl->st & 0x200000) || pl->id != e->id) return 0;
    }
    return e;
}
}  // namespace n0019e5f8

// ---- 0019e698 from src/anon/tiny_auto80_queue.cpp
namespace n0019e698 {
// Reaction command check: returns the command's type byte, or 202 when its type is below
// 202 and its linked object id matches the owner's current target.
u32 func_0019e698(u32 owner, u32 a1) asm("_Z13func_0019e698jj");
u32 func_0019e698(u32 owner, u32 a1) {
    u32 result = (u32)(*(u8*)((u32)a1 + (s32)(30)));
    if ((s32)result < 202) {
        a1 = (u32)(*(u16*)((u32)a1 + (s32)(34)));
        if (a1 != 0u) {
            u32 t7 = (u32)YS_RCS(owner)->owner;
            u32 t6 = (u32)((YsRcOwner*)t7)->command;
            owner = (u32)((YsObjCommand*)t6)->owner;
            t7 = YS_OBJ(owner)->flags_160;
            t6 = (u32)(0x0020u << 16);
            t7 = (u32)(t7 & t6);
            if (t7 != 0u) {
                t6 = 202u;
                t7 = (u32)YS_OBJ(owner)->field_50c;
                t7 = (u32)(t7 ^ a1);
                if (t7 == 0u) {
                    result = t6;
                }
            }
    }
        }
    return result;
}
}  // namespace n0019e698

// .rodata id tables at 0x36d3f0 / 0x36d400 (passed by 0x19e6e8 / 0x19e758 to 0x19e848)
extern "C" const u16 D_0036d3f0[5] = { 0x184, 0x183, 0x238, 0x182, 0x181 };
extern "C" const u16 ys_rc_auto_summon_commands[4] = { 0x19, 0x9f, 0xa0, 0x17f };

// ---- 0019e6e8 from src/anon/batch_w37.cpp
namespace n0019e6e8 {
s32 count_div4_compare(void*) asm("count_div4_compare");
u8 YS__RC_SEARCHER__check_auto(void*, void*, void*, u32) asm("YS__RC_SEARCHER__check_auto");
extern u8 D_0036d3f0[] asm("D_0036d3f0");
// Lock-on: checks if an object can be auto locked (it has a sheet and HP).
u8 lockon_can_auto_lock(void* a, u8* b) asm("lockon_can_auto_lock");
u8 lockon_can_auto_lock(void* a, u8* b) {
    void* t = YS_OBJ(b)->sheet_p;
    if (!t || !count_div4_compare(t)) return 0;
    return YS__RC_SEARCHER__check_auto(a, b, D_0036d3f0, 5);
}
}  // namespace n0019e6e8

// ---- 0019e758 from src/anon/batch_wcx2.cpp
namespace n0019e758 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));
struct VA14;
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
struct V2e2350 {
    f32 x, y, z, w;
    V2e2350() {}
    V2e2350(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }
                                        
    V2e2350& operator=(const V2e2350& s) { if (this != &s) QCOPY(this, &s); return *this; }
} __attribute__((aligned(16)));
u32* func_00177860_19e758(u8*) asm("func_00177860");
u8* func_0017df58_19e758(s32) asm("func_0017df58");
s32 func_0019ba60_19e758(u8*) asm("YS__OBJ__is_exist");
u8 func_0019e848_19e758(u8*, u8*, u8*, s32) asm("YS__RC_SEARCHER__check_auto");
extern u8 ys_rc_auto_summon_commands[] asm("ys_rc_auto_summon_commands");
// Reaction command search for auto-summon: if target `t` has the auto-summon flag and
// its command stack top is 6, and one of the two party members has flag 0x4, tests
// reaction command ys_rc_auto_summon_commands (type 4). Returns 0 otherwise.
s32 YS__RC_SEARCHER__check_auto_summon(u8* o, u8* t) asm("YS__RC_SEARCHER__check_auto_summon");
s32 YS__RC_SEARCHER__check_auto_summon(u8* o, u8* t)
{
    if ((u32)YS_OBJ(t)->sheet_p != 0 && (func_00177860_19e758(t)[1] & 0x1000000)) {
        s32* p = (s32*)YS_OBJ(t)->command->stack_u8;
        if (p == 0 || *p != 6) return 0;
        s32 found = 0;
        for (s32 i = 0; i < 2; i++) {
            u8* m = func_0017df58_19e758(i);
            if (func_0019ba60_19e758(m) && (YS_OBJ(m)->flags_7f8 & 4)) {
                found = 1;
                break;
            }
        }
        if (!found) return 0;
        return func_0019e848_19e758(o, t, ys_rc_auto_summon_commands, 4);
    }
    return 0;
}
}  // namespace n0019e758


// ---- 0019e848 (was whole asm in src/anon/batch_w3885.s)
namespace n0019e848 {
struct Rec { s32 w[8]; };
struct Ent { u8 pad[0x10]; u16 x10; };
struct Info { u8 pad[0x26]; u16 x26; };
void func_00190128(Rec*) asm("func_00190128");
void func_00190878(Rec*, s32, s32) asm("func_00190878");
Ent* YS__ITEM_TABLE__Get(u16) asm("YS__ITEM_TABLE__Get");
u16* YS__COMMAND_ELEM__Get(u16) asm("YS__COMMAND_ELEM__Get");
s32 YS__RC_SEARCHER__CheckAutoCommand(s32, Ent*, u16*) asm("YS__RC_SEARCHER__CheckAutoCommand");
extern u32 rand_state asm("rand_state");
struct Obj {
    Info* in;
    void Set(u16*, Rec*, s32, s32) asm("YS__RC_SEARCHER__set");
    s32 Pick(s32 key, u16* ids, s32 cnt) asm("YS__RC_SEARCHER__check_auto");
};
// `this` is a const pointer: its spill slot is an unchanging MEM, so every register save has an output
// dependence on the spill store (sw a0,32(s8)) and sched2 puts it after them and after the VLA sp save.
s32 Obj::Pick(s32 key, u16* ids, s32 cnt) {
    Rec rec;
    s32 i = 0;
    s32 n = 0;
    func_00190128(&rec);
    func_00190878(&rec, key, 0);
    u16* list[cnt];
    for (; i < cnt; i++) {
        Ent* e = YS__ITEM_TABLE__Get(ids[i]);
        u16* q = YS__COMMAND_ELEM__Get(e->x10);
        if (YS__RC_SEARCHER__CheckAutoCommand(key, e, q)) {
            if (in->x26 == *q) {
                Set(q, &rec, 0, 0);
                return 1;
            }
            list[n++] = q;
        }
    }
    if (n > 0) {
        rand_state *= 0x10dcd;
        u32 m = n;
        s32 idx = (u64)rand_state / ((0x100000000ull + (m - 1)) / m);
        Set(list[idx], &rec, 0, 0);
        return 1;
    }
    return 0;
}
}  // namespace n0019e848
