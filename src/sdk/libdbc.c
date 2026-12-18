/* Sony PS2 Runtime Library 3.0.2: libdbc (libdbc.a), 0x2f4a20-0x2f5c70. Built with ee-gcc 2.9-991111 -O2 -G0.
 * Third-party code notice: rebuilt to match Sony Computer Entertainment's PS2 SDK library code that
 * the game links. It is not covered by this project's MIT License.
 * Linked unit (linked_units.tsv): the whole object is compiled as one file. Its strings are .rodata
 * at 0x376840; its globals (0x363d10, 0x1e2d980-0x1e2fe48) stay retail data and are declared extern.
 * Some globals are seen with several struct types; those use asm-label aliases of the same symbol. */
/*
 * System overview: Sony PS2 SDK rebuild, libdbc: dbc_debug_printf, dbc_get_port_connection,
 *   dbc_get_work_addr, dbc_rpc_131d_request, sceDbcCreateSocket, sceDbcDeleteSocket, sceDbcEnd,
 *   sceDbcGetDepNumber and 11 more.
 */
typedef struct {
    int command;
    void *buff;
    void *cbuff;
    void (*func)(void *);
    void *para;
    void *paddr;
    int size;
    int sema;
    int mode;
    void *serve;
} DbcClient;
struct DbcSema {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
};
struct B64 { unsigned char b[64]; };

extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern int sceSifBindRpc(DbcClient *, unsigned int, int);
extern int dbc_debug_printf(const char *, ...);
extern int scePrintf(const char *, ...);
extern int func_00305620(struct DbcSema *);
extern int func_00305630(int);
extern int func_00305640(int);
extern int func_00305660(int);
extern void SyncDCache(void *, void *);
extern int sceSifInitRpc(int);
extern int sceSifCheckStatRpc(void *);
extern int DIntr(void);
extern int EIntr(void);
extern int sceDbcSetWorkAddr(void *);

extern int dbc_initialized;
extern int D_00363d14;
extern int dbc_sema;
extern char dbc_rpc_client[];
extern int dbc_rpc_buf[];

int sif_cmd_desc(void)
{
    sceSifCallRpc(dbc_rpc_client, 0x80001363, 0, dbc_rpc_buf, 144, dbc_rpc_buf, 144, 0, 0);
    return dbc_rpc_buf[0];
}

extern DbcClient D_01e2d980_c asm("dbc_rpc_client");
extern DbcClient D_01e2d9d0_c asm("D_01e2d9d0");
extern DbcClient D_01e2d9f8_c[2] asm("D_01e2d9f8");
extern int D_01e2fe00_i[16] asm("dbc_work_area_copy");
extern char D_01e2fd80_c[] asm("dbc_work_area");
/* sceDbcInit: bind the dbcman RPC servers, check the module version, create the semaphore. */
int sceDbcInit(void)
{
    struct DbcSema s;
    int i;
    int v;
    int j;
    if (dbc_initialized == 1)
        return 1;
    dbc_sema = 0;
    sceSifInitRpc(0);
    while (1) {
        if (sceSifBindRpc(&D_01e2d980_c, 0x80001300, 0) < 0)
            {
                dbc_debug_printf("libdbc: bind failed\n");
                return 0;
            }
        if (D_01e2d980_c.serve != 0)
            break;
        i = 0x10000;
        while (i--)
            ;
    }
    v = sif_cmd_desc();
    if ((v >> 4) != 0x31) {
        scePrintf("libdbc: Module version mismatch ");
        scePrintf("[libdbc.a = %d.%02x, dbcman.irx = %d.%02x]\n", 3, 0x10, v >> 8, v & 0xff);
        return 0;
    }
    while (1) {
        if (sceSifBindRpc(&D_01e2d9d0_c, 0x8000131c, 0) < 0)
            {
                dbc_debug_printf("libdbc: bind failed\n");
                return 0;
            }
        if (D_01e2d9d0_c.serve != 0)
            break;
        i = 0x10000;
        while (i--)
            ;
    }
    for (j = 0; j < 2; j++) {
        while (1) {
            if (sceSifBindRpc(&D_01e2d9f8_c[j], 0x8000131e + j, 0) < 0)
                {
                dbc_debug_printf("libdbc: bind failed\n");
                return 0;
            }
            if (D_01e2d9f8_c[j].serve != 0)
                break;
            i = 0x10000;
            while (i--)
                ;
        }
    }
    s.initCount = 1;
    s.maxCount = 127;
    s.option = (unsigned int)"sceDbc_sema";
    dbc_sema = func_00305620(&s);
    if (dbc_sema < 0)
        return 0;
    for (i = 15; i >= 0; i--)
        D_01e2fe00_i[i] = 0;
    dbc_debug_printf("libdbc: SifDmaAddr %08x\n", D_01e2fd80_c);
    sceDbcSetWorkAddr(D_01e2fd80_c);
    dbc_initialized = 1;
    return 1;
}

