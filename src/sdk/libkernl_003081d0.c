/* libkernl_003081d0.c: Sony PS2 Runtime Library 3.0.0 libkernl: sifcmd (first part), 0x3081d0-0x3086b8.
 * ee-gcc 2.9-991111 -O2 -G0, linked unit (part of an original object: the syscall stubs and hand-written
 * functions around it stay outside). Third-party code notice: this is a routine from Sony Computer
 * Entertainment's PlayStation 2 Runtime Library that the game links, rebuilt to match. It is not covered by
 * this project's MIT License. */
/*
 * System overview: Sony PS2 SDK rebuild, libkernl: isifcmd_set_dma, sceSifExitCmd, sceSifGetSreg,
 *   sceSifInitCmd, sifcmd_set_dma, sifcmd_set_dma_with_tail.
 */
typedef unsigned int u_int;
extern int DIntr(void);
extern int EIntr(void);

typedef void (*CmdHandler)(void *, void *);
typedef struct { CmdHandler func; void *data; int x8; } SysCmd;
typedef struct { unsigned int pktbuf; void *cmdbuf; void *iopbuf; SysCmd *sys; int nsys; SysCmd *usr; int nusr; int *sregs; } CmdData;
typedef struct { unsigned int size; unsigned int dest; int cid; unsigned int opt; int a; int b; } CmdPkt;
extern CmdData sif_cmd_data;
extern int sce_sif_sreg[];

/* ---- 0x3081d0 (gap) */
void func_003081d0(CmdPkt *pkt, CmdData *c)
{
    c->sregs[pkt->a] = pkt->b;
}

/* ---- 0x3081f0 (gap) */
void func_003081f0(CmdPkt *pkt, CmdData *c)
{
    c->iopbuf = (void *)pkt->a;
}

/* ---- 0x308200 */
int sceSifGetSreg(int i)
{
    return sce_sif_sreg[i];
}

/* ---- 0x308218 (gap) */
int func_00308218(int i, int v)
{
    return sce_sif_sreg[i] = v;
}

/* ---- 0x308238 (gap) */
CmdData *func_00308238(void)
{
    return &sif_cmd_data;
}

/* ---- 0x308248 */
typedef struct { u_int data, addr; int size, mode; } SifDmaData_w3695;
extern void *memcpy(void *, const void *, int);
extern int func_003059e0(SifDmaData_w3695 *, int);
extern int func_003059f0(SifDmaData_w3695 *, int);
extern int D_003780c0;
/* const: the load carries no anti-dependences on the stack stores, which gives sched2 the original order. */
extern const u_int D_01e357e0;
int sifcmd_set_dma_with_tail(SifDmaData_w3695 *src, int n, int mode)
{
    SifDmaData_w3695 d[32];
    if (n < 32) {
        memcpy(d, src, n * 16);
        d[n].data = (u_int)&D_003780c0;
        d[n].addr = D_01e357e0;
        d[n].size = 16;
        d[n].mode = 0x44;
        n++;
        if (mode == 0)
            return func_003059e0(d, n);
        return func_003059f0(d, n);
    }
    return 0;
}

/* ---- 0x308310 */
extern int sif_cmd_initialized;
extern unsigned char func_00308248_u(int, int, int) asm("sifcmd_set_dma_with_tail");
extern unsigned char func_003059e0_u(int, int) asm("func_003059e0");
int sifcmd_set_dma(int a, int b)
{
    int s = DIntr();
    if (sif_cmd_initialized) {
        if (s) EIntr();
        return func_00308248_u(a, b, 0);
    } else {
        if (s) EIntr();
        return func_003059e0_u(a, b);
    }
}

/* ---- 0x308398 */
extern int func_00308248_i(int, int, int) asm("sifcmd_set_dma_with_tail");
extern int func_003059f0_i(int, int) asm("func_003059f0");
int isifcmd_set_dma(int a, int b)
{
    if (sif_cmd_initialized)
        return func_00308248_i(a, b, 1);
    return func_003059f0_i(a, b);
}

/* ---- 0x3083d0: sceSifInitCmd. Field types matter: ee-gcc 2.9 -O2 uses type-based aliasing, so the
 * handler/data and cmdbuf/iopbuf types decide which stores the scheduler may move. */
