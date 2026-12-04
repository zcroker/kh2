#include "../common/types.h"

// 128-bit lq/sq copy: the original's FVector operator= (hand-written asm in kn).
#define QCOPY1757(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")

struct W1757Vec {
    f32 x, y, z, w;
    W1757Vec& operator=(const W1757Vec& o) {
        if (this != &o) QCOPY1757(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));

struct W1757Obj {
    u8 pad[0x540];
    W1757Vec pos;
};

struct W1757V3 { f32 x, y, z; };
struct W1757Timer {
    u8 pad[4];
    s32 cnt;
    W1757V3 p;
};
struct W1757V4 { f32 x, y, z, w; };

extern "C" {
extern W1757V4 D_00350990;
void YS__OBJ__is_valid(void*);
void YS__OBJ__make_matrix(void*);
u32 func_001024a8(...);

void W1757_set_pos(W1757Obj* self, const W1757Vec& v) asm("_ZN2YS3OBJ7set_posERKN2kn7FVectorE");
void W1757_set_pos(W1757Obj* self, const W1757Vec& v);  // 0x0016ace0: definition moved into src/anon/unit_00169f98.cpp

// Counts down; when the count runs out, publishes the position (w = 0).
void YS__trap_bg_set_belt_conveyor_task(W1757Timer* o);  // 0x001733f8: definition moved into src/anon/unit_00171e58.cpp
}
