/*
 * System overview: Summons (calling a summon charm ally into battle).
 * What it does in the game: creates the summon object, runs the start / appear / leave threads
 * (the party members step out, the summon appears, then everyone returns), counts summons for
 * the battle report and adds Drive time, and handles the Tinker Bell and Genie special cases.
 * Main class: the summon object (YS__SUMMON__SUMMON ctor, summon_obj_dtor/delete; vtable ys_summon_vtable
 * in .data), YS__BTLOBJ__VTABLE_SUMMON__add_hp. Key functions: summon_begin, YS__SUMMON__Start/
 * Appear/Stop/EndThread/Init/IsPlayEvent, SUMMON_Read, SUMMON::IsTinkExist/LeaveTink/
 * MakeGenieFormList, YS__SUMMON__get_tink_msg/pick_rand.
 * Globals: ys_summon_objs (the two summon objects), summon_mode, ys_summon_seen_flags (seen flags).
 * Connections: YS::SACRIFICE (allies leave and return, sacrifice.cpp), YS::SUMMON_TABLE and
 * YS::LIMIT_TABLE (data), YS::MISSION flags, YS::SHEET (Drive time), YS::BATTLE_REPORT,
 * Tz::Config (summon effect option), YS::MOTION, the task manager for the threads.
 */
#include "summon.hpp"
#include "summon_obj.h"

// YS::SUMMON (0x1c7f10-0x1c8d80): the summon object (C2/C1 ctor, D2/D1/D0 dtors; its vtable
// ys_summon_vtable stays retail .data), the summon start / appear / leave threads and the summon
// state: ys_summon_objs (the two summon objects), summon_mode (mode), ys_summon_seen_flags (seen flags).
// The data stays where it is (no definitions here); the static initialiser 0x1c8d40 and its
// _GLOBAL__I_ stub 0x1c8d60 are plain functions, so the retail .ctors entry stays.

struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct Vq {
    f32 x, y, z, w;
    Vq() {}
    Vq(const Vq& o) {
        asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
    }
    Vq& operator=(const Vq& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));

extern "C" {
extern u8 ys_summon_vtable[];
extern u8 kn_friend_vtable[];
extern u8 ys_friend_vtable[];
extern YsSumObj* ys_summon_objs[2];
extern s32 summon_mode;
extern u32 ys_summon_seen_flags[];
extern YsSumGlobal save_data;
extern u32 ys_task_manager;
extern u8* ys_summon_appear_task;
extern YsSumParam* ys_pref_player;
extern YsSumObj* ys_player;
extern f32 dk_vsync_func_frame_time;
extern u32 rand_state;
extern u8 D_00351eb8;
extern u8 ys_mutex_1;

void kn__Friend__Friend_2(void*);
void func_001e02a0(u8*, u8*);
void kn__Friend___OVR_initialize(void*);
void YS__PARTY__dtor_2(void*);
void func_00105110(void*);
void YS__SHEET__add_drive_time(u32, f32);
u8 YS__SUMMON_TABLE__find_index(s32);
void func_001c8d80(void*, s32);
void func_001c8d98(void*, s32);
TASK* TASK_MANAGER__create_thread(u32, s32, s32, void*, s32);
void YS__SACRIFICE__start_for_friends(f32);
void YS__BATTLE_REPORT__IncrementSummonCount(u8);
void func_0014c9d8(s32);
void func_0014c9f0(s32);
void YS__MISSION__set_flags528(s32);
void YS__MISSION__clear_flags528(s32);
void YS__OBJ__StopAllByType(s32, u32);
void YS__OBJ__StopEndAll(s32);
s32 Tz__Config__GetSummonEffect(u32);
YsSumEntry* func_001d6d88(void);
void YS__SUMMON_TABLE__read(YsSumEntry*);
void YS__LIMIT_TABLE__ReadById(u16);
u8* func_001050d8(s32);
u32 func_0016e920(u32);
void func_00188120(u8*, const char*);
void func_001880b0(u8*, const char*);
s32 YS__OBJ__is_exist(YsSumObj*);
void func_00102448(u32, s32);
void YS__SACRIFICE__WaitStable(u32);
void YS__SACRIFICE__return_all(void);
u32 func_0016a070(YsSumObj*);
void YS__STDOBJ___OVR_voice(void*);
u32 func_001a36e0(s32);
s32 func_001a3570(u32);
u64 __udivdi3(u64, u64);
void to_1025f8(u32, TASK*);
YsSumEntry* YS__SUMMON_TABLE__Get(u8);
YsSumObj* func_001d14a0(void);
s32 YS__CACHE_BUFF__IsFlushing(void);
void func_00170320(s32);
void func_00170888(s32);
s32 friend_exists_any(void);
void func_001a1c90(u8*, s32, s32);
const Vq* YS__OBJ__get_pos(YsSumObj*);
void func_001dc920(u32);
void func_001dc840(u32);
void dk__LAYER_MISSION__off(void);
void dk__LAYER_MISSION__on(void);
s32 func_00197920(void);
void YS__MOTION__start_2(u8*, s32, f32, f32);
void func_0017f5e0(u8*, s32, s32, f32, f32);
Vq func_001a7888(const Vq*, u32, f32, f32);
void func_0016ace0(YsSumObj*, Vq*);
}

