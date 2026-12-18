/* libkernl_0030f068.c: Sony PS2 Runtime Library 3.0.0 libkernl: _InitSys, 0x30f068-0x30f0bc.
 * ee-gcc 2.9-991111 -O2 -G0, linked unit (part of an original object: the syscall stubs and hand-written
 * functions around it stay outside). Third-party code notice: this is a routine from Sony Computer
 * Entertainment's PlayStation 2 Runtime Library that the game links, rebuilt to match. It is not covered by
 * this project's MIT License. */
/*
 * System overview: Sony PS2 SDK rebuild, libkernl: _InitSys.
 */
extern void build_thread_param(void);
extern void kernel_find_patch_table(void);
extern void InitAlarm(void);
extern int InitTimer(int);
extern int StartTimerSystemTime(void);
extern void InitThread(void);
extern void InitOsd(void);
extern void InitTLBFunctions(void);
extern void gp_callback_table_reset(void);
void _InitSys(void)
{
    build_thread_param();
    kernel_find_patch_table();
    InitAlarm();
    InitTimer(2);
    StartTimerSystemTime();
    InitThread();
    InitOsd();
    InitTLBFunctions();
    gp_callback_table_reset();
}
