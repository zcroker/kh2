/* Sony PS2 Runtime Library 3.0.0: libkernl iopheap (EE side of the IOP heap RPC 0x80000003), 0x30d820-0x30dd70:
 * bind, alloc/free/load heap, query calls. Built with ee-gcc 2.9-991111 -O2 -G0.
 * Third-party code notice: rebuilt to match Sony Computer Entertainment's PS2 SDK library code that
 * the game links. It is not covered by this project's MIT License.
 * Linked unit (linked_units.tsv). No .rodata; globals (0x36617c, 0x1e38a80-0x1e38c40) stay retail data.
 * Each function keeps the declarations its old matched file used, with a _ADDR suffix and an asm
 * label to the real symbol, so their types do not clash. */
/*
 * System overview: Sony PS2 SDK rebuild, libkernl: sceSifAllocIopHeap, sceSifAllocSysMemory,
 *   sceSifFreeSysMemory, sceSifInitIopHeap, sceSifLoadIopHeap, sceSifQueryBlockSize,
 *   sceSifQueryBlockTopAddress, sceSifQueryMaxFreeMemSize and 2 more.
 */
/* 0030d820 sceSifInitIopHeap (was src/sdk/sdk_w3698.c) */
typedef struct { int pad[9]; int p24; } R0030d820_0d820;
extern R0030d820_0d820 D_01e38a80_0d820 asm("iopheap_rpc_client");
extern int D_0036617c_0d820 asm("iopheap_state");
extern int sceSifBindRpc_0d820(void *, int, int) asm("sceSifBindRpc");
int sceSifInitIopHeap(void)
{
    int i;
    while (1) {
        if (sceSifBindRpc_0d820(&D_01e38a80_0d820, 0x80000003, 0) < 0) return -1;
        if (D_01e38a80_0d820.p24) {
            D_0036617c_0d820 = 0;
            break;
        }
        i = 0x100000;
        do {
            i--;

        } while (i != -1);
    }
    return 0;
}

/* 0030d8a8 sceSifAllocIopHeap (was src/sdk/sdk_w525.c) */
extern int sceSifCallRpc_0d8a8(void *, int, int, void *, int, void *, int, void *, void *) asm("sceSifCallRpc");
extern int D_0036617c_0d8a8 asm("iopheap_state");
extern char D_01e38a80_0d8a8[] asm("iopheap_rpc_client");
extern int D_01e38ac0_0d8a8 asm("iopheap_rpc_recv_buf"), D_01e38b00_0d8a8 asm("iopheap_rpc_send_buf");
int sceSifAllocIopHeap(int a)
{
    if (D_0036617c_0d8a8 < 0)
        return 0;
    D_01e38b00_0d8a8 = a;
    if (sceSifCallRpc_0d8a8(D_01e38a80_0d8a8, 1, 0, &D_01e38b00_0d8a8, 4, &D_01e38ac0_0d8a8, 4, 0, 0) < 0)
        return 0;
    return D_01e38ac0_0d8a8;
}

/* 0030d918 sceSifAllocSysMemory (was src/sdk/sdk_w1056.c) */
extern int D_0036617c_0d918 asm("iopheap_state");
extern char D_01e38a80_0d918[] asm("iopheap_rpc_client");
extern int D_01e38ac0_0d918 asm("iopheap_rpc_recv_buf");
extern int sceSifCallRpc_0d918(void *, int, int, void *, int, void *, int, void *, void *) asm("sceSifCallRpc");
typedef struct { int a, b, c; } Arg3_0d918;
extern Arg3_0d918 D_01e38b00x_0d918 asm("iopheap_rpc_send_buf");
int sceSifAllocSysMemory(int a, int b, int c)
{
    if (D_0036617c_0d918 < 0)
        return 0;
    D_01e38b00x_0d918.a = b;
    D_01e38b00x_0d918.b = a;
    D_01e38b00x_0d918.c = c;
    if (sceSifCallRpc_0d918(D_01e38a80_0d918, 4, 0, &D_01e38b00x_0d918, 12, &D_01e38ac0_0d918, 4, 0, 0) < 0)
        return 0;
    return D_01e38ac0_0d918;
}

