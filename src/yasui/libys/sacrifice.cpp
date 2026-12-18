/*
 * System overview: party members leaving the field for Drive Forms and Summons.
 * What it does in the game: when Sora starts a Drive Form or a Summon, the allies on the field
 * are taken off ("sacrificed") and come back afterwards. This file checks whether that is allowed
 * (command and form status), starts it for a form or for one party slot, waits until the party is
 * stable, and returns everyone.
 * Key functions: YS__SACRIFICE__StartForm, StartPart, start_for_friends, CheckForm, CanSummon,
 * GetCommandStatus, GetFormStatus, IsExec, IsSacrifice, Return, return_all, can_end_all,
 * WaitStable.
 * Connections: YS::FRIEND (can_sacrifice, AppearNearPlayer, friend.cpp), YS::MEMBER (part to member
 * slot), YS::PLAYER (motion capture check), YS::MISSION info flags, YS::FADE. Called by
 * summon.cpp and probably by the Drive Form code in player.cpp.
 */
// YS::SACRIFICE, linked unit 0x1c9770-0x1c9ea0. .rodata at 0x36e0a4. The method names are in
// sacrifice.hpp; the bodies below are the matched code, one namespace per function.

#include "../../common/types.h"
#include "../../anon/auto80_199_queue_decls.hpp"
#include "obj_obj.h"

// Command record passed to YS__SACRIFICE__GetCommandStatus.
struct YsSacCmd {
    u16 field_0;     // 0x0
    u16 kind;        // 0x2 4: form, 72: summon
    s16 arg;         // 0x4 form number when kind is 4
};
YS_OBJ_CHECK(YsSacCmd, arg, 0x4);

// Record returned by get_data_1c7cc10.
struct YsSacData {
    u8 pad_0x0[0x10];
    u16 friend_id[0];   // 0x10 indexed by the member number (passed to YS__FRIEND__AppearNearPlayer)
};
YS_OBJ_CHECK(YsSacData, friend_id, 0x10);

// Globals reached by address (symbols for the shiftable build).
extern u32 SR_00351f30 asm("ys_sacrifice_count");

