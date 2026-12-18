/*
 * System overview: particle ("ppp") oscillator programs for model effects.
 * What it does in the game: ppp_draw_mdl_loop_z_init copies the two start positions and clears the
 *   speeds and accelerations of a model effect's Z loop; pppDrawMdlLoopZ moves it each frame unless
 *   particles are stopped.
 * Globals: ppp_part_mng, ppp_stop.
 */
// Linked unit 0x001f0868-0x001f0a38 (ppp oscillator programs; one namespace per old matched source, gap functions written for the unit).
#include "../common/types.h"
#include "../tozawa/menu_sound.hpp"
#include "unit_001e8ac8_ppp.h"
#include "unit_001f0868_structs.hpp"

// 001f0868 (was src/anon/auto200_999.cpp)
namespace n001f0868 {
/*TARGET 001f0868*/



void ppp_draw_mdl_loop_z_init(u32 a0, u32 a1) asm("_Z24ppp_draw_mdl_loop_z_initjj");



// Inits the Z loop oscillator of a model effect: copies the two start positions and
// clears speeds and accelerations.
void ppp_draw_mdl_loop_z_init(u32 a0, u32 a1) {
    PppLoopZParam* in = (PppLoopZParam*)a0;
    PppLoopZWork* o = (PppLoopZWork*)a1;
    volatile PppLoopZWork* vo = (volatile PppLoopZWork*)a1;
    f32 f1 = in->pos;
    f32 z = 0.0f;
    vo->pos = f1;
    f32 f2 = ((volatile PppLoopZParam*)in)->pos2;
    vo->on = a0;
    o->pos2 = f2;
    vo->vel = z;
    o->acc2 = z;
    vo->vel2 = z;
    vo->acc = z;
}
}  // namespace n001f0868

// 001f0898 (gap, written for the unit)
// shared by the functions below (was copied into each namespace)
struct XfCtx2;
struct XfCtx2 { u8 pad[12]; s32* offs; };

namespace n001f0898 {
void func_001f0898(u8* base, XfCtx2* c) asm("func_001f0898");
void func_001f0898(u8* base, XfCtx2* c) {
    *(u32*)(base + c->offs[2] + offsetof(PppPObj, work)) = 0;
}
}  // namespace n001f0898

// 001f08b0 (gap, written for the unit)
namespace n001f08b0 {
typedef PppLoopZWork Osc;
void func_001f08b0(u8* base, XfCtx2* c) asm("func_001f08b0");
void func_001f08b0(u8* base, XfCtx2* c) {
    Osc* o = (Osc*)(base + c->offs[2] + offsetof(PppPObj, work));
    o->vel = o->acc = o->vel2 = o->acc2 = 0.0f;
}
}  // namespace n001f08b0

// 001f08d8 (gap, written for the unit)
namespace n001f08d8 {
void func_001f08d8(void) asm("func_001f08d8");
void func_001f08d8(void) {}
}  // namespace n001f08d8

// 001f08e0 (was src/anon/batch_w95.cpp)
namespace n001f08e0 {
struct Vq {
    f32 x, y, z, w;
    Vq& operator=(const Vq& s) {
        if (this != &s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&s) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline Vq operator*(const Vq& a, f32 s) {
    Vq r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "f"(s) : "$8", "memory");
    return r;
}
struct XfCtx2 { u8 pad[12]; u32* offs; };
typedef PppLoopZWork Osc;
typedef PppLoopZParam OscIn;
extern u32 ppp_stop asm("ppp_stop");
extern u32 D_01d9eab4 asm("D_01d9eab4");
extern u8* ppp_part_mng asm("ppp_part_mng");
void ppp_draw_mdl_loop_z_init(OscIn*, Osc*) asm("ppp_draw_mdl_loop_z_init");
f32 to_2f9a38(f32, f32) asm("to_2f9a38");
/*TARGET 001f08e0*/
// to_2f9a38
void pppDrawMdlLoopZ(u8* base, OscIn* in, XfCtx2* c) asm("pppDrawMdlLoopZ");
// to_2f9a38
void pppDrawMdlLoopZ(u8* base, OscIn* in, XfCtx2* c) {
    Osc* o = (Osc*)(base + c->offs[2] + offsetof(PppPObj, work));
    if (o->on == 0) ppp_draw_mdl_loop_z_init(in, o);
    if (ppp_stop) return;
    if (((PppMng*)ppp_part_mng)->flags & 0x000000ff0000ff00ULL) return;
    if (in->id == (u32)((PppPObj*)base)->id) {
        o->vel += in->a;
        o->acc += in->b;
        o->vel2 += in->c;
        o->acc2 += in->d;
    }
    if (D_01d9eab4) return;
    o->vel += o->acc;
    o->pos += o->vel;
    o->vel2 += o->acc2;
    o->pos2 += o->vel2;
    o->pos = to_2f9a38(o->pos, 32768.0f);  // to_2f9a38
    o->pos2 = to_2f9a38(o->pos2, 32768.0f);  // to_2f9a38
}
}  // namespace n001f08e0

