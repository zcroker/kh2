/*
 * System overview: the menu item info window and the camp menu tutorial page (Tz::ItemInfo,
 *   Tz::CmTutorial).
 * What it does in the game: the item info part looks up and sorts item descriptions and shows an
 *   "empty" text for empty slots; the tutorial page of the pause menu lists the unlocked tutorials by
 *   kind, marks new ones, pages through them and writes cleared tutorial flags to the save data.
 * Main functions: item_info_lookup_msg, Tz__ItemInfo__MakeEmptyMsg/SortItemInfo;
 *   Tz__CmTutorial__Init/LeaveList/isDrawType/isNewGet/UpdateSram/GetDrawList, cm_tutorial_destroy,
 *   cmtutorial_next_page; func_00283a58 (story stage from progress flags, probably for which
 *   tutorials apply).
 * Globals: cm_tutorial_work and the dk::Sprite, dk::SpriteMessage and dk::OBJ2D vtables.
 * Connections: the camp menu and the story progress flags in the save data.
 * Struct layouts: src/anon/unit_00282c68_structs.hpp.
 */
// Linked unit 0x00282c68-0x00283eb8 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "../tozawa/gumi_pause.hpp"
#include "../tozawa/cmenu_config.hpp"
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
#include "../tz/ui_accessors.hpp"
#include "unit_00282c68_structs.hpp"
#include "../tozawa/item_info.hpp"
#include "../tozawa/multi_seq.hpp"
#include "../tozawa/party_info.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../tozawa/chg_member.hpp"

// 00282c68 (was src/anon/batch_w32.cpp)
namespace n00282c68 {
struct KeyVal { s16 key, val; };
extern KeyVal item_info_msg_table[] asm("item_info_msg_table");
/*TARGET 00282c68*/
// 0x002670a0: definition moved into src/anon/unit_00265580.cpp

// Looks up key in a -1 terminated (key, value) table; last match wins.
s32 item_info_lookup_msg(s32 key) asm("item_info_lookup_msg");
// 0x002670a0: definition moved into src/anon/unit_00265580.cpp

// Looks up key in a -1 terminated (key, value) table; last match wins.
s32 item_info_lookup_msg(s32 key) {
    s32 r = -1;
    for (s32 i = 0; item_info_msg_table[i].key >= 0; i++)
        if (item_info_msg_table[i].key == key) r = item_info_msg_table[i].val;
    return r;
}
}  // namespace n00282c68

// 00282cb8 (was src/anon/batch_w68.cpp)
namespace n00282cb8 {
/* ---- 00282cb8 ---- */
extern s16 D_00374240[] asm("D_00374240");
void* func_002811b0(u32, u32) asm("func_002811b0");
s32 item_info_lookup_msg(void*) asm("item_info_lookup_msg");
void cmcomm_item_font_icon(s32, void*, u32, u32) asm("cmcomm_item_font_icon");
s32 func_002595e0(void) asm("func_002595e0");
u32 YS__MESSAGE__Get(u32) asm("YS__MESSAGE__Get");
void func_002595e8(void*, u32) asm("func_002595e8");
// Item info window: shows the "empty" text for slot `n` (a generic message when
// negative).
/*TARGET 00282cb8*/
void Tz__ItemInfo__MakeEmptyMsg(u8* p, s32 n) asm("Tz__ItemInfo__MakeEmptyMsg");
void Tz__ItemInfo__MakeEmptyMsg(u8* p, s32 n) {
    if (n < 0) {
        func_002595e8(p + 4132, YS__MESSAGE__Get(0x8448));
        return;
    }
    s32 idx;
    if (n == 0) idx = item_info_lookup_msg(func_002811b0(((TzItemInfo283*)p)->party_info, ((TzItemInfo283*)p)->party_index));
    else idx = D_00374240[n];
    cmcomm_item_font_icon(idx, p + 4132, 0, 1);
    func_002595e8(p + func_002595e0() + 4132, YS__MESSAGE__Get(0x8448));
}
}  // namespace n00282cb8

// 00282d58 (was src/tozawa/item_info.cpp)
namespace Tz { // method 00282d58
/*TARGET 00282d58*/
// get_indexed_word

// 0x00269508: definition moved into src/anon/unit_00268b30.cpp

u32 ItemInfo::GetItemEmptyMsg(s32 a0) { return (u32)((s32)a0 + 4132); }
}  // Tz

// 00282d68 (was src/tz/ui_accessors.cpp)
namespace Tz { // method 00282d68
/*TARGET 00282d68*/
s64 ItemInfo::GetItemNoneMsgId() { return 0x8449; }
}  // Tz

