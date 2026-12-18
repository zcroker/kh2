/*
 * System overview: ally AI personality (kn::FriendPersonality) and the Donald and Goofy classes.
 * What it does in the game: decides how the party allies behave: runs their script actions and
 *   ability checks (for example healing a hurt member), keeps hop ratio and stay/away distances from
 *   the personality data, looks up action and special parameters by id, and starts an ally's limit.
 * Main functions: kn__FriendPersonality__execScriptAction, getHopRatio/getStayDistance/
 *   getAwayDistance, getActionParam/getSpecialParam/proc2Action, start_limit; the Donald and Goofy
 *   constructors and destructors.
 * Globals: ability_item_table, kn_donald_vtable, kn_goofy_vtable.
 * Connections: the kn friend (ally) AI base classes and the party member objects.
 * Struct layouts: src/anon/unit_00113fb0_structs.hpp.
 */
// Linked unit 0x00113fb0-0x001149a0 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "tiny_auto80_solver_structs.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../naka/libkn/friend_personality.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"
#include "../naka/libkn/ability_info.hpp"
#include "unit_00113fb0_structs.hpp"

// 00113fb0 (was src/anon/batch_w2384_nsa.cpp)
namespace n00113fb0 {
struct St5 { s32 a, b, c, d, e; };
struct Inner { u8 pad[0x300]; u8 sub[0x6f4]; St5 st; u8 pad2[0xec]; s8 flag; };
struct Owner { u32 x0; Inner* in; };
struct Req { u8 pad[0x10]; s32* q; u8 pad2[0xc]; s32 id; };
s32 func_001883d8(void*, s32) asm("func_001883d8");
s32 YS__ACT__can_control(void*) asm("YS__ACT__can_control");
s32 kn_friend_check_action_conditions(Inner*, Req*, s32, s32) asm("kn_friend_check_action_conditions");
void func_00188170(void*, s32) asm("func_00188170");
/*TARGET 00113fb0*/
// mode != 0: save the state block into *st and run the checks; mode == 0: restore it.
s32 kn__FriendPersonality__execScriptAction(Owner* o, Req* a, St5* st, s32* out, u8 mode) asm("kn__FriendPersonality__execScriptAction");
// mode != 0: save the state block into *st and run the checks; mode == 0: restore it.
s32 kn__FriendPersonality__execScriptAction(Owner* o, Req* a, St5* st, s32* out, u8 mode) {
    if (mode) {
        *out = 0;
        *st = o->in->st;
        if (!a || !a->id || !func_001883d8(o->in->pad + 0x300, a->id) || !YS__ACT__can_control(o->in->pad + 0x300)) return 0;
        if (!kn_friend_check_action_conditions(o->in, a, 1, 1)) return 0;
    } else {
        o->in->st = *st;
        if (a->q) { s32 v = a->q[2]; o->in->flag = v; }
        func_00188170(o->in->pad + 0x300, a->id);
    }
    return 1;
}
}  // namespace n00113fb0


// 001140d0 (gap: was unwritten)
namespace g001140d0 {
struct Tgt { u32 w[5]; };
struct Q { u8 pad[60]; f32 range; };
struct Req { u8 pad[0x10]; Q* q; };
struct Owner { u32 x0; void* in; };
u8 kn__FriendPersonality__execScriptAction(Owner*, Req*, Tgt*, s32*, u8) asm("kn__FriendPersonality__execScriptAction");
void* kn__Friend__getEmergencyTarget(void*) asm("kn__Friend__getEmergencyTarget");
void func_00190128(Tgt*) asm("func_00190128");
s32 func_00190140(Tgt*) asm("func_00190140");
void func_00190878(Tgt*, void*, s32) asm("func_00190878");
s32 kn__Friend__checkHpRatio(void*, f32) asm("kn__Friend__checkHpRatio");
void* func_00111e38(s32) asm("func_00111e38");
void* func_00111e20(void*) asm("func_00111e20");
static inline bool IsValid(Tgt* s) {
    bool ok = false;
    if (func_00190140(s)) ok = s->w[0] != 0;
    return ok;
}
// Ally ability check for healing: runs the script action; in heal mode it picks a target
// (emergency target, then itself, the player or the other ally whose HP ratio is below
// the range). Returns 1 if a target was found.
u8 func_001140d0(Owner* o, Req* a, Tgt* t, s32* out, u8 mode) asm("func_001140d0");
u8 func_001140d0(Owner* o, Req* a, Tgt* t, s32* out, u8 mode) {
    u8 res;
    if (mode) {
        if (!a || !a->q) return 0;
        if (!kn__FriendPersonality__execScriptAction(o, a, t, out, mode)) return 0;
    f32 r = a->q->range;
    void* p = kn__Friend__getEmergencyTarget(o->in);
    *out = 0;
    func_00190128(t);
    func_00190878(t, p, 0);
    if (kn__Friend__checkHpRatio(o->in, r) && !IsValid(t)) func_00190878(t, o->in, 0);
    p = func_00111e38(0);
    if (kn__Friend__checkHpRatio(p, r) && !IsValid(t)) func_00190878(t, p, 0);
    p = func_00111e20(o->in);
    if (p && kn__Friend__checkHpRatio(p, r) && !IsValid(t)) func_00190878(t, p, 0);
        res = 0;
        if (func_00190140(t)) res = t->w[0] != 0;
    } else {
        return kn__FriendPersonality__execScriptAction(o, a, t, out, 0);
    }
    return res;
}
}


