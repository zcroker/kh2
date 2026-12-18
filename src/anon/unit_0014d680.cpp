/*
 * System overview: display buffer set-up (the GS draw environment and frame buffers).
 * What it does in the game: at boot resets the GS and clears both frame buffers, sets a 512x448
 *   screen, builds the draw-environment packet (ZBUF, FRAME, TEST, ALPHA, SCISSOR), sends it by GIF
 *   DMA each frame with an optional clear colour, and can read images back from video memory
 *   (probably for screen captures and the loading screen image).
 * Main functions: dk_boot_reset_gs, dbuf_clear_both_frames, drawbuf_build_env_packet, drawbuf_send,
 *   gif_dma_send_sync, gs_store_image_sync, dk_boot_init_frame_task.
 * Globals: dk_dbuf_instance, dk_dbuf_buffer.
 * Connections: the sceGs/sceDma library and the frame task of the main loop.
 * Struct layouts: src/anon/unit_0014d680_structs.hpp.
 */
#include "../common/types.h"
#include "unit_0014d680_structs.hpp"

// Display set-up file (0x14d680-0x14e2c0): GS reset and init packet, the draw-environment and
// sprite-strip packet objects (464-byte base + zbuf/colour fields), the frame-capture
// load/store helpers on the buffer dk_dbuf_buffer, and the static init of the global dk_dbuf_instance
// (members at +0x2e0 and +0x2f0, flag byte at +0x4d0).
// Each function keeps the declarations of the old file it was matched in.

// sceGsResetPath is whole-body asm that links elsewhere: C++ linkage makes the call bind to
// the absolute alias _Z14sceGsResetPathv.
void sceGsResetPath();

// --- 0014d680
namespace n0014d680 {
extern "C" {
void sceGsResetGraph(s32, s32, s32, s32);
void dbuf_clear_both_frames();
}
// Resets the GS at boot and clears both frame buffers.
void dk_boot_reset_gs(void) asm("_Z16dk_boot_reset_gsv");
void dk_boot_reset_gs(void) {
    sceGsResetPath();
    sceGsResetGraph(0, 1, 2, 0);
    dbuf_clear_both_frames();
}
}  // namespace n0014d680

// --- 0014d6b0
namespace n0014d6b0 {
struct GsPkHdr14d { u16 qwc; u8 pad2; u8 flag; u64* data; };
struct Spr14d;
void spr14d_ctor(Spr14d*, u16, u32, u16, u16, u16, u32) asm("drawbuf_ctor");
void spr14d_dtor(void*) asm("_Z12drawbuf_dtorPv");
struct Spr14d {
    u8 pad[480];
    Spr14d(u16 a, u32 b, u16 c, u16 d, u16 e, u32 f) { spr14d_ctor(this, a, b, c, d, e, f); }
    ~Spr14d() { spr14d_dtor(this); }
};
extern "C" {
extern u64 D_0036b1a0[];
extern u64 D_0036b120[];
extern u64 D_0036b160[];
void gif_dma_send_sync(GsPkHdr14d*);
void sceGsSyncPath(s32, s32);
void store_3bytes_470(Spr14d*, u32, u32, u32) asm("_Z16store_3bytes_470jjjj");
void store_byte_473(Spr14d*, u32) asm("_Z14store_byte_473jjjj");
void drawbuf_build_packets(Spr14d*) asm("_Z21drawbuf_build_packetsj");
void drawbuf_send(Spr14d*) asm("_Z12drawbuf_sendj");

static inline __attribute__((always_inline)) void gsInit14d() {
    s32 timeout = 0;
    u64 pk[44];
    GsPkHdr14d hdr;
    pk[0] = 0x1000000000008015ULL;
    pk[1] = 0xe;
    for (s32 i = 0; i < 7; i++) {
        pk[2 + i * 2] = pk[16 + i * 2] = D_0036b1a0[i];
        pk[3 + i * 2] = D_0036b120[i];
        pk[17 + i * 2] = D_0036b160[i];
    }
    pk[30] = 1;
    pk[31] = 0x1a;
    pk[32] = 1;
    pk[33] = 0x46;
    pk[34] = 0;
    pk[35] = 0x45;
    pk[36] = 0;
    pk[37] = 0x49;
    pk[38] = -4;
    pk[39] = 0x44;
    pk[40] = 0x8000000080ULL;
    pk[41] = 0x3b;
    pk[42] = 0;
    pk[43] = 0x22;
    hdr.qwc = 0x16;
    hdr.flag = 0;
    hdr.data = pk;
    gif_dma_send_sync(&hdr);
    sceGsSyncPath(0, timeout);
}
// GS init packet, then two sprite objects drawn with a path sync after each.
void dbuf_clear_both_frames(void) {
    gsInit14d();
    Spr14d a(1, 0, 512, 448, 49, 112);
    store_3bytes_470(&a, 0, 0, 0);
    store_byte_473(&a, 1);
    drawbuf_build_packets(&a);
    drawbuf_send(&a);
    sceGsSyncPath(0, 0);
    Spr14d b(0, 216, 512, 416, 49, 112);
    store_3bytes_470(&b, 0, 0, 0);
    store_byte_473(&b, 1);
    drawbuf_build_packets(&b);
    drawbuf_send(&b);
    sceGsSyncPath(0, 0);
}
}
}  // namespace n0014d6b0

