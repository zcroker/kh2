/* glue.c: Sony PS2 Runtime Library 3.0.0 libkernl, the newlib system-call glue (part of the object from 0x305be8:
 * write/read through the Deci2 TTY, the stubs, sbrk, isatty, fstat, getpid, kill). ee-gcc 2.9-991111 -O2 -G0.
 * Linked unit 0x305be8-0x305e70 (the object starts earlier: 0x305aa0, 0x305ab0 and whole-asm 0x305b40 stay outside).
 * Third-party code notice: this is a routine from Sony Computer Entertainment's PlayStation 2 Runtime Library that
 * the game links, rebuilt to match. It is not covered by this project's MIT License. */
/*
 * System overview: Sony PS2 SDK rebuild, libkernl: glue_close, glue_fstat, glue_getpid,
 *   glue_isatty, glue_kill, glue_lseek, glue_open, glue_read and 4 more.
 */
extern int deci2_tty_open(void);
extern int deci2_tty_write(int a, int b);
extern int deci2_tty_read(int a, int b);
extern int *__errno(void);
extern unsigned int func_00305600(void);
extern void thread_exit(int);
extern int deci2_tty_opened;
extern char *D_003660cc;

int glue_write(int fd, int a, int b)
{
    if (fd != 1 && fd != 2)
        goto fail;
    if (deci2_tty_opened == 0) {
        if (deci2_tty_open() == 0)
            goto fail;
        deci2_tty_opened = 1;
    }
    return deci2_tty_write(a, b);
fail:
    return -1;
}

int glue_read(int fd, int a, int b)
{
    if (fd != 0)
        goto fail;
    if (deci2_tty_opened == 0) {
        if (deci2_tty_open() == 0)
            goto fail;
        deci2_tty_opened = 1;
    }
    return deci2_tty_read(a, b);
fail:
    return -1;
}

int glue_open(void) { *__errno() = 5; return -1; }

int glue_close(int fd) { return -1; }

int func_00305d10(void) { return -1; }

int glue_lseek(int fd, int off, int whence) { return -1; }

void *sbrk(int incr)
{
    int st, x;
    char *old, *nw;
    asm volatile("mfc0 %0, $12" : "=r"(st));
    st &= 0x10000;
    if (st) {
        do {
            asm volatile("di");
            asm volatile("sync.p");
            asm volatile("mfc0 %0, $12" : "=r"(x));
        } while (x & 0x10000);
    }
    nw = D_003660cc + incr;
    if (func_00305600() < (unsigned int)nw) {
        *__errno() = 12;
        if (st)
            asm volatile("ei");
        return (void *)-1;
    }
    old = D_003660cc;
    D_003660cc = nw;
    if (st)
        asm volatile("ei");
    return old;
}

int glue_isatty(int fd) { return 1; }

struct stat_ { short st_dev; unsigned short st_ino; unsigned int st_mode; char pad[64]; long st_blksize; };
int glue_fstat(int fd, struct stat_ *st)
{
    st->st_mode = 0x2000;
    st->st_blksize = 0;
    return 0;
}

int glue_getpid(void) { return 1; }

int glue_kill(int a, int b)
{
    if (a == 1)
        thread_exit(b);
    return 0;
}

int glue_stub_eio(void) { *__errno() = 5; return -1; }

int glue_stub_eio_b(void) { *__errno() = 5; return -1; }
