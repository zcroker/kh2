/*
 * System overview: crowd enemy helpers (YS::CROWD_M_EX660) and the hit message slots.
 * What it does in the game: a message handler processes the next death request on a hit message
 *   (75) and sends signal 157 when the count is reached; ActionIdle keeps a crowd member at its
 *   anchor plus an offset, queues a death request by distance and sinks it below the anchor when
 *   close to the reference point; a particle helper moves a particle and fades it out; a static
 *   init clears the 30 hit message slots (destroyed on exit).
 * Connections: YS::DEADREQUEST and YS::SIGNAL. Globals: D_01d49590, ys_deadrequest_list.
 */
#include "../common/types.h"
#include "../tozawa/cmenu_top.hpp"
#include "tiny_auto80_solver_structs.hpp"

// ---- 001c4dc8 gap: message handler (75 = hit)
namespace n001c4dc8 {
u32 get_global_byte_35d60c(void) asm("_Z22get_global_byte_35d60cjjjj");
void YS__DEADREQUEST__process_next(void) asm("YS__DEADREQUEST__process_next");
s32 global_pair_diff(void) asm("global_pair_diff");
void YS__SIGNAL__Call(s32, s32) asm("YS__SIGNAL__Call");
extern s32 D_00351608 asm("D_00351608");
// Crowd handler: on a hit message, processes the next death request and sends signal 157 when the count is
// reached.
void func_001c4dc8(void* o, s32 msg) asm("func_001c4dc8");
void func_001c4dc8(void* o, s32 msg) {
    if (msg == 75 && get_global_byte_35d60c()) {
        YS__DEADREQUEST__process_next();
        D_00351608++;
        if (global_pair_diff() == 0) YS__SIGNAL__Call(157, 0);
    }
}
}  // namespace n001c4dc8

