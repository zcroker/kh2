/*
 * System overview: the player's battle state.
 * What it does in the game: decides whether Sora is in field mode, battle mode or a boss fight
 * (this switches the music, and probably the HUD), whether the pause menu or zones are
 * disabled, the radar on/off state, lock-on range and ratio, and the prize (drop) drain rules.
 * Main class: YS::STATUS (one global object).
 * Key functions: Init/Reset/ResetMode, update_battle_mode/CheckBattleMode/IsBattleMode/GetMode,
 * CheckEnemy, StopStart/StopEnd, CageOn, IsDisableCampMenu, IsDisableZone, is_radar_off,
 * SetLockOnRatio/GetLockOnRatio, SetLockOutRange/GetLockOutRange, SetPrizeRatio, IsPrizeDrain.
 * Globals: the STATUS object, built by the static initialiser at the end of the file.
 * Connections: YS::ENEMY to count nearby enemies, YS::MAGIC and YS::WEAPON for state checks;
 * the battle mode it computes is read by dk::BGM (harata/libdk/bgm.cpp, field/battle music),
 * YS::NPC and YS::MISSION, and probably by the HUD.
 */
#include "status.hpp"
#include "obj_obj.h"

// Parameter block behind ys_pref_player (fields seen in this unit).
struct YsStatusPref {
    u8 pad_0x0[0x50];
    f32 lock_out_range;   // 0x50 lock-out range at lock-on ratio 1
};
YS_OBJ_CHECK(YsStatusPref, lock_out_range, 0x50);
// Object returned by func_00177860 (only the prize ratio is read here).
struct YsStatus177860 {
    u8 pad_0x0[0x64];
    f32 prize_ratio;      // 0x64 added to ys_status_prize_ratio
};
YS_OBJ_CHECK(YsStatus177860, prize_ratio, 0x64);

// YS::STATUS (0x191758-0x191f20): the player's battle state (field, battle, boss), its
// switch timers, the lock-on ratios and the status flags.

