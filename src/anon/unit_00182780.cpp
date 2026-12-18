/*
 * System overview: battle units (YS::UNIT), groups of objects with their own update and draw.
 * What it does in the game: units live in a static pool of 64 and are created per object from its
 *   unit data (with an object or a script); Activate starts a unit's script or its group appear;
 *   ActivateAll / activate by 4-letter key start several; the unit task copies each battle object's
 *   position and runs its group; update reads the group's files; draw runs the group; delete
 *   removes all units newest first; ClearPlayer and path lookup by id help the rest.
 * Connections: YS::BTLOBJ (the player as the unit task sees it) and the unit groups.
 */
#include "../common/types.h"
#include "unit_00185d10_obj.h"

// The player as YS__UNIT__ExecTask sees it (YS::BTLOBJ plus one word).
struct U182780Player : YsBtlObj {
    u8 pad_0xb44[8];
    s32 field_b4c;         // 0xb4c reset to -1 while flags_588 bit 0x80 is set
};
YS_BTL_CHECK(U182780Player, field_b4c, 0xb4c);

// YS::UNIT (0x182780-0x183088): one battle unit (an object with its own update and draw
// routines). Units live in a static pool of 64 and are created per object from its data.

#define UNIT_QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")

struct UnitQ { u32 w[4]; } __attribute__((aligned(16)));
struct UnitDef { u8 p0[12]; u16 f12; };
struct UnitItem { u8 p0[8]; UnitDef* def; u8 p12[40]; u8* f52; };
struct UnitHdr { u32 f0; s32 n; u8 data[1]; };

extern "C" {
UnitHdr* YS__AREADATA__GetUnitData(void*);
UnitItem* YS__UNIT_GROUP__operator_new(s32);
void YS__UNIT_GROUP__UNIT_GROUP(UnitItem*, void*, u8*);
void unit_group_delete_objs(void*);
void YS__UNIT_GROUP__operator_delete(void*);
void YS__UNIT_GROUP__read_request(void*);
void YS__UNITSCRIPT__Start(void*);
void YS__UNIT_GROUP__init_appear(void*);
void YS__UNIT_GROUP__exec(void*);
void func_00102c18(s32, s32, void (*)(void));  // FIELD::CreateTask
u8* YS__BTLOBJ__Each(u8*);
s32 YS__OBJ__is_exist(u8*);
UnitQ* YS__OBJ__get_pos(u8*);  // obj_get_attach_or_alt
u32 YS__UNIT_GROUP__get_path(void*, u32);
u32 YS__UNIT_GROUP__get_path_by_id(void*, u32);
void YS__UNIT_GROUP__init_minigame(void*);
}

s32 ys_unit_count = 0;   // units in use
u8* ys_unit_player = 0;   // player

namespace YS {

class UNIT {
public:
    u32 key;     // 0
    u32 flags;   // 4 (1: plain value, 2: inactive)
    void* obj;   // 8
    UNIT() { flags = 0; }
    UNIT(u32 k, void* o, u8 inactive);
    UNIT(u32 k, u32 v, u8 inactive);
    ~UNIT();
    static void* operator new(unsigned int);
    static void operator delete(void*);
    void update();
    void activate();
    void draw(UnitQ* eye);
};

}  // namespace YS

static YS::UNIT ys_unit_pool[64];

void* YS::UNIT::operator new(unsigned int) {
    return &ys_unit_pool[ys_unit_count++];
}

void YS::UNIT::operator delete(void*) {
    ys_unit_count--;
}

// Unit constructor for a unit with an object.
YS::UNIT::UNIT(u32 k, void* o, u8 inactive) {
    key = k;
    obj = o;
    flags = 0;
    if (inactive) flags = 2;
}

// Unit constructor for a unit with a script.
YS::UNIT::UNIT(u32 k, u32 v, u8 inactive) {
    key = k;
    flags = 1;
    obj = (void*)v;
    if (inactive) flags = 3;
}

// Unit destructor: unless the unit is flagged as not owning it, deletes its unit group and its objects.
YS::UNIT::~UNIT() {
    u32 f = flags & 1;
    if (f != 0) return;
    void* p = obj;
    if (!p) return;
    unit_group_delete_objs(p);
    YS__UNIT_GROUP__operator_delete(p);
}

// Unit update: asks the unit's group to read its files if the unit is not disabled.
void YS::UNIT::update() {
    u32 f = flags & 1;
    if (f != 0) return;
    YS__UNIT_GROUP__read_request(obj);
}

