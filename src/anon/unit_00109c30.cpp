/*
 * System overview: the VU1 draw queue and scene passes (kn::VU1Draw).
 * What it does in the game: models, images and shadows are queued as VU1 draw entries per draw
 *   context; each frame the passes run over four draw lists, set blend alpha, test state and fog
 *   colour, draw the queued shadows, then kick the packet and flip buffers. Fog range and parameters
 *   are kept here too.
 * Main functions: kn__VU1Draw__getDrawQueue/draw/kick/setFogRange/getFogParam,
 *   gs_alpha_for_blend_mode, vu1draw_draw_model_list, vu1draw_draw_image_list,
 *   vu1draw_flush_shadow_queue, vu1draw_run_list_callbacks, vu1draw_draw_all_passes.
 * Globals: kn_vu1draw_context, kn_vu1draw_pass_id, kn_vu1draw_fog_color.
 * Connections: the VIF1 packet path (unit_00133cf0.cpp) that sends the packets.
 */
#include "../common/types.h"
#include "unit_0011c128_structs.hpp"

// Draw-state helpers (0x109c30-0x10a918), incl. the never-written getters 0x10a888 and 0x10a8c0. -g from the old _g copy of 0x109e30, -fno-strict-aliasing from 0x109d00.
// Each function keeps the declarations of the source it was matched in (namespace nADDR); every symbol
// is bound by asm label.
#include "../tozawa/cmenu_top.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../kn/fvector.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"

// 00109c30 (from src/anon/batch_w53.cpp)
namespace n00109c30 {
struct Slot88 { u32 f0; u32 key; u32 pad8[2]; u32 f16; u8 pad20[60]; u32 f80; u32 f84; };
extern u32 D_0033cc60 asm("D_0033cc60");
extern u32 kn_vu1draw_shadow_queue_count asm("kn_vu1draw_shadow_queue_count");
extern Slot88* kn_vu1draw_draw_queue_slots asm("kn_vu1draw_draw_queue_slots");
// Find the first free slot whose key matches the current key and clear it.
Slot88* kn__VU1Draw__getDrawQueue(void) asm("kn__VU1Draw__getDrawQueue");
Slot88* kn__VU1Draw__getDrawQueue(void) {
    u32 i;
    Slot88* r = 0;
    for (i = 0; i < kn_vu1draw_shadow_queue_count; i++) {
        if (kn_vu1draw_draw_queue_slots[i].f0 == 0 && kn_vu1draw_draw_queue_slots[i].key == D_0033cc60) break;
    }
    if (i < kn_vu1draw_shadow_queue_count) {
        r = &kn_vu1draw_draw_queue_slots[i];
        r->f0 = 0;
        r->key = 0;
        r->f16 = 0;
        r->f80 = 0;
        r->f84 = 0;
    }
    return r;
}
}  // namespace n00109c30

// 00109cc0 (from src/anon/batch_w18.cpp)
namespace n00109cc0 {
// 00103b78: moved to src/common/unit_001031b0.cpp

struct Obj109 { u8 pad[16]; u32 f16; };
extern Obj109* kn_vu1draw_queue_tail[] asm("kn_vu1draw_queue_tail");
extern u32 kn_vu1draw_queue_head[] asm("kn_vu1draw_queue_head");
// Adds a draw packet to the end of one VU1 draw queue.
void kn__VU1Draw__linkDrawQueue(s32 i, u32 v) asm("kn__VU1Draw__linkDrawQueue");
void kn__VU1Draw__linkDrawQueue(s32 i, u32 v) {
    if (!kn_vu1draw_queue_tail[i]) kn_vu1draw_queue_head[i] = v;
    else kn_vu1draw_queue_tail[i]->f16 = v;
    kn_vu1draw_queue_tail[i] = (Obj109*)v;
}
}  // namespace n00109cc0

