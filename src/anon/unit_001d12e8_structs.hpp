/*
 * System overview (header): Struct views used by src/anon/unit_001d12e8.cpp (YS::SORA command and
 *   voice handlers).
 * Used by: src/anon/unit_001d12e8.cpp.
 * Types: YsSoraObj1d1.
 */
// Struct views used by src/anon/unit_001d12e8.cpp (YS::SORA command and voice handlers).
#pragma once
#include "../common/types.h"
#include <stddef.h>
#include "../yasui/libys/player_obj.h"   // YsPlayerObj (0xb68 bytes)

// YS::SORA: a YS::PLAYER plus its own fields.
struct YsSoraObj1d1 {
    YsPlayerObj base;       // 0x000
    u32 summon_effect;          // 0xb68 effect from ryj::PAX::start (summon_invoke)
};
typedef char check_YsSoraObj1d1_field_b68[(offsetof(YsSoraObj1d1, summon_effect) == 0xb68) ? 1 : -1];
