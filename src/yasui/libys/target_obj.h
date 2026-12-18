/*
 * System overview: the target record (YS::TARGET, 0x14 bytes), field layout only.
 * What it models: who an object is aiming at: the target object and its extra words. The class
 * with its methods is in target.hpp. Embedded in battle objects (btlobj_obj.h, 0x9f4).
 * Main structs: YsTarget, YsTargetTail.
 */
#pragma once
// YS::TARGET field layout (0x14 bytes): the one shared definition of the record.
// The class with its methods is YS::TARGET in target.hpp (m_obj, m_4, m_8, m_id, m_10).
// Replaces the views FriendTarget10b978 (unit_0010b978_friend.hpp), YsTarget18f (unit_0018f140_structs.hpp),
// WmTarget / WmQuad (unit_002c53c8_obj.h).
#include "../../common/types.h"
#include <stddef.h>

// The four words after the object; worldmap copies them as one 16-byte block.
struct YsTargetTail {
    u32 v[4];
};

struct YsTarget {
    u32 obj;                // 0x00 target object (YS::TARGET::set_obj)
    union {                 // 0x04
        YsTargetTail tail;  // whole block (unit_002c53c8 copies it as a struct)
        struct {
            u32 field_4;    // 0x04
            u32 field_8;    // 0x08
            s32 id;         // 0x0c -1 when empty (unit_0018f140 compares it with 3)
            u32 field_10;   // 0x10
        };
    };
};
typedef char check_yst_tail[(offsetof(YsTarget, tail) == 0x4) ? 1 : -1];
typedef char check_yst_id[(offsetof(YsTarget, id) == 0xc) ? 1 : -1];
typedef char check_yst_10[(offsetof(YsTarget, field_10) == 0x10) ? 1 : -1];
typedef char check_yst_size[(sizeof(YsTarget) == 0x14) ? 1 : -1];
