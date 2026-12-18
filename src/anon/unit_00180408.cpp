/*
 * System overview: the second part of the motion code (YS::MOTION), after motion.cpp.
 * What it does in the game: answers questions about the current animation (length, loop top,
 * is it looping, is there a motion), captures a pose, adjusts feet with IK, starts and stops the
 * effects and sounds tied to motion events, and switches walk to run.
 * Main functions: YS::MOTION (get_length, get_loop_top, is_loop_motion, is_in_loop,
 * get_motion, get_first_motion_data, capture, check_ik, make_ik_adjust, exec_effect,
 * disable_effect_add/is_disable_effect, play_se, walk_to_run), motion_update_se.
 * Connections: YS::ANMATR range/trigger events, YS::MOTIONSET, YS::CHANGEFORM; layout in
 * yasui/libys/motion_obj.h.
 */
#include "../common/types.h"
#include "../yasui/libys/motion_obj.h"
#include "../yasui/libys/obj_obj.h"
#include "../yasui/libys/areadata.h"

// YS::MOTION, second part (0x180378-0x180f28): the rest of src/yasui/libys/motion.cpp from the capture
// helper 0x180378 (this part needs strict aliasing, the first part does not). Effects
// linked to a motion, the anmatr flags, YS::VOICE::stop and the id tables; incl. the never-written
// 0x180d88. Each function keeps the declarations of the source it was matched in (namespace gN); every
// symbol is bound by asm label.

namespace YS {
class MOTION {
public:
    u32 is_no_motion() asm("_ZN2YS6MOTION12is_no_motionEv");
};
}  // namespace YS

// 00180378 (src/anon/batch_wcx2.cpp): the motion capture helper
namespace g40 {
void YS__MOTION__clear_queue(u8*) asm("YS__MOTION__clear_queue");  // obj_walk_children
u32 YS__MOTION__id_to_num(u8*, u32) asm("YS__MOTION__id_to_num");
u32 YS__MOTION__start_id(u8*, u32) asm("YS__MOTION__start_id");
void YS__MOTION___Capture(u32, u32, u32, u8*, u32, f32) asm("YS__MOTION___Capture");
// Captures a motion: clears the motion queue and starts motion `cur` at time `x` without
// blending.
void YS__MOTION__capture(u8* p, u8* obj, u32 cur, f32 x) asm("_Z19YS__MOTION__capturePhPhjf");
void YS__MOTION__capture(u8* p, u8* obj, u32 cur, f32 x) {
    YS__MOTION__clear_queue((u8*)&((YsObj*)obj)->motion_obj);  // obj_walk_children
    u32 r = YS__MOTION__start_id(p, YS__MOTION__id_to_num(p, cur));
    YsMotion* m = (YsMotion*)p;
    YsObj* w = (YsObj*)obj;
    u32 o = (u32)m->obj;
    YS__MOTION___Capture(o, r, m->capture_a, obj, o + 1160, x);
    w->motion_obj.cur = cur;
    w->motion_obj.capture_mset = (u32)m->mset;
}
}  // namespace g40

// 00180408 (src/anon/batch_w13.cpp)
namespace g41 {
void* bar_find_nth(void*, s32, s32) asm("bar_find_nth");  // entry_array_find_nth
extern void (*yi_mcard_command_table[])(void);
typedef s32 (*VFn2)(void*, s32);

// Returns the motion data (entry type 9) from a .bar file, or 0 if it has none.
u32 ys_motion_get_motion_data(void* a0, void* a1) {
    BarEntry* v;
    if (a1 && (v = (BarEntry*)bar_find_nth(a1, 9, 0)) != 0) return v->data;  // entry_array_find_nth
    return 0;
}
}  // namespace g41

// 00180448 (src/anon/batch_w8026.c)
namespace g42 {
/* 00180448 */
struct VObj;
struct VObjVt { void* a; void* b; s32 (*get)(struct VObj*); };
struct VObj { struct VObjVt* vt; };
struct Obj180 { u8 pad[0x14]; s32 mode; u8 pad2[0x14]; f32 div; f32 base; };
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
s32 YS__MOTION__id_to_num(struct Obj180*, s32) asm("YS__MOTION__id_to_num");
s32 YS__MOTION__start_id(struct Obj180*, s32) asm("YS__MOTION__start_id");
struct VObj* ys_motion_get_motion_data(struct Obj180*, s32) asm("ys_motion_get_motion_data");
f32 to_2f9a38(f32, f32) asm("to_2f9a38");

// Motion: when switching between walk and run, returns the matching time in the new
// animation; otherwise `y`.
f32 YS__MOTION__walk_to_run(struct Obj180* o, s32 n, f32 x, f32 y) {
    s32 ok = (u32)(n - 1) < 2;
    if ((u32)(o->mode - 1) < 2 && ok) {
        f32 t = (o->base + dk_vsync_func_frame_time + x) / o->div;
        struct VObj* v = ys_motion_get_motion_data(o, YS__MOTION__start_id(o, YS__MOTION__id_to_num(o, n)));
        f32 c = v->vt->get(v);
        return to_2f9a38(c * t, c);
    }
    return y;
}
}  // namespace g42

