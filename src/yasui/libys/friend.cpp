/*
 * System overview: party friends (Donald, Goofy and the guest allies of each world).
 * What it does in the game: spawning the two allies next to Sora, their per-frame battle AI hooks,
 * auto-heal, being stunned and recovering, Limit and summon checks, and leaving the party.
 * Main class: YS::FRIEND, derived from YS::PARTY (party.cpp). Two friend slots exist
 * (FRIEND::Get/GetByPart/GetEntryId pick one).
 * Key functions: FRIEND (ctor), Init, Appear/AppearNearPlayer, AutoHeal, exec_stun/stun_recov,
 * can_limit, can_sacrifice/can_summon_sacrifice (used by Limits and summons), GetMenuEntryId
 * (the ally's command menu entry), _OVR_exec_damage/_OVR__dead/_OVR_force_destroy.
 * Globals: .bss at 0x1c60520, the FRIEND vtable at 0x34ebc8 and the follow angle (20 degrees)
 * set by the static initialiser.
 * Connections: the friend AI itself lives in naka's kn::Friend (0x10b978-0x11b3f8) and the kn trap
 * functions (trapfunctions.cpp); YS::SACRIFICE and YS::SUMMON for Limits and summons,
 * YS::CHANGEIN for party swaps, dk::GAUGE for the ally HP gauges.
 */
#include "../../common/types.h"
#include "friend_obj.h"

// YS::FRIEND vtable slots called from this file, by byte offset.
struct YsFriendVt {
    u8 pad_0x0[0x28];
    u32 slot_28;  // 0x28 called by force_destroy
    u8 pad_0x2c[0x28];
    u32 slot_54;  // 0x54 called with (9, 0) by exec_damage
};
YS_FRIEND_CHECK(YsFriendVt, slot_28, 0x28);
YS_FRIEND_CHECK(YsFriendVt, slot_54, 0x54);

// YS::FRIEND (0x17d968-0x17e858): the party friends (Donald, Goofy, guests): construction, the two
// friend slots, the per-frame AI hooks of the FRIEND vtable (retail data at 0x34ebc8) and the file's
// static initialiser (the follow angle, 20 degrees). Incl. the never-written vtable entries 0x17dc38 and
// 0x17df40. Each function keeps the declarations of the source it was matched in (namespace fN); every
// symbol is bound by asm label.

namespace YS {
struct OBJ;
}  // namespace YS

static inline f32 Radians(f32 deg) { return deg * 0.0174532925f; }

// ---- .bss (0x1c60520)
static f32 s_followAngle asm("D_01c60520") = Radians(20.0f);
static u32 s_friend[2] asm("friend_table");

// 0017d968 (src/anon/batch_w98.cpp)
namespace f0 {
extern u32 friend_table[2] asm("friend_table");
extern f32 D_01c60520 asm("D_01c60520");
extern u32 ys_friend_vtable[] asm("ys_friend_vtable");
void YS__PARTY__ctor_b(u8*, u32, s32, u32) asm("YS__PARTY__ctor_b");
u8* func_0016a070(u8*) asm("func_0016a070");
u8* func_001a1540(u8*) asm("func_001a1540");
u8* func_0016f6a0(u32, s32) asm("func_0016f6a0");
void YS__PARTY__set_weapon(u8*, u8*, s32) asm("YS__PARTY__set_weapon");

// Constructor: registers in the 2-slot table and attaches child parts.
void YS__FRIEND__ctor_base(u8* p, u32 a, u32 b) {
    s32 i = 0;
    YS__PARTY__ctor_b(p, a, 1, b);
    YS_FRIEND(p)->field_b38 = 0;
    YS_FRIEND(p)->stun_timer = 0;
    YS_FRIEND(p)->pax = 0;
    YS_FRIEND(p)->vt = (u32)ys_friend_vtable;
    YS_FRIEND(p)->field_b4c = 0;
    for (; i < 2; i++) {
        if (!friend_table[i]) break;
    }
    YS_FRIEND(p)->slot = i;
    friend_table[i] = (u32)p;
    YS_FRIEND(p)->flags_588 |= 0x4000;
    u8* sheet = func_001a1540(func_0016a070(p));
    YS_FRIEND(p)->sheet_p = sheet;
    if (sheet) ((YsSheet*)sheet)->owner = p;
    f32 w = D_01c60520;
    YS_FRIEND(p)->follow_angle = (w + w) * i - w;
    for (i = 0; i < 2; i++) {
        u8* weapon = func_0016f6a0(a, i);
        if (weapon) YS__PARTY__set_weapon(p, weapon, i);
    }
    YS_FRIEND(p)->flags_768 |= 0x10;
}
}  // namespace f0

