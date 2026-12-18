/*
 * System overview: the ledge hang action, save points, unit scripts and event flags
 *   (YS::ACTION_HANG, YS::SAVEPOINT, YS::UNITSCRIPT, YS::EVENT).
 * What it does in the game: the hang action holds Sora on a ledge until the timer runs out; the
 *   save point object plays its motion and effect and refills the party's HP and MP (or Drive gauge)
 *   when touched; unit scripts are up to 8 script VMs that run alongside the area and get damage and
 *   signal events.
 * Main functions: YS__ACTION_HANG__control; the SAVEPOINT constructors and recover;
 *   YS__UNITSCRIPT__ExecTask/Start/Stop/Finalizer/DamageCallback, unitscript_signal_callback;
 *   YS__EVENT__Init.
 * Globals: ys_savepoint_vtable, area_current, save_data, ys_status_flags, the unit script slots.
 * Connections: the script VM (unit_0016c770.cpp) and the player and party objects.
 */
// Linked unit 0x195d00-0x196bf0 (YS object helpers). Gap functions written: 0x195dc8, 0x195fb8,
// 0x196210. .rodata 0x36d048-0x36d078.
// The unwritten gap function 0x196bf0 (record init, store order not reproduced) stays outside.
// Flags: -G0 -fno-strict-aliasing.
#include "../common/types.h"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/menu_sound.hpp"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "auto80_199_queue_decls.hpp"
#include "./unit_00195d00_structs.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"

// ---- 00195d00 from src/anon/batch_w86.cpp
namespace n00195d00 {
struct Obj;
struct Obj;
struct Obj;
struct Ent { u8 p0[20]; f32 f20; u8 p24[296]; u8 sub320[2548]; u16 f2868; };
struct Obj;
typedef void (*OFn)(Obj*, Ent*, s32);
struct Obj { OFn* vt; };
void YS__MOTION__start_2(void*, s32, f32, f32) asm("YS__MOTION__start_2");
void func_0017f5e0(void*, s32, f32, f32, void (*)(void)) asm("func_0017f5e0");
void func_00195c80(void) asm("func_00195c80");
s32 dk__Octree__isExistPolygon(u16) asm("dk__Octree__isExistPolygon");
// Hang (ledge grab) action: lets go and falls when the hang timer runs out, otherwise
// keeps checking the ledge.
void YS__ACTION_HANG__control(Obj* o, Ent* e) asm("YS__ACTION_HANG__control");
void YS__ACTION_HANG__control(Obj* o, Ent* e)
{
    if (e->f20 < 0.0f) {
        YS__MOTION__start_2(e->sub320, 8, 0.0f, 0.0f);
        func_0017f5e0(e->sub320, 4, 0.0f, 0.0f, func_00195c80);
        ((void (*)(Obj*, Ent*))o->vt[1])(o, e);
    } else {
        if (dk__Octree__isExistPolygon(e->f2868)) return;
        o->vt[8](o, e, 0);
    }
}
}  // namespace n00195d00

// ---- 00195dc8 gap
namespace n00195dc8 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct VObj { void (**vt)(VObj*, u8*, V4*); };
void YS__MOTION__start_2(u8*, u32, f32, f32) asm("YS__MOTION__start_2");
// Save point: calls its controller's vtable slot 2 with the object, then starts motion 4.
void func_00195dc8(u8*, u8* o) asm("func_00195dc8");
void func_00195dc8(u8*, u8* o) {
    V4 v;
    asm("vsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(&v) : "memory");
    VObj* m = (VObj*)((YsSavePoint*)o)->ctl;
    m->vt[2](m, o, &v);
    YS__MOTION__start_2(((YsSavePoint*)o)->motion, 4, 16.0f, 0.0f);
}
}  // namespace n00195dc8

// ---- 00195e20 data: .rodata 0x36d04c-0x36d078 (a zero word, then the file-name strings that the
// .data table at 0x350330 points to). aligned(4) keeps the section 4-byte aligned (gcc gives char
// arrays .align 3 by default, and gas would pad the section to 0x36d0b0, into the next unit at 0x36d0ac).
extern "C" const s32 D_0036d04c = 0;
extern "C" const char str_00common_bdx[16] __attribute__((aligned(4))) = "00common.bdx";
extern "C" const char str_00worldpoint_bin[24] __attribute__((aligned(4))) = "00worldpoint.bin";

