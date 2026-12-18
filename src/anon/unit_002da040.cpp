/*
 * System overview: Hundred Acre Wood minigame, the honey hunt (Hachimitsu).
 * What it does in the game: a Pooh minigame where Sora and Pooh move along a cord/path,
 * combine and separate, collect honey pots and deal with gophers and snowballs; it counts a
 * combo and gives prizes.
 * Main classes: Ti::MGHachimitsu (player matrix, collision, range), Ti::MGHachimitsuPlayer,
 * Ti::MGHachimitsuPo (Pooh), Ti::MGHachimitsuGopher, Ti::MGHachimitsuPod, Ti::MGHachimitsuYukidama
 * (snowball), Ti::MGHachimitsuGimObj; the shared jump-game base Ti::MGJump (combo, move range,
 * prizes), Ti::MGObj, Ti::MiniGame, Ti::Cord (the rope/path curve), Ti::Afp, Ti::Tim2,
 * Ti::MGUnitSeq, Ti::IntervalVoice, Ti::LFlag.
 * Connections: YS::OBJ and YS::MOTION for the actors, Ti::play_voice_rand for voices, the
 * minigame base in src/taito. Its sibling minigames are in unit_002de3c8.cpp.
 */
// Linked unit 0x002da040-0x002dd650 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "../tozawa/cmenu_top.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"
#include "../ti/minigame_accessors.hpp"
#include "../taito/mg_hachimitsu_po.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../taito/mg_jump.hpp"
#include "unit_002da040_structs.hpp"

// 002da040 (was src/anon/batch_w82.cpp)
namespace n002da040 {
// 16-byte vector whose assignment is a 128-bit copy.
struct Vec82 {
    f32 x, y, z, w;
    Vec82& operator=(const Vec82& o)
    {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
Vec82* YS__OBJ__get_pos(u32) asm("YS__OBJ__get_pos");
void func_0017f540(u8*, s32, f32, f32) asm("func_0017f540");
s32 func_001c0cd8(u32) asm("func_001c0cd8");
/*TARGET 002da040*/
// 0x002d2660: definition moved into src/anon/unit_002d2498.cpp

void Ti__MGHachimitsuPlayer__reset(u8* a0) asm("Ti__MGHachimitsuPlayer__reset");
// 0x002d2660: definition moved into src/anon/unit_002d2498.cpp

void Ti__MGHachimitsuPlayer__reset(u8* a0)
{
    s32 i;
    HmPlayer* pl = (HmPlayer*)a0;
    pl->field_c05 = 0;
    pl->field_bfc = 1;
    if (pl->pod) func_0017f540(pl->pod->motion, 0, 0.0f, 0.0f);
    if (pl->po) {
        if (func_001c0cd8((u32)pl->po)) func_0017f540(pl->po->motion, 0, 0.0f, 0.0f);
        else func_0017f540(pl->po->motion, 153, 0.0f, 0.0f);
    }
    func_0017f540(pl->motion, 0, 0.0f, 0.0f);
    for (i = 0; i < 8; i++) ((Vec82*)pl->pos_hist)[i] = *YS__OBJ__get_pos((u32)a0);  // obj_get_attach_or_alt
}
}  // namespace n002da040

// 002da110 (was src/anon/tiny.cpp)
namespace n002da110 {
/*TARGET 002da110*/
// 0x002d8900: definition moved into src/anon/unit_002d6f70.cpp

u32 is_field340_eq14(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z16is_field340_eq14jjjj");
// 0x002d8900: definition moved into src/anon/unit_002d6f70.cpp

u32 is_field340_eq14(u32 a0, u32 a1, u32 a2, u32 a3) {  // is_field340_eq14
    (void)a1;
    (void)a2;
    (void)a3;
    return ((*(u32*)((u32)a0 + (340)) ^ 0x000eu) == 0);
}
}  // namespace n002da110

// 002da120 (was src/anon/batch_w256.cpp)
namespace n002da120 {
struct H2d { u8 p[152]; s32 i152; };
struct R2d { u8 p[28]; f32 f28; };
struct C2d { u8 p[320]; u8 mo[1]; };
struct A2d { u8 p[320]; u8 mo[3056-320]; void* p3056; C2d* p3060; f32 f3064; u8 q[4]; f32 f3072; };
struct M256 { u8 pad[20]; s32 i20; s32 i24; u32 i28; };
s32 mo_push_w256(M256*, s32, f32, f32, void*) asm("_ZN2YS6MOTION4pushEiffPFvPNS_3OBJEE");
// 0x0027afe0: definition moved into src/anon/unit_0027a6d8.cpp


extern H2d* ti_mini_game_current asm("ti_mini_game_current");
void* getgopher_w256(H2d*) asm("_ZN2Ti12MGHachimitsu10get_gopherEv");
s32 isattach_w256(void*) asm("_ZN2YS3OBJ9is_attachEv");
void addcount_w256(s32, s32) asm("_ZN2YS7MISSION8AddCountEii");
R2d* fmat_w256(H2d*) asm("_ZN2kn7FMatrixaSERKS0_");
void f17f488_w256(void*, s32, f32, f32) asm("_Z19YS__MOTION__start_2iiff");
void Ti__MGHachimitsuGopher__separate(void*) asm("Ti__MGHachimitsuGopher__separate");
void Ti__MGHachimitsuPo__separate(void*, f32) asm("Ti__MGHachimitsuPo__separate");
// Honey minigame player hit: drops the held gopher, or loses a point and plays the hit
// motion on the player and Pooh.
/*TARGET 002da120*/
void Ti__MGHachimitsuPlayer__damage(A2d* a) asm("Ti__MGHachimitsuPlayer__damage");
void Ti__MGHachimitsuPlayer__damage(A2d* a) {
  H2d* h = ti_mini_game_current;
  void* g = getgopher_w256(h);
  if (g && isattach_w256(g)) {
    Ti__MGHachimitsuGopher__separate(g);
  } else {
    if (h->i152 == 1) addcount_w256(-1, 0);
    f17f488_w256(a->mo, 14, 0.0f, 0.0f);
    mo_push_w256((M256*)a->mo, 0, 0.0f, 0.0f, 0);
    if (a->p3060) f17f488_w256(a->p3060->mo, 14, 0.0f, 0.0f);
    if (a->p3056 && isattach_w256(a->p3056)) Ti__MGHachimitsuPo__separate(a->p3056, a->f3064);
  }
  a->f3072 = fmat_w256(h)->f28;
}
}  // namespace n002da120

// 002da238 (was src/anon/batch_w2376.cpp)
namespace n002da238 {
// 0x00195360: definition moved into src/anon/unit_00194790.cpp
struct Vec_2da238 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct Info_2da238 { u8 pad[16]; s16 radius; };
struct Obj_2da238 { u8 pad[1344]; Vec_2da238 pos; u8 pad2[3056 - 1344 - 16]; void* target; };
s32 is_attach_2da238(void* o) asm("_ZN2YS3OBJ9is_attachEv");
s32 is_separate_blow_2da238(void* o) asm("_ZN2Ti14MGHachimitsuPo16is_separate_blowEv");
Info_2da238* YS__OBJ__search_collision(void*, s32, s32) asm("YS__OBJ__search_collision");
Vec_2da238* YS__OBJ__get_pos(void*) asm("YS__OBJ__get_pos");
extern s32 ti_mini_game_current asm("ti_mini_game_current");
// VU0 distance between two points.
static inline f32 dist_2da238(const Vec_2da238* a, const Vec_2da238* b) {
    Vec_2da238 d;
    f32 len;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
        : : "r"(&d), "r"(a), "r"(b) : "memory");
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0\n\t.set reorder"
        : "=f"(len) : "r"(&d) : "$8", "memory");
    return len;
}
static inline bool in_reach_2da238(Obj_2da238* self) {
    if (is_attach_2da238(self->target) || is_separate_blow_2da238(self->target)) return false;
    f32 r = YS__OBJ__search_collision(self->target, 5, -1)->radius;
    if (dist_2da238(&self->pos, YS__OBJ__get_pos(self->target)) < r) return true;
    return false;
}
/*TARGET 002da238*/
// True when enabled, the target is free (not attached, not blown apart) and within the target's radius.
s32 Ti__MGHachimitsuPlayer__is_combine_ready(Obj_2da238* self) asm("Ti__MGHachimitsuPlayer__is_combine_ready");
// True when enabled, the target is free (not attached, not blown apart) and within the target's radius.
s32 Ti__MGHachimitsuPlayer__is_combine_ready(Obj_2da238* self) {
    return ti_mini_game_current && self->target && in_reach_2da238(self);
}
}  // namespace n002da238

// 002da308 (was src/anon/batch_w83.cpp)
namespace n002da308 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct Vec4 {
    f32 x, y, z, w;
    Vec4() {}
    Vec4(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }
    Vec4(const Vec4& o) { QCOPY(this, &o); }
    Vec4& operator=(const Vec4& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
// d = a - b (xyzw) via VU0.
static inline void vsub(Vec4* d, const void* a, const void* b) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(d), "r"(a), "r"(b) : "memory");
}
// |v.xyz| via VU0.
static inline f32 vlen(const Vec4* v) {
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\t"
                 "vaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2 $8, $vi22\n\tmtc1 $8, %0"
                 : "=f"(r) : "r"(v) : "$8", "memory");
    return r;
}
// 0x002d89b0: definition moved into src/anon/unit_002d6f70.cpp

extern void* ti_mini_game_current asm("ti_mini_game_current");
void* func_002d9210(void*) asm("func_002d9210");
s32 func_001c0cd8(void*) asm("func_001c0cd8");
HmColl* func_0016bc20c(void*, s32, s32) asm("YS__OBJ__search_collision");
Vec4* func_0016c028b(void*) asm("YS__OBJ__get_pos");
/*TARGET 002da308*/
// Is p within the target's radius?
bool Ti__MGHachimitsuPlayer__is_gopher_ready(u8* p) asm("Ti__MGHachimitsuPlayer__is_gopher_ready");
// Is p within the target's radius?
bool Ti__MGHachimitsuPlayer__is_gopher_ready(u8* p) {
    void* v = func_002d9210(ti_mini_game_current);
    if (!v) return false;
    if (func_001c0cd8(v)) return false;
    u8* pos = p + 1344;
    f32 r = func_0016bc20c(v, 5, -1)->radius;
    Vec4* q = func_0016c028b(v);
    Vec4 d;
    vsub(&d, pos, q);
    return vlen(&d) < r;
}
}  // namespace n002da308

