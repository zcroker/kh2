#pragma once
// Field layouts used by src/anon/unit_002c10e0.cpp (dk::WM_TOTAL_INFO, the worldmap::Player view
// seen by the ActionWarp / ActionDash handlers, and worldmap::Gumi).
// Only offsets seen in that file are named; names say how the code uses a field.
#include "../common/types.h"
#include <stddef.h>

#define U2C10E0_CHECK(T, f, off) typedef char check_u2c10e0_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// One 0x198-byte layout element of dk::WM_TOTAL_INFO: vtable, a YI::SEQUENCE at 0x18
// (destroyed by func_00239870 / YI::SEQUENCE::~SEQUENCE), destroyed through vtable slot 3.
struct WmTiSeqObj {
    void* vt;                   // 0x000
    u8 pad_0x4[0x18 - 0x4];
    u8 seq[0x184 - 0x18];       // 0x018: YI::SEQUENCE
    s32 field_184;              // 0x184: fadeout compares it with 77 before func_00138c10(this, 77)
    s32 field_188;              // 0x188: fadeout sets -1
    u8 pad_0x18c[0x198 - 0x18c];
};
U2C10E0_CHECK(WmTiSeqObj, seq, 0x18);
U2C10E0_CHECK(WmTiSeqObj, field_184, 0x184);
U2C10E0_CHECK(WmTiSeqObj, field_188, 0x188);
typedef char check_u2c10e0_WmTiSeqObj_size[(sizeof(WmTiSeqObj) == 0x198) ? 1 : -1];

// dk::Obj2D part of dk::WM_TOTAL_INFO at +0x1c (vtable 0x35eb98 while alive).
struct WmTiObj2D {
    void* vt;                   // 0x00
    u8 pad_0x4[0x18 - 0x4];
    u8 image_freeze[0x30 - 0x18];   // 0x18: YI::IMAGE_FREEZE
    u8 layout[0xa0 - 0x30];         // 0x30: YI::LAYOUT
    u32 cache_buf;              // 0xa0: YS::CACHE_BUFF block, freed by the dtor
};
U2C10E0_CHECK(WmTiObj2D, image_freeze, 0x18);
U2C10E0_CHECK(WmTiObj2D, layout, 0x30);
U2C10E0_CHECK(WmTiObj2D, cache_buf, 0xa0);

// dk::WM_TOTAL_INFO (vtable 0x361a98), 3052 bytes (the size start() allocates).
struct WmTotalInfo {
    void* vt;                   // 0x000
    u8 pad_0x4[0x18 - 0x4];
    u32 flag_18 : 1;            // 0x018 bit 0: set by update when func_00139538(&seq_c0) is true
    u32 : 31;
    WmTiObj2D obj2d;            // 0x01c
    WmTiSeqObj seq_c0;          // 0x0c0 (fadeout target)
    WmTiSeqObj digits[3];       // 0x258: numbers from makeNumber(a, 3)
    WmTiSeqObj seq_720;         // 0x720
    WmTiSeqObj digits2[2];      // 0x8b8: numbers from makeNumber(b, 2)
    u32 field_be8;              // 0xbe8: passed to to_236830
};
U2C10E0_CHECK(WmTotalInfo, obj2d, 0x1c);
U2C10E0_CHECK(WmTotalInfo, seq_c0, 0xc0);
U2C10E0_CHECK(WmTotalInfo, digits, 0x258);
U2C10E0_CHECK(WmTotalInfo, seq_720, 0x720);
U2C10E0_CHECK(WmTotalInfo, digits2, 0x8b8);
U2C10E0_CHECK(WmTotalInfo, field_be8, 0xbe8);
typedef char check_u2c10e0_WmTotalInfo_size[(sizeof(WmTotalInfo) == 3052) ? 1 : -1];

// Record reached through worldmap::Player +0x12c (f32 at 0x24 read by ActionDash).
struct WmActParam {
    u8 pad_0x0[0x24];
    f32 field_24;               // 0x24
};
U2C10E0_CHECK(WmActParam, field_24, 0x24);

// Object reached through worldmap::Player +0xb44 (bit 0 of the word at 0x8 tested).
struct WmActCmd {
    u8 pad_0x0[0x8];
    u32 flags_8;                // 0x8
};
U2C10E0_CHECK(WmActCmd, flags_8, 0x8);

// worldmap::Warp at worldmap::Player +0xb70 (run by worldmap__Warp__exec).
struct WmActWarp {
    u8 pad_0x0[0x54];
    f32 field_54;               // 0x54: ActionWarp::control changes action to 47 when it is <= 0
};
U2C10E0_CHECK(WmActWarp, field_54, 0x54);

// worldmap::Player as seen by the ActionWarp / ActionDash handlers (vtables 0x361ab8 / 0x361ae8).
struct WmActor {
    void* vt;                   // 0x000
    u8 pad_0x4[0x10 - 0x4];
    f32 field_10[4];            // 0x010: scaled by param->field_24 into field_20 (dash start)
    f32 field_20[4];            // 0x020: zeroed by ActionWarp::start
    u8 pad_0x30[0x108 - 0x30];
    u32 flags_108;              // 0x108: bit 1 set by ActionWarp::start, cleared by slot 1
    u8 pad_0x10c[0x12c - 0x10c];
    WmActParam* param;          // 0x12c
    u8 pad_0x130[0x140 - 0x130];
    u8 motion[0xb44 - 0x140];   // 0x140: YS::MOTION
    WmActCmd* field_b44;        // 0xb44
    u8 pad_0xb48[0xb70 - 0xb48];
    WmActWarp warp;             // 0xb70
};
U2C10E0_CHECK(WmActor, field_10, 0x10);
U2C10E0_CHECK(WmActor, field_20, 0x20);
U2C10E0_CHECK(WmActor, flags_108, 0x108);
U2C10E0_CHECK(WmActor, param, 0x12c);
U2C10E0_CHECK(WmActor, motion, 0x140);
U2C10E0_CHECK(WmActor, field_b44, 0xb44);
U2C10E0_CHECK(WmActor, warp, 0xb70);

// worldmap::Gumi (vtable 0x361b18, built on the object made by worldmap__Obj__ctor_2).
struct WmGumi {
    void* vt;                   // 0x000
    u8 pad_0x4[0x108 - 0x4];
    u32 flags_108;              // 0x108: setState clears 0x62 (state 1/2) or sets it
    u8 pad_0x10c[0x58c - 0x10c];
    u32 flags_58c;              // 0x58c: bit 0 set by the ctor, tested by the course search
    u8 pad_0x590[0xae4 - 0x590];
    u8* bg_ids;                 // 0xae4: course triple in 0x375518 (passed to worldmap__Gumi__Table__setState)
    u8 state;                   // 0xae8: last setState value
};
U2C10E0_CHECK(WmGumi, flags_108, 0x108);
U2C10E0_CHECK(WmGumi, flags_58c, 0x58c);
U2C10E0_CHECK(WmGumi, bg_ids, 0xae4);
U2C10E0_CHECK(WmGumi, state, 0xae8);
