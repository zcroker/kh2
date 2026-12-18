/*
 * System overview: damage records (one per hit).
 * What it does in the game: describes a single hit: who hit whom, from which direction, with
 * which attack, whether it is a finisher, counts toward a combo, causes knockback ("blow") or
 * flinch ("hitback"), or kills a boss.
 * Main class: YS::DAMAGE, allocated from a static pool of four.
 * Key functions: Alloc/Free (damage_pool_alloc), set/set_dir, get_blow/get_hitback,
 * GetReactionType, is_finish, is_normal, is_count_combo, is_player_attack, is_killboss.
 * Globals: the four-entry pool, built by the static initialiser at the end of the file.
 * Connections: filled by attacks of YS::OBJ/BTLOBJ objects and read by the damage handlers of
 * YS::PARTY (party.cpp) and enemies; attack parameters come from YS::SHEET.
 */
#include "damage.hpp"

// YS::DAMAGE (0x18c8b8-0x18d050): one hit's damage record (direction, attacker, target, attack
// parameters), allocated from a static pool of four.

#define DMG_QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")

struct DmgVec {
    f32 x, y, z, w;
    DmgVec() {}
    DmgVec& operator=(const DmgVec& o) { if (this != &o) DMG_QCOPY(this, &o); return *this; }
} __attribute__((aligned(16)));

static inline DmgVec operator-(const DmgVec& a, const DmgVec& b) {
    DmgVec r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}

// VU0: xyz length
static inline f32 DmgLength(const DmgVec* v) {
    f32 len;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0" : "=f"(len) : "r"(v) : "$8", "memory");
    return len;
}

// VU0: normalize xyz in place, return the old length
static inline f32 DmgNormalize(DmgVec* v) {
    f32 len;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)\n\t.set reorder"
        : "=f"(len) : "r"(v) : "$8", "memory");
    return len;
}

// The attack source: an object that gives the hit direction.
struct DmgSrc {
    virtual void v0();
    virtual void v1();
    virtual DmgVec get(void);
    virtual DmgVec get(int);
    u32 pad_4;       // 0x04
    u32 owner;       // 0x08 copied to DamageRec.owner
};
// Attack parameters (DamageRec.prm).
struct DmgRange {
    u8 pad[9];
    u8 field_9;      // 0x09 index into DmgSheet.field_1a8
    u8 reaction;     // 0x0a
    u8 pad_b;
    s16 lo;          // 0x0c (also read as one u32 with hi)
    s16 hi;          // 0x0e
};
// Player preferences (ys_pref_player).
struct DmgPrm { u8 pad[36]; f32 blow_x; f32 blow_y; f32 f2c; f32 f30; f32 f34; f32 f38; f32 f3c; };

// YS::SHEET fields read by YS::DAMAGE::set.
struct DmgSheet {
    u8 pad_0[0x1a8];
    u8 field_1a8[6];  // 0x1a8 indexed by DmgRange.field_9
    u8 field_1ae;     // 0x1ae
};
// YS::OBJ fields read here.
struct DmgObj {
    u8 pad_0[0x48c];
    u32 sheet;        // 0x48c YS::SHEET
    u8 pad_490[0x588 - 0x490];
    u32 flags;        // 0x588 (flags_588)
};
typedef char check_DmgSrc_owner[(((u32)&((DmgSrc*)0)->owner) == 0x8) ? 1 : -1];
typedef char check_DmgRange_field_9[(((u32)&((DmgRange*)0)->field_9) == 0x9) ? 1 : -1];
typedef char check_DmgRange_lo[(((u32)&((DmgRange*)0)->lo) == 0xc) ? 1 : -1];
typedef char check_DmgPrm_blow_x[(((u32)&((DmgPrm*)0)->blow_x) == 0x24) ? 1 : -1];
typedef char check_DmgPrm_f2c[(((u32)&((DmgPrm*)0)->f2c) == 0x2c) ? 1 : -1];
typedef char check_DmgSheet_field_1ae[(((u32)&((DmgSheet*)0)->field_1ae) == 0x1ae) ? 1 : -1];
typedef char check_DmgObj_sheet[(((u32)&((DmgObj*)0)->sheet) == 0x48c) ? 1 : -1];
typedef char check_DmgObj_flags[(((u32)&((DmgObj*)0)->flags) == 0x588) ? 1 : -1];
extern "C" void func_0031e2b8(void*);  // DAMAGE flags constructor

