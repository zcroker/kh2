/*
 * System overview: the HBTE pause screen and the TRTE screen control.
 * What it does in the game: small menus run in their own pause thread; the names start with KH2
 * world codes (probably "hb" = Hollow Bastion, "tr" = Space Paranoids). Each shows a list with
 * item info, cleared state, scores and "new" marks.
 * Main classes: Tz::HBTE (PauseThread, Init, Setup, Control, Draw, LoopAll, Exit) and Tz::TRTE
 * (Control, CtrlTop, Draw, CreateScore, GetSeqInfo).
 * Connections: TASK_MANAGER::create_thread, MENU::pauseExit, Tz::MenuCursor, Tz::MenuUtil;
 * TRTE setup is in unit_00247ff0.cpp.
 */
// Linked unit 0x00249ef0-0x0024b588.
#include "../common/types.h"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../tozawa/smenu_hb.hpp"
#include "../harata/libdk/sprite_obj.h"

// 00249ef0 (was src/anon/batch_w99.cpp)
namespace n00249ef0 {
struct E249e { u8 pad[8]; u8 sub[8]; s8 on; u8 pad2; u16 id; u8 pad3[16]; };
extern E249e trte_sel_options[] asm("trte_sel_options");
extern u32 trte_sel asm("trte_sel");
extern u32 trte_layout asm("trte_layout");
extern u32 trte_help_msg asm("trte_help_msg");
void Tz__Select__SetItem(u32, s32, s32, s32, u32, u16, E249e*, void*) asm("Tz__Select__SetItem");
u8* func_002891b8(u32, s32) asm("func_002891b8");
u32 func_0023aa78(void*) asm("func_0023aa78");
u32 func_0023aa98(void*) asm("func_0023aa98");
void Tz__Select__SetExOffset(u32, s32, u32, s32) asm("Tz__Select__SetExOffset");
u32 Tz__MenuUtil__GetAlignType(u32) asm("Tz__MenuUtil__GetAlignType");
// mod10_classify_012
u32 func_0028ddd8(u32) asm("func_0028ddd8");
void func_001395f8(u8*) asm("func_001395f8");
void Tz__Select__SetCurrent(u32, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void func_002b4388_249ef0(u32, E249e*, s32) asm("func_002b4388");
// Sets up the TRTE option select list: sets up the two options with their layout text,
// offsets, alignment and font, selects the one marked as default and shows its help
// text.
/*TARGET 00249ef0*/
void Tz__TRTE__SetupSel(void) asm("Tz__TRTE__SetupSel");
void Tz__TRTE__SetupSel(void)
{
    s32 i;
    s32 sel = 0;
    for (i = 0; i < 2; i++) {
        if (trte_sel_options[i].on) sel = i;
        Tz__Select__SetItem(trte_sel, i, 0, 0, trte_layout, trte_sel_options[i].id, &trte_sel_options[i], trte_sel_options[i].sub);
        u8* o = func_002891b8(trte_sel, i);
        Tz__Select__SetExOffset(trte_sel, i, func_0023aa78(o + 24), 0);
        u32 x = func_0023aa98(o + 24);
        ((DkSpriteMessage*)o)->align_type = Tz__MenuUtil__GetAlignType(x);
        ((DkSpriteMessage*)o)->font_type = func_0028ddd8(x);
        func_001395f8(o);
    }
    Tz__Select__SetCurrent(trte_sel, sel, 1, 0, 2);
    func_002b4388_249ef0(trte_help_msg, &trte_sel_options[sel], 0);
}
}  // namespace n00249ef0

// 0024a048 (was src/anon/batch_w86.cpp)
namespace n0024a048 {
struct Info { u8 p0[4]; s16 anim; };
extern void* trte_layout asm("trte_layout");
extern void* trte_top_sel asm("trte_top_sel");
extern void* trte_item_info_layout asm("trte_item_info_layout");
extern void* D_0035ed7c asm("D_0035ed7c");
extern void* D_0035ed84 asm("D_0035ed84");
extern void* trte_score_msg asm("trte_score_msg");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_0023f0c0(void*) asm("func_0023f0c0");
void func_0023f070(void*, s32, s32) asm("func_0023f070");
s32 func_0028acc8(void*) asm("func_0028acc8");
void func_0028ab20(void*) asm("func_0028ab20");
void* func_002891e8(void*) asm("func_002891e8");
Info* trte_get_item_info(void*) asm("trte_get_item_info");
void func_0028da70(void*, s32) asm("func_0028da70");
/*TARGET 0024a048*/
// 0x00245be8: definition moved into src/anon/unit_00242478.cpp
void Tz__TRTE__LoopAll(void) asm("Tz__TRTE__LoopAll");
// 0x00245be8: definition moved into src/anon/unit_00242478.cpp
void Tz__TRTE__LoopAll(void)
{
    if (dk_obj2d_is_registered(trte_layout) && func_0023f0c0(trte_layout) != 32) func_0023f070(trte_layout, 32, -1);
    if (func_0028acc8(trte_top_sel)) {
        func_0028ab20(trte_top_sel);
        Info* in = trte_get_item_info(func_002891e8(trte_top_sel));
        if (dk_obj2d_is_registered(trte_item_info_layout) && func_0023f0c0(trte_item_info_layout) != in->anim) func_0023f070(trte_item_info_layout, in->anim, -1);
    }
    if (dk_obj2d_is_registered(D_0035ed7c) && func_0023f0c0(D_0035ed7c) != 35) func_0023f070(D_0035ed7c, 35, -1);
    func_0028da70(D_0035ed84, 33);
    func_0028da70(trte_score_msg, 41);
}
}  // namespace n0024a048

// 0024a150 (was unwritten gap: TR fade-out, like 0x248828)
namespace n0024a150 {
typedef void (*VFn)(...);
struct VObj { VFn* vt; };
extern VObj* trte_layout asm("trte_layout");
extern VObj* trte_item_info_layout asm("trte_item_info_layout");
extern VObj* D_0035ed7c asm("D_0035ed7c");
extern VObj* D_0035ed84 asm("D_0035ed84");
extern VObj* trte_score_msg asm("trte_score_msg");
extern u32 trte_top_sel asm("trte_top_sel");
extern u32 trte_sel asm("trte_sel");
s32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
s32 func_0028acc8(u32) asm("func_0028acc8");
void func_0028abe0(u32) asm("func_0028abe0");
void trte_leave_new_marks(void) asm("trte_leave_new_marks");
void func_0028ce38(void) asm("func_0028ce38");
// TRTE menu: calls leave on its layouts that are still on screen.
void func_0024a150(void) asm("func_0024a150");
void func_0024a150(void) {
    if (dk_obj2d_is_registered((u32)trte_layout)) trte_layout->vt[5](trte_layout);
    if (dk_obj2d_is_registered((u32)trte_item_info_layout)) trte_item_info_layout->vt[5](trte_item_info_layout);
    if (dk_obj2d_is_registered((u32)D_0035ed7c)) D_0035ed7c->vt[5](D_0035ed7c);
    if (func_0028acc8(trte_top_sel)) func_0028abe0(trte_top_sel);
    if (func_0028acc8(trte_sel)) func_0028abe0(trte_sel);
    if (dk_obj2d_is_registered((u32)D_0035ed84)) D_0035ed84->vt[5](D_0035ed84);
    if (dk_obj2d_is_registered((u32)trte_score_msg)) trte_score_msg->vt[5](trte_score_msg);
    trte_leave_new_marks();
    func_0028ce38();
}
}  // namespace n0024a150
// 0024a260 (was unwritten gap: pause callback)
namespace n0024a260 {
extern u8 D_0035ed94 asm("D_0035ed94");
void func_0024a260(void) asm("func_0024a260");
void func_0024a260(void) { D_0035ed94 = 0; }
}  // namespace n0024a260

// 0024a270 (was src/anon/batch_w91.cpp)
namespace n0024a270 {
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
// --- 0024a270
s32 func_00287bc0(void) asm("func_00287bc0");
void Tz__MenuBase__SaveMode(void) asm("Tz__MenuBase__SaveMode");
// copy_globals_3words
u32 func_00287db0(void) asm("func_00287db0");
u32 func_0028acc8(u32) asm("func_0028acc8");
void MENU__pauseExit(void) asm("MENU__pauseExit");
void Tz__TRTE__CtrlTop(void) asm("Tz__TRTE__CtrlTop");
void trte_ctrl_sel(void) asm("trte_ctrl_sel");
extern u32 trte_top_sel asm("trte_top_sel");
extern u32 trte_sel asm("trte_sel");
extern u8* trte_layout asm("trte_layout");
extern u8* D_0035ed7c asm("D_0035ed7c");
extern u8* trte_item_info_layout asm("trte_item_info_layout");
// Menu control loop for a small pause menu: exits when nothing is open, otherwise runs
// the top or selection step.
/*TARGET 0024a270*/
u32 Tz__TRTE__Control(void) asm("Tz__TRTE__Control");
u32 Tz__TRTE__Control(void) {
    s32 s = func_00287bc0();
    Tz__MenuBase__SaveMode();  // copy_globals_3words
    if (func_00287db0()) {
        if (!func_0028acc8(trte_top_sel) && !func_0028acc8(trte_sel) && !dk_obj2d_is_registered(trte_layout) && !dk_obj2d_is_registered(D_0035ed7c) && !dk_obj2d_is_registered(trte_item_info_layout)) {
            MENU__pauseExit();
            return 1;
        }
    } else switch (s) {
        case 0: Tz__TRTE__CtrlTop(); break;
        case 1: trte_ctrl_sel(); break;
    }
    return 0;
}
}  // namespace n0024a270

// 0024a348 (was src/anon/batch_wcx2.cpp)
// shared by the functions below (was copied into each namespace)
struct VecD;
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));

