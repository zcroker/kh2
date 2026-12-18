/*
 * System overview: the radar (minimap), map colour and fog, and the map's background object list.
 * What it does in the game: dk::Radar loads the minimap image and draws it in the HUD with rings
 *   and the player arrow; dk::MapColor sets the screen clear colour, light colours and fog of the
 *   current area from its data; dk::ObjEntry creates the background objects chosen by a bit mask.
 * Main functions: dk_radar_create/enable/disable/destroy, dk::Radar::init, update, draw,
 *   setImageSize, dk::RadarRect::updateRect, dk::MapColor::init, setup, setFog, setFogFar,
 *   setDefaultFog, dk::ObjEntry::create.
 * Globals: dk_radar_instance, dk_radar_vtable, dk_map_color_current, dk_map_color_default,
 *   dk_bgobj_allocator.
 * Connections: dk::BgObj, dk::INFO_BASE (the HUD parts) and dbuf_set_clear_color.
 * Struct layouts: src/anon/unit_0015bab8_structs.hpp.
 */
// Linked unit (extracted from the matched per-function sources).
#include "../common/types.h"
#include "../kn/fvector.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "./unit_0015bab8_structs.hpp"
#include <stdarg.h>

// ---- 0x0015bab8 (src/anon/batch_w94.cpp)
namespace n0015bab8 {
void func_0014b1e0(u8*, s32, s16) asm("func_0014b1e0");
void dk__RectScis__setScis(u8*, s32, s16, s32, s32) asm("dk__RectScis__setScis");
// Places the radar frame, ring parts and gauge scissor at the radar's vertical offset.
void dk__RadarRect__updateRect(DkRadarMap* p) asm("dk__RadarRect__updateRect");
void dk__RadarRect__updateRect(DkRadarMap* p) {
    func_0014b1e0((u8*)&p->frame, 408, p->yoff_s16 + 8);
    func_0014b1e0((u8*)&p->ringA[0], 408, p->yoff_s16);
    func_0014b1e0((u8*)&p->ringA[1], 408, p->yoff_s16 + 88);
    func_0014b1e0((u8*)&p->ringA[2], 400, p->yoff_s16 + 8);
    func_0014b1e0((u8*)&p->ringA[3], 488, p->yoff_s16 + 8);
    func_0014b1e0((u8*)&p->ringB[0], 400, p->yoff_s16);
    func_0014b1e0((u8*)&p->ringB[1], 488, p->yoff_s16);
    func_0014b1e0((u8*)&p->ringB[2], 400, p->yoff_s16 + 88);
    func_0014b1e0((u8*)&p->ringB[3], 488, p->yoff_s16 + 88);
    dk__RectScis__setScis((u8*)&p->gauge, 400, p->yoff_s16, 96, 96);
}
}  // namespace n0015bab8

// ---- 0x0015bbc8 (src/anon/batch_w54.cpp)
namespace n0015bbc8 {
void dk__INFO_BASE__create(u8* p, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1) asm("dk__INFO_BASE__create");
void func_0015b7c0(void*, s32) asm("func_0015b7c0");
void dk__Radar__setImageSize(void*, s32) asm("dk__Radar__setImageSize");
void tim2_load_and_store_back(u32) asm("tim2_load_and_store_back");
// Radar (minimap) setup: loads its map image and sets the scale, alpha and on state.
void dk__Radar__init(u8* p, s32 a1) asm("dk__Radar__init");
void dk__Radar__init(u8* p, s32 a1) {
    dk__INFO_BASE__create(p, 18, 0, 5000, 0, 1);
    func_0015b7c0(&((DkRadar*)p)->map, a1);
    dk__Radar__setImageSize(p, a1);
    tim2_load_and_store_back((u32)((DkRadar*)p)->map.texsrc);
    ((DkRadar*)p)->scale = 1.0f;
    ((DkRadar*)p)->enabled = 1;
    ((DkRadar*)p)->alpha = 96;
}
}  // namespace n0015bbc8

