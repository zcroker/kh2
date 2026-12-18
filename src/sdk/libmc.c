/* Sony PS2 Runtime Library 3.0.2: libmc (libmc.a), 0x2fb928-0x2fd15c. Built with ee-gcc 2.9-991111 -O2 -G0.
 * Third-party code notice: rebuilt to match Sony Computer Entertainment's PS2 SDK library code that
 * the game links. It is not covered by this project's MIT License.
 * Linked unit (linked_units.tsv): the whole object is compiled as one file. Its strings are .rodata
 * at 0x377820; its globals (0x365948-0x365950, 0x1e33480-0x1e34a50) stay retail data and are declared extern.
 * The rpc send buffers are seen with several struct types; those use asm-label aliases of the same symbol. */
/*
 * System overview: Sony PS2 SDK rebuild, libmc: mc_chdir_end_callback, mc_getinfo_end_callback,
 *   mc_read_end_callback, mc_rpc_end_callback, sceMcChangeThreadPriority, sceMcChdir, sceMcClose,
 *   sceMcDelete and 18 more.
 */
typedef unsigned char u8;

struct SemaParam { int currentCount; int maxCount; int initCount; int numWaitThreads; unsigned int attr; unsigned int option; };
/* sceSifClientData of the mcserv rpc server */
typedef struct { int pad[9]; int server; int rest[26]; } McCd;

extern int func_00305620(struct SemaParam *);
extern int func_00305630(int);
extern int func_00305640(int);
extern void func_00305650(int);
extern int func_00305660(int);
extern int func_00305670(int);
extern void func_003058a0(int);
extern int scePrintf(const char *, ...);
extern void sceSifWriteBackDCache(void *, int);
extern void sceSifInitRpc(int);
extern int sceSifBindRpc(McCd *, unsigned int, int);
extern int sceSifCallRpc(void *cd, int fno, int mode, void *send, int ssize, void *recv, int rsize, void *end, void *endp);
extern char *strncpy(char *, const char *, int);
extern unsigned int strlen(char *);
extern char *memcpy(char *, char *, unsigned int);

extern int mc_cur_cmd;
extern int mc_sema_regs;
extern int mc_sema_timer;
extern McCd mc_rpc_client;
extern int mc_rpc_send_buf[];
extern int mc_rpc_recv_buf[];
extern char mc_rpc_data_buf[];
extern char mc_chdir_path_buf[];

extern int sceMcSync(int, int *, int *);
extern void mc_rpc_end_callback(void *);

/* 0x2fb928 sceMcInit */
int sceMcInit(void)
{
    struct SemaParam sp;
    int i, j, r;
    i = 0;
    if (mc_sema_regs < 0) {
        sp.initCount = 1;
        sp.maxCount = 1;
        sp.option = (unsigned int)"sceMc_sema_regs";
        mc_sema_regs = func_00305620(&sp);
        if (mc_sema_regs == -1)
            return -101;
        sp.maxCount = 1;
        sp.initCount = 0;
        sp.option = (unsigned int)"sceMc_sema_timer";
        r = func_00305620(&sp);
        mc_sema_timer = r;
        if (r == -1) {
            func_00305630(mc_sema_regs);
            mc_sema_regs = r;
            return -101;
        }
    }
    sceMcSync(0, 0, 0);
    func_00305660(mc_sema_regs);
    sceSifInitRpc(0);
    for (;;) {
        if (sceSifBindRpc(&mc_rpc_client, 0x80000400, 0) < 0) {
            scePrintf("bind error libmc \n");
            while (1)
                ;
        }
        if (mc_rpc_client.server != 0)
            break;
        for (j = 0; j < 0x100000; j++)
            ;
        i++;
        if (i >= 512) {
            scePrintf("bind error libmc \n");
            return -91;
        }
    }
    r = sceSifCallRpc(&mc_rpc_client, 254, 0, mc_rpc_send_buf, 48, mc_rpc_recv_buf, 12, 0, 0);
    func_00305640(mc_sema_regs);
    if (r < 0) {
        mc_rpc_client.server = 0;
        return -91;
    }
    if (mc_rpc_recv_buf[1] < 522) {
        scePrintf("libmc: too old release of mcserv.irx\n");
        mc_rpc_client.server = 0;
        return -120;
    }
    if (mc_rpc_recv_buf[2] < 526) {
        scePrintf("libmc: too old release of mcman.irx\n");
        mc_rpc_client.server = 0;
        return -121;
    }
    return mc_rpc_recv_buf[0];
}

