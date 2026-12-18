/*
 * System overview: crowd objects, jigsaw puzzle pieces and zones.
 * What it does in the game: crowd objects that spawn and track a group of child objects; the
 * collectable puzzle pieces (jigsaw table, "is got" checks, the piece object and its prize); and
 * zones, invisible boxes or cylinders used to test if something is inside and to trigger jumps.
 * Main classes: YS::CROWDOBJ (Create, Search, inc_child/dec_child, LeaveSomebody, _OVR_exec);
 * YS::JIGSAW (Init, GetTable, get, is_get, Each) and YS::JIGSAWPIECE; YS::PRIZE_KIND16 (Appear);
 * YS::ZONE (Create, is_jump, check_jump_kind, get_box_ratio), YS::ZONE_BOX/ZONE_CYLINDER::is_in.
 * Connections: YS::ENEMYPARAM, YS::ENEMY::Each, YS::DATABUFF::Read, YS::CROWDEFFECT, BdExecVM
 * (object scripts).
 */
// Linked unit 0x001d9d00-0x001dbbe0.
#include "../common/types.h"
#include "unit_001d9d00_structs.hpp"
#include "unit_001cc868_obj.h"   // YsPrizeEffect
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "tiny_auto80_solver_structs.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"

// 001d9d00 (was src/anon/batch_w6.cpp)
namespace n001d9d00 {
// 0x001d9820: definition moved into src/anon/unit_001d7458.cpp

u32 YS__DATABUFF__Read(u32) asm("YS__DATABUFF__Read");
extern u32 ys_jigsaw_file_name asm("ys_jigsaw_file_name");
extern u32 ys_jigsaw_table asm("ys_jigsaw_table");
/*TARGET 001d9d00*/
void YS__JIGSAW__Init(void) asm("YS__JIGSAW__Init");
void YS__JIGSAW__Init(void) {
    ys_jigsaw_table = YS__DATABUFF__Read(ys_jigsaw_file_name);
}
}  // namespace n001d9d00

