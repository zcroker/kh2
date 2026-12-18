/*
 * System overview: menu item sprites (Tz::MenuItem) and the scroll bar size.
 * What it does in the game: menu items come from a pool; they are started with a layout, image and
 *   message, updated, drawn with their text and returned to the pool; the pool can be swapped for a
 *   pending one.
 * Main functions: Tz::MenuItem::init, start, update, menuitem_alloc_from_pool, the free, update and
 *   draw helpers, Tz::ScrollBar::SetMax, the static init of the lead data layout file.
 * Globals: tz_menu_item_pool, tz_menu_item_count, tz_menu_priority.
 * Connections: dk::Sprite and the 2D object heap.
 */
// Linked unit 0x0028bfc0-0x0028c878 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../tozawa/select.hpp"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../tozawa/scroll_bar.hpp"

// 0028bfc0 (was src/anon/batch_w85.cpp)
namespace n0028bfc0 {
double fptodp(f32) asm("fptodp");
// float_to_double
s32 dpcmp(double, double) asm("dpcmp");
void obj_set_floats_pair(u32, s32, f32, f32) asm("obj_set_floats_pair");
void multiseq_set_item_pair(u32, s32, s32, s32) asm("multiseq_set_item_pair");
struct Bar28b { u32 h; u8 p4[28]; s32 cur; s32 max; u8 p40[4]; s32 a; s32 b; };
// Scroll bar: sets the item count and resizes the bar handle to show the visible
// fraction.
/*TARGET 0028bfc0*/
void Tz__ScrollBar__SetMax(Bar28b* o, s32 v) asm("Tz__ScrollBar__SetMax");
void Tz__ScrollBar__SetMax(Bar28b* o, s32 v) {  // int_to_float_clamp
    f32 r, s;
    o->cur = v < o->max ? o->max : v;
    r = (f32)o->max / (f32)v;
    if (dpcmp(1.0, fptodp(r)) <= 0) r = 1.0f;
    s = (f32)o->a / (f32)o->b * r;
    obj_set_floats_pair(o->h, 2, 1.0f, s);
    multiseq_set_item_pair(o->h, 3, 0, (s32)((f32)o->b * s));

}
}  // namespace n0028bfc0

// 0028c0a0 (was src/anon/perm_0028c0a0.cpp)
namespace n0028c0a0 {
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
void func_00138d60(void *, s32, s32, s32, s32, s32, s32) asm("func_00138d60");
s32 YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
extern s32 tz_menu_priority asm("tz_menu_priority");
// Starts a menu item sprite with the menu priority, its text message and a default
// color.
/*TARGET 0028c0a0*/
void Tz__MenuItem__start_2(u8 *p, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1) asm("Tz__MenuItem__start_2");
void Tz__MenuItem__start_2(u8 *p, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1)
{
  int new_var;
  func_00138d60(p, tz_menu_priority, a2, a3, a1, 0, t1);
  *((u32 *) (p + 0xc)) |= 8;
  new_var = 1;
  if (t0 >= 0)
  {
    *((s32 *) (p + 0x198)) = YS__MESSAGE__Get(t0);
  }
  *((u32 *) (p + 0x1a4)) = 0x80e5e5e5;
  *((s32 *) (p + 0x1ac)) = new_var;
}
}  // namespace n0028c0a0

// 0028c120 (was gap, written for the unit)
namespace n0028c120 {
struct MSub { u8 pad[184]; s32 flags; };
struct MI;
typedef void (*MFn)(MI*);
typedef void (*MCb)(s32, s32, s32, s32, MI*);
struct MI { MFn* vt; u8 p4[8]; u32 f12; u8 p16[8]; MSub sub; u8 p212[396 - 212]; void* f396; void* f400; u8 p404[436 - 404]; MCb f436; };
struct MP { u8 pad[14080]; s32 free[32]; s32 n; };
extern MP* tz_menu_item_pool asm("tz_menu_item_pool");
extern s32 tz_menu_item_count asm("tz_menu_item_count");
// Returns a menu item to the menu item pool's free list.
void func_0028c120(MI* w) asm("func_0028c120");
void func_0028c120(MI* w) {
    w->f436 = 0;
    MP* p = tz_menu_item_pool;
    p->free[p->n++] = (MI*)w - (MI*)p;
    tz_menu_item_count--;
}
}  // namespace n0028c120