// 00109d00 (from src/anon/batch_w1821_nsa.cpp)
namespace n00109d00 {
struct W1821B38 { s64 d[7]; };
struct W1821In { s32 a; s32 b; };
struct W1821Ctx { s32 x; W1821In* in; };
struct W1821N { s32 a0; W1821Ctx* ctx; s32 a3; s32 a4; u8 pad[8]; W1821B38 b; };
W1821N* kn__VU1Draw__getDrawQueue() asm("kn__VU1Draw__getDrawQueue");
void kn__VU1Draw__linkDrawQueue(s32, W1821N*) asm("kn__VU1Draw__linkDrawQueue");
extern s32 D_0033cca4 asm("D_0033cca4");
// Queues a VU1 draw entry with the given data and context, linking it into draw queue 4
// by default, queue 2 for one context kind, or queue 0/1 (first or later call) for its
// sub kind. Returns the entry.
W1821N* kn__VU1Draw__draw(s32 a0, W1821B38* b, W1821Ctx* c, s32 a3, s32 a4) asm("kn__VU1Draw__draw");
W1821N* kn__VU1Draw__draw(s32 a0, W1821B38* b, W1821Ctx* c, s32 a3, s32 a4) {
    W1821N* n = kn__VU1Draw__getDrawQueue();
    s32 m = 4;
    n->a0 = a0;
    n->b = *b;
    n->a3 = a3;
    n->a4 = a4;
    n->ctx = c;
    W1821In* in = c->in;
    if ((in->a ^ 2) == 0) {
        m = 2;
        if (in->b == 1) {
            if (D_0033cca4 == 0) kn__VU1Draw__linkDrawQueue(0, n);
            else kn__VU1Draw__linkDrawQueue(1, n);
            D_0033cca4++;
            return n;
        }
    }
    kn__VU1Draw__linkDrawQueue(m, n);
    return n;
}
}  // namespace n00109d00

// 00109e18 (from src/anon/tiny.cpp)
namespace n00109e18 {
void kn_vif1_add_end_packet(void*) asm("kn_vif1_add_end_packet");
// 00102670: moved to src/global/unit_001022c0.cpp
// 00103398: Tz::MenuBasic::GetMenuNameId, moved to src/common/unit_001031b0.cpp
void kn__VU1Draw__close(BD_VALUE* bd) asm("kn__VU1Draw__close");
void kn__VU1Draw__close(BD_VALUE* bd) { kn_vif1_add_end_packet(bd); }
}  // namespace n00109e18

// 00109e30 (from src/anon/batch_w1758_g.cpp)
namespace n00109e30 {
s32 kn__Vif1__kick(void) asm("kn__Vif1__kick");
s32 kn__Vif1__getUsedSize(void) asm("kn__Vif1__getUsedSize");
void kn__Vif1__endAndFlip(void) asm("kn__Vif1__endAndFlip");
void draw_reset_bound_texture(void) asm("draw_reset_bound_texture");
void to_109450_zero(void) asm("to_109450_zero");
// VU1 draw: sends or measures the packet, flips buffers and resets draw state.
s32 kn__VU1Draw__kick(int a) asm("kn__VU1Draw__kick");
s32 kn__VU1Draw__kick(int a) {
    s32 r;
    if ((u8)a) r = kn__Vif1__kick();
    else r = kn__Vif1__getUsedSize();
    kn__Vif1__endAndFlip();
    draw_reset_bound_texture();
    to_109450_zero();
    return r;
}
}  // namespace n00109e30

// 00109e90 (from src/anon/tiny.cpp)
namespace n00109e90 {
void kn__Vif1__sync(void*) asm("kn__Vif1__sync");
void kn__VU1Draw__wait(BD_VALUE* bd) asm("kn__VU1Draw__wait");
void kn__VU1Draw__wait(BD_VALUE* bd) { kn__Vif1__sync(bd); }
}  // namespace n00109e90

