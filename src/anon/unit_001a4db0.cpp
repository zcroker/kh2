/*
 * System overview: the prize manager (YS::PRIZE), which drops and collects HP orbs, MP orbs, munny,
 *   Drive orbs and items.
 * What it does in the game: when an enemy or object is defeated, Appear scatters its prizes using
 *   the prize table; every frame the pickup check tests whether a party member is close enough, with
 *   a wider pull when a prize drain ability (or Aladdin's drain in Agrabah) is active, and get_common
 *   gives the reward (heal HP, add MP, Drive or munny).
 * Main functions: the YS::PRIZE constructors (the first one becomes the single instance), Appear,
 *   CanGet, _OVR_check_get, get_common, CheckGetGauge, ClearAll, Init, aladdin_drain_all.
 * Globals: ys_prize_instance, ys_player, rand_state, ys_status_flags.
 * Connections: YS::PRIZEEFFECT (the flying prize objects, unit_001c6e58/unit_001c7148), YS::PARTY
 *   and YS::STATUS for the rewards.
 * Struct layouts: src/anon/unit_001a4db0_structs.hpp.
 */
#include "../common/types.h"
#include "unit_001a4db0_structs.hpp"

// YS prize/attack-effect manager (0x1a4db0-0x1a5b58, vtable 0x350798): C2/C1 constructors that
// register the single instance (ys_prize_instance), D2/D1/D0, the hit test, the prize drops and the
// static init that sets the 30-degree angle (0x1c6cb18). Each function keeps the declarations of
// the source it was matched in (namespace nADDR); every external symbol is bound by asm label.
// The vtable and the two tables after 0x36d4e8 stay retail data.

void* ys_prize_instance = 0;