/* 0x2fbb50 sceMcEnd */
int sceMcEnd(void)
{
    if (mc_sema_regs >= 0) {
        sceMcSync(0, 0, 0);
        func_00305630(mc_sema_regs);
        mc_sema_regs = -1;
        func_00305630(mc_sema_timer);
    }
    return 1;
}

/* 0x2fbba8 (gap) rpc end callback: wake sceMcSync */
void mc_rpc_end_callback(void *p)
{
    func_00305650(mc_sema_timer);
}

/* 0x2fbbb8 (gap) rpc 20 */
typedef struct { int x0; int pad[3]; int x10; int x14; } K_fbbb8;
extern K_fbbb8 D_01e33500_k asm("mc_rpc_send_buf");
int sceMcChangeThreadPriority(int a)
{
    if (mc_rpc_client.server == 0) return -100;
    if (func_00305670(mc_sema_regs) < 0) return -200;
    D_01e33500_k.x14 = a;
    if (sceSifCallRpc(&mc_rpc_client, 20, 1, &D_01e33500_k, 48, mc_rpc_recv_buf, 4, mc_rpc_end_callback, 0) != 0) {
        func_00305640(mc_sema_regs);
        return -91;
    }
    mc_cur_cmd = 20;
    return 0;
}

/* 0x2fbc78 rpc 21 (synchronous) */
int sceMcGetSlotMax(int x)
{
    if (!mc_rpc_client.server)
        return -100;
    if (func_00305670(mc_sema_regs) < 0)
        return -200;
    mc_rpc_send_buf[1] = x;
    if (sceSifCallRpc(&mc_rpc_client, 21, 0, mc_rpc_send_buf, 48, mc_rpc_recv_buf, 4, 0, 0)) {
        func_00305640(mc_sema_regs);
        return -91;
    }
    func_00305640(mc_sema_regs);
    return mc_rpc_recv_buf[0];
}

/* 0x2fbd38 sceMcOpen */
typedef struct { int port; int slot; int c; int d; void *e; char name[1024]; } SendDir;
extern SendDir mc_rpc_name_buf;
int sceMcOpen(int port, int slot, const char *name, int mode)
{
    if (mc_rpc_client.server == 0)
        return -100;
    if (func_00305670(mc_sema_regs) < 0)
        return -200;
    if (name == 0 || *name == 0) {
        func_00305640(mc_sema_regs);
        return -210;
    }
    strncpy(mc_rpc_name_buf.name, name, 1023);
    mc_rpc_name_buf.port = port;
    mc_rpc_name_buf.c = mode;
    mc_rpc_name_buf.slot = slot;
    mc_rpc_name_buf.name[1023] = 0;
    if (sceSifCallRpc(&mc_rpc_client, 2, 1, &mc_rpc_name_buf, 1044, mc_rpc_recv_buf, 4, mc_rpc_end_callback, 0)) {
        func_00305640(mc_sema_regs);
        return -91;
    }
    mc_cur_cmd = 2;
    return 0;
}

/* 0x2fbe60 sceMcMkdir */
extern int func_002fbd38_i(int, int, int, int) asm("sceMcOpen");
int sceMcMkdir(int a, int b, int c)
{
    int r = func_002fbd38_i(a, b, c, 64);
    if (!r)
        mc_cur_cmd = 11;
    return r;
}

/* 0x2fbe98 sceMcClose */
int sceMcClose(int x)
{
    if (!mc_rpc_client.server)
        return -100;
    if (func_00305670(mc_sema_regs) < 0)
        return -200;
    mc_rpc_send_buf[0] = x;
    if (sceSifCallRpc(&mc_rpc_client, 3, 1, mc_rpc_send_buf, 48, mc_rpc_recv_buf, 4, mc_rpc_end_callback, 0)) {
        func_00305640(mc_sema_regs);
        return -91;
    }
    mc_cur_cmd = 3;
    return 0;
}

