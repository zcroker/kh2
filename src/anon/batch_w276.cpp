#include "../common/types.h"
struct XC { s32 o0; s32 o4; s32 o8; };
struct X { u8 pad[12]; s32 c; };
struct K { s32 id; s32 idx; s32 off; };
struct S { f32 f0; f32 f4; u8* p8; };
struct M { u8 pad[128]; u8* tbl; u8 pad2[168 - 132]; u64 fl; };
extern u8 D_01d9e360[];
extern M* D_01d9e6e0;
extern s32 D_01d9ea9c;
extern "C" {
void sceVu0SubVector(void*, void*, void*);  // vec4_sub
f32 func_002229a0(void*);  // vec3_length
void sceVu0Normalize(void*, void*);  // vec4_normalize
void sceVu0ScaleVector(void*, void*, f32);  // vec_scale_by_f12
void func_00222750(void*, void*, void*);
void pppKeGrvEff(u8* a, K* k, X* x);  // 0x001fbfd8: definition moved into src/anon/unit_001fb350.cpp
}

#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QV {
    f32 x, y, z, w;
    QV() {}
    QV(const QV& o) { asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory"); }
    QV& operator=(const QV& o) { if (this != &o) QCOPY(this, &o); return *this; }
    void zero() { asm volatile("vsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(this) : "memory"); }
} __attribute__((aligned(16)));
struct QM { QV r[4]; };
static inline void mulmv(QV* o, const QM* m, const QV* v) {
    asm volatile(".set noreorder\n\tlqc2 $vf5, 0(%1)\n\tlqc2 $vf1, 0(%2)\n\tlqc2 $vf2, 16(%2)\n\tlqc2 $vf3, 32(%2)\n\tlqc2 $vf4, 48(%2)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)\n\t.set reorder" : : "r"(o), "r"(v), "r"(m) : "memory");
}

static inline f32 normalize(QV* v) {
    f32 len;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)" : "=f"(len) : "r"(v) : "$8", "memory");
    return len;
}
static inline f32 dot3(QV* v) {
    register f32 d asm("$f0");
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0" : "=f"(d) : "r"(v) : "$8", "memory");
    return d;
}
struct O { u8 pad[16]; QV v16; QV v32; };
struct GP { f32 f0, f4, f8, f12, f16, f20, f24, f28, g32; };
extern GP D_00363630;
extern "C" {
u64 fptodp(f32);  // float_to_double
s32 dpcmp(u64, u64);  // double_compare
void YS__OBJ__set_movement(O*, QV*, f32);  // copy_quad_at16_and_len
QV kn__MotionPrototype0__calcLimitValue(O*, f32, f32);
void YS__OBJ__turn_to_dir(O*, QV*);
QV func_002ede48(O*, QV*, f32, f32);
QV Ts__ACTION_LIMIT_HOVER__calc_movement(void* unused, O* o);  // 0x002ed068: definition moved into src/anon/unit_002ecdb0.cpp
}

struct O2 { u8 pad[64]; QM m64; u8 pad2[320 - 128]; QV v320; u8 pad3[496 - 336]; QV v496; u8 pad4[1372 - 512]; f32 f1372; };
extern "C" {
s32 func_001c0cd8(O2*);
s32 func_0019c400(O2*);
void YS__OBJ__add_rot(O2*, f32);
void fmatrix_set_identity(QM*);
void YS__MOTION__get_trans(QV*, QV*);
f32 func_0017ce10(f32);
void func_0011b720(QM*, f32);
// 001835f8: moved to src/anon/unit_00183088.cpp
}

static inline void vsub3(QV* d, const QV* a, const QV* b) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(a), "r"(b) : "memory");
}
static inline void cross(QV* d, const QV* a, const QV* b) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf3, $vf0, $vf0\n\tvopmula.xyz ACC, $vf1, $vf2\n\tvopmsub.xyz $vf3, $vf2, $vf1\n\tsqc2 $vf3, 0(%0)" : : "r"(d), "r"(a), "r"(b) : "memory");
}
static inline void transl(QM* m, const QV* b) {
    asm volatile("lqc2 $vf1, 48(%0)\n\tlqc2 $vf2, 0(%1)\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 48(%0)" : : "r"(m), "r"(b) : "memory");
}
static inline void invortho(QM* m) {
    asm volatile("lq $8, 0(%0)\n\tlq $9, 16(%0)\n\tlq $10, 32(%0)\n\tqmfc2 $11, $vf0\n\tlqc2 $vf4, 48(%0)\n\tpextlw $12, $9, $8\n\tpextuw $13, $9, $8\n\tpextlw $14, $11, $10\n\tpextuw $15, $11, $10\n\tpcpyld $8, $14, $12\n\tpcpyud $9, $12, $14\n\tpcpyld $10, $15, $13\n\tqmtc2 $8, $vf1\n\tqmtc2 $9, $vf2\n\tqmtc2 $10, $vf3\n\tvmulax.xyz ACC, $vf1, $vf4x\n\tvmadday.xyz ACC, $vf2, $vf4y\n\tvmaddz.xyz $vf4, $vf3, $vf4z\n\tvsub.xyz $vf4, $vf0, $vf4\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsqc2 $vf4, 48(%0)" : : "r"(m) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}
struct Cam { u8 pad[16]; QM m; QV eye; QV at; QV up; f32 roll; };
extern "C" {
void fmatrix_set_identity(QM*);
void func_0011b768(QM*, f32);
// 00107118: moved to src/naka/libkn/camera.cpp
}
