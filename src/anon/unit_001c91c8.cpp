/*
 * System overview: the LK dash action (YS::ACTION_LKDASH; "lk" is probably the Pride Lands world
 *   code, so probably lion Sora's dash, though the function comments read it as a lock-on dash).
 * What it does in the game: the action sets the dash
 *   velocity and motion, steers the dash direction each frame and lets him (or a party member) jump
 *   out of the dash at dash speed.
 * Main functions: YS::ACTION_LKDASH::start, control, party_jump, the speed values getter and the
 *   party jump helper.
 * Globals: ys_pref_player, dk_vsync_func_frame_time.
 * Connections: YS::SACRIFICE follows in the next unit.
 * Struct layouts: src/anon/unit_001c91c8_structs.hpp.
 */
// Linked unit 0x1c91c8-0x1c9770: the class with the vtable at 0x351f08 (gap methods 0x1c9288,
// 0x1c94c8 and 0x1c9608 written here). .rodata at 0x36e098. YS::SACRIFICE (sacrifice.cpp) follows.

#include "../common/types.h"
#include "unit_001c91c8_structs.hpp"

// ---- 001c91c8 from src/anon/batch_w87.cpp
namespace n001c91c8 {
void YS__MOTION__start_2(void*, s32, f32, f32) asm("YS__MOTION__start_2");
void func_0017f5e0(void*, s32, s32, f32, f32) asm("func_0017f5e0");
extern u8* ys_pref_player asm("ys_pref_player");
struct Elem64 { u8 p8[8]; void* h; u8 d[52]; ~Elem64() {} } __attribute__((aligned(16)));
// Starts the LKDASH action: sets the velocity from the dash speed, plays the dash motion and sets
// its timer.
void YS__ACTION_LKDASH__start(void* unused, u8* p) asm("YS__ACTION_LKDASH__start");
void YS__ACTION_LKDASH__start(void* unused, u8* p) {
    f32 tmp[4] __attribute__((aligned(16)));
    YsPartyObj* po = (YsPartyObj*)p;
    f32* dst = po->vel;
    f32 s = ((U1c91c8Param*)po->param)->dash_speed;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(tmp), "r"(po->movement), "f"(s) : "$8", "memory");
    if (dst != tmp)
        asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(dst), "r"(tmp) : "$8", "memory");
    po->flags_10c = (po->flags_10c | 0x10) & ~0x20;
    YS__MOTION__start_2(p + 320, 202, 0.0f, 0.0f);
    func_0017f5e0(p + 320, 201, 0, 0.0f, 0.0f);
    po->field_f0 = ((U1c91c8Cfg*)ys_pref_player)->field_c0;
}
}  // namespace n001c91c8

// ---- 001c9288 gap: vtable 0x351f08 slot 1
namespace n001c9288 {
void func_001c9288(void* self, YsPartyObj* o) asm("func_001c9288");
void func_001c9288(void* self, YsPartyObj* o) {
    o->flags_10c &= ~0x10;
}
}  // namespace n001c9288

