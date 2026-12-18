/*
 * System overview: texture loading for TIM2 images.
 * What it does in the game: dk::Tim2::loadImage uploads a TIM2 picture to GS video memory at a
 *   given block (in two halves when it is large) and its colour table (CLUT), then returns the TEX0
 *   register value that draws with it.
 * Connections: used by the 2D and model code that draws TIM2 textures (dk library).
 */
/* dk__Tim2__loadImage: uploads a texture (two halves when size > 32767) and its CLUT, returns the TEX0 value. Row needs -fno-strict-aliasing: the texture parameters are plain locals that reload spills, and without strict aliasing their stack slots conflict with the header loads in sched2. cpsm is a named zero so the 1<<61 term stays outermost in the OR tree. */
#include "../common/types.h"
extern "C" {
struct LoadImage166148 { u8 data[96]; };
struct Hdr166148 { u8 pad0[8]; u32 size; u16 off; u8 pad1[4]; u8 clutFmt; u8 format; u16 w; u16 h; };
extern LoadImage166148 gs_load_image_packets[2];
s32 ceil_log2(u16);
s32 sceGsSetDefLoadImage(LoadImage166148*, s16, s16, s16, s16, s16, s16, s16);
void func_003058a0(s32);
s32 sceGsExecLoadImage(LoadImage166148*, void*);
// Uploads a TIM2 texture `img` to GS memory at `tbp` (in two halves when it is
// large) and its CLUT at `cbp`. Returns the TEX0 register value for it.
u64 dk__Tim2__loadImage(u8* img, s32 tbp, s32 cbp)
{
    u8* pix; s32 tcc, psm, tbw, tw, th;
    s32 xpsm; s32 cpsm = 0; u8* data;
    Hdr166148* h = (Hdr166148*)(img + 16);
    data = (u8*)h + h->off;
    tcc = 1;
    tbw = h->w >> 6;
    pix = data + h->size;
    xpsm = 0;
    psm = 0;
    tw = ceil_log2(h->w);
    s32 xbw = tbw;
    th = ceil_log2(h->h);
    s32 xw = h->w;
    s32 xh = h->h;
    switch (h->format) {
    case 0:
        break;
    case 1:
        xpsm = 2;
        psm = xpsm;
        tcc = 0;
        break;
    case 2:
        xpsm = 1;
        psm = xpsm;
        tcc = 0;
        break;
    case 3:
        psm = 0;
        xpsm = 0;
        break;
    case 4:
        xpsm = 20;
        psm = xpsm;
        break;
    case 5:
        xpsm = 19;
        psm = xpsm;
        break;
    case 6:
        psm = 20;
        xpsm = 0;
        xbw = h->w >> 7;
        xw = h->w >> 1;
        xh = h->h >> 2;
        break;
    case 7:
        xh = h->h >> 1;
        psm = 19;
        xpsm = 0;
        xbw = h->w >> 7;
        xw = h->w >> 1;
        break;
    }
    if (h->size > 32767) {
        sceGsSetDefLoadImage(&gs_load_image_packets[1], tbp, xbw, xpsm, 0, 0, xw, xh >> 1);
        func_003058a0(0);
        sceGsExecLoadImage(&gs_load_image_packets[1], data);
        sceGsSetDefLoadImage(&gs_load_image_packets[0], tbp, xbw, xpsm, 0, xh >> 1, xw, xh >> 1);
        func_003058a0(0);
        sceGsExecLoadImage(&gs_load_image_packets[0], data + (h->size >> 1));
    } else {
        sceGsSetDefLoadImage(&gs_load_image_packets[0], tbp, xbw, xpsm, 0, 0, xw, xh);
        func_003058a0(0);
        sceGsExecLoadImage(&gs_load_image_packets[0], data);
    }
    if ((u32)(psm - 19) < 2) {
        s32 cw, ch;
        switch ((u8)(h->clutFmt & 0x1f)) {
case 0: return 0;
case 1: break;
case 0x20: break;
        }
        if (psm == 20) { cw = 8; ch = 2; } else { cw = 16; ch = 16; }
        sceGsSetDefLoadImage(&gs_load_image_packets[1], cbp, 0, 0, 0, 0, cw, ch);
        func_003058a0(0);
        sceGsExecLoadImage(&gs_load_image_packets[1], pix);
    }
    return (u64)tbp | ((u64)tbw << 14) | ((u64)psm << 20) | ((u64)tw << 26) | ((u64)th << 30) |
           ((u64)tcc << 34) | ((u64)0 << 35) | ((u64)cbp << 37) | ((u64)cpsm << 51) | ((u64)0 << 55) | ((u64)0 << 56) | ((u64)1 << 61);
}
}
