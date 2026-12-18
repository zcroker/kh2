/*
 * System overview: trap objects and system objects (YS::trap_obj_*, YS::trap_sysobj_*).
 * What it does in the game: helpers for gimmick objects: attach to another object, move to a
 * point in space, reset position, set cannon parameters, use MP, blow away, capture a command,
 * enable/disable collision (occ), and appear, fade in/out and start motions for system objects.
 * Main functions: YS::trap_obj_attach, trap_obj_move_to_space/get_move_to_space_pos,
 * trap_obj_reset_pos, trap_obj_set_cannon_param, trap_obj_use_mp, trap_obj_act_* (action queue),
 * trap_obj_enable_occ/disable_occ, YS::trap_sysobj_appear/fadein/fadeout/motion_start.
 * Connections: YS::ACT, YS::OBJ, YS::BTLOBJ, YS::COMMAND_ELEM, YS::OBJENTRY::Appear.
 */
// YS script traps, first part of the file 0x170f58-0x175590 (object/actor traps of the VM trap
// table at 0x34dd00). The file is linked as two units: unit_00170f58.cpp (up to and including the
// gap trap 0x171e00, whose flags word is for the reload after the call) and unit_00171e58.cpp.
// Each function keeps the declarations of the source it was matched in (one namespace per
// function); functions marked "gap" were never written before and come from the trap table.
#include "../common/types.h"
#include "../yasui/libys/attack.hpp"
#include "../yasui/libys/battlereport.hpp"
#include "../yasui/libys/progress.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../kn/fvector.hpp"
#include "tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include <stdarg.h>
#include "tiny_auto80_solver_structs.hpp"
#include "unit_00170f58_obj.h"

// ---- 00170f58 gap
namespace g00170f58 {
u32 YS__OBJ__is_exist(s32) asm("YS__OBJ__is_exist");
// Script call: returns 1 if an object exists.
void func_00170f58(BD_VALUE* bd) asm("func_00170f58");
void func_00170f58(BD_VALUE* bd) {
    s32 r = 0;
    if (bd->i) r = YS__OBJ__is_exist(bd->i) != 0;
    bd->i = r;
}
}  // namespace g00170f58

// ---- 00170f98 from src/anon/batch_w62.cpp
namespace n00170f98 {
struct V4 { f32 x, y, z, w; };
extern s8 ys_trap_sysobj_appear_guard asm("ys_trap_sysobj_appear_guard");
extern V4 ys_trap_sysobj_appear_vec asm("ys_trap_sysobj_appear_vec");
void func_00175528(void) asm("func_00175528");
void func_002fd188(void (*)(void)) asm("func_002fd188");
u32 YS__OBJENTRY__Appear(u32, V4*, f32) asm("YS__OBJENTRY__Appear");
// Script call: makes a system object appear at the origin facing backward and stores it
// in the slot.
void YS__trap_sysobj_appear(u32* p) asm("YS__trap_sysobj_appear");
void YS__trap_sysobj_appear(u32* p) {
    if (ys_trap_sysobj_appear_guard == 0) {
        f32 z = 0.0f;
        ys_trap_sysobj_appear_vec.x = z;
        ys_trap_sysobj_appear_vec.y = z;
        ys_trap_sysobj_appear_vec.z = z;
        ys_trap_sysobj_appear_vec.w = 1.0f;
        ys_trap_sysobj_appear_guard = 1;
        func_002fd188(func_00175528);                     
    }
    *p = YS__OBJENTRY__Appear(*p, &ys_trap_sysobj_appear_vec, 3.14159274f);
}
}  // namespace n00170f98

// ---- 00171030 gap
namespace g00171030 {
f32 YS__OBJ__set_move_dir_towards(s32, s32, f32) asm("YS__OBJ__set_move_dir_towards");
void func_00171030(BD_VALUE* bd) asm("func_00171030");
void func_00171030(BD_VALUE* bd) { bd->f = YS__OBJ__set_move_dir_towards(bd[0].i, bd[1].i, bd[2].f); }
}  // namespace g00171030

// ---- 00171068 from src/ys/traps.cpp
namespace n00171068 {
extern s32 YS_OBJ_GetPlayer(void) asm("_ZN2YS3OBJ9GetPlayerEv");
void trap_sysobj_moveto(BD_VALUE* bd) asm("_ZN2YS18trap_sysobj_movetoEP8BD_VALUE");
void trap_sysobj_moveto(BD_VALUE* bd) { bd->i = YS_OBJ_GetPlayer(); }
}  // namespace n00171068

