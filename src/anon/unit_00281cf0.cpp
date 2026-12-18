/*
 * System overview: item info lists and item pictures in menus (Tz::ItemInfo, Tz::ItemPicDraw).
 * What it does in the game: builds the list of owned items of a category for a menu (skipping
 *   hidden ones), tells which equipment kinds a member can use, and loads and shows the picture of
 *   the selected item after a short delay (15 frames) along with its help message.
 * Main functions: Tz::ItemInfo constructors, GetItemTypeMask, SetItemInfo,
 *   iteminfo_build_item_list, Tz::ItemPicDraw::ChkLoadEntry, helpmess_set.
 * Globals: itempicdraw_load_wait.
 * Connections: Tz::UnitLoad (file loading) and the item tables.
 */
// Linked unit 0x00281cf0-0x002823b0 (one namespace per old matched source; class methods in their own namespace).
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
#include "../tozawa/item_info.hpp"
#include "../tozawa/multi_seq.hpp"
#include "../tozawa/party_info.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../tozawa/chg_member.hpp"

// 00281cf0 (was src/anon/batch_w209.cpp)
namespace n00281cf0 {
// --- 00281cf0
extern void func_00281b30(u32) asm("func_00281b30");
extern u8 D_0035f298 asm("D_0035f298");
extern f32 itempicdraw_load_wait asm("itempicdraw_load_wait");
extern u16 help_mess_current_id asm("help_mess_current_id");
// Sets the item help message: restarts the picture load wait (15 frames) and loads the item picture.
/*TARGET 00281cf0*/
void helpmess_set(u32 a) asm("helpmess_set");
void helpmess_set(u32 a) {
    itempicdraw_load_wait = 15.0f;
    D_0035f298 = 0;
    func_00281b30(a);
    help_mess_current_id = a;
}
}  // namespace n00281cf0

// 00281d38 (was gap, written for the unit)
namespace n00281d38 {
extern s16 help_mess_current_id asm("help_mess_current_id");
s16 func_00281d38(void) asm("func_00281d38");
s16 func_00281d38(void) {
    return help_mess_current_id;
}
}  // namespace n00281d38

// 00281d48 (was src/anon/batch_w85.cpp)
namespace n00281d48 {
extern f32 itempicdraw_load_wait asm("itempicdraw_load_wait");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
extern u8 D_0035f298 asm("D_0035f298");
struct Snd281 { s16 id; };
extern Snd281 help_mess_current_id asm("help_mess_current_id");
double fptodp(f32) asm("fptodp");
// float_to_double
s32 dpcmp(double, double) asm("dpcmp");
// double_compare
s32 func_001688b8(void) asm("func_001688b8");
s32 Tz__UnitLoad__isLoad(s16) asm("Tz__UnitLoad__isLoad");
void unitload_add_ids(Snd281*, s32) asm("unitload_add_ids");
// Item picture: counts down the load delay, then requests the next picture.
/*TARGET 00281d48*/
void Tz__ItemPicDraw__ChkLoadEntry(void) asm("Tz__ItemPicDraw__ChkLoadEntry");
void Tz__ItemPicDraw__ChkLoadEntry(void) {
    if (itempicdraw_load_wait <= 0.0f) return;
    if (0.0f < itempicdraw_load_wait) itempicdraw_load_wait = itempicdraw_load_wait - dk_vsync_func_frame_time;
    if (dpcmp(fptodp(itempicdraw_load_wait), 0.0) < 0) itempicdraw_load_wait = 0.0f;
    if (dpcmp(fptodp(itempicdraw_load_wait), 0.0) > 0) return;
    if (func_001688b8()) return;
    if (!Tz__UnitLoad__isLoad(help_mess_current_id.id)) unitload_add_ids(&help_mess_current_id, 1);
    D_0035f298 = 1;
}
}  // namespace n00281d48

// 00281e20 (was src/anon/tiny_auto80_queue.cpp)
namespace n00281e20 {
extern u16 help_mess_current_id asm("help_mess_current_id");
extern u8  D_0035f298 asm("D_0035f298");
void Tz__ItemPicDraw__Create(...) asm("Tz__ItemPicDraw__Create");
u32 Tz__UnitLoad__isLoad(...) asm("Tz__UnitLoad__isLoad");
// Shows the item picture once its file has finished loading.
/*TARGET 00281e20*/
void func_00281e20() asm("_Z13func_00281e20v");
void func_00281e20() {
    if (*(u8*)(u32)&D_0035f298 != 0u) {
        if (Tz__UnitLoad__isLoad((u32)(s32)(*(s16*)(u32)&help_mess_current_id)) != 0u) {
            Tz__ItemPicDraw__Create((u32)(s32)(*(s16*)(u32)&help_mess_current_id));
            *(u8*)(u32)&D_0035f298 = 0u;
        }
    }
}
}  // namespace n00281e20