// ---- 001c9770 from src/anon/tiny.cpp
namespace n001c9770 {
void func_001c9770(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_001c9770jjjj");
void func_001c9770(u32 a0, u32 a1, u32 a2, u32 a3) {
    SR_00351f30 = (u32)0;
}
}  // namespace n001c9770

// ---- 001c9780 from src/anon/tiny_auto80_queue.cpp
namespace n001c9780 {
void YS__SACRIFICE__StartPart(void*, f32) asm("_Z24YS__SACRIFICE__StartPartPvf");
void* func_0016a070(f32) asm("func_0016a070");
// Starts the sacrifice fade for an object's part (YS__SACRIFICE__StartPart with its part number);
// used on the allies when a Drive or Summon starts.
void func_001c9780(f32 fade_time) asm("_Z13func_001c9780f");
void func_001c9780(f32 fade_time) {
    f32 saved_time = fade_time;
    void* part = func_0016a070(fade_time);
    YS__SACRIFICE__StartPart(part, saved_time);
}
}  // namespace n001c9780

// ---- 001c97b0 from src/anon/batch_w239.cpp
namespace n001c97b0 {
void YS__FADE__start(u32, f32, f32, f32) asm("YS__FADE__start");
void* func_0017e668(void) asm("func_0017e668");
s32 YS__OBJ__is_exist(void*) asm("YS__OBJ__is_exist");
void* YS__MEMBER__PartToMemberPart(void*) asm("YS__MEMBER__PartToMemberPart");
extern s32 ys_sacrifice_count asm("ys_sacrifice_count");
extern u32 ys_sacrifice_list[] asm("ys_sacrifice_list");
// Starts fading the player out (only once, tracked by flag 0x10) and appends the member part for
// `part` to the sacrifice list so it can be restored later; probably used for Drives and Summons.
void YS__SACRIFICE__StartPart(void* part, f32 fade_time) asm("_Z24YS__SACRIFICE__StartPartPvf");
void YS__SACRIFICE__StartPart(void* part, f32 fade_time) {
    YsObj* player = (YsObj*)func_0017e668();
    if (YS__OBJ__is_exist(player)) {
        if (!(*(volatile u32*)&player->flags_7f8 & 0x10)) {
            YS__FADE__start((u32)player->fade_82c_bytes, 1.0f, 0.0f, fade_time);
        }
        player->flags_7f8 |= 0x10;
    }
    ys_sacrifice_list[ys_sacrifice_count++] = (u32)YS__MEMBER__PartToMemberPart(part);                  
}
}  // namespace n001c97b0

// ---- 001c9860 from src/anon/batch_w60.cpp
namespace n001c9860 {
s32 YS__OBJ__is_exist(void*) asm("YS__OBJ__is_exist");
void* func_0017df58(s32) asm("func_0017df58");
void* func_0016a070(void*) asm("func_0016a070");
s32 YS__SACRIFICE__CheckForm(void*, void*) asm("YS__SACRIFICE__CheckForm");
void func_001c9780(void*, f32) asm("func_001c9780");
// When a Drive Form starts, sends away each ally that the form needs to use.
void YS__SACRIFICE__StartForm(void* p) asm("YS__SACRIFICE__StartForm");
void YS__SACRIFICE__StartForm(void* p) {
    s32 i;
    for (i = 0; i < 2; i++) {
        void* o = func_0017df58(i);
        if (YS__OBJ__is_exist(o) && YS__SACRIFICE__CheckForm(p, func_0016a070(o))) func_001c9780(o, 15.0f);
    }
}
}  // namespace n001c9860

// ---- 001c98f0 from src/anon/auto80_199_queue.cpp
namespace n001c98f0 {
// Starts the Drive or Summon fade-out for both allies that are present.
void YS__SACRIFICE__start_for_friends(f32 fade_time) asm("_Z32YS__SACRIFICE__start_for_friendsf");
void YS__SACRIFICE__start_for_friends(f32 fade_time) {
    s32 friend_idx = 0;
    while (friend_idx < 2) {
        u32 friend_obj = func_0017df58((u32)friend_idx);
        friend_idx = friend_idx + 1;
        if (YS__OBJ__is_exist(friend_obj) != 0) {
            func_001c9780(friend_obj, fade_time);
        }
    }
}
}  // namespace n001c98f0

// ---- 001c9958 from src/anon/batch_w30.cpp
namespace n001c9958 {
static inline bool in_1_6(s32 a) { return a != 0 && a < 7; }
// Returns whether a Drive form `a` is allowed with value `b` (forms 1-6 only).
u8 YS__SACRIFICE__CheckForm(s32 a, s32 b) asm("YS__SACRIFICE__CheckForm");
u8 YS__SACRIFICE__CheckForm(s32 a, s32 b) {                     
    if (!in_1_6(a)) return 0;
    switch (a) {
    case 2: return b == 2;
    case 1: return b == 3;
    case 3: return 0;
    }
    return 1;
}
}  // namespace n001c9958

// ---- 001c99b0 from src/anon/batch_w97.cpp
namespace n001c99b0 {
f32 mission_get_field_530(s32) asm("mission_get_field_530");
u32 func_0017df58(s32) asm("func_0017df58");
s32 YS__OBJ__is_exist(u32) asm("YS__OBJ__is_exist");
u32 func_0016a070(u32) asm("func_0016a070");
s32 YS__SACRIFICE__CheckForm(s32, u32) asm("YS__SACRIFICE__CheckForm");
s32 YS__FRIEND__can_sacrifice(u32) asm("YS__FRIEND__can_sacrifice");
static inline bool tooFar(s32 mode) { return 1.0f < mission_get_field_530(mode); }
// Returns whether a drive form can be used for `mode`: checks the friends that
// would be sacrificed exist and are near enough.
s32 YS__SACRIFICE__GetFormStatus(s32 mode) asm("YS__SACRIFICE__GetFormStatus");
s32 YS__SACRIFICE__GetFormStatus(s32 mode) {
    s32 cnt = 0;
    s32 res = 0;
    if (tooFar(mode)) return 0;
    if (mode == 3) return 0;
    for (s32 i = 0; i < 2; i++) {
        u32 m = func_0017df58(i);
        u32 c;
        if (YS__OBJ__is_exist(m)) c = func_0016a070(m);
        else c = 0;
        if (!YS__SACRIFICE__CheckForm(mode, c)) continue;
        if (!c) { res = 2; break; }
        cnt++;
        if (!YS__FRIEND__can_sacrifice(m)) res = 1;
    }
    return cnt ? res : 2;
}
}  // namespace n001c99b0

// ---- 001c9ab8 from src/anon/batch_w55.cpp
namespace n001c9ab8 {
s32 YS__MISSION__info_flag_bit13(void) asm("YS__MISSION__info_flag_bit13");
u32 func_0017df58(s32) asm("func_0017df58");
s32 YS__OBJ__is_exist(u32) asm("YS__OBJ__is_exist");
s32 func_0017e3b8(u32) asm("func_0017e3b8");
// Returns 1 if a Summon may start: always in missions with flag bit 13, otherwise only
// when both allies are present and able to leave.
s32 YS__SACRIFICE__CanSummon(void) asm("YS__SACRIFICE__CanSummon");
s32 YS__SACRIFICE__CanSummon(void) {
    if (YS__MISSION__info_flag_bit13()) return 1;
    s32 i;
    for (i = 0; i < 2; i++) {
        u32 o = func_0017df58(i);
        if (!YS__OBJ__is_exist(o)) return 0;
        if (!func_0017e3b8(o)) return 0;
    }
    return 1;
}
}  // namespace n001c9ab8

// ---- 001c9b38 from src/anon/batch_w31.cpp
namespace n001c9b38 {
int YS__SACRIFICE__CanSummon(void*) asm("YS__SACRIFICE__CanSummon");
int YS__SACRIFICE__GetFormStatus(int) asm("YS__SACRIFICE__GetFormStatus");
// Returns the status of a Drive Form or summon command (0 if it can be used).
int YS__SACRIFICE__GetCommandStatus(YsSacCmd* p) asm("YS__SACRIFICE__GetCommandStatus");
int YS__SACRIFICE__GetCommandStatus(YsSacCmd* p) {
    int status;
    switch (p->kind) {
    case 4:
        return YS__SACRIFICE__GetFormStatus(p->arg);
    case 72:
        status = 2;
        if (!YS__SACRIFICE__CanSummon(p)) goto out;
    default:
        status = 0;
    }
out:
    return status;
}
}  // namespace n001c9b38

// ---- 001c9b90 from src/anon/batch_w36.cpp
namespace n001c9b90 {
void YS__SACRIFICE__can_end_all(void) asm("YS__SACRIFICE__can_end_all");
void YS__SACRIFICE__Return(u32) asm("YS__SACRIFICE__Return");
extern s32 ys_sacrifice_count asm("ys_sacrifice_count");
extern u32 ys_sacrifice_list[] asm("ys_sacrifice_list");
// Brings back every ally that was sent away for a form or summon.
void YS__SACRIFICE__return_all(void) asm("YS__SACRIFICE__return_all");
void YS__SACRIFICE__return_all(void) {
    s32 i;
    YS__SACRIFICE__can_end_all();
    for (i = 0; i < ys_sacrifice_count; i++) YS__SACRIFICE__Return(ys_sacrifice_list[i]);
    ys_sacrifice_count = 0;
}
}  // namespace n001c9b90

// ---- 001c9c00 from src/anon/batch_w38.cpp
namespace n001c9c00 {
extern s32 ys_sacrifice_count asm("ys_sacrifice_count");
extern u32 ys_sacrifice_list[] asm("ys_sacrifice_list");
s32 func_001c9d88(u32) asm("func_001c9d88");
// Returns whether all allies that were sent away can come back now.
s32 YS__SACRIFICE__can_end_all(void) asm("YS__SACRIFICE__can_end_all");
s32 YS__SACRIFICE__can_end_all(void) {
    for (s32 i = 0; i < ys_sacrifice_count; i++) {
        if (!func_001c9d88(ys_sacrifice_list[i])) return 0;
    }
    return 1;
}
}  // namespace n001c9c00

// ---- 001c9c78 from src/anon/batch_w254.cpp
namespace n001c9c78 {
extern s32 ys_player asm("ys_player");
s32 YS__OBJ__is_exist(s32) asm("YS__OBJ__is_exist");
void* func_001a8bd0(s32) asm("func_001a8bd0");
s32 get_bits5_at(void*, s32) asm("get_bits5_at");
YsSacData* get_data_1c7cc10(void) asm("get_data_1c7cc10");
YsObj* YS__FRIEND__AppearNearPlayer(u16, s32, f32, f32, f32) asm("YS__FRIEND__AppearNearPlayer");
void YS__FADE__start(u8*, f32, f32, f32) asm("YS__FADE__start");
// Brings back the friend in `friend_slot` after a drive/summon "sacrifice":
// if it is gone and was in the party, re-spawns it near the player and fades it
// in. Returns the friend object (probably null if none).
YsObj* YS__SACRIFICE__Return(s32 friend_slot) asm("YS__SACRIFICE__Return");
YsObj* YS__SACRIFICE__Return(s32 friend_slot) {
    void* m;
    s32 i;
    YsObj* member;
    if (YS__OBJ__is_exist(ys_player) == 0) return 0;
    m = func_001a8bd0(-1);
    for (i = 1; i < 3; i++) {
        if (get_bits5_at(m, i) == friend_slot) break;
    }
    if (i >= 3) return 0;
    member = YS__FRIEND__AppearNearPlayer(get_data_1c7cc10()->friend_id[friend_slot], 0, 100.0f, 200.0f, 300.0f);
    if (member != 0) {
        if (!(member->flags_7f8 & 0x10)) {
            f32 c = 15.0f;
            f32 b = 1.0f;
            YS__FADE__start(member->fade_82c_bytes, 0.0f, b, c);
        }
    }
    return member;
}
}  // namespace n001c9c78

// ---- 001c9d88 from src/anon/batch_w6.cpp
namespace n001c9d88 {
u32 ys_can_end(void) asm("_ZN2YS9SACRIFICE6CanEndEv");
u32 func_001a8b68(void) asm("func_001a8b68");
u32 func_0017e668(u32) asm("func_0017e668");
u32 ys_can_end(void) {
    return func_0017e668(func_001a8b68()) == 0;
}
}  // namespace n001c9d88

// ---- 001c9db0 from src/anon/batch_w25.cpp
namespace n001c9db0 {
extern s32 ys_sacrifice_count asm("ys_sacrifice_count");
extern u32 ys_sacrifice_list[] asm("ys_sacrifice_list");
// Returns whether the party member is currently sent away for a form or summon.
s32 YS__SACRIFICE__IsSacrifice(u32 x) asm("YS__SACRIFICE__IsSacrifice");
s32 YS__SACRIFICE__IsSacrifice(u32 x) {
    s32 i;
    for (i = 0; i < ys_sacrifice_count; i++)
        if (ys_sacrifice_list[i] == x) return 1;
    return 0;
}
}  // namespace n001c9db0

// ---- 001c9df8 from src/anon/batch_w26.cpp
namespace n001c9df8 {
inline void* operator new(unsigned int, void* p) { return p; }
void* friend_get(s32) asm("_ZN2YS6FRIEND3GetEi");
s32 obj_is_leave(void*) asm("_ZN2YS3OBJ8is_leaveEv");
// Returns 1 when either of the two allies exists and is leaving the field, else 0.
s32 YS__SACRIFICE__IsExec(void) asm("YS__SACRIFICE__IsExec");
s32 YS__SACRIFICE__IsExec(void) {
    s32 i;
    for (i = 0; i < 2; i++) {
        void* f = friend_get(i);
        if (f && obj_is_leave(f)) return 1;
    }
    return 0;
}
}  // namespace n001c9df8

// ---- 001c9e50 from src/anon/batch_w25.cpp
namespace n001c9e50 {
void func_00102448(void*, u32) asm("func_00102448");
s32 func_00197920(void) asm("func_00197920");
s32 YS__PLAYER__IsMotionCapture(void*) asm("YS__PLAYER__IsMotionCapture");
void YS__SACRIFICE__WaitStable(void* a) asm("YS__SACRIFICE__WaitStable");
void YS__SACRIFICE__WaitStable(void* a) {
    while (func_00197920() || YS__PLAYER__IsMotionCapture(a)) func_00102448(a, 0);
}
}  // namespace n001c9e50

