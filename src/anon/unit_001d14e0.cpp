/*
 * System overview: mission gauges and counters, and the Atlantica (LM) player.
 * What it does in the game: the data side of mission displays: mission gauges with warnings,
 * mission counters with limits, "2D" missions with signals and peak values, the combo counter
 * timer; plus the Atlantica swimming player (YS::LMPLAYER, swim, ACTION_LM).
 * Main classes: YS::MISSION_GAUGE (init, destroy, deactivate, is_open, is_past_warning),
 * YS::MISSION_COUNT (set, set_param, deactivate, limit_deactivate, reset_warning, is_open),
 * YS::MISSION2D (init, set_param, set_warning, send_signal, update_peak, disable),
 * YS::COMBOCOUNTER (reset, tick_timer), YS::LMPLAYER (ctor, swim), YS::ACTION_LM::control.
 * Connections: YS::INTERVAL_INFO, YS::FIELD_COMMAND::set_minigame, SOUND::createSe; the gauge
 * graphics are dk::MISSION_GAUGE.
 */
#include "../common/types.h"
#include "../tozawa/cmenu_top.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"
#include "../kn/fvector.hpp"
#include "tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../yasui/libys/sora.hpp"
#include "unit_001d14e0_structs.hpp"
#include "unit_001d14e0_structs.hpp"

#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")

// ---- 001d14e0 from src/anon/batch_w25.cpp
namespace n001d14e0 {
extern u8 ys_lmplayer_vtable asm("ys_lmplayer_vtable");
extern u8 ys_lmplayer_minigame_commands asm("ys_lmplayer_minigame_commands");
void YS__PLAYER__ctor_b(u8*, u32, u32, u32, u32) asm("YS__PLAYER__ctor_b");
void YS__FIELD_COMMAND__set_minigame(u32, void*, u32) asm("YS__FIELD_COMMAND__set_minigame");
// LM player base constructor (mermaid Sora in Atlantica, world code "lm"): builds a player of kind 8, sets flag 0x4000000
// and gives it a two-entry minigame command set.
void YS__LMPLAYER__LMPLAYER_base(u8* o, u32 a, u32 b, u32 c) asm("YS__LMPLAYER__LMPLAYER_base");
void YS__LMPLAYER__LMPLAYER_base(u8* o, u32 a, u32 b, u32 c) {
    YS__PLAYER__ctor_b(o, a, 8, b, c);
    *(void**)o = &ys_lmplayer_vtable;
    ((LmPlayer*)o)->flags_588 |= 0x4000000;
    YS__FIELD_COMMAND__set_minigame((u32)((LmPlayer*)o)->command, &ys_lmplayer_minigame_commands, 2);
}
}  // namespace n001d14e0

// ---- 001d1540 from src/anon/batch_w26.cpp
namespace n001d1540 {
inline void* operator new(unsigned int, void* p) { return p; }
void YS__PLAYER__ctor_b(void*, void*, s32, void*, void*) asm("YS__PLAYER__ctor_b");
void YS__FIELD_COMMAND__set_minigame(void*, void*, s32) asm("YS__FIELD_COMMAND__set_minigame");
extern u8 ys_lmplayer_vtable[] asm("ys_lmplayer_vtable");
extern u8 ys_lmplayer_minigame_commands[] asm("ys_lmplayer_minigame_commands");
// Atlantica player constructor: builds the player, sets its vtable and flags.
void YS__LMPLAYER__LMPLAYER(u8* o, void* a, void* b, void* c) asm("YS__LMPLAYER__LMPLAYER");
void YS__LMPLAYER__LMPLAYER(u8* o, void* a, void* b, void* c) {
    YS__PLAYER__ctor_b(o, a, 8, b, c);
    *(u8**)o = ys_lmplayer_vtable;
    ((LmPlayer*)o)->flags_588 |= 0x4000000;
    YS__FIELD_COMMAND__set_minigame(((LmPlayer*)o)->command, ys_lmplayer_minigame_commands, 2);
}
}  // namespace n001d1540

// ---- 001d15a0 gap (never-written function)
namespace g001d15a0 {
void func_001780d8(u8*) asm("func_001780d8");
void func_0016bd60(u8*, s32) asm("func_0016bd60");
void func_001d15a0(u8* p) asm("func_001d15a0");
void func_001d15a0(u8* p) { func_001780d8(p); func_0016bd60(p, 29); }
}  // namespace g001d15a0

// ---- 001d15d0 gap (never-written function)
namespace g001d15d0 {
struct Msg { u16 a; u16 id; s16 arg; };
typedef LmPlayerW5 S20;
void YS__PLAYER___OVR_exec_command_player(u8*, Msg*) asm("YS__PLAYER___OVR_exec_command_player");
s32 YS__LMPLAYER__swim(u8*, Msg*) asm("YS__LMPLAYER__swim");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");
// a message handler: the unhandled messages go to the base class (no tail call: the function
// returns a value but this path falls off the end)
s32 func_001d15d0(u8* p, Msg* m) asm("func_001d15d0");
s32 func_001d15d0(u8* p, Msg* m) {
    switch (m->id) {
    case 422: return YS__LMPLAYER__swim(p, m);
    default: YS__PLAYER___OVR_exec_command_player(p, m); break;
    case 421: {
        LmPlayer* l = (LmPlayer*)p;
        S20* s = (S20*)(l->field_b40 + 4);
        l->field_9f4 = *s;
        YS__MOTION__start_2(l->motion, 152, 8.0f, 0.0f);
        l->field_514 = 6;
        break; }
    }
}
}  // namespace g001d15d0

// (id, count) pairs read by 0x1d14e0 and 0x1d1540
extern "C++" const u16 R_0036e3a8[4] asm("ys_lmplayer_minigame_commands") __attribute__((aligned(8))) = { 0x1a6, 1, 0x1a5, 4 };

// ---- 001d1678 from src/anon/batch_w2.cpp
namespace n001d1678 {
// Mission display init: stores the signal parameter and clears the gauge values.
void YS__MISSION2D__init(s32* p, s32 signalParam) asm("YS__MISSION2D__init");
void YS__MISSION2D__init(s32* p, s32 signalParam) {
    Mission2D* m = (Mission2D*)p;
    m->field_10 = signalParam;
    m->flags_w = 1;
    m->field_4 = 0;
    m->max = 0;
    m->field_28 = 0;
}
}  // namespace n001d1678

// ---- 001d1698 from src/anon/tiny_auto80_queue.cpp
namespace n001d1698 {
// Sets the parameters of a 2D mission display: value, max and its flag bits.
void YS__MISSION2D__set_param(u8* missionArg, u32 a1, u32 maxAndFlag, u32 a3) asm("_Z24YS__MISSION2D__set_paramPhjjj");
void YS__MISSION2D__set_param(u8* missionArg, u32 a1, u32 maxAndFlag, u32 a3) {
    Mission2D* m = (Mission2D*)missionArg;
    m->field_14 = a1;
    m->field_1c = a3;

    if (maxAndFlag == 0) {
        return;
    }

    u32 max = maxAndFlag & 0xBFFFFFFF;
    u32 flag40 = maxAndFlag & 0x40000000;
    m->max = max;

    if (flag40 != 0) {
        u32 v = m->flags_w;
        v |= 2;
        m->flags_w = v;
        return;
    }

    u32 v = m->flags_w;
    v &= 0xFFFFFFFD;
    m->flags_w = v;
}
}  // namespace n001d1698

