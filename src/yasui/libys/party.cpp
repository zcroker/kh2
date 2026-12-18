/*
 * System overview: the shared base of every party member (Sora, Donald, Goofy and guest allies).
 * What it does in the game: HP/MP changes, taking hits and being knocked back, combos, weapon
 * display (drawing and hiding the Keyblade or staff), using items, MP-drive (MP charge), party
 * voices and the "star" (invincible) state.
 * Main class: YS::PARTY, derived from YS::BTLOBJ (battle object) and YS::OBJ. YS::PLAYER (player.cpp)
 * and YS::FRIEND (friend.cpp) derive from it. PARTY vtable overrides (_OVR_exec_damage, _OVR_add_hp,
 * _OVR_attack, _OVR_fall, _OVR_leave, _OVR_menu_in/_menu_out, _OVR_voice, ...) are the per-frame
 * and event hooks.
 * Key functions: PARTY (ctor), set_weapon/ChangeWeapon/appear_weapon/leave_weapon, add_combo/
 * reset_combo/get_combo_num, exec_item, exec_mpdrive, hitback/blow_recov, GetByPart.
 * Globals: the PARTY vtable at 0x34e8b0; the party parameter blocks are read through YS::SHEET.
 * Connections: YS::MOTION for animations, dk::GAUGE for the HP/MP gauges, YS::VOICE for voice
 * clips, YS::WEAPON and YS::ATTACK for weapon models and attack data, YS::TARGET for targeting.
 */
#include "../../common/types.h"
#include "party_obj.h"

// YS::PARTY (0x175670-0x177dc8): the party member object shared by the player and the friends:
// construction (C2/C1), the per-frame hooks of the PARTY vtable (retail data at 0x34e8b0), weapons,
// items, combos, MP and voices; incl. the never-written vtable entry 0x1767b8. Each function keeps the
// declarations of the source it was matched in (namespace pN); every symbol is bound by asm label.


// 00175670 (src/anon/batch_w8001_nsa.cpp)
namespace p0 {
void YS__BTLOBJ__ctor_base(u8* p, u32 a1, u32 a2, u32 a3) asm("YS__BTLOBJ__ctor_base");
s32 offset_table_get_entry(u32) asm("offset_table_get_entry");
void* func_0016a070(u8*) asm("func_0016a070");
s32 YS__VOICE__GetBank(void*) asm("YS__VOICE__GetBank");
extern u8 ys_party_vtable asm("ys_party_vtable");
extern u8 ys_voice_iop_vtable asm("ys_voice_iop_vtable");

// The s32 return keeps v live past its store to 2852, so sched1 keeps the
// original store order (v0 already holds v on every path).
s32 YS__PARTY__ctor_b(u8* p, u32 res, u32 a2, u32 a3) {
    YS__BTLOBJ__ctor_base(p, res, a2, a3);
    YS_PARTY(p)->prize_recov_effect = 0;
    YS_PARTY(p)->hook_vm = 0;
    *(u32*)p = (u32)&ys_party_vtable;
    s32 v = offset_table_get_entry(YS_PARTY(p)->entry->field_4e);
    YS_PARTY(p)->field_af0 = v;
    YS_PARTY(p)->pending_mp_cost = 0;
    YS_PARTY(p)->star_time = 0;
    YS_PARTY(p)->combo_count = 0;
    YS_PARTY(p)->field_b05 = 0;
    YsVoice* s = &YS_PARTY(p)->voice_b08;
    s->active = 0;
    s->request_id = -1;
    s->request_priority = 0;
    s->field_10 = 0;
    s->field_14 = 6144;
    *(u32*)&YS_PARTY(p)->voice_b08.vt = (u32)&ys_voice_iop_vtable;
    YS_PARTY(p)->flags_588 |= 4;
    YS_PARTY(p)->flags_600 &= ~0x78;
    YS_PARTY(p)->field_b28 = 0;
    YS_PARTY(p)->field_3b0 = 1;
    YS_PARTY(p)->field_af8[0] = 0;
    YS_PARTY(p)->field_af8[1] = 0;
    if (YS_PARTY(p)->voice == 0) {
        v = YS__VOICE__GetBank(func_0016a070(p));
        if (v >= 0) {
            s->request_id = -1;
            s->field_14 = 6144;
            s->request_priority = 0;
            s->field_10 = 0;
            s->bank = v;
            *(u32*)&YS_PARTY(p)->voice_b08.vt = (u32)&ys_voice_iop_vtable;
            s->active = 1;
            YS_PARTY(p)->voice = (u8*)s;
        }
    }
    return v;
}
}  // namespace p0

// 00175790 (src/anon/batch_w8001_nsa.cpp)
namespace p1 {
void YS__BTLOBJ__ctor_base(u8* p, u32 a1, u32 a2, u32 a3) asm("YS__BTLOBJ__ctor_base");
s32 offset_table_get_entry(u32) asm("offset_table_get_entry");
void* func_0016a070(u8*) asm("func_0016a070");
s32 YS__VOICE__GetBank(void*) asm("YS__VOICE__GetBank");
extern u8 ys_party_vtable asm("ys_party_vtable");
extern u8 ys_voice_iop_vtable asm("ys_voice_iop_vtable");

// Constructor for a party member object: builds the battle object base, then
// clears the party fields (MP cost, combo count, requests) and loads its voice bank.
s32 YS__PARTY__PARTY(u8* p, u32 res, u32 a2, u32 a3) {
    YS__BTLOBJ__ctor_base(p, res, a2, a3);
    YS_PARTY(p)->prize_recov_effect = 0;
    YS_PARTY(p)->hook_vm = 0;
    *(u32*)p = (u32)&ys_party_vtable;
    s32 v = offset_table_get_entry(YS_PARTY(p)->entry->field_4e);
    YS_PARTY(p)->field_af0 = v;
    YS_PARTY(p)->pending_mp_cost = 0;
    YS_PARTY(p)->star_time = 0;
    YS_PARTY(p)->combo_count = 0;
    YS_PARTY(p)->field_b05 = 0;
    YsVoice* s = &YS_PARTY(p)->voice_b08;
    s->active = 0;
    s->request_id = -1;
    s->request_priority = 0;
    s->field_10 = 0;
    s->field_14 = 6144;
    *(u32*)&YS_PARTY(p)->voice_b08.vt = (u32)&ys_voice_iop_vtable;
    YS_PARTY(p)->flags_588 |= 4;
    YS_PARTY(p)->flags_600 &= ~0x78;
    YS_PARTY(p)->field_b28 = 0;
    YS_PARTY(p)->field_3b0 = 1;
    YS_PARTY(p)->field_af8[0] = 0;
    YS_PARTY(p)->field_af8[1] = 0;
    if (YS_PARTY(p)->voice == 0) {
        v = YS__VOICE__GetBank(func_0016a070(p));
        if (v >= 0) {
            s->request_id = -1;
            s->field_14 = 6144;
            s->request_priority = 0;
            s->field_10 = 0;
            s->bank = v;
            *(u32*)&YS_PARTY(p)->voice_b08.vt = (u32)&ys_voice_iop_vtable;
            s->active = 1;
            YS_PARTY(p)->voice = (u8*)s;
        }
    }
    return v;
}
}  // namespace p1

// 001758b0 (src/anon/auto80_199_queue.cpp)
// shared by the functions below (was copied into each namespace)
struct VObj;
struct Obj;
struct Arg;
struct W1621Rec20;
struct VObj {
    u32* vtbl;

};
struct Obj {
    u32* vtbl;

};
struct Arg {
    u8 pad[40];

u32 flags;

};
struct W1621Rec20 { u32 w[5]; };

namespace p2 {
typedef void (*Fn0)(void);
typedef void (*Fn2)(u32, u32);
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
typedef void (*VCall4)(Obj*, u32);
u32 YS__MISSION__info_flag_bit4(u32) asm("YS__MISSION__info_flag_bit4");
void func_00180800(u32, u32) asm("func_00180800");
void YS__PARTY__leave_weapon(u32) asm("YS__PARTY__leave_weapon");
u32 func_0016a020(...) asm("func_0016a020");
u32 func_0016bd60(...) asm("func_0016bd60");
u32 YS__STDOBJ___OVR_initialize(...) asm("YS__STDOBJ___OVR_initialize");
typedef void (*FnA0)(u32);
typedef void (*VirtCall)(u32 a0, u32 a1, u32 a2);
typedef void (*VirtCall2)(u32 a0, u32 a1);
typedef u32 (*Fn001c9110)(u32);
typedef u32 (*VirtFn)(Obj*, Arg*);
typedef void (*Cb)(u32);
typedef void (*Fn_001d8270)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8310)(u32 a0);
typedef void (*Fn_001d8470)(u32 a0);
typedef void (*Fn_001d8578)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8bd0)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d9288)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef u32 (*Func_001db610_cb)(u32, u32);
u32 fn(...) asm("fn");
typedef void (*Fn1)(u32);
typedef void (*Fn_0028e080)(u32, u32);
typedef void (*VFn)(u32);
typedef void (*VCall20)(void*);
typedef void (*VCall16)(void*);
typedef u32 (*Method1)(u32);
typedef void (*VFn73d8)(u32 a0, u8 a1, u32 a2);
typedef void (*Fn_0031d8f8)(u32, u32);
typedef void (*Fn_0031d9b8)(u32);
typedef void (*Fn_0031f968)(u32);
typedef void (*Fn_0031f9c0)(u32);
typedef void (*Fn_00321de8)(u32);
typedef void (*Fn_00321e60_dtor)(u32);
typedef void (*Fn_00321e60_mgr)(u32, u32);
typedef void (*Fn_00321ef8)(u32);
typedef void (*Fn_00321f70_dtor)(u32);
typedef void (*Fn_00321f70_mgr)(u32, u32);
typedef void (*Fn_00322008)(u32);
typedef void (*Fn_00322080_dtor)(u32);
typedef void (*Fn_00322080_mgr)(u32, u32);
typedef void (*Fn_00322118_dtor)(u32);
typedef void (*Fn_00322118_mgr)(u32, u32);
typedef void (*Fn_003221b0)(u32);
typedef void (*Fn_00322908)(u32, u32);
typedef void (*Fn_00322a98)(u32);
typedef void (*Fn_00322a10)(u32, u32);
typedef void (*Fn_00322b10_dtor)(u32);
typedef void (*Fn_00322b10_mgr)(u32, u32);
typedef void (*FnMgr)(u32, u32);

// Initialise override for a party member: puts away the weapon in certain
// missions, sets the starting motion and runs the standard initialiser.
u32 func_001758b0(u32 party) {
    u32 savedParty = party;
    if (YS__MISSION__info_flag_bit4(party) != 0) {
        func_00180800((u32)YS_PARTY(savedParty)->motion, 0);
        YS__PARTY__leave_weapon(savedParty);
    }

    u32 vtbl = YS_PARTY(savedParty)->vt;
    u32 fn = ((u32*)vtbl)[35];
    ((void(*)(u32))fn)(savedParty);

    u32 objId = func_0016a020(savedParty);
    if (objId == 1279) {
        func_0016bd60(savedParty, 10);
    }

    return YS__STDOBJ___OVR_initialize(savedParty);
}
}  // namespace p2

// 00175928 (src/anon/batch_w84.cpp)
namespace p3 {
typedef void (*VFn)(void*);
struct VObj { VFn* vt; };
s32 func_001c0cd8(void*) asm("func_001c0cd8");
void func_001c0e60(void*) asm("func_001c0e60");
void func_00177498(void*) asm("func_00177498");
void YS__SHEET__save(void*) asm("YS__SHEET__save");
void YS__BTLOBJ___OVR_leave_req(void*) asm("YS__BTLOBJ___OVR_leave_req");

// Party member leave request: ends any form/link state, saves its status sheet and
// releases its two attached objects before the base leave.
void YS__PARTY___OVR_leave_req(u8* p) {
    if (YS_PARTY(p)->flags_108 & 0x10000000) return;
    if (func_001c0cd8(p)) func_001c0e60(p);
    func_00177498(p);
    VObj** a = (VObj**)YS_PARTY(p)->field_af8;
    for (s32 i = 1; i >= 0; i--) {
        VObj* o = *a++;
        if (o) o->vt[8](o);
    }
    if (YS_PARTY(p)->sheet_p) YS__SHEET__save(YS_PARTY(p)->sheet_p);
    YS__BTLOBJ___OVR_leave_req(p);
}
}  // namespace p3

