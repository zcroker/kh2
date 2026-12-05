#ifndef UNIT_002EAF38_STRUCTS_HPP
#define UNIT_002EAF38_STRUCTS_HPP
// YS::OBJ (the player riding the skateboard) as seen through raw offsets in unit_002eaf38.cpp.
// Only fields this unit touches are named; everything else is padding.
#include "../common/types.h"
#include "../yasui/libys/obj_obj.h"

#define U2EAF38_OFFSETOF(T, f) ((u32)&((T*)0)->f)
#define U2EAF38_CHECK(T, f, off) typedef char check_##T##_##f[(U2EAF38_OFFSETOF(T, f) == (off)) ? 1 : -1]

// Current action object at TsSkateObj.action (0x0c); called through its vtable.
struct TsSkateAction {
    void** vt;                 // 0x00
    s32 id;                    // 0x04 action id (compared with the ids passed to change_action)
};

// YS::MOTION embedded at TsSkateObj.motion (0x140); passed to the YS__MOTION__* calls.
struct TsSkateMotion {
    u8 pad_0x0[0x14];
    s32 id;                    // 0x14 current motion id
    u8 pad_0x18[0x20 - 0x18];
    u32 flags;                 // 0x20
};

struct TsSkateObj : YsObj {
    u8 pad_0x9b4[0x190];
    s32 field_b44;             // 0xb44
    u8 pad_0xb48[0x4];
    s32 field_b4c;             // 0xb4c unit group id passed to YS__UNIT_GROUP__Search
};

U2EAF38_CHECK(TsSkateAction, id, 0x4);
U2EAF38_CHECK(TsSkateMotion, id, 0x14);
U2EAF38_CHECK(TsSkateMotion, flags, 0x20);
U2EAF38_CHECK(TsSkateObj, field_b44, 0xb44);
U2EAF38_CHECK(TsSkateObj, field_b4c, 0xb4c);

#endif