// 00180510 (src/anon/auto80_199_queue.cpp)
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

namespace g43 {
typedef void (*Fn0)(void);
typedef void (*Fn2)(u32, u32);
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
typedef void (*VCall4)(Obj*, u32);
u32 YS__MOTION__id_to_num(...) asm("YS__MOTION__id_to_num");
u32 YS__MOTION__start_id(u32 a0, u32 a1) asm("YS__MOTION__start_id");
u32 ys_motion_get_motion_data(u32 a0, u32 a1) asm("ys_motion_get_motion_data");
struct Vtbl_00180510 {
    u8 pad0[8];

s32 (*fn8)(void *);

u8 padC[16];

float (*fn28)(void *);

};
struct Obj_00180510 {
    Vtbl_00180510 *vt;

};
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

// Returns 1 if the object's current motion loops (its loop top frame is before its last
// frame), otherwise 0.
u32 YS__MOTION__is_loop_motion(u32 a0) {
    u32 result = 0;

    u32 v0 = YS__MOTION__id_to_num(a0);
    v0 = YS__MOTION__start_id(a0, v0);

    Obj_00180510 *s0 = (Obj_00180510 *)ys_motion_get_motion_data(a0, v0);
    if (s0 != 0) {
        float f20 = s0->vt->fn28(s0);
        s32 v1 = s0->vt->fn8(s0);
        if (f20 < (float)v1) {
            result = 1;
        }
    }

    return result;
}
}  // namespace g43

// 001805a8 (src/anon/batch_w14.cpp)
namespace gX {
void worker_start(void*, s32, void (*)(void), s32) asm("worker_start");
s32 YS__MOTION__id_to_num(void*, s32) asm("YS__MOTION__id_to_num");
s32 YS__MOTION__start_id(void*, s32) asm("YS__MOTION__start_id");
s32 ys_motion_get_motion_data(void*, s32) asm("ys_motion_get_motion_data");
void* func_00102c18(s32, s32, void (*)(void)) asm("func_00102c18");
void LOCKON_dtor(void*) asm("_ZN2YS6LOCKOND1Ev");
void TargetCamera_change(u32*) asm("_ZN2dk12TargetCamera6changeEPN2YS6TARGETE");
s32 MOTION_is_exist(void*, s32) asm("_ZN2YS6MOTION8is_existEi");
void INDICATION_disable(u8*) asm("_ZN2YS10INDICATION7disableEv");
void u_call4_001d2210(u32, u32, u32, u32) asm("_Z16u_call4_001d2210jjjj");
void dk_obj2d_is_registered(u32) asm("_Z22dk_obj2d_is_registeredjjjj");

s32 MOTION_is_exist(void* m, s32 i) {
    return ys_motion_get_motion_data(m, YS__MOTION__start_id(m, YS__MOTION__id_to_num(m, i))) != 0;
}
}  // namespace gX

// 001805e8 (src/anon/batch_w9.cpp)
namespace gX {
u32 YS__OBJ__collect_collisions18(u32, u32) asm("YS__OBJ__collect_collisions18");
u32 YS__OBJ__SearchByPart(u32) asm("YS__OBJ__SearchByPart");
u32 func_001d14a0(void) asm("func_001d14a0");
void YS__CHANGEFORM__Capture(u32, u32) asm("YS__CHANGEFORM__Capture");
extern u32 dk_blind_collision_buf asm("dk_blind_collision_buf");
extern u32 dk_blind_collision_count asm("dk_blind_collision_count");
void bc_make(void) asm("_ZN2dk14BlindCollision4makeEv");
void trap_obj_search_by_part(u32* v) asm("_ZN2YS23trap_obj_search_by_partEP8BD_VALUE");
void trap_player_capture_form(u32* v) asm("_ZN2YS24trap_player_capture_formEP8BD_VALUE");
void reset_anmatr_flag(u8* m) asm("_ZN2YS6MOTION17reset_anmatr_flagEv");
void group_enable(void* g, s32 i) asm("_ZN2YS10UNIT_GROUP6EnableEi");
void reset_special_command(u8* c) asm("_ZN2YS14PLAYER_COMMAND21reset_special_commandEv");
void effect_angle(u8* e) asm("_ZN3ryj6EFFECT5angleEv");
void jm_unload(u8* j) asm("_ZN2Tz6JmInfo6UnloadEz");

// Clears the motion's animation attribute flags.
void reset_anmatr_flag(u8* m) {
    YsMotion* t = (YsMotion*)m;
    t->anmatr_28 = 0;
    t->anmatr_20 &= 0x7183;
    t->flags_24 &= ~1;
    t->flags_24 &= ~2;
}
}  // namespace gX