// 001759f0 (src/anon/batch_w52.cpp)
namespace p4 {
struct Obj;
typedef void (*ObjFn)(Obj*, ...);
struct Obj {
    ObjFn* vt;
};
u32 YS__STDOBJ___OVR_check_leave(u8*) asm("YS__STDOBJ___OVR_check_leave");

// Party member leave check: the base check must pass and both attached parts must agree.
u32 YS__PARTY___OVR_check_leave(u8* p) {
    if (!YS__STDOBJ___OVR_check_leave(p)) return 0;
    u32** a = (u32**)YS_PARTY(p)->field_af8;
    s32 i;
    for (i = 0; i < 2; i++) {
        u32* o = *a++;
        if (o && !((u32 (*)(void*))(((u32*)*o)[9]))(o)) return 0;
    }
    return 1;
}
}  // namespace p4

// 00175a70 (src/anon/batch_w58.cpp)
namespace p5 {
struct VObj { void** vt; };
typedef void (*VFn)(void*);
void func_002fd188(void (*)(void)) asm("func_002fd188");  // pool_alloc_block
void YS__OBJ___OVR_leave(u8*) asm("YS__OBJ___OVR_leave");

// Party member leave: runs the leave handler unless a flag forbids it, tells its two
// attached objects to leave, then the object leave.
void YS__PARTY___OVR_leave(u8* p) {
    if (!(YS_PARTY(p)->flags_108 & 0x10000000)) ((VFn)(*(VObj*)p).vt[8])(p);
    VObj** a = (VObj**)YS_PARTY(p)->field_af8;
    for (s32 i = 1; i >= 0; i--) {
        VObj* o = *a++;
        if (o) ((VFn)o->vt[10])(o);
    }
    YS__OBJ___OVR_leave(p);
}
}  // namespace p5

// 00175af8 (src/anon/auto80_199_queue.cpp)
namespace p6 {
typedef void (*Fn0)(void);
typedef void (*Fn2)(u32, u32);
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
typedef void (*VCall4)(Obj*, u32);
u32 func_0013cb90(void) asm("_ZN2dk12COMMAND_DRAW15getShortCutTypeEv");
void func_0013edd0(u32 a0, f32 a1) asm("_ZN2dk7Ft4Base6setRotEf");
void func_0013ede0(u32 a0, u32 a1, u32 a2) asm("_ZN2dk7Ft4Base11setCenterXYEii");
void func_00138c40(u32, u32, u32) asm("_ZN2dk6Sprite6setPosEii");
extern "C" u32 func_002ba358() asm("_ZN5SOUND13isSeAlertPlayEv");
extern "C" u32 func_001917c0(...) asm("_ZN2YS6STATUS12IsBattleModeEv");
void YS__PARTY__update_star(u32) asm("YS__PARTY__update_star");
void YS__PARTY__tick_handle_timer(u32) asm("YS__PARTY__tick_handle_timer");
void YS__PARTY__exec_mpdrive(u32) asm("YS__PARTY__exec_mpdrive");
u32 func_00187750(...) asm("func_00187750");
extern "C" u32 func_002bc798(...) asm("_ZN5SOUND10SE3DEnableEv");
extern "C" u32 func_0016bff0(...) asm("_ZN2YS3OBJ10get_serialEv");
extern "C" u32 func_001dc9d0(u32 a0) asm("_ZN3ryj6EFFECT8is_aliveEv");
typedef void (*FnA0)(u32);
typedef void (*VirtCall)(u32 a0, u32 a1, u32 a2);
typedef void (*VirtCall2)(u32 a0, u32 a1);
typedef u32 (*Fn001c9110)(u32);
typedef u32 (*VirtFn)(Obj*, Arg*);
typedef void (*Cb)(u32);
typedef void (*Fn_001d8270)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8310)(u32 a0);
typedef void (*Fn_001d8470)(u32 a0);
typedef void (*Fn_001d8578)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8bd0)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d9288)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef u32 (*Func_001db610_cb)(u32, u32);
extern "C" u32 func_00228378() asm("_ZN2sa5EVENT16isSceneEventExecEv");
extern "C" u32 func_0022d6d8() asm("_ZN2sa5EVENT7wide_onEv");
void func_001382b8(u32) asm("_ZN2dk13TREASURE_INFO13openEventInfoEi");
extern "C" void func_002400f8(u32 a0) asm("_ZN2Tz5MCard13SetSystemModeEi");
extern "C" u32 func_00241450(u32 a0) asm("_ZN2Tz5MCard6ChgDirEi");
extern "C" u32 func_002414c0(void) asm("_ZN2Tz5MCard7MakeDirEv");
extern "C" u32 func_00241ed8(u32 a0) asm("_ZN2Tz5MCard12ChgWorldNameEi");
extern "C" u32 func_00242790(void) asm("_ZN2Tz9MenuSound10ResetPauseEv");
u32 func_00246840(...) asm("_ZN2Tz7SubMenu13GetCallSignalEv");
u32 func_00258c48(void) asm("_ZN2Tz5Pause10isLoopFadeEv");
extern "C" u32 func_0028d620(...) asm("_ZN2Tz8LightCur5LeaveEv");
extern "C" u32 func_00263d28(...) asm("_ZN2Tz9CMenuHelp5LeaveEv");
extern "C" void func_00287da0(void) asm("_ZN2Tz8MenuBase7SetExitEv");
extern "C" u32 func_00256ea8(...) asm("_ZN2Tz5CmTop12LeavePadHelpEv");
extern "C" u32 func_0028be18(...) asm("_ZN2Tz9ScrollBar5LeaveEv");
void func_00138c68(u32 a0, u32 a1, u32 a2) asm("_ZN2dk6Sprite12setOffsetPosEii");
u32 func_002570a0(u32 a0) asm("_ZN2Tz5CmTop12GetSelectPosEi");
u32 func_002815b8() asm("_ZN2Tz9PartyInfo10GetNowFormEv");
extern "C" u32 func_00242618(...) asm("_ZN2Tz9MenuSound6PlaySEEib");
extern "C" u32 func_0028d6e8(...) asm("_ZN2Tz8LightCur7isExistEv");
extern "C" void func_0027f370(void) asm("_ZN2Tz9GumiPause8SetupTopEv");
u32 func_00281238(u32, u32) asm("_ZN2Tz9PartyInfo10GetEntryIdEi");
typedef void (*Fn1)(u32);
extern "C" u32 func_00293fb0(void) asm("_ZN2Tz6JmInfo6isInitEv");
extern "C" void func_00258bc0(u32) asm("_ZN2Tz5Pause7EndFadeEPFvvE");
u32 func_00258c18(void) asm("_ZN2Tz5Pause11isExistFadeEv");
typedef s32 (*Cb_0028d730)(u32);
typedef void (*Fn_0028e080)(u32, u32);
extern "C" u32 func_00293d80(...) asm("_ZN2Tz6JMData5ClearEi");
extern "C" void func_0028d5d0(u32 a0) asm("_ZN2Tz8LightCur7FadeOutEv");
extern "C" void func_00293eb0(void) asm("_ZN2Tz6JmInfo4ExitEv");
typedef void (*VFn)(u32);
extern "C" void func_00274ee8(u32) asm("_ZN2Tz6Jiminy6WMInitEP9ALLOCATOR");
extern "C" u32 func_00289310(u32) asm("_ZN2Tz6Select12isCursorMoveEv");
void func_00274ac8(...) asm("_ZN2Tz6Jiminy13JmCommonLeaveEv");
typedef void (*VCall20)(void*);
typedef void (*VCall16)(void*);
typedef u32 (*Method1)(u32);
typedef void (*VFn73d8)(u32 a0, u8 a1, u32 a2);
typedef void (*Fn_0031d8f8)(u32, u32);
typedef void (*Fn_0031d9b8)(u32);
typedef void (*Fn_0031f968)(u32);
typedef void (*Fn_0031f9c0)(u32);
typedef void (*Fn_00321de8)(u32);
typedef void (*Fn_00321e60_dtor)(u32);
typedef void (*Fn_00321e60_mgr)(u32, u32);
typedef void (*Fn_00321ef8)(u32);
typedef void (*Fn_00321f70_dtor)(u32);
typedef void (*Fn_00321f70_mgr)(u32, u32);
typedef void (*Fn_00322008)(u32);
typedef void (*Fn_00322080_dtor)(u32);
typedef void (*Fn_00322080_mgr)(u32, u32);
typedef void (*Fn_00322118_dtor)(u32);
typedef void (*Fn_00322118_mgr)(u32, u32);
typedef void (*Fn_003221b0)(u32);
typedef void (*Fn_00322908)(u32, u32);
typedef void (*Fn_00322a98)(u32);
typedef void (*Fn_00322a10)(u32, u32);
typedef void (*Fn_00322b10_dtor)(u32);
typedef void (*Fn_00322b10_mgr)(u32, u32);
typedef void (*FnMgr)(u32, u32);
void func_00242fc8(s32 a0) asm("_ZN2Tz7SubMenu4ExitEi");
void func_002430d8(const char* a0) asm("_ZN2Tz7SubMenu11SetLeadDataEPKc");
extern "C" u32 YS_STATUS_IsBattleMode(void) asm("_ZN2YS6STATUS12IsBattleModeEv");
extern "C" u32 func_001dc9d0(u32) asm("_ZN3ryj6EFFECT8is_aliveEv");
extern "C" void RECOM_FLAG_clear_0019f578(u32) asm("_ZN2YS10RECOM_FLAG5clearEv");

// Per-frame party update: sets flag bit 0x100000 once battle mode starts, then updates star time,
// the handle timer and MP drive, and runs func_00187750 (its result is returned).
u32 func_00175af8(u32 party) {
    u32 savedParty = party;
    u32 bit = 0x00100000;

    u32 flags = YS_PARTY(party)->flags_108;
    if ((flags & bit) == 0) {
        if (YS_STATUS_IsBattleMode() != 0) {
            flags = YS_PARTY(savedParty)->flags_108;
            flags |= bit;
            YS_PARTY(savedParty)->flags_108 = flags;
        }
    }

    YS__PARTY__update_star(savedParty);
    YS__PARTY__tick_handle_timer(savedParty);
    YS__PARTY__exec_mpdrive(savedParty);
    return func_00187750(savedParty);
}
}  // namespace p6

// 00175b68 (src/anon/batch_w27.cpp)
namespace p7 {
void field_static_init_destruct(u32, u32, u32, u32) asm("_Z26field_static_init_destructjjjj");
void YS__OBJ__StopEndAll(u32, u32, u32, u32) asm("_Z19YS__OBJ__StopEndAlljjjj");
void idset256_add(u32, u32, u32, u32) asm("_Z12idset256_addjjjj");
void ATTRACT_delete_all(void) asm("_Z18ATTRACT_delete_allv");
void Tz__MenuFile__free(u32, u32, u32, u32) asm("_Z18Tz__MenuFile__freejjjj");
struct S102c90 {
    void* vt;
    u32 f4;
    u8 f8;
    u8 pad9[11];
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f32;
    u32 f36;
    u32 f40;
};
extern S102c90 field_mode asm("field_mode");
extern u32 proc_vtable asm("proc_vtable");
void* YS__OBJ__Each(void*) asm("YS__OBJ__Each");
void YS__OBJ__stop_end(void*, u32) asm("YS__OBJ__stop_end");
void YS__OBJ__set_wish_dir(void*, void*) asm("YS__OBJ__set_wish_dir");  // obj_set_float1644_from_pair
void YS__STDOBJ___OVR_post_exec(void*) asm("YS__STDOBJ___OVR_post_exec");

// Party member post-update: when its vtable slot 33 returns true, sets its wish direction from the
// vector at offset 16, then runs the standard object post-update.
void YS__PARTY___OVR_post_exec(void** o) {
    u32 t[4] __attribute__((aligned(16)));
    if ((*(s32 (**)(void*))(*(u8**)o + 132))(o)) {
        asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(t), "r"((u8*)o + 16) : "$8", "memory");
        YS__OBJ__set_wish_dir(o, t);  // obj_set_float1644_from_pair
    }
    YS__STDOBJ___OVR_post_exec(o);
}
}  // namespace p7

// 00175bb8 (src/anon/batch_w86.cpp)
namespace p8 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QWord {
    f32 v[4];
    QWord() {}
    QWord(const QWord& o) { QCOPY(this, &o); }
} __attribute__((aligned(16)));
struct Info { u8 p0[8]; u32 f8; };
struct Obj { u8 p0[12]; Info* info; QWord pos; u8 p32[320]; s32 f352; u8 p356[4]; u32 f360; };
static inline bool Flag(Obj* o)
{
    u32 f = o->f360;
    bool result = false;
    if (f & 4) {
        u32 m = f & 8;
        result = m == 0;
    }
    return result;
}
double fptodp(f32) asm("fptodp");  // float_to_double
s32 dpcmp(double, double) asm("dpcmp");  // double_compare

