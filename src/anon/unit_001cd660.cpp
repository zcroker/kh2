/*
 * System overview: lock-on priority targets, the attack chooser, preferences and crowd events
 *   (YS::PRIORITYTARGET, YS::CHOOSE_ATTACK, YS::PREF, YS::CROWD_EVENT).
 * What it does in the game: keeps up to 8 priority lock-on candidates; picks which attack an object
 *   (enemy or party member) should use by checking its attack table against targets and collision;
 *   reads the preference table (player and form parameters); and creates crowd event objects that
 *   spawn crowd members at their spawn points.
 * Main functions: YS__PRIORITYTARGET__search/set, the CHOOSE_ATTACK constructor, check_collision/
 *   check_enemy/get_attack, YS__PREF__Init, offset_table_get_or_default, the CROWD_EVENT
 *   constructors, Create and _OVR_appear.
 * Globals: rand_state, ys_pref_table, ys_pref_player, the tag strings (PLYR, FMAB, PRTY).
 * Connections: the crowd spawner (unit_001c5b90.cpp) and the YS object and lock-on systems.
 */
#include "../common/types.h"
#include "unit_001cd660_structs.hpp"

// Lock-on target file (0x1cd660-0x1ce6e8): the 8-entry target slot list, the lock-on state
// (C2/C1 constructor pair 0x1cd948/0x1cda88), the target scan, the 4-char resource tags
// ("plyr", "fmab", "prty", "magi", "sstm"), the lock-on marker object and its particle
// callback, and the file's static initialiser + _GLOBAL__I_ stub. The globals stay data.

// ---- 0x1cd660
namespace n001cd660 {
void YS__PRIORITYTARGET__clear(u8* a0) asm("_Z25YS__PRIORITYTARGET__clearPh");
void YS__PRIORITYTARGET__clear(u8* a0) {
    s32 t7 = 7;
    u8* p = a0 + 4;
    do {
        *(u32*)p = 0;
        --t7;
        p += 8;
    } while (t7 >= 0);
}
}  // namespace n001cd660

// ---- 0x1cd690
namespace n001cd690 {
struct W1825Slot { u32 val; void* obj; };
s32 YS__OBJ__is_exist(void*) asm("YS__OBJ__is_exist");
static inline bool w1825_dead(void* p)
{
    bool r = 0;
    if (!p || !YS__OBJ__is_exist(p)) r = 1;
    return r;
}
// Priority target list: clears dead entries from the 8 slots, then stores `obj` with
// value `val` in its existing slot or in a free one.
void YS__PRIORITYTARGET__search(W1825Slot* s, u32 val, void* obj) asm("YS__PRIORITYTARGET__search");
void YS__PRIORITYTARGET__search(W1825Slot* s, u32 val, void* obj) {
    W1825Slot* e;
    s32 i;
    W1825Slot* found;
    for (i = 7, e = s; i >= 0; i--, e++) {
        if (!w1825_dead(e->obj)) {
            if (!YS__OBJ__is_exist(e->obj)) e->obj = 0;
        }
    }
    if (!YS__OBJ__is_exist(obj)) return;
    found = 0;
    for (i = 0; i < 8; i++) {
        if (s[i].obj == obj) { found = &s[i]; break; }
        if (w1825_dead(s[i].obj)) found = &s[i];
    }
    found->val = val;
    found->obj = obj;
}
}  // namespace n001cd690

// ---- 0x1cd7a8
namespace n001cd7a8 {
typedef struct { s32 lvl; s32 id; } W1572_Cand;
extern u32 rand_state asm("rand_state");
s32 YS__OBJ__is_exist(s32) __asm__("_Z17YS__OBJ__is_existjjjj");
u64 __udivdi3(u64, u64) asm("__udivdi3");
static inline u8 W1572_Invalid(s32 id) {
    u8 r = 0;
    if (id == 0 || YS__OBJ__is_exist(id) == 0) r = 1;
    return r;
}
// Picks a priority lock-on target from the 8 candidates in `arg`: returns the first valid one with
// level 0 at once, otherwise a random one among those with the lowest level. Returns its id, or 0.
s32 YS__PRIORITYTARGET__set(W1572_Cand* arg) asm("YS__PRIORITYTARGET__set");
s32 YS__PRIORITYTARGET__set(W1572_Cand* arg) {
    s32 n = 0;
    W1572_Cand c[8];
    s32 i;
    { W1572_Cand* q = c; s32 k = 7; do { q->id = 0; q++; } while (--k != -1); }
    for (i = 0; i < 8; i++) {
        if (W1572_Invalid(arg[i].id)) continue;
        if (YS__OBJ__is_exist(arg[i].id) == 0) continue;
        if (arg[i].lvl == 0) return arg[i].id;
        if (W1572_Invalid(c[0].id) || arg[i].lvl < c[0].lvl) {
            c[0] = arg[i];
            n = 1;
        } else if (c[0].lvl == arg[i].lvl) {
            c[n++] = arg[i];
        }
    }
    if (n > 0) {
        u32 r;
        u64 d;
        r = rand_state * 0x10dcd;
        rand_state = r;
        d = __udivdi3((u64)(u32)(n - 1) + 0x100000000ULL, (u64)(u32)n);
        return c[(s32)__udivdi3((u64)r, d)].id;
    }
    return 0;
}
}  // namespace n001cd7a8

