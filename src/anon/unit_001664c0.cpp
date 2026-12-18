// Unit 0x1664c0-0x1672c8: texture/display helpers and the screen fade (screen_fade_state), up to this file's
// _GLOBAL__D_ stub. 0x166148 before it is whole asm (batch_w3933.s); 0x165f70 is unit_00165f70.cpp.
// 0x1672c8 after the D stub is the first function of the next (pad/IOP) file.
#include "../common/types.h"
#include "../tozawa/menu_sound.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../kn/fvector.hpp"
#include "tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../tozawa/cmenu_top.hpp"
#include "unit_0010f338_structs.hpp"
#include "unit_001664c0_structs.hpp"

// ---- 001664c0 from src/anon/batch_w98.cpp
namespace n001664c0 {
extern u8 D_004f41d0[] asm("D_004f41d0");
void dk__Tim2__loadImage(u8*, s32, s32) asm("dk__Tim2__loadImage");
void sceGsSetDefStoreImage(void*, s32, s16, s32, s32, s32, s16, s16) asm("sceGsSetDefStoreImage");
void FlushCache(s32) asm("FlushCache");
void sceGsSyncPath(s32, s32) asm("sceGsSyncPath");
void sceGsExecStoreImage(void*, u8*) asm("sceGsExecStoreImage");
// Loads a TIM2 image into GS memory and reads it back (store image) into main memory.
void tim2_load_and_store_back(u8* p) asm("tim2_load_and_store_back");
void tim2_load_and_store_back(u8* p) {
    ImgHdr166* h = &((ImgFile166*)p)->hdr;
    u8* data = (u8*)h + h->dataOff;
    if ((u8)(h->kind - 6) < 2) return;
    dk__Tim2__loadImage(p, 10240, 13568);
    s32 x = 0, y = 0, z = 0;
    switch (h->kind) {
    case 4:
        x = h->w >> 7;
        y = h->w >> 1;
        z = h->h >> 2;
        h->kind = 6;
        break;
    case 5:
        x = h->w >> 7;
        y = h->w >> 1;
        z = h->h >> 1;
        h->kind = 7;
        break;
    }
    sceGsSetDefStoreImage(D_004f41d0, 10240, x, 0, 0, 0, y, z);
    FlushCache(0);
    sceGsSyncPath(0, 0);
    sceGsExecStoreImage(D_004f41d0, data);
}
}  // namespace n001664c0

// ---- 001665d8 from src/anon/auto200_999.cpp
namespace n001665d8 {
u32 dk__Tim2__getWidthHeight(u32 a0, u32 *a1, u32 *a2, u32 *a3, u32 *a4, u32 *a5,
                  u32 *a6) asm("_Z24dk__Tim2__getWidthHeightjPjS_S_S_S_S_");
// Reads the size and header fields of a TIM2 image.
u32 dk__Tim2__getWidthHeight(u32 a0, u32 *a1, u32 *a2, u32 *a3, u32 *a4, u32 *a5,
                  u32 *a6) {
    ImgHdr166* p = &((ImgFile166*)a0)->hdr;
    *a1 = p->w;
    *a2 = p->h;
    *a3 = p->field_18;
    *a4 = p->field_20;
    *a5 = ((ImgFile166*)a0)->hdr.field_0;
    *a6 = p->field_4;
    return p->field_28;
}
}  // namespace n001665d8

// ---- 00166618 from src/anon/batch_w65.cpp
namespace n00166618 {
extern u8 gs_load_image_packets[] asm("gs_load_image_packets");
void sceGsSetDefLoadImage(void*, s32, s32, s32, s32, s32, s32, s32) asm("sceGsSetDefLoadImage");
void FlushCache(s32) asm("FlushCache");
void sceGsExecLoadImage(void*, u32) asm("sceGsExecLoadImage");
// Uploads an image to GS video memory.
void gs_load_image(u32 a, s16 b, s16 c, s16 d, s16 e, s16 f, s32 i) asm("gs_load_image");
void gs_load_image(u32 a, s16 b, s16 c, s16 d, s16 e, s16 f, s32 i) {
    u8* s = gs_load_image_packets + i * 96;
    sceGsSetDefLoadImage(s, c, d >> 6, b, 0, f, d, e);
    FlushCache(0);
    sceGsExecLoadImage(s, a);
}
}  // namespace n00166618