/* 0x2fbf58 sceMcSeek */
int sceMcSeek(int a, int b, int c)
{
    if (mc_rpc_client.server == 0) return -100;
    if (func_00305670(mc_sema_regs) < 0) return -200;
    D_01e33500_k.x0 = a;
    D_01e33500_k.x10 = b;
    D_01e33500_k.x14 = c;
    if (sceSifCallRpc(&mc_rpc_client, 4, 1, &D_01e33500_k, 48, mc_rpc_recv_buf, 4, mc_rpc_end_callback, 0) != 0) {
        func_00305640(mc_sema_regs);
        return -91;
    }
    mc_cur_cmd = 4;
    return 0;
}

/* 0x2fc038 (gap) sceMcRead end callback: copy the unaligned head and tail bytes to the caller's buffer
   (cached and uncached views), then wake sceMcSync */
typedef struct { int n1; int n2; u8 *d1; u8 *d2; u8 b1[64]; u8 b2[64]; } McRd;
void mc_read_end_callback(void *arg)
{
    McRd *p = (McRd *)((unsigned int)arg | 0x20000000);
    int i;
    u8 *d, *u;
    if (p->n1) {
        d = p->d1;
        u = (u8 *)((unsigned int)d | 0x20000000);
        for (i = 0; i < p->n1; i++)
            *u++ = *d++ = p->b1[i];
    }
    if (p->n2) {
        d = p->d2;
        u = (u8 *)((unsigned int)d | 0x20000000);
        for (i = 0; i < p->n2; i++)
            *u++ = *d++ = p->b2[i];
    }
    func_00305650(mc_sema_timer);
}

/* 0x2fc0e8 sceMcRead */
typedef struct { int a; int b; int c; int size; int d; int e; void *buf; void *rdata; int pad[4]; } Send_c0e8;
extern Send_c0e8 D_01e33500_s asm("mc_rpc_send_buf");
int sceMcRead(int a, void *buf, int size)
{
    if (mc_rpc_client.server == 0)
        return -100;
    if (func_00305670(mc_sema_regs) < 0)
        return -200;
    D_01e33500_s.a = a;
    D_01e33500_s.buf = buf;
    D_01e33500_s.size = size;
    D_01e33500_s.rdata = mc_rpc_data_buf;
    sceSifWriteBackDCache(buf, size);
    sceSifWriteBackDCache(mc_rpc_data_buf, 192);
    if (sceSifCallRpc(&mc_rpc_client, 5, 1, &D_01e33500_s, 48, mc_rpc_recv_buf, 4, mc_read_end_callback, mc_rpc_data_buf)) {
        func_00305640(mc_sema_regs);
        return -91;
    }
    mc_cur_cmd = 5;
    return 0;
}

/* 0x2fc200 sceMcWrite */
struct StRq { int a; int x4; int x8; int rest; int x10; unsigned int n; u8 *ptr; int x1c; u8 data[16]; };
extern struct StRq D_01e33500_q asm("mc_rpc_send_buf");
int sceMcWrite(int a, u8 *buf, int size)
{
    unsigned int i;
    struct StRq *q;
    if (mc_rpc_client.server == 0) return -100;
    if (func_00305670(mc_sema_regs) < 0) return -200;
    q = &D_01e33500_q;
    D_01e33500_q.a = a;
    if (size <= 16) {
        q->n = size;
        q->rest = 0;
        q->ptr = 0;
    } else {
        int n = ((unsigned int)(buf - 1) & 0xfffffff0) + 16 - (unsigned int)buf;
        q->n = n;
        q->rest = size - n;
        q->ptr = buf + n;
    }
    for (i = 0; i < D_01e33500_q.n; i++)
        D_01e33500_q.data[i] = buf[i];
    func_003058a0(0);
    if (sceSifCallRpc(&mc_rpc_client, 6, 1, &D_01e33500_q, 48, mc_rpc_recv_buf, 4, mc_rpc_end_callback, 0) != 0) {
        func_00305640(mc_sema_regs);
        return -91;
    }
    mc_cur_cmd = 6;
    return 0;
}

