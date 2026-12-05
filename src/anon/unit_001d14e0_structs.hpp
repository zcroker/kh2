#ifndef UNIT_001D14E0_STRUCTS_HPP
#define UNIT_001D14E0_STRUCTS_HPP
#include "../common/types.h"
#include <stddef.h>

// YS::MISSION2D and its subclasses (MISSION_TIMER, MISSION_COUNT, MISSION_GAUGE, COMBOCOUNTER)
// as seen from the functions in unit_001d14e0.cpp. Only the fields used there are named.
struct Mission2D {
    void* vtable;       // 0x00
    u32 field_4;        // 0x04 nonzero: the on-screen part exists
    u32 field_8;        // 0x08
    u32 flags;          // 0x0c 4: shown, 8: warning, 0x10: disabled
    s32 field_10;       // 0x10 -1 = none
    s32 field_14;       // 0x14
    s32 max;            // 0x18 upper clamp of the value
    s32 field_1c;       // 0x1c
    u32 field_20;       // 0x20
    u32 field_24;       // 0x24
    void* field_28;     // 0x28
    union {             // 0x2c current value
        s32 count;      //   MISSION_COUNT, COMBOCOUNTER
        f32 value;      //   MISSION_GAUGE
    };
    u32 field_30;       // 0x30 dk-side object (handle returned by the create calls)
    u32 figure;         // 0x34 digit count, from YS__MATH__GetFigure(max)
    u32 field_38;       // 0x38
    f32 timer;          // 0x3c COMBOCOUNTER countdown
};

#define M2D_CHECK(f, o) typedef char check_Mission2D_##f[(offsetof(Mission2D, f) == (o)) ? 1 : -1]
M2D_CHECK(flags, 0x0c);
M2D_CHECK(field_10, 0x10);
M2D_CHECK(max, 0x18);
M2D_CHECK(field_28, 0x28);
M2D_CHECK(count, 0x2c);
M2D_CHECK(value, 0x2c);
M2D_CHECK(field_30, 0x30);
M2D_CHECK(figure, 0x34);
M2D_CHECK(timer, 0x3c);
#undef M2D_CHECK

// 20-byte block copied whole into LmPlayer::field_9f4.
struct LmPlayerW5 { u32 w[5]; };

// YS::LMPLAYER (a YS::PLAYER subclass); only the fields touched in unit_001d14e0.cpp.
struct LmPlayer {
    void* vtable;               // 0x000
    u8 pad_4[0x140 - 0x4];
    u8 motion[0x514 - 0x140];   // 0x140 YS::MOTION (start of)
    u8 field_514;               // 0x514
    u8 pad_515[0x588 - 0x515];
    u32 flags_588;              // 0x588
    u8 pad_58c[0x9f4 - 0x58c];
    LmPlayerW5 field_9f4;       // 0x9f4
    u8 pad_a08[0xb40 - 0xa08];
    u8* field_b40;              // 0xb40
    void* field_b44;            // 0xb44 YS::FIELD_COMMAND
};

#define LMP_CHECK(f, o) typedef char check_LmPlayer_##f[(offsetof(LmPlayer, f) == (o)) ? 1 : -1]
LMP_CHECK(motion, 0x140);
LMP_CHECK(field_514, 0x514);
LMP_CHECK(flags_588, 0x588);
LMP_CHECK(field_9f4, 0x9f4);
LMP_CHECK(field_b40, 0xb40);
LMP_CHECK(field_b44, 0xb44);
#undef LMP_CHECK

// Object passed to kn__MotionPrototype0__calcLimitValue by func_001d2398, and the block at its +0x12c.
struct KnLimitParam {
    u8 pad_0[0x28];
    f32 field_28;               // 0x28
    f32 field_2c;               // 0x2c
};
struct KnLimitObj {
    u8 pad_0[0x12c];
    KnLimitParam* field_12c;    // 0x12c
};
typedef char check_KnLimitParam_28[(offsetof(KnLimitParam, field_28) == 0x28) ? 1 : -1];
typedef char check_KnLimitObj_12c[(offsetof(KnLimitObj, field_12c) == 0x12c) ? 1 : -1];

// Object set up by info_win_user_open before it opens an information window.
struct InfoWinUser {
    u8 pad_0[0x20];
    u32 field_20;               // 0x20 passed to openInformationWindow
    f32 field_24;               // 0x24
    f32 field_28;               // 0x28
};
typedef char check_InfoWinUser_20[(offsetof(InfoWinUser, field_20) == 0x20) ? 1 : -1];

// Table at D_01d5ba00 searched by item_stat_find: a count, then 16-byte entries.
struct SearchTable {
    u32 field_0;                // 0x0
    u32 count;                  // 0x4
    u8 entries[1];              // 0x8, 16 bytes each
};
typedef char check_SearchTable_entries[(offsetof(SearchTable, entries) == 8) ? 1 : -1];

#endif
