/*
 * System overview: item info text building for the menus (Tz::ItemInfo).
 * What it does in the game: MakeMsgTbl clears the message table and builds the stock or equip list;
 *   MakeStockMsg builds the item name and stock count lines for a range of rows; MakeCommandMsg
 *   builds an item's command list (names and icons); AddKnowItemInfo appends each new id from an
 *   8-entry table to the known list; CalcEquipMax returns how many of an equip slot kind a member
 *   has (1 for weapons, else item, armour or accessory slots).
 * Connections: the item tables and YS::MESSAGE; used by the camp item and shop screens.
 * Globals: str_star_d_item_info.
 */
// Linked unit 0x00282620-0x00282b00 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "unit_00282c68_structs.hpp"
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

// 00282620 (was src/anon/batch_w85.cpp)
// shared by the functions below (was copied into each namespace)
struct Item282;
struct List282;
struct Item282 { u16 id; u8 a, b; u16 pad; };
struct List282 { union { s32 n; u16 h; } u; Item282 e[1]; };

namespace n00282620 {
u8* func_001058e8(void) asm("func_001058e8");
/*TARGET 00282620*/
// appends each nonzero id from the 8-entry table that is not already listed
void Tz__ItemInfo__AddKnowItemInfo(List282* l) asm("Tz__ItemInfo__AddKnowItemInfo");
// appends each nonzero id from the 8-entry table that is not already listed
void Tz__ItemInfo__AddKnowItemInfo(List282* l) {
    s32 i, j;
    for (i = 0; i < 8; i++) {
        u16 id = ((u16*)(func_001058e8() + 14056))[i];
        if (id) {
            for (j = 0; j < l->u.n; j++) {
                u16 x = l->e[j].id;
                if (x && id == x) break;
            }
            if (j >= l->u.n) {
                l->e[l->u.n].id = id;
                l->e[l->u.n].a = 0;
                l->e[l->u.n].b = 0;
                l->u.n++;
            }
        }
    }
}
}  // namespace n00282620

// 002826f8 (was src/anon/batch_wcx2.cpp)
namespace n002826f8 {
// --------------------
u8* func_00281180_x9057(s32) asm("func_00281180");
s32 func_00281480(s32, s32) asm("func_00281480");
s32 func_002813b8() asm("func_002813b8");
s32 func_00281420_x9060() asm("func_00281420");
// Returns the max count of an equip slot kind `k` for item info `p`: 1 for weapons, the
// number of usable item slots for kind 1, otherwise the member's armor, accessory or
// item slot counts.
/*TARGET 002826f8*/
s32 Tz__ItemInfo__CalcEquipMax(u8* p, s32 a, s32 k) asm("Tz__ItemInfo__CalcEquipMax");
s32 Tz__ItemInfo__CalcEquipMax(u8* p, s32 a, s32 k) {
    s32 r = 0;
    u8* t = *(u8**)(func_00281180_x9057(((TzItemInfo283*)p)->party_info) + 580);
    switch (k) {
    case 0:
        r = 1;
        break;
    case 1:
        if (func_00281480(((TzItemInfo283*)p)->party_info, a)) {
            s32 m = func_002813b8();
            m &= func_00281420_x9060();
            s32 i;
            for (i = 0; i < 7; i++) r += (m >> i) & 1;
        }
        break;
    case 2: r = t[16]; break;
    case 3: r = t[17]; break;
    case 4: r = t[18]; break;
    }
    return r;
}
}  // namespace n002826f8

