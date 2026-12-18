/*
 * The top page of the camp (pause) menu (Tz::CmTop): the saved cursor positions (cm_top_cur_pos,
 * cursor and top row for each list) and the item table entry read for the item font colour. Used
 * by unit_00254020.cpp.
 */
#ifndef UNIT_00254020_STRUCTS_HPP
#define UNIT_00254020_STRUCTS_HPP
// Struct views used by unit_00254020 (Tz::CmTop camp menu).
#include "../common/types.h"
#include <stddef.h>

// Saved camp-menu cursor positions cm_top_cur_pos (0x98 bytes, up to cm_top_party_info).
struct CmTopCurPos {
    s16 cur[38];          // 0x00 CmTop::GetCurPos / func_00257050 pos
    s16 top[38];          // 0x4c CmTop::GetCurTopPos / func_00257050 top pos
};
typedef char check_CmTopCurPos_top[(offsetof(CmTopCurPos, top) == 0x4c) ? 1 : -1];
typedef char check_CmTopCurPos_size[(sizeof(CmTopCurPos) == 0x98) ? 1 : -1];

// Item table entry (YS__ITEM_TABLE__Get), as read by Tz::CmTop::GetItemFontColor.
struct CmItemEnt {
    u8 pad_0[2];
    u8 type;              // 0x02 item type (0, 18 checked)
    u8 pad_3;
    u16 field_4;          // 0x04 passed to func_001a6598
};
typedef char check_CmItemEnt_field_4[(offsetof(CmItemEnt, field_4) == 4) ? 1 : -1];

#endif