// 0028c170 (was src/anon/batch_w8.cpp)
namespace n0028c170 {
void dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void func_00139510(void*) asm("func_00139510");
/*TARGET 0028c170*/
void obj2d_leave_checked(void* p) asm("obj2d_leave_checked");
void obj2d_leave_checked(void* p) {
    dk_obj2d_is_registered(p);
    func_00139510(p);
}
}  // namespace n0028c170

// 0028c198 (was src/anon/batch_wcx2.cpp)
namespace n0028c198 {
// copy_3halfwords_50
u8* func_0023f1b0(u32) asm("func_0023f1b0");
// 0x002c10e0: definition moved into src/anon/unit_002c10e0.cpp

// --------------------
struct S28c198 { u8 pad[184]; u32 flags; void Set() { flags |= 8; } void Clr() { flags &= ~8; } };
struct W28c198 { u8 pad[24]; S28c198 sub; u8 pad2[436 - 24 - 188]; u32 f436; };
struct P28c198 { u8 pad[14080]; s32 free[32]; s32 n; };
extern P28c198* tz_menu_item_pool asm("tz_menu_item_pool");
union C28c198 { s32 i; u32 u; };
extern C28c198 tz_menu_item_count asm("tz_menu_item_count");
u32 func_0023c4b8_28c198(u8*, u32) asm("func_0023c4b8");
u8* func_00236ca8_28c198(u32, u32) asm("func_00236ca8");
void Tz__MenuItem__start_2(W28c198*, u32, u32, u8*, u32, u32) asm("Tz__MenuItem__start_2");
struct LayoutV { u8 p0[40]; u32 image_freeze; };
// Starts a menu item sprite from the free pool with the layout and image of `bank`; sets
// its sub flag from the image.
/*TARGET 0028c198*/
W28c198* Tz__MenuItem__start(u32 id, u32 a, u32 b, u32 bank, u32 c, u32 d) asm("Tz__MenuItem__start");
W28c198* Tz__MenuItem__start(u32 id, u32 a, u32 b, u32 bank, u32 c, u32 d)
{
    P28c198* p = tz_menu_item_pool;
    p->n--;
    W28c198* w = (W28c198*)((u8*)p + p->free[p->n] * 440);
    u32 h = func_0023c4b8_28c198(func_0023f1b0(bank), a);
    u8* z = func_00236ca8_28c198(((LayoutV*)func_0023f1b0(bank))->image_freeze, b);
    Tz__MenuItem__start_2(w, id, h, z, c, d);
    if (z[400]) w->sub.Set();
    else w->sub.Clr();
    w->f436 = 0;
    tz_menu_item_count.i++;
    return w;
}
}  // namespace n0028c198

