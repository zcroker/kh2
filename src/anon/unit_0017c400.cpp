/*
 * System overview: the jump action and game math helpers.
 * What it does in the game: how characters jump: preparing a jump (to a height or a target),
 * vertical movement, landing, ending, switching to the fall motion, ledge grab checks; and math
 * helpers it uses (jump height to rise time, turning by a radian step, Bezier curves, matrices).
 * Main classes: YS::ACTION_JUMP (calc_movement_y, _land, end, CanHold, change_fall_motion),
 * YS::OBJ::prepare_jump/prepare_jump_height/set_prepare_jump; YS::MATH (JumpHeightToUpTime,
 * TurnRadian, Bezier4, MakeMatrix).
 * Connections: YS::ACTION_HANG::Check, YS::BGHIT::check_line, YS::MOTION, YS::ABILITY::get_level
 * (jump abilities), YS::SAVERAM_BATTLE, YS::PRIZE::Appear.
 */
#include "../common/types.h"
#include "unit_0017c400_obj.h"

// 0x17c400-0x17d968: the rest of the file before YS::FRIEND after the never-written VU0 method 0x17c290:
// the two motor/flag classes (vtable 0x34eb88: incl. the never-written entries 0x17cbf8 and 0x17cd08)
// and the YS::MATH helpers (FixRadian, RotToDir, axis rotations, vector angles, digit count).
// Each function keeps the declarations of the source it was matched in (namespace xN); every symbol
// is bound by asm label.

// 0017c400 (src/anon/auto200_999.cpp)
namespace x6 {
typedef void (*Fn_00322908)(u32, u32);
extern u8 dk_map_color_loaded asm("dk_map_color_loaded");
void dk_MapColor_getOnColorTable(u32, u32) asm(
    "_ZN2dk8MapColor15getOnColorTableEPhi");
void dk_RectParamBase_setColor(u32, u32, u32, u32,
                               u32) asm("_ZN2dk13RectParamBase8setColorEhhhh");

// Prepares a jump: stores the jump kind and resets the landing state.
void YS__OBJ__set_prepare_jump(u32 a0_, u32 a1) {
    YsObj17c400* a0 = (YsObj17c400*)a0_;
    a0->field_514 = a1;
    a0->flags_10c &= ~1;
    a0->jump_land_motion_u = 5;
    a0->field_c0[3] = 0.0f;
    a0->jump_fall_motion = -1;
}
}  // namespace x6

// 0017c430 (src/anon/batch_w1552.cpp)
namespace x7 {
f32 YS__MATH__JumpHeightToUpTime(f32) asm("YS__MATH__JumpHeightToUpTime");
void YS__OBJ__set_prepare_jump(u8*, s32) asm("YS__OBJ__set_prepare_jump");
struct J_17c430 { u8 pad[0xd0]; f32 d0, d4, d8, dc; };

// Prepares a jump of height `x` (positive up, negative down) and turns the jump on.
void YS__OBJ__prepare_jump_height(J_17c430* a0, f32 x) {
    if (0.0f <= x) {
        a0->d0 = 0.0f;
        a0->d8 = 0.0f;
        a0->dc = -x;
        a0->d4 = YS__MATH__JumpHeightToUpTime(x);
    } else {
        a0->dc = 0.0f;
        a0->d0 = __builtin_sqrtf(x * -2.0f / 0.40816325f);
        a0->d8 = x;
        a0->d4 = 0.0f;
    }
    YS__OBJ__set_prepare_jump((u8*)a0, 1);
}
}  // namespace x7

// 0017c4c8 (src/anon/batch_w1784.cpp)
namespace x8 {
#define W1784_QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
#define W1784_QCOPY4(d, s) asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)" : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory")
struct W1784QV {
    f32 x, y, z, w;
    W1784QV() {}
    W1784QV(const W1784QV& o) { W1784_QCOPY(this, &o); }
    W1784QV& operator=(const W1784QV& o) { if (this != &o) W1784_QCOPY(this, &o); return *this; }
} __attribute__((aligned(16)));
static inline f32 w1784_norm(W1784QV* v) {
    f32 len;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)\n\t.set reorder"
        : "=f"(len) : "r"(v) : "$8", "memory");
    return len;
}
static inline W1784QV w1784_scale(const W1784QV* v, f32 s) {
    W1784QV r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
        : : "r"(&r), "r"(v), "f"(s) : "$8", "memory");
    return r;
}
struct W1784C4 { u8 pad[0xc0]; W1784QV dir; };
void YS__OBJ__prepare_jump_height(W1784C4*, f32) asm("YS__OBJ__prepare_jump_height");

// Prepares a jump toward a direction vector: sets the jump height from its y, then the
// horizontal direction scaled by its length.
void YS__OBJ__prepare_jump(W1784C4* c, W1784QV* v) {
    YS__OBJ__prepare_jump_height(c, v->y);
    v->y = 0.0f;
    f32 w = v->w;
    w1784_norm(v);
    c->dir = w1784_scale(v, w);
    c->dir.w = 1.0f;
}
}  // namespace x8

// 0017c578 (src/anon/batch_w76.cpp)
// shared by the functions below (was copied into each namespace)
struct Q16;
struct Q16 { u32 w[4]; } __attribute__((aligned(16)));

