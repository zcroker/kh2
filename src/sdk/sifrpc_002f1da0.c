/* Sony PS2 Runtime Library: the SIF RPC client of sifrpc_002f1b48.c, its last part 0x2f1da0-0x2f1e18: the
 * sync/check entry and the end-of-call callback. Built with ee-gcc 2.96 -O2.
 * Third-party code notice: rebuilt to match Sony Computer Entertainment's PS2 SDK library code that
 * the game links. It is not covered by this project's MIT License.
 * Linked unit (linked_units.tsv, cc=ee-gcc2.96 -G8). The semaphore id rpc210_sema is small data, read
 * gp-relative (gp-0x1d20), as in sifrpc_002f1b48.c. */
/*
 * System overview: Sony PS2 SDK rebuild, library: rpc210_end_callback, rpc210_sync.
 */
typedef struct { int pad[9]; int serve; } ClientData;

extern int SignalSema(int);
extern int iSignalSema(int);
extern int WaitSema(int);
extern int sceSifCheckStatRpc(ClientData *);

extern ClientData rpc210_client;

extern int rpc210_sema;

int rpc210_sync(int mode)
{
    switch (mode) {
    case 0:
        WaitSema(rpc210_sema);
        SignalSema(rpc210_sema);
        return 0;
    case 1:
        return sceSifCheckStatRpc(&rpc210_client);
    }
    return -1;
}

void rpc210_end_callback(void *p)
{
    iSignalSema(rpc210_sema);
}
