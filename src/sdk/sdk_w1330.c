/* Sony PS2 Runtime Library 3.0.0: libkernl (kernel alarm-list patch, sceSifRebootIop). ee-gcc 2.9-991111 -O2 -G0. */
/*
 * System overview: Sony PS2 SDK rebuild, libkernl: alarm_find_insert_slot.
 */
typedef struct { unsigned short id; short pad; int a, b, c, d; } E20;
extern int alarm_count;
extern E20 alarm_table[];
extern int func_00076038(int, int);
int alarm_find_insert_slot(int arg0, int arg1) {
    int i, j;
    for (i = 0; i < alarm_count; i++) {
        if (arg1 < func_00076038(arg0, alarm_table[i].id)) {
            for (j = alarm_count - 1; j >= i; j--)
                alarm_table[j + 1] = alarm_table[j];
            break;
        }
    }
    return i;
}

extern void scePrintf(const char *, ...);
extern void sceSifInitRpc(int);
extern void sceSifExitRpc(void);
extern int sceSifResetIop(char *, int);
int sceSifRebootIop(char *img);  // 0x0030eca0: definition moved into src/sdk/iopreset.c

typedef struct { int a[9]; void *server; int b[22]; } CD;
typedef struct { int a; int b; int c; int size; int d; int e; void *buf; void *rdata; int pad[4]; } Send;
extern CD mc_rpc_client;
extern Send mc_rpc_send_buf;
extern char mc_rpc_data_buf[];
extern char mc_rpc_recv_buf[];
extern int mc_sema_regs;
extern int mc_cur_cmd;
extern int func_00305670(int);
extern int func_00305640(int);
extern void sceSifWriteBackDCache(void *, int);
extern int sceSifCallRpc(void *cd, unsigned int fno, unsigned int mode, void *send, int ssize, void *recv, int rsize, void *end, void *endp);
extern void mc_read_end_callback(void *);
int sceMcRead(int a, void *buf, int size);  // 0x002fc0e8: definition moved into src/sdk/libmc.c

extern int D_003674b8;
extern int D_00366968[2];
extern void func_0030f280(int, int);
extern int func_0030f240(int, void *, int);
extern int strlen(const char *);
int exec_copy_args(const char *name, int argc, char **argv);  // 0x0030f290: definition moved into src/sdk/libkernl_0030f290.c

typedef struct { int port; int slot; int c; int d; int e; char name[1024]; } SendDir;
extern SendDir mc_rpc_name_buf;
extern char *strncpy(char *, const char *, int);
extern void mc_rpc_end_callback(void *);
int sceMcDelete(int port, int slot, const char *name);  // 0x002fca78: definition moved into src/sdk/libmc.c

int sceMcOpen(int port, int slot, const char *name, int mode);  // 0x002fbd38: definition moved into src/sdk/libmc.c

/* libdbc */
typedef struct { int a; int b; int size; unsigned char data[128]; int result; } DbcRecv;
extern int dbc_sema;
extern char dbc_rpc_client[];
extern DbcRecv dbc_rpc_buf;
extern int func_00305660(int);
extern int func_00305640(int);
extern int dbc_debug_printf(const char *, ...);
int sceDbcSendData(int a, int b, int *size, unsigned char *buf);  // 0x002f56e8: definition moved into src/sdk/libdbc.c

int sceDbcReceiveData(int a, int b, int *size, unsigned char *buf);  // 0x002f5b20: definition moved into src/sdk/libdbc.c
