/*
 * System overview: "PO" prizes and prize effects for minigames.
 * What it does in the game: prizes that appear in the 100 Acre Wood minigames ("po_06" and
 * "po_08" variants: falling or spinning prizes) and the effect when they are picked up: move,
 * fly toward the player, stop, play a sound.
 * Main classes: YS::PRIZE_PO (ctor, Appear, AppearForPO06, AppearForPO08, appear, check_get) and
 * YS::PRIZEEFFECT_PO (phase_move/phase_move_po08, PhaseMovePO06Fall/PhaseMovePO06Rot,
 * PhaseGetPO06Fall/phase_get_po06_rot/phase_get_po08, phase_stop, set_get_param, play_se).
 * Connections: the Oarashi minigame (Ti::MGOarashi::pre_camera_movement, unit_002d2498.cpp),
 * YS::PRIZEEFFECT base, YS::OBJ positions.
 */
// Linked unit 0x1ca8e0-0x1cc008: effect file with globals 0x351fd8.., vtable 0x351ff0, the static
// init 0x1cbf20 and its _GLOBAL__I_ stub 0x1cbfe8 (written here, with 8 small gap wrappers).
// .rodata at 0x36e140. -fno-strict-aliasing (from the _nsa old copies). 0x1cc008 is the C2 copy of
// the next file's constructor (unit_001cc048.cpp) and stays outside.

#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "unit_001ca8e0_structs.hpp"

// ---- 001ca8e0 from src/anon/tiny_auto80_queue.cpp
extern u32 D_00351fe4_g asm("ys_prize_po_instance");
namespace n001ca8e0 {
extern u8* ys_prize_po_table asm("ys_prize_po_table");
// Returns a value from the 100 Acre Wood prize table.
f32 YS__PRIZE_PO__table_field4(u32 a0) asm("_Z26YS__PRIZE_PO__table_field4j");
f32 YS__PRIZE_PO__table_field4(u32 a0) {
    a0 = a0 << 4;
    YsPoTableEntry* p = (YsPoTableEntry*)((u8*)&ys_prize_po_table + a0);
    return p->field_4;
}
}  // namespace n001ca8e0

// ---- 001ca8f8 from src/anon/tiny_auto80_queue.cpp
namespace n001ca8f8 {
extern u8 ys_prizeeffect_po_get_param_a asm("ys_prizeeffect_po_get_param_a");
extern u8 ys_prizeeffect_po_get_param_b asm("ys_prizeeffect_po_get_param_b");
void YS__PRIZEEFFECT_PO__set_get_param(f32 a0, f32 a1) asm("_Z33YS__PRIZEEFFECT_PO__set_get_paramff");
void YS__PRIZEEFFECT_PO__set_get_param(f32 a0, f32 a1) {
    *(f32*)&ys_prizeeffect_po_get_param_a = a0;
    *(f32*)&ys_prizeeffect_po_get_param_b = a1;
}
}  // namespace n001ca8f8

// ---- 001ca910 from src/anon/tiny_auto80_queue.cpp
namespace n001ca910 {
extern u8 ys_player asm("ys_player");
void YS__OBJ__get_center_pos(...) asm("YS__OBJ__get_center_pos");
void sound_create_se_at_pos(...) asm("sound_create_se_at_pos");
// 100 Acre Wood prize: plays the prize sound effect at the player's position.
void YS__PRIZEEFFECT_PO__play_se(u8* prizeEffectArg) asm("_Z27YS__PRIZEEFFECT_PO__play_sePh");
void YS__PRIZEEFFECT_PO__play_se(u8* prizeEffectArg) {
    u8 tmp[16];
    YsPrizeEffect* prizeEffect = (YsPrizeEffect*)prizeEffectArg;
    YS__OBJ__get_center_pos(tmp, *(u32*)&ys_player);
    f32* t7 = prizeEffect->prize_param;
    sound_create_se_at_pos(*(u32*)&t7[3], tmp);
}
}  // namespace n001ca910

// ---- 001ca950 from src/anon/batch_w14.cpp
namespace n001ca950 {
void YS__PRIZEEFFECT__PRIZEEFFECT(void*, void*, void*, void*, void*) asm("YS__PRIZEEFFECT__PRIZEEFFECT");
// Builds a 100 Acre Wood prize effect with an extra value.
void YS__PRIZEEFFECT_PO__PRIZEEFFECT_PO_base(u8* p, void* a, void* b, void* c, void* d, u32 e) asm("YS__PRIZEEFFECT_PO__PRIZEEFFECT_PO_base");
void YS__PRIZEEFFECT_PO__PRIZEEFFECT_PO_base(u8* p, void* a, void* b, void* c, void* d, u32 e) {
    YS__PRIZEEFFECT__PRIZEEFFECT(p, a, b, c, d);
    ((YsPrizeEffectPo*)p)->field_54 = e;
    ((YsPrizeEffectPo*)p)->field_58 = 0;
}
}  // namespace n001ca950

// ---- 001ca988 from src/anon/batch_w15.cpp
namespace n001ca988 {
void YS__PRIZEEFFECT__PRIZEEFFECT(u8*, u32, u32, u32, u32) asm("YS__PRIZEEFFECT__PRIZEEFFECT");
// Builds a 100 Acre Wood prize effect with an extra value.
void YS__PRIZEEFFECT_PO__PRIZEEFFECT_PO(u8* p, u32 a1, u32 a2, u32 a3, u32 a4, u32 x) asm("YS__PRIZEEFFECT_PO__PRIZEEFFECT_PO");
void YS__PRIZEEFFECT_PO__PRIZEEFFECT_PO(u8* p, u32 a1, u32 a2, u32 a3, u32 a4, u32 x) {
    YS__PRIZEEFFECT__PRIZEEFFECT(p, a1, a2, a3, a4);
    ((YsPrizeEffectPo*)p)->field_54 = x;
    ((YsPrizeEffectPo*)p)->field_58 = 0;
}
}  // namespace n001ca988