// ---- 0x0015bc50 (src/anon/tiny_jal_wrappers_flex.cpp)
namespace n0015bc50 {
u32 dk__INFO_BASE__update(u32, u32, u32, u32) asm("dk__INFO_BASE__update");
// Radar: runs the base info update, then places the map part 16 units below the base
// position.
u32 func_0015bc50(u32 a0, u32 a1, u32 a2, u32 a3) asm("_ZN2dk5Radar6updateEv");
u32 func_0015bc50(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r16 = r4;
    r2 = dk__INFO_BASE__update(r4, r5, r6, r7);
    r15 = ((DkRadar*)r16)->base.pos_y;
    r15 = (u32)((s32)r15 + (16));
    ((DkRadar*)r16)->map.yoff = r15;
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
typedef DkRadarSprVt W1646SprVt;
typedef DkRadarSpr W1646Spr;
typedef DkRadarMap W1646Map;
typedef DkRadar W1646Hud;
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
s32 YS__STATUS__is_radar_off(void) asm("YS__STATUS__is_radar_off");
s32 YS__AREAINFO__IsShowNavimap(void) asm("YS__AREAINFO__IsShowNavimap");
s32 func_00242ae8(void) asm("func_00242ae8");
f32 func_002f8ad0(f32, f32) asm("func_002f8ad0");
// Draws the radar (mini map) in the HUD: map image, rings, player arrow
// turned by the player's direction, and the gauge, unless the radar is off.
void dk__Radar__draw(W1646Hud* o) asm("dk__Radar__draw");
void dk__Radar__draw(W1646Hud* o) {
    if (!o->enabled) return;
    if (YS__STATUS__is_radar_off()) return;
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
// Sets the radar image size and its scale.
void dk__Radar__setImageSize(u8* p, void* a) asm("dk__Radar__setImageSize");
void dk__Radar__setImageSize(u8* p, void* a)
{
    u32 n = dk__Tim2__getWidthHeight(a, (f32*)&((DkRadar*)p)->w, (f32*)&((DkRadar*)p)->h, (f32*)&((DkRadar*)p)->scrW, (f32*)&((DkRadar*)p)->scrH, (f32*)&((DkRadar*)p)->x, (f32*)&((DkRadar*)p)->y);
    ((DkRadar*)p)->div = (f32)n * 100.0f * 0.001953125f;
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
extern void* dk_radar_instance asm("dk_radar_instance");
extern s32 D_0034ece0 asm("D_0034ece0");
void dk__RadarMap__ctor(void*) asm("dk__RadarMap__ctor");
void* mapfile_get_radar_data(void*, s32) asm("mapfile_get_radar_data");
void dk__Radar__init(void*, void*) asm("dk__Radar__init");
void dk_radar_create(void* p) asm("_Z15dk_radar_createv");
// Creates the radar (mini map) object and loads the radar data of the current map.
void dk_radar_create(void* p) asm("_Z15dk_radar_createv");
void dk_radar_create(void* p) {
    Alloc1* a = dk_obj2d_heap->alloc;
    u8* o = (u8*)a->vt[0](a, 3040, 0);
    ((DkRadar*)o)->base.field_c = 0;
    ((DkRadar*)o)->base.vtbl = &dk_radar_vtable;
    dk__RadarMap__ctor(&((DkRadar*)o)->map);
    dk_radar_instance = o;
    s32 id = D_0034ece0;
    if (id == 99) return;
    void* r = mapfile_get_radar_data(p, id);
    if (r) dk__Radar__init(dk_radar_instance, r);
}
}  // namespace n0015c0f8

// ---- 0x0015c1b0 (src/anon/tiny_auto80_queue.cpp)
namespace n0015c1b0 {
extern u8 dk_radar_instance asm("dk_radar_instance");
// Destroys the radar (minimap) object if there is one.
void dk_radar_destroy(void) asm("_Z16dk_radar_destroyv");
void dk_radar_destroy(void) {
    u32 s0 = (u32)&dk_radar_instance;
    u32 radar = *(u32*)((u32)s0 + (s32)(0));
    if (radar != 0u) {
        u32 a0 = radar;
        u32 t6 = ((u32*)((DkRadar*)radar)->base.vtbl)[4];
        ((void(*)(u32))t6)(a0);
        *(u32*)((u32)s0 + (s32)(0)) = 0u;
    }
}
}  // namespace n0015c1b0

// ---- 0x0015c1f0 (src/anon/tiny_auto80_queue.cpp)
namespace n0015c1f0 {
void dk_radar_enable(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z15dk_radar_enablev");
extern u32 dk_radar_instance asm("dk_radar_instance");
// Turns the radar (minimap) on.
void dk_radar_enable(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r14 = dk_radar_instance;
    r15 = (u32)((s32)0u + (1));
    if (r14 != 0u) {
        ((DkRadar*)r14)->enabled = (u8)r15;
    }
}
}  // namespace n0015c1f0

// ---- 0x0015c210 (src/anon/tiny_auto80_queue.cpp)
namespace n0015c210 {
extern u8 dk_radar_instance asm("dk_radar_instance");
extern u8 dk_radar_instance asm("dk_radar_instance");
// Turns off the radar, if it exists.
void dk_radar_disable(void) asm("_Z16dk_radar_disablev");
void dk_radar_disable(void) {
    u32 radar = *(u32*)(u32)&dk_radar_instance;
    if (radar != 0u) {
        ((DkRadar*)radar)->enabled = (u8)0u;
    }
}
}  // namespace n0015c210

// ---- 0x0015c228 (src/anon/batch_w1749_nsa.cpp)
namespace n0015c228 {
extern s32 dk_objentry_table asm("dk_objentry_table");
extern u32 dk_objentry_count asm("dk_objentry_count");
extern u64 dk_objentry_created_bits asm("dk_objentry_created_bits");
// Sets up the object entry table from loaded data (104-byte entries), or clears it.
void dk__ObjEntry__setup(s32* p) asm("dk__ObjEntry__setup");
void dk__ObjEntry__setup(s32* p)
{
    if (p == 0) {
        dk_objentry_count = 0;
        dk_objentry_table = 0;
        return;
    }
    dk_objentry_table = (s32)p + p[0];
    dk_objentry_count = (u32)p[1] / 104;
    dk_objentry_created_bits = 0;
}
}  // namespace n0015c228

// ---- 0x0015c280 (gap, written here)
namespace n0015c280 {
extern u32 dk_objentry_count asm("dk_objentry_count");
extern "C" u32 func_0015c280(void) { return dk_objentry_count; }
}

// ---- 0x0015c290 (gap, written here)
namespace n0015c290 {
extern u32 dk_objentry_table asm("dk_objentry_table");
extern "C" u32 func_0015c290(void) { return dk_objentry_table; }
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
extern s32 dk_objentry_base asm("dk_objentry_base");
extern E15c* dk_objentry_table asm("dk_objentry_table");
extern s32 dk_objentry_count asm("dk_objentry_count");
union U15c { u64 v; f32 f; };
extern U15c dk_objentry_created_bits asm("dk_objentry_created_bits");
extern Alloc15c* dk_bgobj_allocator asm("dk_bgobj_allocator");
void dk__BgObj__ctor_b(void*, E15c*, s32, V4w1574, V4w1574, V4w1574, s32, s32, s32, s32, s32) asm("dk__BgObj__ctor_b");
// Creates the map's background objects whose bit is set in `mask`: for each entry builds
// a BG object with its matrix rows and data at `base` plus its offset, and records its
// bit.
void dk__ObjEntry__create(s32 base, u64 mask) asm("dk__ObjEntry__create");
void dk__ObjEntry__create(s32 base, u64 mask) {
    V4w1574 a, b, c;
    dk_objentry_base = base;
    E15c* e = dk_objentry_table;
    c.w = 1.0f; b.w = 1.0f; a.w = 1.0f;
    s32 n = dk_objentry_count;
    s32 i = 0;
    if (n > 0) do {
        u64 bit = (u64)1 << e->bit;
        if (bit & mask) {
            dk_objentry_created_bits.v |= bit;
            a.x = e->m[0]; a.y = e->m[1]; a.z = e->m[2];
            b.x = e->m[3]; b.y = e->m[4]; b.z = e->m[5];
            c.x = e->m[6]; c.y = e->m[7]; c.z = e->m[8];
            void* p = dk_bgobj_allocator->vt[0](dk_bgobj_allocator, 0x2f0, __builtin_return_address(0));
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
extern u64 dk_objentry_created_bits asm("dk_objentry_created_bits");
extern u32 dk_objentry_base asm("dk_objentry_base");
void dk__ObjEntry__show(u32 n) asm("dk__ObjEntry__show");
void dk__ObjEntry__show(u32 n) {  // flag_test_global
    if ((u8)((dk_objentry_created_bits >> n) & 1)) dk__BgObj__showGroup(n);
    else dk__ObjEntry__create(dk_objentry_base, 1ull << n);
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
// Sets the screen clear colour from the current map colour.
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

// ---- Fog state shared by 0x15c500..0x15ca40: three colour/fog sets (dk_map_color_current, dk_map_color_default,
// dk_map_color_loaded) and the fog flag. The colour is a base class set through a free inline (pointer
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
extern MapColor dk_map_color_current asm("dk_map_color_current");
extern MapColor dk_map_color_default asm("dk_map_color_default");
extern MapColor dk_map_color_loaded asm("dk_map_color_loaded");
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
// Resets the map colors: black clear color, neutral light color table and the default
// fog range.
void dk__MapColor__init(void) asm("dk__MapColor__init");
void dk__MapColor__init(void) {
    s32 i;
    set_global_rgba(0, 0, 0, 128);
    mapcolor_apply_clear_color();
    for (i = 0; i < 16; i++) dk__MapColor__setOnColorTable(i, 128, 128, 128, 128);
    dk_map_color_loaded.fog.setRange(1000.0f, 1000000.0f, 0.0f, 255.0f);
    SetRgba(&dk_map_color_loaded.fog, 128, 128, 128, 128);
    dk_map_color_loaded.fog.update();
    dk_map_color_default = dk_map_color_loaded;
    dk_map_color_current = dk_map_color_default;
}
}  // namespace n0015c500

// ---- 0x0015c6d0 (src/anon/batch_w287.cpp)
namespace n0015c6d0 {
using namespace nfog;
void mapcolor_apply_clear_color(void) asm("mapcolor_apply_clear_color");
// Sets up the area's map colour and fog from data and applies them.
void dk__MapColor__setup(MapColor* src) asm("dk__MapColor__setup");
void dk__MapColor__setup(MapColor* src) {
    dk_map_color_default = *src;
    dk_map_color_current = dk_map_color_default;
    dk_map_color_loaded = *src;
    mapcolor_apply_clear_color();
    if (dk_map_color_loaded.fog.max == 0.0f) dk_map_color_loaded.fog.max = 255.0f;
    dk_map_color_loaded.fog.update();
}
}  // namespace n0015c6d0

// ---- 0x0015c880 (src/anon/batch_w3720.cpp)
namespace n0015c880 {
using namespace nfog;
// Sets the fog far distance, black colour and turns fog on.
void dk__MapColor__setFogFar(f32 far) asm("dk__MapColor__setFogFar");
void dk__MapColor__setFogFar(f32 far) {
    D_00340eb0.on = 1;
    dk_map_color_current.fog.setRange(0.0f, far, 0.0f, 255.0f);
    SetRgba(&dk_map_color_current.fog, 0, 0, 0, 128);
    dk_map_color_current.fog.apply();
}
}  // namespace n0015c880

// ---- 0x0015c958 (was whole asm, src/anon/asm_0015c958.s)
namespace n0015c958 {
using namespace nfog;
// Turns fog on with a colour and distances.
void dk__MapColor__setFog(s32 near, u8 r, u8 g, u8 b, s32 min, s32 max) asm("dk__MapColor__setFog");
void dk__MapColor__setFog(s32 near, u8 r, u8 g, u8 b, s32 min, s32 max) {
    D_00340eb0.on = 1;
    dk_map_color_current.fog.min = min;
    dk_map_color_current.fog.max = max;
    dk_map_color_current.fog.near = near;
    SetRgba(&dk_map_color_current.fog, r, g, b, 128);
    dk_map_color_current.fog.apply();
}
}  // namespace n0015c958

// ---- 0x0015ca40 (was whole asm, src/anon/asm_0015ca40.s)
// update() first asks test_float12_zero_and_bits whether to skip the setters.
namespace n0015ca40 {
using namespace nfog;
// Sets the default map fog colour and distances.
void dk__MapColor__setDefaultFog(u8 r, u8 g, u8 b, f32 near, f32 far, f32 min, f32 max) asm("dk__MapColor__setDefaultFog");
void dk__MapColor__setDefaultFog(u8 r, u8 g, u8 b, f32 near, f32 far, f32 min, f32 max) {
    dk_map_color_default.fog.far = far;
    dk_map_color_default.fog.near = near;
    dk_map_color_default.fog.min = min;
    dk_map_color_default.fog.max = max;
    SetRgba(&dk_map_color_default.fog, r, g, b, 128);
    dk_map_color_default.fog.update();
}
}  // namespace n0015ca40
