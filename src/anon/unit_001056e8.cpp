/*
 * System overview: a stack of four saved-context (jmpbuf) pointers.
 * What it does in the game: push, pop and top helpers for the stack used with the hand-written
 *   setjmp/longjmp, which let the task system switch between task coroutines.
 * Main functions: u32_stack_push, u32_stack_pop, u32_stack_top.
 * Globals: the stack array and its index (starts at 4, grows down).
 * Connections: TASK::exec and the setjmp/longjmp code at 0x105550.
 */
#include "../common/types.h"

// 0x1056e8-0x105748: a stack of four jmpbuf pointers (grows down from index 4) used with the
// hand-written setjmp/longjmp at 0x105550-0x1056e8 (task coroutines, see TASK__exec).

s32 D_0032bb28 = 4;
static u32 D_003a7b60[4];

extern "C" {

void u32_stack_push(u32 value) { D_003a7b60[--D_0032bb28] = value; }

void u32_stack_pop(void) { D_0032bb28++; }

u32 u32_stack_top(void) { return D_003a7b60[D_0032bb28]; }

}
