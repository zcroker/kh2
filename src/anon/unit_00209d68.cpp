/*
 * System overview: particle ("ppp") programs that set up part matrices, plus emitter filters.
 * What it does in the game: pppRyjDrawMatrixWorldDtt(Con) and pppRyjDrawDrawMatrixWorldDtt build a
 *   part's world and view matrices (translation into camera space, axes scaled, then projected) or
 *   copy the world matrix and part scale into the particle's work area; a setup step clears eight
 *   work vectors; megabirth_filter_can_emit says whether an emitter may emit now and
 *   megabirth_filter_rand_spread_s8 returns a random signed spread; a VU0 random routine steps the
 *   generator five times.
 * Globals: ppp_camera_matrix, ppp_proj_matrix.
 */
// Linked unit 0x00209d68-0x0020a090 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "unit_001fb350_obj.h"     // PppCmd
#include "unit_0020ad28_structs.hpp"  // PppMbBirthDef, PppMbEmit

// 00209d68 (was gap, written for the unit)
namespace n00209d68 {
typedef unsigned int u128g __attribute__((mode(TI)));
// Particle program setup: clears eight work vectors.
void func_00209d68(u8* base, u8* c) asm("func_00209d68");
void func_00209d68(u8* base, u8* c) {
    u128g* p = (u128g*)(base + (*(s32**)(c + 12))[2] + 160);
    s32 i;
    for (i = 0; i < 8; i++) *p++ = 0;
}
void func_00209da8(void) asm("func_00209da8");
void func_00209da8(void) {}
void func_00209db0(void) asm("func_00209db0");
void func_00209db0(void) {}
void func_00209db8(void) asm("func_00209db8");
void func_00209db8(void) {}
}  // namespace n00209d68

// 00209dc0 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n00209dc0 {
u32 sceVu0CopyMatrix(u32, u32, u32, u32) asm("_Z16sceVu0CopyMatrixjjjj");
extern u8 ppp_part_matrix asm("ppp_part_matrix");
// Particle draw matrix: copies the current part matrix into the part's work data (offset 224).
/*TARGET 00209dc0*/
u32 pppRyjDrawMatrixWorldDttCon(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z27pppRyjDrawMatrixWorldDttConjjjj");
u32 pppRyjDrawMatrixWorldDttCon(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, result, workOfs, cmdData;
    cmdData = *(u32*)((u32)r5 + (s32)(12));
    workOfs = *(u32*)((u32)cmdData + (s32)(4));
    r5 = (u32)&ppp_part_matrix;
    r4 = (u32)(r4 + workOfs);
    r4 = (u32)((s32)r4 + (224));
    u32 (*fp_call4_002f3f98)(u32, u32, u32, u32) = sceVu0CopyMatrix;
    result = fp_call4_002f3f98(r4, r5, r6, r7);
    return result;
}
}  // namespace n00209dc0

// 00209df0 (was src/anon/batch_w64.cpp)
// shared by the functions below (was copied into each namespace)
struct NoTail;
// An empty-destructor local keeps a cleanup pending, which stops gcc from
// turning the final call into a sibling call (as in the game's destructors).
struct NoTail { ~NoTail() {} };

namespace n00209df0 {
// ---------------------------------------------------------------------------
extern u8* ppp_cur_pobj asm("ppp_cur_pobj");
extern char ppp_camera_matrix[] asm("ppp_camera_matrix");
extern char ppp_proj_matrix[] asm("ppp_proj_matrix");
void sceVu0MulMatrix(void*, void*, void*) asm("sceVu0MulMatrix");
void sceVu0CopyMatrix(void*, void*) asm("sceVu0CopyMatrix");
// Effect part: builds its world and view matrices.
/*TARGET 00209df0*/
void pppRyjDrawDrawMatrixWorldDtt(u8* p, u32 a1, PppCmd* r) asm("pppRyjDrawDrawMatrixWorldDtt");
void pppRyjDrawDrawMatrixWorldDtt(u8* p, u32 a1, PppCmd* r) {
    NoTail nt;
    u8* b = p + r->offs[1];
    sceVu0MulMatrix(ppp_cur_pobj + 80, b + 224, ppp_cur_pobj + 16);
    sceVu0MulMatrix(ppp_cur_pobj + 80, ppp_camera_matrix, ppp_cur_pobj + 80);
    sceVu0CopyMatrix(b + 160, ppp_cur_pobj + 80);
    sceVu0MulMatrix(ppp_cur_pobj + 80, ppp_proj_matrix, ppp_cur_pobj + 80);
}
}  // namespace n00209df0

// 00209e80 (was src/anon/batch_w27.cpp)
namespace n00209e80 {
void sceVu0CopyVector(void*, void*) asm("sceVu0CopyVector");
// memcpy16
extern u32 ppp_part_pos asm("ppp_part_pos");
extern u32 ppp_part_scale asm("ppp_part_scale");
// Particle draw program: copies the world matrix and part scale into the particle's work area.
/*TARGET 00209e80*/
void pppRyjDrawMatrixWorldDttFrCon(u8* a, PppCmd* b) asm("pppRyjDrawMatrixWorldDttFrCon");
void pppRyjDrawMatrixWorldDttFrCon(u8* a, PppCmd* b) {
    NoTail g;
    u8* s = a + b->offs[1];
    sceVu0CopyVector(s + 224, &ppp_part_pos);  // memcpy16
    sceVu0CopyVector(s + 240, &ppp_part_scale);  // memcpy16
}
}  // namespace n00209e80