// 00109ea8 (from src/anon/batch_w1785.cpp)
namespace n00109ea8 {
// 0x0019f7d0: definition moved into src/anon/unit_0019ee80.cpp

u64 gs_test_for_blend_mode(u32 mode, s32 flag, u8 v) asm("gs_test_for_blend_mode");
u64 gs_test_for_blend_mode(u32 mode, s32 flag, u8 v)
{
    u8 n;
    switch (mode) {
    case 7:
        if (flag == 0) return v != 0x80 ? 0x5000d : 0x5078d;
    case 1:
    case 3:
    case 5:
        if (v != 0x80) {
            n = v > 16 ? 16 : 0;
            return 0x5000d | ((u64)n << 4);
        }
        return 0x5010d;
    case 11:
        if (flag == 0) return 0x50007 | ((u64)v << 4);
        break;
    default:
        break;
    }
    return 0x5000d;
}
}  // namespace n00109ea8

// 00109f58 (from src/anon/batch_w1770.cpp)
namespace n00109f58 {
// Returns the GS ALPHA register value for a draw blend mode: normal blend (0x44),
// additive (0x8000000044) or 42 for some modes when alpha is 0x80.
u64 gs_alpha_for_blend_mode(u32 blendMode, u32 flag, u8 alpha) asm("gs_alpha_for_blend_mode");
u64 gs_alpha_for_blend_mode(u32 blendMode, u32 flag, u8 alpha) {
    switch (blendMode) {
    case 7:
        if (flag == 0) return 0x8000000044ULL;
    case 1: case 3: case 5:
        if (alpha != 0x80) return 0x8000000044ULL;
        return 42;
    case 11:
        if (flag == 0) return 0x8000000044ULL;
    case 2: case 4: case 8:
        return 0x8000000044ULL;
    default:
        return 0x44;
    }
}
}  // namespace n00109f58

// 00109fe8 (from src/anon/batch_w295.cpp)
namespace n00109fe8 {
extern u8 kn_vu1draw_fog_color[3] asm("kn_vu1draw_fog_color");
extern u32 kn_vu1draw_pass_id asm("kn_vu1draw_pass_id");
extern u64 kn_vu1draw_context[] asm("kn_vu1draw_context");
struct N7;
typedef void (*CB7)(N7*, s32);
struct N7 { u32* w0; u32 w4; u32 w8; u32 w12; N7* next; u8 pad20[4]; u32 w24; u8 b28, b29, b30, b31, b32, b33, b34; u8 pad35[5]; u64 d40; u64 d48; u8 pad56[24]; CB7 cb80; CB7 cb84; };
s32 gs_alpha_for_blend_mode(u32, u32, u8) asm("gs_alpha_for_blend_mode");
s32 gs_test_for_blend_mode(u32, u32, u8) asm("gs_test_for_blend_mode");
void kn__VU1DrawContext__setPacket(u64*, u32, u64, u64, s32, s32, u64, u64) asm("kn__VU1DrawContext__setPacket");
s32 kn__ModelObj__draw_(u32*, u32*, s32, u32, u32, u32) asm("kn__ModelObj__draw_");
void kn__Vif1__addFlushTag(void) asm("kn__Vif1__addFlushTag");
// Draws a list of VU1 models: sets each one's blend alpha and test state, builds its
// packet and adds a flush tag.
void vu1draw_draw_model_list(N7* n) asm("vu1draw_draw_model_list");
void vu1draw_draw_model_list(N7* n) {
  while (n) {
    if (n->w0 != 0) {
      if (!(n->w24 & 2)) { n->b32 = kn_vu1draw_fog_color[0]; n->b33 = kn_vu1draw_fog_color[1]; n->b34 = kn_vu1draw_fog_color[2]; }
      if ((s8)n->b31 < 0) {
        s32 a = gs_alpha_for_blend_mode(kn_vu1draw_pass_id, ((KnModelHeader*)((KnModel*)((KnModelObj*)n->w0)->model)->header)->blend_mode, n->b31);
        s32 b = gs_test_for_blend_mode(kn_vu1draw_pass_id, ((KnModelHeader*)((KnModel*)((KnModelObj*)n->w0)->model)->header)->blend_mode, n->b31);
        kn__VU1DrawContext__setPacket(kn_vu1draw_context, 63, n->d40, n->d48 & ~(1ull << 32), b, a,
          ((u64)n->b32 << 0) | ((u64)n->b33 << 8) | ((u64)n->b34 << 16),
          ((u64)n->b28 << 0) | ((u64)n->b29 << 8) | ((u64)n->b30 << 16) | ((u64)n->b31 << 24) | ((u64)0x3f800000 << 32));
        u32* s = n->w0;
        if (n->cb80) n->cb80(n, 0);
        if (kn__ModelObj__draw_(n->w0, &n->w24, 0, n->w4, n->w8, n->w12)) s = 0;
        if (n->cb84) n->cb84(n, 0);
        n->w0 = s;
      }
    } else {
      if (n->cb80) n->cb80(n, 0);
      if (n->cb84) n->cb84(n, 0);
    }
    kn__Vif1__addFlushTag();
    n = n->next;
  }
}
}  // namespace n00109fe8

