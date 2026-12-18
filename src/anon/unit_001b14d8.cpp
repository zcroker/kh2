/*
 * System overview: temporary light and fog effects (YS::LIGHT).
 * What it does in the game: scripts and effects can tint the map lighting and fog for a while;
 *   effects come from a pool of 16, are faded each frame and folded into the map's light colour and
 *   fog, and go back to the pool when faded out.
 * Main functions: YS::LIGHT::Init, Exec, Create, destroy, set_color, ys_light_create,
 *   fade_exec_is_active, the static init.
 * Globals: ys_light_list, ys_light_pool, ys_light_pool_free_count, ys_light_lights_off.
 * Connections: dk::MapColor (unit_0015bab8.cpp).
 */
#include "../common/types.h"
#include "unit_001b14d8_obj.h"  // YsLight

// Light/fog effects (0x1b14d8-0x1b1c38): a pool of 16 effects (40 bytes each) with a free-index
// stack and an active list. Each frame the active effects are faded and folded into the map's
// light colour and fog. The static initialiser (0x1b1c38) and its _GLOBAL__I_ stub stay separate
// functions; the pool and list (0x1d44100, 0x1d44108) and the "lights off" flag (0x350e8c) are
// reached as data.

extern "C" {
// 0x1b14d8: resets the pool and list and starts the per-frame task (exit hook 0x1b18e8).
struct T2_001b14d8 { u32 a, b; };
extern T2_001b14d8 ys_light_list;
struct Sub_001b14d8 { u8 pad[640]; s32 arr[16]; };
extern Sub_001b14d8 ys_light_pool;
extern s32 ys_light_pool_free_count;
extern u8 ys_light_lights_off;
void YS__LIGHT__Exec();
void func_001b18e8();
u8* func_00102c18_14d8(u32, u32, void (*)()) asm("func_00102c18");
// Sets up the light system: empty list, 16 free light slots.
void YS__LIGHT__Init() {
    ys_light_list.a = 0;
    ys_light_list.b = 0;
    for (s32 i = 0; i < 16; i++) ys_light_pool.arr[i] = i;
    ys_light_pool_free_count = 16;
    ys_light_lights_off = 0;
    *(void (**)())(func_00102c18_14d8(1, 42000, YS__LIGHT__Exec) + 48) = func_001b18e8;
}
}

// 0x1b1560: the per-frame task: folds every live effect into the light colour and the fog.
namespace u1b14d8_frame {
struct Col1b1560 {
    u8 r, g, b, a;
    void Set(s32 v) { r = v; g = v; b = v; a = v; }
    void Set(s32 ar, s32 ag, s32 ab, s32 aa) { r = ar; g = ag; b = ab; a = aa; }
};
struct Fog1b1560 { Col1b1560 c; f32 near, far, min, max; };
struct Eff1b1560 {
    s32 type;
    Eff1b1560* next;
    f32 t;
    u8 pad[4];
    u32 flags;
    Col1b1560 c;
    f32 near, far, min, max;
};
static inline void Mod1b1560(Col1b1560* d, const Col1b1560* s, f32 t)
{
    Col1b1560 k;
    k.Set((s32)((s->r - 128) * t) + 128, (s32)((s->g - 128) * t) + 128, (s32)((s->b - 128) * t) + 128, (s32)((s->a - 128) * t) + 128);
    d->r = d->r * k.r >> 7;
    d->g = d->g * k.g >> 7;
    d->b = d->b * k.b >> 7;
    d->a = d->a * k.a >> 7;
}
}  // namespace u1b14d8_frame