/* 0030d998 iopheap_rpc_free_sys_memory (was src/sdk/sdk_w1055.c) */
extern int sceSifCallRpc_0d998(void *cd, unsigned int fno, unsigned int mode, void *send, int ssize, void *recv, int rsize, void *end, void *endp) asm("sceSifCallRpc");
extern int D_0036617c_0d998 asm("iopheap_state");
extern char D_01e38a80_0d998[] asm("iopheap_rpc_client");
extern int D_01e38ac0_0d998[] asm("iopheap_rpc_recv_buf");
extern int D_01e38b00_0d998[] asm("iopheap_rpc_send_buf");
int iopheap_rpc_free_sys_memory(int a) asm("_Z27iopheap_rpc_free_sys_memoryjjjj");
int iopheap_rpc_free_sys_memory(int a)
{
    if (D_0036617c_0d998 < 0)
        return 0;
    D_01e38b00_0d998[0] = a;
    if (sceSifCallRpc_0d998(D_01e38a80_0d998, 2, 0, D_01e38b00_0d998, 4, D_01e38ac0_0d998, 4, 0, 0) < 0)
        return -1;
    return D_01e38ac0_0d998[0];
}

/* 0030da10 sceSifFreeSysMemory (was src/anon/tiny_auto80_fptr4.cpp, gcc 3.2 copy; now C) */
extern int u_call4_0030d998_0da10(int a) asm("_Z27iopheap_rpc_free_sys_memoryjjjj");
int sceSifFreeSysMemory(int a)
{
    return u_call4_0030d998_0da10(a);
}

/* 0030da30 sceSifLoadIopHeap (was src/sdk/sdk_w1329.c) */
extern int sceSifCallRpc_0da30(void *cd, int fno, int mode, void *send, int ssize, void *recv, int rsize, void *end, void *endp) asm("sceSifCallRpc");
extern int D_0036617c_0da30 asm("iopheap_state");
extern char D_01e38a80_0da30[] asm("iopheap_rpc_client");
extern int D_01e38ac0_0da30[] asm("iopheap_rpc_recv_buf");
struct E_0da30 { int arg; char name[252]; };
extern struct E_0da30 D_01e38b40_0da30 asm("D_01e38b40");
int sceSifLoadIopHeap(const char *name, int arg)
{
    int i;
    if (D_0036617c_0da30 < 0)
        return 0;
    for (i = 0; i < 252; i++) {
        if ((D_01e38b40_0da30.name[i] = name[i]) == 0)
            break;
    }
    if (i == 252) {
        i = 251;
        D_01e38b40_0da30.name[251] = 0;
    }
    D_01e38b40_0da30.arg = arg;
    D_01e38b40_0da30.name[251] = 0;
    if (sceSifCallRpc_0da30(D_01e38a80_0da30, 3, 0, &D_01e38b40_0da30, i + 5, D_01e38ac0_0da30, 4, 0, 0) < 0)
        return -1;
    return D_01e38ac0_0da30[0];
}

/* 0030db20 sceSifQueryMemSize (was src/sdk/sdk_w525.c) */
extern int sceSifCallRpc_0db20(void *, int, int, void *, int, void *, int, void *, void *) asm("sceSifCallRpc");
extern int D_0036617c_0db20 asm("iopheap_state");
extern char D_01e38a80_0db20[] asm("iopheap_rpc_client");
extern int D_01e38ac0_0db20 asm("iopheap_rpc_recv_buf"), D_01e38b00_0db20 asm("iopheap_rpc_send_buf");
unsigned int sceSifQueryMemSize(void)
{
    if (D_0036617c_0db20 < 0)
        return 0;
    if (sceSifCallRpc_0db20(D_01e38a80_0db20, 5, 0, 0, 0, &D_01e38ac0_0db20, 4, 0, 0) < 0)
        return 0xffffffff;
    return D_01e38ac0_0db20;
}