// ---- 001666a0 from src/anon/tiny_auto80.cpp
namespace n001666a0 {
void zero_fields_0_4_6_8(u32, u32, u32, u32) asm("_Z19zero_fields_0_4_6_8jjjj");
// Clears a GS frame rectangle record (frame base, width, height, pixel format).
void zero_fields_0_4_6_8(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z19zero_fields_0_4_6_8jjjj");
void zero_fields_0_4_6_8(u32 a0, u32 a1, u32 a2, u32 a3) {
    GsRect166* p = (GsRect166*)a0;
    p->fbp = 0;
    p->w = 0;
    p->h = 0;
    p->psm = 0;
}
}  // namespace n001666a0

// ---- 001666b8 gap: second copy of 0x1666a0 (clear the rect)
namespace n001666b8 {
// Clears a GS frame rectangle record (pixel format, frame base, width, height).
void func_001666b8(GsRect166* a0, u32 a1, u32 a2, u32 a3) asm("func_001666b8");
void func_001666b8(GsRect166* a0, u32 a1, u32 a2, u32 a3) {
    GsRect166* r = a0;
    *(volatile u16*)&r->psm = 0;
    r->fbp = 0;
    *(volatile u16*)&r->w = 0;
    *(volatile u16*)&r->h = 0;
}
}  // namespace n001666b8

// ---- 001666d0 from src/anon/tiny_auto80_solver.cpp
namespace n001666d0 {
void vec3_set_shorts(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z15vec3_set_shortsjjjjjjjj");
void vec3_set_shorts(u32 a0, u32 psm, u32 fbp, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z15vec3_set_shortsjjjjjjjj");
void vec3_set_shorts(u32 a0, u32 psm, u32 fbp, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    psm &= 0xffff;
    ((GsRect166*)a0)->fbp = fbp;
    a3 &= 0xffff;
    ((GsRect166*)a0)->psm = psm;
    a4 &= 0xffff;
    ((GsRect166*)a0)->w = a3;
    ((GsRect166*)a0)->h = a4;
}
}  // namespace n001666d0

// ---- 001666f0 from src/anon/tiny_auto80_solver.cpp
namespace n001666f0 {
void obj_store_masked(u32 a0, u32 psm, u32 fbp, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z16obj_store_maskedjjjjjjjj");
void obj_store_masked(u32 a0, u32 psm, u32 fbp, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    psm &= 0xffff;
    ((GsRect166*)a0)->fbp = fbp;
    a3 &= 0xffff;
    ((GsRect166*)a0)->psm = psm;
    a4 &= 0xffff;
    ((GsRect166*)a0)->w = a3;
    ((GsRect166*)a0)->h = a4;
}
}  // namespace n001666f0

// ---- 00166710 gap: third copy of the rect setter 0x1666d0
namespace n00166710 {
void func_00166710(GsRect166* a0, u32 psm, u32 fbp, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("func_00166710");
void func_00166710(GsRect166* a0, u32 psm, u32 fbp, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    psm &= 0xffff;
    a0->fbp = fbp;
    a3 &= 0xffff;
    a0->psm = psm;
    a4 &= 0xffff;
    a0->w = a3;
    a0->h = a4;
}
}  // namespace n00166710

// ---- 00166730 from src/anon/batch_w51.cpp
namespace n00166730 {
u32 ceil_log2(u16) asm("ceil_log2");
// Builds the GS TEX0 register for a texture.
u64 gs_make_tex0(GsRect166* t) asm("gs_make_tex0");
u64 gs_make_tex0(GsRect166* t) {
    u32 lg = ceil_log2(t->w);
    return (u64)(u32)(t->fbp << 5) | ((u64)(u16)(t->w >> 6) << 14) | ((u64)t->psm << 20) |
           ((u64)lg << 26) | ((u64)9 << 30) | ((u64)1 << 34) | ((u64)1 << 51) | ((u64)1 << 61);
}
}  // namespace n00166730

// ---- 001667d0 from src/anon/tiny_auto80_queue.cpp
namespace n001667d0 {
// Returns the smallest n such that 2^n is at least `a0`.
u32 ceil_log2(u32 a0) asm("_Z9ceil_log2j");
u32 ceil_log2(u32 a0) {
    u32 t6 = 1u;
    u32 result = 0u;
    if (t6 < a0) {
        do {
            t6 = (u32)(t6 << 1);
            result = (u32)((s32)result + (1));
        } while (t6 < a0);
    }
    return result;
}
}  // namespace n001667d0

// ---- 00166808 from src/anon/batch_w38.cpp
namespace n00166808 {
void obj_store_masked(u8*, u16, u32, u16, u16) asm("obj_store_masked");
// Sets up a draw frame with a position offset and a mode byte.
void frame_set_with_offset(u8* p, u8 k, u16 a, u32 b, u16 c, u16 d, s16 x, s16 y) asm("frame_set_with_offset");
void frame_set_with_offset(u8* p, u8 k, u16 a, u32 b, u16 c, u16 d, s16 x, s16 y) {
    obj_store_masked(p, a, b, c, d);
    ((GsRect166*)p)->x = x;
    ((GsRect166*)p)->y = y;
    ((GsRect166*)p)->direct = k;
}
}  // namespace n00166808

// ---- 00166880 from src/anon/batch_w39.cpp
namespace n00166880 {
void obj_store_masked(u8*, u16, u32, u16, u16) asm("obj_store_masked");
// Sets up a draw frame with a position offset and a mode byte.
void frame_set_with_offset_2(u8* p, u8 c, u16 a, u32 b, u16 d, u16 e, s16 x, s16 y) asm("frame_set_with_offset_2");
void frame_set_with_offset_2(u8* p, u8 c, u16 a, u32 b, u16 d, u16 e, s16 x, s16 y) {
    obj_store_masked(p, a, b, d, e);
    ((GsRect166*)p)->x = x;
    ((GsRect166*)p)->y = y;
    ((GsRect166*)p)->direct = c;
}
}  // namespace n00166880

// ---- 001668f8 from src/anon/batch_w14.cpp
namespace n001668f8 {
void zero_fields_0_4_6_8(void*) asm("zero_fields_0_4_6_8");
// Sets up a draw frame with zero position and direct mode on.
void gsrect_init_direct(u8* p) asm("gsrect_init_direct");
void gsrect_init_direct(u8* p) {
    zero_fields_0_4_6_8(p);
    ((GsRect166*)p)->y = 0;
    ((GsRect166*)p)->direct = 1;
    ((GsRect166*)p)->x = 0;
}
}  // namespace n001668f8

// ---- 00166930 from src/anon/batch_w15.cpp
namespace n00166930 {
void zero_fields_0_4_6_8(void*) asm("zero_fields_0_4_6_8");
// Clears a GS rectangle record and marks it as direct.
void gsrect_init_direct_u16(u8* p) asm("gsrect_init_direct_u16");
void gsrect_init_direct_u16(u8* p) {
    zero_fields_0_4_6_8(p);
    *(u16*)&((GsRect166*)p)->y = 0;
    ((GsRect166*)p)->direct = 1;
    *(u16*)&((GsRect166*)p)->x = 0;
}
}  // namespace n00166930

// ---- 00166968 from src/anon/batch_w40.cpp
namespace n00166968 {
void vec3_set_shorts(u8*, u16, u32, u16, u16) asm("vec3_set_shorts");
// Sets up a GS frame rectangle with an offset.
void frame_set_with_offset_3(u8* p, u8 b, u16 c, u32 d, u16 e, u16 g, s16 h, s16 i) asm("frame_set_with_offset_3");
void frame_set_with_offset_3(u8* p, u8 b, u16 c, u32 d, u16 e, u16 g, s16 h, s16 i) {
    vec3_set_shorts(p, c, d, e, g);
    ((GsRect166*)p)->direct = b;
    ((GsRect166*)p)->x = h;
    ((GsRect166*)p)->y = i;
}
}  // namespace n00166968

// ---- 001669e0 from src/anon/batch_w2406_nsa.c
namespace n001669e0 {
typedef unsigned long u_long;
typedef struct { u_long EN1:1; u_long EN2:1; u_long CRTMD:3; u_long MMOD:1; u_long AMOD:1; u_long SLBG:1; u_long ALP:8; u_long p0:48; } sceGsPmode;
typedef struct { u_long INT:1; u_long FFMD:1; u_long DPMS:2; u_long p0:60; } sceGsSmode2;
typedef struct { u_long FBP:9; u_long FBW:6; u_long PSM:5; u_long p0:12; u_long DBX:11; u_long DBY:11; u_long p1:10; } sceGsDispfb;
typedef struct { u32 DX:12; u32 DY:11; u32 MAGH:4; u32 MAGV:2; u32 p0:3; u32 DW:12; u32 DH:11; u32 p1:9; } __attribute__((aligned(8))) sceGsDisplay;
typedef struct { u_long R:8; u_long G:8; u_long B:8; u_long p0:40; } sceGsBgcolor;
typedef struct { sceGsPmode pmode; sceGsSmode2 smode2; sceGsDispfb dispfb; sceGsDisplay display; sceGsBgcolor bgcolor; } sceGsDispEnv;
#define SCE_GS_SET_DISPFB(fbp, fbw, psm, dbx, dby) \
    ((u_long)(fbp) | ((u_long)(fbw) << 9) | ((u_long)(psm) << 15) | ((u_long)(dbx) << 32) | ((u_long)(dby) << 43))
#define SCE_GS_SET_DISPLAY(dx, dy, magh, magv, dw, dh) \
    ((u_long)(dx) | ((u_long)(dy) << 12) | ((u_long)(magh) << 23) | ((u_long)(magv) << 27) | ((u_long)(dw) << 32) | ((u_long)(dh) << 44))
typedef struct { u32 fbp; s16 w, h, psm, x, y; u8 direct; } Screen1669e0;
extern u16 screen_display_offset_x asm("screen_display_offset_x");
extern u16 screen_display_offset_y asm("screen_display_offset_y");
extern u16 disp_offset_x asm("disp_offset_x");
extern u16 disp_offset_y asm("disp_offset_y");
void config_get_screen_offset(s32*, s32*) asm("config_get_screen_offset");
void sceGsSetDefDispEnv(sceGsDispEnv*, s16, s16, s16, s16, s16) asm("sceGsSetDefDispEnv");
void sceGsPutDispEnv(sceGsDispEnv*) asm("sceGsPutDispEnv");
// Sets the TV display settings for screen `s`: applies the configured screen offset,
// sets up the display environment and, when `direct` is set, writes the GS display
// registers directly.
void screen_set_display_env(Screen1669e0* s) asm("screen_set_display_env");
void screen_set_display_env(Screen1669e0* s)
{
    sceGsDispEnv env;
    s32 ox = 0, oy = 0;
    u16 dx, dy;
    config_get_screen_offset(&ox, &oy);
    dx = ox; dy = oy;
    screen_display_offset_x = dx;
    screen_display_offset_y = dy;
    *(u64*)0x120000d0 = 0;
    sceGsSetDefDispEnv(&env, s->psm, s->w, s->h, disp_offset_x + (s->x + dx), disp_offset_y + (s->y + dy));
    env.dispfb.FBP = s->fbp;
    sceGsPutDispEnv(&env);
    if (s->direct) {
        *(u64*)0x12000000 = 0x7f23;
        *(u64*)0x12000070 = SCE_GS_SET_DISPFB(s->fbp, (u16)s->w >> 6, (u16)s->psm, 0, 0);
        *(u64*)0x12000090 = SCE_GS_SET_DISPFB(s->fbp, (u16)s->w >> 6, (u16)s->psm, 0, 0);
        *(u64*)0x12000080 = SCE_GS_SET_DISPLAY(env.display.DX, env.display.DY, env.display.MAGH, env.display.MAGV, env.display.DW, env.display.DH);
        *(u64*)0x120000a0 = SCE_GS_SET_DISPLAY(env.display.DX, env.display.DY - 1U, env.display.MAGH, env.display.MAGV, env.display.DW, env.display.DH);
    }
}
}  // namespace n001669e0

// ---- 00166c58 gap: byte setter at +14
namespace n00166c58 {
void func_00166c58(GsRect166* p, u8 v) asm("func_00166c58");
void func_00166c58(GsRect166* p, u8 v) {
    p->direct = v;
}
}  // namespace n00166c58

// ---- 00166c68 gap: clear the display offset
namespace n00166c68 {
extern s16 disp_offset_x asm("disp_offset_x");
extern s16 disp_offset_y asm("disp_offset_y");
void func_00166c68() asm("func_00166c68");
void func_00166c68() {
    disp_offset_x = 0;
    disp_offset_y = 0;
}
}  // namespace n00166c68

// ---- 00166c80 from src/anon/batch_w3.cpp
namespace n00166c80 {
extern s16 disp_offset_x asm("disp_offset_x");
extern s16 disp_offset_y asm("disp_offset_y");
void disp_set_offset(s16 a, s16 b) asm("disp_set_offset");
void disp_set_offset(s16 a, s16 b) {
    disp_offset_x = a;
    disp_offset_y = b;
}
}  // namespace n00166c80

// ---- 00166ca8 gap: read the display offset
namespace n00166ca8 {
extern u16 disp_offset_x asm("disp_offset_x");
extern u16 disp_offset_y asm("disp_offset_y");
void func_00166ca8(u16* x, u16* y) asm("func_00166ca8");
void func_00166ca8(u16* x, u16* y) {
    *x = disp_offset_x;
    *y = disp_offset_y;
}
}  // namespace n00166ca8

// ---- 00166cc8 from src/anon/tiny_auto80_solver.cpp
namespace n00166cc8 {
u32 count_div4_compare(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z18count_div4_comparejjjjjjjj");
// Returns the count check result for the ally's stat sheet, or 0 for no ally.
u32 func_00166cc8(u32 frObj) asm("_Z13func_00166cc8j");
u32 func_00166cc8(u32 frObj) {
    u32 v = 0;
    if (frObj != 0) {
        v = ((u32(*)(u32))count_div4_compare)((u32)((FrObj*)frObj)->sheet);
    }
    return v;
}
}  // namespace n00166cc8

// ---- 00166cf0 from src/anon/tiny_auto80_fptr4.cpp
namespace n00166cf0 {
// Gauge status: returns 1 if the object exists and its dead flag is set.
u32 dk__GAUGE_STATUS__isDead(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z24dk__GAUGE_STATUS__isDeadjjjj");
u32 dk__GAUGE_STATUS__isDead(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r2 = 0u;
    if (r4 != 0u) {
        r15 = ((FrObj*)r4)->flags_7f8;
        r15 = (u32)(r15 & 0x0004u);
        r2 = ((u32)0u < (u32)r15);
    }
    return r2;
}
}  // namespace n00166cf0

// ---- 00166d10 from src/anon/tiny_auto80_queue.cpp
namespace n00166d10 {
u32 int_div_float(...) asm("_Z13int_div_floatii");
f32 int_div_float(s32 a0, s32 a1) asm("_Z13int_div_floatii");
f32 int_div_float(s32 a0, s32 a1) {
    return (f32)a0 / (f32)a1;
}
}  // namespace n00166d10

// ---- 00166d38 from src/anon/tiny_auto80_queue.cpp
namespace n00166d38 {
f32 int_div_float(s32, s32) asm("_Z13int_div_floatii");
// Gauge: returns current HP divided by max HP, or 0 with no object.
f32 dk__GAUGE_STATUS__getHpRate(u32 frObj) asm("_Z27dk__GAUGE_STATUS__getHpRatej");
f32 dk__GAUGE_STATUS__getHpRate(u32 frObj) {
    if (frObj == 0u) {
        return 0.0f;
    }
    YsSheet* sheet = ((FrObj*)frObj)->sheet;
    u32 y = sheet->max_hp;
    u32 x = sheet->hp;
    return int_div_float(x, y);
}
}  // namespace n00166d38

// ---- 00166d70 from src/anon/tiny_auto80_queue.cpp
namespace n00166d70 {
f32 int_div_float(s32, s32) asm("_Z13int_div_floatii");
// Gauge: returns current MP divided by max MP, or 0 with no object.
f32 dk__GAUGE_STATUS__getMpRate(u32 frObj) asm("_Z27dk__GAUGE_STATUS__getMpRatej");
f32 dk__GAUGE_STATUS__getMpRate(u32 frObj) {
    if (frObj == 0u) {
        return 0.0f;
    }
    YsSheet* sheet = ((FrObj*)frObj)->sheet;
    u32 y = sheet->max_mp;
    u32 x = sheet->mp;
    return int_div_float(x, y);
}
}  // namespace n00166d70

// ---- 00166da8 from src/anon/batch_w3940_nsa.cpp
namespace n00166da8 {
struct Src166da8 { u8 on; u8 mode; u8 pad[2]; s32 z; };
extern u64 D_0034c990[] asm("D_0034c990");
extern u64 D_0034caf0[] asm("D_0034caf0");
extern u8 D_0034cce0[] asm("D_0034cce0");
extern u8 D_0034d150[] asm("D_0034d150");
extern u8 D_0034d180[] asm("D_0034d180");
void gif_dma_send_sync(void*) asm("gif_dma_send_sync");
// Draws a full-screen effect quad (fade or flash) by GIF packet, with the
// colour and depth from `p`; `mode` picks the blend.
void screen_effect_draw(Src166da8* p) asm("screen_effect_draw");
void screen_effect_draw(Src166da8* p)
{
    if (!p->on) return;
    if (!p->mode) {
        D_0034c990[4] = ((u64)p->z << 32) | 0x73007000;
        D_0034c990[5] = ((u64)p->z << 32) | 0x8d009000;
        D_0034caf0[3] = 0x180808080ULL;
        D_0034caf0[5] = ((u64)p->z << 32) | 0x72e06fe0;
        D_0034caf0[7] = ((u64)p->z << 32) | 0x8ce08fe0;
        D_0034caf0[9] = 0x140808080ULL;
        D_0034caf0[11] = ((u64)p->z << 32) | 0x72c06fc0;
        D_0034caf0[13] = ((u64)p->z << 32) | 0x8cc08fc0;
        D_0034caf0[15] = 0x140808080ULL;
        D_0034caf0[17] = ((u64)p->z << 32) | 0x73007000;
        D_0034caf0[19] = ((u64)p->z << 32) | 0x8d009000;
        D_0034caf0[21] = 0x140808080ULL;
        D_0034caf0[23] = ((u64)p->z << 32) | 0x73006fc0;
        D_0034caf0[25] = ((u64)p->z << 32) | 0x8d008fc0;
        D_0034caf0[27] = 0x140808080ULL;
        D_0034caf0[29] = ((u64)p->z << 32) | 0x72c07000;
        D_0034caf0[31] = ((u64)p->z << 32) | 0x8cc09000;
        D_0034caf0[33] = 0x120808080ULL;
        D_0034caf0[35] = ((u64)p->z << 32) | 0x72c06fe0;
        D_0034caf0[37] = ((u64)p->z << 32) | 0x8cc08fe0;
        D_0034caf0[39] = 0x120808080ULL;
        D_0034caf0[41] = ((u64)p->z << 32) | 0x72e06fc0;
        D_0034caf0[43] = ((u64)p->z << 32) | 0x8ce08fc0;
        D_0034caf0[45] = 0x120808080ULL;
        D_0034caf0[47] = ((u64)p->z << 32) | 0x73006fe0;
        D_0034caf0[49] = ((u64)p->z << 32) | 0x8d008fe0;
        D_0034caf0[51] = 0x120808080ULL;
        D_0034caf0[53] = ((u64)p->z << 32) | 0x72e07000;
        D_0034caf0[55] = ((u64)p->z << 32) | 0x8ce09000;
        gif_dma_send_sync(D_0034cce0);
    } else {
        D_0034caf0[3] = 0x120808080ULL;
        D_0034caf0[5] = ((u64)p->z << 32) | 0x72d06fe0;
        D_0034caf0[7] = ((u64)p->z << 32) | 0x8cd08fe0;
        D_0034caf0[9] = 0x120808080ULL;
        D_0034caf0[11] = ((u64)p->z << 32) | 0x72e06fd0;
        D_0034caf0[13] = ((u64)p->z << 32) | 0x8ce08fd0;
        D_0034caf0[15] = 0x120808080ULL;
        D_0034caf0[17] = ((u64)p->z << 32) | 0x72f06fe0;
        D_0034caf0[19] = ((u64)p->z << 32) | 0x8cf08fe0;
        D_0034caf0[21] = 0x120808080ULL;
        D_0034caf0[23] = ((u64)p->z << 32) | 0x72e06ff0;
        D_0034caf0[25] = ((u64)p->z << 32) | 0x8ce08ff0;
        D_0034caf0[27] = 0x180808080ULL;
        D_0034caf0[29] = 0x3a9872e06fe0ULL;
        D_0034caf0[31] = 0x3a988ce08fe0ULL;
        D_0034caf0[33] = 0x140808080ULL;
        D_0034caf0[35] = 0x3a9872c06fe0ULL;
        D_0034caf0[37] = 0x3a988cc08fe0ULL;
        D_0034caf0[39] = 0x140808080ULL;
        D_0034caf0[41] = 0x3a9872e06fc0ULL;
        D_0034caf0[43] = 0x3a988ce08fc0ULL;
        D_0034caf0[45] = 0x140808080ULL;
        D_0034caf0[47] = 0x3a9873006fe0ULL;
        D_0034caf0[49] = 0x3a988d008fe0ULL;
        D_0034caf0[51] = 0x140808080ULL;
        D_0034caf0[53] = 0x3a9872e07000ULL;
        D_0034caf0[55] = 0x3a988ce09000ULL;
        gif_dma_send_sync(D_0034d150);
    }
    gif_dma_send_sync(D_0034d180);
}
}  // namespace n00166da8

// ---- 001671e8 from src/anon/batch_w6.cpp
namespace n001671e8 {
extern Fade4240 screen_fade_state asm("screen_fade_state");
// Starts a screen fade with its time (at least 15000) and flag.
void screen_effect_start(s32 t, u8 b) asm("screen_effect_start");
void screen_effect_start(s32 t, u8 b) {
    if (t < 15000) t = 15000;
    screen_fade_state.time = t;
    screen_fade_state.flag = 1;
    screen_fade_state.b = b;
}
}  // namespace n001671e8

// ---- 00167218 from src/anon/tiny.cpp
namespace n00167218 {
void screen_effect_stop(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z18screen_effect_stopjjjj");
extern Fade4240 screen_fade_state asm("screen_fade_state");
void screen_effect_stop(u32 a0, u32 a1, u32 a2, u32 a3) {
    screen_fade_state.flag = 0;
}
}  // namespace n00167218

// ---- 00167228 from src/anon/tiny_auto80_queue.cpp
namespace n00167228 {
u32 screen_effect_draw(...) asm("screen_effect_draw");
u32 screen_effect_stop(...) asm("screen_effect_stop");
extern u8 screen_fade_state asm("screen_fade_state");
// Screen effect task: stops the screen effect on the first call, then draws the screen fade state
// on every call.
u32 screen_effect_task(u32 a0) asm("_Z18screen_effect_taskj");
u32 screen_effect_task(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)((Once167228*)r4)->field_4;
    r16 = r4;
    if (r15 == 0u) {
        r2 = ((u32(*)(u32))screen_effect_stop)(r4);
        r15 = (u32)((s32)0u + (1));
        ((Once167228*)r16)->field_4 = (u8)r15;
    }
    return ((u32(*)(u32))screen_effect_draw)((u32)&screen_fade_state);
}
}  // namespace n00167228

// ---- 00167268 from src/anon/batch_w1667.cpp
namespace n00167268 {
extern Fade4240 screen_fade_state asm("screen_fade_state");
void unit_001664c0__static_init_and_destroy(u32 a, u32 b, u32 c, u32 d) asm("_Z38unit_001664c0__static_init_and_destroyjjjj");
void unit_001664c0__static_init_and_destroy(u32 a, u32 b, u32 c, u32 d) {
    if (b == 0xffff && a == 1) screen_fade_state.flag = 0;
}
}  // namespace n00167268

// ---- 00167288 from src/anon/tiny_wrappers_more.cpp
namespace n00167288 {
u32 unit_001664c0__static_init_and_destroy(u32, u32, u32, u32) asm("_Z38unit_001664c0__static_init_and_destroyjjjj");
u32 unit_001664c0__static_init(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z26unit_001664c0__static_initjjjj");
u32 unit_001664c0__static_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    return unit_001664c0__static_init_and_destroy(0x00000001u, 0x0000ffffu, a2, a3);
}
}  // namespace n00167288

// ---- 001672a8 gap: _GLOBAL__D_ stub of the 0x167268 static init
namespace n001672a8 {
u32 unit_001664c0__static_init_and_destroy(u32, u32, u32, u32) asm("_Z38unit_001664c0__static_init_and_destroyjjjj");
u32 func_001672a8(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_001672a8");
u32 func_001672a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    return unit_001664c0__static_init_and_destroy(0x00000000u, 0x0000ffffu, a2, a3);
}
}  // namespace n001672a8

