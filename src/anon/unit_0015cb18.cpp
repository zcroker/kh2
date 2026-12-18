/*
 * System overview: map colour and fog settings (dk::MapColor).
 * What it does in the game: reads and sets the current map colour as RGBA bytes, reads the saved
 *   default colour, gets and sets entries of the map colour table, and returns the fog settings
 *   (current, base and default); a check returns 1 (and marks fog off) when the fog is the neutral
 *   default; a static init resets the three fog settings.
 * Connections: dk::Map's fog (src/harata/libdk/map.cpp). Globals: dk_map_color_on_color_table.
 */
// Linked unit (extracted from the matched per-function sources).
#include "../common/types.h"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../harata/libdk/mapcolor.hpp"
#include "tiny_auto80_solver_structs.hpp"

// ---- 0x0015cb18 (src/anon/auto200_999.cpp)
namespace n0015cb18 {
extern u8 dk_map_color_default asm("dk_map_color_default");
void mapcolor_get_saved_rgba(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                   u32 a7) asm("mapcolor_get_saved_rgba");
// Reads the saved default map colour into four bytes.
void mapcolor_get_saved_rgba(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                   u32 a7) {
    u8 *p = (u8 *)&dk_map_color_default;
    *(u8 *)a0 = p[0];
    *(u8 *)a1 = p[1];
    *(u8 *)a2 = p[2];
    *(u8 *)a3 = p[3];
}
}  // namespace n0015cb18

// ---- 0x0015cb48 (src/anon/tiny_auto80_solver.cpp)
namespace n0015cb48 {
extern u8 dk_map_color_loaded asm("dk_map_color_loaded");
// Gets the current map colour as RGBA bytes.
void mapcolor_get_current_rgba(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("mapcolor_get_current_rgba");
void mapcolor_get_current_rgba(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u8* p = (u8*)&dk_map_color_loaded;
    *(u8*)a0 = p[0];
    *(u8*)a1 = p[1];
    *(u8*)a2 = p[2];
    *(u8*)a3 = p[3];
}
}  // namespace n0015cb48

// ---- 0x0015cb78 (src/anon/auto200_999.cpp)
namespace n0015cb78 {
extern u8 dk_map_color_loaded asm("dk_map_color_loaded");
void dk_MapColor_getOnColorTable(u32, u32) asm(
    "_ZN2dk8MapColor15getOnColorTableEPhi");
// Copies the map colour table entry for index `a1`.
void dk_MapColor_getOnColorTable(u32 a0, u32 a1) asm("_ZN2dk8MapColor15getOnColorTableEPhi");
void dk_MapColor_getOnColorTable(u32 a0, u32 a1) {
    u8 *p = (u8 *)((u32)&dk_map_color_loaded + (a1 << 2));
    *(u8 *)a0 = p[4];
    a0 += 1;
    *(u8 *)a0 = p[5];
    a0 += 1;
    *(u8 *)a0 = p[6];
    ((u8 *)a0)[1] = p[7];
}
}  // namespace n0015cb78

// ---- 0x0015cbb8 (src/anon/batch_w10.cpp)
namespace n0015cbb8 {
extern struct { u8 a, b, c, d; } dk_map_color_loaded asm("dk_map_color_loaded");
// Sets the map colour RGBA.
void set_global_rgba(u8 a, u8 b, u8 c, u8 d) asm("set_global_rgba");
void set_global_rgba(u8 a, u8 b, u8 c, u8 d) {  // set_global_rgba
    dk_map_color_loaded.a = a;
    dk_map_color_loaded.b = b;
    dk_map_color_loaded.c = c;
    dk_map_color_loaded.d = d;
}
}  // namespace n0015cbb8

// ---- 0x0015cbe8 (gap, written here)
namespace n0015cbe8 {
extern struct { u8 a, b, c, d; } dk_map_color_default asm("dk_map_color_default");
extern "C" void func_0015cbe8(u8 a, u8 b, u8 c, u8 d) {
    dk_map_color_default.a = a;
    dk_map_color_default.b = b;
    dk_map_color_default.c = c;
    dk_map_color_default.d = d;
}
}

// ---- 0x0015cc18 (src/anon/batch_w12.cpp)
namespace n0015cc18 {
struct Rgba { u8 r, g, b, a; };
extern Rgba dk_map_color_on_color_table[] asm("dk_map_color_on_color_table");
void dk__MapColor__setOnColorTable(s32 i, u8 r, u8 g, u8 b, u8 a) asm("dk__MapColor__setOnColorTable");
void dk__MapColor__setOnColorTable(s32 i, u8 r, u8 g, u8 b, u8 a) {
    Rgba* c = &dk_map_color_on_color_table[i];
    c->r = r; c->g = g; c->b = b; c->a = a;
}
}  // namespace n0015cc18

// ---- 0x0015cc50 (src/anon/tiny.cpp)
namespace n0015cc50 {
extern u32 dk_map_color_fog asm("dk_map_color_fog");
u32 dk__MapColor__getFog(u32 a0, u32 a1, u32 a2, u32 a3) asm("dk__MapColor__getFog");
u32 dk__MapColor__getFog(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)&dk_map_color_fog;
}
}  // namespace n0015cc50