// 0x1cd948 (not in the layout): the C2 copy of the lock-on constructor, same body as 0x1cda88.
// shared by the functions below (was copied into each namespace)
struct Vq;
struct Lockon;
struct V4;
struct Vq {
    f32 x, y, z, w;
    Vq& operator=(const Vq& s) {
        if (this != &s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&s) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct Lockon { u32 target; u32 pad4[3]; Vq aim; Vq tpos; Vq dir; u32 obj; u32 objId; u32 pad72[2]; Vq opos; u32 t96; u32 t100; };
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));

namespace n001cd948 {
static inline void QCOPY(void* d, const void* s) {
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
}
static inline Vq operator-(const Vq& a, const Vq& b) {
    Vq r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline f32 Normalize(Vq& d) {
    f32 len;
    asm volatile(
        "lqc2 $vf1, 0(%1)\n\t"
        "vmul.xyz $vf2, $vf1, $vf1\n\t"
        "vaddy.x $vf2, $vf2, $vf2y\n\t"
        "vaddz.x $vf2, $vf2, $vf2z\n\t"
        "vsqrt Q, $vf2x\n\t"
        "vwaitq\n\t"
        "cfc2.ni $8, $vi22\n\t"
        "vaddq.x $vf2, $vf0, Q\n\t"
        "mtc1 $8, %0\n\t"
        "vnop\n\t"
        "vdiv Q, $vf0w, $vf2x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf1, $vf1, Q\n\t"
        "sqc2 $vf1, 0(%1)"
        : "=f"(len) : "r"(&d) : "$8", "memory");
    return len;
}
static inline Vq operator*(const Vq& a, f32 s) {
    Vq r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "f"(s) : "$8", "memory");
    return r;
}
s32 func_00190140(u32) asm("func_00190140");
Vq* YS__OBJ__get_pos(u8*) asm("YS__OBJ__get_pos");
void YS__TARGET__make_collision(u32, Vq*) asm("YS__TARGET__make_collision");
Vq YS__OBJ__get_dir(u32) asm("YS__OBJ__get_dir");
// Second copy of the attack chooser constructor: stores the object and valid target,
// saves the object's position and the direction to the target (or the object's own
// direction).
void func_001cd948(Lockon* l, u32 obj, u32 tgt) asm("func_001cd948");
void func_001cd948(Lockon* l, u32 obj, u32 tgt) {
    u32* aim = (u32*)&l->aim;
    Vq* opos = &l->opos;
    l->target = func_00190140(tgt) ? tgt : 0;
    aim[3] = 0;
    l->obj = obj;
    l->objId = ((YsBtlObj*)obj)->lockon_id;
    QCOPY(opos, YS__OBJ__get_pos((u8*)obj));                          
    l->t96 = 0;
    l->t100 = 0;
    Vq v;
    if (l->target) {
        YS__TARGET__make_collision(l->target, (Vq*)aim);
        v = l->tpos - *opos;
        v.y = 0;
        Normalize(v);
        l->dir = v;
    } else {
        l->dir = YS__OBJ__get_dir(l->obj);
    }
}
}  // namespace n001cd948