/* 0x2fc378 sceMcSync */
int sceMcSync(int mode, int *cmd, int *result)
{
    int busy;
    if (!mc_cur_cmd)
        return -1;
    busy = 0;
    if (func_00305670(mc_sema_timer) < 0)
        busy = 1;
    if (mode == 0 && busy) {
        func_00305660(mc_sema_timer);
        busy = 0;
    }
    busy = !busy;
    if (cmd)
        *cmd = mc_cur_cmd;
    if (busy) {
        mc_cur_cmd = 0;
        if (result)
            *result = mc_rpc_recv_buf[0];
        func_00305640(mc_sema_regs);
    }
    return busy;
}

/* 0x2fc440 (gap) sceMcGetInfo end callback: store type, free and format, then wake sceMcSync */
typedef struct { int type; int free; int pad[34]; int format; } McInfoRd;
extern int *mc_getinfo_type_ptr;
extern int *mc_getinfo_free_ptr;
extern int *mc_getinfo_format_ptr;
void mc_getinfo_end_callback(McInfoRd *p)
{
    p = (McInfoRd *)((unsigned int)p | 0x20000000);
    if (mc_getinfo_type_ptr) *mc_getinfo_type_ptr = p->type;
    if (mc_getinfo_free_ptr) *mc_getinfo_free_ptr = p->free;
    if (mc_getinfo_format_ptr) *mc_getinfo_format_ptr = p->format;
    func_00305650(mc_sema_timer);
}

/* 0x2fc498 sceMcGetInfo */
typedef struct { int pad0; int a; int b; int c; int d; int e; int pad18; void *buf; } Rpc_c498;
extern Rpc_c498 D_01e33500_r asm("mc_rpc_send_buf");
extern int D_01e334a8_i asm("mc_getinfo_type_ptr");
extern int D_01e334ac_i asm("mc_getinfo_free_ptr");
extern int D_01e334b0_i asm("mc_getinfo_format_ptr");
int sceMcGetInfo(int a0, int a1, int a2, int a3, int a4)
{
    if (mc_rpc_client.server == 0)
        return -100;
    if (func_00305670(mc_sema_regs) < 0)
        return -200;
    D_01e33500_r.a = a0;
    D_01e33500_r.b = a1;
    D_01e33500_r.buf = mc_rpc_data_buf;
    if (a2) D_01e33500_r.e = 1; else D_01e33500_r.e = 0;
    if (a3) D_01e33500_r.d = 1; else D_01e33500_r.d = 0;
    if (a4) D_01e33500_r.c = 1; else D_01e33500_r.c = 0;
    D_01e334a8_i = a2;
    D_01e334ac_i = a3;
    D_01e334b0_i = a4;
    sceSifWriteBackDCache(mc_rpc_data_buf, 192);
    if (sceSifCallRpc(&mc_rpc_client, 1, 1, &D_01e33500_r, 48, mc_rpc_recv_buf, 4, mc_getinfo_end_callback, mc_rpc_data_buf) != 0) {
        func_00305640(mc_sema_regs);
        return -91;
    }
    mc_cur_cmd = 1;
    return 0;
}

/* 0x2fc618 sceMcUdCheckNewCard */
int sceMcUdCheckNewCard(void)
{
    if (sceSifCallRpc(&mc_rpc_client, 0x35, 0, mc_rpc_send_buf, 0x30, mc_rpc_recv_buf, 4, mc_rpc_end_callback, 0) != 0) {
        scePrintf("sceMcUdCheckNewCard RPC faild\n");
        return -91;
    }
    return mc_rpc_recv_buf[0];
}

/* 0x2fc688 sceMcGetDir */
typedef struct { int port; int slot; int mode; int maxent; void *table; char name[1024]; } McArg;
extern McArg D_01e33530_m asm("mc_rpc_name_buf");
extern void mc_chdir_end_callback(char *);
int sceMcGetDir(int port, int slot, const char *name, int mode, int maxent, void *table)
{
    if (!mc_rpc_client.server)
        return -100;
    if (func_00305670(mc_sema_regs) < 0)
        return -200;
    if (name == 0 || *name == 0) {
        func_00305640(mc_sema_regs);
        return -210;
    }
    D_01e33530_m.port = port;
    D_01e33530_m.slot = slot;
    D_01e33530_m.mode = mode;
    D_01e33530_m.maxent = maxent;
    D_01e33530_m.table = table;
    strncpy(D_01e33530_m.name, name, 1023);
    D_01e33530_m.name[1023] = 0;
    if (maxent >= 0)
        sceSifWriteBackDCache(table, maxent << 6);
    if (sceSifCallRpc(&mc_rpc_client, 13, 1, &D_01e33530_m, 1044, mc_rpc_recv_buf, 4, mc_rpc_end_callback, 0)) {
        func_00305640(mc_sema_regs);
        return -91;
    }
    mc_cur_cmd = 13;
    return 0;
}

