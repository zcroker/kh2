/*
 * System overview: the level map (first part of the file).
 * What it does in the game: loads and unloads the map model of an area, shows and hides map
 * groups (parts of the level that appear or disappear), map animation speed and the colour/fog
 * tint.
 * Main class: dk::Map.
 * Key functions: create/destroy, getModelObj, getPax/isPaxExist (the map's particle effects),
 * setVisibleGroup/setHideGroup, setAnimationSpeedRatio, setColor.
 * Connections: dk::MapFile holds the loaded file; dk::Octree for map drawing and collision;
 * dk::BgObj (bgobj.cpp) and dk::Sky for background objects; kn::VU1Draw / kn::ModelObj (naka
 * engine) draw it. The rest of the file (effects, the PAX itself and the static init) is
 * map_effect.cpp.
 */
#include "map.hpp"
#include "mapfile.hpp"

// dk::Map, first part (0x15eba8-0x15efa0): map load/unload, visible groups, the PAX getters and the
// animation speed, then the colour/fog tint setter (0x15efa0). The rest of the file (effects, the
// PAX itself and the static init) is map_effect.cpp.

namespace ryj { class PAX; }
extern ryj::PAX dk_map_pax asm("dk_map_pax");
extern u8 dk_map_pax_exist asm("dk_map_pax_exist");  // the PAX holds the map's effects
extern u64 dk_map_group_mask asm("dk_map_group_mask");  // visible groups, one bit each

// lq/sq 128-bit copy and VU0 vf0 store (hand-written VU idioms)
#define QCOPY_15eba8(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct V15eba8 {
    f32 x, y, z, w;
    V15eba8() {}
    V15eba8(const V15eba8& o) { QCOPY_15eba8(this, &o); }
    void Set15eba8(const V15eba8& o) { QCOPY_15eba8(this, &o); }
} __attribute__((aligned(16)));
static inline void Unit15eba8(V15eba8* v) { asm volatile("sqc2 $vf0, 0(%0)" : : "r"(v) : "memory"); }
struct A15eba8;
struct AV15eba8 { void* (*alloc)(A15eba8*, u32, void*); };
struct A15eba8 { AV15eba8* vt; };