// ---- 0x1cda88
namespace n001cda88 {
static inline void QCOPY(void* d, const void* s) {
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
}
static inline Vq operator-(const Vq& a, const Vq& b) {
    Vq r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline f32 Normalize(Vq& d) {
    f32 len;
    asm volatile(
        "lqc2 $vf1, 0(%1)\n\t"
        "vmul.xyz $vf2, $vf1, $vf1\n\t"
        "vaddy.x $vf2, $vf2, $vf2y\n\t"
        "vaddz.x $vf2, $vf2, $vf2z\n\t"
        "vsqrt Q, $vf2x\n\t"
        "vwaitq\n\t"
        "cfc2.ni $8, $vi22\n\t"
        "vaddq.x $vf2, $vf0, Q\n\t"
        "mtc1 $8, %0\n\t"
        "vnop\n\t"
        "vdiv Q, $vf0w, $vf2x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf1, $vf1, Q\n\t"
        "sqc2 $vf1, 0(%1)"
        : "=f"(len) : "r"(&d) : "$8", "memory");
    return len;
}
static inline Vq operator*(const Vq& a, f32 s) {
    Vq r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "f"(s) : "$8", "memory");
    return r;
}
s32 func_00190140(u32) asm("func_00190140");
Vq* YS__OBJ__get_pos(u8*) asm("YS__OBJ__get_pos");
void YS__TARGET__make_collision(u32, Vq*) asm("YS__TARGET__make_collision");
Vq YS__OBJ__get_dir(u32) asm("YS__OBJ__get_dir");
// Constructor of the attack chooser: stores the object and valid target, saves the
// object's position and the direction to the target (or the object's own direction
// without one).
void YS__CHOOSE_ATTACK__CHOOSE_ATTACK(Lockon* l, u32 obj, u32 tgt) asm("YS__CHOOSE_ATTACK__CHOOSE_ATTACK");
void YS__CHOOSE_ATTACK__CHOOSE_ATTACK(Lockon* l, u32 obj, u32 tgt) {
    u32* aim = (u32*)&l->aim;
    Vq* opos = &l->opos;
    l->target = func_00190140(tgt) ? tgt : 0;
    aim[3] = 0;
    l->obj = obj;
    l->objId = ((YsBtlObj*)obj)->lockon_id;
    QCOPY(opos, YS__OBJ__get_pos((u8*)obj));                          
    l->t96 = 0;
    l->t100 = 0;
    Vq v;
    if (l->target) {
        YS__TARGET__make_collision(l->target, (Vq*)aim);
        v = l->tpos - *opos;
        v.y = 0;
        Normalize(v);
        l->dir = v;
    } else {
        l->dir = YS__OBJ__get_dir(l->obj);
    }
}
}  // namespace n001cda88

// ---- 0x1cdbc8
namespace n001cdbc8 {
struct W1980V81 {
    f32 x, y, z, w;
    W1980V81() {}
    W1980V81& operator=(const W1980V81& o) {
        if (this != &o) {
            asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory");
        }
        return *this;
    }
    W1980V81 operator-(const W1980V81& b) const {
        W1980V81 r;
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
    f32 dot(const W1980V81& b) const {
        f32 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvmul.xyz $vf1, $vf1, $vf2\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0\n\t.set reorder"
                 : "=f"(r) : "r"(this), "r"(&b) : "$8", "memory");
        return r;
    }
} __attribute__((aligned(16)));
struct W1980Ent81 { u8 a; u8 kind; u8 pad[66]; };
struct W1980List81 { s32 count; W1980Ent81 e[1]; };
struct W1980Tgt81 { f32 f0; f32 h; u8 pad[8]; W1980V81 pos; };
struct W1980Bits81 {
    u32 w[1];
    void set(u32 i) { u32* q = &w[i >> 5]; *q |= 1 << (i & 31); }
    void set2(s32 i) { w[(u32)i >> 5] |= 1 << (i & 31); }
};
struct W1980Self81 { u8 pad[0x30]; W1980V81 dir; void* ctx; W1980List81* list; u8 pad2[8]; W1980V81 pos; W1980Bits81 bits; };
s32 YS__PARTYATTACK__is_active(W1980Ent81*, void*) asm("YS__PARTYATTACK__is_active");
s32 YS__PARTYATTACK__is_in(W1980Ent81*, void*, W1980Tgt81*, f32, f32, f32) asm("YS__PARTYATTACK__is_in");
// Party attack check: for each attack of kind `kind` that is active, tests the target's
// horizontal distance, height difference and facing angle and sets the bit for attacks
// in range.
void YS__CHOOSE_ATTACK__check_collision(W1980Self81* self, W1980Tgt81* t, s32 kind) asm("YS__CHOOSE_ATTACK__check_collision");
void YS__CHOOSE_ATTACK__check_collision(W1980Self81* self, W1980Tgt81* t, s32 kind) {
    W1980V81 d;
    d = t->pos - self->pos;
    f32 dy = d.y;
    d.y = 0;
    f32 h = d.normalize() - t->h;
    if (h < 0.0f) h = 0.0f;
    f32 c = d.dot(self->dir) < 1.0f ? d.dot(self->dir) : 1.0f;
    s32 i;
    for (i = 0; i < self->list->count; i++) {
        if (self->list->e[i].kind == kind && YS__PARTYATTACK__is_active(&self->list->e[i], self->ctx)) {
            if (YS__PARTYATTACK__is_in(&self->list->e[i], self->ctx, t, h, dy, c)) {
                self->bits.set(i);
            }
        }
    }
}
}  // namespace n001cdbc8

