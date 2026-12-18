/*
 * System overview: the CANA and ALCA world-specific pause screens (old source smenu_cana.cpp).
 * What it does in the game: two small full-screen menus that run in their own pause thread. The
 * names start with KH2 world codes (probably "ca" = Port Royal, "al" = Agrabah). CANA shows a
 * selectable item list with messages, a "new" mark and a map/"Black Pearl" picture
 * (CreateMapBlackPerl); ALCA steps through a list of layouts with messages.
 * Main classes: Tz::CANA (PauseThread, Setup, SetupSel, Control/ControlMenu/ControlSel, Draw,
 * UpdateGra, SetNewFlag, CreateNewMark, isExistAll) and Tz::ALCA (Init, PauseThread, Control,
 * ChgMode, SetLayList, SetNextLay, SetMess, Exit).
 * Globals: the screen work at 0x35ee9c-0x35eea8.
 * Connections: TASK_MANAGER::create_thread, MENU::pauseExit, Tz::Layout/Select/MenuCursor;
 * screens of the same kind: unit_0024e7e8.cpp (TTMY, LMMU), unit_00247ff0.cpp (MUMI, TRTE).
 */
// Linked unit 0x00250fb8-0x00252fe8 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include <stdarg.h>
#include "../tozawa/smenu_cana.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../tozawa/campmenu.hpp"
#include "../tozawa/cmenu_data.hpp"
#include "../tozawa/menu_sound.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "unit_00250fb8_structs.hpp"

// 00250fb8 (was src/anon/batch_w256.cpp)
extern u32 D_0035ee80_g asm("cana_main_parts");
extern u32 D_0035ee68_g asm("cana_msg_cursor");
namespace n00250fb8 {
struct NoTail_w256 { ~NoTail_w256() {} };
/*AMBIG-MULTI*/ // 0017f268: moved to src/yasui/libys/motion.cpp


extern "C" u32 cana_layout;
extern "C" u32 cana_msg_cursor;
extern "C" u32 D_0035ee6c;
extern "C" u32 D_0035ee7c;
extern "C" u32 D_0035ee78;
extern "C" u32 cana_main_parts;
extern "C" u32 cana_new_marks;
extern "C" u32 D_0035ee74;
extern "C" u32 cana_top_sel;
extern "C" u32 cana_sel;
s32 call4_w256(u32) asm("_Z22dk_obj2d_is_registeredjjjj");
s32 iscreated_w256(u32) asm("_ZN2Tz6Select9isCreatedEz");
// Returns early as soon as any part of the CANA menu (layout, cursor, windows, new
// marks, select lists) still exists. Probably used as an "is anything left" check.
/*TARGET 00250fb8*/
void Tz__CANA__isExistAll(void) asm("Tz__CANA__isExistAll");
void Tz__CANA__isExistAll(void) {
  NoTail_w256 nt;
  if (call4_w256(cana_layout)) return;
  if (call4_w256(cana_msg_cursor)) return;
  if (call4_w256(D_0035ee6c)) return;
  if (call4_w256(D_0035ee7c)) return;
  if (call4_w256(D_0035ee78)) return;
  if (call4_w256(cana_main_parts)) return;
  for (s32 i = 0; i < 4; i++) {
    if (call4_w256(cana_new_marks + i * 432)) return;
    if (call4_w256(D_0035ee74 + i * 432)) return;
  }
  if (iscreated_w256(cana_top_sel)) return;
  iscreated_w256(cana_sel);
}
}  // namespace n00250fb8

// 002510d0 (was src/tozawa/smenu_cana.cpp)
namespace Tz { // method 002510d0
extern u32 cana_lead_data_id asm("cana_lead_data_id");
void func_002430d8(u32) asm("func_002430d8");
void func_00102448(u32, u32) asm("func_00102448");
void Tz__CANA__Setup() asm("Tz__CANA__Setup");
void func_00242678(u32) asm("func_00242678");
void YI__IMAGE_CACHE__Clear() asm("YI__IMAGE_CACHE__Clear");
extern "C" u32 Tz__CANA__Control() asm("Tz__CANA__Control");
void Tz__CANA__Draw() asm("Tz__CANA__Draw");
// CANA menu pause thread: loads its data, sets it up, then runs control and draw every
// frame until the menu exits.
/*TARGET 002510d0*/
void CANA::PauseThread(TASK* a0) {
    u32 s0 = (u32)a0;
    func_002430d8(cana_lead_data_id);
    func_00102448(s0, 1);
    Tz__CANA__Setup();
    func_00242678(17014);
    while (1) {
        YI__IMAGE_CACHE__Clear();  // clear_64_entries_24
        if (Tz__CANA__Control() != 0) {
            return;
        }
        Tz__CANA__Draw();
        func_00102448(s0, 0);
    }
}
}  // Tz

