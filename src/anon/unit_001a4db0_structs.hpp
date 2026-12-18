/*
 * System overview (header): Data layouts used by src/anon/unit_001a4db0.cpp (YS::PRIZE helpers).
 * Used by: src/anon/unit_001a4db0.cpp.
 * Types: YsPrizeEffect, YsMassEffectMgr, YsPrizeMgr.
 */
#pragma once
// Data layouts used by src/anon/unit_001a4db0.cpp (YS::PRIZE helpers).
#include <stddef.h>
#include "../common/types.h"
#include "../yasui/libys/player_obj.h"

// YS::PRIZEEFFECT record (the prize being picked up).
struct YsPrizeEffect {
    u8 pad_0x0[0x14];
    u8 kind;          // 0x14
    u8 pad_0x15[0x13];
    u32 flags;        // 0x28 bit 0 gates the mission gauge, bit 3 = drain
    u8 pad_0x2c[0x18];
    u8 lv;            // 0x44
};
YS_CHECK_OFFSET(YsPrizeEffect, kind, 0x14);
YS_CHECK_OFFSET(YsPrizeEffect, flags, 0x28);
YS_CHECK_OFFSET(YsPrizeEffect, lv, 0x44);

// YS::MASSEFFECT::MANAGER as seen from YS::PRIZE.
struct YsMassEffectMgr {
    u8 pad_0x0[0x34];
    u32 appear_num;     // 0x34 returned by YS::PRIZE::GetAppearNum
};
YS_CHECK_OFFSET(YsMassEffectMgr, appear_num, 0x34);

// YS::PRIZE manager (global ys_prize_instance).
struct YsPrizeMgr {
    u8 pad_0x0[0x9f4];
    YsMassEffectMgr* mass;  // 0x9f4 walked with YS::MASSEFFECT::MANAGER::each
};
YS_CHECK_OFFSET(YsPrizeMgr, mass, 0x9f4);