int sceDbcEnd(void)
{
    if (!dbc_initialized)
        return 0;
    dbc_initialized = 0;
    if (dbc_sema >= 0)
        func_00305630(dbc_sema);
    return 1;
}

int dbc_get_work_addr(void)
{
    if (sceSifCallRpc(dbc_rpc_client, 0x80001305, 0, dbc_rpc_buf, 144, dbc_rpc_buf, 144, 0, 0) < 0)
        return 0;
    return dbc_rpc_buf[1];
}

int sceDbcSetWorkAddr(void *x)
{
    dbc_rpc_buf[1] = (int)x;
    if (sceSifCallRpc(dbc_rpc_client, 0x80001304, 0, dbc_rpc_buf, 144, dbc_rpc_buf, 144, 0, 0) < 0) {
        dbc_debug_printf("sceDbcSetWorkAddr: rpc error\n");
        return 0;
    }
    return dbc_rpc_buf[0];
}

typedef struct { int type; int unit; int a; int b; int c; char name[16]; } DbcSocketParam;
/* RPC packet: the send and receive buffers are pointers, so their stores do not alias the int
   parameter loads (that keeps the original store order). */
typedef struct {
    int type; int unit; int a; int b; int c; char name[16];
    int result; void *sbuf; void *rbuf; int pad[24];
} DbcSocketRpc;
extern DbcSocketRpc D_01e2da80_s asm("dbc_rpc_buf");

/* sceDbcCreateSocket: copies the socket parameters into the RPC packet and calls the IOP. */
int sceDbcCreateSocket(DbcSocketParam *p, void *sbuf, void *rbuf)
{
    int i;
    int r;
    DbcSocketRpc *s;
    if (!dbc_initialized)
        return 0;
    func_00305660(dbc_sema);
    D_01e2da80_s.type = p->type;
    s = &D_01e2da80_s;
    s->sbuf = sbuf;
    s->rbuf = rbuf;
    s->unit = p->unit;
    s->a = p->a;
    s->b = p->b;
    s->c = p->c;
    for (i = 0; i < 16; i++)
        s->name[i] = p->name[i];
    if (sceSifCallRpc(dbc_rpc_client, 0x80001301, 0, &D_01e2da80_s, 144, &D_01e2da80_s, 144, 0, 0) < 0) {
        dbc_debug_printf("sceDbcCreateSocket: rpc error\n");
        func_00305640(dbc_sema);
        return 0;
    }
    r = s->result;
    func_00305640(dbc_sema);
    return r;
}

int sceDbcDeleteSocket(int x)
{
    int r;
    if (!dbc_initialized)
        return 0;
    func_00305660(dbc_sema);
    dbc_rpc_buf[0] = x;
    if (sceSifCallRpc(dbc_rpc_client, 0x80001302, 0, dbc_rpc_buf, 144, dbc_rpc_buf, 144, 0, 0) < 0) {
        dbc_debug_printf("sceDbcDeleteSocket: rpc error\n");
        func_00305640(dbc_sema);
        return 0;
    }
    r = dbc_rpc_buf[1];
    func_00305640(dbc_sema);
    return r;
}

extern struct B64 dbc_work_area;
extern struct B64 dbc_work_area_copy;
int sceDbcGetDepNumber(int port)
{
    int r;
    SyncDCache(&dbc_work_area, (char *)&dbc_work_area + 128);
    DIntr();
    dbc_work_area_copy = dbc_work_area;
    EIntr();
    if (((int *)&dbc_work_area_copy)[port] != 1)
        return -12;
    func_00305660(dbc_sema);
    dbc_rpc_buf[0] = port;
    if (sceSifCallRpc(dbc_rpc_client, 0x80001303, 0, dbc_rpc_buf, 144, dbc_rpc_buf, 144, 0, 0) < 0) {
        dbc_debug_printf("sceDbcGetDepNumber: rpc error\n");
        func_00305640(dbc_sema);
        return 0;
    }
    r = dbc_rpc_buf[1];
    func_00305640(dbc_sema);
    return r;
}