// 00251148 (was src/anon/batch_w108.cpp)
namespace n00251148 {
struct Heap251;
s32 func_002891e8(void*) asm("func_002891e8");
struct Heap251Vt {
    u8* (*alloc)(Heap251*, s32, s32);
};
struct Heap251 {
    Heap251Vt* vt;
};
struct Sys251 {
    u8 pad[20];
    Heap251* heap;
};
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 tz_layout_vtable[] asm("tz_layout_vtable");
extern u8 D_0035ebb8[] asm("D_0035ebb8");
extern u8* cana_layout asm("cana_layout");
extern u8* cana_lay_msg asm("cana_lay_msg");
extern u32 cana_top_sel asm("cana_top_sel");
extern Sys251* dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 D_00372608 asm("D_00372608");
extern u8 D_00372630 asm("D_00372630");
u8* menu_alloc_caller(s32) asm("menu_alloc_caller");
void func_0031a838(u8*) asm("func_0031a838");
void YI__IMAGE_FREEZE__IMAGE_FREEZE(u8*) asm("YI__IMAGE_FREEZE__IMAGE_FREEZE");
// obj_ctor_36eac8
void YI__LAYOUT__LAYOUT(u8*) asm("YI__LAYOUT__LAYOUT");
// obj_ctor_36eae8
void Tz__MenuUtil__CreateLay(u8*, s32, s32, s32, s32, s32, s32, s32, s32) asm("Tz__MenuUtil__CreateLay");
void Tz__Layout__SetImageCache(u8*) asm("Tz__Layout__SetImageCache");
s32 cana_entry_is_open(s32) asm("cana_entry_is_open");
void Tz__Select__Set(u32, s32, s32, s32, s32) asm("Tz__Select__Set");
void Tz__LayMsg__create(u8*, s32, u8*, void*, void*, s32, s32, s32) asm("Tz__LayMsg__create");
void laybase_set_field48(u8*, s32) asm("laybase_set_field48");
void cana_create_seq_30003(void) asm("cana_create_seq_30003");
s32 cana_create_seq_30004(void) asm("cana_create_seq_30004");
void Tz__CANA__CreateMapBlackPerl(void) asm("Tz__CANA__CreateMapBlackPerl");
void Tz__CANA__CreateNewMark(void) asm("Tz__CANA__CreateNewMark");
s32 cana_item_to_sel_index(s32) asm("cana_item_to_sel_index");
void Tz__Select__SetCurrent(u32, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
s32 cana_sel_to_item_index(s32) asm("cana_sel_to_item_index");
void Tz__CANA__SetNewFlag(s32) asm("Tz__CANA__SetNewFlag");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_00287cc0(s32) asm("func_00287cc0");
// Builds the CANA/ALCA world pause screen: allocates its heap, the frozen background
// image, the layout and the selector, and sets the first menu state.
/*TARGET 00251148*/
void Tz__CANA__Setup(void) asm("Tz__CANA__Setup");
void Tz__CANA__Setup(void)
{
    u8* o;
    u8* p;
    s32 i;
    s32 n;
    s32 sel;

    o = menu_alloc_caller(160);
    *(u8**)o = dk_obj2d_vtable;
    func_0031a838(o + 12);
    *(u8**)o = tz_layout_vtable;
    YI__IMAGE_FREEZE__IMAGE_FREEZE(o + 24);  // obj_ctor_36eac8
    YI__LAYOUT__LAYOUT(o + 48);  // obj_ctor_36eae8
    cana_layout = o;
    Tz__MenuUtil__CreateLay(o, 30002, 0, 0, 0, 1, 0, 0, 0);
    Tz__Layout__SetImageCache(cana_layout);
    n = 0;
    for (i = 0; i < 4; i++) {
        if (cana_entry_is_open(i)) {
            Tz__Select__Set(cana_top_sel, 0, n, 0, 0);
            n++;
        }
    }
    p = dk_obj2d_heap->heap->vt->alloc(dk_obj2d_heap->heap, 76, 0);
    ((DkSprite*)p)->flags = 0;
    *(u8**)p = D_0035ebb8;
    cana_lay_msg = p;
    Tz__LayMsg__create(p, 30003, cana_layout, &D_00372608, &D_00372630, -1, 0, 0);
    laybase_set_field48(cana_lay_msg, 2);
    cana_create_seq_30003();
    sel = cana_create_seq_30004();
    Tz__CANA__CreateMapBlackPerl();
    Tz__CANA__CreateNewMark();
    Tz__Select__SetCurrent(cana_top_sel, cana_item_to_sel_index(sel), 0, -1, -1);
    Tz__CANA__SetNewFlag(cana_sel_to_item_index(func_002891e8((void*)cana_top_sel)));
    func_00287bd0(0, 0);
    func_00287cc0(0);
}
}  // namespace n00251148

// 00251318 (was src/anon/batch_w1579_g.cpp)
namespace n00251318 {
// 001e06b8: moved to src/anon/unit_001e0398.cpp
s32 func_00287bc0(void) asm("func_00287bc0");
void Tz__MenuBase__SaveMode(void) asm("Tz__MenuBase__SaveMode");
void cana_clear_select_items(void) asm("cana_clear_select_items");
s32 func_00287db0(void) asm("func_00287db0");
s32 Tz__CANA__isExistAll(void) asm("Tz__CANA__isExistAll");
void MENU__pauseExit(void) asm("MENU__pauseExit");
void Tz__CANA__ControlSel(void) asm("Tz__CANA__ControlSel");
void Tz__CANA__ControlMenu(void) asm("Tz__CANA__ControlMenu");
// CANA pause menu control: runs the menu or select page by mode; when closing, waits
// until all parts are gone, then leaves the pause menu and returns 1.
/*TARGET 00251318*/
u32 Tz__CANA__Control(void) asm("Tz__CANA__Control");
u32 Tz__CANA__Control(void) {
    s32 mode = func_00287bc0();
    Tz__MenuBase__SaveMode();
    cana_clear_select_items();
    if (func_00287db0() != 0) {
        if (Tz__CANA__isExistAll() == 0) {
            cana_clear_select_items();
            MENU__pauseExit();
            return 1;
        }
        return 0;
    }
    switch (mode) {
    case 0: Tz__CANA__ControlMenu(); break;
    case 1: Tz__CANA__ControlSel(); break;
    }
    return 0;
}
}  // namespace n00251318

// 002513b0 (was src/anon/batch_wcx2.cpp)
namespace n002513b0 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));
struct VA14 {
    f32 x, y, z, w;
    VA14& operator=(const VA14& s) { if (this != &s) QCOPY(this, &s); return *this; }
} __attribute__((aligned(16)));
static inline VA14 operator-(const VecD& a, const VecD& b)
{
    VA14 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                 : : "r"(&a), "r"(&b), "r"(&r) : "memory");
    return r;
}
extern u32 cana_layout asm("cana_layout");
struct O2513b0;
struct VT2513b0 { u8 pad[20]; void (*f20)(O2513b0*); };
struct O2513b0 { VT2513b0* vt; };
extern u32 cana_top_sel asm("cana_top_sel");
extern O2513b0* cana_msg_cursor asm("cana_msg_cursor");
s32 func_00287cd0() asm("func_00287cd0");
void func_00139d78_x9577(s32) asm("dk_obj2d_is_registered");
s32 func_00289380_x9578(s32) asm("select_update_input");
s32 func_00289310_x9579(s32) asm("func_00289310");
s32 func_0023f0c0_x9580(s32) asm("func_0023f0c0");
void func_0023f070(s32, s32, s32) asm("func_0023f070");
void func_002426a0(s32) asm("func_002426a0");
void func_00287c90(s32) asm("func_00287c90");
void Tz__CANA__UpdateGra() asm("Tz__CANA__UpdateGra");
s32 func_002891e8_x9585(s32) asm("func_002891e8");
s32 cana_sel_to_item_index(s32) asm("cana_sel_to_item_index");
void cana_set_msg_by_index(s32) asm("cana_set_msg_by_index");
s32 func_00287df0_x9589(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
s32 cana_msg_cursor_exists() asm("cana_msg_cursor_exists");
void cana_msg_cursor_fade_out() asm("cana_msg_cursor_fade_out");
void cana_set_item_lay_seq() asm("cana_set_item_lay_seq");
void func_00287da0() asm("func_00287da0");
s32 cana_cur_item_flag_on(s32) asm("cana_cur_item_flag_on");
void cana_create_msg_cursor() asm("cana_create_msg_cursor");
void Tz__CANA__SetupSel() asm("Tz__CANA__SetupSel");
void func_00287bd0(s32, s32) asm("func_00287bd0");
s32 func_00288040() asm("func_00288040");
void global_zero_4dwords() asm("global_zero_4dwords");
// Control loop of the CANA menu: reads input, moves the cursor, updates the pictures and
// message for the selected entry and leaves on cancel.
/*TARGET 002513b0*/
void Tz__CANA__ControlMenu() asm("Tz__CANA__ControlMenu");
void Tz__CANA__ControlMenu() {
    s32 a = func_00287cd0();
    func_00139d78_x9577(cana_layout);
    s32 r = func_00289380_x9578(cana_top_sel);
    if (r != -1 || func_00289310_x9579(cana_top_sel)) {
        if (func_0023f0c0_x9580(cana_layout) != 1) {
            func_0023f070(cana_layout, 1, -1);
            func_002426a0(0);
        }
    }
    if (!a && func_0023f0c0_x9580(cana_layout) == 1) {
        func_00287c90(1);
        Tz__CANA__UpdateGra();
        cana_set_msg_by_index(cana_sel_to_item_index(func_002891e8_x9585(cana_top_sel)));
    }
    if (!func_00242848(func_00287df0_x9589(r, func_00289310_x9579(cana_top_sel), 1, 0, 1))) {
        switch (r) {
        case -4: case -2:
            if (!cana_msg_cursor_exists()) {
                cana_set_item_lay_seq();
                func_00287da0();
            } else {
                cana_msg_cursor_fade_out();
            }
            break;
        case -3: case -1:
            break;
        case 0: case 1: case 2: case 3:
            if (cana_cur_item_flag_on(r)) {
                cana_create_msg_cursor();
            } else {
                if (cana_msg_cursor_exists()) cana_msg_cursor->vt->f20(cana_msg_cursor);
                Tz__CANA__SetupSel();
                func_00287bd0(1, 0);
            }
            break;
        }
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n002513b0

// 002515a0 (was src/anon/batch_w294.cpp)
namespace n002515a0 {
struct Sub { u8 pad[184]; u32 f184; void set8() { f184 |= 8; } };
struct Sc { u8 pad[24]; Sub sub; u8 pad2[405-24-188]; u8 f405; };
extern Sc* cana_main_parts asm("cana_main_parts");
extern s32 cana_layout asm("cana_layout");
extern void* cana_sel asm("cana_sel");
struct W { s32 v; };
extern W tz_menu_priority asm("tz_menu_priority");
extern s32 D_003725c0[] asm("D_003725c0");
void func_0028d8c0(Sc*, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
void Tz__Select__SetItem(void*, s32, s32, s32, s32, s32, s16*, s16*) asm("Tz__Select__SetItem");
u8* func_002891b8(void*, s32) asm("func_002891b8");
s32 func_0023aa78(u8*) asm("func_0023aa78");
void Tz__Select__SetExOffset(void*, s32, s32, s32) asm("Tz__Select__SetExOffset");
void func_00139620(u8*) asm("func_00139620");
void func_0028dcc0(u8*, Sc*) asm("func_0028dcc0");
void Tz__Select__SetCurrent(void*, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void func_0028af28(void*, s32) asm("func_0028af28");
void func_00287cc0(s32) asm("func_00287cc0");
// Builds the selector of the CANA pause screen: adds its items, offsets and current
// position.
/*TARGET 002515a0*/
void Tz__CANA__SetupSel(void) asm("Tz__CANA__SetupSel");
void Tz__CANA__SetupSel(void) {
    s16 a[2][4];
    s32 i;
    for (i = 0; i < 2; i++) {
        for (s32 j = 0; j < 4; j++) {
            if (i == 1) a[1][j] = 11;
            else a[i][j] = 10;
        }
    }
    func_0028d8c0(cana_main_parts, 30013, 2, 2, cana_layout, 7, 8, 0);
    cana_main_parts->f405 = 1;
    cana_main_parts->sub.set8();
    s32 save = tz_menu_priority.v;
    tz_menu_priority.v = 30014;
    for (i = 0; i < 2; i++) {
        Tz__Select__SetItem(cana_sel, i, 2, 2, cana_layout, D_003725c0[i], a[0], a[1]);
        u8* o = func_002891b8(cana_sel, i);
        Tz__Select__SetExOffset(cana_sel, i, 0, func_0023aa78(o + 24));
        func_00139620(o);
        ((DkSpriteMessage*)o)->align_type = 2;
        func_0028dcc0(o, cana_main_parts);
    }
    tz_menu_priority.v = save;
    Tz__Select__SetCurrent(cana_sel, 1, 1, 0, 2);
    func_0028af28(cana_sel, 64);
    func_00287cc0(0);
}
}  // namespace n002515a0

// 00251780 (was src/anon/batch_w111.cpp)
namespace n00251780 {
extern void* cana_top_sel asm("cana_top_sel");
extern void* cana_sel asm("cana_sel");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 select_update_input(void*) asm("select_update_input");
s32 cana_main_parts_exist(void) asm("cana_main_parts_exist");
s32 func_00289310(void*) asm("func_00289310");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
void cana_leave_main_parts(void) asm("cana_leave_main_parts");
void func_0028af18(void*, s32) asm("func_0028af18");
void func_00287bd0(s32, s32) asm("func_00287bd0");
s32 func_0028ae28(void*, s32) asm("func_0028ae28");
void func_0028ab20(void*) asm("func_0028ab20");
void func_00287c90(s32) asm("func_00287c90");
s32 Tz__MenuBase__PadSE(s32, s32, s32, void (*)(void), s32) asm("Tz__MenuBase__PadSE");
void func_0028aa40(void*) asm("func_0028aa40");
void cana_main_lay_fade_out(void) asm("cana_main_lay_fade_out");
s32 func_002891e8(void*) asm("func_002891e8");
s32 cana_sel_to_item_index(s32) asm("cana_sel_to_item_index");
void func_00287b08(s32) asm("func_00287b08");
void cana_set_item_lay_seq(void) asm("cana_set_item_lay_seq");
void func_00287da0(void) asm("func_00287da0");
s32 func_00288040(void) asm("func_00288040");
void global_zero_4dwords(void) asm("global_zero_4dwords");
/*TARGET 00251780*/
// global_zero_4dwords
// Menu update: handles the confirm/close states and dispatches the chosen entry.
void Tz__CANA__ControlSel(void) asm("Tz__CANA__ControlSel");
// global_zero_4dwords
// Menu update: handles the confirm/close states and dispatches the chosen entry.
void Tz__CANA__ControlSel(void)
{
    s32 st = func_00287cd0();
    s32 sel = select_update_input(cana_sel);
    if (st == 2) {
        if (cana_main_parts_exist()) {
            if (sel != -1 || func_00289310(cana_sel)) {
                menu_pad_mask_add(0);
                cana_leave_main_parts();
            }
            return;
        }
        func_0028af18(cana_sel, 115);
        func_00287bd0(0, 0);
        return;
    }
    if (sel != -1 || func_00289310(cana_sel)) {
        if (!func_0028ae28(cana_sel, 0)) func_0028ab20(cana_sel);
    }
    if (st == 0 && func_0028ae28(cana_sel, 0)) func_00287c90(1);
    Tz__MenuBase__PadSE(sel, func_00289310(cana_sel), 0, 0, 1);
    switch (sel) {
    case -1:
        break;
    case -2:
    case 1:
        func_0028aa40(cana_sel);
        cana_main_lay_fade_out();
        func_00287c90(1);
        break;
    case 0: {
        s32 k;
        switch (cana_sel_to_item_index(func_002891e8(cana_top_sel))) {
        case 0: k = 60; break;
        case 1: k = 61; break;
        case 2: k = 62; break;
        case 3: k = 63; break;
        default: k = -1; break;
        }
        func_00287b08(k);
        cana_set_item_lay_seq();
        func_00287da0();
        break;
    }
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n00251780

// 002519b0 (was src/anon/tiny_wrappers_imp.cpp)
namespace n002519b0 {
u32 func_0028dac8(u32, u32, u32, u32) asm("_Z13func_0028dac8jjjj");
/*TARGET 002519b0*/
// 0x00242fa0: definition moved into src/anon/unit_00242478.cpp

u32 cana_main_lay_fade_out(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22cana_main_lay_fade_outjjjj");
// 0x00242fa0: definition moved into src/anon/unit_00242478.cpp

u32 cana_main_lay_fade_out(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r15 = 0u;
    r5 = (u32)((s32)0u + (9));
    r4 = D_0035ee80_g;
    return func_0028dac8(r4, r5, r6, r7);
}
}  // namespace n002519b0

// 002519d0 (was src/anon/batch_w15.cpp)
namespace n002519d0 {
extern u32 cana_main_parts asm("cana_main_parts");
extern u32 cana_sel asm("cana_sel");
u8 func_00139d78_u8(u32) asm("dk_obj2d_is_registered");
u8 func_0028acc8(u32) asm("func_0028acc8");
// Returns 1 while the CANA menu's main sprite or cursor is still active.
/*TARGET 002519d0*/
int cana_main_parts_exist(void) asm("cana_main_parts_exist");
int cana_main_parts_exist(void) {
    int r = func_00139d78_u8(cana_main_parts);
    if (!r) r = func_0028acc8(cana_sel);
    return r;
}
}  // namespace n002519d0

// 00251a08 (was src/anon/auto80_199_queue.cpp)
namespace n00251a08 {
// CANA menu: closes its main layout and selection list.
/*TARGET 00251a08*/
void cana_leave_main_parts(void) asm("_Z21cana_leave_main_partsv");
void cana_leave_main_parts(void) {
    if (dk_obj2d_is_registered(cana_main_parts) != 0) {
        u32 p = cana_main_parts;
        u32 vt = *(u32*)p;
        ((void(*)(u32))(((u32*)vt)[5]))(p);  // vtable slot 5
    }
    if (func_0028acc8(cana_sel) != 0) {
        func_0028abe0(cana_sel);
    }
}
}  // namespace n00251a08

// 00251a70 (was src/anon/batch_w1580_g.cpp)
namespace n00251a70 {
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 func_00287cd0(void) asm("func_00287cd0");
struct VObj { void (**vt)(VObj*); };
extern void* cana_top_sel asm("cana_top_sel");
extern void* cana_sel asm("cana_sel");
extern void* cana_layout asm("cana_layout");
extern VObj* cana_lay_msg asm("cana_lay_msg");
extern VObj* cana_msg_cursor asm("cana_msg_cursor");
void func_0023f070(void*, s32, s32) asm("func_0023f070");
s32 func_0023f0c0(void*) asm("func_0023f0c0");
void cana_main_lay_fade_out(void) asm("cana_main_lay_fade_out");
void cana_select_callback(void*, s32, s32) asm("cana_select_callback");
s32 to_28dbf8_entry8_b(s32) asm("to_28dbf8_entry8_b");
void cana_msg_cursor_fade_out(void) asm("cana_msg_cursor_fade_out");
void cana_clear_select_items(void) asm("cana_clear_select_items");
s32 cana_sel_to_item_index(s32) asm("cana_sel_to_item_index");
s32 func_00287c50(void) asm("func_00287c50");
s32 func_00287db0(void) asm("func_00287db0");
void global_zero_4dwords(void) asm("global_zero_4dwords");
s32 func_002891d0(void*) asm("func_002891d0");
s32 func_002891e8(void*) asm("func_002891e8");
void func_0028aa40(void*) asm("func_0028aa40");
s32 func_0028acb8(void*) asm("func_0028acb8");
s32 func_0028acc8(void*) asm("func_0028acc8");
void Tz__MenuCursor__Create(s32, s32, s32, void*, s32, s32) asm("Tz__MenuCursor__Create");
void record408_alloc_init(s32) asm("record408_alloc_init");
void func_0028ce38(void) asm("func_0028ce38");
void Tz__MenuCursor__SetType(s32, s32) asm("Tz__MenuCursor__SetType");
void Tz__MenuCursor__SetParent(s32, s32) asm("Tz__MenuCursor__SetParent");
void func_0028cf98(s32, s32) asm("func_0028cf98");
s32 Tz__MenuCursor__isExist(s32) asm("Tz__MenuCursor__isExist");
/*TARGET 00251a70*/
// 0x0025b5e0: definition moved into src/anon/unit_002588e8.cpp

void Tz__CANA__Draw(void) asm("Tz__CANA__Draw");
// 0x0025b5e0: definition moved into src/anon/unit_002588e8.cpp

void Tz__CANA__Draw(void) {
    s32 mode = func_00287bc0();
    s32 st = func_00287cd0();
    if (func_00287db0()) {
        if (!dk_obj2d_is_registered(cana_layout)) return;
        if (func_0023f0c0(cana_layout) == 2) return;
        if (dk_obj2d_is_registered(cana_layout) && func_0023f0c0(cana_layout) != 2) {
            func_0023f070(cana_layout, 2, -1);
        }
        if (func_0028acc8(cana_top_sel) && !func_0028acb8(cana_top_sel)) {
            func_0028aa40(cana_top_sel);
        }
        if (func_0028acc8(cana_sel) && !func_0028acb8(cana_sel)) {
            func_0028aa40(cana_sel);
        }
        if (cana_lay_msg && dk_obj2d_is_registered(cana_lay_msg)) {
            cana_lay_msg->vt[5](cana_lay_msg);
        }
        if (cana_msg_cursor && dk_obj2d_is_registered(cana_msg_cursor)) {
            cana_msg_cursor->vt[5](cana_msg_cursor);
        }
        cana_msg_cursor_fade_out();
        cana_main_lay_fade_out();
        func_0028ce38();
        global_zero_4dwords();
        return;
    }
    cana_clear_select_items();
    s32 h = cana_sel_to_item_index(func_002891e8(cana_top_sel));
    void* obj = mode == 0 ? cana_top_sel : cana_sel;
    s32 idx = mode != 0;
    if (dk_obj2d_is_registered(cana_layout) && func_0023f0c0(cana_layout) == 1) {
        if (idx == 0) {
            if (!Tz__MenuCursor__isExist(idx)) {
                Tz__MenuCursor__Create(idx, 2, 2, cana_layout, 4, 6);
                func_0028cf98(idx, to_28dbf8_entry8_b(h));
            }
        } else {
            if (!Tz__MenuCursor__isExist(idx)) {
                Tz__MenuCursor__Create(idx, 2, 2, cana_layout, 12, 12);
                Tz__MenuCursor__SetParent(idx, func_002891d0(obj));
            }
        }
    } else if (st == 2 && Tz__MenuCursor__isExist(idx)) {
        record408_alloc_init(idx);
    }
    if (func_00287c50()) {
        if (Tz__MenuCursor__isExist(0)) Tz__MenuCursor__SetType(0, idx);
    }
    cana_select_callback(obj, mode, h);
}
}  // namespace n00251a70

// 00251d80 (was src/anon/batch_w8010.cpp)
namespace n00251d80 {
s32 func_002891e8(s32) asm("func_002891e8");
// 0x00246328: definition moved into src/anon/unit_00242478.cpp

// ---- 00251d80
s32 func_00289310(void*) asm("func_00289310");
s32 Tz__MenuCursor__isExist(s32) asm("Tz__MenuCursor__isExist");
s32 to_28dbf8_entry8_b(s32) asm("to_28dbf8_entry8_b");
void func_0028cf98(s32, s32) asm("func_0028cf98");
void cana_set_msg_by_index(s32) asm("cana_set_msg_by_index");
void Tz__CANA__SetNewFlag(s32) asm("Tz__CANA__SetNewFlag");
void Tz__CANA__UpdateGra() asm("Tz__CANA__UpdateGra");
s32 cana_msg_cursor_exists() asm("cana_msg_cursor_exists");
void cana_msg_cursor_fade_out() asm("cana_msg_cursor_fade_out");
void func_002890e0(void*, s32, s32, s32, s32) asm("func_002890e0");
void Tz__Select__SetSeqNum(void*, s32, s32, s32, s32, s32, s32) asm("Tz__Select__SetSeqNum");
s32 func_002891d0(void*) asm("func_002891d0");
void Tz__MenuCursor__SetParent(s32, s32) asm("Tz__MenuCursor__SetParent");
// CANA select callback: in mode 0 moves the cursor, sets the entry's message and new
// flag and updates the picture; otherwise sets the selected sequence and moves the
// cursor there.
/*TARGET 00251d80*/
void cana_select_callback(void* obj, s32 mode, s32 h) asm("cana_select_callback");
void cana_select_callback(void* obj, s32 mode, s32 h)
{
    if (!func_00289310(obj)) return;
    if (mode == 0) {
        if (Tz__MenuCursor__isExist(0)) {
            func_0028cf98(0, to_28dbf8_entry8_b(h));
            cana_set_msg_by_index(h);
            Tz__CANA__SetNewFlag(h);
        }
        Tz__CANA__UpdateGra();
        if (cana_msg_cursor_exists()) cana_msg_cursor_fade_out();
        return;
    }
    func_002890e0(obj, 1, 2, 0, -1);
    s32 s = func_002891e8((s32)obj);
    Tz__Select__SetSeqNum(obj, s, 1, 1, 2, 0, -1);
    s = func_002891d0(obj);
    Tz__MenuCursor__SetParent(1, s);
}
}  // namespace n00251d80

// 00251e90 (was src/anon/batch_w16.cpp)
namespace n00251e90 {
void Tz__MenuUtil__GetLaySeq(u32, void*, void*) asm("Tz__MenuUtil__GetLaySeq");
extern u32 cana_layout asm("cana_layout");
extern u8 D_00372608[8] asm("D_00372608");
extern u8 D_00372610[][8] asm("D_00372610");
/*TARGET 00251e90*/
// 0x002424c0: definition moved into src/anon/unit_00242478.cpp

void to_28dbf8_entry8_b(s32 i) asm("to_28dbf8_entry8_b");
// 0x002424c0: definition moved into src/anon/unit_00242478.cpp

void to_28dbf8_entry8_b(s32 i) {  // to_28dbf8_entry8_b
    Tz__MenuUtil__GetLaySeq(cana_layout, D_00372608, D_00372610[i]);
}
}  // namespace n00251e90

// 00251ec8 (was src/anon/batch_w36.cpp)
namespace n00251ec8 {
// fprintf_stream_va

extern u32 cana_lay_msg asm("cana_lay_msg");
s32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
extern u32 D_00372668[] asm("D_00372668");
void Tz__LayMsg__setMsg_2(u32, u32, u32) asm("Tz__LayMsg__setMsg_2");
// Sets the message of the CANA menu's message layout from a table by index, when it is shown.
/*TARGET 00251ec8*/
void cana_set_msg_by_index(s32 i) asm("cana_set_msg_by_index");
void cana_set_msg_by_index(s32 i) {
    if (cana_lay_msg && dk_obj2d_is_registered(cana_lay_msg)) {
        u32 v = D_00372668[i];
        Tz__LayMsg__setMsg_2(cana_lay_msg, v, 0);
    }
}
}  // namespace n00251ec8

// 00251f40 (was src/anon/auto80_199_queue.cpp)
namespace n00251f40 {
// Creates the message cursor sprite of the CANA menu (message 18405, centered) if it
// does not exist yet.
/*TARGET 00251f40*/
void cana_create_msg_cursor(void) asm("_Z22cana_create_msg_cursorv");
void cana_create_msg_cursor(void) {
    if (dk_obj2d_is_registered(cana_msg_cursor) == 0) {
        func_0028d980(cana_msg_cursor, 30022, 2, 2, cana_layout, 20, 21, -1, 0);

        u32 spriteMessage = cana_msg_cursor;
        // Stores through u32 casts: the plain field form lets gcc keep cana_msg_cursor in a register.
        *(u32*)&((DkSpriteMessage*)spriteMessage)->text = YS__MESSAGE__Get(18405);

        *(u32*)&((DkSpriteMessage*)cana_msg_cursor)->align_type = 2;

        YiSequence* a = (YiSequence*)(cana_msg_cursor + 24);
        *(u32*)&a->flags.w = *(u32*)&a->flags.w | 8;

        *(u8*)&((DkSprite*)cana_msg_cursor)->field_195 = 1;
    }
}
}  // namespace n00251f40

// 00251fe0 (was src/anon/tiny_wrappers_imp.cpp)
namespace n00251fe0 {
u32 func_0028dac8(u32, u32, u32, u32) asm("_Z13func_0028dac8jjjj");
/*TARGET 00251fe0*/
u32 cana_msg_cursor_fade_out(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z24cana_msg_cursor_fade_outjjjj");
u32 cana_msg_cursor_fade_out(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r15 = 0u;
    r5 = (u32)((s32)0u + (22));
    r4 = D_0035ee68_g;
    return func_0028dac8(r4, r5, r6, r7);
}
}  // namespace n00251fe0

// 00252000 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n00252000 {
u32 dk_obj2d_is_registered(u32, u32, u32, u32) asm("_Z22dk_obj2d_is_registeredjjjj");
/*TARGET 00252000*/
// 0x00242810: definition moved into src/anon/unit_00242478.cpp


u32 cana_msg_cursor_exists(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22cana_msg_cursor_existsjjjj");
// 0x00242810: definition moved into src/anon/unit_00242478.cpp


u32 cana_msg_cursor_exists(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r4 = D_0035ee68_g;
    u32 (*fp_call4_00139d78)(u32, u32, u32, u32) = dk_obj2d_is_registered;
    r2 = fp_call4_00139d78(r4, r5, r6, r7);
    return r2;
}
}  // namespace n00252000

// 00252020 (was src/anon/batch_w37.cpp)
namespace n00252020 {
extern void* cana_sel asm("cana_sel");
s32 func_002892f8(void*) asm("func_002892f8");
s32 func_0028acc8(void*) asm("func_0028acc8");
void select_clear_items(void*) asm("select_clear_items");
// Clears the select items of the small pause menu list when it has items and is not busy.
/*TARGET 00252020*/
void cana_clear_select_items(void) asm("cana_clear_select_items");
void cana_clear_select_items(void) {
    if (!cana_sel) return;
    s32 r = func_002892f8(cana_sel);
    if (func_0028acc8(cana_sel)) return;
    if (!r) return;
    select_clear_items(cana_sel);
}
}  // namespace n00252020

// 00252098 (was src/anon/auto80_199_queue.cpp)
namespace n00252098 {
// Returns whether small menu entry `a0` is open (from its condition flag; entry 1 is
// inverted).
/*TARGET 00252098*/
u32 cana_entry_is_open(u32 a0) asm("_Z18cana_entry_is_openj");
u32 cana_entry_is_open(u32 a0) {
    u32 s0 = a0;
    u32 result = 1;
    u32 t = cana_entry_flag_table[a0];
    if (t != 0) {
        result = func_001a6d08(t);
    }
    if (s0 == 1) {
        result = (result ^ 1) & 0xFF;
    }
    return result;
}
}  // namespace n00252098

// 002520f0 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n002520f0 {
u32 cana_entry_is_open(u32, u32, u32, u32) asm("_Z18cana_entry_is_openjjjj");
/*TARGET 002520f0*/
u32 cana_entry1_is_open(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z19cana_entry1_is_openjjjj");
u32 cana_entry1_is_open(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    r4 = (u32)((s32)0u + (1));
    u32 (*fp_call4_00252098)(u32, u32, u32, u32) = cana_entry_is_open;
    r2 = fp_call4_00252098(r4, r5, r6, r7);
    return r2;
}
}  // namespace n002520f0

// 00252110 (was src/anon/tiny_auto80_harvest8_force0.cpp)
namespace n00252110 {
u32 cana_entry1_is_open(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z19cana_entry1_is_openjjjjjjjj");
// Converts a cursor position on the pirate map menu to an item index: positions above 0 move up by
// one when cana_entry1_is_open() returns 0 (probably a locked entry).
/*TARGET 00252110*/
u32 cana_sel_to_item_index(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z22cana_sel_to_item_indexjjjjjjjj");
u32 cana_sel_to_item_index(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    if ((s32)r4 > 0) {
        r2 = ((u32(*)())cana_entry1_is_open)();
        r15 = (u32)((s32)r16 + (1));
        if (r2 == 0u) r16 = r15;
    }
    r2 = r16;
    return r2;
}
}  // namespace n00252110

// 00252148 (was src/anon/tiny_auto80_harvest8_force0.cpp)
namespace n00252148 {
u32 cana_entry1_is_open(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z19cana_entry1_is_openjjjjjjjj");
// Converts an item index on the pirate map menu back to a cursor position: indexes above 0 move
// down by one when cana_entry1_is_open() returns 0 (probably a locked entry).
/*TARGET 00252148*/
u32 cana_item_to_sel_index(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z22cana_item_to_sel_indexjjjjjjjj");
u32 cana_item_to_sel_index(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    if ((s32)r4 > 0) {
        r2 = ((u32(*)())cana_entry1_is_open)();
        r15 = (u32)((s32)r16 + (-1));
        if (r2 == 0u) r16 = r15;
    }
    r2 = r16;
    return r2;
}
}  // namespace n00252148

// 00252180 (was src/anon/auto80_199_queue.cpp)
namespace n00252180 {
u32 cana_entry_is_open(u32 a0) asm("_Z18cana_entry_is_openj");
// CANA menu: creates a layout sequence part when a check passes.
/*TARGET 00252180*/
void cana_create_seq_30003(void) asm("_Z21cana_create_seq_30003v");
void cana_create_seq_30003(void) {
    dk_obj2d_is_registered(D_0035ee6c);
    if (cana_entry_is_open(1) != 0) {
        Tz__LaySeq__create(D_0035ee6c, 30003, 1, 1, cana_layout, (u32)&D_00372608, (u32)&D_00372618, 26, 0);
        ((DkSprite*)D_0035ee6c)->field_195 = 1;
        YiSequence* a = (YiSequence*)(D_0035ee6c + 24);
        a->flags.w = a->flags.w | 8;
    }
}
}  // namespace n00252180

// 00252208 (was src/anon/batch_wcx2.cpp)
// shared by the functions below (was copied into each namespace)
struct Sub30;
struct Obj30;
struct Sub30 { u8 pad[184]; u32 flags; void SetF() { flags |= 8; } };
struct Obj30 { u8 pad[24]; Sub30 sub; u8 pad2[405 - 24 - 188]; u8 on; u8 pad3[26]; void SetOn() { on = 1; } };

namespace n00252208 {
extern Obj30* cana_new_marks asm("cana_new_marks");
extern u32 cana_layout asm("cana_layout");
extern u8 D_00372608[] asm("D_00372608");
extern u8 D_00372610[][8] asm("D_00372610");
u8* func_001058e8(void) asm("func_001058e8");
s32 cana_entry_is_open(s32) asm("cana_entry_is_open");
void Tz__LaySeq__create(Obj30*, s32, s32, s32, u32, u8*, u8*, s32, s32) asm("Tz__LaySeq__create");
// Creates the "new" marks on the entries that are open and not yet seen.
/*TARGET 00252208*/
void Tz__CANA__CreateNewMark(void) asm("Tz__CANA__CreateNewMark");
void Tz__CANA__CreateNewMark(void)
{
    u32* bits = (u32*)(func_001058e8() + 18904);
    for (s32 i = 0; i < 4; i++) {
        if (!cana_entry_is_open(i)) continue;
        u32 b = i + 8;
        if (bits[b >> 5] & (1 << (b & 31))) continue;
        Tz__LaySeq__create(&cana_new_marks[i], 30012, 2, 2, cana_layout, D_00372608, D_00372610[i], 23, 0);
        cana_new_marks[i].SetOn();
        Sub30* sb = &cana_new_marks[i].sub;
        sb->SetF();
    }
}
}  // namespace n00252208

// 00252320 (was src/anon/batch_w3714.cpp)
namespace n00252320 {
// 00252320: const on D_00372638 makes the lh an unchanging read, so it gets no
// anti-dependence on the outgoing stack-argument store (sw zero,0(sp)).
struct W2446Sub { u8 pad[184]; u32 flags; void SetF() { flags |= 8; } };
struct W2446Obj { u8 pad[24]; W2446Sub sub; u8 pad2[405 - 24 - 188]; u8 on; u8 pad3[26]; void SetOn() { on = 1; } };
extern W2446Obj* D_0035ee74 asm("D_0035ee74");
extern u32 cana_layout asm("cana_layout");
extern u8 D_00372608[] asm("D_00372608");
extern u8 D_00372610[][8] asm("D_00372610");
extern u16 cana_black_pearl_flag_table[] asm("cana_black_pearl_flag_table");
extern const s16 D_00372638[] asm("D_00372638");
s32 func_001a6d08(u32) asm("func_001a6d08");
void Tz__LaySeq__create(W2446Obj*, s32, s32, s32, u32, u8*, u8*, s32, s32) asm("Tz__LaySeq__create");
// Pirate map menu: creates the Black Pearl map markers for each of the four story points
// already reached.
/*TARGET 00252320*/
void Tz__CANA__CreateMapBlackPerl(void) asm("Tz__CANA__CreateMapBlackPerl");
void Tz__CANA__CreateMapBlackPerl(void)
{
    for (s32 i = 0; i < 4; i++) {
        if (!func_001a6d08(cana_black_pearl_flag_table[i])) continue;
        u32 t = cana_layout;
        s32 v = D_00372638[i];
        Tz__LaySeq__create(&D_0035ee74[i], 30011, 2, 2, t, D_00372608, D_00372610[i], v, 0);
        D_0035ee74[i].SetOn();
        W2446Sub* sb = &D_0035ee74[i].sub;
        sb->SetF();
    }
}
}  // namespace n00252320

// 00252428 (was src/anon/batch_w3882.cpp)
namespace n00252428 {
struct Pair { u16 key; u16 val; };
extern Obj30* D_0035ee78 asm("D_0035ee78");
extern u32 cana_layout asm("cana_layout");
extern u8 D_00372608[] asm("D_00372608");
extern u8 D_00372610[][8] asm("D_00372610");
extern Pair D_003725e8[] asm("D_003725e8");
// The two tables are read-only: their loads then never depend on the outgoing-argument store.
extern const s16 D_00372640[] asm("D_00372640");
extern const s16 D_00372648[] asm("D_00372648");
s32 func_001a6d08(u32) asm("func_001a6d08");
s32 func_00181500(u32) asm("func_00181500");
void Tz__LaySeq__create(Obj30*, s32, s32, s32, u32, u8*, u8*, s32, s32) asm("Tz__LaySeq__create");
/*TARGET 00252428*/
// Picks the value of the first table entry whose key func_00181500 accepts, then calls Tz__LaySeq__create with it.
s32 cana_create_seq_30004(void) asm("cana_create_seq_30004");
// Picks the value of the first table entry whose key func_00181500 accepts, then calls Tz__LaySeq__create with it.
s32 cana_create_seq_30004(void)
{
    s32 r = 0;
    for (s32 i = 0; D_003725e8[i].key != 0; i++) {
        if (func_00181500(D_003725e8[i].key)) { r = D_003725e8[i].val; break; }
    }
    s16 n;
    if (func_001a6d08(120)) n = D_00372640[r]; else n = D_00372648[r];
    Tz__LaySeq__create(D_0035ee78, 30004, 1, 1, cana_layout, D_00372608, D_00372610[r], n, 0);
    D_0035ee78->SetOn();
    Sub30* sb = &D_0035ee78->sub;
    sb->SetF();
    return r;
}
}  // namespace n00252428

// 00252540 (was src/anon/batch_w80.cpp)
namespace n00252540 {
// ---- unit 14 (good252.cpp)
struct U14_CurSub { u8 pad[184]; u32 f184; };
struct U14_CurObj { u8 pad[24]; U14_CurSub sub; u8 pad2[392 - 212]; s32 f392; u8 pad3[405 - 396]; u8 f405; };
extern union { U14_CurObj* p; u32 u; } U14_D_0035ee7c_u asm("D_0035ee7c");
extern u32 cana_top_sel asm("cana_top_sel");
extern u32 cana_layout asm("cana_layout");
struct U14_CurPos { s16 x, f2, y; };
extern U14_CurPos D_00372650[] asm("D_00372650");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
u32 func_002891e8(u32) asm("func_002891e8");
s32 cana_sel_to_item_index(u32) asm("cana_sel_to_item_index");
void func_0028da70(U14_CurObj*, s32) asm("func_0028da70");
void func_0028d8c0(U14_CurObj*, u32, u32, u32, u32, s32, s32, u32) asm("func_0028d8c0");
static inline void U14_w80_cur_setflag(U14_CurSub* s, u32 f) { s->f184 |= f; }
// Pirate map menu: shows the picture of the selected entry, creating its sprite if
// needed.
/*TARGET 00252540*/
void Tz__CANA__UpdateGra(void) asm("Tz__CANA__UpdateGra");
void Tz__CANA__UpdateGra(void) {
    s32 i = cana_sel_to_item_index(func_002891e8(cana_top_sel));
    if (!dk_obj2d_is_registered(U14_D_0035ee7c_u.p)) {
        func_0028d8c0(U14_D_0035ee7c_u.p, 30015, 3, 3, cana_layout, D_00372650[i].x, D_00372650[i].y, 0);
        U14_D_0035ee7c_u.p->f405 = 1;
        U14_w80_cur_setflag(&U14_D_0035ee7c_u.p->sub, 8);
    } else {
        func_0028da70(U14_D_0035ee7c_u.p, D_00372650[i].y);
        U14_D_0035ee7c_u.p->f392 = -1;
    }
}
}  // namespace n00252540

// 00252618 (was src/anon/batch_w53.cpp)
namespace n00252618 {
extern u32 cana_top_sel asm("cana_top_sel");
extern u32 D_0035ee7c asm("D_0035ee7c");
struct E6 { s16 a; s16 b; s16 c; };
extern E6 D_00372650[] asm("D_00372650");
u32 func_002891e8(u32) asm("func_002891e8");
s32 cana_sel_to_item_index(u32) asm("cana_sel_to_item_index");
void func_0028dac8(u32, s32) asm("func_0028dac8");
/*TARGET 00252618*/
void cana_set_item_lay_seq(void) asm("cana_set_item_lay_seq");
void cana_set_item_lay_seq(void) {
    s32 i = cana_sel_to_item_index(func_002891e8(cana_top_sel));
    func_0028dac8(D_0035ee7c, D_00372650[i].b);
}
}  // namespace n00252618

// 00252660 (was src/anon/batch_wcx.cpp)
namespace n00252660 {
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
void func_00138c10(u8*, s32) asm("func_00138c10");
// 0x0024c898: definition moved into src/anon/unit_0024ba58.cpp
u8* func_001058e8(void) asm("func_001058e8");
extern u8* cana_new_marks asm("cana_new_marks");
// Marks small menu entry `i` as seen and plays its "seen" animation on the new mark.
/*TARGET 00252660*/
void Tz__CANA__SetNewFlag(s32 i) asm("Tz__CANA__SetNewFlag");
void Tz__CANA__SetNewFlag(s32 i)
{
    u32* bits = (u32*)(func_001058e8() + 18904);
    u32 k = i + 8;
    u32 m = 1 << (k & 31);
    u32 w = bits[k >> 5];
    if (!(w & m)) bits[k >> 5] = w | m;
    if (dk_obj2d_is_registered(cana_new_marks + i * 432)) {
        u8* o = cana_new_marks + i * 432;
        if (((DkSprite*)o)->anim != 24) func_00138c10(o, 24);
    }
}
}  // namespace n00252660

// 00252710 (was src/anon/batch_w63.cpp)
namespace n00252710 {
u32 cana_sel_to_item_index(void) asm("cana_sel_to_item_index");
s32 func_001a6d08(u8) asm("func_001a6d08");
extern u8 cana_item_flag_table[] asm("cana_item_flag_table");
// Returns 1 when the CANA menu's current item is flagged on in the story flags.
/*TARGET 00252710*/
s32 cana_cur_item_flag_on(void) asm("cana_cur_item_flag_on");
s32 cana_cur_item_flag_on(void) {
    s32 r = 0;
    u8 c = cana_item_flag_table[cana_sel_to_item_index()];
    if (c) r = func_001a6d08(c) != 0;
    return r;
}
}  // namespace n00252710

// 00252760 (was src/anon/batch_wcx2.cpp)
namespace n00252760 {
// 001091c8: moved to src/anon/unit_001085a8.cpp

// ---- 00252760
void func_00287b18(u32, u32) asm("func_00287b18");
union UG_00252760 { u32 i; u16 h; u8* p; };
extern UG_00252760 D_0035ee9c_2760 asm("alca_lay_list");
extern UG_00252760 D_0035eea0_2760 asm("alca_lay_list_count");
extern UG_00252760 D_0035eea4_2760 asm("alca_layout");
extern UG_00252760 D_0035eea8_2760 asm("D_0035eea8");
extern u8* D_00347f80_2760 asm("dk_obj2d_heap");
struct VT_00252760 { void* (*f)(void*, u32, u32); };
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_sprite_message_vtable[] asm("dk_sprite_message_vtable");
void func_00239700(u8*) asm("func_00239700");
u8* func_00103eb0() asm("func_00103eb0");
void func_00252890() asm("func_00252890");
void func_00102818_2760(u32, u32, u32, void (*)(), u32) asm("TASK_MANAGER__create_thread");
// ALCA menu init: sets menu mode, clears state, allocates the message sprite and creates
// the menu task.
/*TARGET 00252760*/
void Tz__ALCA__Init() asm("Tz__ALCA__Init");
void Tz__ALCA__Init() {
    func_00287b18(5, 3);
    D_0035ee9c_2760.i = 0;
    D_0035eea0_2760.h = 0;
    D_0035eea4_2760.i = 0;
    VT_00252760** al = (VT_00252760**)((U250Root*)D_00347f80_2760)->alloc;
    u8* o = (u8*)(*al)->f(al, 436, 0);
    ((DkSprite*)o)->flags = 0;
    *(u32*)o = (u32)dk_sprite_vtable;
    func_00239700(o + 24);
    ((DkSpriteMessage*)o)->text = 0;
    *(u32*)o = (u32)dk_sprite_message_vtable;
    D_0035eea8_2760.p = o;
    func_00102818_2760(((U250TaskInfo*)func_00103eb0())->heap, 0, 2000, func_00252890, 4096);
}
}  // namespace n00252760

// 00252810 (was src/anon/auto80_199_queue.cpp)
namespace n00252810 {
// Closes the ALCA pause screen: frees its layout list and releases its sprite and
// layout.
/*TARGET 00252810*/
void Tz__ALCA__Exit(void) asm("_Z14Tz__ALCA__Exitv");
void Tz__ALCA__Exit(void) {
    u32 p = alca_lay_list;
    if (p != 0) {
        func_00106450(p);
        alca_lay_list = 0;
    }

    p = D_0035eea8;
    if (p != 0) {
        u32 vt = *(u32*)p;
        ((void(*)(u32))(((u32*)vt)[4]))(p);  // vtable slot 4
        D_0035eea8 = 0;
    }

    p = alca_layout;
    if (p != 0) {
        u32 vt = *(u32*)p;
        ((void(*)(u32))(((u32*)vt)[4]))(p);  // vtable slot 4
        alca_layout = 0;
    }
}
}  // namespace n00252810

// 00252890 (was src/anon/auto80_199_queue.cpp)
namespace n00252890 {
// Runs a full-screen pause menu in its own thread until it finishes, clearing the image
// cache each frame.
/*TARGET 00252890*/
void func_00252890(u32 a0) asm("_Z13func_00252890j");
void func_00252890(u32 a0) {
    u32 s0 = a0;
    func_002430d8(cana_2ld_file_name);
    func_00102448(s0, 1);
    Tz__ALCA__PauseThread();
    while (1) {
        YI__IMAGE_CACHE__Clear();  // clear_64_entries_24
        if (alca_update_by_mode() != 0) {
            return;
        }
        func_00252f98();
        func_00102448(s0, 0);
    }
}
}  // namespace n00252890

// 00252900 (was src/anon/batch_w233.cpp)
namespace n00252900 {
// 0x001e26b8: definition moved into src/anon/unit_001e0cb8.cpp

extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 tz_layout_vtable[] asm("tz_layout_vtable");
extern u32* alca_layout asm("alca_layout");
extern s16* alca_lay_list asm("alca_lay_list");
void Tz__ALCA__SetLayList() asm("Tz__ALCA__SetLayList");
u32* menu_alloc_caller(u32) asm("menu_alloc_caller");
void func_0031a838(u32*) asm("func_0031a838");
void YI__IMAGE_FREEZE__IMAGE_FREEZE(u32*) asm("YI__IMAGE_FREEZE__IMAGE_FREEZE");
// obj_ctor_36eac8
void YI__LAYOUT__LAYOUT(u32*) asm("YI__LAYOUT__LAYOUT");
// obj_ctor_36eae8
void Tz__MenuUtil__CreateLay(u32*, s32, s32, s32, s32, s32, s32, s32, s32) asm("Tz__MenuUtil__CreateLay");
void Tz__Layout__SetImageCache(u32*) asm("Tz__Layout__SetImageCache");
void Tz__ALCA__ChgMode() asm("Tz__ALCA__ChgMode");
// Pause thread setup for a small menu: creates its layout, sets the image cache and the
// first mode.
/*TARGET 00252900*/
void Tz__ALCA__PauseThread() asm("Tz__ALCA__PauseThread");
void Tz__ALCA__PauseThread() {
    Tz__ALCA__SetLayList();
    u32* p = menu_alloc_caller(160);
    *p = (u32)dk_obj2d_vtable;
    func_0031a838(p + 3);
    *p = (u32)tz_layout_vtable;
    YI__IMAGE_FREEZE__IMAGE_FREEZE(p + 6);  // obj_ctor_36eac8
    YI__LAYOUT__LAYOUT(p + 12);  // obj_ctor_36eae8
    alca_layout = p;
    Tz__MenuUtil__CreateLay(p, 30002, 0, 0, alca_lay_list[0], alca_lay_list[1], 0, 0, 0);
    Tz__Layout__SetImageCache(alca_layout);
    Tz__ALCA__ChgMode();
}
}  // namespace n00252900

// 002529a8 (was src/anon/batch_w92.cpp)
namespace n002529a8 {
u32 func_00103570(void) asm("func_00103570");
s16* func_001063f0(u32, u32) asm("func_001063f0");
s32 func_001a6d08(s16) asm("func_001a6d08");
union P252 { s16* p; u32 u; s16 h; };
extern P252 alca_lay_list asm("alca_lay_list");
extern s16 alca_lay_list_count asm("alca_lay_list_count");
extern u16* alca_table[] asm("alca_table");
extern s16 D_003726a8[] asm("D_003726a8");
// Builds the ALCA layout play list: always the first and last layouts, plus three
// layouts for each of the 3 entries whose story flag is set.
/*TARGET 002529a8*/
void Tz__ALCA__SetLayList(void) asm("Tz__ALCA__SetLayList");
void Tz__ALCA__SetLayList(void) {
    s32 i;
    alca_lay_list.p = func_001063f0(24, func_00103570());
    for (i = 0; i < 12; i++) alca_lay_list.p[i] = -1;
    alca_lay_list.p[0] = 0;
    s32 n = 1;
    for (i = 0; i < 3; i++) {
        if (func_001a6d08(D_003726a8[i])) {
            u16* t = alca_table[i];
            alca_lay_list.p[n++] = t[0];
            alca_lay_list.p[n++] = t[2];
            alca_lay_list.p[n++] = t[1];
        }
    }
    alca_lay_list.p[n++] = 1;
    alca_lay_list_count = n;
}
}  // namespace n002529a8

// 00252ad8 (was src/anon/batch_w1595.cpp)
namespace n00252ad8 {
// 0x00283b78: definition moved into src/anon/unit_00282c68.cpp

void MENU__pauseExit() asm("MENU__pauseExit");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void alca_next_lay_when_done() asm("alca_next_lay_when_done");
void alca_exit_when_lay_done() asm("alca_exit_when_lay_done");
void Tz__ALCA__Control() asm("Tz__ALCA__Control");
s32 func_00287bc0() asm("func_00287bc0");
void Tz__MenuBase__SaveMode() asm("Tz__MenuBase__SaveMode");
s32 func_00287db0() asm("func_00287db0");
extern void* alca_layout asm("alca_layout");
extern void* D_0035eea8 asm("D_0035eea8");
// ALCA menu update by mode: on exit request leaves pause when everything is gone;
// otherwise runs the layout wait, the control or the exit wait.
/*TARGET 00252ad8*/
s32 alca_update_by_mode(void) asm("alca_update_by_mode");
s32 alca_update_by_mode(void) {
    s32 s = func_00287bc0();
    Tz__MenuBase__SaveMode();
    if (func_00287db0()) {
        if ((alca_layout && dk_obj2d_is_registered(alca_layout)) || dk_obj2d_is_registered(D_0035eea8)) return 0;
        MENU__pauseExit();
        return 1;
    }
    switch (s) {
    case 0: alca_next_lay_when_done(); break;
    case 1: case 2: case 3: Tz__ALCA__Control(); break;
    case 4: alca_exit_when_lay_done(); break;
    }
    return 0;
}
}  // namespace n00252ad8

// 00252ba8 (was src/anon/tiny_auto80_queue.cpp)
namespace n00252ba8 {
extern u32 alca_layout asm("alca_layout");
// set_global_byte1
extern "C" u32 func_0023f100(...) asm("func_0023f100");
void Tz__ALCA__SetNextLay(...) asm("Tz__ALCA__SetNextLay");
void Tz__ALCA__ChgMode(...) asm("Tz__ALCA__ChgMode");
void Tz__ALCA__SetMess(...) asm("Tz__ALCA__SetMess");
// ALCA menu: when the layout animation has finished, moves to the next layout, changes mode and sets the message.
/*TARGET 00252ba8*/
void alca_next_lay_when_done() asm("_Z23alca_next_lay_when_donev");
void alca_next_lay_when_done() {
    if (func_0023f100(alca_layout) == (u32)-1) {
        Tz__ALCA__SetNextLay();
        Tz__ALCA__ChgMode();
        Tz__ALCA__SetMess();
    }
}
}  // namespace n00252ba8

// 00252bf0 (was src/anon/tiny_auto80_queue.cpp)
namespace n00252bf0 {
extern u32 alca_layout asm("alca_layout");
// set_global_byte1
extern "C" u32 func_0023f100(...) asm("func_0023f100");
void func_00287da0(...) asm("_ZN2Tz8MenuBase7SetExitEv");
// ALCA menu: leaves the menu once the layout animation has finished.
/*TARGET 00252bf0*/
void alca_exit_when_lay_done() asm("_Z23alca_exit_when_lay_donev");
void alca_exit_when_lay_done() {
    if (func_0023f100(alca_layout) == (u32)-1) {
        func_00287da0();
    }
}
}  // namespace n00252bf0

// 00252c20 (was src/anon/batch_w81.cpp)
namespace n00252c20 {
// 0x00248828: definition moved into src/anon/unit_00247ff0.cpp

// --- 00252c20
extern u32 alca_layout asm("alca_layout");
extern u8* alca_table[] asm("alca_table");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 func_0023f100(u32) asm("func_0023f100");
s32 func_0023f0c0(u32) asm("func_0023f0c0");
void Tz__ALCA__SetNextLay(void) asm("Tz__ALCA__SetNextLay");
void Tz__ALCA__ChgMode(void) asm("Tz__ALCA__ChgMode");
void Tz__ALCA__SetMess(void) asm("Tz__ALCA__SetMess");
u8* func_00167f18(u32) asm("func_00167f18");
void func_00242618(u32, u32) asm("func_00242618");
void func_0023f108(u32) asm("func_0023f108");
// Small menu control: steps the layouts and messages, and moves to the next page when
// the confirm button is pressed on the loop animation.
/*TARGET 00252c20*/
void Tz__ALCA__Control(void) asm("Tz__ALCA__Control");
void Tz__ALCA__Control(void) {
    s32 n = func_00287bc0();
    s16 id = ((U250AlcaEntry*)alca_table[n - 1])->field_4;
    if (func_0023f100(alca_layout) == -1) {
        Tz__ALCA__SetNextLay();
        Tz__ALCA__ChgMode();
        Tz__ALCA__SetMess();
    }
    if (func_0023f0c0(alca_layout) != id) return;
    if (!(((U250Pad*)func_00167f18(0))->trig & 4)) return;
    func_00242618(2, 1);
    func_0023f108(alca_layout);
}
}  // namespace n00252c20

// 00252ce0 (was src/anon/batch_wcx.cpp)
namespace n00252ce0 {
extern u8* alca_layout asm("alca_layout");
extern s16 alca_lay_list_count asm("alca_lay_list_count");
extern s16* alca_lay_list asm("alca_lay_list");
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
s32 func_0023f100(u8*) asm("func_0023f100");
s32 func_0023f0c0(u8*) asm("func_0023f0c0");
void Tz__Layout__setNextNum(u8*, s32) asm("Tz__Layout__setNextNum");
// Alchemy (ALCA) menu: chains its layout to the next sequence from the layout list once
// the current one ends.
/*TARGET 00252ce0*/
void Tz__ALCA__SetNextLay(void) asm("Tz__ALCA__SetNextLay");
void Tz__ALCA__SetNextLay(void)
{
    dk_obj2d_is_registered(alca_layout);
    if (func_0023f100(alca_layout) != -1) return;
    s32 v = func_0023f0c0(alca_layout);
    s32 r = -1;
    for (s32 i = 0; i < alca_lay_list_count; i++) {
        if (v == alca_lay_list[i]) { r = alca_lay_list[i + 1]; break; }
    }
    if (r >= 0) Tz__Layout__setNextNum(alca_layout, r);
}
}  // namespace n00252ce0

// 00252d88 (was src/anon/batch_w89.cpp)
namespace n00252d88 {
extern void* alca_layout asm("alca_layout");
extern s16* alca_table[3] asm("alca_table");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_0023f0c0(void*) asm("func_0023f0c0");
s32 func_00287bc0(void) asm("func_00287bc0");
void func_00287bd0(s32, s32) asm("func_00287bd0");
// ALCA mode change: picks the menu mode from the current layout id (0, 4 for layout 1,
// or the entry whose layouts include it) and switches to it if different.
/*TARGET 00252d88*/
void Tz__ALCA__ChgMode(void) asm("Tz__ALCA__ChgMode");
void Tz__ALCA__ChgMode(void) {
    s32 idx = 0;
    dk_obj2d_is_registered(alca_layout);
    s32 v = func_0023f0c0(alca_layout);
    if (v != 0) {
        if (v == 1) idx = 4;
        else {
            idx = -1;
            for (s32 i = 0; i < 3; i++) {
                s16* p = alca_table[i];
                for (s32 j = 0; j < 3; j++) {
                    if (v == p[j]) { idx = i + 1; break; }
                }
                if (idx >= 0) break;
            }
        }
    }
    if (func_00287bc0() != idx) func_00287bd0(idx, 0);
}
}  // namespace n00252d88

// 00252e50 (was src/anon/batch_wcx2.cpp)
namespace n00252e50 {
extern u32 alca_layout asm("alca_layout");
extern s16 alca_lay_list_count asm("alca_lay_list_count");
extern s16* alca_lay_list asm("alca_lay_list");
extern u8* D_0035eea8 asm("D_0035eea8");
s16 func_0023f0c0(u32) asm("func_0023f0c0");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
struct Obj3;
void func_00138c10(Obj3*, s32) asm("func_00138c10");
void func_0028d980(u8*, s32, s32, s32, u32, s32, s32, s32, s32) asm("func_0028d980");
u32 func_0023aa98(u8*) asm("func_0023aa98");
u32 Tz__MenuUtil__GetAlignType(u32) asm("Tz__MenuUtil__GetAlignType");
// mod10_classify_012
s32 YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
// Sets the message text of the ALCA pause screen: gets the message string and its
// alignment and puts it into the text sequence.
/*TARGET 00252e50*/
void Tz__ALCA__SetMess(void) asm("Tz__ALCA__SetMess");
void Tz__ALCA__SetMess(void)
{
    s16 v = func_0023f0c0(alca_layout);
    s32 idx = -1;
    for (s32 i = 0; i < alca_lay_list_count; i++) {
        if (v == alca_lay_list[i]) {
            idx = i;
            break;
        }
    }
    if (idx == alca_lay_list_count - 2) {
        dk_obj2d_is_registered(D_0035eea8);
        func_00138c10((Obj3*)D_0035eea8, 15);
        ((DkSprite*)D_0035eea8)->sq_num = -1;
        return;
    }
    s32 code = idx >= alca_lay_list_count - 4 ? 4101 : 4100;
    if (!dk_obj2d_is_registered(D_0035eea8)) {
        func_0028d980(D_0035eea8, 30012, 0, 0, alca_layout, 13, 14, code, 0);
        u32 x = func_0023aa98(D_0035eea8 + 24);
        u8* o = D_0035eea8;
        ((DkSpriteMessage*)o)->align_type = Tz__MenuUtil__GetAlignType(x);
    } else if (dk_obj2d_is_registered(D_0035eea8)) {
        s32 r = YS__MESSAGE__Get(code);
        if ((s32)((DkSpriteMessage*)D_0035eea8)->text != r) ((DkSpriteMessage*)D_0035eea8)->text = r;
    }
}
}  // namespace n00252e50

// 00252f98 (was src/anon/tiny_auto80_queue.cpp)
namespace n00252f98 {
extern u32 D_0035eea8 asm("D_0035eea8");
u32 func_00287db0(...) asm("func_00287db0");
// 0x002251c8: definition moved into src/anon/unit_00224780.cpp

extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
// Pause thread menu: closes a layout part when the menu is active.
/*TARGET 00252f98*/
void func_00252f98() asm("_Z13func_00252f98v");
void func_00252f98() {
    if (func_00287db0() != 0) {
        if (dk_obj2d_is_registered(D_0035eea8) != 0) {
            u32 t7 = D_0035eea8;
            u32 t6 = *(u32*)t7;
            u32 t5 = ((u32*)t6)[5];  // vtable slot 5
            ((void(*)(u32))t5)(t7);
        }
    }
}
}  // namespace n00252f98

