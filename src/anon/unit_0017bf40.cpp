/*
 * System overview: Start of the file before YS::FRIEND (its classes have vtables at
 *   0x34eb58/0x34eb88, retail data, with the base methods 0x17a8f8/0x17a938 from the previous
 *   file), up to the VU0 vtable method 0x17c290 (never written) (and more).
 * Classes: YS::ACTION_IDLE (1), YS::COMMAND (1), x0::YS::COMMAND (1), x2::YS::ACTION_IDLE (1),
 *   x3::YS::ACTION_IDLE (1), x5::YS::ACTION_IDLE (1).
 * Functions: YS::ACTION_IDLE::change_motion, YS::COMMAND::set, x0::YS::COMMAND::clear,
 *   x2::YS::ACTION_IDLE::Jump, x3::YS::ACTION_IDLE::party_jump, x5::YS::ACTION_IDLE::control,
 *   func_0017c290.
 * Uses: YS::OBJ, YS::ACTION_IDLE, YS::COMMAND_ELEM, YS::MOTION, kn::MotionPrototype0,
 *   dk_vsync_func_frame_time.
 */
#include "../common/types.h"
#include "unit_0017bf40_obj.h"

// 0x17bf40-0x17c400: start of the file before YS::FRIEND (its classes have vtables at 0x34eb58/0x34eb88,
// retail data, with the base methods 0x17a8f8/0x17a938 from the previous file), up to the VU0 vtable
// method 0x17c290 (never written before 2026-11-18); the file goes on in src/anon/unit_0017c400.cpp.
// Each function keeps the declarations of the source it was matched in (namespace xN); every symbol
// is bound by asm label.

// 0017bf40 (src/anon/auto80_199_queue.cpp)
// shared by the functions below (was copied into each namespace)
struct VObj;
struct Obj;
struct Arg;
struct Tk;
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
struct Tk { u32 f0; s32 id; };

namespace x0 {
typedef void (*Fn0)(void);
typedef void (*Fn2)(u32, u32);
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
typedef void (*VCall4)(Obj*, u32);
u32 func_00190128(...) asm("func_00190128");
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

// Clears a command: sets its id to 0, clears its target queue and its low five flags.
void YS__COMMAND__clear(u32 cmd) {
    ((YsCommand17b*)cmd)->id = 0;

    YsCommand17b* cmdCopy = (YsCommand17b*)cmd;
    func_00190128((u32)((YsCommand17b*)cmd)->queue);

    u32 flags = cmdCopy->flags;
    u32 t6 = (u32)-2;
    u32 t5 = (u32)-3;
    flags &= t6;
    flags &= t5;
    t6 = (u32)-5;
    flags &= t6;
    t5 = (u32)-9;
    flags &= t5;
    t6 = (u32)-17;
    flags &= t6;
    cmdCopy->flags = flags;
}
}  // namespace x0