// Returns 1 if a party character wants to move in its input direction (has movement and
// is allowed to turn), else 0.
s32 YS__PARTY___OVR_is_wish_dir(Obj* o)
{
    QWord v = o->pos;
    bool ok = false;
    if (0.0f < v.v[3] && (dpcmp(fptodp(v.v[0]), 0.0) != 0 || v.v[2] != 0.0f)) ok = true;
    bool no = !ok;
    if (no) return 0;
    if (Flag(o)) return 1;
    if (!(o->info->f8 & 0x100)) return 0;
    s32 zero = 0;
    s32 neg = o->f352 < zero;
    return neg == 0;
}
}  // namespace p8

// 00175c88 (src/anon/batch_w2414_nsa.cpp)
namespace p9 {
struct W1621Msg { u16 id; u16 arg; u32 flags; W1621Rec20 rec; };
struct W1621Obj;
struct W1621Ent { u16 a; u16 kind; };
typedef s32 (*W1621Fn)(...);
typedef void (*W1621VFn)(...);
struct W1621Obj { W1621Fn* vt; };
s32 YS__PARTY__check_blow_recov(u8*, W1621Msg*) asm("YS__PARTY__check_blow_recov");
void YS__PARTY__exec_item(u8*, W1621Ent*, W1621Rec20*, s32) asm("YS__PARTY__exec_item");
u8* p175c88_get_ability(u8*) asm("_ZN2YS5PARTY11get_abilityEv");
s32 YS__PARTY__check_combo_continue(u8*, u8) asm("YS__PARTY__check_combo_continue");
void YS__PLAYER__exec_command_camera(u8*, W1621Ent*) asm("YS__PLAYER__exec_command_camera");
void YS__PLAYER__cast_magic(u8*, u16) asm("YS__PLAYER__cast_magic");
W1621Ent* p175c88_lookup(u16) asm("_Z21YS__COMMAND_ELEM__Getjjjj");
static inline u32 W1621A(u8* p) { return YS_PARTY(p)->flags_160 & 4; }
static inline u32 W1621B(u8* p) { return YS_PARTY(p)->flags_160 & 8; }
static inline u32 W1621C(u8* p) { return YS_PARTY(p)->flags_160 & 0x10; }
static inline bool W1621Any(u8* p) { return W1621A(p) || W1621B(p) || W1621C(p); }

// Runs a command message for a party member (attack, combo continue, item, magic,
// camera command). Checks ability and state flags, sets the pending MP cost and
// returns the entry that handled it (probably null if refused).
W1621Ent* YS__PARTY__exec_command(u8* p, W1621Msg* m)
{
    u8 buf[16];  /* unused local: the original frame has 16 bytes of locals (debug buffer?) */
    YS_PARTY(p)->flags_10c &= ~0x40000;
    if (m->flags & 2) {
        if (W1621Any(p) || YS_PARTY(p)->motion_id == 5) {
            W1621Obj* o = (W1621Obj*)YS_PARTY(p)->ctl;
            ((W1621VFn)o->vt[8])(o, p, 1);
        }
    }
    if (YS_PARTY(p)->flags_108 & 0x20000) {
        if ((m->flags & 1) == 0)
            YS_PARTY(p)->flags_108 = (YS_PARTY(p)->flags_108 & ~0x20000) | 0x40000;
    }
    if (YS_PARTY(p)->flags_10c & 4) {
        if (!(m->flags & 4))
            YS_PARTY(p)->flags_10c &= ~4;
    }
    if (YS__PARTY__check_blow_recov(p, m)) return 0;
    if (m->flags & 8) {
        if (((W1621Obj*)p)->vt[32](p)) return 0;
    }
    W1621Ent* entry = p175c88_lookup(m->id);
    if (entry->kind == 0) return 0;
    *(W1621Rec20*)&YS_PARTY(p)->field_9f4 = m->rec;
    if (YS_PARTY(p)->flags_588 & 0x80) YS__PLAYER__exec_command_camera(p, entry);
    switch (entry->kind) {
    case 1: {
        u8 x = (YS_PARTY(p)->flags_108 & 0x2000000) || (((YsPartyAbility*)p175c88_get_ability(p))->flags_14 & 0x2000);
        if (YS__PARTY__check_combo_continue(p, x)) { ((W1621VFn)((W1621Obj*)p)->vt[31])(p); break; }
        return 0;
    }
    case 0x16d:
        if (YS__PARTY__check_combo_continue(p, 1)) { ((W1621VFn)((W1621Obj*)p)->vt[31])(p); break; }
        return 0;
    case 3:
        YS__PARTY__exec_item(p, entry, &m->rec, 1);
        break;
    case 2:
        if (!YS__PARTY__check_combo_continue(p, 1)) return 0;
        YS_PARTY(p)->field_490 = m->arg;
        YS_PARTY(p)->pending_mp_cost = ((u8*)m)[5];
        YS__PLAYER__cast_magic(p, m->id);
        break;
    default:
        ((W1621VFn)((W1621Obj*)p)->vt[38])(p, entry);
        break;
    }
    YS_PARTY(p)->flags_108 &= ~0x2000000;
    return entry;
}
}  // namespace p9

// 00175f68 (src/anon/batch_w1986_nsa.cpp)
namespace p10 {
struct W1986Ob;
struct W1986Vt {
    void* f[15];
    s32 (*get)(W1986Ob*);
    void* g[2];
    void (*act)(W1986Ob*);
};
struct W1986Ob {
    W1986Vt* vt;
    u8 pad4[0x9b0];
    s16* p9b4;
};
struct W1986Ch { u8 pad[0x4e]; u16 id; };
struct W1986Tg {
    u8 pad0[8];
    W1986Ch* ch;
    u8 padc[0x57c];
    u32 flags;
    u8 pad58c[0x56c];
    W1986Ob* obj[4];
};
W1986Tg* YS__PARTY__GetByPart(u32) asm("YS__PARTY__GetByPart");
s32 func_0019c5d0(W1986Ob*) asm("func_0019c5d0");
void YS__WEAPON__force_destroy(W1986Ob*) asm("YS__WEAPON__force_destroy");
void* func_001d1438(s32) asm("func_001d1438");
W1986Ch* func_0016e920(void*) asm("func_0016e920");
void YS__CACHE_BUFF__RemoveByPriority(s32) asm("YS__CACHE_BUFF__RemoveByPriority");
s32 YS__WEAPON_ENTRY__Get(u32, u32) asm("YS__WEAPON_ENTRY__Get");
void func_0016ef58(u32, u32, s32, s32, s32) asm("func_0016ef58");
void func_00170888(u32) asm("func_00170888");
void YS__PARTY__set_weapon(W1986Tg*, s32, u32) asm("YS__PARTY__set_weapon");
s32 func_00103b38(void) asm("func_00103b38");
void func_001617d8(void) asm("func_001617d8");
void* sysdata_get_member_part_entry(u32) asm("sysdata_get_member_part_entry");
s32 objentry_find_friend_priority(void*) asm("objentry_find_friend_priority");
static inline s32 W1986_hid(W1986Ob* o) { return o->p9b4 ? *o->p9b4 : -1; }

// Swaps the weapon of a party member: destroys the old weapon object, frees its
// cache, looks up the new weapon entry and attaches it.
void YS__PARTY__ChangeWeapon(u32 a, u32 b, u32 c, u32 d) asm("_Z23YS__PARTY__ChangeWeaponjjjj");
void YS__PARTY__ChangeWeapon(u32 a, u32 b, u32 c, u32 d)
{
    s32 nb = 0;
    W1986Tg* t = YS__PARTY__GetByPart(b);
    s32 priority;
    s32 h;
    u32 id;
    s32 q;
    if (t != 0) {
        W1986Ob* o = t->obj[c];
        priority = o->vt->get(o);
        h = W1986_hid(o);
        nb = func_0019c5d0(o);
        YS__WEAPON__force_destroy(o);
        *(u32*)&t->obj[c] = 0;
        id = t->ch->id;
        if (id != 53 && (t->flags & 0x1000000) && c == 0) {
            id = func_0016e920(func_001d1438(0))->id;
        }
    } else {
        q = (s32)sysdata_get_member_part_entry(b);
        priority = objentry_find_friend_priority((void*)q);
        switch (priority) {
        case 2410:
            h = 5;
            break;
        case 2420:
            h = 6;
            break;
        default:
            return;
        }
        priority++;
        id = func_0016e920((void*)q)->id;
    }
    YS__CACHE_BUFF__RemoveByPriority(priority);
    q = YS__WEAPON_ENTRY__Get(id, d);
    func_0016ef58(id, c, q, priority, h);
    func_00170888(a);
    if (t == 0) return;
    YS__PARTY__set_weapon(t, q, c);
    if (nb == 0) t->obj[c]->vt->act(t->obj[c]);
    if (func_00103b38()) func_001617d8();
}
}  // namespace p10

// 00176168 (src/anon/batch_w1810_nsa.cpp)
namespace p11 {
/* Built with -fno-strict-aliasing (the _nsa rule in the Makefile). */

void YS__MOTION__start_2(int, int, float, float) asm("YS__MOTION__start_2");
void* w1810_area_alloc(u32) asm("_ZN4AREA5AllocEj");
int w1810_getcharadata(u32) asm("_ZN2Tz6JmInfo12GetCharaDataEj");
void w1810_set_mode(void*, int) asm("_ZN2YS6MOTION8set_modeEi");
int YS__PLAYER__is_changing(void*) asm("YS__PLAYER__is_changing");
void YS__WEAPON__WEAPON(void*, int, void*, u32, int, int) asm("YS__WEAPON__WEAPON");
struct W1810S8 { u8 pad[0x4e]; u16 h; };
struct W1810Sub { u8 pad[0x14]; int a; u8 p2[4]; int b; u8 p3[0x10]; float f; };
struct W1810Obj;
struct W1810VT { void* p[15]; int (*f3c)(W1810Obj*); };
struct W1810Obj { W1810VT* vt; u8 pad[4]; W1810S8* s8; };

// Gives party member `o` weapon slot `n`: creates the weapon object with the right model
// (a special one for form change), stores it and starts the weapon motion matching the
// owner.
void YS__PARTY__set_weapon(W1810Obj* o, u32 id, int n)
{
    W1810Sub* s = (W1810Sub*)YS_PARTY(o)->motion;
    int k;
    if ((YS_PARTY(o)->flags_588 & 0x80) && YS__PLAYER__is_changing(o) != 0 && n == 0) {
        k = 2301;
    } else {
        k = o->vt->f3c(o);
        k += n + 1;
    }
    u8* p = (u8*)w1810_area_alloc(0xa10);
    YS__WEAPON__WEAPON(p, w1810_getcharadata(id), o, o->s8->h, n, k);
    YS_PARTY(o)->field_af8[n] = p;
    w1810_set_mode(p + 0x140, s->b);
    YS__MOTION__start_2((int)(p + 0x140), s->a, 0.0f, s->f);
}
}  // namespace p11

// 00176258 (src/anon/batch_w44.cpp)
namespace p12 {
typedef s32 (*IFn)(void*);
typedef void (*VFn)(void*);
typedef void (*VFn3)(void*, u32, u32);
typedef u32 (*AllocFn)(void*, u32, s32);
s32 func_0019c5d0(void*) asm("func_0019c5d0");

// Returns whether a party member is holding a weapon.
s32 YS__PARTY__have_weapon(u8* o) {
    void** p = (void**)YS_PARTY(o)->field_af8;
    for (s32 i = 0; i < 2; i++) {
        void* e = *p++;
        if (e && !func_0019c5d0(e)) return 1;
    }
    return 0;
}
}  // namespace p12

// 001762c0 (src/anon/tiny_auto80_solver.cpp)
namespace p13 {
u32 func_0016a080(u32, u32, u32, u32, u32, u32, u32, u32) asm("func_0016a080");
u32 func_001762c0(u32, u32) asm("func_001762c0");
u32 sklt_find(u32, u32, u32, u32, u32, u32, u32, u32) asm("sklt_find");

struct YsSklt176 { u32 field_0; s16 field_4[1]; };  // skeleton record from sklt_find: s16 table at 0x4
// Returns the index of a bone in the object's skeleton.
u32 func_001762c0(u32 obj, u32 boneIdx) {
    u32 savedIdx = boneIdx;
    u32 sklt = ((u32(*)(u32))func_0016a080)(obj);
    sklt = ((u32(*)(u32))sklt_find)(sklt);
    return (u32)(s32)((YsSklt176*)sklt)->field_4[savedIdx];
}
}  // namespace p13

