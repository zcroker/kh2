/*
 * System overview: point lights of the map and the dk::Layout menu layout object.
 * What it does in the game: point lights are read from the map data (position, attenuation, colour,
 *   mask), can be switched on and off by id or mask, and tint a colour by the first light that
 *   reaches a position; dk::Layout creates, opens and destroys a menu layout with its image freeze
 *   and text data.
 * Main functions: pointlight_init, pointlight_exit, pointlight_apply_mask,
 *   pointlight_set_flag_by_id, pointlight_clear_flag_by_id, pointlight_calc_color; dk::Layout::init,
 *   create, destroy, exit.
 * Globals: pointlight_src, pointlight_count, pointlight_work, dk_layout_vtable, tz_layout_vtable.
 */
// Linked unit 0x00153678-0x00153ea0 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../tozawa/cmenu_top.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../harata/libdk/information.hpp"
inline void* operator new(unsigned int, void* p) { return p; }
inline void* operator new[](unsigned int, void* p) { return p; }

// dk::Layout (164 bytes, built by dk__Layout__create).
struct DkLayout {
    void* vt;              // 0x00
    u8 pad_0x4[8];
    u32 field_c;           // 0x0c
    u8 pad_0x10[8];
    u8 image_freeze[0x18]; // 0x18 YI::IMAGE_FREEZE
    u8 layout[0x70];       // 0x30 YI::LAYOUT
    u32 text_data;         // 0xa0 text data given to Tz::LeadDataSetText (func_0023fa08), freed by YS::CACHE_BUFF::Free
};
typedef char check_DkLayout_field_c[((u32)&((DkLayout*)0)->field_c == 0xc) ? 1 : -1];
typedef char check_DkLayout_field_a0[((u32)&((DkLayout*)0)->text_data == 0xa0) ? 1 : -1];
typedef char check_DkLayout_size[(sizeof(DkLayout) == 164) ? 1 : -1];

// 00153678 (was src/anon/batch_w1941_nsa.cpp)
namespace n00153678 {
struct Al1941;
struct AlVt1941 { void* (*alloc)(Al1941*, u32, s32); };
struct Al1941 { AlVt1941* vt; };
struct InHdr1941 { s32 off; u32 size; };
struct InEnt1941 { s32 a; f32 x, y, z, w; s32 b; };
struct OutEnt1941 { f32 x, y, z, pad; f32 w; u8 rest[44]; };
// --- 00153678: load a 24-byte entry table, allocate the 64-byte work entries and init each one
extern Al1941* pointlight_allocator asm("pointlight_allocator");
extern InEnt1941* pointlight_src asm("pointlight_src");
extern s32 pointlight_count asm("pointlight_count");
extern OutEnt1941* pointlight_work asm("pointlight_work");
void pointlight_set_attenuation(f32, f32, f32) asm("pointlight_set_attenuation");
void pointlight_set_color_index(OutEnt1941*, s32) asm("pointlight_set_color_index");
void pointlight_apply_mask(void*) asm("pointlight_apply_mask");
// Initialises a point light from header `h`: position, attenuation, colour and mask.
/*TARGET 00153678*/
void pointlight_init(InHdr1941* h, void* p, Al1941* al) asm("pointlight_init");
void pointlight_init(InHdr1941* h, void* p, Al1941* al) {
    pointlight_allocator = al;
    if (h == 0) {
        pointlight_count = 0;
        pointlight_src = 0;
        pointlight_work = 0;
        return;
    }
    pointlight_src = (InEnt1941*)((u8*)h + h->off);
    pointlight_count = h->size / 24;
    pointlight_work = (OutEnt1941*)al->vt->alloc(al, pointlight_count << 6, 0);
    pointlight_set_attenuation(0.125f, 0.5f, 16.0f);
    s32 n = pointlight_count;
    for (s32 i = 0; i < n; i++) {
        OutEnt1941* o = &pointlight_work[i];
        f32 x = pointlight_src[i].x, y = pointlight_src[i].y, z = pointlight_src[i].z, w = pointlight_src[i].w;
        o->x = x;
        o->y = y;
        o->z = z;
        o->w = w;
        pointlight_set_color_index(&pointlight_work[i], i);
    }
    pointlight_apply_mask(p);
}
}  // namespace n00153678

