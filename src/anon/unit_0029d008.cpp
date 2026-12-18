/*
 * System overview: Journal character pages (Tz::JmDic) and Ansem reports (Tz::JmAnsem).
 * What it does in the game: the Characters section of Jiminy's Journal: the list per world,
 * loading each character picture, the 3D character model with zoom and Y rotation, info text,
 * help text and "new" marks; also the Ansem Reports list. Has the glow effect used by menus.
 * Main classes: Tz::JmDic (SetupCharaInfo, CreateCharaObj/CrearCharaObj, RequestGraLoad/ChkGraLoad,
 * UpdateGra, UpdateCharaSel, SelCheck, ZoomYrot, UpdateNewMark, UpdateHelpMess, DrawMess);
 * Tz::JmAnsem (Init, SetupTop, UpdateTopList, GetHaveReport, LeaveAll); dk::Glow menu
 * create/destroy.
 * Globals: the dictionary work at 0x35f5b6-0x35f5c0.
 * Connections: Tz::JMData::MakeFname, Tz::Jiminy::CreateCover, the new-info flags in
 * unit_002a99c8.cpp.
 */
// Linked unit 0x0029d008-0x0029f220 (one namespace per old matched source; class methods in their own namespace).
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
#include "unit_0029d008_structs.hpp"

// 0029d008 (was src/anon/perm_0029d008.cpp)
namespace n0029d008 {
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
struct E29d
{
  u8 pad[4];
  u16 h4;
  u16 msg;
  u8 pad8[8];
  u16 flags;
  u8 pad12[0x12];
};
struct G29d
{
  u8 pad[4];
  s8 b4;
  s8 cnt;
  u16 pad6;
  s16 ids[(0x108 - 8) / 2];
  char names[10][64];
};
struct I29d
{
  u8 pad[0x198];
  void *name;
};
extern G29d *jm_dic_work asm("jm_dic_work");
extern s32 jiminy_list_sel asm("jiminy_list_sel");
extern s32 jiminy_scroll_bar asm("jiminy_scroll_bar");
extern s32 D_00374ad0 asm("D_00374ad0");
extern s32 D_00374ad4 asm("D_00374ad4");
u8 *func_002766d0(void) asm("_ZN2Tz6Jiminy9GetSeqTblEv");
u8 *func_00294000(s32) asm("_ZN2Tz6JmInfo7GetDataEi");
void func_00138c10(void *, s32) asm("_ZN2dk6Sprite6setNumEi");
s32 func_0028b038(s32) asm("_ZN2Tz6Select12GetSelectTopEv");
void Tz__ScrollBar__SetPos(s32, s32) asm("Tz__ScrollBar__SetPos");
I29d *func_002891b8(s32, s32) asm("_ZN2Tz6Select10GetItemPtrEi");
void *YS__MESSAGE__Get(u32) asm("_Z16YS__MESSAGE__Getjjjj");
s32 func_0028afa8(s32) asm("_ZN2Tz6Select12GetSelectMaxEv");
s32 test_bit_global_array(E29d *) asm("test_bit_global_array");
u32 Tz__JmWorldSel__GetId2WorldName(s32, s32) asm("Tz__JmWorldSel__GetId2WorldName");
void *message_format(void *, char *, s32, void *) asm("message_format");
void func_002595e8(char *, void *) asm("_ZN2Tz6CmComm11CopyMessageEPcPKN2YS7MESSAGEE");
void *YS__MESSAGE__get_line_length(void *) asm("YS__MESSAGE__get_line_length");
void Tz__MenuUtil__MakeQuestionStr_2(char *, void *) asm("Tz__MenuUtil__MakeQuestionStr_2");
s32 Tz__JmNewInfo__isCharaNew(u32) asm("Tz__JmNewInfo__isCharaNew");
s32 Tz__JmNewInfo__isCharaHist(u32) asm("Tz__JmNewInfo__isCharaHist");
// Refreshes the Journal character list rows for the current world: names (or
// "???" when not met), "new" marks and the scroll bar.
/*TARGET 0029d008*/
void Tz__JmDic__UpdateCharaSel(void) asm("Tz__JmDic__UpdateCharaSel");
void Tz__JmDic__UpdateCharaSel(void)
{
  char buf[64];
  s32 i;
  s32 k;
  s32 n;
  s32 top;
  s32 t;
  u8 *base = func_002766d0();
  u32 tbl = (u32) (func_00294000(3) + 0x10);
  for (i = 0; i < 10; i++)
  {
    func_00138c10((base + 0xa998) + (i * 0x198), 2);
  }

  top = func_0028b038(jiminy_list_sel);
  Tz__ScrollBar__SetPos(jiminy_scroll_bar, top);
  if (jm_dic_work->cnt == 0)
  {
    func_002891b8(jiminy_list_sel, 0)->name = YS__MESSAGE__Get(0x36b3);
  }
  k = 0;
  n = func_0028afa8(jiminy_list_sel);
  if (n >= 11)
  {
    n = 10;
  }
  for (i = 0; (i < jm_dic_work->cnt) && (k < n); i++)
  {
    if (i < top)
    {
      continue;
    }
    s32 idx = jm_dic_work->ids[i];
    E29d *e = (E29d *) ((idx * 0x24) + tbl);
    t = e->msg;
    s32 r = test_bit_global_array(e);
    if (r)
    {
      if (e->flags & 0x400)
      {
        void *m = YS__MESSAGE__Get(t);
        t = k << 6;
        message_format(m, (((char *) jm_dic_work) + t) + 0x108, 64, YS__MESSAGE__Get(Tz__JmWorldSel__GetId2WorldName(jm_dic_work->b4, 1)));
      }
      else
      {
        void *m = YS__MESSAGE__Get(t);
        t = k << 6;
        func_002595e8((((char *) jm_dic_work) + t) + 0x108, m);
      }
    }
    else
    {
      void *m;
      if (e->flags & 0x400)
      {
        void *mm = YS__MESSAGE__Get(t);
        m = message_format(mm, buf, 64, YS__MESSAGE__Get(Tz__JmWorldSel__GetId2WorldName(jm_dic_work->b4, 1)));
      }
      else
      {
        m = YS__MESSAGE__Get(t);
      }
      t = k << 6;
      jm_dic_work = jm_dic_work;
      Tz__MenuUtil__MakeQuestionStr_2((((char *) jm_dic_work) + t) + 0x108, YS__MESSAGE__get_line_length(m));
    }
    func_002891b8(jiminy_list_sel, k)->name = (((char *) jm_dic_work) + t) + 0x108;
    if (r)
    {
      E29d *e2 = (E29d *) ((idx * 0x24) + tbl);
      if (Tz__JmNewInfo__isCharaNew(e2->h4))
      {
        if (Tz__JmNewInfo__isCharaHist(e2->h4))
        {
          t = D_00374ad4;
        }
        else
        {
          t = D_00374ad0;
        }
        func_00138c10((base + (k * 0x198)) + 0xa998, t);
      }
    }
    k++;
  }

}
}  // namespace n0029d008