// 00209ed0 (was src/anon/batch_w84.cpp)
namespace n00209ed0 {
extern u8* ppp_cur_pobj asm("ppp_cur_pobj");
extern u8 ppp_camera_matrix[] asm("ppp_camera_matrix");
extern u8 ppp_proj_matrix[] asm("ppp_proj_matrix");
void sceVu0UnitMatrix(void*) asm("sceVu0UnitMatrix");
// vu_store_w_splat
void sceVu0MulMatrix(void*, void*, void*) asm("sceVu0MulMatrix");
void sceVu0ScaleVector(void*, void*, f32) asm("sceVu0ScaleVector");
// vec_scale_by_f12
void sceVu0ApplyMatrix(void*, void*, void*) asm("sceVu0ApplyMatrix");
void sceVu0CopyMatrix(void*, void*) asm("sceVu0CopyMatrix");
// Effect part world matrix (Dtt variant): translation from the part position into camera
// space, the part axes scaled, the result kept in the part and then projected.
/*TARGET 00209ed0*/
void pppRyjDrawDrawMatrixWorldDttFr(u8* a, u32, PppCmd* c) asm("pppRyjDrawDrawMatrixWorldDttFr");
void pppRyjDrawDrawMatrixWorldDttFr(u8* a, u32, PppCmd* c) {
    f32 m[16] __attribute__((aligned(16)));
    u8* s = a + (u32)c->offs[1];
    sceVu0UnitMatrix(m);  // vu_store_w_splat
    f32* v = (f32*)(s + 160);
    m[12] = v[16];
    m[13] = v[17];
    m[14] = v[18];
    sceVu0MulMatrix(m, ppp_camera_matrix, m);
    sceVu0ScaleVector(ppp_cur_pobj + 80, ppp_cur_pobj + 16, v[20]);  // vec_scale_by_f12
    sceVu0ScaleVector(ppp_cur_pobj + 96, ppp_cur_pobj + 32, v[21]);  // vec_scale_by_f12
    sceVu0ScaleVector(ppp_cur_pobj + 112, ppp_cur_pobj + 48, v[22]);  // vec_scale_by_f12
    sceVu0ApplyMatrix(ppp_cur_pobj + 128, m, ppp_cur_pobj + 64);
    sceVu0CopyMatrix(v, ppp_cur_pobj + 80);
    sceVu0MulMatrix(ppp_cur_pobj + 80, ppp_proj_matrix, ppp_cur_pobj + 80);
}
}  // namespace n00209ed0

// 00209fb8 (was src/anon/batch_w50.cpp)
namespace n00209fb8 {
union FU { u32 u; f32 f; };
/*TARGET 00209fb8*/
// VU0 random float: reseed/step R five times. Hand-written VU0 assembly.
f32 vu0_rand01_c(void) asm("vu0_rand01_c");
// VU0 random float: reseed/step R five times. Hand-written VU0 assembly.
f32 vu0_rand01_c(void) {  // vu0_rand01_c
    u32 x;
    asm volatile("addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\t"
        "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
        "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
        "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvitof0.x $vf2, $vf2\n\tvadd.x $vf1, $vf1, $vf2\n\t"
        "qmfc2 %0, $vf1" : "=r"(x) : : "$8");
    FU u;
    u.u = x;
    return u.f;
}
}  // namespace n00209fb8

// 0020a000 (was src/anon/auto80_199_queue.cpp)
namespace n0020a000 {
// Particle filter: with w the low byte of `a0`, returns rand * 2w - w/2 as a signed byte (a random
// value between -w/2 and 3w/2).
/*TARGET 0020a000*/
s32 megabirth_filter_rand_spread_s8(u32 a0) asm("_Z31megabirth_filter_rand_spread_s8j");
s32 megabirth_filter_rand_spread_s8(u32 a0) {
    u32 s0 = a0 & 0xff;
    f32 f20 = (f32)(s32)(s0 << 1);
    f32 f0 = vu0_rand01_c(a0);  // vu0_rand01_c
    f20 = f20 * f0;
    f0 = (f32)(s32)(s0 >> 1);
    f20 = f20 - f0;
    s32 result = (s32)f20;
    return (s8)result;
}
}  // namespace n0020a000

// 0020a060 (was src/anon/tiny_auto80_queue.cpp)
namespace n0020a060 {
// Particle filter: returns 1 if the emitter has parts and may emit now.
/*TARGET 0020a060*/
s32 megabirth_filter_can_emit(u8* pppMbEmit, u8* pppMbBirthDef) asm("_Z25megabirth_filter_can_emitPhS_");
s32 megabirth_filter_can_emit(u8* pppMbEmit, u8* pppMbBirthDef) {
    if (((PppMbEmit*)pppMbEmit)->parts == 0) {
        return 0;
    }
    if (((PppMbBirthDef*)pppMbBirthDef)->use_work == 0 || ((PppMbEmit*)pppMbEmit)->work != 0) {
        return 1;
    }
    return 0;
}
}  // namespace n0020a060