// 00281e70 (was src/anon/batch_w3.cpp)
namespace n00281e70 {
extern u32 cm_item_help_sprite asm("cm_item_help_sprite");
extern u8 D_0035f299 asm("D_0035f299");
/*TARGET 00281e70*/
void store_global_and_clear_flag(u32 a) asm("store_global_and_clear_flag");
void store_global_and_clear_flag(u32 a) {  // store_global_and_clear_flag
    cm_item_help_sprite = a;
    D_0035f299 = 0;
}
}  // namespace n00281e70

// 00281e88 (was src/anon/batch_w23.cpp)
namespace n00281e88 {
void func_00281f40(void*, s32) asm("func_00281f40");
void Tz__ItemInfo__SetItemInfo(void*) asm("Tz__ItemInfo__SetItemInfo");
// memset_1920
void item_info_clear_table(void*) asm("item_info_clear_table");
void Tz__ItemInfo__ItemInfo(void*) asm("Tz__ItemInfo__ItemInfo");
// Item info constructor (second copy): clears its picture slots and tables and runs the base setup.
/*TARGET 00281e88*/
void item_info_ctor_a(void* p) asm("item_info_ctor_a");
void item_info_ctor_a(void* p) {
    func_00281f40(p, 0);
    Tz__ItemInfo__SetItemInfo(p);  // memset_1920
    item_info_clear_table(p);
    Tz__ItemInfo__ItemInfo(p);
}
}  // namespace n00281e88

// 00281ec8 (was src/anon/batch_w11.cpp)
namespace n00281ec8 {
void func_00281f40(void*, s32) asm("func_00281f40");
void Tz__ItemInfo__SetItemInfo(void*) asm("Tz__ItemInfo__SetItemInfo");
// memset_1920
void item_info_clear_table(void*) asm("item_info_clear_table");
void Tz__ItemInfo__ItemInfo(void*) asm("Tz__ItemInfo__ItemInfo");
// Item info constructor: clears its picture slots and tables and runs the base setup.
/*TARGET 00281ec8*/
void item_info_ctor_b(void* p) asm("item_info_ctor_b");
void item_info_ctor_b(void* p) {
    func_00281f40(p, 0);
    Tz__ItemInfo__SetItemInfo(p);  // memset_1920
    item_info_clear_table(p);
    Tz__ItemInfo__ItemInfo(p);
}
}  // namespace n00281ec8

// 00281f08 (was gap, written for the unit)
namespace n00281f08 {
void func_00281f08(void) asm("func_00281f08");
void func_00281f08(void) {
}
}  // namespace n00281f08

// 00281f10 (was src/anon/misc_2.cpp)
namespace n00281f10 {
/*TARGET 00281f10*/
// 0x00263ea0: definition moved into src/anon/unit_002632d0.cpp

void item_info_dtor(void* self) asm("_Z14item_info_dtorPv");
// 0x00263ea0: definition moved into src/anon/unit_002632d0.cpp

void item_info_dtor(void* self) {}
}  // namespace n00281f10

// 00281f18 (was src/tz/ui_accessors.cpp)
namespace Tz { // method 00281f18
/*TARGET 00281f18*/
s32 ItemInfo::GetInfoMax() { return reinterpret_cast<ItemInfoLayout*>(this)->infoMax; }
}  // Tz

// 00281f20 (was src/tz/ui_accessors.cpp)
namespace Tz { // method 00281f20
/*TARGET 00281f20*/
void* ItemInfo::GetInfo() { return reinterpret_cast<void*>((char*)this + 4); }
}  // Tz

// 00281f30 (was src/tz/ui_accessors.cpp)
namespace Tz { // method 00281f30
/*TARGET 00281f30*/
void* ItemInfo::GetMsgTbl() { return reinterpret_cast<void*>((char*)this + 1540); }
}  // Tz

// 00281f40 (was src/tz/ui_accessors.cpp)
namespace Tz { // method 00281f40
/*TARGET 00281f40*/
void ItemInfo::SetPartyInfo(PartyInfo* v) {
    reinterpret_cast<ItemInfoLayout*>(this)->partyInfo = v;
}
}  // Tz

