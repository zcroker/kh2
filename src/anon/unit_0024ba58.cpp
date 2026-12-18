/*
 * System overview: two world-specific pause menus, HBTE and TTPT (Tz:: menu classes; probably
 *   Hollow Bastion and Twilight Town special menus, guessed from the prefixes).
 * What it does in the game: HBTE is a menu with a top page and a two-option select page; it moves
 *   the cursor, runs and closes its layouts, shows item info and help text, and shows "new" marks on
 *   top entries until they have been seen. TTPT is a smaller menu of the same kind.
 * Main functions: Tz__HBTE__Control/CtrlTop/CtrlSel (control per page), SetupSel, LoopAll,
 *   Draw/DrawSelector, CreateNewMark and hbte_mark_current_seen, hbte_push/pop_cursor_pos,
 *   Tz__TTPT__Init and its free function.
 * Globals: hbte_sel, hbte_top_sel, hbte_layout, hbte_item_info_layout, hbte_help_msg and the
 *   new-item mask.
 * Connections: the Tz layout, select list and message (help text) classes shared by the menus.
 */
// Linked unit 0x0024ba58-0x0024cda8.
#include "../common/types.h"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../harata/libdk/sprite.hpp"
#include "unit_00250fb8_structs.hpp"   // U250TaskInfo (func_00103eb0)

