// Orbiting object move (same object as 002d2b50). Built with -fno-strict-aliasing.
#include "../common/types.h"
extern "C" {
struct V2d31b0 {
    f32 x, y, z, w;
    V2d31b0() {}
    void Set3(f32 ax, f32 ay, f32 az) { x = ax; y = ay; z = az; w = 0.0f; }
    V2d31b0(f32 ax, f32 ay, f32 az, f32 aw) { x = ax; y = ay; z = az; w = aw; }
    V2d31b0(const V2d31b0& o) { asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory"); }
    V2d31b0 operator+(const V2d31b0& b) const
    {
        V2d31b0 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
    V2d31b0& operator+=(const V2d31b0& b)
    {
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&b) : "memory");
        return *this;
    }
    V2d31b0& operator*=(f32 k)
    {
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(this), "f"(k) : "$8", "memory");
        return *this;
    }
    V2d31b0& operator=(const V2d31b0& o)
    {
        if (this != &o) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    V2d31b0 operator-(const V2d31b0& b) const
    {
        V2d31b0 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
    f32 normalize()
    {
        f32 len;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)\n\t.set reorder" : "=f"(len) : "r"(this) : "$8", "memory");
        return len;
    }
} __attribute__((aligned(16)));
struct O2d31b0 {
    u8 pad0[264];
    u32 f264;
    u8 pad1[1344 - 268];
    V2d31b0 pos;
    u8 pad2[2780 - 1360];
    f32 height;
    u8 pad3[2800 - 2784];
    u8 lflag[4];
    s32 f2804;
    void* rec;
    u8 pad4[2864 - 2812];
    V2d31b0 dir;
    V2d31b0 to;
    f32 ang, radius, angVel, f2908, period, phase, bob;
    u8 pad5[2944 - 2924];
    u8 f2944;
    u8 pad6[3];
    f32 timer[64];
    bool InAir() { return 0.0f < height; }
};
extern void* D_00361f60;
extern f32 D_00349e10;
void YS__OBJ___OVR_exec(O2d31b0*);
void o2d31b0_set(void*, u32, s32) asm("_Z14Ti__LFlag__setjjjj");
s32 o2d31b0_is_attach(O2d31b0*) asm("_ZN2YS3OBJ9is_attachEv");
V2d31b0* Ti__MGOarashi__get_camera_movement(void*);
V2d31b0 Ti__MGOarashi__get_vacuum_movement(void*, O2d31b0*);
void Ti__MGOarashiGimObj__appear_fall_prize(O2d31b0*);
f32 func_002d48b8(f32);
f32 cosf(f32);
f32 sinf(f32);
// Moves the object: attach check, circular path around "to", pending timers, bobbing.
void Ti__MGOarashiGimObj___OVR_exec(O2d31b0* o);  // 0x002d31b0: definition moved into src/anon/unit_002d2498.cpp

}
