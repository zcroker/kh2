/*
 * System overview: Journal pages for the Ansem reports and the diagram (Tz::JmAnsem,
 *   Tz::JmDiagram).
 * What it does in the game: in Jiminy's Journal, lists the Ansem reports the player has found (all
 *   of them in debug mode), shows a report's text with scrolling and page turns, and marks new ones;
 *   the diagram page (character diagram) is set up and closed here.
 * Main functions: Tz__JmAnsem__CtrlInfo/GetHaveReport/UpdateTopList/MovePage/GetEnableCnt/
 *   UpdateNewMark, the select check callback; Tz__JmDiagram__Init/Exit/LeaveAll,
 *   JmDiagram_FadeOutAll, Tz__JmDic__LeaveDicSeq.
 * Globals: jm_ansem_work, jiminy_list_sel, jiminy_scroll_bar and the sprite message vtables.
 * Connections: the Journal character pages (unit_0029ba88.cpp) and the save flags for found
 *   reports.
 */
// Linked unit 0x0029f938-0x002a0908 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include <stddef.h>
#include <stdarg.h>
#include "../tozawa/jm_diagram.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../tozawa/layfile.hpp"
#include "../tozawa/file_address_layout.hpp"
#include "../tozawa/jm_treasure.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"

// 0029f938 (was src/anon/batch_wcx2.cpp)
// Table returned by func_00294000: header, entries of 8 bytes from 0x10.
struct JmReportTbl {
    u8 pad_0x0[8];
    s32 count;          // 0x08 number of entries
    u8 pad_0xc[4];
};
typedef char check_JmReportTbl_count[(offsetof(JmReportTbl, count) == 0x8) ? 1 : -1];
// 8-byte entry returned by obj4_entry_by_index.
struct JmReportEnt {
    u16 field_0;
    u16 id;             // 0x02
    u8 pad_0x4[4];
};
typedef char check_JmReportEnt_size[(sizeof(JmReportEnt) == 8) ? 1 : -1];
namespace n0029f938 {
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
// 0x002618d8: definition moved into src/anon/unit_0025f6b8.cpp

// --------------------
extern s32 D_0035f200_29f asm("jiminy_list_sel");
s32 func_00289380_x9795(s32) asm("select_update_input");
s32 func_00287cd0() asm("func_00287cd0");
s32 func_00287bc0() asm("func_00287bc0");
s32 Tz__Jiminy__isExistParent() asm("Tz__Jiminy__isExistParent");
s32 func_0028acc8_x9799(s32) asm("func_0028acc8");
s32 Tz__Jiminy__isExistSeqTbl() asm("Tz__Jiminy__isExistSeqTbl");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
void Tz__JmAnsem__LeaveAll() asm("Tz__JmAnsem__LeaveAll");
void func_00287c30() asm("func_00287c30");
void func_0028af18_x9804(s32, s32) asm("func_0028af18");
s32 func_00276358() asm("func_00276358");
void Tz__Jiminy__SetParentSeqNum(s32, s32) asm("Tz__Jiminy__SetParentSeqNum");
void func_00276690(s32) asm("func_00276690");
void func_002766b0(s32) asm("func_002766b0");
void func_0028b1e8(s32, s32) asm("func_0028b1e8");
void Tz__JmAnsem__SetupTop() asm("Tz__JmAnsem__SetupTop");
void Tz__JmAnsem__SetupInfo() asm("Tz__JmAnsem__SetupInfo");
s32 func_00289310_x9812(s32) asm("func_00289310");
s32 state_is_150() asm("state_is_150");
void Tz__Jiminy__SetLoopMainFrame() asm("Tz__Jiminy__SetLoopMainFrame");
void func_00287c90(s32) asm("func_00287c90");
void func_002a0518() asm("func_002a0518");
s32 func_00287df0_29f(s32, s32, s32, void (*)(), s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
void Tz__JmAnsem__MovePage(s32) asm("Tz__JmAnsem__MovePage");
void Tz__JmAnsem__FadeOutAll() asm("Tz__JmAnsem__FadeOutAll");
void func_00287c00(s32) asm("func_00287c00");
void func_00287cc0(s32) asm("func_00287cc0");
s32 func_002891e8_x9823(s32) asm("func_002891e8");
s32 func_0028b038_x9824(s32) asm("func_0028b038");
void func_002765e8(s32, s32, s32) asm("func_002765e8");
void func_00287da0() asm("func_00287da0");
void Tz__Jiminy__FadeOutHelp() asm("Tz__Jiminy__FadeOutHelp");
s32 func_00288040() asm("func_00288040");
void global_zero_4dwords() asm("global_zero_4dwords");
// Per-frame control of an Ansem report text page: scrolls the text and goes
// back to the report list.
/*TARGET 0029f938*/
void Tz__JmAnsem__CtrlInfo() asm("Tz__JmAnsem__CtrlInfo");
void Tz__JmAnsem__CtrlInfo() {
    s32 r = func_00289380_x9795(D_0035f200_29f);
    s32 a = func_00287cd0();
    func_00287bc0();
    if (a == 2) {
        if (Tz__Jiminy__isExistParent() || func_0028acc8_x9799(D_0035f200_29f) || Tz__Jiminy__isExistSeqTbl()) {
            if (r != -1) {
                menu_pad_mask_add(0);
                Tz__JmAnsem__LeaveAll();
            }
            return;
        }
        Tz__JmAnsem__LeaveAll();
        func_00287c30();
        s32 s = func_00287bc0();
        func_0028af18_x9804(D_0035f200_29f, 115);
        Tz__Jiminy__SetParentSeqNum(func_00276358(), 0);
        func_00276690(0);
        func_002766b0(1);
        if (s == 24) {
            func_0028b1e8(D_0035f200_29f, 1);
            Tz__JmAnsem__SetupTop();
        } else if (s == 25) {
            Tz__JmAnsem__SetupInfo();
        }
        return;
    }
    if (r != -1 || func_00289310_x9812(D_0035f200_29f)) {
        if (!state_is_150()) {
            Tz__Jiminy__SetParentSeqNum(0, 2);
            Tz__Jiminy__SetLoopMainFrame();
        }
    }
    if (!a && state_is_150()) func_00287c90(1);
    if (!func_00242848(func_00287df0_29f(r, func_00289310_x9812(D_0035f200_29f), 1, func_002a0518, 1))) {
        switch (r) {
        case -4: {
            s32 s = func_00287bc0();
            s32 n = func_002891e8_x9823(D_0035f200_29f);
            func_002765e8(s, n, func_0028b038_x9824(D_0035f200_29f));
            func_00287da0();
            break;
        }
        case -9: case -8: case -7: case -6: case -5: case -3: case -1:
            break;
        case -11: case -10:
            Tz__JmAnsem__MovePage(r);
            Tz__JmAnsem__FadeOutAll();
            Tz__Jiminy__SetParentSeqNum(r != -10, 1);
            func_00287c00(25);
            func_00287cc0(2);
            break;
        case -2:
            Tz__JmAnsem__FadeOutAll();
            Tz__Jiminy__FadeOutHelp();
            Tz__Jiminy__SetParentSeqNum(1, 1);
            func_00287c00(24);
            func_00287cc0(2);
            break;
        }
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n0029f938
#undef QCOPY

// 0029fbf0 (was src/anon/batch_wcx2.cpp)
namespace n0029fbf0 {
// ---- 00295158
u8* func_00294000(u32) asm("func_00294000");
s32 func_00276c18() asm("func_00276c18");
// 0x00295158: definition moved into src/anon/unit_00292e60.cpp
// ---- 0029fbf0
s32 func_002943e8(u8*) asm("func_002943e8");
extern u8* jm_ansem_work asm("jm_ansem_work");
// Builds the list of Ansem reports the player has (all of them in debug mode) and stores
// the count.
/*TARGET 0029fbf0*/
void Tz__JmAnsem__GetHaveReport() asm("Tz__JmAnsem__GetHaveReport");
void Tz__JmAnsem__GetHaveReport() {
    s32 i = 0;
    s32 n = 0;
    u8* t = func_00294000(4);
    jm_ansem_work[0] = 0;
    u8* base = t + 16;
    for (; i < ((JmReportTbl*)t)->count; i++) {
        if (func_002943e8(base + i * 8) || func_00276c18()) {
            jm_ansem_work[n + 6] = i;
            n++;
        }
    }
    jm_ansem_work[0] = n;
}
}  // namespace n0029fbf0

// 0029fcb0 (was src/anon/batch_w3840_mam.cpp)
namespace n0029fcb0 {
struct E { u8 b[64]; };
struct W { u8 pad[0x110a0]; E e[10]; };
struct L { s8 n; u8 pad[5]; s8 id[1]; };
W* func_002766d0(void) asm("func_002766d0");
s32 func_0028b038(s32) asm("func_0028b038");
void Tz__ScrollBar__SetPos(s32, s32) asm("Tz__ScrollBar__SetPos");
void memset(void*, s32, s32) asm("memset");
s32 func_002892f8(s32) asm("func_002892f8");
void func_00138c10(u8*, s32) asm("func_00138c10");
u8* obj4_entry_by_index(s32) asm("obj4_entry_by_index");
s32 func_002943e8(u8*) asm("func_002943e8");
s32 YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
void func_00192c90(s32, E*) asm("func_00192c90");
void Tz__MenuUtil__MakeQuestionStr(s32, E*, s32) asm("Tz__MenuUtil__MakeQuestionStr");
u8* func_002891b8(s32, s32) asm("func_002891b8");
s32 Tz__JmNewInfo__isAnsemNew(s32) asm("Tz__JmNewInfo__isAnsemNew");
s32 Tz__JmNewInfo__isAnsemHist(s32) asm("Tz__JmNewInfo__isAnsemHist");
extern s32 jiminy_list_sel asm("jiminy_list_sel");
extern s32 jiminy_scroll_bar asm("jiminy_scroll_bar");
extern L* jm_ansem_work asm("jm_ansem_work");
extern s32 D_00374b1c asm("D_00374b1c");
extern s32 D_00374b20 asm("D_00374b20");
/*TARGET 0029fcb0*/
// Rebuilds the menu entry list from jm_ansem_work (up to 10 entries) and their highlight colours.
void Tz__JmAnsem__UpdateTopList(void) asm("Tz__JmAnsem__UpdateTopList");
// Rebuilds the menu entry list from jm_ansem_work (up to 10 entries) and their highlight colours.
void Tz__JmAnsem__UpdateTopList(void) {
    W* w = func_002766d0();
    s32 m = func_0028b038(jiminy_list_sel);
    Tz__ScrollBar__SetPos(jiminy_scroll_bar, m);
    memset(w->e, 0, 640);
    s32 cnt = func_002892f8(jiminy_list_sel);
    s32 i;
    for (i = 0; i < cnt; i++) {
        func_00138c10((u8*)w + 0xa998 + i * 0x198, 2);
    }
    s32 n = 0;
    cnt = jm_ansem_work->n;
    s32 k = 0;
    i = 0;
    for (; i < cnt && n < 10; i++) {
        if (i < m) continue;
        u16 id = ((JmReportEnt*)obj4_entry_by_index(jm_ansem_work->id[i]))->id;
        s32 f = func_002943e8(obj4_entry_by_index(jm_ansem_work->id[i]));
        if (f) {
            func_00192c90(YS__MESSAGE__Get(id), &w->e[n]);
        } else {
            Tz__MenuUtil__MakeQuestionStr(id, &w->e[n], 64);
        }
        *(E**)(func_002891b8(jiminy_list_sel, n) + 0x198) = &w->e[n]; n++;
        if (f && Tz__JmNewInfo__isAnsemNew(jm_ansem_work->id[i])) {
            func_00138c10((u8*)w + 0xa998 + k * 0x198, Tz__JmNewInfo__isAnsemHist(jm_ansem_work->id[i]) ? D_00374b20 : D_00374b1c);
        }
        k++;
    }
}
}  // namespace n0029fcb0

// 0029fee8 (was src/anon/batch_w1605.cpp)
namespace n0029fee8 {
// 0x0026e638: definition moved into src/anon/unit_0026c450.cpp
// ---- 0029fee8
struct List29f {
    s8 count;
    u8 pad[5];
    s8 items[1];
};
s32 func_00276620(s32) asm("func_00276620");
s32 func_00276638(s32) asm("func_00276638");
s32 obj4_entry_by_index(s32) asm("obj4_entry_by_index");
s32 func_002943e8(s32) asm("func_002943e8");
extern List29f* jm_ansem_work asm("jm_ansem_work");
void func_002765e8(s32, s32, s32) asm("func_002765e8");
void Tz__JmAnsem__UpdateNewMark(void) asm("Tz__JmAnsem__UpdateNewMark");
// Turns the page in the Journal Ansem reports by `dir` (forward or back) and updates the
// new marks.
/*TARGET 0029fee8*/
void Tz__JmAnsem__MovePage(s32 dir) asm("Tz__JmAnsem__MovePage");
void Tz__JmAnsem__MovePage(s32 dir)
{
    s32 top = func_00276620(24);
    s32 cur = func_00276638(24);
    s32 i;

    if (dir == -10) {
        for (i = cur + 1; i < jm_ansem_work->count; i++) {
            if (func_002943e8(obj4_entry_by_index(jm_ansem_work->items[i]))) break;
        }
        if (i >= jm_ansem_work->count) {
            for (i = 0; i < cur; i++) {
                if (func_002943e8(obj4_entry_by_index(jm_ansem_work->items[i]))) break;
            }
        }
        if (i < jm_ansem_work->count) {
            cur = i;
        } else {
            cur = 0;
            top = 0;
        }
    } else {
        for (i = cur - 1; i >= 0; i++)  /* sic: original counts up here */ {
            if (func_002943e8(obj4_entry_by_index(jm_ansem_work->items[i]))) break;
        }
        if (i < 0) {
            for (i = jm_ansem_work->count - 1; i > cur; i--) {
                if (func_002943e8(obj4_entry_by_index(jm_ansem_work->items[i]))) break;
            }
        }
        cur = i;
        if (i < 0) {
            cur = jm_ansem_work->count - 1;
            top = jm_ansem_work->count - 11;
        }
    }
    if (cur - top >= 10) {
        top += cur - top - 9;
    } else if (cur - top < 0) {
        top += cur - top;
    }
    func_002765e8(24, cur - top, top);
    Tz__JmAnsem__UpdateNewMark();
}
}  // namespace n0029fee8

// 002a00f0 (was src/anon/batch_w47.cpp)
namespace n002a00f0 {
// 0x00292eb0: definition moved into src/anon/unit_00292e60.cpp

extern s8* jm_ansem_work asm("jm_ansem_work");
s32 obj4_entry_by_index(s32) asm("obj4_entry_by_index");
// obj4_entry_by_index
s32 func_002943e8(s32) asm("func_002943e8");
// Counts the Ansem Report entries that are unlocked.
/*TARGET 002a00f0*/
s32 Tz__JmAnsem__GetEnableCnt(void) asm("Tz__JmAnsem__GetEnableCnt");
s32 Tz__JmAnsem__GetEnableCnt(void) {
    s32 n = 0;
    for (s32 i = 0; i < jm_ansem_work[0]; i++) {
        if (func_002943e8(obj4_entry_by_index(jm_ansem_work[i + 6]))) n++;
    }
    return n;
}
}  // namespace n002a00f0

// 002a0168 (was src/anon/batch_w48.cpp)
namespace n002a0168 {
// 0x002953c8: definition moved into src/anon/unit_00292e60.cpp

void Tz__JmAnsem__UpdateTopList(void*) asm("Tz__JmAnsem__UpdateTopList");
void Tz__JmAnsem__UpdateNewMark(void) asm("Tz__JmAnsem__UpdateNewMark");
s32 func_0028b038(void*) asm("func_0028b038");
void Tz__ScrollBar__SetPos(void*, s32) asm("Tz__ScrollBar__SetPos");
extern void* jiminy_list_sel asm("jiminy_list_sel");
extern void* jiminy_scroll_bar asm("jiminy_scroll_bar");
// Journal Ansem report page update: refreshes the top list and new marks, or moves the
// scroll bar.
/*TARGET 002a0168*/
void Tz__JmAnsem__DrawUpdate(void* o, s32 msg) asm("Tz__JmAnsem__DrawUpdate");
void Tz__JmAnsem__DrawUpdate(void* o, s32 msg) {
    switch (msg) {
    case 24:
        Tz__JmAnsem__UpdateTopList(o);
        Tz__JmAnsem__UpdateNewMark();
        break;
    case 25:
        Tz__ScrollBar__SetPos(jiminy_scroll_bar, func_0028b038(jiminy_list_sel));
        break;
    }
}
}  // namespace n002a0168

// 002a01c8 (was src/anon/batch_w18.cpp)
namespace n002a01c8 {
// 0x0029e3a0: definition moved into src/anon/unit_0029d008.cpp

u8* func_00294000(u32) asm("func_00294000");
/*TARGET 002a01c8*/
u8* obj4_entry_by_index(s32 i) asm("obj4_entry_by_index");
u8* obj4_entry_by_index(s32 i) {  // obj4_entry_by_index
    u8* b = func_00294000(4) + 16;
    return b + i * 8;
}
}  // namespace n002a01c8

// 002a0200 (was src/anon/batch_w1600.cpp)
namespace n002a0200 {
u8 *func_002766d0(void) asm("func_002766d0");
s32 func_0028b040(s32) asm("func_0028b040");
extern s32 jiminy_list_sel asm("jiminy_list_sel");
extern u8 *D_0035f224 asm("D_0035f224");
extern u8 *jm_ansem_work asm("jm_ansem_work");
void scis_set_rect(u8 *, s16, s16, u16, u16) asm("scis_set_rect");
void gif_send_2qw(u8 *) asm("gif_send_2qw");
s32 func_0023aa58(u8 *) asm("func_0023aa58");
s32 func_0023aa78(u8 *) asm("func_0023aa78");
u8 *func_001aae68(s32) asm("func_001aae68");
s32 YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
void YS__MESSAGEDRAW__MESSAGEDRAW(void *, s32, s32, s32, s32) asm("YS__MESSAGEDRAW__MESSAGEDRAW");
void YS__MESSAGEDRAW__set_line_space(void *, s32) asm("YS__MESSAGEDRAW__set_line_space");
void YS__MESSAGEDRAW__draw(void *, s32, s32, s32) asm("YS__MESSAGEDRAW__draw");
// Draws the text of an Ansem report page in the Journal inside a clipping rectangle at
// (`a0`, `a1`, `a2`).
/*TARGET 002a0200*/
void Tz__JmAnsem__DrawMess(s32 a0, s32 a1, s32 a2) asm("Tz__JmAnsem__DrawMess");
void Tz__JmAnsem__DrawMess(s32 a0, s32 a1, s32 a2)
{
  u8 buf[96];
  s32 h = 15;
  u8 *p = func_002766d0() + 24;
  s32 w = func_0028b040(jiminy_list_sel);
  u16 x2 = 512 - a0;
  s32 *new_var;
  s32 n;
  s32 m;
  s32 y;
  u8 *q;
  scis_set_rect(D_0035f224 + 32, a0, a1, x2, (*((s8 *) (jm_ansem_work + 2))) * 9);
  gif_send_2qw(D_0035f224 + 32);
  n = func_0023aa58(p);
  m = func_0023aa78(p);
  if (n)
  {
    h = n;
  }
  w = w * m;
  y = m;
  a1 -= w;
  q = func_001aae68(3);
  y = (y - h) - (*((s32 *) (q + 20)));
  y = (y < 0) ? 0 : y;
  YS__MESSAGEDRAW__MESSAGEDRAW(buf, 3, YS__MESSAGE__Get(*((u16 *) (jm_ansem_work + 4))), h, 0);
  new_var = &a1;
  YS__MESSAGEDRAW__set_line_space(buf, y);
  YS__MESSAGEDRAW__draw(buf, a0, *new_var, a2);
  gif_send_2qw(D_0035f224);
}
}  // namespace n002a0200

// 002a0360 (was src/anon/batch_w19.cpp)
namespace n002a0360 {
// clear_global_flag_return_m1
s32 func_00276c18(void) asm("func_00276c18");
extern s8* jm_ansem_work asm("jm_ansem_work");
/*TARGET 002a0360*/
// 0x00287d68: definition moved into src/anon/unit_00286d28.cpp

s32 Tz__JmAnsem__isEnableAnsemReport(void) asm("Tz__JmAnsem__isEnableAnsemReport");
// 0x00287d68: definition moved into src/anon/unit_00286d28.cpp

s32 Tz__JmAnsem__isEnableAnsemReport(void) {
    s8 c = *jm_ansem_work;
    if (func_00276c18()) return 1;
    return c != 0;
}
}  // namespace n002a0360

// 002a03a0 (was src/anon/batch_w17.cpp)
namespace n002a03a0 {
// 0x0029e2f8: definition moved into src/anon/unit_0029d008.cpp

u32 func_00287bc0(void) asm("func_00287bc0");
void func_00276c50(u32, u32) asm("func_00276c50");
/*TARGET 002a03a0*/
void select_id_by_state_b(void) asm("select_id_by_state_b");
void select_id_by_state_b(void) {
    func_00276c50(func_00287bc0() == 24 ? 18668 : 18669, 0);
}
}  // namespace n002a03a0

// 002a03d0 (was src/anon/batch_w3724_g.cpp)
namespace n002a03d0 {
extern s32 jiminy_list_sel asm("jiminy_list_sel");
extern s8 *jm_ansem_work asm("jm_ansem_work");
struct Sram { u8 pad[316]; u32 bits[8]; };
struct Ent { u8 pad[408]; };
struct Seq { u8 pad[0xa998]; Ent e[4]; };
Sram *func_002a9d68(void) asm("func_002a9d68");
Seq *func_002766d0(void) asm("func_002766d0");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 func_0028b040(s32) asm("func_0028b040");
s32 func_00276638(s32) asm("func_00276638");
s32 obj4_entry_by_index(s32) asm("obj4_entry_by_index");
s32 func_002943e8(s32) asm("func_002943e8");
void Tz__JmNewInfo__SetAnsemFlg(s32) asm("Tz__JmNewInfo__SetAnsemFlg");
s32 func_002891e8(s32) asm("func_002891e8");
s32 dk_obj2d_is_registered(Ent *) asm("dk_obj2d_is_registered");
void func_00138c10(Ent *, s32) asm("func_00138c10");
/*TARGET 002a03d0*/
void Tz__JmAnsem__UpdateNewMark(void) asm("Tz__JmAnsem__UpdateNewMark");
// idx is one variable for the list index and for the dk_obj2d_is_registered result.
// Its last use overlaps p (s0), so idx gets s1 and the jm_ansem_work %hi gets s0.
void Tz__JmAnsem__UpdateNewMark(void)
{
  s32 idx;
  Sram *a = func_002a9d68();
  Seq *b = func_002766d0();
  s32 c = func_00287bc0();
  if (c == 24) idx = func_0028b040(jiminy_list_sel);
  else idx = func_00276638(24);
  if (!func_002943e8(obj4_entry_by_index(jm_ansem_work[idx + 6]))) return;
  s32 k = jm_ansem_work[idx + 6];
  u32* q = &a->bits[(u32)k >> 5]; if (*q & (1 << (k & 31))) return;
  Tz__JmNewInfo__SetAnsemFlg(k);
  if (c != 24) return;
  s32 m = 408;
  m = func_002891e8(jiminy_list_sel) * m;
  Ent *p = (Ent*)((u8*)b + m + 0xa998);
  idx = dk_obj2d_is_registered(p);
  if (idx) func_00138c10(p, 93);
}
}  // namespace n002a03d0

// 002a0518 (gap: diagram select-check callback)
namespace g002a0518 {
extern u8* jm_ansem_work asm("jm_ansem_work");
u32 func_00287bc0(void) asm("func_00287bc0");
void* obj4_entry_by_index(s32) asm("obj4_entry_by_index");
s32 func_002943e8(void*) asm("func_002943e8");
// Journal select check callback: negative ids are always allowed; in mode 24 entry `a0`
// is allowed if its Ansem report is owned; in mode 25 always; else not.
s32 cb(s32 a0) asm("D_002a0518");
s32 cb(s32 a0) {
    s32 r;
    u32 m;
    if (a0 < 0) return 1;
    m = func_00287bc0();
    if (m == 24) goto c24;
    r = 1;
    if (m != 25) goto zero;
done:
    return r;
c24:
    r = func_002943e8(obj4_entry_by_index(((s8*)jm_ansem_work)[a0 + 6])) != 0;
    goto done;
zero:
    r = 0;
    goto done;
}
}  // namespace g002a0518

// 002a0588 (was src/anon/perm_002a0588.cpp)
namespace n002a0588 {
typedef unsigned char u8;
typedef signed int s32;
extern u8 dk_sprite_message_vtable[] asm("dk_sprite_message_vtable");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern void *jm_diagram_work asm("jm_diagram_work");
extern void *jm_diagram_layout asm("jm_diagram_layout");
extern void *jm_diagram_layfile asm("jm_diagram_layfile");
extern u8 jm_diagram_file_requested asm("jm_diagram_file_requested");
extern u8 D_0035f5e1 asm("D_0035f5e1");
s32 func_00103570(void) asm("_ZN2Tz17LoadDataGetSystemEv");
void *func_001063c0(s32, s32) asm("_ZN2Tz13LoadDataAllocEjj");
void func_00239700(void *) asm("func_00239700");
void func_0031a838(void *) asm("_Z10ErrorRaisePv");
void func_0023f800(void *) asm("_ZN2Tz7LayFileC1Ev");
void memset(void *, s32, s32) asm("_Z6memsetjjjj");
// Initializes the Journal diagram page: allocates its work memory, clears it and sets up
// its layout and sequences.
/*TARGET 002a0588*/
void Tz__JmDiagram__Init(void) asm("Tz__JmDiagram__Init");
void Tz__JmDiagram__Init(void)
{
  u8 (*new_var)[];
  jm_diagram_work = func_001063c0(0x150, func_00103570());
  u8 *p = (u8 *) func_001063c0(0x67c, func_00103570());
  *((u8 **) p) = dk_sprite_vtable;
  *((s32 *) (p + 0xc)) = 0;
  new_var = &dk_obj2d_vtable;
  func_00239700(p + 0x18);
  *((u8 **) (p + 0x198)) = *new_var;
  func_0031a838(p + 0x1a4);
  *((u8 **) (p + 0x198)) = dk_sprite_vtable;
  func_00239700(p + 0x1b0);
  *((u8 **) (p + 0x330)) = dk_obj2d_vtable;
  func_0031a838(p + 0x33c);
  *((u8 **) (p + 0x330)) = dk_sprite_vtable;
  func_00239700(p + 0x348);
  u8 *c = p + 0x4c8;
  *((u8 **) (p + 0x4c8)) = dk_obj2d_vtable;
  func_0031a838(p + 0x4d4);
  *((u8 **) (p + 0x4c8)) = dk_sprite_vtable;
  func_00239700(p + 0x4e0);
  *((s32 *) (c + 0x198)) = 0;
  jm_diagram_layout = p;
  *((u8 **) c) = dk_sprite_message_vtable;
  void *q = func_001063c0(0x1c, func_00103570());
  func_0023f800(q);
  void *h = jm_diagram_work;
  jm_diagram_layfile = q;
  jm_diagram_file_requested = 0;
  D_0035f5e1 = 0;
  memset(h, 0, 0x150);
}
}  // namespace n002a0588

// 002a06b8 (was src/anon/batch_w1594.cpp)
namespace n002a06b8 {
struct V2a { u8 pad[4]; void (*f)(void*); };
// 0x002588e8: definition moved into src/anon/unit_002588e8.cpp

void func_00106420(void*) asm("func_00106420");
void dk__Sprite__dtor_2(u8*) asm("dk__Sprite__dtor_2");
void dk__Sprite__dtor(u8*) asm("dk__Sprite__dtor");
void func_00239870(u8*) asm("func_00239870");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable asm("dk_obj2d_vtable");
extern void* jm_diagram_work asm("jm_diagram_work");
extern u8* jm_diagram_layout asm("jm_diagram_layout");
extern V2a** jm_diagram_layfile asm("jm_diagram_layfile");
extern u8 jm_diagram_file_requested asm("jm_diagram_file_requested");
extern u8 D_0035f5e1 asm("D_0035f5e1");
/*TARGET 002a06b8*/
// Frees the three globals and clears two flags; the middle object's destructor is inlined.
void Tz__JmDiagram__Exit(void) asm("Tz__JmDiagram__Exit");
// Frees the three globals and clears two flags; the middle object's destructor is inlined.
void Tz__JmDiagram__Exit(void) {
    if (jm_diagram_work) {
        func_00106420(jm_diagram_work);
        jm_diagram_work = 0;
    }
    u8* p = jm_diagram_layout;
    if (p) {
        dk__Sprite__dtor_2(p + 1224);
        dk__Sprite__dtor(p + 816);
        dk__Sprite__dtor(p + 408);
        *(u32*)p = (u32)&dk_sprite_vtable;
        func_00239870(p + 24);
        *(u32*)p = (u32)&dk_obj2d_vtable;
        func_00106420(p);
        jm_diagram_layout = 0;
    }
    if (jm_diagram_layfile) {
        (*jm_diagram_layfile)->f(jm_diagram_layfile);
        jm_diagram_layfile = 0;
    }
    jm_diagram_file_requested = 0;
    D_0035f5e1 = 0;
}
}  // namespace n002a06b8

// 002a0780 (was src/tozawa/jm_diagram.cpp)
namespace Tz { // method 002a0780
extern u32 jm_diagram_layout asm("jm_diagram_layout");
u32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
void func_00139510(u32) asm("func_00139510");
u32 func_00287bc0() asm("func_00287bc0");
// Jiminy's Journal diagram: in the journal screen modes, fades out every registered part
// of the diagram layout.
/*TARGET 002a0780*/
void JmDiagram_FadeOutAll(void) asm("_ZN2Tz9JmDiagram10FadeOutAllEv");
void JmDiagram_FadeOutAll(void) {
    u32 mode = func_00287bc0();
    if (mode == 6 || mode == 12 || mode == 40) {
        u32* s0 = &jm_diagram_layout;
        if (dk_obj2d_is_registered(*s0 + 816) != 0) {
            func_00139510(*s0 + 816);
        }
    }
}
}  // Tz

// 002a07f0 (was src/anon/auto80_199_queue.cpp)
namespace n002a07f0 {
// Closes the Journal diagram screen and frees its file; also leaves the dictionary
// unless the next mode is 16.
/*TARGET 002a07f0*/
void Tz__JmDiagram__LeaveAll(u32 a0) asm("_Z23Tz__JmDiagram__LeaveAllj");
void Tz__JmDiagram__LeaveAll(u32 a0) {
    u32 s0 = a0;
    u32 mode = func_00287bc0();

    if (mode == 6 || mode == 12 || mode == 40) {
        jmdiagram_file_free();
        func_00274ac8();
        if (s0 != 16) {
            func_0028f7e8(0);
        }
        Tz__JmDic__LeaveDicSeq();
    }
}
}  // namespace n002a07f0

// 002a0860 (was src/anon/batch_wcx.cpp)
namespace n002a0860 {
// 0x00273180: definition moved into src/anon/unit_00271e08.cpp
extern u8* jm_diagram_layout asm("jm_diagram_layout");
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
void func_00139510(u8*) asm("func_00139510");
// Closes the Journal dictionary layout parts.
/*TARGET 002a0860*/
void Tz__JmDic__LeaveDicSeq(void) asm("Tz__JmDic__LeaveDicSeq");
void Tz__JmDic__LeaveDicSeq(void)
{
    if (!jm_diagram_layout) return;
    if (dk_obj2d_is_registered(jm_diagram_layout)) func_00139510(jm_diagram_layout);
    if (dk_obj2d_is_registered(jm_diagram_layout + 408)) func_00139510(jm_diagram_layout + 408);
    if (dk_obj2d_is_registered(jm_diagram_layout + 816)) func_00139510(jm_diagram_layout + 816);
    if (dk_obj2d_is_registered(jm_diagram_layout + 1224)) func_00139510(jm_diagram_layout + 1224);
}
}  // namespace n002a0860