// 001142a0 (was src/anon/tiny.cpp)
namespace n001142a0 {
/*TARGET 001142a0*/
// 0x00112c38: definition moved into src/anon/unit_001117d8.cpp

f32 kn__FriendPersonality__getMagicRatio(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z36kn__FriendPersonality__getMagicRatiojjjj");
// 0x00112c38: definition moved into src/anon/unit_001117d8.cpp

f32 kn__FriendPersonality__getMagicRatio(u32 friendPersonality, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    KnFriendPersonalityParam* p = (KnFriendPersonalityParam*)(((KnFriendPersonality*)friendPersonality)->param);
    return p->magic_ratio;
}
}  // namespace n001142a0

// 001142b0 (was src/anon/tiny.cpp)
namespace n001142b0 {
// Returns the ally's hop ratio from its personality data.
/*TARGET 001142b0*/
f32 kn__FriendPersonality__getHopRatio(u32 friendPersonality, u32 a1, u32 a2, u32 a3) asm("_Z34kn__FriendPersonality__getHopRatiojjjj");
f32 kn__FriendPersonality__getHopRatio(u32 friendPersonality, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    KnFriendPersonalityParam* p = (KnFriendPersonalityParam*)(((KnFriendPersonality*)friendPersonality)->param);
    return p->hop_ratio;
}
}  // namespace n001142b0

// 001142c0 (was src/anon/tiny.cpp)
namespace n001142c0 {
// Returns how far the ally looks for enemies, from its personality data.
/*TARGET 001142c0*/
f32 kn__FriendPersonality__getSearchEnemyRange(u32 friendPersonality, u32 a1, u32 a2, u32 a3) asm("_Z42kn__FriendPersonality__getSearchEnemyRangejjjj");
f32 kn__FriendPersonality__getSearchEnemyRange(u32 friendPersonality, u32 a1, u32 a2, u32 a3) {  // get_float_104
    (void)a1;
    (void)a2;
    (void)a3;
    KnFriendPersonalityParam* p = (KnFriendPersonalityParam*)(((KnFriendPersonality*)friendPersonality)->param);
    return p->search_enemy_range;
}
}  // namespace n001142c0

// 001142d0 (was src/anon/tiny.cpp)
namespace n001142d0 {
// Returns the distance at which the ally gives up on its target, from its personality data.
/*TARGET 001142d0*/
f32 kn__FriendPersonality__getLostTargetDistance(u32 friendPersonality, u32 a1, u32 a2, u32 a3) asm("_Z44kn__FriendPersonality__getLostTargetDistancejjjj");
f32 kn__FriendPersonality__getLostTargetDistance(u32 friendPersonality, u32 a1, u32 a2, u32 a3) {  // get_float_at_ptr108
    (void)a1;
    (void)a2;
    (void)a3;
    KnFriendPersonalityParam* p = (KnFriendPersonalityParam*)(((KnFriendPersonality*)friendPersonality)->param);
    return p->lost_target_distance;
}
}  // namespace n001142d0

// 001142e0 (was src/anon/batch_w35.cpp)
namespace n001142e0 {
/*TARGET 001142e0*/
// Allocates a heap of `size` bytes and installs it.
// 00105370: moved to src/common/area.cpp

f32 kn__FriendPersonality__getMoveRangeLow(u8* p, s32 i, u8 a, u8 b) asm("kn__FriendPersonality__getMoveRangeLow");
// Allocates a heap of `size` bytes and installs it.
// 00105370: moved to src/common/area.cpp

f32 kn__FriendPersonality__getMoveRangeLow(u8* p, s32 i, u8 a, u8 b) {  // entry8_float_by_flags
    if (a) {
        if (b) return ((KnFriendPersonalityParam*)((KnFriendPersonality*)p)->param)->move_range[i + 4].low;
        return ((KnFriendPersonalityParam*)((KnFriendPersonality*)p)->param)->move_range[i + 8].low;
    }
    return ((KnFriendPersonalityParam*)((KnFriendPersonality*)p)->param)->move_range[i].low;
}
}  // namespace n001142e0

// 00114328 (was src/anon/batch_w50.cpp)
namespace n00114328 {
struct E8 { u32 a; f32 v; };
struct Tbl { u32 f0; u32 f4; E8* e; };
/*TARGET 00114328*/
// 00108398: moved to src/anon/unit_00108068.cpp

f32 kn__FriendPersonality__getMoveRangeHi(Tbl* t, s32 i, u8 a, u8 b) asm("kn__FriendPersonality__getMoveRangeHi");
// 00108398: moved to src/anon/unit_00108068.cpp

f32 kn__FriendPersonality__getMoveRangeHi(Tbl* t, s32 i, u8 a, u8 b) {
    if (a) {
        if (b) return t->e[i + 4].v;
        return t->e[i + 8].v;
    }
    return t->e[i].v;
}
}  // namespace n00114328

// 00114370 (was src/naka/libkn/friend_personality.cpp)
namespace kn { // method 00114370
/*TARGET 00114370*/
f32 FriendPersonality::getBattleCancelDistance() const {
    u32 p = ((const KnFriendPersonality*)this)->param;
    return ((KnFriendPersonalityParam*)p)->battle_cancel_distance;
}
}  // kn

// 00114380 (was src/anon/tiny.cpp)
namespace n00114380 {
// Returns the distance the ally keeps while staying, from its personality data.
/*TARGET 00114380*/
f32 kn__FriendPersonality__getStayDistance(u32 friendPersonality, u32 a1, u32 a2, u32 a3) asm("_Z38kn__FriendPersonality__getStayDistancejjjj");
f32 kn__FriendPersonality__getStayDistance(u32 friendPersonality, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    KnFriendPersonalityParam* p = (KnFriendPersonalityParam*)(((KnFriendPersonality*)friendPersonality)->param);
    return p->stay_distance;
}
}  // namespace n00114380

// 00114390 (was src/anon/tiny.cpp)
namespace n00114390 {
// Returns the distance at which the ally moves away, from its personality data.
/*TARGET 00114390*/
f32 kn__FriendPersonality__getAwayDistance(u32 friendPersonality, u32 a1, u32 a2, u32 a3) asm("_Z38kn__FriendPersonality__getAwayDistancejjjj");
f32 kn__FriendPersonality__getAwayDistance(u32 friendPersonality, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    KnFriendPersonalityParam* p = (KnFriendPersonalityParam*)(((KnFriendPersonality*)friendPersonality)->param);
    return p->away_distance;
}
}  // namespace n00114390

// 001143a0 (gap function, not written before)
namespace g001143a0 {
void func_001143a0(void) asm("func_001143a0");
void func_001143a0(void) {}
}  // namespace g001143a0

// 001143a8 (gap function, not written before)
namespace g001143a8 {
void func_001143a8(void) asm("func_001143a8");
void func_001143a8(void) {}
}  // namespace g001143a8

// 001143b0 (gap function, not written before)
namespace g001143b0 {
void func_001143b0(void) asm("func_001143b0");
void func_001143b0(void) {}
}  // namespace g001143b0

// 001143b8 (gap function, not written before)
namespace g001143b8 {
void func_001143b8(void) asm("func_001143b8");
void func_001143b8(void) {}
}  // namespace g001143b8

// 001143c0 (gap function, not written before)
namespace g001143c0 {
void func_001143c0(void) asm("func_001143c0");
void func_001143c0(void) {}
}  // namespace g001143c0

// 001143c8 (gap function, not written before)
namespace g001143c8 {
void func_001143c8(void) asm("func_001143c8");
void func_001143c8(void) {}
}  // namespace g001143c8

// 001143d0 (gap function, not written before)
namespace g001143d0 {
void func_001143d0(void) asm("func_001143d0");
void func_001143d0(void) {}
}  // namespace g001143d0

// 001143d8 (was src/naka/libkn/friend_personality.cpp)
namespace kn { // method 001143d8
u32 func_0010eed8(...) asm("func_0010eed8");
u32 func_001c0cd8(...) asm("func_001c0cd8");
u32 func_001c0e60(...) asm("func_001c0e60");
// Ally limit start: puts the ally in limit mode and, if it has a pending reaction, probably clears it.
/*TARGET 001143d8*/
void FriendPersonality::start_limit() {
    KnFriendPersonality* s0 = (KnFriendPersonality*)((u32)this);
    func_0010eed8(((KnFriendPersonality*)this)->obj, 0u, 0u);
    u32 v0 = func_001c0cd8(s0->obj);
    if (v0 != 0u) {
        func_001c0e60(s0->obj);
    }
}
}  // kn

// 00114428 (gap function, not written before)
namespace g00114428 {
void func_00114428(void) asm("func_00114428");
void func_00114428(void) {}
}  // namespace g00114428

// 00114430 (gap function, not written before)
namespace g00114430 {
void func_00114430(void) asm("func_00114430");
void func_00114430(void) {}
}  // namespace g00114430

// 00114438 (was src/anon/batch_w2364.cpp)
// shared by the functions below (was copied into each namespace)
struct Ent2364;
struct Tbl2364;
struct Own2364;
// 128-byte entries in a table that sits behind a header (count + byte offset pairs).
struct Ent2364 { s32 id; u8 pad[124]; };
struct Tbl2364 {
    u8 pad[0xa0];
    s32 n;       // 0xa0: entry count, first list
    s32 off;     // 0xa4: byte offset of the first list
    u8 pad2[8];
    s32 n2;      // 0xb0: entry count, second list
    s32 off2;    // 0xb4: byte offset of the second list
};
struct Own2364 { u8 pad[8]; Tbl2364* t; };

namespace n00114438 {
/*TARGET 00114438*/
// Finds the entry with this id in the first list (0 if none).
Ent2364* kn__FriendPersonality__getActionParam(Own2364* o, s32 id) asm("kn__FriendPersonality__getActionParam");
// Finds the entry with this id in the first list (0 if none).
Ent2364* kn__FriendPersonality__getActionParam(Own2364* o, s32 id) {
    Ent2364* r = 0;
    Tbl2364* t = o->t;
    if (t) {
        Ent2364* e = (Ent2364*)((u8*)t + t->off);
        for (s32 i = 0; i < o->t->n; i++) {
            if (e[i].id == id) { r = &e[i]; break; }
        }
    }
    return r;
}
}  // namespace n00114438

// 00114490 (was src/anon/batch_w2364.cpp)
namespace n00114490 {
/*TARGET 00114490*/
// Finds the entry with this id in the second list (0 if none).
Ent2364* kn__FriendPersonality__getSpecialParam(Own2364* o, s32 id) asm("kn__FriendPersonality__getSpecialParam");
// Finds the entry with this id in the second list (0 if none).
Ent2364* kn__FriendPersonality__getSpecialParam(Own2364* o, s32 id) {
    Ent2364* r = 0;
    Tbl2364* t = o->t;
    if (t) {
        Ent2364* e = (Ent2364*)((u8*)t + t->off2);
        for (s32 i = 0; i < o->t->n2; i++) {
            if (e[i].id == id) { r = &e[i]; break; }
        }
    }
    return r;
}
}  // namespace n00114490

// 001144e8 (was src/anon/batch_w1762_nsa.cpp)
namespace n001144e8 {
typedef struct Key1762 { s32 a; s32 b; } Key1762;
typedef struct E1762 { s32 x; s32 a; s32 b; u8 pad[24]; } E1762;
typedef struct T1762 { u8 pad[12]; s32 n; E1762* e; } T1762;
// Ally personality: returns the action entry that matches the key, or 0.
/*TARGET 001144e8*/
E1762* kn__FriendPersonality__proc2Action(T1762* p, Key1762 k) asm("kn__FriendPersonality__proc2Action");
E1762* kn__FriendPersonality__proc2Action(T1762* p, Key1762 k) {
    s32 i;
    if (p->e == 0) return 0;
    for (i = 0; i < p->n; i++) {
        E1762* e = &p->e[i];
        if (e->a == k.a && (e->b == k.b || e->a == 0)) return e;
    }
    return 0;
}
}  // namespace n001144e8

// 00114550 (gap function, not written before)
namespace g00114550 {
// Clears a 32-byte name buffer.
void func_00114550(u8* p) asm("func_00114550");
void func_00114550(u8* p) {
    p[0] = 0;
    for (s32 i = 0; i < 31; i++) p[1 + i] = 0;
}
}  // namespace g00114550

// 00114580 (was src/anon/tiny_auto80_queue.cpp)
namespace n00114580 {
// Ally save data constructor: clears all its bytes.
/*TARGET 00114580*/
void kn__FriendSaveRam__FriendSaveRam(u32 frSaveRam) asm("_Z32kn__FriendSaveRam__FriendSaveRamj");
void kn__FriendSaveRam__FriendSaveRam(u32 frSaveRam) {
    ((FrSaveRam*)frSaveRam)->field_0 = (u8)0u;
    u32 i = 0u;
    do {
        ((FrSaveRam*)frSaveRam)->field_1[i] = (u8)0u;
        i = (u32)(i + 1u);
    } while ((s32)i < 31);
}
}  // namespace n00114580

// 001145b0 (was src/anon/batch_w65.cpp)
namespace n001145b0 {
// Index of x in the 7-entry table, else 7 + secondary lookup.
extern s16 kn_friend_save_ram_item_ids[] asm("kn_friend_save_ram_item_ids");
s32 func_00114738(s32) asm("func_00114738");
// Returns the ally save index of an item: its slot among the 7 fixed items, or 7 plus its other index.
/*TARGET 001145b0*/
s32 kn__FriendSaveRam__item2index(s32 x) asm("kn__FriendSaveRam__item2index");
s32 kn__FriendSaveRam__item2index(s32 x) {
    s32 i;
    for (i = 0; i < 7; i++)
        if (kn_friend_save_ram_item_ids[i] == x) return i;
    return func_00114738(x) + 7;
}
}  // namespace n001145b0

// 00114600 (was src/anon/tiny_jal_wrappers.cpp)
namespace n00114600 {
u32 kn_ability_info_ability2index(u32, u32, u32, u32) asm("_Z29kn_ability_info_ability2indexjjjj");
/*TARGET 00114600*/
// 0x001125b8: definition moved into src/anon/unit_001117d8.cpp

u32 kn_friend_save_ram_ability2index(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z32kn_friend_save_ram_ability2indexjjjj");
// 0x001125b8: definition moved into src/anon/unit_001117d8.cpp

u32 kn_friend_save_ram_ability2index(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = kn_ability_info_ability2index(r4, r5, r6, r7);
    r2 = (u32)((s32)r2 + (7));
    return r2;
}
}  // namespace n00114600

// 00114620 (was src/naka/libkn/ability.cpp)
namespace kn { // method 00114620
extern u8 ability_item_table asm("ability_item_table");
// Returns the item id for ability `a0` from the ability item table, or 0 if not found.
/*TARGET 00114620*/
u32 AbilityInfo::ability2item(s32 a0) {
    u32 t6 = 0;
    u8* abilityItemEntry = &ability_item_table;
    while (1) {
        u32 ability = ((AbilityItemEntry*)abilityItemEntry)->ability;
        if (ability == (u32)a0) {
            return ((AbilityItemEntry*)abilityItemEntry)->item;
        }
        t6 += 1;
        if ((s32)t6 < 29) {
            abilityItemEntry += 16;
            continue;
        }
        return 0;
    }
}
}  // kn

// 00114658 (gap function, not written before)
namespace g00114658 {
extern u8 ability_item_table asm("ability_item_table");
// Returns field 8 of the ability item table entry for ability `a0`, or -1 if not found.
/*TARGET 00114690*/
s32 func_00114658(u32 a0) asm("func_00114658");
s32 func_00114658(u32 a0) {
    u32 t6 = 0;
    u8* abilityItemEntry = &ability_item_table;
    while (1) {
        u32 ability = ((AbilityItemEntry*)abilityItemEntry)->ability;
        if (ability == a0) {
            return ((AbilityItemEntry*)abilityItemEntry)->field_8;
        }
        t6 += 1;
        if ((s32)t6 < 29) {
            abilityItemEntry += 16;
            continue;
        }
        return -1;
    }
}
}  // namespace g00114658

// 00114690 (was src/anon/tiny_auto80_queue.cpp)
namespace n00114690 {
extern u8 ability_item_table asm("ability_item_table");
// Returns the table index of ability `a0` in the 29-entry ability item table, or -1 if
// not found.
/*TARGET 00114690*/
s32 kn_ability_info_ability2index(u32 a0) asm("_Z29kn_ability_info_ability2indexj");
s32 kn_ability_info_ability2index(u32 a0) {
    u32 t6 = 0;
    u8* abilityItemEntry = &ability_item_table;
    while (1) {
        u32 ability = ((AbilityItemEntry*)abilityItemEntry)->ability;
        if (ability == a0) {
            return ((AbilityItemEntry*)abilityItemEntry)->index;
        }
        t6 += 1;
        if ((s32)t6 < 29) {
            abilityItemEntry += 16;
            continue;
        }
        return -1;
    }
}
}  // namespace n00114690

// 001146c8 (gap function, not written before)
namespace g001146c8 {
extern u8 ability_item_table asm("ability_item_table");
// Returns the ability id for item `a0` from the ability item table, or 0 if not found.
/*TARGET 00114690*/
s32 func_001146c8(u32 a0) asm("func_001146c8");
s32 func_001146c8(u32 a0) {
    u32 t6 = 0;
    u8* abilityItemEntry = &ability_item_table;
    while (1) {
        u32 item = ((AbilityItemEntry*)abilityItemEntry)->item;
        if (item == a0) {
            return (s32)((AbilityItemEntry*)abilityItemEntry)->ability;
        }
        t6 += 1;
        if ((s32)t6 < 29) {
            abilityItemEntry += 16;
            continue;
        }
        return 0;
    }
}
}  // namespace g001146c8

// 00114700 (gap function, not written before)
namespace g00114700 {
extern u8 ability_item_table asm("ability_item_table");
// Returns field 8 of the ability item table entry for item `a0`, or -1 if not found.
/*TARGET 00114690*/
s32 func_00114700(u32 a0) asm("func_00114700");
s32 func_00114700(u32 a0) {
    u32 t6 = 0;
    u8* abilityItemEntry = &ability_item_table;
    while (1) {
        u32 item = ((AbilityItemEntry*)abilityItemEntry)->item;
        if (item == a0) {
            return ((AbilityItemEntry*)abilityItemEntry)->field_8;
        }
        t6 += 1;
        if ((s32)t6 < 29) {
            abilityItemEntry += 16;
            continue;
        }
        return -1;
    }
}
}  // namespace g00114700

// 00114738 (was src/naka/libkn/ability.cpp)
namespace kn { // method 00114738
extern u8 ability_item_table asm("ability_item_table");
// Returns the table index of item `a0` in the 29-entry ability item table, or -1 if not
// found.
/*TARGET 00114738*/
s32 AbilityInfo::item2index(s32 a0) {
    u32 t6 = 0;
    u8* abilityItemEntry = &ability_item_table;
    while (1) {
        u32 item = ((AbilityItemEntry*)abilityItemEntry)->item;
        if (item == (u32)a0) {
            return ((AbilityItemEntry*)abilityItemEntry)->index;
        }
        t6 += 1;
        if ((s32)t6 < 29) {
            abilityItemEntry += 16;
            continue;
        }
        return -1;
    }
}
}  // kn

// 00114770 (was src/anon/tiny_auto80_solver.cpp)
namespace n00114770 {
extern u8 D_00340000 asm("D_00340000");
extern u8 kn_donald_action_table asm("kn_donald_action_table");
extern u8 kn_donald_vtable asm("kn_donald_vtable");
void kn__FriendPersonality__FriendPersonality_base(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z45kn__FriendPersonality__FriendPersonality_basejjjjjjjj");
// Donald constructor (base variant): builds the friend personality base, sets his vtable and his
// 20-entry table (probably actions).
/*TARGET 00114770*/
u32 kn__Donald__Donald_base(u32 friendPersonality, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z23kn__Donald__Donald_basejjjjjjjj");
u32 kn__Donald__Donald_base(u32 friendPersonality, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 result = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__FriendPersonality_base)(friendPersonality, a1, a2, a3, a4, a5, a6, a7);
    ((KnFriendPersonality*)friendPersonality)->vtbl = (u32)&kn_donald_vtable;
    ((KnFriendPersonality*)friendPersonality)->action_tbl_size = 20;
    ((KnFriendPersonality*)friendPersonality)->action_tbl = (s32)&kn_donald_action_table;
    return result;
}
}  // namespace n00114770

// 001147b8 (was src/anon/tiny_auto80_solver.cpp)
namespace n001147b8 {
extern u8 D_00340000 asm("D_00340000");
extern u8 kn_donald_action_table asm("kn_donald_action_table");
extern u8 kn_donald_vtable asm("kn_donald_vtable");
void kn__FriendPersonality__FriendPersonality_base(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z45kn__FriendPersonality__FriendPersonality_basejjjjjjjj");
// Donald constructor: builds the friend personality base, sets his vtable and his 20-entry table
// (probably actions).
/*TARGET 001147b8*/
u32 kn__Donald__Donald(u32 friendPersonality, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z18kn__Donald__Donaldjjjjjjjj");
u32 kn__Donald__Donald(u32 friendPersonality, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 result = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__FriendPersonality_base)(friendPersonality, a1, a2, a3, a4, a5, a6, a7);
    ((KnFriendPersonality*)friendPersonality)->vtbl = (u32)&kn_donald_vtable;
    ((KnFriendPersonality*)friendPersonality)->action_tbl_size = 20;
    ((KnFriendPersonality*)friendPersonality)->action_tbl = (s32)&kn_donald_action_table;
    return result;
}
}  // namespace n001147b8

// 00114800 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n00114800 {
u32 kn__FriendPersonality__dtor_base(u32, u32, u32, u32) asm("_Z32kn__FriendPersonality__dtor_basejjjj");
extern u8 kn_donald_vtable asm("kn_donald_vtable");
/*TARGET 00114800*/
// 0x00112780: definition moved into src/anon/unit_001117d8.cpp

u32 kn__Donald__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21kn__Donald__dtor_basejjjj");
// 0x00112780: definition moved into src/anon/unit_001117d8.cpp

u32 kn__Donald__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&kn_donald_vtable;
    ((KnFriendPersonality*)r4)->vtbl = r15;
    u32 (*fp_call4_00113668)(u32, u32, u32, u32) = kn__FriendPersonality__dtor_base;
    r2 = fp_call4_00113668(r4, r5, r6, r7);
    return r2;
}
}  // namespace n00114800

// 00114828 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n00114828 {
u32 kn__FriendPersonality__dtor_base(u32, u32, u32, u32) asm("_Z32kn__FriendPersonality__dtor_basejjjj");
extern u8 kn_donald_vtable asm("kn_donald_vtable");
// Donald destructor: restores the Donald vtable and runs the friend personality destructor.
/*TARGET 00114828*/
u32 kn__Donald__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z16kn__Donald__dtorjjjj");
u32 kn__Donald__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&kn_donald_vtable;
    ((KnFriendPersonality*)r4)->vtbl = r15;
    u32 (*fp_call4_00113668)(u32, u32, u32, u32) = kn__FriendPersonality__dtor_base;
    r2 = fp_call4_00113668(r4, r5, r6, r7);
    return r2;
}
}  // namespace n00114828