// 00282d70 (was src/anon/batch_w95.cpp)
namespace n00282d70 {
struct SortEnt { u16 id; u16 x; u16 key; };
struct SortList { union { s32 n; u16 h; }; SortEnt e[1]; };
u8* func_001a8110(u8*) asm("func_001a8110");
/*TARGET 00282d70*/
// Assign each entry its table order (+1000 unless type 18), then sort by it.
void Tz__ItemInfo__SortItemInfo(SortList* l) asm("Tz__ItemInfo__SortItemInfo");
// Assign each entry its table order (+1000 unless type 18), then sort by it.
void Tz__ItemInfo__SortItemInfo(SortList* l) {
    u8* v = 0;
    s32 i = 0;
    for (;;) {
        v = func_001a8110(v);
        if (!v) break;
        for (s32 j = 0; j < l->n; j++) {
            if (*(u16*)v == l->e[j].id) {
                l->e[j].key = i;
                if (v[2] != 18) l->e[j].key = i + 1000;
            }
        }
        i++;
    }
    for (i = 0; i < l->n; i++) {
        for (s32 j = i + 1; j < l->n; j++) {
            if (l->e[j].key < l->e[i].key) {
                SortEnt t = l->e[i];
                l->e[i] = l->e[j];
                l->e[j] = t;
            }
        }
    }
}
}  // namespace n00282d70

// 00282ec0 (was src/anon/auto80_199_queue.cpp)
namespace n00282ec0 {
// Returns 1 if any table entry with key `a0` has its story flag set.
/*TARGET 00282ec0*/
u32 func_00282ec0(u32 a0) asm("_Z13func_00282ec0j");
u32 func_00282ec0(u32 a0) {
    u32 i = 0;
    u32 found = 0;

    if (D_00374230[0].a != 0) {
        do {
            if ((u32)D_00374230[i].b == a0) {
                if (func_001a6d08((u32)D_00374230[i].a) != 0) {
                    found = 1;
                    break;
                }
            }
            i += 1;
        } while (D_00374230[i].a != 0);
    }

    return found;
}
}  // namespace n00282ec0

// 00282f68 (was src/anon/perm_00282f68.cpp)
namespace n00282f68 {
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
s32 func_00103570() asm("_ZN2Tz17LoadDataGetSystemEv");
u8 *func_001063c0(s32, s32) asm("_ZN2Tz13LoadDataAllocEjj");
void func_002361a0(void *) asm("_ZN2YI5IMAGEC1Ev");
void func_00239700(void *) asm("func_00239700");
void func_002907c0(void *, s32, s32) asm("_ZN2Tz8MenuFileC1EP9ALLOCATORi");
void memset(void *, s32, s32) asm("_Z6memsetjjjj");
void func_0031a838(void *) asm("_Z10ErrorRaisePv");
extern short dk_sprite_message_vtable[] asm("dk_sprite_message_vtable");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern unsigned short dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 *D_0035f2b0 asm("D_0035f2b0");
extern u8 *cm_tutorial_state asm("cm_tutorial_state");
extern u8 *cm_tutorial_work asm("cm_tutorial_work");
// Initializes the camp menu tutorial screen: allocates its work memory, clears it and
// sets up the layout, sequences and help message.
/*TARGET 00282f68*/
void Tz__CmTutorial__Init(void) asm("Tz__CmTutorial__Init");
void Tz__CmTutorial__Init(void)
{
  s32 heap;
  u8 *a = func_001063c0(0x18, func_00103570());
  heap = func_00103570();
  func_002907c0(a, heap, 10);
  D_0035f2b0 = a;
  u8 *b = func_001063c0(0x20, func_00103570());
  cm_tutorial_state = b;
  memset(b, 0, 0x20);
  u32 spriteVtbl = (u32) dk_sprite_vtable;
  u8 *p = func_001063c0(0x840, func_00103570());
  func_002361a0(p);
  u32 obj2dVtbl = (u32) dk_obj2d_vtable;
  u8 *q = p + 0x1a0;
  *((u32 *) (p + 0x1a0)) = spriteVtbl;
  *((u32 *) (p + 0x1ac)) = 0;
  func_00239700(p + 0x1b8);
  *((u32 *) (q + 0x198)) = 0;
  *((u32 *) (p + 0x1a0)) = (u32) dk_sprite_message_vtable;
  u8 *r = p + 0x354;
  *((u32 *) (p + 0x354)) = obj2dVtbl;
  func_0031a838(p + 0x360);
  *((u32 *) (p + 0x354)) = spriteVtbl;
  func_00239700(p + 0x36c);
  *((u32 *) (r + 0x198)) = 0;
  *((u32 *) (p + 0x354)) = (u32) dk_sprite_message_vtable;
  *((u32 *) (p + 0x508)) = obj2dVtbl;
  func_0031a838(p + 0x514);
  *((u32 *) (p + 0x508)) = spriteVtbl;
  func_00239700(p + 0x520);
  *((u32 *) (p + 0x6a0)) = obj2dVtbl;
  func_0031a838(p + 0x6ac);
  *((u32 *) (p + 0x6a0)) = spriteVtbl;
  func_00239700(p + 0x6b8);
  cm_tutorial_work = p;
}
}  // namespace n00282f68

