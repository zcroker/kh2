/*
 * System overview: the list of the Journal Quest page (Tz::JmQuest), second part.
 * What it does in the game: creates the 10 list rows, fills one row per quest with world name and
 *   title ("???" when unknown), updates the "new" marks when the cursor moves, draws the help text
 *   and hides the rows on leaving.
 * Main functions: Tz::JmQuest::CreateList, UpdateList, DrawUpdate, jmquest_draw_help_mess,
 *   jmquest_rows_call_slot20.
 * Globals: jm_quest_work_buffers, jiminy_layout, jiminy_list_sel.
 * Connections: the first part is unit_002a8ac8.cpp; Tz::JmNewInfo, Tz::JmWorldSel.
 */
// Linked unit 0x002a92a0-0x002a98a8 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "../harata/libdk/sprite_obj.h"
#include <stdarg.h>
#include "../tozawa/jm_newinfo.hpp"
#include "../tozawa/jm_complete.hpp"
#include "../tozawa/jm_puzzle.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"

// 002a92a0 (was src/anon/batch_w21.cpp)
namespace n002a92a0 {
u8* func_00294000(s32) asm("func_00294000");
u8* obj_type8_entry(s32 i) asm("obj_type8_entry");
u8* obj_type8_entry(s32 i) {
    u8* b = func_00294000(8) + 16;
    return b + i * 16;
}
}  // namespace n002a92a0

