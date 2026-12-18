/*
 * System overview: the monochrome screen effect, the command menu display and gauge objects.
 * What it does in the game: draws the battle command menu in the bottom-left corner (title,
 * pages, current entry and icon, hidden and skipped commands, shortcut menu swapping), shows the
 * single-command pop-up (COMMAND_ONE, probably the triangle reaction prompt), turns the whole
 * screen grey (monochrome) on request, and keeps the list of HP gauge objects with their damage
 * and cure animations.
 * Main classes/functions: dk::Monochrome (init/exit/setType/setEffectCommonRead,
 * dk_monochrome_apply); dk::COMMAND_ONE (init/start/update/draw); dk::COMMAND_DRAW (create/setup/
 * on/off/open/openTitle/drawCurrent/drawCommandPage/drawCurrentIcon/releaseRows/isCommandSkip);
 * dk::GAUGE_DRAW; dk::GAUGE (setObj/clearObj/damageSmall/damageMiddle/damageLarge/cure).
 * Connections: YS::COMMAND_ELEM and YS::COMMAND_MENU (the command data, unit_001bc568.cpp),
 * dk::Sprite/dk::Obj2D, dk::field2dd (command images), YI::IMAGE, ryj::EFFECT::Monochrome.
 */
#include "../harata/libdk/monochrome.hpp"
#include "../harata/libdk/command_one.hpp"
#include "../harata/libdk/command_draw.hpp"
#include "../harata/libdk/gauge.hpp"
#include "../common/types.h"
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
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "unit_0013a8b8_structs.hpp"

// 0013a8b8 (from src/anon/tiny_auto80_queue.cpp)
namespace n0013a8b8 {
u32 color_tree_to_gray(...) asm("color_tree_to_gray");
extern u8 dk_monochrome_mode asm("dk_monochrome_mode");
extern u8 dk_monochrome_initialized asm("dk_monochrome_initialized");
// Turns the screen colors gray when monochrome mode is on.
void dk_monochrome_apply(void) asm("dk_monochrome_apply");
void dk_monochrome_apply(void) {
    if (dk_monochrome_initialized == (u8)0u) return;
    if (*(u32*)&dk_monochrome_mode != 1u) return;
    color_tree_to_gray();
}
} // n0013a8b8

// 0013a8f8 (from src/anon/auto80_199_queue.cpp)
namespace n0013a8f8 {
// Turns monochrome (black and white) mode on or off from the current area's info, used
// for Timeless River.
void dk__Monochrome__init(void) asm("dk__Monochrome__init");
void dk__Monochrome__init(void) {
    u32 a0;
    u8* p = &area_current;
    if (YS__AREAINFO__IsMonochrome((u32)p[1], (u32)p[0]) != 0) {
        dk_monochrome_mode = 1;
        a0 = 1;
    } else {
        dk_monochrome_mode = 0;
        a0 = 0;
    }

    ryj__EFFECT__Monochrome(a0);
    dk_monochrome_initialized = 1;
}
} // n0013a8f8

// 0013a958 (from src/anon/batch_w1520.cpp)
namespace n0013a958 {
s32 YS__AREAINFO__IsMonochrome(s32, s32) asm("YS__AREAINFO__IsMonochrome");
void func_0013a690_x(void) asm("_ZN2dk8Field2DD16ensureMonochromeEv");
void dk__Monochrome__setEffectCommonRead(s32) asm("dk__Monochrome__setEffectCommonRead");
void destroyAll(void) asm("_ZN2YS10CACHE_BUFF10DestroyAllEv");
extern s32 dk_monochrome_mode asm("dk_monochrome_mode");
extern u8 dk_monochrome_initialized asm("dk_monochrome_initialized");
static inline s32 conv2(s32 v) { if (v == 0xffff) v = -1; return v; }
// Leaves monochrome mode if the new area is not monochrome.
void dk__Monochrome__exit(u8* p) asm("dk__Monochrome__exit");
void dk__Monochrome__exit(u8* p) {
    bool ok = YS__AREAINFO__IsMonochrome(conv2(p[1]), conv2(p[0]));
    if (dk_monochrome_mode == 1 && !ok) { func_0013a690_x(); dk__Monochrome__setEffectCommonRead(1); destroyAll(); }
    dk_monochrome_initialized = 0;
}
} // n0013a958

// 0013a9d0
namespace dk {
extern u32 dk_monochrome_mode asm("dk_monochrome_mode");
bool Monochrome::isMonochrome() { return dk_monochrome_mode == 1; }
}  // namespace dk

// 0013a9e8 (from src/anon/tiny.cpp)
namespace n0013a9e8 {
extern u32 dk_monochrome_effect_common_read asm("dk_monochrome_effect_common_read");
void dk__Monochrome__setEffectCommonRead(u32 a0, u32 a1, u32 a2, u32 a3) asm("dk__Monochrome__setEffectCommonRead");
void dk__Monochrome__setEffectCommonRead(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    u32 v = a0 & 0xffu;
    *(u8*)&dk_monochrome_effect_common_read = (u8)v;
}
} // n0013a9e8

// 0013a9f8 (from src/anon/tiny_auto80_queue.cpp)
namespace n0013a9f8 {
u32 func_0013a9d0(...) asm("func_0013a9d0");
extern u8 dk_monochrome_effect_common_read asm("dk_monochrome_effect_common_read");
// Returns whether there is a monochrome request (clearing it) or monochrome is on.
u32 monochrome_take_request_or_is_on(void) asm("monochrome_take_request_or_is_on");
u32 monochrome_take_request_or_is_on(void) {
    if (dk_monochrome_effect_common_read == (u8)1u) {
        dk_monochrome_effect_common_read = (u8)0u;
        return 1u;
    }
    return (u32)(func_0013a9d0() != 0u);
}
} // n0013a9f8

// 0013aa38 (from src/anon/batch_w2029.cpp)
namespace n0013aa38 {
extern s32 dk_monochrome_mode asm("dk_monochrome_mode");
void ryj__EFFECT__Monochrome(s32) asm("ryj__EFFECT__Monochrome");
// Sets the monochrome mode and tells the effects; returns the old mode.
s32 dk__Monochrome__setType(s32 a) asm("dk__Monochrome__setType");
s32 dk__Monochrome__setType(s32 a) {
    s32 old = dk_monochrome_mode;
    dk_monochrome_mode = a;
    if (a == 1) ryj__EFFECT__Monochrome(a); else ryj__EFFECT__Monochrome(0);
    return old;
}
} // n0013aa38

// 0013aa78 (from src/anon/batch_wcx.cpp)
namespace n0013aa78 {
void func_00138d60(u8*, s32, u32, u32, u32, u32, u32) asm("func_00138d60");
void func_00139620(u8*) asm("func_00139620");
void YI__SEQUENCE__Init(u8*, u32, u32) asm("YI__SEQUENCE__Init");
void func_0013ac60(u8*, u32, u32) asm("func_0013ac60");
// Starts a command menu entry sprite with its fixed offsets.
void dk__COMMAND_ONE__start(u8* p, u32 x, u32 y, u32 z, u32 w, u32 v, u32 u) asm("dk__COMMAND_ONE__start");
void dk__COMMAND_ONE__start(u8* p, u32 x, u32 y, u32 z, u32 w, u32 v, u32 u)
{
    func_00138d60(p, 5303, y, z, x, 0, v);
    ((DkCommandOne*)p)->field_19c = 10;
    ((DkCommandOne*)p)->field_1a0 = -7;
    ((DkCommandOne*)p)->field_1a8 = 14;
    ((DkCommandOne*)p)->field_1ac = 1;
    func_00139620(p);
    YI__SEQUENCE__Init(p + 436, y, z);
    func_0013ac60(p, u, w);
}
} // n0013aa78

// 0013ab20 (never written before)
namespace n0013ab20 {
struct E784 { u8 d[784]; };
struct Pool { E784 e[36]; s32 free[36]; s32 n; };
extern Pool* dk_command_one_pool asm("dk_command_one_pool");
void func_0013ab20(E784* r) asm("func_0013ab20");
void func_0013ab20(E784* r) {
    Pool* p = dk_command_one_pool;
    p->free[p->n++] = r - p->e;
}
} // n0013ab20

// 0013ab58
namespace dk {
extern u8 D_0034805c asm("D_0034805c");
extern "C" u32 dk__Sprite__update(...);
extern "C" u32 YI__SEQUENCE__Control(...);
// Command menu entry update: updates the sprite and, for entries past the visible count,
// only steps its animation sequence.
void COMMAND_ONE::update() {
    u32 s0 = (u32)this;
    dk__Sprite__update((u32)this);
    if (((DkCommandOne*)this)->number >= *(s32*)&D_0034805c) {
        YI__SEQUENCE__Control((u32)((s32)s0 + (436)));
        return;
    }
}
}  // namespace dk

// 0013aba8 (from src/anon/batch_w1790_gnsa.cpp)
namespace n0013aba8 {
struct W1790Pos { u8 pad[328]; s32 x, y; };
struct W1790Obj { u8 p0[24]; u8 seq[344]; s32 a170, a174; u8 p178[60]; W1790Pos pos; u8 p[780 - 436 - 336]; s32 v30c; };
void dk__Sprite__draw(W1790Obj*) asm("dk__Sprite__draw");
void dk__SpriteMessage__drawMessage(W1790Obj*) asm("dk__SpriteMessage__drawMessage");
void seq_GetActiveXY(void*, s32*, s32*) asm("_ZN2YI8SEQUENCE11GetActiveXYEPiS1_");
s32 seq_GetParamX(void*) asm("_ZN2YI8SEQUENCE9GetParamXEv");
s32 seq_GetParamY(void*) asm("_ZN2YI8SEQUENCE9GetParamYEv");
void YI__SEQUENCE__Draw(W1790Pos*) asm("YI__SEQUENCE__Draw");
extern s32 D_0034805c asm("D_0034805c");
// Draws one battle command menu entry: the sprite and its text, and once its timer
// reaches the threshold also the sequence (cursor/icon) at the sprite's active position.
void dk__COMMAND_ONE__draw(W1790Obj* o) asm("dk__COMMAND_ONE__draw");
void dk__COMMAND_ONE__draw(W1790Obj* o) {
    s32 x = 0, y = 0;
    void* m = o->seq;
    dk__Sprite__draw(o);
    dk__SpriteMessage__drawMessage(o);
    if (o->v30c >= D_0034805c) {
        seq_GetActiveXY(m, &x, &y);
        x += seq_GetParamX(m);
        y += seq_GetParamY(m);
        W1790Pos* p = &o->pos;
        s32 a = o->a170 + x;
        s32 b = o->a174 + y;
        p->y = b;
        p->x = a;
        YI__SEQUENCE__Draw(p);
    }
}
} // n0013aba8

// 0013ac60 (from src/anon/tiny_auto80_solver.cpp)
namespace n0013ac60 {
extern u8 D_00348000 asm("D_00348000");
u32 YI__SEQUENCE__SetNumber(...) asm("YI__SEQUENCE__SetNumber");
// Sets the number shown in a command menu entry and its animation from the table.
u32 func_0013ac60(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("func_0013ac60");
u32 func_0013ac60(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = 10u;
    r6 = (u32)(r6 * r15);
    ((DkCommandOne*)r4)->number = r5;
    r4 = (u32)((s32)r4 + (436));
    r6 = (u32)(r6 + r5);
    r15 = (u32)&D_00348000;
    r6 = (u32)(r6 << 2);
    r6 = (u32)(r6 + r15);
    r5 = *(u32*)r6;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__SEQUENCE__SetNumber)(r4, r5, r6, r7, r8, r9, r10, r11);
}
} // n0013ac60

// 0013aca0 (from src/anon/batch_w47.cpp)
namespace n0013aca0 {
struct Pool13a { u8 pad[28224]; s32 free[36]; s32 n; };
extern u8* dk_command_one_pool asm("dk_command_one_pool");
u8* dk__COMMAND_ONE__start(u8*, u32, u32, u32, u32, u32, u32) asm("dk__COMMAND_ONE__start");
// Takes a command menu entry from the free pool and starts it.
u8* command_one_pool_start(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f) asm("command_one_pool_start");
u8* command_one_pool_start(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f) {
    Pool13a* p = (Pool13a*)dk_command_one_pool;
    s32 n = p->n - 1;
    p->n = n;
    u8* r = (u8*)p + p->free[n] * 784;
    dk__COMMAND_ONE__start(r, a, b, c + 32, d, e, f);
    return r;
}
} // n0013aca0