// 00281f48 (was src/anon/tiny_wrappers_more.cpp)
namespace n00281f48 {
u32 memset(u32, u32, u32, u32) asm("_Z6memsetjjjj");
/*TARGET 00281f48*/
u32 Tz__ItemInfo__SetItemInfo(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z25Tz__ItemInfo__SetItemInfojjjj");
u32 Tz__ItemInfo__SetItemInfo(u32 a0, u32 a1, u32 a2, u32 a3) {  // memset_1920
    *(u32*)((u32)(a0) + 0u) = (u32)(0x00000000u);
    return memset(((u32)(a0) + 4u), 0x00000000u, 0x00000780u, a3);
}
}  // namespace n00281f48

// 00281f70 (was src/anon/tiny_wrappers_more.cpp)
namespace n00281f70 {
u32 memset(u32, u32, u32, u32) asm("_Z6memsetjjjj");
/*TARGET 00281f70*/
u32 item_info_clear_table(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21item_info_clear_tablejjjj");
u32 item_info_clear_table(u32 a0, u32 a1, u32 a2, u32 a3) {
    return memset(((u32)(a0) + 1540u), 0x00000000u, 0x00000a00u, a3);
}
}  // namespace n00281f70

// Tz::ItemInfo work as seen by its constructor and GetItemTypeMask (head: ItemInfoLayout).
struct ItemInfoWork281 {
    s32 info_max;           // 0x0000
    u8 pad_0x4[0x1000];
    u32 party_info;         // 0x1004 PartyInfo (SetPartyInfo), passed to find_halfword_index / func_002811b0
    s32 field_1008;         // 0x1008 -1 on construction
    s32 field_100c;         // 0x100c -1 on construction
    u32 field_1010[5];      // 0x1010 cleared on construction
    u8 field_1024[64];      // 0x1024 cleared on construction
};
typedef char check_ItemInfoWork281_party_info[(offsetof(ItemInfoWork281, party_info) == 0x1004) ? 1 : -1];
typedef char check_ItemInfoWork281_field_1010[(offsetof(ItemInfoWork281, field_1010) == 0x1010) ? 1 : -1];
typedef char check_ItemInfoWork281_field_1024[(offsetof(ItemInfoWork281, field_1024) == 0x1024) ? 1 : -1];

// 00281f90 (was src/anon/batch_w31.cpp)
namespace n00281f90 {
// 0x002594b8: definition moved into src/anon/unit_002588e8.cpp

void* memset_(void*, int, u32) asm("memset");
// Item info constructor: clears its ids, slots and work buffer.
/*TARGET 00281f90*/
void Tz__ItemInfo__ItemInfo(u8* p) asm("Tz__ItemInfo__ItemInfo");
void Tz__ItemInfo__ItemInfo(u8* p) {
    ItemInfoWork281* w = (ItemInfoWork281*)p;
    w->field_1008 = -1;
    w->field_100c = -1;
    u32* q = w->field_1010;
    for (s32 i = 4; i >= 0; i--) *q++ = 0;
    memset_(w->field_1024, 0, 64);
}
}  // namespace n00281f90

// 00281fe0 (was src/anon/batch_w322.cpp)
namespace n00281fe0 {
struct W322Pr { s8 a; s8 b; };
extern W322Pr item_info_type_mask_table[] asm("item_info_type_mask_table");
s32 find_halfword_index(u32, s32) asm("find_halfword_index");
// find_halfword_index
s32 func_002811b0(u32, s32) asm("func_002811b0");
// Returns the item type mask for item `a1` of party member `m`: which equipment kinds
// (weapon, armor, accessory, item) it can go in.
/*TARGET 00281fe0*/
u32 Tz__ItemInfo__GetItemTypeMask(u8* o, s32 a1, s32 m) asm("Tz__ItemInfo__GetItemTypeMask");
u32 Tz__ItemInfo__GetItemTypeMask(u8* o, s32 a1, s32 m) {
    u32 r = 0; s32 i;
    if (m == 1 || m == 11 || m == 0) {
        if (a1 == 0) {
            for (i = 0; item_info_type_mask_table[i].a >= 0; i++) r |= 1 << item_info_type_mask_table[i].b;
        } else {
            s32 v = find_halfword_index(((ItemInfoWork281*)o)->party_info, a1 < 5 ? a1 - 1 : a1 - 5);  // find_halfword_index
            v = func_002811b0(((ItemInfoWork281*)o)->party_info, v);
            for (i = 0; item_info_type_mask_table[i].a >= 0; i++) {
                if (item_info_type_mask_table[i].a == v) { r = 1 << item_info_type_mask_table[i].b; break; }
            }
        }
    }
    if (m == 2 || m == 0) r |= 0x4000;
    if (m == 3 || m == 0) r |= 0x8000;
    if (m == 4 || m == 0 || m == 10) r |= 1;
    if (m == 5 || m == 0) r |= 2;
    if (m == 6 || m == 0) r |= 0x10000;
    if (m == 7 || m == 0) r |= 0x20000;
    if (m == 8 || m == 0) r |= 0x100000;
    if (m == 9 || m == 10) r |= 0x40000;
    if (m == 12 || m == 0) r |= 0xc000;
    if (m == 13 || m == 0) r |= 3;
    if (m == 14 || m == 0) { r |= 0x20000; r |= 0x10000; r |= 0x100000; }
    return r;
}
}  // namespace n00281fe0

// 00282228 (was src/anon/auto200_999.cpp)
namespace n00282228 {
// Returns 1 when bit n of the value is set.
/*TARGET 00282228*/
u32 bit_test_idx(u32 a0, u32 a1, u32 a2) asm("_Z12bit_test_idxjjj");
u32 bit_test_idx(u32 a0, u32 a1, u32 a2) {  // bit_test_idx
    u32 mask = 1;
    mask <<= a1;
    a2 &= mask;
    a2 = (u32)(0 < a2);
    return a2;
}
}  // namespace n00282228

// 00282240 (was src/anon/batch_w1590.cpp)
namespace n00282240 {
void Tz__ItemInfo__SetItemInfo(s32, s32, s32) asm("Tz__ItemInfo__SetItemInfo");
s32 Tz__ItemInfo__GetItemTypeMask(s32, s32, s32) asm("Tz__ItemInfo__GetItemTypeMask");
void iteminfo_build_item_list(s32, s32, s32) asm("iteminfo_build_item_list");
void Tz__ItemInfo__SetEquip(s32, s32, s32) asm("Tz__ItemInfo__SetEquip");
/*TARGET 00282240*/
// 0x002589b0: definition moved into src/anon/unit_002588e8.cpp

void iteminfo_build(s32 a, s32 b, s32 c) asm("iteminfo_build");
// 0x002589b0: definition moved into src/anon/unit_002588e8.cpp

void iteminfo_build(s32 a, s32 b, s32 c) {
    s32 r;
    Tz__ItemInfo__SetItemInfo(a, b, c);
    r = Tz__ItemInfo__GetItemTypeMask(a, b, c);
    if (b < 5) {
        iteminfo_build_item_list(a, b, r);
    } else {
        Tz__ItemInfo__SetEquip(a, b, r);
    }
}
}  // namespace n00282240

// 002822c0 (was src/anon/batch_w1596.cpp)
namespace n002822c0 {
// 0x00285828: definition moved into src/anon/unit_002853b8.cpp

// ---- 002822c0
struct E2822c0 { u16 id; u8 kind; u8 z; s16 v; };
struct L2822c0 { union { s32 n; s16 nh; }; E2822c0 e[682]; s32 pad; s32 h; s32 m; s32 sel; };
void Tz__ItemInfo__ItemInfo(L2822c0*) asm("Tz__ItemInfo__ItemInfo");
s32 find_halfword_index(s32, s32) asm("find_halfword_index");
u16* func_001a8110(u16*) asm("func_001a8110");
s32 bit_test_idx(L2822c0*, u8, s32) asm("bit_test_idx");
u8 func_001a3570(u16) asm("func_001a3570");
s32 func_00282ec0(u16) asm("func_00282ec0");
// Builds an item list `l` of owned items of category mask `a2` (excluding hidden ones),
// with the selection set to item `a1` if given.
/*TARGET 002822c0*/
void iteminfo_build_item_list(L2822c0* l, s32 a1, s32 a2) asm("iteminfo_build_item_list");
void iteminfo_build_item_list(L2822c0* l, s32 a1, s32 a2) {
    u16* it = 0;
    E2822c0* e = l->e;
    Tz__ItemInfo__ItemInfo(l);
    l->m = 0;
    if (a1) l->sel = find_halfword_index(l->h, a1 - 1);
    l->n = 0;
    for (;;) {
        it = func_001a8110(it);
        if (!it) break;
        if (!bit_test_idx(l, ((u8*)it)[2], a2)) continue;
        u8 k = func_001a3570(it[0]);
        if (!k) continue;
        if (func_00282ec0(it[0])) continue;
        e->kind = k;
        e->id = it[0];
        e->z = 0;
        e->v = 999;
        e++;
        l->n++;
    }
}
}  // namespace n002822c0

