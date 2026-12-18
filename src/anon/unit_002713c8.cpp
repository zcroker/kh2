/*
 * System overview: helpers of the camp menu Customize page (Tz::CmCustom), where commands and items
 *   are set to the command menu and item slots.
 * What it does in the game: MakeItemMess writes an item line (item or ability icon then the item or
 *   command name, or "empty"); Command2Item returns the item id whose command is a key;
 *   cmcustom_copy_table_message copies a table message and marks the default selection, loading
 *   icons for types 2 and 4.
 * Connections: YS::MESSAGE, YS::COMMAND_ELEM, YS::ITEM_TABLE. Globals: the .rodata tables at
 *   0x37396c-0x37399c.
 */
// Linked unit 0x002713c8-0x00271900 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "../tozawa/menu_sound.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../tozawa/cmenu_custom.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "cm_custom_work.hpp"

// .rodata 0x37396c-0x37399c: tables that old code reads as extern D_
extern const u32 R_0037396c[1] asm("D_0037396c") __attribute__((aligned(4))) = { 0x0 };
extern const u32 R_00373970[8] asm("cm_custom_message_ids") __attribute__((aligned(4))) = { 0x8486, 0x8487, 0x8488, 0x8489, 0x848a, 0x848b, 0x96, 0x0 };
extern const u32 R_00373990[3] asm("D_00373990") __attribute__((aligned(4))) = { 0x900095, 0x8a008f, 0x89 };

// 002713c8 (was src/anon/batch_w3808_g.cpp)
namespace n002713c8 {
s32 func_00287bc0(void) asm("func_00287bc0");
u8* func_00257770(void) asm("func_00257770");
s32 func_0028b040(u32) asm("func_0028b040");
s32 func_00257070(s32) asm("func_00257070");
void cmcustom_get_type_table(s32, s8**, s32*) asm("cmcustom_get_type_table");
s32 cmcustom_index_to_type(s32) asm("cmcustom_index_to_type");
void memset(void*, s32, s32) asm("memset");
u8* func_00273140(s32) asm("func_00273140");
void Tz__CmCustom__MakeItemMess(s32, u8*, s32, s32, s32) asm("Tz__CmCustom__MakeItemMess");
void cmcustom_copy_table_message(s32, u8*) asm("cmcustom_copy_table_message");
u8* Tz__CmCustom__GetFriendInfo(s32, s32) asm("Tz__CmCustom__GetFriendInfo");
void func_002595b8(s32, u8*, s32) asm("func_002595b8");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern u8* cm_custom_work asm("cm_custom_work");
extern s8* D_01e21ed0 asm("D_01e21ed0");
extern s8 D_00373aa8[] asm("D_00373aa8");
// 002713c8: fills the menu entry list (32-byte entries at base+0xae10) for each target type,
// marking the default selection, and loads icons for types 2 and 4 when flag is set.
void ttarget0_002713c8() asm("_Z17ttarget0_002713c8v");
/*TARGET 002713c8*/
void ttarget0_002713c8() asm("_Z17ttarget0_002713c8v");
void ttarget0_002713c8() {
    s32 arr[8];
    s32 count;
    s32 mode;
    s32 flag;
    s32 n;
    s32 k;
    s32 j;
    u8* base;
    s32 sel;
    s32 i;
    s32 m;
    mode = func_00287bc0();
    base = func_00257770();
    if (mode == 25) flag = func_0028b040(camp_menu_list_sel);
    else flag = func_00257070(25);
    cmcustom_get_type_table(flag, &D_01e21ed0, &count);
    for (i = 0; i < count; i++) {
        arr[i] = cmcustom_index_to_type(D_01e21ed0[i]);
    }
    j = 0;
    memset(base + 0xae10, 0, 0x300);
    k = 0;
    memset(base + 0xb110, 0, 0x60);
    for (i = 0; i < count; i++) {
        n = arr[i];
        for (m = 0; m < n; m++, k++) {
            s32 on = 0;
            s32 t = D_01e21ed0[i];
            sel = -1;
            // switch (t) { case 0: ... case 1: ... } as the compiler's compare tree
            if (t == 1) goto type1;
            if (t >= 2) goto done;
            if (t != 0) goto done;
            on = 1;
            if (mode == 25) sel = D_00373aa8[m];
            goto done;
        type1:
            on = 1;
        done:
            if (D_01e21ed0[i] != 3) {
                s32 a3;
                if (((CmCustomWork*)cm_custom_work)->e[j].id != 0 && func_00273140(j)[2] == 18) {
                    a3 = ((CmCustomWork*)cm_custom_work)->e[j].a == 0;
                } else {
                    a3 = ((CmCustomWork*)cm_custom_work)->e[j].a == 1;
                }
                Tz__CmCustom__MakeItemMess(((CmCustomWork*)cm_custom_work)->e[j].id, base + k * 32 + 0xae10, on, a3, sel);
                j++;
            } else {
                cmcustom_copy_table_message(((CmCustomWork*)cm_custom_work)->field_3, base + k * 32 + 0xae10);
            }
            if (flag) {
                s32 a0 = D_01e21ed0[i];
                if (a0 == 2 || a0 == 4) {
                    func_002595b8(Tz__CmCustom__GetFriendInfo(a0, ((CmCustomEnt*)cm_custom_work)[j].b)[4], base + k * 4 + 0xb110, 1);
                }
            }
        }
    }
}
}  // namespace n002713c8

