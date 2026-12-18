/*
 * System overview: kn::Friend, the ally-side helpers in libkn.
 * What it does in the game: helper layer for party members: picks attack targets, checks if an
 * enemy is still a valid target, makes an ally strike a target, finds the other party member,
 * reacts to calls from event scripts and can stop allies from following enemies.
 * Main class: kn::Friend (Init, resetGlobals, setTarget/setAttackTarget, strike/strikeTarget,
 * is_active_enemy_obj/is_active_enemy_target, getOtherPartyMember, getPartyChara,
 * callFromScript/setCallFromScript, disableFollowEnemy, pre_friend_proc, effect_observer_proc).
 * Globals: the friend work at 0x341720-0x3417d0 and a small object list.
 * Connections: YS::ATTACK (strike), YS::TARGET, YS::DAMAGE, YS::HITMARK, YS::MOTION, YS::OBJ;
 * the personalities per ally are in unit_00114a90.cpp, the game-side ally logic in
 * yasui/libys/friend.cpp.
 */
// Linked unit 0x001117d8-0x001135b0 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "../tozawa/cmenu_top.hpp"
#include <stdarg.h>
#include "../naka/libkn/friend.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../../src/common/types.h"
extern "C" float fabsf(float);
#include "tiny_auto80_solver_structs.hpp"
#include "unit_001117d8_structs.hpp"

// 001117d8 (was gap, never written)
namespace n001117d8 {
s32 YS__PARTY___OVR_is_wish_dir(u8*) asm("YS__PARTY___OVR_is_wish_dir");
// Returns the party member's wish direction check unless it is turned off.
s32 func_001117d8(u8* p) asm("func_001117d8");
s32 func_001117d8(u8* p) {
    struct NoTail { ~NoTail() {} } nt;
    if (((FdObj*)p)->flags & 0x400) return 0;
    return YS__PARTY___OVR_is_wish_dir(p);
}
}

// 00111808 (was src/anon/batch_w51.cpp)
namespace n00111808 {
f32 kn__FriendPersonality__getMoveRangeLow(u32, u32, u32, u32) asm("kn__FriendPersonality__getMoveRangeLow");
// entry8_float_by_flags
s32 func_001917c0(void) asm("func_001917c0");
typedef s32 (*VFnI)(void*);
/*TARGET 00111808*/
// Scaled value: base minus half of a field, clamped to >= 1, doubled for state 3 in battle mode.
f32 obj_update_sprite_floats(u8* p) asm("obj_update_sprite_floats");
// Scaled value: base minus half of a field, clamped to >= 1, doubled for state 3 in battle mode.
f32 obj_update_sprite_floats(u8* p) {  // obj_update_sprite_floats
    f32 r = kn__FriendPersonality__getMoveRangeLow((u32)((FdObj*)p)->personality, 1, 0, 1) - ((FdObj*)p)->field_5b8 * 0.5f;
    if (r <= 1.0f) r = 1.0f;
    if (func_001917c0()) {
        if ((*(VFnI*)(((FdObj*)p)->vtbl + 152))(p) == 3) r += r;
    }
    return r;
}
}  // namespace n00111808

// 001118a8 (was src/anon/batch_w2462_nsa.cpp)
namespace n001118a8 {
inline void* operator new(unsigned int, void* p) { return p; }
// VU0 macro-mode vector/matrix helpers (hand-written asm in the original math library)
struct V1118a8 {
    f32 x, y, z, w;
    V1118a8() {}
    void set(f32 ax, f32 ay, f32 az, f32 aw) { x = ax; y = ay; z = az; w = aw; }
    V1118a8(f32 ax, f32 ay, f32 az, f32 aw) { x = ax; y = ay; z = az; w = aw; }
    V1118a8& operator=(const V1118a8& o)
    {
        if (this != &o) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    V1118a8 operator-(const V1118a8& b) const
    {
        V1118a8 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
    V1118a8 operator*(f32 k) const
    {
        V1118a8 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "f"(k) : "$8", "memory");
        return r;
    }
    f32 dot(const V1118a8& o) const
    {
        f32 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvmul.xyz $vf1, $vf1, $vf2\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0\n\t.set reorder" : "=f"(r) : "r"(this), "r"(&o) : "$8");
        return r;
    }
} __attribute__((aligned(16)));
static inline V1118a8 operator*(f32 k, const V1118a8& v) { return v * k; }
struct M1118a8 {
    V1118a8 r[4];
    M1118a8() {}
    M1118a8& operator=(const M1118a8& o)
    {
        if (this != &o)
            asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                         "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)\n\t.set reorder"
                         : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
        return *this;
    }
    // out = this * (v.xyz, 1), w = 1
    void xfpt(V1118a8* out, const V1118a8& v) const
    {
        asm volatile(".set noreorder\n\t"
                     "lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\t"
                     "vmulax.xyz ACC, $vf1, $vf5x\n\tvmadday.xyz ACC, $vf2, $vf5y\n\tvmaddaz.xyz ACC, $vf3, $vf5z\n\tvmaddw.xyz $vf5, $vf4, $vf0w\n\t"
                     "vmove.w $vf5, $vf0\n\tsqc2 $vf5, 0(%0)\n\t.set reorder"
                     : : "r"(out), "r"(this), "r"(&v) : "memory");
    }
} __attribute__((aligned(16)));
struct Fr1118a8 {
    u8 pad0[112];
    V1118a8 v112;
    u8 pad1[1712 - 128];
    M1118a8 mtx;
};
extern s8 kn_friend_formation_dirs_guard asm("kn_friend_formation_dirs_guard");
extern V1118a8 kn_friend_formation_dirs[2] asm("kn_friend_formation_dirs");
extern Fr1118a8* kn_friend_party_chara[3] asm("kn_friend_party_chara");
extern V1118a8 D_00341720[3] asm("D_00341720");
extern V1118a8 D_00341750[3] asm("D_00341750");
void atexit(void (*)(void)) asm("atexit");
void func_001135b0(void) asm("func_001135b0");
V1118a8* f1118a8_attach(Fr1118a8*) asm("YS__OBJ__get_pos");
f32 obj_update_sprite_floats(Fr1118a8*) asm("obj_update_sprite_floats");
// Works out the formation positions of the party members around the player from the
// player's facing direction.
/*TARGET 001118a8*/
void kn__Friend__calc_formation(void) asm("kn__Friend__calc_formation");
void kn__Friend__calc_formation(void)
{
    if (!kn_friend_formation_dirs_guard) {
        new (&kn_friend_formation_dirs[0]) V1118a8(0.86f, 0.0f, 0.51f, 1.0f);
        new (&kn_friend_formation_dirs[1]) V1118a8(-0.86f, 0.0f, 0.51f, 1.0f);
        kn_friend_formation_dirs_guard = 1;
        atexit(func_001135b0);
    }
    s32 i;
    for (i = 0; i < 3; i++) D_00341750[i] = D_00341720[i];
    Fr1118a8* leader = kn_friend_party_chara[0];
    D_00341720[0] = *f1118a8_attach(leader);
    V1118a8 p, t, d;
    d = D_00341720[0] - D_00341750[0];
    s32 best[2];
    M1118a8 m;
    m = leader->mtx;
    m.r[3] = leader->v112;
    f32 bestDist[2];
    for (s32 k = 0; k < 2; k++) {
        best[k] = -1;
        bestDist[k] = 0.0f;
        Fr1118a8* f = kn_friend_party_chara[k + 1];
        if (!f) continue;
        for (i = 0; i < 2; i++) {
            t = obj_update_sprite_floats(f) * kn_friend_formation_dirs[i];
            m.xfpt(&p, t);
            d = p - *f1118a8_attach(f);
            f32 dist = d.dot(d);
            if (best[k] < 0 || dist < bestDist[k]) {
                bestDist[k] = dist;
                best[k] = i;
                D_00341720[k + 1] = p;
            }
        }
    }
    if (!kn_friend_party_chara[1] || !kn_friend_party_chara[2]) return;
    if (bestDist[1] < bestDist[0]) {
        if (best[0] != best[1]) return;
        best[0] ^= 1;
        f32 sc = obj_update_sprite_floats(kn_friend_party_chara[1]);
        t = sc * kn_friend_formation_dirs[best[0]];
        m.xfpt(&D_00341720[1], t);
    } else {
        if (best[1] != best[0]) return;
        best[1] ^= 1;
        f32 sc = obj_update_sprite_floats(kn_friend_party_chara[2]);
        t = sc * kn_friend_formation_dirs[best[1]];
        m.xfpt(&D_00341720[2], t);
    }
}
}  // namespace n001118a8

// 00111d18 (was gap, never written) / 00111d60
namespace n00111d18 {
struct Q { u32 v[4]; } __attribute__((aligned(16)));
extern Q D_00341720[] asm("D_00341720");
extern u32 kn_friend_party_chara[] asm("kn_friend_party_chara");
void YS__OBJ__reset_pos(u8*, Q*) asm("YS__OBJ__reset_pos");
// Ally reset: clears its target and puts it back at its start position for its slot.
void func_00111d18(u8* p) asm("func_00111d18");
void func_00111d18(u8* p) {
    ((FdObj*)p)->field_cd8 = 0;
    ((FdObj*)p)->field_cd0 = -1;
    Q t;
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(&t), "r"(&D_00341720[(u32)((FdObj*)p)->party_slot]) : "$8", "memory");
    YS__OBJ__reset_pos(p, &t);
}
// Counts the party members other than Sora.
s32 func_00111d60() asm("func_00111d60");
s32 func_00111d60() {
    s32 n = 0;
    for (s32 i = 0; i < 3; i++) if (i != 0 && kn_friend_party_chara[i]) n++;
    return n;
}
}

