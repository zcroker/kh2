#include "../common/types.h"

struct QE { u8 pad[1312]; s32 a; s32 b; u8 pad2[8]; };
struct Q { s32 head; s32 tail; u8 pad[8]; QE e[8]; };
struct QG { u8 pad[48]; Q q; };

// singly linked list node / list header (next at +24)
struct Lnk { u32 f0; u32 f4; u32 f8; u32 f12; f32 f16; void* f20; struct Lnk* next; };
struct LList { Lnk* head; Lnk* tail; };

// singly linked list node / list header (next at +20)
struct Lnk2 { u32 f0; u32 f4; u8 pad[12]; struct Lnk2* next; };
struct LList2 { Lnk2* head; Lnk2* tail; };

struct BF { u32 f0; u32 flag : 1; };
struct Tk { u32 f0; s32 id; };
struct E16 { s32 id; u32 flag : 1; u32 pad[2]; };

typedef void (*VFn)(u8*);
typedef void (*VFn3)(u8*, u32, u32);

extern "C" {
u8* func_00132c68(u8*);
s32 kn__TEXAnmWork__getSequenceNo(u8*, u32, u32);
void func_001391c8(u32, u32, u32);
void dk__Sprite__initWork(u32);
void dk__Sprite__initSqd(u32, u32, u32, u32);
s32 dk__OcclusionFrustum__culling(u8*, u32);
u32 func_0016cf00(u32, u32, u32, u32*, u32);
void func_00177460(u32, u32);
extern u32 D_0034d8a0;
void func_001dc840(u32);
extern f32 D_00349e10;
f32 YS__OBJ__get_jump_height_2(u8*, void*);
void YS__OBJ__prepare_jump(u8*, void*);
void YS__MOTION__start_2(u8*, u32, f32, f32);
u32 func_001a97b8(u32, s32);
s32 func_0019a9e0(u8*, u8*);
void func_0019ab80(u8*);
void func_001a1db8(u8*);
u32 YS__DATABUFF__ReadBar(u32);
u8* bar_find_nth(u32, u32, s32);  // entry_array_find_nth
extern u32 D_00350de8;
extern u32 D_01c94040[];
void func_001b08e8(u8*, u32);
void YS__FADE__start(u8*, f32, f32, f32);
void* TASK_MANAGER__create_thread(u32, u32, u32, void*, u32);
Tk* func_00102818_t(u32, u32, u32, void*, u32) asm("TASK_MANAGER__create_thread");
extern s32 D_00350f1c;
extern u32 D_0032b91c;
extern Tk* D_01d48c44;
void YS__ITEMPIC__ReadImageThread(void);
void* func_001050d8(u32);
extern LList D_01d48c80;
s32 func_001c8ab0(void);
extern u32 D_01d49968;
extern u8 D_0032f055;
extern u32 D_00351214;
void YS__SUMMON__EndThread(void);
void func_001c8a70(void);
void obj_init_from_src(u8*, u32, void*, void*);  // obj_init_from_src
void func_001dbd38(void);
void func_001dc010(u8*, u8*);
extern LList2 D_01d9e348;
u8* func_00102788(u32, u32, u32, void*);
void ryj__PAX__ExecTask(void);
void func_001de6d0(void);
void ryj__PAX__WatchTaskFinalizer(void);
void sceVu0UnitMatrix(f32*);  // vu_store_w_splat
void sceVu0MulMatrix(u8*, f32*, u8*);
extern u8* D_01d9e6e0;
extern u8* D_01d9e6e8;
f32 func_00207260(void);
u32 ryj__PAX__each_group(u32, u32, u32);
extern u32 D_0035de84;
extern u32 D_0035de88;
void YS__OBJ__is_valid(u8*);  // list_contains_ptr
u8* func_001058e8(void);
s32 func_00139d78(u8*);
void func_00139510(u8*);
extern u8* D_0035edbc;
extern u8* D_0035f20c;
void func_00288f48(u8*, u32, u32, u32, u32);
void func_0028af18(u8*, u32);
void func_0028b1b0(u8*, u32);
extern u32* D_0035f408;
extern s16* D_0035f400;
extern u8* D_0035f3fc;
void func_00138c10(u8*, s32);
extern u8* D_0035f5e4;
extern s32 D_0035f4d0;
extern E16* D_0035f4d4;
s32 func_00287bc0(s32);
s32 func_0028b040(u32);
extern u32 D_0035f200;
extern u8* D_0035f5ec;
u32 func_002a6368(s32);
s32 func_002944d0(u32);
extern u8* D_0035f60c;
void func_00276a18(void);
void func_00276b10(void);
s32 func_00181500(u32);
u32 func_001c3748(u32, u32);
u8 func_001c3888(u32);
void kn__MotionPrototype0__calcLimitValue(void*, u32, f32, f32);
void Ti__Path__get_current_dir(void*, u32);
extern u8 D_01e2be20[];
void func_00190128(void*);
void Ts__TARGET_SEARCHER__operator_call(u8*, void*, void*, void*, u32, u32, u32);
extern void* D_003486b0[];
extern void* D_00347e60[];
extern void* D_00347f98[];
void func_00239870(u8*);
extern void* D_00363860[];
extern void* D_003637e0[];
u8* func_001a93e8(u8*);
void func_00106ac8(u8*);
void func_001a9350(u8*);

void kn__TEXAnmWork__resetDefaultSequence(u8* a0);  // 0x00132f38: definition moved into src/anon/unit_00131418.cpp

void dk__Sprite__create(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1);  // 0x001386e0: definition moved into src/anon/unit_00138480.cpp

// true if any of the a0+624 entries (stride 80) accepts a1
s32 dk__OctDrawFile__occlusionCulling(u8* a0, u32 a1);  // 0x00146088: definition moved into src/anon/unit_00145600.cpp

void YS__trap_obj_hook(u32* a0);  // 0x00171fa8: definition moved into src/anon/unit_00171e58.cpp

// 00176c68: moved to src/yasui/libys/party.cpp

// 0017c030: moved to src/anon/unit_0017bf40.cpp

// 0017c0a0: moved to src/anon/unit_0017bf40.cpp

// 0017edf0: moved to src/yasui/libys/motion.cpp

void YS__UNIT_GROUP__dead_enemy(BF* a0, u8* a1);  // 0x0019aa00: definition moved into src/anon/unit_00199688.cpp

// add d to the value at +444, clamped to [0, max at +448]; notify when it reaches 0
void func_001a1d50(u8* a0, f32 d);  // 0x001a1d50: definition moved into src/anon/unit_0019fb70.cpp

void YS__LOCALSET__SysInit(void);  // 0x001aeb80: definition moved into src/anon/unit_001ada38.cpp

// 001b0858: moved to src/yasui/libys/lookat.cpp

// start the task for id unless it is invalid or already current
// 001b1e80: moved to src/anon/unit_001b1d20.cpp

// init a node and append it to the global list
// 001b2308: moved to src/anon/unit_001b1d20.cpp

// 0x1c8948: moved to src/yasui/libys/summon.cpp

// 001dbc58: moved to src/anon/unit_001dbbe0.cpp

// init a node from a data block and append it to the global list
void ryj__PAX__init(u32, u32, u32, u32) asm("_Z14ryj__PAX__initjjjj");
void ryj__PAX__init(u32 x0, u32 x1, u32, u32);  // 0x001dddd0: definition moved into src/anon/unit_001ddcf0.cpp

void ryj__PAX__create_tasks(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001de8a8: definition moved into src/anon/unit_001ddcf0.cpp

// scale matrix (clamped) applied to the global transform
void pppChrXSclXYZMatrix(u32 a0, f32* a1);  // 0x001eb228: definition moved into src/anon/unit_001e8ac8.cpp

// random value in about [-n/2, 3n/2)
s8 func_002072a8(u8 n);  // 0x002072a8: definition moved into src/anon/unit_00206be8.cpp

// Hand-written VU0 macro code: d = ftoi4/ftoi0 of (a + b) with an overflow-flag fix-up
void vec2_add_round_pack(void* d, const void* a, const void* b);  // 0x00222790: definition moved into src/anon/unit_00222548.cpp

s32 func_0022c758(void);  // 0022c758: moved to src/sasa/event_layout.cpp (linked unit)

void sa__EVENT__setScale(s32 which, u8* a1, f32 f);  // 0x0022e6b0: definition moved into src/anon/unit_0022d358.cpp

// set bit (a0 * 8 + a1) in a bit array
void Tz__SubMenu__SetNew(s32 a0, s32 a1);  // 0x00243230: definition moved into src/anon/unit_00242478.cpp

void hbte_leave_new_marks(void);  // 0x0024c828: definition moved into src/anon/unit_0024ba58.cpp

void func_00275e08(void);  // 0x00275e08: definition moved into src/anon/unit_002748a0.cpp

void obj_setup_from_args(u8* a0, s32 a1, s32 a2);  // 0x0028b078: definition moved into src/anon/unit_00288b00.cpp

void Tz__MenuCursor__SetType(s32 i, u32 v);  // 0028ce98: moved to src/anon/unit_0028c878.cpp

s32 Tz__UnitLoad__isLoad(s32 id);  // 00292a90: moved to src/anon/unit_00292998.cpp

s32 Tz__JmTreasure__Cur2WorldId(s32 a0);  // 0x002a4990: definition moved into src/anon/unit_002a40c8.cpp

s32 Tz__JmBattle__SelCheck(s32 a0);  // 0x002a6878: definition moved into src/anon/unit_002a5a90.cpp

void func_002a94f8(void);  // 0x002a94f8: definition moved into src/anon/unit_002a92a0.cpp

// count the nonzero ids (u16 at +4, +8, +12) accepted by func_00181500
s32 worldmap__Key__getOpenNum(u8* a0);  // 0x002c22f0: definition moved into src/anon/unit_002c2228.cpp

// the a1-th element of an iteration
u8 func_002c2688(u32 a0, s32 a1);  // 0x002c2688: definition moved into src/anon/unit_002c2228.cpp

u8* func_002d6ec8(u8* out, u32 a1, u32 a2);  // 0x002d6ec8: definition moved into src/anon/unit_002d62d0.cpp

// 002e3a78: moved to src/anon/unit_002e2f08.cpp

void Ts__trap_target_searcher_get_target_num(u32* a0);  // 0x002e7f80: definition moved into src/anon/unit_002e7b10.cpp

void u_call4_002eec58(u32, u32, u32, u32) asm("_Z16u_call4_002eec58jjjj");
// 002eec58: moved to src/anon/unit_002ee8a8.cpp

// 002f0640: moved to src/anon/unit_002efd68.cpp

// destructor chain: three vtables, two embedded members
void dk__LockOn__dtor(u8* a0);  // 0x0031b7e8: definition moved into src/anon/unit_003197d0.cpp
}
