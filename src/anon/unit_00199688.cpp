/*
 * System overview: unit groups (who appears in a room).
 * What it does in the game: each area has groups of enemies or NPCs; this code reads the group
 * data, picks random spawn positions (also near the player), makes the units appear, counts dead
 * or leaving enemies, levels enemies up, runs signal actions and battle state, and cleans up on a
 * map jump.
 * Main class: YS::UNIT_GROUP (static_init, read_request, init_appear, activate, exec/exec_battle,
 * appear_npc, dead_enemy, leave_enemy, levelup, get_level_cost, RandomPos/RandomPosPlayer, Search,
 * get_path/get_path_by_id, jump_area, run_signal_action); YS::SOUNDINFO::Init.
 * Globals: the group table at 0x34f250 and the state at 0x350440.
 * Connections: YS::OBJENTRY (Appear/ReadRequest), YS::UNIT_DATA_OBJ, YS::DATABUFF::ReadBar,
 * YS::SIGNAL, YS::BG::RandomPosAir, YS::LIGHTCYCLE, YS::HISTORY, Ti::MiniGame/Ti::MGObj,
 * AREA::MapJump.
 */
#include "../common/types.h"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "tiny_auto80_solver_structs.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "unit_00199688_structs.hpp"
#include "../yasui/libys/areadata.h"
#include "unit_0016e8f8_structs.hpp"
#include "../yasui/libys/player_obj.h"

// Globals reached by address (symbols for the shiftable build).
extern u32 SR_00350440 asm("ys_unit_group_state");

// 00199688 (from src/anon/batch_w51.cpp)
namespace n00199688 {
u8* bar_find_nth(void*, u32, s32) asm("bar_find_nth");
u32 YS__DATABUFF__ReadBar(u32) asm("YS__DATABUFF__ReadBar");
extern u32 ys_localset_file_name asm("ys_localset_file_name");
extern u32 D_01c62148[19] asm("D_01c62148");
static inline bool hasValue8(u8* r) { return r && ((BarEntry*)r)->data; }
// Area sound info init: reads the 19 sound info entries of the area data into a table.
void YS__SOUNDINFO__Init(void) asm("YS__SOUNDINFO__Init");
void YS__SOUNDINFO__Init(void) {
    u32 o = YS__DATABUFF__ReadBar(ys_localset_file_name);
    for (s32 i = 0; i < 19; i++) {
        u8* r = bar_find_nth((void*)o, 2, i);
        bool ok = hasValue8(r);
        u32 v = 0;
        if (ok) v = ((BarEntry*)r)->data;
        D_01c62148[i] = v;
    }
}
} // n00199688

// 00199718 (from src/anon/batch_w66.cpp)
namespace n00199718 {
extern u8 area_current asm("area_current");
extern u8* D_01c62148[] asm("D_01c62148");
extern u8 D_0031f148[] asm("D_0031f148");
// Per-area table D_01c62148[area]: a count at 0x4 and 4-byte entries searched by key from 0x8.
struct AreaKeyEnt { u16 key; u16 value; };
struct AreaKeyTbl {
    u32 field_0;          // 0x0
    u32 count;            // 0x4
    AreaKeyEnt ent[1];    // 0x8
};
typedef char check_AreaKeyTbl_ent[((u32)&((AreaKeyTbl*)0)->ent == 8) ? 1 : -1];
u8* bsearch(u32, u8*, u32, s32, u8*) asm("bsearch");
struct Sub199b { u16 a, b, c; };
struct S199b { u8 b0, b1, b2, b3; Sub199b s; };
static inline void init199(Sub199b* s, u32 a, u32 m) { s->a = a; s->b = m; s->c = m; }
// Builds a map jump target for area key `a` in world `k` (current world when negative)
// by looking up the area table.
S199b* area_jump_target_build(S199b* p, u32 a, s32 k) asm("area_jump_target_build");
S199b* area_jump_target_build(S199b* p, u32 a, s32 k) {
    if (k < 0) k = area_current;
    AreaKeyTbl* t = (AreaKeyTbl*)D_01c62148[k];
    u8* v = bsearch(a, (u8*)t->ent, t->count, 4, D_0031f148);
    u16 h = ((AreaKeyEnt*)v)->value;
    p->b0 = k;
    p->b1 = h;
    p->b2 = 0;
    init199(&p->s, a, 0xffff);
    p->s.b = a;
    p->s.c = a;
    return p;
}
} // n00199718

// 001997c0 (from src/anon/batch_w34.cpp)
namespace n001997c0 {
u8* func_0016e920(u32) asm("func_0016e920");
// Returns the level cost of a unit (1 for some object kinds, else 0).
s32 YS__UNIT_GROUP__get_level_cost(u32* p) asm("YS__UNIT_GROUP__get_level_cost");
s32 YS__UNIT_GROUP__get_level_cost(u32* p) {
    switch (func_0016e920(*p)[4]) {
    case 4: case 13: case 21: case 23: return 1;
    }
    return 0;
}
} // n001997c0

// 00199810 (from src/anon/batch_w1767.cpp)
namespace n00199810 {
struct W1767D { s32 x0; u8 pad[0x18]; u8 b1c; u8 b1d; };
struct W1767V { u8 pad[4]; u8 b4; };
extern u8 D_00350378 asm("D_00350378");
extern u8 D_0032bae2 asm("D_0032bae2");
W1767V* func_0016e920(s32) asm("func_0016e920");
s32 func_0016f448(u8) asm("func_0016f448");
// Checks whether a group member can appear (data loaded, not over the limit, right story
// flag).
s32 YS__UNIT_GROUP__init_appear_sub(W1767D* p) asm("YS__UNIT_GROUP__init_appear_sub");
s32 YS__UNIT_GROUP__init_appear_sub(W1767D* p) {
    s32 r = 0;
    W1767V* v = func_0016e920(p->x0);
    if (v == 0) return r;
    if (D_00350378 != 0 && func_0016f448(v->b4) >= 2000) return r;
    if (p->b1c == 1 && p->b1d != D_0032bae2) return r;
    return 1;
}
} // n00199810

// 00199890 (from src/anon/batch_wcx.cpp)
namespace n00199890 {
f32 func_0017ce10(f32) asm("func_0017ce10");
u8* YS__OBJENTRY__Appear(u32, u32, f32) asm("YS__OBJENTRY__Appear");
s32 YS__UNIT_GROUP__get_level_cost(u8*) asm("YS__UNIT_GROUP__get_level_cost");
void YS__HISTORY__set(u8*, u16) asm("YS__HISTORY__set");
extern u8 ys_unit_group_table[] asm("ys_unit_group_table");
typedef void (*Fn56)(u8*, u32, u8*);
struct VObj56 { Fn56* vt; };  // vtable slot 14 (+0x38)
// Spawns the object of an area group entry at its placed angle, runs its setup callback,
// and records it in the history when the group has a level cost.
u8* YS__UNIT_DATA_OBJ__appear(UgDefEntry* p, u32 a, u32 b) asm("YS__UNIT_DATA_OBJ__appear");
u8* YS__UNIT_DATA_OBJ__appear(UgDefEntry* p, u32 a, u32 b)
{
    f32 r = func_0017ce10(3.14159274f - p->angle_14);
    u8* o = YS__OBJENTRY__Appear(p->obj, b, r);
    if (o) {
        ((VObj56*)o)->vt[14](o, a, (u8*)p);
        if (YS__UNIT_GROUP__get_level_cost((u8*)p)) YS__HISTORY__set(ys_unit_group_table, p->id);
    }
    return o;
}
} // n00199890

// 00199938 (from src/anon/tiny_auto80_queue.cpp)
namespace n00199938 {
u32 YS__UNIT_DATA_OBJ__appear(...) asm("YS__UNIT_DATA_OBJ__appear");
// Makes an enemy group entry appear at its stored position.
void func_00199938(u32 ugDefEntry, u32 a1) asm("func_00199938");
void func_00199938(u32 ugDefEntry, u32 a1) {
    V4_00199938 v;
    v.w = 0;
    f32 x = ((UgDefEntry*)ugDefEntry)->x;
    f32 y = ((UgDefEntry*)ugDefEntry)->y;
    f32 z = ((UgDefEntry*)ugDefEntry)->z;
    v.x = x;
    v.y = y;
    v.z = z;
    YS__UNIT_DATA_OBJ__appear(ugDefEntry, a1, (u32)&v);
}
} // n00199938