// ---- 00195e28 from src/anon/batch_wcx.cpp
namespace n00195e28 {
extern u8 ys_savepoint_vtable[] asm("ys_savepoint_vtable");
extern u8 area_current[] asm("area_current");
void YS__STDOBJ__STDOBJ_base(u8*, u32, s32, u32) asm("YS__STDOBJ__STDOBJ_base");
u32 YS__OBJ__start_pax(u8*, s32, s32, s32, s32) asm("YS__OBJ__start_pax");
s32 func_0016a020(u8*) asm("func_0016a020");
s32 YS__WORLDPOINT__AreaToNum(u8, u8) asm("YS__WORLDPOINT__AreaToNum");
void worldpoint_set_flag(s32) asm("worldpoint_set_flag");
// Save point constructor: base object setup, save point vtable and flags, starts its
// effect and marks the world point for its area as found.
void YS__SAVEPOINT__ctor_base(u8* p, u32 a, u32 b) asm("YS__SAVEPOINT__ctor_base");
void YS__SAVEPOINT__ctor_base(u8* p, u32 a, u32 b)
{
    YS__STDOBJ__STDOBJ_base(p, a, 7, b);
    ((YsSavePoint*)p)->pax_9f8 = 0;
    ((YsSavePoint*)p)->vtbl = ys_savepoint_vtable;
    ((YsSavePoint*)p)->field_9fd = 1;
    ((YsSavePoint*)p)->flags_588 |= 0x1000;
    ((YsSavePoint*)p)->effect_request = 0;
    ((YsSavePoint*)p)->pax_9f4 = YS__OBJ__start_pax(p, 1, 1, 0, 0);
    if (func_0016a020(p) == 569) {
        s32 r = YS__WORLDPOINT__AreaToNum(area_current[0], area_current[1]);
        if (r >= 0) worldpoint_set_flag(r);
    }
}
}  // namespace n00195e28

// ---- 00195ed8 from src/anon/batch_wcx.cpp
namespace n00195ed8 {
extern u8 ys_savepoint_vtable[] asm("ys_savepoint_vtable");
extern u8 D_0032bae0a[] asm("area_current");
void YS__STDOBJ__STDOBJ_base(u8*, u32, s32, u32) asm("YS__STDOBJ__STDOBJ_base");
u32 YS__OBJ__start_pax(u8*, s32, s32, s32, s32) asm("YS__OBJ__start_pax");
s32 func_0016a020(u8*) asm("func_0016a020");
s32 YS__WORLDPOINT__AreaToNum(u8, u8) asm("YS__WORLDPOINT__AreaToNum");
void worldpoint_set_flag(s32) asm("worldpoint_set_flag");
// Save point constructor: base object setup, save point vtable and flags, starts its
// effect, and marks the world point for its area as found.
void YS__SAVEPOINT__SAVEPOINT(u8* p, u32 a, u32 b) asm("YS__SAVEPOINT__SAVEPOINT");
void YS__SAVEPOINT__SAVEPOINT(u8* p, u32 a, u32 b)
{
    YS__STDOBJ__STDOBJ_base(p, a, 7, b);
    ((YsSavePoint*)p)->pax_9f8 = 0;
    ((YsSavePoint*)p)->vtbl = ys_savepoint_vtable;
    ((YsSavePoint*)p)->field_9fd = 1;
    ((YsSavePoint*)p)->flags_588 |= 0x1000;
    ((YsSavePoint*)p)->effect_request = 0;
    ((YsSavePoint*)p)->pax_9f4 = YS__OBJ__start_pax(p, 1, 1, 0, 0);
    if (func_0016a020(p) == 569) {
        s32 r = YS__WORLDPOINT__AreaToNum(D_0032bae0a[0], D_0032bae0a[1]);
        if (r >= 0) worldpoint_set_flag(r);
    }
}
}  // namespace n00195ed8

// ---- 00195f88 from src/anon/batch_w8.cpp
namespace n00195f88 {
void func_001dc878(u32) asm("func_001dc878");
void YS__OBJ___OVR_leave(void*) asm("YS__OBJ___OVR_leave");
void savepoint_leave(u8* o) asm("_ZN2YS3OBJ6VTABLEINS_9SAVEPOINTEE5leaveEPS0_");
void savepoint_leave(u8* o) {
    func_001dc878(((YsSavePoint*)o)->pax_9f4);
    YS__OBJ___OVR_leave(o);
}
}  // namespace n00195f88

// ---- 00195fb8 gap
namespace n00195fb8 {
u32 YS__OBJ__start_pax(u8*, s32, s32, s32, s32) asm("YS__OBJ__start_pax");
void func_001dc818(u32) asm("func_001dc818");
// Starts or stops the save point's extra effect when the effect request changes.
void func_00195fb8(u8* o) asm("func_00195fb8");
void func_00195fb8(u8* o) {
    YsSavePoint* sp = (YsSavePoint*)o;
    if (sp->effect_request) {
        if (sp->pax_9f8 == 0) sp->pax_9f8 = YS__OBJ__start_pax(o, 2, 1, 0, 0);
    } else {
        u32 h = sp->pax_9f8;
        if (h) {
            func_001dc818(h);
            sp->pax_9f8 = 0;
        }
    }
    sp->effect_request = 0;
}
}  // namespace n00195fb8