struct DamageRec {
    DmgVec dir;      // 0
    u32 owner;       // 16
    u32 target;      // 20
    u32 flags;       // 24
    DmgSrc* src;     // 28
    u8* prm;         // 32 (DmgRange at +12, flags byte at +18, reaction at +10)
    u8 f36;
    u8 attr;         // 37
    u8 kind;         // 38
    u8 type;         // 39
    u32 combo;       // 40
    u8 pad44[4];
    DamageRec() { func_0031e2b8(&flags); }
    ~DamageRec() {}
};

struct DamageFree {
    s32 free[4];
    s32 n;
};

struct DamagePool {
    DamageRec e[4];
    DamageFree list;   // 192
    DamagePool() {
        DamagePool* p = this;
        s32 i;
        for (i = 0; i < 4; i++) p->list.free[i] = i;
        p->list.n = 4;
    }
};

static DamagePool D_01c60bf0;

extern "C" {
extern DmgPrm* ys_pref_player;
extern u32 rand_state;  // random seed
DmgVec* YS__OBJ__get_pos(u32);  // obj_get_attach_or_alt
u32 YS__SHEET__calc_damage(u32, DmgSrc*, u8*, u8);

// Takes a free damage record from the damage pool and clears its flags.
DamageRec* damage_pool_alloc(void) {
    DamagePool* p = &D_01c60bf0;
    DamageRec* d = &p->e[p->list.free[--p->list.n]];
    d->flags = 0;
    return d;
}

void YS__DAMAGE__set(DamageRec* d, DmgSrc* src, u8* prm, u32 target, u32 attr);

// Takes a damage record from the pool and fills it in.
DamageRec* YS__DAMAGE__Alloc(DmgSrc* src, u8* prm, u32 target, u32 attr) {
    DamageRec* d = damage_pool_alloc();
    YS__DAMAGE__set(d, src, prm, target, attr);
    return d;
}

void YS__DAMAGE__set_dir(DamageRec* o);

// Fills damage record `d` for an attack from `src` with parameters `prm` against
// `target`: stores the attack type/attribute, combo info and direction, and
// calculates the damage from the target's status sheet.
void YS__DAMAGE__set(DamageRec* d, DmgSrc* src, u8* prm, u32 target, u32 attr) {
    d->src = src;
    d->prm = prm;
    u32 t = src->owner;
    d->target = target;
    d->owner = t;
    d->attr = attr;
    u8 v = prm[10];
    d->type = v;
    d->kind = v;
    YS__DAMAGE__set_dir(d);
    u32 sheet = ((DmgObj*)d->target)->sheet;
    if (sheet != 0) {
        d->combo = YS__SHEET__calc_damage(sheet, d->src, d->prm, d->attr);
        u32 sheetFlag = ((DmgSheet*)sheet)->field_1ae;
        u32 rangeFlag = ((DmgSheet*)(((DmgRange*)d->prm)->field_9 + sheet))->field_1a8[0];  // field_1a8[field_9]
        if (rangeFlag * sheetFlag == 0) {
            d->kind = 0;
            d->flags |= 4;
        }
    } else {
        d->combo = 0;
    }
}

// Gives a damage record back to the damage pool.
void YS__DAMAGE__Free(DamageRec* d) {
    s32 n = D_01c60bf0.list.n;
    D_01c60bf0.list.n = n + 1;
    D_01c60bf0.list.free[n] = d - D_01c60bf0.e;
}

}

namespace YS {

// Maps a damage kind to its reaction group.
s32 DAMAGE::GetReactionType(s32 a) {
    switch (a) {
    case 1: case 12: return 1;
    default: return a;
    case 4: case 7: case 9: case 11: case 15: case 17: return 4;
    case 3: case 6: case 8: case 10: case 13: case 16: case 18: return 3;
    }
}

}  // namespace YS

