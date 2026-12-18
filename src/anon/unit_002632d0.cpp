/*
 * System overview: the Items page of the pause (camp) menu, the menu help window, the "item got"
 *   pause and shop data checks (Tz::CmItem, Tz::CMenuHelp, Tz::ItemGet, Tz::IShopInfo).
 * What it does in the game: the Items page builds and sorts the item list per category and reacts
 *   to selection changes; the help window shows a line of help text at the bottom of the camp menu;
 *   ItemGet runs the item got info in a pause thread; IShopInfo checks the shop data header.
 * Main functions: Tz__CmItem__isSoraOnly/GetItemInfo/UpdateTopSelActive, cmitem_on_select_change;
 *   Tz__CMenuHelp__Create_2/SetLaySeqNum/isExist, CMenuHelp::Leave; Tz__ItemGet__Thread/PauseThread;
 *   Tz__IShopInfo__ChkData ("TZSH" magic, version 7).
 * Globals: tz_menu_priority, camp_menu_lay_unit_image, camp_menu_lay_unit_seq.
 * Connections: the item stat and item info windows (unit_00290f78.cpp, unit_00282c68.cpp).
 * Struct layouts: src/anon/unit_002632d0_structs.hpp.
 */
// Linked unit 0x002632d0-0x00263ee0 (one namespace per old matched source; class methods in their own namespace).
#include "../tozawa/cmenu_item.hpp"
#include "../tozawa/cmenu_slbase.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../common/types.h"
#include <stdarg.h>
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
#include "../tozawa/scroll_bar.hpp"
#include "../tozawa/cmenu_help.hpp"
#include "unit_00250fb8_structs.hpp"
#include "unit_002632d0_structs.hpp"

// 002632d0 (was src/anon/auto80_199_queue.cpp)
namespace n002632d0 {
// Returns the item table entry for list item `a0` in the item info list, or 0 when the
// list is empty.
/*TARGET 002632d0*/
u32 Tz__CmItem__isSoraOnly(u32 a0) asm("_Z22Tz__CmItem__isSoraOnlyj");
u32 Tz__CmItem__isSoraOnly(u32 a0) {
    u32 s1 = a0;
    u8* s0 = func_00281f20(func_00257130());

    u32 result = func_00281f18(func_00257130());
    if (result == 0) {
        return result;
    }

    u8* p = (u8*)((s1 * 6) + (u32)s0);
    return YS__ITEM_TABLE__Get((u32)(*(u16*)p));  // table24_find_by_id
}
}  // namespace n002632d0

// 00263340 (was src/anon/auto80_199_queue.cpp)
namespace n00263340 {
// Camp menu items: called when the selection changes. Kind 1 updates the equip list and
// help text, kind 10 updates the list text or redraws, others just update the help text.
/*TARGET 00263340*/
void cmitem_on_select_change(u32 a0, u32 a1) asm("_Z23cmitem_on_select_changejj");
void cmitem_on_select_change(u32 a0, u32 a1) {
    (void)a0;

    if (a1 == 1) {
        Tz__CmItem__UpdateEquipList();
        Tz__CmItem__UpdateHelpMess();
        return;
    }

    if (a1 != 10) {
        Tz__CmItem__UpdateHelpMess();
        return;
    }

    if (func_00289358() != 0) {
        Tz__CmItem__UpdateListMess();
        Tz__CmItem__DrawUpdate();
        return;
    }

    Tz__CmItem__DrawUpdate();
    Tz__CmItem__UpdateHelpMess();
}
}  // namespace n00263340

