// Structs for src/anon/unit_001abb28.cpp (YS windows and their parts).
#ifndef UNIT_001ABB28_STRUCTS_HPP
#define UNIT_001ABB28_STRUCTS_HPP
#include "../common/types.h"
#include <stddef.h>

#define U1ABB_CHECK(T, f, off) typedef char check_u1abb_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]
#define U1ABB_SIZE(T, n) typedef char check_u1abb_##T##_size[(sizeof(T) == (n)) ? 1 : -1]

// YI::SEQUENCE as embedded in the windows (0x158 bytes); x/y are its draw position.
struct YiSeq {
    void* vt;            // 0x00
    u8 pad_0x04[0x114 - 0x04];
    u32 field_114;       // 0x114 (current number, see ys_window_tail_next_frame)
    u8 pad_0x118[0x148 - 0x118];
    s32 x;               // 0x148
    s32 y;               // 0x14c
    u8 pad_0x150[0x158 - 0x150];
};
U1ABB_CHECK(YiSeq, field_114, 0x114);
U1ABB_CHECK(YiSeq, x, 0x148);
U1ABB_CHECK(YiSeq, y, 0x14c);
U1ABB_SIZE(YiSeq, 0x158);

// YS::CURSOR (0x16c bytes): ctor YS__CURSOR__ctor.
struct YsCursor {
    s32 state;           // 0x00
    s32 cur;             // 0x04
    s32 field_8;         // 0x08
    s32 x;               // 0x0c (draw position, copied to seq)
    s32 y;               // 0x10
    YiSeq seq;           // 0x14
};
U1ABB_CHECK(YsCursor, x, 0x0c);
U1ABB_CHECK(YsCursor, seq, 0x14);
U1ABB_SIZE(YsCursor, 0x16c);

// YS::TURNPAGE (0x2c8 bytes): ctor YS__TURNPAGE__ctor. mode 1 = arrow sequence, 2 = cursor.
struct YsTurnPage {
    s32 mode;            // 0x00
    YiSeq seq;           // 0x04
    YsCursor cursor;     // 0x15c
};
U1ABB_CHECK(YsTurnPage, seq, 0x04);
U1ABB_CHECK(YsTurnPage, cursor, 0x15c);
U1ABB_SIZE(YsTurnPage, 0x2c8);

// Window tail part (0x15c bytes): ctor ys_window_tail_ctor.
struct YsWinTail {
    u8 on;               // 0x00
    u8 field_1;          // 0x01
    u8 mode;             // 0x02 (alignment, see ys_window_tail_draw)
    u8 pad_0x03;
    YiSeq seq;           // 0x04
};
U1ABB_SIZE(YsWinTail, 0x15c);

// Tutorial part (0x164 bytes): ctor YS__WINDOW_TUTORIAL__WINDOW_TUTORIAL.
struct YsWinTutorialPart {
    u32 on;              // 0x00
    s32 x;               // 0x04
    s32 y;               // 0x08
    YiSeq seq;           // 0x0c
};
U1ABB_SIZE(YsWinTutorialPart, 0x164);

// YS::MESSAGEDRAW as embedded in YS::WINDOW (0x50 bytes).
struct YsMessageDraw {
    u32 flags;           // 0x00 (bit 0 tested before next page)
    u8 pad_0x04[0x0c - 0x04];
    u32 field_c;         // 0x0c (passed to set_page)
    u8 pad_0x10[0x20 - 0x10];
    s32 field_20;        // 0x20 (> 0 selects turn-page mode 2)
    u8 pad_0x24[0x50 - 0x24];
};
U1ABB_CHECK(YsMessageDraw, field_c, 0x0c);
U1ABB_CHECK(YsMessageDraw, field_20, 0x20);
U1ABB_SIZE(YsMessageDraw, 0x50);

union YsWord { u32 u; s32 s; f32 f; };

