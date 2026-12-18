/*
 * System overview: the item stat window of the menus (Tz::ItemStat) and menu data loading.
 * What it does in the game: in the Items, Equip and Status pages, shows an item's name, description
 *   and stats, and works out how Strength, Magic, Defense and elemental resistance would change if
 *   the selected item replaced the equipped one; marks the stats that change and new items.
 * Main functions: Tz__ItemStat__Update/UpdateNewItem/UpdateNextStat/UpdateNowStat, CreateEquip,
 *   CheckParam, CalcElem, itemstat_calc_strength/magic/defense_change, ClearSeq; LoadData::Request
 *   and Tz::LoadDataFlush (menu data loading and the cache flush thread).
 * Globals: probably the item table and the party save data (read through helpers here).
 * Connections: the menu font sequences for the numbers, and the battle save records (party stats).
 */
#include "../common/types.h"
#include "../kn/fvector.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../tozawa/cmenu_selector.hpp"
#include "../tozawa/cmenu_slbase.hpp"
#include "../tz/ui_accessors.hpp"
#include "../tozawa/jm_info.hpp"
#include "../tozawa/file_address_layout.hpp"
#include "../tozawa/item_stat.hpp"
#include "unit_0019fb70_structs.hpp"
#include "../global/task.h"

// Item parameter record (YS__ITEM_TABLE__get_param / ItemStatLayout::default_param).
struct U290ItemParam { u8 field_0; u8 field_1; u16 field_2; u8 stat[4]; u8 field_8; u8 resist[4]; };
// Item table entry (YS__ITEM_TABLE__Get).
struct U290ItemEntry { u8 pad_0x0[8]; u16 msg_id; };
#include "../harata/libdk/obj2d.hpp"
#include "../tozawa/load_data.hpp"

// 00290f78 (from src/tozawa/item_stat.cpp)
namespace Tz {
u32 u_call4_00139d78_is(u32) asm("_Z22dk_obj2d_is_registeredjjjj");
void dk_Sprite_setNum_raw_is(u32, u32) asm("_ZN2dk6Sprite6setNumEi");
u32 wtarget_002fde18_is(u32, u32, u32) asm("_Z6memsetjjjj");
void func_00290d68_is(...) asm("Tz__ItemStat__CreateSeq");
void func_00290f78_is(...) asm("_ZN2Tz8ItemStat8ClearSeqEv");
u32 func_00291380_is(...) asm("Tz__ItemStat__CheckParam");
void func_00291510_is(...) asm("Tz__ItemStat__Update");
void func_00291ba8_is(...) asm("itemstat_update_line");
// Clears the text sequences of the item stat window (sets the font sequences and numbers
// back to empty).
void* ItemStat::ClearSeq() {
    s32 self = (s32)this;
    s32 row;
    s32 fontSeq;
    s32 rowEnd;
    s32 sprite;

    rowEnd = self + 2180;
    row = self;
    fontSeq = GetFontSeq(0);
    do {
        sprite = row + 4;
        if (u_call4_00139d78_is(sprite) != 0) {
            dk_Sprite_setNum_raw_is(sprite, fontSeq);
            ((DkSpriteMessage*)sprite)->text = 0;
        }
        sprite = row + 2184;
        if (u_call4_00139d78_is(sprite) != 0) {
            dk_Sprite_setNum_raw_is(sprite, fontSeq);
            ((DkSpriteMessage*)sprite)->text = 0;
        }
        row += 436;
    } while (row < rowEnd);

    sprite = self + 4364;
    row = 14;
    do {
        if (u_call4_00139d78_is(sprite) != 0) {
            dk_Sprite_setNum_raw_is(sprite, fontSeq);
            ((DkSpriteMessage*)sprite)->text = 0;
        }
        row -= 1;
        sprite += 436;
    } while ((s32)row >= 0);

    return (void*)wtarget_002fde18_is(self + 10904, 0, 120);
}
}  // namespace Tz

// 00291068 (from src/tozawa/item_stat.cpp)
namespace Tz {
u32 u_call4_00139d78_is(u32) asm("_Z22dk_obj2d_is_registeredjjjj");
void dk_Sprite_setNum_raw_is(u32, u32) asm("_ZN2dk6Sprite6setNumEi");
u32 wtarget_002fde18_is(u32, u32, u32) asm("_Z6memsetjjjj");
void func_00290d68_is(...) asm("Tz__ItemStat__CreateSeq");
void func_00290f78_is(...) asm("_ZN2Tz8ItemStat8ClearSeqEv");
u32 func_00291380_is(...) asm("Tz__ItemStat__CheckParam");
void func_00291510_is(...) asm("Tz__ItemStat__Update");
void func_00291ba8_is(...) asm("itemstat_update_line");
// Recomputes the shown stats for an item change: base, item bonuses, checks and the
// final values.
void ItemStat::UpdateNowStat(s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    u32 s19 = (u32)a1;
    u32 self = (u32)this;
    u32 s17 = (u32)a2;
    u32 s20 = (u32)a4;
    u32 s21 = (u32)a5;

    func_00290d68_is(self, (u32)a3);
    func_00290f78_is(self);
    u32 checkResult = func_00291380_is(self, s17);
    func_00291510_is(self, s19, s17, checkResult);
    func_00291ba8_is(self, s19, s17, s20, s21, checkResult);
}
}  // namespace Tz

