/*
 * System overview: small file for gs_upload_image_blocks, probably kept apart from its neighbours
 *   because it needs its own compile options (see the file name suffix).
 * 1 function is built from this file.
 * Functions: gs_upload_image_blocks.
 */
#include "../common/types.h"
typedef struct { u64 d0; u64 d1; } __attribute__((aligned(16))) Q;
typedef struct {
    Q giftag0;
    union { Q q; struct { u16 a, b; u16 dbp; u16 c; u64 d; } f; } bitblt;
    Q trxpos;
    Q trxreg;
    Q trxdir;
    Q giftag1;
} LoadImage;
typedef unsigned int u128 __attribute__((mode(TI)));
typedef union { u128 q; u32 w[4]; } Tag;
typedef struct {
    Tag cnt;
    u64 tag[2];
    union { Q q; struct { u16 a, b; u16 dbp; u16 c; u64 d; } f; } bitblt;
    Q giftag;
    Tag ref;
} Chunk;
typedef struct {
    LoadImage li;
    u8 pad[256 - 96];
    u32 tag, addr, pad2[2];
    Chunk c[16];
} Pkt;
void* spr_alloc(s32);
void* spr_alloc(s32);
void spr_free(s32);
void sceGsSetDefLoadImage(void*, s32, s32, s32, s32, s32, s32, s32);
void sceGsSyncPath(s32, s32);

/* Hand-written DMA tag macros: clear the quadword, then write the tag word (and the address word) via scratch register r. */
#define DMA_TAG(T, id, r) asm volatile("sq $0, %0\n\tli %2, %3\n\tsw %2, %1" : "=m"((T).q), "=m"((T).w[0]), "=r"(r) : "i"(id))
#define DMA_TAG2(T, id, a, r) asm volatile("sq $0, %0\n\tli %3, %4\n\tsw %3, %1\n\tsw %5, %2" : "=m"((T).q), "=m"((T).w[0]), "=m"((T).w[1]), "=r"(r) : "i"(id), "r"(a))

/* Partial asm (w3766, w4180, w4330): register pins for the chunk pointer (t6) and the countdown (t5); one scratch r shared by all tag macros. */
static inline __attribute__((always_inline)) void fill_0020e2e8(u32 addr0, u16 dbp0, LoadImage* li, s32 n)
{
    u32 r;
    u16 dbp = dbp0;
    u32 addr = addr0;
    register Chunk* c asm("$14") = (Chunk*)((u8*)li + 272);
    if (n > 0) { register s32 k asm("$13") = n; do {
        DMA_TAG(c->cnt, 0x10000003, r);
        c->tag[0] = (1UL << 60) | 0x8001;
        c->tag[1] = 14;
        c->bitblt.q = li->bitblt.q;
        c->bitblt.f.dbp = dbp;
        c->giftag = li->giftag1;
        DMA_TAG2(c->ref, 0x30000040, addr, r);
        addr += 1024;
        dbp += 4;
        c++;
    } while (--k != 0); }
    DMA_TAG(c->cnt, 0x70000000, r);
}
/* Uploads up to 16 1 KB image blocks to GS memory: builds a DMA REF chain of LoadImage packets and kicks DMA channel 2. */
void gs_upload_image_blocks(u32 addr, s32 n, u16 dbp, s32 sync)
{
    Pkt* p;
    Tag* t;
    if (n > 16) return;
    p = spr_alloc(2048);
    sceGsSetDefLoadImage(p, (s16)dbp, 1, 0, 0, 0, 16, 16);
    t = (Tag*)&p->tag;
    asm("" : "+r"(t));
    {
        u32 v = 0x30000005;
        t->w[0] = v;
        v = (u32)&p->li + 0x80000000;
        t->w[1] = v;
        asm volatile("");
    }
    fill_0020e2e8(addr, dbp, &p->li, n);
    while (*(volatile u32*)0x1000a000 & 0x100);
    asm volatile("lui $2, 0x1000\n\tori $2, $2, 0x8000\n\tli $3, 4\n\tli $4, 0x105\n\tsw $0, 0x2020($2)\n\tsw %0, 0x2030($2)\n\tsw $4, 0x2000($2)" : : "r"((u32)&p->tag + 0x80000000) : "$2", "$3", "$4", "memory");
    if (sync) sceGsSyncPath(0, 0);
    spr_free(2048);
}
