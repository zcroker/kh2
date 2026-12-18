/*
 * System overview: world map model widgets (worldmap::ObjWidget).
 * What it does in the game: draws a model on the world map from its rotation and position under the
 *   world map view, and sets the camera point or target and rebuilds the view matrix.
 * Main functions: the worldmap::ObjWidget constructors, draw, the view matrix helpers.
 * Globals: worldmap_obj_widget_vtable.
 */
// Linked unit 0x2c1e80-0x2c2228 (-fno-strict-aliasing): a model-view class (C2/C1 ctor 0x2c1e80 /
// 0x2c1f08, vtable 0x361be8 stays retail data), the matrix/vector trap helpers and the file
// statics in .bss 0x1e2bca0 with the empty static initialiser and its I/D stubs (made by gcc).
// Under strict aliasing the ctor store order differs; under -fno-strict-aliasing the dtors of
// unit_002c10e0.cpp differ, so the file is linked as two units. .rodata starts at 0x375538.
// Bodies come from the old split files named above each function, bound by asm label.
#include "../common/types.h"

// ---- 002c1e80 (gap, never written): C2 copy of the ctor 0x2c1f08, same body
namespace n002c1e80 {
typedef struct V4 { f32 x, y, z, w; } V4;
typedef struct O3 { void* vt; u8 pad[0x20c]; V4 a; V4 b; } O3;
void* func_001050c8(void) asm("func_001050c8");
void view_init_wrapper(O3*, void*, u32) asm("view_init_wrapper");
extern u8 worldmap_obj_widget_vtable[] asm("worldmap_obj_widget_vtable");
static inline void vset(V4* v, f32 x, f32 y, f32 z, f32 w) { v->x = x; v->y = y; v->z = z; v->w = w; }
// World map object widget constructor (second copy): builds the base view and resets its two vectors.
void func_002c1e80(O3* p, u32 a) asm("func_002c1e80");
void func_002c1e80(O3* p, u32 a) {
    view_init_wrapper(p, func_001050c8(), a);
    p->vt = worldmap_obj_widget_vtable;
    vset(&p->a, 0.0f, 0.0f, 0.0f, 0.0f);
    vset(&p->b, 0.0f, 0.0f, 0.0f, 1.0f);
}
}  // namespace n002c1e80

// ---- 002c1f08 from src/anon/batch_w1768_nsa.cpp
namespace n002c1f08 {
typedef struct V4 { f32 x, y, z, w; } V4;
typedef struct O3 { void* vt; u8 pad[0x20c]; V4 a; V4 b; } O3;
void* func_001050c8(void) asm("func_001050c8");
void view_init_wrapper(O3*, void*, u32) asm("view_init_wrapper");
extern u8 worldmap_obj_widget_vtable[] asm("worldmap_obj_widget_vtable");
static inline void vset(V4* v, f32 x, f32 y, f32 z, f32 w) { v->x = x; v->y = y; v->z = z; v->w = w; }
// World map object widget constructor: builds the base view and resets its two vectors.
void worldmap__ObjWidget__ObjWidget(O3* p, u32 a) asm("worldmap__ObjWidget__ObjWidget");
void worldmap__ObjWidget__ObjWidget(O3* p, u32 a) {
    view_init_wrapper(p, func_001050c8(), a);
    p->vt = worldmap_obj_widget_vtable;
    vset(&p->a, 0.0f, 0.0f, 0.0f, 0.0f);
    vset(&p->b, 0.0f, 0.0f, 0.0f, 1.0f);
}
}  // namespace n002c1f08

