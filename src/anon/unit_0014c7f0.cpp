/*
 * System overview: the play clock, timers and the vsync/frame timing (dk::Clock, dk::Vsync).
 * What it does in the game: counts the total play time and per-world time shown in the save files,
 *   keeps general timers, and on every vertical blank updates the clock, counts frames and works out
 *   the frame time used by all movement, including slow or fast game speed changes.
 * Main functions: timer_clear_all, dk__Clock__vCountToHMSMS/newGame/iupdatePlayTime,
 *   Clock::getPlayTimeToHMSMS; dk__Vsync__init/vSyncCallback/vsync_task/update_frame_time,
 *   vsync_update_frame_time, dk__Vsync__gameSpeedTask.
 * Globals: dk_timer_frames, dk_timer_start_frame, dk_timer_limit, dk_timer_count and the frame time
 *   values (dk_vsync_frame_time and friends) read all over the game.
 */
// Linked unit 0x0014c7f0-0x0014d298 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include <stdarg.h>
typedef unsigned int u128 __attribute__((mode(TI)));
typedef unsigned int W1820u128 __attribute__((mode(TI)));
#include "../tozawa/menu_sound.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../harata/libdk/timer.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../harata/libdk/clock.hpp"

// 0014c7f0 (was gap)
namespace n0014c7f0 {
// dk::Timer per-frame update (registered by 0x14c908)
extern s32 dk_timer_frames asm("dk_timer_frames");
extern s32 dk_timer_start_frame asm("dk_timer_start_frame");
extern s32 dk_timer_limit asm("dk_timer_limit");
extern s32 dk_timer_count asm("dk_timer_count");
extern u32 dk_timer_state asm("dk_timer_state");
extern u8 dk_timer_is_down asm("dk_timer_is_down");
u32 func_0014ca10_7f0() asm("_Z17get_global_359e0cjjjj");
void func_001991a8_7f0(s32, s32) asm("YS__SIGNAL__Call");
// Per-frame step of the HUD timer: state 1 turns into 2 (running). While running it counts down
// from the limit, or up from the start frame (capped at 0x34bbf); on reaching zero or the limit it
// stops and sends signal 74.
void gap_0014c7f0() asm("gap_0014c7f0");
void gap_0014c7f0() {
    if (func_0014ca10_7f0()) return;
    switch (dk_timer_state) {
    case 0:
        return;
    case 1:
        dk_timer_state = 2;
        return;
    case 2:
        break;
    default:
        return;
    }
    if (dk_timer_is_down == 1) {
        dk_timer_count = dk_timer_limit - (dk_timer_frames - dk_timer_start_frame);
        if (dk_timer_count > 0) return;
        dk_timer_count = 0;
        dk_timer_state = 0;
        func_001991a8_7f0(74, 0);
    } else {
        dk_timer_count = dk_timer_frames - dk_timer_start_frame;
        if (dk_timer_count > 0x34bbf) {
            dk_timer_count = 0x34bbf;
            return;
        }
        if (dk_timer_limit <= 0) return;
        if (dk_timer_count < dk_timer_limit) return;
        dk_timer_count = dk_timer_limit;
        dk_timer_state = 0;
        func_001991a8_7f0(74, 0);
    }
}
}  // namespace n0014c7f0