extern "C" {
void YS__SUMMON__SUMMON(YsSumObj* o, u32 model, void* pos, f32 ang);
s32 YS__SUMMON__IsPlayEvent(u32 id, YsSumObj* o);
void YS__SUMMON__Start(void);
void YS__SUMMON__StartThreadFinalizer(void);
s8 YS__SUMMON__pick_random_genie_form(void);
void func_001c83f8(u32 th);
void func_001c86e8(void);
void YS__SUMMON__EndThread(u32 t);
void func_001c8a70(void);
}
u32 SUMMON_GetMode(void) asm("_ZN2YS6SUMMON7GetModeEv");
void SUMMON_Read(bool) asm("_ZN2YS6SUMMON4ReadEb");

extern "C" {

// 0x1c7f10 / 0x1c7fb8: C2 / C1 constructors of the summon object.
void summon_obj_ctor(YsSumObj* o, u32 model, void* pos, f32 ang)
{
    kn__Friend__Friend_2(o);
    o->vt = (u32)ys_summon_vtable;
    o->flags_588 |= 0x400000;
    o->flags_768 &= ~0x10;
    s32 i;
    for (i = 0; i < 2; i++) {
        if (!ys_summon_objs[i]) { ys_summon_objs[i] = o; break; }
    }
    if (i > 0) func_001e02a0(o->pax_80, ys_summon_objs[0]->pax_80);
    o->field_98 = 1;
    kn__Friend___OVR_initialize(o);
}

// Summon constructor: builds the ally base, sets the summon vtable and flags, registers
// it in a free summon slot and inits it.
void YS__SUMMON__SUMMON(YsSumObj* o, u32 model, void* pos, f32 ang)
{
    kn__Friend__Friend_2(o);
    o->vt = (u32)ys_summon_vtable;
    o->flags_588 |= 0x400000;
    o->flags_768 &= ~0x10;
    s32 i;
    for (i = 0; i < 2; i++) {
        if (!ys_summon_objs[i]) { ys_summon_objs[i] = o; break; }
    }
    if (i > 0) func_001e02a0(o->pax_80, ys_summon_objs[0]->pax_80);
    o->field_98 = 1;
    kn__Friend___OVR_initialize(o);
}

}  // extern "C"

// Destructor chain: summon object -> 0x345c08 class (6 vectors at +3184) -> 0x34ebc8 base.
struct SumBase0 { u32 vt; };
struct SumBase1 : SumBase0 {
    ~SumBase1() { vt = (u32)ys_friend_vtable; YS__PARTY__dtor_2(this); }
};
struct SumVec { u8 d[16]; ~SumVec() {} };
struct SumBase2 : SumBase1 {
    u8 pad[3180];
    SumVec arr[6];
    ~SumBase2() { vt = (u32)kn_friend_vtable; }
};
struct SumObj : SumBase2 {
    __attribute__((always_inline)) ~SumObj()
    {
        s32 i, n;
        vt = (u32)ys_summon_vtable;
        n = 0;
        for (i = 0; i < 2; i++) {
            if (ys_summon_objs[i]) {
                if (ys_summon_objs[i] == (YsSumObj*)this) ys_summon_objs[i] = 0;
                else n++;
            }
        }
        if (n == 0) summon_mode = 0;
    }
};

