/*
 * System overview (header): Struct views used by unit_001a9130 (YS::OBJDATA, BAR files,
 *   YS::MESSAGEDRAW, YS::FONT packets). Only the fields this unit touches are named; the rest is
 *   padding.
 * Used by: src/anon/unit_001a9130.cpp.
 * Types: U1a9BarHdr, U1a9BarEntry, U1a9Model, U1a9ObjData, U1a9Ftst, U1a9Font, U1a9FontPacket,
 *   U1a9Measure, U1a9MessageDraw.
 */
#pragma once
// Struct views used by unit_001a9130 (YS::OBJDATA, BAR files, YS::MESSAGEDRAW, YS::FONT packets).
// Only the fields this unit touches are named; the rest is padding.

#include "../common/types.h"
#include <stddef.h>

#define U1A9_CHECK(T, f, off) typedef char check_u1a9_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// BAR file header.
struct U1a9BarHdr {
    u32 magic;               // 0x00 BAR file magic
    s32 count;               // 0x04 number of entries
    u32 field_8;             // 0x08
    u32 flags;               // 0x0c bit 0 and bit 1 tested (get_flag_bit0, func_001a9798)
};
U1A9_CHECK(U1a9BarHdr, flags, 0xc);

// BAR entry returned by bar_find_nth.
struct U1a9BarEntry {
    u32 field_0;             // 0x00
    u32 field_4;             // 0x04
    u32 data;                // 0x08 entry data
    u32 field_c;             // 0x0c
};
U1A9_CHECK(U1a9BarEntry, data, 0x8);

// Model data behind U1a9ObjData::model.
struct U1a9Model {
    u8 pad_0x00[0x4c];
    u16 model_id;            // 0x4c model id (switch in start_model_effect)
};
U1A9_CHECK(U1a9Model, model_id, 0x4c);

// YS::OBJDATA (fields seen in this unit).
struct U1a9ObjData {
    u32 field_0;             // 0x00
    u32 field_4;             // 0x04
    U1a9Model* model;        // 0x08 model data
    u32 bar_c;               // 0x0c BAR file (bar_find_nth)
    u32 field_10;            // 0x10
    u32 bar_14;              // 0x14 BAR file (get_kna)
};
U1A9_CHECK(U1a9ObjData, model, 0x8);
U1A9_CHECK(U1a9ObjData, bar_c, 0xc);
U1A9_CHECK(U1a9ObjData, bar_14, 0x14);

// Table behind sys_ftst[0]: a count, then 80-byte records searched with bsearch.
struct U1a9Ftst {
    u32 field_0;             // 0x00
    u32 count;               // 0x04 number of 80-byte records (bsearch length)
    u8 entries[1][80];       // 0x08 80-byte records sorted by key
};
U1A9_CHECK(U1a9Ftst, count, 0x4);
U1A9_CHECK(U1a9Ftst, entries, 0x8);

// YS::FONT (fields seen in this unit).
struct U1a9Font {
    u8 pad_0x00[0x11];
    u8 size_11;              // 0x11 base glyph size (font size ratio = n / size_11)
    u8 pad_0x12[0x6];
    s32 glyph_pkt_size;            // 0x18 per-glyph packet size
};
U1A9_CHECK(U1a9Font, size_11, 0x11);
U1A9_CHECK(U1a9Font, glyph_pkt_size, 0x18);

// Font packet (font_packet_*).
struct U1a9FontPacket {
    u32 font;                // 0x00 U1a9Font
    u8 pad_0x04[0x20];
    f32 scale;            // 0x24 glyph scale passed to font_put_glyph
    f32 aspect;            // 0x28 glyph aspect (x / y) passed to font_put_glyph
    u8 pad_0x2c[0xc];
    u32 slant;            // 0x38 italic slant passed to font_put_glyph
    u8 pad_0x3c[0x4];
    u8 qwbuf[0x10];          // 0x40 quadword packet buffer the glyph is written to
};
U1A9_CHECK(U1a9FontPacket, scale, 0x24);
U1A9_CHECK(U1a9FontPacket, aspect, 0x28);
U1A9_CHECK(U1a9FontPacket, slant, 0x38);
U1A9_CHECK(U1a9FontPacket, qwbuf, 0x40);

// 24-byte block of YS::MESSAGEDRAW at 0x24 (copied whole for message_measure_text).
struct U1a9Measure {
    u32 field_0;             // 0x00
    f32 scale_4;             // 0x04 font size ratio
    u32 field_8;             // 0x08
    u32 line_space;          // 0x0c set_line_space
    u32 field_10;            // 0x10
    f32 scale_14;            // 0x14 font size ratio
};
typedef char check_u1a9_U1a9Measure_size[(sizeof(U1a9Measure) == 24) ? 1 : -1];

// YS::MESSAGEDRAW (fields seen in this unit).
struct U1a9MessageDraw {
    u32 field_0;             // 0x00
    u32 font;                // 0x04 U1a9Font
    u32 msg;                 // 0x08 message text
    u32 page;                // 0x0c current page
    u8 pad_0x10[0x8];
    u32 window;              // 0x18 set_window
    u8 pad_0x1c[0x8];
    U1a9Measure measure;     // 0x24 block passed to message_measure_text
    u8 pad_0x3c[0x3];
    u8 alpha;                // 0x3f message alpha (128 = opaque), scales the colour alpha
    u8 pad_0x40[0x10];
    char text[1];            // 0x50 message text (variable length)
};
U1A9_CHECK(U1a9MessageDraw, window, 0x18);
U1A9_CHECK(U1a9MessageDraw, measure, 0x24);
U1A9_CHECK(U1a9MessageDraw, alpha, 0x3f);
U1A9_CHECK(U1a9MessageDraw, text, 0x50);