// 001537f8 (was src/anon/tiny_auto80_queue.cpp)
namespace n001537f8 {
extern u32 pointlight_allocator asm("pointlight_allocator");
extern u32 pointlight_work asm("pointlight_work");
// Ends the point light work if it exists.
/*TARGET 001537f8*/
void pointlight_exit() asm("_Z15pointlight_exitv");
void pointlight_exit() {
    u32 v = pointlight_work;
    if (v != 0) {
        Obj001537f8* o = (Obj001537f8*)pointlight_allocator;
        o->vtbl->fn4(o, v);
        pointlight_work = 0;
    }
}
}  // namespace n001537f8

// 00153840 (was src/anon/batch_w56.cpp)
namespace n00153840 {
// 00153840: mark every slot, then process each bit set in a 64-bit mask
extern s32 pointlight_count asm("pointlight_count");
extern u8* pointlight_work asm("pointlight_work");
void pointlight_clear_flag_by_id(u8) asm("pointlight_clear_flag_by_id");
// Point lights: marks all lights, then clears the flag of each light whose bit is in the
// mask.
/*TARGET 00153840*/
void pointlight_apply_mask(u64 mask) asm("pointlight_apply_mask");
void pointlight_apply_mask(u64 mask)
{
    s32 n = pointlight_count;
    for (s32 i = 0; i < n; i++) pointlight_work[i * 64 + 48] = 1;
    for (s32 i = 0; i < 64; i++) {
        u64 bit = 1ULL << i;
        if (mask & bit) pointlight_clear_flag_by_id(i);
    }
}
}  // namespace n00153840

// 001538d8 (was src/anon/batch_w42.cpp)
namespace n001538d8 {
// 0x0010fea0: definition moved into src/anon/unit_0010fea0.cpp

// 001538d8: flag every entry whose id matches
extern u8* pointlight_work asm("pointlight_work");
extern s32 pointlight_count asm("pointlight_count");
extern u8* pointlight_src asm("pointlight_src");
// Turns on point lights with a given id.
/*TARGET 001538d8*/
void pointlight_set_flag_by_id(u8 id) asm("pointlight_set_flag_by_id");
void pointlight_set_flag_by_id(u8 id)
{
    if (!pointlight_work) return;
    s32 n = pointlight_count;
    for (s32 i = 0; i < n; i++) {
        if (*(u32*)(pointlight_src + i * 24) == id) pointlight_work[i * 64 + 48] = 1;
    }
}
}  // namespace n001538d8

// 00153948 (was src/anon/batch_w49.cpp)
namespace n00153948 {
// 0014b4b0: moved to src/anon/unit_0014b150.cpp


struct E34a790 { u8 pad[48]; u8 f48; u8 pad2[15]; };
struct E34a778 { u32 id; u8 pad[20]; };
extern E34a790* pointlight_work asm("pointlight_work");
extern s32 pointlight_count asm("pointlight_count");
extern E34a778* pointlight_src asm("pointlight_src");
// Turns off the point lights with the given id.
/*TARGET 00153948*/
void pointlight_clear_flag_by_id(u8 id) asm("pointlight_clear_flag_by_id");
void pointlight_clear_flag_by_id(u8 id) {
    if (pointlight_work == 0) return;
    s32 n = pointlight_count;
    for (s32 i = 0; i < n; i++)
        if (pointlight_src[i].id == id) pointlight_work[i].f48 = 0;
}
}  // namespace n00153948

// 001539b0 (was gap, never written)
namespace n001539b0 {
extern s32 pointlight_count asm("pointlight_count");
s32 func_001539b0(void) asm("func_001539b0");
s32 func_001539b0(void) { return pointlight_count; }
}  // namespace n001539b0

