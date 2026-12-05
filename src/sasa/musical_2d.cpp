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

static char D_01dad938[40] asm("D_01dad938");

extern u32 D_0033caf4;
u8* D_0035e2e8;

char* musical_2d_file_name(void) {
    sprintf(D_01dad938, "file/%s/mg_lm_mu.2ld", D_0033caf4);
    func_002ff3fc(D_01dad938);
    return D_01dad938;
}

u32 sa__MUSICAL_2D__read() {
    u8* p = (u8*)func_001050d8(144);
    func_0023f800(p);
    YI__LAYOUT__LAYOUT(p + 28);
    YI__IMAGE_FREEZE__IMAGE_FREEZE(p + 120);
    D_0035e2e8 = p;
    return func_0023fa70(D_0035e2e8, musical_2d_file_name(), -200);
}

void sa__MUSICAL_2D__init(void) {
    func_0023fa90(D_0035e2e8, musical_2d_file_name());
    u32 a = func_0023f908(D_0035e2e8, 0);
    u32 b = func_0023f948(D_0035e2e8, 0);
    u32 c = func_001050c8();
    func_00236a58(D_0035e2e8 + 120, a, c);
    func_0023c100(D_0035e2e8 + 28, b, D_0035e2e8 + 120, c);
}

void sa__MUSICAL_2D__leave(BD_VALUE* bd) { dk__Obj2D__leaveGroup(11); }

u32 sa__MUSICAL_2D__free_layout(void) { return layfile_free_data(D_0035e2e8); }

void func_0022b968(void) {
    u8* p = D_0035e2e8;
    if (p != 0) {
        YI__IMAGE_FREEZE__dtor(p + 120);
        YI__LAYOUT__dtor(p + 28);
        func_0023f848(p);
        void (*f)(u8*) = func_00105110;
        f(p);
    }
}

u32 sa__MUSICAL_2D__freeze_image(void) { return yi_image_freeze_entry_ptr(D_0035e2e8 + 120, 0); }

u32 func_0022b9e0(void) { return func_0023c4b8(D_0035e2e8 + 28, 0); }
