/* Sony PS2 Runtime Library 3.0.0: libcdvd (libcdvd.a), 0x2f6698-0x2f6870: the callback setter, the end-of-command
 * callback and the callback thread loop (0x2f67a0). Built with ee-gcc 2.9-991111 -O2 -G0.
 * Third-party code notice: rebuilt to match Sony Computer Entertainment's PS2 SDK library code that
 * the game links. It is not covered by this project's MIT License.
 * Linked unit (linked_units.tsv): a part of the object (it starts at 0x2f6698, after libvib), compiled as one
 * file; its .data stays outside, reached by name. Partial inline asm only for the $gp save and one empty scheduling barrier (asm_review.tsv). */
/*
 * System overview: Sony PS2 SDK rebuild, libcdvd: cdvd_callback_thread, cdvd_end_command_callback,
 *   sceCdCallback.
 */
extern int DIntr(void);
extern int EIntr(void);
extern int func_00305650(int s);
extern int sceCdSync(int);
extern int cdvd_user_callback;
extern int cdvd_user_callback_gp;
extern int D_00363de0;
extern int D_00363de4;
extern int cdvd_ncmd_num;
extern int cdvd_ncmd_sema;
extern int cdvd_callback_sema;
extern int cdvd_callback_thread_id;
extern int cdvd_debug_level;
extern int D_01e331d4;
extern char str_cdcbfunc_debug_fmt[];
extern int func_00305660(int);
extern void func_00305460(void);
extern void scePrintf(const char *, ...);

/* sceCdCallback: installs the end-of-command callback, returns the old one (0 while the drive is busy). */
int sceCdCallback(int a)
{
    int old, s;
    if (sceCdSync(1) != 0)
        return 0;
    s = DIntr();
    old = cdvd_user_callback;
    cdvd_user_callback = a;
    asm volatile("sw $gp, %0" : "=m"(cdvd_user_callback_gp));
    if (s)
        EIntr();
    return old;
}

#define V(x) (*(volatile int *)&(x))
void cdvd_end_command_callback(int *p)
{
    V(D_00363de0) = *p;
    V(D_00363de4) = V(D_00363de0);
    if (V(D_00363de0) == 11) {
        V(D_00363de0) = 0;
        V(cdvd_ncmd_num) = 0;
        return;
    }
    func_00305650(V(cdvd_ncmd_sema));
    if (V(cdvd_callback_thread_id) != 0 && V(cdvd_user_callback) != 0) {
        func_00305650(V(cdvd_callback_sema));
    } else {
        V(cdvd_ncmd_num) = 0;
    }
    V(D_00363de0) = 0;
}

/* Callback thread: waits on the semaphore, resets the command state when it reads -1, then calls the user callback
 * with the library's $gp swapped in. The empty asm after the first store pins sched2's order (store, lui, stores). */
void cdvd_callback_thread(void)
{
    void (*cb)(int);
    int old;
    while (1) {
        func_00305660(cdvd_callback_sema);
        if (D_00363de0 == -1) {
            cdvd_ncmd_num = 0;
            asm volatile("");
            D_00363de0 = 0;
            cdvd_callback_thread_id = 0;
            D_01e331d4 = 0;
            func_00305460();
        }
        if (cdvd_debug_level > 0)
            scePrintf(str_cdcbfunc_debug_fmt, cdvd_user_callback, D_00363de4);
        cb = (void (*)(int))cdvd_user_callback;
        if (cb && V(D_00363de4)) {
            asm volatile("move %0,$28\n\tlw $28,%1" : "=r"(old) : "m"(cdvd_user_callback_gp) : "memory");
            cb(D_00363de4);
            asm volatile("move $28,%0" : : "r"(old));
        }
        V(cdvd_ncmd_num) = 0;
    }
}