/* 0x2fc7d8 sceMcChdir end callback: copy the new path to the caller */
void mc_chdir_end_callback(char *buf)
{
    unsigned int n;
    if (buf) {
        if (strlen((char *)((int)mc_chdir_path_buf | 0x20000000)) < 0x400) n = strlen((char *)((int)mc_chdir_path_buf | 0x20000000));
        else n = 0x3ff;
        memcpy(buf, (char *)((int)mc_chdir_path_buf | 0x20000000), n);
        buf[n] = 0;
    }
    func_00305650(mc_sema_timer);
}

/* 0x2fc868 sceMcChdir */
int sceMcChdir(int port, int slot, const char *name, void *endp)
{
    if (!mc_rpc_client.server)
        return -100;
    if (func_00305670(mc_sema_regs) < 0)
        return -200;
    if (name == 0 || *name == 0) {
        func_00305640(mc_sema_regs);
        return -210;
    }
    D_01e33530_m.port = port;
    D_01e33530_m.slot = slot;
    D_01e33530_m.table = mc_chdir_path_buf;
    strncpy(D_01e33530_m.name, name, 1023);
    D_01e33530_m.name[1023] = 0;
    sceSifWriteBackDCache(mc_chdir_path_buf, 1024);
    if (sceSifCallRpc(&mc_rpc_client, 12, 1, &D_01e33530_m, 1044, mc_rpc_recv_buf, 4, mc_chdir_end_callback, endp)) {
        func_00305640(mc_sema_regs);
        return -91;
    }
    mc_cur_cmd = 12;
    return 0;
}

/* 0x2fc9a8 sceMcFormat */
typedef struct { int x0, a, b; int pad[9]; } McArgAB;
extern McArgAB D_01e33500_ab asm("mc_rpc_send_buf");
int sceMcFormat(int a, int b)
{
    if (mc_rpc_client.server == 0)
        return -100;
    if (func_00305670(mc_sema_regs) < 0)
        return -200;
    D_01e33500_ab.a = a;
    D_01e33500_ab.b = b;
    if (sceSifCallRpc(&mc_rpc_client, 16, 1, &D_01e33500_ab, 48, mc_rpc_recv_buf, 4, mc_rpc_end_callback, 0) != 0) {
        func_00305640(mc_sema_regs);
        return -91;
    }
    mc_cur_cmd = 16;
    return 0;
}

/* 0x2fca78 sceMcDelete */
int sceMcDelete(int port, int slot, const char *name)
{
    if (mc_rpc_client.server == 0)
        return -100;
    if (func_00305670(mc_sema_regs) < 0)
        return -200;
    if (name == 0 || *name == 0) {
        func_00305640(mc_sema_regs);
        return -210;
    }
    strncpy(mc_rpc_name_buf.name, name, 1023);
    mc_rpc_name_buf.port = port;
    mc_rpc_name_buf.slot = slot;
    mc_rpc_name_buf.name[1023] = 0;
    mc_rpc_name_buf.c = 0;
    if (sceSifCallRpc(&mc_rpc_client, 15, 1, &mc_rpc_name_buf, 1044, mc_rpc_recv_buf, 4, mc_rpc_end_callback, 0)) {
        func_00305640(mc_sema_regs);
        return -91;
    }
    mc_cur_cmd = 15;
    return 0;
}

/* 0x2fcb98 sceMcFlush */
int sceMcFlush(int x)
{
    if (!mc_rpc_client.server)
        return -100;
    if (func_00305670(mc_sema_regs) < 0)
        return -200;
    mc_rpc_send_buf[0] = x;
    if (sceSifCallRpc(&mc_rpc_client, 10, 1, mc_rpc_send_buf, 48, mc_rpc_recv_buf, 4, mc_rpc_end_callback, 0)) {
        func_00305640(mc_sema_regs);
        return -91;
    }
    mc_cur_cmd = 10;
    return 0;
}