struct V4 {
    f32 x, y, z, w;
    V4() {}
    V4(const V4& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    V4& operator=(const V4& o) { if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); return *this; }
} __attribute__((aligned(16)));
static inline V4 operator-(const V4& a, const V4& b) {
    V4 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline f32 Length(const V4* v) {
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0" : "=f"(r) : "r"(v) : "$8", "memory");
    return r;
}
static inline u8 IsMode2(u8* e) { return ((YsObj*)e)->field_3b0 == 2; }

struct StatusFlags {
    u32 bits;
    StatusFlags() { bits = 0; }
};

StatusFlags ys_status_flags;  // status flags

static u32 ys_status_mode __attribute__((aligned(4)));  // mode (0 field, 1 battle, 2 forced)
static f32 ys_status_battle_hold_time __attribute__((aligned(4)));  // battle hold time
static f32 ys_status_mode_switch_delay __attribute__((aligned(4)));  // mode switch delay
static f32 ys_status_prize_ratio __attribute__((aligned(4)));  // prize ratio
static f32 ys_status_lock_on_ratio __attribute__((aligned(4)));  // lock-on ratio
static f32 ys_status_lock_out_range __attribute__((aligned(4)));  // lock-out range

struct P191e40 { u8 pad[0x160]; u32 flags; u8 pad2[0xb50 - 0x164]; s32 state; };

extern "C" {
extern f32 dk_vsync_func_frame_time;  // frame time
extern u8* ys_player;  // player
extern u8 ys_mutex_1[];
extern u8 ys_mutex_2[];
extern u8* ys_pref_player;
extern u16 area_current;  // room
s32 YS__OBJ__is_exist(u8*);
s32 func_001b58a8(void);
s32 YS__MAGIC__IsFriendCasting(void);
void func_001c11a8(s32);
void YS__SELECTOR__SetPauseMode(s32);
void func_001a3710(void);
s32 func_00197920(void);
s32 YS__MUTEX__is_lock(u8*, s32) asm("_Z18YS__MUTEX__is_lockjjjj");
u8* func_00176b20(s32);
s32 YS__WEAPON__is_equip(void*);
u8* func_00177860(u8*);
V4* YS__OBJ__get_pos(u8*);  // obj_get_attach_or_alt
u8* YS__ENEMY__Each(u8*);
s32 YS__OBJ__is_kinoko(u8*);
s32 CanOpenCampMenu_191e40() asm("_ZN2YS8PROGRESS15CanOpenCampMenuEv");

void YS__STATUS__Init(s32 v);
void YS__STATUS__SetLockOnRatio(f32 x);
void YS__STATUS__SetLockOutRange(f32 a);
s32 YS__STATUS__CheckBattleMode(void);
void YS__STATUS__CheckEnemy(void);
void YS__STATUS__update_battle_mode(void) asm("_Z30YS__STATUS__update_battle_modev");

// Status reset: clears the status flags and sets the default battle hold time and
// ratios.
void YS__STATUS__Reset(void) {
    ys_status_flags.bits = 0;
    YS__STATUS__Init(0);
    f32 a = 1.0f;
    ys_status_mode_switch_delay = 0;
    ys_status_battle_hold_time = 30.0f;
    ys_status_prize_ratio = a;
    YS__STATUS__SetLockOnRatio(a);
}

}

namespace YS {

u32 STATUS::GetMode() { return ys_status_mode; }

u32 STATUS::IsBattleMode() { return ys_status_mode != 0; }

}  // namespace YS

extern "C" {

// Decides each frame whether Sora is in field or battle mode, with hold and switch
// delays so the mode (and music) does not flicker.
void YS__STATUS__update_battle_mode(void) {
    YS__STATUS__CheckEnemy();
    if (ys_status_mode == 2) return;
    s32 n = YS__STATUS__CheckBattleMode();
    if (0.0f < ys_status_battle_hold_time) ys_status_battle_hold_time -= dk_vsync_func_frame_time;
    if (ys_status_mode != n) {
        if (0.0f < ys_status_battle_hold_time || (ys_status_mode_switch_delay -= dk_vsync_func_frame_time) <= 0.0f) YS__STATUS__Init(n);
    }
    if (ys_status_mode == n) {
        if (n == 1) ys_status_mode_switch_delay = 120.0f;
        else ys_status_mode_switch_delay = 45.0f;
    }
    if (ys_status_mode == 0) func_001a3710();
}

// Returns 1 if the game should be in battle mode (forced, flag set, or an ally casting).
s32 YS__STATUS__CheckBattleMode(void) {
    if (!YS__OBJ__is_exist(ys_player)) {
        ys_status_mode_switch_delay = 0;
        return 0;
    }
    if (func_001b58a8()) return 1;
    if (ys_status_flags.bits & 0x10000) return 1;
    return YS__MAGIC__IsFriendCasting() != 0;
}

// Sets the status mode (field, battle, boss) and the pause mode that goes with it.
void YS__STATUS__Init(s32 v) {
    switch (v) {
    case 0: func_001c11a8(6); break;
    case 1: case 2: YS__SELECTOR__SetPauseMode(6); break;
    }
    ys_status_mode = v;
}

}

namespace YS {

void STATUS::CageOn() { YS__STATUS__Init(2); }

}  // namespace YS

extern "C" {

// Resets the battle status mode and updates whether Sora is in battle.
void YS__STATUS__ResetMode(void) {
    YS__STATUS__Init(0);
    ys_status_mode_switch_delay = 0;
    YS__STATUS__update_battle_mode();
}

// Returns 1 if prize drain (prizes pulled to Sora) is on and Sora exists.
u32 YS__STATUS__IsPrizeDrain(void) {
    u32 v = 0;
    if (ys_status_flags.bits & 0x0008) v = 0 < (u32)ys_player;
    return v;
}

// Returns 1 if prize drain is on for the Peter Pan scene and Sora exists.
u32 YS__STATUS__IsPeterpanPrizeDrain(void) {
    u32 v = 0;
    if (ys_status_flags.bits & 0x0800) v = 0 < (u32)ys_player;
    return v;
}

void YS__STATUS__StopStart(void) { ys_status_flags.bits |= 0x20; }
void YS__STATUS__StopEnd(void) { ys_status_flags.bits &= ~0x20; }

// Returns 1 when Sora is in a zone where commands are disabled (status flags, a special
// state, or the zone mutex is locked).
s32 YS__STATUS__IsDisableZone(void) {
    u32 f = ys_status_flags.bits;
    s32 r = 0;
    if (f & 0x100) goto one;
    if (f & 2) { r = 1; goto out; }
    if (func_00197920()) goto one;
    if (!YS__MUTEX__is_lock(ys_mutex_2, 0)) goto out;
one:
    r = 1;
out:
    return r;
}

// Returns 1 if any party member has a weapon object that is not equipped (probably
// dropped or detached), else 0.
s32 ys_party_has_unequipped_weapon(void) {
    s32 i, j;
    for (i = 0; i < 3; i++) {
        u8* p = func_00176b20(i);
        if (!YS__OBJ__is_exist(p)) continue;
        void** q = (void**)(p + 2808);
        for (j = 0; j < 2; j++) {
            void* c = *q++;
            if (YS__OBJ__is_exist((u8*)c) && !YS__WEAPON__is_equip(c)) return 1;
        }
    }
    return 0;
}

}

namespace YS {

void STATUS::SetPrizeRatio(f32 value) { ys_status_prize_ratio = value; }

}  // namespace YS

extern "C" {

// Returns the prize drop ratio: the base value plus each party member's bonus from their
// stat sheet.
f32 func_00191b70() {
    s32 i = 0;
    f32 s = ys_status_prize_ratio;
    do {
        u8* o = func_00176b20(i);
        i++;
        if (YS__OBJ__is_exist(o) && ((YsObj*)o)->sheet_u) s += ((YsStatus177860*)func_00177860(o))->prize_ratio;
    } while (i < 3);
    return s;
}

void YS__STATUS__SetLockOnRatio(f32 x) {
    ys_status_lock_on_ratio = x;
    YS__STATUS__SetLockOutRange(*(f32*)&((YsStatusPref*)ys_pref_player)->lock_out_range * x);
}

}

namespace YS {

f32 STATUS::GetLockOnRatio() { return ys_status_lock_on_ratio; }

}  // namespace YS

extern "C" void YS__STATUS__SetLockOutRange(f32 a) { ys_status_lock_out_range = a; }

namespace YS {

f32 STATUS::GetLockOutRange() { return ys_status_lock_out_range; }

}  // namespace YS

extern "C" {

// Returns 1 if abilities cost nothing here (one special area or a status flag).
u32 YS__STATUS__IsFreeAbility(void) {
    u32 r = 0;
    if (area_current == 5906 || (ys_status_flags.bits & 0x2000)) r = 1;
    return r;
}

// Returns 1 when the radar should be hidden (status flag set or the status mode is 2).
u32 YS__STATUS__is_radar_off(void) {
    u32 r = 0;
    if (!(ys_status_flags.bits & 0x8000)) {
        u32 m = YS::STATUS::GetMode();
        m ^= 2;
        if (m == 0) r = 1;
    } else {
        r = 1;
    }
    return r;
}

// Sets flag 0x10000 when an enemy is close to the player (or forces it).
void YS__STATUS__CheckEnemy(void) {
    ys_status_flags.bits &= ~0x10000;
    u8* pl = ys_player;
    if (!YS__OBJ__is_exist(pl)) return;
    V4 a = *YS__OBJ__get_pos(pl);
    u8* e = 0;
    while ((e = YS__ENEMY__Each(e)) != 0) {
        if (((YsObj*)e)->flags_588 & 0x400) { ys_status_flags.bits |= 0x10000; return; }
        if (!IsMode2(e)) continue;
        if (YS__OBJ__is_kinoko(e)) { ys_status_flags.bits |= 0x10000; return; }
        V4 d = *YS__OBJ__get_pos(e) - a;
        d.y = 0.0f;
        if (Length(&d) < 1200.0f) { ys_status_flags.bits |= 0x10000; return; }
    }
}

// Returns whether the camp menu is blocked now.
s32 YS__STATUS__IsDisableCampMenu() {
    if (ys_party_has_unequipped_weapon() || YS__MUTEX__is_lock(ys_mutex_1, 0) || !CanOpenCampMenu_191e40()) return 1;
    P191e40* p = (P191e40*)ys_player;
    if (!YS__OBJ__is_exist((u8*)p) || p->state == 12 || (p->flags & 0x4000)) return 1;
    return YS__MAGIC__IsFriendCasting() != 0;
}

}
