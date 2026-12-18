/* libkernl_003064e8.c: Sony PS2 Runtime Library 3.0.0 libkernl: iWakeupThread (self-wakeup queued to the top-thread request ring), 0x3064e8-0x30657c.
 * ee-gcc 2.9-991111 -O2 -G0, linked unit (part of an original object: the syscall stubs and hand-written
 * functions around it stay outside). Third-party code notice: this is a routine from Sony Computer
 * Entertainment's PlayStation 2 Runtime Library that the game links, rebuilt to match. It is not covered by
 * this project's MIT License.
 * Inline asm only for the kernel call iGetThreadId (li v1,-47; syscall) (owner ruling 2026-12-18). */
/*
 * System overview: Sony PS2 SDK rebuild, libkernl: iWakeupThread.
 */
typedef unsigned int u32;
extern int thread_top_id;
extern int thread_top_sema;
typedef struct { int p0; u32 idx; struct { unsigned char a, b; } q[512]; } Ring;
extern Ring thread_top_arg;
extern int _iWakeupThread(int);
extern int iSignalSema(int);
static __inline__ int iGetThreadId_(void)
{
    register int v0 __asm__("$2");
    __asm__ volatile("li $3, -47
	syscall" : "=r"(v0) : : "$3");
    return v0;
}
int iWakeupThread(int thid)
{
    int i;
    int cur = iGetThreadId_();
    if (cur != thid)
        return _iWakeupThread(thid);
    if ((u32)cur >= 256 || thread_top_id == 0)
        return -1;
    i = thread_top_arg.idx & 0x1ff;
    thread_top_arg.idx = i + 1;
    thread_top_arg.q[i].a = 0;
    thread_top_arg.q[i].b = cur;
    iSignalSema(thread_top_sema);
    return cur;
}
