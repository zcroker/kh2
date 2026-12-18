/*
 * System overview: missions and their on-screen parts, field layout only.
 * What it models: YS::MISSION (current mission id, flags, the mission info record, image bar,
 * camera blocks, the unit script, state, completion id and the score), the mission info table
 * row (YsMissionInfo: option bits, information window, type, help bar, sound), and the HUD parts
 * built on YS::MISSION2D (timer, counter, gauge, watch, combo counter, Limit gauge).
 * Main structs: YsMission, YsMissionInfo, YsMission2D, YsMissionGauge. Code in mission.cpp.
 */
#pragma once

#include "../../common/types.h"

#ifndef YS_CHECK_OFFSET
#define YS_OFFSETOF(T, f) ((u32)&((T*)0)->f)
#define YS_CHECK_OFFSET(T, f, off) typedef char check_##T##_##f[(YS_OFFSETOF(T, f) == (off)) ? 1 : -1]
#endif

// Word 0xc of every mission 2d part: bit 0 = part in use.
union YsMissionPartFlags {
    u32 word;  // whole flags word
    struct {
        u32 on : 1;  // 1 = part in use
        u32 rest : 31;  // remaining flag bits
    } bits;
};

// YS::MISSION2D (0x2c bytes, vtable ys_mission2d_vtable): base of the on-screen mission parts
// (MISSION_TIMER, MISSION_COUNT, MISSION_GAUGE, MISSION_WATCH, COMBOCOUNTER, YS::LIMIT gauge).
// Old views: Mission2D (unit_001d14e0, now a subclass view), Mission2D320 (unit_00320528),
// YsMission2dHead (unit_001d7458). Members that views typed differently are unions.
struct YsMission2D {
    union {                             // 0x00
        void* vt;  // vtable pointer (ys_mission2d_vtable family)
        u32 vtbl;                       // stored as a plain word (old Mission2D320::vt_word, YsMission2dHead::vtbl)
    };
    union {                             // 0x04 nonzero: the on-screen part exists; set_image output
        u32 field_4;                    //   (old YsLimitGauge::image[0])
        void* field_4p;                 //   stored as a pointer in one place (unit_00320528)
    };
    u32 field_8;                        // 0x08 (old YsLimitGauge::image[1]); outside a union: unit_00320528's
                                        //   store order needs its own alias set
    union {
        u8 sub_c[0x20];                 // 0x0c sub-object built by func_00320400
        struct {
            union {                     // 0x0c 1: in use, 4: shown, 8: warning, 0x10: disabled / do not activate
                YsMissionPartFlags flags;  // bit-field view of the flags word
                u32 flags_w;            // plain word (old Mission2D::flags, YsLimitGauge::field_c)
            };
            s32 field_10;               // 0x10 -1 = none
            s32 field_14;               // 0x14
            s32 max;                    // 0x18 upper clamp of the value, divisor of the gauge ratios
            s32 field_1c;               // 0x1c
            u32 field_20;               // 0x20
            u32 field_24;               // 0x24
            void* field_28;             // 0x28
        };
    };
};
YS_CHECK_OFFSET(YsMission2D, field_4, 0x4);
YS_CHECK_OFFSET(YsMission2D, field_8, 0x8);
YS_CHECK_OFFSET(YsMission2D, sub_c, 0xc);
YS_CHECK_OFFSET(YsMission2D, flags, 0xc);
YS_CHECK_OFFSET(YsMission2D, field_10, 0x10);
YS_CHECK_OFFSET(YsMission2D, max, 0x18);
YS_CHECK_OFFSET(YsMission2D, field_28, 0x28);
typedef char check_YsMission2D_size[(sizeof(YsMission2D) == 0x2c) ? 1 : -1];

// YS::MISSION_GAUGE (0x34 bytes, vtable ys_mission_gauge_vtable): three at YS::MISSION+0x190,
// one in YS::LIMIT at 0xa8. Old views: YsMissionGauge (unit_001d7458_mission.hpp), YsLimitGauge
// (unit_001b2780_obj.h, 0x30: it did not cover field_30).
struct YsMissionGauge : YsMission2D {
    f32 value;                          // 0x2c current value (SetGauge adds to it)
    u32 field_30;                       // 0x30 cleared by the YS::MISSION constructor
};
YS_CHECK_OFFSET(YsMissionGauge, value, 0x2c);
YS_CHECK_OFFSET(YsMissionGauge, field_30, 0x30);
typedef char check_YsMissionGauge_size[(sizeof(YsMissionGauge) == 0x34) ? 1 : -1];

// Memory layout of a YS::MISSION object (the one at ys_mission_work) and of the mission table entry it
// points at, as seen from mission.cpp. Only the fields mission.cpp touches are named.

