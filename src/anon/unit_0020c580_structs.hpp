/*
 * System overview (header): ppp MegaBirth records used by unit_0020c580.cpp
 *   (pppRyjMegaBirthModelFilter, pppRyjDrawMegaBirthUserCtrl*). The ppp object, command and global
 *   state come from unit_001fb350_obj.h.
 * Used by: src/anon/unit_0020c580.cpp.
 * Types: PppMbFilterDef, PppMbEmit, PppMbUserCtrlIn, PppMbUserCtrl2In, PppMbUserCtrl3In.
 */
#ifndef UNIT_0020C580_STRUCTS_HPP
#define UNIT_0020C580_STRUCTS_HPP
// ppp MegaBirth records used by unit_0020c580.cpp (pppRyjMegaBirthModelFilter, pppRyjDrawMegaBirthUserCtrl*).
// The ppp object, command and global state come from unit_001fb350_obj.h.
#include "../common/types.h"
#include "unit_001fb350_obj.h"

#define U20C580_OFF(T, f) ((u32)&((T*)0)->f)
#define U20C580_CHECK(T, f, off) typedef char check_##T##_##f[(U20C580_OFF(T, f) == (off)) ? 1 : -1]

// MegaBirth model filter definition (program input record).
struct PppMbFilterDef {
    s32 id;            // 0x00
    s32 field_4;       // 0x04 0xffff = disabled
    u8 pad_0x8[2];
    u16 count;         // 0x0a number of particles to allocate
    u16 max;           // 0x0c
    u16 period;        // 0x0e
    u8 pad_0x10[0xd8];
    f32 range;         // 0xe8 emits only while the camera is closer than this
    f32 fade;          // 0xec distance band over which the strength fades in
    u8 dist_check;     // 0xf0 non-zero: apply range/fade
    u8 field_f1;       // 0xf1
    u8 use_work;       // 0xf2 non-zero: also allocate a 32-byte work entry per particle
};
U20C580_CHECK(PppMbFilterDef, count, 0xa);
U20C580_CHECK(PppMbFilterDef, range, 0xe8);
U20C580_CHECK(PppMbFilterDef, fade, 0xec);
U20C580_CHECK(PppMbFilterDef, dist_check, 0xf0);
U20C580_CHECK(PppMbFilterDef, use_work, 0xf2);

// MegaBirth emitter state (in a PppPObj work area).
struct PppMbEmit {
    u8* parts;         // 0x00 count * 0xa0 bytes (pppAlloc)
    u8* work;          // 0x04 count * 0x20 bytes (pppAlloc), optional
    s32 count;         // 0x08
    f32 f12;           // 0x0c strength 0..1
    u16 timer;         // 0x10
    u8 on;             // 0x12
};
U20C580_CHECK(PppMbEmit, work, 0x4);
U20C580_CHECK(PppMbEmit, on, 0x12);

// pppRyjDrawMegaBirthUserCtrl input record.
struct PppMbUserCtrlIn {
    s32 id;            // 0x00
    u32 field_4;       // 0x04
    u8 field_8[8];     // 0x08 passed by address
    u8 field_10;       // 0x10
    u8 field_11;       // 0x11
};
U20C580_CHECK(PppMbUserCtrlIn, field_8, 0x8);
U20C580_CHECK(PppMbUserCtrlIn, field_11, 0x11);

// pppRyjDrawMegaBirthUserCtrl2 input record.
struct PppMbUserCtrl2In {
    s32 id;            // 0x00
    u32 field_4;       // 0x04 first argument of megabirth_user_ctrl2_draw_shapes
    u8 field_8[8];     // 0x08 passed by address
    u32 field_10;      // 0x10 first argument of megabirth_user_ctrl2_draw_models
    u8 field_14[4];    // 0x14 passed by address
    u8 field_18;       // 0x18
    u8 field_19;       // 0x19
};
U20C580_CHECK(PppMbUserCtrl2In, field_10, 0x10);
U20C580_CHECK(PppMbUserCtrl2In, field_19, 0x19);

// pppRyjDrawMegaBirthUserCtrl3 input record.
struct PppMbUserCtrl3In {
    s32 id;            // 0x00
    u32 field_4;       // 0x04
    u8 field_8[4];     // 0x08 passed by address
    f32 field_c;       // 0x0c
    f32 field_10;      // 0x10
    u32 field_14;      // 0x14
    u8 pad_0x18[4];
    u8 field_1c;       // 0x1c
    u8 field_1d;       // 0x1d
};
U20C580_CHECK(PppMbUserCtrl3In, field_c, 0xc);
U20C580_CHECK(PppMbUserCtrl3In, field_14, 0x14);
U20C580_CHECK(PppMbUserCtrl3In, field_1c, 0x1c);

#endif