extern "C" {
extern u1b14d8_frame::Eff1b1560* D_01d44100_e asm("ys_light_list");
u1b14d8_frame::Fog1b1560* f1b1560_getFogDefault(void) asm("_ZN2dk8MapColor13getFogDefaultEv");
s32 func_001b1b58_e(u1b14d8_frame::Eff1b1560*) asm("fade_exec_is_active");
void func_001b1ab8_e(u1b14d8_frame::Eff1b1560*) asm("YS__LIGHT__destroy");
void dk__Map__setColor(u8, u8, u8);
void dk__MapColor__setDefaultFog(u8, u8, u8, f32, f32, f32, f32);
void dk__Map__noDrawAll(void);
void dk__Map__drawAll(void);
// Per-frame update of light and fog effects: steps each active effect and sets the map
// colours and fog, or the default fog when none is active.
void YS__LIGHT__Exec(void)
{
    using namespace u1b14d8_frame;
    Col1b1560 col;
    col.Set(128);
    Fog1b1560 fog;
    Eff1b1560* e;
    fog = *f1b1560_getFogDefault();
    e = D_01d44100_e;
    while (e) {
        Eff1b1560* next = e->next;
        if (func_001b1b58_e(e)) {
            switch (e->type) {
            case 0:
                if (e->flags & 2) Mod1b1560(&col, &e->c, e->t);
                break;
            case 1:
                Mod1b1560(&fog.c, &e->c, e->t);
                fog.near += (e->near - fog.near) * e->t;
                fog.far += (e->far - fog.far) * e->t;
                fog.min += (e->min - fog.min) * e->t;
                fog.max += (e->max - fog.max) * e->t;
                break;
            }
        } else {
            func_001b1ab8_e(e);
        }
        e = next;
    }
    dk__Map__setColor(col.r, col.g, col.b);
    dk__MapColor__setDefaultFog(fog.c.r, fog.c.g, fog.c.b, fog.near, fog.far, fog.min, fog.max);
    if (!(col.r | col.g | col.b)) {
        if (!ys_light_lights_off) {
            dk__Map__noDrawAll();
            ys_light_lights_off = 1;
        }
    } else if (ys_light_lights_off) {
        dk__Map__drawAll();
        ys_light_lights_off = 0;
    }
}
}

// 0x1b18e8 (not in the layout): the task's exit hook: releases every live effect.
namespace u1b14d8_list {
struct N1b { u32 f0; N1b* next; u8 pad[32]; };
struct Pool1b { N1b items[16]; s32 freeIdx[16]; s32 nfree; };
struct List1b { N1b* head; N1b* tail; };
}  // namespace u1b14d8_list

