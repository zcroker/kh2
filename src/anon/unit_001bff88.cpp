/*
 * System overview: attack hit bookkeeping (YS::ATTACK_CHECK).
 * What it does in the game: every attack gets an id from a round-robin pool of 256; each object
 *   remembers which attack ids already hit it so one swing hits only once, counts combo hits (reset
 *   when the combo group changes) and keeps four hit-interval timers for attacks that hit repeatedly.
 * Main functions: YS::ATTACK_CHECK::Init, NewAttackId, FreeAttackId, the constructor, is_strike,
 *   is_hit, hit, hit_interval_attack, unhit, exec.
 * Globals: ys_attack_check_slot_bits, ys_attack_check_list.
 * Connections: YS::ATTACKPARAM and YS::BTLOBJ (battle objects).
 */
#include "../common/types.h"
#include "../yasui/libys/commandmenu.hpp"
#include "unit_0018d050_structs.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../tozawa/menu_sound.hpp"

// ---- 001bff88 from src/anon/batch_w212.cpp
namespace n001bff88 {
struct W212P { u32 a, b; void clr() { this->a = 0; this->b = 0; } };
extern u32 ys_attack_check_slot_bits[8] asm("ys_attack_check_slot_bits");
extern u32 ys_attack_check_last_id asm("ys_attack_check_last_id");
extern u32 ys_attack_check_combo_group asm("ys_attack_check_combo_group");
extern W212P ys_attack_check_list asm("ys_attack_check_list");
// Attack check init: clears the slots and resets the attack id counter and list.
void YS__ATTACK_CHECK__Init() asm("YS__ATTACK_CHECK__Init");
void YS__ATTACK_CHECK__Init() {
    for (s32 i = 7; i >= 0; i--) ys_attack_check_slot_bits[7 - i] = 0;
    ys_attack_check_combo_group = 256;
    ys_attack_check_last_id = 0;
    ys_attack_check_list.clr();
}
}  // namespace n001bff88

// ---- 001bffd8 from src/anon/batch_w53.cpp
namespace n001bffd8 {
extern u32 ys_attack_check_slot_bits[] asm("ys_attack_check_slot_bits");
extern s32 ys_attack_check_last_id asm("ys_attack_check_last_id");
// Hands out a new attack id: steps a round-robin counter until it finds an id not marked
// in the 256-bit in-use table, marks it and returns it (0 when all are taken).
u32 YS__ATTACK_CHECK__NewAttackId(void) asm("YS__ATTACK_CHECK__NewAttackId");
u32 YS__ATTACK_CHECK__NewAttackId(void) {
    for (s32 i = 0; i < 256; i++) {
        s32 c = (ys_attack_check_last_id + 1) % 255;
        ys_attack_check_last_id = c;
        u32 id = c + 1;
        u32* w = &ys_attack_check_slot_bits[id >> 5];
        u32 m = 1 << (id & 31);
        if (!(*w & m)) {
            *w |= m;
            return id;
        }
    }
    return 0;
}
}  // namespace n001bffd8

