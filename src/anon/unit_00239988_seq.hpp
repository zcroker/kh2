#pragma once
// Layout of a YI::SEQUENCE object (animated 2D sprite track) as used by
// src/anon/unit_00239988.cpp. Names only where the use is clear in that file.
#include "../common/types.h"
#include <stddef.h>

// One key of a sequence track (0x90 bytes).
struct SeqKey {
    u32 flags;          // 0x00
    u32 image;          // 0x04 sprite number passed to GetScrollMode
    s32 start;          // 0x08
    s32 end;            // 0x0c
    u8 pad_0x10[0x84 - 0x10];
    u32 field_84;       // 0x84
    u8 pad_0x88[0x90 - 0x88];
};

// One numbered sequence: a run of keys plus extra words (0x24 bytes).
struct SeqRange {
    u16 first;          // 0x00 first key index
    u16 count;          // 0x02 number of keys
    u16 loops;          // 0x04 copied to SeqObj::loops_left
    u16 field_6;        // 0x06
    u32 loop_start;     // 0x08 copied to SeqObj::loop_start
    s32 field_c;        // 0x0c
    u32 field_10;       // 0x10
    u32 field_14;       // 0x14
    u32 field_18;       // 0x18
    u32 field_1c;       // 0x1c
    u32 field_20;       // 0x20
};

// Bits of SeqObj::flags (0xb8).
struct SeqFlagBits {
    u32 rotated : 1;    // set when any rotation is non-zero
    u32 scaled : 1;     // set when the scale is not (1, 1, 1)
    u32 colored : 1;    // set when the color is not (1, 1, 1, 1)
    u32 b3 : 1;
    u32 b4 : 1;
    u32 b5 : 1;
    u32 b6 : 1;
    u32 b7 : 1;
    u32 b8 : 1;
    u32 b9 : 1;
    u32 b10 : 1;
    u32 rest : 21;
};

struct SeqObj;
typedef void (*SeqEndCb)(SeqObj*);

struct SeqObj {
    u8 pad_0x0[0x10];
    u32 field_10;           // 0x10
    u8 pad_0x14[0x44 - 0x14];
    f32 speed;              // 0x44 multiplies the frame step
    u8 pad_0x48[0xb0 - 0x48];
    SeqKey* keys;           // 0xb0 all keys
    SeqRange* ranges;       // 0xb4 numbered sequences
    union {
        u32 w;
        SeqFlagBits b;
    } flags;                // 0xb8
    u8 calced;              // 0xbc set by Calc after scanning the keys
    u8 pad_0xbd[3];
    s32 cur_number;         // 0xc0
    SeqKey* cur_keys;       // 0xc4
    s32 cur_key_count;      // 0xc8
    f32 frame;              // 0xcc whole-frame copy of time
    u32 color_rgba;         // 0xd0 color as 0..128 bytes
    u8 active_valid;        // 0xd4 UpdateActive results are current
    u8 pad_0xd5[3];
    f32 active_scale_x;     // 0xd8
    f32 active_scale_y;     // 0xdc
    u32 active_rgba;        // 0xe0
    s32 active_x;           // 0xe4
    s32 active_y;           // 0xe8
    SeqEndCb end_cb;        // 0xec called when the loops run out
    u32 field_f0;           // 0xf0
    s32 key_total;          // 0xf4
    s32 range_total;        // 0xf8
    s32 play_mode;          // 0xfc 0 stop, 1 start, 2 play, 3 end
    f32 elapsed;            // 0x100
    f32 time;               // 0x104
    f32 end_time;           // 0x108
    s32 loop_count;         // 0x10c
    s32 field_110;          // 0x110
    s32 number;             // 0x114 current sequence number
    f32 color[4];           // 0x118 r, g, b, a
    f32 rot[3];             // 0x128 x, y, z
    f32 scale[3];           // 0x134 x, y, z
    s32 loops_left;         // 0x140
    s32 loop_start;         // 0x144
    s32 field_148;          // 0x148
    s32 field_14c;          // 0x14c
};

typedef char check_SeqKey_size[(sizeof(SeqKey) == 0x90) ? 1 : -1];
typedef char check_SeqRange_size[(sizeof(SeqRange) == 0x24) ? 1 : -1];
typedef char check_SeqKey_84[(offsetof(SeqKey, field_84) == 0x84) ? 1 : -1];
typedef char check_SeqObj_speed[(offsetof(SeqObj, speed) == 0x44) ? 1 : -1];
typedef char check_SeqObj_keys[(offsetof(SeqObj, keys) == 0xb0) ? 1 : -1];
typedef char check_SeqObj_flags[(offsetof(SeqObj, flags) == 0xb8) ? 1 : -1];
typedef char check_SeqObj_calced[(offsetof(SeqObj, calced) == 0xbc) ? 1 : -1];
typedef char check_SeqObj_active[(offsetof(SeqObj, active_valid) == 0xd4) ? 1 : -1];
typedef char check_SeqObj_end_cb[(offsetof(SeqObj, end_cb) == 0xec) ? 1 : -1];
typedef char check_SeqObj_play_mode[(offsetof(SeqObj, play_mode) == 0xfc) ? 1 : -1];
typedef char check_SeqObj_number[(offsetof(SeqObj, number) == 0x114) ? 1 : -1];
typedef char check_SeqObj_color[(offsetof(SeqObj, color) == 0x118) ? 1 : -1];
typedef char check_SeqObj_scale[(offsetof(SeqObj, scale) == 0x134) ? 1 : -1];
typedef char check_SeqObj_14c[(offsetof(SeqObj, field_14c) == 0x14c) ? 1 : -1];
typedef char check_SeqObj_size[(sizeof(SeqObj) == 0x150) ? 1 : -1];
