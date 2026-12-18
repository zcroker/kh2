/*
 * System overview: extra draw passes of skeleton models (kn::ModelSKL).
 * What it does in the game: draws a character model and, when asked, a second pass of its masked
 *   parts, its silhouette (probably the outline seen through walls) and its shadow pass.
 * Main functions: kn::ModelSKL::drawSilhouette, drawOnShadow and the two pass helpers.
 * Connections: kn::VU1Draw, kn::VU1DrawContext, kn::Vif1 and draw_bind_texture.
 */
// Linked unit 0x00123138-0x00123650 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include <stdarg.h>
#include "../tozawa/menu_sound.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "tiny_auto80_solver_structs.hpp"

// 00123138 (gap function, not written before)
namespace g00123138 {
struct O;
typedef u32 (*Fn)(O*, u32, u32, u32, u32, u32, u8, u32);
struct O { Fn* vt; };
u32 kn__ModelSKL__drawNormal(O*, u32, u32, u32, u32, u32, u8, u32) asm("kn__ModelSKL__drawNormal");
// Draws a skeleton model and, if asked, its extra pass.
u32 func_00123138(O* o, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u8 a6, u32 a7) asm("func_00123138");
u32 func_00123138(O* o, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u8 a6, u32 a7) {
    u32 r = kn__ModelSKL__drawNormal(o, a1, a2, a3, a4, a5, a6, a7);
    if (a6) o->vt[21](o, a1, a2, a3, a4, a5, a6, a7);
    return r;
}
}  // namespace g00123138

// 001231f8 (was src/anon/batch_w9.cpp)
namespace n001231f8 {
/*TARGET 001231f8*/
// 00107300: moved to src/naka/libkn/camera.cpp

u32 kn__ModelSKL__drawOnShadow(void* o, u32 a1, u32 a2, u32 a3, u32 t0, u8 t1, u32 t2) asm("kn__ModelSKL__drawOnShadow");
// 00107300: moved to src/naka/libkn/camera.cpp

u32 kn__ModelSKL__drawOnShadow(void* o, u32 a1, u32 a2, u32 a3, u32 t0, u8 t1, u32 t2) {
    return (*(u32 (**)(void*, u32, u32, u32, u32, u32, u32, u32))(*(u8**)o + 76))(o, a1, a2, a3, t0, 0, t1, t2);
}
}  // namespace n001231f8

