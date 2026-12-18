/*
 * System overview: the Journal character dictionary pages (Tz::JmDic).
 * What it does in the game: in Jiminy's Journal, the Characters section lists characters per world;
 *   this file sets up the character info and diagram pages, runs the per-frame control and the zoomed
 *   character view, maps list positions to unlocked worlds, and moves between pages.
 * Main functions: jmdic_setup_chara_info_page, Tz__JmDic__CtrlCharaInfo/CtrlZoom,
 *   SetupDiagramCharaInfo, GetCur2World, MovePage, jmdic_on_select_change.
 * Globals: jiminy_list_sel, jiminy_item_seq, jiminy_item_image, jiminy_layout, tz_menu_priority.
 * Connections: the rest of the Journal menu and the Tz layout, list and image classes.
 */
// Linked unit 0x0029ba88-0x0029cdf8 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include <stdarg.h>
#include "tiny_auto80_solver_structs.hpp"
#include "../tozawa/jm_dic.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../harata/libdk/glow.hpp"

// 0029ba88 (was src/anon/batch_wcx2.cpp)
namespace n0029ba88 {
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
// ---- 0029ba88
extern void* jiminy_list_sel asm("jiminy_list_sel");
extern s8 D_0035f5c4 asm("D_0035f5c4");
s32 select_update_input(void* s) asm("select_update_input");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 Tz__Jiminy__isExistParent(void) asm("Tz__Jiminy__isExistParent");
s32 func_0028acc8_ba88(void* s) asm("func_0028acc8");
s32 Tz__Jiminy__isExistSeqTbl(void) asm("Tz__Jiminy__isExistSeqTbl");
void menu_pad_mask_add(s32 a) asm("menu_pad_mask_add");
s32 func_00287c10(void) asm("func_00287c10");
void Tz__JmDic__LeaveAll(s32 m) asm("Tz__JmDic__LeaveAll");
s32 func_00292630(void) asm("func_00292630");
s32 func_00293200(void) asm("func_00293200");
void func_00276690(s32 a) asm("func_00276690");
void func_002766b0(s32 a) asm("func_002766b0");
void func_00287c30(void) asm("func_00287c30");
void func_0028af18_ba88(void* s, u32 a) asm("func_0028af18");
s32 func_00276358(void) asm("func_00276358");
void Tz__Jiminy__SetParentSeqNum(s32 a, s32 b) asm("Tz__Jiminy__SetParentSeqNum");
void Tz__Jiminy__LoadData(s32 a) asm("Tz__Jiminy__LoadData");
// state_dispatch_0_1_2
void func_002925c0(void) asm("func_002925c0");
void Tz__JmCollection__Setup(void) asm("Tz__JmCollection__Setup");
void Tz__JmDic__SetupWorldSel(void) asm("Tz__JmDic__SetupWorldSel");
void jmdic_setup_chara_info_page(void) asm("jmdic_setup_chara_info_page");
s32 func_00289310_ba88(void* s) asm("func_00289310");
s32 state_is_150(void) asm("state_is_150");
// state_is_150
void Tz__Jiminy__SetLoopMainFrame(void) asm("Tz__Jiminy__SetLoopMainFrame");
void func_00287c90(s32 a) asm("func_00287c90");
void func_0029ecf0_x5029(void) asm("Tz__JmDic__SelCheck");
s32 func_00287df0_ba88(s32 a, s32 b, s32 c, void (*d)(void), s32 e) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32 a) asm("func_00242848");
void Tz__SelHist__FadeOut(s32 a) asm("Tz__SelHist__FadeOut");
// record884_refresh_by_index
void Tz__JmDic__FadeOutAll(void) asm("Tz__JmDic__FadeOutAll");
void Tz__Jiminy__FadeOutHelp(void) asm("Tz__Jiminy__FadeOutHelp");
s32 func_002891e8_ba88(void* s) asm("func_002891e8");
s32 func_0028b038(void* s) asm("func_0028b038");
void func_002765e8(s32 a, s32 b, s32 c) asm("func_002765e8");
void func_00287c00(s32 m) asm("func_00287c00");
void func_00287cc0(s32 s) asm("func_00287cc0");
void func_00287da0(void) asm("func_00287da0");
s32 func_00288040(void) asm("func_00288040");
void global_zero_4dwords(void) asm("global_zero_4dwords");
/*TARGET 0029ba88*/
// global_zero_4dwords

void Tz__JmDic__CtrlCharaSel(void) asm("Tz__JmDic__CtrlCharaSel");
// global_zero_4dwords