// 001762f8 (src/anon/batch_w95.cpp)
namespace p14 {
struct TaskB { u8 pad0[4]; f32 t; u8 pad8[8]; u32 mode; u8 pad20[28]; void* fn; };
struct EvInfo { u8 pad[4]; u8 kind; };
struct HitEv { u8 pad0[32]; EvInfo* info; u8 pad36[2]; u8 type; u8 pad39; s32 power; };
struct ActObj;
struct ActVt { u8 pad[96]; s32 (*canHit)(ActObj*); void* slot100; void (*onHit)(ActObj*, HitEv*); };
struct ActMask { u32 a, b, c; };
struct ActObj { ActVt* vt; u8 pad4[2036]; u32 flags; u8 pad2044[704]; ActMask mask; };
static inline u8 IsGuardKind(HitEv* e) { return (u32)(e->info->kind - 5) < 2; }
typedef unsigned int u128  asm("u128")__attribute__((mode(TI)));
TaskB* func_00102c18(s32, s32, void (*)(void)) asm("func_00102c18");
void YS__PATTERN__Convert(u32, HitEv*, ActObj*) asm("YS__PATTERN__Convert");
void YS__BTLOBJ__add_damage(ActObj*, HitEv*) asm("YS__BTLOBJ__add_damage");
s32 func_0018ca48(u8) asm("func_0018ca48");
void dk__GAUGE__damageSmall(ActObj*) asm("dk__GAUGE__damageSmall");
void dk__GAUGE__damageMiddle(ActObj*) asm("dk__GAUGE__damageMiddle");
void dk__GAUGE__damageLarge(ActObj*) asm("dk__GAUGE__damageLarge");
void func_00186148(ActObj*, HitEv*) asm("func_00186148");

// Override for when a party member takes a hit: skips guarded hits, converts
// the attack pattern, adds damage and shakes the HP gauge by damage size.
void YS__PARTY___OVR_exec_damage(ActObj* o, HitEv* e) {
    if ((o->flags & 4) || o->vt->canHit(o)) {
        if (!IsGuardKind(e)) return;
    }
    ActMask* m = &o->mask;
    YS__PATTERN__Convert((o->mask.a | m->b) & ~m->c, e, o);
    YS__BTLOBJ__add_damage(o, e);
    if (!IsGuardKind(e)) {
        if (o->flags & 4) dk__GAUGE__damageLarge(o);
        else switch (func_0018ca48(e->type)) {
        case 3: dk__GAUGE__damageMiddle(o); break;
        case 4: dk__GAUGE__damageLarge(o); break;
        case 0: if (e->power > 0) dk__GAUGE__damageSmall(o); break;
        default: dk__GAUGE__damageSmall(o); break;
        }
    }
    o->vt->onHit(o, e);
    func_00186148(o, e);
}
}  // namespace p14

// 00176458 (src/anon/batch_w291.cpp)
namespace p15 {
struct W291C17 { u8 pad[19]; u8 b19; u8 b20; };
struct W291B17 { u8 pad[4]; u32 f4; u8 pad8[32]; W291C17* p40; };
struct W291D17 { u8 pad[8]; u32 f8; };
struct W291A17 { u8 pad[12]; W291D17* p12; u8 pad16[248]; union { u32 f264; W291B17* f264p; }; u8 pad268[84]; u32 f352; u8 pad356[1060]; u32 f1416; };
s32 func_001a3a78() asm("func_001a3a78"); void YS__ATTACK_WORK__draw_refmark(W291B17**, s32, s32, W291B17**) asm("YS__ATTACK_WORK__draw_refmark"); s32 YS__OBJ__is_jump() asm("YS__OBJ__is_jump");  // obj_is_enabled
void YS__BTLOBJ__exec_reflect_default(W291A17*, W291B17*, W291B17*, s32, f32) asm("YS__BTLOBJ__exec_reflect_default"); void YS__PARTY__dec_combo(W291A17*) asm("YS__PARTY__dec_combo");
void YS__PARTY__hitback(W291A17*, W291B17*, W291B17*) asm("YS__PARTY__hitback");
static inline bool w291_h1(W291A17* s) { return (s->p12->f8 & 2) || (s->f352 & 0x40); }
static inline bool w291_h2(W291A17* s) { return YS__OBJ__is_jump() || w291_h1(s); }

// Override for when a party member's attack is reflected: draws the reflect
// mark, cuts the combo and knocks the attacker back.
void YS__PARTY___OVR_exec_reflect(W291A17* s, W291B17** b, W291B17** c)
{
    s->f264 |= 0x2000000;
    u8 x = (*b)->p40->b19;
    u8 y = (*c)->p40->b20;
    if (x == 2 || y == 2) {
        YS__ATTACK_WORK__draw_refmark(b, func_001a3a78(), 13, c);
        return;
    }
    bool locked = w291_h2(s);
    if (locked || (x == 0 && y == 0)) {
        YS__ATTACK_WORK__draw_refmark(b, func_001a3a78(), 13, c);
        YS__BTLOBJ__exec_reflect_default(s, *b, *c, -1, -1.0f);
        YS__PARTY__dec_combo(s);
        return;
    }
    s32 k = (s->f1416 & 0x80) ? 11 : 12;
    YS__ATTACK_WORK__draw_refmark(b, func_001a3a78(), k, c);
    YS__PARTY__hitback(s, *b, *c);
    (*b)->f4 |= 0x40;
}
}  // namespace p15

// 00176620 (src/anon/batch_w217.cpp)
namespace p16 {
void YS__PARTY__dec_combo(u32*) asm("YS__PARTY__dec_combo");
void YS__BTLOBJ__exec_reflect_default(u32*, u32, f32, u32, u32) asm("YS__BTLOBJ__exec_reflect_default");

// Party member bounces off a wall: sets a flag, drops the combo and reflects.
void YS__PARTY___OVR_exec_reflect_bg(u32* a, u32 b) {
    a[66] |= 0x2000000;
    YS__PARTY__dec_combo(a);
    return YS__BTLOBJ__exec_reflect_default(a, b, -1.0f, 0, -1);
}
}  // namespace p16

// 00176680 (src/anon/batch_w245.cpp)
namespace p17 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QW {
    f32 x, y, z, w;
    QW() {}
    QW(const QW& o) { QCOPY(this, &o); }
    QW& operator=(const QW& o) { if (this != &o) QCOPY(this, &o); return *this; }
} __attribute__((aligned(16)));
static inline QW Scale(const QW& a, f32 s) {
    QW out;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(&out), "r"(&a), "f"(s) : "$8", "memory");
    return out;
}
struct Obj { u8 pad[320]; u8 sub[16]; };
QW ys_attack_dir_xz() asm("ys_attack_dir_xz");
void func_0016aef0(Obj*, QW*) asm("func_0016aef0");
void YS__BTLOBJ__set_hitback(Obj*, QW*, f32) asm("YS__BTLOBJ__set_hitback");
void YS__MOTION__start_2(void*, s32, f32, f32) asm("YS__MOTION__start_2");
void func_0017f5e0(void*, s32, s32, f32, f32) asm("func_0017f5e0");
void func_00176a60(Obj*, f32) asm("func_00176a60");

// Party member hit back: faces the attack, gets pushed back and plays the hit motion.
void YS__PARTY__hitback(Obj* s) {
    QW v;
    v = ys_attack_dir_xz();
    QW t = Scale(v, -1.0f);
    func_0016aef0(s, &t);
    YS__BTLOBJ__set_hitback(s, &v, 200.0f);
    YS__MOTION__start_2(s->sub, 42, 0.0f, 0.0f);
    func_0017f5e0(s->sub, 0, 0, 0.0f, 0.0f);
    func_00176a60(s, 80.0f);
}
}  // namespace p17

// 00176760 (src/anon/auto80_199_queue.cpp)
namespace p18 {
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
u32 YS__MOTION__start_2(...) asm("YS__MOTION__start_2");
u32 func_0017f5e0(...) asm("func_0017f5e0");
typedef u32 (*Fn001c9110)(u32);
typedef u32 (*VirtFn)(Obj*, Arg*);
typedef u32 (*Func_001db610_cb)(u32, u32);
typedef u32 (*Method1)(u32);

// Party override attack: starts attack motion 151 and the next motion.
u32 YS__PARTY___OVR_attack(u32 party) {
    u32 motion = (u32)YS_PARTY(party)->motion;
    f32 zero = 0.0f;

    ((u32(*)(u32, u32, f32, f32))YS__MOTION__start_2)(motion, 151, zero, zero);
    return ((u32(*)(u32, u32, u32, f32, f32))func_0017f5e0)(motion, 0, 0, zero, zero);
}
}  // namespace p18

// 001767b8: virtual (PARTY vtable): reset the motion (never written before)
namespace p_67b8 {
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");
void motion_push(u8*, s32, f32, f32, void*) asm("_ZN2YS6MOTION4pushEiffPFvPNS_3OBJEE");

// Starts party motion 151 and queues the next motion.
s32 func_001767b8(u8* o) asm("func_001767b8");
s32 func_001767b8(u8* o) {
    u8* m = YS_PARTY(o)->motion;
    f32 z = 0.0f;
    YS__MOTION__start_2(m, 151, z, z);
    motion_push(m, 0, z, z, 0);
    return 1;
}
}  // namespace p_67b8

// 00176818 (src/anon/batch_wcx2.cpp)
namespace p_6818 {
void func_0017f540(u8*, u32, f32, f32) asm("func_0017f540");
void YS__OBJ___OVR_fall(u8*) asm("YS__OBJ___OVR_fall");
void YS__PARTY___OVR_fall(u8* p) asm("YS__PARTY___OVR_fall");
void YS__PARTY___OVR_fall(u8* p) {
    if (!(YS_PARTY(p)->flags_168 & 0x10)) func_0017f540(YS_PARTY(p)->motion, 4, 16.0f, 0.0f);
    YS__OBJ___OVR_fall(p);
}
}  // namespace p_6818

// 00176868 (src/anon/batch_wcx2.cpp)
namespace p20 {
typedef s32 (*Fn5)(void*, void*, u32, void*, u32, u32, u8, u32);
u8* func_00177860(u8*) asm("func_00177860");
void YS__PARTY__blow_recov(u8*) asm("YS__PARTY__blow_recov");
void YS__PARTY__reset_combo(u8*) asm("YS__PARTY__reset_combo");  // set_bytes_2820_2821
u8* func_00176fb0(u8*, s32) asm("func_00176fb0");
s32 YS__PARTYATTACK__is_active(u8*, u8*) asm("YS__PARTYATTACK__is_active");
void YS__PARTY__partyattack(u8*, u8*, u32) asm("YS__PARTY__partyattack");

// Handles recovery from being knocked back (blow) for a party member: starts the
// recovery or a counterattack when the input/state allows. Returns nonzero if
// it acted.
s32 YS__PARTY__check_blow_recov(u8* p, p9::W1621Msg* msg)
{
    u32 f = ((YsPlayerC*)YS_PARTY(p)->ctl)->flags_8;
    YsPartyRec130* t = (YsPartyRec130*)YS_PARTY(p)->field_130;
    if (f & 0x40) {
        if (f & 0x800) return 0;
        if (YS_PARTY(p)->field_f8 < t->field_58) return 0;
        if (YS_PARTY(p)->flags_7f8 & 4) return 0;
        if (msg->flags & 2) {
            if (((YsPartyParam*)func_00177860(p))->flags_0 & 0x100000) {
                YS__PARTY__blow_recov(p);
                return 1;
            }
        }
        if (!(msg->flags & 8)) return 0;
        YS__PARTY__reset_combo(p);  // set_bytes_2820_2821
        u8* q = func_00176fb0(p, 40);
        if (q) {
            if (YS__PARTYATTACK__is_active(q, p)) {
                YS__PARTY__partyattack(p, q, YS_PARTY(p)->lockon + 4);
                return 1;
            }
        }
    }
    return 0;
}
}  // namespace p20