// 00291110 (from src/anon/batch_w88.cpp)
namespace n00291110 {
void Tz__ItemStat__CreateSeq(u32, u32) asm("Tz__ItemStat__CreateSeq");
void func_00290f78(u32) asm("func_00290f78");
u32 Tz__ItemStat__CheckParam(u32, u32) asm("Tz__ItemStat__CheckParam");
void Tz__ItemStat__Update(u32, u32, u32, u32) asm("Tz__ItemStat__Update");
void Tz__ItemStat__UpdateNewItem(u32, u32, u32, u32, u32) asm("Tz__ItemStat__UpdateNewItem");
void Tz__ItemStat__UpdateNextStat(u32, u32, u32, u32, u32, u32, u32) asm("Tz__ItemStat__UpdateNextStat");
// Creates the equipment stat display, marking the stats that change.
void Tz__ItemStat__CreateEquip(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g) asm("Tz__ItemStat__CreateEquip");
void Tz__ItemStat__CreateEquip(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g) {
    Tz__ItemStat__CreateSeq(a, e);
    func_00290f78(a);
    u32 m = (Tz__ItemStat__CheckParam(a, c) | Tz__ItemStat__CheckParam(a, d)) & ~0x100;
    Tz__ItemStat__Update(a, b, c, m);
    Tz__ItemStat__UpdateNewItem(a, b, c, d, m);
    Tz__ItemStat__UpdateNextStat(a, b, c, d, f, g, m);
}
}  // namespace n00291110

// 002911f8 (from src/anon/auto80_199_queue.cpp)
namespace n002911f8 {
u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
// Checks whether the item stat window's sprites still exist (are registered).
void Tz__ItemStat__isExist(u32 self) asm("Tz__ItemStat__isExist");
void Tz__ItemStat__isExist(u32 self) {
    u32 row = self;
    s32 index = 0;
    u32 s18 = self;

    for (;;) {
        if (dk_obj2d_is_registered(row + 4) != 0) {
            break;
        }
        if (dk_obj2d_is_registered(row + 2184) != 0) {
            break;
        }
        index += 1;
        u32 cont = (u32)(index < 5);
        row += 436;
        if (cont != 0) {
            continue;
        }
        {
            row = s18 + 4364;
            index = 0;
            u32 arg = row;
            for (;;) {
                if (dk_obj2d_is_registered(arg) != 0) {
                    break;
                }
                index += 1;
                if (index >= 15) {
                    break;
                }
                row += 436;
                arg = row;
            }
            break;
        }
    }
}
}  // namespace n002911f8

// 00291288 (from src/anon/batch_w90.cpp)
namespace n00291288 {
struct VObj { void** vt; };
typedef DkSpriteMessage SprMsg;
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
// 00265ab8: stop every active effect slot.
typedef void (*VoidFn)(void*);
static inline void StopIfActive(VObj* o) { if (dk_obj2d_is_registered(o)) ((VoidFn)o->vt[5])(o); }
// 00291288
void statwin_stop_all_parts(u8* self) asm("statwin_stop_all_parts");
void statwin_stop_all_parts(u8* self)
{
    // p walks one row (0x1b4 bytes) per step, so p's label[0]/value[0]/stat[0] are row i
    Tz::ItemStatLayout* p = (Tz::ItemStatLayout*)self;
    s32 i;
    for (i = 4; i >= 0; i--) {
        StopIfActive((VObj*)p->label);
        StopIfActive((VObj*)p->value);
        p = (Tz::ItemStatLayout*)((u8*)p + sizeof(SprMsg));
    }
    p = (Tz::ItemStatLayout*)self;
    for (i = 14; i >= 0; i--) {
        StopIfActive((VObj*)p->stat);
        p = (Tz::ItemStatLayout*)((u8*)p + sizeof(SprMsg));
    }
}
}  // namespace n00291288

// 00291358 (from src/tozawa/item_stat.cpp)
namespace n00291358 {
// plain function: a member named Clear makes the build registry take LoadData::Clear (0x292690) for this file
void* ClearSeq(void*) asm("_ZN2Tz8ItemStat8ClearSeqEv");
void ItemStat_Clear(void* p) asm("_ZN2Tz8ItemStat5ClearEv");
void ItemStat_Clear(void* p) { static_cast<void>(ClearSeq(p)); }
}  // namespace n00291358

// 00291370 (from src/tozawa/item_stat.cpp)
namespace Tz {
s32 ItemStat::GetFontSeq(s32 idx) { return ((ItemStatLayout*)this)->font_seq[idx]; }
}  // namespace Tz

