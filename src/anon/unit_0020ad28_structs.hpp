/*
 * System overview (header): ppp MegaBirth filter records used by unit_0020ad28.cpp
 *   (pppRyjMegaBirthFilter, pppRyjDrawMegaBirth). The emitter work area (PppMbEmit) and the
 *   model-filter definition come from unit_0020c580_structs.hpp.
 * Used by: src/anon/unit_0020ad28.cpp.
 * Types: PppMbBirthDef, PppMbPart.
 */
#ifndef UNIT_0020AD28_STRUCTS_HPP
#define UNIT_0020AD28_STRUCTS_HPP
// ppp MegaBirth filter records used by unit_0020ad28.cpp (pppRyjMegaBirthFilter, pppRyjDrawMegaBirth).
// The emitter work area (PppMbEmit) and the model-filter definition come from unit_0020c580_structs.hpp.
#include "../common/types.h"
#include "unit_0020c580_structs.hpp"

// MegaBirth filter definition (program input record of pppRyjMegaBirthFilter / pppRyjDrawMegaBirth).
struct PppMbBirthDef {
    s32 id;            // 0x00
    s32 field_4;       // 0x04 image entry index, 0xffff = none
    u8 pad_0x8[4];
    u8 field_c;        // 0x0c non-zero: draw packet flags 0x810 instead of 0x10
    u8 pad_0xd;
    u16 count;         // 0x0e number of particles to allocate
    u8 pad_0x10[0x84];
    f32 field_94;      // 0x94 distance where the particles start to fade
    f32 field_98;      // 0x98 width of that fade band
    u8 pad_0x9c[8];
    f32 field_a4;      // 0xa4 multiplies the matrix y translation
    f32 field_a8;      // 0xa8 added to the matrix y translation
    f32 range;         // 0xac emits only while the camera is closer than this
    f32 fade;          // 0xb0 distance band over which the strength fades in
    u8 dist_check;     // 0xb4 non-zero: apply range/fade
    u8 pad_0xb5;
    u8 use_work;       // 0xb6 non-zero: also allocate a 32-byte work entry per particle
};
U20C580_CHECK(PppMbBirthDef, field_4, 0x4);
U20C580_CHECK(PppMbBirthDef, field_c, 0xc);
U20C580_CHECK(PppMbBirthDef, count, 0xe);
U20C580_CHECK(PppMbBirthDef, field_94, 0x94);
U20C580_CHECK(PppMbBirthDef, field_a4, 0xa4);
U20C580_CHECK(PppMbBirthDef, range, 0xac);
U20C580_CHECK(PppMbBirthDef, dist_check, 0xb4);
U20C580_CHECK(PppMbBirthDef, use_work, 0xb6);

// One MegaBirth particle (0x60 bytes, PppMbEmit::parts holds count of them).
struct PppMbPart {
    f32 pos[4];        // 0x00
    u8 pad_0x10[0x14];
    u16 field_24;      // 0x24 image entry index
    u16 field_26;      // 0x26 0 = particle not alive
    s8 color[4];       // 0x28 colour offsets
    f32 rot_z;         // 0x2c rotation about z in degrees
    u8 pad_0x30[8];
    f32 scale_x;       // 0x38 also used for z
    f32 scale_y;       // 0x3c
    u8 pad_0x40[0x14];
    f32 alpha;         // 0x54
    u64 flags;         // 0x58 bit 0x100: skip drawing
};
U20C580_CHECK(PppMbPart, field_24, 0x24);
U20C580_CHECK(PppMbPart, rot_z, 0x2c);
U20C580_CHECK(PppMbPart, scale_x, 0x38);
U20C580_CHECK(PppMbPart, alpha, 0x54);
U20C580_CHECK(PppMbPart, flags, 0x58);
typedef char check_PppMbPart_size[(sizeof(PppMbPart) == 0x60) ? 1 : -1];

#endif
