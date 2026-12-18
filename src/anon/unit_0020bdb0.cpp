/*
 * System overview: one particle program step of the ryj effect system.
 * What it does in the game: megabirth_model_filter_emit emits one model (3D mesh) particle from a
 *   "mega birth" emitter, with a random direction around the emitter matrix.
 * Connections: the plain particle version in unit_0020a510.cpp and the RyjMegaBirth teardown in
 *   unit_002056b8.cpp.
 */
// Linked unit 0x0020bdb0-0x0020bef8 (one namespace per old matched source; class methods in their own namespace).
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

// 0020bdb0 (was src/anon/batch_w1673.cpp)
namespace n0020bdb0 {
void megabirth_model_filter_emit(void*, void*, void*, u8*) asm("megabirth_model_filter_emit");
struct V20bdb0 { f32 x, y, z, w; };
struct I20bdb0 { V20bdb0 pos; V20bdb0 q; };
struct M20bdb0 { u8 pad[0xb8]; f32 x, y, z; u8 pad2[0xd8 - 0xc4]; f32 r0, r1; };
extern u8 ppp_camera_inv_matrix[] asm("ppp_camera_inv_matrix");
f32 vu0_rand01_b() asm("vu0_rand01_b");
void birth_2(M20bdb0*, I20bdb0*, u8*) asm("birth_2");
void sceVu0ApplyMatrix(void*, void*, void*) asm("sceVu0ApplyMatrix");
void sceVu0Normalize(void*, void*) asm("sceVu0Normalize");
void memset(void*, s32, u32) asm("memset");
// Particle program: emits one model particle from a "mega birth" emitter, with a random
// direction around the emitter matrix.
/*TARGET 0020bdb0*/
void megabirth_model_filter_emit(void* self, void* mv, void* itv, u8* buf) asm("megabirth_model_filter_emit");
void megabirth_model_filter_emit(void* self, void* mv, void* itv, u8* buf) {
    M20bdb0* m = (M20bdb0*)mv;
    I20bdb0* it = (I20bdb0*)itv;
    memset(it, 0, 0xa0);
    if (buf) memset(buf, 0, 0x20);
    V20bdb0 v;
    v.x = m->x;
    v.y = m->y;
    v.z = m->z;
    v.w = 1.0f;
    sceVu0Normalize(&it->q, &v);
    f32 r = m->r0 + m->r1;
    f32 d = r + r;
    f32 len;
    do {
        it->pos.x = d * vu0_rand01_b() - r;
        it->pos.y = d * vu0_rand01_b() - r;
        it->pos.z = d * vu0_rand01_b() - r;
        asm volatile(
            "lqc2 $vf10,0(%1)\n"
            "vmul.xyz $vf10,$vf10,$vf10\n"
            "vaddx.y $vf10,$vf10,$vf10x\n"
            "vaddy.z $vf10,$vf10,$vf10y\n"
            "vsqrt Q,$vf10z\n"
            "vwaitq\n"
            "vaddq.x $vf10,$vf0,Q\n"
            "qmfc2 %0,$vf10\n" : "=r"(len) : "r"(it));
    } while (r < len);
    it->pos.w = 1.0f;
    sceVu0ApplyMatrix(it, ppp_camera_inv_matrix, it);
    birth_2(m, it, buf);
}
}  // namespace n0020bdb0