extern "C" bool func_0018ca90(s32 a) {
    switch (a) {
    case 6: case 7: case 10: case 11:
        return true;
    }
    return false;
}

namespace YS {

u32 DAMAGE::is_finish() const {
    return func_0018ca90(((const DamageRec*)this)->type);
}

}  // namespace YS

extern "C" u8 YS__DAMAGE__is_killboss(DamageRec* d) {
    return (d->prm[18] >> 5) & 1;
}

namespace YS {

// Damage: returns 1 for normal damage kinds (not special reactions).
s32 DAMAGE::is_normal() const {
    switch (((const DamageRec*)this)->type) {
    case 0: case 1: case 3: case 4: case 6: case 7: case 15: case 16:
        return 1;
    case 2: case 5: case 8: case 9: case 10: case 11: case 12: case 13: case 14:
        return 0;
    }
    return 0;
}

}  // namespace YS

extern "C" {

void YS__DAMAGE__get_blow(DamageRec* d, f32* x, f32* y);

// Knock-back distance of the hit.
f32 YS__DAMAGE__get_hitback(DamageRec* self) {
    DmgVec v;
    DmgVec* pv = &v;
    f32 r = ys_pref_player->f30;
    switch (YS::DAMAGE::GetReactionType(self->type)) {
    case 4:
        YS__DAMAGE__get_blow(self, &pv->y, &pv->z);
        pv->x = 0.0f;
        r = DmgLength(pv) * ys_pref_player->f2c;
        break;
    case 5: {
        f32 len;
        f32 lo, hi;
        *pv = self->src->get() - *YS__OBJ__get_pos(self->target);
        pv->y = 0.0f;
        len = DmgLength(pv);
        lo = (f32)((DmgRange*)self->prm)->lo;
        hi = (f32)((DmgRange*)self->prm)->hi;
        rand_state *= 0x10dcd;
        r = -(len - (lo + (f32)rand_state * 2.3283064365386963e-10f * (hi - lo)));
        break;
    }
    case 3:
        r = ys_pref_player->f34;
    default:
        if (self->prm && ((DmgRange*)self->prm)->lo != 0x7fff) r = (f32)((DmgRange*)self->prm)->lo;
        break;
    }
    if (self->kind == 12 || self->kind == 13) r *= 0.5f;
    return r;
}

// Damage: returns the blow-away distance and height (from the damage data for reaction
// type 4).
void YS__DAMAGE__get_blow(DamageRec* d, f32* x, f32* y) {
    *x = ys_pref_player->blow_x;
    *y = ys_pref_player->blow_y;
    if (YS::DAMAGE::GetReactionType(d->type) != 4) return;
    if (!d->prm) return;
    if (!*(u32*)&((DmgRange*)d->prm)->lo) return;
    *x = (f32)((DmgRange*)d->prm)->lo;
    *y = (f32)((DmgRange*)d->prm)->hi;
}

}

namespace YS {

// Returns 1 if a hit counts toward the combo (not flagged out, and not a kind 5 hit
// without a combo value), else 0.
u32 DAMAGE::is_count_combo() const {
    u32 result = 0u;
    u32 flags = ((const DamageRec*)this)->flags;
    flags = (u32)(flags & 0x4u);
    if (flags != 0u) goto Lret;
    if (((const DamageRec*)this)->kind != (u8)5u) goto Lset;
    if (((const DamageRec*)this)->combo != 0u) goto Lset;
    goto Lret;
Lset:
    result = 1u;
Lret:
    return result;
}

}  // namespace YS

extern "C" void YS__DAMAGE__set_dir(DamageRec* o) {
    if (o->kind == 5) {
        DmgVec* p = YS__OBJ__get_pos(o->target);
        o->dir = *p - o->src->get();
        o->dir.y = 0;
        DmgNormalize(&o->dir);
    } else {
        o->dir = o->src->get(o->target);
    }
}

namespace YS {

// Damage: returns 1 if the attacker is the player.
u32 DAMAGE::is_player_attack() const {
    u32 o = ((const DamageRec*)this)->owner;
    u32 r = 0;
    if (o) {
        u32 f = ((DmgObj*)o)->flags & 0x80;
        r = f != 0;
    }
    return r;
}

}  // namespace YS
