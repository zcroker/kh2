/* Sony PS2 Runtime Library 3.0.0: libkernl (timers, stdio sema, sif cmd), libdma, libmc, libcdvd-ish RPC wrappers. */
typedef struct { int p0, p4; int id; int flags; long start; long acc; } Tm;
extern long iGetTimerSystemTime(void);
long iGetTimerCount(int id);  // 0x003105b0: definition moved into src/sdk/libkernl_00310048.c

extern int scePrintf(const char *, ...);
extern void sceDmaPause(volatile int *);
void dma_wait_channel_stop(volatile int *d);  // 0x002f3490: definition moved into src/sdk/libdma.c

extern char D_01e33480[], D_01e33500[];
extern int D_01e34a40;
extern void mc_rpc_end_callback(void *);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
int sceMcUdCheckNewCard(void);  // 0x002fc618: definition moved into src/sdk/libmc.c

typedef struct { int x; int pad[3]; } Arg;
extern int DIntr(void);
extern void EIntr(void);
extern void kprintf_out_deci2(void);
extern int kprintf_vformat(void (*)(void), void *, unsigned int, int, int);
void sceVprintf(int a, int b);  // 0x00308060: definition moved into src/sdk/kprintf.c

typedef struct { int count, max_count, init_count, wait_threads; unsigned int attr, option; } SemaParam;
extern int func_00305620(SemaParam *);
extern int D_00366170, D_00366174;
void stdio_init_semas(void);  // 0x00309be8: definition moved into src/sdk/libkernl_00309860.c

extern int D_0036617c;
extern char D_01e38a80[];
extern int D_01e38ac0, D_01e38b00;
int sceSifAllocIopHeap(int a);  // 0x0030d8a8: definition moved into src/sdk/iopheap.c

unsigned int sceSifQueryMemSize(void);  // 0x0030db20: definition moved into src/sdk/iopheap.c

unsigned int sceSifQueryMaxFreeMemSize(void);  // 0x0030db90: definition moved into src/sdk/iopheap.c

unsigned int sceSifQueryTotalFreeMemSize(void);  // 0x0030dc00: definition moved into src/sdk/iopheap.c

extern unsigned long func_00312db8(unsigned long, unsigned long);
unsigned long TimerUSec2BusClock(unsigned int s, unsigned int u);  // 0x00310890: definition moved into src/sdk/libkernl_00310048.c