// 00123228 (was src/anon/batch_w3721_nsa.cpp)
namespace n00123228 {
typedef unsigned int W3721bu128 __attribute__((mode(TI)));
struct W3721bTex { u8 pad[3]; u8 vis; };
struct W3721bPart { u32 w0; u8 pad[28]; };
struct W3721bMdl { u8 pad[28]; s32 count; W3721bPart parts[1]; };
struct W3721bObj { u8 pad[4]; W3721bMdl* mdl; };
struct W3721bDesc { u8 pad[4]; u8 r, g, b, a; };
// 64-byte matrix, copied with 128-bit loads/stores (hand-written asm in the original's operator=).
struct W3721bMtx {
    W3721bu128 row[4];
    W3721bMtx& operator=(const W3721bMtx& o) {
        if (this != &o)
            asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                         "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                         : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct W3721bHdr {
    W3721bu128 tag;      // 0
    u8 pad[40];
    f32 depth;          // 56
    u8 pad1[20];
    W3721bMtx mtx;       // 80
};
extern W3721bu128 D_00347a10 asm("D_00347a10");
s32 kn__VU1Draw__getContext(void) asm("kn__VU1Draw__getContext");
W3721bMdl* kn__ModelSKL__getShadowData(W3721bObj*) asm("kn__ModelSKL__getShadowData");
W3721bTex* kn__DrawParam__getPartsColor(W3721bDesc*, s32) asm("kn__DrawParam__getPartsColor");
s32 kn__Vif1__getPacketBuffer(void) asm("kn__Vif1__getPacketBuffer");
void draw_bind_texture(s32, s32) asm("draw_bind_texture");
W3721bHdr* kn__DrawParam__setPacket(W3721bDesc*, s32) asm("kn__DrawParam__setPacket");
void forward_sub24_to_133848(s32, s32, u32, u32) asm("forward_sub24_to_133848");
void kn__VU1DrawContext__setRgbaq(s32, u64) asm("kn__VU1DrawContext__setRgbaq");
void kn__VU1DrawContext__flush(s32) asm("kn__VU1DrawContext__flush");
void forward_sub24_to_133980(s32, s32, s32, s32, s32) asm("forward_sub24_to_133980");
/*TARGET 00123228*/
// Needs -fno-strict-aliasing (_nsa). One texture-pointer variable tp shared by all four part loops: as one
// global pseudo it is allocated after the per-loop vis byte, which gives the original t5/t6 pair.
// Draws the visible parts of an object's model (or of its sub-model) with a per-part mask.
s32 kn__ModelSKL__drawSilhouette(W3721bObj* o, W3721bMtx* mtx, s32* ids, W3721bDesc* d, u8* mask) asm("kn__ModelSKL__drawSilhouette");
// Needs -fno-strict-aliasing (_nsa). One texture-pointer variable tp shared by all four part loops: as one
// global pseudo it is allocated after the per-loop vis byte, which gives the original t5/t6 pair.
// Draws the visible parts of an object's model (or of its sub-model) with a per-part mask.
s32 kn__ModelSKL__drawSilhouette(W3721bObj* o, W3721bMtx* mtx, s32* ids, W3721bDesc* d, u8* mask)
{
    W3721bTex* tex[32];
    s32 pk = kn__VU1Draw__getContext();
    W3721bMdl* mdl = o->mdl;
    W3721bMdl* m2 = kn__ModelSKL__getShadowData(o);
    s32 n = 0;
    s32 i;
    W3721bTex* tp;
    for (i = 0; i < 32; i++) tex[i] = kn__DrawParam__getPartsColor(d, i);
    if (m2) {
        for (i = 0; i < m2->count; i++) {
            u8 f = mask[mdl->count + i] & 0xf;
            if (f && !(f & 4)) {
                tp = tex[m2->parts[i].w0 & 0x1f];
                if (tp->vis) n++;
            }
        }
        if (n) {
            s32 g = kn__Vif1__getPacketBuffer();
            draw_bind_texture(g, 3);
            W3721bHdr* h = kn__DrawParam__setPacket(d, g);
            h->tag = D_00347a10;
            h->mtx = *mtx;
            for (i = 0; i < m2->count; i++) {
                u8 f = mask[mdl->count + i] & 0xf;
                if (f && !(f & 4) && (tp = tex[m2->parts[i].w0 & 0x1f])->vis) {
                    forward_sub24_to_133848(g, 0, 0x11000000, 0x13000000);
                    kn__VU1DrawContext__setRgbaq(pk, (u64)d->r | ((u64)d->g << 8) | ((u64)d->b << 16) | ((u64)d->a << 24) | (127ULL << 55));
                    kn__VU1DrawContext__flush(pk);
                    forward_sub24_to_133980(g, ids[mdl->count + i], 0, 0, 0);
                }
            }
        }
    } else {
        for (i = 0; i < mdl->count; i++) {
            u8 f = mask[i] & 0xf;
            if (f && !(f & 4)) {
                tp = tex[(mdl->parts[i].w0 >> 6) & 0x1f];
                if (tp->vis) n++;
            }
        }
        if (n) {
            s32 g = kn__Vif1__getPacketBuffer();
            draw_bind_texture(g, 2);
            W3721bHdr* h = kn__DrawParam__setPacket(d, g);
            h->mtx = *mtx;
            h->depth = 100000000.0f;
            for (i = 0; i < mdl->count; i++) {
                u8 f = mask[i] & 0xf;
                if (f && !(f & 4)) {
                    tp = tex[(mdl->parts[i].w0 >> 6) & 0x1f];
                    if (tp->vis) {
                        forward_sub24_to_133848(g, 0, 0x11000000, 0x13000000);
                        kn__VU1DrawContext__setRgbaq(pk, (u64)d->r | ((u64)d->g << 8) | ((u64)d->b << 16) | ((u64)d->a << 24) | (127ULL << 55));
                        kn__VU1DrawContext__flush(pk);
                        forward_sub24_to_133980(g, ids[i], 0, 0, 0);
                    }
                }
            }
        }
    }
    return 1;
}
}  // namespace n00123228

// 00123650 (was whole asm, never written in C before)
namespace g00123650 {
typedef unsigned int u128 __attribute__((mode(TI)));
struct Tex { u8 pad[3]; u8 vis; };
struct Part { u32 w0; u8 pad[28]; };
struct Mdl { u8 pad[28]; s32 count; Part parts[1]; };
struct Obj { u8 pad[4]; Mdl* mdl; };
struct Desc { u8 pad[24]; u64 flags; u8 pad2[9]; u8 r, g, b; };
struct Mtx {
    u128 row[4];
    Mtx& operator=(const Mtx& o) {
        if (this != &o)
            asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                         "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                         : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct Hdr { u8 pad[16]; u32 r, g, b, a; u8 pad2[48]; Mtx mtx; };
struct Prim { f32 f0, f4; u32 f8, f12; f32 f16, f20; u32 f24, f28; };
s32 kn__VU1Draw__getContext(void) asm("kn__VU1Draw__getContext");
Tex* kn__DrawParam__getPartsColor(Desc*, s32) asm("kn__DrawParam__getPartsColor");
u64 kn__VU1DrawContext__getZbuf(s32) asm("kn__VU1DrawContext__getZbuf");
u64 kn__VU1DrawContext__getRgbaq(s32) asm("kn__VU1DrawContext__getRgbaq");
void kn__VU1Draw__frameBuffer2Texture(void) asm("kn__VU1Draw__frameBuffer2Texture");
void kn__VU1DrawContext__setZbuf(s32, u64) asm("kn__VU1DrawContext__setZbuf");
void kn__VU1DrawContext__flush(s32) asm("kn__VU1DrawContext__flush");
s32 kn__Vif1__getPacketBuffer(void) asm("kn__Vif1__getPacketBuffer");
void draw_bind_texture(s32, s32) asm("draw_bind_texture");
Hdr* kn__DrawParam__setPacket(Desc*, s32) asm("kn__DrawParam__setPacket");
Prim* forward_sub24_to_133848(s32, s32, u32, u32) asm("forward_sub24_to_133848");
void forward_sub24_to_133980(s32, s32, s32, s32, s32) asm("forward_sub24_to_133980");
u64 kn__VU1DrawContext__getFrame(s32) asm("kn__VU1DrawContext__getFrame");
u64 kn__VU1DrawContext__getTest(s32) asm("kn__VU1DrawContext__getTest");
u64 kn__VU1DrawContext__getAlpha(s32) asm("kn__VU1DrawContext__getAlpha");
u64 kn__VU1DrawContext__getFogcol(s32) asm("kn__VU1DrawContext__getFogcol");
void kn__VU1DrawContext__setPacketForce(s32, u32, u64, u64, u64, u64, u64, u64) asm("kn__VU1DrawContext__setPacketForce");
// Draws the masked (flag 4) visible parts of an object's model as a second pass.
s32 func_00123650(Obj* o, Mtx* mtx, s32* ids, Desc* d, u8* mask) asm("func_00123650");
s32 func_00123650(Obj* o, Mtx* mtx, s32* ids, Desc* d, u8* mask)
{
    Tex* tex[32];
    Mdl* mdl = o->mdl;
    s32 n = 0;
    s32 i;
    { Desc* src = d; for (i = 0; i < 32; i++) tex[i] = kn__DrawParam__getPartsColor(src, i); }
    for (i = 0; i < mdl->count; i++) {
        u8 f = mask[i] & 0xf;
        if (f && (f & 4)) {
            Tex* p = (Tex*)(((mdl->parts[i].w0 >> 6) & 0x1f) * 4 + (u32)tex); p = *(Tex**)p; if (p->vis) n++;
        }
    }
    if (n) {
        s32 pk = kn__VU1Draw__getContext();
        u32 a = kn__VU1DrawContext__getZbuf(pk);
        u32 b = kn__VU1DrawContext__getRgbaq(pk);
        kn__VU1Draw__frameBuffer2Texture();
        kn__VU1DrawContext__setZbuf(pk, d->flags & ~(1ULL << 32));
        kn__VU1DrawContext__flush(pk);
        s32 g = kn__Vif1__getPacketBuffer();
        draw_bind_texture(g, 4);
        Hdr* h = kn__DrawParam__setPacket(d, g);
        h->r = d->r;
        h->g = d->g;
        h->b = d->b;
        h->a = 128;
        h->mtx = *mtx;
        Prim* p = forward_sub24_to_133848(g, 2, 0x01000101, 0x6c02400a);
        p->f28 = 0;
        p->f8 = 0;
        p->f12 = 0;
        p->f24 = 0;
        p->f0 = 0.001953125f;
        p->f16 = -3.5f;
        p->f20 = -4.42307663f;
        p->f4 = 0.00240384601f;
        for (i = 0; i < mdl->count; i++) {
            u8 f = mask[i] & 0xf;
            if (f && (f & 4)) {
                Tex* p = (Tex*)(((mdl->parts[i].w0 >> 6) & 0x1f) * 4 + (u32)tex); p = *(Tex**)p;
                if (p->vis) {
                    forward_sub24_to_133848(g, 0, 0x11000000, 0x13000000);
                    forward_sub24_to_133980(g, ids[i], 0, 0, 0);
                }
            }
        }
        kn__VU1DrawContext__setPacketForce(pk, 63, kn__VU1DrawContext__getFrame(pk), a, kn__VU1DrawContext__getTest(pk), kn__VU1DrawContext__getAlpha(pk), kn__VU1DrawContext__getFogcol(pk), b);
    }
    return 1;
}
}  // namespace g00123650