// ---- 00196028 from src/anon/batch_w3823.cpp
namespace n00196028 {
struct Obj196 { s32 a0; s32 a4; u8 pad[0x178]; s32 c180; s32 c184; u8 pad2[0xd4]; void* c25c;
  s32 ilt2() { return c180 < c184; } bool full() { return a0 >= a4; }
};
struct Self { u8 pad[0x9fc]; u8 f9fc; u8 f9fd; };
Obj196* YS__SHEET__AllocPart(s32, s32) asm("YS__SHEET__AllocPart");
void YS__SHEET__Free(Obj196*) asm("YS__SHEET__Free");
void YS__SHEET___add_hp(Obj196*, s32, s32) asm("YS__SHEET___add_hp");
void YS__SHEET__add_hp(Obj196*, s32, s32, s32) asm("YS__SHEET__add_hp");
void YS__SHEET__add_mp(Obj196*, s32, s32) asm("YS__SHEET__add_mp");
void func_001a1a50(Obj196*, s32) asm("func_001a1a50");
// is_mpdrive (001a1de0) reads only a0: one argument.
s32 YS__SHEET__is_mpdrive(Obj196*) asm("YS__SHEET__is_mpdrive");
s32 func_001a8bd0(s32) asm("func_001a8bd0");
s32 func_001a8c10(s32, s32) asm("func_001a8c10");
// Recovers the party at a save point: fills HP and MP (or the Drive gauge) for each
// member.
void YS__SAVEPOINT__recover(Self* self) asm("YS__SAVEPOINT__recover");
void YS__SAVEPOINT__recover(Self* self) {
    s32 g = func_001a8bd0(-1);
    for (s32 i = 0; i < 4; i++) {
        s32 h = func_001a8c10(g, i);
        if (h == 0) continue;
        Obj196* o = YS__SHEET__AllocPart(h, -1);
        void* p = o->c25c;
        if (p != 0) {
            if (o->full()) { s32 b = 0; if (!YS__SHEET__is_mpdrive(o)) b = !o->ilt2(); if ((u8)b) goto done; }
            YS__SHEET__add_hp(o, 1, 0, 0);
            YS__SHEET__add_mp(o, 1, 0);
            self->f9fc = 1;
        } else {
            func_001a1a50(o, 0);
            s32 n = o->a4; YS__SHEET___add_hp(o, n, 0);
        }
    done:;
        YS__SHEET__Free(o);
    }
    if (self->f9fd) {
        self->f9fd = 0;
        self->f9fc = 1;
    }
}
}  // namespace n00196028

// ---- 00196170 from src/anon/batch_w4.cpp
namespace n00196170 {
u32 YS__DATABUFF__Read(u32) asm("YS__DATABUFF__Read");
extern u32 ys_vmcommon_file_name asm("ys_vmcommon_file_name");
extern u32 ys_vmcommon_data asm("ys_vmcommon_data");
void YS__VMCOMMON__Init(void) asm("YS__VMCOMMON__Init");
void YS__VMCOMMON__Init(void) {
    ys_vmcommon_data = YS__DATABUFF__Read(ys_vmcommon_file_name);
}
}  // namespace n00196170

// ---- 00196198 from src/anon/batch_w48.cpp
namespace n00196198 {
void YS__VM__Init(u32) asm("YS__VM__Init");
void* func_0016d080(u32, s32) asm("func_0016d080");
void func_0016cbc8(void*, s32, s32, s32) asm("func_0016cbc8");
void YS__VM__exec(void*, s32) asm("YS__VM__exec");
void YS__VM__dtor(void*) asm("YS__VM__dtor");
void func_0016c7d8(void*) asm("func_0016c7d8");
void func_0016c770(void) asm("func_0016c770");
extern u32 D_0032b91c asm("D_0032b91c");
extern u32 ys_vmcommon_data asm("ys_vmcommon_data");
// Runs the new game common script once, then frees its VM.
void YS__VMCOMMON__NewGame(void) asm("YS__VMCOMMON__NewGame");
void YS__VMCOMMON__NewGame(void) {
    YS__VM__Init(D_0032b91c);
    void* h = func_0016d080(ys_vmcommon_data, 0);
    func_0016cbc8(h, 7, 0, 0);
    YS__VM__exec(h, 0);
    if (h) {
        YS__VM__dtor(h);
        func_0016c7d8(h);
    }
    func_0016c770();
}
}  // namespace n00196198