// ---- 0x1cddb8
namespace n001cddb8 {
struct B32 { f32 a, y, c; u32 d; V4 pos; };
struct It { u8* cur; u8 pad[28]; };
void func_00190128(It*) asm("func_00190128");
u8* YS__TARGET__each(It*, u8*) asm("YS__TARGET__each");
void YS__CHOOSE_ATTACK__check_collision(u32, B32*, s32) asm("YS__CHOOSE_ATTACK__check_collision");
void YS__COLLISION__set(B32*, u8*, u8*) asm("YS__COLLISION__set");
// Checks every lock-on target of party characters against the attack's collision for the
// attack chooser.
void YS__CHOOSE_ATTACK__check_enemy(u32 a) asm("YS__CHOOSE_ATTACK__check_enemy");
void YS__CHOOSE_ATTACK__check_enemy(u32 a) {
    It it;
    func_00190128(&it);
    B32 b;
    b.d = 0;
    u8* o = 0;
    while ((o = YS__TARGET__each(&it, o)) != 0) {
        if (YS_PARTY(it.cur)->flags_588 & 0x20000) {
            YS__COLLISION__set(&b, it.cur, o);
            YS__CHOOSE_ATTACK__check_collision(a, &b, 2);
        }
    }
}
}  // namespace n001cddb8

// ---- 0x1cde58
namespace n001cde58 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QV {
    f32 x, y, z, w;
    QV() {}
    QV(const QV& o) { QCOPY(this, &o); }
    QV& operator=(const QV& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
static inline QV ScaleQ(const QV& a, f32 k) {
    QV r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "f"(k) : "$8", "memory");
    return r;
}
struct CDE58Ent { s32 f0; u8 f4; u8 f5; u8 pad[62]; };
typedef CDE58Ent CDE58Tab;
struct CDE58Sub8 { s32 f0; s32 f4; s32 f8; };
struct CDE58Sub130 { u8 pad[0x2c]; f32 f2c; };
struct CDE58A {
    u8 pad0[0xc];
    CDE58Sub8* f0c;
    u8 pad10[0x120];
    CDE58Sub130* f130;
    u8 pad134[0x2c];
    s32 f160;
    u8 pad164[0x44c];
    f32 f5b0;
    u8 pad5b4[0x25c];
    s32 f810;
};
struct CDE58O {
    s32 f0;
    u8 pad4[0xc];
    u8 f10[0x20];
    QV v30;
    CDE58A* f40;
    CDE58Tab* f44;
    u8 pad48[0x18];
    u32 bits[4];
};
void YS__CHOOSE_ATTACK__check_enemy(CDE58O*) asm("YS__CHOOSE_ATTACK__check_enemy");
void YS__CHOOSE_ATTACK__check_collision(CDE58O*, void*, s32) asm("YS__CHOOSE_ATTACK__check_collision");
s32 YS__PARTYATTACK__is_active(CDE58Ent*, CDE58A*) asm("YS__PARTYATTACK__is_active");
s32 YS__OBJ__is_jump(CDE58A*) asm("YS__OBJ__is_jump");
QV YS__OBJ__calc_land_movement(CDE58A*, QV) asm("YS__OBJ__calc_land_movement");
s32 YS__OBJ__is_fall(CDE58A*, QV*) asm("YS__OBJ__is_fall");
u32 find_slot_by_byte(CDE58Tab*, s32) asm("find_slot_by_byte");
s32 YS__CHOOSE_ATTACK__select_entry(CDE58O*) asm("YS__CHOOSE_ATTACK__select_entry");
static inline __attribute__((always_inline)) bool cde58_chk(CDE58A* a) {
    bool r = false;
    if ((a->f0c->f8 & 2) || (a->f160 & 0x40)) r = true;
    return r;
}
static inline __attribute__((always_inline)) void cde58_put(u32* w, u32 i, s32 v) {
    u32* q = &w[i >> 5];
    u32 m = 1 << (i & 31);
    if (v) *q |= m;
}
static inline __attribute__((always_inline)) void cde58_set(u32* w, u32 i) {
    u32* q = &w[i >> 5];
    *q |= 1 << (i & 31);
}
static inline __attribute__((always_inline)) void cde58_scan(CDE58O* o) {
    CDE58Tab* t = o->f44;
    for (s32 i = 0; i < t->f0; i++, t = o->f44) {
        CDE58Ent* e = (CDE58Ent*)(i * 68 + (u32)t);
        if (e->f5 == 3) {
            cde58_put(o->bits, i, YS__PARTYATTACK__is_active((CDE58Ent*)&e->f4, o->f40));
        }
    }
}
// Enemy attack choice: checks enemies and collisions, scans the attack table, rules out
// attacks that would walk off a ledge, and picks an entry (falling back to air kind 9 or
// ground kind 5).
void YS__CHOOSE_ATTACK__get_attack(CDE58O* o) asm("YS__CHOOSE_ATTACK__get_attack");
void YS__CHOOSE_ATTACK__get_attack(CDE58O* o) {
    YS__CHOOSE_ATTACK__check_enemy(o);
    if (o->f0) YS__CHOOSE_ATTACK__check_collision(o, o->f10, 1);
    cde58_scan(o);
    QV v;
    v = ScaleQ(o->v30, o->f40->f5b0 + o->f40->f130->f2c);
    CDE58A* a = o->f40;
    bool hit = YS__OBJ__is_jump(a) || cde58_chk(a);
    bool ok = !hit;
    if (ok && o->f40->f810 == 0) {
        QV r = YS__OBJ__calc_land_movement(o->f40, v);
        if (YS__OBJ__is_fall(o->f40, &r)) {
            cde58_set(o->bits, find_slot_by_byte(o->f44, 1));
        }
    }
    if (!YS__CHOOSE_ATTACK__select_entry(o)) {
        if (YS__OBJ__is_jump(o->f40)) cde58_set(o->bits, find_slot_by_byte(o->f44, 9));
        else cde58_set(o->bits, find_slot_by_byte(o->f44, 5));
        YS__CHOOSE_ATTACK__select_entry(o);
    }
}
#undef QCOPY
}  // namespace n001cde58

