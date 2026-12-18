/*
 * System overview: one particle program of the ryj effect system (tail/trail shapes).
 * What it does in the game: pppKeShpTail2X updates a trail shape: each point moves toward the one
 *   before it, then the matrix is applied, giving the streaks behind moving effects.
 * Connections: the older version pppKeShpTail2 (unit_001f8dd0.cpp).
 */
// Linked unit 0x001ff110-0x001ff350.
#include "../common/types.h"

// 001ff110 (was src/anon/batch_w321.cpp)
namespace n001ff110 {
struct V16 { f32 x, y, z, w; };
struct E2 { u8 n; u8 cur; u16 f2; u16 f4; u16 f6; u8 pad[8]; V16 arr[1]; };
struct K8 { u16 f0; u16 f2; s8 f4; u8 f5; u16 f6; };
struct T1 { u8 p[6]; s16 f6; u8 p2[8]; K8 k[1]; };
struct A0 { u8 p[12]; s32 fc; u8 p2[141]; u8 f157; };
struct A1 { u8 p[4]; s32 f4; u16 f8; u8 p2[20]; u8 f30; u8 p3[4]; u8 f35; u8 p4[2]; u8 f38; };
struct A2 { u8 p[12]; s32* fc; };
struct G0 { u8 p[168]; u64 f168; };
struct G8 { u8 p[64]; V16 f64; };
union U4 { T1* t; u8 c; };
struct G4b { u8 p[20]; U4* f20; };
extern s32 ppp_stop asm("ppp_stop");
extern G0* ppp_part_mng asm("ppp_part_mng");
extern G4b* ppp_data_header asm("ppp_data_header");
extern G8* ppp_cur_pobj asm("ppp_cur_pobj");
extern V16 ppp_part_matrix asm("ppp_part_matrix");
void sceVu0ApplyMatrix(V16*, V16*, V16*) asm("sceVu0ApplyMatrix");
void sceVu0CopyVector(V16*, V16*) asm("sceVu0CopyVector");
// memcpy16
void KeVu0CopyVecXYZ(V16*, V16*) asm("KeVu0CopyVecXYZ");
// Particle program: updates a tail shape (version 2X), moving each point toward the
// previous one and applying the matrix.
/*TARGET 001ff110*/
void pppKeShpTail2X(A0* a, A1* b, A2* c) asm("pppKeShpTail2X");
void pppKeShpTail2X(A0* a, A1* b, A2* c)
{
    V16 tmp;
    E2* e;
    s32 i;
    V16* p;
    u8 cur;
    if (ppp_stop != 0) return;
    if (ppp_part_mng->f168 & 0xff0000ff00LL) return;
    e = (E2*)((u8*)a + *c->fc + 160);
    if (a->fc == 0 && a->f157 == 0) {
        if (b->f38 != 0) { sceVu0ApplyMatrix(&tmp, &ppp_part_matrix, &ppp_cur_pobj->f64); tmp.w = 1.0f; }
        else { sceVu0CopyVector(&tmp, &ppp_cur_pobj->f64); tmp.w = 1.0f; }
        for (i = e->n, p = e->arr; i > 0; i--, p++) sceVu0CopyVector(p, &tmp);  // memcpy16
    }
    if (e->cur == 0) e->cur = e->n;
    e->cur--;
    if (b->f38 != 0) {
        sceVu0ApplyMatrix(&e->arr[e->cur], &ppp_part_matrix, &ppp_cur_pobj->f64);
        e->arr[e->cur].w = 1.0f;
    } else {
        KeVu0CopyVecXYZ(&e->arr[e->cur], &ppp_cur_pobj->f64);  // vec3_copy
    }
    {
        T1* t = ((U4*)((u8*)ppp_data_header->f20 + (b->f4 << 3)))->t;
        K8* k = &t->k[e->f6 = e->f4];
        e->f2 += b->f8;
        if (e->f2 < (s16)k->f2) return;
        e->f2 -= k->f2;
        if (++e->f4 < t->f6) return;
        if (k->f4 & 0x80) { e->f4 = 0; e->f2 = 0; return; }
        e->f4--; e->f2 = 0;
    }
}
}  // namespace n001ff110