// 00111d98 (was src/anon/batch_w8026.c)
namespace n00111d98 {
/* 00111d98: look up a non-zero table entry after the matched one. */
extern void* kn_friend_party_chara[] asm("kn_friend_party_chara");
void* kn__Friend__getOtherPartyMember(void* a, u32 b, u32 c, u32 d) asm("_Z31kn__Friend__getOtherPartyMemberjjjj");
// Returns another party member than `a` (Donald or Goofy slot), or 0 if there is none.
/*TARGET 00111d98*/
void* kn__Friend__getOtherPartyMember(void* a, u32 b, u32 c, u32 d) asm("_Z31kn__Friend__getOtherPartyMemberjjjj");
void* kn__Friend__getOtherPartyMember(void* a, u32 b, u32 c, u32 d) {
    s32 i, j;
    for (i = 0; i < 3; i++) {
        if (i != 0 && kn_friend_party_chara[i] == a) {
            for (j = 1; j < 3; j++) {
                s32 k = (i + j) % 3;
                if (k != 0 && kn_friend_party_chara[k] != 0) return kn_friend_party_chara[k];
            }
        }
    }
    return 0;
}
}  // namespace n00111d98

// 00111e20 (was src/naka/libkn/friend.cpp)
namespace kn { // method 00111e20
extern u32 Friend_getPartner_raw(u32) asm("_Z31kn__Friend__getOtherPartyMemberjjjj");
class Friend;
/*TARGET 00111e20*/
u32 Friend::getPartner() { return Friend_getPartner_raw((u32)this); }
}  // kn

// 00111e38 (was src/naka/libkn/friend.cpp)
namespace kn { // method 00111e38
class Friend;
extern u32 kn_friend_party_chara asm("kn_friend_party_chara");
/*TARGET 00111e38*/
u32 Friend::getPartyChara(s32 index) {
    return *(u32*)((u32)&kn_friend_party_chara + ((u32)index << 2));
}
}  // kn

// 00111e50 (was src/anon/batch_w76.cpp)
namespace n00111e50 {
extern u32 kn_friend_party_chara[3] asm("kn_friend_party_chara");
extern u32 ys_player asm("ys_player");
u8* func_0017df58(s32) asm("func_0017df58");
void func_001136b0(u32, u8*) asm("func_001136b0");
void kn__ObjObserver__Replace(u32, u32) asm("kn__ObjObserver__Replace");
void kn__ObjObserver__Update(void) asm("kn__ObjObserver__Update");
// Updates the party character table: the player in slot 0 and the two allies in slots
// 1-2 (linking their personality and slot number), then tells object observers about any
// replaced pointers.
/*TARGET 00111e50*/
void kn__Friend__setPartyCharaAddress(void) asm("kn__Friend__setPartyCharaAddress");
void kn__Friend__setPartyCharaAddress(void)
{
    u32 old[3];
    s32 i, k;
    for (i = 0; i < 3; i++) old[i] = kn_friend_party_chara[i];
    kn_friend_party_chara[2] = 0;
    kn_friend_party_chara[0] = ys_player;
    kn_friend_party_chara[1] = 0;
    for (k = 1; k < 3; k++) {
        u8* o = func_0017df58(k - 1);
        if (o) {
            kn_friend_party_chara[k] = (u32)o;
            func_001136b0((u32)((FdObj*)o)->personality, o);
            ((FdObj*)o)->party_slot = k;
        }
    }
    for (i = 0; i < 3; i++) {
        if (old[i] != kn_friend_party_chara[i]) kn__ObjObserver__Replace(old[i], kn_friend_party_chara[i]);
    }
    kn__ObjObserver__Update();
}
}  // namespace n00111e50

