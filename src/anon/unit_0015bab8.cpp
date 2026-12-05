// Linked unit (extracted from the matched per-function sources).
#include "../common/types.h"
#include "../kn/fvector.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include <stdarg.h>

// ---- 0x0015bab8 (src/anon/batch_w94.cpp)
namespace n0015bab8 {
void func_0014b1e0(u8*, s32, s16) asm("func_0014b1e0");
void dk__RectScis__setScis(u8*, s32, s16, s32, s32) asm("dk__RectScis__setScis");
void dk__RadarRect__updateRect(u8* p) asm("dk__RadarRect__updateRect");
void dk__RadarRect__updateRect(u8* p) {
    func_0014b1e0(p + 624, 408, *(s16*)(p + 2932) + 8);
    func_0014b1e0(p + 880, 408, *(s16*)(p + 2932));
    func_0014b1e0(p + 1136, 408, *(s16*)(p + 2932) + 88);
    func_0014b1e0(p + 1392, 400, *(s16*)(p + 2932) + 8);
    func_0014b1e0(p + 1648, 488, *(s16*)(p + 2932) + 8);
    func_0014b1e0(p + 1904, 400, *(s16*)(p + 2932));
    func_0014b1e0(p + 2160, 488, *(s16*)(p + 2932));
    func_0014b1e0(p + 2416, 400, *(s16*)(p + 2932) + 88);
    func_0014b1e0(p + 2672, 488, *(s16*)(p + 2932) + 88);
    dk__RectScis__setScis(p, 400, *(s16*)(p + 2932), 96, 96);
}
}  // namespace n0015bab8

// ---- 0x0015bbc8 (src/anon/batch_w54.cpp)
namespace n0015bbc8 {
void dk__INFO_BASE__create(u8* p, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1) asm("dk__INFO_BASE__create");
void func_0015b7c0(void*, s32) asm("func_0015b7c0");
void dk__Radar__setImageSize(void*, s32) asm("dk__Radar__setImageSize");
void tim2_load_and_store_back(u32) asm("tim2_load_and_store_back");
void dk__Radar__init(u8* p, s32 a1) asm("dk__Radar__init");
void dk__Radar__init(u8* p, s32 a1) {
    dk__INFO_BASE__create(p, 18, 0, 5000, 0, 1);
    func_0015b7c0(p + 48, a1);
    dk__Radar__setImageSize(p, a1);
    tim2_load_and_store_back(*(u32*)(p + 2976));
    *(f32*)(p + 2992) = 1.0f;
    *(u8*)(p + 3024) = 1;
    *(u8*)(p + 3025) = 96;
}
}  // namespace n0015bbc8

// ---- 0x0015bc50 (src/anon/tiny_jal_wrappers_flex.cpp)
namespace n0015bc50 {
u32 dk__INFO_BASE__update(u32, u32, u32, u32) asm("dk__INFO_BASE__update");
u32 func_0015bc50(u32 a0, u32 a1, u32 a2, u32 a3) asm("_ZN2dk5Radar6updateEv");
u32 func_0015bc50(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r16 = r4;
    r2 = dk__INFO_BASE__update(r4, r5, r6, r7);
    r15 = *(u32*)((u32)r16 + (s32)(36));
    r15 = (u32)((s32)r15 + (16));
    *(u32*)((u32)r16 + (s32)(2980)) = r15;
    return r2;
}
}  // namespace n0015bc50