// 002da3d8 (was src/anon/batch_w97.cpp)
namespace n002da3d8 {
// ---- shared VU0 helpers
struct Vq {
    f32 x, y, z, w;
    Vq& operator=(const Vq& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline Vq vsub(const Vq& a, const Vq& b) {
    Vq r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline f32 vlen(const Vq& a) {
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0"
                 : "=f"(r) : "r"(&a) : "$8", "memory");
    return r;
}
// 0x002d4f60: definition moved into src/anon/unit_002d4548.cpp

// ---- 002da3d8
struct Range2da { u8 pad[12]; f32 near; f32 far; };
struct Obj2da { u8 pad[1344]; Vq pos; u8 pad1360[3056 - 1360]; u32 tgt; u8 pad3060[17]; u8 multi; u8 pad3078[154]; Vq pts[8]; };
extern u32 ti_mini_game_current asm("ti_mini_game_current");
s32 is_field340_eq14(Obj2da*) asm("is_field340_eq14");
// is_field340_eq14
s32 func_001c0cd8(u32) asm("func_001c0cd8");
Range2da* func_002d73f0(u32) asm("func_002d73f0");
// Honey hunt minigame: returns 1 if point `p` is within reach (near or far radius) of
// the object or, for multi-point objects, of any of its 8 points.
/*TARGET 002da3d8*/
s32 honey_hunt_point_in_reach(Obj2da* o, const Vq* p) asm("honey_hunt_point_in_reach");
s32 honey_hunt_point_in_reach(Obj2da* o, const Vq* p) {
    s32 r = 0;
    if (is_field340_eq14(o)) return r;
    u32 m = ti_mini_game_current;
    if (!m) return 0;
    f32 rad;
    if (!o->tgt || !func_001c0cd8(o->tgt)) rad = func_002d73f0(m)->near;
    else rad = func_002d73f0(m)->far;
    if (o->multi) {
        for (s32 i = 0; i < 8; i++) {
            Vq d = vsub(o->pts[i], *p);
            r = 0;
            if (vlen(d) <= rad) return 1;
        }
        return r;
    }
    Vq d = vsub(o->pos, *p);
    return vlen(d) <= rad;
}
}  // namespace n002da3d8

// 002da520 (was src/anon/batch_w269.cpp)
namespace n002da520 {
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
struct LM269 {
    LV269 r[4];
    LM269& operator=(const LM269& o) {
        if (this != &o)
            asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                         "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                         : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct LO269 {
    u8 pad[3088];
    LM269 prev;   // 3088
    LM269 cur;    // 3152
    LV269 pts[9]; // 3216.. (pts[1] at 3232)
};
// 0x0029a8e0: definition moved into src/anon/unit_00299920.cpp

void Ti__MGObj__set_matrix_2(LO269*, const LM269*) asm("Ti__MGObj__set_matrix_2");
// Pooh minigame player: sets the new matrix and fills 8 points between the old and new
// positions (for hit checks along the move).
/*TARGET 002da520*/
void Ti__MGHachimitsuPlayer__set_matrix(LO269* a0, const LM269* a1) asm("Ti__MGHachimitsuPlayer__set_matrix");
void Ti__MGHachimitsuPlayer__set_matrix(LO269* a0, const LM269* a1) {
    a0->prev = a0->cur;
    a0->cur = *a1;
    Ti__MGObj__set_matrix_2(a0, a1);
    LV269 a = a0->prev.r[3];
    LV269 b = a0->cur.r[3];
    s32 i;
    s32 n = 8;
    for (i = 1; i <= n; i++) {
        f32 t = (f32)i / (f32)n;
        a0->pts[i] = b * t + a * (1.0f - t);
    }
}
}  // namespace n002da520

// 002da670 (was src/anon/batch_w3777_nsa.cpp)
namespace n002da670 {
struct M2da670 { f32 m[4][4]; } __attribute__((aligned(16)));
struct Pr2da670 { f32 x, w; };
struct O2da670 { u8 pad[3056]; void* pot; u8 pad2[4]; Pr2da670 pos; };
extern void* ti_mini_game_current asm("ti_mini_game_current");
s32 o2da670_is_attach(void*) asm("_ZN2YS3OBJ9is_attachEv");
M2da670 Ti__MGHachimitsu__calc_player_matrix(void*, Pr2da670*, f32) asm("Ti__MGHachimitsu__calc_player_matrix");
void Ti__MGHachimitsuPlayer__set_matrix(O2da670*, const M2da670&) asm("Ti__MGHachimitsuPlayer__set_matrix");
f32 Ti__MGHachimitsuPo__get_horizontal_pos(void*) asm("Ti__MGHachimitsuPo__get_horizontal_pos");
void Ti__MGHachimitsu__get_horizontal_range(void*, f32*, f32*) asm("Ti__MGHachimitsu__get_horizontal_range");
bool o2da670_is_separate_blow(void*) asm("_ZN2Ti14MGHachimitsuPo16is_separate_blowEv");
f32 o2da670_get_vertical_pos(void*) asm("_ZN2Ti14MGHachimitsuPo16get_vertical_posEv");
void Ti__MGHachimitsuPo__set_matrix(void*, const M2da670&) asm("Ti__MGHachimitsuPo__set_matrix");
// Clamp p into [lo, hi].
static inline __attribute__((always_inline)) void Clamp2da670(Pr2da670& p, const f32& lo, const f32& hi)
{
    if (p.x < lo) p.x = lo;
    if (hi < p.x) p.x = hi;
}
// Clamp a, then push b out so the two stay at least a.w + b.w apart.
static inline __attribute__((always_inline)) void Fix2da670(Pr2da670& a, Pr2da670& b, const f32& lo, const f32& hi)
{
    if (a.x < lo) a.x = lo;
    if (hi < a.x) a.x = hi;
    f32 w = a.w + b.w;
    if (a.x < b.x) {
        if (b.x < a.x + w) b.x = a.x + w;
    }
    if (b.x < a.x) {
        if (a.x < b.x + w) b.x = a.x - w;
    }
}
// Places the player in the honey hunt next to Pooh: when attached to the pot, works out
// the horizontal position from Pooh's position, clamps it to the allowed range and sets
// the player matrix.
/*TARGET 002da670*/
void Ti__MGHachimitsuPlayer__decide_pos_with_pooh(O2da670* o) asm("Ti__MGHachimitsuPlayer__decide_pos_with_pooh");
void Ti__MGHachimitsuPlayer__decide_pos_with_pooh(O2da670* o)
{
    void* g = ti_mini_game_current;
    if (!g) return;
    if (!o->pot || o2da670_is_attach(o->pot)) {
        Ti__MGHachimitsuPlayer__set_matrix(o, Ti__MGHachimitsu__calc_player_matrix(g, &o->pos, 0.0f));
        return;
    }
    Pr2da670 pr[2];
    pr[0].x = o->pos.x;
    pr[0].w = 40.0f;
    pr[1].x = Ti__MGHachimitsuPo__get_horizontal_pos(o->pot);
    pr[1].w = 30.0f;
    f32 lo, hi;
    Ti__MGHachimitsu__get_horizontal_range(g, &lo, &hi);
    bool ns = !o2da670_is_separate_blow(o->pot);
    if (ns) {
        Fix2da670(pr[0], pr[1], lo, hi);
        Fix2da670(pr[1], pr[0], lo, hi);
    } else {
        for (s32 i = 0; i < 2; i++) Clamp2da670(pr[i], lo, hi);
    }
    {
    const M2da670& m0 = Ti__MGHachimitsu__calc_player_matrix(g, &pr[0], 0.0f);
    Ti__MGHachimitsuPlayer__set_matrix(o, m0);
    }
    const M2da670& m1 = Ti__MGHachimitsu__calc_player_matrix(g, &pr[1], o2da670_get_vertical_pos(o->pot));
    Ti__MGHachimitsuPo__set_matrix(o->pot, m1);
}
}  // namespace n002da670

// 002da8f0 (was src/anon/auto80_199_queue.cpp)
namespace n002da8f0 {
/*TARGET 002da8f0*/
// 0x002d7630: definition moved into src/anon/unit_002d6f70.cpp

void func_002da8f0(u32 a0, u32 a1) asm("_Z13func_002da8f0jj");
// 0x002d7630: definition moved into src/anon/unit_002d6f70.cpp

void func_002da8f0(u32 hmPlayer, u32 a1) {
    HmPlayer* s0 = (HmPlayer*)hmPlayer;
    u32 s1 = a1;
    u32 t7 = (u32)((HmPlayer*)hmPlayer)->pod;
    if (t7 != 0) {
        Ti__MGHachimitsuPod__set_run_effect(t7);
    }
    t7 = (u32)s0->po;
    if (t7 != 0) {
        Ti__MGHachimitsuPo__set_run_effect(t7, s1);
    }
}
}  // namespace n002da8f0

// 002da958 (was src/anon/batch_wcx.cpp)
namespace n002da958 {
s32 func_001c0cd8(u8*) asm("func_001c0cd8");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");
void YS__MOTION__capture(u8*, u8*, s32, f32) asm("YS__MOTION__capture");
// Honey minigame player: starts the special motion on the pod and Pooh objects.
/*TARGET 002da958*/
void Ti__MGHachimitsuPlayer__start_special_motion(u8* p) asm("Ti__MGHachimitsuPlayer__start_special_motion");
void Ti__MGHachimitsuPlayer__start_special_motion(u8* p)
{
    HmPlayer* pl = (HmPlayer*)p;
    if (pl->pod) YS__MOTION__start_2(pl->pod->motion, 173, 8.0f, 0.0f);
    u8* o = (u8*)pl->po;
    if (!o) return;
    if (func_001c0cd8(o)) YS__MOTION__start_2(pl->po->motion, 173, 8.0f, 0.0f);
    YS__MOTION__capture(pl->po->motion, p, 254, 8.0f);
}
}  // namespace n002da958

// 002daa00 (was src/anon/batch_w1749.cpp)
namespace n002daa00 {
// 00292af0: moved to src/anon/unit_00292998.cpp

struct O2da { u8 pad[0xbf4]; s32 p; };
s32 YS__OBJ__get_pos(s32) asm("YS__OBJ__get_pos");
void sound_create_se_at_pos(s32, s32) asm("sound_create_se_at_pos");
// Plays a minigame sound effect at the position of the player's pot object, when it exists.
/*TARGET 002daa00*/
void Ti__MGHachimitsuPlayer__player_pod_se(O2da* o, u32 a) asm("Ti__MGHachimitsuPlayer__player_pod_se");
void Ti__MGHachimitsuPlayer__player_pod_se(O2da* o, u32 a)
{
    if (o->p) {
        a += 0x56ab8;
        sound_create_se_at_pos(a, YS__OBJ__get_pos(o->p));
    }
}
}  // namespace n002daa00

// 002daa50 (was src/anon/batch_w29.cpp)
namespace n002daa50 {
void obj_init_field1416_bit800(u32*, u32, u32, u32) asm("obj_init_field1416_bit800");
// obj_init_field1416_bit800
void Ti__LFlag__set(void*, u32, u32) asm("Ti__LFlag__set");
extern u8 ti_mg_hachimitsu_gim_obj_vtable[] asm("ti_mg_hachimitsu_gim_obj_vtable");
/*TARGET 002daa50*/
// 0x002d28f8: definition moved into src/anon/unit_002d2498.cpp

void Ti__MGHachimitsuGimObj__MGHachimitsuGimObj_2(u32* p, u32 a, u32 b) asm("Ti__MGHachimitsuGimObj__MGHachimitsuGimObj_2");
// 0x002d28f8: definition moved into src/anon/unit_002d2498.cpp

void Ti__MGHachimitsuGimObj__MGHachimitsuGimObj_2(u32* p, u32 a, u32 b) {
    obj_init_field1416_bit800(p, a, 3, b);  // obj_init_field1416_bit800
    *(void**)p = ti_mg_hachimitsu_gim_obj_vtable;
    Ti__LFlag__set((u8*)p + 2800, 1, 0);
}
}  // namespace n002daa50

// 002daa98 (was src/anon/batch_w30.cpp)
namespace n002daa98 {
void obj_init_field1416_bit800(void*, u32, u32, u32) asm("obj_init_field1416_bit800");
// obj_init_field1416_bit800
extern u8 ti_mg_hachimitsu_gim_obj_vtable[] asm("ti_mg_hachimitsu_gim_obj_vtable");
void Ti__LFlag__set(void*, u32, u32) asm("Ti__LFlag__set");
/*TARGET 002daa98*/
// 0x002d1270: definition moved into src/anon/unit_002cf260.cpp

void Ti__MGHachimitsuGimObj__MGHachimitsuGimObj(u8* p, u32 a, u32 b) asm("Ti__MGHachimitsuGimObj__MGHachimitsuGimObj");
// 0x002d1270: definition moved into src/anon/unit_002cf260.cpp

void Ti__MGHachimitsuGimObj__MGHachimitsuGimObj(u8* p, u32 a, u32 b) {
    obj_init_field1416_bit800(p, a, 3, b);  // obj_init_field1416_bit800
    *(void**)p = ti_mg_hachimitsu_gim_obj_vtable;
    Ti__LFlag__set(p + 2800, 1, 0);
}
}  // namespace n002daa98

// 002daae0 (was never written: gap function)
// shared by the functions below (was copied into each namespace)
struct V;
struct Z;
struct B;
struct W2040Ent;
struct W2040Obj;
struct V { f32 x, y, z, w; } __attribute__((aligned(16)));
struct Z { f32 x, y, z, w; void Zero() { asm volatile("vsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(this) : "memory"); } } __attribute__((aligned(16)));
struct B { u8 pad[0x8078]; f32 mn[3]; f32 mx[3]; };
struct W2040Ent { u32 a; u32 b; s32 v; };
struct W2040Obj {
    u8* vt;
    u8 pad04[0x58];
    s32 f5c;
    s32 f60;
    f32 f64, f68, f6c;
    s32 f70;
    s32 f74[3];
    s32 f80;
    u8 pad84[0x100 - 0x84];
    u8 m100[0x7e20 - 0x100];
    u8 m7e20[0x8060 - 0x7e20];
    u8 f8060;
    u8 pad8061[3];
    s32 f8064;
    u8 pad8068[0x10];
    u8 m8078[0x10];
};

namespace n002daae0 {
extern u8 ti_mg_hachimitsu_gim_obj_vtable asm("ti_mg_hachimitsu_gim_obj_vtable");
extern u8* ti_mini_game_current asm("ti_mini_game_current");
extern u8 D_00362690[] asm("D_00362690");
u32 Ti__MGObj__dtor_2(u32, u32, u32, u32) asm("_Z17Ti__MGObj__dtor_2jjjj");
void func_002d00a0(u8*) asm("func_002d00a0");
void func_0016bd60(u8*, s32) asm("func_0016bd60");
void YS__OBJ__set_xyzrot(u8*, V*) asm("YS__OBJ__set_xyzrot");
s32 func_002cf270(u8*, s32) asm("func_002cf270");
void func_002cf2b0(u8*, s32) asm("func_002cf2b0");
void YS__OBJ__start_pax(u8*, s32, s32, s32, s32) asm("YS__OBJ__start_pax");
void Ti__MGObj___OVR_leave_req(u8*) asm("Ti__MGObj___OVR_leave_req");
void YS__OBJ__fly(u8*, V*, f32) asm("YS__OBJ__fly");
void Ti__MGHachimitsuGopher__set_field476(u8*, u8*) asm("Ti__MGHachimitsuGopher__set_field476");
void Ti__play_voice_rand(u8*, s32, u8*, f32) asm("Ti__play_voice_rand");
s32 YS__OBJ__is_exist(u8*) asm("YS__OBJ__is_exist");
s32 func_001c0cd8(u8*) asm("func_001c0cd8");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");

// Honey minigame object destructor body: puts back its vtable and runs the base
// destructor.
u32 func_002daae0(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_002daae0");
u32 func_002daae0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&ti_mg_hachimitsu_gim_obj_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r15;
    u32 (*fp_call4_002cff98)(u32, u32, u32, u32) = Ti__MGObj__dtor_2;
    r2 = fp_call4_002cff98(r4, r5, r6, r7);
    return r2;
}
}  // namespace n002daae0

// 002dab08 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n002dab08 {
u32 Ti__MGObj__dtor_2(u32, u32, u32, u32) asm("_Z17Ti__MGObj__dtor_2jjjj");
extern u8 ti_mg_hachimitsu_gim_obj_vtable asm("ti_mg_hachimitsu_gim_obj_vtable");
/*TARGET 002dab08*/
// 0x002d73f0: definition moved into src/anon/unit_002d6f70.cpp

u32 Ti__MGHachimitsuGimObj__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z28Ti__MGHachimitsuGimObj__dtorjjjj");
// 0x002d73f0: definition moved into src/anon/unit_002d6f70.cpp

u32 Ti__MGHachimitsuGimObj__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&ti_mg_hachimitsu_gim_obj_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r15;
    u32 (*fp_call4_002cff98)(u32, u32, u32, u32) = Ti__MGObj__dtor_2;
    r2 = fp_call4_002cff98(r4, r5, r6, r7);
    return r2;
}
}  // namespace n002dab08

// 002dab30 (was src/anon/batch_w21.cpp)
namespace n002dab30 {
void func_00105110(void*) asm("func_00105110");
void Ti__MGObj__dtor_2(void*) asm("Ti__MGObj__dtor_2");
extern u32 ti_mg_hachimitsu_gim_obj_vtable asm("ti_mg_hachimitsu_gim_obj_vtable");
/*TARGET 002dab30*/
// 0x002a92a0: definition moved into src/anon/unit_002a92a0.cpp

void Ti__MGHachimitsuGimObj__dtor_delete(void** p) asm("Ti__MGHachimitsuGimObj__dtor_delete");
// 0x002a92a0: definition moved into src/anon/unit_002a92a0.cpp

void Ti__MGHachimitsuGimObj__dtor_delete(void** p) {
    *p = &ti_mg_hachimitsu_gim_obj_vtable;
    Ti__MGObj__dtor_2(p);
    func_00105110(p);
}
}  // namespace n002dab30

// 002dab68 (was never written: gap function)
namespace n002dab68 {
extern u8 ti_mg_hachimitsu_gim_obj_vtable asm("ti_mg_hachimitsu_gim_obj_vtable");
extern u8* ti_mini_game_current asm("ti_mini_game_current");
extern u8 D_00362690[] asm("D_00362690");
u32 Ti__MGObj__dtor_2(u32, u32, u32, u32) asm("_Z17Ti__MGObj__dtor_2jjjj");
void func_002d00a0(u8*) asm("func_002d00a0");
void func_0016bd60(u8*, s32) asm("func_0016bd60");
void YS__OBJ__set_xyzrot(u8*, V*) asm("YS__OBJ__set_xyzrot");
s32 func_002cf270(u8*, s32) asm("func_002cf270");
void func_002cf2b0(u8*, s32) asm("func_002cf2b0");
void YS__OBJ__start_pax(u8*, s32, s32, s32, s32) asm("YS__OBJ__start_pax");
void Ti__MGObj___OVR_leave_req(u8*) asm("Ti__MGObj___OVR_leave_req");
void YS__OBJ__fly(u8*, V*, f32) asm("YS__OBJ__fly");
void Ti__MGHachimitsuGopher__set_field476(u8*, u8*) asm("Ti__MGHachimitsuGopher__set_field476");
void Ti__play_voice_rand(u8*, s32, u8*, f32) asm("Ti__play_voice_rand");
s32 YS__OBJ__is_exist(u8*) asm("YS__OBJ__is_exist");
s32 func_001c0cd8(u8*) asm("func_001c0cd8");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");

// Hunny pot object setup: runs the base setup and copies its rotation from the minigame
// entry.
void func_002dab68(u8* p) asm("func_002dab68");
void func_002dab68(u8* p) {
    func_002d00a0(p);
    func_0016bd60(p, 3);
    HmEntry* t = ((HmObj*)p)->mg_entry;
    if (t) {
        f32 a = t->rot[0], b = t->rot[1], c = t->rot[2];
        V v;
        v.x = a; v.y = -b; v.z = -c;
        v.w = 0.0f;
        YS__OBJ__set_xyzrot(p, &v);
    }
}
}  // namespace n002dab68

// 002dabd0 (was src/anon/tiny.cpp)
namespace n002dabd0 {
void YS__OBJ___OVR_exec(void*) asm("_Z18YS__OBJ___OVR_execPv");
/*TARGET 002dabd0*/
// 0x002bd5c8: definition moved into src/anon/unit_002bc978.cpp
void YS__OBJ__VTABLE_MGHachimitsuGimObj__exec(BD_VALUE* bd) asm("_Z40YS__OBJ__VTABLE_MGHachimitsuGimObj__execP8BD_VALUE");
// 0x002bd5c8: definition moved into src/anon/unit_002bc978.cpp
void YS__OBJ__VTABLE_MGHachimitsuGimObj__exec(BD_VALUE* bd) { YS__OBJ___OVR_exec(bd); }
}  // namespace n002dabd0

// 002dabe8 (was never written: gap function)
namespace n002dabe8 {
extern u8 ti_mg_hachimitsu_gim_obj_vtable asm("ti_mg_hachimitsu_gim_obj_vtable");
extern u8* ti_mini_game_current asm("ti_mini_game_current");
extern u8 D_00362690[] asm("D_00362690");
u32 Ti__MGObj__dtor_2(u32, u32, u32, u32) asm("_Z17Ti__MGObj__dtor_2jjjj");
void func_002d00a0(u8*) asm("func_002d00a0");
void func_0016bd60(u8*, s32) asm("func_0016bd60");
void YS__OBJ__set_xyzrot(u8*, V*) asm("YS__OBJ__set_xyzrot");
s32 func_002cf270(u8*, s32) asm("func_002cf270");
void func_002cf2b0(u8*, s32) asm("func_002cf2b0");
void YS__OBJ__start_pax(u8*, s32, s32, s32, s32) asm("YS__OBJ__start_pax");
void Ti__MGObj___OVR_leave_req(u8*) asm("Ti__MGObj___OVR_leave_req");
void YS__OBJ__fly(u8*, V*, f32) asm("YS__OBJ__fly");
void Ti__MGHachimitsuGopher__set_field476(u8*, u8*) asm("Ti__MGHachimitsuGopher__set_field476");
void Ti__play_voice_rand(u8*, s32, u8*, f32) asm("Ti__play_voice_rand");
s32 YS__OBJ__is_exist(u8*) asm("YS__OBJ__is_exist");
s32 func_001c0cd8(u8*) asm("func_001c0cd8");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");

// Removes a honey minigame object: requests its leave, first playing an effect and clearing flag
// 256 when that flag is set.
void func_002dabe8(u8* p) asm("func_002dabe8");
void func_002dabe8(u8* p) {
    u8* q = p + 2800;
    if (func_002cf270(q, 256)) {
        func_002cf2b0(q, 256);
        YS__OBJ__start_pax(p, 0, 1, 0, 0);
    }
    Ti__MGObj___OVR_leave_req(p);
}
}  // namespace n002dabe8

// 002dac50 (was src/anon/batch_w31.cpp)
namespace n002dac50 {
void obj_init_field1416_bit800(void*, u32, int, u32) asm("obj_init_field1416_bit800");
// obj_init_field1416_bit800
extern void* ti_mg_hachimitsu_gopher_vtable[] asm("ti_mg_hachimitsu_gopher_vtable");
void Ti__LFlag__set(void*, int, int) asm("Ti__LFlag__set");
/*TARGET 002dac50*/
// 0x002d4828: definition moved into src/anon/unit_002d4548.cpp

void Ti__MGHachimitsuGopher__MGHachimitsuGopher_2(u8* p, u32 a, u32 b) asm("Ti__MGHachimitsuGopher__MGHachimitsuGopher_2");
// 0x002d4828: definition moved into src/anon/unit_002d4548.cpp

void Ti__MGHachimitsuGopher__MGHachimitsuGopher_2(u8* p, u32 a, u32 b) {
    obj_init_field1416_bit800(p, a, 3, b);  // obj_init_field1416_bit800
    HmGopher* g = (HmGopher*)p;
    g->balloon = 0;
    g->active = 0;
    *(void***)p = ti_mg_hachimitsu_gopher_vtable;
    g->field_b1c = 0;
    Ti__LFlag__set(g->lflag, 1, 0);
}
}  // namespace n002dac50

// 002daca0 (was src/anon/batch_w32.cpp)
namespace n002daca0 {
void obj_init_field1416_bit800(void*, void*, s32, void*) asm("obj_init_field1416_bit800");
// obj_init_field1416_bit800
extern u8 ti_mg_hachimitsu_gopher_vtable[] asm("ti_mg_hachimitsu_gopher_vtable");
void Ti__LFlag__set(void*, s32, s32) asm("Ti__LFlag__set");
/*TARGET 002daca0*/
// 0x002d5e10: definition moved into src/anon/unit_002d4548.cpp

void Ti__MGHachimitsuGopher__MGHachimitsuGopher(u8* p, void* b, void* c) asm("Ti__MGHachimitsuGopher__MGHachimitsuGopher");
// 0x002d5e10: definition moved into src/anon/unit_002d4548.cpp

void Ti__MGHachimitsuGopher__MGHachimitsuGopher(u8* p, void* b, void* c) {
    obj_init_field1416_bit800(p, b, 3, c);  // obj_init_field1416_bit800
    HmGopher* g = (HmGopher*)p;
    g->balloon = 0;
    g->active = 0;
    *(void**)p = ti_mg_hachimitsu_gopher_vtable;
    g->field_b1c = 0;
    Ti__LFlag__set(g->lflag, 1, 0);
}
}  // namespace n002daca0

// 002dacf0 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n002dacf0 {
u32 Ti__MGObj__dtor_2(u32, u32, u32, u32) asm("_Z17Ti__MGObj__dtor_2jjjj");
extern u8 ti_mg_hachimitsu_gopher_vtable asm("ti_mg_hachimitsu_gopher_vtable");
// Gopher destructor body: puts back its vtable and runs the base destructor.
/*TARGET 002dacf0*/
u32 Ti__MGHachimitsuGopher__dtor_2(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z30Ti__MGHachimitsuGopher__dtor_2jjjj");
u32 Ti__MGHachimitsuGopher__dtor_2(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&ti_mg_hachimitsu_gopher_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r15;
    u32 (*fp_call4_002cff98)(u32, u32, u32, u32) = Ti__MGObj__dtor_2;
    r2 = fp_call4_002cff98(r4, r5, r6, r7);
    return r2;
}
}  // namespace n002dacf0

// 002dad18 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n002dad18 {
u32 Ti__MGObj__dtor_2(u32, u32, u32, u32) asm("_Z17Ti__MGObj__dtor_2jjjj");
extern u8 ti_mg_hachimitsu_gopher_vtable asm("ti_mg_hachimitsu_gopher_vtable");
// Gopher destructor body: puts back its vtable and runs the base destructor.
/*TARGET 002dad18*/
u32 Ti__MGHachimitsuGopher__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z28Ti__MGHachimitsuGopher__dtorjjjj");
u32 Ti__MGHachimitsuGopher__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&ti_mg_hachimitsu_gopher_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r15;
    u32 (*fp_call4_002cff98)(u32, u32, u32, u32) = Ti__MGObj__dtor_2;
    r2 = fp_call4_002cff98(r4, r5, r6, r7);
    return r2;
}
}  // namespace n002dad18

// 002dad40 (was src/anon/batch_w22.cpp)
namespace n002dad40 {
void func_00105110(void*) asm("func_00105110");
// 0x002bca10: definition moved into src/anon/unit_002bc978.cpp

// --- 002dad40
extern u32 ti_mg_hachimitsu_gopher_vtable asm("ti_mg_hachimitsu_gopher_vtable");
void Ti__MGObj__dtor_2(void*) asm("Ti__MGObj__dtor_2");
// Gopher object deleting destructor: runs the base destructor and frees the memory.
/*TARGET 002dad40*/
void Ti__MGHachimitsuGopher__dtor_delete(void** p) asm("Ti__MGHachimitsuGopher__dtor_delete");
void Ti__MGHachimitsuGopher__dtor_delete(void** p) {
    *p = &ti_mg_hachimitsu_gopher_vtable;
    Ti__MGObj__dtor_2(p);
    func_00105110(p);
}
}  // namespace n002dad40

// 002dad78 (was never written: gap function)
namespace n002dad78 {
extern u8 ti_mg_hachimitsu_gim_obj_vtable asm("ti_mg_hachimitsu_gim_obj_vtable");
extern u8* ti_mini_game_current asm("ti_mini_game_current");
extern u8 D_00362690[] asm("D_00362690");
u32 Ti__MGObj__dtor_2(u32, u32, u32, u32) asm("_Z17Ti__MGObj__dtor_2jjjj");
void func_002d00a0(u8*) asm("func_002d00a0");
void func_0016bd60(u8*, s32) asm("func_0016bd60");
void YS__OBJ__set_xyzrot(u8*, V*) asm("YS__OBJ__set_xyzrot");
s32 func_002cf270(u8*, s32) asm("func_002cf270");
void func_002cf2b0(u8*, s32) asm("func_002cf2b0");
void YS__OBJ__start_pax(u8*, s32, s32, s32, s32) asm("YS__OBJ__start_pax");
void Ti__MGObj___OVR_leave_req(u8*) asm("Ti__MGObj___OVR_leave_req");
void YS__OBJ__fly(u8*, V*, f32) asm("YS__OBJ__fly");
void Ti__MGHachimitsuGopher__set_field476(u8*, u8*) asm("Ti__MGHachimitsuGopher__set_field476");
void Ti__play_voice_rand(u8*, s32, u8*, f32) asm("Ti__play_voice_rand");
s32 YS__OBJ__is_exist(u8*) asm("YS__OBJ__is_exist");
s32 func_001c0cd8(u8*) asm("func_001c0cd8");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");

// Honey minigame gopher appear: stops it, sets its rotation from its minigame entry,
// tells the minigame and plays a random voice line.
void func_002dad78(u8* p) asm("func_002dad78");
void func_002dad78(u8* p) {
    func_002d00a0(p);
    V v;
    v.w = v.z = v.y = v.x = 0.0f;
    YS__OBJ__fly(p, &v, v.x);
    HmEntry* t = ((HmObj*)p)->mg_entry;
    if (t) {
        f32 a = t->rot[0], b = t->rot[1], c = t->rot[2];
        v.x = a; v.y = -b; v.z = -c;
        v.w = 0.0f;
        YS__OBJ__set_xyzrot(p, &v);
    }
    if (ti_mini_game_current) Ti__MGHachimitsuGopher__set_field476(ti_mini_game_current, p);
    Ti__play_voice_rand(p, 4, D_00362690, 1.0f);
}
}  // namespace n002dad78

// 002dae38 (was src/anon/batch_wcx.cpp)
namespace n002dae38 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
extern u8* ys_player asm("ys_player");
extern u8 D_00362698[] asm("D_00362698");
void YS__OBJ__attach(u8*, u8*, s32, s32) asm("YS__OBJ__attach");
void func_002cf2b0(u8*, s32) asm("func_002cf2b0");
void func_0016ace0(u8*, V4*) asm("func_0016ace0");
void YS__OBJ__set_xyzrot(u8*, V4*) asm("YS__OBJ__set_xyzrot");
s32 Ti__play_voice_rand(u8*, s32, u8*, f32) asm("Ti__play_voice_rand");
// Pooh minigame gopher joins Sora: attaches to him 70 units behind and plays a random
// voice.
/*TARGET 002dae38*/
void Ti__MGHachimitsuGopher__combine(u8* p) asm("Ti__MGHachimitsuGopher__combine");
void Ti__MGHachimitsuGopher__combine(u8* p)
{
    f32 z = 0.0f;
    YS__OBJ__attach(p, ys_player, 16384, 0);
    func_002cf2b0(p + 2800, 1);
    V4 v;
    v.x = z; v.y = z; v.w = z; v.z = -70.0f;
    func_0016ace0(p, &v);
    v.w = v.z = v.y = v.x = z;
    YS__OBJ__set_xyzrot(p, &v);
    Ti__play_voice_rand(p, 2, D_00362698, 1.0f);
}
}  // namespace n002dae38

// 002daee8 (was src/anon/batch_w79.cpp)
namespace n002daee8 {
typedef void (*VF0)(void*);
void func_00187750(void*) asm("func_00187750");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
f32 fabsf(f32) asm("fabsf");
/*TARGET 002daee8*/
// 0x002d60e8: definition moved into src/anon/unit_002d4548.cpp

void Ti__MGHachimitsuGopher___OVR_pre_exec(u8* p) asm("Ti__MGHachimitsuGopher___OVR_pre_exec");
// 0x002d60e8: definition moved into src/anon/unit_002d4548.cpp

void Ti__MGHachimitsuGopher___OVR_pre_exec(u8* p) {
    f32 v;
    func_00187750(p);
    HmGopher* g = (HmGopher*)p;
    if (g->active == 0) return;
    g->ofs[0] += g->vel[0] * dk_vsync_func_frame_time;
    g->ofs[1] += g->vel[1] * dk_vsync_func_frame_time;
    v = g->vel[1] - dk_vsync_func_frame_time * 0.16666666f;
    g->vel[1] = v;
    if (v < 0.0f) {
        if (fabsf(g->ofs[1] < 0.1f ? 1.0f : 0.0f) == 0.0f) return;
        g->active = 0;
        (*(VF0*)(*(u8**)p + 32))(p);
        asm volatile("vsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(g->ofs) : "memory");
    }
}
}  // namespace n002daee8

// 002dafd0 (was src/anon/batch_w1576.cpp)
namespace n002dafd0 {
#define QCP(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
#define QCP4(d, s) asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)" : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory")
struct QV {
    f32 x, y, z, w;
    QV() {}
    QV(const QV& o) { QCP(this, &o); }
    QV& operator=(const QV& o) { if (this != &o) QCP(this, &o); return *this; }
    QV operator+(const QV& b) const {
        QV o;
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&o), "r"(this), "r"(&b) : "memory");
        return o;
    }
} __attribute__((aligned(16)));
struct QM {
    QV r[4];
    QM() {}
    QM(const QM& o) { QCP4(this, &o); }
    QV operator*(const QV& v) const {
        QV o;
        asm volatile("lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)" : : "r"(&o), "r"(this), "r"(&v) : "memory");
        return o;
    }
} __attribute__((aligned(16)));
// 0x0025bbe0: definition moved into src/anon/unit_002588e8.cpp

extern u8* ti_mini_game_current asm("ti_mini_game_current");
void YS__OBJ___OVR_exec(void) asm("YS__OBJ___OVR_exec");
QM* Ti__MGHachimitsu__get_current_center_matrix(u8*) asm("Ti__MGHachimitsu__get_current_center_matrix");
void Ti__MGObj__set_matrix_2(u8*, QM*) asm("Ti__MGObj__set_matrix_2");
void fmatrix_set_identity(QM*) asm("fmatrix_set_identity");
void func_0011b7b0(QM*, u8*) asm("func_0011b7b0");
void func_0016ace0(u8*, QV*) asm("func_0016ace0");
void YS__OBJ__set_xyzrot(u8*, u8*) asm("YS__OBJ__set_xyzrot");
void Ti__MGHachimitsu__calc_player_matrix(f32, QM*, u8*, u8*) asm("Ti__MGHachimitsu__calc_player_matrix");
void Ti__MGObj__set_matrix(u8*, QM*) asm("Ti__MGObj__set_matrix");
// Exec step of the gopher object in the honey minigame: places it on the current course
// centre with its offset and rotation.
/*TARGET 002dafd0*/
void Ti__MGHachimitsuGopher___OVR_exec(u8* o) asm("Ti__MGHachimitsuGopher___OVR_exec");
void Ti__MGHachimitsuGopher___OVR_exec(u8* o) {
    YS__OBJ___OVR_exec();
    HmGopher* go = (HmGopher*)o;
    if (go->active == 0) return;
    u8* g = ti_mini_game_current;
    if (go->field_b1c == 0) {
        QM m;
        QM* src = Ti__MGHachimitsu__get_current_center_matrix(g);
        QV* tp = &m.r[3];
        QCP4(&m, src);
        QV v;
        v.x = go->base[0] + go->ofs[0];
        v.y = go->base[1] - go->ofs[1];
        v.z = go->base[2];
        v.w = 1.0f;
        QV t = m * v;
        t.w = 1.0f;
        *tp = t;
        Ti__MGObj__set_matrix_2(o, &m);
    } else {
        QM m;
        fmatrix_set_identity(&m);
        func_0011b7b0(&m, (u8*)go->rot);
        *(s32*)&go->ofs[3] = 0;
        QV v = m * *(QV*)go->ofs + *(QV*)go->base;
        func_0016ace0(o, &v);
        YS__OBJ__set_xyzrot(o, (u8*)go->rot);
        QM x;
        Ti__MGHachimitsu__calc_player_matrix(-go->ofs[1], &x, g, (u8*)go->ofs);
        Ti__MGObj__set_matrix(o, &x);
    }
}
}  // namespace n002dafd0

