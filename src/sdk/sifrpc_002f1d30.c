/* Sony PS2 Runtime Library: SIF RPC client call 3 (0x2f1d30), part of the client at 0x2f1b48-0x2f1e18
 * (see sifrpc_002f1b48.c). Built with ee-gcc 2.96 -O2 -G8: the semaphore id is a small-data variable at
 * 0x378ae0, read gp-relative (lw -7456(gp)). The row's -G8 flag makes the compiler emit that; kh2.ld's
 * _gp is the game's gp (0x37a800 when nothing moved), so the GPREL16 relocation resolves to the original offset.
 * Third-party code notice: rebuilt to match Sony Computer Entertainment's PS2 SDK library code that
 * the game links. It is not covered by this project's MIT License. */
/*
 * System overview: Sony PS2 SDK rebuild, SIF RPC client: rpc210_call_cmd3.
 */
typedef struct { int pad[9]; int serve; } ClientData;

extern int WaitSema(int);
extern int func_003094b8(ClientData *, int, int, void *, int, void *, int, void (*)(void *), void *);
void rpc210_end_callback(void *);

extern int rpc210_sema;
extern ClientData rpc210_client;
extern int rpc210_send_buf[16];

int rpc210_call_cmd3(int a, void *r)
{
    WaitSema(rpc210_sema);
    rpc210_send_buf[0] = a;
    return func_003094b8(&rpc210_client, 3, 1, rpc210_send_buf, 32, r, 32, rpc210_end_callback, 0);
}
