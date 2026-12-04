/* Sony PS2 Runtime Library 3.0.0: libkernl (EE kernel/SIO/libc helpers). Built with ee-gcc 2.9-991111 -O2 -G0. */
void dma_bzero(char *p, int n);  // 0x002f35b0: definition moved into src/sdk/libdma.c

extern void dma_wait_qwc(void *, unsigned int, int);
int sceDmaSyncN(int *p, unsigned int a, int b, int c);  // 0x002f3bf0: definition moved into src/sdk/libdma.c

extern void dma_wait_channel_stop(void *, int);
int sceDmaSync(unsigned int *p, int a);  // 0x002f3bb8: definition moved into src/sdk/libdma.c

extern int sceMcOpen(int, int, int, int);
extern int D_00365948;
int sceMcMkdir(int a, int b, int c);  // 0x002fbe60: definition moved into src/sdk/libmc.c

extern int sio_putc(int);
void kprintf_sio_putc(int c);  // 0x00306f30: definition moved into src/sdk/kprintf.c

extern int DisableDmac(int);
extern int func_00305350(int, int);
extern int D_01e357d4;
extern int D_003660d8;
void sceSifExitCmd(void);  // 0x00308650: definition moved into src/sdk/libkernl_003081d0.c

extern int D_00366164;
extern char D_01e389a8[];
extern void func_002fde18(void *, int, int);
int sceFsReset(void);  // 0x0030a690: definition moved into src/sdk/filestub.c

extern int *D_00366188;
extern void func_0030ee88(void *, void *, int);
int func_0030ef20(int i);  // 0x0030ef20: definition moved into src/sdk/libkernl_0030ef20.c

extern int func_00305a50(int, void *);
struct A3 { int a; int b; int c; };
int sceDeci2ExRecv(int a, int b, unsigned short c);  // 0x00311100: definition moved into src/sdk/libkernl_00310fe0.c
int sceDeci2ExSend(int a, int b, unsigned short c);  // 0x00311138: definition moved into src/sdk/libkernl_00310fe0.c

extern int func_00307ee8();
extern int kprintf_vformat(void *, void *, int, int, int);
int sceVsnprintf(int a, int b, int c, int d);  // 0x00307fe0: definition moved into src/sdk/kprintf.c