// ---- 001ca9c0 from src/anon/tiny_auto80_fptr4.cpp
namespace n001ca9c0 {
u32 Ti__MiniGame__current_vcall20(u32, u32, u32, u32) asm("_Z29Ti__MiniGame__current_vcall20jjjj");
u32 minigame_current_call_slot32_thunk(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z34minigame_current_call_slot32_thunkjjjj");
u32 minigame_current_call_slot32_thunk(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    u32 (*fp_call4_002cf1b8)(u32, u32, u32, u32) = Ti__MiniGame__current_vcall20;
    r2 = fp_call4_002cf1b8(r4, r5, r6, r7);
    return r2;
}
}  // namespace n001ca9c0

// ---- 001ca9e0 from src/anon/batch_w8002_nsa.cpp
namespace n001ca9e0 {
#define QCOPY(d, s) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(d), "r"(s) : "$8", "memory")
struct QV1832 {
    f32 x, y, z, w;
    QV1832() {}
    QV1832(const QV1832& o) { QCOPY(this, &o); }
    QV1832& operator=(const QV1832& o) { if (this != &o) QCOPY(this, &o); return *this; }
} __attribute__((aligned(16)));
struct QM1832 {
    QV1832 r[4];
    QV1832 operator*(const QV1832& v) const {
        QV1832 o;
        asm volatile(".set noreorder\n\tlqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)\n\t.set reorder" : : "r"(&o), "r"(this), "r"(&v) : "memory");
        return o;
    }
} __attribute__((aligned(16)));
static inline f32 norm1832(QV1832* v) {
    f32 len;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)\n\t.set reorder"
        : "=f"(len) : "r"(v) : "$8", "memory");
    return len;
}
struct Obj1832 {
    QV1832 pos;
    void* fn;
    u8 pad14[0x1c];
    QV1832 dir;
    f32 f40;
    u8 pad44[8];
    s32* p4c;
    u8 pad50[0x68];
    s32 b8;
};
extern u8 D_001cad40 asm("D_001cad40");
extern f32 ys_prizeeffect_po_get_param_a asm("ys_prizeeffect_po_get_param_a");
extern void* ti_mini_game_current asm("ti_mini_game_current");
s32 YS__PRIZEOBJ__VTABLE_PRIZE_PO__check_get() asm("YS__PRIZEOBJ__VTABLE_PRIZE_PO__check_get");
s32 kn__vrand(s32) asm("kn__vrand");
void** func_002d1260() asm("func_002d1260");
bool minigame_current_call_slot32_thunk(Obj1832*) asm("minigame_current_call_slot32_thunk");
void YS__PRIZEEFFECT_PO__play_se(Obj1832*) asm("YS__PRIZEEFFECT_PO__play_se");
// Hundred Acre Wood prize "stop" phase: when the minigame allows pickup, starts the get
// animation (random direction, timer), tells the minigame and plays the sound; returns
// 1. Otherwise returns whether to keep waiting.
bool YS__PRIZEEFFECT_PO__phase_stop(Obj1832* self) asm("YS__PRIZEEFFECT_PO__phase_stop");
bool YS__PRIZEEFFECT_PO__phase_stop(Obj1832* self) {
    if (YS__PRIZEOBJ__VTABLE_PRIZE_PO__check_get()) {
        QV1832* d = &self->dir;
        self->b8 = kn__vrand(2);
        void** o = func_002d1260();
        QM1832* m = ((QM1832* (*)(void**))((void**)*o)[41])(o);
        *d = *m * self->pos;
        self->dir.w = norm1832(d);
        self->f40 = ys_prizeeffect_po_get_param_a;
        self->fn = &D_001cad40;
        void* g = ti_mini_game_current;
        ((void (*)(void*, s32, s32))((void**)*(void**)g)[10])(g, 1, *self->p4c);
        YS__PRIZEEFFECT_PO__play_se(self);
        return 1;
    }
    return !minigame_current_call_slot32_thunk(self);
}
}  // namespace n001ca9e0

// ---- 001cab08 gap: calls 001ca9e0 and returns its result
namespace n001cab08 {
s32 YS__PRIZEEFFECT_PO__phase_stop(void*) asm("YS__PRIZEEFFECT_PO__phase_stop");
s32 func_001cab08(void* p) asm("func_001cab08");
s32 func_001cab08(void* p) {
    struct NoTail { ~NoTail() {} } n;
    return YS__PRIZEEFFECT_PO__phase_stop(p);
}
}  // namespace n001cab08

