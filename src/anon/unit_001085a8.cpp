/*
 * System overview: the VU1 draw context and draw parameters in libkn.
 * What it does in the game: holds the GS state used when drawing models with VU1: frame and
 * Z buffer, alpha, fog colour, RGBAQ, and writes it into packets; builds draw parameters with
 * parts colours; manages the draw buffers and the bound texture.
 * Main functions: kn::VU1DrawContext (get/set Frame, Zbuf, Alpha, Fogcol, Rgbaq, setPacket/
 * setPacketForce, flush), kn::DrawParam (constructors, getPartsColor, setPacket),
 * kn::PartsColor::setPacket, draw_buffers_alloc/free/reset, draw_bind_texture.
 * Connections: used by the kn model code (unit_00120520.cpp) and kn::Projection.
 */
#include "../common/types.h"

// GS packet / sprite helpers (0x1085a8-0x109788), incl. the never-written 0x108988 (empty) and 0x108a88 (masked A+D register setter). D_0036a194 is an unused .rodata word. Old _nsa copies decided -fno-strict-aliasing.
// Each function keeps the declarations of the source it was matched in (namespace nADDR); every symbol
// is bound by asm label.
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../kn/fvector.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "unit_001085a8_structs.hpp"

// 001085a8 (from src/anon/auto80_199_queue.cpp)
namespace n001085a8 {
u32 forward_sub24_to_133848(u32, u32, u32, u32) asm("forward_sub24_to_133848");
// 00106178: moved to src/naka/libkn/memoryallocator.cpp

// 00106358: moved to src/naka/libkn/memoryallocator.cpp

u32 kn__PartsColor__setPacket(u32 a0, const u8* a1) asm("kn__PartsColor__setPacket");
u32 kn__PartsColor__setPacket(u32 a0, const u8* a1) {
    const u8* s0 = a1;
    u32 packetWords = forward_sub24_to_133848(a0, 1, 0x01000101, 0x6c010001);  // forward_sub24_to_133848

    ((KnPacketWords*)packetWords)->w0 = s0[0];
    ((KnPacketWords*)packetWords)->w1 = s0[1];
    ((KnPacketWords*)packetWords)->w2 = s0[2];
    ((KnPacketWords*)packetWords)->w3 = s0[3];
    return packetWords;
}
}  // namespace n001085a8

// 00108600 (from src/anon/batch_w61.cpp)
namespace n00108600 {
void kn__VU1Draw__getFogColor(u8*, u8*, u8*) asm("kn__VU1Draw__getFogColor");
// copy_global_3bytes
void kn__DrawParam__DrawParam_2(KnDrawParam* p) asm("kn__DrawParam__DrawParam_2");
void kn__DrawParam__DrawParam_2(KnDrawParam* p) {
    KnDrawParam* d = p;
    d->flags = 0;
    d->color[0] = d->color[1] = d->color[2] = d->color[3] = 0x80;
    kn__VU1Draw__getFogColor(&d->fog_color[0], &d->fog_color[1], &d->fog_color[2]);  // copy_global_3bytes
    d->field_b = 0xff;
    d->field_29[2] = 0x80;
    d->field_29[1] = 0x80;
    d->field_29[0] = 0x80;
    d->field_18 = 0x31000070;
    d->field_10 = 0x800d8;
    d->field_20 = 0;
    d->field_24 = 0;
    d->field_28 = 0;
    d->parts_colors = 0;
    d->field_30 = 0;
    d->field_34 = 0;
}
}  // namespace n00108600

// 00108698 (from src/anon/batch_w62.cpp)
namespace n00108698 {
void kn__VU1Draw__getFogColor(u8*, u8*, u8*) asm("kn__VU1Draw__getFogColor");
// copy_global_3bytes
void kn__DrawParam__DrawParam(u8* p) asm("kn__DrawParam__DrawParam");
void kn__DrawParam__DrawParam(u8* p) {
    KnDrawParam* d = (KnDrawParam*)p;
    d->flags = 0;
    d->color[3] = 0x80;
    d->color[2] = 0x80;
    d->color[1] = 0x80;
    d->color[0] = 0x80;
    kn__VU1Draw__getFogColor(&d->fog_color[0], &d->fog_color[1], &d->fog_color[2]);  // copy_global_3bytes
    d->field_b = 0xff;
    d->field_29[2] = 0x80;
    d->field_29[1] = 0x80;
    d->field_29[0] = 0x80;
    d->field_18 = 0x31000070;
    d->field_10 = 0x800d8;
    d->field_20 = 0;
    d->field_24 = 0;
    d->field_28 = 0;
    d->parts_colors = 0;
    d->field_30 = 0;
    d->field_34 = 0;
}
}  // namespace n00108698

