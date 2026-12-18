/* Sony PS2 Runtime Library 3.0.0: libcdvd (libcdvd.a), 0x2f77b0-0x2f8010: the end of the object after
 * sceCdInit (0x2f74c8): sceCdDiskReady (old and new RPC versions), sceCdRead, the S-command
 * wrappers and sceCdChgSys. Built with ee-gcc 2.9-991111 -O2 -G0.
 * Third-party code notice: rebuilt to match Sony Computer Entertainment's PS2 SDK library code that
 * the game links. It is not covered by this project's MIT License.
 * Linked unit (linked_units.tsv): a part of the object, compiled as one file. Its .rodata (the messages) is at
 * 0x376d10; the object's .data and .bss stay outside, reached by name. */
/*
 * System overview: Sony PS2 SDK rebuild, libcdvd: sceCdDiskReady, cdvd_disk_ready_old,
 *   cdvd_scmd34_call, sceCdBreak, sceCdChgSys, sceCdGetError, sceCdRead.
 */
typedef unsigned int u32;
typedef struct { int pad[9]; void *serve; int pad2[6]; } CdClient;
typedef struct { unsigned char trycount, spindlctrl, datapattern, pad; } RMode;
typedef struct { unsigned int lsn, sec; void *buf; unsigned char t, s, d, p; void *ee; void *rd; } RArg;

extern int scePrintf(const char *fmt, ...) asm("scePrintf");
extern int DIntr(void);
extern int EIntr(void);
extern int sceSifBindRpc(CdClient *cd, unsigned int rpc, int mode);
extern int sceSifCallRpc(void *cd, int fno, int mode, void *sb, int ss, void *rb, int rs, void *ef, void *ea);
extern void sceSifWriteBackDCache(void *p, int n);
extern void sceSifInitRpc(int m);
extern int func_00305670(int s);
extern int func_00305640(int s);
extern int cdvd_create_semaphores(void);
extern int cdvd_check_ncmd(int);
extern int sceCdGetReadPos(void);
extern int sceCdSyncS(int m);
extern int cdvd_check_scmd(int);
extern void func_002f6910(void *);

extern int cdvd_debug_level;
extern volatile int cdvd_ncmd_sema;
extern volatile int cdvd_scmd_sema;
extern volatile int cdvd_disk_ready_sema;
extern int cdvd_ncmd_num;
extern int D_00363db8;
extern int cdvd_disk_ready_old_mode;
extern int cdvd_disk_ready_bind_state;
extern int D_00363de0;
extern volatile int D_00363de0_v asm("D_00363de0");
extern RArg cdvd_read_arg;
extern char cdvd_read_ee_buf[];
extern int cdvd_read_rd_word;
extern char cdvd_ncmd_rpc_client[];
extern int cdvd_scmd_recv_buf[4];
extern int D_003653c0[];
extern int cdvd_disk_ready_recv_buf[4];
extern char cdvd_scmd_rpc_client[];
extern int D_00365928;
extern int D_0036592c;
extern int D_00365930;
extern CdClient cdvd_disk_ready_rpc_client;
extern int cdvd_disk_ready_send_buf[4];

int cdvd_disk_ready_old(int mode)
{
    int i;
    int r;
    if (cdvd_debug_level > 0)
        scePrintf("OLD DiskReady Call\n");
    i = DIntr();
    cdvd_disk_ready_old_mode = 1;
    if (i)
        EIntr();
    cdvd_create_semaphores();
    if (cdvd_scmd_sema != func_00305670(cdvd_scmd_sema))
        return 6;
    if (sceCdSyncS(1)) {
        func_00305640(cdvd_scmd_sema);
        if (mode == 8)
            return -1;
        return 6;
    }
    sceSifInitRpc(0);
    if (cdvd_disk_ready_bind_state < 0) {
        while (1) {
            if (sceSifBindRpc(&cdvd_disk_ready_rpc_client, 0x8000059a, 0) < 0) {
                if (cdvd_debug_level > 0)
                    scePrintf("Libcdvd bind err CdDiskReady\n");
                i = 0x100000;
                while (i--)
                    ;
                continue;
            }
            if (cdvd_disk_ready_rpc_client.serve != 0) {
                cdvd_disk_ready_bind_state = 0;
                break;
            }
            i = 0x100000;
            while (i--)
                ;
        }
    }
    cdvd_disk_ready_send_buf[0] = mode;
    sceSifWriteBackDCache(cdvd_disk_ready_send_buf, 4);
    if (sceSifCallRpc(&cdvd_disk_ready_rpc_client, 0, 0, cdvd_disk_ready_send_buf, 4, cdvd_scmd_recv_buf, 4, 0, 0) < 0) {
        func_00305640(cdvd_scmd_sema);
        if (mode == 8)
            return -1;
        return 6;
    }
    if (cdvd_debug_level > 0)
        scePrintf("DiskReady ended\n");
    r = *(int *)((unsigned int)cdvd_scmd_recv_buf | 0x20000000);
    func_00305640(cdvd_scmd_sema);
    return r;
}

