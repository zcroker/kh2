/*
 * System overview: constructors and destructors of the prototype motion (kn::MotionPrototype0).
 * What it does in the game: the constructors (two copies) build the base motion, set the vtable and
 *   point the bone buffers into the shared work area; the destructors restore the vtable and run
 *   the motion destructor (with a deleting variant).
 * Globals: kn_motion_prototype0_vtable. Connections: the calc in unit_00130d18.cpp.
 */
// Linked unit 0x00127ec8-0x00128040.
#include "../common/types.h"

// 00127ec8 (gap: the other constructor clone, same body as 0x127f40)
// shared by the functions below (was copied into each namespace)
struct E64;
struct H3;
struct P3;
struct E64 { u8 b[64]; };
struct H3 { u8 pad[16]; u32 lo : 16; u32 hi : 16; u32 pad2; u32 off; };
struct P3 { u32 vt; H3* h; u32 base; u32 a; u32 b; u32 c; };

namespace g00127ec8 {
void kn__Motion__ctor(void*) asm("kn__Motion__ctor");
extern void* kn_motion_prototype0_vtable[] asm("kn_motion_prototype0_vtable");
extern E64 dk_octdrawfile_slot_table[] asm("dk_octdrawfile_slot_table");
void kn__ModelHRC__setHierarchy(u8*, s32) asm("kn__ModelHRC__setHierarchy");
// Motion prototype constructor (second copy): builds the base motion and points its bone
// buffers into the shared work area.
void func_00127ec8(P3* p) asm("func_00127ec8");
void func_00127ec8(P3* p) {
    kn__Motion__ctor(p);  // obj_ctor_347b88
    p->vt = (u32)kn_motion_prototype0_vtable;
    H3* h = p->h;
    s32 n = h->hi - h->lo;
    p->base = (u32)dk_octdrawfile_slot_table;
    p->a = (u32)(dk_octdrawfile_slot_table + h->hi);
    p->b = (u32)((E64*)p->a + n);
    p->c = (u32)((E64*)p->b + n);
    kn__ModelHRC__setHierarchy((u8*)h + h->off, n);
}
}  // namespace g00127ec8

// 00127f40 (was src/anon/batch_w43.cpp)
namespace n00127f40 {
void kn__Motion__ctor(void*) asm("kn__Motion__ctor");
// obj_ctor_347b88
extern void* kn_motion_prototype0_vtable[] asm("kn_motion_prototype0_vtable");
extern E64 dk_octdrawfile_slot_table[] asm("dk_octdrawfile_slot_table");
void kn__ModelHRC__setHierarchy(u8*, s32) asm("kn__ModelHRC__setHierarchy");
// Motion prototype constructor: builds the base motion, sets its vtable and points its
// bone buffers into the shared work area.
/*TARGET 00127f40*/
void kn__MotionPrototype0__ctor(P3* p) asm("kn__MotionPrototype0__ctor");
void kn__MotionPrototype0__ctor(P3* p) {
    kn__Motion__ctor(p);  // obj_ctor_347b88
    p->vt = (u32)kn_motion_prototype0_vtable;
    H3* h = p->h;
    s32 n = h->hi - h->lo;
    p->base = (u32)dk_octdrawfile_slot_table;
    p->a = (u32)(dk_octdrawfile_slot_table + h->hi);
    p->b = (u32)((E64*)p->a + n);
    p->c = (u32)((E64*)p->b + n);
    kn__ModelHRC__setHierarchy((u8*)h + h->off, n);
}
}  // namespace n00127f40

// 00127fb8 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n00127fb8 {
// set_vtbl_347940
u32 kn__Motion__dtor_base(u32, u32, u32, u32) asm("_Z21kn__Motion__dtor_basejjjj");
extern u8 kn_motion_prototype0_vtable asm("kn_motion_prototype0_vtable");
// Motion prototype destructor (base variant): restores its vtable and runs the motion destructor.
/*TARGET 00127fb8*/
u32 kn__MotionPrototype0__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z31kn__MotionPrototype0__dtor_basejjjj");
u32 kn__MotionPrototype0__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, result, vtable;
    vtable = (u32)&kn_motion_prototype0_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = vtable;
    u32 (*fp_call4_00124c08)(u32, u32, u32, u32) = kn__Motion__dtor_base;
    result = fp_call4_00124c08(r4, r5, r6, r7);
    return result;
}
}  // namespace n00127fb8

// 00127fe0 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n00127fe0 {
// set_vtbl_347940
u32 kn__Motion__dtor_base(u32, u32, u32, u32) asm("_Z21kn__Motion__dtor_basejjjj");
extern u8 kn_motion_prototype0_vtable asm("kn_motion_prototype0_vtable");
// Motion prototype destructor: restores its vtable and runs the motion destructor.
/*TARGET 00127fe0*/
u32 kn__MotionPrototype0__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z26kn__MotionPrototype0__dtorjjjj");
u32 kn__MotionPrototype0__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, result, vtable;
    vtable = (u32)&kn_motion_prototype0_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = vtable;
    u32 (*fp_call4_00124c08)(u32, u32, u32, u32) = kn__Motion__dtor_base;
    result = fp_call4_00124c08(r4, r5, r6, r7);
    return result;
}
}  // namespace n00127fe0

// 00128008 (was src/anon/batch_w14.cpp)
namespace n00128008 {
void kn__Motion__dtor_base(void*) asm("kn__Motion__dtor_base");
// set_vtbl_347b88
void func_00106420(void*) asm("func_00106420");
extern u8 kn_motion_prototype0_vtable[] asm("kn_motion_prototype0_vtable");
// Motion prototype destructor.
/*TARGET 00128008*/
void kn__MotionPrototype0__dtor_delete(u8* p) asm("kn__MotionPrototype0__dtor_delete");
void kn__MotionPrototype0__dtor_delete(u8* p) {
    *(u8**)p = kn_motion_prototype0_vtable;
    kn__Motion__dtor_base(p);  // set_vtbl_347b88
    func_00106420(p);
}
}  // namespace n00128008

