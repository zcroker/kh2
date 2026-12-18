/*
 * System overview: Dk::WM_GLANDING_INFO, second part: D2/D1/D0 and the update/fade/exit methods.
 *   The first part (ctors and .rodata tables) is unit_002c87f8.cpp.
 * Classes: dk::WM_GLANDING_INFO (6).
 * Functions: dk::WM_GLANDING_INFO::exit, dk::WM_GLANDING_INFO::dtor, dk::WM_GLANDING_INFO::dtor_2,
 *   dk::WM_GLANDING_INFO::dtor_delete, dk::WM_GLANDING_INFO::start, dk::WM_GLANDING_INFO::update,
 *   dk_wm_glanding_info_call_slot16_if_set, halfword_375540, func_002c9ed8, func_002c9f20 and 1
 *   more.
 * Uses: YI::IMAGE_FREEZE, YI::LAYOUT, YI::IMAGE_CACHE, dk::WM_GLANDING_INFO,
 *   dk_obj2d_is_registered, dk_obj2d_heap, dk_obj2d_vtable, dk_sprite_vtable.
 * Struct layouts: src/anon/unit_002c9998_structs.hpp.
 */
// Linked unit 0x2c9998-0x2ca0e0: dk::WM_GLANDING_INFO, second part: D2/D1/D0 and the update/fade/exit
// methods. The first part (ctors and .rodata tables) is unit_002c87f8.cpp.
#include "../common/types.h"
#include "../tozawa/cmenu_top.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"
#include "unit_002c9998_structs.hpp"

// ---- 002c9998 (from batch_w284.cpp)
// shared by the functions below (was copied into each namespace)
struct E284;
struct E284 { void (**vt)(E284*); u8 pad[404]; };

namespace n002c9998 {
// ---- 002c9998 / 002c9b38: destructor (two identical ABI copies)
extern u8 dk_wm_glanding_info_vtable[] asm("dk_wm_glanding_info_vtable");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 tz_layout_vtable[] asm("tz_layout_vtable");
extern u8* dk_wm_glanding_info_current asm("dk_wm_glanding_info_current");
void func_00170950(u32) asm("func_00170950");
void func_00239870(u8*) asm("func_00239870");
void YI__LAYOUT__dtor(u8*) asm("YI__LAYOUT__dtor");
// set_vtbl_36eae8_then_call
void YI__IMAGE_FREEZE__dtor(u8*) asm("YI__IMAGE_FREEZE__dtor");
#define ARR(b, e) if (p + (b)) { E284* q = (E284*)(p + (e)); top##b: if ((E284*)(p + (b)) == q) goto out##b; q--; q->vt[3](q); goto top##b; } out##b:

// Destructor of the world map landing info screen: frees its file, clears the current
// pointer and destroys its sprite arrays, sprites, layout and image.
void dk__WM_GLANDING_INFO__dtor(u8* p) asm("dk__WM_GLANDING_INFO__dtor");
void dk__WM_GLANDING_INFO__dtor(u8* p) {
    *(void**)p = dk_wm_glanding_info_vtable;
    u32 x = ((DkWmGlandingInfo*)p)->file_buf;
    func_00170950(x);
    dk_wm_glanding_info_current = (dk_wm_glanding_info_current == p) ? 0 : dk_wm_glanding_info_current;
    ARR(8376, 9600)
    ARR(4704, 8376)
    ARR(3480, 4704)
    ARR(2256, 3480)
    ARR(1032, 2256)
    ((DkWmGlandingInfo*)p)->sprite_vt_270 = (u32)dk_sprite_vtable;
    func_00239870(p + 648);
    ((DkWmGlandingInfo*)p)->sprite_vt_270 = (u32)dk_obj2d_vtable;
    ((DkWmGlandingInfo*)p)->sprite_vt_bc = (u32)dk_sprite_vtable;
    func_00239870(p + 212);
    ((DkWmGlandingInfo*)p)->sprite_vt_bc = (u32)dk_obj2d_vtable;
    ((DkWmGlandingInfo*)p)->layout_vt_1c = (u32)tz_layout_vtable;
    YI__LAYOUT__dtor(p + 76);  // set_vtbl_36eae8_then_call
    YI__IMAGE_FREEZE__dtor(p + 52);  // set_vtbl_36eac8_then_call
    ((DkWmGlandingInfo*)p)->layout_vt_1c = (u32)dk_obj2d_vtable;
    *(u32*)p = (u32)dk_obj2d_vtable;
}
#undef ARR
}  // namespace n002c9998

