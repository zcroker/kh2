#include "../common/types.h"
struct V1d65f8 {
    f32 x, y, z, w;
    V1d65f8() {}
    V1d65f8& operator=(const V1d65f8& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
void YS__BG__GetGroundPos(unsigned int, unsigned int, unsigned int, float, float);
extern "C" {
static inline V1d65f8 sub_1d65f8(const V1d65f8& a, const V1d65f8& b) {
    V1d65f8 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
        : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
extern u32 D_003638d0;
static inline s32 rnd_1d65f8(s32 n) {
    D_003638d0 = D_003638d0 * 0x10dcd;
    return ((u64)D_003638d0 * n) >> 32;
}
struct O1d65f8 { u8 p0[64]; V1d65f8 v40; u8 p50[4]; void* cb; void* owner; u8 p5c[4]; };
struct S1d65f8 { u8 p0[20]; u8 heap[4]; };
struct T1d65f8 { u8 p0[2548]; T1d65f8* p9f4; };
V1d65f8* YS__OBJ__get_pos(void*);
void copy_2quads_and_ratio(void*, V1d65f8*, void*, void*);
s32 YS__MASSOBJ__APPEAR_ITER__exec(void*, V1d65f8*, s32);
O1d65f8* YS__SIZEBLOCK__alloc(void*, s32, void*);
void YS__CROWDEFFECT__CROWDEFFECT(O1d65f8*, T1d65f8*, V1d65f8*, V1d65f8*);
void func_001ce618(void);
extern V1d65f8 D_01d5ba78;
extern V1d65f8 D_01d5ba88;
void YS__CROWD_N_MU060___OVR_appear(T1d65f8* self, void* a, void* b);  // 0x001d65f8: definition moved into src/anon/unit_001d63a8.cpp
}

extern "C" {
struct V2bff98 {
    f32 x, y, z, w;
    V2bff98() {}
    V2bff98& operator=(const V2bff98& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline V2bff98 add_2bff98(const V2bff98& a, const V2bff98& b) {
    V2bff98 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
        : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline V2bff98 sub_2bff98(const V2bff98& a, const V2bff98& b) {
    V2bff98 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
        : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline V2bff98 lerp_2bff98(const V2bff98& a, const V2bff98& b, f32 t) {
    V2bff98 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tmfc1 $8, %3\n\tqmtc2 $8, $vf3\n\tvaddw.x $vf4, $vf0, $vf0w\n\tvsub.x $vf4, $vf4, $vf3\n\tvmulax.wxyz ACC, $vf2, $vf3x\n\tvmaddx.wxyz $vf1, $vf1, $vf4x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
        : : "r"(&r), "r"(&a), "r"(&b), "f"(t) : "$8", "memory");
    return r;
}
static inline V2bff98 scale_2bff98(const V2bff98& a, f32 s) {
    V2bff98 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
        : : "r"(&r), "r"(&a), "f"(s) : "$8", "memory");
    return r;
}
struct O2bff98 {
    u32 vt;
    u8 p4[12];
    V2bff98 a;      // 0x10
    V2bff98 b;      // 0x20
    u8 p30[0x54 - 0x30];
    u8 sub[8];      // 0x54
    s32 f5c;        // 0x5c
    s32 f60;        // 0x60
    f32 f64;        // 0x64
    u8 p68[8];
    V2bff98 v70;
    V2bff98 v80;
    V2bff98 v90;
    V2bff98 va0;
    V2bff98 vb0;
    V2bff98 vc0;
};
void func_0031cc28(void*) asm("_Z13func_0031cc28Pv");
void worldmap__Camera__initialize(O2bff98*);
extern u8 D_00361da8;
extern u8 D_00361a60;
void worldmap__EventCamera__ctor(O2bff98* self, V2bff98* p, V2bff98* q, f32 t);  // 0x002bff98: definition moved into src/anon/unit_002bebd0.cpp
}
