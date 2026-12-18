/*
 * System overview: using items (Potion, Ether, Elixir and similar) and their effect.
 * What it does in the game: when an item is used from the command menu or by an ally, it looks
 * up the item, spawns its effect on the target, applies the recovery when the effect hits, and
 * cleans up.
 * Main class: YS::ITEM_EFFECT (Init, Cast, use, exec/Exec, hit, end, ClearAll).
 * Connections: YS::ITEM_TABLE (item data), YS__ITEM__Use, YS::PARTY (target by party slot),
 * YS::OBJ (position, existence, collision search), YS::COLLISION, ryj::PAX (the effect),
 * YS__MICKEY__recov_elixir (a special case for Mickey), YS::BATTLE_REPORT (ally recovery
 * count). The item list itself is in itemeffectlist.cpp.
 */
#include "itemeffect.hpp"
#include "itemeffect_obj.h"

// YS::ITEM_EFFECT (0x1ba168-0x1ba7e0). The 128-bit lq/sq copy is hand-written inline asm.

using YS::ITEM_EFFECT;


#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct VEC {
    f32 x, y, z, w;
    VEC() {}
    VEC& operator=(const VEC& o) { if (this != &o) QCOPY(this, &o); return *this; }
} __attribute__((aligned(16)));
struct HIT { u8 pad[12]; s32 n; VEC pos; };
union UD16 { u32 u; f32 f; };
struct B16 { f32 a, y, c; UD16 d; f32 pos[4]; };

extern "C" {
extern f32 dk_vsync_func_frame_time;
u32 func_0016a070(OBJ*);
s32 id_in_range_5_7_131(u32);
u32 func_001a3a78(void);
u32 ryj__PAX__start(u32, u32, u32, u32, u32, u32);
void* YS__OBJ__search_collision(OBJ*, u32, s32);
void YS__COLLISION__set(HIT*, OBJ*, void*);
VEC* func_001dc5f8(u32);
VEC* YS__OBJ__get_pos(OBJ*);
u8* YS__ITEM_TABLE__Get(u32);
u8* func_00176b20(s32);
s32 YS__OBJ__is_exist(void*);
u32 YS__PARTY__GetByPart(u32);
void YS__MICKEY__recov_elixir(OBJ*);
u8* func_00177860(void*);
struct ItemFriendInfo { u8 pad_0x0[0x50]; u16 f_50; };  // record returned by func_00177860 (YsFriendInfo)
s32 YS__ITEM__Use(u32, u32, s32, s32);
void YS__BATTLE_REPORT__IncrementFriendRecov(void);
s32 func_00176e78(OBJ*, u32, u32);
void* func_001050d8(u32);
void func_00105110(void*);
void func_00102c18(s32, s32, void (*)(TASK*));
}

static LIST<ITEM_EFFECT> s_list;


namespace YS {

inline void* ITEM_EFFECT::operator new(u32 n) { return func_001050d8(n); }
inline void ITEM_EFFECT::operator delete(void* p) { func_00105110(p); }

// Item effect constructor: stores item, user and target (no target for some items),
// lasts 30 frames, and joins the effect list.
ITEM_EFFECT::ITEM_EFFECT(OBJ* o, u32 item, u32 tgt) {
    id = item;
    obj = o;
    time = 30.0f;
    kind = func_0016a070(o);
    target = id_in_range_5_7_131(id) ? 0 : tgt;
    s_list.Append(this);
}

ITEM_EFFECT::~ITEM_EFFECT() {
    end();
    s_list.Remove(this);
}

// Uses an item effect: starts its PAX effect at the user's hit collision (or position).
void ITEM_EFFECT::use(void) {
    HIT h;
    h.n = 0;
    u32 m = ryj__PAX__start(func_001a3a78(), 0, 1, 1, 10002, 0);
    void* nd = YS__OBJ__search_collision(obj, 8, -1);
    if (nd) {
        YS__COLLISION__set(&h, obj, nd);
        *func_001dc5f8(m) = h.pos;
    } else {
        *func_001dc5f8(m) = *YS__OBJ__get_pos(obj);
    }
}

// Per-frame update of an item effect: applies the item from the item table to
// its target party member (healing etc.) and ends when done.
s32 ITEM_EFFECT::exec(void) {
    B16 b;
    f32 t = time;
    b.d.u = 0;
    if (30.0f <= t) use();
    time -= dk_vsync_func_frame_time;
    if (time <= 0.0f) {
        YsItemEffectEntry* d = (YsItemEffectEntry*)YS__ITEM_TABLE__Get(id);
        if (target) {
            hit(d->effect, target);
        } else {
            for (s32 i = 0; i < 3; i++) {
                u8* o = func_00176b20(i);
                if (YS__OBJ__is_exist(o) && !(YS_PARTY(o)->flags_588 & 0x400000))
                    hit(d->effect, func_0016a070((OBJ*)o));
            }
        }
        end();
        return 0;
    }
    return 1;
}

// Item hit effect: plays the item's effect on the party member that was hit.
void ITEM_EFFECT::hit(u32 item, u32 tgt) {
    u32 o = YS__PARTY__GetByPart(tgt);
    if (o == 0) return;
    ryj__PAX__start(func_001a3a78(), item, 1, 1, 10002, o);
}

// Item effect end: applies the item (special case for Mickey's Elixir) and logs it in
// the battle report.
void ITEM_EFFECT::end(void) {
    if (!id) return;
    if (kind == 4) { YS__MICKEY__recov_elixir(obj); id = 0; return; }
    s32 pri = 100;
    void* o = (void*)YS__PARTY__GetByPart(kind);
    if (YS__OBJ__is_exist(o)) pri = ((ItemFriendInfo*)func_00177860(o))->f_50 + 100;
    if (YS__ITEM__Use(id, target, kind, pri) && kind == 1) YS__BATTLE_REPORT__IncrementFriendRecov();
    id = 0;
}


// Uses the party member's chosen item if allowed, creating the item effect.
void ITEM_EFFECT::Cast(OBJ* o) {
    u8* p = (u8*)o;
    if (!func_00176e78(o, YS_PARTY(p)->item_b2c, YS_PARTY(p)->field_b2e)) return;
    new ITEM_EFFECT(o, YS_PARTY(p)->item_b2c, YS_PARTY(p)->field_b30);
}

// Runs every active item effect and deletes the ones that have finished.
void ITEM_EFFECT::Exec(TASK*) {
    ITEM_EFFECT* p = s_list.head;
    if (!p) return;
    for (;;) {
        ITEM_EFFECT* next = p->next;
        if (!p->exec()) delete p;
        if (!next) return;
        p = next;
    }
}

void ITEM_EFFECT::Init(void) {
    func_00102c18(1, 19000, Exec);
}

// Deletes every item effect in the list.
void ITEM_EFFECT::ClearAll(void) {
    ITEM_EFFECT* p = s_list.head;
    if (!p) return;
    for (;;) {
        ITEM_EFFECT* next = p->next;
        delete p;
        if (!next) return;
        p = next;
    }
}

}  // namespace YS