// 0010a1d0 (from src/anon/batch_wcx2.cpp)
namespace n0010a1d0 {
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
// --------------------
// 0010a1d0: draw queued 2D image entries (GS alpha/test setup with libgraph-style register packing, pre/post callbacks)
#define GS_SET_RGBAQ(r, g, b, a, q) ((u64)(r) | ((u64)(g) << 8) | ((u64)(b) << 16) | ((u64)(a) << 24) | ((u64)(q) << 32))
#define GS_SET_FOGCOL(r, g, b) ((u64)(r) | ((u64)(g) << 8) | ((u64)(b) << 16))
struct L4_10a1d0 { u8 pad[4]; s32 id; };
struct L3_10a1d0 { u8 pad[4]; L4_10a1d0* l4; };
struct Img10a1d0 { u8 pad[20]; L3_10a1d0* l3; };
struct E10a1d0;
typedef void (*Cb10a1d0)(E10a1d0*, s32);
struct E10a1d0 {
    Img10a1d0* img;
    s32 f4, f8, f12;
    E10a1d0* next;
    u8 pad0[4];
    s32 f24;
    u8 r, g, b, a;
    u8 fr, fg, fb;
    u8 pad1[5];
    u64 alpha;
    u64 test;
    u8 pad2[24];
    Cb10a1d0 pre;
    Cb10a1d0 post;
};
extern s32 kn_vu1draw_pass_id asm("kn_vu1draw_pass_id");
extern u8 kn_vu1draw_context[] asm("kn_vu1draw_context");
u32 f10a1d0_w(s32, s32, u8) asm("gs_alpha_for_blend_mode");
u32 f10a1d0_h(s32, s32, u8) asm("gs_test_for_blend_mode");
void kn__VU1DrawContext__setPacket(u8*, s32, u64, u64, u32, u32, u64, u64) asm("kn__VU1DrawContext__setPacket");
s32 f10a1d0_draw(Img10a1d0*, s32*, s32, s32, s32, s32) asm("kn__ModelObj__draw_");
void kn__Vif1__addFlushTag(void) asm("kn__Vif1__addFlushTag");
// Draws a list of images with VU1: for each image sets the fog colour and RGBA, runs the
// pre and post hooks and adds a flush tag.
void vu1draw_draw_image_list(E10a1d0* e) asm("vu1draw_draw_image_list");
void vu1draw_draw_image_list(E10a1d0* e)
{
    for (; e; e = e->next) {
        if (e->img) {
            if ((s8)e->a >= 0) {
                u32 w = f10a1d0_w(kn_vu1draw_pass_id, e->img->l3->l4->id, e->a);
                u32 h = f10a1d0_h(kn_vu1draw_pass_id, e->img->l3->l4->id, e->a);
                kn__VU1DrawContext__setPacket(kn_vu1draw_context, 63, e->alpha, e->test & ~((u64)1 << 32), h, w,
                              GS_SET_FOGCOL(e->fr, e->fg, e->fb), GS_SET_RGBAQ(e->r, e->g, e->b, e->a, 0x3f800000));
                Img10a1d0* img = e->img;
                if (e->pre) e->pre(e, 0);
                if (f10a1d0_draw(e->img, &e->f24, 0, e->f4, e->f8, e->f12)) img = 0;
                if (e->post) e->post(e, 0);
                e->img = img;
            }
            if (!e->img) {
                e->img = 0;
            } else {
                if ((s8)e->a >= 0) kn__Vif1__addFlushTag();
                u32 w = f10a1d0_w(kn_vu1draw_pass_id, e->img->l3->l4->id, e->a);
                u32 h = f10a1d0_h(kn_vu1draw_pass_id, e->img->l3->l4->id, e->a);
                kn__VU1DrawContext__setPacket(kn_vu1draw_context, 63, e->alpha | ((u64)0xff << 56), e->test | ((u64)1 << 32), h, w,
                              GS_SET_FOGCOL(e->fr, e->fg, e->fb), GS_SET_RGBAQ(e->r, e->g, e->b, e->a, 0x3f800000));
                if (e->pre) e->pre(e, 1);
                f10a1d0_draw(e->img, &e->f24, 1, e->f4, e->f8, e->f12);
                if (e->post) e->post(e, 1);
                e->img = 0;
            }
        } else {
            if (!e->f4) {
                if (e->pre) e->pre(e, 1);
                if (e->post) e->post(e, 1);
            }
        }
        kn__Vif1__addFlushTag();
    }
}
}  // namespace n0010a1d0