// 00108730 (from src/anon/batch_w1986_nsa.cpp)
namespace n00108730 {
typedef unsigned int u128 __attribute__((mode(TI)));
// 00108730: GIF packet setup. The 128-bit zero store is an sq $0 asm (C gives por+sq).
struct W1986GifTag {
    u64 NLOOP:15; u64 EOP:1; u64 pad16:30; u64 PRE:1; u64 PRIM:11; u64 FLG:2; u64 NREG:4;
    u64 REGS;
} __attribute__((aligned(16)));
struct W1986Pkt {
    W1986GifTag tag;
    u32 rgba[4];
    f32 st[4];
    f32 a[4];
    f32 b[4];
};
struct W1986Src {
    u32 flags;
    u8 c[4];
    u8 pad8[3];
    u8 b11;
    u8 pad0c[0x14];
    f32 f20;
    s32 x24;
};
extern u128 D_00340f10 asm("D_00340f10");
extern u128 D_00340f20 asm("D_00340f20");
extern u8 D_00340eb0 asm("D_00340eb0");
u32* forward_sub24_to_133848(void*, s32, u32, u32) asm("forward_sub24_to_133848");
s32 get_global_34ed4(void) asm("get_global_34ed4");
void kn__VU1Draw__getFogParam(void*) asm("kn__VU1Draw__getFogParam");
s32 kn__getProjection(s32) asm("kn__getProjection");
f32 kn__Projection__getNearZ(s32) asm("kn__Projection__getNearZ");
// Builds the VU1 draw parameter packet for model draws: the fog values, near Z from the
// projection and the shading flags. Returns the packet end.
W1986Pkt* kn__DrawParam__setPacket(W1986Src* p, void* q) asm("kn__DrawParam__setPacket");
W1986Pkt* kn__DrawParam__setPacket(W1986Src* p, void* q)
{
    u32* d = forward_sub24_to_133848(q, 12, 0x11000000, 0x13000000);
    d[0] = 0;
    d[1] = 0;
    d[2] = 0x01000404;
    d[3] = 0x6c0a4000;
    W1986Pkt* k = (W1986Pkt*)(d + 4);
    __asm__ volatile("sq $0, 0(%0)" : : "r"(d + 40));
    d += 44;
    d[0] = 0x14000000;
    d[1] = 0x11000000;
    d[2] = 0x13000000;
    d[3] = 0;
    if (p->x24 == 0) {
        *(u128*)&k->tag = D_00340f10;
    } else {
        *(u128*)&k->tag = D_00340f20;
    }
    k->tag.PRIM &= ~0x20;
    if ((D_00340eb0 ^ 1) == 0) {
        k->tag.PRIM |= 0x20;
    } else if (get_global_34ed4() == 7 && (p->flags & 2)) {
        k->tag.PRIM |= 0x20;
    }
    k->rgba[0] = p->c[0];
    k->rgba[1] = p->c[1];
    k->rgba[2] = p->c[2];
    k->rgba[3] = p->c[3];
    if (p->flags & 2) {
        k->st[0] = 0;
        k->st[1] = p->b11;
        k->st[2] = 0;
        k->st[3] = 255.0f;
    } else {
        kn__VU1Draw__getFogParam(k->st);
    }
    f32 c = 2048.0f;
    s32 r = kn__getProjection(1);
    k->a[0] = c;
    k->a[1] = c;
    k->a[2] = 4000000.0f;
    k->a[3] = p->f20;
    k->b[0] = 1.0f;
    k->b[1] = 1.0f;
    k->b[2] = kn__Projection__getNearZ(r);
    k->b[3] = c;
    return k;
}
}  // namespace n00108730

// 00108930 (from src/anon/batch_w27.cpp)
namespace n00108930 {
// 00102c90: static init of the field mode object, moved to src/common/unit_00102a70.cpp

void* kn__DrawParam__getPartsColor(KnDrawParam* p, s32 bit) asm("kn__DrawParam__getPartsColor");
void* kn__DrawParam__getPartsColor(KnDrawParam* p, s32 bit) {  // test_bit_of_field44
    KnPartsColorEntry* e = p->parts_colors;
    if (e != 0 && bit >= 0 && bit < 32) {
        u32 m = 1 << bit;
        for (KnPartsColorEntry* q = e; q->mask != 0; q++) {
            if (q->mask & m) return &q->data;
        }
    }
    return p->color;
}
}  // namespace n00108930

namespace n00108988 {
void func_00108988(void) asm("func_00108988");
void func_00108988(void) {}  // never written before
}  // namespace n00108988

// 00108990 (from src/anon/misc_1.cpp)
namespace n00108990 {
void func_00108990(void* self) asm("_Z13func_00108990Pv");
void func_00108990(void* self) {}
}  // namespace n00108990

// 00108998 (from src/anon/auto80_199_queue.cpp)
namespace n00108998 {
extern u8 kn_vu1_draw_default_env_packet asm("kn_vu1_draw_default_env_packet");
void kn__Vif1__addGsDirectPacket(u32, u32, u32) asm("kn__Vif1__addGsDirectPacket");
// Sends the default GS draw environment packet and stores its register values in the
// draw context.
void kn__VU1DrawContext__setVU1DrawDefaultEnv(u8* a0) asm("kn__VU1DrawContext__setVU1DrawDefaultEnv");
void kn__VU1DrawContext__setVU1DrawDefaultEnv(u8* a0) {
    KnVU1DrawContext* s1 = (KnVU1DrawContext*)a0;
    GsAdPair* s0 = (GsAdPair*)((s32)&kn_vu1_draw_default_env_packet);  // 14-qword GS default-env packet

    kn__Vif1__addGsDirectPacket((u32)s0, 14, 0x13000000);

    s1->frame = s0[2].data;
    s1->zbuf = s0[3].data;
    s1->test = s0[9].data;
    s1->alpha = s0[10].data;
    s1->fogcol = s0[12].data;
    s1->rgbaq = s0[13].data;
    s1->packet_open = 0;
}
}  // namespace n00108998

// 00108a10 (from src/anon/auto80_199_queue.cpp)
namespace n00108a10 {
extern u8 kn_system_default_env_packet asm("kn_system_default_env_packet");
void kn__Vif1__addGsDirectPacket(u32, u32, u32) asm("kn__Vif1__addGsDirectPacket");
// Sends the default GS environment packet through VIF1 and remembers its FRAME, ZBUF,
// TEST, ALPHA, FOGCOL and RGBAQ register values in the draw context.
void kn__VU1DrawContext__setSystemDefaultEnv(u8* a0) asm("kn__VU1DrawContext__setSystemDefaultEnv");
void kn__VU1DrawContext__setSystemDefaultEnv(u8* a0) {
    KnVU1DrawContext* s1 = (KnVU1DrawContext*)a0;
    GsAdPair* s0 = (GsAdPair*)((s32)&kn_system_default_env_packet);  // 14-qword GS default-env packet

    kn__Vif1__addGsDirectPacket((u32)s0, 14, 0x13000000);

    s1->frame = s0[2].data;
    s1->zbuf = s0[3].data;
    s1->test = s0[9].data;
    s1->alpha = s0[10].data;
    s1->fogcol = s0[12].data;
    s1->rgbaq = s0[13].data;
    s1->packet_open = 0;
}
}  // namespace n00108a10

