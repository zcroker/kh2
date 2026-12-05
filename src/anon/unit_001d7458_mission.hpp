#pragma once

#include "../common/types.h"
#include "../yasui/libys/mission_obj.h"

// Parts of the YS::MISSION object (YsMission, returned by func_001bbcb0) as seen from
// unit_001d7458.cpp: the timer, count, gauge and combo objects at 0xbc..0x2a0. YsMission
// keeps these as byte arrays; YsMissionParts is an overlay of the same memory.

// Word 0xc of every part: bit 0 = part in use.
union YsMissionPartFlags {
    u32 word;
    struct {
        u32 on : 1;
        u32 rest : 31;
    } bits;
};

// YS::MISSION_TIMER (44 bytes, 0xbc).
struct YsMissionTimer {
    u32 vtbl;                  // 0x00
    u8 pad_0x4[8];
    YsMissionPartFlags flags;  // 0x0c (bit 2 = running?)
    u8 pad_0x10[8];
    u32 field_18;              // 0x18 start value used when the given one is negative
    u8 pad_0x1c[0x10];
};
YS_CHECK_OFFSET(YsMissionTimer, flags, 0xc);
YS_CHECK_OFFSET(YsMissionTimer, field_18, 0x18);
typedef char check_YsMissionTimer_size[(sizeof(YsMissionTimer) == 0x2c) ? 1 : -1];

// YS::MISSION_COUNT (56 bytes, three at 0xe8).
struct YsMissionCount {
    u32 vtbl;                  // 0x00
    u8 pad_0x4[8];
    YsMissionPartFlags flags;  // 0x0c (bit 3 = warning)
    u8 pad_0x10[4];
    u32 field_14;              // 0x14
    u8 pad_0x18[0x10];
    u32 field_28;              // 0x28
    s32 count;                 // 0x2c current count (GetCount)
    u32 field_30;              // 0x30 cleared by the YS::MISSION constructor
    u8 pad_0x34[4];
};
YS_CHECK_OFFSET(YsMissionCount, flags, 0xc);
YS_CHECK_OFFSET(YsMissionCount, field_14, 0x14);
YS_CHECK_OFFSET(YsMissionCount, field_28, 0x28);
YS_CHECK_OFFSET(YsMissionCount, count, 0x2c);
YS_CHECK_OFFSET(YsMissionCount, field_30, 0x30);
typedef char check_YsMissionCount_size[(sizeof(YsMissionCount) == 0x38) ? 1 : -1];

// YS::MISSION_GAUGE (52 bytes, three at 0x190).
struct YsMissionGauge {
    u32 vtbl;                  // 0x00
    u8 pad_0x4[8];
    YsMissionPartFlags flags;  // 0x0c (bit 3 = warning)
    u8 pad_0x10[8];
    s32 max;                   // 0x18 divisor of the gauge ratios
    s32 field_1c;              // 0x1c
    u8 pad_0x20[0xc];
    f32 value;                 // 0x2c current value (SetGauge adds to it)
    u32 field_30;              // 0x30 cleared by the YS::MISSION constructor
};
YS_CHECK_OFFSET(YsMissionGauge, flags, 0xc);
YS_CHECK_OFFSET(YsMissionGauge, max, 0x18);
YS_CHECK_OFFSET(YsMissionGauge, field_1c, 0x1c);
YS_CHECK_OFFSET(YsMissionGauge, value, 0x2c);
YS_CHECK_OFFSET(YsMissionGauge, field_30, 0x30);
typedef char check_YsMissionGauge_size[(sizeof(YsMissionGauge) == 0x34) ? 1 : -1];

// YS::MISSION_WATCH (52 bytes, one at 0x22c): a MISSION2D plus a hi-timer handle and a param.
struct YsMissionWatch {
    u32 vtbl;                  // 0x00
    u32 field_4;               // 0x04
    u32 field_8;               // 0x08
    YsMissionPartFlags flags;  // 0x0c
    u8 pad_0x10[0x10];
    u32 field_20;              // 0x20
    u32 field_24;              // 0x24
    u8 pad_0x28[4];
    u32 hi_timer;              // 0x2c from dk__INFORMATION__openHiTimer, closed by dk::INFORMATION::closeHiTimer
    u32 param;                 // 0x30 set_param
};
YS_CHECK_OFFSET(YsMissionWatch, field_4, 0x4);
YS_CHECK_OFFSET(YsMissionWatch, flags, 0xc);
YS_CHECK_OFFSET(YsMissionWatch, field_20, 0x20);
YS_CHECK_OFFSET(YsMissionWatch, hi_timer, 0x2c);
YS_CHECK_OFFSET(YsMissionWatch, param, 0x30);
typedef char check_YsMissionWatch_size[(sizeof(YsMissionWatch) == 0x34) ? 1 : -1];

// Combo counter part (64 bytes, 0x260).
struct YsMissionCombo {
    u32 vtbl;                  // 0x00
    u8 pad_0x4[8];
    YsMissionPartFlags flags;  // 0x0c
    u8 pad_0x10[0x18];
    u32 field_28;              // 0x28
    u32 counter;               // 0x2c GetComboCounter
    u8 pad_0x30[8];
    u32 max_counter;           // 0x38 GetMaxComboCounter
    u8 pad_0x3c[4];
};
YS_CHECK_OFFSET(YsMissionCombo, flags, 0xc);
YS_CHECK_OFFSET(YsMissionCombo, field_28, 0x28);
YS_CHECK_OFFSET(YsMissionCombo, counter, 0x2c);
YS_CHECK_OFFSET(YsMissionCombo, max_counter, 0x38);
typedef char check_YsMissionCombo_size[(sizeof(YsMissionCombo) == 0x40) ? 1 : -1];