// 002db188 (was never written: gap function)
namespace n002db188 {
extern u8 ti_mg_hachimitsu_gim_obj_vtable asm("ti_mg_hachimitsu_gim_obj_vtable");
extern u8* ti_mini_game_current asm("ti_mini_game_current");
extern u8 D_00362690[] asm("D_00362690");
u32 Ti__MGObj__dtor_2(u32, u32, u32, u32) asm("_Z17Ti__MGObj__dtor_2jjjj");
void func_002d00a0(u8*) asm("func_002d00a0");
void func_0016bd60(u8*, s32) asm("func_0016bd60");
void YS__OBJ__set_xyzrot(u8*, V*) asm("YS__OBJ__set_xyzrot");
s32 func_002cf270(u8*, s32) asm("func_002cf270");
void func_002cf2b0(u8*, s32) asm("func_002cf2b0");
void YS__OBJ__start_pax(u8*, s32, s32, s32, s32) asm("YS__OBJ__start_pax");
void Ti__MGObj___OVR_leave_req(u8*) asm("Ti__MGObj___OVR_leave_req");
void YS__OBJ__fly(u8*, V*, f32) asm("YS__OBJ__fly");
void Ti__MGHachimitsuGopher__set_field476(u8*, u8*) asm("Ti__MGHachimitsuGopher__set_field476");
void Ti__play_voice_rand(u8*, s32, u8*, f32) asm("Ti__play_voice_rand");
s32 YS__OBJ__is_exist(u8*) asm("YS__OBJ__is_exist");
s32 func_001c0cd8(u8*) asm("func_001c0cd8");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");

// Honey minigame gopher leave: removes its balloon and runs the base leave.
void func_002db188(u8* p) asm("func_002db188");
void func_002db188(u8* p) {
    HmGopher* g = (HmGopher*)p;
    if (g->balloon && YS__OBJ__is_exist(g->balloon) && func_001c0cd8(g->balloon)) {
        u8* o = g->balloon;
        (*(void (**)(u8*))(*(u8**)o + 32))(o);
    }
    if (ti_mini_game_current) Ti__MGHachimitsuGopher__set_field476(ti_mini_game_current, 0);
    Ti__MGObj___OVR_leave_req(p);
}
}  // namespace n002db188

// 002db208 (was src/ti/minigame_accessors.cpp)
namespace n002db208 {
void set_balloon(Ti::MGHachimitsuGopher* self, Ti::MGObj* v) asm("_ZN2Ti18MGHachimitsuGopher11set_balloonEPNS_5MGObjE");
void set_balloon(Ti::MGHachimitsuGopher* self, Ti::MGObj* v) {
    reinterpret_cast<Ti::MGHachimitsuGopherLayout*>(self)->balloon = v;
}
}  // namespace n002db208

// 002db210 (was src/anon/batch_wcx2_nsa.cpp)
namespace n002db210 {
struct H2db210;
#define W2db210_QCOPY(d, s) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(d), "r"(s) : "$8", "memory")
struct W2db210Vec {
    f32 x, y, z, w;
    W2db210Vec() {}
    W2db210Vec(f32 ax, f32 ay, f32 az, f32 aw) { x = ax; y = ay; z = az; w = aw; }
    W2db210Vec operator*(f32 k) const
    {
        W2db210Vec r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "f"(k) : "$8", "memory");
        return r;
    }
    void Zero() { asm volatile(".set noreorder\n\tvsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(this) : "memory"); }
    W2db210Vec(const W2db210Vec& o) { W2db210_QCOPY(this, &o); }
    W2db210Vec& operator=(const W2db210Vec& o) { if (this != &o) W2db210_QCOPY(this, &o); return *this; }
} __attribute__((aligned(16)));
struct W2db210Mtx {
    W2db210Vec r0, r1, r2, r3;
    W2db210Mtx() {}
    W2db210Mtx(const W2db210Mtx& o) {
        asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                     "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                     : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
    }
    W2db210Mtx& operator=(const W2db210Mtx& o) {
        if (this != &o) {
            asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                         "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                         : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
        }
        return *this;
    }
    // inverse of a rigid (orthonormal) transform in place: transpose + negated translation
    void invOrtho() {
        asm volatile(".set noreorder\n\t"
                 "lq $8, 0(%0)\n\tlq $9, 16(%0)\n\tlq $10, 32(%0)\n\tqmfc2 $11, $vf0\n\tlqc2 $vf4, 48(%0)\n\t"
            "pextlw $12, $9, $8\n\tpextuw $13, $9, $8\n\tpextlw $14, $11, $10\n\tpextuw $15, $11, $10\n\t"
            "pcpyld $8, $14, $12\n\tpcpyud $9, $12, $14\n\tpcpyld $10, $15, $13\n\t"
            "qmtc2 $8, $vf1\n\tqmtc2 $9, $vf2\n\tqmtc2 $10, $vf3\n\t"
            "vmulax.xyz ACC, $vf1, $vf4x\n\tvmadday.xyz ACC, $vf2, $vf4y\n\tvmaddz.xyz $vf4, $vf3, $vf4z\n\t"
            "vsub.xyz $vf4, $vf0, $vf4\n\t"
            "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsqc2 $vf4, 48(%0)\n\t.set reorder"
            : : "r"(this) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
    }
    // VU0 matrix * column vector.
    W2db210Vec operator*(const W2db210Vec& v) const {
        W2db210Vec o;
        asm volatile(".set noreorder\n\tlqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)\n\t.set reorder" : : "r"(&o), "r"(this), "r"(&v) : "memory");
        return o;
    }
} __attribute__((aligned(16)));
static inline W2db210Vec operator*(f32 k, const W2db210Vec& v) { return v * k; }
struct Cfg2db210 { u8 pad[44]; f32 f44; u8 pad2[8]; f32 speed; f32 angle; };
struct H2db210Vt { void* f[8]; void (*kill)(H2db210*); };
struct H2db210 { H2db210Vt* vt; };
struct O2db210 {
    u8 pad0[320]; u8 motion[2800 - 320];
    u8 lflag[36]; H2db210* holder; u8 f2840; u8 pad1[3]; s32 thrown;
    W2db210Vec vel; W2db210Vec acc; W2db210Vec pos; W2db210Vec rot;
};
extern void* g2db210_game asm("ti_mini_game_current");
extern void* g2db210_player asm("ys_player");
void o2db210_detach(void*) asm("_ZN2YS3OBJ6detachEv");
void o2db210_set(void*, u32, s32) asm("_Z14Ti__LFlag__setjjjj");
s32 o2db210_alive(H2db210*) asm("_Z17YS__OBJ__is_existjjjj");
s32 o2db210_is_attach(void*) asm("_ZN2YS3OBJ9is_attachEv");
void o2db210_change(void*, s32, f32, f32) asm("_ZN2YS6MOTION6changeEiff");
W2db210Mtx* o2db210_002d8110(void*) asm("Ti__MGHachimitsu__get_current_center_matrix");
W2db210Vec* o2db210_0016c028(O2db210*) asm("YS__OBJ__get_pos");
W2db210Vec* o2db210_get_xyzrot(void*) asm("_ZN2YS3OBJ10get_xyzrotEv");
s32 kn__vrand(s32) asm("kn__vrand");
Cfg2db210* o2db210_002d73f0(void*) asm("func_002d73f0");
f32 cosf(f32) asm("cosf");
f32 sinf(f32) asm("sinf");
void o2db210_002d9208(void*, s32) asm("_Z36Ti__MGHachimitsuGopher__set_field476Pvi");
// Separates a gopher from its holder in the honey hunt minigame: detaches it, sets a
// random throw direction and speed and changes its motion.
/*TARGET 002db210*/
void Ti__MGHachimitsuGopher__separate(O2db210* o) asm("Ti__MGHachimitsuGopher__separate");
void Ti__MGHachimitsuGopher__separate(O2db210* o)
{
    o2db210_detach(o);
    o2db210_set(o->lflag, 1, 0);
    if (o->holder && o2db210_alive(o->holder)) {
        if (o2db210_is_attach(o->holder)) o2db210_detach(o->holder);
        o->holder->vt->kill(o->holder);
    }
    void* g = g2db210_game;
    o2db210_change(o->motion, 151, 0.0f, 0.0f);
    if (!o->thrown) {
        W2db210Mtx m(*o2db210_002d8110(g));
        m.invOrtho();
        o->pos = m * *o2db210_0016c028(o);
    } else {
        o->rot = *o2db210_get_xyzrot(g2db210_player);
        o->pos = *o2db210_0016c028(o);
    }
    f32 ang;
    if (kn__vrand(2)) ang = o2db210_002d73f0(g)->angle;
    else ang = 3.1415927f - o2db210_002d73f0(g)->f44;
    o->vel = o2db210_002d73f0(g)->speed * W2db210Vec(cosf(ang), sinf(ang), 0.0f, 0.0f);
    o->acc.Zero();
    o->f2840 = 1;
    o2db210_002d9208(g, 0);
}
}  // namespace n002db210

// 002db4b0 (was src/anon/tiny_auto80_solver.cpp)
namespace n002db4b0 {
u32 Ti__MGHachimitsuYukidama__MGHachimitsuYukidama(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z46Ti__MGHachimitsuYukidama__MGHachimitsuYukidamajjjjjjjj");
extern u8 ti_mg_hachimitsu_yukidama_vtable asm("ti_mg_hachimitsu_yukidama_vtable");
u32 obj_init_field1416_bit800(u32 a0) asm("_Z25obj_init_field1416_bit800j");
// Pooh minigame snowball constructor: base object setup, its vtable and an unset id.
/*TARGET 002db4b0*/
u32 Ti__MGHachimitsuYukidama__MGHachimitsuYukidama(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z46Ti__MGHachimitsuYukidama__MGHachimitsuYukidamajjjjjjjj");
u32 Ti__MGHachimitsuYukidama__MGHachimitsuYukidama(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r7 = r6;
    r6 = (u32)((s32)0u + (1));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))obj_init_field1416_bit800)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&ti_mg_hachimitsu_yukidama_vtable;
    r14 = (u32)((s32)0u + (-1));
    *(u32*)((u32)r16 + (s32)(2836)) = r14;
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}
}  // namespace n002db4b0

// 002db4f0 (was src/anon/tiny_auto80_solver.cpp)
namespace n002db4f0 {
extern u8 ti_mg_hachimitsu_yukidama_vtable asm("ti_mg_hachimitsu_yukidama_vtable");
u32 obj_init_field1416_bit800(u32 a0) asm("_Z25obj_init_field1416_bit800j");
// Hunny pot minigame object constructor: sets up the base object, its vtable and the
// default fields.
/*TARGET 002db4f0*/
u32 Ti__MGHachimitsuPod__MGHachimitsuPod(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z36Ti__MGHachimitsuPod__MGHachimitsuPodjjjjjjjj");
u32 Ti__MGHachimitsuPod__MGHachimitsuPod(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r7 = r6;
    r6 = (u32)((s32)0u + (1));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))obj_init_field1416_bit800)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&ti_mg_hachimitsu_yukidama_vtable;
    r14 = (u32)((s32)0u + (-1));
    *(u32*)((u32)r16 + (s32)(2836)) = r14;
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}
}  // namespace n002db4f0

// 002db530 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n002db530 {
u32 Ti__MGObj__dtor_2(u32, u32, u32, u32) asm("_Z17Ti__MGObj__dtor_2jjjj");
u32 Ti__MGHachimitsuYukidama__dtor_2(u32, u32, u32, u32) asm("_Z32Ti__MGHachimitsuYukidama__dtor_2jjjj");
extern u8 ti_mg_hachimitsu_yukidama_vtable asm("ti_mg_hachimitsu_yukidama_vtable");
// Snowball (Pooh minigame) destructor body: puts back its vtable and runs the minigame
// object destructor.
/*TARGET 002db530*/
u32 Ti__MGHachimitsuYukidama__dtor_2(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z32Ti__MGHachimitsuYukidama__dtor_2jjjj");
u32 Ti__MGHachimitsuYukidama__dtor_2(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&ti_mg_hachimitsu_yukidama_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r15;
    u32 (*fp_call4_002cff98)(u32, u32, u32, u32) = Ti__MGObj__dtor_2;
    r2 = fp_call4_002cff98(r4, r5, r6, r7);
    return r2;
}
}  // namespace n002db530

// 002db558 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n002db558 {
u32 Ti__MGObj__dtor_2(u32, u32, u32, u32) asm("_Z17Ti__MGObj__dtor_2jjjj");
extern u8 ti_mg_hachimitsu_yukidama_vtable asm("ti_mg_hachimitsu_yukidama_vtable");
// Snowball destructor body: puts back its vtable and runs the base destructor.
/*TARGET 002db558*/
u32 Ti__MGHachimitsuYukidama__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z30Ti__MGHachimitsuYukidama__dtorjjjj");
u32 Ti__MGHachimitsuYukidama__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&ti_mg_hachimitsu_yukidama_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r15;
    u32 (*fp_call4_002cff98)(u32, u32, u32, u32) = Ti__MGObj__dtor_2;
    r2 = fp_call4_002cff98(r4, r5, r6, r7);
    return r2;
}
}  // namespace n002db558