// 002633a8 (was src/anon/batch_w98.cpp)
namespace n002633a8 {
s32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
extern u32 tz_menu_priority asm("tz_menu_priority");
extern u32 camp_menu_lay_unit_image asm("camp_menu_lay_unit_image");
extern u32 camp_menu_lay_unit_seq asm("camp_menu_lay_unit_seq");
extern u32 camp_menu_lay asm("camp_menu_lay");
u8* func_00257770(u32) asm("func_00257770");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 Tz__MenuCursor__isExist(u32) asm("Tz__MenuCursor__isExist");
u8* func_0028d0e0(u32) asm("func_0028d0e0");
void func_0028d8c0(u8*, u32, u32, u32, u32, s32, s32, s32) asm("func_0028d8c0");
void func_0028dcc0(u8*, u32) asm("func_0028dcc0");
/*TARGET 002633a8*/
// Shows or hides the help window for an entry.
void Tz__CmItem__UpdateTopSelActive(u32 id, u8 show) asm("Tz__CmItem__UpdateTopSelActive");
// Shows or hides the help window for an entry.
void Tz__CmItem__UpdateTopSelActive(u32 id, u8 show) {
    u8* base = func_00257770(id);
    s32 k = func_00287bc0();
    u8* m = k == 11 ? base + 816 : base + 1224;
    if (k == 13) id = 1;
    s32 busy = dk_obj2d_is_registered(m);
    if (Tz__MenuCursor__isExist(id)) {
        if (!busy) {
            func_0028d8c0(m, tz_menu_priority + 2, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 290, -1, 0);
            func_0028dcc0(m, ((DkSprite*)func_0028d0e0(id))->parent);
        }
        if (show) func_0028dcc0(m, ((DkSprite*)func_0028d0e0(id))->parent);
    } else if (busy) {
        (*(void (**)(u8*))(*(u8**)m + 20))(m);
    }
}
}  // namespace n002633a8