// 0017da90 (src/anon/batch_w99.cpp)
namespace f1 {
extern u8 ys_friend_vtable[] asm("ys_friend_vtable");
extern u32 friend_table[] asm("friend_table");
extern f32 D_01c60520 asm("D_01c60520");
void YS__PARTY__ctor_b(u8*, u32, s32, u32) asm("YS__PARTY__ctor_b");
u32 func_0016a070(u8*) asm("func_0016a070");
u8* func_001a1540(u32) asm("func_001a1540");
u32 func_0016f6a0(u32, s32) asm("func_0016f6a0");
void YS__PARTY__set_weapon(u8*, u32, s32) asm("YS__PARTY__set_weapon");

// Constructor for a friend (party AI ally) object: builds the party base, then
// initialises stun timer, effect, follow angle and the weapon.
void YS__FRIEND__FRIEND(u8* p, u32 a, u32 b)
{
    s32 i = 0;
    YS__PARTY__ctor_b(p, a, 1, b);
    YS_FRIEND(p)->field_b38 = 0;
    YS_FRIEND(p)->stun_timer = 0;
    YS_FRIEND(p)->pax = 0;
    YS_FRIEND(p)->vt = (u32)ys_friend_vtable;
    YS_FRIEND(p)->field_b4c = 0;
    for (; i < 2; i++) {
        if (!friend_table[i]) break;
    }
    YS_FRIEND(p)->slot = i;
    friend_table[i] = (u32)p;
    YS_FRIEND(p)->flags_588 |= 0x4000;
    u8* sheet = func_001a1540(func_0016a070(p));
    YS_FRIEND(p)->sheet_p = sheet;
    if (sheet) ((YsSheet*)sheet)->owner = p;
    f32 c = D_01c60520;
    YS_FRIEND(p)->follow_angle = (c + c) * (f32)i - c;
    for (i = 0; i < 2; i++) {
        u32 weapon = func_0016f6a0(a, i);
        if (weapon) YS__PARTY__set_weapon(p, weapon, i);
    }
    YS_FRIEND(p)->flags_768 |= 0x10;
}
}  // namespace f1

// 0017dbb8 (src/anon/batch_w28.cpp)
namespace f2 {
void dk__GAUGE__create(s32, void*) asm("dk__GAUGE__create");
void func_001758b0(void*) asm("func_001758b0");
void func_00102c18(u32, u32, void (*)(void)) asm("func_00102c18");

// Ally override init: unless flagged, creates its HP gauge (first two slots) and runs the ally init.
void YS__FRIEND___OVR_initialize(u8* p) {
    if (!(YS_FRIEND(p)->flags_588 & 0x400000)) {
        s32 slot = YS_FRIEND(p)->slot;
        if (slot < 2) dk__GAUGE__create(slot + 1, p);
    }
    func_001758b0(p);
}
}  // namespace f2

// 0017dc08 (src/anon/tiny_auto80_fptr4.cpp)
namespace f3 {
u32 YS__BTLOBJ___OVR__destroy(u32, u32, u32, u32) asm("YS__BTLOBJ___OVR__destroy");
extern u8 friend_table asm("friend_table");

// Ally destroy: clears its slot in the ally table and runs the base destroy.
u32 YS__FRIEND___OVR__destroy(u32 self, u32 a1, u32 a2, u32 a3) {
    u32 r4 = self, r5 = a1, r6 = a2, r7 = a3, slot_entry, table;
    table = (u32)&friend_table;
    slot_entry = YS_FRIEND(r4)->slot;
    slot_entry = (u32)(slot_entry << 2);
    slot_entry = (u32)(slot_entry + table);
    *(u32*)((u32)slot_entry + (s32)(0)) = 0u;
    return YS__BTLOBJ___OVR__destroy(r4, r5, r6, r7);
}
}  // namespace f3

// 0017dc38: virtual (FRIEND vtable): release the friend's slot, effects and target (never written before)
namespace f_dc38 {
void gauge_global_clear_obj(s32) asm("gauge_global_clear_obj");
void func_0017de70(u8*) asm("func_0017de70");
void func_001dc818(void*) asm("func_001dc818");
void YS__PARTY___OVR_leave_req(u8*) asm("YS__PARTY___OVR_leave_req");

// Ally leaves: clears its HUD gauge, ends its effect and makes the leave request.
void func_0017dc38(u8* o) asm("func_0017dc38");
void func_0017dc38(u8* o) {
    gauge_global_clear_obj(YS_FRIEND(o)->slot + 1);
    if (YS_FRIEND(o)->flags_7f8 & 4) func_0017de70(o);
    void* pax = (void*)YS_FRIEND(o)->pax;
    if (pax) {
        func_001dc818(pax);
        YS_FRIEND(o)->pax = 0;
    }
    YS__PARTY___OVR_leave_req(o);
}
}  // namespace f_dc38