extern "C" {

// 0x1c8060 / 0x1c8118 / 0x1c81d0: D2 / D1 / D0 destructors.
void func_001c8060(SumObj* p)
{
    p->~SumObj();
}

void summon_obj_dtor(SumObj* p)
{
    p->~SumObj();
}

// Summon object destructor.
void summon_obj_delete(SumObj* p)
{
    p->~SumObj();
    func_00105110(p);
}

// Summon HP change: damage to the summon drains Sora's Drive time by a share of its max
// HP; returns the max HP.
u32 YS__BTLOBJ__VTABLE_SUMMON__add_hp(u8* summon, s32 hp_delta)
{
    if (hp_delta < 0) {
        f32 hp_delta_f = (f32)hp_delta;
        YsSheet* obj = (YsSheet*)((YsSumObj*)summon)->sheet_p;
        f32 drive_delta = ys_pref_player->drive_per_damage;
        f32 max_hp = (f32)obj->max_hp;
        drive_delta = drive_delta * hp_delta_f;
        drive_delta = drive_delta / max_hp;
        YS__SHEET__add_drive_time((u32)ys_player->sheet_p, drive_delta);
    }
    return ((YsSheet*)((YsSumObj*)summon)->sheet_p)->max_hp;
}

// 0x1c8300: start a summon (id), runs the appear thread 0x1c83f8.
void summon_begin(YsSumObj* o, s32 id)
{
    u8 summon_index = YS__SUMMON_TABLE__find_index(id);
    func_001c8d80(&D_00351eb8, 0);
    save_data.summon_id = summon_index;
    summon_mode = 2;
    if (id != 89) {
        if (id == 306) save_data.summon_form = 1;
    } else {
        save_data.summon_form = YS__SUMMON__pick_random_genie_form();
    }
    *(u32*)&o->flags_108 |= 0x104;
    TASK* t = TASK_MANAGER__create_thread(ys_task_manager, 0, 3, (void*)func_001c83f8, 0x2000);
    ys_summon_appear_task = (u8*)t;
    *(u8**)&t->finalizer_p = (u8*)func_001c86e8;
    YS__SACRIFICE__start_for_friends(15.0f);
    YS__SUMMON__Start();
    YS__BATTLE_REPORT__IncrementSummonCount(summon_index);
}

// 0x1c83f8: summon appear thread.
void func_001c83f8(u32 th)
{
    u8 id = save_data.summon_id;
    YsSumEntry* e = YS__SUMMON_TABLE__Get(id);
    YsSumObj* pl = func_001d14a0();
    s32 first = YS__SUMMON__IsPlayEvent(id, pl);
    f32 t;
    if (first) t = ys_pref_player->wait_event;
    else t = ys_pref_player->wait_skip;
    while (YS__CACHE_BUFF__IsFlushing()) {
        t -= dk_vsync_func_frame_time;
        func_00102448(th, 0);
    }
    func_00170320(5000);
    SUMMON_Read(false);
    func_00170888(0);
    while (YS__CACHE_BUFF__IsFlushing() || 0.0f < t || friend_exists_any()) {
        t -= dk_vsync_func_frame_time;
        func_00102448(th, 0);
    }
    *(u32*)&pl->flags_108 |= 1;
    func_001a1c90(pl->sheet_p, 3, save_data.field_3526);
    Vq pos = *YS__OBJ__get_pos(ys_player);
    YsSumObj* o = (YsSumObj*)func_001050d8(3328);
    YS__SUMMON__SUMMON(o, func_0016e920(e->model), &pos, 0.0f);
    if (first) {
        func_001dc920(pl->effect);
        pl->effect = 0;
        func_00188120(o->act_bytes, "appear");
        summon_mode = 1;
        dk__LAYER_MISSION__off();
        while (func_00197920()) func_00102448(th, 0);
        dk__LAYER_MISSION__on();
    } else {
        func_001dc840(pl->effect);
        pl->effect = 0;
        YS__MOTION__start_2(pl->motion, 130, 0.0f, 0.0f);
        func_0017f5e0(pl->motion, 0, 0, 0.0f, 0.0f);
        pos = func_001a7888(&pos, 0x10000, 200.0f, 300.0f);
        func_0016ace0(o, &pos);
        func_00188120(o->act_bytes, "appear_skip");
    }
    summon_mode = 2;
    *(u32*)&pl->flags_108 &= ~1;
    *(u32*)&pl->flags_108 &= ~0x100;
    *(u32*)&pl->flags_108 &= ~4;
    for (s32 i = 0; i < 2; i++) {
        if (ys_summon_objs[i]) ys_summon_objs[i]->flags_108 &= ~1;
    }
}

// 0x1c86e8: end hook of the appear thread.
void func_001c86e8(void)
{
    YS__SUMMON__StartThreadFinalizer();
    ys_summon_appear_task = 0;
}

// Summon start: locks the summon mutex, pauses the menus, sets the mission flag and stops most objects.
void YS__SUMMON__Start(void)
{
    func_001c8d80(&ys_mutex_1, 3);
    func_0014c9d8(16);
    YS__MISSION__set_flags528(1);
    YS__OBJ__StopAllByType(2, 0xfff7ffdc);
}

// Summon start thread cleanup: unlocks the summon mutex, unpauses the menus and lets objects move again.
void YS__SUMMON__StartThreadFinalizer(void)
{
    func_001c8d98(&ys_mutex_1, 3);
    func_0014c9f0(16);
    YS__MISSION__clear_flags528(1);
    YS__OBJ__StopEndAll(2);
}

// Returns 1 when a summon's call cutscene should play (by the summon effect setting:
// always, or only the first time).
s32 YS__SUMMON__IsPlayEvent(u32 id, YsSumObj* o)
{
    if (o->field_810) return 0;
    s32 play = 0;
    switch (Tz__Config__GetSummonEffect(id)) {
    case 1: play = 1; break;
    case 2: play = (ys_summon_seen_flags[id >> 5] & (1 << (id & 31))) == 0; break;
    }
    if (play) ys_summon_seen_flags[id >> 5] |= 1 << (id & 31);
    return play;
}

}  // extern "C"

