/*
 * System overview: the TTPT world-specific pause screen.
 * What it does in the game: a small menu run in its own pause thread; the name starts with the
 * Twilight Town world code "tt". It lists items with info and "new" marks, has a score cursor and
 * checks whether any minigame was cleared (probably the Twilight Town job/minigame list).
 * Main class: Tz::TTPT (PauseThread, Setup, CtrlTop, Draw, LoopAll) with helpers for item count/
 * info, score cursor and remembered cursor position; Tz::TTMY::Init.
 * Connections: TASK_MANAGER::create_thread, MENU::pauseExit, Tz::Select, Tz::MenuCursor,
 * Tz::MenuUtil, Tz::MenuBasic; TTMY itself is in unit_0024e7e8.cpp.
 */
// Linked unit 0x0024cda8-0x0024e7e8 (one namespace per old matched source; class methods in their own namespace).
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
#include "./unit_00250fb8_structs.hpp"
#include "./unit_0024cda8_structs.hpp"

// 0024cda8 (was src/tozawa/smenu_ttpt.cpp)
namespace Tz { // method 0024cda8
extern u32 ttpt_lead_data_id asm("ttpt_lead_data_id");
void func_002430d8(u32) asm("func_002430d8");
void func_00102448(u32, u32) asm("func_00102448");
void Tz__TTPT__Setup() asm("Tz__TTPT__Setup");
void YI__IMAGE_CACHE__Clear() asm("YI__IMAGE_CACHE__Clear");
extern "C" u32 Tz__TTPT__Control() asm("Tz__TTPT__Control");
void Tz__TTPT__Draw() asm("Tz__TTPT__Draw");
// TTPT menu pause thread: loads its data, sets it up, then runs control and draw every
// frame until the menu exits.
/*TARGET 0024cda8*/
void TTPT::PauseThread(TASK* a0) {
    u32 s0 = (u32)a0;
    func_002430d8(ttpt_lead_data_id);
    func_00102448(s0, 1);
    Tz__TTPT__Setup();
    while (1) {
        YI__IMAGE_CACHE__Clear();  // clear_64_entries_24
        if (Tz__TTPT__Control() != 0) {
            return;
        }
        Tz__TTPT__Draw();
        func_00102448(s0, 0);
    }
}
}  // Tz

// 0024ce18 (was src/anon/batch_w3968_mam.cpp)
namespace n0024ce18 {
struct Ent36 { u8 pad0[8]; u8 name[8]; s8 f10; bool on; u16 f12; u8 pad14[8]; s8 req[4]; u8 pad32[4]; };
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
void func_00139570(u8*) asm("func_00139570");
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
s32 ttpt_get_item_count(void) asm("ttpt_get_item_count");
Ent36* ttpt_get_pos_table(void) asm("ttpt_get_pos_table");
void ttpt_pop_cursor_pos(void) asm("ttpt_pop_cursor_pos");
s16* ttpt_get_item_info(s32) asm("ttpt_get_item_info");
s32 ttpt_any_minigame_cleared(void) asm("ttpt_any_minigame_cleared");
void ttpt_create_score_cursor(void) asm("ttpt_create_score_cursor");
void Tz__TTPT__LoopAll(void) asm("Tz__TTPT__LoopAll");
void func_0024d6b8(void) asm("func_0024d6b8");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 tz_layout_vtable[] asm("tz_layout_vtable");
extern u8 D_0035edf0 asm("D_0035edf0");
extern s32 D_0035edf4 asm("D_0035edf4");
extern u8 ttpt_new_mark_bits asm("ttpt_new_mark_bits");
extern u8* ttpt_layout asm("ttpt_layout");
extern u8* D_0035edd8 asm("D_0035edd8");
extern u8* ttpt_item_info_layout asm("ttpt_item_info_layout");
extern u8* D_0035ede0 asm("D_0035ede0");
extern u8* ttpt_help_msg asm("ttpt_help_msg");
extern void* ttpt_top_sel asm("ttpt_top_sel");
extern "C" u8 D_00372158[];
extern "C" u8 D_00372190[];
extern "C" u8 D_00372198[];
extern "C" u8 D_003721a0[];
extern "C" u8 D_003721a8[];
extern "C" u8 D_003721b0[];
static inline u8* NewLayout(void) {
    u8* o = menu_alloc_caller(160);
    *(u8**)o = dk_obj2d_vtable;
    func_0031a838(o + 12);
    *(u8**)o = tz_layout_vtable;
    YI__IMAGE_FREEZE__IMAGE_FREEZE(o + 24);
    YI__LAYOUT__LAYOUT(o + 48);
    return o;
}
// Sets up the TTPT world pause screen: creates its layout and fills its list
// with items and "new" marks.
/*TARGET 0024ce18*/
void Tz__TTPT__Setup(void) asm("Tz__TTPT__Setup");
void Tz__TTPT__Setup(void) {
    s32 i, j, ok;
    s32 sel;
    s32 n, w, half;
    s32 cnt;
    u8* o;
    Ent36* e;
    Ent36* tbl;
    s32 p;
    sel = 0;
    i = 0;
    D_0035edf0 = 0;
    ttpt_layout = NewLayout();
    Tz__MenuUtil__CreateLay(ttpt_layout, 30002, 0, 0, 30, 32, 0, 0, 0);
    Tz__Layout__SetImageCache(ttpt_layout);
    cnt = ttpt_get_item_count();
    tbl = ttpt_get_pos_table();
    for (; i < cnt; i++) {
        s8* r;
        e = &tbl[i];
        o = 0;
        ok = 1;
        for (j = 0, r = e->req; j < 4; j++) {
            s32 t = *r++;
            if (t < 0) break;
            if (!func_001a6d08(t)) { ok = 0; break; }
        }
        if (ok) {
            n = i; if (D_0035edf4) n = i + 3; if (Tz__SubMenu__isSetNew(0, n) == 0) ttpt_new_mark_bits |= 1 << i;
            if (e->f10) sel = i;
            Tz__Select__SetItem(ttpt_top_sel, i, 0, 0, ttpt_layout, e->f12, e, e->name);
            o = func_002891b8(ttpt_top_sel, i);
            p = func_0023aa98(o + 24);
            ((DkSpriteMessage*)o)->align_type = Tz__MenuUtil__GetAlignType(p);
            ((DkSpriteMessage*)o)->font_type = func_0028ddd8(p);
            func_001395f8(o);
        }
        if (!(*(u8*)&e->on & 1)) func_00139570(o);
    }
    i = 0;
    cnt = func_002892f8(ttpt_top_sel);
    o = func_002891b8(ttpt_top_sel, 0); w = func_0023aa78(o + 24);
    half = (w * cnt) / 2; n = half;
    for (; i < cnt; i++) {
        func_00138c68(func_002891b8(ttpt_top_sel, i), 0, w * i - n);
    }
    Tz__Select__SetCurrent(ttpt_top_sel, sel, 0, -1, -1);
    ttpt_pop_cursor_pos();
    sel = func_002891e8(ttpt_top_sel);
    Tz__Select__SetCurrent(ttpt_top_sel, sel, 1, 0, 2);
    n = 0xcb96; Tz__SmHelpMsg__Create(ttpt_help_msg, 30003, ttpt_layout, D_00372158, D_00372190, D_00372198, D_003721a0, D_003721a8, D_003721b0, n, &tbl[sel], 0, 0);
    ttpt_item_info_layout = NewLayout();
    {
        s16* r = ttpt_get_item_info(sel);
        Tz__MenuUtil__CreateLay(ttpt_item_info_layout, 30002, 0, 0, r[0], r[2], 0, 0, 0);
    }
    Tz__Layout__SetImageCache(ttpt_item_info_layout);
    D_0035edd8 = NewLayout();
    Tz__MenuUtil__CreateLay(D_0035edd8, 30019, 0, 0, 33, 35, 0, 0, 0);
    Tz__Layout__SetImageCache(D_0035edd8);
    if (func_001a6d08(7) && ttpt_any_minigame_cleared()) {
        func_0028af40(ttpt_top_sel, 512);
        func_0028d980(D_0035ede0, 30011, 0, 0, ttpt_layout, 31, 33, 2887, 0);
        func_00139620(D_0035ede0);
        func_001395f8(D_0035ede0);
        *(u8*)&((DkSprite*)D_0035ede0)->field_195 = 1;
        { u8* a = (u8*)&((DkSprite*)D_0035ede0)->seq; *(u32*)&((YiSequence*)a)->flags.w |= 8; }
    }
    ttpt_create_score_cursor();
    func_00287bd0(0, 0);
    n = 0;
    func_00287cc0(n);
    if (func_002887c8()) {
        Tz__TTPT__LoopAll();
        D_0035edf0 = 1;
        func_00288750(func_0024d6b8);
    }
}
}  // namespace n0024ce18