// 002db580 (was src/anon/batch_w23.cpp)
namespace n002db580 {
void func_00105110(void*) asm("func_00105110");
// 0x002bec38: definition moved into src/anon/unit_002bebd0.cpp

extern u32 ti_mg_hachimitsu_yukidama_vtable asm("ti_mg_hachimitsu_yukidama_vtable");
void Ti__MGObj__dtor_2(void*) asm("Ti__MGObj__dtor_2");
// Snowball object deleting destructor: runs the base destructor and frees the memory.
/*TARGET 002db580*/
void Ti__MGHachimitsuYukidama__dtor_delete(void** p) asm("Ti__MGHachimitsuYukidama__dtor_delete");
void Ti__MGHachimitsuYukidama__dtor_delete(void** p) {
    *p = &ti_mg_hachimitsu_yukidama_vtable;
    Ti__MGObj__dtor_2(p);
    func_00105110(p);
}
}  // namespace n002db580

// 002db5b8 (was never written: gap function)
namespace n002db5b8 {
extern u8 ti_mg_hachimitsu_gim_obj_vtable asm("ti_mg_hachimitsu_gim_obj_vtable");
extern u8* ti_mini_game_current asm("ti_mini_game_current");
extern u8 D_00362690[] asm("D_00362690");
u32 Ti__MGObj__dtor_2(u32, u32, u32, u32) asm("_Z17Ti__MGObj__dtor_2jjjj");
void func_002d00a0(u8*) asm("func_002d00a0");
void func_0016bd60(u8*, s32) asm("func_0016bd60");
void YS__OBJ__set_xyzrot(u8*, V*) asm("YS__OBJ__set_xyzrot");
s32 func_002cf270(u8*, s32) asm("func_002cf270");
void func_002cf2b0(u8*, s32) asm("func_002cf2b0");
void YS__OBJ__start_pax(u8*, s32, s32, s32, s32) asm("YS__OBJ__start_pax");
void Ti__MGObj___OVR_leave_req(u8*) asm("Ti__MGObj___OVR_leave_req");
void YS__OBJ__fly(u8*, V*, f32) asm("YS__OBJ__fly");
void Ti__MGHachimitsuGopher__set_field476(u8*, u8*) asm("Ti__MGHachimitsuGopher__set_field476");
void Ti__play_voice_rand(u8*, s32, u8*, f32) asm("Ti__play_voice_rand");
s32 YS__OBJ__is_exist(u8*) asm("YS__OBJ__is_exist");
s32 func_001c0cd8(u8*) asm("func_001c0cd8");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");

// Initialises a minigame object, stops its movement and sets its flags 0 and 1.
void func_002db5b8(u8* p) asm("func_002db5b8");
void func_002db5b8(u8* p) {
    func_002d00a0(p);
    V v;
    v.w = v.z = v.y = v.x = 0.0f;
    YS__OBJ__fly(p, &v, v.x);
    ((HmObj*)p)->flags_108 |= 3;
}
}  // namespace n002db5b8

// 002db610 (was src/anon/batch_w40.cpp)
namespace n002db610 {
// 0x002d0f38: definition moved into src/anon/unit_002cf260.cpp

void func_001dc818(u32) asm("func_001dc818");
u32 YS__OBJ__start_pax(u8*, s32, u32, u32, u32) asm("YS__OBJ__start_pax");
// Hunny pot minigame: switches the pot's running effect to effect `id` (or removes it
// when negative).
/*TARGET 002db610*/
void Ti__MGHachimitsuPod__set_run_effect(u8* p, s32 id) asm("Ti__MGHachimitsuPod__set_run_effect");
void Ti__MGHachimitsuPod__set_run_effect(u8* p, s32 id) {
    HmPod* d = (HmPod*)p;
    if (d->run_effect) {
        if (d->run_effect_id == id) return;
        func_001dc818(d->run_effect);
        d->run_effect = 0;
    }
    if (id >= 0) d->run_effect = YS__OBJ__start_pax(p, id, 1, 0, 0);
    d->run_effect_id = id;
}
}  // namespace n002db610