// 00176970 (src/anon/batch_w1809_nsa.cpp)
namespace p21 {
struct W1809V4 {
    f32 x, y, z, w;
    W1809V4() {}
    W1809V4& operator=(const W1809V4& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    void zero() { asm volatile("vsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(this) : "memory"); }
} __attribute__((aligned(16)));
struct W1809O76;
struct W1809C76 { virtual void m0(); virtual void m1(); virtual void fn(W1809O76*, W1809V4*); };
struct W1809S76 { u8 pad[0x50]; f32 f50; f32 f54; };
struct W1809O76 {
    u8 pad0[12]; W1809C76* p0c; W1809V4 v10; u8 pad20[0x110]; W1809S76* p130; u8 pad134[0xc]; u8 x140[0x10];
};
void YS__MOTION__start_2(void*, s32, f32, f32) asm("YS__MOTION__start_2");
void func_0017f5e0(void*, s32, s32, f32, f32) asm("func_0017f5e0");
void func_0016aef0(W1809O76*, W1809V4*) asm("func_0016aef0");

// Knock-back recovery for a party member: starts recovery motion 40 and sets the new speed: the
// remaining speed if there is one (else zero), with Y always set to the recovery up speed.
void YS__PARTY__blow_recov(W1809O76* o) {
    W1809S76* s = o->p130;
    YS__MOTION__start_2(o->x140, 40, 0.0f, 0.0f);
    func_0017f5e0(o->x140, 4, 0, 0.0f, 0.0f);
    W1809V4 t;
    if (o->v10.w > 0.0f) {
        t = o->v10;
        t.w = s->f54;
        func_0016aef0(o, &o->v10);
    } else {
        t.zero();
    }
    t.y = s->f50;
    o->p0c->fn(o, &t);
    o->v10.zero();
}
}  // namespace p21

// 00176a60 (src/anon/tiny_auto80_queue.cpp)
namespace p22 {
typedef void (*Fn_002cec50)(u32, u32);
typedef void (*Fn_002cf170)(u32, u32, u32, u32);
typedef u32  (*Fn_002cf1b8)(u32, u32);
typedef void (*Fn_002ead20)(u32, u32, u32);
typedef void (*Fn_002ebc38)(u32, u32, f32);
typedef void (*Fn_002ecdb0)(u32);
typedef void (*Fn_002ecdf8)(u32, u32);
typedef void (*Fn_002ece48)(u32, u32);
typedef void (*Fn_002ed478)(u32);
typedef void (*Fn_002f0798)(u32);
typedef void (*Fn_002f07c8)(u32);

void func_00176a60(u32 party, u32 a1, u32 a2, f32 starTime, u32 a4, u32 a5, u32 a6, u32 a7) {
    YS_PARTY(party)->star_time = starTime;
}
}  // namespace p22

// 00176a68 (src/anon/tiny_auto80_queue.cpp)
namespace p23 {
typedef void (*Fn_002cec50)(u32, u32);
typedef void (*Fn_002cf170)(u32, u32, u32, u32);
typedef u32  (*Fn_002cf1b8)(u32, u32);
typedef void (*Fn_002ead20)(u32, u32, u32);
typedef void (*Fn_002ebc38)(u32, u32, f32);
typedef void (*Fn_002ecdb0)(u32);
typedef void (*Fn_002ecdf8)(u32, u32);
typedef void (*Fn_002ece48)(u32, u32);
typedef void (*Fn_002ed478)(u32);
typedef void (*Fn_002f0798)(u32);
typedef void (*Fn_002f07c8)(u32);
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");

// Counts down a party member's invincibility (star) time.
void YS__PARTY__update_star(u32 party) {
    f32 starTime = YS_PARTY(party)->star_time;
    if (0.0f < starTime) {
        f32 remain = dk_vsync_func_frame_time;
        remain = (f32)(starTime - remain);
        YS_PARTY(party)->star_time = remain;
    }
}
}  // namespace p23

// 00176a90 (src/anon/batch_w60.cpp)
namespace p24 {
extern u32 ys_status_flags asm("ys_status_flags");
s32 YS__BTLOBJ___OVR_is_star(void*) asm("YS__BTLOBJ___OVR_is_star");
s32 YS__EVENT__IsScene(void) asm("YS__EVENT__IsScene");
void TASK_MANAGER__create_thread(u32, s32, u32, void (*)(), s32) asm("TASK_MANAGER__create_thread");
u8* func_00102788(u32, s32, u32, void (*)()) asm("func_00102788");

// Returns 1 if the party member is invincible (flag or timer).
s32 YS__PARTY___OVR_is_star(u8* p) {
    s32 result = 0;
    if (YS__BTLOBJ___OVR_is_star(p) || (YS_PARTY(p)->flags_10c & 0x10000) || 0.0f < YS_PARTY(p)->star_time || (ys_status_flags & 2) || YS__EVENT__IsScene()) result = 1;
    return result;
}
}  // namespace p24

// 00176b20 (src/anon/tiny_auto80_queue.cpp)
namespace p25 {
typedef u32  (*Fn_002cf1b8)(u32, u32);
extern u8 ys_player asm("ys_player");
extern "C" u32 func_0017df58(...) asm("func_0017df58");

// Returns the party member at index: 0 is the player, else ally index-1.
u32 func_00176b20(u32 index) {
    if (index != 0u) {
        return func_0017df58((u32)((s32)index + (-1)));
    }
    return *(u32*)&ys_player;
}
}  // namespace p25

// 00176b58 (src/anon/batch_w59.cpp)
namespace p26 {
typedef void (*VFn)(void);
void func_002fd188(void (*)(void)) asm("func_002fd188");  // pool_alloc_block
u32 func_00176b20(s32) asm("func_00176b20");
s32 func_0016a070(u32) asm("func_0016a070");
u32 func_001d14a0(void) asm("func_001d14a0");

// Returns the party member of the given kind, or 0.
u32 YS__PARTY__GetByPart(s32 id) {
    s32 i;
    for (i = 0; i < 3; i++) {
        u32 o = func_00176b20(i);
        if (o && func_0016a070(o) == id) return o;
    }
    if (id == 1) return func_001d14a0();
    return 0;
}
}  // namespace p26

// 00176be0 (src/anon/batch_w60.cpp)
namespace p27 {
void* func_001a3a78(void) asm("func_001a3a78");
s32 ryj__PAX__start(void*, s32, s32, s32, s32, void*) asm("ryj__PAX__start");  // scan_list_by_half
void TASK_MANAGER__create_thread(u32, s32, u32, void (*)(), s32) asm("TASK_MANAGER__create_thread");
u8* func_00102788(u32, s32, u32, void (*)()) asm("func_00102788");

// Party member: starts the prize heal effect or extends its time.
void YS__PARTY__prize_recov(u8* p, f32 v) {
    if (YS_PARTY(p)->prize_recov_effect == 0 && !(YS_PARTY(p)->flags_160 & 0x4000)) {
        s32 h = ryj__PAX__start(func_001a3a78(), 6, 0, 1, 10004, p);  // scan_list_by_half
        YS_PARTY(p)->prize_recov_effect = h;
        YS_PARTY(p)->prize_recov_time = v;
    } else if (YS_PARTY(p)->prize_recov_time < v) {
        YS_PARTY(p)->prize_recov_time = v;
    }
}
}  // namespace p27

// 00176c68 (src/anon/batch_w45.cpp)
namespace p28 {
typedef void (*VFn)(u8*);
typedef void (*VFn3)(u8*, u32, u32);
void func_001dc840(u32) asm("func_001dc840");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");

// count down a timer; release the handle when it expires (or when forced by flag 0x4000)
void YS__PARTY__tick_handle_timer(u8* party) {
    u32 h = (u32)YS_PARTY(party)->prize_recov_effect;
    if (h) {
        f32 t = YS_PARTY(party)->prize_recov_time - dk_vsync_func_frame_time;
        YS_PARTY(party)->prize_recov_time = t;
        if ((YS_PARTY(party)->flags_160 & 0x4000) || t <= 0.0f) {
            func_001dc840(h);
            YS_PARTY(party)->prize_recov_effect = 0;
        }
    }
}
}  // namespace p28

// 00176cd0 (src/anon/batch_w51.cpp)
namespace p29 {
typedef s32 (*VFnI)(void*);
typedef void (*VFn)(void*);
typedef void (*VFn1)(void*, u32);
s32 YS__OBJ__is_exist(u32) asm("YS__OBJ__is_exist");
u32 func_0016a070(void*) asm("func_0016a070");
s32 voice_table_pick(u32, u32, u32, u32*) asm("voice_table_pick");
void YS__STDOBJ___OVR_voice(void*, s32, u32) asm("YS__STDOBJ___OVR_voice");

// Party member voice: plays a voice line, choosing by its state.
void YS__PARTY___OVR_voice(u8* p, u32 voiceId, u32 voiceArg) {
    if (YS_PARTY(p)->voice == 0) return;
    u32 s2;
    if (YS__OBJ__is_exist(YS_PARTY(p)->field_9f4) && (u8*)YS_PARTY(p)->field_9f4 != p) s2 = func_0016a070((u8*)YS_PARTY(p)->field_9f4);
    else s2 = 0;
    s32 voice = voice_table_pick(func_0016a070(p), voiceId, s2, &voiceArg);
    if (voice >= 0) YS__STDOBJ___OVR_voice(p, voice, voiceArg);
}
}  // namespace p29

// 00176d68 (src/anon/batch_w31.cpp)
namespace p30 {
typedef void (*VFn)(void*);
u8* TASK_MANAGER__create_thread(u32, s32, u32, void*, s32) asm("TASK_MANAGER__create_thread");
void dk__Field__execTitle_task(void) asm("dk__Field__execTitle_task");
extern u32 field_task_manager asm("field_task_manager");
void TitleStart(bool) asm("_ZN2dk5Field10TitleStartEb");
void* func_0016a070(void*) asm("func_0016a070");
u32 YS__VOICE__GetPartyNum(void*, int) asm("YS__VOICE__GetPartyNum");
void YS__STDOBJ___OVR_voice(void*, u32, int) asm("YS__STDOBJ___OVR_voice");
void voice_part(void*, int) asm("_ZN2YS5PARTY10voice_partEi");

// YS PARTY: play a party member's voice.
void voice_part(void* self, int n) {
    YS__STDOBJ___OVR_voice(self, YS__VOICE__GetPartyNum(func_0016a070(self), n), 0);
}
}  // namespace p30

// 00176db0 (src/anon/tiny_auto80_fptr4.cpp)
namespace p31 {
u32 YS__OBJ__get_collision15_bone_matrix(u32, u32, u32, u32) asm("YS__OBJ__get_collision15_bone_matrix");

// Gets the bone matrix of one of the party member's weapons.
u32 YS__PARTY__get_bone_matrix_weapon(u32 party, u32 weaponIdx, u32 a2, u32 a3) {
    u32 callArg0 = party, callArg1 = weaponIdx, callArg2 = a2, callArg3 = a3;
    callArg0 = (u32)YS_PARTY(callArg0)->field_af8[callArg1];
    callArg1 = callArg2;
    return YS__OBJ__get_collision15_bone_matrix(callArg0, callArg1, callArg2, callArg3);
}
}  // namespace p31

// 00176dd8 (src/anon/batch_w230.cpp)
namespace p32 {
/* 00176dd8 */
union W230U16 { u16 h; u8 c; };
struct W230T { char p[0xb2c]; W230U16 h2c; u16 h2e; void* w30; };
struct W230A { char p[4]; u16 h4; };
void* func_0016a070(void*) asm("func_0016a070");
void YS__MOTION__start_2(void*, int, f32, f32) asm("YS__MOTION__start_2");
void func_0017f5e0(void*, int, int, f32, f32) asm("func_0017f5e0");

// Party item use: records the item and target, starts the item motion and the item effect.
void YS__PARTY__exec_item(W230T* t, W230A* a1, void** a2, u32 a3) {
  t->h2c.h = a1->h4;
  if (*a2) t->w30 = func_0016a070(*a2); else t->w30 = 0;
  t->h2e = a3;
  YS__MOTION__start_2((char*)t + 320, 9, 8.0f, 0.0f);
  func_0017f5e0((char*)t + 320, 0, 0, 0.0f, 0.0f);
}
}  // namespace p32

// 00176e78 (src/anon/tiny_auto80_queue.cpp)
namespace p33 {
typedef u32  (*Fn_002cf1b8)(u32, u32);
extern "C" u32 func_0016a070(...) asm("func_0016a070");
extern "C" u32 func_001a3458(...) asm("func_001a3458");

// Returns 1 when flag 0x400000 is set or `check` is 0; otherwise returns func_001a3458(target,
// func_0016a070()).
u32 func_00176e78(u32 party, u32 target, u32 check) {
    u32 result = 1u;
    u32 flags = YS_PARTY(party)->flags_588;
    flags = (u32)(flags & 0x00400000u);
    if (flags == 0u) {
        u32 savedTarget = target;
        if (check != 0u) {
            result = func_001a3458(savedTarget, func_0016a070());
        }
    }
    return result;
}
}  // namespace p33

// 00176ec8 (src/anon/tiny_auto80_solver.cpp)
namespace p34 {
u32 YS__PARTY___OVR__dead(u32) asm("YS__PARTY___OVR__dead");
u32 YS__BTLOBJ___OVR__dead(u32, u32, u32, u32, u32, u32, u32, u32) asm("YS__BTLOBJ___OVR__dead");

// Party override death: plays death reaction 2, then runs the battle object death.
u32 YS__PARTY___OVR__dead(u32 party) {
    u32 savedParty = party;
    void (**vt)() = *(void (***)())party;
    ((void (*)(u32, u32, u32))vt[21])(party, 2, 0);
    return ((u32(*)(u32))YS__BTLOBJ___OVR__dead)(savedParty);
}
}  // namespace p34

// 00176f00 (src/anon/batch_wcx2.cpp)
namespace p_6f00 {
s32 YS__SHEET__is_mpdrive(u32) asm("YS__SHEET__is_mpdrive");
s32 func_001b58a8() asm("func_001b58a8");
u8* func_00177860(u8*) asm("_ZN2YS5PARTY11get_abilityEv");
void sheet_add_mpdrive_time(u32, f32) asm("sheet_add_mpdrive_time");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
// Party member: counts the MP charge (MP drive) time down each frame while it is active.
void YS__PARTY__exec_mpdrive(u8* p) asm("YS__PARTY__exec_mpdrive");
void YS__PARTY__exec_mpdrive(u8* p) {
    if (!YS_PARTY(p)->sheet_p) return;
    if (!YS__SHEET__is_mpdrive((u32)YS_PARTY(p)->sheet_p)) return;
    if (YS_PARTY(p)->flags_7f8 & 4) return;
    if ((YS_PARTY(p)->flags_588 & 0x80) && func_001b58a8()) return;
    f32 k = -dk_vsync_func_frame_time;
    u8* param = func_00177860(p);
    sheet_add_mpdrive_time((u32)YS_PARTY(p)->sheet_p, k * ((YsPartyParam*)param)->mpdrive_time_rate);
}
}  // namespace p_6f00

// 00176fb0 (src/anon/auto80_199_queue.cpp)
namespace p36 {
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
s32 find_slot_by_byte(u32) asm("find_slot_by_byte");
typedef u32 (*Fn001c9110)(u32);
typedef u32 (*VirtFn)(Obj*, Arg*);
typedef u32 (*Func_001db610_cb)(u32, u32);
typedef s32 (*Cb_0028d730)(u32);
typedef u32 (*Method1)(u32);

// Returns a slot value of the party member found by byte search in its
// field_af0 table (probably the active ability slot).
u32 func_00176fb0(u32 party) {
    u32 result = 0;
    u32 savedParty = party;
    u32 table = YS_PARTY(party)->field_af0;

    if (table == 0) {
        return result;
    }

    party = table;
    s32 slot = find_slot_by_byte(party);  // find_slot_by_byte
    if (slot < 0) {
        return result;
    }

    u32 tableAddr = YS_PARTY(savedParty)->field_af0;
    party = (u32)(slot * 68);
    tableAddr += party;
    result = tableAddr + 4;
    return result;
}
}  // namespace p36

// 00177008 (src/anon/batch_w1621.cpp)
namespace p_7008 {
// 16-byte vector; the u8 member makes stores to it alias like the original (no strict aliasing).
struct W1621V4 {
    union { struct { f32 x, y, z, w; }; u8 b[16]; };
    W1621V4& operator=(const W1621V4& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
// VU0: normalize xyz in place, return the old length.
static inline f32 W1621Norm(W1621V4* v) {
    f32 len;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
        : "=f"(len) : "r"(v) : "$8", "memory");
    return len;
}
// VU0: all four lanes times s.
static inline W1621V4 operator*(const W1621V4& a, f32 s) {
    W1621V4 out;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&out), "r"(&a), "f"(s) : "$8", "memory");
    return out;
}
struct W1621Flags { u32 b0:1; u32 b1:1; u32 rest:30; };
// Reaction parameters (second argument).
struct W1621Act {
    u8 pad0[4];
    W1621Flags fl;   // 0x04
    union { u16 motion; u8 mb[2]; };  // 0x08 (union: load must not move above the record copy)
    u16 motion2;     // 0x0a
    f32 speed;       // 0x0c
    f32 f10;         // 0x10
    f32 f14;         // 0x14
    f32 lo;          // 0x18
    f32 hi;          // 0x1c
    u8 pad20[0x18];
    f32 f38;         // 0x38
    f32 f3c;         // 0x3c
};
struct W1621Ctl;
struct W1621CtlVt { void* f0; void* f4; void (*set)(W1621Ctl*, u8*, W1621V4*); };
struct W1621Ctl { W1621CtlVt* vt; };
struct W1621Pl { u8 pad0[0xc]; W1621Ctl* ctl; u8 pad10[0x9f4 - 0x10]; W1621Rec20 rec; };
extern YsPartyPref* ys_pref_player asm("ys_pref_player");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");
void func_0017f5e0(u8*, s32, s32, f32, f32) asm("func_0017f5e0");
u32 kn__Friend__notify_player(s32, W1621Rec20*) asm("kn__Friend__notify_player");
W1621V4 YS__OBJ__get_dir(u8*) asm("YS__OBJ__get_dir");
f32 func_0016c4e8(u8*) asm("func_0016c4e8");
f32 YS__PARTY__collision_offset_to_target(u8*, W1621Rec20*, W1621V4*) asm("YS__PARTY__collision_offset_to_target");
void YS__PARTY__reset_combo(u8*) asm("YS__PARTY__reset_combo");
f32 YS__MATH__JumpHeightToUpTime(f32) asm("YS__MATH__JumpHeightToUpTime");
s32 func_00190140(W1621Rec20*) asm("func_00190140");
s32 YS__OBJ__is_jump(u8*) asm("YS__OBJ__is_jump");

#define W1621CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((hi) < (x) ? (hi) : (x)))

static inline bool W1621Valid(W1621Rec20* r) { return func_00190140(r) && r->w[0]; }
static inline bool W1621Bit1(W1621Act* e) { return e->fl.b1; }
static inline u32 W1621Busy(u8* p) { return ((YsPlayerC*)YS_PARTY(p)->ctl)->flags_8 & 2; }
static inline u32 W1621Hold(u8* p) { return YS_PARTY(p)->flags_160 & 0x40; }
static inline bool W1621Any2(u8* p) { return W1621Busy(p) || W1621Hold(p); }
// Starts a party member's attack motion from record `r`: resets the combo, aims
// at the target with collision offset, computes jump speed/height and notifies
// the friend AI.
void YS__PARTY__partyattack(u8* p, W1621Act* e, W1621Rec20* r) asm("YS__PARTY__partyattack");
void YS__PARTY__partyattack(u8* p, W1621Act* e, W1621Rec20* r)
{
    W1621V4 v;
    u8* mot = YS_PARTY(p)->motion;
    ((W1621Pl*)p)->rec = *r;
    f32 a = 0.0f;
    YS__MOTION__start_2(mot, e->motion, a, a);
    if (a < e->speed) {
        if (!YS__OBJ__is_jump(p)) YS__PARTY__reset_combo(p);
        f32 lo = e->lo;
        f32 hi = e->hi;
        f32 w;
        if (W1621Valid(r)) {
            w = e->f10;
            if (W1621Bit1(e)) w += func_0016c4e8(p);
            f32 base = YS__PARTY__collision_offset_to_target(p, r, &v);
            a = W1621CLAMP(-v.y, e->f14, w);
            v.y = 0.0f;
            f32 d = W1621Norm(&v) - base + e->f3c;
            w = W1621CLAMP(d / YS__MATH__JumpHeightToUpTime(a), lo, hi);
        } else {
            w = hi;
            a = e->speed;
            v = YS__OBJ__get_dir(p);
        }
        v.w = w;
        v.y = a;
        W1621Ctl* o = ((W1621Pl*)p)->ctl;
        o->vt->set(o, p, &v);
        YS_PARTY(p)->jump_land_motion = 5;
    } else if (W1621Any2(p)) {
        if (W1621Valid(r)) {
            f32 base = YS__PARTY__collision_offset_to_target(p, r, &v);
            f32 d = (W1621Norm(&v) - base + e->f3c) * ys_pref_player->move_dist_scale;
            *(W1621V4*)YS_PARTY(p)->vel = v * W1621CLAMP(d, e->lo, e->hi);
        }
    }
    func_0017f5e0(mot, e->motion2, 0, e->f38, 0.0f);
    kn__Friend__notify_player(1, r);
    YS_PARTY(p)->flags_108 &= ~0x2000000;
}
}  // namespace p_7008

// 001773b8 (src/anon/batch_w3688.cpp)
namespace p_73b8 {
struct __attribute__((aligned(16))) Vec {
    f32 x, y, z, w;
    Vec& operator=(const Vec& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
};
static inline Vec vsub(const Vec& a, const Vec& b) {
    Vec out;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&out), "r"(&a), "r"(&b) : "memory");
    return out;
}
struct P { f32 x, y, z; u32 k; Vec b; };
void YS__TARGET__make_collision(u32, P*) asm("YS__TARGET__make_collision");
s32 YS__OBJ__search_collision(u32, s32, s32) asm("YS__OBJ__search_collision");
void YS__COLLISION__set(P*, u32, s32) asm("YS__COLLISION__set");

// Returns the combined collision radius of an object and its target and writes the
// vector between their collision centers.
f32 YS__PARTY__collision_offset_to_target(u32 a0, u32 a1, Vec* out) asm("YS__PARTY__collision_offset_to_target");
f32 YS__PARTY__collision_offset_to_target(u32 obj, u32 target, Vec* out) {
    P p[2];
    p[0].k = 0;
    YS__TARGET__make_collision(target, &p[0]);
    P* q = &p[1];
    s32 c = YS__OBJ__search_collision(obj, 3, -1);
    Vec* b1 = &p[0].b;
    Vec* b2 = &p[1].b;
    YS__COLLISION__set(q, obj, c);
    *out = vsub(*b1, *b2);
    return p[0].y + p[1].y;
}
}  // namespace p_73b8

// 00177460 (src/anon/batch_w12.cpp)
namespace p39 {
void YI__IMAGE__Init(void*, void*) asm("YI__IMAGE__Init");
void YI__IMAGE__InitLoadImage(void*) asm("YI__IMAGE__InitLoadImage");  // obj_dispatch_bitfield64
void func_00138c10(void*, s32) asm("func_00138c10");
void YS__OBJ__is_valid(u32) asm("YS__OBJ__is_valid");  // list_contains_ptr
void func_0016bd60(u32, s32) asm("func_0016bd60");
void func_00177498(void*) asm("func_00177498");
void SpriteImage_change(void*, void*) asm("_ZN2dk11SpriteImage6changeEPv");
void COUNTER_alertLoop(u8*) asm("_ZN2dk7COUNTER9alertLoopEv");
void TalkCamera_ensureTask(void*, void*) asm("_ZN2dk10TalkCamera10ensureTaskEP4TASK");
void trap_obj_idle(u32**) asm("_ZN2YS13trap_obj_idleEP8BD_VALUE");
void PARTY_hook(u8*, void*) asm("_ZN2YS5PARTY4hookEPNS_2VME");
void YS__OBJ__can_look(u32, u32, u32, u32) asm("_Z17YS__OBJ__can_lookjjjj");
bool EFFECT_is_waiting(u8*) asm("_ZN3ryj6EFFECT10is_waitingEv");
s32 JmReport_GetData(s16*) asm("_ZN2Tz8JmReport7GetDataEj");
void ScisSpriteMessage_draw(u8*) asm("_ZN2dk17ScisSpriteMessage4drawEv");

void PARTY_hook(u8* self, void* vm) {
    func_00177498(self);
    YS_PARTY(self)->hook_vm = (u32)vm;
}
}  // namespace p39

// 00177498 (src/anon/tiny_auto80_queue.cpp)
namespace p40 {
typedef void (*Fn_002cec50)(u32, u32);
typedef void (*Fn_002cf170)(u32, u32, u32, u32);
typedef u32  (*Fn_002cf1b8)(u32, u32);
typedef void (*Fn_002ead20)(u32, u32, u32);
typedef void (*Fn_002ebc38)(u32, u32, f32);
typedef void (*Fn_002ecdb0)(u32);
typedef void (*Fn_002ecdf8)(u32, u32);
typedef void (*Fn_002ece48)(u32, u32);
typedef void (*Fn_002ed478)(u32);
typedef void (*Fn_002f0798)(u32);
typedef void (*Fn_002f07c8)(u32);
extern "C" u32 func_0016c7d8(...) asm("func_0016c7d8");
extern "C" u32 YS__VM__dtor(...) asm("YS__VM__dtor");

// Destroys a party character's hook script VM.
void func_00177498(u32 party) {
    u32 arg = party, vm, savedParty;
    savedParty = arg;
    vm = YS_PARTY(arg)->hook_vm;
    arg = vm;
    if (vm != 0u) {
        ((void(*)(u32))YS__VM__dtor)(arg);
        arg = vm;
        ((void(*)(u32))func_0016c7d8)(arg);
        YS_PARTY(savedParty)->hook_vm = 0u;
    }
}
}  // namespace p40

// 001774e0 (src/anon/auto80_199_queue.cpp)
namespace p41 {
typedef void (*Fn0)(void);
typedef void (*Fn2)(u32, u32);
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
typedef void (*VCall4)(Obj*, u32);
u32 YS__VM__exec(u32, u32) asm("YS__VM__exec");
void func_00177498(u32) asm("func_00177498");
typedef void (*FnA0)(u32);
typedef void (*VirtCall)(u32 a0, u32 a1, u32 a2);
typedef void (*VirtCall2)(u32 a0, u32 a1);
typedef u32 (*Fn001c9110)(u32);
typedef u32 (*VirtFn)(Obj*, Arg*);
typedef void (*Cb)(u32);
typedef void (*Fn_001d8270)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8310)(u32 a0);
typedef void (*Fn_001d8470)(u32 a0);
typedef void (*Fn_001d8578)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8bd0)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d9288)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef u32 (*Func_001db610_cb)(u32, u32);
typedef void (*Fn1)(u32);
typedef void (*Fn_0028e080)(u32, u32);
typedef void (*VFn)(u32);
typedef void (*VCall20)(void*);
typedef void (*VCall16)(void*);
typedef u32 (*Method1)(u32);
typedef void (*VFn73d8)(u32 a0, u8 a1, u32 a2);
typedef void (*Fn_0031d8f8)(u32, u32);
typedef void (*Fn_0031d9b8)(u32);
typedef void (*Fn_0031f968)(u32);
typedef void (*Fn_0031f9c0)(u32);
typedef void (*Fn_00321de8)(u32);
typedef void (*Fn_00321e60_dtor)(u32);
typedef void (*Fn_00321e60_mgr)(u32, u32);
typedef void (*Fn_00321ef8)(u32);
typedef void (*Fn_00321f70_dtor)(u32);
typedef void (*Fn_00321f70_mgr)(u32, u32);
typedef void (*Fn_00322008)(u32);
typedef void (*Fn_00322080_dtor)(u32);
typedef void (*Fn_00322080_mgr)(u32, u32);
typedef void (*Fn_00322118_dtor)(u32);
typedef void (*Fn_00322118_mgr)(u32, u32);
typedef void (*Fn_003221b0)(u32);
typedef void (*Fn_00322908)(u32, u32);
typedef void (*Fn_00322a98)(u32);
typedef void (*Fn_00322a10)(u32, u32);
typedef void (*Fn_00322b10_dtor)(u32);
typedef void (*Fn_00322b10_mgr)(u32, u32);
typedef void (*FnMgr)(u32, u32);

