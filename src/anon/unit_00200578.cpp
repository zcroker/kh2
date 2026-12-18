/*
 * System overview: matrix helpers for the ppp/ryj particle effect system.
 * What it does in the game: builds the world matrix of an effect part: rotation in each axis
 * order (XYZ, XZY, YXZ, YZX, ZXY, ZYX), with no rotation, facing the camera (front) or the
 * "wood" variant, each with a "Con" form, plus a spline evaluator for shipoly effects.
 * Main functions: pppRyjMatrixWorldXYZ and the other axis orders, pppRyjMatrixNoRot,
 * pppRyjDrawMatrixWorld / DrawMatrixWorldFront / NoRot / Wood, ryj_shipoly_spline_eval.
 * Connections: called from the ppp effect programs (the other ppp anon units).
 */
// Linked unit 0x00200578-0x00201bb0 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "unit_00200578_structs.hpp"
typedef unsigned int u128 __attribute__((mode(TI)));

// 00200578 (was gap)
namespace n00200578 {
struct S { u64 a, b, c, d, e, f; u8 pad[496 - 48]; s32 w; s16 h; u8 p2[2]; s16 r; u8 b6; };
s32 func_002fea18(void) asm("func_002fea18");
// Effect program init: clears the part's work data and picks a random value for it.
void func_00200578(u8* self, PppCmd* t) asm("func_00200578");
void func_00200578(u8* self, PppCmd* t) {
    PppPObj* b = (PppPObj*)(self + t->offs[0]);
    S* s = (S*)b->work;
    s->b6 = 0;
    s->h = 0;
    s->w = 0;
    s->r = func_002fea18();
    *(u64*)b->work = 0;  // s->a (through b, not s)
    s->b = 0;
    s->c = 0;
    s->d = 0;
    s->e = 0;
    s->f = 0;
}
}  // namespace n00200578

// 002005d8 (was gap)
namespace n002005d8 {
struct S { u64 a, b, c, d, e, f; };
void func_002005d8(u8* self, PppCmd* t) asm("func_002005d8");
void func_002005d8(u8* self, PppCmd* t) {
    PppPObj* b = (PppPObj*)(self + t->offs[0]);
    S* s = (S*)b->work;
    *(u64*)b->work = 0;  // s->a (through b, not s)
    s->b = 0;
    s->c = 0;
    s->d = 0;
    s->e = 0;
    s->f = 0;
}
}  // namespace n002005d8

// 00200608 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n00200608 {
u32 sceVu0CopyMatrix(u32, u32, u32, u32) asm("_Z16sceVu0CopyMatrixjjjj");
extern u8 ppp_part_matrix asm("ppp_part_matrix");
/*TARGET 00200608*/
// 0x001de568: definition moved into src/anon/unit_001ddcf0.cpp

// 001e09a0: moved to src/rikeda/saveram_gumibattle.cpp

u32 pppRyjDrawMatrixWorldCon(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z24pppRyjDrawMatrixWorldConjjjj");
// 0x001de568: definition moved into src/anon/unit_001ddcf0.cpp

// 001e09a0: moved to src/rikeda/saveram_gumibattle.cpp

u32 pppRyjDrawMatrixWorldCon(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r14, r15;
    r15 = (u32)((PppCmd*)r5)->offs;
    r14 = ((u32*)r15)[1];
    r5 = (u32)&ppp_part_matrix;
    r4 = (u32)(r4 + r14);
    r4 = (u32)((PppPObj*)r4)->work;
    u32 (*fp_call4_002f3f98)(u32, u32, u32, u32) = sceVu0CopyMatrix;
    r2 = fp_call4_002f3f98(r4, r5, r6, r7);
    return r2;
}
}  // namespace n00200608

// 00200638 (was src/anon/batch_w39.cpp)
namespace n00200638 {
// A local of this type keeps gcc from turning the final call into a sibling call.
struct NoTail { ~NoTail() {} };
// 0x001db5a8: definition moved into src/anon/unit_001d9d00.cpp

// --- 00200638
extern PppPObj* ppp_cur_pobj asm("ppp_cur_pobj");
extern u8 ppp_camera_matrix[] asm("ppp_camera_matrix");
extern u8 ppp_proj_matrix[] asm("ppp_proj_matrix");
void sceVu0MulMatrix(void*, void*, void*) asm("sceVu0MulMatrix");
// Particle step: builds the part's world-view matrices from the camera.
/*TARGET 00200638*/
void pppRyjDrawMatrixWorld(u8* a, u32 unused, PppCmd* c) asm("pppRyjDrawMatrixWorld");
void pppRyjDrawMatrixWorld(u8* a, u32 unused, PppCmd* c) {
    NoTail nt;
    sceVu0MulMatrix(ppp_cur_pobj->mtx2, ppp_camera_matrix, ((PppPObj*)a)->work + c->offs[1]);
    sceVu0MulMatrix(ppp_cur_pobj->mtx2, ppp_proj_matrix, ppp_cur_pobj->mtx2);
    sceVu0MulMatrix(ppp_cur_pobj->mtx2, ppp_cur_pobj->mtx2, ppp_cur_pobj->mtx);
}
}  // namespace n00200638

// 002006b0 (was src/anon/batch_w25.cpp)
namespace n002006b0 {
// 0x001de168: definition moved into src/anon/unit_001ddcf0.cpp

extern u8 ppp_part_pos asm("ppp_part_pos");
extern u8 ppp_part_scale asm("ppp_part_scale");
u8 sceVu0CopyVector(void*, void*) asm("sceVu0CopyVector");
/*TARGET 002006b0*/
// memcpy16
s32 pppRyjDrawMatrixWorldFrontCon(u8* a, PppCmd* b) asm("pppRyjDrawMatrixWorldFrontCon");
// memcpy16
s32 pppRyjDrawMatrixWorldFrontCon(u8* a, PppCmd* b) {
    PppWorkXf200* s = (PppWorkXf200*)(((PppPObj*)a)->work + b->offs[1]);
    sceVu0CopyVector(s->pos, &ppp_part_pos);  // memcpy16
    return sceVu0CopyVector(s->scale, &ppp_part_scale);  // memcpy16
}
}  // namespace n002006b0