/* 0030db90 sceSifQueryMaxFreeMemSize (was src/sdk/sdk_w525.c) */
extern int sceSifCallRpc_0db90(void *, int, int, void *, int, void *, int, void *, void *) asm("sceSifCallRpc");
extern int D_0036617c_0db90 asm("iopheap_state");
extern char D_01e38a80_0db90[] asm("iopheap_rpc_client");
extern int D_01e38ac0_0db90 asm("iopheap_rpc_recv_buf"), D_01e38b00_0db90 asm("iopheap_rpc_send_buf");
unsigned int sceSifQueryMaxFreeMemSize(void)
{
    if (D_0036617c_0db90 < 0)
        return 0;
    if (sceSifCallRpc_0db90(D_01e38a80_0db90, 6, 0, 0, 0, &D_01e38ac0_0db90, 4, 0, 0) < 0)
        return 0xffffffff;
    return D_01e38ac0_0db90;
}

/* 0030dc00 sceSifQueryTotalFreeMemSize (was src/sdk/sdk_w525.c) */
extern int sceSifCallRpc_0dc00(void *, int, int, void *, int, void *, int, void *, void *) asm("sceSifCallRpc");
extern int D_0036617c_0dc00 asm("iopheap_state");
extern char D_01e38a80_0dc00[] asm("iopheap_rpc_client");
extern int D_01e38ac0_0dc00 asm("iopheap_rpc_recv_buf"), D_01e38b00_0dc00 asm("iopheap_rpc_send_buf");
unsigned int sceSifQueryTotalFreeMemSize(void)
{
    if (D_0036617c_0dc00 < 0)
        return 0;
    if (sceSifCallRpc_0dc00(D_01e38a80_0dc00, 7, 0, 0, 0, &D_01e38ac0_0dc00, 4, 0, 0) < 0)
        return 0xffffffff;
    return D_01e38ac0_0dc00;
}

/* 0030dc70 sceSifQueryBlockTopAddress (was src/sdk/sdk_w1056.c) */
typedef unsigned int u32_0dc70;
extern int D_0036617c_0dc70 asm("iopheap_state");
extern int D_01e38b00_0dc70 asm("iopheap_rpc_send_buf");
extern char D_01e38a80_0dc70[] asm("iopheap_rpc_client");
extern int D_01e38ac0_0dc70 asm("iopheap_rpc_recv_buf");
extern int sceSifCallRpc_0dc70(void *, int, int, void *, int, void *, int, void *, void *) asm("sceSifCallRpc");
u32_0dc70 sceSifQueryBlockTopAddress(int a)
{
    if (D_0036617c_0dc70 < 0)
        return 0;
    D_01e38b00_0dc70 = a;
    if (sceSifCallRpc_0dc70(D_01e38a80_0dc70, 8, 0, &D_01e38b00_0dc70, 4, &D_01e38ac0_0dc70, 4, 0, 0) < 0)
        return 0xffffffff;
    return D_01e38ac0_0dc70;
}

/* 0030dcf0 sceSifQueryBlockSize (was src/sdk/sdk_w1056.c) */
typedef unsigned int u32_0dcf0;
extern int D_0036617c_0dcf0 asm("iopheap_state");
extern int D_01e38b00_0dcf0 asm("iopheap_rpc_send_buf");
extern char D_01e38a80_0dcf0[] asm("iopheap_rpc_client");
extern int D_01e38ac0_0dcf0 asm("iopheap_rpc_recv_buf");
extern int sceSifCallRpc_0dcf0(void *, int, int, void *, int, void *, int, void *, void *) asm("sceSifCallRpc");
u32_0dcf0 sceSifQueryBlockSize(int a)
{
    if (D_0036617c_0dcf0 < 0)
        return 0;
    D_01e38b00_0dcf0 = a;
    if (sceSifCallRpc_0dcf0(D_01e38a80_0dcf0, 9, 0, &D_01e38b00_0dcf0, 4, &D_01e38ac0_0dcf0, 4, 0, 0) < 0)
        return 0xffffffff;
    return D_01e38ac0_0dcf0;
}