// 002830b8 (was src/anon/batch_w88.cpp)
namespace n002830b8 {
void func_00239870(u8*) asm("func_00239870");
void func_00106420(void*) asm("func_00106420");
void dk__Sprite__dtor(u8*) asm("dk__Sprite__dtor");
void dk__Sprite__dtor_2(u8*) asm("dk__Sprite__dtor_2");
void dk__Obj2D__dtor_base(u8*) asm("dk__Obj2D__dtor_base");
void func_002361d0(u8*) asm("func_002361d0");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8* D_0035f2b0 asm("D_0035f2b0");
extern u8* cm_tutorial_state asm("cm_tutorial_state");
extern u8* cm_tutorial_work asm("cm_tutorial_work");
typedef void (*VF2830b8)(u8*);
// Closes the camp menu tutorial screen: releases its two handles and destroys its
// sprites and work area.
/*TARGET 002830b8*/
void cm_tutorial_destroy(void) asm("cm_tutorial_destroy");
void cm_tutorial_destroy(void) {
    if (D_0035f2b0) {
        (*(VF2830b8*)(*(u8**)D_0035f2b0 + 4))(D_0035f2b0);
        D_0035f2b0 = 0;
    }
    if (cm_tutorial_state) {
        func_00106420(cm_tutorial_state);
        cm_tutorial_state = 0;
    }
    u8* s = cm_tutorial_work;
    u8* sub = s + 416;
    if (s) {
        dk__Sprite__dtor(s + 1696);
        dk__Sprite__dtor(s + 1288);
        dk__Sprite__dtor_2(s + 852);
        *(u32*)sub = (u32)dk_sprite_vtable;
        func_00239870(s + 440);
        dk__Obj2D__dtor_base(sub);
        func_002361d0(s);
        func_00106420(s);
        cm_tutorial_work = 0;
    }
}
}  // namespace n002830b8

// 00283180 (was src/anon/tiny_auto80_queue.cpp)
namespace n00283180 {
void cmtutorial_fade_out_list(...) asm("cmtutorial_fade_out_list");
u32 func_00287bc0(...) asm("func_00287bc0");
// Fades out the camp tutorial list when that page is the current mode.
/*TARGET 00283180*/
void cmtutorial_fade_out_in_mode37() asm("_Z29cmtutorial_fade_out_in_mode37v");
void cmtutorial_fade_out_in_mode37() {
    if (func_00287bc0() == 37u) {
        cmtutorial_fade_out_list();
    }
}
}  // namespace n00283180

// 002831b0 (was src/anon/tiny_auto80_queue.cpp)
namespace n002831b0 {
void cmtutorial_leave_list(...) asm("cmtutorial_leave_list");
u32 func_00287bc0(...) asm("func_00287bc0");
// Leaves the camp tutorial list when that page is the current mode.
/*TARGET 002831b0*/
void Tz__CmTutorial__FadeOutAll() asm("_Z26Tz__CmTutorial__FadeOutAllv");
void Tz__CmTutorial__FadeOutAll() {
    if (func_00287bc0() == 37u) {
        cmtutorial_leave_list();
    }
}
}  // namespace n002831b0

// 002831e0 (was src/anon/batch_w33.cpp)
namespace n002831e0 {
// 0x002670f8: definition moved into src/anon/unit_00265580.cpp

void func_00257708(s32) asm("func_00257708");
extern s32* cm_tutorial_state asm("cm_tutorial_state");
void Tz__CmTutorial__GetDrawList(void*) asm("Tz__CmTutorial__GetDrawList");
void Tz__CmTutorial__Setup(void) asm("Tz__CmTutorial__Setup");
void Tz__CmTutorial__CreateList(void) asm("Tz__CmTutorial__CreateList");
// Starts the camp menu tutorial page: stores the page id, gets the draw list, then sets up and builds the list.
/*TARGET 002831e0*/
void cmtutorial_start(void* a, s32 b) asm("cmtutorial_start");
void cmtutorial_start(void* a, s32 b) {
    func_00257708(1);
    *cm_tutorial_state = b;
    Tz__CmTutorial__GetDrawList(a);
    Tz__CmTutorial__Setup();
    Tz__CmTutorial__CreateList();
}
}  // namespace n002831e0

