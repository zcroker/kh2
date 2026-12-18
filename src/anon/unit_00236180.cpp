/*
 * System overview: 2D images and frozen image sets for menus (YI::IMAGE, YI::IMAGE_FREEZE).
 * What it does in the game: an image is a texture with its size and format; it is uploaded to video
 *   memory through fixed GIF/VIF packets, or from a 64-slot image cache. Frozen image sets hold the
 *   images of a menu's graphics resource and can be turned gray all at once.
 * Main functions: the YI::IMAGE constructors and destructors, YI__IMAGE__Init, the upload
 *   (func_00236830), W1886_SetGraRes, yi_image_freeze_clut_gray_all, YI__IMAGE_FREEZE__free_images,
 *   init_00236d10 (image cache VRAM slots).
 * Globals: yi_image_vtable, yi_image_upload_header0/1, the IMAGE_FREEZE vtable.
 * Connections: the menu sprite and layout classes that draw these images.
 */
// Linked unit 0x00236180-0x00236d98: YI::IMAGE and texture upload helpers (gap functions written here).
#include "../common/types.h"
#include "tiny_auto80_solver_structs.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "unit_00236180_image.hpp"

// 00236180 (was gap)
namespace n00236180 {
extern u8 yi_image_vtable asm("yi_image_vtable");
// YI::IMAGE::IMAGE (C2 copy)
void func_00236180(u32 a0) asm("func_00236180");
void func_00236180(u32 a0) {
    u32 r4 = a0, r15;
    r15 = (u32)&yi_image_vtable;
    ((YiImageRaw*)r4)->gray_done = 0;
    ((YiImageRaw*)r4)->tex_data = 0u;
    ((volatile YiImageRaw*)r4)->vtbl = r15;
    ((YiImageRaw*)r4)->clut_data = 0u;
    ((volatile YiImageRaw*)r4)->field_194 = 0u;
}
}  // namespace n00236180

// 002361a0 (was src/anon/tiny_auto80_solver.cpp)
namespace n002361a0 {
extern u8 yi_image_vtable asm("yi_image_vtable");
// Image constructor: sets the vtable and clears the texture fields.
/*TARGET 002361a0*/
void func_002361a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_002361a0jjjjjjjj");
void func_002361a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r15;
    r15 = (u32)&yi_image_vtable;
    ((YiImageRaw*)r4)->gray_done = 0;
    ((YiImageRaw*)r4)->tex_data = 0u;
    ((YiImageRaw*)r4)->clut_data = 0u;
    ((YiImageRaw*)r4)->field_194 = 0u;
    ((YiImageRaw*)r4)->vtbl = r15;
}
}  // namespace n002361a0

// 002361c0 (was gap)
namespace n002361c0 {
extern u32 yi_image_vtable asm("yi_image_vtable");
// YI::IMAGE::~IMAGE (D2 copy)
void func_002361c0(YiImageRaw* imageRaw) asm("func_002361c0");
void func_002361c0(YiImageRaw* imageRaw) {
    imageRaw->vtbl = (u32)&yi_image_vtable;
}
}  // namespace n002361c0

// 002361d0 (was src/anon/tiny.cpp)
namespace n002361d0 {
extern u32 yi_image_vtable asm("yi_image_vtable");
// 0022ab80: moved to src/sasa/musical_input.cpp (linked unit)

void func_002361d0(u32 a0, u32 a1, u32 a2, u32 a3) asm("_ZN2YI5IMAGED1Ev");
/*TARGET 002361d0*/
// YI::IMAGE::~IMAGE
void func_002361d0(u32 a0, u32 a1, u32 a2, u32 a3) asm("_ZN2YI5IMAGED1Ev");
// YI::IMAGE::~IMAGE
void func_002361d0(u32 imageRaw, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    ((YiImageRaw*)imageRaw)->vtbl = (u32)&yi_image_vtable;
}
}  // namespace n002361d0

