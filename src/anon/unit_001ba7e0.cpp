/*
 * System overview: missions (YS::MISSION), first part: the timed or scored challenges such as
 *   minigames and special battles.
 * What it does in the game: prepares a mission (loads its map data and turns on the status flags it
 *   needs), reads its option files, starts it (unit script, codes, gauges and flags), runs it each
 *   frame (combo timer, objects, end conditions) and ends it, freeing its 2D parts.
 * Main functions: YS::MISSION constructors, prepare, YS_MISSION_Prepare, ReadRequest, activate,
 *   exec, YS_MISSION_end, the mission task step.
 * Globals: the vtables of the mission 2D, timer, counter and gauge parts.
 * Connections: YS::MISSION::Option* in unit_001d68e0.cpp and the unit script VM.
 */
#include "../common/types.h"
#include "unit_001d7458_mission.hpp"   // YsMission, YsMissionCount, YsMissionGauge

// YS::MISSION, first part (0x1ba7e0-0x1bb270): the mission object's constructor (C2 and C1 copies),
// map preparation, start/end of a mission and the per-frame task that waits for the mission's exit.
// The accessors that follow are mission.cpp. The "msn/%s/%s.bar" format before this unit's .rodata
// stays retail data.

inline void* operator new(unsigned int, void* p) { return p; }

extern "C" {
void func_001ddd10(u8*);
void func_00320400(u8*);
void YS__MISSION2D__init(u8*, s32);
void obj_ctor_3525c8(u8*);
void YS__MISSION_SCORE__MISSION_SCORE_base(u8*);
void sprintf(u8*, const char*, u32, u32);
void func_00170518(u8*, s32, s32);
u32 YS__MISSION__OptionInit(u32);
extern u8 ys_mission2d_vtable[];
extern u8 ys_mission_timer_vtable[];
extern u8 ys_mission_count_vtable[];
extern u8 ys_mission_gauge_vtable[];
extern u8 ys_mission_watch_vtable[];
extern char str_msn_bar_fmt[];
extern u32 region_data_language[];
}

// 0x1baa58: the mission object's constructor (sub-objects with vtables 3525a8/352588/352560/352858).
namespace u1baa58_ctor {
struct Pair {
    u32 a;
    u32 b;
};
static inline void Pair_ctor(Pair* p)
{
    p->a = 0;
    p->b = 0;
}
struct One {
    u32 v;
};
struct Slot28 {
    s32 kind;
    u32 f4;
    u32 f8;
    Pair p;
    u32 f20;
    u32 f24;
};

struct ObjBase {
    u8* vt;
    u32 f4;
    One f8;
    u8 body[32];
};

static inline void Slot28_ctor(Slot28* s, s32 kind)
{
    s->f4 = 0;
    Pair_ctor(&s->p);
    s->kind = kind;
    s->f20 = 0;
    s->f24 = 0;
}

struct CTarget {
    u32 arg;          // 0x00
    u32 f4;           // 0x04
    u32 f8;           // 0x08
    u8 work[28];      // 0x0c
    u8 res[32];       // 0x28
    u32 f48;          // 0x48
    Slot28 slots[4];  // 0x4c
    ObjBase objA;     // 0xbc
    u8 objB[3][56];   // 0xe8
    u8 objC[3][52];   // 0x190
    u8 objD[52];      // 0x22c
    u8 objE[104];     // 0x260
    u32 f2c8;
    s32 f2cc;
    u32 f2d0;
    u32 f2d4;
    u32 f2d8;
    u8 pad2dc[8];
    u8 objF[580];     // 0x2e4
    u32 f528;
    u32 f52c;
    union { f32 f; u32 u; } f530;
};

struct OneC { const u32 v; OneC() : v(0) {} };
static inline void ObjBase_ctor(ObjBase* o)
{
    o->f4 = 0;
    new (&o->f8) OneC;
    *(u32*)&o->vt = (u32)ys_mission2d_vtable;
    func_00320400(o->body);
    YS__MISSION2D__init((u8*)o, -1);
}
}  // namespace u1baa58_ctor

