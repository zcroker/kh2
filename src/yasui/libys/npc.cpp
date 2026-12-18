/*
 * System overview: non-player characters (townspeople and other talkable characters).
 * What it does in the game: NPCs that walk their routine routes ("routine actions"), turn to face
 * Sora, react when he talks to them, step aside to give way, and stay inside their zones.
 * Main class: YS::NPC (derived from YS::STDOBJ/YS::OBJ) and its nested RTN_ACTION (routine action).
 * Key functions: NPC (ctor), _OVR_initialize, before_check/before_talk/after_talk/after_check
 * (talk sequence), talk_eye (look at the speaker), get_rtn_action/end_rtn_action/check_run_action
 * (routine actions), check_in_zone, check_friendship, npc_start_give_way/npc_check_give_way,
 * npc_face_point/npc_face_target_pos.
 * Globals: the file's static object (static_init/static_init_destruct at the end of the file).
 * Connections: YS::COLLISION and YS::ZONE for movement limits, YS::MOTION for animations,
 * YS::LOOKAT for head turns, YS::FADE for the turn fade, YS::STATUS for the battle state;
 * npc_start_friend_rtn_action ties NPC routines to party friends.
 */
// YS::NPC (0x18aac0-0x18c8b8): constructor pair, update, routine actions, static init.
// Flags -g -fno-strict-aliasing (from the _gnsa old copy 0x18c258).
#include "../../common/types.h"
#include "../../anon/tiny_auto80_solver_structs.hpp"
#include "../../kn/fvector.hpp"
#include "../../anon/tiny_auto80_queue_structs.hpp"
#include "areadata.hpp"
#include "progress.hpp"
#include <stdarg.h>
#include "../../tozawa/menu_sound.hpp"
#include "../../anon/auto80_199_queue_decls.hpp"
#include "../../anon/auto80_199_queue_structs.hpp"
#include "../../harata/libdk/ft4.hpp"
#include "../../harata/libdk/sprite.hpp"
#include "../../harata/libdk/treasure_info.hpp"
#include "../../tozawa/cmenu_top.hpp"
#include "../../tozawa/help_gra.hpp"
#include "npc.hpp"
#include "npc_obj.h"

// ---- 0018aac0 gap: C2 copy of the YS::NPC constructor 0x18aba0 (never written before)
namespace n0018aac0 {
void YS__STDOBJ__STDOBJ_base(void*) asm("YS__STDOBJ__STDOBJ_base");
void npc_trap_rtn_action_clear(void*) asm("npc_trap_rtn_action_clear");
extern void* ys_npc_vtable[] asm("ys_npc_vtable");
// Second copy of the NPC constructor (same body as YS__NPC__NPC).
void func_0018aac0(YsNpc* p) asm("func_0018aac0");
void func_0018aac0(YsNpc* p) {
    YS__STDOBJ__STDOBJ_base(p);
    p->vtable = ys_npc_vtable;
    p->npc_fade.field_4 = p->npc_fade.field_0 = 0.0f;
    p->appeal_zone_id = 0;
    npc_trap_rtn_action_clear(&p->rtn_action);
    npc_trap_rtn_action_clear(&p->saved_rtn_action);
    p->field_b00 = 0.0f;
    p->flags_588 |= 8;
    p->flags_600 = (p->flags_600 & ~0x78) | 0x18;
    p->talk_partner = 0;
    p->option_flags[0] = 0;
    p->fade_wait = 0;
    p->time_param[0] = 360.0f;
    p->time_param[1] = 720.0f;
    p->time_param[2] = 60.0f;
    p->time_param[3] = 360.0f;
    p->time_param[4] = 720.0f;
    p->time_param[5] = 180.0f;
    p->time_param[6] = 360.0f;
    p->time_param[7] = 720.0f;
    p->time_param[8] = 180.0f;
}
}  // namespace n0018aac0

// ---- 0018aba0 from src/anon/batch_w84.cpp
namespace n0018aba0 {
void YS__STDOBJ__STDOBJ_base(void*) asm("YS__STDOBJ__STDOBJ_base");
void npc_trap_rtn_action_clear(void*) asm("npc_trap_rtn_action_clear");
extern void* ys_npc_vtable[] asm("ys_npc_vtable");
// Constructor for an NPC object: builds the standard object base and sets the
// default routine action, fade and talk fields and timing parameters.
void YS__NPC__NPC(YsNpc* p) asm("YS__NPC__NPC");
void YS__NPC__NPC(YsNpc* p) {
    YS__STDOBJ__STDOBJ_base(p);
    p->vtable = ys_npc_vtable;
    p->npc_fade.field_4 = p->npc_fade.field_0 = 0.0f;
    p->appeal_zone_id = 0;
    npc_trap_rtn_action_clear(&p->rtn_action);
    npc_trap_rtn_action_clear(&p->saved_rtn_action);
    p->field_b00 = 0.0f;
    p->flags_588 |= 8;
    p->flags_600 = (p->flags_600 & ~0x78) | 0x18;
    p->talk_partner = 0;
    p->option_flags[0] = 0;
    p->fade_wait = 0;
    p->time_param[0] = 360.0f;
    p->time_param[1] = 720.0f;
    p->time_param[2] = 60.0f;
    p->time_param[3] = 360.0f;
    p->time_param[4] = 720.0f;
    p->time_param[5] = 180.0f;
    p->time_param[6] = 360.0f;
    p->time_param[7] = 720.0f;
    p->time_param[8] = 180.0f;
}
}  // namespace n0018aba0

// ---- 0018ac80 from src/anon/tiny_leaf_more.cpp
namespace n0018ac80 {
// Tests bit `flag` in the NPC's option flags.
u32 func_0018ac80(u32 npc, u32 flag, u32 a2, u32 a3) asm("_Z13func_0018ac80jjjj");
u32 func_0018ac80(u32 npc, u32 flag, u32 a2, u32 a3) {
    u32 word_base = npc, bit_index = flag, r6 = a2, r7 = a3, result = 0u, mask = 0u, word_offset = 0u;
    word_offset = (u32)(bit_index >> 5);
    mask = (u32)((s32)0u + (1));
    word_offset = (u32)(word_offset << 2);
    bit_index = (u32)(bit_index & 0x001fu);
    word_base = (u32)(word_base + word_offset);
    mask = (u32)(mask << (bit_index & 31));
    result = ((YsNpc*)word_base)->option_flags[0];
    result = (u32)(result & mask);
    result = ((u32)0u < (u32)result);
    return result;
}
}  // namespace n0018ac80

