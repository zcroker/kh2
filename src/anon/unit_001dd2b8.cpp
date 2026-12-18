/*
 * System overview: the update side of the effect manager (ryj::EFFECT).
 * What it does in the game: CalcTask runs the effect update with the current camera unless effects
 *   are stopped or not loaded; Calc updates one effect per frame (camera position, part matrix,
 *   frame time, timers, then its particles); ryj::qsort_effect quicksorts effect ids by float keys
 *   in descending order (probably by depth for drawing).
 * Connections: kn::Camera, dk_vsync_func_frame_time, pppDeleteMng and the particle managers; the
 *   draw and end tasks are in unit_001dd920.cpp. Globals: D_00352b00.
 */
#include "../common/types.h"
#include "../ryj/effect.hpp"
#include "../ryj/effect_data.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../kn/fvector.hpp"
#include "tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "tiny_auto80_solver_structs.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"

// ---- 001dd2b8 from src/anon/batch_w44.cpp
namespace n001dd2b8 {
void* kn__getProjection(s32) asm("kn__getProjection");
void* kn__getCamera(s32) asm("kn__getCamera");
void ryj__EFFECT__Calc(void*, void*, s32) asm("ryj__EFFECT__Calc");
extern u8 ryj_effect_tex_common_loaded asm("ryj_effect_tex_common_loaded");
extern u8 ryj_effect_task_stopped asm("ryj_effect_task_stopped");
// Effect update task: runs the effect update with the current camera unless effects are stopped or not loaded.
void ryj__EFFECT__CalcTask(void) asm("ryj__EFFECT__CalcTask");
void ryj__EFFECT__CalcTask(void) {
    if (ryj_effect_task_stopped) return;
    if (!ryj_effect_tex_common_loaded) return;
    void* a = kn__getProjection(0);                   
    ryj__EFFECT__Calc(a, kn__getCamera(0), 1);
}
}  // namespace n001dd2b8

// ---- 001dd320 from src/anon/batch_w2045.cpp
namespace n001dd320 {
struct W2045_M44 {
    f32 m[16];
    W2045_M44() {}
                                           