// 001d9d28 (was src/anon/tiny_wrappers_more.cpp)
namespace n001d9d28 {
u32 YS_JIGSAW_Get(u32, u32, u32, u32) asm("_ZN2YS6JIGSAW3GetEii");
/*TARGET 001d9d28*/
// 0x001d9ce0: definition moved into src/anon/unit_001d7458.cpp

u32 YS__JIGSAW__get(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z15YS__JIGSAW__getjjjj");
// 0x001d9ce0: definition moved into src/anon/unit_001d7458.cpp

u32 YS__JIGSAW__get(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS_JIGSAW_Get(((u32)(*(u8*)((u32)(a0) + 0u))), ((u32)(*(u8*)((u32)(a0) + 1u))), a2, a3);
}
}  // namespace n001d9d28

// 001d9d48 (was src/anon/batch_w1735.cpp)
namespace n001d9d48 {
// Per-id bit sets: 64 bits per id.
struct BitRow { u32 w[2]; };
struct BitKey { u8 id; u8 bit; };
static inline bool BitTest(u32* bits, u32 n) { return (bits[n >> 5] & (1 << (n & 31))) != 0; }
extern BitRow jigsaw_bits[] asm("jigsaw_bits");
/*TARGET 001d9d48*/
// 0x0019bad8: definition moved into src/anon/unit_0019ba60.cpp

s32 YS__JIGSAW__is_get(BitKey* k) asm("YS__JIGSAW__is_get");
// 0x0019bad8: definition moved into src/anon/unit_0019ba60.cpp

s32 YS__JIGSAW__is_get(BitKey* k) {
    return BitTest(jigsaw_bits[k->id].w, k->bit);
}
}  // namespace n001d9d48

// 001d9d88 (was src/anon/tiny_auto80_queue.cpp)
namespace n001d9d88 {
u32 func_00181500(...) asm("func_00181500");
struct Arg { u8 pad_0x0[8]; u16 field_8; };
// Returns 1 if the object at offset 8 is unset or its check passes (func_00181500),
// otherwise 0.
/*TARGET 001d9d88*/
u32 func_001d9d88(u8* a0) asm("_Z13func_001d9d88Ph");
u32 func_001d9d88(u8* a0) {
    u32 s0 = 0;
    u32 result;
    u32 t15 = ((Arg*)a0)->field_8;
    if (t15 == 0) {
        goto set1;
    }
    if (func_00181500(t15) == 0) {
        goto end;
    }
set1:
    s0 = 1;
end:
    result = s0;
    return result;
}
}  // namespace n001d9d88

// 001d9dd0 (was src/anon/batch_w1759.cpp)
namespace n001d9dd0 {
struct W1759Entry { u8 pad[4]; u8 a, b, c; u8 pad2[3]; };
struct W1759Table { u32 x0; s32 n; W1759Entry e[1]; };
extern W1759Table* ys_jigsaw_table asm("ys_jigsaw_table");
// Returns the jigsaw table entry that matches the three keys, or 0.
/*TARGET 001d9dd0*/
W1759Entry* YS__JIGSAW__GetTable(s32 a, s32 b, s32 c) asm("YS__JIGSAW__GetTable");
W1759Entry* YS__JIGSAW__GetTable(s32 a, s32 b, s32 c) {
    s32 i = 0;
    W1759Entry* e = ys_jigsaw_table->e;
    while (i < ys_jigsaw_table->n) {
        if (e->a == a && e->b == b && e->c == c) return e;
        i++;
        e++;
    }
    return 0;
}
}  // namespace n001d9dd0

// 001d9e30 (was src/anon/batch_w31.cpp)
namespace n001d9e30 {
extern u8* ys_jigsaw_table asm("ys_jigsaw_table");
/*TARGET 001d9e30*/
// 0x001ca448: definition moved into src/anon/unit_001ca148.cpp

// Next 10-byte entry after e (or the first when e is null); null past the end.
u8* YS__JIGSAW__Each(u8* e) asm("YS__JIGSAW__Each");
// 0x001ca448: definition moved into src/anon/unit_001ca148.cpp

// Next 10-byte entry after e (or the first when e is null); null past the end.
u8* YS__JIGSAW__Each(u8* e) {  // record_range_check_or_first
    if (e == 0) return ys_jigsaw_table + 8;
    e += 10;
    u8* t = ys_jigsaw_table;
    return e < t + ((YsJigsawTable1d9*)t)->count * 10 + 8 ? e : 0;
}
}  // namespace n001d9e30

// 001d9e78 (was src/anon/tiny_auto80_solver.cpp)
namespace n001d9e78 {
// set bit n of the 64-bit row for id
struct Row9e78 { u32 w[2]; };
extern Row9e78 jigsaw_bits[] asm("jigsaw_bits");
void func_001d9e78(u32 id, u32 n) asm("_Z13func_001d9e78jjjjjjjj");
void func_001d9e78(u32 id, u32 n) {
    u32* b = jigsaw_bits[id].w; u32* q = &b[n >> 5]; *q = *q | (1 << (n & 31));
}
}  // namespace n001d9e78

// 001d9eb0 (was src/anon/batch_w18.cpp)
namespace n001d9eb0 {
// 0x001d7a50: definition moved into src/anon/unit_001d7458.cpp

extern u32 ys_jigsawpiece_vtable asm("ys_jigsawpiece_vtable");
void YS__STDOBJ__STDOBJ_base(void*, u32, u32, u32) asm("YS__STDOBJ__STDOBJ_base");
// Jigsaw piece constructor: builds the standard object, clears its entry and effect and sets its vtable.
/*TARGET 001d9eb0*/
void YS__JIGSAWPIECE__JIGSAWPIECE_base(u8* p, u32 a, u32 b) asm("YS__JIGSAWPIECE__JIGSAWPIECE_base");
void YS__JIGSAWPIECE__JIGSAWPIECE_base(u8* p, u32 a, u32 b) {
    YsJigsawPiece1d9* o = (YsJigsawPiece1d9*)p;
    YS__STDOBJ__STDOBJ_base(p, a, 10, b);
    o->jigsaw_entry = 0;
    o->effect = 0;
    o->vtbl = (u8*)&ys_jigsawpiece_vtable;
}
}  // namespace n001d9eb0

// 001d9ef0 (was src/anon/batch_w19.cpp)
namespace n001d9ef0 {
// entry_array_find_nth
void YS__STDOBJ__STDOBJ_base(void*, u32, s32, u32) asm("YS__STDOBJ__STDOBJ_base");
extern u8 ys_jigsawpiece_vtable[] asm("ys_jigsawpiece_vtable");
/*TARGET 001d9ef0*/
// 0x001d5030: definition moved into src/anon/unit_001d4f40.cpp

void YS__JIGSAWPIECE__JIGSAWPIECE(u8* p, u32 a, u32 b) asm("YS__JIGSAWPIECE__JIGSAWPIECE");
// 0x001d5030: definition moved into src/anon/unit_001d4f40.cpp

void YS__JIGSAWPIECE__JIGSAWPIECE(u8* p, u32 a, u32 b) {
    YsJigsawPiece1d9* o = (YsJigsawPiece1d9*)p;
    YS__STDOBJ__STDOBJ_base(p, a, 10, b);
    o->jigsaw_entry = 0;
    o->effect = 0;
    o->vtbl = ys_jigsawpiece_vtable;
}
}  // namespace n001d9ef0

// 001d9f30 (was src/anon/batch_wcx.cpp)
namespace n001d9f30 {
extern u8 area_current[] asm("area_current");
void YS__STDOBJ___OVR_initialize(u8*) asm("YS__STDOBJ___OVR_initialize");
u32 func_0016c008(u8*, s32) asm("func_0016c008");
u32 YS__JIGSAW__GetTable(u8, u8, u32) asm("YS__JIGSAW__GetTable");
s32 YS__JIGSAW__is_get(u32) asm("YS__JIGSAW__is_get");
u32 YS__OBJ__start_pax(u8*, s32, s32, s32, s32) asm("YS__OBJ__start_pax");
typedef void (*VFn)(u8*);
// Jigsaw puzzle piece: finds its table entry; if not collected yet shows its effect,
// otherwise removes it.
/*TARGET 001d9f30*/
void YS__JIGSAWPIECE___OVR_initialize(u8* p) asm("YS__JIGSAWPIECE___OVR_initialize");
void YS__JIGSAWPIECE___OVR_initialize(u8* p)
{
    YsJigsawPiece1d9* o = (YsJigsawPiece1d9*)p;
    u8* k = area_current;
    YS__STDOBJ___OVR_initialize(p);
    u32 r = YS__JIGSAW__GetTable(k[0], k[1], func_0016c008(p, 1));
    o->jigsaw_entry = r;
    if (!r || !YS__JIGSAW__is_get(r)) o->effect = YS__OBJ__start_pax(p, 0, 1, 0, 0);
    else (*(VFn*)(o->vtbl + 32))(p);
}
}  // namespace n001d9f30

// 001d9fd8 (was gap)
namespace n001d9fd8 {
typedef void (*VFn9fd8)(u8*);
s32 player_is_near_obj(void*) asm("player_is_near_obj");
u32 func_001d9d28_fd8(u32) asm("_Z15YS__JIGSAW__getjjjj");
u32 YS__MESSAGE__Get(u32) asm("_Z16YS__MESSAGE__Getjjjj");
void dk__TREASURE_INFO__openPrizeInfo(u32) asm("dk__TREASURE_INFO__openPrizeInfo");
void fadeout_kill_9fd8(u32, f32) asm("_ZN3ryj6EFFECT12fadeout_killEf");
u32 YS__OBJ__start_pax(void*, s32, s32, s32, s32) asm("YS__OBJ__start_pax");
// Puzzle piece pickup: when the player is near, shows the piece name, removes its glow
// effect, plays the get effect and runs the pickup method.
void gap_001d9fd8(u8* p) asm("gap_001d9fd8");
void gap_001d9fd8(u8* p) {
    YsJigsawPiece1d9* o = (YsJigsawPiece1d9*)p;
    if (!player_is_near_obj(p)) return;
    u32 t = o->jigsaw_entry;
    if (t) {
        func_001d9d28_fd8(t);
        dk__TREASURE_INFO__openPrizeInfo(YS__MESSAGE__Get(((YsJigsawEntry1d9*)o->jigsaw_entry)->message_id));
    }
    fadeout_kill_9fd8(o->effect, 8.0f);
    o->effect = 0;
    YS__OBJ__start_pax(p, 1, 1, 0, 0);
    (*(VFn9fd8*)(o->vtbl + 32))(p);
}
}  // namespace n001d9fd8

// 001da070 (was src/anon/batch_w86.cpp)
namespace n001da070 {
struct QWord { f32 x, y, z, w; } __attribute__((aligned(16)));
static inline QWord Sub(const QWord& a, const QWord& b)
{
    QWord r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline f32 Length(const QWord& v)
{
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0"
                 : "=f"(r) : "r"(&v) : "$8", "memory");
    return r;
}
extern void* ys_player asm("ys_player");
s32 YS__OBJ__is_exist(void*) asm("YS__OBJ__is_exist");
QWord* YS__OBJ__get_pos(void*) asm("YS__OBJ__get_pos");
// obj_get_attach_or_alt
f32 fabsf(f32) asm("fabsf");
/*TARGET 001da070*/
// fabsf
s32 player_is_near_obj(void* o) asm("player_is_near_obj");
// fabsf
s32 player_is_near_obj(void* o)
{
    void* p = ys_player;
    if (!YS__OBJ__is_exist(p)) return 0;
    QWord* a = YS__OBJ__get_pos(p);  // obj_get_attach_or_alt
    QWord d = Sub(*a, *YS__OBJ__get_pos(o));  // obj_get_attach_or_alt
    d.y += -50.0f;
    if (fabsf(d.y) > 90.0f) return 0;
    *(u32*)&d.y = 0;
    return Length(d) <= 80.0f;
}
}  // namespace n001da070

// 001da158 (was src/anon/tiny_auto80_queue.cpp)
namespace n001da158 {
u32 YS__OBJ___OVR_leave_req(...) asm("YS__OBJ___OVR_leave_req");
u32 func_001dc920(...) asm("func_001dc920");
// Jigsaw piece leave request: frees its sparkle effect, then runs the base leave
// request.
/*TARGET 001da158*/
u32 YS__OBJ__VTABLE_JIGSAWPIECE__leave_req(u32 a0) asm("_Z38YS__OBJ__VTABLE_JIGSAWPIECE__leave_reqj");
u32 YS__OBJ__VTABLE_JIGSAWPIECE__leave_req(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r16 = r4;
    r15 = ((YsJigsawPiece1d9*)r4)->effect;
    r4 = r15;
    if (r15 != 0u) {
        r2 = ((u32(*)(u32))func_001dc920)(r4);
        ((YsJigsawPiece1d9*)r16)->effect = 0u;
    }
    r4 = r16;
    return ((u32(*)(u32))YS__OBJ___OVR_leave_req)(r4);
}
}  // namespace n001da158

// 001da198 (was gap)
namespace n001da198 {
void YS__PRIZE__PRIZE(void*, u32, s32, s32) asm("YS__PRIZE__PRIZE");
extern void* ys_prize_kind16_instance asm("ys_prize_kind16_instance");
extern u8 ys_prize_kind16_vtable[] asm("ys_prize_kind16_vtable");
// Builds the type 16 prize object and stores its global instance.
void gap_001da198(void* p, u32 a1) asm("gap_001da198");
void gap_001da198(void* p, u32 a1) {
    YS__PRIZE__PRIZE(p, a1, 256, 96);
    *(u32*)p = (u32)ys_prize_kind16_vtable;
    ys_prize_kind16_instance = p;
}
}  // namespace n001da198

// 001da1d8 (was src/anon/tiny_jal_wrappers_reloc.cpp)
namespace n001da1d8 {
extern u8 ys_prize_kind16_instance asm("ys_prize_kind16_instance");
u32 YS__PRIZE__PRIZE(u32, u32, u32, u32) asm("_Z16YS__PRIZE__PRIZEjjjj");
extern u8 ys_prize_kind16_vtable asm("ys_prize_kind16_vtable");
/*TARGET 001da1d8*/
// 0x001d7458: definition moved into src/anon/unit_001d7458.cpp

u32 YS__PRIZE_KIND16__PRIZE_KIND16(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z30YS__PRIZE_KIND16__PRIZE_KIND16jjjj");
// 0x001d7458: definition moved into src/anon/unit_001d7458.cpp

u32 YS__PRIZE_KIND16__PRIZE_KIND16(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r14 = 0u, r15 = 0u, r16 = 0u;
    r6 = (u32)((s32)0u + (256));
    r7 = (u32)((s32)0u + (96));
    r16 = r4;
    r2 = YS__PRIZE__PRIZE(r4, r5, r6, r7);
    r15 = (u32)&ys_prize_kind16_vtable;
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    *(u32*)((u32)&ys_prize_kind16_instance) = r16;
    return r2;
}
}  // namespace n001da1d8

// 001da218 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n001da218 {
extern u8 ys_prize_kind16_instance asm("ys_prize_kind16_instance");
u32 func_001a4e30(u32, u32, u32, u32) asm("_Z13func_001a4e30jjjj");
extern u8 ys_prize_kind16_vtable asm("ys_prize_kind16_vtable");
/*TARGET 001da218*/
// 0x001d9028: definition moved into src/anon/unit_001d7458.cpp

u32 YS__PRIZE_KIND16__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z27YS__PRIZE_KIND16__dtor_basejjjj");
// 0x001d9028: definition moved into src/anon/unit_001d7458.cpp

u32 YS__PRIZE_KIND16__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r13, r14;
    r14 = (u32)&ys_prize_kind16_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r14;
    *(u32*)((u32)&ys_prize_kind16_instance) = 0u;
    u32 (*fp_call4_001a4e30)(u32, u32, u32, u32) = func_001a4e30;
    r2 = fp_call4_001a4e30(r4, r5, r6, r7);
    return r2;
}
}  // namespace n001da218