// Common head of every MISSION2D part (the objects listed in YsMissionParts::part2d).
struct YsMission2dHead {
    u32 vtbl;                  // 0x00
    u8 pad_0x4[8];
    YsMissionPartFlags flags;  // 0x0c (bit 4 = do not activate)
};
YS_CHECK_OFFSET(YsMission2dHead, flags, 0xc);

struct YsMissionParts {
    u32 id;                    // 0x000
    u32 flags;                 // 0x004 bit 0 = 2d parts active, bit 1 = deactivate pending
    u8 pad_0x8[0x40];
    u32 bar;                   // 0x048 image data bar handle
    u8 pad_0x4c[0x70];
    YsMissionTimer timer[1];   // 0x0bc
    YsMissionCount count[3];   // 0x0e8
    YsMissionGauge gauge[3];   // 0x190
    YsMissionWatch watch[1];   // 0x22c
    YsMissionCombo combo[1];   // 0x260
    u8 pad_0x2a0[4];
    YsMission2dHead* part2d[9]; // 0x2a4 parts set up by init_mission2d
    s32 part2d_count;          // 0x2c8
};
YS_CHECK_OFFSET(YsMissionParts, timer, 0xbc);
YS_CHECK_OFFSET(YsMissionParts, count, 0xe8);
YS_CHECK_OFFSET(YsMissionParts, gauge, 0x190);
YS_CHECK_OFFSET(YsMissionParts, watch, 0x22c);
YS_CHECK_OFFSET(YsMissionParts, combo, 0x260);
YS_CHECK_OFFSET(YsMissionParts, flags, 0x4);
YS_CHECK_OFFSET(YsMissionParts, bar, 0x48);
YS_CHECK_OFFSET(YsMissionParts, part2d, 0x2a4);
YS_CHECK_OFFSET(YsMissionParts, part2d_count, 0x2c8);

// Parameter block passed to the init functions (a1 of YS__MISSION__start_timer and friends).
struct YsMissionPartParam {
    u32 field_0;               // 0x00
    u32 field_4;               // 0x04 initial gauge value; first set_param argument
    u32 field_8;               // 0x08
    u32 field_c;               // 0x0c
    u16 image;                 // 0x10 image index + 1 in the mission bar, 0 = none
    u8 field_12;               // 0x12
    u8 slot;                   // 0x13 index of the part to set up
};
YS_CHECK_OFFSET(YsMissionPartParam, image, 0x10);
YS_CHECK_OFFSET(YsMissionPartParam, field_4, 0x4);
YS_CHECK_OFFSET(YsMissionPartParam, slot, 0x13);

// YS::STOP data (this of YS::STOP): flag word built from up to four active stop kinds.
struct YsStopEntry {
    u32 kind;                  // 0x0 0 = free
    f32 time;                  // 0x4 counts down; the entry ends at 0
};
struct YsStopData {
    u16 flags;                 // 0x00 bit 0 = is_stop
    u8 pad_0x2[2];
    YsStopEntry entry[4];      // 0x04
};
YS_CHECK_OFFSET(YsStopData, entry, 0x4);
typedef char check_YsStopData_size[(sizeof(YsStopData) == 0x24) ? 1 : -1];

// Entry of the stop kind table (found by bsearch on the kind).
struct YsStopKind {
    u16 kind;                  // 0x0
    u16 flags;                 // 0x2 or-ed into YsStopData::flags
};
// Stop kind table at D_01d5ba9c.
struct YsStopKindTable {
    u32 field_0;               // 0x0
    u32 count;                 // 0x4
    u8 entries[4];             // 0x8 count YsStopKind entries
};
YS_CHECK_OFFSET(YsStopKind, flags, 0x2);
YS_CHECK_OFFSET(YsStopKindTable, count, 0x4);
YS_CHECK_OFFSET(YsStopKindTable, entries, 0x8);

// Record returned by func_001ba158 (cleared by YS::HE_COLOSSEUM::Start).
struct YsColosseumRecord {
    u32 field_0;               // 0x00
    u32 field_4;               // 0x04 sum of the counts added by colosseum_prize_appear
    s32 field_8;               // 0x08
    u32 field_c;               // 0x0c
    u32 field_10;              // 0x10
    u32 field_14;              // 0x14
    u32 field_18;              // 0x18
};
YS_CHECK_OFFSET(YsColosseumRecord, field_4, 0x4);
YS_CHECK_OFFSET(YsColosseumRecord, field_c, 0xc);
YS_CHECK_OFFSET(YsColosseumRecord, field_14, 0x14);
YS_CHECK_OFFSET(YsColosseumRecord, field_18, 0x18);

// YS::ENEMYBASE game object: a YsU1bObj (unit_001b2780_obj.h) with the unit group it belongs to.
struct YsEnemyBaseGroup {
    u8 pad_0x0[0x818];
    u32 unit_group;            // 0x818 YS::UNIT_GROUP, 0 = none (leave_enemy / dead_enemy)
};
YS_CHECK_OFFSET(YsEnemyBaseGroup, unit_group, 0x818);