/* sceCdDiskReady, new RPC version; falls back to the old one. */
int sceCdDiskReady(int mode) asm("_Z14sceCdDiskReadyjjjj");
int sceCdDiskReady(int mode)
{
    int i, cnt;
    int r;
    if (cdvd_debug_level > 0)
        scePrintf("NEW DiskReady Call\n");
    cdvd_create_semaphores();
    if (cdvd_disk_ready_sema != func_00305670(cdvd_disk_ready_sema)) {
        if (mode == 8)
            return -1;
        return 6;
    }
    sceSifInitRpc(0);
    cnt = 0;
    if (cdvd_disk_ready_bind_state < 0) {
        while (1) {
            if (sceSifBindRpc(&cdvd_disk_ready_rpc_client, 0x8000059c, 0) < 0) {
                if (cdvd_debug_level > 0)
                    scePrintf("Libcdvd bind err CdDiskReady\n");
                i = 0x100000;
                while (i--)
                    ;
                continue;
            }
            if (cdvd_disk_ready_rpc_client.serve != 0) {
                cdvd_disk_ready_bind_state = 0;
                break;
            }
            if (cnt >= 17) {
                func_00305640(cdvd_disk_ready_sema);
                return cdvd_disk_ready_old(mode);
            }
            i = 0x100000;
            while (i--)
                ;
            cnt++;
        }
    }
    i = DIntr();
    cdvd_disk_ready_old_mode = 0;
    if (i)
        EIntr();
    cdvd_disk_ready_send_buf[0] = mode;
    sceSifWriteBackDCache(cdvd_disk_ready_send_buf, 4);
    if (sceSifCallRpc(&cdvd_disk_ready_rpc_client, 0, 0, cdvd_disk_ready_send_buf, 4, cdvd_disk_ready_recv_buf, 4, 0, 0) < 0) {
        func_00305640(cdvd_disk_ready_sema);
        if (mode == 8)
            return -1;
        return 6;
    }
    if (cdvd_debug_level > 0)
        scePrintf("DiskReady ended\n");
    r = *(int *)((unsigned int)cdvd_disk_ready_recv_buf | 0x20000000);
    func_00305640(cdvd_disk_ready_sema);
    return r;
}

/* sceCdRead. The semaphore id cdvd_ncmd_sema is volatile like the flags around it: its load on the failure path stays
 * after both flag stores, and the assembler (as=ee-as row) moves it into the SignalSema jal delay slot. */
int sceCdRead(unsigned int lsn, unsigned int sec, void *buf, RMode *mode)
{
    int size;
    RArg *p = &cdvd_read_arg;
    if (!((*(int*)&D_00363db8) & 1) && sceCdGetReadPos() == 6)
        return 0;
    if (!cdvd_check_ncmd(4))
        return 0;
    p->lsn = lsn;
    p->sec = sec;
    p->buf = buf;
    p->t = mode->trycount;
    p->s = mode->spindlctrl;
    p->d = mode->datapattern;
    p->ee = cdvd_read_ee_buf;
    p->rd = &cdvd_read_rd_word;
    switch (mode->datapattern) {
    case 1: size = sec * 2328; break;
    case 2: size = sec * 2340; break;
    case 0: default: size = sec << 11; break;
    }
    cdvd_read_rd_word = 0;
    if (!((*(volatile int*)&D_00363db8) & 2))
        sceSifWriteBackDCache(buf, size);
    sceSifWriteBackDCache(cdvd_read_ee_buf, 144);
    sceSifWriteBackDCache(p, 24);
    sceSifWriteBackDCache(&cdvd_read_rd_word, 4);
    if (cdvd_debug_level > 0)
        scePrintf("call cdread cmd\n");
    (*(volatile int*)&D_00363de0) = 1;
    (*(volatile int*)&cdvd_ncmd_num) = 1;
    if (sceSifCallRpc(cdvd_ncmd_rpc_client, 1, 1, p, 24, 0, 0, func_002f6910, cdvd_read_ee_buf) < 0) {
        (*(volatile int*)&D_00363de0) = 0;
        (*(volatile int*)&cdvd_ncmd_num) = 0;
        func_00305640(cdvd_ncmd_sema);
        return 0;
    }
    if (cdvd_debug_level > 0)
        scePrintf("cdread end\n");
    return 1;
}

/* The old separate files declared some of the shared names differently; the code follows those types. */
extern void func_00305640_v(int s) asm("func_00305640");
extern int D_00363dac_nv asm("cdvd_scmd_sema");

int sceCdGetError(void)
{
    int r;
    if (!cdvd_check_scmd(3)) return -1;
    if (sceSifCallRpc(cdvd_scmd_rpc_client, 4, 0, 0, 0, cdvd_scmd_recv_buf, 4, 0, 0) < 0) {
        func_00305640_v(D_00363dac_nv);
        return -1;
    }
    r = *(int *)((u32)cdvd_scmd_recv_buf | 0x20000000);
    func_00305640_v(D_00363dac_nv);
    return r;
}

int sceCdBreak(void)
{
    int r;
    if (!cdvd_check_scmd(30))
        return 0;
    D_00363de0_v = 8;
    if (sceSifCallRpc(cdvd_scmd_rpc_client, 22, 0, 0, 0, cdvd_scmd_recv_buf, 4, 0, 0) < 0) {
        func_00305640(cdvd_scmd_sema);
        D_00363de0_v = 0;
        return 0;
    }
    D_00363de0_v = 0;
    r = *(int *)((int)cdvd_scmd_recv_buf | 0x20000000);
    func_00305640(cdvd_scmd_sema);
    return r;
}

int cdvd_scmd34_call(int a)
{
    int r;
    int *p = D_003653c0;
    if (!cdvd_check_scmd(34)) return 0;
    *p = a;
    sceSifWriteBackDCache(p, 4);
    if (sceSifCallRpc(cdvd_scmd_rpc_client, D_00365928, 0, p, D_0036592c, cdvd_scmd_recv_buf, D_00365930, 0, 0) < 0) {
        func_00305640(D_00363dac_nv);
        return 0;
    }
    r = *(int *)((u32)cdvd_scmd_recv_buf | 0x20000000);
    func_00305640(D_00363dac_nv);
    return r;
}

int sceCdChgSys(int a)
{
    scePrintf("sceCdChgSys: Illegal_function_call\n");
    return 2;
}