// 00199970 (from src/anon/tiny_auto80_solver.cpp)
namespace n00199970 {
extern u8 ys_unit_group_pool asm("ys_unit_group_pool");
// Takes the next unit group record from the pool.
u32 YS__UNIT_GROUP__operator_new(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("YS__UNIT_GROUP__operator_new");
u32 YS__UNIT_GROUP__operator_new(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 idx = SR_00350440;
    u32 ret = (u32)&ys_unit_group_pool + idx * 56;
    SR_00350440 = idx + 1;
    return ret;
}
} // n00199970

// 00199998 (from src/anon/tiny_auto80_fptr4.cpp)
namespace n00199998 {
// Unit group delete: only decrements the unit group count; no memory is freed here.
void YS__UNIT_GROUP__operator_delete(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__UNIT_GROUP__operator_delete");
void YS__UNIT_GROUP__operator_delete(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r15;
    r15 = SR_00350440;
    r15 = (u32)((s32)r15 + (-1));
    SR_00350440 = r15;
}
} // n00199998

// 001999b0 (gap: twin of 0x199aa0)
// shared by the functions below (was copied into each namespace)
struct W2380Hdr;
struct W2380Rec;
struct W2380Blk;
struct P199;
struct W2380Hdr { u8 kind; u8 opts; u16 pad; u16 n0; u16 n1; u16 n2; u16 n3; u8 p10[0x10]; u16 h1c; };
struct W2380Rec { u16 a; u16 n; };
struct W2380Blk {
    int a0; u32 flags; W2380Hdr* volatile hdr; int c; int d; float f; u8 p18[8]; u8 b20; u8 p21[3];
    u8* p24; u8* p28; u8* p2c; u8* p30; u8* p34;
};
struct P199 { u32 f0; u32 flag : 1; u32 rest : 31; u32 f8; u8* o; u32 f16; };

namespace n001999b0 {
void unit_group_register_signal_hooks(W2380Blk*) asm("unit_group_register_signal_hooks");
// Constructor of a unit group from its header (second copy): copies counts, options and
// entry tables and registers the signal hooks.
void func_001999b0(W2380Blk* b, int a, W2380Hdr* h) asm("func_001999b0");
void func_001999b0(W2380Blk* b, int a, W2380Hdr* h)
{
    b->hdr = h;
    W2380Hdr* t = b->hdr;
    b->a0 = a;
    b->flags = 0;
    u8* p = (u8*)t + 0x2c;
    b->p24 = p;
    b->d = 0;
    b->c = 0;
    b->f = 0;
    b->b20 = 0;
    p += t->n0 << 6;
    b->p28 = p;
    p += t->n1 << 6;
    b->p2c = p;
    u8* q = p;
    for (int i = 0; i < t->n2; i++) {
        q = q + ((W2380Rec*)q)->n * 12 + 8;
    }
    b->p30 = q;
    b->p34 = q + t->n3 * 16;
    if (h->kind != 2) {
        if (h->kind == 5) b->flags |= 1;
    } else {
        b->f = t->h1c;
    }
    s32 m = 1;
    if (h->opts & m) b->flags |= 1;
    unit_group_register_signal_hooks(b);
}
} // n001999b0

// 00199aa0 (from src/anon/batch_w2380_nsa.cpp)
namespace n00199aa0 {
void unit_group_register_signal_hooks(W2380Blk*) asm("unit_group_register_signal_hooks");
// Constructor of a unit group from its header `h`: copies its counts, options and entry
// tables and registers its signal hooks.
void YS__UNIT_GROUP__UNIT_GROUP(W2380Blk* b, int a, W2380Hdr* h) asm("YS__UNIT_GROUP__UNIT_GROUP");
void YS__UNIT_GROUP__UNIT_GROUP(W2380Blk* b, int a, W2380Hdr* h)
{
    b->hdr = h;
    W2380Hdr* t = b->hdr;
    b->a0 = a;
    b->flags = 0;
    u8* p = (u8*)t + 0x2c;
    b->p24 = p;
    b->d = 0;
    b->c = 0;
    b->f = 0;
    b->b20 = 0;
    p += t->n0 << 6;
    b->p28 = p;
    p += t->n1 << 6;
    b->p2c = p;
    u8* q = p;
    for (int i = 0; i < t->n2; i++) {
        q = q + ((W2380Rec*)q)->n * 12 + 8;
    }
    b->p30 = q;
    b->p34 = q + t->n3 * 16;
    if (h->kind != 2) {
        if (h->kind == 5) b->flags |= 1;
    } else {
        b->f = t->h1c;
    }
    s32 m = 1;
    if (h->opts & m) b->flags |= 1;
    unit_group_register_signal_hooks(b);
}
} // n00199aa0

// 00199b90 (from src/anon/batch_w1673.cpp)
namespace n00199b90 {
struct E9b90 { u16 id; u16 sub; u8 kind; u8 pad[3]; };
struct H9b90 { u8 pad[2]; u16 x; u8 pad2[8]; u16 n; };
struct O9b90 { u8 pad[8]; H9b90* h; u8 pad2[0x34-0xc]; E9b90* e; };
s32 signal_hook_get_or_add(u16, s32) asm("signal_hook_get_or_add");
void event_slot_add_entry0(s32, u16) asm("event_slot_add_entry0");
void event_slot_add_entry1(s32, u16) asm("event_slot_add_entry1");
// Registers the signal hooks for every entry of an enemy/NPC group, adding each one to
// the event slot list of its kind.
void unit_group_register_signal_hooks(O9b90* o) asm("unit_group_register_signal_hooks");
void unit_group_register_signal_hooks(O9b90* o) {
    for (s32 i = 0; i < o->h->n; i++) {
        u16 id = ((E9b90*)(i*8 + (u8*)o->e))->id;
        s32 sub = -1;
        if (id != 0x4a) sub = ((E9b90*)(i*8 + (u8*)o->e))->sub;
        s32 r = signal_hook_get_or_add(id, sub);
        switch (((E9b90*)(i*8 + (u8*)o->e))->kind) {
        case 0: event_slot_add_entry0(r, o->h->x); break;
        case 1: event_slot_add_entry1(r, o->h->x); break;
        }
    }
}
} // n00199b90

// 00199c68 (gap: twin of 0x199cd0)
namespace n00199c68 {
// Deletes every object of an enemy group and clears its list (second copy).
void func_00199c68(P199* p) asm("func_00199c68");
void func_00199c68(P199* p) {
    p->flag = 1;
    UgListObj* o = (UgListObj*)p->o;
    while (o) {
        UgListObj* n = o->next;
        if (o) o->vt[1](o);
        o = n;
    }
    p->f16 = 0;
    p->o = 0;
}
} // n00199c68

// 00199cd0 (from src/anon/batch_w43.cpp)
namespace n00199cd0 {
// Deletes every object of an enemy group and clears its list.
void unit_group_delete_objs(P199* p) asm("unit_group_delete_objs");
void unit_group_delete_objs(P199* p) {
    p->flag = 1;
    UgListObj* o = (UgListObj*)p->o;
    while (o) {
        UgListObj* n = o->next;
        if (o) o->vt[1](o);
        o = n;
    }
    p->f16 = 0;
    p->o = 0;
}
} // n00199cd0

// 00199d38 (from src/anon/batch_w64.cpp)
namespace n00199d38 {
s32 YS__UNIT_GROUP__init_appear_sub(u8*) asm("YS__UNIT_GROUP__init_appear_sub");
void YS__OBJENTRY__ReadRequest(u32, s32, s32) asm("YS__OBJENTRY__ReadRequest");
// Queues the object file reads for every unit of the group that will appear.
void YS__UNIT_GROUP__read_request(UnitGroup* p) asm("YS__UNIT_GROUP__read_request");
void YS__UNIT_GROUP__read_request(UnitGroup* p) {
    for (s32 i = 0; i < p->def->count; i++) {
        if (YS__UNIT_GROUP__init_appear_sub((u8*)&p->def->e[i]))
            YS__OBJENTRY__ReadRequest(p->def->e[i].obj, -1, 30);
    }
}
} // n00199d38

// 00199dc0 (from src/anon/batch_w1962_nsa.cpp)
namespace n00199dc0 {
struct W1962Nd { u8 p[0x60]; W1962Nd* next; };
struct W1962Ent { u16 f0; u16 kind; u8 p4[0x3c]; };
struct W1962Ev { u32 id; u8 p4[0x18]; u8 mode; u8 p1d; u16 arg; u8 p20[0x20]; };
struct W1962Hdr { u8 type; u8 p1; u16 n2; u16 nev; u16 nent; };
struct W1962Chr { u8 p[4]; u8 kind; };
struct W1962Lst { W1962Nd* head; W1962Nd* tail; };
struct W1962Obj { u32 f0; u32 fl; W1962Hdr* hdr; W1962Lst lst; u32 f14; u32 f18; u32 f1c; u32 f20; W1962Ev* ev; W1962Ent* ent; };
W1962Nd* YS__ZONE__Create(W1962Ent*) asm("YS__ZONE__Create");
s32 YS__UNIT_GROUP__init_appear_sub(W1962Ev*) asm("YS__UNIT_GROUP__init_appear_sub");
W1962Chr* GetCharaData_0016e920(u32) asm("_ZN2Tz6JmInfo12GetCharaDataEj");
s32 Ti__MGObj__IsInitAppear(W1962Chr*) asm("Ti__MGObj__IsInitAppear");
void unit_group_appear_obj(W1962Obj*, W1962Ev*) asm("unit_group_appear_obj");
void unit_group_bump_counter_if_absent(W1962Obj*, u16) asm("unit_group_bump_counter_if_absent");
// Starts the appearing of a unit group (the enemies or NPCs of an area): creates the
// zone and makes each member appear, skipping minigame objects not ready to appear.
void YS__UNIT_GROUP__init_appear(W1962Obj* o) asm("YS__UNIT_GROUP__init_appear");
void YS__UNIT_GROUP__init_appear(W1962Obj* o) {
    s32 i;
    W1962Ev* e = o->ev;
    o->fl |= 2;
    for (i = 0; i < o->hdr->nent; i++) {
        if (o->hdr->type == 6 || (u32)(o->ent[i].kind - 3) >= 2) {
            W1962Lst* l = &o->lst;
            W1962Nd* n = YS__ZONE__Create(&o->ent[i]);
            if (l->tail == 0) {
                l->tail = n;
                o->lst.head = n;
                n->next = 0;
            } else {
                l->tail->next = n;
                n->next = 0;
                l->tail = n;
            }
        }
    }
    o->f1c = 0;
    o->f18 = 0;
    if (o->hdr->type != 9) {
        for (s32 j = 0; j < o->hdr->nev; j++, e++) {
            if (YS__UNIT_GROUP__init_appear_sub(e)) {
                W1962Chr* c = GetCharaData_0016e920(e->id);
                if (c->kind != 16 || Ti__MGObj__IsInitAppear(c)) {
                    switch (e->mode) {
                    case 0: case 1: case 3:
                        unit_group_appear_obj(o, e);
                        break;
                    case 2:
                        switch (c->kind) {
                        case 4: case 21:
                            unit_group_bump_counter_if_absent(o, e->arg);
                            break;
                        case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14:
                        case 15: case 16: case 17: case 18: case 19: case 20: case 22: case 23:
                            break;
                        }
                        break;
                    }
                }
            }
        }
    }
}
} // n00199dc0

// 00199f90 (from src/anon/batch_w242.cpp)
namespace n00199f90 {
char* func_0016e920(u32) asm("func_0016e920");
u32 YS__UNIT_GROUP__init_appear_sub(char*) asm("YS__UNIT_GROUP__init_appear_sub");
u32 unit_group_bump_counter_if_absent(char*, u32) asm("unit_group_bump_counter_if_absent");
void func_00199938(char*, char*) asm("_ZNK2YS13UNIT_DATA_OBJ6appearEPNS_10UNIT_GROUPE");
// Makes one unit group entry appear: unless the group is off, and if the entry may
// appear, spawns it; type 4 and 21 entries spawn only if their id is not already
// present.
void unit_group_appear_obj(char* t, char* s) asm("unit_group_appear_obj");
void unit_group_appear_obj(char* t, char* s) {
    u32 w = ((UnitGroup*)t)->flags;
    u8 fl = w & 1;
    if (!fl) {
        char* r = func_0016e920(((UgDefEntry*)s)->obj);
        if (YS__UNIT_GROUP__init_appear_sub(s)) {
            switch (((YsObjEntry*)r)->type) {
            case 4: case 21:
                if (unit_group_bump_counter_if_absent(t, ((UgDefEntry*)s)->id))
                    func_00199938(s, t);
                break;
            default:
                func_00199938(s, t);
                break;
            }
        }
    }
}
} // n00199f90

// 0019a048 (from src/anon/batch_w100.cpp)
namespace n0019a048 {
struct Info15 { u8 pad_0x0[0x2c]; u16 field_2c; };
struct Sub15 { void** vt; u8 pad[92]; Sub15* next; u8 pad2[8]; Info15* info; };
struct Obj15 { u32 f0; u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; u32 rest : 27; u8* type; Sub15* head; u32 pad; f32 timer; };
static inline bool Off15(Obj15* o) { return o->b0; }
static inline Sub15* Next15(Obj15* o, Sub15* p) {
    if (!p) return o->head;
    return p->next;
}
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
void YS__UNIT_GROUP__exec_battle(Obj15*, u32) asm("YS__UNIT_GROUP__exec_battle");
s32 YS__STATUS__IsDisableZone(Obj15*, u32) asm("YS__STATUS__IsDisableZone");
s32 YS__UNIT_GROUP__run_signal_action(Obj15*, Sub15*) asm("YS__UNIT_GROUP__run_signal_action");
// Unit group update: battle groups use the battle routine; otherwise, unless the zone is
// disabled, counts down the timer and checks each area test; when one is hit the group's
// signal action runs.
void YS__UNIT_GROUP__exec(Obj15* o, u32 arg) asm("YS__UNIT_GROUP__exec");
void YS__UNIT_GROUP__exec(Obj15* o, u32 arg) {
    Sub15* p;
    o->b3 = 0;
    o->b4 = 0;
    if (Off15(o)) return;
    if (*o->type == 4) {
        YS__UNIT_GROUP__exec_battle(o, arg);
        return;
    }
    if (YS__STATUS__IsDisableZone(o, arg)) return;
    if (o->timer > 0.0f) o->timer -= dk_vsync_func_frame_time;
    p = 0;
    while ((p = Next15(o, p)) != 0) {
        if (*o->type == 6 && p->info->field_2c != 1) continue;
        if (((s32 (*)(Sub15*, u32))p->vt[2])(p, arg)) {
            o->b3 = 1;
            if (YS__UNIT_GROUP__run_signal_action(o, p)) return;
        }
    }
}
} // n0019a048

// 0019a1a0 (from src/anon/batch_w1809_nsa.cpp)
namespace n0019a1a0 {
struct W1809S19a1 { u8 type; u8 pad; u16 h2; };
struct W1809O19a1 { u8 pad[8]; W1809S19a1* p; };
s32 YS__UNIT_GROUP__check_area_jump() asm("YS__UNIT_GROUP__check_area_jump");
void YS__UNIT_GROUP__spawn_units() asm("YS__UNIT_GROUP__spawn_units");
void unit_group_signal_end() asm("unit_group_signal_end");
void func_0019b4d0() asm("func_0019b4d0");
void YS__UNIT_GROUP__appear_npc() asm("YS__UNIT_GROUP__appear_npc");
void YS__UNIT_GROUP__activate() asm("YS__UNIT_GROUP__activate");
void Ti__ACTION_PO_JUMP__exec_jump() asm("Ti__ACTION_PO_JUMP__exec_jump");
extern YsPlayerObj* ys_player asm("ys_player");
// Runs the signal action of a unit group by its type: area jump check, spawn units, end,
// NPC appear, map group activate, a Pooh jump action, or setting a player value. Returns
// 0 when the action stops further processing, else 1.
s32 YS__UNIT_GROUP__run_signal_action(W1809O19a1* o, s32 a1) asm("YS__UNIT_GROUP__run_signal_action");
s32 YS__UNIT_GROUP__run_signal_action(W1809O19a1* o, s32 a1) {
    W1809S19a1* p = o->p;
    switch (p->type) {
    case 1:
        if (a1 == 0 || YS__UNIT_GROUP__check_area_jump() == 0) return 0;
        break;
    case 2: YS__UNIT_GROUP__spawn_units(); break;
    case 3: unit_group_signal_end(); break;
    case 6: YS__UNIT_GROUP__appear_npc(); break;
    case 7:
        if (a1 == 0) break;
        func_0019b4d0(); return 0;
    case 8:
        if (a1 == 0) break;
        YS__UNIT_GROUP__activate();
        break;
    case 9: Ti__ACTION_PO_JUMP__exec_jump(); break;
    case 10: ys_player->field_b4c = p->h2; break;
    }
    return 1;
}
} // n0019a1a0

// 0019a288 (gap, never written before)
namespace n0019a288 {
struct N { u8 pad[96]; N* next; };
struct O { u32 id; u32 x; u32 y; N* head; };
s32 get_global_361f60(O*) asm("get_global_361f60");
s32 func_002ceb08(void) asm("func_002ceb08");
s32 Ti__MiniGame__is_enable_unit(u32) asm("Ti__MiniGame__is_enable_unit");
void minigame_current_call_slot12(N*) asm("minigame_current_call_slot12");
static inline N* Next(O* o, N* p) { return !p ? o->head : p->next; }
static inline void Each(O* o, N* p) {
    while ((p = Next(o, p)) != 0) minigame_current_call_slot12(p);
}
// Runs the area's unit group when enabled and allowed in the current minigame.
void func_0019a288(O* o) asm("func_0019a288");
void func_0019a288(O* o) {
    if (!get_global_361f60(o)) return;
    if (func_002ceb08() == 4) return;
    N* p = 0;
    if (!Ti__MiniGame__is_enable_unit(o->id)) return;
    Each(o, p);
}
} // n0019a288

// 0019a308 (from src/anon/batch_wcx2.cpp)
namespace n0019a308 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));
struct VA14 {
    f32 x, y, z, w;
    VA14& operator=(const VA14& s) { if (this != &s) QCOPY(this, &s); return *this; }
} __attribute__((aligned(16)));
static inline VA14 operator-(const VecD& a, const VecD& b)
{
    VA14 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                 : : "r"(&a), "r"(&b), "r"(&r) : "memory");
    return r;
}
struct Hdr39 { u8 pad[4]; u16 nb; u16 na; };
struct Ref39 { u8 pad[44]; u16 k; };
struct It40 { u8 pad[16]; Ref39* r; u8 pad2[16]; s32 cnt; };
struct Ent39 { u8 pad[32]; s32 k; };
struct Obj39 { u32 p0; u32 pad; u32 hh; u8 pad2[28]; u8* p40; };
s32 func_002ceb08(Obj39*) asm("func_002ceb08");
s32 Ti__MiniGame__is_enable_unit(u32) asm("Ti__MiniGame__is_enable_unit");
u8* Ti__MGObj__find_free_member_buffer(u32) asm("Ti__MGObj__find_free_member_buffer");
It40* Ti__MGObj__append_member_from_zone(u8*, u32, Obj39*, u8*) asm("Ti__MGObj__append_member_from_zone");
void Ti__MGObj__append_member__39(u32, Obj39*, Ent39*, It40*, It40*) asm("Ti__MGObj__append_member");
// Spawns the units of a group for a minigame: adds the zone members first, then the
// linked members (each tied to its parent), keeping the first members alive while
// linking.
void YS__UNIT_GROUP__init_minigame(Obj39* o) asm("YS__UNIT_GROUP__init_minigame");
void YS__UNIT_GROUP__init_minigame(Obj39* o)
{
    if (func_002ceb08(o) == 4) return;
    if (!Ti__MiniGame__is_enable_unit(o->p0)) return;
    It40* first = 0;
    u8* base = Ti__MGObj__find_free_member_buffer(((Hdr39*)o->hh)->na);
    for (s32 i = 0; i < ((Hdr39*)o->hh)->na; i++) {
        It40* it = Ti__MGObj__append_member_from_zone(base + i, o->p0, o, o->p40 + i * 64);
        it->cnt = 1;
        if (i == 0) first = it;
    }
    for (s32 i = 0; i < ((Hdr39*)o->hh)->nb; i++) {
        Ent39* e = (Ent39*)((u8*)o->hh + i * 64 + 44);
        It40* a = 0;
        It40* b = 0;
        if (first && e->k) {
            a = &first[e->k - 1];
            if (a->r->k) b = &first[a->r->k - 1];
        }
        Ti__MGObj__append_member__39(o->p0, o, e, a, b);
    }
    for (s32 i = 0; i < ((Hdr39*)o->hh)->na; i++) first[i].cnt--;
}
} // n0019a308