// ---- 0x1ce0a8
namespace n001ce0a8 {
struct E1ce0a8 { u8 a; u8 b; s8 link; u8 c; u8 pad[4]; u16 id; u8 rest[58]; };
struct T1ce0a8 { s32 n; E1ce0a8 e[1]; };
s32 find_slot_by_byte(T1ce0a8*, s32) asm("find_slot_by_byte");
static inline u32 Bit1ce0a8(u32* b, u32 i) { return b[i >> 5] & (1 << (i & 31)); }
#define TAB1ce0a8 (*(T1ce0a8**)&((YsChooseAttack*)p)->table)
// Choose attack: returns the first enabled entry whose link equals its field a or whose id differs
// from the object's current motion; failing that, the entry linked from the first enabled entry
// that has a link, or 0.
E1ce0a8* YS__CHOOSE_ATTACK__select_entry(u8* p) asm("YS__CHOOSE_ATTACK__select_entry");
E1ce0a8* YS__CHOOSE_ATTACK__select_entry(u8* p) {
    E1ce0a8* r = 0;
    for (s32 i = 0; i < TAB1ce0a8->n; i++) {
        if (Bit1ce0a8(((YsChooseAttack*)p)->enabled, i)) {
            if (TAB1ce0a8->e[i].link == TAB1ce0a8->e[i].a || TAB1ce0a8->e[i].id != (u32)YS_PARTY(((YsChooseAttack*)p)->obj)->motion_id) return &TAB1ce0a8->e[i];
            if (!r && TAB1ce0a8->e[i].link >= 0) r = &TAB1ce0a8->e[find_slot_by_byte(TAB1ce0a8, TAB1ce0a8->e[i].link)];
        }
    }
    return r;
}
#undef TAB1ce0a8
}  // namespace n001ce0a8

// 4-char resource tags (.rodata 0x36e2c0)
extern "C" const char str_tag_plyr[8] = "plyr";
extern "C" const char str_tag_fmab[8] = "fmab";
extern "C" const char str_tag_prty[8] = "prty";
extern "C" const char str_tag_magi[8] = "magi";
extern "C" const char str_tag_sstm[8] = "sstm";

// ---- 0x1ce1a0
namespace n001ce1a0 {
extern u32 ys_pref_table asm("ys_pref_table");
extern u32 ys_pref_player asm("ys_pref_player");
extern u32 ys_pref_plyr asm("ys_pref_plyr");
extern u32 ys_pref_fmab asm("ys_pref_fmab");
extern u32 ys_pref_prty asm("ys_pref_prty");
extern u32 ys_pref_magi asm("ys_pref_magi");
extern char str_tag_plyr[] asm("str_tag_plyr");
extern char str_tag_fmab[] asm("str_tag_fmab");
extern char str_tag_prty[] asm("str_tag_prty");
extern char str_tag_magi[] asm("str_tag_magi");
extern char str_tag_sstm[] asm("str_tag_sstm");
u32 YS__PREF__Get(u32, const char*) asm("YS__PREF__Get");
u32 offset_table_get_or_default(u32, u32, u32) asm("offset_table_get_or_default");
// Reads the preference table and the player and form parameter blocks from it.
void YS__PREF__Init(u32 a) asm("YS__PREF__Init");
void YS__PREF__Init(u32 a) {
    ys_pref_table = a;
    ys_pref_plyr = YS__PREF__Get(2, str_tag_plyr);
    ys_pref_fmab = YS__PREF__Get(2, str_tag_fmab);
    ys_pref_prty = YS__PREF__Get(2, str_tag_prty);
    ys_pref_magi = YS__PREF__Get(2, str_tag_magi);
    ys_pref_player = offset_table_get_or_default(YS__PREF__Get(2, str_tag_sstm), 0, 0);
}
}  // namespace n001ce1a0