namespace x9 {
f32* YS__OBJ__get_pos(YsObj17c400*) asm("YS__OBJ__get_pos");  // obj_get_attach_or_alt
s32 func_00114620(u32) asm("func_00114620");
u32 func_0016a070(u32) asm("func_0016a070");
s32 YS__ITEM__GetNum(s32, u32) asm("YS__ITEM__GetNum");
u8* func_001058e8(void) asm("func_001058e8");
u8* YS__SAVERAM_BATTLE__get_partram(u8*, u32) asm("YS__SAVERAM_BATTLE__get_partram");
struct Entry { u16 id : 15; u16 on : 1; };
u32 kn__Friend__equipedAbility(u32, u32, s32, u32) asm("_Z26kn__Friend__equipedAbilityjjjj");
typedef void (*VFn)(void*);
typedef void (*VFn2)(void*, u32);
typedef void (*VFn4)(void*, u32, u32, u32);
struct Bits8 { u32 b0 : 1; u32 hi : 31; };
static inline bool InfoFlag(u8* info) { return ((Bits8*)(info + 8))->b0; }

// Object flag update after a jump step: copies the "on ground" flag to the previous-
// frame flag, adds the height change, copies the saved velocity when it is active, and
// resets several move flags.
void flagupd_0017c578(void*, YsObj17c400* o) asm("_Z22YS__ACTION_JUMP__startPv");
void flagupd_0017c578(void*, YsObj17c400* o)
{
    u32 fl = o->flags_108;
    if (fl & 0x10000) o->flags_108 = fl | 0x20000;
    else o->flags_108 = fl & ~0x20000;
    o->flags_108 &= ~0x10000;
    f32* v = YS__OBJ__get_pos(o);  // obj_get_attach_or_alt
    o->field_d8 += v[1];
    if (0.0f < o->field_c0[3]) {
        Q16* d = (Q16*)o->vel;
        Q16* s = (Q16*)o->field_c0;
        if (d != s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
    }
    o->flags_108 &= ~0x800000;
    o->flags_10c |= 1;
    o->flags_108 &= ~0x1000000;
    if (!InfoFlag(o->ctl)) o->flags_10c |= 2;
}
}  // namespace x9

// 0017c660 (src/anon/tiny_auto80_fptr4.cpp)
namespace x10 {

// Ends the jump action: clears the jump related bits in the object's flags.
void YS__ACTION_JUMP__end(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r12, r13, r14, r15;
    r15 = ((YsObj17c400*)r5)->flags_108;
    r13 = (u32)(0xfffeu << 16);
    r13 = (u32)(r13 | 0xffffu);
    r14 = (u32)(0xfffdu << 16);
    r12 = (u32)(0xfffbu << 16);
    r15 = (u32)(r15 & r13);
    r14 = (u32)(r14 | 0xffffu);
    r12 = (u32)(r12 | 0xffffu);
    r15 = (u32)(r15 & r14);
    r15 = (u32)(r15 & r12);
    ((YsObj17c400*)r5)->flags_108 = r15;
}
}  // namespace x10

// 0017c690 (src/anon/batch_w111.cpp)
namespace x11 {
typedef unsigned int u128  asm("u128")__attribute__((mode(TI)));
struct Mtx11 { u128 q[4]; };
struct VObj11 { void** vt; };
#define MCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t" \
                         "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)" \
                         : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory")
typedef void (*Fn11a)(VObj11*, u8*, Mtx11*, u32, u32, f32);
typedef void (*Fn11b)(VObj11*, u8*);
#define QCOPY12(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
#define MCOPY12(d, s) asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t" \
                         "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)" \
                         : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory")
struct V12 { f32 x, y, z, w;
    V12& operator=(const V12& o) { if (this != &o) QCOPY12(this, &o); return *this; }
} __attribute__((aligned(16)));
struct M12 { V12 r[4];
    M12& operator=(const M12& o) { if (this != &o) MCOPY12(this, &o); return *this; }
};
struct Heap12 { void** vt; };
struct Src12Info { u8 pad[4]; s32 kind; };
struct Src12Sub { void** vt; Src12Info* info; };
struct Src12Tbl { u8 pad[8]; s32 n; u8 pad2[4]; u8 data[1]; };
struct Src12 {
    u8 pad[12]; u32 flags; u8 pad2[4]; Src12Sub* shape; Src12Sub* sub; V12* pos; V12* scl; u8 pad3[4]; union { M12* mtx; f32 fx; };
};
struct Dst12 { V12* pos; union { M12* mtx; f32 fx; }; u8 pad[4]; union { s32 f12; Src12Sub* f12p; }; void* tbl; Src12Sub* shape; u8 b24; u8 b25; };
void skeleton_matrices_invalidate(Dst12*) asm("skeleton_matrices_invalidate");
void* motion_find_entry_by_id(Src12Sub*, s32) asm("motion_find_entry_by_id");
void memcpy(void*, void*, s32) asm("memcpy");
Dst12* kn__Motion__duplicateMotionContext(Src12* o, Heap12* heap) asm("_Z34kn__Motion__duplicateMotionContextPv");
typedef s32 (*CountFn12)(Src12Sub*);
typedef s32 (*SubFn12)(Src12Sub*, Src12*, Heap12*);
struct NoTail14 { ~NoTail14() {} };
struct SObj14 { void** vt; u8 pad[268]; };
extern SObj14 dk_fade_all asm("dk_fade_all");
extern SObj14 dk_fade_3d asm("dk_fade_3d");
extern SObj14 dk_fade_wide_bar_top_1 asm("dk_fade_wide_bar_top_1");
extern SObj14 dk_fade_wide_bar_bottom_1 asm("dk_fade_wide_bar_bottom_1");
extern SObj14 dk_fade_wide_bar_top_2 asm("dk_fade_wide_bar_top_2");
extern SObj14 dk_fade_wide_bar_bottom_2 asm("dk_fade_wide_bar_bottom_2");
extern SObj14 dk_fade_wide_mask_before asm("dk_fade_wide_mask_before");
extern void* dk_rect_base_vtable[] asm("dk_rect_base_vtable");
void dk__Fade__Fade(SObj14*) asm("dk__Fade__Fade");
void set_vtbl_3486a8(SObj14*) asm("set_vtbl_3486a8");  // set_vtbl_3486a8
void dk__Fade__static_init_and_destroy(int init, int prio) asm("_Z33dk__Fade__static_init_and_destroyii");
extern u8 D_00349e20 asm("D_00349e20");
extern u32 D_00349e1c asm("D_00349e1c");
extern u32 D_00349e08 asm("D_00349e08");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
extern f32 dk_vsync_game_speed asm("dk_vsync_game_speed");
extern f32 dk_vsync_frame_time asm("dk_vsync_frame_time");
extern f32 dk_vsync_inv_func_frame_time asm("dk_vsync_inv_func_frame_time");
void worker_signal_all(void) asm("worker_signal_all");
void dk__Vsync__update_frame_time(void) asm("_Z28dk__Vsync__update_frame_timev");
struct Motor17 { void** vt; };
struct Info17 { u8 pad[4]; f32 f4; };
struct Obj17 {
    u8 pad[12]; Motor17* motor; u8 pad2[192]; f32 t; f32 end; u8 pad3[48]; union { u32 flags; struct { u32 b0:17; u32 b17:1; u32 b18:1; u32 rest:13; } fb; };
    u8 pad4[1148]; u32 mode; u8 pad5[1060]; f32 f2480;
};
typedef void (*MotorFn17)(Motor17*, Obj17*, f32);
extern Info17* ys_pref_player asm("ys_pref_player");
s32 YS__ACTION_JUMP__CanHold(void*, Obj17*) asm("YS__ACTION_JUMP__CanHold");
s32 YS__ACTION_HANG__Check(Obj17*) asm("YS__ACTION_HANG__Check");
s32 YS__ACTION_JUMP__is_change_fall_motion(void*, Obj17*) asm("YS__ACTION_JUMP__is_change_fall_motion");  // can_run_when_268_bit0
void YS__ACTION_JUMP__change_fall_motion(void*, Obj17*) asm("YS__ACTION_JUMP__change_fall_motion");  // handle_field256_eq4

// Animation-window step: fires the motor callbacks when the play time enters / leaves the active windows.
void YS__ACTION_JUMP__control(void* self, Obj17* o)
{
    u64 unused[2]; // keeps the original's 48-byte frame
    if ((o->mode & 4) && YS__ACTION_JUMP__CanHold(self, o) && YS__ACTION_HANG__Check(o)) return;
    if (6.0f < o->t && o->t < o->end) {
        if (o->flags & 0x400000) {
            if (YS__ACTION_JUMP__is_change_fall_motion(self, o)) YS__ACTION_JUMP__change_fall_motion(self, o);  // can_run_when_268_bit0
            ((MotorFn17)o->motor->vt[3])(o->motor, o, 0.0f);
            o->fb.b17 = 0;
            o->fb.b18 = 0;
            if (o->mode & 4) o->f2480 = ys_pref_player->f4;
        }
    }
    if ((o->flags & 0x40000) && 6.0f < o->t && o->t < o->end - 5.0f) {
        if (YS__ACTION_JUMP__is_change_fall_motion(self, o)) YS__ACTION_JUMP__change_fall_motion(self, o);  // can_run_when_268_bit0
        ((MotorFn17)o->motor->vt[3])(o->motor, o, 5.10204f);
        o->fb.b18 = 0;
    } else if (o->end <= o->t + 5.0f) {
        if (YS__ACTION_JUMP__is_change_fall_motion(self, o)) YS__ACTION_JUMP__change_fall_motion(self, o);  // can_run_when_268_bit0
        o->fb.b17 = 0;
    }
}
}  // namespace x11

// 0017c870 (src/anon/batch_w53.cpp)
namespace x12 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct NoTail { ~NoTail() {} };
struct S349 { u8 pad[736]; u8 a[16]; u8 b[480]; u8 c; };
typedef void (*Fn0)(u8*);
typedef void (*Fn1)(void*, void*);
typedef void (*Fn3)(u32, u32, u32);
typedef u32 (*Fn8)(u8*, u32, u32, u32, u32, u32, u8, u32);
typedef void (*VFn)(u8*);
typedef void (*VFn0)(void);
void kn__ModelObj__setAnimationSpeedRatio(u32, u32, u32, u32, f32) asm("_Z36kn__ModelObj__setAnimationSpeedRatiojjjj");
void unit_0014d680__static_init_and_destroy(s32, s32) asm("_Z38unit_0014d680__static_init_and_destroyii");
void ctarget0_00187b90(u8*) asm("_Z17ctarget0_00187b90v");
extern S349 dk_dbuf_instance asm("dk_dbuf_instance");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
void* kn__ModelObj__findAnimation(u32, void*, u32, u32, u32) asm("kn__ModelObj__findAnimation");
void kn__AnimationWork__setRatio(void*, f32) asm("kn__AnimationWork__setRatio");
void gsrect_init_direct_u16(u8*) asm("gsrect_init_direct_u16");
void drawbuf_reset(u8*) asm("drawbuf_reset");
void drawbuf_dtor(u8*) asm("drawbuf_dtor");
void kn__MotionPrototype0__calcLimitValue(Q16*, u8*) asm("kn__MotionPrototype0__calcLimitValue");
f32 YS__ACTION_JUMP__calc_movement_y(u8*, u8*) asm("YS__ACTION_JUMP__calc_movement_y");
void crt0_exit(s32) asm("crt0_exit") __attribute__((noreturn));

// Jump movement step: advances the jump time and computes the movement for this frame
// (capped).
Q16* action_jump_calc_movement_limit(Q16* ret, u8* a1, u8* a2) {
    union UF { u32 u; f32 f; };
    ((UF*)&((YsObj17c400*)a2)->jump_time)->f += dk_vsync_func_frame_time;
    ((UF*)&((YsObj17c400*)a2)->movement[1])->u = 0;
    Q16 t;
    kn__MotionPrototype0__calcLimitValue(&t, a2);
    if (ret != &t) QCOPY(ret, &t);
    *(f32*)&ret->w[1] = YS__ACTION_JUMP__calc_movement_y(a1, a2);
    return ret;
}
}  // namespace x12

