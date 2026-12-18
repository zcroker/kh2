/*
 * System overview: battle trap functions (script calls for attacks and limits).
 * What it does in the game: built-in functions that object scripts call during battle: create or
 * copy an attack, set its line, position, hit mark and reaction command, strike; make an enemy
 * take small or blow damage or reflect; start limit cameras and limit effects; set magic MP cost;
 * allocate teamwork state; set hitback.
 * Main functions: YS::trap_attack_dup/set_line/set_rc/strike, YS::trap_enemy_exec_damage_small/
 * exec_damage_blow/exec_reflect/count_damager, YS::trap_limit_camera_start,
 * YS::trap_limit_effect_start(_bind/_pos), YS::trap_magic_set_cost, YS::trap_teamwork_alloc.
 * Connections: YS::ATTACK and YS::ATTACK_MAGIC, YS::BTLOBJ damage, YS::DAMAGE, YS::LIMIT,
 * YS::ENEMY::Each; other trap functions are in unit_0016d2e0.cpp.
 */
#include "../common/types.h"
#include "../yasui/libys/attack.hpp"
#include "../yasui/libys/battlereport.hpp"
#include "../yasui/libys/progress.hpp"
#include "../kn/fvector.hpp"
#include "tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include <stdarg.h>
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "unit_0018f140_structs.hpp"

// YS battle traps (0x18f140-0x1900d0): script traps for attack, damage, magic, limit and summon objects.
// Linked unit; trap table .data at 0x34ef30 (98 entries). The local static of 0x18f940 (guard 0x1c60cf0,
// vector 0x1c60d00) stays extern, its __tcf_0 (0x1900c8) is written as a plain empty function.

static inline bool trap_bit_test(u32 v, u32 m) { return (v & m) != 0; }

// ---- 0018f140 (gap trap, written)
extern u32 D_0034e948_g asm("ys_player");
extern u32 D_0034d8a0_g asm("D_0034d8a0");
namespace n0018f140 {
u32 tgt_is_exist(u8*) asm("_ZNK2YS6TARGET8is_existEv");
void tgt_set(u8*, s32, u8*) asm("YS__TARGET__search_by_kind");
// Script built-in: gets the target of a trap's owner, setting it when needed.
void func_0018f140(BD_VALUE* bd) asm("func_0018f140");
void func_0018f140(BD_VALUE* bd) {
    YsBtlObj* o = ((YsTrapRef*)bd[0].p)->obj;
    u8* t = o->target;
    if (!tgt_is_exist(t)) {
        if (o->flags_588 & 0x10) {
            if (((YsTarget*)t)->id != 3) tgt_set(t, 2, (u8*)((YsTrapRef*)bd[0].p)->obj);
        }
    }
    bd[0].p = t;
}
}  // namespace n0018f140

// ---- 0018f1c0 from src/ys/traps.cpp
namespace n0018f1c0 {
extern void YS_PIERROT_set_sheet(void*, s32) asm("_ZN2YS7PIERROT9set_sheetEi");
void trap_btlobj_set_sheet(BD_VALUE* bd) asm("_ZN2YS21trap_btlobj_set_sheetEP8BD_VALUE");
void trap_btlobj_set_sheet(BD_VALUE* bd) {
    YS_PIERROT_set_sheet(((YsTrapRef*)bd->i)->obj, bd[1].i);
}
}  // namespace n0018f1c0

// ---- 0018f1e0 from src/anon/tiny_wrappers_more.cpp
namespace n0018f1e0 {
u32 YS__PIERROT__dup_sheet(u32, u32, u32, u32) asm("_Z22YS__PIERROT__dup_sheetjjjj");
u32 func_0018f1e0(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_0018f1e0jjjj");
u32 func_0018f1e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS__PIERROT__dup_sheet((u32)((YsTrapRef*)*(u32*)a0)->obj, ((u32)(*(u32*)((u32)(a0) + 4u))), a2, a3);
}
}  // namespace n0018f1e0

// ---- 0018f200 (gap trap, written)
namespace n0018f200 {
void func_0018f200(BD_VALUE* bd) asm("func_0018f200");
void func_0018f200(BD_VALUE* bd) {
    bd[0].p = ((YsTrapRef*)bd[0].p)->obj->lockon + 4;
}
}  // namespace n0018f200

// ---- 0018f218 from src/anon/batch_w10.cpp
namespace n0018f218 {
void func_0018f218(u8* p) asm("func_0018f218");
void func_0018f218(u8* p) {
    void* o = (*(YsTrapRef**)p)->obj;
    (*(void (**)(void*, void*))(*(u8**)o + 104))(o, ((BD_VALUE*)p)[1].p);
}
}  // namespace n0018f218

// ---- 0018f248 from src/anon/batch_w19.cpp
namespace n0018f248 {
void YS__BTLOBJ__exec_damage_blow(u32, u32, u32, u32, f32, f32) asm("YS__BTLOBJ__exec_damage_blow");
struct Args18 { u32* a; u32 b, c, d; f32 e, f; };
void YS__trap_enemy_exec_damage_blow(Args18* p) asm("YS__trap_enemy_exec_damage_blow");
void YS__trap_enemy_exec_damage_blow(Args18* p) {
    u32 b = p->b;
    YS__BTLOBJ__exec_damage_blow(p->a[1], b, p->c, p->d, p->e, p->f);
}
}  // namespace n0018f248

// ---- 0018f280 (gap trap, written)
namespace n0018f280 {
void YS__BTLOBJ__exec_damage_large(void*, s32, f32) asm("YS__BTLOBJ__exec_damage_large");
// Script call: plays a large damage reaction on an object.
void func_0018f280(BD_VALUE* bd) asm("func_0018f280");
void func_0018f280(BD_VALUE* bd) {
    void* o = ((YsTrapRef*)bd[0].p)->obj;
    s32 i = bd[1].i;
    YS__BTLOBJ__exec_damage_large(o, i, bd[2].f);
}
}  // namespace n0018f280

// ---- 0018f2a8 from src/anon/batch_w5.cpp
namespace n0018f2a8 {
struct Obj18f { u32 pad; s32 id; };
void YS__BTLOBJ__exec_damage_small(s32, s32, f32) asm("YS__BTLOBJ__exec_damage_small");
// Script call: plays a small damage reaction on an enemy.
void YS__trap_enemy_exec_damage_small(BD_VALUE* bd) asm("YS__trap_enemy_exec_damage_small");
void YS__trap_enemy_exec_damage_small(BD_VALUE* bd) {
    Obj18f* o = (Obj18f*)bd[0].p;
    s32 i = bd[1].i;
    s32 id = o->id;
    YS__BTLOBJ__exec_damage_small(id, i, bd[2].f);
}
}  // namespace n0018f2a8

// ---- 0018f2d0 from src/anon/batch_w1.cpp
namespace n0018f2d0 {
void ys_btlobj_set_hitback_mark(void*, s32, f32) asm("ys_btlobj_set_hitback_mark");
// Script call: sets an object's hit-back mark.
void ys_trap_set_hitback(BD_VALUE* bd) asm("ys_trap_set_hitback");
void ys_trap_set_hitback(BD_VALUE* bd) {
    void* o = ((YsTrapRef*)bd[0].p)->obj;
    s32 i = bd[1].i;
    ys_btlobj_set_hitback_mark(o, i, bd[2].f);
}
}  // namespace n0018f2d0