// 0024ba58 (was src/anon/batch_w271.cpp)
namespace n0024ba58 {
struct E_w271 { u8 a[8]; u8 b[8]; s8 c; u8 pad; u16 h; u8 rest[16]; };
extern void* hbte_sel asm("hbte_sel");
extern u32 hbte_layout asm("hbte_layout");
extern void* hbte_help_msg asm("hbte_help_msg");
extern E_w271 hbte_sel_options[] asm("hbte_sel_options");
void Tz__Select__SetItem(void*, s32, s32, s32, u32, u32, E_w271*, void*) asm("Tz__Select__SetItem");
u8* func_002891b8(void*, s32) asm("func_002891b8");
u32 func_0023aa78(void*) asm("func_0023aa78");
u32 func_0023aa98(void*) asm("func_0023aa98");
void Tz__Select__SetExOffset(void*, s32, u32, s32) asm("Tz__Select__SetExOffset");
u32 Tz__MenuUtil__GetAlignType(u32) asm("Tz__MenuUtil__GetAlignType");
// mod10_classify_012
u32 func_0028ddd8(u32) asm("func_0028ddd8");
void func_001395f8(u8*) asm("func_001395f8");
void Tz__Select__SetCurrent(void*, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void func_002b4388(void*, E_w271*, s32) asm("func_002b4388");
// Sets up the two-option select of the HBTE menu: adds both items with their messages
// and offsets, sets text alignment and font, puts the cursor on the selected one and
// shows its help text.
/*TARGET 0024ba58*/
void Tz__HBTE__SetupSel(void) asm("Tz__HBTE__SetupSel");
void Tz__HBTE__SetupSel(void) {
    s32 sel = 0;
    s32 i;
    for (i = 0; i < 2; i++) {
        if (hbte_sel_options[i].c) sel = i;
        Tz__Select__SetItem(hbte_sel, i, 0, 0, hbte_layout, hbte_sel_options[i].h, &hbte_sel_options[i], hbte_sel_options[i].b);
        u8* v = func_002891b8(hbte_sel, i);
        Tz__Select__SetExOffset(hbte_sel, i, func_0023aa78(v + 24), 0);
        u32 s = func_0023aa98(v + 24);
        ((DkSpriteMessage*)v)->align_type = Tz__MenuUtil__GetAlignType(s);
        ((DkSpriteMessage*)v)->font_type = func_0028ddd8(s);
        func_001395f8(v);
    }
    Tz__Select__SetCurrent(hbte_sel, sel, 1, 0, 2);
    func_002b4388(hbte_help_msg, &hbte_sel_options[sel], 0);
}
}  // namespace n0024ba58

// 0024bbb0 (was src/anon/batch_w87.cpp)
namespace n0024bbb0 {
s32 func_002891e8(void*) asm("func_002891e8");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
// 0x00247c20: definition moved into src/anon/unit_00242478.cpp

// ---- 0x24bbb0 ----
extern void* hbte_layout asm("hbte_layout");
extern void* hbte_top_sel asm("hbte_top_sel");
extern void* hbte_item_info_layout asm("hbte_item_info_layout");
extern void* D_0035edb4 asm("D_0035edb4");
struct E6 { s16 a, b, c; };
extern E6 D_00371ff0[] asm("D_00371ff0");
s32 func_0023f0c0(void*) asm("func_0023f0c0");
void func_0023f070(void*, s32, s32) asm("func_0023f070");
s32 func_0028acc8(void*) asm("func_0028acc8");
void func_0028ab20(void*) asm("func_0028ab20");
// Starts the loop animation of every visible part of the HBTE menu (layout, select list,
// item info, other windows) unless it is already looping.
/*TARGET 0024bbb0*/
void Tz__HBTE__LoopAll(void) asm("Tz__HBTE__LoopAll");
void Tz__HBTE__LoopAll(void) {
    if (dk_obj2d_is_registered(hbte_layout)) {
        if (func_0023f0c0(hbte_layout) != 32) func_0023f070(hbte_layout, 32, -1);
    }
    if (func_0028acc8(hbte_top_sel)) {
        func_0028ab20(hbte_top_sel);
        s32 k = func_002891e8(hbte_top_sel);
        if (dk_obj2d_is_registered(hbte_item_info_layout)) {
            if (func_0023f0c0(hbte_item_info_layout) != D_00371ff0[k].c) func_0023f070(hbte_item_info_layout, D_00371ff0[k].c, -1);
        }
    }
    if (dk_obj2d_is_registered(D_0035edb4)) {
        if (func_0023f0c0(D_0035edb4) != 35) func_0023f070(D_0035edb4, 35, -1);
    }
}
}  // namespace n0024bbb0

// 0024bcb8 (was src/anon/batch_w82.cpp)
namespace n0024bcb8 {
struct VObj82 { struct VT { void* f[8]; }* vt; };
extern VObj82* hbte_layout asm("hbte_layout");
extern VObj82* hbte_item_info_layout asm("hbte_item_info_layout");
extern VObj82* D_0035edb4 asm("D_0035edb4");
extern u8* hbte_top_sel asm("hbte_top_sel");
extern u8* hbte_sel asm("hbte_sel");
static inline void VCall5_82(VObj82* o) { ((void (*)(VObj82*))o->vt->f[5])(o); }
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_0028acc8(u8*) asm("func_0028acc8");
void func_0028abe0(u8*) asm("func_0028abe0");
void hbte_leave_new_marks(void) asm("hbte_leave_new_marks");
void func_0028ce38(void) asm("func_0028ce38");
// HBTE menu: closes all its layouts and selection lists.
/*TARGET 0024bcb8*/
void hbte_leave_all(void) asm("hbte_leave_all");
void hbte_leave_all(void)
{
    if (dk_obj2d_is_registered(hbte_layout)) VCall5_82(hbte_layout);
    if (dk_obj2d_is_registered(hbte_item_info_layout)) VCall5_82(hbte_item_info_layout);
    if (dk_obj2d_is_registered(D_0035edb4)) VCall5_82(D_0035edb4);
    if (func_0028acc8(hbte_top_sel)) func_0028abe0(hbte_top_sel);
    if (func_0028acc8(hbte_sel)) func_0028abe0(hbte_sel);
    hbte_leave_new_marks();
    func_0028ce38();
}
}  // namespace n0024bcb8

// 0024bd80 (was unwritten gap: pause callback)
namespace n0024bd80 {
extern u8 D_0035edc4 asm("D_0035edc4");
void func_0024bd80(void) asm("func_0024bd80");
void func_0024bd80(void) { D_0035edc4 = 0; }
}  // namespace n0024bd80

// 0024bd90 (was src/anon/batch_w76.cpp)
namespace n0024bd90 {
s32 func_00287bc0(void) asm("func_00287bc0");
void Tz__MenuBase__SaveMode(void) asm("Tz__MenuBase__SaveMode");
// copy_globals_3words
s32 func_00287db0(void) asm("func_00287db0");
s32 func_0028acc8(u32) asm("func_0028acc8");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void MENU__pauseExit(void) asm("MENU__pauseExit");
void Tz__HBTE__CtrlTop(void) asm("Tz__HBTE__CtrlTop");
void Tz__HBTE__CtrlSel(void) asm("Tz__HBTE__CtrlSel");
extern u32 hbte_top_sel asm("hbte_top_sel");
extern u32 hbte_sel asm("hbte_sel");
extern void* hbte_layout asm("hbte_layout");
extern void* D_0035edb4 asm("D_0035edb4");
extern void* hbte_item_info_layout asm("hbte_item_info_layout");
// HBTE pause menu control: runs the top or select page by mode; when closing, waits
// until all its parts are gone, then leaves the pause menu and returns 1.
/*TARGET 0024bd90*/
s32 Tz__HBTE__Control(void) asm("Tz__HBTE__Control");
s32 Tz__HBTE__Control(void)
{
    s32 mode = func_00287bc0();
    Tz__MenuBase__SaveMode();  // copy_globals_3words
    if (func_00287db0()) {
        if (func_0028acc8(hbte_top_sel) || func_0028acc8(hbte_sel) || dk_obj2d_is_registered(hbte_layout)
            || dk_obj2d_is_registered(D_0035edb4) || dk_obj2d_is_registered(hbte_item_info_layout))
            return 0;
        MENU__pauseExit();
        return 1;
    } else {
        switch (mode) {
        case 0: Tz__HBTE__CtrlTop(); break;
        case 1: Tz__HBTE__CtrlSel(); break;
        }
    }
    return 0;
}
}  // namespace n0024bd90

// 0024be68 (was src/anon/batch_wcx2.cpp)
// shared by the functions below (was copied into each namespace)
struct VecD;
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));

