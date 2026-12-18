/*
 * System overview: the event (cutscene) player core, and the Atlantica musical state.
 * What it does in the game: starts and ends events, loads event files into read buffers, keeps
 * the event index, decides event priority, disables the pad during events and handles event music
 * volume. It also stores the musical minigame's score, combo, stage and result flags.
 * Main functions: sa::EVENT::Init/BootInit/event_init/event_ctrl/event_run/request_end,
 * event_file/event_task_create, get_read_wk_by_name/get_free_read_wk, getEventPriority,
 * checkStart, getRestFrame, setJumpMode, set_bgm_volume_continue/set_bgm_seq,
 * checkMusicalMemory/musical_2d_init/set_bin_musical_scene; sa::MUSICAL::getScore/setScore/
 * clearCombo/getStage/result/setSuccess.
 * Globals: the event state block and read work areas around 0x35da80-0x35dce0.
 * Connections: TASK/TASK_MANAGER for event tasks, dk::Fade, SOUND (BGM play and file names),
 * YS::SIGNAL, YS::SELECTOR; sa::MUSICAL_CLEAR for the result screens; see also
 * src/sasa/event_layout.cpp and src/sasa/musical_*.cpp.
 */
// Linked unit 0x00224780-0x00228490.
#include "../common/types.h"
#include "../harata/libdk/fade_obj.h"  // DkFade
#include "task_mgr_holder.hpp"  // TaskMgrHolder (func_00102c80)
#include "../tozawa/cmenu_top.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../sasa/event.hpp"
#include "../tozawa/menu_sound.hpp"
#include "unit_00224780_structs.hpp"
extern u8 D_0035da80[] asm("D_0035da80");
extern u8 sa_musical_score[] asm("sa_musical_score");
extern u8 sa_musical_combo[] asm("sa_musical_combo");
extern u8 D_0035dad0[] asm("D_0035dad0");
extern u8 sa_musical_success_rest[] asm("sa_musical_success_rest");
extern u8 musical_combo_pending[] asm("musical_combo_pending");
extern u8 D_0035dadd[] asm("D_0035dadd");
extern u8 D_0035dade[] asm("D_0035dade");
extern u8 sa_event_wait_sound[] asm("sa_event_wait_sound");
extern u8 sa_event_wait_message[] asm("sa_event_wait_message");
extern u8 D_0035daf0[] asm("D_0035daf0");
extern u8 D_0035de09[] asm("D_0035de09");
extern u8 D_0035de18[] asm("D_0035de18");
extern u8 D_0035de25[] asm("D_0035de25");

// 00224780 (was src/anon/batch_w32.cpp)
namespace n00224780 {
extern u32 D_0035dad0 asm("D_0035dad0");
extern u8 D_0035dade asm("D_0035dade");
extern u32 sa_musical_success_rest asm("sa_musical_success_rest");
extern u32 sa_musical_score asm("sa_musical_score");
extern u8 D_0035dadd asm("D_0035dadd");
extern u32 sa_musical_combo asm("sa_musical_combo");
extern u32 sa_musical_max_combo asm("sa_musical_max_combo");
extern u32 sa_musical_success_frame asm("sa_musical_success_frame");
void musical_combo_pending_clear(void) asm("musical_combo_pending_clear");
void u_call4_00224780(u32, u32, u32, u32) asm("_Z16u_call4_00224780jjjj");
// Resets the Atlantica musical state for a new song.
/*TARGET 00224780*/
void u_call4_00224780(u32 a0, u32, u32, u32) asm("_Z16u_call4_00224780jjjj");
void u_call4_00224780(u32 a0, u32, u32, u32) {
    D_0035dad0 = a0;
    D_0035dade = 0;
    sa_musical_success_rest = 5;
    D_0035dadd = 0;
    sa_musical_score = 0;
    sa_musical_max_combo = 0;
    sa_musical_combo = 0;
    sa_musical_success_frame = 0;
    musical_combo_pending_clear();
}
}  // namespace n00224780

// 002247d8 (was src/anon/tiny.cpp)
namespace n002247d8 {
/*TARGET 002247d8*/
// 0x001e70a0: definition moved into src/anon/unit_001e0cb8.cpp

u32 get_global_36dad0(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z17get_global_36dad0jjjj");
// 0x001e70a0: definition moved into src/anon/unit_001e0cb8.cpp

u32 get_global_36dad0(u32 a0, u32 a1, u32 a2, u32 a3) {  // get_global_36dad0
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)(*(u32*)((u32)&D_0035dad0));
}
}  // namespace n002247d8

// 002247e8 (was src/anon/batch_w22.cpp)
namespace n002247e8 {
// 0x001e0f90: definition moved into src/anon/unit_001e0cb8.cpp

// --- 002247e8
extern s32 sa_event_frame asm("sa_event_frame");
extern s32 sa_musical_success_frame asm("sa_musical_success_frame");
extern s32 sa_musical_success_rest asm("sa_musical_success_rest");
// Musical (Atlantica): counts a missed note once per frame, up to 5.
/*TARGET 002247e8*/
void sa__MUSICAL__setSuccessNg(void) asm("sa__MUSICAL__setSuccessNg");
void sa__MUSICAL__setSuccessNg(void) {
    if (sa_musical_success_frame != sa_event_frame) {
        s32 n = sa_musical_success_rest;
        if (n < 5) {
            sa_musical_success_rest = n + 1;
            sa_musical_success_frame = sa_event_frame;
        }
    }
}
}  // namespace n002247e8

// 00224828 (was src/anon/tiny_auto80_queue.cpp)
namespace n00224828 {
// Atlantica musical: counts down the remaining successes, once per frame.
/*TARGET 00224828*/
void sa__MUSICAL__setSuccess() asm("_Z23sa__MUSICAL__setSuccessv");
void sa__MUSICAL__setSuccess() {
    u32 v = sa_frame;
    u32 cur = sa_success_frame;
    if (cur != v) {
        s32 n = sa_success_rest;
        if (n > 0) {
            sa_success_rest = n - 1;
            sa_success_frame = v;
        }
    }
}
}  // namespace n00224828

// 00224860 (was src/anon/tiny.cpp)
namespace n00224860 {
/*TARGET 00224860*/
u32 sa__MUSICAL__getSuccessNg(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z25sa__MUSICAL__getSuccessNgjjjj");
u32 sa__MUSICAL__getSuccessNg(u32 a0, u32 a1, u32 a2, u32 a3) {  // get_global_36daf4
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)(*(u32*)((u32)&sa_musical_success_rest));
}
}  // namespace n00224860

// 00224870 (was src/anon/tiny.cpp)
namespace n00224870 {
extern u32 sa_musical_combo asm("sa_musical_combo");
/*TARGET 00224870*/
// 0x001e6cf8: definition moved into src/anon/unit_001e0cb8.cpp

u32 musical_combo_ptr(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z17musical_combo_ptrjjjj");
// 0x001e6cf8: definition moved into src/anon/unit_001e0cb8.cpp

u32 musical_combo_ptr(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)&sa_musical_combo;
}
}  // namespace n00224870

// 00224880 (was src/anon/tiny.cpp)
namespace n00224880 {
extern u32 sa_musical_max_combo asm("sa_musical_max_combo");
/*TARGET 00224880*/
u32 musical_max_combo_ptr(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21musical_max_combo_ptrjjjj");
u32 musical_max_combo_ptr(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)&sa_musical_max_combo;
}
}  // namespace n00224880

// 00224890 (was src/anon/tiny_auto80_queue.cpp)
namespace n00224890 {
// Musical (Atlantica): records a new max combo; returns 1 if it went up.
/*TARGET 00224890*/
s32 musical_update_max_combo() asm("_Z24musical_update_max_combov");
s32 musical_update_max_combo() {
    s32 a = sa_combo;
    s32 b = sa_max_combo;
    if (b < a) {
        sa_max_combo = a;
        return 1;
    }
    return 0;
}
}  // namespace n00224890

