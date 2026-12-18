/*
 * System overview: the result display of the Atlantica musical minigame (sa::MUSICAL_CLEAR).
 * What it does in the game: creates and destroys the display object, and when a song ends shows the
 *   "clear" message sprite with its sound, or the "failed" sprite.
 * Main functions: sa::MUSICAL_CLEAR::create/destroy, startClear, startFailed.
 * Connections: the rest of the musical minigame (sa) and the 2D sprite library.
 */
// A musical (Atlantica) minigame object with vtable 0x35df98. Linked unit 0x228490-0x228618.
#include "../common/types.h"

typedef u8* (*AllocFn)(u8*, u32, u32);

extern "C" {
u32 func_0022b9e0(void);  // sa::MUSICAL_2D::getSqd
u32 func_0022b720(void);  // sa::MUSICAL_TARGET::getImage
void dk__Sprite__create(u8*, s32, u32, u32, u32, s32);
void func_00239700(u8*);
void func_0031a838(u8*);
void func_002251c8(s32);
}

extern u8 D_00340000[];
extern u8 dk_sprite_vtable[];
extern u8 dk_obj2d_vtable[];
extern u8 sa_musical_clear_vtable[];

void sa__MUSICAL_CLEAR__create(u8* p, u32 a) {
    u32 sqd = func_0022b9e0();
    dk__Sprite__create(p, 3000, sqd, func_0022b720(), a, 11);
}

// Destroys the Atlantica clear display through its delete method.
void sa__MUSICAL_CLEAR__destroy(u8* p) {
    if (p != 0) {
        (*(void (**)(u8*))(*(u8**)p + 16))(p);
    }
}

struct MusClearV { u8 p0[12]; u32 f_c; };
// Musical (Atlantica): creates and shows the clear message sprite and plays its sound.
void sa__MUSICAL_CLEAR__startClear(void) {
    u8* h = *(u8**)(*(u8**)(D_00340000 + 32640) + 20);
    u8* o = (**(AllocFn**)h)(h, 408, 0);
    ((MusClearV*)o)->f_c = 0;
    *(u8**)o = dk_sprite_vtable;
    func_00239700(o + 24);
    *(u8**)o = sa_musical_clear_vtable;
    sa__MUSICAL_CLEAR__create(o, 143);
    func_002251c8(12020);
}

// Atlantica musical: creates and shows the "failed" sprite.
void sa__MUSICAL_CLEAR__startFailed(void) {
    u8* h = *(u8**)(*(u8**)(D_00340000 + 32640) + 20);
    u8* o = (**(AllocFn**)h)(h, 408, 0);
    *(u8**)o = dk_obj2d_vtable;
    func_0031a838(o + 12);
    *(u8**)o = dk_sprite_vtable;
    func_00239700(o + 24);
    *(u8**)o = sa_musical_clear_vtable;
    sa__MUSICAL_CLEAR__create(o, 144);
    func_002251c8(12021);
}
