#include "../common/types.h"

struct V1dbd68 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct Box1dbd68 { V1dbd68 lo, hi; };
static inline void VAdd1dbd68(V1dbd68* d, const V1dbd68* a, const V1dbd68* b) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(d), "r"(a), "r"(b) : "memory");
}
extern "C" {
extern s8 D_01d5bac0;
extern s8 D_01d5bac8;
extern V1dbd68 D_01d5bad0;
extern V1dbd68 D_01d5bae0;
void func_001dbf80(void);
void func_001dbf88(void);
s32 func_002fd188(void (*)(void));
void YS__BG__IsCulling(Box1dbd68*);
void Aabbox_1dbd68(Box1dbd68*, const V1dbd68*, const V1dbd68*) asm("_ZN2dk6AabboxC1ERKN2kn7FVectorES4_");
/* Two function-local statics (guard byte + vector, destructor thunk registered
   with atexit), written out by hand so the thunks keep their own addresses. */
// 001dbd68: moved to src/anon/unit_001dbbe0.cpp
}

/* 001f1728 left out: its VU0 copies need tag comments that only stop gcc cross-jumping (owner rule). */

struct M2efe18 { u8 pad0[48]; f32 time; };
struct O2efe18 { u8 pad0[320]; M2efe18 mot; };
extern "C" {
extern f32 D_00349e10;
f32 YS__MOTION__get_length(M2efe18*, s32);
f32 YS__MOTION__get_loop_top(M2efe18*, s32);
f32 func_002f8b00(f32, f32);
// 002efe18: moved to src/anon/unit_002efd68.cpp
}
