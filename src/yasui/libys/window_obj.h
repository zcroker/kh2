/*
 * System overview: message and tutorial windows, field layout only.
 * What it models: YS::WINDOW (0x84), YS::WINDOW_BASE (0xb6c), YS::WINDOW_TUTORIAL (0x1230) and
 * YS::WINDOW_OBJ2D (0x1c), plus their parts: the cursor (YsCursor), the page turner
 * (YsTurnPage), the message drawer (YsMessageDraw) and tutorial parts.
 * Connections: drawn with YiSequence layout sequences.
 */
#pragma once
// YS::WINDOW and its parts: the one shared definition of YS::WINDOW (0x84), YS::WINDOW_BASE (0xb6c),
// YS::WINDOW_TUTORIAL (0x1230) and YS::WINDOW_OBJ2D (0x1c).
// Moved from unit_001abb28_structs.hpp; replaces the views Win590 / Win398Inner (unit_0031e268_structs.hpp)
// and WinObj2d / WinBaseMembers (unit_0031f2f8_structs.hpp).
#include "../../common/types.h"
#include <stddef.h>
#include "../../ishi/sequence_obj.h"

#define YS_WIN_CHECK(T, f, off) typedef char check_yswin_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]
#define YS_WIN_SIZE(T, n) typedef char check_yswin_##T##_size[(sizeof(T) == (n)) ? 1 : -1]

// YS::CURSOR (0x16c bytes): ctor YS__CURSOR__ctor.
struct YsCursor {
    s32 state;           // 0x00 0 off, 1 choosing (up/down moves cur), 2 confirmed, waiting for the sequence to end (YS__CURSOR__exec)
    s32 cur;             // 0x04 selected choice index, 0 .. msg.field_20 - 1
    s32 field_8;         // 0x08
    s32 x;               // 0x0c (draw position, copied to seq)
    s32 y;               // 0x10 draw y position, copied to seq
    YiSequence seq;           // 0x14 cursor sprite sequence
};
YS_WIN_CHECK(YsCursor, x, 0x0c);
YS_WIN_CHECK(YsCursor, seq, 0x14);
YS_WIN_SIZE(YsCursor, 0x16c);

// YS::TURNPAGE (0x2c8 bytes): ctor YS__TURNPAGE__ctor. mode 1 = arrow sequence, 2 = cursor.
struct YsTurnPage {
    s32 mode;            // 0x00 0 none, 1 arrow sequence, 2 choice cursor
    YiSequence seq;           // 0x04 page arrow sequence (mode 1)
    YsCursor cursor;     // 0x15c choice cursor (mode 2)
};
YS_WIN_CHECK(YsTurnPage, seq, 0x04);
YS_WIN_CHECK(YsTurnPage, cursor, 0x15c);
YS_WIN_SIZE(YsTurnPage, 0x2c8);

// Window tail part (0x15c bytes): ctor ys_window_tail_ctor.
struct YsWinTail {
    u8 on;               // 0x00 nonzero: tail is drawn
    u8 field_1;          // 0x01
    u8 mode;             // 0x02 (alignment, see ys_window_tail_draw)
    u8 pad_0x03;
    YiSequence seq;           // 0x04 tail sprite sequence
};
YS_WIN_SIZE(YsWinTail, 0x15c);

// Tutorial part (0x164 bytes): ctor ys_window_tutorial_part_ctor.
struct YsWinTutorialPart {
    u32 on;              // 0x00 nonzero: part is drawn
    s32 x;               // 0x04 draw x position
    s32 y;               // 0x08 draw y position
    YiSequence seq;           // 0x0c part sprite sequence
};
YS_WIN_SIZE(YsWinTutorialPart, 0x164);

// YS::MESSAGEDRAW as embedded in YS::WINDOW (0x50 bytes).
struct YsMessageDraw {
    u32 flags;           // 0x00 (bit 0 tested before next page)
    u8 pad_0x04[0x0c - 0x04];
    u32 page;         // 0x0c (passed to set_page)
    u8 pad_0x10[0x20 - 0x10];
    s32 field_20;        // 0x20 (> 0 selects turn-page mode 2)
    u8 pad_0x24[0x50 - 0x24];
};
YS_WIN_CHECK(YsMessageDraw, page, 0x0c);
YS_WIN_CHECK(YsMessageDraw, field_20, 0x20);
YS_WIN_SIZE(YsMessageDraw, 0x50);

union YsWord { u32 u; s32 s; f32 f; };