// ---- 002c9b38 (from batch_w284.cpp)
namespace n002c9b38 {
// ---- 002c9998 / 002c9b38: destructor (two identical ABI copies)
extern u8 dk_wm_glanding_info_vtable[] asm("dk_wm_glanding_info_vtable");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 tz_layout_vtable[] asm("tz_layout_vtable");
extern u8* dk_wm_glanding_info_current asm("dk_wm_glanding_info_current");
void func_00170950(u32) asm("func_00170950");
void func_00239870(u8*) asm("func_00239870");
void YI__LAYOUT__dtor(u8*) asm("YI__LAYOUT__dtor");
// set_vtbl_36eae8_then_call
void YI__IMAGE_FREEZE__dtor(u8*) asm("YI__IMAGE_FREEZE__dtor");
#define ARR(b, e) if (p + (b)) { E284* q = (E284*)(p + (e)); top##b: if ((E284*)(p + (b)) == q) goto out##b; q--; q->vt[3](q); goto top##b; } out##b:


// Second copy of the destructor of the world map landing info screen: frees its file,
// clears the current pointer and destroys its sprite arrays, sprites, layout and image.
void dk__WM_GLANDING_INFO__dtor_2(u8* p) asm("dk__WM_GLANDING_INFO__dtor_2");
void dk__WM_GLANDING_INFO__dtor_2(u8* p) {
    *(void**)p = dk_wm_glanding_info_vtable;
    u32 x = ((DkWmGlandingInfo*)p)->file_buf;
    func_00170950(x);
    dk_wm_glanding_info_current = (dk_wm_glanding_info_current == p) ? 0 : dk_wm_glanding_info_current;
    ARR(8376, 9600)
    ARR(4704, 8376)
    ARR(3480, 4704)
    ARR(2256, 3480)
    ARR(1032, 2256)
    ((DkWmGlandingInfo*)p)->sprite_vt_270 = (u32)dk_sprite_vtable;
    func_00239870(p + 648);
    ((DkWmGlandingInfo*)p)->sprite_vt_270 = (u32)dk_obj2d_vtable;
    ((DkWmGlandingInfo*)p)->sprite_vt_bc = (u32)dk_sprite_vtable;
    func_00239870(p + 212);
    ((DkWmGlandingInfo*)p)->sprite_vt_bc = (u32)dk_obj2d_vtable;
    ((DkWmGlandingInfo*)p)->layout_vt_1c = (u32)tz_layout_vtable;
    YI__LAYOUT__dtor(p + 76);  // set_vtbl_36eae8_then_call
    YI__IMAGE_FREEZE__dtor(p + 52);  // set_vtbl_36eac8_then_call
    ((DkWmGlandingInfo*)p)->layout_vt_1c = (u32)dk_obj2d_vtable;
    *(u32*)p = (u32)dk_obj2d_vtable;
}
#undef ARR
}  // namespace n002c9b38

