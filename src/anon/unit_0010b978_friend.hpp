#ifndef UNIT_0010B978_FRIEND_HPP
#define UNIT_0010B978_FRIEND_HPP
#include "../common/types.h"
#include <stddef.h>

// YS::TARGET as embedded in kn::Friend (passed to YS::TARGET::set_obj; first word is the object).
struct FriendTarget10b978 {
    u32 obj;         // 0x00 target object
    u32 field_4[4];  // 0x04
};

// kn::Friend object fields used by unit 0x0010b978 (accessors kn__Friend__*).
struct FriendObj10b978 {
    u8 pad_0[0xc];
    u8* field_c;                 // 0x00c object whose word +4 == 1 blocks jump
    f32 field_10[4];             // 0x010 vector copied for prepare_jump
    u8 pad_20[0x100 - 0x20];
    s32 field_100;               // 0x100
    s32 field_104;               // 0x104
    u32 field_108;               // 0x108 bit 0x10000 set on jump
    u8 pad_10c[0x110 - 0x10c];
    f32 move_speed_1;            // 0x110 kn__Friend__getMoveSpeed(1)
    f32 move_speed_2;            // 0x114 kn__Friend__getMoveSpeed(2)
    f32 field_118;               // 0x118 jump height cap
    u8 pad_11c[0x140 - 0x11c];
    u8 motion[0x48c - 0x140];    // 0x140 YS::MOTION (start of, size unknown)
    s32 field_48c;               // 0x48c
    u8 pad_490[0x55c - 0x490];
    f32 field_55c;               // 0x55c angle (radians)
    u8 pad_560[0x5b0 - 0x560];
    f32 field_5b0;               // 0x5b0 height offset added by check_step_3_heights
    u8 pad_5b4[0x810 - 0x5b4];
    s32 field_810;               // 0x810 nonzero: check_step_3_heights returns 0
    u8 pad_814[0x9f4 - 0x814];
    FriendTarget10b978 target;   // 0x9f4
    u8 pad_a08[0xb50 - 0xa08];
    u32 magic;                   // 0xb50 freed with YS::MAGIC::Delete
    u32 area_buf;                // 0xb54 freed with AREA::Free
    u32 obj_observer;            // 0xb58 kn::ObjObserver
    u32 effect_observer;         // 0xb5c kn::EffectObserver
    void* field_b60;             // 0xb60 object with vtable
    u8 pad_b64[0xb78 - 0xb64];
    s32 field_b78;               // 0xb78
    u32 flags_b7c;               // 0xb7c
    u8 field_b80[0xbb0 - 0xb80]; // 0xb80
    u8 enemy_vec[0xc30 - 0xbb0]; // 0xbb0 getEnemyVec (size unknown)
    s16 field_c30;               // 0xc30 command kind
    s16 field_c32;               // 0xc32
    u8 field_c34;                // 0xc34
    u8 field_c35;                // 0xc35
    u8 pad_c36[2];
    FriendTarget10b978 cmd_target; // 0xc38 copy of target
    f32 field_c4c;               // 0xc4c
    u32 field_c50;               // 0xc50
    u32 action_history[3];       // 0xc54 newest first (kn_friend_push_action_history)
    u8 pad_c60[0xc68 - 0xc60];
    u8* field_c68;               // 0xc68 command attack data
};
typedef char check_f10b978_c[(offsetof(FriendObj10b978, field_c) == 0xc) ? 1 : -1];
typedef char check_f10b978_10[(offsetof(FriendObj10b978, field_10) == 0x10) ? 1 : -1];
typedef char check_f10b978_100[(offsetof(FriendObj10b978, field_100) == 0x100) ? 1 : -1];
typedef char check_f10b978_118[(offsetof(FriendObj10b978, field_118) == 0x118) ? 1 : -1];
typedef char check_f10b978_140[(offsetof(FriendObj10b978, motion) == 0x140) ? 1 : -1];
typedef char check_f10b978_48c[(offsetof(FriendObj10b978, field_48c) == 0x48c) ? 1 : -1];
typedef char check_f10b978_55c[(offsetof(FriendObj10b978, field_55c) == 0x55c) ? 1 : -1];
typedef char check_f10b978_9f4[(offsetof(FriendObj10b978, target) == 0x9f4) ? 1 : -1];
typedef char check_f10b978_b50[(offsetof(FriendObj10b978, magic) == 0xb50) ? 1 : -1];
typedef char check_f10b978_b58[(offsetof(FriendObj10b978, obj_observer) == 0xb58) ? 1 : -1];
typedef char check_f10b978_b60[(offsetof(FriendObj10b978, field_b60) == 0xb60) ? 1 : -1];
typedef char check_f10b978_b78[(offsetof(FriendObj10b978, field_b78) == 0xb78) ? 1 : -1];
typedef char check_f10b978_b7c[(offsetof(FriendObj10b978, flags_b7c) == 0xb7c) ? 1 : -1];
typedef char check_f10b978_b80[(offsetof(FriendObj10b978, field_b80) == 0xb80) ? 1 : -1];
typedef char check_f10b978_bb0[(offsetof(FriendObj10b978, enemy_vec) == 0xbb0) ? 1 : -1];
typedef char check_f10b978_c30[(offsetof(FriendObj10b978, field_c30) == 0xc30) ? 1 : -1];
typedef char check_f10b978_c35[(offsetof(FriendObj10b978, field_c35) == 0xc35) ? 1 : -1];
typedef char check_f10b978_c38[(offsetof(FriendObj10b978, cmd_target) == 0xc38) ? 1 : -1];
typedef char check_f10b978_c4c[(offsetof(FriendObj10b978, field_c4c) == 0xc4c) ? 1 : -1];
typedef char check_f10b978_110[(offsetof(FriendObj10b978, move_speed_1) == 0x110) ? 1 : -1];
typedef char check_f10b978_114[(offsetof(FriendObj10b978, move_speed_2) == 0x114) ? 1 : -1];
typedef char check_f10b978_5b0[(offsetof(FriendObj10b978, field_5b0) == 0x5b0) ? 1 : -1];
typedef char check_f10b978_810[(offsetof(FriendObj10b978, field_810) == 0x810) ? 1 : -1];
typedef char check_f10b978_c54[(offsetof(FriendObj10b978, action_history) == 0xc54) ? 1 : -1];
typedef char check_f10b978_c68[(offsetof(FriendObj10b978, field_c68) == 0xc68) ? 1 : -1];
#endif
