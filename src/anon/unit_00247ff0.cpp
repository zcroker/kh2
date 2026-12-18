/*
 * System overview: the MUMI and TRTE world-specific pause screens.
 * What it does in the game: small menus run in their own pause thread; the names start with KH2
 * world codes (probably "mu" = Land of Dragons, "tr" = Space Paranoids). MUMI shows a top list
 * with selection, "new" marks and a remembered cursor position. TRTE setup is here; its
 * control is in unit_00249ef0.cpp.
 * Main classes: Tz::MUMI (PauseThread, Setup, SetupSel, Control, CtrlTop, SelCheck, Draw, LoopAll,
 * CreateNewMark) and Tz::TRTE (PauseThread, Setup).
 * Connections: TASK_MANAGER::create_thread, MENU::pauseExit, Tz::MenuBase (PadSE, SaveMode),
 * Tz::MenuCursor, Tz::Layout; similar screens: unit_00250fb8.cpp, unit_0024e7e8.cpp.
 */
// Linked unit 0x00247ff0-0x00249ef0.
#include "../tozawa/smenu_mu.hpp"
#include "../common/types.h"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../tozawa/smenu_tr.hpp"
#include "../harata/libdk/sprite.hpp"
#include "unit_00247ff0_structs.hpp"

// 00247ff0 (was src/tozawa/smenu_mu.cpp)
namespace Tz { // method 00247ff0
extern u32 mumi_lead_data_id asm("mumi_lead_data_id");
void func_002430d8(u32) asm("func_002430d8");
void func_00102448(u32, u32) asm("func_00102448");
void Tz__MUMI__Setup() asm("Tz__MUMI__Setup");
void YI__IMAGE_CACHE__Clear() asm("YI__IMAGE_CACHE__Clear");
extern "C" u32 Tz__MUMI__Control() asm("Tz__MUMI__Control");
void Tz__MUMI__Draw() asm("Tz__MUMI__Draw");
// MUMI menu pause thread: loads its data, sets it up, then runs control and draw every
// frame until the menu exits.
/*TARGET 00247ff0*/
void MUMI::PauseThread(TASK* a0) {
    u32 s0 = (u32)a0;
    func_002430d8(mumi_lead_data_id);
    func_00102448(s0, 1);
    Tz__MUMI__Setup();
    while (1) {
        YI__IMAGE_CACHE__Clear();  // clear_64_entries_24
        if (Tz__MUMI__Control() != 0) {
            return;
        }
        Tz__MUMI__Draw();
        func_00102448(s0, 0);
    }
}
}  // Tz

// 00248060 (was src/anon/batch_w3784_mam.cpp)
// shared by the functions below (was copied into each namespace)
struct Ent36;
struct VecD;
struct Ent36 { u8 pad0[8]; u8 name[8]; s8 f10; u8 pad11; u16 f12; u8 pad14[8]; s8 req[4]; u8 pad32[4]; };
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));