int dbc_get_port_connection(int port)
{
    SyncDCache(&dbc_work_area, (char *)&dbc_work_area + 128);
    DIntr();
    dbc_work_area_copy = dbc_work_area;
    EIntr();
    return ((int *)&dbc_work_area_copy)[port] == 1 ? 1 : 3;
}

int sceDbcInitSocket(int x)
{
    int r;
    func_00305660(dbc_sema);
    dbc_rpc_buf[0] = x;
    if (sceSifCallRpc(dbc_rpc_client, 0x80001315, 0, dbc_rpc_buf, 144, dbc_rpc_buf, 144, 0, 0) < 0) {
        dbc_debug_printf("sceDbcInitSocket: rpc error\n");
        func_00305640(dbc_sema);
        return 0;
    }
    r = dbc_rpc_buf[1];
    func_00305640(dbc_sema);
    return r;
}

int sceDbcResetSocket(int x)
{
    int r;
    func_00305660(dbc_sema);
    dbc_rpc_buf[0] = x;
    if (sceSifCallRpc(dbc_rpc_client, 0x80001316, 0, dbc_rpc_buf, 144, dbc_rpc_buf, 144, 0, 0) < 0) {
        dbc_debug_printf("sceDbcResetSocket: rpc error\n");
        func_00305640(dbc_sema);
        return 0;
    }
    r = dbc_rpc_buf[1];
    func_00305640(dbc_sema);
    return r;
}

int sceDbcGetDeviceStatus(int x)
{
    int r;
    func_00305660(dbc_sema);
    dbc_rpc_buf[0] = x;
    if (sceSifCallRpc(dbc_rpc_client, 0x80001317, 0, dbc_rpc_buf, 144, dbc_rpc_buf, 144, 0, 0) < 0) {
        dbc_debug_printf("sceDbcGetDeviceStatus: rpc error\n");
        func_00305640(dbc_sema);
        return 0;
    }
    r = dbc_rpc_buf[1];
    func_00305640(dbc_sema);
    return r;
}

int dbc_rpc_131d_request(int *p)
{
    int r;
    func_00305660(dbc_sema);
    dbc_rpc_buf[2] = 2;
    dbc_rpc_buf[4] = p[2];
    dbc_rpc_buf[5] = p[3];
    if (sceSifCallRpc(dbc_rpc_client, 0x8000131d, 0, dbc_rpc_buf, 144, dbc_rpc_buf, 144, 0, 0) < 0) {
        dbc_debug_printf("sceDbcGetDeviceStatus: rpc error\n");
        func_00305640(dbc_sema);
        return -1;
    }
    r = dbc_rpc_buf[1];
    func_00305640(dbc_sema);
    return r;
}

typedef struct { int a; int b; int n1; int n2; char s[128]; char r[128]; int res; } Pk;
extern Pk D_01e2da80_p asm("dbc_rpc_buf");
int sceDbcSRData(int a, int b, int *n1, char *s, int *n2, char *r)
{
    int i;
    int res;
    Pk *p;
    func_00305660(dbc_sema);
    p = &D_01e2da80_p;
    p->a = a;
    p->b = b;
    p->n1 = *n1;
    p->n2 = *n2;
    for (i = 0; i < *n1; i++)
        p->s[i] = s[i];
    if (sceSifCallRpc(dbc_rpc_client, 0x80001318, 0, &D_01e2da80_p, 144, &D_01e2da80_p, 144, 0, 0) < 0) {
        dbc_debug_printf("sceDbcSRData: rpc error\n");
        func_00305640(dbc_sema);
        return 0;
    }
    if (p->res >= 0) {
        *n1 = p->n1;
        *n2 = p->n2;
        for (i = 0; i < p->n2; i++)
            r[i] = p->r[i];
    }
    res = p->res;
    func_00305640(dbc_sema);
    return res;
}

