/*
 * System overview (header): YS::PRIZEEFFECT object as seen by unit_001c7148.cpp (W1972Obj in that
 *   file is another view).
 * Used by: src/anon/unit_001c7148.cpp.
 * Types: YsPrizeEffect.
 */
#pragma once
// YS::PRIZEEFFECT object as seen by unit_001c7148.cpp (W1972Obj in that file is another view).
#include "../common/types.h"
#include <stddef.h>

struct YsPrizeEffect {
    f32 pos[4];         /* 0x00 */
    u32 phase_fn;       /* 0x10 current phase callback */
    u8 pad_14[2];
    u8 alpha;           /* 0x16 */
    u8 pad_17[0x11];
    u32 flags;          /* 0x28 */
    u8 pad_2c[4];
    f32 dir[4];         /* 0x30 dir[3] (0x3c) is the orbit radius; check_get needs dir[1] > 0 */
    f32 timer;          /* 0x40 */
    u8 field_44;        /* 0x44 nonzero: check_get may hand the prize over */
    u8 countdown;       /* 0x45 */
    u8 pad_46[2];
    u32 target;         /* 0x48 object handle */
    f32* prize_param;      /* 0x4c [1] is a height offset */
    void* owner;        /* 0x50 object with a vtable */
};
typedef char check_YsPrizeEffect_alpha[(offsetof(YsPrizeEffect, alpha) == 0x16) ? 1 : -1];
typedef char check_YsPrizeEffect_flags[(offsetof(YsPrizeEffect, flags) == 0x28) ? 1 : -1];
typedef char check_YsPrizeEffect_dir[(offsetof(YsPrizeEffect, dir) == 0x30) ? 1 : -1];
typedef char check_YsPrizeEffect_countdown[(offsetof(YsPrizeEffect, countdown) == 0x45) ? 1 : -1];
typedef char check_YsPrizeEffect_owner[(offsetof(YsPrizeEffect, owner) == 0x50) ? 1 : -1];
