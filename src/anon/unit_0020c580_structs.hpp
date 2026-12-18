/*
 * Records of the "MegaBirth" model particle emitter of the ryj particle programs. PppMbFilterDef
 * is the program input (particle count, how many are emitted per update and the emit interval);
 * PppMbEmit is the emitter state and PppMbUserCtrlIn the user control input. The ppp object types
 * come from unit_001fb350_obj.h. Used by unit_0020c580.cpp.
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
    u16 max;           // 0x0c most new particles emitted in one update
    u16 period;        // 0x0e emit interval in ticks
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
    s32 count;         // 0x08 number of particle slots allocated
    f32 f12;           // 0x0c strength 0..1
    u16 timer;         // 0x10 emit tick counter, reset to 0 on start
    u8 on;             // 0x12 1 while the emitter runs, 0 when stopped
};
U20C580_CHECK(PppMbEmit, work, 0x4);
U20C580_CHECK(PppMbEmit, on, 0x12);

// pppRyjDrawMegaBirthUserCtrl input record.
struct PppMbUserCtrlIn {
    s32 id;            // 0x00
    u32 shape_idx;       // 0x04 shape index passed to megabirth_user_ctrl_draw_shapes
    u8 rgba[8];     // 0x08 passed by address
    u8 mode;       // 0x10 draw mode passed to the shape draw
    u8 field_11;       // 0x11
};
U20C580_CHECK(PppMbUserCtrlIn, rgba, 0x8);
U20C580_CHECK(PppMbUserCtrlIn, field_11, 0x11);

// pppRyjDrawMegaBirthUserCtrl2 input record.
struct PppMbUserCtrl2In {
    s32 id;            // 0x00
    u32 shape_idx;       // 0x04 first argument of megabirth_user_ctrl2_draw_shapes
    u8 shape_rgba[8];     // 0x08 passed by address
    u32 model_idx;      // 0x10 first argument of megabirth_user_ctrl2_draw_models
    u8 model_rgba[4];    // 0x14 passed by address
    u8 mode;       // 0x18 draw mode passed to the shape and model draws
    u8 field_19;       // 0x19
};
U20C580_CHECK(PppMbUserCtrl2In, model_idx, 0x10);
U20C580_CHECK(PppMbUserCtrl2In, field_19, 0x19);

// pppRyjDrawMegaBirthUserCtrl3 input record.
struct PppMbUserCtrl3In {
    s32 id;            // 0x00
    u32 shape_idx;       // 0x04 shape index passed to megabirth_user_ctrl3_draw_shapes
    u8 rgba[4];     // 0x08 passed by address
    f32 scale;       // 0x0c probably the shape scale passed to the draw
    f32 len;      // 0x10 probably the trail / stretch length passed to the draw
    u32 count;      // 0x14 probably the number of shapes to draw
    u8 pad_0x18[4];
    u8 mode;       // 0x1c draw mode passed to the shape draw
    u8 field_1d;       // 0x1d
};
U20C580_CHECK(PppMbUserCtrl3In, scale, 0xc);
U20C580_CHECK(PppMbUserCtrl3In, count, 0x14);
U20C580_CHECK(PppMbUserCtrl3In, mode, 0x1c);

#endif