namespace n0024be68 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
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
extern u32 hbte_top_sel asm("hbte_top_sel");
// --------------------
extern u8 D_0035edc4 asm("D_0035edc4");
s32 func_00287cd0() asm("func_00287cd0");
s32 func_00289380_x8759(s32) asm("select_update_input");
s32 func_00289310_x8760(s32) asm("func_00289310");
s32 func_0028ae28_x8761(s32, s32) asm("func_0028ae28");
void func_002426a0(s32) asm("func_002426a0");
void Tz__HBTE__LoopAll() asm("Tz__HBTE__LoopAll");
void Tz__HBTE__SetupSel() asm("Tz__HBTE__SetupSel");
void func_00287c90(s32) asm("func_00287c90");
void Tz__HBTE__CreateNewMark() asm("Tz__HBTE__CreateNewMark");
void func_00287df0_x8767(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
void func_00287da0() asm("func_00287da0");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_00287cc0(s32) asm("func_00287cc0");
// Top-level control of the HBTE menu: handles the cursor and selection, runs all its
// parts and creates the new marks.
/*TARGET 0024be68*/
void Tz__HBTE__CtrlTop() asm("Tz__HBTE__CtrlTop");
void Tz__HBTE__CtrlTop() {
    s32 a = func_00287cd0();
    s32 r = func_00289380_x8759(hbte_top_sel);
    if (D_0035edc4) return;
    if (r != -1 || func_00289310_x8760(hbte_top_sel)) {
        if (!func_0028ae28_x8761(hbte_top_sel, 0)) {
            func_002426a0(0);
            Tz__HBTE__LoopAll();
        }
    }
    if (!a && func_0028ae28_x8761(hbte_top_sel, 0)) {
        func_00287c90(1);
        Tz__HBTE__CreateNewMark();
    }
    func_00287df0_x8767(r, func_00289310_x8760(hbte_top_sel), 1, 0, 1);
    switch (r) {
    case -3: case -1:
        break;
    case -4: case -2:
        func_00287da0();
        break;
    case 0: case 1: case 2:
        Tz__HBTE__SetupSel();
        func_00287bd0(1, 0);
        func_00287cc0(0);
        break;
    }
}
}  // namespace n0024be68

// .rodata words read by other code (retail bytes, in place)
namespace r00371fc8 {
extern const u32 R_00371fc8[2] asm("D_00371fc8") __attribute__((aligned(4))) = { 0x3d003c, 0x3e };
}  // namespace r00371fc8

// 0024bfb8 (was src/anon/batch_wcx2.cpp)
namespace n0024bfb8 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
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
// 0x002a5a90: definition moved into src/anon/unit_002a5a90.cpp

// --------------------
struct E24bfb8 { u8 b[36]; };
extern s32 D_0035edac_24b asm("hbte_sel");
extern s32 D_0035eda8_24b asm("hbte_top_sel");
extern s32 D_0035edc0_24b asm("hbte_help_msg");
extern E24bfb8 D_00372030[] asm("D_00372030");
extern s16 D_00371fc8[] asm("D_00371fc8");
s32 func_00287cd0() asm("func_00287cd0");
s32 func_00289380_x10206(s32) asm("select_update_input");
s32 func_0028acc8_x10207(s32) asm("func_0028acc8");
s32 func_00289310_x10208(s32) asm("func_00289310");
void func_0028abe0_x10209(s32) asm("func_0028abe0");
s32 func_002891e8_x10210(s32) asm("func_002891e8");
void func_002b4388_x10212(s32, void*, s32) asm("func_002b4388");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_00287cc0(s32) asm("func_00287cc0");
s32 func_0028ae28_x10215(s32, s32) asm("func_0028ae28");
void func_0028ab20_x10216(s32) asm("func_0028ab20");
void func_00287c90(s32) asm("func_00287c90");
void func_00287df0_x10218(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
void func_0028aa40(s32) asm("func_0028aa40");
void func_00287b08(s32) asm("func_00287b08");
void func_00287da0() asm("func_00287da0");
// Control step of the HBTE world pause menu: moves the cursor, handles choosing an entry
// or leaving.
/*TARGET 0024bfb8*/
void Tz__HBTE__CtrlSel() asm("Tz__HBTE__CtrlSel");
void Tz__HBTE__CtrlSel() {
    s32 a = func_00287cd0();
    s32 r = func_00289380_x10206(D_0035edac_24b);
    if (a == 2) {
        if (func_0028acc8_x10207(D_0035edac_24b)) {
            if (r != -1 || func_00289310_x10208(D_0035edac_24b)) func_0028abe0_x10209(D_0035edac_24b);
            return;
        }
        func_002b4388_x10212(D_0035edc0_24b, &D_00372030[func_002891e8_x10210(D_0035eda8_24b)], 0);
        func_00287bd0(0, 0);
        func_00287cc0(1);
        return;
    }
    if (r != -1 || func_00289310_x10208(D_0035edac_24b)) {
        if (!func_0028ae28_x10215(D_0035edac_24b, 0)) func_0028ab20_x10216(D_0035edac_24b);
    }
    if (!a && func_0028ae28_x10215(D_0035edac_24b, 0)) func_00287c90(1);
    func_00287df0_x10218(r, func_00289310_x10208(D_0035edac_24b), 0, 0, 1);
    switch (r) {
    case -2: case 1:
        func_0028aa40(D_0035edac_24b);
        func_00287c90(1);
        break;
    case 0:
        func_00287b08(D_00371fc8[func_002891e8_x10210(D_0035eda8_24b)]);
        func_00287da0();
        break;
    case -4: case -3: case -1:
        break;
    }
}
}  // namespace n0024bfb8

