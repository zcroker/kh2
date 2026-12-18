/* Sony PS2 Runtime Library 3.0.0: libkernl printf (kprintf.o), 0x306e48-0x306ff8: the SIO putc, the Deci2
 * and SIO character outputs and the double-to-int helper of the %e/%f output.
 * Built with ee-gcc 2.9-991111 -O2 -G0.
 * Third-party code notice: rebuilt to match Sony Computer Entertainment's PS2 runtime library code that
 * the game links. It is not covered by this project's MIT License.
 * Linked unit (linked_units.tsv, as=ee-as), kept apart from kprintf.c: here the assembler moves the instruction
 * before a `jr ra` into its delay slot, as in the original (the volatile TX FIFO store in sio_putc, the
 * second half of the 64-to-32-bit truncation in kprintf_double_to_int), while the rest of kprintf.o needs the 2.9
 * toolchain's own assembler (it keeps the nop after c.eq.s). */
/*
 * System overview: Sony PS2 SDK rebuild, libkernl: kprintf_deci2_putc, kprintf_double_to_int,
 *   kprintf_sio_putc, sio_putc.
 */

extern void kputs(char *);

/* SIO putc: wait while the TX FIFO is full, then write the byte. */
int sio_putc(int c)
{
    while (*(volatile int *)0x1000f130 & 0x8000)
        ;
    *(volatile char *)0x1000f180 = c;
    return c;
}

int kprintf_deci2_len = 0;
extern char kprintf_deci2_buf[];
void kprintf_deci2_putc(int c)
{
    int n = kprintf_deci2_len;
    if (n >= 126) {
        kprintf_deci2_len = 0;
        kprintf_deci2_buf[127] = 0;
        kputs(kprintf_deci2_buf);
        n = kprintf_deci2_len;
    }
    if (c == '\n') {
        kprintf_deci2_buf[n] = c;
        kprintf_deci2_len = 0;
        kprintf_deci2_buf[n + 1] = 0;
        kputs(kprintf_deci2_buf);
    } else {
        kprintf_deci2_len = n + 1;
        kprintf_deci2_buf[n] = c;
    }
}

void kprintf_sio_putc(int c)
{
    if (c == '\n') {
        sio_putc('\r');
        sio_putc('\n');
    } else
        sio_putc(c);
}

/* double bits -> int, clamped to [0, 9999], rounded. */
typedef unsigned long u64;
int kprintf_double_to_int(u64 a)
{
    long e;
    e = (a << 1) >> 53;
    e -= 1075;
    if (e < -53) return 0;
    if (e >= 13) return 9999;
    a = (a << 12) >> 12;
    a |= (1UL << 52);
    if (e < 0) {
        e = -e;
        a >>= e - 2;
        if ((a & 3) == 3) a = (a >> 2) + 1;
        else a >>= 2;
    } else {
        a <<= e;
    }
    return a;
}
