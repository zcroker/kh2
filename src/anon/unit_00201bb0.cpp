/*
 * System overview: two helpers of the ryj particle polygon ("shipoly") code.
 * What it does in the game: ryj_shipoly_line_ends computes the two end points of a particle line,
 *   moved by the object matrix and, when flagged, the part matrix; ryj_shipoly_uv_rect gives the
 *   texture rectangle of a particle.
 * Connections: the rest of the shipoly code (unit_001fb350.cpp).
 */
// Linked unit 0x00201bb0-0x00201d60 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
typedef unsigned int u128 __attribute__((mode(TI)));

// 00201bb0 (was src/anon/batch_w77.cpp)
namespace n00201bb0 {
extern u8* ppp_cur_pobj asm("ppp_cur_pobj");
extern u8 ppp_part_matrix asm("ppp_part_matrix");
void sceVu0ApplyMatrix(f32*, void*, f32*) asm("sceVu0ApplyMatrix");
struct ShiPolyV { u8 p0[16]; f32 f_10; };
// Computes the two end points of a particle line (half the length above and below),
// moved by the current object matrix and, when flagged, the part matrix.
/*TARGET 00201bb0*/
void ryj_shipoly_line_ends(u8* p, f32* v1, f32* v2) asm("ryj_shipoly_line_ends");
void ryj_shipoly_line_ends(u8* p, f32* v1, f32* v2)
{
    f32 t[4];
    f32 a = ((ShiPolyV*)p)->f_10;
    f32 k = 0.5f;
    t[0] = 0;
    t[1] = a * k;
    t[2] = 0;
    t[3] = 1.0f;
    sceVu0ApplyMatrix(v1, ppp_cur_pobj + 16, t);
    t[1] = -a * k;
    sceVu0ApplyMatrix(v2, ppp_cur_pobj + 16, t);
    if (p[21]) {
        sceVu0ApplyMatrix(v1, &ppp_part_matrix, v1);
        sceVu0ApplyMatrix(v2, &ppp_part_matrix, v2);
    }
}
}  // namespace n00201bb0

// 00201ca0 (was src/anon/batch_w76.cpp)
namespace n00201ca0 {
/*TARGET 00201ca0*/
// 0x001fb9a8: definition moved into src/anon/unit_001fb350.cpp

void ryj_shipoly_uv_rect(u8* p, s32* x, s32* w, s32* y, s32* h) asm("ryj_shipoly_uv_rect");
// 0x001fb9a8: definition moved into src/anon/unit_001fb350.cpp

void ryj_shipoly_uv_rect(u8* p, s32* x, s32* w, s32* y, s32* h)
{
    s32 ox = 0;
    s32 wv = 4096;
    s32 hv = 4096;
    switch (p[22]) {
    case 1: wv = 2048; break;
    case 2: wv = 1024; break;
    }
    switch (p[23]) {
    case 1: hv = 2048; break;
    case 2: hv = 1024; break;
    }
    switch (p[24]) {
    case 1: ox = 1024; wv += 1024; break;
    case 2: ox = 2048; wv += 2048; break;
    case 3: ox = 3072; wv += 3072; break;
    }
    *x = ox + 16;
    *w = wv - 16;
    *y = 16;
    *h = hv - 16;
}
}  // namespace n00201ca0