// 0024c1a8 (was src/anon/batch_w1579_g.cpp)
namespace n0024c1a8 {
struct Tc1a8 { s16 a; s16 b; s16 c; };
extern Tc1a8 D_00371ff0[] asm("D_00371ff0");
extern s32 hbte_top_sel asm("hbte_top_sel");
extern s32 hbte_sel asm("hbte_sel");
extern s32 hbte_layout asm("hbte_layout");
extern s32 D_0035edb4 asm("D_0035edb4");
extern s32 hbte_item_info_layout asm("hbte_item_info_layout");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 func_00287db0(void) asm("func_00287db0");
s32 func_002887c8(void) asm("func_002887c8");
void func_0028dae0(s32, s32) asm("func_0028dae0");
s32 func_0028acc8(s32) asm("func_0028acc8");
s32 func_0028acb8(s32) asm("func_0028acb8");
void func_0028aa40(s32) asm("func_0028aa40");
s32 dk_obj2d_is_registered(s32) asm("dk_obj2d_is_registered");
s32 func_002891e8(s32) asm("func_002891e8");
void func_0028ce38(void) asm("func_0028ce38");
void hbte_leave_new_marks(void) asm("hbte_leave_new_marks");
void hbte_clear_select_items(void) asm("hbte_clear_select_items");
s32 Tz__MenuCursor__isExist(s32) asm("Tz__MenuCursor__isExist");
void Tz__MenuCursor__Create(s32, s32, s32, s32, s32, s32) asm("Tz__MenuCursor__Create");
s32 func_002891d0(s32) asm("func_002891d0");
void Tz__MenuCursor__SetParent(s32, s32) asm("Tz__MenuCursor__SetParent");
void record408_alloc_init(s32) asm("record408_alloc_init");
s32 func_00287c50(void) asm("func_00287c50");
void Tz__MenuCursor__SetType(s32, s32) asm("Tz__MenuCursor__SetType");
void Tz__HBTE__DrawSelector(s32, s32, s32) asm("Tz__HBTE__DrawSelector");
struct NoTailc1a8 { ~NoTailc1a8() {} };
// Draws the HBTE menu: its layout, list and cursor, and removes the new marks once seen.
/*TARGET 0024c1a8*/
void Tz__HBTE__Draw(void) asm("Tz__HBTE__Draw");
void Tz__HBTE__Draw(void) {
    NoTailc1a8 nt;
    s32 mode = func_00287bc0();
    s32 sub = func_00287cd0();
    if (func_00287db0() != 0) {
        if (func_002887c8() == 0) {
            func_0028dae0(hbte_layout, 31);
            if (func_0028acc8(hbte_top_sel) != 0 && dk_obj2d_is_registered(hbte_item_info_layout) != 0) {
                s32 i = func_002891e8(hbte_top_sel);
                func_0028dae0(hbte_item_info_layout, D_00371ff0[i].b);
            }
            func_0028dae0(D_0035edb4, 34);
            if (func_0028acc8(hbte_top_sel) != 0 && func_0028acb8(hbte_top_sel) == 0) {
                func_0028aa40(hbte_top_sel);
            }
            if (func_0028acc8(hbte_sel) != 0 && func_0028acb8(hbte_sel) == 0) {
                func_0028aa40(hbte_sel);
            }
        }
        hbte_leave_new_marks();
        func_0028ce38();
    }
    hbte_clear_select_items();
    if (func_00287db0() == 0) {
        s32 obj = mode == 0 ? hbte_top_sel : hbte_sel;
        s32 side = mode != 0;
        if (func_0028acc8(obj) != 0 && sub == 1) {
            if (Tz__MenuCursor__isExist(side) == 0) {
                Tz__MenuCursor__Create(side, 0, 0, hbte_layout, 15, 14);
                Tz__MenuCursor__SetParent(side, func_002891d0(obj));
                if (side != 0 && Tz__MenuCursor__isExist(0) == 0) {
                    Tz__MenuCursor__Create(0, 0, 0, hbte_layout, 15, 14);
                    Tz__MenuCursor__SetParent(0, func_002891d0(hbte_top_sel));
                    Tz__MenuCursor__SetType(0, 1);
                }
            }
        } else if (sub == 2 && Tz__MenuCursor__isExist(side) != 0) {
            record408_alloc_init(side);
        }
        if (func_00287c50() != 0 && Tz__MenuCursor__isExist(0) != 0) {
            Tz__MenuCursor__SetType(0, side);
        }
        Tz__HBTE__DrawSelector(obj, mode, side);
    }
}
}  // namespace n0024c1a8

