/* libkernl_00310958.c: Sony PS2 Runtime Library 3.0.0 libkernl: frequency to bus clock conversion, 0x310958-0x310990.
 * ee-gcc 2.9-991111-01 -O2 -G0 (the 2.9 release that puts nop;nop before div.s), linked unit.
 * Third-party code notice: this is a routine from Sony Computer
 * Entertainment's PlayStation 2 Runtime Library that the game links, rebuilt to match. It is not covered by
 * this project's MIT License. */
/*
 * System overview: Sony PS2 SDK rebuild, libkernl: unnamed helpers (func_00310958).
 */

/* ---- 0x310958 (gap) */
extern unsigned long __fixunssfdi(float);
unsigned long func_00310958(float usec)
{
    return __fixunssfdi(147456000.0f / usec);
}