// 001da248 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n001da248 {
extern u8 ys_prize_kind16_instance asm("ys_prize_kind16_instance");
u32 func_001a4e30(u32, u32, u32, u32) asm("_Z13func_001a4e30jjjj");
extern u8 ys_prize_kind16_vtable asm("ys_prize_kind16_vtable");
// Prize manager (kind 16) destructor: clears the instance pointer and runs the base
// destructor.
/*TARGET 001da248*/
u32 YS__PRIZE_KIND16__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22YS__PRIZE_KIND16__dtorjjjj");
u32 YS__PRIZE_KIND16__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r13, r14;
    r14 = (u32)&ys_prize_kind16_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r14;
    *(u32*)((u32)&ys_prize_kind16_instance) = 0u;
    u32 (*fp_call4_001a4e30)(u32, u32, u32, u32) = func_001a4e30;
    r2 = fp_call4_001a4e30(r4, r5, r6, r7);
    return r2;
}
}  // namespace n001da248

// 001da278 (was src/anon/batch_w11.cpp)
namespace n001da278 {
void func_00105110(void*) asm("func_00105110");
// 0x001d97f0: definition moved into src/anon/unit_001d7458.cpp

extern u32 ys_prize_kind16_vtable asm("ys_prize_kind16_vtable");
extern void* ys_prize_kind16_instance asm("ys_prize_kind16_instance");
void func_001a4e30(void*) asm("func_001a4e30");
// Prize type 16 destructor: clears its global instance and frees the prize.
/*TARGET 001da278*/
void YS__PRIZE_KIND16__dtor_delete(void** p) asm("YS__PRIZE_KIND16__dtor_delete");
void YS__PRIZE_KIND16__dtor_delete(void** p) {
    *p = &ys_prize_kind16_vtable;
    ys_prize_kind16_instance = 0;
    func_001a4e30(p);
    func_00105110(p);
}
}  // namespace n001da278

// 001da2b8 (was src/anon/batch_w1672.cpp)
namespace n001da2b8 {
// 0x001d1380: definition moved into src/anon/unit_001d12e8.cpp

extern u32 ys_prize_kind16_instance asm("ys_prize_kind16_instance");
extern u8 D_0036e680 asm("D_0036e680");
u8* prize_appear_scattered(u32, u8*, u32) asm("prize_appear_scattered");
// Drops n prizes of kind 16 scattered around the given object.
/*TARGET 001da2b8*/
void YS__PRIZE_KIND16__Appear(u32 a, s32 n) asm("YS__PRIZE_KIND16__Appear");
void YS__PRIZE_KIND16__Appear(u32 a, s32 n) {
    if (ys_prize_kind16_instance != 0) {
        for (s32 i = 0; i < n; i++) {
            ((YsPrizeEffect*)prize_appear_scattered(ys_prize_kind16_instance, &D_0036e680, a))->timer = 120.0f;
        }
    }
}
}  // namespace n001da2b8

// .rodata 0x36e67c-0x36e690 in place (pad word + the table 0x1da2b8 reads)
extern const u32 R_0036e67c[1] asm("D_0036e67c") __attribute__((aligned(4))) = { 0x0 };
extern const u32 R_0036e680[4] asm("D_0036e680") __attribute__((aligned(4))) = { 0x0, 0x41b66666, 0x29, 0x2a };

// 001da340 (was src/anon/auto80_199_queue.cpp)
namespace n001da340 {
/*TARGET 001da340*/
// 0x001d9768: definition moved into src/anon/unit_001d7458.cpp

void prize_try_collect_b(u32 a0, u32 a1) asm("_Z19prize_try_collect_bjj");
// 0x001d9768: definition moved into src/anon/unit_001d7458.cpp

void prize_try_collect_b(u32 a0, u32 prizeEffectArg) {
    (void)a0;
    u32 prizeEffect = prizeEffectArg;
    u32 s16 = ys_player;

    if (YS__OBJ__is_exist(s16) != 0) {
        u32 flags = ((YsPrizeEffect*)prizeEffect)->flags;
        flags = flags & 1u;
        if (flags != 0) {
            if (((u32(*)(u32, u32, f32, f32))YS__PRIZEEFFECT__can_get)(prizeEffect, s16, 0.0f, 0.0f) != 0) {
                YS__PRIZEEFFECT__get(prizeEffect, s16, 0);
                func_001d86a0(1, 0);
                return;
            }
        }
    }
}
}  // namespace n001da340

// 001da3d8 (was src/anon/batch_w3.cpp)
namespace n001da3d8 {
// 0x001d4528: definition moved into src/anon/unit_001d3c08.cpp

// Append 4 (unaligned) bytes to a write cursor.
struct Bytes4 {
    u8 b[4];
};
struct Writer {
    u8 pad[12];
    Bytes4* cur;
};
/*TARGET 001da3d8*/
void stream_append_unaligned(Writer* w, Bytes4* src) asm("stream_append_unaligned");
void stream_append_unaligned(Writer* w, Bytes4* src) { *w->cur++ = *src; }
}  // namespace n001da3d8

// 001da3f8 (was src/anon/batch_w1726_g.cpp)
namespace n001da3f8 {
struct U4 { u8 b[4]; };
// 0x001a9110: definition moved into src/anon/unit_001a9110.cpp

struct PopStack { u8 pad[12]; union { U4* p; u32 u; u8 c; } sp; };
/*TARGET 001da3f8*/
void popstack_pop_u32(PopStack* s, U4* out) asm("popstack_pop_u32");
void popstack_pop_u32(PopStack* s, U4* out) { s->sp.u -= 4; *out = *s->sp.p; }
}  // namespace n001da3f8

// 001da420 (was src/anon/batch_w19.cpp)
namespace n001da420 {
// 0x001afa50: definition moved into src/anon/unit_001ada38.cpp

struct KeyVal { u32 k, v; };
/*TARGET 001da420*/
u32 keyval_table_find(u32, u32, u32, u32) asm("_Z17keyval_table_findjjjj");
// Looks up key in a zero-terminated {key, value} table at (*a)+28.
u32 keyval_table_find(u32 a, u32 key, u32, u32) {
    KeyVal* e = (KeyVal*)(*(u32*)a + 28);
    for (; e->v; e++)
        if (e->k == key) return e->v;
    return 0;
}
}  // namespace n001da420

// 001da458 (was src/anon/batch_w59.cpp)
namespace n001da458 {
// 0x001d8ad8: definition moved into src/anon/unit_001d7458.cpp

// --- 001da458
struct P1da { u32 a; u32 b; u32 cur; };
void stream_append_unaligned(P1da*, u32*) asm("stream_append_unaligned");
/*TARGET 001da458*/
// stream_append_unaligned
void stream_init_fields(P1da* p, u32 a, u32* arr, s32 n) asm("stream_init_fields");
// stream_append_unaligned
void stream_init_fields(P1da* p, u32 a, u32* arr, s32 n) {  // stream_init_fields
    u32 i;
    p->b = a;
    for (i = 0; i < 4; i++) {
        u32* c = (u32*)p->cur;
        *c = 0;
        p->cur = (u32)(c + 1);
    }
    for (i = 0; (s32)i < n; i++) stream_append_unaligned(p, &arr[i]);  // stream_append_unaligned
}
}  // namespace n001da458

// 001da4d8 (was src/anon/batch_w60.cpp)
namespace n001da4d8 {
// 0x001d9630: definition moved into src/anon/unit_001d7458.cpp

union U16Any { u16 h; s32 i; };
struct Reader1da { u8* base; s32 idx; u32 a; u32 pad; u32 b; };
// Reads the next value from a crowd script stream and offsets it by the base chosen by
// the subtype.
/*TARGET 001da4d8*/
u32 stream_op_by_subtype(Reader1da* s, u16 k) asm("stream_op_by_subtype");
u32 stream_op_by_subtype(Reader1da* s, u16 k) {  // stream_op_by_subtype
    u32 v = ((U16Any*)(s->base + 16 + s->idx * 2))->h;
    s->idx++;
    u32 r;
    switch (k >> 6) {
    case 0: r = s->a; break;
    case 1: r = s->b; break;
    case 2: r = *(u32*)s->a; break;
    case 3: r = (u32)s->base + 16; v *= 2; break;
    default: r = 0; break;
    }
    return r + v;
}
}  // namespace n001da4d8