// Runs the party member's hook VM script for this frame (skipped while flag 0x40000 of flags_160
// is set) and calls func_00177498 when the script returns 1. Returns 0 if there is no hook VM,
// else 1.
u32 YS__PARTY__exec_hook(u32 party) {
    u32 savedParty = party;
    u32 vm = YS_PARTY(party)->hook_vm;
    if (vm == 0) {
        return 0;
    }

    u32 flags = YS_PARTY(savedParty)->flags_160;
    if ((flags & 0x00040000u) != 0) {
        return 1;
    }

    if (YS__VM__exec(vm, 0) == 1) {
        func_00177498(savedParty);
    }

    return 1;
}
}  // namespace p41

// 00177540 (src/anon/batch_w44.cpp)
namespace p42 {
typedef s32 (*IFn)(void*);
typedef void (*VFn)(void*);
typedef void (*VFn3)(void*, u32, u32);
typedef u32 (*AllocFn)(void*, u32, s32);
void YS__PARTY__hide_hilt(void*) asm("YS__PARTY__hide_hilt");

// Party member puts its weapons away and hides the weapon hilt.
void YS__PARTY__leave_weapon(u8* o) {
    void** p = (void**)YS_PARTY(o)->field_af8;
    for (s32 i = 0; i < 2; i++) {
        void* e = *p++;
        if (e) (*(VFn**)e)[18](e);
    }
    YS__PARTY__hide_hilt(o);
}
}  // namespace p42