// 002a92d8 (was src/anon/batch_w109.cpp)
namespace n002a92d8 {
// ---- f20.cpp
extern u8* jm_quest_work_buffers asm("jm_quest_work_buffers");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern s32 jiminy_item_image asm("jiminy_item_image");
extern s32 jiminy_item_seq asm("jiminy_item_seq");
extern s32 jiminy_layout asm("jiminy_layout");
u8* func_002766d0(void) asm("func_002766d0");
void func_0028d980(u8*, s32, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d980");
void func_0028d8c0(u8*, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
s32 func_0023aa78(u8*) asm("func_0023aa78");
s32 func_0023aa18(u8*) asm("func_0023aa18");
s32 func_0023aa38(u8*) asm("func_0023aa38");
void func_00139620(u8*) asm("func_00139620");
void func_00138c68(u8*, s32, s32) asm("func_00138c68");
void func_0028dcc0(u8*, u8*) asm("func_0028dcc0");
void func_00138c10(u8*, s32) asm("func_00138c10");
// Jiminy's Journal quest page: creates the 10 list rows (sprite message with font and
// color) and the marker sprite placed on each row.
void Tz__JmQuest__CreateList(void) asm("Tz__JmQuest__CreateList");
void Tz__JmQuest__CreateList(void) {
    u8* g = func_002766d0();
    s32 id = tz_menu_priority;
    u8* q = g + 0xa998;
    for (s32 i = 0; i < 10; i++) {
        u8* p = jm_quest_work_buffers + i * 436;
        u8* b = p + 24;
        func_0028d980(p, id, jiminy_item_seq, jiminy_item_image, jiminy_layout, 106, -1, -1, 0);
        s32 h = func_0023aa78(b);
        s32 x = func_0023aa18(b);
        s32 y = func_0023aa38(b);
        func_00139620(p);
        func_00138c68(p, 0, h * i);
        func_0028dcc0(p, g);
        ((DkSpriteMessage*)p)->color = 0x60000008;
        ((DkSpriteMessage*)p)->font_type = 3;
        func_00138c10(p, 2);
        func_0028d8c0(q, id + 1, jiminy_item_seq, jiminy_item_image, jiminy_layout, 2, -1, 0);
        func_0028dcc0(q, p);
        func_00138c68(q, x, y);
        q += 408;
    }
}
}  // namespace n002a92d8

// 002a9470 (was src/anon/batch_w61.cpp)
namespace n002a9470 {
// 00108600: moved to src/anon/unit_001085a8.cpp

struct VObj { s32 (**vt)(...); };
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 jiminy_is_exist_list_rows(void) asm("jiminy_is_exist_list_rows");
void jiminy_is_exist_list_rows2(void) asm("jiminy_is_exist_list_rows2");
extern u8* jm_quest_work_buffers asm("jm_quest_work_buffers");
// Journal quest screen: closes the 10 list rows.
s32 jm_quest_close_list_rows(void) asm("jm_quest_close_list_rows");
s32 jm_quest_close_list_rows(void) {
    for (s32 i = 0; i < 10; i++) {
        if (dk_obj2d_is_registered(jm_quest_work_buffers + i * 436)) {
            VObj* o = (VObj*)(i * 436 + (u32)jm_quest_work_buffers);
            ((void (*)(VObj*))o->vt[5])(o);
        }
    }
    if (!jiminy_is_exist_list_rows()) jiminy_is_exist_list_rows2();
    return 0;
}
}  // namespace n002a9470

// 002a94f8 (was src/anon/batch_w45.cpp)
namespace n002a94f8 {
typedef void (*VFn)(u8*);
s32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
extern u8* jm_quest_work_buffers asm("jm_quest_work_buffers");
void jiminy_leave_list_rows(void) asm("jiminy_leave_list_rows");
void jiminy_leave_list_rows2(void) asm("jiminy_leave_list_rows2");
// Hides the Journal quest list: calls the leave method on each of the 10 rows still on
// screen, then hides the list frames.
void jmquest_rows_call_slot20(void) asm("jmquest_rows_call_slot20");
void jmquest_rows_call_slot20(void) {
    u32 off = 0;
    for (s32 i = 9; i >= 0; i--) {
        if (dk_obj2d_is_registered(jm_quest_work_buffers + off)) {
            u8* o = (u8*)(off + (u32)jm_quest_work_buffers);
            (*(VFn*)(*(u8**)o + 20))(o);
        }
        off += 436;
    }
    jiminy_leave_list_rows();
    jiminy_leave_list_rows2();
}
}  // namespace n002a94f8

// 002a9570 (was src/anon/batch_w1588.cpp)
namespace n002a9570 {
s32 func_00289310(void) asm("func_00289310");
void Tz__JmQuest__UpdateNewMark(void) asm("Tz__JmQuest__UpdateNewMark");
void Tz__JmQuest__UpdateList(void) asm("Tz__JmQuest__UpdateList");
// Updates the Journal quest list and its "new" marks after the cursor moves.
void Tz__JmQuest__DrawUpdate(void) asm("Tz__JmQuest__DrawUpdate");
void Tz__JmQuest__DrawUpdate(void) {
    if (func_00289310()) {
        Tz__JmQuest__UpdateNewMark();
        Tz__JmQuest__UpdateList();
    }
}
}  // namespace n002a9570

// 002a95a8 (was src/anon/perm_002a95a8.cpp)
namespace n002a95a8 {
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed char s8;
typedef signed int s32;
struct W1610Slot
{
  u8 pad[408];
  s32 h;
  u8 pad2[436 - 412];
};
struct W1610LE
{
  s8 a;
  s8 b;
  u16 c;
};
struct W1610Lst
{
  s32 cnt;
  W1610LE e[1];
};
struct W1610Rec
{
  u8 pad[4];
  u16 id;
};
struct W1610Base
{
  u8 pad[0xa998];
  u8 lay[10][408];
  u8 pad2[(0x110a0 - 0xa998) - 4080];
  u8 name[10][64];
};
extern s32 jiminy_list_sel asm("jiminy_list_sel");
extern s32 jiminy_scroll_bar asm("jiminy_scroll_bar");
extern W1610Slot *jm_quest_work_buffers asm("jm_quest_work_buffers");
extern W1610Lst *jm_quest_work asm("jm_quest_work");
extern s32 jm_quest_mark_seq_new asm("jm_quest_mark_seq_new");
extern s32 jm_quest_mark_seq_hist asm("jm_quest_mark_seq_hist");
W1610Base *func_002766d0(void) asm("_ZN2Tz6Jiminy9GetSeqTblEv");
s32 func_0028b038(s32) asm("_ZN2Tz6Select12GetSelectTopEv");
void Tz__ScrollBar__SetPos(s32, s32) asm("Tz__ScrollBar__SetPos");
void memset(void *, s32, s32) asm("_Z6memsetjjjj");
void func_00138c10(void *, s32) asm("_ZN2dk6Sprite6setNumEi");
s32 Tz__JmWorldSel__GetId2WorldName(s32, s32) asm("Tz__JmWorldSel__GetId2WorldName");
s32 func_002954e0(s32) asm("_ZN2Tz10JmWorldSel11isWorldOpenEi");
s32 YS__MESSAGE__Get(s32) asm("_Z16YS__MESSAGE__Getjjjj");
s32 Tz__MenuUtil__MakeQuestionStr(s32, void *, s32) asm("Tz__MenuUtil__MakeQuestionStr");
s32 jmquest_is_quest_active(s32) asm("jmquest_is_quest_active");
W1610Rec *obj_type8_entry(s32) asm("obj_type8_entry");
s32 Tz__JmQuest__GetQuestStat(W1610Rec *) asm("Tz__JmQuest__GetQuestStat");
s32 Tz__JmNewInfo__isQuestNew(s32) asm("Tz__JmNewInfo__isQuestNew");
s32 Tz__JmNewInfo__isQuestHist(s32) asm("Tz__JmNewInfo__isQuestHist");
// Refreshes the Journal quest list: one row per quest with world name, title
// (or "???" when unknown) and done state, plus the scroll bar.
void Tz__JmQuest__UpdateList(void) asm("Tz__JmQuest__UpdateList");
void Tz__JmQuest__UpdateList(void)
{
  W1610Base *base = func_002766d0();
  int new_var2;
  s32 new_var;
  s32 idx = func_0028b038(jiminy_list_sel);
  Tz__ScrollBar__SetPos(jiminy_scroll_bar, idx);
  memset(base->name, 0, 640);
  s32 i;
  for (i = 0; i < 10; i++)
  {
    W1610Slot *p = &jm_quest_work_buffers[i];
    func_00138c10(p, 2);
    p->h = 0;
    func_00138c10(base->lay[i], 2);
  }

  s32 n = jm_quest_work->cnt;
  if (n > 10)
  {
    n = 10;
  }
  for (i = 0; i < n; i++)
  {
    s32 a = jm_quest_work->e[idx + i].a;
    W1610Slot *s = &jm_quest_work_buffers[i];
    u8 *buf = base->name[i];
    s32 h;
    if ((jm_quest_work->e[idx + i].b < 0) && (jm_quest_work->e[idx + i].c == 0))
    {
      func_00138c10(s, 102);
      h = (new_var = Tz__JmWorldSel__GetId2WorldName(a, 1));
      if (func_002954e0(a))
      {
        s->h = YS__MESSAGE__Get(h);
      }
      else
      {
        s->h = Tz__MenuUtil__MakeQuestionStr(h, buf, 64);
      }
    }
    else
      if ((jm_quest_work->e[idx + i].b < 0) && (jm_quest_work->e[idx + i].c != 0))
    {
      func_00138c10(s, 104);
      h = jm_quest_work->e[idx + i].c;
      if (jmquest_is_quest_active(h))
      {
        s->h = YS__MESSAGE__Get(h);
      }
      else
      {
        s->h = Tz__MenuUtil__MakeQuestionStr(h, buf, 64);
      }
    }
    else
    {
      h = 106;
      W1610Rec *r = obj_type8_entry(jm_quest_work->e[idx + i].b);
      new_var2 = 107;
      s32 v = Tz__JmQuest__GetQuestStat(r);
      if (v == 2)
      {
        h = new_var2;
      }
      func_00138c10(s, h);
      h = r->id;
      if (v != 3)
      {
        if (s)
        {
          a = YS__MESSAGE__Get(h);
          s->h = a;
        }
        else
        {
          a = YS__MESSAGE__Get(h);
          s->h = a;
        }
      }
      else
      {
        s->h = Tz__MenuUtil__MakeQuestionStr(h, buf, 64);
      }
      if (Tz__JmNewInfo__isQuestNew(jm_quest_work->e[idx + i].b))
      {
        if (Tz__JmNewInfo__isQuestHist(jm_quest_work->e[idx + i].b))
        {
          h = jm_quest_mark_seq_hist;
        }
        else
        {
          h = jm_quest_mark_seq_new;
        }
        func_00138c10(base->lay[i], h);
      }
    }
  }

}
}  // namespace n002a95a8

// 002a9888 (was src/anon/tiny_wrappers_more.cpp)
namespace n002a9888 {
u32 func_00276c50(u32, u32, u32, u32) asm("_Z13func_00276c50jjjj");
u32 jmquest_draw_help_mess(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22jmquest_draw_help_messjjjj");
u32 jmquest_draw_help_mess(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_00276c50(0x000048f6u, 0x00000000u, a2, a3);
}
}  // namespace n002a9888

