/*
 * System overview: particle ("ppp") helpers for the MegaBirth emitter.
 * What it does in the game: one step sets up a MegaBirth emitter (allocates its work, normalises
 *   its direction and builds its matrices if it can emit); megabirth_mul_work_matrices multiplies
 *   the work matrices unless turned off; qsort_desc_f32_idx quicksorts keys in descending order and
 *   permutes an index array alongside (probably for depth sorting).
 * Globals: ppp_part_scale, ppp_part_matrix.
 */
// Linked unit 0x00204dd8-0x00205178 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "unit_00204dd8_structs.hpp"

// 00204dd8 (was gap, written for the unit)
namespace n00204dd8 {
struct EmG { f32 m[4][4]; f32 v[4]; u8* parts; u8* p84; u8* p88; s32 count; };
struct CtxG { u8 pad0[12]; s32* off; };
extern u8* ppp_data_header asm("ppp_data_header");
extern f32 ppp_part_scale[3] asm("ppp_part_scale");
extern f32 D_01d9e720[4] asm("D_01d9e720");
extern f32 ppp_part_matrix[4][4] asm("ppp_part_matrix");
u8* pppAlloc(u8*, s32) asm("pppAlloc");
void fill_words(void*, s32, s32) asm("fill_words");
void sceVu0Normalize(f32*, f32*) asm("sceVu0Normalize");
void sceVu0UnitMatrix(f32 (*)[4]) asm("sceVu0UnitMatrix");
void vec3_scale_by_f12(f32, f32*, f32*) asm("vec3_scale_by_f12");
void sceVu0CopyVector(f32*, f32*) asm("sceVu0CopyVector");
void sceVu0CopyMatrix(f32 (*)[4], f32 (*)[4]) asm("sceVu0CopyMatrix");
s32 megabirth_can_emit(EmG*, u8*) asm("megabirth_can_emit");
void megabirth_update(u8*, EmG*, u8*, u8*) asm("megabirth_update");
// Sets up a "megabirth" particle emitter: allocates its work, normalises its direction
// and builds its matrices if it can emit.
void func_00204dd8(u8* base, PppMbMtxDef* d, CtxG* c) asm("func_00204dd8");
void func_00204dd8(u8* base, PppMbMtxDef* d, CtxG* c) {
    EmG* e = (EmG*)(base + c->off[2] + 160);
    u8* w = base + c->off[1] + 160;
    if (e->parts == 0) {
        e->count = d->count;
        if ((e->parts = pppAlloc(ppp_data_header, e->count * 96)) != 0)
            fill_words(e->parts, 0, e->count * 24);
        if ((u32)(d->field_cc - 1) < 3) {
            if ((e->p84 = pppAlloc(ppp_data_header, e->count << 6)) != 0)
                fill_words(e->p84, 0, e->count << 4);
        }
        if (d->has_particle_array) {
            if ((e->p88 = pppAlloc(ppp_data_header, e->count << 5)) != 0)
                fill_words(e->p88, 0, e->count << 3);
        }
        e->v[0] = d->dir[0];
        e->v[1] = d->dir[1];
        e->v[2] = d->dir[2];
        *(s32*)&e->v[3] = 0;
        sceVu0Normalize(e->v, e->v);
    }
    if (megabirth_can_emit(e, (u8*)d)) {
        switch (d->birth_type) {
        case 1: case 3: case 5: case 7: case 9:
            sceVu0UnitMatrix(e->m);
            vec3_scale_by_f12(ppp_part_scale[0], e->m[0], e->m[0]);
            vec3_scale_by_f12(ppp_part_scale[1], e->m[1], e->m[1]);
            vec3_scale_by_f12(ppp_part_scale[2], e->m[2], e->m[2]);
            sceVu0CopyVector(e->m[3], D_01d9e720);
            e->m[3][3] = 1.0f;
            break;
        case 0: case 2: case 4: case 6: case 8:
        default:
            sceVu0CopyMatrix(e->m, ppp_part_matrix);
            break;
        }
        void (*f)(u8*, EmG*, u8*, u8*) = megabirth_update;
        f(base, e, (u8*)d, w);
    }
}
}  // namespace n00204dd8

// 00204fe0 (was src/anon/auto80_199_queue.cpp)
namespace n00204fe0 {
// Particle (mega birth): multiplies the work matrices unless turned off.
/*TARGET 00204fe0*/
void megabirth_mul_work_matrices(u32 a0, u32 a1, u32 pppMbMtxDefArg, u32 a3) asm("_Z27megabirth_mul_work_matricesjjjj");
void megabirth_mul_work_matrices(u32 a0, u32 a1, u32 pppMbMtxDefArg, u32 a3) {
    PppMbMtxDef* pppMbMtxDef = (PppMbMtxDef*)pppMbMtxDefArg;
    u32 s0 = a1;
    if (pppMbMtxDef->field_cc != 0) {
        return;
    }
    sceVu0MulMatrix(a1, a3, a1 + 256);
    sceVu0MulMatrix(s0 + 64, s0 + 128, s0);
}
}  // namespace n00204fe0

// 00205040 (was src/anon/batch_w93.cpp)
namespace n00205040 {
// 0x001dd920: definition moved into src/anon/unit_001dd920.cpp

union W93IF { s32 i; f32 f; };
/*TARGET 00205040*/
// Quicksort (descending by key), permuting the index array alongside the keys.
void qsort_desc_f32_idx(W93IF* idx, f32* key, s32 lo, s32 hi) asm("qsort_desc_f32_idx");
// Quicksort (descending by key), permuting the index array alongside the keys.
void qsort_desc_f32_idx(W93IF* idx, f32* key, s32 lo, s32 hi)
{
    s32 i = lo;
    s32 j = hi;
    f32 p = key[(lo + hi) / 2];
    for (;;) {
        while (p < key[i]) i++;
        while (key[j] < p) j--;
        if (i >= j) break;
        f32 tf = key[i]; key[i] = key[j]; key[j] = tf;
        s32 ti = idx[i].i; idx[i].i = idx[j].i; idx[j].i = ti;
        i++;
        j--;
    }
    if (lo < i - 1) qsort_desc_f32_idx(idx, key, lo, i - 1);
    if (j + 1 < hi) qsort_desc_f32_idx(idx, key, j + 1, hi);
}
}  // namespace n00205040

