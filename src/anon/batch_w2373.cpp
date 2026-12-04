#include "../common/types.h"

struct P2db968 { u8 pad[0x48]; f32 x; f32 y; };

static inline u8 ca88_anyFlag(u32 fl) {
    u8 r = 0;
    if (fl & 4) goto set;
    if (fl & 8) goto set;
    if (!(fl & 0x10)) goto out;
set:
    r = 1;
out:
    return r;
}

extern "C" {
P2db968* func_002d73f0(s32);
void Ti__IntervalVoice__start(f32, f32, s32, s32, s32, void*);
extern s32 D_00361f60;
extern u8 D_003628e8[];
extern u8 D_003628f8[];

// 0017ca88: moved to src/anon/unit_0017c400.cpp

/* The always_inline helper (argument b = a + 0xba0 passed in) reproduces the original's saved-but-unused s4. */
static inline __attribute__((always_inline)) void db968_draw(s32 b, s32 a, s32 mode, void* tex, s32 g) {
    P2db968* p = func_002d73f0(g);
    P2db968* q = func_002d73f0(g);
    Ti__IntervalVoice__start(p->x, q->y, b, a, mode, tex);
}

/* 002db968: draw element a (style 3 or 6) at the current target's x/y. */
void Ti__Afp__calc_local_matrix(s32 a, u8 f);  // 0x002db968: definition moved into src/anon/unit_002da040.cpp
}