// ---- 001c92a0 from src/anon/batch_w320.cpp
namespace n001c92a0 {
struct QWord {
    union { u32 v[4]; f32 f[4]; };
    QWord() {}
    QWord(const QWord& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    QWord& operator=(const QWord& o) { if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); return *this; }
} __attribute__((aligned(16)));
static inline f32 Normalize(QWord* v) {
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
                 : "=f"(r) : "r"(v) : "$8", "memory");
    return r;
}
static inline QWord Cross(QWord& a, QWord& b) {
    QWord r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf3, $vf0, $vf0\n\tvopmula.xyz ACC, $vf1, $vf2\n\tvopmsub.xyz $vf3, $vf2, $vf1\n\tsqc2 $vf3, 0(%0)" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline f32 Dot(QWord& a, QWord& b) {
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvmul.xyz $vf1, $vf1, $vf2\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0" : "=f"(r) : "r"(&a), "r"(&b) : "$8", "memory");
    return r;
}
struct Sub2884 { u32 f0; u32 f4; u32 f8; };
struct Cfg { u8 pad[172]; f32 f172; u8 pad176[12]; f32 f188; };
struct Ob {
    u8 p0[16]; QWord q16; QWord q32; u8 p48[268 - 48]; u32 flags; u8 p272[320 - 272];
    u8 sub[32]; u32 f352; u8 p356[380 - 356]; s32 f380; s32 f384; u8 p388[2884 - 388]; Sub2884* p2884;
};
extern Cfg* ys_pref_player asm("ys_pref_player");
s32 id_in_201_204(void) asm("id_in_201_204");
void YS__ACTION_LKDASH__check_cancel(void*, Ob*) asm("YS__ACTION_LKDASH__check_cancel");
void func_0017f540(void*, s32, f32, f32) asm("func_0017f540");
void func_0017f5e0(void*, s32, s32, f32, f32) asm("func_0017f5e0");
void func_0016bd60(Ob*, s32) asm("func_0016bd60");
// Control step of the Lock-on dash action: steers the dash toward the target (normalize,
// cross and dot products), checks for cancel and ends the action when it arrives or is
// cancelled.
void YS__ACTION_LKDASH__control(void* x, Ob* o) asm("YS__ACTION_LKDASH__control");
void YS__ACTION_LKDASH__control(void* x, Ob* o)
{
    QWord v;
    v = o->q32;
    Normalize(&v);
    QWord c;
    c = Cross(v, o->q16);
    u32 fl = o->flags;
    if (fl & 0x10) {
        f32 d = Dot(v, o->q16);
        if (id_in_201_204() && !(o->p2884->f8 & 4)) {                  
            o->flags &= ~0x10;
            func_0017f540(o->sub, 202, 0.0f, 0.0f);
            if (c.f[1] <= 0.0f) func_0017f5e0(o->sub, 203, 0, 0.0f, 0.0f);
            else func_0017f5e0(o->sub, 204, 0, 0.0f, 0.0f);
            return;
        }
        if (!(o->flags & 0x20)) {
            void* s = o->sub;
            if (o->f352 & 4) {
                if (ys_pref_player->f188 < d) {
                    func_0017f540(s, 201, 8.0f, 0.0f);
                } else {
                    f32 z = 0.0f; s32 id = 203; if (!(c.f[1] <= z)) id = 204; func_0017f540(s, id, 12.0f, z);
                }
                return;
            }
        }
    } else if ((fl & 0x20) && o->f384 == o->f380) {
        u32 t = o->f352;
        if (t & 0x10) goto call;
        if (t & 4) {
        call:
            func_0016bd60(o, 0);
            return;
        }
    }
    YS__ACTION_LKDASH__check_cancel(x, o);
}
}  // namespace n001c92a0

// ---- 001c94c8 gap: vtable 0x351f08 slot 7
namespace n001c94c8 {
struct V94c8 { f32 x, y, z, w; } __attribute__((aligned(16)));
extern u8* ys_pref_player asm("ys_pref_player");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
V94c8 kn__MotionPrototype0__calcLimitValue(u8*, f32, f32) asm("kn__MotionPrototype0__calcLimitValue");
u32 id_in_201_204(void*, u8*) asm("_Z13id_in_201_204jjjj");
void func_0017f540(u8*, s32, f32, f32) asm("_ZN2YS6MOTION6changeEiff");
void func_0017f5e0(u8*, s32, s32, f32, f32) asm("_ZN2YS6MOTION4pushEiffPFvPNS_3OBJEE");
// Returns the movement speed values for an object (dash speed and limits), using the
// motion's limit value.
V94c8 func_001c94c8(void* self, u8* o) asm("func_001c94c8");
V94c8 func_001c94c8(void* self, u8* o) {
    V94c8 unused;
    f32 v;
    YsPartyObj* po = (YsPartyObj*)o;
    u32 fl = po->flags_10c;
    if (fl & 0x10) {
        U1c91c8Param* t = (U1c91c8Param*)po->param;
        po->movement[3] = t->dash_speed;
        v = t->field_28;
    } else if (fl & 0x20) {
        po->movement[3] = 0.0f;
        v = ((U1c91c8Cfg*)ys_pref_player)->field_c8;
    } else {
        if (0.0f < po->movement[3]) po->movement[3] = ((U1c91c8Cfg*)ys_pref_player)->field_cc;
        f32 t = po->field_f0 - dk_vsync_func_frame_time;
        po->field_f0 = t;
        if (t <= 0.0f) {
            if (id_in_201_204(self, o)) func_0017f540(o + 320, 202, 0.0f, 0.0f);
            func_0017f5e0(o + 320, 5, 0, 0.0f, 0.0f);
            func_0017f5e0(o + 320, 0, 0, 0.0f, 0.0f);
            po->flags_10c |= 0x20;
        }
        v = ((U1c91c8Cfg*)ys_pref_player)->field_c4;
    }
    return kn__MotionPrototype0__calcLimitValue(o, v, v);
}
}  // namespace n001c94c8

