/* libkernl_0030f688.c: Sony PS2 Runtime Library 3.0.0 libkernl: timer, 0x30f688-0x30fc60.
 * ee-gcc 2.9-991111 -O2 -G0, linked unit (part of an original object: the syscall stubs and hand-written
 * functions around it stay outside). Third-party code notice: this is a routine from Sony Computer
 * Entertainment's PlayStation 2 Runtime Library that the game links, rebuilt to match. It is not covered by
 * this project's MIT License. */
/*
 * System overview: Sony PS2 SDK rebuild, libkernl: EndTimer, InitTimer, SetT2_COMP, SetT2_COUNT,
 *   SetT2_MODE, StartTimerSystemTime, StopTimerSystemTime, timer_alarm_insert and 2 more.
 */
extern int DIntr(void);
extern void EIntr(void);
extern void memset(void *, int, int);
extern void SetT2(unsigned int, int);

/* ---- 0x30f688 (gap) */
void func_0030f688(void)
{
}

/* ---- 0x30f690 */
void SetT2_COUNT(int a) { SetT2(0xb0001000, a); }
void SetT2_MODE(int a) { SetT2(0xb0001010, a); }
void SetT2_COMP(int a) { SetT2(0xb0001020, a); }

/* ---- 0x30f6c0 */
typedef struct TBlk { struct TBlk *next; int pad[15]; } TBlk;
typedef struct { unsigned long long x0; int handler; int xc; int count; TBlk *free; int x18; } TMgr;
extern TMgr D_00367118_t asm("timer_mgr");
extern TBlk timer_counter_pool[128];
extern void timer_alarm_init(void);
extern int func_00305310(int, void *, int, void *);
extern int timer_intc_handler();
extern void EnableIntc(int);
int InitTimer(int mode)
{
    TMgr *m = &D_00367118_t;
    int i;
    int h;
    int intr;
    unsigned int t;

    if (m->handler >= 0)
        return 0x80008001;
    D_00367118_t.x0 = 0;
    m->count = 0;
    memset(timer_counter_pool, 0, 8192);
    m->free = timer_counter_pool;
    for (i = 127; i >= 0; i--)
        timer_counter_pool[i].next = &timer_counter_pool[i + 1];
    timer_counter_pool[127].next = 0;
    timer_alarm_init();
    h = func_00305310(11, timer_intc_handler, 0, 0);
    if (h < 0)
        return 0x80009021;
    D_00367118_t.handler = h;
    intr = DIntr();
    t = *(volatile unsigned int *)0x10001010;
    t = (t & ~3) | mode;
    t |= 0x300;
    if (!(t & 0x80)) {
        SetT2_COUNT(0);
        t |= 0xc80;
        SetT2_COMP(0xffff);
    }
    SetT2_MODE(t);
    EnableIntc(11);
    if (intr)
        EIntr();
    return 0;
}

/* ---- 0x30f818 */
extern int func_00305320(int, int);
extern void DisableIntc(int);
struct S1324 { long long a; int b; int pad; volatile int c; };
extern struct S1324 D_00367118_s asm("timer_mgr");
int EndTimer(void)
{
    int s;
    struct S1324 *p = &D_00367118_s;
    if (p->b < 0)
        return 0x80008001;
    if (p->c != 0)
        return 0x80000010;
    s = DIntr();
    if (func_00305320(11, p->b) == 0) {
        DisableIntc(11);
        SetT2_MODE(0xc00);
        SetT2_COUNT(0);
    }
    D_00367118_s.a = 0;
    p->b = -1;
    if (s)
        EIntr();
    return 0;
}

/* ---- 0x30f8d0 (gap) */
int func_0030f8d0(void)
{
    if (D_00367118_t.handler < 0)
        return 0x80008001;
    return *(volatile unsigned int *)0x10001010 & 3;
}

/* ---- 0x30f900 */
extern long iGetTimerSystemTime(void);
extern void timer_set_next_compare(unsigned long now);
int StartTimerSystemTime(void)
{
    int st = DIntr();
    unsigned int v = *(volatile unsigned int *)0x10001010;
    if (v & 0x80) {
        if (st) EIntr();
        return 1;
    }
    SetT2_MODE((v & ~0xc00) | 0x80);
    timer_set_next_compare(iGetTimerSystemTime());
    if (st) EIntr();
    return 0;
}

/* ---- 0x30f990 */
int StopTimerSystemTime(void)
{
    int s = DIntr();
    unsigned int v = *(volatile unsigned int *)0x10001010;
    if (!(v & 0x80)) {
        if (s) EIntr();
        return 0;
    }
    SetT2_MODE(v & 0xfffff37f);
    if (s) EIntr();
    return 1;
}

/* ---- 0x30fa10 */
typedef unsigned long u_long;
typedef struct Al { struct Al *next; int pad[3]; u_long a; u_long b; u_long c; } Al;
typedef struct { int pad[6]; Al *head; int x1c; } AG;
extern AG D_00367118_g asm("timer_mgr");
void timer_set_next_compare(u_long now)
{
    AG *g = &D_00367118_g;
    Al *a;
    unsigned int mode; int sh;
    u_long best, t;
    a = g->head;
    if (g->x1c >= 0) return;
    mode = *(volatile unsigned int *)0x10001010;
    if (a == 0) {
        SetT2_COMP(0);
        SetT2_MODE(mode & ~0x800);
        return;
    }
    best = a->c + a->a - a->b;
    a = a->next;
    if (a) {
        t = a->c + a->a - a->b;
        if (t < best + 0x7333) {
            best = t;
            for (;;) {
                a = a->next;
                if (!a) goto done;
                t = a->c + a->a - a->b;
                if (t >= best + 0x7333) goto done;
                best = t;
            }
        }
    }
done:
    sh = mode & 3;
    if ((long)(best - now) < 0x7333) {
        SetT2_COMP(*(volatile int *)0x10001000 + (int)(0x7333UL >> (sh * 4)));
        SetT2_MODE(mode & ~0x800);
        return;
    }
    SetT2_MODE(mode & ~0x800);
    SetT2_COMP((int)(best >> (sh * 4)));
}

/* ---- 0x30fba0 */
typedef struct N { struct N *next; struct N *prev; int p8, pc; unsigned long long a; unsigned long long b; unsigned long long c; } N;
typedef struct { int pad[6]; N *head; } NL;
extern NL D_00367118_n asm("timer_mgr");
void timer_alarm_insert(N *n)
{
    N *prev = 0;
    N *p = D_00367118_n.head;
    unsigned long long k = n->c + n->a - n->b;
    while (p && p->c + p->a - p->b <= k) {
        prev = p;
        p = p->next;
    }
    n->prev = prev;
    n->next = p;
    if (p) p->prev = n;
    if (prev) prev->next = n;
    else D_00367118_n.head = n;
}

/* ---- 0x30fc28 */
typedef struct Lnk { struct Lnk *next; struct Lnk *prev; } Lnk;
extern Lnk *timer_alarm_list_head;
Lnk* timer_alarm_unlink(Lnk *n)
{
    Lnk *nx = n->next;
    if (n->prev) n->prev->next = nx;
    else timer_alarm_list_head = nx;
    if (nx) nx->prev = n->prev;
    n->prev = 0;
    return nx;
}
