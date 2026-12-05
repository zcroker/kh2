#pragma once
// ppp particle program layouts as seen through raw offsets in unit_001fb350.cpp.
// Only fields that the unit touches are named; everything else is padding.
#include <stddef.h>
#include "../common/types.h"

#define PPP1FB_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// Particle object passed as the first argument of the ppp program callbacks.
// Program work areas live at this + PppCmd::offs[i] + 0xa0.
struct PppObj {
    u8 pad_0x0[4];
    u8* field_4;           // 0x04 set to the creating object by pppKeHitBorn
    u8 pad_0x8[4];
    s32 id;                // 0x0c compared with PppIn::id
    u8 pad_0x10[0x8d];
    u8 field_9d;           // 0x9d
    u8 pad_0x9e[2];
    u8 work[1];            // 0xa0 start of the work areas
};
PPP1FB_CHECK(PppObj, id, 0xc);
PPP1FB_CHECK(PppObj, field_9d, 0x9d);
PPP1FB_CHECK(PppObj, work, 0xa0);

// Program command (third argument): offs[] gives the work area offsets.
struct PppCmd {
    u8 pad_0x0[0xc];
    s32* offs;             // 0x0c
};
PPP1FB_CHECK(PppCmd, offs, 0xc);

// Program input record (second argument); only the common head.
struct PppIn {
    s32 id;                // 0x00 matched against PppObj::id
    u8 pad_0x4[4];
    u8 rgba[4];            // 0x08 colour bytes (0..255)
    f32 field_c;           // 0x0c
};
PPP1FB_CHECK(PppIn, rgba, 0x8);
PPP1FB_CHECK(PppIn, field_c, 0xc);

// Global ppp state at ppp_part_mng.
struct PppState {
    u8 pad_0x0[0x30];
    f32 col_scale[4];      // 0x30 RGBA multipliers
    u8 pad_0x40[0x40];
    u8* tbl;               // 0x80 16-byte entries
    u8 pad_0x84[0x24];
    u64 flags;             // 0xa8
};
PPP1FB_CHECK(PppState, col_scale, 0x30);
PPP1FB_CHECK(PppState, tbl, 0x80);
PPP1FB_CHECK(PppState, flags, 0xa8);

// KeLns work area shared by Arnd/Crn/Fls (at PppObj work + 0x00).
struct KeLnsWork {
    u8 pad_0x0[0x10];
    u8 sub[0x10];          // 0x10
    f32 field_20;          // 0x20
    union {
        u32 field_24;      // 0x24
        u8 rgba[4];        // 0x24 colour bytes
    };
    f32 field_28;          // 0x28
    f32 field_2c;          // 0x2c
};
PPP1FB_CHECK(KeLnsWork, sub, 0x10);
PPP1FB_CHECK(KeLnsWork, rgba, 0x24);
PPP1FB_CHECK(KeLnsWork, field_2c, 0x2c);

// KeLnsClm work area.
struct KeLnsClmWork {
    u8 pad_0x0[8];
    u8 field_8;            // 0x08
    u8 pad_0x9[0x27];
    u8 vec[0x10];          // 0x30
    f32 field_40;          // 0x40
    f32 field_44;          // 0x44
    u8 rgba[4];            // 0x48 colour bytes
};
PPP1FB_CHECK(KeLnsClmWork, field_8, 0x8);
PPP1FB_CHECK(KeLnsClmWork, vec, 0x30);
PPP1FB_CHECK(KeLnsClmWork, rgba, 0x48);

// KeLnsLp work area.
struct KeLnsLpWork {
    u8 pad_0x0[0x8c];
    u8 field_8c;           // 0x8c
    u8 field_8d;           // 0x8d
    u8 pad_0x8e[0xe];
    union {
        s32 field_9c;      // 0x9c
        f32 field_9c_f;
    };
    u8 pad_0xa0[8];
    union {
        s32 field_a8;      // 0xa8
        f32 field_a8_f;
    };
    u8 pad_0xac[0x14];
    u8 field_c0;           // 0xc0
    u8 field_c1;           // 0xc1
};
PPP1FB_CHECK(KeLnsLpWork, field_8d, 0x8d);
PPP1FB_CHECK(KeLnsLpWork, field_9c, 0x9c);
PPP1FB_CHECK(KeLnsLpWork, field_a8, 0xa8);
PPP1FB_CHECK(KeLnsLpWork, field_c1, 0xc1);

// Small work areas of single programs (named after the function that uses them).
struct Work_fbd60 {        // cleared by func_001fbd60, added to by func_001fbca8
    s32 field_0;
    s32 field_4;
};
struct Work_fbf70 {        // func_001fbf70 / func_001fbfc0
    f32 field_0;
    f32 field_4;
    union {
        u8* target;        // 0x08 another work area of the same object
        s32 field_8;
    };
};
PPP1FB_CHECK(Work_fbf70, target, 0x8);
struct Work_fc158 {        // func_001fc158
    f32 field_0;
    u8* target;            // 0x04 another work area of the same object
};
struct Work_fc530 {        // func_001fc530
    u8 pad_0x0[0xc];
    f32 field_c;           // 0x0c
    u8 field_10;           // 0x10
};
PPP1FB_CHECK(Work_fc530, field_10, 0x10);
struct Work_fc598 {        // func_001fc598
    u8 pad_0x0[0xc];
    f32 field_c;           // 0x0c
};
struct Work_fc658 {        // func_001fc658
    u8 pad_0x0[0x80];
    s32 field_80;
    s32 field_84;
    s32 field_88;
};
PPP1FB_CHECK(Work_fc658, field_88, 0x88);
