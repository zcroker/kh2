// Menu mode set-up hook 0x103100 (first function of the menu-mode file; the rest is unit_001031b0.cpp).
// Linked as its own unit: it matches only without interblock scheduling (-fno-sched-interblock), which
// the rest of the file does not take.
#include "types.h"

namespace g00103100 {
extern "C" {
extern s32 menu_current_id asm("menu_current_id");
extern u8 D_0032ba30 asm("D_0032ba30");
extern void* menu_allocator asm("menu_allocator");
struct MODE { u32 f0; u32 task; };
extern MODE D_0032b9e8 asm("D_0032b9e8");
void pad_unlock_all(void) asm("pad_unlock_all");
void func_00103748(void) asm("func_00103748");
void MENU__CreateAllocator(s32, void*) asm("MENU__CreateAllocator");
u32 func_001031b0(void) asm("_ZN4MENU17CreateTaskManagerEv");
s32 menu_lookup_table_id(s32) asm("menu_lookup_table_id");
void Tz__CampMenu__Init(s32) asm("Tz__CampMenu__Init");
void Tz__SubMenu__Init(s32) asm("Tz__SubMenu__Init");
void ryj__EFFECT__set_all_flag_4000000(void) asm("ryj__EFFECT__set_all_flag_4000000");
void global_object_push(s32) asm("global_object_push");
}
// Initialises the field game mode: unlocks pads, creates the menu allocator,
// initialises the camp and sub menus and pushes the global objects.
void func_00103100(void) asm("func_00103100");
void func_00103100(void)
{
    s32 cur;

    pad_unlock_all();
    if (D_0032ba30 == 0) {
        func_00103748();
    }
    if (menu_allocator == 0) {
        MENU__CreateAllocator(0, 0);
    }
    D_0032b9e8.task = func_001031b0();
    cur = menu_current_id;
    if ((u32)(cur - 100) >= 800) {
        Tz__CampMenu__Init(menu_lookup_table_id(cur));
    } else {
        Tz__SubMenu__Init(menu_lookup_table_id(cur));
    }
    ryj__EFFECT__set_all_flag_4000000();
    global_object_push(3);
}
}  // namespace g00103100

