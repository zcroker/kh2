/*
 * System overview: motion contexts (kn::Motion).
 * What it does in the game: builds a motion of the type given in its data (procedural prototype or
 *   raw keyframes), copies and frees motion contexts, and clears the results of the IK adjust
 *   entries.
 * Main functions: kn_motion_construct_by_type, kn::Motion::duplicateMotionContext,
 *   destroyMotionContext, clearIKAdjustResult, angle_wrap_pi_2.
 * Connections: kn::MotionPrototype0 (unit_00130d18.cpp).
 */
// Linked unit 0x00127a88-0x00127ec8 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include <stdarg.h>
#include "../tozawa/menu_sound.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "unit_0011c128_structs.hpp"

// kn::Motion context as kn__Motion__destroyMotionContext sees it.
struct KnMotionContext {
    u8 pad_0x0[0xc];
    u32 field_c;    // 0xc  heap block freed with the context
    u32 field_10;   // 0x10 heap block freed with the context
};
typedef char check_KnMotionContext_field_c[(offsetof(KnMotionContext, field_c) == 0xc) ? 1 : -1];
typedef char check_KnMotionContext_field_10[(offsetof(KnMotionContext, field_10) == 0x10) ? 1 : -1];

// 00127a88 (was src/anon/batch_w111.cpp)
namespace n00127a88 {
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
typedef void* (*AllocFn12)(Heap12*, s32, void*);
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
// Copies a motion context into a new block from `heap`: copies the motion data, matrices
// and tables and marks the skeleton matrices as needing an update. Returns the copy.
/*TARGET 00127a88*/
Dst12* kn__Motion__duplicateMotionContext(Src12* o, Heap12* heap) asm("_Z34kn__Motion__duplicateMotionContextPv");
Dst12* kn__Motion__duplicateMotionContext(Src12* o, Heap12* heap)
{
    s32 n = ((CountFn12)o->shape->vt[7])(o->shape);
    Dst12* r = (Dst12*)((AllocFn12)heap->vt[0])(heap, n * 80 + 32, __builtin_return_address(0));
    skeleton_matrices_invalidate(r);
    r->f12 = 0;
    V12* p = (V12*)((u8*)r + 32);
    r->pos = p;
    r->tbl = 0;
    r->mtx = (M12*)(p + n);
    r->shape = o->shape;
    for (s32 i = 0; i < n; i++) {
        r->pos[i] = o->pos[i];
        V12& d = r->pos[i]; V12& sv = o->scl[i]; d.w = sv.x;
        r->mtx[i] = o->mtx[i];
    }
    if (o->flags & 1) r->b25 = 1;
    if (o->sub) {
        r->f12 = ((SubFn12)o->sub->vt[4])(o->sub, o, heap);
        s32 k = o->sub->info->kind;
        if (k == 1) r->b24 = k; else r->b24 = 0;
        Src12Tbl* t = (Src12Tbl*)motion_find_entry_by_id(o->sub, 0);
        if (t) {
            s32 sz = t->n * 4;
            r->tbl = ((AllocFn12)heap->vt[0])(heap, sz + 4, 0);
            memcpy(r->tbl, t->data, sz);
            s16* e = (s16*)(sz + (u32)r->tbl);
            e[1] = -1;
            e[0] = -1;
        }
    }
    return r;
}
}  // namespace n00127a88

// 00127c70 (was src/anon/auto80_199_queue.cpp)
namespace n00127c70 {
// Frees a motion context: releases its two buffers (at 0xc and 0x10) and the context
// itself through allocator `a1`, after clearing it.
/*TARGET 00127c70*/
void kn__Motion__destroyMotionContext(u32 a0, Obj* a1, u32 motionContextArg) asm("_Z32kn__Motion__destroyMotionContextjP3Objj");
void kn__Motion__destroyMotionContext(u32 a0, Obj* a1, u32 motionContextArg) {
    Obj* s0 = a1;
    u32 motionContext = motionContextArg;

    u32 t7 = ((KnMotionContext*)motionContext)->field_c;
    if (t7 != 0) {
        ((VCall4)s0->vtbl[1])(s0, t7);
    }

    t7 = ((KnMotionContext*)motionContext)->field_10;
    if (t7 != 0) {
        ((VCall4)s0->vtbl[1])(s0, t7);
    }

    func_00124840(motionContext);
    ((VCall4)s0->vtbl[1])(s0, motionContext);
    (void)a0;
}
}  // namespace n00127c70