// 0014c8e0 (was src/anon/tiny_auto80_solver.cpp)
namespace n0014c8e0 {
void timer_clear_all(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z15timer_clear_alljjjjjjjj");
extern u8 dk_timer_frames asm("dk_timer_frames");
extern u8 dk_timer_pause_flags asm("dk_timer_pause_flags");
extern u8 dk_timer_count asm("dk_timer_count");
extern u8 dk_timer_state asm("dk_timer_state");
// Clears all timers and their pause flags.
/*TARGET 0014c8e0*/
void timer_clear_all(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z15timer_clear_alljjjjjjjj");
void timer_clear_all(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32* r15 = (u32*)&dk_timer_frames;
    u32* r14 = (u32*)&dk_timer_count;
    *r15 = 0;
    *r14 = 0;
    r15 = (u32*)&dk_timer_pause_flags;
    r14 = (u32*)&dk_timer_state;
    *r15 = 0;
    *r14 = 0;
}
}  // namespace n0014c8e0

// 0014c908 (was src/anon/auto200_999.cpp)
namespace n0014c908 {
// to_1025f8
u32 func_00102788(u32, u32, u32, u32) asm("_Z13func_00102788jjjj");
void timer_clear_all() asm("_Z15timer_clear_allv");
extern u8 D_0014c7f0 asm("D_0014c7f0");
extern u32 D_0032b91c asm("D_0032b91c");
/*TARGET 0014c908*/
// 0x0011ee18: definition moved into src/anon/unit_0011c128.cpp

u32 dk__Timer__init() asm("_Z15dk__Timer__initv");
// 0x0011ee18: definition moved into src/anon/unit_0011c128.cpp

u32 dk__Timer__init() {
    timer_clear_all();
    u32 a0 = D_0032b91c;
    return func_00102788(a0, 0, 1, (u32)&D_0014c7f0);
}
}  // namespace n0014c908

// 0014c940 (was src/anon/batch_w10.cpp)
namespace n0014c940 {
extern s32 dk_timer_limit asm("dk_timer_limit");
extern u8 dk_timer_is_down asm("dk_timer_is_down");
extern s32 dk_timer_count asm("dk_timer_count");
extern s32 dk_timer_state asm("dk_timer_state");
void Timer_setCountDown(u32) asm("_ZN2dk5Timer12setCountDownEj");
/*TARGET 0014c940*/
// 0x00123dd0: definition moved into src/anon/unit_00123990.cpp

// 00135ff0: moved to src/naka/libkn/effect_observer.cpp

void Timer_setCountDown(u32 n) asm("_ZN2dk5Timer12setCountDownEj");
// 0x00123dd0: definition moved into src/anon/unit_00123990.cpp

// 00135ff0: moved to src/naka/libkn/effect_observer.cpp

void Timer_setCountDown(u32 n) {
    n *= 60;
    dk_timer_state = 0;
    dk_timer_count = n;
    dk_timer_is_down = 1;
    dk_timer_limit = n;
}
}  // namespace n0014c940

// 0014c970 (was src/anon/tiny_auto80_queue.cpp)
namespace n0014c970 {
extern u32 dk_timer_limit asm("dk_timer_limit");
extern u32 dk_timer_count asm("dk_timer_count");
extern u32 dk_timer_state asm("dk_timer_state");
extern u32 dk_timer_is_down asm("dk_timer_is_down");
/*TARGET 0014c970*/
// 0x00146e88: definition moved into src/anon/unit_00145600.cpp

void dk__Timer__setCountUp(u32 a0) asm("_Z21dk__Timer__setCountUpj");
// 0x00146e88: definition moved into src/anon/unit_00145600.cpp

void dk__Timer__setCountUp(u32 a0) {
    a0 = a0 * 60;
    *(u8*)&dk_timer_is_down = 0;
    dk_timer_limit = a0;
    dk_timer_state = 0;
    dk_timer_count = 0;
}
}  // namespace n0014c970

// 0014c9a0 (was src/harata/libdk/timer.cpp)
namespace dk { // method 0014c9a0
extern u32 dk_timer_is_down asm("dk_timer_is_down");
// Returns 1 if the timer is counting down.
/*TARGET 0014c9a0*/
u32 Timer::isDown() {
    u32 v = *(u8*)&dk_timer_is_down;
    v ^= 0x1u;
    return (v < 1u);
}
}  // dk

// 0014c9b8 (was src/anon/batch_w5.cpp)
namespace dk { // method 0014c9b8
extern u32 dk_timer_frames asm("dk_timer_frames");
extern u32 dk_timer_start_frame asm("dk_timer_start_frame");
extern u32 dk_timer_state asm("dk_timer_state");
void Timer::start() {
    dk_timer_start_frame = dk_timer_frames;
    dk_timer_state = 1;
}
}  // dk

// 0014c9d8 (was src/anon/batch_w1725_g.cpp)
namespace n0014c9d8 {
// dk::Timer pause flags. + -g: the original keeps the store before
// jr ra with an unfilled (nop) delay slot.
extern volatile u32 dk_timer_pause_flags asm("dk_timer_pause_flags");
void Timer_pauseOn(u32 f) asm("_ZN2dk5Timer7pauseOnEj");
/*TARGET 0014c9d8*/
void Timer_pauseOn(u32 f) asm("_ZN2dk5Timer7pauseOnEj");
void Timer_pauseOn(u32 f) { dk_timer_pause_flags |= f; }
}  // namespace n0014c9d8

// 0014c9f0 (was src/anon/batch_w1725_g.cpp)
namespace n0014c9f0 {
// dk::Timer pause flags. + -g: the original keeps the store before
// jr ra with an unfilled (nop) delay slot.
extern volatile u32 dk_timer_pause_flags asm("dk_timer_pause_flags");
void Timer_pauseOff(u32 f) asm("_ZN2dk5Timer8pauseOffEj");
/*TARGET 0014c9f0*/
void Timer_pauseOff(u32 f) asm("_ZN2dk5Timer8pauseOffEj");
void Timer_pauseOff(u32 f) { dk_timer_pause_flags &= ~f; }
}  // namespace n0014c9f0

// 0014ca10 (was src/anon/tiny.cpp)
namespace n0014ca10 {
extern u32 dk_timer_pause_flags asm("dk_timer_pause_flags");
/*TARGET 0014ca10*/
// 0x0014ac08: definition moved into src/harata/libdk/fade.cpp

u32 get_global_359e0c(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z17get_global_359e0cjjjj");
// 0x0014ac08: definition moved into src/harata/libdk/fade.cpp

u32 get_global_359e0c(u32 a0, u32 a1, u32 a2, u32 a3) {  // get_global_359e0c
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (dk_timer_pause_flags != 0);
}
}  // namespace n0014ca10

// 0014ca20 (was src/anon/batch_w2.cpp)
namespace n0014ca20 {
extern u32 dk_timer_count asm("dk_timer_count");
extern u32 dk_timer_state asm("dk_timer_state");
/*TARGET 0014ca20*/
// 0x00143448: definition moved into src/anon/unit_00142c90.cpp

u32 dk__Timer__end(void) asm("dk__Timer__end");
// 0x00143448: definition moved into src/anon/unit_00142c90.cpp

u32 dk__Timer__end(void) {
    u32 r = dk_timer_count;
    dk_timer_state = 0;
    return r;
}
}  // namespace n0014ca20

// 0014ca38 (was src/anon/tiny.cpp)
namespace n0014ca38 {
extern u8 dk_timer_count asm("dk_timer_count");
void timer_get_count(void*) asm("_Z15timer_get_countjjjj");
/*TARGET 0014ca38*/
// 0x0014ace8: definition moved into src/harata/libdk/fade.cpp

u32 timer_get_count(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z15timer_get_countjjjj");
// 0x0014ace8: definition moved into src/harata/libdk/fade.cpp

u32 timer_get_count(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)(*(u32*)((u32)&dk_timer_count));
}
}  // namespace n0014ca38

// 0014ca48 (was src/anon/tiny_auto80_queue.cpp)
namespace n0014ca48 {
extern u8 dk_timer_frames asm("dk_timer_frames");
u32 get_global_359e0c(...) asm("get_global_359e0c");
/*TARGET 0014ca48*/
// get_global_359e0c

u32 timer_tick(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z10timer_tickjjjjjjjj");
// get_global_359e0c

u32 timer_tick(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r2 = ((u32(*)())get_global_359e0c)();
    if (r2 == 0u) {
        r15 = *(u32*)((u32)&dk_timer_frames);
        r15 = (u32)((s32)r15 + (1));
        *(u32*)((u32)&dk_timer_frames) = r15;
    }
    return r2;
}
}  // namespace n0014ca48

// 0014ca78 (was src/anon/misc_1.cpp)
namespace n0014ca78 {
/*TARGET 0014ca78*/
s64 s64_identity(s64 param0, s64 param1, s64 param2, s64 param3) asm("_Z12s64_identityxxxx");
s64 s64_identity(s64 param0, s64 param1, s64 param2, s64 param3) {
    s64 result = 0, arg0 = param0, arg1 = param1, arg2 = param2, arg3 = param3, returnAddr = 0;
    result = arg0 + 0;
    return result;
}
}  // namespace n0014ca78

// 0014ca80 (was src/anon/batch_w90.cpp)
namespace n0014ca80 {
// 0x00146128: definition moved into src/anon/unit_00145600.cpp

// 0014ca80: split a 60 Hz frame counter into hours/minutes/seconds/hundredths.
u32 s64_identity(u32) asm("s64_identity");
s32 __fixunssfsi(f32) asm("__fixunssfsi");
// Converts a frame count (60 per second) to hours, minutes, seconds and hundredths.
/*TARGET 0014ca80*/
void dk__Clock__vCountToHMSMS(u32 a0, u32* h, u32* m, u32* s, s32* cs) asm("dk__Clock__vCountToHMSMS");
void dk__Clock__vCountToHMSMS(u32 a0, u32* h, u32* m, u32* s, s32* cs)
{
    u32 t = s64_identity(a0);
    *h = t / 216000; t %= 216000;
    *m = t / 3600; t %= 3600;
    *s = t / 60; t %= 60;
    f32 k = 1.6666666f;
    f32 x = t;
    x *= k;
    *cs = __fixunssfsi(x);
}
}  // namespace n0014ca80

// 0014cb58 (was src/anon/tiny_auto80_queue.cpp)
namespace n0014cb58 {
u32 func_001058e8(...) asm("func_001058e8");
// Resets the play clock for a new game (clears the play time and the per-world time
// counters).
/*TARGET 0014cb58*/
void dk__Clock__newGame() asm("_Z18dk__Clock__newGamev");
void dk__Clock__newGame() {
    u32 v0 = func_001058e8();
    *(volatile u32*)((u32)v0 + (s32)(9284)) = 0u;
    u32 t7 = (u32)((s32)v0 + (9284));
    s32 t6 = 18;
    *(volatile u32*)((u32)v0 + (s32)(9288)) = 0u;
    do {
        *(u32*)((u32)t7 + (s32)(8)) = 0u;
        t6 = (s32)(t6 + (-1));
        t7 = (u32)((s32)t7 + (4));
    } while (t6 >= 0);
}
}  // namespace n0014cb58

// 0014cba0 (was src/anon/tiny_jal_wrappers.cpp)
namespace n0014cba0 {
u32 func_001058e8(u32, u32, u32, u32) asm("_Z13func_001058e8jjjj");
/*TARGET 0014cba0*/
// 0014a2c8: moved to src/anon/unit_00149fa8.cpp

u32 dk__Clock__getPlayTime(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22dk__Clock__getPlayTimejjjj");
// 0014a2c8: moved to src/anon/unit_00149fa8.cpp

u32 dk__Clock__getPlayTime(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = func_001058e8(r4, r5, r6, r7);
    r2 = *(u32*)((u32)r2 + (s32)(9284));
    return r2;
}
}  // namespace n0014cba0

// 0014cbc0 (was src/anon/tiny_jal_wrappers.cpp)
namespace n0014cbc0 {
u32 func_001058e8(u32, u32, u32, u32) asm("_Z13func_001058e8jjjj");
/*TARGET 0014cbc0*/
u32 clock_get_saved_play_time(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z25clock_get_saved_play_timejjjj");
u32 clock_get_saved_play_time(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = func_001058e8(r4, r5, r6, r7);
    r2 = *(u32*)((u32)r2 + (s32)(9288));
    return r2;
}
}  // namespace n0014cbc0

// 0014cbe0 (was src/harata/libdk/clock.cpp)
namespace dk { // method 0014cbe0
u32 func_001058e8(...) asm("func_001058e8");
u32 dk__Clock__vCountToHMSMS(...) asm("dk__Clock__vCountToHMSMS");
struct ClockSysV { u8 pad_0[0x2444]; u32 f_2444; };
// Converts the total play time into hours, minutes, seconds and frames.
/*TARGET 0014cbe0*/
u32 Clock::getPlayTimeToHMSMS(u32& a0, u32& a1, u32& a2, u32& a3) {
    u32 s0 = (u32)&a0;
    u32 s1 = (u32)&a1;
    u32 s2 = (u32)&a2;
    u32 s3 = (u32)&a3;
    ClockSysV* clockSysV = (ClockSysV*)func_001058e8();
    return dk__Clock__vCountToHMSMS(clockSysV->f_2444, s0, s1, s2, s3);
}
}  // dk

// 0014cc40 (was src/anon/batch_w1521.cpp)
namespace n0014cc40 {
void* getSaveRam_w1521(void) asm("_Z10getSaveRamv");
void dk__Clock__vCountToHMSMS(s32, s32, s32, s32, s32) asm("dk__Clock__vCountToHMSMS");
// Converts a saved record time into hours, minutes, seconds and frames.
/*TARGET 0014cc40*/
void clock_get_record_time_hmsms(s32 a0, s32 a1, s32 a2, s32 a3, s32 idx) asm("clock_get_record_time_hmsms");
void clock_get_record_time_hmsms(s32 a0, s32 a1, s32 a2, s32 a3, s32 idx) {
    u8* b = (u8*)getSaveRam_w1521();
    b += 0x2444;
    idx <<= 2;
    idx += (s32)b;
    dk__Clock__vCountToHMSMS(((s32*)idx)[2], a0, a1, a2, a3);
}
}  // namespace n0014cc40

// 0014ccb8 (was src/anon/batch_w1804_nsa.cpp)
namespace n0014ccb8 {
struct W1804CntS { u32 a; u32 b; u32 arr[19]; };
struct W1804CntP { u8 pad[0x2444]; W1804CntS s; };
W1804CntP* func_001058e8(void) asm("func_001058e8");
extern s32 D_0032b984 asm("D_0032b984");
extern u8 area_current asm("area_current");
/*TARGET 0014ccb8*/
// Saturating counters (limit 0xCDFE5C3) kept in locals.
void dk__Clock__iupdatePlayTime(void) asm("dk__Clock__iupdatePlayTime");
// Saturating counters (limit 0xCDFE5C3) kept in locals.
void dk__Clock__iupdatePlayTime(void)
{
    W1804CntP* q = func_001058e8();
    volatile u32 a = q->s.a;
    volatile u32 b = q->s.b;
    if (a <= 0xCDFE5C3) a++;
    q->s.a = a;
    q->s.b = b;
    if (D_0032b984) {
        volatile s32 i = area_current;
        if (i >= 0 && i < 19) {
            W1804CntS* s = &q->s;
            volatile u32 c = s->arr[i];
            if (c <= 0xCDFE5C3) c++;
            s->arr[i] = c;
        }
    }
}
}  // namespace n0014ccb8

// 0014cd98 (was src/anon/tiny_auto80_queue.cpp)
namespace n0014cd98 {
u32 dk__Vsync__setGameSpeed_2(f32) asm("_Z25dk__Vsync__setGameSpeed_2f");
// 0x0013f1e8: definition moved into src/anon/unit_0013ef70.cpp

extern "C" u32 TASK__kill(...) asm("TASK__kill");
extern u8 dk_vsync_game_speed_lerp asm("dk_vsync_game_speed_lerp");
u32 value_approach_step2(...) asm("value_approach_step2");
// Game speed task: moves the game speed towards its goal and ends when reached.
/*TARGET 0014cd98*/
u32 dk__Vsync__gameSpeedTask(u32 a0) asm("_Z24dk__Vsync__gameSpeedTaskj");
u32 dk__Vsync__gameSpeedTask(u32 a0) {
    if (value_approach_step2(&dk_vsync_game_speed_lerp) == 0u) {
        TASK__kill(a0);
    }
    return dk__Vsync__setGameSpeed_2(*(f32*)&dk_vsync_game_speed_lerp);
}
}  // namespace n0014cd98

// 0014cde0 (was src/anon/batch_w11.cpp)
namespace n0014cde0 {
// 00135900: moved to src/naka/libkn/obj_observer.cpp

extern u32 dk_vsync_game_speed_lerp asm("dk_vsync_game_speed_lerp");
extern u32 D_0032b91c asm("D_0032b91c");
void obj_set_lerp_params(void*, f32, f32, f32) asm("obj_set_lerp_params");
// obj_set_lerp_params
void func_00102788(u32, u32, u32, void (*)(void)) asm("func_00102788");
void dk__Vsync__gameSpeedTask(void) asm("dk__Vsync__gameSpeedTask");
void Vsync_setGameSpeed(f32, f32, f32) asm("_ZN2dk5Vsync12setGameSpeedEfff");
/*TARGET 0014cde0*/
void Vsync_setGameSpeed(f32 a, f32 b, f32 c) asm("_ZN2dk5Vsync12setGameSpeedEfff");
void Vsync_setGameSpeed(f32 a, f32 b, f32 c) {
    obj_set_lerp_params(&dk_vsync_game_speed_lerp, a, b, c);  // obj_set_lerp_params
    func_00102788(D_0032b91c, 0, 800000, dk__Vsync__gameSpeedTask);
}
}  // namespace n0014cde0

// 0014ce20 (was src/anon/tiny.cpp)
namespace n0014ce20 {
extern u32 D_00349e20 asm("D_00349e20");
/*TARGET 0014ce20*/
void func_0014ce20(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_0014ce20jjjj");
void func_0014ce20(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    u32 v = a0 & 0xffu;
    *(u8*)&D_00349e20 = (u8)v;
}
}  // namespace n0014ce20

// 0014ce30 (was src/anon/tiny_wrappers_imp.cpp)
namespace n0014ce30 {
extern u8 D_00349e1c asm("D_00349e1c");
u32 vsync_update_frame_time(u32, u32, u32, u32) asm("_Z23vsync_update_frame_timejjjj");
/*TARGET 0014ce30*/
// 0x00143328: definition moved into src/anon/unit_00142c90.cpp

u32 func_0014ce30(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_0014ce30jjjj");
// 0x00143328: definition moved into src/anon/unit_00142c90.cpp

u32 func_0014ce30(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r15 = 0u;
    *(u32*)((u32)&D_00349e1c) = r4;
    return vsync_update_frame_time(r4, r5, r6, r7);
}
}  // namespace n0014ce30

// 0014ce50 (was src/anon/tiny.cpp)
namespace n0014ce50 {
extern u32 dk_vsync_game_speed asm("dk_vsync_game_speed");
/*TARGET 0014ce50*/
// 0x0014acd8: definition moved into src/harata/libdk/fade.cpp

// 0014b248: moved to src/anon/unit_0014b150.cpp

void dk__Vsync__setGameSpeed_2(f32 a0, u32 a1, u32 a2, u32 a3) asm("_Z25dk__Vsync__setGameSpeed_2fjjj");
// 0x0014acd8: definition moved into src/harata/libdk/fade.cpp

// 0014b248: moved to src/anon/unit_0014b150.cpp

void dk__Vsync__setGameSpeed_2(f32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    *(f32*)&dk_vsync_game_speed = a0;
}
}  // namespace n0014ce50

// 0014ce60 (was src/anon/batch_wlit.cpp)
namespace n0014ce60 {
extern f32 dk_vsync_game_speed asm("dk_vsync_game_speed");
/*TARGET 0014ce60*/
void dk__Vsync__initGameSpeed(void) asm("dk__Vsync__initGameSpeed");
void dk__Vsync__initGameSpeed(void) { dk_vsync_game_speed = 1.0f; }
}  // namespace n0014ce60

// 0014ce78 (was src/anon/tiny.cpp)
namespace n0014ce78 {
extern u32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
/*TARGET 0014ce78*/
f32 dk__Vsync__getFuncFrameTime(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z27dk__Vsync__getFuncFrameTimejjjj");
f32 dk__Vsync__getFuncFrameTime(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return *(f32*)&dk_vsync_func_frame_time;
}
}  // namespace n0014ce78

// 0014ce88 (was src/anon/batch_w56.cpp)
namespace n0014ce88 {
void vsync_update_frame_time(void) asm("_Z23vsync_update_frame_timejjjj");
// 0x00143ae0: definition moved into src/anon/unit_00142c90.cpp

// 0014ce88: count frames then derive a scaled time step and its reciprocal
extern s32 D_00349e1c asm("D_00349e1c");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
extern f32 dk_vsync_game_speed asm("dk_vsync_game_speed");
extern f32 dk_vsync_frame_time asm("dk_vsync_frame_time");
extern f32 dk_vsync_inv_func_frame_time asm("dk_vsync_inv_func_frame_time");
// Works out the frame time from the vsync count and game speed (and its inverse).
/*TARGET 0014ce88*/
void vsync_update_frame_time(void) asm("_Z23vsync_update_frame_timejjjj");
void vsync_update_frame_time(void)
{
    dk_vsync_func_frame_time = 0.0f;
    for (s32 i = 0; i < D_00349e1c + 1; i++) dk_vsync_func_frame_time += 1.0f;
    f32 s = dk_vsync_func_frame_time;
    dk_vsync_frame_time = s;
    dk_vsync_func_frame_time = s * dk_vsync_game_speed;
    dk_vsync_inv_func_frame_time = 1.0f / dk_vsync_func_frame_time;
}
}  // namespace n0014ce88

// 0014cf18 (was src/anon/batch_w1762_g.cpp)
namespace n0014cf18 {
// C++ linkage: the build binds these to their absolute addresses.
void dk__Clock__iupdatePlayTime(void) asm("_Z26dk__Clock__iupdatePlayTimev");
void func_003058d0(s32) asm("_Z13func_003058d0i");
void timer_tick(void) asm("timer_tick");
void worker_isignal_main(void) asm("worker_isignal_main");
extern volatile s32 D_00349e04 asm("D_00349e04");
extern volatile s32 D_00349e08 asm("D_00349e08");
// Vsync interrupt handler: updates the play time and timers, counts frames and wakes the
// main thread.
/*TARGET 0014cf18*/
s32 dk__Vsync__vSyncCallback(void) asm("dk__Vsync__vSyncCallback");
s32 dk__Vsync__vSyncCallback(void) {
    dk__Clock__iupdatePlayTime();
    timer_tick();
    D_00349e04++;
    D_00349e08++;
    worker_isignal_main();
    func_003058d0(0);
    func_003058d0(2);
    asm volatile("sync.l\n\tei");  // gcc cannot emit sync.l / ei
    return 0;
}
}  // namespace n0014cf18

// 0014cf80 (was src/anon/misc_1.cpp)
namespace n0014cf80 {
/*TARGET 0014cf80*/
void func_0014cf80(void* self) asm("_Z13func_0014cf80Pv");
void func_0014cf80(void* self) {}
}  // namespace n0014cf80

// 0014cf88 (was src/anon/batch_w17.cpp)
namespace n0014cf88 {
void func_0014cf80(void) asm("func_0014cf80");
void qwbuf_sync_reset(void) asm("qwbuf_sync_reset");
void qwbuf_select_by_pause(void) asm("qwbuf_select_by_pause");
void dk__Vsync__update_frame_time(void) asm("dk__Vsync__update_frame_time");
u32 dbuf_get_instance(void) asm("dbuf_get_instance");
void dbuf_send_copy_packet(u32) asm("dbuf_send_copy_packet");
// Vsync task: syncs the packet buffers, updates the frame time and sends the display copy packet.
/*TARGET 0014cf88*/
void dk__Vsync__vsync_task(void) asm("dk__Vsync__vsync_task");
void dk__Vsync__vsync_task(void) {
    func_0014cf80();
    qwbuf_sync_reset();
    qwbuf_select_by_pause();
    dk__Vsync__update_frame_time();
    dbuf_send_copy_packet(dbuf_get_instance());
}
}  // namespace n0014cf88

// 0014cfc8 (was src/anon/batch_w12.cpp)
namespace n0014cfc8 {
// obj_dispatch_bitfield64
void func_0014ce20(s32) asm("func_0014ce20");
void func_0014ce30(s32) asm("func_0014ce30");
void dk__Vsync__initGameSpeed(void) asm("dk__Vsync__initGameSpeed");
extern volatile s32 D_00349e04 asm("D_00349e04");
extern volatile s32 D_00349e08 asm("D_00349e08");
/*TARGET 0014cfc8*/
// 0x00138698: definition moved into src/anon/unit_00138480.cpp

void vsync_init_defaults(void) asm("vsync_init_defaults");
// 0x00138698: definition moved into src/anon/unit_00138480.cpp

void vsync_init_defaults(void) {
    func_0014ce20(1);
    func_0014ce30(1);
    dk__Vsync__initGameSpeed();
    D_00349e04 = 0;
    D_00349e08 = 0;
}
}  // namespace n0014cfc8

// 0014d008 (was src/anon/batch_w34.cpp)
namespace n0014d008 {
void dk__Vsync__init(void) asm("_Z15dk__Vsync__initv");
void vsync_init_defaults(void) asm("vsync_init_defaults");
void dk__Timer__init(void) asm("dk__Timer__init");
void sceGsSyncVCallback(void*) asm("sceGsSyncVCallback");
void worker_system_init(void) asm("worker_system_init");
void dk__Vsync__vSyncCallback(void) asm("dk__Vsync__vSyncCallback");
void dk__Vsync__vsync_task(void) asm("dk__Vsync__vsync_task");
void func_00102788(u32, u32, u32, void*) asm("func_00102788");
extern u32 D_0032b91c asm("D_0032b91c");
// Vsync init: sets up the timer, the vsync callback, the worker threads and the vsync task.
/*TARGET 0014d008*/
void dk__Vsync__init(void) asm("_Z15dk__Vsync__initv");
void dk__Vsync__init(void) {
    vsync_init_defaults();
    dk__Timer__init();
    sceGsSyncVCallback((void*)dk__Vsync__vSyncCallback);
    worker_system_init();
    func_00102788(D_0032b91c, 0, 0xc3500, (void*)dk__Vsync__vsync_task);
}
}  // namespace n0014d008

// 0014d060 (was src/anon/batch_w111.cpp)
namespace n0014d060 {
extern u8 D_00349e20 asm("D_00349e20");
extern u32 D_00349e1c asm("D_00349e1c");
extern u32 D_00349e08 asm("D_00349e08");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
extern f32 dk_vsync_game_speed asm("dk_vsync_game_speed");
extern f32 dk_vsync_frame_time asm("dk_vsync_frame_time");
extern f32 dk_vsync_inv_func_frame_time asm("dk_vsync_inv_func_frame_time");
void worker_signal_all(void) asm("worker_signal_all");
void dk__Vsync__update_frame_time(void) asm("_Z28dk__Vsync__update_frame_timev");
/*TARGET 0014d060*/
// Per-frame timing step: catch up on missed ticks, then derive the clamped frame delta and its rate.
void dk__Vsync__update_frame_time(void) asm("_Z28dk__Vsync__update_frame_timev");
// Per-frame timing step: catch up on missed ticks, then derive the clamped frame delta and its rate.
void dk__Vsync__update_frame_time(void)
{
    worker_signal_all();
    if (!D_00349e20) {
        dk_vsync_func_frame_time = 2.0f;
        if (D_00349e08 < D_00349e1c + 1)
            for (u32 i = 0; i < D_00349e1c; i++) worker_signal_all();
    } else {
        dk_vsync_func_frame_time = D_00349e08;
        if (D_00349e08 < D_00349e1c + 1)
            for (u32 i = 0; i < D_00349e1c; i++) {
                worker_signal_all();
                dk_vsync_func_frame_time = D_00349e08;
            }
    }
    dk_vsync_frame_time = dk_vsync_func_frame_time;
    dk_vsync_func_frame_time = dk_vsync_func_frame_time * dk_vsync_game_speed;
    if (6.0f < dk_vsync_func_frame_time) dk_vsync_func_frame_time = 6.0f;
    if (6.0f < dk_vsync_frame_time) dk_vsync_frame_time = 6.0f;
    D_00349e08 = 0;
    dk_vsync_inv_func_frame_time = 1.0f / dk_vsync_func_frame_time;
}
}  // namespace n0014d060

// 0014d240 (was src/anon/batch_w1669.cpp)
namespace n0014d240 {
struct W1669Tri { u32 a, b; f32 c; };
extern W1669Tri dk_vsync_game_speed_lerp asm("dk_vsync_game_speed_lerp");
// 0x001cbf20: definition moved into src/anon/unit_001ca8e0.cpp
void unit_0014c7f0__static_init_and_destroy(u32 a0, u32 a1, u32, u32) asm("_Z38unit_0014c7f0__static_init_and_destroyjjjj");
/*TARGET 0014d240*/
void unit_0014c7f0__static_init_and_destroy(u32 a0, u32 a1, u32, u32) asm("_Z38unit_0014c7f0__static_init_and_destroyjjjj");
void unit_0014c7f0__static_init_and_destroy(u32 a0, u32 a1, u32, u32) {
    if (a1 == 0xffff && a0 == 1) { dk_vsync_game_speed_lerp.a = 0; dk_vsync_game_speed_lerp.b = 0; dk_vsync_game_speed_lerp.c = 1.0f; }
}
}  // namespace n0014d240

// 0014d278 (was src/anon/tiny_wrappers_more.cpp)
namespace n0014d278 {
u32 unit_0014c7f0__static_init_and_destroy(u32, u32, u32, u32) asm("_Z38unit_0014c7f0__static_init_and_destroyjjjj");
/*TARGET 0014d278*/
// 0x001445e8: definition moved into src/anon/unit_00144450.cpp

// 00149428: moved to src/harata/libdk/mapfile.cpp

// 00149bd0: moved to src/harata/libdk/mapfile.cpp

u32 unit_0014c7f0__static_init(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z26unit_0014c7f0__static_initjjjj");
// 0x001445e8: definition moved into src/anon/unit_00144450.cpp

// 00149428: moved to src/harata/libdk/mapfile.cpp

// 00149bd0: moved to src/harata/libdk/mapfile.cpp

u32 unit_0014c7f0__static_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    return unit_0014c7f0__static_init_and_destroy(0x00000001u, 0x0000ffffu, a2, a3);
}
}  // namespace n0014d278