// 0024c420 (was src/anon/batch_w268.cpp)
namespace n0024c420 {
extern s32 func_00287cd0(void*) asm("func_00287cd0");
extern s32 func_00289310(void*) asm("func_00289310");
extern s32 func_002891e8(void*) asm("func_002891e8");
extern void func_002890e0(void*, s32, s32, s32, s32) asm("func_002890e0");
extern void Tz__Select__SetSeqNum(void*, s32, s32, s32, s32, s32, s32) asm("Tz__Select__SetSeqNum");
extern void func_0023f070(void*, s32, s32) asm("func_0023f070");
extern void hbte_mark_current_seen(void) asm("hbte_mark_current_seen");
extern s32 Tz__MenuCursor__isExist(s32) asm("Tz__MenuCursor__isExist");
extern s32 func_002891d0(void*) asm("func_002891d0");
extern void Tz__MenuCursor__SetParent(s32, s32) asm("Tz__MenuCursor__SetParent");
// record408_set_and_refresh
extern void func_002b4388(void*, void*, s32) asm("func_002b4388");
struct W268E6 { s16 a, b, c; };
struct W268E36 { u8 d[36]; };
extern W268E6 D_00371ff0[] asm("D_00371ff0");
extern void* hbte_item_info_layout asm("hbte_item_info_layout");
extern void* hbte_help_msg asm("hbte_help_msg");
extern W268E36 D_00372030[] asm("D_00372030");
extern W268E36 hbte_sel_options[] asm("hbte_sel_options");
// HBTE menu selector draw: when the cursor moves, redraws the highlight, updates the
// item info and seen mark, moves the cursor and shows the help text.
/*TARGET 0024c420*/
void Tz__HBTE__DrawSelector(void* a0, s32 a1, s32 a2) asm("Tz__HBTE__DrawSelector");
void Tz__HBTE__DrawSelector(void* a0, s32 a1, s32 a2)
{
    s32 cur;
    if (func_00287cd0(a0) != 1) return;
    if (func_00289310(a0) == 0) return;
    cur = func_002891e8(a0);
    func_002890e0(a0, 1, 2, 0, -1);
    Tz__Select__SetSeqNum(a0, cur, 1, 1, 2, 0, -1);
    if (a1 == 0) {
        func_0023f070(hbte_item_info_layout, D_00371ff0[cur].c, -1);
        hbte_mark_current_seen();
    }
    if (Tz__MenuCursor__isExist(a2)) Tz__MenuCursor__SetParent(a2, func_002891d0(a0));
    func_002b4388(hbte_help_msg, a1 == 0 ? &D_00372030[cur] : &hbte_sel_options[cur], 0);
}
}  // namespace n0024c420

// 0024c568 (was src/anon/batch_w68.cpp)
namespace n0024c568 {
/* ---- 0024c568 ---- */
extern void* hbte_top_sel asm("hbte_top_sel");
extern void* hbte_sel asm("hbte_sel");
s32 func_002892f8(void*) asm("func_002892f8");
s32 func_0028acc8(void*) asm("func_0028acc8");
void select_clear_items(void*) asm("select_clear_items");
// HBTE menu: clears the items of both selection lists when they are not running.
/*TARGET 0024c568*/
void hbte_clear_select_items(void) asm("hbte_clear_select_items");
void hbte_clear_select_items(void) {
    if (hbte_top_sel) {
        s32 r = func_002892f8(hbte_top_sel);
        if (!func_0028acc8(hbte_top_sel) && r) select_clear_items(hbte_top_sel);
    }
    if (hbte_sel) {
        s32 r = func_002892f8(hbte_sel);
        if (!func_0028acc8(hbte_sel) && r) select_clear_items(hbte_sel);
    }
}
}  // namespace n0024c568

// 0024c618 (was src/anon/tiny_auto80_queue.cpp)
namespace n0024c618 {
extern u32 hbte_top_sel asm("hbte_top_sel");
void save_stack_push(...) asm("save_stack_push");
u32 global_flag_nonzero(...) asm("global_flag_nonzero");
u32 func_002891e8(...) asm("func_002891e8");
// Pushes the menu cursor position onto the save stack.
/*TARGET 0024c618*/
void hbte_push_cursor_pos() asm("_Z20hbte_push_cursor_posv");
void hbte_push_cursor_pos() {
    global_flag_nonzero();  // global_flag_nonzero
    u32 cursorPos = func_002891e8(hbte_top_sel);
    save_stack_push(&cursorPos, 4);
}
}  // namespace n0024c618

