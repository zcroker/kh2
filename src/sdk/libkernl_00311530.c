/* libkernl_00311530.c: Sony PS2 Runtime Library 3.0.0 libkernl: InitTLB32MB, 0x311530-0x311724.
 * ee-gcc 2.9-991111 -O2 -G0, linked unit (part of an original object: the syscall stubs and hand-written
 * functions around it stay outside). Third-party code notice: this is a routine from Sony Computer
 * Entertainment's PlayStation 2 Runtime Library that the game links, rebuilt to match. It is not covered by
 * this project's MIT License.
 * The TLB entry index lives in $t9 across the calls to the entry writer, so it is a global register
 * variable here (that is how gcc keeps a caller-saved register live across calls). The two cop0 Wired writes
 * (mtc0 $6; sync.p) are the hardware lines Sony's C used (owner ruling 2026-12-18, SDK only). */
typedef struct { int a, b, c, d; } TlbEnt;
typedef struct { int n0, n1, n2, wired; TlbEnt *t0, *t1, *t2; } TlbCfg;
extern TlbCfg D_00367770;
extern char str_tlb_spad_kernel_fmt[], str_tlb_overflow_1[], str_tlb_overflow_2[], str_tlb_overflow_3[];
extern void sio_printf(const char *fmt, ...);
extern void thread_exit(int);
extern int func_00311450(int, int, int, int, int);

register int idx asm("$25");

/* ---- 0x311530: writes the three configured TLB entry groups (Wired set after the second), then fills
 * the rest up to entry 48 with unmapped pages from 0xe0000000; stops (thread_exit) if a group overflows. */
int InitTLB32MB(void)
{
    TlbEnt *e;
    int end, i, addr;
    sio_printf(str_tlb_spad_kernel_fmt, D_00367770.n0 - 1, D_00367770.n0,
               D_00367770.n0 + D_00367770.n1 - 1, D_00367770.n0 + D_00367770.n1,
               D_00367770.n0 + D_00367770.n1 + D_00367770.n2 - 1);
    asm volatile("mtc0 $0,$6\n\tsync.p");
    end = D_00367770.n0;
    idx = 0;
    if (end > 48) { sio_printf(str_tlb_overflow_1); thread_exit(1); }
    e = D_00367770.t0;
    for (; idx < end; idx++, e++) func_00311450(idx, e->a, e->b, e->c, e->d);
    end = idx + D_00367770.n1;
    if (end > 48) { sio_printf(str_tlb_overflow_2); thread_exit(1); }
    e = D_00367770.t1;
    for (; idx < end; idx++, e++) func_00311450(idx, e->a, e->b, e->c, e->d);
    D_00367770.wired = idx;
    asm volatile("mtc0 %0,$6\n\tsync.p" : : "r"(idx));
    if (D_00367770.n2 > 0) {
        end = idx + D_00367770.n2;
        if (end > 48) { sio_printf(str_tlb_overflow_3); thread_exit(1); }
        e = D_00367770.t2;
        for (; idx < end; idx++, e++) func_00311450(idx, e->a, e->b, e->c, e->d);
    }
    i = idx;
    idx <<= 13;
    if (i < 48) {
        addr = idx + 0xe0000000;
        do {
            func_00311450(i, 0, addr, 0, 0);
            i++;
            addr += 0x2000;
        } while (i < 48);
    }
    return idx;
}