// 0x1ba7e0: the same constructor, C2 copy (written as a plain function with the C1 body).
extern "C" u32 func_001ba7e0(u1baa58_ctor::CTarget* self, u32 arg, u32 a2, u32 a3)
{
    using namespace u1baa58_ctor;
    s32 i;
    u8* p;

    self->arg = arg;
    self->f4 = 0;
    self->f8 = 0;
    func_001ddd10(self->work);
    self->f48 = 0;
    Slot28_ctor(&self->slots[0], 12);
    Slot28_ctor(&self->slots[1], 14);
    Slot28_ctor(&self->slots[2], 14);
    Slot28_ctor(&self->slots[3], 15);
    {
        ObjBase* o = &self->objA;
        o->f4 = 0;
        *(volatile u32*)&self->objA.f8.v = 0;
        *(volatile u32*)&o->vt = (u32)ys_mission2d_vtable;
        func_00320400(o->body);
        YS__MISSION2D__init((u8*)o, -1);
    }
    *(u32*)&self->objA.vt = (u32)ys_mission_timer_vtable;
    for (i = 2, p = self->objB[0]; i != -1; i--, p += 56) {
        ObjBase_ctor((ObjBase*)p);
        *(u32*)p = (u32)ys_mission_count_vtable;
        ((YsMissionCount*)p)->field_30 = 0;
    }
    {
        s32 j;
        u8* q;
        for (q = self->objC[0], j = 2; j != -1; j--, q += 52) {
            ObjBase_ctor((ObjBase*)q);
            *(u32*)q = (u32)ys_mission_gauge_vtable;
            ((YsMissionGauge*)q)->field_30 = 0;
        }
    }
    p = self->objD;
    ObjBase_ctor((ObjBase*)p);
    *(u32*)self->objD = (u32)ys_mission_watch_vtable;
    p = self->objE;
    obj_ctor_3525c8(p);
    self->f2c8 = 0;
    self->f2cc = -1;
    self->f2d0 = 0;
    self->f2d4 = 0;
    self->f2d8 = 0;
    YS__MISSION_SCORE__MISSION_SCORE_base(self->objF);
    self->f528 = 0;
    self->f52c = 0;
    self->f530.f = 1.0f;
    sprintf(self->res, str_msn_bar_fmt, region_data_language[0], a2);
    func_00170518(self->res, 900, 0);
    return YS__MISSION__OptionInit(arg);
}

// 0x1baa58: C1 copy.
extern "C" u32 YS__MISSION__MISSION(u1baa58_ctor::CTarget* self, u32 arg, u32 a2, u32 a3) asm("_Z20YS__MISSION__MISSIONjjjj");
extern "C" u32 YS__MISSION__MISSION(u1baa58_ctor::CTarget* self, u32 arg, u32 a2, u32 a3)
{
    using namespace u1baa58_ctor;
    s32 i;
    u8* p;

    self->arg = arg;
    self->f4 = 0;
    self->f8 = 0;
    func_001ddd10(self->work);
    self->f48 = 0;
    Slot28_ctor(&self->slots[0], 12);
    Slot28_ctor(&self->slots[1], 14);
    Slot28_ctor(&self->slots[2], 14);
    Slot28_ctor(&self->slots[3], 15);
    {
        ObjBase* o = &self->objA;
        o->f4 = 0;
        self->objA.f8.v = 0;
        *(u32*)&o->vt = (u32)ys_mission2d_vtable;
        func_00320400(o->body);
        YS__MISSION2D__init((u8*)o, -1);
    }
    *(u32*)&self->objA.vt = (u32)ys_mission_timer_vtable;
    for (i = 2, p = self->objB[0]; i != -1; i--, p += 56) {
        ObjBase_ctor((ObjBase*)p);
        *(u32*)p = (u32)ys_mission_count_vtable;
        ((YsMissionCount*)p)->field_30 = 0;
    }
    {
        s32 j;
        u8* q;
        for (q = self->objC[0], j = 2; j != -1; j--, q += 52) {
            ObjBase_ctor((ObjBase*)q);
            *(u32*)q = (u32)ys_mission_gauge_vtable;
            ((YsMissionGauge*)q)->field_30 = 0;
        }
    }
    p = self->objD;
    ObjBase_ctor((ObjBase*)p);
    *(u32*)self->objD = (u32)ys_mission_watch_vtable;
    p = self->objE;
    obj_ctor_3525c8(p);
    self->f2c8 = 0;
    self->f2cc = -1;
    self->f2d0 = 0;
    self->f2d4 = 0;
    self->f2d8 = 0;
    YS__MISSION_SCORE__MISSION_SCORE_base(self->objF);
    self->f528 = 0;
    self->f52c = 0;
    self->f530.f = 1.0f;
    sprintf(self->res, str_msn_bar_fmt, region_data_language[0], a2);
    func_00170518(self->res, 900, 0);
    return YS__MISSION__OptionInit(arg);
}