// 0017bfa0 (src/anon/auto80_199_queue.cpp)
namespace x1 {
typedef void (*Fn0)(void);
typedef void (*Fn2)(u32, u32);
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
typedef void (*VCall4)(Obj*, u32);
u32 func_00190128(...) asm("func_00190128");
u32 YS__COMMAND_ELEM__Get(...) asm("YS__COMMAND_ELEM__Get");
typedef void (*FnA0)(u32);
typedef void (*VirtCall)(u32 a0, u32 a1, u32 a2);
typedef void (*VirtCall2)(u32 a0, u32 a1);
void YS__COMMAND__set(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__COMMAND__set");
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
struct Auto80_199QueueCopy {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u32 e;
};

// Fills a command `cmd` with element id `elemId` and its kind (looking the element up
// when `elemArg` is 0), and copies the target from `src` or clears it.
void YS__COMMAND__set(u32 cmd, u32 elemId, u32 src, u32 elemArg) {
    ((YsCommand17b*)cmd)->id = (u16)elemId;

    YsCommand17b* cmdCopy = (YsCommand17b*)cmd;
    u32 elem = elemArg;
    u32 srcCopy = src;

    if (elemArg == 0) {
        elem = YS__COMMAND_ELEM__Get(elemId);
    }

    u32 kind = ((YsCommandElem17b*)elem)->kind;
    cmdCopy->kind = (u16)kind;

    if (srcCopy == 0) {
        func_00190128((u32)cmdCopy->queue);
        return;
    }

    *(Auto80_199QueueCopy*)cmdCopy->queue = *(Auto80_199QueueCopy*)srcCopy;
}
}  // namespace x1

// 0017c030 (src/anon/batch_w45.cpp)
namespace x2 {
typedef void (*VFn)(u8*);
typedef void (*VFn3)(u8*, u32, u32);
f32 YS__OBJ__get_jump_height_2(u8*, void*) asm("YS__OBJ__get_jump_height_2");
void* TASK_MANAGER__create_thread(u32, u32, u32, void*, u32) asm("TASK_MANAGER__create_thread");
Tk* func_00102818_t(u32, u32, u32, void*, u32) asm("TASK_MANAGER__create_thread");

// Jump target for the idle action: copies the object position, sets Y to its jump height, and sets
// object flag 0x10000 when `flag` is set.
u8* YS__ACTION_IDLE__Jump(u8* out, u8* obj, void* a2, u8 flag) {
    u8* src = (u8*)&((YsObj17b*)obj)->pos;
    if (out != src) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(out), "r"(src) : "$8", "memory");
    ((YsVec17b*)out)->y = YS__OBJ__get_jump_height_2(obj, a2);
    if (flag) ((YsObj17b*)obj)->flags |= 0x10000;
    return out;
}
}  // namespace x2

// 0017c0a0 (src/anon/batch_w45.cpp)
namespace x3 {
typedef void (*VFn)(u8*);
typedef void (*VFn3)(u8*, u32, u32);
f32 YS__OBJ__get_jump_height_2(u8*, void*) asm("YS__OBJ__get_jump_height_2");
void YS__OBJ__prepare_jump(u8*, void*) asm("YS__OBJ__prepare_jump");
void YS__MOTION__start_2(u8*, u32, f32, f32) asm("YS__MOTION__start_2");
void* TASK_MANAGER__create_thread(u32, u32, u32, void*, u32) asm("TASK_MANAGER__create_thread");
Tk* func_00102818_t(u32, u32, u32, void*, u32) asm("TASK_MANAGER__create_thread");
u8* YS__ACTION_IDLE__Jump(u8* out, u8* obj, void* a2, u8 flag) asm("YS__ACTION_IDLE__Jump");

// Idle action: makes a party member jump (computes the jump and starts it).
void YS__ACTION_IDLE__party_jump(u32 a0, u8* obj, u8 flag) {
    u8 tmp[16] __attribute__((aligned(16)));
    u8 v[16] __attribute__((aligned(16)));
    u32 w;
    YS__ACTION_IDLE__Jump(tmp, obj, &w, flag);
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(v), "r"(tmp) : "$8", "memory");
    YS__OBJ__prepare_jump(obj, v);
    YS__MOTION__start_2(((YsObj17b*)obj)->motion, w, 0.0f, 0.0f);
    ((YsObj17b*)obj)->field_100 = 4;
    ((YsObj17b*)obj)->field_104 = 5;
}
}  // namespace x3

// 0017c108 (src/anon/batch_wcx2.cpp)
namespace x4 {
void func_0017f540(u8*, u32, f32, f32) asm("func_0017f540");
static inline __attribute__((always_inline)) void h_0017c108(u8* q, u32 f, u32 v) {
    if ((f & 4) || ((f & 0x10) && v)) func_0017f540(q, v, 8.0f, 0.0f);
}
void YS__ACTION_IDLE__change_motion(u32 a0, u8* p, u32 a2) asm("YS__ACTION_IDLE__change_motion");
void YS__ACTION_IDLE__change_motion(u32 a0, u8* p, u32 a2) { h_0017c108(((YsObj17b*)p)->motion, ((YsObj17b*)p)->flags_160, a2); }
}  // namespace x4