namespace n00248060 {
struct VObj { struct VT { u8 pad[24]; void (*f18)(VObj*, s32, u32, s32, s32, s32, s32); }* vt; };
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
s32 func_002892f8(void*) asm("func_002892f8");
void func_00138c68(u8*, s32, s32) asm("func_00138c68");
void Tz__Select__SetCurrent(void*, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
s32 func_002891e8(void*) asm("func_002891e8");
void Tz__SmHelpMsg__Create(void*, s32, u8*, u8*, u8*, u8*, u8*, u8*, u8*, s32, Ent36*, s32, s32) asm("Tz__SmHelpMsg__Create");
s32 Tz__MUMI__SelCheck(s32) asm("Tz__MUMI__SelCheck");
void mumi_pop_cursor_pos(void) asm("mumi_pop_cursor_pos");
void Tz__MUMI__LoopAll(void) asm("Tz__MUMI__LoopAll");
s32 func_001a6d08(s32) asm("func_001a6d08");
VObj* func_00287dc0(void) asm("func_00287dc0");
void func_0023d808(VObj*, s32) asm("func_0023d808");
void func_0023e858(VObj*, s32, f32) asm("func_0023e858");
void func_0023e8b8(VObj*, s32, f32) asm("func_0023e8b8");
void func_0023e8d8(VObj*, s32, f32) asm("func_0023e8d8");
s32 dk_obj2d_is_registered(s32) asm("dk_obj2d_is_registered");
void func_0023e9b0(VObj*, s32, s32) asm("func_0023e9b0");
void func_0023e690(VObj*, s32, s32, s32) asm("func_0023e690");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_00287cc0(s32) asm("func_00287cc0");
s32 func_002887c8(void) asm("func_002887c8");
void func_002488f0(void) asm("func_002488f0");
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
extern "C" u8 D_0035ed68;
extern "C" u8 mumi_new_mark_bits;
extern u8* mumi_layout asm("mumi_layout");
extern u8* D_0035ed58 asm("D_0035ed58");
extern u8* mumi_item_info_layout asm("mumi_item_info_layout");
extern u8* mumi_help_msg asm("mumi_help_msg");
extern void* mumi_top_sel asm("mumi_top_sel");
extern Ent36 D_00371d90[] asm("D_00371d90");
extern u8 D_00371d80[] asm("D_00371d80");
extern s16 D_00371d40[][3] asm("D_00371d40");
extern "C" u8 D_00371d38[];
extern "C" u8 D_00371d58[];
extern "C" u8 D_00371d60[];
extern "C" u8 D_00371d68[];
extern "C" u8 D_00371d70[];
extern "C" u8 D_00371d78[];
// Sets up the MUMI world pause screen: creates its layout and fills its list
// with the entries that can be chosen and "new" marks.
/*TARGET 00248060*/
void Tz__MUMI__Setup(void) asm("Tz__MUMI__Setup");
void Tz__MUMI__Setup(void) {
    s32 i, j, ok;
    s32 sel;
    s32 n, w, half;
    u8* o;
    u8* nm;
    u8* nm2;
    VObj* p;
    sel = 0;
    D_0035ed68 = 0;
    mumi_layout = NewLayout();
    Tz__MenuUtil__CreateLay(mumi_layout, 30002, 0, 0, 30, 32, 0, 0, 0);
    Tz__Layout__SetImageCache(mumi_layout);
    for (i = 0; i < 3; i++) {
        Ent36* e = &D_00371d90[i];
        s8* r;
        ok = 1;
        for (j = 0, r = e->req; j < 4; j++) {
            s32 t = *r++;
            if (t < 0) break;
            if (!func_001a6d08(t)) { ok = 0; break; }
        }
        if (ok) {
            if (Tz__SubMenu__isSetNew(5, i) == 0) mumi_new_mark_bits |= 1 << i;
            if (D_00371d90[i].f10) sel = i;
            nm = (u8*)&D_00371d90[i];
            nm2 = D_00371d90[i].name;
            if (Tz__MUMI__SelCheck(i) == 0) {
                nm = D_00371d80;
                nm2 = D_00371d80 + 8;
            }
            Tz__Select__SetItem(mumi_top_sel, i, 0, 0, mumi_layout, D_00371d90[i].f12, nm, nm2);
            o = func_002891b8(mumi_top_sel, i);
            p = (VObj*)func_0023aa98(o + 24);
            ((DkSpriteMessage*)o)->align_type = Tz__MenuUtil__GetAlignType((s32)p);
            ((DkSpriteMessage*)o)->font_type = func_0028ddd8((s32)p);
            func_001395f8(o);
        }
    }
    i = 0;
    n = func_002892f8(mumi_top_sel);
    w = func_0023aa78(func_002891b8(mumi_top_sel, 0) + 24);
    half = (w * n) / 2;
    for (; i < n; i++) {
        func_00138c68(func_002891b8(mumi_top_sel, i), 0, -half + w * i);
    }
    Tz__Select__SetCurrent(mumi_top_sel, sel, 0, -1, -1);
    mumi_pop_cursor_pos();
    sel = func_002891e8(mumi_top_sel);
    Tz__Select__SetCurrent(mumi_top_sel, sel, 1, 0, 2);
    Tz__SmHelpMsg__Create(mumi_help_msg, 30003, mumi_layout, D_00371d38, D_00371d58, D_00371d60, D_00371d68, D_00371d70, D_00371d78, 4585, &D_00371d90[sel], 0, 0);
    mumi_item_info_layout = NewLayout();
    Tz__MenuUtil__CreateLay(mumi_item_info_layout, 30002, 0, 0, D_00371d40[sel][0], D_00371d40[sel][2], 0, 0, 0);
    Tz__Layout__SetImageCache(mumi_item_info_layout);
    D_0035ed58 = NewLayout();
    Tz__MenuUtil__CreateLay(D_0035ed58, 30019, 0, 0, 33, 35, 0, 0, 0);
    Tz__Layout__SetImageCache(D_0035ed58);
    p = func_00287dc0();
    func_0023d808(p, 30008);
    p->vt->f18(p, 0, 0x2000043f, 134, 2, 184, 441);
    func_0023e858(p, 0, -345.0f);
    func_0023e8b8(p, 0, 8.0f);
    func_0023e8d8(p, 0, 32.0f);
    {
        U247FF0_Ed60* s = (U247FF0_Ed60*)mumi_help_msg;
        dk_obj2d_is_registered(s->field_8);
        s32 x = s->field_8;
        func_0023e9b0(p, 0, x);
    }
    func_0023e690(p, 0, 135, 136);
    func_00287bd0(0, 0);
    func_00287cc0(0);
    if (func_002887c8()) {
        Tz__MUMI__LoopAll();
        D_0035ed68 = 1;
        func_00288750(func_002488f0);
    }
}
}  // namespace n00248060

// 002485c8 (was src/anon/batch_w98.cpp)
namespace n002485c8 {
u8* func_002891b8(u8*, s32) asm("func_002891b8");
// 0x002633a8: definition moved into src/anon/unit_002632d0.cpp

struct E248 { u8 pad[8]; u8 name[8]; s8 on; u8 pad2; u16 id; u8 pad3[16]; };
extern E248 mumi_sel_options[] asm("mumi_sel_options");
extern u8* mumi_sel asm("mumi_sel");
extern u32 mumi_layout asm("mumi_layout");
extern u32 mumi_help_msg asm("mumi_help_msg");
void Tz__Select__SetItem(u8*, s32, s32, s32, u32, u16, E248*, u8*) asm("Tz__Select__SetItem");
u32 func_0023aa78(u8*) asm("func_0023aa78");
u32 func_0023aa98(u8*) asm("func_0023aa98");
void Tz__Select__SetExOffset(u8*, s32, u32, s32) asm("Tz__Select__SetExOffset");
u32 Tz__MenuUtil__GetAlignType(u32) asm("Tz__MenuUtil__GetAlignType");
// mod10_classify_012
u32 func_0028ddd8(u32) asm("func_0028ddd8");
void func_001395f8(u8*) asm("func_001395f8");
void Tz__Select__SetCurrent(u8*, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void func_002b4388(u32, E248*, s32) asm("func_002b4388");
/*TARGET 002485c8*/
// Builds the two-entry selection list and focuses the active entry.
void Tz__MUMI__SetupSel(void) asm("Tz__MUMI__SetupSel");
// Builds the two-entry selection list and focuses the active entry.
void Tz__MUMI__SetupSel(void) {
    s32 sel = 0;
    for (s32 i = 0; i < 2; i++) {
        if (mumi_sel_options[i].on) sel = i;
        Tz__Select__SetItem(mumi_sel, i, 0, 0, mumi_layout, mumi_sel_options[i].id, &mumi_sel_options[i], mumi_sel_options[i].name);
        u8* w = func_002891b8(mumi_sel, i);
        Tz__Select__SetExOffset(mumi_sel, i, func_0023aa78(w + 24), 0);
        u32 x = func_0023aa98(w + 24);
        ((DkSpriteMessage*)w)->align_type = Tz__MenuUtil__GetAlignType(x);
        ((DkSpriteMessage*)w)->font_type = func_0028ddd8(x);
        func_001395f8(w);
    }
    Tz__Select__SetCurrent(mumi_sel, sel, 1, 0, 2);
    func_002b4388(mumi_help_msg, &mumi_sel_options[sel], 0);
}
}  // namespace n002485c8

// 00248720 (was src/anon/batch_w85.cpp)
namespace n00248720 {
extern void* mumi_layout asm("mumi_layout");
extern void* mumi_top_sel asm("mumi_top_sel");
extern void* mumi_item_info_layout asm("mumi_item_info_layout");
extern void* D_0035ed58 asm("D_0035ed58");
struct Pair248 { s16 a, b, c; };
extern Pair248 D_00371d40[] asm("D_00371d40");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_0023f0c0(void*) asm("func_0023f0c0");
void func_0023f070(void*, s32, s32) asm("func_0023f070");
s32 func_0028acc8(void*) asm("func_0028acc8");
void func_0028ab20(void*) asm("func_0028ab20");
s32 func_002891e8(void*) asm("func_002891e8");
// Updates the small menu's layouts every frame: keeps them on their loop animations and
// refreshes the info for the cursor item.
/*TARGET 00248720*/
void Tz__MUMI__LoopAll(void) asm("Tz__MUMI__LoopAll");
void Tz__MUMI__LoopAll(void) {
    if (dk_obj2d_is_registered(mumi_layout) && func_0023f0c0(mumi_layout) != 32)
        func_0023f070(mumi_layout, 32, -1);
    if (func_0028acc8(mumi_top_sel)) {
        s32 v;
        func_0028ab20(mumi_top_sel);
        v = func_002891e8(mumi_top_sel);
        if (dk_obj2d_is_registered(mumi_item_info_layout) && func_0023f0c0(mumi_item_info_layout) != D_00371d40[v].c)
            func_0023f070(mumi_item_info_layout, D_00371d40[v].c, -1);
    }
    if (dk_obj2d_is_registered(D_0035ed58) && func_0023f0c0(D_0035ed58) != 35)
        func_0023f070(D_0035ed58, 35, -1);
}
}  // namespace n00248720

// 00248828 (was src/anon/batch_w81.cpp)
namespace n00248828 {
typedef void (*VFnV81)(...);
struct VObjV81 { VFnV81* vt; };
// 00229728: moved to src/sasa/musical_score.cpp (linked unit)

// --- 00248828
extern VObjV81* mumi_layout asm("mumi_layout");
extern VObjV81* mumi_item_info_layout asm("mumi_item_info_layout");
extern VObjV81* D_0035ed58 asm("D_0035ed58");
extern u32 mumi_top_sel asm("mumi_top_sel");
extern u32 mumi_sel asm("mumi_sel");
s32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
s32 func_0028acc8(u32) asm("func_0028acc8");
void func_0028abe0(u32) asm("func_0028abe0");
void mumi_leave_new_marks(void) asm("mumi_leave_new_marks");
void func_0028ce38(void) asm("func_0028ce38");
// MUMI menu: closes all its layouts and selection lists.
/*TARGET 00248828*/
void mumi_leave_all(void) asm("mumi_leave_all");
void mumi_leave_all(void) {
    if (dk_obj2d_is_registered((u32)mumi_layout)) mumi_layout->vt[5](mumi_layout);
    if (dk_obj2d_is_registered((u32)mumi_item_info_layout)) mumi_item_info_layout->vt[5](mumi_item_info_layout);
    if (dk_obj2d_is_registered((u32)D_0035ed58)) D_0035ed58->vt[5](D_0035ed58);
    if (func_0028acc8(mumi_top_sel)) func_0028abe0(mumi_top_sel);
    if (func_0028acc8(mumi_sel)) func_0028abe0(mumi_sel);
    mumi_leave_new_marks();
    func_0028ce38();
}
}  // namespace n00248828

// 002488f0 (was unwritten gap: pause callback)
namespace n002488f0 {
extern u8 D_0035ed68 asm("D_0035ed68");
void func_002488f0(void) asm("func_002488f0");
void func_002488f0(void) { D_0035ed68 = 0; }
}  // namespace n002488f0

// 00248900 (was src/anon/batch_w90.cpp)
namespace n00248900 {
// 00248900
s32 func_00287bc0(void) asm("func_00287bc0");
void Tz__MenuBase__SaveMode(void) asm("Tz__MenuBase__SaveMode");
// copy_globals_3words
s32 func_00287db0(void) asm("func_00287db0");
s32 func_0028acc8(void*) asm("func_0028acc8");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void MENU__pauseExit(void) asm("MENU__pauseExit");
void mumi_ctrl_sel(void) asm("mumi_ctrl_sel");
void Tz__MUMI__CtrlTop(void) asm("Tz__MUMI__CtrlTop");
extern void* mumi_top_sel asm("mumi_top_sel");
extern void* mumi_sel asm("mumi_sel");
extern void* mumi_layout asm("mumi_layout");
extern void* D_0035ed58 asm("D_0035ed58");
extern void* mumi_item_info_layout asm("mumi_item_info_layout");
// MUMI menu control: on exit request, once all lists and sprites are gone it leaves
// pause (returns 1); otherwise runs the top page or the select page. Returns 0 while
// open.
/*TARGET 00248900*/
s32 Tz__MUMI__Control(void) asm("Tz__MUMI__Control");
s32 Tz__MUMI__Control(void)
{
    s32 m = func_00287bc0();
    Tz__MenuBase__SaveMode();  // copy_globals_3words
    if (func_00287db0()) {
        if (func_0028acc8(mumi_top_sel) || func_0028acc8(mumi_sel) || dk_obj2d_is_registered(mumi_layout)
            || dk_obj2d_is_registered(D_0035ed58) || dk_obj2d_is_registered(mumi_item_info_layout)) return 0;
        MENU__pauseExit();
        return 1;
    }
    switch (m) {
    case 0: Tz__MUMI__CtrlTop(); break;
    case 1: mumi_ctrl_sel(); break;
    }
    return 0;
}
}  // namespace n00248900

// 002489d8 (was src/anon/batch_wcx2.cpp)
namespace n002489d8 {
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
// 0x00244148: definition moved into src/anon/unit_00242478.cpp

// --------------------
extern u32 mumi_top_sel asm("mumi_top_sel");
extern u8 D_0035ed68 asm("D_0035ed68");
s32 func_00287cd0() asm("func_00287cd0");
s32 func_00289380_x8715(s32) asm("select_update_input");
s32 func_00289310_x8716(s32) asm("func_00289310");
s32 func_0028ae28_x8717(s32, s32) asm("func_0028ae28");
void Tz__MUMI__LoopAll() asm("Tz__MUMI__LoopAll");
void func_00287c90(s32) asm("func_00287c90");
void Tz__MUMI__CreateNewMark() asm("Tz__MUMI__CreateNewMark");
void Tz__MUMI__SelCheck() asm("Tz__MUMI__SelCheck");
s32 func_00287df0_b(s32, s32, s32, void (*)(), s32) asm("Tz__MenuBase__PadSE");
void func_00287da0() asm("func_00287da0");
s32 Tz__MenuSound__is_current_se(s32) asm("Tz__MenuSound__is_current_se");
void Tz__MUMI__SetupSel() asm("Tz__MUMI__SetupSel");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_00287cc0(s32) asm("func_00287cc0");
// Top-level control of the MUMI pause screen: handles the cursor and selection, runs all
// its parts and creates the new marks.
/*TARGET 002489d8*/
void Tz__MUMI__CtrlTop() asm("Tz__MUMI__CtrlTop");
void Tz__MUMI__CtrlTop() {
    s32 a = func_00287cd0();
    s32 r = func_00289380_x8715(mumi_top_sel);
    if (D_0035ed68) return;
    if (r != -1 || func_00289310_x8716(mumi_top_sel)) {
        if (!func_0028ae28_x8717(mumi_top_sel, 0)) Tz__MUMI__LoopAll();
    }
    if (!a && func_0028ae28_x8717(mumi_top_sel, 0)) {
        func_00287c90(1);
        Tz__MUMI__CreateNewMark();
    }
    s32 k = func_00287df0_b(r, func_00289310_x8716(mumi_top_sel), 1, Tz__MUMI__SelCheck, 1);
    switch (r) {
    case -3: case -1:
        break;
    case -4: case -2:
        func_00287da0();
        break;
    case 0: case 1: case 2: case 3: case 4:
        if (Tz__MenuSound__is_current_se(k)) {
            Tz__MUMI__SetupSel();
            func_00287bd0(1, 0);
            func_00287cc0(0);
        }
        break;
    }
}
}  // namespace n002489d8

// .rodata words read by other code (retail bytes, in place)
namespace r00371d14 {
extern const u32 R_00371d14[1] asm("D_00371d14") __attribute__((aligned(4))) = { 0x0 };
extern const u32 R_00371d18[2] asm("D_00371d18") __attribute__((aligned(4))) = { 0x30002f, 0x31 };
}  // namespace r00371d14

// 00248b38 (was src/anon/batch_w1604.cpp)
namespace n00248b38 {
struct E36 { u8 b[36]; };
extern s32 mumi_top_sel asm("mumi_top_sel");
extern s32 mumi_sel asm("mumi_sel");
extern s32 mumi_help_msg asm("mumi_help_msg");
extern E36 D_00371d90[] asm("D_00371d90");
extern s16 D_00371d18[] asm("D_00371d18");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 select_update_input(s32) asm("select_update_input");
s32 func_0028acc8(s32) asm("func_0028acc8");
s32 func_00289310(s32) asm("func_00289310");
void func_0028abe0(s32) asm("func_0028abe0");
s32 func_002891e8(s32) asm("func_002891e8");
void func_002b4388(s32, E36*, s32) asm("func_002b4388");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_00287cc0(s32) asm("func_00287cc0");
s32 func_0028ae28(s32, s32) asm("func_0028ae28");
void func_0028ab20(s32) asm("func_0028ab20");
void func_00287c90(s32) asm("func_00287c90");
void Tz__MenuBase__PadSE(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
void func_0028aa40(s32) asm("func_0028aa40");
void func_00287b08(s32) asm("func_00287b08");
void func_00287da0(void) asm("func_00287da0");
// Control step of the MUMI world pause menu: moves the cursor, handles choosing an entry
// or leaving.
/*TARGET 00248b38*/
void mumi_ctrl_sel(void) asm("mumi_ctrl_sel");
void mumi_ctrl_sel(void)
{
    s32 mode = func_00287cd0();
    s32 r = select_update_input(mumi_sel);
    if (mode == 2) {
        if (func_0028acc8(mumi_sel)) {
            if (r != -1 || func_00289310(mumi_sel)) func_0028abe0(mumi_sel);
        } else {
            func_002b4388(mumi_help_msg, &D_00371d90[func_002891e8(mumi_top_sel)], 0);
            func_00287bd0(0, 0);
            func_00287cc0(1);
        }
    } else {
        if ((r != -1 || func_00289310(mumi_sel)) && !func_0028ae28(mumi_sel, 0))
            func_0028ab20(mumi_sel);
        if (mode == 0 && func_0028ae28(mumi_sel, 0)) func_00287c90(1);
        Tz__MenuBase__PadSE(r, func_00289310(mumi_sel), 0, 0, 1);
        switch (r) {
        case -4:
        case -3:
        case -1:
            break;
        case -2:
        case 1:
            func_0028aa40(mumi_sel);
            func_00287c90(1);
            break;
        case 0:
            func_00287b08(D_00371d18[func_002891e8(mumi_top_sel)]);
            func_00287da0();
            break;
        }
    }
}
}  // namespace n00248b38

// 00248d28 (was src/anon/batch_w1579_g.cpp)
namespace n00248d28 {
// 0x00245dd0: definition moved into src/anon/unit_00242478.cpp
struct T1d40 { s16 a; s16 b; s16 c; };
extern T1d40 D_00371d40[] asm("D_00371d40");
extern s32 mumi_top_sel asm("mumi_top_sel");
extern s32 mumi_sel asm("mumi_sel");
extern s32 mumi_layout asm("mumi_layout");
extern s32 D_0035ed58 asm("D_0035ed58");
extern s32 mumi_item_info_layout asm("mumi_item_info_layout");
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
void mumi_leave_new_marks(void) asm("mumi_leave_new_marks");
void mumi_clear_select_items(void) asm("mumi_clear_select_items");
s32 Tz__MenuCursor__isExist(s32) asm("Tz__MenuCursor__isExist");
void Tz__MenuCursor__Create(s32, s32, s32, s32, s32, s32) asm("Tz__MenuCursor__Create");
s32 func_002891d0(s32) asm("func_002891d0");
void Tz__MenuCursor__SetParent(s32, s32) asm("Tz__MenuCursor__SetParent");
void record408_alloc_init(s32) asm("record408_alloc_init");
s32 func_00287c50(void) asm("func_00287c50");
void Tz__MenuCursor__SetType(s32, s32) asm("Tz__MenuCursor__SetType");
void Tz__MUMI__DrawSelector(s32, s32, s32) asm("Tz__MUMI__DrawSelector");
struct NoTail8d28 { ~NoTail8d28() {} };
// Draws the MUMI menu: its layout, list and cursor, and removes the new marks once seen.
/*TARGET 00248d28*/
void Tz__MUMI__Draw(void) asm("Tz__MUMI__Draw");
void Tz__MUMI__Draw(void) {
    NoTail8d28 nt;
    s32 mode = func_00287bc0();
    s32 sub = func_00287cd0();
    if (func_00287db0() != 0) {
        if (func_002887c8() == 0) {
            func_0028dae0(mumi_layout, 31);
            if (func_0028acc8(mumi_top_sel) != 0 && dk_obj2d_is_registered(mumi_item_info_layout) != 0) {
                s32 i = func_002891e8(mumi_top_sel);
                func_0028dae0(mumi_item_info_layout, D_00371d40[i].b);
            }
            func_0028dae0(D_0035ed58, 34);
            if (func_0028acc8(mumi_top_sel) != 0 && func_0028acb8(mumi_top_sel) == 0) {
                func_0028aa40(mumi_top_sel);
            }
            if (func_0028acc8(mumi_sel) != 0 && func_0028acb8(mumi_sel) == 0) {
                func_0028aa40(mumi_sel);
            }
        }
        mumi_leave_new_marks();
        func_0028ce38();
    }
    mumi_clear_select_items();
    if (func_00287db0() == 0) {
        s32 obj = mode == 0 ? mumi_top_sel : mumi_sel;
        s32 side = mode != 0;
        if (func_0028acc8(obj) != 0 && sub == 1) {
            if (Tz__MenuCursor__isExist(side) == 0) {
                Tz__MenuCursor__Create(side, 0, 0, mumi_layout, 15, 14);
                Tz__MenuCursor__SetParent(side, func_002891d0(obj));
            }
        } else if (sub == 2 && Tz__MenuCursor__isExist(side) != 0) {
            record408_alloc_init(side);
        }
        if (func_00287c50() != 0 && Tz__MenuCursor__isExist(0) != 0) {
            Tz__MenuCursor__SetType(0, side);
        }
        Tz__MUMI__DrawSelector(obj, mode, side);
    }
}
}  // namespace n00248d28

// 00248f50 (was src/anon/batch_w99.cpp)
namespace n00248f50 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct V13f6 {
    f32 x, y, z, w;
    V13f6() {}
    V13f6(const V13f6& o) { QCOPY(this, &o); }
    V13f6& operator=(const V13f6& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
    V13f6& operator*=(f32 s)
    {
        asm("lqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
            : : "r"(this), "f"(s) : "$8", "memory");
        return *this;
    }
    V13f6& operator+=(const V13f6& o)
    {
        asm("lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvadd.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
            : : "r"(this), "r"(&o) : "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline V13f6 operator-(const V13f6& a, const V13f6& b)
{
    V13f6 r;
    asm("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
        : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
struct S6_248 { s16 a, b, c; };
struct S36_248 { u8 b[36]; };
extern S6_248 D_00371d40[] asm("D_00371d40");
extern S36_248 D_00371d90[] asm("D_00371d90");
extern S36_248 mumi_sel_options[] asm("mumi_sel_options");
extern u32 mumi_item_info_layout asm("mumi_item_info_layout");
extern u32 mumi_help_msg asm("mumi_help_msg");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 func_00289310(u32) asm("func_00289310");
s32 func_002891e8(u32) asm("func_002891e8");
void func_002890e0(u32, s32, s32, s32, s32) asm("func_002890e0");
void Tz__Select__SetSeqNum(u32, s32, s32, s32, s32, s32, s32) asm("Tz__Select__SetSeqNum");
void func_0023f070(u32, s16, s32) asm("func_0023f070");
void mumi_mark_current_seen(void) asm("mumi_mark_current_seen");
s32 Tz__MenuCursor__isExist(u32) asm("Tz__MenuCursor__isExist");
u32 func_002891d0(u32) asm("func_002891d0");
void Tz__MenuCursor__SetParent(u32, u32) asm("Tz__MenuCursor__SetParent");
// record408_set_and_refresh
void func_002b4388(u32, S36_248*, s32) asm("func_002b4388");
// Updates a selection list in a small menu: highlights the cursor item, shows its info
// text and help message and moves the cursor marker.
/*TARGET 00248f50*/
void Tz__MUMI__DrawSelector(u32 obj, s32 mode, u32 w) asm("Tz__MUMI__DrawSelector");
void Tz__MUMI__DrawSelector(u32 obj, s32 mode, u32 w)
{
    if (func_00287cd0() != 1) return;
    if (!func_00289310(obj)) return;
    s32 k = func_002891e8(obj);
    func_002890e0(obj, 1, 2, 0, -1);
    Tz__Select__SetSeqNum(obj, k, 1, 1, 2, 0, -1);
    if (!mode) {
        func_0023f070(mumi_item_info_layout, D_00371d40[k].c, -1);
        mumi_mark_current_seen();
    }
    if (Tz__MenuCursor__isExist(w)) Tz__MenuCursor__SetParent(w, func_002891d0(obj));
    func_002b4388(mumi_help_msg, !mode ? &D_00371d90[k] : &mumi_sel_options[k], 0);
}
}  // namespace n00248f50

// 00249098 (was src/anon/batch_w66.cpp)
namespace n00249098 {
// 0022cae8: moved to src/sasa/event_layout.cpp (linked unit)
// ---- 00249098 / 002b6418
s32 func_002892f8(u32) asm("func_002892f8");
s32 func_0028acc8(u32) asm("func_0028acc8");
void select_clear_items(u32) asm("select_clear_items");
extern u32 mumi_top_sel asm("mumi_top_sel");
extern u32 mumi_sel asm("mumi_sel");
// MUMI menu: clears the items of both selection lists when they are not running.
/*TARGET 00249098*/
void mumi_clear_select_items(void) asm("mumi_clear_select_items");
void mumi_clear_select_items(void) {
    if (mumi_top_sel) {
        s32 s = func_002892f8(mumi_top_sel);
        if (!func_0028acc8(mumi_top_sel) && s) select_clear_items(mumi_top_sel);
    }
    if (mumi_sel) {
        s32 s = func_002892f8(mumi_sel);
        if (!func_0028acc8(mumi_sel) && s) select_clear_items(mumi_sel);
    }
}
}  // namespace n00249098

// 00249148 (was src/anon/tiny_auto80_queue.cpp)
namespace n00249148 {
extern u32 mumi_top_sel asm("mumi_top_sel");
void save_stack_push(...) asm("save_stack_push");
u32 global_flag_nonzero(...) asm("global_flag_nonzero");
u32 func_002891e8(...) asm("func_002891e8");
/*TARGET 00249148*/
// 0x002468a0: definition moved into src/anon/unit_00242478.cpp

void mumi_push_cursor_pos() asm("_Z20mumi_push_cursor_posv");
// 0x002468a0: definition moved into src/anon/unit_00242478.cpp

void mumi_push_cursor_pos() {
    global_flag_nonzero();  // global_flag_nonzero
    u32 cursorPos = func_002891e8(mumi_top_sel);
    save_stack_push(&cursorPos, 4);
}
}  // namespace n00249148

// 00249180 (was src/anon/tiny_auto80_queue.cpp)
namespace n00249180 {
extern u32 mumi_top_sel asm("mumi_top_sel");
void save_stack_pop(...) asm("save_stack_pop");
u32 global_flag_nonzero(...) asm("global_flag_nonzero");
void Tz__Select__SetCurrent(...) asm("Tz__Select__SetCurrent");
// Restores the saved list cursor position from the save stack, if one was pushed.
/*TARGET 00249180*/
void mumi_pop_cursor_pos() asm("_Z19mumi_pop_cursor_posv");
void mumi_pop_cursor_pos() {
    u32 sp0;
    if (global_flag_nonzero() != 0) {  // global_flag_nonzero
        save_stack_pop(&sp0);
        Tz__Select__SetCurrent(mumi_top_sel, sp0, 0, (u32)-1, (u32)-1);
        global_flag_nonzero();  // global_flag_nonzero
    }
}
}  // namespace n00249180

// 002491d0 (was src/anon/batch_wcx2.cpp)
namespace n002491d0 {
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
// 00177f50: moved to src/yasui/libys/player.cpp

extern s8 mumi_new_mark_bits asm("mumi_new_mark_bits");
extern u8* mumi_new_marks asm("mumi_new_marks");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern u32 mumi_top_sel asm("mumi_top_sel");
extern u32 mumi_layout asm("mumi_layout");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_0028afa8(u32) asm("func_0028afa8");
u8* func_002891b8(u32, s32) asm("func_002891b8");
void func_0028d8c0__58307(u8*, s32, s32, s32, u32, s32, s32, s32) asm("func_0028d8c0");
void func_0028dcc0__58307(u8*, u8*) asm("func_0028dcc0");
void func_00139648(u8*) asm("func_00139648");
u32 func_0023aa18(u8*) asm("func_0023aa18");
u32 func_0023aa38(u8*) asm("func_0023aa38");
void func_00138c68(u8*, u32, u32) asm("func_00138c68");
void mumi_mark_current_seen(void) asm("mumi_mark_current_seen");
// MUMI pause menu "new" marks: for each top menu entry whose bit is set in the new-item
// mask, creates a mark sprite (sequence 38) attached to the entry, then marks the
// current page as seen. Skipped if already made or nothing is new.
/*TARGET 002491d0*/
void Tz__MUMI__CreateNewMark(void) asm("Tz__MUMI__CreateNewMark");
void Tz__MUMI__CreateNewMark(void)
{
    if (!mumi_new_mark_bits) return;
    if (dk_obj2d_is_registered(mumi_new_marks)) return;
    s32 id = tz_menu_priority + 1;
    s32 n = func_0028afa8(mumi_top_sel);
    for (s32 i = 0; i < n; i++) {
        u8* o = func_002891b8(mumi_top_sel, i);
        u8* a = o + 24;
        if ((u8)((mumi_new_mark_bits >> i) & 1)) {
            func_0028d8c0__58307(mumi_new_marks + i * 408, id, 0, 0, mumi_layout, 38, -1, 0);
            func_0028dcc0__58307(mumi_new_marks + i * 408, o);
            func_00139648(mumi_new_marks + i * 408);
            u32 x = func_0023aa18(a);
            func_00138c68(mumi_new_marks + i * 408, x, func_0023aa38(a));
        }
    }
    mumi_mark_current_seen();
}
}  // namespace n002491d0

// 00249358 (was src/anon/batch_w43.cpp)
namespace n00249358 {
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
struct O408 { void** vt; u8 pad[404]; };
extern O408* mumi_new_marks asm("mumi_new_marks");
// Removes the three "new" mark sprites of the small menu.
/*TARGET 00249358*/
void mumi_leave_new_marks(void) asm("mumi_leave_new_marks");
void mumi_leave_new_marks(void) {
    for (s32 i = 0; i < 3; i++) {
        if (dk_obj2d_is_registered(&mumi_new_marks[i])) ((void (*)(void*))mumi_new_marks[i].vt[5])(&mumi_new_marks[i]);
    }
}
}  // namespace n00249358

// 002493c8 (was src/anon/batch_wcx.cpp)
namespace n002493c8 {
// 0x001d1da0: definition moved into src/anon/unit_001d14e0.cpp

extern u8* mumi_top_sel asm("mumi_top_sel");
extern s8 mumi_new_mark_bits asm("mumi_new_mark_bits");
extern u8* mumi_new_marks asm("mumi_new_marks");
s32 func_002891e8(u8*) asm("func_002891e8");
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
void func_00138c10(u8*, s32) asm("func_00138c10");
void Tz__SubMenu__SetNew(s32, s32) asm("Tz__SubMenu__SetNew");
// MUMI menu: marks the selected entry as seen, changes its "new" mark animation and
// clears the sub menu's new flag.
/*TARGET 002493c8*/
void mumi_mark_current_seen(void) asm("mumi_mark_current_seen");
void mumi_mark_current_seen(void)
{
    s32 i = func_002891e8(mumi_top_sel);
    if (!((mumi_new_mark_bits >> i) & 1)) return;
    if (dk_obj2d_is_registered(mumi_new_marks + i * 408)) {
        u8* o = mumi_new_marks + i * 408;
        if (((DkSprite*)o)->anim != 37) func_00138c10(o, 37);
    }
    Tz__SubMenu__SetNew(5, i);
}
}  // namespace n002493c8

// 00249480 (was src/anon/batch_w51.cpp)
namespace n00249480 {
// 0x00243020: definition moved into src/anon/unit_00242478.cpp

struct Ent36 { u8 pad[32]; s8 ids[4]; };
extern Ent36 D_00371d90[] asm("D_00371d90");
s32 func_001a6d08(s32) asm("func_001a6d08");
// Returns 1 if none of the conditions for small menu entry `idx` are met yet, else 0.
/*TARGET 00249480*/
s32 Tz__MUMI__SelCheck(s32 idx) asm("Tz__MUMI__SelCheck");
s32 Tz__MUMI__SelCheck(s32 idx) {
    s32 r = 1;
    for (s32 i = 0; i < 4; i++) {
        s8 c = D_00371d90[idx].ids[i];
        if (c < 0) break;
        if (func_001a6d08(c)) {
            r = 0;
            break;
        }
    }
    return r;
}
}  // namespace n00249480

// 00249508 (was unwritten gap: TR menu init, twin of 0x243298)
namespace n00249508 {
struct Alloc { void* (**vt)(Alloc*, u32, void*); };
struct Holder { u8 pad[0x14]; Alloc* al; };
extern Holder* dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
extern u8 dk_sprite_message_vtable asm("dk_sprite_message_vtable");
extern u8 dk_obj2d_vtable asm("dk_obj2d_vtable");
extern s32 trte_top_sel asm("trte_top_sel");
extern s32 trte_sel asm("trte_sel");
extern s32 trte_layout asm("trte_layout");
extern s32 D_0035ed7c asm("D_0035ed7c");
extern s32 trte_item_info_layout asm("trte_item_info_layout");
extern void* D_0035ed84 asm("D_0035ed84");
extern void* trte_score_msg asm("trte_score_msg");
extern s32 D_0035ed98 asm("D_0035ed98");
extern u8* trte_new_marks asm("trte_new_marks");
extern s8 trte_new_mark_bits asm("trte_new_mark_bits");
void func_00287b18(s32, s32) asm("func_00287b18");
s32 Tz__Select__Alloc(s32) asm("Tz__Select__Alloc");
void select_init_with_tables(s32, s32, s32) asm("select_init_with_tables");
void func_00288f48(s32, s32, s32, s32, s32) asm("func_00288f48");
void Tz__SmHelpMsg__SmHelpMsg(s32) asm("Tz__SmHelpMsg__SmHelpMsg");
s32 func_00103570(void) asm("func_00103570");
s32 func_001063f0(s32, s32) asm("func_001063f0");
void memset(s32, s32, s32) asm("memset");
void func_00239700(void*) asm("func_00239700");
void func_0031a838(void*) asm("func_0031a838");
void Tz__MenuCursor__SetPri(s32, s32) asm("Tz__MenuCursor__SetPri");
s32* func_00103eb0(void) asm("func_00103eb0");
void TASK_MANAGER__create_thread(s32, s32, s32, void*, s32) asm("TASK_MANAGER__create_thread");
void PauseThread_243(void*) asm("_ZN2Tz4TRTE11PauseThreadEP4TASK");
typedef void* (*AF)(s32, u32, void*);
extern s32 D_0032ba14_i asm("menu_allocator");
static inline void* Al(u32 n) { s32 a = D_0032ba14_i; return (*(AF*)*(s32*)a)(a, n, __builtin_return_address(0)); }
// Opens the TRTE world pause screen: allocates its list and help message
// objects, sets the cursor priority and starts the screen's own thread.
/*TARGET 00243298*/
void func_00249508(void) asm("func_00249508");
void func_00249508(void) {
    s32 v;
    u8* o;
    void* e60 = &dk_sprite_vtable;
    void* e40 = &dk_sprite_message_vtable;
    func_00287b18(2, 3);
    v = Tz__Select__Alloc(0x38);
    select_init_with_tables(v, 2, 1);
    trte_top_sel = v;
    v = Tz__Select__Alloc(0x38);
    select_init_with_tables(v, 2, 0);
    trte_sel = v;
    func_00288f48(v, 0x40, 0x80, 0, 0);
    trte_layout = 0;
    D_0035ed7c = 0;
    trte_item_info_layout = 0;
    v = (s32)Al(12);
    Tz__SmHelpMsg__SmHelpMsg(v);
    {
        u32 h1;
        u32 h;
        asm("lui %0,%%hi(trte_help_msg)" : "=r"(h1));
        asm("lui %0,%%hi(D_0035ed94)" : "=r"(h) : "r"(h1));
        asm("" : "+r"(v) : "r"(h));
        *(s32*)(h1 - 4720) = v;
        *(s8*)(h - 4716) = 0;
    }
    {
        Alloc* al = dk_obj2d_heap->al;
        o = (u8*)(*al->vt)(al, 436, 0);
        *(void**)o = e60;
        ((DkSprite*)o)->flags = 0;
        func_00239700(o + 24);
        ((DkSpriteMessage*)o)->text = 0;
        *(void**)o = e40;
        D_0035ed84 = o;
    }
    {
        Alloc* al = dk_obj2d_heap->al;
        o = (u8*)(*al->vt)(al, 436, 0);
        *(void**)o = &dk_obj2d_vtable;
        func_0031a838(o + 12);
        *(void**)o = e60;
        func_00239700(o + 24);
        *(void**)o = e40;
        ((DkSpriteMessage*)o)->text = 0;
        trte_score_msg = o;
    }
    v = func_001063f0(0x20, func_00103570());
    D_0035ed98 = v;
    memset(v, 0, 0x20);
    {
        register Holder* hh asm("$15") = dk_obj2d_heap;
        Alloc* al = hh->al;
        s32* p = (s32*)(*al->vt)(al, 820, 0);
        u8* base = (u8*)(p + 1);
        u8* q = base;
        s32 i = 1;
        void* vt = e60;
        register s32 m1 asm("$22") = -1;
        *p = 2;
        do {
            ((DkSprite*)q)->flags = 0;
            *(void**)q = vt;
            i--;
            func_00239700(q + 0x18);
            q += 0x198;
        } while (i != m1);
        trte_new_marks = base;
        trte_new_mark_bits = 0;
        // Same call in both arms: the arms merge after reload, but until then the argument
        // loads sit in their own blocks, so the two stores stay next to each other in the
        // first scheduling pass and their address halves get two registers (t7, t6).
        if (base) Tz__MenuCursor__SetPri(30026, -1); else Tz__MenuCursor__SetPri(30026, -1);
    }
    TASK_MANAGER__create_thread(func_00103eb0()[1], 0, 2000, (void*)PauseThread_243, 0x1000);
}
}  // namespace n00249508


// 00249770 (was unwritten gap: menu globals cleanup, like 0x243500)
namespace n00249770 {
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
extern void* trte_top_sel asm("trte_top_sel");
extern void* trte_sel asm("trte_sel");
extern void* trte_help_msg asm("trte_help_msg");
extern void* D_0035ed98 asm("D_0035ed98");
extern DO* trte_layout asm("trte_layout");
extern DO* D_0035ed7c asm("D_0035ed7c");
extern DO* trte_item_info_layout asm("trte_item_info_layout");
extern DO* D_0035ed84 asm("D_0035ed84");
extern DO* trte_score_msg asm("trte_score_msg");
extern El2* trte_new_marks asm("trte_new_marks");
extern AO* menu_allocator asm("menu_allocator");
void func_00288b00(void*) asm("func_00288b00");
void Tz__Select__Free(void*) asm("Tz__Select__Free");
void Tz__SmHelpMsg__dtor(void*) asm("Tz__SmHelpMsg__dtor");
void func_00106450(void*) asm("func_00106450");
// Frees the TRTE menu: its select lists, layouts, help message and other message
// objects.
void func_00249770(void) asm("func_00249770");
void func_00249770(void) {
    void* p;
    if ((p = trte_top_sel) != 0) { func_00288b00(p); Tz__Select__Free(p); trte_top_sel = 0; }
    if ((p = trte_sel) != 0) { func_00288b00(p); Tz__Select__Free(p); trte_sel = 0; }
    if (trte_layout) { trte_layout->vt->del(trte_layout); trte_layout = 0; }
    if (D_0035ed7c) { D_0035ed7c->vt->del(D_0035ed7c); D_0035ed7c = 0; }
    if (trte_item_info_layout) { trte_item_info_layout->vt->del(trte_item_info_layout); trte_item_info_layout = 0; }
    if ((p = trte_help_msg) != 0) { Tz__SmHelpMsg__dtor(p); menu_allocator->vt->free(menu_allocator, p); trte_help_msg = 0; }
    if (D_0035ed84) { D_0035ed84->vt->del(D_0035ed84); D_0035ed84 = 0; }
    if (trte_score_msg) { trte_score_msg->vt->del(trte_score_msg); trte_score_msg = 0; }
    if (D_0035ed98) { func_00106450(D_0035ed98); D_0035ed98 = 0; }
    if (trte_new_marks) {
        delete[] trte_new_marks;
        trte_new_marks = 0;
    }
}
}  // namespace n00249770


// 00249940 (was src/tozawa/smenu_tr.cpp)
namespace Tz { // method 00249940
extern u32 trte_lead_data_id asm("trte_lead_data_id");
void func_002430d8(u32) asm("func_002430d8");
void func_00102448(u32, u32) asm("func_00102448");
void Tz__TRTE__Setup() asm("Tz__TRTE__Setup");
void func_00242678(u32) asm("func_00242678");
void YI__IMAGE_CACHE__Clear() asm("YI__IMAGE_CACHE__Clear");
extern "C" u32 Tz__TRTE__Control() asm("Tz__TRTE__Control");
void Tz__TRTE__Draw() asm("Tz__TRTE__Draw");
// TRTE menu pause thread: loads its data, sets it up, then runs control and draw every
// frame until the menu exits.
/*TARGET 00249940*/
void TRTE::PauseThread(TASK* a0) {
    u32 s0 = (u32)a0;
    func_002430d8(trte_lead_data_id);
    func_00102448(s0, 1);
    Tz__TRTE__Setup();
    func_00242678(18014);
    while (1) {
        YI__IMAGE_CACHE__Clear();  // clear_64_entries_24
        if (Tz__TRTE__Control() != 0) {
            return;
        }
        Tz__TRTE__Draw();
        func_00102448(s0, 0);
    }
}
}  // Tz


// 002499b8 (was src/anon/batch_w3898.s)
namespace n002499b8 {
u8* menu_alloc_caller(u32) asm("menu_alloc_caller");
void func_0031a838(u8*) asm("func_0031a838");
void YI__IMAGE_FREEZE__IMAGE_FREEZE(u8*) asm("YI__IMAGE_FREEZE__IMAGE_FREEZE");
void YI__LAYOUT__LAYOUT(u8*) asm("YI__LAYOUT__LAYOUT");
void Tz__MenuUtil__CreateLay(u8*, s32, s32, s32, s32, s32, s32, s32, s32) asm("Tz__MenuUtil__CreateLay");
void Tz__Layout__SetImageCache(u8*) asm("Tz__Layout__SetImageCache");
s32 Tz__SubMenu__isSetNew(s32, s32) asm("Tz__SubMenu__isSetNew");
void Tz__Select__SetItem(void*, s32, s32, s32, u8*, s32, void*, u8*) asm("Tz__Select__SetItem");
u8* func_002891b8(void*, s32) asm("func_002891b8");
s32 func_0023aa98(u8*) asm("func_0023aa98");
s32 func_0023aa78(u8*) asm("func_0023aa78");
s32 Tz__MenuUtil__GetAlignType(s32) asm("Tz__MenuUtil__GetAlignType");
s32 func_0028ddd8(s32) asm("func_0028ddd8");
void func_001395f8(u8*) asm("func_001395f8");
void func_00139620(u8*) asm("func_00139620");
s32 func_002892f8(void*) asm("func_002892f8");
void func_00138c68(u8*, s32, s32) asm("func_00138c68");
void Tz__Select__SetCurrent(void*, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
s32 func_002891e8(void*) asm("func_002891e8");
void Tz__SmHelpMsg__Create(u8*, s32, u8*, u8*, u8*, u8*, u8*, u8*, u8*, s32, Ent36*, s32, s32) asm("Tz__SmHelpMsg__Create");
s32 func_001a6d08(s32) asm("func_001a6d08");
void func_0028af40(void*, s32) asm("func_0028af40");
void func_0028d980(u8*, s32, s32, s32, u8*, s32, s32, s32, s32) asm("func_0028d980");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_00287cc0(s32) asm("func_00287cc0");
s32 func_002887c8(void) asm("func_002887c8");
void func_00288750(void (*)(void)) asm("func_00288750");
Ent36* entry36_by_index(s32) asm("entry36_by_index");
void trte_pop_cursor_pos(void) asm("trte_pop_cursor_pos");
s16* trte_get_item_info(s32) asm("trte_get_item_info");
s32 trte_is_cleared(void) asm("trte_is_cleared");
void Tz__TRTE__CreateScore(void) asm("Tz__TRTE__CreateScore");
void Tz__TRTE__LoopAll(void) asm("Tz__TRTE__LoopAll");
void func_0024a260(void) asm("func_0024a260");
s32 Tz__TRTE__GetSeqInfo(void) asm("Tz__TRTE__GetSeqInfo");
void func_002b4388(u8*, Ent36*, s32) asm("func_002b4388");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 tz_layout_vtable[] asm("tz_layout_vtable");
extern u8 D_0035ed94 asm("D_0035ed94");
extern u8 trte_new_mark_bits asm("trte_new_mark_bits");
extern u8* trte_layout asm("trte_layout");
extern u8* D_0035ed7c asm("D_0035ed7c");
extern u8* trte_item_info_layout asm("trte_item_info_layout");
extern u8* D_0035ed84 asm("D_0035ed84");
extern u8* trte_help_msg asm("trte_help_msg");
extern void* trte_top_sel asm("trte_top_sel");
extern Ent36* D_0035eda0 asm("D_0035eda0");
extern u8 D_00371ea0[] asm("D_00371ea0");
extern u8 D_00371ec0[] asm("D_00371ec0");
extern u8 D_00371ec8[] asm("D_00371ec8");
extern u8 D_00371ed0[] asm("D_00371ed0");
extern u8 D_00371ed8[] asm("D_00371ed8");
extern u8 D_00371ee0[] asm("D_00371ee0");
extern Ent36 D_00371ee8[] asm("D_00371ee8");

static inline u8* NewLayout(void) {
    u8* o = menu_alloc_caller(160);
    *(u8**)o = dk_obj2d_vtable;
    func_0031a838(o + 12);
    *(u8**)o = tz_layout_vtable;
    YI__IMAGE_FREEZE__IMAGE_FREEZE(o + 24);
    YI__LAYOUT__LAYOUT(o + 48);
    return o;
}
static inline Ent36* GetEnt(s32 i) { return D_0035eda0 = entry36_by_index(i); }
// Sets up the TRTE world pause screen: creates its layout and fills its list
// with the entries and "new" marks.
/*TARGET 002499b8*/
void Tz__TRTE__Setup(void) asm("Tz__TRTE__Setup");
void Tz__TRTE__Setup(void) {
    s32 i, j, ok;
    s32 sel;
    s32 n, w, half;
    u8* o;
    Ent36* e;
    s32 p;
    sel = 0;
    D_0035ed94 = 0;
    trte_layout = NewLayout();
    Tz__MenuUtil__CreateLay(trte_layout, 30002, 0, 0, 30, 32, 0, 0, 0);
    Tz__Layout__SetImageCache(trte_layout);
    for (i = 0; i < 2; i++) {
        ok = 1;
        for (j = 0; j < 4; j++) {
            s32 t = GetEnt(i)->req[j];
            if (t < 0) break;
            if (!func_001a6d08(t)) { ok = 0; break; }
        }
        if (ok) {
            if (Tz__SubMenu__isSetNew(2, i) == 0) trte_new_mark_bits |= 1 << i;
            e = GetEnt(i);
            if (e->f10) sel = i;
            Tz__Select__SetItem(trte_top_sel, i, 0, 0, trte_layout, e->f12, e, e->name);
            o = func_002891b8(trte_top_sel, i);
            p = func_0023aa98(o + 24);
            ((DkSpriteMessage*)o)->align_type = Tz__MenuUtil__GetAlignType(p);
            ((DkSpriteMessage*)o)->font_type = func_0028ddd8(p);
            func_001395f8(o);
        }
    }
    i = 0;
    n = func_002892f8(trte_top_sel);
    w = func_0023aa78(func_002891b8(trte_top_sel, 0) + 24);
    half = (w * n) / 2;
    for (; i < n; i++) {
        func_00138c68(func_002891b8(trte_top_sel, i), 0, -half + w * i);
    }
    Tz__Select__SetCurrent(trte_top_sel, sel, 0, -1, -1);
    trte_pop_cursor_pos();
    sel = func_002891e8(trte_top_sel);
    Tz__Select__SetCurrent(trte_top_sel, sel, 1, 0, 2);
    half = 0xcb96;
    Tz__SmHelpMsg__Create(trte_help_msg, 30003, trte_layout, D_00371ea0, D_00371ec0, D_00371ec8, D_00371ed0, D_00371ed8, D_00371ee0, half, D_0035eda0, 0, 0);
    trte_item_info_layout = NewLayout();
    {
        s16* r = trte_get_item_info(sel);
        Tz__MenuUtil__CreateLay(trte_item_info_layout, 30002, 0, 0, r[0], r[2], 0, 0, 0);
    }
    Tz__Layout__SetImageCache(trte_item_info_layout);
    D_0035ed7c = NewLayout();
    Tz__MenuUtil__CreateLay(D_0035ed7c, 30019, 0, 0, 33, 35, 0, 0, 0);
    Tz__Layout__SetImageCache(D_0035ed7c);
    if (func_001a6d08(9) && trte_is_cleared()) {
        func_0028af40(trte_top_sel, 512);
        func_0028d980(D_0035ed84, 30011, 0, 0, trte_layout, 31, 33, 1074, 0);
        func_00139620(D_0035ed84);
        func_001395f8(D_0035ed84);
        ((DkSprite*)D_0035ed84)->field_195 = 1;
        { u8* a = D_0035ed84 + 24; ((U247FF0_Seq*)a)->flags |= 8; }
        ((DkSpriteMessage*)D_0035ed84)->align_type = 2;
    }
    Tz__TRTE__CreateScore();
    func_00287bd0(0, 0);
    func_00287cc0(0);
    if (func_002887c8()) {
        Tz__TRTE__LoopAll();
        D_0035ed94 = 1;
        func_00288750(func_0024a260);
    }
    sel = func_002891e8(trte_top_sel);
    if (sel == 1 && Tz__TRTE__GetSeqInfo()) {
        func_002b4388(trte_help_msg, &D_00371ee8[2], 0);
        return;
    }
    func_002b4388(trte_help_msg, &D_00371ee8[sel], 0);
}
}  // namespace n002499b8