// Mission table entry (YS::MISSION::info).
struct YsMissionInfo {
    u8 pad_0x0[4];
    u16 flags;         // 0x04 option bits (IsNoExp = 0x400, 2d = 0x4, ...)
    u16 information;   // 0x06 information window id (ShowInformation)
    u8 type;           // 0x08 mission type
    u8 pad_0x9[3];
    u8 help;           // 0x0c help bar index + 1 (ShowHelp), 0 = none
    u8 snd;            // 0x0d sound played on complete, 0 = none
    u8 field_e;        // 0x0e
    u8 pad_0xf[5];
    u32 complete_se;      // 0x14 passed to YS__MISSION__play_se_if by complete
    u32 field_18;      // 0x18 passed to YS__MISSION__play_se_if by func_001bb768
};
YS_CHECK_OFFSET(YsMissionInfo, flags, 0x4);
YS_CHECK_OFFSET(YsMissionInfo, information, 0x6);
YS_CHECK_OFFSET(YsMissionInfo, type, 0x8);
YS_CHECK_OFFSET(YsMissionInfo, help, 0xc);
YS_CHECK_OFFSET(YsMissionInfo, snd, 0xd);
YS_CHECK_OFFSET(YsMissionInfo, field_e, 0xe);
YS_CHECK_OFFSET(YsMissionInfo, complete_se, 0x14);
YS_CHECK_OFFSET(YsMissionInfo, field_18, 0x18);

// 28-byte block at 0x4c, 0x68, 0x84 and 0xa0, filled by YS__MISSION_CAMERA__set from mission code.
struct YsMissionSub {
    u32 field_0;
    u32 field_4;
    u8 pad_0x8[4];
    u32 field_c;
    u8 pad_0x10[4];
    u32 field_14;
    u8 pad_0x18[4];
};
YS_CHECK_OFFSET(YsMissionSub, field_4, 0x4);
YS_CHECK_OFFSET(YsMissionSub, field_c, 0xc);
YS_CHECK_OFFSET(YsMissionSub, field_14, 0x14);
typedef char check_YsMissionSub_size[(sizeof(YsMissionSub) == 0x1c) ? 1 : -1];

struct YsMission {
    u32 id;                  // 0x000 current mission id (GetCurrentId)
    u32 flags;               // 0x004 (0x4 ended, 0x10 post-end)
    YsMissionInfo* info;     // 0x008 mission info record of the current mission
    u8 field_c[0x3c];        // 0x00c passed to the mission camera
    u32 bar;                 // 0x048 image data bar handle
    YsMissionSub field_4c;   // 0x04c
    YsMissionSub field_68;   // 0x068 (also passed to the mission camera)
    YsMissionSub field_84;   // 0x084
    YsMissionSub field_a0;   // 0x0a0 (also passed to the mission camera)
    u8 pad_0xbc[4];
    u8 pad_0xc0[0xd0];
    u8 field_190[0x9c];      // 0x190 three 52-byte objects with a vtable
    u8 pad_0x22c[0x34];
    u8 field_260[0x40];      // 0x260 one 64-byte object with a vtable
    u8 pad_0x2a0[0x2c];
    s32 script;              // 0x2cc unit script id (< 0: none), stopped by end
    u8 pad_0x2d0[8];
    u32 state;               // 0x2d8 (2, 4)
    u32 complete_id;         // 0x2dc id passed to complete
    u32 complete_arg;        // 0x2e0 arg passed to complete
    u32 score;               // 0x2e4 YS::MISSION_SCORE starts here
    u32 score_bar[2];        // 0x2e8 score image handles (passed with bar to the score draw)
    u32 score_flags;         // 0x2f0 score state bits (bit 2 tested)
    u8 pad_0x2f4[0x234];
    u32 mission_flags;           // 0x528 bits set/cleared by YS__MISSION__set_flags528/YS__MISSION__clear_flags528
    u32 count_warning_se;    // 0x52c sound id played as the count warning, 0 = none (set by mission script)
    f32 drive_rate;           // 0x530 drive gauge rate for this mission (set by mission script)
};
YS_CHECK_OFFSET(YsMission, info, 0x8);
YS_CHECK_OFFSET(YsMission, bar, 0x48);
YS_CHECK_OFFSET(YsMission, script, 0x2cc);
YS_CHECK_OFFSET(YsMission, state, 0x2d8);
YS_CHECK_OFFSET(YsMission, field_4c, 0x4c);
YS_CHECK_OFFSET(YsMission, field_68, 0x68);
YS_CHECK_OFFSET(YsMission, field_84, 0x84);
YS_CHECK_OFFSET(YsMission, field_a0, 0xa0);
YS_CHECK_OFFSET(YsMission, field_190, 0x190);
YS_CHECK_OFFSET(YsMission, field_260, 0x260);
YS_CHECK_OFFSET(YsMission, state, 0x2d8);
YS_CHECK_OFFSET(YsMission, complete_id, 0x2dc);
YS_CHECK_OFFSET(YsMission, score, 0x2e4);
YS_CHECK_OFFSET(YsMission, score_bar, 0x2e8);
YS_CHECK_OFFSET(YsMission, score_flags, 0x2f0);
YS_CHECK_OFFSET(YsMission, mission_flags, 0x528);
YS_CHECK_OFFSET(YsMission, count_warning_se, 0x52c);
YS_CHECK_OFFSET(YsMission, drive_rate, 0x530);
