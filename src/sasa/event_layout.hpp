#pragma once
// Records and task objects used by the sa::EVENT layout/vib/fog commands (event_layout.cpp).

#include "../common/types.h"

#define EVLAY_OFS(T, f) ((unsigned int)&((T*)0)->f)
#define EVLAY_CHECK(T, f, o) typedef char check_##T##_##f[(EVLAY_OFS(T, f) == (o)) ? 1 : -1]

// Command record with an s16 at 0x6 (the start frame at 0x4 goes to EVENT::checkStart/isJumpMode).
struct EvCmdH {
    u8 unk_0[4];
    s16 start;      // 0x4
    s16 field_6;    // 0x6
    u8 data_8[4];   // 0x8, passed by address
};
EVLAY_CHECK(EvCmdH, start, 0x4);
EVLAY_CHECK(EvCmdH, field_6, 0x6);
EVLAY_CHECK(EvCmdH, data_8, 0x8);

// Same layout with an unsigned value at 0x6.
struct EvCmdUH {
    u8 unk_0[4];
    s16 start;      // 0x4
    u16 field_6;    // 0x6
    char name[4];   // 0x8, layout file name (layout_noname)
};
EVLAY_CHECK(EvCmdUH, start, 0x4);
EVLAY_CHECK(EvCmdUH, field_6, 0x6);
EVLAY_CHECK(EvCmdUH, name, 0x8);

// Command record with two bytes at 0x6/0x7 (blur, fog, obj_pause, glow).
struct EvCmdB {
    u8 unk_0[4];
    s16 start;      // 0x4
    u8 field_6;     // 0x6
    u8 field_7;     // 0x7
    u8 data_8[4];   // 0x8, passed by address
    union {
        struct { s16 field_c; s16 field_e; s16 field_10; } h; // blur
        u8 b[3];                                            // fog: bytes 0xc..0xe
    } u;            // 0xc
};
EVLAY_CHECK(EvCmdB, start, 0x4);
EVLAY_CHECK(EvCmdB, field_6, 0x6);
EVLAY_CHECK(EvCmdB, field_7, 0x7);
EVLAY_CHECK(EvCmdB, data_8, 0x8);
EVLAY_CHECK(EvCmdB, u, 0xc);

// Shake record: s16 values from 0x4 to 0xe.
struct EvCmdShake {
    u8 unk_0[4];
    s16 start;      // 0x4
    s16 field_6;    // 0x6
    s16 field_8;    // 0x8
    s16 field_a;    // 0xa
    s16 field_c;    // 0xc
    s16 field_e;    // 0xe
};
EVLAY_CHECK(EvCmdShake, start, 0x4);
EVLAY_CHECK(EvCmdShake, field_e, 0xe);

// Object with a virtual table; slot 1 is called on release.
struct EvVObj {
    void (**vtbl)(EvVObj*);
};

// Task object returned by func_00102c18 (task create).
struct EvTask {
    u8 unk_0[4];
    f32 field_4;            // 0x4
    union {
        f32 f;
        u8* p;
        EvVObj* obj;
        f32* fp;
    } work;                 // 0x8
    u8 unk_c[0x24];
    void* finalizer;        // 0x30
};
EVLAY_CHECK(EvTask, field_4, 0x4);
EVLAY_CHECK(EvTask, work, 0x8);
EVLAY_CHECK(EvTask, finalizer, 0x30);
