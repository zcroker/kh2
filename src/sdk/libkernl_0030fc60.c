/* libkernl_0030fc60.c: Sony PS2 Runtime Library 3.0.0 libkernl: timer_intc_handler, 0x30fc60-0x30ff08.
 * ee-gcc 2.9-991111 -O2 -G0, linked unit (part of an original object: the syscall stubs and hand-written
 * functions around it stay outside). Third-party code notice: this is a routine from Sony Computer
 * Entertainment's PlayStation 2 Runtime Library that the game links, rebuilt to match. It is not covered by
 * this project's MIT License.
 * Each alarm callback runs with the $gp it was registered with: one inline hardware line loads it
 * (lw $28,gp), and the handler ends with sync; ei (owner ruling 2026-12-18, SDK only). */
/*
 * System overview: Sony PS2 SDK rebuild, libkernl: timer_intc_handler.
 */
typedef unsigned long u_long;
typedef struct Alarm {
    struct Alarm *next;
    struct Alarm *prev;
    int id;
    unsigned int flags;
    u_long a;
    u_long b;
    u_long c;
    int (*cb)(int, u_long, u_long, void *, void *);
    void *gp;
    void *arg;
    int pad;
} Alarm;
/* timer manager at D_00367118 (see libkernl_0030f688.c) */
typedef struct {
    u_long x0;              /* timer overflow count (high bits of the system time) */
    int handler;
    int xc;
    volatile int count;     /* alarms in use */
    Alarm *free;
    Alarm *head;
    int cur;                /* id of the alarm whose callback is running, -1 if none */
} TMgr;
extern TMgr D_00367118_t asm("timer_mgr");
extern void SetT2_MODE(int);
extern Alarm *timer_alarm_unlink(Alarm *);
extern void timer_alarm_insert(Alarm *);
extern void timer_set_next_compare(u_long);

/* T2_COUNT 0x10001000, T2_MODE 0x10001010 */
static inline u_long iGetTimerSystemTime(void)
{
    unsigned int count = *(volatile unsigned int *)0x10001000;
    unsigned int mode = *(volatile unsigned int *)0x10001010;
    if (mode & 0x800) {
        D_00367118_t.x0 = *(volatile u_long *)&D_00367118_t.x0 + 1;
        SetT2_MODE(mode & ~0x400);
        count = *(volatile unsigned int *)0x10001000;
    }
    return ((*(volatile u_long *)&D_00367118_t.x0 << 16) | count) << ((mode & 3) * 4);
}

/* ---- 0x30fc60: INTC 11 (timer 2) handler, registered by InitTimer. Runs every alarm that is due;
 * the callback's return value 0 stops it, -1 frees it, anything else re-arms it that many ticks later. */
int timer_intc_handler(int ca, void *arg, void *addr)
{
    Alarm *a, *next;
    u_long target, now, r, t;
    if (*(volatile unsigned int *)0x10001010 & 0x400) {
        a = D_00367118_t.head;
        while (a) {
            target = a->c + a->a - a->b;
            now = iGetTimerSystemTime();
            if (now < target)
                break;
            next = timer_alarm_unlink(a);
            t = now + a->b - a->a;
            D_00367118_t.cur = ((int)a << 4) | a->id;
            asm volatile("lw $28,%0" : : "m"(a->gp));
            r = a->cb(((int)a << 4) | a->id, a->c, t, a->arg, addr);
            if (r == 0) {
                a->flags &= ~2;
            } else if (r == -1) {
                a->id = 0;
                a->flags = 0;
                a->next = D_00367118_t.free;
                D_00367118_t.free = a;
                D_00367118_t.count--;
            } else {
                if (r < 14745)
                    r = 14745;
                a->c += r;
                timer_alarm_insert(a);
            }
            a = next;
        }
    }
    D_00367118_t.cur = -1;
    timer_set_next_compare(iGetTimerSystemTime());
    iGetTimerSystemTime();
    asm volatile("sync\n\tei");
    return 0;
}
