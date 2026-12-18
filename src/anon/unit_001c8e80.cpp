/*
 * System overview: The file after mutex.cpp. Its vtable is at 0x351ed0 (gap methods 0x1c8f68 and
 *   0x1c8fc0 written here). No .rodata; the next file (vtable 0x351f08) starts at 0x1c91c8.
 * Classes: YS::ACTION_CARPETBLOW (2), YS::DARKNESS (2), YS::ACTION_LKDASH (1).
 * Functions: YS::ACTION_CARPETBLOW::jump, YS::ACTION_CARPETBLOW::jump_height, YS::DARKNESS::Set,
 *   id_in_201_204, is_field340_eq195, YS::DARKNESS::Init, sys_table_set_darkness,
 *   YS::ACTION_LKDASH::check_cancel, carpet_jump_check_land, func_001c8f68 and 1 more.
 * Uses: YS::OBJ, YS::ACTION_BLOW, YS::ACTION_CARPETJUMP, YS::MOTION, id_in_201_204,
 *   is_field340_eq195, bsearch.
 */
// Linked unit 0x1c8e80-0x1c91c8: the file after mutex.cpp. Its vtable is at 0x351ed0 (gap methods
// 0x1c8f68 and 0x1c8fc0 written here). No .rodata; the next file (vtable 0x351f08) starts at 0x1c91c8.

#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include <stddef.h>
#include "../yasui/libys/player_obj.h"  // YsObj, YsPlayerObj, YsPlayerCommand
#include "unit_001b6a50_structs.hpp"    // YsPos4

