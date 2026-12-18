/*
 * System overview: A stack of four jmpbuf pointers (grows down from index 4) used with the
 *   hand-written setjmp/longjmp at 0x105550-0x1056e8 (task coroutines, see TASK__exec).
 * Functions: u32_stack_pop, u32_stack_push, u32_stack_top.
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