// YS::WINDOW (0x84 bytes): on the priority-sorted list ys_window_list.
struct YsWindow {
    union {              // 0x00
        void* vt;  // vtable pointer
        u32 vt_u;        // stored as a plain word (old Win590::vt, unit_0031f2f8)
    };
    s32 x;               // 0x04 screen x position
    s32 y;               // 0x08 screen y position
    YsMessageDraw msg;   // 0x0c embedded message drawer
    u32 width;           // 0x5c window width in pixels
    u32 height;          // 0x60 window height in pixels
    s32 draw_mode;        // 0x64 (draw mode)
    YsWord field_68;     // 0x68 (1.0f in WINDOW_BALLOON, 0 elsewhere)
    u32* field_6c;       // 0x6c (first word passed to MESSAGEDRAW::draw)
    s32 state;           // 0x70 window state: 0 opening, 1 shown, 4 closing, 7 closed (credits window code)
    s32 field_74;        // 0x74
    s32 priority;        // 0x78 draw priority, list sort key (children draw at priority + 25000)
    YsWindow* next;      // 0x7c next window in ys_window_list
    u32 id;              // 0x80
};
YS_WIN_CHECK(YsWindow, msg, 0x0c);
YS_WIN_CHECK(YsWindow, width, 0x5c);
YS_WIN_CHECK(YsWindow, field_68, 0x68);
YS_WIN_CHECK(YsWindow, state, 0x70);
YS_WIN_CHECK(YsWindow, priority, 0x78);
YS_WIN_CHECK(YsWindow, id, 0x80);
YS_WIN_SIZE(YsWindow, 0x84);

// YS::WINDOW_BASE (0xb6c bytes): ctor YS__WINDOW_BASE__ctor_base / YS__WINDOW_BASE__WINDOW_BASE.
struct YsWindowBase {
    YsWindow win;        // 0x000 YS::WINDOW head
    YiSequence frame;         // 0x084 window frame sequence
    s32 kind;            // 0x1dc (index into the colour table ys_window_kind_colour_table)
    YsTurnPage turnpage; // 0x1e0 page turner / choice cursor
    YsWindow* child;     // 0x4a8 (balloon window opened by open_window)
    YsWinTail tail;      // 0x4ac speech balloon tail
    YiSequence anime[4];      // 0x608 extra animation sequences
    s32 anime_count;     // 0xb68 number of anime[] entries in use, 0..4
};
YS_WIN_CHECK(YsWindowBase, frame, 0x84);
YS_WIN_CHECK(YsWindowBase, kind, 0x1dc);
YS_WIN_CHECK(YsWindowBase, turnpage, 0x1e0);
YS_WIN_CHECK(YsWindowBase, child, 0x4a8);
YS_WIN_CHECK(YsWindowBase, tail, 0x4ac);
YS_WIN_CHECK(YsWindowBase, anime, 0x608);
YS_WIN_CHECK(YsWindowBase, anime_count, 0xb68);
YS_WIN_SIZE(YsWindowBase, 0xb6c);
// Members the window destructors pass by address (old Win590 / WinBaseMembers names in brackets).
typedef char check_yswin_turnpage_seq[(offsetof(YsWindowBase, turnpage.seq) == 0x1e4) ? 1 : -1];        // [m1e4]
typedef char check_yswin_cursor[(offsetof(YsWindowBase, turnpage.cursor) == 0x33c) ? 1 : -1];          // [select]
typedef char check_yswin_cursor_seq[(offsetof(YsWindowBase, turnpage.cursor.seq) == 0x350) ? 1 : -1];  // [m350]
typedef char check_yswin_tail_seq[(offsetof(YsWindowBase, tail.seq) == 0x4b0) ? 1 : -1];               // [m4b0]

// YS::WINDOW_TUTORIAL (0x1230 bytes): ctor YS__WINDOW_TUTORIAL__ctor_base.
struct YsWindowTutorial {
    YsWindowBase base;        // 0x000 YS::WINDOW_BASE head
    YsWinTutorialPart part;   // 0xb6c tutorial picture part
    YiSequence items[4];           // 0xcd0 tutorial item sequences
};
YS_WIN_CHECK(YsWindowTutorial, part, 0xb6c);
YS_WIN_CHECK(YsWindowTutorial, items, 0xcd0);
YS_WIN_SIZE(YsWindowTutorial, 0x1230);
typedef char check_yswin_part_seq[(offsetof(YsWindowTutorial, part.seq) == 0xb78) ? 1 : -1];          // [Win398Inner::mb78]

// YS::WINDOW_OBJ2D (0x1c bytes): ctor func_001ac790 / C1; drawn at the window's priority + 25000.
struct YsWindowObj2d {
    union {              // 0x00
        void* vt;  // vtable pointer
        u32 vt_u;        // old WinObj2d::vt
    };
    u8 pad_0x04[0x0c - 0x04];
    u32 field_c;         // 0x0c
    u8 pad_0x10[0x18 - 0x10];
    union {              // 0x18
        YsWindow* window;  // owning window
        u32 child;       // old WinObj2d::child (read as a word in unit_0031f2f8)
    };
};
YS_WIN_CHECK(YsWindowObj2d, field_c, 0x0c);
YS_WIN_CHECK(YsWindowObj2d, window, 0x18);
YS_WIN_SIZE(YsWindowObj2d, 0x1c);