// ---- 002c9cd8 (from batch_w8012.cpp)
namespace n002c9cd8 {
struct Alloc { void (**vt)(Alloc*, ...); };
struct Holder { u8 pad[0x14]; Alloc* al; };
typedef void (*DtorFn)(u8*);
extern void* dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable asm("dk_obj2d_vtable");
extern u8 tz_layout_vtable asm("tz_layout_vtable");
extern u8 dk_wm_glanding_info_vtable asm("dk_wm_glanding_info_vtable");
extern u8* dk_wm_glanding_info_current asm("dk_wm_glanding_info_current");
void func_00170950(s32) asm("func_00170950");
void func_00239870(u8*) asm("func_00239870");
void YI__LAYOUT__dtor(u8*) asm("YI__LAYOUT__dtor");
void YI__IMAGE_FREEZE__dtor(u8*) asm("YI__IMAGE_FREEZE__dtor");
static inline void Free(void* p) { Alloc* al = ((Holder*)dk_obj2d_heap)->al; al->vt[1](al, p); }

// Deleting destructor of the gummi landing info window: frees its file buffer,
// sprites, layout and image freeze, then the object.
void dk__WM_GLANDING_INFO__dtor_delete(u8* self) asm("dk__WM_GLANDING_INFO__dtor_delete");
void dk__WM_GLANDING_INFO__dtor_delete(u8* self) {
    *(void**)self = &dk_wm_glanding_info_vtable;
    func_00170950((s32)((DkWmGlandingInfo*)self)->file_buf);
    dk_wm_glanding_info_current = (dk_wm_glanding_info_current == self) ? 0 : dk_wm_glanding_info_current;
    if (self + 0x20b8) {
        u8* p = self + 0x2580;
    top0x20b8:
        if (self + 0x20b8 == p) goto out0x20b8;
        p -= 0x198;
        (*(DtorFn*)(*(u8**)p + 12))(p);
        goto top0x20b8;
    }
out0x20b8:;
    if (self + 0x1260) {
        u8* p = self + 0x20b8;
    top0x1260:
        if (self + 0x1260 == p) goto out0x1260;
        p -= 0x198;
        (*(DtorFn*)(*(u8**)p + 12))(p);
        goto top0x1260;
    }
out0x1260:;
    if (self + 0xd98) {
        u8* p = self + 0x1260;
    top0xd98:
        if (self + 0xd98 == p) goto out0xd98;
        p -= 0x198;
        (*(DtorFn*)(*(u8**)p + 12))(p);
        goto top0xd98;
    }
out0xd98:;
    if (self + 0x8d0) {
        u8* p = self + 0xd98;
    top0x8d0:
        if (self + 0x8d0 == p) goto out0x8d0;
        p -= 0x198;
        (*(DtorFn*)(*(u8**)p + 12))(p);
        goto top0x8d0;
    }
out0x8d0:;
    if (self + 0x408) {
        u8* p = self + 0x8d0;
    top0x408:
        if (self + 0x408 == p) goto out0x408;
        p -= 0x198;
        (*(DtorFn*)(*(u8**)p + 12))(p);
        goto top0x408;
    }
out0x408:;
    ((DkWmGlandingInfo*)self)->sprite_vt_270 = (u32)&dk_sprite_vtable;
    func_00239870(self + 0x288);
    ((DkWmGlandingInfo*)self)->sprite_vt_270 = (u32)&dk_obj2d_vtable;
    ((DkWmGlandingInfo*)self)->sprite_vt_bc = (u32)&dk_sprite_vtable;
    func_00239870(self + 0xd4);
    ((DkWmGlandingInfo*)self)->sprite_vt_bc = (u32)&dk_obj2d_vtable;
    ((DkWmGlandingInfo*)self)->layout_vt_1c = (u32)&tz_layout_vtable;
    YI__LAYOUT__dtor(self + 0x4c);
    YI__IMAGE_FREEZE__dtor(self + 0x34);
    ((DkWmGlandingInfo*)self)->layout_vt_1c = (u32)&dk_obj2d_vtable;
    *(void**)self = &dk_obj2d_vtable;
    Free(self);
}
}  // namespace n002c9cd8

// ---- 002c9e90 (from tiny.cpp)
namespace n002c9e90 {
extern u32 worldmap_total_info_base_num_table asm("worldmap_total_info_base_num_table");


u32 halfword_375540(u32 a0, u32 a1, u32 a2, u32 a3) asm("halfword_375540");
u32 halfword_375540(u32 a0, u32 a1, u32 a2, u32 a3) {  // halfword_375540
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)(s32)(*(s16*)((u32)&worldmap_total_info_base_num_table + ((u32)a1 << 1) + (0)));
}
}  // namespace n002c9e90

// ---- 002c9ea8 (from tiny_auto80.cpp)
namespace n002c9ea8 {


// Calls virtual slot 16 of a landing info object if it exists.
void dk_wm_glanding_info_call_slot16_if_set(u32 a0, u32 a1, u32 a2, u32 a3) asm("dk_wm_glanding_info_call_slot16_if_set");
void dk_wm_glanding_info_call_slot16_if_set(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r14, r15;
    if (r4 != 0u) {
        r15 = *(u32*)((u32)r4 + (s32)(0));
        r14 = *(u32*)((u32)r15 + (s32)(16));
        ((void(*)(u32,u32,u32,u32))(u32)r14)(r4, r5, r6, r7);
    }
}
}  // namespace n002c9ea8

// ---- 002c9ed8 (from tiny_jal_wrappers_reloc.cpp)
namespace n002c9ed8 {
// obj_ctor_347b88
u32 func_00138c10(u32, u32, u32, u32) asm("func_00138c10");
extern u8 D_003757e0 asm("D_003757e0");


// Sets the landing info text for the currently selected entry from the message id table,
// then marks the window's cached index as unset.
u32 func_002c9ed8(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_002c9ed8");
u32 func_002c9ed8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r14 = 0u, r15 = 0u, r16 = 0u;
    r15 = (u32)&D_003757e0;
    r16 = (u32)((s32)r4 + (188));
    r14 = ((DkWmGlandingInfo*)r4)->index_258c;
    r14 = (u32)(r14 << 1);
    r4 = r16;
    r14 = (u32)(r14 + r15);
    r5 = (u32)(s32)(*(s16*)((u32)r14 + (s32)(0)));
    r2 = func_00138c10(r4, r5, r6, r7);
    r15 = (u32)((s32)0u + (-1));
    *(u32*)((u32)r16 + (s32)(392)) = r15;
    return r2;
}
}  // namespace n002c9ed8