// ---- 00196210 gap
namespace n00196210 {
extern u32 ys_vmcommon_data asm("ys_vmcommon_data");
u8* func_0016d080(u32, s32) asm("func_0016d080");
void func_0016cbc8(u8*, s32, void*, s32) asm("func_0016cbc8");
void YS__VM__exec(u8*, s32) asm("YS__VM__exec");
void YS__VM__dtor(u8*) asm("YS__VM__dtor");
void func_0016c7d8(u8*) asm("func_0016c7d8");
// Runs the common script's entry 8 once with argument `a`, then frees its VM.
void func_00196210(u32 a) asm("func_00196210");
void func_00196210(u32 a) {
    u32 arg[4];
    u8* vm = func_0016d080(ys_vmcommon_data, 0);
    arg[0] = a;
    func_0016cbc8(vm, 8, arg, 1);
    YS__VM__exec(vm, 0);
    if (vm) {
        YS__VM__dtor(vm);
        func_0016c7d8(vm);
    }
}
}  // namespace n00196210

// ---- 00196288 from src/anon/batch_w49.cpp
namespace n00196288 {
u8* func_0016d080(u32, s32) asm("func_0016d080");
void func_0016cbc8(u8*, s32, u32*, s32) asm("func_0016cbc8");
void YS__VM__exec(u8*, s32) asm("YS__VM__exec");
void YS__VM__dtor(u8*) asm("YS__VM__dtor");
void func_0016c7d8(u8*) asm("func_0016c7d8");
extern u32 ys_vmcommon_data asm("ys_vmcommon_data");
// Runs common script function 12 with an argument once, then frees the script.
void vmcommon_exec_script(u32 a) asm("vmcommon_exec_script");
void vmcommon_exec_script(u32 a) {
    u8* v = func_0016d080(ys_vmcommon_data, 0);
    u32 t = a;
    func_0016cbc8(v, 12, &t, 1);
    YS__VM__exec(v, 0);
    if (v) {
        YS__VM__dtor(v);
        func_0016c7d8(v);
    }
}
}  // namespace n00196288

// ---- 00196300 from src/anon/batch_w5.cpp
namespace n00196300 {
u32 YS__DATABUFF__Read(u32) asm("YS__DATABUFF__Read");
extern u32 ys_worldpoint_file_name asm("ys_worldpoint_file_name");
extern u32 ys_worldpoint_data asm("ys_worldpoint_data");
void YS__WORLDPOINT__SysInit(void) asm("YS__WORLDPOINT__SysInit");
void YS__WORLDPOINT__SysInit(void) {
    ys_worldpoint_data = YS__DATABUFF__Read(ys_worldpoint_file_name);
}
}  // namespace n00196300

// ---- 00196328 from src/anon/batch_w1760_nsa.cpp
namespace n00196328 {
inline void* operator new(unsigned int, void* p) { return p; }
extern u8* ys_worldpoint_data asm("ys_worldpoint_data");
struct W1760Q6 {
    u16 x, y, z;
    W1760Q6(int v) : x(v), y(v), z(v) {}
};
struct W1760C3 {
    u8 r, g, b, a;
    W1760Q6 q;
    W1760C3(int v) : r(v), g(v), b(v), q(v) {}
};
// Gets the colour of a world map point area from the area colour table.
W1760C3* YS__WORLDPOINT__GetArea(W1760C3* p, s32 i) asm("YS__WORLDPOINT__GetArea");
W1760C3* YS__WORLDPOINT__GetArea(W1760C3* p, s32 i) {
    new (p) W1760C3(0xffff);
    p->r = ys_worldpoint_data[i * 4 + 0];
    p->g = ys_worldpoint_data[i * 4 + 1];
    p->b = ys_worldpoint_data[i * 4 + 2];
    return p;
}
}  // namespace n00196328

// ---- 00196388 from src/anon/tiny_auto80_queue.cpp
namespace n00196388 {
extern u32 ys_worldpoint_data asm("ys_worldpoint_data");
// Returns the world point index (0-53) for world `a0` and area `a1`, or -1 if none
// matches.
u32 YS__WORLDPOINT__AreaToNum(u32 a0, u32 a1) asm("_Z25YS__WORLDPOINT__AreaToNumjj");
u32 YS__WORLDPOINT__AreaToNum(u32 a0, u32 a1) {
    u32 result = 0u;
    u32 t6 = ys_worldpoint_data;
L0:
    u32 t7v = *(u8*)((u32)t6 + (s32)(0));
    if (t7v == a0) {
        t7v = *(u8*)((u32)t6 + (s32)(1));
        if (t7v == a1) {
            return result;
        }
    }
    result = (u32)(result + (1));
    if ((s32)result < (s32)54) {
        t6 = (u32)((s32)t6 + (4));
        goto L0;
    }
    return (u32)-1;
}
}  // namespace n00196388