extern "C" {
extern A15eba8* dk_bgobj_allocator;
void dk__Map__changeColorEnable();
void dk__BgObj__init(u8*, u8*);
void dk__Octree__create(u8*, u8*, u8, u64);
void dk__Sky__Sky(void*, s32, V15eba8*, V15eba8*, V15eba8*, s32, s32);
void dk__ObjEntry__create(s32, u64);
u32 dk__MapFile__getPaxAddress(u8*) asm("_ZN2dk7MapFile13getPaxAddressEv");
void ryj__PAX__init(void*, u32) asm("_Z14ryj__PAX__initjjjj");
void ryj__PAX__start_group(void*, s32, s32, s32, s32, s32);
s32 func_001de568(void*) asm("_ZN3ryj3PAX11ThisIsValidEPS0_");
void ryj__PAX__ensure(void*);
void dk__Octree__destroy(void);
void dk__Octree__disableGroup(void);
void pointlight_set_flag_by_id(u8);
void dk__ObjEntry__hide(u32);
void ryj__PAX__kill_group(void*, u32);
void dk__Octree__enableGroup(u32);
void pointlight_clear_flag_by_id(u8);
void dk__ObjEntry__show(u32);
u32 dk_octree_get_model_obj(u32);
void kn__ModelObj__setAnimationSpeedRatio(u32, u32, u32, u32, f32) asm("_Z36kn__ModelObj__setAnimationSpeedRatiojjjj");
void dk__BgObj__setAnimationSpeedRatioAll(u32, f32);

// Creates the map for an area: enables colour changes, initialises background
// objects, builds the octree and sky, creates the object entry table and starts
// the map's PAX effect groups.
void dk__Map__create(u8* o, u8* x, u8 flag, u64 mask)
{
    dk__Map__changeColorEnable();
    dk_map_group_mask = mask;
    dk__BgObj__init(x, o);
    dk__Octree__create(o, x, flag, mask);
    V15eba8 a, b, c;
    Unit15eba8(&a);
    Unit15eba8(&b);
    c.x = 1.0f; c.y = 1.0f; c.z = 1.0f; c.w = 1.0f;
    s32 n0 = ((dk::MapFile*)o)->nSk0;
    s32 made = 0;
    if (n0 == 1) {
        void* p = dk_bgobj_allocator->vt->alloc(dk_bgobj_allocator, 752, __builtin_return_address(0));
        V15eba8 ta(a), tb(b), tc(c);
        dk__Sky__Sky(p, 0, &ta, &tb, &tc, 0, 0);
        made = 1;
    }
    s32 n1 = ((dk::MapFile*)o)->nSk1;
    if (n1 == 1) {
        void* p = dk_bgobj_allocator->vt->alloc(dk_bgobj_allocator, 752, __builtin_return_address(0));
        V15eba8 tc, tb, ta;
        ta.Set15eba8(a); tb.Set15eba8(b); tc.Set15eba8(c);
        dk__Sky__Sky(p, made, &ta, &tb, &tc, made, 1);
    }
    dk__ObjEntry__create(n0 + n1, mask);
    dk_map_pax_exist = 0;
    if (dk__MapFile__getPaxAddress(o)) {
        ryj__PAX__init(&dk_map_pax, dk__MapFile__getPaxAddress(o));
        dk_map_pax_exist = 1;
        u64 one = 1;
        for (s32 i = 0; i < 64; i++) {
            if (mask & (one << i)) ryj__PAX__start_group(&dk_map_pax, i, 1, 2, 0, 0);
        }
    }
}

// Destroys the map: its effect, octree and other parts.
void dk__Map__destroy(void)
{
    if (dk_map_pax_exist == 1) {
        if (func_001de568(&dk_map_pax)) ryj__PAX__ensure(&dk_map_pax);
    }
    dk_map_pax_exist = 0;
    dk__Octree__destroy();
}
}

namespace dk {

// Clear the group's bit in the visible-group mask and refresh.
void Map::setHideGroup(u32 g)
{
    dk_map_group_mask = ~(1ULL << g) & dk_map_group_mask;
    dk__Octree__disableGroup();
    pointlight_set_flag_by_id(g);
    dk__ObjEntry__hide(g);
    if (dk_map_pax_exist == 1) ryj__PAX__kill_group(&dk_map_pax, g);
}

// Shows map group g: its octree part, point lights and objects.
void Map::setVisibleGroup(u32 g)
{
    dk_map_group_mask = (1ULL << g) | dk_map_group_mask;
    dk__Octree__enableGroup(g);
    pointlight_clear_flag_by_id(g);
    dk__ObjEntry__show(g);
    if (dk_map_pax_exist == 1) ryj__PAX__start_group(&dk_map_pax, g, 1, 2, 0, 0);
}

u32 Map::isPaxExist() { return dk_map_pax_exist; }

void* Map::getPax() { return &dk_map_pax; }

}  // namespace dk

extern "C" {
u32 dk__Map__getModelObj(u32 type) { return dk_octree_get_model_obj(type); }
}

namespace dk {
// Sets the animation speed of the map and of all background objects.
void Map::setAnimationSpeedRatio(kn::AnimationWork::TYPE type, f32 r)
{
    kn__ModelObj__setAnimationSpeedRatio(dk_octree_get_model_obj(type), type, 0, 0, r);
    dk__BgObj__setAnimationSpeedRatioAll(type, r);
}
}  // namespace dk