// 0010a4d0 (from src/anon/batch_w66.cpp)
namespace n0010a4d0 {
// 00105c68: moved to src/common/shop.cpp
// ---- 0010a4d0
struct E10a { u32 f0; u32 f4; u32 f8; u32 pad; u8 v16[64]; u8 v80[64]; u8 v144[64]; u8 v208[64]; u32 f272; u32 pad2[3]; };
extern u32 kn_vu1draw_shadow_queue_count asm("kn_vu1draw_shadow_queue_count");
extern E10a* kn_vu1draw_shadow_queue asm("kn_vu1draw_shadow_queue");
void vu1draw_model_shadow(u32, void*, void*, u32, void*, void*, u32, u32) asm("vu1draw_model_shadow");
// Draws every queued model shadow and empties the shadow queue.
void vu1draw_flush_shadow_queue(void) asm("vu1draw_flush_shadow_queue");
void vu1draw_flush_shadow_queue(void) {
    for (u32 i = 0; i < kn_vu1draw_shadow_queue_count; i++) {
        E10a* e = &kn_vu1draw_shadow_queue[i];
        if (e->f4) {
            vu1draw_model_shadow(e->f4, e->v80, e->v16, e->f8, e->v144, e->v208, e->f0, e->f272);
            e->f4 = 0;
            e->f0 = 0;
            e->f8 = 0;
        }
    }
}
}  // namespace n0010a4d0

