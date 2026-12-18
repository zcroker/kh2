/*
 * System overview: fade value helpers (YS::FADE).
 * What it does in the game: YS::FADE::start begins a fade from one value to another over a time
 *   (jumping straight there when the time is 0); the step function moves the value toward 0 or 1 by
 *   its speed and reports whether it is still fading. Used for screen and object fades.
 */
// Linked unit 0x1ad990-0x1ada38: fade value helpers (set target, step toward 0 or 1).
// .rodata at 0x36d7a4 (1.0f only, 4-aligned), so this file ends before 0x1ada38.
#include "../common/types.h"

// ---- 001ad990 from src/anon/batch_w21.cpp
namespace n001ad990 {
// Starts a fade from `a` to `b` over time `t` (jumps to `b` when `t` is 0).
void YS__FADE__start(u32, f32, f32, f32) asm("_Z15YS__FADE__startjfff");
void YS__FADE__start(u32 p, f32 a, f32 b, f32 t) {
    f32* o = (f32*)p;
    if (0.0f < t) {
        o[0] = a;
        o[1] = (b - a) / t;
    } else {
        o[0] = b;
        o[1] = 0.0f;
    }
}
}  // namespace n001ad990

// ---- 001ad9c8 from src/anon/batch_w43.cpp
namespace n001ad9c8 {
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
// Steps a fade value toward 0 or 1 by its speed; stops at the ends. Returns 1 while
// fading, 0 when idle.
s32 YS__FADE__exec(f32* p) asm("YS__FADE__exec");
s32 YS__FADE__exec(f32* p) {                             
    if (p[1] == 0.0f) return 0;
    f32 v = p[0] + p[1] * dk_vsync_func_frame_time;
    p[0] = v;
    if (v <= 0.0f) {
        p[0] = 0.0f;
        p[1] = 0.0f;
    } else if (1.0f <= v) {
        p[0] = 1.0f;
        p[1] = 0.0f;
    }
    return 1;
}
}  // namespace n001ad9c8