// ---- 001cab28 from src/anon/batch_w2023_nsa.cpp
namespace n001cab28 {
void fmatrix_set_identity(void*) asm("_Z20fmatrix_set_identityPv");
struct W2023V {
    f32 x, y, z, w;
    W2023V() {}
    W2023V(const W2023V& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    W2023V& operator=(const W2023V& o)
    {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    void operator*=(f32 k)
    {
        asm volatile("lqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
                     : : "r"(this), "f"(k) : "$8", "memory");
    }
} __attribute__((aligned(16)));
struct W2023M {
    f32 m[4][4];
    W2023M() {}
    W2023M& operator=(const W2023M& o)
    {
        if (this != &o)
            asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                         "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                         : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline W2023M W2023Mul(const W2023M& l, const W2023M& r)
{
    W2023M d;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\t"
                 "lqc2 $vf5, 0(%2)\n\tlqc2 $vf6, 16(%2)\n\tlqc2 $vf7, 32(%2)\n\tlqc2 $vf8, 48(%2)\n\t"
                 "vmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\t"
                 "vmulax.wxyz ACC, $vf1, $vf6x\n\tvmadday.wxyz ACC, $vf2, $vf6y\n\tvmaddaz.wxyz ACC, $vf3, $vf6z\n\tvmaddw.wxyz $vf6, $vf4, $vf6w\n\t"
                 "vmulax.wxyz ACC, $vf1, $vf7x\n\tvmadday.wxyz ACC, $vf2, $vf7y\n\tvmaddaz.wxyz ACC, $vf3, $vf7z\n\tvmaddw.wxyz $vf7, $vf4, $vf7w\n\t"
                 "vmulax.wxyz ACC, $vf1, $vf8x\n\tvmadday.wxyz ACC, $vf2, $vf8y\n\tvmaddaz.wxyz ACC, $vf3, $vf8z\n\tvmaddw.wxyz $vf8, $vf4, $vf8w\n\t"
                 "sqc2 $vf5, 0(%0)\n\tsqc2 $vf6, 16(%0)\n\tsqc2 $vf7, 32(%0)\n\tsqc2 $vf8, 48(%0)\n\t.set reorder"
                 : : "r"(&d), "r"(&l), "r"(&r) : "memory");
    return d;
}
static inline W2023V W2023MulV(const W2023M& m, const W2023V& v)
{
    W2023V d;
    asm volatile("lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\t"
                 "vmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\t"
                 "sqc2 $vf5, 0(%0)"
                 : : "r"(&d), "r"(&m), "r"(&v) : "memory");
    return d;
}
struct W2023Ob {
    W2023V pos;           
    u8 pad10[6];
    u8 b16;              
    u8 pad17[0x19];
    W2023V vel;            
    f32 timer;           
    u8 pad44[0x74];
    s32 dir;              
};
struct W2023Pl;
typedef W2023M* (*W2023PlFn)(W2023Pl*);
struct W2023Pl { W2023PlFn* vt; };
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
extern f32 ys_prizeeffect_po_get_param_a asm("ys_prizeeffect_po_get_param_a");
extern f32 ys_prizeeffect_po_get_param_b asm("ys_prizeeffect_po_get_param_b");
W2023Pl* W2023_current(void) asm("_ZN2Ti8MGPlayer7currentEv");
s32 W2023_ctarget(W2023Pl*) asm("_Z17YS__OBJ__is_existjjjj");
void W2023_rotateY(W2023M*, f32) asm("_ZN2kn7FMatrix7rotateYEf");
f32 float_bucket_index_c(f32) asm("float_bucket_index_c");
// Hundred Acre Wood prize "get" phase: counts down the timer and moves the prize in a
// shrinking spiral around the player (direction by `o->dir`), fading it out. Returns 0
// when done.
s32 YS__PRIZEEFFECT_PO__phase_get(W2023Ob* o) asm("YS__PRIZEEFFECT_PO__phase_get");
s32 YS__PRIZEEFFECT_PO__phase_get(W2023Ob* o)
{
    W2023Pl* pl = W2023_current();
    f32 t;
    o->timer -= dk_vsync_func_frame_time;
    if (o->timer <= 0.0f || !W2023_ctarget(pl)) return 0;
    t = o->timer / ys_prizeeffect_po_get_param_a;
    W2023V v = o->vel;
    v *= o->vel.w * t;
    f32 one = 1.0f;
    v.w = one;
    W2023M m;
    fmatrix_set_identity(&m);
    if (o->dir) W2023_rotateY(&m, float_bucket_index_c(ys_prizeeffect_po_get_param_b * (one - t)));
    else W2023_rotateY(&m, float_bucket_index_c(-ys_prizeeffect_po_get_param_b * (one - t)));
    m = W2023Mul(*pl->vt[40](pl), m);
    o->pos = W2023MulV(m, v);
    o->b16 = t * 255.0f;
    return 1;
}
}  // namespace n001cab28

// ---- 001cad40 gap: calls 001cab28 and returns its result
namespace n001cad40 {
s32 YS__PRIZEEFFECT_PO__phase_get(void*) asm("YS__PRIZEEFFECT_PO__phase_get");
s32 func_001cad40(void* p) asm("func_001cad40");
s32 func_001cad40(void* p) {
    struct NoTail { ~NoTail() {} } n;
    return YS__PRIZEEFFECT_PO__phase_get(p);
}
}  // namespace n001cad40

// ---- 001cad60 from src/anon/batch_w1941_nsa.cpp
namespace n001cad60 {
struct Q1941 { f32 x, y, z, w;
    Q1941() {}
    Q1941(const Q1941& o) { asm volatile("lq $8,0(%1)\n\tsq $8,0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
} __attribute__((aligned(16)));
static inline void qmuls1941(Q1941* d, f32 s) {
    asm volatile("lqc2 $vf1,0(%0)\n\tmfc1 $8,%1\n\tqmtc2 $8,$vf2\n\tvmulx.wxyz $vf1,$vf1,$vf2x\n\tsqc2 $vf1,0(%0)" : : "r"(d), "f"(s) : "$8", "memory");
}
static inline void qadd1941(Q1941* d, const Q1941* a, const Q1941* b) {
    asm volatile("lqc2 $vf1,0(%1)\n\tlqc2 $vf2,0(%2)\n\tvadd.wxyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,0(%0)" : : "r"(d), "r"(a), "r"(b) : "memory");
}
struct Mot1941 { u8 pad[48]; Q1941 p; };
struct Tgt1941;
struct TgtVt1941 { void* f[40]; Mot1941* (*get)(Tgt1941*); };
struct Tgt1941 { TgtVt1941* vt; };
struct Ob1941 { Q1941 pos; u8 pad0[6]; u8 b22; u8 pad1[41]; f32 f64; u8 pad2[44]; Q1941 v112; u8 pad3[32]; f32 f160; u8 pad4[4]; f32 f168; f32 f172; };
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
extern f32 ys_prizeeffect_po_get_param_a asm("ys_prizeeffect_po_get_param_a");
Tgt1941* func_002d1260(void) asm("func_002d1260");
s32 YS__OBJ__is_exist(Tgt1941*) asm("YS__OBJ__is_exist");
f32 float_bucket_index_c(f32) asm("float_bucket_index_c");
f32 cosf(f32) asm("cosf");
f32 sinf(f32) asm("sinf");
// Get phase of the po06 minigame prize: counts down the timer and moves the prize on a
// shrinking spinning circle around the current target, fading it out. Returns 0 when
// done.
s32 YS__PRIZEEFFECT_PO__phase_get_po06_rot(Ob1941* self) asm("YS__PRIZEEFFECT_PO__phase_get_po06_rot");
s32 YS__PRIZEEFFECT_PO__phase_get_po06_rot(Ob1941* self) {
    Tgt1941* t = func_002d1260();
    self->f64 -= dk_vsync_func_frame_time;
    if (self->f64 <= 0.0f || !YS__OBJ__is_exist(t)) return 0;
    self->f160 += self->f168 * dk_vsync_func_frame_time;
    f32 k = self->f64 / ys_prizeeffect_po_get_param_a;
    f32 a = float_bucket_index_c(self->f160);
    self->pos.x = cosf(a);
    self->pos.y = sinf(a);
    self->pos.z = 0.0f;
    qmuls1941(&self->pos, self->f172 * k);
    Q1941 v = self->v112;
    qmuls1941(&v, v.w * k);
    Mot1941* m = t->vt->get(t);
    Q1941 u;
    qadd1941(&u, &v, &m->p);
    qadd1941(&self->pos, &self->pos, &u);
    self->b22 = (s32)(k * 255.0f);
    return 1;
}
}  // namespace n001cad60

// ---- 001caee0 gap: calls 001cad60 and returns its result
namespace n001caee0 {
s32 YS__PRIZEEFFECT_PO__phase_get_po06_rot(void*) asm("YS__PRIZEEFFECT_PO__phase_get_po06_rot");
s32 func_001caee0(void* p) asm("func_001caee0");
s32 func_001caee0(void* p) {
    struct NoTail { ~NoTail() {} } n;
    return YS__PRIZEEFFECT_PO__phase_get_po06_rot(p);
}
}  // namespace n001caee0

// ---- 001caf00 from src/anon/batch_w1567.cpp
namespace n001caf00 {
struct QV1567b {
    f32 x, y, z, w;
    QV1567b() {}
    QV1567b(const QV1567b& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    QV1567b& operator=(const QV1567b& o) { if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); return *this; }
    void scale(f32 s) {
        asm volatile("lqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(this), "f"(s) : "$8", "memory");
    }
} __attribute__((aligned(16)));
struct QM1567b {
    QV1567b r[4];
    QV1567b operator*(const QV1567b& v) const {
        QV1567b o;
        asm volatile("lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)" : : "r"(&o), "r"(this), "r"(&v) : "memory");
        return o;
    }
} __attribute__((aligned(16)));
struct Pl1567;
struct PlVt1567 { u8 pad[0xa0]; u8* (*get)(Pl1567*); };
struct Pl1567 { PlVt1567* vt; };
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
extern f32 ys_prizeeffect_po_get_param_a asm("ys_prizeeffect_po_get_param_a");
extern f32 ys_prizeeffect_po_get_param_b asm("ys_prizeeffect_po_get_param_b");
Pl1567* func_002d1260(void) asm("func_002d1260");
s32 YS__OBJ__is_exist(Pl1567*) asm("YS__OBJ__is_exist");
void fmatrix_set_identity(QM1567b*) asm("fmatrix_set_identity");
void func_0011b768(QM1567b*, f32) asm("func_0011b768");
f32 float_bucket_index_c(f32) asm("float_bucket_index_c");
// Minigame prize "fly to player" phase: counts the timer down and ends when it runs out
// or the player is gone; otherwise moves the prize on a turning path toward the player.
s32 uc1567(u8* o, u32, u32, u32) asm("_Z39YS__PRIZEEFFECT_PO__phase_get_po06_falljjjj");
s32 uc1567(u8* o, u32, u32, u32) {
    Pl1567* pl = func_002d1260();
    ((YsPrizeEffect*)o)->timer -= dk_vsync_func_frame_time;
    if (((YsPrizeEffect*)o)->timer <= 0.0f || !YS__OBJ__is_exist(pl)) return 0;
    f32 t = ((YsPrizeEffect*)o)->timer / ys_prizeeffect_po_get_param_a;
    QV1567b v(*(QV1567b*)((YsPrizeEffectPo*)o)->fly_offset);
    v.scale(((YsPrizeEffectPo*)o)->fly_offset[3] * t);
    v.w = 1.0f;
    QM1567b m;
    fmatrix_set_identity(&m);
    func_0011b768(&m, float_bucket_index_c(ys_prizeeffect_po_get_param_b * (1.0f - t)));
    m.r[3] = *(QV1567b*)((YsObjMatrix*)pl->vt->get(pl))->trans;
    *(QV1567b*)o = m * v;
    ((YsPrizeEffect*)o)->alpha = (s32)(t * 255.0f);
    return 1;
}
}  // namespace n001caf00

// ---- 001cb088 gap: calls 001caf00 and returns its result
namespace n001cb088 {
s32 YS__PRIZEEFFECT_PO__phase_get_po06_fall(void*) asm("_Z39YS__PRIZEEFFECT_PO__phase_get_po06_falljjjj");
s32 func_001cb088(void* p) asm("func_001cb088");
s32 func_001cb088(void* p) {
    struct NoTail { ~NoTail() {} } n;
    return YS__PRIZEEFFECT_PO__phase_get_po06_fall(p);
}
}  // namespace n001cb088

// ---- 001cb0a8 from src/anon/batch_w1800.cpp
namespace n001cb0a8 {
struct B0a8V { f32 x, y, z, w; } __attribute__((aligned(16)));
void* b0a8_current(void) asm("_ZN2Ti8MGPlayer7currentEv");
B0a8V* YS__OBJ__get_pos(void*) asm("YS__OBJ__get_pos");
static inline __attribute__((always_inline)) f32 b0a8_normalize(B0a8V* v) {
    f32 len;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)" : "=f"(len) : "r"(v) : "$8", "memory");
    return len;
}
static inline __attribute__((always_inline)) void b0a8_scale(B0a8V* v, f32 k) {
    asm volatile("lqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(v), "f"(k) : "$8", "memory");
}
static inline __attribute__((always_inline)) void b0a8_add(B0a8V* d, B0a8V* a, B0a8V* b) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(a), "r"(b) : "memory");
}
static inline __attribute__((always_inline)) void sub_B(B0a8V* a, B0a8V* b, B0a8V* d) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(a), "r"(b) : "memory");
}
// Prize: moves toward the player by up to 6 units a step; returns 0 when it is close.
bool prize_move_toward_player(B0a8V* self) asm("prize_move_toward_player");
bool prize_move_toward_player(B0a8V* self) {
    B0a8V d;
    sub_B(self, YS__OBJ__get_pos(b0a8_current()), &d);
    f32 len = b0a8_normalize(&d);
    if (len < 15.0f) return 0;
    if (6.0f < len) len = 6.0f;
    b0a8_scale(&d, len);
    b0a8_add(self, self, &d);
    return 1;
}
}  // namespace n001cb0a8

// ---- 001cb180 from src/anon/tiny_auto80_fptr4.cpp
namespace n001cb180 {
u32 YS__PRIZEEFFECT_PO__phase_get_po06_fall(u32, u32, u32, u32) asm("_Z39YS__PRIZEEFFECT_PO__phase_get_po06_falljjjj");
u32 YS__PRIZEEFFECT_PO__PhaseGetPO06Fall(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z36YS__PRIZEEFFECT_PO__PhaseGetPO06Falljjjj");
u32 YS__PRIZEEFFECT_PO__PhaseGetPO06Fall(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    u32 (*fp_call4_001caf00)(u32, u32, u32, u32) = YS__PRIZEEFFECT_PO__phase_get_po06_fall;
    r2 = fp_call4_001caf00(r4, r5, r6, r7);
    return r2;
}
}  // namespace n001cb180

// ---- 001cb1a0 from src/anon/batch_w1800_nsa.cpp
namespace n001cb1a0 {
struct B1a0Mgr;
struct B1a0MgrVt { u8 pad[0x28]; void (*f28)(B1a0Mgr*, s32, s32); };
struct B1a0Mgr { B1a0MgrVt* vt; };
struct B1a0Obj { f32 pos[4]; void* fn; u8 pad[0x40 - 0x14]; f32 timer; u8 pad2[0x4c - 0x44]; s32* id; };
extern B1a0Mgr* ti_mini_game_current asm("ti_mini_game_current");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
f32* Ti__MGOarashi__pre_camera_movement(B1a0Mgr*) asm("Ti__MGOarashi__pre_camera_movement");
s32 YS__PRIZEOBJ__VTABLE_PRIZE_PO__check_get(B1a0Obj*) asm("YS__PRIZEOBJ__VTABLE_PRIZE_PO__check_get");
void YS__PRIZEEFFECT_PO__play_se(B1a0Obj*) asm("YS__PRIZEEFFECT_PO__play_se");
bool minigame_current_call_slot32_thunk(B1a0Obj*) asm("minigame_current_call_slot32_thunk");
void YS__PRIZEEFFECT_PO__PhaseGetPO06Fall(void) asm("YS__PRIZEEFFECT_PO__PhaseGetPO06Fall");
static inline __attribute__((always_inline)) void vadd(f32* d, f32* s) {
    asm volatile("lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(s) : "memory");
}
// Minigame prize move phase: follows the camera movement; when the timer runs out and
// the prize is picked up, switches to the fall phase, tells the minigame and plays the
// sound.
bool YS__PRIZEEFFECT_PO__phase_move(B1a0Obj* self) asm("YS__PRIZEEFFECT_PO__phase_move");
bool YS__PRIZEEFFECT_PO__phase_move(B1a0Obj* self) {
    if (ti_mini_game_current) {
        vadd(self->pos, Ti__MGOarashi__pre_camera_movement(ti_mini_game_current));
    }
    if (self->timer <= 0.0f) {
        if (YS__PRIZEOBJ__VTABLE_PRIZE_PO__check_get(self)) {
            self->fn = (void*)YS__PRIZEEFFECT_PO__PhaseGetPO06Fall;
            ti_mini_game_current->vt->f28(ti_mini_game_current, 1, *self->id);
            YS__PRIZEEFFECT_PO__play_se(self);
            return 1;
        }
    }
    self->timer -= dk_vsync_func_frame_time;
    return !minigame_current_call_slot32_thunk(self);
}
}  // namespace n001cb1a0

// ---- 001cb278 from src/anon/batch_w1985_nsa.cpp
namespace n001cb278 {
struct W1985Vec { f32 x, y, z, w; } __attribute__((aligned(16)));
static inline void w1985_vadd(W1985Vec* d, const W1985Vec* a) {
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
        : : "r"(d), "r"(a) : "memory");
}
static inline void w1985_vsub(W1985Vec* d, const W1985Vec* a) {
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
        : : "r"(d), "r"(a) : "memory");
}
static inline void w1985_vscale(W1985Vec* v, f32 s) {
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
        : : "r"(v), "f"(s) : "$8", "memory");
}
static inline f32 w1985_vnorm(W1985Vec* v) {
    f32 len;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)\n\t.set reorder"
        : "=f"(len) : "r"(v) : "$8", "memory");
    return len;
}
struct W1985W1985MgrVt { void* f[10]; void (*fn40)(void*, s32, s32); };
struct W1985Mgr { W1985W1985MgrVt* vt; };
struct W1985PlVt { void* f[40]; u8* (*fn160)(void*); };
struct W1985Pl { W1985PlVt* vt; };
struct W1985Self {
    W1985Vec pos;                
    void (*fn)(void*);       
    u8 pad14[0x40 - 0x14];
    f32 time;                
    u8 pad44[8];
    s32* p4c;                
    u8 pad50[0x10];
    f32 t60, t64, t68;       
    u8 pad6c[4];
    f32 v70[3];              
    f32 f7c;                 
    u8 pad80[0x20];
    f32 fa0, fa4, fa8, fac, fb0, fb4;
};
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
extern f32 ys_prizeeffect_po_get_param_a asm("ys_prizeeffect_po_get_param_a");
extern W1985Mgr* ti_mini_game_current asm("ti_mini_game_current");
W1985Vec* Ti__MGOarashi__pre_camera_movement(W1985Mgr*) asm("Ti__MGOarashi__pre_camera_movement");
f32 float_bucket_index_c(f32) asm("float_bucket_index_c");
f32 cosf(f32) asm("cosf");
f32 sinf(f32) asm("sinf");
s32 YS__PRIZEOBJ__VTABLE_PRIZE_PO__check_get(W1985Self*) asm("YS__PRIZEOBJ__VTABLE_PRIZE_PO__check_get");
W1985Pl* func_002d1260(void) asm("func_002d1260");
void YS__PRIZEEFFECT_PO__play_se(W1985Self*) asm("YS__PRIZEEFFECT_PO__play_se");
bool minigame_current_call_slot32_thunk(W1985Self*) asm("minigame_current_call_slot32_thunk");
void func_001caee0(void*) asm("func_001caee0");
// Moves a rotating "po_06" minigame prize: turns and moves it toward the player, checks
// for pickup and plays the sound.
u32 YS__PRIZEEFFECT_PO__phase_move_po06_rot(W1985Self* self, u32, u32, u32) asm("_Z39YS__PRIZEEFFECT_PO__phase_move_po06_rotjjjj");
u32 YS__PRIZEEFFECT_PO__phase_move_po06_rot(W1985Self* self, u32, u32, u32)
{
    f32 a;
    if (self->time >= self->t60) {
        self->fa0 += self->fa8 * dk_vsync_func_frame_time;
        self->fac += self->fb4 * dk_vsync_func_frame_time;
    }
    if (ti_mini_game_current) w1985_vadd((W1985Vec*)self->v70, Ti__MGOarashi__pre_camera_movement(ti_mini_game_current));
    a = float_bucket_index_c(self->fa0);
    self->pos.x = cosf(a);
    self->pos.y = sinf(a);
    self->pos.z = 0.0f;
    w1985_vscale(&self->pos, self->fac);
    w1985_vadd(&self->pos, (W1985Vec*)self->v70);
    if (self->time > self->t68 && YS__PRIZEOBJ__VTABLE_PRIZE_PO__check_get(self)) {
        W1985Pl* p = func_002d1260();
        w1985_vsub((W1985Vec*)self->v70, (W1985Vec*)((YsObjMatrix*)p->vt->fn160(p))->trans);
        self->f7c = w1985_vnorm((W1985Vec*)self->v70);
        self->time = ys_prizeeffect_po_get_param_a;
        self->fn = func_001caee0;
        ti_mini_game_current->vt->fn40(ti_mini_game_current, 1, *self->p4c);
        YS__PRIZEEFFECT_PO__play_se(self);
        return 1;
    }
    self->time += dk_vsync_func_frame_time;
    if (self->time < self->t64) return 1;
    return !minigame_current_call_slot32_thunk(self);
}
}  // namespace n001cb278