// 0024d348 (was src/anon/batch_wcx2.cpp)
namespace n0024d348 {
struct Opt28 { u8 pad[8]; u8 text[8]; s8 def; u8 pad2; u16 id; u8 pad3[16]; };
extern Opt28 ttpt_sel_options[] asm("ttpt_sel_options");
extern u32 ttpt_sel asm("ttpt_sel");
extern u32 ttpt_layout asm("ttpt_layout");
extern u32 ttpt_help_msg asm("ttpt_help_msg");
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
// Sets up the TTPT option select list: sets up the two options with their layout text,
// offsets, alignment and font, selects the one marked as default and shows its help
// text.
/*TARGET 0024d348*/
void Tz__TTPT__SetupSel(void) asm("Tz__TTPT__SetupSel");
void Tz__TTPT__SetupSel(void)
{
    s32 sel = 0;
    for (s32 i = 0; i < 2; i++) {
        Opt28* e = (Opt28*)((u8*)(i * 36) + (u32)ttpt_sel_options);
        if (e->def) sel = i;
        Tz__Select__SetItem(ttpt_sel, i, 0, 0, ttpt_layout, e->id, e, (u8*)(i * 36) + (u32)ttpt_sel_options[0].text);
        u8* o = func_002891b8(ttpt_sel, i);
        Tz__Select__SetExOffset(ttpt_sel, i, func_0023aa78(o + 24), 0);
        u32 x = func_0023aa98(o + 24);
        ((DkSpriteMessage*)o)->align_type = Tz__MenuUtil__GetAlignType(x);
        ((DkSpriteMessage*)o)->font_type = func_0028ddd8(x);
        func_001395f8(o);
    }
    Tz__Select__SetCurrent(ttpt_sel, sel, 1, 0, 2);
    func_002b4388(ttpt_help_msg, &ttpt_sel_options[sel], 0);
}
}  // namespace n0024d348

// 0024d4a0 (was src/anon/batch_w88.cpp)
namespace n0024d4a0 {
s32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
s32 func_0023f0c0(u32) asm("func_0023f0c0");
void func_0023f070(u32, s32, s32) asm("func_0023f070");
s32 func_0028acc8(u32) asm("func_0028acc8");
void func_0028ab20(u32) asm("func_0028ab20");
u32 func_002891e8(u32) asm("func_002891e8");
u8* ttpt_get_item_info(u32) asm("ttpt_get_item_info");
void func_0028da70(u32, u32) asm("func_0028da70");
extern u32 ttpt_layout asm("ttpt_layout");
extern u32 ttpt_top_sel asm("ttpt_top_sel");
extern u32 ttpt_item_info_layout asm("ttpt_item_info_layout");
extern u32 D_0035edd8 asm("D_0035edd8");
extern u32 D_0035ede0 asm("D_0035ede0");
extern u32 ttpt_score_msg asm("ttpt_score_msg");
#define SETANIM(o, id) if (dk_obj2d_is_registered(o)) { if (func_0023f0c0(o) != (id)) func_0023f070(o, id, -1); }
// Twilight Town menu: keeps its layouts looping and shows the info layout of the
// selected entry.
/*TARGET 0024d4a0*/
void Tz__TTPT__LoopAll(void) asm("Tz__TTPT__LoopAll");
void Tz__TTPT__LoopAll(void) {
    SETANIM(ttpt_layout, 32);
    if (func_0028acc8(ttpt_top_sel)) {
        func_0028ab20(ttpt_top_sel);
        TtptItemInfo* s = (TtptItemInfo*)ttpt_get_item_info(func_002891e8(ttpt_top_sel));
        SETANIM(ttpt_item_info_layout, s->anim);
    }
    SETANIM(D_0035edd8, 35);
    func_0028da70(D_0035ede0, 33);
    func_0028da70(ttpt_score_msg, 41);
}
}  // namespace n0024d4a0