// 00180618 (src/anon/batch_w55.cpp)
namespace g46 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct Q16 { u32 w[4]; } __attribute__((aligned(16)));
static inline void copyQ(void* d, const void* s) {
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
}
static inline bool isPos(f32 f) { return f > 0.0f; }
struct HeapW55;
void* operator new[](unsigned int, HeapW55*) asm("func_001063f0");
typedef void (*CbW55)(u8*, u32);
void func_0016bd60(u32, s32) asm("func_0016bd60");
u32 YS__OBJ__Each(u32) asm("YS__OBJ__Each");
s32 func_0016a040(u32) asm("func_0016a040");
void YS__OBJ__stop(u32, u32, f32) asm("YS__OBJ__stop");
extern s8 ys_action_zero_vector_guard asm("ys_action_zero_vector_guard");
extern V4 ys_action_zero_vector asm("ys_action_zero_vector");
void func_0017bef8(void) asm("func_0017bef8");
void func_002fd188(void (*)(void)) asm("func_002fd188");  // pool_alloc_block
s32 func_00180cd0(u8*) asm("func_00180cd0");
void kn__Friend__disableInertia(u32, u32, u32, u32) asm("_Z26kn__Friend__disableInertiajjjj");
void YS__OBJ__StopAllByType(u32, u32, u32, u32) asm("_Z22YS__OBJ__StopAllByTypejjjj");
Q16* YS__ACTION__calc_movement(Q16*) asm("_Z25YS__ACTION__calc_movementjjjj");
u32 YS__MOTION__is_in_loop(u8*) asm("_Z22YS__MOTION__is_in_loopjjjj");
void AddDeadEffect(void*) asm("_ZN2YS6EFFECT13AddDeadEffectEPN3ryj6EFFECTE");
void MissionFailed(void) asm("_ZN2YS7MISSION6FailedEv");
s32 Select_isCreated(u8*) asm("_ZN2Tz6Select9isCreatedEz");
s32 Ti__MGUnitSeq__find_pair_value(u32, u32, u32, u32) asm("_Z30Ti__MGUnitSeq__find_pair_valuejjjj");
void TutorialWidgetCtor(u8*, s32) asm("_ZN4menu14TutorialWidgetC1Ei");
const char* _setlocale_r(u32, u32, u32, u32) asm("_Z12_setlocale_rjjjj");

// Returns 1 when a motion is past its loop point (not holding and time is beyond the
// loop start).
u32 YS__MOTION__is_in_loop(u8* p) {
    u32 r = 0;
    if (!func_00180cd0(p)) {
        if (!isPos(((YsMotion*)p)->hold)) {
            u8* o = ((YsMotion*)p)->anim;
            if ((*(f32 (**)(void*))(*(u8**)o + 28))(o) <= ((YsMotion*)p)->time) r = 1;
        }
    }
    return r;
}
}  // namespace g46

// 00180698 (src/anon/auto80_199_queue.cpp)
namespace g47 {
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
u32 YS__MOTION__id_to_num(...) asm("YS__MOTION__id_to_num");
u32 YS__MOTION__start_id(u32 a0, u32 a1) asm("YS__MOTION__start_id");
u32 ys_motion_get_motion_data(u32 a0, u32 a1) asm("ys_motion_get_motion_data");
u32 YS__MOTION__get_motion(u32 a0, u32 a1) asm("YS__MOTION__get_motion");
typedef u32 (*Fn001c9110)(u32);
typedef u32 (*VirtFn)(Obj*, Arg*);
typedef u32 (*Func_001db610_cb)(u32, u32);
typedef s32 (*Cb_0028d730)(u32);
typedef u32 (*Method1)(u32);

// Returns the motion data for animation id `a1`: the current one if it is already
// playing, otherwise looks the id up in the motion list.
u32 YS__MOTION__get_motion(u32 motion, s32 a1) {
    if (a1 >= 0) {
        if ((u32)a1 != (u32)((YsMotion*)motion)->cur) {
            u32 v0 = YS__MOTION__id_to_num(motion, (u32)a1);
            v0 = YS__MOTION__start_id(motion, v0);
            return ys_motion_get_motion_data(motion, v0);
        }
    }
    return (u32)((YsMotion*)motion)->anim;
}
}  // namespace g47

