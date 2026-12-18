/*
 * System overview (header): YS::OBJ layout as seen through raw offsets in unit_00183088.cpp
 *   (movement, ground and path helpers, YS::WEAPON constructor). Only the fields that
 *   unit_00183088.cpp touches are named; the rest is padding.
 * Used by: src/anon/unit_00183088.cpp.
 * Types: YsMoveCtl, YsMoveObj.
 */
#ifndef UNIT_00183088_OBJ_H
#define UNIT_00183088_OBJ_H
// YS::OBJ layout as seen through raw offsets in unit_00183088.cpp (movement, ground and path helpers,
// YS::WEAPON constructor). Only the fields that unit_00183088.cpp touches are named; the rest is padding.
#include "../common/types.h"
#include "../yasui/libys/obj_obj.h"

#define YS_MOVE_OFFSETOF(T, f) ((u32)&((T*)0)->f)
#define YS_MOVE_CHECK(T, f, off) typedef char check_##T##_##f[(YS_MOVE_OFFSETOF(T, f) == (off)) ? 1 : -1]

// Controller object at YsMoveObj.ctl (0x0c); called through its vtable.
struct YsMoveCtl {
    void** vt;             // 0x00
    u32 field_4;           // 0x04
    u32 flags_8;           // 0x08 bit 0 and bit 5 tested
};

struct YsMoveObj : YsObj {
    u8 pad_0x9b4[0x40];
    u8* owner;             // 0x9f4 YS::WEAPON owner
    u32 weapon_effect;         // 0x9f8
    u32 weapon_slot;         // 0x9fc
    u32 field_a00;         // 0xa00
};
YS_MOVE_CHECK(YsMoveObj, owner, 0x9f4);
YS_MOVE_CHECK(YsMoveObj, field_a00, 0xa00);

#endif