// 00283230 (was src/anon/batch_w291.cpp)
namespace n00283230 {
struct W291P28 { s32 x0; s8 a[9]; s8 b13; s8 b14; };
struct W291T28 { u8 pad[6]; u8 f6; u8 pad7; };
struct W291Q28 { u8 pad[8]; u64 flags; };
// 0x0025b050: definition moved into src/anon/unit_002588e8.cpp

extern W291P28* cm_tutorial_state asm("cm_tutorial_state");
extern W291T28 cm_tutorial_table[] asm("cm_tutorial_table");
W291Q28* func_00167f18(s32) asm("func_00167f18");
s32 func_00287cd0() asm("func_00287cd0");
s32 entry416_by_masked_index(s32) asm("entry416_by_masked_index");
s32 cmtutorial_reshow_part_416() asm("cmtutorial_reshow_part_416");
void func_00284048() asm("func_00284048");
void Tz__CmTutorial__Setup() asm("Tz__CmTutorial__Setup");
void Tz__CmTutorial__CreateList() asm("Tz__CmTutorial__CreateList");
void func_00287cc0(s32) asm("func_00287cc0");
void func_00257708(s32) asm("func_00257708");
void Tz__CmTutorial__UpdateSram() asm("Tz__CmTutorial__UpdateSram");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void chgmember_start_load_thread(s32) asm("chgmember_start_load_thread");
s32 YS__CACHE_BUFF__IsFlushing() asm("YS__CACHE_BUFF__IsFlushing");
void func_00283fb0() asm("func_00283fb0");
void Tz__CmTutorial__CreateGra() asm("Tz__CmTutorial__CreateGra");
s32 cmtutorial_is_loop() asm("cmtutorial_is_loop");
void func_00242618(s32, s32) asm("func_00242618");
void cmtutorial_next_page() asm("cmtutorial_next_page");
// Control loop of a camp menu tutorial: shows its pages, saves the seen flag and leaves
// on confirm or cancel.
/*TARGET 00283230*/
void Tz__CmTutorial__Ctrl() asm("Tz__CmTutorial__Ctrl");
void Tz__CmTutorial__Ctrl()
{
    W291Q28* q = func_00167f18(0);
    s32 st = func_00287cd0();
    if (st == 2) {
        W291P28* p = cm_tutorial_state;
        s32 i = p->b14;
        s32 r;
        if (i + 1 >= p->b13)
            r = cmtutorial_reshow_part_416();
        else
            r = entry416_by_masked_index(cm_tutorial_table[p->a[i]].f6 != cm_tutorial_table[p->a[i + 1]].f6);  // entry416_by_masked_index
        if (r) return;
        func_00284048();
        cm_tutorial_state->b14++;
        if (cm_tutorial_state->b14 >= cm_tutorial_state->b13) {
            func_00257708(0);
            Tz__CmTutorial__UpdateSram();
            func_00287bd0(cm_tutorial_state->x0, 0);
            if (cm_tutorial_state->x0 == 0) {
                chgmember_start_load_thread(1);
                return;
            }
            func_00287cc0(1);
            return;
        }
        Tz__CmTutorial__Setup();
        Tz__CmTutorial__CreateList();
        func_00287cc0(0);
        return;
    }
    if (YS__CACHE_BUFF__IsFlushing()) return;
    if (!entry416_by_masked_index(0)) {  // entry416_by_masked_index
        func_00283fb0();
        Tz__CmTutorial__CreateGra();
    }
    if (st == 0) {
        if (!cmtutorial_is_loop()) return;
        func_00287cc0(1);
    }
    if (q->flags & 4) {
        func_00242618(2, 1);
        cmtutorial_next_page();
        func_00287cc0(2);
    }
}
}  // namespace n00283230