/* 0x2fcc58 sceMcSetFileInfo */
typedef struct { char b[64]; } McInfo;
extern McInfo mc_rpc_info_buf;
int sceMcSetFileInfo(int port, int slot, const char *name, McInfo *info, unsigned int flags)
{
    if (mc_rpc_client.server == 0)
        return -100;
    if (func_00305670(mc_sema_regs) < 0)
        return -200;
    if (name == 0 || *name == 0) {
        func_00305640(mc_sema_regs);
        return -210;
    }
    flags &= 7;
    mc_rpc_name_buf.port = port;
    mc_rpc_name_buf.slot = slot;
    mc_rpc_name_buf.c = flags;
    mc_rpc_info_buf = *info;
    mc_rpc_name_buf.e = &mc_rpc_info_buf;
    strncpy(mc_rpc_name_buf.name, name, 1023);
    mc_rpc_name_buf.name[1023] = 0;
    func_003058a0(0);
    if (sceSifCallRpc(&mc_rpc_client, 14, 1, &mc_rpc_name_buf, 1044, mc_rpc_recv_buf, 4, mc_rpc_end_callback, 0)) {
        func_00305640(mc_sema_regs);
        return -91;
    }
    mc_cur_cmd = 14;
    return 0;
}

/* 0x2fce28 sceMcRename */
struct RpcSend2 { int a; int b; int c; int pad; void *ptr; char name[1024]; };
struct Name32 { u8 pad[32]; char name[32]; };
extern struct RpcSend2 D_01e33530_r2 asm("mc_rpc_name_buf");
extern struct Name32 D_01e334c0_n asm("mc_rpc_info_buf");
int sceMcRename(int a, int b, const char *name, const char *name2)
{
    McCd *cd = &mc_rpc_client;
    struct RpcSend2 *s;
    if (cd->server == 0) return -100;
    if (func_00305670(mc_sema_regs) < 0) return -200;
    if (name == 0 || *name == 0 || name2 == 0) { func_00305640(mc_sema_regs); return -210; }
    s = &D_01e33530_r2;
    D_01e33530_r2.a = a;
    s->b = b;
    s->c = 16;
    strncpy(s->name, name, 1023);
    s->name[1023] = 0;
    strncpy(D_01e334c0_n.name, name2, 32);
    s->ptr = &D_01e334c0_n;
    func_003058a0(0);
    if (sceSifCallRpc(cd, 14, 1, s, 1044, mc_rpc_recv_buf, 4, mc_rpc_end_callback, 0) != 0) {
        func_00305640(mc_sema_regs);
        return -91;
    }
    mc_cur_cmd = 19;
    return 0;
}

/* 0x2fcf80 sceMcUnformat */
int sceMcUnformat(int a, int b)
{
    if (mc_rpc_client.server == 0)
        return -100;
    if (func_00305670(mc_sema_regs) < 0)
        return -200;
    D_01e33500_ab.a = a;
    D_01e33500_ab.b = b;
    if (sceSifCallRpc(&mc_rpc_client, 17, 1, &D_01e33500_ab, 48, mc_rpc_recv_buf, 4, mc_rpc_end_callback, 0) != 0) {
        func_00305640(mc_sema_regs);
        return -91;
    }
    mc_cur_cmd = 17;
    return 0;
}

/* 0x2fd050 sceMcGetEntSpace: rpc 18 (a, b, name) */
struct RpcSend { int a; int b; u8 pad[12]; char name[1024]; };
extern struct RpcSend D_01e33530_e asm("mc_rpc_name_buf");
int sceMcGetEntSpace(int a, int b, const char *name)
{
    if (mc_rpc_client.server == 0) return -100;
    if (func_00305670(mc_sema_regs) < 0) return -200;
    if (name == 0 || *name == 0) { func_00305640(mc_sema_regs); return -210; }
    D_01e33530_e.a = a;
    D_01e33530_e.b = b;
    strncpy(D_01e33530_e.name, name, 1023);
    D_01e33530_e.name[1023] = 0;
    if (sceSifCallRpc(&mc_rpc_client, 18, 1, &D_01e33530_e, 1044, mc_rpc_recv_buf, 4, mc_rpc_end_callback, 0) != 0) {
        func_00305640(mc_sema_regs);
        return -91;
    }
    mc_cur_cmd = 18;
    return 0;
}
