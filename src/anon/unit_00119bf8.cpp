/*
 * System overview: Genie's party member AI (kn::Genie, a kn::FriendPersonality).
 * What it does in the game: the constructors build the base friend personality and set Genie's
 *   vtables; the destructors restore them; one command uses a potion on the player (the check form
 *   only targets the player at 25% HP or less); changeForm switches his form and swaps the matching
 *   model parts and summon id; getLimitCommand returns his limit command for the form.
 * Connections: kn::FriendPersonality / kn::Friend (the shared party AI, unit_0010d900.cpp and
 *   neighbours); kn_genie_limit_command_table is probably a vtable.
 */
#include "../common/types.h"
#include "tiny_auto80_solver_structs.hpp"
#include "../kn/fvector.hpp"
#include "tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../kn/fmatrix.hpp"
#include <stddef.h>

// kn::Genie (a kn::FriendPersonality with its own vtables).
struct KnGenie {
    u32 vt;          // 0x00 kn_genie_vtable
    u32 owner;       // 0x04 object handed to func_00194108 / func_001940f0
    u32 field_8;     // 0x08
    u32 field_c;     // 0x0c set to 2 by the constructor
    u32 vt2;         // 0x10 D_00347728
    s32 form;        // 0x14 current form (kn__Genie__changeForm)
};
typedef char check_KnGenie_vt2[(offsetof(KnGenie, vt2) == 0x10) ? 1 : -1];
typedef char check_KnGenie_form[(offsetof(KnGenie, form) == 0x14) ? 1 : -1];

// ---- 00119bf8 gap: C2 copy of the ctor after it
namespace n00119bf8 {
extern u8 D_00340000 asm("D_00340000");
extern u8 D_00347728 asm("D_00347728");
extern u8 kn_genie_vtable asm("kn_genie_vtable");
void kn__FriendPersonality__FriendPersonality_base(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z45kn__FriendPersonality__FriendPersonality_basejjjjjjjj");
// Genie party AI constructor: builds the base friend personality and sets Genie's action
// tables.
u32 func_00119bf8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("func_00119bf8");
u32 func_00119bf8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r16 = a0;
    u32 result = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__FriendPersonality_base)(a0, a1, a2, a3, a4, a5, a6, a7);
    u32 r15 = (u32)&D_00347728;
    u32 r14 = (u32)&D_00340000;
    ((volatile KnGenie*)r16)->vt2 = r15;
    r14 = (u32)&kn_genie_vtable;
    *(u32*)r16 = r14;
    ((volatile KnGenie*)r16)->field_c = 2;
    return result;
}
}  // namespace n00119bf8

// ---- 00119c40 from src/anon/tiny_auto80_solver.cpp
namespace n00119c40 {
extern u8 D_00340000 asm("D_00340000");
extern u8 D_00347728 asm("D_00347728");
extern u8 kn_genie_vtable asm("kn_genie_vtable");
void kn__FriendPersonality__FriendPersonality_base(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z45kn__FriendPersonality__FriendPersonality_basejjjjjjjj");
u32 kn__Genie__Genie(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z16kn__Genie__Geniejjjjjjjj");
struct Obj { void* vt; u32 x4, x8, xc; void* vt2; };
// Genie ally constructor body: builds the base personality and sets his vtable.
u32 kn__Genie__Genie(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__FriendPersonality_base)(a0, a1, a2, a3, a4, a5, a6, a7);
    Obj* o = (Obj*)a0;
    o->vt = &kn_genie_vtable;
    o->xc = 2;
    o->vt2 = &D_00347728;
    return r;
}
}  // namespace n00119c40

// ---- 00119c88 from src/anon/batch_w7.cpp
namespace n00119c88 {
u32 YS__SUMMON__get_current_tink_msg(void) asm("YS__SUMMON__get_current_tink_msg");
void kn__Genie__changeForm(u32, u32) asm("kn__Genie__changeForm");
void kn_genie_change_form_by_summon(u32 a0) asm("kn_genie_change_form_by_summon");
void kn_genie_change_form_by_summon(u32 a0) {
    kn__Genie__changeForm(a0, YS__SUMMON__get_current_tink_msg());
}
}  // namespace n00119c88

// ---- 00119cb8 gap: D2 copy of the dtor after it
namespace n00119cb8 {
u32 kn__FriendPersonality__dtor_base(u32, u32, u32, u32) asm("_Z32kn__FriendPersonality__dtor_basejjjj");
extern u8 kn_genie_vtable asm("kn_genie_vtable");
// Puts back Genie's vtable (probably part of his destructor).
u32 func_00119cb8(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_00119cb8");
u32 func_00119cb8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&kn_genie_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r15;
    u32 (*fp_call4_00113668)(u32, u32, u32, u32) = kn__FriendPersonality__dtor_base;
    r2 = fp_call4_00113668(r4, r5, r6, r7);
    return r2;
}
}  // namespace n00119cb8

// ---- 00119ce0 from src/anon/tiny_auto80_fptr4.cpp
namespace n00119ce0 {
u32 kn__FriendPersonality__dtor_base(u32, u32, u32, u32) asm("_Z32kn__FriendPersonality__dtor_basejjjj");
extern u8 kn_genie_vtable asm("kn_genie_vtable");
// Genie destructor: restores the Genie vtable and runs the friend personality destructor.
u32 kn__Genie__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z15kn__Genie__dtorjjjj");
u32 kn__Genie__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&kn_genie_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r15;
    u32 (*fp_call4_00113668)(u32, u32, u32, u32) = kn__FriendPersonality__dtor_base;
    r2 = fp_call4_00113668(r4, r5, r6, r7);
    return r2;
}
}  // namespace n00119ce0