// YS::WINDOW (0x84 bytes): on the priority-sorted list D_01c6ced0.
struct YsWindow {
    void* vt;            // 0x00
    s32 x;               // 0x04
    s32 y;               // 0x08
    YsMessageDraw msg;   // 0x0c
    u32 width;           // 0x5c
    u32 height;          // 0x60
    s32 field_64;        // 0x64 (draw mode)
    YsWord field_68;     // 0x68 (1.0f in WINDOW_BALLOON, 0 elsewhere)
    u32* field_6c;       // 0x6c (first word passed to MESSAGEDRAW::draw)
    s32 state;           // 0x70
    s32 field_74;        // 0x74
    s32 priority;        // 0x78
    YsWindow* next;      // 0x7c
    u32 id;              // 0x80
};
U1ABB_CHECK(YsWindow, msg, 0x0c);
U1ABB_CHECK(YsWindow, width, 0x5c);
U1ABB_CHECK(YsWindow, field_68, 0x68);
U1ABB_CHECK(YsWindow, state, 0x70);
U1ABB_CHECK(YsWindow, priority, 0x78);
U1ABB_CHECK(YsWindow, id, 0x80);
U1ABB_SIZE(YsWindow, 0x84);

// YS::WINDOW_BASE (0xb6c bytes): ctor YS__WINDOW_BASE__ctor_base / YS__WINDOW_BASE__WINDOW_BASE.
struct YsWindowBase {
    YsWindow win;        // 0x000
    YiSeq frame;         // 0x084
    s32 kind;            // 0x1dc (index into the colour table D_00350a38)
    YsTurnPage turnpage; // 0x1e0
    YsWindow* child;     // 0x4a8 (balloon window opened by open_window)
    YsWinTail tail;      // 0x4ac
    YiSeq anime[4];      // 0x608
    s32 anime_count;     // 0xb68
};
U1ABB_CHECK(YsWindowBase, frame, 0x84);
U1ABB_CHECK(YsWindowBase, kind, 0x1dc);
U1ABB_CHECK(YsWindowBase, turnpage, 0x1e0);
U1ABB_CHECK(YsWindowBase, child, 0x4a8);
U1ABB_CHECK(YsWindowBase, tail, 0x4ac);
U1ABB_CHECK(YsWindowBase, anime, 0x608);
U1ABB_CHECK(YsWindowBase, anime_count, 0xb68);
U1ABB_SIZE(YsWindowBase, 0xb6c);

// YS::WINDOW_TUTORIAL (0x1230 bytes): ctor YS__WINDOW_TUTORIAL__ctor_base.
struct YsWindowTutorial {
    YsWindowBase base;        // 0x000
    YsWinTutorialPart part;   // 0xb6c
    YiSeq items[4];           // 0xcd0
};
U1ABB_CHECK(YsWindowTutorial, part, 0xb6c);
U1ABB_CHECK(YsWindowTutorial, items, 0xcd0);
U1ABB_SIZE(YsWindowTutorial, 0x1230);

// YS::WINDOW_OBJ2D (0x1c bytes): ctor func_001ac790 / C1; drawn at the window's priority + 25000.
struct YsWindowObj2d {
    void* vt;            // 0x00
    u8 pad_0x04[0x0c - 0x04];
    u32 field_c;         // 0x0c
    u8 pad_0x10[0x18 - 0x10];
    YsWindow* window;    // 0x18
};
U1ABB_CHECK(YsWindowObj2d, field_c, 0x0c);
U1ABB_CHECK(YsWindowObj2d, window, 0x18);
U1ABB_SIZE(YsWindowObj2d, 0x1c);

// Pad state passed to YS::TURNPAGE::exec / YS::CURSOR::exec.
struct YsPadState {
    u64 field_0;         // 0x00
    u64 trig;            // 0x08 (newly pressed buttons)
};
U1ABB_CHECK(YsPadState, trig, 0x08);

#endif