// 0010a580 (from src/anon/auto80_199_queue.cpp)
namespace n0010a580 {
void kn__Vif1__addFlushTag() asm("kn__Vif1__addFlushTag");
extern u8 kn_vu1draw_callback_list asm("kn_vu1draw_callback_list");
u32 fn(...) asm("fn");
// Draw list node (same layout as N7 in vu1draw_draw_model_list).
struct DrawNode { u8 pad_0x0[16]; u8* next; u8 pad_0x14[0x3c]; u32 cb80; u32 cb84; };
typedef char check_DrawNode_cb80[((u32)&((DrawNode*)0)->cb80 == 80) ? 1 : -1];
// Walks the VU1 draw node list and calls each node's two optional callbacks (offsets
// 0x80 and 0x84) with the low byte of `arg`, adding a VIF1 flush tag after each node.
void vu1draw_run_list_callbacks(u32 arg) asm("vu1draw_run_list_callbacks");
void vu1draw_run_list_callbacks(u32 arg) {
    u32 argByte = arg & 0xff;
    u8* node = *(u8**)&kn_vu1draw_callback_list;

    while (node != 0) {
        u32 fn = ((DrawNode*)node)->cb80;
        if (fn != 0) {
            ((void (*)(u8*, u32))fn)(node, argByte);
        }

        fn = ((DrawNode*)node)->cb84;
        if (fn != 0) {
            ((void (*)(u8*, u32))fn)(node, argByte);
        }

        kn__Vif1__addFlushTag();
        node = *(u8**)(node + 16);
    }
}
}  // namespace n0010a580

// 0010a5f0 (from src/anon/tiny_wrappers_more80_reloc.cpp)
namespace n0010a5f0 {
u32 kn__Vif1__addGsDirectPacket(u32, u32, u32, u32) asm("kn__Vif1__addGsDirectPacket");
extern u8 D_00340f30 asm("D_00340f30");
// 00102c18: FIELD::CreateTask, moved to src/common/unit_00102a70.cpp

// 00102f08: moved to src/common/title.cpp

// 001031b0: MENU::CreateTaskManager, moved to src/common/unit_001031b0.cpp

// 00103b48: moved to src/common/unit_001031b0.cpp

// 00103e78: moved to src/common/unit_001031b0.cpp

// 00104588: moved to src/common/gumimenu.cpp

// 00105d78: moved to src/common/shop.cpp

u32 register_static_buffer(u32 a0, u32 a1, u32 a2, u32 a3) asm("register_static_buffer");
u32 register_static_buffer(u32 a0, u32 a1, u32 a2, u32 a3) {  // register_static_buffer
    return kn__Vif1__addGsDirectPacket((u32)&D_00340f30, 0x0000000au, 0x13000000u, a3);
}
}  // namespace n0010a5f0