// ---- 00119d08 from src/anon/batch_w22.cpp
namespace n00119d08 {
extern u32 kn_genie_vtable asm("kn_genie_vtable");
void kn__FriendPersonality__dtor_base(void*) asm("kn__FriendPersonality__dtor_base");
void func_00105110(void*) asm("func_00105110");
// Genie personality destructor.
void kn__Genie__deletingDtor(void** p) asm("kn__Genie__deletingDtor");
void kn__Genie__deletingDtor(void** p) {
    *p = &kn_genie_vtable;
    kn__FriendPersonality__dtor_base(p);
    func_00105110(p);
}
}  // namespace n00119d08

// ---- 00119d40 gap: script callback (table 0x347728)
namespace n00119d40 {
void kn__Friend__followPlayer(u32) asm("kn__Friend__followPlayer");
u32 func_00119d40(u32* a0, u32 a1, u32* a2, u32* a3, u8 t0) asm("func_00119d40");
u32 func_00119d40(u32* a0, u32 a1, u32* a2, u32* a3, u8 t0) {
    if (!t0) kn__Friend__followPlayer(a0[1]);
    return 1;
}
}  // namespace n00119d40

// ---- 00119d70 from src/anon/batch_w249.cpp
namespace n00119d70 {
void func_00190128(u32*) asm("func_00190128");
void* func_00111e38(s32) asm("func_00111e38");
s32 kn__Friend__checkHpRatio(void*, f32) asm("kn__Friend__checkHpRatio");
u32 func_00190140(u32*) asm("func_00190140");
void func_00190878(u32*, void*, s32) asm("func_00190878");
void kn__Friend__setCommandItem(u32, s32, void*, s32) asm("kn__Friend__setCommandItem");
static inline __attribute__((always_inline)) u8 valid(u32* t) {
    u8 ok = 0;
    if (func_00190140(t)) ok = *t != 0;
    return ok;
}
// Genie potion command. With `t0` set it checks: clears `*a3` and targets the player if
// the player's HP is at or below 25%; returns 1 only if a target is set. Otherwise it
// uses item command 1 on the player and returns 1.
u32 kn__Genie__potion(u32* a0, u32 a1, u32* a2, u32* a3, u8 t0) asm("kn__Genie__potion");
u32 kn__Genie__potion(u32* a0, u32 a1, u32* a2, u32* a3, u8 t0) {
    if (t0) {
        *a3 = 0;
        func_00190128(a2);
        void* p = func_00111e38(0);
        if (kn__Friend__checkHpRatio(p, 0.25f)) {
            if (!valid(a2)) func_00190878(a2, p, 0);
        }
        if (valid(a2)) goto one;
        return 0;
    } else {
        kn__Friend__setCommandItem(a0[1], 1, func_00111e38(0), 0);
        goto one;
    }
one:
    return 1;
}
}  // namespace n00119d70

// ---- 00119e60 from src/anon/batch_wcx.cpp
namespace n00119e60 {
struct E6 { s16 a, b, c; };
extern E6 kn_genie_limit_command_table[6] asm("kn_genie_limit_command_table");
void func_00194108(u32, s16) asm("func_00194108");
void func_001940f0(u32, s16) asm("func_001940f0");
void YS__SUMMON__set_tink_id(s32) asm("YS__SUMMON__set_tink_id");
// Genie: changes his form and swaps the matching model parts and summon id.
void kn__Genie__changeForm(KnGenie* p, s32 v) asm("kn__Genie__changeForm");
void kn__Genie__changeForm(KnGenie* p, s32 v)
{
    p->form = v;
    s32 i;
    for (i = 0; i < 6; i++) func_00194108(p->owner, kn_genie_limit_command_table[i].c);
    for (i = 0; i < 6; i++)
        if (p->form == kn_genie_limit_command_table[i].a) { func_001940f0(p->owner, kn_genie_limit_command_table[i].c); break; }
    YS__SUMMON__set_tink_id(i + 1);
}
}  // namespace n00119e60

// ---- 00119f08 from src/anon/batch_w1670.cpp
namespace n00119f08 {
struct E6_347770 { s16 key; s16 val; s16 pad; };
extern E6_347770 kn_genie_limit_command_table[6] asm("kn_genie_limit_command_table");
// Returns Genie's limit command for his current form.
s32 kn__Genie__getLimitCommand(KnGenie* p) asm("kn__Genie__getLimitCommand");
s32 kn__Genie__getLimitCommand(KnGenie* p) {
    E6_347770* e = kn_genie_limit_command_table;
    do {
        if (p->form == e->key) return e->val;
        e++;
    } while ((s32)e < (s32)(kn_genie_limit_command_table + 6));
    return 0;
}
}  // namespace n00119f08

