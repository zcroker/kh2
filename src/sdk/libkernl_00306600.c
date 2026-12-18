/* libkernl_00306600.c: Sony PS2 Runtime Library 3.0.0 libkernl: iSuspendThread (self-suspend queued to the top-thread request ring), 0x306600-0x306698.
 * ee-gcc 2.9-991111 -O2 -G0, linked unit (part of an original object: the syscall stubs and hand-written
 * functions around it stay outside). Third-party code notice: this is a routine from Sony Computer
 * Entertainment's PlayStation 2 Runtime Library that the game links, rebuilt to match. It is not covered by
 * this project's MIT License.
 * Inline asm only for the kernel call iGetThreadId (li v1,-47; syscall) (owner ruling 2026-12-18). */
typedef unsigned int u32;
extern int D_003660d0;
extern int D_01e34e80;
typedef struct { int p0; u32 idx; struct { unsigned char a, b; } q[512]; } Ring;
extern Ring D_01e34e88;
extern int _iSuspendThread(int);
extern int iSignalSema(int);
static __inline__ int iGetThreadId_(void)
{
    register int v0 __asm__("$2");
    __asm__ volatile("li $3, -47
	syscall" : "=r"(v0) : : "$3");
    return v0;
}
int iSuspendThread(int thid)
{
    int i;
    int cur = iGetThreadId_();
    if (cur != thid)
        return _iSuspendThread(thid);
    if ((u32)cur >= 256 || D_003660d0 == 0)
        return -1;
    i = D_01e34e88.idx & 0x1ff;
    D_01e34e88.idx = i + 1;
    D_01e34e88.q[i].a = 2;
    D_01e34e88.q[i].b = cur;
    iSignalSema(D_01e34e80);
    return cur;
}