// ---- 0x1ce248
namespace n001ce248 {
struct W2365_Res { u32 f0; u32 f4; u32 data; };
extern u32 ys_pref_table asm("ys_pref_table");
W2365_Res* bar_find_named(u32, s32, s32, s32) asm("bar_find_named");
static inline __attribute__((always_inline)) W2365_Res* W2365_Find(u32 h, s32 kind, s32 tag)
{
    return bar_find_named(h, kind, tag, 0);
}
u32 YS__PREF__Get(s32 kind, const s8* p) asm("YS__PREF__Get");
u32 YS__PREF__Get(s32 kind, const s8* p) {
    return W2365_Find(ys_pref_table, kind, p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24))->data;
}
}  // namespace n001ce248

// ---- 0x1ce2a0
namespace n001ce2a0 {
// Returns the address of entry n in an offset table, or of the fallback entry if n is out of range or empty; 0
// if empty.
u32 offset_table_get_or_default(u32 a0, u32 a1, u32 a2, u32) asm("_Z27offset_table_get_or_defaultjjjj");
u32 offset_table_get_or_default(u32 a0, u32 a1, u32 a2, u32) {
    s32* t = (s32*)a0;
    if (!((s32)a1 < t[0] && t[a1 + 1] != 0)) a1 = a2;
    s32 off = t[a1 + 1];
    if (off == 0) return 0;
    return a0 + off;
}
}  // namespace n001ce2a0

