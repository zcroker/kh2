/*
 * System overview: Jiminy's Journal battle report page (Tz::JmBattle) and synthesis page
 * (Tz::JmSynthe).
 * What it does in the game: builds the list of battle records the player has unlocked, moves the
 * page and cursor, shows the info for the selected entry and fades the page out; sets up and
 * leaves the synthesis notes page.
 * Main functions: Tz::JmBattle (SetupTop, UpdateTopList, CtrlInfo, SetupInfo, DrawMess,
 * DrawUpdate, MovePage, SelCheck, GetEnableCnt/GetEnableLimit, isEnableBattleReport,
 * FadeOutAll), Tz::JmSynthe (Init, Setup, LeaveAll).
 * Connections: Tz::Jiminy main frame (unit_002748a0.cpp) and the other Journal pages.
 */
// Linked unit 0x002a5a90-0x002a6e50.
#include "../common/types.h"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../harata/libdk/sprite.hpp"
#include "unit_002a5a90_structs.hpp"

// 002a5a90 (was src/anon/batch_wcx2.cpp)
namespace n002a5a90 {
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
// 0x0027c700: definition moved into src/anon/unit_0027a6d8.cpp

// --------------------
extern s32 D_0035f200_2a5 asm("jiminy_list_sel");
s32 func_00289380_x10095(s32) asm("select_update_input");
s32 func_00287cd0() asm("func_00287cd0");
s32 func_00287bc0() asm("func_00287bc0");
s32 jiminy_battle_records_is_exist_stub() asm("jiminy_battle_records_is_exist_stub");
void func_002a67a8() asm("func_002a67a8");
void func_002a4df8() asm("func_002a4df8");
void Tz__JmBattle__SetupTop() asm("Tz__JmBattle__SetupTop");
void Tz__JmBattle__SetupInfo() asm("Tz__JmBattle__SetupInfo");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
void func_00287c30() asm("func_00287c30");
void func_0028af18_x10108(s32, s32) asm("func_0028af18");
s32 func_00276358() asm("func_00276358");
void Tz__Jiminy__SetParentSeqNum(s32, s32) asm("Tz__Jiminy__SetParentSeqNum");
void func_00276690(s32) asm("func_00276690");
void func_002766b0(s32) asm("func_002766b0");
void func_0028b1e8(s32, s32) asm("func_0028b1e8");
s32 func_00289310_x10116(s32) asm("func_00289310");
s32 state_is_150() asm("state_is_150");
void Tz__Jiminy__SetLoopMainFrame() asm("Tz__Jiminy__SetLoopMainFrame");
void func_00287c90(s32) asm("func_00287c90");
void Tz__JmBattle__SelCheck() asm("Tz__JmBattle__SelCheck");
s32 func_00287df0_2a5(s32, s32, s32, void (*)(), s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
void Tz__JmBattle__MovePage(s32) asm("Tz__JmBattle__MovePage");
void Tz__JmBattle__FadeOutAll() asm("Tz__JmBattle__FadeOutAll");
void func_00287c00(s32) asm("func_00287c00");
void func_00287cc0(s32) asm("func_00287cc0");
s32 func_002891e8_x10127(s32) asm("func_002891e8");
s32 func_0028b038_x10128(s32) asm("func_0028b038");
void func_002765e8(s32, s32, s32) asm("func_002765e8");
void func_00287da0() asm("func_00287da0");
void Tz__Jiminy__FadeOutHelp() asm("Tz__Jiminy__FadeOutHelp");
s32 func_00288040() asm("func_00288040");
void global_zero_4dwords() asm("global_zero_4dwords");
// Per-frame control of a Journal battle record page: waits for input and goes
// back to the list.
/*TARGET 002a5a90*/
void Tz__JmBattle__CtrlInfo() asm("Tz__JmBattle__CtrlInfo");
void Tz__JmBattle__CtrlInfo() {
    s32 r = func_00289380_x10095(D_0035f200_2a5);
    s32 a = func_00287cd0();
    func_00287bc0();
    if (a == 2) {
        if (jiminy_battle_records_is_exist_stub()) {
            if (r != -1) {
                menu_pad_mask_add(0);
                func_002a67a8();
            }
            return;
        }
        func_002a4df8();
        func_00287c30();
        s32 s = func_00287bc0();
        func_0028af18_x10108(D_0035f200_2a5, 115);
        Tz__Jiminy__SetParentSeqNum(func_00276358(), 0);
        func_00276690(0);
        func_002766b0(1);
        if (s == 37) {
            func_0028b1e8(D_0035f200_2a5, 1);
            Tz__JmBattle__SetupTop();
        } else if (s == 38) {
            Tz__JmBattle__SetupInfo();
        }
        return;
    }
    if (r != -1 || func_00289310_x10116(D_0035f200_2a5)) {
        if (!state_is_150()) {
            Tz__Jiminy__SetParentSeqNum(0, 2);
            Tz__Jiminy__SetLoopMainFrame();
        }
    }
    if (!a && state_is_150()) func_00287c90(1);
    if (!func_00242848(func_00287df0_2a5(r, func_00289310_x10116(D_0035f200_2a5), 1, Tz__JmBattle__SelCheck, 1))) {
        switch (r) {
        case -4: {
            s32 s = func_00287bc0();
            s32 n = func_002891e8_x10127(D_0035f200_2a5);
            func_002765e8(s, n, func_0028b038_x10128(D_0035f200_2a5));
            func_00287da0();
            break;
        }
        case -9: case -8: case -7: case -6: case -5: case -3: case -1:
            break;
        case -11: case -10:
            Tz__JmBattle__MovePage(r);
            Tz__JmBattle__FadeOutAll();
            Tz__Jiminy__SetParentSeqNum(r != -10, 1);
            func_00287c00(38);
            func_00287cc0(2);
            break;
        case -2:
            Tz__JmBattle__FadeOutAll();
            Tz__Jiminy__FadeOutHelp();
            Tz__Jiminy__SetParentSeqNum(1, 1);
            func_00287c00(37);
            func_00287cc0(2);
            break;
        }
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n002a5a90

// 002a5d30 (was src/anon/batch_wcx2.cpp)
namespace n002a5d30 {
// ---- 00295158
u8* func_00294000(u32) asm("func_00294000");
s32 func_00276c18() asm("func_00276c18");
// 0x0029fbf0: definition moved into src/anon/unit_0029f938.cpp
// ---- 002a5d30
s32 func_002944d0(u8*) asm("func_002944d0");
extern u8* jm_battle_work asm("jm_battle_work");
// Builds the list of Journal battle record entries that are unlocked (every entry when
// func_00276c18 returns nonzero).
/*TARGET 002a5d30*/
void Tz__JmBattle__GetEnableLimit() asm("Tz__JmBattle__GetEnableLimit");
void Tz__JmBattle__GetEnableLimit() {
    s32 i = 0;
    s32 n = 0;
    u8* t = func_00294000(6);
    jm_battle_work[0] = 0;
    u8* base = t + 16;
    for (; i < ((JmEntryTable*)t)->count; i++) {
        if (func_002944d0(base + i * 8) || func_00276c18()) {
            jm_battle_work[n + 6] = i;
            n++;
        }
    }
    jm_battle_work[0] = n;
}
}  // namespace n002a5d30

// 002a5df0 (was src/anon/batch_w2408.cpp)
namespace n002a5df0 {
void func_00138c10(u8*, s32) asm("func_00138c10");
s32 YS__MESSAGE__Sprintf(u8*, u32*, ...) asm("YS__MESSAGE__Sprintf");
// 0x0027b248: definition moved into src/anon/unit_0027a6d8.cpp

struct W2408Name { u8 c[16]; };
struct W2408Rec { u16 h0; u16 h2; };
u8* func_002766d0(void) asm("func_002766d0");
s32 func_0028b038(s32) asm("func_0028b038");
void Tz__ScrollBar__SetPos(s32, s32) asm("Tz__ScrollBar__SetPos");
void memset(u8*, s32, s32) asm("memset");
W2408Rec* jmbattle_get_entry(s32) asm("jmbattle_get_entry");
s32 func_002944d0(W2408Rec*) asm("func_002944d0");
s32 func_001d44d8(u16) asm("func_001d44d8");
s32 func_001d4550(s32) asm("func_001d4550");
s32 YS__MESSAGE__Get(u16) asm("YS__MESSAGE__Get");
void func_00192c90(s32, u8*) asm("func_00192c90");
void Tz__MenuUtil__MakeQuestionStr(u16, u8*, s32) asm("Tz__MenuUtil__MakeQuestionStr");
u8* func_002891b8(s32, s32) asm("func_002891b8");
s32 func_00192b30(s32) asm("func_00192b30");
s32 Tz__JmNewInfo__isBattleNew(s32) asm("Tz__JmNewInfo__isBattleNew");
s32 Tz__JmNewInfo__isBattleHist(s32) asm("Tz__JmNewInfo__isBattleHist");
extern s32 jiminy_list_sel asm("jiminy_list_sel");
extern s32 jiminy_scroll_bar asm("jiminy_scroll_bar");
extern u8* jm_battle_work asm("jm_battle_work");
extern u32 D_00374ba8 asm("D_00374ba8");
extern s32 jm_battle_mark_seq_new asm("jm_battle_mark_seq_new");
extern s32 jm_battle_mark_seq_hist asm("jm_battle_mark_seq_hist");
// Refreshes the top list of the Journal battle report page: fills each row's text and
// values from the battle records and moves the scroll bar.
/*TARGET 002a5df0*/
void Tz__JmBattle__UpdateTopList(void) asm("Tz__JmBattle__UpdateTopList");
void Tz__JmBattle__UpdateTopList(void) {
    s32 n = 10;
    u8* w = func_002766d0();
    s32 start = func_0028b038(jiminy_list_sel);
    Tz__ScrollBar__SetPos(jiminy_scroll_bar, start);
    memset(jm_battle_work + 0x1f, 0, 160);
    memset(w + 0x110a0, 0, 640);
    s32 c = *(s8*)jm_battle_work;
    if (c < 10) n = c;
    for (s32 j = 0; j < n; j++) func_00138c10(w + j * 408 + 0xa998, 2);
    s32 k = 0;
    s32 i = 0;
    n = *(s8*)jm_battle_work;
    if (n > 0) do {
        if (i < start) continue;
        W2408Rec* r = jmbattle_get_entry(((s8*)jm_battle_work)[i + 6]);
        s32 ok = func_002944d0(r);
        u16 id = r->h2;
        s32 v;
        if (ok) {
            v = func_001d4550(func_001d44d8(r->h0));
            func_00192c90(YS__MESSAGE__Get(id), w + k * 64 + 0x110a0);
        } else {
            v = 0;
            Tz__MenuUtil__MakeQuestionStr(id, w + k * 64 + 0x110a0, 64);
        }
        *(u8**)&((DkSpriteMessage*)func_002891b8(jiminy_list_sel, k))->text = w + k * 64 + 0x110a0;
        s32 len = func_00192b30(YS__MESSAGE__Sprintf(((W2408Name*)(jm_battle_work + 0x1f))[k].c, &D_00374ba8, v));
        func_00192c90(YS__MESSAGE__Get(19206), &((W2408Name*)(jm_battle_work + 0x1f))[k].c[len]);
        if (ok && Tz__JmNewInfo__isBattleNew(((s8*)jm_battle_work)[i + 6])) {
            v = Tz__JmNewInfo__isBattleHist(((s8*)jm_battle_work)[i + 6]) ? jm_battle_mark_seq_hist : jm_battle_mark_seq_new;
            func_00138c10(w + k * 408 + 0xa998, v);
        }
        k++;
    } while (++i < n && k < 10);
}
}  // namespace n002a5df0

// 002a6088 (was src/anon/batch_w108.cpp)
namespace n002a6088 {
struct List2a6 {
    s8 count;
    u8 pad[5];
    s8 items[1];
};
extern List2a6* jm_battle_work asm("jm_battle_work");
s32 func_00276620(s32) asm("func_00276620");
s32 func_00276638(s32) asm("func_00276638");
s32 jmbattle_get_entry(s32) asm("jmbattle_get_entry");
s32 func_002944d0(s32) asm("func_002944d0");
void func_002765e8(s32, s32, s32) asm("func_002765e8");
void Tz__JmBattle__UpdateNewMark(void) asm("Tz__JmBattle__UpdateNewMark");
/*TARGET 002a6088*/
// Moves the list cursor to the next/previous selectable entry (wrapping) and scrolls the 10-row window.
void Tz__JmBattle__MovePage(s32 dir) asm("Tz__JmBattle__MovePage");
// Moves the list cursor to the next/previous selectable entry (wrapping) and scrolls the 10-row window.
void Tz__JmBattle__MovePage(s32 dir)
{
    s32 top = func_00276620(37);
    s32 cur = func_00276638(37);
    s32 i;

    if (dir == -10) {
        for (i = cur + 1; i < jm_battle_work->count; i++) {
            if (func_002944d0(jmbattle_get_entry(jm_battle_work->items[i]))) break;
        }
        if (i >= jm_battle_work->count) {
            for (i = 0; i < cur; i++) {
                if (func_002944d0(jmbattle_get_entry(jm_battle_work->items[i]))) break;
            }
        }
        if (i < jm_battle_work->count) {
            cur = i;
        } else {
            cur = 0;
            top = 0;
        }
    } else {
        for (i = cur - 1; i >= 0; i--) {
            if (func_002944d0(jmbattle_get_entry(jm_battle_work->items[i]))) break;
        }
        if (i < 0) {
            for (i = jm_battle_work->count - 1; i > cur; i--) {
                if (func_002944d0(jmbattle_get_entry(jm_battle_work->items[i]))) break;
            }
        }
        cur = i;
        if (i < 0) {
            cur = jm_battle_work->count - 1;
            top = jm_battle_work->count - 11;
        }
    }
    if (cur - top >= 10) {
        top += cur - top - 9;
    } else if (cur - top < 0) {
        top += cur - top;
    }
    func_002765e8(37, cur - top, top);
    Tz__JmBattle__UpdateNewMark();
}
}  // namespace n002a6088

// 002a6290 (was src/anon/batch_w49.cpp)
namespace n002a6290 {
// 0x0029dd00: definition moved into src/anon/unit_0029d008.cpp

extern s8* jm_battle_work asm("jm_battle_work");
u32 jmbattle_get_entry(s32) asm("jmbattle_get_entry");
s32 func_002944d0(u32) asm("func_002944d0");
// Counts the Journal battle records that are unlocked.
/*TARGET 002a6290*/
s32 Tz__JmBattle__GetEnableCnt(void) asm("Tz__JmBattle__GetEnableCnt");
s32 Tz__JmBattle__GetEnableCnt(void) {
    s32 n = 0;
    for (s32 i = 0; i < jm_battle_work[0]; i++)
        if (func_002944d0(jmbattle_get_entry(jm_battle_work[6 + i]))) n++;
    return n;
}
}  // namespace n002a6290

// 002a6308 (was src/anon/batch_w49.cpp)
namespace n002a6308 {
extern "C" u32 jiminy_list_sel, jiminy_scroll_bar;
u32 func_0028b038(u32) asm("func_0028b038");
void Tz__ScrollBar__SetPos(u32, u32) asm("Tz__ScrollBar__SetPos");
void Tz__JmBattle__UpdateTopList(void) asm("Tz__JmBattle__UpdateTopList");
void Tz__JmBattle__UpdateNewMark(void) asm("Tz__JmBattle__UpdateNewMark");
// Journal battle records page update: refreshes the top list and new marks, or moves the
// scroll bar.
/*TARGET 002a6308*/
void Tz__JmBattle__DrawUpdate(u32, s32 m) asm("Tz__JmBattle__DrawUpdate");
void Tz__JmBattle__DrawUpdate(u32, s32 m) {
    switch (m) {
    case 37:
        Tz__JmBattle__UpdateTopList();
        Tz__JmBattle__UpdateNewMark();
        break;
    case 38:
        Tz__ScrollBar__SetPos(jiminy_scroll_bar, func_0028b038(jiminy_list_sel));
        break;
    }
}
}  // namespace n002a6308

// 002a6368 (was src/anon/batch_w19.cpp)
namespace n002a6368 {
u8* func_00294000(s32) asm("func_00294000");
/*TARGET 002a6368*/
// 0x002a0360: definition moved into src/anon/unit_0029f938.cpp

u8* jmbattle_get_entry(s32 i) asm("jmbattle_get_entry");
// 0x002a0360: definition moved into src/anon/unit_0029f938.cpp

u8* jmbattle_get_entry(s32 i) {
    u8* b = func_00294000(6) + 16;
    return b + i * 8;
}
}  // namespace n002a6368

// 002a63a0 (was src/anon/batch_w1601.cpp)
namespace n002a63a0 {
// ---- a.cpp
struct Gw2a63a0 { u8 pad[2]; s8 col; u8 pad3; u16 id; };
struct Rc2a63a0 { u8 pad[20]; s32 w; };
extern void *jiminy_list_sel asm("jiminy_list_sel");
extern u8 *D_0035f224 asm("D_0035f224");
extern Gw2a63a0 *jm_battle_work asm("jm_battle_work");
u8 *func_002766d0(void) asm("func_002766d0");
s32 func_0028b040(void *a) asm("func_0028b040");
void scis_set_rect(void *p, s16 x, s16 y, u16 w, u16 c) asm("scis_set_rect");
void gif_send_2qw(void *p) asm("gif_send_2qw");
s32 func_0023aa58(void *p) asm("func_0023aa58");
s32 func_0023aa78(void *p) asm("func_0023aa78");
Rc2a63a0 *func_001aae68(s32 a) asm("func_001aae68");
s32 YS__MESSAGE__Get(u16 id) asm("YS__MESSAGE__Get");
void YS__MESSAGEDRAW__MESSAGEDRAW(void *t, s32 a, s32 b, s32 c, s32 d) asm("YS__MESSAGEDRAW__MESSAGEDRAW");
void YS__MESSAGEDRAW__set_line_space(void *t, s32 w) asm("YS__MESSAGEDRAW__set_line_space");
void YS__MESSAGEDRAW__draw(void *t, s32 x, s32 y, s32 z) asm("YS__MESSAGEDRAW__draw");
// Draws the description text on the Journal battle report page inside a clipping
// rectangle at (`x`, `y`, `z`), with the line spacing set.
/*TARGET 002a63a0*/
void Tz__JmBattle__DrawMess(s32 x, s32 y, s32 z) asm("Tz__JmBattle__DrawMess");
void Tz__JmBattle__DrawMess(s32 x, s32 y, s32 z)
{
  u8 buf[96];
  s32 lo = 15;
  u8 *ent;
  s32 sc;
  s32 *new_var;
  s32 a;
  s32 b;
  ent = func_002766d0() + 24;
  sc = func_0028b040(jiminy_list_sel);
  scis_set_rect(D_0035f224 + 32, x, y, 512 - x, jm_battle_work->col * 9);
  gif_send_2qw(D_0035f224 + 32);
  a = func_0023aa58(ent);
  b = func_0023aa78(ent);
  if (a)
  {
    lo = a;
  }
  sc *= b;
  {
    Rc2a63a0 *r = func_001aae68(3);
    b -= lo;
    y -= sc;
    b -= r->w;
  }
  if (b < 0)
  {
    b = 0;
  }
  YS__MESSAGEDRAW__MESSAGEDRAW(buf, 3, YS__MESSAGE__Get(jm_battle_work->id), lo, 0);
  YS__MESSAGEDRAW__set_line_space(buf, b);
  YS__MESSAGEDRAW__draw(buf, x, *(new_var = &y), z);
  gif_send_2qw(D_0035f224);
}
}  // namespace n002a63a0

// 002a6500 (was src/anon/batch_w8018.c)
namespace n002a6500 {
typedef struct E8 { u32 a, b; } E8;
typedef struct H { u8 p[8]; s32 n; u32 pad; E8 e[1]; } H;
H* func_00294000(s32) asm("func_00294000");
s32 func_002944d0(E8*) asm("func_002944d0");
s32 func_00276c18(void) asm("func_00276c18");
/*TARGET 002a6500*/
// 0x00279860: definition moved into src/anon/unit_002793b0.cpp

s32 Tz__JmBattle__isEnableBattleReport(void) asm("Tz__JmBattle__isEnableBattleReport");
// 0x00279860: definition moved into src/anon/unit_002793b0.cpp

s32 Tz__JmBattle__isEnableBattleReport(void) {
    s32 i; s32 r = 0;
    H* h = func_00294000(6);
    E8* e = h->e;
    for (i = 0; i < h->n; i++) if (func_002944d0(&e[i])) { r = 1; break; }
    if (func_00276c18()) r = 1;
    return r;
}
}  // namespace n002a6500

// 002a65a0 (was src/anon/batch_w6.cpp)
namespace n002a65a0 {
// 0x00288018: definition moved into src/anon/unit_00286d28.cpp

u32 func_00287bc0(void) asm("func_00287bc0");
void func_00276c50(u32, u32) asm("func_00276c50");
/*TARGET 002a65a0*/
void select_id_by_state(void) asm("select_id_by_state");
void select_id_by_state(void) {
    func_00276c50(func_00287bc0() == 0x25 ? 18680 : 19200, 0);
}
}  // namespace n002a65a0

// 002a65d0 (was src/anon/batch_w3743_g.cpp)
namespace n002a65d0 {
extern s32 jiminy_list_sel asm("jiminy_list_sel");
struct L { u8 pad[6]; s8 items[1]; };
extern L *jm_battle_work asm("jm_battle_work");
struct Sram { u8 pad[132]; u32 bits[8]; };
struct Ent { u8 pad[408]; };
struct Seq { u8 pad[0xa998]; Ent e[4]; };
Sram *func_002a9d68(void) asm("func_002a9d68");
Seq *func_002766d0(void) asm("func_002766d0");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 func_0028b040(s32) asm("func_0028b040");
s32 func_00276638(s32) asm("func_00276638");
s32 jmbattle_get_entry(s32) asm("jmbattle_get_entry");
s32 func_002944d0(s32) asm("func_002944d0");
void Tz__JmNewInfo__SetBattleFlg(s32) asm("Tz__JmNewInfo__SetBattleFlg");
s32 func_002891e8(s32) asm("func_002891e8");
s32 dk_obj2d_is_registered(Ent *) asm("dk_obj2d_is_registered");
void func_00138c10(Ent *, s32) asm("func_00138c10");
// Jiminy's Journal battle records: when the selected record is unlocked and not seen
// yet, sets its "new" flag and (on the list page) switches its row to animation 58.
/*TARGET 002a65d0*/
void Tz__JmBattle__UpdateNewMark(void) asm("Tz__JmBattle__UpdateNewMark");
void Tz__JmBattle__UpdateNewMark(void)
{
  Sram *a = func_002a9d68();
  Seq *b = func_002766d0();
  s32 c = func_00287bc0();
  register s32 idx asm("$17");
  if (c == 37) idx = func_0028b040(jiminy_list_sel);
  else idx = func_00276638(37);
  if (func_002944d0(jmbattle_get_entry(jm_battle_work->items[idx]))) {
    s32 k = jm_battle_work->items[idx];
    u32* q = &a->bits[(u32)k >> 5]; if (!(*q & (1 << (k & 31)))) {
      Tz__JmNewInfo__SetBattleFlg(k);
      if (c == 37) {
        s32 sz = 408;
        s32 i = func_002891e8(jiminy_list_sel);
        asm("mult %0,%1,%0" : "+r"(sz) : "r"(i));
        Ent *p = (Ent*)((u8*)b + sz + 0xa998);
        if (dk_obj2d_is_registered(p)) func_00138c10(p, 58);
      }
    }
  }
}
}  // namespace n002a65d0

// 002a6718 (was src/anon/batch_w59.cpp)
namespace n002a6718 {
// 0x0027db58: definition moved into src/anon/unit_0027d2e8.cpp

// --- 002a6718
u32 Tz__Jiminy__isExistParent(void) asm("Tz__Jiminy__isExistParent");
u32 func_0028acc8(u32) asm("func_0028acc8");
u32 Tz__Jiminy__isExistSeqTbl(void) asm("Tz__Jiminy__isExistSeqTbl");
u32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
extern u32 jiminy_list_sel asm("jiminy_list_sel");
extern u8* D_0035f5f0 asm("D_0035f5f0");
// Journal battle records: leftover "is exist" check with no result: it only calls the existence
// checks of its parts and returns nothing.
/*TARGET 002a6718*/
void jiminy_battle_records_is_exist_stub(void) asm("jiminy_battle_records_is_exist_stub");
void jiminy_battle_records_is_exist_stub(void) {
    if (Tz__Jiminy__isExistParent()) return;
    if (func_0028acc8(jiminy_list_sel)) return;
    if (Tz__Jiminy__isExistSeqTbl()) return;
    s32 i;
    for (i = 0; i < 10; i++) {
        if (dk_obj2d_is_registered(D_0035f5f0 + i * 436)) return;
    }
}
}  // namespace n002a6718

// 002a67a8 (was src/anon/batch_w80.cpp)
namespace n002a67a8 {
struct U12_VObj;
struct U12_VObjVt { void* f[5]; void (*f20)(U12_VObj*); };
struct U12_VObj { U12_VObjVt* vt; };
extern u8* D_0035f5f0 asm("D_0035f5f0");
extern u32 jiminy_list_sel asm("jiminy_list_sel");
extern u32 jiminy_scroll_bar asm("jiminy_scroll_bar");
s32 func_0028acc8(u32) asm("func_0028acc8");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void func_0028abe0(u32) asm("func_0028abe0");
U12_VObj* func_00276348(void) asm("func_00276348");
s32 func_0028be58(u32) asm("func_0028be58");
void func_0028be18(u32) asm("func_0028be18");
void Tz__Jiminy__LeaveSeqTbl(void) asm("Tz__Jiminy__LeaveSeqTbl");
// Tz::JmBattle::LeaveAllInner
void w80_JmBattle_LeaveAllInner(void) asm("_ZN2Tz8JmBattle13LeaveAllInnerEv");
/*TARGET 002a67a8*/
void w80_JmBattle_LeaveAllInner(void) asm("_ZN2Tz8JmBattle13LeaveAllInnerEv");
void w80_JmBattle_LeaveAllInner(void) {
    s32 i;
    for (i = 0; i < 10; i++) {
        u32 off = i * 436;
        if (dk_obj2d_is_registered(D_0035f5f0 + off)) {
            U12_VObj* o = (U12_VObj*)(off + (u32)D_0035f5f0);
            o->vt->f20(o);
        }
    }
    if (func_0028acc8(jiminy_list_sel)) func_0028abe0(jiminy_list_sel);
    if (dk_obj2d_is_registered(func_00276348())) {
        U12_VObj* o = func_00276348();
        o->vt->f20(o);
    }
    if (func_0028be58(jiminy_scroll_bar)) func_0028be18(jiminy_scroll_bar);
    Tz__Jiminy__LeaveSeqTbl();
}
}  // namespace n002a67a8

// 002a6878 (was src/anon/batch_w45.cpp)
namespace n002a6878 {
s32 func_00287bc0(s32) asm("func_00287bc0");
s32 func_0028b040(u32) asm("func_0028b040");
extern u32 jiminy_list_sel asm("jiminy_list_sel");
extern u8* jm_battle_work asm("jm_battle_work");
u32 jmbattle_get_entry(s32) asm("jmbattle_get_entry");
s32 func_002944d0(u32) asm("func_002944d0");
struct JmBattleWorkV { u8 p0[6]; s8 f_6; };
// Battle records page: returns 1 when the selected record can be chosen (mode 37 needs
// the entry unlocked, 38 always).
/*TARGET 002a6878*/
s32 Tz__JmBattle__SelCheck(s32 a0) asm("Tz__JmBattle__SelCheck");
s32 Tz__JmBattle__SelCheck(s32 a0) {
    if (a0 < 0) return 1;
    s32 r = func_00287bc0(a0);
    s32 ok;
    switch (r) {
    case 37: ok = func_002944d0(jmbattle_get_entry(((JmBattleWorkV*)(jm_battle_work + func_0028b040(jiminy_list_sel)))->f_6)) != 0; break;
    case 38: ok = 1; break;
    default: ok = 0; break;
    }
    return ok;
}
}  // namespace n002a6878

// 002a68e8 (was src/anon/batch_w1591_g.cpp)
namespace n002a68e8 {
s32 func_00103570() asm("func_00103570");
s32 func_001063c0(s32, s32) asm("func_001063c0");
void func_002907c0(s32, s32, s32) asm("func_002907c0");
void sprite_message_grid_4x2_ctor(s32) asm("sprite_message_grid_4x2_ctor");
extern s32 D_0035f5f4 asm("D_0035f5f4");
extern s32 D_0035f5f8 asm("D_0035f5f8");
extern s8 D_0035f5fc asm("D_0035f5fc");
extern s8 D_0035f5fd asm("D_0035f5fd");
// Journal synthesis screen setup: creates its message grid and list and resets its
// selection.
/*TARGET 002a68e8*/
void Tz__JmSynthe__Init(void) asm("Tz__JmSynthe__Init");
void Tz__JmSynthe__Init(void) {
    s32 v = func_001063c0(0xE20, func_00103570());
    sprite_message_grid_4x2_ctor(v);
    D_0035f5f4 = v;
    s32 s = func_001063c0(0x18, func_00103570());
    func_002907c0(s, func_00103570(), 10);
    D_0035f5f8 = s;
    D_0035f5fc = -1;
    D_0035f5fd = -1;
}
}  // namespace n002a68e8

// 002a6970 (was src/anon/batch_wcx.cpp)
namespace n002a6970 {
// 0x00298ee0: definition moved into src/anon/unit_002982f0.cpp
extern u8* D_0035f5f4 asm("D_0035f5f4");
extern u8* D_0035f5f8 asm("D_0035f5f8");
extern s8 D_0035f5fc asm("D_0035f5fc");
extern s8 D_0035f5fd asm("D_0035f5fd");
void func_00106420(u8*) asm("func_00106420");
typedef void (*VFn)(u8*);
// Leaves the Journal synthesis page: destroys its 8 row sprites and frees them, deletes
// its data object and clears the cached counts.
/*TARGET 002a6970*/
void Tz__JmSynthe__Exit(void) asm("Tz__JmSynthe__Exit");
void Tz__JmSynthe__Exit(void)
{
    u8* a = D_0035f5f4;
    if (a) {
        u8* q = a + 3488;
    loop:
        if (a == q) goto done;
        q -= 436;
        ((JmVObj*)q)->vt->fn_c(q);
        goto loop;
    done:
        func_00106420(a);
        D_0035f5f4 = 0;
    }
    if (D_0035f5f8) { ((JmVObj*)D_0035f5f8)->vt->fn_4(D_0035f5f8); D_0035f5f8 = 0; }
    D_0035f5fc = -1;
    D_0035f5fd = -1;
}
}  // namespace n002a6970

// 002a6a10 (was src/anon/misc_2.cpp)
namespace n002a6a10 {
/*TARGET 002a6a10*/
void Tz__JmSynthe__FadeOutAll(void* self) asm("_Z24Tz__JmSynthe__FadeOutAllPv");
void Tz__JmSynthe__FadeOutAll(void* self) {}
}  // namespace n002a6a10

// 002a6a18 (was src/anon/tiny_auto80_queue.cpp)
namespace n002a6a18 {
void jmsynthe_leave_list(...) asm("jmsynthe_leave_list");
u32 func_00274ac8(...) asm("_ZN2Tz6Jiminy13JmCommonLeaveEv");
u32 func_00287bc0(...) asm("func_00287bc0");
// Leaves the Journal synthesis list and its sprites when that page is the current mode.
/*TARGET 002a6a18*/
void Tz__JmSynthe__LeaveAll() asm("_Z22Tz__JmSynthe__LeaveAllv");
void Tz__JmSynthe__LeaveAll() {
    if (func_00287bc0() == 39) {
        jmsynthe_leave_list();
        func_00274ac8();
    }
}
}  // namespace n002a6a18

// 002a6a50 (was src/anon/batch_w1946_g.cpp)
namespace n002a6a50 {
s32 func_00276348(void) asm("func_00276348");
s32 func_002766d0(void) asm("func_002766d0");
s32 Tz__SelHist__isExist(s32) asm("Tz__SelHist__isExist");
void Tz__SelHist__Create(s32, s32, s32) asm("Tz__SelHist__Create");
void Tz__Jiminy__CreateCover(void) asm("Tz__Jiminy__CreateCover");
void func_0028d8c0(s32, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
void func_00139620(s32) asm("func_00139620");
void func_0028dcc0(s32, s32) asm("func_0028dcc0");
void Tz__Select__SetItem(s32, s32, s32, s32, s32, s32, s16*, s16*) asm("Tz__Select__SetItem");
s32 func_002891b8(s32, s32) asm("func_002891b8");
void Tz__Select__SetCurrent(s32, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void func_00276690(s32) asm("func_00276690");
void func_0028af28(s32, s32) asm("func_0028af28");
void Tz__JmSynthe__CreateList(void) asm("Tz__JmSynthe__CreateList");
void jmsynthe_draw_help_mess(void) asm("jmsynthe_draw_help_mess");
void func_00287cc0(s32) asm("func_00287cc0");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern s32 jiminy_item_seq asm("jiminy_item_seq");
extern s32 jiminy_item_image asm("jiminy_item_image");
extern s32 jiminy_layout asm("jiminy_layout");
extern s32 jiminy_list_sel asm("jiminy_list_sel");
// Builds the synthesis page of Jiminy's Journal: creates the selector history and cover
// and fills the selector with the synthesis entries.
/*TARGET 002a6a50*/
void Tz__JmSynthe__Setup(void) asm("Tz__JmSynthe__Setup");
void Tz__JmSynthe__Setup(void) {
    s16 buf[4];
    s32 i;
    s32 a = func_00276348();
    s32 b = func_002766d0();
    s32 n, c;
    if (Tz__SelHist__isExist(0) == 0) {
        Tz__SelHist__Create(0, -1, 0);
    }
    for (i = 0; i < 4; i++) {
        buf[i] = 2;
    }
    n = tz_menu_priority;
    Tz__Jiminy__CreateCover();
    func_0028d8c0(b, n - 1, jiminy_item_seq, jiminy_item_image, jiminy_layout, 101, -1, 0);
    func_00139620(b);
    func_0028dcc0(b, a);
    Tz__Select__SetItem(jiminy_list_sel, 0, jiminy_item_seq, jiminy_item_image, jiminy_layout, -1, buf, buf);
    c = func_002891b8(jiminy_list_sel, 0);
    func_00139620(c);
    func_0028dcc0(c, b);
    Tz__Select__SetCurrent(jiminy_list_sel, 0, 0, -1, -1);
    func_00276690(1);
    func_0028af28(jiminy_list_sel, 16);
    Tz__JmSynthe__CreateList();
    jmsynthe_draw_help_mess();
    func_00287cc0(0);
}
}  // namespace n002a6a50

// 002a6be0 (was src/anon/batch_w120.cpp)
namespace n002a6be0 {
// 00180f28: moved to src/yasui/libys/progress.cpp


extern u32 jiminy_list_sel asm("jiminy_list_sel");
s32 select_update_input(u32) asm("select_update_input");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 Tz__Jiminy__isExistParent(void) asm("Tz__Jiminy__isExistParent");
s32 func_0028acc8(u32) asm("func_0028acc8");
s32 Tz__Jiminy__isExistSeqTbl(void) asm("Tz__Jiminy__isExistSeqTbl");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
void Tz__JmSynthe__LeaveAll(void) asm("Tz__JmSynthe__LeaveAll");
s32 func_00292630(void) asm("func_00292630");
void func_00287c30(void) asm("func_00287c30");
void func_0028af18(u32, s32) asm("func_0028af18");
void func_00276690(s32) asm("func_00276690");
s32 func_00276358(void) asm("func_00276358");
void Tz__Jiminy__SetParentSeqNum(s32, s32) asm("Tz__Jiminy__SetParentSeqNum");
void Tz__Jiminy__LoadData(s32) asm("Tz__Jiminy__LoadData");
// state_dispatch_0_1_2
void func_002925c0(void) asm("func_002925c0");
void Tz__JmCollection__Setup(void) asm("Tz__JmCollection__Setup");
s32 func_00289310(u32) asm("func_00289310");
s32 state_is_150(void) asm("state_is_150");
// state_is_150
void Tz__Jiminy__SetLoopMainFrame(void) asm("Tz__Jiminy__SetLoopMainFrame");
void func_00287c90(s32) asm("func_00287c90");
s32 Tz__MenuBase__PadSE(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
void func_00287da0(void) asm("func_00287da0");
s32 func_00288040(void) asm("func_00288040");
void global_zero_4dwords(void) asm("global_zero_4dwords");
// global_zero_4dwords
void Tz__SelHist__FadeOut(s32) asm("Tz__SelHist__FadeOut");
// record884_refresh_by_index
void Tz__JmSynthe__FadeOutAll(void) asm("Tz__JmSynthe__FadeOutAll");
void Tz__Jiminy__FadeOutHelp(void) asm("Tz__Jiminy__FadeOutHelp");
void func_00287c00(s32) asm("func_00287c00");
void func_00287cc0(s32) asm("func_00287cc0");
s32 func_002891e8(u32) asm("func_002891e8");
s32 func_0028b038(u32) asm("func_0028b038");
void func_002765e8(s32, s32, s32) asm("func_002765e8");
/*TARGET 002a6be0*/
// Menu tick: handles the confirm/cancel states of this page.
void Tz__JmSynthe__Control(void) asm("Tz__JmSynthe__Control");
// Menu tick: handles the confirm/cancel states of this page.
void Tz__JmSynthe__Control(void)
{
    s32 sel = select_update_input(jiminy_list_sel);
    s32 st = func_00287cd0();
    func_00287bc0();
    if (st == 2) {
        if (Tz__Jiminy__isExistParent() || func_0028acc8(jiminy_list_sel) || Tz__Jiminy__isExistSeqTbl()) {
            if (sel != -1) {
                menu_pad_mask_add(0);
                Tz__JmSynthe__LeaveAll();
            }
            return;
        }
        if (func_00292630()) return;
        Tz__JmSynthe__LeaveAll();
        func_00287c30();
        s32 k = func_00287bc0();
        func_0028af18(jiminy_list_sel, 115);
        func_00276690(0);
        Tz__Jiminy__SetParentSeqNum(func_00276358(), 0);
        if (k != 13) return;
        Tz__Jiminy__LoadData(13);  // state_dispatch_0_1_2
        func_002925c0();
        Tz__JmCollection__Setup();
        return;
    }
    if ((sel != -1 || func_00289310(jiminy_list_sel)) && !state_is_150()) {
        Tz__Jiminy__SetParentSeqNum(0, 2);
        Tz__Jiminy__SetLoopMainFrame();
    }
    if (st == 0 && state_is_150()) func_00287c90(1);  // state_is_150
    if (func_00242848(Tz__MenuBase__PadSE(sel, func_00289310(jiminy_list_sel), 1, 0, 1)) == 0) {
        switch (sel) {
        case -1: break;
        case -4:
            func_00287da0();
            break;
        case -2: {
            Tz__SelHist__FadeOut(0);  // record884_refresh_by_index
            Tz__JmSynthe__FadeOutAll();
            Tz__Jiminy__FadeOutHelp();
            Tz__Jiminy__SetParentSeqNum(1, 1);
            func_00287c00(13);
            func_00287cc0(2);
            s32 a = func_00287bc0();
            s32 b = func_002891e8(jiminy_list_sel);
            func_002765e8(a, b, func_0028b038(jiminy_list_sel));
            break;
        }
        }
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n002a6be0

// 002a6e50 (was src/anon/batch_w3913.s)
namespace n002a6e50 {
u8* func_001058e8(void) asm("func_001058e8");
u8* func_002766d0(void) asm("func_002766d0");
s32 Tz__JmSynthe__isEnableRecipe(void) asm("Tz__JmSynthe__isEnableRecipe");
s32 Tz__JmSynthe__isEnableMaterial(void) asm("Tz__JmSynthe__isEnableMaterial");
s32 func_00276c18(void) asm("func_00276c18");
void Tz__JmNewInfo__SetSynthesisFlg(void) asm("Tz__JmNewInfo__SetSynthesisFlg");
s32 Tz__JmComplete__isSynthesisComp(s32) asm("Tz__JmComplete__isSynthesisComp");
s32 Tz__JmNewInfo__isSynthesisNew(s32) asm("Tz__JmNewInfo__isSynthesisNew");
void func_0028d980(u8*, s32, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d980");
s32 func_0023aa78(u8*) asm("func_0023aa78");
s32 func_0023aa18(u8*) asm("func_0023aa18");
s32 func_0023aa38(u8*) asm("func_0023aa38");
void func_00139620(u8*) asm("func_00139620");
void func_00138c68(u8*, s32, s32) asm("func_00138c68");
void func_0028dcc0(u8*, u8*) asm("func_0028dcc0");
void func_00138c10(u8*, s32) asm("func_00138c10");
void func_0028d8c0(u8*, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
s32 YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
s32 func_00192c40(s32, u8*) asm("func_00192c40");
s32 YS__MESSAGE__Sprintf(u8*, const void*, ...) asm("YS__MESSAGE__Sprintf");
void fmtv_00192cc0(u8*, const void*, ...) asm("YS__MESSAGE__Sprintf");
extern u8* D_0035f5f4 asm("D_0035f5f4");
extern s8 D_0035f5fc asm("D_0035f5fc");
extern s8 D_0035f5fd asm("D_0035f5fd");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern s32 jiminy_item_image asm("jiminy_item_image");
extern s32 jiminy_item_seq asm("jiminy_item_seq");
extern s32 jiminy_layout asm("jiminy_layout");
extern s32 jm_synthe_seq_incomplete asm("jm_synthe_seq_incomplete");
extern s32 jm_synthe_seq_complete asm("jm_synthe_seq_complete");
extern u16 D_00374bf8[] asm("D_00374bf8");
extern u16 D_00374c00[] asm("D_00374c00");
extern char str_d_jm_synthe[] asm("str_d_jm_synthe");
extern char str_d_slash_d_jm_synthe[] asm("str_d_slash_d_jm_synthe");

static inline u8*& Tb() { return D_0035f5f4; }
// Builds the Journal synthesis list: one row per recipe or material the player
// can see, with colour for unlocked ones and the "new" marks.
void Tz__JmSynthe__CreateList(void) asm("Tz__JmSynthe__CreateList");
void Tz__JmSynthe__CreateList(void)
{
    s32 i = 0;
    s32 c1 = 0;
    u8* sv = func_001058e8() + 0x49f4;
    u8* seq = func_002766d0();
    s32 a = Tz__JmSynthe__isEnableRecipe();
    s32 b = Tz__JmSynthe__isEnableMaterial();
    s32 full = func_00276c18();
    s32 c2, c3, en, row, n;
    u8* o;
    u8* p;
    s32 cr, x, y;
    u16* tbl;
    for (; i < 60; i++)
        if (((u32*)sv)[(u32)i >> 5] & (1 << (i & 31))) c1++;
    c2 = 0;
    i = 0;
    u32* bp = (u32*)(sv + 8);
    for (; i < 64; i++)
        if (bp[(u32)i >> 5] & (1 << (i & 31))) c2++;
    c3 = 0;
    i = 0;
    bp = (u32*)(sv + 28);
    for (; i < 59; i++)
        if (bp[(u32)i >> 5] & (1 << (i & 31))) c3++;
    i = 0;
    Tz__JmNewInfo__SetSynthesisFlg();
    row = 0;
    n = tz_menu_priority;
    do {
        if (i == 0 || i == 3) en = a;
        else en = b;
        if (en || full) {
            o = Tb() + row * 872;
            s32 col = Tz__JmComplete__isSynthesisComp(i) ? jm_synthe_seq_complete : jm_synthe_seq_incomplete;
            u8* q = o + 24;
            func_0028d980(o, n, jiminy_item_seq, jiminy_item_image, jiminy_layout, col, -1, -1, 0);
            cr = func_0023aa78(q);
            x = func_0023aa18(q);
            y = func_0023aa38(q);
            func_00139620(o);
            func_00138c68(o, 0, cr * row);
            func_0028dcc0(o, seq);
            ((DkSpriteMessage*)o)->font_type = 3;
            ((DkSpriteMessage*)o)->color = 0x60000008;
            if (en) {
                if (i == 0) {
                    p = D_0035f5f4 + row * 32 + 0xda0;
                    ((DkSpriteMessage*)o)->text = (u32)p;
                    YS__MESSAGE__Sprintf(p + func_00192c40(YS__MESSAGE__Get(D_00374bf8[0]), p), str_d_jm_synthe, sv[576] + 1);
                } else {
                    ((DkSpriteMessage*)o)->text = YS__MESSAGE__Get(D_00374bf8[i]);
                }
                s32 off = row * 872;
                o = D_0035f5f4 + off + 436;
                func_0028d980(o, n, jiminy_item_seq, jiminy_item_image, jiminy_layout, 2, -1, -1, 0);
                func_00139620(seq);
                func_00138c68(o, x, y);
                func_0028dcc0(o, D_0035f5f4 + off);
                ((DkSpriteMessage*)o)->align_type = 1;
                ((DkSpriteMessage*)o)->font_type = 3;
                ((DkSpriteMessage*)o)->color = 0x60000008;
                if (i == 0) {
                    ((DkSpriteMessage*)o)->text = YS__MESSAGE__Get(D_00374c00[sv[576]]);
                } else {
                    s32 v;
                    s32 m;
                    p = D_0035f5f4 + row * 32 + 0xda0;
                    ((DkSpriteMessage*)o)->text = (u32)p;
                    if (i == 1) {
                        v = c1;
                        m = 60;
                    } else if (i == 2) {
                        v = c2;
                        m = D_0035f5fc;
                    } else {
                        v = c3;
                        m = D_0035f5fd;
                    }
                    if (full) fmtv_00192cc0(p, str_d_slash_d_jm_synthe, v, m);
                    else YS__MESSAGE__Sprintf(p, str_d_jm_synthe, v, m);
                }
            } else if (full) {
                ((DkSpriteMessage*)o)->text = YS__MESSAGE__Get(0x36f8);
            }
            p = seq + row * 408 + 0xa998;
            func_0028d8c0(p, n + 2, jiminy_item_seq, jiminy_item_image, jiminy_layout, 2, -1, 0);
            func_0028dcc0(p, o);
            if (en && Tz__JmNewInfo__isSynthesisNew(i)) func_00138c10(p, 58);
            row++;
        }
        i++;
    } while (i < 4);
}
}  // namespace n002a6e50