// ---- 001cb470 from src/anon/batch_w2353_nsa.cpp
namespace n001cb470 {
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
static inline void ScaleQIn(QV* a, f32 k) {
    asm volatile("lqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(a), "f"(k) : "$8", "memory");
}
static inline void AddIn(QV* a, const QV& b) {
    asm volatile("lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(a), "r"(&b) : "memory");
}
static inline QV SubQ(const QV& a, const QV& b) {
    QV r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline f32 NormQ(QV* v) {
    f32 len;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
        : "=f"(len) : "r"(v) : "$8", "memory");
    return len;
}
struct CB470 {
    QV pos;
    u32 f10;
    u8 pad14[0x2c];
    f32 t;
    u8 pad44[8];
    s32* f4c;
    u8 pad50[0x10];
    f32 f60;
    f32 f64;
    f32 f68;
    u8 pad6c[0x14];
    QV accel;
    QV vel;
};
extern void* ti_mini_game_current asm("ti_mini_game_current");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
extern f32 ys_prizeeffect_po_get_param_a asm("ys_prizeeffect_po_get_param_a");
void func_001cb088(void) asm("func_001cb088");
void YS__PRIZEEFFECT_PO__play_se(CB470*) asm("YS__PRIZEEFFECT_PO__play_se");
bool minigame_current_call_slot32_thunk(CB470*) asm("minigame_current_call_slot32_thunk");
s32 YS__PRIZEOBJ__VTABLE_PRIZE_PO__check_get(CB470*) asm("YS__PRIZEOBJ__VTABLE_PRIZE_PO__check_get");
void* func_002d1260(void) asm("func_002d1260");
QV* Ti__MGOarashi__pre_camera_movement(void*) asm("Ti__MGOarashi__pre_camera_movement");
typedef void* (*CB470Fa0)(void*);
typedef void (*CB470F28)(void*, s32, s32);
// Exec step of a "PO" prize in the Oarashi minigame: moves it with speed and
// acceleration, checks if the player got it and plays its sound.
s32 u_call4_001cb470(CB470* o) asm("_Z16u_call4_001cb470jjjj");
s32 u_call4_001cb470(CB470* o) {
    if (o->t >= o->f60) {
        QV v = o->vel;
        ScaleQIn(&v, v.w);
        AddIn(&o->pos, ScaleQ(v, dk_vsync_func_frame_time));
        AddIn(&v, ScaleQ(o->accel, dk_vsync_func_frame_time));
        v.w = NormQ(&v);
        o->vel = v;
    }
    if (ti_mini_game_current) {
        AddIn(&o->pos, *Ti__MGOarashi__pre_camera_movement(ti_mini_game_current));
    }
    if (o->t > o->f68 && YS__PRIZEOBJ__VTABLE_PRIZE_PO__check_get(o)) {
        {
            QV* pv = &o->vel;
            void* x = func_002d1260();
            *pv = SubQ(o->pos, *(QV*)((YsObjMatrix*)((CB470Fa0)(*(void***)x)[0xa0 / 4])(x))->trans);
            f32 len = NormQ(pv);
            o->vel.w = len;
            s32* q = o->f4c;
            o->t = ys_prizeeffect_po_get_param_a;
            o->f10 = (u32)func_001cb088;
            ((CB470F28)(*(void***)ti_mini_game_current)[0x28 / 4])(ti_mini_game_current, 1, *q);
            YS__PRIZEEFFECT_PO__play_se(o);
            return 1;
        }
    }
    o->t += dk_vsync_func_frame_time;
    if (o->t < o->f64) return 1;
    return !minigame_current_call_slot32_thunk(o);
}
}  // namespace n001cb470

// ---- 001cb6c0 gap: calls 001cb1a0 and returns its result
namespace n001cb6c0 {
s32 YS__PRIZEEFFECT_PO__phase_move(void*) asm("YS__PRIZEEFFECT_PO__phase_move");
s32 func_001cb6c0(void* p) asm("func_001cb6c0");
s32 func_001cb6c0(void* p) {
    struct NoTail { ~NoTail() {} } n;
    return YS__PRIZEEFFECT_PO__phase_move(p);
}
}  // namespace n001cb6c0

// ---- 001cb6e0 from src/anon/tiny_auto80_fptr4.cpp
namespace n001cb6e0 {
u32 YS__PRIZEEFFECT_PO__phase_move_po06_rot(u32, u32, u32, u32) asm("_Z39YS__PRIZEEFFECT_PO__phase_move_po06_rotjjjj");
u32 YS__PRIZEEFFECT_PO__PhaseMovePO06Rot(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z36YS__PRIZEEFFECT_PO__PhaseMovePO06Rotjjjj");
u32 YS__PRIZEEFFECT_PO__PhaseMovePO06Rot(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    u32 (*fp_call4_001cb278)(u32, u32, u32, u32) = YS__PRIZEEFFECT_PO__phase_move_po06_rot;
    r2 = fp_call4_001cb278(r4, r5, r6, r7);
    return r2;
}
}  // namespace n001cb6e0

// ---- 001cb700 from src/anon/tiny_auto80_fptr4.cpp
namespace n001cb700 {
u32 func_001cb470(u32, u32, u32, u32) asm("_Z13func_001cb470jjjj");
u32 YS__PRIZEEFFECT_PO__PhaseMovePO06Fall(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z37YS__PRIZEEFFECT_PO__PhaseMovePO06Falljjjj");
u32 YS__PRIZEEFFECT_PO__PhaseMovePO06Fall(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    u32 (*fp_call4_001cb470)(u32, u32, u32, u32) = func_001cb470;
    r2 = fp_call4_001cb470(r4, r5, r6, r7);
    return r2;
}
}  // namespace n001cb700

// ---- 001cb720 from src/anon/batch_w1944_gnsa.cpp
namespace n001cb720 {
struct W1944QV {
    f32 x, y, z, w;
    W1944QV() {}
    W1944QV(const W1944QV& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    W1944QV& operator*=(f32 k) {
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(this), "f"(k) : "$8", "memory");
        return *this;
    }
    W1944QV& operator+=(const W1944QV& b) {
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&b) : "memory");
        return *this;
    }
    W1944QV operator+(const W1944QV& b) const {
        W1944QV r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
} __attribute__((aligned(16)));
struct W1944CamPos { u8 pad[48]; W1944QV pos; };
struct W1944Cam;
struct W1944CamVt { u8 pad[160]; W1944CamPos* (*get)(W1944Cam*); };
struct W1944Cam { W1944CamVt* vt; };
struct W1944Fx {
    W1944QV v;
    u8 pad10[6];
    s8 alpha;
    u8 pad17[0x40 - 0x17];
    f32 time;
    u8 pad44[0x70 - 0x44];
    W1944QV ofs;
    u8 pad80[0xa0 - 0x80];
    f32 ang;
    f32 pada4;
    f32 angVel;
    f32 scale;
};
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
extern f32 ys_prizeeffect_po_get_param_a asm("ys_prizeeffect_po_get_param_a");
W1944Cam* func_002d1260() asm("func_002d1260");
s32 YS__OBJ__is_exist(W1944Cam*) asm("YS__OBJ__is_exist");
f32 float_bucket_index_c(f32) asm("float_bucket_index_c");
f32 cosf(f32) asm("cosf");
f32 sinf(f32) asm("sinf");
// Get phase of the po08 minigame prize: counts down the timer and moves the prize on a
// shrinking spinning circle around the target, fading it out. Returns 0 when done.
s32 YS__PRIZEEFFECT_PO__phase_get_po08(W1944Fx* o) asm("YS__PRIZEEFFECT_PO__phase_get_po08");
s32 YS__PRIZEEFFECT_PO__phase_get_po08(W1944Fx* o)
{
    W1944Cam* cam = func_002d1260();
    o->time -= dk_vsync_func_frame_time;
    if (o->time <= 0.0f || YS__OBJ__is_exist(cam) == 0) return 0;
    o->ang += o->angVel * dk_vsync_func_frame_time;
    f32 r = o->time / ys_prizeeffect_po_get_param_a;
    f32 a = float_bucket_index_c(o->ang);
    o->v.x = cosf(a);
    o->v.y = sinf(a);
    o->v.z = 0.0f;
    o->v *= o->scale * r;
    W1944QV t = o->ofs;
    t *= t.w * r;
    o->v += t + cam->vt->get(cam)->pos;
    o->alpha = (s8)(s32)(r * 255.0f);
    return 1;
}
}  // namespace n001cb720

// ---- 001cb8a0 gap: calls 001cb720 and returns its result
namespace n001cb8a0 {
s32 YS__PRIZEEFFECT_PO__phase_get_po08(void*) asm("YS__PRIZEEFFECT_PO__phase_get_po08");
s32 func_001cb8a0(void* p) asm("func_001cb8a0");
s32 func_001cb8a0(void* p) {
    struct NoTail { ~NoTail() {} } n;
    return YS__PRIZEEFFECT_PO__phase_get_po08(p);
}
}  // namespace n001cb8a0

// ---- 001cb8c0 from src/anon/batch_w3764_nsa.cpp (w4134: plain C, no pin/barrier)
namespace n001cb8c0 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct VtA { u8 pad[0xa0]; V4* (*get)(void*); };
struct ObjA { VtA* vt; };
struct VtB { u8 pad[0x28]; void (*f)(void*, s32, s32); };
struct ObjB { VtB* vt; };
struct S {
    V4 v;                   
    void* state;            
    u8 p14[0x40 - 0x14];
    f32 t;                  
    u8 p44[0x4c - 0x44];
    s32* p4c;               
    u8 p50[0x60 - 0x50];
    f32 f60, f64, f68;
    u8 p6c[4];
    V4 v70;                 
    u8 p80[0xa0 - 0x80];
    f32 fa0, fa4, fa8, fac, fb0, fb4;
};
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
extern f32 ys_prizeeffect_po_get_param_a asm("ys_prizeeffect_po_get_param_a");
extern ObjB* ti_mini_game_current asm("ti_mini_game_current");
void func_001cb8a0() asm("func_001cb8a0");
void YS__PRIZEEFFECT_PO__play_se(S*) asm("YS__PRIZEEFFECT_PO__play_se");
s32 minigame_current_call_slot32_thunk(S*) asm("minigame_current_call_slot32_thunk");
s32 YS__PRIZEOBJ__VTABLE_PRIZE_PO__check_get(S*) asm("YS__PRIZEOBJ__VTABLE_PRIZE_PO__check_get");
f32 float_bucket_index_c(f32) asm("float_bucket_index_c");
ObjA* func_002d1260() asm("func_002d1260");
f32 cosf(f32) asm("cosf");
f32 sinf(f32) asm("sinf");
static inline __attribute__((always_inline)) void scl(V4* v, f32 s) {
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
        : : "r"(v), "f"(s) : "$8", "memory");
}
static inline __attribute__((always_inline)) void add(V4* d, const V4* a) {
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
        : : "r"(d), "r"(a) : "memory");
}
static inline __attribute__((always_inline)) void sub(V4* d, const V4* a) {
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
        : : "r"(d), "r"(a) : "memory");
}
static inline __attribute__((always_inline)) f32 nrm(V4* v) {
    f32 len;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)\n\t.set reorder"
        : "=f"(len) : "r"(v) : "$8", "memory");
    return len;
}
// Moves a "po_08" minigame prize: flies it in an arc toward the player, checks for
// pickup and plays the pickup sound.
s32 YS__PRIZEEFFECT_PO__phase_move_po08(S* o) asm("YS__PRIZEEFFECT_PO__phase_move_po08");
s32 YS__PRIZEEFFECT_PO__phase_move_po08(S* o) {
    if (o->t >= o->f60) {
        o->fa0 += o->fa8 * dk_vsync_func_frame_time;
        o->fac += o->fb4 * dk_vsync_func_frame_time;
    }
    f32 a = float_bucket_index_c(o->fa0);
    o->v.x = cosf(a);
    o->v.y = sinf(a);
    *(s32*)&o->v.z = 0;
    scl(&o->v, o->fac);
    V4* q = &o->v70;
    add(&o->v, q);
    if (o->f68 < o->t) {
        if (YS__PRIZEOBJ__VTABLE_PRIZE_PO__check_get(o)) {
            ObjA* c = func_002d1260();
            sub(q, (V4*)((YsObjMatrix*)c->vt->get(c))->trans);
            o->v70.w = nrm(q);
            o->t = ys_prizeeffect_po_get_param_a;
            o->state = (void*)func_001cb8a0;
            ti_mini_game_current->vt->f(ti_mini_game_current, 1, *o->p4c);
            YS__PRIZEEFFECT_PO__play_se(o);
            return 1;
        }
    }
    o->t += dk_vsync_func_frame_time;
    if (o->t < o->f64) return 1;
    return (u8)(minigame_current_call_slot32_thunk(o) ^ 1);
}
}  // namespace n001cb8c0