// ---- 0018aca8 from src/anon/tiny_auto80_solver.cpp
namespace n0018aca8 {
void YS__NPC__set_option_flag(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z24YS__NPC__set_option_flagjjjjjjjj");
// Sets NPC option flag `flag` in its flag words.
void YS__NPC__set_option_flag(u32 flag_word, u32 flag, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z24YS__NPC__set_option_flagjjjjjjjj");
void YS__NPC__set_option_flag(u32 flag_word, u32 flag, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 word_offset = flag >> 5;
    flag_word = (u32)((YsNpc*)flag_word)->option_flags;
    word_offset <<= 2;
    flag &= 31;
    flag_word += word_offset;
    u32 word = *(u32*)flag_word;
    u32 mask = 1u << flag;
    word |= mask;
    *(u32*)flag_word = word;
}
}  // namespace n0018aca8

// ---- 0018acd8 from src/anon/tiny_auto80_queue.cpp
namespace n0018acd8 {
// Copies an NPC's time parameter block (two 16-byte pairs and a word) from `src`.
void YS__NPC__set_time_param(u32 dst, u32 src) asm("_Z23YS__NPC__set_time_paramjj");
void YS__NPC__set_time_param(u32 dst, u32 src) {
    dst = (u32)((YsNpc*)dst)->time_param;
    u32 end = (u32)((s32)src + (32));
    do {
        *(Pair_0018acd8*)((u32)dst + (s32)(0)) = *(Pair_0018acd8*)((u32)src + (s32)(0));
        src = (u32)((s32)src + (16));
        dst = (u32)((s32)dst + (16));
    } while (src != end);
    *(u32*)((u32)dst + (s32)(0)) = *(u32*)((u32)src + (s32)(0));
}
}  // namespace n0018acd8

// ---- 0018ad18 from src/anon/batch_w1822_nsa.cpp
namespace n0018ad18 {
struct W22Ent { u32 w; u32 x[3]; };
struct W22Sub8 { u8 pad[10]; u16 n; };
struct W22Q { u8 pad[8]; W22Sub8* s; };
struct W22R { u8 pad[0x24]; s32 f24; };
struct W22Bits {
    u32 w[1];
    bool Test(u32 i) { return (w[i >> 5] >> (i & 31)) & 1; }
    void Set(u32 i) { u32* q = &w[i >> 5]; *q |= 1 << (i & 31); }
};
struct W22P;
void YS__STDOBJ___OVR_initialize(W22P*) asm("YS__STDOBJ___OVR_initialize");
W22Ent* func_0019b308(W22Q*) asm("func_0019b308");
s32 YS__NPC__RTN_ACTION__param_type_to_motion_id(u8) asm("YS__NPC__RTN_ACTION__param_type_to_motion_id");
struct W22P {
    u8 pad[0x818]; W22Q* f818; W22R* f81c;
    u8 pad2[0xa40 - 0x820]; s32 a40; s32 a44; s32 a48;
    u8 pad3[0xb04 - 0xa4c]; W22Bits bits;
    void Init() {
        a44 = 0; a40 = 2; a48 = 0;
        W22Q* q = f818;
        s32 n = q->s->n;
        W22Ent* e = func_0019b308(q);
        for (s32 j = 0; j < n; j++) {
            if ((e[j].w & 0xff0000ff) == 0x04000000) a48 = YS__NPC__RTN_ACTION__param_type_to_motion_id(((u8*)&e[j])[1]);
        }
    }
};
// NPC setup: copies its option bits from the placement data and runs its init when bit 0
// is set.
void YS__NPC___OVR_initialize(W22P* p) asm("YS__NPC___OVR_initialize");
void YS__NPC___OVR_initialize(W22P* p)
{
    YS__STDOBJ___OVR_initialize(p);
    if (p->f81c) {
        for (u32 i = 0; i < 7; i++) {
            if ((u8)((p->f81c->f24 >> i) & 1)) p->bits.Set(i);
        }
    }
    if (p->bits.Test(0)) p->Init();
}
}  // namespace n0018ad18

// ---- 0018ae30 gap: YS::NPC vtable slot (0x34ee9c), per-frame update (never written before)
namespace n0018ae30 {
void npc_exec_turn_fade(void*) asm("npc_exec_turn_fade");
void YS__NPC__check_run_action(void*) asm("YS__NPC__check_run_action");
s32 YS__STATUS__IsDisableZone() asm("YS__STATUS__IsDisableZone");
void YS__FADE__start(void*, f32, f32, f32) asm("YS__FADE__start");
void YS__OBJ___OVR_pre_exec(void*) asm("YS__OBJ___OVR_pre_exec");
static inline u8 nz(f32 v) { return v != 0.0f; }
// NPC work done before the main update each frame: checks routine actions,
// turns and fades out the NPC in disabled zones, then runs the base pre-exec.
void func_0018ae30(YsNpc* p) asm("func_0018ae30");
void func_0018ae30(YsNpc* p) {
    if ((p->option_flags[0] & 1) == 1) p->flags_108 |= 4;
    else YS__NPC__check_run_action(p);
    npc_exec_turn_fade(p);
    u8* t = p->unit_arg_p;
    if (t && t[28] == 2) {
        YsFade* s = &p->fade;
        if (!nz(s->field_4) && !YS__STATUS__IsDisableZone() && !(((YsUnitGroup*)p->unit_group)->flags & 8)) {
            if (++p->fade_wait >= 5) {
                if (!(p->flags_7f8 & 0x10)) {
                    f32 c = 10.0f;
                    YS__FADE__start(s, 1.0f, 0.0f, c);
                }
                p->flags_7f8 |= 0x10;
            }
        } else p->fade_wait = 0;
    }
    if (p->fade_wait || nz(p->fade.field_4)) p->flags_108 |= 0x40;
    else p->flags_108 &= ~0x40;
    YS__OBJ___OVR_pre_exec(p);
}
}  // namespace n0018ae30

// ---- 0018af98 gap: YS::NPC vtable slot (0x34eea8), forwards to the base (never written before)
namespace n0018af98 {
void YS__STDOBJ___OVR_post_exec(u8*) asm("YS__STDOBJ___OVR_post_exec");
void func_0018af98(u8* p) asm("func_0018af98");
void func_0018af98(u8* p) { YS__STDOBJ___OVR_post_exec(p); }
}  // namespace n0018af98

// ---- 0018afb0 gap: YS::NPC vtable slot (0x34eebc) (never written before)
namespace n0018afb0 {
// NPC jump setup: tells its controller, sets the jump flag and clears its jump motions.
void func_0018afb0(YsNpc* p) asm("func_0018afb0");
void func_0018afb0(YsNpc* p) {
    YsNpcVObj* o = p->ctl_npc;
    ((void (*)(YsNpcVObj*, YsNpc*, f32))o->vt[3])(o, p, 0.0f);
    p->flags_108 |= 0x4000000;
    p->jump_fall_motion = -1;
    p->jump_land_motion = -1;
}
}  // namespace n0018afb0

// ---- 0018b008 from src/anon/misc_1.cpp
namespace n0018b008 {
void func_0018b008(void* self) asm("_Z13func_0018b008Pv");
void func_0018b008(void* self) {}
}  // namespace n0018b008

// ---- 0018b010 from src/anon/batch_w1788.cpp
namespace n0018b010 {
struct W1788V4 {
    f32 x, y, z, w;
    W1788V4() {}
    W1788V4& operator=(const W1788V4& o) {
                                                            
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline W1788V4 operator-(const W1788V4& a, const W1788V4& b) {
    W1788V4 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline f32 W1788_norm(W1788V4* v) {
    f32 len;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)\n\t.set reorder"
        : "=f"(len) : "r"(v) : "$8", "memory");
    return len;
}
W1788V4* YS__OBJ__get_pos() asm("YS__OBJ__get_pos");
void func_0018b008(void*, W1788V4*, void*, W1788V4*) asm("func_0018b008");
// Turns an NPC towards a point.
void npc_face_point(void* a, W1788V4* p, void* c) asm("npc_face_point");
void npc_face_point(void* a, W1788V4* p, void* c) {
    W1788V4 d;
    d = *p - *YS__OBJ__get_pos();
    W1788_norm(&d);
    func_0018b008(a, &d, c, p);
}
}  // namespace n0018b010

// ---- 0018b0c8 from src/anon/tiny_auto80_queue.cpp
namespace n0018b0c8 {
u32 ys_obj_get_aim_pos(...) asm("ys_obj_get_aim_pos");
u32 npc_face_point(...) asm("npc_face_point");
// Turns an NPC towards the target's aim position at the given speed.
void npc_face_target_pos(u32 npc, u32 target, u32 speed) asm("_Z19npc_face_target_posjjj");
void npc_face_target_pos(u32 npc, u32 target, u32 speed) {
    u8 tmp[16];
    u32 npc_copy = npc;
    u32 speed_copy = speed;
    ys_obj_get_aim_pos((u32)tmp);
    npc_face_point(npc_copy, (u32)tmp, speed_copy);
}
}  // namespace n0018b0c8

// ---- 0018b110 from src/anon/batch_w65.cpp
namespace n0018b110 {
s32 npc_is_turn_fading(void*) asm("npc_is_turn_fading");
void YS__FADE__exec(void*) asm("YS__FADE__exec");
void func_0016aeb8(void*, f32) asm("func_0016aeb8");
void YS__LOOKAT__start(void*, void*, s32, f32) asm("YS__LOOKAT__start");
// NPC turn: steps the turn fade, sets the facing from it, and when the turn ends starts
// the queued look-at.
void npc_exec_turn_fade(YsNpc* p) asm("npc_exec_turn_fade");
void npc_exec_turn_fade(YsNpc* p) {
    if (!npc_is_turn_fading(p)) return;
    YS__FADE__exec(&p->npc_fade);
    func_0016aeb8(p, p->turn_base + p->turn_delta * p->npc_fade.field_0);
    if (npc_is_turn_fading(p)) return;
    if (p->lookat_after_fade) {
        YS__LOOKAT__start(p->lookat, p->lookat_target, 0, 20.0f);
        p->lookat_after_fade = 0;
    }
}
}  // namespace n0018b110

// ---- 0018b198 from src/anon/tiny_auto80_queue.cpp
namespace n0018b198 {
// Returns whether the NPC's turn fade is still running.
u32 npc_is_turn_fading(u32 npc) asm("_Z18npc_is_turn_fadingj");
u32 npc_is_turn_fading(u32 npc) {
    u32 fading = 1u;
    if (((YsNpc*)npc)->npc_fade.field_4 == 0.0f) {
        fading = 0u;
    }
    return (u32)(fading & 0xffu);
}
}  // namespace n0018b198

// ---- 0018b1b8 from src/anon/tiny_auto80_fptr4.cpp
namespace n0018b1b8 {
u32 func_0018c598(u32, u32, u32, u32) asm("_Z13func_0018c598jjjj");
// Runs an NPC's routine action.
u32 func_0018b1b8(u32 npc, u32 a1, u32 a2, u32 a3) asm("_Z13func_0018b1b8jjjj");
u32 func_0018b1b8(u32 npc, u32 a1, u32 a2, u32 a3) {
    u32 r4 = npc, r5 = a1, r6 = a2, r7 = a3, result;
    r5 = r4;
    r4 = (u32)&((YsNpc*)r4)->rtn_action;
    u32 (*fp_call4_0018c598)(u32, u32, u32, u32) = func_0018c598;
    result = fp_call4_0018c598(r4, r5, r6, r7);
    return result;
}
}  // namespace n0018b1b8

// ---- 0018b1d8 from src/anon/tiny_auto80_queue.cpp
namespace n0018b1d8 {
// Returns 1 if the NPC turns its eyes to look at the player when talking (option flags
// 0x10 and 0x40 off).
u32 YS__NPC__talk_eye(u32 npc) asm("_Z17YS__NPC__talk_eyej");
u32 YS__NPC__talk_eye(u32 npc) {
    u32 flags = ((YsNpc*)npc)->option_flags[0];
    u32 flag_40 = (u32)(flags & 0x0040u);
    flags = (u32)(flags & 0x0010u);
    u32 no_eye;
    no_eye = 0u;
    if (flags != 0u) goto L1;
    if (flag_40 == 0u) goto L2;
L1:
    no_eye = 1u;
L2:
    return (u32)(no_eye ^ 1u);
}
}  // namespace n0018b1d8

// ---- 0018b200 from src/anon/batch_w43.cpp
namespace n0018b200 {
s32 func_001883d8(u8*, void*) asm("func_001883d8");
void func_001880b0(u8*, void*) asm("func_001880b0");
// NPC routine step: runs the NPC's "before_check" script function if the script has one.
void YS__NPC__before_check(YsNpc* p) asm("YS__NPC__before_check");
void YS__NPC__before_check(YsNpc* p) {
    u8* s = p->act_bytes;
    if (p->entry_bytes[4] == 15) {
        if (func_001883d8(s, (u8*)"before_check")) func_001880b0(s, (u8*)"before_check");
    }
}
}  // namespace n0018b200

// ---- 0018b270 from src/anon/tiny_auto80_queue.cpp
namespace n0018b270 {
void YS__NPC__after_talk(f32) asm("_Z19YS__NPC__after_talkf");
void func_0018b270(void) asm("_Z13func_0018b270v");
void func_0018b270(void) {
    YS__NPC__after_talk(0.0f);
}
}  // namespace n0018b270

// ---- 0018b288 from src/anon/batch_wcx.cpp
namespace n0018b288 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
V4* YS__OBJ__get_pos(void*) asm("YS__OBJ__get_pos");
void func_0016aef0(void*, V4*) asm("func_0016aef0");
s32 YS__OBJ__is_exist(u8*) asm("YS__OBJ__is_exist");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");
// Before an NPC talks: turns it toward point `v` unless option flag 0x10 is set; for entry type 15
// also starts motion 50 on its talk partner.
void YS__NPC__before_talk(YsNpc* npc, V4* v, f32 x) asm("YS__NPC__before_talk");
void YS__NPC__before_talk(YsNpc* npc, V4* v, f32 x)
{
    if (!(npc->option_flags[0] & 0x10)) {
        V4 d;
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&d), "r"(v), "r"(YS__OBJ__get_pos(npc)) : "memory");                          
        func_0016aef0(npc, &d);
    }
    if (npc->entry_bytes[4] != 15) return;
    u8* partner = npc->talk_partner;
    if (partner && YS__OBJ__is_exist(partner)) YS__MOTION__start_2(npc->talk_partner + 320, 50, x, 0.0f);
}
}  // namespace n0018b288