// 0x1bacd0: loads the mission's map resource, publishes it, and folds its flags into the field state.
namespace u1baa58_prep {
struct W93Map { u8 pad[4]; u16 flags; };
struct W93Res { u8 pad[8]; W93Map* map; };
struct W93Fld { u8 pad[8]; W93Map* map; u8 p2[40 - 12]; u8 f40[32]; u32 f72; };
union W93UM { W93Map* p; u32 u; };
}  // namespace u1baa58_prep

extern "C" {
u32 func_001708f8(void*, s32);
u1baa58_prep::W93Res* func_00168b38_prep(u32, s32, s32) asm("bar_find_nth");  // entry_array_find_nth
void mission_map_prepare_nop(u1baa58_prep::W93Map*);
void func_00191990(void);
extern u1baa58_prep::W93UM ys_mission_map;
extern u1baa58_prep::W93UM D_0034f240_prep asm("ys_status_flags");

// Prepares a mission: loads its map data and turns on the status flags its map flags ask
// for.
void YS__MISSION__prepare(u1baa58_prep::W93Fld* f)
{
    using namespace u1baa58_prep;
    f->f72 = func_001708f8(f->f40, -1);
    W93Map* m = func_00168b38_prep(f->f72, 2, 0)->map;
    mission_map_prepare_nop(m);
    f->map = m;
    ys_mission_map.p = m;
    if (f->map->flags & 1) func_00191990();
    if (f->map->flags & 0x20) D_0034f240_prep.u |= 4;
    if (f->map->flags & 0x40) D_0034f240_prep.u |= 0x200;
    if (f->map->flags & 0x80) D_0034f240_prep.u |= 0x400;
    if (f->map->flags & 0x100) D_0034f240_prep.u |= 0x8000;
}

// 0x1badd8: YS::MISSION::Prepare().
extern u32 ys_mission_current;
void func_001bacd0_u(u32) asm("YS__MISSION__prepare");
// Prepares the current mission, if one is set.
void YS_MISSION_Prepare() asm("_ZN2YS7MISSION7PrepareEv");
void YS_MISSION_Prepare() {
    u32 p = ys_mission_current;
    if (p != 0) {
        func_001bacd0_u(p);
    }
}

// 0x1bae08
void YS__MISSION__OptionRead(...);
// Starts the reads of the current mission's option files, if a mission is set.
void YS__MISSION__ReadRequest() {
    u32* p = (u32*)ys_mission_current;
    if (p != 0) {
        YS__MISSION__OptionRead(p[0]);
    }
}
}

// 0x1bae38: starts the current mission (map hooks, mission parameters, colosseum level, task).
namespace u1baa58_start {
struct Dat838 { u8 pad0[8]; u8 x8; u8 x9; u16 xa; u8 xc; u8 pad0d[3]; s32 x10; u8 pad14[8]; u8 sub1c[4]; };
struct Prm838 { u8 pad0[8]; s32 x8; };
struct Unit838 { u16 x0; u8 pad2[0x16]; s32 x18; };
struct Sub838 { u8 pad0[0x14]; s32 x14; s32 x18; };
struct Obj838 { s32 x0; u8 pad4[4]; Dat838* data; u8 sub2[0x3c]; s32 x48; Sub838 sub3; u8 pad[0x2cc - 0x4c - sizeof(Sub838)]; s32 x2cc; };
struct Lv838 { u8 pad0[2]; u8 lv; u8 pad3[3]; u16 x6; };
static inline bool has838(Prm838* p) { return p && p->x8 != 0; }
}  // namespace u1baa58_start