typedef struct { unsigned int size; unsigned int dest; int cid; unsigned int opt; void *buf; } CaPkt;
extern SysCmd sif_cmd_sys_table[];
extern char D_01e35700[];
extern char sif_cmd_buf[];
extern CaPkt D_01e357c0;
extern int sif_cmd_dmac_handler_id;
extern int sifcmd_dmac_handler(int);
extern void func_003058a0(int);
extern void func_00305a00(void);
extern int func_00305330(int, void *, int);
extern int EnableDmac(int);
extern unsigned int func_00305a30(unsigned int);
extern void func_00305a20(unsigned int, unsigned int);
extern int sceSifSendCmd(unsigned int, void *, int, void *, void *, int);
void sceSifInitCmd(void)
{
    int i;
    unsigned int r;
    DIntr();
    if (sif_cmd_initialized) {
        EIntr();
        return;
    }
    sif_cmd_initialized = 1;
    sif_cmd_data.pktbuf = (unsigned int)D_01e35700 | 0x20000000;
    sif_cmd_data.cmdbuf = (void *)((unsigned int)sif_cmd_buf | 0x20000000);
    sif_cmd_data.iopbuf = 0;
    sif_cmd_data.sys = sif_cmd_sys_table;
    sif_cmd_data.nsys = 32;
    sif_cmd_data.usr = 0;
    sif_cmd_data.nusr = 0;
    sif_cmd_data.sregs = sce_sif_sreg;
    for (i = 0; i < 32; i++) {
        sif_cmd_sys_table[i].func = 0;
        sif_cmd_sys_table[i].data = 0;
    }
    for (i = 0; i < 32; i++)
        sce_sif_sreg[i] = 0;
    sif_cmd_sys_table[0].func = (CmdHandler)func_003081f0;
    sif_cmd_sys_table[0].data = &sif_cmd_data;
    sif_cmd_sys_table[1].func = (CmdHandler)func_003081d0;
    sif_cmd_sys_table[1].data = &sif_cmd_data;
    EIntr();
    func_003058a0(0);
    if (*(volatile unsigned int *)0x1000e010 & 0x20)
        *(volatile unsigned int *)0x1000e010 = 0x20;
    if (!(*(volatile unsigned int *)0x1000c000 & 0x100))
        func_00305a00();
    sif_cmd_dmac_handler_id = func_00305330(5, sifcmd_dmac_handler, 0);
    EnableDmac(5);
    r = func_00305a30(0x80000000);
    sif_cmd_data.iopbuf = (void *)r;
    if (r) {
        D_01e357c0.buf = D_01e35700;
        sceSifSendCmd(0x80000000, &D_01e357c0, 20, 0, 0, 0);
        return;
    }
    while (!(func_00305a30(4) & 0x20000))
        ;
    r = func_00305a30(2);
    sif_cmd_data.iopbuf = (void *)r;
    func_00305a20(0x80000000, r);
    func_00305a20(0x80000001, (unsigned int)&sif_cmd_data);
    {
    /* register pin: the original keeps the buffer address in v0 and the packet address in v1 */
    register void *b asm("$2") = D_01e35700;
    D_01e357c0.buf = b;
    D_01e357c0.opt = 0;
    sceSifSendCmd(0x80000002, &D_01e357c0, 20, 0, 0, 0);
    }
}

/* ---- 0x308650 */
extern int DisableDmac(int);
extern int func_00305350(int, int);
void sceSifExitCmd(void)
{
    DisableDmac(5);
    func_00305350(5, sif_cmd_dmac_handler_id);
    sif_cmd_initialized = 0;
}

/* ---- 0x308688 (gap) */
SysCmd *func_00308688(SysCmd *tbl, int n)
{
    SysCmd *old = sif_cmd_data.usr;
    sif_cmd_data.usr = tbl;
    sif_cmd_data.nusr = n;
    return old;
}

/* ---- 0x3086a0 (gap) */
SysCmd *func_003086a0(SysCmd *tbl, int n)
{
    SysCmd *old = sif_cmd_data.sys;
    sif_cmd_data.sys = tbl;
    sif_cmd_data.nsys = n;
    return old;
}