// 0017dc98 (src/anon/batch_w2.cpp)
namespace f4 {
void YS__FRIEND__exec_stun(void*) asm("YS__FRIEND__exec_stun");
void func_00175af8(void*) asm("func_00175af8");
typedef void (*VFn3)(void*, u32, u32);
typedef void (*VFn1)(void*);
struct OBJ;

// YS::OBJ::VTABLE<YS::FRIEND>::pre_exec(YS::OBJ*): common pre-step + PARTY pre_exec.
void friend_pre_exec(YS::OBJ* o) asm("_ZN2YS3OBJ6VTABLEINS_6FRIENDEE8pre_execEPS0_");
void friend_pre_exec(YS::OBJ* o) {
    YS__FRIEND__exec_stun(o);
    func_00175af8(o);  // YS::PARTY::_OVR_pre_exec
}
}  // namespace f4

// 0017dcc0 (src/anon/batch_w287.cpp)
namespace f5 {
struct Ent253 { s16 a; s16 id; s32 pad[2]; s32* val; };
extern u8 shop_start_pending asm("shop_start_pending");
void func_00197c90(void) asm("func_00197c90");
Ent253* campmenu_find_entry(u32) asm("campmenu_find_entry");
s32 func_00103550(void) asm("func_00103550");
s32 func_00103b38(void) asm("func_00103b38");
u8 MENU__isPauseMenu(s32) asm("MENU__isPauseMenu");
s32 MENU__getReserveType(void) asm("MENU__getReserveType");
void menu_set_request_id(s32) asm("menu_set_request_id");
s32 campmenu_id_in_table(u32) asm("campmenu_id_in_table");
void func_00253538(s32) asm("func_00253538");
void MENU__startPauseTask(void) asm("MENU__startPauseTask");
struct V287 {
    f32 x, y, z, w;
    V287() {}
    V287(const V287& o) { asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory"); }
    V287& operator=(const V287& o) {
        if (this != &o) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct R287 { f32 x, y, z; s32 w; V287 b; R287() { w = 0; } };
void YS__COLLISION__set(R287*, u8*, s32) asm("YS__COLLISION__set");
extern YsFriendCfg* ys_pref_player asm("ys_pref_player");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
s32 func_001917b0(void) asm("func_001917b0");
void func_0017de70(u8*) asm("func_0017de70");
s32 YS__OBJ__can_control(u8*) asm("YS__OBJ__can_control");  // vtable_call_slot64_flags
s32 YS__OBJ__is_jump(u8*) asm("YS__OBJ__is_jump");  // obj_is_enabled
s32 func_001a3a78(void) asm("func_001a3a78");
s32 ryj__PAX__start(s32, s32, s32, s32, s32, s32) asm("ryj__PAX__start");  // scan_list_by_half
void func_0017f540(u8*, s32, f32, f32) asm("func_0017f540");
s32 YS__OBJ__search_collision(u8*, s32, s32) asm("YS__OBJ__search_collision");
V287* func_001dc5f8(s32) asm("func_001dc5f8");
void func_001dc818(s32) asm("func_001dc818");
static inline bool l287_idle(u8* o) asm("l287_idle");
static inline bool l287_flag(u8* o) { return (YS_FRIEND(o)->ctl_friend->flags_8 & 2) || (YS_FRIEND(o)->flags_160 & 0x40); }
static inline bool l287_idle(u8* o) {
    bool b = false;
    if (YS__OBJ__is_jump(o) || l287_flag(o)) b = true;
    return !b;
}

// Per-frame stun handling for a friend: while the stun timer runs it plays the
// stun motion and effect, then restores control.
void YS__FRIEND__exec_stun(u8* o) {
    R287 res;
    if (YS_FRIEND(o)->flags_7f8 & 4) {
        f32 dt = dk_vsync_func_frame_time;
        if (!func_001917b0()) dt *= ys_pref_player->field_5c;
        YS_FRIEND(o)->stun_timer -= dt;
        if (YS_FRIEND(o)->stun_timer <= 0.0f) func_0017de70(o);
    }
    if ((YS_FRIEND(o)->flags_7f8 & 4) && YS__OBJ__can_control(o)) {  // vtable_call_slot64_flags
        if (l287_idle(o)) {
            if (YS_FRIEND(o)->pax == 0) YS_FRIEND(o)->pax = ryj__PAX__start(func_001a3a78(), 14, 1, 1, 0, 0);  // scan_list_by_half
            func_0017f540((u8*)&YS_FRIEND(o)->motion, 54, 0.0f, 0.0f);
            goto out;
        }
    }
    if (YS_FRIEND(o)->motion_id != 54 && YS_FRIEND(o)->pax) {
        func_001dc818(YS_FRIEND(o)->pax);
        YS_FRIEND(o)->pax = 0;
    }
out:
    if (YS_FRIEND(o)->pax) {
        YS__COLLISION__set(&res, o, YS__OBJ__search_collision(o, 16, -1));
        *func_001dc5f8(YS_FRIEND(o)->pax) = res.b;
    }
}
}  // namespace f5

// 0017de70 (src/anon/batch_w33.cpp)
namespace f6 {
extern YsFriendCfg* ys_pref_player asm("ys_pref_player");
struct Val17d { s32 a; s32 b; };
struct Obj17d { void** vt; u8 pad[1160]; Val17d* v; };

s32 func_0017de70(Obj17d* o) {
    return ((s32 (*)(Obj17d*, s32, s32, s32))o->vt[30])(o, (s32)((f32)o->v->b * ys_pref_player->field_58), 0, 0);
}
}  // namespace f6

// 0017dec0 (src/anon/batch_w5.cpp)
namespace f7 {
typedef void (*VFn)(void*);
void func_00102c18(u32, u32, void (*)(void)) asm("func_00102c18");
extern "C" void func_001c9770(void) asm("func_001c9770");
extern u32 friend_table[2] asm("friend_table");
class FRIEND { public: static void Init() asm("_ZN2YS6FRIEND4InitEv"); };

// Clears both ally slots and resets the ally state.
void FRIEND::Init() {
    friend_table[0] = 0;
    friend_table[1] = 0;
    func_001c9770();
}
}  // namespace f7

// 0017dee8 (src/anon/auto80_199_queue.cpp)
// shared by the functions below (was copied into each namespace)
struct VObj;
struct Obj;
struct Arg;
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

namespace f8 {
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
u32 YS__MOTION__start_2(...) asm("YS__MOTION__start_2");
u32 func_0017f5e0(...) asm("func_0017f5e0");
typedef u32 (*Fn001c9110)(u32);
typedef u32 (*VirtFn)(Obj*, Arg*);
typedef u32 (*Func_001db610_cb)(u32, u32);
typedef u32 (*Method1)(u32);

// Ally attack: starts attack motion 151 and the motion's following move.
u32 YS__FRIEND__attack_(u32 self) {
    u32 motion = self + 320;
    f32 zero = 0.0f;

    ((u32(*)(u32, u32, f32, f32))YS__MOTION__start_2)(motion, 151, zero, zero);
    return ((u32(*)(u32, u32, u32, f32, f32))func_0017f5e0)(motion, 0, 0, zero, zero);
}
}  // namespace f8

// 0017df40: virtual (FRIEND vtable) forwarding to 0x17dee8 (never written before)
namespace f_df40 {
void YS__FRIEND__attack_(u8*) asm("YS__FRIEND__attack_");

void func_0017df40(u8* o) asm("func_0017df40");
void func_0017df40(u8* o) {
    YS__FRIEND__attack_(o);
}
}  // namespace f_df40

// 0017df58 YS::FRIEND::Get (src/yasui/libys/friend.cpp)
// (a plain function bound to the method's symbol: a method named Get makes the build registry give
// YS::PARTY::Get (0x176b20) to this file)
namespace f_df58 {
extern u32 friend_table asm("friend_table");

u32 FRIEND_Get(s32 index) asm("_ZN2YS6FRIEND3GetEi");
u32 FRIEND_Get(s32 index) { return *(u32*)((u32)&friend_table + ((u32)index << 2)); }
}  // namespace f_df58

// 0017df70 (src/anon/auto80_199_queue.cpp)
namespace f10 {
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
u32 func_001a8bd0(...) asm("func_001a8bd0");
u32 get_bits5_at(...) asm("get_bits5_at");
u32 sysdata_get_u16_entry(u32) asm("sysdata_get_u16_entry");
u32 func_0017df70(u32 a0) asm("func_0017df70");
typedef u32 (*Fn001c9110)(u32);
typedef u32 (*VirtFn)(Obj*, Arg*);
typedef u32 (*Func_001db610_cb)(u32, u32);
typedef u32 (*Method1)(u32);

// Returns the object of party slot `index`, or 0 when the slot is the empty id 18.
u32 func_0017df70(u32 index) {
    u32 index_copy = index;

    u32 entry_id = func_001a8bd0((u32)-1);
    entry_id = get_bits5_at(entry_id, index_copy);  // get_bits5_at

    u32 entry_check = entry_id;
    u32 out = 0;
    if (entry_check != 18) {
        return sysdata_get_u16_entry(entry_id);
    }

    return out;
}
}  // namespace f10

// 0017dfc8 (src/anon/batch_w47.cpp)
namespace f11 {
s32 func_0017df70(void) asm("func_0017df70");
u8* func_0016e920(s32) asm("func_0016e920");
u32 YS__OBJENTRY__GetCacheBuffStatus(s32, u8*) asm("YS__OBJENTRY__GetCacheBuffStatus");

// Returns the menu entry id of the ally; for a part-8 entry whose files have not finished loading
// it returns 2077 instead.
s32 YS__FRIEND__GetMenuEntryId(void) {
    s32 entry_id = func_0017df70();
    if (entry_id) {
        u8* entry = func_0016e920(entry_id);
        if (((YsFriendEntry*)entry)->part == 8) {
            if (YS__OBJENTRY__GetCacheBuffStatus(entry_id, entry) < 2) entry_id = 2077;
        }
    }
    return entry_id;
}
}  // namespace f11

// 0017e030 (src/anon/auto80_199_queue.cpp)
namespace f12 {
typedef void (*Fn0)(void);
typedef void (*Fn2)(u32, u32);
u32 count_div4_compare(u32) asm("count_div4_compare");
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
typedef void (*VCall4)(Obj*, u32);
void YS__PARTY___OVR_exec_damage(u32, u32) asm("YS__PARTY___OVR_exec_damage");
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

// Ally damage handler: runs the party damage code, and if this hit made the ally's HP
// drop into the low range, sends message 9 to the ally through its vtable.
void YS__FRIEND___OVR_exec_damage(u32 obj, u32 damage) {
    u32 self = obj;
    u32 damage_copy = damage;

    u32 was_flagged = count_div4_compare((u32)YS_FRIEND(obj)->sheet);  // count_div4_compare
    YS__PARTY___OVR_exec_damage(self, damage_copy);

    if (was_flagged == 0) {
        u32 now_flagged = count_div4_compare((u32)YS_FRIEND(self)->sheet);  // count_div4_compare
        if (now_flagged != 0) {
            YsFriendVt* vtable = (YsFriendVt*)YS_FRIEND(self)->vt;
            u32 fn = vtable->slot_54;
            ((void(*)(u32, u32, u32))fn)(self, 9, 0);
        }
    }
}
}  // namespace f12

// 0017e0b0 (src/anon/auto80_199_queue.cpp)
namespace f13 {
typedef void (*Fn0)(void);
typedef void (*Fn2)(u32, u32);
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
typedef void (*VCall4)(Obj*, u32);
u32 func_00177860(...) asm("func_00177860");
u32 YS__CHANGEIN__CanExec() asm("YS__CHANGEIN__CanExec");
u32 YS__FRIEND__can_sacrifice(u32) asm("YS__FRIEND__can_sacrifice");
void YS__CHANGEIN__Start(u32) asm("YS__CHANGEIN__Start");
void YS__PARTY___OVR__dead(u32) asm("YS__PARTY___OVR__dead");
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

// Called when a friend is knocked out: if possible it swaps in another party
// member or uses a sacrifice item, otherwise runs the normal dead handling and
// sets the stun timer.
void func_0017e0b0(u32 obj) {
    u32 self = obj;

    u32 info = func_00177860(obj);
    u32 info_flags = ((YsFriendInfo*)info)->flags_10;
    info_flags &= 0x4;
    if (info_flags != 0) {
        if (YS__CHANGEIN__CanExec() != 0) {
            if (YS__FRIEND__can_sacrifice(self) != 0) {
                YS__CHANGEIN__Start(self);
            }
        }
    }

    YS__PARTY___OVR__dead(self);

    YsFriendRec* friend_rec = (YsFriendRec*)YS_FRIEND(self)->param_friend;
    info = func_00177860(self);

    f32 stun_time = friend_rec->stun_time;
    f32 stun_scale = ((YsFriendInfo*)info)->field_5c;
    stun_time = stun_time * stun_scale;
    YS_FRIEND(self)->stun_timer = stun_time;
}
}  // namespace f13

// 0017e138 (src/anon/batch_w90.cpp)
namespace f14 {
typedef s32 (*VFn)(void*);
void YS__MOTION__start_2(void*, s32, f32, f32) asm("YS__MOTION__start_2");
void func_0017f5e0(void*, s32, s32, f32, f32) asm("func_0017f5e0");
YsFriendInfo* func_00177860(void*) asm("func_00177860");
extern YsFriendCfg* ys_pref_player asm("ys_pref_player");

// Party member recovers from stun: plays the recovery motion and returns the recovery
// time scaled by its settings.
s32 YS__FRIEND__stun_recov(u8* self, s32 n)
{
    YS_FRIEND(self)->flags_7f8 &= ~4;
    YsMotion* m = &YS_FRIEND(self)->motion_obj;
    if (m->cur == 54) {
        YS__MOTION__start_2(m, 55, 8.0f, 0.0f);
        func_0017f5e0(m, 0, 0, 0.0f, 0.0f);
    }
    YsFriendInfo* p = func_00177860(self);
    f32 k = 1.0f;
    if (!(p->flags_10 & 8)) k = ys_pref_player->field_54;
    return (s32)((f32)n * k);
}
}  // namespace f14

// 0017e210 (src/anon/auto80_199_queue.cpp)
namespace f15 {
typedef void (*Fn0)(void);
typedef void (*Fn2)(u32, u32);
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
typedef void (*VCall4)(Obj*, u32);
void YS__WEAPON__force_destroy(u32) asm("YS__WEAPON__force_destroy");
void YS__OBJ__destroy(u32) asm("YS__OBJ__destroy");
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
typedef s32 (*Cb_0028d730)(u32);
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

// View of YsFriendObj from 0xaf0: weapon[i] is at +8 from (0xaf0 + 4 * i).
struct YsFriendWeaponSlot { u8 pad_0x0[8]; u32 weapon; };
// Override that destroys a friend at once: removes its weapon and then the object.
void YS__FRIEND___OVR_force_destroy(u32 self) {
    u32 weapon_slot = self + 2800;
    s32 slots_left = 1;
    u32 self_copy = self;

    do {
        u32 weapon = ((YsFriendWeaponSlot*)weapon_slot)->weapon;
        if (weapon != 0) {
            YS__WEAPON__force_destroy(weapon);
            ((YsFriendWeaponSlot*)weapon_slot)->weapon = 0;
        }
        slots_left -= 1;
        weapon_slot += 4;
    } while (slots_left >= 0);

    YsFriendVt* vtable = (YsFriendVt*)YS_FRIEND(self_copy)->vt;
    u32 fn = vtable->slot_28;
    ((void(*)(u32))fn)(self_copy);

    YS__OBJ__destroy(self_copy);
}
}  // namespace f15

// 0017e280 (src/anon/batch_w61.cpp)
namespace f16 {
s32 YS__OBJ__is_exist(void*) asm("YS__OBJ__is_exist");
s32 YS__OBJ__is_stop(void*) asm("YS__OBJ__is_stop");
u8* YS__OBJ__Each(u8*) asm("YS__OBJ__Each");

// Returns whether an ally may leave: it exists, flag 0x4000 is clear, it is not stopped, and no
// object without flag 0x40 has it as its parent.
s32 YS__FRIEND__can_sacrifice_leave(u8* self) {
    if (!YS__OBJ__is_exist(self) || (YS_FRIEND(self)->flags_160 & 0x4000) || YS__OBJ__is_stop(self)) return 0;
    u8* other = 0;
    while ((other = YS__OBJ__Each(other))) {
        if (!(YS_FRIEND(other)->flags_588 & 0x40) && YS_FRIEND(other)->parent == self) return 0;
    }
    return 1;
}
}  // namespace f16

// 0017e310 (src/anon/tiny_auto80_queue.cpp)
namespace f17 {
typedef u32  (*Fn_002cf1b8)(u32, u32);
extern "C" u32 YS__FRIEND__can_sacrifice_leave(...) asm("YS__FRIEND__can_sacrifice_leave");

// Returns 1 if this ally may leave for a Drive or Summon and is not already dead.
u32 func_0017e310(u32 obj) {
    u32 self = obj;
    u32 can_leave = 0u;
    if (YS__FRIEND__can_sacrifice_leave(obj) != 0u) {
        u32 flags = YS_FRIEND(self)->flags_7f8;
        flags = (u32)(flags & 4u);
        can_leave = (u32)(flags < 1u);
    }
    return can_leave;
}
}  // namespace f17

// 0017e358 (src/anon/batch_w36.cpp)
namespace f18 {
s32 func_0017e310(u32) asm("func_0017e310");
u32 func_001a8bd0(s32) asm("func_001a8bd0");
u32 func_0016a070(u32) asm("func_0016a070");
s32 func_001a90a8(u32, u32) asm("func_001a90a8");

// Probably returns whether an ally may be sent off: func_0017e310(obj) must be set and
// func_001a90a8 must return 0 for the current progress and the ally's id.
s32 YS__FRIEND__can_sacrifice(u32 obj) {
    s32 result = 0;
    if (func_0017e310(obj)) {
        u32 progress = func_001a8bd0(-1);
        result = func_001a90a8(progress, func_0016a070(obj)) == 0;
    }
    return result;
}
}  // namespace f18

// 0017e3b8 (src/anon/auto80_199_queue.cpp)
namespace f19 {
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
u32 func_001a8bd0(...) asm("func_001a8bd0");
u32 func_0016a070(...) asm("func_0016a070");
u32 func_001a90a8(u32, u32) asm("func_001a90a8");
u32 YS__FRIEND__can_sacrifice_leave(u32) asm("YS__FRIEND__can_sacrifice_leave");
typedef u32 (*Fn001c9110)(u32);
typedef u32 (*VirtFn)(Obj*, Arg*);
typedef u32 (*Func_001db610_cb)(u32, u32);
typedef u32 (*Method1)(u32);

// Returns 1 when a party member can leave the party for a sacrifice (probably when its
// slot count is below 1), else 0.
u32 func_0017e3b8(u32 obj) {
    u32 self = obj;
    u32 result = 0;

    if (YS__FRIEND__can_sacrifice_leave(self) != 0) {
        u32 value = func_001a8bd0((u32)-1);
        result = value;
        value = func_0016a070(self);
        value = func_001a90a8(result, value);
        result = (u32)(value < 1);
    }

    return result;
}
}  // namespace f19

// 0017e418 (src/anon/batch_w82.cpp)
namespace f20 {
extern u8 save_data[] asm("save_data");
void YS__SACRIFICE__StartPart(u16, f32) asm("YS__SACRIFICE__StartPart");
u32 YS__SUMMON__Appear(u32, f32) asm("YS__SUMMON__Appear");
s32 YS__SACRIFICE__CheckForm(u8, u16) asm("YS__SACRIFICE__CheckForm");  // state_pair_check
void* func_001050d8(u32) asm("func_001050d8");
void kn__Friend__Friend(void*, u8*, u32, f32) asm("kn__Friend__Friend");

// Makes an ally appear: during a summon starts the ally's sacrifice and returns
// YS__SUMMON__Appear; if the current form takes the ally's place, starts the sacrifice and returns
// 0; otherwise creates and returns the ally object.
u32 YS__FRIEND__Appear(u8* entry, u32 entry_id, f32 f)
{
    void* friend_obj;
    if (save_data[13605]) {
        YS__SACRIFICE__StartPart(((YsFriendEntry*)entry)->part, 15.0f);
        return YS__SUMMON__Appear(entry_id, f);
    }
    if (YS__SACRIFICE__CheckForm(save_data[13604], ((YsFriendEntry*)entry)->part)) {  // state_pair_check
        YS__SACRIFICE__StartPart(((YsFriendEntry*)entry)->part, 15.0f);
        return 0;
    }
    friend_obj = func_001050d8(3328);
    kn__Friend__Friend(friend_obj, entry, entry_id, f);
    return (u32)friend_obj;
}
}  // namespace f20

// 0017e4f8 (src/anon/batch_w1893_g.cpp)
namespace f21 {
struct V1893 {
    f32 x, y, z, w;
    V1893() {}
    V1893(const V1893& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    V1893& operator=(const V1893& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    V1893 operator-(const V1893& b) const {
        V1893 r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
} __attribute__((aligned(16)));
extern u32 ys_player asm("ys_player");
s32 func_0016e920(void) asm("func_0016e920");
V1893* YS__OBJ__get_pos(u32) asm("YS__OBJ__get_pos");
s32 func_001a75d8(V1893*, V1893*, s32) asm("func_001a75d8");
V1893 func_001a7888(V1893*, s32, f32, f32) asm("func_001a7888");
s32 func_001050d8(s32) asm("func_001050d8");
f32 func_002f8ad0(f32, f32) asm("func_002f8ad0");
void kn__Friend__Friend(f32, s32, s32, V1893*) asm("kn__Friend__Friend");

// Spawns a friend near the player: finds a free spot at offset `x`/`y` and
// height `h` around target `t` and creates the friend object there. Returns
// nonzero on success.
s32 YS__FRIEND__AppearNearPlayer(void* a, V1893* t, f32 h, f32 x, f32 y) {
    V1893 p;
    V1893 q;
    V1893 r;
    V1893* pq = &q;
    if (a == 0) return 0;
    s32 k = func_0016e920();
    p = *YS__OBJ__get_pos(ys_player);
    p.y -= h;
    if (t != 0) {
        *pq = *t;
        pq->y -= h;
        if (func_001a75d8(&p, pq, 0x10000)) {
            *pq = *t;
            goto done;
        }
    }
    *pq = func_001a7888(&p, 0x10000, x, y);
done:
    r = p - *pq;
    s32 o = func_001050d8(0xd00);
    kn__Friend__Friend(func_002f8ad0(r.x, r.z), o, k, pq);
    return o;
}
}  // namespace f21

// 0017e668 (src/anon/auto80_199_queue.cpp)
namespace f22 {
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
u32 func_0016a070(...) asm("func_0016a070");
u32 func_0017df58(u32) asm("func_0017df58");
typedef u32 (*Fn001c9110)(u32);
typedef u32 (*VirtFn)(Obj*, Arg*);
typedef u32 (*Func_001db610_cb)(u32, u32);
typedef s32 (*Cb_0028d730)(u32);
typedef u32 (*Method1)(u32);

// Returns the friend object (slot 0 or 1) whose entry id is `entry_id`, or 0.
u32 func_0017e668(u32 entry_id) {
    u32 slot = 0;
    u32 wanted_id = entry_id;

    do {
        u32 friend_obj = func_0017df58(slot);
        slot += 1;
        u32 found = friend_obj;

        if (friend_obj != 0) {
            if (func_0016a070(friend_obj) == wanted_id) {
                return found;
            }
        }
    } while ((s32)slot < 2);

    return 0;
}
}  // namespace f22

// 0017e6d8 (src/anon/tiny_auto80_queue.cpp)
namespace f23 {
typedef u32  (*Fn_002cf1b8)(u32, u32);
extern "C" u32 func_0017df58(...) asm("func_0017df58");

// Returns 1 if either party member slot is filled, else 0.
u32 friend_exists_any() {
    u32 slot = 0u;
    u32 found;
    do {
        u32 friend_obj = func_0017df58(slot);
        slot = (u32)((s32)slot + 1);
        if (friend_obj != 0u) {
            found = 1u;
            break;
        }
        found = 0u;
    } while ((s32)slot < 2);
    return found;
}
}  // namespace f23

// 0017e720 (src/anon/batch_w77.cpp)
namespace f24 {
struct VObj;
typedef s32 (*CountFn)(VObj*);
struct VObj { void** vt; };
typedef void (*VFn)(void*);
typedef void (*RelFn)(VObj*, u32);
extern f32 ys_friend_auto_heal_timer asm("ys_friend_auto_heal_timer");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
extern YsFriendCfg* ys_pref_player asm("ys_pref_player");
u32 func_001a8bd0(s32) asm("func_001a8bd0");
u32 func_001a8c10(u32, s32) asm("func_001a8c10");
s32 func_0017e668(u32) asm("func_0017e668");
YsSheet* YS__SHEET__AllocPart(u32, s32) asm("YS__SHEET__AllocPart");  // state_dispatch_0_1_14
void YS__SHEET__add_hp(u8*, s32, s32, s32) asm("YS__SHEET__add_hp");
void YS__SHEET__Free(u8*) asm("YS__SHEET__Free");

// Ally auto heal: every heal interval, gives 1 HP to each party member that has the auto
// heal ability.
void YS__FRIEND__AutoHeal(void)
{
    if ((ys_friend_auto_heal_timer -= dk_vsync_func_frame_time) <= 0.0f) {
        u32 h = func_001a8bd0(-1);
        for (s32 i = 1; i < 4; i++) {
            u32 o = func_001a8c10(h, i);
            if (o && !func_0017e668(o)) {
                YsSheet* q = YS__SHEET__AllocPart(o, -1);  // state_dispatch_0_1_14
                if (q->ability.flags_10 & 0x10) YS__SHEET__add_hp((u8*)q, 1, 0, 0);
                YS__SHEET__Free((u8*)q);
            }
        }
        ys_friend_auto_heal_timer = ys_pref_player->heal_interval;
    }
}
}  // namespace f24