// 001806f8 (src/anon/auto80_199_queue.cpp)
namespace g48 {
typedef void (*Fn0)(void);
typedef void (*Fn2)(u32, u32);
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
typedef void (*VCall4)(Obj*, u32);
u32 YS__MOTION__id_to_num(...) asm("YS__MOTION__id_to_num");
u32 YS__MOTION__start_id(u32 a0, u32 a1) asm("YS__MOTION__start_id");
u32 ys_motion_get_motion_data(u32 a0, u32 a1) asm("ys_motion_get_motion_data");
u32 YS__MOTION__get_motion(u32 a0, u32 a1) asm("YS__MOTION__get_motion");
struct Vtbl_001806f8 {
    u8 pad0[8];

s32 (*fn8)(void*);

};
struct Obj_001806f8 {
    Vtbl_001806f8 *vt;

};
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

// Motion: returns the length of animation `a1` (or the current one).
float YS__MOTION__get_length(u32 motion, s32 a1) {
    if (a1 < 0 || (u32)a1 == (u32)((YsMotion*)motion)->cur) {
        return ((YsMotion*)motion)->length;
    }

    YS__MOTION__get_motion(motion, (u32)a1);
    Obj_001806f8 *o = (Obj_001806f8 *)YS__MOTION__get_motion(motion, (u32)a1);
    return (float)o->vt->fn8(o);
}
}  // namespace g48

// 00180770 (src/anon/batch_w10.cpp)
namespace g49 {
typedef void (*VFn)(void*);
void* YS__MOTION__get_motion(void) asm("YS__MOTION__get_motion");

void YS__MOTION__get_loop_top(void) {
    void* o = YS__MOTION__get_motion();
    (*(VFn*)(*(u8**)o + 28))(o);
}
}  // namespace g49

// 001807a0 (src/anon/tiny_auto80_queue.cpp)
namespace g50 {
typedef void (*Fn_002cec50)(u32, u32);
typedef void (*Fn_002cf170)(u32, u32, u32, u32);
typedef u32  (*Fn_002cf1b8)(u32, u32);
typedef void (*Fn_002ead20)(u32, u32, u32);
typedef void (*Fn_002ebc38)(u32, u32, f32);
typedef void (*Fn_002ecdb0)(u32);
typedef void (*Fn_002ecdf8)(u32, u32);
typedef void (*Fn_002ece48)(u32, u32);
typedef void (*Fn_002ed478)(u32);
typedef void (*Fn_002f0798)(u32);
typedef void (*Fn_002f07c8)(u32);
extern "C" u32 YS__ANMATR__each_trigger_event(...) asm("YS__ANMATR__each_trigger_event");

// Runs the trigger events of the current animation attribute data, if any.
void func_001807a0(u32 a0) {
    u32 a1 = a0;
    u32 t7 = *(u32*)((u32)a0 + (s32)(16));
    if (t7 != 0u) {
        YS__ANMATR__each_trigger_event(t7, a1);
    }
}
}  // namespace g50

// 001807d0 (src/anon/tiny_auto80_queue.cpp)
namespace g51 {
typedef void (*Fn_002cec50)(u32, u32);
typedef void (*Fn_002cf170)(u32, u32, u32, u32);
typedef u32  (*Fn_002cf1b8)(u32, u32);
typedef void (*Fn_002ead20)(u32, u32, u32);
typedef void (*Fn_002ebc38)(u32, u32, f32);
typedef void (*Fn_002ecdb0)(u32);
typedef void (*Fn_002ecdf8)(u32, u32);
typedef void (*Fn_002ece48)(u32, u32);
typedef void (*Fn_002ed478)(u32);
typedef void (*Fn_002f0798)(u32);
typedef void (*Fn_002f07c8)(u32);
extern "C" u32 YS__ANMATR__each_range_event(...) asm("YS__ANMATR__each_range_event");

// Runs the range events of the current animation attribute data, if any.
void func_001807d0(u32 a0) {
    u32 a1 = a0;
    u32 t7 = *(u32*)((u32)a0 + (s32)(16));
    if (t7 != 0u) {
        YS__ANMATR__each_range_event(t7, a1);
    }
}
}  // namespace g51

// 00180800 (src/anon/tiny_auto80_fptr4.cpp)
namespace g52 {

// Stores a motion's loop value (field 28); when it is 0, also sets flag 0x100000 on the owning
// object.
void func_00180800(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r13, r14, r15;
    *(u32*)((u32)r4 + (s32)(28)) = r5;
    if (r5 == 0u) {
        r15 = *(u32*)((u32)r4 + (s32)(8));
        r13 = (u32)(0x0010u << 16);
        r14 = *(u32*)((u32)r15 + (s32)(264));
        r14 = (u32)(r14 | r13);
        *(u32*)((u32)r15 + (s32)(264)) = r14;
    }
}
}  // namespace g52

// target tables of 0x180828 (two rows of 5)
extern "C" const s32 ys_motion_default_raw_ids[2][5] = { { 7, 6, 5, 4, -1 }, { 1, 0, -1, 0, 0 } };

