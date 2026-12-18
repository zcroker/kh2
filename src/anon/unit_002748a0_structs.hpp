/*
 * The main screen of Jiminy's Journal (Tz::Jiminy). TzJmFrame is the main frame block: the L, R
 * and main frame sprites and the text built for the page switch labels. TzJmMenu and TzJmMenuInfo
 * hold the menu state and the sequence table, TzJmCurPos and TzJmSelPt the cursor and selection
 * points. Used by unit_002748a0.cpp.
 */
#pragma once
// Field layouts for the Jiminy menu objects in unit_002748a0.cpp (Tz::Jiminy).
// Only offsets seen in that file are named; names say how the code uses a field.

#include "../common/types.h"
#include "unit_0014ecb8_structs.hpp"
#include "unit_00242478_structs.hpp"
#include <stddef.h>

// Main frame block jiminy_main_frame: four frame sprites and the two text buffers of the L/R frame messages.
struct TzJmFrame {
    DkSpriteMessage item[4];      // 0x000 [0] L frame, [1] R frame, [2] main frame, [3] main frame cursor
    char mess_l[0x40];      // 0x6d0 text built for item[0] (SetMainFrameLRMess)
    char mess_r[1];         // 0x710 text built for item[1]; length not known
};
typedef char check_TzJmFrame_mess_l[(offsetof(TzJmFrame, mess_l) == 0x6d0) ? 1 : -1];
typedef char check_TzJmFrame_mess_r[(offsetof(TzJmFrame, mess_r) == 0x710) ? 1 : -1];

// Sequence table block jiminy_seq_tbl (0x110a0 bytes, freed by the Jiminy menu exit).
struct TzJmMenu {
    DkSprite sprite[4];   // 0x0000
    DkSpriteMessage item[6];          // 0x0660 [5] help window (CreateHelp)
    DkSprite list_a[32];  // 0x1098
    DkSprite list_b[32];  // 0x4398
    DkSprite rows[32];    // 0x7698 jiminy_*_list_rows
    DkSprite rows2[32];   // 0xa998 jiminy_*_list_rows2
    u8 pad_dc98[8];
    u8 list_e[32][0x1a0];       // 0xdca0 32 objects of 0x1a0 bytes (destroyed through vtable slot 0)
};
typedef char check_TzJmMenu_item[(offsetof(TzJmMenu, item) == 0x660) ? 1 : -1];
typedef char check_TzJmMenu_list_a[(offsetof(TzJmMenu, list_a) == 0x1098) ? 1 : -1];
typedef char check_TzJmMenu_rows[(offsetof(TzJmMenu, rows) == 0x7698) ? 1 : -1];
typedef char check_TzJmMenu_rows2[(offsetof(TzJmMenu, rows2) == 0xa998) ? 1 : -1];
typedef char check_TzJmMenu_list_e[(offsetof(TzJmMenu, list_e) == 0xdca0) ? 1 : -1];
typedef char check_TzJmMenu_size[(sizeof(TzJmMenu) == 0x110a0) ? 1 : -1];

// Menu info jiminy_menu_info (Tz::Jiminy::GetMenuInfo).
struct TzJmMenuInfo {
    u8 field_0;             // 0x0, set by jiminy_menu_info_set_field0
    u8 cover;               // 0x1, Tz::Jiminy::SetCover
};

// Saved cursor positions jiminy_cur_pos (cleared by jiminy_clear_tables).
struct TzJmCurPos {
    u16 cur[41];            // 0x00 Tz::Jiminy::SaveCurPos pos
    u16 top[41];            // 0x52 Tz::Jiminy::SaveCurPos topPos
};
typedef char check_TzJmCurPos_top[(offsetof(TzJmCurPos, top) == 82) ? 1 : -1];

// Record returned by global_ptr_by_flag2 (same layout as the local Pt27 in unit_002748a0.cpp).
struct TzJmSelPt {
    s16 x;                  // 0x0
    s16 pad_2;
    s16 y;                  // 0x4 compared with the layout's current sequence (func_0023f0c0)
};
typedef char check_TzJmSelPt_y[(offsetof(TzJmSelPt, y) == 4) ? 1 : -1];