// 00127cf8 (was src/anon/tiny_auto80_queue.cpp)
namespace n00127cf8 {
// Clears the result word of each IK adjust entry in the list (32-byte entries) until the
// end-marker flag (bit 53).
/*TARGET 00127cf8*/
void kn__Motion__clearIKAdjustResult(u32 ikAdjust) asm("_Z31kn__Motion__clearIKAdjustResultj");
void kn__Motion__clearIKAdjustResult(u32 ikAdjust) {
    if (ikAdjust == 0) {
        return;
    }

    u64 mask = 1;
    mask <<= 53;
    u64 flags = ((KnIKAdjust*)ikAdjust)->flags;
    if ((flags & mask) != 0) {
        return;
    }

    ((KnIKAdjust*)ikAdjust)->flags_lo = 0;
loop:
    ikAdjust += 32;
    flags = ((KnIKAdjust*)ikAdjust)->flags;
    if ((flags & mask) == 0) {
        ((KnIKAdjust*)ikAdjust)->flags_lo = 0;
        goto loop;
    }
}
}  // namespace n00127cf8

// 00127d40 (was src/anon/batch_w44.cpp)
namespace n00127d40 {
u32 kn_motion_construct_by_type(u32, u32, u32, u32) asm("_Z27kn_motion_construct_by_typejjjj");
// set_vtbl_347940
void kn__MotionPrototype0__ctor(u32, u32) asm("kn__MotionPrototype0__ctor");
void kn__MotionRAW__ctor(u32, u32) asm("kn__MotionRAW__ctor");
// Builds a motion of the type in its data (prototype or raw).
/*TARGET 00127d40*/
u32 kn_motion_construct_by_type(u32 a, u32, u32, u32) asm("_Z27kn_motion_construct_by_typejjjj");
u32 kn_motion_construct_by_type(u32 a, u32, u32, u32) {
    u32 r = 0;
    u32 s = a + 144;
    switch (*(s32*)s) {
    case 0: kn__MotionPrototype0__ctor(a, s); r = a; break;
    case 1: kn__MotionRAW__ctor(a, s); r = a; break;
    }
    return r;
}
}  // namespace n00127d40

// 00127da0 (was src/anon/batch_w1.cpp)
namespace n00127da0 {
/*TARGET 00127da0*/
// 0x0011a918: definition moved into src/anon/unit_0011a660.cpp

// Virtual call: slot 0.
void call_vtable_slot0(void** o) asm("call_vtable_slot0");
// 0x0011a918: definition moved into src/anon/unit_0011a660.cpp

// Virtual call: slot 0.
void call_vtable_slot0(void** o) {
    (*(void (**)(void*))*o)(o);
}
}  // namespace n00127da0

// 00127dc8 (was src/anon/tiny_wrappers_more.cpp)
namespace n00127dc8 {
u32 kn_motion_construct_by_type(u32, u32, u32, u32) asm("_Z27kn_motion_construct_by_typejjjj");
/*TARGET 00127dc8*/
u32 kn_motion_construct_by_type_thunk(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z33kn_motion_construct_by_type_thunkjjjj");
u32 kn_motion_construct_by_type_thunk(u32 a0, u32 a1, u32 a2, u32 a3) {
    return kn_motion_construct_by_type(a0, a1, a2, a3);
}
}  // namespace n00127dc8

// 00127de0 (was src/anon/batch_w1664.cpp)
namespace n00127de0 {
// 0x00112568: definition moved into src/anon/unit_001117d8.cpp
void wtarget_00127de0(u32, u32, u32, u32) asm("_Z16wtarget_00127de0jjjj");
/*TARGET 00127de0*/
void wtarget_00127de0(u32, u32, u32, u32) asm("_Z16wtarget_00127de0jjjj");
void wtarget_00127de0(u32, u32, u32, u32) {}
}  // namespace n00127de0

// 00127de8 (was src/anon/batch_w55.cpp)
namespace n00127de8 {
/*TARGET 00127de8*/
// Wraps an angle into [-pi, pi].
f32 angle_wrap_pi_2(f32 a) asm("angle_wrap_pi_2");
// Wraps an angle into [-pi, pi].
f32 angle_wrap_pi_2(f32 a) {  // clampf
    if (a > 0.0f) {
        while (a > 3.1415927f) a -= 6.2831855f;
    } else {
        while (a < -3.1415927f) a += 6.2831855f;
    }
    return a;
}
}  // namespace n00127de8

// 00127e80 (gap function, not written before)
namespace g00127e80 {
void func_00127e80(void) asm("func_00127e80");
void func_00127e80(void) {}
}  // namespace g00127e80

// 00127e88 (was src/anon/tiny_wrappers_more.cpp)
namespace n00127e88 {
u32 func_00127de0(u32, u32, u32, u32) asm("_Z13func_00127de0jjjj");
/*TARGET 00127e88*/
u32 kn__Motion__static_init(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23kn__Motion__static_initjjjj");
u32 kn__Motion__static_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_00127de0(0x00000001u, 0x0000ffffu, a2, a3);
}
}  // namespace n00127e88

// 00127ea8 (gap function, not written before)
namespace g00127ea8 {
u32 func_00127de0(u32, u32, u32, u32) asm("_Z16wtarget_00127de0jjjj");
// _GLOBAL__D_ stub of this file.
u32 func_00127ea8(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_00127ea8");
u32 func_00127ea8(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_00127de0(0, 0x0000ffffu, a2, a3);
}
}  // namespace g00127ea8

