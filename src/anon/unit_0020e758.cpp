/*
 * System overview: the sorted DMA packet lists used by the particle renderer.
 * What it does in the game: dma_pri_list_add / dma_pri_list_add_b / dma_pri_list256_add insert
 *   packet nodes into priority lists; dma_pri_list_send waits for the GS to be idle and sends the
 *   sorted list with sceDmaSend.
 * Globals: the list heads at dma_pri_list16, dma_pri_list256 and dma_pri_list16_b.
 */
// Linked unit 0x0020e758-0x0020e8b0: packet node list inserts.
#include "../common/types.h"
typedef unsigned int u128 __attribute__((mode(TI)));
typedef unsigned int w3728_u128 __attribute__((mode(TI)));
#include "tiny_auto80_solver_structs.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"

// 0020e758 (was src/anon/tiny_auto80_solver.cpp)
namespace n0020e758 {
extern u8 ppp_gif_dma_chan asm("ppp_gif_dma_chan");
u32 sceGsSyncPath(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13sceGsSyncPathjjjjjjjj");
u32 sceDmaSend(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z10sceDmaSendjjjjjjjj");
u32 func_003058a0(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_003058a0jjjjjjjj");
extern u8 dma_pri_list16 asm("dma_pri_list16");
// Waits for the GS to be idle, then sends the sorted DMA packet list.
/*TARGET 0020e758*/
u32 dma_pri_list_send(void) asm("_Z17dma_pri_list_sendv");
u32 dma_pri_list_send(void) {
    ((u32(*)(u32, u32))sceGsSyncPath)(0, 0);
    ((u32(*)(u32))func_003058a0)(0);
    ((u32(*)(u32, u32))sceGsSyncPath)(0, 0);
    ((u32(*)(u32, u32))sceDmaSend)(*(u32*)&ppp_gif_dma_chan, (u32)&dma_pri_list16);
    return ((u32(*)(u32, u32))sceGsSyncPath)(0, 0);
}
}  // namespace n0020e758

// 0020e7a8 (was src/anon/batch_w3685_g.c)
namespace n0020e7a8 {
/* 16-byte packet node: tag word, link, two spare words. */
typedef struct PktNode347 { u32 tag; struct PktNode347* next; u32 w8; u32 wc; } PktNode347;
/* One of 16 priority lists (circular, tail pointer at +8). */
typedef struct PktList347 { u32 a; u32 b; PktNode347* volatile tail; u32 c; } PktList347;
extern PktList347 dma_pri_list16[16] asm("dma_pri_list16");
/*TARGET 0020e7a8*/
/* Clears node n, writes its tag (count - 1, type 0x20000000) and links it after the tail of
   priority list pri (clamped to 0..15). sq $0 zero store: hand asm (no C form found: a TI zero store
   is por+sq). The empty `while (0);` leaves loop notes that sched treats as a barrier, which keeps the
   list address below the tag store (retail order). */
void dma_pri_list_add(PktNode347* n, s32 count, s32 pri) asm("dma_pri_list_add");
/* Clears node n, writes its tag (count - 1, type 0x20000000) and links it after the tail of
   priority list pri (clamped to 0..15). sq $0 zero store: hand asm (no C form found: a TI zero store
   is por+sq). The empty `while (0);` leaves loop notes that sched treats as a barrier, which keeps the
   list address below the tag store (retail order). */
void dma_pri_list_add(PktNode347* n, s32 count, s32 pri) {
    PktList347* l;
    asm volatile("sq $0, 0(%0)" : : "r"(n) : "memory");
    {
        u32 tag = (count - 1) | 0x20000000;
        while (0);
        n->tag = tag;
    }
    if (pri <= 0) pri = 0;
    if (pri > 15) pri = 15;
    l = dma_pri_list16;
    l = &l[pri];
    {
        PktNode347* t = l->tail;
        PktNode347* nx = t->next;
        t->next = n;
        n->next = nx;
    }
    l->tail = n;
}
}  // namespace n0020e7a8

// 0020e800 (was src/anon/batch_w3685_g.c)
namespace n0020e800 {
/* 16-byte packet node: tag word, link, two spare words. */
typedef struct PktNode347 { u32 tag; struct PktNode347* next; u32 w8; u32 wc; } PktNode347;
/* One of 16 priority lists (circular, tail pointer at +8). */
typedef struct PktList347 { u32 a; u32 b; PktNode347* volatile tail; u32 c; } PktList347;
extern PktList347 dma_pri_list16_b[16] asm("dma_pri_list16_b");
/*TARGET 0020e800*/
/* Same as dma_pri_list_add for the second list set. */
void dma_pri_list_add_b(PktNode347* n, s32 count, s32 pri) asm("dma_pri_list_add_b");
/* Same as dma_pri_list_add for the second list set. */
void dma_pri_list_add_b(PktNode347* n, s32 count, s32 pri) {
    PktList347* l;
    asm volatile("sq $0, 0(%0)" : : "r"(n) : "memory");
    {
        u32 tag = (count - 1) | 0x20000000;
        while (0);
        n->tag = tag;
    }
    if (pri <= 0) pri = 0;
    if (pri > 15) pri = 15;
    l = dma_pri_list16_b;
    l = &l[pri];
    {
        PktNode347* t = l->tail;
        PktNode347* nx = t->next;
        t->next = n;
        n->next = nx;
    }
    l->tail = n;
}
}  // namespace n0020e800

// 0020e858 (was src/anon/batch_w3687_g.c)
namespace n0020e858 {
/* 16-byte packet node: tag word, link, two spare words. */
typedef struct PktNode3687 { u32 tag; struct PktNode3687* next; u32 w8; u32 wc; } PktNode3687;
/* One of 256 priority lists (circular, tail pointer at +8). */
typedef struct PktList3687 { u32 a; u32 b; PktNode3687* volatile tail; u32 c; } PktList3687;
extern PktList3687 dma_pri_list256[256] asm("dma_pri_list256");
/*TARGET 0020e858*/
/* Clears node n, writes its tag (count - 1, type 0x20000000) and links it after the tail of
   priority list pri (clamped to 0..255). Twin of dma_pri_list_add (batch_w3685_g.c). sq $0 zero
   store: hand asm. The empty `while (0);` (loop notes, a sched barrier) keeps the list address
   below the tag store. */
void dma_pri_list256_add(PktNode3687* n, s32 count, s32 pri) asm("dma_pri_list256_add");
/* Clears node n, writes its tag (count - 1, type 0x20000000) and links it after the tail of
   priority list pri (clamped to 0..255). Twin of dma_pri_list_add (batch_w3685_g.c). sq $0 zero
   store: hand asm. The empty `while (0);` (loop notes, a sched barrier) keeps the list address
   below the tag store. */
void dma_pri_list256_add(PktNode3687* n, s32 count, s32 pri) {
    PktList3687* l;
    asm volatile("sq $0, 0(%0)" : : "r"(n) : "memory");
    {
        u32 tag = (count - 1) | 0x20000000;
        while (0);
        n->tag = tag;
    }
    if (pri <= 0) pri = 0;
    if (pri > 255) pri = 255;
    l = dma_pri_list256;
    l = &l[pri];
    {
        PktNode3687* t = l->tail;
        PktNode3687* nx = t->next;
        t->next = n;
        n->next = nx;
    }
    l->tail = n;
}
}  // namespace n0020e858