// 00271710 (was src/anon/batch_w1597.cpp)
namespace n00271710 {
// 00271710: refresh a message slot; returns a1
struct W1597It { u16 h0; u8 b2; u8 pad[5]; u16 h8; };
struct W1597Rec { u8 pad[8]; s32 f8; };
W1597It* YS__ITEM_TABLE__Get(s32) asm("YS__ITEM_TABLE__Get");
void cmcomm_item_font_icon(u8, s32, u8, s32) asm("cmcomm_item_font_icon");
void func_002595b8(s32, s32, s32) asm("func_002595b8");
s32 YS__ITEM__GetCommand(u16) asm("YS__ITEM__GetCommand");
W1597Rec* YS__COMMAND_ELEM__Get(s32) asm("YS__COMMAND_ELEM__Get");
s32 func_002595e0() asm("func_002595e0");
u32 YS__MESSAGE__Get(u32) asm("YS__MESSAGE__Get");
u32 func_002595e8(u32, u32) asm("func_002595e8");
// Customize page: writes an item line into buffer `a1`: an item or ability icon, then
// the item name (or its command name when `a2` is set), or "empty" (0x8448) for no item.
// Returns `a1`.
/*TARGET 00271710*/
s32 Tz__CmCustom__MakeItemMess(s32 a0, u32 a1, u8 a2, u8 a3, s32 t0) asm("Tz__CmCustom__MakeItemMess");
s32 Tz__CmCustom__MakeItemMess(s32 a0, u32 a1, u8 a2, u8 a3, s32 t0)
{
    W1597It* p;
    if (a0) p = YS__ITEM_TABLE__Get(a0); else p = 0;
    u32 v = 0x8448;
    if (t0 < 0) {
        if (p) cmcomm_item_font_icon(p->b2, a1, a3, 1);
    } else {
        func_002595b8(t0, a1, 1);
    }
    if (a2) {
        if (a0) v = YS__COMMAND_ELEM__Get(YS__ITEM__GetCommand(p->h0))->f8;
    } else if (a0) {
        v = p->h8;
    }
    u32 x;
    if (t0 < 0 && !p) x = a1; else x = a1 + func_002595e0();
    func_002595e8(x, YS__MESSAGE__Get(v));
    return a1;
}
}  // namespace n00271710

// 00271828 (was src/anon/batch_w210.cpp)
namespace n00271828 {
extern u32 cm_custom_message_ids[] asm("cm_custom_message_ids");
u32 YS__MESSAGE__Get(u32) asm("_Z16YS__MESSAGE__Getjjjj");
u32 CopyMessage(u32, u32) asm("_ZN2Tz6CmComm11CopyMessageEPcPKN2YS7MESSAGEE");
/*TARGET 00271828*/
// 0x001712b0: definition moved into src/anon/unit_00170f58.cpp

// 00178570: moved to src/yasui/libys/player.cpp

u32 cmcustom_copy_table_message(u32 i, u32 b) asm("cmcustom_copy_table_message");
// 0x001712b0: definition moved into src/anon/unit_00170f58.cpp

// 00178570: moved to src/yasui/libys/player.cpp

u32 cmcustom_copy_table_message(u32 i, u32 b) {
    u32 s = b;
    CopyMessage(s, YS__MESSAGE__Get(cm_custom_message_ids[i]));
    return s;
}
}  // namespace n00271828

// 00271870 (was src/anon/batch_w52.cpp)
namespace n00271870 {
u8* func_001a8110(u8*) asm("func_001a8110");
u32 YS__ITEM__GetCommand(u16) asm("YS__ITEM__GetCommand");
// Returns the item id whose command is `key` (searching item and ability entries), or 0.
/*TARGET 00271870*/
u32 Tz__CmCustom__Command2Item(u32 key) asm("Tz__CmCustom__Command2Item");
u32 Tz__CmCustom__Command2Item(u32 key) {
    u8* e = 0;
    u32 r = 0;
    if (!key) return 0;
    while ((e = func_001a8110(e)) != 0) {
        if (e[2] == 18 || e[2] == 0) {
            if (YS__ITEM__GetCommand(*(u16*)e) == key) {
                r = *(u16*)e;
                break;
            }
        }
    }
    return r;
}
}  // namespace n00271870