// 00180828 (src/anon/batch_w51.cpp)
namespace g53 {
u32 kn__Vif1PacketBuffer__addRefPacket_2(u32, u32, u32, u32, u32) asm("_Z36kn__Vif1PacketBuffer__addRefPacket_2jjjj");
u32 YS__MOTION__get_first_motion_data(u32, u32, u32, u32) asm("_Z33YS__MOTION__get_first_motion_datajjjj");
u32 YS__BATTLE_REPORT__get_result_picture_kind(u32, u32, u32, u32) asm("_Z42YS__BATTLE_REPORT__get_result_picture_kindjjjj");
void worldmap__CloseUpCamera__static_init_body(u32, u32, u32, u32) asm("_Z41worldmap__CloseUpCamera__static_init_bodyjjjj");
void Ti__MG_ALEscape__exec(u32, u32, u32, u32) asm("_Z21Ti__MG_ALEscape__execjjjj");
typedef s32 (*VFnI)(void*);
typedef void (*VFn)(void*);
typedef void (*VFn1)(void*, u32);
struct Pkt { u16 h0; u8 b2; u8 b3; u32 w4; u32 w8; u32 w12; };
union PktCursor { Pkt* p; u32 u; u16 h; };
s32 YS__MOTIONSET__is_raw(void*) asm("YS__MOTIONSET__is_raw");
u32 func_001a97b8(u32, s32) asm("func_001a97b8");
u32 ys_motion_get_motion_data(void*, u32) asm("ys_motion_get_motion_data");
extern s32 ys_motion_default_raw_ids[] asm("ys_motion_default_raw_ids");
extern s32 ys_motion_default_ids[] asm("ys_motion_default_ids");

// Returns the first motion of a motion set found from the default motion id list (raw or
// normal list).
u32 YS__MOTION__get_first_motion_data(u32 a0, u32, u32, u32) {
    u32* p = (u32*)a0;
    if (*p == 0) return 0;
    s32* t = YS__MOTIONSET__is_raw(p) ? ys_motion_default_raw_ids : ys_motion_default_ids;
    s32 id;
    while ((id = *t++) >= 0) {
        u32 r = func_001a97b8(*p, id);
        if (r) return ys_motion_get_motion_data(p, r);
    }
    return 0;
}
}  // namespace g53

// 001808c0 (src/anon/batch_w98.cpp)
namespace g54 {
struct Ent180 { u8 pad[6]; u16 id; u8 pad2[10]; s16 val; };
struct Slot180 { u8 pad[32]; };
struct Obj180 { u8 pad[8]; u8* body; u8 pad2[248]; u32 active : 1; };
s32 YS__OBJ__is_hit_bg(u8*) asm("YS__OBJ__is_hit_bg");
Ent180* func_0016bba8(u8*, s32, Ent180*) asm("func_0016bba8");
void kn__IKAdjust__set(Slot180*, u32, u16, s32, s32, f32) asm("kn__IKAdjust__set");
void kn__IKAdjust__terminate(Slot180*) asm("kn__IKAdjust__terminate");

// Fills buf with one slot per type-10 then type-11 child of the body, then terminates the list.
void YS__MOTION__make_ik_adjust(Obj180* o, Slot180* buf) {
    if (!o->active || (((YsObj*)o->body)->flags_108 & 0x40000000)
        || (!YS__OBJ__is_hit_bg(o->body) && !(((YsObj*)o->body)->flags_588 & 0x20))) {
        kn__IKAdjust__terminate(buf);
        return;
    }
    s32 n = 0;
    Ent180* e = 0;
    while ((e = func_0016bba8(o->body, 10, e)) != 0) {
        kn__IKAdjust__set(&buf[n], ((YsObj*)o->body)->field_8b0, e->id, 0, 1, e->val);
        n++;
    }
    while ((e = func_0016bba8(o->body, 11, e)) != 0) {
        kn__IKAdjust__set(&buf[n], ((YsObj*)o->body)->field_8b0, e->id, 1, 1, e->val);
        n++;
    }
    kn__IKAdjust__terminate(&buf[n]);
}
}  // namespace g54

