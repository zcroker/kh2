/*
 * System overview: First part of one original file (effect objects that fly out of ys_prize_effect_manager): the
 *   ctor pair, the manager z-sort hook and the two object init functions. 0x1c70e8 partial asm.
 * Classes: YS::PRIZEOBJ (4), YS::PRIZEEFFECT (2).
 * Functions: YS::PRIZEEFFECT::PRIZEEFFECT, YS::PRIZEEFFECT::phase_land, YS::PRIZEOBJ::PRIZEOBJ,
 *   YS::PRIZEOBJ::PRIZEOBJ_c1, YS::PRIZEOBJ::_OVR_exec, YS::PRIZEOBJ::appear.
 * Uses: YS::MASSEFFECT::MANAGER, YS::MASSOBJ, YS::OBJ, YS::SIZEBLOCK, obj_init_from_src,
 *   ys_masseffect_manager_vtable.
 */
// Linked unit 0x1c6e58-0x1c70e8: first part of one original file (effect objects that fly out of
// ys_prize_effect_manager): the ctor pair, the manager z-sort hook and the two object init functions.
// 0x1c70e8 (partial asm, needs -fno-schedule-insns) stays in src/anon/batch_w3719_nosched.cpp;
// the rest of the file is src/anon/unit_001c7148.cpp. Every function and global is bound by asm label.
#include "../common/types.h"

struct NoTail { ~NoTail() {} };

// 001c6e58 (from src/anon/batch_w24.cpp)
namespace n001c6e58 {
void YS__MASSOBJ__MASSOBJ_base(u32*, u32, s32, s32, s32, u32, u32) asm("YS__MASSOBJ__MASSOBJ_base");
extern void* ys_masseffect_manager_vtable[] asm("ys_masseffect_manager_vtable");
void YS__PRIZEOBJ__PRIZEOBJ(u32* p, u32 a, u32 b, u32 c) asm("YS__PRIZEOBJ__PRIZEOBJ");
void YS__PRIZEOBJ__PRIZEOBJ(u32* p, u32 a, u32 b, u32 c) {
    YS__MASSOBJ__MASSOBJ_base(p, a, 0, 1, 0, c, b);
    *(void**)p = ys_masseffect_manager_vtable;
}
} // n001c6e58

// 001c6ea0 (from src/anon/batch_w25.cpp)
namespace n001c6ea0 {
extern u8 ys_masseffect_manager_vtable asm("ys_masseffect_manager_vtable");
void YS__MASSOBJ__MASSOBJ_base(void*, u32, u32, u32, u32, u32, u32) asm("YS__MASSOBJ__MASSOBJ_base");
void YS__PRIZEOBJ__PRIZEOBJ_c1(void* o, u32 a, u32 b, u32 c) asm("YS__PRIZEOBJ__PRIZEOBJ_c1");
void YS__PRIZEOBJ__PRIZEOBJ_c1(void* o, u32 a, u32 b, u32 c) {
    YS__MASSOBJ__MASSOBJ_base(o, a, 0, 1, 0, c, b);
    *(void**)o = &ys_masseffect_manager_vtable;
}
} // n001c6ea0

// 001c6ee8 (from src/anon/batch_w13.cpp)
namespace n001c6ee8 {
void YS__OBJ___OVR_exec(void*) asm("YS__OBJ___OVR_exec");  // to_16a950
void YS__MASSEFFECT__MANAGER__exec_zsort(void*) asm("YS__MASSEFFECT__MANAGER__exec_zsort");
void MANAGER_exec_zsort(u8*) asm("YS__PRIZEOBJ___OVR_exec");
void MANAGER_exec_zsort(u8* self) {
    YS__OBJ___OVR_exec(self);  // to_16a950
    YS__MASSEFFECT__MANAGER__exec_zsort(*(void**)(self + 2548));
}
} // n001c6ee8

// 001c6f10 (from src/anon/auto80_199_queue.cpp)
namespace n001c6f10 {
struct SizeBlockV { u8 pad_0[8]; u32 f_8; };
u32 YS__SIZEBLOCK__alloc(void*, u32, u32) asm("YS__SIZEBLOCK__alloc");
u32 YS__PRIZEEFFECT__phase_land(u32, u32, u32, u32, u32) asm("YS__PRIZEEFFECT__phase_land");
// Prize: allocates a prize effect from the pool and starts it in the landing phase.
u32 YS__PRIZEOBJ__appear(u8* a0, void* a1, void* a2, void* a3) asm("YS__PRIZEOBJ__appear");
u32 YS__PRIZEOBJ__appear(u8* a0, void* a1, void* a2, void* a3) {
    u32 out = 0;
    u8* p = *(u8**)(a0 + 2548) + 20;
    if (((SizeBlockV*)p)->f_8 != 0) {
        u32 ret = YS__SIZEBLOCK__alloc(p, 96, (u32)__builtin_return_address(0));  // record_index_calc
        YS__PRIZEEFFECT__phase_land(ret, (u32)a0, (u32)a1, (u32)a2, (u32)a3);
        out = ret;
    }
    return out;
}
} // n001c6f10

// 001c6fa8, 001c7048 (from src/anon/batch_w1776_nsa.cpp)
namespace n001c6fa8 {
struct W1776V4 { f32 x, y, z, w; };
struct W1776Obj {
    u8 pad0[0x14]; u8 b14; u8 pad15; s8 b16; u8 pad17[0x11];
    s32 f28; u8 pad2c[4]; W1776V4 v30; f32 f40; u8 b44; u8 b45; u8 pad46[2]; s32 f48; u8* f4c; void* f50;
};
struct W1776Src { u8 pad[0x9f4]; u32 f9f4; };
void obj_init_from_src(W1776Obj*, u32, u32, u32) asm("obj_init_from_src");

// Prize effect constructor: sets up the object from its source, clears its direction and
// sets the start timer (900) and colour.
void YS__PRIZEEFFECT__PRIZEEFFECT(W1776Obj* o, W1776Src* s, u8* p, u32 a, u32 b) asm("YS__PRIZEEFFECT__PRIZEEFFECT");
void YS__PRIZEEFFECT__PRIZEEFFECT(W1776Obj* o, W1776Src* s, u8* p, u32 a, u32 b) {
    obj_init_from_src(o, s->f9f4, a, b);
    o->f28 = 0;
    W1776V4* v = &o->v30;
    v->x = v->w = v->z = v->y = 0.0f;
    o->f40 = 900.0f;
    o->f50 = s;
    o->f4c = p;
    o->b44 = 0;
    o->b45 = 30;
    o->f48 = 0;
    o->b14 = *p;
    o->b16 = -1;
}

// Prize effect landing phase setup: inits the object from its source, clears its
// velocity, and sets its life (900), owner data and timers.
void YS__PRIZEEFFECT__phase_land(W1776Obj* o, W1776Src* s, u8* p, u32 a, u32 b) asm("YS__PRIZEEFFECT__phase_land");
void YS__PRIZEEFFECT__phase_land(W1776Obj* o, W1776Src* s, u8* p, u32 a, u32 b) {
    obj_init_from_src(o, s->f9f4, a, b);
    o->f28 = 0;
    W1776V4* v = &o->v30;
    v->x = v->w = v->z = v->y = 0.0f;
    o->f40 = 900.0f;
    o->f50 = s;
    o->f4c = p;
    o->b44 = 0;
    o->b45 = 30;
    o->f48 = 0;
    o->b14 = *p;
    o->b16 = -1;
}
} // n001c6fa8