// 001539c0 (was src/anon/batch_w1631_g.cpp)
namespace n001539c0 {
#define W1631_QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct W1631Vec {
    f32 x, y, z, w;
    W1631Vec() {}
    W1631Vec(const W1631Vec& o) { W1631_QCOPY(this, &o); }
    W1631Vec& operator=(const W1631Vec& o) { if (this != &o) W1631_QCOPY(this, &o); return *this; }
} __attribute__((aligned(16)));
// VU0: d = v * s.
static inline W1631Vec operator*(const W1631Vec& v, f32 s) {
    W1631Vec d;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&d), "r"(&v), "f"(s) : "$8", "memory");
    return d;
}
// VU0: v *= s.
static inline void W1631_scale(W1631Vec& v, f32 s) {
    asm volatile("lqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&v), "f"(s) : "$8", "memory");
}
// VU0: v += a.
static inline void W1631_add(W1631Vec& v, const W1631Vec& a) {
    asm volatile("lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&v), "r"(&a) : "memory");
}
// VU0: v = clamp(v, lo, hi) per component.
static inline void W1631_clamp(W1631Vec& v, f32 lo, f32 hi) {
    asm volatile("mfc1 $8, %1\n\tmfc1 $9, %2\n\tlqc2 $vf1, 0(%0)\n\tqmtc2 $8, $vf2\n\tqmtc2 $9, $vf3\n\tvmaxx.wxyz $vf1, $vf1, $vf2x\n\tvminix.wxyz $vf1, $vf1, $vf3x\n\tsqc2 $vf1, 0(%0)" : : "r"(&v), "f"(lo), "f"(hi) : "$8", "$9", "memory");
}
struct W1631Light {
    u8 pad0[16];
    f32 range;          // 0x10
    u8 pad1[12];
    W1631Vec color;     // 0x20
    u8 off;             // 0x30
    u8 pad2[15];
};
extern s32 pointlight_count asm("pointlight_count");
// light count
extern W1631Light* pointlight_work asm("pointlight_work");
// light array
void rgba_to_vec4_normalized(W1631Vec*, u8, u8, u8, u8) asm("rgba_to_vec4_normalized");
f32 pointlight_calc_attenuation(f32) asm("pointlight_calc_attenuation");
s32 vec3_distance(W1631Light*, W1631Vec*, f32*) asm("vec3_distance");
/*TARGET 001539c0*/
// Tints an RGBA colour (in place) by the first enabled light that reaches pos:
// col = clamp(col * (1 - k) + light.color * k), k from the distance ratio.
// Matches only with -g.
void pointlight_calc_color(u8* rgba, W1631Vec* pos) asm("pointlight_calc_color");
// Tints an RGBA colour (in place) by the first enabled light that reaches pos:
// col = clamp(col * (1 - k) + light.color * k), k from the distance ratio.
// Matches only with -g.
void pointlight_calc_color(u8* rgba, W1631Vec* pos) {
    W1631Vec add;
    W1631Vec col;
    f32 t;
    s32 n = pointlight_count;
    s32 i;
    f32 f;
    if (n == 0) return;
    t = 0.0f;
    f = 0.0f;
    rgba_to_vec4_normalized(&col, rgba[0], rgba[1], rgba[2], rgba[3]);
    for (i = 0; i < n; i++) {
        if (pointlight_work[i].off != 0) continue;
        if (!vec3_distance(&pointlight_work[i], pos, &t)) continue;
        add = pointlight_work[i].color;
        t = t / pointlight_work[i].range;
        f = pointlight_calc_attenuation(t);
        col = col * (1.0f - f);
        W1631_clamp(col, 0.0f, 1.0f);
        add = add * f;
        W1631_add(col, add);
        W1631_clamp(col, 0.0f, 1.0f);
        break;
    }
    W1631_clamp(col, 0.0f, 1.0f);
    W1631_scale(col, 255.0f);
    *rgba++ = (s32)col.x;
    *rgba++ = (s32)col.y;
    *rgba++ = (s32)col.z;
    *rgba = (s32)col.w;
}
}  // namespace n001539c0

// 00153c60 (was src/anon/batch_w2.cpp)
namespace dk { // method 00153c60
void* func_001050c8() asm("func_001050c8");
void menu_set_allocator(void*) asm("menu_set_allocator");
class Layout;
/*TARGET 00153c60*/
void Layout_init(Layout* self) asm("_ZN2dk6Layout4initEv");
void Layout_init(Layout* self) {
    menu_set_allocator(func_001050c8());  // AREA::GetAllocator
}
}  // dk

// 00153c80 (was src/anon/tiny.cpp)
namespace n00153c80 {
void Tz__Layout__End(void*) asm("_Z15Tz__Layout__EndPv");
/*TARGET 00153c80*/
void dk__Layout__exit(BD_VALUE* bd) asm("_Z16dk__Layout__exitP8BD_VALUE");
void dk__Layout__exit(BD_VALUE* bd) { Tz__Layout__End(bd); }
}  // namespace n00153c80

// 00153c98 (was src/anon/batch_w1669.cpp)
namespace n00153c98 {
// 0x001e7440: definition moved into src/anon/unit_001e0cb8.cpp
struct W1669VObj { void** vt; };
/*TARGET 00153c98*/
void dk__Layout__destroy(W1669VObj* p) asm("dk__Layout__destroy");
void dk__Layout__destroy(W1669VObj* p) {
    if (p) ((void (*)(W1669VObj*))p->vt[4])(p);
}
}  // namespace n00153c98

// 00153cc8 (was src/anon/auto80_199_queue.cpp)
namespace n00153cc8 {
// Sets the layout's text data and creates the layout from it, using the first message
// and its size from the text data.
/*TARGET 00153cc8*/
void func_00153cc8(u32 layoutArg, u32 textData, u32 a2, u32 a3, u32 a4) asm("_Z13func_00153cc8jjjjj");
void func_00153cc8(u32 layoutArg, u32 textData, u32 a2, u32 a3, u32 a4) {
    u8 ctx[32];
    u32 layout = layoutArg;
    u32 s2 = a2;
    u32 s3 = a3;
    u32 s4 = a4;

    ((DkLayout*)layout)->text_data = textData;

    func_0023f800(ctx);
    func_0023fa08(ctx, ((DkLayout*)layout)->text_data);

    u32 s1 = func_0023f948(ctx, 0);
    u32 v = func_0023f908(ctx, 0);

    Tz__Layout__create(layout, s2, s1, v, s3, s4);
    func_0023f848(ctx);
}
}  // namespace n00153cc8

// 00153d70 (was src/anon/batch_wcx.cpp)
namespace n00153d70 {
extern u8 tz_layout_vtable[] asm("tz_layout_vtable");
extern u8 dk_layout_vtable[] asm("dk_layout_vtable");
u8* menu_alloc_caller(s32) asm("menu_alloc_caller");
void YI__IMAGE_FREEZE__IMAGE_FREEZE(u8*) asm("YI__IMAGE_FREEZE__IMAGE_FREEZE");
// obj_ctor_36eac8
void YI__LAYOUT__LAYOUT(u8*) asm("YI__LAYOUT__LAYOUT");
// obj_ctor_36eae8
void func_00153cc8(u8*, u32, s32, u32, s32) asm("func_00153cc8");
s32 func_0013a9d0(void) asm("func_0013a9d0");
void yi_image_freeze_clut_gray_all(u8*, f32) asm("yi_image_freeze_clut_gray_all");
// Creates a menu layout object: allocates it, builds its image freeze and layout parts,
// loads the layout and greys it out when the menu is disabled.
/*TARGET 00153d70*/
u8* dk__Layout__create(u32 a, u32 b) asm("dk__Layout__create");
u8* dk__Layout__create(u32 a, u32 b)
{
    u8* o = menu_alloc_caller(164);
    ((DkLayout*)o)->field_c = 0;
    *(void**)o = tz_layout_vtable;
    YI__IMAGE_FREEZE__IMAGE_FREEZE(o + 24);  // obj_ctor_36eac8
    YI__LAYOUT__LAYOUT(o + 48);  // obj_ctor_36eae8
    *(void**)o = dk_layout_vtable;
    func_00153cc8(o, a, 4800, b, 0);
    if (func_0013a9d0()) yi_image_freeze_clut_gray_all(o + 24, 1.0f);
    return o;
}
}  // namespace n00153d70

// 00153e28 (was src/anon/tiny_auto80_queue.cpp)
namespace n00153e28 {
u32 func_0023ca70(...) asm("func_0023ca70");
u32 func_0023f1b0(...) asm("func_0023f1b0");
// Opens a layout at the given screen position.
/*TARGET 00153e28*/
u32 func_00153e28(f32 a0, f32 a1) asm("_Z13func_00153e28ff");
u32 func_00153e28(f32 a0, f32 a1) {
    f32 f20 = a0;
    f32 f21 = a1;
    u32 v0 = ((u32(*)(f32))(u32)func_0023f1b0)(a0);
    return ((u32(*)(u32,s32,s32))(u32)func_0023ca70)(v0, (s32)f20, (s32)f21);
}
}  // namespace n00153e28

// 00153e70 (was gap, never written)
namespace n00153e70 {
void func_00170950(u32) asm("func_00170950");
void dk__Layout__destroy(u8*) asm("dk__Layout__destroy");
void func_00153e70(u8* p) asm("func_00153e70");
void func_00153e70(u8* p) {
    func_00170950(((DkLayout*)p)->text_data);
    dk__Layout__destroy(p);
}
}  // namespace