// 0019a480 (from src/anon/batch_w1568.cpp)
namespace n0019a480 {
struct Key_w1568 { u8 a, b, c; u8 pad; u16 d, e, f; };
struct Info_w1568 { u8 pad[0x1c]; u8 kind; u8 sub; u8 id; };
struct Obj_w1568_9a { u32 pad; union { u32 flags; struct { u32 b0:1; u32 :31; }; }; Info_w1568* info; };
struct Sub_w1568 { u16 a; u16 type; };
struct Ctx_w1568 { u8 pad[0x6c]; Sub_w1568* sub; };
extern u8 area_current asm("area_current");
s32 func_001917b0(void) asm("func_001917b0");
s32 worldpoint_lookup_state(u8, u8) asm("worldpoint_lookup_state");
void unit_group_map_jump(Obj_w1568_9a*, Key_w1568*, s32) asm("unit_group_map_jump");
s32 YS__UNIT_GROUP__jump_area(Obj_w1568_9a*, Key_w1568*, Sub_w1568*, s32, s32) asm("YS__UNIT_GROUP__jump_area");
s32 YS__ZONE__check_jump_kind(Ctx_w1568*, u8) asm("YS__ZONE__check_jump_kind");
// Checks whether a unit group should jump the player to another area (zone exits and
// world points). Returns nonzero and starts the jump if so.
s32 YS__UNIT_GROUP__check_area_jump(Obj_w1568_9a* p, Ctx_w1568* c) asm("YS__UNIT_GROUP__check_area_jump");
s32 YS__UNIT_GROUP__check_area_jump(Obj_w1568_9a* p, Ctx_w1568* c)
{
    s32 two = 0;
    Key_w1568 k;
    u16 m = 0xffff;
    k.a = m; k.b = m; k.c = m; k.d = m; k.e = m; k.f = m;
    s32 v = func_001917b0() ^ 2;
    if (v == 0 && p->info->id != 0) return 0;
    Info_w1568* info = p->info;
    switch (info->kind) {
    case 100: k.a = 18; k.b = 1; break;
    case 101: k.a = 2; k.b = 40; break;
    default: k.a = area_current; k.b = info->kind; break;
    }
    k.c = info->sub;
    s32 r = worldpoint_lookup_state(k.a, k.b);
    switch (c->sub->type) {
    case 0: {
        u8 bb = p->b0;
        if (!bb && r == 0 && YS__ZONE__check_jump_kind(c, p->info->id)) {
            unit_group_map_jump(p, &k, 0);
            p->flags |= 1;
        }
        break;
    }
    case 2:
        two = 1;
    case 1:
        if (!(p->flags & 0x10) && YS__UNIT_GROUP__jump_area(p, &k, c->sub, r == 0, two)) p->flags |= 0x10;
        break;
    }
    return 0;
}
} // n0019a480