// ---- 002c1f90 from src/anon/batch_w1888_nsa.cpp
namespace n002c1f90 {
struct W1888eV {
    f32 x, y, z, w;
    W1888eV() {}
    W1888eV(const W1888eV& o) {
        asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory");
    }
    W1888eV& operator=(const W1888eV& o) {
        if (this != &o) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    W1888eV operator+(const W1888eV& b) const {
        W1888eV r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
    W1888eV operator*(f32 k) const {
        W1888eV r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "f"(k) : "$8", "memory");
        return r;
    }
} __attribute__((aligned(16)));
struct W1888eM {
    W1888eV r[4];
} __attribute__((aligned(16)));
static inline W1888eV operator*(const W1888eM& m, const W1888eV& v) {
    W1888eV r;
    asm volatile(".set noreorder\n\t"
                 "lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\t"
                 "vmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\t"
                 "sqc2 $vf5, 0(%0)\n\t.set reorder"
                 : : "r"(&r), "r"(&m), "r"(&v) : "memory");
    return r;
}
#define QCP(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
#define QCP4(d, s) asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)" : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory")
struct W1888cV {
    f32 x, y, z, w;
    W1888cV() {}
    W1888cV& operator=(const W1888cV& o) { if (this != &o) QCP(this, &o); return *this; }
} __attribute__((aligned(16)));
struct W1888cM {
    W1888cV r[4];
    W1888cM() {}
    W1888cM& operator=(const W1888cM& o) { if (this != &o) QCP4(this, &o); return *this; }
    W1888cM operator*(const W1888cM& b) const {
        W1888cM o;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\t"
            "lqc2 $vf5, 0(%2)\n\tlqc2 $vf6, 16(%2)\n\tlqc2 $vf7, 32(%2)\n\tlqc2 $vf8, 48(%2)\n\t"
            "vmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\t"
            "vmulax.wxyz ACC, $vf1, $vf6x\n\tvmadday.wxyz ACC, $vf2, $vf6y\n\tvmaddaz.wxyz ACC, $vf3, $vf6z\n\tvmaddw.wxyz $vf6, $vf4, $vf6w\n\t"
            "vmulax.wxyz ACC, $vf1, $vf7x\n\tvmadday.wxyz ACC, $vf2, $vf7y\n\tvmaddaz.wxyz ACC, $vf3, $vf7z\n\tvmaddw.wxyz $vf7, $vf4, $vf7w\n\t"
            "vmulax.wxyz ACC, $vf1, $vf8x\n\tvmadday.wxyz ACC, $vf2, $vf8y\n\tvmaddaz.wxyz ACC, $vf3, $vf8z\n\tvmaddw.wxyz $vf8, $vf4, $vf8w\n\t"
            "sqc2 $vf5, 0(%0)\n\tsqc2 $vf6, 16(%0)\n\tsqc2 $vf7, 32(%0)\n\tsqc2 $vf8, 48(%0)\n\t.set reorder"
            : : "r"(&o), "r"(this), "r"(&b) : "memory");
        return o;
    }
} __attribute__((aligned(16)));
struct W1888cA { s32 a, b; };
struct W1888cB { u8 c[4]; };
struct W1888cO { u8 pad[0x150]; W1888cM m150; u8 pad2[0x210 - 0x190]; W1888cV v210; W1888cV v220; };
extern W1888cM worldmap_view_matrix asm("worldmap_view_matrix");
void fmatrix_set_identity(W1888cM*) asm("fmatrix_set_identity");
W1888cM* func_0011b7b0(W1888cM*, W1888cV*) asm("func_0011b7b0");
void menu__ObjWidget__draw(W1888cO*, W1888cA, W1888cB) asm("menu__ObjWidget__draw");
// World map model widget draw: builds its matrix from rotation and position, applies the
// world map view matrix and draws it.
void worldmap__ObjWidget__draw(W1888cO* o, W1888cA a, W1888cB b) asm("worldmap__ObjWidget__draw");
void worldmap__ObjWidget__draw(W1888cO* o, W1888cA a, W1888cB b)
{
    W1888cM m;
    W1888cV* t = &m.r[3];
    fmatrix_set_identity(&m);
    m = *func_0011b7b0(&m, &o->v210);
    *t = o->v220;
    {
        W1888cM r = worldmap_view_matrix * m;
        o->m150 = r;
    }
    menu__ObjWidget__draw(o, a, b);
}
}  // namespace n002c1f90

