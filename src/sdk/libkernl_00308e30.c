/* libkernl_00308e30.c: Sony PS2 Runtime Library 3.0.0 libkernl: sifrpc (RPC end command handler), 0x308e30-0x308f00.
 * ee-gcc 2.9-991111 -O2 -G0, linked unit (part of an original object: the syscall stubs and hand-written
 * functions around it stay outside). Third-party code notice: this is a routine from Sony Computer
 * Entertainment's PlayStation 2 Runtime Library that the game links, rebuilt to match. It is not covered by
 * this project's MIT License. */

typedef struct {
    void *pkt_addr;          /* +0 */
    int unk04;
    int sema;                /* +8 */
    int unk0c[2];
    void *buff;              /* +20 */
    void *gp;                /* +24 */
    void (*end_func)(void *); /* +28 */
    void *end_param;         /* +32 */
    void *server;            /* +36 */
} SifRpcClient;

typedef struct {
    int hdr[7];
    SifRpcClient *client;    /* +28 */
    unsigned int cid;        /* +32 */
    void *server;            /* +36 */
    void *buff;              /* +40 */
} SifRpcRendPkt;

extern int iSignalSema(int sema);
extern void sifrpc_free_packet(void *pkt);

/* Run a handler with the $gp it was registered with; returns the previous $gp. */
static inline void *swap_gp(void *gp)
{
    void *old;
    asm volatile("move %0, $gp\n\tmove $gp, %1" : "=&r"(old) : "r"(gp) : "memory");
    return old;
}

/* ---- 0x308e30 */
void sifrpc_request_end(SifRpcRendPkt *req)
{
    SifRpcClient *cd;
    void *gp;

    switch (req->cid) {
    case 0x8000000a: /* RPC call finished */
        cd = req->client;
        if (cd->end_func) {
            gp = swap_gp(cd->gp);
            cd->end_func(cd->end_param);
            swap_gp(gp);
        }
        break;
    case 0x80000009: /* bind finished */
        cd = req->client;
        cd->server = req->server;
        cd->buff = req->buff;
        break;
    case 0x8000000c: /* remote data read finished: nothing to store */
        break;
    }
    cd = req->client;
    if (cd->sema >= 0)
        iSignalSema(cd->sema);
    sifrpc_free_packet(cd->pkt_addr);
    cd->pkt_addr = 0;
}
