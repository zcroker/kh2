/*
 * System overview: particle ("ppp") programs that build part matrices.
 * What it does in the game: an init clears the part work; one step builds the part's view matrices;
 *   pppKeDMat / pppKeDMatFr scale the part matrix by the part scale, transform its position by the
 *   view matrix, store it in the frame data and multiply by the projection; another builds the
 *   matrix from a ZYX rotation, scale and position.
 * Globals: ppp_view_matrix, ppp_proj_matrix, ppp_part_scale.
 */
// Linked unit 0x001fcaf8-0x001fcd70 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include <stdarg.h>

// 001fcaf8 (was gap)
namespace n001fcaf8 {
// Effect part init: clears its work.
void func_001fcaf8(u8* a0, u8* t) asm("func_001fcaf8");
void func_001fcaf8(u8* a0, u8* t) {
    struct S { s32 a, b, c; };
    u8* b = a0 + **(s32**)(t + 12);
    S* s = (S*)(b + 160);
    s->a = 0;
    s->b = 0;
    s->c = 0;
}
}  // namespace n001fcaf8

// 001fcb18 (was src/anon/batch_w46.cpp)
// shared by the functions below (was copied into each namespace)
struct PppPrgOffV;
struct PppPrgOffV { u32 f_0; u32 f_4; };

namespace n001fcb18 {
// 001e0750: static initialiser, now made by gcc in src/anon/unit_001e0398.cpp

// ---- 001fcb18
extern u8* ppp_cur_pobj asm("ppp_cur_pobj");
extern u8 ppp_view_matrix[] asm("ppp_view_matrix");
extern u8 ppp_proj_matrix[] asm("ppp_proj_matrix");
void sceVu0MulMatrix(u8*, u8*, u8*) asm("sceVu0MulMatrix");
void sceVu0CopyMatrix(u8*, u8*) asm("sceVu0CopyMatrix");
// Particle step: builds the part's view matrices.
/*TARGET 001fcb18*/
void pppKeDMat(u8* p, u32, u8* const q) asm("pppKeDMat");
void pppKeDMat(u8* p, u32, u8* const q) {
    u8* s = p + ((PppPrgOffV*)*(u8**)(q + 12))->f_4 + 160;
    sceVu0MulMatrix(ppp_cur_pobj + 80, ppp_view_matrix, ppp_cur_pobj + 16);
    sceVu0CopyMatrix(s, ppp_cur_pobj + 80);
    sceVu0MulMatrix(ppp_cur_pobj + 80, ppp_proj_matrix, ppp_cur_pobj + 80);
}
}  // namespace n001fcb18

// 001fcb90 (was src/anon/batch_w82.cpp)
namespace n001fcb90 {
extern f32 ppp_part_scale[3] asm("ppp_part_scale");
extern u8 ppp_view_matrix[] asm("ppp_view_matrix");
extern u8 ppp_proj_matrix[] asm("ppp_proj_matrix");
extern u8* ppp_cur_pobj asm("ppp_cur_pobj");
void sceVu0ScaleVector(u8*, u8*, f32) asm("sceVu0ScaleVector");
// vec_scale_by_f12
void sceVu0ApplyMatrix(u8*, u8*, u8*) asm("sceVu0ApplyMatrix");
void sceVu0CopyMatrix(u8*, u8*) asm("sceVu0CopyMatrix");
void sceVu0MulMatrix(u8*, u8*, u8*) asm("sceVu0MulMatrix");
// Particle program: scales the part matrix rows by the part scale, transforms its position by the
// view matrix, copies the scaled matrix into the frame data at `a0`, then multiplies it by the
// projection matrix.
/*TARGET 001fcb90*/
void pppKeDMatFr(u8* a0, u32, u8* a2) asm("pppKeDMatFr");
void pppKeDMatFr(u8* a0, u32, u8* a2)
{
    u8* p = a0 + ((PppPrgOffV*)*(u8**)(a2 + 12))->f_4 + 160;
    sceVu0ScaleVector(ppp_cur_pobj + 80, ppp_cur_pobj + 16, ppp_part_scale[0]);  // vec_scale_by_f12
    sceVu0ScaleVector(ppp_cur_pobj + 96, ppp_cur_pobj + 32, ppp_part_scale[1]);  // vec_scale_by_f12
    sceVu0ScaleVector(ppp_cur_pobj + 112, ppp_cur_pobj + 48, ppp_part_scale[2]);  // vec_scale_by_f12
    sceVu0ApplyMatrix(ppp_cur_pobj + 128, ppp_view_matrix, ppp_cur_pobj + 64);
    sceVu0CopyMatrix(p, ppp_cur_pobj + 80);
    sceVu0MulMatrix(ppp_cur_pobj + 80, ppp_proj_matrix, ppp_cur_pobj + 80);
}
}  // namespace n001fcb90


// 001fcc58 (gap, written for the unit)
namespace n001fcc58 {
extern f32* ppp_cur_pobj asm("ppp_cur_pobj");
extern f32 D_01dad8d0[] asm("D_01dad8d0");
void ppp_rot_matrix_zyx(f32*, u8*) asm("ppp_rot_matrix_zyx");
void sceVu0UnitMatrix(f32*) asm("sceVu0UnitMatrix");
void sceVu0CopyVector(f32*, f32*) asm("sceVu0CopyVector");
static inline void ScaleRow(f32* row, f32 s) {
    asm volatile("qmtc2 %2, $vf9\n\tlqc2 $vf10, 0(%1)\n\tvmulx.xyz $vf10, $vf10, $vf9x\n\tsqc2 $vf10, 0(%0)" : : "r"(row), "r"(row), "r"(s) : "memory");
}
// Particle step: builds the part's matrix from ZYX rotation, scale and position, and
// sets the current object's scale matrix and position.
void func_001fcc58(u8* o, u8* a1, u8* t) asm("func_001fcc58");
void func_001fcc58(u8* o, u8* a1, u8* t) {
    u32* d = *(u32**)(t + 12);
    f32* m = D_01dad8d0;
    u8* p0 = o + d[0];
    u8* p1 = o + d[1];
    u8* p2 = o + d[2];
    f32* tt = (f32*)(p0 + 160);
    f32* s = (f32*)(p2 + 160);
    ppp_rot_matrix_zyx(m, p1 + 160);
    ScaleRow(m, s[0]);
    ScaleRow(m + 4, s[1]);
    ScaleRow(m + 8, s[2]);
    D_01dad8d0[12] = tt[0];
    D_01dad8d0[13] = tt[1];
    D_01dad8d0[14] = tt[2];
    sceVu0UnitMatrix(ppp_cur_pobj + 4);
    ppp_cur_pobj[4] = s[0];
    ppp_cur_pobj[9] = s[1];
    ppp_cur_pobj[14] = s[2];
    sceVu0CopyVector(ppp_cur_pobj + 16, &D_01dad8d0[12]);
}
}  // namespace n001fcc58