// ---- 0018b338 from src/anon/batch_w265.cpp
namespace n0018b338 {
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");
s32 YS__OBJ__is_exist(u8*) asm("YS__OBJ__is_exist");
s32 YS__LOOKAT__is_exec(u8*) asm("YS__LOOKAT__is_exec");
void func_001b0700(u8*, f32) asm("func_001b0700");
void npc_rtn_action_reset(u8*) asm("npc_rtn_action_reset");
s32 func_001883d8(u8*, const char*) asm("func_001883d8");
void func_001880b0(u8*, const char*) asm("func_001880b0");
struct Q265g { u8 pad[8]; u8* t; u8 pad1[2620]; s32 a; u8 pad2[180]; f32 f2816; u32 b0 : 1; u32 rest : 31; Q265g* o; };
// NPC after talking: for routine state 15 restarts its motion (and its partner's); when
// not in a special mode stops the look-at, resets the routine action and timer; then
// runs the "after_talk" script if present.
void YS__NPC__after_talk(Q265g* p, f32 x) asm("YS__NPC__after_talk");
void YS__NPC__after_talk(Q265g* p, f32 x) {
    u8* q;
    if (p->t[4] != 15) return;
    { s32 a; if (p->b0) a = p->a; else a = 0; YS__MOTION__start_2((u8*)p + 320, a, x, 0.0f); }
    if (p->o && YS__OBJ__is_exist((u8*)p->o)) {
        s32 a; if (p->b0) a = p->a; else a = 0; YS__MOTION__start_2((u8*)p->o + 320, a, x, 0.0f);
    }
    if (!p->b0) {
        q = (u8*)p + 1184;
        if (YS__LOOKAT__is_exec(q)) func_001b0700(q, 0.0f);                          
        ((YsNpc*)p)->saved_rtn_action.kind = 4;
        npc_rtn_action_reset((u8*)&((YsNpc*)p)->rtn_action);
        p->f2816 = ((YsNpc*)p)->time_param[2] + 60.0f;
    }
    p = (Q265g*)((u8*)p + 768);
    if (func_001883d8((u8*)p, "after_talk")) func_001880b0((u8*)p, "after_talk");
}
}  // namespace n0018b338