namespace n00108a88 {
struct S { u64 v[6]; u8 f; };
// Sets the GS registers chosen by the mask bits (one bit per register) and clears the
// dirty flag.
void func_00108a88(S* o, u32 m, u64 a, u64 b, u64 c, u64 d, u64 e, u64 f) asm("func_00108a88");
void func_00108a88(S* o, u32 m, u64 a, u64 b, u64 c, u64 d, u64 e, u64 f) {  // never written before
    if (m & 1) o->v[0] = a;
    if (m & 2) o->v[1] = b;
    if (m & 4) o->v[2] = c;
    if (m & 8) o->v[3] = d;
    if (m & 0x10) o->v[4] = e;
    if (m & 0x20) o->v[5] = f;
    o->f = 0;
}
}  // namespace n00108a88

// 00108ae0 (from src/anon/auto200_999_queue.cpp)
namespace n00108ae0 {
void kn__VU1DrawContext__flush(void) asm("kn__VU1DrawContext__flush");
void kn__Vif1__openGsRegisterPacket(void) asm("kn__Vif1__openGsRegisterPacket");
void kn__Vif1__setGsRegisterPacket(u32, u64) asm("kn__Vif1__setGsRegisterPacket");
void kn__Vif1__closeGsRegisterPacket(u32) asm("kn__Vif1__closeGsRegisterPacket");
// 00103a40: MENU::finalize, moved to src/common/unit_001031b0.cpp

// 00104910: moved to src/common/area.cpp

// 00105a20: moved to src/common/unit_00105a10.cpp

void kn__VU1DrawContext__setPacketForce(u64* vu1DrawContext, u32 a1, u64 a2, u64 a3, u64 a4, u64 a5, u64 a6, u64 a7) asm("kn__VU1DrawContext__setPacketForce");
void kn__VU1DrawContext__setPacketForce(u64* vu1DrawContext, u32 a1, u64 a2, u64 a3, u64 a4, u64 a5, u64 a6, u64 a7) {
    kn__VU1DrawContext__flush();
    kn__Vif1__openGsRegisterPacket();

    if (((a1 & 1u) & 0xffu) != 0) {
        kn__Vif1__setGsRegisterPacket(76, a2);
        vu1DrawContext[0] = a2;
    }

    if ((a1 & 2u) != 0) {
        kn__Vif1__setGsRegisterPacket(78, a3);
        vu1DrawContext[1] = a3;
    }

    if ((a1 & 4u) != 0) {
        kn__Vif1__setGsRegisterPacket(71, a4);
        vu1DrawContext[2] = a4;
    }

    if ((a1 & 8u) != 0) {
        kn__Vif1__setGsRegisterPacket(66, a5);
        vu1DrawContext[3] = a5;
    }

    if ((a1 & 0x10u) != 0) {
        kn__Vif1__setGsRegisterPacket(61, a6);
        vu1DrawContext[4] = a6;
    }

    if ((a1 & 0x20u) != 0) {
        kn__Vif1__setGsRegisterPacket(1, a7);
        vu1DrawContext[5] = a7;
    }

    kn__Vif1__closeGsRegisterPacket(1);
    ((KnVU1DrawContext*)vu1DrawContext)->packet_open = 0;
}
}  // namespace n00108ae0

// 00108c00 (from src/anon/auto200_999_queue.cpp)
namespace n00108c00 {
void kn__VU1DrawContext__flush(void) asm("kn__VU1DrawContext__flush");
void kn__Vif1__openGsRegisterPacket(void) asm("kn__Vif1__openGsRegisterPacket");
void kn__Vif1__setGsRegisterPacket(u32, u64) asm("kn__Vif1__setGsRegisterPacket");
void kn__Vif1__closeGsRegisterPacket(u32) asm("kn__Vif1__closeGsRegisterPacket");
// Writes the GS register packet for the VU1 draw context (frame, z-buffer, test and
// other registers from `a1`-`a7`), flushing the old one first.
void kn__VU1DrawContext__setPacket(u64* vu1DrawContext, u32 a1, u64 a2, u64 a3, u64 a4, u64 a5, u64 a6, u64 a7) asm("kn__VU1DrawContext__setPacket");
void kn__VU1DrawContext__setPacket(u64* vu1DrawContext, u32 a1, u64 a2, u64 a3, u64 a4, u64 a5, u64 a6, u64 a7) {
    kn__VU1DrawContext__flush();
    kn__Vif1__openGsRegisterPacket();

    if (((a1 & 1u) & 0xffu) != 0) {
        if (a2 != vu1DrawContext[0]) {
            kn__Vif1__setGsRegisterPacket(76, a2);
            vu1DrawContext[0] = a2;
        }
    }

    if ((a1 & 2u) != 0) {
        if (a3 != vu1DrawContext[1]) {
            kn__Vif1__setGsRegisterPacket(78, a3);
            vu1DrawContext[1] = a3;
        }
    }

    if ((a1 & 4u) != 0) {
        if (a4 != vu1DrawContext[2]) {
            kn__Vif1__setGsRegisterPacket(71, a4);
            vu1DrawContext[2] = a4;
        }
    }

    if ((a1 & 8u) != 0) {
        if (a5 != vu1DrawContext[3]) {
            kn__Vif1__setGsRegisterPacket(66, a5);
            vu1DrawContext[3] = a5;
        }
    }

    if ((a1 & 0x10u) != 0) {
        if (a6 != vu1DrawContext[4]) {
            kn__Vif1__setGsRegisterPacket(61, a6);
            vu1DrawContext[4] = a6;
        }
    }

    if ((a1 & 0x20u) != 0) {
        if (a7 != vu1DrawContext[5]) {
            kn__Vif1__setGsRegisterPacket(1, a7);
            vu1DrawContext[5] = a7;
        }
    }

    kn__Vif1__closeGsRegisterPacket(1);
    ((KnVU1DrawContext*)vu1DrawContext)->packet_open = 0;
}
}  // namespace n00108c00