// ---- 00171090 from src/anon/tiny_jal_wrappers_flex.cpp
namespace n00171090 {
u32 YS__OBJ__is_exist(u32, u32, u32, u32) asm("_Z17YS__OBJ__is_existjjjj");
// Script call: replaces the object in slot 0 with 1 when its flags_588 bit 0x80 is set, else 0
// (the existence check result is not used).
u32 func_00171090(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_00171090jjjj");
u32 func_00171090(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r14 = 0u, r15 = 0u, r16 = 0u;
    r16 = r4;
    r4 = *(u32*)((u32)r4 + (s32)(0));
    r2 = YS__OBJ__is_exist(r4, r5, r6, r7);
    r14 = *(u32*)((u32)r16 + (s32)(0));
    r15 = U170(r14)->flags_588;
    r15 = (u32)(r15 & 0x0080u);
    r15 = ((u32)0u < (u32)r15);
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}
}  // namespace n00171090

// ---- 001710d0 from src/anon/tiny_jal_wrappers_flex.cpp
namespace n001710d0 {
u32 YS__OBJ__is_exist(u32, u32, u32, u32) asm("_Z17YS__OBJ__is_existjjjj");
// Trap call: writes whether the object has flag 0x1000000 set; returns whether it
// exists.
u32 func_001710d0(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_001710d0jjjj");
u32 func_001710d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r13 = 0u, r14 = 0u, r15 = 0u, r16 = 0u;
    r16 = r4;
    r4 = *(u32*)((u32)r4 + (s32)(0));
    r2 = YS__OBJ__is_exist(r4, r5, r6, r7);
    r14 = *(u32*)((u32)r16 + (s32)(0));
    r13 = (u32)(0x0100u << 16);
    r15 = U170(r14)->flags_588;
    r15 = (u32)(r15 & r13);
    r15 = ((u32)0u < (u32)r15);
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}
}  // namespace n001710d0

// ---- 00171110 from src/anon/tiny_jal_wrappers_flex.cpp
namespace n00171110 {
u32 YS__OBJ__is_exist(u32, u32, u32, u32) asm("_Z17YS__OBJ__is_existjjjj");
// Trap call: writes whether the object has flag 0x10000 set; returns whether it exists.
u32 func_00171110(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_00171110jjjj");
u32 func_00171110(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r13 = 0u, r14 = 0u, r15 = 0u, r16 = 0u;
    r16 = r4;
    r4 = *(u32*)((u32)r4 + (s32)(0));
    r2 = YS__OBJ__is_exist(r4, r5, r6, r7);
    r14 = *(u32*)((u32)r16 + (s32)(0));
    r13 = (u32)(0x0001u << 16);
    r15 = U170(r14)->flags_588;
    r15 = (u32)(r15 & r13);
    r15 = ((u32)0u < (u32)r15);
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}
}  // namespace n00171110

// ---- 00171150 from src/anon/batch_w6.cpp
namespace n00171150 {
void YS__MOTION__start_2(u32, u32, f32, f32) asm("YS__MOTION__start_2");
void YS__trap_sysobj_motion_start(u32* p) asm("YS__trap_sysobj_motion_start");
void YS__trap_sysobj_motion_start(u32* p) {
    YS__MOTION__start_2((u32)U170(p[0])->motion, p[1], *(f32*)&p[2], 0.0f);
}
}  // namespace n00171150

// ---- 00171180 gap
namespace g00171180 {
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");
void func_00171180(BD_VALUE* bd) asm("func_00171180");
void func_00171180(BD_VALUE* bd) { YS__MOTION__start_2(U170(bd[0].p)->motion, bd[1].i, bd[3].f, bd[2].f); }
void func_0017f540(u8*, s32, f32, f32) asm("func_0017f540");
void func_001711b0(BD_VALUE* bd) asm("func_001711b0");
void func_001711b0(BD_VALUE* bd) { func_0017f540(U170(bd[0].p)->motion, bd[1].i, bd[2].f, 0.0f); }
void func_0017f5e0(u8*, s32, s32, f32, f32) asm("func_0017f5e0");
void func_001711e0(BD_VALUE* bd) asm("func_001711e0");
void func_001711e0(BD_VALUE* bd) { func_0017f5e0(U170(bd[0].p)->motion, bd[1].i, 0, bd[2].f, 0.0f); }
}  // namespace g00171180

// ---- 00171210 from src/anon/tiny_jal_wrappers_flex.cpp
namespace n00171210 {
u32 YS__OBJ__is_exist(u32, u32, u32, u32) asm("_Z17YS__OBJ__is_existjjjj");
// Script call: replaces the object in slot 0 with 1 when its flags_160 bit 0x2 is set, else 0.
u32 func_00171210(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_00171210jjjj");
u32 func_00171210(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u, r17 = 0u;
    r17 = r4;
    r16 = *(u32*)((u32)r4 + (s32)(0));
    r4 = r16;
    r2 = YS__OBJ__is_exist(r4, r5, r6, r7);
    r15 = U170(r16)->flags_160;
    r15 = (u32)(r15 & 0x0002u);
    r15 = ((u32)0u < (u32)r15);
    *(u32*)((u32)r17 + (s32)(0)) = r15;
    return r2;
}
}  // namespace n00171210

// ---- 00171258 gap
namespace g00171258 {
void func_00171258(BD_VALUE* bd) asm("func_00171258");
void func_00171258(BD_VALUE* bd) { bd->i = U170(bd[0].p)->motion_id; }
}  // namespace g00171258

// ---- 00171268 from src/anon/batch_w210.cpp
// shared by the functions below (was copied into each namespace)
struct O171;
struct O171 { char p[0x7f8]; u32 fl; char q[0x30]; };

namespace n00171268 {
struct A171 { O171* o; f32 f; };
void YS__FADE__start(void* a, f32 b, f32 c, f32 d) asm("_Z15YS__FADE__startjfff");
// Script call: fades a system object out.
void YS__trap_sysobj_fadeout(A171* a) asm("YS__trap_sysobj_fadeout");
void YS__trap_sysobj_fadeout(A171* a) {
    O171* o = a->o;
    f32 f = a->f;
    if (!(o->fl & 0x10)) YS__FADE__start((char*)o + 2092, 1.0f, 0.0f, f);
}
}  // namespace n00171268

// ---- 001712b0 from src/anon/batch_w210.cpp
namespace n001712b0 {
struct A171 { O171* o; f32 f; };
void YS__FADE__start(void* a, f32 b, f32 c, f32 d) asm("_Z15YS__FADE__startjfff");
// Script call: fades a system object in.
void YS__trap_sysobj_fadein(A171* a) asm("YS__trap_sysobj_fadein");
void YS__trap_sysobj_fadein(A171* a) {
    O171* o = a->o;
    f32 f = a->f;
    if (!(o->fl & 0x10)) YS__FADE__start((char*)o + 2092, 0.0f, 1.0f, f);
}
}  // namespace n001712b0

// ---- 001712f8 from src/ys/traps.cpp
namespace n001712f8 {
u32 func_00186888(u32, u32, u32, u32) asm("func_00186888");
u32 trap_obj_blow(u32 a0, u32 a1, u32 a2, u32 a3) asm("_ZN2YS13trap_obj_blowEP8BD_VALUE");
u32 trap_obj_blow(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_00186888((u32)U170(*(u32*)(a0 + 0u))->ref_obj, *(u32*)(a0 + 4u), a2, a3);
}
}  // namespace n001712f8

// ---- 00171318 gap
namespace g00171318 {
// Script call: returns the difference between the linked objects of two script objects,
// or 0 if either is missing.
void func_00171318(BD_VALUE* bd) asm("func_00171318");
void func_00171318(BD_VALUE* bd) {
    u8* a = (u8*)bd[0].p;
    u8* b;
    if (!a || !(b = (u8*)bd[1].p)) {
        bd->i = 0;
        return;
    }
    bd->i = (s32)U170(a)->ref_obj - (s32)U170(b)->ref_obj;
}
}  // namespace g00171318

// ---- 00171348 from src/anon/batch_w7.cpp
namespace n00171348 {
struct VObj { void** vtbl; };
void trap_obj_hide_impl(u32* bd) asm("_ZN2YS13trap_obj_hideEP8BD_VALUE");
void trap_obj_hide_impl(u32* bd) {
    VObj* o = (VObj*)U170(*bd)->ref_obj;
    ((void (*)(VObj*))o->vtbl[17])(o);
}
}  // namespace n00171348

// ---- 00171378 from src/anon/batch_w8.cpp
namespace n00171378 {
typedef void (*VFn)(void*);
void trap_obj_show(void** p) asm("_ZN2YS13trap_obj_showEP8BD_VALUE");
void trap_obj_show(void** p) {
    void** o = ((void***)p[0])[1];
    ((VFn)(*(void***)o)[18])(o);
}
}  // namespace n00171378

// ---- 001713a8 from src/anon/tiny_jal_wrappers_flex.cpp
namespace n001713a8 {
extern "C" u32 func_0016bff0(u32, u32, u32, u32) asm("_ZN2YS3OBJ10get_serialEv");
// Script call adapter: runs an object query on the linked object and writes the answer
// back.
u32 func_001713a8(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_001713a8jjjj");
u32 func_001713a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r16 = r4;
    r15 = *(u32*)((u32)r4 + (s32)(0));
    r4 = (u32)U170(r15)->ref_obj;
    r2 = func_0016bff0(r4, r5, r6, r7);
    *(u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}
}  // namespace n001713a8

// ---- 001713d8 gap
namespace g001713d8 {
void func_001713d8(BD_VALUE* bd) asm("func_001713d8");
void func_001713d8(BD_VALUE* bd) { bd->i = U170(bd[0].p)->ref_obj->field_aa8; }
}  // namespace g001713d8

// ---- 001713f0 from src/anon/batch_w1.cpp
namespace n001713f0 {
void YS__BTLOBJ__set_hitback(void*, s32, f32) asm("YS__BTLOBJ__set_hitback");
// Script call: sets an object's hit-back.
void trap_obj_set_hitback(BD_VALUE* bd) asm("trap_obj_set_hitback");
void trap_obj_set_hitback(BD_VALUE* bd) {
    void* o = U170(bd[0].p)->ref_obj;
    s32 i = bd[1].i;
    YS__BTLOBJ__set_hitback(o, i, bd[2].f);
}
}  // namespace n001713f0

// ---- 00171418 from src/anon/batch_w28.cpp
namespace n00171418 {
struct Q16 { u32 w[4]; } __attribute__((aligned(16)));
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
Q16* YS__OBJ__get_pos(u32) asm("YS__OBJ__get_pos");
extern Q16 ys_trap_obj_result_vec asm("ys_trap_obj_result_vec");
// Script call: returns an object's position.
void trap_obj_get_pos(u8** p) asm("trap_obj_get_pos");
void trap_obj_get_pos(u8** p) {
    Q16* v = YS__OBJ__get_pos((u32)U170(*p)->ref_obj);                          
    if (v != &ys_trap_obj_result_vec) QCOPY(&ys_trap_obj_result_vec, v);
    *p = (u8*)&ys_trap_obj_result_vec;
}
}  // namespace n00171418

// ---- 00171460 from src/ys/traps.cpp
namespace n00171460 {
extern void YS_OBJ_set_pos(void*, s32) asm("_ZN2YS3OBJ7set_posERKN2kn7FVectorE");
void trap_obj_set_pos(BD_VALUE* bd) asm("_ZN2gb16trap_obj_set_posEP8BD_VALUE");
void trap_obj_set_pos(BD_VALUE* bd) {
    YS_OBJ_set_pos(U170(bd->i)->ref_obj, bd[1].i);
}
}  // namespace n00171460

// ---- 00171480 from src/anon/batch_w10.cpp
namespace n00171480 {
void YS__OBJ__reset_pos(void*, void*) asm("YS__OBJ__reset_pos");
// Script call: moves an object to a new position.
void YS__trap_obj_reset_pos(u8* p) asm("YS__trap_obj_reset_pos");
void YS__trap_obj_reset_pos(u8* p) {
    u32 tmp[4] __attribute__((aligned(16)));
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(tmp), "r"(*(void**)(p + 4)) : "$8", "memory");
    YS__OBJ__reset_pos(U170(*(u8**)p)->ref_obj, tmp);
}
}  // namespace n00171480

// ---- 001714b0 from src/ys/traps.cpp
namespace n001714b0 {
extern void YS_OBJ_set_pos_trans(void*, s32) asm("_ZN2YS3OBJ13set_pos_transERKN2kn7FVectorE");
void trap_obj_set_pos_trans(BD_VALUE* bd) asm("_ZN2YS22trap_obj_set_pos_transEP8BD_VALUE");
void trap_obj_set_pos_trans(BD_VALUE* bd) {
    YS_OBJ_set_pos_trans(U170(bd->i)->ref_obj, bd[1].i);
}
}  // namespace n001714b0

// ---- 001714d0 from src/anon/tiny_jal_wrappers_flex.cpp
namespace n001714d0 {
extern "C" u32 YS_OBJ_is_attach(u32, u32, u32, u32) asm("_ZN2YS3OBJ9is_attachEv");
// Script call adapter: asks whether the linked object is attached to another object and
// writes the answer back.
u32 func_001714d0(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_001714d0jjjj");
u32 func_001714d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r16 = r4;
    r15 = *(u32*)((u32)r4 + (s32)(0));
    r4 = (u32)U170(r15)->ref_obj;
    r2 = YS_OBJ_is_attach(r4, r5, r6, r7);
    *(u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}
}  // namespace n001714d0

// ---- 00171500 gap
namespace g00171500 {
void func_00171500(BD_VALUE* bd) asm("func_00171500");
void func_00171500(BD_VALUE* bd) { bd->p = U170(bd[0].p)->ref_obj->lockon + 4; }
}  // namespace g00171500

// ---- 00171518 from src/anon/batch_w27.cpp
namespace n00171518 {
void YS__OBJ__get_dir(void*, u32) asm("YS__OBJ__get_dir");
extern u32 ys_trap_obj_result_vec[4] asm("ys_trap_obj_result_vec");
// Script call: gets the facing direction of the object, copies it to a shared vector and
// returns a pointer to it.
void trap_obj_get_dir(u32** p) asm("trap_obj_get_dir");
void trap_obj_get_dir(u32** p) {
    u32 t[4] __attribute__((aligned(16)));
    YS__OBJ__get_dir(t, (*p)[1]);
    u32* d = ys_trap_obj_result_vec;
    if (d != t) {
        asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(t) : "$8", "memory");
    }
    *p = d;
}
}  // namespace n00171518

// ---- 00171568 gap
namespace g00171568 {
void func_00171568(BD_VALUE* bd) asm("func_00171568");
void func_00171568(BD_VALUE* bd) { U170(bd[0].p)->ref_obj->flags_abc |= 1 << bd[1].i; }
void func_00171590(BD_VALUE* bd) asm("func_00171590");
void func_00171590(BD_VALUE* bd) { U170(bd[0].p)->ref_obj->flags_abc &= ~(1 << bd[1].i); }
void func_001715b8(BD_VALUE* bd) asm("func_001715b8");
void func_001715b8(BD_VALUE* bd) { U170(bd[0].p)->ref_obj->flags_abc &= ~(1 << bd[1].i); }
}  // namespace g00171568

// ---- 001715e0 from src/anon/tiny_jal_wrappers_flex.cpp
namespace n001715e0 {
extern "C" u32 YS_OBJ_get_part_num(u32, u32, u32, u32) asm("_ZN2YS3OBJ12get_part_numEv");
// Script call adapter: reads the number of parts of the linked object and writes it
// back.
u32 func_001715e0(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_001715e0jjjj");
u32 func_001715e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r16 = r4;
    r15 = *(u32*)((u32)r4 + (s32)(0));
    r4 = (u32)U170(r15)->ref_obj;
    r2 = YS_OBJ_get_part_num(r4, r5, r6, r7);
    *(u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}
}  // namespace n001715e0

// ---- 00171610 from src/anon/tiny_jal_wrappers_flex.cpp
namespace n00171610 {
extern "C" u32 YS_OBJ_get_entry_id(u32, u32, u32, u32) asm("_ZN2YS3OBJ12get_entry_idEv");
// Script call adapter: reads the entry id of the linked object and writes it back.
u32 func_00171610(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_00171610jjjj");
u32 func_00171610(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r16 = r4;
    r15 = *(u32*)((u32)r4 + (s32)(0));
    r4 = (u32)U170(r15)->ref_obj;
    r2 = YS_OBJ_get_entry_id(r4, r5, r6, r7);
    *(u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}
}  // namespace n00171610

// ---- 00171640 from src/anon/batch_w25.cpp
namespace n00171640 {
extern u8 ys_trap_obj_result_vec asm("ys_trap_obj_result_vec");
void YS__OBJ__get_move_to_space_pos(u32, void*, s32, float) asm("YS__OBJ__get_move_to_space_pos");
void YS__trap_obj_get_move_to_space_pos(u32* p) asm("YS__trap_obj_get_move_to_space_pos");
void YS__trap_obj_get_move_to_space_pos(u32* p) {
    YS__OBJ__get_move_to_space_pos((u32)U170(p[0])->ref_obj, &ys_trap_obj_result_vec, p[2] != 0, *(float*)&p[1]);
    p[0] = (u32)&ys_trap_obj_result_vec;
}
}  // namespace n00171640

// ---- 00171690 from src/anon/batch_w9.cpp
namespace n00171690 {
void func_00185278(u32, f32, u32) asm("func_00185278");
struct Args171690 { u32* obj; f32 f; u32 flag; };
void YS__trap_obj_move_to_space(Args171690* p) asm("YS__trap_obj_move_to_space");
void YS__trap_obj_move_to_space(Args171690* p) {
    u32 x = p->obj[1];
    func_00185278(x, p->f, p->flag != 0);
}
}  // namespace n00171690

// ---- 001716c0 gap
namespace g001716c0 {
u32 YS__COMMAND_ELEM__Get(s32) asm("YS__COMMAND_ELEM__Get");
void func_00190128(void*) asm("func_00190128");
void func_00190878(void*, u32, u32) asm("func_00190878");
s32 YS__COMMAND_ELEM__can_decide(u32, u32, void*) asm("YS__COMMAND_ELEM__can_decide");
// Script built-in: returns whether a command element can be chosen for an object and
// target.
void func_001716c0(BD_VALUE* bd) asm("func_001716c0");
void func_001716c0(BD_VALUE* bd) {
    u8 t[32];
    u32 o = (u32)U170(bd[0].p)->ref_obj;
    u32 r = YS__COMMAND_ELEM__Get(bd[1].i);
    u32 x = (u32)U170(bd[2].p)->ref_obj;
    func_00190128(t);
    func_00190878(t, x, 0);
    bd->i = YS__COMMAND_ELEM__can_decide(r, o, t);
}
}  // namespace g001716c0

// ---- 00171740 from src/anon/auto80_199_queue.cpp
namespace n00171740 {
// If the referenced object has flag 2, replaces `*a0` with the object returned by its
// vtable slot 24; otherwise sets it to 0.
void func_00171740(u32* a0) asm("_Z13func_00171740Pj");
void func_00171740(u32* a0) {
    u32* s0 = a0;
    u32 t6 = *(u32*)a0;
    t6 = (u32)U170(t6)->ref_obj;

    u32 t7 = U170(t6)->flags_588;
    if ((t7 & 2) != 0) {
        t6 = (u32)U170(t6)->ref_obj;
        t7 = (u32)U170(t6)->vtbl;
        u32 fn = (u32)((void**)t7)[24];
        u32 v0 = ((u32(*)(u32))fn)(t6);
        *s0 = v0;
    } else {
        *(u32*)a0 = 0;
    }
}
}  // namespace n00171740

// ---- 00171798 gap
namespace g00171798 {
void func_00171798(BD_VALUE* bd) asm("func_00171798");
void func_00171798(BD_VALUE* bd) { U170(bd[0].p)->ref_obj->field_3b0 = bd[1].i; }
}  // namespace g00171798

// ---- 001717b0 from src/anon/tiny_jal_wrappers_flex.cpp
namespace n001717b0 {
u32 YS__OBJ__is_pirate_shade(u32, u32, u32, u32) asm("_Z24YS__OBJ__is_pirate_shadejjjj");
// Script call adapter: asks whether the linked object is a pirate shade and writes the
// answer back.
u32 func_001717b0(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_001717b0jjjj");
u32 func_001717b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r16 = r4;
    r15 = *(u32*)((u32)r4 + (s32)(0));
    r4 = (u32)U170(r15)->ref_obj;
    r2 = YS__OBJ__is_pirate_shade(r4, r5, r6, r7);
    *(u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}
}  // namespace n001717b0

// ---- 001717e0 from src/anon/tiny_jal_wrappers_flex.cpp
namespace n001717e0 {
extern "C" u32 YS_OBJ_can_capture_control(u32, u32, u32, u32) asm("_ZN2YS3OBJ19can_capture_controlEv");
// Script call adapter: asks whether the linked object can be taken over (captured) and
// writes the answer back.
u32 func_001717e0(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_001717e0jjjj");
u32 func_001717e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r16 = r4;
    r15 = *(u32*)((u32)r4 + (s32)(0));
    r4 = (u32)U170(r15)->ref_obj;
    r2 = YS_OBJ_can_capture_control(r4, r5, r6, r7);
    *(u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}
}  // namespace n001717e0

// ---- 00171810 from src/anon/batch_w20.cpp
namespace n00171810 {
void trap_obj_voice(u32* v) asm("_ZN2YS14trap_obj_voiceEP8BD_VALUE");
void trap_obj_voice(u32* v) {
    u8* o = (u8*)U170(v[0])->ref_obj;
    ((void (*)(u8*, u32, u32))U170(o)->vtbl[21])(o, v[1], v[2]);
}
}  // namespace n00171810

// ---- 00171848 from src/anon/batch_w26.cpp
namespace n00171848 {
inline void* operator new(unsigned int, void* p) { return p; }
void YS__OBJ__is_exist(void*) asm("_Z17YS__OBJ__is_existjjjj");
void party_use_mp(void*) asm("_ZN2YS5PARTY6use_mpEv");
// Script call: uses MP for a party member.
void YS__trap_obj_use_mp(void** p) asm("YS__trap_obj_use_mp");
void YS__trap_obj_use_mp(void** p) {
    if (*p) YS__OBJ__is_exist(((void**)*p)[1]);
    u8* o = (u8*)((void**)*p)[1];
    if (U170(o)->flags_588 & 4) party_use_mp(o);
}
}  // namespace n00171848

// ---- 00171898 from src/anon/tiny_jal_wrappers_flex.cpp
namespace n00171898 {
extern "C" u32 YS_STDOBJ_show_picture(u32, u32, u32, u32) asm("_ZN2YS6STDOBJ12show_pictureEi");
// Script call adapter: shows a picture on the linked standard object and writes the
// answer back into the argument block.
u32 func_00171898(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_00171898jjjj");
u32 func_00171898(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r16 = r4;
    r15 = *(u32*)((u32)r4 + (s32)(0));
    r5 = *(u32*)((u32)r4 + (s32)(4));
    r4 = (u32)U170(r15)->ref_obj;
    r2 = YS_STDOBJ_show_picture(r4, r5, r6, r7);
    *(u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}
}  // namespace n00171898

// ---- 001718d0 from src/ys/traps.cpp
namespace n001718d0 {
extern void YS_SORA_set_skateboard_mode(void*, s32) asm("_ZN2YS4SORA19set_skateboard_modeEi");
void trap_obj_set_skateboard_mode(BD_VALUE* bd) asm("_ZN2YS28trap_obj_set_skateboard_modeEP8BD_VALUE");
void trap_obj_set_skateboard_mode(BD_VALUE* bd) {
    YS_SORA_set_skateboard_mode(U170(bd->i)->ref_obj, bd[1].i);
}
}  // namespace n001718d0

// ---- 001718f0 from src/ys/traps.cpp
namespace n001718f0 {
extern void YS_STDOBJ_set_special_command(void*, s32) asm("_ZN2YS6STDOBJ19set_special_commandEi");
void trap_obj_capture_command(BD_VALUE* bd) asm("_ZN2YS24trap_obj_capture_commandEP8BD_VALUE");
void trap_obj_capture_command(BD_VALUE* bd) {
    YS_STDOBJ_set_special_command(U170(bd->i)->ref_obj, bd[1].i);
}
}  // namespace n001718f0

// ---- 00171910 from src/anon/batch_w2.cpp
namespace n00171910 {
struct ObjRef { u32 pad0; void* obj; };
struct BdObjFloat { ObjRef* ref; f32 value; };
void func_0016aeb8(void* obj, f32 v) asm("func_0016aeb8");
void trap_obj_set_rot(BdObjFloat* a) asm("trap_obj_set_rot");
void trap_obj_set_rot(BdObjFloat* a) {
    func_0016aeb8(a->ref->obj, a->value);                     
}
}  // namespace n00171910

// ---- 00171930 from src/anon/batch_w18.cpp
namespace n00171930 {
struct Vec4 { f32 x, y, z, w; } __attribute__((aligned(16)));
void YS__OBJ__set_wish_dir(void*, Vec4*) asm("YS__OBJ__set_wish_dir");
// Script call: sets the direction an object wants to face.
void trap_obj_set_wish_dir(u8** p) asm("trap_obj_set_wish_dir");
void trap_obj_set_wish_dir(u8** p) {
    Vec4 v;
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(&v), "r"(p[1]) : "$8", "memory");
    YS__OBJ__set_wish_dir(U170(p[0])->ref_obj, &v);                                
}
}  // namespace n00171930

// ---- 00171960 gap
namespace g00171960 {
void func_00171960(BD_VALUE* bd) asm("func_00171960");
void func_00171960(BD_VALUE* bd) { bd->f = U170(bd[0].p)->ref_obj->entry->weight; }
}  // namespace g00171960

// ---- 00171978 from src/ys/traps.cpp
namespace n00171978 {
u32 YS__STDOBJ__call_se(u32, u32) asm("YS__STDOBJ__call_se");
u32 trap_obj_get_weight(u32 a0, u32 a1, u32 a2, u32 a3) asm("_ZN2YS19trap_obj_get_weightEP8BD_VALUE");
u32 trap_obj_get_weight(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS__STDOBJ__call_se((u32)U170(*(u32*)(a0 + 0u))->ref_obj, *(u32*)(a0 + 4u));                      
}
}  // namespace n00171978

// ---- 00171998 from src/anon/auto80_199_queue.cpp
namespace n00171998 {
// Script trap: attaches object arg 0 to object arg 1 at point arg 2, using arg 3's
// object as the reference target.
void func_00171998(u32 bdValue) asm("_Z13func_00171998j");
void func_00171998(u32 bdValue) {
    u8 local[32];
    BD_VALUE* s0 = (BD_VALUE*)bdValue;

    u32 t7a = ((BD_VALUE*)bdValue)[3].u;
    u32 s1 = (u32)U170(t7a)->ref_obj;

    func_00190128(local);
    func_00190878(local, s1, 0);

    u32 t6 = s0[1].u;
    u32 t7 = s0[0].u;
    u32 a2 = s0[2].u;
    u32 a1 = (u32)U170(t6)->ref_obj;
    u32 a0v = (u32)U170(t7)->ref_obj;

    func_0016bae8(a0v, a1, a2, local);
}
}  // namespace n00171998

// ---- 00171a00 gap
namespace g00171a00 {
// Script call: stores two vectors on the attached object.
void func_00171a00(BD_VALUE* bd) asm("func_00171a00");
void func_00171a00(BD_VALUE* bd) {
    u8* o = (u8*)U170(bd[0].p)->ref_obj;
    kn::FVector* a = (kn::FVector*)bd[1].p;
    kn::FVector* b = (kn::FVector*)bd[2].p;
    *(kn::FVector*)&U170(o)->field_b70 = *a;
    *(kn::FVector*)&U170(o)->field_b80 = *b;
}
}  // namespace g00171a00

// ---- 00171a40 from src/anon/batch_w6.cpp
namespace n00171a40 {
void YS__NMPLAYER__set_param(u32, f32, f32, f32, f32) asm("YS__NMPLAYER__set_param");
struct S1a40 { u32* obj; f32 a, b, c, d; };
void YS__trap_obj_set_cannon_param(S1a40* p) asm("YS__trap_obj_set_cannon_param");
void YS__trap_obj_set_cannon_param(S1a40* p) {
    YS__NMPLAYER__set_param(p->obj[1], p->a, p->b, p->c, p->d);
}
}  // namespace n00171a40

// ---- 00171a70 from src/anon/batch_w29.cpp
namespace n00171a70 {
u32* party_get_ability(u32 p) asm("_ZN2YS5PARTY11get_abilityEv");
// Script call: returns whether an object has an ability.
void trap_obj_has_ability(u32* v) asm("trap_obj_has_ability");
void trap_obj_has_ability(u32* v) {
    u32* bits = party_get_ability((u32)U170(v[0])->ref_obj);
    u32 n = v[1];
    v[0] = (bits[n >> 5] & (1 << (n & 31))) != 0;
}
}  // namespace n00171a70

// ---- 00171ac8 from src/anon/auto80_199_queue.cpp
namespace n00171ac8 {
u32 YS__OBJ__get_target_pos(u32 a0, u32 a1) asm("_Z23YS__OBJ__get_target_posjj");
// Trap call: tests the line between two objects' target positions against the map and
// writes the result.
void func_00171ac8(u32* a0) asm("_Z13func_00171ac8Pj");
void func_00171ac8(u32* a0) {
    u8 local[32];
    u8* s1 = local + 16;
    u32* s0 = a0;

    u32 t7 = a0[1];
    YS__OBJ__get_target_pos(local, (u32)U170(t7)->ref_obj);

    t7 = s0[0];
    YS__OBJ__get_target_pos(s1, (u32)U170(t7)->ref_obj);

    *s0 = func_001a75d8((u32)s1, (u32)local, 4);
}
}  // namespace n00171ac8

// ---- 00171b28 from src/ys/traps.cpp
namespace n00171b28 {
extern void YS_STDOBJ_hook_command_image(void*) asm("_ZN2YS6STDOBJ18hook_command_imageEv");
void trap_obj_hook_command_image(BD_VALUE* bd) asm("_ZN2YS27trap_obj_hook_command_imageEP8BD_VALUE");
void trap_obj_hook_command_image(BD_VALUE* bd) {
    YS_STDOBJ_hook_command_image(U170(bd->i)->ref_obj);
}
}  // namespace n00171b28

// ---- 00171b48 gap
namespace g00171b48 {
void YS__STDOBJ__reset_command_image(u8*) asm("YS__STDOBJ__reset_command_image");
void func_00171b48(BD_VALUE* bd) asm("func_00171b48");
void func_00171b48(BD_VALUE* bd) { YS__STDOBJ__reset_command_image((u8*)U170(bd[0].p)->ref_obj); }
void func_00171b68(BD_VALUE* bd) asm("func_00171b68");
void func_00171b68(BD_VALUE* bd) { bd->i = U170(bd[0].p)->ref_obj->field_810 != 0; }
}  // namespace g00171b48

// ---- 00171b80 from src/ys/traps.cpp
namespace n00171b80 {
extern void YS_OCC_disable(void*) asm("_ZN2YS6OBJOCC11disable_allEv");
void trap_obj_disable_occ(BD_VALUE* bd) asm("_ZN2YS20trap_obj_disable_occEP8BD_VALUE");
void trap_obj_disable_occ(BD_VALUE* bd) {
    YS_OCC_disable(U170(bd->i)->ref_obj->occ_w);
}
}  // namespace n00171b80

// ---- 00171ba0 from src/ys/traps.cpp
namespace n00171ba0 {
extern void YS_OCC_enable(void*) asm("_ZN2YS6OBJOCC10enable_allEv");
void trap_obj_enable_occ(BD_VALUE* bd) asm("_ZN2YS19trap_obj_enable_occEP8BD_VALUE");
void trap_obj_enable_occ(BD_VALUE* bd) {
    YS_OCC_enable(U170(bd->i)->ref_obj->occ_w);
}
}  // namespace n00171ba0

// ---- 00171bc0 from src/ys/traps.cpp
namespace n00171bc0 {
extern void YS_OCC_disable_bone(void*, s32) asm("_ZN2YS6OBJOCC7disableEi");
void trap_obj_disable_occ_bone(BD_VALUE* bd) asm("_ZN2YS25trap_obj_disable_occ_boneEP8BD_VALUE");
void trap_obj_disable_occ_bone(BD_VALUE* bd) {
    YS_OCC_disable_bone(U170(bd->i)->ref_obj->occ_w, bd[1].i);
}
}  // namespace n00171bc0

// ---- 00171be8 gap
namespace g00171be8 {
void func_001b32c8(u8*, s32) asm("func_001b32c8");
void func_00171be8(BD_VALUE* bd) asm("func_00171be8");
void func_00171be8(BD_VALUE* bd) { func_001b32c8((u8*)U170(bd[0].p)->ref_obj->occ_w, bd[1].i); }
struct W4 {
    u32 a, b, c, d;
    void clr() { a = 0; b = 0; c = 0; d = 0; }
};
void func_00171c10(BD_VALUE* bd) asm("func_00171c10");
void func_00171c10(BD_VALUE* bd) { ((W4*)U170(bd[0].p)->ref_obj->occ_w)->clr(); }
}  // namespace g00171be8

// ---- 00171c30 from src/ys/traps.cpp
namespace n00171c30 {
extern void YS_OBJ_ControlOff(s32) asm("_ZN2YS3OBJ10ControlOffEi");
void func_obj_control_off(BD_VALUE* bd) asm("_ZN2YS20func_obj_control_offEP8BD_VALUE");
void func_obj_control_off(BD_VALUE* bd) { YS_OBJ_ControlOff(bd->i); }
}  // namespace n00171c30

// ---- 00171c48 from src/ys/traps.cpp
namespace n00171c48 {
extern void YS_OBJ_ControlOn(s32) asm("_ZN2YS3OBJ9ControlOnEi");
void func_obj_control_on(BD_VALUE* bd) asm("_ZN2YS19func_obj_control_onEP8BD_VALUE");
void func_obj_control_on(BD_VALUE* bd) { YS_OBJ_ControlOn(bd->i); }
}  // namespace n00171c48

// ---- 00171c60 from src/anon/batch_w2366.cpp
namespace n00171c60 {
struct In171 { u32 x0; u32 x4; };
struct R171 { u32 x0, x4, x8, xc, x10, x14; };
struct A171 { In171* p0; In171* p4; u32 p8; u32 pc; u32 p10; u32 p14; };
extern u32 D_0034d8a0 asm("D_0034d8a0");
R171* u_tail4(u32, u32, u32, u32) asm("_Z15YS__OBJ__attachjjjj");
// Trap call: attaches one object to another, with an optional callback.
void YS__trap_obj_attach(A171* a) asm("YS__trap_obj_attach");
void YS__trap_obj_attach(A171* a) {
    u32 y = a->p4->x4;
    u32 x = a->p0->x4;
    R171* r = u_tail4(x, y, a->p8, a->pc);
    u32 t = a->p10;
    if (t) {
        u32 d = D_0034d8a0;
        u32 q = a->p14;
        r->xc = d;
        r->x10 = t;
        r->x14 = q;
    }
}
}  // namespace n00171c60

// ---- 00171cc0 from src/ys/traps.cpp
namespace n00171cc0 {
extern void YS_OBJ_detach(void*) asm("_ZN2YS3OBJ6detachEv");
void trap_obj_detach(BD_VALUE* bd) asm("_ZN2YS15trap_obj_detachEP8BD_VALUE");
void trap_obj_detach(BD_VALUE* bd) { YS_OBJ_detach(U170(bd->i)->ref_obj); }
}  // namespace n00171cc0

// ---- 00171ce0 gap
namespace g00171ce0 {
void func_00171ce0(BD_VALUE* bd) asm("func_00171ce0");
void func_00171ce0(BD_VALUE* bd) {}
void func_00171ce8(BD_VALUE* bd) asm("func_00171ce8");
void func_00171ce8(BD_VALUE* bd) {
    u8* a = (u8*)bd[0].p;
    s32 v = bd[1].i;
    YsAct* q = &U170(a)->ref_obj->act;
    q->owner = a;
    q->table = v;
}
}  // namespace g00171ce0

// ---- 00171d08 from src/ys/traps.cpp
namespace n00171d08 {
extern void YS_ACT_clear(void*) asm("_ZN2YS3ACT5clearEv");
void trap_obj_act_clear(BD_VALUE* bd) asm("_ZN2YS18trap_obj_act_clearEP8BD_VALUE");
void trap_obj_act_clear(BD_VALUE* bd) {
    YS_ACT_clear(&U170(bd->i)->ref_obj->act);
}
}  // namespace n00171d08

// ---- 00171d28 from src/ys/traps.cpp
namespace n00171d28 {
u32 func_001880b0(u32, u32, u32, u32) asm("func_001880b0");
u32 trap_obj_act_push(u32 a0, u32 a1, u32 a2, u32 a3) asm("_ZN2YS17trap_obj_act_pushEP8BD_VALUE");
u32 trap_obj_act_push(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_001880b0((u32)&U170(*(u32*)(a0 + 0u))->ref_obj->act, *(u32*)(a0 + 4u), a2, a3);
}
}  // namespace n00171d28

// ---- 00171d50 gap
namespace g00171d50 {
void YS__ACT__push(u8*, s32) asm("YS__ACT__push");
void func_00171d50(BD_VALUE* bd) asm("func_00171d50");
void func_00171d50(BD_VALUE* bd) { YS__ACT__push((u8*)&U170(bd[0].p)->ref_obj->act, bd[1].i); }
void YS__ACT__queue_push_front(u8*, s32) asm("YS__ACT__queue_push_front");
void func_00171d78(BD_VALUE* bd) asm("func_00171d78");
void func_00171d78(BD_VALUE* bd) { YS__ACT__queue_push_front((u8*)&U170(bd[0].p)->ref_obj->act, bd[1].i); }
void func_00171da0(BD_VALUE* bd) asm("func_00171da0");
void func_00171da0(BD_VALUE* bd) {
    YsAct* q = &U170(bd[0].p)->ref_obj->act;
    bd->i = q->wr != q->rd || q->desc;
}
}  // namespace g00171d50

// ---- 00171dd8 from src/ys/traps.cpp
namespace n00171dd8 {
u32 func_00188170(u32, u32, u32, u32) asm("func_00188170");
u32 trap_obj_act_start_pri(u32 a0, u32 a1, u32 a2, u32 a3) asm("_ZN2YS22trap_obj_act_start_priEP8BD_VALUE");
u32 trap_obj_act_start_pri(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_00188170((u32)&U170(*(u32*)(a0 + 0u))->ref_obj->act, *(u32*)(a0 + 4u), a2, a3);
}
}  // namespace n00171dd8

// ---- 00171e00 gap
namespace g00171e00 {
struct O171 { char p[0x7f8]; volatile u32 fl; char q[0x30]; };
void YS__FADE__start(void* a, f32 b, f32 c, f32 d) asm("_Z15YS__FADE__startjfff");
// Script call: fades a gimmick object out right away (once).
void func_00171e00(BD_VALUE* bd) asm("func_00171e00");
void func_00171e00(BD_VALUE* bd) {
    O171* o = (O171*)U170(bd[0].p)->ref_obj;
    if (!(o->fl & 0x10)) YS__FADE__start((char*)o + 2092, 1.0f, 0.0f, 0.0f);
    o->fl |= 0x10;
}
}  // namespace g00171e00