typedef struct { int a; int b; int size; unsigned char data[128]; int result; } DbcRecv;
extern DbcRecv D_01e2da80_r asm("dbc_rpc_buf");
int sceDbcSendData(int a, int b, int *size, unsigned char *buf)
{
    DbcRecv *s;
    int r;
    int i;
    func_00305660(dbc_sema);
    s = &D_01e2da80_r;
    D_01e2da80_r.a = a;
    s->b = b;
    s->size = *size;
    for (i = 0; i < *size; i++)
        s->data[i] = buf[i];
    if (sceSifCallRpc(dbc_rpc_client, 0x80001319, 0, &D_01e2da80_r, 144, &D_01e2da80_r, 144, 0, 0) < 0) {
        dbc_debug_printf("sceDbcSendData: rpc error\n");
        func_00305640(dbc_sema);
        return 0;
    }
    if (s->result >= 0)
        *size = s->size;
    r = s->result;
    func_00305640(dbc_sema);
    return r;
}

typedef struct { int a; int b; int n; char buf[180]; } Pkt1951;
extern Pkt1951 D_01e2fc00[];
extern char D_01e2d9f8[][40];
int sceDbcSendData2(int a, int t, int *sz, char *data)
{
    Pkt1951 *p;
    int i;
    if (*sz > 128) {
        dbc_debug_printf("libdbc: SendData2 data length too long [%d]\n", *sz);
        return 0;
    }
    func_00305660(dbc_sema);
    if (++D_00363d14 >= 2)
        D_00363d14 = 0;
    p = &D_01e2fc00[D_00363d14];
    p->a = a;
    p->b = t;
    p->n = *sz;
    for (i = 0; i < *sz; i++)
        p->buf[i] = data[i];
    if (sceSifCheckStatRpc(D_01e2d9f8[D_00363d14]) == 1) {
        dbc_debug_printf("dbcman : SendData2 BUSY\n");
        func_00305640(dbc_sema);
        return 0;
    }
    if (sceSifCallRpc(D_01e2d9f8[D_00363d14], D_00363d14, 1, &D_01e2fc00[D_00363d14], 144, &D_01e2fc00[D_00363d14], 144, 0, 0) < 0) {
        dbc_debug_printf("sceDbcSendData2: rpc error\n");
        func_00305640(dbc_sema);
        return 0;
    }
    func_00305640(dbc_sema);
    return 1;
}

extern char D_01e2d9d0[];
typedef struct { int a; int b; int size; unsigned char data[8324]; } DbcSend3;
extern DbcSend3 D_01e2db40;
int sceDbcSendData3(int a, int b, int *size, unsigned char *buf, void *end)
{
    DbcSend3 *s;
    int i;
    if (*size > 8320) {
        dbc_debug_printf("libdbc: SendData3 data length too long [%d]\n", *size);
        return 0;
    }
    func_00305660(dbc_sema);
    if (sceSifCheckStatRpc(D_01e2d9d0) == 1) {
        dbc_debug_printf("dbcman : SendData3 BUSY\n");
        func_00305640(dbc_sema);
        return 0;
    }
    s = &D_01e2db40;
    D_01e2db40.a = a;
    s->b = b;
    s->size = *size;
    for (i = 0; i < *size; i++)
        s->data[i] = buf[i];
    if (sceSifCallRpc(D_01e2d9d0, 0x8000131c, 1, &D_01e2db40, 8336, &D_01e2db40, 8336, end, 0) < 0) {
        func_00305640(dbc_sema);
        return 0;
    }
    func_00305640(dbc_sema);
    return 1;
}

int sceDbcReceiveData(int a, int b, int *size, unsigned char *buf)
{
    DbcRecv *s;
    int r;
    int i;
    func_00305660(dbc_sema);
    s = &D_01e2da80_r;
    D_01e2da80_r.a = a;
    s->b = b;
    s->size = *size;
    if (sceSifCallRpc(dbc_rpc_client, 0x8000131a, 0, &D_01e2da80_r, 144, &D_01e2da80_r, 144, 0, 0) < 0) {
        dbc_debug_printf("sceDbcReceiveData: rpc error\n");
        func_00305640(dbc_sema);
        return 0;
    }
    if (s->result >= 0) {
        *size = s->size;
        for (i = 0; i < s->size; i++)
            buf[i] = s->data[i];
    }
    r = s->result;
    func_00305640(dbc_sema);
    return r;
}

/* The library's debug print: compiled out, so it only takes its arguments. */
int dbc_debug_printf(const char *fmt, ...)
{
}