// Activates a unit: starts its unit script if it has one, else starts its group appear.
void YS::UNIT::activate() {
    u32 f = flags;
    flags = f & ~2;
    f &= 1;
    if (f != 0) YS__UNITSCRIPT__Start(obj);
    else YS__UNIT_GROUP__init_appear(obj);
}

// Unit draw: runs the unit's group if the unit is not disabled.
void YS::UNIT::draw(UnitQ*) {
    u32 f = flags & 1;
    if (f != 0) return;
    YS__UNIT_GROUP__exec(obj);
}

extern "C" {

// Creates the units of an object from its unit data.
void YS__UNIT__Entry(void* o, u8 f) {
    UnitHdr* h = YS__AREADATA__GetUnitData(o);
    if (!h) return;
    u8* p = h->data;
    for (s32 i = 0; i < h->n; i++) {
        UnitItem* it = YS__UNIT_GROUP__operator_new(56);
        YS__UNIT_GROUP__UNIT_GROUP(it, o, p);
        new YS::UNIT((u32)o, it, f);
        p = it->f52 + it->def->f12 * 8;
    }
}

void YS__UNIT__EntryScript(u32 v) {
    new YS::UNIT(0, v, 0);
}

void YS__UNIT__ReadRequest(void) {
    for (s32 i = 0; i < ys_unit_count; i++) ys_unit_pool[i].update();
}

void YS__UNIT__ExecTask(void);

// Adds the unit task and activates every unit that is not waiting.
void YS__UNIT__ActivateAll(void) {
    func_00102c18(1, 12000, YS__UNIT__ExecTask);
    for (s32 i = 0; i < ys_unit_count; i++) {
        u32 off = i * 12;
        if (!(*(u32*)(off + (u8*)&ys_unit_pool[0].flags) & 2)) ((YS::UNIT*)(off + (u8*)ys_unit_pool))->activate();
    }
}

// Activates every unit with the given 4 letter key.
void YS__UNIT__Activate(s8* k) {
    u32 key = k[0] | k[1] << 8 | k[2] << 16 | k[3] << 24;
    for (s32 i = 0; i < ys_unit_count; i++)
        if (ys_unit_pool[i].key == key) ys_unit_pool[i].activate();
}

// Runs the unit task for each battle object that exists: copies its position and draws
// it.
void YS__UNIT__ExecTask(void) {
    u8* n = 0;
    while ((n = YS__BTLOBJ__Each(n)) != 0) {
        ((YsBtlObj*)n)->field_aa8 |= 0x10000;
    }
    if (YS__OBJ__is_exist(ys_unit_player) && !(((YsObj*)ys_unit_player)->flags_7f8 & 4)) {
        UnitQ q;
        UnitQ* v = YS__OBJ__get_pos(ys_unit_player);
        s32 i;
        if (&q != v) UNIT_QCOPY(&q, v);
        if (((YsObj*)ys_unit_player)->flags_588 & 0x80) {
            ((U182780Player*)ys_unit_player)->field_b4c = -1;
        }
        for (i = 0; i < ys_unit_count; i++) {
            ys_unit_pool[i].draw(&q);
        }
    }
    n = 0;
    while ((n = YS__BTLOBJ__Each(n)) != 0) {
        if (((YsBtlObj*)n)->field_aa8 & 0x10000) {
            ((YsBtlObj*)n)->field_aa8 = -1;
        }
    }
}

// Deletes every unit, newest first.
void YS__UNIT__DeleteAll(void) asm("_Z19YS__UNIT__DeleteAllv");
void YS__UNIT__DeleteAll(void) {
    for (s32 i = ys_unit_count - 1; i >= 0; i--) delete &ys_unit_pool[i];
}

void YS__UNIT__ClearPlayer(void) { ys_unit_player = 0; }
void func_00182e00(void) {}

u32 YS__UNIT__GetPath(u32 a0) {
    for (s32 i = 0; i < ys_unit_count; i++) {
        u32 r = YS__UNIT_GROUP__get_path(ys_unit_pool[i].obj, a0);
        if (r) return r;
    }
    return 0;
}

// Finds a path by id in any unit group.
u32 YS__UNIT__GetPathByID(u32 x) {
    s32 i;
    for (i = 0; i < ys_unit_count; i++) {
        u32 r = YS__UNIT_GROUP__get_path_by_id(ys_unit_pool[i].obj, x);
        if (r) return r;
    }
    return 0;
}

void YS__UNIT__SetPlayer(u8* p) { ys_unit_player = p; }

void YS__UNIT__InitMinigame(void) {
    for (s32 i = 0; i < ys_unit_count; i++) YS__UNIT_GROUP__init_minigame(ys_unit_pool[i].obj);
}

}
