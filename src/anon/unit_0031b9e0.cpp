/*
 * System overview: linkonce (inline and template) copies of HUD code that the linker placed after
 * the toolchain libraries, one namespace per old matched source.
 * What it holds: constructors, destructors and small virtual methods of the dk HUD classes:
 * Obj2D, Sprite, SpriteImage, SpriteMessage and ScisSpriteMessage (with its draw), the party,
 * player, friend and enemy gauges, NEXT_EXP, GET_MUNNY, COUNTER, TIMER, MISSION_GAUGE,
 * INFORMATION_WINDOW, LEVELUP_INFO, EXP, FACE, RADAR, SKY, FT4 and the billboard place object.
 * Globals: the dk vtables it fills in, dk_obj2d_heap and dk_bgobj_allocator.
 * Connections: the main code of these classes is in harata/libdk; field layouts in
 * harata/libdk/sprite_obj.h and info_obj.h.
 */
// Linked unit 0x0031b9e0: linkonce (template) copies of game code that the linker gathered after the
// toolchain libraries. One namespace per old matched source.
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../global/misc.hpp"
#include "./unit_0031b9e0_structs.hpp"


// 0031b9e0 (was src/anon/batch_w63.cpp)
namespace n0031b9e0 {
// 001837c0: moved to src/anon/unit_00183088.cpp

// Moves pos a fifth of the way towards vel, with gravity on y; returns pos.y < 0.
// 001cc888: moved to src/anon/unit_001cc868.cpp

/*TARGET 0031b9e0*/
// Resets state flags and clears six vectors to (0,0,0,1) with VU0 vf0.
void obj_reset_state_vectors(Obj0031b9e0* p) asm("obj_reset_state_vectors");
// Resets state flags and clears six vectors to (0,0,0,1) with VU0 vf0.
void obj_reset_state_vectors(Obj0031b9e0* p) {
    F112* a = &p->flags_70.bits;
    F116* b = &p->flags_74;
    p->field_68 = 0;
    p->field_6c = 0;
    p->field_78 = 0;
    p->field_7c = 0;
    p->field_80 = 0;
    a->b0 = 0;
    a->b1 = 2;
    a->b3 = 6;
    p->field_60 = -1;
    p->field_62 = -1;
    p->field_64 = -1;
    b->c0 = 0;
    b->c1 = 1;
    b->c2 = 0;
    asm volatile(".set noreorder\n\tsqc2 $vf0, 0(%0)\n\tsqc2 $vf0, 0(%1)\n\tsqc2 $vf0, 0(%2)\n\tsqc2 $vf0, 0(%3)\n\tsqc2 $vf0, 0(%4)\n\tsqc2 $vf0, 0(%5)\n\t.set reorder"
        : : "r"(p->vec[0]), "r"(p->vec[1]), "r"(p->vec[2]), "r"(p->vec[3]), "r"(p->vec[4]), "r"(p->vec[5]) : "memory");
}
}  // namespace n0031b9e0

// 0031ba78 (gap; copy of 0x0031b910, was src/anon/tiny.cpp)
namespace n0031ba78 {
extern u32 D_00348d58 asm("D_00348d58");
/*TARGET 0031ba78*/
void func_0031ba78(u32 self, u32 a1, u32 a2, u32 a3) asm("func_0031ba78");
void func_0031ba78(u32 self, u32 a1, u32 a2, u32 a3) {  // set_vtbl_3486a8_d
    (void)a1;
    (void)a2;
    (void)a3;
    *(u32*)((u32)self + (0)) = (u32)&D_00348d58;
}
}  // namespace n0031ba78

// 0031ba88 (was src/anon/tiny_auto80_harvest8_force0.cpp)
namespace n0031ba88 {
u32 func_00106420(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_00106420jjjjjjjj");
extern u8 D_00348d58 asm("D_00348d58");
/*TARGET 0031ba88*/
u32 rect_abstract_dtor_delete_b(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z27rect_abstract_dtor_delete_bjjjjjjjj");
u32 rect_abstract_dtor_delete_b(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, vtable;
    vtable = (u32)&D_00348d58;
    *(u32*)((u32)r4 + (s32)(0)) = vtable;
    return ((u32(*)())func_00106420)();
}
}  // namespace n0031ba88

// 0031baa8 (was src/anon/tiny.cpp)
namespace n0031baa8 {
extern u32 dk_rect_param_base_vtable asm("dk_rect_param_base_vtable");
/*TARGET 0031baa8*/
void set_vtbl_3486a8_b(u32 self, u32 a1, u32 a2, u32 a3) asm("_Z17set_vtbl_3486a8_bjjjj");
void set_vtbl_3486a8_b(u32 self, u32 a1, u32 a2, u32 a3) {  // set_vtbl_3486a8_b
    (void)a1;
    (void)a2;
    (void)a3;
    *(u32*)((u32)self + (0)) = (u32)&dk_rect_param_base_vtable;
}
}  // namespace n0031baa8

// 0031bab8 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n0031bab8 {
// set_vtbl_367910
u32 set_vtbl_3486a8_b(u32, u32, u32, u32) asm("_Z17set_vtbl_3486a8_bjjjj");
extern u8 D_00349d90 asm("D_00349d90");
/*TARGET 0031bab8*/
u32 rect_sprite_2_dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z18rect_sprite_2_dtorjjjj");
u32 rect_sprite_2_dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, result, vtable;
    vtable = (u32)&D_00349d90;
    *(u32*)((u32)r4 + (s32)(0)) = vtable;
    u32 (*fp_call4_0031baa8)(u32, u32, u32, u32) = set_vtbl_3486a8_b;
    result = fp_call4_0031baa8(r4, r5, r6, r7);
    return result;
}
}  // namespace n0031bab8