// Summon: loads the files of the selected summon and its limit, optionally locking them.
void SUMMON_Read(bool lock)
{
    YsSumEntry* s = func_001d6d88();
    if (s != 0) {
        YS__SUMMON_TABLE__read(s);
        YS__LIMIT_TABLE__ReadById(s->field_c);
        if (lock) func_001c8d80(&D_00351eb8, 0);
    }
}

extern "C" {

// Summon: creates the summon object at the position (only one at a time) and starts its
// appear action.
YsSumObj* YS__SUMMON__Appear(V4* pos, f32 ang)
{
    YsSumEntry* e = func_001d6d88();
    if (ys_summon_objs[0]) return 0;
    summon_mode = 2;
    YsSumObj* o = (YsSumObj*)func_001050d8(3328);
    YS__SUMMON__SUMMON(o, func_0016e920(e->model), pos, ang);
    func_00188120(o->act_bytes, "appear_area_start");
    return o;
}

}  // extern "C"

// Summon: starts the end (leave) thread and clears the saved summon id.
void YS__SUMMON__start_end_thread(u32, u32, u32, u32) asm("_Z28YS__SUMMON__start_end_threadjjjj");
void YS__SUMMON__start_end_thread(u32, u32, u32, u32)
{
    if (SUMMON_GetMode()) {
        summon_mode = 3;
        save_data.summon_id = 0;
        TASK* t = TASK_MANAGER__create_thread(ys_task_manager, 0, 3, (void*)YS__SUMMON__EndThread, 8192);
        t->finalizer_p = (void*)func_001c8a70;
    }
}