// 00111f50 (was src/anon/batch_w3834_g.cpp)
namespace n00111f50 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QWord {
    union { u32 v[4]; f32 f[4]; };
    QWord() {}
    QWord(const QWord& o) { QCOPY(this, &o); }
    QWord& operator=(const QWord& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
struct FMat { QWord c[4]; };
static inline void MatMul(FMat* r, const FMat* a, const FMat* b)
{
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\t"
                 "lqc2 $vf5, 0(%2)\n\tlqc2 $vf6, 16(%2)\n\tlqc2 $vf7, 32(%2)\n\tlqc2 $vf8, 48(%2)\n\t"
                 "vmulax.xyzw ACC, $vf1, $vf5x\n\tvmadday.xyzw ACC, $vf2, $vf5y\n\tvmaddaz.xyzw ACC, $vf3, $vf5z\n\tvmaddw.xyzw $vf5, $vf4, $vf5w\n\t"
                 "vmulax.xyzw ACC, $vf1, $vf6x\n\tvmadday.xyzw ACC, $vf2, $vf6y\n\tvmaddaz.xyzw ACC, $vf3, $vf6z\n\tvmaddw.xyzw $vf6, $vf4, $vf6w\n\t"
                 "vmulax.xyzw ACC, $vf1, $vf7x\n\tvmadday.xyzw ACC, $vf2, $vf7y\n\tvmaddaz.xyzw ACC, $vf3, $vf7z\n\tvmaddw.xyzw $vf7, $vf4, $vf7w\n\t"
                 "vmulax.xyzw ACC, $vf1, $vf8x\n\tvmadday.xyzw ACC, $vf2, $vf8y\n\tvmaddaz.xyzw ACC, $vf3, $vf8z\n\tvmaddw.xyzw $vf8, $vf4, $vf8w\n\t"
                 "sqc2 $vf5, 0(%0)\n\tsqc2 $vf6, 16(%0)\n\tsqc2 $vf7, 32(%0)\n\tsqc2 $vf8, 48(%0)"
                 : : "r"(r), "r"(a), "r"(b) : "memory");
}
struct Tgt {
    u32 w[5];
};
s32 TARGET_is_exist(Tgt*) asm("_ZNK2YS6TARGET8is_existEv");
static inline bool TgtValid(Tgt* t) {
    bool r = false;
    if (TARGET_is_exist(t)) r = t->w[0] != 0;
    return r;
}
struct VObj { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); };
struct Chara {
    u8 p0[0x10c]; u32 x10c;
    u8 p1[0x160 - 0x110]; u32 x160;
    u8 p2[0x9f4 - 0x164]; Tgt tgt;
    u8 p3[0xb60 - 0xa08]; VObj* xb60;
    u8 p4[0xbe0 - 0xb64]; QWord xbe0;
    u8 p5[0xce0 - 0xbf0]; u32 xce0;
    u8 p6[0xcec - 0xce4]; u32 xcec;
};
void kn__Friend__setPartyCharaAddress(void) asm("kn__Friend__setPartyCharaAddress");
void* kn__getProjection(s32) asm("kn__getProjection");
FMat* func_00106ad0(void*) asm("func_00106ad0");
u8* kn__getCamera(s32) asm("kn__getCamera");
void copy_quad4_if_diff(void*, FMat*) asm("copy_quad4_if_diff");
void* YS__OBJ__get_pos(Chara*) asm("YS__OBJ__get_pos");
s32 kn__PositionBuffer__entry(void*, void*) asm("_Z25kn__PositionBuffer__entryjjjj");
s32 kn__Friend__is_active_enemy_target(Tgt*) asm("kn__Friend__is_active_enemy_target");
void func_00190128(Tgt*) asm("func_00190128");
s32 Friend_is_party(Tgt*) asm("_ZN2kn6Friend8is_partyEPKN2YS6TARGETE");
QWord YS__TARGET__get_pos(Tgt*) asm("YS__TARGET__get_pos");
s32 YS__OBJ__is_exist(u32) asm("_Z17YS__OBJ__is_existjjjj");
void friend_obj_list_compact(void) asm("friend_obj_list_compact");
void kn__Friend__calc_formation(void) asm("kn__Friend__calc_formation");
extern Chara* kn_friend_party_chara[3] asm("kn_friend_party_chara");
extern Tgt friend_leader_target asm("friend_leader_target");
extern u32 D_003417c4 asm("D_003417c4");
extern u8 D_003a9250[] asm("D_003a9250");
extern u8 kn_friend_warp_points[] asm("kn_friend_warp_points");
// Runs before the party members are updated each frame: stores the party addresses, the
// camera and projection matrices, records positions in the position buffer and checks
// which enemies are valid targets.
/*TARGET 00111f50*/
void kn__Friend__pre_friend_proc(void) asm("kn__Friend__pre_friend_proc");
void kn__Friend__pre_friend_proc(void) {
    kn__Friend__setPartyCharaAddress();
    FMat* m = func_00106ad0(kn__getProjection(1));
    u8* p = kn__getCamera(1);
    FMat* q = p ? (FMat*)(p + 16) : 0;
    {
        FMat r;
        MatMul(&r, m, q);
        copy_quad4_if_diff(D_003a9250, &r);
    }
    s32 s6 = 0;
    Chara* lead = kn_friend_party_chara[0];
    if (lead) {
        if (TgtValid(&lead->tgt)) {
            friend_leader_target = kn_friend_party_chara[0]->tgt;
        }
        if (!(kn_friend_party_chara[0]->x160 & 0x4000)) {
            s6 = kn__PositionBuffer__entry(kn_friend_warp_points, YS__OBJ__get_pos(kn_friend_party_chara[0]));
        }
    }
    Tgt* t = &friend_leader_target;
    if (t->w[2] || !TgtValid(t) || !kn__Friend__is_active_enemy_target(t)) func_00190128(t);
    s32 i;
    for (i = 1; i < 3; i++) {
        // The slot is tested as an integer handle before it is used as a pointer: the zero test then has
        // no pointer branch prediction, so the block below weighs less and the loop pointer outranks tg.
        u32 h = (u32)kn_friend_party_chara[i];
        if (!h) continue;
        Chara* c = (Chara*)h;
        Tgt* tg = &c->tgt;
        if (!Friend_is_party(tg)) {
            if (kn__Friend__is_active_enemy_target(tg)) {
                c->xbe0 = YS__TARGET__get_pos(tg);
            } else {
                if (!(c->x10c & 0x10000) || !TgtValid(tg)) func_00190128(tg);
            }
        }
        if (s6) c->xce0 = 0;
        if (c->xcec) {
            if (!YS__OBJ__is_exist(c->xcec)) c->xcec = 0;
        }
    }
    friend_obj_list_compact();
    if (D_003417c4) {
        D_003417c4 = YS__OBJ__is_exist(D_003417c4) ? D_003417c4 : 0;
    }
    if (kn_friend_party_chara[0] && (kn_friend_party_chara[1] || kn_friend_party_chara[2])) kn__Friend__calc_formation();
    for (i = 0; i < 2; i++) {
        Chara* c = kn_friend_party_chara[i + 1];
        if (c) c->xb60->v7();
    }
}
}  // namespace n00111f50

// 001122a0 (was gap, never written)
namespace n001122a0 {
struct C; struct CVt { void* f[8]; void (*f32)(C*); };
struct C { CVt* vt; };
extern u8 D_00341700 asm("D_00341700");
extern u8* kn_friend_party_chara[] asm("kn_friend_party_chara");
extern s32 D_003417d0 asm("D_003417d0");
extern s32 D_003417cc asm("D_003417cc");
extern f32 D_003417c8 asm("D_003417c8");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
u8 func_001917c0() asm("func_001917c0");
void friend_obj_list_clear() asm("friend_obj_list_clear");
// Ally per-frame update: clears the friend list when leaving battle, resets the warp
// state when the leader changes, counts down a timer and runs the update of the two ally
// personalities.
void func_001122a0() asm("func_001122a0");
void func_001122a0() {
    u8 v = func_001917c0();
    if (D_00341700 && !v) friend_obj_list_clear();
    D_00341700 = v;
    u8* q = kn_friend_party_chara[0];
    if (q == 0 || D_003417d0 != ((FdObj*)q)->field_154) {
        D_003417d0 = -1;
        D_003417cc = 0;
        D_003417c8 = 0;
    }
    if (0.0f < D_003417c8) D_003417c8 -= dk_vsync_func_frame_time;
    for (s32 i = 1; i < 3; i++) {
        u8* o = kn_friend_party_chara[i];
        if (o) { C* c = (C*)((FdObj*)o)->personality; c->vt->f32(c); }
    }
}
}

// 00112388 (was src/anon/batch_w43.cpp)
namespace n00112388 {
void kn__EffectObserver__Update(void) asm("kn__EffectObserver__Update");
extern u8* kn_friend_party_chara[] asm("kn_friend_party_chara");
// Ally per-frame hook: updates the effect observer and runs the personality update of
// both allies.
/*TARGET 00112388*/
void kn__Friend__effect_observer_proc(void) asm("kn__Friend__effect_observer_proc");
void kn__Friend__effect_observer_proc(void) {
    kn__EffectObserver__Update();
    for (s32 i = 0; i < 2; i++) {
        u8* e = kn_friend_party_chara[i + 1];
        if (e) {
            u8* o = ((FdObj*)e)->personality;
            (*(void (**)(void*))(*(u8**)o + 36))(o);
        }
    }
}
}  // namespace n00112388