// 00291380 (from src/anon/perm_00291380.cpp)
namespace n00291380 {
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
u8 *find_or_default_offset() asm("find_or_default_offset");
u8 *YS__ITEM_TABLE__Get(u32) asm("YS__ITEM_TABLE__Get");
s32 item_kind_in_list(u32, u32) asm("item_kind_in_list");
inline int inline_fn(u8 *arg0, int arg1)
{
  return arg0[2] == arg1;
}
// Tells whether item `id` has stat parameter `a` to show (looks up the item
// table and the item kind). Returns non-zero when it does.
u32 Tz__ItemStat__CheckParam(u32 a, u32 id) asm("Tz__ItemStat__CheckParam");
u32 Tz__ItemStat__CheckParam(u32 a, u32 id)
{
  u32 r;
  u8 *p;
  u8 *q;
  if (id == 0)
  {
    return 0;
  }
  r = 6;
  p = find_or_default_offset();
  q = YS__ITEM_TABLE__Get(id);
  if (!item_kind_in_list(a, id))
  {
    r = 248;
    if (q[2] != 14)
    {
      r = 0;
      if (inline_fn(q, 15))
      {
        r = 7;
      }
    }
  }
  if (p[7])
  {
    r |= 1;
  }
  if (p[4])
  {
    r |= 2;
  }
  if (p[5])
  {
    r |= 4;
  }
  if (p[6])
  {
    r |= 8;
  }
  if (p[9] != 100)
  {
    r |= 16;
  }
  if (p[10] != 100)
  {
    r |= 32;
  }
  if (p[11] != 100)
  {
    r |= 64;
  }
  if (p[12] != 100)
  {
    r |= 128;
  }
  if (item_kind_in_list(a, id) && (((U290ItemParam*)p)->field_2))
  {
    r |= 256;
  }
  return r;
}
}  // namespace n00291380

// 002914a8 (from src/anon/batch_w40.cpp)
namespace n002914a8 {
u8* YS__ITEM_TABLE__Get(u32) asm("YS__ITEM_TABLE__Get");
extern s8 D_00374488[] asm("D_00374488");
// Is the item's kind byte in the -1 terminated list?
s32 item_kind_in_list(u32 a0, u32 a1) asm("item_kind_in_list");
s32 item_kind_in_list(u32 a0, u32 a1) {
    s32 r = 0;
    u8* v = YS__ITEM_TABLE__Get(a1);  // table24_find_by_id
    for (s32 i = 0; D_00374488[i] >= 0; i++) {
        if (v[2] == D_00374488[i]) { r = 1; break; }
    }
    return r;
}
}  // namespace n002914a8