// 0028c2c8 (was src/anon/batch_w1593.cpp)
namespace n0028c2c8 {
// ---- 0028c2c8
struct S28c2c8 { u8 pad[184]; u32 flags; void Set() { flags |= 8; } void Clr() { flags &= ~8; } };
struct W28c2c8 { u8 pad[24]; S28c2c8 sub; u8 pad2[436 - 24 - 188]; u32 f436; };
struct P28c2c8 { u8 pad[14080]; s32 free[32]; s32 n; };
extern P28c2c8* tz_menu_item_pool asm("tz_menu_item_pool");
union C28c2c8 { s32 i; u32 u; };
extern C28c2c8 tz_menu_item_count asm("tz_menu_item_count");
void Tz__MenuItem__start_2(W28c2c8*, u32, u32, u8*, u32, u32) asm("Tz__MenuItem__start_2");
// Takes a menu item from the pool, starts it and counts it.
/*TARGET 0028c2c8*/
W28c2c8* menuitem_alloc_from_pool(u32 h, u8* z, u32 id, u32 c, u32 d) asm("menuitem_alloc_from_pool");
W28c2c8* menuitem_alloc_from_pool(u32 h, u8* z, u32 id, u32 c, u32 d)
{
    P28c2c8* p = tz_menu_item_pool;
    p->n--;
    W28c2c8* w = (W28c2c8*)((u8*)p + p->free[p->n] * 440);
    Tz__MenuItem__start_2(w, id, h, z, c, d);
    if (z[400]) w->sub.Set();
    else w->sub.Clr();
    w->f436 = 0;
    tz_menu_item_count.i++;
    return w;
}
}  // namespace n0028c2c8

// 0028c380 (was gap, written for the unit)
namespace n0028c380 {
struct MSub { u8 pad[184]; s32 flags; };
struct MI;
typedef void (*MFn)(MI*);
typedef void (*MCb)(s32, s32, s32, s32, MI*);
struct MI { MFn* vt; u8 p4[8]; u32 f12; u8 p16[8]; MSub sub; u8 p212[396 - 212]; void* f396; void* f400; u8 p404[436 - 404]; MCb f436; };
struct MP { u8 pad[14080]; s32 free[32]; s32 n; };
extern MP* tz_menu_item_pool asm("tz_menu_item_pool");
extern s32 tz_menu_item_count asm("tz_menu_item_count");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
// Removes a menu item sprite when registered and gives the item back to the pool.
void func_0028c380(MI* w) asm("func_0028c380");
void func_0028c380(MI* w) {
    if (dk_obj2d_is_registered(w)) w->vt[5](w);
    MP* p = tz_menu_item_pool;
    p->free[p->n++] = (MI*)w - (MI*)p;
}
}  // namespace n0028c380

// 0028c3f0 (was src/anon/batch_w252.cpp)
namespace n0028c3f0 {
extern void* tz_menu_item_pool asm("tz_menu_item_pool");
extern void* tz_menu_item_pending_pool asm("tz_menu_item_pending_pool");
extern s32 tz_menu_item_count asm("tz_menu_item_count");
extern s32 tz_menu_item_pending_count asm("tz_menu_item_pending_count");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 D_0035f3e0[] asm("D_0035f3e0");
void* func_001063c0(u32, s32) asm("func_001063c0");
void func_00239700(void*) asm("func_00239700");
struct W252Sub { W252Sub() { func_00239700(this); } u8 pad[0x180]; };
struct W252Base {
    void* vt; u32 a, b; s32 c; u32 d, e;
    inline W252Base() __attribute__((always_inline));
};
struct W252Item : W252Base {
    W252Sub m;
    s32 f; u32 pad[7];
    inline W252Item() __attribute__((always_inline));
};
struct W252Pool {
    W252Item items[32];
    s32 ids[32];
    s32 count;
    inline W252Pool() __attribute__((always_inline));
    void* operator new(unsigned int sz, s32 h) { return func_001063c0(sz, h); }
};
inline W252Base::W252Base() { c = 0; vt = dk_sprite_vtable; }
inline W252Item::W252Item() { f = 0; vt = D_0035f3e0; }
inline W252Pool::W252Pool() { for (s32 i = 0; i < 32; i++) ids[i] = i; count = 32; }
// Sets up the menu item pool, keeping the old one.
/*TARGET 0028c3f0*/
void Tz__MenuItem__init(s32 h) asm("Tz__MenuItem__init");
void Tz__MenuItem__init(s32 h) {
    if (tz_menu_item_pool) {
        tz_menu_item_pending_pool = tz_menu_item_pool;
        tz_menu_item_pending_count = tz_menu_item_count;
    }
    tz_menu_item_count = 0;
    *(s32*)&tz_menu_item_pool = (s32)new (h) W252Pool;
}
}  // namespace n0028c3f0

