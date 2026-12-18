/*
 * System overview: Dk::RectParamBase and the filled rectangle (0x14b150-0x14b518): the rectangle
 *   parameter constructor (both clones), its setters and getters, the filled rectangle constructor
 *   and its GS packet, and two UV helpers.
 * Classes: dk::RectParamBase (6), dk::RectBase (1).
 * Functions: dk::RectBase::createPacket, dk::RectParamBase::setWidthHeight,
 *   dk::RectParamBase::setZ, dk::RectParamBase::setXY, dk::RectParamBase::setAlpha,
 *   dk::RectParamBase::setColor, dk::RectParamBase::getXY, obj_init_fields_14b150,
 *   rectbase_ctor_default, rectbase_init_packet and 5 more.
 * Uses: dk::RectBase, dk_rect_param_base_vtable.
 */
#include "../common/types.h"

// dk::RectParamBase and the filled rectangle (0x14b150-0x14b518): the rectangle parameter
// constructor (both clones), its setters and getters, the filled rectangle constructor and its GS
// packet, and two UV helpers. The vtables (0x348698, 0x349b40) stay retail data. Each function
// keeps the declarations of the source it was matched in (namespace kN). The rest of the file:
// 0x14b518 (UV swap, matched as C, stays a separate function) and src/harata/libdk/rect.cpp.

// 14b150, 14b198: RectParamBase constructor (C1 and C2 clones; the second was never written)
namespace k0 {
struct Obj_0014b150 { u32 p; u16 h4; u16 h6; u16 h8; u16 h10; u32 w12; s8 b16, b17, b18, b19; };
extern u8 dk_rect_param_base_vtable asm("dk_rect_param_base_vtable");
// Rectangle parameter constructor: sets the vtable, size 512x416, colour (-128 in all
// four channels) and the enabled flag.
void obj_init_fields_14b150(u32 a0) asm("obj_init_fields_14b150");
void obj_init_fields_14b150(u32 a0) {  // obj_init_fields_14b150
    Obj_0014b150* s = (Obj_0014b150*)a0;
    s->h8 = 0;
    s->h10 = 0;
    s->p = (u32)&dk_rect_param_base_vtable;
    s->h4 = 512;
    s8 n = -128;
    u16 k = 416;
    u32 one = 1;
    s->b16 = n;
    s->h6 = k;
    s->w12 = one;
    s->b17 = n;
    s->b18 = n;
    s->b19 = n;
}
// Rectangle parameter constructor: sets the vtable, size 512x416, colour (-128 in all
// four channels) and the enabled flag.
void func_0014b198(Obj_0014b150* a0) asm("func_0014b198");
void func_0014b198(Obj_0014b150* a0) {
    Obj_0014b150* s = a0;
    s->h8 = 0;
    s->h10 = 0;
    s->p = (u32)&dk_rect_param_base_vtable;
    s->h4 = 512;
    s8 n = -128;
    u16 k = 416;
    u32 one = 1;
    s->b16 = n;
    s->h6 = k;
    s->w12 = one;
    s->b17 = n;
    s->b18 = n;
    s->b19 = n;
}
}  // namespace k0

// 14b1e0 .. 14b258: RectParamBase setters
namespace dk {
struct RectParamBaseLayout { char _pad0[8]; s16 x; s16 y; u32 z; };
class RectParamBase {
public:
    void setXY(s16 x, s16 y);
    void setZ(u32 v);
};
void RectParamBase::setXY(s16 x, s16 y) {
    reinterpret_cast<RectParamBaseLayout*>(this)->x = x;
    reinterpret_cast<RectParamBaseLayout*>(this)->y = y;
}
void RectParamBase::setZ(u32 v) { reinterpret_cast<RectParamBaseLayout*>(this)->z = v; }
}  // namespace dk

namespace k1 {
// Stores the 16-bit width and height of a rectangle parameter.
void func_0014b208(u32 a0, u32 a1, u32 a2, u32 a3) asm("_ZN2dk13RectParamBase14setWidthHeightEtt");
void func_0014b208(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3;
    r5 = (u32)(r5 & 0xffffu);
    r6 = (u32)(r6 & 0xffffu);
    *(u16*)((u32)r4 + (s32)(4)) = (u16)r5;
    *(u16*)((u32)r4 + (s32)(6)) = (u16)r6;
}

struct RectColor { u8 pad[16]; u8 r, g, b, a; };
void dk_RectParamBase_setColor(RectColor*, u8, u8, u8, u8) asm("_ZN2dk13RectParamBase8setColorEhhhh");
void dk_RectParamBase_setColor(RectColor* p, u8 r, u8 g, u8 b, u8 a) {
    p->r = r;
    p->g = g;
    p->b = b;
    p->a = a;
}

void func_0014b248(u32 a0, u32 a1, u32 a2, u32 a3) asm("_ZN2dk13RectParamBase8setAlphaEh");
void func_0014b248(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a2;
    (void)a3;
    u32 v = a1 & 0x00ffu;
    *(u8*)((u32)a0 + (19)) = (u8)v;
}

// Gets the X and Y of a rectangle parameter.
void dk__RectParamBase__getXY(u32 a0, u32 a1, u32 a2, u32 a3) asm("dk__RectParamBase__getXY");
void dk__RectParamBase__getXY(u32 a0, u32 a1, u32 a2, u32 a3) {  // copy_halfwords_8_10
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r14 = 0u, r15 = 0u;
    r14 = (u32)(*(u16*)((u32)r4 + (s32)(8)));
    *(u16*)((u32)r5 + (s32)(0)) = (u16)r14;
    r15 = (u32)(*(u16*)((u32)r4 + (s32)(10)));
    *(u16*)((u32)r6 + (s32)(0)) = (u16)r15;
}

// 14b270, 14b288 (never written before): width/height and alpha getters
void func_0014b270(k0::Obj_0014b150* a0, u16* w, u16* h) asm("func_0014b270");
void func_0014b270(k0::Obj_0014b150* a0, u16* w, u16* h) {
    *w = a0->h4;
    *h = a0->h6;
}

u8 func_0014b288(u32 a0) asm("func_0014b288");
u8 func_0014b288(u32 a0) { return ((k0::Obj_0014b150*)a0)->b19; }
}  // namespace k1

