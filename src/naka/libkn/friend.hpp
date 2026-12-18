#pragma once

#include "../../common/types.h"

namespace kn {

class Friend;
class VecSet;
typedef int (*FriendCallback)(Friend*, int);

struct FriendLayout {
    char _pad0[0x9f4];
    u32 target;      // 0x9f4 YS::TARGET (its first word is compared with last_attacker)
    char _pad9f8[0xb60 - 0x9f8];
    s32 personality;    // 0xb60 kn::FriendPersonality object (passed as a u32 handle)
    char _padb64[8];
    s32 state;          // 0xb6c friend AI state
    char _padb70[12];
    u32 flags_b7c;      // 0xb7c bit 0 set by warpCntrl, bit 5 magic roll
    f32 field_b80;      // 0xb80
    char _padb84[28];
    f32 field_ba0[4];   // 0xba0 direction tested with vdot in canWarp
    char _padbb0[0xc60 - 0xbb0];
    u32 lock_rec;      // 0xc60 lock record (bit 0 tested by checkLostTarget_far)
    char _padc64[0xcd8 - 0xc64];
    u32 field_cd8;      // 0xcd8 cleared by warpCntrl
    f32 field_cdc;      // 0xcdc set to 480.0f by warpCntrl
    u32 warp_count;      // 0xce0 counted up by warpCntrl
    char _padce4[8];
    u32 last_attacker;      // 0xcec compared with target (func_0010cdd8)
    char _padcf0[8];
    s32 toScript;       // 0xcf8 value passed to the field script
    FriendCallback callFromScript;  // callback the field script calls
};
#define KN_FRIEND_OFF(f) ((u32)&((FriendLayout*)0)->f)
typedef char check_FriendLayout_field_9f4[(KN_FRIEND_OFF(target) == 0x9f4) ? 1 : -1];
typedef char check_FriendLayout_field_c60[(KN_FRIEND_OFF(lock_rec) == 0xc60) ? 1 : -1];
typedef char check_FriendLayout_last_attacker[(KN_FRIEND_OFF(last_attacker) == 0xcec) ? 1 : -1];
typedef char check_FriendLayout_toScript[(KN_FRIEND_OFF(toScript) == 0xcf8) ? 1 : -1];
typedef char check_FriendLayout_personality[(KN_FRIEND_OFF(personality) == 0xb60) ? 1 : -1];
typedef char check_FriendLayout_state[(KN_FRIEND_OFF(state) == 0xb6c) ? 1 : -1];
typedef char check_FriendLayout_flags_b7c[(KN_FRIEND_OFF(flags_b7c) == 0xb7c) ? 1 : -1];
typedef char check_FriendLayout_field_ba0[(KN_FRIEND_OFF(field_ba0) == 0xba0) ? 1 : -1];
typedef char check_FriendLayout_field_cd8[(KN_FRIEND_OFF(field_cd8) == 0xcd8) ? 1 : -1];
typedef char check_FriendLayout_warp_count[(KN_FRIEND_OFF(warp_count) == 0xce0) ? 1 : -1];
typedef char check_FriendLayout_toScript[(KN_FRIEND_OFF(toScript) == 0xcf8) ? 1 : -1];
typedef char check_FriendLayout_size[(sizeof(FriendLayout) == 0xd00) ? 1 : -1];

    class Friend {
    public:
        u32 getObjObserver();
        s32 getPersonality();
        s32 getToScript();
        void followEnemy();
        u32 getPartner();
        static u32 getPartyChara(s32);
        void setCallFromScript(FriendCallback v);
    };

}  // namespace kn