// 00291510 (from src/anon/batch_w2457.cpp)
namespace n00291510 {
typedef DkSpriteMessage SprMsg;
extern u16 D_00374548[] asm("D_00374548");
extern u16 D_00374560[] asm("D_00374560");
extern u32 str_d_percent_item_stat asm("str_d_percent_item_stat");
extern u32 str_d_item_stat asm("str_d_item_stat");
u8* find_or_default_offset(u8*, s32) asm("find_or_default_offset");
s32 func_0023aa18(u8*) asm("func_0023aa18");
s32 func_0023aa38(u8*) asm("func_0023aa38");
s32 func_0023aa78(u8*) asm("func_0023aa78");
void func_00138c10(u8*, s32) asm("func_00138c10");
void func_00138c68(u8*, s32, s32) asm("func_00138c68");
s32 YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
s32 func_00291370(u8*, s32) asm("func_00291370");
void func_0028dcc0(u8*, u8*) asm("func_0028dcc0");
u8* YS__ITEM_TABLE__Get(s32) asm("YS__ITEM_TABLE__Get");
void YS__MESSAGE__Sprintf(u8*, u32*, s32) asm("YS__MESSAGE__Sprintf");
// Refreshes the item info box for item `id`: name, description and the stat
// numbers from the item table; `mode` and `mask` pick which lines are shown.
void Tz__ItemStat__Update(u8* obj, s32 mode, s32 id, s32 mask) asm("Tz__ItemStat__Update");
void Tz__ItemStat__Update(u8* obj, s32 mode, s32 id, s32 mask)
{
    Tz::ItemStatLayout* w = (Tz::ItemStatLayout*)obj;
    u8* p = find_or_default_offset(obj, id);
    s32 c;
    switch (mode) {
    case 0:
    case 4:
        c = w->font_seq[7];
        break;
    case 1:
        c = w->font_seq[8];
        break;
    case 2:
        c = w->font_seq[10];
        break;
    case 3:
    default:
        c = w->font_seq[12];
        break;
    }
    s32 k = 0;
    s32 t;
    u8* o = (u8*)w->label[0].sprite.parent + 24;
    s32 x2, y2;
    s32 X = func_0023aa18(o);
    s32 Y = func_0023aa38(o);
    for (u32 i = 0; (s32)i < 9; i++) {
        if (((mask >> i) ^ 1) & 1) continue;
        u8* e = obj + k * 436 + 4;
        if (mode == 1 && i == 8) c = w->font_seq[9];
        func_00138c10(e, c);
        s32 x = X;
        s32 h = func_0023aa78(e + 24);
        x2 = func_0023aa18(e + 24);
        y2 = func_0023aa38(e + 24);
        s32 y = Y + h * k;
        func_00138c68(e, x, y);
        if (mode != 0) t = D_00374560[i];
        else t = D_00374548[i];
        if (t == 0) t = D_00374548[i];
        ((SprMsg*)e)->text = YS__MESSAGE__Get(t);
        if (mode - 2u < 2) {
            e = obj + k * 436 + 2184;
            if (mode == 2) t = w->font_seq[11];
            else t = w->font_seq[13];
            func_00138c10(e, t);
            func_00138c68(e, X, y);
        }
        x = x2;
        y = y2;
        e = obj + k * 436 + 4364;
        if ((mode == 0 || mode == 4) && i == 8) y += h;
        if (mode == 3) {
            t = func_00291370(obj, 0);
            x = 0;
            y = 0;
            func_0028dcc0(e, obj + k * 436 + 2184);
        } else if (i == 8) {
            t = func_00291370(obj, 2);
            func_0028dcc0(e, obj + k * 436 + 4);
        } else {
            t = func_00291370(obj, 0);
            func_0028dcc0(e, obj + k * 436 + 4);
        }
        func_00138c68(e, x, y);
        func_00138c10(e, t);
        t = -1;
        switch (i) {
        case 0: t = p[7]; break;
        case 1: t = p[4]; break;
        case 2: t = p[5]; break;
        case 3: t = p[6]; break;
        case 4: t = p[9]; break;
        case 5: t = p[10]; break;
        case 6: t = p[11]; break;
        case 7: t = p[12]; break;
        case 8: t = ((U290ItemParam*)p)->field_2; break;
        }
        ((SprMsg*)e)->align_type = 1;
        if (i == 8) {
            u8* it = YS__ITEM_TABLE__Get(t);
            if (mode == 1) ((SprMsg*)e)->align_type = 2;
            ((SprMsg*)e)->text = YS__MESSAGE__Get(((U290ItemEntry*)it)->msg_id);
        } else {
            if (i - 4 < 4) YS__MESSAGE__Sprintf(obj + k * 8 + 10904, &str_d_percent_item_stat, 100 - t);
            else YS__MESSAGE__Sprintf(obj + k * 8 + 10904, &str_d_item_stat, t);
            ((SprMsg*)e)->text = (u32)(obj + k * 8 + 10904);
        }
        k++;
    }
}
}  // namespace n00291510

// 00291918 (from src/anon/batch_w1608.cpp)
namespace n00291918 {
void func_00138c10(u8*, s32) asm("func_00138c10");
void func_00138c68(u8*, s32, s32) asm("func_00138c68");
void YS__MESSAGE__Sprintf(u8*, u32*, s32) asm("YS__MESSAGE__Sprintf");
s32 func_0023aa18(u8*) asm("func_0023aa18");
s32 func_0023aa38(u8*) asm("func_0023aa38");
void func_0028dcc0(u8*, u8*) asm("func_0028dcc0");
s32 func_00291370(u8*, s32) asm("func_00291370");
u8* find_or_default_offset(u8*, s32) asm("find_or_default_offset");
extern u32 str_d_percent_item_stat asm("str_d_percent_item_stat");
extern u32 str_d_item_stat asm("str_d_item_stat");
// Updates the "new item" display for an item stat line: looks up the item entry, sets
// its text and colour and formats the value message. `mode`, `id1`, `id2` and `mask`
// pick the item and which parts to show.
void Tz__ItemStat__UpdateNewItem(u8* obj, s32 mode, s32 id1, s32 id2, s32 mask) asm("Tz__ItemStat__UpdateNewItem");
void Tz__ItemStat__UpdateNewItem(u8* obj, s32 mode, s32 id1, s32 id2, s32 mask) {
    u32 i;
    s32 k = 0;
    u8* p1 = find_or_default_offset(obj, id1);
    u8* p2 = find_or_default_offset(obj, id2);
    for (i = 0; (s32)i < 9; i++) {
        if (((mask >> i) ^ 1) & 1) continue;
        u8* e = obj + k * 436 + 0x888;
        s32 x, y;
        if (mode == 2) {
            x = 0;
            y = 0;
        } else {
            x = func_0023aa18(e + 0x18);
            y = func_0023aa38(e + 0x18);
        }
        s32 m = k + 5;
        u8* d = obj + m * 436 + 0x110c;
        func_0028dcc0(d, e);
        func_00138c68(d, x, y);
        s32 a = -1;
        s32 b = -1;
        switch (i) {
        case 0: a = p2[7]; b = p1[7]; break;
        case 1: a = p2[4]; b = p1[4]; break;
        case 2: a = p2[5]; b = p1[5]; break;
        case 3: a = p2[6]; b = p1[6]; break;
        case 4: a = p2[9]; b = p1[9]; break;
        case 5: a = p2[10]; b = p1[10]; break;
        case 6: a = p2[11]; b = p1[11]; break;
        case 7: a = p2[12]; b = p1[12]; break;
        }
        ((DkSpriteMessage*)d)->align_type = 1;
        if (i - 4 < 4) {
            s32 r;
            if (a < b) r = 6; else r = (b < a) ? 3 : 0;
            func_00138c10(d, func_00291370(obj, r));
            YS__MESSAGE__Sprintf(obj + m * 8 + 0x2a98, &str_d_percent_item_stat, 100 - a);
        } else {
            s32 r;
            if (b < a) r = 6; else r = (a < b) ? 3 : 0;
            func_00138c10(d, func_00291370(obj, r));
            YS__MESSAGE__Sprintf(obj + m * 8 + 0x2a98, &str_d_item_stat, a);
        }
        k++;
        ((DkSpriteMessage*)d)->text = (u32)(obj + m * 8 + 0x2a98);
    }
}
}  // namespace n00291918

