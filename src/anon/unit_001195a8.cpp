/*
 * System overview: Stitch's shot effect and the end of his limit (kn::Stitch).
 * What it does in the game: the shot effect picks a target and aims from the camera; when Stitch's
 *   limit ends, the player's scale, camera, shadows and weapons are restored; messages 525 to 527 run
 *   the matching action handler at once.
 * Main functions: kn::Stitch::shotEffect, end_limit, the message handler, the static init of the
 *   two screen marker positions.
 * Globals: kn_stitch_marker_pos0, kn_stitch_marker_pos1.
 * Connections: the other Stitch units and YS::STDOBJ.
 */
// Linked unit 0x00117778-0x00119bf8.
#include "../naka/libkn/stitch.hpp"
#include "../common/types.h"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../yasui/libys/party_obj.h"

// kn::Stitch personality (fields read by kn__Stitch__end_limit).
struct KnStitch {
    u8 pad_0x0[4];
    u32 owner;              // 0x004
    u8 pad_0x8[0x778];
    u8 shadow_shown[3];     // 0x780 player, then the two child objects: shadow was shown before the limit
};
typedef char check_KnStitch_owner[(offsetof(KnStitch, owner) == 0x4) ? 1 : -1];
typedef char check_KnStitch_shadow_shown[(offsetof(KnStitch, shadow_shown) == 0x780) ? 1 : -1];

// 001195a8 (was src/anon/batch_w100.cpp)
namespace n001195a8 {
void* func_0010c778(u32) asm("func_0010c778");
void func_00135aa0(void*) asm("func_00135aa0");
YsPartyObj* func_00111e38(u32) asm("func_00111e38");
void YS__OBJ__detach_camera(YsObj*) asm("YS__OBJ__detach_camera");
void YS__OBJ__show_shadow(YsObj*) asm("YS__OBJ__show_shadow");
void func_001c0e60(YsObj*) asm("func_001c0e60");
u32 func_001762c0(YsObj*, s32) asm("func_001762c0");
void YS__OBJ__attach(YsObj*, YsObj*, u32, u32) asm("YS__OBJ__attach");
void func_0016bd60(YsObj*, u32) asm("func_0016bd60");
void YS__STDOBJ__reset_special_command(u32) asm("YS__STDOBJ__reset_special_command");
void func_00112778(u32, u32) asm("func_00112778");
// Ends Stitch's limit: resets the player's scale and camera, restores shadows,
// reattaches his weapons to the player, and clears the special command.
/*TARGET 001195a8*/
void kn__Stitch__end_limit(KnStitch* w) asm("kn__Stitch__end_limit");
void kn__Stitch__end_limit(KnStitch* w) {
    YsPartyObj* pl;
    s32 i;
    func_00135aa0(func_0010c778(w->owner));
    pl = func_00111e38(0);
    pl->field_698 = 0;
    pl->scale = 1.0f;
    YS__OBJ__detach_camera(pl);
    if (w->shadow_shown[0]) YS__OBJ__show_shadow(pl);
    for (i = 0; i < 2; i++) {
        YsObj* m = (YsObj*)pl->field_af8[i];
        if (!m) continue;
        YS__OBJ__detach_camera(m);
        func_001c0e60(m);
        YS__OBJ__attach(m, pl, func_001762c0(pl, i), 0);
        m->field_698 = 0;
        if (w->shadow_shown[1 + i]) YS__OBJ__show_shadow(m);
    }
    func_0016bd60(pl, 0);
    YS__STDOBJ__reset_special_command(w->owner);
    func_00112778(w->owner, 0);
}
}  // namespace n001195a8

