/*
 * System overview: the game's random number helpers.
 * What it does in the game: wraps srand for seeding and returns random integers (0 up to n, or a
 *   range [a, b)) and random floats (0 up to x, or a range); used everywhere for AI, effects and
 *   drops.
 * Main functions: rand_seed, kn::vrand_range, kn::vrandf, kn::vrandf_range.
 * Connections: the C library rand/srand.
 */
#include "../common/types.h"

// Random number helpers (0x106490-0x1065d8): srand wrapper, integer and float ranges.

// ---- 00106490 (from src/anon/tiny_wrappers_more.cpp)
namespace n00106490 {
u32 srand(u32, u32, u32, u32) asm("srand");
u32 rand_seed(u32 a0, u32 a1, u32 a2, u32 a3) asm("rand_seed");
u32 rand_seed(u32 a0, u32 a1, u32 a2, u32 a3) {
    return srand(a0, a1, a2, a3);
}
}  // namespace n00106490

// ---- 001064a8 (from src/anon/batch_w38.cpp)
namespace n001064a8 {
struct NoTail { ~NoTail() {} };
s32 func_002fea18(void) asm("func_002fea18");
void __fixunssfsi(f32) asm("__fixunssfsi");
// Returns a random integer from 0 up to n.
void kn__vrand(void* n) asm("kn__vrand");
void kn__vrand(void* n) {  
    NoTail g;
    f32 x = (f32)(u32)n;
    s32 r = func_002fea18();
    __fixunssfsi(x * (f32)r / 2147483520.0f);
}
}  // namespace n001064a8

// ---- 00106520 (from src/anon/tiny_jal_wrappers_flex.cpp)
namespace n00106520 {
u32 kn__vrand(u32, u32, u32, u32) asm("kn__vrand");
// Returns a random integer in the range [a0, a1).
u32 kn__vrand_range(u32 a0, u32 a1, u32 a2, u32 a3) asm("kn__vrand_range");
u32 kn__vrand_range(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, result = 0u, r16 = 0u;
    r5 = (u32)(r5 - r4);
    r16 = r4;
    r4 = r5;
    result = kn__vrand(r4, r5, r6, r7);  
    r16 = (u32)(r16 + result);
    result = r16;
    return result;
}
}  // namespace n00106520

// ---- 00106558 (from src/anon/batch_w63.cpp)
namespace n00106558 {
s32 func_002fea18(void) asm("func_002fea18");
f32 kn__vrandf(f32 x) asm("kn__vrandf");
f32 kn__vrandf(f32 x) {
    return x * (f32)func_002fea18() / 2147483520.0f;
}
}  // namespace n00106558

// ---- 001065a8 (from src/anon/batch_w7.cpp)
namespace n001065a8 {
f32 kn__vrandf(f32) asm("kn__vrandf");
f32 kn__vrandf_range(f32 a, f32 b) asm("kn__vrandf_range");
f32 kn__vrandf_range(f32 a, f32 b) {
    return a + kn__vrandf(b - a);
}
}  // namespace n001065a8