// 0017c8f0 (src/anon/batch_wlit.cpp)
namespace x13 {
void action_jump_calc_movement_limit(u8* p, f32 a, f32 b) asm("action_jump_calc_movement_limit");

u8* YS__ACTION_JUMP__calc_movement(u8* p) { action_jump_calc_movement_limit(p, 0.9f, 0.95f); return p; }
}  // namespace x13

// 0017c930 (src/anon/batch_w2388.cpp)
namespace x14 {
struct V4c17c930 { f32 x, y, z, w; };
struct Obj17c930 {
    u8 pad0[0xd0];
    f32 t, len, base, amp;
    u8 pade0[0x120 - 0xe0];
    f32 scale;
    u8 pad124[0x160 - 0x124];
    u32 flags;
};
V4c17c930* YS__OBJ__get_pos(Obj17c930*) asm("YS__OBJ__get_pos");
f32 sinf(f32) asm("sinf");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
static inline u32 flag20(Obj17c930* o) { return o->flags & 0x20; }
static inline u32 flag1000000(Obj17c930* o) { return o->flags & 0x1000000; }
static inline u32 flag40(Obj17c930* o) { return o->flags & 0x40; }
static inline bool frozen(Obj17c930* o) { return flag20(o) || flag1000000(o); }
static inline bool stopped(Obj17c930* o) { return frozen(o) || flag40(o); }
static inline bool moving(Obj17c930* o) { return !stopped(o); }

/* 0017c930: offset that follows sinf(sinf(t*pi/2)*pi/2) while t < len and a parabola
   after it, measured from the current position (YS__OBJ__get_pos()->y) and clamped to scale * dk_vsync_func_frame_time. */
f32 YS__ACTION_JUMP__calc_movement_y(void* self, Obj17c930* o) {
    if (moving(o)) {
        f32 r;
        f32 a = o->t; f32 b = o->len;
        if (a < b) {
            f32 t = a / b;
            t = sinf(sinf(t * 3.14159274f * 0.5f) * 3.14159274f * 0.5f);
            r = o->base + o->amp * t;
        } else {
            f32 t = a - b;
            r = o->base + o->amp + t * 0x1.a1f58cp-2f * t * 0.5f;
        }
        f32 v = r - YS__OBJ__get_pos(o)->y;
        f32 lim = o->scale * dk_vsync_func_frame_time;
        if (v < lim) return r - YS__OBJ__get_pos(o)->y;
        return lim;
    }
    return 0.0f;
}
}  // namespace x14

