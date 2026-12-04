/* libkernl_0030f068.c: Sony PS2 Runtime Library 3.0.0 libkernl: _InitSys, 0x30f068-0x30f0bc.
 * ee-gcc 2.9-991111 -O2 -G0, linked unit (part of an original object: the syscall stubs and hand-written
 * functions around it stay outside). Third-party code notice: this is a routine from Sony Computer
 * Entertainment's PlayStation 2 Runtime Library that the game links, rebuilt to match. It is not covered by
 * this project's MIT License. */
extern void build_thread_param(void);
extern void func_0030ef58(void);
extern void func_0030f548(void);
extern int InitTimer(int);
extern int StartTimerSystemTime(void);
extern void func_003063f8(void);
extern void func_0030f190(void);
extern void InitTLBFunctions(void);
extern void func_00310d80(void);
void func_0030f068(void)
{
    build_thread_param();
    func_0030ef58();
    func_0030f548();
    InitTimer(2);
    StartTimerSystemTime();
    func_003063f8();
    func_0030f190();
    InitTLBFunctions();
    func_00310d80();
}