// ---- 0x0015bc80 (src/anon/sweep_0015bc80_nsa.cpp)
namespace n0015bc80 {
#define W1646_QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct W1646Vec {
    f32 x, y, z, w;
    W1646Vec() {}
    W1646Vec(const W1646Vec& o) { W1646_QCOPY(this, &o); }
    W1646Vec& operator=(const W1646Vec& o) { if (this != &o) W1646_QCOPY(this, &o); return *this; }
} __attribute__((aligned(16)));
struct W1646SprVt { void* fn[3]; };
struct W1646Spr {
    W1646SprVt* vt;
    u8 pad[0xfc];
};
struct W1646Map {
    W1646Spr gauge;
    u8 pad100[0x50];
    W1646Spr arrow;
    u8 pad250[0x20];
    W1646Spr frame;
    W1646Spr ringA[4];
    W1646Spr ringB[4];
    void* texsrc;
    s32 yoff;
};
struct W1646Hud {
    u8 pad00[0x30];
    W1646Map map;
    u8 padba8[8];
    f32 scale;
    f32 div;
    s32 w;
    s32 h;
    s32 x;
    s32 y;
    u32 scrW;
    u32 scrH;
    u8 enabled;
    u8 alpha;
};
extern u8 D_0034ac00 asm("D_0034ac00");
void func_0013edd0(W1646Spr*, f32) asm("func_0013edd0");
void func_0013ee28(W1646Spr*, u64) asm("func_0013ee28");
void dk__Ft4__drawPacket(W1646Spr*) asm("dk__Ft4__drawPacket");
void func_0014b1e0(W1646Spr*, s16, s16) asm("func_0014b1e0");
void func_0014b208(W1646Spr*, u16, u16) asm("func_0014b208");
void func_0014b220(W1646Spr*, u8, u8, u8, u8) asm("func_0014b220");
void func_0014b628(W1646Spr*, u64) asm("func_0014b628");
void dk__Rect__drawPacket(W1646Spr*) asm("dk__Rect__drawPacket");
void rectscis_draw_packet(W1646Spr*) asm("rectscis_draw_packet");
void dk__RadarRect__updateRect(W1646Map*) asm("dk__RadarRect__updateRect");
u64 dk__Tim2__loadImage(void*, s32, s32) asm("dk__Tim2__loadImage");
W1646Vec YS__OBJ__get_dir(void*) asm("YS__OBJ__get_dir");
void* func_0016b0d0(void) asm("func_0016b0d0");
W1646Vec* YS__OBJ__get_pos(void*) asm("YS__OBJ__get_pos");
s32 func_00191c88(void) asm("func_00191c88");
s32 YS__AREAINFO__IsShowNavimap(void) asm("YS__AREAINFO__IsShowNavimap");
s32 func_00242ae8(void) asm("func_00242ae8");
f32 func_002f8ad0(f32, f32) asm("func_002f8ad0");
void dk__Radar__draw(W1646Hud* o) asm("dk__Radar__draw");
void dk__Radar__draw(W1646Hud* o) {
    if (!o->enabled) return;
    if (func_00191c88()) return;
    void* pl = func_0016b0d0();
    if (!pl) return;
    if (!func_00242ae8()) return;
    if (!YS__AREAINFO__IsShowNavimap()) return;
    W1646Map* m = &o->map;
    dk__RadarRect__updateRect(m);
    func_0014b220(&o->map.frame, 0x80, 0x80, 0x80, o->alpha);
    u64 tex = dk__Tim2__loadImage(&D_0034ac00, 0x3500, 0x3520);
    dk__Rect__drawPacket(&o->map.frame);
    func_0014b628(&o->map.ringB[0], tex);
    for (s32 i = 0; i < 4; i++) {
        W1646Spr* a = &m->ringA[i];
        func_0014b220(a, 0x80, 0x80, 0x80, o->alpha);
        func_0014b628(a, tex);
        ((void (*)(W1646Spr*))a->vt->fn[2])(a);
        W1646Spr* b = &m->ringB[i];
        func_0014b220(b, 0x80, 0x80, 0x80, o->alpha);
        func_0014b628(b, tex);
        ((void (*)(W1646Spr*))b->vt->fn[2])(b);
    }
    W1646Spr* ar = &m->arrow;
    func_0014b628(&m->gauge, dk__Tim2__loadImage(m->texsrc, 0x2800, 0x34e0));
    func_0014b220(&m->gauge, 0x80, 0x80, 0x80, o->alpha);
    func_0014b220(ar, 0x80, 0x80, 0x80, o->alpha);
    u32 hw = o->scrW >> 1;
    u32 hh = o->scrH >> 1;
    s32 minX = 48 - hw;
    s32 maxX = hw - 48;
    s32 minY = 48 - hh;
    s32 maxY = hh - 48;
    W1646Vec pos = *YS__OBJ__get_pos(pl);
    s32 dx = 0;
    s32 dy = 0;
    s32 x = o->x - (s32)(pos.x / o->div * o->scale);
    s32 y = (s32)(pos.z / o->div * o->scale) + o->y;
    W1646Vec d;
    d = YS__OBJ__get_dir(pl);
    func_0013edd0(ar, func_002f8ad0(d.x, d.z));
    if (x < minX) {
        dx = minX - x;
        x = minX;
    } else if (maxX < x) {
        dx = maxX - x;
        x = maxX;
    }
    if (y < minY) {
        dy = minY - y;
        y = minY;
    } else if (maxY < y) {
        dy = maxY - y;
        y = maxY;
    }
    s32 py = m->yoff;
    func_0014b1e0(ar, dx + 0x1c0, py + dy + 0x30);
    f32 sc = o->scale;
    u16 w = (s32)((f32)o->w * sc);
    u16 h = (s32)((f32)o->h * sc);
    u16 cx = (u16)o->x + (w >> 1);
    u16 cy = (u16)o->y + (h >> 1);
    func_0014b208(&m->gauge, w, h);
    s16 px = x - cx + 0x1c0;
    py = m->yoff;
    func_0014b1e0(&m->gauge, px, py + y - cy + 0x30);
    rectscis_draw_packet(&m->gauge);
    func_0013ee28(ar, tex);
    dk__Ft4__drawPacket(ar);
}
}  // namespace n0015bc80