// ---- 001d16e8 from src/anon/tiny.cpp
namespace n001d16e8 {
// Sets the two position fields of a mission 2D part.
void func_001d16e8(u32 mission, u32 a1, u32 a2, u32 a3) asm("_Z13func_001d16e8jjjj");
void func_001d16e8(u32 mission, u32 a1, u32 a2, u32 a3) {
    Mission2D* m = (Mission2D*)mission;
    (void)a3;
    m->field_20 = a1;
    m->field_24 = a2;
}
}  // namespace n001d16e8

// ---- 001d16f8 from src/anon/tiny.cpp
namespace n001d16f8 {
// Marks a mission 2D part as active (flag 4).
void func_001d16f8(u32 mission, u32 a1, u32 a2, u32 a3) asm("_Z13func_001d16f8jjjj");
void func_001d16f8(u32 mission, u32 a1, u32 a2, u32 a3) {
    Mission2D* m = (Mission2D*)mission;
    u32 flags = m->flags_w;
    flags |= 0x0004u;
    m->flags_w = flags;
}
}  // namespace n001d16f8

// ---- 001d1708 from src/anon/tiny.cpp
namespace n001d1708 {
void YS__MISSION2D__clear_flag4(u32 mission, u32 a1, u32 a2, u32 a3) asm("_Z26YS__MISSION2D__clear_flag4jjjj");
void YS__MISSION2D__clear_flag4(u32 mission, u32 a1, u32 a2, u32 a3) {
    Mission2D* m = (Mission2D*)mission;
    (void)a1;
    (void)a2;
    (void)a3;
    u32 flags = m->flags_w;
    flags &= (u32)((s32)-5);
    m->flags_w = flags;
}
}  // namespace n001d1708

// ---- 001d1720 from src/anon/tiny_auto80_queue.cpp
namespace n001d1720 {
u32 YS__SIGNAL__Call(...) asm("YS__SIGNAL__Call");
// Sends signal `signalId` from a mission display to the script when it has a signal
// target and its signal flag (4) is on.
void YS__MISSION2D__send_signal(u8* missionArg, u32 signalIdArg) asm("_Z26YS__MISSION2D__send_signalPhj");
void YS__MISSION2D__send_signal(u8* missionArg, u32 signalIdArg) {
    Mission2D* m = (Mission2D*)missionArg;
    u32 signalId = signalIdArg;
    u32 signalParam = m->field_10;
    if (signalParam == 0xFFFFFFFF) {
        return;
    }

    u32 flags_w = m->flags_w;
    flags_w = flags_w & 4;
    if (flags_w == 0) {
        return;
    }

    YS__SIGNAL__Call(signalId, signalParam);
}
}  // namespace n001d1720

// ---- 001d1760 from src/anon/batch_w2362.cpp
namespace n001d1760 {
struct Gauge { u8 pad[0x14]; s32 max; u32 p18; s32 cur; };
// Returns 1 when a mission gauge value has passed warning level `n` (direction depends
// on the gauge kind).
s32 YS__MISSION_GAUGE__is_past_warning(Gauge* g, s32 n) asm("YS__MISSION_GAUGE__is_past_warning");
s32 YS__MISSION_GAUGE__is_past_warning(Gauge* g, s32 n) {
    s32 cur = g->cur;
    s32 r = 0;
    if (cur > 0) {
        if (cur < g->max) { if (cur < n) goto end; }
        else { if (n < cur) goto end; }
        r = 1;
    }
end:
    return r;
}
}  // namespace n001d1760

// ---- 001d17b0 from src/anon/auto80_199_queue.cpp
namespace n001d17b0 {
// Updates a mission gauge's warning flag when it is past the warning level.
void func_001d17b0(u32 missionArg, s32) asm("func_001d17b0");
void func_001d17b0(u32 missionArg) {
    u32 mission = missionArg;
    Mission2D* m = (Mission2D*)mission;

    if (m->field_1c <= 0) {
        return;
    }

    if (YS__MISSION_GAUGE__is_past_warning() != 0) {
        if ((m->flags_w & 8u) != 0) {
            return;
        }
        u32* vt = *(u32**)mission;
        ((Cb)vt[3])(mission);
        return;
    }

    if ((m->flags_w & 8u) == 0) {
        return;
    }

    u32* vt = *(u32**)mission;
    ((Cb)vt[4])(mission);
}
}  // namespace n001d17b0

// ---- 001d1820 from src/anon/batch_w1671.cpp
namespace n001d1820 {
void SOUND__createSe(void*) asm("SOUND__createSe");
// Turns on a mission display's warning state, playing the warning sound the first time
// when shown.
void YS__MISSION2D__set_warning(u8* a0) asm("YS__MISSION2D__set_warning");
void YS__MISSION2D__set_warning(u8* a0) {
    Mission2D* m = (Mission2D*)a0;
    u32 f = m->flags_w;
    if (!(f & 4)) goto set;
    if (f & 8) goto set;
    {
        void* q = m->field_28;
        if (q) { SOUND__createSe(q); f = m->flags_w; }
    }
set:
    m->flags_w = f | 8;
}
}  // namespace n001d1820