    W2045_M44& operator=(const W2045_M44& o) {
        asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)" : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct W2045_V4 { f32 v[4]; } __attribute__((aligned(16)));
struct W2045_Obj { u8 pad[8]; s32 flags; u8 pad2[16]; s32 h; u8 pad3[8]; W2045_Obj* next; };
struct W2045_Arg1 { u8 pad[16]; W2045_M44 m; };
W2045_M44* func_00106ad0(s32) asm("func_00106ad0");
void kn__Camera__getPosition(W2045_Arg1*, W2045_V4*) asm("kn__Camera__getPosition");
void kn__Camera__getReference(W2045_Arg1*, W2045_V4*) asm("kn__Camera__getReference");
void func_00143f78(void*, W2045_V4*) asm("func_00143f78");
void copy_quad4_if_diff(void*, W2045_M44*) asm("copy_quad4_if_diff");
void qwbuf_reset_get_base(void) asm("qwbuf_reset_get_base");
void zero_global_byte_f(void) asm("zero_global_byte_f");
s32 state_gate_flags(W2045_Obj*) asm("state_gate_flags");
s32 ryj_effect_is_blocked_or_hidden(W2045_Obj*) asm("ryj_effect_is_blocked_or_hidden");
s32 func_001dc9d0(W2045_Obj*) asm("func_001dc9d0");
s32 func_001dc9e0(W2045_Obj*) asm("func_001dc9e0");
void ryj__EFFECT__set_ppp_reference(W2045_Obj*) asm("ryj__EFFECT__set_ppp_reference");
void ryj__EFFECT__fade(W2045_Obj*) asm("ryj__EFFECT__fade");
s32 ryj__EFFECT__is_draw(W2045_Obj*) asm("ryj__EFFECT__is_draw");
s32 ryj__EFFECT__is_visible(W2045_Obj*, u8) asm("ryj__EFFECT__is_visible");
void pppStopParticle(s32, s32) asm("pppStopParticle");
void pppSetUp(s32) asm("pppSetUp");
void ppp_dec_timers_and_reset_current(void) asm("ppp_dec_timers_and_reset_current");
s32 pppPartCalc(s32, s32) asm("pppPartCalc");
void ppp_part_calc_end_nop(void) asm("ppp_part_calc_end_nop");
void pppDeleteMng(s32) asm("pppDeleteMng");
void pppSetPartMatrix(W2045_M44*, s32, W2045_V4*, W2045_V4*) asm("pppSetPartMatrix");
void pppSetFrameTime(f32) asm("pppSetFrameTime");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
extern W2045_Obj* ryj_effect_list asm("ryj_effect_list");
extern u8 D_00352b00[] asm("D_00352b00");
static inline bool w2045_flag26(W2045_Obj* o) { u8 b = (o->flags >> 26) & 1; return b; }
struct W2045_V4b { f32 x, y, z, w; } __attribute__((aligned(16)));
// Per-frame update of an effect: takes the camera position, sets the part matrix and
// frame time, counts down the timers and runs its particles. `a0` and `a2` probably pick
// the effect and its mode.
void ryj__EFFECT__Calc(s32 a0, W2045_Arg1* a1, u8 a2) asm("ryj__EFFECT__Calc");
void ryj__EFFECT__Calc(s32 a0, W2045_Arg1* a1, u8 a2) {
    W2045_V4 v0;
    W2045_V4 v1;
    W2045_M44 m;
    W2045_M44 r;
    kn__Camera__getPosition(a1, &v0);
    kn__Camera__getReference(a1, &v1);
    pppSetPartMatrix(&a1->m, a0, &v0, &v1);
    m = *func_00106ad0(a0);
    asm volatile(
        "lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\t"
        "lqc2 $vf5, 0(%2)\n\tlqc2 $vf6, 16(%2)\n\tlqc2 $vf7, 32(%2)\n\tlqc2 $vf8, 48(%2)\n\t"
        "vmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\t"
        "vmulax.wxyz ACC, $vf1, $vf6x\n\tvmadday.wxyz ACC, $vf2, $vf6y\n\tvmaddaz.wxyz ACC, $vf3, $vf6z\n\tvmaddw.wxyz $vf6, $vf4, $vf6w\n\t"
        "vmulax.wxyz ACC, $vf1, $vf7x\n\tvmadday.wxyz ACC, $vf2, $vf7y\n\tvmaddaz.wxyz ACC, $vf3, $vf7z\n\tvmaddw.wxyz $vf7, $vf4, $vf7w\n\t"
        "vmulax.wxyz ACC, $vf1, $vf8x\n\tvmadday.wxyz ACC, $vf2, $vf8y\n\tvmaddaz.wxyz ACC, $vf3, $vf8z\n\tvmaddw.wxyz $vf8, $vf4, $vf8w\n\t"
        "sqc2 $vf5, 0(%0)\n\tsqc2 $vf6, 16(%0)\n\tsqc2 $vf7, 32(%0)\n\tsqc2 $vf8, 48(%0)"
        : : "r"(&r), "r"(&m), "r"(&a1->m) : "memory");
    copy_quad4_if_diff(D_00352b00, &r);
    if (a2) func_00143f78(D_00352b00, &v0);
    pppSetFrameTime(dk_vsync_func_frame_time);
    qwbuf_reset_get_base();
    ppp_dec_timers_and_reset_current();
    W2045_Obj* next;
    for (W2045_Obj* o = ryj_effect_list; o; o = next) {
        next = o->next;
        if (func_001dc9d0(o) && !w2045_flag26(o) && ryj__EFFECT__is_draw(o)) {
            if (o->h) {
                pppStopParticle(o->h, ryj_effect_is_blocked_or_hidden(o));
                ryj__EFFECT__set_ppp_reference(o);
                pppSetUp(o->h);
                if (!pppPartCalc(o->h, ryj__EFFECT__is_visible(o, a2))) {
                    pppDeleteMng(o->h);
                    o->h = 0;
                    o->flags |= 0x10000;
                }
            }
            if (func_001dc9e0(o) && !state_gate_flags(o)) ryj__EFFECT__fade(o);
        }
    }
    ppp_part_calc_end_nop();
    zero_global_byte_f();
}
}  // namespace n001dd320

// ---- 001dd568 from src/anon/batch_w96.cpp
namespace n001dd568 {
union FU_w96 { f32 f; u32 u; };
// Quicksorts effect ids `ids` by their float keys `keys` in descending order, between
// `lo` and `hi`. Probably used to sort effects by depth.
void ryj__qsort_effect(u32* ids, FU_w96* keys, s32 lo, s32 hi) asm("ryj__qsort_effect");
void ryj__qsort_effect(u32* ids, FU_w96* keys, s32 lo, s32 hi) {
    s32 i = lo;
    s32 j = hi;
    f32 pivot = keys[(lo + hi) / 2].f;
    for (;;) {
        while (pivot < keys[i].f) i++;
        while (keys[j].f < pivot) j--;
        if (i >= j) break;
        {
            f32 t = keys[i].f;
            u32 u;
            keys[i].f = keys[j].f;
            keys[j].f = t;
            u = ids[i];
            ids[i] = ids[j];
            ids[j] = u;
        }
        i++;
        j--;
    }
    if (lo < i - 1) ryj__qsort_effect(ids, keys, lo, i - 1);
    if (j + 1 < hi) ryj__qsort_effect(ids, keys, j + 1, hi);
}
}  // namespace n001dd568