// ---- 0x0015c068 (src/anon/batch_w56.cpp)
namespace n0015c068 {
s32 dk__Tim2__getWidthHeight(void*, f32*, f32*, f32*, f32*, f32*, f32*) asm("dk__Tim2__getWidthHeight");
void dk__Radar__setImageSize(u8* p, void* a) asm("dk__Radar__setImageSize");
void dk__Radar__setImageSize(u8* p, void* a)
{
    u32 n = dk__Tim2__getWidthHeight(a, (f32*)(p + 3000), (f32*)(p + 3004), (f32*)(p + 3016), (f32*)(p + 3020), (f32*)(p + 3008), (f32*)(p + 3012));
    *(f32*)(p + 2996) = (f32)n * 100.0f * 0.001953125f;
}
}  // namespace n0015c068

// .rodata 0x36b3dc: a zero word between two files' constants (no code loads it)
extern "C" const s32 D_0036b3dc = 0;

// ---- 0x0015c0f8 (src/anon/batch_w68.cpp)
namespace n0015c0f8 {
struct Alloc1;
typedef void* (*AllocFn)(Alloc1*, u32, u32);
struct Alloc1 { AllocFn* vt; };
struct Holder1 { u32 f[5]; Alloc1* alloc; };
extern Holder1* dk_obj2d_heap asm("dk_obj2d_heap");
extern void* dk_radar_vtable asm("dk_radar_vtable");
extern void* D_0034ae80 asm("D_0034ae80");
extern s32 D_0034ece0 asm("D_0034ece0");
void func_0031daf0(void*) asm("func_0031daf0");
void* mapfile_get_radar_data(void*, s32) asm("mapfile_get_radar_data");
void dk__Radar__init(void*, void*) asm("dk__Radar__init");
void ctarget0_0015c0f8(void* p) asm("_Z17ctarget0_0015c0f8v");
void ctarget0_0015c0f8(void* p) asm("_Z17ctarget0_0015c0f8v");
void ctarget0_0015c0f8(void* p) {
    Alloc1* a = dk_obj2d_heap->alloc;
    u8* o = (u8*)a->vt[0](a, 3040, 0);
    *(u32*)(o + 12) = 0;
    *(void**)o = &dk_radar_vtable;
    func_0031daf0(o + 48);
    D_0034ae80 = o;
    s32 id = D_0034ece0;
    if (id == 99) return;
    void* r = mapfile_get_radar_data(p, id);
    if (r) dk__Radar__init(D_0034ae80, r);
}
}  // namespace n0015c0f8

// ---- 0x0015c1b0 (src/anon/tiny_auto80_queue.cpp)
namespace n0015c1b0 {
extern u8 D_0034ae80 asm("D_0034ae80");
void func_0015c1b0(void) asm("_Z16u_tail0_0015c1b0v");
void func_0015c1b0(void) {
    u32 s0 = (u32)&D_0034ae80;
    u32 t7 = *(u32*)((u32)s0 + (s32)(0));
    if (t7 != 0u) {
        u32 a0 = t7;
        u32 t6 = *(u32*)((u32)*(u32*)((u32)t7 + (s32)(0)) + (s32)(16));
        ((void(*)(u32))t6)(a0);
        *(u32*)((u32)s0 + (s32)(0)) = 0u;
    }
}
}  // namespace n0015c1b0

