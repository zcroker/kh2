// Layouts seen through raw offsets in unit_00113628.cpp (kn::FriendPersonality and what it points at).
#pragma once
#include "../common/types.h"
#include "../yasui/libys/obj_obj.h"
#include <stddef.h>

// Parameter block a FriendPersonality points at (+8).
struct FpParam {
    u8 pad_0x0[0x70];
    f32 field_70;
    f32 field_74;
    f32 field_78;
    f32 field_7c;
    u8 pad_0x80[0x28];
    s32 hop_param_num;   // count of 32-byte hop params
    s32 hop_param_off;   // byte offset of the hop param table from the block start
};
typedef char check_FpParam_70[(offsetof(FpParam, field_70) == 0x70) ? 1 : -1];
typedef char check_FpParam_78[(offsetof(FpParam, field_78) == 0x78) ? 1 : -1];
typedef char check_FpParam_a8[(offsetof(FpParam, hop_param_num) == 0xa8) ? 1 : -1];
typedef char check_FpParam_ac[(offsetof(FpParam, hop_param_off) == 0xac) ? 1 : -1];

// The Friend object (only the fields used here).
struct FpFriend : YsObj {
    u8 pad_0x9b4[0x40];
    u32 field_9f4[5];
};
typedef char check_FpFriend_9f4[(offsetof(FpFriend, field_9f4) == 0x9f4) ? 1 : -1];

// kn::FriendPersonality instance data. Pointers kept as u32 to keep the code as it was.
struct FpData {
    u32 vtbl;             // kn_friend_personality_vtable
    u32 obj;              // kn::Friend* (see setObj)
    u32 param;            // FpParam*
    s32 action_tbl_size;
    s32 action_tbl;
};
typedef char check_FpData_obj[(offsetof(FpData, obj) == 4) ? 1 : -1];
typedef char check_FpData_param[(offsetof(FpData, param) == 8) ? 1 : -1];
typedef char check_FpData_size[(offsetof(FpData, action_tbl_size) == 12) ? 1 : -1];
typedef char check_FpData_tbl[(offsetof(FpData, action_tbl) == 16) ? 1 : -1];
