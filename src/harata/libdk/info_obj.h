/*
 * System overview: the HUD info panels, field layout only.
 * What it models: dk::INFO_BASE (0x30: table row and column, screen position) and the panels on
 * it: dk::COUNTER, dk::TIMER, dk::INFORMATION_WINDOW, dk::GET_MUNNY / dk::NEXT_EXP and
 * dk::MISSION_GAUGE; plus the extended sprite layout they draw with.
 * Connections: mission panels are driven from YS::MISSION (yasui/libys/mission_obj.h).
 */
#pragma once
// dk info panels: the one shared definition of dk::INFO_BASE (0x30) and of the panels built on it:
// dk::COUNTER (0x1824), dk::TIMER (0x19b0), dk::INFORMATION_WINDOW (0x3e0), dk::GET_MUNNY /
// dk::NEXT_EXP (0xb54) and dk::MISSION_GAUGE (0xb54). Sizes are the *Layout sizes (they cover the
// last field read by the panel code); the constructor/destructor views stopped earlier.
// Replaces the views DkInfoBaseLayout, DkCounterLayout, DkTimerLayout, DkInfoWindowLayout,
// DkInfoNumberLayout, DkMissionGaugeLayout (unit_0014ecb8_structs.hpp) and DkPanelBase0, DkPanelHead,
// DkCounter, DkTimer, DkInfoWindow, DkNumberPanel, DkMissionGauge (unit_0031b9e0_structs.hpp).
#include "../../common/types.h"
#include <stddef.h>
#include "../../ishi/sequence_obj.h"
#include "sprite_obj.h"

#define DK_INFO_CHECK(T, f, off) typedef char check_dkinfo_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]
#define DK_INFO_SIZE(T, n) typedef char check_dkinfo_##T##_size[(sizeof(T) == (n)) ? 1 : -1]

// A sprite with extra fields after the dk::Sprite body (LEVEL_UP, the INFORMATION_WINDOW sprite).
struct DkSpriteExLayout {
    DkSprite sprite;        // 0x0 dk::Sprite body
    u32 field_198;          // 0x198
    s32 field_19c;          // 0x19c
    s32 field_1a0;          // 0x1a0
    u32 flags;              // 0x1a4, low 24 bits; the top byte comes from the sequence
    u32 font_size;          // 0x1a8 font size passed to YS__MESSAGEDRAW
    u32 field_1ac;          // 0x1ac
    s32 field_1b0;          // 0x1b0
    u32 main_msg;          // 0x1b4 message id of the main text
    u32 sub_msg;          // 0x1b8 message id of the second text line
    u32 summon_pic;          // 0x1bc summon picture number (formatted into a file name)
    u32 has_summon_pic;          // 0x1c0 nonzero: draw the summon picture
};
DK_INFO_CHECK(DkSpriteExLayout, field_198, 0x198);
DK_INFO_CHECK(DkSpriteExLayout, flags, 0x1a4);
DK_INFO_CHECK(DkSpriteExLayout, field_1b0, 0x1b0);
DK_INFO_CHECK(DkSpriteExLayout, main_msg, 0x1b4);
DK_INFO_CHECK(DkSpriteExLayout, has_summon_pic, 0x1c0);

// dk::INFO_BASE head, shared by all info panels (old DkInfoBaseLayout, DkPanelBase0).
struct DkInfoBase {
    union {                 // 0x0
        void* vtbl;  // vtable pointer
        u32 vt;             // stored as a plain word by the constructors/destructors (old DkPanelBase0::vt)
    };
    u8 pad_4[0x8];
    s32 field_c;            // 0xc, zeroed by the constructors
    u8 pad_10[0x8];
    s32 table_row;          // 0x18, row in the dk_info_obj_height_table height table
    s32 table_col;          // 0x1c, column in that table
    s32 pos_x;              // 0x20 screen x position
    s32 pos_y;              // 0x24, sum of the table rows above
    f32 field_28;           // 0x28
    f32 field_2c;           // 0x2c
};
DK_INFO_CHECK(DkInfoBase, field_c, 0xc);
DK_INFO_CHECK(DkInfoBase, table_row, 0x18);
DK_INFO_CHECK(DkInfoBase, pos_y, 0x24);
DK_INFO_SIZE(DkInfoBase, 0x30);

// Second base at 0x30 of COUNTER / TIMER / MISSION_GAUGE (vtable dk_sprite_image_vtable).
struct DkPanelBase30 {
    u32 vt;                 // 0x00 vtable word (dk_sprite_image_vtable)
    u8 pad_4[8];
    u32 field_c;            // 0x0c
    u8 pad_10[0x10];
};
DK_INFO_SIZE(DkPanelBase30, 0x20);

// dk::TIMER (0x19b0 bytes).
struct DkTimer {
    DkInfoBase base;        // 0x0000 dk::INFO_BASE head
    DkPanelBase30 base30;   // 0x0030 second base (sprite image)
    u8 image[0x1a0];     // 0x0050 built by func_002361a0
    DkSprite digits[10];    // 0x01f0 (old DkTimer::sprites_a)
    DkSprite sprites_b[4];  // 0x11e0 four extra sprites
    YiSequence seq_1840;    // 0x1840 sequence (YiSequence) for the panel animation
    u32 field_1998;         // 0x1998
    u8 pad_199c[0x4];
    s32 self_delete;         // 0x19a0 -1 = do not delete itself on close; else calls vtable slot 4 on close
    s32 field_19a4;         // 0x19a4
    u32 closing;            // 0x19a8, set by close
    u8 pad_19ac[0x4];
};
DK_INFO_CHECK(DkTimer, base30, 0x30);
DK_INFO_CHECK(DkTimer, digits, 0x1f0);
DK_INFO_CHECK(DkTimer, sprites_b, 0x11e0);
DK_INFO_CHECK(DkTimer, seq_1840, 0x1840);
DK_INFO_CHECK(DkTimer, field_1998, 0x1998);
DK_INFO_CHECK(DkTimer, self_delete, 0x19a0);
DK_INFO_CHECK(DkTimer, closing, 0x19a8);
DK_INFO_SIZE(DkTimer, 0x19b0);