// ---- 0x1ce2d8
namespace n001ce2d8 {
extern u8 ys_pref_plyr asm("ys_pref_plyr");
u32 offset_table_get_or_default(u32, u32, u32, u32) asm("_Z27offset_table_get_or_defaultjjjj");
u32 YS__PREF__Player(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z16YS__PREF__Playerjjjj");
u32 YS__PREF__Player(u32 a0, u32 a1, u32 a2, u32 a3) {
    return offset_table_get_or_default(((u32)(*(u32*)&ys_pref_plyr)), a0, 0x00000001u, a3);
}
}  // namespace n001ce2d8

// ---- 0x1ce300
namespace n001ce300 {
extern u8 ys_pref_fmab asm("ys_pref_fmab");
u32 offset_table_get_or_default(u32, u32, u32, u32) asm("_Z27offset_table_get_or_defaultjjjj");
u32 to_1ce2a0_index_minus1(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22to_1ce2a0_index_minus1jjjj");
u32 to_1ce2a0_index_minus1(u32 a0, u32 a1, u32 a2, u32 a3) {                           
    return offset_table_get_or_default(((u32)(*(u32*)&ys_pref_fmab)), ((u32)(a0) - 1u), 0x00000000u, a3);
}
}  // namespace n001ce300

// ---- 0x1ce328
namespace n001ce328 {
extern u8 ys_pref_prty asm("ys_pref_prty");
u32 offset_table_get_or_default(u32, u32, u32, u32) asm("_Z27offset_table_get_or_defaultjjjj");
u32 YS__PREF__Party(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z15YS__PREF__Partyjjjj");
u32 YS__PREF__Party(u32 a0, u32 a1, u32 a2, u32 a3) {
    return offset_table_get_or_default(((u32)(*(u32*)&ys_pref_prty)), a0, 0x00000001u, a3);
}
}  // namespace n001ce328

// ---- 0x1ce350
namespace n001ce350 {
extern u8 ys_pref_magi asm("ys_pref_magi");
u32 offset_table_get_or_default(u32, u32, u32, u32) asm("_Z27offset_table_get_or_defaultjjjj");
u32 YS__PREF__Magic(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z15YS__PREF__Magicjjjj");
u32 YS__PREF__Magic(u32 a0, u32 a1, u32 a2, u32 a3) {
    return offset_table_get_or_default(((u32)(*(u32*)&ys_pref_magi)), a0, 0x00000000u, a3);
}
}  // namespace n001ce350

// ---- 0x1ce378
namespace n001ce378 {
void YS__STDOBJ__STDOBJ_base(u8*, u32, u32) asm("YS__STDOBJ__STDOBJ_base");
extern u8 ys_crowd_event_vtable[] asm("ys_crowd_event_vtable");
extern u8 D_01d5b9e0[] asm("D_01d5b9e0");
void YS__CROWDOBJ__inc_child(u32) asm("YS__CROWDOBJ__inc_child");
// Crowd event constructor: builds the standard object, links it to its crowd and counts
// it as a child.
void YS__CROWD_EVENT__CROWD_EVENT_base(u8* p, u32 a, u32 b) asm("YS__CROWD_EVENT__CROWD_EVENT_base");
void YS__CROWD_EVENT__CROWD_EVENT_base(u8* p, u32 a, u32 b) {
    YS__STDOBJ__STDOBJ_base(p, b, 4);
    *(u32*)&((YsCrowdEvent*)p)->crowd = a;
    *(void**)p = ys_crowd_event_vtable;
    YS__CROWDOBJ__inc_child(a);
    YS_PARTY(p)->flags_588 |= 0x800000;
    ((YsCrowdEvent*)p)->effect_param = D_01d5b9e0;
}
}  // namespace n001ce378

// ---- 0x1ce3e8
namespace n001ce3e8 {
void YS__STDOBJ__STDOBJ_base(void*, u32, u32) asm("YS__STDOBJ__STDOBJ_base");
void YS__CROWDOBJ__inc_child(void*) asm("YS__CROWDOBJ__inc_child");
extern u8 ys_crowd_event_vtable[] asm("ys_crowd_event_vtable");
extern u8 D_01d5b9e0[] asm("D_01d5b9e0");
// Crowd event constructor: builds the standard object, links it to its crowd and counts
// it as a child.
void YS__CROWD_EVENT__CROWD_EVENT(u8* p, void* a, u32 b) asm("YS__CROWD_EVENT__CROWD_EVENT");
void YS__CROWD_EVENT__CROWD_EVENT(u8* p, void* a, u32 b) {
    YS__STDOBJ__STDOBJ_base(p, b, 4);
    ((YsCrowdEvent*)p)->crowd = (u8*)a;
    *(void**)p = ys_crowd_event_vtable;
    YS__CROWDOBJ__inc_child(a);
    YS_PARTY(p)->flags_588 |= 0x800000;
    ((YsCrowdEvent*)p)->effect_param = D_01d5b9e0;
}
}  // namespace n001ce3e8

// ---- 0x1ce458
namespace n001ce458 {
void YS__CROWDOBJ__dec_child(void*) asm("YS__CROWDOBJ__dec_child");
void YS__OBJ___OVR_leave_req(void*) asm("YS__OBJ___OVR_leave_req");
void YS__CROWD_EVENT___OVR_leave_req(u8* p) asm("YS__CROWD_EVENT___OVR_leave_req");
void YS__CROWD_EVENT___OVR_leave_req(u8* p) {
    YS__CROWDOBJ__dec_child(((YsCrowdEvent*)p)->crowd);
    YS__OBJ___OVR_leave_req(p);
}
}  // namespace n001ce458

// ---- 0x1ce488
namespace n001ce488 {
s32 YS__CROWDOBJ__Create(void*, s32, s32) asm("YS__CROWDOBJ__Create");
void* func_001050d8(u32) asm("func_001050d8");
void YS__CROWD_EVENT__CROWD_EVENT(void*, s32, void*, void*, f32) asm("YS__CROWD_EVENT__CROWD_EVENT");
// Creates a crowd event object with a crowd.
void* YS__CROWD_EVENT__Create(void* a0, void* a1, f32 f) asm("YS__CROWD_EVENT__Create");
void* YS__CROWD_EVENT__Create(void* a0, void* a1, f32 f) {
    s32 h = YS__CROWDOBJ__Create(a0, 0, 1000);
    void* o = func_001050d8(2560);
    YS__CROWD_EVENT__CROWD_EVENT(o, h, a0, a1, f);
    return o;
}
}  // namespace n001ce488

// ---- 0x1ce508
namespace n001ce508 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct Vec4 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct VB18 {
    f32 x, y, z, w;
    VB18& operator=(const VB18& s) { if (this != &s) QCOPY(this, &s); return *this; }
    VB18 operator-(const Vec4& b) const
    {
        VB18 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                     : : "r"(this), "r"(&b), "r"(&r) : "memory");
        return r;
    }
} __attribute__((aligned(16)));
struct It18 { u8 d[80]; };
struct Pt18 { u8 pad[64]; VB18 rel; u32 pad2; void* fn; u8* owner; };
Vec4* YS__OBJ__get_pos(u8*) asm("YS__OBJ__get_pos");
void copy_2quads_and_ratio(It18*, Vec4*, u32, u32) asm("copy_2quads_and_ratio");
s32 YS__MASSOBJ__APPEAR_ITER__exec(It18*, VB18*, s32) asm("YS__MASSOBJ__APPEAR_ITER__exec");
Pt18* YS__SIZEBLOCK__alloc(u8*, s32, void*) asm("YS__SIZEBLOCK__alloc");
void YS__CROWDEFFECT__CROWDEFFECT(Pt18*, u8*, VB18*, u32) asm("YS__CROWDEFFECT__CROWDEFFECT");
void func_001ce618() asm("func_001ce618");
// Crowd event appear callback: for each spawn point from the appear iterator, allocates
// a crowd effect object there with a life of 1.
void YS__CROWD_EVENT___OVR_appear(u8* p, u32 a1, u32 a2) asm("YS__CROWD_EVENT___OVR_appear");
void YS__CROWD_EVENT___OVR_appear(u8* p, u32 a1, u32 a2) {
    f32 life = 1.0f;
    It18 it;
    VB18 pos;
    copy_2quads_and_ratio(&it, YS__OBJ__get_pos(p), a1, a2);                          
    u8* pool = ((YsCrowdObj*)((YsCrowdEvent*)p)->crowd)->pool;
    while (YS__MASSOBJ__APPEAR_ITER__exec(&it, &pos, 1)) {
        Pt18* o = YS__SIZEBLOCK__alloc(pool + 20, 96, __builtin_return_address(0));                      
        YS__CROWDEFFECT__CROWDEFFECT(o, pool, &pos, (u32)((YsCrowdEvent*)p)->effect_param);
        o->rel = pos - *YS__OBJ__get_pos(p);                          
        o->rel.w = life;
        o->owner = p;
        o->fn = (void*)func_001ce618;
    }
}
#undef QCOPY
}  // namespace n001ce508

// 0x1ce618 (not in the layout): particle callback, position = owner matrix * relative offset.
namespace n001ce618 {
struct M4 { V4 r[4]; } __attribute__((aligned(16)));
static inline void QCOPY(void* d, const void* s) {
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
}
static inline void VAssign(V4* d, V4* s) {
    if (d != s) QCOPY(d, s);
}
static inline void ApplyM(V4* d, M4* m, V4* v) {
    asm volatile(".set noreorder\n\tlqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)\n\t.set reorder" : : "r"(d), "r"(m), "r"(v) : "memory");
}
static inline void ApplyTo(V4* d, M4* m, V4* v) { V4 t; ApplyM(&t, m, v); VAssign(d, &t); }
struct Pt18 { V4 pos; u8 pad[48]; V4 rel; u32 pad2; void* fn; u8* owner; };
void func_001ce618(Pt18* o) asm("func_001ce618");
void func_001ce618(Pt18* o) {
    ApplyTo(&o->pos, (M4*)(o->owner + 64), &o->rel);
}
}  // namespace n001ce618

// ---- 0x1ce668
namespace n001ce668 {
struct T1ce { u32 a; u32 b; u32 c; };
struct F1ce { u32 a; u32 b; f32 c; };
extern T1ce D_01d5b9e0 asm("D_01d5b9e0");
extern F1ce D_01d5b9f0 asm("D_01d5b9f0");
// Static init of the lock-on file: clears two global vector/angle records when called
// for unit init.
void unit_001cd660__static_init_destruct(u32 a, u32 b, u32, u32) asm("_Z35unit_001cd660__static_init_destructjjjj");
void unit_001cd660__static_init_destruct(u32 a, u32 b, u32, u32) {
    if (b == 0xffff && a == 1) {
        D_01d5b9e0.a = 0;
        D_01d5b9e0.b = 0;
        D_01d5b9e0.c = 0;
    }
    if (b == 0xffff && a == 1) {
        D_01d5b9f0.b = 0;
        D_01d5b9f0.c = 335.99997f;
        D_01d5b9f0.a = 0;
    }
}
}  // namespace n001ce668

// ---- 0x1ce6c8
namespace n001ce6c8 {
u32 unit_001cd660__static_init_destruct(u32, u32, u32, u32) asm("_Z35unit_001cd660__static_init_destructjjjj");
u32 unit_001cd660__static_init(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z26unit_001cd660__static_initjjjj");
u32 unit_001cd660__static_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    return unit_001cd660__static_init_destruct(0x00000001u, 0x0000ffffu, a2, a3);
}
}  // namespace n001ce6c8