// 0028c4f8 (was src/anon/batch_w86.cpp)
namespace n0028c4f8 {
struct Elem;
typedef void (*EFn)(Elem*);
struct Elem { EFn* vt; u8 p4[436]; };
extern Elem* tz_menu_item_pool asm("tz_menu_item_pool");
extern Elem* tz_menu_item_pending_pool asm("tz_menu_item_pending_pool");
extern s32 tz_menu_item_count asm("tz_menu_item_count");
extern s32 tz_menu_item_pending_count asm("tz_menu_item_pending_count");
void func_00106420(void*) asm("func_00106420");
void menuitem_update(void) asm("_ZN2Tz8MenuItem6updateEv");
static inline void Release()
{
    Elem* a = tz_menu_item_pool;
    if (a) {
        Elem* e = a + 32;
    next:
        if (a != e) {
            --e;
            e->vt[3](e);
            goto next;
        }
        func_00106420(a);
        tz_menu_item_pool = 0;
    }
}
// Frees the menu item pool and swaps in the pending pool if there is one.
/*TARGET 0028c4f8*/
void menuitem_update(void) asm("_ZN2Tz8MenuItem6updateEv");
void menuitem_update(void)
{
    if (tz_menu_item_pending_pool) {
        Release();
        tz_menu_item_pool = tz_menu_item_pending_pool;
        tz_menu_item_count = tz_menu_item_pending_count;
        tz_menu_item_pending_pool = 0;
        tz_menu_item_pending_count = 0;
    } else {
        Release();
        tz_menu_item_pool = 0;
    }
}
}  // namespace n0028c4f8

// 0028c5d8 (was gap, written for the unit)
namespace n0028c5d8 {
struct MSub { u8 pad[184]; s32 flags; };
struct MI;
typedef void (*MFn)(MI*);
typedef void (*MCb)(s32, s32, s32, s32, MI*);
struct MI { MFn* vt; u8 p4[8]; u32 f12; u8 p16[8]; MSub sub; u8 p212[396 - 212]; void* f396; void* f400; u8 p404[436 - 404]; MCb f436; };
struct MP { u8 pad[14080]; s32 free[32]; s32 n; };
extern MP* tz_menu_item_pool asm("tz_menu_item_pool");
extern s32 tz_menu_item_count asm("tz_menu_item_count");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_00239d10(void*) asm("func_00239d10");
void dk__SpriteMessage__update(void*) asm("dk__SpriteMessage__update");
void func_00139570(void*) asm("func_00139570");
// Updates or closes a menu item when its parts are gone.
void func_0028c5d8(MI* o) asm("func_0028c5d8");
void func_0028c5d8(MI* o) {
    if ((o->f396 && !dk_obj2d_is_registered(o->f396)) || (o->f400 && !func_00239d10(o->f400))) {
        if (o->f12 & 0x80) func_00139570(o);
        else o->vt[5](o);
        return;
    }
    dk__SpriteMessage__update(o);
}
}  // namespace n0028c5d8