// ---- 001c4e30 from src/anon/batch_w290.cpp
namespace n001c4e30 {
struct W290V {
    f32 x, y, z, w;
    W290V() {}
    W290V(const W290V& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    W290V& operator=(const W290V& o) { if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); return *this; }
    f32 Length() const {
        f32 r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0" : "=f"(r) : "r"(this) : "$8", "memory");
        return r;
    }
    f32 Normalize() {
        f32 r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)" : "=f"(r) : "r"(this) : "$8", "memory");
        return r;
    }
    f32 LengthSq() const {
        f32 r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0" : "=f"(r) : "r"(this) : "$8", "memory");
        return r;
    }
} __attribute__((aligned(16)));
struct W290M { W290V r[4]; };
static inline W290V operator*(const W290M& m, const W290V& v) {
    W290V r;
    asm volatile(".set noreorder\n\tlqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&m), "r"(&v) : "memory");
    return r;
}
static inline W290V operator-(const W290V& a, const W290V& b) {
    W290V r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline W290V operator+(const W290V& a, const W290V& b) {
    W290V r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
struct W290Fx { W290V pos; u8 p16[5]; s8 f21; u8 p22[26]; W290V v48; u8 p64[16]; u8 cnt; u8 idx; };
struct W290Q { f32 x, y, z, w; } __attribute__((aligned(16)));
extern W290V D_01d49590[] asm("D_01d49590");
extern W290M D_01d49610 asm("D_01d49610");
extern W290V ys_crowdobj_player_pos asm("ys_crowdobj_player_pos");
s32 get_global_byte_35d60c(W290Fx*) asm("get_global_byte_35d60c");
void YS__DEADREQUEST__Add(W290Fx*, f32) asm("YS__DEADREQUEST__Add");
// Crowd member idle step: sits at its anchor plus a per-index offset and queues a dead request by
// distance when flagged; after its countdown, unless its view depth is under 300, sinks below the
// anchor when closer than 1200 to the reference point.
void YS__CROWD_M_EX660__ActionIdle(W290Fx* o) asm("YS__CROWD_M_EX660__ActionIdle");
void YS__CROWD_M_EX660__ActionIdle(W290Fx* o) {
    W290V l;
    o->pos = o->v48 + D_01d49590[o->idx];
    l = D_01d49610 * o->v48;
    if (get_global_byte_35d60c(o)) YS__DEADREQUEST__Add(o, (o->pos - ys_crowdobj_player_pos).LengthSq());                           
    if (o->cnt) { o->cnt--; return; }
    if (l.z < 300.0f) { o->f21 = 0; return; }
    l = o->pos - ys_crowdobj_player_pos;
    o->f21 = -128;
    f32 len = l.Normalize();
    if (len < 1200.0f) o->pos.y -= (1200.0f - len) * 0.5f;
}
}  // namespace n001c4e30

// ---- 001c4ff0 gap: falling piece update (pos += vel * dt, then fade out)
namespace n001c4ff0 {
struct V4ff0 { f32 x, y, z, w; } __attribute__((aligned(16)));
static inline V4ff0 operator*(const V4ff0& a, f32 s) {
    V4ff0 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
        : : "r"(&r), "r"(&a), "f"(s) : "$8", "memory");
    return r;
}
static inline void addto(V4ff0& a, const V4ff0& b) {
    asm volatile("lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&a), "r"(&b) : "memory");
}
struct Obj4ff0 { V4ff0 pos; u8 p16[5]; u8 f21; u8 p22[42]; V4ff0 vel; u8 b80; u8 p81[3]; void* fn; };
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
// Moves a particle and fades it out after its delay.
void func_001c4ff0(Obj4ff0* o) asm("func_001c4ff0");
void func_001c4ff0(Obj4ff0* o) {
    addto(o->pos, o->vel * dk_vsync_func_frame_time);
    if (o->b80) { o->b80--; return; }
    o->f21 -= 16;
    if (o->f21 == 0) { o->f21 = 0; o->fn = 0; }
}
}  // namespace n001c4ff0

// ---- 001c5060 from src/anon/batch_w2440.cpp
namespace n001c5060 {
struct T16_w2440 { u32 w[4]; ~T16_w2440() {} } __attribute__((aligned(16)));
struct Arr_w2440 { T16_w2440 e[8]; };
struct W3_w2440 { u32 a; u32 b; f32 c; };
extern W3_w2440 D_01d49580 asm("D_01d49580");
extern W3_w2440 ys_deadrequest_list[30] asm("ys_deadrequest_list");
extern Arr_w2440 D_01d49590 asm("D_01d49590");
// Static init/destroy for the hit message system: sets the defaults and clears the 30
// slots; destroys the array on exit.
void wt_001c5060(u32 a, u32 b, u32, u32) asm("_Z35unit_001c4dc8__static_init_destructjjjj");
void wt_001c5060(u32 a, u32 b, u32, u32) {
    if (b == 0xffff && a == 1) {
        D_01d49580.a = 0;
        D_01d49580.b = 1368;
        D_01d49580.c = 64.0f;
    }
    if (b == 0xffff && a == 1) {
        W3_w2440* p = ys_deadrequest_list;
        s32 i = 29;
        do { p->b = 0; i--; p++; } while (i != -1);
    }
    if (b == 0xffff && a == 0) {
        D_01d49590.~Arr_w2440();
    }
}
}  // namespace n001c5060

// ---- 001c5128 from src/anon/tiny_wrappers_more.cpp
namespace n001c5128 {
u32 unit_001c4dc8__static_init_destruct(u32, u32, u32, u32) asm("_Z35unit_001c4dc8__static_init_destructjjjj");
u32 unit_001c4dc8__static_init(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z26unit_001c4dc8__static_initjjjj");
u32 unit_001c4dc8__static_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    return unit_001c4dc8__static_init_destruct(0x00000001u, 0x0000ffffu, a2, a3);
}
}  // namespace n001c5128

// ---- 001c5148 gap: _GLOBAL__D_ stub
namespace n001c5148 {
u32 unit_001c4dc8__static_init_destruct(u32, u32, u32, u32) asm("_Z35unit_001c4dc8__static_init_destructjjjj");
u32 func_001c5148(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_001c5148");
u32 func_001c5148(u32 a0, u32 a1, u32 a2, u32 a3) {
    return unit_001c4dc8__static_init_destruct(0, 0xffff, a2, a3);
}
}  // namespace n001c5148

