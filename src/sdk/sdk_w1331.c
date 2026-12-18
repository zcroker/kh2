/* libkernl (sifcmd) and misc Sony PS2 Runtime Library 3.0.0 */
/*
 * System overview: Sony PS2 SDK rebuild, libkernl.
 */
typedef struct { unsigned int src; unsigned int dest; int size; unsigned int attr; } Dma;
typedef struct { unsigned int size; unsigned int dest; int cid; unsigned int opt; } Hdr;
extern void sceSifWriteBackDCache(void *, int);
extern int func_003059f0(Dma *, int);
extern int func_003059e0(Dma *, int);
extern unsigned int D_01e357e0;
unsigned int sif_send_cmd_common(int cid, int mode, Hdr *pkt, unsigned int pktsize, void *src, void *dest, int size);  // 0x00308780: definition moved into src/sdk/libkernl_00308730.c

/* libkernl sifrpc: sceSifBindRpc */
typedef struct { int count; int max_count; int init_count; int wait_threads; unsigned int attr; unsigned int option; } SemaParam;
typedef struct { void *pkt_addr; int rpc_id; int sema_id; int mode; int command; int buf; int cbuf; int end_func; int end_param; int server; } RpcClient;
typedef struct { int hdr[4]; int rec_id; int pkt_addr; int rpc_id; int client; int fno; } BindPkt;
extern BindPkt *sifrpc_get_packet(void *);
extern void sifrpc_free_packet(void *);
extern int sceSifSendCmd(unsigned int, void *, int, void *, void *, int);
extern int func_00305630(int);
extern int func_00305660(int);
extern char sif_rpc_data[];
extern int func_00305620(SemaParam *);
int sceSifBindRpc(RpcClient *cd, int sid, int mode);  // 0x003092d8: definition moved into src/sdk/libkernl_00308f00.c

/* libkernl fileio (sif rpc client) */
extern int iob_count_used(void);
extern int fileio_lock(int);
extern void fileio_unlock(void);
extern void fileio_init(void);
extern int fileio_check_version(void);
extern int fileio_call_rpc_retry(void *cd, int fno, int mode, void *send, int ssize, void *recv, int rsize, void *end, void *endp, int noretry);
extern int fileio_initialized;
extern int fileio_rpc_send_buf[];
extern char fileio_rpc_recv_buf[];
extern char fileio_rpc_client[];
int fileio_rpc_cmd_fe(unsigned int addr, unsigned int size);  // 0x0030a6c8: definition moved into src/sdk/filestub.c

typedef struct { int fd; int valid; } FioFile;
extern FioFile *iob_get(int);
int sceDread(int fd, void *buf);  // 0x0030c388: definition moved into src/sdk/filestub.c

/* libkernl timer: InitTimer */
typedef struct TBlk { struct TBlk *next; int pad[15]; } TBlk;
typedef struct { unsigned long long x0; int handler; int xc; int count; TBlk *free; int x18; } TMgr;
extern TMgr timer_mgr;
extern TBlk timer_counter_pool[128];
extern void memset(void *, int, int);
extern void timer_alarm_init(void);
extern int func_00305310(int, void *, int, void *);
extern int timer_intc_handler();
extern int DIntr(void);
extern void EIntr(void);
extern void SetT2_COUNT(int);
extern void SetT2_MODE(int);
extern void SetT2_COMP(int);
extern void EnableIntc(int);
int InitTimer(int mode);  // 0x0030f6c0: definition moved into src/sdk/libkernl_0030f688.c

/* libkernl sif: sceSifResetIop */
typedef struct { unsigned int psize:8; unsigned int dsize:24; unsigned int dest; unsigned int cid; unsigned int opt; } RHdr;
typedef struct { RHdr hdr; int arglen; int mode; char arg[80]; } ResetPkt;
extern ResetPkt iop_reset_packet __attribute__((aligned(64)));
extern void run_gp_callback_table(int, int);
extern void func_003058f0(void);
extern unsigned int func_00305a30(int);
extern void func_00305a20(unsigned int, unsigned int);
int sceSifResetIop(char *arg, int mode);  // 0x0030ead0: definition moved into src/sdk/iopreset.c

/* libmc */
typedef struct { int pad[9]; int f; } McCd;
typedef struct { int port; int slot; int mode; int maxent; void *table; char name[1024]; } McArg;
extern McCd mc_rpc_client;
extern McArg mc_rpc_name_buf;
extern char mc_chdir_path_buf[];
extern int mc_rpc_recv_buf[];
extern int mc_sema_regs;
extern int mc_cur_cmd;
extern int func_00305670(int);
extern int func_00305640(int);
extern char *strncpy(char *, const char *, int);
extern int sceSifCallRpc(void *cd, int fno, int mode, void *send, int ssize, void *recv, int rsize, void *end, void *endp);
extern void mc_rpc_end_callback(void *);
extern void mc_chdir_end_callback(void *);
int sceMcGetDir(int port, int slot, const char *name, int mode, int maxent, void *table);  // 0x002fc688: definition moved into src/sdk/libmc.c

int sceMcChdir(int port, int slot, const char *name, void *endp);  // 0x002fc868: definition moved into src/sdk/libmc.c

/* libpad2 */
typedef union { struct { unsigned long a:14; unsigned long b:2; unsigned long c:8; unsigned long d:8; } s; int i; } PadCmd;
typedef struct { int x0; int active; char pad[812]; } PadEnt;
extern PadEnt pad2_socket_table[];
extern int pad2_update_dep_number(int);
extern int pad2_has_new_data(int);
extern unsigned char *pad2_newer_read_buffer_256(int);
extern void pad2_clear_read_buffers(int);
extern int sceDbcReceiveData(int, int, int *, unsigned char *);
int scePad2GetState(int port);  // 0x002f6020: definition moved into src/sdk/libpad2.c
