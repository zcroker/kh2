// sa::MUSICAL_2D: the 2D layout of the musical (Atlantica) minigame. Linked unit 0x22b7f0-0x22ba08.
#include "musical_2d.hpp"

struct BD_VALUE;

extern "C" {
void sprintf(char*, const char*, ...);  // sprintf
void func_002ff3fc(char*);
}

u32 func_001050d8(u32) asm("_ZN4AREA5AllocEj");
void func_0023f800(u8*) asm("_ZN2Tz7LayFileC1Ev");
u32 func_0023fa70(u8*, char*, s32) asm("_ZN2Tz7LayFile11readRequestEPKci");
void YI__LAYOUT__LAYOUT(u8*);
void YI__IMAGE_FREEZE__IMAGE_FREEZE(u8*);
void func_0023fa90(u8*, char*);
u32 func_0023f908(u8*, u32);
u32 func_0023f948(u8*, u32);
u32 func_001050c8(void);
void func_00236a58(u8*, u32, u32);
u32 func_0023c100(u8*, u32, u8*, u32) asm("func_0023c100");
void dk__Obj2D__leaveGroup(s32);
u32 layfile_free_data(u8*);
void YI__IMAGE_FREEZE__dtor(u8*);
void YI__LAYOUT__dtor(u8*);
void func_0023f848(u8*);
void func_00105110(u8*);
u32 yi_image_freeze_entry_ptr(u8*, u32);
u32 func_0023c4b8(u8*, u32);

static char sa_musical_2d_file_name[40] asm("sa_musical_2d_file_name");

extern u32 region_data_language;
u8* sa_musical_2d_work;

// Builds the path of the Atlantica song 2D file for the game's language.
char* musical_2d_file_name(void) {
    sprintf(sa_musical_2d_file_name, "file/%s/mg_lm_mu.2ld", region_data_language);
    func_002ff3fc(sa_musical_2d_file_name);
    return sa_musical_2d_file_name;
}

// Musical event 2D: allocates the layout work.
u32 sa__MUSICAL_2D__read() {
    u8* p = (u8*)func_001050d8(144);
    func_0023f800(p);
    YI__LAYOUT__LAYOUT(p + 28);
    YI__IMAGE_FREEZE__IMAGE_FREEZE(p + 120);
    sa_musical_2d_work = p;
    return func_0023fa70(sa_musical_2d_work, musical_2d_file_name(), -200);
}

// Musical event 2D: loads the layout file and links its parts.
void sa__MUSICAL_2D__init(void) {
    func_0023fa90(sa_musical_2d_work, musical_2d_file_name());
    u32 a = func_0023f908(sa_musical_2d_work, 0);
    u32 b = func_0023f948(sa_musical_2d_work, 0);
    u32 c = func_001050c8();
    func_00236a58(sa_musical_2d_work + 120, a, c);
    func_0023c100(sa_musical_2d_work + 28, b, sa_musical_2d_work + 120, c);
}

void sa__MUSICAL_2D__leave(BD_VALUE* bd) { dk__Obj2D__leaveGroup(11); }

u32 sa__MUSICAL_2D__free_layout(void) { return layfile_free_data(sa_musical_2d_work); }

// Musical (Atlantica) 2D screen: frees its frozen images, layout and work memory.
void func_0022b968(void) {
    u8* p = sa_musical_2d_work;
    if (p != 0) {
        YI__IMAGE_FREEZE__dtor(p + 120);
        YI__LAYOUT__dtor(p + 28);
        func_0023f848(p);
        void (*f)(u8*) = func_00105110;
        f(p);
    }
}

u32 sa__MUSICAL_2D__freeze_image(void) { return yi_image_freeze_entry_ptr(sa_musical_2d_work + 120, 0); }

u32 func_0022b9e0(void) { return func_0023c4b8(sa_musical_2d_work + 28, 0); }