// ---- 0x0015cc60 (src/anon/tiny.cpp)
namespace n0015cc60 {
extern u32 dk_map_color_fog_base asm("dk_map_color_fog_base");
u32 dk__MapColor__getFogBase(u32 a0, u32 a1, u32 a2, u32 a3) asm("dk__MapColor__getFogBase");
u32 dk__MapColor__getFogBase(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)&dk_map_color_fog_base;
}
}  // namespace n0015cc60

// ---- 0x0015cc70 (src/harata/libdk/mapcolor.cpp)
namespace n0015cc70 {
extern u32 dk_fog_default asm("dk_fog_default");
// dk::MapColor::getFogDefault
void* getFogDefault() asm("_ZN2dk8MapColor13getFogDefaultEv");
void* getFogDefault() { return &dk_fog_default; }
}

// ---- 0x0015cc80 (src/anon/batch_w44.cpp)
namespace n0015cc80 {
extern u8 D_00340eb0 asm("D_00340eb0");
// Fog colour/range set (layout as dk::Map's Fog in src/harata/libdk/map.cpp): true for the neutral fog.
struct Fog { u32 rgba; f32 near, far, min, max; };
// Returns 1 (and marks fog as off) when the fog settings are the neutral defaults.
s32 test_float12_zero_and_bits(Fog* p) asm("test_float12_zero_and_bits");
s32 test_float12_zero_and_bits(Fog* p) {  // test_float12_zero_and_bits
    if (p->min == 0.0f && p->max == 255.0f && (p->rgba & 0xffffff) == 0x808080) {
        D_00340eb0 = 0;
        return 1;
    }
    D_00340eb0 = 1;
    return 0;
}
}  // namespace n0015cc80

// ---- 0x0015ccf0 (src/anon/batch_w65.cpp)
namespace n0015ccf0 {
struct FadeEnt { u32 pad[3]; u32 count; f32 alpha; };
extern FadeEnt dk_fog_default asm("dk_fog_default");
extern FadeEnt dk_map_color_fog_base asm("dk_map_color_fog_base");
extern FadeEnt dk_map_color_fog asm("dk_map_color_fog");
// Static init: resets the three fog settings (count 0, alpha 255).
void dk__MapColor__static_init_and_destroy(u32 a, u32 b, u32 c, u32 d) asm("_Z37dk__MapColor__static_init_and_destroyjjjj");
void dk__MapColor__static_init_and_destroy(u32 a, u32 b, u32 c, u32 d) {
    if (b == 0xffff && a == 1) { dk_fog_default.count = 0; dk_fog_default.alpha = 255.0f; }
    if (b == 0xffff && a == 1) { dk_map_color_fog_base.count = 0; dk_map_color_fog_base.alpha = 255.0f; }
    if (b == 0xffff && a == 1) { dk_map_color_fog.count = 0; dk_map_color_fog.alpha = 255.0f; }
}
}  // namespace n0015ccf0

// ---- 0x0015cd90 (src/anon/tiny_wrappers_more.cpp)
namespace n0015cd90 {
u32 dk__MapColor__static_init_and_destroy(u32, u32, u32, u32) asm("dk__MapColor__static_init_and_destroy");
u32 dk__MapColor__static_init(u32 a0, u32 a1, u32 a2, u32 a3) asm("dk__MapColor__static_init");
u32 dk__MapColor__static_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    return dk__MapColor__static_init_and_destroy(0x00000001u, 0x0000ffffu, a2, a3);
}
}  // namespace n0015cd90