// 00114850 (was src/anon/batch_w23.cpp)
namespace n00114850 {
// 001053c0: moved to src/common/area.cpp

extern u32 kn_donald_vtable asm("kn_donald_vtable");
void kn__FriendPersonality__dtor_base(void*) asm("kn__FriendPersonality__dtor_base");
void func_00105110(void*) asm("func_00105110");
// Donald personality destructor.
/*TARGET 00114850*/
void kn__Donald__deletingDtor(void** p) asm("kn__Donald__deletingDtor");
void kn__Donald__deletingDtor(void** p) {
    *p = &kn_donald_vtable;
    kn__FriendPersonality__dtor_base(p);
    func_00105110(p);
}
}  // namespace n00114850

// 00114888 (gap function, not written before)
namespace g00114888 {
extern u8 D_00340000 asm("D_00340000");
extern u8 kn_goofy_action_table asm("kn_goofy_action_table");
extern u8 kn_goofy_vtable asm("kn_goofy_vtable");
void kn__FriendPersonality__FriendPersonality_base(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z45kn__FriendPersonality__FriendPersonality_basejjjjjjjj");
// Goofy's party AI constructor: builds the base friend personality, sets the Goofy vtable and his
// action table (18 entries).
/*TARGET 001148d0*/
u32 func_00114888(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("func_00114888");
u32 func_00114888(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    KnFriendPersonality* friendPersonality = (KnFriendPersonality*)a0;
    u32 result = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__FriendPersonality_base)(a0, a1, a2, a3, a4, a5, a6, a7);
    u32 action_tbl = (u32)&kn_goofy_action_table;
    u32 r14 = (u32)&D_00340000;
    *(volatile s32*)&friendPersonality->action_tbl = action_tbl;
    r14 = (u32)&kn_goofy_vtable;
    friendPersonality->vtbl = r14;
    *(volatile s32*)&friendPersonality->action_tbl_size = 18;
    return result;
}
}  // namespace g00114888

// 001148d0 (was src/anon/tiny_auto80_solver.cpp)
namespace n001148d0 {
extern u8 D_00340000 asm("D_00340000");
extern u8 kn_goofy_action_table asm("kn_goofy_action_table");
extern u8 kn_goofy_vtable asm("kn_goofy_vtable");
void kn__FriendPersonality__FriendPersonality_base(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z45kn__FriendPersonality__FriendPersonality_basejjjjjjjj");
// Goofy constructor: builds the friend personality base, sets his vtable and his 18-entry table
// (probably actions).
/*TARGET 001148d0*/
u32 kn__Goofy__Goofy(u32 friendPersonality, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z16kn__Goofy__Goofyjjjjjjjj");
u32 kn__Goofy__Goofy(u32 friendPersonality, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 result = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__FriendPersonality_base)(friendPersonality, a1, a2, a3, a4, a5, a6, a7);
    ((KnFriendPersonality*)friendPersonality)->vtbl = (u32)&kn_goofy_vtable;
    ((KnFriendPersonality*)friendPersonality)->action_tbl_size = 18;
    ((KnFriendPersonality*)friendPersonality)->action_tbl = (s32)&kn_goofy_action_table;
    return result;
}
}  // namespace n001148d0

// 00114918 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n00114918 {
u32 kn__FriendPersonality__dtor_base(u32, u32, u32, u32) asm("_Z32kn__FriendPersonality__dtor_basejjjj");
extern u8 kn_goofy_vtable asm("kn_goofy_vtable");
// Goofy destructor (base variant): restores the Goofy vtable and runs the friend personality destructor.
/*TARGET 00114918*/
u32 kn__Goofy__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z20kn__Goofy__dtor_basejjjj");
u32 kn__Goofy__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&kn_goofy_vtable;
    ((KnFriendPersonality*)r4)->vtbl = r15;
    u32 (*fp_call4_00113668)(u32, u32, u32, u32) = kn__FriendPersonality__dtor_base;
    r2 = fp_call4_00113668(r4, r5, r6, r7);
    return r2;
}
}  // namespace n00114918

