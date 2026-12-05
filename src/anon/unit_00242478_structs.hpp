#pragma once
// Field layouts for the Tz sub-menus in unit_00242478.cpp (SubMenu table, HEFT / HECO select items).
// Only offsets seen in that file are named; names say how the code uses a field.

#include "../common/types.h"
#include "unit_0014ecb8_structs.hpp"
#include <stddef.h>

// One 12-byte entry of the sub-menu table D_00371840 (returned by submenu_find_entry_by_id).
struct TzSubMenuEntry {
    s16 id;                 // 0x0, table ends with a negative id
    s16 request_id;         // 0x2, passed to menu_set_request_id / func_00253538
    void (*init)();         // 0x4, called by Tz::SubMenu::Init
    void (*exit)();         // 0x8, called by Tz::SubMenu::Exit
};
typedef char check_TzSubMenuEntry_exit[(offsetof(TzSubMenuEntry, exit) == 0x8) ? 1 : -1];

// 0x1b4-byte sprite: the Tz::Select items (func_002891b8) and the HEFT / HECO score sprites.
struct TzSelItem {
    DkSpriteLayout sprite;  // 0x000
    u32 field_198;          // 0x198, zeroed by the constructor; message (id or pointer) in the Jiminy menu
    u8 pad_19c[0x10];
    s32 field_1ac;          // 0x1ac, func_0028ddd8 of the item's sequence
    s32 align_type;         // 0x1b0, Tz__MenuUtil__GetAlignType of the item's sequence
};
typedef char check_TzSelItem_field_198[(offsetof(TzSelItem, field_198) == 0x198) ? 1 : -1];
typedef char check_TzSelItem_align_type[(offsetof(TzSelItem, align_type) == 0x1b0) ? 1 : -1];
typedef char check_TzSelItem_size[(sizeof(TzSelItem) == 0x1b4) ? 1 : -1];

// Tz::SmHelpMsg (12 bytes, allocated by the HEFT / HECO init).
struct TzSmHelpMsg {
    u32 field_0;            // 0x0
    u32 field_4;            // 0x4
    s32 field_8;            // 0x8, passed to func_00139d78 and func_0023e9b0
};
typedef char check_TzSmHelpMsg_size[(sizeof(TzSmHelpMsg) == 12) ? 1 : -1];

// Record returned by func_001d56c8 (read by the HEFT score text).
struct TzRec1d56c8 {
    u8 kind;                // 0x0, 3 = has a value to print
    u8 pad_1[3];
    u32 value;              // 0x4, printed with D_00371958
};

// One 36-byte row of the table returned by heco_get_pos_table.
struct TzHecoPos {
    u8 pad_0[0x1c];
    s8 sel_pos;             // 0x1c, passed to func_001a6d08
    u8 pad_1d[7];
};
typedef char check_TzHecoPos_size[(sizeof(TzHecoPos) == 36) ? 1 : -1];

// HECO work buffer heco_sel_info (0x394c bytes, set up by Tz__JmDic__Init).
struct TzHecoWork {
    u8 pad_0[0x3948];
    s8 field_3948[4];       // 0x3948, zeroed at init; per-entry value + 1 goes to func_002468e8
};
typedef char check_TzHecoWork_size[(sizeof(TzHecoWork) == 0x394c) ? 1 : -1];