// 00291ba8 (from src/anon/batch_w2500.cpp)
namespace n00291ba8 {
u8* func_001a1728(s32, s32) asm("func_001a1728");
void YS__SHEET__Free(u8*) asm("YS__SHEET__Free");
s32 func_00291370(u8*, s32) asm("func_00291370");
s32 func_0023aa78(u8*) asm("func_0023aa78");
s32 func_0023aa98(u8*) asm("func_0023aa98");
s32 func_0023aa18(u8*) asm("func_0023aa18");
s32 func_0023aa38(u8*) asm("func_0023aa38");
void func_00138c10(u8*, s32) asm("func_00138c10");
void func_00138c68(u8*, s32, s32) asm("func_00138c68");
void YS__MESSAGE__Sprintf(char*, const char*, ...) asm("YS__MESSAGE__Sprintf");
extern char str_d_percent_item_stat[] asm("str_d_percent_item_stat");
extern char str_d_item_stat[] asm("str_d_item_stat");
// Updates an item stat line for the Status or Equip page: reads the stats for the item
// and formats the value, colour and change arrow. `mode`, `a2`-`a4` and `mask` pick the
// item and the parts shown.
void itemstat_update_line(u8* w, s32 mode, s32 a2, s32 a3, s32 a4, s32 mask) asm("itemstat_update_line");
void itemstat_update_line(u8* w, s32 mode, s32 a2, s32 a3, s32 a4, s32 mask) {
    s32 z0 = mode != 0;
    if (z0 < 1) return;
    if (mode == 4) return;
    u8* r = func_001a1728(a3, a4);
    s32 base;
    if ((mode == 2)) base = ((Tz::ItemStatLayout*)w)->font_seq[11];
    else base = func_00291370(w, 2);
    s32 n = 0;
    u8* q = w + 28;
    s32 i = 0;
    func_0023aa78(q);
    s32 x = func_0023aa98(q);
    func_0023aa18(q);
    func_0023aa38(q);
    for (; __builtin_expect(i < 9, 1); i++) {
        bool off = !((mask >> i) & 1);
        if ((u8)off) continue;
        if (i == 8) continue;
        s32 k = n + 5;
        s32 v = mode == 1 ? x : 0;
        u8* o = w + k * 436 + 4364;
        func_00138c10(o, base);
        func_00138c68(o, v, 0);
        s32 val = -1;
        switch (i) {
        case 0: val = ((YsSheet*)r)->ap; break;
        case 1: val = ((YsSheet*)r)->attack; break;
        case 2: val = ((YsSheet*)r)->wisdom; break;
        case 3: val = ((YsSheet*)r)->defence; break;
        case 4: val = r[425]; break;
        case 5: val = r[426]; break;
        case 6: val = r[427]; break;
        case 7: val = r[428]; break;
        case 8: break;
        }
        if ((u32)(i - 4) < 4) YS__MESSAGE__Sprintf((char*)(w + k * 8 + 10904), str_d_percent_item_stat, 100 - val);
        else YS__MESSAGE__Sprintf((char*)(w + k * 8 + 10904), str_d_item_stat, val);
        n++;
        ((DkSpriteMessage*)o)->text = (u32)(w + k * 8 + 10904);
    }
    YS__SHEET__Free(r);
}
}  // namespace n00291ba8