// 0024d5a8 (was unwritten gap: TTPT fade-out, like 0x248828)
namespace n0024d5a8 {
typedef void (*VFn)(...);
struct VObj { VFn* vt; };
extern VObj* ttpt_layout asm("ttpt_layout");
extern VObj* ttpt_item_info_layout asm("ttpt_item_info_layout");
extern VObj* D_0035edd8 asm("D_0035edd8");
extern VObj* D_0035ede0 asm("D_0035ede0");
extern VObj* ttpt_score_msg asm("ttpt_score_msg");
extern u32 ttpt_top_sel asm("ttpt_top_sel");
extern u32 ttpt_sel asm("ttpt_sel");
s32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
s32 func_0028acc8(u32) asm("func_0028acc8");
void func_0028abe0(u32) asm("func_0028abe0");
void ttpt_leave_new_marks(void) asm("ttpt_leave_new_marks");
void func_0028ce38(void) asm("func_0028ce38");
// Twilight Town menu: calls leave on its layouts that are still on screen.
void func_0024d5a8(void) asm("func_0024d5a8");
void func_0024d5a8(void) {
    if (dk_obj2d_is_registered((u32)ttpt_layout)) ttpt_layout->vt[5](ttpt_layout);
    if (dk_obj2d_is_registered((u32)ttpt_item_info_layout)) ttpt_item_info_layout->vt[5](ttpt_item_info_layout);
    if (dk_obj2d_is_registered((u32)D_0035edd8)) D_0035edd8->vt[5](D_0035edd8);
    if (func_0028acc8(ttpt_top_sel)) func_0028abe0(ttpt_top_sel);
    if (func_0028acc8(ttpt_sel)) func_0028abe0(ttpt_sel);
    if (dk_obj2d_is_registered((u32)D_0035ede0)) D_0035ede0->vt[5](D_0035ede0);
    if (dk_obj2d_is_registered((u32)ttpt_score_msg)) ttpt_score_msg->vt[5](ttpt_score_msg);
    ttpt_leave_new_marks();
    func_0028ce38();
}
}  // namespace n0024d5a8
// 0024d6b8 (was unwritten gap: pause callback)
namespace n0024d6b8 {
extern u8 D_0035edf0 asm("D_0035edf0");
void func_0024d6b8(void) asm("func_0024d6b8");
void func_0024d6b8(void) { D_0035edf0 = 0; }
}  // namespace n0024d6b8

// 0024d6c8 (was src/anon/batch_w77.cpp)
namespace n0024d6c8 {
extern u32 ttpt_top_sel asm("ttpt_top_sel");
extern u32 ttpt_sel asm("ttpt_sel");
extern u32 ttpt_layout asm("ttpt_layout");
extern u32 D_0035edd8 asm("D_0035edd8");
extern u32 ttpt_item_info_layout asm("ttpt_item_info_layout");
s32 func_00287bc0(void) asm("func_00287bc0");
void Tz__MenuBase__SaveMode(void) asm("Tz__MenuBase__SaveMode");
// copy_globals_3words
s32 func_00287db0(void) asm("func_00287db0");
s32 func_0028acc8(u32) asm("func_0028acc8");
s32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
void MENU__pauseExit(void) asm("MENU__pauseExit");
void ttpt_ctrl_sel(void) asm("ttpt_ctrl_sel");
void Tz__TTPT__CtrlTop(void) asm("Tz__TTPT__CtrlTop");
// TTPT menu control: on exit request, once all lists and sprites are gone it leaves
// pause (returns 1); otherwise runs the top page or the select page. Returns 0 while
// open.
/*TARGET 0024d6c8*/
s32 Tz__TTPT__Control(void) asm("Tz__TTPT__Control");
s32 Tz__TTPT__Control(void)
{
    s32 st = func_00287bc0();
    Tz__MenuBase__SaveMode();  // copy_globals_3words
    if (func_00287db0()) {
        if (func_0028acc8(ttpt_top_sel) || func_0028acc8(ttpt_sel) || dk_obj2d_is_registered(ttpt_layout) || dk_obj2d_is_registered(D_0035edd8) || dk_obj2d_is_registered(ttpt_item_info_layout)) return 0;
        MENU__pauseExit();
        return 1;
    }
    switch (st) {
    case 0: Tz__TTPT__CtrlTop(); break;
    case 1: ttpt_ctrl_sel(); break;
    }
    return 0;
}
}  // namespace n0024d6c8

// 0024d7a0 (was src/anon/batch_wcx2.cpp)
// shared by the functions below (was copied into each namespace)
struct VecD;
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));

