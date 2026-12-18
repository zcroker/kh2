/*
 * Table of the simple status window in the menus (Tz::SimpleStat): 6-byte entries at
 * simple_stat_table with the sequences used for the fade-out and compared with the sprite's
 * animation. Used by unit_0027e920.cpp and unit_0027e6e0.cpp.
 */
#pragma once
// Tz::SimpleStat table at simple_stat_table (6-byte entries, indexed by simple_stat_index).
#include "../common/types.h"
#include <stddef.h>

struct SimpleStatEnt {
    s16 field_0;            // 0x0
    s16 fade_out_seq;            // 0x2 sequence passed to func_0028dac8 by Tz::SimpleStat fade out
    s16 field_4;            // 0x4 sequence compared with the sprite's anim
};
typedef char check_SimpleStatEnt_field_4[(offsetof(SimpleStatEnt, field_4) == 0x4) ? 1 : -1];
typedef char check_SimpleStatEnt_size[(sizeof(SimpleStatEnt) == 6) ? 1 : -1];