// ---- 001d1878 from src/anon/tiny_auto80_queue.cpp
namespace n001d1878 {
// Hides a mission display: if it is shown, calls its hide method through the vtable,
// then marks it disabled.
void YS__MISSION2D__disable(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z22YS__MISSION2D__disablejjjjjjjj");
void YS__MISSION2D__disable(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15, r16;
    r14 = ((u32*)(u32)r4)[3];
    r15 = (u32)(r14 & 0x0004u);
    r16 = r4;
    if (r15 != 0u) {
        r15 = ((u32*)(u32)r4)[0];
        r14 = ((u32*)(u32)r15)[2];
        ((void(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r14)(r4, r5, r6, r7, r8, r9, r10, r11);
        r14 = ((u32*)(u32)r16)[3];
    }
    r15 = (u32)(r14 | 0x0010u);
    ((u32*)(u32)r16)[3] = r15;
}
}  // namespace n001d1878

// ---- 001d18c0 from src/anon/batch_w34.cpp
namespace n001d18c0 {
void func_001d16f8(void*) asm("func_001d16f8");
void dk__INFORMATION__openTimer(u32, u32, u32, u32, u32) asm("dk__INFORMATION__openTimer");
void YS__MISSION_TIMER__start(void*, u32) asm("YS__MISSION_TIMER__start");
// Mission timer start: opens the timer on screen with its settings and starts it.
void YS__MISSION_TIMER__activate_start(u8* p) asm("YS__MISSION_TIMER__activate_start");
void YS__MISSION_TIMER__activate_start(u8* p) {
    Mission2D* m = (Mission2D*)p;
    func_001d16f8(p);
    u32 t = m->field_4;
    if (t) dk__INFORMATION__openTimer(t, m->field_8, m->field_20, m->field_24, m->field_1c);
    YS__MISSION_TIMER__start(p, m->field_14);
}
}  // namespace n001d18c0

// ---- 001d1910 gap (never-written function)
namespace g001d1910 {
void dk__INFORMATION__closeTimer() asm("dk__INFORMATION__closeTimer");
void func_0014c9d8(s32) asm("func_0014c9d8");
void YS__MISSION2D__clear_flag4(u8*) asm("YS__MISSION2D__clear_flag4");
// Ends a mission timer display: closes the timer and clears its flag.
void func_001d1910(u8* p) asm("func_001d1910");
void func_001d1910(u8* p) {
    if (((Mission2D*)p)->field_4) dk__INFORMATION__closeTimer();
    func_0014c9d8(2);
    YS__MISSION2D__clear_flag4(p);
}
}  // namespace g001d1910

// ---- 001d1950 from src/anon/tiny_auto80_queue.cpp
namespace n001d1950 {
extern "C" void dk_Timer_start_exact_0014c9b8(void) asm("_ZN2dk5Timer5startEv");
void func_0014c940(...) asm("func_0014c940");
void func_0014c9f0(...) asm("func_0014c9f0");
void dk__Timer__setCountUp(u32 a0) asm("_Z21dk__Timer__setCountUpj");
// Starts a mission timer: counts down from `time` when it is positive, otherwise counts
// up to the mission's maximum, and shows the timer.
void YS__MISSION_TIMER__start(u8* a0, s32 time) asm("_Z24YS__MISSION_TIMER__startPhi");
void YS__MISSION_TIMER__start(u8* mission2DArg, s32 time) {
    u8* mission2D = mission2DArg;
    if (time <= 0) {
        goto L1984;
    }

    func_0014c940((u32)time);
    goto L196c;

L1984:
    dk__Timer__setCountUp(((Mission2D*)mission2D)->max);

L196c:
    dk_Timer_start_exact_0014c9b8();
    func_0014c9f0(2);
}
}  // namespace n001d1950

// ---- 001d1998 from src/anon/tiny.cpp
namespace n001d1998 {
void timer_get_count(void*) asm("timer_get_count");
void YS__MISSION_TIMER__get(BD_VALUE* bd) asm("_Z22YS__MISSION_TIMER__getP8BD_VALUE");
void YS__MISSION_TIMER__get(BD_VALUE* bd) { timer_get_count(bd); }
}  // namespace n001d1998

// ---- 001d19b0 gap (never-written function)
namespace g001d19b0 {
void dk__INFORMATION__alertTimer() asm("dk__INFORMATION__alertTimer");
void YS__MISSION2D__set_warning(u8*) asm("YS__MISSION2D__set_warning");
void func_001d19b0(u8* p) asm("func_001d19b0");
void func_001d19b0(u8* p) {
    if (((Mission2D*)p)->field_4) dk__INFORMATION__alertTimer();
    YS__MISSION2D__set_warning(p);
}
}  // namespace g001d19b0

// ---- 001d19e8 from src/anon/tiny_auto80_solver.cpp
namespace n001d19e8 {
void YS__MISSION2D__init(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z19YS__MISSION2D__initjjjjjjjj");
// Mission 2D display setup: runs the base mission 2D init, then zeroes the words at +0x30 and
// +0x34 of the object; returns the init result.
u32 func_001d19e8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_001d19e8jjjjjjjj");
u32 func_001d19e8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__MISSION2D__init)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(u32*)((u32)r16 + (s32)(48)) = 0u;
    *(u32*)((u32)r16 + (s32)(52)) = 0u;
    return r2;
}
}  // namespace n001d19e8

// ---- 001d1a18 from src/anon/tiny_jal_wrappers_flex.cpp
namespace n001d1a18 {
u32 YS__MISSION2D__set_param(u32, u32, u32, u32) asm("_Z24YS__MISSION2D__set_paramjjjj");
// Sets the parameters of a mission counter display.
u32 YS__MISSION_COUNT__set_param(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z28YS__MISSION_COUNT__set_paramjjjj");
u32 YS__MISSION_COUNT__set_param(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r16 = 0u, r17 = 0u;
    r16 = r5;
    r17 = r4;
    r2 = YS__MISSION2D__set_param(r4, r5, r6, r7);
    *(u32*)((u32)r17 + (s32)(44)) = r16;
    return r2;
}
}  // namespace n001d1a18

// ---- 001d1a50 from src/anon/auto80_199_queue.cpp
namespace n001d1a50 {
// Opens the mission counter on the HUD: works out the number of digits from the maximum
// and opens the counter window.
void func_001d1a50(u32 missionArg) asm("_Z13func_001d1a50j");
void func_001d1a50(u32 missionArg) {
    u32 mission = missionArg;
    Mission2D* m = (Mission2D*)mission;

    func_001d16f8(mission);

    if (m->field_4 == 0) {
        return;
    }

    if (m->figure == 0) {
        m->figure = YS__MATH__GetFigure(m->max);
    }

    u32 f = m->flags_w;
    u32 flag2Set = f & 2u;
    flag2Set = (0u < flag2Set);

    u32 v = dk__INFORMATION__openCounter(
        m->field_4,
        m->field_8,
        m->field_20,
        flag2Set,
        m->figure,
        (u32)&m->count,
        (u32)&m->max,
        m->field_24);

    m->dk_counter = v;

    if ((m->flags_w & 8u) != 0) {
        func_00150610(v);
    }
}
}  // namespace n001d1a50

// ---- 001d1ae8 from src/anon/tiny_auto80_queue.cpp
namespace n001d1ae8 {
u32 dk__INFORMATION__closeCounter(...) asm("dk__INFORMATION__closeCounter");
u32 YS__MISSION2D__clear_flag4(...) asm("YS__MISSION2D__clear_flag4");
// Mission counter stop: closes the counter display, then clears the mission 2D display.
u32 YS__MISSION_COUNT__deactivate(u32 a0) asm("_Z29YS__MISSION_COUNT__deactivatej");
u32 YS__MISSION_COUNT__deactivate(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r16 = r4;
    r15 = *(u32*)((u32)r4 + (s32)(48));
    r4 = r15;
    if (r15 != 0u) {
        r2 = ((u32(*)(u32))dk__INFORMATION__closeCounter)(r4);
        *(u32*)((u32)r16 + (s32)(48)) = 0u;
    }
    r4 = r16;
    return ((u32(*)(u32))YS__MISSION2D__clear_flag4)(r4);
}
}  // namespace n001d1ae8

// ---- 001d1b28 from src/anon/tiny_auto80_queue.cpp
namespace n001d1b28 {
u32 dk__INFORMATION__closeCounter(...) asm("dk__INFORMATION__closeCounter");
u32 YS__MISSION2D__clear_flag4(...) asm("YS__MISSION2D__clear_flag4");
// Mission counter (limit variant) stop: closes the counter display, then clears the
// mission 2D display.
u32 YS__MISSION_COUNT__limit_deactivate(u32 a0) asm("_Z35YS__MISSION_COUNT__limit_deactivatej");
u32 YS__MISSION_COUNT__limit_deactivate(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r16 = r4;
    r15 = *(u32*)((u32)r4 + (s32)(48));
    r4 = r15;
    if (r15 != 0u) {
        r2 = ((u32(*)(u32))dk__INFORMATION__closeCounter)(r4);
    }
    r4 = r16;
    return ((u32(*)(u32))YS__MISSION2D__clear_flag4)(r4);
}
}  // namespace n001d1b28

// ---- 001d1b60 from src/anon/auto80_199_queue.cpp
namespace n001d1b60 {
void func_001d17b0(u32 a0, s32) asm("func_001d17b0");
// Sets a mission counter to `newCount`, clamped to 0..max. Sends signal 123 when it
// first reaches the max and signal 14 when it first drops to 0, then updates the
// display.
void YS__MISSION_COUNT__set(u32 mission, s32 newCount) asm("_Z22YS__MISSION_COUNT__setji");
void YS__MISSION_COUNT__set(u32 mission, s32 newCount) {
    Mission2D* m = (Mission2D*)mission;
    s32 clamped = newCount;
    s32 v = m->max;

    if (newCount >= v) {
        if (m->count < v) {
            YS__MISSION2D__send_signal(mission, 123);
            v = m->max;
        }
        clamped = v;
    } else {
        if (newCount <= 0) {
            if (m->count > 0) {
                YS__MISSION2D__send_signal(mission, 14);
            }
            clamped = 0;
        }
    }

    func_001d17b0(mission, clamped);
    m->count = (u32)clamped;
}
}  // namespace n001d1b60

// ---- 001d1bf0 gap (never-written function)
namespace g001d1bf0 {
void dk__COUNTER__alert(u8*) asm("dk__COUNTER__alert");
void YS__MISSION2D__set_warning(u8*) asm("YS__MISSION2D__set_warning");
// Mission counter warning: makes the counter flash and marks the warning.
void func_001d1bf0(u8* p) asm("func_001d1bf0");
void func_001d1bf0(u8* p) {
    u8* t = ((u8*)((Mission2D*)p)->dk_counter);
    if (t) dk__COUNTER__alert(t);
    YS__MISSION2D__set_warning(p);
}
}  // namespace g001d1bf0

// ---- 001d1c28 from src/anon/tiny_auto80_queue.cpp
namespace n001d1c28 {
void dk__COUNTER__releaseAlert(...) asm("dk__COUNTER__releaseAlert");
// Mission counter: turns off its alert animation and clears the warning flag.
void YS__MISSION_COUNT__reset_warning(u8* a0) asm("_Z32YS__MISSION_COUNT__reset_warningPh");
void YS__MISSION_COUNT__reset_warning(u8* mission2D) {
    Mission2D* missionSaved = (Mission2D*)mission2D;
    u8* dk_counter = ((u8*)((Mission2D*)mission2D)->dk_counter);
    if (dk_counter != 0) {
        dk__COUNTER__releaseAlert(dk_counter);
    }
    u32 flags = missionSaved->flags_w;
    u32 mask = 0xFFFFFFF7;
    flags = flags & mask;
    missionSaved->flags_w = flags;
}
}  // namespace n001d1c28

// ---- 001d1c70 from src/anon/tiny_auto80_queue.cpp
namespace n001d1c70 {
u32 func_0014fa08(...) asm("func_0014fa08");
// Mission display: frees its gauge part if it has one.
void func_001d1c70(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_001d1c70jjjjjjjj");
void func_001d1c70(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15, r16;
    r16 = r4;
    r15 = *(u32*)((u32)r4 + (s32)(48));
    r4 = r15;
    if (r15 != 0u) {
        ((void(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0014fa08)(r4, r5, r6, r7, r8, r9, r10, r11);
        *(u32*)((u32)r16 + (s32)(48)) = 0u;
    }
}
}  // namespace n001d1c70

// ---- 001d1ca8 from src/anon/tiny_auto80_queue.cpp
namespace n001d1ca8 {
u32 dk__INFORMATION__isOpenCounter(...) asm("dk__INFORMATION__isOpenCounter");
// Returns 1 when the mission counter display is open.
u32 YS__MISSION_COUNT__is_open(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z26YS__MISSION_COUNT__is_openjjjjjjjj");
u32 YS__MISSION_COUNT__is_open(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r2 = 0u;
    r15 = *(u32*)((u32)r4 + (s32)(48));
    r4 = r15;
    if (r15 != 0u) {
        r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__INFORMATION__isOpenCounter)(r4, r5, r6, r7, r8, r9, r10, r11);
        r2 = ((u32)0u < (u32)r2);
    }
    return r2;
}
}  // namespace n001d1ca8

// ---- 001d1cd8 from src/anon/tiny_jal_wrappers_flex.cpp
namespace n001d1cd8 {
u32 YS__MISSION2D__init(u32, u32, u32, u32) asm("_Z19YS__MISSION2D__initjjjj");
// Mission gauge init: runs the base mission 2D init and clears the gauge value.
u32 YS__MISSION_GAUGE__init(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23YS__MISSION_GAUGE__initjjjj");
u32 YS__MISSION_GAUGE__init(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r16 = 0u;
    r16 = r4;
    r2 = YS__MISSION2D__init(r4, r5, r6, r7);
    *(u32*)((u32)r16 + (s32)(48)) = 0u;
    return r2;
}
}  // namespace n001d1cd8

// ---- 001d1d00 from src/anon/auto80_199_queue.cpp
namespace n001d1d00 {
// Opens the gauge display of a mission: sets it up, copies the start value as a float
// and (when it has a display) reopens the mission gauge bound to that value with the
// max.
void func_001d1d00(u32 missionArg) asm("_Z13func_001d1d00j");
void func_001d1d00(u32 missionArg) {
    u32 missionAddr = missionArg;
    Mission2D* m = (Mission2D*)missionAddr;

    func_001d16f8(missionAddr);

    f32 v = (f32)m->field_14;
    m->value = v;

    if (m->field_4 != 0) {
        YS__MISSION_GAUGE__destroy(missionAddr);

        f32 f = (f32)m->max;
        m->dk_counter = dk__INFORMATION__openMissionGauge(
            m->field_4,
            m->field_8,
            m->field_20,
            (u32)&m->value,
            m->field_24,
            f);
    }
}
}  // namespace n001d1d00

// ---- 001d1d68 from src/anon/tiny_auto80_queue.cpp
namespace n001d1d68 {
u32 dk__INFORMATION__closeMissionGauge(...) asm("dk__INFORMATION__closeMissionGauge");
u32 YS__MISSION2D__clear_flag4(...) asm("YS__MISSION2D__clear_flag4");
// Mission gauge stop: closes the gauge display, then clears the mission 2D display.
u32 YS__MISSION_GAUGE__deactivate(u32 a0) asm("_Z29YS__MISSION_GAUGE__deactivatej");
u32 YS__MISSION_GAUGE__deactivate(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r16 = r4;
    r15 = *(u32*)((u32)r4 + (s32)(48));
    r4 = r15;
    if (r15 != 0u) {
        r2 = ((u32(*)(u32))dk__INFORMATION__closeMissionGauge)(r4);
    }
    r4 = r16;
    return ((u32(*)(u32))YS__MISSION2D__clear_flag4)(r4);
}
}  // namespace n001d1d68

// ---- 001d1da0 from src/anon/batch_wcx.cpp
namespace n001d1da0 {
void YS__MISSION2D__send_signal(u8*, s32) asm("YS__MISSION2D__send_signal");
void func_001d17b0(u8*, s32) asm("func_001d17b0");
// Sets a mission gauge value clamped to 0..max, sending a signal when it hits empty or
// full.
void YS__MISSION_GAUGE__set(u8* p, f32 x) asm("YS__MISSION_GAUGE__set");
void YS__MISSION_GAUGE__set(u8* p, f32 x)
{
    Mission2D* m = (Mission2D*)p;
    if (x <= 0.0f) {
        if (0.0f < m->value) YS__MISSION2D__send_signal(p, 136);
        x = 0.0f;
    } else if ((f32)m->max <= x) {
        if (m->value < (f32)m->max) YS__MISSION2D__send_signal(p, 137);
        x = (f32)m->max;
    }
    func_001d17b0(p, (s32)x);
    m->value = x;
}
}  // namespace n001d1da0

// ---- 001d1e50 gap (never-written function)
namespace g001d1e50 {
void dk__MISSION_GAUGE__alert(u8*) asm("dk__MISSION_GAUGE__alert");
void YS__MISSION2D__set_warning(u8*) asm("YS__MISSION2D__set_warning");
// Mission gauge warning: makes the gauge flash and marks the warning.
void func_001d1e50(u8* p) asm("func_001d1e50");
void func_001d1e50(u8* p) {
    u8* t = ((u8*)((Mission2D*)p)->dk_counter);
    if (t) dk__MISSION_GAUGE__alert(t);
    YS__MISSION2D__set_warning(p);
}
}  // namespace g001d1e50

// ---- 001d1e88 from src/anon/tiny_auto80_queue.cpp
namespace n001d1e88 {
void dk__MISSION_GAUGE__releaseAlert(...) asm("dk__MISSION_GAUGE__releaseAlert");
// Mission gauge: turns off its alert animation and clears the warning flag.
void YS__MISSION_GAUGE__reset_warning(u8* a0) asm("_Z32YS__MISSION_GAUGE__reset_warningPh");
void YS__MISSION_GAUGE__reset_warning(u8* mission2D) {
    Mission2D* missionSaved = (Mission2D*)mission2D;
    u8* dk_counter = ((u8*)((Mission2D*)mission2D)->dk_counter);
    if (dk_counter != 0) {
        dk__MISSION_GAUGE__releaseAlert(dk_counter);
    }
    u32 flags = missionSaved->flags_w;
    u32 mask = 0xFFFFFFF7;
    flags = flags & mask;
    missionSaved->flags_w = flags;
}
}  // namespace n001d1e88

// ---- 001d1ed0 from src/anon/tiny_auto80_queue.cpp
namespace n001d1ed0 {
u32 func_0014fb60(...) asm("func_0014fb60");
// Mission gauge destroy: closes the gauge display if it is open.
void YS__MISSION_GAUGE__destroy(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z26YS__MISSION_GAUGE__destroyjjjjjjjj");
void YS__MISSION_GAUGE__destroy(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15, r16;
    r16 = r4;
    r15 = *(u32*)((u32)r4 + (s32)(48));
    r4 = r15;
    if (r15 != 0u) {
        ((void(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0014fb60)(r4, r5, r6, r7, r8, r9, r10, r11);
        *(u32*)((u32)r16 + (s32)(48)) = 0u;
    }
}
}  // namespace n001d1ed0

// ---- 001d1f08 from src/anon/tiny_auto80_queue.cpp
namespace n001d1f08 {
u32 dk__INFORMATION__isOpenMissionGauge(...) asm("dk__INFORMATION__isOpenMissionGauge");
// Returns 1 when the mission gauge display is open.
u32 YS__MISSION_GAUGE__is_open(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z26YS__MISSION_GAUGE__is_openjjjjjjjj");
u32 YS__MISSION_GAUGE__is_open(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r2 = 0u;
    r15 = *(u32*)((u32)r4 + (s32)(48));
    r4 = r15;
    if (r15 != 0u) {
        r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__INFORMATION__isOpenMissionGauge)(r4, r5, r6, r7, r8, r9, r10, r11);
        r2 = ((u32)0u < (u32)r2);
    }
    return r2;
}
}  // namespace n001d1f08

// ---- 001d1f38 from src/anon/batch_w37.cpp
namespace n001d1f38 {
void YS__MISSION2D__init(void*, s32) asm("YS__MISSION2D__init");
void func_001d19e8(void*, s32) asm("func_001d19e8");
void func_001d16e8(void*, u32, u32) asm("func_001d16e8");
extern u8 ys_mission2d_vtable[] asm("ys_mission2d_vtable");
extern u8 ys_combocounter_vtable[] asm("ys_combocounter_vtable");
// Combo counter display constructor: mission display base setup, combo counter vtable
// and cleared values.
void YS__COMBOCOUNTER__COMBOCOUNTER(u32* p) asm("YS__COMBOCOUNTER__COMBOCOUNTER");
void YS__COMBOCOUNTER__COMBOCOUNTER(u32* p) {
    p[1] = 0;
    p[0] = (u32)ys_mission2d_vtable;
    p[2] = 0;
    p[3] = 0;
    YS__MISSION2D__init(p, -1);
    p[12] = 0;
    p[0] = (u32)ys_combocounter_vtable;
    func_001d19e8(p, -1);
    p[11] = 0;
    p[14] = 0;
    func_001d16e8(p, 0, 12);
}
}  // namespace n001d1f38

// ---- 001d1fa8 from src/anon/batch_w39.cpp
namespace n001d1fa8 {
extern void* ys_mission2d_vtable[] asm("ys_mission2d_vtable");
extern void* ys_combocounter_vtable[] asm("ys_combocounter_vtable");
void func_00320400(u8*) asm("func_00320400");
void YS__MISSION2D__init(u8*, int) asm("YS__MISSION2D__init");
void func_001d19e8(u8*, int) asm("func_001d19e8");
void func_001d16e8(u8*, int, int) asm("func_001d16e8");
// Combo counter constructor: runs the mission 2D base setup, switches to the combo
// counter vtable, clears the count and resets the display.
void obj_ctor_3525c8(u8* p) asm("obj_ctor_3525c8");
void obj_ctor_3525c8(u8* p) {
    Mission2D* m = (Mission2D*)p;
    m->field_4 = 0;
    *(u32*)p = (u32)ys_mission2d_vtable;
    m->field_8 = 0;
    func_00320400(p + 12);
    YS__MISSION2D__init(p, -1);
    m->dk_counter = 0;
    *(u32*)p = (u32)ys_combocounter_vtable;
    func_001d19e8(p, -1);
    m->count = 0;
    m->field_38 = 0;
    func_001d16e8(p, 0, 12);
}
}  // namespace n001d1fa8

// ---- 001d2020 from src/anon/tiny_auto80_fptr4.cpp
namespace n001d2020 {
u32 func_001d2210(u32, u32, u32, u32) asm("_Z13func_001d2210jjjj");
extern u8 ys_combocounter_vtable asm("ys_combocounter_vtable");
// Combo counter destructor body: puts back its vtable and calls func_001d2210 (probably the base
// destructor).
u32 YS__COMBOCOUNTER__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z27YS__COMBOCOUNTER__dtor_basejjjj");
u32 YS__COMBOCOUNTER__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&ys_combocounter_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r15;
    u32 (*fp_call4_001d2210)(u32, u32, u32, u32) = func_001d2210;
    r2 = fp_call4_001d2210(r4, r5, r6, r7);
    return r2;
}
}  // namespace n001d2020

// ---- 001d2048 from src/anon/tiny_auto80_fptr4.cpp
namespace n001d2048 {
u32 func_001d2210(u32, u32, u32, u32) asm("_Z13func_001d2210jjjj");
extern u8 ys_combocounter_vtable asm("ys_combocounter_vtable");
// Combo counter destructor body: puts back its vtable and calls func_001d2210 (probably the base
// destructor).
u32 YS__COMBOCOUNTER__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22YS__COMBOCOUNTER__dtorjjjj");
u32 YS__COMBOCOUNTER__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&ys_combocounter_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r15;
    u32 (*fp_call4_001d2210)(u32, u32, u32, u32) = func_001d2210;
    r2 = fp_call4_001d2210(r4, r5, r6, r7);
    return r2;
}
}  // namespace n001d2048

// ---- 001d2070 from src/anon/batch_w13.cpp
namespace n001d2070 {
void func_00106420(void*) asm("func_00106420");
void func_001d2210(void*) asm("func_001d2210");
extern u8 ys_combocounter_vtable asm("ys_combocounter_vtable");
// Combo counter destructor: removes its display and frees itself.
void YS__COMBOCOUNTER__dtor_delete(void** p) asm("YS__COMBOCOUNTER__dtor_delete");
void YS__COMBOCOUNTER__dtor_delete(void** p) {
    *p = &ys_combocounter_vtable;
    func_001d2210(p);
    func_00106420(p);
}
}  // namespace n001d2070

// ---- 001d20a8 from src/anon/auto80_199_queue.cpp
namespace n001d20a8 {
// Opens the on-screen counter of a mission: sets it up, works out the digit count from
// the max if not set and opens the counter display bound to the count. Stores the
// counter handle.
void func_001d20a8(u32 missionArg) asm("_Z13func_001d20a8j");
void func_001d20a8(u32 missionArg) {
    u32 missionAddr = missionArg;
    Mission2D* m = (Mission2D*)missionAddr;

    func_001d16f8(missionAddr);

    if (m->figure == 0) {
        m->figure = YS__MATH__GetFigure(m->max);
    }

    u32 v = dk__INFORMATION__openCounter(
        m->field_4,
        m->field_8,
        m->field_20,
        1,
        m->figure,
        (u32)&m->count,
        (u32)&m->field_38,
        m->field_24);

    m->dk_counter = v;
}
}  // namespace n001d20a8

// ---- 001d2110 from src/anon/perm_001d2110.cpp
namespace n001d2110 {
typedef unsigned char u8;
typedef signed int s32;
inline u8 *inline_fn(void *ptr)
{
  return (u8 *) ptr;
}
// Sets the index of a counter `p` to `n`, clamped to its max.
void obj_set_clamped_index(void *p, s32 n) asm("obj_set_clamped_index");
void obj_set_clamped_index(void *p, s32 n)
{
  Mission2D* m = (Mission2D*)p;
  s32 new_var;
  s32 max = m->max;
  s32 lt = n < max;
  if (n <= 0)
  {
    n = 0;
  }
  if (!lt)
  {
    if (n)
    {
      n = max;
    }
    else
    {
      new_var = max;
      n = new_var;
    }
  }
  m->count = n;
}
}  // namespace n001d2110

// ---- 001d2130 from src/anon/batch_w35.cpp
namespace n001d2130 {
void obj_set_clamped_index(void*, s32) asm("obj_set_clamped_index");
void YS__MISSION2D__update_peak(void*, s32) asm("YS__MISSION2D__update_peak");
// Mission counter: adds n to its count, updates the peak and restarts its timer.
void mission2d_add_count(u8* p, s32 n, f32 f) asm("mission2d_add_count");
void mission2d_add_count(u8* p, s32 n, f32 f) {
    Mission2D* m = (Mission2D*)p;
    obj_set_clamped_index(p, m->count + n);
    YS__MISSION2D__update_peak(p, m->count);
    m->timer = f;
}
}  // namespace n001d2130

// ---- 001d2180 from src/anon/tiny_jal_wrappers_flex.cpp
namespace n001d2180 {
u32 obj_set_clamped_index(u32, u32, u32, u32) asm("_Z21obj_set_clamped_indexjjjj");
// Resets the combo counter to 0 and clears its flag.
u32 YS__COMBOCOUNTER__reset(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23YS__COMBOCOUNTER__resetjjjj");
u32 YS__COMBOCOUNTER__reset(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r14 = 0u, r15 = 0u, r16 = 0u;
    r5 = 0u;
    r16 = r4;
    r2 = obj_set_clamped_index(r4, r5, r6, r7);
    r15 = *(u32*)((u32)r16 + (s32)(12));
    r14 = (u32)((s32)0u + (-9));
    *(u32*)((u32)r16 + (s32)(60)) = 0u;
    r15 = (u32)(r15 & r14);
    *(u32*)((u32)r16 + (s32)(12)) = r15;
    return r2;
}
}  // namespace n001d2180

// ---- 001d21c0 from src/anon/batch_w27.cpp
namespace n001d21c0 {
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
void YS__COMBOCOUNTER__reset(void*) asm("YS__COMBOCOUNTER__reset");
// Combo counter: counts its timer down and resets the combo when it runs out; returns 0
// then.
s32 YS__COMBOCOUNTER__tick_timer(u8* p) asm("YS__COMBOCOUNTER__tick_timer");
s32 YS__COMBOCOUNTER__tick_timer(u8* p) {
    Mission2D* m = (Mission2D*)p;
    if (m->timer > 0.0f) {
        f32 n = m->timer - dk_vsync_func_frame_time;
        m->timer = n;
        if (n <= 0.0f) { YS__COMBOCOUNTER__reset(p); return 0; }
    }
    return 1;
}
}  // namespace n001d21c0

// ---- 001d2210 from src/anon/batch_w14.cpp
namespace n001d2210 {
// Calls the mission display's update method if its active flag is set.
void u_call4_001d2210(u32, u32, u32, u32) asm("_Z16u_call4_001d2210jjjj");
void u_call4_001d2210(u32 mission, u32, u32, u32) {
    u8* p = (u8*)mission;
    if (((Mission2D*)p)->flags_w & 4) {
        (*(void (**)(void*))(*(u8**)p + 8))(p);
    }
}
}  // namespace n001d2210

// ---- 001d2248 from src/anon/batch_w1749.cpp
namespace n001d2248 {
struct M2D { u8 pad[0x1c]; s32 m1c; u8 pad2[0x18]; s32 m38; };
void check_warning(M2D* self, s32 v) asm("_ZN2YS9MISSION2D13check_warningEi");
// Records a new peak value of a mission gauge and updates its warning.
void YS__MISSION2D__update_peak(M2D* o, s32 v) asm("YS__MISSION2D__update_peak");
void YS__MISSION2D__update_peak(M2D* o, s32 v)
{
    if (o->m38 < v) {
        o->m38 = v;
        check_warning(o, v);
        if (o->m1c != 0 && o->m1c < o->m38) o->m1c = o->m38;
    }
}
}  // namespace n001d2248

// ---- 001d2298 from src/anon/tiny.cpp
namespace n001d2298 {
extern u32 item_stat_table asm("item_stat_table");
void sys_table_set_item_stat(u32 value, u32 a1, u32 a2, u32 a3) asm("_Z23sys_table_set_item_statjjjj");
void sys_table_set_item_stat(u32 value, u32 a1, u32 a2, u32 a3) {
    item_stat_table = (u32)value;
}
}  // namespace n001d2298

// ---- 001d22a8 from src/anon/batch_w15.cpp
namespace n001d22a8 {
u8 bsearch(u32, void*, u32, u32, void*) asm("bsearch");
extern u8* item_stat_table asm("item_stat_table");
extern u8 D_00321688 asm("D_00321688");
u8 item_stat_find(u32 a) asm("item_stat_find");
u8 item_stat_find(u32 a) {
    SearchTable* t = (SearchTable*)item_stat_table;
    return bsearch(a, t->entries, t->count, 16, &D_00321688);
}
}  // namespace n001d22a8

// ---- 001d22e0 from src/anon/batch_w1791.cpp
namespace n001d22e0 {
void func_0017f540(void*, s32, f32, f32) asm("func_0017f540");
struct Ch {
    u8 pad0[0x10];
    f32 f10, f14, f18, f1c;
    u8 pad20[0x110 - 0x20];
    f32 f110, f114;
    u8 pad118[0x140 - 0x118];
    u8 snd[0x20];
    u32 flags;
};
// Atlantica swim control: picks motion 0 (not moving), 1 or 2 (below or above the mid speed), or
// 154/155 (vertical-only movement, by its sign), and starts it with a 20-frame blend only when
// flag 4 is set.
void YS__ACTION_LM__control(void* a, Ch* c) asm("YS__ACTION_LM__control");
void YS__ACTION_LM__control(void* a, Ch* c) {
    s32 id;
    f32 v = c->f1c;
    if (v > 0.0f) {
        if (c->f10 == 0.0f && c->f18 == 0.0f) {
            if (c->f14 < 0.0f) id = 154; else id = 155;
        } else {
            if (v < (c->f110 + c->f114) * 0.5f) id = 1; else id = 2;
        }
    } else {
        id = 0;
    }
    void* p = c->snd;
    if (c->flags & 4) func_0017f540(p, id, 20.0f, 0.0f);
}
}  // namespace n001d22e0

// ---- 001d2398 gap (never-written function)
namespace g001d2398 {
struct Vq { f32 x, y, z, w; Vq& operator=(const Vq& s) { if (this != &s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&s) : "$8", "memory"); return *this; } } __attribute__((aligned(16)));
Vq kn__MotionPrototype0__calcLimitValue(u8*, f32, f32) asm("kn__MotionPrototype0__calcLimitValue");
Vq func_001d2398(u32, u8* o) asm("func_001d2398");
Vq func_001d2398(u32, u8* o) { KnLimitParam* p = ((KnLimitObj*)o)->field_12c; return kn__MotionPrototype0__calcLimitValue(o, p->field_28, p->field_2c); }
}  // namespace g001d2398

// ---- 001d23d0 from src/anon/tiny.cpp
namespace n001d23d0 {
extern u32 sys_rcct asm("sys_rcct");
void sys_table_set_rcct(u32 value, u32 a1, u32 a2, u32 a3) asm("_Z18sys_table_set_rcctjjjj");
void sys_table_set_rcct(u32 value, u32 a1, u32 a2, u32 a3) {
    sys_rcct = (u32)value;
}
}  // namespace n001d23d0

// ---- 001d23e0 from src/anon/batch_w16.cpp
namespace n001d23e0 {
u8 bsearch(u32, void*, u32, u32, void*) asm("bsearch");
extern u32* sys_rcct asm("sys_rcct");
extern u8 D_00321698 asm("D_00321698");
u8 rcct_find(u32 a) asm("rcct_find");
u8 rcct_find(u32 a) {
    u32* p = sys_rcct;
    return bsearch(a, p + 2, p[1], 12, &D_00321698);
}
}  // namespace n001d23e0

// ---- 001d2418 from src/anon/batch_w99.cpp
namespace n001d2418 {
struct V10ce {
    f32 x, y, z, w;
    V10ce& operator=(const V10ce& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
static inline V10ce operator-(const V10ce& a, const V10ce& b)
{
    V10ce r;
    asm(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
        : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
struct V13f6 {
    f32 x, y, z, w;
    V13f6() {}
    V13f6(const V13f6& o) { QCOPY(this, &o); }
    V13f6& operator=(const V13f6& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
    V13f6& operator*=(f32 s)
    {
        asm("lqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
            : : "r"(this), "f"(s) : "$8", "memory");
        return *this;
    }
    V13f6& operator+=(const V13f6& o)
    {
        asm("lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvadd.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
            : : "r"(this), "r"(&o) : "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline V13f6 operator-(const V13f6& a, const V13f6& b)
{
    V13f6 r;
    asm("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
        : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline V13f6 operator*(const V13f6& v, f32 s)
{
    V13f6 r;
    asm(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
        : : "r"(&r), "r"(&v), "f"(s) : "$8", "memory");
    return r;
}
struct V1791 {
    f32 x, y, z, w;
    V1791& operator=(const V1791& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
static inline V1791 operator*(const V1791& v, f32 s)
{
    V1791 r;
    asm("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
        : : "r"(&r), "r"(&v), "f"(s) : "$8", "memory");
    return r;
}
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct V1d24 {
    f32 x, y, z, w;
    V1d24& operator=(const V1d24& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
    V1d24& operator*=(f32 s)
    {
        asm("lqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
            : : "r"(this), "f"(s) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline f32 Normalize1d24(V1d24& v)
{
    f32 len;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\t"
                 "vsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\t"
                 "vdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
                 : "=f"(len) : "r"(&v) : "$8", "memory");
    return len;
}
struct O1d24 { u8 pad[16]; V1d24 v16; V1d24 dir; };
struct G1d24 { u8 pad[224]; f32 speed; };
extern G1d24* ys_pref_player asm("ys_pref_player");
double fptodp(f32) asm("fptodp");
s32 dpcmp(double, double) asm("dpcmp");
V1d24 YS__OBJ__get_dir(O1d24*) asm("YS__OBJ__get_dir");
void func_0016bd60_1d2418(O1d24*, s32) asm("func_0016bd60");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");
void func_0017f5e0(u8*, s32, s32, f32, f32) asm("func_0017f5e0");
// Starts swimming for the player in the Atlantica style mode: sets the swim direction
// and speed and plays the swim motion.
void YS__LMPLAYER__swim(O1d24* o) asm("YS__LMPLAYER__swim");
void YS__LMPLAYER__swim(O1d24* o)
{
    if (0.0f < o->v16.w && (o->v16.x != 0.0f || dpcmp(fptodp(o->v16.z), 0.0))) {
        o->dir = o->v16;
    } else {
        o->dir = YS__OBJ__get_dir(o);
    }
    o->dir.y = 0.0f;
    Normalize1d24(o->dir);
    o->dir *= ys_pref_player->speed;
    func_0016bd60_1d2418(o, 39);
    YS__MOTION__start_2((u8*)o + 320, 151, 8.0f, 0.0f);
    func_0017f5e0((u8*)o + 320, 0, 0, 0.0f, 0.0f);
}
}  // namespace n001d2418

// a global constant (60 frames) that other files read
extern "C++" const f32 R_0036e3bc asm("D_0036e3bc") = 60.0f;

// ---- 001d2578 gap (never-written function)
// shared by the functions below (was copied into each namespace)
struct QW1d2;
struct QW1d2 { f32 x, y, z, w;
    QW1d2() {}
    QW1d2(const QW1d2& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    QW1d2& operator=(const QW1d2& o) { if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); return *this; }
} __attribute__((aligned(16)));

namespace g001d2578 {
static inline QW1d2 operator*(const QW1d2& a, f32 k) {
    QW1d2 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "f"(k) : "$8", "memory");
    return r;
}
struct Cfg { u8 p[228]; f32 f228; f32 f232; u8 q[268 - 236]; f32 lo268, hi272, lo276; };
struct Obj1d2 { u8 p0[12]; u8* f12; u8 pp[12]; f32 f28; QW1d2 v32; u8 p1[340 - 48]; s32 f340; u8 rest[2920 - 344]; f32 timer; };
extern Cfg* ys_pref_player asm("ys_pref_player");
void func_0016bd60(Obj1d2*, s32) asm("func_0016bd60");
void YS__OBJ__set_wish_dir(Obj1d2*, QW1d2*) asm("YS__OBJ__set_wish_dir");
// Object step: runs its control unless it is in state 151, where it moves along its
// stored direction.
void func_001d2578(void*, Obj1d2* o) asm("func_001d2578");
void func_001d2578(void*, Obj1d2* o) {
    if (o->f340 != 151) {
        func_0016bd60(o, 29);
        u8* m = o->f12;
        (*(void (**)(u8*, Obj1d2*))(*(u8**)m + 24))(m, o);
    } else {
        if (o->f28 > 0.0f) o->f28 = ys_pref_player->f228;
        QW1d2 v(o->v32);
        YS__OBJ__set_wish_dir(o, &v);
    }
}
}  // namespace g001d2578

// ---- 001d2608 gap (never-written function)
namespace g001d2608 {
static inline QW1d2 operator*(const QW1d2& a, f32 k) {
    QW1d2 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "f"(k) : "$8", "memory");
    return r;
}
struct Cfg { u8 p[228]; f32 f228; f32 f232; u8 q[268 - 236]; f32 lo268, hi272, lo276; };
struct Obj1d2 { u8 p0[12]; u8* f12; u8 pp[12]; f32 f28; QW1d2 v32; u8 p1[340 - 48]; s32 f340; u8 rest[2920 - 344]; f32 timer; };
extern Cfg* ys_pref_player asm("ys_pref_player");
QW1d2 kn__MotionPrototype0__calcLimitValue(Obj1d2*, f32, f32) asm("kn__MotionPrototype0__calcLimitValue");
QW1d2 func_001d2608(void*, Obj1d2* o) asm("func_001d2608");
QW1d2 func_001d2608(void*, Obj1d2* o) { f32 f = ys_pref_player->f232; return kn__MotionPrototype0__calcLimitValue(o, f, f); }
}  // namespace g001d2608

// ---- 001d2648 from src/anon/batch_w2.cpp
namespace n001d2648 {
void YS__INTERVAL_INFO__push(void*) asm("YS__INTERVAL_INFO__push");
// Starts the interval info display, clearing it and adding the first message.
void YS__INTERVAL_INFO__start(s32* p) asm("YS__INTERVAL_INFO__start");
void YS__INTERVAL_INFO__start(s32* p) {
    p[0] = 0;
    p[1] = 0;
    p[8] = 0;
    YS__INTERVAL_INFO__push(p);
}
}  // namespace n001d2648

// ---- 001d2668 from src/anon/tiny_auto80_queue.cpp
namespace n001d2668 {
void dk__INFORMATION__openInformationWindow(...) asm("dk__INFORMATION__openInformationWindow");
// Opens an information window for the user with its show time.
void info_win_user_open(u8* winArg, u32 infoId, f32 a2) asm("_Z18info_win_user_openPhjf");
void info_win_user_open(u8* winArg, u32 infoId, f32 a2) {
    InfoWinUser* win = (InfoWinUser*)winArg;
    win->info_id = infoId;
    win->field_24 = a2;
    win->field_28 = a2;
    dk__INFORMATION__openInformationWindow(infoId);
}
}  // namespace n001d2668

// ---- 001d2690 from src/anon/batch_w55.cpp
namespace n001d2690 {
struct RingEW55 { u32 v; f32 f; };
struct RingW55 { s32 idx; s32 pad; RingEW55 e[3]; };
s32 YS__MESSAGE__Get(u32) asm("YS__MESSAGE__Get");
// Adds a message to the 3-entry interval info ring with its show time in frames.
void YS__INTERVAL_INFO__push(RingW55* r, u32 b, f32 f) asm("YS__INTERVAL_INFO__push");
void YS__INTERVAL_INFO__push(RingW55* r, u32 b, f32 f) {
    s32 i = r->idx;
    r->idx = (i + 1) % 3;
    RingEW55* e = &r->e[i];
    e->v = YS__MESSAGE__Get(b);
    e->f = f * 60.0f;
}
}  // namespace n001d2690

// ---- 001d2710 from src/anon/tiny_auto80_queue.cpp
namespace n001d2710 {
u32 dk__INFORMATION__closeInformationWindow(...) asm("dk__INFORMATION__closeInformationWindow");
// Resets a mission information slot and closes its information window if open.
void func_001d2710(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_001d2710jjjjjjjj");
void func_001d2710(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15, r16;
    ((u32*)(u32)r4)[0] = 0u;
    ((u32*)(u32)r4)[1] = 0u;
    r16 = r4;
    r15 = ((u32*)(u32)r4)[8];
    r4 = r15;
    if (r15 != 0u) {
        ((void(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__INFORMATION__closeInformationWindow)(r4, r5, r6, r7, r8, r9, r10, r11);
        ((u32*)(u32)r16)[8] = 0u;
    }
}
}  // namespace n001d2710

// ---- 001d2750 from src/anon/batch_w82.cpp
namespace n001d2750 {
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
union FU001d { f32 f; s32 i; };
struct Q001d { u32 a; FU001d f; };
struct S001d { s32 end; s32 cur; Q001d e[3]; u32 cur_a; f32 cur_f; f32 timer; };
s32 func_00197920(S001d*) asm("func_00197920");
void info_win_user_open(S001d*, u32, f32) asm("info_win_user_open");
// Info window queue update: while a message is shown counts down its timer; then opens
// the next queued message (3-entry ring) or reopens the current one.
void YS__INTERVAL_INFO__exec(S001d* info) asm("YS__INTERVAL_INFO__exec");
void YS__INTERVAL_INFO__exec(S001d* info)
{
    u32 w;
    s32 i;
    if (func_00197920(info)) return;
    w = info->cur_a;
    if (w) {
        info->timer -= dk_vsync_func_frame_time;
        if (info->timer <= 0.0f) w = 0;
        if (w) return;
    }
    i = info->cur;
    if (i != info->end) {
        Q001d* q = &info->e[i];
        info->cur = (i + 1) % 3;
        info_win_user_open(info, q->a, q->f.f);
    } else if (info->cur_a) {
        info_win_user_open(info, info->cur_a, info->cur_f);
    }
}
}  // namespace n001d2750

