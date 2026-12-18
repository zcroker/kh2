/*
 * System overview (header): Layout of the YI::SPRITE object used by the functions in
 *   unit_00237068.cpp. Names come from the setter/getter that uses each field; unclear fields are
 *   named by offset.
 * Used by: src/anon/unit_00237068.cpp.
 * Types: YiSprGroupEnt, YiSprGroupIdx, YiSprite.
 */
// Layout of the YI::SPRITE object used by the functions in unit_00237068.cpp.
// Names come from the setter/getter that uses each field; unclear fields are named by offset.
#ifndef UNIT_00237068_STRUCTS_HPP
#define UNIT_00237068_STRUCTS_HPP
#include "../common/types.h"
#include <stddef.h>

#define U237068_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// One 20-byte group rectangle entry (SetGroupX/Y/W/H/WH).
struct YiSprGroupEnt {
    s32 x;   // +0x00
    s32 y;   // +0x04
    s32 x2;  // +0x08  x + width
    s32 y2;  // +0x0c  y + height
    u32 field_10;
};

// Group index entry: first entry index and entry count.
struct YiSprGroupIdx {
    u16 base;
    u16 count;
};

struct YiSprite {
    u32 vt;                   // +0x00
    void* field_4;            // +0x04
    YiSprGroupEnt* ents;      // +0x08
    YiSprGroupIdx* groups;    // +0x0c
    u32 flags;                // +0x10
    YiSprGroupEnt* cur_ents;  // +0x14  ents + groups[cur_group].base
    u32 cur_count;            // +0x18  groups[cur_group].count
    f32 rot_m00;              // +0x1c
    f32 rot_m01;              // +0x20
    f32 rot_m10;              // +0x24
    f32 rot_m11;              // +0x28
    f32 scale_xy;             // +0x2c  scale.x * scale.y
    f32 scale_xz;             // +0x30  scale.x * scale.z
    s32 field_34;             // +0x34
    s32 field_38;             // +0x38
    s32 group_count;          // +0x3c
    s32 field_40;             // +0x40
    f32 speed;                // +0x44
    f32 time;                 // +0x48
    u8 pad_4c[4];             // +0x4c
    s32 fade_state;           // +0x50
    f32 fade_t;               // +0x54
    f32 fade_dur;             // +0x58
    f32 fade_wait;            // +0x5c
    s32 fade_dur_init;        // +0x60
    s32 fade_wait_init;       // +0x64
    s32 cur_group;            // +0x68
    f32 fade_out;             // +0x6c
    f32 rot_x;                // +0x70
    f32 rot_y;                // +0x74
    f32 rot_z;                // +0x78
    f32 scale_x;              // +0x7c
    f32 scale_y;              // +0x80
    f32 scale_z;              // +0x84
    u32 color;                // +0x88
    u32 field_8c;             // +0x8c
    u32 field_90;             // +0x90
    u32 field_94;             // +0x94
    u32 field_98;             // +0x98
    u32 draw_z;               // +0x9c
};

U237068_CHECK(YiSprite, ents, 0x8);
U237068_CHECK(YiSprite, groups, 0xc);
U237068_CHECK(YiSprite, cur_ents, 0x14);
U237068_CHECK(YiSprite, rot_m00, 0x1c);
U237068_CHECK(YiSprite, scale_xy, 0x2c);
U237068_CHECK(YiSprite, group_count, 0x3c);
U237068_CHECK(YiSprite, fade_state, 0x50);
U237068_CHECK(YiSprite, fade_dur_init, 0x60);
U237068_CHECK(YiSprite, cur_group, 0x68);
U237068_CHECK(YiSprite, rot_x, 0x70);
U237068_CHECK(YiSprite, scale_x, 0x7c);
U237068_CHECK(YiSprite, color, 0x88);
U237068_CHECK(YiSprite, draw_z, 0x9c);
typedef char check_size_YiSprite[(sizeof(YiSprite) == 0xa0) ? 1 : -1];
typedef char check_size_YiSprGroupEnt[(sizeof(YiSprGroupEnt) == 20) ? 1 : -1];

#endif