// 0017c160 (src/anon/batch_w1834.cpp)
namespace x5 {
struct W1834Sub { u8 pad[0x14]; s32 st; };
struct W1834Bits { u32 b0 : 1; };
struct W1834Obj {
    u8 p0[0x1c]; f32 v;
    u8 p1[0x110 - 0x20]; f32 a; f32 b;
    u8 p2[0x140 - 0x118]; W1834Sub sub;
    u8 p3[0x164 - 0x158]; W1834Bits bits;
    u8 p4[0x588 - 0x168]; u32 flags;
};
s32 func_0016a070(W1834Obj*) asm("func_0016a070");
void YS__OBJ__footstep(W1834Obj*, s32) asm("YS__OBJ__footstep");
void YS__ACTION_IDLE__change_motion(void*, W1834Obj*, s32) asm("YS__ACTION_IDLE__change_motion");
void YS__OBJ__footprint(W1834Obj*, s32) asm("YS__OBJ__footprint");

// Controls the idle action: footprints and footsteps, and changes the idle motion.
void YS__ACTION_IDLE__control(void* self, W1834Obj* o) {
    s32 r = 0;
    f32 v = o->v;
    if (v > 0.0f) {
        r = 1;
        if (!(v < (o->a + o->b) * 0.5f)) r = 2;
        if ((o->flags & 0x80) && o->sub.st == 0) {
            if (func_0016a070(o) != 14) {
                YS__OBJ__footprint(o, 10);
                YS__OBJ__footprint(o, 11);
            }
        }
    } else if (o->flags & 0x80) {
        W1834Sub* s = &o->sub;
        if (!(u8)o->bits.b0) {
            if ((u32)(s->st - 1) < 2) {
                YS__OBJ__footstep(o, 8);
                if (func_0016a070(o) != 14) {
                    YS__OBJ__footprint(o, 8);
                    YS__OBJ__footprint(o, 9);
                }
            }
        }
    }
    YS__ACTION_IDLE__change_motion(self, o, r);
}
}  // namespace x5

// 0017c290 (gap: the object's move direction: from kn__MotionPrototype0__calcLimitValue when steered, else its velocity
// normalised and scaled, with the scaled copy kept at +32)
namespace g0017c290 {
struct V {
    f32 x, y, z, w;
    V() {}
    V(const V& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    V& operator=(const V& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    f32 normalize() {
        f32 len;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
                     : "=f"(len) : "r"(this) : "$8", "memory");
        return len;
    }
    void zero() { asm volatile("vsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(this) : "memory"); }
} __attribute__((aligned(16)));
static inline V operator*(const V& a, f32 s) {
    V r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "f"(s) : "$8", "memory");
    return r;
}
struct P { u8 pad[40]; f32 f40, f44; };
struct Obj {
    u8 pad0[16];
    V vel;          // 16
    V dir;          // 32
    u8 pad48[192];
    f32 f240;       // 240
    u8 pad244[56];
    P* p300;        // 300
    u8 pad304[48];
    u32 f352;       // 352
    u32 f356;       // 356
    u8 pad360[1704];
    u32 f2064;      // 2064
};
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
V kn__MotionPrototype0__calcLimitValue(Obj*, f32, f32) asm("kn__MotionPrototype0__calcLimitValue");
// Returns the movement for an object this frame: a limited value when locked by flags,
// otherwise its velocity direction times speed times frame time (also stored as its
// direction), or zero when it is not moving.
V func_0017c290(void* self, Obj* o) asm("func_0017c290");
V func_0017c290(void* self, Obj* o) {
    if (o->f352 & 0x40) return kn__MotionPrototype0__calcLimitValue(o, o->f240, o->f240);
    if ((bool)(o->f356 & 1)) {
        f32 y;
        if (o->f2064) y = o->p300->f40; else y = o->p300->f44;
        return kn__MotionPrototype0__calcLimitValue(o, o->p300->f40, y);
    }
    V v;
    v = o->vel;
    f32 w = v.w;
    if (0.0f < w) {
        v.normalize();
        v = v * (w * dk_vsync_func_frame_time);
        o->dir = v * w;
    } else {
        v.zero();
        o->dir.zero();
    }
    v.w = 1.0f;
    return v;
}
}  // namespace g0017c290