// ---- 002c9f20 (from tiny_auto80_queue.cpp)
namespace n002c9f20 {
extern "C" u32 func_00139510(...) asm("func_00139510");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");


// Removes a world map Gummi landing info sprite when it is registered.
void func_002c9f20(u32 a0) asm("func_002c9f20");
void func_002c9f20(u32 a0) {
    u32 p = a0 + 188;
    if (dk_obj2d_is_registered(p) != 0) {
        func_00139510(p);
    }
}
}  // namespace n002c9f20

// ---- 002c9f60 (from auto80_199_queue.cpp)
namespace n002c9f60 {


// Per-frame update of the world map landing info panel: once set up (flag bit 0) calls its vtable
// slot 5; otherwise, when its image is ready, releases its 2D object if registered and sets the
// flag, or clears the image cache if not ready.
void dk__WM_GLANDING_INFO__update(u8* wmGlandingInfo) asm("dk__WM_GLANDING_INFO__update");
void dk__WM_GLANDING_INFO__update(u8* wmGlandingInfo) {
    u8* s1 = wmGlandingInfo;
    u8* t6 = wmGlandingInfo + 188;
    u8* s0;

    u32 t7 = ((DkWmGlandingInfo*)wmGlandingInfo)->flags_18;
    t7 = t7 & 1;
    if (t7 != 0) {
        u32* vt = *(u32**)wmGlandingInfo;
        ((VCall20)vt[5])(wmGlandingInfo);
        return;
    }

    if (func_00139538(t6) == 0) {
        goto L_fail;
    }

    s0 = s1 + 28;
    if (dk_obj2d_is_registered(s0) != 0) {
        func_00139510(s0);
    }

    t7 = ((DkWmGlandingInfo*)s1)->flags_18;
    t7 = t7 | 1;
    ((DkWmGlandingInfo*)s1)->flags_18 = t7;
    return;

L_fail:
    YI__IMAGE_CACHE__Clear();  // clear_64_entries_24
}
}  // namespace n002c9f60

// ---- 002c9ff8: forwards the object's handle at +9600 (never written before)
namespace n002c9ff8 {
void to_236830(u32) asm("to_236830");
void func_002c9ff8(u8* p) asm("func_002c9ff8");
void func_002c9ff8(u8* p) { to_236830(((DkWmGlandingInfo*)p)->handle_2580); }
}  // namespace n002c9ff8

// ---- 002ca010 (from batch_w53.cpp)
namespace n002ca010 {
typedef void* (*AllocFn)(void*, u32, u32);
extern u8* dk_wm_glanding_info_current asm("dk_wm_glanding_info_current");
extern u8* dk_obj2d_heap asm("dk_obj2d_heap");
u32 func_002cab58(u32) asm("func_002cab58");
void func_002c9f20(u8*) asm("func_002c9f20");
void dk__WM_GLANDING_INFO__WM_GLANDING_INFO(void*, u32) asm("dk__WM_GLANDING_INFO__WM_GLANDING_INFO");


// Opens the gummi landing info window for entry `a`, replacing the current one unless it
// already shows it.
void dk__WM_GLANDING_INFO__start(u32 a) asm("dk__WM_GLANDING_INFO__start");
void dk__WM_GLANDING_INFO__start(u32 a) {
    if (func_002cab58(a)) return;
    u8* c = dk_wm_glanding_info_current;
    if (c) {
        if (((DkWmGlandingInfo*)c)->id_2588 == a) return;
        func_002c9f20(c);
        dk_wm_glanding_info_current = 0;
    }
    u8* al = ((DkObj2dHeap*)dk_obj2d_heap)->al;
    void* m = (**(AllocFn**)al)(al, 9616, 0);
    dk__WM_GLANDING_INFO__WM_GLANDING_INFO(m, a);
}
}  // namespace n002ca010

// ---- 002ca0a8: dk::WM_GLANDING_INFO::exit (from src/worldmap/wm_glanding_info.cpp)
namespace n002ca0a8 {
extern u32 dk_wm_glanding_info_current asm("dk_wm_glanding_info_current");
void WM_GLANDING_INFO_fadeout(u32) asm("func_002c9ed8");
// Fades out and forgets the world map Gummi landing info window.
void WM_GLANDING_INFO_exit() asm("_ZN2dk16WM_GLANDING_INFO4exitEv");
void WM_GLANDING_INFO_exit() {
    u32 ptr = dk_wm_glanding_info_current;
    if (ptr) {
        WM_GLANDING_INFO_fadeout(ptr);
        dk_wm_glanding_info_current = 0;
    }
}
}  // namespace n002ca0a8