// 0019a610 (from src/anon/batch_w68.cpp)
namespace n0019a610 {
struct Rec5 { s16 h[5]; };
extern Rec5 unit_group_map_jump_dest asm("unit_group_map_jump_dest");
extern u8 area_current asm("area_current");
s32 YS__SIGNAL__Call(u32, u32) asm("YS__SIGNAL__Call");
void AREA__MapJump(void*, u32, u32, u32, u32) asm("AREA__MapJump");
union Obj5b { struct { u32 f0, f4; u16* info; } s; s16 h[6]; };
// Unit group: jumps to another map when its signal is not handled.
void unit_group_map_jump(Obj5b* o, Rec5* src) asm("unit_group_map_jump");
void unit_group_map_jump(Obj5b* o, Rec5* src) {
    unit_group_map_jump_dest = *src;
    if (YS__SIGNAL__Call(1, o->s.info[1]) == 0) {
        u32 a = 0, b = 0;
        if (area_current != *(u8*)src) { a = 1; b = 1; }
        AREA__MapJump(&unit_group_map_jump_dest, a, 0, 0, b);
    }
    o->s.f4 |= 1;
}
} // n0019a610

// 0019a6c0 (from src/anon/batch_w1879_nsa.cpp)
namespace n0019a6c0 {
struct V4 { f32 x, y, z, w; V4() {} V4(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; } } __attribute__((aligned(16)));
extern void* ys_player asm("ys_player");
V4* YS__OBJ__get_pos(void*) asm("YS__OBJ__get_pos");
void YS__OBJ__get_dir(V4*, void*) asm("YS__OBJ__get_dir");
void dk__BILLBOARD__DrawGuide(u8, u8, u8) asm("dk__BILLBOARD__DrawGuide");
void billboard_show_disable_reason(f32, s32) asm("billboard_show_disable_reason");
s32 worldpoint_pair_get_message(u8, u8, s32) asm("worldpoint_pair_get_message");
static inline f32 vnorm(V4* v) {
    f32 len;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
        : "=f"(len) : "r"(v) : "$8", "memory");
    return len;
}
// Area jump check: if the player faces toward the jump point at `pos`, shows the guide
// billboard (or the "cannot enter" message) and returns 1; otherwise 0.
s32 YS__UNIT_GROUP__jump_area(void* self, u8* ids, f32* pos, u8 flag, u8 arg) asm("YS__UNIT_GROUP__jump_area");
s32 YS__UNIT_GROUP__jump_area(void* self, u8* ids, f32* pos, u8 flag, u8 arg) {
    f32 z = 0.0f;
    void* obj = ys_player;
    V4 v(pos[1], z, pos[3], z);
    V4* r = YS__OBJ__get_pos(obj);
    asm volatile("lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&v), "r"(r) : "memory");
    v.y = z;
    vnorm(&v);
    V4 w;
    YS__OBJ__get_dir(&w, obj);
    f32 dot;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvmul.xyz $vf1, $vf1, $vf2\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0" : "=f"(dot) : "r"(&v), "r"(&w) : "$8", "memory");
    if (dot >= z) {
        if (flag) dk__BILLBOARD__DrawGuide(ids[1], ids[0], arg);
        else billboard_show_disable_reason(6.0f, worldpoint_pair_get_message(ids[0], ids[1], 0));
        return 1;
    }
    return 0;
}
} // n0019a6c0