// 002361e0 (was src/anon/tiny_auto80_harvest8_force0.cpp)
namespace n002361e0 {
u32 func_00106420(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_00106420jjjjjjjj");
extern u8 yi_image_vtable asm("yi_image_vtable");
/*TARGET 002361e0*/
u32 YI__IMAGE__dtor_delete(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z22YI__IMAGE__dtor_deletejjjjjjjj");
u32 YI__IMAGE__dtor_delete(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)&yi_image_vtable;
    ((YiImageRaw*)r4)->vtbl = r15;
    return ((u32(*)())func_00106420)();
}
}  // namespace n002361e0

// 00236200 (was src/anon/batch_w1787_nsa.cpp)
namespace n00236200 {
// 0x0013eeb8: definition moved into src/anon/unit_0013dfb8.cpp

/* 00236200 */
extern u64 yi_image_upload_header0[6] asm("yi_image_upload_header0");
extern u64 yi_image_upload_header1[10] asm("yi_image_upload_header1");
void func_003058a0(s32) asm("func_003058a0");
void yi_image_upload_headers_init() asm("_Z28yi_image_upload_headers_initv");
// Fills in the two fixed GIF/VIF packet headers used for texture uploads (yi_image_upload_header0 and
// yi_image_upload_header1), then calls func_003058a0(0).
/*TARGET 00236200*/
void yi_image_upload_headers_init() asm("_Z28yi_image_upload_headers_initv");
void yi_image_upload_headers_init() {
    yi_image_upload_header0[0] = 0x70000002;
    yi_image_upload_header0[2] = (1ULL << 60) | 0x8001;
    yi_image_upload_header0[3] = 0xe;
    yi_image_upload_header0[4] = 0x30000;
    yi_image_upload_header0[5] = 0x47;
    yi_image_upload_header1[0] = 0x70000004;
    yi_image_upload_header1[2] = (3ULL << 60) | 0x8001;
    yi_image_upload_header1[3] = 0xeee;
    yi_image_upload_header1[4] = 5;
    yi_image_upload_header1[5] = 8;
    yi_image_upload_header1[6] = 0x60;
    yi_image_upload_header1[7] = 0x14;
    yi_image_upload_header1[8] = 0x44;
    yi_image_upload_header1[9] = 0x42;
    func_003058a0(0);
}
}  // namespace n00236200

// 002362b0 (was src/anon/batch_w1886_nsa.cpp)
// shared by the functions below (was copied into each namespace)
struct W1886GSrc;
struct W1886GDst;
struct W1886GSrc {
    u8 pad[8]; s32 o8; u8 pad1[4]; s32 o16; u8 pad2[4];
    s32 v24; u16 h28, h30, h32, h34, h36, h38; s32 v40; u16 h44, h46, h48, h50;
    u8 pad3[8]; u32 f0:1; u32 f1:1; u32 f2:1;
};
struct W1886GDst {
    u8 pad[4]; s32 v4; u32 h8, h12, h16, h20, h24, h28; s32 v32; u32 h36, h40, h44;
    u64 h48:32; u64 b0:1; u64 b1:1; u64 b2:1;
    u8* p56; u8* p60; u8 pad4[400 - 64]; u8 neg2; u8 pad5[3]; s32 z404; u8* p408;
};

namespace n002362b0 {
/* 002362b0 */
// 0x00112ab8: definition moved into src/anon/unit_001117d8.cpp

void tex_upload_build_packet(W1886GDst*) asm("tex_upload_build_packet");
// Initialises an image from source data `s`: sets its texture size and format fields and
// builds its upload packet.
/*TARGET 002362b0*/
void YI__IMAGE__Init(W1886GDst* d, W1886GSrc* s) asm("YI__IMAGE__Init");
void YI__IMAGE__Init(W1886GDst* d, W1886GSrc* s)
{
    d->v4 = s->v24 < 0 ? 0x3600 : s->v24 >> 8;
    d->h8 = s->h28;
    d->h12 = s->h30;
    d->h16 = s->h32;
    d->h20 = s->h34;
    d->h24 = s->h36;
    d->h28 = s->h38;
    d->v32 = s->v40 < 0 ? 0x3500 : s->v40 >> 8;
    d->h36 = s->h44;
    d->h40 = s->h46;
    d->h44 = s->h48;
    d->h48 = s->h50;
    d->b0 = s->f0;
    d->b1 = s->f1;
    d->b2 = s->f2;
    d->p56 = (u8*)s + s->o8;
    d->p60 = (u8*)s + s->o16;
    d->neg2 = s->v24 == -2;
    d->z404 = 0;
    d->p408 = (u8*)s + 56;
    tex_upload_build_packet(d);
}
}  // namespace n002362b0

// 00236410 (was src/anon/tiny_auto80_fptr0.cpp)
namespace n00236410 {
u32 tex_upload_build_packet() asm("_Z23tex_upload_build_packetv");
/*TARGET 00236410*/
// 0x00233580: definition moved into src/anon/unit_00232f08.cpp

u32 YI__IMAGE__SetTexBP(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z19YI__IMAGE__SetTexBPjjjj");
// 0x00233580: definition moved into src/anon/unit_00232f08.cpp

u32 YI__IMAGE__SetTexBP(u32 a0, u32 a1, u32 a2, u32 a3) {  // obj_set4_then_call
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3;
    ((YiImageRaw*)r4)->tex_bp = r5;
    return tex_upload_build_packet();
}
}  // namespace n00236410

// 00236428 (was src/anon/tiny_auto80_fptr0.cpp)
namespace n00236428 {
u32 tex_upload_build_packet() asm("_Z23tex_upload_build_packetv");
// Sets the image's palette address and rebuilds its upload packet.
/*TARGET 00236428*/
u32 YI__IMAGE__SetClutBP(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z20YI__IMAGE__SetClutBPjjjj");
u32 YI__IMAGE__SetClutBP(u32 a0, u32 a1, u32 a2, u32 a3) {  // obj_set32_then_call
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3;
    ((YiImageRaw*)r4)->clut_bp = r5;
    return tex_upload_build_packet();
}
}  // namespace n00236428

// 00236440 (was src/anon/tiny_auto80_add_force0.cpp)
namespace n00236440 {
u32 tex_upload_build_packet(u32, u32, u32, u32) asm("_Z23tex_upload_build_packetjjjj");
// Sets the VRAM addresses of an image and its colour table, then rebuilds its texture upload
// packet.
/*TARGET 00236440*/
u32 yi_image_set_vram(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z17yi_image_set_vramjjjj");
u32 yi_image_set_vram(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3;
    ((YiImageRaw*)r4)->tex_bp = r5;
    ((YiImageRaw*)r4)->clut_bp = r6;
    return ((u32(*)(u32))tex_upload_build_packet)(r4);
}
}  // namespace n00236440

// 00236460 (was gap)
namespace n00236460 {
void tex_upload_build_packet(u8* p) asm("_Z23tex_upload_build_packetv");
void func_00236460(u8* p, s32 v) asm("func_00236460");
void func_00236460(u8* p, s32 v) {
    ((YiImageRaw*)p)->tex_psm = v;
    tex_upload_build_packet(p);
}
}  // namespace n00236460

// 00236478 (was src/anon/tiny_auto80_fptr0.cpp)
namespace n00236478 {
u32 tex_upload_build_packet() asm("_Z23tex_upload_build_packetv");
// Sets the image's palette format and rebuilds its upload packet.
/*TARGET 00236478*/
u32 yi_image_set_clut_psm(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21yi_image_set_clut_psmjjjj");
u32 yi_image_set_clut_psm(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3;
    ((YiImageRaw*)r4)->u30.w.clut_psm = r5;
    return tex_upload_build_packet();
}
}  // namespace n00236478

// 00236490 (was src/anon/auto80_199_queue.cpp)
namespace n00236490 {
/*TARGET 00236490*/
// 0x00233a18: definition moved into src/anon/unit_002335e8.cpp

u32 YI__IMAGE__GetTexSize(void* a0) asm("_Z21YI__IMAGE__GetTexSizePv");
// 0x00233a18: definition moved into src/anon/unit_002335e8.cpp

u32 YI__IMAGE__GetTexSize(void* imageRaw) {
    s32 key;
    s32 i;
    DivEntry* p;

    key = ((YiImageRaw*)imageRaw)->tex_psm;
    i = 0;
    p = &yi_image_psm_size_table[0];

    while (i < 14) {
        if (p->key == key) {
            s32 tex_h = ((YiImageRaw*)imageRaw)->tex_h;
            s32 tex_w = ((YiImageRaw*)imageRaw)->tex_w;
            s32 d = p->div;
            s32 n = tex_w * tex_h;
            if (n < 0) {
                n += 15;
            }
            n >>= 4;
            return (u32)(n / d);
        }
        i += 1;
        p += 1;
    }

    return 0;
}
}  // namespace n00236490

// 002364f8 (was src/anon/auto80_199_queue.cpp)
namespace n002364f8 {
// Returns the palette (CLUT) size in bytes of an image from its header.
/*TARGET 002364f8*/
u32 YI__IMAGE__GetClutSize(void* imageRaw) asm("_Z22YI__IMAGE__GetClutSizePv");
u32 YI__IMAGE__GetClutSize(void* imageRaw) {
    s32 key;
    s32 i;
    DivEntry* p;

    key = (s32)((YiImageRaw*)imageRaw)->u30.w.clut_psm;
    i = 0;
    p = &yi_image_psm_size_table[0];

    while (i < 14) {
        if (p->key == key) {
            s32 clut_h = ((YiImageRaw*)imageRaw)->clut_h;
            s32 clut_w = ((YiImageRaw*)imageRaw)->clut_w;
            s32 d = p->div;
            s32 n = clut_w * clut_h;
            if (n < 0) {
                n += 15;
            }
            n >>= 4;
            return (u32)(n / d);
        }
        i += 1;
        p += 1;
    }

    return 0;
}
}  // namespace n002364f8

// 00236560 (was src/anon/batch_w2351.cpp)
namespace n00236560 {
#define TEX0_W2351(tbp, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld) \
    ((u64)(tbp) | ((u64)(tbw) << 14) | ((u64)(psm) << 20) | ((u64)(tw) << 26) | \
    ((u64)(th) << 30) | ((u64)(tcc) << 34) | ((u64)(tfx) << 35) | ((u64)(cbp) << 37) | \
    ((u64)(cpsm) << 51) | ((u64)(csm) << 55) | ((u64)(csa) << 56) | ((u64)(cld) << 61))
void sceGsSetDefLoadImage(void*, s16, s16, s16, s16, s16, s16, s16) asm("sceGsSetDefLoadImage");
void func_003058a0(s32) asm("func_003058a0");
// Texture + CLUT upload descriptor followed by a GIF packet that sets TEX0/TEX1/TEX2.
struct TexUpload2351 {
    s32 x0, tbp, w, h, tw, th, tbw, psm, cbp, clutX, clutY, clutW;
    union { struct { s32 cpsm; s32 x34; } s; u64 q; } u;
    u8 pad38[0x40 - 0x38];
    u8 texXfer[0x60];
    u8 clutXfer[0x60];
    u64 g[0x20];
};
void tex_upload_build_packet(TexUpload2351* p) asm("_Z23tex_upload_build_packetv");
// Builds the GS packet that uploads a texture and its CLUT to video memory, from the
// sizes, formats and addresses in `p`.
/*TARGET 00236560*/
void tex_upload_build_packet(TexUpload2351* p) asm("_Z23tex_upload_build_packetv");
void tex_upload_build_packet(TexUpload2351* p) {
    s32 cbp = p->cbp;
    s32 tbp = p->tbp;
    s32 tbw, psm, w, h;
    sceGsSetDefLoadImage(p->clutXfer, cbp, p->clutW, p->u.s.cpsm, 0, 0, p->clutX, p->clutY);
    tbw = p->tbw; psm = p->psm; w = p->w; h = p->h;
    if (p->u.q & (1ULL << 34)) {
        // 8/4-bit textures are uploaded as PSMCT32
        switch (psm) {
        case 19: tbw /= 2; w /= 2; h /= 2; psm = 0; break;
        case 20: tbw /= 2; w /= 2; h /= 4; psm = 0; break;
        }
    }
    sceGsSetDefLoadImage(p->texXfer, tbp, tbw, psm, 0, 0, w, h);
    p->g[0] = 0x70000008;
    p->g[2] = (7ULL << 60) | 0x8001;
    p->g[3] = 0xeeeeeee;
    p->g[4] = 5;
    p->g[5] = 8;
    p->g[6] = 0;
    p->g[7] = 0x3f;
    p->g[8] = TEX0_W2351(tbp, p->tbw, p->psm, p->tw, p->th, 1, 0, cbp, p->u.s.cpsm, 0, 0, 1);
    p->g[9] = 6;
    p->g[10] = 0x60;
    p->g[11] = 0x14;
    {
        u64 lo = (u64)cbp << 37 | 1ULL << 62;
        u64 hi = (u64)p->u.s.cpsm << 51 | 0x1300000;
        p->g[12] = lo | hi;
    }
    p->g[13] = 0x16;
    p->g[14] = (u64)p->psm << 20 | ((u64)p->u.s.cpsm << 51 | (u64)cbp << 37);
    p->g[15] = 0x16;
    p->g[16] = 0x44;
    p->g[17] = 0x42;
    func_003058a0(0);
}
}  // namespace n00236560

// 00236788 (was src/anon/tiny.cpp)
namespace n00236788 {
void func_00236830(void*) asm("_Z13func_00236830Pv");
/*TARGET 00236788*/
// 0x002330b0: definition moved into src/anon/unit_00232f08.cpp
void to_236830(BD_VALUE* bd) asm("_Z9to_236830P8BD_VALUE");
// 0x002330b0: definition moved into src/anon/unit_00232f08.cpp
void to_236830(BD_VALUE* bd) { func_00236830(bd); }
}  // namespace n00236788

// 002367a0 (was src/anon/batch_w7.cpp)
namespace n002367a0 {
u32 sceDmaGetChan(u32) asm("sceDmaGetChan");
void sceDmaSend(u32, void*) asm("sceDmaSend");
extern char yi_image_upload_header1[] asm("yi_image_upload_header1");
/*TARGET 002367a0*/
// 0x00234590: definition moved into src/anon/unit_002335e8.cpp

void YI__IMAGE__ResetGS(void) asm("YI__IMAGE__ResetGS");
// 0x00234590: definition moved into src/anon/unit_002335e8.cpp

void YI__IMAGE__ResetGS(void) {
    sceDmaSend(sceDmaGetChan(2), yi_image_upload_header1);
}
}  // namespace n002367a0

// 002367c8 (was src/anon/batch_w49.cpp)
namespace n002367c8 {
// 0x001e8bb8: definition moved into src/anon/unit_001e8ac8.cpp

void sceGsExecLoadImage(u8*, u32) asm("sceGsExecLoadImage");
// Sends the image's texture and palette to GS memory unless each is marked as already sent.
/*TARGET 002367c8*/
void YI__IMAGE__InitLoadImage(u8* p) asm("YI__IMAGE__InitLoadImage");
void YI__IMAGE__InitLoadImage(u8* p) {  // obj_dispatch_bitfield64
    YiImageRaw* o = (YiImageRaw*)p;
    if (((s32)((s64)o->u30.q >> 32) & 1) == 0) sceGsExecLoadImage(o->tex_xfer, o->tex_data);
    if (((o->u30.q >> 33) & 1) == 0) sceGsExecLoadImage(o->clut_xfer, o->clut_data);
}
}  // namespace n002367c8

// 00236830 (was src/anon/auto80_199_queue.cpp)
namespace n00236830 {
// Uploads an image to video memory: from the image cache if it uses one, otherwise sends
// its texture and its color table when their upload flags are set.
/*TARGET 00236830*/
void func_00236830(void* imageRaw) asm("_Z13func_00236830Pv");
void func_00236830(void* imageRaw) {
    u64 t6;
    s32 t7;

    if (((YiImageRaw*)imageRaw)->use_cache != 0) {
        YI__IMAGE_CACHE__Load(imageRaw);
        return;
    }

    t6 = ((YiImageRaw*)imageRaw)->u30.q;
    t7 = ((s32)(t6 >> 32)) & 1;
    if (t7 != 0) {
        sceGsExecLoadImage(((YiImageRaw*)imageRaw)->tex_xfer, ((YiImageRaw*)imageRaw)->tex_data);
        t6 = ((YiImageRaw*)imageRaw)->u30.q;
    }

    t7 = ((s32)(t6 >> 33)) & 1;
    if (t7 != 0) {
        sceGsExecLoadImage(((YiImageRaw*)imageRaw)->clut_xfer, ((YiImageRaw*)imageRaw)->clut_data);
    }
}
}  // namespace n00236830

// 002368b0 (was src/anon/batch_w14.cpp)
namespace n002368b0 {
void sceGsExecLoadImage(void*, void*) asm("sceGsExecLoadImage");
/*TARGET 002368b0*/
// 002289c0: moved to src/anon/unit_00228618.cpp (linked unit)

void yi_image_exec_load(u8* p) asm("yi_image_exec_load");
// 002289c0: moved to src/anon/unit_00228618.cpp (linked unit)

void yi_image_exec_load(u8* p) {
    YiImageRaw* o = (YiImageRaw*)p;
    sceGsExecLoadImage(o->tex_xfer, (void*)o->tex_data);
    sceGsExecLoadImage(o->clut_xfer, (void*)o->clut_data);
}
}  // namespace n002368b0

// 002368e8 (was src/anon/batch_w53.cpp)
namespace n002368e8 {
s32 color_to_gray(s32, f32) asm("color_to_gray");
/*TARGET 002368e8*/
// 0022afa0: moved to src/sasa/musical_input.cpp (linked unit)

void YI__IMAGE__ClutGray(u8* p, f32 x) asm("YI__IMAGE__ClutGray");
// 0022afa0: moved to src/sasa/musical_input.cpp (linked unit)

void YI__IMAGE__ClutGray(u8* p, f32 x) {
    if (*((YiImageRaw*)p)->gray_done == 0 && ((YiImageRaw*)p)->u30.w.clut_psm == 0) {
        s32 n = ((YiImageRaw*)p)->clut_w * ((YiImageRaw*)p)->clut_h;
        s32* a = (s32*)((YiImageRaw*)p)->clut_data;
        for (; n > 0; n--) {
            *a = color_to_gray(*a, x);
            a++;
        }
        *((YiImageRaw*)p)->gray_done = 1;
    }
}
}  // namespace n002368e8

// 00236978 (was gap)
namespace n00236978 {
extern u8 yi_image_freeze_vtable asm("yi_image_freeze_vtable");
// Frozen image list constructor: sets the vtable and clears the fields.
void func_00236978(u32 a0) asm("func_00236978");
void func_00236978(u32 a0) {
    u32 r4 = a0, r15;
    r15 = (u32)&yi_image_freeze_vtable;
    ((YiImageFreezeRaw*)r4)->images = 0u;
    ((YiImageFreezeRaw*)r4)->field_4 = 0u;
    ((volatile YiImageFreezeRaw*)r4)->vtbl = r15;
    ((YiImageFreezeRaw*)r4)->field_8 = 0u;
    ((volatile YiImageFreezeRaw*)r4)->field_c = 0u;
    ((volatile YiImageFreezeRaw*)r4)->image_count = 0;
}
}  // namespace n00236978

// 002369a0 (was src/anon/tiny_auto80_solver.cpp)
namespace n002369a0 {
extern u8 yi_image_freeze_vtable asm("yi_image_freeze_vtable");
// Freeze-image constructor: sets the vtable and clears the image list, the count and the
// other fields.
/*TARGET 002369a0*/
void YI__IMAGE_FREEZE__IMAGE_FREEZE(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z30YI__IMAGE_FREEZE__IMAGE_FREEZEjjjjjjjj");
void YI__IMAGE_FREEZE__IMAGE_FREEZE(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {  // obj_ctor_36eac8
    u32 r4 = a0, r15;
    r15 = (u32)&yi_image_freeze_vtable;
    ((YiImageFreezeRaw*)r4)->images = 0u;
    ((YiImageFreezeRaw*)r4)->field_4 = 0u;
    ((YiImageFreezeRaw*)r4)->field_8 = 0u;
    ((YiImageFreezeRaw*)r4)->field_c = 0u;
    ((YiImageFreezeRaw*)r4)->image_count = 0;
    ((YiImageFreezeRaw*)r4)->vtbl = r15;
}
}  // namespace n002369a0

// 002369c8 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n002369c8 {
u32 YI__IMAGE_FREEZE__free_images(u32, u32, u32, u32) asm("_Z29YI__IMAGE_FREEZE__free_imagesjjjj");
extern u8 yi_image_freeze_vtable asm("yi_image_freeze_vtable");
/*TARGET 002369c8*/
// 0x00232328: definition moved into src/anon/unit_00231500.cpp

u32 YI__IMAGE_FREEZE__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z27YI__IMAGE_FREEZE__dtor_basejjjj");
// 0x00232328: definition moved into src/anon/unit_00231500.cpp

u32 YI__IMAGE_FREEZE__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&yi_image_freeze_vtable;
    ((YiImageFreezeRaw*)r4)->vtbl = r15;
    u32 (*fp_call4_00236c38)(u32, u32, u32, u32) = YI__IMAGE_FREEZE__free_images;
    r2 = fp_call4_00236c38(r4, r5, r6, r7);
    return r2;
}
}  // namespace n002369c8

// 002369f0 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n002369f0 {
u32 YI__IMAGE_FREEZE__free_images(u32, u32, u32, u32) asm("_Z29YI__IMAGE_FREEZE__free_imagesjjjj");
extern u8 yi_image_freeze_vtable asm("yi_image_freeze_vtable");
// Image freeze destructor body: puts back its vtable and frees the frozen images.
/*TARGET 002369f0*/
u32 YI__IMAGE_FREEZE__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22YI__IMAGE_FREEZE__dtorjjjj");
u32 YI__IMAGE_FREEZE__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {  // set_vtbl_36eac8_then_call
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&yi_image_freeze_vtable;
    ((YiImageFreezeRaw*)r4)->vtbl = r15;
    u32 (*fp_call4_00236c38)(u32, u32, u32, u32) = YI__IMAGE_FREEZE__free_images;
    r2 = fp_call4_00236c38(r4, r5, r6, r7);
    return r2;
}
}  // namespace n002369f0

// 00236a18 (was src/anon/batch_w20.cpp)
namespace n00236a18 {
void YI__IMAGE_FREEZE__free_images(void*) asm("YI__IMAGE_FREEZE__free_images");
void func_00106420(void*) asm("func_00106420");
extern void* yi_image_freeze_vtable[] asm("yi_image_freeze_vtable");
// Freeze image destructor: frees its images and itself.
/*TARGET 00236a18*/
void YI__IMAGE_FREEZE__dtor_delete(void** p) asm("YI__IMAGE_FREEZE__dtor_delete");
void YI__IMAGE_FREEZE__dtor_delete(void** p) {
    *p = yi_image_freeze_vtable;
    YI__IMAGE_FREEZE__free_images(p);
    func_00106420(p);
}
}  // namespace n00236a18

// 00236a50 (was src/anon/misc_2.cpp)
namespace n00236a50 {
/*TARGET 00236a50*/
// 0x00233e58: definition moved into src/anon/unit_002335e8.cpp

void YI__IMAGE_FREEZE__Reset(void* self) asm("_Z23YI__IMAGE_FREEZE__ResetPv");
// 0x00233e58: definition moved into src/anon/unit_002335e8.cpp

void YI__IMAGE_FREEZE__Reset(void* self) {}
}  // namespace n00236a50

// 00236a58 (was src/anon/batch_w1886_nsa.cpp)
namespace n00236a58 {
/* 002362b0 */
void* func_001063f0(u32, u32) asm("func_001063f0");
struct W1886Gra {
    u8 pad[396]; u8 flag; u8 pad2[15];
    static void* operator new[](unsigned int sz, u32 h) { return func_001063f0(sz, h); }
    static void operator delete[](void*) asm("func_00106450");
    W1886Gra(); /* the complete constructor is func_002361a0 (see the asm alias below) */
    void setFlag() { flag = 1; }
    virtual ~W1886Gra();
} __attribute__((aligned(16)));
asm("_ZN9n00236a588W1886GraC1Ev = _Z13func_002361a0jjjjjjjj");
struct W1886Ent { s32 off; s32 pad; };
struct W1886Res { u8 pad[6]; s8 flag; u8 pad2; s32 entOff; s32 n; };
struct W1886Menu { u8 pad[4]; u32 heap; W1886Res* res; W1886Ent* ents; s32 n; W1886Gra* gra; };
void YI__IMAGE__Init(W1886GDst* d, W1886GSrc* s) asm("YI__IMAGE__Init");
void YI__IMAGE__InitLoadImage(W1886Gra*) asm("YI__IMAGE__InitLoadImage");
void W1886_SetGraRes(W1886Menu* m, W1886Res* r, u32 heap) asm("_ZN2Tz9MenuBasic9SetGraResEz");
// Sets the graphics resource of a menu: stores it and creates an image for each of its
// entries.
/*TARGET 00236a58*/
void W1886_SetGraRes(W1886Menu* m, W1886Res* r, u32 heap) asm("_ZN2Tz9MenuBasic9SetGraResEz");
void W1886_SetGraRes(W1886Menu* m, W1886Res* r, u32 heap)
{
    s32 i;
    m->heap = heap;
    m->res = r;
    m->ents = (W1886Ent*)((u8*)r + r->entOff);
    m->n = r->n;
    if (m->gra) delete[] m->gra;
    m->gra = new (m->heap) W1886Gra[m->n];
    for (i = 0; i < m->n; i++) {
        YI__IMAGE__Init((W1886GDst*)&m->gra[i], (W1886GSrc*)((u8*)r + m->ents[i].off));
        YI__IMAGE__InitLoadImage(&m->gra[i]);
        if (r->flag) m->gra[i].setFlag();
    }
}
}  // namespace n00236a58

// 00236bb8 (was src/anon/batch_w52.cpp)
namespace n00236bb8 {
void YI__IMAGE__InitLoadImage(u8*) asm("YI__IMAGE__InitLoadImage");
// 0x00232070: definition moved into src/anon/unit_00231500.cpp

void YI__IMAGE__ClutGray(u8*, f32) asm("YI__IMAGE__ClutGray");
// Turns every image of a frozen image set gray by the given amount and uploads it again.
/*TARGET 00236bb8*/
void yi_image_freeze_clut_gray_all(u8* p, f32 f) asm("yi_image_freeze_clut_gray_all");
void yi_image_freeze_clut_gray_all(u8* p, f32 f) {
    s32 i;
    for (i = 0; i < ((YiImageFreezeRaw*)p)->image_count; i++) {
        YI__IMAGE__ClutGray((u8*)((YiImageRaw*)((YiImageFreezeRaw*)p)->images + i), f);
        YI__IMAGE__InitLoadImage((u8*)((YiImageRaw*)((YiImageFreezeRaw*)p)->images + i));  // obj_dispatch_bitfield64
    }
}
}  // namespace n00236bb8

// 00236c38 (was src/anon/auto80_199_queue.cpp)
namespace n00236c38 {
// Frees the images of an image freeze object: destroys each 416-byte image back to
// front, frees the array and clears the pointer.
/*TARGET 00236c38*/
void YI__IMAGE_FREEZE__free_images(void* imageFreezeRaw) asm("_Z29YI__IMAGE_FREEZE__free_imagesPv");
void YI__IMAGE_FREEZE__free_images(void* imageFreezeRaw) {
    u8* base;
    u8* end;

    base = (u8*)((YiImageFreezeRaw*)imageFreezeRaw)->images;
    if (base == 0) {
        return;
    }

    end = base + (*(s32*)(base - 4) * 0x1a0);
    for (;;) {
        if (base == end) {
            break;
        }
        end -= 0x1a0;
        ((void(**)(void*))(*(u32*)end))[0]((void*)end);
        base = (u8*)((YiImageFreezeRaw*)imageFreezeRaw)->images;
    }

    func_00106450((void*)(base - 0x10));
    ((YiImageFreezeRaw*)imageFreezeRaw)->images = 0;
}
}  // namespace n00236c38

// 00236ca8 (was src/anon/tiny_auto80_solver.cpp)
namespace n00236ca8 {
// Returns a pointer to entry n of the frozen image array (416 bytes per entry).
/*TARGET 00236ca8*/
u32 func_00236ca8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_00236ca8jjjjjjjj");
u32 func_00236ca8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)((s32)0u + (416));
    r5 = (u32)(r5 * r15);
    r2 = ((YiImageFreezeRaw*)r4)->images;
    r2 = (u32)(r2 + r5);
    return r2;
}
}  // namespace n00236ca8

// 00236cc0 (was src/anon/tiny_leaf.cpp)
namespace n00236cc0 {
/*TARGET 00236cc0*/
// 0x00231928: definition moved into src/anon/unit_00231500.cpp

u32 yi_image_freeze_entry_ptr(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z25yi_image_freeze_entry_ptrjjjj");
// 0x00231928: definition moved into src/anon/unit_00231500.cpp

u32 yi_image_freeze_entry_ptr(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r14 = 0u, r15 = 0u;
    r14 = ((YiImageFreezeRaw*)r4)->field_c;
    r5 = (u32)(r5 << 3);
    r2 = ((YiImageFreezeRaw*)r4)->field_8;
    r5 = (u32)(r5 + r14);
    r15 = *(u32*)((u32)r5 + (s32)(0));
    r2 = (u32)(r2 + r15);
    return r2;
}
}  // namespace n00236cc0

// 00236ce0 (was src/anon/tiny.cpp)
namespace n00236ce0 {
void YI__IMAGE_CACHE__Reset(void*) asm("_Z22YI__IMAGE_CACHE__ResetPv");
/*TARGET 00236ce0*/
void trap_yi_image_cache_reset(BD_VALUE* bd) asm("_Z25trap_yi_image_cache_resetP8BD_VALUE");
void trap_yi_image_cache_reset(BD_VALUE* bd) { YI__IMAGE_CACHE__Reset(bd); }
}  // namespace n00236ce0

// 00236cf8 (was gap)
namespace n00236cf8 {
void init_00236d10(void*) asm("_Z22YI__IMAGE_CACHE__ResetPv");
void func_00236cf8(void* p) asm("func_00236cf8");
void func_00236cf8(void* p) {
    init_00236d10(p);
}
}  // namespace n00236cf8

// 00236d10 (was src/anon/batch_w33.cpp)
namespace n00236d10 {
// 0x00234298: definition moved into src/anon/unit_002335e8.cpp

struct Slot236 { u8 used; u8 pad[3]; s32 a; s32 b; s32 pad2; s32 x; s32 y; };
extern Slot236 yi_image_cache_slots[] asm("yi_image_cache_slots");
extern s32 yi_image_cache_inited asm("yi_image_cache_inited");
void init_00236d10(void*) asm("_Z22YI__IMAGE_CACHE__ResetPv");
// Inits the 64 image cache slots with their VRAM positions.
/*TARGET 00236d10*/
void init_00236d10(void*) asm("_Z22YI__IMAGE_CACHE__ResetPv");
void init_00236d10(void*) {
    Slot236* s = yi_image_cache_slots;
    s32 y = 0x3500, x = 0x3600;
    for (s32 i = 63; i >= 0; i--) {
        s->x = x;
        s->y = y;
        s->used = 0;
        x += 32;
        s->a = 0;
        y += 4;
        s->b = 0;
        s++;
    }
    yi_image_cache_inited = 1;
}
}  // namespace n00236d10

// 00236d60 (was src/anon/batch_w21.cpp)
namespace n00236d60 {
struct E24 { u8 a; u32 b; u32 pad[4]; };
extern E24 yi_image_cache_slots[64] asm("yi_image_cache_slots");
/*TARGET 00236d60*/
// Clear the 64-entry table at yi_image_cache_slots.
void YI__IMAGE_CACHE__Clear(void) asm("YI__IMAGE_CACHE__Clear");
// Clear the 64-entry table at yi_image_cache_slots.
void YI__IMAGE_CACHE__Clear(void) {  // clear_64_entries_24
    E24* e;
    for (e = yi_image_cache_slots; (s32)e < (s32)(yi_image_cache_slots + 64); e++) {
        e->a = 0;
        e->b = 0;
    }
}
}  // namespace n00236d60