// 0028c678 (was gap, written for the unit)
namespace n0028c678 {
struct MSub { u8 pad[184]; s32 flags; };
struct MI;
typedef void (*MFn)(MI*);
typedef void (*MCb)(s32, s32, s32, s32, MI*);
struct MI { MFn* vt; u8 p4[8]; u32 f12; u8 p16[8]; MSub sub; u8 p212[396 - 212]; void* f396; void* f400; u8 p404[436 - 404]; MCb f436; };
struct MP { u8 pad[14080]; s32 free[32]; s32 n; };
extern MP* tz_menu_item_pool asm("tz_menu_item_pool");
extern s32 tz_menu_item_count asm("tz_menu_item_count");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_00239d10(void*) asm("func_00239d10");
s32 Tz__MenuBase__GetLoadImage(void) asm("Tz__MenuBase__GetLoadImage");
void Tz__MenuBase__SetLoadImage(s32) asm("Tz__MenuBase__SetLoadImage");
void YI__IMAGE_CACHE__Clear(void) asm("YI__IMAGE_CACHE__Clear");
void dk__Sprite__draw(void*) asm("dk__Sprite__draw");
s32 dk__SpriteMessage__drawMessage(void*) asm("dk__SpriteMessage__drawMessage");
void dk__Sprite__getPosAddOffset(void*, s32*, s32*) asm("dk__Sprite__getPosAddOffset");
s32 func_0023a918(void*) asm("func_0023a918");
// Draws a menu item: skips if its linked 2D object or sprite is not ready, draws the
// sprite and its message text (with image-cache handling when the menu has a pending
// image load), then calls the item's draw callback with its position.
void func_0028c678(MI* o) asm("func_0028c678");
void func_0028c678(MI* o) {
    if (o->f396 && !dk_obj2d_is_registered(o->f396)) return;
    MSub* s = &o->sub;
    if (o->f400 && !func_00239d10(o->f400)) return;
    u8 b = (s->flags >> 3) & 1;
    if (Tz__MenuBase__GetLoadImage()) {
        YI__IMAGE_CACHE__Clear();
        if (!b) s->flags |= 8;
    }
    dk__Sprite__draw(o);
    s32 r = dk__SpriteMessage__drawMessage(o);
    if (o->f436) {
        s32 x, y;
        dk__Sprite__getPosAddOffset(o, &x, &y);
        s32 v = 0;
        if (o->f396) v = func_0023a918((u8*)o->f396 + 24);
        else if (o->f400) v = func_0023a918(o->f400);
        o->f436(x, y, r, v, o);
    }
    if (Tz__MenuBase__GetLoadImage()) {
        if (!b) s->flags &= ~8;
        Tz__MenuBase__SetLoadImage(0);
    }
}
}  // namespace n0028c678

// 0028c7c0 (was src/anon/auto80_199_queue.cpp)
namespace n0028c7c0 {
// Static init/destroy for the lead data layout file: init when called with (1, 0xFFFF),
// destroy when called with (0, 0xFFFF).
/*TARGET 0028c7c0*/
void lead_data_static_init_destruct(s32 a0, s32 a1) asm("_Z30lead_data_static_init_destructii");
void lead_data_static_init_destruct(s32 a0, s32 a1) {
    s32 s0 = a1;
    s32 s1 = a0;

    if (a1 == 0xFFFF) {
        if (a0 == 1) {
            func_0023f800((u32)&lead_data_layfile);
        }
    }

    if (s0 == 0xFFFF) {
        if (s1 == 0) {
            func_0023f848((u32)&lead_data_layfile);
        }
    }
}
}  // namespace n0028c7c0

// 0028c838 (was src/anon/tiny_wrappers_more.cpp)
namespace n0028c838 {
u32 lead_data_static_init_destruct(u32, u32, u32, u32) asm("_Z30lead_data_static_init_destructjjjj");
/*TARGET 0028c838*/
u32 Tz__MenuItem__static_init(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z25Tz__MenuItem__static_initjjjj");
u32 Tz__MenuItem__static_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    return lead_data_static_init_destruct(0x00000001u, 0x0000ffffu, a2, a3);
}
}  // namespace n0028c838

// 0028c858 (was gap, written for the unit)
namespace n0028c858 {
u32 lead_data_static_init_destruct(u32, u32, u32, u32) asm("_Z30lead_data_static_init_destructjjjj");
u32 func_0028c858(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0028c858");
u32 func_0028c858(u32 a0, u32 a1, u32 a2, u32 a3) {
    return lead_data_static_init_destruct(0, 0xffff, a2, a3);
}
}  // namespace n0028c858