// ---- 001963c8 from src/anon/auto200_999.cpp
namespace n001963c8 {
extern u8 D_0032da20 asm("D_0032da20");
// Sets one world point flag bit.
void worldpoint_set_flag(u32 a0) asm("_Z19worldpoint_set_flagj");
void worldpoint_set_flag(u32 a0) {
    u32 idx = a0 >> 5;
    u32 *p = (u32 *)((u8 *)&D_0032da20 + (idx << 2));
    a0 &= 31;
    u32 val = *p;
    u32 mask = 1u << a0;
    *p = val | mask;
}
}  // namespace n001963c8

// ---- 001963f8 from src/anon/tiny_auto80_solver.cpp
namespace n001963f8 {
extern u8 D_0032da20 asm("D_0032da20");
// Clears bit a0 in the world point flag table at D_0032da20.
void worldpoint_clear_flag(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z21worldpoint_clear_flagjjjjjjjj");
void worldpoint_clear_flag(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 idx = a0 >> 5;
    u32 base = (u32)&D_0032da20;
    idx <<= 2;
    idx += base;
    a0 &= 31;
    u32 mask = 1;
    u32 val = *(u32*)idx;
    mask <<= a0;
    mask = ~mask;
    val &= mask;
    *(u32*)idx = val;
}
}  // namespace n001963f8

// ---- 00196430 from src/anon/batch_w1782_nsa.cpp
namespace n00196430 {
struct S196430 {
    u8 a, b, c;
    u16 d, e, f;
    S196430() { u16 m = 0xffff; a = m; b = m; c = m; d = m; e = m; f = m; }
};
S196430 YS__WORLDPOINT__GetArea(u32) asm("YS__WORLDPOINT__GetArea");
s32 worldpoint_lookup_state(u8, u8) asm("worldpoint_lookup_state");
extern u32 D_0032da20[] asm("D_0032da20");
// Returns the state of a world point: 0 not reached, 1 or 2 by its area state.
s32 worldpoint_get_state(u32 x) asm("worldpoint_get_state");
s32 worldpoint_get_state(u32 x) {
    S196430 s;
    s32 r = 0;
    if (D_0032da20[x >> 5] & (1 << (x & 0x1f))) {
        s = YS__WORLDPOINT__GetArea(x);
        r = worldpoint_lookup_state(s.a, s.b) == 0 ? 1 : 2;
    }
    return r;
}
}  // namespace n00196430

// ---- 001964d8 from src/anon/batch_w38.cpp
namespace n001964d8 {
struct S1964d8 { u8 a, b, c; u16 d, e, f; };
S1964d8 YS__WORLDPOINT__GetArea(u32) asm("YS__WORLDPOINT__GetArea");
void worldpoint_pair_get_message(u8, u8, s32) asm("worldpoint_pair_get_message");
// Shows the message of a world point pair for area `x`.
void worldpoint_show_area_message(u32 x) asm("worldpoint_show_area_message");
void worldpoint_show_area_message(u32 x) {
    S1964d8 s;
    u16 m = 0xffff;
    s.a = m;
    s.b = m;
    s.c = m;
    s.d = m;
    s.e = m;
    s.f = m;
    s = YS__WORLDPOINT__GetArea(x);
    worldpoint_pair_get_message(s.a, s.b, 1);
}
}  // namespace n001964d8

// ---- 00196540 from src/anon/batch_w87.cpp
namespace n00196540 {
void worldpoint_set_flag(s32) asm("worldpoint_set_flag");
// Marks world points as found when certain story progress events happen.
void YS__WORLDPOINT__ProgressCallback(s32 id) asm("YS__WORLDPOINT__ProgressCallback");
void YS__WORLDPOINT__ProgressCallback(s32 id) {
    switch (id) {
    case 2232: worldpoint_set_flag(47); return;
    case 4193: worldpoint_set_flag(30); return;
    case 5151: worldpoint_set_flag(9); return;
    case 6178:
    case 6263: worldpoint_set_flag(31); return;
    case 8227: worldpoint_set_flag(41); return;
    case 10274: worldpoint_set_flag(38); return;
    case 12306: worldpoint_set_flag(19); return;
    case 16414: worldpoint_set_flag(16); return;
    }
}
}  // namespace n00196540

// ---- 00196608 from src/anon/tiny.cpp
namespace n00196608 {
extern u32 ys_worldpoint_table asm("ys_worldpoint_table");
void worldpoint_set_table(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z20worldpoint_set_tablejjjj");
void worldpoint_set_table(u32 a0, u32 a1, u32 a2, u32 a3) {
    ys_worldpoint_table = (u32)a0;
}
}  // namespace n00196608

// ---- 00196618 from src/anon/batch_w27.cpp
namespace n00196618 {
struct Pair196618 { u8 a, b; };
struct Tbl196618 { u16 count; Pair196618 e[1]; };
extern Tbl196618* ys_worldpoint_table asm("ys_worldpoint_table");
// Returns the record index with the pair (a, b), or -1.
s32 find_record_by_pair(s32 a, s32 b) asm("find_record_by_pair");
s32 find_record_by_pair(s32 a, s32 b) {
    for (s32 i = 0; i < ys_worldpoint_table->count; i++) {
        if (ys_worldpoint_table->e[i].a == a && ys_worldpoint_table->e[i].b == b) return i;
    }
    return -1;
}
}  // namespace n00196618

// ---- 00196670 from src/anon/tiny_auto80_solver.cpp
namespace n00196670 {
extern u8 save_data asm("save_data");
// Saves an area pair (two 16-bit values) for index `a0` in the save data.
void save_data_set_area_pair(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z23save_data_set_area_pairjjjjjjjj");
void save_data_set_area_pair(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)&save_data;
    r4 = (u32)(r4 << 2);    r4 = (u32)(r4 + r15);
    r15 = (u32)((s32)r4 + (7904));
    *(u16*)((u32)r15 + (s32)(24)) = (u16)r5;
    r4 = (u32)((s32)r4 + (7906));
    *(u16*)((u32)r4 + (s32)(24)) = (u16)r6;
}
}  // namespace n00196670

// ---- 00196698 from src/anon/tiny_auto80_solver.cpp
namespace n00196698 {
extern u8 save_data asm("save_data");
// Clears a 16-bit entry in the save data table.
void clear_table_entry_u16(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z21clear_table_entry_u16jjjjjjjj");
void clear_table_entry_u16(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)&save_data;
    r4 = (u32)(r4 << 2);    r4 = (u32)(r4 + r15);
    *(u16*)((u32)r4 + (s32)(7928)) = (u16)0u;
}
}  // namespace n00196698

// ---- 001966b0 from src/anon/batch_w65.cpp
namespace n001966b0 {
struct S16x2 { s16 a, b; };
struct Tbl7928 { u8 pad[7928]; S16x2 arr[1]; };
extern Tbl7928 save_data asm("save_data");
extern u8* ys_worldpoint_table asm("ys_worldpoint_table");
s32 YS__WORLDPOINT__AreaToNum(u32, u32) asm("YS__WORLDPOINT__AreaToNum");
void worldpoint_clear_flag(s32) asm("worldpoint_clear_flag");
// Marks a world point entry as unset in the save data and updates its area.
void worldpoint_entry_mark_unset(s32 i) asm("worldpoint_entry_mark_unset");
void worldpoint_entry_mark_unset(s32 i) {
    save_data.arr[i].a = -1;
    u8* e = (u8*)(i * 2 + (u32)ys_worldpoint_table);
    s32 r = YS__WORLDPOINT__AreaToNum(e[2], e[3]);
    if (r >= 0) worldpoint_clear_flag(r);
}
}  // namespace n001966b0

// ---- 00196710 from src/anon/batch_w28.cpp
namespace n00196710 {
void clear_table_entry_u16(u32) asm("clear_table_entry_u16");
s32 YS__WORLDPOINT__AreaToNum(u8, u8) asm("YS__WORLDPOINT__AreaToNum");
void worldpoint_clear_flag(s32) asm("worldpoint_clear_flag");
extern u8* ys_worldpoint_table asm("ys_worldpoint_table");
// Clears a world point entry in the save data and updates its area.
void worldpoint_entry_clear(u32 i) asm("worldpoint_entry_clear");
void worldpoint_entry_clear(u32 i) {
    clear_table_entry_u16(i);
    u8* e = (u8*)(i * 2) + (u32)ys_worldpoint_table;
    s32 r = YS__WORLDPOINT__AreaToNum(e[2], e[3]);
    if (r >= 0) worldpoint_clear_flag(r);
}
}  // namespace n00196710

// ---- 00196768 from src/anon/batch_w1545.cpp
namespace n00196768 {
struct W1545T32 { u16 a; u16 b; };
struct W1545S32 { u8 pad[0x1ef8]; W1545T32 arr[1]; };
s32 find_record_by_pair() asm("find_record_by_pair");
s32 YS__CA_SHIP__has_area(s32, s32) asm("YS__CA_SHIP__has_area");
extern W1545S32 save_data asm("save_data");
// Returns the state of a world point: 0, -1, or -2 when it is reached (or its area is
// available on the ship).
s32 worldpoint_lookup_state(s32 a, s32 b) asm("worldpoint_lookup_state");
s32 worldpoint_lookup_state(s32 a, s32 b) {
    s32 idx = find_record_by_pair();
    s32 r = 0;
    if (idx >= 0) {
        s32 t = save_data.arr[idx].a;
        if (t != 0 && t != -1) t = -2;
        if (t == 0) { if (YS__CA_SHIP__has_area(a, b)) t = -2; }
        r = t;
    }
    return r;
}
}  // namespace n00196768

// ---- 001967f0 from src/anon/batch_w55.cpp
namespace n001967f0 {
struct S1967 { u8 pad[7928]; u16 t[1]; };
extern u8 save_data[] asm("save_data");
s32 find_record_by_pair(u32, u32, s32) asm("find_record_by_pair");
u32 YS__CA_SHIP__lookup_area(u32, u32) asm("YS__CA_SHIP__lookup_area");
s32 YS__MESSAGE__Get(u32) asm("YS__MESSAGE__Get");
// Gets the message for a pair of world map points from the saved record, or the default area name.
s32 worldpoint_pair_get_message(u32 a, u32 b, s32 c) asm("worldpoint_pair_get_message");
s32 worldpoint_pair_get_message(u32 a, u32 b, s32 c) {
    s32 i = find_record_by_pair(a, b, c);
    if (i < 0) return 0;
    u32 v = ((S1967*)save_data)->t[i * 2 + c];
    if (!v) v = YS__CA_SHIP__lookup_area(a, b);
    return YS__MESSAGE__Get(v);
}
}  // namespace n001967f0

// ---- 00196888 from src/anon/batch_w63.cpp
namespace n00196888 {
void YS__VM__list_delete_all(void) asm("YS__VM__list_delete_all");
u32 YS__VM__exec(u32, s32) asm("YS__VM__exec");
extern u32 ys_status_flags asm("ys_status_flags");
struct P8 { u32 a; u32 b; };
extern P8 ys_unitscript_slots[8] asm("ys_unitscript_slots");
// Unit script task: runs the scripts in the 8 slots unless scripts are paused.
void YS__UNITSCRIPT__ExecTask(void) asm("YS__UNITSCRIPT__ExecTask");
void YS__UNITSCRIPT__ExecTask(void) {
    YS__VM__list_delete_all();
    if (ys_status_flags & 0x20) return;
    P8* e = ys_unitscript_slots;
    for (s32 i = 7; i >= 0; i--, e++) {
        if (e->b && !e->a) e->a = YS__VM__exec(e->b, 0);
    }
}
}  // namespace n00196888

// ---- 00196908 from src/anon/batch_w66.cpp
namespace n00196908 {
struct E196 { u32 f0; u8* f4; };
extern E196 ys_unitscript_slots[8] asm("ys_unitscript_slots");
u8* func_0016d080(u32, s32) asm("func_0016d080");
void func_0016cce8(u8*, s32, s32, s32, s32) asm("func_0016cce8");
void func_0016cbc8(u8*, s32, s32, s32) asm("func_0016cbc8");
u32 func_0016cb88(u8*, s32) asm("func_0016cb88");
// Starts a unit script in the first free of 8 slots: creates the script VM, sets its
// entry arguments and returns the slot index.
s32 YS__UNITSCRIPT__Start(u32 a) asm("YS__UNITSCRIPT__Start");
s32 YS__UNITSCRIPT__Start(u32 a) {
    s32 i;
    for (i = 0; i < 8; i++) if (!ys_unitscript_slots[i].f4) break;
    E196* e = &ys_unitscript_slots[i];
    u8* v = func_0016d080(a, 0);
    e->f4 = v;
    func_0016cce8(v, 2, 0, 0, 0);
    func_0016cbc8(v, 3, 0, 0);
    ((YsVm*)v)->exit_stream = func_0016cb88(v, 4);
    e->f0 = 0;
    return i;
}
}  // namespace n00196908

// ---- 001969c0 from src/anon/tiny_auto80_queue.cpp
namespace n001969c0 {
u32 YS__VM__list_append(...) asm("YS__VM__list_append");
extern u8 ys_unitscript_slots asm("ys_unitscript_slots");
u32 YS__UNITSCRIPT__Stop(...) asm("YS__UNITSCRIPT__Stop");
// Stops unit script slot `a0`: returns its script VM to the free list.
void YS__UNITSCRIPT__Stop(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("YS__UNITSCRIPT__Stop");
void YS__UNITSCRIPT__Stop(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15, r16;
    r15 = (u32)&ys_unitscript_slots;
    r4 = (u32)(r4 << 3);
    r16 = (u32)(r4 + r15);
    r14 = *(u32*)((u32)r16 + (s32)(4));
    r4 = r14;
    if (r14 != 0u) {
        ((void(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__VM__list_append)(r4, r5, r6, r7, r8, r9, r10, r11);
        *(u32*)((u32)r16 + (s32)(4)) = 0u;
    }
}
}  // namespace n001969c0

// ---- 00196a08 from src/anon/tiny_auto80_queue.cpp
namespace n00196a08 {
u32 YS__VM__list_delete_all(...) asm("YS__VM__list_delete_all");
u32 YS__UNITSCRIPT__Stop(...) asm("YS__UNITSCRIPT__Stop");
// Unit script shutdown: stops all eight unit scripts and deletes the script VM list.
void YS__UNITSCRIPT__Finalizer(void) asm("_Z25YS__UNITSCRIPT__Finalizerv");
void YS__UNITSCRIPT__Finalizer(void) {
    u32 s0 = 0u;
L0:
    YS__UNITSCRIPT__Stop(s0);
    s0 = (u32)(s0 + 1u);
    if ((s32)s0 < 8) {
        goto L0;
    }
    YS__VM__list_delete_all();
}
}  // namespace n00196a08

// ---- 00196a40 from src/anon/batch_w44.cpp
namespace n00196a40 {
void* func_00102c18(u32, u32, void*) asm("func_00102c18");
void YS__UNITSCRIPT__ExecTask(void) asm("YS__UNITSCRIPT__ExecTask");
void YS__UNITSCRIPT__Finalizer(void) asm("YS__UNITSCRIPT__Finalizer");
struct Pair { u32 a, b; };
extern Pair ys_unitscript_slots[8] asm("ys_unitscript_slots");
// Clears the eight unit script slots and starts their task.
void YS__UNITSCRIPT__Init(void) asm("YS__UNITSCRIPT__Init");
void YS__UNITSCRIPT__Init(void) {
    for (s32 i = 0; i < 8; i++) ys_unitscript_slots[i].b = 0;
    u8* t = (u8*)func_00102c18(1, 14002, (void*)YS__UNITSCRIPT__ExecTask);
    ((TASK*)t)->finalizer_p = (void*)YS__UNITSCRIPT__Finalizer;
}
}  // namespace n00196a40

// ---- 00196aa0 from src/anon/batch_w54.cpp
namespace n00196aa0 {
struct Pair8 {
    u32 a;
    void* p;
};
extern Pair8 ys_unitscript_slots[8] asm("ys_unitscript_slots");
void func_0016cce8(void*, void*, s32, s32, s32) asm("func_0016cce8");
// Passes a damage event to every script running in the 8 unit script slots.
void YS__UNITSCRIPT__DamageCallback(void* a0, s32 a1, s32 a2) asm("YS__UNITSCRIPT__DamageCallback");
void YS__UNITSCRIPT__DamageCallback(void* a0, s32 a1, s32 a2) {
    s32 i;
    for (i = 0; i < 8; i++) {
        void* o = ys_unitscript_slots[i].p;
        if (o) func_0016cce8(o, a0, a1, a2, 0);
    }
}
}  // namespace n00196aa0

// ---- 00196b28 from src/anon/tiny_auto80_queue.cpp
namespace n00196b28 {
u32 YS__UNITSCRIPT__DamageCallback(...) asm("YS__UNITSCRIPT__DamageCallback");
// Sends script event 10 with two values to all unit scripts.
void unitscript_signal_callback(u32 a0, u32 a1) asm("_Z26unitscript_signal_callbackjj");
void unitscript_signal_callback(u32 a0, u32 a1) {
    u32 sp[2];
    sp[0] = a0;
    sp[1] = a1;
    YS__UNITSCRIPT__DamageCallback(10u, (u32)&sp[0], 2u);
}
}  // namespace n00196b28

// ---- 00196b58 from src/anon/tiny_auto80_queue.cpp
namespace n00196b58 {
u32 YS__UNITSCRIPT__DamageCallback(...) asm("YS__UNITSCRIPT__DamageCallback");
// Sends script damage event 6 with two values to the unit scripts.
void YS__UNITSCRIPT__damage_event6(u32 a0, u32 a1) asm("_Z29YS__UNITSCRIPT__damage_event6jj");
void YS__UNITSCRIPT__damage_event6(u32 a0, u32 a1) {
    u32 sp[2];
    sp[0] = a0;
    sp[1] = a1;
    YS__UNITSCRIPT__DamageCallback(6u, (u32)&sp[0], 2u);
}
}  // namespace n00196b58

// ---- 00196b88 from src/anon/batch_w39.cpp
namespace n00196b88 {
extern u8 D_00350378 asm("D_00350378");
extern u8 D_00350379 asm("D_00350379");
extern u32 D_01c61b40 asm("D_01c61b40");
u32 signal_hook_get_f14(int) asm("signal_hook_get_f14");
// Sets up the event system flags from signal hook 0.
void YS__EVENT__Init(void) asm("YS__EVENT__Init");
void YS__EVENT__Init(void) {
    u32 v = signal_hook_get_f14(0);
    D_00350379 = 0;
    if ((v & 0x3f) - 2 < 2) {
        D_00350378 = 1;
        if (!(v & 0xc0)) D_00350379 = 1;
    } else {
        D_00350378 = 0;
    }
    D_01c61b40 = 1;
}
}  // namespace n00196b88

