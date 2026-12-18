/* libkernl_003086b8.c: Sony PS2 Runtime Library 3.0.0 libkernl: sifcmd (sceSifAddCmdHandler), 0x3086b8-0x308730.
 * ee-gcc 2.9-991111 -O2 -G0, linked unit (part of an original object: the syscall stubs and hand-written
 * functions around it stay outside). Third-party code notice: this is a routine from Sony Computer
 * Entertainment's PlayStation 2 Runtime Library that the game links, rebuilt to match. It is not covered by
 * this project's MIT License. */
/*
 * System overview: Sony PS2 SDK rebuild, libkernl: sceSifAddCmdHandler.
 */

/* One command handler slot: function, its argument and the caller's $gp (restored when the handler runs). */
typedef struct {
    void (*func)(void *, void *);
    void *data;
    void *gp;
} SifCmdHandler;

/* Sony keeps the handler tables as untyped pointers, so a store to a slot's data field may alias them
 * (strict aliasing): that is why the table pointer is read again before the $gp store. */
typedef struct {
    void *pktbuf;
    int unk04[2];
    void *sys_cmd_buffer;   /* +12 */
    int sys_cmd_buffer_len; /* +16 */
    void *usr_cmd_buffer;   /* +20 */
    int usr_cmd_buffer_len; /* +24 */
} SifCmdData;
extern SifCmdData sif_cmd_data;

/* ---- 0x3086b8 */
void sceSifAddCmdHandler(unsigned int cid, void (*func)(void *, void *), void *data)
{
    void *gp;

    if (cid & 0x80000000) {
        ((SifCmdHandler *)sif_cmd_data.sys_cmd_buffer)[cid & 0x7fffffff].func = func;
        ((SifCmdHandler *)sif_cmd_data.sys_cmd_buffer)[cid & 0x7fffffff].data = data;
        asm volatile("move %0, $gp" : "=r"(gp));
        ((SifCmdHandler *)sif_cmd_data.sys_cmd_buffer)[cid & 0x7fffffff].gp = gp;
    } else {
        ((SifCmdHandler *)sif_cmd_data.usr_cmd_buffer)[cid].func = func;
        ((SifCmdHandler *)sif_cmd_data.usr_cmd_buffer)[cid].data = data;
        asm volatile("move %0, $gp" : "=r"(gp));
        ((SifCmdHandler *)sif_cmd_data.usr_cmd_buffer)[cid].gp = gp;
    }
}
