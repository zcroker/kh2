/*
 * System overview: Functions of kn::FriendPersonality.
 * Functions: kn::FriendPersonality::dtor_base, kn::FriendPersonality::deletingDtor,
 *   kn::FriendPersonality::getActionTable, kn::FriendPersonality::getHopParamNum,
 *   kn::FriendPersonality::getActionTblSize, kn::FriendPersonality::FriendPersonality,
 *   kn::FriendPersonality::FriendPersonality_base, kn::FriendPersonality::setObj,
 *   kn::FriendPersonality::getHopParam, kn::FriendPersonality::idle and 7 more.
 * Uses: kn::Friend, YS::OBJ, kn::FriendSaveRam, get_bit3_of_field2940, kn_friend_choose_action,
 *   kn_friend_can_attack_target, kn_friend_check_action_conditions.
 * Struct layouts: src/anon/unit_00113628_structs.hpp.
 */
// Linked unit 0x00113628-0x00113fb0 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "tiny_auto80_solver_structs.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../naka/libkn/friend_personality.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"
#include "../naka/libkn/ability_info.hpp"
#include "unit_00113628_structs.hpp"

// 00113628 (was src/anon/tiny_auto80_solver.cpp)
namespace n00113628 {
void kn__FriendPersonality__FriendPersonality_base(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z45kn__FriendPersonality__FriendPersonality_basejjjjjjjj");
extern u8 kn_friend_personality_vtable asm("kn_friend_personality_vtable");
// Ally personality base constructor: sets the vtable, owner and parameters and clears
// the action table.
/*TARGET 00113628*/
void kn__FriendPersonality__FriendPersonality_base(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z45kn__FriendPersonality__FriendPersonality_basejjjjjjjj");
void kn__FriendPersonality__FriendPersonality_base(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r15;
    r15 = (u32)&kn_friend_personality_vtable;
    ((KnFriendPersonality*)r4)->obj = r5;
    ((KnFriendPersonality*)r4)->param = r6;
    ((KnFriendPersonality*)r4)->vtbl = r15;
    ((KnFriendPersonality*)r4)->action_tbl_size = 0;
    ((KnFriendPersonality*)r4)->action_tbl = 0;
}
}  // namespace n00113628

// 00113648 (was src/anon/tiny_auto80_solver.cpp)
namespace n00113648 {
extern u8 kn_friend_personality_vtable asm("kn_friend_personality_vtable");
// Ally personality constructor: sets the vtable, owner and parameters and clears the
// action table.
/*TARGET 00113648*/
void kn__FriendPersonality__FriendPersonality(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z40kn__FriendPersonality__FriendPersonalityjjjjjjjj");
void kn__FriendPersonality__FriendPersonality(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r15;
    r15 = (u32)&kn_friend_personality_vtable;
    ((KnFriendPersonality*)r4)->obj = r5;
    ((KnFriendPersonality*)r4)->param = r6;
    ((KnFriendPersonality*)r4)->vtbl = r15;
    ((KnFriendPersonality*)r4)->action_tbl_size = 0;
    ((KnFriendPersonality*)r4)->action_tbl = 0;
}
}  // namespace n00113648

// 00113668 (was src/anon/tiny.cpp)
namespace n00113668 {
extern u32 kn_friend_personality_vtable asm("kn_friend_personality_vtable");
/*TARGET 00113668*/
// 0x0010fa58: definition moved into src/anon/unit_0010f338.cpp

void kn__FriendPersonality__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z32kn__FriendPersonality__dtor_basejjjj");
// 0x0010fa58: definition moved into src/anon/unit_0010f338.cpp

void kn__FriendPersonality__dtor_base(u32 friendPersonality, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    ((KnFriendPersonality*)friendPersonality)->vtbl = (u32)&kn_friend_personality_vtable;
}
}  // namespace n00113668

// 00113678 (gap function, not written before)
namespace g00113678 {
extern u32 kn_friend_personality_vtable asm("kn_friend_personality_vtable");
/*TARGET 00113668*/
// 0x0010fa58: definition moved into src/anon/unit_0010f338.cpp

void func_00113678(KnFriendPersonality* a0, u32 a1, u32 a2, u32 a3) asm("func_00113678");
// 0x0010fa58: definition moved into src/anon/unit_0010f338.cpp

void func_00113678(KnFriendPersonality* friendPersonality, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    friendPersonality->vtbl = (u32)&kn_friend_personality_vtable;
}
}  // namespace g00113678

// 00113688 (was src/anon/tiny_wrappers_more80_reloc.cpp)
namespace n00113688 {
u32 func_00105110(u32, u32, u32, u32) asm("_Z13func_00105110jjjj");
extern u8 kn_friend_personality_vtable asm("kn_friend_personality_vtable");
/*TARGET 00113688*/
// 0x00111020: definition moved into src/anon/unit_00110b00.cpp

u32 kn__FriendPersonality__deletingDtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z35kn__FriendPersonality__deletingDtorjjjj");
// 0x00111020: definition moved into src/anon/unit_00110b00.cpp

u32 kn__FriendPersonality__deletingDtor(u32 friendPersonality, u32 a1, u32 a2, u32 a3) {
    ((KnFriendPersonality*)friendPersonality)->vtbl = (u32)&kn_friend_personality_vtable;
    return func_00105110(friendPersonality, a1, a2, a3);
}
}  // namespace n00113688

// 001136a8 (gap function, not written before)
namespace g001136a8 {
void func_001136a8(void) asm("func_001136a8");
void func_001136a8(void) {}
}  // namespace g001136a8

// 001136b0 (was src/naka/libkn/friend_personality.cpp)
namespace kn { // method 001136b0
class Friend;
/*TARGET 001136b0*/
void FriendPersonality::setObj(Friend* v) {
    reinterpret_cast<KnFriendPersonality*>(this)->obj = (u32)v;
}
}  // kn

// 001136b8 (was src/anon/batch_w99.cpp)
namespace n001136b8 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct V10ce {
    f32 x, y, z, w;
    V10ce& operator=(const V10ce& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
static inline V10ce operator-(const V10ce& a, const V10ce& b)
{
    V10ce r;
    asm(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
        : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
struct R1136 { u32 id; u8 pad[124]; };
struct E1136 { u8 pad[12]; u32 id; u32 res; u32 a; u32 b; u32 c; u32 pad2; };
struct D1136 { u8 pad[160]; s32 count; u32 off; };
struct S1136 { u32 pad[2]; u32 data; s32 count; u32 ents; };
u32 func_00114620(u32) asm("func_00114620");
u32 kn__FriendSaveRam__item2index(u32) asm("kn__FriendSaveRam__item2index");
#define DATA ((D1136*)s->data)
#define ENTS ((E1136*)s->ents)
/*TARGET 001136b8*/
// Links each entry to the resource record with the same id and resolves its handles.
void kn__FriendPersonality__linkActionParam(S1136* s) asm("kn__FriendPersonality__linkActionParam");
// Links each entry to the resource record with the same id and resolves its handles.
void kn__FriendPersonality__linkActionParam(S1136* s)
{
    s32 i, j;
    if (!s->data) return;
    R1136* res = (R1136*)(s->data + DATA->off);
    for (i = 0; i < s->count; i++) {
        ENTS[i].res = 0;
        for (j = 0; j < DATA->count; j++) {
            if (ENTS[i].id == res[j].id) {
                ENTS[i].res = (u32)&res[j];
                break;
            }
        }
        if (ENTS[i].a) {
            u32 h = func_00114620(ENTS[i].a);
            ENTS[i].b = h;
        }
        E1136* e = (E1136*)(i * sizeof(E1136) + s->ents);
        if (e->b) e->c = kn__FriendSaveRam__item2index(e->b);
    }
}
}  // namespace n001136b8

// 001137e0 (was src/anon/misc_1.cpp)
namespace n001137e0 {
/*TARGET 001137e0*/
// 00108990: moved to src/anon/unit_001085a8.cpp

s32 kn__FriendPersonality__getActionTblSize(void* self) asm("_Z39kn__FriendPersonality__getActionTblSizePv");
// 00108990: moved to src/anon/unit_001085a8.cpp

s32 kn__FriendPersonality__getActionTblSize(void* self) { return ((KnFriendPersonality*)self)->action_tbl_size; }
}  // namespace n001137e0

// 001137e8 (was src/anon/misc_1.cpp)
namespace n001137e8 {
/*TARGET 001137e8*/
s32 kn__FriendPersonality__getActionTable(void* self) asm("_Z37kn__FriendPersonality__getActionTablePv");
s32 kn__FriendPersonality__getActionTable(void* self) { return ((KnFriendPersonality*)self)->action_tbl; }
}  // namespace n001137e8

// 001137f0 (was src/anon/tiny_auto80_queue.cpp)
namespace n001137f0 {
// Ally personality: returns the number of hop parameters, or 0.
/*TARGET 001137f0*/
u32 kn__FriendPersonality__getHopParamNum(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z37kn__FriendPersonality__getHopParamNumjjjjjjjj");
u32 kn__FriendPersonality__getHopParamNum(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = ((KnFriendPersonality*)r4)->param;
    r2 = 0u;
    if (r15 != 0u) {
        r2 = ((KnFriendPersonalityParam*)r15)->hop_param_num;
    }
    return r2;
}
}  // namespace n001137f0

// 00113808 (was src/anon/batch_w20.cpp)
namespace n00113808 {
/*TARGET 00113808*/
// 00105da8: moved to src/common/shop.cpp

// Returns the i-th 32-byte entry of the table hanging off p->f8, or 0 when out of range.
u8* kn__FriendPersonality__getHopParam(u8* p, s32 i) asm("kn__FriendPersonality__getHopParam");
// 00105da8: moved to src/common/shop.cpp

// Returns the i-th 32-byte entry of the table hanging off p->f8, or 0 when out of range.
u8* kn__FriendPersonality__getHopParam(u8* p, s32 i) {
    u8* h = (u8*)((KnFriendPersonality*)p)->param;
    if (!h) return 0;
    if (i < 0 || i >= ((KnFriendPersonalityParam*)h)->hop_param_num) return 0;
    return h + ((KnFriendPersonalityParam*)h)->hop_param_off + i * 32;
}
}  // namespace n00113808

// 00113848 (was src/anon/batch_wcx2.cpp)
namespace n00113848 {
struct Vec4 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct Rec20 { u32 w[5]; };
u32 kn__Friend__isContinueAction(u32 a0) asm("kn__Friend__isContinueAction");
// test_field2940_bit2
void kn__Friend__setActionTimer(f32 a0, f32 a1, u32 a2) asm("kn__Friend__setActionTimer");
u32 get_bit3_of_field2940(u32 a0) asm("get_bit3_of_field2940");
// get_bit3_of_field2940
f32 kn__Friend__getActionTimer(u32 a0) asm("kn__Friend__getActionTimer");
// get_float_3284
u32 kn_friend_choose_action(u32 a0) asm("kn_friend_choose_action");
u32 kn__Friend__isSameAction(u32 a0, u32 a1) asm("kn__Friend__isSameAction");
u32 kn_friend_can_attack_target(u32 a0) asm("kn_friend_can_attack_target");
u8* kn__Friend__getEnemyVec(u32 a0) asm("kn__Friend__getEnemyVec");
void YS__OBJ__set_wish_dir(u32, Vec4*) asm("YS__OBJ__set_wish_dir");
// obj_set_float1644_from_pair
void YS__OBJ__get_dir(Vec4*, u8*) asm("YS__OBJ__get_dir");
void kn__Friend__setMovement(u32, Vec4*, s32) asm("kn__Friend__setMovement");
// Friend personality idle check: continues or picks an action after the action timer
// runs out, attacking when a target can be hit. Writes the choice to `param_4`; returns
// nonzero if chosen.
/*TARGET 00113848*/
u8 kn__FriendPersonality__idle(u32 param_1, u32 param_2, Rec20* param_3, u32* param_4, u8 param_5) asm("kn__FriendPersonality__idle");
u8 kn__FriendPersonality__idle(u32 param_1, u32 param_2, Rec20* param_3, u32* param_4, u8 param_5) {
    if (param_5 != 0) {
        *param_4 = 0;
        FpFriend* o = (FpFriend*)(((KnFriendPersonality*)param_1)->obj);
        param_3->w[0] = o->target[0];
        param_3->w[1] = o->target[1];
        param_3->w[2] = o->target[2];
        param_3->w[3] = o->target[3];
        param_3->w[4] = o->target[4];
        if (kn__Friend__isContinueAction(((KnFriendPersonality*)param_1)->obj) != 0) {  // test_field2940_bit2
            if (get_bit3_of_field2940(((KnFriendPersonality*)param_1)->obj) != 0) {  // get_bit3_of_field2940
                return 0;
            }
            if (kn__Friend__getActionTimer(((KnFriendPersonality*)param_1)->obj) <= 0.0f) {  // get_float_3284
                return 0;
            }
        } else if (kn__Friend__isSameAction(((KnFriendPersonality*)param_1)->obj, param_2) != 0) {
            return 0;
        }
        return (u8)(kn_friend_choose_action(((KnFriendPersonality*)param_1)->obj) ^ 1);
    }

    if (kn__Friend__isContinueAction(((KnFriendPersonality*)param_1)->obj) == 0) {  // test_field2940_bit2
        u32 obj = ((KnFriendPersonality*)param_1)->param;
        f32 f12 = ((KnFriendPersonalityParam*)obj)->field_70;
        f32 f13 = ((KnFriendPersonalityParam*)obj)->field_74;
        kn__Friend__setActionTimer(f12, f13, ((KnFriendPersonality*)param_1)->obj);
    }
    Vec4 v;
    if (kn_friend_can_attack_target(((KnFriendPersonality*)param_1)->obj) != 0) {
        u8* q = kn__Friend__getEnemyVec(((KnFriendPersonality*)param_1)->obj);
        // 128-bit copy (hand-written lq/sq)
        asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(&v), "r"(q + 32) : "$8", "memory");
        YS__OBJ__set_wish_dir(((KnFriendPersonality*)param_1)->obj, &v);  // obj_set_float1644_from_pair
    }
    YS__OBJ__get_dir(&v, (u8*)((KnFriendPersonality*)param_1)->obj);
    *(u32*)&v.w = 0;
    kn__Friend__setMovement(((KnFriendPersonality*)param_1)->obj, &v, 0);
    return 1;
}
}  // namespace n00113848

// 00113990 (was src/anon/auto80_199_queue.cpp)
namespace n00113990 {
// 0x0010fa68: definition moved into src/anon/unit_0010f338.cpp

void func_00110630(u8* a0) asm("_Z13func_00110630j");
/*TARGET 00113990*/
// 0x001132d8: definition moved into src/anon/unit_001117d8.cpp

u8 func_00113990(u32 param_1, u32 param_2, u32 param_3, u32* param_4, u8 param_5) asm("_Z13func_00113990jjjPjh");
// 0x001132d8: definition moved into src/anon/unit_001117d8.cpp

u8 func_00113990(u32 param_1, u32 param_2, u32 param_3, u32* param_4, u8 param_5) {
    (void)param_2;
    (void)param_3;

    if (param_5 != 0) {
        *param_4 = 0;
        if (kn__Friend__isContinueAction(((KnFriendPersonality*)param_1)->obj) != 0) {  // test_field2940_bit2
            if (get_bit3_of_field2940(((KnFriendPersonality*)param_1)->obj) != 0) {  // get_bit3_of_field2940
                return 0;
            }
            if (kn__Friend__getActionTimer(((KnFriendPersonality*)param_1)->obj) <= 0.0f) {  // get_float_3284
                return 0;
            }
        }
        return (u8)(kn_friend_choose_action(((KnFriendPersonality*)param_1)->obj) ^ 1);
    }

    if (kn__Friend__isContinueAction(((KnFriendPersonality*)param_1)->obj) == 0) {  // test_field2940_bit2
        u32 obj = ((KnFriendPersonality*)param_1)->param;
        f32 f12 = ((KnFriendPersonalityParam*)obj)->field_78;
        f32 f13 = ((KnFriendPersonalityParam*)obj)->field_7c;
        kn__Friend__setActionTimer(f12, f13, ((KnFriendPersonality*)param_1)->obj);
    }
    func_00110630(((KnFriendPersonality*)param_1)->obj);
    return 1;
}
}  // namespace n00113990

// 00113a40 (gap function, not written before)
namespace g00113a40 {
struct St5 { s32 a, b, c, d, e; };
struct Inner { u8 pad[0x300]; u8 sub[0x6f4]; St5 st; };
struct Owner { u32 x0; Inner* in; };
struct Req { u8 pad[0x10]; s32 id; };
u8 kn_friend_check_action_conditions(Inner*, Req*, s32, s32) asm("kn_friend_check_action_conditions");
void func_00110630(Inner*) asm("func_00110630");
void kn__Friend__setCommandAttack(Inner*, s32) asm("kn__Friend__setCommandAttack");
// Party AI: checks (mode set) or starts (mode clear) a requested action; returns 0 when
// there is no request.
u8 func_00113a40(Owner* o, Req* a, St5* st, s32* out, u8 mode) asm("func_00113a40");
u8 func_00113a40(Owner* o, Req* a, St5* st, s32* out, u8 mode) {
    if (!a || !a->id) return 0;
    if (mode) {
        *out = 0;
        *st = o->in->st;
        return kn_friend_check_action_conditions(o->in, a, 1, 1);
    }
    func_00110630(o->in);
    kn__Friend__setCommandAttack(o->in, a->id);
    return 1;
}
}


// 00113af0, 00113d70 (never written before): pick a target for an ability. With mode set they fill the
// target from the owner's lock-on, the party leader and the owner's partner (each only within 0.45 and
// while the target is still empty), then try the ability ids of one table row (row 1 when at least two
// candidates were found) and store the first usable id in *out. With mode clear they apply *out.
namespace g00113af0 {
struct Tgt { u32 w[5]; };
struct Owner { u32 x0; void* in; };
struct Req;
extern "C" const f32 D_0036a57c = 0.0f;
extern u32 D_00345ca8[2][5] asm("D_00345ca8");
extern u32 D_00345cd0[2][4] asm("D_00345cd0");
void* kn__Friend__getEmergencyTarget(void*) asm("kn__Friend__getEmergencyTarget");
void func_00190128(Tgt*) asm("func_00190128");
s32 func_00190140(Tgt*) asm("func_00190140");
void func_00190878(Tgt*, void*, s32) asm("func_00190878");
s32 kn__Friend__checkHpRatio(void*, f32) asm("kn__Friend__checkHpRatio");
s32 kn__Friend__checkMpRatio(void*, f32) asm("kn__Friend__checkMpRatio");
void* func_00111e38(s32) asm("func_00111e38");
void* func_00111e20(void*) asm("func_00111e20");
u8* func_00112570(void*) asm("func_00112570");
s32 kn__FriendSaveRam__item2index(u32) asm("kn__FriendSaveRam__item2index");
s32 kn__Friend__canItemAction(void*, u32) asm("kn__Friend__canItemAction");
void kn__Friend__setCommandItem(void*, s32, u32, s32) asm("kn__Friend__setCommandItem");
static inline bool IsValid(Tgt* s) {
    bool ok = false;
    if (func_00190140(s)) ok = s->w[0] != 0;
    return ok;
}
// Friend personality check for using an HP item (such as a Potion): finds a member in
// need from the HP ratio and checks the item is held and can be used. Writes the target
// to `t`/`out`; returns nonzero if chosen.
u8 func_00113af0(Owner* o, Req* a, Tgt* t, s32* out, u8 mode) asm("func_00113af0");
u8 func_00113af0(Owner* o, Req* a, Tgt* t, s32* out, u8 mode) {
    static const f32 kRange = 0.45f;
    static const s32 kNum = 5;
    if (mode) {
        u32 id = 0;
        s32 n = 0;
        void* lock = kn__Friend__getEmergencyTarget(o->in);
        *out = 0;
        func_00190128(t);
        func_00190878(t, lock, 0);
        if (kn__Friend__checkHpRatio(o->in, kRange)) {
            if (!IsValid(t)) func_00190878(t, o->in, 0);
            n++;
        }
        void* p = func_00111e38(0);
        if (kn__Friend__checkHpRatio(p, kRange)) {
            if (!IsValid(t)) func_00190878(t, p, 0);
            n++;
        }
        p = func_00111e20(o->in);
        if (p && kn__Friend__checkHpRatio(p, kRange)) {
            if (!IsValid(t)) func_00190878(t, p, 0);
            n++;
        }
        if (IsValid(t)) {
            s32 row = n >= 2;
            u8* tab = func_00112570(o->in);
            s32 k = row * 5;
            u32* e = (u32*)D_00345ca8 + k;
            for (s32 i = 0; i < kNum; i++) {
                s32 lv = tab[kn__FriendSaveRam__item2index(e[i]) + 1];
                if (lv < 2 || lock) {
                    if (kn__Friend__canItemAction(o->in, e[i])) {
                        id = e[i];
                        break;
                    }
                }
            }
        }
        *out = id;
        return id != 0;
    }
    u32 w = t->w[0];
    kn__Friend__setCommandItem(o->in, *out, w, 1);
    return 1;
}
// Friend personality check for using an MP item (such as an Ether): finds a member in
// need from the MP ratio and checks the item is held and can be used. Writes the target
// to `t`/`out`; returns nonzero if chosen.
u8 func_00113d70(Owner* o, Req* a, Tgt* t, s32* out, u8 mode) asm("func_00113d70");
u8 func_00113d70(Owner* o, Req* a, Tgt* t, s32* out, u8 mode) {
    static const f32 kRange = 0.45f;
    static const s32 kNum = 4;
    if (mode) {
        f32 range = kRange;
        u32 id = 0;
        s32 n = 0;
        void* lock = kn__Friend__getEmergencyTarget(o->in);
        *out = 0;
        func_00190128(t);
        if (kn__Friend__checkMpRatio(o->in, range)) {
            func_00190878(t, o->in, 0);
            n++;
        }
        void* p = func_00111e38(0);
        if (kn__Friend__checkMpRatio(p, range)) {
            if (!IsValid(t)) func_00190878(t, p, 0);
            n++;
        }
        p = func_00111e20(o->in);
        if (p && kn__Friend__checkMpRatio(p, kRange)) {
            if (!IsValid(t)) func_00190878(t, p, 0);
            n++;
        }
        if (IsValid(t)) {
            s32 row = n >= 2;
            u8* tab = func_00112570(o->in);
            s32 k = row * 4;
            u32* e = (u32*)D_00345cd0 + k;
            for (s32 i = 0; i < kNum; i++) {
                s32 lv = tab[kn__FriendSaveRam__item2index(e[i]) + 1];
                if (lv < 2 || lock) {
                    if (kn__Friend__canItemAction(o->in, e[i])) {
                        id = e[i];
                        break;
                    }
                }
            }
        }
        *out = id;
        return id != 0;
    }
    u32 w = t->w[0];
    kn__Friend__setCommandItem(o->in, *out, w, 1);
    return 1;
}
}  // namespace g00113af0