// ---- 001cba90 gap: calls 001cb8c0 and returns its result
namespace n001cba90 {
s32 YS__PRIZEEFFECT_PO__phase_move_po08(void*) asm("YS__PRIZEEFFECT_PO__phase_move_po08");
s32 func_001cba90(void* p) asm("func_001cba90");
s32 func_001cba90(void* p) {
    struct NoTail { ~NoTail() {} } n;
    return YS__PRIZEEFFECT_PO__phase_move_po08(p);
}
}  // namespace n001cba90

// ---- 001cbab0 from src/anon/auto80_199_queue.cpp
namespace n001cbab0 {
// Pickup check for a minigame prize: if its owner object still exists and the prize is
// active (flag 1), asks the owner (vtable slot 42) whether it got the prize; otherwise
// returns 0.
u32 YS__PRIZEOBJ__VTABLE_PRIZE_PO__check_get(Arg* a0) asm("_Z40YS__PRIZEOBJ__VTABLE_PRIZE_PO__check_getP3Arg");
u32 YS__PRIZEOBJ__VTABLE_PRIZE_PO__check_get(Arg* a0) {
    Obj* s0 = (Obj*)func_002d1260(a0);
    u32 result = 0;

    if (YS__OBJ__is_exist((u32)s0) == 0) {
        return result;
    }

    if ((a0->flags & 1u) == 0) {
        return result;
    }

    VirtFn fn = (VirtFn)s0->vtbl[42];
    result = fn(s0, a0);
    return result;
}
}  // namespace n001cbab0

