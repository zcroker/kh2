/*
 * System overview: the Quest page of Jiminy's Journal (Tz::JmQuest).
 * What it does in the game: sets up the quest list with its select history and cover, moves the
 *   cursor, loads the page data and adjusts the page position.
 * Main functions: Tz::JmQuest::Setup, Control, AdjustPos.
 * Globals: jiminy_layout, jiminy_list_sel, jiminy_scroll_bar, tz_menu_priority.
 * Connections: Tz::Jiminy, Tz::JmCollection and Tz::Select.
 */
// Linked unit 0x002a8ac8-0x002a9100 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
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
#include <stdarg.h>

// 002a8ac8 (was src/anon/batch_w1586_g.cpp)
namespace n002a8ac8 {
s32 func_00276348(void) asm("func_00276348");
s32 func_002766d0(void) asm("func_002766d0");
s32 Tz__SelHist__isExist(s32) asm("Tz__SelHist__isExist");
void Tz__SelHist__Create(s32, s32, s32) asm("Tz__SelHist__Create");
void Tz__JmQuest__ChkQuestInfo(void) asm("Tz__JmQuest__ChkQuestInfo");
void Tz__Jiminy__CreateCover(void) asm("Tz__Jiminy__CreateCover");
void func_0028d8c0(s32, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
void func_00139620(s32) asm("func_00139620");
void func_0028dcc0(s32, s32) asm("func_0028dcc0");
void Tz__Select__SetItem(s32, s32, s32, s32, s32, s32, s16*, s16*) asm("Tz__Select__SetItem");
s32 func_002891b8(s32, s32) asm("func_002891b8");
void Tz__JmQuest__CreateList(void) asm("Tz__JmQuest__CreateList");
void* func_0023f1b0(s32) asm("func_0023f1b0");
s32 func_0023c4b8(void*, s32) asm("func_0023c4b8");
s32 func_00236ca8(s32, s32) asm("func_00236ca8");
s32 func_00276678(void) asm("func_00276678");
void Tz__ScrollBar__Create(s32, s32, s32, s32, s32, s32, s32, s32, s32) asm("Tz__ScrollBar__Create");
void Tz__Select__SetSelectMax(s32, s32) asm("Tz__Select__SetSelectMax");
void Tz__Select__SetCurrent(s32, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void Tz__Select__SetSelectTop(s32, s32) asm("Tz__Select__SetSelectTop");
void func_00276690(s32) asm("func_00276690");
void func_0028af28(s32, s32) asm("func_0028af28");
void Tz__Select__SetPageMode(s32, s32) asm("Tz__Select__SetPageMode");
void set_field28_half(s32, s32) asm("set_field28_half");
void Tz__JmQuest__AdjustPos(void) asm("Tz__JmQuest__AdjustPos");
void Tz__JmQuest__UpdateNewMark(void) asm("Tz__JmQuest__UpdateNewMark");
void Tz__JmQuest__UpdateList(void) asm("Tz__JmQuest__UpdateList");
void jmquest_draw_help_mess(void) asm("jmquest_draw_help_mess");
void func_00287cc0(s32) asm("func_00287cc0");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern s32 jiminy_item_seq asm("jiminy_item_seq");
extern s32 jiminy_item_image asm("jiminy_item_image");
extern s32 jiminy_layout asm("jiminy_layout");
extern s32 jiminy_list_sel asm("jiminy_list_sel");
extern s32 jiminy_scroll_bar asm("jiminy_scroll_bar");
extern s32* jm_quest_work asm("jm_quest_work");
struct LayoutV { u8 p0[40]; s32 image_freeze; };
// Sets up the Journal Quest page: creates the select history, checks the quest info and
// builds the cover and list rows.
/*TARGET 002a8ac8*/
void Tz__JmQuest__Setup(void) asm("Tz__JmQuest__Setup");
void Tz__JmQuest__Setup(void) {
    s16 arr[4];
    s32 a = func_00276348();
    s32 b = func_002766d0();
    s32 i, n, c, v, cnt, lim, r0, r1, r2;
    s16* p;
    if (!Tz__SelHist__isExist(0)) Tz__SelHist__Create(0, -1, 0);
    for (i = 0; i < 4; i++) arr[i] = 2;
    Tz__JmQuest__ChkQuestInfo();
    n = tz_menu_priority - 1;
    c = b + 0x4c8;
    Tz__Jiminy__CreateCover();
    func_0028d8c0(b, n, jiminy_item_seq, jiminy_item_image, jiminy_layout, 101, -1, 0);
    v = 10;
    func_00139620(b);
    func_0028dcc0(b, a);
    func_0028d8c0(c, n, jiminy_item_seq, jiminy_item_image, jiminy_layout, 109, -1, 0);
    func_00139620(c);
    func_0028dcc0(c, a);
    Tz__Select__SetItem(jiminy_list_sel, 0, jiminy_item_seq, jiminy_item_image, jiminy_layout, -1, arr, arr);
    r0 = func_002891b8(jiminy_list_sel, 0);
    func_00139620(r0);
    func_0028dcc0(r0, b);
    Tz__JmQuest__CreateList();
    n = tz_menu_priority;
    lim = *jm_quest_work;
    if (lim >= 11) v = lim;
    cnt = lim - 10;
    if (cnt > 0) cnt = lim - 9; else cnt = 1;
    r1 = func_0023c4b8(func_0023f1b0(jiminy_layout), jiminy_item_seq);
    { void* o = func_0023f1b0(jiminy_layout); s32 k = jiminy_item_image;
    r2 = func_00236ca8(((LayoutV*)o)->image_freeze, k); }
    Tz__ScrollBar__Create(jiminy_scroll_bar, n, r1, r2, func_00276678(), v, 10, c, 0);
    Tz__Select__SetSelectMax(jiminy_list_sel, cnt);
    Tz__Select__SetCurrent(jiminy_list_sel, 0, 0, -1, -1);
    Tz__Select__SetSelectTop(jiminy_list_sel, 0);
    func_00276690(1);
    func_0028af28(jiminy_list_sel, 16);
    if (cnt >= 2) {
        Tz__Select__SetPageMode(jiminy_list_sel, 1);
        set_field28_half(jiminy_list_sel, 10);
    }
    Tz__JmQuest__AdjustPos();
    Tz__JmQuest__UpdateNewMark();
    Tz__JmQuest__UpdateList();
    jmquest_draw_help_mess();
    func_00287cc0(0);
}
}  // namespace n002a8ac8

// 002a8d98 (was src/anon/batch_w1262.cpp)
namespace n002a8d98 {
s32 select_update_input(void *s) asm("select_update_input");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 Tz__Jiminy__isExistParent(void) asm("Tz__Jiminy__isExistParent");
s32 Tz__Jiminy__isExistSeqTbl(void) asm("Tz__Jiminy__isExistSeqTbl");
void menu_pad_mask_add(s32 a) asm("menu_pad_mask_add");
s32 func_00292630(void) asm("func_00292630");
void func_00276690(s32 a) asm("func_00276690");
void func_00287c30(void) asm("func_00287c30");
s32 func_00276358(void) asm("func_00276358");
void Tz__Jiminy__SetParentSeqNum(s32 a, s32 b) asm("Tz__Jiminy__SetParentSeqNum");
void Tz__Jiminy__LoadData(s32 a) asm("Tz__Jiminy__LoadData");
void func_002925c0(void) asm("func_002925c0");
void Tz__JmCollection__Setup(void) asm("Tz__JmCollection__Setup");
s32 state_is_150(void) asm("state_is_150");
void Tz__Jiminy__SetLoopMainFrame(void) asm("Tz__Jiminy__SetLoopMainFrame");
void func_00287c90(s32 a) asm("func_00287c90");
s32 func_00242848(s32 a) asm("func_00242848");
void Tz__SelHist__FadeOut(s32 a) asm("Tz__SelHist__FadeOut");
void Tz__Jiminy__FadeOutHelp(void) asm("Tz__Jiminy__FadeOutHelp");
s32 func_0028b038(void *s) asm("func_0028b038");
void func_002765e8(s32 a, s32 b, s32 c) asm("func_002765e8");
void func_00287c00(s32 m) asm("func_00287c00");
void func_00287cc0(s32 s) asm("func_00287cc0");
void func_00287da0(void) asm("func_00287da0");
s32 func_00288040(void) asm("func_00288040");
void global_zero_4dwords(void) asm("global_zero_4dwords");
extern void *jiminy_list_sel asm("jiminy_list_sel");
s32 func_0028acc8(void *s) asm("func_0028acc8");
unsigned int func_0028af18_b(void *s, u32 a) asm("func_0028af18");
s32 func_00289310(void *s) asm("func_00289310");
s32 Tz__MenuBase__PadSE(s32 a, s32 b, s32 c, void (*d)(void), s32 e) asm("Tz__MenuBase__PadSE");
s32 func_002891e8(void *s) asm("func_002891e8");
void Tz__JmReport__Setup(void) asm("Tz__JmReport__Setup");
void Tz__JmQuest__LeaveAll(void) asm("Tz__JmQuest__LeaveAll");
void Tz__JmQuest__FadeOutAll(void) asm("Tz__JmQuest__FadeOutAll");
// Per-frame control of the Journal quest page: moves the cursor, loads the
// page data and goes back to the parent page.
/*TARGET 002a8d98*/
void Tz__JmQuest__Control(void) asm("Tz__JmQuest__Control");
void Tz__JmQuest__Control(void)
{
  s32 cur = select_update_input(jiminy_list_sel);
  s32 st = func_00287cd0();
  s32 mode = func_00287bc0();
  if (st == 2)
  {
    if ((Tz__Jiminy__isExistParent() || func_0028acc8(jiminy_list_sel)) || Tz__Jiminy__isExistSeqTbl())
    {
      if (cur == (-1))
      {
        return;
      }
      menu_pad_mask_add(0);
      Tz__JmQuest__LeaveAll();
      return;
    }
    if (func_00292630())
    {
      return;
    }
    Tz__JmQuest__LeaveAll();
    func_00287c30();
    mode = func_00287bc0();
    func_0028af18_b(jiminy_list_sel, 115);
    func_00276690(0);
    Tz__Jiminy__SetParentSeqNum(func_00276358(), 0);
    Tz__Jiminy__LoadData(mode);
    func_002925c0();
    if (mode == 13)
    {
      Tz__JmCollection__Setup();
    }
    else
      if (mode == 2)
    {
      Tz__JmReport__Setup();
    }
    return;
  }
  if ((cur != (-1)) || func_00289310(jiminy_list_sel))
  {
    if (!state_is_150())
    {
      Tz__Jiminy__SetParentSeqNum(0, 2);
      Tz__Jiminy__SetLoopMainFrame();
    }
  }
  if ((st == 0) && state_is_150())
  {
    func_00287c90(1);
  }
  if (!func_00242848(Tz__MenuBase__PadSE(cur, func_00289310(jiminy_list_sel), 1, 0, 1)))
  {
    switch (cur)
    {
      case -4:
        func_00287da0();
        break;

      case -1:
        break;

      case -2:
        Tz__SelHist__FadeOut(0);
        Tz__JmQuest__FadeOutAll();
        Tz__Jiminy__FadeOutHelp();
        Tz__Jiminy__SetParentSeqNum(1, 1);
        func_00287c00((mode == 0x23) ? (13) : (2));
        func_00287cc0(2);
      {
        s32 m = func_00287bc0();
        s32 a = func_002891e8(jiminy_list_sel);
        func_002765e8(m, a, func_0028b038(jiminy_list_sel));
      }
        break;

    }

  }
  if (func_00288040())
  {
    global_zero_4dwords();
  }
}
}  // namespace n002a8d98

// 002a9048 (was src/anon/batch_w68.cpp)
namespace n002a9048 {
s32 func_00287bc0(void) asm("func_00287bc0");
// 0x00287a28: definition moved into src/anon/unit_00286d28.cpp

/* ---- 002a9048 ---- */
s8* func_00276568(void) asm("func_00276568");
struct E18 { s8 id; s8 flag; u8 pad[2]; };
struct T18 { s32 n; E18 e[1]; };
extern T18* jm_quest_work asm("jm_quest_work");
extern void* jiminy_list_sel asm("jiminy_list_sel");
s32 func_0028afa8(void*) asm("func_0028afa8");
void Tz__Select__SetSelectTop(void*, s32) asm("Tz__Select__SetSelectTop");
/*TARGET 002a9048*/
// obj_set_signed18

void Tz__JmQuest__AdjustPos(void) asm("Tz__JmQuest__AdjustPos");
// obj_set_signed18

void Tz__JmQuest__AdjustPos(void) {
    s32 sel;
    if (func_00287bc0() == 35) {
        sel = 0;
    } else {
        s32 n = jm_quest_work->n;
        s32 k = *func_00276568();
        s32 i;
        for (i = 0; i < n; i++) {
            if (k == jm_quest_work->e[i].id && jm_quest_work->e[i].flag < 0) break;
        }
        sel = i;
        if (sel >= func_0028afa8(jiminy_list_sel)) sel = func_0028afa8(jiminy_list_sel) - 1;
    }
    Tz__Select__SetSelectTop(jiminy_list_sel, sel);  // obj_set_signed18
}
}  // namespace n002a9048