void Tz__JmDic__CtrlCharaSel(void) {
    s32 cur = select_update_input(jiminy_list_sel);
    s32 st = func_00287cd0();
    s32 mode = func_00287bc0();
    if (st == 2) {
        if (Tz__Jiminy__isExistParent() || func_0028acc8_ba88(jiminy_list_sel) || Tz__Jiminy__isExistSeqTbl()) {
            if (cur == -1) return;
            menu_pad_mask_add(0);
            Tz__JmDic__LeaveAll(func_00287c10());
            return;
        }
        if (func_00292630()) return;
        if (func_00293200()) return;
        func_00276690(0);
        func_002766b0(1);
        Tz__JmDic__LeaveAll(func_00287c10());
        func_00287c30();
        mode = func_00287bc0();
        func_0028af18_ba88(jiminy_list_sel, 115);
        Tz__Jiminy__SetParentSeqNum(func_00276358(), 0);
        if (mode == 13) {
            Tz__Jiminy__LoadData(13);  // state_dispatch_0_1_2
            func_002925c0();
            func_002766b0(0);
            Tz__JmCollection__Setup();
        } else if (mode == 14) {
            Tz__JmDic__SetupWorldSel();
        } else if (mode == 16 || mode == 19 || mode == 22) {
            D_0035f5c4 = -1;
            jmdic_setup_chara_info_page();
        }
        return;
    }
    if (cur != -1 || func_00289310_ba88(jiminy_list_sel)) {
        if (!state_is_150()) {  // state_is_150
            Tz__Jiminy__SetParentSeqNum(0, 2);
            Tz__Jiminy__SetLoopMainFrame();
        }
    }
    if (st == 0 && state_is_150()) func_00287c90(1);  // state_is_150
    if (!func_00242848(func_00287df0_ba88(cur, func_00289310_ba88(jiminy_list_sel), 1, func_0029ecf0_x5029, 1))) {
        s32 next;
        switch (cur) {
        case -2:
            if (mode == 15) {
                Tz__SelHist__FadeOut(1);  // record884_refresh_by_index
                next = 14;
            } else {
                Tz__SelHist__FadeOut(0);  // record884_refresh_by_index
                next = 13;
            }
            Tz__JmDic__FadeOutAll();
            Tz__Jiminy__FadeOutHelp();
            Tz__Jiminy__SetParentSeqNum(1, 1);
            func_00287c00(next);
            func_00287cc0(2);
            break;
        case -4:
            func_00287da0();
            break;
        case -1:
            break;
        default: {
            if (mode == 15) next = 16;
            else next = mode == 18 ? 19 : 22;
            Tz__JmDic__FadeOutAll();
            Tz__Jiminy__FadeOutHelp();
            s32 a = func_002891e8_ba88(jiminy_list_sel);
            func_002765e8(15, a, func_0028b038(jiminy_list_sel));
            Tz__Jiminy__SetParentSeqNum(0, 1);
            func_00287c00(next);
            func_00287cc0(2);
            break;
        }
        }
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n0029ba88
#undef QCOPY

// 0029be08 (was src/anon/perm_0029be08.cpp)
namespace n0029be08 {
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
struct Lst29be08
{
  u8 pad[5];
  s8 count;
  u8 pad2[2];
  s16 ids[1];
};
struct Obj29be08
{
  u8 pad[420];
  u32 f420;
  u8 pad2[4];
  s32 f428;
  u8 pad3[4];
  void *f436;
};
extern s32 tz_menu_priority asm("tz_menu_priority");
extern s32 jiminy_item_seq asm("jiminy_item_seq");
extern s32 jiminy_item_image asm("jiminy_item_image");
extern s32 jiminy_layout asm("jiminy_layout");
union G29be08
{
  void *p;
  u8 c;
};
extern G29be08 jiminy_list_sel asm("jiminy_list_sel");
extern Lst29be08 *jm_dic_work asm("jm_dic_work");
void *func_00276348(void) asm("func_00276348");
void *func_002766d0(void) asm("func_002766d0");
void func_00293d80(s32 a) asm("func_00293d80");
void jmdic_set_gra_fname(void) asm("jmdic_set_gra_fname");
void func_0029dd60(void) asm("func_0029dd60");
void Tz__Jiminy__CreateCover(void) asm("Tz__Jiminy__CreateCover");
void func_0028d8c0(void *w, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g) asm("func_0028d8c0");
void func_00139620(void *w) asm("func_00139620");
void func_0028dcc0(void *a, void *b) asm("func_0028dcc0");
void Tz__Select__SetItem(void *s, s32 a, s32 b, s32 c, s32 d, s32 e, s16 *f, s16 *g) asm("Tz__Select__SetItem");
Obj29be08 *func_002891b8(void *s, s32 a) asm("func_002891b8");
void func_001395f8(void *o) asm("func_001395f8");
void Tz__JmDic__CreateCharaInfo(void) asm("Tz__JmDic__CreateCharaInfo");
void Tz__JmDic__ChkScrollMark(void) asm("Tz__JmDic__ChkScrollMark");
void func_00276690(s32 a) asm("func_00276690");
void func_0028af28(void *s, s32 a) asm("func_0028af28");
u8 *func_00294000(s32 a) asm("func_00294000");
s32 test_bit_global_array(u8 *p) asm("test_bit_global_array");
u32 func_0028af88(void *s) asm("func_0028af88");
void func_0028af18(void *s, u32 a) asm("func_0028af18");
void func_0028b1e8(void *s, s32 a) asm("func_0028b1e8");
unsigned short glow_menu_create(void) asm("glow_menu_create");
void Tz__JmDic__UpdateHelpMess(void) asm("Tz__JmDic__UpdateHelpMess");
void func_00287cc0(s32 a) asm("func_00287cc0");
void Tz__JmDic__DrawMess(void) asm("Tz__JmDic__DrawMess");
// Sets up the character info page of the Journal Characters section: loads the picture
// file, creates the cover and the text list for the selected character and the scroll
// marks.
/*TARGET 0029be08*/
void jmdic_setup_chara_info_page(void) asm("jmdic_setup_chara_info_page");
void jmdic_setup_chara_info_page(void)
{
  s16 c[2][4];
  s32 i;
  s32 j;
  s32 n;
  s32 m;
  void *o = func_00276348();
  void *w = func_002766d0();
  u8 *t;
  u32 fl;
  for (i = 0; i < 2; i++)
  {
    for (j = 0; j < 4; j++)
    {
      c[i][j] = 2;
    }

  }

  m = tz_menu_priority - 1;
  func_00293d80(5101);
  jmdic_set_gra_fname();
  func_0029dd60();
  Tz__Jiminy__CreateCover();
  n = 0;
  func_0028d8c0(w, m, jiminy_item_seq, jiminy_item_image, jiminy_layout, 75, -1, 0);
  func_00139620(w);
  func_0028dcc0(w, o);
  Tz__Select__SetItem(jiminy_list_sel.p, 0, jiminy_item_seq, jiminy_item_image, jiminy_layout, -1, c[0], c[1]);
  func_00139620(func_002891b8(jiminy_list_sel.p, 0));
  func_0028dcc0(func_002891b8(jiminy_list_sel.p, 0), w);
  func_002891b8(jiminy_list_sel.p, 0)->f428 = 3;
  func_002891b8(jiminy_list_sel.p, 0)->f420 = 0x60000008;
  func_002891b8(jiminy_list_sel.p, 0)->f436 = (void *) Tz__JmDic__DrawMess;
  func_001395f8(func_002891b8(jiminy_list_sel.p, 0));
  Tz__JmDic__CreateCharaInfo();
  Tz__JmDic__ChkScrollMark();
  func_00276690(1);
  func_0028af28(jiminy_list_sel.p, 16);
  t = func_00294000(3) + 16;
  for (i = 0; i < jm_dic_work->count; i++)
  {
    if (test_bit_global_array(t + (jm_dic_work->ids[i] * 36)))
    {
      n++;
    }
  }

  fl = func_0028af88(jiminy_list_sel.p);
  if (n >= 2)
  {
    fl |= 0xc000;
  }
  func_0028af18(jiminy_list_sel.p, fl | 0x200);
  func_0028b1e8(jiminy_list_sel.p, 0);
  glow_menu_create();
  Tz__JmDic__UpdateHelpMess();
  func_00287cc0(0);
}
}  // namespace n0029be08

// 0029c098 (was src/anon/perm_0029c098.cpp)
namespace n0029c098 {
typedef signed char s8;
typedef signed int s32;
s32 func_00287cd0(void) asm("func_00287cd0");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 select_update_input(void *) asm("select_update_input");
s32 jmdic_is_exist_row_obj(s32) asm("jmdic_is_exist_row_obj");
void Tz__JmDic__CreateCharaObj(s32) asm("Tz__JmDic__CreateCharaObj");
s32 func_00287c10(void) asm("func_00287c10");
s32 Tz__Jiminy__isExistParent(void) asm("Tz__Jiminy__isExistParent");
s32 func_0028acc8(void *) asm("func_0028acc8");
s32 Tz__Jiminy__isExistSeqTbl(void) asm("Tz__Jiminy__isExistSeqTbl");
s32 jm_dic_chara_any_registered(void) asm("jm_dic_chara_any_registered");
s32 func_00292630(void) asm("func_00292630");
void Tz__JmDic__CrearCharaObj(void) asm("Tz__JmDic__CrearCharaObj");
void func_00276690(s32) asm("func_00276690");
void func_002766b0(s32) asm("func_002766b0");
void Tz__JmDic__LeaveAll(s32) asm("Tz__JmDic__LeaveAll");
s32 func_00276358(void) asm("func_00276358");
void Tz__Jiminy__SetParentSeqNum(s32, s32) asm("Tz__Jiminy__SetParentSeqNum");
void func_00287c30(void) asm("func_00287c30");
long long func_0028af18(void *, s32) asm("func_0028af18");
void func_0028b1e8(void *, s32) asm("func_0028b1e8");
void func_0029e9d0(void) asm("func_0029e9d0");
void func_00287bd0(s32, s32) asm("func_00287bd0");
s32 func_00276638(s32) asm("func_00276638");
void Tz__JmDiagram__Setup(s32) asm("Tz__JmDiagram__Setup");
void Tz__JmDic__SetupCharaSel(void) asm("Tz__JmDic__SetupCharaSel");
void jmdic_setup_chara_info_page(void) asm("jmdic_setup_chara_info_page");
void Tz__JmDic__SetupZoom(void) asm("Tz__JmDic__SetupZoom");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
void jmdic_row_obj_call_slot20(s32) asm("jmdic_row_obj_call_slot20");
void Tz__JmDic__UpdateGra(void) asm("Tz__JmDic__UpdateGra");
s32 func_00289310(void *) asm("func_00289310");
s32 state_is_150(void) asm("state_is_150");
void Tz__Jiminy__SetLoopMainFrame(void) asm("Tz__Jiminy__SetLoopMainFrame");
void func_00287c90(s32) asm("func_00287c90");
s32 Tz__MenuBase__PadSE(s32, s32, s32, void (*)(void), s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
void Tz__JmDic__SelCheck(void) asm("Tz__JmDic__SelCheck");
void func_00287da0(void) asm("func_00287da0");
void Tz__JmDic__MovePage(s32) asm("Tz__JmDic__MovePage");
void Tz__JmDic__FadeOutAll(void) asm("Tz__JmDic__FadeOutAll");
void func_00287c00(s32) asm("func_00287c00");
void func_00287cc0(s32) asm("func_00287cc0");
void jmdic_row_fade_out(s32) asm("jmdic_row_fade_out");
void Tz__Jiminy__FadeOutHelp(void) asm("Tz__Jiminy__FadeOutHelp");
s32 func_00288040(void) asm("func_00288040");
void global_zero_4dwords(void) asm("global_zero_4dwords");
extern void *jiminy_list_sel asm("jiminy_list_sel");
extern s8 D_0035f5c4 asm("D_0035f5c4");
// Per-frame control of the Journal character page: builds the character list,
// handles moving between characters, zoom and leaving back to the parent page.
/*TARGET 0029c098*/
void Tz__JmDic__CtrlCharaInfo(void) asm("Tz__JmDic__CtrlCharaInfo");
void Tz__JmDic__CtrlCharaInfo(void)
{
  s32 r;
  s32 mode;
  s32 st;
  s32 k;
  s32 i;
  s32 busy;
  mode = func_00287cd0();
  st = func_00287bc0();
  if (mode == 2)
  {
    r = -1;
  }
  else
  {
    r = select_update_input(jiminy_list_sel);
  }
  if ((mode != 2) && (!jmdic_is_exist_row_obj(0)))
  {
    Tz__JmDic__CreateCharaObj(0);
  }
  if (mode == 2)
  {
    k = func_00287c10();
    if (((k == 17) || (k == 20)) || (k == 23))
    {
      busy = 0;
    }
    else
    {
      busy = 0;
      if (((Tz__Jiminy__isExistParent() || func_0028acc8(jiminy_list_sel)) || Tz__Jiminy__isExistSeqTbl()) || jm_dic_chara_any_registered())
      {
        busy = 1;
      }
    }
    if (!busy)
    {
      for (i = 0; i < 2; i++)
      {
        if (jmdic_is_exist_row_obj(i))
        {
          goto busy;
        }
      }

      if (func_00292630())
      {
        return;
      }
      Tz__JmDic__CrearCharaObj();
      func_00276690(0);
      func_002766b0(1);
      if (((k != 17) && (k != 20)) && (k != 23))
      {
        Tz__JmDic__LeaveAll(func_00287c10());
        Tz__Jiminy__SetParentSeqNum(func_00276358(), 0);
      }
      func_00287c30();
      busy = func_00287bc0();
      func_0028af18(jiminy_list_sel, 115);
      func_0028b1e8(jiminy_list_sel, 1);
      if (((busy == 15) || (busy == 18)) || (busy == 21))
      {
        func_0029e9d0();
        if (D_0035f5c4 > 0)
        {
          func_00287bd0(D_0035f5c4, 0);
          Tz__JmDiagram__Setup(func_00276638(15));
        }
        else
        {
          Tz__JmDic__SetupCharaSel();
        }
        D_0035f5c4 = -1;
      }
      else
        if (((busy == 16) || (busy == 19)) || (busy == 22))
      {
        Tz__Jiminy__SetParentSeqNum(func_00276358(), 0);
        jmdic_setup_chara_info_page();
      }
      else
        if (((busy == 17) || (busy == 20)) || (busy == 23))
      {
        Tz__JmDic__SetupZoom();
      }
      return;
    }
    busy:
    if (r != (-1))
    {
      menu_pad_mask_add(0);
      if (((k == 17) || (k == 20)) || (k == 23))
      {
        for (i = 0; i < 2; i++)
        {
          jmdic_row_obj_call_slot20(i);
        }

      }
      else
      {
        Tz__JmDic__LeaveAll(func_00287c10());
      }
    }

    return;
  }
  Tz__JmDic__UpdateGra();
  if (((r != (-1)) || func_00289310(jiminy_list_sel)) && (!state_is_150()))
  {
    Tz__Jiminy__SetParentSeqNum(0, 2);
    Tz__Jiminy__SetLoopMainFrame();
  }
  if ((mode == 0) && state_is_150())
  {
    func_00287c90(1);
  }
  if (!func_00242848(Tz__MenuBase__PadSE(r, func_00289310(jiminy_list_sel), 1, Tz__JmDic__SelCheck, 1)))
  {
    switch (r)
    {
      case -4:
        func_00287da0();
        break;

      case -1:
        break;

      case -11:

      case -10:
        Tz__JmDic__MovePage(r);
        Tz__JmDic__FadeOutAll();
        Tz__Jiminy__SetParentSeqNum(r != (-10), 1);
        func_00287c00(func_00287bc0());
        func_00287cc0(2);
        break;

      case -6:
        k = 17;
        if (st != 16)
      {
        k = (st == 19) ? (20) : (23);
      }
        jmdic_row_fade_out(0);
        Tz__Jiminy__FadeOutHelp();
        func_00287c00(k);
        func_00287cc0(2);
        break;

      case -2:
        k = 15;
        if (st != 16)
      {
        k = (st == 19) ? (18) : (21);
      }
        Tz__JmDic__FadeOutAll();
        Tz__Jiminy__FadeOutHelp();
        Tz__Jiminy__SetParentSeqNum(1, 1);
        func_00287c00(k);
        func_00287cc0(2);
        break;

    }

  }
  if (func_00288040())
  {
    global_zero_4dwords();
  }
}
}  // namespace n0029c098

// 0029c568 (was src/anon/batch_w1589.cpp)
namespace n0029c568 {
void func_0029dfc0(void) asm("func_0029dfc0");
void Tz__JmDic__CreateCharaObj(s32) asm("Tz__JmDic__CreateCharaObj");
void func_00276690(s32) asm("func_00276690");
u32 func_0028af88(s32) asm("func_0028af88");
void func_0028af18(s32, u32) asm("func_0028af18");
void func_00287cc0(s32) asm("func_00287cc0");
extern s32 jiminy_list_sel asm("jiminy_list_sel");
/*TARGET 0029c568*/
// 0x002799b0: definition moved into src/anon/unit_002793b0.cpp

void Tz__JmDic__SetupZoom(void) asm("Tz__JmDic__SetupZoom");
// 0x002799b0: definition moved into src/anon/unit_002793b0.cpp

void Tz__JmDic__SetupZoom(void)
{
    func_0029dfc0();
    Tz__JmDic__CreateCharaObj(1);
    func_00276690(1);
    func_0028af18(jiminy_list_sel, ((func_0028af88(jiminy_list_sel) & ~0x50) | 0x30000) & ~3);
    func_00287cc0(0);
}
}  // namespace n0029c568

// 0029c5c8 (was src/anon/batch_w3725.cpp)
namespace n0029c5c8 {
struct S29c { u8 p0[5]; s8 b5; };
extern s32 jiminy_list_sel asm("jiminy_list_sel");
extern S29c* jm_dic_work asm("jm_dic_work");
s32 select_update_input(s32) asm("select_update_input");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 jmdic_is_exist_row_obj(s32) asm("jmdic_is_exist_row_obj");
void Tz__JmDic__CreateCharaObj(s32) asm("Tz__JmDic__CreateCharaObj");
s32 func_00292630(void) asm("func_00292630");
void Tz__JmDic__CrearCharaObj(void) asm("Tz__JmDic__CrearCharaObj");
void func_00287c30(void) asm("func_00287c30");
s32 func_0028af18(s32, s32) asm("func_0028af18");
void func_0028af28(s32, s32) asm("func_0028af28");
s32 func_0028af88(s32) asm("func_0028af88");
void func_0028b1e8(s32, s32) asm("func_0028b1e8");
s32 func_0028afa8(s32) asm("func_0028afa8");
void Tz__Select__SetPageMode(s32, s32) asm("Tz__Select__SetPageMode");
void set_field28_half(s32, s32) asm("set_field28_half");
void Tz__JmDic__UpdateHelpMess(void) asm("Tz__JmDic__UpdateHelpMess");
void func_00287cc0(s32) asm("func_00287cc0");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
void jmdic_row_obj_call_slot20(s32) asm("jmdic_row_obj_call_slot20");
s32 func_00289310(s32) asm("func_00289310");
s32 jmdic_is_base_win_loop(void) asm("jmdic_is_base_win_loop");
void jmdic_set_base_win_loop(void) asm("jmdic_set_base_win_loop");
void func_00287c90(s32) asm("func_00287c90");
void func_00242618(s32, s32) asm("func_00242618");
void jmdic_fade_out_base_win(void) asm("jmdic_fade_out_base_win");
void jmdic_row_fade_out(s32) asm("jmdic_row_fade_out");
void func_00287c00(s32) asm("func_00287c00");
void Tz__JmDic__ZoomYrot(s32) asm("Tz__JmDic__ZoomYrot");
s32 func_00288040(void) asm("func_00288040");
void global_zero_4dwords(void) asm("global_zero_4dwords");
// Control loop of the zoomed character view in the Journal Characters page: moves
// between characters, creating and clearing their objects, and leaves the zoom on
// cancel.
/*TARGET 0029c5c8*/
void Tz__JmDic__CtrlZoom(void) asm("Tz__JmDic__CtrlZoom");
void Tz__JmDic__CtrlZoom(void)
{
    s32 r = select_update_input(jiminy_list_sel);
    s32 mode = func_00287cd0();
    s32 m = func_00287bc0();
    s32 i;
    if (mode != 2 && !jmdic_is_exist_row_obj(1)) { if (r == -1) Tz__JmDic__CreateCharaObj(1); else if (r == -2) Tz__JmDic__CreateCharaObj(1); else Tz__JmDic__CreateCharaObj(1); }
    if (__builtin_expect(mode == 2, 1)) {
        for (i = 0; i < 2; i++)
            if (jmdic_is_exist_row_obj(i)) goto found;
        if (func_00292630()) return;
        Tz__JmDic__CrearCharaObj();
        func_00287c30();
        m = func_00287bc0();
        func_0028af18(jiminy_list_sel, 115);
        if (m == 16 || m == 19 || m == 22) {
            s32 f;
            func_0028af28(jiminy_list_sel, 16);
            f = func_0028af88(jiminy_list_sel);
            if (jm_dic_work->b5 >= 2) f |= 0xc000;
            func_0028af18(jiminy_list_sel, f | 0x200);
            func_0028b1e8(jiminy_list_sel, 0);
            if (func_0028afa8(jiminy_list_sel) >= 2) {
                Tz__Select__SetPageMode(jiminy_list_sel, 1);
                set_field28_half(jiminy_list_sel, 7);
            }
            Tz__JmDic__UpdateHelpMess();
            func_00287cc0(0);
        }
        return;
    found:
        if (r != -1) {
            menu_pad_mask_add(0);
            for (i = 0; i < 2; i++) jmdic_row_obj_call_slot20(i);
        }
    } else {
        if ((r != -1 || func_00289310(jiminy_list_sel)) && !jmdic_is_base_win_loop()) jmdic_set_base_win_loop();
        if (mode == 0 && jmdic_is_base_win_loop()) func_00287c90(1);
        if (r == -2) func_00242618(3, 1);
        switch (r) {
        case -2: {
            s32 id = 16;
            if (m != 17) id = (m != 17) ? 22 : 16;
            jmdic_fade_out_base_win();
            jmdic_row_fade_out(1);
            func_00287c00(id);
            func_00287cc0(2);
            break;
        }
        case -11: case -10: case -9: case -8: case -7: case -6: case -5: case -4: case -3: case -1:
            break;
        case -13:
        case -12:
            Tz__JmDic__ZoomYrot(r);
            break;
        }
        if (func_00288040()) global_zero_4dwords();
    }
}
}  // namespace n0029c5c8

// 0029c880 (was src/anon/batch_w87.cpp)
namespace n0029c880 {
// 0x002864f8: definition moved into src/anon/unit_002853b8.cpp

// ---- 0x29c880 ----
union GB { u8* p; u16 h; u32 u; };
extern u8 D_0035f5c4 asm("D_0035f5c4");
extern GB jm_dic_work asm("jm_dic_work");
u8* func_00276568(void) asm("func_00276568");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void jmdic_set_gra_fname(void) asm("jmdic_set_gra_fname");
void func_002765e8(s32, s32, s32) asm("func_002765e8");
void jmdic_setup_chara_info_page(void) asm("jmdic_setup_chara_info_page");
// Sets up the Journal character diagram page for character list `p` and page kind `k`:
// copies the character ids, sets the picture file name and the scroll range.
/*TARGET 0029c880*/
void Tz__JmDic__SetupDiagramCharaInfo(s8* p, s32 k) asm("Tz__JmDic__SetupDiagramCharaInfo");
void Tz__JmDic__SetupDiagramCharaInfo(s8* p, s32 k) {
    D_0035f5c4 = k;
    jm_dic_work.p[5] = p[0];
    u8* o = jm_dic_work.p;
    o[4] = k == 6 ? *func_00276568() : 16;
    for (s32 i = 0; i < p[0]; i++) ((u16*)(jm_dic_work.p + 8))[i] = *(u16*)(p + 80 + i * 8);
    func_00287bd0(16, 0);
    jmdic_set_gra_fname();
    s32 a = p[1];
    s32 b = 0;
    if (a >= 10) { b = a - 9; a = 9; }
    func_002765e8(15, a, b);
    jmdic_setup_chara_info_page();
}
}  // namespace n0029c880

// 0029c958 (was src/anon/batch_w50.cpp)
namespace n0029c958 {
s32 func_002954e0(s32) asm("func_002954e0");
s32 func_00276c18(void) asm("func_00276c18");
extern u32* jm_dic_work asm("jm_dic_work");
/*TARGET 0029c958*/
// 0x00288c58: definition moved into src/anon/unit_00288b00.cpp

void jmdic_build_world_mask(void) asm("jmdic_build_world_mask");
// 0x00288c58: definition moved into src/anon/unit_00288b00.cpp

void jmdic_build_world_mask(void) {
    u32 mask = 0;
    for (s32 i = 0; i < 15; i++) {
        if (func_002954e0(i) || func_00276c18()) mask |= 1 << (i + 1);
    }
    mask |= 1;
    *jm_dic_work = mask;
}
}  // namespace n0029c958

// 0029c9d8 (was src/anon/batch_w46.cpp)
namespace n0029c9d8 {
// 0x00293148: definition moved into src/anon/unit_00292e60.cpp

// ---- 0029c9d8
s32 func_0028b040(u32) asm("func_0028b040");
extern u32 jiminy_list_sel asm("jiminy_list_sel");
extern s32* jm_dic_work asm("jm_dic_work");
// Converts a Journal list index to the world number, counting only unlocked worlds (16
// for the first entry).
/*TARGET 0029c9d8*/
s32 Tz__JmDic__GetCur2World(s32 n) asm("Tz__JmDic__GetCur2World");
s32 Tz__JmDic__GetCur2World(s32 n) {
    if (n < 0) n = func_0028b040(jiminy_list_sel);
    s32 m = *jm_dic_work;
    s32 c = 0;
    s32 i;
    for (i = 0; i < 19; i++) {
        if ((u8)((m >> i) & 1)) {
            if (c == n) break;
            c++;
        }
    }
    return i ? i - 1 : 16;
}
}  // namespace n0029c9d8

// 0029ca50 (was src/anon/batch_w2441_nsa.cpp)
namespace n0029ca50 {
struct W2441Ent { s8 slot; u8 f1; u8 pad[14]; };
struct W2441Hdr { u8 h[16]; W2441Ent e[1]; };
W2441Hdr* func_00294000(s32) asm("func_00294000");
struct W1595Ent { s8 kind; u8 pad[35]; };
struct W1595Hdr { s32 a, b, count, c; W1595Ent e[1]; };
struct W1595List { s32 a; s8 kind; u8 n; u16 pad; s16 list[1]; };
s32 test_bit_global_array(W1595Ent*) asm("test_bit_global_array");
s32 func_00276c18() asm("func_00276c18");
extern W1595List* jm_dic_work asm("jm_dic_work");
/*TARGET 0029ca50*/
// 0x002ac678: definition moved into src/anon/unit_002a99c8.cpp

void Tz__JmDic__GetCharaIdx(void) asm("Tz__JmDic__GetCharaIdx");
// 0x002ac678: definition moved into src/anon/unit_002a99c8.cpp

void Tz__JmDic__GetCharaIdx(void) { s32 i = 0; s32 n = 0; W1595Hdr* h = (W1595Hdr*)func_00294000(3); s8 k = jm_dic_work->kind; W1595Ent* base = h->e;
 for (; i < h->count; i++) { W1595Ent* e = &base[i]; if (e->kind != k) continue; if (!test_bit_global_array(e) && !func_00276c18()) continue; jm_dic_work->list[n++] = i; }
 jm_dic_work->n = n; }
}  // namespace n0029ca50

// 0029cb28 (was src/anon/batch_w110.cpp)
namespace n0029cb28 {
struct IdList { u8 pad[5]; s8 count; u8 pad6[2]; s16 ids[1]; };
extern IdList* jm_dic_work asm("jm_dic_work");
u8* func_00294000(s32) asm("func_00294000");
s32 func_00276638(s32) asm("func_00276638");
s32 func_00276620(s32) asm("func_00276620");
s32 test_bit_global_array(u8*) asm("test_bit_global_array");
// test_bit_global_array
void func_002765e8(s32, s32, s32) asm("func_002765e8");
void Tz__JmDic__UpdateNewMark(void) asm("Tz__JmDic__UpdateNewMark");
/*TARGET 0029cb28*/
// Moves the list cursor to the next/previous usable entry (wrapping) and scrolls the 10-row window.
void Tz__JmDic__MovePage(s32 dir) asm("Tz__JmDic__MovePage");
// Moves the list cursor to the next/previous usable entry (wrapping) and scrolls the 10-row window.
void Tz__JmDic__MovePage(s32 dir) {
    u8* base = func_00294000(3) + 16;
    s32 cur = func_00276638(15);
    s32 top = func_00276620(15);
    s32 i;
    if (dir == -10) {
        for (i = cur + 1; i < jm_dic_work->count; i++)
            if (test_bit_global_array(base + jm_dic_work->ids[i] * 36)) break;
        if (i >= jm_dic_work->count) {
            for (i = 0; i < cur; i++)
                if (test_bit_global_array(base + jm_dic_work->ids[i] * 36)) break;
        }
        if (i < jm_dic_work->count) {
            cur = i;
        } else {
            cur = 0;
            top = 0;
        }
    } else {
        for (i = cur - 1; i >= 0; i--)
            if (test_bit_global_array(base + jm_dic_work->ids[i] * 36)) break;
        if (i < 0) {
            for (i = jm_dic_work->count - 1; cur < i; i--)
                if (test_bit_global_array(base + jm_dic_work->ids[i] * 36)) break;
        }
        cur = i;
        if (i < 0) {
            cur = jm_dic_work->count - 1;
            top = jm_dic_work->count - 11;
        }
    }
    if (cur - top >= 10) top += cur - top - 9;
    else if (cur - top < 0) top += cur - top;
    func_002765e8(15, cur - top, top);
    Tz__JmDic__UpdateNewMark();
}
}  // namespace n0029cb28

// 0029cd70 (was src/anon/batch_w1591.cpp)
namespace n0029cd70 {
s32 func_00289310(s32) asm("func_00289310");
void Tz__JmDic__UpdateWorldSel() asm("Tz__JmDic__UpdateWorldSel");
void Tz__JmDic__UpdateCharaSel() asm("Tz__JmDic__UpdateCharaSel");
void Tz__JmDic__UpdateNewMark() asm("Tz__JmDic__UpdateNewMark");
void Tz__JmDic__ChkScrollMark() asm("Tz__JmDic__ChkScrollMark");
// Journal dictionary: updates the right page when the selection of a given list changes.
/*TARGET 0029cd70*/
void jmdic_on_select_change(s32 a0, s32 a1) asm("jmdic_on_select_change");
void jmdic_on_select_change(s32 a0, s32 a1) {
    if (func_00289310(a0) == 0) return;
    switch (a1) {
    case 14: Tz__JmDic__UpdateWorldSel(); return;
    case 15: case 18: case 21: Tz__JmDic__UpdateCharaSel(); Tz__JmDic__UpdateNewMark(); return;
    case 16: case 19: case 22: Tz__JmDic__ChkScrollMark(); return;
    }
}
}  // namespace n0029cd70