// ---- 001c9608 gap: vtable 0x351f08 slot 4
namespace n001c9608 {
struct V9608 {
    f32 x, y, z, w;
    V9608() {}
    V9608(const V9608& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    V9608& operator=(const V9608& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    f32 normalize() {
        f32 len;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)" : "=f"(len) : "r"(this) : "$8", "memory");
        return len;
    }
} __attribute__((aligned(16)));
void YS__OBJ__prepare_jump(u8*, V9608) asm("YS__OBJ__prepare_jump");
void func_0016bd60(u8*, s32) asm("_ZN2YS3OBJ13change_actionENS_6ACTION2IDE");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");
// Party member: starts a jump with its horizontal velocity and plays the jump motion.
void func_001c9608(void* self, u8* o) asm("func_001c9608");
void func_001c9608(void* self, u8* o) {
    V9608 v;
    v = *(V9608*)((YsPartyObj*)o)->jump_vel;
    v.y = 0.0f;
    v.w = v.normalize();
    YS__OBJ__prepare_jump(o, v);
    func_0016bd60(o, 26);
    YS__MOTION__start_2(o + 320, 4, 8.0f, 0.0f);
    ((YsPartyObj*)o)->flags_108 |= 0x4000000;
}
}  // namespace n001c9608

// ---- 001c96c8 from src/anon/batch_w67.cpp
namespace n001c96c8 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
#define QCOPYN(d, s) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(d), "r"(s) : "$8", "memory")
struct Vec4 {
    f32 x, y, z, w;
    Vec4() {}
    Vec4(const Vec4& o) { QCOPYN(this, &o); }
    Vec4& operator=(const Vec4& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
struct Mtx {
    Vec4 r[4];
    Mtx() {}
    Mtx& operator=(const Mtx& o) {
        if (this != &o)
            asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                         "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                         : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
void YS__OBJ__prepare_jump(void*, Vec4) asm("YS__OBJ__prepare_jump");
void YS__MOTION__start_2(void*, s32, f32, f32) asm("YS__MOTION__start_2");
Vec4 YS__ACTION_IDLE__Jump(u8*, s32*, u8) asm("YS__ACTION_IDLE__Jump");
// Jump out of a lock-on dash: with the dash flag set it jumps at dash speed and sets
// jump state 5; otherwise it does a normal jump with its motion and the usual fall and
// land motions.
void YS__ACTION_LKDASH__party_jump(void* a, u8* o, u8 f) asm("YS__ACTION_LKDASH__party_jump");
void YS__ACTION_LKDASH__party_jump(void* a, u8* o, u8 f)
{
    s32 x;
    Vec4 v = YS__ACTION_IDLE__Jump(o, &x, f);
    YsPartyObj* po = (YsPartyObj*)o;
    if (po->flags_10c & 0x10) {
        v.w = ((U1c91c8Param*)po->param)->dash_speed;
        YS__OBJ__prepare_jump(o, v);
        o[1300] = 5;
    } else {
        YS__OBJ__prepare_jump(o, v);
    }
    YS__MOTION__start_2(o + 320, x, 0.0f, 0.0f);
    po->jump_fall_motion = 4;
    po->jump_land_motion = 5;
}
}  // namespace n001c96c8

