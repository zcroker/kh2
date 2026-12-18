/*
 * System overview: two small tz menus, Tz::LMMU and Tz::TTMY (old sources tozawa/smenu_lm.cpp and
 * smenu_ttmy.cpp).
 * What it does in the game: sets up the menu layouts and cursor, runs the menu control loop and
 * selectors, draws it, shows help windows and cursor marks, and runs a pause thread while open.
 * Main functions: Tz::LMMU (Init, Setup, Control, Draw, LoopAll, Exit, PauseThread),
 * Tz::TTMY (Control, CtrlMenu, Draw, SetupCMark, CloseHelpWin, PauseThread).
 * Globals: the LMMU top/sub selectors and the TTMY selector (lmmu_top_sel, lmmu_sel, ttmy_sel).
 * Connections: Tz::MenuBase, Tz::MenuCursor, Tz::LayMsg; MENU::pauseExit when closing.
 */
// Linked unit 0x0024e7e8-0x0024fbd0 (one namespace per old matched source; class methods in their own namespace).
#include "../tozawa/smenu_ttpt.hpp"
#include "../common/types.h"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../tozawa/smenu_ttmy.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../tozawa/smenu_lm.hpp"
#include "../harata/libdk/sprite.hpp"
#include "./unit_002588e8_structs.hpp"
#include "./unit_00250fb8_structs.hpp"

// 0024e7e8 (was src/tozawa/smenu_ttmy.cpp)
namespace Tz { // method 0024e7e8
extern u32 ttmy_lead_data_id asm("ttmy_lead_data_id");
void func_002430d8(u32) asm("func_002430d8");
void func_00102448(u32, u32) asm("func_00102448");
void Tz__TTMY__Setup() asm("Tz__TTMY__Setup");
u32 Tz__TTMY__Control() asm("Tz__TTMY__Control");
void Tz__TTMY__Draw() asm("Tz__TTMY__Draw");
// Runs a small menu in its own pause thread until it finishes.
/*TARGET 0024e7e8*/
void TTMY::PauseThread(TASK* task) {
    u32 taskAddr = (u32)task;
    func_002430d8(ttmy_lead_data_id);
    func_00102448(taskAddr, 1);
    Tz__TTMY__Setup();
    while (1) {
        if (Tz__TTMY__Control() != 0) {
            return;
        }
        Tz__TTMY__Draw();
        func_00102448(taskAddr, 0);
    }
}
}  // Tz

