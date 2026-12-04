/* Sony PS2 Runtime Library 3.0.0: libkernl. Built with ee-gcc 2.9-991111 -O2 -G0. */
typedef struct { int p0, p4, p8, pc; unsigned int flags; int p14; int p18; } Sem;
void sifrpc_free_packet(Sem *s);  // 0x00308da0: definition moved into src/sdk/libkernl_00308b30.c

typedef struct { int a; int b; int *c; int *d; int buf[1]; } Hdr;
extern Hdr D_01e352c0;
Hdr* func_00306900(int x);  // 0x00306900: definition moved into src/sdk/libkernl_00306698.c

extern int D_003660dc;
extern void sceSifExitCmd(void);
void sceSifExitRpc(void);  // 0x00308cd0: definition moved into src/sdk/libkernl_00308b30.c

unsigned int dma_spr_addr(unsigned int a);  // 0x002f3588: definition moved into src/sdk/libdma.c

extern int D_00363c90[];
int sceDmaGetChan(unsigned int a) asm("_Z13sceDmaGetChanjjjj");
int sceDmaGetChan(unsigned int a);  // 0x002f35e8: definition moved into src/sdk/libdma.c

extern void func_0030f468(int);
int glue_kill(int a, int b);  // 0x00305df8: definition moved into src/sdk/glue.c

extern int* func_00316d08(void);
int func_00305e20(void);  // 0x00305e20: definition moved into src/sdk/glue.c