// ---- 0018b478 from src/anon/batch_w1646.cpp
namespace n0018b478 {
#define W1646_QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct W1646Vec {
    f32 x, y, z, w;
    W1646Vec& operator=(const W1646Vec& o) { if (this != &o) W1646_QCOPY(this, &o); return *this; }
} __attribute__((aligned(16)));
struct W1646Hd { s32 f04; s32 f08; s32 f0c; };
struct W1646Act {
    s32 type;
    W1646Hd h;
    W1646Vec v10;
    s32 f20;
    u8 f24;
    f32 f28;
    f32 f2c;
    u8 f30;
    u8 f31;
    W1646Vec v40;
    f32 f50;
};
struct W1646Npc {
    u8 pad[0xa40];
    W1646Act act;
    W1646Act prev;
    f32 timer;
    u8 padb04[0xc];
    f32 fb10;
    f32 fb14;
    u8 padb18[4];
    f32 fb1c;
    f32 fb20;
};
static inline void w1646_vnorm(W1646Vec* v) {
    f32 len;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
        : "=f"(len) : "r"(v) : "$8", "memory");
}
static inline f32 w1646_vdot(const W1646Vec* a, const W1646Vec* b) {
    f32 d;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvmul.xyz $vf1, $vf1, $vf2\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0"
        : "=f"(d) : "r"(a), "r"(b) : "$8", "memory");
    return d;
}
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
s32 func_001c0cd8(W1646Npc*) asm("func_001c0cd8");
void npc_rtn_action_tick_timer(W1646Act*) asm("npc_rtn_action_tick_timer");
s32 npc_collides_with_player(W1646Npc*, s32) asm("npc_collides_with_player");
void npc_rtn_action_reset(W1646Act*) asm("npc_rtn_action_reset");
f32 w1646_angle(f32, f32) asm("_Z16kn__vrandf_rangejjjjjjjj");
W1646Npc* npc_find_friend_partner(W1646Npc*, s32*) asm("npc_find_friend_partner");
void YS__OBJ__get_dir(W1646Vec*, W1646Npc*) asm("YS__OBJ__get_dir");
void npc_start_friend_rtn_action(W1646Npc*, s32, W1646Npc*, u8, f32) asm("npc_start_friend_rtn_action");
void YS__NPC__check_in_zone(W1646Npc*) asm("YS__NPC__check_in_zone");
// Per-frame check of an NPC's routine actions: ticks the action timer, resets it
// on player contact, starts paired actions with a facing friend NPC and checks
// zone entry.
void YS__NPC__check_run_action(W1646Npc* o) asm("YS__NPC__check_run_action");
void YS__NPC__check_run_action(W1646Npc* o) {
    if (func_001c0cd8(o)) return;
    npc_rtn_action_tick_timer(&o->act);
    f32 t = o->timer;
    if (t > 0.0f) o->timer = t - dk_vsync_func_frame_time;
    s32 type = o->act.type;
    if (type != 4) {
        if (o->prev.type != 4 || (t = o->timer) <= 0.0f) {
            if (npc_collides_with_player(o, 5)) {
                if (o->act.type != 0) o->prev = o->act;
                npc_rtn_action_reset(&o->act);
                o->act.f50 = w1646_angle(o->fb10, o->fb14);
                o->act.type = 4;
                o->act.h.f04 = 2;
                o->act.f24 = 0;
                o->act.f31 = 1;
                return;
            }
            type = o->act.type;
        }
    }
    if ((u32)(type - 4) >= 2) {
        if (o->prev.type == 5 && !((t = o->timer) <= 0.0f)) return;
        s32 ids[2];
        W1646Npc* other = npc_find_friend_partner(o, ids);
        if (other) {
            if (o->act.type != 0) o->prev = o->act;
            W1646Vec va;
            W1646Vec vb;
            u8 front = 1;
            f32 ang = w1646_angle(o->fb1c, o->fb20);
            YS__OBJ__get_dir(&va, o);
            YS__OBJ__get_dir(&vb, other);
            f32 zero = 0.0f;
            vb.y = zero;
            va.y = zero;
            w1646_vnorm(&va);
            w1646_vnorm(&vb);
            if (zero <= w1646_vdot(&va, &vb)) front = 0;
            npc_start_friend_rtn_action(o, ids[0], other, 1, ang);
            npc_start_friend_rtn_action(other, ids[1], o, front, ang);
            return;
        }
    }
    if ((t = o->timer) <= 0.0f) {
        o->timer = 0.0f;
        YS__NPC__check_in_zone(o);
    }
}
}  // namespace n0018b478