// dk::COUNTER (0x1824 bytes). sprites[0] is the frame, [1] the alert, [2..6] and [7..11] the two
// digit rows (old DkCounterLayout frame, alert, digits_a, digits_b).
struct DkCounter {
    DkInfoBase base;        // 0x000 dk::INFO_BASE head
    DkPanelBase30 base30;   // 0x030 second base (sprite image)
    u8 image[0x1a0];     // 0x050 built by func_002361a0
    YiSequence seq_1f0;     // 0x1f0 sequence (YiSequence) for the panel animation
    DkSprite sprites[13];   // 0x348 frame, alert and two digit rows (see above)
    u32* src_a;             // 0x1800, value source
    u32 cur_a;              // 0x1804 current value of the first row, read from src_a
    u32 prev_a;             // 0x1808 value of the first row last drawn (redraw when it changes)
    u32* src_b;             // 0x180c value source of the second row
    u32 cur_b;              // 0x1810 current value of the second row, read from src_b
    u32 prev_b;             // 0x1814 value of the second row last drawn
    s32 digit_count;        // 0x1818 number of digits drawn per row
    s32 mode;               // 0x181c display mode; 1 = second row shown
    s32 closing;            // 0x1820, set by close
};
DK_INFO_CHECK(DkCounter, seq_1f0, 0x1f0);
DK_INFO_CHECK(DkCounter, sprites, 0x348);
DK_INFO_CHECK(DkCounter, src_a, 0x1800);
DK_INFO_CHECK(DkCounter, closing, 0x1820);
DK_INFO_SIZE(DkCounter, 0x1824);

// dk::INFORMATION_WINDOW (0x3e0 bytes).
struct DkInfoWindow {
    DkInfoBase base;        // 0x0 dk::INFO_BASE head
    DkSpriteExLayout window; // 0x30 (old DkInfoWindow::obj_30, torn down with dk__Obj2D__dtor_base)
    u8 pad_1f4[0x3c];
    DkSprite cursor;        // 0x230 (old DkInfoWindow::sprite_230)
    s32 scroll_end;          // 0x3c8 scroll limit of the text (scrolling stops below it)
    u32 flags;              // 0x3cc window state bits
    f32 wait;               // 0x3d0, counts down by dk_vsync_frame_time
    u8 pad_3d4[0xc];
};
DK_INFO_CHECK(DkInfoWindow, window, 0x30);
DK_INFO_CHECK(DkInfoWindow, cursor, 0x230);
DK_INFO_CHECK(DkInfoWindow, scroll_end, 0x3c8);
DK_INFO_CHECK(DkInfoWindow, wait, 0x3d0);
DK_INFO_SIZE(DkInfoWindow, 0x3e0);

// dk::MISSION_GAUGE (0xb54 bytes). sprites[0] is the frame, sprites[4] the alert.
struct DkMissionGauge {
    DkInfoBase base;        // 0x000 dk::INFO_BASE head
    DkPanelBase30 base30;   // 0x030 second base (sprite image)
    u8 image[0x1a0];     // 0x050 built by func_002361a0
    YiSequence seq_1f0;     // 0x1f0 sequence (YiSequence) for the panel animation
    DkSprite sprites[5];    // 0x348 frame [0], alert [4] and gauge parts
    f32 max_value;          // 0xb40, divisor of the gauge ratio
    f32* src;               // 0xb44, value source
    f32 cur;                // 0xb48 current value, read from src
    f32 prev;               // 0xb4c value last drawn (redraw when it changes)
    s32 closing;            // 0xb50, set by close
};
DK_INFO_CHECK(DkMissionGauge, sprites, 0x348);
DK_INFO_CHECK(DkMissionGauge, max_value, 0xb40);
DK_INFO_CHECK(DkMissionGauge, closing, 0xb50);
DK_INFO_SIZE(DkMissionGauge, 0xb54);

// dk::GET_MUNNY / dk::NEXT_EXP (0xb54 bytes).
struct DkInfoNumber {
    DkInfoBase base;        // 0x000 dk::INFO_BASE head
    DkSprite sprite;        // 0x030 panel sprite
    YiSequence seqs[7];     // 0x1c8 digits
    s32 digit_x[7];         // 0xb30, running x offset of each digit
    u32 value;              // 0xb4c number shown (munny or EXP)
    s32 digit_count;        // 0xb50 number of digits drawn
};
DK_INFO_CHECK(DkInfoNumber, sprite, 0x30);
DK_INFO_CHECK(DkInfoNumber, seqs, 0x1c8);
DK_INFO_CHECK(DkInfoNumber, digit_x, 0xb30);
DK_INFO_CHECK(DkInfoNumber, digit_count, 0xb50);
DK_INFO_SIZE(DkInfoNumber, 0xb54);