// 0029d318 (was src/anon/batch_w3704_nsa.cpp)
namespace n0029d318 {
// u8 member: these u16 accesses may alias any store (the original was built without strict aliasing)
union W1650H { u16 v; u8 c; };
// 0x1b4-byte layout sprite (init by func_0028d980)
struct W1650Spr { u8 pad0[0x18]; u8 sub[0x180]; s32 x198; u8 pad19c[8]; u32 x1a4; s32 x1a8; s32 x1ac; s32 x1b0; };
// 0x198-byte layout element (init by func_0028d8c0)
struct W1650Lay { u8 pad0[0x198]; };
struct W1650Panel {
    W1650Spr a[4];      // 0x0000
    W1650Spr item[5];   // 0x06d0
    W1650Spr cnt[5];  // 0x0f54
    W1650Lay d[2];      // 0x17d8
    W1650H x1b08;
    char num[8];        // 0x1b0a
    char nums[5][8];    // 0x1b12
    s8 x1b3a;
    s8 x1b3b;
};
struct W1650Work { u8 pad0[0x18]; u8 sub[0x318]; W1650Lay x330; u8 pad4c8[0x110a0 - 0x4c8]; char names[10][64]; };
struct W1650List { u8 pad0[4]; s8 x4; s8 count; u8 pad6[2]; s16 ids[0x80]; char name[64]; };
struct W1650Ent { u8 pad0[2]; s8 x2; u8 pad3[3]; u16 x6; u16 x8; W1650H xa; u16 xc; u8 pade[2]; W1650H flags; };
struct W1650Item { u8 pad0[8]; s32 x8; };
struct W1650Tbl { u16 x0; u16 ids[5]; };
struct W1650Def { u8 pad0[0x4c]; u16 x4c; };
void* func_002766d0(void) asm("func_002766d0");
s32 func_00276638(s32) asm("func_00276638");
W1650Ent* jmdic_info3_entry(s32) asm("jmdic_info3_entry");
void* func_00276348(void) asm("func_00276348");
s32 func_00287bc0(void) asm("func_00287bc0");
void func_0028d980(void*, s32, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d980");
void func_0028d8c0(void*, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
void func_00139620(void*) asm("func_00139620");
void func_001395f8(void*) asm("func_001395f8");
void func_0028dcc0(void*, void*) asm("func_0028dcc0");
s32 YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
s32 Tz__JmWorldSel__GetId2WorldName(s32, s32) asm("Tz__JmWorldSel__GetId2WorldName");
void message_format(s32, char*, s32, s32) asm("message_format");
void func_002595e8(char*, s32) asm("func_002595e8");
s32 func_0023aa18(void*) asm("func_0023aa18");
s32 func_0023aa38(void*) asm("func_0023aa38");
s32 func_0023aa58(void*) asm("func_0023aa58");
s32 func_0023aa78(void*) asm("func_0023aa78");
s32 func_00276c38(s32) asm("func_00276c38");
s32 YS__MESSAGE__Sprintf(char*, char*, s32) asm("YS__MESSAGE__Sprintf");
s32 func_00294368(W1650Ent*) asm("func_00294368");
void func_00138c68(void*, s32, s32) asm("func_00138c68");
s32 YS__MESSAGE__count_lines(s32) asm("YS__MESSAGE__count_lines");
void Tz__Select__SetSelectMax(void*, s32) asm("Tz__Select__SetSelectMax");
void Tz__Select__SetCurrent(void*, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void Tz__Select__SetSelectTop(void*, s32) asm("Tz__Select__SetSelectTop");
void Tz__Select__SetPageMode(void*, s32) asm("Tz__Select__SetPageMode");
void set_field28_half(void*, s32) asm("set_field28_half");
void memset(void*, s32, s32) asm("memset");
W1650Def* func_0016e920(s32) asm("func_0016e920");
W1650Tbl* rcct_find(s32) asm("rcct_find");
W1650Item* YS__COMMAND_ELEM__Get(s32) asm("YS__COMMAND_ELEM__Get");
s32 halfword_table_3948(W1650Item*) asm("halfword_table_3948");
s32 func_00276c18(void) asm("func_00276c18");
s32 Tz__MenuUtil__MakeQuestionStr(s32, char*, s32) asm("Tz__MenuUtil__MakeQuestionStr");
extern W1650List* jm_dic_work asm("jm_dic_work");
union W1650PanelPtr { W1650Panel* p; u8 c; };
extern W1650PanelPtr jm_dic_chara_info asm("jm_dic_chara_info");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern s32 jiminy_item_seq asm("jiminy_item_seq");
extern s32 jiminy_item_image asm("jiminy_item_image");
extern s32 jiminy_layout asm("jiminy_layout");
extern void* jiminy_list_sel asm("jiminy_list_sel");
extern s16 D_00374ae0[] asm("D_00374ae0");
extern char str_d_jm_dic[] asm("str_d_jm_dic");
// Builds the text page for the chosen Journal character: name, world name and
// description lines, and sets up the scrolling list for it.
/*TARGET 0029d318*/
void Tz__JmDic__CreateCharaInfo(void) asm("Tz__JmDic__CreateCharaInfo");
void Tz__JmDic__CreateCharaInfo(void)
{
    s32 a;
    s32 b;
    s32 d;
    s32 mode;
    void* o;
    W1650Work* w;
    W1650Ent* e;
    s32 base;
    W1650Spr* s;
    s32 v;
    s32 k;

    w = (W1650Work*)func_002766d0();
    {
        s32 idx = func_00276638(15);
        e = jmdic_info3_entry(jm_dic_work->ids[idx]);
    }
    base = tz_menu_priority;
    o = func_00276348();
    mode = func_00287bc0();
    s = &jm_dic_chara_info.p->a[0];
    v = e->x6;

    func_0028d980(s, base, jiminy_item_seq, jiminy_item_image, jiminy_layout, 76, -1, -1, 0);
    func_00139620(s);
    func_0028dcc0(s, o);
    s->x1ac = 3;
    s->x1a4 = 0x60000008;
    if (e->flags.v & 0x400) {
        s32 t = YS__MESSAGE__Get(v);
        message_format(t, jm_dic_work->name, 64, YS__MESSAGE__Get(Tz__JmWorldSel__GetId2WorldName(jm_dic_work->x4, 1)));
    } else {
        func_002595e8(jm_dic_work->name, YS__MESSAGE__Get(v));
    }
    s->x198 = (s32)jm_dic_work->name;

    k = e->xa.v;
    if (k != 0) {
        s = &jm_dic_chara_info.p->a[1];
        func_0028d980(s, base, jiminy_item_seq, jiminy_item_image, jiminy_layout, 77, -1, k, 0);
        func_00139620(s);
        func_0028dcc0(s, o);
        s->x1ac = 3;
        s->x1a4 = 0x60000008;
    }

    if (e->flags.v & 0x800) {
        s = &jm_dic_chara_info.p->a[2];
        void* sub = s->sub;
        func_0028d980(s, base, jiminy_item_seq, jiminy_item_image, jiminy_layout, 78, -1, -1, 0);
        s->x198 = YS__MESSAGE__Get(0x489b);
        a = func_0023aa18(sub);
        b = func_0023aa38(sub);
        d = func_0023aa58(sub);
        func_0028dcc0(s, o);
        func_00139620(s);
        func_001395f8(s);
        s = &jm_dic_chara_info.p->a[3];
        func_0028d980(s, base + 1, jiminy_item_seq, jiminy_item_image, jiminy_layout, func_00276c38(2), -1, -1, 0);
        s->x198 = YS__MESSAGE__Sprintf(jm_dic_chara_info.p->num, str_d_jm_dic, func_00294368(e));
        func_00139620(s);
        func_0028dcc0(s, &jm_dic_chara_info.p->a[2]);
        func_001395f8(s);
        func_00138c68(s, a, b);
        s->x1b0 = 1;
        s->x1a8 = d;
    }

    {
        W1650Lay* l = &jm_dic_chara_info.p->d[0];
        func_0028d8c0(l, base, jiminy_item_seq, jiminy_item_image, jiminy_layout, 81, -1, 0);
        func_0028dcc0(l, o);
        l = &jm_dic_chara_info.p->d[1];
        func_0028d8c0(l, base, jiminy_item_seq, jiminy_item_image, jiminy_layout, 82, -1, 0);
        func_0028dcc0(l, o);
        void* sub = w->sub;
        l = &w->x330;
        v = D_00374ae0[e->x2];
        func_0028d8c0(l, base, jiminy_item_seq, jiminy_item_image, jiminy_layout, v, -1, 0);
        func_0028dcc0(l, w);
        a = func_0023aa18(sub);
        b = func_0023aa38(sub);
        func_00138c68(l, a, b);
        jm_dic_chara_info.p->x1b3b = func_0023aa78(sub);
    }
    jm_dic_chara_info.p->x1b08.v = e->x8;
    jm_dic_chara_info.p->x1b3a = YS__MESSAGE__count_lines(YS__MESSAGE__Get(e->x8));
    {
        s32 lv = jm_dic_chara_info.p->x1b3a;
        s32 n = (lv < 8) ? 1 : lv - 6;
        Tz__Select__SetSelectMax(jiminy_list_sel, n);
        Tz__Select__SetCurrent(jiminy_list_sel, 0, 0, -1, -1);
        Tz__Select__SetSelectTop(jiminy_list_sel, 0);
        if (n >= 2) {
            Tz__Select__SetPageMode(jiminy_list_sel, 1);
            set_field28_half(jiminy_list_sel, 7);
        }
    }
    memset(w->names, 0, sizeof(w->names));

    if (mode == 19 || mode == 22) {
        W1650Tbl* t = rcct_find(func_0016e920(e->xc)->x4c);
        if (t != 0) {
            s32 n = 0;
            s32 i;
            s32 one = 1;
            for (i = 0; i < 5; i++) {
                u16 id = t->ids[i];
                W1650Item* it;
                if (id == 0) continue;
                it = YS__COMMAND_ELEM__Get(id);
                if (halfword_table_3948(it) == 0 && func_00276c18() == 0) continue;
                if (it != 0) {
                    v = halfword_table_3948(it);
                    if (v >= 1000) v = 999;
                } else {
                    v = 0;
                }
                s = &jm_dic_chara_info.p->item[n];
                func_0028d980(s, 30052, jiminy_item_seq, jiminy_item_image, jiminy_layout, 79, -1, -1, 0);
                {
                    k = it->x8;
                    if (v != 0) k = YS__MESSAGE__Get(k);
                    else k = Tz__MenuUtil__MakeQuestionStr(k, w->names[n], 64);
                    s->x198 = k;
                }
                void* sub = s->sub;
                a = func_0023aa18(sub);
                b = func_0023aa38(sub);
                s32 c = func_0023aa78(sub);
                d = func_0023aa58(sub);
                func_00138c68(s, 0, c * n);
                func_0028dcc0(s, o);
                func_00139620(s);
                func_001395f8(s);
                s = &jm_dic_chara_info.p->cnt[n];
                func_0028d980(s, 30053, jiminy_item_seq, jiminy_item_image, jiminy_layout, func_00276c38(2), -1, -1, 0);
                s->x198 = YS__MESSAGE__Sprintf(jm_dic_chara_info.p->nums[n], str_d_jm_dic, v);
                func_00139620(s);
                func_0028dcc0(s, &jm_dic_chara_info.p->item[n]);
                func_001395f8(s);
                func_00138c68(s, a, b);
                s->x1b0 = one;
                s->x1a8 = d;
                n++;
            }
        }
    }
}
}  // namespace n0029d318

// 0029da68 (was src/anon/tiny_auto80_solver.cpp)
namespace n0029da68 {
u32 func_00294000(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_00294000jjjjjjjj");
// Returns the character entry for index `a0` from Journal data table 3.
/*TARGET 0029da68*/
u32 jmdic_info3_entry(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z17jmdic_info3_entryjjjjjjjj");
u32 jmdic_info3_entry(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r4 = (u32)((s32)0u + (3));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00294000)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)((s32)0u + (36));
    r16 = (u32)(r16 * r15);
    r2 = (u32)((s32)r2 + (16));
    r2 = (u32)(r2 + r16);
    return r2;
}
}  // namespace n0029da68

// 0029daa0 (was src/anon/batch_w77.cpp)
namespace n0029daa0 {
extern u8* jm_dic_chara_info asm("jm_dic_chara_info");
extern u32 jiminy_list_sel asm("jiminy_list_sel");
s32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
s32 func_0028b040(u32) asm("func_0028b040");
s32 func_0028afa8(u32) asm("func_0028afa8");
void func_00139570(u8*) asm("func_00139570");
void func_00139580(u8*) asm("func_00139580");
// Jiminy's Journal characters page: shows the up and down scroll arrows by the list
// position (none for short lists, one at each end, both in the middle).
/*TARGET 0029daa0*/
void Tz__JmDic__ChkScrollMark(void) asm("Tz__JmDic__ChkScrollMark");
void Tz__JmDic__ChkScrollMark(void)
{
    if (!dk_obj2d_is_registered(jm_dic_chara_info + 6104)) return;
    if (!dk_obj2d_is_registered(jm_dic_chara_info + 6512)) return;
    s32 cur = func_0028b040(jiminy_list_sel);
    s32 n = func_0028afa8(jiminy_list_sel);
    if (n < 2) {
        func_00139570(jm_dic_chara_info + 6104);
        func_00139570(jm_dic_chara_info + 6512);
    } else if (cur == 0) {
        func_00139570(jm_dic_chara_info + 6104);
        func_00139580(jm_dic_chara_info + 6512);
    } else if (cur >= n - 1) {
        func_00139580(jm_dic_chara_info + 6104);
        func_00139570(jm_dic_chara_info + 6512);
    } else {
        func_00139580(jm_dic_chara_info + 6104);
        func_00139580(jm_dic_chara_info + 6512);
    }
}
}  // namespace n0029daa0

// 0029dba0 (was src/anon/perm_0029dba0.cpp)
namespace n0029dba0 {
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
struct Gw29dba0
{
  u8 pad[6920];
  s16 id;
  u8 pad2[49];
  s8 col;
};
struct Rc29dba0
{
  u8 pad[20];
  s32 w;
};
extern void *jiminy_list_sel asm("jiminy_list_sel");
extern u8 *D_0035f224 asm("D_0035f224");
extern Gw29dba0 *jm_dic_chara_info asm("jm_dic_chara_info");
u8 *func_002766d0(void) asm("func_002766d0");
s32 func_0028b040(void *a) asm("func_0028b040");
void scis_set_rect(void *p, s16 x, s16 y, u16 w, u16 c) asm("scis_set_rect");
void gif_send_2qw(void *p) asm("gif_send_2qw");
s32 func_0023aa58(void *p) asm("func_0023aa58");
s32 func_0023aa78(void *p) asm("func_0023aa78");
Rc29dba0 *func_001aae68(s32 a) asm("func_001aae68");
s32 YS__MESSAGE__Get(s16 id) asm("YS__MESSAGE__Get");
void YS__MESSAGEDRAW__MESSAGEDRAW(void *t, s32 a, s32 b, s32 c, s32 d) asm("YS__MESSAGEDRAW__MESSAGEDRAW");
void YS__MESSAGEDRAW__set_line_space(void *t, s32 w) asm("YS__MESSAGEDRAW__set_line_space");
void YS__MESSAGEDRAW__draw(void *t, s32 x, s32 y, s32 z) asm("YS__MESSAGEDRAW__draw");
// Draws the description text on a Journal character page inside a clipping rectangle at
// (`x`, `y`, `z`), with the line spacing set.
/*TARGET 0029dba0*/
void Tz__JmDic__DrawMess(s32 x, s32 y, s32 z) asm("Tz__JmDic__DrawMess");
void Tz__JmDic__DrawMess(s32 x, s32 y, s32 z)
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
  scis_set_rect(D_0035f224 + 32, x, y, 512 - x, jm_dic_chara_info->col * 7);
  gif_send_2qw(D_0035f224 + 32);
  a = func_0023aa58(ent);
  b = func_0023aa78(ent);
  if (a)
  {
    lo = a;
  }
  sc *= b;
  {
    Rc29dba0 *r = func_001aae68(3);
    b -= lo;
    y -= sc;
    b -= r->w;
  }
  if (b < 0)
  {
    b = 0;
  }
  YS__MESSAGEDRAW__MESSAGEDRAW(buf, 3, YS__MESSAGE__Get(jm_dic_chara_info->id), lo, 0);
  YS__MESSAGEDRAW__set_line_space(buf, b);
  YS__MESSAGEDRAW__draw(buf, x, *(new_var = &y), z);
  gif_send_2qw(D_0035f224);
}
}  // namespace n0029dba0

// 0029dd00 (was src/anon/batch_w49.cpp)
namespace n0029dd00 {
// obj_dec_timer



void strcpy(char*, const char*) asm("strcpy");
// 0x0027ae78: definition moved into src/anon/unit_0027a6d8.cpp

extern s8* jm_dic_work asm("jm_dic_work");
extern char* jm_dic_gra_ext_from asm("jm_dic_gra_ext_from");
extern char* jm_dic_gra_ext_to asm("jm_dic_gra_ext_to");
u32 func_00293de8(s32) asm("func_00293de8");
void Tz__JMData__MakeFname(char*, s32, u32) asm("Tz__JMData__MakeFname");
char* strstr(char*, const char*) asm("strstr");
void Tz__UnitLoad__SetFname(char*) asm("Tz__UnitLoad__SetFname");
// Builds the Journal character picture file name for the current entry, swapping a suffix, and queues it for loading.
/*TARGET 0029dd00*/
void jmdic_set_gra_fname(void) asm("jmdic_set_gra_fname");
void jmdic_set_gra_fname(void) {
    char buf[128];
    Tz__JMData__MakeFname(buf, 4, func_00293de8(jm_dic_work[4]));
    char* r = strstr(buf, jm_dic_gra_ext_from);
    if (r) strcpy(r, jm_dic_gra_ext_to);
    Tz__UnitLoad__SetFname(buf);
}
}  // namespace n0029dd00

// 0029dd60 (was src/tozawa/jm_dic.cpp)
namespace Tz { // method 0029dd60
u32 func_00276638(u32) asm("func_00276638");
u32 jmdic_info3_entry(u32) asm("jmdic_info3_entry");
void unitload_add_ids(void*, u32) asm("unitload_add_ids");
extern u32 jm_dic_work asm("jm_dic_work");
// Journal characters: queues the picture of the selected character for loading.
/*TARGET 0029dd60*/
void JmDic::RequestGraLoad() {
    s16 load_unit;
    u32 v0 = func_00276638(15);
    v0 = v0 << 1;
    v0 = v0 + jm_dic_work;
    v0 = jmdic_info3_entry((u32)(s16)*(u16*)((JmDicWork*)v0)->ids);
    load_unit = ((JmInfo3Entry*)v0)->load_unit;
    unitload_add_ids(&load_unit, 1);
}
}  // Tz

// 0029dda8 (was src/anon/batch_w43.cpp)
namespace n0029dda8 {
s32 func_00276638(s32) asm("func_00276638");
extern u8* jm_dic_work asm("jm_dic_work");
u8* jmdic_info3_entry(s32) asm("jmdic_info3_entry");
s32 Tz__UnitLoad__isLoad(s32) asm("Tz__UnitLoad__isLoad");
s32 unitload_has_id(s32) asm("unitload_has_id");
void func_0029dd60(void) asm("func_0029dd60");
/*TARGET 0029dda8*/
// 0028f690: moved to src/anon/unit_0028f1e0.cpp

void Tz__JmDic__ChkGraLoad(void) asm("Tz__JmDic__ChkGraLoad");
// 0028f690: moved to src/anon/unit_0028f1e0.cpp

void Tz__JmDic__ChkGraLoad(void) {
    s32 i = func_00276638(15);
    u8* e = jmdic_info3_entry(((JmDicWork*)jm_dic_work)->ids[i]);
    s32 s = ((JmInfo3Entry*)e)->load_unit;
    if (Tz__UnitLoad__isLoad(s)) return;
    if (unitload_has_id(s)) return;
    func_0029dd60();
}
}  // namespace n0029dda8

// 0029de18 (was src/anon/batch_w1944_gnsa.cpp)
namespace n0029de18 {
struct W1944S43 { u8 pad[0xb8]; u32 fl; };
extern s32 jiminy_layout asm("jiminy_layout");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern s16* jm_dic_work asm("jm_dic_work");
void dk__Sprite__create(u8*, s32, s32, u8*, s32, s32) asm("dk__Sprite__create");
void func_00138c68(u8*, s32, s32) asm("func_00138c68");
void func_00139620(u8*) asm("func_00139620");
s32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
void YI__IMAGE__Init(u8*, s32) asm("YI__IMAGE__Init");
s32 func_0023aa18(u8*) asm("func_0023aa18");
s32 func_0023aa38(u8*) asm("func_0023aa38");
s32 func_0023c4b8(s32, s32) asm("func_0023c4b8");
s32 func_0023f1b0(s32) asm("func_0023f1b0");
s32 func_00276638(s32) asm("func_00276638");
u8* func_002766d0() asm("func_002766d0");
void func_0028dcc0(u8*, u8*) asm("func_0028dcc0");
s32 Tz__UnitLoad__isLoad(s32) asm("Tz__UnitLoad__isLoad");
s32 Tz__UnitLoad__GetAddr(s32) asm("Tz__UnitLoad__GetAddr");
s8* jmdic_info3_entry(s32) asm("jmdic_info3_entry");
void Tz__JmDic__ChkGraLoad() asm("Tz__JmDic__ChkGraLoad");
static inline __attribute__((always_inline)) void w1944_set8(u8* p, s32 v) { *p = v; }
// Jiminy's Journal characters page: once the current character's picture has loaded,
// creates its sprite from the loaded image and places it on the page.
/*TARGET 0029de18*/
void Tz__JmDic__UpdateGra(void) asm("Tz__JmDic__UpdateGra");
void Tz__JmDic__UpdateGra(void) {
    u8* w = func_002766d0();
    Tz__JmDic__ChkGraLoad();
    u8* obj = w + 0x4398;
    s32 kind = jmdic_info3_entry(jm_dic_work[func_00276638(0xF) + 4])[1];
    if (Tz__UnitLoad__isLoad(kind) == 0) return;
    if (dk_obj2d_is_registered(obj) != 0) return;
    u8* s3 = w + 0x18;
    s32 s1 = tz_menu_priority + 2;
    s32 s2 = func_0023c4b8(func_0023f1b0(jiminy_layout), 0);
    u8* e = w + 0xDCA0;
    YI__IMAGE__Init(e, Tz__UnitLoad__GetAddr(kind));
    w1944_set8(e + 0x190, 1);
    dk__Sprite__create(obj, s1, s2, e, 1, 0);
    ((DkSprite*)obj)->sq_num = 2;
    func_00139620(obj);
    W1944S43* f = (W1944S43*)(w + 0x43B0);
    f->fl |= 8;
    obj[0x195] = 1;
    func_0028dcc0(obj, w);
    s32 a = func_0023aa18(s3);
    func_00138c68(obj, a, func_0023aa38(s3));
}
}  // namespace n0029de18

// 0029df98 (was src/anon/batch_w2.cpp)
namespace n0029df98 {
u8* func_002766d0() asm("func_002766d0");
void func_0028dac8(u8*, s32) asm("func_0028dac8");
/*TARGET 0029df98*/
// 0028dfe8: moved to src/anon/unit_0028c878.cpp

void jmdic_seq_fade_out(void) asm("jmdic_seq_fade_out");
// 0028dfe8: moved to src/anon/unit_0028c878.cpp

void jmdic_seq_fade_out(void) {
    func_0028dac8(func_002766d0() + 17304, 3);  // Tz::Select::FadeOut(Jiminy seq table, 3)
}
}  // namespace n0029df98

// 0029dfc0 (was src/tozawa/jm_dic.cpp)
namespace Tz { // method 0029dfc0
u32 func_002766d0() asm("func_002766d0");
u32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
void func_0028d8c0(u32, u32, u32, u32, u32, u32, u32, u32) asm("func_0028d8c0");
void func_0028dcc0(u32, u32) asm("func_0028dcc0");
extern u32 jiminy_item_seq asm("jiminy_item_seq");
extern u32 jiminy_item_image asm("jiminy_item_image");
extern u32 jiminy_layout asm("jiminy_layout");
// Journal characters page: creates the character info sprite if it is not on screen.
/*TARGET 0029dfc0*/
void JmDic::SetupCharaInfo() {
    u32 s1 = func_002766d0();
    u32 s0 = s1 + 0x4860;

    if (dk_obj2d_is_registered(s0) != 0) {
        return;
    }

    func_0028d8c0(s0, 30055, jiminy_item_seq, jiminy_item_image, jiminy_layout, 4, 5, 0);
    func_0028dcc0(s0, s1);
}
}  // Tz

// 0029e050 (was src/anon/batch_w3.cpp)
namespace n0029e050 {
// 0x00281e70: definition moved into src/anon/unit_00281cf0.cpp

u32 func_002766d0() asm("func_002766d0");
void func_0028dac8(u32, u32) asm("func_0028dac8");
/*TARGET 0029e050*/
void jmdic_fade_out_base_win() asm("jmdic_fade_out_base_win");
void jmdic_fade_out_base_win() { func_0028dac8(func_002766d0() + 18528, 6); }
}  // namespace n0029e050

// 0029e078 (gap: menu object update)
namespace g0029e078 {
u8* func_002766d0(void) asm("func_002766d0");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
// Closes a Journal list part if it is registered.
void func_0029e078(void) asm("func_0029e078");
void func_0029e078(void) {
    u8* b = func_002766d0();
    u8* o = b + 0x4860;
    if (dk_obj2d_is_registered(o)) {
        void** vt = *(void***)&((TzJmMenu*)b)->list_b[3];
        ((void (*)(u8*))vt[5])(o);
    }
}
}  // namespace g0029e078

// 0029e0d0 (was src/anon/batch_w4.cpp)
namespace n0029e0d0 {
void* func_002766d0(void) asm("func_002766d0");
u8 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
/*TARGET 0029e0d0*/
// 0x00265c50: definition moved into src/anon/unit_00265580.cpp

u32 jmdic_is_exist_base_win(void) asm("jmdic_is_exist_base_win");
// 0x00265c50: definition moved into src/anon/unit_00265580.cpp

u32 jmdic_is_exist_base_win(void) {
    return dk_obj2d_is_registered((u8*)func_002766d0() + 18528);
}
}  // namespace n0029e0d0

// 0029e0f8 (was src/anon/tiny_auto80_queue.cpp)
namespace n0029e0f8 {
u32 func_002766d0(...) asm("func_002766d0");
u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
// Returns whether the Journal dictionary's base window is in its looping animation.
/*TARGET 0029e0f8*/
u32 jmdic_is_base_win_loop() asm("_Z22jmdic_is_base_win_loopv");
u32 jmdic_is_base_win_loop() {
    u32 result = 0;
    u32 s0 = func_002766d0() + 18528;
    if (dk_obj2d_is_registered((void*)s0) != 0) {
        result = ((u32)((DkSprite*)s0)->anim == 5);
    }
    return result;
}
}  // namespace n0029e0f8

// 0029e148 (was src/anon/batch_w5.cpp)
namespace n0029e148 {
// 0x0026c450: definition moved into src/anon/unit_0026c450.cpp

u8* func_002766d0(void) asm("func_002766d0");
void func_0028da70(u8*, u32) asm("func_0028da70");
/*TARGET 0029e148*/
void jmdic_set_base_win_loop(void) asm("jmdic_set_base_win_loop");
void jmdic_set_base_win_loop(void) {
    func_0028da70(func_002766d0() + 18528, 5);
}
}  // namespace n0029e148

// 0029e170 (was src/anon/batch_w90.cpp)
namespace n0029e170 {
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
// 00291288: moved to src/anon/unit_00290f78.cpp

// 0029e170
u8* func_002766d0(void) asm("func_002766d0");
void func_0028d8c0(void*, void*, u32, u32, u32, s32, s32, s32) asm("func_0028d8c0");
void func_0028dcc0(void*, void*) asm("func_0028dcc0");
void func_00138cb8(void*, s32*, s32*) asm("func_00138cb8");
void func_00138c68(void*, s32, s32) asm("func_00138c68");
extern u8* tz_menu_priority asm("tz_menu_priority");
extern u32 jiminy_item_image asm("jiminy_item_image");
extern u32 jiminy_item_seq asm("jiminy_item_seq");
extern u32 jiminy_layout asm("jiminy_layout");
// Creates the Journal character base sprite for page `a0` (if not yet made) and places
// it on the left or right side.
/*TARGET 0029e170*/
void Tz__JmDic__CreateCharaBase(s32 a0) asm("Tz__JmDic__CreateCharaBase");
void Tz__JmDic__CreateCharaBase(s32 a0)
{
    u8* w = func_002766d0();
    s32 n = a0 + 1;
    u8* o = w + n * 408 + 17304;
    u8* h = tz_menu_priority + 4;
    if (!dk_obj2d_is_registered(o)) {
        func_0028d8c0(o, h, jiminy_item_seq, jiminy_item_image, jiminy_layout, 7, 8, 0);
        func_0028dcc0(o, w);
    }
    s32 xy[2];
    func_00138cb8(w, &xy[0], &xy[1]);
    if (!a0) func_00138c68(o, 340 - xy[0], 208 - xy[1]);
    else func_00138c68(o, 256 - xy[0], 208 - xy[1]);
}
}  // namespace n0029e170

// 0029e258 (was src/anon/batch_w16.cpp)
namespace n0029e258 {
u8* func_002766d0(s32) asm("func_002766d0");
void func_0028dac8(void*, u32) asm("func_0028dac8");
/*TARGET 0029e258*/
// 00290870: moved to src/anon/unit_0028f1e0.cpp

void jmdic_row_fade_out(s32 i) asm("jmdic_row_fade_out");
// 00290870: moved to src/anon/unit_0028f1e0.cpp

void jmdic_row_fade_out(s32 i) {
    u8* b = func_002766d0(i);
    i++;
    func_0028dac8(b + i * 408 + 17304, 9);
}
}  // namespace n0029e258

// 0029e298 (was src/anon/auto80_199_queue.cpp)
namespace n0029e298 {
// Closes row `a0` of the Journal character list if it is shown.
/*TARGET 0029e298*/
void jmdic_row_obj_call_slot20(u32 a0) asm("_Z25jmdic_row_obj_call_slot20j");
void jmdic_row_obj_call_slot20(u32 a0) {
    u32 v0 = func_002766d0();
    a0 += 1;
    u32 s0 = v0 + a0 * 408u;
    u32 s1 = s0 + 17304u;

    if (dk_obj2d_is_registered(s1) == 0) {
        return;
    }

    u32 t7 = *(u32*)(s0 + 17304u);
    (*(void (**)(u32))(t7 + 20))(s1);
}
}  // namespace n0029e298

// 0029e2f8 (was src/anon/batch_w17.cpp)
namespace n0029e2f8 {
// 0x00293f78: definition moved into src/anon/unit_00292e60.cpp

u8* func_002766d0(void) asm("func_002766d0");
u8 func_00139d78_u8(void*) asm("dk_obj2d_is_registered");
/*TARGET 0029e2f8*/
u8 jmdic_is_exist_row_obj(s32 i) asm("jmdic_is_exist_row_obj");
u8 jmdic_is_exist_row_obj(s32 i) {
    i++;
    return func_00139d78_u8(func_002766d0() + i * 408 + 17304);
}
}  // namespace n0029e2f8

// 0029e338 (was src/anon/auto80_199_queue.cpp)
namespace n0029e338 {
// Returns 1 when Journal character row `a0` is on screen and in state 8.
/*TARGET 0029e338*/
u32 jmdic_row_obj_is_state8(u32 a0) asm("_Z23jmdic_row_obj_is_state8j");
u32 jmdic_row_obj_is_state8(u32 a0) {
    a0 += 1;
    u32 result = 0;
    u32 v0 = func_002766d0();
    u32 s0 = v0 + a0 * 408u + 17304u;

    if (dk_obj2d_is_registered(s0) != 0) {
        result = (*(u32*)(s0 + 388u) == 8u);
    }

    return result;
}
}  // namespace n0029e338

// 0029e3a0 (was src/anon/batch_w18.cpp)
namespace n0029e3a0 {
// 0x00293fc0: definition moved into src/anon/unit_00292e60.cpp

u8* func_002766d0(void) asm("func_002766d0");
void func_0028da70(void*, u32) asm("func_0028da70");
// Plays the loop animation on a Journal character list row.
/*TARGET 0029e3a0*/
void jmdic_set_row_obj_loop(s32 i) asm("jmdic_set_row_obj_loop");
void jmdic_set_row_obj_loop(s32 i) {
    u8* v = func_002766d0();
    i++;
    func_0028da70((u8*)v + i * 408 + 17304, 8);
}
}  // namespace n0029e3a0

// 0029e3e0 (was src/anon/batch_w29.cpp)
namespace n0029e3e0 {
void func_00292630(void) asm("func_00292630");
void Tz__JmDic__CrearCharaObj(void) asm("Tz__JmDic__CrearCharaObj");
void func_00293c40(s32, u32) asm("func_00293c40");
void func_002925c0(void) asm("func_002925c0");
extern s8 D_0035f228 asm("D_0035f228");
extern s16 jm_dic_chara_obj_id asm("jm_dic_chara_obj_id");
/*TARGET 0029e3e0*/
// 0x002956c0: definition moved into src/anon/unit_00292e60.cpp

void jmdic_request_chara_obj(u32 a) asm("jmdic_request_chara_obj");
// 0x002956c0: definition moved into src/anon/unit_00292e60.cpp

void jmdic_request_chara_obj(u32 a) {
    func_00292630();
    Tz__JmDic__CrearCharaObj();
    jm_dic_chara_obj_id = a;
    func_00293c40((s16)a, D_0035f228 == 1);
    func_002925c0();
}
}  // namespace n0029e3e0

// 0029e430 (was src/anon/batch_w1773_g.cpp)
namespace n0029e430 {
/* 0029e430 (matches only with -g) */
s32 Tz_LoadDataIsFlushing(void) asm("_ZN2Tz18LoadDataIsFlushingEv");
void* Tz_MenuBase_GetMenuObj(void) asm("_ZN2Tz8MenuBase10GetMenuObjEv");
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
void Tz__MenuObj__DestroyObj(void*) asm("Tz__MenuObj__DestroyObj");
void Tz_JMData_Clear(s32) asm("_ZN2Tz6JMData5ClearEi");
void Tz_JMData_Destroy(s32) asm("_ZN2Tz6JMData7DestroyEi");
extern void* D_0035f5bc asm("D_0035f5bc");
extern s16 jm_dic_chara_obj_id asm("jm_dic_chara_obj_id");
extern s8 D_0035f228 asm("D_0035f228");
// Journal characters: removes the character models and frees their data.
/*TARGET 0029e430*/
void Tz__JmDic__CrearCharaObj(void) asm("Tz__JmDic__CrearCharaObj");
void Tz__JmDic__CrearCharaObj(void) {
    Tz_LoadDataIsFlushing();
    void* o = Tz_MenuBase_GetMenuObj();
    if (dk_obj2d_is_registered(o)) Tz__MenuObj__DestroyObj(o);
    if (dk_obj2d_is_registered(D_0035f5bc)) Tz__MenuObj__DestroyObj(D_0035f5bc);
    jm_dic_chara_obj_id = -1;
    if (D_0035f228 == 1) Tz_JMData_Destroy(5103);
    else Tz_JMData_Clear(5103);
}
}  // namespace n0029e430

// 0029e4c8 (was src/anon/batch_w1610.cpp)
namespace n0029e4c8 {
struct W1610Mdl;
struct W1610MdlVt { u8 pad[24]; void (*set)(W1610Mdl*, s32, u32, u32, s32, s32, s32); };
struct W1610Mdl { W1610MdlVt* vt; };
struct W1610Fx { u8 pad[12]; u16 id; u16 sub; u16 fl; s16 x0; s16 y0; s16 z0; s16 x1; s16 y1; f32 s0; f32 s1; };
union W1610Fl { u16 w; struct { u16 v : 10; u16 pad : 2; u16 on : 1; u16 hi : 1; u16 r : 2; } b; };
struct W1610Tb { u8 pad[8]; s16 idx[1]; };
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
// 00291de0: moved to src/anon/unit_00290f78.cpp
extern W1610Tb* jm_dic_work asm("jm_dic_work");
extern s16 jm_dic_chara_obj_id asm("jm_dic_chara_obj_id");
extern W1610Mdl* D_0035f5bc asm("D_0035f5bc");
u8* func_002766d0(void) asm("func_002766d0");
s32 jmdic_is_exist_row_obj(s32) asm("jmdic_is_exist_row_obj");
s32 func_00292630(void) asm("func_00292630");
s32 func_00293200(void) asm("func_00293200");
s32 func_00276638(s32) asm("func_00276638");
W1610Fx* jmdic_info3_entry(s32) asm("jmdic_info3_entry");
void jmdic_request_chara_obj(u16) asm("jmdic_request_chara_obj");
void Tz__JmDic__CreateCharaBase(s32) asm("Tz__JmDic__CreateCharaBase");
W1610Mdl* func_00287dc0(void) asm("func_00287dc0");
void func_0023d808(W1610Mdl*, s32) asm("func_0023d808");
s32 table_contains_short(u16) asm("table_contains_short");
void func_0023e858(W1610Mdl*, s32, f32) asm("func_0023e858");
void func_0023e8d8(W1610Mdl*, s32, f32) asm("func_0023e8d8");
void Tz__MenuObj__SetScale(W1610Mdl*, s32, f32, f32, f32) asm("Tz__MenuObj__SetScale");
void func_0023e9c8(W1610Mdl*, s32, u8*) asm("func_0023e9c8");
void Tz__MenuObj__SetCopyDrawBuff(W1610Mdl*, s32) asm("Tz__MenuObj__SetCopyDrawBuff");
void Tz__MenuObj__SetHidePart(W1610Mdl*, s32, s32) asm("Tz__MenuObj__SetHidePart");
s32 short_table_lookup(u16) asm("short_table_lookup");
void func_0023e660(W1610Mdl*, s32, s32) asm("func_0023e660");
// Creates the 3D/2D object for character row `n` in the Journal Characters page, if not
// already there: picks its info entry, requests the model and builds its base and
// position.
/*TARGET 0029e4c8*/
void Tz__JmDic__CreateCharaObj(s32 n) asm("Tz__JmDic__CreateCharaObj");
void Tz__JmDic__CreateCharaObj(s32 n) {
    u8* base = func_002766d0();
    if (jmdic_is_exist_row_obj(n)) return;
    if (func_00292630()) return;
    if (func_00293200()) return;
    s32 k = func_00276638(15);
    W1610Fx* fx = jmdic_info3_entry(jm_dic_work->idx[k]);
    if (jm_dic_chara_obj_id < 0) {
        jmdic_request_chara_obj(fx->id);
        return;
    }
    Tz__JmDic__CreateCharaBase(n);
    W1610Mdl* m;
    if (n == 0) {
        m = func_00287dc0();
        if (!dk_obj2d_is_registered(m)) func_0023d808(m, 30051);
    } else {
        m = D_0035f5bc;
        if (!dk_obj2d_is_registered(m)) func_0023d808(m, 30056);
    }
    f32 y = -100.0f;
    f32 z;
    f32 s;
    s32 a, b;
    if (n == 0) {
        z = fx->z0;
        a = fx->x0;
        b = fx->y0;
        s = fx->s0;
    } else {
        a = fx->x1;
        b = fx->y1;
        s = fx->s1;
        z = 0.0f;
    }
    u16 id = fx->id;
    if (table_contains_short(id)) {
        y = (n == 0 ? fx->s0 : fx->s1) + -100.0f;
        s = 1.0f;
    }
    m->vt->set(m, 0, id | 0x30000000, fx->sub, 2, a, b);
    func_0023e858(m, 0, y);
    func_0023e8d8(m, 0, z);
    Tz__MenuObj__SetScale(m, 0, s, s, s);
    func_0023e9c8(m, 0, base + n * 408 + 17712);
    Tz__MenuObj__SetCopyDrawBuff(m, 1);
    W1610Fl fl;
    fl.w = fx->fl;
    s32 v = fl.b.v;
    if (fl.w & 0x1000) {
        if (fl.w & 0x2000) v = v << 10;
        else v = v << 20;
    }
    Tz__MenuObj__SetHidePart(m, 0, v);
    s32 r = short_table_lookup(id);
    if (r >= 0) func_0023e660(m, 0, r);
}
}  // namespace n0029e4c8

// .rodata 0x374a08-0x374a48: this file's const tables, read by other code as extern D_
namespace r00374a08 {
extern const u32 R_00374a08[14] asm("D_00374a08") __attribute__((aligned(4))) = { 0x410926, 0x4209fe, 0x430928, 0x440929, 0x45092a, 0x46092b, 0x47092c, 0x48092d, 0x49092e, 0x4a092f, 0x4b09ff, 0x4c0931, 0x4d0932, 0x0 };
extern const u32 R_00374a40[2] asm("D_00374a40") __attribute__((aligned(4))) = { 0x40000000, 0x41800000 };
}  // namespace r00374a08

// 0029e7b0 (was src/anon/batch_w216.cpp)
namespace n0029e7b0 {
struct W216Pair { s16 k; s16 v; };
extern W216Pair D_00374a08[] asm("D_00374a08");
// Looks up a value by key in a short pair table; returns -1 when not found.
/*TARGET 0029e7b0*/
s32 short_table_lookup(s32 k) asm("short_table_lookup");
s32 short_table_lookup(s32 k) {  // short_table_lookup
    s32 r = -1;
    for (s32 i = 0; D_00374a08[i].k > 0; i++) {
        if (D_00374a08[i].k == k) { r = D_00374a08[i].v; break; }
    }
    return r;
}
}  // namespace n0029e7b0

// 0029e808 (was src/anon/batch_w94.cpp)
namespace n0029e808 {
s32 func_00276638(s32) asm("func_00276638");
u8* jmdic_info3_entry(s16) asm("jmdic_info3_entry");
void Tz__MenuObj__GetRot(f32*, u32, s32) asm("Tz__MenuObj__GetRot");
s32 find_halfword_in_table(u16) asm("find_halfword_in_table");
double fptodp(f32) asm("fptodp");
// float_to_double
s32 dpcmp(double, double) asm("dpcmp");
// double_compare
void func_0023e8d8(u32, s32, f32) asm("func_0023e8d8");
extern s16* jm_dic_work asm("jm_dic_work");
extern u32 D_0035f5bc asm("D_0035f5bc");
// Journal character page: turns the 3D model 2 degrees left or right (by `dir`), clamped
// to +/-16 degrees for some characters and wrapped at 360.
/*TARGET 0029e808*/
void Tz__JmDic__ZoomYrot(s32 dir) asm("Tz__JmDic__ZoomYrot");
void Tz__JmDic__ZoomYrot(s32 dir) {
    JmInfo3Entry* e = (JmInfo3Entry*)jmdic_info3_entry(jm_dic_work[func_00276638(15) + 4]);
    f32 v[4] __attribute__((aligned(16)));
    Tz__MenuObj__GetRot(v, D_0035f5bc, 0);
    f32 a = v[1];
    if (dir == -12) {
        a += 2.0f;
        if (find_halfword_in_table(e->field_c) && 16.0f < a) a = 16.0f;
    } else {
        a -= 2.0f;
        if (find_halfword_in_table(e->field_c) && a < -16.0f) a = -16.0f;
    }
    double d = fptodp(a);  // float_to_double
    if (dpcmp(360.0, d) <= 0) a -= 360.0f;
    else if (dpcmp(d, -360.0) <= 0) a += 360.0f;
    func_0023e8d8(D_0035f5bc, 0, a);
}
}  // namespace n0029e808

// 0029e950 (was src/anon/tiny_more.cpp)
namespace n0029e950 {
extern u32 jm_dic_work asm("jm_dic_work");
/*TARGET 0029e950*/
// 0x00276578: definition moved into src/anon/unit_002748a0.cpp

void jmdic_set_image_index(u32 a0,u32 a1,u32 a2,u32 a3) asm("_Z21jmdic_set_image_indexjjjj");
// 0x00276578: definition moved into src/anon/unit_002748a0.cpp

void jmdic_set_image_index(u32 a0,u32 a1,u32 a2,u32 a3) { (void)a1; (void)a2; (void)a3; u32 p = jm_dic_work; *(u8*)((u32)p + (4)) = (u8)a0; }
}  // namespace n0029e950

// 0029e960 (was src/anon/auto80_199_queue.cpp)
namespace n0029e960 {
// Creates the menu glow task if it does not exist yet, saves the old priority and turns
// on the second panel.
/*TARGET 0029e960*/
void glow_menu_create(void) asm("_Z16glow_menu_createv");
void glow_menu_create(void) {
    if (glow_menu_task != 0) {
        return;
    }

    u32 v0 = MENU__CreateTask(0, 0x0001adb0, &D_0015de58);
    glow_menu_task = v0;
    u32 v1 = func_00103580();

    u32 t = dk_glow_panel_allocator;
    dk_glow_panel_allocator = v1;
    dk_glow_panel_saved_allocator = t;

    Panel_createSecondActive();
}
}  // namespace n0029e960

// 0029e9d0 (was src/harata/libdk/glow.cpp)
namespace dk { // method 0029e9d0
extern u32 glow_menu_task asm("glow_menu_task");
extern u32 dk_glow_panel_allocator asm("dk_glow_panel_allocator");
extern u32 dk_glow_panel_saved_allocator asm("dk_glow_panel_saved_allocator");
u32 func_00103eb0() asm("func_00103eb0");
void to_1025f8(u32, u32) asm("to_1025f8");
// to_1025f8
extern "C" void glow_destroy_panel() asm("glow_destroy_panel");
// Destroys the Journal glow panel and its task, restoring the saved setting.
/*TARGET 0029e9d0*/
void Glow::menuDestroy() {
    if (glow_menu_task == 0) {
        return;
    }

    u32 v0 = func_00103eb0();
    to_1025f8(((Ta80Sys*)v0)->task_mgr, glow_menu_task);  // to_1025f8
    glow_destroy_panel();

    glow_menu_task = 0;
    dk_glow_panel_allocator = dk_glow_panel_saved_allocator;
}
}  // dk

// 0029ea30 (was src/anon/batch_w1521.cpp)
namespace n0029ea30 {
// 001ac5b8: moved to src/anon/unit_001abb28.cpp

s32 func_00287bc0(void) asm("func_00287bc0");
void func_00276c50(s32, s32) asm("func_00276c50");
// Shows the Journal character dictionary help message for the current mode.
/*TARGET 0029ea30*/
void Tz__JmDic__UpdateHelpMess(void) asm("Tz__JmDic__UpdateHelpMess");
void Tz__JmDic__UpdateHelpMess(void) {
    s32 v;
    switch (func_00287bc0()) {
    case 14: v = 0x48ee; break;
    case 15: v = 0x48ef; break;
    case 18: v = 0x48f0; break;
    default: v = 0x48f3; break;
    case 21: v = 0x48f1; break;
    case 16: case 19: case 22: v = 0x48f2; break;
    }
    func_00276c50(v, 0);
}
}  // namespace n0029ea30

// 0029eaa8 (was src/anon/batch_w1933_g.cpp)
namespace n0029eaa8 {
u32* func_002a9d68(void) asm("func_002a9d68");
u8* func_002766d0(void) asm("func_002766d0");
u8* func_00294000(s32) asm("func_00294000");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 func_0028b040(s32) asm("func_0028b040");
s32 func_00276638(s32) asm("func_00276638");
s32 test_bit_global_array(u8*) asm("test_bit_global_array");
void Tz__JmNewInfo__SetCharaFlg(s32) asm("Tz__JmNewInfo__SetCharaFlg");
s32 func_002891e8(s32) asm("func_002891e8");
s32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
void func_00138c10(u8*, s32) asm("func_00138c10");
struct S5ac { u8 pad[5]; s8 b5; u8 pad2[2]; s16 ids[1]; };
extern S5ac* jm_dic_work asm("jm_dic_work");
extern s32 jiminy_list_sel asm("jiminy_list_sel");
// Updates the new marks on the Journal character pages: checks each character's seen
// flags and sets the marks.
/*TARGET 0029eaa8*/
void Tz__JmDic__UpdateNewMark(void) asm("Tz__JmDic__UpdateNewMark");
void Tz__JmDic__UpdateNewMark(void) {
    u32* bits = func_002a9d68();
    u8* base = func_002766d0();
    if (jm_dic_work->b5 == 0) return;
    u8* tbl = func_00294000(3) + 16;
    s32 k = func_00287bc0();
    s32 idx;
    switch (k) {
    case 15: case 18: case 21:
        idx = func_0028b040(jiminy_list_sel);
        break;
    case 16: case 19: case 22:
        idx = func_00276638(15);
        break;
    default:
        return;
    }
    s16 id = jm_dic_work->ids[idx];
    if (test_bit_global_array(tbl + id * 36) == 0) return;
    u32 uid = id;
    if (bits[uid >> 5] & (1 << (uid & 31))) return;
    Tz__JmNewInfo__SetCharaFlg(id);
    switch (k) {
    case 15: case 18: case 21: {
        idx = func_002891e8(jiminy_list_sel);
        u8* o = base + idx * 0x198 + 0xa998;
        if (dk_obj2d_is_registered(o) != 0) func_00138c10(o, 93);
        break;
    }
    }
}
}  // namespace n0029eaa8

// .rodata 0x374a9c-0x374aac: pad word + this file's const values, read by other code as extern D_
namespace r00374a9c {
extern const u32 R_00374a9c[1] asm("D_00374a9c") __attribute__((aligned(4))) = { 0x0 };
extern const u32 R_00374aa0[2] asm("D_00374aa0") __attribute__((aligned(4))) = { 0x8fc, 0x0 };
extern const u32 R_00374aa8[1] asm("D_00374aa8") __attribute__((aligned(4))) = { 0x3e4 };
}  // namespace r00374a9c

// 0029ec40 (was src/anon/batch_w50.cpp)
namespace n0029ec40 {
extern u16 D_00374aa0[] asm("D_00374aa0");
/*TARGET 0029ec40*/
// Is id in the zero-terminated u16 list?
s32 find_halfword_in_table(u32 id) asm("find_halfword_in_table");
// Is id in the zero-terminated u16 list?
s32 find_halfword_in_table(u32 id) {
    s32 r = 0;
    for (s32 i = 0; D_00374aa0[i]; i++) {
        if (D_00374aa0[i] == id) { r = 1; break; }
    }
    return r;
}
}  // namespace n0029ec40

// 0029ec98 (was src/anon/batch_w51.cpp)
namespace n0029ec98 {
// 0028ff18: moved to src/anon/unit_0028f1e0.cpp

extern u16 D_00374aa8[] asm("D_00374aa8");
/*TARGET 0029ec98*/
// Is id in the zero-terminated list?
s32 table_contains_short(u32 id) asm("table_contains_short");
// Is id in the zero-terminated list?
s32 table_contains_short(u32 id) {  // table_contains_short
    s32 r = 0;
    for (s32 i = 0; D_00374aa8[i] != 0; i++) {
        if (D_00374aa8[i] == id) {
            r = 1;
            break;
        }
    }
    return r;
}
}  // namespace n0029ec98

// 0029ecf0 (was src/anon/batch_wcx2.cpp)
namespace n0029ecf0 {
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
// --------------------
struct T29ecf0 { u8 pad[8]; s16 idx[1]; };
extern T29ecf0* jm_dic_work asm("jm_dic_work");
s32 func_00287bc0() asm("func_00287bc0");
u8* func_00294000_x9122(s32) asm("func_00294000");
s32 Tz__JmDic__GetCur2World(s32) asm("Tz__JmDic__GetCur2World");
s32 func_002954e0(s32) asm("func_002954e0");
s32 test_bit_global_array(u8*) asm("test_bit_global_array");
// Returns whether Journal character entry `a` can be selected, depending on the menu
// mode (world list, character list or detail).
/*TARGET 0029ecf0*/
s32 Tz__JmDic__SelCheck(s32 a) asm("Tz__JmDic__SelCheck");
s32 Tz__JmDic__SelCheck(s32 a) {
    s32 n = func_00287bc0();
    u8* base = func_00294000_x9122(3) + 16;
    switch (n) {
    case 14:
        if (a < 0) return 1;
        return func_002954e0(Tz__JmDic__GetCur2World(a)) != 0;
    case 15: case 18: case 21:
        if (a < 0) return 1;
        return test_bit_global_array(base + jm_dic_work->idx[a] * 36) != 0;
    case 16: case 19: case 22:
        return 1;
    }
    return 0;
}
}  // namespace n0029ecf0
#undef QCOPY

// 0029edb8 (was src/anon/batch_w1588.cpp)
namespace n0029edb8 {
void* func_00103570(void) asm("func_00103570");
void* func_001063c0(u32, void*) asm("func_001063c0");
void memset(void*, s32, u32) asm("memset");
extern void* jm_ansem_work asm("jm_ansem_work");
/*TARGET 0029edb8*/
void Tz__JmAnsem__Init(void) asm("Tz__JmAnsem__Init");
void Tz__JmAnsem__Init(void) {  // alloc_global_obj
    jm_ansem_work = func_001063c0(20, func_00103570());
    memset(jm_ansem_work, 0, 20);
}
}  // namespace n0029edb8

// 0029edf8 (was src/anon/batch_w1588.cpp)
namespace n0029edf8 {
void func_00106420(void*) asm("func_00106420");
extern void* jm_ansem_work asm("jm_ansem_work");
/*TARGET 0029edf8*/
// 0x002a9570: definition moved into src/anon/unit_002a92a0.cpp

void Tz__JmAnsem__Exit(void) asm("Tz__JmAnsem__Exit");
// 0x002a9570: definition moved into src/anon/unit_002a92a0.cpp

void Tz__JmAnsem__Exit(void) {  // release_global_obj
    if (jm_ansem_work) {
        func_00106420(jm_ansem_work);
        jm_ansem_work = 0;
    }
}
}  // namespace n0029edf8

// 0029ee30 (was src/anon/misc_2.cpp)
namespace n0029ee30 {
/*TARGET 0029ee30*/
void Tz__JmAnsem__FadeOutAll(void* self) asm("_Z23Tz__JmAnsem__FadeOutAllPv");
void Tz__JmAnsem__FadeOutAll(void* self) {}
}  // namespace n0029ee30

// 0029ee38 (was src/anon/tiny_auto80_queue.cpp)
namespace n0029ee38 {
u32 func_00274ac8(...) asm("_ZN2Tz6Jiminy13JmCommonLeaveEv");
u32 func_00287bc0(...) asm("func_00287bc0");
// Leaves the Ansem Report sprites when that Journal page is the current mode.
/*TARGET 0029ee38*/
void Tz__JmAnsem__LeaveAll() asm("_Z21Tz__JmAnsem__LeaveAllv");
void Tz__JmAnsem__LeaveAll() {
    if ((u32)(func_00287bc0() - 24u) < 2u) {
        func_00274ac8();
    }
}
}  // namespace n0029ee38

// 0029ee68 (was whole asm src/anon/asm_0029ee68.s; Jiminy list page init, up to 10 rows)
// Natural shapes that mattered: one `n` for the row count and the scroll-bar count (if/else clamps),
// `id` re-read before the loop with `id + 1` in the loop, `i * step` and `&cursor[i]` left to the
// strength reducer, and the second table row taken once into a local before the loop.
namespace n0029ee68 {
extern s32 jiminy_item_image asm("jiminy_item_image");
extern s32 jiminy_item_seq asm("jiminy_item_seq");
extern s32 jiminy_list_sel asm("jiminy_list_sel");
extern s32 jiminy_layout asm("jiminy_layout");
extern s32 jiminy_scroll_bar asm("jiminy_scroll_bar");
extern s32 tz_menu_priority asm("tz_menu_priority");
struct RD { s8 x0; s8 x1; s8 x2; s8 x3; u16 x4; s8 items[1]; };
extern RD* jm_ansem_work asm("jm_ansem_work");
struct Lay { u8 pad[40]; s32 img; };
struct Obj { u8 pad[408]; s32 x198; u8 pad2[8]; u32 x1a4; u8 pad3[4]; s32 x1ac; s32 x1b0; void* x1b4; };
struct Cur { u8 pad[408]; };
void setOffsetPos(void*, s32, s32) asm("func_00138c68");
void reset_alpha(void*) asm("func_001395f8");
void obj_xyoff(void*) asm("func_00139620");
s32 yi_img(s32, s32) asm("func_00236ca8");
s32 yi_cr(void*) asm("func_0023aa78");
s32 yi_unit(void*, s32) asm("func_0023c4b8");
Lay* lay_get(s32) asm("func_0023f1b0");
u8* jm_parent() asm("func_00276348");
s32 jm_curpos(s32) asm("func_00276608");
s32 jm_curtop(s32) asm("func_00276620");
u8* jm_scrbar() asm("func_00276678");
void jm_hide(s32) asm("func_002766b0");
u8* jm_seqtbl() asm("func_002766d0");
void Tz__Jiminy__CreateCover() asm("Tz__Jiminy__CreateCover");
s32 mb_mode() asm("func_00287bc0");
void sel_set(s32) asm("func_00287cc0");
void Tz__Select__SetItem(s32, s32, s32, s32, s32, s32, s16*, s16*) asm("Tz__Select__SetItem");
Obj* sel_item(s32, s32) asm("func_002891b8");
void Tz__Select__SetCurrent(s32, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void Tz__Select__SetSelectMax(s32, s32) asm("Tz__Select__SetSelectMax");
void Tz__Select__SetSelectTop(s32, s32) asm("Tz__Select__SetSelectTop");
void Tz__Select__SetPageMode(s32, s32) asm("Tz__Select__SetPageMode");
void set_field28_half(s32, s32) asm("set_field28_half");
void Tz__ScrollBar__Create(s32, s32, s32, s32, u8*, s32, s32, u8*, s32) asm("Tz__ScrollBar__Create");
void pz_cfo(void*, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
void mc_as(void*, void*) asm("func_0028dcc0");
s32 Tz__SelHist__isExist(s32) asm("Tz__SelHist__isExist");
void Tz__SelHist__Create(s32, s32, s32) asm("Tz__SelHist__Create");
void Tz__JmAnsem__GetHaveReport() asm("Tz__JmAnsem__GetHaveReport");
void Tz__JmAnsem__UpdateTopList() asm("Tz__JmAnsem__UpdateTopList");
void select_id_by_state_b() asm("select_id_by_state_b");
void Tz__JmAnsem__UpdateNewMark() asm("Tz__JmAnsem__UpdateNewMark");
// Sets up the Ansem report list in the Journal: creates the list and cover and
// enables the reports the player has found.
/*TARGET 0029ee68*/
void Tz__JmAnsem__SetupTop(void) asm("Tz__JmAnsem__SetupTop");
void Tz__JmAnsem__SetupTop(void) {
    s16 tab[2][4];
    s32 step;
    u8* w2;
    s32 id;
    s32 n;
    s32 i;

    u8* cam = jm_parent();
    u8* w = jm_seqtbl();
    Tz__JmAnsem__GetHaveReport();
    if (Tz__SelHist__isExist(0) == 0) {
        Tz__SelHist__Create(0, -1, 0);
    }
    for (i = 0; i < 2; i++) {
        for (s32 j = 0; j < 4; j++) {
            tab[i][j] = 2;
        }
    }
    s16* r1 = tab[1];
    w2 = w + 0x4C8;
    id = tz_menu_priority - 1;
    Tz__Jiminy__CreateCover();
    pz_cfo(w, id, jiminy_item_seq, jiminy_item_image, jiminy_layout, 90, -1, 0);
    obj_xyoff(w);
    mc_as(w, cam);
    pz_cfo(w2, id, jiminy_item_seq, jiminy_item_image, jiminy_layout, 95, -1, 0);
    obj_xyoff(w2);
    mc_as(w2, cam);
    step = yi_cr(w + 0x18);
    s32 t = jm_ansem_work->x0;
    if (t < 10) n = t; else n = 10;
    id = tz_menu_priority;
    for (i = 0; i < n; i++) {
        Tz__Select__SetItem(jiminy_list_sel, i, jiminy_item_seq, jiminy_item_image, jiminy_layout, -1, tab[0], r1);
        Obj* o = sel_item(jiminy_list_sel, i);
        obj_xyoff(o);
        mc_as(o, w);
        setOffsetPos(o, 0, i * step);
        o->x1ac = 3;
        u32 bf = 3u << 29;
        bf |= 8;
        o->x1a4 = bf;
        reset_alpha(o);
        Cur* c = (Cur*)(w + 0xA998) + i;
        pz_cfo(c, id + 1, jiminy_item_seq, jiminy_item_image, jiminy_layout, 2, -1, 0);
        mc_as(c, o);
    }
    s32 cnt = jm_ansem_work->x0;
    Tz__Select__SetCurrent(jiminy_list_sel, jm_curpos(mb_mode()), 0, -1, -1);
    Tz__Select__SetSelectMax(jiminy_list_sel, cnt);
    Tz__Select__SetSelectTop(jiminy_list_sel, jm_curtop(mb_mode()));
    if (cnt >= 2) {
        Tz__Select__SetPageMode(jiminy_list_sel, 1);
        set_field28_half(jiminy_list_sel, 10);
    }
    id = tz_menu_priority;
    if (cnt > 10) n = cnt; else n = 10;
    s32 a = yi_unit(lay_get(jiminy_layout), jiminy_item_seq);
    s32 b = yi_img(lay_get(jiminy_layout)->img, jiminy_item_image);
    Tz__ScrollBar__Create(jiminy_scroll_bar, id, a, b, jm_scrbar(), n, 10, w2, 0);
    Tz__JmAnsem__UpdateTopList();
    Tz__JmAnsem__UpdateNewMark();
    select_id_by_state_b();
    jm_hide(1);
    sel_set(0);
}
}  // namespace n0029ee68