extern "C" {
extern u1b14d8_list::List1b D_01d44100_l asm("ys_light_list");
extern u1b14d8_list::Pool1b D_01d44108_l asm("ys_light_pool");
void YS__LIGHT__destroy(u1b14d8_list::N1b* n);
// Destroys every light effect in the list.
void func_001b18e8() {
    using namespace u1b14d8_list;
    N1b* n = D_01d44100_l.head;
    while (n) {
        N1b* nx = n->next;
        YS__LIGHT__destroy(n);
        n = nx;
    }
}

// 0x1b1928: YS::LIGHT::Create(int): takes an effect from the pool, initialises it and appends it.
struct LightPool { u8 ent[16][40]; s32 idx[16]; s32 count; };
extern LightPool D_01d44108_c asm("ys_light_pool");
struct LightList { u8* head; u8* tail; };
extern LightList D_01d44100_c asm("ys_light_list");
void YS__LIGHT__Create(u8*, s32);
// Takes a light/fog effect from the free pool, creates it with type `t` and adds it to
// the active list.
u8* ys_light_create(s32 t) asm("_ZN2YS5LIGHT6CreateEi");
u8* ys_light_create(s32 t) {
    s32 n = --D_01d44108_c.count;
    u8* l = D_01d44108_c.ent[D_01d44108_c.idx[n]];
    YS__LIGHT__Create(l, t);
    if (!D_01d44100_c.tail) {
        D_01d44100_c.tail = l;
        D_01d44100_c.head = l;
    } else {
        ((YsLight*)D_01d44100_c.tail)->next = (YsLight*)l;
        D_01d44100_c.tail = l;
    }
    ((YsLight*)l)->next = 0;
    return l;
}

// 0x1b19a8 (not in the layout) and 0x1b1a30: the effect's constructor, C2 and C1 copies.
struct C4_001b1a30 { u8 r, g, b, a; };
f32* func_0015cc70();
// Resets a light/fog effect of type `a1`: clears flags, full fade, grey colour (128);
// for type 1 copies the current fog near/far/min/max values.
void func_001b19a8(u8* p, s32 a1) {
    *(s32*)p = a1;
    ((YsLight*)p)->fade_step_u = 0;
    s32 m = 128;
    ((YsLight*)p)->flags = 0;
    ((YsLight*)p)->fade = 1.0f;
    C4_001b1a30* c = (C4_001b1a30*)(p + 20);
    c->r = m;
    c->g = m;
    c->b = m;
    c->a = m;
    if (*(s32*)p == 1) {
        f32* v = func_0015cc70();
        ((YsLight*)p)->near = v[1];
        ((YsLight*)p)->far = v[2];
        ((YsLight*)p)->min = v[3];
        ((YsLight*)p)->max = v[4];
    }
}

// Creates a light/fog effect of type `a1`: clears flags, full fade, grey colour (128);
// for type 1 copies the current fog near/far/min/max values.
void YS__LIGHT__Create(u8* p, s32 a1) {
    *(s32*)p = a1;
    ((YsLight*)p)->fade_step_u = 0;
    s32 m = 128;
    ((YsLight*)p)->flags = 0;
    ((YsLight*)p)->fade = 1.0f;
    C4_001b1a30* c = (C4_001b1a30*)(p + 20);
    c->r = m;
    c->g = m;
    c->b = m;
    c->a = m;
    if (*(s32*)p == 1) {
        f32* v = func_0015cc70();
        ((YsLight*)p)->near = v[1];
        ((YsLight*)p)->far = v[2];
        ((YsLight*)p)->min = v[3];
        ((YsLight*)p)->max = v[4];
    }
}

// 0x1b1ab8: releases an effect: back to the free stack, out of the active list.
void YS__LIGHT__destroy(u1b14d8_list::N1b* n) {
    using namespace u1b14d8_list;
    D_01d44108_l.freeIdx[D_01d44108_l.nfree++] = n - D_01d44108_l.items;
    N1b* prev;
    if (n == D_01d44100_l.head) {
        D_01d44100_l.head = n->next;
        prev = 0;
    } else {
        prev = D_01d44100_l.head;
        while (prev->next != n) prev = prev->next;
        prev->next = n->next;
    }
    if (n == D_01d44100_l.tail) D_01d44100_l.tail = prev;
    n->next = 0;
}

// 0x1b1b58: steps the effect's fade; 0 once it has faded out.
void YS__FADE__exec(...);  // float_accumulate_clamped
// Runs a light's fade; returns 0 once it has faded out.
u32 fade_exec_is_active(u8* lightArg) {
    u8* light = lightArg;
    YS__FADE__exec(light + 8);
    if (((YsLight*)light)->fade == 0.0f) {
        return 0;
    }
    return 1;
}

// 0x1b1b98 (not in the layout): is the fade still moving?
u8 func_001b1b98(u8* p) {
    s32 r = ((YsLight*)p)->fade_step != 0.0f;
    return r;
}

// 0x1b1bb8: sets the effect's colour and fades it in.
void YS__LIGHT__fadein(u8*);
// Sets a light's colour and fades it in.
void YS__LIGHT__set_color(u8* p, u32 r, u32 g, u32 b, u32 a) {
    u8* c = p + 20;
    p[20] = r;
    c[1] = g;
    c[2] = b;
    c[3] = a;
    YS__LIGHT__fadein(p);
}

// 0x1b1be0: fades the effect in over x.
void YS__FADE__start(u8*, f32, f32, f32);
void func_001b1be0_f(u8* p, f32 x) asm("YS__LIGHT__fadein");
void func_001b1be0_f(u8* p, f32 x) {
    YS__FADE__start(p + 8, 0.0f, 1.0f, x);
}

// 0x1b1c10: fades the effect out over a1.
void func_001ad990_u(u32, f32, f32, f32) asm("YS__FADE__start");
void fade_to_zero(u8* light, f32 a1) {
    func_001ad990_u((u32)&((YsLight*)light)->fade, ((YsLight*)light)->fade, 0.0f, a1);
}
}

// ---- 0x1b1c38: static initialiser (kept as a plain function) and its _GLOBAL__I_ stub (0x1b1d00).
namespace n001b1c38 {
extern struct { u32 a, b; } ys_light_list asm("ys_light_list");
extern u8 ys_light_pool[] asm("ys_light_pool");
void zero_one_word(void*) asm("_Z13zero_one_wordPv");
void index_pool_init16(void*) asm("index_pool_init16");
// Static init for the light effects: clears the light list and the 16 light slots and
// resets the free slot pool.
void YS__LIGHT__static_init_destruct(u32 a, u32 b) asm("_Z31YS__LIGHT__static_init_destructjjjj");
void YS__LIGHT__static_init_destruct(u32 a, u32 b)
{
    if (b == 0xffff && a == 1) {
        ys_light_list.a = 0;
        ys_light_list.b = 0;
    }
    if (b == 0xffff && a == 1) {
        u8* p = ys_light_pool;
        for (s32 i = 15; i != -1; i--) {
            ((YsLight*)p)->fade_step = ((YsLight*)p)->fade = 0.0f;
            zero_one_word(p + 16);
            p += 40;
        }
        index_pool_init16(ys_light_pool);
    }
}
void YS__LIGHT__static_init(void) asm("YS__LIGHT__static_init");
void YS__LIGHT__static_init(void) { YS__LIGHT__static_init_destruct(1, 0xffff); }
}  // namespace n001b1c38