// ---- 001cbb18 from src/anon/tiny_jal_wrappers_reloc.cpp
namespace n001cbb18 {
u32 YS__PRIZE__PRIZE(u32, u32, u32, u32) asm("_Z16YS__PRIZE__PRIZEjjjj");
extern u8 ys_prize_po_vtable asm("ys_prize_po_vtable");
// Prize manager base constructor for the 100 Acre Wood minigames: builds the base prize
// manager and registers its instance.
u32 YS__PRIZE_PO__PRIZE_PO_base(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z27YS__PRIZE_PO__PRIZE_PO_basejjjj");
u32 YS__PRIZE_PO__PRIZE_PO_base(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r14 = 0u, r15 = 0u, r16 = 0u;
    r6 = (u32)((s32)0u + (1280));
    r7 = (u32)((s32)0u + (192));
    r16 = r4;
    r2 = YS__PRIZE__PRIZE(r4, r5, r6, r7);
    r15 = (u32)&ys_prize_po_vtable;
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    D_00351fe4_g = r16;
    return r2;
}
}  // namespace n001cbb18

// ---- 001cbb58 from src/anon/tiny_jal_wrappers_reloc.cpp
namespace n001cbb58 {
u32 YS__PRIZE__PRIZE(u32, u32, u32, u32) asm("_Z16YS__PRIZE__PRIZEjjjj");
extern u8 ys_prize_po_vtable asm("ys_prize_po_vtable");
// Prize manager constructor for the 100 Acre Wood minigames: builds the base prize
// manager and registers its instance.
u32 YS__PRIZE_PO__PRIZE_PO(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22YS__PRIZE_PO__PRIZE_POjjjj");
u32 YS__PRIZE_PO__PRIZE_PO(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r14 = 0u, r15 = 0u, r16 = 0u;
    r6 = (u32)((s32)0u + (1280));
    r7 = (u32)((s32)0u + (192));
    r16 = r4;
    r2 = YS__PRIZE__PRIZE(r4, r5, r6, r7);
    r15 = (u32)&ys_prize_po_vtable;
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    D_00351fe4_g = r16;
    return r2;
}
}  // namespace n001cbb58

// ---- 001cbb98 from src/anon/tiny_auto80_fptr4.cpp
namespace n001cbb98 {
u32 func_001a4e30(u32, u32, u32, u32) asm("_Z13func_001a4e30jjjj");
extern u8 ys_prize_po_vtable asm("ys_prize_po_vtable");
// Prize manager (100 Acre Wood) destructor (base): clears the instance pointer and runs
// the base destructor.
u32 YS__PRIZE_PO__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23YS__PRIZE_PO__dtor_basejjjj");
u32 YS__PRIZE_PO__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r13, r14;
    r14 = (u32)&ys_prize_po_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r14;
    D_00351fe4_g = 0u;
    u32 (*fp_call4_001a4e30)(u32, u32, u32, u32) = func_001a4e30;
    r2 = fp_call4_001a4e30(r4, r5, r6, r7);
    return r2;
}
}  // namespace n001cbb98

// ---- 001cbbc8 from src/anon/tiny_auto80_fptr4.cpp
namespace n001cbbc8 {
u32 func_001a4e30(u32, u32, u32, u32) asm("_Z13func_001a4e30jjjj");
extern u8 ys_prize_po_vtable asm("ys_prize_po_vtable");
// Prize manager (100 Acre Wood) destructor: clears the instance pointer and runs the
// base destructor.
u32 YS__PRIZE_PO__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z18YS__PRIZE_PO__dtorjjjj");
u32 YS__PRIZE_PO__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r13, r14;
    r14 = (u32)&ys_prize_po_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r14;
    D_00351fe4_g = 0u;
    u32 (*fp_call4_001a4e30)(u32, u32, u32, u32) = func_001a4e30;
    r2 = fp_call4_001a4e30(r4, r5, r6, r7);
    return r2;
}
}  // namespace n001cbbc8