// 0024c650 (was src/anon/tiny_auto80_queue.cpp)
namespace n0024c650 {
extern u32 hbte_top_sel asm("hbte_top_sel");
void save_stack_pop(...) asm("save_stack_pop");
u32 global_flag_nonzero(...) asm("global_flag_nonzero");
void Tz__Select__SetCurrent(...) asm("Tz__Select__SetCurrent");
// Restores the saved cursor position of a list from the save stack, if one was pushed.
/*TARGET 0024c650*/
void hbte_pop_cursor_pos() asm("_Z19hbte_pop_cursor_posv");
void hbte_pop_cursor_pos() {
    u32 sp0;
    if (global_flag_nonzero() != 0) {  // global_flag_nonzero
        save_stack_pop(&sp0);
        Tz__Select__SetCurrent(hbte_top_sel, sp0, 0, (u32)-1, (u32)-1);
        global_flag_nonzero();  // global_flag_nonzero
    }
}
}  // namespace n0024c650

// 0024c6a0 (was src/anon/batch_wcx2.cpp)
namespace n0024c6a0 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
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
// 0x00244c30: definition moved into src/anon/unit_00242478.cpp

extern s8 hbte_new_mark_bits asm("hbte_new_mark_bits");
extern u8* hbte_new_marks asm("hbte_new_marks");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern u32 hbte_top_sel asm("hbte_top_sel");
extern u32 hbte_layout asm("hbte_layout");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_0028afa8(u32) asm("func_0028afa8");
u8* func_002891b8(u32, s32) asm("func_002891b8");
void func_0028d8c0_111552(u8*, s32, s32, s32, u32, s32, s32, s32) asm("func_0028d8c0");
void func_0028dcc0_111552(u8*, u8*) asm("func_0028dcc0");
void func_00139648(u8*) asm("func_00139648");
u32 func_0023aa18(u8*) asm("func_0023aa18");
u32 func_0023aa38(u8*) asm("func_0023aa38");
void func_00138c68(u8*, u32, u32) asm("func_00138c68");
void hbte_mark_current_seen(void) asm("hbte_mark_current_seen");
// HBTE pause menu "new" marks: for each top menu entry whose bit is set in the new-item
// mask, creates a mark sprite (sequence 38) attached to the entry, then marks the
// current page as seen. Skipped if already made or nothing is new.
/*TARGET 0024c6a0*/
void Tz__HBTE__CreateNewMark(void) asm("Tz__HBTE__CreateNewMark");
void Tz__HBTE__CreateNewMark(void)
{
    if (!hbte_new_mark_bits) return;
    if (dk_obj2d_is_registered(hbte_new_marks)) return;
    s32 id = tz_menu_priority + 1;
    s32 n = func_0028afa8(hbte_top_sel);
    for (s32 i = 0; i < n; i++) {
        u8* o = func_002891b8(hbte_top_sel, i);
        u8* a = o + 24;
        if ((u8)((hbte_new_mark_bits >> i) & 1)) {
            func_0028d8c0_111552(hbte_new_marks + i * 408, id, 0, 0, hbte_layout, 38, -1, 0);
            func_0028dcc0_111552(hbte_new_marks + i * 408, o);
            func_00139648(hbte_new_marks + i * 408);
            u32 x = func_0023aa18(a);
            func_00138c68(hbte_new_marks + i * 408, x, func_0023aa38(a));
        }
    }
    hbte_mark_current_seen();
}
}  // namespace n0024c6a0

// 0024c828 (was src/anon/batch_w45.cpp)
namespace n0024c828 {
typedef void (*VFn)(u8*);
s32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
extern u8* hbte_new_marks asm("hbte_new_marks");
/*TARGET 0024c828*/
// 0x00243230: definition moved into src/anon/unit_00242478.cpp

void hbte_leave_new_marks(void) asm("hbte_leave_new_marks");
// 0x00243230: definition moved into src/anon/unit_00242478.cpp

void hbte_leave_new_marks(void) {
    u32 off = 0;
    for (s32 i = 2; i >= 0; i--) {
        if (dk_obj2d_is_registered(hbte_new_marks + off)) {
            u8* o = (u8*)(off + (u32)hbte_new_marks);
            (*(VFn*)(*(u8**)o + 20))(o);
        }
        off += 408;
    }
}
}  // namespace n0024c828