namespace n0024a348 {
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
extern u32 trte_top_sel asm("trte_top_sel");
// 0x00245eb8: definition moved into src/anon/unit_00242478.cpp

// --------------------
extern u8 D_0035ed94 asm("D_0035ed94");
s32 func_00287cd0() asm("func_00287cd0");
s32 func_00289380_x9460(s32) asm("select_update_input");
s32 func_00289310_x9461(s32) asm("func_00289310");
s32 func_0028ae28_x9462(s32, s32) asm("func_0028ae28");
void func_002426a0(s32) asm("func_002426a0");
void Tz__TRTE__LoopAll() asm("Tz__TRTE__LoopAll");
void func_00287c90(s32) asm("func_00287c90");
void Tz__TRTE__CreateNewMark() asm("Tz__TRTE__CreateNewMark");
void func_0024b1f8() asm("func_0024b1f8");
s32 func_00287df0_k5(s32, s32, s32, void (*)(), s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
void trte_push_cursor_pos() asm("trte_push_cursor_pos");
void func_002535b0(s32) asm("func_002535b0");
void func_00288658(s32, s32) asm("func_00288658");
void func_0024a150() asm("func_0024a150");
void Tz__MenuBasic__StartFade(void (*)()) asm("Tz__MenuBasic__StartFade");
void func_00287da0() asm("func_00287da0");
void Tz__TRTE__SetupSel() asm("Tz__TRTE__SetupSel");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_00287cc0(s32) asm("func_00287cc0");
// Control step of the top page of the TRTE world pause menu: moves the cursor, updates
// the new marks and opens the chosen entry.
/*TARGET 0024a348*/
void Tz__TRTE__CtrlTop() asm("Tz__TRTE__CtrlTop");
void Tz__TRTE__CtrlTop() {
    s32 a = func_00287cd0();
    s32 r = func_00289380_x9460(trte_top_sel);
    if (D_0035ed94) return;
    if (r != -1 || func_00289310_x9461(trte_top_sel)) {
        if (!func_0028ae28_x9462(trte_top_sel, 0)) {
            func_002426a0(0);
            Tz__TRTE__LoopAll();
        }
    }
    if (!a && func_0028ae28_x9462(trte_top_sel, 0)) {
        func_00287c90(1);
        Tz__TRTE__CreateNewMark();
    }
    if (func_00242848(func_00287df0_k5(r, func_00289310_x9461(trte_top_sel), 1, func_0024b1f8, 1))) return;
    switch (r) {
    case -6:
        trte_push_cursor_pos();
        func_002535b0(3);
        func_00288658(2, 104);
        Tz__MenuBasic__StartFade(func_0024a150);
    case -4: case -2:
        func_00287da0();
        break;
    case -5: case -3: case -1:
        break;
    case 0: case 1: case 2:
        Tz__TRTE__SetupSel();
        func_00287bd0(1, 0);
        func_00287cc0(0);
        break;
    }
}
}  // namespace n0024a348

// .rodata words read by other code (retail bytes, in place)
namespace r00371e78 {
extern const u32 R_00371e78[1] asm("D_00371e78") __attribute__((aligned(4))) = { 0x3d003c };
}  // namespace r00371e78

// 0024a4d0 (was src/anon/batch_wcx2b.cpp)
namespace n0024a4d0 {
s32 func_00287cd0(void) asm("func_00287cd0");
s32 select_update_input(s32) asm("select_update_input");
s32 func_0028acc8(s32) asm("func_0028acc8");
s32 func_00289310(s32) asm("func_00289310");
void func_0028abe0(s32) asm("func_0028abe0");
s32 func_002891e8(s32) asm("func_002891e8");
s32 Tz__TRTE__GetSeqInfo(void) asm("Tz__TRTE__GetSeqInfo");
void func_002b4388(s32, const char*, s32) asm("func_002b4388");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_00287cc0(s32) asm("func_00287cc0");
s32 func_0028ae28(s32, s32) asm("func_0028ae28");
void func_0028ab20(s32) asm("func_0028ab20");
void func_00287c90(s32) asm("func_00287c90");
void Tz__MenuBase__PadSE(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
void func_0028aa40(s32) asm("func_0028aa40");
void func_00287b08(s32) asm("func_00287b08");
void func_00287da0(void) asm("func_00287da0");
extern s32 trte_top_sel asm("trte_top_sel");
extern s32 trte_sel asm("trte_sel");
extern s32 trte_help_msg asm("trte_help_msg");
extern char D_00371f30[] asm("D_00371f30");
extern char D_00371ee8[][36] asm("D_00371ee8");
extern s16 D_00371e78[] asm("D_00371e78");
// Control loop of the TRTE menu selection: reads input, moves the cursor and starts the
// chosen sequence or leaves.
/*TARGET 0024a4d0*/
void trte_ctrl_sel(void) asm("trte_ctrl_sel");
void trte_ctrl_sel(void) {
    s32 mode = func_00287cd0();
    s32 r = select_update_input(trte_sel);
    s32 v;
    if (mode == 2) {
        if (func_0028acc8(trte_sel)) {
            if (r == -1 && !func_00289310(trte_sel)) return;
            func_0028abe0(trte_sel);
            return;
        }
        v = func_002891e8(trte_top_sel);
        if (v == 1 && Tz__TRTE__GetSeqInfo()) {
            func_002b4388(trte_help_msg, D_00371f30, 0);
        } else {
            func_002b4388(trte_help_msg, D_00371ee8[v], 0);
        }
        func_00287bd0(0, 0);
        func_00287cc0(1);
        return;
    }
    if (r != -1 || func_00289310(trte_sel)) {
        if (!func_0028ae28(trte_sel, 0)) func_0028ab20(trte_sel);
    }
    if (mode == 0 && func_0028ae28(trte_sel, 0)) func_00287c90(1);
    Tz__MenuBase__PadSE(r, func_00289310(trte_sel), 0, 0, 1);
    switch (r) {
    case -4:
    case -3:
        break;
    case -2:
    case 1:
        func_0028aa40(trte_sel);
        func_00287c90(1);
        break;
    case 0: {
        s32 k = func_002891e8(trte_top_sel);
        if (k == 1 && Tz__TRTE__GetSeqInfo()) v = 62;
        else v = D_00371e78[k];
        func_00287b08(v);
        func_00287da0();
        break;
    }
    }
}
}  // namespace n0024a4d0

// 0024a710 (was src/anon/batch_w1579_g.cpp)
namespace n0024a710 {
struct Ta710 { s16 a; s16 b; s16 c; };
extern s32 trte_top_sel asm("trte_top_sel");
extern s32 trte_sel asm("trte_sel");
extern s32 trte_layout asm("trte_layout");
extern s32 D_0035ed7c asm("D_0035ed7c");
extern s32 trte_item_info_layout asm("trte_item_info_layout");
extern s32 D_0035ed84 asm("D_0035ed84");
extern s32 trte_score_msg asm("trte_score_msg");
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
Ta710* trte_get_item_info(s32) asm("trte_get_item_info");
void func_0028dac8(s32, s32) asm("func_0028dac8");
void func_0028ce38(void) asm("func_0028ce38");
void trte_clear_select_items(void) asm("trte_clear_select_items");
s32 Tz__MenuCursor__isExist(s32) asm("Tz__MenuCursor__isExist");
void Tz__MenuCursor__Create(s32, s32, s32, s32, s32, s32) asm("Tz__MenuCursor__Create");
s32 func_002891d0(s32) asm("func_002891d0");
void Tz__MenuCursor__SetParent(s32, s32) asm("Tz__MenuCursor__SetParent");
void record408_alloc_init(s32) asm("record408_alloc_init");
s32 func_00287c50(void) asm("func_00287c50");
void Tz__MenuCursor__SetType(s32, s32) asm("Tz__MenuCursor__SetType");
void Tz__TRTE__DrawSelector(s32, s32, s32) asm("Tz__TRTE__DrawSelector");
struct NoTaila710 { ~NoTaila710() {} };
// Draws the TRTE menu: its layout, list with item info and cursor.
/*TARGET 0024a710*/
void Tz__TRTE__Draw(void) asm("Tz__TRTE__Draw");
void Tz__TRTE__Draw(void) {
    NoTaila710 nt;
    s32 mode = func_00287bc0();
    s32 sub = func_00287cd0();
    if (func_00287db0() != 0) {
        if (func_002887c8() == 0) {
            func_0028dae0(trte_layout, 31);
            if (func_0028acc8(trte_top_sel) != 0 && dk_obj2d_is_registered(trte_item_info_layout) != 0) {
                func_0028dae0(trte_item_info_layout, trte_get_item_info(func_002891e8(trte_top_sel))->b);
            }
            func_0028dae0(D_0035ed7c, 34);
            if (func_0028acc8(trte_top_sel) != 0 && func_0028acb8(trte_top_sel) == 0) {
                func_0028aa40(trte_top_sel);
            }
            if (func_0028acc8(trte_sel) != 0 && func_0028acb8(trte_sel) == 0) {
                func_0028aa40(trte_sel);
            }
            func_0028dac8(D_0035ed84, 32);
            func_0028dac8(trte_score_msg, 40);
        }
        func_0028ce38();
    }
    trte_clear_select_items();
    if (func_00287db0() == 0) {
        s32 obj = mode == 0 ? trte_top_sel : trte_sel;
        s32 side = mode != 0;
        if (func_0028acc8(obj) != 0 && sub == 1) {
            if (Tz__MenuCursor__isExist(side) == 0) {
                Tz__MenuCursor__Create(side, 0, 0, trte_layout, 15, 14);
                Tz__MenuCursor__SetParent(side, func_002891d0(obj));
            }
        } else if (sub == 2 && Tz__MenuCursor__isExist(side) != 0) {
            record408_alloc_init(side);
        }
        if (func_00287c50() != 0 && Tz__MenuCursor__isExist(0) != 0) {
            Tz__MenuCursor__SetType(0, side);
        }
        Tz__TRTE__DrawSelector(obj, mode, side);
    }
}
}  // namespace n0024a710

// 0024a948 (was src/anon/batch_w108.cpp)
namespace n0024a948 {
struct Msg24a { u8 data[36]; };
struct Ent24a { u16 f0; u16 f2; s16 id; };
extern u32 trte_item_info_layout asm("trte_item_info_layout");
extern u32 trte_help_msg asm("trte_help_msg");
extern Msg24a D_00371ee8[] asm("D_00371ee8");
extern Msg24a D_00371f30 asm("D_00371f30");
extern Msg24a trte_sel_options[] asm("trte_sel_options");
s32 func_00289310(void*) asm("func_00289310");
s32 func_002891e8(void*) asm("func_002891e8");
void func_002890e0(void*, s32, s32, s32, s32) asm("func_002890e0");
void Tz__Select__SetSeqNum(void*, s32, s32, s32, s32, s32, s32) asm("Tz__Select__SetSeqNum");
Ent24a* trte_get_item_info(s32) asm("trte_get_item_info");
void func_0023f070(u32, s32, s32) asm("func_0023f070");
void trte_mark_current_seen(void) asm("trte_mark_current_seen");
s32 Tz__MenuCursor__isExist(void*) asm("Tz__MenuCursor__isExist");
s32 func_002891d0(void*) asm("func_002891d0");
void Tz__MenuCursor__SetParent(void*, s32) asm("Tz__MenuCursor__SetParent");
// record408_set_and_refresh
s32 Tz__TRTE__GetSeqInfo(void) asm("Tz__TRTE__GetSeqInfo");
void func_002b4388(u32, void*, s32) asm("func_002b4388");
s32 func_001a6d08(s32) asm("func_001a6d08");
void func_00139858(s32) asm("func_00139858");
void dk__Obj2D__hideGroup(s32) asm("dk__Obj2D__hideGroup");
// Draws the selector of the TRTE world pause menu: sets each item's sequence number,
// marks the current one as seen and shows the cursor.
/*TARGET 0024a948*/
void Tz__TRTE__DrawSelector(void* obj, s32 quiet, void* target) asm("Tz__TRTE__DrawSelector");
void Tz__TRTE__DrawSelector(void* obj, s32 quiet, void* target)
{
    s32 kind;

    if (!func_00289310(obj)) return;
    kind = func_002891e8(obj);
    func_002890e0(obj, 1, 2, 0, -1);
    Tz__Select__SetSeqNum(obj, kind, 1, 1, 2, 0, -1);
    if (!quiet) {
        func_0023f070(trte_item_info_layout, trte_get_item_info(kind)->id, -1);
        trte_mark_current_seen();
    }
    if (Tz__MenuCursor__isExist(target)) {
        Tz__MenuCursor__SetParent(target, func_002891d0(obj));  // record408_set_and_refresh
    }
    if (!quiet) {
        if (kind == 1 && Tz__TRTE__GetSeqInfo()) {
            func_002b4388(trte_help_msg, &D_00371f30, 0);
        } else {
            func_002b4388(trte_help_msg, &D_00371ee8[kind], 0);
        }
    } else {
        func_002b4388(trte_help_msg, &trte_sel_options[kind], 0);
    }
    if (!func_001a6d08(9)) return;
    if (Tz__TRTE__GetSeqInfo()) return;
    if (kind == 1) {
        func_00139858(100);
    } else {
        dk__Obj2D__hideGroup(100);
    }
}
}  // namespace n0024a948

// 0024ab00 (was src/anon/batch_w67.cpp)
namespace n0024ab00 {
// 001c8788: test-and-set of a flag bit
// 0x1c8788: moved to src/yasui/libys/summon.cpp

extern void* trte_top_sel asm("trte_top_sel");
extern void* trte_sel asm("trte_sel");
s32 func_002892f8(void*) asm("func_002892f8");
s32 func_0028acc8(void*) asm("func_0028acc8");
void select_clear_items(void*) asm("select_clear_items");
/*TARGET 0024ab00*/
// 0024ab00
void trte_clear_select_items(void) asm("trte_clear_select_items");
// 0024ab00
void trte_clear_select_items(void)
{
    if (trte_top_sel) {
        s32 a = func_002892f8(trte_top_sel);
        if (!func_0028acc8(trte_top_sel) && a) select_clear_items(trte_top_sel);
    }
    if (trte_sel) {
        s32 a = func_002892f8(trte_sel);
        if (!func_0028acc8(trte_sel) && a) select_clear_items(trte_sel);
    }
}
}  // namespace n0024ab00

// 0024abb0 (was src/anon/tiny_auto80_queue.cpp)
namespace n0024abb0 {
extern u32 trte_top_sel asm("trte_top_sel");
void save_stack_push(...) asm("save_stack_push");
u32 global_flag_nonzero(...) asm("global_flag_nonzero");
u32 func_002891e8(...) asm("func_002891e8");
// Pushes the menu cursor position onto the save stack.
/*TARGET 0024abb0*/
void trte_push_cursor_pos() asm("_Z20trte_push_cursor_posv");
void trte_push_cursor_pos() {
    global_flag_nonzero();  // global_flag_nonzero
    u32 cursorPos = func_002891e8(trte_top_sel);
    save_stack_push(&cursorPos, 4);
}
}  // namespace n0024abb0

// 0024abe8 (was src/anon/tiny_auto80_queue.cpp)
namespace n0024abe8 {
extern u32 trte_top_sel asm("trte_top_sel");
void save_stack_pop(...) asm("save_stack_pop");
u32 global_flag_nonzero(...) asm("global_flag_nonzero");
void Tz__Select__SetCurrent(...) asm("Tz__Select__SetCurrent");
// Restores the saved list cursor position from the save stack, if one was pushed.
/*TARGET 0024abe8*/
void trte_pop_cursor_pos() asm("_Z19trte_pop_cursor_posv");
void trte_pop_cursor_pos() {
    u32 sp0;
    if (global_flag_nonzero() != 0) {  // global_flag_nonzero
        save_stack_pop(&sp0);
        Tz__Select__SetCurrent(trte_top_sel, sp0, 0, (u32)-1, (u32)-1);
        global_flag_nonzero();  // global_flag_nonzero
    }
}
}  // namespace n0024abe8

// 0024ac38 (was src/anon/tiny_auto80_queue.cpp)
namespace n0024ac38 {
extern u8  D_00371ee8 asm("D_00371ee8");
extern u8  D_00371f30 asm("D_00371f30");
u32 Tz__TRTE__GetSeqInfo(...) asm("Tz__TRTE__GetSeqInfo");
// TRTE menu: returns the sequence info entry for an index, using another entry for index
// 1 in one case.
/*TARGET 0024ac38*/
u32 entry36_by_index(u32 index) asm("_Z16entry36_by_indexj");
u32 entry36_by_index(u32 index) {
    u32 offset = index * 36;
    u32 result = (u32)&D_00371ee8 + offset;
    if (index == 1) {
        if (Tz__TRTE__GetSeqInfo() != 0) {
            result = (u32)&D_00371f30;
        }
    }
    return result;
}
}  // namespace n0024ac38

// 0024ac88 (was src/anon/batch_w1796.cpp)
namespace n0024ac88 {
struct S24_w1796 { u8 pad[28]; s8 a[4]; s8 b[4]; };
s32 func_001a6d08(s32) asm("func_001a6d08");
extern S24_w1796 D_00371f30 asm("D_00371f30");
// TRTE menu check: returns 1 if all story flags in the first list are set and none in
// the second list are.
/*TARGET 0024ac88*/
s32 Tz__TRTE__GetSeqInfo(void) asm("Tz__TRTE__GetSeqInfo");
s32 Tz__TRTE__GetSeqInfo(void) {
    s32 r = 1;
    s32 i;
    S24_w1796* d = &D_00371f30;
    s8* p = d->a;
    for (i = 0; i < 4; i++) {
        s32 c = *p++;
        if (c < 0) break;
        if (!func_001a6d08(c)) { r = 0; break; }
    }
    if (r) {
        for (i = 0; i < 4; i++) {
            s32 c = D_00371f30.b[i];
            if (c < 0) break;
            if (func_001a6d08(c)) { r = 0; break; }
        }
    }
    return r;
}
}  // namespace n0024ac88

// 0024ad50 (was src/anon/batch_w26.cpp)
namespace n0024ad50 {
// memcpy16
u8* minigame_get_score(s32) asm("_ZN2YS8MINIGAME8GetScoreEi");
s32 jiminy_is_full_open(void) asm("_ZN2Tz6Jiminy10isFullOpenEv");
// Returns 1 when the minigame for this menu is cleared (score 2 or more) or the Journal is fully open.
/*TARGET 0024ad50*/
s32 trte_is_cleared(void) asm("trte_is_cleared");
s32 trte_is_cleared(void) {
    s32 r = 0;
    if (*minigame_get_score(10) >= 2 || jiminy_is_full_open()) r = 1;
    return r;
}
}  // namespace n0024ad50

// 0024ada0 (was src/anon/batch_w97.cpp)
namespace n0024ada0 {
// 0x00245a90: definition moved into src/anon/unit_00242478.cpp

// ---- 0024ada0
struct Sub24a { u8 pad[184]; u32 flags; };
struct Win24a { u8 pad[24]; Sub24a sub; u8 pad2[405 - 24 - 188]; u8 f405; u8 pad406[2]; u8* f408; u8 pad412[20]; u32 f432; };
union WinPtr24a { Win24a* p; u32 u; u8 b; };
extern WinPtr24a trte_score_msg asm("trte_score_msg");
extern u32 trte_layout asm("trte_layout");
union BufPtr24a { u8* p; u32 u; };
extern BufPtr24a D_0035ed98 asm("D_0035ed98");
extern u32 trte_top_sel asm("trte_top_sel");
extern char str_d_trte_score[] asm("str_d_trte_score");
s32 func_001a6d08(s32) asm("func_001a6d08");
void func_0028d980(Win24a*, s32, s32, s32, u32, s32, s32, s32, s32) asm("func_0028d980");
void func_00139620(Win24a*) asm("func_00139620");
void func_001395f8(u8*) asm("func_001395f8");
void memset(u8*, s32, s32) asm("memset");
// Score record returned by YS::MINIGAME::GetScore (It70 in unit_0024cda8.cpp).
struct MgScore249 { u8 type; u8 pad_0x1[3]; u32 value; };
MgScore249* func_001d56c8(s32) asm("func_001d56c8");
u32 YS__MESSAGE__Sprintf(u8*, char*, u32) asm("YS__MESSAGE__Sprintf");
s32 func_00192b30(u32) asm("func_00192b30");
u32 YS__MESSAGE__Get(u32) asm("YS__MESSAGE__Get");
void func_00192c90(u32, u8*) asm("func_00192c90");
s32 func_002891e8(u32) asm("func_002891e8");
void dk__Obj2D__hideGroup(s32) asm("dk__Obj2D__hideGroup");
// Creates the score text of a small pause screen (TRTE): if score 9 is enabled, creates
// the message sprite and writes the score (or a no-record message) into its buffer,
// hiding group 100 when needed.
/*TARGET 0024ada0*/
void Tz__TRTE__CreateScore(void) asm("Tz__TRTE__CreateScore");
void Tz__TRTE__CreateScore(void) {
    if (!func_001a6d08(9)) return;
    func_0028d980(trte_score_msg.p, 30011, 0, 0, trte_layout, 39, 41, -1, 100);
    func_00139620(trte_score_msg.p);
    func_001395f8((u8*)trte_score_msg.p);
    trte_score_msg.p->f432 = 2;
    trte_score_msg.p->f405 = 1;
    Sub24a* sb = &trte_score_msg.p->sub;
    sb->flags |= 8;
    memset(D_0035ed98.p, 0, 32);
    trte_score_msg.p->f408 = D_0035ed98.p;
    u8* buf = D_0035ed98.p;
    MgScore249* v = func_001d56c8(10);
    if (v->type != 3) {
        func_00192c90(YS__MESSAGE__Get(0xcb9b), buf);
    } else {
        s32 n = func_00192b30(YS__MESSAGE__Sprintf(buf, str_d_trte_score, v->value));
        func_00192c90(YS__MESSAGE__Get(0xcb98), buf + n);
    }
    if (func_002891e8(trte_top_sel)) return;
    dk__Obj2D__hideGroup(100);
}
}  // namespace n0024ada0

// 0024aef0 (was src/anon/batch_wcx2.cpp)
namespace n0024aef0 {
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
// 0x001d7218: definition moved into src/anon/unit_001d68e0.cpp

extern s8 trte_new_mark_bits asm("trte_new_mark_bits");
extern u8* trte_new_marks asm("trte_new_marks");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern u32 trte_top_sel asm("trte_top_sel");
extern u32 trte_layout asm("trte_layout");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_0028afa8(u32) asm("func_0028afa8");
u8* func_002891b8(u32, s32) asm("func_002891b8");
void func_0028d8c0__93727(u8*, s32, s32, s32, u32, s32, s32, s32) asm("func_0028d8c0");
void func_0028dcc0__93727(u8*, u8*) asm("func_0028dcc0");
void func_00139648(u8*) asm("func_00139648");
u32 func_0023aa18(u8*) asm("func_0023aa18");
u32 func_0023aa38(u8*) asm("func_0023aa38");
void func_00138c68(u8*, u32, u32) asm("func_00138c68");
void trte_mark_current_seen(void) asm("trte_mark_current_seen");
// TRTE pause menu "new" marks: for each top menu entry whose bit is set in the new-item
// mask, creates a mark sprite (sequence 38) attached to the entry, then marks the
// current page as seen. Skipped if already made or nothing is new.
/*TARGET 0024aef0*/
void Tz__TRTE__CreateNewMark(void) asm("Tz__TRTE__CreateNewMark");
void Tz__TRTE__CreateNewMark(void)
{
    if (!trte_new_mark_bits) return;
    if (dk_obj2d_is_registered(trte_new_marks)) return;
    s32 id = tz_menu_priority + 1;
    s32 n = func_0028afa8(trte_top_sel);
    for (s32 i = 0; i < n; i++) {
        u8* o = func_002891b8(trte_top_sel, i);
        u8* a = o + 24;
        if ((u8)((trte_new_mark_bits >> i) & 1)) {
            func_0028d8c0__93727(trte_new_marks + i * 408, id, 0, 0, trte_layout, 38, -1, 0);
            func_0028dcc0__93727(trte_new_marks + i * 408, o);
            func_00139648(trte_new_marks + i * 408);
            u32 x = func_0023aa18(a);
            func_00138c68(trte_new_marks + i * 408, x, func_0023aa38(a));
        }
    }
    trte_mark_current_seen();
}
}  // namespace n0024aef0

// 0024b078 (was src/anon/batch_w44.cpp)
namespace n0024b078 {
typedef void (*VFn)(void*);
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
// 0x002431d0: definition moved into src/anon/unit_00242478.cpp

extern u8* trte_new_marks asm("trte_new_marks");
// Closes the 2 "new" marks that are still registered.
/*TARGET 0024b078*/
void trte_leave_new_marks(void) asm("trte_leave_new_marks");
void trte_leave_new_marks(void) {
    for (s32 i = 0; i < 2; i++) {
        if (dk_obj2d_is_registered(trte_new_marks + i * 408)) {
            u8* o = (u8*)(i * 408 + (u32)trte_new_marks);
            (*(VFn*)(*(u8**)o + 20))(o);
        }
    }
}
}  // namespace n0024b078

// 0024b0e8 (was src/anon/batch_wcx.cpp)
namespace n0024b0e8 {
extern u8* trte_top_sel asm("trte_top_sel");
extern s8 trte_new_mark_bits asm("trte_new_mark_bits");
extern u8* trte_new_marks asm("trte_new_marks");
s32 func_002891e8(u8*) asm("func_002891e8");
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
void func_00138c10(u8*, s32) asm("func_00138c10");
void Tz__SubMenu__SetNew(s32, s32) asm("Tz__SubMenu__SetNew");
// TRTE menu: marks the selected entry as seen, changes its "new" mark animation and
// clears the sub menu's new flag.
/*TARGET 0024b0e8*/
void trte_mark_current_seen(void) asm("trte_mark_current_seen");
void trte_mark_current_seen(void)
{
    s32 i = func_002891e8(trte_top_sel);
    if (!((trte_new_mark_bits >> i) & 1)) return;
    if (dk_obj2d_is_registered(trte_new_marks + i * 408)) {
        u8* o = trte_new_marks + i * 408;
        if (((DkSprite*)o)->anim != 37) func_00138c10(o, 37);
    }
    Tz__SubMenu__SetNew(2, i);
}
}  // namespace n0024b0e8

// 0024b1a0 (was src/anon/batch_w34.cpp)
namespace n0024b1a0 {
s32 Tz__TRTE__GetSeqInfo(void) asm("Tz__TRTE__GetSeqInfo");
extern u8 trte_item_info_seq[] asm("trte_item_info_seq");
struct Entry6 { u8 b[6]; };
extern Entry6 trte_item_info_table[] asm("trte_item_info_table");
/*TARGET 0024b1a0*/
// 0x00242d10: definition moved into src/anon/unit_00242478.cpp

void* trte_get_item_info(s32 n) asm("trte_get_item_info");
// 0x00242d10: definition moved into src/anon/unit_00242478.cpp

void* trte_get_item_info(s32 n) {
    if (n == 1 && Tz__TRTE__GetSeqInfo()) return trte_item_info_seq;
    return &trte_item_info_table[n];
}
}  // namespace n0024b1a0

// 0024b1f8 (was unwritten gap)
namespace n0024b1f8 {
s32 func_0024b1f8(s32 a) asm("func_0024b1f8");
s32 func_0024b1f8(s32 a) {
    if (a < 0) return 1;
    return (u32)a < 2;
}
}  // namespace n0024b1f8

// 0024b210 (was src/anon/batch_w1925_nsa.cpp)
namespace n0024b210 {
/* Tz__HBTE__Init */
struct W1925_Al { virtual void* alloc(u32, void*); };
}  // namespace n0024b210
inline void* operator new[](unsigned int sz, n0024b210::W1925_Al* a) { return a->alloc(sz, 0); }
namespace n0024b210 {
void func_00239700(void*) asm("func_00239700");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
struct W1925_T : DkSprite {  // dk::Sprite constructed in place (was a local u8 view of the same 0x198 bytes)
    W1925_T() { flags = 0; vt = (u32*)&dk_sprite_vtable; func_00239700(&seq); }
    ~W1925_T();
};
void func_00287b18(s32, s32) asm("func_00287b18");
void* Tz__Select__Alloc(s32) asm("Tz__Select__Alloc");
void select_init_with_tables(void*, s32, s32) asm("select_init_with_tables");
void func_00288f48(void*, s32, s32, s32, s32) asm("func_00288f48");
void Tz__SmHelpMsg__SmHelpMsg(void*) asm("Tz__SmHelpMsg__SmHelpMsg");
void Tz__MenuCursor__SetPri(s32, s32) asm("Tz__MenuCursor__SetPri");
// Menu mode record returned by func_00103eb0 (Mm in unit_0027f2b0.cpp).
struct MenuMode249 { u32 field_0; u32 task_manager; };  // 0x4: passed to TASK_MANAGER__create_thread
MenuMode249* func_00103eb0(void) asm("func_00103eb0");
void TASK_MANAGER__create_thread(u32, s32, s32, void*, s32) asm("TASK_MANAGER__create_thread");
void func_0024b510(void) asm("func_0024b510");
typedef void* (*AllocFn)(void*, u32, void*);
extern void** menu_allocator asm("menu_allocator");
extern u8* dk_obj2d_heap asm("dk_obj2d_heap");
extern void* hbte_top_sel asm("hbte_top_sel");
extern void* hbte_sel asm("hbte_sel");
extern "C" s32 hbte_layout;
extern "C" s32 D_0035edb4;
extern "C" s32 hbte_item_info_layout;
extern W1925_T* hbte_new_marks asm("hbte_new_marks");
extern void* hbte_help_msg asm("hbte_help_msg");
extern "C" u8 D_0035edc4;
extern "C" u8 hbte_new_mark_bits;
// Opens the HBTE pause screen: creates its two selections, help message and 3 "new"
// marks, sets the cursor priority and starts its thread.
/*TARGET 0024b210*/
void Tz__HBTE__Init(void) asm("Tz__HBTE__Init");
void Tz__HBTE__Init(void) {
    void* o;
    func_00287b18(3, 3);
    o = Tz__Select__Alloc(56);
    select_init_with_tables(o, 3, 1);
    hbte_top_sel = o;
    o = Tz__Select__Alloc(56);
    select_init_with_tables(o, 2, 0);
    hbte_sel = o;
    func_00288f48(o, 64, 128, 0, 0);
    hbte_layout = 0;
    D_0035edb4 = 0;
    hbte_item_info_layout = 0;
    o = (**(AllocFn**)menu_allocator)(menu_allocator, 12, __builtin_return_address(0));
    Tz__SmHelpMsg__SmHelpMsg(o);
    hbte_help_msg = o;
    D_0035edc4 = 0;
    hbte_new_marks = new (*(W1925_Al**)(dk_obj2d_heap + 20)) W1925_T[3];
    hbte_new_mark_bits = 0;
    Tz__MenuCursor__SetPri(30026, -1);
    TASK_MANAGER__create_thread(func_00103eb0()->task_manager, 0, 2000, (void*)func_0024b510, 4096);
}
}  // namespace n0024b210

// 0024b3a0 (was src/anon/batch_wcx2.cpp)
namespace n0024b3a0 {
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
// 0x00247e80: definition moved into src/anon/unit_00242478.cpp

// --------------------

// --------------------

// --------------------
// Menu teardown: free the windows, delete the helper objects and the item panel array.
struct VObj0024b3a0 { struct { void* f0; void* f4; void* f8; void (*dtor)(VObj0024b3a0*); void (*del)(VObj0024b3a0*); }* vt; };
struct Panel0024b3a0 { struct { void* f0; void* f4; void* f8; void (*dtor)(Panel0024b3a0*); }* vt; u8 pad[404]; };
struct Alloc0024b3a0 { struct { void* f0; void (*free)(Alloc0024b3a0*, void*); }* vt; };
struct Heap0024b3a0 { u8 pad[20]; Alloc0024b3a0* a; };
extern void* D_0035eda8_x15319 asm("hbte_top_sel");
extern void* hbte_sel asm("hbte_sel");
extern VObj0024b3a0* D_0035edb0_x15321 asm("hbte_layout");
extern VObj0024b3a0* D_0035edb4 asm("D_0035edb4");
extern VObj0024b3a0* hbte_item_info_layout asm("hbte_item_info_layout");
extern void* hbte_help_msg asm("hbte_help_msg");
extern Panel0024b3a0* D_0035edbc_x15325 asm("hbte_new_marks");
extern Alloc0024b3a0* D_0032ba14_x15326 asm("menu_allocator");
extern Heap0024b3a0* D_00347f80_x15327 asm("dk_obj2d_heap");
void func_00288b00(void* w) asm("func_00288b00");
void Tz__Select__Free(void* w) asm("Tz__Select__Free");
void Tz__SmHelpMsg__dtor(void* o) asm("Tz__SmHelpMsg__dtor");
// Closes the HBTE pause screen: frees its two selections, layouts, item info layout,
// help message and panel array.
/*TARGET 0024b3a0*/
void Tz__HBTE__Exit(void) asm("Tz__HBTE__Exit");
void Tz__HBTE__Exit(void)
{
    void* w;
    if ((w = D_0035eda8_x15319) != 0) { func_00288b00(w); Tz__Select__Free(w); D_0035eda8_x15319 = 0; }
    if ((w = hbte_sel) != 0) { func_00288b00(w); Tz__Select__Free(w); hbte_sel = 0; }
    if (D_0035edb0_x15321) { D_0035edb0_x15321->vt->del(D_0035edb0_x15321); D_0035edb0_x15321 = 0; }
    if (D_0035edb4) { D_0035edb4->vt->del(D_0035edb4); D_0035edb4 = 0; }
    if (hbte_item_info_layout) { hbte_item_info_layout->vt->del(hbte_item_info_layout); hbte_item_info_layout = 0; }
    if ((w = hbte_help_msg) != 0) { Tz__SmHelpMsg__dtor(w); D_0032ba14_x15326->vt->free(D_0032ba14_x15326, w); hbte_help_msg = 0; }
    if (D_0035edbc_x15325) {
        Panel0024b3a0* e = D_0035edbc_x15325 + ((s32*)D_0035edbc_x15325)[-1];
        Panel0024b3a0* q;
        for (;;) {
            q = D_0035edbc_x15325;
            if (q == e) break;
            e--;
            e->vt->dtor(e);
        }
        D_00347f80_x15327->a->vt->free(D_00347f80_x15327->a, (s32*)q - 1);
        D_0035edbc_x15325 = 0;
    }
}
}  // namespace n0024b3a0

// 0024b510 (was src/tozawa/smenu_hb.cpp)
namespace Tz { // method 0024b510
extern u32 hbte_lead_data_id asm("hbte_lead_data_id");
void func_002430d8(u32) asm("func_002430d8");
void func_00102448(u32, u32) asm("func_00102448");
void Tz__HBTE__Setup() asm("Tz__HBTE__Setup");
void func_00242678(u32) asm("func_00242678");
void YI__IMAGE_CACHE__Clear() asm("YI__IMAGE_CACHE__Clear");
extern "C" u32 Tz__HBTE__Control() asm("Tz__HBTE__Control");
void Tz__HBTE__Draw() asm("Tz__HBTE__Draw");
// HBTE menu pause thread: loads its data, sets it up, then runs control and draw every
// frame until the menu exits.
/*TARGET 0024b510*/
void HBTE::PauseThread(TASK* a0) {
    u32 s0 = (u32)a0;
    func_002430d8(hbte_lead_data_id);
    func_00102448(s0, 1);
    Tz__HBTE__Setup();
    func_00242678(5014);
    while (1) {
        YI__IMAGE_CACHE__Clear();  // clear_64_entries_24
        if (Tz__HBTE__Control() != 0) {
            return;
        }
        Tz__HBTE__Draw();
        func_00102448(s0, 0);
    }
}
}  // Tz

// 0024b588 (was src/anon/batch_w3882_mam.s)
namespace n0024b588 {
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
void Tz__HBTE__LoopAll(void) asm("Tz__HBTE__LoopAll");
void func_0024bd80(void) asm("func_0024bd80");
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
extern "C" u8 D_0035edc4;
extern "C" u8 hbte_new_mark_bits;
extern u8* hbte_layout asm("hbte_layout");
extern u8* D_0035edb4 asm("D_0035edb4");
extern u8* hbte_item_info_layout asm("hbte_item_info_layout");
extern u8* hbte_help_msg asm("hbte_help_msg");
extern void* hbte_top_sel asm("hbte_top_sel");
extern Ent36 D_00372030[] asm("D_00372030");
extern s16 D_00371ff0[][3] asm("D_00371ff0");
extern "C" u8 D_00371fe8[];
extern "C" u8 D_00372008[];
extern "C" u8 D_00372010[];
extern "C" u8 D_00372018[];
extern "C" u8 D_00372020[];
extern "C" u8 D_00372028[];
// Sets up the HBTE menu: creates its layout and image cache, fills the item list
// (marking new entries) and sets alignment and positions.
void Tz__HBTE__Setup(void) asm("Tz__HBTE__Setup");
void Tz__HBTE__Setup(void) {
    s32 i, j, ok;
    s32 sel;
    s32 n, w, half;
    u8* o;
    sel = 0;
    D_0035edc4 = 0;
    hbte_layout = NewLayout();
    Tz__MenuUtil__CreateLay(hbte_layout, 30002, 0, 0, 30, 32, 0, 0, 0);
    Tz__Layout__SetImageCache(hbte_layout);
    for (i = 0; i < 3; i++) {
        o = 0;
        ok = 1;
        for (j = 0; j < 4; j++) {
            s32 t = D_00372030[i].req[j];
            if (t < 0) break;
            if (!func_001a6d08(t)) { ok = 0; break; }
        }
        if (ok) {
            if (Tz__SubMenu__isSetNew(7, i) == 0) hbte_new_mark_bits |= 1 << i;
            if (D_00372030[i].f10) sel = i;
            Tz__Select__SetItem(hbte_top_sel, i, 0, 0, hbte_layout, D_00372030[i].f12, (u8*)&D_00372030[i], D_00372030[i].name);
            o = func_002891b8(hbte_top_sel, i);
            s32 p = func_0023aa98(o + 24);
            ((DkSpriteMessage*)o)->align_type = Tz__MenuUtil__GetAlignType(p);
            ((DkSpriteMessage*)o)->font_type = func_0028ddd8(p);
            func_001395f8(o);
        }
        if (!(D_00372030[i].flag&1)) func_00139570(o);
    }
    i = 0;
    n = func_002892f8(hbte_top_sel);
    o = func_002891b8(hbte_top_sel, 0);
    w = func_0023aa78(o + 24);
    half = (w * n) / 2;
    for (; i < n; i++) {
        o = func_002891b8(hbte_top_sel, i);
        func_00138c68(o, 0, -half + w * i);
    }
    Tz__Select__SetCurrent(hbte_top_sel, sel, 0, -1, -1);
    hbte_pop_cursor_pos();
    sel = func_002891e8(hbte_top_sel);
    o = func_002891b8(hbte_top_sel, sel);
    Tz__Select__SetCurrent(hbte_top_sel, sel, 1, 0, 2);
    Tz__SmHelpMsg__Create(hbte_help_msg, 30003, hbte_layout, D_00371fe8, D_00372008, D_00372010, D_00372018, D_00372020, D_00372028, 2985, &D_00372030[sel], 0, 0);
    hbte_item_info_layout = NewLayout();
    Tz__MenuUtil__CreateLay(hbte_item_info_layout, 30002, 0, 0, D_00371ff0[sel][0], D_00371ff0[sel][2], 0, 0, 0);
    Tz__Layout__SetImageCache(hbte_item_info_layout);
    D_0035edb4 = NewLayout();
    Tz__MenuUtil__CreateLay(D_0035edb4, 30019, 0, 0, 33, 35, 0, 0, 0);
    Tz__Layout__SetImageCache(D_0035edb4);
    func_00287bd0(0, 0);
    func_00287cc0(0);
    if (func_002887c8()) {
        Tz__HBTE__LoopAll();
        D_0035edc4 = 1;
        func_00288750(func_0024bd80);
    }
}
}
