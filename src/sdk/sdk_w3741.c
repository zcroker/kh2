/* Sony PS2 Runtime Library: libkernl alarm timer (T2) reprogramming. ee-gcc 2.9-991111 -O2 -G0. */
typedef unsigned long u_long;
typedef struct Al { struct Al *next; int pad[3]; u_long a; u_long b; u_long c; } Al;
typedef struct { int pad[6]; Al *head; int x1c; } AG;
extern AG D_00367118;
extern void SetT2_MODE(int);
extern void SetT2_COMP(int);

void timer_set_next_compare(u_long now);  // 0x0030fa10: definition moved into src/sdk/libkernl_0030f688.c

/* 002f25a0 sceGsSyncPath (libgraph). */
extern void scePrintf(const char *, ...);
extern char D_00376310[], D_00376340[], D_00376350[], D_00376360[], D_00376370[], D_00376380[];
extern char D_00376390[], D_003763a0[], D_003763b0[], D_003763c0[], D_003763d8[];
extern char D_003763f0[], D_00376420[], D_00376450[], D_00376478[];

#define REG(a) (*(volatile unsigned int *)(a))
#define vu_stat() ({ asm volatile(".set noreorder\n\tcfc2 %0, $vi29\n\t.set reorder" : "=r"(stat)); stat; })

/* printf(f, *a) with the volatile register read in the jal delay slot. The original has this at
 * every site, but ee-gcc 2.9 never fills a delay slot with a volatile load, so jal/lw are written by
 * hand. The empty asm only ranks the address above the format string in the scheduler. */
#define PR(f, a) { register char *a0_ asm("$4") = (f); register unsigned int *v0_ asm("$2") = (unsigned int *)(a); asm("" : "+r"(v0_)); \
    asm volatile(".set noreorder\n\tjal scePrintf\n\tlw $5,0(%0)\n\t.set reorder" : "+r"(v0_), "+r"(a0_) : : "$3","$5","$6","$7","$8","$9","$10","$11","$12","$13","$14","$15","$24","$25","$31","memory"); }

/* 0x002f25a0 sceGsSyncPath: definition moved into src/sdk/libgraph2.c */
