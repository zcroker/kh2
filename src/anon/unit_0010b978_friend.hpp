/*
 * The party member base class (kn::Friend) as seen by its accessors: its magic object, area
 * buffer, object and effect observers and the enemy vector used for enemy search. Used by
 * unit_0010b978.cpp and unit_0010dee8.cpp.
 */
#ifndef UNIT_0010B978_FRIEND_HPP
#define UNIT_0010B978_FRIEND_HPP
#include "../common/types.h"
#include "../yasui/libys/obj_obj.h"
#include "../yasui/libys/target_obj.h"
#include <stddef.h>

// kn::Friend object fields used by unit 0x0010b978 (accessors kn__Friend__*).
struct FriendObj10b978 : YsObj {
    u8 pad_0x9b4[0x40];
    YsTarget target;   // 0x9f4
    u8 pad_0xa08[0x148];
    u32 magic;                   // 0xb50 freed with YS::MAGIC::Delete
    u32 area_buf;                // 0xb54 freed with AREA::Free
    u32 obj_observer;            // 0xb58 kn::ObjObserver
    u32 effect_observer;         // 0xb5c kn::EffectObserver
    void* field_b60;             // 0xb60 object with vtable
    u8 pad_0xb64[0x14];
    s32 field_b78;               // 0xb78
    u32 flags_b7c;               // 0xb7c
    u8 field_b80[0xbb0 - 0xb80]; // 0xb80
    u8 enemy_vec[0xc30 - 0xbb0]; // 0xbb0 getEnemyVec (size unknown)
    s16 command_kind;               // 0xc30 command kind
    s16 field_c32;               // 0xc32
    u8 field_c34;                // 0xc34
    u8 field_c35;                // 0xc35
    u8 pad_0xc36[0x2];
    YsTarget cmd_target; // 0xc38 copy of target
    f32 field_c4c;               // 0xc4c
    u32 field_c50;               // 0xc50
    u32 action_history[3];       // 0xc54 newest first (kn_friend_push_action_history)
    u8 pad_0xc60[0x8];
    u8* cmd_atk;               // 0xc68 command attack data
};
typedef char check_f10b978_9f4[(offsetof(FriendObj10b978, target) == 0x9f4) ? 1 : -1];
typedef char check_f10b978_b50[(offsetof(FriendObj10b978, magic) == 0xb50) ? 1 : -1];
typedef char check_f10b978_b58[(offsetof(FriendObj10b978, obj_observer) == 0xb58) ? 1 : -1];
typedef char check_f10b978_b60[(offsetof(FriendObj10b978, field_b60) == 0xb60) ? 1 : -1];
typedef char check_f10b978_b78[(offsetof(FriendObj10b978, field_b78) == 0xb78) ? 1 : -1];
typedef char check_f10b978_b7c[(offsetof(FriendObj10b978, flags_b7c) == 0xb7c) ? 1 : -1];
typedef char check_f10b978_b80[(offsetof(FriendObj10b978, field_b80) == 0xb80) ? 1 : -1];
typedef char check_f10b978_bb0[(offsetof(FriendObj10b978, enemy_vec) == 0xbb0) ? 1 : -1];
typedef char check_f10b978_c30[(offsetof(FriendObj10b978, command_kind) == 0xc30) ? 1 : -1];
typedef char check_f10b978_c35[(offsetof(FriendObj10b978, field_c35) == 0xc35) ? 1 : -1];
typedef char check_f10b978_c38[(offsetof(FriendObj10b978, cmd_target) == 0xc38) ? 1 : -1];
typedef char check_f10b978_c4c[(offsetof(FriendObj10b978, field_c4c) == 0xc4c) ? 1 : -1];
typedef char check_f10b978_c54[(offsetof(FriendObj10b978, action_history) == 0xc54) ? 1 : -1];
typedef char check_f10b978_c68[(offsetof(FriendObj10b978, cmd_atk) == 0xc68) ? 1 : -1];
#endif
