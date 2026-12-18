/*
 * System overview: two world-specific pause menus, LMMU and CANA (Tz:: menu classes; the comments
 *   link LMMU to Atlantica, probably the song/learn menu there).
 * What it does in the game: LMMU has a top page and a two-option select page; it moves the cursor,
 *   runs and closes its layouts, shows item info and help text, and shows "new" marks on top entries
 *   until seen. CANA is a smaller pause menu of the same kind (init and free only here).
 * Main functions: Tz__LMMU__Control/CtrlTop and lmmu_ctrl_sel, SetupSel, LoopAll, Draw,
 *   CreateNewMark and lmmu_mark_current_seen, lmmu_leave_all; Tz__CANA__Init and its free function.
 * Globals: lmmu_sel, lmmu_top_sel, lmmu_layout, lmmu_item_info_layout, lmmu_help_msg.
 * Connections: built the same way as the HBTE/TTPT menus (unit_0024ba58.cpp) on the Tz layout,
 *   select list and message classes.
 */
// Linked unit 0x0024fbd0-0x00250fb8 (one namespace per old matched source; class methods in their own namespace).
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

// 0024fbd0 (was src/anon/batch_wcx2.cpp)
namespace n0024fbd0 {
struct Opt28 { u8 pad[8]; u8 text[8]; s8 def; u8 pad2; u16 id; u8 pad3[16]; };
extern Opt28 lmmu_sel_options[] asm("lmmu_sel_options");
extern u32 lmmu_sel asm("lmmu_sel");
extern u32 lmmu_layout asm("lmmu_layout");
extern u32 lmmu_help_msg asm("lmmu_help_msg");
void Tz__Select__SetItem(u32, s32, s32, s32, u32, u16, Opt28*, u8*) asm("Tz__Select__SetItem");
u8* func_002891b8(u32, s32) asm("func_002891b8");
u32 func_0023aa78(u8*) asm("func_0023aa78");
u32 func_0023aa98(u8*) asm("func_0023aa98");
void Tz__Select__SetExOffset(u32, s32, u32, s32) asm("Tz__Select__SetExOffset");
u32 Tz__MenuUtil__GetAlignType(u32) asm("Tz__MenuUtil__GetAlignType");
// mod10_classify_012
u32 func_0028ddd8(u32) asm("func_0028ddd8");
void func_001395f8(u8*) asm("func_001395f8");
void Tz__Select__SetCurrent(u32, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void func_002b4388(u32, Opt28*, s32) asm("func_002b4388");
// Sets up the LMMU option select list: sets up the two options with their layout text,
// offsets, alignment and font, selects the one marked as default and shows its help
// text.
/*TARGET 0024fbd0*/
void Tz__LMMU__SetupSel(void) asm("Tz__LMMU__SetupSel");
void Tz__LMMU__SetupSel(void)
{
    s32 sel = 0;
    for (s32 i = 0; i < 2; i++) {
        Opt28* e = (Opt28*)((u8*)(i * 36) + (u32)lmmu_sel_options);
        if (e->def) sel = i;
        Tz__Select__SetItem(lmmu_sel, i, 0, 0, lmmu_layout, e->id, e, (u8*)(i * 36) + (u32)lmmu_sel_options[0].text);
        u8* o = func_002891b8(lmmu_sel, i);
        Tz__Select__SetExOffset(lmmu_sel, i, func_0023aa78(o + 24), 0);
        u32 x = func_0023aa98(o + 24);
        ((DkSpriteMessage*)o)->align_type = Tz__MenuUtil__GetAlignType(x);
        ((DkSpriteMessage*)o)->font_type = func_0028ddd8(x);
        func_001395f8(o);
    }
    Tz__Select__SetCurrent(lmmu_sel, sel, 1, 0, 2);
    func_002b4388(lmmu_help_msg, &lmmu_sel_options[sel], 0);
}
}  // namespace n0024fbd0

// 0024fd28 (was src/anon/batch_w89.cpp)
namespace n0024fd28 {
struct Tbl6 { s16 a, b, c; };
extern void* lmmu_layout asm("lmmu_layout");
extern void* lmmu_top_sel asm("lmmu_top_sel");
extern void* lmmu_item_info_layout asm("lmmu_item_info_layout");
extern void* D_0035ee40 asm("D_0035ee40");
extern Tbl6 D_00372448[] asm("D_00372448");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_0028acc8(void*) asm("func_0028acc8");
s32 func_002891e8(u32) asm("func_002891e8");
s32 func_0023f0c0(void*) asm("func_0023f0c0");
void func_0023f070(void*, s32, s32) asm("func_0023f070");
void func_0028ab20(void*) asm("func_0028ab20");
// Starts the loop animation of every visible part of the LMMU menu (layout, select list,
// item info, other windows) unless it is already looping.
/*TARGET 0024fd28*/
void Tz__LMMU__LoopAll(void) asm("Tz__LMMU__LoopAll");
void Tz__LMMU__LoopAll(void) {
    if (dk_obj2d_is_registered(lmmu_layout)) {
        if (func_0023f0c0(lmmu_layout) != 32) func_0023f070(lmmu_layout, 32, -1);
    }
    if (func_0028acc8(lmmu_top_sel)) {
        func_0028ab20(lmmu_top_sel);
        s32 i = func_002891e8((u32)lmmu_top_sel);
        if (dk_obj2d_is_registered(lmmu_item_info_layout)) {
            if (func_0023f0c0(lmmu_item_info_layout) != D_00372448[i].c) func_0023f070(lmmu_item_info_layout, D_00372448[i].c, -1);
        }
    }
    if (dk_obj2d_is_registered(D_0035ee40)) {
        if (func_0023f0c0(D_0035ee40) != 35) func_0023f070(D_0035ee40, 35, -1);
    }
}
}  // namespace n0024fd28

// 0024fe30 (was src/anon/batch_w83.cpp)
namespace n0024fe30 {
// 0x0022e4f0: definition moved into src/anon/unit_0022d358.cpp

struct VObj20 { virtual void f0(); virtual void f4(); virtual void f8(); virtual void f12(); virtual void f16(); virtual void f20(); };
extern VObj20* lmmu_layout asm("lmmu_layout");
extern VObj20* lmmu_item_info_layout asm("lmmu_item_info_layout");
extern VObj20* D_0035ee40 asm("D_0035ee40");
extern void* lmmu_top_sel asm("lmmu_top_sel");
extern void* lmmu_sel asm("lmmu_sel");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_0028acc8(void*) asm("func_0028acc8");
void func_0028abe0(void*) asm("func_0028abe0");
void lmmu_leave_new_marks(void) asm("lmmu_leave_new_marks");
void func_0028ce38(void) asm("func_0028ce38");
// LMMU menu: closes all its layouts and selection lists.
/*TARGET 0024fe30*/
void lmmu_leave_all(void) asm("lmmu_leave_all");
void lmmu_leave_all(void) {
    if (dk_obj2d_is_registered(lmmu_layout)) lmmu_layout->f20();
    if (dk_obj2d_is_registered(lmmu_item_info_layout)) lmmu_item_info_layout->f20();
    if (dk_obj2d_is_registered(D_0035ee40)) D_0035ee40->f20();
    if (func_0028acc8(lmmu_top_sel)) func_0028abe0(lmmu_top_sel);
    if (func_0028acc8(lmmu_sel)) func_0028abe0(lmmu_sel);
    lmmu_leave_new_marks();
    func_0028ce38();
}
}  // namespace n0024fe30

// 0024fef8 (was unwritten gap: pause callback)
namespace n0024fef8 {
extern u8 D_0035ee50 asm("D_0035ee50");
void func_0024fef8(void) asm("func_0024fef8");
void func_0024fef8(void) { D_0035ee50 = 0; }
}  // namespace n0024fef8

// 0024ff08 (was src/anon/batch_w1595.cpp)
namespace n0024ff08 {
// 0x00283b78: definition moved into src/anon/unit_00282c68.cpp

void MENU__pauseExit() asm("MENU__pauseExit");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_0028acc8(void*) asm("func_0028acc8");
void Tz__LMMU__CtrlTop() asm("Tz__LMMU__CtrlTop");
void lmmu_ctrl_sel() asm("lmmu_ctrl_sel");
s32 func_00287bc0() asm("func_00287bc0");
void Tz__MenuBase__SaveMode() asm("Tz__MenuBase__SaveMode");
s32 func_00287db0() asm("func_00287db0");
extern void* lmmu_top_sel asm("lmmu_top_sel");
extern void* lmmu_sel asm("lmmu_sel");
extern void* lmmu_layout asm("lmmu_layout");
extern void* D_0035ee40 asm("D_0035ee40");
extern void* lmmu_item_info_layout asm("lmmu_item_info_layout");
/*TARGET 0024ff08*/
// The || chain with a single "return 0" keeps the result in v0 (separate returns put it in t7).
s32 Tz__LMMU__Control(void) asm("Tz__LMMU__Control");
// The || chain with a single "return 0" keeps the result in v0 (separate returns put it in t7).
s32 Tz__LMMU__Control(void) {
    s32 s = func_00287bc0();
    Tz__MenuBase__SaveMode();
    if (func_00287db0()) {
        if (func_0028acc8(lmmu_top_sel) || func_0028acc8(lmmu_sel) || dk_obj2d_is_registered(lmmu_layout)
            || dk_obj2d_is_registered(D_0035ee40) || dk_obj2d_is_registered(lmmu_item_info_layout)) return 0;
        MENU__pauseExit();
        return 1;
    }
    switch (s) {
    case 0: Tz__LMMU__CtrlTop(); return 0;
    case 1: lmmu_ctrl_sel(); return 0;
    }
    return 0;
}
}  // namespace n0024ff08

// 0024ffe0 (was src/anon/batch_wcx2.cpp)
// shared by the functions below (was copied into each namespace)
struct VecD;
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));