// 00180a10 (src/anon/batch_w85.cpp)
namespace g55 {
u8* func_00102c18(s32, s32, void (*)(void)) asm("func_00102c18");
void func_00102788(u32, s32, s32, void (*)(void)) asm("func_00102788");
typedef s32 (*PartFn)(void*);
void YS__PLAYER___OVR_attack(u8*) asm("YS__PLAYER___OVR_attack");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");
void func_0017f5e0(u8*, s32, s32, f32, f32) asm("func_0017f5e0");
#define TAIL     YS__PLAYER___OVR_attack(o); \
        if (*(u8**)(o + 3096)) { f32 z = 0.0f; \
            YS__MOTION__start_2(*(u8**)(o + 3096) + 320, 151, z, z); \
            func_0017f5e0(*(u8**)(o + 3096) + 320, 0, 0, z, z); }
static inline void vu_mcopy(f32 (*d)[4], const u8* s) {
    asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                 : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory");
}
static inline void vu_minv(f32 (*d)[4], f32 (*s)[4]) {
    asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tqmfc2 $11, $vf0\n\tlqc2 $vf4, 48(%1)\n\t"
                 "pextlw $12, $9, $8\n\tpextuw $13, $9, $8\n\tpextlw $14, $11, $10\n\tpextuw $15, $11, $10\n\t"
                 "pcpyld $8, $14, $12\n\tpcpyud $9, $12, $14\n\tpcpyld $10, $15, $13\n\t"
                 "qmtc2 $8, $vf1\n\tqmtc2 $9, $vf2\n\tqmtc2 $10, $vf3\n\t"
                 "vmulax.xyz ACC, $vf1, $vf4x\n\tvmadday.xyz ACC, $vf2, $vf4y\n\tvmaddz.xyz $vf4, $vf3, $vf4z\n\tvsub.xyz $vf4, $vf0, $vf4\n\t"
                 "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsqc2 $vf4, 48(%0)"
                 : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}
struct Obj180 { u8 p0[8]; void* f8; u8 p12[396]; u16 ids[16]; s32 n; };
struct It180 { u8 p0[16]; u32 flags; u8 p20[12]; };
static inline u32 it180_on(It180* e) { return e->flags & 1; }
s32 kn__IKAdjust__is_terminator(It180*) asm("kn__IKAdjust__is_terminator");
u16 kn__IKAdjust__getBone(It180*) asm("kn__IKAdjust__getBone");
void func_0016c698(void*, u16, It180*) asm("func_0016c698");

// Updates the IK bones of a motion: reads the bone list, and starts IK for every bone
// that was not active before.
void YS__MOTION__check_ik(Obj180* o, It180* it) {
    u16 old[16];
    s32 i, j, n = o->n;
    for (i = 0; i < n; i++) old[i] = o->ids[i];
    o->n = 0;
    while (!kn__IKAdjust__is_terminator(it)) {
        if ((u8)it180_on(it)) {
            u16 id = kn__IKAdjust__getBone(it);
            o->ids[o->n++] = id;
            for (j = 0; j < n; j++) if (old[j] == id) goto next;
            func_0016c698(o->f8, id, it);
        }
    next:
        it++;
    }
}
}  // namespace g55

// 00180b10 (src/anon/batch_w62.cpp)
namespace g56 {
struct VObj1246 { u32 (**vt)(...); };
typedef u32 (*Fn1246)(VObj1246*, u32, u32, u32, u32, u8, u32);
void func_002fd188(void (*)(void)) asm("func_002fd188");  // pool_alloc_block
struct Slot180 { u32 obj; u32 key; };
u32 YS__STDOBJ__call_se(u32, u32) asm("YS__STDOBJ__call_se");  // check_div1000_500

// Ensures `key` has an object in the 8-slot table (filled into the last free slot).
void YS__MOTION__play_se(u8* t, u32 key) {
    s32 slot = -1;
    s32 i = 0;
    Slot180* e = (Slot180*)(t + 256);
    for (; i < 8; i++, e++) {
        if (e[1].obj == 0) slot = i;
        else if (e[1].key == key) return;
    }
    Slot180* s = (Slot180*)((u8*)(slot * 8) + (u32)t + 256);
    u32 o = YS__STDOBJ__call_se((u32)((YsMotion*)t)->obj, key);  // check_div1000_500
    s[1].obj = o;
    s[1].key = key;
}
}  // namespace g56

// 00180b98 (src/anon/batch_w3688.cpp)

