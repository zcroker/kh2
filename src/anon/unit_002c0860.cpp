/*
 * System overview: the constructor of the world map total info window (dk::WM_TOTAL_INFO).
 * What it does in the game: loads the window's layout file and images and sets up the title and
 *   icon sprites (3 + 1 + 2 sprites, with parents).
 * Notes: retail has the constructor twice (0x2c0860 and 0x2c0ca0, complete and base object clones);
 *   gcc emits both from this one body. It was whole asm before being written in C++.
 * Globals: the vtables of dk::WM_TOTAL_INFO, dk::Obj2D, the layout class and dk::Sprite.
 */
// Linked unit 0x2c0860-0x2c10e0: constructor (both clones) of a menu object (layout file + 3 + 1 + 2 sprites with parents), written in C++
// from the retail asm (was whole asm, L135 2026-11-18). Needs -fno-gcse: with gcse the &mid.seq address is shared and spilled.
#include "../common/types.h"
#include "unit_002588e8_structs.hpp"
struct LayFile { u8 pad[0x1c]; };
struct Sp {
    void* vptr; u8 pad04[0x8]; s32 m0c; u8 pad10[0x8]; u8 seq[0x170];
    s32 m188; Sp* parent; s32 m190; u8 pad194[4];
};
struct Lay { void* vptr; u8 pad04[8]; u8 m0c[0xc]; u8 m18[0x18]; u8 m30[0x70]; };
struct Menu {
    void* vptr; u8 pad04[8]; s32 m0c; u8 pad10[8]; s32 m18;
    Lay lay;          /* 0x1c */
    s32 cache;        /* 0xbc */
    Sp title;         /* 0xc0 */
    Sp icons[3];      /* 0x258 */
    Sp mid;           /* 0x720 */
    Sp tail[2];       /* 0x8b8 */
    s32 image;        /* 0xbe8 */
};
extern u8 dk_wm_total_info_vtable[] asm("dk_wm_total_info_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 tz_layout_vtable[] asm("tz_layout_vtable");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern Menu* dk_wm_total_info_instance asm("dk_wm_total_info_instance");
void func_0031a838(void*) asm("func_0031a838");
void YI__IMAGE_FREEZE__IMAGE_FREEZE(void*) asm("YI__IMAGE_FREEZE__IMAGE_FREEZE");
void YI__LAYOUT__LAYOUT(void*) asm("YI__LAYOUT__LAYOUT");
void func_00239700(void*) asm("func_00239700");
s32 worldmap__Manager__get2ldFile(void) asm("worldmap__Manager__get2ldFile");
s32 func_001708f8(s32, s32) asm("func_001708f8");
void func_0023f800(LayFile*) asm("func_0023f800");
void func_0023f848(LayFile*) asm("func_0023f848");
void func_0023fa08(LayFile*, s32) asm("func_0023fa08");
s32 func_0023f948(LayFile*, s32) asm("func_0023f948");
s32 func_0023f908(LayFile*, s32) asm("func_0023f908");
s32 func_002c1460(Menu*, s32) asm("func_002c1460");
void Tz__Layout__create(Lay*, s32, s32, s32, s32, s32) asm("Tz__Layout__create");
void Tz__Layout__SetImageCache(Lay*) asm("Tz__Layout__SetImageCache");
void Tz__Layout__setNextNum(Lay*, s32) asm("Tz__Layout__setNextNum");
void func_00139570(Lay*) asm("func_00139570");
void* func_0023f1b0(Lay*) asm("func_0023f1b0");
s32 func_0023c4b8(void*, s32) asm("func_0023c4b8");
s32 func_00236ca8(s32, s32) asm("func_00236ca8");
void dk__Sprite__create(Sp*, s32, s32, s32, s32, s32) asm("dk__Sprite__create");
void dk__Obj2D__DoubleSuicideOn(Sp*) asm("dk__Obj2D__DoubleSuicideOn");
void dk_sprite_set_parent(Sp*, s32) asm("dk_sprite_set_parent");
void func_00139660(Sp*) asm("func_00139660");
void func_00139688(Sp*) asm("func_00139688");
void func_00138c68(Sp*, s32, s32) asm("func_00138c68");
s32 func_0023aa98(void*) asm("func_0023aa98");
void func_001391c8(Menu*, s32, s32) asm("func_001391c8");
static inline void InitSprite(Sp* s) { s->m0c = 0; s->vptr = dk_sprite_vtable; func_00239700(s->seq); }
#define INIT(o) ((o).m0c = 0, (o).vptr = dk_sprite_vtable, func_00239700((o).seq))
static inline void InitArray(Sp* s, s32 n) { do { InitSprite(s); n--; s++; } while (n != -1); }
static inline void SetParent(Sp* s, Sp* p) {
    s->parent = p; dk__Obj2D__DoubleSuicideOn(s);
    if (s->parent != 0) { s->m190 = 0; dk__Obj2D__DoubleSuicideOn(s); if (s->m190 != 0) dk_sprite_set_parent(s, 0); }
}
// The constructor exists twice in retail (0x2c0860 and 0x2c0ca0, byte-identical apart from relocations):
// gcc emits one copy per constructor clone (complete and base object), both from this one body.
void func_002c0860(Menu* self) asm("func_002c0860");
void func_002c0860(Menu* self) {
    LayFile lf;
    s32 gra, mes, unit, x, r;
    Sp* title;
    Sp* mid;
    self->m0c = 0;
    *(u32*)&self->lay.vptr = (u32)dk_obj2d_vtable;
    *(u32*)&self->vptr = (u32)dk_wm_total_info_vtable;
    self->m18 = 0;
    title = &self->title;
    func_0031a838(self->lay.m0c);
    self->lay.vptr = tz_layout_vtable;
    YI__IMAGE_FREEZE__IMAGE_FREEZE(self->lay.m18);
    YI__LAYOUT__LAYOUT(self->lay.m30);
    self->cache = 0;
    INIT(self->title);
    InitArray(self->icons, 2);
    INIT(self->mid);
    mid = &self->mid;
    InitArray(self->tail, 1);
    dk_wm_total_info_instance = self;
    x = 0;
    func_0023f800(&lf);
    self->cache = func_001708f8(worldmap__Manager__get2ldFile(), -1);
    func_0023fa08(&lf, self->cache);
    gra = func_0023f948(&lf, 0);
    mes = func_0023f908(&lf, 0);
    r = func_002c1460(self, 0);
    Tz__Layout__create(&self->lay, 30101, gra, mes, r, 0);
    Tz__Layout__SetImageCache(&self->lay);
    Tz__Layout__setNextNum(&self->lay, func_002c1460(self, 2));
    func_00139570(&self->lay);
    unit = func_0023c4b8(func_0023f1b0(&self->lay), 1);
    self->image = func_00236ca8(((YiLayout259*)func_0023f1b0(&self->lay))->image_freeze, 1);
    dk__Sprite__create(title, 30105, unit, self->image, 75, 201);
    title->m188 = 76;
    for (s32 j = 0; j < 3; j++) {
        dk__Sprite__create(&self->icons[j], 30105, unit, self->image, 39, 201);
        SetParent(&self->icons[j], title);
        func_00139660(&self->icons[j]);
        func_00139688(&self->icons[j]);
        func_00138c68(&self->icons[j], x, 0);
        dk__Obj2D__DoubleSuicideOn(&self->icons[j]);
        x += func_0023aa98(self->icons[j].seq);
    }
    dk__Sprite__create(mid, 30105, unit, self->image, 49, 201);
    SetParent(mid, title);
    func_00139660(mid);
    func_00139688(mid);
    func_00138c68(mid, x, 0);
    dk__Obj2D__DoubleSuicideOn(mid);
    x += func_0023aa98(self->mid.seq);
    for (s32 j = 0; j < 2; j++) {
        dk__Sprite__create(&self->tail[j], 30105, unit, self->image, 39, 201);
        SetParent(&self->tail[j], title);
        func_00139660(&self->tail[j]);
        func_00139688(&self->tail[j]);
        func_00138c68(&self->tail[j], x, 0);
        dk__Obj2D__DoubleSuicideOn(&self->tail[j]);
        x += func_0023aa98(self->tail[j].seq);
    }
    func_001391c8(self, 30102, 201);
    func_0023f848(&lf);
}
// Constructor of the world map total info window: loads its layout and images
// and sets up title and icons.
void dk__WM_TOTAL_INFO__WM_TOTAL_INFO(Menu* self) asm("dk__WM_TOTAL_INFO__WM_TOTAL_INFO");
void dk__WM_TOTAL_INFO__WM_TOTAL_INFO(Menu* self) {
    LayFile lf;
    s32 gra, mes, unit, x, r;
    Sp* title;
    Sp* mid;
    self->m0c = 0;
    *(u32*)&self->lay.vptr = (u32)dk_obj2d_vtable;
    *(u32*)&self->vptr = (u32)dk_wm_total_info_vtable;
    self->m18 = 0;
    title = &self->title;
    func_0031a838(self->lay.m0c);
    self->lay.vptr = tz_layout_vtable;
    YI__IMAGE_FREEZE__IMAGE_FREEZE(self->lay.m18);
    YI__LAYOUT__LAYOUT(self->lay.m30);
    self->cache = 0;
    INIT(self->title);
    InitArray(self->icons, 2);
    INIT(self->mid);
    mid = &self->mid;
    InitArray(self->tail, 1);
    dk_wm_total_info_instance = self;
    x = 0;
    func_0023f800(&lf);
    self->cache = func_001708f8(worldmap__Manager__get2ldFile(), -1);
    func_0023fa08(&lf, self->cache);
    gra = func_0023f948(&lf, 0);
    mes = func_0023f908(&lf, 0);
    r = func_002c1460(self, 0);
    Tz__Layout__create(&self->lay, 30101, gra, mes, r, 0);
    Tz__Layout__SetImageCache(&self->lay);
    Tz__Layout__setNextNum(&self->lay, func_002c1460(self, 2));
    func_00139570(&self->lay);
    unit = func_0023c4b8(func_0023f1b0(&self->lay), 1);
    self->image = func_00236ca8(((YiLayout259*)func_0023f1b0(&self->lay))->image_freeze, 1);
    dk__Sprite__create(title, 30105, unit, self->image, 75, 201);
    title->m188 = 76;
    for (s32 j = 0; j < 3; j++) {
        dk__Sprite__create(&self->icons[j], 30105, unit, self->image, 39, 201);
        SetParent(&self->icons[j], title);
        func_00139660(&self->icons[j]);
        func_00139688(&self->icons[j]);
        func_00138c68(&self->icons[j], x, 0);
        dk__Obj2D__DoubleSuicideOn(&self->icons[j]);
        x += func_0023aa98(self->icons[j].seq);
    }
    dk__Sprite__create(mid, 30105, unit, self->image, 49, 201);
    SetParent(mid, title);
    func_00139660(mid);
    func_00139688(mid);
    func_00138c68(mid, x, 0);
    dk__Obj2D__DoubleSuicideOn(mid);
    x += func_0023aa98(self->mid.seq);
    for (s32 j = 0; j < 2; j++) {
        dk__Sprite__create(&self->tail[j], 30105, unit, self->image, 39, 201);
        SetParent(&self->tail[j], title);
        func_00139660(&self->tail[j]);
        func_00139688(&self->tail[j]);
        func_00138c68(&self->tail[j], x, 0);
        dk__Obj2D__DoubleSuicideOn(&self->tail[j]);
        x += func_0023aa98(self->tail[j].seq);
    }
    func_001391c8(self, 30102, 201);
    func_0023f848(&lf);
}
