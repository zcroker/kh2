// 002eb1e8: vector distance check (C++ with VU0/lq inline asm helpers and register pins inherited from w3767; w3828 fixed the last delay slot with a tie on tb after func_002cbed8 and an empty tie on m)
#include "../common/types.h"
extern "C" {
struct V3 {
    f32 x, y, z, w;
    V3() {}
    V3& operator=(const V3& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct B3 { f32 v[8]; };
#define F3(o, off, T) (*(T*)((u8*)(o) + (off)))
extern u8* D_0034e948;
s32 func_002eb068(u8*);
void* YS__UNIT_GROUP__Search(s32);
s32 YS__OBJ__set_path(u8*, s32, void*);
V3* YS__OBJ__get_pos(u8*);
void func_002cbec0(void*, V3*);
V3 func_002cbed8(void*);
V3 Ts__ACTION_SKATEBOARDEDGE__Start(u8*, s32);
s32 func_002eaf40(u8*);
void func_00190128(B3*);
void func_00190878(B3*, s32, s32);
s32 YS__PLAYER_COMMAND__override(s32, s32, s32, B3*, s32, s32);
double fptodp(f32) __attribute__((const));
s32 dpcmp(double, double) __attribute__((const));

static inline __attribute__((always_inline)) void vsub(const V3* a, const V3* b, V3* d) {
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
        : : "r"(a), "r"(b), "r"(d) : "memory");
}
static inline __attribute__((always_inline)) V3 operator-(const V3& a, const V3& b) {
    V3 r; vsub(&a, &b, &r); return r;
}
static inline __attribute__((always_inline)) f32 vlen(const V3* v) {
    f32 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0\n\t.set reorder"
        : "=f"(r) : "r"(v) : "$8", "memory");
    return r;
}

V3* func_002cbed8r(V3*, void*) asm("func_002cbed8");
V3* func_002eaf48r(V3*, u8*, s32) asm("Ts__ACTION_SKATEBOARDEDGE__Start");
// 002eb1e8: moved to src/anon/unit_002eaf38.cpp
}
