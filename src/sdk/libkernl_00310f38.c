/* libkernl_00310f38.c: Sony PS2 Runtime Library 3.0.0 libkernl: run_gp_callback_table, 0x310f38-0x310fe0.
 * ee-gcc 2.9-991111 -O2 -G0, linked unit (part of an original object: the syscall stubs and hand-written
 * functions around it stay outside). Third-party code notice: this is a routine from Sony Computer
 * Entertainment's PlayStation 2 Runtime Library that the game links, rebuilt to match. It is not covered by
 * this project's MIT License.
 * Each callback runs with the $gp it was registered with: Sony's library swaps $gp with one inline
 * hardware line (move old,$gp; move $gp,new), kept here as ChangeGP (owner ruling 2026-12-18, SDK only). */
/*
 * System overview: Sony PS2 SDK rebuild, libkernl: run_gp_callback_table.
 */
typedef struct { void (*func)(int, int); int arg; void *gp; int pad; } GpCb;
extern GpCb D_01e3b308[];
extern GpCb *D_00367138;
extern int D_0036713c;

static inline void *ChangeGP(void *gp)
{
    void *old;
    asm volatile("move %0,$28\n\tmove $28,%1" : "=&r"(old) : "r"(gp) : "memory");
    return old;
}

/* ---- 0x310f38: call every registered callback func(a1, arg) with its own $gp; which != 0 picks the
 * 32-entry table, else the registered list. Called (0,0) and (1,0) before the IOP reset (iopreset.c). */
void run_gp_callback_table(int which, int a1)
{
    register void *gp asm("$28");
    GpCb *t, *e;
    int n, i;
    void *old;
    if (which) { t = D_01e3b308; n = 32; }
    else { t = D_00367138; n = D_0036713c; }
    old = gp;
    for (i = 0, e = t; i < n; i++, e++) {
        if (e->func) {
            ChangeGP(e->gp);
            e->func(a1, e->arg);
        }
    }
    ChangeGP(old);
}