// 00108d68 (from src/anon/auto80_199_queue.cpp)
namespace n00108d68 {
void kn__Vif1__openGsRegisterPacket(void*) asm("kn__Vif1__openGsRegisterPacket");
void kn__Vif1__setGsRegisterPacket(u32, u64) asm("kn__Vif1__setGsRegisterPacket");
// Sets the GS FRAME register in the draw context if it changed, opening a GS register
// packet when none is open. Returns the old value.
u64 kn__VU1DrawContext__setFrame(KnVU1DrawContext* a0, u64 frameArg) asm("kn__VU1DrawContext__setFrame");
u64 kn__VU1DrawContext__setFrame(KnVU1DrawContext* a0, u64 frameArg) {
    KnVU1DrawContext* s0 = a0;
    u64 s2 = s0->frame;
    u64 frame = frameArg;

    if (frame != s2) {
        s0->frame = frame;
        if (s0->packet_open == 0) {
            kn__Vif1__openGsRegisterPacket(s0);
            s0->packet_open = 1;
        }
        kn__Vif1__setGsRegisterPacket(76, frame);
    }

    return s2;
}
}  // namespace n00108d68

// 00108dd8 (from src/anon/auto80_199_queue.cpp)
namespace n00108dd8 {
void kn__Vif1__openGsRegisterPacket(void*) asm("kn__Vif1__openGsRegisterPacket");
void kn__Vif1__setGsRegisterPacket(u32, u64) asm("kn__Vif1__setGsRegisterPacket");
// Sets the GS ZBUF register in the draw context if it changed, opening a GS register
// packet when none is open. Returns the old value.
u64 kn__VU1DrawContext__setZbuf(u8* a0, u64 zbufArg) asm("kn__VU1DrawContext__setZbuf");
u64 kn__VU1DrawContext__setZbuf(u8* a0, u64 zbufArg) {
    KnVU1DrawContext* s0 = (KnVU1DrawContext*)a0;
    u64 s2 = s0->zbuf;
    u64 zbuf = zbufArg;

    if (zbuf != s2) {
        s0->zbuf = zbuf;
        if (s0->packet_open == 0) {
            kn__Vif1__openGsRegisterPacket(s0);
            s0->packet_open = 1;
        }
        kn__Vif1__setGsRegisterPacket(78, zbuf);
    }

    return s2;
}
}  // namespace n00108dd8

// 00108e48 (from src/anon/auto80_199_queue.cpp)
namespace n00108e48 {
void kn__Vif1__openGsRegisterPacket(void*) asm("kn__Vif1__openGsRegisterPacket");
void kn__Vif1__setGsRegisterPacket(u32, u64) asm("kn__Vif1__setGsRegisterPacket");
// Sets the GS TEST register (alpha/depth test) in the draw context if it changed,
// opening a GS register packet when none is open. Returns the old value.
u64 kn__VU1DrawContext__setTest(KnVU1DrawContext* a0, u64 testArg) asm("kn__VU1DrawContext__setTest");
u64 kn__VU1DrawContext__setTest(KnVU1DrawContext* a0, u64 testArg) {
    KnVU1DrawContext* s0 = a0;
    u64 s2 = s0->test;
    u64 test = testArg;

    if (test != s2) {
        s0->test = test;
        if (s0->packet_open == 0) {
            kn__Vif1__openGsRegisterPacket(s0);
            s0->packet_open = 1;
        }
        kn__Vif1__setGsRegisterPacket(71, test);
    }

    return s2;
}
}  // namespace n00108e48

// 00108eb8 (from src/anon/auto80_199_queue.cpp)
namespace n00108eb8 {
void kn__Vif1__openGsRegisterPacket(void*) asm("kn__Vif1__openGsRegisterPacket");
void kn__Vif1__setGsRegisterPacket(u32, u64) asm("kn__Vif1__setGsRegisterPacket");
// Sets the GS ALPHA register (blend mode) in the draw context if it changed, opening a
// GS register packet when none is open. Returns the old value.
u64 kn__VU1DrawContext__setAlpha(u8* a0, u64 alphaArg) asm("kn__VU1DrawContext__setAlpha");
u64 kn__VU1DrawContext__setAlpha(u8* a0, u64 alphaArg) {
    KnVU1DrawContext* s0 = (KnVU1DrawContext*)a0;
    u64 s2 = s0->alpha;
    u64 alpha = alphaArg;

    if (alpha != s2) {
        s0->alpha = alpha;
        if (s0->packet_open == 0) {
            kn__Vif1__openGsRegisterPacket(s0);
            s0->packet_open = 1;
        }
        kn__Vif1__setGsRegisterPacket(66, alpha);
    }

    return s2;
}
}  // namespace n00108eb8

// 00108f28 (from src/anon/auto80_199_queue.cpp)
namespace n00108f28 {
void kn__Vif1__openGsRegisterPacket(void*) asm("kn__Vif1__openGsRegisterPacket");
void kn__Vif1__setGsRegisterPacket(u32, u64) asm("kn__Vif1__setGsRegisterPacket");
// Sets the GS FOGCOL register (fog colour) in the draw context if it changed, opening a
// GS register packet when none is open. Returns the old value.
u64 kn__VU1DrawContext__setFogcol(u8* a0, u64 fogcolArg) asm("kn__VU1DrawContext__setFogcol");
u64 kn__VU1DrawContext__setFogcol(u8* a0, u64 fogcolArg) {
    KnVU1DrawContext* s0 = (KnVU1DrawContext*)a0;
    u64 s2 = s0->fogcol;
    u64 fogcol = fogcolArg;

    if (fogcol != s2) {
        s0->fogcol = fogcol;
        if (s0->packet_open == 0) {
            kn__Vif1__openGsRegisterPacket(s0);
            s0->packet_open = 1;
        }
        kn__Vif1__setGsRegisterPacket(61, fogcol);
    }

    return s2;
}
}  // namespace n00108f28