// ---- 001c0058 from src/anon/tiny_auto80_solver.cpp
namespace n001c0058 {
extern u8 ys_attack_check_slot_bits asm("ys_attack_check_slot_bits");
// Frees an attack id in the in-use bit table.
void YS__ATTACK_CHECK__FreeAttackId(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z30YS__ATTACK_CHECK__FreeAttackIdjjjjjjjj");
void YS__ATTACK_CHECK__FreeAttackId(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 idx = a0 >> 5;
    u32 base = (u32)&ys_attack_check_slot_bits;
    idx <<= 2;
    idx += base;
    a0 &= 31;
    u32 mask = 1;
    u32 val = *(u32*)idx;
    mask <<= a0;
    mask = ~mask;
    val &= mask;
    *(u32*)idx = val;
}
}  // namespace n001c0058

// ---- 001c0090 from src/anon/batch_w7.cpp
namespace n001c0090 {
extern s32 ys_attack_check_combo_group asm("ys_attack_check_combo_group");
s32 new_combo_group(void) asm("_ZN2YS12ATTACK_CHECK13NewComboGroupEv");
s32 new_combo_group(void) {
    if (++ys_attack_check_combo_group > 0x10000000) ys_attack_check_combo_group = 256;
    return ys_attack_check_combo_group;
}
}  // namespace n001c0090

// ---- 001c00c0 gap
namespace n001c00c0 {
struct L_001c00c0 { YsAttackCheck* head; YsAttackCheck* tail; };
extern L_001c00c0 ys_attack_check_list asm("ys_attack_check_list");
// Attack check constructor for `owner`: clears hit bits, combo data and the 4 timers,
// and appends it to the attack check list.
void func_001c00c0(YsAttackCheck* p, u32 owner) asm("func_001c00c0");
void func_001c00c0(YsAttackCheck* p, u32 owner) {
    p->owner = (YsAtkBtlObj*)owner;
    for (s32 i = 0; i < 8; i++) p->hit_bits[i] = 0;
    p->combo_group = 0;
    p->combo_count = 0;
    p->combo_timer_bits = 0;
    YsAttackCheckTimer* q = p->timers;
    for (s32 n = 3; n != -1; n--) { q->attack_id = 0; q++; }
    L_001c00c0* l = &ys_attack_check_list;
    if (!l->tail) {
        l->tail = p;
        l->head = p;
        p->next = 0;
    } else {
        l->tail->next = p;
        p->next = 0;
        l->tail = p;
    }
}
}  // namespace n001c00c0

// ---- 001c0150 from src/anon/batch_wcx2.cpp
namespace n001c0150 {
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
void LIGHTSET__init(void* p) asm("LIGHTSET__init");
struct PoolI {
    u8 d[112];
    PoolI() { LIGHTSET__init(this); }
    ~PoolI() {}
} __attribute__((aligned(16)));
struct L_001c0150 { YsAttackCheck* head; YsAttackCheck* tail; };
extern L_001c0150 ys_attack_check_list asm("ys_attack_check_list");
// Attack check constructor for `owner`: clears hit bits, combo data and the 4 timers,
// and appends it to the attack check list.
void YS__ATTACK_CHECK__ATTACK_CHECK(YsAttackCheck* p, u32 owner) asm("YS__ATTACK_CHECK__ATTACK_CHECK");
void YS__ATTACK_CHECK__ATTACK_CHECK(YsAttackCheck* p, u32 owner) {
    p->owner = (YsAtkBtlObj*)owner;
    for (s32 i = 0; i < 8; i++) p->hit_bits[i] = 0;
    p->combo_group = 0;
    p->combo_count = 0;
    p->combo_timer_bits = 0;
    YsAttackCheckTimer* q = p->timers;
    for (s32 n = 3; n != -1; n--) { q->attack_id = 0; q++; }
    L_001c0150* l = &ys_attack_check_list;
    if (!l->tail) {
        l->tail = p;
        l->head = p;
        p->next = 0;
    } else {
        l->tail->next = p;
        p->next = 0;
        l->tail = p;
    }
}
}  // namespace n001c0150

// ---- 001c01e0 gap
namespace n001c01e0 {
struct L_001c01e0 { YsAttackCheck* head; YsAttackCheck* tail; };
extern L_001c01e0 ys_attack_check_list asm("ys_attack_check_list");
#define NX(o) ((o)->next)
// Unlinks an attack check from the global attack check list.
void func_001c01e0(YsAttackCheck* p) asm("func_001c01e0");
void func_001c01e0(YsAttackCheck* p) {
    YsAttackCheck* prev;
    if (p == ys_attack_check_list.head) {
        ys_attack_check_list.head = NX(p);
        prev = 0;
    } else {
        prev = ys_attack_check_list.head;
        while (NX(prev) != p) prev = NX(prev);
        NX(prev) = NX(p);
    }
    if (p == ys_attack_check_list.tail) ys_attack_check_list.tail = prev;
    NX(p) = 0;
}
#undef NX
}  // namespace n001c01e0

// ---- 001c0248 from src/anon/tiny_wrappers_more80_reloc.cpp
namespace n001c0248 {
u32 list_unlink_off80(u32, u32, u32, u32) asm("_Z17list_unlink_off80jjjj");
extern u8 ys_attack_check_list asm("ys_attack_check_list");
u32 YS__ATTACK_CHECK__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22YS__ATTACK_CHECK__dtorjjjj");
u32 YS__ATTACK_CHECK__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    return list_unlink_off80((u32)&ys_attack_check_list, a0, a2, a3);
}
}  // namespace n001c0248