// ---- 0x0015c1f0 (src/anon/tiny_auto80_queue.cpp)
namespace n0015c1f0 {
void func_0015c1f0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z16u_tail0_0015c1f0v");
extern u32 D_0034ae80 asm("D_0034ae80");
void func_0015c1f0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r14 = D_0034ae80;
    r15 = (u32)((s32)0u + (1));
    if (r14 != 0u) {
        *(u8*)((u32)r14 + (s32)(3024)) = (u8)r15;
    }
}
}  // namespace n0015c1f0

// ---- 0x0015c210 (src/anon/tiny_auto80_queue.cpp)
namespace n0015c210 {
extern u8 D_0034ae80 asm("D_0034ae80");
extern u8 D_0034ae80 asm("D_0034ae80");
void func_0015c210(void) asm("_Z16u_tail0_0015c210v");
void func_0015c210(void) {
    u32 t7 = *(u32*)(u32)&D_0034ae80;
    if (t7 != 0u) {
        *(u8*)((u32)t7 + (s32)(3024)) = (u8)0u;
    }
}
}  // namespace n0015c210

// ---- 0x0015c228 (src/anon/batch_w1749_nsa.cpp)
namespace n0015c228 {
extern s32 D_0034af20 asm("D_0034af20");
extern u32 D_0034af24 asm("D_0034af24");
extern u64 D_0034af30 asm("D_0034af30");
void dk__ObjEntry__setup(s32* p) asm("dk__ObjEntry__setup");
void dk__ObjEntry__setup(s32* p)
{
    if (p == 0) {
        D_0034af24 = 0;
        D_0034af20 = 0;
        return;
    }
    D_0034af20 = (s32)p + p[0];
    D_0034af24 = (u32)p[1] / 104;
    D_0034af30 = 0;
}
}  // namespace n0015c228

// ---- 0x0015c280 (gap, written here)
namespace n0015c280 {
extern u32 D_0034af24 asm("D_0034af24");
extern "C" u32 func_0015c280(void) { return D_0034af24; }
}

// ---- 0x0015c290 (gap, written here)
namespace n0015c290 {
extern u32 D_0034af20 asm("D_0034af20");
extern "C" u32 func_0015c290(void) { return D_0034af20; }
}

