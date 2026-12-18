/*
 * System overview: the townsperson object (YS::NPC), field layout only.
 * What it models: an NPC as npc.cpp uses it: its own fade, appeal zone id, the current and saved
 * routine action (YsNpcRtnAction, 0x60 bytes), option flag bits, the talk partner, a fade wait
 * counter and time parameters.
 * Also here: YsUnitGroup/YsUnitGroupData (NPC groups) and YsNpcFriendRtnParam.
 */
#pragma once
// YS::NPC object layout as seen through raw offsets in npc.cpp.
// Only fields that npc.cpp touches are named; everything else is padding.
#include <stddef.h>
#include "obj_obj.h"
#include "../../common/types.h"

struct YsNpcVObj { void** vt; };

// YS::NPC::RTN_ACTION (0x60 bytes). Two of them live in YS::NPC at 0xa40 and 0xaa0
// (both set up by npc_trap_rtn_action_clear in the constructor).
struct YsNpcRtnAction {
    s32 kind;           // 0x00 kind (3, 4, 5, 7 seen)
    u32 field_4;           // 0x04
    u32 motion_id;           // 0x08 motion number played during the action
    u8* target;           // 0x0c target object
    f32 field_10[4];       // 0x10
    void* zone;        // 0x20 zone record the action targets
    u8 change_dir;           // 0x24 rtn_change_dir (see npc.hpp)
    u8 pad_0x25[3];
    f32 box_ratio;          // 0x28 ratio compared with the target box to decide reached
    f32 field_2c;          // 0x2c
    u8 reached;           // 0x30 1 once the target was reached
    u8 timed;           // 0x31 1 = action ends on timer
    u8 pad_0x32[0x50 - 0x32];
    f32 timer;          // 0x50 action time
    u8 pad_0x54[0x60 - 0x54];
};


struct YsNpc : YsObj {
    u8 pad_0x9b4[0x4c];
    u8 lookat_after_fade;          // 0xa00 nonzero: run look-at once the turn fade ends
    u8 pad_0xa01[0x3];
    f32 turn_base;         // 0xa04 start yaw of the fade turn (yaw = turn_base + turn_delta * fade)
    f32 turn_delta;         // 0xa08 yaw change over the fade turn
    u8 pad_0xa0c[0x4];
    f32 lookat_target[4];      // 0xa10 look-at target position
    YsFade npc_fade;   // 0xa20 YS::FADE
    u8 pad_0xa28[0x8];
    s32 appeal_zone_id;         // 0xa30 current appeal zone id, 0 = none
    u8 pad_0xa34[0xc];
    YsNpcRtnAction rtn_action;   // 0xa40 (YS::NPC::get_rtn_action)
    YsNpcRtnAction saved_rtn_action;    // 0xaa0 saved copy of rtn_action
    f32 field_b00;         // 0xb00
    u32 option_flags[1];   // 0xb04 bit array (YS::NPC::set_option_flag)
    u8* talk_partner;         // 0xb08 other object
    s32 fade_wait;         // 0xb0c counter
    f32 time_param[9];     // 0xb10 (YS::NPC::set_time_param)
};

#define YSNPC_CHECK(T, f, o) typedef char check_##T##_##f[(offsetof(T, f) == (o)) ? 1 : -1]
YSNPC_CHECK(YsNpcRtnAction, target, 0xc);
YSNPC_CHECK(YsNpcRtnAction, zone, 0x20);
YSNPC_CHECK(YsNpcRtnAction, change_dir, 0x24);
YSNPC_CHECK(YsNpcRtnAction, box_ratio, 0x28);
YSNPC_CHECK(YsNpcRtnAction, reached, 0x30);
YSNPC_CHECK(YsNpcRtnAction, timed, 0x31);
YSNPC_CHECK(YsNpcRtnAction, timer, 0x50);
typedef char check_YsNpcRtnAction_size[(sizeof(YsNpcRtnAction) == 0x60) ? 1 : -1];
YSNPC_CHECK(YsNpc, lookat_after_fade, 0xa00);
YSNPC_CHECK(YsNpc, lookat_target, 0xa10);
YSNPC_CHECK(YsNpc, npc_fade, 0xa20);
YSNPC_CHECK(YsNpc, appeal_zone_id, 0xa30);
YSNPC_CHECK(YsNpc, rtn_action, 0xa40);
YSNPC_CHECK(YsNpc, saved_rtn_action, 0xaa0);
YSNPC_CHECK(YsNpc, field_b00, 0xb00);
YSNPC_CHECK(YsNpc, option_flags, 0xb04);
YSNPC_CHECK(YsNpc, talk_partner, 0xb08);
YSNPC_CHECK(YsNpc, fade_wait, 0xb0c);
YSNPC_CHECK(YsNpc, time_param, 0xb10);

// Data block at YsUnitGroup.data.
struct YsUnitGroupData {
    u8 pad_0x0[0xa];
    u16 entry_count;           // 0x0a passed to YS::NPC::RTN_ACTION::lot
};
YSNPC_CHECK(YsUnitGroupData, entry_count, 0xa);

// YS::UNIT_GROUP as YsObj.unit_group points at it.
struct YsUnitGroup {
    u32 field_0;           // 0x00
    u32 flags;             // 0x04 bit 3 tested by func_0018ae30
    YsUnitGroupData* data; // 0x08 group data (entries)
};
YSNPC_CHECK(YsUnitGroup, flags, 0x4);
YSNPC_CHECK(YsUnitGroup, data, 0x8);

// Parameter record given to npc_start_friend_rtn_action (a1).
struct YsNpcFriendRtnParam {
    u8 field_0;            // 0x00
    u8 type;               // 0x01 passed to YS::NPC::RTN_ACTION::param_type_to_motion_id
};
