/*
 * System overview (header): kn::VU1DrawContext: cached GS context registers (names from the set/get
 *   methods and the GS register ids passed to Vif1::setGsRegisterPacket).
 * Used by: src/anon/unit_001085a8.cpp.
 * Types: KnVU1DrawContext, GsAdPair, KnPartsColorEntry, KnDrawParam, KnPacketWords, KnBufOwnerVtbl.
 */
#ifndef UNIT_001085A8_STRUCTS_HPP
#define UNIT_001085A8_STRUCTS_HPP
#include "../common/types.h"
#include <stddef.h>

// kn::VU1DrawContext: cached GS context registers (names from the set/get methods
// and the GS register ids passed to Vif1::setGsRegisterPacket).
struct KnVU1DrawContext {
    u64 frame;       // 0x00 FRAME_1 (0x4c)
    u64 zbuf;        // 0x08 ZBUF_1 (0x4e)
    u64 test;        // 0x10 TEST_1 (0x47)
    u64 alpha;       // 0x18 ALPHA_1 (0x42)
    u64 fogcol;      // 0x20 FOGCOL (0x3d)
    u64 rgbaq;       // 0x28 RGBAQ (0x01)
    u8 packet_open;  // 0x30 set when a GS register packet is open, cleared by flush
};
typedef char check_vdc_frame[(offsetof(KnVU1DrawContext, frame) == 0x00) ? 1 : -1];
typedef char check_vdc_rgbaq[(offsetof(KnVU1DrawContext, rgbaq) == 0x28) ? 1 : -1];
typedef char check_vdc_open[(offsetof(KnVU1DrawContext, packet_open) == 0x30) ? 1 : -1];

// One A+D qword of a GS register packet (data, register id).
struct GsAdPair {
    u64 data;  // 0x00
    u64 reg;   // 0x08
};
typedef char check_gsad_size[(sizeof(GsAdPair) == 0x10) ? 1 : -1];

struct KnPartsColorEntry { u32 mask; u32 data; };

// kn::DrawParam (56 bytes, see unit_0031b9e0_structs.hpp draw_param[56]).
struct KnDrawParam {
    u32 flags;        // 0x00 bit 1 tested by DrawParam::setPacket
    u8 color[4];      // 0x04 default parts colour (0x80 each)
    u8 fog_color[3];  // 0x08 from VU1Draw::getFogColor
    u8 field_b;       // 0x0b
    u64 field_10;     // 0x10
    u64 field_18;     // 0x18
    u32 field_20;     // 0x20
    u32 field_24;     // 0x24
    u8 field_28;      // 0x28
    u8 field_29[3];   // 0x29
    KnPartsColorEntry* parts_colors;  // 0x2c mask-terminated table read by getPartsColor
    u32 field_30;     // 0x30
    u32 field_34;     // 0x34
};
typedef char check_dp_fog[(offsetof(KnDrawParam, fog_color) == 0x08) ? 1 : -1];
typedef char check_dp_10[(offsetof(KnDrawParam, field_10) == 0x10) ? 1 : -1];
typedef char check_dp_28[(offsetof(KnDrawParam, field_28) == 0x28) ? 1 : -1];
typedef char check_dp_2c[(offsetof(KnDrawParam, parts_colors) == 0x2c) ? 1 : -1];
typedef char check_dp_size[(sizeof(KnDrawParam) == 0x38) ? 1 : -1];

// Four words written at the start of a VIF packet returned by forward_sub24_to_133848.
struct KnPacketWords {
    u32 w0;  // 0x00
    u32 w1;  // 0x04
    u32 w2;  // 0x08
    u32 w3;  // 0x0c
};
typedef char check_kpw_size[(sizeof(KnPacketWords) == 0x10) ? 1 : -1];

// Vtable of the object passed to draw_buffers_free; slot 1 is called with each buffer.
struct KnBufOwnerVtbl {
    u32 fn_0;  // 0x00
    u32 fn_4;  // 0x04 called as fn(obj, buffer)
};
typedef char check_kbov_4[(offsetof(KnBufOwnerVtbl, fn_4) == 0x04) ? 1 : -1];

#endif