// ---- 0x0015c2a0 (src/anon/batch_w1574.cpp)
namespace n0015c2a0 {
struct V4w1574 {
    f32 x, y, z, w;
    V4w1574() {}
    V4w1574(const V4w1574& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
} __attribute__((aligned(16)));
struct E15c { f32 m[9]; s32 off; s32 bit; s32 a2c; s32 a30; s32 a34; u8 pad[104-56]; };
struct Alloc15c { union { void* (**vt)(Alloc15c*, s32, void*); f32 f; }; };
extern s32 D_0034af28 asm("D_0034af28");
extern E15c* D_0034af20 asm("D_0034af20");
extern s32 D_0034af24 asm("D_0034af24");
union U15c { u64 v; f32 f; };
extern U15c D_0034af30 asm("D_0034af30");
extern Alloc15c* D_0034c738 asm("D_0034c738");
void dk__BgObj__ctor_b(void*, E15c*, s32, V4w1574, V4w1574, V4w1574, s32, s32, s32, s32, s32) asm("dk__BgObj__ctor_b");
void dk__ObjEntry__create(s32 base, u64 mask) asm("dk__ObjEntry__create");
void dk__ObjEntry__create(s32 base, u64 mask) {
    V4w1574 a, b, c;
    D_0034af28 = base;
    E15c* e = D_0034af20;
    c.w = 1.0f; b.w = 1.0f; a.w = 1.0f;
    s32 n = D_0034af24;
    s32 i = 0;
    if (n > 0) do {
        u64 bit = (u64)1 << e->bit;
        if (bit & mask) {
            D_0034af30.v |= bit;
            a.x = e->m[0]; a.y = e->m[1]; a.z = e->m[2];
            b.x = e->m[3]; b.y = e->m[4]; b.z = e->m[5];
            c.x = e->m[6]; c.y = e->m[7]; c.z = e->m[8];
            void* p = D_0034c738->vt[0](D_0034c738, 0x2f0, __builtin_return_address(0));
            dk__BgObj__ctor_b(p, e, base + e->off, a, b, c, i, e->a2c, e->a30, e->bit, e->a34);
        }
        i++; e++;
    } while (i < n);
}
}  // namespace n0015c2a0

// ---- 0x0015c450 (src/anon/batch_w34.cpp)
namespace n0015c450 {
void dk__BgObj__showGroup(u32) asm("dk__BgObj__showGroup");
void dk__ObjEntry__create(u32, u64) asm("dk__ObjEntry__create");
extern u64 D_0034af30 asm("D_0034af30");
extern u32 D_0034af28 asm("D_0034af28");
void dk__ObjEntry__show(u32 n) asm("dk__ObjEntry__show");
void dk__ObjEntry__show(u32 n) {  // flag_test_global
    if ((u8)((D_0034af30 >> n) & 1)) dk__BgObj__showGroup(n);
    else dk__ObjEntry__create(D_0034af28, 1ull << n);
}
}  // namespace n0015c450

// ---- 0x0015c4a0 (src/anon/tiny_wrappers_more.cpp)
namespace n0015c4a0 {
u32 dk__BgObj__hideGroup(u32, u32, u32, u32) asm("dk__BgObj__hideGroup");
u32 dk__ObjEntry__hide(u32 a0, u32 a1, u32 a2, u32 a3) asm("dk__ObjEntry__hide");
u32 dk__ObjEntry__hide(u32 a0, u32 a1, u32 a2, u32 a3) {
    return dk__BgObj__hideGroup(a0, a1, a2, a3);
}
}  // namespace n0015c4a0

// ---- 0x0015c4b8 (src/anon/tiny_auto80_queue.cpp)
namespace n0015c4b8 {
extern "C" u32 dbuf_set_clear_color(...) asm("dbuf_set_clear_color");
extern "C" u32 mapcolor_get_current_rgba(...) asm("mapcolor_get_current_rgba");
void mapcolor_apply_clear_color(void) asm("mapcolor_apply_clear_color");
void mapcolor_apply_clear_color(void) {
    struct {
        u8 b0;
        u8 b1;
        u8 b2;
        u8 b3;
    } sp;
    sp.b0 = (u8)0u;
    sp.b1 = (u8)0u;
    sp.b2 = (u8)0u;
    sp.b3 = (u8)0u;
    mapcolor_get_current_rgba((u32)&sp, (u32)&sp.b1, (u32)&sp.b2, (u32)&sp.b3);
    dbuf_set_clear_color((u32)sp.b0, (u32)sp.b1, (u32)sp.b2);
}
}  // namespace n0015c4b8

// ---- Fog state shared by 0x15c500..0x15ca40: three colour/fog sets (D_004f3650, D_004f36a8,
// D_004f3700) and the fog flag. The colour is a base class set through a free inline (pointer
// parameter); the draw calls are inline members called on the global object.
namespace nfog {
struct FogFlag { u8 on; };
struct Rgba { u8 r, g, b, a; };
struct Fog : Rgba {
    f32 near, far, min, max;
    void setRange(f32 n, f32 f, f32 lo, f32 hi) { near = n; far = f; min = lo; max = hi; }
    inline void apply();
    inline void update();
};
struct MapColor { Rgba base; Rgba table[16]; Fog fog; };
extern FogFlag D_00340eb0 asm("D_00340eb0");
extern MapColor D_004f3650 asm("D_004f3650");
extern MapColor D_004f36a8 asm("D_004f36a8");
extern MapColor D_004f3700 asm("D_004f3700");
void kn__VU1Draw__setFogLimiter(f32, f32) asm("kn__VU1Draw__setFogLimiter");
void kn__VU1Draw__setFogRange(f32, f32) asm("kn__VU1Draw__setFogRange");
void kn__VU1Draw__setFogColor(u8, u8, u8) asm("kn__VU1Draw__setFogColor");
void ryj__EFFECT__SetFogClamp(u8, u8) asm("ryj__EFFECT__SetFogClamp");
void ryj__EFFECT__SetFogRange(f32, f32) asm("ryj__EFFECT__SetFogRange");
void ryj__EFFECT__SetFogColor(u8, u8, u8) asm("ryj__EFFECT__SetFogColor");
static inline void SetRgba(Rgba* c, s32 r, s32 g, s32 b, s32 a) {
    c->r = r;
    c->g = g;
    c->b = b;
    c->a = a;
}
inline void Fog::apply() {
    kn__VU1Draw__setFogLimiter(min, max);
    kn__VU1Draw__setFogRange(near, far);
    kn__VU1Draw__setFogColor(r, g, b);
    ryj__EFFECT__SetFogClamp((s32)min, (s32)max);
    ryj__EFFECT__SetFogRange(near, far);
    ryj__EFFECT__SetFogColor(r, g, b);
}
s32 test_float12_zero_and_bits(Fog*) asm("test_float12_zero_and_bits");
inline void Fog::update() {
    if (!test_float12_zero_and_bits(this)) {
        kn__VU1Draw__setFogLimiter(min, max);
        kn__VU1Draw__setFogRange(near, far);
        kn__VU1Draw__setFogColor(r, g, b);
    }
    ryj__EFFECT__SetFogClamp((s32)min, (s32)max);
    ryj__EFFECT__SetFogRange(near, far);
    ryj__EFFECT__SetFogColor(r, g, b);
}
}  // namespace nfog

// ---- 0x0015c500 (src/anon/batch_w292.cpp)
namespace n0015c500 {
using namespace nfog;
void set_global_rgba(s32, s32, s32, s32) asm("set_global_rgba");
void mapcolor_apply_clear_color(void) asm("mapcolor_apply_clear_color");
void dk__MapColor__setOnColorTable(s32, s32, s32, s32, s32) asm("dk__MapColor__setOnColorTable");
void dk__MapColor__init(void) asm("dk__MapColor__init");
void dk__MapColor__init(void) {
    s32 i;
    set_global_rgba(0, 0, 0, 128);
    mapcolor_apply_clear_color();
    for (i = 0; i < 16; i++) dk__MapColor__setOnColorTable(i, 128, 128, 128, 128);
    D_004f3700.fog.setRange(1000.0f, 1000000.0f, 0.0f, 255.0f);
    SetRgba(&D_004f3700.fog, 128, 128, 128, 128);
    D_004f3700.fog.update();
    D_004f36a8 = D_004f3700;
    D_004f3650 = D_004f36a8;
}
}  // namespace n0015c500

// ---- 0x0015c6d0 (src/anon/batch_w287.cpp)
namespace n0015c6d0 {
using namespace nfog;
void mapcolor_apply_clear_color(void) asm("mapcolor_apply_clear_color");
void dk__MapColor__setup(MapColor* src) asm("dk__MapColor__setup");
void dk__MapColor__setup(MapColor* src) {
    D_004f36a8 = *src;
    D_004f3650 = D_004f36a8;
    D_004f3700 = *src;
    mapcolor_apply_clear_color();
    if (D_004f3700.fog.max == 0.0f) D_004f3700.fog.max = 255.0f;
    D_004f3700.fog.update();
}
}  // namespace n0015c6d0

// ---- 0x0015c880 (src/anon/batch_w3720.cpp)
namespace n0015c880 {
using namespace nfog;
void dk__MapColor__setFogFar(f32 far) asm("dk__MapColor__setFogFar");
void dk__MapColor__setFogFar(f32 far) {
    D_00340eb0.on = 1;
    D_004f3650.fog.setRange(0.0f, far, 0.0f, 255.0f);
    SetRgba(&D_004f3650.fog, 0, 0, 0, 128);
    D_004f3650.fog.apply();
}
}  // namespace n0015c880

// ---- 0x0015c958 (was whole asm, src/anon/asm_0015c958.s)
namespace n0015c958 {
using namespace nfog;
void dk__MapColor__setFog(s32 near, u8 r, u8 g, u8 b, s32 min, s32 max) asm("dk__MapColor__setFog");
void dk__MapColor__setFog(s32 near, u8 r, u8 g, u8 b, s32 min, s32 max) {
    D_00340eb0.on = 1;
    D_004f3650.fog.min = min;
    D_004f3650.fog.max = max;
    D_004f3650.fog.near = near;
    SetRgba(&D_004f3650.fog, r, g, b, 128);
    D_004f3650.fog.apply();
}
}  // namespace n0015c958

// ---- 0x0015ca40 (was whole asm, src/anon/asm_0015ca40.s)
// update() first asks test_float12_zero_and_bits whether to skip the setters.
namespace n0015ca40 {
using namespace nfog;
void dk__MapColor__setDefaultFog(u8 r, u8 g, u8 b, f32 near, f32 far, f32 min, f32 max) asm("dk__MapColor__setDefaultFog");
void dk__MapColor__setDefaultFog(u8 r, u8 g, u8 b, f32 near, f32 far, f32 min, f32 max) {
    D_004f36a8.fog.far = far;
    D_004f36a8.fog.near = near;
    D_004f36a8.fog.min = min;
    D_004f36a8.fog.max = max;
    SetRgba(&D_004f36a8.fog, r, g, b, 128);
    D_004f36a8.fog.update();
}
}  // namespace n0015ca40
