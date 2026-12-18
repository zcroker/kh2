/*
 * Prize holder objects as seen by the prize code. YsPrizeHolder is a YS::OBJ-based object that
 * keeps prizes (YS::PRIZE_CA, the prize vacuum, and objects like it), with its flags word and a
 * YsPrizeList at +0x9f4; YsPrizeList counts the prizes that appear. YsPrizeEffect is the prize
 * effect object. Used by unit_001cc868.cpp and unit_001d9d00.cpp.
 */
#ifndef UNIT_001CC868_OBJ_H
#define UNIT_001CC868_OBJ_H
// Struct views used by unit_001cc868.cpp (YS::PRIZE_CA / YS::PRIZEEFFECT / YS::BTLOBJ).
#include "../common/types.h"
#include <stddef.h>

// Any object that starts with a vtable pointer (stored as a u32).
struct YsVtHead {
    u32 vt;  // 0x0
};

// List object at YS::PRIZE_CA+0x9f4.
struct YsPrizeList {
    u8 pad_0[0x34];
    u32 appear_num;  // 0x34: returned by YS::PRIZE_CA::GetAppearNum
};
typedef char check_YsPrizeList_appear_num[(offsetof(YsPrizeList, appear_num) == 0x34) ? 1 : -1];

// YS::OBJ-based object that holds prizes (YS::PRIZE_CA itself and the objects prizes fly to).
struct YsPrizeHolder {
    u8 pad_0[0x168];
    u32 flags_168;          // 0x168
    u8 pad_16c[0x588 - 0x16c];
    u32 flags;              // 0x588 (YS::OBJ flags_588)
    u8 pad_58c[0x9f4 - 0x58c];
    YsPrizeList* list;      // 0x9f4: prize list (iterated with func_001c16f0)
    u8 pad_9f8[0xac8 - 0x9f8];
    u32 prize_num;          // 0xac8: prizes left to scatter; +1 when one reaches the object
};
typedef char check_YsPrizeHolder_flags_168[(offsetof(YsPrizeHolder, flags_168) == 0x168) ? 1 : -1];
typedef char check_YsPrizeHolder_flags[(offsetof(YsPrizeHolder, flags) == 0x588) ? 1 : -1];
typedef char check_YsPrizeHolder_list[(offsetof(YsPrizeHolder, list) == 0x9f4) ? 1 : -1];
typedef char check_YsPrizeHolder_prize_num[(offsetof(YsPrizeHolder, prize_num) == 0xac8) ? 1 : -1];

// One prize effect (YS::PRIZEEFFECT element).
struct YsPrizeEffect {
    f32 pos[4];             // 0x00
    u32 phase;              // 0x10: phase callback
    u8 pad_14[0x28 - 0x14];
    u32 flags;              // 0x28: bit 0 = can be picked up, bit 2 set by Scatter
    u8 pad_2c[0x30 - 0x2c];
    f32 vel[4];             // 0x30
    f32 timer;              // 0x40: set to 120.0f by YS::PRIZE_KIND16::Appear
    u8 pad_44[0x48 - 0x44];
    u32 owner;              // 0x48: object the prize flies to (0 = free)
};
typedef char check_YsPrizeEffect_phase[(offsetof(YsPrizeEffect, phase) == 0x10) ? 1 : -1];
typedef char check_YsPrizeEffect_flags[(offsetof(YsPrizeEffect, flags) == 0x28) ? 1 : -1];
typedef char check_YsPrizeEffect_vel[(offsetof(YsPrizeEffect, vel) == 0x30) ? 1 : -1];
typedef char check_YsPrizeEffect_timer[(offsetof(YsPrizeEffect, timer) == 0x40) ? 1 : -1];
typedef char check_YsPrizeEffect_owner[(offsetof(YsPrizeEffect, owner) == 0x48) ? 1 : -1];

#endif