// 00291de0 (from src/anon/batch_w1610.cpp)
namespace n00291de0 {
struct W1610Sl { u8 pad[408]; u8* name; u8 pad2[432 - 412]; s32 on; };
void func_00138c68(void*, s32, s32) asm("func_00138c68");
extern u8 str_d_percent_item_stat[] asm("str_d_percent_item_stat");
extern u8 str_d_item_stat[] asm("str_d_item_stat");
s32 func_001a1728(s32, s32) asm("func_001a1728");
void YS__SHEET__Free(s32) asm("YS__SHEET__Free");
s32 func_00291370(u8*, s32) asm("func_00291370");
s32 func_0023aa18(void*) asm("func_0023aa18");
s32 func_0023aa38(void*) asm("func_0023aa38");
void func_0028dcc0(void*, void*) asm("func_0028dcc0");
void func_00138c10(void*, s32) asm("func_00138c10");
void YS__MESSAGE__Sprintf(u8*, u8*, s32) asm("YS__MESSAGE__Sprintf");
s32 itemstat_calc_ap_change(u8*, s32*, s32, s32, s32) asm("itemstat_calc_ap_change");
s32 itemstat_calc_strength_change(u8*, s32*, s32, s32, s32) asm("itemstat_calc_strength_change");
s32 itemstat_calc_magic_change(u8*, s32*, s32, s32, s32) asm("itemstat_calc_magic_change");
s32 itemstat_calc_defense_change(u8*, s32*, s32, s32, s32) asm("itemstat_calc_defense_change");
s32 Tz__ItemStat__CalcElem(u8*, s32*, s32, s32, s32, s32) asm("Tz__ItemStat__CalcElem");
// Works out the stat changes shown when an item is equipped on the Items/Equip screen
// (AP, strength, magic, defence and so on) for the item and mode given, and writes them
// into the work record `w`.
void Tz__ItemStat__UpdateNextStat(u8* w, s32 mode, s32 p2, s32 p3, s32 p4, s32 p5, s32 mask) asm("Tz__ItemStat__UpdateNextStat");
void Tz__ItemStat__UpdateNextStat(u8* w, s32 mode, s32 p2, s32 p3, s32 p4, s32 p5, s32 mask) {
    s32 h = func_001a1728(p4, p5);
    if (mode != 2) func_00291370(w, 2);
    s32 n = 0;
    for (s32 i = 0; i < 9; i++) {
        if (!((mask >> i) & 1)) continue;
        if (i == 8) continue;
        W1610Sl* s;
        if (mode == 2) s = (W1610Sl*)(w + n * 436 + 2184);
        else s = (W1610Sl*)(w + n * 436 + 4);
        s32 k = n + 10;
        s32 x = func_0023aa18((u8*)s + 24);
        s32 y = func_0023aa38((u8*)s + 24);
        W1610Sl* d = (W1610Sl*)(w + k * 436 + 4364);
        func_0028dcc0(d, s);
        func_00138c68(d, x, y);
        s32 sel = -1;
        s32 res = 1;
        switch (i) {
        case 0: res = itemstat_calc_ap_change(w, &sel, p2, p3, h); d->on = 1; break;
        case 1: res = itemstat_calc_strength_change(w, &sel, p2, p3, h); d->on = 1; break;
        case 2: res = itemstat_calc_magic_change(w, &sel, p2, p3, h); d->on = 1; break;
        case 3: res = itemstat_calc_defense_change(w, &sel, p2, p3, h); d->on = 1; break;
        case 4: res = Tz__ItemStat__CalcElem(w, &sel, p2, p3, 1, h); d->on = 1; break;
        case 5: res = Tz__ItemStat__CalcElem(w, &sel, p2, p3, 2, h); d->on = 1; break;
        case 6: res = Tz__ItemStat__CalcElem(w, &sel, p2, p3, 3, h); d->on = 1; break;
        case 7: res = Tz__ItemStat__CalcElem(w, &sel, p2, p3, 4, h); d->on = 1; break;
        case 8: default: { s32 one = 1; d->on = one; } break;
        }
        s32 a = 6;
        if (res != 2) a = res ? 0 : 3;
        func_00138c10(d, func_00291370(w, a));
        if ((u32)(i - 4) < 4) YS__MESSAGE__Sprintf(w + k * 8 + 10904, str_d_percent_item_stat, sel);
        else YS__MESSAGE__Sprintf(w + k * 8 + 10904, str_d_item_stat, sel);
        n++;
        d->name = w + k * 8 + 10904;
    }
    YS__SHEET__Free(h);
}
}  // namespace n00291de0

// 002920c0 (from src/anon/sweep_002920c0_nsa.cpp)
namespace n002920c0 {
u8* find_or_default_offset(s32, s32) asm("find_or_default_offset");
void int_compare_lt2_eq1_gt0(s32, u32, u32) asm("int_compare_lt2_eq1_gt0");
// Works out the new AP value when one equipped item is swapped for another and compares the old and new values.
void itemstat_calc_ap_change(s32 a0, s32* a1, s32 a2, s32 a3, u8* sheet) asm("itemstat_calc_ap_change");
void itemstat_calc_ap_change(s32 a0, s32* a1, s32 a2, s32 a3, u8* sheet) {
    u8* x = find_or_default_offset(a0, a2);
    u8* y = find_or_default_offset(a0, a3);
    s32 v = ((YsSheet*)sheet)->ap;
    *a1 = v - x[7] + y[7];
    int_compare_lt2_eq1_gt0(a0, x[7], y[7]);
}
}  // namespace n002920c0