namespace n0024ffe0 {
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
extern u32 lmmu_top_sel asm("lmmu_top_sel");
// --------------------
extern u8 D_0035ee50 asm("D_0035ee50");
s32 func_00287cd0() asm("func_00287cd0");
s32 func_00289380_x8859(s32) asm("select_update_input");
s32 func_00289310_x8860(s32) asm("func_00289310");
s32 func_0028ae28_x8861(s32, s32) asm("func_0028ae28");
void func_002426a0(s32) asm("func_002426a0");
void Tz__LMMU__LoopAll() asm("Tz__LMMU__LoopAll");
void Tz__LMMU__SetupSel() asm("Tz__LMMU__SetupSel");
void func_00287c90(s32) asm("func_00287c90");
void Tz__LMMU__CreateNewMark() asm("Tz__LMMU__CreateNewMark");
void func_00287df0_x8867(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
void func_00287da0() asm("func_00287da0");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_00287cc0(s32) asm("func_00287cc0");
// Top-level control of the LMMU menu: handles the cursor and selection, runs all its
// parts and creates the new marks.
/*TARGET 0024ffe0*/
void Tz__LMMU__CtrlTop() asm("Tz__LMMU__CtrlTop");
void Tz__LMMU__CtrlTop() {
    s32 a = func_00287cd0();
    s32 r = func_00289380_x8859(lmmu_top_sel);
    if (D_0035ee50) return;
    if (r != -1 || func_00289310_x8860(lmmu_top_sel)) {
        if (!func_0028ae28_x8861(lmmu_top_sel, 0)) {
            func_002426a0(0);
            Tz__LMMU__LoopAll();
        }
    }
    if (!a && func_0028ae28_x8861(lmmu_top_sel, 0)) {
        func_00287c90(1);
        Tz__LMMU__CreateNewMark();
    }
    func_00287df0_x8867(r, func_00289310_x8860(lmmu_top_sel), 1, 0, 1);
    switch (r) {
    case -3: case -1:
        break;
    case -4: case -2:
        func_00287da0();
        break;
    case 0: case 1: case 2: case 3: case 4:
        Tz__LMMU__SetupSel();
        func_00287bd0(1, 0);
        func_00287cc0(0);
        break;
    }
}
}  // namespace n0024ffe0

// .rodata words 0x372410 read by other code (retail bytes, in place)
namespace r00372410 {
extern const u32 R_00372410[3] asm("D_00372410") __attribute__((aligned(4))) = { 0x3d003c, 0x3f003e, 0x40 };
}  // namespace r00372410

// 00250130 (was src/anon/batch_wcx2.cpp)
namespace n00250130 {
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
// --------------------
struct E250130 { u8 b[36]; };
extern s32 D_0035ee38_250 asm("lmmu_sel");
extern s32 D_0035ee34_250 asm("lmmu_top_sel");
extern s32 D_0035ee4c_250 asm("lmmu_help_msg");
extern E250130 D_00372490[] asm("D_00372490");
extern s16 D_00372410[] asm("D_00372410");
s32 func_00287cd0() asm("func_00287cd0");
s32 func_00289380_x10323(s32) asm("select_update_input");
s32 func_0028acc8_x10324(s32) asm("func_0028acc8");
s32 func_00289310_x10325(s32) asm("func_00289310");
void func_0028abe0_x10326(s32) asm("func_0028abe0");
s32 func_002891e8_x10327(s32) asm("func_002891e8");
void func_002b4388_x10329(s32, void*, s32) asm("func_002b4388");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_00287cc0(s32) asm("func_00287cc0");
s32 func_0028ae28_x10332(s32, s32) asm("func_0028ae28");
void func_0028ab20_x10333(s32) asm("func_0028ab20");
void func_00287c90(s32) asm("func_00287c90");
void func_00287df0_x10335(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
void func_0028aa40(s32) asm("func_0028aa40");
void func_00287b08(s32) asm("func_00287b08");
void func_00287da0() asm("func_00287da0");
void func_00250748() asm("func_00250748");
// Control step of the LMMU (Atlantica) pause menu: moves the cursor, handles choosing an
// entry or leaving.
/*TARGET 00250130*/
void lmmu_ctrl_sel() asm("lmmu_ctrl_sel");
void lmmu_ctrl_sel() {
    s32 a = func_00287cd0();
    s32 r = func_00289380_x10323(D_0035ee38_250);
    if (a == 2) {
        if (func_0028acc8_x10324(D_0035ee38_250)) {
            if (r != -1 || func_00289310_x10325(D_0035ee38_250)) func_0028abe0_x10326(D_0035ee38_250);
            return;
        }
        func_002b4388_x10329(D_0035ee4c_250, &D_00372490[func_002891e8_x10327(D_0035ee34_250)], 0);
        func_00287bd0(0, 0);
        func_00287cc0(1);
        return;
    }
    if (r != -1 || func_00289310_x10325(D_0035ee38_250)) {
        if (!func_0028ae28_x10332(D_0035ee38_250, 0)) func_0028ab20_x10333(D_0035ee38_250);
    }
    if (!a && func_0028ae28_x10332(D_0035ee38_250, 0)) func_00287c90(1);
    func_00287df0_x10335(r, func_00289310_x10325(D_0035ee38_250), 0, 0, 1);
    switch (r) {
    case -2: case 1:
        func_0028aa40(D_0035ee38_250);
        func_00287c90(1);
        break;
    case 0:
        func_00250748();
        func_00287b08(D_00372410[func_002891e8_x10327(D_0035ee34_250)]);
        func_00287da0();
        break;
    case -4: case -3: case -1:
        break;
    }
}
}  // namespace n00250130

// 00250328 (was src/anon/batch_w1579_g.cpp)
namespace n00250328 {
struct T0328 { s16 a; s16 b; s16 c; };
extern T0328 D_00372448[] asm("D_00372448");
extern s32 lmmu_top_sel asm("lmmu_top_sel");
extern s32 lmmu_sel asm("lmmu_sel");
extern s32 lmmu_layout asm("lmmu_layout");
extern s32 D_0035ee40 asm("D_0035ee40");
extern s32 lmmu_item_info_layout asm("lmmu_item_info_layout");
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
void lmmu_leave_new_marks(void) asm("lmmu_leave_new_marks");
void lmmu_clear_select_items(void) asm("lmmu_clear_select_items");
s32 Tz__MenuCursor__isExist(s32) asm("Tz__MenuCursor__isExist");
void Tz__MenuCursor__Create(s32, s32, s32, s32, s32, s32) asm("Tz__MenuCursor__Create");
s32 func_002891d0(s32) asm("func_002891d0");
void Tz__MenuCursor__SetParent(s32, s32) asm("Tz__MenuCursor__SetParent");
void record408_alloc_init(s32) asm("record408_alloc_init");
s32 func_00287c50(void) asm("func_00287c50");
void Tz__MenuCursor__SetType(s32, s32) asm("Tz__MenuCursor__SetType");
void Tz__LMMU__DrawSelector(s32, s32, s32) asm("Tz__LMMU__DrawSelector");
struct NoTail0328 { ~NoTail0328() {} };
// Draws the LMMU menu: its layout, list and cursor, and removes the new marks once seen.
/*TARGET 00250328*/
void Tz__LMMU__Draw(void) asm("Tz__LMMU__Draw");
void Tz__LMMU__Draw(void) {
    NoTail0328 nt;
    s32 mode = func_00287bc0();
    s32 sub = func_00287cd0();
    if (func_00287db0() != 0) {
        if (func_002887c8() == 0) {
            func_0028dae0(lmmu_layout, 31);
            if (func_0028acc8(lmmu_top_sel) != 0 && dk_obj2d_is_registered(lmmu_item_info_layout) != 0) {
                s32 i = func_002891e8(lmmu_top_sel);
                func_0028dae0(lmmu_item_info_layout, D_00372448[i].b);
            }
            func_0028dae0(D_0035ee40, 34);
            if (func_0028acc8(lmmu_top_sel) != 0 && func_0028acb8(lmmu_top_sel) == 0) {
                func_0028aa40(lmmu_top_sel);
            }
            if (func_0028acc8(lmmu_sel) != 0 && func_0028acb8(lmmu_sel) == 0) {
                func_0028aa40(lmmu_sel);
            }
        }
        lmmu_leave_new_marks();
        func_0028ce38();
    }
    lmmu_clear_select_items();
    if (func_00287db0() == 0) {
        s32 obj = mode == 0 ? lmmu_top_sel : lmmu_sel;
        s32 side = mode != 0;
        if (func_0028acc8(obj) != 0 && sub == 1) {
            if (Tz__MenuCursor__isExist(side) == 0) {
                Tz__MenuCursor__Create(side, 0, 0, lmmu_layout, 15, 14);
                Tz__MenuCursor__SetParent(side, func_002891d0(obj));
            }
        } else if (sub == 2 && Tz__MenuCursor__isExist(side) != 0) {
            record408_alloc_init(side);
        }
        if (func_00287c50() != 0 && Tz__MenuCursor__isExist(0) != 0) {
            Tz__MenuCursor__SetType(0, side);
        }
        Tz__LMMU__DrawSelector(obj, mode, side);
    }
}
}  // namespace n00250328

// 00250550 (was src/anon/batch_w268.cpp)
namespace n00250550 {
extern s32 func_00287cd0(void*) asm("func_00287cd0");
extern s32 func_00289310(void*) asm("func_00289310");
extern s32 func_002891e8(void*) asm("func_002891e8");
extern void func_002890e0(void*, s32, s32, s32, s32) asm("func_002890e0");
extern void Tz__Select__SetSeqNum(void*, s32, s32, s32, s32, s32, s32) asm("Tz__Select__SetSeqNum");
extern void func_0023f070(void*, s32, s32) asm("func_0023f070");
extern s32 Tz__MenuCursor__isExist(s32) asm("Tz__MenuCursor__isExist");
extern s32 func_002891d0(void*) asm("func_002891d0");
extern void Tz__MenuCursor__SetParent(s32, s32) asm("Tz__MenuCursor__SetParent");
// record408_set_and_refresh
extern void func_002b4388(void*, void*, s32) asm("func_002b4388");
struct W268E6 { s16 a, b, c; };
struct W268E36 { u8 d[36]; };
extern void lmmu_mark_current_seen(void) asm("lmmu_mark_current_seen");
extern W268E6 D_00372448[] asm("D_00372448");
extern void* lmmu_item_info_layout asm("lmmu_item_info_layout");
extern void* lmmu_help_msg asm("lmmu_help_msg");
extern W268E36 D_00372490[] asm("D_00372490");
extern W268E36 lmmu_sel_options[] asm("lmmu_sel_options");
/*TARGET 00250550*/
// 0x0024c420: definition moved into src/anon/unit_0024ba58.cpp

void Tz__LMMU__DrawSelector(void* a0, s32 a1, s32 a2) asm("Tz__LMMU__DrawSelector");
// 0x0024c420: definition moved into src/anon/unit_0024ba58.cpp

void Tz__LMMU__DrawSelector(void* a0, s32 a1, s32 a2)
{
    s32 cur;
    if (func_00287cd0(a0) != 1) return;
    if (func_00289310(a0) == 0) return;
    cur = func_002891e8(a0);
    func_002890e0(a0, 1, 2, 0, -1);
    Tz__Select__SetSeqNum(a0, cur, 1, 1, 2, 0, -1);
    if (a1 == 0) {
        func_0023f070(lmmu_item_info_layout, D_00372448[cur].c, -1);
        lmmu_mark_current_seen();
    }
    if (Tz__MenuCursor__isExist(a2)) Tz__MenuCursor__SetParent(a2, func_002891d0(a0));
    func_002b4388(lmmu_help_msg, a1 == 0 ? &D_00372490[cur] : &lmmu_sel_options[cur], 0);
}
}  // namespace n00250550

// 00250698 (was src/anon/batch_wcx.cpp)
namespace n00250698 {
// 0x0024b0e8: definition moved into src/anon/unit_00249ef0.cpp

extern u8* lmmu_top_sel asm("lmmu_top_sel");
extern u8* lmmu_sel asm("lmmu_sel");
s32 func_002892f8(u8*) asm("func_002892f8");
s32 func_0028acc8(u8*) asm("func_0028acc8");
void select_clear_items(u8*) asm("select_clear_items");
// Clears the items of the LMMU menu selections that are not active.
/*TARGET 00250698*/
void lmmu_clear_select_items(void) asm("lmmu_clear_select_items");
void lmmu_clear_select_items(void)
{
    if (lmmu_top_sel) {
        s32 a = func_002892f8(lmmu_top_sel);
        if (!func_0028acc8(lmmu_top_sel) && a) select_clear_items(lmmu_top_sel);
    }
    if (lmmu_sel) {
        s32 a = func_002892f8(lmmu_sel);
        if (!func_0028acc8(lmmu_sel) && a) select_clear_items(lmmu_sel);
    }
}
}  // namespace n00250698

// 00250748 (was src/anon/batch_w26.cpp)
namespace n00250748 {
s32 select_get_current(void*) asm("_ZN2Tz6Select10GetCurrentEv");
s32 menuflag_check(s32) asm("_ZN2YS8MENUFLAG5CheckEi");
void YS__MENUFLAG__Set(s32) asm("YS__MENUFLAG__Set");
void ctrl_sel(void) asm("_ZN2Tz4LMMU7CtrlSelEv");
extern void* lmmu_top_sel asm("lmmu_top_sel");
extern u8 lmmu_item_menu_flags[] asm("lmmu_item_menu_flags");
/*TARGET 00250748*/
// 0x0024ad50: definition moved into src/anon/unit_00249ef0.cpp

void ctrl_sel(void) asm("_ZN2Tz4LMMU7CtrlSelEv");
// 0x0024ad50: definition moved into src/anon/unit_00249ef0.cpp

void ctrl_sel(void) {
    s32 f = lmmu_item_menu_flags[select_get_current(lmmu_top_sel)];
    if (!menuflag_check(f)) YS__MENUFLAG__Set(f);  // set_bit_in_array_b
}
}  // namespace n00250748

// 002507a0 (was src/anon/batch_wcx2.cpp)
namespace n002507a0 {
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
extern s8 lmmu_new_mark_bits asm("lmmu_new_mark_bits");
extern u8* lmmu_new_marks asm("lmmu_new_marks");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern u32 lmmu_top_sel asm("lmmu_top_sel");
extern u32 lmmu_layout asm("lmmu_layout");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_002892f8(u32) asm("func_002892f8");
u8* func_002891b8(u32, s32) asm("func_002891b8");
void func_0028d8c0__96362(u8*, s32, s32, s32, u32, s32, s32, s32) asm("func_0028d8c0");
void func_0028dcc0__96362(u8*, u8*) asm("func_0028dcc0");
void func_00139648(u8*) asm("func_00139648");
u32 func_0023aa18(u8*) asm("func_0023aa18");
u32 func_0023aa38(u8*) asm("func_0023aa38");
void func_00138c68(u8*, u32, u32) asm("func_00138c68");
void lmmu_mark_current_seen(void) asm("lmmu_mark_current_seen");
// LMMU pause menu "new" marks: for each top entry whose bit is set in the new-item mask,
// creates a mark sprite (sequence 35) attached to the entry, then marks the page as
// seen.
/*TARGET 002507a0*/
void Tz__LMMU__CreateNewMark(void) asm("Tz__LMMU__CreateNewMark");
void Tz__LMMU__CreateNewMark(void)
{
    if (!lmmu_new_mark_bits) return;
    if (dk_obj2d_is_registered(lmmu_new_marks)) return;
    s32 id = tz_menu_priority + 1;
    s32 n = func_002892f8(lmmu_top_sel);
    for (s32 i = 0; i < n; i++) {
        u8* o = func_002891b8(lmmu_top_sel, i);
        u8* a = o + 24;
        if ((u8)((lmmu_new_mark_bits >> i) & 1)) {
            func_0028d8c0__96362(lmmu_new_marks + i * 408, id, 0, 0, lmmu_layout, 35, -1, 0);
            func_0028dcc0__96362(lmmu_new_marks + i * 408, o);
            func_00139648(lmmu_new_marks + i * 408);
            u32 x = func_0023aa18(a);
            func_00138c68(lmmu_new_marks + i * 408, x, func_0023aa38(a));
        }
    }
    lmmu_mark_current_seen();
}
}  // namespace n002507a0

// 00250928 (was src/anon/batch_w47.cpp)
namespace n00250928 {
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
// 0x002322b8: definition moved into src/anon/unit_00231500.cpp

extern u8* lmmu_new_marks asm("lmmu_new_marks");
// Closes the 5 "new" marks that are still registered.
/*TARGET 00250928*/
void lmmu_leave_new_marks(void) asm("lmmu_leave_new_marks");
void lmmu_leave_new_marks(void) {
    for (s32 i = 0; i < 5; i++) {
        if (dk_obj2d_is_registered(lmmu_new_marks + i * 408)) {
            u8* o = (u8*)(i * 408 + (u32)lmmu_new_marks);
            (*(void (**)(u8*))(*(u8**)o + 20))(o);
        }
    }
}
}  // namespace n00250928

// 00250998 (was src/anon/batch_wcx.cpp)
namespace n00250998 {
extern u8* lmmu_top_sel asm("lmmu_top_sel");
extern s8 lmmu_new_mark_bits asm("lmmu_new_mark_bits");
extern u8* lmmu_new_marks asm("lmmu_new_marks");
s32 func_002891e8(u8*) asm("func_002891e8");
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
void func_00138c10(u8*, s32) asm("func_00138c10");
void Tz__SubMenu__SetNew(s32, s32) asm("Tz__SubMenu__SetNew");
// Learn menu (LMMU): marks the selected entry as seen, setting its "new" mark sprite to
// the seen animation and clearing the sub menu's new flag.
/*TARGET 00250998*/
void lmmu_mark_current_seen(void) asm("lmmu_mark_current_seen");
void lmmu_mark_current_seen(void)
{
    s32 i = func_002891e8(lmmu_top_sel);
    if (!((lmmu_new_mark_bits >> i) & 1)) return;
    if (dk_obj2d_is_registered(lmmu_new_marks + i * 408)) {
        u8* o = lmmu_new_marks + i * 408;
        if (((DkSprite*)o)->anim != 34) func_00138c10(o, 34);
    }
    Tz__SubMenu__SetNew(6, i);
}
}  // namespace n00250998

// 00250a50 (was src/anon/batch_w3904_nsa.cpp)
namespace n00250a50 {
struct AV { void* (*alloc)(void*, u32, s32); };
struct AO { AV* vt; };
struct AH { u8 pad[20]; AO* a; };
extern AH* dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 dk_sprite_message_vtable[] asm("dk_sprite_message_vtable");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 tz_lay_seq_vtable[] asm("tz_lay_seq_vtable");
void func_00239700(void*) asm("func_00239700");
void func_0031a838(void*) asm("func_0031a838");
struct Alloc {
    static void* operator new(u32 n) { return dk_obj2d_heap->a->vt->alloc(dk_obj2d_heap->a, n, 0); }
    static void* operator new(u32 n, AH* h) { return h->a->vt->alloc(h->a, n, 0); }
    static void* operator new[](u32 n) { return dk_obj2d_heap->a->vt->alloc(dk_obj2d_heap->a, n, 0); }
};
struct X : Alloc {
    u32 vt; u8 pad[8]; s32 f12; u8 pad2[392]; s32 f408; u8 pad3[24];
    X() { vt = (u32)dk_obj2d_vtable; vt = (u32)dk_sprite_vtable; f12 = 0; func_00239700(pad2 + 8); f408 = 0; vt = (u32)dk_sprite_message_vtable; }
};
struct Z : Alloc {
    u32 vt; u8 pad[8]; s32 f12; u8 pad2[392];
    Z() { vt = (u32)dk_sprite_vtable; f12 = 0; func_00239700(pad2 + 8); }
};
struct Y : Alloc {
    u32 vt; u8 pad[8]; u8 m12[12]; u8 pad2[408];
    Y() { vt = (u32)dk_obj2d_vtable; func_0031a838(m12); vt = (u32)dk_sprite_vtable; func_00239700(m12 + 12); vt = (u32)tz_lay_seq_vtable; }
    ~Y();
};
extern void* cana_top_sel asm("cana_top_sel");
extern void* cana_sel asm("cana_sel");
extern s32 cana_layout asm("cana_layout");
extern s32 cana_lay_msg asm("cana_lay_msg");
extern X* cana_msg_cursor asm("cana_msg_cursor");
extern Y* D_0035ee6c asm("D_0035ee6c");
extern Y* cana_new_marks asm("cana_new_marks");
extern Y* D_0035ee74 asm("D_0035ee74");
extern Y* D_0035ee78 asm("D_0035ee78");
extern Z* D_0035ee7c asm("D_0035ee7c");
extern Z* cana_main_parts asm("cana_main_parts");
struct R { u8 pad[4]; s32 f4; };
void func_00287b18(s32, s32) asm("func_00287b18");
void* Tz__Select__Alloc(s32) asm("Tz__Select__Alloc");
void select_init_with_tables(void*, s32, s32) asm("select_init_with_tables");
void func_00288f48(void*, s32, s32, s32, s32) asm("func_00288f48");
R* func_00103eb0(void) asm("func_00103eb0");
void TASK_MANAGER__create_thread(s32, s32, s32, void*, s32) asm("TASK_MANAGER__create_thread");
void func_002510d0(void) asm("func_002510d0");
/*TARGET 00250a50*/
// Sets up two work buffers, then allocates and constructs the module objects.
void Tz__CANA__Init(void) asm("Tz__CANA__Init");
// Sets up two work buffers, then allocates and constructs the module objects.
void Tz__CANA__Init(void) {
    void* p;
    // Reference taken up front (before the calls): its store then issues ahead of the dk_obj2d_heap load.
    void*& r5c = cana_sel;
    func_00287b18(4, 3);
    p = Tz__Select__Alloc(56);
    select_init_with_tables(p, 4, 1);
    cana_top_sel = p;
    func_00288f48(p, 64, 128, 0, 0);
    p = Tz__Select__Alloc(56);
    select_init_with_tables(p, 2, 0);
    r5c = p;
    cana_layout = 0;
    cana_lay_msg = 0;
    cana_msg_cursor = new X;
    D_0035ee6c = new Y;
    cana_new_marks = new Y[4];
    D_0035ee74 = new Y[4];
    D_0035ee78 = new Y;
    D_0035ee7c = new Z;
    cana_main_parts = new Z;
    TASK_MANAGER__create_thread(func_00103eb0()->f4, 0, 2000, (void*)func_002510d0, 4096);
}
}  // namespace n00250a50

// 00250da8 (was unwritten gap: LMMU globals cleanup)
namespace n00250da8 {
struct AV { void* a; void (*free)(void*, void*); };
struct AO { AV* vt; };
struct AH { u8 pad[20]; AO* a; };
extern AH* dk_obj2d_heap asm("dk_obj2d_heap");
struct El3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual ~El3();
    u8 pad[428];
    static void operator delete[](void* p) { dk_obj2d_heap->a->vt->free(dk_obj2d_heap->a, p); }
};
struct DV { void* a[4]; void (*del)(void*); };
struct DO { DV* vt; };
extern void* cana_sel asm("cana_sel");
extern void* cana_top_sel asm("cana_top_sel");
extern DO* cana_layout asm("cana_layout");
extern DO* cana_lay_msg asm("cana_lay_msg");
extern DO* D_0035ee6c asm("D_0035ee6c");
extern El3* cana_new_marks asm("cana_new_marks");
extern El3* D_0035ee74 asm("D_0035ee74");
extern DO* D_0035ee78 asm("D_0035ee78");
extern DO* D_0035ee7c asm("D_0035ee7c");
extern DO* cana_main_parts asm("cana_main_parts");
void func_00288b00(void*) asm("func_00288b00");
void Tz__Select__Free(void*) asm("Tz__Select__Free");
// Frees the CANA pause menu: its select lists, layouts, messages and new-mark arrays.
void func_00250da8(void) asm("func_00250da8");
void func_00250da8(void) {
    void* p;
    if ((p = cana_sel) != 0) { func_00288b00(p); Tz__Select__Free(p); cana_sel = 0; }
    if ((p = cana_top_sel) != 0) { func_00288b00(p); Tz__Select__Free(p); cana_top_sel = 0; }
    if (cana_layout) { cana_layout->vt->del(cana_layout); cana_layout = 0; }
    if (cana_lay_msg) { cana_lay_msg->vt->del(cana_lay_msg); cana_lay_msg = 0; }
    if (D_0035ee6c) { D_0035ee6c->vt->del(D_0035ee6c); D_0035ee6c = 0; }
    if (cana_new_marks) {
        delete[] cana_new_marks;
        cana_new_marks = 0;
    }
    if (D_0035ee74) {
        delete[] D_0035ee74;
        D_0035ee74 = 0;
    }
    if (D_0035ee78) { D_0035ee78->vt->del(D_0035ee78); D_0035ee78 = 0; }
    if (D_0035ee7c) { D_0035ee7c->vt->del(D_0035ee7c); D_0035ee7c = 0; }
    if (cana_main_parts) { cana_main_parts->vt->del(cana_main_parts); cana_main_parts = 0; }
}
}  // namespace n00250da8