// 14b290, 14b2c8: filled rectangle constructor (C1, C2)
namespace k2 {
void obj_init_fields_14b150(void*) asm("obj_init_fields_14b150");
void rectbase_init_packet(void*) asm("rectbase_init_packet");
extern u8 D_00349b40[] asm("D_00349b40");
// Creates a rectangle draw object and builds its GS packet.
void dk__RectBase__createPacket(u32* self, u32, u32, u32) asm("_Z26dk__RectBase__createPacketjjjj");
void dk__RectBase__createPacket(u32* self, u32, u32, u32) {
    obj_init_fields_14b150(self);
    *self = (u32)D_00349b40;
    rectbase_init_packet(self);
}
// Builds a rectangle draw object with its GS packet.
void rectbase_ctor_default(u32* self) asm("rectbase_ctor_default");
void rectbase_ctor_default(u32* self) {
    obj_init_fields_14b150(self);
    *self = (u32)D_00349b40;
    rectbase_init_packet(self);
}
}  // namespace k2

// 14b300: the rectangle's GS packet
namespace k3 {
#define RGBAQ(r, g, b, a, q) ((u64)(r) | ((u64)(g) << 8) | ((u64)(b) << 16) | ((u64)(a) << 24) | ((u64)(q) << 32))
#define XYZ(x, y, z) ((u64)(x) | ((u64)(y) << 16) | ((u64)(z) << 32))
struct Rect14b { u8 pad0[4]; u16 w; u16 h; s16 x; s16 y; u8 pad1[4]; u8 r, g, b, a; u8 pad2[12]; u64 pk[26]; };
// Fills in the GS packet of a filled rectangle: GIF tag, colour and corner XYZ positions
// from its position, size and RGBA.
void rectbase_init_packet(Rect14b* p) asm("rectbase_init_packet");
void rectbase_init_packet(Rect14b* p) {
    p->pk[0] = 0x8000000000000001ULL;
    p->pk[1] = 0xEEEEEEEEULL;
    p->pk[2] = 0;
    p->pk[3] = 0x3f;
    p->pk[4] = 0x800d8;
    p->pk[5] = 0x4c;
    p->pk[6] = 0x31000070;
    p->pk[7] = 0x4e;
    p->pk[8] = 0;
    p->pk[9] = 6;
    p->pk[10] = 0x60;
    p->pk[11] = 0x14;
    p->pk[12] = 0x30000;
    p->pk[13] = 0x47;
    p->pk[14] = 0x44;
    p->pk[15] = 0x42;
    p->pk[16] = 5;
    p->pk[17] = 8;
    p->pk[18] = 0x6400000000008001ULL;
    p->pk[19] = 0x535310;
    p->pk[20] = 0x146;
    p->pk[21] = RGBAQ(p->r, p->g, p->b, p->a, 1);
    p->pk[22] = 0x80008;
    p->pk[23] = XYZ(p->x * 16 + 0x7000, p->y * 16 + 0x7300, 1);
    p->pk[24] = 0x80008;
    p->pk[25] = XYZ((p->x + p->w) * 16 + 0x7000, (p->y + p->h) * 16 + 0x7300, 1);
}
#undef RGBAQ
#undef XYZ
}  // namespace k3

// 14b468, 14b4b0: UV helpers
namespace k4 {
void func_0014b5e8(u32, u32, u64) asm("_ZN2dk8RectBase7setGsUVEyy");
void rectbase_set_uv_point(u32 a, u16 x, u16 y) asm("rectbase_set_uv_point");
void rectbase_set_uv_point(u32 a, u16 x, u16 y) {
    func_0014b5e8(a, 0x80008, (u64)(s32)(x * 16 + 8) | ((u64)(s32)(y * 16 + 8) << 16));
}
}  // namespace k4
namespace k5 {
void func_0014b5e8(u32, u64, u64) asm("_ZN2dk8RectBase7setGsUVEyy");
void rectbase_set_uv_rect(u32 a, u16 x0, u16 y0, u16 x1, u16 y1) asm("rectbase_set_uv_rect");
void rectbase_set_uv_rect(u32 a, u16 x0, u16 y0, u16 x1, u16 y1) {
    func_0014b5e8(a, (u64)(s32)(x0 * 16 + 8) | ((u64)(s32)(x1 * 16 + 8) << 16),
                     (u64)(s32)(y0 * 16 + 8) | ((u64)(s32)(y1 * 16 + 8) << 16));
}
}  // namespace k5

