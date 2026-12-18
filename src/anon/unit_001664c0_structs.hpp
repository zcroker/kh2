/*
 * System overview (header): Layouts seen through raw offsets in unit_001664c0.cpp. Unclear fields
 *   are named by offset. The status object at +0x48c (hp/max_hp/mp/max_mp) and its flags at +0x7f8
 *   reuse FrObj/YsSheet from unit_0010f338_structs.hpp.
 * Used by: src/anon/unit_001664c0.cpp.
 * Types: GsRect166, ImgHdr166, ImgFile166, Fade4240, Once167228.
 */
// Layouts seen through raw offsets in unit_001664c0.cpp. Unclear fields are named by offset.
// The status object at +0x48c (hp/max_hp/mp/max_mp) and its flags at +0x7f8 reuse FrObj/YsSheet
// from unit_0010f338_structs.hpp.
#ifndef UNIT_001664C0_STRUCTS_HPP
#define UNIT_001664C0_STRUCTS_HPP
#include "../common/types.h"
#include <stddef.h>

#define U1664C0_CHECK(T, f, off) typedef char check_u1664c0_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// GS frame/texture rect, 16 bytes. Same layout as the screen passed to screen_set_display_env
// (fbp, width, height, psm, x, y, direct); gs_make_tex0 builds TEX0 from fbp, w and psm.
struct GsRect166 {
    u32 fbp;     // +0x00 frame buffer base pointer (GS word address / 2048)
    u16 w;       // +0x04 width in pixels
    u16 h;       // +0x06 height in pixels
    u16 psm;     // +0x08 GS pixel storage mode
    s16 x;       // +0x0a display x offset
    s16 y;       // +0x0c display y offset
    u8 direct;   // +0x0e nonzero = draw directly to this buffer
};
U1664C0_CHECK(GsRect166, w, 0x4);
U1664C0_CHECK(GsRect166, h, 0x6);
U1664C0_CHECK(GsRect166, psm, 0x8);
U1664C0_CHECK(GsRect166, x, 0xa);
U1664C0_CHECK(GsRect166, y, 0xc);
U1664C0_CHECK(GsRect166, direct, 0xe);

// Image header at image+0x10 (tim2_load_and_store_back, dk__Tim2__getWidthHeight).
struct ImgHdr166 {
    u32 field_0;     // +0x00
    u32 field_4;     // +0x04
    u8 pad_8[0xc - 0x8];
    u16 dataOff;     // +0x0c offset of the pixel data from this header
    u8 pad_e[0x13 - 0xe];
    u8 kind;         // +0x13 image kind (6 and 7 are the special kinds skipped / rewritten here)
    u16 w;           // +0x14 image width in pixels
    u16 h;           // +0x16 image height in pixels
    u32 field_18;    // +0x18
    u8 pad_1c[0x20 - 0x1c];
    u32 field_20;    // +0x20
    u8 pad_24[0x28 - 0x24];
    u32 field_28;    // +0x28
};
U1664C0_CHECK(ImgHdr166, dataOff, 0xc);
U1664C0_CHECK(ImgHdr166, kind, 0x13);
U1664C0_CHECK(ImgHdr166, w, 0x14);
U1664C0_CHECK(ImgHdr166, h, 0x16);
U1664C0_CHECK(ImgHdr166, field_18, 0x18);
U1664C0_CHECK(ImgHdr166, field_20, 0x20);
U1664C0_CHECK(ImgHdr166, field_28, 0x28);

struct ImgFile166 {
    u8 pad_0[0x10];
    ImgHdr166 hdr;   // +0x10 image header
};
U1664C0_CHECK(ImgFile166, hdr, 0x10);

// Screen fade state screen_fade_state (also passed to screen_effect_draw).
struct Fade4240 {
    u8 flag;     // +0x00 1 while a screen fade runs, 0 = idle
    u8 b;        // +0x01
    u8 pad[2];
    s32 time;    // +0x04 (at least 15000)
};
U1664C0_CHECK(Fade4240, time, 0x4);

// Object passed to screen_effect_task: a byte at +4 set to 1 on first call.
struct Once167228 {
    u8 pad_0[4];
    u8 field_4;  // +0x04
};
U1664C0_CHECK(Once167228, field_4, 0x4);

#endif