// ---- 001cbbf8 from src/anon/batch_w14.cpp
namespace n001cbbf8 {
void func_00105110(void*) asm("func_00105110");
void func_001a4e30(void*) asm("func_001a4e30");
extern void* ys_prize_po_vtable[] asm("ys_prize_po_vtable");
extern void* ys_prize_po_instance asm("ys_prize_po_instance");
// 100 Acre Wood prize destructor: clears its global instance and frees the prize.
void YS__PRIZE_PO__dtor_delete(u8* p) asm("YS__PRIZE_PO__dtor_delete");
void YS__PRIZE_PO__dtor_delete(u8* p) {
    *(void**)p = ys_prize_po_vtable;
    ys_prize_po_instance = 0;
    func_001a4e30(p);
    func_00105110(p);
}
}  // namespace n001cbbf8

// ---- 001cbc38 gap: vtable 0x351ff0 last slot
namespace n001cbc38 {
s32 YS__PRIZEOBJ__VTABLE_PRIZE_PO__check_get(void*) asm("_Z40YS__PRIZEOBJ__VTABLE_PRIZE_PO__check_getP3Arg");
s32 func_001cbc38(void* self, void* o) asm("func_001cbc38");
s32 func_001cbc38(void* self, void* o) {
    return YS__PRIZEOBJ__VTABLE_PRIZE_PO__check_get(o);
}
}  // namespace n001cbc38

// ---- 001cbc50 from src/anon/batch_w66.cpp
namespace n001cbc50 {
u8* YS__SIZEBLOCK__alloc(u8*, s32, void*) asm("YS__SIZEBLOCK__alloc");
void YS__PRIZEEFFECT_PO__PRIZEEFFECT_PO(u8*, u8*, u32, u32, void*, u32) asm("YS__PRIZEEFFECT_PO__PRIZEEFFECT_PO");
void func_001cab08(void) asm("func_001cab08");
// 100 Acre Wood prize: takes a block from the prize pool and creates a prize effect in it; null when the pool is
// full.
u8* YS__PRIZE_PO__appear(u8* p, u32 a, u32 b, u32 c) asm("YS__PRIZE_PO__appear");
u8* YS__PRIZE_PO__appear(u8* p, u32 a, u32 b, u32 c) {
    YsPrizePoBlock* q = &((YsPrizePo*)p)->pool->block;
    if (!q->field_8) return 0;
    u8* v = YS__SIZEBLOCK__alloc((u8*)q, 192, __builtin_return_address(0));                      
    YS__PRIZEEFFECT_PO__PRIZEEFFECT_PO(v, p, a, b, (void*)func_001cab08, c);
    return v;
}
}  // namespace n001cbc50

