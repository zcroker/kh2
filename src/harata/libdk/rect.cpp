#include "../../common/types.h"

// dk::RectBase GS register setters (0x14b5e0-0x14b638), the end of the rectangle file. The start
// of the file is src/anon/unit_0014b150.cpp; 0x14b518 between them stays a separate function.

// 14b5e0 .. 14b638: RectBase GS register setters
namespace dk {
// The GS register words of a dk::RectBase, as written by the setters below.
struct RectBaseLayout {
    u8 pad_0x0[0x40];
    u64 gs_frame;       // 0x40
    u8 pad_0x48[0x8];
    u64 gs_zbuf;        // 0x50
    u8 pad_0x58[0x8];
    u64 gs_tex0;        // 0x60
    u8 pad_0x68[0x8];
    u64 gs_tex1;        // 0x70
    u8 pad_0x78[0x8];
    u64 gs_test;        // 0x80
    u8 pad_0x88[0x8];
    u64 gs_alpha;       // 0x90
    u8 pad_0x98[0x28];
    u64 gs_prim;        // 0xc0
    u8 pad_0xc8[0x8];
    u64 gs_uv_d0;       // 0xd0 setGsUV first value
    u64 gs_uv_d8;       // 0xd8 func_0014b5f8 first value
    u64 gs_uv_e0;       // 0xe0 setGsUV second value
    u64 gs_uv_e8;       // 0xe8 func_0014b5f8 second value
};
#define RECT_CHECK(f, off) typedef char check_RectBaseLayout_##f[(((u32)&((RectBaseLayout*)0)->f) == (off)) ? 1 : -1]
RECT_CHECK(gs_frame, 0x40);
RECT_CHECK(gs_zbuf, 0x50);
RECT_CHECK(gs_tex0, 0x60);
RECT_CHECK(gs_tex1, 0x70);
RECT_CHECK(gs_test, 0x80);
RECT_CHECK(gs_alpha, 0x90);
RECT_CHECK(gs_prim, 0xc0);
RECT_CHECK(gs_uv_d0, 0xd0);
RECT_CHECK(gs_uv_e8, 0xe8);
class RectBase {
public:
    void setGsPrim(u64 v);
    void setGsUV(u64 a0, u64 a1);
    void setGsFrame(u64 v);
    void setGsZbuf(u64 v);
    void setGsTest(u64 v);
    void setGsAlpha(u64 v);
    void setGsTex0(u64 v);
    void setGsTex1(u64 v);
};
void RectBase::setGsPrim(u64 prim) { reinterpret_cast<RectBaseLayout*>(this)->gs_prim = prim; }
void RectBase::setGsUV(u64 uv0, u64 uv1) {
    reinterpret_cast<RectBaseLayout*>(this)->gs_uv_d0 = uv0;
    reinterpret_cast<RectBaseLayout*>(this)->gs_uv_e0 = uv1;
}
// 14b5f8 (never written before): the second UV register pair
void func_0014b5f8(u8* p, u64 uv0, u64 uv1) asm("func_0014b5f8");
void func_0014b5f8(u8* p, u64 uv0, u64 uv1) {
    ((RectBaseLayout*)p)->gs_uv_d8 = uv0;
    ((RectBaseLayout*)p)->gs_uv_e8 = uv1;
}
void RectBase::setGsFrame(u64 frame) { reinterpret_cast<RectBaseLayout*>(this)->gs_frame = frame; }
void RectBase::setGsZbuf(u64 zbuf) { reinterpret_cast<RectBaseLayout*>(this)->gs_zbuf = zbuf; }
void RectBase::setGsTest(u64 test) { reinterpret_cast<RectBaseLayout*>(this)->gs_test = test; }
void RectBase::setGsAlpha(u64 alpha) { reinterpret_cast<RectBaseLayout*>(this)->gs_alpha = alpha; }
void RectBase::setGsTex0(u64 tex0) { reinterpret_cast<RectBaseLayout*>(this)->gs_tex0 = tex0; }
void RectBase::setGsTex1(u64 tex1) { reinterpret_cast<RectBaseLayout*>(this)->gs_tex1 = tex1; }
}  // namespace dk
