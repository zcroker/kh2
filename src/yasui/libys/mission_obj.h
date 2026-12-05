#pragma once

#include "../../common/types.h"
#include "party_obj.h"

// Memory layout of a YS::MISSION object (the one at D_01d48de8) and of the mission table entry it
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
    u32 field_14;      // 0x14 passed to YS__MISSION__play_se_if by complete
    u32 field_18;      // 0x18 passed to YS__MISSION__play_se_if by func_001bb768
};
YS_CHECK_OFFSET(YsMissionInfo, flags, 0x4);
YS_CHECK_OFFSET(YsMissionInfo, information, 0x6);
YS_CHECK_OFFSET(YsMissionInfo, type, 0x8);
YS_CHECK_OFFSET(YsMissionInfo, help, 0xc);
YS_CHECK_OFFSET(YsMissionInfo, snd, 0xd);
YS_CHECK_OFFSET(YsMissionInfo, field_e, 0xe);
YS_CHECK_OFFSET(YsMissionInfo, field_14, 0x14);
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
    YsMissionInfo* info;     // 0x008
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
    u32 score_bar[2];        // 0x2e8
    u32 score_flags;         // 0x2f0
    u8 pad_0x2f4[0x234];
    u32 field_528;           // 0x528 bits set/cleared by YS__MISSION__set_flags528/YS__MISSION__clear_flags528
    u32 count_warning_se;    // 0x52c
    f32 field_530;           // 0x530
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
YS_CHECK_OFFSET(YsMission, field_528, 0x528);
YS_CHECK_OFFSET(YsMission, count_warning_se, 0x52c);
YS_CHECK_OFFSET(YsMission, field_530, 0x530);
