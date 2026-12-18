/*
 * System overview: the landing info window for Gummi routes (dk::WM_GLANDING_INFO), first part.
 * What it does in the game: on the world map, when a Gummi route is selected, this window shows the
 *   route's title and details; this part holds its two constructors (which load its layout and
 *   images) and the window's constant tables.
 * Main functions: the two dk::WM_GLANDING_INFO constructors.
 * Globals: the vtables of dk::WM_GLANDING_INFO, dk::OBJ2D, Tz::Layout and the sprite classes.
 * Connections: the other world map windows in nearby units (dk::WM_LANDING_INFO).
 */
// Linked unit 0x2c87f8-0x2c9998: world map landing info window for the gummi route (dk::WM_GLANDING_INFO),
// first part: the C2/C1 ctor pair and the file's .rodata tables at 0x3757d8. The ctors need
// -fno-strict-aliasing, the dtors after them strict aliasing, so the rest is unit_002c9998.cpp.
#include "../common/types.h"
#include "unit_002588e8_structs.hpp"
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

// .rodata 0x3757d8-0x375818: icon/frame tables of this file. The functions keep the old
// extern declarations (asm-label aliases), so gcc does not fold the reads.
extern "C" const s16 D_003757d8[4] = { 0x6a, 0x6d, 0x70, 0 };
extern "C" const s16 D_003757e0[4] = { 0x6c, 0x6f, 0x72, 0 };
extern "C" const s16 D_003757e8[4] = { 0x6b, 0x6e, 0x71, 0 };
extern "C" const s16 D_003757f0[20] = {
    0x79, 0x77, 0x76, 0x75, 0x74, 0x73, 0x7a, 0x7b, 0x7d, 0x7e,
    0x7f, 0x80, 0x81, 0x82, 0x83, 0x84, 0x7c, 0, 0, 0,
};

// ---- 002c87f8: C2 copy of the ctor at 0x2c90c8 (never written before; same body)
// shared by the functions below (was copied into each namespace)
// The sprite elements below are dk::Sprite (DkSprite, harata/libdk/sprite_obj.h; was the local view DkSprite).

// shared by the functions below (was copied into each namespace)
struct WP2c90c8;
struct Rec2c90c8;
struct M2c90c8;
// 2D-object widget, 408 bytes; member at +24 is its sequence.
struct WP2c90c8 { DkSprite w; s32 f408; s32 f412; s32 f416; u8 pad[12]; s32 f432; };
struct Rec2c90c8 { u8 pad[27]; u8 icon; u8 pad1[2]; u8 flag; u8 pad2; f32 f32_; };
struct M2c90c8 {
    u32 vt; u8 pad0[8]; s32 f12; u8 pad1[8]; s32 f24;
    u8 lay[160];
    WP2c90c8 head;
    DkSprite title;
    DkSprite a[3];
    DkSprite b[3];
    DkSprite c[3];
    DkSprite d[3][3];
    DkSprite e[3];
    s32 img;
    s32 cache;
    s32 course;
    s32 mode;
};