// 0017ca88 (src/anon/batch_w2373.cpp)
namespace x15 {
static inline u8 ca88_anyFlag(u32 fl) {
    u8 r = 0;
    if (fl & 4) goto set;
    if (fl & 8) goto set;
    if (!(fl & 0x10)) goto out;
set:
    r = 1;
out:
    return r;
}

/* 0017ca88: true when p has state flag 4/8/0x10, is not blocked (1416&2 && 2040&4), and the height at +208
   exceeds 15 (or the reference at +212 plus 6 when that is set). */
s32 YS__ACTION_JUMP__CanHold(void* self, u8* p_)
{
    YsObj17c400* p = (YsObj17c400*)p_;
    u8 m = ca88_anyFlag(p->flags_160);
    if (!m) return 0;
    if ((p->flags_588 & 2) && (p->flags_7f8 & 4)) return 0;
    f32 h = p->jump_up_time;
    if (h == 0.0f) return 15.0f < p->jump_time;
    return h + 6.0f < p->jump_time;
}
}  // namespace x15

// 0017cb48 (src/anon/tiny_auto80_queue.cpp)
namespace x16 {
typedef u32  (*Fn_002cf1b8)(u32, u32);

// Returns 1 if the jump may switch to its fall motion: jumping, a fall motion is set and
// the hold flag is off.
u32 YS__ACTION_JUMP__is_change_fall_motion(u32 a0, u32 a1) {  // can_run_when_268_bit0
    u32 result = 0u;
    u32 t7 = ((YsObj17c400*)a1)->flags_10c;
    t7 = (u32)(t7 & 1u);
    if (t7 != 0u) {
        t7 = ((YsObj17c400*)a1)->jump_fall_motion;
        if ((s32)t7 >= 0) {
            t7 = ((YsObj17c400*)a1)->flags_168;
            t7 = (u32)(t7 & 0x10u);
            result = (u32)(t7 < 1u);
        }
    }
    return result;
}
}  // namespace x16

// 0017cb78 (src/anon/batch_w56.cpp)
namespace x17 {
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");
void motion_start_or_capture(u8*, s32, f32) asm("motion_start_or_capture");

// Starts the jump's fall motion (motion 4 through YS__MOTION__start_2, other non-negative ids with
// an 8-frame blend) and clears flag bit 0.
void YS__ACTION_JUMP__change_fall_motion(void* unused, u8* p_)
{
    YsObj17c400* p = (YsObj17c400*)p_;
    s32 s = p->jump_fall_motion;
    if (s == 4) YS__MOTION__start_2(p->motion, 4, 8.0f, 0.0f);
    else if (s >= 0) motion_start_or_capture(p->motion, s, 8.0f);
    p->flags_10c &= ~1;
}
}  // namespace x17

// 0017cbf8: virtual (vtable at 0x34eb88): run 0x17cb78, then set flag 0x4000000 on the target (never written before)
namespace x_cbf8 {
void YS__ACTION_JUMP__change_fall_motion(u8*, u8*) asm("YS__ACTION_JUMP__change_fall_motion");

void func_0017cbf8(u8* a, u8* b) asm("func_0017cbf8");
void func_0017cbf8(u8* a, u8* b) {
    YS__ACTION_JUMP__change_fall_motion(a, b);
    ((YsObj17c400*)b)->flags_108 |= 0x4000000;
}
}  // namespace x_cbf8

// 0017cc30 (src/anon/batch_w1800.cpp)
namespace x18 {
struct Cc30Obj { u8 pad[0x104]; s32 action; u32 flags108; u8 pad2[0x140 - 0x10c]; u8 mot[0x28]; u32 flags168; };
/* 0017cc30 */
void motion_start_or_capture(u8*, s32, f32) asm("motion_start_or_capture");
void cc30_17f488(u8*, s32, f32, f32) asm("_Z19YS__MOTION__start_2iiff");
void cc30_push(u8*, s32, f32, f32, void*) asm("_ZN2YS6MOTION4pushEiffPFvPNS_3OBJEE");
s32 cc30_is_exist(u8*, s32) asm("_ZN2YS6MOTION8is_existEi");
void cc30_change_action(Cc30Obj*, u32) asm("_ZN2YS3OBJ13change_actionENS_6ACTION2IDE");

// Jump landing: starts the landing motion (or the special land motion 5 if present),
// changes to action `act` and marks the object as landed.
void YS__ACTION_JUMP___land(u32, Cc30Obj*, u32, u32) asm("_Z22YS__ACTION_JUMP___landjjjj");
void YS__ACTION_JUMP___land(u32 a0, Cc30Obj* o, u32 act, u32 a3) {
    u8* m = o->mot;
    s32 a = o->action;
    if (a >= 0 && !(o->flags168 & 0x10)) {
        if (a != 5) {
            motion_start_or_capture(m, a, 0.0f);
            cc30_push(m, 0, 0.0f, 0.0f, 0);
        } else if (cc30_is_exist(m, 5)) {
            cc30_17f488(m, 5, 0.0f, 0.0f);
            cc30_push(m, 0, 0.0f, 0.0f, 0);
        }
    }
    cc30_change_action(o, act);
    o->flags108 |= 0x8000000;
}
}  // namespace x18

// 0017cd08: virtual (vtable at 0x34eb88): 0x17cc30 with a2 = 0 (never written before)
namespace x_cd08 {
void YS__ACTION_JUMP___land(u8*, u8*, u32) asm("_Z22YS__ACTION_JUMP___landjjjj");

void func_0017cd08(u8* a, u8* b) asm("func_0017cd08");
void func_0017cd08(u8* a, u8* b) {
    YS__ACTION_JUMP___land(a, b, 0);
}
}  // namespace x_cd08