// ---- 001c0268 from src/anon/batch_w8.cpp
namespace n001c0268 {
// Returns 1 if an attack has not already hit (its bit is clear).
u32 YS__ATTACK_CHECK__is_strike(u32* bits, YsAttack* o) asm("YS__ATTACK_CHECK__is_strike");
u32 YS__ATTACK_CHECK__is_strike(u32* bits, YsAttack* o) {
    u32 b = o->attack_id;
    bits += b >> 5;
    return (bits[1] & (1 << (b & 31))) == 0;
}
}  // namespace n001c0268

// ---- 001c0298 from src/anon/batch_w56.cpp
namespace n001c0298 {
inline bool is_kind_5_or_6(u8 v) { return (u8)(v - 5) < 2; }
// Returns 1 when an attack may hit this target: not already hit by this attack id and in
// a compatible combo group.
s32 YS__ATTACK_CHECK__is_hit(YsAttackCheck* a, YsAttack* b) asm("YS__ATTACK_CHECK__is_hit");
s32 YS__ATTACK_CHECK__is_hit(YsAttackCheck* a, YsAttack* b)
{
    if (is_kind_5_or_6(b->info->kind)) return 1;
    u32 k = b->attack_id;
    u32* bits = a->hit_bits;
    if (bits[k >> 5] & (1 << (k & 31))) return 0;
    s32 c = b->combo_group;
    if (c == a->combo_group || c == 255) return 1;
    if (0.0f < a->combo_timer) return 0;
    return 1;
}
}  // namespace n001c0298

// ---- 001c0320 from src/anon/batch_w84.cpp
namespace n001c0320 {
u8 YS__ATTACK_CHECK__is_hit(YsAttackCheck*, YsAttack*, u8*) asm("YS__ATTACK_CHECK__is_hit");
YsComboParam* YS__ATTACKPARAM__get_combo_param(YsAtkInfo*, u32) asm("YS__ATTACKPARAM__get_combo_param");
void YS__ATTACK_CHECK__hit_interval_attack(YsAttackCheck*, YsAttack*, YsComboParam*) asm("YS__ATTACK_CHECK__hit_interval_attack");
static inline void SetBit(u32* bits, u32 k) {
    u32* w = bits + (k >> 5);
    *w |= 1 << (k & 31);
}
// Registers a hit of attack `b`: updates the combo count (reset when the combo group
// changes), starts the combo timer for the player side, applies the hit interval, and
// marks the attack as hit. Returns the combo params.
YsComboParam* YS__ATTACK_CHECK__hit(YsAttackCheck* a, YsAttack* b, u8* out) asm("YS__ATTACK_CHECK__hit");
YsComboParam* YS__ATTACK_CHECK__hit(YsAttackCheck* a, YsAttack* b, u8* out) {
    u8 r = YS__ATTACK_CHECK__is_hit(a, b, out);
    *out = r;
    if (r) {
        if ((u32)b->combo_group != (u32)a->combo_group) {
            a->combo_group = b->combo_group;
            a->combo_count = 0;
        } else {
            a->combo_count++;
        }
        if (a->owner && (a->owner->flags_588 & 4)) a->combo_timer = 30.0f;
    }
    YsComboParam* v = YS__ATTACKPARAM__get_combo_param(b->info, a->combo_count);
    if (v->interval) YS__ATTACK_CHECK__hit_interval_attack(a, b, v);
    SetBit(a->hit_bits, b->attack_id);
    return v;
}
}  // namespace n001c0320

// ---- 001c0410 from src/anon/batch_w1736.cpp
namespace n001c0410 {
struct w1736_S1 { u8 pad[0x1c]; s32 x1c; };
struct w1736_S2 { u8 pad[0x26]; union { u16 h26; u8 b; }; };
struct w1736_E { s32 x30; f32 f34; };
struct w1736_S0 { u8 pad[0x30]; w1736_E e[4]; };
// Attack check: records a hit in the first free of four slots, with its hit interval.
void YS__ATTACK_CHECK__hit_interval_attack(w1736_S0* a, w1736_S1* b, w1736_S2* c) asm("YS__ATTACK_CHECK__hit_interval_attack");
void YS__ATTACK_CHECK__hit_interval_attack(w1736_S0* a, w1736_S1* b, w1736_S2* c) {
    for (s32 i = 0; i < 4; i++) {
        if (a->e[i].x30 == 0) {
            a->e[i].x30 = b->x1c;
            a->e[i].f34 = c->h26;
            return;
        }
    }
}
}  // namespace n001c0410