// 001196d0 (was gap)
namespace g001196d0 {
struct Pers { u32 x0; };
typedef s32 (Pers::*Handler)(void*, void*, u32*, u32);
struct Act { u32 x0; Handler fn; };
// The member-function pointer constants {method, 0} of the three handlers (unlisted methods func_00119000,
// func_00119108, func_001192b0), passed by value to the action lookup.
void func_00119000() asm("func_00119000");
void func_00119108() asm("func_00119108");
void func_001192b0() asm("func_001192b0");
extern void* const R_0036a858[2] asm("D_0036a858") __attribute__((aligned(8))) = { (void*)func_00119000, 0 };
extern void* const R_0036a860[2] asm("D_0036a860") __attribute__((aligned(8))) = { (void*)func_00119108, 0 };
extern void* const R_0036a868[2] asm("D_0036a868") __attribute__((aligned(8))) = { (void*)func_001192b0, 0 };
struct Pmf8 { u64 v; } __attribute__((packed));
extern const Pmf8 K525 asm("D_0036a858");
extern const Pmf8 K526 asm("D_0036a860");
extern const Pmf8 K527 asm("D_0036a868");
Pers* getPersonality(void*) asm("_ZN2kn6Friend14getPersonalityEv");
Act* findAction(Pers*, u64) asm("kn__FriendPersonality__proc2Action");
void TargetCtor(void*) asm("_ZN2YS6TARGETC1Ev");
void setLastAction(void*, Act*, void*) asm("_ZN2kn6Friend13setLastActionEPNS_12FriendActionEPv");
u32 kn__Friend__getFlag(void*) asm("kn__Friend__getFlag");
void kn__Friend__setFlag(void*, u32) asm("kn__Friend__setFlag");
void update(Pers*) asm("_ZN2kn6Stitch14update_obj_posEv");
struct Loc { u8 t[32]; u32 v; };
// Message 525-527: look up the matching action and run its handler once right away.
s32 f(void* self, s32 msg) asm("func_001196d0");
s32 f(void* self, s32 msg) {
    Act* a = 0;
    Pers* p = getPersonality(self);
    switch (msg) {
    case 525: a = findAction(p, K525.v); break;
    case 526: a = findAction(p, K526.v); break;
    case 527: a = findAction(p, K527.v); break;
    }
    Loc l;
    TargetCtor(l.t);
    l.v = 0;
    TargetCtor(l.t);
    setLastAction(self, 0, 0);
    (p->*(a->fn))(a, l.t, &l.v, 0);
    setLastAction(self, a, 0);
    kn__Friend__setFlag(self, kn__Friend__getFlag(self) & ~4);
    update(p);
    return 0;
}
}  // namespace g001196d0