// 00108f98 (from src/anon/auto80_199_queue.cpp)
namespace n00108f98 {
void kn__Vif1__openGsRegisterPacket(void*) asm("kn__Vif1__openGsRegisterPacket");
void kn__Vif1__setGsRegisterPacket(u32, u64) asm("kn__Vif1__setGsRegisterPacket");
// Sets the GS RGBAQ register (vertex colour) in the draw context if it changed, opening
// a GS register packet when none is open. Returns the old value.
u64 kn__VU1DrawContext__setRgbaq(u8* a0, u64 rgbaqArg) asm("kn__VU1DrawContext__setRgbaq");
u64 kn__VU1DrawContext__setRgbaq(u8* a0, u64 rgbaqArg) {
    KnVU1DrawContext* s0 = (KnVU1DrawContext*)a0;
    u64 s2 = s0->rgbaq;
    u64 rgbaq = rgbaqArg;

    if (rgbaq != s2) {
        s0->rgbaq = rgbaq;
        if (s0->packet_open == 0) {
            kn__Vif1__openGsRegisterPacket(s0);
            s0->packet_open = 1;
        }
        kn__Vif1__setGsRegisterPacket(1, rgbaq);
    }

    return s2;
}
}  // namespace n00108f98

// 00109008 (from src/anon/tiny_auto80_queue.cpp)
namespace n00109008 {
extern "C" u32 kn__Vif1__closeGsRegisterPacket(...) asm("kn__Vif1__closeGsRegisterPacket");
// Flushes the VU1 draw context: closes its open GS packet and sends it.
void kn__VU1DrawContext__flush(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("kn__VU1DrawContext__flush");
void kn__VU1DrawContext__flush(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15, r16;
    r16 = r4;
    r15 = (u32)((KnVU1DrawContext*)r16)->packet_open;
    r4 = (u32)((s32)0u + (1));
    if (r15 != 0u) {
        ((void(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Vif1__closeGsRegisterPacket)(r4, r5, r6, r7, r8, r9, r10, r11);
        ((KnVU1DrawContext*)r16)->packet_open = (u8)0u;
    }
}
}  // namespace n00109008

// 00109040 (from src/anon/tiny.cpp)
namespace n00109040 {
u64 kn__VU1DrawContext__getFrame(u32 vu1DrawContext, u32 a1, u32 a2, u32 a3) asm("kn__VU1DrawContext__getFrame");
u64 kn__VU1DrawContext__getFrame(u32 vu1DrawContext, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    return ((KnVU1DrawContext*)vu1DrawContext)->frame;
}
}  // namespace n00109040

// 00109048 (from src/anon/tiny.cpp)
namespace n00109048 {
u64 kn__VU1DrawContext__getZbuf(u32 vu1DrawContext, u32 a1, u32 a2, u32 a3) asm("kn__VU1DrawContext__getZbuf");
u64 kn__VU1DrawContext__getZbuf(u32 vu1DrawContext, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    return ((KnVU1DrawContext*)vu1DrawContext)->zbuf;
}
}  // namespace n00109048

// 00109050 (from src/anon/tiny.cpp)
namespace n00109050 {
u64 kn__VU1DrawContext__getTest(u32 vu1DrawContext, u32 a1, u32 a2, u32 a3) asm("kn__VU1DrawContext__getTest");
u64 kn__VU1DrawContext__getTest(u32 vu1DrawContext, u32 a1, u32 a2, u32 a3) {  // get_field16_64
    (void)a1;
    (void)a2;
    (void)a3;
    return ((KnVU1DrawContext*)vu1DrawContext)->test;
}
}  // namespace n00109050

// 00109058 (from src/anon/tiny.cpp)
namespace n00109058 {
u64 kn__VU1DrawContext__getAlpha(u32 vu1DrawContext, u32 a1, u32 a2, u32 a3) asm("kn__VU1DrawContext__getAlpha");
u64 kn__VU1DrawContext__getAlpha(u32 vu1DrawContext, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    return ((KnVU1DrawContext*)vu1DrawContext)->alpha;
}
}  // namespace n00109058

// 00109060 (from src/anon/tiny.cpp)
namespace n00109060 {
u64 kn__VU1DrawContext__getFogcol(u32 vu1DrawContext, u32 a1, u32 a2, u32 a3) asm("kn__VU1DrawContext__getFogcol");
u64 kn__VU1DrawContext__getFogcol(u32 vu1DrawContext, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    return ((KnVU1DrawContext*)vu1DrawContext)->fogcol;
}
}  // namespace n00109060

// 00109068 (from src/anon/tiny.cpp)
namespace n00109068 {
u64 kn__VU1DrawContext__getRgbaq(u32 vu1DrawContext, u32 a1, u32 a2, u32 a3) asm("kn__VU1DrawContext__getRgbaq");
u64 kn__VU1DrawContext__getRgbaq(u32 vu1DrawContext, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    return ((KnVU1DrawContext*)vu1DrawContext)->rgbaq;
}
}  // namespace n00109068

// 00109070 (from src/anon/batch_w87.cpp)
namespace n00109070 {
// ---- 0x109070: reset of two small tables and two record arrays ----
struct Rec88 { u32 a; u32 b; u8 pad[80]; };
struct Rec288 { u32 a; u32 b; u32 c; u8 pad[276]; };
union P88 { Rec88* p; u32 u; u16 h; };
union P288 { Rec288* p; u32 u; u16 h; };
union I32 { s32 v; u32 u; u16 h; };
extern u32 kn_vu1draw_queue_head[5] asm("kn_vu1draw_queue_head");
extern u32 kn_vu1draw_queue_tail[5] asm("kn_vu1draw_queue_tail");
extern I32 kn_vu1draw_shadow_queue_count asm("kn_vu1draw_shadow_queue_count");
extern P88 kn_vu1draw_draw_queue_slots asm("kn_vu1draw_draw_queue_slots");
extern P288 kn_vu1draw_shadow_queue asm("kn_vu1draw_shadow_queue");
extern I32 D_0033cc60 asm("D_0033cc60");
extern u8 D_0033cca8 asm("D_0033cca8");
extern void* kn_draw_bump_alloc_ptr asm("kn_draw_bump_alloc_ptr");
extern u32 D_0033cca4 asm("D_0033cca4");
// Clears the draw buffer lists and resets the draw buffer pointer.
void draw_buffers_reset(void) asm("draw_buffers_reset");
void draw_buffers_reset(void) {
    s32 i;
    for (i = 0; i < 5; i++) kn_vu1draw_queue_head[i] = kn_vu1draw_queue_tail[i] = 0;
    for (i = 0; i < kn_vu1draw_shadow_queue_count.v; i++) {
        kn_vu1draw_draw_queue_slots.p[i].a = 0;
        kn_vu1draw_draw_queue_slots.p[i].b = D_0033cc60.u;
        kn_vu1draw_shadow_queue.p[i].b = 0;
        kn_vu1draw_shadow_queue.p[i].a = 0;
        kn_vu1draw_shadow_queue.p[i].c = 0;
    }
    kn_draw_bump_alloc_ptr = &D_0033cca8;
    D_0033cca4 = 0;
}
}  // namespace n00109070

// 00109140 (from src/anon/batch_w59.cpp)
namespace n00109140 {
void* create_task(void* self, int a, int b, void* fn) asm("_ZN12TASK_MANAGER11create_taskEiiPFvP4TASKE");
void kn__Vif1__reset(void) asm("kn__Vif1__reset");
void draw_reset_bound_texture(void) asm("draw_reset_bound_texture");
void to_109450_zero(void) asm("to_109450_zero");
void kn__VU1Draw__setFogColor(int, int, int) asm("kn__VU1Draw__setFogColor");
void kn__VU1Draw__setFogRange(f32, f32) asm("kn__VU1Draw__setFogRange");
void kn__VU1Draw__setFogLimiter(f32, f32) asm("kn__VU1Draw__setFogLimiter");
extern u64 D_003a8e10 asm("D_003a8e10");
extern u8 D_00340eb0 asm("D_00340eb0");
// VU1 draw setup: resets VIF1 and textures and sets the default fog colour and range.
void kn__VU1Draw__init(void) asm("kn__VU1Draw__init");
void kn__VU1Draw__init(void) {
    kn__Vif1__reset();
    draw_reset_bound_texture();  // set_global_3756_return
    to_109450_zero();  // to_109450_zero
    D_003a8e10 = 0x4000000001300000ULL;
    D_00340eb0 = 1;
    kn__VU1Draw__setFogColor(128, 128, 128);  // store_triple_bytes
    kn__VU1Draw__setFogRange(5000.0f, 1000000.0f);
    kn__VU1Draw__setFogLimiter(0.0f, 255.0f);  // store_global_float_pair
}
}  // namespace n00109140

// 001091c8 (from src/anon/batch_wcx2.cpp)
namespace n001091c8 {
// 128-bit copies (lq/sq) are hand-written asm in the original.
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));
struct VA14;
struct VA14 {
    f32 x, y, z, w;
    VA14& operator=(const VA14& s) { if (this != &s) QCOPY(this, &s); return *this; }
} __attribute__((aligned(16)));
static inline VA14 operator-(const VecD& a, const VecD& b)
{
    VA14 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                 : : "r"(&a), "r"(&b), "r"(&r) : "memory");
    return r;
}
// ---- 001091c8
struct AlVt_001091c8 { void* (*alloc)(void*, u32, void*); };
struct Al_001091c8 { AlVt_001091c8* vt; };
union UG_001091c8 { s32 i; void* p; };
extern UG_001091c8 kn_vu1draw_shadow_queue_count asm("kn_vu1draw_shadow_queue_count");
extern UG_001091c8 kn_vu1draw_packet_buffer asm("kn_vu1draw_packet_buffer");
extern UG_001091c8 kn_vu1draw_draw_queue_slots asm("kn_vu1draw_draw_queue_slots");
extern UG_001091c8 kn_vu1draw_shadow_queue asm("kn_vu1draw_shadow_queue");
void kn__Vif1__setPacketBuffer(void*, u32) asm("kn__Vif1__setPacketBuffer");
void draw_buffers_reset() asm("draw_buffers_reset");
// Allocates the draw buffers (packet buffer and per-model work) from the allocator.
void draw_buffers_alloc(Al_001091c8* o, s32 n, u32 sz) asm("draw_buffers_alloc");
void draw_buffers_alloc(Al_001091c8* o, s32 n, u32 sz) {
    kn_vu1draw_shadow_queue_count.i = n;
    void* m = o->vt->alloc(o, sz, __builtin_return_address(0));
    kn_vu1draw_packet_buffer.p = m;
    kn__Vif1__setPacketBuffer(m, sz);
    kn_vu1draw_draw_queue_slots.p = o->vt->alloc(o, kn_vu1draw_shadow_queue_count.i * 88, __builtin_return_address(0));
    kn_vu1draw_shadow_queue.p = o->vt->alloc(o, kn_vu1draw_shadow_queue_count.i * 288, __builtin_return_address(0));
    draw_buffers_reset();
}
}  // namespace n001091c8