extern "C" {
extern u1baa58_start::Lv838 area_current;
void func_001bb220(void*);
void YS__MISSION__CodeParser(void*);
void ys_code_list_each(void*, void (*)(void*), void*);
u1baa58_start::Prm838* bar_find_nth(s32, s32, s32);
s32 YS__UNITSCRIPT__Start(s32);
void eff_1dddd0_1971(void*, s32) asm("_Z14ryj__PAX__initjjjj");
u1baa58_start::Unit838* YS__SELECTOR__SetPauseMode(u8);
s32 tail4_192048_1971(u16) asm("_Z16YS__MESSAGE__Getjjjj");
s32 type_is_2_or_25(void);
void YS__RECOV__Exec(s32);
u64 iscol_1971(void) asm("_ZNK2YS13MISSION_TABLE12is_colosseumEv");
s32 mission_flag_test(u8);
void mission_flag_set(u8);
void YS__MISSION__ShowHelp(u1baa58_start::Obj838*);
void YS__MISSION__play_se_if(s32);
void YS__MISSION_CAMERA__start(void*, void*, s32);
void YS__MISSION__OptionStart(s32);
void* createtask_1971(s32, s32, void (*)(void*)) asm("_ZN5FIELD10CreateTaskEiiPFvP4TASKE");
void YS__MISSION__ShowInformation(s32);

// Starts a mission: runs its unit script, sets up its codes, gauges and flags and
// probably recovers the party.
void YS__MISSION__activate(u1baa58_start::Obj838* o)
{
    using namespace u1baa58_start;
    ys_code_list_each(o->data->sub1c, YS__MISSION__CodeParser, o);
    Prm838* p = bar_find_nth(o->x48, 3, 0);
    if (has838(p)) o->x2cc = YS__UNITSCRIPT__Start(p->x8);
    p = bar_find_nth(o->x48, 18, 0);
    if (has838(p)) eff_1dddd0_1971(o->sub2, p->x8);
    if (o->data->x8) {
        Unit838* u = YS__SELECTOR__SetPauseMode(o->data->x8);
        if (o->data->xa) u->x18 = tail4_192048_1971(o->data->xa);
        if (type_is_2_or_25() || u->x0 == 0x23) YS__RECOV__Exec(9);
        if (iscol_1971()) {
            s32 max = area_current.x6 != 0xc4 ? 10 : 50;
            u8 lv = area_current.lv;
            if (lv == max) { Sub838* s3 = &o->sub3; s3->x14 = 3; }
            else if (lv == max - 1) { Sub838* s3 = &o->sub3; s3->x14 = 4; }
            else { Sub838* s3 = &o->sub3; s3->x18 = lv; }
        }
    }
    if (o->data->xc) {
        if (!mission_flag_test(o->data->x9)) {
            mission_flag_set(o->data->x9);
            YS__MISSION__ShowHelp(o);
        }
    }
    YS__MISSION__play_se_if(o->data->x10);
    YS__MISSION_CAMERA__start(&o->sub3, o->sub2, 0);
    YS__MISSION__OptionStart(o->x0);
    createtask_1971(1, 14000, func_001bb220);
    YS__MISSION__ShowInformation(0);
}

// 0x1bb020: YS::MISSION::end().
void YS__MISSION__OptionEnd(u32 a0);
void dk__Timer__end();
void YS__UNITSCRIPT__Stop(u32 a0);
u32 ryj__PAX__ensure(...);
u32 func_00170950(...);
u32 func_001bbb50_v(...) asm("type_is_2_or_25");

// Ends a mission: stops its options and timer, stops its unit script, ends its pax
// effect and frees its file, then runs the mission cleanup.
void YS_MISSION_end(u32 a0) asm("_ZN2YS7MISSION3endEv");
void YS_MISSION_end(u32 a0) {
    u32 s0 = a0;
    YS__MISSION__OptionEnd(*(u32*)a0);
    dk__Timer__end();

    s32 t7 = ((YsMission*)s0)->script;
    if (t7 >= 0) {
        YS__UNITSCRIPT__Stop((u32)t7);
    }

    if (((YsMission*)s0)->bar != 0) {
        u32 p = s0 + 12;
        if (*(u32*)((YsMission*)s0)->field_c != 0) {
            ryj__PAX__ensure(p);
        }
        func_00170950(((YsMission*)s0)->bar);
    }

    return ((void(*)())func_001bbb50_v)();
}
}

