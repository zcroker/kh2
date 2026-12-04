/* libkernl / libmc misc (Sony PS2 Runtime Library 3.0.0) */
extern int func_00305650(int s);
extern int func_00305640(int s);
extern int func_00305630(int s);
extern int DIntr(void);
extern int EIntr(void);
extern void sceSifRemoveCmdHandler(int);
extern void scePrintf(void *);
extern int sceSifCheckStatRpc(void *);
extern void func_00306698(int);
extern int loadfile_bind(void);
extern int loadfile_check_version(void);
extern char* strncpy(char *d, const char *s, int n);
extern int sceSifCallRpc(void *cd, unsigned int fno, unsigned int mode, void *send, int ssize, void *recv, int rsize, void *end, void *endp);
extern unsigned long func_00312db8(unsigned long a, unsigned long b);
extern int D_00363de0;
extern int D_00363de4;
extern int D_00363db4;
extern int D_00363da8;
extern int D_00363dac;
extern int D_00363db0;
extern int D_00363da0;
extern int D_00363d94;
extern int D_00363d90;
extern int D_01e331c0;
extern char D_00376c80[];
extern char D_00364f50[];

#define V_w1260(x) (*(volatile int *)&(x))

void func_002f6700(int *p);  // 0x002f6700: definition moved into src/sdk/libcdvd_002f6698.c

void func_002f6ab0(void);  // 0x002f6ab0: definition moved into src/sdk/libcdvd_002f6870.c

int func_002f71b0(int mode);  // 0x002f71b0: definition moved into src/sdk/libcdvd_002f6870.c

typedef struct { int ret; int pad; char name[252]; } Buf_w1260;
extern Buf_w1260 D_01e38c40;
extern char D_01e38e40[];

int sceSifSearchModuleByName(const char *name);  // 0x0030e3d8: definition moved into src/sdk/eeloadfile.c

typedef struct Blk_w1260 { struct Blk_w1260 *next; int x4; volatile unsigned int id; int flags; } Blk_w1260;
typedef struct { int x0, x4, x8, xc; int count; Blk_w1260 *free; int x18; unsigned int cur; } Mgr_w1260;
extern Mgr_w1260 D_00367118;
extern void timer_alarm_unlink(Blk_w1260 *b);

int iFreeTimerCounter(unsigned int id);  // 0x00310090: definition moved into src/sdk/libkernl_00310048.c

void TimerBusClock2USec(unsigned long clock, int *sec, int *usec);  // 0x003107e8: definition moved into src/sdk/libkernl_00310048.c
