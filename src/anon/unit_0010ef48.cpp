/*
 * System overview: action choice for party members.
 * What it does in the game: kn_friend_choose_action and two variants pick a party member's next
 *   action from its personality action table, avoiding repeats, and return the action index.
 * Connections: kn::FriendPersonality and kn_friend_get_repeated_action.
 */
// Linked unit 0x0010ef48-0x0010f338 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "../tozawa/cmenu_top.hpp"
#include <stdarg.h>
#include "../naka/libkn/friend.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../../src/common/types.h"
extern "C" float fabsf(float);
#include "tiny_auto80_solver_structs.hpp"

// 0010ef48 (was src/anon/batch_w3726_gnsa_nogcse.cpp)
// shared by the functions below (was copied into each namespace)
struct E1882;
struct E1882 { u32 flags; u32 ptr; s32 delta; u8 pad[24]; };

// shared by the functions below (was copied into each namespace)
struct C1882;
struct L1882;
struct M1882;
struct S1882;
struct C1882 { void* vt; };
struct L1882 { u8 b[32]; };
struct M1882 { u8 b[16]; };
struct S1882 { u8 pad[2912]; C1882* obj; u8 pad2[24]; u32 f2940; };

namespace n0010ef48 {
typedef s32 (*Fn1882)(C1882*, E1882*, void*, void*, s32);
s32 kn__FriendPersonality__getActionTblSize(C1882*) asm("kn__FriendPersonality__getActionTblSize");
E1882* kn__FriendPersonality__getActionTable(C1882*) asm("kn__FriendPersonality__getActionTable");
void func_00190128(L1882*) asm("func_00190128");
E1882* kn_friend_get_repeated_action(S1882*) asm("kn_friend_get_repeated_action");
// Chooses a party member's next action from its personality action table, avoiding
// repeats. Returns the action index.
/*TARGET 0010ef48*/
s32 kn_friend_choose_action(S1882* self) asm("kn_friend_choose_action");
s32 kn_friend_choose_action(S1882* self) {
    s32 i = 0;
    s32 r = 0;
    s32 n = kn__FriendPersonality__getActionTblSize(self->obj);
    E1882* e = kn__FriendPersonality__getActionTable(self->obj);
    L1882 l;
    M1882 m;
    func_00190128(&l);
    s32 f = self->f2940;
    self->f2940 = f & ~4;
    s32 had = (f >> 2) & 1;
    E1882* skip = kn_friend_get_repeated_action(self);
    for (; i < n; i++, e++) {
        u32 ptr = e->ptr;
        if (!ptr) continue;
        if (!(e->flags & 2)) continue;
        if (skip == e) continue;
        s32 d = e->delta;
        Fn1882 f; C1882* o;
        if ((bool)(d & 1)) { o = self->obj; u32 idx = ptr >> 2 << 2; u8* ao = (u8*)o + (d >> 1); f = *(Fn1882*)(idx + *(u32*)ao); }
        else { o = self->obj; f = (Fn1882)ptr; }
        if (f((C1882*)((u8*)o + (e->delta >> 1)), e, &l, &m, 1)) { r = 1; break; }
    }
    if (had) self->f2940 |= 4;
    return r;
}
}  // namespace n0010ef48


// 0010f098 (was gap): same as 0x10ef48, for actions with flag 0x10
namespace g0010f098 {
typedef s32 (*Fn1882)(C1882*, E1882*, void*, void*, s32);
s32 kn__FriendPersonality__getActionTblSize(C1882*) asm("kn__FriendPersonality__getActionTblSize");
E1882* kn__FriendPersonality__getActionTable(C1882*) asm("kn__FriendPersonality__getActionTable");
void func_00190128(L1882*) asm("func_00190128");
E1882* kn_friend_get_repeated_action(S1882*) asm("kn_friend_get_repeated_action");
// Chooses a party member's next action from its personality action table (another
// variant). Returns the action index.
s32 func_0010f098(S1882* self) asm("func_0010f098");
s32 func_0010f098(S1882* self) {
    s32 i = 0;
    s32 r = 0;
    s32 n = kn__FriendPersonality__getActionTblSize(self->obj);
    E1882* e = kn__FriendPersonality__getActionTable(self->obj);
    L1882 l;
    M1882 m;
    func_00190128(&l);
    s32 f = self->f2940;
    self->f2940 = f & ~4;
    s32 had = (f >> 2) & 1;
    E1882* skip = kn_friend_get_repeated_action(self);
    for (; i < n; i++, e++) {
        u32 ptr = e->ptr;
        if (!ptr) continue;
        if (!(e->flags & 0x10)) continue;
        if (skip == e) continue;
        s32 d = e->delta;
        Fn1882 f; C1882* o;
        if ((bool)(d & 1)) { o = self->obj; u32 idx = ptr >> 2 << 2; u8* ao = (u8*)o + (d >> 1); f = *(Fn1882*)(idx + *(u32*)ao); }
        else { o = self->obj; f = (Fn1882)ptr; }
        if (f((C1882*)((u8*)o + (e->delta >> 1)), e, &l, &m, 1)) { r = 1; break; }
    }
    if (had) self->f2940 |= 4;
    return r;
}
}  // namespace g0010f098

// 0010f1e8 (was gap): same as 0x10ef48, for actions with flag 0x20
namespace g0010f1e8 {
typedef s32 (*Fn1882)(C1882*, E1882*, void*, void*, s32);
s32 kn__FriendPersonality__getActionTblSize(C1882*) asm("kn__FriendPersonality__getActionTblSize");
E1882* kn__FriendPersonality__getActionTable(C1882*) asm("kn__FriendPersonality__getActionTable");
void func_00190128(L1882*) asm("func_00190128");
E1882* kn_friend_get_repeated_action(S1882*) asm("kn_friend_get_repeated_action");
// Chooses a party member's next action from its personality action table (variant).
// Returns the action index.
s32 func_0010f1e8(S1882* self) asm("func_0010f1e8");
s32 func_0010f1e8(S1882* self) {
    s32 i = 0;
    s32 r = 0;
    s32 n = kn__FriendPersonality__getActionTblSize(self->obj);
    E1882* e = kn__FriendPersonality__getActionTable(self->obj);
    L1882 l;
    M1882 m;
    func_00190128(&l);
    s32 f = self->f2940;
    self->f2940 = f & ~4;
    s32 had = (f >> 2) & 1;
    E1882* skip = kn_friend_get_repeated_action(self);
    for (; i < n; i++, e++) {
        u32 ptr = e->ptr;
        if (!ptr) continue;
        if (!(e->flags & 0x20)) continue;
        if (skip == e) continue;
        s32 d = e->delta;
        Fn1882 f; C1882* o;
        if ((bool)(d & 1)) { o = self->obj; u32 idx = ptr >> 2 << 2; u8* ao = (u8*)o + (d >> 1); f = *(Fn1882*)(idx + *(u32*)ao); }
        else { o = self->obj; f = (Fn1882)ptr; }
        if (f((C1882*)((u8*)o + (e->delta >> 1)), e, &l, &m, 1)) { r = 1; break; }
    }
    if (had) self->f2940 |= 4;
    return r;
}
}  // namespace g0010f1e8