// 0019a808 (from src/anon/batch_w1965_nsa.cpp)
namespace n0019a808 {
#define W1965cQCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct W1965cV {
    f32 x, y, z, w;
    W1965cV() {}
    W1965cV(const W1965cV& o) { W1965cQCOPY(this, &o); }
    W1965cV& operator=(const W1965cV& o) { if (this != &o) W1965cQCOPY(this, &o); return *this; }
} __attribute__((aligned(16)));
struct W1965cHdr { u8 pad[24]; u8 type; u8 mode; u16 id; };
struct W1965cEnt { s32 a; f32 x, y, z; u8 pad[12]; u8 type; u8 mode; u16 id; u8 pad2[10]; u16 delay; u8 pad3[2]; u16 r; u8 lvl; u8 pad4[15]; };
struct W1965cTbl { u8 pad[4]; u16 count; u8 pad2[38]; W1965cEnt ent[1]; };
struct W1965cObj { u8 pad[8]; W1965cTbl* tbl; u8 pad2[8]; f32 timer; u8 pad3[8]; u8 level; };
extern u8 ys_unit_group_table[] asm("ys_unit_group_table");
s32 YS__OBJ__SearchBySerial(u16) asm("YS__OBJ__SearchBySerial");
s32 idset_group_contains(u8*, u16) asm("idset_group_contains");
s32 YS__UNIT_DATA_OBJ__appear(W1965cEnt*, W1965cObj*, W1965cV*) asm("YS__UNIT_DATA_OBJ__appear");
s32 func_00199938(W1965cEnt*, W1965cObj*) asm("func_00199938");
s32 unit_group_levelup_to_entry(W1965cObj*) asm("unit_group_levelup_to_entry");
W1965cV YS__UNIT_GROUP__RandomPosPlayer(s32) asm("YS__UNIT_GROUP__RandomPosPlayer");
W1965cV YS__UNIT_GROUP__RandomPos(s32, W1965cV*, f32, f32) asm("YS__UNIT_GROUP__RandomPos");
// Spawns the units (enemies or NPCs) of a unit group: walks the group's table, picks a
// position (fixed or random around the player), raises the level if needed and makes
// each unit appear.
void YS__UNIT_GROUP__spawn_units(W1965cObj* o) asm("YS__UNIT_GROUP__spawn_units");
void YS__UNIT_GROUP__spawn_units(W1965cObj* o)
{
    s32 i;
    do {
        do {
            for (i = 0; i < o->tbl->count; i++) {
                if (0.0f < o->timer) return;
                W1965cHdr* s = (W1965cHdr*)((i << 6) + (u32)o->tbl + 48);
                u8 type = s->type;
                u16 id = s->id;
                if (type == 2) {
                    s32 r;
                    if (YS__OBJ__SearchBySerial(id)) continue;
                    if (idset_group_contains(ys_unit_group_table, id)) continue;
                    if (o->level < o->tbl->ent[i].lvl) continue;
                    W1965cV v;
                    switch (o->tbl->ent[i].mode) {
                    case 1:
                        v = YS__UNIT_GROUP__RandomPosPlayer(o->tbl->ent[i].a);
                        r = YS__UNIT_DATA_OBJ__appear(&o->tbl->ent[i], o, &v);
                        break;
                    case 2:
                        v.x = o->tbl->ent[i].x;
                        v.y = o->tbl->ent[i].y;
                        v.z = o->tbl->ent[i].z;
                        v = YS__UNIT_GROUP__RandomPos(o->tbl->ent[i].a, &v, (f32)o->tbl->ent[i].r, 0.0f);
                        r = YS__UNIT_DATA_OBJ__appear(&o->tbl->ent[i], o, &v);
                        break;
                    case 0:
                    default:
                        r = func_00199938(&o->tbl->ent[i], o);
                        break;
                    }
                    if (r) o->timer = (f32)o->tbl->ent[i].delay;
                }
            }
        } while (!(o->timer <= 0.0f));
    } while (unit_group_levelup_to_entry(o));
}
} // n0019a808