// ---- 0018f2f8 from src/anon/tiny_jal_wrappers_flex.cpp
namespace n0018f2f8 {
u32 YS__ENEMY__Each(u32, u32, u32, u32) asm("_Z15YS__ENEMY__Eachjjjj");
// Script call: steps to the next enemy in the enemy list and stores it back in the argument slot.
u32 func_0018f2f8(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_0018f2f8jjjj");
u32 func_0018f2f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r16 = 0u;
    r16 = r4;
    r4 = *(u32*)((u32)r4 + (s32)(0));
    r2 = YS__ENEMY__Each(r4, r5, r6, r7);
    *(u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}
}  // namespace n0018f2f8

// ---- 0018f328 (gap trap, written)
namespace n0018f328 {
void func_0018f328(BD_VALUE* bd) asm("func_0018f328");
void func_0018f328(BD_VALUE* bd) {
    bd[0].i = trap_bit_test(((YsTrapRef*)bd[0].p)->obj->flags_160, 0x200);
}
}  // namespace n0018f328

// ---- 0018f348 from src/anon/tiny_jal_wrappers_flex.cpp
namespace n0018f348 {
u32 YS__BTLOBJ__is_damage_motion(u32, u32, u32, u32) asm("_Z28YS__BTLOBJ__is_damage_motionjjjj");
// Script call adapter: asks whether the object is playing a damage (hit reaction) motion
// and writes the answer back.
u32 func_0018f348(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_0018f348jjjj");
u32 func_0018f348(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r16 = r4;
    r15 = *(u32*)((u32)r4 + (s32)(0));
    r4 = (u32)((YsTrapRef*)r15)->obj;
    r2 = YS__BTLOBJ__is_damage_motion(r4, r5, r6, r7);
    *(u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}
}  // namespace n0018f348

// ---- 0018f378 (gap trap, written)
namespace n0018f378 {
void func_0018f378(BD_VALUE* bd) asm("func_0018f378");
void func_0018f378(BD_VALUE* bd) {
}
}  // namespace n0018f378

// ---- 0018f380 from src/anon/tiny_jal_wrappers_flex.cpp
namespace n0018f380 {
u32 YS__ENEMY__GetLastAttacker(u32, u32, u32, u32) asm("_Z26YS__ENEMY__GetLastAttackerjjjj");
// Script call: returns the last object that hit the enemy.
u32 func_0018f380(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_0018f380jjjj");
u32 func_0018f380(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r16 = 0u;
    r16 = r4;
    r2 = YS__ENEMY__GetLastAttacker(r4, r5, r6, r7);
    *(u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}
}  // namespace n0018f380

// ---- 0018f3a8 from src/anon/batch_w37.cpp
namespace n0018f3a8 {
void* YS__ENEMY__Each(void*) asm("YS__ENEMY__Each");
s32 YS__BTLOBJ__is_damage_motion(void*) asm("YS__BTLOBJ__is_damage_motion");
// Script trap: writes to `out` the number of enemies currently in a damage motion.
void YS__trap_enemy_count_damager(s32* out) asm("YS__trap_enemy_count_damager");
void YS__trap_enemy_count_damager(s32* out) {
    void* v = 0;
    s32 n = 0;
    while ((v = YS__ENEMY__Each(v)) != 0) {
        if (YS__BTLOBJ__is_damage_motion(v)) n++;
    }
    *out = n;
}
}  // namespace n0018f3a8

// ---- 0018f410 (gap trap, written)
namespace n0018f410 {
void func_0018f410(BD_VALUE* bd) asm("func_0018f410");
void func_0018f410(BD_VALUE* bd) {
    U18F_AF4(((YsTrapRef*)bd[0].p)->obj) = bd[1].f;
}
}  // namespace n0018f410

// ---- 0018f428 from src/anon/tiny_auto80_queue.cpp
namespace n0018f428 {
u32 YS__OBJ__is_exist(...) asm("YS__OBJ__is_exist");
// Script call: returns the object linked to a trap object, falling back to a default
// object when it no longer exists.
void func_0018f428(u32 a0) asm("_Z13func_0018f428j");
void func_0018f428(u32 a0) {
    u32 s1 = a0;
    u32 trapRef = *(u32*)((u32)a0 + (s32)(0));
    YsBtlObj* obj = ((YsTrapRef*)trapRef)->obj;
    u32 s0 = (u32)obj->field_ae4;
    if (YS__OBJ__is_exist(s0) != 0u) {
        *(u32*)((u32)s1 + (s32)(0)) = s0;
        return;
    }
    s0 = D_0034e948_g;
    *(u32*)((u32)s1 + (s32)(0)) = s0;
}
}  // namespace n0018f428

// ---- 0018f478 from src/anon/tiny_wrappers_imp.cpp
namespace n0018f478 {
u32 YS__PIERROT__set_attacker(u32, u32, u32, u32) asm("_Z25YS__PIERROT__set_attackerjjjj");
// Script call: calls the pierrot set_attacker on the first object with the second object (probably
// makes the second object its attacker).
u32 func_0018f478(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_0018f478jjjj");
u32 func_0018f478(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r14 = 0u, r15 = 0u;
    r14 = *(u32*)((u32)r4 + (s32)(4));
    r15 = *(u32*)((u32)r4 + (s32)(0));
    r5 = (u32)((YsTrapRef*)r14)->obj;
    r4 = (u32)((YsTrapRef*)r15)->obj;
    return YS__PIERROT__set_attacker(r4, r5, r6, r7);
}
}  // namespace n0018f478

// ---- 0018f4a0 (gap trap, written)
namespace n0018f4a0 {
void func_0018f4a0(BD_VALUE* bd) asm("func_0018f4a0");
void func_0018f4a0(BD_VALUE* bd) {
    bd[0].i = ((YsObj18f4a0*)bd[0].p)->field_26;
}
}  // namespace n0018f4a0

// ---- 0018f4b0 (gap trap, written)
namespace n0018f4b0 {
void func_0018f4b0(BD_VALUE* bd) asm("func_0018f4b0");
void func_0018f4b0(BD_VALUE* bd) {
    bd[0].i = ((YsObj18f4a0*)bd[0].p)->field_27;
}
}  // namespace n0018f4b0

// ---- 0018f4c0 from src/anon/tiny_auto80_queue.cpp
namespace n0018f4c0 {
u32 func_0018ca48(...) asm("func_0018ca48");
// Script built-in: writes 0 if func_0018ca48 of the object's field_26 is below 2, else 1.
void func_0018f4c0(u32 a0) asm("_Z13func_0018f4c0j");
void func_0018f4c0(u32 a0) {
    u32 s0 = a0;
    u32 t7 = *(u32*)((u32)a0 + (s32)(0));
    u32 v0 = func_0018ca48(((YsObj18f4a0*)t7)->field_26);
    if ((u32)(v0 < 2u) != 0u) {
        *(u32*)((u32)s0 + (s32)(0)) = 0u;
    } else {
        *(u32*)((u32)s0 + (s32)(0)) = 1u;
    }
}
}  // namespace n0018f4c0

// ---- 0018f508 (gap trap, written)
namespace n0018f508 {
void func_0018f508(BD_VALUE* bd) asm("func_0018f508");
void func_0018f508(BD_VALUE* bd) {
    bd[0].f = ((YsObj18f4a0*)bd[0].p)->field_20->field_c;
}
}  // namespace n0018f508

// ---- 0018f528 (gap trap, written)
namespace n0018f528 {
void func_0018f528(BD_VALUE* bd) asm("func_0018f528");
void func_0018f528(BD_VALUE* bd) {
    bd[0].f = ((YsObj18f4a0*)bd[0].p)->field_20->field_e;
}
}  // namespace n0018f528

// ---- 0018f548 (gap trap, written)
namespace n0018f548 {
void func_0018f548(BD_VALUE* bd) asm("func_0018f548");
void func_0018f548(BD_VALUE* bd) {
    bd[0].i = ((YsObj18f4a0*)bd[0].p)->field_20->field_4;
}
}  // namespace n0018f548

// ---- 0018f560 (gap trap, written)
namespace n0018f560 {
void func_0018f560(BD_VALUE* bd) asm("func_0018f560");
void func_0018f560(BD_VALUE* bd) {
    ((YsObj18f4a0*)bd[0].p)->flags_18 |= 1;
}
}  // namespace n0018f560

// ---- 0018f578 (gap trap, written)
namespace n0018f578 {
void func_0018f578(BD_VALUE* bd) asm("func_0018f578");
void func_0018f578(BD_VALUE* bd) {
    bd[0].i = ((YsObj18f4a0*)bd[0].p)->flags_18 & 1;
}
}  // namespace n0018f578

// ---- 0018f590 (gap trap, written)
namespace n0018f590 {
void func_0018f590(BD_VALUE* bd) asm("func_0018f590");
void func_0018f590(BD_VALUE* bd) {
    bd[0].i = ((YsObj18f4a0*)bd[0].p)->field_20->field_2;
}
}  // namespace n0018f590

// ---- 0018f5a8 (gap trap, written)
namespace n0018f5a8 {
void func_0018f5a8(BD_VALUE* bd) asm("func_0018f5a8");
void func_0018f5a8(BD_VALUE* bd) {
    bd[0].i = ((YsObj18f4a0*)bd[0].p)->field_28;
}
}  // namespace n0018f5a8

// ---- 0018f5b8 (gap trap, written)
namespace n0018f5b8 {
void func_0018f5b8(BD_VALUE* bd) asm("func_0018f5b8");
void func_0018f5b8(BD_VALUE* bd) {
    bd[0].i = ((YsObj18f4a0*)bd[0].p)->field_25;
}
}  // namespace n0018f5b8

// ---- 0018f5c8 (gap trap, written)
namespace n0018f5c8 {
void func_0018f5c8(BD_VALUE* bd) asm("func_0018f5c8");
void func_0018f5c8(BD_VALUE* bd) {
    bd[0].i = (u32)(((YsObj18f4a0*)bd[0].p)->field_20->field_4 - 5) < 2;
}
}  // namespace n0018f5c8

// ---- 0018f5e8 (gap trap, written)
namespace n0018f5e8 {
void func_0018f5e8(BD_VALUE* bd) asm("func_0018f5e8");
void func_0018f5e8(BD_VALUE* bd) {
    bd[0].i = ((YsObj18f4a0*)bd[0].p)->field_20->field_9;
}
}  // namespace n0018f5e8

// ---- 0018f600 from src/ys/traps.cpp
namespace n0018f600 {
f32 YS__DAMAGE__get_hitback(s32) asm("YS__DAMAGE__get_hitback");
void trap_damage_element(BD_VALUE* bd) asm("_ZN2YS19trap_damage_elementEP8BD_VALUE");
void trap_damage_element(BD_VALUE* bd) { bd->f = YS__DAMAGE__get_hitback(bd->i); }
}  // namespace n0018f600

// ---- 0018f630 from src/ys/traps.cpp
namespace n0018f630 {
extern s32 YS_DAMAGE_GetReactionType(s32) asm("_ZN2YS6DAMAGE15GetReactionTypeEi");
void trap_damage_get_reaction_type(BD_VALUE* bd) asm("_ZN2YS29trap_damage_get_reaction_typeEP8BD_VALUE");
void trap_damage_get_reaction_type(BD_VALUE* bd) { bd->i = YS_DAMAGE_GetReactionType(bd->i); }
}  // namespace n0018f630

// ---- 0018f660 from src/ys/traps.cpp
namespace n0018f660 {
extern s32 YS_DAMAGE_is_finish(s32) asm("_ZNK2YS6DAMAGE9is_finishEv");
void trap_damage_is_finish(BD_VALUE* bd) asm("_ZN2YS21trap_damage_is_finishEP8BD_VALUE");
void trap_damage_is_finish(BD_VALUE* bd) { bd->i = YS_DAMAGE_is_finish(bd->i); }
}  // namespace n0018f660

// ---- 0018f690 from src/ys/traps.cpp
namespace n0018f690 {
extern s32 YS_DAMAGE_is_normal(s32) asm("_ZNK2YS6DAMAGE9is_normalEv");
void trap_damage_is_normal(BD_VALUE* bd) asm("_ZN2YS21trap_damage_is_normalEP8BD_VALUE");
void trap_damage_is_normal(BD_VALUE* bd) { bd->i = YS_DAMAGE_is_normal(bd->i); }
}  // namespace n0018f690

// ---- 0018f6c0 from src/anon/auto80_199_queue.cpp
namespace n0018f6c0 {
// Script call: creates a magic attack object from the trap object with the call's
// arguments.
void func_0018f6c0(u32 a0) asm("_Z13func_0018f6c0j");
void func_0018f6c0(u32 a0) {
    u32 s0 = a0;
    u32 s1 = func_001050d8(320);

    u32 t = *(u32*)s0;
    u32 a2 = ((BD_VALUE*)s0)[1].u;
    u32 a3 = ((BD_VALUE*)s0)[2].u;
    u32 t0 = ((BD_VALUE*)s0)[3].u;
    YS__ATTACK_MAGIC__ATTACK_MAGIC(s1, (u32)((YsTrapRef*)t)->obj, a2, a3, t0, 0xffffffffu);
    *(u32*)s0 = s1;
}
}  // namespace n0018f6c0

// ---- 0018f718 from src/anon/auto80_199_queue.cpp
namespace n0018f718 {
// Script call: sets the size of a magic attack if it still exists.
void func_0018f718(u32 a0) asm("_Z13func_0018f718j");
void func_0018f718(u32 a0) {
    BD_VALUE* bdValue = (BD_VALUE*)a0;
    u32 s0 = *(u32*)a0;
    if (YS__ATTACK__is_exist(s0) != 0) {
        YS__ATTACK_MAGIC__set_size(s0, bdValue[1].f, bdValue[2].f);
    }
}
}  // namespace n0018f718

// ---- 0018f770 from src/anon/batch_w1.cpp
namespace n0018f770 {
void YS__ATTACK_MAGIC__set_pos(s32, s32) asm("YS__ATTACK_MAGIC__set_pos");
void trap_attack_set_pos(BD_VALUE* bd) asm("_ZN2YS19trap_attack_set_posEP8BD_VALUE");
void trap_attack_set_pos(BD_VALUE* bd) {
    s32 a = bd[0].i;
    YS__ATTACK_MAGIC__set_pos(a, bd[1].i);
}
}  // namespace n0018f770

// ---- 0018f790 from src/ys/traps.cpp
namespace n0018f790 {
extern void YS_ATTACK_destroy(s32) asm("_ZN2YS6ATTACK7destroyEv");
void trap_attack_free(BD_VALUE* bd) asm("_ZN2YS16trap_attack_freeEP8BD_VALUE");
void trap_attack_free(BD_VALUE* bd) { YS_ATTACK_destroy(bd->i); }
}  // namespace n0018f790

// ---- 0018f7a8 from src/ys/traps.cpp
namespace n0018f7a8 {
void trap_attack_is_hit(BD_VALUE* bd) asm("_ZN2YS18trap_attack_is_hitEP8BD_VALUE");
void trap_attack_is_hit(BD_VALUE* bd) { bd->i = ((YS::ATTACK*)bd->i)->is_hit(); }
}  // namespace n0018f7a8

// ---- 0018f7d8 from src/ys/traps.cpp
namespace n0018f7d8 {
void YS__ATTACK__refresh(s32) asm("YS__ATTACK__refresh");
void trap_attack_is_hit_bg(BD_VALUE* bd) asm("_ZN2YS21trap_attack_is_hit_bgEP8BD_VALUE");
void trap_attack_is_hit_bg(BD_VALUE* bd) { YS__ATTACK__refresh(bd->i); }
}  // namespace n0018f7d8

// ---- 0018f7f0 (gap trap, written)
namespace n0018f7f0 {
void func_0018f7f0(BD_VALUE* bd) asm("func_0018f7f0");
void func_0018f7f0(BD_VALUE* bd) {
    u32 f = ((YsAttack18f*)bd[0].p)->flags;
    bd[0].i = trap_bit_test(f, 8) || trap_bit_test(f, 0x10);
}
}  // namespace n0018f7f0

// ---- 0018f820 (gap trap, written)
namespace n0018f820 {
void func_0018f820(BD_VALUE* bd) asm("func_0018f820");
void func_0018f820(BD_VALUE* bd) {
    ((YsAttack18f*)bd[0].p)->pax = bd[1].i;
}
}  // namespace n0018f820

// ---- 0018f830 from src/anon/tiny_jal_wrappers_flex.cpp
namespace n0018f830 {
extern "C" u32 YS_EFFECT_GetSystemPax(u32, u32, u32, u32) asm("_ZN2YS6EFFECT12GetSystemPaxEv");
// Script call: gets the system effect (PAX) and stores it in the attack.
u32 func_0018f830(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_0018f830jjjj");
u32 func_0018f830(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r16 = 0u;
    r16 = *(u32*)((u32)r4 + (s32)(0));
    r2 = YS_EFFECT_GetSystemPax(r4, r5, r6, r7);
    ((YsAttack18f*)r16)->pax = r2;
    return r2;
}
}  // namespace n0018f830

// ---- 0018f858 from src/anon/batch_w20.cpp
namespace n0018f858 {
u32 func_001a4550(u32, u32) asm("func_001a4550");
void YS__trap_attack_dup(u32* p) asm("YS__trap_attack_dup");
void YS__trap_attack_dup(u32* p) {
    p[0] = func_001a4550(p[0], p[1]);
}
}  // namespace n0018f858

// ---- 0018f888 (gap trap, written)
namespace n0018f888 {
void func_0018f888(BD_VALUE* bd) asm("func_0018f888");
void func_0018f888(BD_VALUE* bd) {
    bd[0].i = ((YsAttack18f*)bd[0].p)->field_28->field_4;
}
}  // namespace n0018f888

// ---- 0018f8a0 from src/anon/batch_w2.cpp
namespace n0018f8a0 {
struct TRAP;
s32 YS__ATTACK__set_team(TRAP*, s32) asm("YS__ATTACK__set_team");
s32 trap_attack_get_type(BD_VALUE* v) asm("_ZN2YS20trap_attack_get_typeEP8BD_VALUE");
s32 trap_attack_get_type(BD_VALUE* v) {
    TRAP* t = (TRAP*)v[0].p;
    return YS__ATTACK__set_team(t, v[1].i);
}
}  // namespace n0018f8a0

// ---- 0018f8c0 (gap trap, written)
namespace n0018f8c0 {
extern u32 D_0034d8a0 asm("D_0034d8a0");
// Script call: sets the first attack position slot of an attack (default value plus two
// script arguments).
void func_0018f8c0(BD_VALUE* bd) asm("func_0018f8c0");
void func_0018f8c0(BD_VALUE* bd) {
    YsAttackPos18f* h = &((YsAttack18f*)bd[0].p)->pos_8c;
    u32 d = D_0034d8a0;
    s32 b = bd[1].i;
    s32 c = bd[2].i;
    h->a = d;
    h->b = b;
    h->c = c;
}
}  // namespace n0018f8c0

// ---- 0018f8e8 (gap trap, written)
namespace n0018f8e8 {
void func_0018f8e8(BD_VALUE* bd) asm("func_0018f8e8");
void func_0018f8e8(BD_VALUE* bd) {
    bd[0].i = trap_bit_test(((YsAttack18f*)bd[0].p)->flags, 0x200);
}
}  // namespace n0018f8e8

// ---- 0018f900 (gap trap, written)
namespace n0018f900 {
void func_0018f900(BD_VALUE* bd) asm("func_0018f900");
void func_0018f900(BD_VALUE* bd) {
    bd[0].i = trap_bit_test(((YsAttack18f*)bd[0].p)->flags, 0x8);
}
}  // namespace n0018f900

// ---- 0018f918 (gap trap, written)
namespace n0018f918 {
void func_0018f918(BD_VALUE* bd) asm("func_0018f918");
void func_0018f918(BD_VALUE* bd) {
    bd[0].i = trap_bit_test(((YsAttack18f*)bd[0].p)->flags, 0x10);
}
}  // namespace n0018f918

// ---- 0018f930 (gap trap, written)
namespace n0018f930 {
void func_0018f930(BD_VALUE* bd) asm("func_0018f930");
void func_0018f930(BD_VALUE* bd) {
    bd[0].p = ((YsAttack18f*)bd[0].p)->field_b0;
}
}  // namespace n0018f930

// ---- 0018f940 from src/anon/batch_w49.cpp
namespace n0018f940 {
struct Vq {
    f32 x, y, z, w;
    Vq& operator=(const Vq& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
extern s8 ys_trap_reflect_vector_guard asm("ys_trap_reflect_vector_guard");
extern Vq ys_trap_reflect_vector asm("ys_trap_reflect_vector");
void func_002fd188(void (*)(void)) asm("func_002fd188");
void func_001900c8(void) asm("func_001900c8");
Vq YS__ATTACK_MAGIC__get_reflect_vector(u32) asm("YS__ATTACK_MAGIC__get_reflect_vector");
// Probably a debug watch: on first use registers func_001900c8 with func_002fd188, then replaces
// *p with a pointer to the magic attack's reflect vector.
void YS__trap_attack_get_reflect_vector(u32* p) asm("YS__trap_attack_get_reflect_vector");
void YS__trap_attack_get_reflect_vector(u32* p) {
    if (!ys_trap_reflect_vector_guard) {
        ys_trap_reflect_vector_guard = 1;
        func_002fd188(func_001900c8);
    }
    ys_trap_reflect_vector = YS__ATTACK_MAGIC__get_reflect_vector(*p);
    *p = (u32)&ys_trap_reflect_vector;
}
}  // namespace n0018f940

// ---- 0018f9a8 (gap trap, written)
namespace n0018f9a8 {
void func_0018f9a8(BD_VALUE* bd) asm("func_0018f9a8");
void func_0018f9a8(BD_VALUE* bd) {
    bd[0].i = ((YsAttack18f*)bd[0].p)->field_84;
}
}  // namespace n0018f9a8

// ---- 0018f9b8 from src/anon/batch_w18.cpp
namespace n0018f9b8 {
struct Arg18f { void* a; u32 b; u32 c; f32 d; f32 e; };
void YS__ATTACK_MAGIC__set_reaction_command(void*, u32, u32, f32, f32) asm("YS__ATTACK_MAGIC__set_reaction_command");
void YS__trap_attack_set_rc(Arg18f* p) asm("YS__trap_attack_set_rc");
void YS__trap_attack_set_rc(Arg18f* p) {
    void* a = p->a;
    YS__ATTACK_MAGIC__set_reaction_command(a, p->b, p->c, p->d, p->e);
}
}  // namespace n0018f9b8

// ---- 0018f9e8 (gap trap, written)
namespace n0018f9e8 {
void func_0018f9e8(BD_VALUE* bd) asm("func_0018f9e8");
void func_0018f9e8(BD_VALUE* bd) {
    bd[0].i = ((YsAttack18f*)bd[0].p)->field_110;
}
}  // namespace n0018f9e8

// ---- 0018f9f8 from src/anon/auto80_199_queue.cpp
namespace n0018f9f8 {
// Script call: sets the effect of a magic attack if it still exists.
void func_0018f9f8(u32 a0) asm("_Z13func_0018f9f8j");
void func_0018f9f8(u32 a0) {
    u32 bdValue = a0;
    u32 s0 = *(u32*)a0;
    if (YS__ATTACK__is_exist(s0) != 0) {
        YS__ATTACK_MAGIC__set_effect(s0, ((BD_VALUE*)bdValue)[1].u);
    }
}
}  // namespace n0018f9f8

// ---- 0018fa50 from src/anon/auto80_199_queue.cpp
namespace n0018fa50 {
// Script call: sets the timing of a magic attack if it still exists.
void func_0018fa50(u32 a0) asm("_Z13func_0018fa50j");
void func_0018fa50(u32 a0) {
    BD_VALUE* bdValue = (BD_VALUE*)a0;
    u32 s0 = *(u32*)a0;
    if (YS__ATTACK__is_exist(s0) != 0) {
        YS__ATTACK_MAGIC__set_time(s0, bdValue[1].f, bdValue[2].f, bdValue[3].f);
    }
}
}  // namespace n0018fa50

// ---- 0018fab0 from src/anon/batch_w51.cpp
namespace n0018fab0 {
typedef void (*VFn1)(void*, u32);
void YS__OBJ__is_valid(u32) asm("YS__OBJ__is_valid");
u32 YS__ATTACK__strike(u32, void*, u32, u32) asm("YS__ATTACK__strike");
void YS__DAMAGE__Free(u32) asm("YS__DAMAGE__Free");
// Script built-in: makes an attack strike a trap's object and applies the damage.
void YS__trap_attack_strike(u32* p) asm("YS__trap_attack_strike");
void YS__trap_attack_strike(u32* p) {
    YS__OBJ__is_valid((u32)((YsTrapRef*)p[1])->obj);
    u8* o = (u8*)((YsTrapRef*)p[1])->obj;
    u32 r = YS__ATTACK__strike(p[0], o, p[2], p[3]);
    if (r) {
        (*(VFn1*)(*(u8**)o + 100))(o, r);
        YS__DAMAGE__Free(r);
    }
}
}  // namespace n0018fab0

// ---- 0018fb38 from src/anon/tiny_jal_wrappers_flex.cpp
namespace n0018fb38 {
u32 YS__ATTACK__is_strike(u32, u32, u32, u32) asm("_Z21YS__ATTACK__is_strikejjjj");
// Script call adapter: asks whether an attack strikes the target object and writes the
// answer back into the argument block.
u32 func_0018fb38(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_0018fb38jjjj");
u32 func_0018fb38(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r16 = r4;
    r15 = *(u32*)((u32)r4 + (s32)(4));
    r4 = *(u32*)((u32)r4 + (s32)(0));
    r5 = (u32)((YsTrapRef*)r15)->obj;
    r2 = YS__ATTACK__is_strike(r4, r5, r6, r7);
    *(u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}
}  // namespace n0018fb38

// ---- 0018fb70 from src/anon/batch_w2.cpp
namespace n0018fb70 {
void YS__ATTACK_MAGIC__set_line(u32, u32, u32) asm("YS__ATTACK_MAGIC__set_line");
void YS__trap_attack_set_line(u32* v) asm("YS__trap_attack_set_line");
void YS__trap_attack_set_line(u32* v) {
    u32 a = v[0];
    YS__ATTACK_MAGIC__set_line(a, v[1], v[2]);
}
}  // namespace n0018fb70

// ---- 0018fb98 (gap trap, written)
namespace n0018fb98 {
void func_0018fb98(BD_VALUE* bd) asm("func_0018fb98");
void func_0018fb98(BD_VALUE* bd) {
    ((YsAttack18f*)bd[0].p)->pax = (s32)((YsTrapRef*)bd[1].p)->obj + 128;
}
}  // namespace n0018fb98

// ---- 0018fbb0 (gap trap, written)
namespace n0018fbb0 {
void func_0018fbb0(BD_VALUE* bd) asm("func_0018fbb0");
void func_0018fbb0(BD_VALUE* bd) {
    bd[0].i = ((YsAttack18f*)bd[0].p)->field_c;
}
}  // namespace n0018fbb0

// ---- 0018fbc0 (gap trap, written)
namespace n0018fbc0 {
void func_0018fbc0(BD_VALUE* bd) asm("func_0018fbc0");
void func_0018fbc0(BD_VALUE* bd) {
    bd[0].i = ((YsAttack18f*)bd[0].p)->field_14;
}
}  // namespace n0018fbc0

// ---- 0018fbd0 (gap trap, written)
namespace n0018fbd0 {
void func_0018fbd0(BD_VALUE* bd) asm("func_0018fbd0");
void func_0018fbd0(BD_VALUE* bd) {
    ((YsAttack18f*)bd[0].p)->flags |= 0x40;
}
}  // namespace n0018fbd0

// ---- 0018fbe8 (gap trap, written)
namespace n0018fbe8 {
void func_0018fbe8(BD_VALUE* bd) asm("func_0018fbe8");
void func_0018fbe8(BD_VALUE* bd) {
    bd[0].i = ((YsAttack18f*)bd[0].p)->field_a4;
}
}  // namespace n0018fbe8

// ---- 0018fbf8 from src/ys/traps.cpp
namespace n0018fbf8 {
extern s32 YS_ATTACK_CHECK_NewComboGroup(void) asm("_ZN2YS12ATTACK_CHECK13NewComboGroupEv");
void trap_attack_exec_reflect(BD_VALUE* bd) asm("_ZN2YS24trap_attack_exec_reflectEP8BD_VALUE");
void trap_attack_exec_reflect(BD_VALUE* bd) { bd->i = YS_ATTACK_CHECK_NewComboGroup(); }
}  // namespace n0018fbf8

// ---- 0018fc20 from src/anon/batch_w3.cpp
namespace n0018fc20 {
void trap_attack_set_hitmark_pos(BD_VALUE* bd) asm("_ZN2YS27trap_attack_set_hitmark_posEP8BD_VALUE");
void YS__ATTACK__SetHitmarkPos(s32, s32) asm("YS__ATTACK__SetHitmarkPos");
void trap_attack_set_hitmark_pos(BD_VALUE* bd) asm("_ZN2YS27trap_attack_set_hitmark_posEP8BD_VALUE");
void trap_attack_set_hitmark_pos(BD_VALUE* bd) {
    BD_VALUE a = bd[0];
    YS__ATTACK__SetHitmarkPos(a.i, bd[1].i);
}
}  // namespace n0018fc20

// ---- 0018fc40 (gap trap, written)
namespace n0018fc40 {
extern u32 D_0034d8a0 asm("D_0034d8a0");
// Script call: sets the second attack position slot of an attack (default value plus two
// script arguments).
void func_0018fc40(BD_VALUE* bd) asm("func_0018fc40");
void func_0018fc40(BD_VALUE* bd) {
    YsAttackPos18f* h = &((YsAttack18f*)bd[0].p)->pos_98;
    u32 d = D_0034d8a0;
    s32 b = bd[1].i;
    s32 c = bd[2].i;
    h->a = d;
    h->b = b;
    h->c = c;
}
}  // namespace n0018fc40

// ---- 0018fc68 (gap trap, written)
namespace n0018fc68 {
void func_0018fc68(BD_VALUE* bd) asm("func_0018fc68");
void func_0018fc68(BD_VALUE* bd) {
    bd[0].i = trap_bit_test(((YsAttack18f*)bd[0].p)->flags, 0x1000);
}
}  // namespace n0018fc68

// ---- 0018fc80 from src/anon/tiny_jal_wrappers_flex.cpp
namespace n0018fc80 {
u32 YS__MAGIC__Start(u32, u32, u32, u32) asm("_Z16YS__MAGIC__Startjjjj");
// Script call: starts a spell (magic) from the object in the slot with the given
// arguments.
u32 func_0018fc80(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_0018fc80jjjj");
u32 func_0018fc80(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r7 = (u32)((s32)0u + (1));
    r16 = r4;
    r5 = *(u32*)((u32)r16 + (s32)(0));
    r6 = (u32)((s32)r16 + (4));
    r4 = D_0034d8a0_g;

    r2 = YS__MAGIC__Start(r4, r5, r6, r7);
    *(u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}
}  // namespace n0018fc80

// ---- 0018fcc0 from src/anon/batch_w4.cpp
namespace n0018fcc0 {
void magic_set_cost(u32, f32) asm("magic_set_cost");
struct ArgsUF {
    u32 a;
    f32 f;
};
void YS__trap_magic_set_cost(ArgsUF* p) asm("YS__trap_magic_set_cost");
void YS__trap_magic_set_cost(ArgsUF* p) {
    u32 a = p->a;
    magic_set_cost(a, p->f);
}
}  // namespace n0018fcc0

// ---- 0018fce0 from src/ys/traps.cpp
namespace n0018fce0 {
extern s32 YS_MAGIC_CanAddCost(f32) asm("_ZN2YS5MAGIC10CanAddCostEf");
void trap_magic_can_add_cost(BD_VALUE* bd) asm("_ZN2YS23trap_magic_can_add_costEP8BD_VALUE");
void trap_magic_can_add_cost(BD_VALUE* bd) { bd->i = YS_MAGIC_CanAddCost(bd->f); }
}  // namespace n0018fce0

// ---- 0018fd10 from src/anon/batch_w6.cpp
namespace n0018fd10 {
u32 YS__TEAMWORK__Alloc(u32, u32) asm("YS__TEAMWORK__Alloc");
void YS__trap_teamwork_alloc(u32* p) asm("YS__trap_teamwork_alloc");
void YS__trap_teamwork_alloc(u32* p) {
    p[0] = YS__TEAMWORK__Alloc(p[0], p[1]);
}
}  // namespace n0018fd10

// ---- 0018fd40 from src/anon/batch_w6.cpp
namespace n0018fd40 {
void YS__BTLOBJ__exec_reflect_default(u32, u32, u32, u32, f32) asm("YS__BTLOBJ__exec_reflect_default");
// Script call: makes an enemy reflect an attack (default reflect handling).
void YS__trap_enemy_exec_reflect(u32* p) asm("YS__trap_enemy_exec_reflect");
void YS__trap_enemy_exec_reflect(u32* p) {
    u32 c = p[2];
    u32 b = p[1];
    u32 a = p[0];
    YS__BTLOBJ__exec_reflect_default(a, b, c, p[3], *(f32*)&p[4]);
}
}  // namespace n0018fd40

// ---- 0018fd70 (gap trap, written)
namespace n0018fd70 {
s32 YS__LIMIT__motion_start(s32, s32, s32, f32) asm("YS__LIMIT__motion_start");
void func_0018fd70(BD_VALUE* bd) asm("func_0018fd70");
void func_0018fd70(BD_VALUE* bd) {
    bd[0].i = YS__LIMIT__motion_start(bd[0].i, (s32)((YsTrapRef*)bd[1].p)->obj, bd[2].i, bd[3].f);
}
}  // namespace n0018fd70

// ---- 0018fdb0 (gap trap, written)
namespace n0018fdb0 {
void func_0018fdb0(BD_VALUE* bd) asm("func_0018fdb0");
void func_0018fdb0(BD_VALUE* bd) {
    bd[0].i = (s32)((YsLimit*)bd[0].p)->owner;
}
}  // namespace n0018fdb0

// ---- 0018fdc0 (gap trap, written)
namespace n0018fdc0 {
void func_0018fdc0(BD_VALUE* bd) asm("func_0018fdc0");
void func_0018fdc0(BD_VALUE* bd) {
    bd[0].i = (s32)((YsLimit*)bd[0].p)->member[bd[1].i];
}
}  // namespace n0018fdc0

// ---- 0018fde0 from src/anon/batch_w7.cpp
namespace n0018fde0 {
void YS__LIMIT__camera_start(u32, u32, f32, u32) asm("YS__LIMIT__camera_start");
struct Args { u32 a; u32 b; f32 c; u32 d; };
void YS__trap_limit_camera_start(Args* a) asm("YS__trap_limit_camera_start");
void YS__trap_limit_camera_start(Args* a) {
    u32 p = a->a;
    YS__LIMIT__camera_start(p, a->b, a->c, a->d != 0);
}
}  // namespace n0018fde0

// ---- 0018fe10 (gap trap, written)
namespace n0018fe10 {
void ys_limit_vm_list_insert(s32, BD_VALUE*, s32) asm("ys_limit_vm_list_insert");
void func_0018fe10(BD_VALUE* bd) asm("func_0018fe10");
void func_0018fe10(BD_VALUE* bd) {
    ys_limit_vm_list_insert(bd[0].i, &bd[1], 1);
}
}  // namespace n0018fe10

// ---- 0018fe38 (gap trap, written)
namespace n0018fe38 {
void func_0018fe38(BD_VALUE* bd) asm("func_0018fe38");
void func_0018fe38(BD_VALUE* bd) {
    bd[0].i = ((YsLimit*)bd[0].p)->limit_fx;
}
}  // namespace n0018fe38

// ---- 0018fe48 from src/anon/batch_w21.cpp
namespace n0018fe48 {
u32 YS__LIMIT__start_effect(u32, u32, u32, u32) asm("YS__LIMIT__start_effect");
void YS__trap_limit_effect_start(u32* p) asm("YS__trap_limit_effect_start");
void YS__trap_limit_effect_start(u32* p) {
    p[0] = YS__LIMIT__start_effect(p[0], p[1], p[2], 0);
}
}  // namespace n0018fe48

// ---- 0018fe80 from src/anon/batch_w36.cpp
namespace n0018fe80 {
struct Q16 { u32 w[4]; } __attribute__((aligned(16)));
u8* YS__LIMIT__start_effect(u32, u32, u32, u32) asm("YS__LIMIT__start_effect");
Q16* func_001dc5f8(u8*) asm("func_001dc5f8");
// Script built-in: starts a limit effect and sets its position.
void YS__trap_limit_effect_start_pos(u32* p) asm("YS__trap_limit_effect_start_pos");
void YS__trap_limit_effect_start_pos(u32* p) {
    u8* v = YS__LIMIT__start_effect(p[0], p[1], p[3], 0);
    if (v) {
        Q16* d = func_001dc5f8(v);
        Q16* s = (Q16*)p[2];
        if (d != s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
    }
    p[0] = (u32)v;
}
}  // namespace n0018fe80

// ---- 0018fee8 from src/anon/batch_w15.cpp
namespace n0018fee8 {
u32 YS__LIMIT__start_effect(u32, u32, u32, u32) asm("YS__LIMIT__start_effect");
void YS__trap_limit_effect_start_bind(u32* p) asm("YS__trap_limit_effect_start_bind");
void YS__trap_limit_effect_start_bind(u32* p) {
    p[0] = YS__LIMIT__start_effect(p[0], p[1], p[3], ((u32*)p[2])[1]);
}
}  // namespace n0018fee8

// ---- 0018ff28 (gap trap, written)
namespace n0018ff28 {
void func_0018ff28(BD_VALUE* bd) asm("func_0018ff28");
void func_0018ff28(BD_VALUE* bd) {
    bd[0].f = ((YsLimit*)bd[0].p)->gauge.value;
}
}  // namespace n0018ff28

// ---- 0018ff38 (gap trap, written)
namespace n0018ff38 {
void func_0018ff38(BD_VALUE* bd) asm("func_0018ff38");
void func_0018ff38(BD_VALUE* bd) {
    bd[0].i = ((YsLimit*)bd[0].p)->special_command_count;
}
}  // namespace n0018ff38

// ---- 0018ff48 from src/ys/traps.cpp
namespace n0018ff48 {
void YS__LIMIT__reset_special_command(s32) asm("YS__LIMIT__reset_special_command");
void trap_limit_reference(BD_VALUE* bd) asm("_ZN2YS20trap_limit_referenceEP8BD_VALUE");
void trap_limit_reference(BD_VALUE* bd) { YS__LIMIT__reset_special_command(bd->i); }
}  // namespace n0018ff48

// ---- 0018ff60 from src/ys/traps.cpp
namespace n0018ff60 {
extern void YS_LIMIT_close_gauge(s32) asm("_ZN2YS5LIMIT11close_gaugeEv");
void trap_limit_close_gauge(BD_VALUE* bd) asm("_ZN2YS22trap_limit_close_gaugeEP8BD_VALUE");
void trap_limit_close_gauge(BD_VALUE* bd) { YS_LIMIT_close_gauge(bd->i); }
}  // namespace n0018ff60

// ---- 0018ff78 from src/ys/traps.cpp
namespace n0018ff78 {
extern void YS_BONUSLEVEL_Up(s32) asm("_ZN2YS10BONUSLEVEL2UpEi");
void trap_bonuslevel_up(BD_VALUE* bd) asm("_ZN2YS18trap_bonuslevel_upEP8BD_VALUE");
void trap_bonuslevel_up(BD_VALUE* bd) { YS_BONUSLEVEL_Up(bd->i); }
}  // namespace n0018ff78

// ---- 0018ff90 from src/ys/traps.cpp
namespace n0018ff90 {
extern s32 YS_SUMMON_IsTinkExist(void) asm("_ZN2YS6SUMMON11IsTinkExistEv");
void trap_summon_is_tink_exist(BD_VALUE* bd) asm("_ZN2YS25trap_summon_is_tink_existEP8BD_VALUE");
void trap_summon_is_tink_exist(BD_VALUE* bd) { bd->i = YS_SUMMON_IsTinkExist(); }
}  // namespace n0018ff90

// ---- 0018ffb8 from src/anon/tiny_auto80_queue.cpp
namespace n0018ffb8 {
u32 func_001050d8(...) asm("func_001050d8");
u32 YS__VACUUM__VACUUM(...) asm("YS__VACUUM__VACUUM");
// Script call: creates a vacuum (pull-in) effect object and stores it back in the argument slot.
void func_0018ffb8(u32 a0) asm("_Z13func_0018ffb8j");
void func_0018ffb8(u32 a0) {
    u32 s0 = a0;
    u32 s1 = func_001050d8(64u);
    ((void(*)(u32, u32, f32))YS__VACUUM__VACUUM)(s1, *(u32*)((u32)s0 + (s32)(0)), *(f32*)((u32)s0 + (s32)(4)));
    *(u32*)((u32)s0 + (s32)(0)) = s1;
}
}  // namespace n0018ffb8

// ---- 00190000 from src/anon/tiny_auto80_queue.cpp
namespace n00190000 {
u32 func_00105110(...) asm("func_00105110");
u32 YS__VACUUM__dtor(...) asm("YS__VACUUM__dtor");
// Frees the vacuum object held in a script slot, if any.
void func_00190000(u32 a0) asm("_Z13func_00190000j");
void func_00190000(u32 a0) {
    u32 r4 = a0, r16;
    r16 = *(u32*)((u32)r4 + (s32)(0));
    r4 = r16;
    if (r16 != 0u) {
    u32 (*fp_call4_001d3878)(u32) = (u32(*)(u32))YS__VACUUM__dtor;
        ((void(*)(u32))fp_call4_001d3878)(r4);
        r4 = r16;
    u32 (*fp_call4_00105110)(u32) = (u32(*)(u32))func_00105110;
        ((void(*)(u32))fp_call4_00105110)(r4);
    }
}
}  // namespace n00190000

// ---- 00190038 (gap trap, written)
namespace n00190038 {
void func_00190038(BD_VALUE* bd) asm("func_00190038");
void func_00190038(BD_VALUE* bd) {
    ((YsObj190038*)bd[0].p)->flags_10 |= 1 << bd[1].i;
}
}  // namespace n00190038

// ---- 00190058 (gap trap, written)
namespace n00190058 {
struct Q_00190058 {
    u32 w[4];
    Q_00190058& operator=(const Q_00190058& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
void func_00190058(BD_VALUE* bd) asm("func_00190058");
void func_00190058(BD_VALUE* bd) {
    *(Q_00190058*)bd[0].p = *(Q_00190058*)bd[1].p;
}
}  // namespace n00190058

// ---- 00190078 (gap trap, written)
namespace n00190078 {
// Script call: sets the position of an object to the x, y, z values passed in.
void func_00190078(BD_VALUE* bd) asm("func_00190078");
void func_00190078(BD_VALUE* bd) {
    YsObj190038* o = (YsObj190038*)bd[0].p;
    f32 x = bd[1].f;
    f32 y = bd[2].f;
    f32 z = bd[3].f;
    o->pos[0] = x;
    o->pos[1] = y;
    o->pos[2] = z;
}
}  // namespace n00190078

// ---- 00190098 (gap trap, written)
namespace n00190098 {
void func_00190098(BD_VALUE* bd) asm("func_00190098");
void func_00190098(BD_VALUE* bd) {
    ((YsObj190038*)bd[0].p)->field_24 = bd[1].f;
}
}  // namespace n00190098

// ---- 001900a8 (gap trap, written)
namespace n001900a8 {
void func_001900a8(BD_VALUE* bd) asm("func_001900a8");
void func_001900a8(BD_VALUE* bd) {
    ((YsObj190038*)bd[0].p)->field_28 = bd[1].f;
}
}  // namespace n001900a8

// ---- 001900b8 (gap trap, written)
namespace n001900b8 {
void func_001900b8(BD_VALUE* bd) asm("func_001900b8");
void func_001900b8(BD_VALUE* bd) {
    ((YsObj190038*)bd[0].p)->field_2c = bd[1].f;
}
}  // namespace n001900b8

// ---- 001900c8 (gap trap, written)
namespace n001900c8 {
// __tcf_0 of the local static used by 0x18f940 (empty destructor)
void func_001900c8(void) asm("func_001900c8");
void func_001900c8(void) {
}
}  // namespace n001900c8


// ---- trap table (.data 0x34ef30): function, argument flags
namespace ntraptable {
struct TRAP { void (*fn)(BD_VALUE*); u32 flags; };
void t_0018f218(BD_VALUE*) asm("func_0018f218");
void t_0018f248(BD_VALUE*) asm("YS__trap_enemy_exec_damage_blow");
void t_0018f2a8(BD_VALUE*) asm("YS__trap_enemy_exec_damage_small");
void t_0018f2d0(BD_VALUE*) asm("ys_trap_set_hitback");
void t_0018f2f8(BD_VALUE*) asm("_Z13func_0018f2f8jjjj");
void t_0018f328(BD_VALUE*) asm("func_0018f328");
void t_0018f348(BD_VALUE*) asm("_Z13func_0018f348jjjj");
void t_0018f4a0(BD_VALUE*) asm("func_0018f4a0");
void t_0018f4c0(BD_VALUE*) asm("_Z13func_0018f4c0j");
void t_0018f1c0(BD_VALUE*) asm("_ZN2YS21trap_btlobj_set_sheetEP8BD_VALUE");
void t_0018f6c0(BD_VALUE*) asm("_Z13func_0018f6c0j");
void t_0018f718(BD_VALUE*) asm("_Z13func_0018f718j");
void t_0018f770(BD_VALUE*) asm("_ZN2YS19trap_attack_set_posEP8BD_VALUE");
void t_0018f790(BD_VALUE*) asm("_ZN2YS16trap_attack_freeEP8BD_VALUE");
void t_0018f7a8(BD_VALUE*) asm("_ZN2YS18trap_attack_is_hitEP8BD_VALUE");
void t_0018f560(BD_VALUE*) asm("func_0018f560");
void t_0018f578(BD_VALUE*) asm("func_0018f578");
void t_0018fab0(BD_VALUE*) asm("YS__trap_attack_strike");
void t_0018fb38(BD_VALUE*) asm("_Z13func_0018fb38jjjj");
void t_0018fb70(BD_VALUE*) asm("YS__trap_attack_set_line");
void t_0018fc80(BD_VALUE*) asm("_Z13func_0018fc80jjjj");
void t_0018fd10(BD_VALUE*) asm("YS__trap_teamwork_alloc");
void t_0018fb98(BD_VALUE*) asm("func_0018fb98");
void t_0018f140(BD_VALUE*) asm("func_0018f140");
void t_0018fbb0(BD_VALUE*) asm("func_0018fbb0");
void t_0018fbc0(BD_VALUE*) asm("func_0018fbc0");
void t_0018fbd0(BD_VALUE*) asm("func_0018fbd0");
void t_0018fd40(BD_VALUE*) asm("YS__trap_enemy_exec_reflect");
void t_0018f7d8(BD_VALUE*) asm("_ZN2YS21trap_attack_is_hit_bgEP8BD_VALUE");
void t_0018f7f0(BD_VALUE*) asm("func_0018f7f0");
void t_0018f820(BD_VALUE*) asm("func_0018f820");
void t_0018f858(BD_VALUE*) asm("YS__trap_attack_dup");
void t_0018f508(BD_VALUE*) asm("func_0018f508");
void t_0018f528(BD_VALUE*) asm("func_0018f528");
void t_0018f888(BD_VALUE*) asm("func_0018f888");
void t_0018f548(BD_VALUE*) asm("func_0018f548");
void t_0018f378(BD_VALUE*) asm("func_0018f378");
void t_0018f8a0(BD_VALUE*) asm("_ZN2YS20trap_attack_get_typeEP8BD_VALUE");
void t_0018f8c0(BD_VALUE*) asm("func_0018f8c0");
void t_0018f8e8(BD_VALUE*) asm("func_0018f8e8");
void t_0018f900(BD_VALUE*) asm("func_0018f900");
void t_0018f918(BD_VALUE*) asm("func_0018f918");
void t_0018f930(BD_VALUE*) asm("func_0018f930");
void t_0018f940(BD_VALUE*) asm("YS__trap_attack_get_reflect_vector");
void t_0018f9a8(BD_VALUE*) asm("func_0018f9a8");
void t_0018f590(BD_VALUE*) asm("func_0018f590");
void t_0018f5a8(BD_VALUE*) asm("func_0018f5a8");
void t_0018fd70(BD_VALUE*) asm("func_0018fd70");
void t_0018fdb0(BD_VALUE*) asm("func_0018fdb0");
void t_0018fdc0(BD_VALUE*) asm("func_0018fdc0");
void t_0018fde0(BD_VALUE*) asm("YS__trap_limit_camera_start");
void t_0018f9b8(BD_VALUE*) asm("YS__trap_attack_set_rc");
void t_0018f9e8(BD_VALUE*) asm("func_0018f9e8");
void t_0018f380(BD_VALUE*) asm("_Z13func_0018f380jjjj");
void t_0018fe10(BD_VALUE*) asm("func_0018fe10");
void t_0018fe38(BD_VALUE*) asm("func_0018fe38");
void t_0018f200(BD_VALUE*) asm("func_0018f200");
void t_0018fe48(BD_VALUE*) asm("YS__trap_limit_effect_start");
void t_0018fe80(BD_VALUE*) asm("YS__trap_limit_effect_start_pos");
void t_0018fee8(BD_VALUE*) asm("YS__trap_limit_effect_start_bind");
void t_0018ff28(BD_VALUE*) asm("func_0018ff28");
void t_0018f9f8(BD_VALUE*) asm("_Z13func_0018f9f8j");
void t_0018fa50(BD_VALUE*) asm("_Z13func_0018fa50j");
void t_0018ff38(BD_VALUE*) asm("func_0018ff38");
void t_0018f4b0(BD_VALUE*) asm("func_0018f4b0");
void t_0018f3a8(BD_VALUE*) asm("YS__trap_enemy_count_damager");
void t_0018fbe8(BD_VALUE*) asm("func_0018fbe8");
void t_0018fbf8(BD_VALUE*) asm("_ZN2YS24trap_attack_exec_reflectEP8BD_VALUE");
void t_0018fcc0(BD_VALUE*) asm("YS__trap_magic_set_cost");
void t_0018fce0(BD_VALUE*) asm("_ZN2YS23trap_magic_can_add_costEP8BD_VALUE");
void t_0018f5b8(BD_VALUE*) asm("func_0018f5b8");
void t_0018fc20(BD_VALUE*) asm("_ZN2YS27trap_attack_set_hitmark_posEP8BD_VALUE");
void t_0018f5c8(BD_VALUE*) asm("func_0018f5c8");
void t_0018ff78(BD_VALUE*) asm("_ZN2YS18trap_bonuslevel_upEP8BD_VALUE");
void t_0018fc40(BD_VALUE*) asm("func_0018fc40");
void t_0018ff90(BD_VALUE*) asm("_ZN2YS25trap_summon_is_tink_existEP8BD_VALUE");
void t_0018f410(BD_VALUE*) asm("func_0018f410");
void t_0018ffb8(BD_VALUE*) asm("_Z13func_0018ffb8j");
void t_00190000(BD_VALUE*) asm("_Z13func_00190000j");
void t_00190038(BD_VALUE*) asm("func_00190038");
void t_00190058(BD_VALUE*) asm("func_00190058");
void t_00190078(BD_VALUE*) asm("func_00190078");
void t_00190098(BD_VALUE*) asm("func_00190098");
void t_001900a8(BD_VALUE*) asm("func_001900a8");
void t_001900b8(BD_VALUE*) asm("func_001900b8");
void t_0018f5e8(BD_VALUE*) asm("func_0018f5e8");
void t_0018f600(BD_VALUE*) asm("_ZN2YS19trap_damage_elementEP8BD_VALUE");
void t_0018f280(BD_VALUE*) asm("func_0018f280");
void t_0018f428(BD_VALUE*) asm("_Z13func_0018f428j");
void t_0018ff48(BD_VALUE*) asm("_ZN2YS20trap_limit_referenceEP8BD_VALUE");
void t_0018ff60(BD_VALUE*) asm("_ZN2YS22trap_limit_close_gaugeEP8BD_VALUE");
void t_0018f630(BD_VALUE*) asm("_ZN2YS29trap_damage_get_reaction_typeEP8BD_VALUE");
void t_0018f660(BD_VALUE*) asm("_ZN2YS21trap_damage_is_finishEP8BD_VALUE");
void t_0018f690(BD_VALUE*) asm("_ZN2YS21trap_damage_is_normalEP8BD_VALUE");
void t_0018f830(BD_VALUE*) asm("_Z13func_0018f830jjjj");
void t_0018f1e0(BD_VALUE*) asm("_Z13func_0018f1e0jjjj");
void t_0018fc68(BD_VALUE*) asm("func_0018fc68");
void t_0018f478(BD_VALUE*) asm("_Z13func_0018f478jjjj");
}  // namespace ntraptable
ntraptable::TRAP bd_trap_table_2[98] asm("bd_trap_table_2") = {
    { ntraptable::t_0018f218, 0x2 },
    { ntraptable::t_0018f248, 0x6 },
    { ntraptable::t_0018f2a8, 0x3 },
    { ntraptable::t_0018f2d0, 0x3 },
    { ntraptable::t_0018f2f8, 0x40000001 },
    { ntraptable::t_0018f328, 0x40000001 },
    { ntraptable::t_0018f348, 0x40000001 },
    { ntraptable::t_0018f4a0, 0x40000001 },
    { ntraptable::t_0018f4c0, 0x40000001 },
    { ntraptable::t_0018f1c0, 0x3 },
    { ntraptable::t_0018f6c0, 0x40000004 },
    { ntraptable::t_0018f718, 0x3 },
    { ntraptable::t_0018f770, 0x2 },
    { ntraptable::t_0018f790, 0x1 },
    { ntraptable::t_0018f7a8, 0x40000001 },
    { ntraptable::t_0018f560, 0x1 },
    { ntraptable::t_0018f578, 0x40000001 },
    { ntraptable::t_0018fab0, 0x4 },
    { ntraptable::t_0018fb38, 0x40000002 },
    { ntraptable::t_0018fb70, 0x3 },
    { ntraptable::t_0018fc80, 0x40000002 },
    { ntraptable::t_0018fd10, 0x40000002 },
    { ntraptable::t_0018fb98, 0x2 },
    { ntraptable::t_0018f140, 0x40000001 },
    { ntraptable::t_0018fbb0, 0x40000001 },
    { ntraptable::t_0018fbc0, 0x40000001 },
    { ntraptable::t_0018fbd0, 0x1 },
    { ntraptable::t_0018fd40, 0x5 },
    { ntraptable::t_0018f7d8, 0x1 },
    { ntraptable::t_0018f7f0, 0x40000001 },
    { ntraptable::t_0018f820, 0x2 },
    { ntraptable::t_0018f858, 0x40000002 },
    { ntraptable::t_0018f508, 0x40000001 },
    { ntraptable::t_0018f528, 0x40000001 },
    { ntraptable::t_0018f888, 0x40000001 },
    { ntraptable::t_0018f548, 0x40000001 },
    { ntraptable::t_0018f378, 0x2 },
    { ntraptable::t_0018f8a0, 0x2 },
    { ntraptable::t_0018f8c0, 0x3 },
    { ntraptable::t_0018f8e8, 0x40000001 },
    { ntraptable::t_0018f900, 0x40000001 },
    { ntraptable::t_0018f918, 0x40000001 },
    { ntraptable::t_0018f930, 0x40000001 },
    { ntraptable::t_0018f940, 0x40000001 },
    { ntraptable::t_0018f9a8, 0x40000001 },
    { ntraptable::t_0018f590, 0x40000001 },
    { ntraptable::t_0018f5a8, 0x40000001 },
    { ntraptable::t_0018fd70, 0x40000004 },
    { ntraptable::t_0018fdb0, 0x40000001 },
    { ntraptable::t_0018fdc0, 0x40000002 },
    { ntraptable::t_0018fde0, 0x4 },
    { ntraptable::t_0018f9b8, 0x5 },
    { ntraptable::t_0018f9e8, 0x40000001 },
    { ntraptable::t_0018f380, 0x40000000 },
    { ntraptable::t_0018fe10, 0x2 },
    { ntraptable::t_0018fe38, 0x40000001 },
    { ntraptable::t_0018f200, 0x40000001 },
    { ntraptable::t_0018fe48, 0x40000003 },
    { ntraptable::t_0018fe80, 0x40000004 },
    { ntraptable::t_0018fee8, 0x40000004 },
    { ntraptable::t_0018ff28, 0x40000001 },
    { ntraptable::t_0018f9f8, 0x2 },
    { ntraptable::t_0018fa50, 0x4 },
    { ntraptable::t_0018ff38, 0x40000001 },
    { ntraptable::t_0018f4b0, 0x40000001 },
    { ntraptable::t_0018f3a8, 0x40000000 },
    { ntraptable::t_0018fbe8, 0x40000001 },
    { ntraptable::t_0018fbf8, 0x40000000 },
    { ntraptable::t_0018fcc0, 0x2 },
    { ntraptable::t_0018fce0, 0x40000001 },
    { ntraptable::t_0018f5b8, 0x40000001 },
    { ntraptable::t_0018fc20, 0x2 },
    { ntraptable::t_0018f5c8, 0x40000001 },
    { ntraptable::t_0018ff78, 0x1 },
    { ntraptable::t_0018fc40, 0x3 },
    { ntraptable::t_0018ff90, 0x40000000 },
    { ntraptable::t_0018f410, 0x2 },
    { ntraptable::t_0018ffb8, 0x40000002 },
    { ntraptable::t_00190000, 0x1 },
    { ntraptable::t_00190038, 0x2 },
    { ntraptable::t_00190058, 0x2 },
    { ntraptable::t_00190078, 0x4 },
    { ntraptable::t_00190098, 0x2 },
    { ntraptable::t_001900a8, 0x2 },
    { ntraptable::t_001900b8, 0x2 },
    { ntraptable::t_0018f5e8, 0x40000001 },
    { ntraptable::t_0018f600, 0x40000001 },
    { ntraptable::t_0018f280, 0x3 },
    { ntraptable::t_0018f428, 0x40000001 },
    { ntraptable::t_0018ff48, 0x1 },
    { ntraptable::t_0018ff60, 0x1 },
    { ntraptable::t_0018f630, 0x40000001 },
    { ntraptable::t_0018f660, 0x40000001 },
    { ntraptable::t_0018f690, 0x40000001 },
    { ntraptable::t_0018f830, 0x1 },
    { ntraptable::t_0018f1e0, 0x2 },
    { ntraptable::t_0018fc68, 0x40000001 },
    { ntraptable::t_0018f478, 0x2 },
};