// 002db680 (was src/anon/tiny_jal_wrappers_reloc.cpp)
namespace n002db680 {
u32 Ti__MGHachimitsuYukidama__MGHachimitsuYukidama(u32, u32, u32, u32) asm("_Z46Ti__MGHachimitsuYukidama__MGHachimitsuYukidamajjjj");
extern u8 ti_mg_hachimitsu_pod_vtable asm("ti_mg_hachimitsu_pod_vtable");
/*TARGET 002db680*/
// 0x002d69c8: definition moved into src/anon/unit_002d62d0.cpp

u32 Ti__MGHachimitsuPod__MGHachimitsuPod_2(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z38Ti__MGHachimitsuPod__MGHachimitsuPod_2jjjj");
// 0x002d69c8: definition moved into src/anon/unit_002d62d0.cpp

u32 Ti__MGHachimitsuPod__MGHachimitsuPod_2(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r16 = r4;
    r2 = Ti__MGHachimitsuYukidama__MGHachimitsuYukidama(r4, r5, r6, r7);
    r15 = (u32)&ti_mg_hachimitsu_pod_vtable;
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}
}  // namespace n002db680

// 002db6b0 (was src/anon/tiny_jal_wrappers_reloc.cpp)
namespace n002db6b0 {
u32 Ti__MGHachimitsuYukidama__MGHachimitsuYukidama(u32, u32, u32, u32) asm("_Z46Ti__MGHachimitsuYukidama__MGHachimitsuYukidamajjjj");
extern u8 ti_mg_hachimitsu_pod_vtable asm("ti_mg_hachimitsu_pod_vtable");
// Probably the honey pot (Pooh minigame) object constructor body: builds the snowball object base
// and sets its own vtable.
/*TARGET 002db6b0*/
u32 obj_ctor_basic(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z14obj_ctor_basicjjjj");
u32 obj_ctor_basic(u32 a0, u32 a1, u32 a2, u32 a3) {  // obj_ctor_basic
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r16 = r4;
    r2 = Ti__MGHachimitsuYukidama__MGHachimitsuYukidama(r4, r5, r6, r7);
    r15 = (u32)&ti_mg_hachimitsu_pod_vtable;
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}
}  // namespace n002db6b0

// 002db6e0 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n002db6e0 {
extern u8 ti_mg_hachimitsu_pod_vtable asm("ti_mg_hachimitsu_pod_vtable");
u32 Ti__MGHachimitsuYukidama__dtor_2(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z32Ti__MGHachimitsuYukidama__dtor_2jjjj");
// Honey pot destructor body: puts back its vtable and runs the base destructor.
/*TARGET 002db6e0*/
u32 Ti__MGHachimitsuPod__dtor_2(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z27Ti__MGHachimitsuPod__dtor_2jjjj");
u32 Ti__MGHachimitsuPod__dtor_2(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&ti_mg_hachimitsu_pod_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r15;
    u32 (*fp_call4_002db530)(u32, u32, u32, u32) = Ti__MGHachimitsuYukidama__dtor_2;
    r2 = fp_call4_002db530(r4, r5, r6, r7);
    return r2;
}
}  // namespace n002db6e0

// 002db708 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n002db708 {
extern u8 ti_mg_hachimitsu_pod_vtable asm("ti_mg_hachimitsu_pod_vtable");
u32 Ti__MGHachimitsuYukidama__dtor_2(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z32Ti__MGHachimitsuYukidama__dtor_2jjjj");
// Honey pot destructor body: puts back its vtable and runs the base destructor.
/*TARGET 002db708*/
u32 Ti__MGHachimitsuPod__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z25Ti__MGHachimitsuPod__dtorjjjj");
u32 Ti__MGHachimitsuPod__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&ti_mg_hachimitsu_pod_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r15;
    u32 (*fp_call4_002db530)(u32, u32, u32, u32) = Ti__MGHachimitsuYukidama__dtor_2;
    r2 = fp_call4_002db530(r4, r5, r6, r7);
    return r2;
}
}  // namespace n002db708

// 002db730 (was src/anon/batch_w11.cpp)
namespace n002db730 {
void func_00105110(void*) asm("func_00105110");
// 0x002c58c8: definition moved into src/anon/unit_002c53c8.cpp

extern u32 ti_mg_hachimitsu_pod_vtable asm("ti_mg_hachimitsu_pod_vtable");
void Ti__MGHachimitsuYukidama__dtor_2(void*) asm("Ti__MGHachimitsuYukidama__dtor_2");
// Honey pot object deleting destructor: runs the snowball base destructor and frees the memory.
/*TARGET 002db730*/
void Ti__MGHachimitsuPod__dtor_delete(void** p) asm("Ti__MGHachimitsuPod__dtor_delete");
void Ti__MGHachimitsuPod__dtor_delete(void** p) {
    *p = &ti_mg_hachimitsu_pod_vtable;
    Ti__MGHachimitsuYukidama__dtor_2(p);
    func_00105110(p);
}
}  // namespace n002db730

// 002db768 (was never written: gap function)
namespace n002db768 {
extern u8 ti_mg_hachimitsu_gim_obj_vtable asm("ti_mg_hachimitsu_gim_obj_vtable");
extern u8* ti_mini_game_current asm("ti_mini_game_current");
extern u8 D_00362690[] asm("D_00362690");
u32 Ti__MGObj__dtor_2(u32, u32, u32, u32) asm("_Z17Ti__MGObj__dtor_2jjjj");
void func_002d00a0(u8*) asm("func_002d00a0");
void func_0016bd60(u8*, s32) asm("func_0016bd60");
void YS__OBJ__set_xyzrot(u8*, V*) asm("YS__OBJ__set_xyzrot");
s32 func_002cf270(u8*, s32) asm("func_002cf270");
void func_002cf2b0(u8*, s32) asm("func_002cf2b0");
void YS__OBJ__start_pax(u8*, s32, s32, s32, s32) asm("YS__OBJ__start_pax");
void Ti__MGObj___OVR_leave_req(u8*) asm("Ti__MGObj___OVR_leave_req");
void YS__OBJ__fly(u8*, V*, f32) asm("YS__OBJ__fly");
void Ti__MGHachimitsuGopher__set_field476(u8*, u8*) asm("Ti__MGHachimitsuGopher__set_field476");
void Ti__play_voice_rand(u8*, s32, u8*, f32) asm("Ti__play_voice_rand");
s32 YS__OBJ__is_exist(u8*) asm("YS__OBJ__is_exist");
s32 func_001c0cd8(u8*) asm("func_001c0cd8");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");

// Honey minigame object: sets its state, flags and starting motion.
void func_002db768(u8* p) asm("func_002db768");
void func_002db768(u8* p) {
    func_002d00a0(p);
    func_0016bd60(p, 3);
    HmObj* ob = (HmObj*)p;
    ob->flags_108 |= 3;
    HmEntry* t = ob->mg_entry;
    if (t) YS__MOTION__start_2(ob->motion, t->field_20 + 151, 0.0f, 0.0f);
}
}  // namespace n002db768

// 002db7d0 (was src/anon/batch_w15.cpp)
namespace n002db7d0 {
// 0x002d47a8: definition moved into src/anon/unit_002d4548.cpp

void YS__OBJ___OVR_exec(void*) asm("YS__OBJ___OVR_exec");
// to_16a950
void Ti__MGHachimitsuPod__set_run_effect(void*, s32) asm("Ti__MGHachimitsuPod__set_run_effect");
/*TARGET 002db7d0*/
void Ti__MGHachimitsuPod___OVR_exec(u8* p) asm("Ti__MGHachimitsuPod___OVR_exec");
void Ti__MGHachimitsuPod___OVR_exec(u8* p) {
    YS__OBJ___OVR_exec(p);  // to_16a950
    Ti__MGHachimitsuPod__set_run_effect(p, (p[568] & 1) ? 0 : -1);
}
}  // namespace n002db7d0

// 002db808 (was src/anon/batch_w53.cpp)
namespace n002db808 {
// Local with a non-trivial destructor: keeps the final call a jal instead of a sibcall.
struct NoTail { ~NoTail() {} };
extern u8 ti_mg_hachimitsu_po_vtable[] asm("ti_mg_hachimitsu_po_vtable");
void obj_init_field1416_bit800(u8*, u32, u32, u32) asm("obj_init_field1416_bit800");
// obj_init_field1416_bit800
void Ti__IntervalVoice__IntervalVoice(u8*) asm("Ti__IntervalVoice__IntervalVoice");
/*TARGET 002db808*/
// 0x002d48b8: definition moved into src/anon/unit_002d4548.cpp

void Ti__MGHachimitsuPo__MGHachimitsuPo_2(u8* p, u32 a, u32 b) asm("Ti__MGHachimitsuPo__MGHachimitsuPo_2");
// 0x002d48b8: definition moved into src/anon/unit_002d4548.cpp

void Ti__MGHachimitsuPo__MGHachimitsuPo_2(u8* p, u32 a, u32 b) {
    NoTail g;
    obj_init_field1416_bit800(p, a, 3, b);  // obj_init_field1416_bit800
    ((HmPo*)p)->run_effect_id = -1;
    *(u8**)p = ti_mg_hachimitsu_po_vtable;
    Ti__IntervalVoice__IntervalVoice(((HmPo*)p)->interval_voice);
}
}  // namespace n002db808

// 002db858 (was src/anon/batch_w24.cpp)
namespace n002db858 {
// 0x002d6e08: definition moved into src/anon/unit_002d62d0.cpp

void obj_init_field1416_bit800(u8*, u32, s32, u32) asm("obj_init_field1416_bit800");
// obj_init_field1416_bit800
u8 Ti__IntervalVoice__IntervalVoice(u8*) asm("Ti__IntervalVoice__IntervalVoice");
extern void* ti_mg_hachimitsu_po_vtable[] asm("ti_mg_hachimitsu_po_vtable");
// Pooh honey minigame object constructor: builds the base object, sets its vtable and starts its interval voice.
/*TARGET 002db858*/
s32 Ti__MGHachimitsuPo__MGHachimitsuPo(u8* p, u32 a, u32 b) asm("Ti__MGHachimitsuPo__MGHachimitsuPo");
s32 Ti__MGHachimitsuPo__MGHachimitsuPo(u8* p, u32 a, u32 b) {
    obj_init_field1416_bit800(p, a, 3, b);  // obj_init_field1416_bit800
    ((HmPo*)p)->run_effect_id = -1;
    *(void**)p = ti_mg_hachimitsu_po_vtable;
    return Ti__IntervalVoice__IntervalVoice(((HmPo*)p)->interval_voice);
}
}  // namespace n002db858

// 002db8a8 (was src/anon/batch_w20.cpp)
namespace n002db8a8 {
u8 Ti__MGObj__dtor_2(void*) asm("Ti__MGObj__dtor_2");
void to_2e7458(void*) asm("to_2e7458");
extern void* ti_mg_hachimitsu_po_vtable[] asm("ti_mg_hachimitsu_po_vtable");
/*TARGET 002db8a8*/
// 0x002d6af0: definition moved into src/anon/unit_002d62d0.cpp

s32 Ti__MGHachimitsuPo__dtor_2(void** p) asm("Ti__MGHachimitsuPo__dtor_2");
// 0x002d6af0: definition moved into src/anon/unit_002d62d0.cpp

s32 Ti__MGHachimitsuPo__dtor_2(void** p) {
    *p = ti_mg_hachimitsu_po_vtable;
    to_2e7458((u8*)p + 2976);  // to_2e7458
    return Ti__MGObj__dtor_2(p);
}
}  // namespace n002db8a8

// 002db8e8 (was src/anon/batch_w21.cpp)
namespace n002db8e8 {
void Ti__MGObj__dtor_2(void*) asm("Ti__MGObj__dtor_2");
void to_2e7458(void*) asm("to_2e7458");
extern u32 ti_mg_hachimitsu_po_vtable asm("ti_mg_hachimitsu_po_vtable");
// Destructor-shaped: base teardown runs last as a cleanup (no tail call).
struct BaseDtor { void** self; ~BaseDtor() { Ti__MGObj__dtor_2(self); } };
// Pooh honey minigame object destructor: sets its vtable and frees its voice.
/*TARGET 002db8e8*/
void Ti__MGHachimitsuPo__dtor(void** p) asm("Ti__MGHachimitsuPo__dtor");
void Ti__MGHachimitsuPo__dtor(void** p) {
    BaseDtor g = { p };
    *p = &ti_mg_hachimitsu_po_vtable;
    to_2e7458((u8*)p + 2976);  // to_2e7458
}
}  // namespace n002db8e8

// 002db928 (was src/anon/batch_w33.cpp)
namespace n002db928 {
void func_00105110(void*) asm("func_00105110");
// 0x002bd6d0: definition moved into src/anon/unit_002bc978.cpp

extern void* ti_mg_hachimitsu_po_vtable[] asm("ti_mg_hachimitsu_po_vtable");
void to_2e7458(void*) asm("to_2e7458");
// to_2e7458
void Ti__MGObj__dtor_2(void*) asm("Ti__MGObj__dtor_2");
// Pooh honey minigame object deleting destructor: frees its voice, runs the base destructor and frees the memory.
/*TARGET 002db928*/
void Ti__MGHachimitsuPo__dtor_delete(u8* p) asm("Ti__MGHachimitsuPo__dtor_delete");
void Ti__MGHachimitsuPo__dtor_delete(u8* p) {
    *(void**)p = ti_mg_hachimitsu_po_vtable;
    to_2e7458(p + 2976);  // to_2e7458
    Ti__MGObj__dtor_2(p);
    func_00105110(p);
}
}  // namespace n002db928

// 002db968 (was src/anon/batch_w2373.cpp)
namespace n002db968 {
struct P2db968 { u8 pad[0x48]; f32 x; f32 y; };
P2db968* func_002d73f0(s32) asm("func_002d73f0");
void Ti__IntervalVoice__start(f32, f32, s32, s32, s32, void*) asm("Ti__IntervalVoice__start");
extern s32 ti_mini_game_current asm("ti_mini_game_current");
extern u8 D_003628e8[] asm("D_003628e8");
extern u8 D_003628f8[] asm("D_003628f8");
// 0017ca88: moved to src/anon/unit_0017c400.cpp

/* The always_inline helper (argument b = a + 0xba0 passed in) reproduces the original's saved-but-unused s4. */
static inline __attribute__((always_inline)) void db968_draw(s32 b, s32 a, s32 mode, void* tex, s32 g) {
    P2db968* p = func_002d73f0(g);
    P2db968* q = func_002d73f0(g);
    Ti__IntervalVoice__start(p->x, q->y, b, a, mode, tex);
}
/*TARGET 002db968*/
/* 002db968: draw element a (style 3 or 6) at the current target's x/y. */
void Ti__Afp__calc_local_matrix(s32 a, u8 f) asm("Ti__Afp__calc_local_matrix");
/* 002db968: draw element a (style 3 or 6) at the current target's x/y. */
void Ti__Afp__calc_local_matrix(s32 a, u8 f) {
    s32 g = ti_mini_game_current;
    if (f) db968_draw(a + 0xba0, a, 3, D_003628f8, g);
    else db968_draw(a + 0xba0, a, 6, D_003628e8, g);
}
}  // namespace n002db968

// 002dba28 (was src/anon/tiny_wrappers_more.cpp)
namespace n002dba28 {
u32 Ti__IntervalVoice__stop(u32, u32, u32, u32) asm("_Z23Ti__IntervalVoice__stopjjjj");
/*TARGET 002dba28*/
// 0x002d8d08: definition moved into src/anon/unit_002d6f70.cpp

u32 func_002dba28(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002dba28jjjj");
// 0x002d8d08: definition moved into src/anon/unit_002d6f70.cpp

u32 func_002dba28(u32 a0, u32 a1, u32 a2, u32 a3) {
    return Ti__IntervalVoice__stop(((u32)(a0) + 2976u), a1, a2, a3);
}
}  // namespace n002dba28

// 002dba40 (was src/anon/batch_w54.cpp)
namespace n002dba40 {
// unions with a char member: the original was built without strict aliasing
union U32c {
    u32 v;
    u8 c;
};
// 0x002d0d88: definition moved into src/anon/unit_002cf260.cpp

struct Vec4f {
    f32 x, y, z, w;
};
void func_002d00a0(void*) asm("func_002d00a0");
s32 func_00181500(s32) asm("func_00181500");
void func_0016bd60(void*, s32) asm("func_0016bd60");
void YS__OBJ__set_xyzrot(void*, void*) asm("YS__OBJ__set_xyzrot");
void Ti__Afp__calc_local_matrix(void*, s32) asm("Ti__Afp__calc_local_matrix");
extern u8 D_003628f0[] asm("D_003628f0");
// Pooh setup for the Hunny pot minigame: sets D_003628f0[1] to 21 once story flag 9271 is set (20
// before), clears its rotation and hit timer, and rebuilds its local matrix.
/*TARGET 002dba40*/
void Ti__MGHachimitsuPo___OVR_initialize(u8* p) asm("Ti__MGHachimitsuPo___OVR_initialize");
void Ti__MGHachimitsuPo___OVR_initialize(u8* p) {
    func_002d00a0(p);
    Vec4f v;
    bool off = func_00181500(9271) == 0;
    D_003628f0[1] = 21 - off;
    func_0016bd60(p, 3);
    v.w = v.z = v.y = v.x = 0.0f;
    ((U32c*)(p + 264))->v |= 1;
    YS__OBJ__set_xyzrot(p, &v);
    ((HmPo*)p)->hit_timer = 0.0f;
    Ti__Afp__calc_local_matrix(p, 1);
}
}  // namespace n002dba40

// 002dbad8 (was src/anon/batch_w1787_nsa.cpp)
namespace n002dbad8 {
// 0x00283c50: definition moved into src/anon/unit_00282c68.cpp

/* 002dbad8 */
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
void func_00187750(void*) asm("func_00187750");
f32 fabsf(f32) asm("fabsf");
struct Obj2dbad8 {
    u8 pad0[0xbc0];
    u8 flag;          /* bc0 */
    u8 pad1[0x13];
    f32 a;            /* bd4 */
    u8 pad2[8];
    f32 v[4];         /* be0 */
    u8 pad3[4];
    f32 c;            /* bf4 */
};
// Honey minigame Pooh pre-update: while bouncing, moves up and slows the bounce; stops
// and clears the movement once it has settled.
/*TARGET 002dbad8*/
void Ti__MGHachimitsuPo___OVR_pre_exec(Obj2dbad8* p) asm("Ti__MGHachimitsuPo___OVR_pre_exec");
void Ti__MGHachimitsuPo___OVR_pre_exec(Obj2dbad8* p) {
    func_00187750(p);
    if (p->flag) {
        f32 d = dk_vsync_func_frame_time;
        p->v[1] += p->a * d;
        p->a -= p->c * dk_vsync_func_frame_time;
        if (p->a < 0.0f) {
            if (fabsf(p->v[1] < 0.1f ? 1.0f : 0.0f) != 0.0f) {
                p->flag = 0;
                /* VU0 vector zero (vsub vf1,vf0,vf0 + sqc2) */
                asm volatile("vsub.xyzw $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" :: "r"(p->v) : "memory");
            }
        }
    }
}
}  // namespace n002dbad8

// 002dbb88 (was src/anon/batch_w257.cpp)
namespace n002dbb88 {
extern u8* ti_mini_game_current asm("ti_mini_game_current");
void YS__STDOBJ___OVR_post_exec(u8*) asm("YS__STDOBJ___OVR_post_exec");
s32 func_001c0cd8(u8*) asm("func_001c0cd8");
void YS__OBJ__set_xyzrot(u8*, f32*) asm("YS__OBJ__set_xyzrot");
void func_0016ace0(u8*, f32*) asm("func_0016ace0");
s32 Ti__MGHachimitsu__check_collision(u8*, u8*, u8*, u8*) asm("Ti__MGHachimitsu__check_collision");
HmCfg* func_002d73f0(u8*) asm("func_002d73f0");
void func_001d86a0(s32, s32) asm("func_001d86a0");
union UF { f32 f; s32 i; u8 c; };
// Honey hunt honey pot after update: when attached it is held tilted with zero offset.
// Otherwise, after the hit timer runs out, checks collision with the player; on a hit it
// reverses direction, restarts the timer and may update the mission count.
/*TARGET 002dbb88*/
void Ti__MGHachimitsuPo___OVR_post_exec(u8* a0) asm("Ti__MGHachimitsuPo___OVR_post_exec");
void Ti__MGHachimitsuPo___OVR_post_exec(u8* a0) {
    YS__STDOBJ___OVR_post_exec(a0);
    if (func_001c0cd8(a0)) {
        f32 z = 0.0f;
        f32 v[4];
        f32 w[4];
        v[0] = -1.570796251296997f; v[1] = -1.570796251296997f; v[2] = z; v[3] = z;
        YS__OBJ__set_xyzrot(a0, v);
        w[0] = z; w[1] = z; w[2] = z; w[3] = z;
        func_0016ace0(a0, w);
        return;
    }
    HmPo* po = (HmPo*)a0;
    if (po->separate_blow) return;
    if (!(po->hit_timer <= 0.0f)) return;
    u8* s = ti_mini_game_current;
    if (!s) return;
    if (Ti__MGHachimitsu__check_collision(s, a0, (u8*)po->field_b20, (u8*)po->field_b60) <= 0) return;
    po->step_positive = po->horizontal_pos < 0.0f;
    ((UF*)&po->hit_timer)->f = func_002d73f0(s)->hit_time;
    if (((HmGame*)s)->field_98 == 1) func_001d86a0(-1, 0);
}
}  // namespace n002dbb88

// 002dbca0 (was src/anon/batch_w63.cpp)
namespace n002dbca0 {
void func_0017f540(void*, s32, f32, f32) asm("func_0017f540");
u32 func_002d1260(void) asm("func_002d1260");
void YS__OBJ__attach(void*, u32, s32, s32) asm("YS__OBJ__attach");
void Ti__play_voice_rand(void*, s32, void*, f32) asm("Ti__play_voice_rand");
void Ti__Afp__calc_local_matrix(void*, s32) asm("Ti__Afp__calc_local_matrix");
extern u8 D_003628f0 asm("D_003628f0");
/*TARGET 002dbca0*/
// 0x002bdac8: definition moved into src/anon/unit_002bc978.cpp

void Ti__MGHachimitsuPo__combine(u8* p, u8 flag) asm("Ti__MGHachimitsuPo__combine");
// 0x002bdac8: definition moved into src/anon/unit_002bc978.cpp

void Ti__MGHachimitsuPo__combine(u8* p, u8 flag) {
    func_0017f540(p + 320, 0, 0.0f, 0.0f);
    YS__OBJ__attach(p, func_002d1260(), 67, 0);
    if (flag) Ti__play_voice_rand(p, 2, &D_003628f0, 1.0f);
    Ti__Afp__calc_local_matrix(p, 1);
}
}  // namespace n002dbca0

// 002dbd30 (was src/anon/batch_w1992.cpp)
namespace n002dbd30 {
#define W1992_QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
#define W1992_MCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t" \
                         "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)" \
                         : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory")
struct QW2dbd30 { union { u32 v[4]; f32 f[4]; };
  QW2dbd30() {}
  QW2dbd30(f32 x, f32 y, f32 z, f32 w) { f[0] = x; f[1] = y; f[2] = z; f[3] = w; }
  QW2dbd30& operator=(const QW2dbd30& o) { if (this != &o) W1992_QCOPY(this, &o); return *this; }
} __attribute__((aligned(16)));
struct MT2dbd30 { QW2dbd30 r[4];
  MT2dbd30& operator=(const MT2dbd30& o) { if (this != &o) W1992_MCOPY(this, &o); return *this; }
} __attribute__((aligned(16)));
struct Cfg2dbd30 { u8 pad[0x28]; f32 f28; f32 f2c; u8 pad2[0x40 - 0x30]; f32 f40; };
struct Ob2dbd30 { u8 pad[0x140]; u8 s140[0xb1c - 0x140]; u8 neg; u8 pad2[3]; MT2dbd30 m20; MT2dbd30 m60;
  u8 pad3[0xbc0 - 0xba0]; u8 bc0; u8 pad4[15]; QW2dbd30 vd0; QW2dbd30 ve0; u8 pad5[0xbf4 - 0xbf0]; f32 bf4; };
extern s32 ti_mini_game_current asm("ti_mini_game_current");
extern u32 ys_player asm("ys_player");
extern u8 D_003628e0[] asm("D_003628e0");
void func_0017f540(void*, s32, f32, f32) asm("func_0017f540");
void func_001c0e60(Ob2dbd30*) asm("func_001c0e60");
void fmatrix_set_identity(MT2dbd30*) asm("fmatrix_set_identity");
u32 func_0016b0a0(u32) asm("func_0016b0a0");
void func_0011b7b0(MT2dbd30*, u32) asm("func_0011b7b0");
QW2dbd30* YS__OBJ__get_pos(Ob2dbd30*) asm("YS__OBJ__get_pos");
Cfg2dbd30* func_002d73f0(s32) asm("func_002d73f0");
f32 cosf(f32) asm("cosf");
f32 sinf(f32) asm("sinf");
void Ti__play_voice_rand(Ob2dbd30*, s32, void*, f32) asm("Ti__play_voice_rand");
void Ti__Afp__calc_local_matrix(Ob2dbd30*, s32) asm("Ti__Afp__calc_local_matrix");
static inline void w1992_scale(QW2dbd30& d, const QW2dbd30& a, f32 s) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(&d), "r"(&a), "f"(s) : "$8", "memory");
}
static inline void w1992_zero(QW2dbd30* d) { asm volatile("vsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(d) : "memory"); }
static inline void w1992_setdir(QW2dbd30& out, f32 a, f32 r) {
    QW2dbd30 res;
    QW2dbd30 v(cosf(a), sinf(a), 0.0f, 0.0f);
    w1992_scale(res, v, r);
    out = res;
}
// Honey hunt: separates a honey pot from Pooh at horizontal offset `x`: plays motion
// 153, detaches it, sets its matrix from the player's rotation, gives it a launch
// velocity (left or right by `x`), works out its jump height and plays a voice line.
/*TARGET 002dbd30*/
void Ti__MGHachimitsuPo__separate(Ob2dbd30* self, f32 x) asm("Ti__MGHachimitsuPo__separate");
void Ti__MGHachimitsuPo__separate(Ob2dbd30* self, f32 x) {
    s32 id = ti_mini_game_current;
    func_0017f540(self->s140, 153, 0.0f, 0.0f);
    func_001c0e60(self);
    self->neg = x < 0.0f;
    fmatrix_set_identity(&self->m60);
    func_0011b7b0(&self->m60, func_0016b0a0(ys_player));
    self->m60.r[3] = *YS__OBJ__get_pos(self);
    self->m60.r[3].f[3] = 1.0f;
    self->m20 = self->m60;
    self->bc0 = 1;
    f32 a;
    if (self->neg) a = func_002d73f0(id)->f2c;
    else a = 3.14159274f - func_002d73f0(id)->f2c;
    w1992_setdir(self->vd0, a, func_002d73f0(id)->f28);
    f32 y = self->vd0.f[1];
    self->bf4 = y * y / (2.0f * func_002d73f0(id)->f40);
    w1992_zero(&self->ve0);
    Ti__play_voice_rand(self, 5, D_003628e0, 1.0f);
    Ti__Afp__calc_local_matrix(self, 0);
}
}  // namespace n002dbd30

// 002dbf38 (was never written: gap function)
namespace n002dbf38 {
extern u8 ti_mg_hachimitsu_gim_obj_vtable asm("ti_mg_hachimitsu_gim_obj_vtable");
extern u8* ti_mini_game_current asm("ti_mini_game_current");
extern u8 D_00362690[] asm("D_00362690");
u32 Ti__MGObj__dtor_2(u32, u32, u32, u32) asm("_Z17Ti__MGObj__dtor_2jjjj");
void func_002d00a0(u8*) asm("func_002d00a0");
void func_0016bd60(u8*, s32) asm("func_0016bd60");
void YS__OBJ__set_xyzrot(u8*, V*) asm("YS__OBJ__set_xyzrot");
s32 func_002cf270(u8*, s32) asm("func_002cf270");
void func_002cf2b0(u8*, s32) asm("func_002cf2b0");
void YS__OBJ__start_pax(u8*, s32, s32, s32, s32) asm("YS__OBJ__start_pax");
void Ti__MGObj___OVR_leave_req(u8*) asm("Ti__MGObj___OVR_leave_req");
void YS__OBJ__fly(u8*, V*, f32) asm("YS__OBJ__fly");
void Ti__MGHachimitsuGopher__set_field476(u8*, u8*) asm("Ti__MGHachimitsuGopher__set_field476");
void Ti__play_voice_rand(u8*, s32, u8*, f32) asm("Ti__play_voice_rand");
s32 YS__OBJ__is_exist(u8*) asm("YS__OBJ__is_exist");
s32 func_001c0cd8(u8*) asm("func_001c0cd8");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");

void func_002dbf38(u8* p) asm("func_002dbf38");
void func_002dbf38(u8* p) { ((Z*)(p + 16))->Zero(); }
}  // namespace n002dbf38

// 002dbf50 (was src/anon/batch_w287.cpp)
namespace n002dbf50 {
struct V287 {
    f32 x, y, z, w;
    V287() {}
    V287(const V287& o) { asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory"); }
    V287& operator=(const V287& o) {
        if (this != &o) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct M287 {
    V287 r[4];
    M287() {}
    M287(const M287& o) {
        asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)\n\t.set reorder"
            : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
    }
    // In-place inverse of an orthonormal transform (transpose rotation, negate rotated translation).
    void invert() {
        asm volatile(".set noreorder\n\tlq $8, 0(%0)\n\tlq $9, 16(%0)\n\tlq $10, 32(%0)\n\tqmfc2 $11, $vf0\n\tlqc2 $vf4, 48(%0)\n\tpextlw $12, $9, $8\n\tpextuw $13, $9, $8\n\tpextlw $14, $11, $10\n\tpextuw $15, $11, $10\n\tpcpyld $8, $14, $12\n\tpcpyud $9, $12, $14\n\tpcpyld $10, $15, $13\n\tqmtc2 $8, $vf1\n\tqmtc2 $9, $vf2\n\tqmtc2 $10, $vf3\n\tvmulax.xyz ACC, $vf1, $vf4x\n\tvmadday.xyz ACC, $vf2, $vf4y\n\tvmaddz.xyz $vf4, $vf3, $vf4z\n\tvsub.xyz $vf4, $vf0, $vf4\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsqc2 $vf4, 48(%0)\n\t.set reorder"
            : : "r"(this) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
    }
} __attribute__((aligned(16)));
static inline void o287_apply(V287* d, const M287* m, const V287* v) {
    asm volatile(".set noreorder\n\tlqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.xyzw ACC, $vf1, $vf5x\n\tvmadday.xyzw ACC, $vf2, $vf5y\n\tvmaddaz.xyzw ACC, $vf3, $vf5z\n\tvmaddw.xyzw $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)\n\t.set reorder"
        : : "r"(d), "r"(m), "r"(v) : "memory");
}
extern u8* ti_mini_game_current asm("ti_mini_game_current");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
s32 func_001c0cd8(void) asm("func_001c0cd8");
V287* YS__OBJ__get_pos(u8*) asm("YS__OBJ__get_pos");
// obj_get_attach_or_alt
HmCfg* func_002d73f0(u8*) asm("func_002d73f0");
// Returns Pooh's horizontal position along the honey hunt path, working from his
// position relative to the path (and the blow/hit state).
/*TARGET 002dbf50*/
f32 Ti__MGHachimitsuPo__get_horizontal_pos(u8* a0) asm("Ti__MGHachimitsuPo__get_horizontal_pos");
f32 Ti__MGHachimitsuPo__get_horizontal_pos(u8* a0) {
    if (func_001c0cd8()) return 0.0f;
    u8* cam = ti_mini_game_current;
    if (!cam) return 0.0f;
    HmPo* po = (HmPo*)a0;
    po->horizontal_pos = 0.0f;
    M287 m = *(M287*)(cam + 336);
    m.invert();
    V287 p = *YS__OBJ__get_pos(a0);  // obj_get_attach_or_alt
    p.w = 1.0f;
    V287 r;
    o287_apply(&r, &m, &p);
    r.w = 1.0f;
    r.y = 0.0f;
    r.z = 0.0f;
    if (po->separate_blow) {
        po->horizontal_pos = r.x + po->horizontal_vel * dk_vsync_func_frame_time;
    } else if (po->hit_timer > r.y) {
        f32 s = func_002d73f0(cam)->hit_speed;
        f32 dt = dk_vsync_func_frame_time;
        po->horizontal_pos = r.x + (po->step_positive ? s : -s) * dt;
        po->hit_timer -= dk_vsync_func_frame_time;
    } else {
        po->horizontal_pos = r.x;
    }
    return po->horizontal_pos;
}
}  // namespace n002dbf50

// 002dc100 (was src/anon/tiny_auto80_queue.cpp)
namespace n002dc100 {
u32 func_001c0cd8(...) asm("func_001c0cd8");
// Honey minigame: returns the separate blow value for Pooh when he is not attached.
/*TARGET 002dc100*/
f32 func_002dc100(u32 a0) asm("_Z13func_002dc100j");
f32 func_002dc100(u32 hmPo) {
    if (func_001c0cd8(hmPo) != 0) {
        return 0.0f;
    }
    if (((HmPo*)hmPo)->separate_blow == 0) {
        return 0.0f;
    }
    return -((HmPo*)hmPo)->field_be4;
}
}  // namespace n002dc100

// 002dc140 (was src/anon/batch_w47.cpp)
namespace n002dc140 {
// 0x002bb3f0: definition moved into src/anon/unit_002bb070.cpp

void Ti__MGObj__set_matrix_2(u8*, u8*) asm("Ti__MGObj__set_matrix_2");
static inline void mcopy(void* d, void* s) {
    if (d != s) asm volatile("lq $8,0(%1)\n\tlq $9,16(%1)\n\tlq $10,32(%1)\n\tlq $11,48(%1)\n\tsq $8,0(%0)\n\tsq $9,16(%0)\n\tsq $10,32(%0)\n\tsq $11,48(%0)" : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory");
}
/*TARGET 002dc140*/
// Saves the current matrix (+2848) to +2912, loads m into it, then updates.
void Ti__MGHachimitsuPo__set_matrix(u8* p, u8* m) asm("Ti__MGHachimitsuPo__set_matrix");
// Saves the current matrix (+2848) to +2912, loads m into it, then updates.
void Ti__MGHachimitsuPo__set_matrix(u8* p, u8* m) {
    mcopy(p + 2912, p + 2848);
    mcopy(p + 2848, m);
    Ti__MGObj__set_matrix_2(p, m);
}
}  // namespace n002dc140

// 002dc1b0 (was src/ti/minigame_accessors.cpp)
namespace n002dc1b0 {
u8 is_separate_blow(Ti::MGHachimitsuPo* self) asm("_ZN2Ti14MGHachimitsuPo16is_separate_blowEv");
u8 is_separate_blow(Ti::MGHachimitsuPo* self) {
    return reinterpret_cast<Ti::MGHachimitsuPoLayout*>(self)->separate_blow;
}
}  // namespace n002dc1b0

// 002dc1b8 (was src/anon/batch_w50.cpp)
namespace n002dc1b8 {
s32 func_001c0cd8(u8*) asm("func_001c0cd8");
void func_001dc818(u32) asm("func_001dc818");
u32 YS__OBJ__start_pax(u8*, s32, s32, s32, s32) asm("YS__OBJ__start_pax");
/*TARGET 002dc1b8*/
// 0x002cbca0: definition moved into src/taito/path.cpp

void Ti__MGHachimitsuPo__set_run_effect(u8* o, s32 id) asm("Ti__MGHachimitsuPo__set_run_effect");
// 0x002cbca0: definition moved into src/taito/path.cpp

void Ti__MGHachimitsuPo__set_run_effect(u8* o, s32 id) {
    HmPo* po = (HmPo*)o;
    if (func_001c0cd8(o) || po->separate_blow) id = -1;
    u32 h = po->run_effect;
    if (h) {
        if (po->run_effect_id == id) return;
        func_001dc818(h);
        po->run_effect = 0;
    }
    if (id >= 0) po->run_effect = YS__OBJ__start_pax(o, id, 1, 0, 0);
    po->run_effect_id = id;
}
}  // namespace n002dc1b8

// 00375d3c-00375d44: two constants in .rodata that no code in this file loads (300.0f is read by later files).
namespace r00375d3c {
extern "C" const f32 D_00375d3c = 0.0f;
extern "C" const f32 D_00375d40 = 300.0f;
}

// 002dc248 (was src/anon/batch_w203.cpp)
namespace n002dc248 {
struct W203Fl { u8 pad[0x70]; float f; };
W203Fl* w203_config(void) asm("_ZN2Ti6MGJump6configEv");
/*TARGET 002dc248*/
float const_minus_field112(void) asm("const_minus_field112");
float const_minus_field112(void) { return -300.0f - w203_config()->f; }
}  // namespace n002dc248

// 002dc278 (was src/anon/batch_w34.cpp)
namespace n002dc278 {
void* func_001050d8(u32) asm("func_001050d8");
void Ti__MGJump__MGJump(void*, u32, u32) asm("Ti__MGJump__MGJump");
/*TARGET 002dc278*/
// 0x002c0470: definition moved into src/anon/unit_002bebd0.cpp

void Ti__MGJump__init(u32 a, u32 b) asm("Ti__MGJump__init");
// 0x002c0470: definition moved into src/anon/unit_002bebd0.cpp

void Ti__MGJump__init(u32 a, u32 b) {
    Ti__MGJump__MGJump(func_001050d8(0x80a0), a, b);
}
}  // namespace n002dc278

// 00375d48: data file name read by the minigame setup functions above.
namespace r00375d48 {
extern const char D_00375d48_def[8] asm("str_po_08") __attribute__((aligned(4))) = "po_08";
}

// 002dc2b8 (was src/anon/batch_w2040.cpp)
namespace n002dc2b8 {
void func_00102c80(void) asm("func_00102c80");
void func_00144450(void*) asm("func_00144450");
W2040Ent* bar_find_nth(s32, s32, s32) asm("bar_find_nth");
s32 YS__OBJ__SearchByEntry(s32) asm("YS__OBJ__SearchByEntry");
void func_0016bd60(s32, s32) asm("func_0016bd60");
s32 func_001708f8(char*, s32) asm("func_001708f8");
void Ti__MiniGame__MiniGame(void*, s32, s32, s32) asm("Ti__MiniGame__MiniGame");
void func_002ceae8(void*, char*, const char*) asm("func_002ceae8");
void Ti__MiniGame__create_task(s32, void*) asm("Ti__MiniGame__create_task");
s32 get_global_35e958(void*) asm("get_global_35e958");
void Ti__MGJump__reset(void*) asm("Ti__MGJump__reset");
void Ti__Cord__Cord(void*) asm("Ti__Cord__Cord");
void Ti__Tim2__Tim2(void*) asm("Ti__Tim2__Tim2");
void Ti__Tim2__init(void*, s32) asm("Ti__Tim2__init");
extern u8 ti_mg_jump_task_table[] asm("ti_mg_jump_task_table");
extern u8 ti_mg_jump_vtable[] asm("ti_mg_jump_vtable");
extern char str_po_08[] asm("str_po_08");
// Second constructor copy of the Pooh jump minigame; does the same as Ti__MGJump__MGJump
// (gcc emits one per constructor kind).
/*TARGET 002dc2b8*/
void Ti__MGJump__MGJump_2(W2040Obj* self, s32 x, s32 y) asm("Ti__MGJump__MGJump_2");
void Ti__MGJump__MGJump_2(W2040Obj* self, s32 x, s32 y) {
    char buf[64];
    s32 i;
    s32 h;
    s32 t;
    s32 r;
    W2040Ent* e;
    u8* m;
    Ti__MiniGame__MiniGame(self, 2, y, 160);
    m = self->m7e20;
    self->vt = ti_mg_jump_vtable;
    self->f64 = 0.34906584f;
    self->f68 = 2000.0f;
    self->f6c = 0.5f;
    self->f80 = x;
    Ti__Cord__Cord(self->m100);
    Ti__Tim2__Tim2(m);
    func_00144450(self->m8078);
    func_00102c80();
    func_002ceae8(self, buf, str_po_08);
    h = func_001708f8(buf, -1);
    self->f60 = h;
    bar_find_nth(h, 42, 0);
    self->f70 = bar_find_nth(h, 42, 0)->v + 16;
    bar_find_nth(h, 10, 0);
    t = bar_find_nth(h, 10, 0)->v;
    self->f5c = bar_find_nth(h, 42, self->f80 * 2 + 1)->v;
    e = bar_find_nth(h, 42, self->f80 * 2 + 2);
    self->f8064 = e->v;
    {
        s32* p = self->f74;
        i = 0;
        do {
            *p = bar_find_nth(h, 42, i + 9)->v;
            i++;
            p++;
        } while (i < 3);
    }
    Ti__Tim2__init(m, t);
    Ti__MGJump__reset(self);
    Ti__MiniGame__create_task(5, ti_mg_jump_task_table);
    self->f8060 = 0;
    func_0016bd60(get_global_35e958(self), 30);
    r = YS__OBJ__SearchByEntry(0x6a2);
    if (r != 0) func_0016bd60(r, 34);
    r = YS__OBJ__SearchByEntry(0x6a3);
    if (r != 0) func_0016bd60(r, 35);
}
}  // namespace n002dc2b8

// 002dc4e0 (was src/anon/batch_w2040.cpp)
namespace n002dc4e0 {
void func_00102c80(void) asm("func_00102c80");
void func_00144450(void*) asm("func_00144450");
W2040Ent* bar_find_nth(s32, s32, s32) asm("bar_find_nth");
s32 YS__OBJ__SearchByEntry(s32) asm("YS__OBJ__SearchByEntry");
void func_0016bd60(s32, s32) asm("func_0016bd60");
s32 func_001708f8(char*, s32) asm("func_001708f8");
void Ti__MiniGame__MiniGame(void*, s32, s32, s32) asm("Ti__MiniGame__MiniGame");
void func_002ceae8(void*, char*, const char*) asm("func_002ceae8");
void Ti__MiniGame__create_task(s32, void*) asm("Ti__MiniGame__create_task");
s32 get_global_35e958(void*) asm("get_global_35e958");
void Ti__MGJump__reset(void*) asm("Ti__MGJump__reset");
void Ti__Cord__Cord(void*) asm("Ti__Cord__Cord");
void Ti__Tim2__Tim2(void*) asm("Ti__Tim2__Tim2");
void Ti__Tim2__init(void*, s32) asm("Ti__Tim2__init");
extern u8 ti_mg_jump_task_table[] asm("ti_mg_jump_task_table");
extern u8 ti_mg_jump_vtable[] asm("ti_mg_jump_vtable");
extern char str_po_08[] asm("str_po_08");
// Constructor of the Pooh jump minigame (Ti::MGJump): builds the minigame base, cord and
// image objects, loads the data and resets the game. `x`/`y` are probably the world and
// game ids.
/*TARGET 002dc4e0*/
void Ti__MGJump__MGJump(W2040Obj* self, s32 x, s32 y) asm("Ti__MGJump__MGJump");
void Ti__MGJump__MGJump(W2040Obj* self, s32 x, s32 y) {
    char buf[64];
    s32 i;
    s32 h;
    s32 t;
    s32 r;
    W2040Ent* e;
    u8* m;
    Ti__MiniGame__MiniGame(self, 2, y, 160);
    m = self->m7e20;
    self->vt = ti_mg_jump_vtable;
    self->f64 = 0.34906584f;
    self->f68 = 2000.0f;
    self->f6c = 0.5f;
    self->f80 = x;
    Ti__Cord__Cord(self->m100);
    Ti__Tim2__Tim2(m);
    func_00144450(self->m8078);
    func_00102c80();
    func_002ceae8(self, buf, str_po_08);
    h = func_001708f8(buf, -1);
    self->f60 = h;
    bar_find_nth(h, 42, 0);
    self->f70 = bar_find_nth(h, 42, 0)->v + 16;
    bar_find_nth(h, 10, 0);
    t = bar_find_nth(h, 10, 0)->v;
    self->f5c = bar_find_nth(h, 42, self->f80 * 2 + 1)->v;
    e = bar_find_nth(h, 42, self->f80 * 2 + 2);
    self->f8064 = e->v;
    {
        s32* p = self->f74;
        i = 0;
        do {
            *p = bar_find_nth(h, 42, i + 9)->v;
            i++;
            p++;
        } while (i < 3);
    }
    Ti__Tim2__init(m, t);
    Ti__MGJump__reset(self);
    Ti__MiniGame__create_task(5, ti_mg_jump_task_table);
    self->f8060 = 0;
    func_0016bd60(get_global_35e958(self), 30);
    r = YS__OBJ__SearchByEntry(0x6a2);
    if (r != 0) func_0016bd60(r, 34);
    r = YS__OBJ__SearchByEntry(0x6a3);
    if (r != 0) func_0016bd60(r, 35);
}
}  // namespace n002dc4e0

// 002dc708 (was src/anon/batch_w22.cpp)
namespace n002dc708 {
// --- 002dc708
extern u32 ti_mg_jump_vtable asm("ti_mg_jump_vtable");
void in_even_range(void*) asm("in_even_range");
// in_even_range
u8 Ti__MiniGame__dtor_base(void*) asm("Ti__MiniGame__dtor_base");
// Pooh jump minigame destructor (second copy): sets its vtable, frees its cord and runs the base destructor.
/*TARGET 002dc708*/
u32 Ti__MGJump__dtor(void** p) asm("Ti__MGJump__dtor");
u32 Ti__MGJump__dtor(void** p) {
    *p = &ti_mg_jump_vtable;
    in_even_range(p + 64);  // in_even_range
    return Ti__MiniGame__dtor_base(p);
}
}  // namespace n002dc708

// 002dc748 (was src/anon/batch_w23.cpp)
namespace n002dc748 {
extern u32 ti_mg_jump_vtable asm("ti_mg_jump_vtable");
u8 in_even_range(void*) asm("in_even_range");
// in_even_range
u8 Ti__MiniGame__dtor_base(void*) asm("Ti__MiniGame__dtor_base");
// Pooh jump minigame destructor: sets its vtable, frees its cord and runs the base destructor.
/*TARGET 002dc748*/
s32 Ti__MGJump__dtor_2(void** p) asm("Ti__MGJump__dtor_2");
s32 Ti__MGJump__dtor_2(void** p) {
    *p = &ti_mg_jump_vtable;
    in_even_range((u8*)p + 256);  // in_even_range
    return Ti__MiniGame__dtor_base(p);
}
}  // namespace n002dc748

// 002dc788 (was src/anon/batch_w35.cpp)
namespace n002dc788 {
// 0x002c5ff8: definition moved into src/anon/unit_002c53c8.cpp

extern u8 ti_mg_jump_vtable[] asm("ti_mg_jump_vtable");
void in_even_range(void*) asm("in_even_range");
// in_even_range
void Ti__MiniGame__dtor_base(void*) asm("Ti__MiniGame__dtor_base");
void func_00105110(void*) asm("func_00105110");
// Pooh jump minigame deleting destructor: frees its cord, runs the base destructor and frees the memory.
/*TARGET 002dc788*/
void Ti__MGJump__dtor_delete(u8* p) asm("Ti__MGJump__dtor_delete");
void Ti__MGJump__dtor_delete(u8* p) {
    *(void**)p = ti_mg_jump_vtable;
    in_even_range(p + 256);  // in_even_range
    Ti__MiniGame__dtor_base(p);
    func_00105110(p);
}
}  // namespace n002dc788

// 002dc7c8 (was src/taito/mg_jump.cpp)
namespace n002dc7c8 {
s32 config(Ti::MGJump* self) asm("_ZN2Ti6MGJump6configEv");
s32 config(Ti::MGJump* self) { return reinterpret_cast<TiMgJump*>(self)->config; }
}  // namespace n002dc7c8

// 002dc7d0 (was src/anon/tiny_wrappers_more.cpp)
namespace n002dc7d0 {
u32 Ti__MiniGame__stop(u32, u32, u32, u32) asm("_Z18Ti__MiniGame__stopjjjj");
/*TARGET 002dc7d0*/
u32 Ti__MGJump__stop(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z16Ti__MGJump__stopjjjj");
u32 Ti__MGJump__stop(u32 a0, u32 a1, u32 a2, u32 a3) {
    return Ti__MiniGame__stop(a0, a1, a2, a3);
}
}  // namespace n002dc7d0

// 002dc7e8 (was src/anon/tiny.cpp)
namespace n002dc7e8 {
/*TARGET 002dc7e8*/
u32 Ti__MGJump__get_cord(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z20Ti__MGJump__get_cordjjjj");
u32 Ti__MGJump__get_cord(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)((s32)a0 + (256));
}
}  // namespace n002dc7e8

// 002dc7f8 (was src/anon/tiny.cpp)
namespace n002dc7f8 {
extern u8 ys_player asm("ys_player");
/*TARGET 002dc7f8*/
// 0x002d1260: definition moved into src/anon/unit_002cf260.cpp

u32 get_global_35e958(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z17get_global_35e958jjjj");
// 0x002d1260: definition moved into src/anon/unit_002cf260.cpp

u32 get_global_35e958(u32 a0, u32 a1, u32 a2, u32 a3) {  // get_global_35e958
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)(*(u32*)((u32)&ys_player));
}
}  // namespace n002dc7f8

// 002dc808 (was src/anon/batch_w31.cpp)
namespace n002dc808 {
u8* func_002dc7c8(void*) asm("func_002dc7c8");
/*TARGET 002dc808*/
f32 func_002dc808(u8* p) asm("func_002dc808");
f32 func_002dc808(u8* p) {
    if (((TiMgJump*)p)->use_alt_config) return ((TiMgJumpConfig*)func_002dc7c8(p))->field_b4;
    return ((TiMgJumpConfig*)func_002dc7c8(p))->field_0;
}
}  // namespace n002dc808

// 002dc850 (was src/anon/batch_w2386.cpp)
namespace n002dc850 {
struct V4_2386 {
    f32 x, y, z, w;
};
struct Box2386 {
    s32 w[6];
};
// Pooh honey minigame object: only the fields touched by Ti__MGJump__reset.
struct HoneyGame2386 {
    u8 pad0[0x88];
    s32 f88;
    s32 f8c;
    s32 f90;
    u8 pad94[0xd4 - 0x94];
    f32 fd4;
    f32 fd8;
    u8 paddc[0x100 - 0xdc];
    u8 rope[0x8068 - 0x100];  // passed to Ti__Cord__reset_nodes
    f32 f8068;
    u8 f806c;
    s32 f8070;
    s32 f8074;
    Box2386 box;
    u8 f8090;
};
void Aabbox_2386(Box2386*, const V4_2386*, const V4_2386*) asm("_ZN2dk6AabboxC1ERKN2kn7FVectorES4_");
void setHideGroup_2386(u32 g) asm("_ZN2dk3Map12setHideGroupEj");
void Ti__Cord__reset_nodes(void*) asm("Ti__Cord__reset_nodes");
/*TARGET 002dc850*/
// 002dc850: reset the honey minigame state: rebuild the area box, hide map group 2, clear the counters.
void Ti__MGJump__reset(HoneyGame2386* p) asm("Ti__MGJump__reset");
// 002dc850: reset the honey minigame state: rebuild the area box, hide map group 2, clear the counters.
void Ti__MGJump__reset(HoneyGame2386* p)
{
    Box2386* d = &p->box;
    V4_2386 a;
    V4_2386 b;
    Box2386 r;
    a.x = 900.0f;
    a.y = 200.0f;
    a.z = 2000.0f;
    b.x = -900.0f;
    b.y = -6000.0f;
    b.z = -2000.0f;
    f32 z = 0.0f;
    b.w = a.w = z;
    Aabbox_2386(&r, &b, &a);
    *d = r;
    p->f8090 = 0;
    setHideGroup_2386(2);
    p->fd4 = z;
    p->f8068 = z;
    p->fd8 = -1.0f;
    p->f8c = 0;
    p->f88 = 0;
    p->f90 = 0;
    p->f806c = 0;
    p->f8074 = 0;
    p->f8070 = 0;
    Ti__Cord__reset_nodes(p->rope);
}
}  // namespace n002dc850

// 002dc988 (was src/anon/batch_w3911_nsa.cpp)
namespace n002dc988 {
#define W2dc988_QCOPY(d, s) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(d), "r"(s) : "$8", "memory")
struct W2dc988Vec {
    f32 x, y, z, w;
    W2dc988Vec() {}
    W2dc988Vec(f32 ax, f32 ay, f32 az, f32 aw) { x = ax; y = ay; z = az; w = aw; }
    void AddXYZ(const W2dc988Vec& b) { asm volatile(".set noreorder\n\tlqc2 $vf1, %0\n\tlqc2 $vf2, 0(%1)\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0\n\t.set reorder" : "+m"(*this) : "r"(&b) : "memory"); }
    W2dc988Vec(const W2dc988Vec& o) { W2dc988_QCOPY(this, &o); }
    W2dc988Vec& operator=(const W2dc988Vec& o) { if (this != &o) W2dc988_QCOPY(this, &o); return *this; }
} __attribute__((aligned(16)));
struct W2dc988Mtx {
    W2dc988Vec r0, r1, r2, r3;
    W2dc988Mtx() {}
    W2dc988Mtx(const W2dc988Mtx& o) {
        asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                     "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                     : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
    }
    W2dc988Mtx& operator=(const W2dc988Mtx& o) {
        if (this != &o) {
            asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                         "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                         : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
        }
        return *this;
    }
    // inverse of a rigid (orthonormal) transform in place: transpose + negated translation
    void invOrtho() {
        asm volatile(".set noreorder\n\t"
                 "lq $8, 0(%0)\n\tlq $9, 16(%0)\n\tlq $10, 32(%0)\n\tqmfc2 $11, $vf0\n\tlqc2 $vf4, 48(%0)\n\t"
            "pextlw $12, $9, $8\n\tpextuw $13, $9, $8\n\tpextlw $14, $11, $10\n\tpextuw $15, $11, $10\n\t"
            "pcpyld $8, $14, $12\n\tpcpyud $9, $12, $14\n\tpcpyld $10, $15, $13\n\t"
            "qmtc2 $8, $vf1\n\tqmtc2 $9, $vf2\n\tqmtc2 $10, $vf3\n\t"
            "vmulax.xyz ACC, $vf1, $vf4x\n\tvmadday.xyz ACC, $vf2, $vf4y\n\tvmaddz.xyz $vf4, $vf3, $vf4z\n\t"
            "vsub.xyz $vf4, $vf0, $vf4\n\t"
            "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsqc2 $vf4, 48(%0)\n\t.set reorder"
            : : "r"(this) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
    }
    W2dc988Mtx operator*(const W2dc988Mtx& r) const
    {
        W2dc988Mtx d;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\t"
                     "lqc2 $vf5, 0(%2)\n\tlqc2 $vf6, 16(%2)\n\tlqc2 $vf7, 32(%2)\n\tlqc2 $vf8, 48(%2)\n\t"
                     "vmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\t"
                     "vmulax.wxyz ACC, $vf1, $vf6x\n\tvmadday.wxyz ACC, $vf2, $vf6y\n\tvmaddaz.wxyz ACC, $vf3, $vf6z\n\tvmaddw.wxyz $vf6, $vf4, $vf6w\n\t"
                     "vmulax.wxyz ACC, $vf1, $vf7x\n\tvmadday.wxyz ACC, $vf2, $vf7y\n\tvmaddaz.wxyz ACC, $vf3, $vf7z\n\tvmaddw.wxyz $vf7, $vf4, $vf7w\n\t"
                     "vmulax.wxyz ACC, $vf1, $vf8x\n\tvmadday.wxyz ACC, $vf2, $vf8y\n\tvmaddaz.wxyz ACC, $vf3, $vf8z\n\tvmaddw.wxyz $vf8, $vf4, $vf8w\n\t"
                     "sqc2 $vf5, 0(%0)\n\tsqc2 $vf6, 16(%0)\n\tsqc2 $vf7, 32(%0)\n\tsqc2 $vf8, 48(%0)\n\t.set reorder"
                     : : "r"(&d), "r"(this), "r"(&r) : "memory");
        return d;
    }
    // VU0 matrix * column vector.
    W2dc988Vec operator*(const W2dc988Vec& v) const {
        W2dc988Vec o;
        asm volatile(".set noreorder\n\tlqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)\n\t.set reorder" : : "r"(&o), "r"(this), "r"(&v) : "memory");
        return o;
    }
} __attribute__((aligned(16)));
struct Box2dc988 {
    W2dc988Vec min, max;
    Box2dc988(const W2dc988Vec& a, const W2dc988Vec& b);
};
void o2dc988_box(Box2dc988*, const W2dc988Vec&, const W2dc988Vec&) asm("_ZN2dk6AabboxC1ERKN2kn7FVectorES4_");
inline Box2dc988::Box2dc988(const W2dc988Vec& a, const W2dc988Vec& b) { o2dc988_box(this, a, b); }
struct Cam2dc988 { u32 vt; u8 pad[12]; W2dc988Mtx m; };
struct O2dc988 { u8 pad0[256]; u8 draw[32288 - 256]; u8 tex[0x8050 - 32288]; u64 gs; };
s32 o2dc988_visible(O2dc988*, Box2dc988*) asm("_ZN2Ti8MiniGame15bbox_is_visibleERKN2dk6AabboxE");
Cam2dc988* kn__getCamera(s32) asm("kn__getCamera");
W2dc988Mtx* kn__getProjection(s32) asm("kn__getProjection");
void fmatrix_set_identity(W2dc988Mtx*) asm("fmatrix_set_identity");
void o2dc988_rotateX(W2dc988Mtx*, f32) asm("_ZN2kn7FMatrix7rotateXEf");
s32 kn__Vif1__getPacketBuffer(void) asm("kn__Vif1__getPacketBuffer");
void Ti__Tim2__make_packet(void*, s32, s32) asm("Ti__Tim2__make_packet");
void Ti__Cord__draw(void*, W2dc988Mtx*, s32, u64) asm("Ti__Cord__draw");
/*TARGET 002dc988*/
// Minigame pot marker draw: skip when the bounding box is off screen, then
// draw with proj * camera * (translate(0,300,0) * rotateX(pi)).
void Ti__MGJump__draw(s32 arg) asm("_Z16Ti__MGJump__drawi");
// Minigame pot marker draw: skip when the bounding box is off screen, then
// draw with proj * camera * (translate(0,300,0) * rotateX(pi)).
void Ti__MGJump__draw(s32 arg)
{
    O2dc988* o = (O2dc988*)arg;
    {
    W2dc988Vec mx(1000.0f, 20.0f, 1000.0f, 0.0f);
    W2dc988Vec mn(-1000.0f, -20.0f, -1000.0f, 0.0f);
    Box2dc988 box(mn, mx);
    W2dc988Mtx m;
    W2dc988Vec& t = m.r3;
    fmatrix_set_identity(&m);
    t = W2dc988Vec(0.0f, -300.0f, 0.0f, 0.0f);
    if (!o2dc988_visible(o, &box)) return;
    }
    Cam2dc988* cam = kn__getCamera(1);
    W2dc988Mtx* pr = kn__getProjection(1);
    W2dc988Mtx r;
    fmatrix_set_identity(&r);
    W2dc988Vec off(0.0f, 300.0f, 0.0f, 1.0f);
    W2dc988Vec unused; // never used; the original frame keeps a slot for it
    r.r3.AddXYZ(off);
    W2dc988Mtx p = *pr * cam->m;
    o2dc988_rotateX(&r, 3.1415927f);
    p = p * r;
    s32 tex = kn__Vif1__getPacketBuffer();
    Ti__Tim2__make_packet(o->tex, tex, 0x3500);
    Ti__Cord__draw(o->draw, &p, tex, o->gs);
}
}  // namespace n002dc988

// 002dcc38 (was never written: gap function)
namespace n002dcc38 {
extern u8 ti_mg_hachimitsu_gim_obj_vtable asm("ti_mg_hachimitsu_gim_obj_vtable");
extern u8* ti_mini_game_current asm("ti_mini_game_current");
extern u8 D_00362690[] asm("D_00362690");
u32 Ti__MGObj__dtor_2(u32, u32, u32, u32) asm("_Z17Ti__MGObj__dtor_2jjjj");
void func_002d00a0(u8*) asm("func_002d00a0");
void func_0016bd60(u8*, s32) asm("func_0016bd60");
void YS__OBJ__set_xyzrot(u8*, V*) asm("YS__OBJ__set_xyzrot");
s32 func_002cf270(u8*, s32) asm("func_002cf270");
void func_002cf2b0(u8*, s32) asm("func_002cf2b0");
void YS__OBJ__start_pax(u8*, s32, s32, s32, s32) asm("YS__OBJ__start_pax");
void Ti__MGObj___OVR_leave_req(u8*) asm("Ti__MGObj___OVR_leave_req");
void YS__OBJ__fly(u8*, V*, f32) asm("YS__OBJ__fly");
void Ti__MGHachimitsuGopher__set_field476(u8*, u8*) asm("Ti__MGHachimitsuGopher__set_field476");
void Ti__play_voice_rand(u8*, s32, u8*, f32) asm("Ti__play_voice_rand");
s32 YS__OBJ__is_exist(u8*) asm("YS__OBJ__is_exist");
s32 func_001c0cd8(u8*) asm("func_001c0cd8");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");

void func_002dcc38(void) asm("func_002dcc38");
void func_002dcc38(void) {}
}  // namespace n002dcc38

// 002dcc40 (was never written: gap function)
namespace n002dcc40 {
extern u8 ti_mg_hachimitsu_gim_obj_vtable asm("ti_mg_hachimitsu_gim_obj_vtable");
extern u8* ti_mini_game_current asm("ti_mini_game_current");
extern u8 D_00362690[] asm("D_00362690");
u32 Ti__MGObj__dtor_2(u32, u32, u32, u32) asm("_Z17Ti__MGObj__dtor_2jjjj");
void func_002d00a0(u8*) asm("func_002d00a0");
void func_0016bd60(u8*, s32) asm("func_0016bd60");
void YS__OBJ__set_xyzrot(u8*, V*) asm("YS__OBJ__set_xyzrot");
s32 func_002cf270(u8*, s32) asm("func_002cf270");
void func_002cf2b0(u8*, s32) asm("func_002cf2b0");
void YS__OBJ__start_pax(u8*, s32, s32, s32, s32) asm("YS__OBJ__start_pax");
void Ti__MGObj___OVR_leave_req(u8*) asm("Ti__MGObj___OVR_leave_req");
void YS__OBJ__fly(u8*, V*, f32) asm("YS__OBJ__fly");
void Ti__MGHachimitsuGopher__set_field476(u8*, u8*) asm("Ti__MGHachimitsuGopher__set_field476");
void Ti__play_voice_rand(u8*, s32, u8*, f32) asm("Ti__play_voice_rand");
s32 YS__OBJ__is_exist(u8*) asm("YS__OBJ__is_exist");
s32 func_001c0cd8(u8*) asm("func_001c0cd8");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");

// Returns whether a value is in the object's list of up to 16 entries.
s32 func_002dcc40(u8* p, s32 v) asm("func_002dcc40");
s32 func_002dcc40(u8* p, s32 v) {
    struct S { u8 pad[144]; s32 a[16]; };
    S* o = (S*)p;
    s32 i;
    for (i = 0; o->a[i] != 0 && i < 16; i++)
        if (o->a[i] == v) return 1;
    return 0;
}
}  // namespace n002dcc40

// 002dcc90 (was src/anon/batch_w1983_nsa.cpp)
namespace n002dcc90 {
struct H_w1983 { char p[0x8064]; s32 h; char p2[0x8074 - 0x8068]; s32 v74; char p3[0x8090 - 0x8078]; u8 b90; };
struct O_w1983 {
    char p0[0x58]; u8 b58; char p1[0x88 - 0x59]; s32 v88; s32 v8c; s32 arr[17]; f32 fd4; f32 fd8;
};
struct Q_w1983 { char p[0x8c]; s32 v8c; };
Q_w1983* func_002dc7c8(void*) asm("func_002dc7c8");
s32 func_002ceb28(void) asm("func_002ceb28");
s32 func_00197920(void) asm("func_00197920");
s32 Ti__MGUnitSeq__find_loop_end(s32, s32, s32) asm("Ti__MGUnitSeq__find_loop_end");
s32 Ti__MGUnitSeq__find_return_end(s32, s32, s32) asm("Ti__MGUnitSeq__find_return_end");
s32 Ti__MGUnitSeq__find_unit(s32, s32*, s32, s32, s32, s32) asm("Ti__MGUnitSeq__find_unit");
void Ti__MGObj__reset_all_members(s32) asm("Ti__MGObj__reset_all_members");
void Ti__MGObj__exec_appear(void) asm("Ti__MGObj__exec_appear");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
#define HH_w1983(o) ((H_w1983*)(o))
// Per-frame step before the Pooh jump minigame runs: walks the unit sequence (loops and
// returns), resets objects and makes the next ones appear.
/*TARGET 002dcc90*/
void Ti__MGJump__pre_exec(int arg) asm("_Z20Ti__MGJump__pre_execi");
void Ti__MGJump__pre_exec(int arg)
{
    O_w1983* o = (O_w1983*)arg;
    o->b58 = 1;
    if (HH_w1983(o)->v74 >= func_002dc7c8(o)->v8c) o->v88 = 1;
    else o->v88 = 0;
    if (!func_002ceb28()) return;
    if (func_00197920()) return;
    {
        f32 k = 60.0f;
        s32 idx = (s32)(o->fd4 / k);
        if (o->fd8 / k < (f32)idx) {
            s32 r = Ti__MGUnitSeq__find_loop_end(HH_w1983(o)->h, idx, o->v8c);
            if (r >= 0) {
                idx = r;
                o->fd4 = (f32)r * k;
            }
            r = Ti__MGUnitSeq__find_return_end(HH_w1983(o)->h, idx, o->v8c);
            if (r >= 0) {
                idx = r;
                o->v8c = 0;
                HH_w1983(o)->b90 = 0;
                o->fd4 = (f32)r * k;
            }
            s32 n = Ti__MGUnitSeq__find_unit(HH_w1983(o)->h, o->arr, 16, idx, o->v88, o->v8c);
            o->arr[n] = 0;
            if (n) {
                if (HH_w1983(o)->b90) {
                    s32 j;
                    for (j = 0; j < n; j++) {
                        s32 w = o->arr[j];
                        if (w != 0 && (w & 0xffffff) != 0x315f6d) {
                            HH_w1983(o)->b90 = 0;
                            break;
                        }
                    }
                }
                Ti__MGObj__reset_all_members(0);
            }
            o->arr[0] = 0;
        }
        Ti__MGObj__exec_appear();
        o->fd8 = o->fd4;
        o->fd4 += dk_vsync_func_frame_time;
    }
}
}  // namespace n002dcc90

// 002dce80 (was src/anon/batch_w201.cpp)
namespace n002dce80 {
void Ti__MGJump__task_exec(u32, u32, u32, u32) asm("_Z21Ti__MGJump__task_execjjjj");
extern void Ti__Cord__step(void*, s32, f32) asm("Ti__Cord__step");
/*TARGET 002dce80*/
// 002ead48: moved to src/anon/unit_002eaa68.cpp
void Ti__MGJump__task_exec(u32 a, u32, u32, u32) asm("_Z21Ti__MGJump__task_execjjjj");
// 002ead48: moved to src/anon/unit_002eaa68.cpp
void Ti__MGJump__task_exec(u32 a, u32, u32, u32) { Ti__Cord__step((u8*)a + 256, 20, 0.0199999996f); }
}  // namespace n002dce80

// 002dcea8 (was src/anon/batch_w1665.cpp)
namespace n002dcea8 {
// 002cebc0: moved to src/taito/minigame_base.cpp (linked unit)
void wt_2dcea8(u32 a, u32 b, u32 c, u32 d) asm("_Z27Ti__MGJump__empty_task_bodyjjjj");
/*TARGET 002dcea8*/
void wt_2dcea8(u32 a, u32 b, u32 c, u32 d) asm("_Z27Ti__MGJump__empty_task_bodyjjjj");
void wt_2dcea8(u32 a, u32 b, u32 c, u32 d) {}
}  // namespace n002dcea8

// 002dceb0 (was src/anon/batch_w41.cpp)
namespace n002dceb0 {
// 0x002d0fb0: definition moved into src/anon/unit_002cf260.cpp

u8* func_002dc7c8(u8*) asm("func_002dc7c8");
/*TARGET 002dceb0*/
struct MgJumpRatioV { u8 p0[0x68]; f32 f_68; };
// Returns the jump minigame power ratio, clamped.
f32 Ti__MGJump__get_clamped_ratio(u8* p) asm("Ti__MGJump__get_clamped_ratio");
f32 Ti__MGJump__get_clamped_ratio(u8* p) {
    MgJumpRatioV* q = (MgJumpRatioV*)(p + 0x8000);
    TiMgJumpConfig* r = (TiMgJumpConfig*)func_002dc7c8(p);
    f32 f = q->f_68 / r->field_a0;
    if (f > 1.0f) f = 1.0f;
    if (f < 0.0f) f = 0.0f;
    return f;
}
}  // namespace n002dceb0

// 002dcf18 (was src/anon/batch_w3707.cpp)
namespace n002dcf18 {
typedef struct JumpCfg { u8 pad[0xa0]; f32 max; } JumpCfg;
JumpCfg* MGJump_config(u8* self) asm("_ZN2Ti6MGJump6configEv");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
/* 1.0f */
typedef struct JS { u8 pad[0x68]; f32 v; u8 flag; } JS;
/*TARGET 002dcf18*/
/* Ramp a value up toward the jump config's maximum, or back down to 0, by 1.0 per call. */
void Ti__MGJump__update_ratio(u8* a0) asm("Ti__MGJump__update_ratio");
void Ti__MGJump__update_ratio(u8* a0) {
    JS* s = (JS*)(a0 + 0x8000);
    if (s->flag) {
        if (s->v < MGJump_config(a0)->max) s->v = s->v + dk_vsync_func_frame_time;
    } else {
        if (s->v > 0.0f) s->v = s->v - dk_vsync_func_frame_time;
    }
}
}  // namespace n002dcf18

// 002dcf90 (was src/anon/batch_w109.cpp)
namespace n002dcf90 {
// 0x002a92d8: definition moved into src/anon/unit_002a92a0.cpp

// ---- f21.cpp
struct V4dcf90 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct V3dcf90 { f32 x, y, z; };
void func_002dcf90_i(u8* self) asm("_Z25Ti__MGJump__update_camerai");
void Ti__MGJump__update_ratio(u8*) asm("Ti__MGJump__update_ratio");
s32 get_global_35e958(u8*) asm("get_global_35e958");
// get_global_35e958
s32 kn__getProjection(s32) asm("kn__getProjection");
// buffer_get_256
void kn__Projection__setFOV(s32, s32, f32) asm("kn__Projection__setFOV");
void kn__Projection__calcMatrix(s32) asm("kn__Projection__calcMatrix");
s32 kn__getCamera(s32) asm("kn__getCamera");
// buffer_get_by_index
V4dcf90* YS__OBJ__get_pos(s32) asm("YS__OBJ__get_pos");
// obj_get_attach_or_alt
u8* func_002dc7c8(u8*) asm("func_002dc7c8");
f32 Ti__MGJump__get_clamped_ratio(u8*) asm("Ti__MGJump__get_clamped_ratio");
f32 sinf(f32) asm("sinf");
f32 cosf(f32) asm("cosf");
void func_00107340_c(s32, f32, f32, f32) asm("_ZN2kn6Camera12setReferenceEfff");
void func_00107330_c(s32, f32, f32, f32) asm("_ZN2kn6Camera11setPositionEfff");
/*TARGET 002dcf90*/
// Sets the view reference point and orbit position from the interpolated angle.
void func_002dcf90_i(u8* self) asm("_Z25Ti__MGJump__update_camerai");
// Sets the view reference point and orbit position from the interpolated angle.
void func_002dcf90_i(u8* self) {
    V3dcf90 ref;
    V3dcf90 pos;
    Ti__MGJump__update_ratio(self);
    if (((TiMgJump*)self)->field_8060) return;
    if (!get_global_35e958(self)) return;
    V4dcf90 v;
    V4dcf90* dst = &v;
    s32 m = kn__getProjection(1);  // buffer_get_256
    kn__Projection__setFOV(m, 1, ((TiMgJump*)self)->fov);
    kn__Projection__calcMatrix(m);
    s32 cam = kn__getCamera(1);  // buffer_get_by_index
    pos.z = 0.0f;
    V4dcf90* src = YS__OBJ__get_pos(get_global_35e958(self));  // obj_get_attach_or_alt
    // 128-bit copy of the source position (lq/sq through t0).
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(dst), "r"(src) : "$8", "memory");
    ref.z = 0.0f;
    f32 y = v.y + 300.0f;
    ref.y = y - 80.0f;
    TiMgJumpConfig* p1 = (TiMgJumpConfig*)func_002dc7c8(self);
    TiMgJumpConfig* tiMgJumpConfig = (TiMgJumpConfig*)func_002dc7c8(self);
    f32 t = Ti__MGJump__get_clamped_ratio(self);
    f32 lo = tiMgJumpConfig->cam_angle_start;
    f32 ang = (p1->cam_angle_end - lo) * t + lo;
    pos.y = y - sinf(ang) * ((TiMgJump*)self)->cam_radius;
    pos.z = -cosf(ang) * ((TiMgJump*)self)->cam_radius;
    ref.x = pos.x = v.x * ((TiMgJump*)self)->cam_x_scale;
    ref.y -= 300.0f;
    pos.y -= 300.0f;
    func_00107340_c(cam, ref.x, ref.y, ref.z);
    func_00107330_c(cam, pos.x, pos.y, pos.z);
}
}  // namespace n002dcf90

// 002dd140 (was src/anon/batch_w1757_g.cpp)
namespace n002dd140 {
struct W1757Msg { s16 h[5]; };
extern W1757Msg area_current asm("area_current");
void idset_groups_init_all(void) asm("idset_groups_init_all");
void AREA__MapJump(W1757Msg*, s32, s32, s32, s32) asm("AREA__MapJump");
// Leaves the Pooh jump minigame by jumping back to the current map.
/*TARGET 002dd140*/
void mgjump_exit_map_jump(void) asm("mgjump_exit_map_jump");
void mgjump_exit_map_jump(void) {
    W1757Msg m = area_current;
    idset_groups_init_all();
    AREA__MapJump(&m, 1, 0, 0, 0);
}
}  // namespace n002dd140

// 002dd198 (was src/anon/tiny.cpp)
namespace n002dd198 {
void Ti__MGJump__pre_exec(s32) asm("_Z20Ti__MGJump__pre_execi");
/*TARGET 002dd198*/
// 0x002d8d28: definition moved into src/anon/unit_002d6f70.cpp
void Ti__MGJump__task_pre_exec(BD_VALUE* bd) asm("_Z25Ti__MGJump__task_pre_execP8BD_VALUE");
// 0x002d8d28: definition moved into src/anon/unit_002d6f70.cpp
void Ti__MGJump__task_pre_exec(BD_VALUE* bd) { Ti__MGJump__pre_exec(bd[1].i); }
}  // namespace n002dd198

// 002dd1b0 (was src/anon/tiny_wrappers_more.cpp)
namespace n002dd1b0 {
u32 Ti__MGJump__task_exec(u32, u32, u32, u32) asm("_Z21Ti__MGJump__task_execjjjj");
/*TARGET 002dd1b0*/
u32 Ti__MGJump__task_exec_thunk(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z27Ti__MGJump__task_exec_thunkjjjj");
u32 Ti__MGJump__task_exec_thunk(u32 a0, u32 a1, u32 a2, u32 a3) {
    return Ti__MGJump__task_exec(((u32)(*(u32*)((u32)(a0) + 4u))), a1, a2, a3);
}
}  // namespace n002dd1b0

// 002dd1c8 (was never written: gap function)
namespace n002dd1c8 {
extern u8 ti_mg_hachimitsu_gim_obj_vtable asm("ti_mg_hachimitsu_gim_obj_vtable");
extern u8* ti_mini_game_current asm("ti_mini_game_current");
extern u8 D_00362690[] asm("D_00362690");
u32 Ti__MGObj__dtor_2(u32, u32, u32, u32) asm("_Z17Ti__MGObj__dtor_2jjjj");
void func_002d00a0(u8*) asm("func_002d00a0");
void func_0016bd60(u8*, s32) asm("func_0016bd60");
void YS__OBJ__set_xyzrot(u8*, V*) asm("YS__OBJ__set_xyzrot");
s32 func_002cf270(u8*, s32) asm("func_002cf270");
void func_002cf2b0(u8*, s32) asm("func_002cf2b0");
void YS__OBJ__start_pax(u8*, s32, s32, s32, s32) asm("YS__OBJ__start_pax");
void Ti__MGObj___OVR_leave_req(u8*) asm("Ti__MGObj___OVR_leave_req");
void YS__OBJ__fly(u8*, V*, f32) asm("YS__OBJ__fly");
void Ti__MGHachimitsuGopher__set_field476(u8*, u8*) asm("Ti__MGHachimitsuGopher__set_field476");
void Ti__play_voice_rand(u8*, s32, u8*, f32) asm("Ti__play_voice_rand");
s32 YS__OBJ__is_exist(u8*) asm("YS__OBJ__is_exist");
s32 func_001c0cd8(u8*) asm("func_001c0cd8");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");

void func_002dd1c8(void) asm("func_002dd1c8");
void func_002dd1c8(void) {}
}  // namespace n002dd1c8

// 002dd1d0 (was src/anon/tiny_wrappers_more.cpp)
namespace n002dd1d0 {
u32 Ti__MGJump__empty_task_body(u32, u32, u32, u32) asm("_Z27Ti__MGJump__empty_task_bodyjjjj");
/*TARGET 002dd1d0*/
u32 Ti__MGJump__task_empty(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22Ti__MGJump__task_emptyjjjj");
u32 Ti__MGJump__task_empty(u32 a0, u32 a1, u32 a2, u32 a3) {
    return Ti__MGJump__empty_task_body(((u32)(*(u32*)((u32)(a0) + 4u))), a1, a2, a3);
}
}  // namespace n002dd1d0

// 002dd1e8 (was src/anon/tiny.cpp)
namespace n002dd1e8 {
void Ti__MGJump__draw(s32) asm("_Z16Ti__MGJump__drawi");
/*TARGET 002dd1e8*/
void Ti__MGJump__task_draw_cloth(BD_VALUE* bd) asm("_Z27Ti__MGJump__task_draw_clothP8BD_VALUE");
void Ti__MGJump__task_draw_cloth(BD_VALUE* bd) { Ti__MGJump__draw(bd[1].i); }
}  // namespace n002dd1e8

// 002dd200 (was src/anon/tiny.cpp)
namespace n002dd200 {
void Ti__MGJump__update_camera(s32) asm("_Z25Ti__MGJump__update_camerai");
/*TARGET 002dd200*/
void Ti__MGJump__task_update_camera(BD_VALUE* bd) asm("_Z30Ti__MGJump__task_update_cameraP8BD_VALUE");
void Ti__MGJump__task_update_camera(BD_VALUE* bd) { Ti__MGJump__update_camera(bd[1].i); }
}  // namespace n002dd200

// 002dd218 (was src/anon/batch_w202.cpp)
namespace n002dd218 {
extern float Ti__Cord__init(u8*) asm("Ti__Cord__init");
/*TARGET 002dd218*/
// 0x001b5878: definition moved into src/anon/unit_001b2780.cpp
float func_002dd218(u8* a) asm("func_002dd218");
// 0x001b5878: definition moved into src/anon/unit_001b2780.cpp
float func_002dd218(u8* a) { return -(Ti__Cord__init(a+256) + 300.0f); }
}  // namespace n002dd218

// 002dd248 (was never written: gap function)
namespace n002dd248 {
extern u8 ti_mg_hachimitsu_gim_obj_vtable asm("ti_mg_hachimitsu_gim_obj_vtable");
extern u8* ti_mini_game_current asm("ti_mini_game_current");
extern u8 D_00362690[] asm("D_00362690");
u32 Ti__MGObj__dtor_2(u32, u32, u32, u32) asm("_Z17Ti__MGObj__dtor_2jjjj");
void func_002d00a0(u8*) asm("func_002d00a0");
void func_0016bd60(u8*, s32) asm("func_0016bd60");
void YS__OBJ__set_xyzrot(u8*, V*) asm("YS__OBJ__set_xyzrot");
s32 func_002cf270(u8*, s32) asm("func_002cf270");
void func_002cf2b0(u8*, s32) asm("func_002cf2b0");
void YS__OBJ__start_pax(u8*, s32, s32, s32, s32) asm("YS__OBJ__start_pax");
void Ti__MGObj___OVR_leave_req(u8*) asm("Ti__MGObj___OVR_leave_req");
void YS__OBJ__fly(u8*, V*, f32) asm("YS__OBJ__fly");
void Ti__MGHachimitsuGopher__set_field476(u8*, u8*) asm("Ti__MGHachimitsuGopher__set_field476");
void Ti__play_voice_rand(u8*, s32, u8*, f32) asm("Ti__play_voice_rand");
s32 YS__OBJ__is_exist(u8*) asm("YS__OBJ__is_exist");
s32 func_001c0cd8(u8*) asm("func_001c0cd8");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");

s32 func_002dd248(void) asm("func_002dd248");
s32 func_002dd248(void) { return 1; }
}  // namespace n002dd248

// 002dd250 (was src/anon/tiny_auto80_queue.cpp)
namespace n002dd250 {
u32 func_002dc7c8(...) asm("func_002dc7c8");
/*TARGET 002dd250*/
f32 Ti__MGJump__cfg_get_field10(u32 a0, u32 a1) asm("_Z27Ti__MGJump__cfg_get_field10jj");
f32 Ti__MGJump__cfg_get_field10(u32 a0, u32 a1) {
    (void)a0;
    u32 s0 = a1;
    TiMgJumpConfig* p = (TiMgJumpConfig*)func_002dc7c8();
    return p->field_10[s0];
}
}  // namespace n002dd250

// 002dd280 (was src/anon/tiny_auto80_queue.cpp)
namespace n002dd280 {
u32 func_002dc7c8(...) asm("func_002dc7c8");
/*TARGET 002dd280*/
f32 get_float_indexed(u32 a0, u32 a1) asm("_Z17get_float_indexedjj");
f32 get_float_indexed(u32 a0, u32 a1) {
    (void)a0;
    u32 s0 = a1;
    TiMgJumpConfig* p = (TiMgJumpConfig*)func_002dc7c8();
    return p->field_40[s0];
}
}  // namespace n002dd280

// 002dd2b0 (was src/anon/tiny_auto80_queue.cpp)
namespace n002dd2b0 {
u32 func_002dc7c8(...) asm("func_002dc7c8");
/*TARGET 002dd2b0*/
f32 Ti__MGJump__cfg_get_field74() asm("_Z27Ti__MGJump__cfg_get_field74v");
f32 Ti__MGJump__cfg_get_field74() {
    TiMgJumpConfig* p = (TiMgJumpConfig*)func_002dc7c8();
    return p->field_74;
}
}  // namespace n002dd2b0

// 002dd2d0 (was never written: gap function)
namespace n002dd2d0 {
extern u8 ti_mg_hachimitsu_gim_obj_vtable asm("ti_mg_hachimitsu_gim_obj_vtable");
extern u8* ti_mini_game_current asm("ti_mini_game_current");
extern u8 D_00362690[] asm("D_00362690");
u32 Ti__MGObj__dtor_2(u32, u32, u32, u32) asm("_Z17Ti__MGObj__dtor_2jjjj");
void func_002d00a0(u8*) asm("func_002d00a0");
void func_0016bd60(u8*, s32) asm("func_0016bd60");
void YS__OBJ__set_xyzrot(u8*, V*) asm("YS__OBJ__set_xyzrot");
s32 func_002cf270(u8*, s32) asm("func_002cf270");
void func_002cf2b0(u8*, s32) asm("func_002cf2b0");
void YS__OBJ__start_pax(u8*, s32, s32, s32, s32) asm("YS__OBJ__start_pax");
void Ti__MGObj___OVR_leave_req(u8*) asm("Ti__MGObj___OVR_leave_req");
void YS__OBJ__fly(u8*, V*, f32) asm("YS__OBJ__fly");
void Ti__MGHachimitsuGopher__set_field476(u8*, u8*) asm("Ti__MGHachimitsuGopher__set_field476");
void Ti__play_voice_rand(u8*, s32, u8*, f32) asm("Ti__play_voice_rand");
s32 YS__OBJ__is_exist(u8*) asm("YS__OBJ__is_exist");
s32 func_001c0cd8(u8*) asm("func_001c0cd8");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");

f32 func_002dd2d0(void) asm("func_002dd2d0");
f32 func_002dd2d0(void) { return 0.0f; }
}  // namespace n002dd2d0

// 002dd2d8 (was src/anon/batch_w41.cpp)
namespace n002dd2d8 {
f32 Ti__Cord__get_length(u8*) asm("Ti__Cord__get_length");
// Returns the Pooh jump move range, plus and minus half the cord length.
/*TARGET 002dd2d8*/
void Ti__MGJump__get_move_range(u8* p, f32* a, f32* b) asm("Ti__MGJump__get_move_range");
void Ti__MGJump__get_move_range(u8* p, f32* a, f32* b) {
    f32 f = (Ti__Cord__get_length(p + 256) * 0.5f - 1.0f) * 100.0f;
    *b = f;
    *a = -f;
}
}  // namespace n002dd2d8

// 002dd348 (was src/anon/tiny_auto80_queue.cpp)
namespace n002dd348 {
void Ti__MGJump__get_move_range(...) asm("Ti__MGJump__get_move_range");
// Clamps `a1` to the minigame movement range.
/*TARGET 002dd348*/
f32 Ti__MGJump__clamp_to_move_range(u32 a0, f32 a1) asm("_Z31Ti__MGJump__clamp_to_move_rangejf");
f32 Ti__MGJump__clamp_to_move_range(u32 a0, f32 a1) {
    f32 lo;
    f32 hi;
    f32 x = a1;

    Ti__MGJump__get_move_range(a0, (u32)&lo, (u32)&hi);

    if (hi < x) {
        x = hi;
    }
    if (x < lo) {
        x = lo;
    }
    return x;
}
}  // namespace n002dd348

// 002dd398 (was never written: gap function)
namespace n002dd398 {
extern u8 ti_mg_hachimitsu_gim_obj_vtable asm("ti_mg_hachimitsu_gim_obj_vtable");
extern u8* ti_mini_game_current asm("ti_mini_game_current");
extern u8 D_00362690[] asm("D_00362690");
u32 Ti__MGObj__dtor_2(u32, u32, u32, u32) asm("_Z17Ti__MGObj__dtor_2jjjj");
void func_002d00a0(u8*) asm("func_002d00a0");
void func_0016bd60(u8*, s32) asm("func_0016bd60");
void YS__OBJ__set_xyzrot(u8*, V*) asm("YS__OBJ__set_xyzrot");
s32 func_002cf270(u8*, s32) asm("func_002cf270");
void func_002cf2b0(u8*, s32) asm("func_002cf2b0");
void YS__OBJ__start_pax(u8*, s32, s32, s32, s32) asm("YS__OBJ__start_pax");
void Ti__MGObj___OVR_leave_req(u8*) asm("Ti__MGObj___OVR_leave_req");
void YS__OBJ__fly(u8*, V*, f32) asm("YS__OBJ__fly");
void Ti__MGHachimitsuGopher__set_field476(u8*, u8*) asm("Ti__MGHachimitsuGopher__set_field476");
void Ti__play_voice_rand(u8*, s32, u8*, f32) asm("Ti__play_voice_rand");
s32 YS__OBJ__is_exist(u8*) asm("YS__OBJ__is_exist");
s32 func_001c0cd8(u8*) asm("func_001c0cd8");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");

s32 func_002dd398(void) asm("func_002dd398");
s32 func_002dd398(void) { return 1; }
}  // namespace n002dd398

// 002dd3a0 (was src/anon/batch_w1783.cpp)
namespace n002dd3a0 {
// 0x002bb468: definition moved into src/anon/unit_002bb070.cpp

// ---- 002dd3a0
struct S24c { u32 a, b, c, d, e, f; };
struct SubE { S24c v; const S24c& ref() const { return v; } };
struct DE { u8 _0[0x740]; SubE m740; u8 _758[0xaf0 - 0x758]; u8 maf0[4]; };
bool fpv(u32, S24c) asm("dk__Aabbox__intersectInBox");
s32 func_002cf270(u32, s32) asm("func_002cf270");
void Ti__LFlag__set(u32, s32, s32) asm("Ti__LFlag__set");
// Returns whether a Pooh jump minigame object may leave, updating its leave flag.
/*TARGET 002dd3a0*/
bool Ti__MGJump__obj_leave_ok(u32 a0, DE* a1) asm("Ti__MGJump__obj_leave_ok");
bool Ti__MGJump__obj_leave_ok(u32 a0, DE* a1) {
    bool r = fpv(a0 + 0x8078, a1->m740.ref());
    bool ret;
    if (!func_002cf270((u32)a1->maf0, 2)) { if (r) Ti__LFlag__set((u32)a1->maf0, 2, 0); ret = false; }
    else ret = !r;
    return ret;
}
}  // namespace n002dd3a0

// 002dd448 (was src/anon/batch_w42.cpp)
namespace n002dd448 {
void mission_add_count(s32, s32) asm("_ZN2YS7MISSION8AddCountEii");
// 0x002d6d10: definition moved into src/anon/unit_002d62d0.cpp

// 002dd448: add score (10/5/1 per rank) to the mission counter
struct Score3 { s32 v[3]; };
extern const Score3 ti_mg_jump_prize_score_table asm("ti_mg_jump_prize_score_table") __attribute__((aligned(4))) = { { 10, 5, 1 } };
// Pooh jump minigame: adds the prize score (times the multiplier) to the mission count in play mode 2.
/*TARGET 002dd448*/
void Ti__MGJump__on_get_prize(u8* p, s32 mul, s32 idx) asm("Ti__MGJump__on_get_prize");
void Ti__MGJump__on_get_prize(u8* p, s32 mul, s32 idx)
{
    Score3 t = ti_mg_jump_prize_score_table;
    if (((TiMgJump*)p)->play_mode == 2) mission_add_count(t.v[idx] * mul, 0);
}
}  // namespace n002dd448

// 002dd4a8 (was src/anon/tiny_auto80_queue.cpp)
namespace n002dd4a8 {
void YS__MISSION__AddComboCounter(u32, u32, f32) asm("_Z28YS__MISSION__AddComboCounterjjf");
// Adds to the combo count of the Pooh jump minigame and to the mission combo counter.
/*TARGET 002dd4a8*/
void Ti__MGJump__add_combo_count(u32 a0, u32 a1) asm("_Z27Ti__MGJump__add_combo_countjj");
void Ti__MGJump__add_combo_count(u32 tiMgJumpArg, u32 a1) {
    TiMgJump* tiMgJump = (TiMgJump*)tiMgJumpArg;
    u32 s1 = a1;
    YS__MISSION__AddComboCounter(s1, 0, 0.0f);

    tiMgJump->combo_count += s1;
}
}  // namespace n002dd4a8

// 002dd4f8 (was src/anon/tiny_jal_wrappers_flex.cpp)
namespace n002dd4f8 {
u32 YS_MISSION_ResetComboCounter(u32, u32, u32, u32) asm("_ZN2YS7MISSION17ResetComboCounterEi");
/*TARGET 002dd4f8*/
// 0x002d8120: definition moved into src/anon/unit_002d6f70.cpp

u32 Ti__MGJump__reset_combo_count(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z29Ti__MGJump__reset_combo_countjjjj");
// 0x002d8120: definition moved into src/anon/unit_002d6f70.cpp

u32 Ti__MGJump__reset_combo_count(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r16 = r4;
    r4 = 0u;
    r2 = YS_MISSION_ResetComboCounter(r4, r5, r6, r7);
    ((TiMgJump*)r16)->combo_count = 0;
    return r2;
}
}  // namespace n002dd4f8

// 002dd530 (was src/anon/batch_w1794.cpp)
namespace n002dd530 {
struct W1794_S0 { u8 pad0[0x8C]; s32 a; s32 b; u8 pad1[0xD4-0x94]; s32 c; f32 d; u8 pad2[0x8090-0xDC]; s8 e; };
s32 func_0016a060(void *) asm("func_0016a060");
s32 func_0019c768(void *) asm("func_0019c768");
void *YS__OBJ__Each(void *) asm("YS__OBJ__Each");
void Ti__LFlag__set(void *, s32, s32) asm("Ti__LFlag__set");
// Pooh minigame: starts special mode with value `arg1`, resetting its counters and
// setting a local flag on every matching active object.
/*TARGET 002dd530*/
void Ti__MGJump__start_special_mode(W1794_S0 *arg0, s32 arg1) asm("Ti__MGJump__start_special_mode");
void Ti__MGJump__start_special_mode(W1794_S0 *arg0, s32 arg1) {
    HmObj *p;
    arg0->a = arg1;
    arg0->b = 0;
    arg0->c = 0;
    arg0->e = 1;
    p = 0;
    arg0->d = -1.0f;
    while ((p = (HmObj*)YS__OBJ__Each(p)) != 0) {
        if ((p->flags_588 & 0x08000000) && func_0019c768(p) == 0 && func_0016a060(p) == 0x16) {
            Ti__LFlag__set(p->lflag, 4, 0);
        }
    }
}
}  // namespace n002dd530

// 002dd5f0 (was never written: gap function)
namespace n002dd5f0 {
extern u8 ti_mg_hachimitsu_gim_obj_vtable asm("ti_mg_hachimitsu_gim_obj_vtable");
extern u8* ti_mini_game_current asm("ti_mini_game_current");
extern u8 D_00362690[] asm("D_00362690");
u32 Ti__MGObj__dtor_2(u32, u32, u32, u32) asm("_Z17Ti__MGObj__dtor_2jjjj");
void func_002d00a0(u8*) asm("func_002d00a0");
void func_0016bd60(u8*, s32) asm("func_0016bd60");
void YS__OBJ__set_xyzrot(u8*, V*) asm("YS__OBJ__set_xyzrot");
s32 func_002cf270(u8*, s32) asm("func_002cf270");
void func_002cf2b0(u8*, s32) asm("func_002cf2b0");
void YS__OBJ__start_pax(u8*, s32, s32, s32, s32) asm("YS__OBJ__start_pax");
void Ti__MGObj___OVR_leave_req(u8*) asm("Ti__MGObj___OVR_leave_req");
void YS__OBJ__fly(u8*, V*, f32) asm("YS__OBJ__fly");
void Ti__MGHachimitsuGopher__set_field476(u8*, u8*) asm("Ti__MGHachimitsuGopher__set_field476");
void Ti__play_voice_rand(u8*, s32, u8*, f32) asm("Ti__play_voice_rand");
s32 YS__OBJ__is_exist(u8*) asm("YS__OBJ__is_exist");
s32 func_001c0cd8(u8*) asm("func_001c0cd8");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");

// Returns 1 when the point is outside the box (min/max on each axis).
s32 func_002dd5f0(u8* p, f32* v) asm("func_002dd5f0");
s32 func_002dd5f0(u8* p, f32* v)
{
    B* b = (B*)p;
    return !(b->mn[0] <= v[0] && v[0] <= b->mx[0] && b->mn[1] <= v[1] && v[1] <= b->mx[1]);
}
}  // namespace n002dd5f0