// 0024c898 (was src/anon/batch_wcx.cpp)
namespace n0024c898 {
extern u8* hbte_top_sel asm("hbte_top_sel");
extern s8 hbte_new_mark_bits asm("hbte_new_mark_bits");
extern u8* hbte_new_marks asm("hbte_new_marks");
s32 func_002891e8(u8*) asm("func_002891e8");
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
void func_00138c10(u8*, s32) asm("func_00138c10");
void Tz__SubMenu__SetNew(s32, s32) asm("Tz__SubMenu__SetNew");
// HBTE menu: marks the selected entry as seen, changes its "new" mark animation and
// clears the sub menu's new flag.
/*TARGET 0024c898*/
void hbte_mark_current_seen(void) asm("hbte_mark_current_seen");
void hbte_mark_current_seen(void)
{
    s32 i = func_002891e8(hbte_top_sel);
    if (!((hbte_new_mark_bits >> i) & 1)) return;
    if (dk_obj2d_is_registered(hbte_new_marks + i * 408)) {
        u8* o = hbte_new_marks + i * 408;
        if (((DkSprite*)o)->anim != 37) func_00138c10(o, 37);
    }
    Tz__SubMenu__SetNew(7, i);
}
}  // namespace n0024c898

// 0024c950 (was src/anon/batch_w3714_nsa.cpp)
namespace n0024c950 {
struct Alloc;
struct AllocVt { u8* (*alloc)(Alloc*, u32, void*); };
struct Alloc { AllocVt* vt; };
struct HeapHolder { u8 pad[0x14]; Alloc* heap; };
extern Alloc* menu_allocator asm("menu_allocator");
extern HeapHolder* dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 D_0032bae1 asm("D_0032bae1");
extern u32 dk_sprite_message_vtable asm("dk_sprite_message_vtable");
extern u32 dk_sprite_vtable asm("dk_sprite_vtable");
extern u32 dk_obj2d_vtable asm("dk_obj2d_vtable");
extern u32 D_0024cda8 asm("D_0024cda8");
extern u32 ttpt_top_sel asm("ttpt_top_sel");
extern u32 ttpt_sel asm("ttpt_sel");
extern s32 ttpt_layout asm("ttpt_layout");
extern s32 D_0035edd8 asm("D_0035edd8");
extern s32 ttpt_item_info_layout asm("ttpt_item_info_layout");
extern u8* D_0035ede0 asm("D_0035ede0");
extern u8* ttpt_score_msg asm("ttpt_score_msg");
extern s32 D_0035edf4 asm("D_0035edf4");
extern u32 D_0035edf8 asm("D_0035edf8");
s32 ttpt_get_item_count(void) asm("ttpt_get_item_count");
void func_00287b18(s32, s32) asm("func_00287b18");
u32 Tz__Select__Alloc(s32) asm("Tz__Select__Alloc");
void select_init_with_tables(u32, s32, s32) asm("select_init_with_tables");
void func_00288f48(u32, s32, s32, s32, s32) asm("func_00288f48");
void Tz__SmHelpMsg__SmHelpMsg(u8*) asm("Tz__SmHelpMsg__SmHelpMsg");
void func_00239700(u8*) asm("func_00239700");
void func_0031a838(u8*) asm("func_0031a838");
u32 func_00103570(void) asm("func_00103570");
u32 func_001063f0(s32, u32) asm("func_001063f0");
void memset(u32, s32, s32) asm("memset");
void Tz__MenuCursor__SetPri(s32, s32) asm("Tz__MenuCursor__SetPri");
u8* func_00103eb0(void) asm("func_00103eb0");
void TASK_MANAGER__create_thread(u32, s32, s32, u32*, s32) asm("TASK_MANAGER__create_thread");
extern u8* ttpt_help_msg asm("ttpt_help_msg");
extern u8 D_0035edf0 asm("D_0035edf0");
extern u8* ttpt_new_marks asm("ttpt_new_marks");
extern u8 ttpt_new_mark_bits asm("ttpt_new_mark_bits");
// Initialises the TTPT menu: counts its items, allocates the selection list and help
// text object, creates the task and clears the work area.
/*TARGET 0024c950*/
void Tz__TTPT__Init(void) asm("Tz__TTPT__Init");
void Tz__TTPT__Init(void) {
    u8** fe = &ttpt_help_msg;
    u8** fa = &ttpt_new_marks;
    D_0035edf4 = D_0032bae1 != 6;
    s32 n = ttpt_get_item_count();
        func_00287b18(n, 3);
    u32 a = Tz__Select__Alloc(56);
    select_init_with_tables(a, n, 1);
    ttpt_top_sel = a;
    u32 b = Tz__Select__Alloc(56);
    select_init_with_tables(b, 2, 0);
    ttpt_sel = b;
    func_00288f48(b, 64, 128, 0, 0);
    ttpt_layout = 0;
    D_0035edd8 = 0;
    ttpt_item_info_layout = 0;
    u8* c = menu_allocator->vt->alloc(menu_allocator, 12, __builtin_return_address(0));
    Tz__SmHelpMsg__SmHelpMsg(c);
    *fe = c;
    D_0035edf0 = 0;
    Alloc* h = dk_obj2d_heap->heap;
    u8* p = h->vt->alloc(h, 436, 0);
    ((DkSprite*)p)->flags = 0;
    *(u32**)p = &dk_sprite_vtable;
    func_00239700(p + 0x18);
    ((DkSpriteMessage*)p)->text = 0;
    *(u32**)p = &dk_sprite_message_vtable;
    D_0035ede0 = p;
    Alloc* h2 = dk_obj2d_heap->heap;
    u8* q = h2->vt->alloc(h2, 436, 0);
    *(u32**)q = &dk_obj2d_vtable;
    func_0031a838(q + 0xc);
    *(u32**)q = &dk_sprite_vtable;
    func_00239700(q + 0x18);
    *(u32**)q = &dk_sprite_message_vtable;
    ((DkSpriteMessage*)q)->text = 0;
    ttpt_score_msg = q;
    u32 w = func_001063f0(32, func_00103570());
    D_0035edf8 = w;
    memset(w, 0, 32);
    Alloc* h3 = dk_obj2d_heap->heap;
    s32 i = n - 1;
    u8* r = h3->vt->alloc(h3, n * 408 + 4, (void*)(i + 1 - n));  // zero folded after CSE: a2 is set late in sched1, so t7 is reused
    u8* arr = r + 4;
    *(s32*)r = n;
    u8* e = arr;
    if (n != 0) {
        do {
            ((DkSprite*)e)->flags = 0;
            *(u32**)e = &dk_sprite_vtable;
            func_00239700(e + 0x18);
            i--;
            e += 408;
        } while (i != -1);
    }
    *fa = arr;
    ttpt_new_mark_bits = 0;
    Tz__MenuCursor__SetPri(30026, -1);
    TASK_MANAGER__create_thread(((U250TaskInfo*)func_00103eb0())->heap, 0, 2000, &D_0024cda8, 4096);
}
}  // namespace n0024c950