// 00292148 (from src/anon/sweep_00292148_nsa.cpp)
namespace n00292148 {
u8* find_or_default_offset(s32, s32) asm("find_or_default_offset");
void int_compare_lt2_eq1_gt0(s32, u32, u32) asm("int_compare_lt2_eq1_gt0");
// Works out the new Strength value when one equipped item is swapped for another and compares the old and new values.
void itemstat_calc_strength_change(s32 a0, s32* a1, s32 a2, s32 a3, u8* sheet) asm("itemstat_calc_strength_change");
void itemstat_calc_strength_change(s32 a0, s32* a1, s32 a2, s32 a3, u8* sheet) {
    u8* x = find_or_default_offset(a0, a2);
    u8* y = find_or_default_offset(a0, a3);
    s32 v = ((YsSheet*)sheet)->attack;
    *a1 = v - x[4] + y[4];
    int_compare_lt2_eq1_gt0(a0, x[4], y[4]);
}
}  // namespace n00292148

// 002921d0 (from src/anon/sweep_002921d0_nsa.cpp)
namespace n002921d0 {
u8* find_or_default_offset(s32, s32) asm("find_or_default_offset");
void int_compare_lt2_eq1_gt0(s32, u32, u32) asm("int_compare_lt2_eq1_gt0");
// Works out the new Magic value when one equipped item is swapped for another and compares the old and new values.
void itemstat_calc_magic_change(s32 a0, s32* a1, s32 a2, s32 a3, u8* sheet) asm("itemstat_calc_magic_change");
void itemstat_calc_magic_change(s32 a0, s32* a1, s32 a2, s32 a3, u8* sheet) {
    u8* x = find_or_default_offset(a0, a2);
    u8* y = find_or_default_offset(a0, a3);
    s32 v = ((YsSheet*)sheet)->wisdom;
    *a1 = v - x[5] + y[5];
    int_compare_lt2_eq1_gt0(a0, x[5], y[5]);
}
}  // namespace n002921d0

// 00292258 (from src/anon/sweep_00292258_nsa.cpp)
namespace n00292258 {
typedef struct E6 { u8 pad[6]; u8 b; } E6;
typedef struct S18c { u8 pad[0x18c]; u16 h; } S18c;
E6* find_or_default_offset(s32, s32) asm("find_or_default_offset");
s32 int_compare_lt2_eq1_gt0(s32, u32, u32) asm("int_compare_lt2_eq1_gt0");
// Works out the new Defense value when one equipped item is swapped for another and compares the old and new values.
void itemstat_calc_defense_change(s32 a0, s32* out, s32 a2, s32 a3, S18c* s) asm("itemstat_calc_defense_change");
void itemstat_calc_defense_change(s32 a0, s32* out, s32 a2, s32 a3, S18c* s) {
    E6* p = find_or_default_offset(a0, a2);
    E6* q = find_or_default_offset(a0, a3);
    *out = s->h - p->b + q->b;
    int_compare_lt2_eq1_gt0(a0, p->b, q->b);
}
}  // namespace n00292258

// 002922e0 (from src/anon/sweep_002922e0_nsa.cpp)
namespace n002922e0 {
struct Tbl { u8 p0[16]; u8 n0; u8 n1; u8 p12[2]; u16 a[8]; u16 b[8]; };
struct Obj { u8 p0[424]; u8 r[156]; Tbl* t; };
struct Rec { u8 p0[2]; u8 kind; };
u8* find_or_default_offset(u8*, u32) asm("find_or_default_offset");
Rec* YS__ITEM_TABLE__Get(u32) asm("YS__ITEM_TABLE__Get");
void int_compare_lt2_eq1_gt0(u8*, s32, s32) asm("int_compare_lt2_eq1_gt0");
// Works out the elemental resistance values of item `id` (or `alt`) for the item stats
// display and writes them to `out`.
void Tz__ItemStat__CalcElem(u8* p, s32* out, u32 id, u32 alt, u32 k, Obj* o) asm("Tz__ItemStat__CalcElem");
void Tz__ItemStat__CalcElem(u8* p, s32* out, u32 id, u32 alt, u32 k, Obj* o)
{
    s32 found = 0;
    find_or_default_offset(p, id);
    find_or_default_offset(p, alt);
    s32 base = 100 - o->r[k];
    u32 q = id ? id : alt;
    s32 kind;
    if (q) kind = YS__ITEM_TABLE__Get(q)->kind;
    else kind = -1;
    s32 v = 100;
    s32 i;
    for (i = 0; i < o->t->n0; i++) {
        u32 a = o->t->a[i];
        if (!found && kind == 14 && a == id) { a = alt; found = 1; }
        if (a) v = (v * find_or_default_offset(p, a)[k + 8] + 99) / 100;
    }
    for (i = 0; i < o->t->n1; i++) {
        u32 a = o->t->b[i];
        if (!found && kind == 15 && a == id) { a = alt; found = 1; }
        if (a) v = (v * find_or_default_offset(p, a)[k + 8] + 99) / 100;
    }
    *out = 100 - v;
    int_compare_lt2_eq1_gt0(p, base, 100 - v);
}
}  // namespace n002922e0