// 0013ad20 (from src/anon/sweep_0013ad20_nsa.cpp)
namespace n0013ad20 {
struct Alloc;
struct AllocVt { void* (*alloc)(Alloc*, u32, u32); };
struct Alloc { AllocVt* vt; };
struct Heap { u8 pad[0x14]; Alloc* a; };
extern Heap* dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_sprite_image_vtable[] asm("dk_sprite_image_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 dk_command_one_vtable[] asm("dk_command_one_vtable");
extern u8 dk_reaction_decide_sprite_vtable[] asm("dk_reaction_decide_sprite_vtable");
extern void* dk_command_special_image asm("dk_command_special_image");
extern void* dk_command_draw_sprite_pool asm("dk_command_draw_sprite_pool");
extern void* dk_command_one_pool asm("dk_command_one_pool");
u32 func_001050c8(void) asm("func_001050c8");
u8* func_001063c0(u32, u32) asm("func_001063c0");
void func_0031a838(void*) asm("func_0031a838");
void func_00239700(void*) asm("func_00239700");
void func_002361a0(void*) asm("func_002361a0");
// Initialises the battle command menu entry objects: allocates their work and creates
// the task.
void dk__COMMAND_ONE__init(void) asm("dk__COMMAND_ONE__init");
void dk__COMMAND_ONE__init(void) {
    u32 h = func_001050c8();
    u8* m = func_001063c0(0x6ed4, h);
    u8* p;
    s32 n = 35;
    p = m;
    do {
        ((DkCommandOne*)p)->sprite.flags = 0;
        *(u32*)p = (u32)dk_sprite_vtable;
        func_00239700(((DkCommandOne*)p)->sprite.seq);
        ((DkCommandOne*)p)->field_198 = 0;
        *(u32*)p = (u32)dk_command_one_vtable;
        func_00239700(p + 0x1b4);
        p += 0x310;
    } while (--n != -1);
    s32 i = 0;
    s32* q = (s32*)(m + 0x6e40);
    do { *q++ = i; i++; } while (i < 36);
    ((CmdOnePool*)m)->n = 36;
    *(u32*)&dk_command_one_pool = (u32)m;
    u8* m2 = func_001063c0(0x3384, h);
    p = m2;
    n = 31;
    do {
        *(u32*)p = (u32)dk_obj2d_vtable;
        func_0031a838(p + 12);
        *(u32*)p = (u32)dk_sprite_vtable;
        func_00239700(p + 24);
        *(u32*)p = (u32)dk_reaction_decide_sprite_vtable;
        p += 0x198;
    } while (--n != -1);
    s32 j = 0;
    s32* r = (s32*)(m2 + 0x3300);
    do { *r++ = j; j++; } while (j < 32);
    ((CmdSpritePool*)m2)->n = 32;
    dk_command_draw_sprite_pool = m2;
    Alloc* al = ((Heap*)*(u32*)&dk_obj2d_heap)->a;
    u32* o = (u32*)al->vt->alloc(al, 0x1c0, 0);
    o[3] = 0;
    o[0] = (u32)dk_sprite_image_vtable;
    func_002361a0(o + 8);
    dk_command_special_image = o;
}
} // n0013ad20

// 0013aed8 (from src/anon/batch_w76.cpp)
namespace n0013aed8 {
typedef void (*VFn)(void*);
extern void* dk_command_special_image asm("dk_command_special_image");
extern u8* dk_command_one_pool asm("dk_command_one_pool");
extern u8* dk_command_draw_sprite_pool asm("dk_command_draw_sprite_pool");
void func_00106420(void*) asm("func_00106420");
// Frees the command menu display: releases the special command image and destroys the
// two arrays of command entry sprites.
void dk__COMMAND_ONE__exit(void) asm("dk__COMMAND_ONE__exit");
void dk__COMMAND_ONE__exit(void)
{
    if (dk_command_special_image) {
        (*(VFn*)(*(u8**)dk_command_special_image + 16))(dk_command_special_image);
        dk_command_special_image = 0;
    }
    u8* p = dk_command_one_pool;
    if (p) {
        u8* q = p + 28224;
    l1: if (p == q) goto d1; q -= 784; (*(VFn*)(*(u8**)q + 12))(q); goto l1;
    d1:
        func_00106420(p);
        dk_command_one_pool = 0;
    }
    p = dk_command_draw_sprite_pool;
    if (p) {
        u8* q = p + 13056;
    l2: if (p == q) goto d2; q -= 408; (*(VFn*)(*(u8**)q + 12))(q); goto l2;
    d2:
        func_00106420(p);
        dk_command_draw_sprite_pool = 0;
    }
}
} // n0013aed8

// 0013afa0, 0013afb0 (never written before)
namespace n0013afa0 {
extern u32 D_0034805c asm("D_0034805c");
void func_0013afa0() asm("func_0013afa0");
void func_0013afa0() { D_0034805c = 1; }
struct E520 { u8 d[408]; };
struct Pool { E520 e[32]; s32 free[32]; s32 n; };
extern Pool* dk_command_draw_sprite_pool asm("dk_command_draw_sprite_pool");
void func_0013afb0(E520* r) asm("func_0013afb0");
void func_0013afb0(E520* r) {
    Pool* p = dk_command_draw_sprite_pool;
    p->free[p->n++] = r - p->e;
}
} // n0013afa0

// 0013afe8 (from src/anon/batch_w57.cpp)
namespace n0013afe8 {
struct T13a {
    void* vtbl; u8 p4[8]; u32 f0c; u8 p10[0xdc]; s32 fec; u32 ff0; s32 ff4; s32 ff8; u8 b0, b1, b2, b3; u32 f100; void* f104; u8 p108[8]; u32 f110; u8 p114[8]; u8 f11c[0x180]; u32 f29c, f2a0, f2a4; u8 b2a8, b2a9, p2aa[2]; f32 f2ac; u32 f2b0; f32 f2b4;
};
extern u8 dk_command_draw_vtable asm("dk_command_draw_vtable");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
u32 func_00239700(void*) asm("func_00239700");
// Second copy of the command menu display constructor: sets the vtable, clears its ids,
// flags and slots, constructs its sprite sequence and sets its scales to 1.
void dk__COMMAND_DRAW__COMMAND_DRAW_2(T13a* t) asm("dk__COMMAND_DRAW__COMMAND_DRAW_2");
void dk__COMMAND_DRAW__COMMAND_DRAW_2(T13a* t) {
    t->vtbl = &dk_command_draw_vtable;
    t->fec = -1;
    t->ff4 = -1;
    t->ff8 = -1;
    t->f104 = &dk_sprite_vtable;
    t->f0c = 0;
    t->ff0 = 0;
    t->b0 = 0; t->b1 = 0; t->b2 = 0; t->b3 = 0;
    t->f100 = 0;
    t->f110 = 0;
    func_00239700(&t->f11c);
    t->f29c = 0;
    t->f2a0 = 0;
    t->f2a4 = 0;
    t->b2a8 = 0;
    t->b2a9 = 0;
    t->f2ac = 1.0f;
    t->f2b0 = 0;
    t->f2b4 = 1.0f;
}
} // n0013afe8

// 0013b088 (from src/anon/batch_w58.cpp)
namespace n0013b088 {
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_command_draw_vtable[] asm("dk_command_draw_vtable");
void func_00239700(void*) asm("func_00239700");
// Constructor of the battle command menu display: sets up its image and clears its alpha
// and state fields.
void dk__COMMAND_DRAW__COMMAND_DRAW(u8* p) asm("dk__COMMAND_DRAW__COMMAND_DRAW");
void dk__COMMAND_DRAW__COMMAND_DRAW(u8* p) {
    DkCommandDraw* d = (DkCommandDraw*)p;
    d->vt = dk_command_draw_vtable;
    d->flags = 0;
    d->menu_type = -1;
    d->field_f0 = 0;
    d->field_f4 = -1;
    *(s32*)&d->last_mode = -1;
    d->field_fc = 0;
    d->bg_shown = 0;
    d->field_fe = 0;
    d->mode_changed = 0;
    d->field_100 = 0;
    d->sprite.vt = (u32*)dk_sprite_vtable;
    d->sprite.flags = 0;
    func_00239700(d->sprite.seq);
    d->player_cmd = 0;
    d->special_image = 0;
    d->command_image = 0;
    d->on = 0;
    d->field_2a9 = 0;
    d->bg_alpha = 1.0f;
    *(u32*)&d->elem_alpha = 0;
    d->scale = 1.0f;
}
} // n0013b088

// 0013b128 (from src/anon/auto80_199_queue.cpp)
namespace n0013b128 {
// Clears the slots of the battle command menu display (resets the page count, selected
// page and last mode).
void dk__COMMAND_DRAW__clearSlots(u32 a0) asm("dk__COMMAND_DRAW__clearSlots");
void dk__COMMAND_DRAW__clearSlots(u32 commandDraw) {
    s32 t15 = -1;
    s32 t11 = 0;
    ((DkCommandDraw*)commandDraw)->last_mode = (u32)t15;
    s32 t10 = -1;
    u32 t12 = commandDraw;

L0013b13c:
    {
        u32 t15 = (u32)t11 << 3;
        ((DkCommandDraw*)t12)->page_count[0] = (u32)t10;
        u32 t14 = t15 + (u32)t11;
        ((DkCommandDraw*)t12)->page_sel[0] = (u32)t10;
        u32 t9 = t15 + commandDraw;
        t14 = (t14 << 2);
        t15 = t9 + (u32)t11;
        t14 = t14 + commandDraw;
        t15 = t15 + 168;
        t14 = t14 + 24;

        s32 t13 = 8;
L0013b168:
        *(u32*)t14 = 0;
        t13 = t13 - 1;
        *(u8*)t15 = 0;
        t14 = t14 + 4;
        if (t13 >= 0) {
            t15 = t15 + 1;
            goto L0013b168;
        }
    }

    t11 = t11 + 1;
    if (t11 < 4) {
        t12 = t12 + 4;
        goto L0013b13c;
    }
}
} // n0013b128

// 0013b1a0 (from src/anon/batch_w7.cpp)
namespace n0013b1a0 {
void func_001391c8(u32, u32, u32) asm("func_001391c8");
void dk__COMMAND_DRAW__clearSlots(u32) asm("dk__COMMAND_DRAW__clearSlots");
void dk__COMMAND_DRAW__createObj(u32 a0) asm("dk__COMMAND_DRAW__createObj");
void dk__COMMAND_DRAW__createObj(u32 a0) {
    func_001391c8(a0, 5302, 1);
    dk__COMMAND_DRAW__clearSlots(a0);
}
} // n0013b1a0

// 0013b1d0 (from src/anon/batch_w50.cpp)
namespace n0013b1d0 {
u32 dk_field2dd_get_imd_command(void) asm("dk_field2dd_get_imd_command");
void dk__SpriteImage__create(void*, s32, u32, s32) asm("dk__SpriteImage__create");
s32 func_00242c70(void) asm("func_00242c70");
s32 func_0013a9d0(void) asm("func_0013a9d0");
void YI__IMAGE__ClutGray(void*, f32) asm("YI__IMAGE__ClutGray");
void YI__IMAGE__InitLoadImage(void*) asm("YI__IMAGE__InitLoadImage");
extern u8* dk_command_special_image asm("dk_command_special_image");
// Creates the special command picture of the command menu; when func_00242c70() is 0 and
// func_0013a9d0() is set, greys its palette to 0.8 and reloads the image.
void dk__COMMAND_DRAW__create(void) asm("dk__COMMAND_DRAW__create");
void dk__COMMAND_DRAW__create(void) {
    dk__SpriteImage__create(dk_command_special_image, 5200, dk_field2dd_get_imd_command(), 1);
    if (func_00242c70()) return;
    if (!func_0013a9d0()) return;
    u8* p = dk_command_special_image + 32;
    YI__IMAGE__ClutGray(p, 0.8f);
    YI__IMAGE__InitLoadImage(p);                            
}
} // n0013b1d0

// 0013b258 (from src/anon/misc_1.cpp)
namespace n0013b258 {
void dk_command_draw_set_player_cmd(void* self, s32 v) asm("dk_command_draw_set_player_cmd");
void dk_command_draw_set_player_cmd(void* self, s32 v) { *(s32*)&((DkCommandDraw*)self)->player_cmd = v; }
} // n0013b258

// 0013b260 (from src/anon/batch_w16.cpp)
namespace n0013b260 {
void dk_command_draw_set_player_cmd(void*) asm("dk_command_draw_set_player_cmd");
void dk__COMMAND_DRAW__create(void*) asm("dk__COMMAND_DRAW__create");
void dk__COMMAND_DRAW__createBGSprite(void*) asm("dk__COMMAND_DRAW__createBGSprite");
void dk__COMMAND_DRAW__createObj(void*) asm("dk__COMMAND_DRAW__createObj");
// Builds the battle command menu: sets Sora's commands, creates the menu, its background sprite and its objects.
void dk__COMMAND_DRAW__setup(void* p) asm("dk__COMMAND_DRAW__setup");
void dk__COMMAND_DRAW__setup(void* p) {
    dk_command_draw_set_player_cmd(p);
    dk__COMMAND_DRAW__create(p);
    dk__COMMAND_DRAW__createBGSprite(p);
    dk__COMMAND_DRAW__createObj(p);
}
} // n0013b260

// 0013b298 (from src/anon/tiny_auto80_queue.cpp)
namespace n0013b298 {
f32 mul_float692_688(u32 a0) asm("mul_float692_688");
f32 mul_float692_688(u32 commandDraw) {
    return ((DkCommandDraw*)commandDraw)->scale * ((DkCommandDraw*)commandDraw)->elem_alpha;
}
} // n0013b298

// 0013b2a8 (from src/anon/tiny_auto80_queue.cpp)
namespace n0013b2a8 {
f32 mul_float684_692(u32 a0) asm("mul_float684_692");
f32 mul_float684_692(u32 commandDraw) {                     
    return ((DkCommandDraw*)commandDraw)->scale * ((DkCommandDraw*)commandDraw)->bg_alpha;
}
} // n0013b2a8

// 0013b2b8 (from src/anon/tiny_more.cpp)
namespace n0013b2b8 {
extern u32 dk_command_draw_instance asm("dk_command_draw_instance");
void command_draw_global_set_f2b4(f32 a0,u32 a1,u32 a2,u32 a3) asm("command_draw_global_set_f2b4");
void command_draw_global_set_f2b4(f32 a0,u32 a1,u32 a2,u32 a3) { (void)a1; (void)a2; (void)a3; ((DkCommandDraw*)dk_command_draw_instance)->scale = a0; }
} // n0013b2b8

// 0013b2c8 (never written before)
namespace n0013b2c8 {
extern u8* dk_command_draw_instance asm("dk_command_draw_instance");
void func_0013b2c8(f32 v) asm("func_0013b2c8");
void func_0013b2c8(f32 v) { ((DkCommandDraw*)dk_command_draw_instance)->bg_alpha = v; }
} // n0013b2c8

// 0013b2d8 (from src/anon/tiny_more.cpp)
namespace n0013b2d8 {
extern u32 dk_command_draw_instance asm("dk_command_draw_instance");
void command_draw_global_set_f2b0(f32 a0,u32 a1,u32 a2,u32 a3) asm("command_draw_global_set_f2b0");
void command_draw_global_set_f2b0(f32 a0,u32 a1,u32 a2,u32 a3) { (void)a1; (void)a2; (void)a3; ((DkCommandDraw*)dk_command_draw_instance)->elem_alpha = a0; }
} // n0013b2d8

// 0013b2e8 (from src/anon/tiny_auto80_queue.cpp)
namespace n0013b2e8 {
extern u8 dk_command_draw_instance asm("dk_command_draw_instance");
f32 command_draw_global_get_f2b0(void) asm("command_draw_global_get_f2b0");
f32 command_draw_global_get_f2b0(void) {
    return (*(DkCommandDraw**)&dk_command_draw_instance)->elem_alpha;
}
} // n0013b2e8

// 0013b2f8 (from src/anon/tiny_wrappers_imp.cpp)
namespace n0013b2f8 {
u32 dk__COMMAND_DRAW__on(u32, u32, u32, u32) asm("dk__COMMAND_DRAW__on");
u32 command_draw_global_on(u32 a0, u32 a1, u32 a2, u32 a3) asm("command_draw_global_on");
extern u32 dk_command_draw_instance asm("dk_command_draw_instance");
// Turns the battle command menu on.
u32 command_draw_global_on(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r13 = 0u, r14 = 0u, r15 = 0u;
    r14 = (u32)((s32)0u + (1));
    r13 = dk_command_draw_instance;
    ((DkCommandDraw*)r13)->on = (u8)r14;
    return dk__COMMAND_DRAW__on(r4, r5, r6, r7);
}
} // n0013b2f8

// 0013b320 (from src/anon/tiny_jal_wrappers.cpp)
namespace n0013b320 {
u32 dk__COMMAND_DRAW__off(u32, u32, u32, u32) asm("dk__COMMAND_DRAW__off");
u32 command_draw_global_off(u32 a0, u32 a1, u32 a2, u32 a3) asm("command_draw_global_off");
extern u32 dk_command_draw_instance asm("dk_command_draw_instance");
// Turns the battle command menu off.
u32 command_draw_global_off(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r14 = 0u, r15 = 0u;
    r2 = dk__COMMAND_DRAW__off(r4, r5, r6, r7);
    r14 = dk_command_draw_instance;
    ((DkCommandDraw*)r14)->on = (u8)0u;
    return r2;
}
} // n0013b320

// 0013b348 (from src/anon/auto80_199_queue.cpp)
namespace n0013b348 {
// Opens the battle command menu display for player command `a0`: if it exists just sets
// the command; otherwise creates the command entries and the display, sets it up and
// keeps it hidden.
void func_0013b348(u32 a0) asm("func_0013b348");
void func_0013b348(u32 a0) {
    u32 playerCmd = a0;
    u32 instance = dk_command_draw_instance;
    if (instance != 0) {
        dk_command_draw_set_player_cmd(instance, playerCmd);
        return;
    }

    obj2d_push_manager0_if_menu();
    dk__COMMAND_ONE__init();

    u32 mgr = dk_obj2d_heap;
    n0013ad20::Alloc* al = ((n0013ad20::Heap*)mgr)->a;
    u32 commandDraw = (u32)al->vt->alloc(al, sizeof(DkCommandDraw), 0);
    dk__COMMAND_DRAW__COMMAND_DRAW(commandDraw);
    dk_command_draw_instance = commandDraw;
    dk__COMMAND_DRAW__setup(commandDraw, playerCmd);
    dk__COMMAND_DRAW__off();
    obj2d_pop_manager_if_menu();
}
} // n0013b348

// 0013b3f8 (from src/anon/auto80_199_queue.cpp)
namespace n0013b3f8 {
// Recreates the command menu's sprites and objects and turns it back on.
void command_draw_global_recreate(void) asm("command_draw_global_recreate");
void command_draw_global_recreate(void) {
    u32 instance = dk_command_draw_instance;
    if (instance == 0) {
        return;
    }

    obj2d_push_manager0_if_menu();
    dk__COMMAND_DRAW__create(dk_command_draw_instance);
    dk__COMMAND_DRAW__createBGSprite_2(dk_command_draw_instance);
    dk__COMMAND_DRAW__createObj(dk_command_draw_instance);
    dk__COMMAND_DRAW__on();
    obj2d_pop_manager_if_menu();
}
} // n0013b3f8

// 0013b458 (from src/anon/auto80_199_queue.cpp)
namespace n0013b458 {
// Shuts down the command menu: removes its parts and deletes the instance.
void dk_command_draw_shutdown(void) asm("dk_command_draw_shutdown");
void dk_command_draw_shutdown(void) {
    dk__COMMAND_DRAW__leaveAll();
    obj2d_push_manager0_if_menu();
    dk__COMMAND_ONE__exit();

    u32 p = dk_command_draw_instance;
    if (p != 0) {
        ((void (*)(u32))(((u32*)*(u32*)p)[4]))(p);
        dk_command_draw_instance = 0;
    }

    obj2d_pop_manager_if_menu();
}
} // n0013b458

// 0013b4b0 (from src/anon/batch_w30.cpp)
namespace n0013b4b0 {
void func_00139858(s32) asm("func_00139858");
void dk__Obj2D__resetPauseGroup(s32) asm("dk__Obj2D__resetPauseGroup");
extern u8* dk_command_draw_instance asm("dk_command_draw_instance");
// Shows the battle command menu again and unpauses its groups.
void dk__COMMAND_DRAW__on(u32, u32, u32, u32) asm("_Z20dk__COMMAND_DRAW__onjjjj");
void dk__COMMAND_DRAW__on(u32, u32, u32, u32) {
    u8* p = dk_command_draw_instance;
    if (p && ((DkCommandDraw*)p)->on) {
        func_00139858(2);
        func_00139858(1);
        dk__Obj2D__resetPauseGroup(2);
        dk__Obj2D__resetPauseGroup(1);
    }
}
} // n0013b4b0

// 0013b508 (from src/anon/tiny_auto80_solver.cpp)
namespace n0013b508 {
u32 dk__Obj2D__hideGroup(u32, u32, u32, u32, u32, u32, u32, u32) asm("dk__Obj2D__hideGroup");
u32 dk__Obj2D__setPauseGroup(u32, u32, u32, u32, u32, u32, u32, u32) asm("dk__Obj2D__setPauseGroup");
u32 dk__COMMAND_DRAW__off(void) asm("dk__COMMAND_DRAW__off");
// Hides and pauses the battle command menu sprite groups.
u32 dk__COMMAND_DRAW__off(void) asm("dk__COMMAND_DRAW__off");
u32 dk__COMMAND_DRAW__off(void) {
    ((u32(*)(u32))dk__Obj2D__hideGroup)(2);
    ((u32(*)(u32))dk__Obj2D__hideGroup)(1);
    ((u32(*)(u32))dk__Obj2D__setPauseGroup)(2);
    return ((u32(*)(u32))dk__Obj2D__setPauseGroup)(1);
}
} // n0013b508

// 0013b538 (from src/anon/tiny_auto80_solver.cpp)
namespace n0013b538 {
u32 dk__Obj2D__leaveGroup(u32, u32, u32, u32, u32, u32, u32, u32) asm("dk__Obj2D__leaveGroup");
u32 dk__Obj2D__destroyLoopExec(u32, u32, u32, u32, u32, u32, u32, u32) asm("dk__Obj2D__destroyLoopExec");
u32 obj2d_push_manager0_if_menu(u32, u32, u32, u32, u32, u32, u32, u32) asm("obj2d_push_manager0_if_menu");
u32 obj2d_pop_manager_if_menu(u32, u32, u32, u32, u32, u32, u32, u32) asm("obj2d_pop_manager_if_menu");
// Removes all battle command menu sprites from their groups and stops their loops.
u32 dk__COMMAND_DRAW__leaveAll(void) asm("dk__COMMAND_DRAW__leaveAll");
u32 dk__COMMAND_DRAW__leaveAll(void) {
    ((u32(*)())obj2d_push_manager0_if_menu)();
    ((u32(*)(u32))dk__Obj2D__leaveGroup)(1);
    ((u32(*)(u32))dk__Obj2D__leaveGroup)(2);
    ((u32(*)())dk__Obj2D__destroyLoopExec)();
    return ((u32(*)())obj2d_pop_manager_if_menu)();
}
} // n0013b538

// 0013b570 (from src/anon/tiny_auto80_queue.cpp)
namespace n0013b570 {
u32 func_00103b38(...) asm("func_00103b38");
u32 dk__Obj2D__selectManager(...) asm("dk__Obj2D__selectManager");
u32 dk__Obj2D__pushManager(...) asm("dk__Obj2D__pushManager");
// In a menu, saves the 2D object manager and switches to manager 0.
void obj2d_push_manager0_if_menu(void) asm("obj2d_push_manager0_if_menu");
void obj2d_push_manager0_if_menu(void) {
    if (func_00103b38() != 0u) {
        dk__Obj2D__pushManager();
        dk__Obj2D__selectManager(0u);
    }
}
} // n0013b570

// 0013b5a8 (from src/anon/tiny_auto80_queue.cpp)
namespace n0013b5a8 {
u32 func_00103b38(...) asm("func_00103b38");
u32 dk__Obj2D__popManager(...) asm("dk__Obj2D__popManager");
// Pops the 2D object manager when a menu is open.
void obj2d_pop_manager_if_menu(void) asm("obj2d_pop_manager_if_menu");
void obj2d_pop_manager_if_menu(void) {
    if (func_00103b38() != 0u) {
        dk__Obj2D__popManager();
    }
}
} // n0013b5a8

// 0013b5d0 (from src/anon/batch_w2351_nsa.cpp)
namespace n0013b5d0 {
struct SprInfo { volatile u16 flags; u8 p2[2]; u8 kind; };
struct Spr { u8 p0[0x198]; s32 tag; u8 p19c[8]; u32 col; };
struct SprRow { u8 pad[8]; u8 flag[1]; };
struct SprPool { u8 p0[0xa0]; SprRow rows[4]; };
extern s32 D_004573c0[] asm("D_004573c0");
s32 func_0013cb30(void) asm("func_0013cb30");
s32 get_global_358050(void) asm("get_global_358050");
s32 func_0013cb90(void) asm("func_0013cb90");
Spr* command_one_pool_start(s32, s32, s32, s32, s32, u8) asm("command_one_pool_start");
void func_0013ac60(Spr*, u8, s32) asm("func_0013ac60");
void func_00138c10(Spr*, s32) asm("func_00138c10");
void func_00138c40(Spr*, s32, s32) asm("func_00138c40");
f32 mul_float692_688(u8*) asm("mul_float692_688");
void func_001395d0(Spr*) asm("func_001395d0");
void func_001395e8(Spr*) asm("func_001395e8");
s32 __fixunssfsi(f32) asm("__fixunssfsi");
void func_00138d48(Spr*, f32, f32, f32, f32) asm("func_00138d48");
// Opens one slot of the battle command menu display: creates or reuses its sprite with
// the given position, colour, scale and mode. Returns the sprite.
Spr* dk__COMMAND_DRAW__open(u8* self, s32 idx, s32 c, SprInfo* info, u8 changed, s32 x, s32 y, s32 tag, f32 scale, u32 col, s32 mode) asm("dk__COMMAND_DRAW__open");
Spr* dk__COMMAND_DRAW__open(u8* self, s32 idx, s32 c, SprInfo* info, u8 changed, s32 x, s32 y, s32 tag, f32 scale, u32 col, s32 mode) {
    u8 flag;
    u8 kind;
    if (info == 0) {
        flag = 0;
        kind = 0;
    } else {
        kind = info->kind;
        flag = info->flags & 1;
    }
    s32 n = D_004573c0[idx];
    Spr** slot = (Spr**)((idx * 9 + n) * 4 + (u32)self + 0x18);
    Spr* e = *slot;
    s32 s2 = func_0013cb90();
    if (e == 0) {
        s32 s0 = func_0013cb30();
        e = command_one_pool_start(c, s0, get_global_358050(), s2, mode, kind);
        *slot = e;
    } else {
        if (changed == 1) func_00138c10(e, c);
        func_0013ac60(e, kind, s2);
    }
    e->tag = tag;
    func_00138c40(e, x, y);
    f32 r = mul_float692_688(self);
    if (r < 1.0f) func_001395d0(e); else func_001395e8(e);
    col &= 0xffffff;
    col |= __fixunssfsi(r * 128.0f) << 24;
    e->col = col;
    func_00138d48(e, scale, scale, scale, r);
    ((SprRow*)((u8*)&((SprPool*)self)->rows[idx] + n))->flag[0] = flag;
    D_004573c0[idx]++;
    return e;
}
} // n0013b5d0

// 0013b808 (from src/anon/tiny_auto80_solver.cpp)
namespace n0013b808 {
extern u8 D_004573c0 asm("D_004573c0");
u32 entry168_by_index(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("entry168_by_index");
u32 entry168_by_index(u32 commandDraw, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {                      
    u32* table = (u32*)&D_004573c0;
    return ((DkCommandDraw*)commandDraw)->field_a8[a1][table[a1]];
}
} // n0013b808

// 0013b838 (from src/anon/auto80_199_queue.cpp)
namespace n0013b838 {
// Releases the sprites of each row of the battle command menu display, starting from the
// first row.
void dk__COMMAND_DRAW__releaseSlotsFromStart(u32 a0) asm("dk__COMMAND_DRAW__releaseSlotsFromStart");
void dk__COMMAND_DRAW__releaseSlotsFromStart(u32 a0) {
    s32 rowIndex = 0;
    u32* rowStart = &D_004573c0;
    u32 commandDraw = a0;

L0013b864:
    {
        s32 colIndex = (s32)*rowStart;
        if (colIndex < 9) {
            u32 off = (rowIndex << 3) + rowIndex;
            off = off + colIndex;
            off = off << 2;
            // cell walks the row: cell->row_sprites[0][0] is row_sprites[rowIndex][colIndex] of commandDraw
            DkCommandDraw* cell = (DkCommandDraw*)(off + commandDraw);

L0013b884:
            {
                u32 p = (u32)cell->row_sprites[0][0];
                if (p != 0) {
                    ((void (*)(u32))(((u32*)*(u32*)p)[5]))(p);
                    cell->row_sprites[0][0] = 0;
                }
                colIndex = colIndex + 1;
                if (colIndex < 9) {
                    cell = (DkCommandDraw*)((u32)cell + 4);
                    goto L0013b884;
                }
            }
        }
    }

    rowIndex = rowIndex + 1;
    if (rowIndex < 4) {
        rowStart = (u32*)((u8*)rowStart + 4);
        goto L0013b864;
    }
}
} // n0013b838

// 0013b8e8 (from src/anon/auto80_199_queue.cpp)
namespace n0013b8e8 {
// Releases the sprites of rows `a1` to `a2` of the battle command menu display.
void dk__COMMAND_DRAW__releaseRows(u32 a0, s32 a1, s32 a2) asm("dk__COMMAND_DRAW__releaseRows");
void dk__COMMAND_DRAW__releaseRows(u32 a0, s32 a1, s32 a2) {
    s32 rowIndex = a1;
    s32 rowEnd = a2;
    u32 commandDraw = a0;

    if (rowIndex >= rowEnd) {
        return;
    }

L0013b91c:
    {
        s32 colsLeft = 8;
        u32 off = ((u32)rowIndex << 3) + (u32)rowIndex;
        off = off << 2;
        // cell walks the row: cell->row_sprites[0][0] is row_sprites[rowIndex][8 - colsLeft] of commandDraw
        DkCommandDraw* cell = (DkCommandDraw*)(off + commandDraw);

L0013b92c:
        {
            u32 p = (u32)cell->row_sprites[0][0];
            if (p != 0) {
                ((void (*)(u32))(((u32*)*(u32*)p)[5]))(p);
                cell->row_sprites[0][0] = 0;
            }
            colsLeft = colsLeft - 1;
            if (colsLeft >= 0) {
                cell = (DkCommandDraw*)((u32)cell + 4);
                goto L0013b92c;
            }
        }

        rowIndex = rowIndex + 1;
        if (rowIndex < rowEnd) {
            goto L0013b91c;
        }
    }
}
} // n0013b8e8

// 0013b988 (from src/anon/auto80_199_queue.cpp)
namespace n0013b988 {
extern u32 D_003484a8[] asm("D_003484a8");
extern u32 D_003484f8[] asm("D_003484f8");
extern u32 D_003484d0[] asm("D_003484d0");
// Returns a command menu color/value from one of three tables by the flags.
u32 table_by_arg_flags(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) asm("table_by_arg_flags");
u32 table_by_arg_flags(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {                       
    u32 i = a2 & 0xFF;
    u32 b4 = a4 & 0xFF;
    u32 b5 = a5 & 0xFF;

    if (b5 == 1) {
        return D_003484a8[i];
    }
    if (b4 == 1) {
        return D_003484f8[i];
    }
    return D_003484d0[i];
}
} // n0013b988

// 0013b9e0 (from src/anon/batch_w36.cpp)
namespace n0013b9e0 {
s32 obj_state_is_5(u8*, s32) asm("obj_state_is_5");
// Returns whether the command menu switched between menus 0 and 6.
s32 dk__COMMAND_DRAW__isMenuSwap0And6(u8* p, s32 b) asm("dk__COMMAND_DRAW__isMenuSwap0And6");
s32 dk__COMMAND_DRAW__isMenuSwap0And6(u8* p, s32 b) {
    if (obj_state_is_5(p, b)) return 0;
    if (b == 0 && ((DkCommandDraw*)p)->menu_type == 6) return 1;
    if (b == 6 && ((DkCommandDraw*)p)->menu_type == 0) return 1;
    return 0;
}
} // n0013b9e0

// 0013ba50 (from src/anon/tiny.cpp)
namespace n0013ba50 {
u32 obj_state_is_5(u32 a0, u32 a1, u32 a2, u32 a3) asm("obj_state_is_5");
u32 obj_state_is_5(u32 commandDraw, u32 a1, u32 a2, u32 a3) {                   
    (void)a1;
    (void)a2;
    (void)a3;
    return (((u32)((DkCommandDraw*)commandDraw)->menu_type ^ 0x0005u) == 0);
}
} // n0013ba50

// 0013ba60 (from src/anon/batch_w90.cpp)
namespace n0013ba60 {
extern u32 D_00348060[][12] asm("D_00348060");
extern u32 D_003483f0[] asm("D_003483f0");
extern u32 D_00348400[] asm("D_00348400");
extern u32 D_00348410[] asm("D_00348410");
s32 dk__COMMAND_DRAW__isMenuSwap0And6(s32, s32) asm("dk__COMMAND_DRAW__isMenuSwap0And6");
s32 obj_state_is_5(s32) asm("obj_state_is_5");
// Command menu: picks the title sequence numbers for a menu, swapping some for special
// states.
s32 dk__COMMAND_DRAW__getTitleSeq(s32 a0, s32 a1, s32 a2, u8* a3, s32 a4, u32* a5, u32* a6) asm("dk__COMMAND_DRAW__getTitleSeq");
s32 dk__COMMAND_DRAW__getTitleSeq(s32 a0, s32 a1, s32 a2, u8* a3, s32 a4, u32* a5, u32* a6)
{
    *a5 = D_00348060[a4][a2];
    if (a1) return 0;
    if (dk__COMMAND_DRAW__isMenuSwap0And6(a0, a4)) { *a3 = 1; *a5 = D_003483f0[a2]; }
    else if (!obj_state_is_5(a0)) { *a5 = D_00348400[a2]; }
    *a6 = D_00348410[a2];
    return 1;
}
} // n0013ba60

// 0013bb58 (from src/anon/batch_w87.cpp)
namespace n0013bb58 {
s32 dk__COMMAND_DRAW__getTitleSeq(void*, s32, s32, u8*, s32, s32*, s32*) asm("dk__COMMAND_DRAW__getTitleSeq");
u8* dk__COMMAND_DRAW__open(void*, s32, s32, s32, u8, s32, s32, s32, f32, u32, s32) asm("dk__COMMAND_DRAW__open");
// Opens a command menu title with its animation sequence.
u8* dk__COMMAND_DRAW__openTitle(void* a0, u8* a1, s32 a2, s32 a3, u8 b, s32 c, s32 d) asm("dk__COMMAND_DRAW__openTitle");
u8* dk__COMMAND_DRAW__openTitle(void* a0, u8* cmdMenu, s32 a2, s32 a3, u8 b, s32 c, s32 d) {
    s32 r20 = 0;
    s32 sq_num = -1;
    s32 ok = dk__COMMAND_DRAW__getTitleSeq(a0, a2, a3, &b, d, &r20, &sq_num);
    u8* r = dk__COMMAND_DRAW__open(a0, a2, r20, 0, b, c + 28, 388 - ((CmdMenu*)cmdMenu)->count * 22, 0, 1.0f, 0x80b4b4b4, 2);
    if (ok) ((DkSprite*)r)->sq_num = sq_num;
    return r;
}
} // n0013bb58

// 0013bc40 (from src/anon/tiny_leaf.cpp)
namespace n0013bc40 {
u32 is_zero_arg(u32 a0, u32 a1, u32 a2, u32 a3) asm("is_zero_arg");
u32 is_zero_arg(u32 a0, u32 a1, u32 a2, u32 a3) {                
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r5 = ((u32)r5 < 0x00000001u);
    r2 = r5;
    return r2;
}
} // n0013bc40

// 0013bc50 (from src/anon/batch_w1639.cpp)
namespace n0013bc50 {
struct W1639Sprite {
    u8 pad0[0x18c];
    s32 on18c;
    s32 on190;
};
struct W1639Cmd {
    u8 pad0[0xd0];
    s32 unkD0;
    u8 padD4[0x29c - 0xd4];
    s32 unk29C;
};
extern s32 D_00348430[] asm("D_00348430");
s32 is_zero_arg(W1639Cmd*, s32) asm("is_zero_arg");
W1639Sprite* dk__COMMAND_DRAW__open(f32, W1639Cmd*, s32, s32, s32, u8, s32, s32, s32, s32, s32) asm("dk__COMMAND_DRAW__open");
void dk__Obj2D__DoubleSuicideOn(W1639Sprite*) asm("dk__Obj2D__DoubleSuicideOn");
void dk_sprite_set_parent(W1639Sprite*, s32) asm("dk_sprite_set_parent");
void func_00139570(W1639Sprite*) asm("func_00139570");
void func_00139580(W1639Sprite*) asm("func_00139580");
void dk__COMMAND_DRAW__openHidden(W1639Cmd*, s32) asm("dk__COMMAND_DRAW__openHidden");
s32 field_command_is_blocked(s32) asm("field_command_is_blocked");
static inline __attribute__((always_inline)) void W1639_SetShow(W1639Sprite* p, s32 v)
{
    p->on18c = v;
    dk__Obj2D__DoubleSuicideOn(p);
    if (p->on18c) {
        p->on190 = 0;
        dk__Obj2D__DoubleSuicideOn(p);
        if (p->on190) dk_sprite_set_parent(p, 0);
    }
}
// Draws the icon of the current entry in the battle command menu: opens or hides it and
// sets what is shown from `info` and `show`.
void dk__COMMAND_DRAW__drawCurrentIcon(W1639Cmd* self, s32* sel, s32 a2, s32 idx, u8 t0, s32 t1, u8* info, s32 show) asm("dk__COMMAND_DRAW__drawCurrentIcon");
void dk__COMMAND_DRAW__drawCurrentIcon(W1639Cmd* self, s32* sel, s32 a2, s32 idx, u8 t0, s32 t1, u8* info, s32 show)
{
    if (!is_zero_arg(self, a2)) return;
    s32 kind = (*sel == 0) ? 0x14 : 0x15;
    s32 id;
    switch (info[7]) {
    case 1: id = 0x25; break;
    default: id = -1; break;
    case 2: id = 0x29; break;
    case 3: id = 0x27; break;
    case 4: id = 0x2c; break;
    case 5: id = 0x2b; break;
    case 6: id = 0x26; break;
    case 7: id = 0x28; break;
    }
    W1639Sprite* p;
    if (id != -1) {
        p = dk__COMMAND_DRAW__open(1.0f, self, a2, D_00348430[idx], 0, t0, 0, 0, 0, t1, 2);
        if (!p) return;
        W1639_SetShow(p, show);
        func_00139580(p);
        p = dk__COMMAND_DRAW__open(1.0f, self, a2, id, 0, t0, 0, 0, 0, t1, 2);
        W1639_SetShow(p, show);
        func_00139580(p);
        p = dk__COMMAND_DRAW__open(1.0f, self, a2, kind, 0, t0, 0, 0, 0, t1, 2);
        W1639_SetShow(p, show);
        if (self->unkD0 == -1) func_00139580(p);
        else func_00139570(p);
        if (field_command_is_blocked(self->unk29C)) func_00139570(p);
    } else {
        f32 f = 1.0f;
        
        p = dk__COMMAND_DRAW__open(f, self, a2, D_00348430[idx], 0, t0, 0, 0, 0, t1, 2);
        if (!p) return;
        func_00139570(p);
        dk__COMMAND_DRAW__openHidden(self, a2);
        p = dk__COMMAND_DRAW__open(f, self, a2, kind, 0, t0, 0, 0, 0, t1, 2);
        W1639_SetShow(p, show);
        if (field_command_is_blocked(self->unk29C)) func_00139570(p);
        else func_00139580(p);
    }
}
} // n0013bc50

// 0013c080 (from src/anon/batch_wcx2.cpp)
namespace n0013c080 {
extern u32 D_00348470[][3] asm("D_00348470");
extern u32 D_00348440[][3] asm("D_00348440");
u32 entry168_by_index(u32, u32) asm("entry168_by_index");
struct Fl6 { u16 on : 1; u16 rest : 15; u8 On() { return on; } };
// Picks the command menu slot colors for an override command (such as a reaction or
// limit), flagging `changed` when the slot entry differs from the override.
void dk__COMMAND_DRAW__checkOverRide(u32 a0, Fl6* fl, u32 a2, s32 col, u8* changed, s32 row, u32* outA, u32* outB) asm("dk__COMMAND_DRAW__checkOverRide");
void dk__COMMAND_DRAW__checkOverRide(u32 a0, Fl6* fl, u32 a2, s32 col, u8* changed, s32 row, u32* outA, u32* outB)
{
    if (fl->On()) {
        *outA = D_00348470[row][col];
        if (entry168_by_index(a0, a2) != fl->on) {                      
            *outA = D_00348440[row][col];
            *outB = D_00348470[row][col];
            *changed = 1;
        }
    }
    if (entry168_by_index(a0, a2)) {                      
        if (entry168_by_index(a0, a2) != fl->on) *changed = 1;
    }
}
} // n0013c080

// 0013c190 (from src/anon/batch_w319.cpp)
namespace n0013c190 {
extern s32 D_00348060[] asm("D_00348060");
extern s32 D_00348420[] asm("D_00348420");
u32 table_by_arg_flags(void*, void*, u8, s32, s32, s32) asm("table_by_arg_flags");
void dk__COMMAND_DRAW__checkOverRide(void*, void*, s32, s32, u8*, s32, s32*, s32*) asm("dk__COMMAND_DRAW__checkOverRide");
u32 is_zero_arg(void*, s32) asm("is_zero_arg");
u32 dk__COMMAND_DRAW__isMenuSwap0And6(void*, s32) asm("dk__COMMAND_DRAW__isMenuSwap0And6");
u8* YS__COMMAND_ELEM__Get(u16) asm("YS__COMMAND_ELEM__Get");
u32 YS__MESSAGE__Get(u32) asm("YS__MESSAGE__Get");
u8* dk__COMMAND_DRAW__open(void*, s32, s32, void*, u8, s32, s32, u32, f32, u32, s32) asm("dk__COMMAND_DRAW__open");
void dk__COMMAND_DRAW__drawCurrentIcon(void*, void*, s32, s32, u8, u32, u8*, u8*) asm("dk__COMMAND_DRAW__drawCurrentIcon");
// Draws the current page of the battle command menu: each slot's name, colour and the
// override and swap states.
void dk__COMMAND_DRAW__drawCurrent(u8* p, u8* a1, s32 a2, s32 a3, u8 t0, s32 t1, s32 t2, s32 t3, u8* s6) asm("dk__COMMAND_DRAW__drawCurrent");
void dk__COMMAND_DRAW__drawCurrent(u8* p, u8* cmdMenu, s32 slot, s32 a3, u8 t0, s32 t1, s32 t2, s32 t3, u8* s6) {
    u8 flag;
    s32 w20;
    s32 w24;
    s32 sel = ((CmdMenu*)cmdMenu)->sel;
    u32 table = table_by_arg_flags(p, cmdMenu, s6[5], sel, 1, 0);                       
    u8* commandElem;
    u8* sprite;
    flag = 0;
    { u32 x = ((CmdMenu*)cmdMenu)->count; if (((DkCommandDraw*)p)->page_count[slot] != x) flag = 1; }
    if (((DkCommandDraw*)p)->page_sel[slot] != sel) flag = 1;
    w24 = -1;
    w20 = D_00348060[t1 * 12 + a3 + 3];
    if (t0 == 1) {
        flag = t0;
        if (*(s32*)cmdMenu == 0 || *(s32*)cmdMenu == 6) w20 = D_00348420[a3];
    }
    dk__COMMAND_DRAW__checkOverRide(p, s6, slot, a3, &flag, 1, &w20, &w24);
    if (is_zero_arg(p, slot) && dk__COMMAND_DRAW__isMenuSwap0And6(p, t1)) flag = 1;
    commandElem = YS__COMMAND_ELEM__Get(((CmdMenu*)cmdMenu)->ent[sel].id);
    sprite = dk__COMMAND_DRAW__open(p, slot, w20, s6, flag, t2 + 8, t3, YS__MESSAGE__Get(((YsCommandElem*)commandElem)->msg_id), 1.0f, table, 2);
    if (w24 != -1) ((DkSprite*)sprite)->sq_num = w24;
    dk__COMMAND_DRAW__drawCurrentIcon(p, cmdMenu, slot, a3, flag, table, commandElem, sprite);
    ((DkCommandDraw*)p)->page_sel[slot] = sel;
}
} // n0013c190

// 0013c3b8 (from src/anon/batch_w3799_nsamam.cpp)
namespace n0013c3b8 {
struct W1639Sprite {
    u8 pad0[0x188];
    s32 on188;
    s32 on18c;
    s32 on190;
};
struct W1639Cmd {
    u8 pad0[0xcc];
    s32 cursor[4];            
    s32 count[4];             
};
struct W1639Entry {
    u8 pad0[2];
    u16 id;                 
    u8 pad4;
    u8 kind;                
    u8 pad6[6];
};
struct W1639Menu {
    s32 type;                 
    u8 pad4[4];
    s32 count;                
    W1639Entry ent[8];        
    s32 sel;                  
};
extern s32 D_00348060[] asm("D_00348060");
u8* dk__COMMAND_DRAW__openTitle(W1639Cmd*, W1639Menu*, s32, s32, u8, s32, s32) asm("dk__COMMAND_DRAW__openTitle");
u8* YS__COMMAND_ELEM__Get(u16) asm("YS__COMMAND_ELEM__Get");
void dk__COMMAND_DRAW__checkOverRide(W1639Cmd*, W1639Entry*, s32, s32, u8*, s32, s32*, s32*) asm("dk__COMMAND_DRAW__checkOverRide");
s32 YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
s32 table_by_arg_flags(W1639Cmd*, W1639Menu*, s32, s32, s32, s32) asm("table_by_arg_flags");
W1639Sprite* dk__COMMAND_DRAW__open(f32, W1639Cmd*, s32, s32, void*, u8, s32, s32, s32, s32, s32) asm("dk__COMMAND_DRAW__open");
void dk__COMMAND_DRAW__drawCurrent(W1639Cmd*, W1639Menu*, s32, s32, u8, s32, s32, s32, W1639Entry*) asm("dk__COMMAND_DRAW__drawCurrent");
s32 is_zero_arg(W1639Cmd*, s32) asm("is_zero_arg");
void dk__COMMAND_DRAW__recom(W1639Cmd*, s32) asm("dk__COMMAND_DRAW__recom");
// Draws one page of the battle command menu: opens the title, reads each command element
// and its message (or override), opens the entries and draws the current cursor.
void dk__COMMAND_DRAW__drawCommandPage(W1639Cmd* self, W1639Menu* m, s32 slot, s32 col, u8 force) asm("dk__COMMAND_DRAW__drawCommandPage");
void dk__COMMAND_DRAW__drawCommandPage(W1639Cmd* self, W1639Menu* m, s32 slot, s32 col, u8 force)
{
    u8 flag;
    s32 v;
    s32 extra;
    s32 i;
    u8* item;
    s32 selX;
    s32 selY;
    s32 type = m->type;
    s32 sx = slot * 16;
    v = 0;
    dk__COMMAND_DRAW__openTitle(self, m, slot, col, force, sx, type);
    s32 y;
    selY = -64;
    selX = 0;
    i = 0;
    y = 410 - m->count * 22;
    if (i < m->count) {
    u16* pid = &m->ent[0].id;
    asm("" : "+r"(pid));
    do {
        item = YS__COMMAND_ELEM__Get(*pid);
        flag = 0;
        extra = -1;
        if (self->cursor[slot] == i) flag = 1;
        if (force == 1) flag = force;
        if (self->count[slot] != m->count) flag = 1;
        if (m->sel == i) {
            selY = y;
            selX = sx + 28;
        } else {
            s32 c = -1;
            if (i == m->count - 1) v = D_00348060[type * 12 + col + 9];
            else v = D_00348060[type * 12 + col + 6];
            register s32 k asm("$18");
            asm("" : "=r"(k) : "0"((s32)m->ent[i].kind), "m"(flag));
            W1639Entry* e = &m->ent[i];

            dk__COMMAND_DRAW__checkOverRide(self, e, slot, col, &flag, 2, &v, &extra);
            s32 r = YS__MESSAGE__Get((s32)((YsCommandElem*)item)->msg_id);
            s32 q = table_by_arg_flags(self, m, k, i, 0, 0);
            W1639Sprite* p = dk__COMMAND_DRAW__open(1.0f, self, slot, v, e, flag, sx + 28, y, r, q, 2);
            if (extra != c) p->on188 = extra;
        }
        y += 22; pid += 6; i++;
    } while (i < m->count);
    }
    dk__COMMAND_DRAW__drawCurrent(self, m, slot, col, force, type, selX, selY, &m->ent[m->sel]);
    self->count[slot] = m->count;
    if (is_zero_arg(self, slot)) dk__COMMAND_DRAW__recom(self, m->count);
}
} // n0013c3b8

// 0013c688 (from src/anon/tiny_leaf.cpp)
namespace n0013c688 {
// Returns the word that field_a24 of the player command data points to.
u32 dk__COMMAND_DRAW__getPlayerCmdA24Value(u32 a0, u32 a1, u32 a2, u32 a3) asm("dk__COMMAND_DRAW__getPlayerCmdA24Value");
u32 dk__COMMAND_DRAW__getPlayerCmdA24Value(u32 commandDrawArg, u32 a1, u32 a2, u32 a3) {
    u32 commandDraw = commandDrawArg, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r14 = 0u, r15 = 0u;
    r15 = (u32)((DkCommandDraw*)commandDraw)->player_cmd;
    r14 = (u32)((CmdDrawPlayerCmd*)r15)->field_a24;
    r2 = *(u32*)r14;
    return r2;
}
} // n0013c688

// 0013c698 (from src/anon/tiny_auto80_queue.cpp)
namespace n0013c698 {
// Returns 1 if the battle command menu has a current player command whose command element id is
// nonzero, else 0.
u32 obj_has_sub(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("obj_has_sub");
u32 obj_has_sub(u32 commandDrawArg, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {                
    u32 commandDraw = commandDrawArg, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r14 = (u32)((DkCommandDraw*)commandDraw)->player_cmd;
    r2 = 0u;
    if (r14 != 0u) {
        r15 = (u32)((CmdDrawPlayerCmd*)r14)->cmd_elem_id;
        r2 = ((u32)0u < (u32)r15);
    }
    return r2;
}
} // n0013c698

// 0013c6b8 (from src/anon/tiny_auto80_queue.cpp)
namespace n0013c6b8 {
u32 obj_has_sub(...) asm("obj_has_sub");
extern u8 dk_command_draw_instance asm("dk_command_draw_instance");
// Returns whether the command menu exists and has a sub menu open.
u32 command_draw_global_has_sub(void) asm("command_draw_global_has_sub");
u32 command_draw_global_has_sub(void) {
    u32 r14 = *(u32*)&dk_command_draw_instance;
    u32 result = 0u;
    if (r14 != 0u) {
        result = obj_has_sub(r14);
    }
    return result;
}
} // n0013c6b8

// 0013c6e8 (from src/anon/tiny_auto80_queue.cpp)
namespace n0013c6e8 {
u32 dk__COMMAND_DRAW__getPlayerCmdA24Value(...) asm("dk__COMMAND_DRAW__getPlayerCmdA24Value");
extern u8 dk_command_draw_instance asm("dk_command_draw_instance");
// Returns the command menu's player command value, or 0 if there is no command menu.
u32 command_draw_global_get_cmd_a24(void) asm("command_draw_global_get_cmd_a24");
u32 command_draw_global_get_cmd_a24(void) {
    u32 r14 = *(u32*)&dk_command_draw_instance;
    if (r14 != 0u) {
        return dk__COMMAND_DRAW__getPlayerCmdA24Value(r14);
    }
    return 0u;
}
} // n0013c6e8

// 0013c720 (from src/anon/tiny_more2.cpp)
namespace n0013c720 {
extern u32 dk_command_draw_instance asm("dk_command_draw_instance");
void command_draw_global_set_fe(u32 a0,u32 a1,u32 a2,u32 a3) asm("command_draw_global_set_fe");
void command_draw_global_set_fe(u32 a0,u32 a1,u32 a2,u32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; u32 p=dk_command_draw_instance; ((DkCommandDraw*)p)->field_fe = (u8)((u32)((s32)1)); }
} // n0013c720

// 0013c738 (from src/anon/batch_w58.cpp)
namespace n0013c738 {
struct VObj { void** vt; };
VObj* func_0016b0d0(void) asm("func_0016b0d0");
// Pad state returned by func_00167f18.
struct PadState { u8 pad_0x0[8]; u64 trig; };
PadState* func_00167f18(s32) asm("func_00167f18");
s32 obj_has_sub(u8*) asm("obj_has_sub");
s32 func_0013c8b0(u8*) asm("func_0013c8b0");
// Returns 1 when the command menu animation can be skipped (button pressed or a sub menu
// is open); the first call returns 0.
s32 dk__COMMAND_DRAW__is_Command_Skip(u8* p) asm("dk__COMMAND_DRAW__is_Command_Skip");
s32 dk__COMMAND_DRAW__is_Command_Skip(u8* p) {
    if (!p[681]) {
        p[681] = 1;
        return 0;
    }
    VObj* o = func_0016b0d0();
    if (o && ((s32 (*)(void*))o->vt[16])(o)) {
        if (func_00167f18(0)->trig) return 1;
    }
    if (obj_has_sub(p)) return 1;
    return func_0013c8b0(p) != 0;
}
} // n0013c738

// 0013c7d0 (from src/anon/batch_w25.cpp)
namespace n0013c7d0 {
extern void* dk_command_draw_instance asm("dk_command_draw_instance");
extern u8 D_003484a4 asm("D_003484a4");
s32 dk__COMMAND_DRAW__is_Command_Skip(void*) asm("dk__COMMAND_DRAW__is_Command_Skip");
// Returns whether the command menu should be skipped.
s32 dk__COMMAND_DRAW__isCommandSkip(void) asm("dk__COMMAND_DRAW__isCommandSkip");
s32 dk__COMMAND_DRAW__isCommandSkip(void) {
    void* p = dk_command_draw_instance;
    if (p) {
        if (dk__COMMAND_DRAW__is_Command_Skip(p)) return 1;
        if (D_003484a4 == 1) return 1;
    }
    return 0;
}
} // n0013c7d0

// 0013c820 (from src/anon/batch_wcx2.cpp)
namespace n0013c820 {
u32 dk__COMMAND_DRAW__open(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, f32) asm("dk__COMMAND_DRAW__open");
void func_00139570_c820(u32) asm("func_00139570");
void dk__COMMAND_DRAW__openHidden(u32 a0, u32 a1) asm("dk__COMMAND_DRAW__openHidden");
void dk__COMMAND_DRAW__openHidden(u32 a0, u32 a1) {
    func_00139570_c820(dk__COMMAND_DRAW__open(a0, a1, 2, 0, 0, 0, 0, 0, 0x80e6e6e6, 2, 1.0f));
}
} // n0013c820

// 0013c878 (from src/anon/tiny_leaf.cpp)
namespace n0013c878 {
u32 dk__COMMAND_DRAW__isFfClear(u32 a0, u32 a1, u32 a2, u32 a3) asm("dk__COMMAND_DRAW__isFfClear");
u32 dk__COMMAND_DRAW__isFfClear(u32 commandDrawArg, u32 a1, u32 a2, u32 a3) {
    u32 commandDraw = commandDrawArg, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = (u32)((DkCommandDraw*)commandDraw)->mode_changed;
    r2 = ((u32)r2 < 0x00000001u);
    return r2;
}
} // n0013c878

// 0013c888 (from src/anon/tiny_auto80_queue.cpp)
namespace n0013c888 {
// Returns whether the command menu mode changed (by flag or by value), clearing the flag.
u32 dk__COMMAND_DRAW__isModeChanged(u32 a0, u32 a1) asm("dk__COMMAND_DRAW__isModeChanged");
u32 dk__COMMAND_DRAW__isModeChanged(u32 commandDraw, u32 a1) {
    if (((DkCommandDraw*)commandDraw)->mode_changed == (u8)1u) {
        ((DkCommandDraw*)commandDraw)->mode_changed = (u8)0u;
        return 1u;
    }
    return (u32)((a1 ^ ((DkCommandDraw*)commandDraw)->last_mode) != 0u);
}
} // n0013c888

// 0013c8b0
namespace dk {
extern u8 dk_command_draw_instance asm("dk_command_draw_instance");
extern "C" u32 dk_command_draw_top_menu_is_14(...);
extern "C" u32 YS__COMMAND_MENU__is_shortcut_menu(...);
extern "C" u32 func_0013a810(...);
// Returns whether the command menu is in a shortcut menu (not top menu 14), so a skip
// command can be added.
u32 COMMAND_DRAW::isInsertSkipCommand() {
    u32 result;
    u32 cmdDrawPlayerCmd = (u32)((DkCommandDraw*)this)->player_cmd;
    if (cmdDrawPlayerCmd == 0u) {
        result = 0u;
    } else {
        u32 s0 = (u32)((CmdDrawPlayerCmd*)cmdDrawPlayerCmd)->stack_u32[0];
        if (dk_command_draw_top_menu_is_14() != 0u) {
            result = 0u;
        } else {
            result = YS__COMMAND_MENU__is_shortcut_menu(s0);  // state_in_set_5_10_13to18
        }
    }
    return result;
}
}  // namespace dk

// 0013c900 (from src/anon/tiny_auto80_queue.cpp)
namespace n0013c900 {
void dk__COMMAND_DRAW__releaseRows(...) asm("dk__COMMAND_DRAW__releaseRows");
// Releases the command menu rows of a page if its command count changed.
void dk__COMMAND_DRAW__releaseRowsIfCountChanged(u32 a0, u32 a1, u32 a2, u32 a3) asm("dk__COMMAND_DRAW__releaseRowsIfCountChanged");
void dk__COMMAND_DRAW__releaseRowsIfCountChanged(u32 commandDraw, u32 a1, u32 cmdMenu, u32 a3) {
    u32 count = ((CmdMenu*)cmdMenu)->count;
    u32 t6 = ((DkCommandDraw*)commandDraw)->page_count[a1];
    if (t6 != count) {
        dk__COMMAND_DRAW__releaseRows(commandDraw, a1, a3);
    }
}
} // n0013c900

// 0013c938 (from src/anon/batch_w8019_nsa.c)
namespace n0013c938 {
typedef CmdDrawPlayerCmd Q;
typedef DkCommandDraw P;
extern u32 D_004573c0[4] asm("D_004573c0");
void dk__COMMAND_DRAW__drawBG(P*) asm("dk__COMMAND_DRAW__drawBG");
u32 w8019_GetMode(void) asm("_ZN2YS6STATUS7GetModeEv");
void dk__COMMAND_DRAW__recom(P*, s32) asm("dk__COMMAND_DRAW__recom");
void dk__COMMAND_DRAW__releaseSlotsFromStart(P*) asm("dk__COMMAND_DRAW__releaseSlotsFromStart");
s32 YS__COMMAND_MENU__is_shortcut_menu(u32*) asm("YS__COMMAND_MENU__is_shortcut_menu");
void dk__COMMAND_DRAW__releaseRowsIfCountChanged(P*, s32, u32*, s32) asm("dk__COMMAND_DRAW__releaseRowsIfCountChanged");
u32 dk__COMMAND_DRAW__isFfClear(P*) asm("dk__COMMAND_DRAW__isFfClear");
void dk__COMMAND_DRAW__shortCut(P*, u32*, u32) asm("dk__COMMAND_DRAW__shortCut");
u32 dk__COMMAND_DRAW__isModeChanged(P*, u32) asm("dk__COMMAND_DRAW__isModeChanged");
void dk__COMMAND_DRAW__drawCommandPage(P*, u32*, s32, u32, u32) asm("dk__COMMAND_DRAW__drawCommandPage");
// Per-frame update of the battle command menu display: draws the background, handles the
// reaction command and redraws rows when the menu changes.
void dk__COMMAND_DRAW__update(P* p) asm("dk__COMMAND_DRAW__update");
void dk__COMMAND_DRAW__update(P* p)
{
    s32 i, j, k, n;
    u32 t, m;
    Q* q;
    u32* e;
    dk__COMMAND_DRAW__drawBG(p);
    t = w8019_GetMode();
    for (j = 0; j < 4; j++) D_004573c0[j] = 0;
    q = p->player_cmd;
    e = q->stack_u32[0];
    if (q->sp_u32) n = (q->sp_u32 - q->stack_u32) + 1;
    else n = 0;
    if (q->flags & 8) {
        dk__COMMAND_DRAW__recom(p, *e == 10 ? 0 : 4);
    } else if (YS__COMMAND_MENU__is_shortcut_menu(e)) {
        dk__COMMAND_DRAW__releaseRowsIfCountChanged(p, 0, e, n);
        m = dk__COMMAND_DRAW__isFfClear(p);
        dk__COMMAND_DRAW__shortCut(p, e, m);
    } else {
        m = dk__COMMAND_DRAW__isModeChanged(p, t);
        for (i = 0; i < n; i++) {
            e = p->player_cmd->stack_u32[i];
            dk__COMMAND_DRAW__releaseRowsIfCountChanged(p, i, e, n);
            dk__COMMAND_DRAW__drawCommandPage(p, e, i, t, m);
        }
        for (k = n; k < 4; k++) p->page_sel[k] = -1;
    }
    p->menu_type = *p->player_cmd->stack_u32[0];
    dk__COMMAND_DRAW__releaseSlotsFromStart(p);
    p->last_mode = t;
}
} // n0013c938

// 0013cb08 (from src/anon/tiny_auto80_queue.cpp)
namespace n0013cb08 {
// Returns whether the battle command menu's top menu is menu 14.
u32 dk_command_draw_top_menu_is_14(u32 a0, u32 a1, u32 a2, u32 a3) asm("dk_command_draw_top_menu_is_14");
u32 dk_command_draw_top_menu_is_14(u32 commandDraw, u32 a1, u32 a2, u32 a3) {
    u32 cmdDrawPlayerCmd = (u32)((DkCommandDraw*)commandDraw)->player_cmd;
    if (cmdDrawPlayerCmd == 0) return 0;
    u32 t7 = *((CmdDrawPlayerCmd*)cmdDrawPlayerCmd)->stack_u32[0];
    return (u32)((t7 ^ 0xeu) < 1u);
}
} // n0013cb08

// 0013cb30
namespace dk {
// Returns the special image of the command menu (top menu 14 uses a different one).
u32 COMMAND_DRAW::getSqd() {
    if (dk_command_draw_top_menu_is_14(*(u32*)&dk_command_draw_instance) != 0u) {
        return (*(DkCommandDraw**)&dk_command_draw_instance)->special_image;
    }
    u32 command_image = (*(DkCommandDraw**)&dk_command_draw_instance)->command_image;
    if (command_image != 0u) return command_image;
    return func_0013a810();
}
}  // namespace dk

// 0013cb80 (from src/anon/tiny.cpp)
namespace n0013cb80 {
u32 get_global_358050(u32 a0, u32 a1, u32 a2, u32 a3) asm("get_global_358050");
extern u32 dk_command_special_image asm("dk_command_special_image");
u32 get_global_358050(u32 a0, u32 a1, u32 a2, u32 a3) {                      
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)(dk_command_special_image);
}
} // n0013cb80

// 0013cb90
namespace dk {
// Returns 1 if the battle menu shortcut screen is shown (top menu type 14).
u32 COMMAND_DRAW::getShortCutType() {
    u32 r4 = *(u32*)&dk_command_draw_instance;
    u32 result = dk_command_draw_top_menu_is_14(r4);
    result = ((u32)0u < (u32)result);
    return result;
}
}  // namespace dk

// 0013cbb8 (from src/anon/batch_w317.cpp)
namespace n0013cbb8 {
struct W317E { u16 a; u16 id; u8 x; u8 b; u8 c; u8 d; u32 e; };
struct W317H { s32 kind; s32 pad; s32 count; W317E e[1]; };
s32 func_0013cb90(void) asm("func_0013cb90");
u32 YS__COMMAND_ELEM__Get(u32) asm("YS__COMMAND_ELEM__Get");
s32 table_by_arg_flags(u8*, W317H*, u32, s32, s32, s32) asm("table_by_arg_flags");
u32 YS__MESSAGE__Get(u32) asm("YS__MESSAGE__Get");
void dk__COMMAND_DRAW__open(u8*, s32, s32, void*, u32, s32, s32, u32, f32, u32, s32) asm("dk__COMMAND_DRAW__open");
void dk__COMMAND_DRAW__openHidden(u8*, s32) asm("dk__COMMAND_DRAW__openHidden");
void dk__COMMAND_DRAW__recom(u8*, s32) asm("dk__COMMAND_DRAW__recom");
extern s32 D_00348520[][5] asm("D_00348520");
// Opens the shortcut page of the battle command menu display: fills in each shortcut
// entry's name and colour, hiding unused ones.
void dk__COMMAND_DRAW__shortCut(u8* self, W317H* h, u8 a2) asm("dk__COMMAND_DRAW__shortCut");
void dk__COMMAND_DRAW__shortCut(u8* self, W317H* h, u8 a2) {
    self[255] = 1;
    s32 idx = func_0013cb90();
    s32 c0 = D_00348520[idx][0];
    if (h->kind == 10) c0 = 8;
    dk__COMMAND_DRAW__open(self, 0, c0, 0, a2, 28, 388 - h->count * 22, 0, 1.0f, 0x80b4b4b4, 2);
    s32 y = 410 - h->count * 22;
    s32 more = h->count > 0;
    s32 i = 0;
    if (more) {
        W317E* e = h->e;
        W317H* p = h;
        do {
            u8* q = (u8*)YS__COMMAND_ELEM__Get(p->e[0].id);
            s32 c = 0;
            s32 r = table_by_arg_flags(self, h, p->e[0].b, i++, 0, 1);                       
            if (p->e[0].c) c = D_00348520[idx][p->e[0].c];
            p = (W317H*)((u8*)p + 12);
            u32 t = YS__MESSAGE__Get(((YsCommandElem*)q)->msg_id);
            dk__COMMAND_DRAW__open(self, 0, c, e, a2, 28, y, t, 1.0f, r, 2);
            y += 22;
            e++;
        } while (i < h->count);
    }
    ((DkCommandDraw*)self)->page_count[0] = h->count;
    for (s32 j = h->count; j < 7; j++) dk__COMMAND_DRAW__openHidden(self, 0);
    dk__COMMAND_DRAW__recom(self, h->count);
}
} // n0013cbb8

// 0013cdc8 (from src/anon/tiny_auto80_queue.cpp)
namespace n0013cdc8 {
u32 func_0023aa98(...) asm("func_0023aa98");
// Command menu entry: sets its state from its animation sequence.
void dk_command_one_set_state_from_seq(u32 a0, u32 a1) asm("dk_command_one_set_state_from_seq");
void dk_command_one_set_state_from_seq(u32 a0, u32 a1) {
    DkCommandOne* commandOne = (DkCommandOne*)a1;
    if (func_0023aa98((u32)((s32)a1 + (24))) == 0u) {
        commandOne->field_1b0 = 0u;
        return;
    }
    commandOne->field_1b0 = 2u;
}
} // n0013cdc8

// a constant no code loads (retail .rodata 0x36ad54)
extern "C" const s32 D_0036ad54 = 36;

// 0013ce08 (from src/anon/batch_w3700.cpp)
namespace n0013ce08 {
struct W1640Info {
    u16 flags;
    u16 id;
    u8 pad4;
    u8 kind;
};
struct W1640Owner {
    u8 pad0[0xa1c];
    W1640Info info;
};
struct W1640Cmd {
    u8 pad0[0xf0];
    s32 lastId;
    s32 lastCol;
    u8 padF8[0xfc - 0xf8];
    u8 active;
    u8 padFD;
    u8 flash;
    u8 padFF;
    s32 tag;
    u8 pad104[0x29c - 0x104];
    W1640Owner* owner;
    u8 pad2a0[4];
    s32 unk2A4;
};
struct W1640Spr {
    u8 pad0[0x110];
    s32 unk110;
    u8 pad114[0x198 - 0x114];
};
struct W1640Pool {
    u8 pad0[0x3300];
    s32 freeIdx[32];
    s32 nFree;
};
extern s32 D_00348548[][6] asm("D_00348548");
extern s32 D_003484f8[] asm("D_003484f8");
extern const f32 D_0036ad70[] asm("D_0036ad70");
extern W1640Pool* dk_command_draw_sprite_pool asm("dk_command_draw_sprite_pool");
s32 func_0013cb90(void) asm("func_0013cb90");
s32 get_global_358050(void) asm("get_global_358050");
s32 func_0013cb30(void) asm("func_0013cb30");
u8* YS__COMMAND_ELEM__Get(u32) asm("YS__COMMAND_ELEM__Get");
u32 YS__MESSAGE__Get(u32) asm("YS__MESSAGE__Get");
void* dk__COMMAND_DRAW__open(W1640Cmd*, s32, s32, void*, u32, s32, s32, u32, f32, u32, s32) asm("dk__COMMAND_DRAW__open");
void func_00139580(void*) asm("func_00139580");
void func_00139570(void*) asm("func_00139570");
void dk__Obj2D__setLeaveHide(void*) asm("dk__Obj2D__setLeaveHide");
s32 func_001396c0(void*) asm("func_001396c0");
void dk_command_one_set_state_from_seq(W1640Cmd*, void*) asm("dk_command_one_set_state_from_seq");
void dk__Sprite__create(W1640Spr*, s32, s32, s32, s32, s32) asm("dk__Sprite__create");
void func_00138c40(W1640Spr*, s32, s32) asm("func_00138c40");
f32 command_draw_global_get_f2b0(void) asm("command_draw_global_get_f2b0");
void func_00138d48(f32, f32, f32, f32, W1640Spr*) asm("func_00138d48");
static inline __attribute__((always_inline)) W1640Spr* W1640_Alloc(void)
{
    W1640Pool* o = dk_command_draw_sprite_pool;
    o->nFree--;
    return (W1640Spr*)((u8*)o + o->freeIdx[o->nFree] * 0x198);
}
// Rebuilds the battle command menu entries: for each command reads its element and
// message, creates or updates the sprite and sets colours, flash and the open state. `n`
// is probably the entry count or the selected index.
void dk__COMMAND_DRAW__recom(W1640Cmd* self, s32 n) asm("dk__COMMAND_DRAW__recom");
void dk__COMMAND_DRAW__recom(W1640Cmd* self, s32 n)
{
    s32 y = 377 - n * 22;
    s32 idx = func_0013cb90();
    W1640Info* info = &self->owner->info;
    u32 id = info->id;
    u8 kind = info->kind;
    u32 changed = 0;
    if (info->flags & 2) changed = 1;
    if (self->lastId != id) changed = 1;
    s32 c;
    void* p;
    if (id) {
        self->active = 1;
        YsCommandElem* item = (YsCommandElem*)YS__COMMAND_ELEM__Get(id);
        s32 r = idx * 6;
        c = ((s32*)D_00348548)[r];
        if (kind == 7) c = D_00348548[idx][1];
        else if ((u8)((item->flags >> 3) & 1)) c = D_00348548[idx][2];
        if (c != self->lastCol) changed = 1;
        u32 t = YS__MESSAGE__Get(item->msg_id);
        self->tag = t;
        p = dk__COMMAND_DRAW__open(self, 0, c, info, changed, 36, y, t, D_0036ad70[kind], D_003484f8[kind], 2);
        func_00139580(p);
        if (!self->flash) self->tag = 0;
    } else {
        if (self->tag == 0) c = D_00348548[idx][3];
        else c = D_00348548[idx][4];
        p = dk__COMMAND_DRAW__open(self, 0, c, info, changed, 36, y, self->tag, 1.0f, 0x80e6e6e6, 2);
        dk__Obj2D__setLeaveHide(p);
        if (changed != 1) {
            if (self->active != 1) goto hide;
            if (func_001396c0(p)) goto clr;
        }
        func_00139580(p);
        goto common;
    clr:
        self->active = 0;
    hide:
        func_00139570(p);
    }
common:
    dk_command_one_set_state_from_seq(self, p);
    self->lastId = id;
    self->lastCol = c;
    if (self->flash == 1) {
        W1640Spr* s = W1640_Alloc();
        s32 z = get_global_358050() + 32;
        dk__Sprite__create(s, 5303, func_0013cb30(), z, D_00348548[idx][5], 2);
        func_00138c40(s, 36, y);
        func_00138d48(1.0f, 1.0f, 1.0f, command_draw_global_get_f2b0(), s);
        self->flash = 0;
        if (self->unk2A4 && s->unk110 >= 100) {
            s = W1640_Alloc();
            dk__Sprite__create(s, 5400, func_0013cb30(), z, 99, 2);
            func_00138c40(s, 28, 322);
        }
    }
}
} // n0013ce08

// 0013d1d0 (from src/anon/batch_w1732.cpp)
namespace n0013d1d0 {
void func_00139598(void*) asm("func_00139598");
typedef DkCommandDraw S0013d1d0;
void dk__COMMAND_DRAW__hideBGIfFlag8(S0013d1d0* p) asm("dk__COMMAND_DRAW__hideBGIfFlag8");
void dk__COMMAND_DRAW__hideBGIfFlag8(S0013d1d0* p) {
    if (__builtin_expect(p->player_cmd && (p->player_cmd->flags & 8), 0)) func_00139598(&p->sprite);
}
} // n0013d1d0

// 0013d208 (from src/anon/batch_w89.cpp)
// shared by the functions below (was copied into each namespace)
struct Pair8;
struct Pair8 { u32 x, y; };

namespace n0013d208 {
extern Pair8 D_00348578[] asm("D_00348578");
s32 get_global_358050(void) asm("get_global_358050");
s32 func_0013cb90(void) asm("func_0013cb90");
u32 func_0013cb30(void) asm("func_0013cb30");
void dk__Sprite__create(u8*, u32, u32, s32, u32, u32) asm("dk__Sprite__create");
void func_00138c40(u8*, u32, u32) asm("func_00138c40");
f32 mul_float684_692(u8*) asm("mul_float684_692");
void func_00138d48(u8*, f32, f32, f32, f32) asm("func_00138d48");
void dk__COMMAND_DRAW__hideBGIfFlag8(u8*) asm("dk__COMMAND_DRAW__hideBGIfFlag8");
// Creates the command menu background sprite for the current menu size and sets its
// position and fade.
void dk__COMMAND_DRAW__createBGSprite(u8* o) asm("dk__COMMAND_DRAW__createBGSprite");
void dk__COMMAND_DRAW__createBGSprite(u8* o) {
    s32 a = get_global_358050();                      
    u8* s = (u8*)&((DkCommandDraw*)o)->sprite;
    s32 b = func_0013cb90();
    a += 32;
    u32 c = func_0013cb30();
    Pair8* e = &D_00348578[b];
    dk__Sprite__create(s, 5301, c, a, e->x, 1);
    func_00138c40(s, 28, 322);
    ((DkSprite*)s)->sq_num = e->y;
    f32 r = mul_float684_692(o);                     
    func_00138d48(s, 1.0f, 1.0f, 1.0f, r);
    dk__COMMAND_DRAW__hideBGIfFlag8(o);
}
} // n0013d208

// 0013d2d0 (from src/anon/batch_w68.cpp)
namespace n0013d2d0 {
struct Pair1 { u32 a, b; };
extern Pair1 D_00348578[] asm("D_00348578");
u8* get_global_358050(void) asm("get_global_358050");
s32 func_0013cb90(void) asm("func_0013cb90");
u32 func_0013cb30(void) asm("func_0013cb30");
void dk__Sprite__create(void*, u32, u32, void*, u32, u32) asm("dk__Sprite__create");
void func_00138c40(void*, u32, u32) asm("func_00138c40");
f32 mul_float684_692(void*) asm("mul_float684_692");
void func_00138d48(void*, f32, f32, f32, f32) asm("func_00138d48");
void dk__COMMAND_DRAW__hideBGIfFlag8(void*) asm("dk__COMMAND_DRAW__hideBGIfFlag8");
// Command menu: creates the background sprite.
void dk__COMMAND_DRAW__createBGSprite_2(u8* p) asm("dk__COMMAND_DRAW__createBGSprite_2");
void dk__COMMAND_DRAW__createBGSprite_2(u8* p) {
    u8* s = (u8*)&((DkCommandDraw*)p)->sprite;
    u8* a = get_global_358050();                      
    s32 i = func_0013cb90();
    dk__Sprite__create(s, 5301, func_0013cb30(), a + 32, D_00348578[i].b, 1);
    func_00138c40(s, 28, 322);
    func_00138d48(s, 1.0f, 1.0f, 1.0f, mul_float684_692(p));
    dk__COMMAND_DRAW__hideBGIfFlag8(p);
}
} // n0013d2d0

// 0013d390 (from src/anon/auto80_199_queue.cpp)
namespace n0013d390 {
extern Pair8 D_00348578[] asm("D_00348578");
// Command menu display: returns 1 if the background sprite is busy or a command skip is
// active (then plays the skip animation), else 0.
u32 dk__COMMAND_DRAW__updateBGSkip(u32 a0) asm("dk__COMMAND_DRAW__updateBGSkip");
u32 dk__COMMAND_DRAW__updateBGSkip(u32 commandDraw) {
    u32 sprite = (u32)&((DkCommandDraw*)commandDraw)->sprite;
    u32 v0;

    if (((DkSprite*)sprite)->field_194 != 0) {
        goto Lret1;
    }

    if (dk__COMMAND_DRAW__isCommandSkip() == 0) {
        goto Lret0;
    }

    v0 = func_0013cb90();
    func_00138c10(sprite, D_00348578[v0].y);

Lret1:
    return 1;
Lret0:
    return 0;
}
} // n0013d390

// 0013d3f8 (from src/anon/batch_wcx.cpp)
namespace n0013d3f8 {
s32 dk__COMMAND_DRAW__updateBGSkip(void) asm("dk__COMMAND_DRAW__updateBGSkip");
void dk__Obj2D__setPauseGroup(s32) asm("dk__Obj2D__setPauseGroup");
void dk__Obj2D__localHideByOwner(s32) asm("dk__Obj2D__localHideByOwner");
void dk__Obj2D__resetPauseGroup(s32) asm("dk__Obj2D__resetPauseGroup");
void dk__Obj2D__localShowGroup(s32) asm("dk__Obj2D__localShowGroup");
void command_draw_global_set_f2b0(f32) asm("command_draw_global_set_f2b0");
f32 mul_float684_692(u8*) asm("mul_float684_692");
void func_00138d48(u8*, f32, f32, f32, f32) asm("func_00138d48");
// Draws the command menu background: until byte 253 is set, hides menu group 2 while updateBGSkip
// returns 0, and once it returns nonzero sets byte 253 and shows the group. Then always sets the
// sprite colour and fade.
void dk__COMMAND_DRAW__drawBG(u8* p) asm("dk__COMMAND_DRAW__drawBG");
void dk__COMMAND_DRAW__drawBG(u8* p)
{
    if (!p[253]) {
        if (dk__COMMAND_DRAW__updateBGSkip() == 0) {
            dk__Obj2D__setPauseGroup(2);
            dk__Obj2D__localHideByOwner(2);
        } else {
            p[253] = 1;
            command_draw_global_set_f2b0(1.0f);
            dk__Obj2D__resetPauseGroup(2);
            dk__Obj2D__localShowGroup(2);
        }
    }
    func_00138d48((u8*)&((DkCommandDraw*)p)->sprite, 1.0f, 1.0f, 1.0f, mul_float684_692(p));
}
} // n0013d3f8

// 0013d498
namespace dk {
// Returns whether the battle command menu shows a special command top menu; 0 if there is no command menu.
u32 COMMAND_DRAW::isSpecialCommand() {
    u32 t6 = *(u32*)&dk_command_draw_instance;
    u32 ret = 0u;
    if (t6 != 0u) {
        ret = dk_command_draw_top_menu_is_14(t6);
    }
    return ret;
}
}  // namespace dk

// 0013d4c8 (from src/anon/auto80_199_queue.cpp)
namespace n0013d4c8 {
void dk__COMMAND_DRAW__releaseSlotsFromStart(u32 a0) asm("dk__COMMAND_DRAW__releaseSlotsFromStart");
// Resets the command menu display: clears four global words, releases its slots and
// clears its background, mode and state fields.
void command_draw_global_reset(void) asm("command_draw_global_reset");
void command_draw_global_reset(void) {
    u32* p = &D_004573c0;
    s32 i = 3;

L0013d4e0:
    *p = 0;
    i = i - 1;
    if (i >= 0) {
        p = (u32*)((u8*)p + 4);
        goto L0013d4e0;
    }

    dk__COMMAND_DRAW__releaseSlotsFromStart(dk_command_draw_instance);
    ((DkCommandDraw*)dk_command_draw_instance)->bg_shown = 0;
    ((DkCommandDraw*)dk_command_draw_instance)->field_fc = 0;
    ((DkCommandDraw*)dk_command_draw_instance)->field_2a9 = 0;
    ((DkCommandDraw*)dk_command_draw_instance)->field_f0 = 0;
    ((DkCommandDraw*)dk_command_draw_instance)->field_f4 = -1;
    ((DkCommandDraw*)dk_command_draw_instance)->mode_changed = 0;
    dk__COMMAND_DRAW__resetBGskip();
}
} // n0013d4c8

// 0013d550 (from src/anon/batch_w80.cpp)
namespace n0013d550 {
typedef DkCommandDraw U0_Ctx;
struct U0_Cfg { u32 f0, f4, f8, f12; };
extern U0_Ctx* dk_command_draw_instance asm("dk_command_draw_instance");
extern u8* dk_command_special_image asm("dk_command_special_image");
extern U0_Cfg D_00348578 asm("D_00348578");
void func_0013b348(u32) asm("func_0013b348");
void YI__IMAGE__Init(u8*, u32) asm("YI__IMAGE__Init");
s32 func_0013a9d0(void) asm("func_0013a9d0");
void YI__IMAGE__ClutGray(u8*, f32) asm("YI__IMAGE__ClutGray");
void YI__IMAGE__InitLoadImage(u8*) asm("YI__IMAGE__InitLoadImage");
void command_draw_global_reset(void) asm("command_draw_global_reset");
u8* get_global_358050(void) asm("get_global_358050");
void dk__Sprite__initSqd(u8*, u32, u8*, u32) asm("dk__Sprite__initSqd");
void command_draw_global_set_f2b0(f32) asm("command_draw_global_set_f2b0");
// Sets the picture for the special command (reaction/limit) slot of the command menu,
// gray when disabled.
void dk__COMMAND_DRAW__setSpecialCommandImage(u32 a, u32 b) asm("dk__COMMAND_DRAW__setSpecialCommandImage");
void dk__COMMAND_DRAW__setSpecialCommandImage(u32 a, u32 b) {
    u8* s;
    if (!dk_command_draw_instance) func_0013b348(0);
    s = dk_command_special_image + 32;
    YI__IMAGE__Init(s, a);
    if (func_0013a9d0()) YI__IMAGE__ClutGray(s, 0.95f);
    YI__IMAGE__InitLoadImage(s);                            
    dk_command_draw_instance->special_image = b;
    command_draw_global_reset();
    dk__Sprite__initSqd((u8*)&dk_command_draw_instance->sprite, b, get_global_358050() + 32, D_00348578.f8);
    dk_command_draw_instance->sprite.sq_num = D_00348578.f12;
    command_draw_global_set_f2b0(0.0f);
}
} // n0013d550

// 0013d620 (from src/anon/batch_w55.cpp)
namespace n0013d620 {
void func_00138698(u32, u32) asm("func_00138698");
u32 dk_field2dd_get_imd_command(void) asm("dk_field2dd_get_imd_command");
void command_draw_global_reset(void) asm("command_draw_global_reset");
u32 func_0013a810(void) asm("func_0013a810");
u32 get_global_358050(void) asm("get_global_358050");
void dk__Sprite__initSqd(u32, u32, u32, u32) asm("dk__Sprite__initSqd");
void command_draw_global_set_f2b0(f32) asm("command_draw_global_set_f2b0");
extern u32 dk_command_special_image asm("dk_command_special_image");
extern u8* dk_command_draw_instance asm("dk_command_draw_instance");
extern u32 D_00348578[2] asm("D_00348578");
// Resets the special command image of the battle command menu to the default.
void dk__COMMAND_DRAW__resetSpecialCommandImage(void) asm("dk__COMMAND_DRAW__resetSpecialCommandImage");
void dk__COMMAND_DRAW__resetSpecialCommandImage(void) {
    func_00138698(dk_command_special_image, dk_field2dd_get_imd_command());
    ((DkCommandDraw*)dk_command_draw_instance)->special_image = 0;
    command_draw_global_reset();
    u32 s = func_0013a810();
    u32 v = get_global_358050();                      
    dk__Sprite__initSqd((u32)&((DkCommandDraw*)dk_command_draw_instance)->sprite, s, v + 32, D_00348578[0]);
    ((DkCommandDraw*)dk_command_draw_instance)->sprite.sq_num = D_00348578[1];
    command_draw_global_set_f2b0(0.0f);
}
} // n0013d620

// 0013d6b0 (from src/anon/batch_wcx.cpp)
namespace n0013d6b0 {
extern u8* dk_command_draw_instance asm("dk_command_draw_instance");
extern u32 dk_command_special_image asm("dk_command_special_image");
struct P2 { u32 a, b; };
extern P2 D_00348578 asm("D_00348578");
void func_0013b348(s32) asm("func_0013b348");
void func_00138698(u32, u32) asm("func_00138698");
void command_draw_global_reset(void) asm("command_draw_global_reset");
u8* get_global_358050(void) asm("get_global_358050");
void dk__Sprite__initSqd(u8*, u32, u8*, u32) asm("dk__Sprite__initSqd");
void command_draw_global_set_f2b0(f32) asm("command_draw_global_set_f2b0");
// Sets the special command image of the battle command menu, creating the menu first if
// needed.
void dk__COMMAND_DRAW__setCommandImage(u32 a, u32 b) asm("dk__COMMAND_DRAW__setCommandImage");
void dk__COMMAND_DRAW__setCommandImage(u32 a, u32 b)
{
    if (!dk_command_draw_instance) func_0013b348(0);
    func_00138698(dk_command_special_image, a);
    ((DkCommandDraw*)dk_command_draw_instance)->command_image = b;
    command_draw_global_reset();
    u8* r = get_global_358050();                      
    dk__Sprite__initSqd((u8*)&((DkCommandDraw*)dk_command_draw_instance)->sprite, b, r + 32, D_00348578.a);
    ((DkCommandDraw*)dk_command_draw_instance)->sprite.sq_num = D_00348578.b;
    command_draw_global_set_f2b0(0.0f);
}
} // n0013d6b0

// 0013d750 (from src/anon/batch_w25.cpp)
namespace n0013d750 {
extern void* dk_command_draw_instance asm("dk_command_draw_instance");
void dk__COMMAND_DRAW__resetSpecialCommandImage(void) asm("dk__COMMAND_DRAW__resetSpecialCommandImage");
void dk__COMMAND_DRAW__clearSlots(void*) asm("dk__COMMAND_DRAW__clearSlots");
void dk__COMMAND_DRAW__setBGskip(void) asm("dk__COMMAND_DRAW__setBGskip");
void TASK__kill(u32) asm("TASK__kill");
// Clears the command image: resets the special command picture and all command slots.
void dk__COMMAND_DRAW__resetCommandImageTask(u32 a) asm("dk__COMMAND_DRAW__resetCommandImageTask");
void dk__COMMAND_DRAW__resetCommandImageTask(u32 a) {
    dk__COMMAND_DRAW__resetSpecialCommandImage();
    dk__COMMAND_DRAW__clearSlots(dk_command_draw_instance);
    ((DkCommandDraw*)dk_command_draw_instance)->command_image = 0;
    dk__COMMAND_DRAW__setBGskip();
    TASK__kill(a);
}
} // n0013d750

// 0013d798 (from src/anon/batch_w5.cpp)
namespace n0013d798 {
void dk__COMMAND_DRAW__resetCommandImageTask(void) asm("dk__COMMAND_DRAW__resetCommandImageTask");
void func_00102c18(u32, u32, void (*)(void)) asm("func_00102c18");
void dk__COMMAND_DRAW__resetCommandImage(void) asm("dk__COMMAND_DRAW__resetCommandImage");
void dk__COMMAND_DRAW__resetCommandImage(void) {
    func_00102c18(1, 100000, dk__COMMAND_DRAW__resetCommandImageTask);
}
} // n0013d798

// 0013d7c0 (from src/anon/tiny.cpp)
namespace n0013d7c0 {
extern u32 D_003484a4 asm("D_003484a4");
void dk__COMMAND_DRAW__setBGskip(u32 a0, u32 a1, u32 a2, u32 a3) asm("dk__COMMAND_DRAW__setBGskip");
void dk__COMMAND_DRAW__setBGskip(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    u32 v = (u32)((s32)1);
    *(u8*)&D_003484a4 = (u8)v;
}
} // n0013d7c0

// 0013d7d0 (from src/anon/tiny.cpp)
namespace n0013d7d0 {
void dk__COMMAND_DRAW__resetBGskip(u32 a0, u32 a1, u32 a2, u32 a3) asm("dk__COMMAND_DRAW__resetBGskip");
extern u8 D_003484a4 asm("D_003484a4");
void dk__COMMAND_DRAW__resetBGskip(u32 a0, u32 a1, u32 a2, u32 a3) {
    D_003484a4 = (u8)0;
}
} // n0013d7d0

// 0013d7e0
namespace dk {
extern u32 D_003485e8 asm("D_003485e8");
extern u32 dk_gauge_draw_friend1 asm("dk_gauge_draw_friend1");
void* GAUGE_DRAW::getImage() {
    u32 p = D_003485e8;
    return (void*)((s32)p + 32);
}
}  // namespace dk

// 0013d7f0
namespace dk {
u32 GAUGE_DRAW::getFriend1() { return dk_gauge_draw_friend1; }
}  // namespace dk

// 0013d800 (never written before)
namespace n0013d800 {
extern u32 D_003485f4 asm("D_003485f4");
u32 func_0013d800() asm("func_0013d800");
u32 func_0013d800() { return D_003485f4; }
} // n0013d800

// 0013d810 (from src/anon/tiny.cpp)
namespace n0013d810 {
u32 gauge_draw_get_global_3485f8(u32 a0, u32 a1, u32 a2, u32 a3) asm("gauge_draw_get_global_3485f8");
extern u32 D_003485f8 asm("D_003485f8");
u32 gauge_draw_get_global_3485f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)(D_003485f8);
}
} // n0013d810

// 0013d820 (from src/anon/batch_w1956_nsa.cpp)
namespace n0013d820 {
struct Heap1956;
struct HeapVt1956 { void* (*alloc)(Heap1956*, u32, u32); };
struct Heap1956 { HeapVt1956* vt; };
struct Sys1956 { u8 pad[20]; Heap1956* heap; };
struct Obj13d820w1956 { u32 vt; u32 f4; u32 f8; u32 f12; u8 pad[16]; u8 sub[1]; };
extern Sys1956* dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 dk_sprite_image_vtable[] asm("dk_sprite_image_vtable");
extern u8 dk_gauge_draw_on asm("dk_gauge_draw_on");
extern Obj13d820w1956* D_003485e8 asm("D_003485e8");
extern void* D_003485ec asm("D_003485ec");
extern void* dk_gauge_draw_friend1 asm("dk_gauge_draw_friend1");
extern void* D_003485f4 asm("D_003485f4");
extern void* D_003485f8 asm("D_003485f8");
void func_002361a0(void*) asm("func_002361a0");
void obj_3d00_ctor(void*) asm("obj_3d00_ctor");
void dk__GAUGE_FRIEND__ctor(void*) asm("dk__GAUGE_FRIEND__ctor");
void dk__GAUGE_ENEMY__ctor(void*) asm("dk__GAUGE_ENEMY__ctor");
s32 func_0013a7d0(s32) asm("func_0013a7d0");
void dk__SpriteImage__create(void*, s32, s32, s32) asm("dk__SpriteImage__create");
s32 func_0013dda0(s32) asm("func_0013dda0");
void dk__GAUGE_FRIEND__create(void*, s32, s32) asm("dk__GAUGE_FRIEND__create");
void dk__GAUGE_PLAYER__create(void*, s32) asm("dk__GAUGE_PLAYER__create");
void dk__GAUGE_ENEMY__create(void*) asm("dk__GAUGE_ENEMY__create");
void dk__GAUGE_DRAW__off(void) asm("dk__GAUGE_DRAW__off");
// Creates all HUD gauges: allocates their heap and builds the player, friend and enemy
// gauges and their sprite images.
void dk_gauge_draw_create_all(void) asm("_Z24dk_gauge_draw_create_allv");
void dk_gauge_draw_create_all(void) {
    Heap1956* h;
    void* p;
    dk_gauge_draw_on = 0;
    h = dk_obj2d_heap->heap;
    Obj13d820w1956* o = (Obj13d820w1956*)h->vt->alloc(h, 448, 0);
    o->f12 = 0;
    o->vt = (u32)dk_sprite_image_vtable;
    func_002361a0(o->sub + 0);
    D_003485e8 = o;
    h = dk_obj2d_heap->heap;
    p = h->vt->alloc(h, 15616, 0);
    obj_3d00_ctor(p);
    D_003485ec = p;
    h = dk_obj2d_heap->heap;
    p = h->vt->alloc(h, 5552, 0);
    dk__GAUGE_FRIEND__ctor(p);
    dk_gauge_draw_friend1 = p;
    h = dk_obj2d_heap->heap;
    p = h->vt->alloc(h, 5552, 0);
    dk__GAUGE_FRIEND__ctor(p);
    D_003485f4 = p;
    h = dk_obj2d_heap->heap;
    p = h->vt->alloc(h, 15588, 0);
    dk__GAUGE_ENEMY__ctor(p);
    D_003485f8 = p;
    dk__SpriteImage__create(D_003485e8, 6000, func_0013a7d0(1), 0);
    dk__GAUGE_FRIEND__create(D_003485f4, func_0013dda0(2), 1);
    dk__GAUGE_FRIEND__create(dk_gauge_draw_friend1, func_0013dda0(1), 0);
    dk__GAUGE_PLAYER__create(D_003485ec, func_0013dda0(0));
    dk__GAUGE_ENEMY__create(D_003485f8);
    dk__GAUGE_DRAW__off();
}
} // n0013d820

// 0013d9e0 (from src/anon/batch_w81.cpp)
namespace n0013d9e0 {
struct VObj0 { void (**vt)(VObj0*); };
extern VObj0* D_003485f8 asm("D_003485f8");
extern VObj0* D_003485f4 asm("D_003485f4");
extern VObj0* dk_gauge_draw_friend1 asm("dk_gauge_draw_friend1");
extern VObj0* D_003485ec asm("D_003485ec");
extern VObj0* D_003485e8 asm("D_003485e8");
// Deletes all HUD gauge objects (player, allies, enemy) that exist.
void dk_gauge_draw_destroy_all(void) asm("_Z25dk_gauge_draw_destroy_allv");
void dk_gauge_draw_destroy_all(void) {
    if (D_003485f8) { D_003485f8->vt[4](D_003485f8); D_003485f8 = 0; }
    if (D_003485f4) { D_003485f4->vt[4](D_003485f4); D_003485f4 = 0; }
    if (dk_gauge_draw_friend1) { dk_gauge_draw_friend1->vt[4](dk_gauge_draw_friend1); dk_gauge_draw_friend1 = 0; }
    if (D_003485ec) { D_003485ec->vt[4](D_003485ec); D_003485ec = 0; }
    if (D_003485e8) { D_003485e8->vt[4](D_003485e8); D_003485e8 = 0; }
}
} // n0013d9e0

// 0013dab0 (from src/anon/tiny_wrappers_imp.cpp)
namespace n0013dab0 {
u32 dk__GAUGE_DRAW__on(u32, u32, u32, u32) asm("dk__GAUGE_DRAW__on");
u32 gauge_draw_on_set_flag(u32 a0, u32 a1, u32 a2, u32 a3) asm("gauge_draw_on_set_flag");
extern u8 dk_gauge_draw_on asm("dk_gauge_draw_on");
// Turns the HUD gauges on.
u32 gauge_draw_on_set_flag(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r14 = 0u, r15 = 0u;
    r14 = (u32)((s32)0u + (1));
    dk_gauge_draw_on = (u8)r14;
    return dk__GAUGE_DRAW__on(r4, r5, r6, r7);
}
} // n0013dab0

// 0013dad0 (from src/anon/tiny_jal_wrappers.cpp)
namespace n0013dad0 {
u32 dk__GAUGE_DRAW__off(u32, u32, u32, u32) asm("dk__GAUGE_DRAW__off");
u32 dk__GAUGE_DRAW__drawEnd(u32 a0, u32 a1, u32 a2, u32 a3) asm("dk__GAUGE_DRAW__drawEnd");
extern u8 dk_gauge_draw_on asm("dk_gauge_draw_on");
// HUD gauge draw end: turns the gauges off and clears their shown flag.
u32 dk__GAUGE_DRAW__drawEnd(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u;
    r2 = dk__GAUGE_DRAW__off(r4, r5, r6, r7);
    dk_gauge_draw_on = (u8)0u;
    return r2;
}
} // n0013dad0

// 0013daf8 (from src/anon/auto80_199_queue.cpp)
namespace n0013daf8 {
// Turns the HUD gauges back on: re-shows 2D groups 3 to 6 and resets their local pause
// state (skipped when the gauge draw is disabled).
void dk__GAUGE_DRAW__on(void) asm("dk__GAUGE_DRAW__on");
void dk__GAUGE_DRAW__on(void) {
    if (dk_gauge_draw_on == 0) {
        return;
    }

    func_00139858(3);
    dk__Obj2D__resetLocalPauseGroup(3);
    func_00139858(4);
    dk__Obj2D__resetLocalPauseGroup(4);
    func_00139858(5);
    dk__Obj2D__resetLocalPauseGroup(5);
    func_00139858(6);
    dk__Obj2D__resetLocalPauseGroup(6);
}
} // n0013daf8

// 0013db60 (from src/anon/tiny_auto80_solver.cpp)
namespace n0013db60 {
u32 dk__Obj2D__hideGroup(u32, u32, u32, u32, u32, u32, u32, u32) asm("dk__Obj2D__hideGroup");
u32 dk__Obj2D__setLocalPauseGroup(u32, u32, u32, u32, u32, u32, u32, u32) asm("dk__Obj2D__setLocalPauseGroup");
u32 dk__GAUGE_DRAW__off(void) asm("dk__GAUGE_DRAW__off");
// Hides the HUD gauges (2D groups 3 to 6) and pauses them.
u32 dk__GAUGE_DRAW__off(void) asm("dk__GAUGE_DRAW__off");
u32 dk__GAUGE_DRAW__off(void) {
    ((u32(*)(u32))dk__Obj2D__hideGroup)(3);
    ((u32(*)(u32))dk__Obj2D__setLocalPauseGroup)(3);
    ((u32(*)(u32))dk__Obj2D__hideGroup)(4);
    ((u32(*)(u32))dk__Obj2D__setLocalPauseGroup)(4);
    ((u32(*)(u32))dk__Obj2D__hideGroup)(5);
    ((u32(*)(u32))dk__Obj2D__setLocalPauseGroup)(5);
    ((u32(*)(u32))dk__Obj2D__hideGroup)(6);
    return ((u32(*)(u32))dk__Obj2D__setLocalPauseGroup)(6);
}
} // n0013db60

// 0013dbb0
namespace dk {
extern u8 D_003485ec asm("D_003485ec");
extern "C" void func_00157880(u32);
// Turns the HP gauge alert off if an alert is running.
void GAUGE_DRAW::checkAlertOff() {
    u32 t6 = *(u32*)&D_003485ec;
    if (t6 != 0u) {
        func_00157880(t6);
    }
}
}  // namespace dk

// 0013dbe0 (from src/anon/tiny_auto80_queue.cpp)
namespace n0013dbe0 {
void dk__GAUGE__clearObjs(u32 a0) asm("dk__GAUGE__clearObjs");
void dk__GAUGE__clearObjs(u32 gaugeSlots) {
    s32 t7 = 2;
    do {
        ((GaugeSlots*)gaugeSlots)->obj[0] = 0u;
        t7 = (s32)(t7 + (-1));
        ((GaugeSlots*)gaugeSlots)->flags[0] = 0u;
        gaugeSlots = (u32)((s32)gaugeSlots + (4));
    } while (t7 >= 0);
}
} // n0013dbe0

// 0013dc08 (from src/anon/tiny_auto80_queue.cpp)
namespace n0013dc08 {
// Returns the index of an object in the 3-slot gauge list, or -1.
u32 dk__GAUGE__findObjIndex(u32 a0, u32 a1) asm("dk__GAUGE__findObjIndex");
u32 dk__GAUGE__findObjIndex(u32 a0, u32 a1) {                       
    for (s32 i = 0; i < 3; i++) {
        if (((u32*)a0)[i] == a1) return (u32)i;
    }
    return (u32)((s32)0u + (-1));
}
} // n0013dc08

// 0013dc38 (from src/anon/tiny_leaf.cpp)
namespace n0013dc38 {
// Puts an object into gauge slot n and marks it changed.
void dk__GAUGE__setObj(u32 a0, u32 a1, u32 a2, u32 a3) asm("dk__GAUGE__setObj");
void dk__GAUGE__setObj(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r15 = 0u;
    GaugeSlots* g = (GaugeSlots*)r4;
    r15 = g->flags[r5];
    g->obj[r5] = r6;
    r15 = (u32)(r15 | 0x0001u);
    g->flags[r5] = r15;
}
} // n0013dc38

// 0013dc58 (from src/anon/tiny_leaf.cpp)
namespace n0013dc58 {
// Clears gauge slot n and marks it changed.
void dk__GAUGE__clearObj(u32 a0, u32 a1, u32 a2, u32 a3) asm("dk__GAUGE__clearObj");
void dk__GAUGE__clearObj(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r15 = 0u;
    GaugeSlots* g = (GaugeSlots*)r4;
    r15 = g->flags[r5];
    g->obj[r5] = 0u;
    r15 = (u32)(r15 | 0x0001u);
    g->flags[r5] = r15;
}
} // n0013dc58

// 0013dc78 (from src/anon/tiny_auto80_queue.cpp)
namespace n0013dc78 {
// Sets bit `bit` of flag group `group` in the gauge flag words.
void dk__GAUGE__setFlag(u32 a0, u32 a1, u32 a2) asm("dk__GAUGE__setFlag");
void dk__GAUGE__setFlag(u32 addr, u32 group, u32 bit) {
    group = (u32)(group << 2);
    u32 idx = (u32)(bit >> 5);
    addr = (u32)(addr + group);
    idx = (u32)(idx << 2);
    addr = (u32)((s32)addr + (12));
    addr = (u32)(addr + idx);
    bit = (u32)(bit & 31u);
    u32 val = *(u32*)addr;
    u32 mask = 1u;
    mask = (u32)(mask << (bit & 31u));
    val = (u32)(val | mask);
    *(u32*)addr = val;
}
} // n0013dc78

// 0013dcb0 (from src/anon/tiny_auto80_solver.cpp)
namespace n0013dcb0 {
void dk__GAUGE__resetFlag(u32, u32, u32, u32, u32, u32, u32, u32) asm("dk__GAUGE__resetFlag");
// Clears bit `bit` of flag group `group` in the gauge flag words.
void dk__GAUGE__resetFlag(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("dk__GAUGE__resetFlag");
void dk__GAUGE__resetFlag(u32 addr, u32 group, u32 bit, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    group <<= 2;
    u32 idx = bit >> 5;
    addr += group;
    idx <<= 2;
    addr += 12;
    bit &= 31;
    addr += idx;
    u32 mask = 1;
    u32 val = *(u32*)addr;
    mask <<= bit;
    mask = ~mask;
    val &= mask;
    *(u32*)addr = val;
}
} // n0013dcb0

// 0013dce8 (from src/anon/tiny_leaf_more.cpp)
namespace n0013dce8 {
// Returns 1 if bit `a2` of flag group `a1` is set in the gauge flag words, otherwise 0.
u32 dk__GAUGE__checkFlag(u32 a0, u32 a1, u32 a2, u32 a3) asm("dk__GAUGE__checkFlag");
u32 dk__GAUGE__checkFlag(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u;
    r5 = (u32)(r5 << 2);
    r15 = (u32)(r6 >> 5);
    r4 = (u32)(r4 + r5);
    r15 = (u32)(r15 << 2);
    r4 = (u32)(r4 + r15);
    r6 = (u32)(r6 & 0x001fu);
    r2 = ((GaugeSlots*)r4)->flags[0];
    r15 = (u32)((s32)0u + (1));
    r15 = (u32)(r15 << (r6 & 31));
    r2 = (u32)(r2 & r15);
    r2 = ((u32)0u < (u32)r2);
    return r2;
}
} // n0013dce8

// 0013dd18 (from src/anon/tiny_leaf.cpp)
namespace n0013dd18 {
u32 dk__GAUGE__getObjAt(u32 a0, u32 a1, u32 a2, u32 a3) asm("dk__GAUGE__getObjAt");
u32 dk__GAUGE__getObjAt(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r5 = (u32)(r5 << 2);
    r5 = (u32)(r5 + r4);
    r2 = *(u32*)r5;
    return r2;
}
} // n0013dd18

// 0013dd28 (from src/harata/libdk/gauge.cpp)
namespace n0013dd28 {
extern u32 dk_gauge_work asm("dk_gauge_work");
u32 dk__GAUGE__clearObjs(u32, u32, u32, u32) asm("_Z20dk__GAUGE__clearObjsjjjj");
u32 GAUGE_init_raw(u32 a0, u32 a1, u32 a2, u32 a3) asm("_ZN2dk5GAUGE4initEv");
u32 GAUGE_init_raw(u32 a0, u32 a1, u32 a2, u32 a3) {
    return dk__GAUGE__clearObjs((u32)&dk_gauge_work, a1, a2, a3);
}
} // n0013dd28

// 0013dd48 (from src/anon/tiny_auto80_solver.cpp)
namespace n0013dd48 {
u32 dk__GAUGE__checkFlag(u32, u32, u32, u32, u32, u32, u32, u32) asm("dk__GAUGE__checkFlag");
extern u8 dk_gauge_work asm("dk_gauge_work");
// Checks a flag in the global gauge work.
u32 gauge_global_check_flag(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("gauge_global_check_flag");
u32 gauge_global_check_flag(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = r4;
    r6 = r5;
    r4 = (u32)&dk_gauge_work;
    r5 = r15;    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__GAUGE__checkFlag)(r4, r5, r6, r7, r8, r9, r10, r11);
    if (r2 != 0) {
        return r2;
    }
    return r2;
}
} // n0013dd48

// 0013dd78 (from src/anon/tiny_wrappers_more80_reloc.cpp)
namespace n0013dd78 {
u32 dk__GAUGE__resetFlag(u32, u32, u32, u32) asm("dk__GAUGE__resetFlag");
extern u8 dk_gauge_work asm("dk_gauge_work");
u32 gauge_global_reset_flag(u32 a0, u32 a1, u32 a2, u32 a3) asm("gauge_global_reset_flag");
u32 gauge_global_reset_flag(u32 a0, u32 a1, u32 a2, u32 a3) {
    return dk__GAUGE__resetFlag((u32)&dk_gauge_work, a0, a1, a3);
}
} // n0013dd78

// 0013dda0 (from src/anon/tiny_wrappers_more80_reloc.cpp)
namespace n0013dda0 {
u32 dk__GAUGE__getObjAt(u32, u32, u32, u32) asm("dk__GAUGE__getObjAt");
extern u8 dk_gauge_work asm("dk_gauge_work");
u32 func_0013dda0(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0013dda0");
u32 func_0013dda0(u32 a0, u32 a1, u32 a2, u32 a3) {
    return dk__GAUGE__getObjAt((u32)&dk_gauge_work, a0, a2, a3);
}
} // n0013dda0

// 0013ddc0 (from src/anon/tiny_wrappers_more80_reloc.cpp)
namespace n0013ddc0 {
u32 dk__GAUGE__setObj(u32, u32, u32, u32) asm("dk__GAUGE__setObj");
extern u8 dk_gauge_work asm("dk_gauge_work");
u32 dk__GAUGE__create(u32 a0, u32 a1, u32 a2, u32 a3) asm("dk__GAUGE__create");
u32 dk__GAUGE__create(u32 a0, u32 a1, u32 a2, u32 a3) {
    return dk__GAUGE__setObj((u32)&dk_gauge_work, a0, a1, a3);
}
} // n0013ddc0

// 0013dde8 (from src/anon/tiny_wrappers_more80_reloc.cpp)
namespace n0013dde8 {
u32 dk__GAUGE__clearObj(u32, u32, u32, u32) asm("dk__GAUGE__clearObj");
extern u8 dk_gauge_work asm("dk_gauge_work");
u32 gauge_global_clear_obj(u32 a0, u32 a1, u32 a2, u32 a3) asm("gauge_global_clear_obj");
u32 gauge_global_clear_obj(u32 a0, u32 a1, u32 a2, u32 a3) {
    return dk__GAUGE__clearObj((u32)&dk_gauge_work, a0, a2, a3);
}
} // n0013dde8

// 0013de08 (from src/anon/tiny_auto80_queue.cpp)
namespace n0013de08 {
u32 dk__GAUGE__findObjIndex(...) asm("dk__GAUGE__findObjIndex");
u32 dk__GAUGE__setFlag(...) asm("dk__GAUGE__setFlag");
extern u8 dk_gauge_work asm("dk_gauge_work");
// Plays the small damage flash on a gauge object.
void dk__GAUGE__damageSmall(u32 a0) asm("dk__GAUGE__damageSmall");
void dk__GAUGE__damageSmall(u32 a0) {
    u32 s0 = (u32)&dk_gauge_work;
    s32 v0 = (s32)dk__GAUGE__findObjIndex(s0, a0);                       
    if (v0 >= 0) {
        dk__GAUGE__setFlag(s0, (u32)v0, 1u);
        return;
    }
}
} // n0013de08

// 0013de58 (from src/anon/tiny_auto80_queue.cpp)
namespace n0013de58 {
u32 dk__GAUGE__findObjIndex(...) asm("dk__GAUGE__findObjIndex");
u32 dk__GAUGE__setFlag(...) asm("dk__GAUGE__setFlag");
extern u8 dk_gauge_work asm("dk_gauge_work");
// Plays the middle damage flash on a gauge object.
void dk__GAUGE__damageMiddle(u32 a0) asm("dk__GAUGE__damageMiddle");
void dk__GAUGE__damageMiddle(u32 a0) {
    u32 s0 = (u32)&dk_gauge_work;
    s32 v0 = (s32)dk__GAUGE__findObjIndex(s0, a0);                       
    if (v0 >= 0) {
        dk__GAUGE__setFlag(s0, (u32)v0, (u32)((s32)0u + (2)));
        return;
    }
}
} // n0013de58

// 0013dea8 (from src/anon/tiny_auto80_queue.cpp)
namespace n0013dea8 {
u32 dk__GAUGE__findObjIndex(...) asm("dk__GAUGE__findObjIndex");
u32 dk__GAUGE__setFlag(...) asm("dk__GAUGE__setFlag");
extern u8 dk_gauge_work asm("dk_gauge_work");
// Plays the large damage flash on a gauge object.
void dk__GAUGE__damageLarge(u32 a0) asm("dk__GAUGE__damageLarge");
void dk__GAUGE__damageLarge(u32 a0) {
    u32 s0 = (u32)&dk_gauge_work;
    s32 v0 = (s32)dk__GAUGE__findObjIndex(s0, a0);                       
    if (v0 >= 0) {
        dk__GAUGE__setFlag(s0, (u32)v0, (u32)((s32)0u + (3)));
        return;
    }
}
} // n0013dea8

// 0013def8 (from src/anon/tiny_auto80_queue.cpp)
namespace n0013def8 {
u32 dk__GAUGE__findObjIndex(...) asm("dk__GAUGE__findObjIndex");
u32 dk__GAUGE__setFlag(...) asm("dk__GAUGE__setFlag");
extern u8 dk_gauge_work asm("dk_gauge_work");
// Plays the cure flash on a gauge object.
void dk__GAUGE__cure(u32 a0) asm("dk__GAUGE__cure");
void dk__GAUGE__cure(u32 a0) {
    u32 s0 = (u32)&dk_gauge_work;
    s32 v0 = (s32)dk__GAUGE__findObjIndex(s0, a0);                       
    if (v0 >= 0) {
        dk__GAUGE__setFlag(s0, (u32)v0, (u32)((s32)0u + (4)));
        return;
    }
}
} // n0013def8

// 0013df48 (from src/anon/batch_w1670.cpp)
namespace n0013df48 {
struct S_348638 { s32 a, b, c; s32 d[3]; };
extern S_348638 dk_gauge_work asm("dk_gauge_work");
// File static init: clears the gauge work.
void unit_0013a8b8__static_init_and_destroy(u32 a, u32 b, u32, u32) asm("_Z38unit_0013a8b8__static_init_and_destroyjjjj");
void unit_0013a8b8__static_init_and_destroy(u32 a, u32 b, u32, u32) {
    if (b == 0xffff && a == 1) {
        S_348638* s = &dk_gauge_work;
        s32* p = s->d;
        s32 i = 2;
        do { *p++ = 0; } while (--i != -1);
    }
}
} // n0013df48

// 0013df98 (from src/anon/tiny_wrappers_more.cpp)
namespace n0013df98 {
u32 unit_0013a8b8__static_init_and_destroy(u32, u32, u32, u32) asm("unit_0013a8b8__static_init_and_destroy");
u32 unit_0013a8b8__static_init(u32 a0, u32 a1, u32 a2, u32 a3) asm("unit_0013a8b8__static_init");
u32 unit_0013a8b8__static_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    return unit_0013a8b8__static_init_and_destroy(0x00000001u, 0x0000ffffu, a2, a3);
}
} // n0013df98
