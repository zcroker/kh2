#pragma once
// Field layouts for the dk info panels in unit_0014ecb8.cpp (INFO_BASE, TIMER, COUNTER,
// INFORMATION_WINDOW, MISSION_GAUGE, GET_MUNNY / NEXT_EXP, LEVEL_UP).
// Only offsets seen in that file are named; names say how the code uses a field.

#include "../common/types.h"
#include <stddef.h>

// YI::SEQUENCE body (0x158 bytes, the stride of sequence arrays).
struct DkSequenceLayout {
    u8 pad_0[0x10];
    u32 flags;              // 0x10, bit 1 cleared by dk::GAUGE_ONE::draw before YI__SPRITE__SetDrawZ
    u8 pad_14[0xa4];
    u32 flags_b8;           // 0xb8, bit 3 set by the HEFT / HECO setup on the score sprite
    u8 pad_bc[0x8c];
    s32 pos_x;              // 0x148, set before YI__SEQUENCE__Draw
    s32 pos_y;              // 0x14c
    u8 pad_150[0x8];
};
typedef char check_DkSequenceLayout_size[(sizeof(DkSequenceLayout) == 0x158) ? 1 : -1];
typedef char check_DkSequenceLayout_flags[(offsetof(DkSequenceLayout, flags) == 0x10) ? 1 : -1];
typedef char check_DkSequenceLayout_flags_b8[(offsetof(DkSequenceLayout, flags_b8) == 0xb8) ? 1 : -1];
typedef char check_DkSequenceLayout_pos_x[(offsetof(DkSequenceLayout, pos_x) == 0x148) ? 1 : -1];

// dk::Sprite body (0x198 bytes, the stride of sprite arrays).
struct DkSpriteLayout {
    u8 pad_0[0xc];
    s32 field_c;            // 0xc, zeroed by the constructors
    u8 pad_10[0x8];
    DkSequenceLayout seq;   // 0x18
    s32 pos_x;              // 0x170 (dk::Sprite::setPos)
    s32 pos_y;              // 0x174
    s32 field_178;          // 0x178 (dk::Exp::create stores a centring offset here)
    u8 pad_17c[0x8];
    s32 anim;               // 0x184, the animation set with func_00138c10
    s32 field_188;          // 0x188
    u32 parent;             // 0x18c, another sprite this one follows (0 = none)
    u32 field_190;          // 0x190
    u8 field_194;           // 0x194
    u8 field_195;           // 0x195
    u8 pad_196[2];
};
typedef char check_DkSpriteLayout_size[(sizeof(DkSpriteLayout) == 0x198) ? 1 : -1];
typedef char check_DkSpriteLayout_field_c[(offsetof(DkSpriteLayout, field_c) == 0xc) ? 1 : -1];
typedef char check_DkSpriteLayout_field_178[(offsetof(DkSpriteLayout, field_178) == 0x178) ? 1 : -1];
typedef char check_DkSpriteLayout_anim[(offsetof(DkSpriteLayout, anim) == 0x184) ? 1 : -1];
typedef char check_DkSpriteLayout_field_195[(offsetof(DkSpriteLayout, field_195) == 0x195) ? 1 : -1];
typedef char check_DkSpriteLayout_pos_x[(offsetof(DkSpriteLayout, pos_x) == 0x170) ? 1 : -1];
typedef char check_DkSpriteLayout_field_188[(offsetof(DkSpriteLayout, field_188) == 0x188) ? 1 : -1];
typedef char check_DkSpriteLayout_parent[(offsetof(DkSpriteLayout, parent) == 0x18c) ? 1 : -1];