// 0x1bb090: one step of the mission's exit sequence (returns 0 when finished).
namespace u1baa58_exit {
struct VObj_w1568;
struct VObj_vt_w1568 { u8 pad[0x40]; s32 (*fn)(VObj_w1568*); };
struct VObj_w1568 { VObj_vt_w1568* vt; };
struct Q_w1568 { s32 a; s32 id; s32 kind; };
struct O_w1568_bb { u32 pad; u32 flags; u32 pad8; u8 x0c[0x78]; Q_w1568 q; u8 pad2[0x1d0]; u8 x260[0x78]; s32 state; s32 p0; s32 p1; };
}  // namespace u1baa58_exit

extern "C" {
extern u1baa58_exit::VObj_w1568* ys_player;
extern u32 ys_status_flags;
s32 func_00195328(s32);
s32 func_00197920(void);
f32 func_00197b98(void);
s32 YS__OBJ__is_exist(u1baa58_exit::VObj_w1568*);
void func_001bb630(s32, s32);
void mission_set_state_4(u1baa58_exit::O_w1568_bb*);
void YS__COMBOCOUNTER__tick_timer(void*);
void func_001d5518_x(u1baa58_exit::Q_w1568*, void*, s32) asm("YS__MISSION_CAMERA__start");
void YS__MISSION__activate_2d(u1baa58_exit::O_w1568_bb*);
void func_002bc788(void);
void func_002bc798(void);
// Per-frame step of a mission (a timed or scored challenge): ticks the combo timer,
// checks its objects, shows its 2D parts, plays sounds and ends it when done. Returns
// nonzero while running.
s32 YS__MISSION__exec(u1baa58_exit::O_w1568_bb* o)
{
    using namespace u1baa58_exit;
    YS__COMBOCOUNTER__tick_timer(o->x260);
    switch (o->state) {
    case 0: {
        VObj_w1568* v = ys_player;
        if (func_00197920() && YS__OBJ__is_exist(v) && !v->vt->fn(v)) return 1;
        if (!(o->flags & 2)) YS__MISSION__activate_2d(o);
        o->state = 1;
        break;
    }
    case 2:
        o->state = 3;
        break;
    case 3:
        if (func_00197b98() <= 4.0f) {
            s32 a;
            if (o->p0 == 16) a = 2;
            else {
                if (o->p0 == 156) {
                    func_002bc798();
                    YS__MISSION__play_se_if(7016);
                    func_002bc788();
                }
                a = 1;
            }
            s32 r = func_00195328(a);
            Q_w1568* q = &o->q;
            if (q->id == 0) { q->id = r; q->kind = 566; }
            func_001d5518_x(q, o->x0c, 0);
            ys_status_flags |= 8;
            mission_set_state_4(o);
        }
        break;
    case 4:
        if (func_00197920() == 0) {
            func_001bb630(o->p0, o->p1);
            return 0;
        }
        break;
    }
    return 1;
}

// 0x1bb220: the mission task: steps the exit sequence of the current mission, then ends the task.
extern u8* D_01d49320_p asm("ys_mission_current");
void TASK__kill(void*);
// Mission task step: runs the current mission; kills the task when the mission is done.
void func_001bb220(void* t)
{
    u8* m = D_01d49320_p;
    if (m && YS__MISSION__exec((u1baa58_exit::O_w1568_bb*)m)) return;
    TASK__kill(t);
}
}