// 0024cbd8 (was unwritten gap: menu globals cleanup, like 0x243500)
namespace n0024cbd8 {
struct AV { void* a; void (*free)(void*, void*); };
struct AO { AV* vt; };
struct AH { u8 pad[20]; AO* a; };
extern AH* dk_obj2d_heap asm("dk_obj2d_heap");
struct El2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual ~El2();
    u8 pad[404];
    static void operator delete[](void* p) { dk_obj2d_heap->a->vt->free(dk_obj2d_heap->a, p); }
};
struct DV { void* a[4]; void (*del)(void*); };
struct DO { DV* vt; };
extern void* ttpt_top_sel asm("ttpt_top_sel");
extern void* ttpt_sel asm("ttpt_sel");
extern void* ttpt_help_msg asm("ttpt_help_msg");
extern void* D_0035edf8 asm("D_0035edf8");
extern DO* ttpt_layout asm("ttpt_layout");
extern DO* D_0035edd8 asm("D_0035edd8");
extern DO* ttpt_item_info_layout asm("ttpt_item_info_layout");
extern DO* D_0035ede0 asm("D_0035ede0");
extern DO* ttpt_score_msg asm("ttpt_score_msg");
extern El2* ttpt_new_marks asm("ttpt_new_marks");
extern AO* menu_allocator asm("menu_allocator");
void func_00288b00(void*) asm("func_00288b00");
void Tz__Select__Free(void*) asm("Tz__Select__Free");
void Tz__SmHelpMsg__dtor(void*) asm("Tz__SmHelpMsg__dtor");
void func_00106450(void*) asm("func_00106450");
// Frees the TTPT menu: its select lists, layouts, help message and other message
// objects.
void func_0024cbd8(void) asm("func_0024cbd8");
void func_0024cbd8(void) {
    void* p;
    if ((p = ttpt_top_sel) != 0) { func_00288b00(p); Tz__Select__Free(p); ttpt_top_sel = 0; }
    if ((p = ttpt_sel) != 0) { func_00288b00(p); Tz__Select__Free(p); ttpt_sel = 0; }
    if (ttpt_layout) { ttpt_layout->vt->del(ttpt_layout); ttpt_layout = 0; }
    if (D_0035edd8) { D_0035edd8->vt->del(D_0035edd8); D_0035edd8 = 0; }
    if (ttpt_item_info_layout) { ttpt_item_info_layout->vt->del(ttpt_item_info_layout); ttpt_item_info_layout = 0; }
    if ((p = ttpt_help_msg) != 0) { Tz__SmHelpMsg__dtor(p); menu_allocator->vt->free(menu_allocator, p); ttpt_help_msg = 0; }
    if (D_0035ede0) { D_0035ede0->vt->del(D_0035ede0); D_0035ede0 = 0; }
    if (ttpt_score_msg) { ttpt_score_msg->vt->del(ttpt_score_msg); ttpt_score_msg = 0; }
    if (D_0035edf8) { func_00106450(D_0035edf8); D_0035edf8 = 0; }
    if (ttpt_new_marks) {
        delete[] ttpt_new_marks;
        ttpt_new_marks = 0;
    }
}
}  // namespace n0024cbd8

