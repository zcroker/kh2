/*
 * System overview: the image upload packet builder of the VU1 renderer.
 * What it does in the game: kn::VU1Draw::makeSendImagePacket uploads an image to GS memory through
 *   the VIF1 packet buffer, splitting it in two transfers when it crosses a page row (cases for
 *   32/16/8/4-bit images).
 * Connections: kn::Vif1PacketBuffer and kn_vif1_packet_add_direct.
 */
// Linked unit 0x001097e8-0x00109c30 (GS image upload; was whole asm in src/anon/asm_001097e8.s).
#include "../common/types.h"

namespace n001097e8 {
struct GifTag97e8 { u64 nloop : 15, eop : 1, pad : 48; u64 regs; };
struct ImgPkt97e8 {
    u64 tag[2];
    u64 bitbltbuf, r0;
    u64 trxpos, r1;
    u64 trxreg, r2;
    u64 trxdir, r3;
    GifTag97e8 img;
};
struct PkCtx97e8 { u32 buf; } __attribute__((aligned(16)));

ImgPkt97e8* kn_vif1_packet_add_direct(PkCtx97e8*, s32, u32) asm("kn_vif1_packet_add_direct");
void clear_quads_set_flags(ImgPkt97e8*) asm("clear_quads_set_flags");
void kn__Vif1PacketBuffer__addGsDirectPacket_2(PkCtx97e8*, u8*, s32, s32) asm("kn__Vif1PacketBuffer__addGsDirectPacket_2");
void entry16_init_flag16(PkCtx97e8*, s32, u32, u32) asm("entry16_init_flag16");
void entry16_init_flag96(PkCtx97e8*, s32, u32, u32) asm("entry16_init_flag96");

/*TARGET 001097e8*/
// Uploads an image to GS memory, splitting it in two transfers when it crosses a page row.
// Cases are in 32/16/8/4-bit order and the function leaves early when there is no second part
// (the two end calls are merged by cross-jumping). The tag count needs one scheduling slot
// between its conversion and the call arguments, else the scheduler moves the data argument one
// packet store early: the second call gets it from its last argument written as z + 1 - n (folded
// to 0 only after CSE, so a pseudo copy sits in that slot); the first call still uses an empty asm.
void kn__VU1Draw__makeSendImagePacket(u32 buf, u32 dbp, u32 dbw, u32 dsax, u32 dsay, u32 w, u32 h, u32 psm, u8* data) asm("kn__VU1Draw__makeSendImagePacket");
void kn__VU1Draw__makeSendImagePacket(u32 buf, u32 dbp, u32 dbw, u32 dsax, u32 dsay, u32 w, u32 h, u32 psm, u8* data)
{
    PkCtx97e8 pk;
    u32 dbp2 = dbp;
    u32 qwc = 0;
    u32 h2 = 0;
    u8* data2 = 0;
    u32 qwc2 = 0;
    ImgPkt97e8* g;

    switch (psm) {
    case 0: case 1: case 27: case 36: case 44: case 48: case 49:
        while (dsay >= 32) {
            dsay -= 32;
            dbp += dbw * 32;
        }
        if (dsay + h > 32) {
            h2 = dsay + h - 32;
            h -= h2;
            dbp2 = dbp + dbw * 32;
            data2 = data + w * h * 4;
            qwc2 = w * h2 / 4;
        }
        qwc = w * h / 4;
        break;
    case 2: case 10: case 50: case 58:
        while (dsay >= 64) {
            dsay -= 64;
            dbp += dbw * 32;
        }
        if (dsay + h > 64) {
            h2 = dsay + h - 64;
            h -= h2;
            dbp2 = dbp + dbw * 32;
            data2 = data + w * h * 2;
            qwc2 = w * h2 / 8;
        }
        qwc = w * h / 8;
        break;
    case 19:
        while (dsay >= 64) {
            dsay -= 64;
            dbp += (dbw + 1) / 2 * 32;
        }
        if (dsay + h > 64) {
            h2 = dsay + h - 64;
            h -= h2;
            dbp2 = dbp + (dbw + 1) / 2 * 32;
            data2 = data + w * h;
            qwc2 = w * h2 / 16;
        }
        qwc = w * h / 16;
        break;
    case 20:
        while (dsay >= 128) {
            dsay -= 128;
            dbp += (dbw + 1) / 2 * 32;
        }
        if (dsay + h > 128) {
            h2 = dsay + h - 128;
            h -= h2;
            dbp2 = dbp + (dbw + 1) / 2 * 32;
            data2 = data + w * h / 2;
            qwc2 = w * h2 / 32;
        }
        qwc = w * h / 32;
        break;
    }
    pk.buf = buf;
    g = kn_vif1_packet_add_direct(&pk, 6, 0x13000000);
    clear_quads_set_flags(g);
    g->bitbltbuf = ((u64)dbp << 32) | ((u64)dbw << 48) | ((u64)psm << 56);
    g->trxpos = ((u64)dsax << 32) | ((u64)dsay << 48);
    g->trxreg = (u64)w | ((u64)h << 32);
    g->img.nloop = qwc;
    {
        s32 n = g->img.nloop;
        asm("" : "+r"(n));
        kn__Vif1PacketBuffer__addGsDirectPacket_2(&pk, data, n, 0);
    }
    if (!data2) {
        entry16_init_flag96(&pk, 0, 0x11000000, 0x13000000);
        return;
    }
    entry16_init_flag16(&pk, 0, 0x11000000, 0x13000000);
    g = kn_vif1_packet_add_direct(&pk, 6, 0x13000000);
    clear_quads_set_flags(g);
    g->bitbltbuf = ((u64)dbp2 << 32) | ((u64)dbw << 48) | ((u64)psm << 56);
    g->trxpos = (u64)dsax << 32;
    g->trxreg = (u64)w | ((u64)h2 << 32);
    g->img.nloop = qwc2;
    {
        s32 n = g->img.nloop;
        s32 z = n - 1;
        kn__Vif1PacketBuffer__addGsDirectPacket_2(&pk, data2, n, z + 1 - n);
    }
    entry16_init_flag96(&pk, 0, 0x11000000, 0x13000000);
}
}  // namespace n001097e8
