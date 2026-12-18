// sa::MUSICAL_TARGET: the target sprite object of the musical (Atlantica) minigame.
// Linked unit 0x22b558-0x22b7f0.
#include "musical_target.hpp"

extern "C" {
u32 func_0022b9e0(void);  // sa::MUSICAL_2D::getSqd (musical_2d.cpp)
u32 sa__MUSICAL_2D__freeze_image(void);  // sa::MUSICAL_2D::getImd (musical_2d.cpp)
}

void dk__Sprite__create(u8*, u32, u32, u32, u32, u32) asm("dk__Sprite__create");
void dk__Sprite3D__update(void) asm("dk__Sprite3D__update");
void dk__Sprite__update(u8*) asm("dk__Sprite__update");
u32 dk_obj2d_is_registered(u8*, u32) asm("dk_obj2d_is_registered");
void func_00138c10(u8*, u32) asm("func_00138c10");
void func_00239700(u8*) asm("func_00239700");
void func_002361a0(u8*) asm("func_002361a0");
u32 dk__SpriteImage__create(u8*, u32, u32, u32) asm("dk__SpriteImage__create");

typedef u8* (*AllocFn)(u8*, u32, u32);
extern u8 D_00340000[] asm("D_00340000");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_sprite_image_vtable[] asm("dk_sprite_image_vtable");
extern u8 sa_musical_target_vtable[] asm("sa_musical_target_vtable");

u8* sa_musical_target_image asm("sa_musical_target_image");

void sa__MUSICAL_TARGET__start(u8* p, u32 a, u32 b) {
    dk__Sprite__create(p, 2500, func_0022b9e0(), b, a, 11);
    ((SaMusicalTarget*)p)->s3d.sprite.scale = 1.0f;
}

// Destroys an Atlantica target through its delete method.
void sa__MUSICAL_TARGET__destroy(u8* p) {
    if (p != 0) {
        (*(void (**)(u8*))(*(u8**)p + 16))(p);
    }
}

// Atlantica rhythm target update: on the first frame runs the 3D sprite update, after that the plain sprite
// update.
void sa__MUSICAL_TARGET__update(u8* p) {
    if (((SaMusicalTarget*)p)->started == 0) {
        dk__Sprite3D__update();
        ((SaMusicalTarget*)p)->started = 1;
        return;
    }
    dk__Sprite__update(p);
}

// Plays an animation on an Atlantica target if it is shown.
void func_0022b638(u8* p, u32 a) {
    if (dk_obj2d_is_registered(p, a) != 0) {
        func_00138c10(p, a);
    }
}

// Creates the target sprite of the Atlantica musical minigame and resets its state.
u8* sa__MUSICAL_TARGET__create(u32 a) {
    u8* h = *(u8**)(*(u8**)(D_00340000 + 32640) + 20);
    u8* o = (**(AllocFn**)h)(h, 448, 0);
    ((SaMusicalTarget*)o)->s3d.sprite.flags = 0;
    *(u8**)o = dk_sprite_vtable;
    func_00239700(o + 24);
    ((SaMusicalTarget*)o)->s3d.field_1b0 = 0;
    ((SaMusicalTarget*)o)->started = 0;
    *(u8**)o = sa_musical_target_vtable;
    sa__MUSICAL_TARGET__start(o, a, (u32)(sa_musical_target_image + 32));
    return o;
}

namespace sa {

void* MUSICAL_TARGET::getImage() { return sa_musical_target_image + 32; }

// Atlantica musical: creates the target image sprite.
u32 MUSICAL_TARGET::init() {
    u8* h = *(u8**)(*(u8**)(D_00340000 + 32640) + 20);
    u8* o = (**(AllocFn**)h)(h, 448, 0);
    ((Obj2DData*)o)->flags = 0;
    *(u8**)o = dk_sprite_image_vtable;
    func_002361a0(o + 32);
    sa_musical_target_image = o;
    u32 imd = sa__MUSICAL_2D__freeze_image();
    return dk__SpriteImage__create(sa_musical_target_image, 2000, imd, 11);
}

// Frees the shared Atlantica rhythm target image.
void MUSICAL_TARGET::free() {
    u8* p = sa_musical_target_image;
    if (p != 0) {
        (*(void (**)(u8*))(*(u8**)p + 16))(p);
        sa_musical_target_image = 0;
    }
}

}  // namespace sa