// ---- 0018b7f8 from src/anon/batch_w79.cpp
namespace n0018b7f8 {
typedef unsigned int u128 __attribute__((mode(TI)));
struct Q16 {
    u128 v;
    Q16() {}
    Q16(const Q16& o) {
        asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
    }
    Q16& operator=(const Q16& o) {
        if (this != &o)
            asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
};
Q16* YS__OBJ__get_pos(void*) asm("YS__OBJ__get_pos");
s32 YS__UNIT_GROUP__get_in_rtn_appeal_zone(void*, Q16*) asm("YS__UNIT_GROUP__get_in_rtn_appeal_zone");
void npc_rtn_action_reset(void*) asm("npc_rtn_action_reset");
s32 func_0019b308(void*) asm("func_0019b308");
void YS__NPC__RTN_ACTION__lot(void*, Q16*, u32, s32, s32, f32, f32) asm("YS__NPC__RTN_ACTION__lot");
// Checks whether an NPC is inside a routine-action "appeal" zone of its unit
// group and, when it enters one, picks a routine action from the zone's table.
void YS__NPC__check_in_zone(YsNpc* npc) asm("YS__NPC__check_in_zone");
void YS__NPC__check_in_zone(YsNpc* npc) {
    Q16 pos = *YS__OBJ__get_pos(npc);                          
    void* group;
    s32 id;
    ((f32*)&pos)[1] -= 10.0f;
    group = npc->unit_group;
    if (group == 0) return;
    id = YS__UNIT_GROUP__get_in_rtn_appeal_zone(group, &pos);
    if (id == npc->appeal_zone_id) return;
    {
        YsNpcRtnAction* rtn_action = &npc->rtn_action;
        if (rtn_action->reached == 0) {
            npc_rtn_action_reset(rtn_action);
            if (id != 0) {
                Q16* cur_pos = YS__OBJ__get_pos(npc);                          
                void* tt = npc->unit_group;
                u32 group_param = ((YsUnitGroup*)tt)->data->entry_count;
                YS__NPC__RTN_ACTION__lot(rtn_action, cur_pos, group_param, func_0019b308(tt), id, npc->time_param[6], npc->time_param[7]);
            }
        }
    }
    npc->appeal_zone_id = id;
}
}  // namespace n0018b7f8

// ---- 0018b8e0 from src/anon/batch_w2370.cpp
namespace n0018b8e0 {
struct Obj_w2370 { u8 pad[0x588]; u32 flags; u8 pad2[0xa70 - 0x58c]; u8 busy; };
Obj_w2370* npc_find_colliding_obj(void*, s32) asm("npc_find_colliding_obj");
s32 YS__NPC__check_friendship(void*, void*) asm("YS__NPC__check_friendship");
// Finds an NPC partner: the object touching this NPC, if it is a free NPC and both like
// each other; writes both friendship values to `out`.
Obj_w2370* npc_find_friend_partner(void* npc, s32* out) asm("npc_find_friend_partner");
Obj_w2370* npc_find_friend_partner(void* npc, s32* out) {
    Obj_w2370* partner = npc_find_colliding_obj(npc, 0);
    if (partner == 0) return 0;
    if ((partner->flags & 8) && !partner->busy) {
        s32 friendship = YS__NPC__check_friendship(npc, partner);
        s32 friendship_back = YS__NPC__check_friendship(partner, npc);
        Obj_w2370* result;
        if (friendship && friendship_back) {
            out[0] = friendship;
            out[1] = friendship_back;
            result = partner;
        } else result = 0;
        return result;
    }
}
}  // namespace n0018b8e0

// ---- 0018b988 from src/anon/auto80_199_queue.cpp
namespace n0018b988 {
// Makes an NPC step aside for another NPC ahead of it on its route when the two are not
// friends.
void npc_check_give_way(u32 npc) asm("_Z18npc_check_give_wayj");
void npc_check_give_way(u32 npc) {
    u32 self = npc;
    if (((YsNpc*)npc)->rtn_action.reached != 0) return;

    u32 obstacle = npc_find_obj_ahead(npc, 0);
    if (obstacle == 0) return;
    if ((((YsNpc*)obstacle)->flags_588 & 8) == 0) return;

    u32 friendship = YS__NPC__check_friendship(self, obstacle);
    u32 friendship_back = YS__NPC__check_friendship(obstacle, self);
    if (friendship != 0) return;
    if (friendship_back != 0) return;
    npc_start_give_way(self, obstacle);
}
}  // namespace n0018b988

// ---- 0018ba28 from src/anon/batch_w77.cpp
namespace n0018ba28 {
void npc_rtn_action_reset(void*) asm("npc_rtn_action_reset");
void npc_set_sidestep_dir(void*, void*, f32) asm("npc_set_sidestep_dir");
// Makes NPC `a` step aside for `b`: resets its routine action and starts a
// side-step for a set time.
void npc_start_give_way(YsNpc* a, YsNpc* b) asm("npc_start_give_way");
void npc_start_give_way(YsNpc* a, YsNpc* b)
{
    YsNpc* hi = a;
    YsNpc* lo = b;
    if (!(a->movement[3] > b->movement[3])) {
        hi = b;
        lo = a;
    }
    f32 k = 120.0f;
    npc_rtn_action_reset(&hi->rtn_action);
    hi->rtn_action.timer = k;
    hi->rtn_action.timed = 1;
    hi->rtn_action.field_4 = 1;
    hi->rtn_action.target = (u8*)lo;
    hi->rtn_action.change_dir = 0;
    hi->rtn_action.kind = 3;
    npc_set_sidestep_dir(hi, lo, 200.0f);
    npc_rtn_action_reset(&lo->rtn_action);
    lo->rtn_action.timer = k;
    lo->rtn_action.timed = 1;
    lo->rtn_action.kind = 7;
}
}  // namespace n0018ba28

// ---- 0018bae8 from src/anon/batch_w1545.cpp
namespace n0018bae8 {
struct W1545E18 { u8 used; u8 pad[3]; s32 id; u8 pad2[8]; };
struct W1545Hd { u8 pad[10]; u16 n; };
struct W1545H18 { u8 pad[8]; W1545Hd* hdr; };
struct W1545O18 { u8 pad[0x818]; W1545H18* h; };
s32 YS__OBJ__SearchByEntry(s32) asm("YS__OBJ__SearchByEntry");
W1545E18* func_0019b308(W1545H18*) asm("func_0019b308");
// NPC: returns the friendship entry for the given object, or 0.
W1545E18* YS__NPC__check_friendship(W1545O18* self, s32 key) asm("YS__NPC__check_friendship");
W1545E18* YS__NPC__check_friendship(W1545O18* self, s32 key) {
    W1545H18* a = self->h;
    u16 n = a->hdr->n;
    W1545E18* p = func_0019b308(a);
    for (s32 i = 0; i < n; i++) {
        if (p[i].used == 0 && YS__OBJ__SearchByEntry(p[i].id) == key) return &p[i];
    }
    return 0;
}
}  // namespace n0018bae8

// ---- 0018bb70 from src/anon/auto80_199_queue.cpp
namespace n0018bb70 {
// Starts an NPC's friend routine action (kind 5) with partner `partner` for a set time,
// optionally turning to face the partner.
void npc_start_friend_rtn_action(u32 npc, u32 friend_param, u32 partner, u32 flag, float f12) asm("_Z27npc_start_friend_rtn_actionjjjjf");
void npc_start_friend_rtn_action(u32 npc, u32 friend_param, u32 partner, u32 flag, float f12) {
    YsNpc* self = (YsNpc*)npc;
    u32 flag_u8 = flag & 0xFF;
    u32 partner_copy = partner;
    u32 param = friend_param;

    npc_rtn_action_reset((u32)&self->rtn_action);
    self->rtn_action.timer = f12;
    self->rtn_action.timed = 1;
    self->rtn_action.kind = 5;
    self->rtn_action.target = (u8*)partner_copy;
    self->rtn_action.field_4 = 1;
    self->rtn_action.change_dir = (u8)flag_u8;
    self->rtn_action.motion_id = YS__NPC__RTN_ACTION__param_type_to_motion_id(((YsNpcFriendRtnParam*)param)->type);
}
}  // namespace n0018bb70

// ---- 0018bbf8 from src/anon/batch_w36.cpp
namespace n0018bbf8 {
u32 YS__NPC__get_start_rtn_action(u32, u32, u32, u32) asm("_Z29YS__NPC__get_start_rtn_actionjjjj");
u32 YS__OBJ__get_pos(void) asm("YS__OBJ__get_pos");
u32 npc_rtn_action_motion_reached(void*, u32) asm("npc_rtn_action_motion_reached");
void YS__NPC__rtn_action_set_reached(void*, u32) asm("YS__NPC__rtn_action_set_reached");
// NPC routine action: returns 0 if its point was already reached; otherwise tests whether the
// motion has reached it now, marks it reached if so, and returns that result.
u32 YS__NPC__get_start_rtn_action(u32 npc, u32, u32, u32) {
    YsNpcRtnAction* rtn_action = &((YsNpc*)npc)->rtn_action;
    if (rtn_action->reached) return 0;
    u32 reached = npc_rtn_action_motion_reached(rtn_action, YS__OBJ__get_pos());
    if (reached) YS__NPC__rtn_action_set_reached(rtn_action, 1);
    return reached;
}
}  // namespace n0018bbf8

// ---- 0018bc60 from src/anon/batch_w83.cpp
namespace n0018bc60 {
struct Info32 {
    u32 f0, f4, f8, f12;
    u32 pad[4];
    Info32() { f12 = 0; }
};
void* YS__OBJ__search_collision(void*, void*, s32) asm("YS__OBJ__search_collision");
void YS__COLLISION__set(Info32*, void*, void*) asm("YS__COLLISION__set");
void* YS__OBJ__Each(void*) asm("YS__OBJ__Each");
s32 func_0016bff0(void*) asm("func_0016bff0");
s32 state_dispatch_0_1_3(Info32*, Info32*) asm("state_dispatch_0_1_3");
// Finds another object of a different kind whose collision in `group` touches `obj`'s
// collision; returns it or 0. Used by NPCs to see if their path is blocked.
void* npc_find_colliding_obj(void* obj, void* group) asm("npc_find_colliding_obj");
void* npc_find_colliding_obj(void* obj, void* group) {
    void* collision = YS__OBJ__search_collision(obj, group, -1);
    if (!collision) return 0;
    Info32 hit_self;
    YS__COLLISION__set(&hit_self, obj, collision);
    void* it = 0;
    Info32 hit_other;
    while ((it = YS__OBJ__Each(it))) {
        if (func_0016bff0(it) == func_0016bff0(obj)) continue;
        void* other_collision = YS__OBJ__search_collision(it, group, -1);
        if (!other_collision) continue;
        YS__COLLISION__set(&hit_other, it, other_collision);
        if (state_dispatch_0_1_3(&hit_self, &hit_other)) return it;
    }
    return 0;
}
}  // namespace n0018bc60

// ---- 0018bd50 from src/anon/batch_w66.cpp
namespace n0018bd50 {
struct S18b { u8 pad[12]; u32 f12; u8 pad2[16]; S18b() { f12 = 0; } };
u32 YS__OBJ__search_collision(u32, u32, s32) asm("YS__OBJ__search_collision");
void YS__COLLISION__set(S18b*, u32, u32) asm("YS__COLLISION__set");
s32 state_dispatch_0_1_3(S18b*, S18b*) asm("state_dispatch_0_1_3");
extern u32 ys_player asm("ys_player");
// Returns 1 if the NPC's collision in `group` touches the player's collision, otherwise
// 0.
s32 npc_collides_with_player(u32 obj, u32 group) asm("npc_collides_with_player");
s32 npc_collides_with_player(u32 obj, u32 group) {
    u32 collision = YS__OBJ__search_collision(obj, group, -1);
    if (!collision) return 0;
    S18b hit_self;
    YS__COLLISION__set(&hit_self, obj, collision);
    u32 player = ys_player;
    S18b hit_player;
    if (player) {
        u32 player_collision = YS__OBJ__search_collision(player, 1, -1);
        if (!player_collision) return 0;
        YS__COLLISION__set(&hit_player, player, player_collision);
        if (state_dispatch_0_1_3(&hit_self, &hit_player)) return 1;
    }
    return 0;
}
}  // namespace n0018bd50

// ---- 0018be00 from src/anon/batch_w1949.cpp
namespace n0018be00 {
struct W1949Vec {
    f32 x, y, z, w;
    W1949Vec() {}
    W1949Vec(const W1949Vec& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
} __attribute__((aligned(16)));
struct W1949Hit { s32 a; f32 b; s32 x8; s32 c; W1949Vec v; W1949Hit() { c = 0; } };
struct W1949Obj { u8 pad[0x850]; W1949Vec p; };
static inline void w1949_scalew(W1949Vec* v) {
    asm volatile("lqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
        : : "r"(v), "f"(v->w) : "$8", "memory");
}
static inline void w1949_add(W1949Vec* d, W1949Vec* s) {
    asm volatile("lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
        : : "r"(d), "r"(s) : "memory");
}
void* YS__OBJ__search_collision(W1949Obj*, s32, s32) asm("YS__OBJ__search_collision");
void YS__COLLISION__set(W1949Hit*, W1949Obj*, void*) asm("YS__COLLISION__set");
W1949Obj* YS__OBJ__Each(W1949Obj*) asm("YS__OBJ__Each");
s32 func_0016bff0(W1949Obj*) asm("func_0016bff0");
s32 state_dispatch_0_1_3(W1949Hit*, W1949Hit*) asm("state_dispatch_0_1_3");
void npc_set_sidestep_dir(W1949Obj*, W1949Obj*, f32) asm("npc_set_sidestep_dir");
// Looks for an object of `group` in front of the NPC (collision probe ahead of
// it) and starts a side-step if one blocks the way. Returns the object found.
W1949Obj* npc_find_obj_ahead(W1949Obj* npc, s32 group) asm("npc_find_obj_ahead");
W1949Obj* npc_find_obj_ahead(W1949Obj* npc, s32 group) {
    void* collision = YS__OBJ__search_collision(npc, group, -1);
    if (collision == 0) return 0;
    W1949Hit hit_self;
    YS__COLLISION__set(&hit_self, npc, collision);
    hit_self.b = hit_self.b + hit_self.b;
    W1949Vec offset = npc->p; w1949_scalew(&offset); w1949_add(&hit_self.v, &offset);
    W1949Hit hit_other;
    W1949Obj* other = 0;
    while ((other = YS__OBJ__Each(other)) != 0) {
        if (func_0016bff0(other) == func_0016bff0(npc)) continue;
        collision = YS__OBJ__search_collision(other, group, -1);
        if (collision == 0) continue;
        YS__COLLISION__set(&hit_other, other, collision);
        hit_other.b = hit_other.b + hit_other.b;
        W1949Vec other_offset = other->p; w1949_scalew(&other_offset); w1949_add(&hit_other.v, &other_offset);
        if (state_dispatch_0_1_3(&hit_self, &hit_other)) { npc_set_sidestep_dir(npc, other, hit_other.b); return other; }
    }
    return 0;
}
}  // namespace n0018be00

// ---- 0018bfa0 from src/anon/batch_w286.cpp
namespace n0018bfa0 {
#define QCOPY_bfa0(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QV_bfa0 {
    f32 x, y, z, w;
    QV_bfa0() {}
    QV_bfa0(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }
    QV_bfa0(const QV_bfa0& o) { QCOPY_bfa0(this, &o); }
    QV_bfa0& operator=(const QV_bfa0& o) { if (this != &o) QCOPY_bfa0(this, &o); return *this; }
} __attribute__((aligned(16)));
static inline f32 normalize_bfa0(QV_bfa0* v) {
    f32 len;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)" : "=f"(len) : "r"(v) : "$8", "memory");
    return len;
}
static inline QV_bfa0 operator-(const QV_bfa0& a, const QV_bfa0& b) {
    QV_bfa0 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline QV_bfa0 operator+(const QV_bfa0& a, const QV_bfa0& b) {
    QV_bfa0 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline QV_bfa0 cross_bfa0(const QV_bfa0& a, const QV_bfa0& b) {
    QV_bfa0 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf3, $vf0, $vf0\n\tvopmula.xyz ACC, $vf1, $vf2\n\tvopmsub.xyz $vf3, $vf2, $vf1\n\tsqc2 $vf3, 0(%0)" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline void scale_bfa0(QV_bfa0* v, f32 k) {
    asm volatile("lqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(v), "f"(k) : "$8", "memory");
}
struct Act_bfa0 { u8 pad[0xa80]; QV_bfa0 xa80; };
static inline QV_bfa0 operator*(const QV_bfa0& a, f32 k) {
    QV_bfa0 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "f"(k) : "$8", "memory");
    return r;
}
#define QCOPY_b0a8(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QV_b0a8 {
    f32 x, y, z, w;
    QV_b0a8() {}
    QV_b0a8(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }
    QV_b0a8(const QV_b0a8& o) { QCOPY_b0a8(this, &o); }
} __attribute__((aligned(16)));
QV_bfa0* YS__OBJ__get_pos(void*) asm("YS__OBJ__get_pos");
// Sets an NPC's sidestep direction: the unit vector from it toward a point `dist` to the side of
// the other object (perpendicular to the line between them).
void npc_set_sidestep_dir(Act_bfa0* a, void* b, f32 dist) asm("npc_set_sidestep_dir");
void npc_set_sidestep_dir(Act_bfa0* a, void* b, f32 dist) {
  QV_bfa0 d = *YS__OBJ__get_pos(a) - *YS__OBJ__get_pos(b);                          
  normalize_bfa0(&d);
  QV_bfa0 c = cross_bfa0(d, QV_bfa0(0.0f, 1.0f, 0.0f, 0.0f));
  normalize_bfa0(&c);
  scale_bfa0(&c, dist);
  QV_bfa0 s = *YS__OBJ__get_pos(b) + c;
  QV_bfa0 t = s - *YS__OBJ__get_pos(a);                          
  normalize_bfa0(&t);
  a->xa80 = t;
}
}  // namespace n0018bfa0

// ---- 0018c150 from src/anon/batch_w78.cpp
namespace n0018c150 {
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
struct W78VecC { f32 x,y,z,w; W78VecC(const W78VecC& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); } } __attribute__((aligned(16)));
static inline W78Vec operator-(const W78Vec& a, const W78Vec& b) { W78Vec r; vsub(&r, &a, &b); return r; }
struct W78Hdr { u32 a, b, c, d; };
struct W78St {
    W78Hdr h;
    W78Vec v1;
    u32 x20; u8 x24; f32 x28, x2c; u8 x30, x31;
    W78Vec v2;
    f32 x50;
};
void YS__NPC__rtn_action_set_reached(W78St*, s32) asm("YS__NPC__rtn_action_set_reached");
void npc_rtn_action_reset(W78St*) asm("npc_rtn_action_reset");
// Ends the NPC's current routine action: saves it, resets it and sets the wait time for
// its kind.
void YS__NPC__end_rtn_action(YsNpc* p) asm("YS__NPC__end_rtn_action");
void YS__NPC__end_rtn_action(YsNpc* p) {
    W78St* s = (W78St*)&p->rtn_action;
    *(W78St*)&p->saved_rtn_action = *s;
    YS__NPC__rtn_action_set_reached(s, 0);
    npc_rtn_action_reset(s);
    s32 m = p->rtn_action.kind;
    f32 f;
    switch (m) {
    case 4: f = p->time_param[2]; break;
    case 5: f = p->time_param[5]; break;
    default: f = p->time_param[8]; break;
    }
    p->field_b00 = f;
}
}  // namespace n0018c150