// 001da558 (was src/anon/batch_w2479_nsa.cpp)
namespace n001da558 {
union BdVal { s32 i; u32 u; f32 f; };
struct BdOpF { u16 code : 4; u16 type : 2; u16 arg : 10; };
struct BdProg { u8 hdr[16]; u16 code[1]; };
union BdOp { u16 raw; BdOpF f; };
struct BdBytes4 { u8 b[4]; };
struct BdVM {
    BdProg* prog;
    s32 pc;
    s32* csp;
};
struct BdFunc { void (*fn)(BdVal*); u32 info; };
typedef void (*BdHook)(BdVM*, s32, void*);
void stream_append_unaligned(BdVM*, BdVal*) asm("stream_append_unaligned");
void popstack_pop_u32(BdVM*, BdVal*) asm("popstack_pop_u32");
u32 stream_op_by_subtype(BdVM*, BdOpF) asm("stream_op_by_subtype");
void memcpy(void*, void*, u32) asm("memcpy");
// memcpy
static inline void BdCopy(void* d, void* s, u32 n) { memcpy(d, s, n); }
f32 to_2f9a38(f32, f32) asm("to_2f9a38");
// fmodf
f32 sinf(f32) asm("sinf");
f32 cosf(f32) asm("cosf");
/*TARGET 001da558*/
// Bytecode interpreter: fetch a 16-bit opcode (code:4 type:2 arg:10) and run it on the VM
// value stack (001da3d8 push, 001da3f8 pop, 001da4d8 operand address); hook runs after every op.
s32 BdExecVM(BdVM* vm, BdFunc** fns, BdHook hook, void* arg) asm("BdExecVM");
// Bytecode interpreter: fetch a 16-bit opcode (code:4 type:2 arg:10) and run it on the VM
// value stack (001da3d8 push, 001da3f8 pop, 001da4d8 operand address); hook runs after every op.
s32 BdExecVM(BdVM* vm, BdFunc** fns, BdHook hook, void* arg)
{
    s32 st = 0;
    BdVal v[4];
    BdVal args[16];
    BdVal tmp;
    s32 off; u32 n;
    do {
        BdOp op;
        op.raw = *(u16*)((u32)vm->prog->code + vm->pc++ * 2);
        switch (op.f.code) {
        case 0:
            switch (op.f.type) {
            case 0:
            case 1:
                stream_append_unaligned(vm, (BdVal*)&vm->prog->code[vm->pc]);
                vm->pc += 2;
                break;
            case 3:
                tmp.u = stream_op_by_subtype(vm, op.f);
                stream_append_unaligned(vm, (BdVal*)tmp.u);
                break;
            case 2:
                tmp.u = stream_op_by_subtype(vm, op.f);
                stream_append_unaligned(vm, &tmp);
                break;
            default:
                st = 5;
                break;
            }
            break;
        case 1:
            tmp.u = stream_op_by_subtype(vm, op.f);
            popstack_pop_u32(vm, (BdVal*)tmp.u);
            break;
        case 2: {
            popstack_pop_u32(vm, &tmp);
            n = vm->prog->code[vm->pc++];
            memcpy((void*)stream_op_by_subtype(vm, op.f), (void*)tmp.u, n);
            break;
        }
        case 3:
            popstack_pop_u32(vm, &tmp);
            tmp.u += vm->prog->code[vm->pc++];
            stream_append_unaligned(vm, (BdVal*)tmp.u);
            break;
        case 4:
            popstack_pop_u32(vm, &v[0]);
            popstack_pop_u32(vm, &tmp);
            if (!op.f.arg) __builtin_memcpy((void*)tmp.u, &v[0], 4);
            else BdCopy((void*)tmp.u, (void*)v[0].u, op.f.arg);
            break;
        case 5:
            popstack_pop_u32(vm, &v[0]);
            switch (op.f.type) {
            case 0:
                switch (op.f.arg) {
                case 0: v[0].f = (f32)v[0].i; break;
                case 2: v[0].i = -v[0].i; break;
                case 3: v[0].i = ~v[0].i; break;
                case 4: v[0].i = !v[0].i; break;
                case 5: v[0].i = __builtin_abs(v[0].i); break;
                case 6: v[0].i = v[0].i < 0; break;
                case 7: v[0].i = v[0].i <= 0; break;
                case 8: v[0].i = v[0].i == 0; break;
                case 9: v[0].i = v[0].i != 0; break;
                case 10: v[0].i = v[0].i >= 0; break;
                case 11: v[0].i = v[0].i > 0; break;
                default: st = 5; break;
                }
                break;
            case 1:
                switch (op.f.arg) {
                case 1: v[0].i = (s32)v[0].f; break;
                case 2: v[0].f = -v[0].f; break;
                case 5: v[0].f = __builtin_fabsf(v[0].f); break;
                case 6: v[0].i = v[0].f < 0.0f; break;
                case 7: v[0].i = v[0].f <= 0.0f; break;
                case 8: v[0].i = v[0].f == 0.0f; break;
                case 9: v[0].i = v[0].f != 0.0f; break;
                case 10: v[0].i = v[0].f >= 0.0f; break;
                case 11: v[0].i = v[0].f > 0.0f; break;
                default: st = 5; break;
                }
                break;
            default:
                st = 5;
                break;
            }
            stream_append_unaligned(vm, &v[0]);
            break;
        case 6:
            popstack_pop_u32(vm, &v[1]);
            popstack_pop_u32(vm, &v[0]);
            switch (op.f.type) {
            case 0:
                switch (op.f.arg) {
                case 0: v[0].i = v[0].i + v[1].i; break;
                case 1: v[0].i = v[0].i - v[1].i; break;
                case 2: v[0].i = v[0].i * v[1].i; break;
                case 3: v[0].i = v[0].i / v[1].i; break;
                case 4: v[0].i = v[0].i % v[1].i; break;
                case 5: v[0].i = v[0].i & v[1].i; break;
                case 6: v[0].i = v[0].i | v[1].i; break;
                case 7: v[0].i = v[0].i ^ v[1].i; break;
                case 8: v[0].i = v[0].i << v[1].i; break;
                case 9: v[0].i = v[0].i >> v[1].i; break;
                case 10: v[0].i = v[0].i && v[1].i; break;
                case 11: v[0].i = v[0].i || v[1].i; break;
                }
                break;
            case 1:
                switch (op.f.arg) {
                case 0: v[0].f = v[0].f + v[1].f; break;
                case 1: v[0].f = v[0].f - v[1].f; break;
                case 2: v[0].f = v[0].f * v[1].f; break;
                case 3: v[0].f = v[0].f / v[1].f; break;
                case 4: v[0].f = to_2f9a38(v[0].f, v[1].f); break;
                default: st = 5; break;
                }
                break;
            default:
                st = 5;
                break;
            }
            stream_append_unaligned(vm, &v[0]);
            break;
        case 7:
            off = (s16)vm->prog->code[vm->pc++];
            switch (op.f.arg) {
            case 0:
                vm->pc += off;
                break;
            case 1:
                popstack_pop_u32(vm, &v[0]);
                if (!v[0].i) vm->pc += off;
                break;
            case 2:
                popstack_pop_u32(vm, &v[0]);
                if (v[0].i) vm->pc += off;
                break;
            default:
                st = 5;
                break;
            }
            break;
        case 11: {
            u32 n = op.f.arg;
            *(BdBytes4*)&off = *(BdBytes4*)&vm->prog->code[vm->pc];
            vm->pc += 2;
            vm->csp += n;
            vm->csp[-1] = vm->pc;
            vm->csp[-2] = n;
            vm->pc += off;
            break;
        }
        case 8: {
            u32 n = op.f.arg;
            off = (s16)vm->prog->code[vm->pc++];
            vm->csp += n;
            vm->csp[-1] = vm->pc;
            vm->csp[-2] = n;
            vm->pc += off;
            break;
        }
        case 9:
            switch (op.f.arg) {
            case 0: st = 1; break;
            case 1: st = 2; break;
            case 2: {
                s32* csp = vm->csp;
                vm->pc = csp[-1];
                n = csp[-2]; vm->csp = csp - n;
                if (!vm->pc) st = 3;
                break;
            }
            case 3:
                popstack_pop_u32(vm, &v[0]);
                break;
            case 5:
                popstack_pop_u32(vm, &v[0]);
                stream_append_unaligned(vm, &v[0]);
                stream_append_unaligned(vm, &v[0]);
                break;
            case 6:
                popstack_pop_u32(vm, &v[0]);
                v[0].f = sinf(to_2f9a38(v[0].f + 3.1415925f, 6.283185f) - 3.1415925f);
                stream_append_unaligned(vm, &v[0]);
                break;
            case 7:
                popstack_pop_u32(vm, &v[0]);
                v[0].f = cosf(to_2f9a38(v[0].f + 3.1415925f, 6.283185f) - 3.1415925f);
                stream_append_unaligned(vm, &v[0]);
                break;
            case 8:
                popstack_pop_u32(vm, &v[0]);
                v[0].f = to_2f9a38(v[0].f * 3.1415925f / 180.0f + 3.1415925f, 6.283185f) - 3.1415925f;
                stream_append_unaligned(vm, &v[0]);
                break;
            case 9:
                popstack_pop_u32(vm, &v[0]);
                v[0].f = v[0].f * 180.0f / 3.1415925f;
                stream_append_unaligned(vm, &v[0]);
                break;
            default:
                st = 5;
                break;
            }
            break;
        case 10: {
            BdFunc* f = fns[op.f.arg]; f += vm->prog->code[vm->pc++];
            s32 i = (u16)f->info; for (i--; i >= 0; i--) popstack_pop_u32(vm, &args[i]);
            f->fn(args);
            if (f->info & 0x40000000) stream_append_unaligned(vm, args);
            break;
        }
        default:
            st = 5;
            break;
        }
        if (hook) hook(vm, st, arg);
    } while (!st);
    return st;
}
}  // namespace n001da558

