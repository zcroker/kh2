/*
 * System overview: second part of the side-car shooting minigame (Ti::MG_EHSidecar), probably a ride
 *   shooting section in world EH.
 * What it does in the game: queues the next path and its argument on the running minigame, moves to
 *   the next point (called by a trap) and returns the current point.
 * Main functions: Ti__MG_EHSidecar__PlayPath, MoveToNextPoint wrapper,
 *   MG_EHSidecar::GetCurrentPoint.
 * Globals: the vtables and task tables stay retail data; the up vector is set by the static
 *   initialiser.
 * Connections: the first part at 0x2e2c98 and the minigame base classes (Ti).
 */
#include "../common/types.h"
#include "unit_002e1908_structs.hpp"

// Ti::MG_EHSidecar (the side-car shooting minigame), second part 0x2e2d18-0x2e2ed0 (after 0x2e2c98).
// Linked unit. The vtables and task tables (0x362e80-0x362f48) stay retail data; the up vector set by
// the static initialiser is .data at 0x362e70.

typedef unsigned int u128 __attribute__((mode(TI)));
struct FV6 {
    f32 x, y, z, w;
    FV6() {}
    FV6(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }
    FV6(const f32* v, f32 c, f32 d) { x = v[0]; y = v[1]; z = c; w = d; }
    ~FV6() {}
} __attribute__((aligned(16)));
extern "C" {
extern u8* ti_mini_game_current asm("ti_mini_game_current");
extern u8 ti_mg_eh_sidecar_vtable[] asm("ti_mg_eh_sidecar_vtable");
void Ti__Afp__dtor(void*);
void func_00106420(void*);
void Ti__MiniGame__dtor_base(void*);
void func_00105110(void*);
void Ti__MiniGame__stop(void*);
s32 Ti__MapPathOpt__get_course_count(void*);
void Ti__MG_EHSidecar__play_path(u8*, s32, s32);
void Ti__MG_EHSidecar__move_to_prev_point(u8*);
void Ti__MG_EHSidecar__MoveToNextPoint(u8*);
}
void Ti__MG_EHSidecar__exec(void*) asm("_Z22Ti__MG_EHSidecar__execjjjj");
void Ti__MG_EHSidecar__post_exec(void*) asm("_Z27Ti__MG_EHSidecar__post_execjjjj");
void Ti__MG_EHSidecar__update_camera(void*) asm("_Z31Ti__MG_EHSidecar__update_camerajjjj");

namespace Ti {
struct MiniGame {
    static s32 type();
};
struct MG_EHSidecar {
    static s32 GetCurrentPoint();
};
}

// 0x2e2c98 (a FVector maker: scale 25, normalise, w = length) is not linked: gcc hoists the
// literal load above the stores, retail does not. Two units around it.

// Runs MoveToNextPoint on the current minigame (called by the trap at 0x2e3e50).
extern "C" void Ti__MG_EHSidecar__current_move_to_next_point(void) {
    u8* m = ti_mini_game_current;
    if (m) Ti::MiniGame::type();
    Ti__MG_EHSidecar__MoveToNextPoint(m);
}

extern "C" void Ti__MG_EHSidecar__current_move_to_prev_point(void) {
    u8* m = ti_mini_game_current;
    if (m) Ti::MiniGame::type();
    Ti__MG_EHSidecar__move_to_prev_point(m);
}

// Side-car minigame: queues the next path and its argument on the current minigame.
void Ti__MG_EHSidecar__PlayPath(s32 a, u32 b) asm("_Z26Ti__MG_EHSidecar__PlayPathjjjj");
void Ti__MG_EHSidecar__PlayPath(s32 a, u32 b) {
    u8 c = b;
    u8* m = ti_mini_game_current;
    if (m) Ti::MiniGame::type();
    ((TiEHSidecar*)m)->next_path = a;
    ((TiEHSidecar*)m)->next_path_arg = c;
}

extern "C" s32 Ti__MG_EHSidecar__IsPointMoving(void) {
    u8* m = ti_mini_game_current;
    if (m) Ti::MiniGame::type();
    return ((TiEHSidecar*)m)->move_state != 0;
}

namespace Ti {
// Returns the current point of the side-car minigame.
s32 MG_EHSidecar::GetCurrentPoint() {
    u8* m = ti_mini_game_current;
    if (m) MiniGame::type();
    return ((TiEHSidecar*)m)->point;
}
}

FV6 g_up_2e2e70 asm("D_00362e70") = FV6(0.0f, 0.0f, 1000.0f, 0.0f);