// ---- 0x0015efa0 (was whole asm, src/anon/batch_w3876.s): tint the map. The ambient colour and the
// fog colour are multiplied by (r, g, b) / 128, then the models, the background objects and the
// map's effects get the tint. The colour and the fog share the base struct Rgba (as in the fog
// functions at 0x15c500-0x15ca40): the fog's r store and the local colour's a store are then
// different fields of one type and do not depend on each other.
namespace n0015efa0 {
struct Rgba { u8 r, g, b, a; };
struct Fog : Rgba {
    f32 near, far, min, max;
    inline void update();
};
s32 dk__Map__isChangeColorDisable(void) asm("dk__Map__isChangeColorDisable");
void mapcolor_get_saved_rgba(u8*, u8*, u8*, u8*) asm("mapcolor_get_saved_rgba");
void set_global_rgba(u8, u8, u8, u8) asm("set_global_rgba");
void mapcolor_apply_clear_color(void) asm("mapcolor_apply_clear_color");
Fog* dk__MapColor__getFogBase(void) asm("dk__MapColor__getFogBase");
Fog* dk__MapColor__getFog(void) asm("dk__MapColor__getFog");
s32 test_float12_zero_and_bits(Fog*) asm("test_float12_zero_and_bits");
void kn__VU1Draw__setFogLimiter(f32, f32) asm("kn__VU1Draw__setFogLimiter");
void kn__VU1Draw__setFogRange(f32, f32) asm("kn__VU1Draw__setFogRange");
void kn__VU1Draw__setFogColor(u8, u8, u8) asm("kn__VU1Draw__setFogColor");
void ryj__EFFECT__SetFogClamp(u8, u8) asm("ryj__EFFECT__SetFogClamp");
void ryj__EFFECT__SetFogRange(f32, f32) asm("ryj__EFFECT__SetFogRange");
void ryj__EFFECT__SetFogColor(u8, u8, u8) asm("ryj__EFFECT__SetFogColor");
void dk__Octree__setColor(u8, u8, u8) asm("dk__Octree__setColor");
void dk__BgObj__setColorAll(u8, u8, u8) asm("dk__BgObj__setColorAll");
u8* ryj__PAX__each_group(void*, s32, u8*) asm("ryj__PAX__each_group");
s32 func_001dc9e0(u8*) asm("func_001dc9e0");
f32* func_001dc670(u8*) asm("func_001dc670");
static inline void SetRgba(Rgba* c, s32 r, s32 g, s32 b, s32 a) {
    c->r = r;
    c->g = g;
    c->b = b;
    c->a = a;
}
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
// Sets the map light colour to r/g/b unless colour changes are disabled: updates
// the clear and fog colours, then recolours the octree, all background objects
// and effect groups.
void dk__Map__setColor(u8 r, u8 g, u8 b) asm("dk__Map__setColor");
void dk__Map__setColor(u8 r, u8 g, u8 b)
{
    Rgba c;
    Rgba m;
    if (dk__Map__isChangeColorDisable()) return;
    s32 alpha = 0x80;
    m.r = r;
    m.g = g;
    m.b = b;
    m.a = alpha;
    f32 fg, fr;
    fr = r * 0.0078125f;
    fg = g * 0.0078125f;
    f32 fb = b * 0.0078125f;
    mapcolor_get_saved_rgba(&c.r, &c.g, &c.b, &c.a);
    c.r = (c.r * m.r) >> 7;
    c.g = (c.g * m.g) >> 7;
    c.b = (c.b * m.b) >> 7;
    c.a = (c.a * m.a) >> 7;
    set_global_rgba(c.r, c.g, c.b, c.a);
    mapcolor_apply_clear_color();
    Fog* src = dk__MapColor__getFogBase();
    Fog* t = dk__MapColor__getFog();
    c.r = src->r;
    c.g = src->g;
    c.b = src->b;
    c.r = (c.r * m.r) >> 7;
    c.g = (c.g * m.g) >> 7;
    c.b = (c.b * m.b) >> 7;
    c.a = (c.a * m.a) >> 7;
    SetRgba(t, c.r, c.g, c.b, alpha);
    t->update();
    u8* o = 0;
    dk__Octree__setColor(r, g, b);
    dk__BgObj__setColorAll(r, g, b);
    if (dk_map_pax_exist != 1) return;
    for (s32 i = 0; i < 64; i++) {
        while ((o = ryj__PAX__each_group(&dk_map_pax, i, o))) {
            if (func_001dc9e0(o)) {
                f32* col = func_001dc670(o);
                col[0] = fr;
                col[1] = fg;
                col[2] = fb;
            }
        }
    }
}
}  // namespace n0015efa0