// ---- 001c0458 from src/anon/batch_w22.cpp
namespace n001c0458 {
// Clears the hit bit of an attack so it can hit again.
void YS__ATTACK_CHECK__unhit(YsAttackCheck* bits, YsAttack* o) asm("YS__ATTACK_CHECK__unhit");
void YS__ATTACK_CHECK__unhit(YsAttackCheck* bits, YsAttack* o) {
    u32 i = o->attack_id;
    u32* w = bits->hit_bits;
    w += i >> 5;
    *w &= ~(1 << (i & 31));
}
}  // namespace n001c0458

// ---- 001c0490 from src/anon/batch_w80.cpp
namespace n001c0490 {
struct U3_Tmr { u32 id; f32 t; };
struct U3_TmrSet { u32 f0; u32 bits[10]; f32 f44; U3_Tmr tm[4]; };
extern union { f32 f; u32 u; } U3_D_00349e10_u asm("dk_vsync_func_frame_time");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
s32 YS__BTLOBJ__is_damage_motion(u32) asm("YS__BTLOBJ__is_damage_motion");
// Attack check update: counts down the combo timer (unless in a damage motion) and each
// of the 4 hit interval timers, clearing the attack's hit bit when one runs out.
void YS__ATTACK_CHECK__exec(U3_TmrSet* s) asm("YS__ATTACK_CHECK__exec");
void YS__ATTACK_CHECK__exec(U3_TmrSet* s) {
    s32 i;
    if (s->f44 > 0.0f) {
        if (!s->f0 || !YS__BTLOBJ__is_damage_motion(s->f0)) s->f44 -= dk_vsync_func_frame_time;
    }
    U3_Tmr* t = s->tm;
    u32* bits = s->bits;
    for (i = 0; i < 4; i++, t++) {
        if (t->id) {
            t->t -= U3_D_00349e10_u.f;
            if (t->t <= 0.0f) {
                u32* w = &bits[t->id >> 5];
                *w &= ~(1 << (t->id & 31));
                t->id = 0;
            }
        }
    }
}
}  // namespace n001c0490

// ---- 001c0560 from src/anon/batch_w24.cpp
namespace n001c0560 {
struct N80 { u8 _0[80]; N80* next; };
extern N80* ys_attack_check_list asm("ys_attack_check_list");
void YS__ATTACK_CHECK__exec(N80*) asm("YS__ATTACK_CHECK__exec");
void YS__ATTACK_CHECK__Exec(void) asm("YS__ATTACK_CHECK__Exec");
void YS__ATTACK_CHECK__Exec(void) {
    N80* n = 0;
    while ((n = !n ? *(N80* volatile*)&ys_attack_check_list : n->next) != 0) YS__ATTACK_CHECK__exec(n);
}
}  // namespace n001c0560

// ---- 001c05b0 from src/anon/batch_w49.cpp
namespace n001c05b0 {
void unit_001bff88__static_init_destruct(u32, u32, u32, u32) asm("_Z35unit_001bff88__static_init_destructjjjj");
extern u32 ys_attack_check_slot_bits[8] asm("ys_attack_check_slot_bits");
struct S1d49350 { u32 a, b; };
extern S1d49350 ys_attack_check_list asm("ys_attack_check_list");
// Clears the attack check slots and list at startup.
void unit_001bff88__static_init_destruct(u32 a, u32 b, u32, u32) {
    if (b == 0xffff && a == 1) {
        u32* p = ys_attack_check_slot_bits;
        for (s32 i = 7; i >= 0; i--) *p++ = 0;
    }
    if (b == 0xffff && a == 1) {
        ys_attack_check_list.a = 0;
        ys_attack_check_list.b = 0;
    }
}
}  // namespace n001c05b0

// ---- 001c0618 from src/anon/tiny_wrappers_more.cpp
namespace n001c0618 {
u32 unit_001bff88__static_init_destruct(u32, u32, u32, u32) asm("_Z35unit_001bff88__static_init_destructjjjj");
u32 YS__ATTACK_CHECK__static_init(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z29YS__ATTACK_CHECK__static_initjjjj");
u32 YS__ATTACK_CHECK__static_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    return unit_001bff88__static_init_destruct(0x00000001u, 0x0000ffffu, a2, a3);
}
}  // namespace n001c0618