// 00119830 (was src/anon/batch_wcx2.cpp)
namespace n00119830 {
struct Handle119830;
// 0x001161c8: definition moved into src/anon/unit_00114a90.cpp


// --------------------
// 00119830: spawn the attack effects for a party move kind and scatter extra hits around the camera target
struct V119830 {
    f32 x, y, z, w;
    V119830() {}
    V119830(const V119830& o) { asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory"); }
    V119830& operator=(const V119830& o)
    {
        if (this != &o) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
s32 f119830_ok(Handle119830*) asm("func_00190140");
s32 func_001901c0(Handle119830*) asm("func_001901c0");
struct Handle119830 {
    s32 id;
    bool valid() { return f119830_ok(this) && id != 0; }
};
struct Model119830 { u8 pad0[268]; u32 f268; u8 pad1[2548 - 272]; Handle119830 h; };
struct Who119830 { u8 pad0[4]; Model119830* model; u8 pad1[1928 - 8]; s32 count; };
void* func_00111e38(s32) asm("func_00111e38");
void* kn__Stitch__startEffect(Who119830*, s32, void*, s32, s32, s32, s32, s32) asm("kn__Stitch__startEffect");
void entry64_set_bit10(Who119830*, void*) asm("entry64_set_bit10");
void kn__Stitch__set_target(Who119830*) asm("kn__Stitch__set_target");
void* f119830_cam(s32) asm("kn__getCamera");
void kn__Camera__getPosition(void*, V119830*) asm("kn__Camera__getPosition");
f32 kn__Friend__getFRand(void) asm("kn__Friend__getFRand");
void kn__Friend__strike_2(Model119830*, V119830*, Handle119830*, s32, s32, s32) asm("kn__Friend__strike_2");
// Stitch's shot effect: starts the effect of kind `kind`, picks a target, aims from the
// camera with some random spread and does the strike.
/*TARGET 00119830*/
void kn__Stitch__shotEffect(Who119830* w, s32 kind) asm("kn__Stitch__shotEffect");
void kn__Stitch__shotEffect(Who119830* w, s32 kind)
{
    s32 n = 0;
    void* leader = func_00111e38(0);
    switch (kind) {
    case 0:
    case 2:
        entry64_set_bit10(w, kn__Stitch__startEffect(w, 1, w->model, 108, -1, 0, 1, 0));
        n = 1;
        if ((w->model->f268 & 0x10000) && kind != 2) {
            entry64_set_bit10(w, kn__Stitch__startEffect(w, 1, leader, 0x4003, -1, 0, 1, 0));
            n = 2;
        }
        break;
    case 1:
    case 3:
        entry64_set_bit10(w, kn__Stitch__startEffect(w, 1, w->model, 54, -1, 0, 1, 0));
        n = 1;
        if ((w->model->f268 & 0x10000) && kind != 3) {
            entry64_set_bit10(w, kn__Stitch__startEffect(w, 1, leader, 0x4003, -1, 0, 1, 0));
            n = 2;
        }
        break;
    }
    if (w->model->f268 & 0x10000) {
        if (!(w->model->h.valid() && func_001901c0(&w->model->h))) kn__Stitch__set_target(w);
        if (w->model->h.valid() && func_001901c0(&w->model->h)) {
            V119830 base;
            kn__Camera__getPosition(f119830_cam(1), &base);
            while (n-- > 0) {
                V119830 p;
                p = base;
                p.x += (kn__Friend__getFRand() - 0.5f) * 2.0f * 200.0f;
                p.y += (kn__Friend__getFRand() - 0.5f) * 2.0f * 200.0f;
                V119830 q(p);
                kn__Friend__strike_2(w->model, &q, &w->model->h, 883, -1, 2);
            }
        }
    } else if (!kind) {
        w->count++;
    }
}
}  // namespace n00119830

// 00119b10 (was src/anon/batch_w234.cpp)
namespace n00119b10 {
struct V { f32 x, y, z; u32 w; };
extern V kn_stitch_marker_pos0 asm("kn_stitch_marker_pos0");
extern V kn_stitch_marker_pos1 asm("kn_stitch_marker_pos1");
void func_wt119b10(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z35kn__Stitch__static_init_and_destroyjjjj");
// Static constructor: sets the two Stitch screen marker positions (kn_stitch_marker_pos0 and
// kn_stitch_marker_pos1) to their default coordinates.
/*TARGET 00119b10*/
void func_wt119b10(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z35kn__Stitch__static_init_and_destroyjjjj");
void func_wt119b10(u32 a0, u32 a1, u32 a2, u32 a3) {
    if (a1 == 0xffff) {
        if (a0 == 1) {
            kn_stitch_marker_pos0.x = -218.0f;
            kn_stitch_marker_pos0.w = 0;
            kn_stitch_marker_pos0.z = 1024.0f;
            kn_stitch_marker_pos0.y = 55.0f;
        }
    }
    if (a1 == 0xffff) {
        if (a0 == 1) {
            kn_stitch_marker_pos1.x = 185.0f;
            kn_stitch_marker_pos1.w = 0;
            kn_stitch_marker_pos1.z = 1024.0f;
            kn_stitch_marker_pos1.y = 125.0f;
        }
    }
}
}  // namespace n00119b10

// 00119bb8 (was src/anon/tiny_wrappers_more.cpp)
namespace n00119bb8 {
u32 kn__Stitch__static_init_and_destroy(u32, u32, u32, u32) asm("_Z35kn__Stitch__static_init_and_destroyjjjj");
/*TARGET 00119bb8*/
// 00109670: moved to src/anon/unit_001085a8.cpp

u32 kn__Stitch__static_init(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23kn__Stitch__static_initjjjj");
// 00109670: moved to src/anon/unit_001085a8.cpp

u32 kn__Stitch__static_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    return kn__Stitch__static_init_and_destroy(0x00000001u, 0x0000ffffu, a2, a3);
}
}  // namespace n00119bb8


// 00119bd8 (was gap): _GLOBAL__D_ stub of the static init 0x119b10.
namespace g00119bd8 {
u32 kn__Stitch__static_init_and_destroy(u32, u32, u32, u32) asm("_Z35kn__Stitch__static_init_and_destroyjjjj");
u32 f(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_00119bd8");
u32 f(u32 a0, u32 a1, u32 a2, u32 a3) { return kn__Stitch__static_init_and_destroy(0, 0xffff, a2, a3); }
}  // namespace g00119bd8