namespace n0024d7a0 {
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
// 0028fe38: moved to src/anon/unit_0028f1e0.cpp
// ---- 0024e5b0
extern u32 ttpt_top_sel asm("ttpt_top_sel");
// 0x0024be68: definition moved into src/anon/unit_0024ba58.cpp

// --------------------
extern u8 D_0035edf0 asm("D_0035edf0");
s32 func_00287cd0() asm("func_00287cd0");
s32 func_00289380_x8809(s32) asm("select_update_input");
s32 func_00289310_x8810(s32) asm("func_00289310");
s32 func_0028ae28_x8811(s32, s32) asm("func_0028ae28");
void Tz__TTPT__LoopAll() asm("Tz__TTPT__LoopAll");
void func_00287c90(s32) asm("func_00287c90");
void Tz__TTPT__CreateNewMark() asm("Tz__TTPT__CreateNewMark");
void func_00287df0_x8815(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
void ttpt_push_cursor_pos() asm("ttpt_push_cursor_pos");
void func_002535b0(s32) asm("func_002535b0");
void func_00288658(s32, s32) asm("func_00288658");
void func_0024d5a8() asm("func_0024d5a8");
void Tz__MenuBasic__StartFade(void (*)()) asm("Tz__MenuBasic__StartFade");
void func_00287da0() asm("func_00287da0");
void Tz__TTPT__SetupSel() asm("Tz__TTPT__SetupSel");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_00287cc0(s32) asm("func_00287cc0");
// Control step of the top page of the TTPT world pause menu: moves the cursor, updates
// the new marks and opens the chosen entry.
/*TARGET 0024d7a0*/
void Tz__TTPT__CtrlTop() asm("Tz__TTPT__CtrlTop");
void Tz__TTPT__CtrlTop() {
    s32 a = func_00287cd0();
    s32 r = func_00289380_x8809(ttpt_top_sel);
    if (D_0035edf0) return;
    if (r != -1 || func_00289310_x8810(ttpt_top_sel)) {
        if (!func_0028ae28_x8811(ttpt_top_sel, 0)) Tz__TTPT__LoopAll();
    }
    if (!a && func_0028ae28_x8811(ttpt_top_sel, 0)) {
        func_00287c90(1);
        Tz__TTPT__CreateNewMark();
    }
    func_00287df0_x8815(r, func_00289310_x8810(ttpt_top_sel), 1, 0, 1);
    switch (r) {
    case -6:
        ttpt_push_cursor_pos();
        func_002535b0(3);
        func_00288658(2, 106);
        Tz__MenuBasic__StartFade(func_0024d5a8);
    case -4: case -2:
        func_00287da0();
        break;
    case -5: case -3: case -1:
        break;
    case 0: case 1: case 2:
        Tz__TTPT__SetupSel();
        func_00287bd0(1, 0);
        func_00287cc0(0);
        break;
    }
}
}  // namespace n0024d7a0

// .rodata words 0x372118 read by other code (retail bytes, in place)
namespace r00372118 {
extern const u32 R_00372118[2] asm("D_00372118") __attribute__((aligned(4))) = { 0x3d003c, 0x3e };
extern const u32 R_00372120[2] asm("D_00372120") __attribute__((aligned(4))) = { 0x40003f, 0x41 };
}  // namespace r00372118

// 0024d910 (was src/anon/batch_wcx2.cpp)
namespace n0024d910 {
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
extern s32 D_0035edd0_24d asm("ttpt_sel");
extern s32 D_0035edcc_24d asm("ttpt_top_sel");
extern s32 D_0035edec_24d asm("ttpt_help_msg");
extern s32 D_0035edf4_24d asm("D_0035edf4");
extern s16 D_00372118[] asm("D_00372118");
extern s16 D_00372120[] asm("D_00372120");
u8* ttpt_get_pos_table() asm("ttpt_get_pos_table");
s32 func_00287cd0() asm("func_00287cd0");
s32 func_00289380_x10264(s32) asm("select_update_input");
s32 func_0028acc8_x10265(s32) asm("func_0028acc8");
s32 func_00289310_x10266(s32) asm("func_00289310");
void func_0028abe0_x10267(s32) asm("func_0028abe0");
s32 func_002891e8_x10268(s32) asm("func_002891e8");
void func_002b4388_x10270(s32, void*, s32) asm("func_002b4388");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_00287cc0(s32) asm("func_00287cc0");
s32 func_0028ae28_x10273(s32, s32) asm("func_0028ae28");
void func_0028ab20_x10274(s32) asm("func_0028ab20");
void func_00287c90(s32) asm("func_00287c90");
void func_00287df0_x10276(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
void func_0028aa40(s32) asm("func_0028aa40");
void func_00287b08(s32) asm("func_00287b08");
void func_00287da0() asm("func_00287da0");
// Control step of the TTPT world pause menu: moves the cursor, handles choosing an entry
// or leaving.
/*TARGET 0024d910*/
void ttpt_ctrl_sel() asm("ttpt_ctrl_sel");
void ttpt_ctrl_sel() {
    s32 a = func_00287cd0();
    s32 r = func_00289380_x10264(D_0035edd0_24d);
    if (a == 2) {
        if (func_0028acc8_x10265(D_0035edd0_24d)) {
            if (r != -1 || func_00289310_x10266(D_0035edd0_24d)) func_0028abe0_x10267(D_0035edd0_24d);
            return;
        }
        u8* base = ttpt_get_pos_table();
        func_002b4388_x10270(D_0035edec_24d, base + func_002891e8_x10268(D_0035edcc_24d) * 36, 0);
        func_00287bd0(0, 0);
        func_00287cc0(1);
        return;
    }
    if (r != -1 || func_00289310_x10266(D_0035edd0_24d)) {
        if (!func_0028ae28_x10273(D_0035edd0_24d, 0)) func_0028ab20_x10274(D_0035edd0_24d);
    }
    if (!a && func_0028ae28_x10273(D_0035edd0_24d, 0)) func_00287c90(1);
    func_00287df0_x10276(r, func_00289310_x10266(D_0035edd0_24d), 0, 0, 1);
    switch (r) {
    case -2: case 1:
        func_0028aa40(D_0035edd0_24d);
        func_00287c90(1);
        break;
    case 0: {
        s32 n = func_002891e8_x10268(D_0035edcc_24d);
        func_00287b08((D_0035edf4_24d == 0 ? D_00372118 : D_00372120)[n]);
        func_00287da0();
        break;
    }
    case -4: case -3: case -1:
        break;
    }
}
}  // namespace n0024d910

// 0024db28 (was src/anon/batch_w1579_g.cpp)
namespace n0024db28 {
// 0x0024c1a8: definition moved into src/anon/unit_0024ba58.cpp
struct Tdb28 { s16 a; s16 b; s16 c; };
extern s32 ttpt_top_sel asm("ttpt_top_sel");
extern s32 ttpt_sel asm("ttpt_sel");
extern s32 ttpt_layout asm("ttpt_layout");
extern s32 D_0035edd8 asm("D_0035edd8");
extern s32 ttpt_item_info_layout asm("ttpt_item_info_layout");
extern s32 D_0035ede0 asm("D_0035ede0");
extern s32 ttpt_score_msg asm("ttpt_score_msg");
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
Tdb28* ttpt_get_item_info(s32) asm("ttpt_get_item_info");
void func_0028dac8(s32, s32) asm("func_0028dac8");
void func_0028ce38(void) asm("func_0028ce38");
void ttpt_leave_new_marks(void) asm("ttpt_leave_new_marks");
void ttpt_clear_select_items(void) asm("ttpt_clear_select_items");
s32 Tz__MenuCursor__isExist(s32) asm("Tz__MenuCursor__isExist");
void Tz__MenuCursor__Create(s32, s32, s32, s32, s32, s32) asm("Tz__MenuCursor__Create");
s32 func_002891d0(s32) asm("func_002891d0");
void Tz__MenuCursor__SetParent(s32, s32) asm("Tz__MenuCursor__SetParent");
void record408_alloc_init(s32) asm("record408_alloc_init");
s32 func_00287c50(void) asm("func_00287c50");
void Tz__MenuCursor__SetType(s32, s32) asm("Tz__MenuCursor__SetType");
void Tz__TTPT__DrawSelector(s32, s32, s32) asm("Tz__TTPT__DrawSelector");
struct NoTaildb28 { ~NoTaildb28() {} };
// Draws the TTPT menu: its layout, list with item info and cursor.
/*TARGET 0024db28*/
void Tz__TTPT__Draw(void) asm("Tz__TTPT__Draw");
void Tz__TTPT__Draw(void) {
    NoTaildb28 nt;
    s32 mode = func_00287bc0();
    s32 sub = func_00287cd0();
    if (func_00287db0() != 0) {
        if (func_002887c8() == 0) {
            func_0028dae0(ttpt_layout, 31);
            if (func_0028acc8(ttpt_top_sel) != 0 && dk_obj2d_is_registered(ttpt_item_info_layout) != 0) {
                func_0028dae0(ttpt_item_info_layout, ttpt_get_item_info(func_002891e8(ttpt_top_sel))->b);
            }
            func_0028dae0(D_0035edd8, 34);
            if (func_0028acc8(ttpt_top_sel) != 0 && func_0028acb8(ttpt_top_sel) == 0) {
                func_0028aa40(ttpt_top_sel);
            }
            if (func_0028acc8(ttpt_sel) != 0 && func_0028acb8(ttpt_sel) == 0) {
                func_0028aa40(ttpt_sel);
            }
            func_0028dac8(D_0035ede0, 32);
            func_0028dac8(ttpt_score_msg, 40);
        }
        ttpt_leave_new_marks();
        func_0028ce38();
    }
    ttpt_clear_select_items();
    if (func_00287db0() == 0) {
        s32 obj = mode == 0 ? ttpt_top_sel : ttpt_sel;
        s32 side = mode != 0;
        if (func_0028acc8(obj) != 0 && sub == 1) {
            if (Tz__MenuCursor__isExist(side) == 0) {
                Tz__MenuCursor__Create(side, 0, 0, ttpt_layout, 15, 14);
                Tz__MenuCursor__SetParent(side, func_002891d0(obj));
            }
        } else if (sub == 2 && Tz__MenuCursor__isExist(side) != 0) {
            record408_alloc_init(side);
        }
        if (func_00287c50() != 0 && Tz__MenuCursor__isExist(0) != 0) {
            Tz__MenuCursor__SetType(0, side);
        }
        Tz__TTPT__DrawSelector(obj, mode, side);
    }
}
}  // namespace n0024db28

// 0024dd68 (was src/anon/batch_w1262.cpp)
namespace n0024dd68 {
extern s32 ttpt_item_info_layout asm("ttpt_item_info_layout");
extern s32 ttpt_help_msg asm("ttpt_help_msg");
extern u8 ttpt_sel_options[] asm("ttpt_sel_options");
s32 func_00287cd0_a(s32) asm("func_00287cd0");
s32 func_00289310_a(s32) asm("func_00289310");
s32 func_002891e8_a(s32) asm("func_002891e8");
void func_002890e0(s32, s32, s32, s32, s32) asm("func_002890e0");
void Tz__Select__SetSeqNum(s32, s32, s32, s32, s32, s32, s32) asm("Tz__Select__SetSeqNum");
s16* ttpt_get_item_info(s32) asm("ttpt_get_item_info");
void func_0023f070(s32, s32, s32) asm("func_0023f070");
void ttpt_mark_current_seen(void) asm("ttpt_mark_current_seen");
s32 Tz__MenuCursor__isExist(s32) asm("Tz__MenuCursor__isExist");
s32 func_002891d0(s32) asm("func_002891d0");
void Tz__MenuCursor__SetParent(s32, s32) asm("Tz__MenuCursor__SetParent");
u8* ttpt_get_pos_table(void) asm("ttpt_get_pos_table");
void func_002b4388(s32, void *, s32) asm("func_002b4388");
void Tz__TTPT__UpdateScore(void) asm("Tz__TTPT__UpdateScore");
// Draws the selector of the TTPT world pause menu: sets each item's sequence number,
// marks the current one as seen and shows the cursor.
/*TARGET 0024dd68*/
void Tz__TTPT__DrawSelector(s32 a0, s32 a1, s32 a2) asm("Tz__TTPT__DrawSelector");
void Tz__TTPT__DrawSelector(s32 a0, s32 a1, s32 a2)
{
  s32 idx;
  u8 *p;
  if ((func_00287cd0_a(a0) == 1) && (func_00289310_a(a0) != 0))
  {
    idx = func_002891e8_a(a0);
    func_002890e0(a0, 1, 2, 0, -1);
    Tz__Select__SetSeqNum(a0, idx, 1, 1, 2, 0, -1);
    if (a1 == 0)
    {
      func_0023f070(ttpt_item_info_layout, ttpt_get_item_info(idx)[2], -1);
      ttpt_mark_current_seen();
    }
    if (Tz__MenuCursor__isExist(a2) != 0)
    {
      Tz__MenuCursor__SetParent(a2, func_002891d0(a0));
    }
    p = ttpt_sel_options;
    if (a1 == 0)
    {
      if (a0 || p)
      {
        p = ttpt_get_pos_table();
      }
      else
      {
        p = ttpt_get_pos_table();
      }
    }
    func_002b4388(ttpt_help_msg, p + (idx * 36), 0);
    Tz__TTPT__UpdateScore();
  }
}
}  // namespace n0024dd68

// 0024dea8 (was src/anon/batch_wcx.cpp)
namespace n0024dea8 {
// 0x002493c8: definition moved into src/anon/unit_00247ff0.cpp

extern u8* ttpt_top_sel asm("ttpt_top_sel");
extern u8* ttpt_sel asm("ttpt_sel");
s32 func_002892f8(u8*) asm("func_002892f8");
s32 func_0028acc8(u8*) asm("func_0028acc8");
void select_clear_items(u8*) asm("select_clear_items");
// Clears the items of the Twilight Town menu selections that are not active.
/*TARGET 0024dea8*/
void ttpt_clear_select_items(void) asm("ttpt_clear_select_items");
void ttpt_clear_select_items(void)
{
    if (ttpt_top_sel) {
        s32 a = func_002892f8(ttpt_top_sel);
        if (!func_0028acc8(ttpt_top_sel) && a) select_clear_items(ttpt_top_sel);
    }
    if (ttpt_sel) {
        s32 a = func_002892f8(ttpt_sel);
        if (!func_0028acc8(ttpt_sel) && a) select_clear_items(ttpt_sel);
    }
}
}  // namespace n0024dea8

// 0024df58 (was src/anon/tiny_auto80_queue.cpp)
namespace n0024df58 {
extern u32 ttpt_top_sel asm("ttpt_top_sel");
void save_stack_push(...) asm("save_stack_push");
u32 global_flag_nonzero(...) asm("global_flag_nonzero");
u32 func_002891e8(...) asm("func_002891e8");
/*TARGET 0024df58*/
// 0x0024c650: definition moved into src/anon/unit_0024ba58.cpp

void ttpt_push_cursor_pos() asm("_Z20ttpt_push_cursor_posv");
// 0x0024c650: definition moved into src/anon/unit_0024ba58.cpp

void ttpt_push_cursor_pos() {
    global_flag_nonzero();  // global_flag_nonzero
    u32 cursorPos = func_002891e8(ttpt_top_sel);
    save_stack_push(&cursorPos, 4);
}
}  // namespace n0024df58

// 0024df90 (was src/anon/tiny_auto80_queue.cpp)
namespace n0024df90 {
extern u32 ttpt_top_sel asm("ttpt_top_sel");
void save_stack_pop(...) asm("save_stack_pop");
u32 global_flag_nonzero(...) asm("global_flag_nonzero");
void Tz__Select__SetCurrent(...) asm("Tz__Select__SetCurrent");
// Restores the saved list cursor position from the save stack, if one was pushed.
/*TARGET 0024df90*/
void ttpt_pop_cursor_pos() asm("_Z19ttpt_pop_cursor_posv");
void ttpt_pop_cursor_pos() {
    u32 sp0;
    if (global_flag_nonzero() != 0) {  // global_flag_nonzero
        save_stack_pop(&sp0);
        Tz__Select__SetCurrent(ttpt_top_sel, sp0, 0, (u32)-1, (u32)-1);
        global_flag_nonzero();  // global_flag_nonzero
    }
}
}  // namespace n0024df90

// 0024dfe0 (was src/anon/tiny_auto80_queue.cpp)
namespace n0024dfe0 {
extern u32 D_0035edf4 asm("D_0035edf4");
extern u32 ttpt_item_count0 asm("ttpt_item_count0");
extern u32 ttpt_item_count1 asm("ttpt_item_count1");
// Returns the item count of the small pause menu, picking one of two values by a mode flag.
/*TARGET 0024dfe0*/
u32 ttpt_get_item_count() asm("_Z19ttpt_get_item_countv");
u32 ttpt_get_item_count() {
    if (D_0035edf4 != 0) {
        return ttpt_item_count1;
    }
    return ttpt_item_count0;
}
}  // namespace n0024dfe0

// 0024e008 (was src/anon/batch_w27.cpp)
namespace n0024e008 {
// 0x00225aa8: definition moved into src/anon/unit_00224780.cpp



struct S6 { u8 b[6]; };
extern S6 ttpt_item_info_table0[] asm("ttpt_item_info_table0");
extern S6 ttpt_item_info_table1[] asm("ttpt_item_info_table1");
extern u32 D_0035edf4 asm("D_0035edf4");
void ttpt_get_item_count(void) asm("ttpt_get_item_count");
// Returns the item info entry of the small pause menu, from one of two tables picked by a mode flag.
/*TARGET 0024e008*/
S6* ttpt_get_item_info(s32 i) asm("ttpt_get_item_info");
S6* ttpt_get_item_info(s32 i) {
    ttpt_get_item_count();
    if (D_0035edf4 == 0) return &ttpt_item_info_table0[i];
    return &ttpt_item_info_table1[i];
}
}  // namespace n0024e008

// 0024e058 (was src/anon/tiny_auto80_queue.cpp)
namespace n0024e058 {
extern u32 D_0035edf4 asm("D_0035edf4");
extern u8  ttpt_pos_table0 asm("ttpt_pos_table0");
extern u8  ttpt_pos_table1 asm("ttpt_pos_table1");
// Returns one of two position tables of the small pause menu, picked by a mode flag.
/*TARGET 0024e058*/
u32 ttpt_get_pos_table() asm("_Z18ttpt_get_pos_tablev");
u32 ttpt_get_pos_table() {
    if (D_0035edf4 == 0) {
        return (u32)&ttpt_pos_table0;
    }
    return (u32)&ttpt_pos_table1;
}
}  // namespace n0024e058

// 0024e080 (was src/anon/batch_w78.cpp)
namespace n0024e080 {
s32 func_00276c18(void) asm("func_00276c18");
u8* func_001d56c8(u8) asm("func_001d56c8");
extern u32 D_0035edf4 asm("D_0035edf4");
extern s32 ttpt_item_count0 asm("ttpt_item_count0");
extern s32 ttpt_item_count1 asm("ttpt_item_count1");
extern u8 D_003722e0[] asm("D_003722e0");
extern u8 D_003722e8[] asm("D_003722e8");
// Returns 1 when func_00276c18 returns nonzero or any minigame in the current list has score 2 or
// more, else 0.
/*TARGET 0024e080*/
s32 ttpt_any_minigame_cleared(void) asm("ttpt_any_minigame_cleared");
s32 ttpt_any_minigame_cleared(void) {
    if (func_00276c18()) return 1;
    s32 any = 0;
    s32 n;
    if (!D_0035edf4) n = ttpt_item_count0;
    else n = ttpt_item_count1;
    for (s32 i = 0; i < n; i++) {
        u8* e;
        if (!D_0035edf4) e = func_001d56c8(D_003722e0[i]);
        else e = func_001d56c8(D_003722e8[i]);
        if (*e >= 2) { any = 1; break; }
    }
    return any;
}
}  // namespace n0024e080

// 0024e158 (was src/anon/batch_w88.cpp)
namespace n0024e158 {
s32 func_001a6d08(u32) asm("func_001a6d08");
void func_0028d980(u32, u32, u32, u32, u32, u32, u32, s32, u32) asm("func_0028d980");
void func_00139620(u32) asm("func_00139620");
void func_001395f8(u32) asm("func_001395f8");
void memset(u32, u32, u32) asm("memset");
void Tz__TTPT__UpdateScore(void) asm("Tz__TTPT__UpdateScore");
extern u32 ttpt_layout asm("ttpt_layout");
extern u32 ttpt_score_msg asm("ttpt_score_msg");
extern u32 D_0035edf8 asm("D_0035edf8");
static inline void Or8(u8* o) { *(u32*)&((YiSequence*)o)->flags.w |= 8; }
// Creates the score cursor of the Twilight Town menu once its unlock flag is set.
/*TARGET 0024e158*/
void ttpt_create_score_cursor(void) asm("ttpt_create_score_cursor");
void ttpt_create_score_cursor(void) {
    if (!func_001a6d08(7)) return;
    func_0028d980(ttpt_score_msg, 30011, 0, 0, ttpt_layout, 39, 41, -1, 0);
    func_00139620(ttpt_score_msg);
    func_001395f8(ttpt_score_msg);
    *(u32*)&((DkSpriteMessage*)ttpt_score_msg)->align_type = 2;
    *(u8*)&((DkSprite*)ttpt_score_msg)->field_195 = 1;
    Or8((u8*)&((DkSprite*)ttpt_score_msg)->seq);
    memset(D_0035edf8, 0, 32);
    *(u32*)&((DkSpriteMessage*)ttpt_score_msg)->text = D_0035edf8;
    Tz__TTPT__UpdateScore();
}
}  // namespace n0024e158

// 0024e228 (was src/anon/batch_wcx2.cpp)
namespace n0024e228 {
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
// 0x0024aef0: definition moved into src/anon/unit_00249ef0.cpp

struct It70 { u8 type; u8 pad[3]; u32 v; };
extern u8* ttpt_score_msg asm("ttpt_score_msg");
extern char* D_0035edf8 asm("D_0035edf8");
extern u32 ttpt_top_sel asm("ttpt_top_sel");
extern s32 D_0035edf4 asm("D_0035edf4");
extern u8 D_003722e0[] asm("D_003722e0");
extern u8 D_003722e8[] asm("D_003722e8");
extern char str_time_mmssff_fmt[] asm("str_time_mmssff_fmt");
extern char str_d_ttpt_score[] asm("str_d_ttpt_score");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void memset(void*, s32, s32) asm("memset");
s32 func_002891e8(u32) asm("func_002891e8");
It70* func_001d56c8(u8) asm("func_001d56c8");
u32 YS__MESSAGE__Get__94859(s32) asm("YS__MESSAGE__Get");
s32 func_00192c40(u32, char*) asm("func_00192c40");
void dk__Clock__vCountToHMSMS(u32, s32*, s32*, s32*, s32*) asm("dk__Clock__vCountToHMSMS");
char* YS__MESSAGE__Sprintf(char*, const char*, ...) asm("YS__MESSAGE__Sprintf");
s32 func_00192b30(char*) asm("func_00192b30");
void func_00192c90(u32, char*) asm("func_00192c90");
// Updates the TTPT pause screen score text (times and counts) from the minigame records.
/*TARGET 0024e228*/
void Tz__TTPT__UpdateScore(void) asm("Tz__TTPT__UpdateScore");
void Tz__TTPT__UpdateScore(void)
{
    if (!dk_obj2d_is_registered(ttpt_score_msg)) return;
    memset(D_0035edf8, 0, 32);
    char* buf = D_0035edf8;
    s32 n;
    s32 i = func_002891e8(ttpt_top_sel);
    It70* it = func_001d56c8((!D_0035edf4 ? D_003722e0 : D_003722e8)[i]);
    if (it->type == 4) {
        n = func_00192c40(YS__MESSAGE__Get__94859(0xcb99), buf);
        s32 a, b, c, d;
        dk__Clock__vCountToHMSMS(it->v, &a, &b, &c, &d);
        YS__MESSAGE__Sprintf(buf + n, str_time_mmssff_fmt, b, c, d);
    } else if (it->type == 3) {
        n = func_00192b30(YS__MESSAGE__Sprintf(buf, str_d_ttpt_score, it->v));
        u32 msg = YS__MESSAGE__Get__94859(0xcb98);
        func_00192c90(msg, buf + n);
    } else if (it->type == 6) {
        n = func_00192b30(YS__MESSAGE__Sprintf(buf, str_d_ttpt_score, it->v));
        u32 msg = YS__MESSAGE__Get__94859(0xcc90);
        func_00192c90(msg, buf + n);
    } else {
        func_00192c90(YS__MESSAGE__Get__94859(0xcb9b), buf);
    }
}
}  // namespace n0024e228

// 0024e3a8 (was src/anon/batch_wcx2.cpp)
namespace n0024e3a8 {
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
// 0x002491d0: definition moved into src/anon/unit_00247ff0.cpp

extern s8 ttpt_new_mark_bits asm("ttpt_new_mark_bits");
extern u8* ttpt_new_marks asm("ttpt_new_marks");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern u32 ttpt_top_sel asm("ttpt_top_sel");
extern u32 ttpt_layout asm("ttpt_layout");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_0028afa8(u32) asm("func_0028afa8");
u8* func_002891b8(u32, s32) asm("func_002891b8");
void func_0028d8c0__59439(u8*, s32, s32, s32, u32, s32, s32, s32) asm("func_0028d8c0");
void func_0028dcc0__59439(u8*, u8*) asm("func_0028dcc0");
void func_00139648(u8*) asm("func_00139648");
u32 func_0023aa18(u8*) asm("func_0023aa18");
u32 func_0023aa38(u8*) asm("func_0023aa38");
void func_00138c68(u8*, u32, u32) asm("func_00138c68");
void ttpt_mark_current_seen(void) asm("ttpt_mark_current_seen");
// TTPT pause menu "new" marks: for each top menu entry whose bit is set in the new-item
// mask, creates a mark sprite (sequence 38) attached to the entry, then marks the
// current page as seen. Skipped if already made or nothing is new.
/*TARGET 0024e3a8*/
void Tz__TTPT__CreateNewMark(void) asm("Tz__TTPT__CreateNewMark");
void Tz__TTPT__CreateNewMark(void)
{
    if (!ttpt_new_mark_bits) return;
    if (dk_obj2d_is_registered(ttpt_new_marks)) return;
    s32 id = tz_menu_priority + 1;
    s32 n = func_0028afa8(ttpt_top_sel);
    for (s32 i = 0; i < n; i++) {
        u8* o = func_002891b8(ttpt_top_sel, i);
        u8* a = o + 24;
        if ((u8)((ttpt_new_mark_bits >> i) & 1)) {
            func_0028d8c0__59439(ttpt_new_marks + i * 408, id, 0, 0, ttpt_layout, 38, -1, 0);
            func_0028dcc0__59439(ttpt_new_marks + i * 408, o);
            func_00139648(ttpt_new_marks + i * 408);
            u32 x = func_0023aa18(a);
            func_00138c68(ttpt_new_marks + i * 408, x, func_0023aa38(a));
        }
    }
    ttpt_mark_current_seen();
}
}  // namespace n0024e3a8

// 0024e530 (was src/anon/batch_w54.cpp)
namespace n0024e530 {
// 0x00232510: definition moved into src/anon/unit_00231500.cpp

s32 ttpt_get_item_count(void) asm("ttpt_get_item_count");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
struct Obj408 {
    void** vtbl;
    u8 pad[404];
};
extern Obj408* ttpt_new_marks asm("ttpt_new_marks");
// TTPT menu: closes all "new" mark sprites.
/*TARGET 0024e530*/
void ttpt_leave_new_marks(void) asm("ttpt_leave_new_marks");
void ttpt_leave_new_marks(void) {
    s32 i;
    for (i = 0; i < ttpt_get_item_count(); i++) {
        if (dk_obj2d_is_registered(&ttpt_new_marks[i])) {
            Obj408* o = (Obj408*)((u8*)(i * 408) + (u32)ttpt_new_marks);
            ((void (*)(Obj408*))o->vtbl[5])(o);
        }
    }
}
}  // namespace n0024e530

// 0024e5b0 (was src/anon/batch_wcx2.cpp)
namespace n0024e5b0 {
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
void ttpt_mark_current_seen(void) asm("ttpt_mark_current_seen");
// 0028fe38: moved to src/anon/unit_0028f1e0.cpp
// ---- 0024e5b0
extern u32 ttpt_top_sel asm("ttpt_top_sel");
extern s8 ttpt_new_mark_bits asm("ttpt_new_mark_bits");
extern u8* ttpt_new_marks asm("ttpt_new_marks");
extern s32 D_0035edf4 asm("D_0035edf4");
s32 func_002891e8(u32) asm("func_002891e8");
s32 func_00139d78_e5b0(u8*) asm("dk_obj2d_is_registered");
void func_00138c10_e5b0(u8*, u32) asm("func_00138c10");
void Tz__SubMenu__SetNew(u32, s32) asm("Tz__SubMenu__SetNew");
// TTPT menu: marks the selected entry as seen, changes its "new" mark animation and
// clears the sub menu's new flag.
/*TARGET 0024e5b0*/
void ttpt_mark_current_seen() asm("ttpt_mark_current_seen");
void ttpt_mark_current_seen() {
    s32 i = func_002891e8(ttpt_top_sel);
    if (!((ttpt_new_mark_bits >> i) & 1)) return;
    if (func_00139d78_e5b0(ttpt_new_marks + i * 408)) {
        u8* a = ttpt_new_marks + i * 408;
        if (((DkSprite*)a)->anim != 37) func_00138c10_e5b0(a, 37);
    }
    Tz__SubMenu__SetNew(0, D_0035edf4 ? i + 3 : i);
}
}  // namespace n0024e5b0

// 0024e678 (was src/anon/batch_w80.cpp)
namespace n0024e678 {
// ---- unit 13 (good24e.cpp)
extern void* ttmy_sel asm("ttmy_sel");
extern s32 ttmy_layout asm("ttmy_layout");
extern s32 ttmy_lay_msg asm("ttmy_lay_msg");
extern s32 ttmy_help_cur_idx asm("ttmy_help_cur_idx");
extern s32 ttmy_sel_item asm("ttmy_sel_item");
extern s32 ttmy_cmark_items[5] asm("ttmy_cmark_items");
struct U13_SysInfo { u32 f0; u32 f4; };
void func_00287b18(u32, u32) asm("func_00287b18");
void* Tz__Select__Alloc(u32) asm("Tz__Select__Alloc");
void select_init_with_tables(void*, u32, u32) asm("select_init_with_tables");
void func_00288f48(void*, u32, u32, u32, u32) asm("func_00288f48");
void func_00287bd0(u32, u32) asm("func_00287bd0");
U13_SysInfo* func_00103eb0(void) asm("func_00103eb0");
void func_0024e7e8(void) asm("func_0024e7e8");
void TASK_MANAGER__create_thread(u32, u32, u32, void (*)(void), u32) asm("TASK_MANAGER__create_thread");
/*TARGET 0024e678*/
// 0x002a67a8: definition moved into src/anon/unit_002a5a90.cpp


void Tz__TTMY__Init(void) asm("Tz__TTMY__Init");
// 0x002a67a8: definition moved into src/anon/unit_002a5a90.cpp


void Tz__TTMY__Init(void) {
    void* o;
    s32 i;
    func_00287b18(5, 3);
    o = Tz__Select__Alloc(56);
    select_init_with_tables(o, 5, 1);
    ttmy_sel = o;
    func_00288f48(o, 64, 128, 0, 0);
    ttmy_layout = 0;
    ttmy_lay_msg = 0;
    ttmy_sel_item = 0;
    ttmy_help_cur_idx = -1;
    for (i = 0; i < 5; i++) ttmy_cmark_items[i] = 0;
    func_00287bd0(0, 0);
    TASK_MANAGER__create_thread(func_00103eb0()->f4, 0, 2000, func_0024e7e8, 4096);
}
}  // namespace n0024e678

// 0024e758 (was unwritten gap: TTMY globals cleanup)
namespace n0024e758 {
struct DV { void* a[4]; void (*del)(void*); };
struct DO { DV* vt; };
extern void* ttmy_sel asm("ttmy_sel");
extern DO* ttmy_layout asm("ttmy_layout");
extern DO* ttmy_lay_msg asm("ttmy_lay_msg");
void func_00288b00(void*) asm("func_00288b00");
void Tz__Select__Free(void*) asm("Tz__Select__Free");
// Frees the small pause menu's select cursor and its two layouts.
void func_0024e758(void) asm("func_0024e758");
void func_0024e758(void) {
    void* p;
    DO* o;
    if ((p = ttmy_sel) != 0) { func_00288b00(p); Tz__Select__Free(p); ttmy_sel = 0; }
    if ((o = ttmy_layout) != 0) { o->vt->del(o); ttmy_layout = 0; }
    if ((o = ttmy_lay_msg) != 0) { o->vt->del(o); ttmy_lay_msg = 0; }
}
}  // namespace n0024e758