// 00109280 (from src/anon/auto80_199_queue.cpp)
namespace n00109280 {
u32 kn__Vif1__releasePacketBuffer(...) asm("kn__Vif1__releasePacketBuffer");
extern u32 kn_vu1draw_packet_buffer asm("kn_vu1draw_packet_buffer");
extern u32 kn_vu1draw_draw_queue_slots asm("kn_vu1draw_draw_queue_slots");
extern u32 kn_vu1draw_shadow_queue asm("kn_vu1draw_shadow_queue");
extern u32 kn_vu1draw_shadow_queue_count asm("kn_vu1draw_shadow_queue_count");
extern u32 kn_draw_bump_alloc_ptr asm("kn_draw_bump_alloc_ptr");
u32 fn(...) asm("fn");
// Frees the VIF1 packet buffers of a draw context.
void draw_buffers_free(void* a0) asm("draw_buffers_free");
void draw_buffers_free(void* a0) {
    void* s0 = a0;
    kn__Vif1__releasePacketBuffer(s0);

    u32 v = kn_vu1draw_packet_buffer;
    if (v != 0) {
        u32 vtbl = *(u32*)s0;
        u32 fn = ((KnBufOwnerVtbl*)vtbl)->fn_4;
        ((void (*)(void*, u32))fn)(s0, v);
        kn_vu1draw_packet_buffer = 0;
    }

    v = kn_vu1draw_draw_queue_slots;
    if (v != 0) {
        u32 vtbl = *(u32*)s0;
        u32 fn = ((KnBufOwnerVtbl*)vtbl)->fn_4;
        ((void (*)(void*, u32))fn)(s0, v);
        kn_vu1draw_draw_queue_slots = 0;
    }

    v = kn_vu1draw_shadow_queue;
    if (v != 0) {
        u32 vtbl = *(u32*)s0;
        u32 fn = ((KnBufOwnerVtbl*)vtbl)->fn_4;
        ((void (*)(void*, u32))fn)(s0, v);
        kn_vu1draw_shadow_queue = 0;
    }

    kn_vu1draw_shadow_queue_count = 0;
    kn_draw_bump_alloc_ptr = 0;
}
}  // namespace n00109280

