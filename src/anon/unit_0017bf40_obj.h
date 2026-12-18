/*
 * System overview (header): Struct views used by unit_0017bf40.cpp (YS::COMMAND, YS::COMMAND_ELEM,
 *   YS::OBJ).
 * Used by: src/anon/unit_0017bf40.cpp.
 * Types: YsCommand17b, YsCommandElem17b, YsVec17b, YsObj17b.
 */
#ifndef UNIT_0017BF40_OBJ_H
#define UNIT_0017BF40_OBJ_H
// Struct views used by unit_0017bf40.cpp (YS::COMMAND, YS::COMMAND_ELEM, YS::OBJ).
#include "../common/types.h"
#include <stddef.h>

// YS::COMMAND: id, kind from the COMMAND_ELEM, flag word, then a 20-byte queue at 0x08.
struct YsCommand17b {
    u16 id;         // 0x00 command id (YS::COMMAND::set a1)
    u16 kind;       // 0x02 copied from YS::COMMAND_ELEM+0x04
    u32 flags;      // 0x04 bits 0-4 cleared by YS::COMMAND::clear
    u8 queue[20];   // 0x08 cleared by func_00190128 or copied whole
};
typedef char check_YsCommand17b_kind[(offsetof(YsCommand17b, kind) == 0x2) ? 1 : -1];
typedef char check_YsCommand17b_flags[(offsetof(YsCommand17b, flags) == 0x4) ? 1 : -1];
typedef char check_YsCommand17b_queue[(offsetof(YsCommand17b, queue) == 0x8) ? 1 : -1];

// YS::COMMAND_ELEM (returned by YS::COMMAND_ELEM::Get).
struct YsCommandElem17b {
    u8 pad_0[4];
    u16 kind;       // 0x04
};
typedef char check_YsCommandElem17b_kind[(offsetof(YsCommandElem17b, kind) == 0x4) ? 1 : -1];

// A 16-byte vector (x, y, z, w).
struct YsVec17b {
    f32 x, y, z, w;
};

// YS::OBJ fields used by the YS::ACTION_IDLE functions.
struct YsObj17b {
    u8 pad_0[0x10];
    YsVec17b pos;   // 0x010
    u8 pad_20[0x100 - 0x20];
    u32 field_100;  // 0x100
    u32 field_104;  // 0x104
    u32 flags;      // 0x108 (flags_108)
    u8 pad_10c[0x140 - 0x10c];
    u8 motion[0x20]; // 0x140 YS::MOTION member
    u32 flags_160;  // 0x160
};
typedef char check_YsObj17b_pos[(offsetof(YsObj17b, pos) == 0x10) ? 1 : -1];
typedef char check_YsObj17b_field_100[(offsetof(YsObj17b, field_100) == 0x100) ? 1 : -1];
typedef char check_YsObj17b_field_104[(offsetof(YsObj17b, field_104) == 0x104) ? 1 : -1];
typedef char check_YsObj17b_flags[(offsetof(YsObj17b, flags) == 0x108) ? 1 : -1];
typedef char check_YsObj17b_motion[(offsetof(YsObj17b, motion) == 0x140) ? 1 : -1];
typedef char check_YsObj17b_flags_160[(offsetof(YsObj17b, flags_160) == 0x160) ? 1 : -1];

#endif