// 0010a618 (from src/anon/batch_w110.cpp)
namespace n0010a618 {
void draw_reset_bound_texture(void) asm("draw_reset_bound_texture");
void to_109450_zero(void) asm("to_109450_zero");
void kn__Vif1__setDoubleBuffer(u32) asm("kn__Vif1__setDoubleBuffer");
void kn__VU1DrawContext__setVU1DrawDefaultEnv(void*) asm("kn__VU1DrawContext__setVU1DrawDefaultEnv");
void kn__VU1DrawContext__setFogcol(void*, u64) asm("kn__VU1DrawContext__setFogcol");
void kn__VU1DrawContext__flush(void*) asm("kn__VU1DrawContext__flush");
void vu1draw_draw_model_list(void*) asm("vu1draw_draw_model_list");
void vu1draw_draw_image_list(void*) asm("vu1draw_draw_image_list");
void register_static_buffer(void) asm("register_static_buffer");
u64 kn__VU1DrawContext__getTest(void*) asm("kn__VU1DrawContext__getTest");
void kn__VU1DrawContext__setPacketForce(void*, u32, u64, u64, u64, u64, u64, u64) asm("kn__VU1DrawContext__setPacketForce");
void vu1draw_run_list_callbacks(void*) asm("vu1draw_run_list_callbacks");
void vu1draw_flush_shadow_queue(void) asm("vu1draw_flush_shadow_queue");
void kn__VU1DrawContext__setSystemDefaultEnv(void*) asm("kn__VU1DrawContext__setSystemDefaultEnv");
void draw_buffers_reset(void) asm("draw_buffers_reset");
extern void* kn_vu1draw_queue_head[5] asm("kn_vu1draw_queue_head");
extern u8 kn_vu1draw_fog_color[3] asm("kn_vu1draw_fog_color");
extern s32 kn_vu1draw_pass_id asm("kn_vu1draw_pass_id");
extern u8 kn_vu1draw_context[] asm("kn_vu1draw_context");
// Runs the scene passes over the four draw lists (pass id in kn_vu1draw_pass_id).
void vu1draw_draw_all_passes(void) asm("_Z23vu1draw_draw_all_passesv");
void vu1draw_draw_all_passes(void) {
    draw_reset_bound_texture();  // set_global_3756_return
    to_109450_zero();  // to_109450_zero
    kn__Vif1__setDoubleBuffer(64);
    kn__VU1DrawContext__setVU1DrawDefaultEnv(kn_vu1draw_context);
    kn__VU1DrawContext__setFogcol(kn_vu1draw_context, (u64)kn_vu1draw_fog_color[0] | ((u64)kn_vu1draw_fog_color[1] << 8) | ((u64)kn_vu1draw_fog_color[2] << 16));
    kn__VU1DrawContext__flush(kn_vu1draw_context);
    if (kn_vu1draw_queue_head[0]) {
        kn_vu1draw_pass_id = 1;
        vu1draw_draw_model_list(kn_vu1draw_queue_head[0]);
        kn_vu1draw_pass_id = 2;
        vu1draw_draw_image_list(kn_vu1draw_queue_head[0]);
        register_static_buffer();
        kn__VU1DrawContext__setPacketForce(kn_vu1draw_context, 4, 0, 0, kn__VU1DrawContext__getTest(kn_vu1draw_context), 0, 0, 0);
    }
    if (kn_vu1draw_queue_head[1]) {
        kn_vu1draw_pass_id = 3;
        vu1draw_draw_model_list(kn_vu1draw_queue_head[1]);
        kn_vu1draw_pass_id = 4;
        vu1draw_draw_image_list(kn_vu1draw_queue_head[1]);
        register_static_buffer();
        kn__VU1DrawContext__setPacketForce(kn_vu1draw_context, 4, 0, 0, kn__VU1DrawContext__getTest(kn_vu1draw_context), 0, 0, 0);
    }
    kn_vu1draw_pass_id = 5;
    vu1draw_draw_model_list(kn_vu1draw_queue_head[2]);
    kn_vu1draw_pass_id = 6;
    vu1draw_run_list_callbacks(0);
    kn_vu1draw_pass_id = 7;
    vu1draw_draw_model_list(kn_vu1draw_queue_head[4]);
    kn_vu1draw_pass_id = 8;
    vu1draw_draw_image_list(kn_vu1draw_queue_head[2]);
    kn_vu1draw_pass_id = 10;
    vu1draw_flush_shadow_queue();
    kn_vu1draw_pass_id = 11;
    vu1draw_draw_image_list(kn_vu1draw_queue_head[4]);
    kn__VU1DrawContext__setSystemDefaultEnv(kn_vu1draw_context);
    kn_vu1draw_pass_id = 0;
    draw_buffers_reset();
}
}  // namespace n0010a618

// 0010a7d8 (from src/anon/batch_w2.cpp)
namespace n0010a7d8 {
// Batch w2: small leaf / wrapper functions.

struct Rgb8 { u8 r, g, b; };
extern Rgb8 kn_vu1draw_fog_color asm("kn_vu1draw_fog_color");
// Set the current RGB colour.
void kn__VU1Draw__setFogColor(u8 r, u8 g, u8 b) asm("kn__VU1Draw__setFogColor");
void kn__VU1Draw__setFogColor(u8 r, u8 g, u8 b) {  // store_triple_bytes
    u8* c = (u8*)&kn_vu1draw_fog_color;
    c[0] = r;
    c[1] = g;
    c[2] = b;
}
}  // namespace n0010a7d8