// 00109330 (from src/anon/tiny.cpp)
namespace n00109330 {
extern u32 kn_vu1draw_bound_texture asm("kn_vu1draw_bound_texture");
void draw_reset_bound_texture(u32 a0, u32 a1, u32 a2, u32 a3) asm("draw_reset_bound_texture");
void draw_reset_bound_texture(u32 a0, u32 a1, u32 a2, u32 a3) {  // set_global_3756_return
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    kn_vu1draw_bound_texture = (u32)((s32)-1);
}
}  // namespace n00109330

// 00109340 (from src/anon/tiny_wrappers_more.cpp)
namespace n00109340 {
u32 vram_block_table_fill(u32, u32, u32, u32) asm("vram_block_table_fill");
u32 to_109450_zero(u32 a0, u32 a1, u32 a2, u32 a3) asm("to_109450_zero");
u32 to_109450_zero(u32 a0, u32 a1, u32 a2, u32 a3) {  // to_109450_zero
    return vram_block_table_fill(0x00000000u, 0x00000200u, 0x00000000u, a3);
}
}  // namespace n00109340

// 00109360 (from src/anon/batch_w42.cpp)
namespace n00109360 {
// 00105af8: moved to src/common/region.cpp

// 00109360: switch to entry `id`, issuing its command pair if both are set
struct Pair109 { u32 a; u32 b; };
extern s32 kn_vu1draw_bound_texture asm("kn_vu1draw_bound_texture");
extern Pair109 kn_vu1draw_texture_packets[] asm("kn_vu1draw_texture_packets");
void kn__Vif1PacketBuffer__addRefPacket(u32, u32, u32, u32, u32) asm("kn__Vif1PacketBuffer__addRefPacket");
// Binds a texture for model drawing by adding its packet, unless it is already the bound
// one.
void draw_bind_texture(u32 a0, s32 id) asm("draw_bind_texture");
void draw_bind_texture(u32 a0, s32 id)
{
    if (kn_vu1draw_bound_texture != id) {
        Pair109* e = &kn_vu1draw_texture_packets[id];
        if (e->a && e->b) kn__Vif1PacketBuffer__addRefPacket(a0, e->a, e->b, 0, 0);
        kn_vu1draw_bound_texture = id;
    }
}
}  // namespace n00109360

// 001093c8 (from src/anon/auto80_199_queue.cpp)
namespace n001093c8 {
u32 forward_sub24_to_133848(u32, u32, u32, u32) asm("forward_sub24_to_133848");
// Writes a VU1 mode packet header for `a2`+1 qwords followed by four mode words. Returns
// the address after the header.
u32 kn__VU1Draw__setModePacket(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) asm("kn__VU1Draw__setModePacket");
u32 kn__VU1Draw__setModePacket(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    u32 s3 = a1;
    u32 s0 = a3;
    u32 s1 = a4;
    u32 s2 = a5;

    u32 n = a2 + 1;
    u32 cmd = (n << 16) | 0x6c004009;
    u32 packetWords = forward_sub24_to_133848(a0, n, 0x01000101, cmd);  // forward_sub24_to_133848

    ((KnPacketWords*)packetWords)->w0 = s3;
    ((KnPacketWords*)packetWords)->w1 = s0;
    ((KnPacketWords*)packetWords)->w2 = s1;
    ((KnPacketWords*)packetWords)->w3 = s2;
    return packetWords + 16;
}
}  // namespace n001093c8

// 00109450 (from src/anon/batch_w52.cpp)
namespace n00109450 {
u32 vram_block_table_fill(s32, s32, u32, u32) asm("_Z21vram_block_table_filljjjj");
extern u32 kn_vram_block_table[512] asm("kn_vram_block_table");
// Fills a run of the 512-entry table with val (val 0 clears it all); 1 if nothing changed.
u32 vram_block_table_fill(s32 start, s32 count, u32 val, u32) asm("_Z21vram_block_table_filljjjj");
u32 vram_block_table_fill(s32 start, s32 count, u32 val, u32) {
    u32 r = 1;
    if (val == 0) {
        for (start = 0; start < 512; start++) kn_vram_block_table[start] = 0;
    } else {
        s32 end = start + count;
        for (; start < end && start < 512; start++) {
            if (kn_vram_block_table[start] != val) {
                kn_vram_block_table[start] = val;
                r = 0;
            }
        }
    }
    return r;
}
}  // namespace n00109450

