/*
 * System overview: font cell drawing helpers (YS::FONT).
 * What it does in the game: font_put_cell24 writes the sprite packet for a 24x24 font cell (10 per
 *   row) at a position with the alpha from the colour; font_packet_setup adds the GS packet that
 *   sets up the font texture and blending; get_space_width returns the space width (2/3 or 1/3 of a
 *   field by region); GetSequence returns a font sequence.
 * Connections: YI::IMAGE and the other font files (unit_001aaa08.cpp, unit_001aaea8.cpp).
 */
// Linked unit 0x1ab598-0x1abad8 (YS file 0x1a8618-0x1abad8, part).
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../tozawa/menu_sound.hpp"

#ifndef QCOPY
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
#endif

// 001ab598 (from src/anon/batch_w3886.c)
namespace n001ab598 {
typedef union Pk598 { u64 d[2]; u32 w[4]; } Pk598;
typedef struct Ctx598 { u32 a; u32 b; union { Pk598* p; u64 q; }; } Ctx598;
extern volatile u64 D_0036d770 asm("D_0036d770");
s32 YS__FONT__is_clip(u32, s32, s32, s32, s32) asm("YS__FONT__is_clip");
// Writes the sprite packet for 24x24 font cell `idx` (10 cells per row) at `x`/`y`, grey with the
// alpha from the top byte of `col`. Returns 1 if drawn, 0 if clipped.
s32 font_put_cell24(u32 a0, Ctx598* c, s32 x, s32 y, u32 col, s32 idx) asm("font_put_cell24");
s32 font_put_cell24(u32 a0, Ctx598* c, s32 x, s32 y, u32 col, s32 idx) {
    s32 r;
    u32 cc;
    if (YS__FONT__is_clip(a0, x, y, 384, 384) != 0) {
        r = 0;
    } else {
        Pk598* volatile* pp = (Pk598* volatile*)&c->p;
        r = 1;
        y += 64;
        cc = col >> 24;
        s32 u = (idx % 10 * 24) << 4;
        s32 v = (idx / 10 * 24) << 4;
        (*pp)->d[0] = D_0036d770;
        (*pp)->d[1] = 6;
        c->p++;
        *(u32*)c->p = 128;
        (*pp)->w[1] = 128;
        c->p->w[2] = 128;
        c->p->w[3] = cc;
        c->p++;
        c->p->w[0] = u + 8;
        c->p->w[1] = v + 8;
        c->p->w[2] = 0;
        c->p->w[3] = 0;
        c->p++;
        c->p->w[0] = x;
        c->p->w[1] = y - 384;
        c->p->w[2] = 0;
        c->p->w[3] = 0x8000;
        c->p++;
        c->p->w[0] = u + 392;
        c->p->w[1] = v + 392;
        c->p->w[2] = 0;
        c->p->w[3] = 0;
        c->p++;
        c->p->w[0] = x + 384;
        c->p->w[1] = y;
        c->p->w[2] = 0;
        c->p->w[3] = 0;
        c->p++;
    }
    return r;
}
} // n001ab598

// 001ab750 (from src/anon/batch_wcx2.cpp)
namespace n001ab750 {
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));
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
void qwbuf_alloc(u8*, u32) asm("qwbuf_alloc");
u32 font_make_tex0(u8*, u32) asm("font_make_tex0");
void gif_packet_add_ad_regs(u8*, u32, u32, u32, u32, u32, u32, u32, s32, u64, s32, u64, s32, u64, u64) asm("gif_packet_add_ad_regs");
void func_001b80d8_b750(u8*) asm("gif_packet_close");
// Font draw setup: adds the GS packet that sets up the font texture and blending.
void font_packet_setup(u8* p, u8* q) asm("font_packet_setup");
void font_packet_setup(u8* p, u8* q) {
    qwbuf_alloc(q, 8);
    u32 r = font_make_tex0(p, 0);
    gif_packet_add_ad_regs(q, 1, 71, 0x3000d, 63, 0, 6, r, 20, 96, 22, 0x4007ff8001300000ull, 66, 68, 0xffff);
    func_001b80d8_b750(q);
}
} // n001ab750

// 001ab800 (from src/anon/tiny.cpp)
namespace n001ab800 {
extern u32 D_01c6cd20 asm("D_01c6cd20");
u32 func_001ab800(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_001ab800");
u32 func_001ab800(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)&D_01c6cd20;
}
} // n001ab800

// 001ab810 (from src/anon/tiny.cpp)
namespace n001ab810 {
u32 YS__FONT__GetSequence(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__FONT__GetSequence");
extern u8 ys_font_sequence asm("ys_font_sequence");
u32 YS__FONT__GetSequence(u32 a0, u32 a1, u32 a2, u32 a3) {                       
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)(*(u32*)((u32)&ys_font_sequence));
}
} // n001ab810

// 001ab820 (from src/anon/auto80_199_queue.cpp)
namespace n001ab820 {
struct FontV { u8 pad_0[0x10]; u8 f_10; };
// Returns the space width of a font: 2/3 of field f_10 in regions 1 and 8, otherwise 1/3.
u32 YS__FONT__get_space_width(u32 fontV) asm("YS__FONT__get_space_width");
u32 YS__FONT__get_space_width(u32 fontV) {
    s32 region = func_00105c30();
    if ((region == 1) || (region == 8)) {
        s32 t = (s32)(((u32)((FontV*)fontV)->f_10) << 1);
        return (u32)(t / 3);
    }
    return ((u32)((FontV*)fontV)->f_10) / 3;
}
} // n001ab820

// 001ab890: static init/destruct of the font table and the font image
namespace YS {
class FONT {
public:
    FONT(u32 id, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 j, u32 i);
    u32 a_, b_, c_, d_;
    u8 e_, f_, g_, h_;
    u32 j_, i_;
    u8* widths;
};
}
namespace YI {
class IMAGE {
public:
    IMAGE();
    ~IMAGE();
    u8 data[0x1a0];
};
}
YS::FONT D_01c6cc60[6] = {
    YS::FONT(0, 0, 9, 8, 18, 18, 18, 18, 6, 6),
    YS::FONT(1, 0, 9, 8, 18, 18, 18, 18, 6, 12),
    YS::FONT(2, 0, 9, 8, 18, 18, 18, 18, 6, 30),
    YS::FONT(3, 2048, 9, 9, 24, 24, 24, 24, 2, 6),
    YS::FONT(4, 2048, 9, 9, 24, 24, 24, 24, 2, 10),
    YS::FONT(5, 0, 9, 8, 18, 18, 18, 18, 6, 6),
};
YI::IMAGE D_01c6cd20;