// 002634c8 (was src/anon/tiny.cpp)
namespace n002634c8 {
void cmitem_set_category(s32) asm("_Z19cmitem_set_categoryjjjj");
/*TARGET 002634c8*/
void cmitem_set_category(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z19cmitem_set_categoryjjjj");
extern u8 D_0035f0b5_g asm("D_0035f0b5");
void cmitem_set_category(u32 a0, u32 a1, u32 a2, u32 a3) {
    D_0035f0b5_g = (u8)a0;
}
}  // namespace n002634c8

// 002634d8 (was src/anon/batch_w1592.cpp)
namespace n002634d8 {
extern s8 D_0035f0b5 asm("D_0035f0b5");
s32 func_00257130(void) asm("func_00257130");
void iteminfo_build(s32, s32, s32) asm("iteminfo_build");
void Tz__ItemInfo__SortItemInfo(s32) asm("Tz__ItemInfo__SortItemInfo");
// Builds and sorts the item info list for item category `a` (current category when
// negative), mapping the category to its info table index.
/*TARGET 002634d8*/
void Tz__CmItem__GetItemInfo(s32 a) asm("Tz__CmItem__GetItemInfo");
void Tz__CmItem__GetItemInfo(s32 a) {
    s32 n;
    if (a < 0) a = D_0035f0b5;
    switch (a) {
    case 2: n = 11; break;
    default:
    case 0: n = 0; break;
    case 1: n = 13; break;
    case 3: n = 12; break;
    case 4: n = 14; break;
    }
    iteminfo_build(func_00257130(), 0, n);
    Tz__ItemInfo__SortItemInfo(func_00257130());
}
}  // namespace n002634d8

// 00263570 (was src/anon/auto80_199_queue.cpp)
namespace n00263570 {
void func_00262768(void) asm("_Z13func_00262768v");
// Camp menu items: cycles the item category forward (`a0` = -10) or back through the 5
// categories and refreshes the list.
/*TARGET 00263570*/
void cmitem_cycle_category(s32 a0) asm("_Z21cmitem_cycle_categoryi");
void cmitem_cycle_category(s32 a0) {
    s32 t;

    if (a0 == -10) {
        t = *(u8*)&D_0035f0b5;
        t = t + 1;
        D_0035f0b5 = (u8)t;
        if ((s8)t >= 5) {
            D_0035f0b5 = 0;
        }
    } else {
        t = *(u8*)&D_0035f0b5;
        t = t - 1;
        D_0035f0b5 = (u8)t;
        if ((s8)t < 0) {
            D_0035f0b5 = 4;
        }
    }

    func_00262768();
}
}  // namespace n00263570

// 002635d8 (was src/anon/batch_w54.cpp)
namespace n002635d8 {
u8* Tz__CmItem__isSoraOnly(void) asm("Tz__CmItem__isSoraOnly");
// Returns 1 if the selected item's type is 0 or 1, otherwise 0.
/*TARGET 002635d8*/
s32 func_002635d8(void) asm("func_002635d8");
s32 func_002635d8(void) {
    s8 tbl[3] = {0, 1, -1};
    s32 r = 0;
    u8* v = Tz__CmItem__isSoraOnly();
    u8 c = v[2];
    s32 i;
    for (i = 0; tbl[i] >= 0; i++) {
        if (c == tbl[i]) {
            r = 1;
            break;
        }
    }
    return r;
}
}  // namespace n002635d8

// 00263660 (was src/anon/tiny_jal_wrappers.cpp)
namespace n00263660 {
u32 Tz__CmItem__isSoraOnly(u32, u32, u32, u32) asm("_Z22Tz__CmItem__isSoraOnlyjjjj");
/*TARGET 00263660*/
u32 is_halfword14_set(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z17is_halfword14_setjjjj");
u32 is_halfword14_set(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = Tz__CmItem__isSoraOnly(r4, r5, r6, r7);
    r2 = (u32)(*(u16*)((u32)r2 + (s32)(14)));
    r2 = ((u32)0u < (u32)r2);
    return r2;
}
}  // namespace n00263660

// 00263688 (was src/anon/batch_w2.cpp)
namespace n00263688 {
u16* Tz__CmItem__isSoraOnly() asm("Tz__CmItem__isSoraOnly");
u8 id_in_range_5_7_131(u16) asm("id_in_range_5_7_131");
/*TARGET 00263688*/
// 0x00258d58: definition moved into src/anon/unit_002588e8.cpp

u8 cmitem_cur_id_in_range_5_7_131(void) asm("cmitem_cur_id_in_range_5_7_131");
// 0x00258d58: definition moved into src/anon/unit_002588e8.cpp

u8 cmitem_cur_id_in_range_5_7_131(void) {
    return id_in_range_5_7_131(*Tz__CmItem__isSoraOnly());  // id_in_range_5_7_131
}
}  // namespace n00263688

// 002636b0 (was src/anon/batch_w49.cpp)
namespace n002636b0 {
// Returns 1 if the current id is in the -1-terminated list.
u16* Tz__CmItem__isSoraOnly(void) asm("Tz__CmItem__isSoraOnly");
extern s16 cm_item_sora_only_table[] asm("cm_item_sora_only_table");
// Item menu: returns 1 if the item id read through Tz__CmItem__isSoraOnly is in the -1-terminated
// id list cm_item_sora_only_table, else 0.
/*TARGET 002636b0*/
s32 cmitem_id_in_list(void) asm("cmitem_id_in_list");
s32 cmitem_id_in_list(void) {
    u16 k = *Tz__CmItem__isSoraOnly();
    s32 r = 0;
    for (s32 i = 0; cm_item_sora_only_table[i] >= 0; i++)
        if (cm_item_sora_only_table[i] == k) {
            r = 1;
            break;
        }
    return r;
}
}  // namespace n002636b0

// 00263720 (was src/anon/auto80_199_queue.cpp)
namespace n00263720 {
u32 Tz__CmItem__isSoraOnly(u32 a0) asm("_Z22Tz__CmItem__isSoraOnlyj");
u32 func_002811b0(u32, s32) asm("_ZN2Tz9PartyInfo10GetPartNumEi");
// Calls YS__ITEM__CanUse for the selected item and the given party member; the result is thrown
// away.
/*TARGET 00263720*/
void func_00263720(u32 a0) asm("_Z13func_00263720j");
void func_00263720(u32 a0) {
    u16 s0 = *(u16*)Tz__CmItem__isSoraOnly((u32)Tz::CmTop::GetSelectPos(10));
    u32 v0 = func_002811b0(cm_top_party_info, a0);
    u32 (*fp)(u32, u32) = YS__ITEM__CanUse;
    (void)fp((u32)s0, v0);
}
}  // namespace n00263720

// 00263778 (was src/anon/perm_00263778.cpp)
namespace n00263778 {
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
void func_0013dbb0(void) asm("func_0013dbb0");
short YS__ITEM__Use(u32, s32, s32, s32) asm("YS__ITEM__Use");
void func_001a3458(u32, s32) asm("func_001a3458");
s32 func_002570a0(s32) asm("func_002570a0");
u16 *Tz__CmItem__isSoraOnly(s32) asm("Tz__CmItem__isSoraOnly");
s32 func_002811b0(s32, s32) asm("func_002811b0");
extern s32 cm_top_party_info asm("cm_top_party_info");
// Camp item menu: uses the selected item on a party member.
/*TARGET 00263778*/
void Tz__CmItem__UseItem(s32 a0) asm("Tz__CmItem__UseItem");
void Tz__CmItem__UseItem(s32 a0)
{
  u16 id = *Tz__CmItem__isSoraOnly(func_002570a0(10));
  s32 v = func_002811b0(cm_top_party_info, a0);
  YS__ITEM__Use(id, v, 0, 100);
  func_001a3458(id, 100);
  func_0013dbb0();
}
}  // namespace n00263778

// 002637e8 (was src/anon/batch_w36.cpp)
namespace n002637e8 {
u32 func_002570a0(u32) asm("func_002570a0");
s32 func_002635d8(u32) asm("func_002635d8");
s32 is_halfword14_set(u32) asm("is_halfword14_set");
// Item menu: returns 1 when the item is usable, 0 when func_002635d8 reports a problem (only
// checked when `a` is 0), and -1 instead of 1 when the item's halfword-14 flag is not set.
/*TARGET 002637e8*/
s32 cmitem_check_usable(s32 a) asm("cmitem_check_usable");
s32 cmitem_check_usable(s32 a) {
    u32 h = func_002570a0(10);
    if (!a) a = func_002635d8(h) == 0;
    else a = 1;
    if (a == 1) {
        if (!is_halfword14_set(h)) a = -1;
    }
    return a;
}
}  // namespace n002637e8

// 00263858 (was src/anon/auto80_199_queue.cpp)
namespace n00263858 {
// Camp menu items: fixes the list cursor after item `a0` was removed, moving the cursor
// or scroll back one step when needed.
/*TARGET 00263858*/
void cmitem_fix_cursor_after_remove(s32 a0) asm("_Z30cmitem_fix_cursor_after_removei");
void cmitem_fix_cursor_after_remove(s32 a0) {
    s32 s0 = a0;
    s32 s1 = func_00257070(10);
    s32 v0 = func_00257088(10);

    if ((v0 + s1) < s0) {
        return;
    }

    if (s1 != 0) {
        s1 -= 1;
    } else {
        if (v0 != 0) {
            v0 -= 2;
        } else {
            s1 = 0;
        }
    }

    func_00257050(10, s1, v0);
}
}  // namespace n00263858

// 002638e0 (was src/anon/batch_w55.cpp)
namespace n002638e0 {
s32 func_00287bc0(void) asm("func_00287bc0");
// get_global_36ee90
s32 cmitem_check_usable(s32) asm("cmitem_check_usable");
/*TARGET 002638e0*/
// 0x0025d620: definition moved into src/anon/unit_002588e8.cpp

s32 Tz__CmItem__SelCheck(s32 a) asm("Tz__CmItem__SelCheck");
// 0x0025d620: definition moved into src/anon/unit_002588e8.cpp

s32 Tz__CmItem__SelCheck(s32 a) {
    s32 r = 0;
    switch (func_00287bc0()) {
    case 10: r = 1; break;
    case 1: r = 1; break;
    case 11: if (a >= 0) r = cmitem_check_usable(a) >= 0; break;
    default: r = 1; break;
    }
    return r;
}
}  // namespace n002638e0

// 00263960 (was src/anon/batch_w59.cpp)
namespace n00263960 {
// 0022b898: moved to src/sasa/musical_2d.cpp (linked unit)

// --- 00263960
// Store the parameters, then allocate and construct the 460-byte object.
extern u32 cmenu_help_image asm("cmenu_help_image");
extern u32 cmenu_help_seq asm("cmenu_help_seq");
extern u32 cmenu_help_layout asm("cmenu_help_layout");
extern u8* dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 tz_lay_seq_mess_vtable[] asm("tz_lay_seq_mess_vtable");
extern u32* cmenu_help_mess asm("cmenu_help_mess");
void Tz__CMenuHelp__SetLaySeqNum(u32, u32) asm("Tz__CMenuHelp__SetLaySeqNum");
void func_00239700(u32*) asm("func_00239700");
// Camp menu help init: stores the image, sequence and layout ids and the layout/sequence
// numbers, then allocates the help message sprite.
/*TARGET 00263960*/
void Tz__CMenuHelp__Init(u32 a, u32 b, u32 c, u32 d, u32 e) asm("Tz__CMenuHelp__Init");
void Tz__CMenuHelp__Init(u32 a, u32 b, u32 c, u32 d, u32 e) {  // store_globals_and_init
    cmenu_help_image = a;
    cmenu_help_seq = b;
    cmenu_help_layout = c;
    Tz__CMenuHelp__SetLaySeqNum(d, e);
    u8* h = (u8*)((U250Root*)dk_obj2d_heap)->alloc;
    typedef u32* (*Fn)(u8*, u32, u32);
    u32* o = (**(Fn**)h)(h, 460, 0);
    o[3] = 0;
    o[0] = (u32)dk_sprite_vtable;
    func_00239700(o + 6);
    o[102] = 0;
    *(u32*)o = (u32)tz_lay_seq_mess_vtable;
    cmenu_help_mess = o;
}
}  // namespace n00263960

// 002639f8 (was src/anon/auto80_199_queue.cpp)
namespace n002639f8 {
// Closes the camp menu help display and destroys its message object.
/*TARGET 002639f8*/
void Tz__CMenuHelp__Exit(void) asm("_Z19Tz__CMenuHelp__Exitv");
void Tz__CMenuHelp__Exit(void) {
    cmenu_help_seq = -1;
    cmenu_help_layout = 0;
    cmenu_help_image = -1;

    Obj_002639f8* obj = cmenu_help_mess;
    if (obj != 0) {
        obj->vtbl->fn10((void*)obj);
        cmenu_help_mess = 0;
    }
}
}  // namespace n002639f8

// 00263a58 (was src/anon/batch_w21.cpp)
namespace n00263a58 {
void* YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
void Tz__CMenuHelp__Create_2(void*, u8) asm("Tz__CMenuHelp__Create_2");
void Tz_CMenuHelp_Create(s32, bool) asm("_ZN2Tz9CMenuHelp6CreateEib");
// Shows the camp menu help window with a message, or empty for a negative id.
/*TARGET 00263a58*/
void Tz_CMenuHelp_Create(s32 i, bool b) asm("_ZN2Tz9CMenuHelp6CreateEib");
void Tz_CMenuHelp_Create(s32 i, bool b) {
    void* p = 0;
    if (i >= 0) p = YS__MESSAGE__Get(i);
    Tz__CMenuHelp__Create_2(p, b);
}
}  // namespace n00263a58

// 00263a90 (was src/anon/batch_w1828_nsa.cpp)
namespace n00263a90 {
struct S8 { s16 a, b, c, d; };
union US8 { S8 s; u32 u; };
u8 Tz__CMenuHelp__isExist(void) asm("Tz__CMenuHelp__isExist");
void Tz__LaySeqMess__create(void*, u32, u32, u32, u32, void*, void*, s32, s32, s32) asm("Tz__LaySeqMess__create");
u32 func_0023aa18(u32) asm("func_0023aa18");
u32 func_0023aa38(u32) asm("func_0023aa38");
void func_00138c68(void*, u32, u32) asm("func_00138c68");
void func_001395f8(void*) asm("func_001395f8");
void func_00138c10(void*, s32) asm("func_00138c10");
extern u32 tz_menu_priority asm("tz_menu_priority");
extern u32 cmenu_help_seq asm("cmenu_help_seq");
extern u32 cmenu_help_image asm("cmenu_help_image");
extern u32 cmenu_help_layout asm("cmenu_help_layout");
extern S8 cmenu_help_lay_seq_a asm("cmenu_help_lay_seq_a");
extern US8 D_0035f0d0_ asm("cmenu_help_lay_seq_b");
#define cmenu_help_lay_seq_b D_0035f0d0_.s
union UP { u8* p; u32 u; };
extern UP cmenu_help_mess asm("cmenu_help_mess");
#define G cmenu_help_mess.p
// Shows help text `text` in the camp menu help window: creates the window if needed
// (optionally placed at its sequence point), otherwise just changes the text and replays
// its animation.
/*TARGET 00263a90*/
void Tz__CMenuHelp__Create_2(u32 text, u8 a1) asm("Tz__CMenuHelp__Create_2");
void Tz__CMenuHelp__Create_2(u32 text, u8 a1) {
    if (Tz__CMenuHelp__isExist() == 0) {
        u32 p1 = tz_menu_priority;
        Tz__LaySeqMess__create(G, p1, cmenu_help_seq, cmenu_help_image, cmenu_help_layout, &cmenu_help_lay_seq_a, &cmenu_help_lay_seq_b, cmenu_help_lay_seq_b.d, -1, 0);
        ((DkSpriteMessage*)G)->text = text;
        if (a1) {
            u32 h = ((DkSpriteMessage*)G)->sprite.parent_seq;
            u32 x = func_0023aa18(h);
            func_00138c68(G, x, func_0023aa38(h));
        }
        func_001395f8(G);
        return;
    }
    ((DkSpriteMessage*)G)->text = text;
    if (((DkSpriteMessage*)G)->sprite.anim != cmenu_help_lay_seq_b.d) {
        func_00138c10(G, cmenu_help_lay_seq_b.d);
        ((DkSpriteMessage*)G)->sprite.sq_num = -1;
    }
}
#undef cmenu_help_lay_seq_b
}  // namespace n00263a90

// 00263bb0 (was src/anon/auto80_199_queue.cpp)
namespace n00263bb0 {
// Stores the three layout and five sequence numbers for the camp menu help, and applies
// them right away if the help is shown.
/*TARGET 00263bb0*/
void Tz__CMenuHelp__SetLaySeqNum(u16* a0, u16* a1) asm("_Z27Tz__CMenuHelp__SetLaySeqNumPtS_");
void Tz__CMenuHelp__SetLaySeqNum(u16* a0, u16* a1) {
    for (s32 i = 0; i < 3; i += 1) {
        cmenu_help_lay_seq_a[i] = a0[i];
    }

    for (s32 i = 0; i < 5; i += 1) {
        cmenu_help_lay_seq_b[i] = a1[i];
    }

    if (Tz__CMenuHelp__isExist() == 0) {
        return;
    }

    Tz__LaySeqMess__SetLayNum(cmenu_help_mess, (u32)cmenu_help_lay_seq_a);
    Tz__LaySeqMess__SetSeqNum(cmenu_help_mess, (u32)cmenu_help_lay_seq_b);
}
}  // namespace n00263bb0

// 00263c60 (was src/anon/batch_w46.cpp)
namespace n00263c60 {
// ---- 00263c60
s32 Tz__CMenuHelp__isExist(void) asm("Tz__CMenuHelp__isExist");
void func_00138c10(u8*, s32) asm("func_00138c10");
extern s16 D_0035f0d8 asm("D_0035f0d8");
extern u8* cmenu_help_mess asm("cmenu_help_mess");
// Camp menu help: updates the help message sprite to the current help text.
/*TARGET 00263c60*/
void Tz__CMenuHelp__FadeOut(void) asm("Tz__CMenuHelp__FadeOut");
void Tz__CMenuHelp__FadeOut(void) {  // sync_global_index_if_changed
    if (Tz__CMenuHelp__isExist()) {
        s16 v = D_0035f0d8;
        if (((DkSprite*)cmenu_help_mess)->anim != v) {
            func_00138c10(cmenu_help_mess, v);
            ((DkSprite*)cmenu_help_mess)->sq_num = -1;
        }
    }
}
}  // namespace n00263c60

// 00263cc0 (was src/anon/batch_w42.cpp)
namespace n00263cc0 {
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
void menu_help_leave(void) asm("_ZN2Tz9CMenuHelp5LeaveEv");
// 00263cc0
extern u8* cmenu_help_mess asm("cmenu_help_mess");
extern u8* cmenu_help_layout asm("cmenu_help_layout");
// Returns 1 while the camp menu help message is registered; first leaves the help when its layout
// is gone but the message is still registered.
/*TARGET 00263cc0*/
u8 Tz__CMenuHelp__isExist(void) asm("Tz__CMenuHelp__isExist");
u8 Tz__CMenuHelp__isExist(void)
{
    if (!cmenu_help_mess) return 0;
    if (!dk_obj2d_is_registered(cmenu_help_layout) && dk_obj2d_is_registered(cmenu_help_mess)) menu_help_leave();
    return dk_obj2d_is_registered(cmenu_help_mess);
}
}  // namespace n00263cc0

// 00263d28 (was src/tozawa/cmenu_help.cpp)
namespace Tz { // method 00263d28
u32 Tz__CMenuHelp__isExist() asm("Tz__CMenuHelp__isExist");
extern u32 cmenu_help_mess asm("cmenu_help_mess");
// Closes the camp menu help text if it is open.
/*TARGET 00263d28*/
void CMenuHelp::Leave() {
    if (Tz__CMenuHelp__isExist() == 0u) {
        return;
    }
    void* a0 = *(void**)(u32)&cmenu_help_mess;
    u32 f = *(u32*)(*(u32*)a0 + 20u);
    ((void (*)(void*))f)(a0);
}
}  // Tz

// 00263d60 (was gap)
namespace n00263d60 {
u8* func_00257770() asm("func_00257770");
s32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern u32 cmenu_help_mess asm("cmenu_help_mess");
s32 Tz__Select__GetPtr2Idx(u32, u8*) asm("Tz__Select__GetPtr2Idx");
u32 func_00257130() asm("func_00257130");
s32 func_00281f30(u32) asm("func_00281f30");
void YS__MESSAGEDRAW__MESSAGEDRAW(u8*, s32, s32, u32, s32) asm("YS__MESSAGEDRAW__MESSAGEDRAW");
s32 func_0023aa18(u8*) asm("func_0023aa18");
s32 func_0023aa38(u8*) asm("func_0023aa38");
u32 func_0023a918(u8*) asm("func_0023a918");
void YS__MESSAGEDRAW__draw(u8*, s32, s32, u32) asm("YS__MESSAGEDRAW__draw");

u32 func_00263d60() asm("func_00263d60");
u32 func_00263d60() { return cmenu_help_mess; }

}  // namespace n00263d60

// 00263d70 (was src/anon/batch_w18.cpp)
namespace n00263d70 {
u32 TASK_MANAGER__create_thread(void*, u32, u32, u32, u32) asm("TASK_MANAGER__create_thread");
u8* func_00103eb0(void) asm("func_00103eb0");
void Tz__ItemGet__Thread(void) asm("Tz__ItemGet__Thread");
/*TARGET 00263d70*/
void Tz__ItemGet__Init(void) asm("Tz__ItemGet__Init");
void Tz__ItemGet__Init(void) {
    TASK_MANAGER__create_thread((void*)((U250TaskInfo*)func_00103eb0())->heap, 0, 2000, (u32)Tz__ItemGet__Thread, 4096);
}
}  // namespace n00263d70

// 00263da8 (was gap)
namespace n00263da8 {
u8* func_00257770() asm("func_00257770");
s32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern u32 cmenu_help_mess asm("cmenu_help_mess");
s32 Tz__Select__GetPtr2Idx(u32, u8*) asm("Tz__Select__GetPtr2Idx");
u32 func_00257130() asm("func_00257130");
s32 func_00281f30(u32) asm("func_00281f30");
void YS__MESSAGEDRAW__MESSAGEDRAW(u8*, s32, s32, u32, s32) asm("YS__MESSAGEDRAW__MESSAGEDRAW");
s32 func_0023aa18(u8*) asm("func_0023aa18");
s32 func_0023aa38(u8*) asm("func_0023aa38");
u32 func_0023a918(u8*) asm("func_0023a918");
void YS__MESSAGEDRAW__draw(u8*, s32, s32, u32) asm("YS__MESSAGEDRAW__draw");

void func_00263da8() asm("func_00263da8");
void func_00263da8() {}

}  // namespace n00263da8

// 00263db0 (was src/anon/auto80_199_queue.cpp)
namespace n00263db0 {
// Runs the "item got" info in its own pause thread until it closes.
/*TARGET 00263db0*/
void Tz__ItemGet__Thread(u32 a0) asm("_Z19Tz__ItemGet__Threadj");
void Tz__ItemGet__Thread(u32 a0) {
    func_00263ea0(a0);
    func_00102448(a0, 1);
    func_00263e10();

    while (1) {
        if (Tz__ItemGet__PauseThread() != 0) {
            return;
        }
        func_00263e98();
        func_00102448(a0, 0);
    }
}
}  // namespace n00263db0

// 00263e10 (was src/anon/misc_2.cpp)
namespace n00263e10 {
/*TARGET 00263e10*/
// 0x0025f6b0: definition moved into src/anon/unit_0025da20.cpp

void func_00263e10(void* self) asm("_Z13func_00263e10Pv");
// 0x0025f6b0: definition moved into src/anon/unit_0025da20.cpp

void func_00263e10(void* self) {}
}  // namespace n00263e10

// 00263e18 (was src/anon/batch_w57.cpp)
namespace n00263e18 {
extern void (**crt_dtors_ptr)() asm("crt_dtors_ptr");
u32 func_00138470(void) asm("func_00138470");
u32 func_00138440(void) asm("func_00138440");
void dk__TREASURE_INFO__createEventInfo(void) asm("dk__TREASURE_INFO__createEventInfo");
u32 func_00287db0(void) asm("func_00287db0");
void MENU__pauseExit(void) asm("MENU__pauseExit");
void player_check_crown(void) asm("player_check_crown");
void func_00287da0(void) asm("func_00287da0");
// Pause thread while the "item got" treasure info is shown; exits the pause and checks
// the crown when it closes.
/*TARGET 00263e18*/
u32 Tz__ItemGet__PauseThread(void) asm("Tz__ItemGet__PauseThread");
u32 Tz__ItemGet__PauseThread(void) {
    if (!func_00138470()) {
        if (!func_00138440()) dk__TREASURE_INFO__createEventInfo();
    }
    if (func_00287db0()) {
        MENU__pauseExit();
        return 1;
    }
    if (func_00138470()) {
        player_check_crown();
        func_00287da0();
    }
    return 0;
}
}  // namespace n00263e18

// 00263e98 (was src/anon/misc_2.cpp)
namespace n00263e98 {
/*TARGET 00263e98*/
void func_00263e98(void* self) asm("_Z13func_00263e98Pv");
void func_00263e98(void* self) {}
}  // namespace n00263e98

// 00263ea0 (was src/anon/misc_2.cpp)
namespace n00263ea0 {
/*TARGET 00263ea0*/
void func_00263ea0(void* self) asm("_Z13func_00263ea0Pv");
void func_00263ea0(void* self) {}
}  // namespace n00263ea0

// 00263ea8 (was src/anon/tiny.cpp)
extern u32 D_0035f0dc_g[] asm("cmenu_help_mess");
namespace n00263ea8 {
/*TARGET 00263ea8*/
u32 get_global_36f1d0(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z17get_global_36f1d0jjjj");
u32 get_global_36f1d0(u32 a0, u32 a1, u32 a2, u32 a3) {  // get_global_36f1d0
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return D_0035f0dc_g[1];

}
}  // namespace n00263ea8

// 00263eb8 (was src/anon/tiny_auto80_queue.cpp)
namespace n00263eb8 {
// Returns 1 when the shop info header has the "TZSH" magic and version 7.
/*TARGET 00263eb8*/
u32 Tz__IShopInfo__ChkData(IShopInfoHeader* iShopInfoHeader) asm("_Z22Tz__IShopInfo__ChkDataPv");
u32 Tz__IShopInfo__ChkData(IShopInfoHeader* iShopInfoHeader) {
    u32 result = 0u;
    if (iShopInfoHeader->magic == 0x48535a54u) {
        result = (u32)(iShopInfoHeader->version == 7);
    }
    return result;
}
}  // namespace n00263eb8

