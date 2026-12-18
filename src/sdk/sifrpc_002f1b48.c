/* Sony PS2 Runtime Library: a SIF RPC client (server id 0x80000210), 0x2f1b48-0x2f1e18: bind (0x2f1b48), three
 * calls (0x2f1c60, 0x2f1cc0, 0x2f1d30), the sync/check entry (0x2f1da0) and the end-of-call callback (0x2f1e00).
 * Built with ee-gcc 2.96 -O2 -G8 (branch-likely, the `i = 0x10000; while (i--);` delay unrolled by 4), not 2.9.
 * Third-party code notice: rebuilt to match Sony Computer Entertainment's PS2 SDK library code that
 * the game links. It is not covered by this project's MIT License.
 * Linked unit (linked_units.tsv, cc=ee-gcc2.96 -G8), the first part of the object: 0x2f1b48-0x2f1cc0. 0x2f1cc0
 * and 0x2f1d30 are sifrpc_002f1cc0.c / sifrpc_002f1d30.c and 0x2f1da0-0x2f1e18 is sifrpc_002f1da0.c (all -G8 rows).
 * Its .rodata (the two error strings) is at 0x3762a0. The semaphore id rpc210_sema is a small-data variable, read
 * gp-relative (GPREL16 against kh2.ld's _gp, gp-0x1d20). The client data (0x1e2d900) and the send buffer
 * (0x1e2d940) by name. */
/*
 * System overview: Sony PS2 SDK rebuild, SIF RPC client: rpc210_call_cmd1, rpc210_client_bind.
 */
typedef struct { int currentCount; int maxCount; int initCount; int numWaitThreads; unsigned int attr; unsigned int option; } SemaParam;
typedef struct { int pad[9]; int serve; } ClientData;

extern int CreateSema(SemaParam *);
extern int WaitSema(int);
extern int printf(const char *, ...);
extern void sceSifInitRpc(int);
extern int func_003092d8(ClientData *, unsigned int, int);
extern int func_003094b8(ClientData *, int, int, void *, int, void *, int, void (*)(void *), void *);

extern ClientData rpc210_client;
extern int rpc210_send_buf[16];

extern int rpc210_sema;

void rpc210_end_callback(void *);

int rpc210_client_bind(void)
{
    SemaParam s;
    int i;
    s.initCount = 1;
    s.maxCount = 1;
    rpc210_sema = CreateSema(&s);
    if (rpc210_sema == -1) {
        printf("CreateSema Error\n");
        while (1) ;
    }
    sceSifInitRpc(0);
    while (1) {
        if (func_003092d8(&rpc210_client, 0x80000210, 0) < 0) {
            printf("bind errr\n");
            while (1) ;
        }
        if (rpc210_client.serve != 0) break;
        i = 0x10000;
        while (i--) ;
    }
    return 0;
}

int rpc210_call_cmd1(void *r)
{
    WaitSema(rpc210_sema);
    return func_003094b8(&rpc210_client, 1, 1, rpc210_send_buf, 32, r, 32, rpc210_end_callback, 0);
}