// 00114940 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n00114940 {
u32 kn__FriendPersonality__dtor_base(u32, u32, u32, u32) asm("_Z32kn__FriendPersonality__dtor_basejjjj");
extern u8 kn_goofy_vtable asm("kn_goofy_vtable");
// Goofy destructor: restores the Goofy vtable and runs the friend personality destructor.
/*TARGET 00114940*/
u32 kn__Goofy__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z15kn__Goofy__dtorjjjj");
u32 kn__Goofy__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&kn_goofy_vtable;
    ((KnFriendPersonality*)r4)->vtbl = r15;
    u32 (*fp_call4_00113668)(u32, u32, u32, u32) = kn__FriendPersonality__dtor_base;
    r2 = fp_call4_00113668(r4, r5, r6, r7);
    return r2;
}
}  // namespace n00114940

// 00114968 (was src/anon/batch_w11.cpp)
namespace n00114968 {
// 0x0010f6b8: definition moved into src/anon/unit_0010f338.cpp

extern u32 kn_goofy_vtable asm("kn_goofy_vtable");
void kn__FriendPersonality__dtor_base(void*) asm("kn__FriendPersonality__dtor_base");
void func_00105110(void*) asm("func_00105110");
// Goofy personality destructor.
/*TARGET 00114968*/
void kn__Goofy__deletingDtor(void** p) asm("kn__Goofy__deletingDtor");
void kn__Goofy__deletingDtor(void** p) {
    *p = &kn_goofy_vtable;
    kn__FriendPersonality__dtor_base(p);
    func_00105110(p);
}
}  // namespace n00114968