// ---- 001cbcf0 from src/anon/batch_w3712.cpp
namespace n001cbcf0 {
struct QWord {
    f32 x, y, z, w;
} __attribute__((aligned(16)));
struct Mtx { QWord r[4]; };
struct Obj { u8 pad[16]; void* fn; u8 pad2[20]; s32 flags; };
static inline void MulMV(const Mtx* m, const QWord* v, QWord* r)
{
    asm volatile("lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\t"
        "vmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)"
        : : "r"(r), "r"(m), "r"(v) : "memory");
}
static inline void VAdd(QWord* r, const QWord* a, const QWord* b)
{
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
        : : "r"(r), "r"(a), "r"(b) : "memory");
}
static inline QWord* SetV(QWord* d, f32 x, f32 y, f32 z, f32 w)
{
    d->x = x; d->y = y; d->z = z; d->w = w;
    return d;
}
extern s32 ys_prize_po_instance asm("ys_prize_po_instance");
extern s32 ti_mini_game_current asm("ti_mini_game_current");
extern QWord ys_prize_po_table[] asm("ys_prize_po_table");
void D_001cab08(void) asm("D_001cab08");
void fmatrix_set_identity(Mtx*) asm("fmatrix_set_identity");
void func_0011b7b0(Mtx*, void*) asm("func_0011b7b0");
f32 YS__PRIZE_PO__table_field4(s32) asm("YS__PRIZE_PO__table_field4");
Obj* YS__PRIZE_PO__appear(s32, QWord*, QWord*, s32) asm("YS__PRIZE_PO__appear");
s32 func_002ceb08(void) asm("func_002ceb08");
// Spawns Hundred Acre Wood prize type `i` below position `p` rotated by `rot`, with the
// default move routine; in minigame mode 2 it also flags it. Returns the prize or null.
Obj* YS__PRIZE_PO__Appear(QWord* p, void* rot, s32 i) asm("YS__PRIZE_PO__Appear");
Obj* YS__PRIZE_PO__Appear(QWord* p, void* rot, s32 i) {
    Obj* r = 0;
    if (ys_prize_po_instance) {
        Mtx m;
        fmatrix_set_identity(&m);
        func_0011b7b0(&m, rot);
        QWord t;
        QWord v;
        MulMV(&m, SetV(&v, 0.0f, -YS__PRIZE_PO__table_field4(i), 0.0f, 0.0f), &t);
        VAdd(&v, p, &t);
        Obj* o = YS__PRIZE_PO__appear(ys_prize_po_instance, &ys_prize_po_table[i], &v, 0);
        o->fn = (void*)D_001cab08;
        o->flags |= 1;
        if (ti_mini_game_current && func_002ceb08() == 2) o->flags |= 2;
        r = o;
    }
    return r;
}
}  // namespace n001cbcf0

// ---- 001cbe30 from src/anon/batch_w2433.c
namespace n001cbe30 {
u8* YS__PRIZE_PO__appear(s32, void*, s32, s32) asm("YS__PRIZE_PO__appear");
u32 YS__PRIZEEFFECT_PO__PhaseMovePO06Rot(u32, u32, u32, u32) asm("YS__PRIZEEFFECT_PO__PhaseMovePO06Rot");
u32 YS__PRIZEEFFECT_PO__PhaseMovePO06Fall(u32, u32, u32, u32) asm("YS__PRIZEEFFECT_PO__PhaseMovePO06Fall");
extern s32 ys_prize_po_instance asm("ys_prize_po_instance");
extern u8 ys_prize_po_table[] asm("ys_prize_po_table");
typedef struct W2433_O { u8 pad[0x10]; void* fn; u8 pad2[0x28 - 0x14]; u32 fl; } W2433_O;
// Spawns a po06 minigame prize of type `a1` at `a0` with the spinning (`a2` 0) or
// falling (1) move routine. Returns the prize or null.
W2433_O* YS__PRIZE_PO__AppearForPO06(s32 a0, s32 a1, s32 a2) asm("YS__PRIZE_PO__AppearForPO06");
W2433_O* YS__PRIZE_PO__AppearForPO06(s32 a0, s32 a1, s32 a2) {
    W2433_O* r = 0;
    if (ys_prize_po_instance != 0) {
        W2433_O* o = (W2433_O*)YS__PRIZE_PO__appear(ys_prize_po_instance, ys_prize_po_table + a1 * 16, a0, 0);
        switch (a2) {
        case 0:
        default:
            o->fn = (void*)YS__PRIZEEFFECT_PO__PhaseMovePO06Rot;
            break;
        case 1:
            o->fn = (void*)YS__PRIZEEFFECT_PO__PhaseMovePO06Fall;
            break;
        }
        o->fl |= 1;
        r = o;
    }
    return r;
}
}  // namespace n001cbe30

// ---- 001cbeb8 from src/anon/batch_w37.cpp
namespace n001cbeb8 {
extern void* ys_prize_po_instance asm("ys_prize_po_instance");
extern u8 ys_prize_po_table[] asm("ys_prize_po_table");
u8* YS__PRIZE_PO__appear(void*, void*, void*, u32) asm("YS__PRIZE_PO__appear");
void func_001cba90(void) asm("func_001cba90");
// 100 Acre Wood minigame: makes prize `i` appear for minigame po_08 with its own phase
// function.
u8* YS__PRIZE_PO__AppearForPO08(void* a, s32 i) asm("YS__PRIZE_PO__AppearForPO08");
u8* YS__PRIZE_PO__AppearForPO08(void* a, s32 i) {
    u8* r = 0;
    void* m = ys_prize_po_instance;
    if (m) {
        u8* v = YS__PRIZE_PO__appear(m, (YsPoTableEntry*)ys_prize_po_table + i, a, 0);
        ((YsPrizeEffect*)v)->phase_fn = (u32)func_001cba90;
        ((YsPrizeEffect*)v)->flags |= 3;
        r = v;
    }
    return r;
}
}  // namespace n001cbeb8

// ---- 001cbf20 from src/anon/batch_w1669.cpp
namespace n001cbf20 {
extern f32 ys_prizeeffect_po_get_param_b asm("ys_prizeeffect_po_get_param_b");
void unit_001ca8e0__static_init_destruct(u32 a0, u32 a1) asm("unit_001ca8e0__static_init_destruct");
void unit_001ca8e0__static_init_destruct(u32 a0, u32 a1) {
    if (a1 == 0xffff && a0 == 1) { ys_prizeeffect_po_get_param_b = 4.7123885f; }
}
}  // namespace n001cbf20

// ---- 001cbf50 from src/anon/batch_w62.cpp
namespace n001cbf50 {
// Wraps an angle into the range -pi to pi.
f32 float_bucket_index_c(f32 a) asm("float_bucket_index_c");
f32 float_bucket_index_c(f32 a) {                         
    if (0.0f < a) {
        if (3.14159274f < a) {
            do a -= 6.28318548f; while (3.14159274f < a);
        }
    } else {
        while (a < -3.14159274f) a += 6.28318548f;
    }
    return a;
}
}  // namespace n001cbf50

// ---- 001cbfe8 gap: _GLOBAL__I_ stub of this file (static init 0x1cbf20)
namespace n001cbfe8 {
void unit_001ca8e0__static_init_destruct(u32, u32) asm("unit_001ca8e0__static_init_destruct");
void func_001cbfe8() asm("func_001cbfe8");
void func_001cbfe8() {
    unit_001ca8e0__static_init_destruct(1, 0xffff);
}
}  // namespace n001cbfe8