// ---- 001c8e80 from src/anon/tiny.cpp
namespace n001c8e80 {
void sys_table_set_darkness(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22sys_table_set_darknessjjjj");
extern u8 ys_darkness_table asm("ys_darkness_table");
void sys_table_set_darkness(u32 a0, u32 a1, u32 a2, u32 a3) {
    *(u32*)((u32)&ys_darkness_table) = (u32)a0;
}
}  // namespace n001c8e80

// ---- 001c8e90 from src/anon/tiny_auto80_queue.cpp
namespace n001c8e90 {
extern u8  D_0032fcc9 asm("D_0032fcc9");
void YS__DARKNESS__Set(...) asm("YS__DARKNESS__Set");
// Applies the darkness setting from the area data, if it has one.
void YS__DARKNESS__Init() asm("_Z18YS__DARKNESS__Initv");
void YS__DARKNESS__Init() {
    u8 t6 = D_0032fcc9;
    if (t6 == 0) {
        return;
    }
    YS__DARKNESS__Set((u32)t6);
}
}  // namespace n001c8e90

// ---- 001c8ec0 from src/anon/batch_wcx.cpp
namespace n001c8ec0 {
struct Bits { u32 a, b; u64 on; u64 off; };
// Darkness table (ys_darkness_table): 24-byte Bits entries follow at +8.
struct BitsTbl { u32 field_0; u32 count; };
typedef char check_BitsTbl_count[(offsetof(BitsTbl, count) == 4) ? 1 : -1];
extern u8* ys_darkness_table asm("ys_darkness_table");
extern u8 D_00321058[] asm("D_00321058");
Bits* bsearch(u32, u8*, u32, s32, u8*) asm("bsearch");
void func_0015ee90(s32) asm("func_0015ee90");
void func_0015ee10(s32) asm("func_0015ee10");
// Sets which darkness (light) groups are on or off from the darkness table entry.
void YS__DARKNESS__Set(u32 a0) asm("YS__DARKNESS__Set");
void YS__DARKNESS__Set(u32 a0)
{
    Bits* b = bsearch(a0, ys_darkness_table + 8, ((BitsTbl*)ys_darkness_table)->count, 24, D_00321058);
    for (s32 i = 0; i < 64; i++) {
        if ((u8)((b->on >> i) & 1)) func_0015ee90(i);
        else if ((u8)((b->off >> i) & 1)) func_0015ee10(i);
    }
}
}  // namespace n001c8ec0

// ---- 001c8f68 gap: vtable 0x351ed0 slot 0
namespace n001c8f68 {
s32 YS__OBJ__is_jump(u8*) asm("YS__OBJ__is_jump");
u8* YS__OBJ__get_pos(u8*) asm("YS__OBJ__get_pos");
void YS__ACTION_BLOW__start(void*, u8*) asm("YS__ACTION_BLOW__start");
// Starts a blow-back on an object that is not already jumping, remembering its height when it starts.
void func_001c8f68(void* self, u8* o) asm("func_001c8f68");
void func_001c8f68(void* self, u8* o) {
    if (YS__OBJ__is_jump(o) == 0) {
        ((YsObj*)o)->jump_start_y = ((YsPos4*)YS__OBJ__get_pos(o))->y;
    }
    YS__ACTION_BLOW__start(self, o);
}
}  // namespace n001c8f68

// ---- 001c8fc0 gap: vtable 0x351ed0 slot 5, calls slot 9 of the object with 10
namespace n001c8fc0 {
struct VObj;
typedef void (*VFn8fc0)(VObj*, u8*, s32);
struct VObj { VFn8fc0* vt; };
void func_001c8fc0(VObj* self, u8* o) asm("func_001c8fc0");
void func_001c8fc0(VObj* self, u8* o) {
    struct NoTail { ~NoTail() {} } n;
    self->vt[9](self, o, 10);
}
}  // namespace n001c8fc0

// ---- 001c8fe8 from src/anon/batch_w1774.cpp
namespace n001c8fe8 {
struct W1774Vec {
    f32 x, y, z, w;
    W1774Vec() {}
    W1774Vec& operator=(const W1774Vec& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct W1774Obj {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(void*);
};
W1774Vec func_0019fbe0r(void) asm("YS__ACTION_BLOW__calc_movement");
s32 YS__ACTION_CARPETJUMP__CheckLand(void*, W1774Vec*) asm("YS__ACTION_CARPETJUMP__CheckLand");
// Magic carpet jump: gets the move vector and, when its y is above 0 and CheckLand passes, calls
// the object's landing handler; returns the vector.
W1774Vec* carpet_jump_check_land(W1774Vec* r, W1774Obj* o, void* x) asm("carpet_jump_check_land");
W1774Vec* carpet_jump_check_land(W1774Vec* r, W1774Obj* o, void* x) {
    W1774Vec t;
    *r = func_0019fbe0r();
    if (r->y > 0.0f) {
        if (YS__ACTION_CARPETJUMP__CheckLand(x, r)) o->v5(x);
    }
    return r;
}
}  // namespace n001c8fe8

// ---- 001c9080 from src/anon/batch_w13.cpp
namespace n001c9080 {
struct Q128 { u32 w[4]; };
void YS__OBJ__prepare_jump(void*, void*) asm("YS__OBJ__prepare_jump");
void func_0016bd60(void*, s32) asm("func_0016bd60");
// Magic carpet blow-back: makes the object jump with the given speed and sets its jump state.
void YS__ACTION_CARPETBLOW__jump(void* a0, void* a1, Q128* a2) asm("YS__ACTION_CARPETBLOW__jump");
void YS__ACTION_CARPETBLOW__jump(void* a0, void* a1, Q128* a2) {
    Q128 t;
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(&t), "r"(a2) : "$8", "memory");
    YS__OBJ__prepare_jump(a1, &t);
    func_0016bd60(a1, 20);
}
}  // namespace n001c9080

// ---- 001c90c0 from src/anon/batch_w7.cpp
namespace n001c90c0 {
void YS__OBJ__prepare_jump_height(u32) asm("YS__OBJ__prepare_jump_height");
void func_0016bd60(u32, u32) asm("func_0016bd60");
void YS__ACTION_CARPETBLOW__jump_height(u32 a0, u32 a1) asm("YS__ACTION_CARPETBLOW__jump_height");
void YS__ACTION_CARPETBLOW__jump_height(u32 a0, u32 a1) {
    YS__OBJ__prepare_jump_height(a1);
    func_0016bd60(a1, 20);
}
}  // namespace n001c90c0

// ---- 001c90f0 from src/anon/tiny_more.cpp
namespace n001c90f0 {
u32 id_in_201_204(u32 a0,u32 a1,u32 a2,u32 a3) asm("_Z13id_in_201_204jjjj");
u32 id_in_201_204(u32 a0,u32 a1,u32 a2,u32 a3) { (void)a1; (void)a2; (void)a3; u32 v = (u32)((s32)(*(u32*)((u32)a1 + (340))) + (-201)); return (v < (u32)4); }
}  // namespace n001c90f0

// ---- 001c9100 from src/anon/tiny.cpp
namespace n001c9100 {
u32 is_field340_eq195(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z17is_field340_eq195jjjj");
u32 is_field340_eq195(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a2;
    (void)a3;
    return ((*(u32*)((u32)a1 + (340)) ^ 0x00c3u) == 0);
}
}  // namespace n001c9100

// ---- 001c9110 from src/anon/auto80_199_queue.cpp
namespace n001c9110 {
// Player vtable view: only slot 0x40 (called by LKDASH::check_cancel) is used.
struct Vt1c9110 { u32 slot[16]; u32 slot_40; };
typedef char check_Vt1c9110_slot_40[(offsetof(Vt1c9110, slot_40) == 0x40) ? 1 : -1];
// Checks whether the Lion King dash action may be cancelled (by magic or a command).
// Returns nonzero if so.
u32 YS__ACTION_LKDASH__check_cancel(u32 a0, u32 playerObjArg) asm("_Z31YS__ACTION_LKDASH__check_canceljj");
u32 YS__ACTION_LKDASH__check_cancel(u32 a0, u32 playerObjArg) {
    u32 playerObj = playerObjArg;
    u32 s17 = a0;

    if (id_in_201_204(s17, playerObj) == 0 && is_field340_eq195(s17, playerObj) == 0 && YS__MOTION__is_magic_exec(playerObj + 320) == 0) {                  
        return func_0016bd60(playerObj, 0);
    }

    if (is_field340_eq195(s17, playerObj) != 0) {
        YsPlayerCommand* t = (YsPlayerCommand*)((u32)((YsPlayerObj*)playerObj)->command);
        if ((t->req_flags & 4) == 0) {
            return func_0016bd60(playerObj, 0);
        }
    }

    Vt1c9110* vt = (Vt1c9110*)(*(u32*)playerObj);
    u32 fn_addr = vt->slot_40;
    Fn001c9110 fn = (Fn001c9110)fn_addr;
    u32 r = fn(playerObj);
    if (r != 0) {
        return r;
    }
    return func_0016bd60(playerObj, 0);
}
}  // namespace n001c9110