// 00200700 (was src/anon/batch_w78.cpp)
namespace n00200700 {
struct W78Vec {
    f32 x, y, z, w;
    W78Vec& operator=(const W78Vec& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
extern PppPObj* ppp_cur_pobj asm("ppp_cur_pobj");
void sceVu0UnitMatrix(W78Vec*) asm("sceVu0UnitMatrix");
// vu_store_w_splat
void sceVu0MulMatrix(void*, void*, void*) asm("sceVu0MulMatrix");
void sceVu0ScaleVector(f32*, f32*, f32) asm("sceVu0ScaleVector");
// vec_scale_by_f12
void sceVu0ApplyMatrix(f32*, W78Vec*, f32*) asm("sceVu0ApplyMatrix");
extern u8 ppp_camera_matrix[] asm("ppp_camera_matrix");
extern u8 ppp_proj_matrix[] asm("ppp_proj_matrix");
// Effect part world matrix (front facing): translation into camera space and the part
// axes scaled, so it always faces the camera.
/*TARGET 00200700*/
void pppRyjDrawDrawMatrixWorldFront(u8* o, u32 a1, PppCmd* a2) asm("pppRyjDrawDrawMatrixWorldFront");
void pppRyjDrawDrawMatrixWorldFront(u8* o, u32 a1, PppCmd* a2) {
    W78Vec m[4];
    u8* p = o + (u32)a2->offs[1];
    sceVu0UnitMatrix(m);  // vu_store_w_splat
    PppWorkXf200* s = (PppWorkXf200*)((PppPObj*)p)->work;
    m[3].x = s->pos[0];
    m[3].y = s->pos[1];
    m[3].z = s->pos[2];
    sceVu0MulMatrix(m, ppp_camera_matrix, m);
    sceVu0ScaleVector(ppp_cur_pobj->mtx2[0], ppp_cur_pobj->mtx[0], s->scale[0]);  // vec_scale_by_f12
    sceVu0ScaleVector(ppp_cur_pobj->mtx2[1], ppp_cur_pobj->mtx[1], s->scale[1]);  // vec_scale_by_f12
    sceVu0ScaleVector(ppp_cur_pobj->mtx2[2], ppp_cur_pobj->mtx[2], s->scale[2]);  // vec_scale_by_f12
    sceVu0ApplyMatrix(ppp_cur_pobj->mtx2[3], m, ppp_cur_pobj->mtx[3]);
    sceVu0MulMatrix(ppp_cur_pobj->mtx2, ppp_proj_matrix, ppp_cur_pobj->mtx2);
}
}  // namespace n00200700

// 002007e0 (was src/anon/batch_w26.cpp)
namespace n002007e0 {
u8 sceVu0CopyVector(void*, void*) asm("sceVu0CopyVector");
extern u8 ppp_part_pos[] asm("ppp_part_pos");
extern u8 ppp_part_scale[] asm("ppp_part_scale");
/*TARGET 002007e0*/
// 0x001de4b0: definition moved into src/anon/unit_001ddcf0.cpp

u8 pppRyjDrawMatrixWorldNoRotCon(u8* p, PppCmd* q) asm("pppRyjDrawMatrixWorldNoRotCon");
// 0x001de4b0: definition moved into src/anon/unit_001ddcf0.cpp

u8 pppRyjDrawMatrixWorldNoRotCon(u8* p, PppCmd* q) {
    PppWorkXf200* b = (PppWorkXf200*)(((PppPObj*)p)->work + q->offs[1]);
    sceVu0CopyVector(b->pos, ppp_part_pos);  // memcpy16
    return sceVu0CopyVector(b->scale, ppp_part_scale);  // memcpy16
}
}  // namespace n002007e0

// 00200830 (was src/anon/batch_w95.cpp)
namespace n00200830 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct M4 { V4 r[4]; } __attribute__((aligned(16)));
struct XfRec { f32 x, y, z, pad; f32 rx, ry, rz, pad2; f32 s[3]; };
struct XfCtx { u8 pad[12]; u32* offs; };
struct XfMat { u8 pad[16]; f32 r0[4]; f32 r1[4]; f32 r2[4]; f32 r3[4]; f32 m0[4]; f32 m1[4]; f32 m2[4]; f32 m3[4]; };
// 0x001d2a68: definition moved into src/anon/unit_001d2810.cpp

union XfMatPtr { XfMat* p; f32 f; };
extern XfMatPtr ppp_cur_pobj asm("ppp_cur_pobj");
extern M4 ppp_camera_matrix asm("ppp_camera_matrix");
extern M4 ppp_proj_matrix asm("ppp_proj_matrix");
void sceVu0UnitMatrix(M4*) asm("sceVu0UnitMatrix");
// vu_store_w_splat
void sceVu0MulMatrix(void*, void*, void*) asm("sceVu0MulMatrix");
void sceVu0ScaleVector(f32*, f32*, f32) asm("sceVu0ScaleVector");
// vec_scale_by_f12
void sceVu0MulVector(f32*, f32*, f32*) asm("sceVu0MulVector");
// Effect part world matrix without rotation: translation from the part position into
// camera space, the part axes scaled by its x/y/z scale, the offset added, then the
// projection matrix applied.
/*TARGET 00200830*/
void pppRyjDrawDrawMatrixWorldNoRot(u8* base, u32, XfCtx* c) asm("pppRyjDrawDrawMatrixWorldNoRot");
void pppRyjDrawDrawMatrixWorldNoRot(u8* base, u32, XfCtx* c) {
    XfRec* r = (XfRec*)(((PppPObj*)base)->work + c->offs[1]);
    M4 m;
    sceVu0UnitMatrix(&m);  // vu_store_w_splat
    m.r[3].x = r->x;
    m.r[3].y = r->y;
    m.r[3].z = r->z;
    sceVu0MulMatrix(&m, &ppp_camera_matrix, &m);
    sceVu0ScaleVector(ppp_cur_pobj.p->m0, ppp_cur_pobj.p->r0, r->rx);  // vec_scale_by_f12
    sceVu0ScaleVector(ppp_cur_pobj.p->m1, ppp_cur_pobj.p->r1, r->ry);  // vec_scale_by_f12
    sceVu0ScaleVector(ppp_cur_pobj.p->m2, ppp_cur_pobj.p->r2, r->rz);  // vec_scale_by_f12
    sceVu0MulVector(ppp_cur_pobj.p->m3, ppp_cur_pobj.p->r3, &r->rx);
    ppp_cur_pobj.p->m3[0] += m.r[3].x;
    ppp_cur_pobj.p->m3[1] += m.r[3].y;
    ppp_cur_pobj.p->m3[2] += m.r[3].z;
    sceVu0MulMatrix(ppp_cur_pobj.p->m0, &ppp_proj_matrix, ppp_cur_pobj.p->m0);
}
}  // namespace n00200830

// 00200950 (was src/anon/batch_w260.cpp)
namespace n00200950 {
struct W260Q { f32 x, y, z, w; } __attribute__((aligned(16)));
struct W260Cam { u8 pad0[16]; f32 x, y, z; };
// 0x0019d5f8: definition moved into src/anon/unit_0019ba60.cpp

u8 sceVu0CopyVector(void*, void*) asm("sceVu0CopyVector");
// memcpy16
void sceVu0Normalize(W260Q*, W260Q*) asm("sceVu0Normalize");
// vec4_normalize
void sceVu0OuterProduct(W260Q*, W260Q*, W260Q*) asm("sceVu0OuterProduct");
// vec3_cross
void w260_mtx(void*, void*, void*) asm("_Z15sceVu0MulMatrixjjjj");
extern u8 ppp_part_pos[] asm("ppp_part_pos");
extern u8 ppp_part_scale[] asm("ppp_part_scale");
extern W260Cam ppp_view_matrix asm("ppp_view_matrix");
extern W260Q D_01d9e870 asm("D_01d9e870");
extern W260Q D_01d9e880 asm("D_01d9e880");
extern W260Q D_01d9e890 asm("D_01d9e890");
extern W260Q D_01d9e8a0 asm("D_01d9e8a0");
extern W260Q D_01d9e8b0 asm("D_01d9e8b0");
extern u8 ppp_proj_matrix[] asm("ppp_proj_matrix");
extern u8 D_01d9e940[] asm("D_01d9e940");
// Particle world matrix for the "wood" billboard type: copies position and scale, builds
// an axis set facing along the view direction and multiplies it with the projection.
/*TARGET 00200950*/
void pppRyjDrawMatrixWorldWoodCon(u8* p, PppCmd* q) asm("pppRyjDrawMatrixWorldWoodCon");
void pppRyjDrawMatrixWorldWoodCon(u8* p, PppCmd* q)
{
    W260Q a, b, c;
    PppWorkXf200* s = (PppWorkXf200*)(((PppPObj*)p)->work + q->offs[1]);
    sceVu0CopyVector(s->pos, ppp_part_pos);  // memcpy16
    sceVu0CopyVector(s->scale, ppp_part_scale);  // memcpy16
    b.x = ppp_view_matrix.x; b.w = 0; b.y = ppp_view_matrix.y; b.z = ppp_view_matrix.z;
    sceVu0Normalize(&b, &b);  // vec4_normalize
    D_01d9e890 = b;
    a.x = b.y; a.y = -b.x; a.z = 0; a.w = 0;
    sceVu0Normalize(&a, &a);  // vec4_normalize
    D_01d9e880 = a;
    sceVu0OuterProduct(&c, &a, &b);  // vec3_cross
    sceVu0Normalize(&c, &c);  // vec4_normalize
    D_01d9e8a0 = c;
    D_01d9e8b0 = D_01d9e870;
    w260_mtx(D_01d9e940, ppp_proj_matrix, &D_01d9e880);
}
}  // namespace n00200950

// 00200a78 (was src/anon/batch_w84.cpp)
namespace n00200a78 {
extern u8 ppp_camera_matrix[] asm("ppp_camera_matrix");
extern u8 ppp_proj_matrix[] asm("ppp_proj_matrix");
void sceVu0UnitMatrix(void*) asm("sceVu0UnitMatrix");
// vu_store_w_splat
void sceVu0MulMatrix(void*, void*, void*) asm("sceVu0MulMatrix");
void sceVu0ScaleVector(void*, void*, f32) asm("sceVu0ScaleVector");
// vec_scale_by_f12
void sceVu0ApplyMatrix(void*, void*, void*) asm("sceVu0ApplyMatrix");
union PQ { PppPObj* p; u128 q; };
extern PQ D_01d9e6e8u asm("ppp_cur_pobj");
extern u8 D_01d9e940[] asm("D_01d9e940");
// Effect part world matrix (wood variant): builds a translation matrix from the part
// position, takes it into camera and projection space, scales the part's axes by its
// scale and applies the extra matrix D_01d9e940.
/*TARGET 00200a78*/
void pppRyjDrawDrawMatrixWorldWood(u8* a, u32, PppCmd* c) asm("pppRyjDrawDrawMatrixWorldWood");
void pppRyjDrawDrawMatrixWorldWood(u8* a, u32, PppCmd* c) {
    f32 m[16] __attribute__((aligned(16)));
    u8* s = a + (u32)c->offs[1];
    sceVu0UnitMatrix(m);  // vu_store_w_splat
    PppWorkXf200* v = (PppWorkXf200*)((PppPObj*)s)->work;
    m[12] = v->pos[0];
    m[13] = v->pos[1];
    m[14] = v->pos[2];
    sceVu0MulMatrix(m, ppp_camera_matrix, m);
    sceVu0MulMatrix(m, ppp_proj_matrix, m);
    sceVu0ScaleVector(D_01d9e6e8u.p->mtx2[0], D_01d9e6e8u.p->mtx[0], v->scale[0]);  // vec_scale_by_f12
    sceVu0ScaleVector(D_01d9e6e8u.p->mtx2[1], D_01d9e6e8u.p->mtx[1], v->scale[1]);  // vec_scale_by_f12
    sceVu0ScaleVector(D_01d9e6e8u.p->mtx2[2], D_01d9e6e8u.p->mtx[2], v->scale[2]);  // vec_scale_by_f12
    *(u128*)D_01d9e6e8u.p->mtx2[3] = *(u128*)D_01d9e6e8u.p->mtx[3];
    sceVu0MulMatrix(D_01d9e6e8u.p->mtx2, D_01d9e940, D_01d9e6e8u.p->mtx2);
    sceVu0ApplyMatrix(D_01d9e6e8u.p->mtx2[3], m, D_01d9e6e8u.p->mtx[3]);
}
}  // namespace n00200a78

// 00200b78 (was src/anon/batch_w80.cpp)
namespace n00200b78 {
// ---- unit 5 (good200.cpp)
struct U5_PartTbl { u32 f0; u32 f4; u32 f8; u32 f12; };
struct U5_PartRef { u8 pad[12]; U5_PartTbl* tbl; };
extern f32 ppp_part_rot[3] asm("ppp_part_rot");
extern f32 ppp_part_pos[3] asm("ppp_part_pos");
struct U5_Rot { u8 pad[48]; f32 f48, f52, f56; };
void pppGetRotMatrixXYZ(U5_Rot*, s32*) asm("pppGetRotMatrixXYZ");
// Particle matrix: converts the part's world X/Y/Z rotation to fixed point angles and
// builds its matrix.
/*TARGET 00200b78*/
void pppRyjMatrixWorldXYZCon(u8* base, U5_PartRef* r) asm("pppRyjMatrixWorldXYZCon");
void pppRyjMatrixWorldXYZCon(u8* base, U5_PartRef* r) {
    s32 v[3];
    U5_Rot* o;
    o = (U5_Rot*)(((PppPObj*)base)->work + r->tbl->f12);
    v[0] = (s32)(ppp_part_rot[0] * 32768.0f / 3.1415927f);
    v[1] = (s32)(ppp_part_rot[1] * 32768.0f / 3.1415927f);
    v[2] = (s32)(ppp_part_rot[2] * 32768.0f / 3.1415927f);
    pppGetRotMatrixXYZ(o, v);
    o->f48 = ppp_part_pos[0];
    o->f52 = ppp_part_pos[1];
    o->f56 = ppp_part_pos[2];
}
}  // namespace n00200b78

// 00200c50 (was src/anon/batch_w98.cpp)
namespace n00200c50 {
// 0x001d42d0: definition moved into src/anon/unit_001d3c08.cpp

struct M200 { f32 m[4][4]; } __attribute__((aligned(16)));
struct Cam200 { u8 pad[16]; M200 mat; };
union CamP200 { Cam200* p; f32 f; u32 u; };
extern CamP200 ppp_cur_pobj asm("ppp_cur_pobj");
extern u8 ppp_part_rot[] asm("ppp_part_rot");
extern f32 ppp_part_pos[4] asm("ppp_part_pos");
void pppGetRotMatrixXYZ(void*, void*) asm("pppGetRotMatrixXYZ");
void sceVu0InversMatrix(M200*, M200*) asm("sceVu0InversMatrix");
// convert_vectors_to_scalar
void sceVu0MulMatrix(void*, void*, void*) asm("sceVu0MulMatrix");
static inline void ScaleRow(f32* row, u32 k) {
    asm volatile("qmtc2 %1, $vf9\n\tlqc2 $vf10, 0(%0)\n\tvmulx.xyz $vf10, $vf10, $vf9x\n\tsqc2 $vf10, 0(%0)" : : "r"(row), "r"(k) : "memory");
}
/*TARGET 00200c50*/
// Builds the camera matrix from rotation/translation/scale channels.
void pppRyjMatrixWorldXYZ(u8* base, u8*, u8* c) asm("pppRyjMatrixWorldXYZ");
// Builds the camera matrix from rotation/translation/scale channels.
void pppRyjMatrixWorldXYZ(u8* base, u8*, u8* c) {
    u32* offs = (u32*)((PppCmd*)c)->offs;
    u8* rot = ((PppPObj*)base)->work + offs[1];
    u8* sc = ((PppPObj*)base)->work + offs[3];
    f32* pos = (f32*)(((PppPObj*)base)->work + offs[0]);
    u32* scale = (u32*)(((PppPObj*)base)->work + offs[2]);
    M200 m;
    pppGetRotMatrixXYZ(&ppp_cur_pobj.p->mat, rot);
    ppp_cur_pobj.p->mat.m[3][0] = pos[0];
    ppp_cur_pobj.p->mat.m[3][1] = pos[1];
    ppp_cur_pobj.p->mat.m[3][2] = pos[2];
    pppGetRotMatrixXYZ(&m, ppp_part_rot);
    m.m[3][0] = ppp_part_pos[0];
    m.m[3][1] = ppp_part_pos[1];
    m.m[3][2] = ppp_part_pos[2];
    sceVu0InversMatrix(&m, &m);  // convert_vectors_to_scalar
    sceVu0MulMatrix(&ppp_cur_pobj.p->mat, &ppp_cur_pobj.p->mat, sc);
    sceVu0MulMatrix(&ppp_cur_pobj.p->mat, &m, &ppp_cur_pobj.p->mat);
    ScaleRow(ppp_cur_pobj.p->mat.m[0], scale[0]);
    ScaleRow(ppp_cur_pobj.p->mat.m[1], scale[1]);
    ScaleRow(ppp_cur_pobj.p->mat.m[2], scale[2]);
}
}  // namespace n00200c50

// 00200da8 (was src/anon/batch_w81.cpp)
namespace n00200da8 {
// 001cc160: moved to src/anon/unit_001cc048.cpp

// --- 00200da8: rotation (radians -> 16-bit angle units) and translation into the node
struct Tbl200 { u8 pad[12]; s32* offs; };
struct V3_81 { f32 x, y, z; };
extern V3_81 ppp_part_rot asm("ppp_part_rot");
extern V3_81 ppp_part_pos asm("ppp_part_pos");
void ppp_rot_matrix_xzy(u8*, s32*) asm("ppp_rot_matrix_xzy");
// Particle matrix: converts the part's world rotation to fixed point angles and builds
// its matrix in X-Z-Y order.
/*TARGET 00200da8*/
void pppRyjMatrixWorldXZYCon(u8* o, Tbl200* t) asm("pppRyjMatrixWorldXZYCon");
void pppRyjMatrixWorldXZYCon(u8* o, Tbl200* t) {
    s32 v[3];
    u8* p = ((PppPObj*)o)->work + t->offs[3];
    v[0] = (s32)(ppp_part_rot.x * 32768.0f / 3.1415927f);
    v[1] = (s32)(ppp_part_rot.y * 32768.0f / 3.1415927f);
    v[2] = (s32)(ppp_part_rot.z * 32768.0f / 3.1415927f);
    ppp_rot_matrix_xzy(p, v);
    ((PppWorkMtx200*)p)->m[3][0] = ppp_part_pos.x;
    ((PppWorkMtx200*)p)->m[3][1] = ppp_part_pos.y;
    ((PppWorkMtx200*)p)->m[3][2] = ppp_part_pos.z;
}
}  // namespace n00200da8

// 00200e80 (was src/anon/batch_w99.cpp)
namespace n00200e80 {
struct M200e { f32 m[16]; } __attribute__((aligned(16)));
struct G200e { u8 pad[16]; M200e mtx; };
union U200e { G200e* p; f32 f; };
extern U200e ppp_cur_pobj asm("ppp_cur_pobj");
extern M200e ppp_part_rot asm("ppp_part_rot");
extern f32 ppp_part_pos[3] asm("ppp_part_pos");
void ppp_rot_matrix_xzy(M200e*, void*) asm("ppp_rot_matrix_xzy");
void sceVu0InversMatrix(M200e*, M200e*) asm("sceVu0InversMatrix");
// convert_vectors_to_scalar
void sceVu0MulMatrix(M200e*, M200e*, void*) asm("sceVu0MulMatrix");
static inline void ScaleRow200e(f32* row, f32 s)
{
    asm("qmtc2 %1, $vf9\n\tlqc2 $vf10, 0(%0)\n\tvmulx.xyz $vf10, $vf10, $vf9x\n\tsqc2 $vf10, 0(%0)"
        : : "r"(row), "r"(s) : "memory");
}
// Particle command: builds an effect part's world matrix with XZY rotation, position and
// the part's matrix, transformed into the parent part's space, then scales each axis.
/*TARGET 00200e80*/
void pppRyjMatrixWorldXZY(u8* p, u32, u8* pppCmd) asm("pppRyjMatrixWorldXZY");
void pppRyjMatrixWorldXZY(u8* p, u32, u8* pppCmd)
{
    u32* offs = (u32*)((PppCmd*)pppCmd)->offs;
    f32* pos = (f32*)(((PppPObj*)p)->work + offs[0]);
    u8* rot = ((PppPObj*)p)->work + offs[1];
    u8* m = ((PppPObj*)p)->work + offs[3];
    f32* scl = (f32*)(((PppPObj*)p)->work + offs[2]);
    M200e t;
    ppp_rot_matrix_xzy(&ppp_cur_pobj.p->mtx, rot);
    ppp_cur_pobj.p->mtx.m[12] = pos[0];
    ppp_cur_pobj.p->mtx.m[13] = pos[1];
    ppp_cur_pobj.p->mtx.m[14] = pos[2];
    ppp_rot_matrix_xzy(&t, &ppp_part_rot);
    t.m[12] = ppp_part_pos[0];
    t.m[13] = ppp_part_pos[1];
    t.m[14] = ppp_part_pos[2];
    sceVu0InversMatrix(&t, &t);  // convert_vectors_to_scalar
    sceVu0MulMatrix(&ppp_cur_pobj.p->mtx, &ppp_cur_pobj.p->mtx, m);
    sceVu0MulMatrix(&ppp_cur_pobj.p->mtx, &t, &ppp_cur_pobj.p->mtx);
    ScaleRow200e(&ppp_cur_pobj.p->mtx.m[0], scl[0]);
    ScaleRow200e(&ppp_cur_pobj.p->mtx.m[4], scl[1]);
    ScaleRow200e(&ppp_cur_pobj.p->mtx.m[8], scl[2]);
}
}  // namespace n00200e80

// 00200fd8 (was src/anon/batch_w82.cpp)
namespace n00200fd8 {
extern f32 ppp_part_rot[3] asm("ppp_part_rot");
extern f32 ppp_part_pos[3] asm("ppp_part_pos");
void ppp_rot_matrix_yxz(u8*, s32*) asm("ppp_rot_matrix_yxz");
/*TARGET 00200fd8*/
// 0x001fcb90: definition moved into src/anon/unit_001fcaf8.cpp

// Converts the global euler angles (radians) to 16-bit fixed angles and applies them.
void pppRyjMatrixWorldYXZCon(u8* a0, u8* a1) asm("pppRyjMatrixWorldYXZCon");
// 0x001fcb90: definition moved into src/anon/unit_001fcaf8.cpp

// Converts the global euler angles (radians) to 16-bit fixed angles and applies them.
void pppRyjMatrixWorldYXZCon(u8* pppPObj, u8* pppCmd)
{
    s32 v[4];
    u8* p;
    p = ((PppPObj*)pppPObj)->work + (u32)((PppCmd*)pppCmd)->offs[3];
    v[0] = (s32)(ppp_part_rot[0] * 32768.0f / 3.14159274f);
    v[1] = (s32)(ppp_part_rot[1] * 32768.0f / 3.14159274f);
    v[2] = (s32)(ppp_part_rot[2] * 32768.0f / 3.14159274f);
    ppp_rot_matrix_yxz(p, v);
    ((PppWorkMtx200*)p)->m[3][0] = ppp_part_pos[0];
    ((PppWorkMtx200*)p)->m[3][1] = ppp_part_pos[1];
    ((PppWorkMtx200*)p)->m[3][2] = ppp_part_pos[2];
}
}  // namespace n00200fd8

// 002010b0 (was src/anon/batch_w100.cpp)
namespace n002010b0 {
struct M22 { f32 m[12]; f32 t[4]; } __attribute__((aligned(16)));
union Cam22 { PppPObj* p; f32 f; };
extern Cam22 ppp_cur_pobj asm("ppp_cur_pobj");
extern u8 ppp_part_rot[] asm("ppp_part_rot");
extern f32 ppp_part_pos[3] asm("ppp_part_pos");
void ppp_rot_matrix_yxz(void*, void*) asm("ppp_rot_matrix_yxz");
void sceVu0InversMatrix(M22*, M22*) asm("sceVu0InversMatrix");
// convert_vectors_to_scalar
void sceVu0MulMatrix(void*, void*, void*) asm("sceVu0MulMatrix");
static inline void ScaleRow(void* row, f32 s) {
    asm volatile("qmtc2 %1, $vf9\n\tlqc2 $vf10, 0(%0)\n\tvmulx.xyz $vf10, $vf10, $vf9x\n\tsqc2 $vf10, 0(%0)" : : "r"(row), "r"(s) : "memory");
}
// Particle command: builds an effect part's world matrix with YXZ rotation, position and
// the part's matrix, transformed into the parent part's space, then scales each axis.
/*TARGET 002010b0*/
void pppRyjMatrixWorldYXZ(u8* o, u32 a1, u8* x) asm("pppRyjMatrixWorldYXZ");
void pppRyjMatrixWorldYXZ(u8* o, u32 a1, u8* x) {
    s32* off = ((PppCmd*)x)->offs;
    M22 m;
    u8* mtx = ((PppPObj*)o)->work + off[3];
    f32* scl = (f32*)(((PppPObj*)o)->work + off[2]);
    f32* pos = (f32*)(((PppPObj*)o)->work + off[0]);
    ppp_rot_matrix_yxz(ppp_cur_pobj.p->mtx, ((PppPObj*)o)->work + off[1]);
    ppp_cur_pobj.p->mtx[3][0] = pos[0];
    ppp_cur_pobj.p->mtx[3][1] = pos[1];
    ppp_cur_pobj.p->mtx[3][2] = pos[2];
    ppp_rot_matrix_yxz(&m, ppp_part_rot);
    m.t[0] = ppp_part_pos[0];
    m.t[1] = ppp_part_pos[1];
    m.t[2] = ppp_part_pos[2];
    sceVu0InversMatrix(&m, &m);  // convert_vectors_to_scalar
    sceVu0MulMatrix(ppp_cur_pobj.p->mtx, ppp_cur_pobj.p->mtx, mtx);
    sceVu0MulMatrix(ppp_cur_pobj.p->mtx, &m, ppp_cur_pobj.p->mtx);
    ScaleRow(ppp_cur_pobj.p->mtx[0], scl[0]);
    ScaleRow(ppp_cur_pobj.p->mtx[1], scl[1]);
    ScaleRow(ppp_cur_pobj.p->mtx[2], scl[2]);
}
}  // namespace n002010b0

// 00201208 (was src/anon/batch_w83.cpp)
namespace n00201208 {
// 0x001f6030: definition moved into src/anon/unit_001f5978.cpp

extern f32 ppp_part_rot[3] asm("ppp_part_rot");
extern f32 ppp_part_pos[3] asm("ppp_part_pos");
void ppp_rot_matrix_yzx(void*, s32*) asm("ppp_rot_matrix_yzx");
/*TARGET 00201208*/
// Radians -> 16-bit angle units (32768 per pi).
void pppRyjMatrixWorldYZXCon(u8* p, u8* c) asm("pppRyjMatrixWorldYZXCon");
// Radians -> 16-bit angle units (32768 per pi).
void pppRyjMatrixWorldYZXCon(u8* p, u8* c) {
    u8* s = ((PppPObj*)p)->work + ((PppCmd*)c)->offs[3];
    s32 a[3];
    a[0] = (s32)(ppp_part_rot[0] * 32768.0f / 3.1415927f);
    a[1] = (s32)(ppp_part_rot[1] * 32768.0f / 3.1415927f);
    a[2] = (s32)(ppp_part_rot[2] * 32768.0f / 3.1415927f);
    ppp_rot_matrix_yzx(s, a);
    ((PppWorkMtx200*)s)->m[3][0] = ppp_part_pos[0];
    ((PppWorkMtx200*)s)->m[3][1] = ppp_part_pos[1];
    ((PppWorkMtx200*)s)->m[3][2] = ppp_part_pos[2];
}
}  // namespace n00201208

// 002012e0 (was src/anon/batch_w271.cpp)
// shared by the functions below (was copied into each namespace)
struct M_w271;
struct M_w271 { f32 m[12]; f32 t[4]; } __attribute__((aligned(16)));

namespace n002012e0 {
union Cam_w271 { PppPObj* p; f32 f; };
extern Cam_w271 ppp_cur_pobj asm("ppp_cur_pobj");
extern u8 ppp_part_rot[] asm("ppp_part_rot");
extern f32 ppp_part_pos[3] asm("ppp_part_pos");
void ppp_rot_matrix_yzx(void*, void*) asm("ppp_rot_matrix_yzx");
void sceVu0InversMatrix(M_w271*, M_w271*) asm("sceVu0InversMatrix");
// convert_vectors_to_scalar
void sceVu0MulMatrix(void*, void*, void*) asm("sceVu0MulMatrix");
static inline void ScaleRow_w271(void* row, f32 s) {
    asm volatile("qmtc2 %1, $vf9\n\tlqc2 $vf10, 0(%0)\n\tvmulx.xyz $vf10, $vf10, $vf9x\n\tsqc2 $vf10, 0(%0)" : : "r"(row), "r"(s) : "memory");
}
#define BODY_W271(ROT) \
    s32* off = ((PppCmd*)x)->offs; \
    M_w271 m; \
    u8* mtx = ((PppPObj*)o)->work + off[3]; \
    f32* scl = (f32*)(((PppPObj*)o)->work + off[2]); \
    f32* pos = (f32*)(((PppPObj*)o)->work + off[0]); \
    ROT(ppp_cur_pobj.p->mtx, ((PppPObj*)o)->work + off[1]); \
    ppp_cur_pobj.p->mtx[3][0] = pos[0]; \
    ppp_cur_pobj.p->mtx[3][1] = pos[1]; \
    ppp_cur_pobj.p->mtx[3][2] = pos[2]; \
    ROT(&m, ppp_part_rot); \
    m.t[0] = ppp_part_pos[0]; \
    m.t[1] = ppp_part_pos[1]; \
    m.t[2] = ppp_part_pos[2]; \
    sceVu0InversMatrix(&m, &m); \
    sceVu0MulMatrix(ppp_cur_pobj.p->mtx, ppp_cur_pobj.p->mtx, mtx); \
    sceVu0MulMatrix(ppp_cur_pobj.p->mtx, &m, ppp_cur_pobj.p->mtx); \
    ScaleRow_w271(ppp_cur_pobj.p->mtx[0], scl[0]); \
    ScaleRow_w271(ppp_cur_pobj.p->mtx[1], scl[1]); \
    ScaleRow_w271(ppp_cur_pobj.p->mtx[2], scl[2]);
/*TARGET 002012e0*/
void pppRyjMatrixWorldYZX(u8* o, u32 a1, u8* x) asm("pppRyjMatrixWorldYZX");
void pppRyjMatrixWorldYZX(u8* o, u32 a1, u8* x) { BODY_W271(ppp_rot_matrix_yzx) }
}  // namespace n002012e0

// 00201438 (was src/anon/batch_w84.cpp)
namespace n00201438 {
// Converts a radian rotation to fixed angles and applies it.
struct V3 { f32 x, y, z; };
extern V3 ppp_part_rot asm("ppp_part_rot");
extern V3 ppp_part_pos asm("ppp_part_pos");
void ppp_rot_matrix_yzx(void*, s32*) asm("ppp_rot_matrix_yzx");
// Particle matrix: converts the part's world rotation to fixed point angles, builds the rotation
// matrix with ppp_rot_matrix_yzx and sets the translation from ppp_part_pos.
/*TARGET 00201438*/
void pppRyjMatrixWorldZXYCon(u8* a, u8* c) asm("pppRyjMatrixWorldZXYCon");
void pppRyjMatrixWorldZXYCon(u8* a, u8* c) {
    s32 r[3];
    u8* s = ((PppPObj*)a)->work + (u32)((PppCmd*)c)->offs[3];
    r[0] = (s32)(ppp_part_rot.x * 32768.0f / 3.1415927f);
    r[1] = (s32)(ppp_part_rot.y * 32768.0f / 3.1415927f);
    r[2] = (s32)(ppp_part_rot.z * 32768.0f / 3.1415927f);
    ppp_rot_matrix_yzx(s, r);
    ((PppWorkMtx200*)s)->m[3][0] = ppp_part_pos.x;
    ((PppWorkMtx200*)s)->m[3][1] = ppp_part_pos.y;
    ((PppWorkMtx200*)s)->m[3][2] = ppp_part_pos.z;
}
}  // namespace n00201438

// 00201510 (was src/anon/batch_w1885.cpp)
namespace n00201510 {
struct M1885 { f32 m[16]; } __attribute__((aligned(16)));
struct G1885 { u8 pad[16]; M1885 mtx; };
union U1885 { G1885* p; f32 f; };
extern U1885 ppp_cur_pobj asm("ppp_cur_pobj");
extern M1885 ppp_part_rot asm("ppp_part_rot");
extern f32 ppp_part_pos[3] asm("ppp_part_pos");
void ppp_rot_matrix_zxy(M1885*, void*) asm("ppp_rot_matrix_zxy");
void sceVu0InversMatrix(M1885*, M1885*) asm("sceVu0InversMatrix");
void sceVu0MulMatrix(M1885*, M1885*, void*) asm("sceVu0MulMatrix");
static inline void ScaleRow1885(f32* row, f32 s)
{
    asm("qmtc2 %1, $vf9\n\tlqc2 $vf10, 0(%0)\n\tvmulx.xyz $vf10, $vf10, $vf9x\n\tsqc2 $vf10, 0(%0)"
        : : "r"(row), "r"(s) : "memory");
}
/*TARGET 00201510*/
// 00201510: model node matrix build (rotate, translate, multiply, VU0 row scale). Same shape as pppRyjMatrixWorldXZY.
void pppRyjMatrixWorldZXY(u8* p, u32, u8* a2) asm("pppRyjMatrixWorldZXY");
// 00201510: model node matrix build (rotate, translate, multiply, VU0 row scale). Same shape as pppRyjMatrixWorldXZY.
void pppRyjMatrixWorldZXY(u8* p, u32, u8* pppCmd)
{
    u32* offs = (u32*)((PppCmd*)pppCmd)->offs;
    f32* pos = (f32*)(((PppPObj*)p)->work + offs[0]);
    u8* rot = ((PppPObj*)p)->work + offs[1];
    u8* m = ((PppPObj*)p)->work + offs[3];
    f32* scl = (f32*)(((PppPObj*)p)->work + offs[2]);
    M1885 t;
    ppp_rot_matrix_zxy(&ppp_cur_pobj.p->mtx, rot);
    ppp_cur_pobj.p->mtx.m[12] = pos[0];
    ppp_cur_pobj.p->mtx.m[13] = pos[1];
    ppp_cur_pobj.p->mtx.m[14] = pos[2];
    ppp_rot_matrix_zxy(&t, &ppp_part_rot);
    t.m[12] = ppp_part_pos[0];
    t.m[13] = ppp_part_pos[1];
    t.m[14] = ppp_part_pos[2];
    sceVu0InversMatrix(&t, &t);
    sceVu0MulMatrix(&ppp_cur_pobj.p->mtx, &ppp_cur_pobj.p->mtx, m);
    sceVu0MulMatrix(&ppp_cur_pobj.p->mtx, &t, &ppp_cur_pobj.p->mtx);
    ScaleRow1885(&ppp_cur_pobj.p->mtx.m[0], scl[0]);
    ScaleRow1885(&ppp_cur_pobj.p->mtx.m[4], scl[1]);
    ScaleRow1885(&ppp_cur_pobj.p->mtx.m[8], scl[2]);
}
}  // namespace n00201510

// 00201668 (was src/anon/batch_w85.cpp)
namespace n00201668 {
// 0x001d89e8: definition moved into src/anon/unit_001d7458.cpp

// 001e09d0: moved to src/rikeda/saveram_gumibattle.cpp

struct V3f { f32 x, y, z; };
extern V3f ppp_part_rot asm("ppp_part_rot");
extern V3f ppp_part_pos asm("ppp_part_pos");
void ppp_rot_matrix_yzx(void*, s32*) asm("ppp_rot_matrix_yzx");
/*TARGET 00201668*/
// converts the current rotation (radians) to fixed-point angles and applies it
void pppRyjMatrixWorldZYXCon(u8* o, u8* a1) asm("pppRyjMatrixWorldZYXCon");
// converts the current rotation (radians) to fixed-point angles and applies it
void pppRyjMatrixWorldZYXCon(u8* o, u8* pppCmd) {
    s32 r[3];
    u8* t;
    f32 x = ppp_part_rot.x * 32768.0f / 3.1415927f;
    f32 y = ppp_part_rot.y * 32768.0f / 3.1415927f;
    f32 z = ppp_part_rot.z * 32768.0f / 3.1415927f;
    t = ((PppPObj*)o)->work + ((PppCmd*)pppCmd)->offs[3];
    r[0] = (s32)x;
    r[2] = (s32)z;
    r[1] = (s32)y;
    ppp_rot_matrix_yzx(t, r);
    ((PppWorkMtx200*)t)->m[3][0] = ppp_part_pos.x;
    ((PppWorkMtx200*)t)->m[3][1] = ppp_part_pos.y;
    ((PppWorkMtx200*)t)->m[3][2] = ppp_part_pos.z;
}
}  // namespace n00201668

// 00201740 (was src/anon/batch_w271.cpp)
namespace n00201740 {
union Cam_w271 { PppPObj* p; f32 f; };
extern Cam_w271 ppp_cur_pobj asm("ppp_cur_pobj");
extern u8 ppp_part_rot[] asm("ppp_part_rot");
extern f32 ppp_part_pos[3] asm("ppp_part_pos");
void ppp_rot_matrix_zyx(void*, void*) asm("ppp_rot_matrix_zyx");
void sceVu0InversMatrix(M_w271*, M_w271*) asm("sceVu0InversMatrix");
// convert_vectors_to_scalar
void sceVu0MulMatrix(void*, void*, void*) asm("sceVu0MulMatrix");
static inline void ScaleRow_w271(void* row, f32 s) {
    asm volatile("qmtc2 %1, $vf9\n\tlqc2 $vf10, 0(%0)\n\tvmulx.xyz $vf10, $vf10, $vf9x\n\tsqc2 $vf10, 0(%0)" : : "r"(row), "r"(s) : "memory");
}
#define BODY_W271(ROT) \
    s32* off = ((PppCmd*)x)->offs; \
    M_w271 m; \
    u8* mtx = ((PppPObj*)o)->work + off[3]; \
    f32* scl = (f32*)(((PppPObj*)o)->work + off[2]); \
    f32* pos = (f32*)(((PppPObj*)o)->work + off[0]); \
    ROT(ppp_cur_pobj.p->mtx, ((PppPObj*)o)->work + off[1]); \
    ppp_cur_pobj.p->mtx[3][0] = pos[0]; \
    ppp_cur_pobj.p->mtx[3][1] = pos[1]; \
    ppp_cur_pobj.p->mtx[3][2] = pos[2]; \
    ROT(&m, ppp_part_rot); \
    m.t[0] = ppp_part_pos[0]; \
    m.t[1] = ppp_part_pos[1]; \
    m.t[2] = ppp_part_pos[2]; \
    sceVu0InversMatrix(&m, &m); \
    sceVu0MulMatrix(ppp_cur_pobj.p->mtx, ppp_cur_pobj.p->mtx, mtx); \
    sceVu0MulMatrix(ppp_cur_pobj.p->mtx, &m, ppp_cur_pobj.p->mtx); \
    ScaleRow_w271(ppp_cur_pobj.p->mtx[0], scl[0]); \
    ScaleRow_w271(ppp_cur_pobj.p->mtx[1], scl[1]); \
    ScaleRow_w271(ppp_cur_pobj.p->mtx[2], scl[2]);
/*TARGET 00201740*/
void pppRyjMatrixWorldZYX(u8* o, u32 a1, u8* x) asm("pppRyjMatrixWorldZYX");
void pppRyjMatrixWorldZYX(u8* o, u32 a1, u8* x) { BODY_W271(ppp_rot_matrix_zyx) }
}  // namespace n00201740

// 00201898 (was src/anon/batch_w245.cpp)
namespace n00201898 {
struct M22 { f32 m[16]; } __attribute__((aligned(16)));
union Cam22 { PppPObj* p; f32 f; };
extern Cam22 ppp_cur_pobj asm("ppp_cur_pobj");
extern M22 ppp_camera_matrix asm("ppp_camera_matrix");
void sceVu0InversMatrix(void*, void*) asm("sceVu0InversMatrix");
static inline void ScaleRow(void* row, f32 s) {
    asm volatile("qmtc2 %1, $vf9\n\tlqc2 $vf10, 0(%0)\n\tvmulx.xyz $vf10, $vf10, $vf9x\n\tsqc2 $vf10, 0(%0)" : : "r"(row), "r"(s) : "memory");
}
// Particle matrix without rotation: builds a camera-facing (billboard) matrix scaled and
// placed from the part's work data.
/*TARGET 00201898*/
void pppRyjMatrixNoRot(u8* o, u32 a1, u8* x) asm("pppRyjMatrixNoRot");
void pppRyjMatrixNoRot(u8* o, u32 a1, u8* x) {
    s32* off = ((PppCmd*)x)->offs;
    f32* pos = (f32*)(((PppPObj*)o)->work + off[0]);
    f32* scl = (f32*)(((PppPObj*)o)->work + off[2]);
    sceVu0InversMatrix(ppp_cur_pobj.p->mtx, &ppp_camera_matrix);  // convert_vectors_to_scalar
    ScaleRow(ppp_cur_pobj.p->mtx[0], scl[0]);
    ScaleRow(ppp_cur_pobj.p->mtx[1], scl[1]);
    ScaleRow(ppp_cur_pobj.p->mtx[2], scl[2]);
    ppp_cur_pobj.p->mtx[3][0] = pos[0];
    ppp_cur_pobj.p->mtx[3][1] = pos[1];
    ppp_cur_pobj.p->mtx[3][2] = pos[2];
}
}  // namespace n00201898

// 00201978 (was src/anon/spline_vu0_owner1025.c)
namespace n00201978 {
#define SPLINE_SOLVE(in, n, out, tab, work) \
    asm volatile( \
        ".set noreorder\n\t" \
        "addi $9,%1,-1\n\t" \
        "addi $10,%1,-2\n\t" \
        "lqc2 $vf1,0(%3)\n\t" \
        "sqc2 $vf0,0(%2)\n\t" \
        "sll $11,$9,0x4\n\t" \
        "add $11,$11,%2\n\t" \
        "sqc2 $vf0,0($11)\n\t" \
        "move $8,$9\n\t" \
        "move $11,$0\n\t" \
        ".Lspl%=_delta_loop:\n\t" \
        "blez $8,.Lspl%=_delta_done\n\t" \
        "addi $8,$8,-1\n\t" \
        "sll $12,$11,0x4\n\t" \
        "addi $13,$12,16\n\t" \
        "add $14,$12,%0\n\t" \
        "add $15,$13,%0\n\t" \
        "add $16,$13,%4\n\t" \
        "lqc2 $vf10,0($14)\n\t" \
        "lqc2 $vf11,0($15)\n\t" \
        "vsub.xyzw $vf10,$vf11,$vf10\n\t" \
        "sqc2 $vf10,0($16)\n\t" \
        "b .Lspl%=_delta_loop\n\t" \
        "addi $11,$11,1\n\t" \
        ".Lspl%=_delta_done:\n\t" \
        "lqc2 $vf10,32(%4)\n\t" \
        "lqc2 $vf11,16(%4)\n\t" \
        "lqc2 $vf12,0(%2)\n\t" \
        "vsub.xyzw $vf10,$vf10,$vf11\n\t" \
        "vsub.xyzw $vf10,$vf10,$vf12\n\t" \
        "sqc2 $vf10,16(%2)\n\t" \
        "vaddx.xyzw $vf11,$vf0,$vf1x\n\t" \
        "sqc2 $vf11,16(%4)\n\t" \
        "move $8,$10\n\t" \
        "addi $8,$8,-1\n\t" \
        "addi $11,$0,1\n\t" \
        ".Lspl%=_fwd_loop:\n\t" \
        "blez $8,.Lspl%=_fwd_done\n\t" \
        "addi $8,$8,-1\n\t" \
        "sll $12,$11,0x4\n\t" \
        "addi $13,$12,16\n\t" \
        "addi $14,$13,16\n\t" \
        "add $15,$12,%4\n\t" \
        "add $16,$13,%4\n\t" \
        "add $17,$14,%4\n\t" \
        "add $18,$13,%2\n\t" \
        "add $19,$12,%2\n\t" \
        "lqc2 $vf10,0($15)\n\t" \
        "lqc2 $vf11,0($16)\n\t" \
        "lqc2 $vf12,0($17)\n\t" \
        "lqc2 $vf13,0($19)\n\t" \
        "vdiv Q,$vf0w,$vf10x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf15,$vf0,Q\n\t" \
        "vdiv Q,$vf0w,$vf10y\n\t" \
        "vwaitq\n\t" \
        "vaddq.y $vf15,$vf0,Q\n\t" \
        "vdiv Q,$vf0w,$vf10z\n\t" \
        "vwaitq\n\t" \
        "vaddq.z $vf15,$vf0,Q\n\t" \
        "vsub.xyzw $vf16,$vf12,$vf11\n\t" \
        "vmul.xyzw $vf17,$vf13,$vf15\n\t" \
        "vsub.xyzw $vf17,$vf16,$vf17\n\t" \
        "sqc2 $vf17,0($18)\n\t" \
        "vmuly.xyzw $vf18,$vf15,$vf1y\n\t" \
        "vaddx.xyzw $vf18,$vf18,$vf1x\n\t" \
        "sqc2 $vf18,0($16)\n\t" \
        "b .Lspl%=_fwd_loop\n\t" \
        "addi $11,$11,1\n\t" \
        ".Lspl%=_fwd_done:\n\t" \
        "sll $11,$9,0x4\n\t" \
        "add $11,$11,%2\n\t" \
        "sll $12,$10,0x4\n\t" \
        "add $12,$12,%2\n\t" \
        "lqc2 $vf10,0($11)\n\t" \
        "lqc2 $vf11,0($12)\n\t" \
        "vsub.xyzw $vf11,$vf11,$vf10\n\t" \
        "sqc2 $vf11,0($12)\n\t" \
        "move $11,$10\n\t" \
        ".Lspl%=_back_loop:\n\t" \
        "blezl $11,.Lspl%=_done\n\t" \
        "nop\n\t" \
        "sll $12,$11,0x4\n\t" \
        "addi $13,$12,16\n\t" \
        "add $15,$12,%4\n\t" \
        "add $16,$12,%2\n\t" \
        "add $17,$13,%2\n\t" \
        "lqc2 $vf10,0($15)\n\t" \
        "lqc2 $vf11,0($16)\n\t" \
        "lqc2 $vf12,0($17)\n\t" \
        "vsub.xyzw $vf11,$vf11,$vf12\n\t" \
        "vdiv Q,$vf11x,$vf10x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf15,$vf0,Q\n\t" \
        "vdiv Q,$vf11y,$vf10y\n\t" \
        "vwaitq\n\t" \
        "vaddq.y $vf15,$vf0,Q\n\t" \
        "vdiv Q,$vf11z,$vf10z\n\t" \
        "vwaitq\n\t" \
        "vaddq.z $vf15,$vf0,Q\n\t" \
        "sqc2 $vf15,0($16)\n\t" \
        "b .Lspl%=_back_loop\n\t" \
        "addi $11,$11,-1\n\t" \
        ".Lspl%=_done:\n\t" \
        ".set reorder" \
        : : "r"(in), "r"(n), "r"(out), "r"(tab), "r"(work) \
        : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "$19", "memory")
extern u8 D_003590c0[] asm("D_003590c0");
/*TARGET 00201978*/
// 0x001f1248: definition moved into src/anon/unit_001f0cd8.cpp

void ryj_shipoly_spline_solve(void* in, s32 n, void* out) asm("ryj_shipoly_spline_solve");
// 0x001f1248: definition moved into src/anon/unit_001f0cd8.cpp

void ryj_shipoly_spline_solve(void* in, s32 n, void* out)
{
    u128 work[32];
    SPLINE_SOLVE(in, n, out, D_003590c0, work);
}
}  // namespace n00201978

// 00201b30 (was src/anon/batch_w65.cpp)
namespace n00201b30 {
// 16-byte vector; assignment copies with a 128-bit lq/sq.
struct Vq {
    f32 x, y, z, w;
    Vq& operator=(const Vq& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
// 0x001e6c40: definition moved into src/anon/unit_001e0cb8.cpp

// Cubic interpolation between key pairs a[i..i+1] / b[i..i+1] at fractional t (VU0).
extern Vq D_003590d0 asm("D_003590d0");
// Evaluates a spline segment between two point lists at position `t` (whole part picks
// the segment) with VU0.
/*TARGET 00201b30*/
void ryj_shipoly_spline_eval(Vq* o, Vq* a, Vq* b, f32 t) asm("ryj_shipoly_spline_eval");
void ryj_shipoly_spline_eval(Vq* o, Vq* a, Vq* b, f32 t) {
    s32 i = (s32)t;
    a += i;
    b += i;
    D_003590d0.z = t - (f32)i;
    asm volatile(".set noreorder\n\t"
        "lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 0(%2)\n\tlqc2 $vf4, 16(%2)\n\tlqc2 $vf5, 0(%3)\n\t"
        "vsub.xyzw $vf10, $vf4, $vf3\n\tvmuly.xyzw $vf11, $vf3, $vf5y\n\tvmulx.xyzw $vf12, $vf3, $vf5x\n\tvsub.xyzw $vf13, $vf2, $vf1\n\t"
        "vmulz.xyzw $vf10, $vf10, $vf5z\n\tvadd.xyzw $vf11, $vf11, $vf4\n\tvadd.xyzw $vf10, $vf10, $vf12\n\tvsub.xyzw $vf13, $vf13, $vf11\n\t"
        "vmulz.xyzw $vf10, $vf10, $vf5z\n\tvadd.xyzw $vf10, $vf10, $vf13\n\tvmulz.xyzw $vf10, $vf10, $vf5z\n\tvadd.xyzw $vf10, $vf10, $vf1\n\t"
        "sqc2 $vf10, 0(%0)\n\t.set reorder"
        : : "r"(o), "r"(a), "r"(b), "r"(&D_003590d0) : "memory");
}
}  // namespace n00201b30

