#include "../common/types.h"

/* 16-byte vector with an lq/sq copy assignment (hand-written VU-style copy). */
struct W1774Vec {
    f32 x, y, z, w;
    W1774Vec() {}
    W1774Vec& operator=(const W1774Vec& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));

struct W1774Obj {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(void*);
};

extern "C" {

struct W1774Node { u8 pad[0x30]; u8 sub[0x90]; W1774Node* next; };
extern W1774Node* D_01c60cd8;
u8* YS__BTLOBJ__Each(u8*);
void YS__ATTACK_CHECK__unhit(void*, s32);

static inline W1774Node* w1774_next(W1774Node* q) { if (!q) return D_01c60cd8; return q->next; }

void YS__ATTACK__refresh(s32 a0);  // 0x0018e040: definition moved into src/anon/unit_0018d050.cpp

W1774Vec func_0019fbe0r(void) asm("YS__ACTION_BLOW__calc_movement");
s32 YS__ACTION_CARPETJUMP__CheckLand(void*, W1774Vec*);

W1774Vec* func_001c8fe8(W1774Vec* r, W1774Obj* o, void* x);  // 0x001c8fe8: definition moved into src/anon/unit_001c8e80.cpp

}