// A sprite with extra fields after the dk::Sprite body (LEVEL_UP, the INFORMATION_WINDOW sprite).
struct DkSpriteExLayout {
    DkSpriteLayout sprite;  // 0x0
    u32 field_198;          // 0x198
    s32 field_19c;          // 0x19c
    s32 field_1a0;          // 0x1a0
    u32 flags;              // 0x1a4, low 24 bits; the top byte comes from the sequence
    u32 field_1a8;          // 0x1a8
    u32 field_1ac;          // 0x1ac
    s32 field_1b0;          // 0x1b0
    u32 field_1b4;          // 0x1b4
    u32 field_1b8;          // 0x1b8
    u32 field_1bc;          // 0x1bc
    u32 field_1c0;          // 0x1c0
};
typedef char check_DkSpriteExLayout_field_198[(offsetof(DkSpriteExLayout, field_198) == 0x198) ? 1 : -1];
typedef char check_DkSpriteExLayout_field_1b0[(offsetof(DkSpriteExLayout, field_1b0) == 0x1b0) ? 1 : -1];
typedef char check_DkSpriteExLayout_flags[(offsetof(DkSpriteExLayout, flags) == 0x1a4) ? 1 : -1];
typedef char check_DkSpriteExLayout_field_1b4[(offsetof(DkSpriteExLayout, field_1b4) == 0x1b4) ? 1 : -1];
typedef char check_DkSpriteExLayout_field_1c0[(offsetof(DkSpriteExLayout, field_1c0) == 0x1c0) ? 1 : -1];

// dk::INFO_BASE head, shared by all info panels.
struct DkInfoBaseLayout {
    void* vtbl;             // 0x0
    u8 pad_4[0x8];
    s32 field_c;            // 0xc, zeroed by the constructors
    u8 pad_10[0x8];
    s32 table_row;          // 0x18, row in the D_0034a458 height table
    s32 table_col;          // 0x1c, column in that table
    s32 pos_x;              // 0x20
    s32 pos_y;              // 0x24, sum of the table rows above
    f32 field_28;           // 0x28
    f32 field_2c;           // 0x2c
};
typedef char check_DkInfoBaseLayout_field_c[(offsetof(DkInfoBaseLayout, field_c) == 0xc) ? 1 : -1];
typedef char check_DkInfoBaseLayout_table_row[(offsetof(DkInfoBaseLayout, table_row) == 0x18) ? 1 : -1];
typedef char check_DkInfoBaseLayout_pos_y[(offsetof(DkInfoBaseLayout, pos_y) == 0x24) ? 1 : -1];
typedef char check_DkInfoBaseLayout_size[(sizeof(DkInfoBaseLayout) == 0x30) ? 1 : -1];

// dk::TIMER (0x19b0 bytes).
struct DkTimerLayout {
    DkInfoBaseLayout base;  // 0x0
    u8 pad_30[0x1c0];
    DkSpriteLayout digits[10]; // 0x1f0
    u8 pad_11e0[0x7c0];
    s32 field_19a0;         // 0x19a0
    s32 field_19a4;         // 0x19a4
    u32 closing;            // 0x19a8, set by close
    u8 pad_19ac[0x4];
};
typedef char check_DkTimerLayout_digits[(offsetof(DkTimerLayout, digits) == 0x1f0) ? 1 : -1];
typedef char check_DkTimerLayout_field_19a0[(offsetof(DkTimerLayout, field_19a0) == 0x19a0) ? 1 : -1];
typedef char check_DkTimerLayout_closing[(offsetof(DkTimerLayout, closing) == 0x19a8) ? 1 : -1];
typedef char check_DkTimerLayout_size[(sizeof(DkTimerLayout) == 0x19b0) ? 1 : -1];