// 002248c0 (was src/anon/tiny.cpp)
namespace n002248c0 {
/*TARGET 002248c0*/
void sa__MUSICAL__clearCombo(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23sa__MUSICAL__clearCombojjjj");
void sa__MUSICAL__clearCombo(u32 a0, u32 a1, u32 a2, u32 a3) {
    *(u32*)((u32)&sa_musical_combo) = (u32)0;
}
}  // namespace n002248c0

// 002248d0 (was src/anon/tiny_wrappers_more80_relaxed.cpp)
namespace n002248d0 {
u32 musical_update_max_combo(u32, u32, u32, u32) asm("_Z24musical_update_max_combojjjj");
/*TARGET 002248d0*/
// 001ac7c8: moved to src/anon/unit_001abb28.cpp

u32 musical_add_combo(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z17musical_add_combojjjj");
// 001ac7c8: moved to src/anon/unit_001abb28.cpp

u32 musical_add_combo(u32 a0, u32 a1, u32 a2, u32 a3) {
    sa_combo = (u32)(((u32)(((u32)(sa_combo))) + 1u));
    return musical_update_max_combo(a0, a1, a2, a3);
}
}  // namespace n002248d0

// 002248f8 (was src/anon/tiny_more2.cpp)
namespace n002248f8 {
extern u32 sa_musical_score asm("sa_musical_score");
/*TARGET 002248f8*/
void sa__MUSICAL__addScore(u32 a0,u32 a1,u32 a2,u32 a3) asm("_Z21sa__MUSICAL__addScorejjjj");
void sa__MUSICAL__addScore(u32 a0,u32 a1,u32 a2,u32 a3) { (void)a1; (void)a2; (void)a3; u32 v=sa_musical_score; v=v+a0; sa_musical_score=v; }
}  // namespace n002248f8

// 00224910 (was src/anon/tiny.cpp)
namespace n00224910 {
/*TARGET 00224910*/
u32 sa__MUSICAL__getScore(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21sa__MUSICAL__getScorejjjj");
u32 sa__MUSICAL__getScore(u32 a0, u32 a1, u32 a2, u32 a3) {  // get_global_36dac4
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)(*(u32*)((u32)&sa_musical_score));
}
}  // namespace n00224910

// 00224920 (was src/anon/tiny.cpp)
namespace n00224920 {
/*TARGET 00224920*/
void sa__MUSICAL__setScore(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21sa__MUSICAL__setScorejjjj");
void sa__MUSICAL__setScore(u32 a0, u32 a1, u32 a2, u32 a3) {
    *(u32*)((u32)&sa_musical_score) = (u32)a0;
}
}  // namespace n00224920

// 00224930 (was src/anon/tiny.cpp)
namespace n00224930 {
extern u32 sa_musical_score asm("sa_musical_score");
/*TARGET 00224930*/
u32 musical_score_ptr(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z17musical_score_ptrjjjj");
u32 musical_score_ptr(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)&sa_musical_score;
}
}  // namespace n00224930

// 00224940 (was src/anon/tiny.cpp)
namespace n00224940 {
/*TARGET 00224940*/
void musical_combo_pending_clear(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z27musical_combo_pending_clearjjjj");
void musical_combo_pending_clear(u32 a0, u32 a1, u32 a2, u32 a3) {
    *(u8*)((u32)&musical_combo_pending) = (u8)0;
}
}  // namespace n00224940

// 00224950 (was src/anon/batch_w3.cpp)
namespace n00224950 {
extern u8 musical_combo_pending asm("musical_combo_pending");
extern u32 musical_combo_pending_arg asm("musical_combo_pending_arg");
/*TARGET 00224950*/
void musical_combo_pending_set(u32 a) asm("musical_combo_pending_set");
void musical_combo_pending_set(u32 a) {
    musical_combo_pending = 1;
    musical_combo_pending_arg = a;
}
}  // namespace n00224950

// 00224968 (was src/anon/tiny.cpp)
namespace n00224968 {
/*TARGET 00224968*/
u32 musical_combo_pending_is_set(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z28musical_combo_pending_is_setjjjj");
u32 musical_combo_pending_is_set(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)(*(u8*)((u32)&musical_combo_pending));
}
}  // namespace n00224968

// 00224978 (was src/anon/tiny.cpp)
namespace n00224978 {
/*TARGET 00224978*/
u32 musical_combo_pending_value(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z27musical_combo_pending_valuejjjj");
u32 musical_combo_pending_value(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)(sa_combo_pending);
}
}  // namespace n00224978

// 00224988 (was src/anon/tiny.cpp)
namespace n00224988 {
/*TARGET 00224988*/
u32 musical_end_flag_get(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z20musical_end_flag_getjjjj");
u32 musical_end_flag_get(u32 a0, u32 a1, u32 a2, u32 a3) {  // get_global_byte_36dad5
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)(*(u8*)((u32)&D_0035dadd));
}
}  // namespace n00224988

// 00224998 (was src/anon/tiny.cpp)
namespace n00224998 {
extern u32 D_0035dadd asm("D_0035dadd");
/*TARGET 00224998*/
// 0x001e7008: definition moved into src/anon/unit_001e0cb8.cpp

void musical_end_flag_set(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z20musical_end_flag_setjjjj");
// 0x001e7008: definition moved into src/anon/unit_001e0cb8.cpp

void musical_end_flag_set(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    u32 v = (u32)((s32)1);
    *(u8*)&D_0035dadd = (u8)v;
}
}  // namespace n00224998

// 002249a8 (was src/anon/tiny.cpp)
namespace n002249a8 {
/*TARGET 002249a8*/
void musical_set_stage(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z17musical_set_stagejjjj");
void musical_set_stage(u32 a0, u32 a1, u32 a2, u32 a3) {
    sa_stage = (u32)a0;
}
}  // namespace n002249a8

// 002249b8 (was src/anon/tiny.cpp)
namespace n002249b8 {
/*TARGET 002249b8*/
u32 sa__MUSICAL__getStage(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21sa__MUSICAL__getStagejjjj");
u32 sa__MUSICAL__getStage(u32 a0, u32 a1, u32 a2, u32 a3) {  // get_global_36dac0
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)(sa_stage);
}
}  // namespace n002249b8

// 002249c8 (was src/anon/tiny.cpp)
namespace n002249c8 {
extern u32 D_0035dade asm("D_0035dade");
/*TARGET 002249c8*/
void musical_result_flag_set(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23musical_result_flag_setjjjj");
void musical_result_flag_set(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    u32 v = (u32)((s32)1);
    *(u8*)&D_0035dade = (u8)v;
}
}  // namespace n002249c8

// 002249d8 (was src/anon/tiny.cpp)
namespace n002249d8 {
/*TARGET 002249d8*/
void musical_result_flag_clear(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z25musical_result_flag_clearjjjj");
void musical_result_flag_clear(u32 a0, u32 a1, u32 a2, u32 a3) {
    *(u8*)((u32)&D_0035dade) = (u8)0;
}
}  // namespace n002249d8

// 002249e8 (was src/anon/tiny.cpp)
namespace n002249e8 {
/*TARGET 002249e8*/
u32 musical_result_flag_get(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23musical_result_flag_getjjjj");
u32 musical_result_flag_get(u32 a0, u32 a1, u32 a2, u32 a3) {  // get_global_byte_36dad6
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)(*(u8*)((u32)&D_0035dade));
}
}  // namespace n002249e8

// 002249f8 (was src/anon/batch_w1821.cpp)
namespace n002249f8 {
void YS__SELECTOR__SetPauseMode(s32) asm("YS__SELECTOR__SetPauseMode");
void func_001c11a8(s32) asm("func_001c11a8");
s32 sa__MUSICAL__getSuccessNg() asm("sa__MUSICAL__getSuccessNg");
s32 sa__MUSICAL__getScore() asm("sa__MUSICAL__getScore");
u32 sa__MUSICAL__getStage() asm("sa__MUSICAL__getStage");
void musical_result_flag_set() asm("musical_result_flag_set");
void musical_result_flag_clear() asm("musical_result_flag_clear");
s32 musical_result_flag_get() asm("musical_result_flag_get");
s32 func_00225260() asm("func_00225260");
void sa__MUSICAL_CLEAR__startClear() asm("sa__MUSICAL_CLEAR__startClear");
void sa__MUSICAL_CLEAR__startFailed() asm("sa__MUSICAL_CLEAR__startFailed");
extern s32 sa_musical_max_combo asm("sa_musical_max_combo");
// Shows the result of an Atlantica musical stage: checks the stage and success flags,
// sets the result flags and pauses the selector.
/*TARGET 002249f8*/
void sa__MUSICAL__result(void) asm("sa__MUSICAL__result");
void sa__MUSICAL__result(void) {
    func_001c11a8(8);
    YS__SELECTOR__SetPauseMode(0xC);
    musical_result_flag_set();
    if (func_00225260() == 0) {
        switch (sa__MUSICAL__getStage()) {
        case 1:
            if (sa__MUSICAL__getSuccessNg() == 5) musical_result_flag_clear();
            break;
        case 2:
            if (sa_musical_max_combo < 5) musical_result_flag_clear();
            break;
        case 3:
            if (sa__MUSICAL__getScore() < 6000) musical_result_flag_clear();
            break;
        case 4:
            if (sa__MUSICAL__getScore() < 8000) musical_result_flag_clear();
            break;
        case 5:
            if (sa__MUSICAL__getScore() < 30000) musical_result_flag_clear();
            break;
        default:
            if (sa__MUSICAL__getScore() == 0) musical_result_flag_clear();
            break;
        }
    }
    if (musical_result_flag_get() == 1) {
        sa__MUSICAL_CLEAR__startClear();
        return;
    }
    sa__MUSICAL_CLEAR__startFailed();
}
}  // namespace n002249f8

// 00224b08 (was src/anon/auto80_199_queue.cpp)
namespace n00224b08 {
// Ends the Atlantica musical: sets the end flag and removes its 2D layout.
/*TARGET 00224b08*/
void func_00224b08(u32 a0) asm("_Z13func_00224b08j");
void func_00224b08(u32 a0) {
    u32 s0 = a0;
    if (func_00224e90(s0) == 0) {
        return;
    }

    musical_end_flag_set();
    sa__MUSICAL_2D__leave();  // to_1397d8_arg11
    func_00102448(s0, 1);
    sa__MUSICAL_2D__free_layout();
}
}  // namespace n00224b08

// 00224b60 (was src/anon/tiny_auto80.cpp)
namespace n00224b60 {
u32 func_00224780(u32, u32, u32, u32) asm("_Z13func_00224780jjjj");
u32 sa__MUSICAL_2D__read() asm("_Z20sa__MUSICAL_2D__readv");
/*TARGET 00224b60*/
// 0x001e2a50: definition moved into src/anon/unit_001e0cb8.cpp

u32 func_00224b60(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_00224b60jjjj");
// 0x001e2a50: definition moved into src/anon/unit_001e0cb8.cpp

u32 func_00224b60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r14, r15;
    r14 = (u32)((s32)0u + (1));
    r15 = (u32)&D_0035de25;
    *(u8*)((u32)r15) = (u8)r14;
    r4 = (u32)(s32)(*(s16*)((u32)r4 + (s32)(4)));
    r2 = func_00224780(r4, r5, r6, r7);
    return sa__MUSICAL_2D__read();
}
}  // namespace n00224b60

// 00224b88 (was src/anon/tiny_auto80_queue.cpp)
namespace n00224b88 {
// get_global_36dac0
extern "C" s32 musical_result_flag_get(...) asm("musical_result_flag_get");
// 0x0013f1e8: definition moved into src/anon/unit_0013ef70.cpp

extern "C" u32 TASK__kill(...) asm("TASK__kill");
// 0x0019ac30: definition moved into src/anon/unit_00199688.cpp

extern "C" u32 YS__SIGNAL__Call(...) asm("YS__SIGNAL__Call");
// Musical (Atlantica) task: signals success (18) or failure (99) from the result flag,
// then kills itself.
/*TARGET 00224b88*/
void func_00224b88(u32 a0) asm("_Z13func_00224b88j");
void func_00224b88(u32 a0) {
    u32 s0 = a0;
    s32 v = musical_result_flag_get(a0);  // get_global_byte_36dad6
    if (v == 1) {
        YS__SIGNAL__Call(18, 0);
    } else {
        YS__SIGNAL__Call(99, 0);
    }
    TASK__kill(s0);
}
}  // namespace n00224b88

// 00224bd0 (was src/anon/tiny_auto80_queue.cpp)
namespace n00224bd0 {
void func_00224b88(u32 a0) asm("_Z13func_00224b88j");
u32 musical_end_flag_get(...) asm("musical_end_flag_get");
u32 func_00224e90(...) asm("func_00224e90");
// 001a7530: static initialiser, now made by gcc in src/anon/unit_001a6a10.cpp

extern "C" u32 func_00102c18(...) asm("func_00102c18");
// Musical event: when the end flag is set, starts the end task.
/*TARGET 00224bd0*/
void func_00224bd0() asm("_Z13func_00224bd0v");
void func_00224bd0() {
    if (func_00224e90() == 0) {
        return;
    }
    if (musical_end_flag_get() != 0) {  // get_global_byte_36dad5
        func_00102c18(1, 14990, (u32)&func_00224b88);
    }
}
}  // namespace n00224bd0

// 00224c20 (was src/anon/batch_w85.cpp)
namespace n00224c20 {
char* sa__EVENT__getProjectName(void) asm("sa__EVENT__getProjectName");
// get_data_1dbd8f8
s32 strncmp(const char*, const char*, s32) asm("strncmp");
extern const char R_00370cd8[16] asm("str_lm_event_901") __attribute__((aligned(4))) = "lm_event_901";
extern const char R_00370ce8[16] asm("str_lm_event_902") __attribute__((aligned(4))) = "lm_event_902";
extern const char R_00370cf8[16] asm("str_lm_event_903") __attribute__((aligned(4))) = "lm_event_903";
extern const char R_00370d08[16] asm("str_lm_event_904") __attribute__((aligned(4))) = "lm_event_904";
extern const char R_00370d18[16] asm("str_lm_event_905") __attribute__((aligned(4))) = "lm_event_905";
// Returns which Musical Memory event (1 to 5) the current event project is, or -1.
/*TARGET 00224c20*/
s32 sa__EVENT__checkMusicalMemory(void) asm("sa__EVENT__checkMusicalMemory");
s32 sa__EVENT__checkMusicalMemory(void) {
    if (!strncmp(sa__EVENT__getProjectName(), R_00370cd8, 12)) return 1;
    if (!strncmp(sa__EVENT__getProjectName(), R_00370ce8, 12)) return 2;
    if (!strncmp(sa__EVENT__getProjectName(), R_00370cf8, 12)) return 3;
    if (!strncmp(sa__EVENT__getProjectName(), R_00370d08, 12)) return 4;
    if (!strncmp(sa__EVENT__getProjectName(), R_00370d18, 12)) return 5;
    return -1;
}
}  // namespace n00224c20

// 00224cf0 (was src/anon/batch_w1756.cpp)
namespace n00224cf0 {
u32 sa__EVENT__checkMusicalMemory() asm("sa__EVENT__checkMusicalMemory");
extern u32 sa_event_heap_size asm("sa_event_heap_size");
// Sets the event heap size from the musical memory mode: 0x700000 for modes 1-2 and
// 0x600000 for modes 3-5.
/*TARGET 00224cf0*/
void event_set_musical_mem_size() asm("event_set_musical_mem_size");
void event_set_musical_mem_size()
{
    switch (sa__EVENT__checkMusicalMemory()) {
    case 0:
        break;
    case 1:
    case 2:
        sa_event_heap_size = 0x700000;
        break;
    case 3:
    case 4:
    case 5:
        sa_event_heap_size = 0x600000;
        break;
    }
}
}  // namespace n00224cf0

// 00224d48 (was src/anon/batch_w1806.cpp)
namespace n00224d48 {
s32 func_00224e90(void) asm("func_00224e90");
void func_0014ce20(s32) asm("func_0014ce20");
void sa__MUSICAL_2D__init(void) asm("sa__MUSICAL_2D__init");
void func_0022b730(void) asm("func_0022b730");
void func_00225208(void) asm("func_00225208");
s32 sa__EVENT__checkMusicalMemory(void) asm("sa__EVENT__checkMusicalMemory");
void musical_score1_new(void) asm("musical_score1_new");
void musical_score_create_counters(void) asm("musical_score_create_counters");
void sa__MUSICAL_GAUGE3__init(void) asm("sa__MUSICAL_GAUGE3__init");
void sa__MUSICAL_GAUGE4__init(void) asm("sa__MUSICAL_GAUGE4__init");
void musical_create_score_displays(void) asm("musical_create_score_displays");
s32 musical_set_stage(s32) asm("musical_set_stage");
/*TARGET 00224d48*/
// The default call stores into r and returns through the shared return,
// so it stays a jal; the case calls are direct returns (sibcalls).
s32 sa__EVENT__musical_2d_init(void) asm("sa__EVENT__musical_2d_init");
// The default call stores into r and returns through the shared return,
// so it stays a jal; the case calls are direct returns (sibcalls).
s32 sa__EVENT__musical_2d_init(void) {
    s32 v;
    s32 r = func_00224e90();
    if (r) {
        func_0014ce20(0);
        sa__MUSICAL_2D__init();
        func_0022b730();
        func_00225208();
        v = sa__EVENT__checkMusicalMemory();
        switch (v) {
        case 1: musical_score1_new(); return musical_set_stage(v);
        case 2: musical_score_create_counters(); return musical_set_stage(v);
        case 3: sa__MUSICAL_GAUGE3__init(); return musical_set_stage(v);
        case 4: sa__MUSICAL_GAUGE4__init(); return musical_set_stage(v);
        case 5: musical_create_score_displays(); return musical_set_stage(v);
        default: r = musical_set_stage(0); break;
        }
    }
    return r;
}
}  // namespace n00224d48

// 00224e28 (was src/anon/auto80_199_queue.cpp)
namespace n00224e28 {
// Musical event end: if func_00224e90 is true, hides and frees the Atlantica 2D parts (unless the
// end flag is set), then calls func_0022b968, func_0022b7b0 and func_0014ce20(1).
/*TARGET 00224e28*/
void func_00224e28() asm("_Z13func_00224e28v");
void func_00224e28() {
    if (func_00224e90() == 0) {
        return;
    }

    if (musical_end_flag_get() == 0) {  // get_global_byte_36dad5
        sa__MUSICAL_2D__leave();  // to_1397d8_arg11
        dk__Obj2D__destroyLoopExec();
        sa__MUSICAL_2D__free_layout();
    }

    func_0022b968();
    func_0022b7b0();
    func_0014ce20(1);
}
}  // namespace n00224e28

// 00224e90 (was src/anon/tiny.cpp)
namespace n00224e90 {
/*TARGET 00224e90*/
u32 func_00224e90(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_00224e90jjjj");
u32 func_00224e90(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)(*(u8*)((u32)&D_0035de25));
}
}  // namespace n00224e90

// 00224ea0 (was src/anon/auto80_199_queue.cpp)
namespace n00224ea0 {
// Cutscene command: sets the jump mode for a musical (Atlantica) scene from the pending
// combo value.
/*TARGET 00224ea0*/
void sa__EVENT__set_bin_musical_scene(u32 a0) asm("_Z32sa__EVENT__set_bin_musical_scenej");
void sa__EVENT__set_bin_musical_scene(u32 evCmd) {
    u32 s0 = evCmd;
    if (sa__EVENT__checkStart(((EvCmd*)evCmd)->start_id) != 0) {
        return;
    }

    s32 v = musical_combo_pending_is_set() ? musical_combo_pending_value() : ((EvCmd*)s0)->arg_6;
    musical_combo_pending_clear();
    sa__EVENT__setJumpMode(v);
}
}  // namespace n00224ea0

// 00224f08 (was src/anon/tiny_auto80_queue.cpp)
namespace n00224f08 {
u32 func_00105110(...) asm("func_00105110");
// Print task cleanup: frees its work memory if set.
/*TARGET 00224f08*/
void sa__printTaskFinalizer(u8* a0) asm("_Z22sa__printTaskFinalizerPh");
void sa__printTaskFinalizer(u8* task) {
    u32 v = ((SaTask*)task)->work;
    if (v != 0) {
        func_00105110(v);
    }
}
}  // namespace n00224f08

// 00224f38 (was src/anon/batch_w220.cpp)
namespace n00224f38 {
extern u8 D_0022b108[] asm("D_0022b108");
void* func_00102c18(int, void*, void*) asm("func_00102c18");
void* musical_input_new(void*) asm("musical_input_new");
void sa__printTaskFinalizer() asm("sa__printTaskFinalizer");
// Atlantica: creates the print task (stored in *a1, with sa__printTaskFinalizer as its finalizer)
// and a rhythm input object of type a3 (stored in *a2).
/*TARGET 00224f38*/
void musical_create_print_task(void* a0, u32* a1, u32* a2, void* a3) asm("musical_create_print_task");
void musical_create_print_task(void* a0, u32* a1, u32* a2, void* a3) {
  u32* r = (u32*)func_00102c18(1, a0, D_0022b108);
  *a1 = (u32)r;
  r[12] = (u32)sa__printTaskFinalizer;
  *a2 = (u32)musical_input_new(a3);
}
}  // namespace n00224f38

// 00224fa0 (was src/anon/batch_w2350_nsa.cpp)
namespace n00224fa0 {
struct Obj_f;
struct VT_f { void* pad[8]; void (*f20)(Obj_f*, s32); };
struct Obj_f { VT_f* vt; };
struct Data_f { s32 type; s32 f4; s32 f8; s32 fc; s32 f10; s32 f14; s32 f18; s32 f1c; s32 f20; s32 f24; s32 f28; Obj_f* f2c; s32 f30; s32 f34; u8 b38; u8 pad39[3]; s32 f3c; };
struct Task_f { u8 pad0[4]; Data_f* data; u8 pad8[0x30 - 8]; void (*f30)(Task_f*); };
struct Arg_f { u8 pad0[4]; s16 f4; s16 type; s16 f8; s16 fa; s16 fc; s16 fe; s16 f10; s16 f12; s16 f14; };
Task_f* CreateTask_f(s32, s32, void (*)(Task_f*)) asm("_ZN5FIELD10CreateTaskEiiPFvP4TASKE");
void* Alloc_f(u32) asm("_ZN4AREA5AllocEj");
Obj_f* ComboStart_f(s32) asm("_ZN2sa13MUSICAL_COMBO5startEi");
s32 sa__EVENT__checkStart(s32) asm("sa__EVENT__checkStart");
s32 sa__EVENT__getEventPriority(void) asm("sa__EVENT__getEventPriority");
s32 get_global_36dad0(void) asm("get_global_36dad0");
void musical_create_print_task(s32, Task_f**, Obj_f**, s32) asm("musical_create_print_task");
void sa__printTaskFinalizer(Task_f*) asm("sa__printTaskFinalizer");
void sa__MUSICAL_COMBO__printTask(Task_f*) asm("sa__MUSICAL_COMBO__printTask");
/*TARGET 00224fa0*/
// Spawns a task for a grid cell: picks the task kind from p->type, then fills its data block
// with cell offsets (centre, up, left/right neighbours) relative to p->f4.
void sa__EVENT__set_bin_musical_target(Arg_f* p) asm("sa__EVENT__set_bin_musical_target");
// Spawns a task for a grid cell: picks the task kind from p->type, then fills its data block
// with cell offsets (centre, up, left/right neighbours) relative to p->f4.
void sa__EVENT__set_bin_musical_target(Arg_f* p)
{
    if (sa__EVENT__checkStart(p->f4) != 0)
        return;
    s32 id = sa__EVENT__getEventPriority() + 1;
    s32 w = get_global_36dad0();
    Task_f* t = 0;
    Obj_f* b = 0;
    switch (p->type) {
    case 2: musical_create_print_task(id, &t, &b, 0); break;
    case 0: musical_create_print_task(id, &t, &b, 2); break;
    case 1: musical_create_print_task(id, &t, &b, 3); break;
    case 3: musical_create_print_task(id, &t, &b, 4); break;
    case 5: musical_create_print_task(id, &t, &b, 1); break;
    case 6: {
        t = CreateTask_f(1, id, sa__MUSICAL_COMBO__printTask);
        t->f30 = sa__printTaskFinalizer;
        s32 small = p->f8 < 4;
        b = ComboStart_f(small == 0);
        break;
    }
    }
    s32 x = p->f4 + p->fa;
    s32 c = p->fc;
    s32 m = x + p->f8 * w;
    s32 a = m - w;
    s32 e = m - c - 1;
    s32 f = m + c;
    Data_f* d = (Data_f*)Alloc_f(0x40);
    t->data = d;
    d->type = p->type;
    d->f4 = p->f8;
    d->f1c = 0;
    d->f20 = 0;
    d->f8 = x - p->f4;
    d->fc = a - p->f4;
    d->f10 = e - p->f4;
    d->f14 = m - p->f4;
    d->f18 = f - p->f4;
    d->f24 = p->f12;
    d->f28 = p->f14;
    d->f2c = b;
    d->f34 = p->f10;
    d->b38 = 0;
    d->f3c = 0;
    if (p->type == 1)
        d->f30 = -p->fe;
    else
        d->f30 = p->fe;
    b->vt->f20(b, d->f4);
}
}  // namespace n00224fa0

// 002251c8 (was src/anon/tiny_auto80_queue.cpp)
namespace n002251c8 {
u32 func_00242ea8(...) asm("func_00242ea8");
u32 SOUND__createSe(...) asm("SOUND__createSe");
// Plays an event sound effect if it is not already playing (probably).
/*TARGET 002251c8*/
void func_002251c8(u32 a0) asm("_Z13func_002251c8j");
void func_002251c8(u32 a0) {
    u32 s0 = a0;
    if (func_00242ea8(a0) == 0u) {
        SOUND__createSe(s0);
        return;
    }
}
}  // namespace n002251c8

// 00225208 (was src/anon/tiny_auto80_queue.cpp)
namespace n00225208 {
void sa__VIEWER__hideAllTask(BD_VALUE* bd) asm("_Z23sa__VIEWER__hideAllTaskP8BD_VALUE");
// 001a7530: static initialiser, now made by gcc in src/anon/unit_001a6a10.cpp

extern "C" u32 func_00102c18(...) asm("func_00102c18");
u32 func_00242ea8(...) asm("func_00242ea8");
// In the event viewer, starts a task that hides everything.
/*TARGET 00225208*/
void func_00225208() asm("_Z13func_00225208v");
void func_00225208() {
    if (func_00242ea8() != 0) {
        u32 a0 = 1;
        u32 a1 = 0x00017318;
        u32 a2 = (u32)&sa__VIEWER__hideAllTask;
        func_00102c18(a0, a1, a2);
    }
}
}  // namespace n00225208

// 00225248 (was src/anon/tiny.cpp)
namespace n00225248 {
void dk__Obj2D__hideGroup(s32) asm("_Z20dk__Obj2D__hideGroupi");
/*TARGET 00225248*/
// 0x001ae690: definition moved into src/anon/unit_001ada38.cpp
void sa__VIEWER__hideAllTask(BD_VALUE* bd) asm("_Z23sa__VIEWER__hideAllTaskP8BD_VALUE");
// 0x001ae690: definition moved into src/anon/unit_001ada38.cpp
void sa__VIEWER__hideAllTask(BD_VALUE* bd) { dk__Obj2D__hideGroup(11); }
}  // namespace n00225248

// 00225260 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n00225260 {
u32 func_00242ea8(u32, u32, u32, u32) asm("_Z13func_00242ea8jjjj");
/*TARGET 00225260*/
u32 func_00225260(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_00225260jjjj");
u32 func_00225260(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    u32 (*fp_call4_00242ea8)(u32, u32, u32, u32) = func_00242ea8;
    r2 = fp_call4_00242ea8(r4, r5, r6, r7);
    return r2;
}
}  // namespace n00225260

// 00225280 (was src/anon/tiny.cpp)
namespace n00225280 {
extern u32 D_01dad910 asm("D_01dad910");
/*TARGET 00225280*/
void event_bgm_volume_store(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22event_bgm_volume_storejjjj");
void event_bgm_volume_store(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a2;
    (void)a3;
    *(u32*)((u32)&D_01dad910 + ((u32)a0 << 2) + (0)) = a1;
}
}  // namespace n00225280

// 00225298 (was src/anon/batch_w4.cpp)
namespace n00225298 {
extern s32 D_01dad910[2] asm("D_01dad910");
/*TARGET 00225298*/
void event_bgm_volume_reset(void) asm("event_bgm_volume_reset");
void event_bgm_volume_reset(void) {
    D_01dad910[0] = -1;
    D_01dad910[1] = -1;
}
}  // namespace n00225298

// 002252b0 (was src/anon/batch_w42.cpp)
namespace n002252b0 {
// 0x001e65d0: definition moved into src/anon/unit_001e0cb8.cpp

// 002252b0
extern s32 D_01dad910[2] asm("D_01dad910");
s32 get_global_byte_36de29(void) asm("get_global_byte_36de29");
// get_global_byte_36de29
void bgm_slot_set_volume(s32, s32) asm("bgm_slot_set_volume");
/*TARGET 002252b0*/
// entry16_set_field8
void event_bgm_volume_apply(void) asm("event_bgm_volume_apply");
// entry16_set_field8
void event_bgm_volume_apply(void)
{
    if (!get_global_byte_36de29()) return;
    if (D_01dad910[0] != -1) bgm_slot_set_volume(0, D_01dad910[0]);  // entry16_set_field8
    if (D_01dad910[1] != -1) bgm_slot_set_volume(1, D_01dad910[1]);  // entry16_set_field8
}
}  // namespace n002252b0

// .rodata tables at 0x370d78/0x370d88 (read by 0x225328, 0x2253a0)
extern "C" const u32 D_00370d74 = 0;
extern const u32 R_00370d78[4] asm("D_00370d78") __attribute__((aligned(4))) = { 0x14, 0x28, 0x50, 0x1 };
extern const u32 R_00370d88[4] asm("sa_event_bgm_volume_table") __attribute__((aligned(4))) = { 0x3000, 0x1800, 0x0, 0x0 };

// 00225328 (was src/anon/batch_w43.cpp)
namespace n00225328 {
void set_global_byte1_D(void*) asm("set_global_byte1_D");
void event_bgm_volume_store(u32, u32) asm("event_bgm_volume_store");
extern u32 sa_event_bgm_volume_table[] asm("sa_event_bgm_volume_table");
/*TARGET 00225328*/
// 0x001e7cc0: definition moved into src/anon/unit_001e0cb8.cpp

void sa__EVENT__set_bgm_volume_continue(u8* p) asm("sa__EVENT__set_bgm_volume_continue");
// 0x001e7cc0: definition moved into src/anon/unit_001e0cb8.cpp

void sa__EVENT__set_bgm_volume_continue(u8* p) {
    if (((EvCmdU*)p)->arg_6) set_global_byte1_D(p);
    u16 t = ((EvCmdU*)p)->arg_8;
    if (t == 0) event_bgm_volume_store(p[11], 12288);
    else if (t == 257) event_bgm_volume_store(p[11], 6144);
    else event_bgm_volume_store(p[11], sa_event_bgm_volume_table[p[9]]);
}
}  // namespace n00225328

// 002253a0 (was src/anon/batch_w109.cpp)
namespace n002253a0 {
// ---- f2.cpp
s32 sa__EVENT__checkStart(u16) asm("sa__EVENT__checkStart");
void set_global_byte1_D(void) asm("set_global_byte1_D");
s32 func_002ba200(void) asm("func_002ba200");
void sa__EVENT__waitSoundOn(void) asm("sa__EVENT__waitSoundOn");
void sa__EVENT__waitSoundOff(void) asm("sa__EVENT__waitSoundOff");
// zero_global_byte_e
void func_00102448(s32, s32) asm("func_00102448");
void SOUND__bgmPlay(u8, s32, s32, s32, s32, s32) asm("SOUND__bgmPlay");
void func_002ba830(u8, s32, s32) asm("func_002ba830");
s32 ssl_bgm_play_pending_count(s32) asm("ssl_bgm_play_pending_count");
void bgm_slot_set_volume(u8, s32) asm("bgm_slot_set_volume");
// entry16_set_field8
extern s32 sa_event_bgm_volume_table[] asm("sa_event_bgm_volume_table");
extern s32 D_00370d78[] asm("D_00370d78");
// Event command: changes the BGM when its start frame is reached: waits for sound, then
// plays the BGM with the given volume.
/*TARGET 002253a0*/
void sa__EVENT__set_bgm_seq(u8* p, s32 arg) asm("sa__EVENT__set_bgm_seq");
void sa__EVENT__set_bgm_seq(u8* p, s32 arg) {
    if (sa__EVENT__checkStart(((EvCmdU*)p)->start_id)) return;
    if (((EvCmdU*)p)->arg_6) set_global_byte1_D();
    u16 m = ((EvCmdU*)p)->arg_8;
    if (m == 0) {
        while (func_002ba200()) {
            sa__EVENT__waitSoundOn();
            func_00102448(arg, 0);
        }
        sa__EVENT__waitSoundOff();  // zero_global_byte_e
        SOUND__bgmPlay(p[11], 12288, 12288, 0, 0, 0);
        bgm_slot_set_volume(p[11], 12288);  // entry16_set_field8
    } else if (m == 257) {
        while (func_002ba200()) {
            sa__EVENT__waitSoundOn();
            func_00102448(arg, 0);
        }
        sa__EVENT__waitSoundOff();  // zero_global_byte_e
        if (ssl_bgm_play_pending_count(0)) func_002ba830(p[11], 6144, 6144);
        else SOUND__bgmPlay(p[11], 6144, 6144, 0, 0, 0);
        bgm_slot_set_volume(p[11], 6144);  // entry16_set_field8
    } else {
        s32 a = sa_event_bgm_volume_table[p[9]];
        func_002ba830(p[11], a, D_00370d78[p[10]]);
        bgm_slot_set_volume(p[11], a);  // entry16_set_field8
    }
}
}  // namespace n002253a0

// 00225530 (was src/anon/tiny.cpp)
namespace n00225530 {
extern u32 D_0035de09 asm("D_0035de09");
/*TARGET 00225530*/
void set_global_byte1_D(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z18set_global_byte1_Djjjj");
void set_global_byte1_D(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    u32 v = (u32)((s32)1);
    *(u8*)&D_0035de09 = (u8)v;
}
}  // namespace n00225530

// 00225540 (was src/anon/tiny.cpp)
namespace n00225540 {
/*TARGET 00225540*/
u32 get_global_byte_36de29(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22get_global_byte_36de29jjjj");
u32 get_global_byte_36de29(u32 a0, u32 a1, u32 a2, u32 a3) {  // get_global_byte_36de29
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)(*(u8*)((u32)&D_0035de09));
}
}  // namespace n00225540

// 00225550 (was src/anon/batch_wcx2.cpp)
namespace n00225550 {
// 0x00265b88: definition moved into src/anon/unit_00265580.cpp

// ---- 00225550
s32 func_00224e90() asm("func_00224e90");
u32 func_001050c8() asm("func_001050c8");
u32* func_001063c0_5550(u32, u32) asm("func_001063c0");
u32 func_00170b30_5550(u32) asm("YS__CACHE_BUFF__FixAlloc");
void func_00225e70(u32*, u32, u32) asm("func_00225e70");
union UP_00225550 { u32* p; u32 i; };
extern u32 D_0035db18_5550 asm("sa_event_heap_size");
extern UP_00225550 sa_event_bgm_heap asm("sa_event_bgm_heap");
extern u32 D_0035dae8 asm("D_0035dae8");
// Allocates the 2 MB background music buffer used by events, unless it already exists or
// memory mode does not allow it.
/*TARGET 00225550*/
void sa__EVENT__initBgmMemory() asm("sa__EVENT__initBgmMemory");
void sa__EVENT__initBgmMemory() {
    if (func_00224e90()) return;
    if (D_0035db18_5550 != 0x400000) return;
    if (sa_event_bgm_heap.p) return;
    u32* o = func_001063c0_5550(12, func_001050c8());
    o[0] = 0;
    o[1] = 0;
    o[2] = 0;
    sa_event_bgm_heap.p = o;
    D_0035dae8 = func_00170b30_5550(0x200000);
    func_00225e70(sa_event_bgm_heap.p, D_0035dae8, 0x200000);
}
}  // namespace n00225550

// 002255f0 (was src/anon/tiny_auto80_queue.cpp)
namespace n002255f0 {
u32 func_00170c00(...) asm("func_00170c00");
u32 func_00106420(...) asm("func_00106420");
// Frees the event's extra loaded file and its buffer.
/*TARGET 002255f0*/
void func_002255f0() asm("_Z13func_002255f0v");
void func_002255f0() {
    if (sa_g_dae4 != 0) {
        func_00170c00(sa_g_dae8);
        sa_g_dae8 = 0;
        func_00106420(sa_g_dae4);
        sa_g_dae4 = 0;
    }
}
}  // namespace n002255f0

// 00225640 (was src/anon/batch_w35.cpp)
namespace n00225640 {
extern u32 sa_event_bgm_heap asm("sa_event_bgm_heap");
u32 func_00227818(u32) asm("func_00227818");
u32 sa__EVENT_ALLOC__alloc(u32, u32, u32) asm("sa__EVENT_ALLOC__alloc");
u32 sa__READ_WK__set_buffer(u32, u32, u32) asm("sa__READ_WK__set_buffer");
/*TARGET 00225640*/
u32 sa__EVENT__readBgmBuffAlloc(u32 a, u32 b, u32 c) asm("sa__EVENT__readBgmBuffAlloc");
u32 sa__EVENT__readBgmBuffAlloc(u32 a, u32 b, u32 c) {
    return sa__READ_WK__set_buffer(sa__EVENT_ALLOC__alloc(sa_event_bgm_heap, func_00227818(a), c), b, c);
}
}  // namespace n00225640

// 00225690 (was src/anon/batch_w17.cpp)
namespace n00225690 {
// 0x001e6648: definition moved into src/anon/unit_001e0cb8.cpp

extern u32 sa_event_bgm_heap asm("sa_event_bgm_heap");
void event_heap_free(u32, u32) asm("event_heap_free");
void read_wk_clear(void*) asm("read_wk_clear");
/*TARGET 00225690*/
void event_bgm_read_wk_free(u8* p) asm("event_bgm_read_wk_free");
void event_bgm_read_wk_free(u8* p) {
    event_heap_free(sa_event_bgm_heap, ((ReadWk*)p)->id);
    read_wk_clear(p);
}
}  // namespace n00225690

// 002256c8 (was src/anon/batch_w46.cpp)
namespace n002256c8 {
// ---- 002256c8
s32 func_00224e90(u8*, u32) asm("func_00224e90");
u32 func_00227870(u32, u8*, u32) asm("func_00227870");
u32 sa__EVENT__readBgmBuffAlloc(u32, u8*, u32) asm("sa__EVENT__readBgmBuffAlloc");
extern u32 sa_event_heap_size asm("sa_event_heap_size");
/*TARGET 002256c8*/
void sa__EVENT__read_bgm_data(u8* p, u32 b) asm("sa__EVENT__read_bgm_data");
void sa__EVENT__read_bgm_data(u8* p, u32 b) {
    if (func_00224e90(p, b) || sa_event_heap_size != 0x400000) ((ReadWk*)p)->buf = func_00227870(b, p, 0);
    else ((ReadWk*)p)->buf = sa__EVENT__readBgmBuffAlloc(b, p, 0);
}
}  // namespace n002256c8

// 00225738: gap (unwritten before), callback passed by 0x225898
namespace n00225738 {
extern u32 sa_event_heap_size asm("sa_event_heap_size");
u32 isMusical_(void) asm("_ZN2sa5EVENT9isMusicalEv");
void event_bgm_read_wk_free(void*) asm("event_bgm_read_wk_free");
void event_read_wk_free(void*) asm("event_read_wk_free");
// Frees an event read buffer through the right free path (normal or BGM).
void func_00225738(void* p) asm("func_00225738");
void func_00225738(void* p) {
    if (isMusical_() != 0 || sa_event_heap_size != 0x400000) {
        event_read_wk_free(p);
        return;
    }
    event_bgm_read_wk_free(p);
}
}  // namespace n00225738

// 00225788 (was src/anon/batch_w92.cpp)
namespace n00225788 {
union K225 { s32 i; s16 h; };
struct R225 { K225 kind; u32 pad[4]; u32 f20; u32 pad2[6]; char name[16]; };
struct S225 { u32 f0; u16 f4; s16 h6; };
void sa__EVENT__initBgmMemory(S225*) asm("sa__EVENT__initBgmMemory");
void dk_bgm_on_read_done(void*, s16) asm("dk_bgm_on_read_done");
R225* sa__EVENT__get_free_read_wk(void) asm("sa__EVENT__get_free_read_wk");
u32 SOUND__getBgmFileName(s16) asm("SOUND__getBgmFileName");
u32 sound_get_bgm_wave_filename_from_header(u32, u32*) asm("sound_get_bgm_wave_filename_from_header");
char* strcpy(char*, u32) asm("strcpy");
void sa__EVENT__read_bgm_data(R225*, u32) asm("sa__EVENT__read_bgm_data");
void YS__FILE__ReadBack(u32, u32, void (*)(void), R225*) asm("YS__FILE__ReadBack");
void read_wk_loaded_cb(void) asm("read_wk_loaded_cb");
s32 func_001688b8(void) asm("func_001688b8");
void func_00102448(void*, s32) asm("func_00102448");
static inline void setup225(R225* r, u32 o) {
    strcpy(r->name, o);
    sa__EVENT__read_bgm_data(r, o);
    YS__FILE__ReadBack(o, r->f20, read_wk_loaded_cb, r);
}
// Event loader: reads the event's background music file and its wave data into read
// buffers.
/*TARGET 00225788*/
void event_read_bgm_and_wave(S225* s, void* x) asm("event_read_bgm_and_wave");
void event_read_bgm_and_wave(S225* s, void* x) {
    sa__EVENT__initBgmMemory(s);
    dk_bgm_on_read_done(x, s->h6);
    R225* r = sa__EVENT__get_free_read_wk();
    r->kind.i = 6;
    setup225(r, SOUND__getBgmFileName(s->h6));
    while (func_001688b8()) func_00102448(x, 0);
    R225* free_read_wk = sa__EVENT__get_free_read_wk();
    free_read_wk->kind.i = 5;
    u32 tmp = 0;
    setup225(free_read_wk, sound_get_bgm_wave_filename_from_header(((ReadWk*)r)->buf, &tmp));
}
}  // namespace n00225788

// 00225898 (was src/anon/batch_w94.cpp)
namespace n00225898 {
s32 sa__EVENT__checkStart(s32) asm("sa__EVENT__checkStart");
s32 ssl_bgm_play_pending_count(s32) asm("ssl_bgm_play_pending_count");
void SOUND__bgmStop(s32) asm("SOUND__bgmStop");
u32 SOUND__getBgmFileName(s16) asm("SOUND__getBgmFileName");
u8* sa__EVENT__get_read_wk_by_name(u32, s32) asm("sa__EVENT__get_read_wk_by_name");
u32 sound_get_bgm_wave_filename_from_header(u32, u32*) asm("sound_get_bgm_wave_filename_from_header");
void store_global_pair_bool(u32, s16) asm("store_global_pair_bool");
void bgm_slot_set_id(s32, s16) asm("bgm_slot_set_id");
// entry16_set_word0
void bgm_slot_set_cur(s32, s16) asm("bgm_slot_set_cur");
void bgm_slot_set_volume(s32, s32) asm("bgm_slot_set_volume");
// entry16_set_field8
void func_00225738(void) asm("func_00225738");
void transfer_request(s32, s32, u32, u32, void (*)(void), u8*) asm("transfer_request");
// Event command: starts streaming background music. Stops pending BGM, loads the BGM
// file and its wave file, sets the slot ids (mode 2 uses both slots) with volume 0 and
// sends both to the sound driver.
/*TARGET 00225898*/
void sa__EVENT__set_bgm_send(u8* p) asm("sa__EVENT__set_bgm_send");
void sa__EVENT__set_bgm_send(u8* p) {
    if (sa__EVENT__checkStart(((EvCmdU*)p)->start_id)) return;
    if (ssl_bgm_play_pending_count(1)) SOUND__bgmStop(1);
    u8* a = sa__EVENT__get_read_wk_by_name(SOUND__getBgmFileName(((EvCmdS*)p)->arg_8), 6);
    u32 id = 0;
    u32 q = sound_get_bgm_wave_filename_from_header(((ReadWk*)a)->buf, &id);
    store_global_pair_bool(id, ((EvCmdS*)p)->arg_8);
    u8* b = sa__EVENT__get_read_wk_by_name(q, 5);
    s32 m = ((EvCmd*)p)->arg_6;
    if (m == 2) {
        m = 0;
        bgm_slot_set_id(0, ((EvCmdS*)p)->arg_8);  // entry16_set_word0
        bgm_slot_set_id(1, ((EvCmdS*)p)->arg_8);  // entry16_set_word0
        bgm_slot_set_cur(0, ((EvCmdS*)p)->arg_8);
        bgm_slot_set_cur(1, ((EvCmdS*)p)->arg_8);
    } else {
        bgm_slot_set_id(m, ((EvCmdS*)p)->arg_8);  // entry16_set_word0
        bgm_slot_set_cur(m, ((EvCmdS*)p)->arg_8);
    }
    bgm_slot_set_volume(m, 0);  // entry16_set_field8
    transfer_request(m, 2, ((ReadWk*)a)->buf, ((ReadWk*)a)->size, func_00225738, a);
    transfer_request(0, 1, ((ReadWk*)b)->buf, ((ReadWk*)b)->size, func_00225738, b);
}
}  // namespace n00225898

// 002259f0 (was src/anon/tiny.cpp)
namespace n002259f0 {
extern u32 sa_event_wait_sound asm("sa_event_wait_sound");
/*TARGET 002259f0*/
void sa__EVENT__waitSoundOn(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22sa__EVENT__waitSoundOnjjjj");
void sa__EVENT__waitSoundOn(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    u32 v = (u32)((s32)1);
    *(u8*)&sa_event_wait_sound = (u8)v;
}
}  // namespace n002259f0

// 00225a00 (was src/anon/tiny.cpp)
namespace n00225a00 {
/*TARGET 00225a00*/
void sa__EVENT__waitSoundOff(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23sa__EVENT__waitSoundOffjjjj");
void sa__EVENT__waitSoundOff(u32 a0, u32 a1, u32 a2, u32 a3) {  // zero_global_byte_e
    *(u8*)((u32)&sa_event_wait_sound) = (u8)0;
}
}  // namespace n00225a00

// 00225a10 (was src/anon/tiny.cpp)
namespace n00225a10 {
extern u32 sa_event_wait_message asm("sa_event_wait_message");
/*TARGET 00225a10*/
void sa__EVENT__waitMessageOn(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z24sa__EVENT__waitMessageOnjjjj");
void sa__EVENT__waitMessageOn(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    u32 v = (u32)((s32)1);
    *(u8*)&sa_event_wait_message = (u8)v;
}
}  // namespace n00225a10

// 00225a20 (was src/anon/tiny.cpp)
namespace n00225a20 {
/*TARGET 00225a20*/
void sa__EVENT__waitMessageOff(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z25sa__EVENT__waitMessageOffjjjj");
void sa__EVENT__waitMessageOff(u32 a0, u32 a1, u32 a2, u32 a3) {
    *(u8*)((u32)&sa_event_wait_message) = (u8)0;
}
}  // namespace n00225a20

// 00225a30 (was src/anon/tiny_auto80_queue.cpp)
namespace n00225a30 {
u32 func_001688b8(...) asm("func_001688b8");
u32 YS__CACHE_BUFF__IsFlushingList(...) asm("YS__CACHE_BUFF__IsFlushingList");
// Returns 1 while event files are still loading (the file reader or the cache buffer is
// busy).
/*TARGET 00225a30*/
u32 func_00225a30(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_00225a30jjjjjjjj");
u32 func_00225a30(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r2 = ((u32(*)())func_001688b8)();
    r15 = (u32)((s32)0u + (1));
    if (r2 == 0u) {
        r2 = ((u32(*)())YS__CACHE_BUFF__IsFlushingList)();
        r15 = r2;
    }
    r2 = r15;
    return r2;
}
}  // namespace n00225a30

// 00225a68 (was src/anon/tiny_auto80_queue.cpp)
namespace n00225a68 {
u32 func_00225a30(...) asm("func_00225a30");
// Cutscene: returns true when the cache is ready and the frame has reached the flush
// point.
/*TARGET 00225a68*/
s32 sa__EVENT__is_waiting_cache_flush() asm("_Z33sa__EVENT__is_waiting_cache_flushv");
s32 sa__EVENT__is_waiting_cache_flush() {
    s32 ok = func_00225a30();
    if (ok == 0) {
        return 0;
    }
    s32 a = sa_g_daf0;
    s32 b = sa_frame;
    u32 x = (u32)(b < a);
    return x < 1;
}
}  // namespace n00225a68

// 00225aa8 (was src/anon/batch_w27.cpp)
namespace n00225aa8 {
extern u8 sa_event_wait_sound asm("sa_event_wait_sound");
extern u8 sa_event_wait_message asm("sa_event_wait_message");
s32 sa__EVENT__is_waiting_cache_flush(void) asm("sa__EVENT__is_waiting_cache_flush");
// Returns 1 if either of two event wait flags is set or the event is waiting for a cache flush.
/*TARGET 00225aa8*/
s32 event_is_waiting(void) asm("event_is_waiting");
s32 event_is_waiting(void) {
    s32 r = 0;
    if (sa_event_wait_sound || sa_event_wait_message || sa__EVENT__is_waiting_cache_flush()) r = 1;
    return r;
}
}  // namespace n00225aa8

// 00225b00 (was src/anon/batch_w30.cpp)
namespace n00225b00 {
extern u8 D_0035de54 asm("D_0035de54");
extern s32 sa_event_frame asm("sa_event_frame");
extern s32 D_0035de5c asm("D_0035de5c");
// Returns whether the event is in jump (skip) mode, or for frame n whether it is being jumped over.
/*TARGET 00225b00*/
u8 sa__EVENT__isJumpMode(s32 n) asm("sa__EVENT__isJumpMode");
u8 sa__EVENT__isJumpMode(s32 n) {  // flag_query_by_index
    if (n == -1) return D_0035de54;
    u8 r = 0;
    if (D_0035de54 || (n < sa_event_frame && sa_event_frame == D_0035de5c)) r = 1;
    return r;
}
}  // namespace n00225b00

// 00225b50 (was src/anon/tiny_auto80_queue.cpp)
namespace n00225b50 {
u32 func_00224e90(...) asm("func_00224e90");
u32 sa__EVENT__isJumpMode(...) asm("sa__EVENT__isJumpMode");
/*TARGET 00225b50*/
// flag_query_by_index

u32 func_00225b50(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_00225b50jjjjjjjj");
// flag_query_by_index

u32 func_00225b50(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r2 = ((u32(*)())sa__EVENT__isJumpMode)();
    r15 = 0u;
    if (r2 != 0u) {
        r2 = ((u32(*)())func_00224e90)();
        r15 = ((u32)0u < (u32)r2);
    }
    r2 = r15;
    return r2;
}
}  // namespace n00225b50

// 00225b88 (was src/anon/batch_w2387.cpp)
namespace n00225b88 {
// 0x001e0e50: definition moved into src/anon/unit_001e0cb8.cpp

s32 func_002ef7b8() asm("func_002ef7b8");
s32 func_0022bb38() asm("func_0022bb38");
void event_end_begin() asm("event_end_begin");
s32 func_00228378() asm("func_00228378");
u8* func_0014ac08() asm("func_0014ac08");
void dk__Vsync__initGameSpeed() asm("dk__Vsync__initGameSpeed");
s32 SOUND__getLinkNum(s32) asm("SOUND__getLinkNum");
extern s32 sa_event_frame asm("sa_event_frame");
extern s32 sa_event_end_frame asm("sa_event_end_frame");
extern s32 D_0035de2c asm("D_0035de2c");
extern u8 D_0035de56 asm("D_0035de56");
static inline s32 is4_w2387() { return ((DkFade*)func_0014ac08())->state == 4; }
// Checks if the event should end: ends when the skip/end condition fires or the end
// frame is reached; near the end it restores the game speed and ends early once the
// voice and sound are done.
/*TARGET 00225b88*/
void sa__EVENT__checkEnd(void) asm("sa__EVENT__checkEnd");
void sa__EVENT__checkEnd(void) {
    if (func_002ef7b8()) {
        if (func_0022bb38()) event_end_begin();
        return;
    }
    if (sa_event_end_frame != -1 && sa_event_frame >= sa_event_end_frame) {
        event_end_begin();
        return;
    }
    s32 lim = sa_event_end_frame - 40;
    if (lim <= 0) lim = 0;
    if (!func_00228378() && sa_event_frame >= lim && sa_event_end_frame != -1 && is4_w2387()) {
        dk__Vsync__initGameSpeed();
    }
    if (sa_event_frame >= lim && sa_event_end_frame != -1 && D_0035de56 == 1 && D_0035de2c == 0
        && !SOUND__getLinkNum(3) && is4_w2387()) {
        event_end_begin();
    }
}
}  // namespace n00225b88

// 00225cd8 (was src/anon/auto80_199_queue.cpp)
namespace n00225cd8 {
// Ends the event when it is in the ending state: fades the screen out, restores music
// volume and starts the event end.
/*TARGET 00225cd8*/
void func_00225cd8() asm("_Z13func_00225cd8v");
void func_00225cd8() {
    if (sa_g_de08 != 1) {
        return;
    }

    func_002ba620();
    u32 v0 = func_0014ac08();
    ((dk::Fade*)v0)->fadeOut(0, false);
    event_bgm_volume_apply();
    event_end_begin();
}
}  // namespace n00225cd8

// 00225d30 (was src/anon/batch_w1579_g.cpp)
namespace n00225d30 {
void sa__EVENT__checkEnd(void) asm("sa__EVENT__checkEnd");
void func_00225cd8(void) asm("func_00225cd8");
s32 event_is_waiting(void) asm("event_is_waiting");
s32 sa__EVENT__isJumpMode(s32) asm("sa__EVENT__isJumpMode");
s32 sa__EVENT__next_jump_point(s32*, void*) asm("sa__EVENT__next_jump_point");
s32 func_002ef7b8(void) asm("func_002ef7b8");
s32 func_002ef7a0(s32, s32) asm("func_002ef7a0");
extern s32 sa_event_frame asm("sa_event_frame");
extern f32 D_0035de1c asm("D_0035de1c");
extern s32 D_0035de5c asm("D_0035de5c");
extern u8 D_0035de54 asm("D_0035de54");
extern char D_0035daf0[] asm("D_0035daf0");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
// Advances the event (cutscene) frame: checks for the end, then (unless waiting) jumps
// to the next skip point in skip mode or adds the frame time. The event frame comes from
// the movie clock when a movie plays, else from the counter.
/*TARGET 00225d30*/
void event_update_frame(void) asm("event_update_frame");
void event_update_frame(void) {
    sa__EVENT__checkEnd();
    func_00225cd8();
    if (event_is_waiting() == 0) {
        if (sa__EVENT__isJumpMode(-1) != 0) {
            if (sa__EVENT__next_jump_point(&sa_event_frame, D_0035daf0) != 0) {
                D_0035de1c = (f32)sa_event_frame * 2.0f;
            } else {
                D_0035de54 = 0;
                D_0035de1c = (f32)D_0035de5c * 2.0f;
            }
        } else {
            D_0035de1c = D_0035de1c + dk_vsync_func_frame_time;
        }
    }
    if (func_002ef7b8() != 0) {
        sa_event_frame = func_002ef7a0(7, 0);
    } else {
        sa_event_frame = (s32)(D_0035de1c * 0.5f);
    }
}
}  // namespace n00225d30

// 00225e28 (was src/anon/tiny_wrappers_imp.cpp)
namespace n00225e28 {
u32 YS__EVENT_SKIP__SetSkipFlag(u32, u32, u32, u32) asm("_Z27YS__EVENT_SKIP__SetSkipFlagjjjj");
/*TARGET 00225e28*/
// 0x001eb000: definition moved into src/anon/unit_001e8ac8.cpp

u32 func_00225e28(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_00225e28jjjj");
// 0x001eb000: definition moved into src/anon/unit_001e8ac8.cpp

u32 func_00225e28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r14 = 0u, r15 = 0u;
    r14 = (u32)((s32)0u + (1));
    r15 = (u32)&D_0035de08;
    *(u8*)((u32)r15) = (u8)r14;
    return YS__EVENT_SKIP__SetSkipFlag(r4, r5, r6, r7);
}
}  // namespace n00225e28

// 00225e48 (was src/anon/tiny.cpp)
namespace n00225e48 {
/*TARGET 00225e48*/
u32 func_00225e48(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_00225e48jjjj");
u32 func_00225e48(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)(*(u8*)((u32)&D_0035de08));
}
}  // namespace n00225e48

// 00225e58-00225e70: gap getters (unwritten before)
namespace n00225e58 {
u32 func_00225e58(u32* p) asm("func_00225e58");
u32 func_00225e58(u32* p) { return p[0]; }
u32 func_00225e60(u32* p) asm("func_00225e60");
u32 func_00225e60(u32* p) { return p[1]; }
u32 func_00225e68(u32* p) asm("func_00225e68");
u32 func_00225e68(u32* p) { return p[2]; }
}  // namespace n00225e58

// 00225e70 (was src/anon/tiny_auto80_solver.cpp)
namespace n00225e70 {
// Sets up a simple heap over a memory area with one 64-byte aligned free block.
/*TARGET 00225e70*/
void func_00225e70(u32 a0, u32 base, u32 size, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_00225e70jjjjjjjj");
void func_00225e70(u32 a0, u32 base, u32 size, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 mask = (u32)-64;
    HeapDesc* h = (HeapDesc*)a0;
    h->base = base;
    u32 start = (base + 63) & mask;
    h->size = size;
    h->head = (HeapBlk*)start;
    ((HeapBlk*)start)->next = 0;
    h->head->prev = 0;
    h->head->used = 0;
    u32 end = (h->base + size) & mask;
    h->head->size = end - (u32)h->head;
}
}  // namespace n00225e70

// 00225eb8 (was src/anon/batch_w85.cpp)
namespace n00225eb8 {
struct Blk225 { Blk225* next; Blk225* prev; u8 used; u32 size; u8 pad[48]; };
struct Heap225 { u8 pad[8]; Blk225* head; };
/*TARGET 00225eb8*/
// first-fit (mode 1: last fit, carved from the top) block allocator
void* sa__EVENT_ALLOC__alloc(Heap225* h, u32 size, s32 mode) asm("sa__EVENT_ALLOC__alloc");
// first-fit (mode 1: last fit, carved from the top) block allocator
void* sa__EVENT_ALLOC__alloc(Heap225* h, u32 size, s32 mode) {
    Blk225* b;
    Blk225* best = 0;
    Blk225* nb;
    Blk225* nx;
    u32 rem;
    size += 63;
    size &= ~63;
    size += 64;
    for (b = h->head; b; b = b->next) {
        if (b->used) continue;
        if (size < b->size) {
            best = b;
            if (mode != 1) break;
        }
    }
    if (!best) return 0;
    rem = best->size - size;
    if (rem >= 128) {
        if (mode != 1) {
            nb = (Blk225*)((u8*)best + size);
            nx = best->next;
            nb->size = rem;
            nb->next = nx;
            nb->prev = best;
            nb->used = 0;
            if (nx) nx->prev = nb;
            best->next = nb;
            best->used = 1;
            best->size = size;
        } else {
            Blk225* old = best;
            nx = best->next;
            best = (Blk225*)((u8*)best + rem);
            best->used = mode;
            best->size = size;
            best->next = nx;
            best->prev = old;
            if (nx) nx->prev = best;
            old->size = rem;
            old->used = 0;
            old->next = best;
        }
    } else {
        best->used = 1;
    }
    return best + 1;
}
}  // namespace n00225eb8

// 00225fa0 (was src/anon/batch_w1552.cpp)
namespace n00225fa0 {
// 00198040: moved to src/anon/unit_00197fe0.cpp

/* heap block free + coalesce with free neighbours */
struct Blk_225fa0 { Blk_225fa0* next; Blk_225fa0* prev; u8 used; u8 pad[3]; s32 size; };
// Frees a block in the event heap and merges it with free neighbours.
/*TARGET 00225fa0*/
void event_heap_free(void* a0, void* p) asm("event_heap_free");
void event_heap_free(void* a0, void* p) {
    Blk_225fa0* b = (Blk_225fa0*)((u8*)p - 0x40);
    b->used = 0;
    Blk_225fa0* lo = b;
    while (lo->prev && !lo->prev->used) lo = lo->prev;
    Blk_225fa0* hi = b;
    while (hi->next && !hi->next->used) hi = hi->next;
    Blk_225fa0* n = hi->next;
    if (n) n->prev = lo;
    lo->next = n;
    lo->size = (u8*)hi + hi->size - (u8*)lo;
}
}  // namespace n00225fa0

// 00226030 (was src/anon/tiny_auto80_queue.cpp)
namespace n00226030 {
// File read done callback: marks the event read buffer as loaded (state 3) if one exists.
/*TARGET 00226030*/
void read_wk_loaded_cb(u32 a0, u32 a1, u8* a2) asm("_Z17read_wk_loaded_cbjjPh");
void read_wk_loaded_cb(u32 a0, u32 a1, u8* readWk) {
    (void)a0;
    (void)a1;
    if (sa_read_wk != 0) {
        ((ReadWk*)readWk)->state = 3;
    }
}
}  // namespace n00226030

// 00226050 (was src/anon/batch_w11.cpp)
namespace n00226050 {
extern u32 sa_event_jump_list[64] asm("sa_event_jump_list");
// Adds a value to the first free slot of the 64-entry event jump list.
/*TARGET 00226050*/
void event_jump_list_add(u32 v) asm("event_jump_list_add");
void event_jump_list_add(u32 v) {
    s32 i;
    for (i = 0; i < 64; i++) {
        if (sa_event_jump_list[i] == 0) break;
    }
    sa_event_jump_list[i] = v;
}
}  // namespace n00226050

// 00226090 (was src/anon/batch_w1966.cpp)
namespace n00226090 {
struct W1966Hdr {
    s16 f0, f2;
    s16 count;
    s16 start;
    s16 end;
    s16 fa;
};
struct W1966Cmd {
    u16 op;
    s16 size;
    s16 a4, a6, a8;
};
struct W1966CmdU {
    u16 op;
    u16 size;
    s16 a4, a6, a8;
};
extern s32 D_0035daf0 asm("D_0035daf0");
extern u32 D_0035dd04 asm("D_0035dd04");
extern W1966Hdr* sa_event_jump_list[64] asm("sa_event_jump_list");
extern s32 sa_event_frame asm("sa_event_frame");
extern s32 sa_event_end_frame asm("sa_event_end_frame");
extern u32 D_0035de60 asm("D_0035de60");
void func_00170888(s32) asm("func_00170888");
void sa__EVENT__readNextMapFile(void) asm("sa__EVENT__readNextMapFile");
void sa__EVENT__layout_read_set(void*) asm("sa__EVENT__layout_read_set");
void sa__EVENT__effect_read_set(void*, s32) asm("sa__EVENT__effect_read_set");
void sa__EVENT__chara_read_set(void*, s32, s32) asm("sa__EVENT__chara_read_set");
void sa__EVENT__audio_read_set(void*, s32) asm("sa__EVENT__audio_read_set");
void sa__EVENT__motion_read_set(void*, s32, s32, s32, s32) asm("sa__EVENT__motion_read_set");
// Per-frame read control for event (cutscene) files: sets up reads of motion, audio,
// character, effect and layout data and then the next map file.
/*TARGET 00226090*/
void sa__EVENT__read_ctrl(void) asm("sa__EVENT__read_ctrl");
void sa__EVENT__read_ctrl(void) {
    W1966Hdr* h;
    W1966Cmd* c;
    s32 i, n, odd;
    u32 next;
    if (D_0035dd04 >= 64) return;
    h = sa_event_jump_list[D_0035dd04];
    if (h != 0) {
    if (sa_event_frame < h->start) return;
    if (h->end < sa_event_frame) return;
    n = h->count;
    odd = D_0035dd04 & 1;
    c = (W1966Cmd*)(h + 1);
    for (i = 0; i < n; i++) {
        switch ((s32)(u16)(c->op - 37)) {
        case 0:
            sa__EVENT__motion_read_set((u8*)c + 10, odd, c->a4, c->a6, c->a8);
            c = (W1966Cmd*)((u8*)c + c->size);
            break;
        case 1:
            sa__EVENT__audio_read_set((u8*)c + 4, odd);
            c = (W1966Cmd*)((u8*)c + c->size);
            break;
        case 19:
            sa__EVENT__chara_read_set((u8*)c + 8, c->a4, c->a6);
            c = (W1966Cmd*)((u8*)c + c->size);
            break;
        case 20:
            sa__EVENT__effect_read_set((u8*)c + 6, c->a4);
            c = (W1966Cmd*)((u8*)c + ((W1966CmdU*)c)->size);
            break;
        case 25:
            sa__EVENT__layout_read_set((u8*)c + 4);
            c = (W1966Cmd*)((u8*)c + ((W1966CmdU*)c)->size);
            break;
        }
    }
    D_0035daf0 = sa_event_jump_list[D_0035dd04]->end - 1;
    if (D_0035daf0 < 0) D_0035daf0 = sa_event_end_frame;
    next = D_0035dd04 + 1;
    D_0035dd04 = next;
    D_0035de60 = next;
    if (next != 1) func_00170888(0);
    } else {
        sa__EVENT__readNextMapFile();
    }
}
}  // namespace n00226090

// 00226268 (was src/anon/perm_00226268.cpp)
namespace n00226268 {
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef struct Area
{
  u8 world;
  u8 area;
  u8 entrance;
  u8 pad3;
  u16 layout;
  u16 event;
  u16 btl;
} Area;
extern Area area_current asm("area_current");
extern s32 D_0035de58 asm("D_0035de58");
u32 func_00225a30(void) asm("func_00225a30");
u32 func_00228378(void) asm("func_00228378");
s32 func_002ef7b8(void) asm("func_002ef7b8");
s32 YS__EVENT__GetJumpArea(Area *) asm("YS__EVENT__GetJumpArea");
s32 func_001051a0(Area *, Area *) asm("func_001051a0");
void YS__FILE__Init(u32) asm("YS__FILE__Init");
s32 YS__CACHE_BUFF__GetFreeSize(void) asm("YS__CACHE_BUFF__GetFreeSize");
void func_00149370(Area *, char *) asm("func_00149370");
s32 func_001688c8(const char *) asm("func_001688c8");
void func_00170518(const char *, s32, u32) asm("func_00170518");
void func_00170888(void *) asm("func_00170888");
const char *YS__MESSAGE__GetFilename(u32) asm("YS__MESSAGE__GetFilename");
void func_00192260(u32, s32) asm("func_00192260");
// Starts reading the files for the next map after an event: the area to jump
// to, its message file and cache buffer space.
/*TARGET 00226268*/
void sa__EVENT__readNextMapFile(void) asm("sa__EVENT__readNextMapFile");
void sa__EVENT__readNextMapFile(void)
{
  Area area;
  unsigned char new_var;
  char name[48];
  s32 avail;
  s32 need;
  s32 st;
  if (func_00225a30())
  {
    return;
  }
  st = D_0035de58;
  if (st == 2)
  {
    return;
  }
  if (st == 0)
  {
    st = 2;
  }
  D_0035de58 = st;
  if (!func_00228378())
  {
    return;
  }
  if (func_002ef7b8())
  {
    return;
  }
  {
    u32 v = 0xffff;
    area.world = v;
    area.area = v;
    area.entrance = v;
    area.layout = v;
    area.event = v;
    area.btl = v;
  }
  if (!YS__EVENT__GetJumpArea(&area))
  {
    return;
  }
  if (func_001051a0(&area_current, &area))
  {
    return;
  }
  if (D_0035de58 != 1)
  {
    if (new_var = area_current.world != area.world)
    {
      YS__FILE__Init(area.world);
      D_0035de58 = 1;
      return;
    }
  }
  D_0035de58 = 2;
  avail = YS__CACHE_BUFF__GetFreeSize();
  func_00149370(&area, name);
  need = (func_001688c8(name) + 0x7ff) & (~0x7ff);
  if (avail < need)
  {
    return;
  }
  func_00170518(name, -200, 0);
  if (area_current.world != area.world)
  {
    avail -= need;
    if (avail >= ((func_001688c8(YS__MESSAGE__GetFilename(area.world)) + 0x7ff) & (~0x7ff)))
    {
      func_00192260(area.world, -200);
    }
  }
  func_00170888(0);
}
}  // namespace n00226268

// 002263f0 (was src/anon/auto80_199_queue.cpp)
namespace n002263f0 {
// Steps through the current event's jump table (skip points): once the event frame has reached the
// current entry's end, writes that end to `a0` and end - 1 to `a1`, moves to the next entry and
// returns 1. Otherwise writes the current frame to `a0` (if there is an entry) and returns 0.
/*TARGET 002263f0*/
u32 sa__EVENT__next_jump_point(u32 a0, u32 a1) asm("_Z26sa__EVENT__next_jump_pointjj");
u32 sa__EVENT__next_jump_point(u32 a0, u32 a1) {
    u32 t4;
    s32 end;
    u32 t7;
    u32 p;
    s32 n;

    t4 = sa_event_jump_list[D_0035de60];

    if (t4 == 0) {
        goto FAIL;
    }

    end = ((n00226090::W1966Hdr*)t4)->end;
    t7 = D_0035de5c;
    if ((s32)t7 < end) {
        goto STORE_FAIL;
    }

    *(u32*)a0 = (u32)end;

    p = sa_event_jump_list[D_0035de60];

    n = ((n00226090::W1966Hdr*)p)->end;
    n = n - 1;
    *(u32*)a1 = (u32)n;

    D_0035de60 = D_0035de60 + 1;
    return 1;

STORE_FAIL:
    *(u32*)a0 = t7;
FAIL:
    return 0;
}
}  // namespace n002263f0

// 00226468: gap (unwritten before)
namespace n00226468 {
extern u8 sa_event_read_heap[] asm("sa_event_read_heap");
u8* func_00226468(void) asm("func_00226468");
u8* func_00226468(void) { return sa_event_read_heap; }
}  // namespace n00226468

// 00226478 (was src/anon/batch_wcx2.cpp)
namespace n00226478 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct HeapE;
void* operator new[](unsigned int, HeapE*) asm("func_001063f0");
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));
struct VA14 {
    f32 x, y, z, w;
    VA14& operator=(const VA14& s) { if (this != &s) QCOPY(this, &s); return *this; }
} __attribute__((aligned(16)));
static inline VA14 operator-(const VecD& a, const VecD& b)
{
    VA14 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                 : : "r"(&a), "r"(&b), "r"(&r) : "memory");
    return r;
}
// 0x002c40d8: definition moved into src/anon/unit_002c3c90.cpp

// ---- 00226478
HeapE* GetAllocatorE(void) asm("_ZN4AREA12GetAllocatorEv");
void* AllocE(u32 n) asm("_ZN4AREA5AllocEj");
void PaxCtorE(void* p) asm("_ZN3ryj3PAXC1Ev");
void EvAllocInitE(void* self, void* buf, s32 n) asm("_ZN2sa11EVENT_ALLOC4initEPvi");
void* YS__CACHE_BUFF__FixAlloc(s32 n) asm("YS__CACHE_BUFF__FixAlloc");
// alloc_align128
void LIGHTSET__init(void* p) asm("LIGHTSET__init");
struct PoolA { u32 v; PoolA() { v = 0; } };
struct PoolB { s32 id; u32 v; PoolB() { id = -1; } };
struct PoolC { u32 a, b; PoolC() { a = 0; b = 0; } };
struct PoolD { u32 a, b, c; PoolD() { a = 0; b = 0; c = 0; } };
struct PoolE {
    u32 f0; s32 f4; u8 pad8[8]; u8 pax[32]; s16 f48; s16 pad50;
    PoolE() { PaxCtorE(pax); f4 = -1; f48 = -1; }
    ~PoolE() {}
    static void* operator new[](unsigned int n) { return AllocE(n); }
};
struct PoolF {
    s32 f0; u32 f4; u8 f8; u8 pad9[7]; s32 f16; u32 f20; u32 f24; u32 f28; u8 f32; u8 pad33[15]; u8 f48; u8 pad49[35];
    PoolF() { f16 = -1; f0 = -1; f4 = 0; f20 = 0; f28 = 0; f8 = 0; f32 = 0; f48 = 0; }
    static void* operator new[](unsigned int n) { return AllocE(n); }
};
struct PoolG {
    s32 f0; s32 f4; u32 f8; u8 pad[52];
    PoolG() { f0 = -1; f4 = -1; f8 = 0; }
    ~PoolG() {}
    static void* operator new[](unsigned int n) { return AllocE(n); }
} __attribute__((aligned(16)));
struct PoolH {
    s32 f0; s32 f4; u32 f8; u8 pad[10]; u8 f22; u8 f23; u8 pad2[16];
    PoolH() { f0 = -1; f4 = -1; f8 = 0; f22 = 0; f23 = 0; }
    static void* operator new[](unsigned int n) { return AllocE(n); }
};
struct PoolI {
    u8 d[112];
    PoolI() { LIGHTSET__init(this); }
    ~PoolI() {}
} __attribute__((aligned(16)));
extern PoolA* D_0035dce0 asm("D_0035dce0");
extern PoolB* sa_event_camera_wk asm("sa_event_camera_wk");
extern PoolC* D_0035dce8 asm("D_0035dce8");
extern PoolD* sa_event_spline_wk asm("sa_event_spline_wk");
extern u8 sa_event_read_heap[] asm("sa_event_read_heap");
extern void* sa_event_heap_buf asm("sa_event_heap_buf");
extern s32 sa_event_heap_size asm("sa_event_heap_size");
extern PoolF* sa_event_read_wk asm("sa_event_read_wk");
extern PoolE* sa_event_effect_wk asm("sa_event_effect_wk");
extern PoolG* sa_event_motion_ctrl_wk asm("sa_event_motion_ctrl_wk");
extern PoolH* sa_event_entry_pool asm("sa_event_entry_pool");
extern PoolI* sa_event_idx_data asm("sa_event_idx_data");
/*TARGET 00226478*/
// Allocate and construct the event/effect object pools.
void sa__EVENT__fixAlloc(void) asm("sa__EVENT__fixAlloc");
// Allocate and construct the event/effect object pools.
void sa__EVENT__fixAlloc(void) {
    HeapE* heap = GetAllocatorE();
    if (!D_0035dce0) D_0035dce0 = new (heap) PoolA[128];
    if (!sa_event_camera_wk) sa_event_camera_wk = new (heap) PoolB[128];
    if (!D_0035dce8) D_0035dce8 = new (heap) PoolC[64];
    if (!sa_event_spline_wk) sa_event_spline_wk = new (heap) PoolD[64];
    if (!sa_event_heap_size) {
        sa_event_heap_buf = 0;
        sa_event_effect_wk = 0;
        sa_event_read_wk = 0;
        sa_event_motion_ctrl_wk = 0;
        sa_event_entry_pool = 0;
        sa_event_idx_data = 0;
        return;
    }
    void* buf = YS__CACHE_BUFF__FixAlloc(sa_event_heap_size);  // alloc_align128
    EvAllocInitE(sa_event_read_heap, buf, sa_event_heap_size);
    sa_event_heap_buf = buf;
    sa_event_effect_wk = new PoolE[96];
    sa_event_read_wk = new PoolF[128];
    sa_event_motion_ctrl_wk = new PoolG[64];
    sa_event_entry_pool = new PoolH[96];
    sa_event_idx_data = new (heap) PoolI[96];
}
}  // namespace n00226478

// 002267a0 (was src/anon/batch_w112.cpp)
namespace n002267a0 {
void func_002255f0(void) asm("func_002255f0");
void func_00106450(void*) asm("func_00106450");
void func_00105110(void*) asm("func_00105110");
void func_001ddd88(void*) asm("func_001ddd88");
void func_00170c00(void*) asm("func_00170c00");
struct E52 {
    u8 a[16];
    u8 b[36];
    ~E52() { func_001ddd88(b); }
    static void operator delete[](void*) asm("func_00105110");
};
struct E64 {
    u8 d[64];
    ~E64() {}
    static void operator delete[](void*) asm("func_00105110");
} __attribute__((aligned(16)));
struct E112 {
    u8 d[112];
    ~E112() {}
    static void operator delete[](void*) asm("func_00106450");
} __attribute__((aligned(16)));
extern void* D_0035dce0 asm("D_0035dce0");
extern void* sa_event_camera_wk asm("sa_event_camera_wk");
extern void* D_0035dce8 asm("D_0035dce8");
extern void* sa_event_spline_wk asm("sa_event_spline_wk");
extern void* sa_event_read_wk asm("sa_event_read_wk");
extern E52* sa_event_effect_wk asm("sa_event_effect_wk");
extern E64* sa_event_motion_ctrl_wk asm("sa_event_motion_ctrl_wk");
extern void* sa_event_entry_pool asm("sa_event_entry_pool");
extern E112* sa_event_idx_data asm("sa_event_idx_data");
extern void* sa_event_heap_buf asm("sa_event_heap_buf");
/*TARGET 002267a0*/
// Frees all of this module's buffers.
void sa__EVENT__fixFree(void) asm("sa__EVENT__fixFree");
// Frees all of this module's buffers.
void sa__EVENT__fixFree(void) {
    func_002255f0();
    if (D_0035dce0) { func_00106450(D_0035dce0); D_0035dce0 = 0; }
    if (sa_event_camera_wk) { func_00106450(sa_event_camera_wk); sa_event_camera_wk = 0; }
    if (D_0035dce8) { func_00106450(D_0035dce8); D_0035dce8 = 0; }
    if (sa_event_spline_wk) { func_00106450(sa_event_spline_wk); sa_event_spline_wk = 0; }
    if (sa_event_effect_wk) { delete[] sa_event_effect_wk; sa_event_effect_wk = 0; }
    if (sa_event_read_wk) { func_00105110(sa_event_read_wk); sa_event_read_wk = 0; }
    if (sa_event_motion_ctrl_wk) { delete[] sa_event_motion_ctrl_wk; sa_event_motion_ctrl_wk = 0; }
    if (sa_event_entry_pool) { func_00105110(sa_event_entry_pool); sa_event_entry_pool = 0; }
    if (sa_event_idx_data) { delete[] sa_event_idx_data; sa_event_idx_data = 0; }
    if (sa_event_heap_buf) { func_00170c00(sa_event_heap_buf); sa_event_heap_buf = 0; }
}
}  // namespace n002267a0

// 00226968 (was src/anon/tiny.cpp)
namespace n00226968 {
/*TARGET 00226968*/
void func_00226968(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_00226968jjjj");
void func_00226968(u32 a0, u32 a1, u32 a2, u32 a3) {
    *(u32*)((u32)&D_0035de18) = (u32)0;
}
}  // namespace n00226968

// 00226978 (was src/anon/batch_w77.cpp)
namespace n00226978 {
extern u8 D_0035de14 asm("D_0035de14");
extern u8 D_0035de15 asm("D_0035de15");
extern u32 D_0035de80 asm("D_0035de80");
extern u32 sa_event_mission_effect_pax asm("sa_event_mission_effect_pax");
extern u32 sa_event_mission_effect asm("sa_event_mission_effect");
extern u8 sa_event_end_request asm("sa_event_end_request");
extern u32 sa_event_state asm("sa_event_state");
extern u32 sa_event_heap_buf asm("sa_event_heap_buf");
extern u32 sa_event_heap_size asm("sa_event_heap_size");
extern u32 sa_event_file_thread asm("sa_event_file_thread");
extern u32 sa_event_ctrl_thread asm("sa_event_ctrl_thread");
extern u32 D_0035de38 asm("D_0035de38");
extern u32 sa_event_task_mgr asm("sa_event_task_mgr");
struct St { u32 a, b, c, d, e, f; f32 g; u32 h, i, j; };
extern St sa_event_camera asm("sa_event_camera");
extern u8 D_0035de44 asm("D_0035de44");
extern f32 D_0035de48 asm("D_0035de48");
extern u32 D_0035de40 asm("D_0035de40");
void func_00227108(s32) asm("func_00227108");
void func_00226968(void) asm("func_00226968");
void sa__EVENT__reset_read_wait(s32) asm("sa__EVENT__reset_read_wait");
void zero_global_block(void) asm("zero_global_block");
void clear_and_call(void) asm("clear_and_call");
void sa__EVENT__Init(void) asm("sa__EVENT__Init");
// Boot-time setup of the event (cutscene) player: clears its global blocks and read wait
// state, then runs the normal init.
/*TARGET 00226978*/
void sa__EVENT__BootInit(void) asm("sa__EVENT__BootInit");
void sa__EVENT__BootInit(void)
{
    func_00227108(0);
    func_00226968();
    D_0035de14 = 0;
    D_0035de15 = 0;
    D_0035de80 = 0;
    sa_event_mission_effect_pax = 0;
    sa_event_mission_effect = 0;
    sa_event_end_request = 0;
    sa_event_state = 0;
    sa_event_heap_buf = 0;
    sa_event_heap_size = 0;
    sa_event_file_thread = 0;
    sa_event_ctrl_thread = 0;
    D_0035de38 = 0;
    sa_event_task_mgr = 0;
    sa__EVENT__reset_read_wait(0);
    sa_event_camera.a = 0;
    sa_event_camera.b = 0;
    sa_event_camera.c = 0;
    sa_event_camera.d = 0;
    sa_event_camera.e = 0;
    sa_event_camera.f = 0;
    sa_event_camera.g = 1.0f;
    sa_event_camera.h = 0;
    sa_event_camera.i = 0;
    sa_event_camera.j = 0;
    D_0035de40 = 0;
    D_0035de44 = 0;
    D_0035de48 = 1.0f;
    zero_global_block();
    clear_and_call();
    sa__EVENT__Init();
}
}  // namespace n00226978

// 00226a70 (was src/anon/misc_2.cpp)
namespace n00226a70 {
/*TARGET 00226a70*/
void func_00226a70(void* self) asm("_Z13func_00226a70Pv");
void func_00226a70(void* self) {}
}  // namespace n00226a70

// 00226a78 (was src/anon/batch_w18.cpp)
namespace n00226a78 {
// 0x001e6c00: definition moved into src/anon/unit_001e0cb8.cpp

extern u32 sa_event_state asm("sa_event_state");
extern u8 D_0035de27 asm("D_0035de27");
extern u32 sa_event_file_thread asm("sa_event_file_thread");
extern u32 sa_event_ctrl_thread asm("sa_event_ctrl_thread");
extern u32 D_0035de38 asm("D_0035de38");
extern u32 sa_event_task_mgr asm("sa_event_task_mgr");
// Clears the event state for a new area.
/*TARGET 00226a78*/
void sa__EVENT__clear_area_state(void) asm("sa__EVENT__clear_area_state");
void sa__EVENT__clear_area_state(void) {
    sa_event_state = 0;
    D_0035de27 = 0;
    sa_event_file_thread = 0;
    sa_event_ctrl_thread = 0;
    D_0035de38 = 0;
    sa_event_task_mgr = 0;
}
}  // namespace n00226a78

// 00226ab0: gap (unwritten before)
namespace n00226ab0 {
extern u32 sa_event_state asm("sa_event_state");
u32 func_00226ab0(void) asm("func_00226ab0");
u32 func_00226ab0(void) { return sa_event_state; }
}  // namespace n00226ab0

// 00226ac0 (was src/anon/batch_w94.cpp)
namespace n00226ac0 {
s32 func_00197920(void) asm("func_00197920");
void event_end_now(void) asm("event_end_now");
void sa__EVENT__event_init(s32) asm("sa__EVENT__event_init");
void sa__EVENT__set_project_name(u32) asm("sa__EVENT__set_project_name");
void sa__EVENT__event_task_create(s32) asm("sa__EVENT__event_task_create");
void event_set_state_ready(void) asm("event_set_state_ready");
extern u32 D_0035de8c asm("D_0035de8c");
extern u32 D_0035de18 asm("D_0035de18");
extern u32 D_0035de80 asm("D_0035de80");
extern u32 sa_event_countdown_mode asm("sa_event_countdown_mode");
extern u32 sa_event_round_number asm("sa_event_round_number");
extern u32 sa_event_mission_effect_pax asm("sa_event_mission_effect_pax");
extern u8 D_0035de14 asm("D_0035de14");
extern f32 D_0035de48 asm("D_0035de48");
extern u32 sa_event_mission_effect asm("sa_event_mission_effect");
extern u8 D_0035de15 asm("D_0035de15");
extern u8 sa_event_end_request asm("sa_event_end_request");
extern u8 D_0035de44 asm("D_0035de44");
// Starts running event `a` with the given callback and settings (countdown mode, round
// number, mission effect): ends a running event first, resets state, inits, sets the
// project name and creates the event task.
/*TARGET 00226ac0*/
s32 sa__EVENT__event_run(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g) asm("sa__EVENT__event_run");
s32 sa__EVENT__event_run(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g) {
    if (func_00197920()) event_end_now();
    D_0035de8c = e;
    D_0035de18 = b;
    D_0035de80 = c;
    sa_event_countdown_mode = f;
    sa_event_round_number = g;
    sa_event_mission_effect_pax = d;
    D_0035de14 = 0;
    D_0035de48 = 1.0f;
    D_0035de15 = 0;
    sa_event_mission_effect = 0;
    D_0035de44 = 0;
    sa_event_end_request = 0;
    sa__EVENT__event_init(0);
    sa__EVENT__set_project_name(a);
    sa__EVENT__event_task_create(1);
    event_set_state_ready();
    return 0;
}
}  // namespace n00226ac0

// 00226bd0 (was src/anon/batch_w97.cpp)
namespace n00226bd0 {
// 0x001d4180: definition moved into src/anon/unit_001d3c08.cpp

// ---- 00226bd0
extern u8 D_0035de55 asm("D_0035de55");
extern u8 sa_event_end_request asm("sa_event_end_request");
void dk__EventCamera__end(u8) asm("dk__EventCamera__end");
s32 sa__EVENT__isWide(void) asm("sa__EVENT__isWide");
u32 get_data_359840(void) asm("get_data_359840");
// get_data_359840
u32 get_data_359950(void) asm("get_data_359950");
// get_data_359950
void dk__Fade__fadeIn(u32, s32, s32) asm("dk__Fade__fadeIn");
s32 kn__getCameraMulti(void) asm("kn__getCameraMulti");
void dk__Camera__createSingleCameraTask(void) asm("dk__Camera__createSingleCameraTask");
void task_kill_group5(void) asm("task_kill_group5");
void SOUND__muteBgSeOff(void) asm("SOUND__muteBgSeOff");
s32 sa__EVENT__isSecretMovie(void) asm("sa__EVENT__isSecretMovie");
void SOUND__silentBgSeOff(void) asm("SOUND__silentBgSeOff");
void func_00224b08(u32) asm("func_00224b08");
s32 sa__EVENT__leaveAllObj(void) asm("sa__EVENT__leaveAllObj");
void func_00102448(u32, s32) asm("func_00102448");
s32 YS__TREASURE__IsInfoEmpty(void) asm("YS__TREASURE__IsInfoEmpty");
// compare_two_globals
u32 YS__TREASURE__GetInfoNum(void) asm("YS__TREASURE__GetInfoNum");
// mod8_of_difference
void func_001382b8(u32) asm("func_001382b8");
void func_001978f0(f32) asm("func_001978f0");
void sa__EVENT__event_end_sub(u32 a0, u32, u32, u32) asm("_Z24sa__EVENT__event_end_subjjjj");
// Ends an event (cutscene): stops the event camera, fades in the wide-screen bars,
// returns to a single camera, unmutes sounds, removes the event actors, shows a pending
// treasure info and resets the time scale.
/*TARGET 00226bd0*/
void sa__EVENT__event_end_sub(u32 a0, u32, u32, u32) asm("_Z24sa__EVENT__event_end_subjjjj");
void sa__EVENT__event_end_sub(u32 a0, u32, u32, u32) {
    if (D_0035de55 == 1) dk__EventCamera__end(sa_event_end_request);
    if (sa__EVENT__isWide()) {
        dk__Fade__fadeIn(get_data_359840(), 15, 0);
        dk__Fade__fadeIn(get_data_359950(), 15, 0);
    }
    if (kn__getCameraMulti() == 1) {
        dk__Camera__createSingleCameraTask();
        task_kill_group5();
    }
    SOUND__muteBgSeOff();
    if (!sa__EVENT__isSecretMovie()) SOUND__silentBgSeOff();
    func_00224b08(a0);
    if (sa__EVENT__leaveAllObj()) func_00102448(a0, 1);
    if (!YS__TREASURE__IsInfoEmpty()) {  // compare_two_globals
        func_001382b8(YS__TREASURE__GetInfoNum());
        func_00102448(a0, 0);
    }
    func_001978f0(0.0f);
}
}  // namespace n00226bd0

// 00226ce8 (was src/anon/auto80_199_queue.cpp)
namespace n00226ce8 {
// Finishes an event (cutscene): ends the movie, waits while the cache is flushing (when `a0` is
// set), frees the event heap buffers, runs the last countdown and re-enables map colour changes.
/*TARGET 00226ce8*/
u32 event_end_finish(u32 a0) asm("_Z16event_end_finishj");
u32 event_end_finish(u32 a0) {
    s32 s1;
    u32 v0;

    sa__EVENT__movie_end();
    func_0022bbc8();
    s1 = 0;

    if (a0 != 0) {
LOOP:
        v0 = YS__CACHE_BUFF__IsFlushing();
        if (v0 != 0) {
            goto LOOP_CALL;
        }
        if (func_00225e48(a0) == 0) {
            goto CLEANUP;
        }
        if (s1 != 0) {
            goto CLEANUP;
        }
        func_00102448(a0, 0);
    }

CLEANUP:
    sa__EVENT__event_end_sub(a0);
    event_free_heap_buffers();
    sa__EVENT__last_countdown();
    return dk__Map__changeColorEnable();

LOOP_CALL:
    func_00102448(a0, 0);
    s1 = 1;
    goto LOOP;
}
}  // namespace n00226ce8

// 00226d88 (was src/anon/batch_w5.cpp)
namespace n00226d88 {
void func_0014a4b0(void) asm("func_0014a4b0");
void func_00138480(u32) asm("func_00138480");
/*TARGET 00226d88*/
void sa__EVENT__padDisable(void) asm("sa__EVENT__padDisable");
void sa__EVENT__padDisable(void) {
    func_0014a4b0();
    func_00138480(0);
}
}  // namespace n00226d88

// 00226da8 (was src/anon/tiny_auto80_solver.cpp)
namespace n00226da8 {
u32 dk__SoftReset__enable(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z21dk__SoftReset__enablejjjjjjjj");
void func_001384a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_001384a0jjjjjjjj");
// Clears 2D pause-group bit 0 (unpauses that group) and turns soft reset back on.
/*TARGET 00226da8*/
u32 func_00226da8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_00226da8jjjjjjjj");
u32 func_00226da8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r4 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001384a0)(r4, r5, r6, r7, r8, r9, r10, r11);
    return ((u32(*)())dk__SoftReset__enable)();
}
}  // namespace n00226da8

// 00226dc8 (was src/anon/batch_w56.cpp)
namespace n00226dc8 {
// 00226dc8
extern s32 sa_event_state asm("sa_event_state");
extern u8 D_0035de27 asm("D_0035de27");
void sa__EVENT__padDisable(void) asm("sa__EVENT__padDisable");
void sa__EVENT__audio_free(void) asm("sa__EVENT__audio_free");
void SOUND__destroyEventSe(void) asm("SOUND__destroyEventSe");
s32 func_00228378(void) asm("func_00228378");
void YI__VIBRATION__Stop(s32) asm("YI__VIBRATION__Stop");
u32 sa__EVENT__getEventPriority(void) asm("sa__EVENT__getEventPriority");
// limit_15000_or_25000
void FIELD__CreateThread(s32, u32, void*, s32) asm("FIELD__CreateThread");
void event_end_finish(s32) asm("event_end_finish");
// Starts ending the current event: disables the pad, frees event audio and sound
// effects, and runs the end step in a thread (or right away).
/*TARGET 00226dc8*/
void event_end_begin(void) asm("event_end_begin");
void event_end_begin(void)
{
    if (sa_event_state == 4) return;
    sa_event_state = 4;
    sa__EVENT__padDisable();
    sa__EVENT__audio_free();
    SOUND__destroyEventSe();
    if (func_00228378()) {
        YI__VIBRATION__Stop(0);
        FIELD__CreateThread(1, sa__EVENT__getEventPriority(), (void*)event_end_finish, 4096);
    } else {
        D_0035de27 = 1;
        event_end_finish(0);
    }
}
}  // namespace n00226dc8

// 00226e60 (was src/anon/batch_w12.cpp)
namespace n00226e60 {
s32 func_00197920(void) asm("func_00197920");
void event_end_begin(void) asm("event_end_begin");
extern u8 sa_event_end_request asm("sa_event_end_request");
/*TARGET 00226e60*/
// 0x001e2788: definition moved into src/anon/unit_001e0cb8.cpp

void sa__EVENT__request_end(u8 v) asm("sa__EVENT__request_end");
// 0x001e2788: definition moved into src/anon/unit_001e0cb8.cpp

void sa__EVENT__request_end(u8 v) {
    if (func_00197920()) {
        sa_event_end_request = v;
        event_end_begin();
    }
}
}  // namespace n00226e60

// 00226ea0 (was src/anon/tiny_wrappers_more80_relaxed.cpp)
namespace n00226ea0 {
u32 sa__EVENT__event_end_sub(u32, u32, u32, u32) asm("_Z24sa__EVENT__event_end_subjjjj");
// Ends the event now.
/*TARGET 00226ea0*/
u32 event_end_now(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13event_end_nowjjjj");
u32 event_end_now(u32 a0, u32 a1, u32 a2, u32 a3) {
    sa_g_de27 = (u8)(0x00000000u);
    sa_g_db10 = (u32)(0x00000004u);
    return sa__EVENT__event_end_sub(0x00000000u, a1, a2, a3);
}
}  // namespace n00226ea0

// 00226ed0 (was src/sasa/event.cpp)
namespace sa { // method 00226ed0
// Sets the event read wait time to its default (0x4c4b40).
/*TARGET 00226ed0*/
void EVENT_readWaitInit() asm("_ZN2sa5EVENT12readWaitInitEv");
void EVENT_readWaitInit() {
    u32 r15 = (u32)(0x004cu << 16);
    u32 r14 = (u32)&D_0035daf0;
    r15 = (u32)(r15 | 0x4b40u);
    *(u32*)((u32)r14) = r15;
}
}  // sa

// 00226ee8 (was src/anon/batch_w1732.cpp)
namespace n00226ee8 {
void func_00226ed0(void*) asm("func_00226ed0");
void event_set_target_frame(void*) asm("event_set_target_frame");
extern s32 D_0035de60 asm("D_0035de60");
/*TARGET 00226ee8*/
// 0x00197ac0: definition moved into src/anon/unit_00195d00.cpp

void sa__EVENT__reset_read_wait(void* p) asm("sa__EVENT__reset_read_wait");
// 0x00197ac0: definition moved into src/anon/unit_00195d00.cpp

void sa__EVENT__reset_read_wait(void* p) {
    func_00226ed0(p);
    D_0035de60 = 1;
    event_set_target_frame(p);
}
}  // namespace n00226ee8

// 00226f20 (was src/anon/batch_w1671.cpp)
namespace n00226f20 {
// 0x001d1820: definition moved into src/anon/unit_001d14e0.cpp

extern s32 D_0035de5c asm("D_0035de5c");
extern u8 D_0035de54 asm("D_0035de54");
extern f32 D_0035de1c asm("D_0035de1c");
extern s32 sa_event_frame asm("sa_event_frame");
// Sets the event frame to jump to (0 to clear).
/*TARGET 00226f20*/
void event_set_target_frame(s32 a0) asm("event_set_target_frame");
void event_set_target_frame(s32 a0) {
    D_0035de5c = a0;
    if (a0 == 0) { D_0035de54 = 0; D_0035de1c = 0.0f; sa_event_frame = 0; return; }
    D_0035de54 = 1; D_0035de1c = -2.0f; sa_event_frame = -1;
}
}  // namespace n00226f20

// 00226f78 (was src/anon/auto200_999.cpp)
namespace n00226f78 {
extern u32 D_0035de5c asm("D_0035de5c");
extern u8 D_0035de54 asm("D_0035de54");
/*TARGET 00226f78*/
// 0x001a8ff8: definition moved into src/anon/unit_001a8618.cpp

void sa__EVENT__setJumpMode(u32 a0) asm("_Z22sa__EVENT__setJumpModej");
// 0x001a8ff8: definition moved into src/anon/unit_001a8618.cpp

void sa__EVENT__setJumpMode(u32 a0) {
    D_0035de5c = a0;
    D_0035de54 = 1;
}
}  // namespace n00226f78

// 00226f90 (was src/anon/batch_w5.cpp)
namespace n00226f90 {
struct Tri { u32 a, b, c; };
extern Tri sa_event_command_stream asm("sa_event_command_stream");
// Clears the event command stream state.
/*TARGET 00226f90*/
void zero_global_block(void) asm("zero_global_block");
void zero_global_block(void) {
    sa_event_command_stream.a = 0;
    sa_event_command_stream.b = 0;
    sa_event_command_stream.c = 0;
}
}  // namespace n00226f90

// 00226fa8 (was src/anon/tiny_wrappers_imp.cpp)
namespace n00226fa8 {
u32 event_bgm_volume_reset(u32, u32, u32, u32) asm("_Z22event_bgm_volume_resetjjjj");
// Clears the event BGM flag and resets the BGM volume.
/*TARGET 00226fa8*/
u32 clear_and_call(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z14clear_and_calljjjj");
u32 clear_and_call(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r15 = 0u;
    r15 = (u32)&D_0035de09;
    *(u8*)((u32)r15) = (u8)0u;
    return event_bgm_volume_reset(r4, r5, r6, r7);
}
}  // namespace n00226fa8

// 00226fc8 (was src/anon/batch_wcx.cpp)
namespace n00226fc8 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
extern "C" u8 D_0035de24, D_0035de25, D_0035de56;
extern "C" s32 sa_event_end_frame, D_0035dd04;
extern "C" u32 sa_event_audio_list, sa_event_light_table, D_0035de2c;
extern u32 sa_event_jump_list[64] asm("sa_event_jump_list");
extern V4 D_0035de70 asm("D_0035de70");
void sa__EVENT__initWide(void) asm("sa__EVENT__initWide");
void sa__EVENT__waitSoundOff(void) asm("sa__EVENT__waitSoundOff");
// zero_global_byte_e
void sa__EVENT__waitMessageOff(void) asm("sa__EVENT__waitMessageOff");
void sa__EVENT__initMessage(void) asm("sa__EVENT__initMessage");
// Initialises the event (cutscene) player: wide screen, sound and message waits and the
// message state.
/*TARGET 00226fc8*/
void sa__EVENT__Init(void) asm("sa__EVENT__Init");
void sa__EVENT__Init(void)
{
    D_0035de24 = 0;
    D_0035de25 = 0;
    sa_event_end_frame = -1;
    sa__EVENT__initWide();
    sa__EVENT__waitSoundOff();  // zero_global_byte_e
    sa__EVENT__waitMessageOff();
    sa_event_audio_list = 0;
    sa_event_light_table = 0;
    D_0035de2c = 0;
    D_0035de56 = 0;
    D_0035dd04 = -1;
    u32* w = sa_event_jump_list;
    s32 i = 63;
    do {
        *w = 0;
        i--;
        // R5900 short-loop padding

        w++;
    } while (i >= 0);
    sa__EVENT__initMessage();
    asm volatile("sqc2 $vf0, 0(%0)" : : "r"(&D_0035de70) : "memory");
}
}  // namespace n00226fc8

// 00227078 (was src/anon/batch_w52.cpp)
namespace n00227078 {
extern u8* sa_event_read_wk asm("sa_event_read_wk");
void event_read_wk_free(u8*) asm("event_read_wk_free");
// Cutscene: frees every read buffer that has finished loading.
/*TARGET 00227078*/
void read_wk_free_all_state2(void) asm("read_wk_free_all_state2");
void read_wk_free_all_state2(void) {
    s32 i;
    if (!sa_event_read_wk) return;
    for (i = 0; i < 128; i++) {
        u8* e = (u8*)(i * 84 + (u32)sa_event_read_wk);
        u32 st = ((ReadWk*)e)->state;
        if (st == 0) continue;
        if (st == 2) event_read_wk_free(e);
    }
}
}  // namespace n00227078

// 002270f8: gap (unwritten before)
namespace n002270f8 {
extern u32 D_0035db00_w[] asm("sa_event_read_heap");
u32 func_002270f8(void) asm("func_002270f8");
u32 func_002270f8(void) { return D_0035db00_w[3]; }
}  // namespace n002270f8

// 00227108 (was src/anon/tiny.cpp)
namespace n00227108 {
/*TARGET 00227108*/
void func_00227108(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_00227108jjjj");
void func_00227108(u32 a0, u32 a1, u32 a2, u32 a3) {
    sa_g_db0c = (u32)a0;
}
}  // namespace n00227108

// 00227118 (was src/anon/misc_2.cpp)
namespace n00227118 {
/*TARGET 00227118*/
u8 func_00227118(void* self) asm("_Z13func_00227118Pv");
u8 func_00227118(void* self) { return (u8)(((EvState227118*)self)->field_9); }
}  // namespace n00227118

// 00227120 (was src/anon/tiny.cpp)
namespace n00227120 {
extern u32 D_01dad918 asm("D_01dad918");
/*TARGET 00227120*/
u32 sa__EVENT__getProjectName(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z25sa__EVENT__getProjectNamejjjj");
u32 sa__EVENT__getProjectName(u32 a0, u32 a1, u32 a2, u32 a3) {  // get_data_1dbd8f8
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)&D_01dad918;
}
}  // namespace n00227120

// 00227130 (was src/anon/batch_w84.cpp)
namespace n00227130 {
s32 strlen(const char*) asm("strlen");
// Lazily records the owner, copies the name and sets the size limit.
struct G3 { void* a; s32 b, c; };
extern G3 sa_event_command_stream asm("sa_event_command_stream");
extern u32 sa_event_heap_size asm("sa_event_heap_size");
extern char D_01dad918[] asm("D_01dad918");
void strcpy(char*, const char*) asm("strcpy");
void event_set_musical_mem_size(u32) asm("event_set_musical_mem_size");
// Event command: stores the event project name (keeping the first command pointer) and
// its heap size; a nonzero size is padded by 256 KB, capped at 4 MB, and sets the
// Atlantica musical memory size.
/*TARGET 00227130*/
void sa__EVENT__set_project_name(u8* p) asm("sa__EVENT__set_project_name");
void sa__EVENT__set_project_name(u8* p) {
    if (sa_event_command_stream.a == 0) goto init;
cont:
    for (s32 i = 0; i < 32; i++) D_01dad918[i] = 0;
    strcpy(D_01dad918, ((EvCmdName*)p)->name);
    strlen(D_01dad918);  // strlen
    {
        u32 x = ((EvCmdName*)p)->size;
        sa_event_heap_size = x;
        if (x) {
            s32 y = x + 0x40000;
            if (0x400000 < y) y = 0x400000;
            sa_event_heap_size = y;
            event_set_musical_mem_size(x);
        }
    }
    return;
init:
    sa_event_command_stream.a = p;
    sa_event_command_stream.b = 0;
    sa_event_command_stream.c = 0;
    goto cont;
}
}  // namespace n00227130

// 00227200 (was src/anon/auto80_199_queue.cpp)
namespace n00227200 {
// Event set-up: mutes background sound, inits the camera fade, sets state 1, resets read
// waits and work blocks, inits the event and secret movie, and clears the event flags.
/*TARGET 00227200*/
void sa__EVENT__event_init(u32 a0) asm("_Z21sa__EVENT__event_initj");
void sa__EVENT__event_init(u32 a0) {
    SOUND__muteBgSeOn(a0);
    dk__Camera__crossFadeInit();
    sa_event_state = 1;
    sa__EVENT__reset_read_wait(a0);
    zero_global_block();
    clear_and_call();
    sa__EVENT__Init();
    sa__EVENT__initSecretMovie();
    D_0035de10 = -1;
    sa_event_countdown_pending = 0;
    D_0035de55 = 0;
    D_0035de08 = 0;
    D_0035de58 = 0;
    D_0035de0a = 0;
    sa_event_bin_seq_start_camera = 0;
    D_0035de26 = 0;
}
}  // namespace n00227200

// 002272a8 (was src/anon/tiny.cpp)
namespace n002272a8 {
extern u32 sa_event_state asm("sa_event_state");
/*TARGET 002272a8*/
void event_set_state_ready(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21event_set_state_readyjjjj");
void event_set_state_ready(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    sa_event_state = (u32)((s32)2);
}
}  // namespace n002272a8

// 002272b8 (was src/anon/batch_w2358.cpp)
namespace n002272b8 {
struct Ent { u8* base; s32 ofs; s32 pad; };
struct Cmd { u16 size; s16 type; };
extern u8 D_0035de44 asm("D_0035de44");
extern s32 sa_event_state asm("sa_event_state");
extern u8 D_0035de24 asm("D_0035de24");
extern s32 D_0035de40 asm("D_0035de40");
extern u8 D_0035de55 asm("D_0035de55");
extern u8 D_0035de56 asm("D_0035de56");
extern Ent sa_event_command_stream[] asm("sa_event_command_stream");
void func_00102448(void*, s32) asm("func_00102448");
s32 YS__EVENT__CanStart(void) asm("YS__EVENT__CanStart");
void YS__EVENT__StartMainEvent(f32) asm("YS__EVENT__StartMainEvent");
void dk__Obj2D__leaveGroup(s32) asm("dk__Obj2D__leaveGroup");
s32 func_00228378(void) asm("func_00228378");
void dk__Map__changeColorDisable(void) asm("dk__Map__changeColorDisable");
void* func_0014ac08(void) asm("func_0014ac08");
void* func_0014abd8(void) asm("func_0014abd8");
void dk__Fade__fadeIn(void*, s32, s32) asm("dk__Fade__fadeIn");
void func_0015cdb0(void) asm("func_0015cdb0");
void sa__EVENT__set_bin_seq_posi(Cmd*, void*) asm("sa__EVENT__set_bin_seq_posi");
void sa__EVENT__set_camera_seq(Cmd*) asm("sa__EVENT__set_camera_seq");
void sa__EVENT__set_effect_seq(Cmd*, void*) asm("sa__EVENT__set_effect_seq");
void sa__EVENT__set_attach_seq(Cmd*, void*) asm("sa__EVENT__set_attach_seq");
void sa__EVENT__set_kage_seq(Cmd*, void*) asm("sa__EVENT__set_kage_seq");
void sa__EVENT__set_bgcol_seq(Cmd*, void*) asm("sa__EVENT__set_bgcol_seq");
void sa__EVENT__set_part_seq(Cmd*, void*) asm("sa__EVENT__set_part_seq");
void sa__EVENT__set_alpha_seq(Cmd*, void*) asm("sa__EVENT__set_alpha_seq");
void sa__EVENT__set_bin_seq_fade(Cmd*, void*) asm("sa__EVENT__set_bin_seq_fade");
void sa__EVENT__set_bin_seq_mes(Cmd*, void*) asm("sa__EVENT__set_bin_seq_mes");
void sa__EVENT__set_bin_bg_grupe(Cmd*, void*) asm("sa__EVENT__set_bin_bg_grupe");
void sa__EVENT__set_bin_seq_blur(Cmd*, void*) asm("sa__EVENT__set_bin_seq_blur");
void sa__EVENT__set_bin_seq_focus(Cmd*, void*) asm("sa__EVENT__set_bin_seq_focus");
void func_0022f280(Cmd*, void*) asm("func_0022f280");
void sa__EVENT__set_bin_seq_mem(Cmd*, void*) asm("sa__EVENT__set_bin_seq_mem");
void sa__EVENT__set_bin_seq_crossfade(Cmd*, void*) asm("sa__EVENT__set_bin_seq_crossfade");
void sa__EVENT__set_ik_seq(Cmd*, void*) asm("sa__EVENT__set_ik_seq");
void sa__EVENT__set_bin_spline_seq(Cmd*) asm("sa__EVENT__set_bin_spline_seq");
void func_0022d3c8(Cmd*, void*) asm("func_0022d3c8");
void func_0022e5f8(Cmd*, void*) asm("func_0022e5f8");
void sa__EVENT__set_bin_wide(Cmd*, void*) asm("sa__EVENT__set_bin_wide");
void sa__EVENT__set_bin_shake(Cmd*, void*) asm("sa__EVENT__set_bin_shake");
void sa__EVENT__set_scale_seq(Cmd*, void*) asm("sa__EVENT__set_scale_seq");
void sa__EVENT__set_turn_seq(Cmd*, void*) asm("sa__EVENT__set_turn_seq");
void sa__EVENT__set_se_seq(Cmd*, void*) asm("sa__EVENT__set_se_seq");
void sa__EVENT__set_seq_blend_motion(Cmd*, void*) asm("sa__EVENT__set_seq_blend_motion");
void sa__EVENT__set_bin_seq_wait_message(Cmd*, void*) asm("sa__EVENT__set_bin_seq_wait_message");
void sa__EVENT__set_bgm_seq(Cmd*, void*) asm("sa__EVENT__set_bgm_seq");
void sa__EVENT__set_bgm_send(Cmd*, void*) asm("sa__EVENT__set_bgm_send");
void sa__EVENT__set_bin_seq_objcamera(Cmd*, void*) asm("sa__EVENT__set_bin_seq_objcamera");
void sa__EVENT__set_bin_musical_target(Cmd*, void*) asm("sa__EVENT__set_bin_musical_target");
void sa__EVENT__set_bin_musical_scene(Cmd*, void*) asm("sa__EVENT__set_bin_musical_scene");
void sa__EVENT__set_bin_vib_data(Cmd*, void*) asm("sa__EVENT__set_bin_vib_data");
void sa__EVENT__set_lookat_seq(Cmd*, void*) asm("sa__EVENT__set_lookat_seq");
void sa__EVENT__set_shadow_alpha_seq(Cmd*, void*) asm("sa__EVENT__set_shadow_alpha_seq");
void sa__EVENT__set_mirror_seq(Cmd*, void*) asm("sa__EVENT__set_mirror_seq");
void func_0022c998(Cmd*, void*) asm("func_0022c998");
void sa__EVENT__set_bin_seq_mission_effect(Cmd*, void*) asm("sa__EVENT__set_bin_seq_mission_effect");
void sa__EVENT__set_bin_seq_layout_noname(Cmd*, void*) asm("sa__EVENT__set_bin_seq_layout_noname");
void sa__EVENT__set_bin_effect_delete(Cmd*, void*) asm("sa__EVENT__set_bin_effect_delete");
void func_0022d598(Cmd*, void*) asm("func_0022d598");
void sa__EVENT__set_bin_seq_obj_pause(Cmd*, void*) asm("sa__EVENT__set_bin_seq_obj_pause");
void sa__EVENT__set_bin_seq_bgse(Cmd*, void*) asm("sa__EVENT__set_bin_seq_bgse");
void sa__EVENT__set_bin_seq_glow(Cmd*, void*) asm("sa__EVENT__set_bin_seq_glow");
void sa__EVENT__set_bin_seq_movie(Cmd*, void*) asm("sa__EVENT__set_bin_seq_movie");
void sa__EVENT__set_seq_save_point(Cmd*, void*) asm("sa__EVENT__set_seq_save_point");
void sa__EVENT__set_bin_seq_pos_move(Cmd*, void*) asm("sa__EVENT__set_bin_seq_pos_move");
void sa__EVENT__set_bin_black_fog(Cmd*, void*) asm("sa__EVENT__set_bin_black_fog");
void sa__EVENT__set_bin_fog(Cmd*, void*) asm("sa__EVENT__set_bin_fog");
void sa__EVENT__set_player_offset_camera(Cmd*, void*) asm("sa__EVENT__set_player_offset_camera");
void sa__EVENT__set_bin_sky_off(Cmd*, void*) asm("sa__EVENT__set_bin_sky_off");
void sa__EVENT__set_bin_hide_fobj(Cmd*, void*) asm("sa__EVENT__set_bin_hide_fobj");
void sa__EVENT__set_seq_mob(Cmd*, void*) asm("sa__EVENT__set_seq_mob");
void sa__EVENT__set_bin_countdown(Cmd*, void*) asm("sa__EVENT__set_bin_countdown");
void func_0022c7c0(Cmd*, void*) asm("func_0022c7c0");
void sa__EVENT__set_bin_wall_clip(Cmd*, void*) asm("sa__EVENT__set_bin_wall_clip");
void sa__EVENT__set_bin_voice_all_fadeout(Cmd*, void*) asm("sa__EVENT__set_bin_voice_all_fadeout");
/*TARGET 002272b8*/
// Event-script thread: waits for the event system to be ready, then runs the
// command stream of sa_event_command_stream (u16 size, s16 opcode) one command per step.
void sa__EVENT__event_ctrl(void* th) asm("sa__EVENT__event_ctrl");
// Event-script thread: waits for the event system to be ready, then runs the
// command stream of sa_event_command_stream (u16 size, s16 opcode) one command per step.
void sa__EVENT__event_ctrl(void* th) {
    for (;;) {
        for (;;) { if (D_0035de44 == 1) break; func_00102448(th, 0); }
        for (;;) { if (sa_event_state == 2 && D_0035de24 && YS__EVENT__CanStart()) break; func_00102448(th, 0); }
        YS__EVENT__StartMainEvent((f32)(D_0035de40 * 2));
        dk__Obj2D__leaveGroup(16);
        if (func_00228378()) {
            dk__Map__changeColorDisable();
            dk__Fade__fadeIn(func_0014ac08(), 0, 0);
            dk__Fade__fadeIn(func_0014abd8(), 0, 0);
        }
        sa_event_state = 3;
        if (D_0035de55 == 1) func_0015cdb0();
        s32 i = 0;
    next:
          {
            if (sa_event_command_stream[i].base) {
                Cmd* c = (Cmd*)(sa_event_command_stream[i].base + sa_event_command_stream[i].ofs);
                u32 size = c->size;
                if (size == 0) {
                    D_0035de56 = 1;
                    for (;;) func_00102448(th, 0);
                }
                switch (c->type + 0) {
        case 2: sa__EVENT__set_bin_seq_posi(c, th); break;
        case 6: sa__EVENT__set_camera_seq(c); break;
        case 9: sa__EVENT__set_effect_seq(c, th); break;
        case 10: sa__EVENT__set_attach_seq(c, th); break;
        case 11: sa__EVENT__set_kage_seq(c, th); break;
        case 12: sa__EVENT__set_bgcol_seq(c, th); break;
        case 13: sa__EVENT__set_part_seq(c, th); break;
        case 14: sa__EVENT__set_alpha_seq(c, th); break;
        case 18: sa__EVENT__set_bin_seq_fade(c, th); break;
        case 21: sa__EVENT__set_bin_seq_mes(c, th); break;
        case 22: sa__EVENT__set_bin_bg_grupe(c, th); break;
        case 23: sa__EVENT__set_bin_seq_blur(c, th); break;
        case 24: sa__EVENT__set_bin_seq_focus(c, th); break;
        case 25: func_0022f280(c, th); break;
        case 26: sa__EVENT__set_bin_seq_mem(c, th); break;
        case 27: sa__EVENT__set_bin_seq_crossfade(c, th); break;
        case 28: sa__EVENT__set_ik_seq(c, th); break;
        case 31: sa__EVENT__set_bin_spline_seq(c); break;
        case 32: func_0022d3c8(c, th); break;
        case 33: func_0022e5f8(c, th); break;
        case 34: sa__EVENT__set_bin_wide(c, th); break;
        case 39: sa__EVENT__set_bin_shake(c, th); break;
        case 40: sa__EVENT__set_scale_seq(c, th); break;
        case 41: sa__EVENT__set_turn_seq(c, th); break;
        case 43: sa__EVENT__set_se_seq(c, th); break;
        case 44: sa__EVENT__set_seq_blend_motion(c, th); break;
        case 45: sa__EVENT__set_bin_seq_wait_message(c, th); break;
        case 46: sa__EVENT__set_bgm_seq(c, th); break;
        case 48: sa__EVENT__set_bgm_send(c, th); break;
        case 49: sa__EVENT__set_bin_seq_objcamera(c, th); break;
        case 51: sa__EVENT__set_bin_musical_target(c, th); break;
        case 52: sa__EVENT__set_bin_musical_scene(c, th); break;
        case 53: sa__EVENT__set_bin_vib_data(c, th); break;
        case 54: sa__EVENT__set_lookat_seq(c, th); break;
        case 55: sa__EVENT__set_shadow_alpha_seq(c, th); break;
        case 58: sa__EVENT__set_mirror_seq(c, th); break;
        case 59: func_0022c998(c, th); break;
        case 60: sa__EVENT__set_bin_seq_mission_effect(c, th); break;
        case 61: sa__EVENT__set_bin_seq_layout_noname(c, th); break;
        case 63: sa__EVENT__set_bin_effect_delete(c, th); break;
        case 64: func_0022d598(c, th); break;
        case 65: sa__EVENT__set_bin_seq_obj_pause(c, th); break;
        case 66: sa__EVENT__set_bin_seq_bgse(c, th); break;
        case 67: sa__EVENT__set_bin_seq_glow(c, th); break;
        case 68: sa__EVENT__set_bin_seq_movie(c, th); break;
        case 69: sa__EVENT__set_seq_save_point(c, th); break;
        case 71: sa__EVENT__set_bin_seq_pos_move(c, th); break;
        case 72: sa__EVENT__set_bin_black_fog(c, th); break;
        case 73: sa__EVENT__set_bin_fog(c, th); break;
        case 74: sa__EVENT__set_player_offset_camera(c, th); break;
        case 75: sa__EVENT__set_bin_sky_off(c, th); break;
        case 77: sa__EVENT__set_bin_hide_fobj(c, th); break;
        case 79: sa__EVENT__set_seq_mob(c, th); break;
        case 80: sa__EVENT__set_bin_countdown(c, th); break;
        case 81: func_0022c7c0(c, th); break;
        case 82: sa__EVENT__set_bin_wall_clip(c, th); break;
        case 83: sa__EVENT__set_bin_voice_all_fadeout(c, th); break;
                }
                sa_event_command_stream[i].ofs += size;
            }
            if (sa_event_state != 3) continue;
            if (++i >= 1) i = 0;
            goto next;
          }
    }
}
}  // namespace n002272b8

// 00227818 (was src/anon/tiny_auto80_solver.cpp)
namespace n00227818 {
u32 func_001688c8(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_001688c8jjjjjjjj");
u32 func_00227818(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_00227818jjjjjjjj");
// Cutscene read: stores a file's size (2048 when it reports 0) and returns it rounded up to whole
// 2048-byte sectors.
/*TARGET 00227818*/
u32 func_00227818(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_00227818jjjjjjjj");
u32 func_00227818(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 readWk = a1;
    u32 v = func_001688c8(a0, a1, a2, a3, a4, a5, a6, a7);
    if (v == 0) {
        v = 2048;
    }
    ((ReadWk*)readWk)->size = v;
    return (v + 2047) & -2048;
}
}  // namespace n00227818

// 00227858 (was src/anon/tiny_leaf.cpp)
namespace n00227858 {
// Links a read work to a buffer id and marks it as loading (state 2).
/*TARGET 00227858*/
u32 sa__READ_WK__set_buffer(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23sa__READ_WK__set_bufferjjjj");
u32 sa__READ_WK__set_buffer(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u;
    r15 = (u32)((s32)0u + (2));
    ((ReadWk*)r5)->id = r4;
    ((ReadWk*)r5)->state = r15;
    r2 = r4;
    return r2;
}
}  // namespace n00227858

// 00227870 (was src/anon/auto80_199_queue.cpp)
namespace n00227870 {
// Allocates a 2 KB event read buffer, clears it and assigns it to a read work.
/*TARGET 00227870*/
u32 func_00227870(u32 a0, u32 a1, u32 a2) asm("_Z13func_00227870jjj");
u32 func_00227870(u32 a0, u32 a1, u32 a2) {
    u32 s0;
    u32 s1;
    u32 s2;

    (void)a0;
    s1 = a2;
    s2 = a1;

    s0 = sa__EVENT_ALLOC__alloc((u32)&sa_event_read_heap, func_00227818(), s1);
    memset(s0, 0, 2048);
    return sa__READ_WK__set_buffer(s0, s2, s1);
}
}  // namespace n00227870

// 002278e0 (was src/anon/batch_w62.cpp)
namespace n002278e0 {
extern s32 sa_event_read_wk asm("sa_event_read_wk");
extern u8 sa_event_read_heap[] asm("sa_event_read_heap");
void event_heap_free(u8*, u32) asm("event_heap_free");
void read_wk_clear(u8*) asm("read_wk_clear");
// Frees an event read work entry and its heap memory.
/*TARGET 002278e0*/
void event_read_wk_free(u8* p) asm("event_read_wk_free");
void event_read_wk_free(u8* p) {
    if (sa_event_read_wk == 0) return;
    event_heap_free(sa_event_read_heap, ((ReadWk*)p)->id);
    read_wk_clear(p);
}
}  // namespace n002278e0

// 00227930 (was src/anon/tiny_auto80_solver.cpp)
namespace n00227930 {
void read_wk_clear(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13read_wk_clearjjjjjjjj");
// Cutscene: resets a read buffer entry to empty.
/*TARGET 00227930*/
void read_wk_clear(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13read_wk_clearjjjjjjjj");
void read_wk_clear(u32 readWkArg, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 readWk = readWkArg, r15;
    r15 = (u32)((s32)0u + (-1));
    ((ReadWk*)readWk)->field_8 = (u8)0u;
    ((ReadWk*)readWk)->field_10 = r15;
    ((ReadWk*)readWk)->state = 0u;
    ((ReadWk*)readWk)->size = 0u;
    ((ReadWk*)readWk)->kind = r15;
}
}  // namespace n00227930

// 00227950 (was src/anon/batch_w68.cpp)
namespace n00227950 {
/* ---- 00227950 ---- */
struct E11 { s32 kind; s32 sub; u8 off; u8 pad[3]; s32 key; u8 rest[68]; };
extern E11* sa_event_read_wk asm("sa_event_read_wk");
void event_read_wk_free(E11*) asm("event_read_wk_free");
void TASK__kill(void*) asm("TASK__kill");
// Cutscene task: frees the matching read buffers, then kills itself.
/*TARGET 00227950*/
void event_free_read_wk_task(u8* p) asm("event_free_read_wk_task");
void event_free_read_wk_task(u8* p) {
    s32 key = ((SaTask*)p)->work;
    s32 i;
    for (i = 0; i < 128; i++) {
        E11* e = (E11*)(i * sizeof(E11) + (u32)sa_event_read_wk);
        if (e->key == key && e->kind == 1 && e->sub == 4 && e->off == 0) event_read_wk_free(e);
    }
    TASK__kill(p);
}
}  // namespace n00227950

// 00227a08 (was src/anon/tiny_wrappers_more.cpp)
namespace n00227a08 {
u32 TASK__kill(u32, u32, u32, u32) asm("_Z10TASK__killjjjj");
/*TARGET 00227a08*/
u32 sa__EVENT__setDeleteMarkTask(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z28sa__EVENT__setDeleteMarkTaskjjjj");
u32 sa__EVENT__setDeleteMarkTask(u32 task, u32 a1, u32 a2, u32 a3) {
    ((ReadWk*)((SaTask*)task)->work)->state = (u32)(0x00000004u);
    return TASK__kill(task, a1, a2, a3);
}
}  // namespace n00227a08

// 00227a28 (was src/anon/batch_w22.cpp)
namespace n00227a28 {
// --- 00227a28
extern u8* sa_event_read_wk asm("sa_event_read_wk");
// Returns the first free event read work (state 0) of the 128, or 0.
/*TARGET 00227a28*/
u8* sa__EVENT__get_free_read_wk(void) asm("sa__EVENT__get_free_read_wk");
u8* sa__EVENT__get_free_read_wk(void) {
    u8* p = sa_event_read_wk;
    for (s32 i = 0; i < 128; i++) {
        if (((ReadWk*)p)->state == 0) return p;
        p += 84;
    }
    return 0;
}
}  // namespace n00227a28

// 00227a60 (was src/anon/batch_wcx.cpp)
namespace n00227a60 {
s32 strcmp(u8*, u32) asm("strcmp");
// strcmp
struct E84 { s32 id; u32 used; u8 pad[40]; u8 name[36]; };
extern E84* D_0035dcf0b asm("sa_event_read_wk");
// Finds the event read buffer that is in use with the given id and file name; null if none.
/*TARGET 00227a60*/
E84* sa__EVENT__get_read_wk_by_name(u32 name, s32 id) asm("sa__EVENT__get_read_wk_by_name");
E84* sa__EVENT__get_read_wk_by_name(u32 name, s32 id)
{
    for (s32 i = 0; i < 128; i++) {
        if (D_0035dcf0b[i].used && D_0035dcf0b[i].id == id && !strcmp(D_0035dcf0b[i].name, name)) return &D_0035dcf0b[i];
    }
    return 0;
}
}  // namespace n00227a60

// 00227b00 (was src/anon/batch_w77.cpp)
namespace n00227b00 {
struct Ent { u32 type; s32 state; u8 pad[24]; char name[16]; char sub[16]; u8 pad2[20]; };
extern Ent* sa_event_read_wk asm("sa_event_read_wk");
s32 strcmp(const char*, const char*) asm("strcmp");
/*TARGET 00227b00*/
// strcmp
Ent* sa__EVENT__get_read_wk_by_name_sub(const char* name, u32 type, const char* sub) asm("sa__EVENT__get_read_wk_by_name_sub");
// strcmp
Ent* sa__EVENT__get_read_wk_by_name_sub(const char* name, u32 type, const char* sub)
{
    for (s32 i = 0; i < 128; i++) {
        if (sa_event_read_wk[i].type != type) continue;
        if (sa_event_read_wk[i].state != 3) continue;
        if (strcmp(sa_event_read_wk[i].name, name)) continue;
        if (strcmp(sa_event_read_wk[i].sub, sub)) continue;
        return &sa_event_read_wk[i];
    }
    return 0;
}
}  // namespace n00227b00

// 00227bd8 (was src/anon/tiny_auto80_queue.cpp)
namespace n00227bd8 {
// Finds a loaded event read work for owner `a0` and kind `a1`. Returns it or 0.
/*TARGET 00227bd8*/
u8* find_loaded_read_wk(u32 a0, u32 a1) asm("_Z19find_loaded_read_wkjj");
u8* find_loaded_read_wk(u32 a0, u32 a1) {
    s32 i = 0;
    u8* p = sa_read_wk;
    while (1) {
        u8* out = p;
        if ((u32)((ReadWk*)p)->kind != a1) {
            i += 1;
        } else {
            if (((ReadWk*)p)->state != 3) {
                i += 1;
            } else {
                if (((ReadWk*)p)->owner == a0) {
                    return out;
                }
                i += 1;
            }
        }
        if (i < 128) {
            p += 84;
            continue;
        }
        return (u8*)0;
    }
}
}  // namespace n00227bd8

// 00227c28: gap (unwritten before): find the entry whose id (+24) matches, return its first word
namespace n00227c28 {
extern u32 sa_event_read_wk asm("sa_event_read_wk");
// Returns the kind of the event read work with a given id, or -1 (also when there is no read
// work).
s32 func_00227c28(s32 id) asm("func_00227c28");
s32 func_00227c28(s32 id) {
    if (sa_event_read_wk == 0) return -1;
    for (s32 i = 0; i < 128; i++) {
        ReadWk* e = (ReadWk*)(sa_event_read_wk + i * 84);
        if (e->id == id) return e->kind;
    }
    return -1;
}
}  // namespace n00227c28

// 00227c78 (was src/anon/tiny_auto80_queue.cpp)
namespace n00227c78 {
// Reads a float stored as two halfwords in an event command (the halfwords may not be
// word aligned).
/*TARGET 00227c78*/
f32 func_00227c78(u16* a0) asm("_Z13func_00227c78Pt");
f32 func_00227c78(u16* a0) {
    union {
        u32 u;
        f32 f;
    } v;
    u32 w = v.u;
    w &= 0xffff0000u;
    w |= (u32)a0[0];
    u32* pu = (u32*)&v.u;
    u16* ph = (u16*)&v.u;
    *pu = w;
    ph[1] = a0[1];
    return v.f;
}
}  // namespace n00227c78

// 00227ca8 (was src/anon/tiny_auto80_queue.cpp)
namespace n00227ca8 {
// Reads a 32-bit value stored as two halfwords in an event command (the halfwords may
// not be word aligned).
/*TARGET 00227ca8*/
u32 func_00227ca8(u16* a0) asm("_Z13func_00227ca8Pt");
u32 func_00227ca8(u16* a0) {
    union {
        u32 u;
        f32 f;
    } v;
    u32 w = v.u;
    w &= 0xffff0000u;
    w |= (u32)a0[0];
    u32* pu = (u32*)&v.u;
    u16* ph = (u16*)&v.u;
    *pu = w;
    ph[1] = a0[1];
    return v.u;
}
}  // namespace n00227ca8

// 00227cd8 (was src/anon/batch_w23.cpp)
namespace n00227cd8 {
struct E40 { s32 id; u8 pad[36]; };
extern E40* sa_event_entry_pool asm("sa_event_entry_pool");
// Finds the event entry with an id among the 96.
/*TARGET 00227cd8*/
E40* event_idx_find_by_id(s32 id) asm("event_idx_find_by_id");
E40* event_idx_find_by_id(s32 id) {
    E40* e = sa_event_entry_pool;
    s32 i;
    for (i = 0; i < 96; i++, e++) {
        if (e->id == id) return e;
    }
    return 0;
}
}  // namespace n00227cd8

// 00227d10 (was src/anon/tiny_auto80_queue.cpp)
namespace n00227d10 {
u32 func_00227d10(...) asm("func_00227d10");
// Finds the event index entry with key `a0` among the 96 used entries; returns it or 0.
/*TARGET 00227d10*/
u8* func_00227d10(u32 a0) asm("_Z13func_00227d10j");
u8* func_00227d10(u32 a0) {
    s32 i = 0;
    u8* p = sa_idx_tbl;
    while (i < 96) {
        if (((IdxEntry*)p)->kind != -1) {
            if (((IdxEntry*)p)->key == a0) {
                return p;
            }
        }
        i += 1;
        p += 40;
    }
    return (u8*)0;
}
}  // namespace n00227d10

// 00227d58 (was src/anon/tiny_auto80_queue.cpp)
namespace n00227d58 {
// Finds the event index entry with key `a0` among the 96 used entries and returns its
// data block (112 bytes each), or 0 if not found.
/*TARGET 00227d58*/
u8* event_idx_find_data(u32 a0) asm("_Z19event_idx_find_dataj");
u8* event_idx_find_data(u32 a0) {
    s32 i = 0;
    u8* p_data = sa_idx_data;
    u8* p_idx = sa_idx_tbl;
    while (i < 96) {
        if (((IdxEntry*)p_idx)->kind != -1) {
            if (((IdxEntry*)p_idx)->key == a0) {
                return p_data;
            }
        }
        i += 1;
        p_data += 112;
        p_idx += 40;
    }
    return (u8*)0;
}
}  // namespace n00227d58

// 00227da8 (was src/anon/batch_w65.cpp)
namespace n00227da8 {
// Store a copy of the 40-byte record in the first free (-1) slot.
struct Rec40 { s32 id; u8 b[36]; };
extern Rec40* sa_event_entry_pool asm("sa_event_entry_pool");
// Adds an event index record to the first free slot of the 96-entry pool.
/*TARGET 00227da8*/
void event_idx_add(Rec40* src) asm("event_idx_add");
void event_idx_add(Rec40* src) {
    s32 i;
    for (i = 0; i < 96; i++) {
        if (sa_event_entry_pool[i].id == -1) { sa_event_entry_pool[i] = *src; return; }
    }
}
}  // namespace n00227da8

// 00227e30 (was src/anon/batch_wcx2.cpp)
namespace n00227e30 {
// 001d3148: moved to src/anon/unit_001d30b0.cpp

// --------------------
struct S227e30 { u8* base; s32 pad; s32 ofs; };
struct C227e30 { u16 size; s16 type; };
extern S227e30 sa_event_command_stream[] asm("sa_event_command_stream");
extern s32 D_0035dd04 asm("D_0035dd04");
extern s32 sa_event_heap_size asm("sa_event_heap_size");
extern u8 D_0035de24 asm("D_0035de24");
extern u8 D_0035de55 asm("D_0035de55");
void sa__EVENT__read_ctrl() asm("sa__EVENT__read_ctrl");
void func_00170888(void*) asm("func_00170888");
void sa__EVENT__musical_2d_init() asm("sa__EVENT__musical_2d_init");
void func_00102448_x9334(void*, s32) asm("func_00102448");
void sa__EVENT__set_chara(C227e30*, void*) asm("sa__EVENT__set_chara");
void sa__EVENT__seq_event_end_frame(C227e30*) asm("sa__EVENT__seq_event_end_frame");
void func_0022d358(void*) asm("func_0022d358");
void sa__EVENT__system_start(C227e30*, void*) asm("sa__EVENT__system_start");
void sa_event_register_cmd(C227e30*) asm("sa_event_register_cmd");
void func_00230838_x9340(C227e30*) asm("event_spline_list_add");
void func_00230878_x9341(C227e30*) asm("sa__EVENT__set_spline_point_data_set");
void event_audio_list_request(C227e30*) asm("event_audio_list_request");
void event_jump_list_add(C227e30*) asm("event_jump_list_add");
void sa__EVENT__read_se_data(C227e30*, void*) asm("sa__EVENT__read_se_data");
void sa__EVENT__set_bgm_volume_continue(C227e30*, void*) asm("sa__EVENT__set_bgm_volume_continue");
void event_read_bgm_and_wave(C227e30*, void*) asm("event_read_bgm_and_wave");
void func_00224b60(C227e30*, void*) asm("func_00224b60");
void func_0022ba08(C227e30*, void*) asm("func_0022ba08");
void sa__EVENT__set_bin_seq_cameraCollision(C227e30*, void*) asm("sa__EVENT__set_bin_seq_cameraCollision");
void sa__EVENT__set_bin_seq_start_camera(C227e30*, void*) asm("sa__EVENT__set_bin_seq_start_camera");
void sa__EVENT__set_bin_light(C227e30*) asm("sa__EVENT__set_bin_light");
// Event (cutscene) file thread: runs the read control, sets up the musical 2D parts and
// characters, then starts the event system and registers it.
/*TARGET 00227e30*/
void sa__EVENT__event_file(void* th) asm("sa__EVENT__event_file");
void sa__EVENT__event_file(void* th) {
    s32 cnt = 0;
    for (;;) {
        s32 i;
        for (i = 0; i < 1; i++) {
            if (!sa_event_command_stream[i].base) continue;
            C227e30* c = (C227e30*)(sa_event_command_stream[i].base + sa_event_command_stream[i].ofs);
            u32 size = c->size;
            cnt++;
            if (size == 0) {
                D_0035dd04 = 0;
                if (sa_event_heap_size) {
                    sa__EVENT__read_ctrl();
                    func_00170888(th);
                }
                sa__EVENT__musical_2d_init();
                D_0035de24 = 1;
                for (;;) func_00102448_x9334(th, 0);
            }
            switch (c->type + 0) {
            case 1: sa__EVENT__set_chara(c, th); break;
            case 8: sa__EVENT__seq_event_end_frame(c); break;
            case 15: func_0022d358(th); break;
            case 16: sa__EVENT__system_start(c, th); break;
            case 19: sa_event_register_cmd(c); D_0035de55 = 1; break;
            case 29: func_00230838_x9340(c); break;
            case 30: func_00230878_x9341(c); break;
            case 35: event_audio_list_request(c); break;
            case 36: event_jump_list_add(c); break;
            case 42: sa__EVENT__read_se_data(c, th); break;
            case 46: sa__EVENT__set_bgm_volume_continue(c, th); break;
            case 47: event_read_bgm_and_wave(c, th); break;
            case 50: func_00224b60(c, th); break;
            case 68: func_0022ba08(c, th); break;
            case 70: sa__EVENT__set_bin_seq_cameraCollision(c, th); break;
            case 76: sa__EVENT__set_bin_seq_start_camera(c, th); break;
            case 78: sa__EVENT__set_bin_light(c); break;
            }
            sa_event_command_stream[i].ofs += size;
        }
        if (cnt == 0) func_00102448_x9334(th, 0);
        cnt = 0;
    }
}
}  // namespace n00227e30

// 00228058: gap (unwritten before)
namespace n00228058 {
extern u32 sa_event_state asm("sa_event_state");
extern u8 D_0035de27 asm("D_0035de27");
extern u32 D_0035de38 asm("D_0035de38");
void sa__EVENT__camera_ctrl(void) asm("sa__EVENT__camera_ctrl");
void sa__EVENT__entry_ctrl(void) asm("sa__EVENT__entry_ctrl");
void sa__EVENT__motion_ctrl(void) asm("sa__EVENT__motion_ctrl");
void sa__EVENT__spline_ctrl(void) asm("sa__EVENT__spline_ctrl");
void sa__EVENT__light_ctrl(void) asm("sa__EVENT__light_ctrl");
void sa__EVENT__audio_ctrl(void) asm("sa__EVENT__audio_ctrl");
void sa__EVENT__read_ctrl(void) asm("sa__EVENT__read_ctrl");
void event_update_frame(void) asm("event_update_frame");
void TASK__kill(void*) asm("TASK__kill");
// Event task: while the event is running (state 3) updates the camera, entries, motions,
// splines, lights, audio, file reads and frame. Kills itself when the stop flag is set.
void func_00228058(void* t) asm("func_00228058");
void func_00228058(void* t) {
    if (sa_event_state == 3) {
        sa__EVENT__camera_ctrl();
        sa__EVENT__entry_ctrl();
        sa__EVENT__motion_ctrl();
        sa__EVENT__spline_ctrl();
        sa__EVENT__light_ctrl();
        sa__EVENT__audio_ctrl();
        sa__EVENT__read_ctrl();
        event_update_frame();
    }
    if (D_0035de27 == 1) {
        TASK__kill(t);
        D_0035de27 = 0;
        D_0035de38 = 0;
    }
}
}  // namespace n00228058

// 002280f8 (was src/anon/auto80_199_queue.cpp)
namespace n002280f8 {
void func_00224e28() asm("_Z13func_00224e28v");
// Cutscene end cleanup: closes messages and effects, frees read buffers and resets the
// event system.
/*TARGET 002280f8*/
void func_002280f8() asm("_Z13func_002280f8v");
void func_002280f8() {
    sa__EVENT__ensureMessage();
    sa__EVENT__leaveAllEffect();
    read_wk_free_all_state2();
    func_00224e28();
    func_00224bd0();
    sa__EVENT__Init();
    sa__EVENT__fixFree();
    sa_event_state = 0;
}
}  // namespace n002280f8

// 00228150 (was src/anon/batch_w78.cpp)
namespace n00228150 {
struct W78Vec {
    f32 x, y, z, w;
    W78Vec& operator=(const W78Vec& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline void vsub(W78Vec* d, const W78Vec* a, const W78Vec* b) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(a), "r"(b) : "memory");
}
static inline W78Vec operator-(const W78Vec& a, const W78Vec& b) { W78Vec r; vsub(&r, &a, &b); return r; }
u8* TASK_MANAGER__create_thread(u32, s32, s32, void*, s32) asm("TASK_MANAGER__create_thread");
void event_free_heap_buffers(void) asm("event_free_heap_buffers");
u32 sa__EVENT__getEventPriority(void) asm("sa__EVENT__getEventPriority");
// limit_15000_or_25000
u8* func_00102c80(void) asm("func_00102c80");
u8* func_00102788(u32, u32, u32, void*) asm("func_00102788");
void sa__EVENT__event_file(void) asm("sa__EVENT__event_file");
void sa__EVENT__event_ctrl(void) asm("sa__EVENT__event_ctrl");
void func_00228058(void) asm("func_00228058");
void func_002280f8(void) asm("func_002280f8");
extern u8* sa_event_file_thread asm("sa_event_file_thread");
extern u8* sa_event_ctrl_thread asm("sa_event_ctrl_thread");
extern u8* D_0035de38 asm("D_0035de38");
extern u32 sa_event_task_mgr asm("sa_event_task_mgr");
extern u8 D_0035de27 asm("D_0035de27");
// Starts the event (cutscene) task and its file and control threads if they do not
// exist.
/*TARGET 00228150*/
void sa__EVENT__event_task_create(u32 a) asm("sa__EVENT__event_task_create");
void sa__EVENT__event_task_create(u32 a) {
    event_free_heap_buffers();
    u32 w = sa__EVENT__getEventPriority();  // limit_15000_or_25000
    sa_event_task_mgr = ((TaskMgrHolder*)func_00102c80())->task_mgr;
    if (!sa_event_file_thread) sa_event_file_thread = TASK_MANAGER__create_thread(sa_event_task_mgr, a, w, (void*)sa__EVENT__event_file, 0x2000);
    if (!sa_event_ctrl_thread) sa_event_ctrl_thread = TASK_MANAGER__create_thread(sa_event_task_mgr, a, w, (void*)sa__EVENT__event_ctrl, 0x2000);
    if (!D_0035de38) {
        u8* v = func_00102788(sa_event_task_mgr, a, w, (void*)func_00228058);
        D_0035de38 = v;
        ((SaTask*)v)->exec = (void*)func_002280f8;
        D_0035de27 = 0;
    }
}
}  // namespace n00228150

// 00228240 (was src/anon/batch_w58.cpp)
namespace n00228240 {
// Frees up to three buffers from the current heap, then clears the heap.
void to_1025f8(u32, u32) asm("to_1025f8");
// to_1025f8
extern u32 sa_event_task_mgr asm("sa_event_task_mgr");
extern u32 sa_event_file_thread asm("sa_event_file_thread");
extern u32 sa_event_ctrl_thread asm("sa_event_ctrl_thread");
extern u32 D_0035de38 asm("D_0035de38");
extern u8 D_0035de27 asm("D_0035de27");
// Removes the event file thread, the event control thread and the extra event task from
// the task manager (the last only when it is not kept), then forgets the task manager.
/*TARGET 00228240*/
void event_free_heap_buffers(void) asm("event_free_heap_buffers");
void event_free_heap_buffers(void) {
    if (!sa_event_task_mgr) return;
    if (sa_event_file_thread) {
        to_1025f8(sa_event_task_mgr, sa_event_file_thread);  // to_1025f8
        sa_event_file_thread = 0;
    }
    if (sa_event_ctrl_thread) {
        to_1025f8(sa_event_task_mgr, sa_event_ctrl_thread);  // to_1025f8
        sa_event_ctrl_thread = 0;
    }
    if (D_0035de38 && !D_0035de27) {
        to_1025f8(sa_event_task_mgr, D_0035de38);  // to_1025f8
        D_0035de38 = 0;
    }
    sa_event_task_mgr = 0;
}
}  // namespace n00228240

// 002282d8 (was src/anon/batch_w1.cpp)
namespace n002282d8 {
extern s32 sa_event_heap_size asm("sa_event_heap_size");
/*TARGET 002282d8*/
s32 sa__EVENT__getEventPriority(void) asm("sa__EVENT__getEventPriority");
s32 sa__EVENT__getEventPriority(void) {  // limit_15000_or_25000
    return sa_event_heap_size == 0 ? 25000 : 15000;
}
}  // namespace n002282d8

// 002282f0 (was src/anon/batch_w61.cpp)
namespace n002282f0 {
void func_00102448(u32, u32) asm("func_00102448");
s32 func_00225b50(s32) asm("func_00225b50");
extern s32 sa_event_state asm("sa_event_state");
extern s32 sa_event_frame asm("sa_event_frame");
// Event command start check: returns 1 when the event is not in state 3; otherwise waits (yielding
// task `b`) until the event frame reaches `a`, then returns whether func_00225b50(a) is nonzero.
/*TARGET 002282f0*/
s32 sa__EVENT__checkStart(s32 a, u32 b) asm("sa__EVENT__checkStart");
s32 sa__EVENT__checkStart(s32 a, u32 b) {
    for (;;) {
        if (sa_event_state != 3) return 1;
        if (!(sa_event_frame < a)) break;
        func_00102448(b, 0);
    }
    return func_00225b50(a) != 0;
}
}  // namespace n002282f0

// 00228378 (was src/sasa/event.cpp)
namespace sa { // method 00228378
u32 func_00197920(...) asm("_ZN2YS5EVENT6IsExecEv");
u32 func_002ba620(...) asm("func_002ba620");
// Returns 1 if a scene event is running and another event check passes.
/*TARGET 00228378*/
u32 EVENT_isSceneEventExec() asm("_ZN2sa5EVENT16isSceneEventExecEv");
u32 EVENT_isSceneEventExec() {
    u32 result = ((u32(*)())func_00197920)();
    u32 r15 = 0u;
    if (result != 0u) {
        result = ((u32(*)())func_002ba620)();
        r15 = ((u32)0u < (u32)result);
    }
    result = r15;
    return result;
}
}  // sa

// 002283b0 (was src/sasa/event.cpp)
namespace sa { // method 002283b0
extern u32 area_current asm("area_current");
// Returns 1 if the current world is Atlantica (world 11).
/*TARGET 002283b0*/
u32 EVENT_isLM() asm("_ZN2sa5EVENT4isLMEv");
u32 EVENT_isLM() {
    u32 v = *(u8*)&area_current;
    v ^= 0xbu;
    return (v < 1u);
}
}  // sa

// 002283c8 (was src/sasa/event.cpp)
namespace sa { // method 002283c8
extern u32 area_current asm("area_current");
// Returns 1 if the current world is the Pride Lands (world 10).
/*TARGET 002283c8*/
u32 EVENT_isLK() asm("_ZN2sa5EVENT4isLKEv");
u32 EVENT_isLK() {
    u32 v = *(u8*)&area_current;
    v ^= 0xau;
    return (v < 1u);
}
}  // sa

// 002283e0 (was src/anon/tiny_more.cpp)
namespace n002283e0 {
extern u32 area_current asm("area_current");
/*TARGET 002283e0*/
u32 sa__EVENT__isTT(u32 a0,u32 a1,u32 a2,u32 a3) asm("_Z15sa__EVENT__isTTjjjj");
u32 sa__EVENT__isTT(u32 a0,u32 a1,u32 a2,u32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; u32 v = *(u8*)&area_current; v ^= 0x2u; return (v < 1u); }
}  // namespace n002283e0

// 002283f8 (was src/anon/tiny_auto80_queue.cpp)
namespace n002283f8 {
// Returns how many frames are left in the event, or 0 when there is no end.
/*TARGET 002283f8*/
s32 sa__EVENT__getRestFrame() asm("_Z23sa__EVENT__getRestFramev");
s32 sa__EVENT__getRestFrame() {
    s32 a = sa_end_frame;
    if (a == -1) {
        return 0;
    }
    s32 b = sa_frame;
    return a - b;
}
}  // namespace n002283f8

// 00228420 (was src/anon/batch_w10.cpp)
namespace n00228420 {
extern struct { u32 a, b, c; } sa_event_read_heap asm("sa_event_read_heap");
void sa__EVENT__static_init_and_destroy(u32, u32, u32, u32) asm("_Z34sa__EVENT__static_init_and_destroyjjjj");
// Static setup for the event code: on start clears the event state records.
/*TARGET 00228420*/
void sa__EVENT__static_init_and_destroy(u32 a, u32 b, u32, u32) asm("_Z34sa__EVENT__static_init_and_destroyjjjj");
void sa__EVENT__static_init_and_destroy(u32 a, u32 b, u32, u32) {
    if (b == 0xffff && a == 1) {
        sa_event_read_heap.a = 0;
        sa_event_read_heap.b = 0;
        sa_event_read_heap.c = 0;
    }
}
}  // namespace n00228420

// 00228450 (was src/anon/tiny_wrappers_more.cpp)
namespace n00228450 {
u32 sa__EVENT__static_init_and_destroy(u32, u32, u32, u32) asm("_Z34sa__EVENT__static_init_and_destroyjjjj");
/*TARGET 00228450*/
u32 sa__EVENT__static_init(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22sa__EVENT__static_initjjjj");
u32 sa__EVENT__static_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    return sa__EVENT__static_init_and_destroy(0x00000001u, 0x0000ffffu, a2, a3);
}
}  // namespace n00228450


// 00228470: _GLOBAL__D_ stub (unwritten before)
namespace n00228470 {
u32 sa__EVENT__static_init_and_destroy(u32, u32, u32, u32) asm("_Z34sa__EVENT__static_init_and_destroyjjjj");
u32 func_00228470(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_00228470");
u32 func_00228470(u32 a0, u32 a1, u32 a2, u32 a3) {
    return sa__EVENT__static_init_and_destroy(0, 0x0000ffffu, a2, a3);
}
}  // namespace n00228470