// 00180b98: walks 8 attached slots, dropping dead ones and updating live ones with the owner's position.
// The is_stop test is a while loop so that gcc rotates it below the setPosSe call: sched1 then
// hoists the setPosSe arm's a1 = &v into the branch block, as in the original.
namespace n00180b98 {
struct Vec {
    f32 x, y, z, w;
    Vec() {}
    Vec(const Vec& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    Vec& operator=(const Vec& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct Slot { void* p; u32 a; };
struct Grp { u32 a, b; Slot slots[8]; };
struct Obj6 { u8 pad[8]; s32 id; u8 pad2[0x100 - 12]; Grp g; };
extern "C" {
Vec* YS__OBJ__get_pos(s32);
s32 YS__OBJ__is_stop(s32);
void SOUND__setPosSe(void*, Vec*);
void SOUND__setVolume0(void*, Vec*);
s32 SOUND__isPlaySe(void*);
// Updates the 8 sound effects attached to an object's motion: while the object moves,
// sets their 3D position; when it stops, sets their volume at that position; finished
// sounds are dropped.
void motion_update_se(Obj6* o) {
    Vec v;
    v = *YS__OBJ__get_pos(o->id);
    Slot* s = (Slot*)&o->g;
    for (s32 i = 7; i >= 0; i--, s++) {
        if (s[1].p != 0) {
            if (SOUND__isPlaySe(s[1].p)) {
                while (!YS__OBJ__is_stop(o->id)) {
                    SOUND__setPosSe(s[1].p, &v);
                    goto next;
                }
                SOUND__setVolume0(s[1].p, &v);
            } else {
                s[1].p = 0;
            }
        }
    next:;
    }
}
}
}

// 00180c38 (src/anon/tiny_auto80_queue.cpp)
namespace g58 {
typedef void (*Fn_002cec50)(u32, u32);
typedef void (*Fn_002cf170)(u32, u32, u32, u32);
typedef u32  (*Fn_002cf1b8)(u32, u32);
typedef void (*Fn_002ead20)(u32, u32, u32);
typedef void (*Fn_002ebc38)(u32, u32, f32);
typedef void (*Fn_002ecdb0)(u32);
typedef void (*Fn_002ecdf8)(u32, u32);
typedef void (*Fn_002ece48)(u32, u32);
typedef void (*Fn_002ed478)(u32);
typedef void (*Fn_002f0798)(u32);
typedef void (*Fn_002f07c8)(u32);
extern "C" u32 SOUND__destroySe(...) asm("SOUND__destroySe");

// Stops all 8 sound effects attached to a motion.
void func_00180c38(u32 a0) {
    u32 s0 = (u32)((s32)a0 + (256));
    s32 s1 = 7;
    do {
        u32 t7 = *(u32*)((u32)s0 + (s32)(8));
        if (t7 != 0u) {
            SOUND__destroySe(t7, 10u);
            *(u32*)((u32)s0 + (s32)(8)) = 0u;
        }
        s1 = (s32)(s1 - 1);
        s0 = (u32)((s32)s0 + (8));
    } while (s1 >= 0);
}
}  // namespace g58

// 00180c88 (src/anon/batch_w34.cpp)
namespace g59 {
void dk__Vsync__init(void) asm("_Z15dk__Vsync__initv");
void f17f488(s32, s32, f32, f32) asm("_Z19YS__MOTION__start_2iiff");
void MISSION_Activate2d(void*) asm("_ZN2YS7MISSION10Activate2dEv");
void EFFECT_kill(void*) asm("_ZN3ryj6EFFECT4killEv");
u32 YI__MCARD__queue_mkdir(u32, u32, u32, u32) asm("_Z22YI__MCARD__queue_mkdirjjjj");
void Layout_setNum(void*, s32, s32) asm("_ZN2Tz6Layout6setNumEii");
void Ti__MG_EHSidecar__PlayPath(u32, u32, u32, u32) asm("_Z26Ti__MG_EHSidecar__PlayPathjjjj");
void func_001802d8(u32, u32, u32, u32, u32, u32) asm("func_001802d8");

// Starts a motion, or the captured motion set's motion if the motion is captured.
void motion_start_or_capture(u8* p, u32 a, f32 x) {
    YsMotion* m = (YsMotion*)p;
    u32 t = m->capture_mset;
    if (!t) f17f488((s32)p, a, x, 0.0f);
    else func_001802d8(m->capture_b, t, m->capture_a, (u32)m->obj, a, 0);
}
}  // namespace g59

// 00180cd0 YS::MOTION::is_no_motion (src/yasui/libys/motion.cpp)
namespace YS {
u32 MOTION::is_no_motion() {
    u32 v = (u32)((YsMotion*)this)->anim;
    return (v < 1u);
}
}  // namespace YS

// 00180ce0 (src/anon/batch_w38.cpp)
namespace g61 {
void func_00180c38(void*) asm("func_00180c38");
void motion_unlink_effects(void*) asm("motion_unlink_effects");
typedef void (*Fn1)(void*);

// Releases a motion: drops the reference on its data, stops it, unlinks its effects and
// calls the end callback once.
void motion_release(u8* p) {
    YsMotion* m = (YsMotion*)p;
    s32* r = m->ref;
    if (r) {
        (*r)--;
        *(s32*)&m->ref = 0;
    }
    func_00180c38(p);
    motion_unlink_effects(p);
    Fn1 f = m->on_end;
    if (f) {
        f(m->obj);
        m->on_end = 0;
    }
}
}  // namespace g61

// 00180d40 (src/anon/batch_w59.cpp)
namespace g62 {
void* create_task(void* self, int a, int b, void* fn) asm("_ZN12TASK_MANAGER11create_taskEiiPFvP4TASKE");
void setHideGroup(u32 g) asm("_ZN2dk3Map12setHideGroupEj");
void YS__MOTION__disable_effect_add(u32 a, u32 b, u32 c, u32 d) asm("_Z30YS__MOTION__disable_effect_addjjjj");
void timer_countdown_signal151(u32 a, u32 b, u32 c, u32 d) asm("_Z25timer_countdown_signal151jjjj");
typedef void (*VFn)(void);
void TASK__init(void*, void*, int, int, void*) asm("TASK__init");
void TASK_MANAGER__insertTask(void*, void*) asm("TASK_MANAGER__insertTask");
void* func_001b9bc8p(void*) asm("YS__OBJ__Each");
void func_002fd188(void (*)(void)) asm("func_002fd188");  // pool_alloc_block
// Adds an effect id to the motion's disabled effect list unless it is already there.
void YS__MOTION__disable_effect_add(u32 a, u32 b, u32 c, u32 d) {
    YsMotion* o = (YsMotion*)a;
    s32 idx = -1;
    s32 i;
    for (i = 0; i < 16; i++) {
        if (o->disable_effect[i] == (s32)b) return;
        if (o->disable_effect[i] < 0) idx = i;
    }
    o->disable_effect[idx] = b;
}
}  // namespace g62

// 00180d88: drop an id from the 16-entry table (never written before)
namespace g_d88 {
struct Ids { u8 pad[12]; s32 t[16]; };
struct T180 { u8 pad[320]; Ids ids; };
// Removes id `b` from the motion's 16-entry id list.
void func_00180d88(T180* o, s32 b) asm("func_00180d88");
void func_00180d88(T180* o, s32 b) {
    Ids* p = &o->ids;
    s32 i;
    for (i = 0; i < 16; i++) {
        if (p->t[i] == b) {
            p->t[i] = -1;
            return;
        }
    }
}
}  // namespace g_d88

// 00180dc0 (src/anon/batch_w15.cpp)
namespace g63 {

// Returns whether the effect id is in the motion's list of 16 disabled effects.
int YS__MOTION__is_disable_effect(u8* p, u32 v) {
    u32* a = (u32*)((YsMotion*)p)->disable_effect;
    for (int i = 0; i < 16; i++) {
        if (a[i] == v) return 1;
    }
    return 0;
}
}  // namespace g63

// 00180df8 (src/anon/tiny_auto80_queue.cpp)
namespace g64 {
typedef void (*Fn_002cec50)(u32, u32);
typedef void (*Fn_002cf170)(u32, u32, u32, u32);
typedef u32  (*Fn_002cf1b8)(u32, u32);
typedef void (*Fn_002ead20)(u32, u32, u32);
typedef void (*Fn_002ebc38)(u32, u32, f32);
typedef void (*Fn_002ecdb0)(u32);
typedef void (*Fn_002ecdf8)(u32, u32);
typedef void (*Fn_002ece48)(u32, u32);
typedef void (*Fn_002ed478)(u32);
typedef void (*Fn_002f0798)(u32);
typedef void (*Fn_002f07c8)(u32);

// Appends node `a1` to the end of a motion's linked list (next pointer at offset 44).
void func_00180df8(u32 a0, u32 a1) {
    u32 t7 = (u32)((s32)a0 + (396));
    u32 t6 = *(u32*)((u32)t7 + (s32)(4));
    if (t6 == 0u) {
        *(u32*)((u32)t7 + (s32)(4)) = a1;
        *(u32*)((u32)a0 + (s32)(396)) = a1;
        *(u32*)((u32)a1 + (s32)(44)) = 0u;
        return;
    }
    *(u32*)((u32)t6 + (s32)(44)) = a1;
    *(u32*)((u32)a1 + (s32)(44)) = 0u;
    *(u32*)((u32)t7 + (s32)(4)) = a1;
}
}  // namespace g64

// 00180e28 (src/anon/batch_w84.cpp)
namespace g65 {
typedef void (*VFn)(void*);
struct LNode { u8 _0[44]; LNode* next; };
struct LList {
    LNode* head;
    LNode* tail;
};
struct LOwner { u8 _0[396]; LList list; };
static inline __attribute__((always_inline)) void LRemove(LList* l, LNode* n) {
    LNode* prev;
    if (n == l->head) {
        prev = 0;
        l->head = n->next;
    } else {
        for (prev = l->head; prev->next != n; prev = prev->next) {}
        prev->next = n->next;
    }
    if (n == l->tail) l->tail = prev;
    n->next = 0;
}
static inline __attribute__((always_inline)) LNode* LNext(LOwner* o, LNode* n) {
    if (!n) return o->list.head;
    return n->next;
}
s32 func_001dc9d0(void*) asm("func_001dc9d0");

// Motion: removes attached effects that have ended.
void YS__MOTION__exec_effect(LOwner* p) {
    LNode* n = p->list.head;
    LNode* it = n;
    while (n) {
        it = LNext(p, it);
        if (!func_001dc9d0(n)) LRemove(&p->list, n);
        n = it;
    }
}
}  // namespace g65

// 00180ef0 (src/anon/batch_w15.cpp)
namespace g66 {
struct Node2c { u32 _0; u32 _4; u32 flags; u8 _c[32]; Node2c* next; };

// Motion: marks all attached effects as detached and clears the list.
void motion_unlink_effects(u8* p) {
    Node2c* n = 0;
    YsMotion* m = (YsMotion*)p;
    while ((n = !n ? (Node2c*)m->effect_head : n->next) != 0) {
        n->flags |= 0x2000000;
    }
    m->effect_tail = 0;
    m->effect_head = 0;
}
}  // namespace g66

// permutation table used by 0x17ec98
extern "C" const u8 D_0036c5e0[4][4] = { { 0, 1, 3, 2 }, { 1, 0, 2, 3 }, { 2, 3, 1, 0 }, { 3, 2, 0, 1 } };
