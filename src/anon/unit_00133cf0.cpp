/*
 * System overview: the VIF1 DMA packet path (kn::Vif1).
 * What it does in the game: all 3D and 2D drawing is sent to the GS through VIF1 DMA chains; this
 *   file resets the path, adds NEXT, CALL and REF tags for data to the shared packet buffer, waits
 *   for VIF1, ends the buffers and flips the draw buffer each frame (double buffered).
 * Main functions: kn__Vif1__reset/endAndFlip/addRefPacket/setDoubleBuffer, kn_vif1_add_end_packet,
 *   vif1_add_next_tag/_skip, vif1_add_call_tag, the wait and stop helpers.
 * Globals: kn_vif1_packet_buffer.
 * Connections: the sceDma and GS libraries of the SDK.
 */
// Linked unit 0x00133cf0-0x001345c0 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
typedef unsigned int u128 __attribute__((mode(TI)));
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"
#include "tiny_auto80_solver_structs.hpp"

// 00133cf0 (was src/anon/tiny_wrappers_more80_reloc.cpp)
namespace n00133cf0 {
u32 kn__Vif1PacketBuffer__setPacketBuffer(u32, u32, u32, u32) asm("_Z37kn__Vif1PacketBuffer__setPacketBufferjjjj");
extern u8 kn_vif1_packet_buffer asm("kn_vif1_packet_buffer");
/*TARGET 00133cf0*/
// 0x00113688: definition moved into src/anon/unit_00113628.cpp

u32 kn__Vif1__setPacketBuffer(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z25kn__Vif1__setPacketBufferjjjj");
// 0x00113688: definition moved into src/anon/unit_00113628.cpp

u32 kn__Vif1__setPacketBuffer(u32 a0, u32 a1, u32 a2, u32 a3) {
    return kn__Vif1PacketBuffer__setPacketBuffer((u32)&kn_vif1_packet_buffer, a0, a1, a3);
}
}  // namespace n00133cf0

// 00133d18 (was src/anon/tiny_wrappers_more80_reloc.cpp)
namespace n00133d18 {
u32 kn__Vif1PacketBuffer__releasePacketBuffer(u32, u32, u32, u32) asm("_Z41kn__Vif1PacketBuffer__releasePacketBufferjjjj");
extern u8 kn_vif1_packet_buffer asm("kn_vif1_packet_buffer");
/*TARGET 00133d18*/
u32 kn__Vif1__releasePacketBuffer(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z29kn__Vif1__releasePacketBufferjjjj");
u32 kn__Vif1__releasePacketBuffer(u32 a0, u32 a1, u32 a2, u32 a3) {
    return kn__Vif1PacketBuffer__releasePacketBuffer((u32)&kn_vif1_packet_buffer, a1, a2, a3);
}
}  // namespace n00133d18

// 00133d38 (was src/anon/batch_w1784_g.cpp)
namespace n00133d38 {
u32* ctarget_002f35e8_w1784(u32) asm("_Z13sceDmaGetChanj");
// absolute alias: the C definition in sdk_w507.c links elsewhere
void FlushCache(s32) asm("FlushCache");
// Resets the VIF1 DMA hardware registers and the VIF1 state, then flushes the cache.
/*TARGET 00133d38*/
u32* vif1_dma_hw_reset(void) asm("vif1_dma_hw_reset");
u32* vif1_dma_hw_reset(void) {
    *(u32*)0x1000e010 = 6;
    *(u32*)0x1000e020 = 2;
    *(u32*)0x10003c20 = 6;
    *(u32*)0x10009010 = 0;
    *(u32*)0x10009020 = 0;
    *(u32*)0x10009030 = 0;
    *(u32*)0x10009040 = 0;
    *(volatile u32*)0x10009050 = 0;
    u32* p = ctarget_002f35e8_w1784(1);
    *p = 0x45;
    FlushCache(0);
    asm volatile("sync.p");
    return p;
}
}  // namespace n00133d38

// 00133de8 (was src/anon/auto80_199_queue.cpp)
namespace n00133de8 {
// Resets the VIF1 DMA path: waits for the GS, frees the packet buffer and sends the
// reset packet.
/*TARGET 00133de8*/
void kn__Vif1__reset(void) asm("_Z15kn__Vif1__resetv");
void kn__Vif1__reset(void) {
    sceGsSyncPath(0, 0);
    kn__Vif1__releasePacketBuffer();

    u32 v0 = vif1_dma_hw_reset();
    kn_vif1_dma_chan = v0;

    sceDmaSend(v0, (u32)&kn_vif1_reset_packet);
    poll_timer_status();  // poll_timer_status

    kn_vif1_busy = 0;
    kn_vif1_dmac_handler_id = 0xFFFFFFFF;
}
}  // namespace n00133de8

// 00133e50 (was src/anon/auto80_199_queue.cpp)
namespace n00133e50 {
// Adds the end packet to the VIF1 packet buffer and sends it.
/*TARGET 00133e50*/
void kn_vif1_add_end_packet(void) asm("_Z22kn_vif1_add_end_packetv");
void kn_vif1_add_end_packet(void) {
    u32 s0 = (u32)&kn_vif1_packet_buffer;

    forward_sub24_to_133980(s0, (u32)&kn_vif1_end_packet, 0, 0, 0);  // forward_sub24_to_133980
    forward_sub24_to_1338e8(s0, 0, 0, 0);  // forward_sub24_to_1338e8
    kn__Vif1PacketBuffer__getFreeSize(s0);
}
}  // namespace n00133e50

// 00133ea8 (was src/anon/auto80_199_queue.cpp)
namespace n00133ea8 {
// Ends the VIF1 packet buffers and flips the draw buffer.
/*TARGET 00133ea8*/
void kn__Vif1__endAndFlip(void) asm("_Z20kn__Vif1__endAndFlipv");
void kn__Vif1__endAndFlip(void) {
    u32 s0 = (u32)&kn_vif1_packet_buffer;

    forward_sub24_to_133980(s0, (u32)&kn_vif1_end_packet, 0, 0, 0);  // forward_sub24_to_133980
    forward_sub24_to_1338e8(s0, 0, 0, 0);  // forward_sub24_to_1338e8
    kn__Vif1PacketBuffer__swapBuffer(s0);
    forward_sub24_to_133980(s0, (u32)&D_0032a850, 0, 0, 0);  // forward_sub24_to_133980
}
}  // namespace n00133ea8

// 00133f20 (was src/anon/tiny_wrappers_more80_reloc.cpp)
namespace n00133f20 {
u32 kn__Vif1PacketBuffer__saveCurrent(u32, u32, u32, u32) asm("_Z33kn__Vif1PacketBuffer__saveCurrentjjjj");
extern u8 kn_vif1_packet_buffer asm("kn_vif1_packet_buffer");
/*TARGET 00133f20*/
u32 kn__Vif1__saveCurrent(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21kn__Vif1__saveCurrentjjjj");
u32 kn__Vif1__saveCurrent(u32 a0, u32 a1, u32 a2, u32 a3) {
    return kn__Vif1PacketBuffer__saveCurrent((u32)&kn_vif1_packet_buffer, a1, a2, a3);
}
}  // namespace n00133f20

// 00133f40 (was src/anon/tiny_wrappers_more80_reloc.cpp)
namespace n00133f40 {
u32 kn__Vif1PacketBuffer__restoreCurrent(u32, u32, u32, u32) asm("_Z36kn__Vif1PacketBuffer__restoreCurrentjjjj");
extern u8 kn_vif1_packet_buffer asm("kn_vif1_packet_buffer");
/*TARGET 00133f40*/
u32 kn__Vif1__restoreCurrent(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z24kn__Vif1__restoreCurrentjjjj");
u32 kn__Vif1__restoreCurrent(u32 a0, u32 a1, u32 a2, u32 a3) {
    return kn__Vif1PacketBuffer__restoreCurrent((u32)&kn_vif1_packet_buffer, a1, a2, a3);
}
}  // namespace n00133f40

// 00133f60 (was src/anon/tiny_wrappers_more80_reloc.cpp)
namespace n00133f60 {
u32 kn__Vif1PacketBuffer__getUsedSize(u32, u32, u32, u32) asm("_Z33kn__Vif1PacketBuffer__getUsedSizejjjj");
extern u8 kn_vif1_packet_buffer asm("kn_vif1_packet_buffer");
/*TARGET 00133f60*/
u32 kn__Vif1__getUsedSize(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21kn__Vif1__getUsedSizejjjj");
u32 kn__Vif1__getUsedSize(u32 a0, u32 a1, u32 a2, u32 a3) {
    return kn__Vif1PacketBuffer__getUsedSize((u32)&kn_vif1_packet_buffer, a1, a2, a3);
}
}  // namespace n00133f60

// 00133f80 (was src/anon/batch_w1774_g.cpp)
namespace n00133f80 {
void sceGsSyncPath(s32, s32) asm("sceGsSyncPath");
s32 vif1_dma_hw_reset(void) asm("vif1_dma_hw_reset");
void func_003058a0(s32) asm("func_003058a0");
s32 kn__Vif1__getUsedSize(void) asm("kn__Vif1__getUsedSize");
u32 vif1_packet_buffer_get_current(void*) asm("vif1_packet_buffer_get_current");
void sceDmaSend(s32, u32) asm("sceDmaSend");
extern s32 kn_vif1_dma_chan asm("kn_vif1_dma_chan");
extern volatile u8 kn_vif1_busy asm("kn_vif1_busy");
extern u8 kn_vif1_packet_buffer[] asm("kn_vif1_packet_buffer");
/*TARGET 00133f80*/
/* sync.p is the EE pipeline barrier; gcc has no C form for it. */
s32 kn__Vif1__kick(void) asm("kn__Vif1__kick");
/* sync.p is the EE pipeline barrier; gcc has no C form for it. */
s32 kn__Vif1__kick(void) {
    sceGsSyncPath(0, 0);
    kn_vif1_dma_chan = vif1_dma_hw_reset();
    *(u32*)0x10003010 = 1;
    asm volatile("sync.p");
    func_003058a0(0);
    kn_vif1_busy = 1;
    s32 r = kn__Vif1__getUsedSize();
    asm volatile("sync.p");
    sceDmaSend(kn_vif1_dma_chan, vif1_packet_buffer_get_current(kn_vif1_packet_buffer) & 0xcfffffff);
    asm volatile("sync.p");
    return r;
}
}  // namespace n00133f80

// 00134020 (was src/anon/tiny_auto80.cpp)
namespace n00134020 {
extern volatile u8 kn_vif1_busy asm("kn_vif1_busy");
/*TARGET 00134020*/
u32 kn__Vif1__isBusy(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z16kn__Vif1__isBusyjjjj");
u32 kn__Vif1__isBusy(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r2 = (u32)kn_vif1_busy;
    r2 = (u32)(r2 & 0x00ffu);
    return r2;
}
}  // namespace n00134020

// 00134030 (was src/anon/batch_w68.cpp)
namespace n00134030 {
/*TARGET 00134030*/
/* ---- 00134030: wait for VIF1 / GIF / VU0 / IPU idle ---- */
s32 poll_timer_status(void) asm("poll_timer_status");
/* ---- 00134030: wait for VIF1 / GIF / VU0 / IPU idle ---- */
s32 poll_timer_status(void) {  // poll_timer_status
    if (*(u32*)0x10009000 & 0x100) {
        // spin on COP0 condition (hand-written padding)
        asm volatile("1:\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop\n\tbc0f 1b\n\tnop");
    }
    while (*(volatile u32*)0x10003c00 & 0x1f000003) ;
    {
        u32 s;
        do { asm volatile("cfc2 %0, $vi29" : "=r"(s)); } while (s & 0x100);
    }
    while (*(volatile u32*)0x10003020 & 0xc00) ;
    return 0;
}
}  // namespace n00134030

// 001340e8 (was src/anon/batch_w44.cpp)
namespace n001340e8 {
extern "C" {
s32 kn__Vif1__getDmacHandlerId(void*);
s32 kn__Vif1__isBusy(void);
void poll_timer_status(void);
}
extern volatile u8 kn_vif1_busy asm("kn_vif1_busy");
// VIF1: waits until VIF1 is no longer busy if it has a DMA handler; otherwise resets the
// GIF mode and its state directly.
void f1340e8(void*) asm("_Z14kn__Vif1__syncPv");
void f1340e8(void* p) {
    if (kn__Vif1__getDmacHandlerId(p) >= 0) {
        while (kn__Vif1__isBusy()) poll_timer_status();
    } else {
        poll_timer_status();  // poll_timer_status
        kn_vif1_busy = 0;
    }
    *(u32*)0x10003010 = 0;  // GIF_MODE
}
}  // namespace n001340e8
// 00134150 (was unwritten gap)
namespace n00134150 {
extern "C" {
s32 func_003061d0(s32);
s32 func_00305330(s32, s32 (*)(s32), s32);
s32 func_00306238(s32);
s32 func_00305350(s32, s32);
}
extern s32 kn_vif1_dmac_handler_id asm("kn_vif1_dmac_handler_id");
extern u8 kn_vif1_busy asm("kn_vif1_busy");
s32 func_001341f8(s32) asm("func_001341f8");
// Sets up the VIF1 DMA channel and installs its interrupt handler.
void func_00134150(void) asm("func_00134150");
void func_00134150(void) {
    func_003061d0(1);
    *(u32*)0x1000e010 = 2;
    kn_vif1_dmac_handler_id = func_00305330(1, func_001341f8, -1);
    func_00306238(1);
}
// Removes the VIF1 interrupt handler.
void func_001341a0(void) asm("func_001341a0");
void func_001341a0(void) {
    func_003061d0(1);
    if (kn_vif1_dmac_handler_id >= 0) func_00305350(1, kn_vif1_dmac_handler_id);
    kn_vif1_dmac_handler_id = -1;
}
}  // namespace

// 001341e8 (was src/anon/tiny.cpp)
namespace n001341e8 {
/*TARGET 001341e8*/
u32 kn__Vif1__getDmacHandlerId(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z26kn__Vif1__getDmacHandlerIdjjjj");
extern u32 kn_vif1_dmac_handler_id asm("kn_vif1_dmac_handler_id");
u32 kn__Vif1__getDmacHandlerId(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)(kn_vif1_dmac_handler_id);
}
}  // namespace n001341e8

// 001341f8 (was unwritten gap)
namespace n001341f8 {
extern volatile u8 kn_vif1_busy asm("kn_vif1_busy");
// Stops VIF1 DMA if it is running and returns 0.
s32 func_001341f8(s32) asm("func_001341f8");
s32 func_001341f8(s32) {
    volatile u32* chcr = (u32*)0x10009000;
    u32 t = (*chcr >> 28) & 7;
    if (t != 0 && t != 7) {
        *(u32*)0x1000e010 = 2;
        *chcr |= 0x100;
    } else {
        kn_vif1_busy = 0;
    }
    asm volatile("sync.l\n\tei");
    return 0;
}
}  // namespace

// 00134258 (was src/anon/tiny_wrappers_more80_reloc.cpp)
namespace n00134258 {
u32 kn__Vif1PacketBuffer__getCurrent(u32, u32, u32, u32) asm("_Z32kn__Vif1PacketBuffer__getCurrentjjjj");
extern u8 kn_vif1_packet_buffer asm("kn_vif1_packet_buffer");
/*TARGET 00134258*/
u32 kn__Vif1__getCurrent(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z20kn__Vif1__getCurrentjjjj");
u32 kn__Vif1__getCurrent(u32 a0, u32 a1, u32 a2, u32 a3) {
    return kn__Vif1PacketBuffer__getCurrent((u32)&kn_vif1_packet_buffer, a1, a2, a3);
}
}  // namespace n00134258

// 00134278 (was src/anon/batch_w1578_g.cpp)
namespace n00134278 {
s32 kn__Vif1__getCurrent(void) asm("kn__Vif1__getCurrent");
void kn__Vif1__saveCurrent(void) asm("kn__Vif1__saveCurrent");
// Returns the current VIF1 buffer and saves it.
/*TARGET 00134278*/
s32 kn__Vif1__getCurrentAndSave(void) asm("kn__Vif1__getCurrentAndSave");
s32 kn__Vif1__getCurrentAndSave(void) {
    s32 r = kn__Vif1__getCurrent();
    kn__Vif1__saveCurrent();
    return r;
}
}  // namespace n00134278

// 001342a8 (was src/anon/tiny_jal_tail_wrappers.cpp)
namespace n001342a8 {
u32 kn_vif1_add_end_packet() asm("_Z22kn_vif1_add_end_packetv");
u32 kn__Vif1__restoreCurrent() asm("_Z24kn__Vif1__restoreCurrentv");
// Closes the immediate VIF1 packet and goes back to the saved buffer.
/*TARGET 001342a8*/
u32 kn__Vif1__closeImmediatePacket(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z30kn__Vif1__closeImmediatePacketjjjj");
u32 kn__Vif1__closeImmediatePacket(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = kn_vif1_add_end_packet();
    return kn__Vif1__restoreCurrent();
}
}  // namespace n001342a8

// 001342c8 (was src/anon/tiny_wrappers_more80_reloc.cpp)
namespace n001342c8 {
u32 kn__Vif1PacketBuffer__addGsDirectPacket(u32, u32, u32, u32) asm("_Z39kn__Vif1PacketBuffer__addGsDirectPacketjjjj");
// forward_sub24_to_133848
u32 kn__Vif1__addGsDirectPacket(u32, u32, u32, u32) asm("_Z27kn__Vif1__addGsDirectPacketjjjj");
extern u8 kn_vif1_packet_buffer asm("kn_vif1_packet_buffer");
/*TARGET 001342c8*/
u32 kn__Vif1__addGsDirectPacket(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z27kn__Vif1__addGsDirectPacketjjjj");
u32 kn__Vif1__addGsDirectPacket(u32 a0, u32 a1, u32 a2, u32 a3) {
    return kn__Vif1PacketBuffer__addGsDirectPacket((u32)&kn_vif1_packet_buffer, a0, a1, a2);
}
}  // namespace n001342c8

// 001342f8 (was unwritten gap)
namespace n001342f8 {
extern u8 kn_vif1_packet_buffer[] asm("kn_vif1_packet_buffer");
void forward_sub24_to_1337f0(void*, u32, u32) asm("forward_sub24_to_1337f0");
void func_001342f8(u32 a, u32 b) asm("func_001342f8");
void func_001342f8(u32 a, u32 b) { forward_sub24_to_1337f0(kn_vif1_packet_buffer, a, b); }
}  // namespace

// 00134320 (was src/anon/tiny_wrappers_more80_reloc.cpp)
namespace n00134320 {
u32 forward_sub24_to_133848(u32, u32, u32, u32) asm("_Z23forward_sub24_to_133848jjjj");
extern u8 kn_vif1_packet_buffer asm("kn_vif1_packet_buffer");
/*TARGET 00134320*/
u32 vif1_add_cnt_tag(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z16vif1_add_cnt_tagjjjj");
u32 vif1_add_cnt_tag(u32 a0, u32 a1, u32 a2, u32 a3) {
    return forward_sub24_to_133848((u32)&kn_vif1_packet_buffer, a0, 0x00000000u, 0x00000000u);  // forward_sub24_to_133848
}
}  // namespace n00134320

// 00134348 (was src/anon/tiny_auto80_solver.cpp)
namespace n00134348 {
// forward_sub24_to_133848
u32 forward_sub24_to_133938(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z23forward_sub24_to_133938jjjjjjjj");
extern u8 kn_vif1_packet_buffer asm("kn_vif1_packet_buffer");
// VIF1 packets: adds a NEXT tag for the given data to the shared VIF1 packet buffer.
/*TARGET 00134348*/
u32 vif1_add_next_tag(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z17vif1_add_next_tagjjjjjjjj");
u32 vif1_add_next_tag(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = r4;
    r6 = r5;
    r4 = (u32)&kn_vif1_packet_buffer;
    r5 = r15;    r7 = 0u;
    r8 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))forward_sub24_to_133938)(r4, r5, r6, r7, r8, r9, r10, r11);
}
}  // namespace n00134348

// 00134378 (was src/anon/tiny_auto80_solver.cpp)
namespace n00134378 {
u32 kn__Vif1PacketBuffer__addNextPacketSkip(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z39kn__Vif1PacketBuffer__addNextPacketSkipjjjjjjjj");
extern u8 kn_vif1_packet_buffer asm("kn_vif1_packet_buffer");
// VIF1 packets: adds a NEXT tag that skips data to the shared VIF1 packet buffer.
/*TARGET 00134378*/
u32 vif1_add_next_tag_skip(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z22vif1_add_next_tag_skipjjjjjjjj");
u32 vif1_add_next_tag_skip(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = r4;
    r6 = r5;
    r4 = (u32)&kn_vif1_packet_buffer;
    r5 = r15;    r7 = 0u;
    r8 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Vif1PacketBuffer__addNextPacketSkip)(r4, r5, r6, r7, r8, r9, r10, r11);
}
}  // namespace n00134378

// 001343a8 (was src/anon/tiny_auto80_solver.cpp)
namespace n001343a8 {
u32 forward_sub24_to_133980(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z23forward_sub24_to_133980jjjjjjjj");
extern u8 kn_vif1_packet_buffer asm("kn_vif1_packet_buffer");
// VIF1 packets: adds a CALL tag for the given data to the shared VIF1 packet buffer.
/*TARGET 001343a8*/
u32 vif1_add_call_tag(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z17vif1_add_call_tagjjjjjjjj");
u32 vif1_add_call_tag(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = r4;
    r6 = r5;
    r4 = (u32)&kn_vif1_packet_buffer;
    r5 = r15;    r7 = 0u;
    r8 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))forward_sub24_to_133980)(r4, r5, r6, r7, r8, r9, r10, r11);
}
}  // namespace n001343a8

// 001343d8 (was src/anon/tiny_auto80_solver.cpp)
namespace n001343d8 {
// forward_sub24_to_133980
u32 kn__Vif1PacketBuffer__addRefPacket(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z34kn__Vif1PacketBuffer__addRefPacketjjjjjjjj");
extern u8 kn_vif1_packet_buffer asm("kn_vif1_packet_buffer");
// VIF1 packets: adds a REF tag for the given data to the shared VIF1 packet buffer.
/*TARGET 001343d8*/
u32 kn__Vif1__addRefPacket(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z22kn__Vif1__addRefPacketjjjjjjjj");
u32 kn__Vif1__addRefPacket(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = r4;
    r6 = r5;
    r4 = (u32)&kn_vif1_packet_buffer;
    r5 = r15;    r7 = 0u;
    r8 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Vif1PacketBuffer__addRefPacket)(r4, r5, r6, r7, r8, r9, r10, r11);
}
}  // namespace n001343d8

// 00134408 (was src/anon/tiny_wrappers_more80_reloc.cpp)
namespace n00134408 {
u32 kn__Vif1PacketBuffer__openGsRegisterPacket(u32, u32, u32, u32) asm("_Z42kn__Vif1PacketBuffer__openGsRegisterPacketjjjj");
extern u8 kn_vif1_packet_buffer asm("kn_vif1_packet_buffer");
/*TARGET 00134408*/
u32 kn__Vif1__openGsRegisterPacket(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z30kn__Vif1__openGsRegisterPacketjjjj");
u32 kn__Vif1__openGsRegisterPacket(u32 a0, u32 a1, u32 a2, u32 a3) {
    return kn__Vif1PacketBuffer__openGsRegisterPacket((u32)&kn_vif1_packet_buffer, a1, a2, a3);
}
}  // namespace n00134408

// 00134428 (was src/anon/tiny_wrappers_more80_reloc.cpp)
namespace n00134428 {
u32 kn__Vif1PacketBuffer__setGsRegisterPacket(u32, u32, u32, u32) asm("_Z41kn__Vif1PacketBuffer__setGsRegisterPacketjjjj");
extern u8 kn_vif1_packet_buffer asm("kn_vif1_packet_buffer");
/*TARGET 00134428*/
u32 kn__Vif1__setGsRegisterPacket(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z29kn__Vif1__setGsRegisterPacketjjjj");
u32 kn__Vif1__setGsRegisterPacket(u32 a0, u32 a1, u32 a2, u32 a3) {
    return kn__Vif1PacketBuffer__setGsRegisterPacket((u32)&kn_vif1_packet_buffer, a0, a1, a3);
}
}  // namespace n00134428

// 00134450 (was src/anon/tiny_wrappers_more80_reloc.cpp)
namespace n00134450 {
u32 kn__Vif1PacketBuffer__closeGsRegisterPacket(u32, u32, u32, u32) asm("_Z43kn__Vif1PacketBuffer__closeGsRegisterPacketjjjj");
extern u8 kn_vif1_packet_buffer asm("kn_vif1_packet_buffer");
/*TARGET 00134450*/
u32 kn__Vif1__closeGsRegisterPacket(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z31kn__Vif1__closeGsRegisterPacketjjjj");
u32 kn__Vif1__closeGsRegisterPacket(u32 a0, u32 a1, u32 a2, u32 a3) {
    return kn__Vif1PacketBuffer__closeGsRegisterPacket((u32)&kn_vif1_packet_buffer, ((u32)(a0) & 0xffu), a2, a3);
}
}  // namespace n00134450

// 00134470 (was src/anon/tiny_wrappers_more80_reloc.cpp)
namespace n00134470 {
u32 kn__Vif1PacketBuffer__restoreTop(u32, u32, u32, u32) asm("_Z32kn__Vif1PacketBuffer__restoreTopjjjj");
extern u8 kn_vif1_packet_buffer asm("kn_vif1_packet_buffer");
/*TARGET 00134470*/
u32 kn__Vif1__restoreTop(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z20kn__Vif1__restoreTopjjjj");
u32 kn__Vif1__restoreTop(u32 a0, u32 a1, u32 a2, u32 a3) {
    return kn__Vif1PacketBuffer__restoreTop((u32)&kn_vif1_packet_buffer, a1, a2, a3);
}
}  // namespace n00134470

// 00134490 (was src/anon/tiny_wrappers_more80_reloc.cpp)
namespace n00134490 {
u32 forward_sub24_to_133848(u32, u32, u32, u32) asm("_Z23forward_sub24_to_133848jjjj");
extern u8 kn_vif1_packet_buffer asm("kn_vif1_packet_buffer");
/*TARGET 00134490*/
u32 kn__Vif1__addFlushTag(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21kn__Vif1__addFlushTagjjjj");
u32 kn__Vif1__addFlushTag(u32 a0, u32 a1, u32 a2, u32 a3) {
    return forward_sub24_to_133848((u32)&kn_vif1_packet_buffer, 0x00000000u, 0x11000000u, 0x13000000u);  // forward_sub24_to_133848
}
}  // namespace n00134490

// 001344b8 (was src/anon/batch_w18.cpp)
namespace n001344b8 {
// 0x001153e8: definition moved into src/anon/unit_00114a90.cpp

extern u8 kn_vif1_packet_buffer[] asm("kn_vif1_packet_buffer");
void forward_sub24_to_133848(void*, u32, u32, u32) asm("forward_sub24_to_133848");
/*TARGET 001344b8*/
// forward_sub24_to_133848
void kn__Vif1__setDoubleBuffer(u32 a) asm("kn__Vif1__setDoubleBuffer");
// forward_sub24_to_133848
void kn__Vif1__setDoubleBuffer(u32 a) {
    forward_sub24_to_133848(kn_vif1_packet_buffer, 0, a | 0x3000000, ((1024 - a) >> 1) | 0x2000000);  // forward_sub24_to_133848
}
}  // namespace n001344b8

// 001344f8 (was src/anon/tiny.cpp)
namespace n001344f8 {
extern u32 kn_vif1_packet_buffer asm("kn_vif1_packet_buffer");
/*TARGET 001344f8*/
u32 kn__Vif1__getPacketBuffer(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z25kn__Vif1__getPacketBufferjjjj");
u32 kn__Vif1__getPacketBuffer(u32 a0, u32 a1, u32 a2, u32 a3) {  // get_data_347c88
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)&kn_vif1_packet_buffer;
}
}  // namespace n001344f8

// 00134508 (was src/anon/batch_w47.cpp)
namespace n00134508 {
void vif1_static_init_destruct(s32, s32) asm("_Z25vif1_static_init_destructii");
// 001044f0: moved to src/common/gumimenu.cpp

extern u8 kn_vif1_packet_buffer[] asm("kn_vif1_packet_buffer");
void kn__Vif1PacketBuffer__ctor(void*) asm("kn__Vif1PacketBuffer__ctor");
void func_00133590(void*) asm("func_00133590");
/*TARGET 00134508*/
void vif1_static_init_destruct(s32 a, s32 b) asm("_Z25vif1_static_init_destructii");
void vif1_static_init_destruct(s32 a, s32 b) {
    if (b == 0xffff && a == 1) kn__Vif1PacketBuffer__ctor(kn_vif1_packet_buffer);
    if (b == 0xffff && a == 0) func_00133590(kn_vif1_packet_buffer);
}
}  // namespace n00134508

// 00134580 (was src/anon/tiny.cpp)
namespace n00134580 {
void vif1_static_init_destruct(s32, s32) asm("_Z25vif1_static_init_destructii");
/*TARGET 00134580*/
void kn__Vif1__static_init(BD_VALUE* bd) asm("_Z21kn__Vif1__static_initP8BD_VALUE");
void kn__Vif1__static_init(BD_VALUE* bd) { vif1_static_init_destruct(1, 0xffff); }
}  // namespace n00134580

// 001345a0 (was unwritten gap)
namespace n001345a0 {
void vif1_static_init_destruct(s32, s32) asm("_Z25vif1_static_init_destructii");
void func_001345a0(void) asm("func_001345a0");
void func_001345a0(void) { vif1_static_init_destruct(0, 0xffff); }
}  // namespace

