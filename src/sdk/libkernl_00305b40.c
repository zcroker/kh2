/* libkernl_00305b40.c: Sony PS2 Runtime Library 3.0.0 libkernl: vsync wait that returns the CSR latched by the vsync handler, 0x305b40-0x305be4.
 * ee-gcc 2.9-991111 -O2 -G0, linked unit (part of an original object: the syscall stubs and hand-written
 * functions around it stay outside). Third-party code notice: this is a routine from Sony Computer
 * Entertainment's PlayStation 2 Runtime Library that the game links, rebuilt to match. It is not covered by
 * this project's MIT License.
 * Inline asm only for the hardware sync after the INTC_STAT writes (owner ruling 2026-12-18). */
/*
 * System overview: Sony PS2 SDK rebuild, libkernl: vsync_wait_get_csr.
 */
typedef unsigned int u32;
typedef unsigned long u64 __attribute__((mode(DI)));
extern int DIntr(void);
extern int EIntr(void);
extern void SetVSyncFlag(volatile int *flag, volatile u64 *csr);
u64 vsync_wait_get_csr(void)
{
    volatile int flag;
    volatile u64 csr;
    int s;
    flag = 0;
    SetVSyncFlag(&flag, &csr);
    s = DIntr();
    *(volatile u32 *)0x1000f000 = 4;
    asm volatile("sync");
    if (s) EIntr();
    while (!(*(volatile u32 *)0x1000f000 & 4) && !flag)
        ;
    s = DIntr();
    *(volatile u32 *)0x1000f000 = 4;
    asm volatile("sync");
    if (s) EIntr();
    return csr;
}