extern "C" {

// 0x1c89a8: summon leave thread.
void YS__SUMMON__EndThread(u32 t)
{
    if (YS__OBJ__is_exist(ys_summon_objs[0])) {
        s32 i;
        func_001880b0(ys_summon_objs[0]->act_bytes, "leave");
        for (i = 0; i < 2; i++) {
            while (ys_summon_objs[i]) func_00102448(t, 0);
        }
    }
    func_00102448(t, 2);
    YS__SACRIFICE__WaitStable(t);
    YS__SACRIFICE__return_all();
}

// 0x1c8a70: end hook of the leave thread.
void func_001c8a70(void)
{
    func_001c8d98(&D_00351eb8, 0);
}

// Clears both summon slots and the summon mode.
void YS__SUMMON__Init(void)
{
    ys_summon_objs[0] = 0;
    ys_summon_objs[1] = 0;
    summon_mode = 0;
}

}  // extern "C"

u32 SUMMON_GetMode(void)
{
    return summon_mode;
}

extern "C" {

// 0x1c8ac0: last slot of the summon object's vtable.
u32 func_001c8ac0(void)
{
    return 0;
}

// 0x1c8ac8: clear the seen flags.
void func_001c8ac8(void)
{
    ys_summon_seen_flags[0] = 0;
}

}  // extern "C"

// Returns the part id of the summon on the field, or 0 if none.
u32 SUMMON_GetCurrent(void) asm("_ZN2YS6SUMMON10GetCurrentEv");
u32 SUMMON_GetCurrent(void)
{
    if (SUMMON_GetMode() != 0) {
        if (YS__OBJ__is_exist(ys_summon_objs[0]) != 0) return func_0016a070(ys_summon_objs[0]);
    }
    return 0;
}

extern "C" void summon_obj_voice(void* bd) { YS__STDOBJ___OVR_voice(bd); }

namespace YS {

// Returns whether Tinker Bell is the active summon (in summon mode).
u8 SUMMON::IsTinkExist()
{
    u8 exists = 0;
    u32 id = YS__SUMMON_TABLE__find_index(306);
    if (SUMMON_GetMode() && save_data.summon_id == id) exists = save_data.summon_form != 0;
    return exists;
}

void SUMMON::LeaveTink()
{
    save_data.summon_form = 0;
}

// Lists forms 1 to 5 except 3 whose count is above 0 (probably the Drive Forms Genie can copy) and
// returns how many.
s32 SUMMON::MakeGenieFormList(char* list)
{
    s32 n = 0;
    for (s32 i = 1; i < 6; i++) {
        if (i != 3 && func_001a3570(func_001a36e0(i)) > 0) list[n++] = (char)i;
    }
    return n;
}

}  // namespace YS

extern "C" {

// Summon: picks a random Genie form from the list of forms that can be used.
s8 YS__SUMMON__pick_random_genie_form(void)
{
    s8 buf[16];
    s32 n = YS::SUMMON::MakeGenieFormList((char*)buf);
    u32 seed = rand_state * 69069;
    rand_state = seed;
    u64 step = __udivdi3((u64)(u32)(n - 1) + 0x100000000ULL, (u32)n);
    return buf[(s32)__udivdi3(seed, step)];
}

static const u16 s_tink_msg[] = { 0x217, 0x218, 0, 0x219, 0x21a };

u32 YS__SUMMON__get_tink_msg(u32 i)
{
    return s_tink_msg[i - 1];
}

u32 YS__SUMMON__get_current_tink_msg(void)
{
    return YS__SUMMON__get_tink_msg(save_data.summon_form);
}

void YS__SUMMON__set_tink_id(u32 form)
{
    save_data.summon_form = form;
}

// Stops the summon task if it is running.
void YS__SUMMON__Stop(void)
{
    TASK* t = (TASK*)ys_summon_appear_task;
    if (t) to_1025f8(ys_task_manager, t);
}

}  // extern "C"

// 0x1c8d40: static initialiser (clears the seen flags) and its _GLOBAL__I_ stub 0x1c8d60.
void w1c8d40(u32 a, u32 b, u32, u32) asm("_Z32YS__SUMMON__static_init_destructjjjj");
void w1c8d40(u32 a, u32 b, u32, u32)
{
    if (b == 0xffff && a == 1) ys_summon_seen_flags[0] = 0;
}

u32 w1c8d40_r(u32, u32, u32, u32) asm("_Z32YS__SUMMON__static_init_destructjjjj");
extern "C" u32 YS__SUMMON__static_init(u32 a0, u32 a1, u32 a2, u32 a3)
{
    return w1c8d40_r(1, 0xffff, a2, a3);
}