// 001a4db0 (from anon/tiny_auto80_fptr4.cpp)
namespace n001a4db0 {
u32 YS__PRIZEOBJ__PRIZEOBJ(u32, u32, u32, u32) asm("YS__PRIZEOBJ__PRIZEOBJ");
extern u8 D_003507a0 asm("D_003507a0");
u32 YS__PRIZE__PRIZE(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__PRIZE__PRIZE");
extern u32 ys_prize_instance asm("ys_prize_instance");
// Prize manager constructor: base prize object setup, prize vtable, and becomes the
// global instance if none exists.
u32 YS__PRIZE__PRIZE(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r13, r14, r15, r16;
    r16 = r4;
    u32 (*fp_call4_001c6e58)(u32, u32, u32, u32) = YS__PRIZEOBJ__PRIZEOBJ;
    r2 = fp_call4_001c6e58(r4, r5, r6, r7);
    r14 = (u32)&D_003507a0;
    *(u32*)((u32)r16 + (s32)(0)) = r14;
    r15 = ys_prize_instance;
    if (r15 == 0u) r15 = r16;
    ys_prize_instance = r15;
    return r2;
}
}  // namespace n001a4db0

// 001a4df0 (from anon/tiny_auto80_fptr4.cpp)
namespace n001a4df0 {
u32 YS__PRIZEOBJ__PRIZEOBJ(u32, u32, u32, u32) asm("YS__PRIZEOBJ__PRIZEOBJ");
extern u8 D_003507a0 asm("D_003507a0");
u32 YS__PRIZE__ctor(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__PRIZE__ctor");
extern u32 ys_prize_instance asm("ys_prize_instance");
// Prize manager constructor: builds the prize object, sets the prize vtable and
// registers it as the single prize instance if none exists.
u32 YS__PRIZE__ctor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r13, r14, r15, r16;
    r16 = r4;
    u32 (*fp_call4_001c6e58)(u32, u32, u32, u32) = YS__PRIZEOBJ__PRIZEOBJ;
    r2 = fp_call4_001c6e58(r4, r5, r6, r7);
    r14 = (u32)&D_003507a0;
    *(u32*)((u32)r16 + (s32)(0)) = r14;
    r15 = ys_prize_instance;
    if (r15 == 0u) r15 = r16;
    ys_prize_instance = r15;
    return r2;
}
}  // namespace n001a4df0

// 001a4e30 (from anon/batch_w57.cpp)
namespace n001a4e30 {
void YS__SINGLETON_SE__dtor(void*) asm("YS__SINGLETON_SE__dtor");
void YS__VOICE_EE__dtor(void*) asm("YS__VOICE_EE__dtor");
void YS__OBJ__dtor_base(void*) asm("_Z18YS__OBJ__dtor_basejjjj");
extern u8 D_003507a0 asm("D_003507a0");
extern u8 ys_stdobj_vtable asm("ys_stdobj_vtable");
extern union DU { void* p; u8 c; } ys_prize_instance asm("ys_prize_instance");
void func_00105110(void*) asm("_ZN4AREA4FreeEPv");
struct Base4 { void* vt; ~Base4() { YS__OBJ__dtor_base(this); } };
struct M2492 { u8 d[32]; ~M2492() { YS__VOICE_EE__dtor(this); } };
struct E12 { u8 d[12]; ~E12() { YS__SINGLETON_SE__dtor(this); } };
struct C4 : Base4 {
    u8 p[2492 - 4]; M2492 m; E12 arr[2];
    ~C4() {
        vt = &D_003507a0;
        if (ys_prize_instance.p == this) ys_prize_instance.p = 0;
        vt = &ys_stdobj_vtable;
    }
    static void operator delete(void* p) { func_00105110(p); }
};
void u_call4_001a4e30(u32 a, u32, u32, u32) asm("_Z16u_call4_001a4e30jjjj");
void u_call4_001a4e30(u32 a, u32, u32, u32) { ((C4*)a)->~C4(); }
void func_001a4ec8(C4* p) asm("func_001a4ec8");
void func_001a4ec8(C4* p) { p->~C4(); }
void func_001a4f60(C4* p) asm("func_001a4f60");
void func_001a4f60(C4* p) {
    p->~C4();
    C4::operator delete(p);
}
}  // namespace n001a4e30

// Two literals that no code loads (an earlier copy of the 0x1a4ff8 defaults).
extern const f32 k_prize_get_range asm("k_prize_get_range") = 120.0f;
extern const f32 D_0036d4ac asm("D_0036d4ac") = 30.0f;

// 001a4ff8 (from anon/batch_w96.cpp)
namespace n001a4ff8 {
struct Q16 { u32 w[4]; } __attribute__((aligned(16)));
Q16* YS__OBJ__get_pos(u8*) asm("YS__OBJ__get_pos");
struct Vq_w96 {
    f32 x, y, z, w;
    Vq_w96& operator=(const Vq_w96& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline Vq_w96 vsubn_w96(const Vq_w96& a, const Vq_w96& b) {
    Vq_w96 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
                 : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline f32 vlen_w96(const Vq_w96& a) {
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0"
                 : "=f"(r) : "r"(&a) : "$8", "memory");
    return r;
}
u8* func_00177860(void) asm("_ZN2YS5PARTY11get_abilityEv");
struct AbilityV { u8 pad_0[0x34]; f32 f_34; };
f32 fabsf(f32) asm("fabsf");
// Returns 1 if party member `o` is close enough to pick up a prize at `p`: within radius
// `r` (default 120, plus ability and stat bonuses) and height `h` (default 30). Always 1
// when the pickup-all flag is set, 0 when locked.
s32 YS__PRIZE__CanGet(u8* o, Vq_w96* p, f32 r, f32 h) asm("YS__PRIZE__CanGet");
s32 YS__PRIZE__CanGet(u8* o, Vq_w96* p, f32 r, f32 h) {
    Vq_w96 d;
    if (YS_PARTY(o)->flags_7f8 & 4) return 0;
    if (((YsPlayerC*)YS_PARTY(o)->ctl)->flags_8 & 0x40000) return 1;
    if (r <= 0.0f) {
        r = 120.0f;
        if (YS_PARTY(o)->flags_588 & 4) r = ((AbilityV*)func_00177860())->f_34 + r;
    }
    if (YS_PARTY(o)->sheet_p) r = r + ((YsSheet*)YS_PARTY(o)->sheet_p)->prize_radius_add;
    if (h <= 0.0f) h = 30.0f;
    d = vsubn_w96(*p, *(Vq_w96*)YS__OBJ__get_pos(o));  // obj_get_attach_or_alt
    if (h < fabsf(d.y)) return 0;
    d.y = 0.0f;
    if (vlen_w96(d) <= r) return 1;
    return 0;
}
}  // namespace n001a4ff8

// 001a5140 (from anon/batch_wcx2.cpp)
namespace n001a5140 {
extern u8* ys_player asm("ys_player");
s32 YS__OBJ__is_exist(u8*) asm("_Z17YS__OBJ__is_existjjjj");
u8* func_00176b20(s32) asm("_ZN2YS5PARTY3GetEi");
s32 YS__OBJ__is_exist(u8*) asm("_Z17YS__OBJ__is_existjjjj");
s32 YS__OBJ__is_exist(u8*) asm("_Z17YS__OBJ__is_existjjjj");
s32 YS__OBJ__is_exist(u8*) asm("_Z17YS__OBJ__is_existjjjj");
typedef YsPrizeEffect Act40;
extern u8* ys_player asm("ys_player");
s32 YS__STATUS__IsPeterpanPrizeDrain(void) asm("YS__STATUS__IsPeterpanPrizeDrain");
s32 YS__STATUS__IsPrizeDrain(void) asm("YS__STATUS__IsPrizeDrain");
void prize_get_with_effect(u8*, u8*, Act40*) asm("prize_get_with_effect");
u8* func_00176b20(s32) asm("_ZN2YS5PARTY3GetEi");
s32 YS__OBJ__is_exist(u8*) asm("_Z17YS__OBJ__is_existjjjj");
s32 YS__PRIZEEFFECT__can_get(Act40*, u8*, f32, f32) asm("YS__PRIZEEFFECT__can_get");
static inline bool Is40(u8* e) { return ((YsPlayerObj*)e)->kind == 6; }
struct Vec4x { f32 a,b,c,d; } __attribute__((aligned(16)));
struct NoTail40 { Vec4x v; ~NoTail40() {} };
// Prize (orb, munny, drive) pickup check: with prize drain (or Peter Pan drain at level
// 3+) the player collects it at once; otherwise tries each of the three party members
// that can collect it and gives it to the first match with the pickup effect.
void YS__PRIZE___OVR_check_get(u8* o, Act40* a) asm("YS__PRIZE___OVR_check_get");
void YS__PRIZE___OVR_check_get(u8* o, Act40* a)
{
    NoTail40 nt;
    if (YS__STATUS__IsPeterpanPrizeDrain()) a->flags |= 8;
    if (YS__STATUS__IsPrizeDrain()) {
        prize_get_with_effect(o, ys_player, a);
        return;
    }
    if ((a->flags & 8) && a->lv >= 3) prize_get_with_effect(o, ys_player, a);
    for (s32 i = 0; i < 3; i++) {
        u8* e = func_00176b20(i);
        if (!YS__OBJ__is_exist(e)) continue;
        if (YS_PARTY(e)->flags_7f8 & 4) continue;
        if (YS_PARTY(e)->flags_588 & 0x80) {
            if (Is40(e) && a->kind < 2) continue;
        } else {
            if ((u32)(a->kind - 7) < 2) continue;
        }
        if (YS__PRIZEEFFECT__can_get(a, e, 0.0f, 0.0f)) {  // copy_quad_if_flag
            prize_get_with_effect(o, e, a);
            return;
        }
    }
}
}  // namespace n001a5140

// 001a52a8 (from anon/batch_w79.cpp)
namespace n001a52a8 {
struct E1a5 { f32 f; u8 b4, b5, b6, b7; };
typedef s32 (*VF4)(void*, u8, s32, s32);
extern struct E1a5 D_0036d578[] asm("D_0036d578");
void YS__PARTY__prize_recov(void*, f32) asm("YS__PARTY__prize_recov");
void YS__BTLOBJ__add_mp(void*, u8, s32) asm("_Z18YS__BTLOBJ__add_mpjjjj");
void YS__PLAYER__add_drive(void*, f32) asm("YS__PLAYER__add_drive");
void func_001d6110(u8, void*) asm("_ZN2YS10FORM_LEVEL11CheckMasterEiPNS_6PLAYERE");
void dk__INFORMATION__openGetMunny(u8) asm("dk__INFORMATION__openGetMunny");
void func_00242500(u8) asm("_ZN2Tz5Munny3AddEj");
// Gives a picked up prize: heals HP, gives MP, Drive or munny and other effects from the
// prize table entry.
void YS__PRIZE__get_common(void* a0, void** o, u8* c) asm("YS__PRIZE__get_common");
void YS__PRIZE__get_common(void* a0, void** o, u8* c) {
    struct E1a5* e = &D_0036d578[c[20]];
    if (e->f > 0.0f) YS__PARTY__prize_recov(o, e->f);
    if (e->b4) (*(VF4*)((u8*)*o + 120))(o, e->b4, 0, 0);
    if (e->b5) YS__BTLOBJ__add_mp(o, e->b5, 0);
    if (e->b6) {
        YS__PLAYER__add_drive(o, e->b6);
        func_001d6110(e->b6, o);
    }
    if (e->b7) {
        dk__INFORMATION__openGetMunny(e->b7);
        func_00242500(e->b7);
    }
}
}  // namespace n001a52a8

// 001a5380 (from anon/batch_w54.cpp)
namespace n001a5380 {
extern void (*menu_pause_exit_callback)(void);
void YS__PRIZEEFFECT__get(void*, void*, s32) asm("YS__PRIZEEFFECT__get");
void YS__PRIZE__get_common(void*, void*, void*) asm("YS__PRIZE__get_common");
void prize_get_with_effect(void* a0, void* a1, void* a2) asm("prize_get_with_effect");
void prize_get_with_effect(void* a0, void* a1, void* a2) {
    YS__PRIZEEFFECT__get(a2, a1, 0);
    YS__PRIZE__get_common(a0, a1, a2);
}
}  // namespace n001a5380

// 001a53d0 (from anon/batch_w55.cpp)
namespace n001a53d0 {
void YS__PRIZEEFFECT__get(u32, u32, s32) asm("YS__PRIZEEFFECT__get");
void YS__PRIZE__get_common(u32, u32, u32) asm("YS__PRIZE__get_common");
void YS__PRIZE__AladdinDrain(u32 a, u32 b, u32 c) asm("YS__PRIZE__AladdinDrain");
void YS__PRIZE__AladdinDrain(u32 a, u32 b, u32 c) {
    YS__PRIZEEFFECT__get(c, b, 1);
    YS__PRIZE__get_common(a, b, c);
}
}  // namespace n001a53d0

// 001a5420 (from anon/batch_w3678.cpp)
namespace n001a5420 {
extern u32 rand_state asm("rand_state");
u8* YS__PRIZEOBJ__appear(u32, u32, u32, void*) asm("YS__PRIZEOBJ__appear");
void YS__PRIZEEFFECT__PhaseMove_thunk(void) asm("YS__PRIZEEFFECT__PhaseMove_thunk");
struct V4 { f32 x, y, z, w; };
static inline f32 frnd() { rand_state = rand_state * 0x10dcd; return (f32)rand_state * 2.3283064e-10f; }
static inline f32 add8(f32 lo, f32 r) { return lo + r; }
// Makes a prize appear with a random scatter velocity (upward and spread out sideways).
u8* prize_appear_scattered(u32 a, u32 b, u32 c) asm("prize_appear_scattered");
u8* prize_appear_scattered(u32 a, u32 b, u32 c) {
    u8* v = YS__PRIZEOBJ__appear(a, b, c, (void*)YS__PRIZEEFFECT__PhaseMove_thunk);
    if (v != 0) {
        V4* p = (V4*)(v + 0x30);
        f32 x = add8(-20.0f, frnd() * 40.0f);
        f32 y = add8(-40.0f, frnd() * 20.0f);
        f32 z = add8(-20.0f, frnd() * 40.0f);
        p->y = y; p->x = x; *(s32*)&p->w = 0; p->z = z;
    }
    return v;
}
}  // namespace n001a5420

// 001a55a8 (from anon/batch_w1687.cpp)
namespace n001a55a8 {
struct W1687Party { u8 pad[0x48c]; s32 active; };
struct W1687Ability { u8 pad[0x68]; f32 luck; u8 pad2[4]; f32 prizeRate; };
struct W1687PrizeDrop { u16 item; u16 rate; };
struct W1687PrizeTable { u8 pad[0xc]; W1687PrizeDrop drop[3]; };
W1687Party* party_Get(s32) asm("_ZN2YS5PARTY3GetEi");
W1687Ability* party_get_ability(W1687Party*) asm("_ZN2YS5PARTY11get_abilityEv");
s32 YS__OBJ__is_exist(W1687Party*) asm("_Z17YS__OBJ__is_existjjjj");
W1687PrizeTable* prizetable_Get(s32) asm("_ZN2YS10PRIZETABLE3GetEi");
s32 status_GetPrizeRatio(W1687PrizeTable*, s32, f32) asm("_ZN2YS6STATUS13GetPrizeRatioEv");
f32 func_00191b70(void) asm("_ZNK2YS10PRIZETABLE7get_numEif");
s32 YS__MICKEY__IsExist(void) asm("YS__MICKEY__IsExist");
s32 get_byte_global_table(s32) asm("get_byte_global_table");
void prize_appear_scattered_n(u32, s32, s32) asm("prize_appear_scattered_n");
void YS__PRIZEBOX__Appear(u32, u32) asm("YS__PRIZEBOX__Appear");
void YS__PRIZE_MU__AppearTable(u32, W1687PrizeTable*) asm("YS__PRIZE_MU__AppearTable");
void prize_drop_by_counts(u32, W1687PrizeTable*) asm("prize_drop_by_counts");
void YS__PRIZE_COLOSSEUM__AppearTable(u32, W1687PrizeTable*) asm("YS__PRIZE_COLOSSEUM__AppearTable");
extern s32 ys_prize_instance asm("ys_prize_instance");
extern u32 ys_status_flags asm("ys_status_flags");
extern u32 rand_state asm("rand_state");
static inline f32 party_prize_rate() {
    f32 r = 1.0f;
    for (s32 i = 0; i < 3; i++) {
        W1687Party* p = party_Get(i);
        if (YS__OBJ__is_exist(p) && p->active)
            r *= party_get_ability(p)->prizeRate;
    }
    return r;
}
static inline f32 party_luck() {
    f32 r = 1.0f;
    for (s32 i = 0; i < 3; i++) {
        W1687Party* p = party_Get(i);
        if (YS__OBJ__is_exist(p) && p->active)
            r += party_get_ability(p)->luck;
    }
    return r;
}
static inline f32 frand(f32 max) {
    rand_state = rand_state * 0x10dcd;
    return (f32)rand_state * 2.3283064e-10f * max;
}
static inline void drop_items(u32 obj, W1687PrizeTable* t, f32 luck) {
    for (s32 i = 0; i < 3; i++) {
        f32 th = t->drop[i].rate * luck;
        if (frand(100.0f) < th)
            YS__PRIZEBOX__Appear(t->drop[i].item, obj);
    }
}
struct W1687NoTail { ~W1687NoTail() {} } __attribute__((aligned(16)));
// Makes the prizes (HP and MP orbs, munny, drive orbs, items) drop from a defeated
// object, using the prize table entry `id`, the party's luck and prize ratios.
void YS__PRIZE__Appear(u32 obj, s32 id) asm("YS__PRIZE__Appear");
void YS__PRIZE__Appear(u32 obj, s32 id)
{
    W1687NoTail nt;
    W1687PrizeTable* t;
    f32 k = func_00191b70();
    s32 flag = YS__MICKEY__IsExist();
    if (ys_prize_instance) {
        t = prizetable_Get(id);
        if (!(ys_status_flags & 0x200) || flag) {
            f32 r = party_prize_rate();
            for (s32 i = 0; i < 9; i++) {
                s32 kind = i;
                if (flag) kind = get_byte_global_table(i);
                s32 n = status_GetPrizeRatio(t, i, k);
                if ((u32)(kind - 2) < 3) {
                    s32 m = n - (s32)(n * r);
                    n -= m;
                    prize_appear_scattered_n(obj, get_byte_global_table(kind), m);
                }
                prize_appear_scattered_n(obj, kind, n);
            }
            if (!(ys_status_flags & 0x400) && !flag) {
                f32 luck = party_luck();
                drop_items(obj, t, luck);
            }
        }
        if (!flag) {
            YS__PRIZE_MU__AppearTable(obj, t);
            prize_drop_by_counts(obj, t);
            YS__PRIZE_COLOSSEUM__AppearTable(obj, t);
        }
    }
}
}  // namespace n001a55a8

// 001a5880 (from anon/batch_w36.cpp)
namespace n001a5880 {
extern u32 ys_prize_instance asm("ys_prize_instance");
extern u8 D_0036d4e8[] asm("D_0036d4e8");
void prize_appear_scattered(u32, u8*, u32) asm("prize_appear_scattered");
void prize_appear_scattered_n(u32 a, s32 k, s32 n) asm("prize_appear_scattered_n");
void prize_appear_scattered_n(u32 a, s32 k, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) prize_appear_scattered(ys_prize_instance, D_0036d4e8 + k * 16, a);
}
}  // namespace n001a5880

// 001a58f8 (from anon/tiny_auto80_queue.cpp)
namespace n001a58f8 {
extern u32 YS__MASSEFFECT__MANAGER__clear(...) asm("YS__MASSEFFECT__MANAGER__clear");
extern u32 YS__PRIZE_MU__ClearAll(...) asm("YS__PRIZE_MU__ClearAll");
u32 YS__PRIZE__ClearAll(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("YS__PRIZE__ClearAll");
extern u32 ys_prize_instance asm("ys_prize_instance");
// Clears every prize in the level, including the MU prizes.
u32 YS__PRIZE__ClearAll(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = ys_prize_instance;
    if (r15 != 0u) {
        r4 = ((u32*)(u32)r15)[637];
        r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__MASSEFFECT__MANAGER__clear)(r4, r5, r6, r7, r8, r9, r10, r11);
    }
    return ((u32(*)())YS__PRIZE_MU__ClearAll)();
}
}  // namespace n001a58f8

// 001a5928 (from anon/batch_w1578_g.cpp)
namespace n001a5928 {
void* W1578_AREA_Alloc(u32) asm("_ZN4AREA5AllocEj");
void YS__PRIZEEFFECT__Init(void) asm("YS__PRIZEEFFECT__Init");
void* W1578_JmInfo_GetCharaData(u32) asm("_ZN2Tz6JmInfo12GetCharaDataEj");
void YS__PRIZE__ctor(void*, void*, s32, s32) asm("YS__PRIZE__ctor");
// Sets up prizes: prize effects and the prize manager.
void YS__PRIZE__Init(void) asm("YS__PRIZE__Init");
void YS__PRIZE__Init(void) {
    YS__PRIZEEFFECT__Init();
    void* p = W1578_AREA_Alloc(0xa00);
    YS__PRIZE__ctor(p, W1578_JmInfo_GetCharaData(0x5c3), 0x100, 0x60);
}
}  // namespace n001a5928

// 001a5970 (from anon/tiny_wrappers_more.cpp)
namespace n001a5970 {
u32 YS__OBJENTRY__ReadRequest(u32, u32, u32, u32) asm("_Z25YS__OBJENTRY__ReadRequestjjjj");
u32 YS__PRIZE__Read(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__PRIZE__Read");
u32 YS__PRIZE__Read(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS__OBJENTRY__ReadRequest(0x000005c3u, 0x000003fcu, 0x0000001eu, a3);
}
}  // namespace n001a5970

// 001a5990 (from anon/auto80_199_queue.cpp)
namespace n001a5990 {
extern u32 ys_player asm("ys_player");
u32 YS__OBJ__is_exist(...) asm("YS__OBJ__is_exist");
u32 YS__PRIZEEFFECT__can_get(...) asm("YS__PRIZEEFFECT__can_get");
u32 YS__PRIZEEFFECT__get(...) asm("YS__PRIZEEFFECT__get");
void YS__MISSION__AddGauge(u32 a0, f32 a1) asm("YS__MISSION__AddGauge");
// Gives a prize (gauge orb) to Sora if he exists, the prize is active and he can pick it
// up, then adds the amount to mission gauge `a1`.
void YS__PRIZE__CheckGetGauge(u32 prizeEffect, u32 a1, f32 a2) asm("YS__PRIZE__CheckGetGauge");
void YS__PRIZE__CheckGetGauge(u32 prizeEffect, u32 a1, f32 a2) {
    u32 s0 = ys_player;
    if (YS__OBJ__is_exist(s0) == 0) {
        return;
    }
    if ((((YsPrizeEffect*)prizeEffect)->flags & 1) == 0) {
        return;
    }
    if (((u32(*)(u32, u32, f32, f32))YS__PRIZEEFFECT__can_get)(prizeEffect, s0, 0.0f, 0.0f) == 0) {
        return;
    }
    YS__PRIZEEFFECT__get(prizeEffect, s0, 0);
    YS__MISSION__AddGauge(a1, a2);
}
}  // namespace n001a5990

// 001a5a48 (from anon/batch_w50.cpp)
namespace n001a5a48 {
void YS__PRIZE__aladdin_drain_all(void) asm("_Z28YS__PRIZE__aladdin_drain_allv");
struct Ent { u8 pad[40]; u32 on : 1; };
Ent* func_001c16f0(void*, Ent*) asm("_ZN2YS10MASSEFFECT7MANAGER4eachEPS0_");
void YS__PRIZE__AladdinDrain(void*, u32, Ent*) asm("YS__PRIZE__AladdinDrain");
extern u8* ys_prize_instance asm("ys_prize_instance");
extern u32 ys_player asm("ys_player");
// Prize: makes Aladdin drain (pull in) every active prize toward the player.
void YS__PRIZE__aladdin_drain_all(void) asm("_Z28YS__PRIZE__aladdin_drain_allv");
void YS__PRIZE__aladdin_drain_all(void) {
    Ent* p = 0;
    Ent* q;
    while ((q = func_001c16f0(((YsPrizeMgr*)ys_prize_instance)->mass, p)) != 0) {
        p = q;
        if (!q->on) continue;
        u32 k = ys_player;
        YS__PRIZE__AladdinDrain(ys_prize_instance, k, q);
    }
}
}  // namespace n001a5a48

// 001a5ac8 (from anon/tiny_auto80_queue.cpp)
namespace n001a5ac8 {
extern u32 ys_prize_instance asm("ys_prize_instance");
// Returns how many prizes are on the field, or 0 if there is no prize manager.
u32 func_001a5ac8(void) asm("_ZN2YS5PRIZE12GetAppearNumEv");
u32 func_001a5ac8(void) {
    u32 p = ys_prize_instance;
    if (p != 0u) {
        return ((YsPrizeMgr*)p)->mass->appear_num;
    }
    return 0;
}
}  // namespace n001a5ac8

// Item kind of each prize kind, read by 0x1a5af0.
extern const u8 D_0036d4d8_tbl[9] asm("D_0036d4d8") = { 7, 8, 8, 8, 7, 7, 8, 7, 8 };

// 001a5af0 (from anon/tiny_more2.cpp)
namespace n001a5af0 {
extern u32 D_0036d4d8 asm("D_0036d4d8");
u32 get_byte_global_table(u32 a0,u32 a1,u32 a2,u32 a3) asm("get_byte_global_table");
u32 get_byte_global_table(u32 a0,u32 a1,u32 a2,u32 a3) { (void)a1; (void)a2; (void)a3; return *(u8*)((u32)&D_0036d4d8 + (u32)a0 + (0)); }
}  // namespace n001a5af0

// 001a5b08 (from anon/batch_wlit.cpp)
namespace n001a5b08 {
extern f32 D_01c6cb18 asm("D_01c6cb18");
void YS__PRIZE__static_init_destruct(u32 a, u32 b, u32, u32) asm("_Z31YS__PRIZE__static_init_destructjjjj");
void YS__PRIZE__static_init_destruct(u32 a, u32 b, u32, u32) { if (b == 0xffff && a == 1) D_01c6cb18 = 0.52359873f; }
}  // namespace n001a5b08

// 001a5b38 (from anon/tiny_wrappers_more.cpp)
namespace n001a5b38 {
u32 YS__PRIZE__static_init_destruct(u32, u32, u32, u32) asm("_Z31YS__PRIZE__static_init_destructjjjj");
u32 YS__PRIZE__static_init(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__PRIZE__static_init");
u32 YS__PRIZE__static_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS__PRIZE__static_init_destruct(0x00000001u, 0x0000ffffu, a2, a3);
}
}  // namespace n001a5b38