// dk::COUNTER.
struct DkCounterLayout {
    DkInfoBaseLayout base;  // 0x0
    u8 pad_30[0x318];
    DkSpriteLayout frame;   // 0x348
    DkSpriteLayout alert;   // 0x4e0
    DkSpriteLayout digits_a[5]; // 0x678
    DkSpriteLayout digits_b[5]; // 0xe70
    u8 pad_1668[0x198];
    u32* src_a;             // 0x1800, value source
    u32 cur_a;              // 0x1804
    u32 prev_a;             // 0x1808
    u32* src_b;             // 0x180c
    u32 cur_b;              // 0x1810
    u32 prev_b;             // 0x1814
    s32 digit_count;        // 0x1818
    s32 mode;               // 0x181c
    s32 closing;            // 0x1820, set by close
};
typedef char check_DkCounterLayout_frame[(offsetof(DkCounterLayout, frame) == 0x348) ? 1 : -1];
typedef char check_DkCounterLayout_digits_b[(offsetof(DkCounterLayout, digits_b) == 0xe70) ? 1 : -1];
typedef char check_DkCounterLayout_src_a[(offsetof(DkCounterLayout, src_a) == 0x1800) ? 1 : -1];
typedef char check_DkCounterLayout_closing[(offsetof(DkCounterLayout, closing) == 0x1820) ? 1 : -1];

// dk::INFORMATION_WINDOW (0x3e0 bytes; the cursor's first word is its vtable).
struct DkInfoWindowLayout {
    DkInfoBaseLayout base;  // 0x0
    DkSpriteExLayout window; // 0x30
    u8 pad_1f4[0x3c];
    DkSpriteLayout cursor;  // 0x230
    s32 field_3c8;          // 0x3c8
    u32 flags;              // 0x3cc
    f32 wait;               // 0x3d0, counts down by dk_vsync_frame_time
    u8 pad_3d4[0xc];
};
typedef char check_DkInfoWindowLayout_size[(sizeof(DkInfoWindowLayout) == 0x3e0) ? 1 : -1];
typedef char check_DkInfoWindowLayout_cursor[(offsetof(DkInfoWindowLayout, cursor) == 0x230) ? 1 : -1];
typedef char check_DkInfoWindowLayout_flags[(offsetof(DkInfoWindowLayout, flags) == 0x3cc) ? 1 : -1];
typedef char check_DkInfoWindowLayout_wait[(offsetof(DkInfoWindowLayout, wait) == 0x3d0) ? 1 : -1];

// dk::MISSION_GAUGE.
struct DkMissionGaugeLayout {
    DkInfoBaseLayout base;  // 0x0
    u8 pad_30[0x318];
    DkSpriteLayout frame;   // 0x348
    u8 pad_4e0[0x4c8];
    DkSpriteLayout alert;   // 0x9a8
    f32 max_value;          // 0xb40, divisor of the gauge ratio
    f32* src;               // 0xb44, value source
    f32 cur;                // 0xb48
    f32 prev;               // 0xb4c
    s32 closing;            // 0xb50, set by close
};
typedef char check_DkMissionGaugeLayout_alert[(offsetof(DkMissionGaugeLayout, alert) == 0x9a8) ? 1 : -1];
typedef char check_DkMissionGaugeLayout_max_value[(offsetof(DkMissionGaugeLayout, max_value) == 0xb40) ? 1 : -1];
typedef char check_DkMissionGaugeLayout_closing[(offsetof(DkMissionGaugeLayout, closing) == 0xb50) ? 1 : -1];

// dk::GET_MUNNY and dk::NEXT_EXP (a sprite plus up to 7 number digits).
struct DkInfoNumberLayout {
    DkInfoBaseLayout base;  // 0x0
    DkSpriteLayout sprite;  // 0x30
    DkSequenceLayout digits[7]; // 0x1c8
    s32 digit_x[7];         // 0xb30, running x offset of each digit
    u32 value;              // 0xb4c
    s32 digit_count;        // 0xb50
};
typedef char check_DkInfoNumberLayout_digits[(offsetof(DkInfoNumberLayout, digits) == 0x1c8) ? 1 : -1];
typedef char check_DkInfoNumberLayout_digit_x[(offsetof(DkInfoNumberLayout, digit_x) == 0xb30) ? 1 : -1];
typedef char check_DkInfoNumberLayout_digit_count[(offsetof(DkInfoNumberLayout, digit_count) == 0xb50) ? 1 : -1];