// ---- 0018c240 from src/anon/batch_w1665.cpp
namespace n0018c240 {
u8* YS__NPC__get_rtn_action(u8* p) asm("YS__NPC__get_rtn_action");
u8* YS__NPC__get_rtn_action(YsNpc* p) { return (u8*)&p->rtn_action; }
}  // namespace n0018c240

// ---- 0018c250 from src/yasui/libys/npc.cpp
namespace YS {
u8 NPC::is_rtn_change_dir() {
    return reinterpret_cast<const NPCLayout*>(this)->rtn_change_dir;
}
}  // namespace YS

// ---- 0018c258 from src/anon/sweep_0018c258_gnsa.cpp
namespace n0018c258 {
struct QW18c { f32 x, y, z, w;
    QW18c() {}
    QW18c(const QW18c& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    QW18c& operator=(const QW18c& o) { if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); return *this; }
} __attribute__((aligned(16)));
static inline QW18c operator-(const QW18c& a, const QW18c& b) {
    QW18c r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline f32 Normalize18c(QW18c* v) {
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
                 : "=f"(r) : "r"(v) : "$8", "memory");
    return r;
}
struct Obj18c {
    u8 p0[2624]; s32 kind; s32 mode; s32 p2632; Obj18c* tgt; QW18c v2640; u8 p1[2688 - 2656]; QW18c v2688;
};
void YS__OBJ__get_dir(QW18c*, Obj18c*) asm("YS__OBJ__get_dir");
QW18c* YS__OBJ__get_pos(Obj18c*) asm("YS__OBJ__get_pos");
s32 npc_rtn_action_is_active(s32*) asm("npc_rtn_action_is_active");
s32 ctarget_0019ba60_18c(Obj18c*) asm("_Z17YS__OBJ__is_existjjjj");
extern Obj18c* ys_player asm("ys_player");
// Returns the direction an NPC should face during its routine action: toward the
// action target if one is active, otherwise its current direction.
QW18c YS__NPC__get_rtn_action_dir(Obj18c* o) asm("YS__NPC__get_rtn_action_dir");
QW18c YS__NPC__get_rtn_action_dir(Obj18c* o) {
    QW18c dir;
    YS__OBJ__get_dir(&dir, o);
    if (npc_rtn_action_is_active(&o->kind) && o->mode) {
        QW18c pos(*YS__OBJ__get_pos(o));
        pos.y = 0.0f;
        if (o->kind == 3) {
            Obj18c* t = o->tgt;
            if (t && ctarget_0019ba60_18c(t)) return o->v2688;
        } else {
            switch (o->mode) {
            case 1: {
                Obj18c* t = o->tgt;
                if (t && ctarget_0019ba60_18c(t)) {
                    QW18c tp(*YS__OBJ__get_pos(t));
                    tp.y = 0.0f;
                    dir = tp - pos;
                    Normalize18c(&dir);
                }
                break;
            }
            case 3:
                dir = o->v2640 - pos;
                Normalize18c(&dir);
                break;
            case 2: {
                Obj18c* t = ys_player;
                if (t) {
                    QW18c tp(*YS__OBJ__get_pos(t));
                    tp.y = 0.0f;
                    dir = tp - pos;
                    Normalize18c(&dir);
                }
                break;
            }
            }
        }
    }
    return dir;
}
}  // namespace n0018c258