// 001daef8 (was src/anon/batch_w1881_nsa.cpp)
namespace n001daef8 {
struct QV1881 {
    f32 x, y, z, w;
    QV1881() {}
    QV1881(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }
    QV1881& operator=(const QV1881& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct QM1881 {
    QV1881 r[4];
    QM1881& operator=(const QM1881& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)" : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
        return *this;
    }
    // VU0 orthonormal matrix inverse (hand-written VU0 macro sequence)
    void invOrtho() {
        asm volatile("lq $8, 0(%0)\n\tlq $9, 16(%0)\n\tlq $10, 32(%0)\n\tqmfc2 $11, $vf0\n\tlqc2 $vf4, 48(%0)\n\t"
            "pextlw $12, $9, $8\n\tpextuw $13, $9, $8\n\tpextlw $14, $11, $10\n\tpextuw $15, $11, $10\n\t"
            "pcpyld $8, $14, $12\n\tpcpyud $9, $12, $14\n\tpcpyld $10, $15, $13\n\t"
            "qmtc2 $8, $vf1\n\tqmtc2 $9, $vf2\n\tqmtc2 $10, $vf3\n\t"
            "vmulax.xyz ACC, $vf1, $vf4x\n\tvmadday.xyz ACC, $vf2, $vf4y\n\tvmaddz.xyz $vf4, $vf3, $vf4z\n\tvsub.xyz $vf4, $vf0, $vf4\n\t"
            "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsqc2 $vf4, 48(%0)" : : "r"(this) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
    }
} __attribute__((aligned(16)));
struct Src1881 { u8 pad[4]; f32 p[3]; f32 q[3]; u8 pad2[4]; f32 rot; };
struct Obj1881 { void* vt; u8 pad[12]; QM1881 m; QV1881 v; u8 pad2[8]; u32 f68; Src1881* src; };
extern u8 D_00352a20[] asm("D_00352a20");
static inline __attribute__((always_inline)) void initv1881(QV1881* v, f32 a, f32 b, f32 c, f32 d) {
    v->x = a;
    v->w = d;
    v->z = c;
    v->y = b;
}
void fmatrix_set_identity(QM1881*) asm("fmatrix_set_identity");
QM1881* func_0011b720(QM1881*, f32) asm("func_0011b720");
// Zone object constructor: stores its source data, size and the matrix built from the
// source position and rotation.
/*TARGET 001daef8*/
void YS__ZONE__ZONE(Obj1881* o, Src1881* s) asm("YS__ZONE__ZONE");
void YS__ZONE__ZONE(Obj1881* o, Src1881* s) {
    *(u32*)o = (u32)D_00352a20;
    initv1881(&o->v, s->q[0], s->q[1], s->q[2], 0.0f);
    o->f68 = 0;
    o->src = s;
    QV1881 t(s->p[0], s->p[1], s->p[2], 0.0f);
    fmatrix_set_identity(&o->m);
    o->m = *func_0011b720(&o->m, -s->rot);
    o->m.r[3] = t;
    o->m.r[3].w = 1.0f;
    o->m.invOrtho();
}
}  // namespace n001daef8

// 001db048 (was gap)
namespace n001daef8 {
// C1/C2 twin of 0x1daef8
void gap_001db048(Obj1881* o, Src1881* s) asm("gap_001db048");
void gap_001db048(Obj1881* o, Src1881* s) {
    *(u32*)o = (u32)D_00352a20;
    initv1881(&o->v, s->q[0], s->q[1], s->q[2], 0.0f);
    o->f68 = 0;
    o->src = s;
    QV1881 t(s->p[0], s->p[1], s->p[2], 0.0f);
    fmatrix_set_identity(&o->m);
    o->m = *func_0011b720(&o->m, -s->rot);
    o->m.r[3] = t;
    o->m.r[3].w = 1.0f;
    o->m.invOrtho();
}
}  // namespace n001daef8

// 001db198 (was src/anon/batch_w38.cpp)
namespace n001db198 {
// 0x001d59b0: definition moved into src/anon/unit_001d4f40.cpp

s32 player_exists_and_can_control(void*, s32) asm("player_exists_and_can_control");
s32 YS__ZONE__is_jump(void*) asm("YS__ZONE__is_jump");
// Returns 1 if a zone allows jump kind `n` (kind 0 always, kinds 1 and 2 only when the
// player can control and the zone is a jump zone).
/*TARGET 001db198*/
s32 YS__ZONE__check_jump_kind(void* p, s32 n) asm("YS__ZONE__check_jump_kind");
s32 YS__ZONE__check_jump_kind(void* p, s32 n) {
    switch (n) {
    case 0:
        return 1;
    case 1:
    case 2: {
        s32 r = 0;
        if (player_exists_and_can_control(p, n) && YS__ZONE__is_jump(p)) r = 1;
        return r;
    }
    }
    return 0;
}
}  // namespace n001db198

// 001db200 (was src/anon/tiny_auto80_queue.cpp)
namespace n001db200 {
u32 YS__OBJ__can_control(...) asm("YS__OBJ__can_control");
// 0x0018ffb8: definition moved into src/anon/unit_0018f140.cpp

extern "C" u32 YS__OBJ__is_exist(...) asm("YS__OBJ__is_exist");
// 001919d0: moved to src/yasui/libys/status.cpp

extern u8 ys_player asm("ys_player");
// Returns whether the player exists and can be controlled.
/*TARGET 001db200*/
u32 player_exists_and_can_control() asm("_Z29player_exists_and_can_controlv");
u32 player_exists_and_can_control() {
    u32 s0 = *(u32*)&ys_player;
    u32 result = 0;
    if (YS__OBJ__is_exist(s0) != 0) {
        result = (u32)(YS__OBJ__can_control(s0) != 0);  // vtable_call_slot64_flags
    }
    return result;
}
}  // namespace n001db200

// 001db250 (was src/anon/batch_w209.cpp)
namespace n001db250 {
// 001a8450: moved to src/anon/unit_001a82f0.cpp

// --- 001db250
extern u8* ys_player asm("ys_player");
extern void func_0017d0e8(void* out, f32 f) asm("func_0017d0e8");
extern void YS__OBJ__is_jump_area(void* a, void* b) asm("YS__OBJ__is_jump_area");
// Zone: checks the player against the jump area, using a direction built from the zone's angle
// (minus 90 degrees).
/*TARGET 001db250*/
void YS__ZONE__is_jump(u8* a) asm("YS__ZONE__is_jump");
void YS__ZONE__is_jump(u8* a) {
    u8 tmp[16] __attribute__((aligned(16)));
    f32 f = ((YsZone1d9*)a)->field_6c->field_20;
    func_0017d0e8(tmp, -1.5707964f - f);
    YS__OBJ__is_jump_area(ys_player, tmp);
}
}  // namespace n001db250

// 001db298 (was src/anon/batch_w83.cpp)
namespace n001db298 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct Vec4 {
    f32 x, y, z, w;
    Vec4() {}
    Vec4(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }
    Vec4(const Vec4& o) { QCOPY(this, &o); }
    Vec4& operator=(const Vec4& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
// 0x001d6790: definition moved into src/anon/unit_001d63a8.cpp

// r = m * v (4x4 matrix at m, column vectors), via VU0.
static inline Vec4 xform(const void* m, const Vec4& v) {
    Vec4 r;
    asm volatile(
        "lqc2 $vf5, 0(%1)\n\t"
        "lqc2 $vf1, 0(%2)\n\t"
        "lqc2 $vf2, 16(%2)\n\t"
        "lqc2 $vf3, 32(%2)\n\t"
        "lqc2 $vf4, 48(%2)\n\t"
        "vmulax.xyzw ACC, $vf1, $vf5x\n\t"
        "vmadday.xyzw ACC, $vf2, $vf5y\n\t"
        "vmaddaz.xyzw ACC, $vf3, $vf5z\n\t"
        "vmaddw.xyzw $vf5, $vf4, $vf5w\n\t"
        "sqc2 $vf5, 0(%0)"
        : : "r"(&r), "r"(&v), "r"(m) : "memory");
    return r;
}
struct XBox { u8 pad[16]; f32 m[16]; f32 ex, ey, ez; };
/*TARGET 001db298*/
// Is point inside the box's local half-extents after transforming by its matrix?
bool YS__ZONE_BOX__is_in(XBox* p, const Vec4* in) asm("YS__ZONE_BOX__is_in");
// Is point inside the box's local half-extents after transforming by its matrix?
bool YS__ZONE_BOX__is_in(XBox* p, const Vec4* in) {
    Vec4 v;
    v = *in;
    v.w = 1.0f;
    v = xform(p->m, v);
    bool r = false;
    if (-p->ex <= v.x && v.x <= p->ex && -p->ey <= v.y && v.y <= p->ey && -p->ez <= v.z && v.z <= p->ez) r = true;
    return r;
}
}  // namespace n001db298

// 001db368 (was src/anon/batch_w85.cpp)
namespace n001db368 {
// 128-bit vector with the engine's self-checking quadword copy
struct Vec4 {
    f32 x, y, z, w;
    Vec4& operator=(const Vec4& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline void vu_mulmv(void* out, const void* m, const void* v) {
    asm volatile("lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\t"
                 "vmulax.xyzw ACC, $vf1, $vf5x\n\tvmadday.xyzw ACC, $vf2, $vf5y\n\tvmaddaz.xyzw ACC, $vf3, $vf5z\n\tvmaddw.xyzw $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)"
                 : : "r"(out), "r"(m), "r"(v) : "memory");
}
/*TARGET 001db368*/
// 001a2910: moved to src/anon/unit_001a28f8.cpp

// transforms a point into the volume's space and tests it against the ellipse/height bounds
s32 YS__ZONE_CYLINDER__is_in(u8* o, const Vec4* in) asm("YS__ZONE_CYLINDER__is_in");
// 001a2910: moved to src/anon/unit_001a28f8.cpp

// transforms a point into the volume's space and tests it against the ellipse/height bounds
s32 YS__ZONE_CYLINDER__is_in(u8* o, const Vec4* in) {
    YsZoneCylinder1d9* c = (YsZoneCylinder1d9*)o;
    Vec4 v;
    Vec4 t;
    f32 one;
    s32 r;
    v = *in;
    one = 1.0f;
    v.w = one;
    vu_mulmv(&t, c->matrix, &v);
    v = t;
    r = 0;
    if (!(v.y < -c->ey) && !(c->ey < v.y)) {
        r = 1;
        v.x = v.x / c->ex;
        v.z = v.z / c->ez;
        if (!(v.x * v.x + v.z * v.z <= one)) r = 0;
    }
    return r;
}
}  // namespace n001db368

// 001db440 (was src/anon/batch_w84.cpp)
namespace n001db440 {
void* func_001050d8(u32) asm("func_001050d8");
void* YS__ZONE__ZONE(void*, void*) asm("YS__ZONE__ZONE");
extern void* ys_zone_box_vtable[] asm("ys_zone_box_vtable");
extern void* ys_zone_infinity_vtable[] asm("ys_zone_infinity_vtable");
extern void* ys_zone_cylinder_vtable[] asm("ys_zone_cylinder_vtable");
// Creates the event object matching the record type.
struct W84Ev {
    void** vt;
    u8 pad[108];
    static void* operator new(unsigned int n) { return func_001050d8(n); }
    W84Ev(u16* p) { YS__ZONE__ZONE(this, p); }
};
struct W84Ev0 : W84Ev { W84Ev0(u16* p) : W84Ev(p) { vt = ys_zone_box_vtable; } };
struct W84Ev1 : W84Ev { W84Ev1(u16* p) : W84Ev(p) { vt = ys_zone_infinity_vtable; } };
struct W84Ev2 : W84Ev { W84Ev2(u16* p) : W84Ev(p) { vt = ys_zone_cylinder_vtable; } };
/*TARGET 001db440*/
// 0x00272938: definition moved into src/anon/unit_00271e08.cpp


W84Ev* YS__ZONE__Create(u16* p) asm("YS__ZONE__Create");
// 0x00272938: definition moved into src/anon/unit_00271e08.cpp


W84Ev* YS__ZONE__Create(u16* p) {
    switch (*p) {
    case 0: return new W84Ev0(p);
    case 1: return new W84Ev1(p);
    case 2: return new W84Ev2(p);
    }
    return 0;
}
}  // namespace n001db440

// 001db510 (was src/anon/batch_w1770.cpp)
namespace n001db510 {
#define QC1770(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QV1770 {
    f32 x, y, z, w;
    QV1770() {}
    QV1770(const QV1770& o) { QC1770(this, &o); }
    QV1770& operator=(const QV1770& o) { if (this != &o) QC1770(this, &o); return *this; }
} __attribute__((aligned(16)));
struct QM1770 {
    QV1770 r[4];
    QV1770 operator*(const QV1770& v) const {
        QV1770 o;
        asm volatile("lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)" : : "r"(&o), "r"(this), "r"(&v) : "memory");
        return o;
    }
} __attribute__((aligned(16)));
struct Ob1770 { u8 pad[16]; QM1770 m; f32 f50; };
// Returns where a point lies along the zone box, from 0 at one side to 1 at the other.
/*TARGET 001db510*/
f32 YS__ZONE__get_box_ratio(Ob1770* o, const QV1770* p) asm("YS__ZONE__get_box_ratio");
f32 YS__ZONE__get_box_ratio(Ob1770* o, const QV1770* p) {
    QV1770 v;
    v = *p;
    v.w = 1.0f;
    v = o->m * v;
    return (v.x + o->f50) / (o->f50 + o->f50);
}
}  // namespace n001db510

// 001db598 (was src/anon/tiny.cpp)
namespace n001db598 {
/*TARGET 001db598*/
// 0x001d7eb8: definition moved into src/anon/unit_001d7458.cpp

void sys_table_set_enmp(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z18sys_table_set_enmpjjjj");
// 0x001d7eb8: definition moved into src/anon/unit_001d7458.cpp

extern u8 sys_enmp asm("sys_enmp");
void sys_table_set_enmp(u32 a0, u32 a1, u32 a2, u32 a3) {
    *(u32*)((u32)&sys_enmp) = (u32)a0;
}
}  // namespace n001db598

// 001db5a8 (was src/anon/batch_w39.cpp)
namespace n001db5a8 {
// A local of this type keeps gcc from turning the final call into a sibling call.
struct NoTail { ~NoTail() {} };
// 0x001d6e60: definition moved into src/anon/unit_001d68e0.cpp

// --- 001db5a8
struct S1db { u32 a; u32 n; u8 data[1]; };
extern S1db* sys_enmp asm("sys_enmp");
extern char D_00321b28[] asm("D_00321b28");
int bsearch(int, void*, u32, int, const char*) asm("bsearch");
// Finds the enemy parameters for an id, using entry 69 if it is missing.
/*TARGET 001db5a8*/
void YS__ENEMYPARAM__Get(int id) asm("YS__ENEMYPARAM__Get");
void YS__ENEMYPARAM__Get(int id) {
    NoTail nt;
    if (!bsearch(id, sys_enmp->data, sys_enmp->n, 92, D_00321b28))
        bsearch(69, sys_enmp->data, sys_enmp->n, 92, D_00321b28);
}
}  // namespace n001db5a8

// 001db610 (was src/anon/auto80_199_queue.cpp)
namespace n001db610 {
// Code list entry: a u16 code (0 ends the list) and the entry's size in words.
struct CodeEnt { u16 code; u16 nwords; };
// Walks a list of script codes `a0` and calls `a1` on each code with `a2`. Returns the
// result of the walk.
/*TARGET 001db610*/
u32 ys_code_list_each(u32 a0, Func_001db610_cb a1, u32 a2) asm("_Z17ys_code_list_eachjPFjjjEj");
u32 ys_code_list_each(u32 a0, Func_001db610_cb a1, u32 a2) {
    u32 s0 = a0;
    u32 s1 = a2;
    Func_001db610_cb s2 = a1;
    u32 ret;

    if (((CodeEnt*)s0)->code == 0) {
        goto L_zero;
    }

    while (1) {
        u32 v0 = s2(s0, s1);
        u32 t7 = ((CodeEnt*)s0)->nwords;
        t7 = t7 << 2;
        t7 = func_001db610_add(s0, t7);
        s0 = t7 + 4;
        if (v0 == 0) {
            ret = s0;
            goto L_ret;
        }
        t7 = ((CodeEnt*)(t7 + 4))->code;
        if (t7 == 0) {
            goto L_zero;
        }
    }

L_zero:
    ret = 0;

L_ret:
    return ret;
}
}  // namespace n001db610

// 001db688 (was src/anon/batch_w8009_nsa.cpp)
namespace n001db688 {
typedef struct W8009AlVt { u8* (*alloc)(struct W8009Al*, s32, s32); } W8009AlVt;
struct W8009Al { W8009AlVt* vt; };
extern u8 ys_sizeblock_vtable[] asm("ys_sizeblock_vtable");
struct W8009Pool {
    void* vt;
    W8009Al* al;
    s32 p8;
    u8* buf;
    u8* end;
    const s32 sz;
    const s32 cnt;
    static void* operator new(unsigned int, void* p) { return p; }
    inline W8009Pool(W8009Al* a, s32 s, s32 c)
        : vt(ys_sizeblock_vtable), al(a), buf(a->vt->alloc(a, (s + 4) * c, 0)), end(buf + s * c), sz(s), cnt(c) {}
};
void index_pool_reset(W8009Pool*) asm("index_pool_reset");
/*TARGET 001db688*/
void index_pool_init(W8009Pool* p, W8009Al* a, s32 sz, s32 cnt) asm("index_pool_init");
void index_pool_init(W8009Pool* p, W8009Al* a, s32 sz, s32 cnt) {
    new (p) W8009Pool(a, sz, cnt);
    index_pool_reset(p);
}
}  // namespace n001db688

// 001db710 (was src/anon/batch_w8009_nsa.cpp)
namespace n001db710 {
typedef struct W8009AlVt { u8* (*alloc)(struct W8009Al*, s32, s32); } W8009AlVt;
struct W8009Al { W8009AlVt* vt; };
extern u8 ys_sizeblock_vtable[] asm("ys_sizeblock_vtable");
struct W8009Pool {
    void* vt;
    W8009Al* al;
    s32 p8;
    u8* buf;
    u8* end;
    const s32 sz;
    const s32 cnt;
    static void* operator new(unsigned int, void* p) { return p; }
    inline W8009Pool(W8009Al* a, s32 s, s32 c)
        : vt(ys_sizeblock_vtable), al(a), buf(a->vt->alloc(a, (s + 4) * c, 0)), end(buf + s * c), sz(s), cnt(c) {}
};
void index_pool_reset(W8009Pool*) asm("index_pool_reset");
/*TARGET 001db710*/
void index_pool_init_b(W8009Pool* p, W8009Al* a, s32 sz, s32 cnt) asm("index_pool_init_b");
void index_pool_init_b(W8009Pool* p, W8009Al* a, s32 sz, s32 cnt) {
    new (p) W8009Pool(a, sz, cnt);
    index_pool_reset(p);
}
}  // namespace n001db710

// 001db798 (was gap)
// shared by the functions below (was copied into each namespace)
struct VObj1db7d0;
struct S1db7d0;
struct VObj1db7d0 { void** vt; };
struct S1db7d0 { void* vt; VObj1db7d0* o; u32 p8; u32 c; };

namespace n001db798 {
extern void* ys_sizeblock_vtable asm("ys_sizeblock_vtable");
// twin of 0x1db7d0
void gap_001db798(S1db7d0* s) asm("gap_001db798");
void gap_001db798(S1db7d0* s) {
    s->vt = &ys_sizeblock_vtable;
    VObj1db7d0* o = s->o;
    ((void (*)(VObj1db7d0*, u32))o->vt[1])(o, s->c);
}
}  // namespace n001db798

// 001db7d0 (was src/anon/batch_w1733_nsa.cpp)
namespace n001db7d0 {
extern void* ys_sizeblock_vtable asm("ys_sizeblock_vtable");
// Size block destructor: frees its child data through the owner.
/*TARGET 001db7d0*/
void YS__SIZEBLOCK__dtor(S1db7d0* s) asm("YS__SIZEBLOCK__dtor");
void YS__SIZEBLOCK__dtor(S1db7d0* s) {
    s->vt = &ys_sizeblock_vtable;
    VObj1db7d0* o = s->o;
    ((void (*)(VObj1db7d0*, u32))o->vt[1])(o, s->c);
}
}  // namespace n001db7d0

// 001db808 (was src/anon/batch_wcx2_nsa.cpp)
namespace n001db808 {
struct Obj1db808 { void** vt; };
struct B1db808 { void* vt; Obj1db808* o; u32 p8; s32 c; };
typedef void (*Fn1db808)(Obj1db808*, s32);
void func_00106420(void*) asm("func_00106420");
extern void* ys_sizeblock_vtable asm("ys_sizeblock_vtable");
// Size block destructor: frees its child data through the owner, then frees itself.
/*TARGET 001db808*/
void YS__SIZEBLOCK__dtor_delete(B1db808* b) asm("YS__SIZEBLOCK__dtor_delete");
void YS__SIZEBLOCK__dtor_delete(B1db808* b) {
    b->vt = &ys_sizeblock_vtable;
    Obj1db808* o = b->o;
    ((Fn1db808)o->vt[1])(o, b->c);
    func_00106420(b);
}
}  // namespace n001db808

// 001db850 (was src/anon/batch_w21.cpp)
namespace n001db850 {
/*TARGET 001db850*/
// 0x001d7e00: definition moved into src/anon/unit_001d7458.cpp

// Fill the index table with 0..n-1 and reset the count.
void index_pool_reset(u8* p) asm("index_pool_reset");
// 0x001d7e00: definition moved into src/anon/unit_001d7458.cpp

// Fill the index table with 0..n-1 and reset the count.
void index_pool_reset(u8* p) {
    s32 i;
    IndexPool1d9* q = (IndexPool1d9*)p;
    for (i = 0; i < q->capacity; i++) q->indices[i] = i;
    q->count = q->capacity;
}
}  // namespace n001db850

// 001db888 (was src/anon/batch_w7.cpp)
namespace n001db888 {
/*TARGET 001db888*/
// 0x001c90c0: definition moved into src/anon/unit_001c8e80.cpp

// 001cd520: moved to src/anon/unit_001cd078.cpp

// Pops one entry: --count; return base + scale * table[count].
s32 YS__SIZEBLOCK__alloc(s32* a0) asm("YS__SIZEBLOCK__alloc");
// 0x001c90c0: definition moved into src/anon/unit_001c8e80.cpp

// 001cd520: moved to src/anon/unit_001cd078.cpp

// Pops one entry: --count; return base + scale * table[count].
s32 YS__SIZEBLOCK__alloc(s32* a0) {  // record_index_calc
    a0[2]--;
    return a0[3] + a0[5] * ((s32*)a0[4])[a0[2]];
}
}  // namespace n001db888

// 001db8b8 (was src/anon/batch_w2029.cpp)
namespace n001db8b8 {
struct W2029_Q { int a, b; int n; int base; u32* arr; u32 div; };
// Puts an index back into an index pool.
/*TARGET 001db8b8*/
void index_pool_free(W2029_Q* q, int v) asm("index_pool_free");
void index_pool_free(W2029_Q* q, int v) {
    int n = q->n;
    u32 r = (u32)(v - q->base) / q->div;
    q->arr[n] = r;
    q->n = n + 1;
}
}  // namespace n001db8b8

// 001db8f8 (was src/anon/batch_w29.cpp)
namespace n001db8f8 {
void YS__CROWDOBJ__CROWDOBJ_base(u8* p, u32 a, u32 b, u32 c) asm("_Z27YS__CROWDOBJ__CROWDOBJ_basejjjj");
void YS__MASSOBJ__MASSOBJ_base(u8*, u32, u32, u32, u32, u32, u32) asm("YS__MASSOBJ__MASSOBJ_base");
extern u8 ys_crowdobj_vtable[] asm("ys_crowdobj_vtable");
/*TARGET 001db8f8*/
// 0x001d9228: definition moved into src/anon/unit_001d7458.cpp

void YS__CROWDOBJ__CROWDOBJ_base(u8* p, u32 a, u32 b, u32 c) asm("_Z27YS__CROWDOBJ__CROWDOBJ_basejjjj");
// 0x001d9228: definition moved into src/anon/unit_001d7458.cpp

void YS__CROWDOBJ__CROWDOBJ_base(u8* p, u32 a, u32 b, u32 c) {
    YsCrowdObj1d9* o = (YsCrowdObj1d9*)p;
    YS__MASSOBJ__MASSOBJ_base(p, a, b, 0, 0, 96, c);
    o->flags_588 |= 0x10000000;
    o->child_count = 0;
    o->vtbl = ys_crowdobj_vtable;
}
}  // namespace n001db8f8

// 001db950 (was src/anon/batch_w30.cpp)
namespace n001db950 {
void YS__MASSOBJ__MASSOBJ_base(void*, u32, u32, u32, u32, u32, u32) asm("YS__MASSOBJ__MASSOBJ_base");
extern u8 ys_crowdobj_vtable[] asm("ys_crowdobj_vtable");
/*TARGET 001db950*/
// 0x001d4ef0: definition moved into src/anon/unit_001d3c08.cpp

void YS__CROWDOBJ__CROWDOBJ(u8* p, u32 a, u32 b, u32 c) asm("YS__CROWDOBJ__CROWDOBJ");
// 0x001d4ef0: definition moved into src/anon/unit_001d3c08.cpp

void YS__CROWDOBJ__CROWDOBJ(u8* p, u32 a, u32 b, u32 c) {
    YsCrowdObj1d9* o = (YsCrowdObj1d9*)p;
    YS__MASSOBJ__MASSOBJ_base(p, a, b, 0, 0, 96, c);
    o->child_count = 0;
    o->flags_588 |= 0x10000000;
    o->vtbl = ys_crowdobj_vtable;
}
}  // namespace n001db950

// 001db9a8 (was src/anon/batch_w41.cpp)
namespace n001db9a8 {
// 0x001d9320: definition moved into src/anon/unit_001d7458.cpp

u32 YS__CROWDOBJ__Search(u32, u32, u32) asm("YS__CROWDOBJ__Search");
u32 func_001050d8(u32) asm("func_001050d8");
void YS__CROWDOBJ__CROWDOBJ(u32, u32, u32, u32) asm("YS__CROWDOBJ__CROWDOBJ");
static inline u32 w41Create(u32 a, u32 b, u32 c) {
    u32 p = func_001050d8(sizeof(YsCrowdObj1d9));
    YS__CROWDOBJ__CROWDOBJ(p, a, b, c);
    return p;
}
// Returns the crowd object that matches, creating it if it does not exist.
/*TARGET 001db9a8*/
u32 YS__CROWDOBJ__Create(u32 a, u32 b, u32 c) asm("YS__CROWDOBJ__Create");
u32 YS__CROWDOBJ__Create(u32 a, u32 b, u32 c) {
    u32 r = YS__CROWDOBJ__Search(a, b, c);
    if (!r) return w41Create(a, b, c);
    return r;
}
}  // namespace n001db9a8

// 001dba18 (was src/anon/batch_w43.cpp)
namespace n001dba18 {
u8* YS__OBJ__Each(u8*) asm("YS__OBJ__Each");
/*TARGET 001dba18*/
// 0x001d5370: definition moved into src/anon/unit_001d4f40.cpp

u8* YS__CROWDOBJ__Search(u32 id) asm("YS__CROWDOBJ__Search");
// 0x001d5370: definition moved into src/anon/unit_001d4f40.cpp

u8* YS__CROWDOBJ__Search(u32 id) {
    u8* v = 0;
    while ((v = YS__OBJ__Each(v)) != 0) {
        if (!(((YsCrowdObj1d9*)v)->flags_588 & 0x10000000)) continue;
        if (((YsCrowdObj1d9*)v)->id == id) return v;
    }
    return 0;
}
}  // namespace n001dba18

// 001dba88 (was src/anon/tiny_leaf.cpp)
namespace n001dba88 {
/*TARGET 001dba88*/
// 0x001d96e8: definition moved into src/anon/unit_001d7458.cpp

void YS__CROWDOBJ__inc_child(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23YS__CROWDOBJ__inc_childjjjj");
// 0x001d96e8: definition moved into src/anon/unit_001d7458.cpp

void YS__CROWDOBJ__inc_child(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r15 = 0u;
    r15 = ((YsCrowdObj1d9*)r4)->child_count;
    r15 = (u32)((s32)r15 + (1));
    ((YsCrowdObj1d9*)r4)->child_count = r15;
}
}  // namespace n001dba88

// 001dba98 (was src/anon/batch_w11.cpp)
namespace n001dba98 {
typedef void (*VFn)(void*);
// Crowd object: counts a child as gone and runs the empty handler when none are left.
/*TARGET 001dba98*/
void YS__CROWDOBJ__dec_child(u8* p) asm("YS__CROWDOBJ__dec_child");
void YS__CROWDOBJ__dec_child(u8* p) {
    YsCrowdObj1d9* o = (YsCrowdObj1d9*)p;
    s32 n = o->child_count - 1;
    o->child_count = n;
    if (n == 0) (*(VFn*)(o->vtbl + 32))(p);
}
}  // namespace n001dba98

// 001dbad0 (was src/anon/batch_w40.cpp)
namespace n001dbad0 {
// 0x001d87b8: definition moved into src/anon/unit_001d7458.cpp

s32 YS__OBJ__is_exist(u32) asm("YS__OBJ__is_exist");
u8* YS__OBJ__get_pos(u32) asm("YS__OBJ__get_pos");
// obj_get_attach_or_alt
void YS__CROWDEFFECT__PreExec(void) asm("YS__CROWDEFFECT__PreExec");
void func_001c2578(u32) asm("func_001c2578");
extern u32 ys_player asm("ys_player");
extern u8 ys_crowdobj_player_pos[] asm("ys_crowdobj_player_pos");
// Crowd object per frame: stores the player position and runs the crowd effects.
/*TARGET 001dbad0*/
void YS__CROWDOBJ___OVR_exec(u32 a) asm("YS__CROWDOBJ___OVR_exec");
void YS__CROWDOBJ___OVR_exec(u32 a) {
    if (YS__OBJ__is_exist(ys_player)) {
        u8* v = YS__OBJ__get_pos(ys_player);  // obj_get_attach_or_alt
        if (v != ys_crowdobj_player_pos)
            asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(ys_crowdobj_player_pos), "r"(v) : "$8", "memory");
    }
    YS__CROWDEFFECT__PreExec();
    func_001c2578(a);
}
}  // namespace n001dbad0

// 001dbb38 (was src/anon/batch_w31.cpp)
namespace n001dbb38 {
typedef void (*VFn)(void*);
void* YS__ENEMY__Each(void*) asm("YS__ENEMY__Each");
int func_0019c410(void*) asm("func_0019c410");
// Crowd: makes the first enemy that passes a check leave.
/*TARGET 001dbb38*/
void YS__CROWDOBJ__LeaveSomebody(void) asm("YS__CROWDOBJ__LeaveSomebody");
void YS__CROWDOBJ__LeaveSomebody(void) {
    void* o = 0;
    while ((o = YS__ENEMY__Each(o)) != 0) {
        if (func_0019c410(o)) {
            (*(VFn*)(*(u8**)o + 32))(o);
            return;
        }
    }
}
}  // namespace n001dbb38

// 001dbb98 (was src/anon/batch_w1664.cpp)
namespace n001dbb98 {
// 0x001ae4b8: definition moved into src/anon/unit_001ada38.cpp
void unit_001d9d00__static_init_and_destroy(u32, u32, u32, u32) asm("_Z38unit_001d9d00__static_init_and_destroyjjjj");
/*TARGET 001dbb98*/
void unit_001d9d00__static_init_and_destroy(u32, u32, u32, u32) asm("_Z38unit_001d9d00__static_init_and_destroyjjjj");
void unit_001d9d00__static_init_and_destroy(u32, u32, u32, u32) {}
}  // namespace n001dbb98

// 001dbba0 (was src/anon/tiny_wrappers_more.cpp)
namespace n001dbba0 {
u32 unit_001d9d00__static_init_and_destroy(u32, u32, u32, u32) asm("_Z38unit_001d9d00__static_init_and_destroyjjjj");
/*TARGET 001dbba0*/
u32 unit_001d9d00__static_init(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z26unit_001d9d00__static_initjjjj");
u32 unit_001d9d00__static_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    return unit_001d9d00__static_init_and_destroy(0x00000001u, 0x0000ffffu, a2, a3);
}
}  // namespace n001dbba0

// 001dbbc0 (was gap)
namespace n001dbbc0 {
u32 unit_001d9d00__static_init_and_destroy(u32, u32, u32, u32) asm("_Z38unit_001d9d00__static_init_and_destroyjjjj");
u32 gap_001dbbc0(u32 a0, u32 a1, u32 a2, u32 a3) asm("gap_001dbbc0");
u32 gap_001dbbc0(u32 a0, u32 a1, u32 a2, u32 a3) {
    return unit_001d9d00__static_init_and_destroy(0x00000000u, 0x0000ffffu, a2, a3);
}
}  // namespace n001dbbc0

