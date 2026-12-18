/* libkernl (Sony PS2 Runtime Library): kernel-mode alarm timer start, built with ee-gcc 2.9-991111 -O2 -G0.
 * Third-party code notice: rebuilt to match Sony Computer Entertainment's PS2 runtime library code that
 * the game links. It is not covered by this project's MIT License.
 * Linked unit (linked_units.tsv, as=ee-as): was an unwritten gap after func_00366db0. Sets T3_COMP,
 * then starts timer 3 (T3_MODE = 0x583); the assembler moves the last store into the jr delay slot. */
/*
 * System overview: Sony PS2 SDK rebuild, libkernl: unnamed helpers (func_00366dd0).
 */

/* 00366dd0 */
void func_00366dd0(int target)
{
    *(volatile int *)0xb0001820 = target;
    __asm__ volatile("sync");
    *(volatile int *)0xb0001810 = 0x583;
}