// 0031bae0 (was src/anon/batch_w10.cpp)
namespace n0031bae0 {
/*TARGET 0031bae0*/
// 64-byte (4 quadword) copy.
void memcpy64(void* d, void* s) asm("memcpy64");
// 64-byte (4 quadword) copy.
void memcpy64(void* d, void* s) {  // memcpy64
    asm volatile(
        ".set noreorder\n\t"
        "lq $8, 0(%1)\n\t"
        "lq $9, 16(%1)\n\t"
        "lq $10, 32(%1)\n\t"
        "lq $11, 48(%1)\n\t"
        "sq $8, 0(%0)\n\t"
        "sq $9, 16(%0)\n\t"
        "sq $10, 32(%0)\n\t"
        "sq $11, 48(%0)\n\t"
        ".set reorder"
        : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory");
}
}  // namespace n0031bae0

// 0031bb08 (was src/anon/tiny.cpp)
namespace n0031bb08 {
extern u32 dk_rect_param_base_vtable asm("dk_rect_param_base_vtable");
/*TARGET 0031bb08*/
void set_vtbl_3486a8(u32 self, u32 a1, u32 a2, u32 a3) asm("_Z15set_vtbl_3486a8jjjj");
void set_vtbl_3486a8(u32 self, u32 a1, u32 a2, u32 a3) {  // set_vtbl_3486a8
    (void)a1;
    (void)a2;
    (void)a3;
    *(u32*)((u32)self + (0)) = (u32)&dk_rect_param_base_vtable;
}
}  // namespace n0031bb08

// 0031bb18 (gap; copy of 0x0031b910, was src/anon/tiny.cpp)
namespace n0031bb18 {
extern u32 dk_rect_param_base_vtable asm("dk_rect_param_base_vtable");
/*TARGET 0031bb18*/
void func_0031bb18(u32 self, u32 a1, u32 a2, u32 a3) asm("func_0031bb18");
void func_0031bb18(u32 self, u32 a1, u32 a2, u32 a3) {  // set_vtbl_3486a8_d
    (void)a1;
    (void)a2;
    (void)a3;
    *(u32*)((u32)self + (0)) = (u32)&dk_rect_param_base_vtable;
}
}  // namespace n0031bb18

// 0031bb28 (was src/anon/tiny_auto80_harvest8_force0.cpp)
namespace n0031bb28 {
u32 func_00106420(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_00106420jjjjjjjj");
extern u8 dk_rect_param_base_vtable asm("dk_rect_param_base_vtable");
/*TARGET 0031bb28*/
u32 dk__Rect__dtor_delete(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z21dk__Rect__dtor_deletejjjjjjjj");
u32 dk__Rect__dtor_delete(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, vtable;
    vtable = (u32)&dk_rect_param_base_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = vtable;
    return ((u32(*)())func_00106420)();
}
}  // namespace n0031bb28

// 0031bb48 (gap; copy of 0x0031b910, was src/anon/tiny.cpp)
namespace n0031bb48 {
extern u32 dk_rect_param_base_vtable asm("dk_rect_param_base_vtable");
/*TARGET 0031bb48*/
void func_0031bb48(u32 self, u32 a1, u32 a2, u32 a3) asm("func_0031bb48");
void func_0031bb48(u32 self, u32 a1, u32 a2, u32 a3) {  // set_vtbl_3486a8_d
    (void)a1;
    (void)a2;
    (void)a3;
    *(u32*)((u32)self + (0)) = (u32)&dk_rect_param_base_vtable;
}
}  // namespace n0031bb48

// 0031bb58 (was src/anon/tiny_auto80_harvest8_force0.cpp)
namespace n0031bb58 {
u32 func_00106420(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_00106420jjjjjjjj");
extern u8 dk_rect_param_base_vtable asm("dk_rect_param_base_vtable");
/*TARGET 0031bb58*/
u32 rect_abstract_dtor_delete_c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z27rect_abstract_dtor_delete_cjjjjjjjj");
u32 rect_abstract_dtor_delete_c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, vtable;
    vtable = (u32)&dk_rect_param_base_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = vtable;
    return ((u32(*)())func_00106420)();
}
}  // namespace n0031bb58

// 0031bb78 (was src/anon/tiny_auto80_harvest8_force0.cpp)
namespace n0031bb78 {
u32 func_00106420(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_00106420jjjjjjjj");
extern u8 dk_rect_param_base_vtable asm("dk_rect_param_base_vtable");
/*TARGET 0031bb78*/
u32 rect_sprite_2_dtor_delete(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z25rect_sprite_2_dtor_deletejjjjjjjj");
u32 rect_sprite_2_dtor_delete(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, vtable;
    vtable = (u32)&dk_rect_param_base_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = vtable;
    return ((u32(*)())func_00106420)();
}
}  // namespace n0031bb78

// 0031bb98 (gap; copy of 0x0031b910, was src/anon/tiny.cpp)
namespace n0031bb98 {
extern u32 dk_rect_param_base_vtable asm("dk_rect_param_base_vtable");
/*TARGET 0031bb98*/
void func_0031bb98(u32 self, u32 a1, u32 a2, u32 a3) asm("func_0031bb98");
void func_0031bb98(u32 self, u32 a1, u32 a2, u32 a3) {  // set_vtbl_3486a8_d
    (void)a1;
    (void)a2;
    (void)a3;
    *(u32*)((u32)self + (0)) = (u32)&dk_rect_param_base_vtable;
}
}  // namespace n0031bb98

// 0031bba8 (was src/anon/tiny_auto80_harvest8_force0.cpp)
namespace n0031bba8 {
u32 func_00106420(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_00106420jjjjjjjj");
extern u8 dk_rect_param_base_vtable asm("dk_rect_param_base_vtable");
/*TARGET 0031bba8*/
u32 rect_sprite_3_dtor_delete(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z25rect_sprite_3_dtor_deletejjjjjjjj");
u32 rect_sprite_3_dtor_delete(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, vtable;
    vtable = (u32)&dk_rect_param_base_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = vtable;
    return ((u32(*)())func_00106420)();
}
}  // namespace n0031bba8

// 0031bbc8 (was src/anon/tiny.cpp)
namespace n0031bbc8 {
extern u32 dk_rect_param_base_vtable asm("dk_rect_param_base_vtable");
/*TARGET 0031bbc8*/
void set_vtbl_348c08_b(u32 self, u32 a1, u32 a2, u32 a3) asm("_Z17set_vtbl_348c08_bjjjj");
void set_vtbl_348c08_b(u32 self, u32 a1, u32 a2, u32 a3) {  // set_vtbl_348c08_b
    (void)a1;
    (void)a2;
    (void)a3;
    *(u32*)((u32)self + (0)) = (u32)&dk_rect_param_base_vtable;
}
}  // namespace n0031bbc8

// 0031bbd8 (was src/anon/tiny_auto80_harvest8_force0.cpp)
namespace n0031bbd8 {
u32 func_00106420(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_00106420jjjjjjjj");
extern u8 dk_rect_param_base_vtable asm("dk_rect_param_base_vtable");
/*TARGET 0031bbd8*/
u32 rect_subclass_dtor_delete(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z25rect_subclass_dtor_deletejjjjjjjj");
u32 rect_subclass_dtor_delete(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, vtable;
    vtable = (u32)&dk_rect_param_base_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = vtable;
    return ((u32(*)())func_00106420)();
}
}  // namespace n0031bbd8

// 0031bbf8 (gap; copy of 0x0031b910, was src/anon/tiny.cpp)
namespace n0031bbf8 {
extern u32 dk_rect_param_base_vtable asm("dk_rect_param_base_vtable");
/*TARGET 0031bbf8*/
void func_0031bbf8(u32 self, u32 a1, u32 a2, u32 a3) asm("func_0031bbf8");
void func_0031bbf8(u32 self, u32 a1, u32 a2, u32 a3) {  // set_vtbl_3486a8_d
    (void)a1;
    (void)a2;
    (void)a3;
    *(u32*)((u32)self + (0)) = (u32)&dk_rect_param_base_vtable;
}
}  // namespace n0031bbf8

// 0031bc08 (was src/anon/tiny_auto80_harvest8_force0.cpp)
namespace n0031bc08 {
u32 func_00106420(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_00106420jjjjjjjj");
extern u8 dk_rect_param_base_vtable asm("dk_rect_param_base_vtable");
/*TARGET 0031bc08*/
u32 rect_sprite_dtor_delete(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z23rect_sprite_dtor_deletejjjjjjjj");
u32 rect_sprite_dtor_delete(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, vtable;
    vtable = (u32)&dk_rect_param_base_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = vtable;
    return ((u32(*)())func_00106420)();
}
}  // namespace n0031bc08

// 0031bc28 (gap; copy of 0x0031b910, was src/anon/tiny.cpp)
namespace n0031bc28 {
extern u32 dk_rect_param_base_vtable asm("dk_rect_param_base_vtable");
/*TARGET 0031bc28*/
void func_0031bc28(u32 self, u32 a1, u32 a2, u32 a3) asm("func_0031bc28");
void func_0031bc28(u32 self, u32 a1, u32 a2, u32 a3) {  // set_vtbl_3486a8_d
    (void)a1;
    (void)a2;
    (void)a3;
    *(u32*)((u32)self + (0)) = (u32)&dk_rect_param_base_vtable;
}
}  // namespace n0031bc28

// 0031bc38 (was src/anon/tiny_auto80_harvest8_force0.cpp)
namespace n0031bc38 {
u32 func_00106420(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_00106420jjjjjjjj");
extern u8 dk_rect_param_base_vtable asm("dk_rect_param_base_vtable");
/*TARGET 0031bc38*/
u32 rectscis_dtor_delete(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z20rectscis_dtor_deletejjjjjjjj");
u32 rectscis_dtor_delete(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, vtable;
    vtable = (u32)&dk_rect_param_base_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = vtable;
    return ((u32(*)())func_00106420)();
}
}  // namespace n0031bc38

// 0031bc58 (was src/anon/batch_w229.cpp)
namespace n0031bc58 {
void func_002361a0(void*) asm("func_002361a0");
void func_00239700(void*) asm("func_00239700");
extern u8 dk_counter_vtable asm("dk_counter_vtable");
extern u8 dk_sprite_image_vtable asm("dk_sprite_image_vtable");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
// Constructor of the HUD counter: sets the counter and image vtables, builds its image,
// sequence and 13 sprites.
/*TARGET 0031bc58*/
void dk__COUNTER__ctor(DkCounter* t) asm("dk__COUNTER__ctor");
void dk__COUNTER__ctor(DkCounter* t) {
    DkInfoBase* b0 = &t->base;
    DkPanelBase30* b30 = &t->base30;
    b0->vt = (u32)&dk_counter_vtable;
    b30->vt = (u32)&dk_sprite_image_vtable;
    b0->field_c = 0;
    b30->field_c = 0;
    func_002361a0(t->image);
    func_00239700(&t->seq_1f0);
    DkSprite* e = t->sprites;
    int i = 12;
    do {
        e->flags = 0;
        e->vt = (u32)&dk_sprite_vtable;
        func_00239700(&e->seq);
        e++;
    } while (--i != -1);
}
}  // namespace n0031bc58

// 0031bcf8 (was src/anon/batch_w227.cpp)
namespace n0031bcf8 {
// 0x002bd998: definition moved into src/anon/unit_002bc978.cpp

extern void func_002361a0(void*) asm("func_002361a0");
extern void func_00239700(void*) asm("func_00239700");
extern u8 dk_mission_gauge_vtable[] asm("dk_mission_gauge_vtable");
extern u8 dk_sprite_image_vtable[] asm("dk_sprite_image_vtable");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
// Constructor of the mission gauge: sets the gauge and image vtables, builds its image,
// sequence and 5 sprites.
/*TARGET 0031bcf8*/
void dk__MISSION_GAUGE__ctor(DkMissionGauge* t) asm("dk__MISSION_GAUGE__ctor");
void dk__MISSION_GAUGE__ctor(DkMissionGauge* t) {
    DkInfoBase* b0 = &t->base;
    DkPanelBase30* b30 = &t->base30;
    b0->vt = (u32)dk_mission_gauge_vtable;
    b30->vt = (u32)dk_sprite_image_vtable;
    b0->field_c = 0;
    b30->field_c = 0;
    func_002361a0(t->image);
    func_00239700(&t->seq_1f0);
    DkSprite* s = t->sprites;
    for (int i = 4; i != -1; i--) {
        s->flags = 0;
        s->vt = (u32)dk_sprite_vtable;
        func_00239700(&s->seq);
        s++;
    }
}
}  // namespace n0031bcf8

// 0031bd98 (was src/anon/batch_w84.cpp)
namespace n0031bd98 {
extern void* dk_sprite_vtable[] asm("dk_sprite_vtable");
void func_00239700(void*) asm("func_00239700");
// 0x002e46d0: definition moved into src/anon/unit_002e3f58.cpp

extern void* dk_timer_vtable[] asm("dk_timer_vtable");
extern void* dk_sprite_image_vtable[] asm("dk_sprite_image_vtable");
void func_002361a0(void*) asm("func_002361a0");
// Constructor of the HUD timer: sets up its image, sequences and digit sprites.
/*TARGET 0031bd98*/
void dk__TIMER__ctor(DkTimer* p) asm("dk__TIMER__ctor");
void dk__TIMER__ctor(DkTimer* p) {
    DkInfoBase* b0 = &p->base;
    DkPanelBase30* b30 = &p->base30;
    b0->vt = (u32)dk_timer_vtable;
    b30->vt = (u32)dk_sprite_image_vtable;
    b0->field_c = 0;
    b30->field_c = 0;
    func_002361a0(p->image);
    DkSprite* e = p->digits;
    for (s32 i = 9; i != -1; i--) {
        e->flags = 0;
        e->vt = (u32)dk_sprite_vtable;
        func_00239700(&e->seq);
        e++;
    }
    e = p->sprites_b;
    for (s32 i = 3; i != -1; i--) {
        e->flags = 0;
        e->vt = (u32)dk_sprite_vtable;
        func_00239700(&e->seq);
        e++;
    }
    func_00239700(&p->seq_1840);
    p->field_1998 = 0;
}
}  // namespace n0031bd98

// 0031be70 (was src/anon/batch_w41.cpp)
namespace n0031be70 {
extern void* dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern void* dk_sprite_vtable[] asm("dk_sprite_vtable");
extern void* dk_scis_sprite_message_vtable[] asm("dk_scis_sprite_message_vtable");
void func_0031a838(u8*) asm("func_0031a838");
void func_00239700(u8*) asm("func_00239700");
void scis_init_packet(u8*) asm("scis_init_packet");
// Scissored sprite message constructor: sets the vtables, clears the sequence and sets
// up its scissor packets.
/*TARGET 0031be70*/
void dk__ScisSpriteMessage__ctor(DkSprite0034a440* p) asm("dk__ScisSpriteMessage__ctor");
void dk__ScisSpriteMessage__ctor(DkSprite0034a440* p) {
    p->sprite.vt = (u32)dk_obj2d_vtable;
    func_0031a838((u8*)&p->sprite.flags);
    p->sprite.vt = (u32)dk_sprite_vtable;
    func_00239700((u8*)&p->sprite.seq);
    p->sprite.vt = (u32)dk_scis_sprite_message_vtable;
    p->field_198 = 0;
    scis_init_packet(p->field_1c0);
    scis_init_packet(p->field_1e0);
}
}  // namespace n0031be70

// 0031bed8 (was src/anon/batch_w225.cpp)
namespace n0031bed8 {
void func_00239700(void*) asm("func_00239700");
extern u8 dk_next_exp_vtable asm("dk_next_exp_vtable");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
/*TARGET 0031bed8*/
// 0x0022f528: definition moved into src/anon/unit_0022d358.cpp

void dk__NEXT_EXP__ctor(DkInfoNumber* t) asm("dk__NEXT_EXP__ctor");
void dk__NEXT_EXP__ctor(DkInfoNumber* t) {
    DkSprite* s = &t->sprite;
    t->base.vt = (u32)&dk_next_exp_vtable;
    s->vt = (u32)&dk_sprite_vtable;
    t->base.field_c = 0;
    s->flags = 0;
    func_00239700((u8*)&t->sprite.seq);
    s32 i = 6;
    YiSequence* p = t->seqs;
    do { func_00239700((u8*)p); p++; } while (--i != -1);
}
}  // namespace n0031bed8

// 0031bf50 (was src/anon/batch_w39.cpp)
namespace n0031bf50 {
// 0x00302c28: definition moved into src/newlib/libc/findfp.c

// --- 0031bf50
// Constructor: two vtables (multiple inheritance), a member and a member array[7].
struct VT31b { u32 a[4]; };
extern VT31b dk_get_munny_vtable asm("dk_get_munny_vtable");
extern VT31b dk_sprite_vtable asm("dk_sprite_vtable");
void func_00239700(u8*) asm("func_00239700");
// Munny pickup HUD constructor: sets the vtables and clears its sprite and seven
// sequences.
/*TARGET 0031bf50*/
void dk__GET_MUNNY__ctor(DkInfoNumber* t) asm("dk__GET_MUNNY__ctor");
void dk__GET_MUNNY__ctor(DkInfoNumber* t) {
    DkSprite* s = &t->sprite;
    t->base.vt = (u32)&dk_get_munny_vtable;
    s->vt = (u32)&dk_sprite_vtable;
    t->base.field_c = 0;
    s->flags = 0;
    func_00239700((u8*)&t->sprite.seq);
    YiSequence* q = t->seqs;
    for (int i = 6; i != -1; i--, q++) func_00239700((u8*)q);
}
}  // namespace n0031bf50

// 0031bfc8 (was src/anon/auto200_999.cpp)
namespace n0031bfc8 {
void func_00239870(u32) asm("_Z13func_00239870j");
typedef void (*Fn_00322908)(u32, u32);
extern SysRoot* dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable asm("dk_obj2d_vtable");
static inline u32 addr_D_00347e60() { return (u32)&dk_sprite_vtable; }
static inline u32 addr_D_00347f98() { return (u32)&dk_obj2d_vtable; }
/*TARGET 0031bfc8*/
void dk__ScisSpriteMessage__dtor_delete(u32 self) asm("_Z34dk__ScisSpriteMessage__dtor_deletej");
void dk__ScisSpriteMessage__dtor_delete(u32 self) {
    u32 s16 = self;
    *(u32 *)s16 = addr_D_00347e60();
    func_00239870(s16 + 24);
    *(u32 *)s16 = addr_D_00347f98();
    SysAllocator* al = dk_obj2d_heap->alloc;
    al->vt->free(al, (void*)s16);
}
}  // namespace n0031bfc8

// 0031c028 (was src/anon/tiny_jal_wrappers_reloc.cpp)
namespace n0031c028 {
u32 func_00239870(u32, u32, u32, u32) asm("_Z13func_00239870jjjj");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable asm("dk_obj2d_vtable");
// Scissored sprite message destructor: tears down its sprite sequence.
/*TARGET 0031c028*/
u32 dk__ScisSpriteMessage__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z27dk__ScisSpriteMessage__dtorjjjj");
u32 dk__ScisSpriteMessage__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, result = 0u, vtable = 0u, self = 0u;
    vtable = (u32)&dk_sprite_vtable;
    self = r4;
    *(u32*)((u32)self + (s32)(0)) = vtable;
    r4 = (u32)((s32)r4 + (24));
    result = func_00239870(r4, r5, r6, r7);
    vtable = (u32)&dk_obj2d_vtable;
    *(u32*)((u32)self + (s32)(0)) = vtable;
    return result;
}
}  // namespace n0031c028

// 0031c068 (was src/anon/batch_w12.cpp)
namespace n0031c068 {
void dk__Sprite__draw(void*) asm("dk__Sprite__draw");
void gif_send_2qw(void*) asm("gif_send_2qw");
void dk__SpriteMessage__drawMessage(void*) asm("dk__SpriteMessage__drawMessage");
void ScisSpriteMessage_draw(u8*) asm("_ZN2dk17ScisSpriteMessage4drawEv");
/*TARGET 0031c068*/
// 002eaaf0: moved to src/anon/unit_002eaa68.cpp

void ScisSpriteMessage_draw(u8* self) asm("_ZN2dk17ScisSpriteMessage4drawEv");
// 002eaaf0: moved to src/anon/unit_002eaa68.cpp

void ScisSpriteMessage_draw(u8* self) {
    dk__Sprite__draw(self);
    gif_send_2qw(self + 448);
    dk__SpriteMessage__drawMessage(self);
    gif_send_2qw(self + 480);
}
}  // namespace n0031c068

// 0031c0a8 (gap; copy of 0x0031a840, was src/anon/tiny.cpp)
namespace n0031c0a8 {
extern u32 dk_obj2d_vtable asm("dk_obj2d_vtable");
/*TARGET 0031c0a8*/
// 0x00316e10: definition moved into src/libgcc/ee-gthr.c

void func_0031c0a8(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031c0a8");
// 0x00316e10: definition moved into src/libgcc/ee-gthr.c

void func_0031c0a8(u32 self, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    *(u32*)((u32)self + (0)) = (u32)&dk_obj2d_vtable;
}
}  // namespace n0031c0a8

// 0031c0b8 (was src/anon/batch_w31.cpp)
namespace n0031c0b8 {
extern void* dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern SysRoot* dk_obj2d_heap asm("dk_obj2d_heap");
// 0x002e8578: definition moved into src/anon/unit_002e7b10.cpp

typedef void (*VFn2)(void*, void*);
/*TARGET 0031c0b8*/
// 0x00314640: definition moved into src/libgcc/_unpack_sf.c

void dk__INFO_BASE__dtor_delete(void** p) asm("dk__INFO_BASE__dtor_delete");
// 0x00314640: definition moved into src/libgcc/_unpack_sf.c

void dk__INFO_BASE__dtor_delete(void** p) {
    *p = dk_obj2d_vtable;
    SysAllocator* al = dk_obj2d_heap->alloc;
    al->vt->free(al, p);
}
}  // namespace n0031c0b8

// 0031c0f8 (was src/anon/batch_w68.cpp)
namespace n0031c0f8 {
typedef void (*VF)(void*);
// 0x002f13b0: definition moved into src/anon/unit_002f12b0.cpp

/* ---- 0031c0f8: destructor body ---- */
extern void* dk_counter_vtable asm("dk_counter_vtable");
extern void* dk_sprite_image_vtable asm("dk_sprite_image_vtable");
extern void* dk_obj2d_vtable asm("dk_obj2d_vtable");
extern SysRoot* dk_obj2d_heap asm("dk_obj2d_heap");
void func_00239870(void*) asm("func_00239870");
void func_002361d0(void*) asm("func_002361d0");
// Deleting destructor of the HUD counter: destroys its 13 sprites, sequence and image,
// then frees the object.
/*TARGET 0031c0f8*/
void dk__COUNTER__dtor_delete(DkCounter* o) asm("dk__COUNTER__dtor_delete");
void dk__COUNTER__dtor_delete(DkCounter* o) {
    o->base.vt = (u32)&dk_counter_vtable;
    if (o->sprites) {
        DkSprite* p = o->sprites + 13;
        DkSprite* end = o->sprites;
    loop:
        if (end == p) goto done;
        p--;
        ((VF*)p->vt)[3](p);
        goto loop;
    }
done:
    func_00239870(&o->seq_1f0);
    o->base30.vt = (u32)&dk_sprite_image_vtable;
    func_002361d0(o->image);
    o->base.vt = o->base30.vt = (u32)&dk_obj2d_vtable;
    SysAllocator* al = dk_obj2d_heap->alloc;
    al->vt->free(al, o);
}
}  // namespace n0031c0f8

// 0031c1b0 (was src/anon/batch_w64.cpp)
namespace n0031c1b0 {
typedef void (*VFn)(void*);
extern char dk_obj2d_vtable[] asm("dk_obj2d_vtable");
// 0x002feb28: definition moved into src/newlib/libc/signal.c

// ---------------------------------------------------------------------------
extern char dk_counter_vtable[] asm("dk_counter_vtable");
extern char dk_sprite_image_vtable[] asm("dk_sprite_image_vtable");
void func_00239870(u8*) asm("func_00239870");
void func_002361d0(u8*) asm("func_002361d0");
/*TARGET 0031c1b0*/
// Destructor: destroys the 13-element member array (408 bytes each) back to front.
void dk__COUNTER__dtor(DkCounter* p) asm("dk__COUNTER__dtor");
// Destructor: destroys the 13-element member array (408 bytes each) back to front.
void dk__COUNTER__dtor(DkCounter* p) {
    p->base.vt = (u32)dk_counter_vtable;
    if (p->sprites != 0) {
        DkSprite* e = p->sprites + 13;
        for (;;) {
            if (p->sprites == e) break;
            e--;
            ((VFn*)e->vt)[3](e);
        }
    }
    func_00239870((u8*)&p->seq_1f0);
    p->base30.vt = (u32)dk_sprite_image_vtable;
    func_002361d0(p->image);
    p->base30.vt = (u32)dk_obj2d_vtable;
    p->base.vt = (u32)dk_obj2d_vtable;
}
}  // namespace n0031c1b0

// 0031c248 (was src/anon/batch_w56.cpp)
namespace n0031c248 {
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 dk_information_window_vtable[] asm("dk_information_window_vtable");
void func_00239870(void*) asm("func_00239870");
void dk__Obj2D__dtor_base(void*) asm("dk__Obj2D__dtor_base");
// Information window destructor: tears down the cursor and window sprites.
/*TARGET 0031c248*/
void dk__INFORMATION_WINDOW__dtor(DkInfoWindow* p) asm("dk__INFORMATION_WINDOW__dtor");
void dk__INFORMATION_WINDOW__dtor(DkInfoWindow* p)
{
    p->base.vt = (u32)dk_information_window_vtable;
    p->cursor.vt = (u32)dk_sprite_vtable;
    func_00239870(&p->cursor.seq);
    DkSprite* b = &p->window.sprite;
    p->cursor.vt = (u32)dk_obj2d_vtable;
    b->vt = (u32)dk_sprite_vtable;
    func_00239870(&b->seq);
    dk__Obj2D__dtor_base(b);
    p->base.vt = (u32)dk_obj2d_vtable;
}
}  // namespace n0031c248

// 0031c2c8 (was src/anon/batch_w228.cpp)
namespace n0031c2c8 {
struct Obj { void** vt; };
struct Hold { u32 pad[5]; Obj* o; };
extern char dk_information_window_vtable[] asm("dk_information_window_vtable");
extern char dk_sprite_vtable[] asm("dk_sprite_vtable");
extern char dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern SysRoot* dk_obj2d_heap asm("dk_obj2d_heap");
void func_00239870(void*) asm("func_00239870");
void dk__Obj2D__dtor_base(void*) asm("dk__Obj2D__dtor_base");
/*TARGET 0031c2c8*/
// 0x002bd8f8: definition moved into src/anon/unit_002bc978.cpp

void dk__INFORMATION_WINDOW__dtor_delete(DkInfoWindow* p) asm("dk__INFORMATION_WINDOW__dtor_delete");
void dk__INFORMATION_WINDOW__dtor_delete(DkInfoWindow* p) {
    p->base.vt = (u32)dk_information_window_vtable;
    p->cursor.vt = (u32)dk_sprite_vtable;
    func_00239870(&p->cursor.seq);
    DkSprite* q = &p->window.sprite;
    q->vt = (u32)dk_sprite_vtable;
    p->cursor.vt = (u32)dk_obj2d_vtable;
    func_00239870(&q->seq);
    dk__Obj2D__dtor_base(q);
    p->base.vt = (u32)dk_obj2d_vtable;

    SysAllocator* al = dk_obj2d_heap->alloc;
    al->vt->free(al, p);
}
}  // namespace n0031c2c8

// 0031c368 (was src/anon/batch_w83.cpp)
namespace n0031c368 {
// 0x002febb0: definition moved into src/newlib/libc/signal.c

extern u32 dk_timer_vtable[] asm("dk_timer_vtable");
extern u32 dk_sprite_image_vtable[] asm("dk_sprite_image_vtable");
extern u32 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern SysRoot* dk_obj2d_heap asm("dk_obj2d_heap");
void func_00239870(void*) asm("func_00239870");
void func_002361d0(void*) asm("func_002361d0");
// Deleting destructor of the HUD timer: releases its digit sprites and image, then frees
// it.
/*TARGET 0031c368*/
void dk__TIMER__dtor_delete(DkTimer* p) asm("dk__TIMER__dtor_delete");
void dk__TIMER__dtor_delete(DkTimer* p) {
    p->base.vt = (u32)dk_timer_vtable;
    func_00239870(&p->seq_1840);
    if (p->sprites_b) {
        DkSprite* e = (p->sprites_b + 4);
        for (;;) {
            if (p->sprites_b == e) break;
            --e;
            ((void (**)(DkSprite*))e->vt)[3](e);
        }
    }
    if (p->digits) {
        DkSprite* e = (p->digits + 10);
        for (;;) {
            if (p->digits == e) break;
            --e;
            ((void (**)(DkSprite*))e->vt)[3](e);
        }
    }
    p->base30.vt = (u32)dk_sprite_image_vtable;
    func_002361d0(p->image);
    p->base30.vt = (u32)dk_obj2d_vtable;
    p->base.vt = (u32)dk_obj2d_vtable;
    SysAllocator* al = dk_obj2d_heap->alloc;
    al->vt->free(al, p);
}
}  // namespace n0031c368

// 0031c450 (was src/anon/batch_wcx2.cpp)
namespace n0031c450 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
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
struct E31c450;
struct EV31c450 { void* f[3]; void (*dtor)(E31c450*); };
struct E31c450 { EV31c450* vt; u8 pad[404]; };
struct O31c450 { u32 vt; u8 pad4[44]; u32 vt2; u8 pad34[28]; u8 m50[416]; E31c450 b[10]; E31c450 a[4]; u8 m1840[4]; };
extern u8 D_0034a5b0_31c450[] asm("dk_timer_vtable");
extern u8 D_00347e80_31c450[] asm("dk_sprite_image_vtable");
extern u8 D_00347f98_31c450[] asm("dk_obj2d_vtable");
void func_00239870(u8*) asm("func_00239870");
void func_002361d0(u8*) asm("func_002361d0");
static inline __attribute__((always_inline)) void DelA31c450(O31c450* o)
{
    if ((u8*)o + 4576 != 0) {
        E31c450* p = o->a + 4;
        E31c450* b = o->a;
        for (;;) {
            if (b == p) break;
            --p;
            p->vt->dtor(p);
        }
    }
}
static inline __attribute__((always_inline)) void DelB31c450(O31c450* o)
{
    if ((u8*)o + 496 != 0) {
        E31c450* p = o->b + 10;
        E31c450* b = o->b;
        for (;;) {
            if (b == p) break;
            --p;
            p->vt->dtor(p);
        }
    }
}
// Timer display destructor: tears down its sequences and sprites.
/*TARGET 0031c450*/
void dk__TIMER__dtor(O31c450* o) asm("dk__TIMER__dtor");
void dk__TIMER__dtor(O31c450* o)
{
    o->vt = (u32)D_0034a5b0_31c450;
    func_00239870(o->m1840);
    DelA31c450(o);
    DelB31c450(o);
    o->vt2 = (u32)D_00347e80_31c450;
    func_002361d0(o->m50);
    o->vt2 = (u32)D_00347f98_31c450;
    o->vt = (u32)D_00347f98_31c450;
}
}  // namespace n0031c450

// 0031c518 (was src/anon/batch_wcx.cpp)
namespace n0031c518 {
typedef void (*VFn)(void*);
void func_00239870(u8*) asm("func_00239870");
extern u8 dk_mission_gauge_vtable[] asm("dk_mission_gauge_vtable");
extern u8 dk_sprite_image_vtable[] asm("dk_sprite_image_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern SysRoot* dk_obj2d_heap asm("dk_obj2d_heap");
void func_002361d0(u8*) asm("func_002361d0");
typedef void (*FreeFn)(u8*, u8*);
// Deleting destructor of a mission gauge display: destroys its 5 sprites, its sequence
// and image, and frees the object.
/*TARGET 0031c518*/
void dk__MISSION_GAUGE__dtor_delete(DkMissionGauge* p) asm("dk__MISSION_GAUGE__dtor_delete");
void dk__MISSION_GAUGE__dtor_delete(DkMissionGauge* p)
{
    p->base.vt = (u32)dk_mission_gauge_vtable;
    if (p->sprites != 0) {
        DkSprite* q = p->sprites + 5;
        DkSprite* a = p->sprites;
    loop840:
        if (a == q) goto done840;
        q--;
        ((VFn*)q->vt)[3](q);
        goto loop840;
    }
done840:
    func_00239870((u8*)&p->seq_1f0);
    p->base30.vt = (u32)dk_sprite_image_vtable;
    func_002361d0(p->image);
    p->base30.vt = (u32)dk_obj2d_vtable;
    p->base.vt = (u32)dk_obj2d_vtable;
    SysAllocator* al = dk_obj2d_heap->alloc;
    al->vt->free(al, p);
}
}  // namespace n0031c518

// 0031c5d0 (was src/anon/batch_w227.cpp)
namespace n0031c5d0 {
extern void func_00239870(void*) asm("func_00239870");
extern void func_002361d0(void*) asm("func_002361d0");
extern u8 dk_mission_gauge_vtable[] asm("dk_mission_gauge_vtable");
extern u8 dk_sprite_image_vtable[] asm("dk_sprite_image_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
// Destructor of the mission gauge: destroys its 5 sprites, sequence and image, and
// resets to the base 2D object vtable.
/*TARGET 0031c5d0*/
void dk__MISSION_GAUGE__dtor(DkMissionGauge* t) asm("dk__MISSION_GAUGE__dtor");
void dk__MISSION_GAUGE__dtor(DkMissionGauge* t) {
    t->base.vt = (u32)dk_mission_gauge_vtable;
    if (t->sprites != 0) {
        DkSprite* p = t->sprites + 5;
        DkSprite* q = t->sprites;
    top:
        if (q == p) goto out;
        p--;
        ((void(*)(void*))((u32*)p->vt)[3])(p);
        goto top;
    }
out:
    func_00239870(&t->seq_1f0);
    t->base30.vt = (u32)dk_sprite_image_vtable;
    func_002361d0(t->image);
    t->base30.vt = (u32)dk_obj2d_vtable;
    t->base.vt = (u32)dk_obj2d_vtable;
}
}  // namespace n0031c5d0

// 0031c668 (was src/anon/batch_w58.cpp)
namespace n0031c668 {
struct VObj { void** vt; };
typedef void (*VFn)(void*);
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
void func_00239870(void*) asm("func_00239870");
// Destructor: 7 344-byte members destroyed in reverse through their vtables.
extern u8 dk_get_munny_vtable[] asm("dk_get_munny_vtable");
// Munny pickup display destructor: destroys the 7 digit sequences and its sprite parts.
/*TARGET 0031c668*/
void dk__GET_MUNNY__dtor(DkInfoNumber* p) asm("dk__GET_MUNNY__dtor");
void dk__GET_MUNNY__dtor(DkInfoNumber* p) {
    p->base.vt = (u32)dk_get_munny_vtable;
    if (p->seqs != 0) {
        YiSequence* e = p->seqs + 7;
        for (;;) {
            if (p->seqs == e) break;
            e--;
            (*(void (**)(YiSequence*))e->vt)(e);
        }
    }
    p->sprite.vt = (u32)dk_sprite_vtable;
    func_00239870((u8*)&p->sprite.seq);
    p->sprite.vt = (u32)dk_obj2d_vtable;
    p->base.vt = (u32)dk_obj2d_vtable;
}
}  // namespace n0031c668

// 0031c6f8 (was src/anon/batch_wcx.cpp)
namespace n0031c6f8 {
typedef void (*VFn)(u8*);
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern SysRoot* dk_obj2d_heap asm("dk_obj2d_heap");
void func_00239870(u8*) asm("func_00239870");
typedef void (*FreeFn)(u8*, u8*);
extern u8 dk_get_munny_vtable[] asm("dk_get_munny_vtable");
// Deleting destructor of the "got munny" display: destroys its 7 number sequences and
// sprite, then frees the object.
/*TARGET 0031c6f8*/
void dk__GET_MUNNY__dtor_delete(DkInfoNumber* p) asm("dk__GET_MUNNY__dtor_delete");
void dk__GET_MUNNY__dtor_delete(DkInfoNumber* p) {
    p->base.vt = (u32)dk_get_munny_vtable;
    if (p->seqs != 0) {
        YiSequence* q = p->seqs + 7;
        YiSequence* a = p->seqs;
    loop:
        if (a == q) goto done;
        q--;
        (*(void (**)(YiSequence*))q->vt)(q);
        goto loop;
    }
done:
    p->sprite.vt = (u32)dk_sprite_vtable;
    func_00239870((u8*)&p->sprite.seq);
    p->sprite.vt = (u32)dk_obj2d_vtable;
    p->base.vt = (u32)dk_obj2d_vtable;
    SysAllocator* al = dk_obj2d_heap->alloc;
    al->vt->free(al, p);
}
}  // namespace n0031c6f8

// 0031c7a8 (was src/anon/batch_w59.cpp)
namespace n0031c7a8 {
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
// 0x00313bc0: definition moved into src/libgcc/_sf_to_usi.c

// --- 0031c7a8
// Destructor: destroy the 7-element member array (344-byte elements, virtual
// dtor) back to front, then the base subobjects.
extern u8 dk_next_exp_vtable[] asm("dk_next_exp_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
void func_00239870(u8*) asm("func_00239870");
// Next experience display destructor: destroys the 7 digit sequences and its sprite
// parts.
/*TARGET 0031c7a8*/
void dk__NEXT_EXP__dtor(DkInfoNumber* p) asm("dk__NEXT_EXP__dtor");
void dk__NEXT_EXP__dtor(DkInfoNumber* p) {
    p->base.vt = (u32)dk_next_exp_vtable;
    if (p->seqs != 0) {
        YiSequence* e = p->seqs + 7;
        for (;;) {
            if (p->seqs == e) break;
            e--;
            (*(void (**)(YiSequence*))e->vt)(e);
        }
    }
    p->sprite.vt = (u32)dk_sprite_vtable;
    func_00239870((u8*)&p->sprite.seq);
    p->sprite.vt = (u32)dk_obj2d_vtable;
    p->base.vt = (u32)dk_obj2d_vtable;
}
}  // namespace n0031c7a8

// 0031c838 (was src/anon/batch_wcx.cpp)
namespace n0031c838 {
typedef void (*VFn)(u8*);
typedef void (*FreeFn)(u8*, u8*);
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern SysRoot* dk_obj2d_heap asm("dk_obj2d_heap");
void func_00239870(u8*) asm("func_00239870");
extern u8 dk_next_exp_vtable[] asm("dk_next_exp_vtable");
// Deleting destructor of the "next EXP" display: destroys its 7 number sequences and
// sprite, then frees the object.
/*TARGET 0031c838*/
void dk__NEXT_EXP__dtor_delete(DkInfoNumber* p) asm("dk__NEXT_EXP__dtor_delete");
void dk__NEXT_EXP__dtor_delete(DkInfoNumber* p) {
    p->base.vt = (u32)dk_next_exp_vtable;
    if (p->seqs != 0) {
        YiSequence* q = p->seqs + 7;
        YiSequence* a = p->seqs;
    loop:
        if (a == q) goto done;
        q--;
        (*(void (**)(YiSequence*))q->vt)(q);
        goto loop;
    }
done:
    p->sprite.vt = (u32)dk_sprite_vtable;
    func_00239870((u8*)&p->sprite.seq);
    p->sprite.vt = (u32)dk_obj2d_vtable;
    p->base.vt = (u32)dk_obj2d_vtable;
    SysAllocator* al = dk_obj2d_heap->alloc;
    al->vt->free(al, p);
}
}  // namespace n0031c838

// 0031c8e8 (was src/anon/batch_w13.cpp)
namespace n0031c8e8 {
void func_00239870(void*) asm("func_00239870");
u8 dk__Obj2D__dtor_base(void*) asm("dk__Obj2D__dtor_base");
extern void (*yi_mcard_command_table[])(void) asm("yi_mcard_command_table");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
/*TARGET 0031c8e8*/
// 0x00304db0: definition moved into src/newlib/libc/s_isnan.c

u8 obj_dtor_parts_b(void** p) asm("obj_dtor_parts_b");
// 0x00304db0: definition moved into src/newlib/libc/s_isnan.c

u8 obj_dtor_parts_b(void** p) {
    *p = &dk_sprite_vtable;
    func_00239870((u8*)p + 24);
    return dk__Obj2D__dtor_base(p);
}
}  // namespace n0031c8e8

// 0031c928 (was src/anon/batch_w25.cpp)
namespace n0031c928 {
struct VObj { void (**vt)(...); };
typedef void (*VFn)(void*, void*);
// 0x002edf28: definition moved into src/anon/unit_002ecdb0.cpp

extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
extern SysRoot* dk_obj2d_heap asm("dk_obj2d_heap");
void func_00239870(void*) asm("func_00239870");
void dk__Obj2D__dtor_base(void*) asm("dk__Obj2D__dtor_base");
/*TARGET 0031c928*/
void levelup_info_dtor_delete(u32* o) asm("levelup_info_dtor_delete");
void levelup_info_dtor_delete(u32* o) {
    o[0] = (u32)&dk_sprite_vtable;
    func_00239870(o + 6);
    dk__Obj2D__dtor_base(o);
    SysAllocator* al = dk_obj2d_heap->alloc;
    al->vt->free(al, o);
}
}  // namespace n0031c928

// 0031c980 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n0031c980 {
// set_vtbl_3486a8_b
u32 dk__Sprite__dtor_3(u32, u32, u32, u32) asm("_Z18dk__Sprite__dtor_3jjjj");
extern u8 dk_sprite_message_vtable asm("dk_sprite_message_vtable");
/*TARGET 0031c980*/
u32 levelup_info_opt_summon_dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z28levelup_info_opt_summon_dtorjjjj");
u32 levelup_info_opt_summon_dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, result, vtable;
    vtable = (u32)&dk_sprite_message_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = vtable;
    u32 (*fp_call4_0031cd50)(u32, u32, u32, u32) = dk__Sprite__dtor_3;
    result = fp_call4_0031cd50(r4, r5, r6, r7);
    return result;
}
}  // namespace n0031c980

// 0031c9a8 (was src/anon/batch_w25.cpp)
namespace n0031c9a8 {
struct VObj { void (**vt)(...); };
typedef void (*VFn)(void*, void*);
extern u8 dk_sprite_message_vtable asm("dk_sprite_message_vtable");
extern SysRoot* dk_obj2d_heap asm("dk_obj2d_heap");
void dk__Sprite__dtor_3(void*) asm("dk__Sprite__dtor_3");
/*TARGET 0031c9a8*/
void levelup_info_opt_summon_dtor_delete(u32* o) asm("levelup_info_opt_summon_dtor_delete");
void levelup_info_opt_summon_dtor_delete(u32* o) {
    o[0] = (u32)&dk_sprite_message_vtable;
    dk__Sprite__dtor_3(o);
    SysAllocator* al = dk_obj2d_heap->alloc;
    al->vt->free(al, o);
}
}  // namespace n0031c9a8

// 0031c9f8 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n0031c9f8 {
// set_vtbl_3486a8_b
u32 dk__Sprite__dtor_3(u32, u32, u32, u32) asm("_Z18dk__Sprite__dtor_3jjjj");
extern u8 dk_sprite_message_vtable asm("dk_sprite_message_vtable");
/*TARGET 0031c9f8*/
u32 levelup_info_no_sub_dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z24levelup_info_no_sub_dtorjjjj");
u32 levelup_info_no_sub_dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, result, vtable;
    vtable = (u32)&dk_sprite_message_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = vtable;
    u32 (*fp_call4_0031cd50)(u32, u32, u32, u32) = dk__Sprite__dtor_3;
    result = fp_call4_0031cd50(r4, r5, r6, r7);
    return result;
}
}  // namespace n0031c9f8

// 0031ca20 (was src/anon/batch_w26.cpp)
namespace n0031ca20 {
// ee_intr_get_enable
void dk__Sprite__dtor_3(void*) asm("dk__Sprite__dtor_3");
extern u8 dk_sprite_message_vtable[] asm("dk_sprite_message_vtable");
extern SysRoot* dk_obj2d_heap asm("dk_obj2d_heap");
struct Obj { void (**vt)(Obj*); };
/*TARGET 0031ca20*/
// 0x002fdf30: definition moved into src/newlib/libc/mlock.c

void levelup_info_no_sub_dtor_delete(u8* o) asm("levelup_info_no_sub_dtor_delete");
// 0x002fdf30: definition moved into src/newlib/libc/mlock.c

void levelup_info_no_sub_dtor_delete(u8* o) {
    *(u8**)o = dk_sprite_message_vtable;
    dk__Sprite__dtor_3(o);
    SysAllocator* al = dk_obj2d_heap->alloc;
    al->vt->free(al, o);
}
}  // namespace n0031ca20

// 0031ca70 (was src/anon/batch_wcx2.cpp)
namespace n0031ca70 {
struct AVt31ca70 { void* alloc; void (*free)(void* self, void* p); };
struct AO31ca70 { AVt31ca70* vt; };
struct H31ca70 { u8 pad[20]; AO31ca70* al; };
union HU31ca70 { H31ca70* h; u32 u; };
extern HU31ca70 D_00347f80_31ca70 asm("dk_obj2d_heap");
extern u8 D_0034a700_31ca70[] asm("dk_levelup_info_vtable");
extern u8 D_00347f98_31ca70[] asm("dk_obj2d_vtable");
struct E31ca70 { u8 d[600]; };
void levelup_info_no_sub_dtor(E31ca70*) asm("levelup_info_no_sub_dtor");
void levelup_info_opt_summon_dtor(E31ca70*) asm("levelup_info_opt_summon_dtor");
void obj_dtor_parts_b(E31ca70*) asm("obj_dtor_parts_b");
struct MA31ca70 { u8 hdr[8]; E31ca70 e[16]; };
struct MB31ca70 { u8 hdr[8]; E31ca70 e[4]; };
struct O31ca70 { u32 vt; u8 pad[32]; MA31ca70 a; u8 p2[12]; MB31ca70 b; u8 p3[12]; MB31ca70 c; };
#define DEL31ca70(name, M, n, fn) \
static inline __attribute__((always_inline)) void name(M* m) \
{ \
    if (m->e != 0) { E31ca70* p = m->e + n; E31ca70* b = m->e; for (;;) { if (b == p) break; --p; fn(p); } } \
}
DEL31ca70(DelC31ca70, MB31ca70, 4, levelup_info_no_sub_dtor)
DEL31ca70(DelB31ca70, MB31ca70, 4, levelup_info_opt_summon_dtor)
DEL31ca70(DelA31ca70, MA31ca70, 16, obj_dtor_parts_b)
#undef DEL31ca70
// Level up info HUD destructor: frees its three parts and the object.
/*TARGET 0031ca70*/
void dk__LEVELUP_INFO__dtor_delete(O31ca70* o) asm("dk__LEVELUP_INFO__dtor_delete");
void dk__LEVELUP_INFO__dtor_delete(O31ca70* o)
{
    o->vt = (u32)D_0034a700_31ca70;
    DelC31ca70(&o->c);
    DelB31ca70(&o->b);
    DelA31ca70(&o->a);
    o->vt = (u32)D_00347f98_31ca70;
    AO31ca70* al = D_00347f80_31ca70.h->al;
    al->vt->free(al, o);
}
}  // namespace n0031ca70

// 0031cb58 (was src/anon/batch_w88.cpp)
namespace n0031cb58 {
void levelup_info_no_sub_dtor(u8*) asm("levelup_info_no_sub_dtor");
void levelup_info_opt_summon_dtor(u8*) asm("levelup_info_opt_summon_dtor");
void obj_dtor_parts_b(u8*) asm("obj_dtor_parts_b");
extern u8 dk_levelup_info_vtable[] asm("dk_levelup_info_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
// 002ef258: moved to src/anon/unit_002ef1f8.cpp

static inline void Dtor1cb58a(u8* self) {
    if (self + 8 != 0) {
        u8* e = self + 2408;
    l:
        if (self + 8 != e) { e -= 600; levelup_info_no_sub_dtor(e); goto l; }
    }
}
static inline void Dtor1cb58b(u8* self) {
    if (self + 8 != 0) {
        u8* e = self + 2408;
    l:
        if (self + 8 != e) { e -= 600; levelup_info_opt_summon_dtor(e); goto l; }
    }
}
static inline void Dtor1cb58c(u8* self) {
    if (self + 8 != 0) {
        u8* e = self + 9608;
    l:
        if (self + 8 != e) { e -= 600; obj_dtor_parts_b(e); goto l; }
    }
}
/*TARGET 0031cb58*/
void dk__LEVELUP_INFO__dtor(u8* o) asm("dk__LEVELUP_INFO__dtor");
void dk__LEVELUP_INFO__dtor(u8* o) {
    *(u32*)o = (u32)dk_levelup_info_vtable;
    Dtor1cb58a(o + 12076);
    Dtor1cb58b(o + 9656);
    Dtor1cb58c(o + 36);
    *(u32*)o = (u32)dk_obj2d_vtable;
}
}  // namespace n0031cb58

// 0031cc28 (was src/anon/misc_3.cpp)
namespace n0031cc28 {
/*TARGET 0031cc28*/
void func_0031cc28(void* self) asm("_ZN9W1637TabAIvE5ClearEv");  // the out-of-line W1637Tab Clear() of unit_00169398.cpp
void func_0031cc28(void* self) { ((W1637TabView*)self)->v[0] = 0; }
}  // namespace n0031cc28

// 0031cc30 (was src/anon/batch_w1829.cpp)
namespace n0031cc30 {
struct W1829Ent { u8 pad[0x1c4]; void* m4; s32 a2; s32 a1; s32 a5; s32 a6; u8 m1[64]; u8 m2[64]; };
struct W1829R { s32 head; s32 tail; W1829Ent e[16]; };
struct W1829Q { u8 pad[12]; W1829R r; };
void func_00192c90(void*, void*) asm("func_00192c90");
void func_00192b30(void*) asm("func_00192b30");
/*TARGET 0031cc30*/
/* 0031cc30: push an entry onto a 16-slot ring buffer (600-byte entries), copying one or two matrices. */
void ring16_push_matrices(W1829Q* q, s32 a1, s32 a2, void* a3, void* a4, s32 a5, s32 a6) asm("ring16_push_matrices");
/* 0031cc30: push an entry onto a 16-slot ring buffer (600-byte entries), copying one or two matrices. */
void ring16_push_matrices(W1829Q* q, s32 a1, s32 a2, void* matrixA, void* matrixB, s32 a5, s32 a6) {
    W1829R* r = &q->r;
    s32 h = r->head;
    s32 n = (h - r->tail + 16) % 16;
    if (n < 15) {
        r->head = (h + 1) % 16;
        W1829Ent* e = &r->e[h];
        func_00192c90(matrixA, e->m1);
        func_00192b30(matrixA);
        if (matrixB) {
            func_00192c90(matrixB, e->m2);
            func_00192b30(matrixB);
        }
        e->a2 = a2;
        e->m4 = matrixB;
        e->a1 = a1;
        e->a5 = a5;
        e->a6 = a6;
    }
}
}  // namespace n0031cc30

// 0031cd50 (was src/anon/tiny_jal_wrappers_reloc.cpp)
namespace n0031cd50 {
u32 func_00239870(u32, u32, u32, u32) asm("_Z13func_00239870jjjj");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable asm("dk_obj2d_vtable");
// Sprite destructor (third copy): tears down the sequence and resets the vtables down to
// the 2D object base.
/*TARGET 0031cd50*/
u32 dk__Sprite__dtor_3(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z18dk__Sprite__dtor_3jjjj");
u32 dk__Sprite__dtor_3(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, result = 0u, r15 = 0u, r16 = 0u;
    r15 = (u32)&dk_sprite_vtable;
    r16 = r4;
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (24));
    result = func_00239870(r4, r5, r6, r7);
    r15 = (u32)&dk_obj2d_vtable;
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    return result;
}
}  // namespace n0031cd50

// 0031cd90 (was src/anon/batch_w24.cpp)
namespace n0031cd90 {
extern void* dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern void* tz_layout_vtable[] asm("tz_layout_vtable");
void YI__LAYOUT__dtor(u8*) asm("YI__LAYOUT__dtor");
// set_vtbl_36eae8_then_call
void YI__IMAGE_FREEZE__dtor(u8*) asm("YI__IMAGE_FREEZE__dtor");
/*TARGET 0031cd90*/
// set_vtbl_36eac8_then_call
void dk__Layout__dtor(u8* p) asm("dk__Layout__dtor");
// set_vtbl_36eac8_then_call
void dk__Layout__dtor(u8* p) {
    *(void**)p = tz_layout_vtable;
    YI__LAYOUT__dtor(p + 48);  // set_vtbl_36eae8_then_call
    YI__IMAGE_FREEZE__dtor(p + 24);  // set_vtbl_36eac8_then_call
    *(void**)p = dk_obj2d_vtable;
}
}  // namespace n0031cd90

// 0031cdd8 (was src/anon/batch_w27.cpp)
namespace n0031cdd8 {
// 0x002ff918: definition moved into src/newlib/libc/strstr.c



extern u32 tz_layout_vtable asm("tz_layout_vtable");
extern u32 dk_obj2d_vtable asm("dk_obj2d_vtable");
void YI__LAYOUT__dtor(void*) asm("YI__LAYOUT__dtor");
// set_vtbl_36eae8_then_call
void YI__IMAGE_FREEZE__dtor(void*) asm("YI__IMAGE_FREEZE__dtor");
// set_vtbl_36eac8_then_call
void menu_free_if_set(void*) asm("menu_free_if_set");
/*TARGET 0031cdd8*/
void dk__Layout__dtor_delete(u8* p) asm("dk__Layout__dtor_delete");
void dk__Layout__dtor_delete(u8* p) {
    *(void**)p = &tz_layout_vtable;
    YI__LAYOUT__dtor(p + 48);  // set_vtbl_36eae8_then_call
    YI__IMAGE_FREEZE__dtor(p + 24);  // set_vtbl_36eac8_then_call
    *(void**)p = &dk_obj2d_vtable;
    menu_free_if_set(p);
}
}  // namespace n0031cdd8

// 0031ce28 (gap; copy of 0x0031cd90, was src/anon/batch_w24.cpp)
namespace n0031ce28 {
extern void* dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern void* tz_layout_vtable[] asm("tz_layout_vtable");
void YI__LAYOUT__dtor(u8*) asm("YI__LAYOUT__dtor");
// set_vtbl_36eae8_then_call
void YI__IMAGE_FREEZE__dtor(u8*) asm("YI__IMAGE_FREEZE__dtor");
/*TARGET 0031ce28*/
// set_vtbl_36eac8_then_call
void func_0031ce28(u8* p) asm("func_0031ce28");
// set_vtbl_36eac8_then_call
void func_0031ce28(u8* p) {
    *(void**)p = tz_layout_vtable;
    YI__LAYOUT__dtor(p + 48);  // set_vtbl_36eae8_then_call
    YI__IMAGE_FREEZE__dtor(p + 24);  // set_vtbl_36eac8_then_call
    *(void**)p = dk_obj2d_vtable;
}
}  // namespace n0031ce28

// 0031ce70 (was src/anon/batch_w28.cpp)
namespace n0031ce70 {
// fprintf_stream_va
void YI__LAYOUT__dtor(void*) asm("YI__LAYOUT__dtor");
// set_vtbl_36eae8_then_call
void YI__IMAGE_FREEZE__dtor(void*) asm("YI__IMAGE_FREEZE__dtor");
// set_vtbl_36eac8_then_call
void menu_free_if_set(void*) asm("menu_free_if_set");
extern u8 tz_layout_vtable[] asm("tz_layout_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
/*TARGET 0031ce70*/
// 0x00301550: definition moved into src/newlib/libc/vsprintf.c

void dk__CacheBuffLayout__dtor_delete(u8* p) asm("dk__CacheBuffLayout__dtor_delete");
// 0x00301550: definition moved into src/newlib/libc/vsprintf.c

void dk__CacheBuffLayout__dtor_delete(u8* p) {
    *(void**)p = tz_layout_vtable;
    YI__LAYOUT__dtor(p + 48);  // set_vtbl_36eae8_then_call
    YI__IMAGE_FREEZE__dtor(p + 24);  // set_vtbl_36eac8_then_call
    *(void**)p = dk_obj2d_vtable;
    menu_free_if_set(p);
}
}  // namespace n0031ce70

// 0031cec0 (was src/anon/batch_w35.cpp)
namespace n0031cec0 {
// 0x002f1808: definition moved into src/anon/unit_002f17e0.cpp

extern u8 dk_face_vtable[] asm("dk_face_vtable");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern void* dk_obj2d_vtable[] asm("dk_obj2d_vtable");
void func_002361d0(void*) asm("func_002361d0");
void func_00239870(void*) asm("func_00239870");
/*TARGET 0031cec0*/
void dk__FACE__dtor(u8* p) asm("dk__FACE__dtor");
void dk__FACE__dtor(u8* p) {
    *(void**)p = dk_face_vtable;
    func_002361d0(p + 416);
    *(void**)p = dk_sprite_vtable;
    func_00239870(p + 24);
    *(void***)p = dk_obj2d_vtable;
}
}  // namespace n0031cec0

// 0031cf18 (was src/anon/batch_w38.cpp)
namespace n0031cf18 {
// 002f0af0: moved to src/naka/libkn/trapfunctions.cpp

extern void* dk_face_vtable[] asm("dk_face_vtable");
extern void* dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
void func_002361d0(void*) asm("func_002361d0");
void func_00239870(void*) asm("func_00239870");
typedef void (*VFn2)(void*, void*);
extern SysRoot* dk_obj2d_heap asm("dk_obj2d_heap");
/*TARGET 0031cf18*/
// Destructor body: unwinds the vtables and unregisters from the manager.
void dk__FACE__dtor_delete(u8* p) asm("dk__FACE__dtor_delete");
// Destructor body: unwinds the vtables and unregisters from the manager.
void dk__FACE__dtor_delete(u8* p) {
    *(void**)p = dk_face_vtable;
    func_002361d0(p + 416);
    *(void**)p = &dk_sprite_vtable;
    func_00239870(p + 24);
    *(void**)p = dk_obj2d_vtable;
    SysAllocator* al = dk_obj2d_heap->alloc;
    al->vt->free(al, p);
}
}  // namespace n0031cf18

// 0031cf88 (was src/anon/batch_w66.cpp)
namespace n0031cf88 {
extern void* dk_gauge_enemy_vtable[] asm("dk_gauge_enemy_vtable");
extern void* dk_obj2d_vtable[] asm("dk_obj2d_vtable");
struct E408 { void** vt; u8 pad[404]; ~E408() { ((void (*)(E408*))vt[3])(this); } };
struct Base31 { u32 vt; ~Base31() { *(void**)this = dk_obj2d_vtable; } };
struct Obj31c : Base31 {
    u8 pad[44];
    E408 a[6];
    E408 b[32];
    ~Obj31c() { *(void**)this = dk_gauge_enemy_vtable; }
};
/*TARGET 0031cf88*/
// 0x001e2898: definition moved into src/anon/unit_001e0cb8.cpp
void dk__GAUGE_ENEMY__dtor(Obj31c* p) asm("dk__GAUGE_ENEMY__dtor");
// 0x001e2898: definition moved into src/anon/unit_001e0cb8.cpp
void dk__GAUGE_ENEMY__dtor(Obj31c* p) { p->~Obj31c(); }
}  // namespace n0031cf88

// 0031d030 (was src/anon/batch_w86.cpp)
namespace n0031d030 {
struct Elem;
typedef void (*EFn)(Elem*);
struct Elem { EFn* vt; u8 p4[404]; };
struct Obj { u32 vt; u8 p4[44]; Elem a[6]; Elem b[32]; };
struct Alloc;
typedef void (*AFn)(Alloc*, void*);
struct Alloc { AFn* vt; };
struct Sys { u8 p0[20]; Alloc* alloc; };
union SysP { Sys* p; u32 u; };
extern SysP g_sys asm("dk_obj2d_heap");
extern u8 dk_gauge_enemy_vtable[] asm("dk_gauge_enemy_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
// Deleting destructor of the enemy HP gauge: destroys its 32-entry and 6-entry sprite
// arrays back to front, resets to the base 2D object vtable and frees the object.
/*TARGET 0031d030*/
void dk__GAUGE_ENEMY__dtor_delete(Obj* o) asm("dk__GAUGE_ENEMY__dtor_delete");
void dk__GAUGE_ENEMY__dtor_delete(Obj* o)
{
    o->vt = (u32)dk_gauge_enemy_vtable;
    if (o->b) {
        Elem* e = o->b + 32;
    nb:
        if (o->b != e) {
            --e;
            e->vt[3](e);
            goto nb;
        }
    }
    if (o->a) {
        Elem* e = o->a + 6;
    na:
        if (o->a != e) {
            --e;
            e->vt[3](e);
            goto na;
        }
    }
    o->vt = (u32)dk_obj2d_vtable;
    g_sys.p->alloc->vt[1](g_sys.p->alloc, o);
}
}  // namespace n0031d030

// 0031d0f8 (was src/anon/batch_w83.cpp)
namespace n0031d0f8 {
extern u32 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u32 dk_gauge_friend_vtable[] asm("dk_gauge_friend_vtable");
extern u32 dk_gauge_party_vtable[] asm("dk_gauge_party_vtable");
void dk__FACE__dtor(void*) asm("dk__FACE__dtor");
// Destructor of an ally HP gauge: destroys its 5 and 4 element sprite arrays and its
// face icon.
/*TARGET 0031d0f8*/
void dk__GAUGE_FRIEND__dtor(DkObj0034a848* p) asm("dk__GAUGE_FRIEND__dtor");
void dk__GAUGE_FRIEND__dtor(DkObj0034a848* p) {
    p->vt = (u32)dk_gauge_friend_vtable;
    if (p->elems_a10) {
        DkElem250* e = p->elems_a10 + 5;
        for (;;) {
            if (p->elems_a10 == e) break;
            --e;
            ((void (**)(DkElem250*))e->vt)[3](e);
        }
    }
    if (p->elems_394) {
        DkElem19c* e = p->elems_394 + 4;
        for (;;) {
            if (p->elems_394 == e) break;
            --e;
            ((void (**)(DkElem19c*))e->vt)[3](e);
        }
    }
    p->vt = (u32)dk_gauge_party_vtable;
    dk__FACE__dtor(p->face);
    p->vt = (u32)dk_obj2d_vtable;
}
}  // namespace n0031d0f8

// 0031d1b8 (was src/anon/batch_w88.cpp)
namespace n0031d1b8 {
void dk__FACE__dtor(u8*) asm("dk__FACE__dtor");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 dk_gauge_friend_vtable[] asm("dk_gauge_friend_vtable");
extern u8 dk_gauge_party_vtable[] asm("dk_gauge_party_vtable");
extern SysRoot* dk_obj2d_heap asm("dk_obj2d_heap");
typedef void (*Dtor)(u8*);
typedef void (*VF31d1b8)(u8*, u8*);
// Deleting destructor of the ally HP gauge: destroys its 5 and 4 element arrays and its
// face icon, then frees the object.
/*TARGET 0031d1b8*/
void dk__GAUGE_FRIEND__dtor_delete(DkObj0034a848* o) asm("dk__GAUGE_FRIEND__dtor_delete");
void dk__GAUGE_FRIEND__dtor_delete(DkObj0034a848* o) {
    o->vt = (u32)dk_gauge_friend_vtable;
    if (o->elems_a10 != 0) {
        DkElem250* e = o->elems_a10 + 5;
    l1:
        if (o->elems_a10 != e) { e--; ((Dtor*)e->vt)[3]((u8*)e); goto l1; }
    }
    if (o->elems_394 != 0) {
        DkElem19c* e = o->elems_394 + 4;
    l2:
        if (o->elems_394 != e) { e--; ((Dtor*)e->vt)[3]((u8*)e); goto l2; }
    }
    o->vt = (u32)dk_gauge_party_vtable;
    dk__FACE__dtor(o->face);
    o->vt = (u32)dk_obj2d_vtable;
    SysAllocator* al = dk_obj2d_heap->alloc;
    al->vt->free(al, o);
}
}  // namespace n0031d1b8

// 0031d290 (was src/anon/batch_w109.cpp)
namespace n0031d290 {
// 0x002c14e8: definition moved into src/anon/unit_002c10e0.cpp

// ---- f9.cpp
extern void* dk_gauge_player_vtable[] asm("dk_gauge_player_vtable");
extern void* D_00348678[] asm("D_00348678");
extern void* dk_ft4_vtable[] asm("dk_ft4_vtable");
extern void* dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern void* dk_sprite_vtable[] asm("dk_sprite_vtable");
extern void* dk_gauge_party_vtable[] asm("dk_gauge_party_vtable");
void set_vtbl_3486a8_c(u8*) asm("set_vtbl_3486a8_c");
// set_vtbl_3486a8_c
void func_00239870(u8*) asm("func_00239870");
void dk__FACE__dtor(u8*) asm("dk__FACE__dtor");
typedef void (*Dtor31d290)(u8*);
#define DestroyArr31d290(ARR, N) \
    if ((ARR) != 0) { \
        __typeof__(&(ARR)[0]) e = (ARR) + (N); \
        __typeof__(&(ARR)[0]) b = (ARR); \
        for (;;) { \
            if (b == e) break; \
            e--; \
            ((Dtor31d290*)e->vt)[3]((u8*)e); \
        } \
    }
static inline __attribute__((always_inline)) void Body31d290(DkObj0034a920* p) {
    p->vt = (u32)dk_gauge_player_vtable;
    DestroyArr31d290(p->elems_33b0, 4);
    p->vt_3260 = (u32)D_00348678;
    p->vt_3280 = (u32)dk_ft4_vtable;
    set_vtbl_3486a8_c((u8*)&p->vt_3280);  // set_vtbl_3486a8_c
    p->vt_3260 = (u32)dk_obj2d_vtable;
    DestroyArr31d290(p->elems_1a30, 15);
    DestroyArr31d290(p->elems_1390, 2);
    DestroyArr31d290(p->sprites_1054, 2);
    DestroyArr31d290(p->sprites_d24, 2);
    DestroyArr31d290(p->sprites_9f4, 2);
    DestroyArr31d290(p->sprites_6c4, 2);
    p->sprite_52c.vt = (u32)dk_sprite_vtable;
    func_00239870((u8*)&p->sprite_52c.seq);
    p->sprite_52c.vt = (u32)dk_obj2d_vtable;
    p->sprite_394.vt = (u32)dk_sprite_vtable;
    func_00239870((u8*)&p->sprite_394.seq);
    p->sprite_394.vt = (u32)dk_obj2d_vtable;
    p->vt = (u32)dk_gauge_party_vtable;
    dk__FACE__dtor(p->face);
    p->vt = (u32)dk_obj2d_vtable;
}
/*TARGET 0031d290*/
// Destructor: resets vtables and destroys the member object arrays (last to first).
void dk__GAUGE_PLAYER__dtor(DkObj0034a920* p) asm("dk__GAUGE_PLAYER__dtor");
// Destructor: resets vtables and destroys the member object arrays (last to first).
void dk__GAUGE_PLAYER__dtor(DkObj0034a920* p) {
    Body31d290(p);
}
}  // namespace n0031d290

// 0031d490 (was src/anon/batch_w109.cpp)
namespace n0031d490 {
// 0x002c14e8: definition moved into src/anon/unit_002c10e0.cpp

// ---- f9.cpp
extern void* dk_gauge_player_vtable[] asm("dk_gauge_player_vtable");
extern void* D_00348678[] asm("D_00348678");
extern void* dk_ft4_vtable[] asm("dk_ft4_vtable");
extern void* dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern void* dk_sprite_vtable[] asm("dk_sprite_vtable");
extern void* dk_gauge_party_vtable[] asm("dk_gauge_party_vtable");
void set_vtbl_3486a8_c(u8*) asm("set_vtbl_3486a8_c");
// set_vtbl_3486a8_c
void func_00239870(u8*) asm("func_00239870");
void dk__FACE__dtor(u8*) asm("dk__FACE__dtor");
typedef void (*Dtor31d290)(u8*);
#define DestroyArr31d290(ARR, N) \
    if ((ARR) != 0) { \
        __typeof__(&(ARR)[0]) e = (ARR) + (N); \
        __typeof__(&(ARR)[0]) b = (ARR); \
        for (;;) { \
            if (b == e) break; \
            e--; \
            ((Dtor31d290*)e->vt)[3]((u8*)e); \
        } \
    }
static inline __attribute__((always_inline)) void Body31d290(DkObj0034a920* p) {
    p->vt = (u32)dk_gauge_player_vtable;
    DestroyArr31d290(p->elems_33b0, 4);
    p->vt_3260 = (u32)D_00348678;
    p->vt_3280 = (u32)dk_ft4_vtable;
    set_vtbl_3486a8_c((u8*)&p->vt_3280);  // set_vtbl_3486a8_c
    p->vt_3260 = (u32)dk_obj2d_vtable;
    DestroyArr31d290(p->elems_1a30, 15);
    DestroyArr31d290(p->elems_1390, 2);
    DestroyArr31d290(p->sprites_1054, 2);
    DestroyArr31d290(p->sprites_d24, 2);
    DestroyArr31d290(p->sprites_9f4, 2);
    DestroyArr31d290(p->sprites_6c4, 2);
    p->sprite_52c.vt = (u32)dk_sprite_vtable;
    func_00239870((u8*)&p->sprite_52c.seq);
    p->sprite_52c.vt = (u32)dk_obj2d_vtable;
    p->sprite_394.vt = (u32)dk_sprite_vtable;
    func_00239870((u8*)&p->sprite_394.seq);
    p->sprite_394.vt = (u32)dk_obj2d_vtable;
    p->vt = (u32)dk_gauge_party_vtable;
    dk__FACE__dtor(p->face);
    p->vt = (u32)dk_obj2d_vtable;
}
extern SysRoot* dk_obj2d_heap asm("dk_obj2d_heap");
/*TARGET 0031d490*/
// Deleting destructor: same, then frees through the global allocator.
void dk__GAUGE_PLAYER__dtor_delete(DkObj0034a920* p) asm("dk__GAUGE_PLAYER__dtor_delete");
// Deleting destructor: same, then frees through the global allocator.
void dk__GAUGE_PLAYER__dtor_delete(DkObj0034a920* p) {
    Body31d290(p);
      // keeps the final vtable store ahead of the allocator lookup
    SysAllocator* al = dk_obj2d_heap->alloc;
    al->vt->free(al, p);
}
}  // namespace n0031d490

// 0031d6b0 (was src/anon/tiny.cpp)
namespace n0031d6b0 {
extern u32 dk_rect_param_base_vtable asm("dk_rect_param_base_vtable");
/*TARGET 0031d6b0*/
void set_vtbl_3486a8_c(u32 self, u32 a1, u32 a2, u32 a3) asm("_Z17set_vtbl_3486a8_cjjjj");
void set_vtbl_3486a8_c(u32 self, u32 a1, u32 a2, u32 a3) {  // set_vtbl_3486a8_c
    (void)a1;
    (void)a2;
    (void)a3;
    *(u32*)((u32)self + (0)) = (u32)&dk_rect_param_base_vtable;
}
}  // namespace n0031d6b0

// 0031d6c0 (was src/anon/tiny_jal_wrappers_reloc.cpp)
namespace n0031d6c0 {
u32 func_00239870(u32, u32, u32, u32) asm("_Z13func_00239870jjjj");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable asm("dk_obj2d_vtable");
// Single gauge destructor: tears down its sprite sequence.
/*TARGET 0031d6c0*/
u32 dk__GAUGE_ONE__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z19dk__GAUGE_ONE__dtorjjjj");
u32 dk__GAUGE_ONE__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, result = 0u, r15 = 0u, r16 = 0u;
    r15 = (u32)&dk_sprite_vtable;
    r16 = r4;
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (24));
    result = func_00239870(r4, r5, r6, r7);
    r15 = (u32)&dk_obj2d_vtable;
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    return result;
}
}  // namespace n0031d6c0

// 0031d700 (was src/anon/auto200_999.cpp)
namespace n0031d700 {
void func_00239870(u32) asm("_Z13func_00239870j");
typedef void (*Fn_00322908)(u32, u32);
extern SysRoot* dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable asm("dk_obj2d_vtable");
static inline u32 addr_D_00347e60() { return (u32)&dk_sprite_vtable; }
static inline u32 addr_D_00347f98() { return (u32)&dk_obj2d_vtable; }
/*TARGET 0031d700*/
void dk__GAUGE_ONE__dtor_delete(u32 self) asm("_Z26dk__GAUGE_ONE__dtor_deletej");
void dk__GAUGE_ONE__dtor_delete(u32 self) {
    u32 s16 = self;
    *(u32 *)s16 = addr_D_00347e60();
    func_00239870(s16 + 24);
    *(u32 *)s16 = addr_D_00347f98();
    SysAllocator* al = dk_obj2d_heap->alloc;
    al->vt->free(al, (void*)s16);
}
}  // namespace n0031d700

// 0031d760 (gap; copy of 0x0031a840, was src/anon/tiny.cpp)
namespace n0031d760 {
extern u32 dk_obj2d_vtable asm("dk_obj2d_vtable");
/*TARGET 0031d760*/
// 0x00316e10: definition moved into src/libgcc/ee-gthr.c

void func_0031d760(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031d760");
// 0x00316e10: definition moved into src/libgcc/ee-gthr.c

void func_0031d760(u32 self, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    *(u32*)((u32)self + (0)) = (u32)&dk_obj2d_vtable;
}
}  // namespace n0031d760

// 0031d770 (was src/anon/batch_w32.cpp)
namespace n0031d770 {
extern void* dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern SysRoot* dk_obj2d_heap asm("dk_obj2d_heap");
// 0x00314b38: definition moved into src/libsupc++/eh_personality.cpp

struct VObj { void** vt; };
/*TARGET 0031d770*/
void dk__BILLBOARD_BASE__dtor_delete(void** p) asm("dk__BILLBOARD_BASE__dtor_delete");
void dk__BILLBOARD_BASE__dtor_delete(void** p) {
    *(void**)p = dk_obj2d_vtable;
    SysAllocator* al = dk_obj2d_heap->alloc;
    al->vt->free(al, p);
}
}  // namespace n0031d770

// 0031d7b0 (gap; copy of 0x0031a840, was src/anon/tiny.cpp)
namespace n0031d7b0 {
extern u32 dk_obj2d_vtable asm("dk_obj2d_vtable");
/*TARGET 0031d7b0*/
// 0x00316e10: definition moved into src/libgcc/ee-gthr.c

void func_0031d7b0(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031d7b0");
// 0x00316e10: definition moved into src/libgcc/ee-gthr.c

void func_0031d7b0(u32 self, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    *(u32*)((u32)self + (0)) = (u32)&dk_obj2d_vtable;
}
}  // namespace n0031d7b0

// 0031d7c0 (was src/anon/batch_w33.cpp)
namespace n0031d7c0 {
// 0x00316f70: definition moved into src/libgcc/unwind-dw2.c

struct VObj31d { void** vt; };
struct Mgr31d { u8 pad[20]; VObj31d* o; };
extern void* dk_obj2d_heap asm("dk_obj2d_heap");
extern void* dk_obj2d_vtable[] asm("dk_obj2d_vtable");
/*TARGET 0031d7c0*/
void dk__BILLBOARD_GUIDE__dtor_delete(void** p) asm("dk__BILLBOARD_GUIDE__dtor_delete");
void dk__BILLBOARD_GUIDE__dtor_delete(void** p) {
    *p = dk_obj2d_vtable;
    VObj31d* o = ((Mgr31d*)dk_obj2d_heap)->o;
    ((void (*)(VObj31d*, void*))o->vt[1])(o, p);
}
}  // namespace n0031d7c0

// 0031d800 (was src/anon/tiny_jal_wrappers_reloc.cpp)
namespace n0031d800 {
u32 func_00239870(u32, u32, u32, u32) asm("_Z13func_00239870jjjj");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable asm("dk_obj2d_vtable");
// Billboard disable reason destructor: tears down its sprite sequence.
/*TARGET 0031d800*/
u32 dk__BILLBOARD_DISABLE_REASON__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z34dk__BILLBOARD_DISABLE_REASON__dtorjjjj");
u32 dk__BILLBOARD_DISABLE_REASON__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, result = 0u, r15 = 0u, r16 = 0u;
    r15 = (u32)&dk_sprite_vtable;
    r16 = r4;
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (24));
    result = func_00239870(r4, r5, r6, r7);
    r15 = (u32)&dk_obj2d_vtable;
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    return result;
}
}  // namespace n0031d800

// 0031d840 (was src/anon/auto200_999.cpp)
namespace n0031d840 {
void func_00239870(u32) asm("_Z13func_00239870j");
typedef void (*Fn_00322908)(u32, u32);
extern SysRoot* dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable asm("dk_obj2d_vtable");
static inline u32 addr_D_00347e60() { return (u32)&dk_sprite_vtable; }
static inline u32 addr_D_00347f98() { return (u32)&dk_obj2d_vtable; }
/*TARGET 0031d840*/
void dk__BILLBOARD_DISABLE_REASON__dtor_delete(u32 self) asm("_Z41dk__BILLBOARD_DISABLE_REASON__dtor_deletej");
void dk__BILLBOARD_DISABLE_REASON__dtor_delete(u32 self) {
    u32 s16 = self;
    *(u32 *)s16 = addr_D_00347e60();
    func_00239870(s16 + 24);
    *(u32 *)s16 = addr_D_00347f98();
    SysAllocator* al = dk_obj2d_heap->alloc;
    al->vt->free(al, (void*)s16);
}
}  // namespace n0031d840

// 0031d8a0 (was src/anon/batch_w58.cpp)
namespace n0031d8a0 {
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
void func_00239870(void*) asm("func_00239870");
extern u8 dk_billboard_place_vtable[] asm("dk_billboard_place_vtable");
void func_002361d0(void*) asm("func_002361d0");
/*TARGET 0031d8a0*/
void dk__BILLBOARD_PLACE__dtor(u8* p) asm("dk__BILLBOARD_PLACE__dtor");
void dk__BILLBOARD_PLACE__dtor(u8* p) {
    *(void**)p = dk_billboard_place_vtable;
    func_002361d0(p + 416);
    *(void**)p = dk_sprite_vtable;
    func_00239870(p + 24);
    *(void**)p = dk_obj2d_vtable;
}
}  // namespace n0031d8a0

// 0031d8f8 (was src/anon/auto80_199_queue.cpp)
namespace n0031d8f8 {
extern SysRoot* dk_obj2d_heap asm("dk_obj2d_heap");
/*TARGET 0031d8f8*/
// 0x003181a0: definition moved into src/libgcc/unwind-dw2.c

void dk__BILLBOARD_PLACE__dtor_delete(u32 self) asm("_Z32dk__BILLBOARD_PLACE__dtor_deletej");
// 0x003181a0: definition moved into src/libgcc/unwind-dw2.c

void dk__BILLBOARD_PLACE__dtor_delete(u32 self) {
    *(u32*)self = addr_D_0034aad8();
    func_002361d0(self + 416);
    *(u32*)self = addr_D_00347e60();
    func_00239870(self + 24);
    *(u32*)self = addr_D_00347f98();
    SysAllocator* al = dk_obj2d_heap->alloc;
    al->vt->free(al, (void*)self);
}
}  // namespace n0031d8f8

// 0031d968 (gap; copy of 0x0031a840, was src/anon/tiny.cpp)
namespace n0031d968 {
extern u32 dk_obj2d_vtable asm("dk_obj2d_vtable");
/*TARGET 0031d968*/
// 0x00316e10: definition moved into src/libgcc/ee-gthr.c

void func_0031d968(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031d968");
// 0x00316e10: definition moved into src/libgcc/ee-gthr.c

void func_0031d968(u32 self, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    *(u32*)((u32)self + (0)) = (u32)&dk_obj2d_vtable;
}
}  // namespace n0031d968

// 0031d978 (was src/anon/batch_w34.cpp)
namespace n0031d978 {
extern void* dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern void** dk_obj2d_heap asm("dk_obj2d_heap");
/*TARGET 0031d978*/
void dk__BILLBOARD_PLACE_M__dtor_delete(void** p) asm("dk__BILLBOARD_PLACE_M__dtor_delete");
void dk__BILLBOARD_PLACE_M__dtor_delete(void** p) {
    *p = dk_obj2d_vtable;
    void** o = (void**)dk_obj2d_heap[5];
    ((void (*)(void*, void*))((void**)*o)[1])(o, p);
}
}  // namespace n0031d978

// 0031d9b8 (was src/anon/auto80_199_queue.cpp)
namespace n0031d9b8 {
// Destructor of the EXP display: destroys its 7 sprites (back to front) and its
// sequence, and resets to the base vtable.
/*TARGET 0031d9b8*/
void dk__Exp__dtor(u32 self) asm("_Z13dk__Exp__dtorj");
void dk__Exp__dtor(u32 self) {
    *(u32*)self = addr_D_0034ab80();

    if (self != (u32)-440) {
        u32 end = self + 2848;
        u32 begin = self + 440;
        do {
            if (begin == end) {
                break;
            }
            end -= 344;
            Fn_0031d9b8 fn = (Fn_0031d9b8)(*(u32**)end)[0];
            fn(end);
        } while (1);
    }

    *(u32*)self = addr_D_00347e60();
    func_00239870(self + 24);
    *(u32*)self = addr_D_00347f98();
}
}  // namespace n0031d9b8

// 0031da48 (was src/anon/batch_w67.cpp)
namespace n0031da48 {
typedef void (*VFn)(void*);
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
typedef void (*VFn2)(void*, void*);
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern SysRoot* dk_obj2d_heap asm("dk_obj2d_heap");
void func_00239870(u8*) asm("func_00239870");
// 0x002ad110: definition moved into src/anon/unit_002a99c8.cpp

extern u8 dk_exp_vtable[] asm("dk_exp_vtable");
/*TARGET 0031da48*/
// 0031da48: destructor (seven 344-byte members with virtual destructors)
void dk__Exp__dtor_delete(u8* o) asm("dk__Exp__dtor_delete");
// 0031da48: destructor (seven 344-byte members with virtual destructors)
void dk__Exp__dtor_delete(u8* o)
{
    *(u8**)o = dk_exp_vtable;
    if (o + 440) {
        u8* p = o + 2848;
        for (;;) {
            if (o + 440 == p) break;
            p -= 344;
            (**(VFn**)p)(p);
        }
    }
    *(u8**)o = dk_sprite_vtable;
    func_00239870(o + 24);
    *(u8**)o = dk_obj2d_vtable;
    SysAllocator* al = dk_obj2d_heap->alloc;
    al->vt->free(al, o);
}
}  // namespace n0031da48

// 0031daf0 (was src/anon/auto80_199_queue.cpp)
namespace n0031daf0 {
// Constructor of the HUD radar map: its scissor rectangle and flat sprite parts.
/*TARGET 0031daf0*/
void dk__RadarMap__ctor(u32 self) asm("_Z18dk__RadarMap__ctorj");
void dk__RadarMap__ctor(u32 self) {
    u32 s18 = self;
    u32 rect = s18 + 880;
    s32 remaining = 3;
    s32 endMark = -1;

    dk__RectScis__RectScis(s18);
    dk__Ft4__Ft4_2(s18 + 336);
    rect_ctor_base(s18 + 624);

    do {
        rect_ctor_base(rect);
        remaining -= 1;
        rect += 256;
    } while (remaining != endMark);

    rect = self + 1904;
    remaining = 3;
    s18 = (u32)-1;
    do {
        rect_ctor_base(rect);
        remaining -= 1;
        rect += 256;
    } while (remaining != (s32)s18);
}
}  // namespace n0031daf0

// 0031db80 (was src/anon/batch_wcx2.cpp)
namespace n0031db80 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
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
// 0x002adfd0: definition moved into src/anon/unit_002a99c8.cpp

// --------------------
struct AVt31db80 { void* alloc; void (*free)(void* self, void* p); };
struct AO31db80 { AVt31db80* vt; };
struct H31db80 { u8 pad[20]; AO31db80* al; };
union HU31db80 { H31db80* h; u32 u; };
extern HU31db80 D_00347f80_31db80 asm("dk_obj2d_heap");
extern u8 D_0034af08_31db80[] asm("dk_radar_vtable");
extern u8 D_00349b40_31db80[] asm("dk_rect_base_vtable");
extern u8 D_00347f98_31db80[] asm("dk_obj2d_vtable");
struct E31db80;
struct EVt31db80 { void (*dtor)(E31db80*); };
struct E31db80 { EVt31db80* vt; u8 pad[252]; };
struct M31db80 { u32 vt; u8 pad[332]; u8 m336[288]; u8 m624[256]; E31db80 a[4]; E31db80 b[4]; };
struct O31db80 { u32 vt; u8 pad[44]; M31db80 m; };
/*TARGET 0031db80*/
void set_vtbl_348c08_b(u8*) asm("set_vtbl_348c08_b");
void dk__Ft4__dtor(u8*) asm("dk__Ft4__dtor");
void set_vtbl_3486a8(M31db80*) asm("set_vtbl_3486a8");
#define DELARR31db80(name, fld) \
static inline __attribute__((always_inline)) void name(M31db80* m) \
{ \
    if (m->fld != 0) { E31db80* p = m->fld + 4; E31db80* b = m->fld; for (;;) { if (b == p) break; --p; p->vt->dtor(p); } } \
}
DELARR31db80(DelB31db80, b)
DELARR31db80(DelA31db80, a)
static inline __attribute__((always_inline)) void DelM31db80(M31db80* m)
{
    DelB31db80(m);
    DelA31db80(m);
    set_vtbl_348c08_b(m->m624);
    dk__Ft4__dtor(m->m336);
    m->vt = (u32)D_00349b40_31db80;
    set_vtbl_3486a8(m);
}

void dk__Radar__dtor_delete(O31db80* o) asm("dk__Radar__dtor_delete");
void dk__Radar__dtor_delete(O31db80* o)
{
    o->vt = (u32)D_0034af08_31db80;
    DelM31db80(&o->m);
    o->vt = (u32)D_00347f98_31db80;
    AO31db80* al = D_00347f80_31db80.h->al;
    al->vt->free(al, o);
}
}  // namespace n0031db80

// 0031dc78 (was src/anon/batch_w89.cpp)
namespace n0031dc78 {
struct E256 { void (**vt)(E256*); u8 pad[252]; };
extern u8 dk_radar_vtable[] asm("dk_radar_vtable");
extern u8 dk_rect_base_vtable[] asm("dk_rect_base_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
void set_vtbl_348c08_b(u8*) asm("set_vtbl_348c08_b");
// set_vtbl_348c08_b
void dk__Ft4__dtor(u8*) asm("dk__Ft4__dtor");
// set_vtbl_3486a8_d
void set_vtbl_3486a8(u8*) asm("set_vtbl_3486a8");
/*TARGET 0031dc78*/
// set_vtbl_3486a8
// Destructor body: own vtable, inlined member destructor (two arrays, members, base), base vtable.
void dk__Radar__dtor(u8* o) asm("dk__Radar__dtor");
// set_vtbl_3486a8
// Destructor body: own vtable, inlined member destructor (two arrays, members, base), base vtable.
void dk__Radar__dtor(u8* o) {
    *(u32*)o = (u32)dk_radar_vtable;
    u8* m = o + 48;
    if (m + 1904 != 0) {
        E256* p = (E256*)(m + 1904) + 4;
        E256* b = (E256*)(m + 1904);
    top1:
        if (b != p) { p--; p->vt[0](p); goto top1; }
    }
    if (m + 880 != 0) {
        E256* p = (E256*)(m + 880) + 4;
        E256* b = (E256*)(m + 880);
    top2:
        if (b != p) { p--; p->vt[0](p); goto top2; }
    }
    set_vtbl_348c08_b(m + 624);  // set_vtbl_348c08_b
    dk__Ft4__dtor(m + 336);  // set_vtbl_3486a8_d
    *(u32*)m = (u32)dk_rect_base_vtable;
    set_vtbl_3486a8(m);  // set_vtbl_3486a8
    *(u32*)o = (u32)dk_obj2d_vtable;
}
}  // namespace n0031dc78

// 0031dd50 (was src/anon/auto80_199_queue.cpp)
namespace n0031dd50 {
// Constructor of the HUD glow panel: sets the vtable and creates its sprite packets.
/*TARGET 0031dd50*/
void dk__GlowPanel__ctor(u32 self) asm("_Z19dk__GlowPanel__ctorj");
void dk__GlowPanel__ctor(u32 self) {
    ((DkObj0034b250*)self)->field_4 = 0;
    *(u32*)self = addr_D_0034b250();

    u32 base = self;
    u32 rect = base + 1072;
    s32 remaining = 5;
    s32 endMark = -1;

    rect_sprite_create_packet_3(base + 16);
    rect_sprite_create_packet_3(base + 544);

    do {
        rect_ctor_base(rect);
        remaining -= 1;
        rect += 256;
    } while (remaining != endMark);

    rect = base + 2608;
    remaining = 5;
    endMark = -1;
    do {
        rect_ctor_base(rect);
        remaining -= 1;
        rect += 256;
    } while (remaining != endMark);

    rect_sprite_create_packet_2(base + 4144);
}
}  // namespace n0031dd50

// 0031ddf0 (gap)
namespace n0031ddf0 {
extern u32 dk_glow_panel_vtable asm("dk_glow_panel_vtable");
extern u32 dk_rect_param_base_vtable asm("dk_rect_param_base_vtable");
extern u32 D_0034b268 asm("D_0034b268");
typedef void (*DtorFn)(u8*);
/*TARGET 0031ddf0*/
// Destructor (0x31dee8 is the deleting one).
void func_0031ddf0(u8* self) asm("func_0031ddf0");
void func_0031ddf0(u8* self) {
    *(u32*)self = (u32)&dk_glow_panel_vtable;
    u8* end = self + 4144;
    *(u32*)end = (u32)&dk_rect_param_base_vtable;
    if (self + 2608) {
        u8* e = end;
    t1:
        if (self + 2608 != e) { e -= 256; (*(DtorFn*)*(u32*)e)(e); goto t1; }
    }
    if (self + 1072) {
        u8* e = self + 2608;
    t2:
        if (self + 1072 != e) { e -= 256; (*(DtorFn*)*(u32*)e)(e); goto t2; }
    }
    if (self + 544) {
        u8* e = self + 1072;
    t3:
        if (self + 544 != e) { e -= 528; (*(DtorFn*)*(u32*)e)(e); goto t3; }
    }
    ((DkObj0034b250*)self)->packet_10_vt = (u32)&dk_rect_param_base_vtable;
    *(u32*)self = (u32)&D_0034b268;
}
}  // namespace n0031ddf0

// 0031dee8 (was src/anon/batch_w253.cpp)
namespace n0031dee8 {
// 0x001bf270: definition moved into src/anon/unit_001bc568.cpp

extern u32 dk_glow_panel_vtable asm("dk_glow_panel_vtable");
extern u32 dk_rect_param_base_vtable asm("dk_rect_param_base_vtable");
extern u32 D_0034b268 asm("D_0034b268");
extern u32 dk_glow_panel_allocator asm("dk_glow_panel_allocator");
struct VObj { void (**vt)(...); };
typedef void (*DtorFn)(u8*);
// Deleting destructor of a HUD panel: restores the vtables and frees the object.
/*TARGET 0031dee8*/
void Panel_dtor_delete(u8* self) asm("Panel_dtor_delete");
void Panel_dtor_delete(u8* self) {
    *(u32*)self = (u32)&dk_glow_panel_vtable;
    u8* end = self + 4144;
    *(u32*)end = (u32)&dk_rect_param_base_vtable;
    if (self + 2608) {
        u8* e = end;
    t1:
        if (self + 2608 != e) { e -= 256; (*(DtorFn*)*(u32*)e)(e); goto t1; }
    }
    if (self + 1072) {
        u8* e = self + 2608;
    t2:
        if (self + 1072 != e) { e -= 256; (*(DtorFn*)*(u32*)e)(e); goto t2; }
    }
    if (self + 544) {
        u8* e = self + 1072;
    t3:
        if (self + 544 != e) { e -= 528; (*(DtorFn*)*(u32*)e)(e); goto t3; }
    }
    ((DkObj0034b250*)self)->packet_10_vt = (u32)&dk_rect_param_base_vtable;
    *(u32*)self = (u32)&D_0034b268;
    VObj* o = (VObj*)dk_glow_panel_allocator;
    ((void (*)(VObj*, u8*))o->vt[1])(o, self);
}
}  // namespace n0031dee8

// 0031dff8 (gap; copy of 0x0031b910, was src/anon/tiny.cpp)
namespace n0031dff8 {
extern u32 D_0034b268 asm("D_0034b268");
/*TARGET 0031dff8*/
void func_0031dff8(u32 self, u32 a1, u32 a2, u32 a3) asm("func_0031dff8");
void func_0031dff8(u32 self, u32 a1, u32 a2, u32 a3) {  // set_vtbl_3486a8_d
    (void)a1;
    (void)a2;
    (void)a3;
    *(u32*)((u32)self + (0)) = (u32)&D_0034b268;
}
}  // namespace n0031dff8

// 0031e008 (was src/anon/batch_w14.cpp)
namespace n0031e008 {
extern u8 D_0034b268[] asm("D_0034b268");
extern void** dk_glow_panel_allocator asm("dk_glow_panel_allocator");
/*TARGET 0031e008*/
// 0x00314b00: definition moved into src/libsupc++/eh_personality.cpp

void dk_glow_panel_base_dtor_delete(u8* p) asm("dk_glow_panel_base_dtor_delete");
// 0x00314b00: definition moved into src/libsupc++/eh_personality.cpp

void dk_glow_panel_base_dtor_delete(u8* p) {
    *(u8**)p = D_0034b268;
    void** o = dk_glow_panel_allocator;
    (*(void (**)(void*, void*))(*(u8**)o + 4))(o, p);
}
}  // namespace n0031e008

// 0031e048 (gap)
namespace n0031e048 {
extern u8 dk_rect_param_base_vtable[] asm("dk_rect_param_base_vtable");
extern u8 D_00348d58[] asm("D_00348d58");
/*TARGET 0031e048*/
void func_0031e048(u8* p) asm("func_0031e048");
void func_0031e048(u8* p) {
    *(u8**)(p + 416) = dk_rect_param_base_vtable;
    *(u8**)(p + 144) = dk_rect_param_base_vtable;
    *(u8**)p = D_00348d58;
}
}  // namespace n0031e048

// 0031e068 (was src/anon/batch_w9.cpp)
namespace n0031e068 {
void func_00106420(void*) asm("func_00106420");
extern u8 D_00348d58[] asm("D_00348d58");
extern u8 dk_rect_param_base_vtable[] asm("dk_rect_param_base_vtable");
/*TARGET 0031e068*/
void dk__SpotBlend__dtor_delete(u8* p) asm("dk__SpotBlend__dtor_delete");
void dk__SpotBlend__dtor_delete(u8* p) {
    *(u8**)(p + 416) = dk_rect_param_base_vtable;
    *(u8**)(p + 144) = dk_rect_param_base_vtable;
    *(u8**)(p + 0) = D_00348d58;
    func_00106420(p);
}
}  // namespace n0031e068

// 0031e098 (gap)
namespace n0031e098 {
extern u8 dk_rect_param_base_vtable[] asm("dk_rect_param_base_vtable");
extern u8 D_00348d58[] asm("D_00348d58");
/*TARGET 0031e098*/
void func_0031e098(u8* p) asm("func_0031e098");
void func_0031e098(u8* p) {
    *(u8**)(p + 80) = dk_rect_param_base_vtable;
    *(u8**)p = D_00348d58;
}
}  // namespace n0031e098

// 0031e0b8 (was src/anon/batch_w10.cpp)
namespace n0031e0b8 {
void func_00106420(void*) asm("func_00106420");
extern u8 D_00348d58 asm("D_00348d58");
extern u8 dk_rect_param_base_vtable asm("dk_rect_param_base_vtable");
/*TARGET 0031e0b8*/
void dk__ModelSprite__dtor_delete(u8* p) asm("dk__ModelSprite__dtor_delete");
void dk__ModelSprite__dtor_delete(u8* p) {
    *(void**)(p + 80) = &dk_rect_param_base_vtable;
    *(void**)p = &D_00348d58;
    func_00106420(p);
}
}  // namespace n0031e0b8

// 0031e0e8 (gap; copy of 0x001b0188, was src/anon/unit_001ada38.cpp)
namespace n0031e0e8 {
u32 dk__BgObj__dtor_a(u32, u32, u32, u32) asm("_Z17dk__BgObj__dtor_ajjjj");
extern u8 dk_sky_vtable asm("dk_sky_vtable");
u32 func_0031e0e8(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031e0e8");
/*TARGET 0031e0e8*/
u32 func_0031e0e8(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031e0e8");
u32 func_0031e0e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, result, vtable;
    vtable = (u32)&dk_sky_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = vtable;
    u32 (*fp_call4_00160268)(u32, u32, u32, u32) = dk__BgObj__dtor_a;
    result = fp_call4_00160268(r4, r5, r6, r7);
    return result;
}
}  // namespace n0031e0e8

// 0031e110 (was src/anon/batch_w25.cpp)
namespace n0031e110 {
struct VObj { void (**vt)(...); };
typedef void (*VFn)(void*, void*);
extern u8 dk_sky_vtable asm("dk_sky_vtable");
extern VObj* dk_bgobj_allocator asm("dk_bgobj_allocator");
void dk__BgObj__dtor_a(void*) asm("dk__BgObj__dtor_a");
/*TARGET 0031e110*/
void dk__Sky__dtor_delete(u32* o) asm("dk__Sky__dtor_delete");
void dk__Sky__dtor_delete(u32* o) {
    o[0] = (u32)&dk_sky_vtable;
    dk__BgObj__dtor_a(o);
    VObj* m = dk_bgobj_allocator;
    ((VFn)m->vt[1])(m, o);
}
}  // namespace n0031e110

// 0031e158 (was src/anon/batch_w239.cpp)
namespace n0031e158 {
// 0x001c97b0: definition moved into src/yasui/libys/sacrifice.cpp

void kn__DrawParam__DrawParam(void*) asm("kn__DrawParam__DrawParam");
void func_00144450(void*) asm("func_00144450");
void fmatrix_set_identity(void*) asm("fmatrix_set_identity");
// Constructor of a large HUD object: builds its draw parameters, a matrix set to
// identity and clears its fields.
/*TARGET 0031e158*/
void obj_init_large(Obj0031e158* s) asm("obj_init_large");
void obj_init_large(Obj0031e158* s) {  // obj_init_large
    s->field_0 = 0;
    kn__DrawParam__DrawParam(s->draw_param);
    func_00144450(s->field_d0);
    s->field_f4 = 0;
    s->field_f0 = 0;
    s->field_108 = 2100.0f;
    s->rgba[0] = 0x80;
    s->rgba[1] = 0x80;
    s->rgba[2] = 0x80;
    s->rgba[3] = 0x80;
    s->field_f8 = 0;
    s->field_fc = 0;
    s->field_100 = 0;
    s->field_104 = 0;
    s->field_10d = 0;
    s->field_110 = 0;
    s->field_114 = 0;
    s->field_118 = 0;
    s->field_11a = 0;
    s->field_11e = 0;
    s->field_11f = 0;
    s->field_120 = 0;
    s->field_10f = 0;
    s->field_10e = 0;
    fmatrix_set_identity(s->mtx_40);
    fmatrix_set_identity(s->mtx_80);
    s->field_f8 = 2060;
}
}  // namespace n0031e158

// 0031e208 (was src/anon/batch_w41.cpp)
namespace n0031e208 {
// Unless flags 0x78 are set, copies `src` into vector 4 (flag 0x800) and/or vector 5 (flag 0x1000)
// and stores `v` in the matching field.
/*TARGET 0031e208*/
void gpr_field_update(u32, Obj0031b9e0* p, u32* flags, u32 v, u8* src) asm("gpr_field_update");
void gpr_field_update(u32, Obj0031b9e0* p, u32* flags, u32 v, u8* src) {  // gpr_field_update
    if (*(u64*)&p->flags_70 & 0x78) return;
    if (*flags & 0x800) {
        u8* d = p->vec[4];
        p->field_62 = v;
        if (d != src) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(src) : "$8", "memory");

    }
    if (*flags & 0x1000) {
        u8* d = p->vec[5];
        p->field_64 = v;
        if (d != src) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(src) : "$8", "memory");
    }
}
}  // namespace n0031e208