// 0024e850 (was src/anon/perm_0024e850.cpp)
namespace n0024e850 {
struct Heap24e850;
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
struct Heap24e850Vt
{
  u8 *(*alloc)(Heap24e850 *, s32, s32);
};
struct Heap24e850
{
  Heap24e850Vt *vt;
};
struct Sys24e850
{
  u8 pad[20];
  Heap24e850 *heap;
};
extern u8 tz_layout_vtable[] asm("tz_layout_vtable");
extern u8 D_0035ebb8[] asm("D_0035ebb8");
extern u8 *ttmy_layout asm("ttmy_layout");
extern u8 *ttmy_lay_msg asm("ttmy_lay_msg");
extern u32 ttmy_sel asm("ttmy_sel");
extern Sys24e850 *dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 D_00372380 asm("D_00372380");
extern u8 D_00372388 asm("D_00372388");
u8 *menu_alloc_caller(s32) asm("menu_alloc_caller");
void YI__IMAGE_FREEZE__IMAGE_FREEZE(u8 *) asm("YI__IMAGE_FREEZE__IMAGE_FREEZE");
void YI__LAYOUT__LAYOUT(u8 *) asm("YI__LAYOUT__LAYOUT");
void Tz__MenuUtil__CreateLay(u8 *, s32, s32, s32, s32, s32, s32, s32, s32) asm("Tz__MenuUtil__CreateLay");
void Tz__Select__Set(u32, s32, s32, s32, s32) asm("Tz__Select__Set");
void Tz__Select__SetCurrent(u32, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
s32 func_002891e8(u32) asm("_ZN2Tz6Select10GetCurrentEv");
void ttmy_pop_cursor_pos(void) asm("ttmy_pop_cursor_pos");
void Tz__LayMsg__create(u8 *, s32, u8 *, void *, void *, s32, s32, s32) asm("Tz__LayMsg__create");
void laybase_set_field48(u8 *, s32) asm("laybase_set_field48");
void func_00287cc0(s32) asm("_ZN2Tz8Selector8SetStateEi");
// Builds the TTMY menu: allocates the heap, frozen background image, layout and
// selector, and restores the saved cursor position.
/*TARGET 0024e850*/
void Tz__TTMY__Setup(void) asm("Tz__TTMY__Setup");
void Tz__TTMY__Setup(void)
{
  u8 *o;
  u8 *p;
  s32 i;
  o = menu_alloc_caller(160);
  ((TzObj2DHead *) o)->field_c = 0;
  ((TzObj2DHead *) o)->vtbl = tz_layout_vtable;
  YI__IMAGE_FREEZE__IMAGE_FREEZE(o + 24);
  YI__LAYOUT__LAYOUT(o + 48);
  p = o;
  ttmy_layout = o;
  Tz__MenuUtil__CreateLay(p, 30002, 0, 0, 0, 1, 0, 0, 0);
  for (i = 0; i < 5; i++)
  {
    Tz__Select__Set(ttmy_sel, 0, i, 0, 0);
  }

  Tz__Select__SetCurrent(ttmy_sel, 0, 0, -1, -1);
  ttmy_pop_cursor_pos();
  Tz__Select__SetCurrent(ttmy_sel, func_002891e8(ttmy_sel), 0, -1, -1);
  p = dk_obj2d_heap->heap->vt->alloc(dk_obj2d_heap->heap, 76, 0);
  ((TzObj2DHead *) p)->field_c = 0;
  ((TzObj2DHead *) p)->vtbl = D_0035ebb8;
  ttmy_lay_msg = p;
  Tz__LayMsg__create(p, 30003, ttmy_layout, &D_00372380, &D_00372388, -1, 0, 0);
  laybase_set_field48(ttmy_lay_msg, 2);
  func_00287cc0(0);
}
}  // namespace n0024e850

// 0024e9c0 (was src/anon/batch_w87.cpp)
namespace n0024e9c0 {
// 0x0024bbb0: definition moved into src/anon/unit_0024ba58.cpp

// ---- 0x24e9c0 ----
s32 func_001a6d08(s32) asm("func_001a6d08");
union UP { u8* p; s32 i; };
extern s32 ttmy_cmark_flag_ids[] asm("ttmy_cmark_flag_ids");
extern UP ttmy_cmark_items[] asm("ttmy_cmark_items");
extern s32 ttmy_layout asm("ttmy_layout");
u8* Tz__MenuItem__start(s32, s32, s32, s32, s32, s32) asm("Tz__MenuItem__start");
s32 to_28dbf8_entry6(s32) asm("to_28dbf8_entry6");
// to_28dbf8_entry6
void dk__Obj2D__DoubleSuicideOn(void*) asm("dk__Obj2D__DoubleSuicideOn");
void func_0031ac78(void*, s32) asm("func_0031ac78");
// Sets up the TTMY menu check marks: for each of 5 entries whose story flag is set (or
// with no flag), creates a check mark sprite parented to that entry.
/*TARGET 0024e9c0*/
void Tz__TTMY__SetupCMark(void) asm("Tz__TTMY__SetupCMark");
void Tz__TTMY__SetupCMark(void) {
    for (s32 i = 0; i < 5; i++) {
        s32 id = ttmy_cmark_flag_ids[i];
        if (id == 0 || func_001a6d08(id)) {
            ttmy_cmark_items[i].p = Tz__MenuItem__start(0, 2, 2, ttmy_layout, -1, 0);
            ((DkSprite*)ttmy_cmark_items[i].p)->sq_num = 1;
            u8* o = ttmy_cmark_items[i].p;
            ((DkSprite*)o)->parent_seq = to_28dbf8_entry6(i);
            dk__Obj2D__DoubleSuicideOn(o);
            if (((DkSprite*)o)->parent_seq) {
                ((DkSprite*)o)->parent = 0;
                dk__Obj2D__DoubleSuicideOn(o);
                if (((DkSprite*)o)->parent) func_0031ac78(o, 0);
            }
        }
    }
}
}  // namespace n0024e9c0

// 0024eac0 (was src/anon/batch_w54.cpp)
namespace n0024eac0 {
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
extern u8* ttmy_cmark_items[5] asm("ttmy_cmark_items");
void func_00138c10(void*, s32) asm("func_00138c10");
// Closes the TTMY help window marks: plays the close animation on each mark sprite, or
// forgets it once the animation is done.
/*TARGET 0024eac0*/
void Tz__TTMY__CloseHelpWin(void) asm("Tz__TTMY__CloseHelpWin");
void Tz__TTMY__CloseHelpWin(void) {
    s32 i;
    for (i = 0; i < 5; i++) {
        if (ttmy_cmark_items[i]) {
            if (dk_obj2d_is_registered(ttmy_cmark_items[i])) {
                if (((DkSprite*)ttmy_cmark_items[i])->anim != 2) {
                    func_00138c10(ttmy_cmark_items[i], 2);
                    ((DkSprite*)ttmy_cmark_items[i])->sq_num = -1;
                }
            } else {
                ttmy_cmark_items[i] = 0;
            }
        }
    }
}
}  // namespace n0024eac0

// 0024eb50 (was src/anon/batch_w46.cpp)
namespace n0024eb50 {
struct VObj { void (**vt)(VObj*); };
// 0x001397d8: definition moved into src/anon/unit_001393c8.cpp

// ---- 0013e5a8
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
// 0x00232498: definition moved into src/anon/unit_00231500.cpp

// ---- 0024eb50
extern VObj* ttmy_cmark_items[5] asm("ttmy_cmark_items");
// Closes the 5 completion marks that are still registered and clears the pointers of the ones that
// are not.
/*TARGET 0024eb50*/
void ttmy_leave_cmarks(void) asm("ttmy_leave_cmarks");
void ttmy_leave_cmarks(void) {
    for (s32 i = 0; i < 5; i++) {
        if (ttmy_cmark_items[i]) {
            if (dk_obj2d_is_registered(ttmy_cmark_items[i])) ttmy_cmark_items[i]->vt[5](ttmy_cmark_items[i]);
            else ttmy_cmark_items[i] = 0;
        }
    }
}
}  // namespace n0024eb50

// 0024ebc0 (was src/anon/batch_w55.cpp)
namespace n0024ebc0 {
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void Tz__MenuBase__SaveMode(void) asm("Tz__MenuBase__SaveMode");
// copy_globals_3words
s32 func_00287db0(void) asm("func_00287db0");
void Tz__TTMY__CtrlMenu(void) asm("Tz__TTMY__CtrlMenu");
extern u8* ttmy_sel asm("ttmy_sel");
extern void* ttmy_layout asm("ttmy_layout");
extern void* ttmy_sel_item asm("ttmy_sel_item");
void ttmy_leave_cmarks(void) asm("ttmy_leave_cmarks");
void refresh_global_record(void) asm("refresh_global_record");
void MENU__pauseExit(void) asm("MENU__pauseExit");
s32 Select_isCreated(u8*) asm("_ZN2Tz6Select9isCreatedEz");
/*TARGET 0024ebc0*/
// 0x001eeb90: definition moved into src/anon/unit_001ec098.cpp

s32 Tz__TTMY__Control(void) asm("Tz__TTMY__Control");
// 0x001eeb90: definition moved into src/anon/unit_001ec098.cpp

s32 Tz__TTMY__Control(void) {
    Tz__MenuBase__SaveMode();  // copy_globals_3words
    if (func_00287db0()) {
        if (!Select_isCreated(ttmy_sel) && !dk_obj2d_is_registered(ttmy_layout) && !dk_obj2d_is_registered(ttmy_sel_item)) {
            ttmy_leave_cmarks();
            refresh_global_record();
            MENU__pauseExit();
            return 1;
        }
        return 0;
    }
    Tz__TTMY__CtrlMenu();
    return 0;
}
}  // namespace n0024ebc0

// 0024ec50 (was src/anon/batch_wcx2.cpp)
// shared by the functions below (was copied into each namespace)
struct VecD;
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));