// 001775a8 (src/anon/tiny_auto80_queue.cpp)
namespace p43 {
typedef void (*Fn_002cec50)(u32, u32);
typedef void (*Fn_002cf170)(u32, u32, u32, u32);
typedef u32  (*Fn_002cf1b8)(u32, u32);
typedef void (*Fn_002ead20)(u32, u32, u32);
typedef void (*Fn_002ebc38)(u32, u32, f32);
typedef void (*Fn_002ecdb0)(u32);
typedef void (*Fn_002ecdf8)(u32, u32);
typedef void (*Fn_002ece48)(u32, u32);
typedef void (*Fn_002ed478)(u32);
typedef void (*Fn_002f0798)(u32);
typedef void (*Fn_002f07c8)(u32);
extern "C" u32 YS__WEAPON__appear(...) asm("YS__WEAPON__appear");

// Party member: makes both of its weapons appear.
void func_001775a8(u32 party) {
    u32* weapon = (u32*)((u32)party + (s32)(2808));
    for (s32 i = 1; i >= 0; --i, ++weapon) {
        u32 wp = weapon[0];
        if (wp != 0u) {
            YS__WEAPON__appear(wp);
        }
    }
}
}  // namespace p43

// 001775f8 (src/anon/batch_w19.cpp)
namespace p44 {
void func_001940f0(void*, s32) asm("func_001940f0");

// Shows the three hilt parts of the party member's model.
void YS__PARTY__show_hilt(void* p) {
    func_001940f0(p, 2);
    func_001940f0(p, 12);
    func_001940f0(p, 22);
}
}  // namespace p44

// 00177638 (src/anon/batch_w20.cpp)
namespace p45 {
void func_00194108(void*, u32) asm("func_00194108");

// Hides the three hilt parts of the party member's model.
void YS__PARTY__hide_hilt(void* p) {
    func_00194108(p, 2);
    func_00194108(p, 12);
    func_00194108(p, 22);
}
}  // namespace p45

// 00177678 (src/anon/batch_w1669.cpp)
namespace p46 {
struct W1669Pair { u32 a, b; };
struct W1669Tri { u32 a, b; f32 c; };
extern W1669Pair ti_path_list asm("ti_path_list");
extern W1669Pair ti_interval_voice_list asm("ti_interval_voice_list");
extern W1669Pair menu_window_list asm("menu_window_list");
extern W1669Tri dk_vsync_game_speed_lerp asm("dk_vsync_game_speed_lerp");
void func_001a1460(u32) asm("_ZN2YS5SHEET6reloadEv");
void func_001bc688(void*) asm("_ZN2YS12COMMAND_SLOT5clearEv");
f32 kn__vrandf_range(f32, f32) asm("_Z16kn__vrandf_rangejjjjjjjj");
void Ti__Path__static_init_body(u32 a0, u32 a1, u32, u32) asm("_Z26Ti__Path__static_init_bodyjjjj");
void unit_002e5f70__static_init_body(u32 a0, u32 a1, u32, u32) asm("_Z31unit_002e5f70__static_init_bodyjjjj");
void menu_window_list_static_init(u32 a0, u32 a1, u32, u32) asm("_Z28menu_window_list_static_initjjjj");
void unit_0014c7f0__static_init_and_destroy(u32 a0, u32 a1, u32, u32) asm("_Z38unit_0014c7f0__static_init_and_destroyjjjj");
void dk__Area__static_init_and_destroy(int a0, int a1) asm("_Z33dk__Area__static_init_and_destroyii");

void YS__PARTY___OVR_menu_out(u8* p) {
    u32 x = (u32)YS_PARTY(p)->sheet_p;
    if (x) func_001a1460(x);
}
}  // namespace p46

// 001776a8 (src/anon/tiny_auto80_queue.cpp)
namespace p47 {
typedef void (*Fn_002cec50)(u32, u32);
typedef void (*Fn_002cf170)(u32, u32, u32, u32);
typedef u32  (*Fn_002cf1b8)(u32, u32);
typedef void (*Fn_002ead20)(u32, u32, u32);
typedef void (*Fn_002ebc38)(u32, u32, f32);
typedef void (*Fn_002ecdb0)(u32);
typedef void (*Fn_002ecdf8)(u32, u32);
typedef void (*Fn_002ece48)(u32, u32);
typedef void (*Fn_002ed478)(u32);
typedef void (*Fn_002f0798)(u32);
typedef void (*Fn_002f07c8)(u32);
extern u8 ys_player asm("ys_player");
extern "C" u32 func_0017df58(...) asm("func_0017df58");
extern "C" u32 func_00176b20(...) asm("func_00176b20");

// Calls the menu-closed method (vtable slot 35) on each of the three party members.
void YS__PARTY__MenuOut(void) {
    u32 idx = 0u;
    do {
        u32 member = func_00176b20(idx);
        idx = (u32)(idx + 1u);
        if (member != 0u) {
            u32 vtbl = YS_PARTY(member)->vt;
            u32 fn = ((u32*)vtbl)[35];
            ((void(*)(u32))(u32)fn)(member);
        }
    } while ((s32)idx < 3);
}
}  // namespace p47

// 001776f8 (src/anon/tiny_wrappers_more.cpp)
namespace p48 {
u32 YS__SHEET__save(u32, u32, u32, u32) asm("YS__SHEET__save");

u32 YS__PARTY___OVR_menu_in(u32 party, u32 a1, u32 a2, u32 a3) {
    return YS__SHEET__save((u32)YS_PARTY(party)->sheet_p, a1, a2, a3);
}
}  // namespace p48

// 00177710 (src/anon/tiny_auto80_queue.cpp)
namespace p49 {
typedef void (*Fn_002cec50)(u32, u32);
typedef void (*Fn_002cf170)(u32, u32, u32, u32);
typedef u32  (*Fn_002cf1b8)(u32, u32);
typedef void (*Fn_002ead20)(u32, u32, u32);
typedef void (*Fn_002ebc38)(u32, u32, f32);
typedef void (*Fn_002ecdb0)(u32);
typedef void (*Fn_002ecdf8)(u32, u32);
typedef void (*Fn_002ece48)(u32, u32);
typedef void (*Fn_002ed478)(u32);
typedef void (*Fn_002f0798)(u32);
typedef void (*Fn_002f07c8)(u32);
extern u8 ys_player asm("ys_player");
extern "C" u32 func_0017df58(...) asm("func_0017df58");
extern "C" u32 func_00176b20(...) asm("func_00176b20");

// Calls the same update method (vtable slot 34) on each of the three party members.
void func_00177710(void) {
    u32 idx = 0u;
    do {
        u32 member = func_00176b20(idx);
        idx = (u32)(idx + 1u);
        if (member != 0u) {
            u32 vtbl = YS_PARTY(member)->vt;
            u32 fn = ((u32*)vtbl)[34];
            ((void(*)(u32))(u32)fn)(member);
        }
    } while ((s32)idx < 3);
}
}  // namespace p49

// 00177760 (src/anon/batch_w76.cpp)
namespace p50 {
typedef void (*VFn)(void*);
typedef void (*VFn2)(void*, u32);
s32 func_001b58a8(u8*, u32, u32, u32) asm("func_001b58a8");
void func_001b59c0(u8*, u32, u32, u32) asm("func_001b59c0");
s32 YS__OBJ__is_exist(u8*) asm("YS__OBJ__is_exist");
void func_0016cce8(u32, s32, u32*, s32, s32) asm("func_0016cce8");
typedef void (*VFn4)(void*, u32, u32, u32);

// Attack-hit override: runs the base hit handler; when it does not handle the hit and flag 0x4000
// is set, forwards it to the linked object (if alive and flagged) through vtable slot 29. Then
// posts event 15 with (a, b) to the member's script VM.
void YS__PARTY___OVR_attack_callback(u8* o, u32 a, u32 b, u32 c)
{
    s32 result = func_001b58a8(o, a, b, c);
    u8* sub = YS_PARTY(o)->motion;
    if (result) {
        func_001b59c0(o, a, b, c);
    } else if (YS_PARTY(o)->flags_160 & 0x4000) {
        u8* t = *(u8**)(sub + 252);
        if (YS__OBJ__is_exist(t) && (YS_PARTY(t)->flags_588 & 2))
            (*(VFn4**)t)[29](t, a, b, c);
    }
    if (YS_PARTY(o)->vm) {
        u32 buf[2];
        buf[0] = a;
        buf[1] = b;
        func_0016cce8(YS_PARTY(o)->vm, 15, buf, 2, 0);
    }
}
}  // namespace p50

// 00177850 .. 00177860 YS::PARTY::get_partram / get_ability (src/yasui/libys/party.cpp)
namespace p_party {
u32 PARTY_get_partram(u8* self) asm("_ZN2YS5PARTY11get_partramEv");
u32 PARTY_get_partram(u8* self) {
    u32 p = (u32)YS_PARTY(self)->sheet_p;
    return (u32)((YsSheet*)p)->partram;
}

u32 PARTY_get_ability(u8* self) asm("_ZN2YS5PARTY11get_abilityEv");
u32 PARTY_get_ability(u8* self) {
    u32 sheet = (u32)YS_PARTY(self)->sheet_p;
    return (u32)&((YsSheet*)sheet)->ability;
}
}  // namespace p_party