// 0017cd20 (src/anon/batch_w82.cpp)
namespace x19 {
struct Vec82 {
    f32 x, y, z, w;
    Vec82& operator=(const Vec82& o)
    {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
u32 func_00177860(YsObj17c400*) asm("func_00177860");
s32 YS__ABILITY__get_level(u32, s32) asm("YS__ABILITY__get_level");
struct JumpParam82 { u8 pad_0x0[4]; f32 field_4; f32 field_8; };
JumpParam82* to_1ce2a0_index_minus1(s32) asm("to_1ce2a0_index_minus1");  // to_1ce2a0_index_minus1
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");

// Party member high jump: reads the High Jump ability level of the object's owner; at
// level 1-4 it needs flag 2. Uses the table entry for that level to set jump height and
// speed, plays motion 202 and starts the jump.
void YS__ACTION_JUMP__party_jump(u8* a0, u8* a1_)
{
    YsObj17c400* a1 = (YsObj17c400*)a1_;
    Vec82 v;
    JumpParam82* r;
    s32 n = YS__ABILITY__get_level(func_00177860(a1), 2);
    if (n < 5) {
        if (!n) return;
        if (!(a1->flags_10c & 2)) return;
    }
    r = to_1ce2a0_index_minus1(n);  // to_1ce2a0_index_minus1
    v = *(Vec82*)a1->movement;
    if (0.0f < v.w) v.w = r->field_8;
    v.y = r->field_4;
    YS__MOTION__start_2(a1->motion, 202, 0.0f, 0.0f);
    {
        u8* o = a1->ctl;
        (*(void (**)(u8*, YsObj17c400*, Vec82*))(*(u8**)o + 8))(o, a1, &v);
    }
    a1->flags_108 |= 0x10000;
    a1->jump_fall_motion = 4;
    a1->jump_land_motion_u = 5;
    a1->flags_10c &= ~2;
}
}  // namespace x19

// 0017ce10 (src/anon/batch_w46.cpp)
namespace x20 {
void operator delete[](void*) asm("func_00106450");
void kn__ModelObj__setStealth(u8* o, u32 a1, u32, u32) asm("_Z24kn__ModelObj__setStealthjjjj");
void dk__BgObj__hideGroup(u32 id, u32, u32, u32) asm("_Z20dk__BgObj__hideGroupjjjj");
u8* YS__AREAINFO__Get(s32 a, s32 b, u32, u32) asm("_Z17YS__AREAINFO__Getjjjj");
void shake_static_init_destruct(u32 a, u32 b, u32, u32) asm("_Z26shake_static_init_destructjjjj");
void Tz__MultiSeq__DeleteSeqArray(u8* p, u32, u32, u32) asm("_Z28Tz__MultiSeq__DeleteSeqArrayjjjj");
void func_001397d8_i(s32 id) asm("_Z21dk__Obj2D__leaveGroupi");
f32 FixRadian46(f32 x) asm("_ZN2YS4MATH9FixRadianEf");
void Activate46(char*) asm("_ZN2YS4UNIT8ActivateEPc");
struct VObj11c { void (**vt)(VObj11c*, u32, u32); };
s32 kn__Model__isAnyStealth(VObj11c*, u32) asm("kn__Model__isAnyStealth");
struct Node139 { void (**vt)(Node139*); Node139* next; u32 pad[2]; s32 id; };
struct Head139 { u32 pad; Node139* first; };
extern Head139* dk_obj2d_heap asm("dk_obj2d_heap");
static inline Node139* Next139(Node139* n) {
    Head139* h = dk_obj2d_heap;
    if (!n) return h->first;
    return n->next;
}
struct Node160 { u8 pad[128]; Node160* next; u8 pad2[292]; u32 id; };
extern Node160* dk_bgobj_list asm("dk_bgobj_list");
void dk__BgObj__hide(Node160*) asm("dk__BgObj__hide");
static inline Node160* Next160(Node160* n) {
    if (!n) return dk_bgobj_list;
    return n->next;
}
f32 to_2f9a38(f32, f32) asm("to_2f9a38");  // to_2f9a38

f32 FixRadian46(f32 x) {
    if (0.0f < x) return to_2f9a38(x + 3.1415927f, 6.2831855f) - 3.1415927f;
    return 3.1415927f - to_2f9a38(3.1415927f - x, 6.2831855f);  // to_2f9a38
}
}  // namespace x20

// 0017ce80 (src/anon/batch_w54.cpp)
namespace x21 {
f32 func_0017ce10(f32) asm("func_0017ce10");

// Turns angle a toward angle b by at most c radians and keeps the result in range.
f32 YS__MATH__TurnRadian(f32 a, f32 b, f32 c) {
    f32 d = b - a;
    f32 x;
    if (func_0017ce10(d) < -c) x = a - c;
    else if (c < func_0017ce10(d)) x = a + c;
    else x = a + func_0017ce10(d);
    return func_0017ce10(x);
}
}  // namespace x21

// 0017cf00 (src/anon/batch_w268.cpp)
namespace x22 {
struct W268Mtx { f32 m[16]; } __attribute__((aligned(16)));
struct W268V4 {
    f32 v[4];
    W268V4() {}
    W268V4(const W268V4& o) {
        asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
    }
    W268V4& operator=(const W268V4& o) {
        if (this != &o)
            asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline void W268MulMtx(W268Mtx* d, const W268Mtx* a, const W268Mtx* b) {
    asm volatile(
        "lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\t"
        "lqc2 $vf5, 0(%2)\n\tlqc2 $vf6, 16(%2)\n\tlqc2 $vf7, 32(%2)\n\tlqc2 $vf8, 48(%2)\n\t"
        "vmulax.xyzw ACC, $vf1, $vf5x\n\tvmadday.xyzw ACC, $vf2, $vf5y\n\tvmaddaz.xyzw ACC, $vf3, $vf5z\n\tvmaddw.xyzw $vf5, $vf4, $vf5w\n\t"
        "vmulax.xyzw ACC, $vf1, $vf6x\n\tvmadday.xyzw ACC, $vf2, $vf6y\n\tvmaddaz.xyzw ACC, $vf3, $vf6z\n\tvmaddw.xyzw $vf6, $vf4, $vf6w\n\t"
        "vmulax.xyzw ACC, $vf1, $vf7x\n\tvmadday.xyzw ACC, $vf2, $vf7y\n\tvmaddaz.xyzw ACC, $vf3, $vf7z\n\tvmaddw.xyzw $vf7, $vf4, $vf7w\n\t"
        "vmulax.xyzw ACC, $vf1, $vf8x\n\tvmadday.xyzw ACC, $vf2, $vf8y\n\tvmaddaz.xyzw ACC, $vf3, $vf8z\n\tvmaddw.xyzw $vf8, $vf4, $vf8w\n\t"
        "sqc2 $vf5, 0(%0)\n\tsqc2 $vf6, 16(%0)\n\tsqc2 $vf7, 32(%0)\n\tsqc2 $vf8, 48(%0)"
        : : "r"(d), "r"(a), "r"(b) : "memory");
}
static inline void W268Apply(W268V4* pr, const W268Mtx* m, const W268V4* v) {
    W268V4& r = *pr;
    asm volatile(
        "lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\t"
        "vmulax.xyzw ACC, $vf1, $vf5x\n\tvmadday.xyzw ACC, $vf2, $vf5y\n\tvmaddaz.xyzw ACC, $vf3, $vf5z\n\tvmaddw.xyzw $vf5, $vf4, $vf5w\n\t"
        "sqc2 $vf5, 0(%0)"
        : : "r"(&r), "r"(m), "r"(v) : "memory");
}
W268Mtx* kn__getProjection(s32) asm("kn__getProjection");  // buffer_get_256
struct W268Cam { u8 pad_0x0[0x10]; W268Mtx mtx; };
typedef char check_w268cam_mtx[(offsetof(W268Cam, mtx) == 0x10) ? 1 : -1];
W268Cam* kn__getCamera(s32) asm("kn__getCamera");  // buffer_get_by_index

// Returns the screen position of world point `in`: multiplies it by the projection and
// camera matrices and divides by w.
W268V4 YS__MATH__GetScreenPos(const W268V4& in)
{
    W268V4 r(in);
    f32 one = 1.0f;
    r.v[3] = one;
    W268Mtx* a = kn__getProjection(1);  // buffer_get_256
    W268Cam* c = kn__getCamera(1);  // buffer_get_by_index
    W268Mtx* b = c ? &c->mtx : 0;
    W268V4 tmp;
    W268Mtx t;
    W268MulMtx(&t, a, b);
    W268Apply(&tmp, &t, &r);
    r = tmp;
    f32 s = one / r.v[3];
    r.v[3] = one;
    r.v[0] *= s;
    r.v[1] *= s;
    r.v[2] *= s;
    return r;
}
}  // namespace x22

// 0017d050 (src/anon/batch_w50.cpp)
namespace x23 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
typedef unsigned int u128  asm("u128")__attribute__((mode(TI)));
typedef void (*VFn)(void*);
typedef void (*VFn3)(void*, void*, void*);
struct Vec4 {
    f32 x, y, z, w;
    Vec4() {}
    Vec4(const Vec4& o) { QCOPY(this, &o); }
    Vec4& operator=(const Vec4& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
struct Ctl0 { void* p; u32 f4; u8 f8; u8 pad[11]; u32 f20; u32 f24; u32 f28; u32 f32; u32 f36; u32 f40; };
struct Ctl1 { u16 a; u16 b; u16 c; };
extern Ctl0 menu_mode asm("menu_mode");
extern u8 proc_vtable[] asm("proc_vtable");
extern Ctl1 D_0032ba3c asm("D_0032ba3c");
void menu_static_init_destruct(u32, u32, u32, u32) asm("_Z25menu_static_init_destructjjjj");
void YS__PRIZE__aladdin_drain_all(void) asm("_Z28YS__PRIZE__aladdin_drain_allv");
Vec4 YS__OBJ__get_target_pos(void*) asm("YS__OBJ__get_target_pos");
s32 YS__BGHIT__check_line(Vec4*, Vec4*, Vec4*, s32) asm("YS__BGHIT__check_line");
void YS__PRIZE__Appear(Vec4*, s32) asm("YS__PRIZE__Appear");
void YS_OBJ_scatter_prize(u8*, s32) asm("_ZN2YS3OBJ13scatter_prizeEi");
f32 func_002f8ad0(f32, f32) asm("func_002f8ad0");

// Direction vector -> (pitch, yaw, 0, 1) angles.
Vec4* YS__MATH__VectorToAngle(Vec4* out, Vec4* in) {
    Vec4 t;
    t = *in;
    f32 len;
    t.y = 0;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0"
                 : "=f"(len) : "r"(&t) : "$8", "memory");
    out->x = func_002f8ad0(-in->y, len);
    out->y = func_002f8ad0(in->x, in->z);
    out->z = 0;
    out->w = 1.0f;
    return out;
}
}  // namespace x23

// 0017d0e8 (src/anon/tiny_auto80_queue.cpp)
namespace x24 {
typedef u32  (*Fn_002cf1b8)(u32, u32);
extern "C" u32 func_0017ce10(...) asm("func_0017ce10");
extern "C" u32 cosf(...) asm("cosf");
extern "C" u32 sinf(...) asm("sinf");

struct Dir4 { f32 x; u32 y; f32 z; f32 angle; };  // x = sin(angle), y = 0, z = cos(angle)

// Turns an angle into a direction: stores the angle and its sine/cosine as an XZ vector.
u32 func_0017d0e8(u32 a0) {
    u32 s0 = a0;
    f32 angle = ((f32(*)(u32))func_0017ce10)(a0);
    ((Dir4*)s0)->angle = angle;
    f32 f0 = ((f32(*)(f32))sinf)(angle);
    ((Dir4*)s0)->x = f0;
    ((Dir4*)s0)->y = 0u;
    f0 = ((f32(*)(f32))cosf)(((Dir4*)s0)->angle);
    ((Dir4*)s0)->z = f0;
    return s0;
}
}  // namespace x24


// 0017d130 (src/anon/auto200_999.cpp)
namespace x25 {
typedef void (*Fn_00322908)(u32, u32);
extern u8 ys_target_pool asm("ys_target_pool");
extern u8 dk_map_color_loaded asm("dk_map_color_loaded");
void dk_MapColor_getOnColorTable(u32, u32) asm(
    "_ZN2dk8MapColor15getOnColorTableEPhi");
void dk_RectParamBase_setColor(u32, u32, u32, u32,
                               u32) asm("_ZN2dk13RectParamBase8setColorEhhhh");
void YS_TARGET_free(u32 a0) asm("_ZN2YS6TARGET4freeEv");

f32 YS__MATH__JumpHeightToUpTime(f32 a0) {
    return __builtin_sqrtf((a0 + a0) / 0.40816324949264526f);
}
}  // namespace x25

// 0017d160 (src/anon/batch_w42.cpp)
namespace x26 {
void LoadDataFree(...) asm("_ZdlPv");
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
void change_action(void*, s32) asm("_ZN2YS3OBJ13change_actionENS_6ACTION2IDE");
void vm_call(u32, s32, void*, s32) asm("_ZN2YS2VM4callEiP8BD_VALUEi");
void vm_callback(u32, s32, void*, s32, void*) asm("_ZN2YS2VM8callbackEiP8BD_VALUEiPS0_");
u32 vm_start(void*, void*) asm("_ZN2YS2VM5StartEPvPNS_3OBJE");
void btlobj_pre_exec(void*) asm("_ZN2YS6BTLOBJ13_OVR_pre_execEv");
void collision_make(void*, s32, f32, f32) asm("_ZN2YS9COLLISION4makeEiff");
s32 has_ansem_entry(u32) asm("_ZN2Tz6JmInfo13HasAnsemEntryEj");
u8* item_each(void*) asm("_ZN2YS10ITEM_TABLE4EachEPKS0_");
void command_menu_clear(void*) asm("_ZN2YS12COMMAND_MENU5clearEv");
void mission_add_count(s32, s32) asm("_ZN2YS7MISSION8AddCountEii");
void YI__SEQUENCE__SetNumber(void*, s32) asm("_Z23YI__SEQUENCE__SetNumberjjjj");
void menu_help_leave(void) asm("_ZN2Tz9CMenuHelp5LeaveEv");
void ssl_bgm_stop(void) asm("_Z12ssl_bgm_stopjjjj");
u8* oarashi_config(void*) asm("_ZN2Ti9MGOarashi6configEv");
f32 acos_2f8aa0(f32) asm("_ZN3Axa15InnerProductXYZERKNS_8FVECTOR4ES2_");
void lay_file_build_data(void*, void*) asm("strcpy");
void select_begin_leave(void*) asm("dk__Obj2D__DoubleSuicideOn");
void select_set_flag(void*, s32) asm("dk_sprite_set_parent");

// 0017d160: angle between two vectors (VU0 dot product, clamped acos)
f32 YS__MATH__VectorAngle(void* a, void* b)
{
    f32 d;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvmul.xyz $vf1, $vf1, $vf2\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0"
        : "=f"(d) : "r"(a), "r"(b) : "$8");
    if (1.0f <= d) return 0.0f;
    if (d <= -1.0f) return 3.1415927f;
    return acos_2f8aa0(d);
}
}  // namespace x26

// 0017d1d8 (src/anon/batch_w275.cpp)
namespace x27 {
struct V4b { f32 x, y, z, w; } __attribute__((aligned(16)));
static inline void nrm(V4b* v) {
    f32 len;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)" : "=f"(len) : "r"(v) : "$8", "memory");
}
f32 sinf(f32) asm("sinf");
f32 cosf(f32) asm("cosf");

// Builds rotation matrix `m` around axis `a` by angle `ang`. Returns `m`.
f32* ys_math_axis_angle_matrix(f32* m, f32* a, f32 ang) {
    V4b v;
    v.x = a[0]; v.y = a[1]; v.z = a[2];
    nrm(&v);
    f32 x = v.x, y = v.y, z = v.z;
    f32 s = sinf(ang);
    f32 c = cosf(ang);
    f32 t = 1.0f - c;
    m[0] = x * x * t + c;
    m[1] = x * y * t + z * s;
    m[2] = x * z * t - y * s;
    m[3] = 0;
    m[4] = x * y * t - z * s;
    m[5] = y * y * t + c;
    m[6] = y * z * t + x * s;
    m[7] = 0;
    m[8] = x * z * t + y * s;
    m[9] = y * z * t - x * s;
    m[10] = z * z * t + c;
    m[11] = 0;
    m[12] = 0; m[13] = 0; m[14] = 0;
    m[15] = 1.0f;
    return m;
}
}  // namespace x27

// 0017d348 (src/anon/batch_w1975_nsa.cpp)
namespace x28 {
#define W1975_QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
#define W1975_QCOPY4(d, s) asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)" : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory")
struct W1975V {
    f32 x, y, z, w;
    W1975V() {}
    W1975V(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }
    W1975V(const W1975V& o) { W1975_QCOPY(this, &o); }
    W1975V& operator=(const W1975V& o) { if (this != &o) W1975_QCOPY(this, &o); return *this; }
    void scale(f32 s) {
        asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(this), "r"(this), "f"(s) : "$8", "memory");
    }
    f32 normalize() {
        f32 len;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)" : "=f"(len) : "r"(this) : "$8", "memory");
        return len;
    }
    void zero() { asm volatile("vsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(this) : "memory"); }
} __attribute__((aligned(16)));
static inline W1975V W1975_cross(const W1975V& a, const W1975V& b) {
    W1975V o;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf3, $vf0, $vf0\n\tvopmula.xyz ACC, $vf1, $vf2\n\tvopmsub.xyz $vf3, $vf2, $vf1\n\t.set noreorder\n\tsqc2 $vf3, 0(%0)\n\t.set reorder" : : "r"(&o), "r"(&a), "r"(&b) : "memory");
    return o;
}
struct W1975M {
    W1975V r[4];
    W1975M() {}
    W1975M& operator=(const W1975M& o) { if (this != &o) W1975_QCOPY4(this, &o); return *this; }
    W1975V operator*(const W1975V& v) const {
        W1975V o;
        asm volatile("lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\t.set noreorder\n\tsqc2 $vf5, 0(%0)\n\t.set reorder" : : "r"(&o), "r"(this), "r"(&v) : "memory");
        return o;
    }
    W1975V apply3(const W1975V& v) const {
        W1975V o;
        asm volatile("lqc2 $vf4, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tvmulax.xyz ACC, $vf1, $vf4x\n\tvmadday.xyz ACC, $vf2, $vf4y\n\tvmaddz.xyz $vf4, $vf3, $vf4z\n\tsqc2 $vf4, 0(%0)" : : "r"(&o), "r"(this), "r"(&v) : "memory");
        return o;
    }
} __attribute__((aligned(16)));
void W1975_identity(W1975M*) asm("_Z20fmatrix_set_identityPv");
void W1975_rotateX(W1975M*, f32) asm("_ZN2kn7FMatrix7rotateXEf");
void W1975_rotateY(W1975M*, f32) asm("_ZN2kn7FMatrix7rotateYEf");
void W1975_rotateZ(W1975M*, f32) asm("_ZN2kn7FMatrix7rotateZEf");
f32 W1975_FixRadian(f32) asm("_ZN2YS4MATH9FixRadianEf");
struct W1975Slot {
    u8 b0, b1; u16 id; u8 b4; u8 type; u16 pad6; s32 arg;
    bool small() { return type < 4; }
};
struct W1975Wk { u64 d0; u64 d8; u8 pad[32]; W1975V v; };
struct W1975Ai { void** vt; };
struct W1975Self {
    void** vt;
    u8 sub4[4];
    u32 f8;
    u8 pad12[20];
    u32 flags;
    bool isB0() { u32 f = flags; u8 b = f & 1; return b; }
    u8 pad36[2528 - 36];
    W1975Ai* ai;
    W1975Wk* wk;
    u8 pad2536[16];
    u8 sub2552[36];
    W1975Slot slot;
    u8 pad2600[8];
    W1975V v;
};
s32 W1975_Slot_is_exist(W1975Slot*) asm("_ZN2YS12COMMAND_SLOT8is_existEv");
s32 W1975_Slot_is_beep(const W1975Slot*) asm("_ZNK2YS12COMMAND_SLOT7is_beepEv");
s32 W1975_u_call4_001b8e88(u32) asm("_Z21YS__COMMAND_ELEM__Getjjjj");
s32 W1975_ctarget_001c8db8(void*, u32) asm("_Z18YS__MUTEX__is_lockjjjj");
void W1975_systemSePlay(s32, s32) asm("_ZN5SOUND12systemSePlayEii");
typedef void (*W1975VFn)(W1975Self*);
typedef s32 (*W1975AFn)(W1975Ai*);
struct W1975Work { u8 pad[8]; u8* p8; };
f32 W1975_Ev_get_float(void*) asm("_ZN2sa5EVENT9get_floatEPv");
W1975Work* W1975_Ev_entry_work_get(s32) asm("_ZN2sa5EVENT14entry_work_getEi");
void W1975_LookAt_release(u8*, f32, W1975V*) asm("_ZN2YS6LOOKAT7releaseEf");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
f32 YS__MATH__VectorAngle(const W1975V*, const W1975V*) asm("YS__MATH__VectorAngle");
W1975M ys_math_axis_angle_matrix(const W1975V&, f32) asm("ys_math_axis_angle_matrix");
void func_002fd188(void (*)(void)) asm("func_002fd188");
static inline f32 W1975_clampf(f32 v, f32 lo, f32 hi) { if (hi < v) v = hi; else if (v < lo) v = lo; return v; }

// Rotates a toward b by at most t * dk_vsync_func_frame_time radians.
W1975V ys_math_rotation_between(const W1975V& a, const W1975V& b, f32 t) {
    W1975V axis;
    W1975V na;
    W1975V nb;
    W1975M m;
    na = a;
    na.normalize();
    nb = b;
    nb.normalize();
    f32 ang;
    { W1975V c1 = na; W1975V c2 = nb; ang = YS__MATH__VectorAngle(&c1, &c2); }
    t = t * dk_vsync_func_frame_time;
    ang = W1975_clampf(ang, -t, t);
    axis = W1975_cross(na, nb);
    axis.normalize();
    m = ys_math_axis_angle_matrix(axis, ang);
    return m.apply3(na);
}
}  // namespace x28

// 0017d538 .. 0017d5e8 (src/anon/batch_wcx.cpp): rotate a vector about an axis by an angle
namespace x_d538 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct M4 { V4 r[4]; };
static inline void VCopyChk(V4* d, V4* s)
{
    if (d != s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
}
static inline f32 VNormalize(V4* d, V4* s)
{
    f32 r;
    asm volatile("lqc2 $vf1, 0(%2)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
                 : "=f"(r) : "r"(d), "r"(s) : "$8", "memory");
    return r;
}
static inline void VScale(V4* d, V4* s, f32 k)
{
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(s), "f"(k) : "$8", "memory");
}
static inline void CopyM(M4* d, M4* s)
{
    if (d != s) asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)" : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory");
}
static inline void ApplyM(V4* d, M4* m, V4* v)
{
    asm volatile("lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)" : : "r"(d), "r"(m), "r"(v) : "memory");
}
void fmatrix_set_identity(M4*) asm("fmatrix_set_identity");
M4* func_0011b6d8(M4*, f32) asm("func_0011b6d8");
M4* func_0011b720(M4*, f32) asm("func_0011b720");
f32 func_0017ce10(f32) asm("_ZN2YS4MATH9FixRadianEf");
// Rotates a vector around the Y axis by an angle.
V4* YS__MATH__VectorRotY(V4* out, V4* in, f32 ang) asm("YS__MATH__VectorRotY");
V4* YS__MATH__VectorRotY(V4* out, V4* in, f32 ang)
{
    M4 m;
    fmatrix_set_identity(&m);
    CopyM(&m, func_0011b720(&m, func_0017ce10(ang)));
    ApplyM(out, &m, in);
    return out;
}
// Rotates a vector around the X axis by an angle.
V4* YS__MATH__VectorRotX(V4* out, V4* in, f32 ang) asm("YS__MATH__VectorRotX");
V4* YS__MATH__VectorRotX(V4* out, V4* in, f32 ang)
{
    M4 m;
    fmatrix_set_identity(&m);
    CopyM(&m, func_0011b6d8(&m, func_0017ce10(ang)));
    ApplyM(out, &m, in);
    return out;
}
}  // namespace x_d538

