/*
 * System overview: the effect handle layer, ryj::EFFECT and ryj::EFFECT_DATA.
 * What it does in the game: creates and frees the visual effects that objects attach (hits,
 * magic, auras): starts a ppp part manager, sets position, angle, colour and scale, checks if an
 * effect is alive, looping or waiting, kills or fades it out, and sets fog colour/clamp and
 * monochrome mode for all effects.
 * Main functions: ryj::EFFECT (constructor, Init, free_all, fadeout_free, find_data,
 * get_relative_id, Monochrome, SetFogColor/SetFogClamp, TexCommonLoaded), EFFECT_kill/free/
 * color, ryj::EFFECT_DATA (Setup, Shift), EFFLIST::Remove.
 * Connections: the ppp part managers (pppStartPartMng, pppDeleteMng, pppPartMngGet*) do the
 * drawing; data files are read with YS::FILE::ReadBack.
 */
#include "../common/types.h"
#include "../ryj/effect.hpp"
#include "../ryj/effect_data.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../kn/fvector.hpp"
#include "tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "tiny_auto80_solver_structs.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"
#include "unit_001dbfd8_obj.h"

// ---- 001dbfd0 manual (gap: plain word setter)
namespace n001dbfd0 {
void func_001dbfd0(s32* p, s32 v) asm("func_001dbfd0");
void func_001dbfd0(s32* p, s32 v) { *p = v; }
}  // namespace n001dbfd0

// ---- 001dbfd8 from src/anon/tiny.cpp
namespace n001dbfd8 {
void dpd_setup(void*) asm("_Z9dpd_setupPv");
void dpd_setup_bd(BD_VALUE* bd) asm("_Z12dpd_setup_bdP8BD_VALUE");
void dpd_setup_bd(BD_VALUE* bd) { dpd_setup(bd); }
}  // namespace n001dbfd8

// ---- 001dbff0 manual (gap: relocate by a1 - offset)
namespace n001dbff0 {
void dpd_shift(u32, s32) asm("dpd_shift");
void func_001dbff0(u32 a, u32 b) asm("func_001dbff0");
void func_001dbff0(u32 a, u32 b) { dpd_shift(a, a - b); }
}  // namespace n001dbff0

// ---- 001dc010 manual
namespace ryj {
void EFFECT_DATA::set(void* v) { reinterpret_cast<EFFECT_DATA_Layout*>(this)->value = v; }
}  // namespace ryj

// ---- 001dc018 from src/anon/batch_w31.cpp
namespace n001dc018 {
// Looks up effect data by `key` in the table; writes its data and id to `a` and `b` and
// returns true if found.
bool ryj__EFFECT_DATA__no_search(u8** p, s32 key, u32* a, u32* b) asm("ryj__EFFECT_DATA__no_search");
bool ryj__EFFECT_DATA__no_search(u8** p, s32 key, u32* a, u32* b) {
    RyjEffectDataHdr* t = (RyjEffectDataHdr*)*p;
    s32 n = t->count;
    RyjEffectDataEntry* e = t->entries;
    int r = 0;
    for (s32 i = 0; i < n; i++, e++) {
        if (e->key == key) {
            *a = e->data;
            *b = e->id;
            r = 1;
            break;
        }
    }
    return r;
}
}  // namespace n001dc018

// ---- 001dc070 manual (gap: entry field / entry count)
namespace n001dc070 {
s32 func_001dc070(u8** p, s32 i) asm("func_001dc070");
s32 func_001dc070(u8** p, s32 i) { RyjEffectDataEntry* e = ((RyjEffectDataHdr*)*p)->entries; return e[i].key; }
s32 func_001dc088(u8** p) asm("func_001dc088");
s32 func_001dc088(u8** p) { return ((RyjEffectDataHdr*)*p)->count; }
}  // namespace n001dc070