// 002924d0 (from src/anon/batch_w28.cpp)
namespace n002924d0 {
u32 YS__ITEM_TABLE__Get(u32) asm("YS__ITEM_TABLE__Get");
u8* YS__ITEM_TABLE__get_param(u32) asm("YS__ITEM_TABLE__get_param");
u8* find_or_default_offset(u8* p, u32 a) asm("find_or_default_offset");
u8* find_or_default_offset(u8* p, u32 a) {  // find_or_default_offset
    u8* r = a ? YS__ITEM_TABLE__get_param(YS__ITEM_TABLE__Get(a)) : p + 0x2b3c;
    return r ? r : p + 0x2b3c;
}
}  // namespace n002924d0

// 00292520 (from src/anon/tiny_auto80_queue.cpp)
namespace n00292520 {
// Compares two integers: 2 when less, 1 when equal, 0 when greater.
u32 int_compare_lt2_eq1_gt0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("int_compare_lt2_eq1_gt0");
u32 int_compare_lt2_eq1_gt0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = ((s32)r5 < (s32)r6);
    r2 = (u32)((s32)0u + (2));
    if (r15 == 0u) {
        r15 = ((s32)r6 < (s32)r5);
        r2 = ((u32)r15 < 0x00000001u);
    }
    return r2;
}
}  // namespace n00292520

// 00292540 (from src/anon/batch_w1666.cpp)
namespace n00292540 {
extern u8 tz_load_data_flushing asm("tz_load_data_flushing");
void func_00292540(void) asm("func_00292540");
void func_00292540(void) { tz_load_data_flushing = 0; }
}  // namespace n00292540

// 00292550 (from src/anon/tiny_wrappers_more.cpp)
namespace n00292550 {
extern "C" u32 Tz_LoadData_Clear(u32, u32, u32, u32) asm("_ZN2Tz8LoadData5ClearEi");
u32 loaddata_clear_13ec(u32 a0, u32 a1, u32 a2, u32 a3) asm("loaddata_clear_13ec");
u32 loaddata_clear_13ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    return Tz_LoadData_Clear(0x000013ecu, a1, a2, a3);
}
}  // namespace n00292550

// 00292568 (from src/tozawa/load_data.cpp)
namespace Tz {
u32 func_00170cd0_ld(...) asm("YS__CACHE_BUFF__IsFlushing");
void func_00170518_ld(...) asm("func_00170518");
extern u8 D_00360000_ld asm("D_00360000");
void YS_CACHE_BUFF_Flush_ld(TASK*) asm("_ZN2YS10CACHE_BUFF5FlushEP4TASK");
// Starts loading a data file, flushing the cache first unless told not to.
void LoadData::Request(const char* a0, s32 a1, bool a2) {
    u32 s16 = (u32)a0;
    u32 s17 = (u32)a1;
    if (((u32)a2 & 0xff) == 0) {
        func_00170cd0_ld();
    }
    func_00170518_ld(s16, s17, 0);
    u8* base = (u8*)&D_00360000_ld;
    base[-2888] = 1;
}
}  // namespace Tz

// 002925c0 (from src/anon/batch_w30.cpp)
namespace n002925c0 {
u8* func_00103eb0(void) asm("func_00103eb0");
u8* TASK_MANAGER__create_thread(u32, u32, u32, void*, u32) asm("TASK_MANAGER__create_thread");
void func_00292608(void*) asm("_ZN2Tz8LoadData9FlushTaskEP4TASK");
void func_00292620(void) asm("func_00292620");
}  // namespace n002925c0
namespace Tz {
void LoadDataFlush();
}
struct TaskOwnerV { u32 f_0; u32 f_4; };
// Starts the menu data flush thread with its finaliser.
void Tz::LoadDataFlush() {
    using namespace n002925c0;
    TaskOwnerV* t = (TaskOwnerV*)func_00103eb0();
    TASK* r = (TASK*)(TASK_MANAGER__create_thread(((TaskOwnerV*)t)->f_4, 0, 0x222e0, (void*)func_00292608, 4096));
    r->finalizer = (u32)func_00292620;
}

// 00292608 (from src/tozawa/load_data.cpp)
namespace Tz {
u32 func_00170cd0_ld(...) asm("YS__CACHE_BUFF__IsFlushing");
void func_00170518_ld(...) asm("func_00170518");
extern u8 D_00360000_ld asm("D_00360000");
void YS_CACHE_BUFF_Flush_ld(TASK*) asm("_ZN2YS10CACHE_BUFF5FlushEP4TASK");
void LoadData::FlushTask(TASK* task) { YS_CACHE_BUFF_Flush_ld(task); }
}  // namespace Tz