// 001123f0 (was src/anon/batch_w85.cpp)
namespace n001123f0 {
// 128-bit vector with the engine's self-checking quadword copy
struct Vec4 {
    f32 x, y, z, w;
    Vec4& operator=(const Vec4& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
void func_00102788(u32, s32, s32, void (*)(void)) asm("func_00102788");
struct TaskRoot { u32 f_0; u32 f_4; };
TaskRoot* func_00102c80(void) asm("func_00102c80");
void kn__Friend__pre_friend_proc(void) asm("kn__Friend__pre_friend_proc");
void func_001122a0(void) asm("func_001122a0");
void kn__Friend__effect_observer_proc(void) asm("kn__Friend__effect_observer_proc");
void friend_obj_list_clear(void) asm("friend_obj_list_clear");
void func_00190128(void*) asm("func_00190128");
void kn__ObjObserver__Init(void) asm("kn__ObjObserver__Init");
void kn__EffectObserver__Init(void) asm("kn__EffectObserver__Init");
extern u32 ys_task_manager asm("ys_task_manager");
extern u32 kn_friend_party_chara[3] asm("kn_friend_party_chara");
extern Vec4 D_00341720[3] asm("D_00341720");
extern Vec4 D_00341750[3] asm("D_00341750");
extern u8 D_00341700 asm("D_00341700");
extern u32 D_00341780 asm("D_00341780");
extern u8 friend_leader_target[] asm("friend_leader_target");
// Sets up the ally system: registers its update and effect callbacks, clears the three
// party slots and saved positions, sets warp mode 2, clears the friend list and leader
// target, and inits the observers.
/*TARGET 001123f0*/
void kn__Friend__Init(void) asm("kn__Friend__Init");
void kn__Friend__Init(void) {
    s32 i;
    func_00102788(ys_task_manager, 0, 4, kn__Friend__pre_friend_proc);
    func_00102788(ys_task_manager, 0, 6, func_001122a0);
    func_00102788(func_00102c80()->f_4, 1, 20500, kn__Friend__effect_observer_proc);
    for (i = 0; i < 3; i++) {
        kn_friend_party_chara[i] = 0;
        asm volatile("sqc2 $vf0, 0(%0)" : : "r"(&D_00341720[i]) : "memory");
        D_00341750[i] = D_00341720[i];
    }
    D_00341700 = 0;
    D_00341780 = 2;
    friend_obj_list_clear();
    func_00190128(friend_leader_target);
    kn__ObjObserver__Init();
    kn__EffectObserver__Init();
}
}  // namespace n001123f0

// 001124e0 (was src/anon/batch_w1664.cpp)
namespace n001124e0 {
void wtarget_001124e0(u32, u32, u32, u32) asm("_Z16wtarget_001124e0jjjj");
/*TARGET 001124e0*/
void wtarget_001124e0(u32, u32, u32, u32) asm("_Z16wtarget_001124e0jjjj");
void wtarget_001124e0(u32, u32, u32, u32) {}
}  // namespace n001124e0

// 001124e8 (was src/anon/tiny_more3.cpp)
namespace n001124e8 {
extern u32 D_00341780 asm("D_00341780");
/*TARGET 001124e8*/
// 0010abb8: moved to src/anon/unit_0010a918.cpp

u32 kn__Friend__setWarpLevel(u32 a0,u32 a1,u32 a2,u32 a3) asm("_Z24kn__Friend__setWarpLeveljjjj");
// 0010abb8: moved to src/anon/unit_0010a918.cpp

u32 kn__Friend__setWarpLevel(u32 a0,u32 a1,u32 a2,u32 a3) { (void)a1; (void)a2; (void)a3; u32 old=D_00341780; D_00341780=a0; return old; }
}  // namespace n001124e8

// 001124f8 (was src/anon/batch_w47.cpp)
namespace n001124f8 {
void kn__Friend__resetGlobals(u32, u32, u32, u32) asm("_Z24kn__Friend__resetGlobalsjjjj");
extern u8 D_00341700 asm("D_00341700");
extern u8 kn_friend_warp_points[] asm("kn_friend_warp_points");
extern u16 area_current asm("area_current");
extern s32 D_00341780 asm("D_00341780");
extern s32 D_003417d0 asm("D_003417d0");
extern s32 D_003417c4 asm("D_003417c4");
extern s32 D_003417c8 asm("D_003417c8");
void kn_position_buffer_reset(void*) asm("kn_position_buffer_reset");
void friend_obj_list_clear(void) asm("friend_obj_list_clear");
// Resets the ally helper globals (warp points, mode for two special areas, target
// lists).
/*TARGET 001124f8*/
void kn__Friend__resetGlobals(u32, u32, u32, u32) asm("_Z24kn__Friend__resetGlobalsjjjj");
void kn__Friend__resetGlobals(u32, u32, u32, u32) {
    D_00341700 = 0;
    kn_position_buffer_reset(kn_friend_warp_points);
    if (area_current == 2056 || area_current == 781) D_00341780 = 1;
    else D_00341780 = 2;
    D_003417d0 = -1;
    D_003417c4 = 0;
    D_003417c8 = 0;
    friend_obj_list_clear();
}
}  // namespace n001124f8

// 00112568 (was src/anon/batch_w1664.cpp)
namespace n00112568 {
/*TARGET 00112568*/
void func_00112568(void) asm("func_00112568");
void func_00112568(void) {}
}  // namespace n00112568

// 00112570 (was src/anon/tiny_auto80_solver.cpp)
namespace n00112570 {
u32 func_001058e8(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_001058e8jjjjjjjj");
u32 func_00112570(u32) asm("_Z13func_00112570j");
u32 func_0016a070(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_0016a070jjjjjjjj");
u32 YS__SAVERAM_BATTLE__get_partram(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z31YS__SAVERAM_BATTLE__get_partramjjjjjjjj");
// Returns the ally's battle save record for its part id.
/*TARGET 00112570*/
u32 func_00112570(u32 a0) asm("_Z13func_00112570j");
u32 func_00112570(u32 a0) {
    u32 s1 = a0;
    u32 s0 = ((u32(*)(u32))func_001058e8)(a0) + 9456;
    u32 v0 = ((u32(*)(u32))func_0016a070)(s1);
    return ((u32(*)(u32, u32))YS__SAVERAM_BATTLE__get_partram)(s0, v0) + 244;
}
}  // namespace n00112570

// 001125b8 (was src/anon/tiny_jal_wrappers.cpp)
namespace n001125b8 {
u32 func_00112570(u32, u32, u32, u32) asm("_Z13func_00112570jjjj");
/*TARGET 001125b8*/
u32 kn__Friend__getSaveRamByte0(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z27kn__Friend__getSaveRamByte0jjjj");
u32 kn__Friend__getSaveRamByte0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = func_00112570(r4, r5, r6, r7);
    r2 = (u32)(*(u8*)((u32)r2 + (s32)(0)));
    return r2;
}
}  // namespace n001125b8

// 001125d8 (was src/anon/batch_w100.cpp)
namespace n001125d8 {
struct S20 { u32 w[5]; };
struct Obj { u8 pad[2548]; S20 s; u8 pad2[2940-2548-20]; u32 flags; };
extern S20 friend_leader_target asm("friend_leader_target");
void func_00190128(S20*) asm("func_00190128");
s32 func_00190140(S20*) asm("func_00190140");
void kn__Friend__searchEnemy_playerAttacker(Obj*, S20*, S20*) asm("kn__Friend__searchEnemy_playerAttacker");
static inline bool IsValid(S20* s) {
    bool ok = false;
    if (func_00190140(s)) ok = s->w[0] != 0;
    return ok;
}
// Sets a party member's target by mode: keep, given target, the leader's target, or
// searches an enemy.
/*TARGET 001125d8*/
void kn__Friend__setTarget(Obj* o, s32 mode, S20* src) asm("kn__Friend__setTarget");
void kn__Friend__setTarget(Obj* o, s32 mode, S20* src) {
    switch (mode) {
    case 0: break;
    case 1: o->s = *src; break;
    case 2: o->s = friend_leader_target; break;
    case 3: func_00190128(&o->s); kn__Friend__searchEnemy_playerAttacker(o, &o->s, &o->s); break;
    }
    if (!IsValid(&o->s)) func_00190128(&o->s);
    if (!mode) o->flags &= ~0x10000;
    else o->flags |= 0x10000;
}
}  // namespace n001125d8

// 00112720 (was src/anon/tiny_leaf_more.cpp)
namespace n00112720 {
/*TARGET 00112720*/
// 001051a0: moved to src/common/area.cpp

u32 check_2924_lt14(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z15check_2924_lt14jjjj");
// 001051a0: moved to src/common/area.cpp

u32 check_2924_lt14(u32 a0, u32 a1, u32 a2, u32 a3) {  // check_2924_lt14
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = ((FdObj*)r4)->field_b6c;
    r2 = ((s32)r2 >= (14));
    return r2;
}
}  // namespace n00112720

// 00112730 (was src/anon/tiny_more.cpp)
namespace n00112730 {
/*TARGET 00112730*/
u32 kn__Friend__setFlag(FdObj* fdObj,u32 flags,u32 a2,u32 a3) asm("_Z19kn__Friend__setFlagjjjj");
u32 kn__Friend__setFlag(FdObj* fdObj,u32 flags,u32 a2,u32 a3) { (void)a2; (void)a3; u32 old = fdObj->flags; fdObj->flags = flags; return old; }
}  // namespace n00112730

// 00112740 (was src/anon/tiny.cpp)
namespace n00112740 {
/*TARGET 00112740*/
// 0010aba8: moved to src/anon/unit_0010a918.cpp

u32 kn__Friend__getFlag(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z19kn__Friend__getFlagjjjj");
// 0010aba8: moved to src/anon/unit_0010a918.cpp

u32 kn__Friend__getFlag(u32 a0, u32 a1, u32 a2, u32 a3) {  // get_field2940
    return (u32)(((FdObj*)a0)->flags);
}
}  // namespace n00112740

// 00112748 (was gap, never written) / 00112770 / 00112c18
namespace n00112748 {
u32 func_00112748(u8* p, u32 v) asm("func_00112748");
u32 func_00112748(u8* p, u32 v) { u32 r = ((FdObj*)p)->to_script; ((FdObj*)p)->to_script = v; return r; }
}

// 00112758 (was src/naka/libkn/friend.cpp)
namespace kn { // method 00112758
class Friend;
/*TARGET 00112758*/
s32 Friend::getToScript() { return reinterpret_cast<FriendLayout*>(this)->toScript; }
}  // kn

// 00112760 (was src/anon/tiny_more.cpp)
namespace n00112760 {
/*TARGET 00112760*/
u32 kn_friend_exchange_cf4(FdObj* a0,u32 a1,u32 a2,u32 a3) asm("_Z22kn_friend_exchange_cf4jjjj");
u32 kn_friend_exchange_cf4(FdObj* a0,u32 a1,u32 a2,u32 a3) { (void)a2; (void)a3; u32 old = a0->field_cf4; a0->field_cf4 = a1; return old; }
}  // namespace n00112760

// 00112770 (was gap, never written)
namespace n00112770 {
u32 func_00112770(u8* p) asm("func_00112770");
u32 func_00112770(u8* p) { return ((FdObj*)p)->field_cf4; }
}

// 00112778 (was src/naka/libkn/friend.cpp)
namespace kn { // method 00112778
class Friend;
typedef int (*FriendCallback)(Friend*, int);
/*TARGET 00112778*/
void Friend::setCallFromScript(FriendCallback v) {
    reinterpret_cast<FriendLayout*>(this)->callFromScript = v;
}
}  // kn

// 00112780 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n00112780 {
/*TARGET 00112780*/
// 00102f80: moved to src/common/title.cpp

// 001063c0: moved to src/naka/libkn/memoryallocator.cpp

// 001063f0: moved to src/naka/libkn/memoryallocator.cpp

u32 kn__Friend__callFromScript(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z26kn__Friend__callFromScriptjjjj");
// 00102f80: moved to src/common/title.cpp

// 001063c0: moved to src/naka/libkn/memoryallocator.cpp

// 001063f0: moved to src/naka/libkn/memoryallocator.cpp

u32 kn__Friend__callFromScript(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    r2 = ((FdObj*)r4)->call_from_script;
    r2 = ((u32 (*)(u32, u32, u32, u32))(u32)r2)(r4, r5, r6, r7);
    return r2;
}
}  // namespace n00112780

// 001127a0 (was src/anon/batch_w1665.cpp)
namespace n001127a0 {
/*TARGET 001127a0*/
// 00104200: moved to src/common/gumibattle.cpp
u8* kn__Friend__getFieldBe0(u8* p) asm("kn__Friend__getFieldBe0");
// 00104200: moved to src/common/gumibattle.cpp
u8* kn__Friend__getFieldBe0(u8* p) { return ((FdObj*)p)->field_be0; }
}  // namespace n001127a0

// 001127b0 (was src/anon/tiny.cpp)
namespace n001127b0 {
extern u32 friend_obj_list_count[2] asm("friend_obj_list_count");
/*TARGET 001127b0*/
void friend_obj_list_clear(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21friend_obj_list_clearjjjj");
void friend_obj_list_clear(u32 a0, u32 a1, u32 a2, u32 a3) {
    friend_obj_list_count[0] = 0u;
}
}  // namespace n001127b0

// 001127c0 (was src/anon/batch_w93.cpp)
namespace n001127c0 {
// Builds a perspective projection matrix from the camera's near/far planes.
// 00106af0: moved to src/naka/libkn/camera.cpp

s32 YS__OBJ__is_exist(u32) asm("YS__OBJ__is_exist");
extern u32 friend_obj_list[8] asm("friend_obj_list");
extern s32 friend_obj_list_count asm("friend_obj_list_count");
/*TARGET 001127c0*/
// Drops dead entries from the 8-slot list, compacting the survivors.
void friend_obj_list_compact(void) asm("friend_obj_list_compact");
// Drops dead entries from the 8-slot list, compacting the survivors.
void friend_obj_list_compact(void)
{
    u32 tmp[8];
    s32 n = 0;
    s32 i;
    for (i = 0; i < friend_obj_list_count; i++) {
        if (YS__OBJ__is_exist(friend_obj_list[i])) tmp[n++] = friend_obj_list[i];
    }
    friend_obj_list_count = n;
    for (i = 0; i < friend_obj_list_count; i++) friend_obj_list[i] = tmp[i];
    for (i = friend_obj_list_count; i < 8; i++) friend_obj_list[i] = 0;
}
}  // namespace n001127c0

// 001128d0 (was src/anon/batch_w253.cpp)
namespace n001128d0 {
extern u32 friend_obj_list[8] asm("friend_obj_list");
extern s32 friend_obj_list_count asm("friend_obj_list_count");
void u_tail4(u32 a0, u8 a1) asm("_Z22friend_obj_list_removejjjj");
// Removes object `a0` from the friend object list. With `a1` zero only that entry is
// removed; with `a1` nonzero it and every entry before it are dropped.
/*TARGET 001128d0*/
void u_tail4(u32 a0, u8 a1) asm("_Z22friend_obj_list_removejjjj");
void u_tail4(u32 a0, u8 a1) {
    s32 i;
    for (i = 0; i < friend_obj_list_count; i++)
        if (friend_obj_list[i] == a0) break;
    s32 n = friend_obj_list_count;
    if (i < n) {
        if (a1 == 0) {
            s32 j;
            for (j = i + 1; j < n; j++) friend_obj_list[j - 1] = friend_obj_list[j];
            friend_obj_list_count--;
        } else {
            s32 j;
            for (j = i + 1; j < n; j++) friend_obj_list[j - i - 1] = friend_obj_list[j];
            friend_obj_list_count = friend_obj_list_count - i - 1;
        }
    }
}
}  // namespace n001128d0

// 001129d8 (was src/anon/batch_w43.cpp)
namespace n001129d8 {
void friend_obj_list_remove(u32, s32) asm("friend_obj_list_remove");
extern s32 friend_obj_list_count asm("friend_obj_list_count");
extern u32 friend_obj_list[] asm("friend_obj_list");
// Adds an object to the party member's object list (max 8, oldest removed).
/*TARGET 001129d8*/
void friend_obj_list_push(u32 a) asm("friend_obj_list_push");
void friend_obj_list_push(u32 a) {
    friend_obj_list_remove(a, 1);
    if (friend_obj_list_count >= 8) friend_obj_list_remove(friend_obj_list[0], 1);
    friend_obj_list[friend_obj_list_count++] = a;
}
}  // namespace n001129d8

// 00112a58 (was src/anon/batch_w1671.cpp)
namespace n00112a58 {
// 00105e68: static initialiser, now made by gcc in src/common/shop.cpp

extern s32 friend_obj_list_count asm("friend_obj_list_count");
extern s32 friend_obj_list[] asm("friend_obj_list");
// Returns the ally list entry at an index (negative counts from the end); 0 if out of range.
/*TARGET 00112a58*/
s32 friend_obj_list_get(s32 a0) asm("friend_obj_list_get");
s32 friend_obj_list_get(s32 a0) {
    s32 n = friend_obj_list_count;
    if (n == 0) return 0;
    if (a0 < 0) { s32 j = n + a0; if (j < 0) return 0; return friend_obj_list[j]; }
    if (a0 >= n) return 0;
    return friend_obj_list[a0];
}
}  // namespace n00112a58

// 00112ab8 (was src/anon/batch_w1886_nsa.cpp)
namespace n00112ab8 {
struct W1886P0;
struct W1886P0Vt { u8 pad[0x60]; s32 (*fn)(W1886P0*); };
struct W1886P0 { W1886P0Vt* vt; u8 pad[0x140 - 4]; u8 sub[0x14]; s32 v154; u8 pad2[0x7f8 - 0x158]; u32 flags; };
struct W1886Pn { u8 pad[0xb7c]; u32 flags; };
struct W1886G { W1886P0* p0; W1886Pn* p1; W1886Pn* p2; };
struct W1886Q { u8 pad[4]; u8 kind; };
struct W1886Arg { s32 v0; u8 pad[0xc]; s32 v10; u8 pad2[0xc]; W1886Q* q; };
static inline bool w1886_isk(W1886Q* q) { return q->kind == 5 || q->kind == 6; }
extern W1886G kn_friend_party_chara asm("kn_friend_party_chara");
extern s32 D_003417c4 asm("D_003417c4");
extern f32 D_003417c8 asm("D_003417c8");
extern f32 D_003417cc asm("D_003417cc");
extern s32 D_003417d0 asm("D_003417d0");
s32 kn__Friend__is_active_enemy_target(W1886Arg*) asm("kn__Friend__is_active_enemy_target");
f32 YS__MOTION__get_length(void*, s32) asm("YS__MOTION__get_length");
void friend_obj_list_push(s32) asm("friend_obj_list_push");
// Notifies the player of a party member event `mode`: pushes the member to the object
// list and works out motion lengths.
/*TARGET 00112ab8*/
void kn__Friend__notify_player(s32 mode, W1886Arg* arg) asm("kn__Friend__notify_player");
void kn__Friend__notify_player(s32 mode, W1886Arg* arg)
{
    W1886G* g = &kn_friend_party_chara;
    W1886P0* p = g->p0;
    switch (mode) {
    case 0:
        if (arg == 0) break;
        if (p->flags & 4) break;
        if (p->vt->fn(p)) break;
        if (w1886_isk(arg->q)) break;
        friend_obj_list_push(arg->v10);
        if (g->p1) g->p1->flags &= ~0x100;
        if (g->p2) g->p2->flags &= ~0x100;
        break;
    case 1: {
        D_003417c4 = 0;
        if (arg && kn__Friend__is_active_enemy_target(arg)) D_003417c4 = arg->v0;
        f32 f = YS__MOTION__get_length(kn_friend_party_chara.p0->sub, -1);
        D_003417cc = D_003417c8 = f;
        D_003417d0 = kn_friend_party_chara.p0->v154;
        if (kn_friend_party_chara.p1) kn_friend_party_chara.p1->flags &= ~0x200;
        if (kn_friend_party_chara.p2) kn_friend_party_chara.p2->flags &= ~0x200;
        break;
    }
    }
}
}  // namespace n00112ab8

// 00112c18 (was gap, never written)
namespace n00112c18 {
extern u32 D_003417c4 asm("D_003417c4");
u32 func_00112c18() asm("func_00112c18");
u32 func_00112c18() { return D_003417c4; }
}

// 00112c28 (was src/anon/tiny.cpp)
namespace n00112c28 {
extern u32 D_003417c8 asm("D_003417c8");
/*TARGET 00112c28*/
f32 friend_get_global_3417c8(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z24friend_get_global_3417c8jjjj");
f32 friend_get_global_3417c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return *(f32*)&D_003417c8;
}
}  // namespace n00112c28

// 00112c38 (was src/anon/tiny.cpp)
namespace n00112c38 {
extern u32 D_003417cc asm("D_003417cc");
/*TARGET 00112c38*/
f32 friend_get_global_3417cc(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z24friend_get_global_3417ccjjjj");
f32 friend_get_global_3417cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return *(f32*)&D_003417cc;
}
}  // namespace n00112c38

// 00112c48 (was src/anon/tiny.cpp)
namespace n00112c48 {
extern u32 D_003417d0[12] asm("D_003417d0");
/*TARGET 00112c48*/
u32 friend_get_global_3417d0(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z24friend_get_global_3417d0jjjj");
u32 friend_get_global_3417d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return D_003417d0[0];
}
}  // namespace n00112c48

// 00112c58 (was src/anon/tiny_more.cpp)
namespace n00112c58 {
/*TARGET 00112c58*/
void kn__Friend__startLeave(FdObj* fdObj,u32 a1,u32 a2,u32 a3) asm("_Z22kn__Friend__startLeavejjjj");
void kn__Friend__startLeave(FdObj* fdObj,u32 a1,u32 a2,u32 a3) { (void)a1; (void)a2; (void)a3; u32 v = fdObj->flags; v |= (u32)0x40000000u; fdObj->flags = v; }
}  // namespace n00112c58

// 00112c70 (was src/anon/batch_w1666.cpp)
namespace n00112c70 {
/*TARGET 00112c70*/
u32 kn__Friend__isStartLeave(u8* p) asm("kn__Friend__isStartLeave");
u32 kn__Friend__isStartLeave(u8* p) { return ((s32)((FdObj*)p)->flags >> 30) & 1; }
}  // namespace n00112c70

// 00112c80 (was src/anon/tiny_auto80_queue.cpp)
namespace n00112c80 {
u32 YS__OBJ__is_exist(...) asm("YS__OBJ__is_exist");
// Returns 1 if object `a0` is non-null, still exists and has flag 0x4 set in its field
// at 0x588; otherwise 0.
/*TARGET 00112c80*/
u32 obj_exists_with_flag4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z21obj_exists_with_flag4jjjjjjjj");
u32 obj_exists_with_flag4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    if (!((r4 != 0u))) {
        r15 = 0u;
    } else {
        r16 = r4;
        r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ__is_exist)(r4, r5, r6, r7, r8, r9, r10, r11);
        r15 = 0u;
        if (r2 != 0u) {
            r15 = ((FdObj*)r16)->flags_588;
            r15 = (u32)(r15 & 0x0004u);
            r15 = ((u32)0u < (u32)r15);
        }
    }
    r2 = r15;
    return r2;
}
}  // namespace n00112c80

// 00112cc8 (was src/anon/auto80_199_queue.cpp)
namespace n00112cc8 {
// Returns whether the object pointed to by `a0` exists and has flag 4, when the target
// system is active.
/*TARGET 00112cc8*/
u32 func_00112cc8(s32* a0) asm("_Z13func_00112cc8Pi");
u32 func_00112cc8(s32* a0) {
    s32* s1 = a0;
    u32 s0 = 0;
    u32 result = 0;

    if (func_00190140() != 0) {
        s0 = (u32)(*s1 != 0);
    }
    if ((s0 & 0xff) != 0) {
        result = obj_exists_with_flag4((u32)*s1);
    }
    return result;
}
}  // namespace n00112cc8

// 00112d28 (was src/anon/batch_w44.cpp)
namespace n00112d28 {
s32 YS__OBJ__is_exist(void*) asm("YS__OBJ__is_exist");
/*TARGET 00112d28*/
// Frees the menu allocator unless it is locked or the menu mode is 1, 2 or 6.
// 00103748: MENU::DestoryAllocator, moved to src/common/unit_001031b0.cpp

s32 kn__Friend__is_active_enemy_obj(u8* p) asm("kn__Friend__is_active_enemy_obj");
// Frees the menu allocator unless it is locked or the menu mode is 1, 2 or 6.
// 00103748: MENU::DestoryAllocator, moved to src/common/unit_001031b0.cpp

s32 kn__Friend__is_active_enemy_obj(u8* p) {
    s32 r = 0;
    if (p == 0) return r;
    if (!YS__OBJ__is_exist(p)) return 0;
    if (!(((FdObj*)p)->flags_588 & 0x10)) return 0;
    if (((FdObj*)p)->flags_7f8 & 4) return 0;
    u32 m = ((FdObj*)p)->field_108 & 0x8000;
    return m == 0;
}
}  // namespace n00112d28

// 00112d90 (was src/anon/batch_w218.cpp)
namespace n00112d90 {
u32 func_00190140(void) asm("func_00190140");
u32 kn__Friend__is_active_enemy_obj(u32) asm("kn__Friend__is_active_enemy_obj");
// Returns whether the ally's target is an enemy that can still be attacked.
/*TARGET 00112d90*/
u32 kn__Friend__is_active_enemy_target(u32* p) asm("kn__Friend__is_active_enemy_target");
u32 kn__Friend__is_active_enemy_target(u32* p) {
    u32 ok = 0; u32 r = 0;
    if (func_00190140()) ok = *p != 0;
    if ((u8)ok) r = kn__Friend__is_active_enemy_obj(*p);
    return r;
}
}  // namespace n00112d90

// 00112df0 (was src/anon/batch_w283.cpp)
namespace n00112df0 {
struct W283_Tgt { void* obj; u32 a, b, c, d; };
struct W283_TI { f32 f0; f32 r; f32 f8; u32 f12; f32 pos[4]; } __attribute__((aligned(16)));
struct W283_Q { f32 v[4]; } __attribute__((aligned(16)));
void func_00190128(W283_Tgt*) asm("func_00190128");
void W283_set_obj(W283_Tgt*, void*, s32) asm("_ZN2YS6TARGET7set_objEPNS_3OBJEi");
void* YS__TARGET__each(W283_Tgt*, void*) asm("YS__TARGET__each");
s32 W283_can_attack(W283_Tgt*) asm("_ZNK2YS6TARGET10can_attackEv");
void YS__COLLISION__set(W283_TI*, void*, void*) asm("YS__COLLISION__set");
// Sets a party member's attack target to the nearest attackable enemy from `from` that
// is closer than `best`; writes it to `out`.
/*TARGET 00112df0*/
void kn__Friend__setAttackTarget(void* obj, W283_Tgt* out, W283_Q* from, f32 best) asm("kn__Friend__setAttackTarget");
void kn__Friend__setAttackTarget(void* obj, W283_Tgt* out, W283_Q* from, f32 best) {
    W283_TI ti;
    W283_Tgt t;
    W283_Q d;
    void* cur = 0;
    ti.f12 = 0;
    func_00190128(&t);
    func_00190128(&t);
    W283_set_obj(&t, obj, 0);
    while ((cur = YS__TARGET__each(&t, cur)) != 0) {
        if (t.obj != obj) break;
        if (!W283_can_attack(&t)) continue;
        if (from == 0) { *out = t; break; }
        YS__COLLISION__set(&ti, obj, cur);
        f32 len;
        asm volatile("lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)" : : "r"(ti.pos), "r"(from), "r"(&d) : "memory");
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0" : "=f"(len) : "r"(&d) : "$8");
        len = len - ti.r;
        if (best <= 0.0f || len < best) {
            best = len;
            *out = t;
        }
    }
}
}  // namespace n00112df0

// 00112f88 (was src/anon/batch_w260.cpp)
namespace n00112f88 {
struct W260Q { f32 x, y, z, w; } __attribute__((aligned(16)));
// VU0 squared length of the xyz part.
static inline __attribute__((always_inline)) f32 W260LenSq(const W260Q& a)
{
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0" : "=f"(r) : "r"(&a) : "$8", "memory");
    return r;
}
struct W260Col { f32 a[3]; int n; W260Q b; W260Col() : n(0) {} };
struct W260Tg { u8* obj; };
int w260_is_exist(W260Tg*) asm("_ZNK2YS6TARGET8is_existEv");
static inline __attribute__((always_inline)) bool W260Valid(W260Tg* t) { return w260_is_exist(t) && t->obj; }
// 0x0018e698: definition moved into src/anon/unit_0018d050.cpp

W260Q YS__TARGET__get_pos(W260Tg*) asm("YS__TARGET__get_pos");
// vec4_from_arg
int func_0016bba8(u8*, int, int) asm("func_0016bba8");
void YS__COLLISION__set(W260Col*, u8*, int) asm("YS__COLLISION__set");
// Returns the hit collision of target `t` nearest to the target position (for objects
// with flag 2), or 0. Used by allies to aim at a body part (probably).
/*TARGET 00112f88*/
int kn__Friend__target2hitCollision(W260Tg* t) asm("kn__Friend__target2hitCollision");
int kn__Friend__target2hitCollision(W260Tg* t)
{
    int best = 0;
    if (W260Valid(t)) {
        u8* o = t->obj;
        if (((FdObj*)o)->flags_588 & 2) {
            W260Col r;
            f32 bd = 0;
            W260Q tp = YS__TARGET__get_pos(t);  // vec4_from_arg
            int c = 0;
            while ((c = func_0016bba8(o, 2, c)) != 0) {
                YS__COLLISION__set(&r, o, c);
                W260Q d;
                asm volatile("lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)" : : "r"(&tp), "r"(&r.b), "r"(&d) : "memory");
                f32 ds = W260LenSq(d);
                if (!best || ds < bd) { bd = ds; best = c; }
            }
        }
    }
    return best;
}
}  // namespace n00112f88

// 001130b0 (was src/anon/batch_w2351_nsa.cpp)
namespace n001130b0 {
#define QCOPY2040(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct V2040 {
    f32 x, y, z, w;
    V2040() {}
    V2040(const V2040& o) { QCOPY2040(this, &o); }
    V2040& operator=(const V2040& o) { if (this != &o) QCOPY2040(this, &o); return *this; }
    V2040 operator-(const V2040& b) const {
        V2040 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
    V2040 operator+(const V2040& b) const {
        V2040 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
    f32 normalize() {
        f32 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)\n\t.set reorder"
                     : "=f"(r) : "r"(this) : "$8", "memory");
        return r;
    }
    V2040& operator*=(f32 k) {
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(this), "f"(k) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct Q2040 { u8 pad0[12]; s32 f12; V2040 v; };
struct Info2040 { u8 b0; u8 b1; u16 h2; };
struct Res2040 { u8 pad[0x18]; u32 flag : 1; bool isFlag() { return flag; } };
struct Ent2040 { void** vt; };
struct Ctx2040 { u8 pad[8]; void* f8; };
typedef void (*EntFn2040)(Ent2040*, Res2040*);
s32 YS__ATTACK__is_strike(Ctx2040*, Ent2040*) asm("YS__ATTACK__is_strike");
Info2040* kn__Friend__target2hitCollision(Ent2040**) asm("kn__Friend__target2hitCollision");
void YS__COLLISION__set(Q2040*, Ent2040*, Info2040*) asm("YS__COLLISION__set");
f32 obj_get_distance(Q2040*, V2040) asm("obj_get_distance");
Res2040* YS__ATTACK__strike(Ctx2040*, Ent2040*, u16, u8) asm("YS__ATTACK__strike");
void YS__DAMAGE__Free(Res2040*) asm("YS__DAMAGE__Free");
void* YS__OBJ__start_effect_at(void*, s32, V2040*, s32, s32) asm("YS__OBJ__start_effect_at");
V2040* func_001dc648(void*) asm("func_001dc648");
V2040 YS__MATH__VectorToAngle(const V2040&) asm("YS__MATH__VectorToAngle");
void YS__HITMARK__Add(void*) asm("YS__HITMARK__Add");
/*TARGET 001130b0*/
// Moves pos toward the target the query found, then runs the entity's hit callback and,
// for id >= 0, spawns effect id at the new position facing dir.
s32 kn__Friend__strike(V2040* pos, Ent2040** pe, Ctx2040* ctx, s32 id) asm("kn__Friend__strike");
// Moves pos toward the target the query found, then runs the entity's hit callback and,
// for id >= 0, spawns effect id at the new position facing dir.
s32 kn__Friend__strike(V2040* pos, Ent2040** pe, Ctx2040* ctx, s32 id) {
    s32 r = 0;
    Res2040* res = 0;
    Ent2040* e = *pe;
    if (YS__ATTACK__is_strike(ctx, e) != 0) {
        Info2040* info = kn__Friend__target2hitCollision(pe);
        if (info != 0) {
            Q2040 q;
            V2040 p;
            V2040 dir;
            V2040* pp = &p;
            V2040* qv = &q.v;
            q.f12 = 0;
            YS__COLLISION__set(&q, e, info);
            dir = *qv - *pos;
            f32 d = obj_get_distance(&q, *pos);
            dir.normalize();
            dir *= d;
            *pp = *pos + dir;
            pp->w = 1.0f;
            res = YS__ATTACK__strike(ctx, e, info->h2, info->b1);
            if (res != 0 && !res->isFlag()) {
                r = 1;
                ((EntFn2040)e->vt[25])(e, res);
                if (id >= 0 && ctx->f8 != 0) {
                    void* v = YS__OBJ__start_effect_at(ctx->f8, id, pp, 1, 10000);
                    if (v != 0) {
                        *func_001dc648(v) = YS__MATH__VectorToAngle(dir);
                        YS__HITMARK__Add(v);
                    }
                }
            }
        }
    }
    if (res) YS__DAMAGE__Free(res);
    return r;
}
}  // namespace n001130b0

// 001132d8 (was src/anon/auto80_199_queue.cpp)
namespace n001132d8 {
struct Vtbl { u32 f_0; u32 f_4; u32 f_8; };
// Party AI: strikes a target, getting its position from the target's vtable first.
/*TARGET 001132d8*/
void kn__Friend__strikeTarget(u32 a0, u32 a1, u32 a2) asm("_Z24kn__Friend__strikeTargetjjj");
void kn__Friend__strikeTarget(u32 a0, u32 a1, u32 a2) {
    u32 s0 = a1;
    u32 s1 = a0;
    u32 s2 = a2;
    u8 tmp[16];

    u32 vtbl = *(u32*)s0;
    u32 fn = ((Vtbl*)vtbl)->f_8;
    ((void (*)(void*))fn)(tmp);
    kn__Friend__strike(tmp, s1, s0, s2);
}
}  // namespace n001132d8

// 00113338 (was src/anon/batch_w68.cpp)
namespace n00113338 {
typedef unsigned int u128 __attribute__((mode(TI)));
/* ---- 00113338 ---- */
void* func_001050d8(u32) asm("func_001050d8");
void YS__ATTACK__ATTACK_2(void*, u32, u32, u32, u32, s32, u32) asm("YS__ATTACK__ATTACK_2");
s32 kn__Friend__strike(u128*, u32, void*, u32) asm("kn__Friend__strike");
void func_0018f028(void*) asm("func_0018f028");
// Ally: creates an attack at the position and strikes with it.
/*TARGET 00113338*/
s32 kn__Friend__strike_2(u32 a0, u128* a1, u32 a2, u32 a3, u32 a4, u32 a5) asm("kn__Friend__strike_2");
s32 kn__Friend__strike_2(u32 a0, u128* a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    u128 tmp;
    void* o = func_001050d8(208);
    YS__ATTACK__ATTACK_2(o, a0, 0, a3, 0, -1, a4);
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(&tmp), "r"(a1) : "$8", "memory");
    s32 r = kn__Friend__strike(&tmp, a2, o, a5);
    func_0018f028(o);
    return r;
}
}  // namespace n00113338

// 001133f8 (was src/anon/tiny.cpp)
namespace n001133f8 {
/*TARGET 001133f8*/
void kn__Friend__disableFollowEnemy(FdObj* fdObj, u32 a1, u32 a2, u32 a3) asm("_Z30kn__Friend__disableFollowEnemyjjjj");
void kn__Friend__disableFollowEnemy(FdObj* fdObj, u32 a1, u32 a2, u32 a3) {
    u32 t = fdObj->flags;
    t |= 0x1000u;
    fdObj->flags = t;
}
}  // namespace n001133f8

// 00113408 (was src/anon/batch_w1666.cpp)
namespace n00113408 {
/*TARGET 00113408*/
// 0x002be750: definition moved into src/anon/unit_002be020.cpp
void kn__Friend__enableFollowEnemy(u8* p) asm("kn__Friend__enableFollowEnemy");
// 0x002be750: definition moved into src/anon/unit_002be020.cpp
void kn__Friend__enableFollowEnemy(u8* p) { ((FdObj*)p)->flags &= ~0x1000; }
}  // namespace n00113408

// 00113420 (was src/anon/batch_w1666.cpp)
namespace n00113420 {
/*TARGET 00113420*/
void kn__Friend__setFlag20000(u8* p) asm("kn__Friend__setFlag20000");
void kn__Friend__setFlag20000(u8* p) { ((FdObj*)p)->flags |= 0x20000; }
}  // namespace n00113420

// 00113438 (was src/anon/batch_w1667.cpp)
namespace n00113438 {
/*TARGET 00113438*/
void kn__Friend__clearFlag20000(u8* p) asm("kn__Friend__clearFlag20000");
void kn__Friend__clearFlag20000(u8* p) { ((FdObj*)p)->flags &= ~0x20000; }
}  // namespace n00113438

// 00113450 (was src/anon/tiny_auto80.cpp)
namespace n00113450 {
/*TARGET 00113450*/
// 00106108: moved to src/naka/libkn/memoryallocator.cpp

// 00106420: moved to src/naka/libkn/memoryallocator.cpp

void friend_obj_set_warp_point(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z25friend_obj_set_warp_pointjjjj");
// 00106108: moved to src/naka/libkn/memoryallocator.cpp

// 00106420: moved to src/naka/libkn/memoryallocator.cpp

void friend_obj_set_warp_point(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r14, r15;
    r14 = *(u32*)((u32)r5 + (s32)(0));
    r15 = *(u32*)((u32)r14 + (s32)(28));
    r15 = (u32)(r15 | 0x0004u);
    *(u32*)((u32)r14 + (s32)(28)) = r15;
    ((FdObj*)r4)->field_b50 = r5;
    ((FdObj*)r4)->field_b54 = r6;
}
}  // namespace n00113450

// 00113470 (was src/anon/batch_w1878_nsa.cpp)
namespace n00113470 {
// ---- 00113470: static init/destroy for priority 0xffff (two constructors, three empty-dtor array loops).
struct W1878E { u8 v[16]; ~W1878E() {} };
struct W1878H { u8 hdr[16]; W1878E arr[32]; };
void kn_position_buffer_reset_thunk(void*) asm("kn_position_buffer_reset_thunk");
void func_00190128(void*) asm("func_00190128");
extern W1878H kn_friend_warp_points asm("kn_friend_warp_points");
extern W1878E D_00341750[3] asm("D_00341750");
extern W1878E D_00341720[3] asm("D_00341720");
extern u8 friend_leader_target[] asm("friend_leader_target");
// Static init and cleanup for the ally helpers: on init resets the warp point buffer and
// leader target; on cleanup destroys the two 4-entry arrays and the 33 warp points.
/*TARGET 00113470*/
void kn__Friend__static_init_and_destroy(int a, int b) asm("_Z35kn__Friend__static_init_and_destroyii");
void kn__Friend__static_init_and_destroy(int a, int b) {
    if (b == 0xffff && a == 1) kn_position_buffer_reset_thunk(&kn_friend_warp_points);
    if (b == 0xffff && a == 1) func_00190128(friend_leader_target);
    if (b == 0xffff && a == 0) {
        if (D_00341750) {
            W1878E* e = D_00341750 + 3;
            for (;;) { e->~W1878E(); if (e == D_00341750) break; --e; }
        }
    }
    if (b == 0xffff && a == 0) {
        if (D_00341720) {
            W1878E* e = D_00341720 + 3;
            for (;;) { e->~W1878E(); if (e == D_00341720) break; --e; }
        }
    }
    if (b == 0xffff && a == 0) {
        W1878H* h = &kn_friend_warp_points;
        if (h->arr) {
            W1878E* e = h->arr + 32;
            for (;;) { e->~W1878E(); if (e == h->arr) break; --e; }
        }
    }
}
}  // namespace n00113470


// 001135b0: __tcf_0, the atexit destructor of 0x1118a8's two local static vectors (kn_friend_formation_dirs),
// then this file's _GLOBAL__I_ (0x1135e8) and _GLOBAL__D_ (0x113608) stubs.
namespace n001135b0 {
struct E1135b0 { u8 v[16]; ~E1135b0() {} };
extern E1135b0 kn_friend_formation_dirs[2] asm("kn_friend_formation_dirs");
void kn__Friend__static_init_and_destroy(int a, int b) asm("_Z35kn__Friend__static_init_and_destroyii");
// Destroys the 3 entries of the ally data array.
void func_001135b0(void) asm("func_001135b0");
void func_001135b0(void)
{
    if (kn_friend_formation_dirs) {
        E1135b0* e = kn_friend_formation_dirs + 2;
        for (;;) { e->~E1135b0(); if (e == kn_friend_formation_dirs) break; --e; }
    }
}
void kn__Friend__static_init(void) asm("kn__Friend__static_init");
void kn__Friend__static_init(void) { kn__Friend__static_init_and_destroy(1, 0xffff); }
void func_00113608(void) asm("func_00113608");
void func_00113608(void) { kn__Friend__static_init_and_destroy(0, 0xffff); }
}  // namespace n001135b0