// 0017d698 (src/anon/batch_w1784.cpp)
namespace x31 {
#define W1784_QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
#define W1784_QCOPY4(d, s) asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)" : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory")
struct W1784QV {
    f32 x, y, z, w;
    W1784QV() {}
    W1784QV(const W1784QV& o) { W1784_QCOPY(this, &o); }
    W1784QV& operator=(const W1784QV& o) { if (this != &o) W1784_QCOPY(this, &o); return *this; }
} __attribute__((aligned(16)));
struct W1784QM {
    W1784QV r[4];
    W1784QM() {}
    W1784QM(const W1784QM& o) { W1784_QCOPY4(this, &o); }
    W1784QM& operator=(const W1784QM& o) { if (this != &o) W1784_QCOPY4(this, &o); return *this; }
    W1784QV operator*(const W1784QV& v) const {
        W1784QV o;
        asm volatile("lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)" : : "r"(&o), "r"(this), "r"(&v) : "memory");
        return o;
    }
} __attribute__((aligned(16)));
f32 func_0017ce10(void) asm("func_0017ce10");
W1784QM ys_math_axis_angle_matrix(f32, void*) asm("ys_math_axis_angle_matrix");

// Rotates a vector around an axis.
W1784QV YS__MATH__VectorRot(const W1784QV& v, void* p) {
    W1784QM m;
    m = ys_math_axis_angle_matrix(func_0017ce10(), p);
    return m * v;
}
}  // namespace x31