// 0010a800 (from src/anon/auto200_999.cpp)
namespace n0010a800 {
extern u8 kn_vu1draw_fog_color asm("kn_vu1draw_fog_color");
// Gets the fog colour (R, G, B).
void kn__VU1Draw__getFogColor(u8 *outR, u8 *outG, u8 *outB) asm("kn__VU1Draw__getFogColor");
void kn__VU1Draw__getFogColor(u8 *outR, u8 *outG, u8 *outB) {  // copy_global_3bytes
    u8 *p = &kn_vu1draw_fog_color;
    *outR = p[0];
    *outG = p[1];
    *outB = p[2];
}
}  // namespace n0010a800

// 0010a828 (from src/anon/batch_w217.cpp)
namespace n0010a828 {
extern f32 kn_vu1draw_fog_near asm("kn_vu1draw_fog_near"); extern f32 kn_vu1draw_fog_far asm("kn_vu1draw_fog_far"); extern f32 kn_vu1draw_fog_scale asm("kn_vu1draw_fog_scale"); extern f32 kn_vu1draw_fog_offset asm("kn_vu1draw_fog_offset");
// Sets the fog start and end distances and the fog scale used when drawing models.
void kn__VU1Draw__setFogRange(f32 a, f32 b) asm("kn__VU1Draw__setFogRange");
void kn__VU1Draw__setFogRange(f32 a, f32 b) {
    kn_vu1draw_fog_far = b;
    kn_vu1draw_fog_near = a;
    f32 d = b - a;
    kn_vu1draw_fog_scale = -255.0f / d;
    kn_vu1draw_fog_offset = 255.0f * b / d;
}
}  // namespace n0010a828

namespace n0010a888 {
extern f32 kn_vu1draw_fog_near asm("kn_vu1draw_fog_near");
extern f32 kn_vu1draw_fog_far asm("kn_vu1draw_fog_far");
void func_0010a888(f32* a, f32* b) asm("func_0010a888");
void func_0010a888(f32* a, f32* b) {  // never written before
    *a = kn_vu1draw_fog_near;
    *b = kn_vu1draw_fog_far;
}
}  // namespace n0010a888

// 0010a8a8 (from src/anon/tiny_auto80_queue.cpp)
namespace n0010a8a8 {
extern f32 D_00340ec8[] asm("D_00340ec8");
void kn__VU1Draw__setFogLimiter(f32 f12, f32 f13) asm("kn__VU1Draw__setFogLimiter");
void kn__VU1Draw__setFogLimiter(f32 f12, f32 f13) {  // store_global_float_pair
    D_00340ec8[0] = f12;
    D_00340ec8[1] = f13;
}
}  // namespace n0010a8a8

namespace n0010a8c0 {
extern f32 D_00340ec8[2] asm("D_00340ec8");
void func_0010a8c0(f32* a, f32* b) asm("func_0010a8c0");
void func_0010a8c0(f32* a, f32* b) {  // never written before
    *a = D_00340ec8[0];
    *b = D_00340ec8[1];
}
}  // namespace n0010a8c0

// 0010a8e0 (from src/anon/tiny_auto80_queue.cpp)
namespace n0010a8e0 {
extern f32 kn_vu1draw_fog_scale asm("kn_vu1draw_fog_scale");
extern f32 kn_vu1draw_fog_offset asm("kn_vu1draw_fog_offset");
extern f32 D_00340ec8[] asm("D_00340ec8");
// Gets the fog parameters (scale, offset and the two fog limits).
void kn__VU1Draw__getFogParam(f32* out) asm("kn__VU1Draw__getFogParam");
void kn__VU1Draw__getFogParam(f32* out) {
    out[0] = kn_vu1draw_fog_scale;
    out[1] = kn_vu1draw_fog_offset;
    out[2] = D_00340ec8[0];
    out[3] = D_00340ec8[1];
}
}  // namespace n0010a8e0