// --- 0014d8a8
namespace n0014d8a8 {
extern u32 dbuf_gif_dma_chan asm("dbuf_gif_dma_chan");
u32 sceDmaGetChan(u32, u32, u32, u32) asm("sceDmaGetChan");
// Gets the GIF DMA channel and stores it.
u32 dbuf_get_gif_dma_chan(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21dbuf_get_gif_dma_chanjjjj");
u32 dbuf_get_gif_dma_chan(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u;
    r4 = (u32)((s32)0u + (2));
    r2 = sceDmaGetChan(r4, r5, r6, r7);
    dbuf_gif_dma_chan = r2;
    return r2;
}
}  // namespace n0014d8a8

// --- 0014d8d0
namespace n0014d8d0 {
extern "C" {
extern void* dbuf_gif_dma_chan;
void func_003058a0(u32);
void sceGsSyncPath(u32, u32);
void sceDmaSend(void*, void*);
// Waits for the GIF path to be idle, then sends a packet by DMA.
void gif_dma_send_sync(void* p) {
    func_003058a0(0);
    sceGsSyncPath(0, 0);
    sceDmaSend(dbuf_gif_dma_chan, p);
}
}
}  // namespace n0014d8d0

// --- 0014d910
namespace n0014d910 {
extern "C" {
extern u32 dbuf_gif_dma_chan;
void sceGsSyncPath(u32, u32);
void sceDmaSend(u32, u32);
void gif_dma_send(u32 a) {
    sceGsSyncPath(0, 0);
    sceDmaSend(dbuf_gif_dma_chan, a);
}
}
}  // namespace n0014d910

// --- 0014d948 (old copy built with -fno-strict-aliasing)
namespace n0014d948 {
// GS register value builders (same bit layout as the GS manual's ZBUF/FRAME/SCISSOR/XYOFFSET).
#define W2380_GS_ZBUF(zbp, psm, zmsk) ((u64)(zbp) | ((u64)(psm) << 24) | ((u64)(zmsk) << 32))
#define W2380_GS_FRAME(fbp, fbw, psm, fbmsk) \
    ((u64)(fbp) | ((u64)(fbw) << 16) | ((u64)(psm) << 24) | ((u64)(fbmsk) << 32))
#define W2380_GS_SCISSOR(x0, x1, y0, y1) \
    ((u64)(x0) | ((u64)(x1) << 16) | ((u64)(y0) << 32) | ((u64)(y1) << 48))
#define W2380_GS_XYOFFSET(ofx, ofy) ((u64)(ofx) | ((u64)(ofy) << 32))

struct W2380DmaTag {
    u16 qwc; u8 pad; u8 id; void* next;
    void Set(u16 q, void* n) { qwc = q; id = 0; next = n; }
};
struct W2380DrawEnv {
    u32 fbp; u16 w; u16 h; u16 psm; u8 pad0[6];
    W2380DmaTag tag; u8 pad1[8];
    u64 giftag[2];
    u64 zbuf, zbufReg;
    u64 frame, frameReg;
    u64 test, testReg;
    u64 alpha, alphaReg;
    u64 scissor, scissorReg;
    u64 xyoffset, xyoffsetReg;
    u8 pad2[464 - 144];
    u32 zbp; u16 zpsm;
};

extern "C" {
// Builds the draw-environment DMA packet: GIF tag (A+D, 6 regs) for ZBUF, FRAME, TEST, ALPHA,
// SCISSOR and XYOFFSET, centred on the 4096x4096 GS primitive space.
void drawbuf_build_env_packet(W2380DrawEnv* e)
{
    e->giftag[0] = 0x6000000000008001ULL;
    e->giftag[1] = 0xeeeeee;
    e->zbuf = W2380_GS_ZBUF(e->zbp, e->zpsm, 0);
    e->zbufReg = 0x4e;
    e->frame = W2380_GS_FRAME(e->fbp, e->w >> 6, e->psm, 0);
    e->frameReg = 0x4c;
    e->test = 0x30000;
    e->testReg = 0x47;
    e->alpha = 0x44;
    e->alphaReg = 0x42;
    e->scissor = W2380_GS_SCISSOR(0, e->w - 1, 0, e->h - 1);
    e->scissorReg = 0x40;
    e->xyoffset = W2380_GS_XYOFFSET((2048 - (e->w >> 1)) << 4, (2048 - (e->h >> 1)) << 4);
    e->xyoffsetReg = 0x18;
    e->tag.Set(7, e->giftag);
}
}
#undef W2380_GS_ZBUF
#undef W2380_GS_FRAME
#undef W2380_GS_SCISSOR
#undef W2380_GS_XYOFFSET
}  // namespace n0014d948

// --- 0014da40 (old copy built with -fno-strict-aliasing)
namespace n0014da40 {
typedef u64 u_long;
#define GIF_TAG(nloop, eop, pre, prim, flg, nreg) \
    ((u_long)(nloop) | ((u_long)(eop)<<15) | ((u_long)(pre) << 46) | \
    ((u_long)(prim)<<47) | ((u_long)(flg)<<58) | ((u_long)(nreg)<<60))
#define GS_RGBAQ(r, g, b, a, q) \
    ((u_long)(r) | ((u_long)(g) << 8) | ((u_long)(b) << 16) | \
    ((u_long)(a) << 24) | ((u_long)(q) << 32))
#define GS_XYZ(x, y, z) ((u_long)(x) | ((u_long)(y) << 16) | ((u_long)(z) << 32))
struct Pk14da40 { u16 qwc; u8 pad2; u8 id; void* addr; u8 pad8[8]; };
struct XY14da40 { u64 a; u64 b; };
struct S14da40 {
    u8 pad0[4]; u16 w; u16 h; u8 pad8[0x88];
    Pk14da40 pk; u64 tag[2]; u64 prim[2]; u64 tag2[2]; XY14da40 xy[0x10]; u8 pad1d0[6]; u8 r, g, b;
};
extern "C" {
// Builds the GS packet that clears a draw buffer: GIF tag, colour and rectangle corners.
void drawbuf_build_clear_packet(S14da40* s) {
    int n = s->w >> 5;
    s->tag[0] = GIF_TAG(1, 0, 0, 0, 1, 2);
    s->tag[1] = 0x10;
    s->prim[0] = 6;
    s->prim[1] = GS_RGBAQ(s->r, s->g, s->b, 0x80, 1);
    s->tag2[0] = GIF_TAG(n, 1, 0, 0, 1, 2);
    s->tag2[1] = 0x55;
    u32 x = (s64)(0x800 - (s->w >> 1)) * 16;
    u32 y = (s64)(0x800 - (s->h >> 1)) * 16;
    if (n) {
        u32 xb = x + 512;
        u32 xa = x;
        S14da40* q = s;
        int c = n;
        do {
            q->xy[0].a = GS_XYZ(xa, y, 0);
            q->xy[0].b = GS_XYZ(xb, y + s->h * 16, 0);
            q = (S14da40*)((u8*)q + 16); xb += 512; xa += 512;
        } while (--c);
    }
    Pk14da40* p = &s->pk;
    p->id = 0;
    p->addr = s->tag;
    s->pk.qwc = (n * sizeof(XY14da40) + 0x30) >> 4;
}
}
#undef GIF_TAG
#undef GS_RGBAQ
#undef GS_XYZ
}  // namespace n0014da40

// --- 0014db78
namespace n0014db78 {
extern "C" {
void vec3_set_shorts(u8*, u16, u32, u16, u16);
// Sets up a draw buffer's frame and Z buffer settings.
void drawbuf_set(u8* p, u16 a, u32 b, u16 c, u16 d, u16 e, u32 f) {
    vec3_set_shorts(p, a, b, c, d);
    ((DrawBuf*)p)->zpsm = e;
    ((DrawBuf*)p)->zbp = f;
}
}
}  // namespace n0014db78

// --- 0014dbc8
namespace n0014dbc8 {
extern "C" {
void zero_fields_0_4_6_8(u8*);
void drawbuf_init_zero(u8* p) {
    zero_fields_0_4_6_8(p);  // zero_fields_0_4_6_8
    ((DrawBuf*)p)->zbp = 0;
    ((DrawBuf*)p)->zpsm = 0;
    ((DrawBuf*)p)->clear_r = 0;
    ((DrawBuf*)p)->clear_g = 0;
    ((DrawBuf*)p)->clear_b = 0;
    ((DrawBuf*)p)->clear_on = 0;
}
}
}  // namespace n0014dbc8

// --- 0014dc08
namespace n0014dc08 {
extern "C" {
void zero_fields_0_4_6_8(u8*);
void drawbuf_reset(u8* p) {
    zero_fields_0_4_6_8(p);  // zero_fields_0_4_6_8
    ((DrawBuf*)p)->zbp = 0;
    ((DrawBuf*)p)->zpsm = 0;
    ((DrawBuf*)p)->clear_r = 0;
    ((DrawBuf*)p)->clear_g = 0;
    ((DrawBuf*)p)->clear_b = 0;
    ((DrawBuf*)p)->clear_on = 0;
}
}
}  // namespace n0014dc08

// --- 0014dc48
namespace n0014dc48 {
extern "C" {
void obj_store_masked(void*, u16, u32, u16, u16);  // obj_store_masked
// Draw buffer set-up: sets the frame buffer format and size, the Z buffer address and
// format, and clears the clear color.
void drawbuf_init(u8* p, u16 a, u32 b, u16 c, u16 d, u16 e, u32 f) {
    obj_store_masked(p, a, b, c, d);  // obj_store_masked
    ((DrawBuf*)p)->zbp = f;
    ((DrawBuf*)p)->zpsm = e;
    ((DrawBuf*)p)->clear_r = 0;
    ((DrawBuf*)p)->clear_g = 0;
    ((DrawBuf*)p)->clear_b = 0;
    ((DrawBuf*)p)->clear_on = 0;
}
}
}  // namespace n0014dc48

// --- 0014dca8
namespace n0014dca8 {
extern "C" {
void obj_store_masked(u8*, u16, u32, u16, u16);  // obj_store_masked
// Draw buffer constructor: sets the frame buffer format and size, the Z buffer address
// and format, and clears the clear color.
void drawbuf_ctor(u8* p, u16 a, u32 b, u16 c, u16 d, u16 e, u32 f) {
    obj_store_masked(p, a, b, c, d);  // obj_store_masked
    ((DrawBuf*)p)->zbp = f;
    ((DrawBuf*)p)->zpsm = e;
    ((DrawBuf*)p)->clear_r = 0;
    ((DrawBuf*)p)->clear_g = 0;
    ((DrawBuf*)p)->clear_b = 0;
    ((DrawBuf*)p)->clear_on = 0;
}
}
}  // namespace n0014dca8

// --- 0014dd08 (gap: empty destructor copy before 0x14dd10)
namespace n0014dd08 {
void func_0014dd08(void* self) asm("func_0014dd08");
void func_0014dd08(void* self) {}
}  // namespace n0014dd08

// --- 0014dd10
namespace n0014dd10 {
void drawbuf_dtor(void* self) asm("_Z12drawbuf_dtorPv");
void drawbuf_dtor(void* self) {}
}  // namespace n0014dd10

// --- 0014dd18
namespace n0014dd18 {
extern "C" u32 drawbuf_build_env_packet(...);
extern "C" u32 drawbuf_build_clear_packet(...);
// Builds the draw buffer packets: environment, then the clear packet when clearing is
// on.
void drawbuf_build_packets(u32 a0) asm("_Z21drawbuf_build_packetsj");
void drawbuf_build_packets(u32 a0) {
    u32 s0 = a0;
    drawbuf_build_env_packet(a0);
    if (((DrawBuf*)s0)->clear_on == (u8)1u) {
        drawbuf_build_clear_packet(s0);
        return;
    }
}
}  // namespace n0014dd18

// --- 0014dd60
namespace n0014dd60 {
typedef DrawBuf S;
// Sets the screen clear color.
void store_3bytes_470(S* p, u8 r, u8 g, u8 b) asm("_Z16store_3bytes_470jjjj");
void store_3bytes_470(S* p, u8 r, u8 g, u8 b) {
    p->clear_r = r;
    p->clear_g = g;
    p->clear_b = b;
}
}  // namespace n0014dd60

// --- 0014dd80
namespace n0014dd80 {
extern "C" {
// Returns the screen clear color.
void drawbuf_get_clear_color(u8* p, u8* a, u8* b, u8* c) {
    *a = ((DrawBuf*)p)->clear_r;
    *b = ((DrawBuf*)p)->clear_g;
    *c = ((DrawBuf*)p)->clear_b;
}
}
}  // namespace n0014dd80

// --- 0014dda0
namespace n0014dda0 {
void store_byte_473(u32 drawBuf, u32 a1, u32 a2, u32 a3) asm("_Z14store_byte_473jjjj");
void store_byte_473(u32 drawBuf, u32 a1, u32 a2, u32 a3) {  // store_byte_473
    (void)a2;
    (void)a3;
    u32 v = a1 & 0x00ffu;
    ((DrawBuf*)drawBuf)->clear_on = (u8)v;
}
}  // namespace n0014dda0

// --- 0014ddb0
namespace n0014ddb0 {
void gif_dma_send_sync(u32) asm("gif_dma_send_sync");
// Sends a draw buffer's GS environment packet and, if clearing is on, builds the clear
// colour from its RGB bytes and sends the clear packet.
void drawbuf_send(u32 drawBuf) asm("_Z12drawbuf_sendj");
void drawbuf_send(u32 drawBuf) {
    DrawBuf* s0 = (DrawBuf*)drawBuf;
    gif_dma_send_sync((u32)((DrawBuf*)drawBuf)->env_pk);
    u32 p = (u32)s0->clear_pk;
    if (s0->clear_on != 1) {
        return;
    }

    u8 b2 = s0->clear_b;
    u8 b0 = s0->clear_r;
    u8 b1 = s0->clear_g;
    u64 v = ((u64)b0) | (1ULL << 32);
    u64 t = (((u64)b2) << 16) | (1ULL << 31);
    v |= t;
    v |= ((u64)b1) << 8;
    s0->clear_color = v;
    gif_dma_send_sync(p);
}
}  // namespace n0014ddb0

// --- 0014de30
namespace n0014de30 {
extern "C" {
void gs_load_image(u32, u32, u32, u32, u32, u32, u32);
struct P14d { u32 pad; s16 w; u16 h; };
void dbuf_load_frame_fields(P14d* p, u8* q, s32 n) {
    gs_load_image((u32)q, 1, (s16)(n << 5), p->w, (u32)p->h >> 1, 0, 0);
    gs_load_image((u32)(q + 0x4e000), 1, (s16)(n << 5), p->w, (u32)p->h >> 1, (u32)p->h >> 1, 1);
}
}
}  // namespace n0014de30

// --- 0014dec0
namespace n0014dec0 {
extern "C" {
extern u8 dbuf_store_image_packet[];
void sceGsSetDefStoreImage(u8*, s16, u32, u32, u32, u32, s16, s16);
void func_003058a0(u32);
void sceGsSyncPath(u32, u32);
void sceGsExecStoreImage(u8*, u32);
// Reads an image back from GS video memory and waits for it.
void gs_store_image_sync(s16* a, u32 b) {
    sceGsSetDefStoreImage(dbuf_store_image_packet, (u16)a[0] << 5, (u16)a[2] >> 6, 1, 0, 0, a[2], a[3]);
    func_003058a0(0);
    sceGsSyncPath(0, 0);
    sceGsExecStoreImage(dbuf_store_image_packet, b);
}
}
}  // namespace n0014dec0

// --- 0014df48 (gap: frame task callback registered by 0x14dfa8)
namespace n0014df48 {
extern u8 dk_dbuf_instance[] asm("dk_dbuf_instance");
extern u8 D_0034a3e0 asm("D_0034a3e0");
void dk__Dbuf__clearDrawFrame(void*) asm("dk__Dbuf__clearDrawFrame");
void func_0014e098(u32) asm("_Z13func_0014e098j");
// Clears the draw frame and, when asked, loads image 216 (probably the loading screen).
void func_0014df48(void) asm("func_0014df48");
void func_0014df48(void) {
    dk__Dbuf__clearDrawFrame(dk_dbuf_instance);
    if (D_0034a3e0 == 1) {
        func_0014e098(216);
    }
}
}  // namespace n0014df48

// --- 0014df88
namespace n0014df88 {
extern u8 D_0034a3e0 asm("D_0034a3e0");
void func_0014df88(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_0014df88jjjj");
void func_0014df88(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    u32 v = (u32)((s32)1);
    D_0034a3e0 = (u8)v;
}
}  // namespace n0014df88

// --- 0014df98
namespace n0014df98 {
extern u8 D_0034a3e0 asm("D_0034a3e0");
void zero_global_byte(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z16zero_global_bytejjjj");
void zero_global_byte(u32 a0, u32 a1, u32 a2, u32 a3) {  // zero_global_byte
    D_0034a3e0 = (u8)0;
}
}  // namespace n0014df98

// --- 0014dfa8
namespace n0014dfa8 {
extern "C" {
void* ptr_add736(void*);
void* ptr_add752(void*);  // ptr_add752
void frame_set_with_offset_3(void*, s32, s32, s32, s32, s32, s32, s32);
void drawbuf_set(void*, s32, s32, s32, s32, s32, s32);
void store_3bytes_470(void*, s32, s32, s32) asm("_Z16store_3bytes_470jjjj");  // store_3bytes_470
void store_byte_473(void*, s32) asm("_Z14store_byte_473jjjj");  // store_byte_473
void drawbuf_build_packets(void*) asm("_Z21drawbuf_build_packetsj");
void dbuf_build_copy_packet(void*);
void func_00102788(u32, s32, s32, void (*)(void));
void func_0014df48(void);
extern u8 dk_dbuf_instance[];
extern u32 D_0032b91c;
}
// Boot setup task: sets the frame and draw buffers for a 512x448 screen.
void dk_boot_init_frame_task() asm("_Z23dk_boot_init_frame_taskv");
void dk_boot_init_frame_task() {
    void* a = ptr_add736(dk_dbuf_instance);
    void* b = ptr_add752(dk_dbuf_instance);  // ptr_add752
    frame_set_with_offset_3(a, 1, 1, 0, 512, 448, 0, 0);
    drawbuf_set(b, 0, 216, 512, 416, 49, 112);
    store_3bytes_470(b, 0, 0, 0);  // store_3bytes_470
    store_byte_473(b, 1);  // store_byte_473
    drawbuf_build_packets(b);
    dbuf_build_copy_packet(dk_dbuf_instance);
    func_00102788(D_0032b91c, 0, 100000, func_0014df48);
}
}  // namespace n0014dfa8

// --- 0014e088
namespace n0014e088 {
extern u8 dk_dbuf_instance asm("dk_dbuf_instance");
u32 dbuf_get_instance(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z17dbuf_get_instancejjjj");
u32 dbuf_get_instance(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)&dk_dbuf_instance;
}
}  // namespace n0014e088

// --- 0014e098, 0014e0d8
namespace n0014e098 {
extern u8 dk_dbuf_buffer asm("dk_dbuf_buffer");
extern u8 dk_dbuf_instance asm("dk_dbuf_instance");
u32 dbuf_load_frame_fields(u32, u32, u32, u32, u32, u32, u32, u32) asm("dbuf_load_frame_fields");
u32 gs_store_image_sync(u32, u32, u32, u32, u32, u32, u32, u32) asm("gs_store_image_sync");
u32 ptr_add752(u32, u32, u32, u32, u32, u32, u32, u32) asm("ptr_add752");  // ptr_add752
// Loads the frame settings for the second display buffer.
u32 func_0014e098(u32 a0) asm("_Z13func_0014e098j");
u32 func_0014e098(u32 a0) {
    u32 s0 = a0;
    u32 v0 = ((u32(*)(u32))ptr_add752)((u32)&dk_dbuf_instance);
    return ((u32(*)(u32, u32, u32))dbuf_load_frame_fields)(v0, (u32)&dk_dbuf_buffer, s0);
}

u32 func_0014e0d8(void) asm("_Z13func_0014e0d8v");
u32 func_0014e0d8(void) {
    u32 v0 = ((u32(*)(u32))ptr_add752)((u32)&dk_dbuf_instance);
    return ((u32(*)(u32, u32))gs_store_image_sync)(v0, (u32)&dk_dbuf_buffer);
}
}  // namespace n0014e098

// --- 0014e108 (gap: address of the capture buffer)
namespace n0014e108 {
extern u8 dk_dbuf_buffer[] asm("dk_dbuf_buffer");
u8* func_0014e108(void) asm("func_0014e108");
u8* func_0014e108(void) { return dk_dbuf_buffer; }
}  // namespace n0014e108

// --- 0014e118
namespace n0014e118 {
extern u8 dk_dbuf_buffer asm("dk_dbuf_buffer");
u32 memset(u32, u32, u32, u32) asm("memset");
u32 dbuf_clear_image_buffer(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23dbuf_clear_image_bufferjjjj");
u32 dbuf_clear_image_buffer(u32 a0, u32 a1, u32 a2, u32 a3) {
    return memset((u32)&dk_dbuf_buffer, 0x00000000u, 0x0009c000u, a3);
}
}  // namespace n0014e118

// --- 0014e140
namespace n0014e140 {
extern "C" {
extern u8 dk_dbuf_instance[];
void* ptr_add752(void*);  // ptr_add752
void store_3bytes_470(void*, u8, u8, u8) asm("_Z16store_3bytes_470jjjj");  // store_3bytes_470
void dbuf_set_clear_color(u8 a, u8 b, u8 c) {
    store_3bytes_470(ptr_add752(dk_dbuf_instance), a, b, c);  // store_3bytes_470
}
}
}  // namespace n0014e140

// --- 0014e198 (gap: read back the three colour bytes)
namespace n0014e198 {
extern u8 dk_dbuf_instance[] asm("dk_dbuf_instance");
void* ptr_add752(void*) asm("ptr_add752");
void drawbuf_get_clear_color(void*, u8*, u8*, u8*) asm("drawbuf_get_clear_color");
void func_0014e198(u8* a, u8* b, u8* c) asm("func_0014e198");
void func_0014e198(u8* a, u8* b, u8* c) {
    drawbuf_get_clear_color(ptr_add752(dk_dbuf_instance), a, b, c);
}
}  // namespace n0014e198

// --- 0014e1f0 (static init, matched as a plain function)
namespace n0014e1f0 {
struct NoTail { ~NoTail() {} };
struct S349 { u8 pad[736]; u8 a[16]; u8 b[480]; u8 c; };
extern S349 dk_dbuf_instance asm("dk_dbuf_instance");
void gsrect_init_direct_u16(u8*) asm("gsrect_init_direct_u16");
void drawbuf_reset(u8*) asm("drawbuf_reset");
void drawbuf_dtor(u8*) asm("_Z12drawbuf_dtorPv");
// Static constructor/destructor for the display buffers: sets up the GS rectangle and
// draw buffer at start-up and frees the draw buffer at exit.
void unit_0014d680__static_init_and_destroy(s32 a, s32 b) asm("_Z38unit_0014d680__static_init_and_destroyii");
void unit_0014d680__static_init_and_destroy(s32 a, s32 b) {
    NoTail g;
    if (b == 0xffff && a == 1) {
        S349* s = &dk_dbuf_instance;
        gsrect_init_direct_u16(s->a);
        drawbuf_reset(s->b);
        s->c = 0x80;
    }
    if (b == 0xffff && a == 0) {
        S349* s = &dk_dbuf_instance;
        drawbuf_dtor(s->b);
    }
}
}  // namespace n0014e1f0

// --- 0014e280, 0014e2a0 (_GLOBAL__I_ / _GLOBAL__D_ stubs as plain functions)
namespace n0014e280 {
struct BD_VALUE;
void unit_0014d680__static_init_and_destroy(s32, s32) asm("_Z38unit_0014d680__static_init_and_destroyii");
void unit_0014d680__static_init(BD_VALUE* bd) asm("_Z26unit_0014d680__static_initP8BD_VALUE");
void unit_0014d680__static_init(BD_VALUE* bd) { unit_0014d680__static_init_and_destroy(1, 0xffff); }
void func_0014e2a0(BD_VALUE* bd) asm("func_0014e2a0");
void func_0014e2a0(BD_VALUE* bd) { unit_0014d680__static_init_and_destroy(0, 0xffff); }
}  // namespace n0014e280