// 0036a194: a .rodata word (144) no code loads; it sits before the jump table of 0x1094e0.
extern "C" const s32 D_0036a194 = 144;

// 001094e0 (from src/anon/batch_w3755.cpp)
namespace n001094e0 {
struct BBuf_w { u64 SBP:14, :2, SBW:6, :2, SPSM:6, :2, DBP:14, :2, DBW:6, :2, DPSM:6, :2; };
struct TReg_w { u64 RRW:12, :20, RRH:12, :20; };
struct DTag_w { u16 qwc; u8 mark; u8 id; u32 addr; u32 pad[2]; };
struct Pkt_w { u8 pad[0x20]; BBuf_w bb; u64 p1; u8 pad2[0x10]; TReg_w tr; u64 p2; u8 pad3[0x30]; DTag_w tag; };
struct NoTail_w { ~NoTail_w() {} };
void vram_block_table_fill(s32, s32, s32) asm("vram_block_table_fill");
// Checks the VRAM blocks used by a draw packet `p` and marks them in the VRAM block
// table.
void kn__VU1Draw__checkVRAM(Pkt_w* p, s32 arg) asm("kn__VU1Draw__checkVRAM");
void kn__VU1Draw__checkVRAM(Pkt_w* p, s32 arg)
{
    s32 lo = 0x4000;
    s32 hi = 0;
    for (;; p++) {
        s32 n = 0;
        s32 dbp = p->bb.DBP;
        s32 rrw = p->tr.RRW;
        s32 rrh = p->tr.RRH;
        s32 psm = p->bb.DPSM;
        if (dbp < lo) lo = dbp;
        switch (psm) {
        case 0: case 1: case 0x1b: case 0x24: case 0x2c: case 0x30: case 0x31:
            n = ((rrw + 63) >> 6) * ((rrh + 31) >> 5);
            break;
        case 0x13:
            n = ((rrw + 127) >> 7) * ((rrh + 63) >> 6);
            break;
        case 0x14:
            n = ((rrw + 127) >> 7) * ((rrh + 127) >> 7);
            break;
        case 2: case 0xa: case 0x32: case 0x3a:
            n = ((rrw + 63) >> 6) * ((rrh + 63) >> 6);
            break;
        }
        DTag_w* t = &p->tag;
        void* next;
        s32 end = dbp + n * 32;
        if (hi < end) hi = end;
        switch (t->id & 0x70) {
        case 0x10: next = (u8*)t + t->qwc * 16 + 16; break;
        case 0x20: next = (void*)t->addr; break;
        case 0x30: case 0x40: next = t + 1; break;
        case 0x50: next = (void*)t->addr; break;
        default: next = 0; break;
        }
        if (next == 0) break;
    }
    NoTail_w nt;
    s32 start = lo / 32;
    vram_block_table_fill(start, (hi - start * 32 + 31) / 32, arg);
}
}  // namespace n001094e0

// 00109670 (from src/anon/tiny_wrappers_more.cpp)
namespace n00109670 {
u32 vram_block_table_fill(u32, u32, u32, u32) asm("vram_block_table_fill");
u32 vram_block_reserve_default(u32 a0, u32 a1, u32 a2, u32 a3) asm("vram_block_reserve_default");
u32 vram_block_reserve_default(u32 a0, u32 a1, u32 a2, u32 a3) {
    return vram_block_table_fill(0x00000140u, 0x000000c0u, 0x00000001u, a3);
}
}  // namespace n00109670

// 00109690 (from src/anon/batch_w41.cpp)
namespace n00109690 {
typedef unsigned int u128 __attribute__((mode(TI)));
u64* forward_sub24_to_1337f0(u32, u32, u32) asm("forward_sub24_to_1337f0");
// 00105fc8: moved to src/common/world.cpp

// GIF tag (NLOOP=1, EOP, NREG=1, REGS=A+D) followed by one A+D pair (TEXFLUSH).
struct W41GifTag { u64 nloop:15; u64 eop:1; u64 pad:30; u64 pre:1; u64 prim:11; u64 flg:2; u64 nreg:4; u64 r0:4; u64 rr:60; u64 data; u64 addr; };
// Adds a GS TEXFLUSH register write to a draw packet.
void gif_add_texflush(u32 a) asm("gif_add_texflush");
void gif_add_texflush(u32 a) {
    W41GifTag* t = (W41GifTag*)forward_sub24_to_1337f0(a, 2, 0x13000000);  // forward_sub24_to_1337f0
    *(u128*)t = 0;
    t->nloop = 1;
    t->eop = 1;
    t->nreg = 1;
    t->r0 = 0xe;
    t->addr = 63;
    t->data = 0;
}
}  // namespace n00109690

// 00109708 (was whole asm in src/anon/batch_w3877.s)
namespace n00109708 {
typedef unsigned int u128 __attribute__((mode(TI)));
u64* forward_sub24_to_1337f0(u32, u32, u32) asm("forward_sub24_to_1337f0");

// GIF tag (NLOOP=1, EOP, NREG=1, REGS=A+D) followed by one A+D pair (TEX2_1). The 64-bit register value
// is a literal: gcc keeps it in the constant pool (.rodata 0x36a288), it was never a global.
struct GifTagAD { u64 nloop:15; u64 eop:1; u64 pad:30; u64 pre:1; u64 prim:11; u64 flg:2; u64 nreg:4; u64 r0:4; u64 rr:60; u64 data; u64 addr; };
// Adds a GS TEX2 register write with default values to a draw packet.
void gif_add_tex2_default(u32 a) asm("gif_add_tex2_default");
void gif_add_tex2_default(u32 a) {
    GifTagAD* t = (GifTagAD*)forward_sub24_to_1337f0(a, 2, 0x13000000);
    *(u128*)t = 0;
    t->nloop = 1;
    t->eop = 1;
    t->nreg = 1;
    t->r0 = 0xe;
    t->addr = 0x16;
    t->data = 0x4000000001300000;
}
}  // namespace n00109708