namespace n0024ec50 {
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
// 0x0024a348: definition moved into src/anon/unit_00249ef0.cpp

// --------------------
extern u32 ttmy_sel asm("ttmy_sel");
extern u32 ttmy_layout asm("ttmy_layout");
s32 func_00289380_x9516(s32) asm("select_update_input");
void func_00287bc0_x9517() asm("func_00287bc0");
s32 func_00287cd0() asm("func_00287cd0");
s32 func_00289310_x9519(s32) asm("func_00289310");
s32 func_0023f0c0_x9520(s32) asm("func_0023f0c0");
void func_0023f070(s32, s32, s32) asm("func_0023f070");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
s32 func_002891e8_x9523(s32) asm("func_002891e8");
void Tz__TTMY__SetupCMark() asm("Tz__TTMY__SetupCMark");
void ttmy_set_msg_by_index(s32) asm("ttmy_set_msg_by_index");
void func_00287c90(s32) asm("func_00287c90");
void func_00287df0_x9527(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
s32 ttmy_sel_item_anim_is_current() asm("ttmy_sel_item_anim_is_current");
void func_00287da0() asm("func_00287da0");
void ttmy_sel_item_sync_anim() asm("ttmy_sel_item_sync_anim");
void Tz__TTMY__CreateHelpWin(s32) asm("Tz__TTMY__CreateHelpWin");
s32 func_00288040() asm("func_00288040");
void global_zero_4dwords() asm("global_zero_4dwords");
// Control step of the TTMY world pause menu: moves the cursor through its entries,
// updates the new marks and handles choosing or leaving.
/*TARGET 0024ec50*/
void Tz__TTMY__CtrlMenu() asm("Tz__TTMY__CtrlMenu");
void Tz__TTMY__CtrlMenu() {
    s32 r = func_00289380_x9516(ttmy_sel);
    func_00287bc0_x9517();
    s32 a = func_00287cd0();
    if (r != -1 || func_00289310_x9519(ttmy_sel)) {
        if (func_0023f0c0_x9520(ttmy_layout) != 1) {
            func_0023f070(ttmy_layout, 1, -1);
            menu_pad_mask_add(0);
            return;
        }
    }
    if (!a && func_0023f0c0_x9520(ttmy_layout) == 1) {
        s32 n = func_002891e8_x9523(ttmy_sel);
        Tz__TTMY__SetupCMark();
        ttmy_set_msg_by_index(n);
        func_00287c90(1);
    }
    func_00287df0_x9527(r, func_00289310_x9519(ttmy_sel), 1, 0, 1);
    switch (r) {
    case -2:
        if (!ttmy_sel_item_anim_is_current()) goto f1a0;
    case -4:
        func_00287da0();
        break;
    case -3: case -1:
        break;
    f1a0:
        ttmy_sel_item_sync_anim();
        break;
    case 0: case 1: case 2: case 3: case 4: case 5: case 6:
        Tz__TTMY__CreateHelpWin(r);
        break;
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n0024ec50

// 0024edd8 (was src/anon/batch_w296.cpp)
namespace n0024edd8 {
// 0x0018d238: definition moved into src/anon/unit_0018d050.cpp

extern u8* ttmy_sel asm("ttmy_sel");
extern u8* ttmy_layout asm("ttmy_layout");
extern u8* ttmy_lay_msg asm("ttmy_lay_msg");
extern u8* ttmy_sel_item asm("ttmy_sel_item");
s32 func_00287db0(void) asm("func_00287db0");
s32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
s32 func_0023f0c0(u8*) asm("func_0023f0c0");
void func_0023f070(u8*, s32, s32) asm("func_0023f070");
void select_clear_items(u8*) asm("select_clear_items");
void Tz__TTMY__CloseHelpWin(void) asm("Tz__TTMY__CloseHelpWin");
void ttmy_sel_item_sync_anim(void) asm("ttmy_sel_item_sync_anim");
void record408_alloc_init(s32) asm("record408_alloc_init");
// record408_alloc_init
void refresh_global_record(void) asm("refresh_global_record");
s32 func_002891e8(u8*) asm("func_002891e8");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 Tz__MenuCursor__isExist(s32) asm("Tz__MenuCursor__isExist");
void Tz__MenuCursor__Create(s32, s32, s32, u8*, s32, s32) asm("Tz__MenuCursor__Create");
s32 to_28dbf8_entry6(s32) asm("to_28dbf8_entry6");
// to_28dbf8_entry6
void func_0028cf98(s32, s32) asm("func_0028cf98");
s32 func_00289310(u8*) asm("func_00289310");
void ttmy_set_msg_by_index(s32) asm("ttmy_set_msg_by_index");
typedef void (*VFn)(u8*);
// Draw step of the TTMY world pause menu: refreshes its selector items and help window.
/*TARGET 0024edd8*/
void Tz__TTMY__Draw(void) asm("Tz__TTMY__Draw");
void Tz__TTMY__Draw(void) {
    if (func_00287db0()) {
        if (!dk_obj2d_is_registered(ttmy_layout)) return;
        if (func_0023f0c0(ttmy_layout) == 2) return;
        if (dk_obj2d_is_registered(ttmy_layout)) {
            if (func_0023f0c0(ttmy_layout) != 2) func_0023f070(ttmy_layout, 2, -1);
        }
        if (ttmy_lay_msg && dk_obj2d_is_registered(ttmy_lay_msg)) {
            ((VFn*)((TzObj2DHead*)ttmy_lay_msg)->vtbl)[5](ttmy_lay_msg);
        }
        if (ttmy_sel_item && dk_obj2d_is_registered(ttmy_sel_item)) {
            ((VFn*)((TzObj2DHead*)ttmy_sel_item)->vtbl)[5](ttmy_sel_item);
        }
        select_clear_items(ttmy_sel);
        Tz__TTMY__CloseHelpWin();
        ttmy_sel_item_sync_anim();
        record408_alloc_init(0);  // record408_alloc_init
    } else {
        s32 r;
        refresh_global_record();
        r = func_002891e8(ttmy_sel);
        if (dk_obj2d_is_registered(ttmy_layout) && func_00287cd0() == 1 && Tz__MenuCursor__isExist(0) == 0) {
            Tz__MenuCursor__Create(0, 2, 2, ttmy_layout, 4, 4);
            func_0028cf98(0, to_28dbf8_entry6(r));
        }
        if (!func_00289310(ttmy_sel)) return;
        if (!Tz__MenuCursor__isExist(0)) return;
        ttmy_sel_item_sync_anim();
        func_0028cf98(0, to_28dbf8_entry6(r));
        ttmy_set_msg_by_index(r);
    }
}
}  // namespace n0024edd8

// 0024efc0 (was src/anon/tiny_auto80_solver.cpp)
namespace n0024efc0 {
u32 Tz__MenuUtil__GetLaySeq(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z23Tz__MenuUtil__GetLaySeqjjjjjjjj");
extern u8 ttmy_layout asm("ttmy_layout");
extern u8 D_00372348 asm("D_00372348");
extern u8 D_00372380 asm("D_00372380");
// TTMY menu: looks up a layout sequence with Tz__MenuUtil__GetLaySeq on ttmy_layout, using the
// fixed key table and row `a0` of the value table.
/*TARGET 0024efc0*/
u32 to_28dbf8_entry6(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z16to_28dbf8_entry6jjjjjjjj");
u32 to_28dbf8_entry6(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {  // to_28dbf8_entry6
    a2 = a0 * 6;
    u32 r14 = (u32)&ttmy_layout;
    a1 = (u32)&D_00372380;
    u32 tmp = *(u32*)r14;
    u32 tbl = (u32)&D_00372348;
    a0 = tmp;
    a2 += tbl;
    return ((u32(*)(...))Tz__MenuUtil__GetLaySeq)(a0, a1, a2, a3, a4, a5, a6, a7);
}
}  // namespace n0024efc0

// 0024eff8 (was src/anon/batch_w48.cpp)
namespace n0024eff8 {
// vec_copy_at416_if_diff
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
// 0x00232db0: definition moved into src/anon/unit_00231500.cpp

extern void* ttmy_lay_msg asm("ttmy_lay_msg");
extern u32 D_003723a0[] asm("D_003723a0");
void Tz__LayMsg__setMsg_2(void*, u32, s32) asm("Tz__LayMsg__setMsg_2");
// Sets the message of the small pause menu's message layout from a table by index.
/*TARGET 0024eff8*/
void ttmy_set_msg_by_index(s32 i) asm("ttmy_set_msg_by_index");
void ttmy_set_msg_by_index(s32 i) {
    if (!ttmy_lay_msg) return;
    if (!dk_obj2d_is_registered(ttmy_lay_msg)) return;
    u32 v = D_003723a0[i];
    Tz__LayMsg__setMsg_2(ttmy_lay_msg, v, 0);
}
}  // namespace n0024eff8

// 0024f070 (was src/anon/batch_w93.cpp)
namespace n0024f070 {
struct W93Mdl { u8 pad[392]; s32 f392; u8 p2[408 - 396]; u32 f408; u8 p3[432 - 412]; s32 f432; };
struct W93Six { s16 id; s16 pad; s16 val; };
extern s32 ttmy_help_cur_idx asm("ttmy_help_cur_idx");
extern s32 ttmy_cmark_items[] asm("ttmy_cmark_items");
extern u32 ttmy_help_msg_table[] asm("ttmy_help_msg_table");
union W93MdlP { W93Mdl* p; s32 i; };
extern W93MdlP ttmy_sel_item asm("ttmy_sel_item");
extern W93Six D_00372390[] asm("D_00372390");
extern u32 ttmy_layout asm("ttmy_layout");
s32 word_table_372368(void) asm("word_table_372368");
// word_table_372368
s32 dk_obj2d_is_registered(W93Mdl*) asm("dk_obj2d_is_registered");
W93Mdl* Tz__MenuItem__start(s32, s32, s32, u32, u32, u32) asm("Tz__MenuItem__start");
void func_00138c10(W93Mdl*, s32) asm("func_00138c10");
u32 YS__MESSAGE__Get(u32) asm("YS__MESSAGE__Get");
/*TARGET 0024f070*/
// Switches the displayed model slot and reloads/rebinds the model for it.
void Tz__TTMY__CreateHelpWin(s32 idx) asm("Tz__TTMY__CreateHelpWin");
// Switches the displayed model slot and reloads/rebinds the model for it.
void Tz__TTMY__CreateHelpWin(s32 idx)
{
    s32 prev = ttmy_help_cur_idx;
    ttmy_help_cur_idx = idx;
    s32 r = word_table_372368();  // word_table_372368
    u32 res = ttmy_help_msg_table[ttmy_cmark_items[idx] ? idx + 5 : idx];
    if (!dk_obj2d_is_registered(ttmy_sel_item.p)) {
        W93Six* e = &D_00372390[r];
        ttmy_sel_item.p = Tz__MenuItem__start(e->id, 2, 2, ttmy_layout, res, 0);
        ttmy_sel_item.p->f392 = e->val;
        ttmy_sel_item.p->f432 = 2;
    } else if (prev != ttmy_help_cur_idx) {
        W93Six* e = &D_00372390[r];
        func_00138c10(ttmy_sel_item.p, e->id);
        ttmy_sel_item.p->f392 = e->val;
        ttmy_sel_item.p->f408 = YS__MESSAGE__Get(res);
    }
}
}  // namespace n0024f070

// 0024f1a0 (was src/anon/batch_wcx.cpp)
namespace n0024f1a0 {
// 0x00244888: definition moved into src/anon/unit_00242478.cpp
struct E6 { s16 a, b, c; };
extern s32 ttmy_help_cur_idx asm("ttmy_help_cur_idx");
extern u8* ttmy_sel_item asm("ttmy_sel_item");
extern E6 D_00372390[] asm("D_00372390");
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
s32 word_table_372368(s32) asm("word_table_372368");
// word_table_372368
void func_00138c10(u8*, s32) asm("func_00138c10");
// Syncs the selected item sprite of a small menu with its pending animation, once.
/*TARGET 0024f1a0*/
void ttmy_sel_item_sync_anim(void) asm("ttmy_sel_item_sync_anim");
void ttmy_sel_item_sync_anim(void)
{
    if (ttmy_help_cur_idx < 0) return;
    if (!ttmy_sel_item) return;
    if (!dk_obj2d_is_registered(ttmy_sel_item)) return;
    s32 k = word_table_372368(ttmy_help_cur_idx);  // word_table_372368
    s16 v = D_00372390[k].b;
    if (((DkSprite*)ttmy_sel_item)->anim == v) return;
    ttmy_help_cur_idx = -1;
    func_00138c10(ttmy_sel_item, v);
    ((DkSprite*)ttmy_sel_item)->sq_num = -1;
}
}  // namespace n0024f1a0

// 0024f240 (was src/anon/batch_w49.cpp)
namespace n0024f240 {
extern u8* ttmy_sel_item asm("ttmy_sel_item");
extern u32 ttmy_help_cur_idx asm("ttmy_help_cur_idx");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 word_table_372368(u32) asm("word_table_372368");
// word_table_372368
struct E372390 { s16 a, b, c; };
extern E372390 D_00372390[] asm("D_00372390");
// Returns 1 when the small menu's selected item plays the animation for the current entry, or is not shown.
/*TARGET 0024f240*/
s32 ttmy_sel_item_anim_is_current(void) asm("ttmy_sel_item_anim_is_current");
s32 ttmy_sel_item_anim_is_current(void) {
    if (ttmy_sel_item == 0 || !dk_obj2d_is_registered(ttmy_sel_item)) return 1;
    s32 i = word_table_372368(ttmy_help_cur_idx);  // word_table_372368
    return ((DkSprite*)ttmy_sel_item)->anim == D_00372390[i].b;
}
}  // namespace n0024f240

// 0024f2b8 (was src/anon/tiny_more2.cpp)
namespace n0024f2b8 {
extern u32 D_00372368 asm("D_00372368");
/*TARGET 0024f2b8*/
u32 word_table_372368(u32 a0,u32 a1,u32 a2,u32 a3) asm("_Z17word_table_372368jjjj");
u32 word_table_372368(u32 a0,u32 a1,u32 a2,u32 a3) { (void)a1; (void)a2; (void)a3; return *(u32*)((u32)&D_00372368 + ((u32)a0 << 2) + (0)); }
}  // namespace n0024f2b8

// 0024f2d0 (was src/anon/tiny_auto80_queue.cpp)
namespace n0024f2d0 {
extern u32 ttmy_sel_item asm("ttmy_sel_item");
// 0x002251c8: definition moved into src/anon/unit_00224780.cpp

extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
// TTMY menu: forgets the selected item if its object is gone.
/*TARGET 0024f2d0*/
void refresh_global_record() asm("_Z21refresh_global_recordv");
void refresh_global_record() {
    u32 s0 = ttmy_sel_item;
    if (s0 != 0) {
        u32 v0 = dk_obj2d_is_registered(s0);
        u32 t7 = ttmy_sel_item;
        t7 = (v0 != 0) ? t7 : 0;
        ttmy_sel_item = t7;
    }
}
}  // namespace n0024f2d0

// 0024f310 (was src/anon/tiny_auto80_queue.cpp)
namespace n0024f310 {
extern u32 ttmy_sel asm("ttmy_sel");
void save_stack_push(...) asm("save_stack_push");
u32 global_flag_nonzero(...) asm("global_flag_nonzero");
u32 func_002891e8(...) asm("func_002891e8");
// Pushes the menu cursor position onto the save stack.
/*TARGET 0024f310*/
void ttmy_push_cursor_pos() asm("_Z20ttmy_push_cursor_posv");
void ttmy_push_cursor_pos() {
    global_flag_nonzero();  // global_flag_nonzero
    u32 v0 = func_002891e8(ttmy_sel);
    save_stack_push(&v0, 4);
}
}  // namespace n0024f310

// 0024f348 (was src/anon/tiny_auto80_queue.cpp)
namespace n0024f348 {
extern u32 ttmy_sel asm("ttmy_sel");
void save_stack_pop(...) asm("save_stack_pop");
u32 global_flag_nonzero(...) asm("global_flag_nonzero");
void Tz__Select__SetCurrent(...) asm("Tz__Select__SetCurrent");
// Restores the saved list cursor position from the save stack, if one was pushed.
/*TARGET 0024f348*/
void ttmy_pop_cursor_pos() asm("_Z19ttmy_pop_cursor_posv");
void ttmy_pop_cursor_pos() {
    u32 sp0;
    if (global_flag_nonzero() != 0) {  // global_flag_nonzero
        save_stack_pop(&sp0);
        Tz__Select__SetCurrent(ttmy_sel, sp0, 0, (u32)-1, (u32)-1);
        global_flag_nonzero();  // global_flag_nonzero
    }
}
}  // namespace n0024f348

// 0024f398 (was src/anon/batch_w8022_nsa.cpp)
namespace n0024f398 {
struct W8022_Al { virtual void* alloc(u32, void*); };
}  // namespace n0024f398
inline void* operator new[](unsigned int sz, n0024f398::W8022_Al* a) { return a->alloc(sz, 0); }
namespace n0024f398 {
void func_00239700(void*) asm("func_00239700");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
struct W8022_T : DkSprite {  // dk::Sprite constructed in place (was a local u8 view of the same 0x198 bytes)
    W8022_T() { flags = 0; vt = (u32*)&dk_sprite_vtable; func_00239700(&seq); }
    ~W8022_T();
};
void func_00287b18(s32, s32) asm("func_00287b18");
void* Tz__Select__Alloc(s32) asm("Tz__Select__Alloc");
void select_init_with_tables(void*, s32, s32) asm("select_init_with_tables");
void func_00288f48(void*, s32, s32, s32, s32) asm("func_00288f48");
void Tz__SmHelpMsg__SmHelpMsg(void*) asm("Tz__SmHelpMsg__SmHelpMsg");
void Tz__MenuCursor__SetPri(s32, s32) asm("Tz__MenuCursor__SetPri");
u8* func_00103eb0(void) asm("func_00103eb0");
void TASK_MANAGER__create_thread(u32, s32, s32, void*, s32) asm("TASK_MANAGER__create_thread");
void func_0024f698(void) asm("func_0024f698");
typedef void* (*AllocFn)(void*, u32, void*);
extern void** menu_allocator asm("menu_allocator");
extern u8* dk_obj2d_heap asm("dk_obj2d_heap");
extern void* lmmu_top_sel asm("lmmu_top_sel");
extern void* lmmu_sel asm("lmmu_sel");
extern "C" s32 lmmu_layout;
extern "C" s32 D_0035ee40;
extern "C" s32 lmmu_item_info_layout;
extern W8022_T* lmmu_new_marks asm("lmmu_new_marks");
extern void* lmmu_help_msg asm("lmmu_help_msg");
extern "C" u8 D_0035ee50;
extern "C" u8 lmmu_new_mark_bits;
// Opens the LMMU small menu: creates its two selections (5 top entries), help message
// and 5 "new" marks, sets the cursor priority and starts its thread.
/*TARGET 0024f398*/
void Tz__LMMU__Init(void) asm("Tz__LMMU__Init");
void Tz__LMMU__Init(void) {
    void* o;
    func_00287b18(5, 3);
    o = Tz__Select__Alloc(56);
    select_init_with_tables(o, 5, 1);
    lmmu_top_sel = o;
    o = Tz__Select__Alloc(56);
    select_init_with_tables(o, 2, 0);
    lmmu_sel = o;
    func_00288f48(o, 64, 128, 0, 0);
    lmmu_layout = 0;
    D_0035ee40 = 0;
    lmmu_item_info_layout = 0;
    o = (**(AllocFn**)menu_allocator)(menu_allocator, 12, __builtin_return_address(0));
    Tz__SmHelpMsg__SmHelpMsg(o);
    lmmu_help_msg = o;
    D_0035ee50 = 0;
    lmmu_new_marks = new ((W8022_Al*)((U250Root*)dk_obj2d_heap)->alloc) W8022_T[5];
    lmmu_new_mark_bits = 0;
    Tz__MenuCursor__SetPri(30026, -1);
    TASK_MANAGER__create_thread(((U250TaskInfo*)func_00103eb0())->heap, 0, 2000, (void*)func_0024f698, 4096);
}
}  // namespace n0024f398

// 0024f528 (was src/anon/batch_wcx2.cpp)
namespace n0024f528 {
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
// 0x0024b3a0: definition moved into src/anon/unit_00249ef0.cpp

// --------------------
// Menu teardown: free the windows, delete the helper objects and the item panel array.
struct VObj0024f528 { struct { void* f0; void* f4; void* f8; void (*dtor)(VObj0024f528*); void (*del)(VObj0024f528*); }* vt; };
struct Panel0024f528 { struct { void* f0; void* f4; void* f8; void (*dtor)(Panel0024f528*); }* vt; u8 pad[404]; };
struct Alloc0024f528 { struct { void* f0; void (*free)(Alloc0024f528*, void*); }* vt; };
struct Heap0024f528 { u8 pad[20]; Alloc0024f528* a; };
extern void* D_0035ee34_x15360 asm("lmmu_top_sel");
extern void* D_0035ee38_x15361 asm("lmmu_sel");
extern VObj0024f528* D_0035ee3c_x15362 asm("lmmu_layout");
extern VObj0024f528* D_0035ee40 asm("D_0035ee40");
extern VObj0024f528* lmmu_item_info_layout asm("lmmu_item_info_layout");
extern void* D_0035ee4c_x15365 asm("lmmu_help_msg");
extern Panel0024f528* D_0035ee48_x15366 asm("lmmu_new_marks");
extern Alloc0024f528* D_0032ba14_x15367 asm("menu_allocator");
extern Heap0024f528* D_00347f80_x15368 asm("dk_obj2d_heap");
void func_00288b00(void* w) asm("func_00288b00");
void Tz__Select__Free(void* w) asm("Tz__Select__Free");
void Tz__SmHelpMsg__dtor(void* o) asm("Tz__SmHelpMsg__dtor");
// Closes the LMMU small menu: frees its two selections, layouts, item info layout, help
// message and panel array.
/*TARGET 0024f528*/
void Tz__LMMU__Exit(void) asm("Tz__LMMU__Exit");
void Tz__LMMU__Exit(void)
{
    void* w;
    if ((w = D_0035ee34_x15360) != 0) { func_00288b00(w); Tz__Select__Free(w); D_0035ee34_x15360 = 0; }
    if ((w = D_0035ee38_x15361) != 0) { func_00288b00(w); Tz__Select__Free(w); D_0035ee38_x15361 = 0; }
    if (D_0035ee3c_x15362) { D_0035ee3c_x15362->vt->del(D_0035ee3c_x15362); D_0035ee3c_x15362 = 0; }
    if (D_0035ee40) { D_0035ee40->vt->del(D_0035ee40); D_0035ee40 = 0; }
    if (lmmu_item_info_layout) { lmmu_item_info_layout->vt->del(lmmu_item_info_layout); lmmu_item_info_layout = 0; }
    if ((w = D_0035ee4c_x15365) != 0) { Tz__SmHelpMsg__dtor(w); D_0032ba14_x15367->vt->free(D_0032ba14_x15367, w); D_0035ee4c_x15365 = 0; }
    if (D_0035ee48_x15366) {
        Panel0024f528* e = D_0035ee48_x15366 + ((s32*)D_0035ee48_x15366)[-1];
        Panel0024f528* q;
        for (;;) {
            q = D_0035ee48_x15366;
            if (q == e) break;
            e--;
            e->vt->dtor(e);
        }
        D_00347f80_x15368->a->vt->free(D_00347f80_x15368->a, (s32*)q - 1);
        D_0035ee48_x15366 = 0;
    }
}
}  // namespace n0024f528

// 0024f698 (was src/tozawa/smenu_lm.cpp)
namespace Tz { // method 0024f698
extern u32 lmmu_lead_data_id asm("lmmu_lead_data_id");
void func_002430d8(u32) asm("func_002430d8");
void func_00102448(u32, u32) asm("func_00102448");
void Tz__LMMU__Setup() asm("Tz__LMMU__Setup");
void func_00242678(u32) asm("func_00242678");
void YI__IMAGE_CACHE__Clear() asm("YI__IMAGE_CACHE__Clear");
extern "C" u32 Tz__LMMU__Control() asm("Tz__LMMU__Control");
void Tz__LMMU__Draw() asm("Tz__LMMU__Draw");
// LMMU menu pause thread: loads its data, sets it up, then runs control and draw every
// frame until the menu exits.
/*TARGET 0024f698*/
void LMMU::PauseThread(TASK* task) {
    u32 taskAddr = (u32)task;
    func_002430d8(lmmu_lead_data_id);
    func_00102448(taskAddr, 1);
    Tz__LMMU__Setup();
    func_00242678(12022);
    while (1) {
        YI__IMAGE_CACHE__Clear();  // clear_64_entries_24
        if (Tz__LMMU__Control() != 0) {
            return;
        }
        Tz__LMMU__Draw();
        func_00102448(taskAddr, 0);
    }
}
}  // Tz

// 0024f710 (was whole asm in src/anon/batch_w3897.s): menu slot setup. The item pointer `o` is reused for the
// lookups of the second loop; that reuse is what gives it its register.
namespace n0024f710 {
struct Ent36 { u8 pad0[8]; u8 name[8]; s8 f10; u8 flag; u16 f12; u8 pad14[8]; s8 req[4]; u8 pad32[4]; };
u8* menu_alloc_caller(u32) asm("menu_alloc_caller");
void func_0031a838(u8*) asm("func_0031a838");
void YI__IMAGE_FREEZE__IMAGE_FREEZE(u8*) asm("YI__IMAGE_FREEZE__IMAGE_FREEZE");
void YI__LAYOUT__LAYOUT(u8*) asm("YI__LAYOUT__LAYOUT");
void Tz__MenuUtil__CreateLay(u8*, s32, s32, s32, s32, s32, s32, s32, s32) asm("Tz__MenuUtil__CreateLay");
void Tz__Layout__SetImageCache(u8*) asm("Tz__Layout__SetImageCache");
s32 Tz__SubMenu__isSetNew(s32, s32) asm("Tz__SubMenu__isSetNew");
void Tz__Select__SetItem(void*, s32, s32, s32, u8*, s32, u8*, u8*) asm("Tz__Select__SetItem");
u8* func_002891b8(void*, s32) asm("func_002891b8");
s32 func_0023aa98(u8*) asm("func_0023aa98");
s32 func_0023aa78(u8*) asm("func_0023aa78");
s32 Tz__MenuUtil__GetAlignType(s32) asm("Tz__MenuUtil__GetAlignType");
s32 func_0028ddd8(s32) asm("func_0028ddd8");
void func_001395f8(u8*) asm("func_001395f8");
void func_00139570(u8*) asm("func_00139570");
s32 func_002892f8(void*) asm("func_002892f8");
void func_00138c68(u8*, s32, s32) asm("func_00138c68");
void Tz__Select__SetCurrent(void*, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
s32 func_002891e8(void*) asm("func_002891e8");
void Tz__SmHelpMsg__Create(void*, s32, u8*, u8*, u8*, u8*, u8*, u8*, u8*, s32, Ent36*, s32, s32) asm("Tz__SmHelpMsg__Create");
void hbte_pop_cursor_pos(void) asm("hbte_pop_cursor_pos");
void Tz__LMMU__LoopAll(void) asm("Tz__LMMU__LoopAll");
void func_0024fef8(void) asm("func_0024fef8");
s32 func_001a6d08(s32) asm("func_001a6d08");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_00287cc0(s32) asm("func_00287cc0");
s32 func_002887c8(void) asm("func_002887c8");
void func_00288750(void (*)(void)) asm("func_00288750");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 tz_layout_vtable[] asm("tz_layout_vtable");
static inline u8* NewLayout(void) {
    u8* o = menu_alloc_caller(160);
    *(u8**)o = dk_obj2d_vtable;
    func_0031a838(o + 12);
    *(u8**)o = tz_layout_vtable;
    YI__IMAGE_FREEZE__IMAGE_FREEZE(o + 24);
    YI__LAYOUT__LAYOUT(o + 48);
    return o;
}
extern "C" u8 D_0035ee50;
extern "C" u8 lmmu_new_mark_bits;
extern u8* lmmu_layout asm("lmmu_layout");
extern u8* D_0035ee40 asm("D_0035ee40");
extern u8* lmmu_item_info_layout asm("lmmu_item_info_layout");
extern u8* lmmu_help_msg asm("lmmu_help_msg");
extern void* lmmu_top_sel asm("lmmu_top_sel");
extern Ent36 D_00372490[] asm("D_00372490");
extern s16 D_00372448[][3] asm("D_00372448");
extern "C" u8 D_00372440[];
extern "C" u8 D_00372468[];
extern "C" u8 D_00372470[];
extern "C" u8 D_00372478[];
extern "C" u8 D_00372480[];
extern "C" u8 D_00372488[];
// Sets up the LMMU menu: creates its layout and image cache, fills the item list
// (marking new entries) and sets alignment and positions.
void Tz__LMMU__Setup(void) asm("Tz__LMMU__Setup");
void Tz__LMMU__Setup(void) {
    s32 i, j, ok;
    s32 sel;
    s32 n, w, half;
    u8* o;
    sel = 0;
    D_0035ee50 = 0;
    lmmu_layout = NewLayout();
    Tz__MenuUtil__CreateLay(lmmu_layout, 30002, 0, 0, 30, 32, 0, 0, 0);
    Tz__Layout__SetImageCache(lmmu_layout);
    for (i = 0; i < 5; i++) {
        o = 0;
        ok = 1;
        for (j = 0; j < 4; j++) {
            s32 t = D_00372490[i].req[j];
            if (t < 0) break;
            if (!func_001a6d08(t)) { ok = 0; break; }
        }
        if (ok) {
            if (Tz__SubMenu__isSetNew(6, i) == 0) lmmu_new_mark_bits |= 1 << i;
            if (D_00372490[i].f10) sel = i;
            Tz__Select__SetItem(lmmu_top_sel, i, 0, 0, lmmu_layout, D_00372490[i].f12, (u8*)&D_00372490[i], D_00372490[i].name);
            o = func_002891b8(lmmu_top_sel, i);
            s32 p = func_0023aa98(o + 24);
            ((DkSpriteMessage*)o)->align_type = Tz__MenuUtil__GetAlignType(p);
            ((DkSpriteMessage*)o)->font_type = func_0028ddd8(p);
            func_001395f8(o);
        }
        if (!(D_00372490[i].flag&1)) func_00139570(o);
    }
    i = 0;
    n = func_002892f8(lmmu_top_sel);
    o = func_002891b8(lmmu_top_sel, 0);
    w = func_0023aa78(o + 24);
    half = (w * n) / 2;
    for (; i < n; i++) {
        o = func_002891b8(lmmu_top_sel, i);
        func_00138c68(o, 0, -half + w * i);
    }
    Tz__Select__SetCurrent(lmmu_top_sel, sel, 0, -1, -1);
    sel = func_002891e8(lmmu_top_sel);
    Tz__Select__SetCurrent(lmmu_top_sel, sel, 1, 0, 2);
    Tz__SmHelpMsg__Create(lmmu_help_msg, 30003, lmmu_layout, D_00372440, D_00372468, D_00372470, D_00372478, D_00372480, D_00372488, 5310, &D_00372490[sel], 0, 0);
    lmmu_item_info_layout = NewLayout();
    Tz__MenuUtil__CreateLay(lmmu_item_info_layout, 30002, 0, 0, D_00372448[sel][0], D_00372448[sel][2], 0, 0, 0);
    Tz__Layout__SetImageCache(lmmu_item_info_layout);
    D_0035ee40 = NewLayout();
    Tz__MenuUtil__CreateLay(D_0035ee40, 30019, 0, 0, 33, 35, 0, 0, 0);
    Tz__Layout__SetImageCache(D_0035ee40);
    func_00287bd0(0, 0);
    func_00287cc0(0);
    if (func_002887c8()) {
        Tz__LMMU__LoopAll();
        D_0035ee50 = 1;
        func_00288750(func_0024fef8);
    }
}
}  // namespace n0024f710