// 00177870 (src/anon/tiny_auto80_queue.cpp)
namespace p51 {
typedef u32  (*Fn_002cf1b8)(u32, u32);
extern "C" u32 func_00177860(...) asm("func_00177860");
extern "C" u32 YS__SHEET__is_mpdrive(...) asm("YS__SHEET__is_mpdrive");

// Returns 1 if MP drive mode is on in the party settings and this member's sheet is in
// MP drive.
u32 func_00177870(u32 party) {
    u32 savedParty = party;
    u32 result = 0u;
    u32 flags = ((YsPartyParam*)func_00177860())->flags_c;
    flags = (u32)(flags & 0x0800u);
    if (flags != 0u) {
        result = (u32)(0u < YS__SHEET__is_mpdrive((u32)YS_PARTY(savedParty)->sheet_p));
    }
    return result;
}
}  // namespace p51

// 001778c0 (src/anon/auto80_199_queue.cpp)
namespace p52 {
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
u32 func_00177870(u32) asm("func_00177870");
u32 func_00177860(...) asm("func_00177860");
u32 YS__OBJ__is_jump(...) asm("YS__OBJ__is_jump");
u32 func_001778c0(u32, u32) asm("func_001778c0");
typedef u32 (*Fn001c9110)(u32);
typedef u32 (*VirtFn)(Obj*, Arg*);
typedef u32 (*Func_001db610_cb)(u32, u32);
typedef s32 (*Cb_0028d730)(u32);
typedef u32 (*Method1)(u32);

// Returns nonzero when the party member's combo count plus `arg1` has reached the air or ground
// maximum (depending on whether it is jumping), i.e. no combo hits are left. Returns 1 when flag
// 0x20 of flags_168 is set and 0 when func_00177870 is true.
u32 func_001778c0(u32 party, u32 arg1) {
    u32 savedParty = party;
    u32 savedArg1 = arg1;

    if (func_00177870(savedParty) != 0) {
        return 0;
    }

    if ((YS_PARTY(savedParty)->flags_168 & 0x20) != 0) {
        return 1;
    }

    if (YS__OBJ__is_jump(savedParty) != 0) {  // obj_is_enabled
        u32 comboCount = YS_PARTY(savedParty)->combo_count;
        u32 param = func_00177860(savedParty);
        comboCount += savedArg1;
        s8 comboMax = ((YsPartyParam*)param)->combo_max_air;
        return (u32)(((s32)comboCount < (s32)comboMax) ^ 1);
    }

    u32 comboCount = YS_PARTY(savedParty)->combo_count;
    u32 param = func_00177860(savedParty);
    comboCount += savedArg1;
    s8 comboMax = ((YsPartyParam*)param)->combo_max_ground;
    return (u32)(((s32)comboCount < (s32)comboMax) ^ 1);
}
}  // namespace p52

// 00177958 (src/anon/tiny_auto80_queue.cpp)
namespace p53 {
typedef u32  (*Fn_002cf1b8)(u32, u32);
extern "C" u32 func_001778c0(...) asm("func_001778c0");

// Returns 1 if this party member passes a check and a field is 2 or more.
u32 func_00177958(u32 party) {
    u32 savedParty = party;
    u32 result = 0u;
    if (func_001778c0(party, 0u) != 0u) {
        u32 tmp = YS_PARTY(savedParty)->field_b05;
        tmp = (u32)(tmp < 2u);
        result = (u32)(tmp < 1u);
    }
    return result;
}
}  // namespace p53

// 00177998 (src/anon/tiny_jal_wrappers_flex.cpp)
namespace p54 {
u32 YS__BTLOBJ__add_mp(u32, u32, u32, u32) asm("YS__BTLOBJ__add_mp");

// Party member: pays the pending MP cost of a spell and clears it.
u32 func_00177998(u32 party, u32 a1, u32 a2, u32 a3) {
    u32 callArg0 = party, mpDelta = a1, callArg2 = a2, callArg3 = a3, result = 0u, savedParty = 0u;
    callArg2 = 0u;
    savedParty = callArg0;
    mpDelta = (u32)YS_PARTY(callArg0)->pending_mp_cost;
    mpDelta = (u32)(0u - mpDelta);
    result = YS__BTLOBJ__add_mp(callArg0, mpDelta, callArg2, callArg3);
    YS_PARTY(savedParty)->pending_mp_cost = (u8)0u;
    return result;
}
}  // namespace p54

// 001779d0 (src/anon/auto80_199_queue.cpp)
namespace p55 {
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
u32 YS__OBJ___OVR_is_control() asm("YS__OBJ___OVR_is_control");
u32 func_001ad938() asm("func_001ad938");
extern u32 ys_status_flags asm("ys_status_flags");
typedef u32 (*Fn001c9110)(u32);
typedef u32 (*VirtFn)(Obj*, Arg*);
typedef u32 (*Func_001db610_cb)(u32, u32);
typedef u32 (*Method1)(u32);

// Returns 1 if a party character can be controlled now (base check passes, no blocking
// state and the no-control status flag is off).
u32 YS__PARTY___OVR_is_control() {
    u32 result = 0;

    if (YS__OBJ___OVR_is_control() != 0) {
        if (func_001ad938() == 0) {
            u32 flags = ys_status_flags;
            flags &= 0x00100000;
            result = (u32)(flags < 1);
        }
    }

    return result;
}
}  // namespace p55

// 00177a28 (src/anon/tiny_auto80.cpp)
namespace p56 {

// Resets the party member's combo state.
void YS__PARTY__reset_combo(u32 party, u32 a1, u32 a2, u32 a3) {  // set_bytes_2820_2821
    u32 partyArg = party, r5 = a1, r6 = a2, r7 = a3, one;
    one = (u32)((s32)0u + (1));
    YS_PARTY(partyArg)->combo_count = (u8)one;
    YS_PARTY(partyArg)->field_b05 = (u8)one;
}
}  // namespace p56

// 00177a38 (src/anon/batch_w5.cpp)
namespace p57 {
typedef void (*VFn)(void*);
void func_00102c18(u32, u32, void (*)(void)) asm("func_00102c18");

// Increment a saturating (max 100) byte counter.
void obj_inc_counter(u8* p) {  // obj_inc_counter
    if (p[0xb04] < 100) p[0xb04]++;
}
}  // namespace p57

// 00177a58 (src/anon/batch_w1.cpp)
namespace p58 {

// Decrement a byte counter, saturating at 0.
void YS__PARTY__dec_combo(u8* p) {
    if (p[0xb04] != 0) p[0xb04]--;
}
}  // namespace p58

// 00177a78 (src/anon/batch_w21.cpp)
namespace p59 {
void obj_inc_counter(void*) asm("obj_inc_counter");
typedef void (*JumpFn)(void*, void*, s32);

void YS__PARTY__add_combo(u8* p) {
    obj_inc_counter(p);
    if (p[2821] < 100) p[2821]++;
}
}  // namespace p59

// 00177ab8 (src/anon/batch_w91.cpp)
namespace p60 {
u8* func_00177860(u8*) asm("func_00177860");
void YS__PARTY__add_combo(u8*) asm("YS__PARTY__add_combo");
void obj_inc_counter(u8*) asm("obj_inc_counter");
void YS__PARTY__reset_combo(u8*) asm("YS__PARTY__reset_combo");  // set_bytes_2820_2821

// Checks if a party member's attack combo may continue: adds to the combo count
// and counters when allowed, else resets the combo. `force` skips the checks.
// Returns nonzero if the combo continues.
u8 YS__PARTY__check_combo_continue(u8* p, u8 force) {
    u32 f;
    if ((YS_PARTY(p)->flags_168 & 0x20) && force) {
        u8 lv = p[2821];
        if (lv < func_00177860(p)[46]) {
            YS__PARTY__add_combo(p);
            goto done;
        }
    }
    f = YS_PARTY(p)->flags_160;
    if ((f & 0x400) && force) {
        obj_inc_counter(p);
        goto done;
    }
    {
        s32 b = 0;
        if (f & 4) goto one;
        if (f & 8) goto one;
        if (f & 0x10) one: b = 1;
        if (!(u8)b) return 0;
    }
    YS__PARTY__reset_combo(p);  // set_bytes_2820_2821
done:
    YS_PARTY(p)->flags_108 &= ~0x02000000;
    return 1;
}
}  // namespace p60

// 00177ba0 (src/anon/batch_w32.cpp)
namespace p61 {
struct Info2c { s8 pad[0x2c]; s8 limit; };
Info2c* func_00177860(void*) asm("func_00177860");

// min(count, limit) with the limit re-fetched.
s32 YS__PARTY__get_combo_num(u8* p) {
    u8 combo = p[0xb04];
    if (combo < func_00177860(p)->limit) return p[0xb04];
    return func_00177860(p)->limit;
}
}  // namespace p61

// 00177bf8 (src/anon/batch_w33.cpp)
namespace p62 {
struct Lim177 { u8 pad[45]; s8 max; };
struct Obj177 { u8 pad[2820]; u8 n; };
Lim177* func_00177860(Obj177*) asm("func_00177860");

s32 YS__PARTY__clamp_to_ability_max(Obj177* p) {
    if (p->n < func_00177860(p)->max) return p->n;
    return func_00177860(p)->max;
}
}  // namespace p62

// 00177c50 (src/anon/batch_w78.cpp)
namespace p63 {
s32 YS__SHEET__is_mpdrive(u32) asm("YS__SHEET__is_mpdrive");
u8* func_00177860(void*) asm("func_00177860");
void YS__BTLOBJ__add_mp(void*, s32, s32) asm("YS__BTLOBJ__add_mp");
void YS__BTLOBJ___OVR_add_hp(void*, s32, u32, u8) asm("YS__BTLOBJ___OVR_add_hp");

// Party member HP change: when taking damage outside MP drive, gains MP in proportion to the
// damage (share of max HP times the party damage-MP rate); then applies the HP change (flag
// cleared when flags_160 has 0x4000).
void YS__PARTY___OVR_add_hp(u8* o, s32 dmg, u32 c, u8 flag) {
    u32 st = (u32)YS_PARTY(o)->sheet_p;
    if (st && !YS__SHEET__is_mpdrive(st) && dmg < 0) {
        f32 ratio = (f32)(-dmg) / (f32)((YsSheet*)YS_PARTY(o)->sheet_p)->max_hp;
        ratio *= ((YsPartyParam*)func_00177860(o))->damage_mp_rate;
        s32 n = (s32)ratio;
        if (n > 0) YS__BTLOBJ__add_mp(o, n, 0);
    }
    if (YS_PARTY(o)->flags_160 & 0x4000) flag = 0;
    YS__BTLOBJ___OVR_add_hp(o, dmg, c, flag);
}
}  // namespace p63

// 00177d30 (src/anon/auto80_199_queue.cpp)
namespace p64 {
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
u32 func_00177860(...) asm("func_00177860");
u32 YS__BTLOBJ__is_damage_motion(u32) asm("YS__BTLOBJ__is_damage_motion");
u32 YS__BTLOBJ___OVR_is_withstand(u32, u32) asm("YS__BTLOBJ___OVR_is_withstand");
typedef u32 (*Fn001c9110)(u32);
typedef u32 (*VirtFn)(Obj*, Arg*);
typedef u32 (*Func_001db610_cb)(u32, u32);
typedef s32 (*Cb_0028d730)(u32);
typedef u32 (*Method1)(u32);

// Override of "withstand" (no flinch) for party members: returns nonzero if
// `party` should not react to `attack`, from its sheet flags, HP and current
// damage motion, else falls back to the battle object rule.
u32 YS__PARTY___OVR_is_withstand(u32 party, u32 attack) {
    u32 savedParty = party;
    u32 savedAttack = attack;
    YsPartyParam* param = (YsPartyParam*)func_00177860(savedParty);
    u32 result;
    s32 tmp = param->flags_c;

    if (tmp < 0) {
        YsSheet* sheet = (YsSheet*)YS_PARTY(savedParty)->sheet_p;
        tmp = sheet->field_8;
        if (tmp == 0) {
            tmp = sheet->hp;
            tmp = (u32)((s32)tmp < 2);
            if (tmp == 0) {
                result = 1;
                goto done;
            }
        }
    }

    tmp = param->flags_10;
    tmp = tmp & 1;
    tmp = (u8)tmp;
    if (tmp != 0) {
        if (YS__BTLOBJ__is_damage_motion(savedParty) != 0) {
            result = 1;
            goto done;
        }
    }

    result = YS__BTLOBJ___OVR_is_withstand(savedParty, savedAttack);

done:
    return result;
}
}  // namespace p64