// ---- 002c20f8 from src/anon/batch_w43.cpp
namespace n002c20f8 {
struct V4 {
    u32 w[4];
} __attribute__((aligned(16)));
extern V4 worldmap_view_eye asm("worldmap_view_eye");
extern V4 worldmap_view_target asm("worldmap_view_target");
struct M4 { V4 r[4]; };
extern M4 worldmap_view_matrix asm("worldmap_view_matrix");
static inline void cpq(void* d, const void* s) {
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
}
void YS__MATH__MakeMatrix(M4*, V4*, V4*) asm("YS__MATH__MakeMatrix");
// World map: sets the camera point and rebuilds the view matrix from it.
void worldmap_set_view_eye(V4* a) asm("worldmap_set_view_eye");
void worldmap_set_view_eye(V4* a) {
    if (a != &worldmap_view_eye) cpq(&worldmap_view_eye, a);
    M4 m;
    YS__MATH__MakeMatrix(&m, &worldmap_view_target, &worldmap_view_eye);
    if (&m != &worldmap_view_matrix)
        asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                     "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                     : : "r"(&worldmap_view_matrix), "r"(&m) : "$8", "$9", "$10", "$11", "memory");
}
}  // namespace n002c20f8

// ---- 002c2168 from src/anon/batch_w44.cpp
namespace n002c2168 {
struct Q16 { u32 w[4]; } __attribute__((aligned(16)));
void YS__MATH__MakeMatrix(void*, void*, void*) asm("YS__MATH__MakeMatrix");
struct M64 { Q16 r[4]; };
extern Q16 worldmap_view_target asm("worldmap_view_target");
extern Q16 worldmap_view_eye asm("worldmap_view_eye");
extern M64 worldmap_view_matrix asm("worldmap_view_matrix");
// Sets a model view's target and rebuilds its view matrix from it.
void worldmap_set_view_target(Q16* q) asm("worldmap_set_view_target");
void worldmap_set_view_target(Q16* q) {
    Q16* d = &worldmap_view_target;
    if (q != d) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(q) : "$8", "memory");
    M64 m;
    YS__MATH__MakeMatrix(&m, d, &worldmap_view_eye);
    M64* e = &worldmap_view_matrix;
    if (&m != e)
        asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                     "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                     : : "r"(e), "r"(&m) : "$8", "$9", "$10", "$11", "memory");
}
}  // namespace n002c2168

// ---- 002c21d8 (gap, never written): empty function
namespace n002c21d8 {
void func_002c21d8() asm("func_002c21d8");
void func_002c21d8() {}
}  // namespace n002c21d8

// worldmap::WM_TOTAL_INFO::getBaseNum table (0x375540), last object of the file's .rodata.
extern const s16 R_00375540[16] asm("worldmap_total_info_base_num_table") = {
    0, 2, 1, -1, 3, 5, 4, -1, 6, 9, 8, -1, 10, 5, 4, -1,
};

// File statics in .bss (0x1e2bca0-0x1e2bd00): the trap result vector/matrix buffers used by
// 0x2c1f90, 0x2c20f8 and 0x2c2168. The empty ctor/dtor of the first one gives the empty
// static initialiser 0x2c21e0 and its _GLOBAL__I_ (0x2c21e8) / _GLOBAL__D_ (0x2c2208) stubs.
struct SVec2c21e0 {
    f32 x, y, z, w;
    SVec2c21e0() {}
    ~SVec2c21e0() {}
} __attribute__((aligned(16)));
struct PVec2c21e0 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct PMat2c21e0 { PVec2c21e0 r[4]; } __attribute__((aligned(16)));
static SVec2c21e0 s_bca0 asm("worldmap_view_eye");
static PVec2c21e0 s_bcb0 asm("worldmap_view_target");
static PMat2c21e0 s_bcc0 asm("worldmap_view_matrix");