// 002833f8 (was src/anon/batch_w1926_nsa.cpp)
namespace n002833f8 {
struct Ent283 { u8 p[6]; u8 idx; u8 p7; };
s32 u_call4_00139d78_283(u8*) asm("_Z22dk_obj2d_is_registeredjjjj");
void func_0028d980(u8*, s32, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d980");
void getXY_283(u8*) asm("_ZN2dk5Obj2D17getSeqPraramXYOffEv");
void resetA_283(u8*) asm("_ZN2dk5Obj2D17resetSeqAlphaOnlyEv");
u32 u_tail4_00192048_283(u32) asm("_Z16YS__MESSAGE__Getjjjj");
s32 msgcopy_283(u32, s8*) asm("_ZNK2YS7MESSAGE4copyEPc");
void YS__MESSAGE__Sprintf(s8*, const char*, s32, s32) asm("YS__MESSAGE__Sprintf");
extern u8* cm_tutorial_work asm("cm_tutorial_work");
extern s8* cm_tutorial_state asm("cm_tutorial_state");
extern s32 camp_menu_lay_unit_image asm("camp_menu_lay_unit_image");
extern s32 camp_menu_lay_unit_seq asm("camp_menu_lay_unit_seq");
extern s32 camp_menu_lay asm("camp_menu_lay");
extern char str_d_slash_d_cm_tutorial[] asm("str_d_slash_d_cm_tutorial");
extern Ent283 cm_tutorial_table[] asm("cm_tutorial_table");
extern u16 D_00374318[] asm("D_00374318");
// Camp menu tutorial screen: creates the page counter and title text sprites if needed,
// then writes "page n / total" and the current tutorial's title.
/*TARGET 002833f8*/
void Tz__CmTutorial__CreateList(void) asm("Tz__CmTutorial__CreateList");
void Tz__CmTutorial__CreateList(void) {
    if (!u_call4_00139d78_283(cm_tutorial_work + 852)) {
        func_0028d980(cm_tutorial_work + 852, 30022, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 18, 19, -1, 0);
        ((CmTutorialWork*)cm_tutorial_work)->list.text = (u32)(cm_tutorial_state + 15);
        getXY_283(cm_tutorial_work + 852);
        resetA_283(cm_tutorial_work + 852);
        ((CmTutorialWork*)cm_tutorial_work)->list.align_type = 2;
    }
    s8* s = cm_tutorial_state + 15;
    s += msgcopy_283(u_tail4_00192048_283(0xcbd8), s);
    YS__MESSAGE__Sprintf(s, str_d_slash_d_cm_tutorial, cm_tutorial_state[14] + 1, cm_tutorial_state[13]);
    if (!u_call4_00139d78_283(cm_tutorial_work + 416)) {
        func_0028d980(cm_tutorial_work + 416, 30022, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 15, 16, -1, 0);
        getXY_283(cm_tutorial_work + 416);
        resetA_283(cm_tutorial_work + 416);
        ((CmTutorialWork*)cm_tutorial_work)->page.align_type = 2;
    }
    DkSpriteMessage* o = (DkSpriteMessage*)(cm_tutorial_work + 416);
    o->text = u_tail4_00192048_283(D_00374318[cm_tutorial_table[cm_tutorial_state[cm_tutorial_state[14] + 4]].idx]);
}
}  // namespace n002833f8

// 002835a8 (was src/anon/tiny_auto80_solver.cpp)
namespace n002835a8 {
u32 cmtutorial_fade_out_page(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z24cmtutorial_fade_out_pagejjjjjjjj");
u32 func_0028dac8(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_0028dac8jjjjjjjj");
extern u8 cm_tutorial_work asm("cm_tutorial_work");
/*TARGET 002835a8*/
u32 cmtutorial_fade_out_list(void) asm("_Z24cmtutorial_fade_out_listv");
u32 cmtutorial_fade_out_list(void) {
    ((u32(*)(u32, u32))func_0028dac8)(*(u32*)((u8*)&cm_tutorial_work) + 852, 20);
    return ((u32(*)(u32))cmtutorial_fade_out_page)(1);
}
}  // namespace n002835a8

// 002835d8 (was src/anon/batch_w13.cpp)
namespace n002835d8 {
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void func_00139510(void*) asm("func_00139510");
void Tz__CmTutorial__LeaveList(s32) asm("Tz__CmTutorial__LeaveList");
extern void (*yi_mcard_command_table[])(void) asm("yi_mcard_command_table");
extern u8* cm_tutorial_work asm("cm_tutorial_work");
// Removes the camp tutorial list sprite when it is registered and leaves the list.
/*TARGET 002835d8*/
void cmtutorial_leave_list(void) asm("cmtutorial_leave_list");
void cmtutorial_leave_list(void) {
    if (dk_obj2d_is_registered(cm_tutorial_work + 852)) {
        func_00139510(cm_tutorial_work + 852);
    }
    Tz__CmTutorial__LeaveList(1);
}
}  // namespace n002835d8

// 00283618 (was src/anon/batch_w34.cpp)
namespace n00283618 {
// vu_store_w_splat
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void entry416_by_masked_index(s32) asm("entry416_by_masked_index");
extern u8* cm_tutorial_work asm("cm_tutorial_work");
// Keeps the final call from becoming a sibling call.
struct NoTail {
    ~NoTail() {}
};
// Probably brings back the tutorial page parts that are no longer shown, unless the list is still registered.
/*TARGET 00283618*/
void cmtutorial_reshow_part_416(void) asm("cmtutorial_reshow_part_416");
void cmtutorial_reshow_part_416(void) {
    NoTail g;
    if (dk_obj2d_is_registered(cm_tutorial_work + 852)) return;
    if (!dk_obj2d_is_registered(cm_tutorial_work + 416)) entry416_by_masked_index(1);
}
}  // namespace n00283618

// 00283668 (was src/anon/batch_w89.cpp)
namespace n00283668 {
extern u8* cm_tutorial_work asm("cm_tutorial_work");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
/*TARGET 00283668*/
// True when every active sub-object is in its expected state.
s32 cmtutorial_is_loop(void) asm("cmtutorial_is_loop");
// True when every active sub-object is in its expected state.
s32 cmtutorial_is_loop(void) {
    s32 ok = 1;
    if (dk_obj2d_is_registered(cm_tutorial_work + 852) && ((CmTutorialWork*)cm_tutorial_work)->list.sprite.anim != 0x13) ok = 0;
    if (ok) {
        if (dk_obj2d_is_registered(cm_tutorial_work + 416) && ((CmTutorialWork*)cm_tutorial_work)->page.sprite.anim != 0x10) ok = 0;
        if (ok) {
            if (dk_obj2d_is_registered(cm_tutorial_work + 1288) && ((CmTutorialWork*)cm_tutorial_work)->spr_508.anim != 2) ok = 0;
            if (ok) {
                if (dk_obj2d_is_registered(cm_tutorial_work + 1696) && ((CmTutorialWork*)cm_tutorial_work)->spr_6a0.anim != 5) ok = 0;
            }
        }
    }
    return ok;
}
}  // namespace n00283668

// 00283730 (was src/anon/auto80_199_queue.cpp)
namespace n00283730 {
// Steps the four animations of the selection history (tutorial) page.
/*TARGET 00283730*/
void Tz__SelHist__Loop(void) asm("_Z17Tz__SelHist__Loopv");
void Tz__SelHist__Loop(void) {
    func_0028da70(cm_tutorial_work + 852, 19);
    func_0028da70(cm_tutorial_work + 416, 16);
    func_0028da70(cm_tutorial_work + 1288, 2);
    func_0028da70(cm_tutorial_work + 1696, 5);
}
}  // namespace n00283730

// 00283790 (was src/anon/batch_w8011.cpp)
namespace n00283790 {
struct Sub283790 { u8 pad[184]; u32 flags; };
struct Obj283790 { u8 pad[24]; Sub283790 sub; u8 pad2[392 - 24 - 188]; s32 mode; u8 pad3[405 - 396]; u8 on; u8 pad4[2]; };
struct Ent283790 { u8 pad[6]; u8 g; u8 pad7; };
struct St283790 { u8 pad[4]; s8 list[9]; s8 n; s8 cur; };
extern u8* cm_tutorial_work asm("cm_tutorial_work");
extern St283790* cm_tutorial_state asm("cm_tutorial_state");
extern u32 camp_menu_lay asm("camp_menu_lay");
extern Ent283790 cm_tutorial_table[] asm("cm_tutorial_table");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
static inline void SetFlag283790(u8* p) { ((Sub283790*)p)->flags |= 8; }
u32 func_0023f1b0(u32) asm("func_0023f1b0");
u32 func_0023c4b8(u32, s32) asm("func_0023c4b8");
void dk__Sprite__create(void*, s32, u32, u8*, s32, s32) asm("dk__Sprite__create");
// Creates the tutorial image sprite on the camp menu tutorial page for the current
// entry.
/*TARGET 00283790*/
void Tz__CmTutorial__CreateGra(void) asm("Tz__CmTutorial__CreateGra");
void Tz__CmTutorial__CreateGra(void)
{
    s32 same = 0;
    u8* b;
    if (!dk_obj2d_is_registered(cm_tutorial_work + 1288)) {
        u32 v = func_0023c4b8(func_0023f1b0(camp_menu_lay), 0);
        b = cm_tutorial_work;
        Obj283790* o = (Obj283790*)(b + 1288);
        dk__Sprite__create(o, 30022, v, b, 1, 0);
        o->mode = 2;
        o->on = 1;
        SetFlag283790(b + 1312);
    }
    St283790* s = cm_tutorial_state;
    if (s->cur + 1 < s->n) same = cm_tutorial_table[s->list[s->cur]].g == cm_tutorial_table[s->list[s->cur + 1]].g;
    if (!dk_obj2d_is_registered(cm_tutorial_work + 1696) && same) {
        u32 v = func_0023c4b8(func_0023f1b0(camp_menu_lay), 0);
        b = cm_tutorial_work;
        Obj283790* o = (Obj283790*)(b + 1696);
        dk__Sprite__create(o, 30022, v, b, 4, 0);
        o->mode = 5;
        o->on = 1;
        SetFlag283790(b + 1720);
    }
}
}  // namespace n00283790

// 00283900 (was src/anon/auto80_199_queue.cpp)
namespace n00283900 {
// Fades out the camp tutorial page parts at +1288 and +1696; the part at +416 only when the low
// byte of the flag is set.
/*TARGET 00283900*/
void cmtutorial_fade_out_page(u32 a0) asm("_Z24cmtutorial_fade_out_pagej");
void cmtutorial_fade_out_page(u32 a0) {
    if ((a0 & 0xffu) != 0) {
        func_0028dac8(cm_tutorial_work + 416, 17);
    }
    func_0028dac8(cm_tutorial_work + 1288, 3);
    func_0028dac8(cm_tutorial_work + 1696, 6);
}
}  // namespace n00283900

// 00283960 (was src/anon/auto80_199_queue.cpp)
namespace n00283960 {
// Hides the tutorial list sprites: the first one only when `a0` is set, the other two always (each
// only if still registered).
/*TARGET 00283960*/
void Tz__CmTutorial__LeaveList(u32 a0) asm("_Z25Tz__CmTutorial__LeaveListj");
void Tz__CmTutorial__LeaveList(u32 a0) {
    if ((a0 & 0xffu) != 0) {
        if (dk_obj2d_is_registered(cm_tutorial_work + 416) != 0) {
            func_00139510(cm_tutorial_work + 416);
        }
    }

    if (dk_obj2d_is_registered(cm_tutorial_work + 1288) != 0) {
        func_00139510(cm_tutorial_work + 1288);
    }

    if (dk_obj2d_is_registered(cm_tutorial_work + 1696) != 0) {
        func_00139510(cm_tutorial_work + 1696);
    }
}
}  // namespace n00283960

// 002839f0 (was src/anon/auto80_199_queue.cpp)
namespace n002839f0 {
// Returns nonzero if any tutorial list sprite is registered (only checked when `a0` is
// set).
/*TARGET 002839f0*/
u32 entry416_by_masked_index(u32 a0) asm("_Z24entry416_by_masked_indexj");
u32 entry416_by_masked_index(u32 a0) {  // entry416_by_masked_index
    u32 v = 0;
    if ((a0 & 0xffu) != 0) {
        v = dk_obj2d_is_registered(cm_tutorial_work + 416);
    }

    if (v == 0) {
        v = dk_obj2d_is_registered(cm_tutorial_work + 1288);
        if (v == 0) {
            v = dk_obj2d_is_registered(cm_tutorial_work + 1696);
        }
    }
    return v;
}
}  // namespace n002839f0

// 00283a58 (was src/anon/auto80_199_queue.cpp)
namespace n00283a58 {
// Returns a story stage 0-2 from progress flags 2256, 2257 and 2267. Probably picks
// which tutorial set applies.
/*TARGET 00283a58*/
u32 func_00283a58(void) asm("_Z13func_00283a58v");
u32 func_00283a58(void) {
    u32 out;
    if (func_00181500(2267) == 0) {
        goto L80;
    }
    if (func_00181500(2256) == 0) {
        out = 0;
        goto Lend;
    }

L80:
    if (func_00181500(2256) == 0) {
        goto Lset2;
    }
    if (func_00181500(2257) == 0) {
        out = 1;
        goto Lend;
    }
Lset2:
    out = 2;
Lend:
    return out;
}
}  // namespace n00283a58

// 00283ab8 (was src/anon/batch_w80.cpp)
namespace n00283ab8 {
// ---- unit 16 (i.cpp)
struct U16_ShopEnt { u8 pad[4]; u16 id; u8 type; u8 pad2; };
extern U16_ShopEnt cm_tutorial_table[] asm("cm_tutorial_table");
s32 func_00181500(u32) asm("func_00181500");
// Returns 1 when any tutorial of type `type` (any when -1) is unlocked.
/*TARGET 00283ab8*/
s32 Tz__CmTutorial__isDrawType(s32 type) asm("Tz__CmTutorial__isDrawType");
s32 Tz__CmTutorial__isDrawType(s32 type) {
    s32 i;
    s32 found = 0;
    for (i = 0; cm_tutorial_table[i].id != 0; i++) {
        if (type == -1 || cm_tutorial_table[i].type == type) {
            if (func_00181500(cm_tutorial_table[i].id)) { found = 1; break; }
        }
    }
    return found;
}
}  // namespace n00283ab8

// 00283b78 (was src/anon/batch_w1595.cpp)
namespace n00283b78 {
static inline bool w1595_TestBit(u32* b, u32 i) { return (b[i >> 5] & (1 << (i & 31))) != 0; }
s32 func_00258048() asm("func_00258048");
s32 Tz__CmTutorial__isDrawType(s32) asm("Tz__CmTutorial__isDrawType");
s32 func_00181500(u16) asm("func_00181500");
struct W1595Rec { s32 a; u16 id; u16 b; };
extern W1595Rec cm_tutorial_table[] asm("cm_tutorial_table");
// Tutorial menu: returns whether there is a newly unlocked tutorial that has not been
// seen.
/*TARGET 00283b78*/
s32 Tz__CmTutorial__isNewGet(void) asm("Tz__CmTutorial__isNewGet");
s32 Tz__CmTutorial__isNewGet(void) {
    s32 r = 0;
    u8* st = (u8*)func_00258048();
    if (!Tz__CmTutorial__isDrawType(-1)) return 0;
    for (u32 i = 0; cm_tutorial_table[i].id != 0; i++) {
        if (func_00181500(cm_tutorial_table[i].id) && !w1595_TestBit((u32*)(st + 200), i)) { r = 1; break; }
    }
    return r;
}
}  // namespace n00283b78

// 00283c50 (was src/anon/batch_w1787_nsa.cpp)
namespace n00283c50 {
/* 00283c50 */
struct E8b283c50 { u32 a; u16 id; u16 b; };
extern E8b283c50 cm_tutorial_table[] asm("cm_tutorial_table");
s32 func_00181500(u16) asm("func_00181500");
struct Sv283c50 { u8 pad[200]; u32 bits[1]; };
Sv283c50* func_00258048() asm("func_00258048");
// Copies cleared tutorial flags into save data: sets the save bit for each tutorial
// whose story flag is already set.
/*TARGET 00283c50*/
void Tz__CmTutorial__UpdateSram(void) asm("Tz__CmTutorial__UpdateSram");
void Tz__CmTutorial__UpdateSram(void) {
    u32 i = 0;
    Sv283c50* sv = func_00258048();
    while (cm_tutorial_table[i].id) {
        if (func_00181500(cm_tutorial_table[i].id)) {
            u32 m = 1 << (i & 31);
            u32* w = (u32*)((i >> 5) * 4 + (u32)sv->bits);
            if (!(*w & m)) *w |= m;
        }
        i++;
    }
}
}  // namespace n00283c50

// 00283d00 (was src/anon/batch_w1262.cpp)
namespace n00283d00 {
// 0x001d63a8: definition moved into src/anon/unit_001d63a8.cpp



struct T446
{
  u32 a;
  u16 id;
  u8 kind;
  u8 pad;
};
extern T446 cm_tutorial_table[] asm("cm_tutorial_table");
extern u8 *cm_tutorial_state asm("cm_tutorial_state");
u8* func_00258048(void) asm("func_00258048");
void memset(void *, s32, s32) asm("memset");
s32 func_00181500_c(u16) asm("func_00181500");
inline u8 *inline_fn(u8 *arg0)
{
  return arg0 + 200;
}
// Builds the list of tutorials shown on the camp menu tutorial page for `kind`.
/*TARGET 00283d00*/
void Tz__CmTutorial__GetDrawList(s32 kind) asm("Tz__CmTutorial__GetDrawList");
void Tz__CmTutorial__GetDrawList(s32 kind)
{
  u32 i = 0;
  s32 n = 0;
  u8 *save = func_00258048();
  memset(cm_tutorial_state + 4, 0, 9);
  for (; (&cm_tutorial_table[i])->id != 0; i++)
  {
    if ((kind != (-1)) && (cm_tutorial_table[i].kind != kind))
    {
      continue;
    }
    if (!func_00181500_c(cm_tutorial_table[i].id))
    {
      continue;
    }
    if ((kind == (-1)) && (((u32 *) inline_fn(save))[i >> 5] & (1 << (i & 31))))
    {
      continue;
    }
    cm_tutorial_state[n + 4] = i;
    n++;
  }

  cm_tutorial_state[13] = n;
  cm_tutorial_state[14] = 0;
}
}  // namespace n00283d00

// 00283e48 (was src/anon/batch_w37.cpp)
namespace n00283e48 {
struct E283 { u8 _0[6]; u8 kind; u8 _7; };
extern E283 cm_tutorial_table[] asm("cm_tutorial_table");
extern s8* cm_tutorial_state asm("cm_tutorial_state");
void cmtutorial_fade_out_list(void) asm("cmtutorial_fade_out_list");
void cmtutorial_fade_out_page(u32) asm("cmtutorial_fade_out_page");
// Tutorial menu: goes to the next page, or closes the list after the last one.
/*TARGET 00283e48*/
void cmtutorial_next_page(void) asm("cmtutorial_next_page");
void cmtutorial_next_page(void) {
    s8* p = cm_tutorial_state;
    s32 i = p[14];
    if (i + 1 >= p[13]) {
        cmtutorial_fade_out_list();
        return;
    }
    cmtutorial_fade_out_page(cm_tutorial_table[p[i + 4]].kind != cm_tutorial_table[p[i + 5]].kind);
}
}  // namespace n00283e48