namespace n002c87f8 {
void LayFile2c90c8_ctor(void*) asm("_ZN2Tz7LayFileC1Ev");
void LayFile2c90c8_dtor(void*) asm("_ZN2Tz7LayFileD1Ev");
struct LayFile2c90c8 {
    u8 pad[32];
    LayFile2c90c8() { LayFile2c90c8_ctor(this); }
    ~LayFile2c90c8() { LayFile2c90c8_dtor(this); }
};
extern u8 dk_wm_glanding_info_vtable[] asm("dk_wm_glanding_info_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 tz_layout_vtable[] asm("tz_layout_vtable");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_sprite_message_vtable[] asm("dk_sprite_message_vtable");
extern M2c90c8* dk_wm_glanding_info_current asm("dk_wm_glanding_info_current");
extern u8 D_0033bc10[] asm("D_0033bc10");
extern s16 D_003757d8[] asm("D_003757d8");
extern s16 D_003757e8[] asm("D_003757e8");
extern s16 D_003757f0[] asm("D_003757f0");
void func_0031a838(void*) asm("func_0031a838");
void YI__IMAGE_FREEZE__IMAGE_FREEZE(void*) asm("YI__IMAGE_FREEZE__IMAGE_FREEZE");
void YI__LAYOUT__LAYOUT(void*) asm("YI__LAYOUT__LAYOUT");
void func_00239700(void*) asm("func_00239700");
s32 worldmap__Manager__get2ldFile(void) asm("worldmap__Manager__get2ldFile");
s32 func_001708f8(s32, s32) asm("func_001708f8");
void func_0023fa08(LayFile2c90c8*, s32) asm("func_0023fa08");
s32 func_0023f948(LayFile2c90c8*, s32) asm("func_0023f948");
s32 func_0023f908(LayFile2c90c8*, s32) asm("func_0023f908");
s32 halfword_375540(M2c90c8*, s32) asm("halfword_375540");
void Tz__Layout__create(void*, s32, s32, s32, s32, s32) asm("Tz__Layout__create");
void Tz__Layout__SetImageCache(void*) asm("Tz__Layout__SetImageCache");
void Tz__Layout__setNextNum(void*, s32) asm("Tz__Layout__setNextNum");
void func_00139570(void*) asm("func_00139570");
u8* func_0023f1b0(void*) asm("func_0023f1b0");
s32 func_0023c4b8(u8*, s32) asm("func_0023c4b8");
s32 func_00236ca8(s32, s32) asm("func_00236ca8");
Rec2c90c8* ryj__SAVERAM_GUMIBATTLE__get_record(u8*, s32, s32, s32) asm("ryj__SAVERAM_GUMIBATTLE__get_record");
s32 func_002c1c88(s32) asm("func_002c1c88");
void func_00138d60(WP2c90c8*, s32, s32, s32, s32, s32, s32) asm("func_00138d60");
void func_00139620(WP2c90c8*) asm("func_00139620");
void dk__Sprite__create(DkSprite*, s32, s32, s32, s32, s32) asm("dk__Sprite__create");
void dk__Obj2D__DoubleSuicideOn(DkSprite*) asm("dk__Obj2D__DoubleSuicideOn");
void dk_sprite_set_parent(DkSprite*, s32) asm("dk_sprite_set_parent");
void func_00139660(DkSprite*) asm("func_00139660");
void func_00139688(DkSprite*) asm("func_00139688");
void func_00138c68(DkSprite*, s32, s32) asm("func_00138c68");
s32 func_0023aa18(void*) asm("func_0023aa18");
s32 func_0023aa58(void*) asm("func_0023aa58");
s32 func_0023aa78(void*) asm("func_0023aa78");
s32 func_0023aa98(void*) asm("func_0023aa98");
s32 dk__WM_LANDING__makeNumber(s32, s32, s32*) asm("dk__WM_LANDING__makeNumber");
void func_001391c8(M2c90c8*, s32, s32) asm("func_001391c8");
static inline void Attach2c90c8(DkSprite* w, DkSprite* parent)
{
    w->parent = (u32)parent;
    dk__Obj2D__DoubleSuicideOn(w);
    if (w->parent) {
        w->parent_seq = 0;
        dk__Obj2D__DoubleSuicideOn(w);
        if (w->parent_seq) dk_sprite_set_parent(w, 0);
    }
}


// Second copy of the gummi landing info window constructor (probably the other
// constructor variant).
void func_002c87f8(M2c90c8* t, s32 course) asm("func_002c87f8");
void func_002c87f8(M2c90c8* t, s32 course)
{
    t->f12 = 0;
    t->vt = (u32)dk_wm_glanding_info_vtable;
    t->f24 = 0;
    *(u32*)t->lay = (u32)dk_obj2d_vtable;
    WP2c90c8* head = &t->head;
    DkSprite* title = &t->title;
    func_0031a838(t->lay + 12);
    *(u32*)t->lay = (u32)tz_layout_vtable;
    YI__IMAGE_FREEZE__IMAGE_FREEZE(t->lay + 24);
    YI__LAYOUT__LAYOUT(t->lay + 48);
    t->head.w.vt = (u32*)dk_obj2d_vtable;
    func_0031a838((u8*)&t->head + 12);
    t->head.w.vt = (u32*)dk_sprite_vtable;
    func_00239700(&t->head.w.seq);
    head->f408 = 0;
    t->title.flags = 0;
    t->title.vt = (u32*)dk_sprite_vtable;
    t->head.w.vt = (u32*)dk_sprite_message_vtable;
    func_00239700(&title->seq);
    DkSprite* p;
    s32 i;
    { DkSprite* q; s32 n; for (q = t->a, n = 2; n != -1; n--, q++) { q->flags = 0; q->vt = (u32*)dk_sprite_vtable; func_00239700(&q->seq); } }
    { DkSprite* q; s32 n; for (q = t->b, n = 2; n != -1; n--, q++) { q->flags = 0; q->vt = (u32*)dk_sprite_vtable; func_00239700(&q->seq); } }
    { DkSprite* q; s32 n; for (q = t->c, n = 2; n != -1; n--, q++) { q->flags = 0; q->vt = (u32*)dk_sprite_vtable; func_00239700(&q->seq); } }
    DkSprite (*row)[3] = t->d;
    { for (s32 j = 2; j != -1; j--, row++) { DkSprite* q; s32 n; for (q = *row, n = 2; n != -1; n--, q++) { q->flags = 0; q->vt = (u32*)dk_sprite_vtable; func_00239700(&q->seq); } } }
    { DkSprite* q; s32 n; for (q = t->e, n = 2; n != -1; n--, q++) { q->flags = 0; q->vt = (u32*)dk_sprite_vtable; func_00239700(&q->seq); } }

    asm("" : : "r"(row));
    t->cache = func_001708f8(worldmap__Manager__get2ldFile(), -1);
    t->course = course;
    s32 cm1 = course - 1;
    dk_wm_glanding_info_current = t;
    LayFile2c90c8 lf;
    func_0023fa08(&lf, t->cache);
    s32 gra = func_0023f948(&lf, 0);
    s32 mes = func_0023f908(&lf, 0);
    Tz__Layout__create(t->lay, 0x7581, gra, mes, halfword_375540(t, 0), 0);
    Tz__Layout__SetImageCache(t->lay);
    Tz__Layout__setNextNum(t->lay, halfword_375540(t, 2));
    func_00139570(t->lay);
    course = func_0023c4b8(func_0023f1b0(t->lay), 1);

    t->img = func_00236ca8(((YiLayout259*)func_0023f1b0(t->lay))->image_freeze, 1);
    Rec2c90c8* rec[3];
    Rec2c90c8* rec2[3];
    for (s32 r = 0; r < 3; r++) rec[r] = ryj__SAVERAM_GUMIBATTLE__get_record(D_0033bc10, cm1, r + 1, 0);
    for (s32 r = 0; r < 3; r++) rec2[r] = ryj__SAVERAM_GUMIBATTLE__get_record(D_0033bc10, cm1, r + 1, 1);
    t->mode = 0;
    if (rec[0]->flag) t->mode = rec[2]->flag ? 2 : 1;
    func_00138d60(head, 0x7585, course, t->img, D_003757d8[t->mode], func_002c1c88(t->course), 201);
    head->f432 = 2;
    func_00139620(head);
    head->w.sq_num = D_003757e8[t->mode];
    dk__Sprite__create(title, 0x7586, course, t->img, t->mode ? 150 : 149, 201);
    Attach2c90c8(title, &head->w);
    // A plain copy in the block of the next use: gcse then sees two different expressions and
    // does not share title.seq with the constructor call above (cse2 removes the copy again).
    M2c90c8* tt = t;
    func_00139660(title);
    func_00139688(title);
    func_00138c68(title, func_0023aa18(&tt->title.seq), 0);
    dk__Obj2D__DoubleSuicideOn(title);
    s32 h = -func_0023aa58(&tt->title.seq);
    head->f416 = 0;
    head->f412 = h / 2;
    if (tt->mode) {
        s32 n = 2;
        if (tt->mode != 1) n = 3;
        s32 y = 0;
        for (s32 k = 0; k < n; k++) {
            dk__Sprite__create(&tt->a[k], 0x7587, course, tt->img, D_003757f0[rec[k]->icon], 201);
            Attach2c90c8(&tt->a[k], &head->w);
            func_00139660(&tt->a[k]);
            func_00139688(&tt->a[k]);
            func_00138c68(&tt->a[k], 0, y);
            dk__Obj2D__DoubleSuicideOn(&tt->a[k]);
            if (rec2[k]->flag) {
                dk__Sprite__create(&tt->b[k], 0x7587, course, tt->img, 120, 201);
                Attach2c90c8(&tt->b[k], &head->w);
                func_00139660(&tt->b[k]);
                func_00139688(&tt->b[k]);
                func_00138c68(&tt->b[k], 0, y);
                dk__Obj2D__DoubleSuicideOn(&tt->b[k]);
                dk__Sprite__create(&tt->c[k], 0x7587, course, tt->img, D_003757f0[rec2[k]->icon], 201);
                Attach2c90c8(&tt->c[k], &head->w);
                func_00138c68(&tt->c[k], 90, y);
                func_00139660(&tt->c[k]);
                func_00139688(&tt->c[k]);
                dk__Obj2D__DoubleSuicideOn(&tt->c[k]);
            }
            s32 xs[3];
            s32 cnt = dk__WM_LANDING__makeNumber((s32)rec[k]->f32_, 3, xs);
            dk__Sprite__create(&tt->e[k], 0x7588, course, tt->img, 144, 201);
            Attach2c90c8(&tt->e[k], &head->w);
            func_00139660(&tt->e[k]);
            func_00139688(&tt->e[k]);
            func_00138c68(&tt->e[k], 0, y);
            dk__Obj2D__DoubleSuicideOn(&tt->e[k]);
            s32 ex = func_0023aa98(&tt->e[k].seq);
            s32 x = -ex;
            if (cnt > 0) {
                DkSprite* d = (DkSprite*)(k * 1224 + (u32)tt + 4704);
                s32* xp = &xs[2];
                for (s32 m = cnt; m != 0; m--) {
                    dk__Sprite__create(d, 0x7588, course, tt->img, *xp-- + 134, 201);
                    Attach2c90c8(d, &head->w);
                    func_00139660(d);
                    func_00139688(d);
                    func_00138c68(d, x, y);
                    x -= ex;
                    dk__Obj2D__DoubleSuicideOn(d);
                    d++;
                }
            }
            y += func_0023aa78(&tt->a[k].seq);
        }
    }
    func_001391c8(tt, 0x7582, 201);
}
}  // namespace n002c87f8

// ---- 002c90c8 (from batch_w3822_nsa.cpp)
namespace n002c90c8 {
void LayFile2c90c8_ctor(void*) asm("_ZN2Tz7LayFileC1Ev");
void LayFile2c90c8_dtor(void*) asm("_ZN2Tz7LayFileD1Ev");
struct LayFile2c90c8 {
    u8 pad[32];
    LayFile2c90c8() { LayFile2c90c8_ctor(this); }
    ~LayFile2c90c8() { LayFile2c90c8_dtor(this); }
};
extern u8 dk_wm_glanding_info_vtable[] asm("dk_wm_glanding_info_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 tz_layout_vtable[] asm("tz_layout_vtable");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_sprite_message_vtable[] asm("dk_sprite_message_vtable");
extern M2c90c8* dk_wm_glanding_info_current asm("dk_wm_glanding_info_current");
extern u8 D_0033bc10[] asm("D_0033bc10");
extern s16 D_003757d8[] asm("D_003757d8");
extern s16 D_003757e8[] asm("D_003757e8");
extern s16 D_003757f0[] asm("D_003757f0");
void func_0031a838(void*) asm("func_0031a838");
void YI__IMAGE_FREEZE__IMAGE_FREEZE(void*) asm("YI__IMAGE_FREEZE__IMAGE_FREEZE");
void YI__LAYOUT__LAYOUT(void*) asm("YI__LAYOUT__LAYOUT");
void func_00239700(void*) asm("func_00239700");
s32 worldmap__Manager__get2ldFile(void) asm("worldmap__Manager__get2ldFile");
s32 func_001708f8(s32, s32) asm("func_001708f8");
void func_0023fa08(LayFile2c90c8*, s32) asm("func_0023fa08");
s32 func_0023f948(LayFile2c90c8*, s32) asm("func_0023f948");
s32 func_0023f908(LayFile2c90c8*, s32) asm("func_0023f908");
s32 halfword_375540(M2c90c8*, s32) asm("halfword_375540");
void Tz__Layout__create(void*, s32, s32, s32, s32, s32) asm("Tz__Layout__create");
void Tz__Layout__SetImageCache(void*) asm("Tz__Layout__SetImageCache");
void Tz__Layout__setNextNum(void*, s32) asm("Tz__Layout__setNextNum");
void func_00139570(void*) asm("func_00139570");
u8* func_0023f1b0(void*) asm("func_0023f1b0");
s32 func_0023c4b8(u8*, s32) asm("func_0023c4b8");
s32 func_00236ca8(s32, s32) asm("func_00236ca8");
Rec2c90c8* ryj__SAVERAM_GUMIBATTLE__get_record(u8*, s32, s32, s32) asm("ryj__SAVERAM_GUMIBATTLE__get_record");
s32 func_002c1c88(s32) asm("func_002c1c88");
void func_00138d60(WP2c90c8*, s32, s32, s32, s32, s32, s32) asm("func_00138d60");
void func_00139620(WP2c90c8*) asm("func_00139620");
void dk__Sprite__create(DkSprite*, s32, s32, s32, s32, s32) asm("dk__Sprite__create");
void dk__Obj2D__DoubleSuicideOn(DkSprite*) asm("dk__Obj2D__DoubleSuicideOn");
void dk_sprite_set_parent(DkSprite*, s32) asm("dk_sprite_set_parent");
void func_00139660(DkSprite*) asm("func_00139660");
void func_00139688(DkSprite*) asm("func_00139688");
void func_00138c68(DkSprite*, s32, s32) asm("func_00138c68");
s32 func_0023aa18(void*) asm("func_0023aa18");
s32 func_0023aa58(void*) asm("func_0023aa58");
s32 func_0023aa78(void*) asm("func_0023aa78");
s32 func_0023aa98(void*) asm("func_0023aa98");
s32 dk__WM_LANDING__makeNumber(s32, s32, s32*) asm("dk__WM_LANDING__makeNumber");
void func_001391c8(M2c90c8*, s32, s32) asm("func_001391c8");
static inline void Attach2c90c8(DkSprite* w, DkSprite* parent)
{
    w->parent = (u32)parent;
    dk__Obj2D__DoubleSuicideOn(w);
    if (w->parent) {
        w->parent_seq = 0;
        dk__Obj2D__DoubleSuicideOn(w);
        if (w->parent_seq) dk_sprite_set_parent(w, 0);
    }
}


// Constructor of the gummi route landing info window for `course`: loads its
// layout and images and sets up title, icons and text.
void dk__WM_GLANDING_INFO__WM_GLANDING_INFO(M2c90c8* t, s32 course) asm("dk__WM_GLANDING_INFO__WM_GLANDING_INFO");
void dk__WM_GLANDING_INFO__WM_GLANDING_INFO(M2c90c8* t, s32 course)
{
    t->f12 = 0;
    t->vt = (u32)dk_wm_glanding_info_vtable;
    t->f24 = 0;
    *(u32*)t->lay = (u32)dk_obj2d_vtable;
    WP2c90c8* head = &t->head;
    DkSprite* title = &t->title;
    func_0031a838(t->lay + 12);
    *(u32*)t->lay = (u32)tz_layout_vtable;
    YI__IMAGE_FREEZE__IMAGE_FREEZE(t->lay + 24);
    YI__LAYOUT__LAYOUT(t->lay + 48);
    t->head.w.vt = (u32*)dk_obj2d_vtable;
    func_0031a838((u8*)&t->head + 12);
    t->head.w.vt = (u32*)dk_sprite_vtable;
    func_00239700(&t->head.w.seq);
    head->f408 = 0;
    t->title.flags = 0;
    t->title.vt = (u32*)dk_sprite_vtable;
    t->head.w.vt = (u32*)dk_sprite_message_vtable;
    func_00239700(&title->seq);
    DkSprite* p;
    s32 i;
    { DkSprite* q; s32 n; for (q = t->a, n = 2; n != -1; n--, q++) { q->flags = 0; q->vt = (u32*)dk_sprite_vtable; func_00239700(&q->seq); } }
    { DkSprite* q; s32 n; for (q = t->b, n = 2; n != -1; n--, q++) { q->flags = 0; q->vt = (u32*)dk_sprite_vtable; func_00239700(&q->seq); } }
    { DkSprite* q; s32 n; for (q = t->c, n = 2; n != -1; n--, q++) { q->flags = 0; q->vt = (u32*)dk_sprite_vtable; func_00239700(&q->seq); } }
    DkSprite (*row)[3] = t->d;
    { for (s32 j = 2; j != -1; j--, row++) { DkSprite* q; s32 n; for (q = *row, n = 2; n != -1; n--, q++) { q->flags = 0; q->vt = (u32*)dk_sprite_vtable; func_00239700(&q->seq); } } }
    { DkSprite* q; s32 n; for (q = t->e, n = 2; n != -1; n--, q++) { q->flags = 0; q->vt = (u32*)dk_sprite_vtable; func_00239700(&q->seq); } }

    asm("" : : "r"(row));
    t->cache = func_001708f8(worldmap__Manager__get2ldFile(), -1);
    t->course = course;
    s32 cm1 = course - 1;
    dk_wm_glanding_info_current = t;
    LayFile2c90c8 lf;
    func_0023fa08(&lf, t->cache);
    s32 gra = func_0023f948(&lf, 0);
    s32 mes = func_0023f908(&lf, 0);
    Tz__Layout__create(t->lay, 0x7581, gra, mes, halfword_375540(t, 0), 0);
    Tz__Layout__SetImageCache(t->lay);
    Tz__Layout__setNextNum(t->lay, halfword_375540(t, 2));
    func_00139570(t->lay);
    course = func_0023c4b8(func_0023f1b0(t->lay), 1);

    t->img = func_00236ca8(((YiLayout259*)func_0023f1b0(t->lay))->image_freeze, 1);
    Rec2c90c8* rec[3];
    Rec2c90c8* rec2[3];
    for (s32 r = 0; r < 3; r++) rec[r] = ryj__SAVERAM_GUMIBATTLE__get_record(D_0033bc10, cm1, r + 1, 0);
    for (s32 r = 0; r < 3; r++) rec2[r] = ryj__SAVERAM_GUMIBATTLE__get_record(D_0033bc10, cm1, r + 1, 1);
    t->mode = 0;
    if (rec[0]->flag) t->mode = rec[2]->flag ? 2 : 1;
    func_00138d60(head, 0x7585, course, t->img, D_003757d8[t->mode], func_002c1c88(t->course), 201);
    head->f432 = 2;
    func_00139620(head);
    head->w.sq_num = D_003757e8[t->mode];
    dk__Sprite__create(title, 0x7586, course, t->img, t->mode ? 150 : 149, 201);
    Attach2c90c8(title, &head->w);
    // A plain copy in the block of the next use: gcse then sees two different expressions and
    // does not share title.seq with the constructor call above (cse2 removes the copy again).
    M2c90c8* tt = t;
    func_00139660(title);
    func_00139688(title);
    func_00138c68(title, func_0023aa18(&tt->title.seq), 0);
    dk__Obj2D__DoubleSuicideOn(title);
    s32 h = -func_0023aa58(&tt->title.seq);
    head->f416 = 0;
    head->f412 = h / 2;
    if (tt->mode) {
        s32 n = 2;
        if (tt->mode != 1) n = 3;
        s32 y = 0;
        for (s32 k = 0; k < n; k++) {
            dk__Sprite__create(&tt->a[k], 0x7587, course, tt->img, D_003757f0[rec[k]->icon], 201);
            Attach2c90c8(&tt->a[k], &head->w);
            func_00139660(&tt->a[k]);
            func_00139688(&tt->a[k]);
            func_00138c68(&tt->a[k], 0, y);
            dk__Obj2D__DoubleSuicideOn(&tt->a[k]);
            if (rec2[k]->flag) {
                dk__Sprite__create(&tt->b[k], 0x7587, course, tt->img, 120, 201);
                Attach2c90c8(&tt->b[k], &head->w);
                func_00139660(&tt->b[k]);
                func_00139688(&tt->b[k]);
                func_00138c68(&tt->b[k], 0, y);
                dk__Obj2D__DoubleSuicideOn(&tt->b[k]);
                dk__Sprite__create(&tt->c[k], 0x7587, course, tt->img, D_003757f0[rec2[k]->icon], 201);
                Attach2c90c8(&tt->c[k], &head->w);
                func_00138c68(&tt->c[k], 90, y);
                func_00139660(&tt->c[k]);
                func_00139688(&tt->c[k]);
                dk__Obj2D__DoubleSuicideOn(&tt->c[k]);
            }
            s32 xs[3];
            s32 cnt = dk__WM_LANDING__makeNumber((s32)rec[k]->f32_, 3, xs);
            dk__Sprite__create(&tt->e[k], 0x7588, course, tt->img, 144, 201);
            Attach2c90c8(&tt->e[k], &head->w);
            func_00139660(&tt->e[k]);
            func_00139688(&tt->e[k]);
            func_00138c68(&tt->e[k], 0, y);
            dk__Obj2D__DoubleSuicideOn(&tt->e[k]);
            s32 ex = func_0023aa98(&tt->e[k].seq);
            s32 x = -ex;
            if (cnt > 0) {
                DkSprite* d = (DkSprite*)(k * 1224 + (u32)tt + 4704);
                s32* xp = &xs[2];
                for (s32 m = cnt; m != 0; m--) {
                    dk__Sprite__create(d, 0x7588, course, tt->img, *xp-- + 134, 201);
                    Attach2c90c8(d, &head->w);
                    func_00139660(d);
                    func_00139688(d);
                    func_00138c68(d, x, y);
                    x -= ex;
                    dk__Obj2D__DoubleSuicideOn(d);
                    d++;
                }
            }
            y += func_0023aa78(&tt->a[k].seq);
        }
    }
    func_001391c8(tt, 0x7582, 201);
}
}  // namespace n002c90c8