// ---- 0018c408 gap: C2 copy of 0x18c420 (never written before)
namespace n0018c408 {
void npc_rtn_action_reset(void*) asm("_Z20npc_rtn_action_resetPv");
void func_0018c408(BD_VALUE* bd) asm("func_0018c408");
void func_0018c408(BD_VALUE* bd) { npc_rtn_action_reset(bd); }
}  // namespace n0018c408

// ---- 0018c420 from src/anon/tiny.cpp
namespace n0018c420 {
void npc_rtn_action_reset(void*) asm("_Z20npc_rtn_action_resetPv");
void npc_trap_rtn_action_clear(BD_VALUE* bd) asm("_Z25npc_trap_rtn_action_clearP8BD_VALUE");
void npc_trap_rtn_action_clear(BD_VALUE* bd) { npc_rtn_action_reset(bd); }
}  // namespace n0018c420

// ---- 0018c438 (RTN_ACTION clear; store order written rotated to get the retail schedule under -g)
namespace n0018c438 {
// Resets an NPC routine action to empty.
void npc_rtn_action_reset(YsNpcRtnAction* p) asm("_Z20npc_rtn_action_resetjjjj");
void npc_rtn_action_reset(YsNpcRtnAction* p) {
    p->reached = 0;
    p->kind = 0;
    p->field_4 = 0;
    p->target = 0;
    p->zone = 0;
    p->timed = 0;
}
}  // namespace n0018c438

// ---- 0018c458 from src/anon/tiny_auto80_queue.cpp
namespace n0018c458 {
// NPC routine action: returns 1 if it is timed or in a zone.
u32 npc_rtn_action_is_active(u32 rtn_action) asm("_Z24npc_rtn_action_is_activej");
u32 npc_rtn_action_is_active(u32 rtn_action) {
    u32 active = 0u;
    if (((YsNpcRtnAction*)rtn_action)->timed != 0u) goto L1;
    if (((YsNpcRtnAction*)rtn_action)->zone == 0) goto L2;
L1:
    active = 1u;
L2:
    return active;
}
}  // namespace n0018c458

// ---- 0018c480 from src/anon/tiny.cpp
namespace n0018c480 {
void YS__NPC__rtn_action_set_reached(u32 rtn_action, u32 value, u32 a2, u32 a3) asm("_Z31YS__NPC__rtn_action_set_reachedjjjj");
void YS__NPC__rtn_action_set_reached(u32 rtn_action, u32 value, u32 a2, u32 a3) {
    (void)a2;
    (void)a3;
    u32 value_u8 = value & 0x00ffu;
    ((YsNpcRtnAction*)rtn_action)->reached = (u8)value_u8;
}
}  // namespace n0018c480

// ---- 0018c490 from src/anon/batch_w54.cpp
namespace n0018c490 {
f32 YS__ZONE__get_box_ratio(void*) asm("YS__ZONE__get_box_ratio");
// Returns nonzero when the NPC's timed routine action has reached its target in
// its zone (box ratio check).
s32 npc_rtn_action_motion_reached(YsNpcRtnAction* rtn_action) asm("npc_rtn_action_motion_reached");
s32 npc_rtn_action_motion_reached(YsNpcRtnAction* rtn_action) {
    s32 reached = 1;
    if (!rtn_action->timed) {
        void* motion = rtn_action->zone;
        reached = 0;
        if (motion) {
            bool lt = rtn_action->field_2c < 0.5f;
            f32 box_ratio = YS__ZONE__get_box_ratio(motion);
            reached = 1;
            if (lt) {
                if (!(rtn_action->box_ratio <= box_ratio)) reached = 0;
            } else {
                if (!(box_ratio <= rtn_action->box_ratio)) reached = 0;
            }
        }
    }
    return reached;
}
}  // namespace n0018c490

