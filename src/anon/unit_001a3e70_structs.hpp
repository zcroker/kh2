/*
 * System overview (header): Field layouts for the YS attack objects in unit_001a3e70.cpp: the track
 *   attack (vtable 0x350758) and YS::ATTACK_MAGIC (vtable 0x350778, 0x140 bytes). Both start with
 *   YS::ATTACK (YsAttack, 0xc4).
 * Used by: src/anon/unit_001a3e70.cpp.
 * Types: YsAttackTrack, YsAtkReaction, YsAttackMagic, YsColElem.
 */
#pragma once
// Field layouts for the YS attack objects in unit_001a3e70.cpp: the track attack (vtable 0x350758)
// and YS::ATTACK_MAGIC (vtable 0x350778, 0x140 bytes). Both start with YS::ATTACK (YsAttack, 0xc4).
// Only offsets seen in that file are named; names say how the code uses a field.

#include "../common/types.h"
#include "unit_0018d050_structs.hpp"
#include <stddef.h>

// Track attack: one collision per tracked point (make_work 0x1a40d0).
struct YsAttackTrack {
    YsAttack base;              // 0x000
    u32 id;                     // 0x0c4 collision element id
    s32 count;                  // 0x0c8 tracked points this frame
    s32 field_cc;               // 0x0cc
    f32 pts[32][4];             // 0x0d0 tracked points (quadwords)
    u32* owner_slot;            // 0x2d0 cleared (*owner_slot = 0) by the destructor
};
typedef char check_YsAttackTrack_id[(offsetof(YsAttackTrack, id) == 0xc4) ? 1 : -1];
typedef char check_YsAttackTrack_owner_slot[(offsetof(YsAttackTrack, owner_slot) == 0x2d0) ? 1 : -1];

// Sub-object at YS::ATTACK_MAGIC +0x110 (set_reaction_command; built by 0x1a4530).
struct YsAtkReaction {
    u32 command;                // 0x00 set_reaction_command arg
    u32 target;                 // 0x04 copy of the attack's field_c
    u32 field_8;                // 0x08 set_reaction_command arg; 0 at construction
    f32 field_c;                // 0x0c
    f32 field_10;               // 0x10 field_c when the given value is not > 0
    u8 pad_14[0xc];
    f32 vec[4];                 // 0x20 zero at construction
};
typedef char check_YsAtkReaction_vec[(offsetof(YsAtkReaction, vec) == 0x20) ? 1 : -1];
typedef char check_YsAtkReaction_size[(sizeof(YsAtkReaction) == 0x30) ? 1 : -1];

// YS::ATTACK_MAGIC (0x140 bytes, YS::ATTACK_MAGIC::dup allocates 320).
struct YsAttackMagic {
    YsAttack base;              // 0x000; flags bit 0x20 = line (set_line), 0x100 set by the ctor
    void* effect;               // 0x0c4
    union {
        u32 bits;
        f32 f;
    } time;                     // 0x0c8 set_time stores integer 0 and reads it back as a float
    f32 time_max;               // 0x0cc
    f32 size_start_x;           // 0x0d0 size_x when not given
    f32 size_start_y;           // 0x0d4 size_y when not given
    u8 pad_d8[8];
    f32 line_start[4];          // 0x0e0 set_line a (also the position)
    f32 line_end[4];            // 0x0f0 set_line b
    f32 size_x;                 // 0x100 set_size
    f32 size_y;                 // 0x104 set_size (size_x when not > 0)
    u8 pad_108[8];
    YsAtkReaction reaction;     // 0x110
};
typedef char check_YsAttackMagic_time[(offsetof(YsAttackMagic, time) == 0xc8) ? 1 : -1];
typedef char check_YsAttackMagic_line_start[(offsetof(YsAttackMagic, line_start) == 0xe0) ? 1 : -1];
typedef char check_YsAttackMagic_size_x[(offsetof(YsAttackMagic, size_x) == 0x100) ? 1 : -1];
typedef char check_YsAttackMagic_reaction[(offsetof(YsAttackMagic, reaction) == 0x110) ? 1 : -1];
typedef char check_YsAttackMagic_size[(sizeof(YsAttackMagic) == 0x140) ? 1 : -1];

// Collision element walked by YS::OBJ::each_collision.
struct YsColElem {
    u8 id;                      // 0x00
    u8 field_1;                 // 0x01
    u16 field_2;                // 0x02
};