// 002827e0 (was src/anon/tiny_leaf.cpp)
namespace n002827e0 {
/*TARGET 002827e0*/
u32 get_indexed_word(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z16get_indexed_wordjjjj");
u32 get_indexed_word(u32 a0, u32 a1, u32 a2, u32 a3) {  // get_indexed_word
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r5 = (u32)(r5 << 2);
    r5 = (u32)(r5 + r4);
    r2 = *(u32*)((u32)r5 + (s32)(4112));
    return r2;
}
}  // namespace n002827e0

// 002827f0 (was src/anon/batch_w3735.cpp)
namespace n002827f0 {
void item_info_clear_table(u8*) asm("item_info_clear_table");
void Tz__ItemInfo__MakeStockMsg(u8*, s32, s32) asm("Tz__ItemInfo__MakeStockMsg");
void Tz__ItemInfo__MakeEquipMsg(u8*) asm("Tz__ItemInfo__MakeEquipMsg");
/*TARGET 002827f0*/
// Clears the message table (00281f70), then builds the stock or the equip list depending on the flag at +4104.
// MakeEquipMsg takes only the object (00282b00 never reads a1/a2), so b and c die in the first block
// and local-alloc gives them s0/s1 before a gets s2, as the original does.
void Tz__ItemInfo__MakeMsgTbl(u8* a, s32 b, s32 c) asm("Tz__ItemInfo__MakeMsgTbl");
void Tz__ItemInfo__MakeMsgTbl(u8* a, s32 b, s32 c) {
    item_info_clear_table(a);
    if (((TzItemInfo283*)a)->use_equip_msg == 0) Tz__ItemInfo__MakeStockMsg(a, b, c);
    else Tz__ItemInfo__MakeEquipMsg(a);
}
}  // namespace n002827f0

// 00282858 (was src/anon/batch_w85.cpp)
namespace n00282858 {
extern u8 str_star_d_item_info[] asm("str_star_d_item_info");
u32 func_00259618(u16, u8*, s32) asm("func_00259618");
void func_00192b30(u32) asm("func_00192b30");
void YS__MESSAGE__Sprintf(u8*, u8*, u8) asm("YS__MESSAGE__Sprintf");
// Builds the item name and stock count text lines for `count` rows of an item list
// starting at `first`.
/*TARGET 00282858*/
void Tz__ItemInfo__MakeStockMsg(List282* l, s32 first, s32 count) asm("Tz__ItemInfo__MakeStockMsg");
void Tz__ItemInfo__MakeStockMsg(List282* l, s32 first, s32 count) {
    s32 i;
    for (i = 0; i < count; i++) {
        Item282* e;
        u8* row;
        if (i + first >= l->u.n) break;
        e = &l->e[first + i];
        row = (u8*)l + i * 80;
        func_00192b30(func_00259618(e->id, row + 1556, e->b != 0));
        if (e->a != 1) YS__MESSAGE__Sprintf(row + 1540, str_star_d_item_info, e->a);
        else row[1540] = 0;
    }
}
}  // namespace n00282858

// 00282940 (was src/anon/batch_w289.cpp)
namespace n00282940 {
struct GEnt { u16 id; u8 b2; u8 b3; u16 pad; };
struct GRow { char name[8]; u8 flag; u8 pad[7]; char buf[64]; };
struct GObj { s32 count; GEnt e[256]; GRow rows[8]; };
struct GInfo { u16 h0; u8 b2; u8 b3; u16 h4; };
struct GItem { u32 f0, f4, f8; };
extern char str_star_d_item_info[] asm("str_star_d_item_info");
GInfo* YS__ITEM_TABLE__Get(u32) asm("YS__ITEM_TABLE__Get");
// table24_find_by_id
u32 YS__ITEM__GetCommand(u32) asm("YS__ITEM__GetCommand");
GItem* YS__COMMAND_ELEM__Get(u32) asm("YS__COMMAND_ELEM__Get");
s32 func_001a6598(u32) asm("func_001a6598");
void cmcomm_item_font_icon(u32, char*, s32, s32) asm("cmcomm_item_font_icon");
s32 func_002595e0(void) asm("func_002595e0");
void func_002595e8(char*, u32) asm("func_002595e8");
u32 YS__MESSAGE__Get(u32) asm("YS__MESSAGE__Get");
void YS__MESSAGE__Sprintf(char*, char*) asm("YS__MESSAGE__Sprintf");
u32 func_00259618(u32, char*, s32) asm("func_00259618");
void func_00192b30(u32) asm("func_00192b30");
// Builds the command list message for an item (`start`, `n` rows) for the item info
// display: command names and icons.
/*TARGET 00282940*/
void Tz__ItemInfo__MakeCommandMsg(GObj* obj, s32 start, s32 n) asm("Tz__ItemInfo__MakeCommandMsg");
void Tz__ItemInfo__MakeCommandMsg(GObj* obj, s32 start, s32 n) {
    for (s32 i = 0; i < n; i++) {
        s32 idx = i + start;
        s32 arg;
        if (idx >= obj->count) return;
        GInfo* info = YS__ITEM_TABLE__Get(obj->e[idx].id);  // table24_find_by_id
        u8 kind = info->b2;
        if (kind == 0 || kind == 18) {
            GItem* item = YS__COMMAND_ELEM__Get(YS__ITEM__GetCommand(info->h0));
            u32 msg = item->f8;
            char* p = obj->rows[i].buf;
            if (info->b2 == 0) arg = obj->e[idx].b3 != 0;
            else arg = func_001a6598(info->h4) == 0;
            cmcomm_item_font_icon(info->b2, p, arg, 1);
            p += func_002595e0();
            func_002595e8(p, YS__MESSAGE__Get(msg));
        } else {
            func_00192b30(func_00259618(obj->e[idx].id, obj->rows[i].buf, obj->e[idx].b3 != 0));
        }
        arg = obj->e[idx].b2;
        if (arg != 1) YS__MESSAGE__Sprintf(obj->rows[i].name, str_star_d_item_info);
        else obj->rows[i].name[0] = 0;
        obj->rows[i].flag = 0;
    }
}
}  // namespace n00282940