// ---- 0018c528 from src/anon/batch_w1744.cpp
namespace n0018c528 {
// Converts an NPC routine action parameter type to the motion id it plays.
s32 YS__NPC__RTN_ACTION__param_type_to_motion_id(u32 param_type) asm("YS__NPC__RTN_ACTION__param_type_to_motion_id");
s32 YS__NPC__RTN_ACTION__param_type_to_motion_id(u32 param_type) {
    s32 motion_id = 0;
    switch (param_type) {
    case 2: motion_id = 287; break;
    case 0: case 1: motion_id = 0; break;
    case 3: break;
    case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13:
        motion_id = param_type + 279; break;
    }
    return motion_id;
}
}  // namespace n0018c528

// ---- 0018c570 from src/anon/tiny_auto80_queue.cpp
namespace n0018c570 {
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
// Counts down an NPC routine action's timer by the frame time.
void npc_rtn_action_tick_timer(u32 rtn_action) asm("_Z25npc_rtn_action_tick_timerj");
void npc_rtn_action_tick_timer(u32 rtn_action) {
    f32 timer = ((YsNpcRtnAction*)rtn_action)->timer;
    if (0.0f < timer) {
        f32 frame_time = *(f32*)((u32)&dk_vsync_func_frame_time + (s32)(0));
        frame_time = (f32)(timer - frame_time);
        ((YsNpcRtnAction*)rtn_action)->timer = frame_time;
    }
}
}  // namespace n0018c570

// ---- 0018c598 from src/anon/batch_w1791.cpp
namespace n0018c598 {
struct Uc4Tgt { u8 pad[0x154]; s32 state; u8 pad2[0xa4c - 0x158]; u32 id; };
struct Uc4 { s32 kind; u8 pad4[8]; Uc4Tgt* tgt; u8 pad10[0x20]; u8 on; u8 pad31[0x1f]; f32 time; };
s32 npc_collides_with_player(u32, s32) asm("npc_collides_with_player");
s32 YS__OBJ__is_exist(Uc4Tgt*) asm("YS__OBJ__is_exist");
// NPC routine action check: returns 1 when the action is off or timed out.
u32 u_call4_0018c598(u32 a, u32 b, u32 c, u32 d) asm("_Z16u_call4_0018c598jjjj");
u32 u_call4_0018c598(u32 a, u32 b, u32 c, u32 d) {
    Uc4* u = (Uc4*)a;
    if (!u->on) return 1;
    if (u->time <= 0.0f) return 1;
    if (u->kind == 4 && !npc_collides_with_player(b, 5)) return 1;
    if (u->kind == 5 && (!YS__OBJ__is_exist(u->tgt) || u->tgt->id != b || u->tgt->state == 50)) return 1;
    return 0;
}
}  // namespace n0018c598

// ---- 0018c650 from src/anon/batch_w318.cpp
namespace n0018c650 {
#define QCOPY318(d, s) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(d), "r"(s) : "$8", "memory")
struct Q318 {
    union { u32 v[4]; f32 f[4]; };
    Q318() {}
    Q318(f32 x, f32 y, f32 z, f32 w) { f[0] = x; f[1] = y; f[2] = z; f[3] = w; }
    Q318(const Q318& o) { QCOPY318(this, &o); }
    Q318& operator=(const Q318& o) {
        if (this != &o) QCOPY318(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
struct E318c { u8 b0, b1, b2, b3; union { f32 x; s32 ix; }; f32 y, z; };
struct H318 { u16 h0, h2; };
struct O318 { u8 pad[108]; H318* h; };
struct R318c { s32 a; s32 b; s32 c; s32 d; Q318 q; O318* obj; u8 b36; u8 pad[3]; f32 f40; f32 f44; u8 pad2[32]; f32 f80; };
u32 kn__vrand(int) asm("kn__vrand");
void npc_rtn_action_reset(R318c*) asm("npc_rtn_action_reset");
int YS__NPC__RTN_ACTION__param_type_to_motion_id(int) asm("YS__NPC__RTN_ACTION__param_type_to_motion_id");
int YS__OBJ__SearchByEntry(s32) asm("YS__OBJ__SearchByEntry");
f32 kn__vrandf(f32) asm("kn__vrandf");
f32 YS__ZONE__get_box_ratio(O318*, Q318) asm("YS__ZONE__get_box_ratio");
f32 kn__vrandf_range(f32, f32) asm("kn__vrandf_range");
// Picks a random routine action for an NPC from table `tab` (weighted by percent) and fills in
// `rtn_action`: motion, optional partner object or position, a random value in `fa`..`fb` and the
// zone box ratio. Returns 1 if an action was chosen, else 0.
int YS__NPC__RTN_ACTION__lot(R318c* rtn_action, Q318* v, int n, E318c* tab, O318* obj, f32 fa, f32 fb) asm("YS__NPC__RTN_ACTION__lot");
int YS__NPC__RTN_ACTION__lot(R318c* rtn_action, Q318* v, int n, E318c* tab, O318* obj, f32 fa, f32 fb) {
    E318c* sel = 0;
    int acc = 0;
    E318c* special_entry = 0;
    int roll = (int)kn__vrand(100);                        
    for (int i = 0; i < n; i++) {
        if (tab[i].b0 == obj->h->h2) {
            if (tab[i].b1 == 3) special_entry = &tab[i];
            else {
                int weight = tab[i].b2;
                if (roll >= acc && roll < acc + weight) sel = &tab[i];
                acc += weight;
            }
        }
    }
    if (sel) {
    npc_rtn_action_reset(rtn_action);
    rtn_action->a = sel->b1 == 1 ? 6 : 2;
    rtn_action->c = YS__NPC__RTN_ACTION__param_type_to_motion_id(sel->b1);
    switch (sel->b3) {
    case 1:
        rtn_action->b = 1;
        rtn_action->d = YS__OBJ__SearchByEntry(sel->ix);
        break;
    case 2:
        rtn_action->b = 2;
        break;
    case 3: {
        rtn_action->b = 3;
        rtn_action->q = Q318(sel->x, sel->y, sel->z, 0.0f);
        break;
    }
    case 0:
    default:
        rtn_action->b = 0;
    }
    rtn_action->b36 = 0;
    if (special_entry && kn__vrand(100) < special_entry->b2) rtn_action->b36 = 1;
    rtn_action->obj = obj;
    rtn_action->f40 = kn__vrandf(1.0f);
    rtn_action->f44 = YS__ZONE__get_box_ratio(rtn_action->obj, *v);
    rtn_action->f80 = kn__vrandf_range(fa, fb);
    return 1;
    }
    return 0;
}
}  // namespace n0018c650

// ---- 0018c868 from src/anon/batch_wcx2.cpp
namespace n0018c868 {
extern f32 D_01c60be8 asm("D_01c60be8");
void YS__NPC__static_init_destruct(u32, u32, u32, u32) asm("_Z29YS__NPC__static_init_destructjjjj");
void YS__NPC__static_init_destruct(u32 initialize_p, u32 priority, u32, u32) {
    if (priority == 0xffff && initialize_p == 1) D_01c60be8 = 0.34906584f;
}
}  // namespace n0018c868

// ---- 0018c898 from src/anon/tiny_wrappers_more.cpp
namespace n0018c898 {
u32 YS__NPC__static_init_destruct(u32, u32, u32, u32) asm("_Z29YS__NPC__static_init_destructjjjj");
u32 YS__NPC__static_init(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z20YS__NPC__static_initjjjj");
u32 YS__NPC__static_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS__NPC__static_init_destruct(0x00000001u, 0x0000ffffu, a2, a3);
}
}  // namespace n0018c898