// ---- 001dc098 from src/anon/batch_w2370_gnsa_nogcse.cpp
namespace n001dc098 {
struct WHdr_w2370 { u8 pad[12]; s32 count; };
void dpd_setup(u32) asm("_Z9dpd_setupj");
// Sets up loaded effect data: relocates the entry pointers and sets up each particle
// data block in the list.
void ryj__EFFECT_DATA__Setup(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23ryj__EFFECT_DATA__Setupjjjj");
void ryj__EFFECT_DATA__Setup(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 base = a0;
    WHdr_w2370* h = (WHdr_w2370*)a0;
    u32* p = (u32*)(a0 + 16);
    s32 i;
    for (i = 0; i < h->count; i++) {
        base = a0;
        if (*p) *p += base;
        p += 8;
    }
    s32 n = *p++;
    for (i = 0; i < n; i++) {
        dpd_setup(*p++ + base);
    }
}
}  // namespace n001dc098

// ---- 001dc140 from src/anon/batch_w3727.cpp
namespace n001dc140 {
struct WHdr_w3727 { u8 pad[12]; s32 count; };
typedef WHdr_w3727 H;
void dpd_shift(u32, s32) asm("dpd_shift");
// The delta goes back into a0 and the cursor p starts as a plain copy of a0 (stepped past the
// header later); that gives retail's loop-1 cursor copy (t5) without pins or barriers.
void ryj__EFFECT_DATA__Shift(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23ryj__EFFECT_DATA__Shiftjjjj");
void ryj__EFFECT_DATA__Shift(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 base = a0;
    H* h = (H*)a0;
    u32* p = (u32*)a0;
    s32 d = a0 - a1;
    p += 4;
    a0 = d;
    s32 i;
    for (i = 0; i < h->count; i++) {
        if (*p) *p += a0;
        p += 8;
    }
    s32 n = *p++;
    for (i = 0; i < n; i++) dpd_shift(*p++ + base, a0);
}
}  // namespace n001dc140

// ---- 001dc1f8 manual (gap: C2 copy of the ctor 0x1dc278)
namespace n001dc1f8 {
extern void* ryj_effect_list[2] asm("ryj_effect_list");
extern s32 ryj_effect_count asm("ryj_effect_count");
extern u8 ryj_effect_vtable asm("ryj_effect_vtable");
// Second copy of the effect constructor: sets the vtable, clears its data, sets full
// alpha, appends it to the global effect list and stores `flags` and `type`.
void func_001dc1f8(RyjEffectObj* p, s32 a1, s32 a2) asm("func_001dc1f8");
void func_001dc1f8(RyjEffectObj* p, s32 flags, s32 type) {
    p->relative = 0;
    p->priority = 0;
    p->vt = (u32)&ryj_effect_vtable;
    p->data = 0;
    p->id = 0;
    p->mng = 0;
    p->fade_speed = 0.0f;
    p->alpha = 1.0f;
    if (!ryj_effect_list[1]) {
        ryj_effect_list[1] = p;
        ryj_effect_list[0] = p;
        p->next = 0;
    } else {
        ((RyjEffectObj*)ryj_effect_list[1])->next = p;
        p->next = 0;
        ryj_effect_list[1] = p;
    }
    p->flags = flags;
    p->type = type;
    ryj_effect_count++;
}
}  // namespace n001dc1f8

// ---- 001dc278 from src/anon/sweep_001dc278_nsa.cpp
namespace n001dc278 {
extern void* ryj_effect_list[2] asm("ryj_effect_list");
extern s32 ryj_effect_count asm("ryj_effect_count");
extern u8 ryj_effect_vtable asm("ryj_effect_vtable");
// Constructor of an effect: sets the vtable, clears its data, sets full alpha, appends
// it to the global effect list and stores `flags` and `type`.
void ryj__EFFECT__EFFECT(RyjEffectObj* p, s32 a1, s32 a2) asm("_Z19ryj__EFFECT__EFFECTPhii");
void ryj__EFFECT__EFFECT(RyjEffectObj* p, s32 flags, s32 type) {
    p->relative = 0;
    p->priority = 0;
    p->vt = (u32)&ryj_effect_vtable;
    p->data = 0;
    p->id = 0;
    p->mng = 0;
    p->fade_speed = 0.0f;
    p->alpha = 1.0f;
    if (!ryj_effect_list[1]) {
        ryj_effect_list[1] = p;
        ryj_effect_list[0] = p;
        p->next = 0;
    } else {
        ((RyjEffectObj*)ryj_effect_list[1])->next = p;
        p->next = 0;
        ryj_effect_list[1] = p;
    }
    p->flags = flags;
    p->type = type;
    ryj_effect_count++;
}
}  // namespace n001dc278

// ---- 001dc2f8 manual (gap: D2 and D1 dtors)
namespace n001dc2f8 {
struct EFF { void* vt; u8 pad4[24]; void* f28; u8 pad32[8]; EFF* next; };
struct EFFLIST {
    EFF* head;
    EFF* tail;
    void Remove(EFF* p) __attribute__((always_inline));
};
inline void EFFLIST::Remove(EFF* p) {
    EFF* prev;
    if (p == head) { head = p->next; prev = 0; }
    else { prev = head; while (prev->next != p) prev = prev->next; prev->next = p->next; }
    if (p == tail) tail = prev;
    p->next = 0;
}
void ppp_part_mng_free_checked(void*) asm("ppp_part_mng_free_checked");
void pppDeleteMng(void*) asm("pppDeleteMng");
void list_unlink_off40(void*, void*) asm("list_unlink_off40");
extern EFFLIST ryj_effect_list asm("ryj_effect_list");
extern s32 ryj_effect_count asm("ryj_effect_count");
extern u8 ryj_effect_vtable[] asm("ryj_effect_vtable");
// Effect destructor copy: frees its particle manager and unlinks it from the effect
// list.
void func_001dc2f8(EFF* o) asm("func_001dc2f8");
void func_001dc2f8(EFF* o) {
    o->vt = ryj_effect_vtable;
    if (o->f28) {
        ppp_part_mng_free_checked(o->f28);
        pppDeleteMng(o->f28);
    }
    ryj_effect_list.Remove(o);
    ryj_effect_count--;
}
// Effect destructor: frees its particle manager and unlinks it from the effect list.
void func_001dc3b0(RyjEffectObj* o) asm("func_001dc3b0");
void func_001dc3b0(RyjEffectObj* o) {
    o->vt = (u32)ryj_effect_vtable;
    if (o->mng) {
        ppp_part_mng_free_checked((void*)o->mng);
        pppDeleteMng((void*)o->mng);
    }
    list_unlink_off40(&ryj_effect_list, o);
    ryj_effect_count--;
}
}  // namespace n001dc2f8

// ---- 001dc418 from src/anon/batch_w44.cpp
namespace n001dc418 {
void ppp_part_mng_free_checked(void*) asm("ppp_part_mng_free_checked");
void pppDeleteMng(void*) asm("pppDeleteMng");
void list_unlink_off40(void*, void*) asm("list_unlink_off40");
void ryj__EFFECT__operator_delete(void*) asm("ryj__EFFECT__operator_delete");
extern u8 ryj_effect_list[] asm("ryj_effect_list");
extern s32 ryj_effect_count asm("ryj_effect_count");
extern u8 ryj_effect_vtable[] asm("ryj_effect_vtable");
// Effect destructor: frees its particle manager, unlinks it from the effect list and
// frees it.
void ryj__EFFECT__dtor(RyjEffectObj* o) asm("ryj__EFFECT__dtor");
void ryj__EFFECT__dtor(RyjEffectObj* o) {
    o->vt = (u32)ryj_effect_vtable;
    if (o->mng) {
        ppp_part_mng_free_checked((void*)o->mng);
        pppDeleteMng((void*)o->mng);
    }
    list_unlink_off40(ryj_effect_list, o);
    ryj_effect_count--;
    ryj__EFFECT__operator_delete(o);
}
}  // namespace n001dc418

// ---- 001dc488 from src/anon/batch_w8.cpp
namespace n001dc488 {
typedef u32 (*VR3)(void*, u32, u32);
extern void** ryj_effect_allocator asm("ryj_effect_allocator");
u32 ryj__EFFECT__operator_new(u32 x) asm("ryj__EFFECT__operator_new");
u32 ryj__EFFECT__operator_new(u32 x) {
    void** o = ryj_effect_allocator;
    return ((VR3)(*(void***)o)[0])(o, x, 0);
}
}  // namespace n001dc488

// ---- 001dc4b8 from src/anon/batch_w9.cpp
namespace n001dc4b8 {
extern void* ryj_effect_allocator asm("ryj_effect_allocator");
void ryj__EFFECT__operator_delete(u32 a) asm("ryj__EFFECT__operator_delete");
void ryj__EFFECT__operator_delete(u32 a) {
    void* o = ryj_effect_allocator;
    (*(void (**)(void*, u32))(*(u8**)o + 4))(o, a);
}
}  // namespace n001dc4b8

// ---- 001dc4e8 from src/anon/batch_w61.cpp
namespace n001dc4e8 {
s32 ryj__EFFECT_DATA__no_search(u32, u32, void*, void*) asm("ryj__EFFECT_DATA__no_search");
// Finds effect data by keys and sets its priority; returns 1 when found.
s32 ryj__EFFECT__find_data(RyjEffectObj* p, u32 a, u32 b, u32 c) asm("ryj__EFFECT__find_data");
s32 ryj__EFFECT__find_data(RyjEffectObj* p, u32 a, u32 b, u32 c) {
    s32 r = 0;
    if (ryj__EFFECT_DATA__no_search(a, b, &p->data, &p->id)) {
        p->priority = c;
        r = 1;
    }
    return r;
}
}  // namespace n001dc4e8

// ---- 001dc540 from src/anon/tiny_auto80.cpp
namespace n001dc540 {
struct Effect { u32 pad[4]; u32 priority; u32 data; u32 id; };  // ryj::EFFECT: Priority @0x10, Data @0x14, ID @0x18
// Sets an effect's data, id and priority.
u32 ryj__EFFECT__set_data(Effect* e, u32* data, u32 id, u32 priority) asm("_Z21ryj__EFFECT__set_datajjjj");
u32 ryj__EFFECT__set_data(Effect* e, u32* data, u32 id, u32 priority) {
    e->data = *data;
    e->id = id;
    e->priority = priority;
    return 1;
}
}  // namespace n001dc540

// ---- 001dc558 from src/anon/batch_w52.cpp
namespace n001dc558 {
u32 func_001e6b90(void) asm("func_001e6b90");
u32 pppStartPartMng(u32, u32, u32, u32, f32) asm("pppStartPartMng");
void ppp_part_mng_free_checked(u32) asm("ppp_part_mng_free_checked");
void pppDeleteMng(u32) asm("pppDeleteMng");
// Starts an effect: gets a part manager and starts the effect data in it; frees the
// manager on failure. Returns 1 on success.
s32 ryj__EFFECT__start(RyjEffectObj* p, f32 f) asm("ryj__EFFECT__start");
s32 ryj__EFFECT__start(RyjEffectObj* p, f32 f) {
    s32 ok = 1;
    if ((u32)p->type != 4) {
        p->mng = func_001e6b90();
        ok = pppStartPartMng(p->mng, p->data, p->id, p->priority, f) != 0;
    }
    if (!ok && p->mng) {
        ppp_part_mng_free_checked(p->mng);
        pppDeleteMng(p->mng);
        p->mng = 0;
    }
    return ok;
}
}  // namespace n001dc558

// ---- 001dc5f0 from src/anon/misc_1.cpp
namespace n001dc5f0 {
s32 ryj__EFFECT__get_data(void* self) asm("_Z21ryj__EFFECT__get_dataPv");
s32 ryj__EFFECT__get_data(void* self) { return (s32)((RyjEffectObj*)self)->data; }
}  // namespace n001dc5f0

// ---- 001dc5f8 from src/anon/batch_w7.cpp
namespace n001dc5f8 {
void func_001dc9e0(u32) asm("func_001dc9e0");
u32 pppPartMngGetPos(u32) asm("pppPartMngGetPos");
u32 effect_pos(u32 self) asm("_ZN3ryj6EFFECT3posEv");
u32 effect_pos(u32 self) {
    func_001dc9e0(self);
    return pppPartMngGetPos(((RyjEffectObj*)self)->mng);
}
}  // namespace n001dc5f8

// ---- 001dc620 from src/anon/batch_w8.cpp
namespace n001dc620 {
void func_001dc9e0(void*) asm("func_001dc9e0");
void pppPartMngGetScl(u32) asm("pppPartMngGetScl");
void ryj_effect_scale(u8* self) asm("_ZN3ryj6EFFECT5scaleEv");
void ryj_effect_scale(u8* self) {
    func_001dc9e0(self);
    pppPartMngGetScl(((RyjEffectObj*)self)->mng);
}
}  // namespace n001dc620

// ---- 001dc648 from src/anon/batch_w9.cpp
namespace n001dc648 {
void func_001dc9e0(void*) asm("func_001dc9e0");
void pppPartMngGetAng(u32) asm("pppPartMngGetAng");
void effect_angle(u8* e) asm("_ZN3ryj6EFFECT5angleEv");
void effect_angle(u8* e) {
    func_001dc9e0(e);
    pppPartMngGetAng(((RyjEffectObj*)e)->mng);
}
}  // namespace n001dc648

// ---- 001dc670 from src/anon/batch_w10.cpp
namespace n001dc670 {
void func_001dc9e0(void*) asm("func_001dc9e0");
void pppPartMngGetCol(void*) asm("pppPartMngGetCol");
void EFFECT_color(void*) asm("_ZN3ryj6EFFECT5colorEv");
void EFFECT_color(void* e) {
    func_001dc9e0(e);
    pppPartMngGetCol((void*)((RyjEffectObj*)e)->mng);
}
}  // namespace n001dc670

// ---- 001dc698 from src/anon/tiny_auto80_queue.cpp
namespace n001dc698 {
// Sets or clears effect flag bit 21.
void set_flag_bit21(u8* a0, u32 a1) asm("_Z14set_flag_bit21Phj");
void set_flag_bit21(u8* ryjEffectObj, u32 a1) {
    a1 &= 0xFF;
    if (a1 != 0) {
        u32 t15 = ((RyjEffectObj*)ryjEffectObj)->flags;
        t15 |= 0x00200000;
        ((RyjEffectObj*)ryjEffectObj)->flags = t15;
        return;
    }
    u32 flags = ((RyjEffectObj*)ryjEffectObj)->flags;
    flags &= 0xFFDFFFFF;
    ((RyjEffectObj*)ryjEffectObj)->flags = flags;
}
}  // namespace n001dc698

// ---- 001dc6d0 manual (gap: toggle bit 0x200000)
namespace n001dc6d0 {
// Toggles the effect's hidden flag.
void func_001dc6d0(RyjEffectObj* o) asm("func_001dc6d0");
void func_001dc6d0(RyjEffectObj* o) {
    u32 v = o->flags;
    if (v & 0x200000) o->flags = v & ~0x200000;
    else o->flags = v | 0x200000;
}
}  // namespace n001dc6d0

// ---- 001dc700 from src/anon/tiny_auto80_queue.cpp
namespace n001dc700 {
// Sets or clears effect flag bit 22.
void set_flag_bit22(u8* a0, u32 a1) asm("_Z14set_flag_bit22Phj");
void set_flag_bit22(u8* ryjEffectObj, u32 a1) {
    a1 &= 0xFF;
    if (a1 != 0) {
        u32 t15 = ((RyjEffectObj*)ryjEffectObj)->flags;
        t15 |= 0x00400000;
        ((RyjEffectObj*)ryjEffectObj)->flags = t15;
        return;
    }
    u32 flags = ((RyjEffectObj*)ryjEffectObj)->flags;
    flags &= 0xFFBFFFFF;
    ((RyjEffectObj*)ryjEffectObj)->flags = flags;
}
}  // namespace n001dc700

// ---- 001dc738 from src/anon/batch_w32.cpp
namespace n001dc738 {
extern u32 ys_status_flags asm("ys_status_flags");
bool state_gate_flags(RyjEffectObj* p) asm("state_gate_flags");
bool state_gate_flags(RyjEffectObj* p) {
    u32 fl = p->flags;
    return (fl & 0x400000) || ((ys_status_flags & 0x20) && (u32)p->type != 3) || (bool)(((s32)fl >> 26) & 1);
}
}  // namespace n001dc738

// ---- 001dc790 from src/anon/batch_w33.cpp
namespace n001dc790 {
s32 state_gate_flags(void*) asm("state_gate_flags");
// Returns 1 if the effect is blocked or flagged hidden.
s32 ryj_effect_is_blocked_or_hidden(RyjEffectObj* p) asm("ryj_effect_is_blocked_or_hidden");
s32 ryj_effect_is_blocked_or_hidden(RyjEffectObj* p) {
    s32 r = 0;
    if (state_gate_flags(p) || (p->flags & 0x200000)) r = 1;
    return r;
}
}  // namespace n001dc790

// ---- 001dc7e8 from src/anon/batch_w10.cpp
namespace n001dc7e8 {
void func_001dc9e0(void*) asm("func_001dc9e0");
s32 func_001e2c78(void*) asm("func_001e2c78");
bool EFFECT_is_loop(void*) asm("_ZN3ryj6EFFECT7is_loopEv");
bool EFFECT_is_loop(void* e) {
    func_001dc9e0(e);
    return func_001e2c78((void*)((RyjEffectObj*)e)->mng) != 0;
}
}  // namespace n001dc7e8

// ---- 001dc818 from src/anon/tiny_auto80_solver.cpp
namespace n001dc818 {
u32 func_001dc9e0(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_001dc9e0jjjjjjjj");
u32 pppLoopEnd(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z10pppLoopEndjjjjjjjj");
// Stops an effect and ends its particle loop.
u32 func_001dc818(u32 a0) asm("_Z13func_001dc818j");
u32 func_001dc818(u32 a0) {
    RyjEffectObj* ryjEffectObj = (RyjEffectObj*)a0;
    ((u32(*)(u32))func_001dc9e0)(a0);
    return ((u32(*)(u32))pppLoopEnd)(ryjEffectObj->mng);
}
}  // namespace n001dc818

// ---- 001dc840 from src/anon/tiny_auto80_solver.cpp
namespace n001dc840 {
u32 func_001dc9e0(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_001dc9e0jjjjjjjj");
u32 pppLoopEnd(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z10pppLoopEndjjjjjjjj");
// Ends an effect: sets its end flag (bit 1), calls func_001dc9e0 on it, then ends its particle
// manager's loop.
u32 func_001dc840(u32 a0) asm("_Z13func_001dc840j");
u32 func_001dc840(u32 ryjEffectObj) {
    RyjEffectObj* s0 = (RyjEffectObj*)ryjEffectObj;
    ((RyjEffectObj*)ryjEffectObj)->flags |= 1;
    ((u32(*)(u32))func_001dc9e0)(ryjEffectObj);
    return ((u32(*)(u32))pppLoopEnd)(s0->mng);
}
}  // namespace n001dc840

// ---- 001dc878 from src/anon/batch_w32.cpp
namespace n001dc878 {
void ppp_part_mng_free_checked(void*) asm("ppp_part_mng_free_checked");
void pppDeleteMng(void*) asm("pppDeleteMng");
// Frees an attached visual effect: marks it as freed and deletes its effect part manager
// if it has one.
void EFFECT_free(RyjEffectObj*) asm("_ZN3ryj6EFFECT4freeEv");
void EFFECT_free(RyjEffectObj* e) {
    e->flags |= 0x10000;
    void* h = (void*)e->mng;
    if (h) {
        ppp_part_mng_free_checked(h);
        pppDeleteMng((void*)e->mng);
        e->mng = 0;
    }
}
}  // namespace n001dc878

// ---- 001dc8c8 from src/anon/auto80_199_queue.cpp
namespace n001dc8c8 {
// Fades an effect out over `a1` frames and frees it afterwards (frees it now when `a1`
// is 0).
void ryj__EFFECT__fadeout_free(u32 a0, f32 a1) asm("_Z25ryj__EFFECT__fadeout_freejf");
void ryj__EFFECT__fadeout_free(u32 ryjEffectObj, f32 a1) {
    if (0.0f < a1) {
        f32 f0 = ((RyjEffectObj*)ryjEffectObj)->alpha;
        u32 flags = ((RyjEffectObj*)ryjEffectObj)->flags;
        f0 = f0 / a1;
        flags = flags | 0x00020000u;
        ((RyjEffectObj*)ryjEffectObj)->flags = flags;
        f0 = -f0;
        ((RyjEffectObj*)ryjEffectObj)->fade_speed = f0;
        return;
    }
    ((void(*)(u32, f32))func_001dc878)(ryjEffectObj, a1);
}
}  // namespace n001dc8c8

// ---- 001dc920 from src/anon/batch_w34.cpp
namespace n001dc920 {
void EFFECT_kill(void*) asm("_ZN3ryj6EFFECT4killEv");
void ppp_part_mng_free_checked(u32) asm("ppp_part_mng_free_checked");
void pppDeleteMng(u32) asm("pppDeleteMng");
// Kills an effect: marks it dead and frees its particle manager.
void EFFECT_kill(void* e) {
    RyjEffectObj* p = (RyjEffectObj*)e;
    p->flags |= 0x10001;
    if (p->mng) {
        ppp_part_mng_free_checked(p->mng);
        pppDeleteMng(p->mng);
        p->mng = 0;
    }
}
}  // namespace n001dc920

// ---- 001dc978 from src/anon/auto80_199_queue.cpp
namespace n001dc978 {
// Fades a particle effect out over `a1` frames (sets the fade flags and speed); with no
// time given it is stopped right away.
void func_001dc978(u32 a0, f32 a1) asm("_Z13func_001dc978jf");
void func_001dc978(u32 ryjEffectObj, f32 a1) {
    if (0.0f < a1) {
        f32 f0 = ((RyjEffectObj*)ryjEffectObj)->alpha;
        u32 flags = ((RyjEffectObj*)ryjEffectObj)->flags;
        u32 t7 = 0x00020000u;
        t7 = t7 | 1u;
        f0 = f0 / a1;
        flags = flags | t7;
        ((RyjEffectObj*)ryjEffectObj)->flags = flags;
        f0 = -f0;
        ((RyjEffectObj*)ryjEffectObj)->fade_speed = f0;
        return;
    }
    func_001dc920(ryjEffectObj);
}
}  // namespace n001dc978

// ---- 001dc9d0 manual
namespace ryj {
// Returns 1 if the effect is still alive (its dead bit is not set).
u32 EFFECT::is_alive() {
    u32 flags_hi = (u32)(s32)(((RyjEffectObj*)this)->flags_hi);
    flags_hi = (u32)(flags_hi ^ 0x0001u);
    flags_hi = (u32)(flags_hi & 0x0001u);
    return flags_hi;
}
}  // namespace ryj

// ---- 001dc9e0 from src/anon/tiny.cpp
namespace n001dc9e0 {
u32 func_001dc9e0(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_001dc9e0jjjj");
u32 func_001dc9e0(u32 ryjEffectObj, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    return (((RyjEffectObj*)ryjEffectObj)->mng != 0);
}
}  // namespace n001dc9e0

// ---- 001dc9f0 from src/anon/batch_w12.cpp
namespace n001dc9f0 {
void func_001dc9e0(void*) asm("func_001dc9e0");
s32 pppPartMngIsWaiting(u32) asm("pppPartMngIsWaiting");
bool EFFECT_is_waiting(u8*) asm("_ZN3ryj6EFFECT10is_waitingEv");
bool EFFECT_is_waiting(u8* self) {
    func_001dc9e0(self);
    return pppPartMngIsWaiting(((RyjEffectObj*)self)->mng) != 0;
}
}  // namespace n001dc9f0

// ---- 001dca20 from src/anon/tiny_leaf.cpp
namespace n001dca20 {
u32 get_bit20_of_field8(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z19get_bit20_of_field8jjjj");
u32 get_bit20_of_field8(u32 ryjEffectObjArg, u32 a1, u32 a2, u32 a3) {
    u32 ryjEffectObj = ryjEffectObjArg, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = ((RyjEffectObj*)ryjEffectObj)->flags;
    r2 = (u32)((s32)r2 >> 20);
    r2 = (u32)(r2 & 0x0001u);
    return r2;
}
}  // namespace n001dca20

// ---- 001dca30 from src/anon/tiny_leaf.cpp
namespace n001dca30 {
// Effect: sets the object and argument it follows and turns on the follow flag.
void ryj__EFFECT__set_reference_pos(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z30ryj__EFFECT__set_reference_posjjjj");
void ryj__EFFECT__set_reference_pos(u32 ryjEffectObjArg, u32 a1, u32 a2, u32 a3) {
    u32 ryjEffectObj = ryjEffectObjArg, r5 = a1, r6 = a2, r7 = a3, r14 = 0u, r15 = 0u;
    r14 = ((RyjEffectObj*)ryjEffectObj)->flags;
    r15 = (u32)(0x0004u << 16);
    ((RyjEffectObj*)ryjEffectObj)->ref = r5;
    r14 = (u32)(r14 | r15);
    ((RyjEffectObj*)ryjEffectObj)->ref_arg = r6;
    ((RyjEffectObj*)ryjEffectObj)->flags = r14;
}
}  // namespace n001dca30

// ---- 001dca50 from src/anon/tiny_leaf.cpp
namespace n001dca50 {
// Effect: sets the matrix it follows and turns on the follow-matrix flag.
void ryj__EFFECT__set_reference_matrix(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z33ryj__EFFECT__set_reference_matrixjjjj");
void ryj__EFFECT__set_reference_matrix(u32 ryjEffectObjArg, u32 a1, u32 a2, u32 a3) {
    u32 ryjEffectObj = ryjEffectObjArg, r5 = a1, r6 = a2, r7 = a3, r14 = 0u, r15 = 0u;
    r14 = ((RyjEffectObj*)ryjEffectObj)->flags;
    r15 = (u32)(0x0008u << 16);
    ((RyjEffectObj*)ryjEffectObj)->ref = r5;
    r14 = (u32)(r14 | r15);
    ((RyjEffectObj*)ryjEffectObj)->ref_arg = r6;
    ((RyjEffectObj*)ryjEffectObj)->flags = r14;
}
}  // namespace n001dca50

// ---- 001dca70 from src/anon/batch_w42.cpp
namespace n001dca70 {
void pppSetReferencePos(u32, u32) asm("pppSetReferencePos");
void pppSetReferenceMatrix(u32, u32) asm("pppSetReferenceMatrix");
// Sets the particle reference position and matrix from the effect, or clears them when not flagged.
void ryj__EFFECT__set_ppp_reference(RyjEffectObj* p) asm("ryj__EFFECT__set_ppp_reference");
void ryj__EFFECT__set_ppp_reference(RyjEffectObj* p)
{
    if (p->flags & 0x40000) pppSetReferencePos(p->ref, p->ref_arg);
    else pppSetReferencePos(0, 0);
    if (p->flags & 0x80000) pppSetReferenceMatrix(p->ref, p->ref_arg);
    else pppSetReferenceMatrix(0, 0);
}
}  // namespace n001dca70

// ---- 001dcae0 from src/anon/batch_wcx.cpp
namespace n001dcae0 {
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
f32* func_001dc670(u8*) asm("func_001dc670");
void func_001dc878(u8*) asm("func_001dc878");
// Fades the effect's alpha by its fade speed each frame (clamped at 0), applies it to
// the effect color, and frees the effect once faded out if it is set to auto-free.
void ryj__EFFECT__fade(RyjEffectObj* p) asm("ryj__EFFECT__fade");
void ryj__EFFECT__fade(RyjEffectObj* p)
{
    f32 v = p->fade_speed;
    if (v != 0.0f) {
        f32 a = p->alpha + v * dk_vsync_func_frame_time;
        p->alpha = a;
        if (a < 0.0f) { p->alpha = 0.0f; p->fade_speed = 0.0f; }
        if (0.0f < p->alpha) {
            f32* q = func_001dc670((u8*)p);
            q[3] *= p->alpha;
        }
    }
    if ((p->flags & 0x20000) && p->alpha <= 0.0f) func_001dc878((u8*)p);
}
}  // namespace n001dcae0

// ---- 001dcb98 from src/anon/batch_w42.cpp
namespace n001dcb98 {
typedef unsigned int u128 __attribute__((mode(TI)));
u128* effect_color(void*) asm("_ZN3ryj6EFFECT5colorEv");
struct E16 { u8 d[16]; ~E16() {} } __attribute__((aligned(16)));
// Sets an effect's colour from 8-bit RGBA, scaled so that 128 means 1.0.
void ryj__EFFECT__set_color(void* fx, u8* rgba) asm("ryj__EFFECT__set_color");
void ryj__EFFECT__set_color(void* fx, u8* rgba)
{
    f32 c[4] __attribute__((aligned(16)));
    for (s32 i = 0; i < 4; i++) c[i] = rgba[i] * 0.0078125f;
    u128* d = effect_color(fx);
    if (d != (u128*)c) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(c) : "$8", "memory");
}
}  // namespace n001dcb98

// ---- 001dcc00 from src/anon/tiny_wrappers_more.cpp
namespace n001dcc00 {
u32 pppSetDrawFirst(u32, u32, u32, u32) asm("_Z15pppSetDrawFirstjjjj");
u32 to_1e34e0_field28(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z17to_1e34e0_field28jjjj");
u32 to_1e34e0_field28(u32 ryjEffectObj, u32 a1, u32 a2, u32 a3) {
    return pppSetDrawFirst(((RyjEffectObj*)ryjEffectObj)->mng, a1, a2, a3);
}
}  // namespace n001dcc00

// ---- 001dcc18 from src/anon/tiny_wrappers_more.cpp
namespace n001dcc18 {
u32 pppSetDrawLast(u32, u32, u32, u32) asm("_Z14pppSetDrawLastjjjj");
u32 ryj__EFFECT__set_draw_first(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z27ryj__EFFECT__set_draw_firstjjjj");
u32 ryj__EFFECT__set_draw_first(u32 ryjEffectObj, u32 a1, u32 a2, u32 a3) {
    return pppSetDrawLast(((RyjEffectObj*)ryjEffectObj)->mng, a1, a2, a3);
}
}  // namespace n001dcc18

// ---- 001dcc30 manual
namespace ryj {
void EFFECT::set_no_draw() {
    RyjEffectObj* e = (RyjEffectObj*)this;
    u32 v = e->flags;
    v |= (u32)0x800000u;
    e->flags = v;
}
}  // namespace ryj

// ---- 001dcc48 from src/anon/tiny_auto80_fptr4.cpp
namespace n001dcc48 {
// Clears effect flag 0x800000 (the bit ryj__EFFECT__is_draw checks).
void func_001dcc48(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_001dcc48jjjj");
void func_001dcc48(u32 ryjEffectObjArg, u32 a1, u32 a2, u32 a3) {
    u32 ryjEffectObj = ryjEffectObjArg, r5 = a1, r6 = a2, r7 = a3, r14, r15;
    r15 = ((RyjEffectObj*)ryjEffectObj)->flags;
    r14 = (u32)(0xff7fu << 16);
    r14 = (u32)(r14 | 0xffffu);
    r15 = (u32)(r15 & r14);
    ((RyjEffectObj*)ryjEffectObj)->flags = r15;
}
}  // namespace n001dcc48

// ---- 001dcc60 from src/anon/batch_w43.cpp
namespace n001dcc60 {
s32 ryj__EFFECT__get_relative_id(void*) asm("ryj__EFFECT__get_relative_id");
s32 func_001c8ab0(void) asm("func_001c8ab0");
s32 ryj__EFFECT__is_draw(u8*) asm("ryj__EFFECT__is_draw");
// Returns whether an effect should be drawn: flag 0x800000 must be clear, and its relative id must
// be 1 or func_001c8ab0() must not return 1.
s32 ryj__EFFECT__is_draw(u8* p) asm("ryj__EFFECT__is_draw");
s32 ryj__EFFECT__is_draw(u8* p) {
    s32 r = 0;
    if (ryj__EFFECT__get_relative_id(p) == 1 || func_001c8ab0() != 1) {
        u32 m = ((RyjEffectObj*)p)->flags & 0x800000;
        r = m == 0;
    }
    return r;
}
}  // namespace n001dcc60

// ---- 001dccc8 from src/anon/batch_w24.cpp
namespace n001dccc8 {
u32 ppp_transform_box_corners(u32) asm("ppp_transform_box_corners");
s32 dk__Octree__isCulled(void*, u32) asm("dk__Octree__isCulled");
extern u8 D_00352b00 asm("D_00352b00");
// Returns 0 when the effect is hidden (flag 0x1000000) or `flag` is 0; otherwise returns the
// octree cull test result for its bounding box.
s32 ryj__EFFECT__is_visible(RyjEffectObj* p, u8 flag) asm("ryj__EFFECT__is_visible");
s32 ryj__EFFECT__is_visible(RyjEffectObj* p, u8 flag) {
    s32 r = 0;
    if (p->flags & 0x1000000) return 0;
    if (flag) r = dk__Octree__isCulled(&D_00352b00, ppp_transform_box_corners(p->mng));
    return r;
}
}  // namespace n001dccc8

// ---- 001dcd20 manual (gap: set bit 0x1000000)
namespace n001dcd20 {
void func_001dcd20(RyjEffectObj* o) asm("func_001dcd20");
void func_001dcd20(RyjEffectObj* o) { o->flags |= 0x1000000; }
}  // namespace n001dcd20

// ---- 001dcd38 from src/anon/tiny_auto80_queue.cpp
namespace n001dcd38 {
// Effect: returns the id of the effect it is relative to, or 0.
u32 ryj__EFFECT__get_relative_id(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z28ryj__EFFECT__get_relative_idjjjjjjjj");
u32 ryj__EFFECT__get_relative_id(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 ryjEffectObj = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)((RyjEffectObj*)ryjEffectObj)->relative;
    r2 = 0u;
    if (r15 != 0u) {
        r2 = ((RyjEffectObj*)r15)->id;
    }
    return r2;
}
}  // namespace n001dcd38

// ---- 001dcd50 from src/anon/tiny.cpp
namespace n001dcd50 {
void ryj__EFFECT__boot_init_nop(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z26ryj__EFFECT__boot_init_nopjjjj");
void ryj__EFFECT__boot_init_nop(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
}  // namespace n001dcd50

// ---- 001dcd58 from src/anon/tiny.cpp
namespace n001dcd58 {
extern u32 ryj_effect_tex_common_loaded asm("ryj_effect_tex_common_loaded");
void ryj__EFFECT__TexCommonLoaded(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z28ryj__EFFECT__TexCommonLoadedjjjj");
void ryj__EFFECT__TexCommonLoaded(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    u32 v = (u32)((s32)1);
    *(u8*)&ryj_effect_tex_common_loaded = (u8)v;
}
}  // namespace n001dcd58

// ---- 001dcd68 from src/anon/tiny_jal_tail_wrappers.cpp
namespace n001dcd68 {
u32 dpd_setup_and_set_current() asm("_Z25dpd_setup_and_set_currentv");
u32 ryj__EFFECT__TexCommonLoaded() asm("_Z28ryj__EFFECT__TexCommonLoadedv");
// Common effect texture loaded: sets it up and marks it loaded.
u32 ryj__EFFECT__texcommon_read_callback(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z36ryj__EFFECT__texcommon_read_callbackjjjj");
u32 ryj__EFFECT__texcommon_read_callback(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = dpd_setup_and_set_current();
    return ryj__EFFECT__TexCommonLoaded();
}
}  // namespace n001dcd68

// ---- 001dcd88 from src/anon/batch_w6.cpp
namespace n001dcd88 {
void YS__FILE__ReadBack(u32, void*, void (*)(void), u32) asm("YS__FILE__ReadBack");
extern u32 ryj_effect_texcommon_file_name asm("ryj_effect_texcommon_file_name");
extern u8 ryj_effect_texcommon_buf asm("ryj_effect_texcommon_buf");
void ryj__EFFECT__texcommon_read_callback(void) asm("ryj__EFFECT__texcommon_read_callback");
void ryj__EFFECT__load_texcommon(void) asm("ryj__EFFECT__load_texcommon");
void ryj__EFFECT__load_texcommon(void) {
    YS__FILE__ReadBack(ryj_effect_texcommon_file_name, &ryj_effect_texcommon_buf, ryj__EFFECT__texcommon_read_callback, 0);
}
}  // namespace n001dcd88

// ---- 001dcdb8 from src/anon/batch_w1828_nsa.cpp
namespace n001dcdb8 {
struct Obj1dc;
struct Vt1dc { s32 (*f0)(Obj1dc*, s32, s32); };
struct Obj1dc { Vt1dc* vt; };
struct Pair1dc { s32 a; s32 b; };
extern Obj1dc* ryj_effect_allocator asm("ryj_effect_allocator");
extern s32 D_01d5bb04 asm("D_01d5bb04");
extern s32 D_01d5bb08 asm("D_01d5bb08");
extern Pair1dc ryj_effect_list asm("ryj_effect_list");
extern s32 ryj_effect_count asm("ryj_effect_count");
void pppInitPartRender(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, u32 s0, u32 s1, u32 s2, u64 c,
                   u64 d0, u64 d1, u64 d2, u64 d3, u64 d4, u64 d5) asm("pppInitPartRender");
// Sets up the effect system: stores the allocator, allocates the two effect heaps and
// initializes the particle renderer.
void ryj__EFFECT__Init(Obj1dc* o, s32 a, s32 b) asm("ryj__EFFECT__Init");
void ryj__EFFECT__Init(Obj1dc* o, s32 a, s32 b) {
    ryj_effect_allocator = o;
    D_01d5bb04 = o->vt->f0(o, a, 0);
    D_01d5bb08 = ryj_effect_allocator->vt->f0(ryj_effect_allocator, b, 0);
    pppInitPartRender(D_01d5bb04, a, D_01d5bb08, b, 512, 448, 512, 416, 112, 216, 0, 0x800d8, 0x31000070,
                  0x730000007000ULL, 0x19f000001ff0000ULL, 0x5000d, 0, 1);
    Pair1dc* p = &ryj_effect_list;
    p->a = 0;
    p->b = 0;
    ryj_effect_count = 0;
}
}  // namespace n001dcdb8

// ---- 001dced0 from src/anon/batch_w58.cpp
namespace n001dced0 {
struct VObj { void** vt; };
void ryj__EFFECT__free_all(void) asm("ryj__EFFECT__free_all");
void ryj__EFFECT__Monochrome(s32) asm("ryj__EFFECT__Monochrome");
extern VObj* ryj_effect_allocator asm("ryj_effect_allocator");
extern u32 D_01d5bb04 asm("D_01d5bb04");
extern u32 D_01d5bb08 asm("D_01d5bb08");
extern u8 ryj_effect_tex_common_loaded asm("ryj_effect_tex_common_loaded");
// Frees all effects, their two buffers and turns monochrome effect mode off.
void ryj__EFFECT__release_all(void) asm("ryj__EFFECT__release_all");
void ryj__EFFECT__release_all(void) {
    ryj__EFFECT__free_all();
    if (D_01d5bb04) {
        ((void (*)(void*, u32))ryj_effect_allocator->vt[1])(ryj_effect_allocator, D_01d5bb04);
        D_01d5bb04 = 0;
    }
    if (D_01d5bb08) {
        ((void (*)(void*, u32))ryj_effect_allocator->vt[1])(ryj_effect_allocator, D_01d5bb08);
        D_01d5bb08 = 0;
    }
    ryj__EFFECT__Monochrome(0);
    ryj_effect_tex_common_loaded = 0;
}
}  // namespace n001dced0

// ---- 001dcf58 from src/anon/auto80_199_queue.cpp
namespace n001dcf58 {
extern u8 ryj_effect_list asm("ryj_effect_list");
// Frees every effect in the global effect list whose type is `a0`.
void func_001dcf58(u32 a0) asm("_Z13func_001dcf58j");
void func_001dcf58(u32 a0) {
    u32 s1 = a0;
    u32 next;
    u32 a0v = *(u32*)&ryj_effect_list;
    if (a0v == 0) {
        return;
    }

    while (1) {
        u32 type = ((RyjEffectObj*)a0v)->type;
        next = (u32)((RyjEffectObj*)a0v)->next;
        if (type == s1) {
            func_001dc878(a0v);
        }
        if (next != 0) {
            a0v = next;
            continue;
        }
        return;
    }
}
}  // namespace n001dcf58

// ---- 001dcfb0 from src/anon/batch_w13.cpp
namespace n001dcfb0 {
void func_001dc878(void*) asm("func_001dc878");
extern u8* ryj_effect_list asm("ryj_effect_list");
// Frees every effect in the list.
void ryj__EFFECT__free_all(void) asm("ryj__EFFECT__free_all");
void ryj__EFFECT__free_all(void) {
    u8* p = ryj_effect_list;
    while (p) {
        u8* n = (u8*)((RyjEffectObj*)p)->next;
        func_001dc878(p);
        p = n;
    }
}
}  // namespace n001dcfb0

// ---- 001dcff0 from src/anon/auto80_199_queue.cpp
namespace n001dcff0 {
// Creates and starts an effect: allocates it, finds its effect data and starts it with
// speed/time `a5`.
u32 func_001dcff0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, f32 a5) asm("_Z13func_001dcff0jjjjjf");
u32 func_001dcff0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, f32 a5) {
    f32 f20 = a5;
    u32 s4 = a0;
    u32 s1 = a2;
    u32 s2 = a3;
    u32 s3 = a1;
    u32 s5 = a4;

    u32 result = ryj__EFFECT__operator_new(56);
    ryj__EFFECT__EFFECT(result, s1, s2);
    ryj__EFFECT__find_data(result, s4, s3, s5);
    ryj__EFFECT__start(result, f20);
    return result;
}
}  // namespace n001dcff0

// ---- 001dd098 from src/anon/auto80_199_queue.cpp
namespace n001dd098 {
// Creates and starts an effect from given effect data: allocates it, sets the data and
// starts it with speed/time `a5`.
u32 func_001dd098(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, f32 a5) asm("_Z13func_001dd098jjjjjf");
u32 func_001dd098(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, f32 a5) {
    f32 f20 = a5;
    u32 s4 = a0;
    u32 s1 = a2;
    u32 s2 = a3;
    u32 s3 = a1;
    u32 s5 = a4;

    u32 result = ryj__EFFECT__operator_new(56);
    ryj__EFFECT__EFFECT(result, s1, s2);
    ryj__EFFECT__set_data(result, s4, s3, s5);
    ryj__EFFECT__start(result, f20);
    return result;
}
}  // namespace n001dd098

// ---- 001dd140 from src/anon/auto80_199_queue.cpp
namespace n001dd140 {
// Creates and starts an effect object bound to the given effect data.
u32 func_001dd140(u32 a0) asm("_Z13func_001dd140j");
u32 func_001dd140(u32 dataArg) {
    u32 data = dataArg;
    u32 ryjEffectObj = ryj__EFFECT__operator_new(56);
    ryj__EFFECT__EFFECT(ryjEffectObj, 1, 4);
    ((RyjEffectObj*)ryjEffectObj)->data = data;
    ryj__EFFECT__start(ryjEffectObj, 0.0f);
    return ryjEffectObj;
}
}  // namespace n001dd140

// ---- 001dd198 from src/anon/tiny_wrappers_more.cpp
namespace n001dd198 {
u32 ppp_set_pause(u32, u32, u32, u32) asm("_Z13ppp_set_pausejjjj");
u32 ryj__EFFECT__set_pause(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22ryj__EFFECT__set_pausejjjj");
u32 ryj__EFFECT__set_pause(u32 a0, u32 a1, u32 a2, u32 a3) {
    return ppp_set_pause(((u32)(a0) & 0xffu), a1, a2, a3);
}
}  // namespace n001dd198

// ---- 001dd1b0 from src/anon/tiny.cpp
namespace n001dd1b0 {
void pppSetFogParam(void*) asm("_Z14pppSetFogParamPv");
void ryj__EFFECT__SetFogRange(BD_VALUE* bd) asm("_Z24ryj__EFFECT__SetFogRangeP8BD_VALUE");
void ryj__EFFECT__SetFogRange(BD_VALUE* bd) { pppSetFogParam(bd); }
}  // namespace n001dd1b0

// ---- 001dd1c8 from src/anon/tiny_wrappers_more.cpp
namespace n001dd1c8 {
u32 pppSetFogColor(u32, u32, u32, u32) asm("_Z14pppSetFogColorjjjj");
u32 ryj__EFFECT__SetFogColor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z24ryj__EFFECT__SetFogColorjjjj");
u32 ryj__EFFECT__SetFogColor(u32 a0, u32 a1, u32 a2, u32 a3) {
    return pppSetFogColor(((u32)(a0) & 0xffu), ((u32)(a1) & 0xffu), ((u32)(a2) & 0xffu), a3);
}
}  // namespace n001dd1c8

// ---- 001dd1e8 from src/anon/tiny_wrappers_more.cpp
namespace n001dd1e8 {
u32 pppSetFogClamp(u32, u32, u32, u32) asm("_Z14pppSetFogClampjjjj");
u32 ryj__EFFECT__SetFogClamp(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z24ryj__EFFECT__SetFogClampjjjj");
u32 ryj__EFFECT__SetFogClamp(u32 a0, u32 a1, u32 a2, u32 a3) {
    return pppSetFogClamp(((u32)(a0) & 0xffu), ((u32)(a1) & 0xffu), a2, a3);
}
}  // namespace n001dd1e8

// ---- 001dd208 from src/anon/tiny_wrappers_more.cpp
namespace n001dd208 {
u32 pppSetMonochrome(u32, u32, u32, u32) asm("_Z16pppSetMonochromejjjj");
u32 ryj__EFFECT__Monochrome(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23ryj__EFFECT__Monochromejjjj");
u32 ryj__EFFECT__Monochrome(u32 a0, u32 a1, u32 a2, u32 a3) {
    return pppSetMonochrome(((u32)(a0) & 0xffu), a1, a2, a3);
}
}  // namespace n001dd208

// ---- 001dd220 manual (gap: effect count, allocator, next/prev in the list)
namespace n001dd220 {
typedef RyjEffectObj EFF;  // next at 0x28
extern EFF* ryj_effect_list[2] asm("ryj_effect_list");
extern s32 ryj_effect_count asm("ryj_effect_count");
extern void* ryj_effect_allocator asm("ryj_effect_allocator");
s32 func_001dd220(void) asm("func_001dd220");
s32 func_001dd220(void) { return ryj_effect_count; }
void* func_001dd230(void) asm("func_001dd230");
void* func_001dd230(void) { return ryj_effect_allocator; }
// Returns the effect after the given one in the effect list, wrapping to the start.
EFF* func_001dd240(EFF* e) asm("func_001dd240");
EFF* func_001dd240(EFF* e) {
    if (!e) e = ryj_effect_list[0];
    EFF* h = ryj_effect_list[0];
    e = e->next;
    if (!e) e = h;
    return e;
}
// 0x1dd268: the entry before e in the list (count - 1 steps forward, wrapping at the end).
EFF* func_001dd268(EFF* e) asm("func_001dd268");
EFF* func_001dd268(EFF* e) {
    EFF* p;
    if (!e) p = ryj_effect_list[0];
    else p = e;
    for (s32 i = 0; i < ryj_effect_count - 1; i++) {
        EFF* h = ryj_effect_list[0];
        p = p->next;
        if (!p) p = h;
    }
    return p;
}
}  // namespace n001dd220
