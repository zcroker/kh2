/*
 * System overview (header): Struct views used by unit_00295d28.cpp (Tz::JmReport / Tz::JmStory).
 * Used by: src/anon/unit_00295d28.cpp.
 * Types: JmSpriteSeq, JmLayoutHead.
 */
#ifndef UNIT_00295D28_STRUCTS_HPP
#define UNIT_00295D28_STRUCTS_HPP
// Struct views used by unit_00295d28.cpp (Tz::JmReport / Tz::JmStory).
#include "../common/types.h"
#include <stddef.h>

// YI::SEQUENCE member of a dk::Sprite (at sprite+0x18); only one field is known.
struct JmSpriteSeq {
    u8 pad_0[0xb8];
    u32 flags_b8;   // 0xb8 bit 3 set after dk::Sprite::create
};
typedef char check_JmSpriteSeq_flags_b8[(offsetof(JmSpriteSeq, flags_b8) == 0xb8) ? 1 : -1];

// Layout object returned by func_0023f1b0 (see SprInfo878, TzLayoutHead).
struct JmLayoutHead {
    u8 pad_0[0x28];
    s32 image_freeze;   // 0x28 passed to func_00236ca8
};
typedef char check_JmLayoutHead_field_28[(offsetof(JmLayoutHead, image_freeze) == 0x28) ? 1 : -1];

#endif