// 0019a9e0 (from src/anon/tiny_auto80_queue.cpp)
namespace n0019a9e0 {
// Returns 1 when the data linked from object `a1` (field at 2076) has a byte at offset 48 of at
// least 100, else 0.
u32 byte48_ge100(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("byte48_ge100");
u32 byte48_ge100(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r14 = *(u32*)((u32)r5 + (s32)(2076));
    r2 = 0u;
    if (r14 != 0u) {
        r15 = (u32)(*(u8*)((u32)r14 + (s32)(48)));
        r15 = ((u32)r15 < 0x00000064u);
        r2 = ((u32)r15 < 0x00000001u);
    }
    return r2;
}
} // n0019a9e0

// 0019aa00 (from src/anon/batch_w45.cpp)
namespace n0019aa00 {
struct BF { u32 f0; u32 flag : 1; };
s32 byte48_ge100(u8*, u8*) asm("byte48_ge100");
void unit_group_dec_count(u8*) asm("unit_group_dec_count");
// Unit group enemy death: counts the enemy as defeated if it counts for the group.
void YS__UNIT_GROUP__dead_enemy(BF* a0, UgBtlObj* a1) asm("YS__UNIT_GROUP__dead_enemy");
void YS__UNIT_GROUP__dead_enemy(BF* a0, UgBtlObj* a1) {
    if ((u8)a0->flag) return;
    if (!(a1->flags_588 & 0x800)) return;
    if (byte48_ge100((u8*)a0, (u8*)a1)) return;
    unit_group_dec_count((u8*)a0);
}
} // n0019aa00

// 0019aa60 (from src/anon/batch_w89.cpp)
namespace n0019aa60 {
extern u8 ys_unit_group_table asm("ys_unit_group_table");
s32 byte48_ge100(u8*, u8*) asm("byte48_ge100");
u32 func_0016bff0(u8*) asm("func_0016bff0");
void idset_group_remove(u8*, u32) asm("idset_group_remove");
s32 func_0016bf20(u8*) asm("func_0016bf20");
void unit_group_dec_count(u8*) asm("unit_group_dec_count");
// Removes an enemy from its unit group's id table (a dead one only when byte48_ge100 says so); a
// live one of kind 0, 1 or 3 with flag 0x800 also lowers the group count. Then resets field_14
// from the group definition.
void YS__UNIT_GROUP__leave_enemy(UnitGroup* o, UgBtlObj* e) asm("YS__UNIT_GROUP__leave_enemy");
void YS__UNIT_GROUP__leave_enemy(UnitGroup* o, UgBtlObj* e) {
    if (e->flags_7f8 & 4) {
        if (byte48_ge100((u8*)o, (u8*)e)) idset_group_remove(&ys_unit_group_table, func_0016bff0((u8*)e));
    } else {
        idset_group_remove(&ys_unit_group_table, func_0016bff0((u8*)e));
        s32 r = func_0016bf20((u8*)e);
        if (r >= 0 && (r < 2 || r == 3) && (e->flags_588 & 0x800)) unit_group_dec_count((u8*)o);
    }
    o->field_14 = o->def->field_20;
}
} // n0019aa60

// 0019ab30 (from src/anon/batch_w24.cpp)
namespace n0019ab30 {
s32 idset_group_contains(void*) asm("idset_group_contains");
extern u8 ys_unit_group_table asm("ys_unit_group_table");
// Unit group: when the id set does not contain it, bumps the counter; returns 1 if
// bumped.
s32 unit_group_bump_counter_if_absent(s32* p) asm("unit_group_bump_counter_if_absent");
s32 unit_group_bump_counter_if_absent(s32* p) {
    if (!idset_group_contains(&ys_unit_group_table)) {
        s32 v = p[7] + 1;
        p[7] = v;
        p[6] = v;
        return 1;
    }
    return 0;
}
} // n0019ab30

// 0019ab80 (from src/anon/auto80_199_queue.cpp)
namespace n0019ab80 {
// Lowers a unit group's remaining count: sends signal 3 with the group id when it
// reaches 0, and signal 2 when no group has units left (all enemies defeated).
void unit_group_dec_count(u32 unitGroup) asm("unit_group_dec_count");
void unit_group_dec_count(u32 unitGroup) {
    u32 flags = ((UnitGroup*)unitGroup)->flags;
    u8 t6 = (u8)(flags & 1);
    if (t6 != 0) {
        return;
    }

    flags = ((UnitGroup*)unitGroup)->field_18;
    flags = flags - 1;
    ((UnitGroup*)unitGroup)->field_18 = flags;
    if (flags == 0) {
        YS__SIGNAL__Call(3, ((UnitGroup*)unitGroup)->def->id);
    }

    if (unit_group_sum_remaining() != 0) {
        return;
    }

    YS__SIGNAL__Call(2, 0);
}
} // n0019ab80

// 0019abe8 (from src/anon/tiny_auto80_queue.cpp)
namespace n0019abe8 {
extern u8 ys_unit_group_state asm("ys_unit_group_state");
extern u8 ys_unit_group_pool asm("ys_unit_group_pool");
// Adds up the remaining counts (offset 24) of all loaded unit groups. Probably the
// number of enemies still left to appear in the area.
u32 unit_group_sum_remaining(void) asm("unit_group_sum_remaining");
u32 unit_group_sum_remaining(void) {
    u32 t7 = *(u32*)((u32)&ys_unit_group_state + (s32)(0));
    u32 result = 0u;
    if ((s32)t7 > 0) {
        u32 t6 = t7;
        t7 = (u32)&ys_unit_group_pool;
        u32 t5 = (u32)((s32)t7 + (24));
        do {
            t7 = *(u32*)((u32)t5 + (s32)(0));
            t6 = (u32)((s32)t6 + (-1));
            result = (u32)(result + t7);
            t5 = (u32)((s32)t5 + (56));
        } while (t6 != 0u);
    }
    return result;
}
} // n0019abe8

// 0019ac30 (from src/anon/tiny_auto80_queue.cpp)
namespace n0019ac30 {
u32 idset_group_contains(...) asm("idset_group_contains");
u32 YS__OBJ__SearchBySerial(...) asm("YS__OBJ__SearchBySerial");
extern u8 ys_unit_group_table asm("ys_unit_group_table");
// Unit group: returns 1 if the id is in the group set but its object is not in the
// level.
u32 func_0019ac30(u32 a0, u32 a1) asm("func_0019ac30");
u32 func_0019ac30(u32 a0, u32 a1) {
    u32 s0 = a1;
    u32 result = 0u;
    if (idset_group_contains((u32)&ys_unit_group_table) != 0u) {
        u32 v0 = YS__OBJ__SearchBySerial(s0);
        result = (u32)(v0 < 1u);
    }
    return result;
}
} // n0019ac30

// 0019ac80 (from src/anon/batch_w64.cpp)
namespace n0019ac80 {
s32 func_0019ad58(u8*) asm("func_0019ad58");
void YS__UNIT_GROUP__levelup(u8*) asm("YS__UNIT_GROUP__levelup");
s32 unit_group_has_level_entry(u8*, u8) asm("unit_group_has_level_entry");
// Unit group: raises the group level until it reaches a level with an entry; returns 0
// at level 200 or when not allowed.
s32 unit_group_levelup_to_entry(UnitGroup* p) asm("unit_group_levelup_to_entry");
s32 unit_group_levelup_to_entry(UnitGroup* p) {
    if (p->level >= 200) return 0;
    s32 n = func_0019ad58((u8*)p);
    if (p->def->field_22 < n) return 0;
    while (1) {
        YS__UNIT_GROUP__levelup((u8*)p);
        if (unit_group_has_level_entry((u8*)p, p->level)) return 1;
        if (p->level >= 200) return 0;
    }
}
} // n0019ac80

// 0019ad00 (from src/anon/batch_w2365.cpp)
namespace n0019ad00 {
struct W2365_Ent { u8 type; u8 pad1[0x13]; u8 id; u8 pad2[0x2b]; };
struct W2365_Tbl { u8 pad0[4]; u16 count; u8 pad1[0x42]; W2365_Ent e[1]; };
struct W2365_Own { u8 pad0[8]; W2365_Tbl* tbl; };
// Returns whether the unit group table has a level entry with the given id.
s32 unit_group_has_level_entry(W2365_Own* o, s32 id) asm("unit_group_has_level_entry");
s32 unit_group_has_level_entry(W2365_Own* o, s32 id)
{
    for (s32 i = 0; i < o->tbl->count; i++) {
        if (o->tbl->e[i].type == 2 && o->tbl->e[i].id == id) return 1;
    }
    return 0;
}
} // n0019ad00

// 0019ad58 (from src/anon/batch_w88.cpp)
namespace n0019ad58 {
struct E19ad58 { u8 pad[12]; u32 obj; u8 pad2[24]; u8 kind; u8 pad3; u16 id; u8 pad4[16]; u8 lv; u8 pad5[3]; };
struct T19ad58 { u8 pad[4]; u16 n; u8 pad2[26]; E19ad58 e[1]; };
s32 func_0019ac30(u8*, u16) asm("func_0019ac30");
u8* func_0016e920(u32) asm("func_0016e920");
#define TAB19ad58 ((T19ad58*)((UnitGroup*)p)->def)
// Adds up a value from the object entries of the group table entries that may appear
// (kind 0/3 always, kind 2 when the level `p[32]` is high enough) and are not already
// present.
s32 func_0019ad58(u8* p) asm("func_0019ad58");
s32 func_0019ad58(u8* p) {
    s32 sum = 0;
    for (s32 i = 0; i < TAB19ad58->n; i++) {
        switch (TAB19ad58->e[i].kind) {
        case 2:
            if (p[32] < TAB19ad58->e[i].lv) continue;
            break;
        case 0:
        case 3:
            break;
        default:
            continue;
        }
        if (!func_0019ac30(p, TAB19ad58->e[i].id)) sum += ((YsObjEntry*)func_0016e920(TAB19ad58->e[i].obj))->field_54;
    }
    return sum;
}
} // n0019ad58

// 0019ae60 (from src/anon/batch_w26.cpp)
namespace n0019ae60 {
void YS__UNIT_GROUP__check_levelup(void*, u8) asm("YS__UNIT_GROUP__check_levelup");
// Raises a unit group's level (max 200) and checks for the level up point.
void YS__UNIT_GROUP__levelup(UnitGroup* p) asm("YS__UNIT_GROUP__levelup");
void YS__UNIT_GROUP__levelup(UnitGroup* p) {
    if (p->level < 200) {
        p->level++;
        UgDef* d = p->def;
        if (d->levelup_at && p->level >= d->levelup_at) YS__UNIT_GROUP__check_levelup(p, d->levelup_lv);
    }
}
} // n0019ae60

// 0019aec0 (from src/anon/batch_w77.cpp)
namespace n0019aec0 {
extern u8 ys_unit_group_table asm("ys_unit_group_table");
s32 func_0019ac30(void*, u16) asm("func_0019ac30");
void idset_group_remove(void*, u16) asm("idset_group_remove");
struct Rec { u8 pad[30]; u16 id; u8 pad2[16]; u8 lv; u8 pad3[15]; };
struct Def { u8 pad[72]; u8 kind; u8 pad2[63]; };
struct Tbl { u8 pad[4]; u16 count; u8 pad2[2]; Def d[1]; };
struct Own { u8 pad[8]; Tbl* tbl; u8 pad2[20]; u8 lv; u8 pad3[3]; Rec* recs; };
// Unit group: removes members that are at or above the new level from the group's id set
// and stores the level.
void YS__UNIT_GROUP__check_levelup(Own* p, s32 lv) asm("YS__UNIT_GROUP__check_levelup");
void YS__UNIT_GROUP__check_levelup(Own* p, s32 lv)
{
    for (s32 i = 0; i < p->tbl->count; i++) {
        if (*((u8*)p->tbl + i * 64 + 72) != 2) continue;
        if (p->recs[i].lv < lv) continue;
        if (func_0019ac30(p, p->recs[i].id))
            idset_group_remove(&ys_unit_group_table, p->recs[i].id);
    }
    p->lv = lv;
}
} // n0019aec0

// 0019af98 (from src/anon/batch_w19.cpp)
namespace n0019af98 {
void YS__SIGNAL__Call(u32, u32) asm("YS__SIGNAL__Call");
// Unit group end: sends its end signal and marks it ended.
void unit_group_signal_end(UnitGroup* p) asm("unit_group_signal_end");
void unit_group_signal_end(UnitGroup* p) {
    UgDef* t = p->def;
    YS__SIGNAL__Call(t->end_signal, t->id);
    p->flags |= 1;
}
} // n0019af98

// 0019afd8 (from src/anon/batch_w97.cpp)
namespace n0019afd8 {
struct Vq {
    f32 x, y, z, w;
    Vq& operator=(const Vq& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct Unit19b { u8 pad[72]; u16 f0 : 3; u16 big : 1; u16 rest : 12; bool isBig() { return big; } };
extern u32 ys_player asm("ys_player");
const Vq* YS__OBJ__get_pos(u32) asm("YS__OBJ__get_pos");
Unit19b* func_0016e920(u32) asm("func_0016e920");
Vq YS__BG__RandomPosAir(const Vq*, u32, f32, f32, f32, f32) asm("YS__BG__RandomPosAir");
Vq func_001a7888(const Vq*, u32, f32, f32) asm("func_001a7888");
// Picks a random spawn position near Sora, in the air for big enemies and on the ground
// otherwise.
Vq YS__UNIT_GROUP__RandomPosPlayer(u32 u) asm("YS__UNIT_GROUP__RandomPosPlayer");
Vq YS__UNIT_GROUP__RandomPosPlayer(u32 u) {
    Vq r;
    r = *YS__OBJ__get_pos(ys_player);
    r.y += -200.0f;
    if (func_0016e920(u)->isBig()) {
        r = YS__BG__RandomPosAir(&r, 0x10002, 150.0f, 450.0f, -100.0f, 100.0f);
    } else {
        r = func_001a7888(&r, 0x10001, 150.0f, 450.0f);
    }
    return r;
}
} // n0019afd8

// 0019b0e8 (from src/anon/batch_w55.cpp)
namespace n0019b0e8 {
u8* func_0016e920(u32) asm("func_0016e920");
void YS__BG__RandomPosAir(u8*, u32, s32, f32, f32, f32, f32) asm("YS__BG__RandomPosAir");
void func_001a7888(u8*, u32, s32, f32, f32, f32, f32) asm("func_001a7888");
// Picks a random position for a unit in the group's area, in the air for flying objects, else on the ground.
u8* YS__UNIT_GROUP__RandomPos(u8* a, u32 b, u32 c, f32 f, f32 g) asm("YS__UNIT_GROUP__RandomPos");
u8* YS__UNIT_GROUP__RandomPos(u8* a, u32 b, u32 c, f32 f, f32 g) {
    u8* o = func_0016e920(b);
    if ((u8)((((YsObjEntry*)o)->flags16 >> 3) & 1)) YS__BG__RandomPosAir(a, c, 2, 0.0f, f, -g, g);
    else func_001a7888(a, c, 1, 0.0f, f, -g, g);
    return a;
}
} // n0019b0e8

// 0019b180 (from src/anon/batch_w83.cpp)
namespace n0019b180 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QWord {
    u32 v[4];
    QWord() {}
    QWord(const QWord& o) { QCOPY(this, &o); }
    QWord& operator=(const QWord& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
s32 func_0016bff0(void*) asm("func_0016bff0");
struct VTest { virtual void f0(); virtual void f4(); virtual s32 test(QWord*); u8 pad[92]; VTest* next; };
u8* YS__BTLOBJ__Each(u8*) asm("YS__BTLOBJ__Each");
QWord* YS__OBJ__get_pos(u8*) asm("YS__OBJ__get_pos");
void YS__SIGNAL__Call(s32, u32) asm("YS__SIGNAL__Call");
// Battle unit group update: for each battle object inside one of the group's areas,
// calls the group's end signal when it changes groups, and stores the group id on it.
void YS__UNIT_GROUP__exec_battle(UnitGroup* p) asm("YS__UNIT_GROUP__exec_battle");
void YS__UNIT_GROUP__exec_battle(UnitGroup* p) {
    QWord v;
    u8* it = 0;
    while ((it = YS__BTLOBJ__Each(it))) {
        v = *YS__OBJ__get_pos(it);
        VTest* o = 0;
        while ((o = !o ? (VTest*)p->list : o->next)) {
            if (o->test(&v)) {
                if ((((UgBtlObj*)it)->group_id & ~0x10000) != p->def->id) {
                    YS__SIGNAL__Call((s32)p->def->end_signal, func_0016bff0(it));
                }
                ((UgBtlObj*)it)->group_id = p->def->id;
                break;
            }
        }
    }
}
} // n0019b180

// 0019b260 (from src/anon/batch_w35.cpp)
namespace n0019b260 {
struct E56 { u32 a, b; u16* p; u8 pad[44]; };
extern s32 ys_unit_group_state asm("ys_unit_group_state");
extern E56 ys_unit_group_pool[] asm("ys_unit_group_pool");
// Finds the unit group with the given id; returns null if none.
u32 YS__UNIT_GROUP__Search(u32 id, u32, u32, u32) asm("_Z22YS__UNIT_GROUP__Searchjjjj");
u32 YS__UNIT_GROUP__Search(u32 id, u32, u32, u32) {
    for (s32 i = 0; i < ys_unit_group_state; i++) {
        E56* e = &ys_unit_group_pool[i];
        if (e->p[1] == id) return (u32)e;
    }
    return 0;
}
} // n0019b260

// 0019b2b0 (from src/yasui/libys/unitgroup.cpp, YS::UNIT_GROUP::Disable)
namespace n0019b2b0 {
u32 YS__UNIT_GROUP__Search(u32) asm("YS__UNIT_GROUP__Search");
// Turns off the unit group with the given id.
u32 UG_Disable(s32 group) asm("_ZN2YS10UNIT_GROUP7DisableEi");
u32 UG_Disable(s32 group) {
    u32 unitGroup = YS__UNIT_GROUP__Search((u32)group);
    u32 flags = ((UnitGroup*)unitGroup)->flags;
    flags = (u32)(flags | 0x0001u);
    ((UnitGroup*)unitGroup)->flags = flags;
    return unitGroup;
}
} // n0019b2b0

// 0019b2d8 (from src/anon/batch_w9.cpp)
namespace n0019b2d8 {
u8* YS__UNIT_GROUP__Search(void*, s32) asm("YS__UNIT_GROUP__Search");
void group_enable(void* g, s32 i) asm("_ZN2YS10UNIT_GROUP6EnableEi");
void group_enable(void* g, s32 i) {
    UnitGroup* u = (UnitGroup*)YS__UNIT_GROUP__Search(g, i);
    u->flags &= ~1;
}
} // n0019b2d8

// 0019b308 (from src/yasui/libys/unitgroup.cpp, YS::UNIT_GROUP::get_rtn_param)
namespace n0019b308 {
// Unit group: returns the routine parameter for groups of type 6, else 0.
u32 UG_get_rtn_param(UnitGroup* self) asm("_ZN2YS10UNIT_GROUP13get_rtn_paramEv");
u32 UG_get_rtn_param(UnitGroup* self) {
    UgDef* def = self->def;
    u32 r14 = 6u;
    u32 type = (u32)def->type;
    u32 result = 0u;
    if (type == r14) {
        result = self->rtn_param;
    }
    return result;
}
} // n0019b308

// 0019b328 (from src/anon/batch_w28.cpp)
namespace n0019b328 {
// Returns the path with an id from a unit group (any path for -1).
u8* YS__UNIT_GROUP__get_path(UnitGroup* p, s32 id) asm("YS__UNIT_GROUP__get_path");
u8* YS__UNIT_GROUP__get_path(UnitGroup* p, s32 id) {
    u16* e = p->paths;
    for (s32 i = 0; i < p->def->path_count; i++) {
        if (id < 0 || e[0] == id) return (u8*)e;
        e = (u16*)((u8*)e + e[1] * 12 + 8);
    }
    return 0;
}
} // n0019b328

// 0019b380 (from src/anon/batch_w25.cpp)
namespace n0019b380 {
struct O19b { u8 pad[8]; u8* hdr; u8 pad2[32]; u8* first; };
// Unit group: returns the path with the given id, or 0.
u8* YS__UNIT_GROUP__get_path_by_id(O19b* o, u32 id) asm("YS__UNIT_GROUP__get_path_by_id");
u8* YS__UNIT_GROUP__get_path_by_id(O19b* o, u32 id) {
    s32 i;
    u8* e = o->first;
    for (i = 0; i < ((UgDef*)o->hdr)->path_count; i++) {
        if (e[5] == id) return e;
        e = e + ((UgPath*)e)->count * 12 + 8;
    }
    return 0;
}
} // n0019b380

// 0019b3d0 (from src/anon/batch_w2436.c)
namespace n0019b3d0 {
struct N19b3d0;
struct Vt19b3d0 { void* f0; void* f4; s32 (*f8)(struct N19b3d0*, void*); };
struct I19b3d0 { u8 pad[0x2c]; u16 h2c; };
struct N19b3d0 { struct Vt19b3d0* vt; u8 pad[0x5c]; struct N19b3d0* next; u8 pad2[8]; struct I19b3d0* info; };
struct T19b3d0 { u8 type; };
struct O19b3d0 { u8 pad[8]; struct T19b3d0* t; struct N19b3d0* first; };
static inline struct N19b3d0* Next19b3d0(struct O19b3d0* o, struct N19b3d0* p) {
    return !p ? o->first : p->next;
}
struct N19b3d0* YS__UNIT_GROUP__get_in_rtn_appeal_zone(struct O19b3d0* o, void* arg) asm("YS__UNIT_GROUP__get_in_rtn_appeal_zone");
struct N19b3d0* YS__UNIT_GROUP__get_in_rtn_appeal_zone(struct O19b3d0* o, void* arg) {
    struct N19b3d0* r;
    struct N19b3d0* p;
    if (o->t->type == 6) goto L;
    r = 0;
RET:
    return r;
L:
    p = 0;
    while ((p = Next19b3d0(o, p)) != 0) {
        if (p->info->h2c == 0 && p->vt->f8(p, arg)) { r = p; goto RET; }
    }
    r = 0;
    goto RET;
}
} // n0019b3d0

// 0019b478 (gap)
namespace n0019b478 {
struct S16 { u32 a, b, c, d; void reset() { c = d; } };
struct E56 { u8 pad[16]; S16 s; u8 pad2[24]; };
extern s32 ys_unit_group_state asm("ys_unit_group_state");
extern E56 ys_unit_group_pool[] asm("ys_unit_group_pool");
extern u8 ys_unit_group_table asm("ys_unit_group_table");
void idset_group_clear_current(void*) asm("idset_group_clear_current");
// Resets the current member set of each unit group.
void func_0019b478(void) asm("func_0019b478");
void func_0019b478(void) {
    for (s32 i = 0; i < ys_unit_group_state; i++) {
        E56* e = &ys_unit_group_pool[i];
        S16* p = &e->s;
        p->c = p->d;
    }
    idset_group_clear_current(&ys_unit_group_table);
}
} // n0019b478

// 0019b4d0 (from src/anon/tiny_wrappers_more.cpp)
namespace n0019b4d0 {
u32 YS__LIGHTCYCLE__request(u32, u32, u32, u32) asm("YS__LIGHTCYCLE__request");
u32 func_0019b4d0(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0019b4d0");
u32 func_0019b4d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS__LIGHTCYCLE__request(a1, ((u32)(*(u32*)((u32)(((u32)(*(u32*)((u32)(a0) + 8u)))) + 28u))), ((u32)(((u32)(*(u32*)((u32)(((u32)(*(u32*)((u32)(a1) + 108u)))) + 40u)))) & 0x1u), a3);
}
} // n0019b4d0

// 0019b500 (from src/anon/batch_w78.cpp)
namespace n0019b500 {
struct W78Vec {
    f32 x, y, z, w;
    W78Vec& operator=(const W78Vec& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline void vsub(W78Vec* d, const W78Vec* a, const W78Vec* b) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(a), "r"(b) : "memory");
}
static inline W78Vec operator-(const W78Vec& a, const W78Vec& b) { W78Vec r; vsub(&r, &a, &b); return r; }
struct W78Sub { u8 pad[24]; u8 kind; u8 p25; u16 id; u8 pad2[12]; };
s32 YS__OBJ__SearchBySerial(u16) asm("YS__OBJ__SearchBySerial");
u8* func_00199938(UgDefEntry*, void*) asm("func_00199938");
void YS__FADE__start(u8*, f32, f32, f32) asm("YS__FADE__start");
// Spawns the NPCs of a unit group that are not already in the level.
void YS__UNIT_GROUP__appear_npc(u8* o) asm("YS__UNIT_GROUP__appear_npc");
void YS__UNIT_GROUP__appear_npc(u8* o) {
    for (s32 i = 0; i < ((UnitGroup*)o)->def->count; i++) {
        // entry i, viewed from its +4 (W78Sub: kind/id at 0x18/0x1a); this address form keeps the match
        W78Sub* s = (W78Sub*)&((UgDef*)((u8*)(i * 64) + (u32)((UnitGroup*)o)->def))->e[0].x;
        if (s->kind == 2 && !YS__OBJ__SearchBySerial(s->id)) {
            UgBtlObj* r = (UgBtlObj*)func_00199938(&((UnitGroup*)o)->def->e[i], o);
            if (!(r->flags_7f8 & 0x10)) YS__FADE__start(r->fade_82c_bytes, 0.0f, 1.0f, 10.0f);
        }
    }
}
} // n0019b500

// 0019b5d8 (from src/anon/auto80_199_queue.cpp)
namespace n0019b5d8 {
void YS__UNIT_GROUP__activate(u32 a0, u32 a1) asm("YS__UNIT_GROUP__activate");
// a1 holds at +0x6c a record whose bytes 0x2e/0x2f are map group numbers plus one.
struct Act19Info { u8 pad_0x0[0x2e]; u8 group_2e; u8 group_2f; };
struct Act19 { u8 pad_0x0[0x6c]; u32 info; };
// Activates a unit group's map groups: turns on its "show" map group if off and turns
// off its "hide" map group if on.
void YS__UNIT_GROUP__activate(u32 a0, u32 a1) {
    (void)a0;
    Act19* s0 = (Act19*)a1;
    u32 act19Info = ((Act19*)a1)->info;
    u32 t7 = ((Act19Info*)act19Info)->group_2e;
    if (t7 != 0) {
        if (dk__Map__isOnGroup(t7 - 1) == 0) {
            u32 t7b = s0->info;
            func_0015ee90(((Act19Info*)t7b)->group_2e - 1);
        }
        act19Info = s0->info;
    }

    t7 = ((Act19Info*)act19Info)->group_2f;
    if (t7 != 0) {
        if (dk__Map__isOnGroup(t7 - 1) != 0) {
            u32 t7b = s0->info;
            func_0015ee10(((Act19Info*)t7b)->group_2f - 1);
            return;
        }
    }
}
} // n0019b5d8

// 0019b668 (from src/anon/batch_w1647.cpp)
namespace n0019b668 {
struct W1647V4 {
    f32 x, y, z, w;
    W1647V4() {}
    W1647V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {}
    W1647V4& operator=(const W1647V4& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    W1647V4 operator-(const W1647V4& o) const {
        W1647V4 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "r"(&o) : "memory");
        return r;
    }
    W1647V4& operator-=(const W1647V4& o) {
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "memory");
        return *this;
    }
    f32 dot(const W1647V4& o) const {
        f32 r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvmul.xyz $vf1, $vf1, $vf2\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0" : "=f"(r) : "r"(this), "r"(&o) : "$8", "memory");
        return r;
    }
    f32 normalize() {
        f32 len;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)" : "=f"(len) : "r"(this) : "$8", "memory");
        return len;
    }
} __attribute__((aligned(16)));
struct W1647V3 { f32 x, y, z; };
struct W1647Unit { u8 pad0[4]; W1647V3 pos; u8 pad10[0xe]; u16 id; u8 pad20[0x20]; };
struct W1647UnitHdr { u8 pad0[4]; u16 count; u8 pad6[0x16]; f32 range; u8 pad20[0xc]; W1647Unit units[1]; };
struct W1647Group { u8 pad0[8]; W1647UnitHdr* hdr; };
struct W1647Obj;
struct W1647ObjVt { void* f[8]; void (*kill)(W1647Obj*); };
struct W1647Obj { W1647ObjVt* vt; };
W1647Obj* YS__OBJ__SearchBySerial(u16) asm("YS__OBJ__SearchBySerial");
W1647V4* YS__OBJ__get_pos(void*) asm("YS__OBJ__get_pos");
void YS__OBJ__get_dir(W1647V4*, void*) asm("YS__OBJ__get_dir");
s32 idset_group_contains(void*, u16) asm("idset_group_contains");
f32 fabsf(f32) asm("fabsf");
void W1647_appear(W1647Unit*, W1647Group*) asm("_ZNK2YS13UNIT_DATA_OBJ6appearEPNS_10UNIT_GROUPE");
extern void* ys_player asm("ys_player");
extern u8 ys_unit_group_table[] asm("ys_unit_group_table");
// Pooh jump minigame: jump step of a unit group member: finds the object it jumps to,
// checks distance and direction and makes the next group members appear.
void Ti__ACTION_PO_JUMP__exec_jump(W1647Group* g) asm("Ti__ACTION_PO_JUMP__exec_jump");
void Ti__ACTION_PO_JUMP__exec_jump(W1647Group* g)
{
    s32 i = 0;
    W1647UnitHdr* h = g->hdr;
    void* player = ys_player;
    W1647Unit* u = h->units;
    for (; i < h->count; i++, u++) {
        W1647V4 d;
        W1647Obj* o = YS__OBJ__SearchBySerial(u->id);
        if (o != 0) {
            d = *YS__OBJ__get_pos(o) - *YS__OBJ__get_pos(player);
            f32 dist = fabsf((fabsf(d.x) > fabsf(d.z)) ? d.x : d.z);
            if (g->hdr->range < dist) {
                o->vt->kill(o);
            } else if (1000.0f < dist) {
                d.normalize();
                W1647V4 t;
                YS__OBJ__get_dir(&t, player);
                if (d.dot(t) < -0.7f) o->vt->kill(o);
            }
        } else if (idset_group_contains(ys_unit_group_table, u->id) == 0) {
            f32 px = u->pos.x, py = u->pos.y, pz = u->pos.z;
            d.x = px; d.y = py; d.z = pz; d.w = 0.0f;
            d -= *YS__OBJ__get_pos(player);
            if (fabsf(d.x) > fabsf(d.z)) {
                if (!(fabsf(d.x) < g->hdr->range)) goto next;
            } else {
                if (!(fabsf(d.z) < g->hdr->range)) goto next;
            }
            {
                d.normalize();
                W1647V4 t;
                YS__OBJ__get_dir(&t, player);
                if (-0.7f < d.dot(t)) W1647_appear(u, g);
            }
        }
    next:
        h = g->hdr;
    }
}
} // n0019b668

// 0019b970 (from src/anon/batch_w1785.cpp)
namespace n0019b970 {
struct Sub19 { u32 a; u32 b; u32 c; u32 d; };
struct Elem19 { u32 x0; Sub19 s; u8 pad[36]; ~Elem19(); };
void unit_group_delete_objs(Elem19*) asm("unit_group_delete_objs");
inline Elem19::~Elem19() { unit_group_delete_objs(this); }
extern Elem19 ys_unit_group_pool[64] asm("ys_unit_group_pool");
// Static setup/teardown of the 64 unit groups (for priority 0xffff): with `init` 1 clears their
// fields, with `init` 0 deletes the objects of every group, last group first.
void wt19(u32 init, u32 prio, u32, u32) asm("_Z36YS__UNIT_GROUP__static_init_destructjjjj");
void wt19(u32 init, u32 prio, u32, u32)
{
    if (prio == 0xffff && init == 1) {
        Elem19* e = ys_unit_group_pool;
        Sub19* p = &e->s;
        for (int i = 63; i != -1; i--) {
            p->a = 0;
            p->d = 0;
            p->c = 0;
            p = (Sub19*)((u8*)p + 56);
        }
    }
    if (prio == 0xffff && init == 0) {
        Elem19* a = ys_unit_group_pool;
        if (a) {
            Elem19* p = a + 64;
            Elem19* base = a;
        top:
            if (p == base) goto out;
            p--;
            unit_group_delete_objs(p);
            goto top;
        out:;
        }
    }
}
} // n0019b970


// 0019ba20 (from src/anon/tiny_wrappers_more.cpp)
namespace n0019ba20 {
u32 YS__UNIT_GROUP__static_init_destruct(u32, u32, u32, u32) asm("YS__UNIT_GROUP__static_init_destruct");
u32 YS__UNIT_GROUP__static_init(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__UNIT_GROUP__static_init");
u32 YS__UNIT_GROUP__static_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS__UNIT_GROUP__static_init_destruct(0x00000001u, 0x0000ffffu, a2, a3);
}
} // n0019ba20

// 0019ba40 (gap: _GLOBAL__D_ stub)
namespace n0019ba40 {
u32 YS__UNIT_GROUP__static_init_destruct(u32, u32, u32, u32) asm("YS__UNIT_GROUP__static_init_destruct");
u32 func_0019ba40(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0019ba40");
u32 func_0019ba40(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS__UNIT_GROUP__static_init_destruct(0, 0x0000ffffu, a2, a3);
}
} // n0019ba40