// 0017d748 (src/anon/batch_w1937_nsa.cpp)
namespace x32 {
struct W1937V4 { f32 v[4]; };
f32 func_002f8b30(f32, f32) asm("func_002f8b30");

// Cubic Bezier curve point at `t` from four control points.
f32* YS__MATH__Bezier4(f32* out, W1937V4* p, f32 t) {
    s32 i = 0;
    f32* p0 = p[0].v; f32* p1 = p[1].v; f32* p2 = p[2].v; f32* p3 = p[3].v;
    f32 u = 1.0f - t;
    for (; i < 3; i++) {
        f32* o = &out[i];
        *o = p0[i] * func_002f8b30(u, 3.0f)
               + p1[i] * 3.0f * func_002f8b30(u, 2.0f) * t
               + p2[i] * 3.0f * u * func_002f8b30(t, 2.0f)
               + p3[i] * func_002f8b30(t, 3.0f);
    }
    return out;
}
}  // namespace x32

// 0017d8c0 (src/anon/batch_w8007.cpp)
namespace x33 {
#define W8007_QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
/* 0017d8c0: 16-byte copy through lq/sq (asm, no C equivalent). */
struct W8007V4 {
    f32 x, y, z, w;
    W8007V4& operator=(const W8007V4& s) {
        s32 z = this != &s; if (z > 0) W8007_QCOPY(this, &s);
        return *this;
    }
} __attribute__((aligned(16)));
struct W8007Obj { u8 pad[0x30]; W8007V4 v; };
void fmatrix_set_identity(void*) asm("fmatrix_set_identity");
void func_0011b7b0(void*, u32) asm("func_0011b7b0");
// Builds a matrix from a rotation and a position.
W8007Obj* YS__MATH__MakeMatrix(W8007Obj* a0, W8007V4* v, W8007V4* a2) asm("YS__MATH__MakeMatrix");
W8007Obj* YS__MATH__MakeMatrix(W8007Obj* a0, W8007V4* v, W8007V4* a2) {
    fmatrix_set_identity(a0);
    u32 t = (u32)v;
    v = &a0->v;
    func_0011b7b0(a0, t);
    *v = *a2;
    v->w = 1.0f;
    return a0;
}
#undef W8007_QCOPY
}  // namespace x33

// 0017d930 (src/anon/batch_w14.cpp)
namespace x34 {

// Number of decimal digits of n (0 for n <= 0).
s32 YS__MATH__GetFigure(s32 n) {  // digit_count
    s32 c = 0;
    s32 t = 1;
    while (t <= n) {
        t *= 10;
        c++;
    }
    return c;
}
}  // namespace x34
